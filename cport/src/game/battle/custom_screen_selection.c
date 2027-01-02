/*
 * battle/custom_screen_selection.c
 * Cursor input on the custom screen, the chosen chip queue, program advances and the folder shuffle.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_custMenuGetConstantsAndTable_8028968 ── */
/* Parameters handed out for the battle custom menu, together with the byte
 * table that goes with them. Nothing is read or written. */

enum { CUST_MENU_FIRST_PARAM = 0x58 + 3, CUST_MENU_SECOND_PARAM = 0x88 - 2 };

Sub8028968Result sub_8028968_values(void) {
    Sub8028968Result params = {
        CUST_MENU_FIRST_PARAM, CUST_MENU_SECOND_PARAM, A_byte_802897C /* address of the byte table */
    };
    return params;
}

/* battle_custMenuGetConstantsAndTable_8028968(lr = return address) -> r0, r1, r6 */
Next battle_custMenuGetConstantsAndTable_8028968(void) {
    Sub8028968Result res = sub_8028968_values();
    R0 = res.x;
    R1 = res.y;
    R6 = res.corners;
    RETURN_TO_CALLER();
}

/* ── battleStreamingGfxTransfer_802899C ── */
/* battleStreamingGfxTransfer_802899C: 0802899C-080289E4 THUMB, bn6f asm03_0.s:5444
 * Per-frame sprite-tile upload. While the battle effect is active, uploads the tile block
 * for the object's current animation frame (only on frames whose low 3 bits are 0),
 * then pushes one FIFO record. */

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3);

#define FRAME_INDEX_MASK  0x7
#define FRAME_BANK_BIT    0x8
#define FRAME_BANK_SHIFT  6
#define TILE_SRC_BASE     A_battleEffectGfxBanks_86E1238
#define TILE_VRAM_DEST    0x6016CC0
#define TILE_UPLOAD_SIZE  0x200
#define FIFO_RECORD_ADDR  0x80020064
#define FIFO_RECORD_VALUE 0xB766

/* The last two record words come back as passed in when the effect is inactive,
 * else as the words of the pushed record. */
FrameTileUploadResult upload_frame_tiles(S20364C0 *object_ptr, u32 word2, u32 word3) {
    if (eToolkit.BattleStatePtr->RegularChipPending == 0) {
        return (FrameTileUploadResult){0, word2, word3};
    }

    u32 frame = object_ptr->StepTimer;
    if ((frame & FRAME_INDEX_MASK) == 0) {
        /* Upload only on frames aligned to the 8-frame cycle; bit 3 picks the tile bank. */
        u32 bank_offset = (frame & FRAME_BANK_BIT) << FRAME_BANK_SHIFT;
        queue_eight_word_transfer(TILE_SRC_BASE + bank_offset, TILE_VRAM_DEST, TILE_UPLOAD_SIZE);
    }

    FrameTileUploadResult pushed = {FIFO_RECORD_ADDR, 1, 0};
    fifo_push_record16(pushed.record_addr, FIFO_RECORD_VALUE, pushed.record_word2, pushed.record_word3);
    return pushed;
}

/* Returns 0 when the effect is inactive (nothing is done), else the FIFO record
 * address passed to the final push. */
u32 queue_frame_tiles(S20364C0 *object_ptr) {
    return upload_frame_tiles(object_ptr, 0, 0).record_addr;
}

/* Adapter. Inputs: r5 = object pointer, r10 = toolkit pointer. */
Next battleStreamingGfxTransfer_802899C(void) {
    FrameTileUploadResult result = upload_frame_tiles(G(S20364C0, R5), R2, R3);
    R2 = result.record_word2;
    R3 = result.record_word3;
    RETURN_TO_CALLER();
}

/* ── sprite_pushStrip_80289E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3);
/* generated wrapper: fifo_pushRecord16_8009FF8 calls its typed function fifo_push_record16 directly (C values, no guest registers) */
static inline void call_fifo_pushRecord16_8009FF8(u32 word0, u32 word1, u32 word2, u32 word3) {
    fifo_push_record16(word0, word1, word2, word3);
}

enum {
    STRIP_ORIGIN_PX = 8,
    STRIP_INSET_PX = 3,
    STRIP_COLUMN_WIDTH_PX = 16,
    STRIP_TILE_BASE = 0xE792,
    STRIP_TILE_BANK_STRIDE = 2,
    STRIP_SPRITE_COUNT = 18,
    STRIP_TILE_CHANGE_INDEX = 4
};

/* Queue one animation frame at the selected column. */
void push_sprite_strip(S20364C0 *state) {
    u32 column = state->SelectedColumn;
    u32 step_timer = state->StepTimer;

    u32 y = STRIP_ORIGIN_PX - STRIP_INSET_PX;
    u32 x = STRIP_ORIGIN_PX + column * STRIP_COLUMN_WIDTH_PX - STRIP_INSET_PX;
    u32 base_xy = (y << 16) + x;

    /* The step timer selects between two tile banks. */
    u32 tile_bank = (step_timer >> 3) & 1;
    u32 tile_base = STRIP_TILE_BASE + tile_bank * STRIP_TILE_BANK_STRIDE;

    for (u32 i = 0; i < STRIP_SPRITE_COUNT; ++i) {
        u32 attr = byte_8028A30[i] + base_xy;

        /* The fifth sprite and all subsequent sprites use the next tile. */
        if (i == STRIP_TILE_CHANGE_INDEX) {
            ++tile_base;
        }

        call_fifo_pushRecord16_8009FF8(attr, tile_base, 1, 0);
    }
}

/* sprite_pushStrip_80289E4(r5 = object state ptr) -> r2, r3
 * r4-r6 are preserved via push/pop; only r2=1, r3=0 are real outputs. */
Next sprite_pushStrip_80289E4(void) {
    push_sprite_strip(G(S20364C0, R5));
    R2 = 1;
    R3 = 0;
    RETURN_TO_CALLER();
}

/* ── chipSelect_handleInputTick_8028A78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8028A78(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ActiveChipLoc locate_active_chip(u32 slot);
/* generated wrapper: getLocOfActiveChips_8027E1C calls its typed function locate_active_chip directly (C values, no guest registers) */
static inline void call_getLocOfActiveChips_8027E1C_sub_8028A78(u32 slot) {
    locate_active_chip(slot);
}

u32 first_battle_tutorial_menu(S20364C0 *menu);
u32 tutorial_text_update(S20364C0 *work);

enum {
    CROSS_KEY_CONFIRM = 0x1, /* A */
    CROSS_KEY_BACK = 0x2,    /* B */
    CROSS_KEY_SELECT = 0x4,
    CROSS_KEY_START = 0x8,
    CROSS_KEY_UP = 0x40,
    CROSS_KEY_DOWN = 0x80,
    CROSS_KEY_DESCRIPTION = 0x100, /* R */

    MENU_STATE_LEAVE_CROSS_LIST = 0x50,
    MENU_STATE_CROSS_DESCRIPTION = 0x58,
    MENU_STATE_CROSS_CHOSEN = 0x5C,

    CHIP_CURSOR_OK_BUTTON = 0xA,
    CROSS_SLOTS = 5,
    CROSS_DESCRIPTION_FIRST_SCRIPT = 5,
    CROSS_DESCRIPTION_SOUND = 0x9C,
    /* sound parameter in effect once the chatbox has been set up for a description */
    CROSS_DESCRIPTION_SOUND_PARAM = 0x20
};

/* Cross selection list inside the custom screen state; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x50];
    u8 CrossIds[CROSS_SLOTS];         /* Cross offered in each row */
    u8 CrossChosenFlags[CROSS_SLOTS]; /* 1 once the Cross of that row has been chosen */
} CrossListRecord;

/* Chip-select menu: one frame of input handling for the Cross list.
 * sound_arg: the value the sound routine receives, as on entry. */

/* Choose the Cross in row `cursor`. If it was already chosen, play the "can't jack in" sound. */
static void chip_select_choose(S20364C0 *menu, u32 cursor, u32 sound_arg) {
    CrossListRecord *list = (CrossListRecord *)menu;

    if (list->CrossChosenFlags[cursor] == 1) {
        call_PlaySoundEffect_sub_8028A78(SOUND_CANT_JACK_IN, sound_arg);
        return;
    }
    list->CrossChosenFlags[cursor] = 1;
    menu->EmotionSpriteVariant = list->CrossIds[cursor];
    menu->CrossChosen = 1;
    call_PlaySoundEffect_sub_8028A78(SOUND_MENU_SELECT, sound_arg);
    menu->CustMenuState = MENU_STATE_CROSS_CHOSEN;
    menu->StateHandledAndCustMenuStep = 0;
}

/* Button handling when no cursor movement or selection is pending: B, Start and R. */
static void chip_select_secondary(S20364C0 *menu, Joypad *pad, u32 sound_arg, u16 *description_archive) {
    u32 pressed = pad->Pressed;

    if (pressed & CROSS_KEY_BACK) {
        /* B: run the tutorial check; only leave the list if it passes */
        if (tutorial_text_update(menu) != 0) {
            return;
        }
        menu->CustMenuState = MENU_STATE_LEAVE_CROSS_LIST;
        menu->StateHandledAndCustMenuStep = 0;
        return;
    }
    if (pressed & CROSS_KEY_START) {
        menu->ChipSelectCursorPos = CHIP_CURSOR_OK_BUTTON;
        menu->CustMenuState = MENU_STATE_LEAVE_CROSS_LIST;
        menu->StateHandledAndCustMenuStep = 0;
        call_PlaySoundEffect_sub_8028A78(SOUND_MENU_CUR_MOVE, sound_arg);
        return;
    }
    if (pressed & CROSS_KEY_SELECT) {
        return;
    }
    if (!(pressed & CROSS_KEY_DESCRIPTION)) {
        return;
    }

    /* R: show the description of the Cross under the cursor */
    call_getLocOfActiveChips_8027E1C_sub_8028A78(menu->ChipSelectCursorPos);
    {
        CrossListRecord *list = (CrossListRecord *)menu;
        u32 script_idx = list->CrossIds[menu->SelectedColumn] + CROSS_DESCRIPTION_FIRST_SCRIPT;
        chatbox_runScript_impl(description_archive, script_idx);
        call_PlaySoundEffect_sub_8028A78(CROSS_DESCRIPTION_SOUND, CROSS_DESCRIPTION_SOUND_PARAM);
    }
    menu->CustMenuState = MENU_STATE_CROSS_DESCRIPTION;
    menu->StateHandledAndCustMenuStep = 0;
}

/* One frame of cursor movement, selection and button input. */
void chip_select_update(S20364C0 *menu, Joypad *pad, u32 sound_arg, u16 *description_archive) {
    u32 held = pad->LowSensitivityHeld;
    s32 cursor = menu->SelectedColumn;
    s32 last_index = menu->CrossChoiceCount - 1;

    if (menu->CrossChosen != 0) {
        /* A choice is already in progress */
        chip_select_secondary(menu, pad, sound_arg, description_archive);
        return;
    }
    if (held & CROSS_KEY_UP) {
        /* Up: wrap from the first row to the last */
        cursor--;
        if (cursor < 0) {
            cursor = last_index;
        }
    } else if (held & CROSS_KEY_DOWN) {
        /* Down: wrap from the last row to the first */
        cursor++;
        if (cursor > last_index) {
            cursor = 0;
        }
    } else {
        if (!(pad->Pressed & CROSS_KEY_CONFIRM)) {
            chip_select_secondary(menu, pad, sound_arg, description_archive);
            return;
        }
        /* A: choose the Cross, unless the tutorial takes over the menu */
        if (first_battle_tutorial_menu(menu) != 0) {
            return;
        }
        chip_select_choose(menu, cursor, sound_arg);
        return;
    }

    /* Cursor moved: store it and play the move sound if there is more than one row */
    menu->SelectedColumn = cursor;
    if (menu->CrossChoiceCount > 1) {
        call_PlaySoundEffect_sub_8028A78(SOUND_MENU_CUR_MOVE, sound_arg);
    }
}

Next chipSelect_handleInputTick_8028A78(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    chip_select_update(G(S20364C0, R5), G(Joypad, R7), R2, G(u16, A_TextScriptChipDesc86EF4D4));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── custMenuSomeHandler_8028B74 ── */
ActiveChipLoc locate_active_chip(u32 slot);
u32 get_battle_mode(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_active_chip(S20364C0 *screen);
u32 first_battle_tutorial_menu(S20364C0 *menu);
void driver_step(S20364C0 *obj);
u32 tutorial_text_update(S20364C0 *work);
void custom_screen_exit_action(u8 *state_ptr, u32 entry_r2, u32 entry_r4, u32 entry_r6);
u32 get_chip_id(u32 chip_id);
ChipScriptLookup chip_script_lookup(u32 chip_id);
void chatbox_runScript_impl(u16 *archive, u32 script_idx);
u32 confirm_place_chip(u32 sound_param, Rec_confirm_place_chip_screen *screen, S20364C0 *placement);
void custMenu_pressOK(S20364C0 *menu);
u32 confirm_chip_select(u32 sound_param, Rec_confirm_chip_select_r4 *cursor_chip, S20364C0 *menu);
u32 confirm_marked_entry(S20364C0 *menu);
u32 try_jack_in_sub_8028DD6(const u8 *entry, u32 *step_back, S20364C0 *menu, u32 sound_param);
void nullsub_59_body(void);
u32 try_jack_in(S20364C0 *record, Rec_try_jack_in_state *state, u32 sound_param);

enum {
    PICKER_KEY_A = 0x1,
    PICKER_KEY_B = 0x2,
    PICKER_KEY_SELECT = 0x4,
    PICKER_KEY_START = 0x8,
    PICKER_KEY_RIGHT = 0x10,
    PICKER_KEY_LEFT = 0x20,
    PICKER_KEY_UP = 0x40,
    PICKER_KEY_DOWN = 0x80,
    PICKER_KEY_R = 0x100,
    PICKER_KEY_L = 0x200,

    /* kind of the picker slot under the cursor */
    SLOT_KIND_PLACE_CHIP = 0,
    SLOT_KIND_OK = 1,
    SLOT_KIND_SELECT_CHIP = 2,
    SLOT_KIND_MARKED_ENTRY = 3,
    SLOT_KIND_JACK_IN_FIRST = 4,
    SLOT_KIND_JACK_IN_SECOND = 5,
    SLOT_KIND_INERT_CHIP_FIRST = 6,
    SLOT_KIND_INERT_CHIP_SECOND = 7,
    SLOT_KIND_OVERWORLD_JACK_IN_FIRST = 8,
    SLOT_KIND_OVERWORLD_JACK_IN_SECOND = 9,

    LAST_TOP_ROW_SLOT = 4,
    OK_SLOT = 10,
    NO_NEIGHBOR = 0xFF,
    TUTORIAL_STEP_NONE_custMenuSomeHandler_8028B74 = 0xFF,
    BATTLE_MODE_NO_OVERLAYS = 1,

    MENU_STATE_CHIP_SELECT_OVERLAY = 0x0C,
    MENU_STATE_CHIP_DESCRIPTION = 0x18,
    MENU_STATE_L_BUTTON = 0x1C,
    MENU_STATE_OPEN_ANIMATION = 0x4C,

    CHIP_DESCRIPTION_SOUND = 0x9C
};

/* A picker slot that holds a chip, layout as this function uses it. */
typedef struct {
    u8 Kind;
    u8 pad_01[7];
    const u16 *Chip;
} PickerChipSlot;

static void set_custom_menu_state(S20364C0 *menu, u8 state) {
    menu->CustMenuState = state;
    menu->StateHandledAndCustMenuStep = 0;
}

/* Run the confirm action of the slot under the cursor.
 * Returns nonzero when the tutorial must not advance. */
static u32 run_slot_action(Rec_handle_custom_menu_input_entry *entry, S20364C0 *menu, u32 soundParam) {
    u32 rejected = 0;

    switch (entry->unk_00) {
    case SLOT_KIND_PLACE_CHIP:
        rejected = confirm_place_chip(soundParam, (Rec_confirm_place_chip_screen *)entry, menu);
        break;
    case SLOT_KIND_OK:
        custMenu_pressOK(menu);
        break;
    case SLOT_KIND_SELECT_CHIP:
        rejected = confirm_chip_select(soundParam, (Rec_confirm_chip_select_r4 *)entry, menu);
        break;
    case SLOT_KIND_MARKED_ENTRY:
        rejected = confirm_marked_entry(menu);
        break;
    case SLOT_KIND_JACK_IN_FIRST:
    case SLOT_KIND_JACK_IN_SECOND: {
        u32 stepBack;
        rejected = try_jack_in_sub_8028DD6((const u8 *)entry, &stepBack, menu, soundParam);
        break;
    }
    case SLOT_KIND_INERT_CHIP_FIRST:
    case SLOT_KIND_INERT_CHIP_SECOND:
        nullsub_59_body();
        rejected = 1;
        break;
    case SLOT_KIND_OVERWORLD_JACK_IN_FIRST:
    case SLOT_KIND_OVERWORLD_JACK_IN_SECOND:
        rejected = try_jack_in((S20364C0 *)entry, (Rec_try_jack_in_state *)menu, soundParam);
        break;
    default:
        break; /* no such slot kind */
    }
    return rejected;
}

/* Handle one frame of input on the custom screen chip picker. */
void handle_custom_menu_input(u32 pickerParam, u32 pickerData, S20364C0 *menu, u32 battle, Joypad *joypad) {
    u32 cursor = menu->ChipSelectCursorPos;
    Rec_handle_custom_menu_input_entry *entry = (Rec_handle_custom_menu_input_entry *)locate_active_chip(cursor).entry;
    u16 directions = joypad->LowSensitivityHeld;
    u32 nextCursor;

    if (directions & (PICKER_KEY_UP | PICKER_KEY_DOWN)) {
        /* Up from the top row or OK can start the opening animation. */
        if (get_battle_mode() != BATTLE_MODE_NO_OVERLAYS) {
            pickerParam = menu->ScrollPending;
            if (pickerParam == 0) {
                pickerParam = menu->ChipSelectReady;
                if (pickerParam == 0) {
                    pickerParam = menu->CrossChoiceCount;
                    if (pickerParam != 0 && (directions & PICKER_KEY_UP)) {
                        cursor = menu->ChipSelectCursorPos;
                        if (cursor <= LAST_TOP_ROW_SLOT || cursor == OK_SLOT) {
                            set_custom_menu_state(menu, MENU_STATE_OPEN_ANIMATION);
                            return;
                        }
                    }
                }
            }
        }
        nextCursor = entry->unk_01;
    } else if (directions & PICKER_KEY_LEFT) {
        nextCursor = entry->unk_02;
    } else if (directions & PICKER_KEY_RIGHT) {
        nextCursor = entry->unk_03;
    } else {
        u16 pressed = joypad->Pressed;

        if (pressed & PICKER_KEY_A) {
            /* A confirms the action associated with the current entry. */
            if (first_battle_tutorial_menu(menu) != 0) {
                return;
            }
            if (run_slot_action(entry, menu, pickerParam) != 0) {
                return;
            }
            if (menu->FirstBattleTutorialStep != TUTORIAL_STEP_NONE_custMenuSomeHandler_8028B74) {
                driver_step(menu);
            }
            return;
        }

        if (pressed & PICKER_KEY_B) {
            /* B cancels unless the tutorial is blocking input. */
            if (tutorial_text_update(menu) == 0) {
                custom_screen_exit_action((u8 *)menu, pickerParam, (uintptr_t)entry, battle);
            }
            return;
        }

        if (pressed & PICKER_KEY_START) {
            /* Start moves directly to OK. */
            nextCursor = OK_SLOT;
        } else if (pressed & PICKER_KEY_SELECT) {
            /* Select opens the chip selection overlay. */
            set_custom_menu_state(menu, MENU_STATE_CHIP_SELECT_OVERLAY);
            return;
        } else if (pressed & PICKER_KEY_R) {
            /* R displays the selected chip's description. */
            cursor = menu->ChipSelectCursorPos;
            const PickerChipSlot *selected = (const PickerChipSlot *)locate_active_chip(cursor).entry;
            u8 kind = selected->Kind;
            if (kind != SLOT_KIND_INERT_CHIP_FIRST && kind != SLOT_KIND_INERT_CHIP_SECOND &&
                kind != SLOT_KIND_PLACE_CHIP) {
                return;
            }

            ChipScriptLookup lookup = chip_script_lookup(get_chip_id(*selected->Chip));
            chatbox_runScript_impl(lookup.script, lookup.index);
            play_sound_effect(CHIP_DESCRIPTION_SOUND, pickerParam);
            set_custom_menu_state(menu, MENU_STATE_CHIP_DESCRIPTION);
            return;
        } else {
            if ((pressed & PICKER_KEY_L) && get_battle_mode() != BATTLE_MODE_NO_OVERLAYS) {
                set_custom_menu_state(menu, MENU_STATE_L_BUTTON);
            }
            return;
        }
    }

    /* A missing neighbor blocks movement and the picker effect. */
    if (nextCursor == NO_NEIGHBOR) {
        return;
    }

    if (nextCursor != menu->ChipSelectCursorPos) {
        menu->ChipSelectCursorPos = nextCursor;
        play_sound_effect(SOUND_MENU_CUR_MOVE, pickerParam);
    }

    run_active_chip(menu);
}

Next custMenuSomeHandler_8028B74(void) {
    u32 savedR4 = R4;
    handle_custom_menu_input(R2, R3, G(S20364C0, R5), R6, G(Joypad, R7));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── customScreen_confirmPlaceChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 copy_obj_tiles_to_vram_slot(
    u32 source, u32 slot);
/* generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 calls its typed function copy_obj_tiles_to_vram_slot directly (C values, no guest registers) */
static inline void call_sprite_CopyObjTilesToVramSlot_80281D4_customScreen_confirmPlaceChip(u32 source, u32 slot) {
    copy_obj_tiles_to_vram_slot(source, slot);
}

ChipSlotRedraw redraw_chip_slot(u32 slot, u32 graphic, u32 skip_upload);
/* generated wrapper: customScreen_redrawChipSlot_8029CD4 calls its typed function redraw_chip_slot directly (C values, no guest registers) */
static inline void call_customScreen_redrawChipSlot_8029CD4_customScreen_confirmPlaceChip(u32 slot, u32 graphic,
                                                                                          u32 skip_upload) {
    redraw_chip_slot(slot, graphic, skip_upload);
}

void clear_obj_vram_entry(u32 index);
/* generated wrapper: sprite_clearObjVramEntry_8028238 calls its typed function clear_obj_vram_entry directly (C values, no guest registers) */
static inline void call_sprite_clearObjVramEntry_8028238(u32 index) {
    clear_obj_vram_entry(index);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_customScreen_confirmPlaceChip(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 matches_special_id(u32 id);
/* generated wrapper: customScreen_checkSpecialIdMatch_802A00C calls its typed function matches_special_id directly (C values, no guest registers) */
static inline u32 call_sub_802A00C(u32 id) {
    return matches_special_id(id);
}

u32 get_chip_id(u32 chip_id);
S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot);

enum {
    MAX_PLACED_CHIPS = 5,               /* capacity of the placement list */
    SCREEN_PHASE_EXIT = 2,              /* screen phase once a placement is accepted */
    CUST_MENU_STATE_SPECIAL_CHIP = 0x44 /* menu state entered when the chip matches the special ID */
};

/* Confirms a chip placement from the customScreen.
 * - screen:      the screen phase and the pointer to the chip code.
 * - placement:   the Custom screen state, holding the placement list.
 * - sound_param: the caller's value, passed on to the sound effect calls.
 * Returns 1 if the placement was refused (sound played), 0 if it was accepted. */
u32 confirm_place_chip(u32 sound_param, Rec_confirm_place_chip_screen *screen, S20364C0 *placement) {
    /* Refuse if the screen is not idle or the list is full. */
    if (screen->unk_07 != 0 || placement->NumChipsSelected >= MAX_PLACED_CHIPS) {
        call_PlaySoundEffect_customScreen_confirmPlaceChip(SOUND_CANT_JACK_IN, sound_param);
        return 1;
    }

    /* Append the current chip index to the placement list, which starts at Unk_48. */
    u32 count = placement->NumChipsSelected;
    placement->NumChipsSelected = count + 1;
    (&placement->Unk_48)[count] = placement->ChipSelectCursorPos;

    /* Look up the chip ID and load its object tiles into the new slot. */
    u32 chip_id = get_chip_id(*screen->unk_08);
    call_sprite_CopyObjTilesToVramSlot_80281D4_customScreen_confirmPlaceChip(chip_id, placement->NumChipsSelected - 1);

    /* Redraw the slot just filled, then clear the VRAM entry of the chosen chip. */
    call_customScreen_redrawChipSlot_8029CD4_customScreen_confirmPlaceChip(placement->NumChipsSelected - 1, 1, 0);
    call_sprite_clearObjVramEntry_8028238(placement->ChipSelectCursorPos);

    /* Move the screen into its exit phase and play the confirm sound. */
    screen->unk_07 = SCREEN_PHASE_EXIT;
    customScreen_exitSequence(placement);
    call_PlaySoundEffect_customScreen_confirmPlaceChip(SOUND_MENU_SELECT, sound_param);
    placement->PulsePhase = 1;

    /* If the chip check reports a nonzero result, record the placement result. */
    if (call_sub_802A00C(*screen->unk_08) != 0) {
        placement->CustMenuState = CUST_MENU_STATE_SPECIAL_CHIP;
        placement->StateHandledAndCustMenuStep = 0;
    }
    return 0;
}

/* customScreen_confirmPlaceChip(r2, r4, r5) -> r0 */
Next customScreen_confirmPlaceChip(void) {
    u32 saved_placement = R5;
    u32 saved6 = R6;
    R0 = confirm_place_chip(R2, G(Rec_confirm_place_chip_screen, R4), G(S20364C0, R5));
    R5 = saved_placement;
    R6 = saved6;
    RETURN_TO_CALLER();
}

/* ── custMenuPressOK_8028D3A ── */
void confirm_selected_chips(S20364C0 *menu);
ChipWalkResult walk_selected_chips(S20364C0 *chips_base, u32 tag_value);
caller_values queue_emotion_sprite(caller_values kept, S20364C0 *actor);
void advance_cursor_anim(S20364C0 *anim, CursorRequestRecord *state);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* generated wrapper: battle_queueEmotionSpriteRequestBit_802937A calls its typed function queue_emotion_sprite directly (C values, no guest registers) */
static inline void call_battle_queueEmotionSpriteRequestBit_802937A(S20364C0 *menu) {
    queue_emotion_sprite((caller_values){0, 0, 0, 0, 0, menu}, menu);
}

/* Menu-state fields and the jump offset that triggers scrollStrip_update_8026BF4. */
enum { JUMP_OFFSET_SCROLL_STRIP_UPDATE = 8 };

typedef struct {
    u32 status;
    S20364C0 *menu;
} PressOkResult;

/* OK in the Custom Screen: confirm the selected chips, run the pending Cross request or
 * cursor-animation step, switch the menu state and queue the select sound. */
static PressOkResult press_ok(S20364C0 *menu) {
    confirm_selected_chips(menu);
    walk_selected_chips(menu, 0);

    if (menu->CrossChosen != 0) {
        /* Queue the pending action's emotion sprite request. */
        call_battle_queueEmotionSpriteRequestBit_802937A(menu);
    } else if (menu->CursorAnimPhase != 0) {
        /* Advance the cursor animation by requesting a transformation.
         * The original counts the request at the address that the chip walk left, a small number: in the BIOS,
         * where a store does nothing. */
        CursorRequestRecord uncounted = {.RequestCount = 0};
        advance_cursor_anim(menu, &uncounted);
    }

    /* Trigger scrollStrip_update_8026BF4 via custMenuMainMaybe_8026A88. */
    menu->CustMenuState = JUMP_OFFSET_SCROLL_STRIP_UPDATE;
    /* The original clears StateHandled with a halfword store that also covers CustMenuStep. */
    menu->StateHandled = 0;
    menu->CustMenuStep = 0;

    play_sound_effect(SOUND_SELECT_82, 0);
    return (PressOkResult){0, menu};
}

void custMenu_pressOK(S20364C0 *menu) {
    press_ok(menu);
}

Next custMenuPressOK_8028D3A(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    /* register form: the original's push {lr} sets the stack depth of its callees, and a
     * handler reached from them receives a stack address in r7. */
    SP -= 4;
    PressOkResult result = press_ok(G(S20364C0, R5));
    SP += 4;
    R0 = result.status;
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)result.menu;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── customScreen_confirmChipSelect ── */
u32 get_fixed_result(void);
call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 copy_obj_tiles_to_vram_slot(
    u32 source, u32 slot);
ChipSlotRedraw redraw_chip_slot(u32 slot, u32 graphic, u32 skip_upload);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* customScreen_confirmChipSelect at 0x08028D6C */

enum {
    MAX_SELECTED_CHIPS = 5,
    CUST_MENU_STATE_CHIP_SELECT_ANIM = 0x48 /* custom menu state that runs the chip-select animation tick */
};

/* Confirm adding the chip under the cursor to the selection list.
 * Returns 0 on success (chip added), 1 on rejection (pending animation or list full). */
u32 confirm_chip_select(u32 sound_param, Rec_confirm_chip_select_r4 *cursor_chip, S20364C0 *menu) {
    /* A chip-select animation is already in progress: refuse */
    if (cursor_chip->unk_07 != 0) {
        play_sound_effect(SOUND_CANT_JACK_IN, sound_param);
        return 1;
    }

    /* The selection list is full */
    u32 selected_count = menu->NumChipsSelected;
    if (selected_count >= MAX_SELECTED_CHIPS) {
        play_sound_effect(SOUND_CANT_JACK_IN, sound_param);
        return 1;
    }

    /* Append the cursor position to the selection list */
    menu->NumChipsSelected = selected_count + 1;
    (&menu->Unk_48)[selected_count] = menu->ChipSelectCursorPos;

    /* The chip ID is read, but nothing below uses it */
    u32 chip_id = *cursor_chip->unk_08;

    /* Copy the tiles into the VRAM object slot of the newly selected entry */
    u32 tile_source = get_fixed_result();
    copy_obj_tiles_to_vram_slot(tile_source, menu->NumChipsSelected - 1);

    /* Redraw the chip slot on screen */
    ChipSlotRedraw redraw = redraw_chip_slot(menu->NumChipsSelected - 1, 1, 0);

    /* Confirmation blip */
    play_sound_effect(SOUND_MENU_SELECT, redraw.offset_or_flag);

    /* Arm the chip-select animation tick */
    menu->CustMenuState = CUST_MENU_STATE_CHIP_SELECT_ANIM;
    menu->StateHandledAndCustMenuStep = 0;

    return 0;
}

/* customScreen_confirmChipSelect(r2, r4, r5, r10) -> r0 */
Next customScreen_confirmChipSelect(void) {
    R0 = confirm_chip_select(R2, G(Rec_confirm_chip_select_r4, R4), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── custMenuConfirmMarkedEntry ── */
u32 battle_player_side(void);
Table32Entry table32_entry_address(u32 index);
void custMenu_pressOK(S20364C0 *menu);

/* 0x20-byte entry of the per-side table; layout as this function uses it */
typedef struct {
    u8 pad_00[8];
    u8 Chosen;
    u8 pad_09[0x17];
} CustMenuEntry;

/* Mark the Custom Menu entry for the current battle state as confirmed, raise the
 * confirm flag, then run the normal "OK" press. Always returns 0. */
u32 confirm_marked_entry(S20364C0 *menu) {
    u32 side = battle_player_side();
    CustMenuEntry *entry = (CustMenuEntry *)table32_entry_address(side).entry;

    entry->Chosen = 1;
    /* the confirm flag is the byte just before byte_20349A5 */
    (&byte_20349A5)[-1] = 1;

    custMenu_pressOK(menu);
    return 0;
}

/* custMenuConfirmMarkedEntry(r5) -> r0 */
/* register form: a handler reached through custMenuPressOK is passed a stack address in r7,
 * so the original's two 4-byte frames (this function's and custMenuPressOK's push {lr}) must be
 * kept for it to see the same value */
Next custMenuConfirmMarkedEntry(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    SP -= 8;
    R0 = confirm_marked_entry(G(S20364C0, R5));
    SP += 8;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── custMenu_tryJackInSelectedChip_8028DD6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8028DD6(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define ENTRY_KIND         0 /* index of the entry's kind byte */
#define ENTRY_KIND_SHIFTED 5 /* an entry of this kind belongs to the record 0xC bytes before it */
#define ENTRY_SHIFT        0xC
#define ENTRY_BLOCKED      7    /* index of the "can't jack in" byte */
#define CUST_JUMP_JACK_IN  0x28 /* menu state that goes on to run the jack-in */
#define SOUND_JACK_IN      0x182

/* Try to jack in from the menu. If allowed, switch the menu to the jack-in
 * state and play its sound; otherwise just play the refusal sound.
 * step_back receives how many bytes the selected entry has to move back to
 * reach its owning record (0 if it is the record itself).
 * Returns 0 if jacking in, 1 if it is not possible. */
u32 try_jack_in_sub_8028DD6(const u8 *entry, u32 *step_back, S20364C0 *menu, u32 sound_param) {
    u8 kind = entry[ENTRY_KIND];

    *step_back = 0;
    if (kind == ENTRY_KIND_SHIFTED) {
        *step_back = ENTRY_SHIFT;
        entry -= ENTRY_SHIFT;
    }

    if (entry[ENTRY_BLOCKED] != 0) {
        call_PlaySoundEffect_sub_8028DD6(SOUND_CANT_JACK_IN, sound_param);
        return 1;
    }

    menu->CustMenuState = CUST_JUMP_JACK_IN;
    menu->StateHandledAndCustMenuStep = 0;
    call_PlaySoundEffect_sub_8028DD6(SOUND_JACK_IN, sound_param);
    return 0;
}

Next custMenu_tryJackInSelectedChip_8028DD6(void) {
    u32 step_back;
    u32 refused = try_jack_in_sub_8028DD6(G(u8, R4), &step_back, G(S20364C0, R5), R2);
    R4 -= step_back;
    R0 = refused;
    RETURN_TO_CALLER();
}

/* ── ow_tryJackIn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ow_tryJackIn(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    RECORD_TYPE_USES_PREVIOUS = 9, /* record type that defers to the record just before it */
    JACK_IN_RECORD_SIZE = 0xC,     /* bytes from one jack-in record to the next */
    STATE_JACKING_IN = 0x38        /* state block value that starts the jack-in */
};

/* Try to jack in at the spot described by `record`.
 * On success, play the select sound, switch the state block to the jack-in state and return 0.
 * Otherwise play the "can't jack in" sound and return 1.
 * `sound_param` is passed through to PlaySoundEffect.
 * A jack-in record is read through the S20364C0 layout: its first byte is the record type,
 * and the byte named ChipSelectCursorPos there is nonzero when jacking in is not allowed. */
u32 try_jack_in(S20364C0 *record, Rec_try_jack_in_state *state, u32 sound_param) {
    if (record->JumpOffset00 == RECORD_TYPE_USES_PREVIOUS) {
        record = (S20364C0 *)((u8 *)record - JACK_IN_RECORD_SIZE);
    }

    if (record->ChipSelectCursorPos != 0) {
        call_PlaySoundEffect_ow_tryJackIn(SOUND_CANT_JACK_IN, sound_param);
        return 1;
    }

    call_PlaySoundEffect_ow_tryJackIn(SOUND_MENU_SELECT, sound_param);
    state->unk_01 = STATE_JACKING_IN;
    state->unk_02 = 0;
    return 0;
}

/* ow_tryJackIn(r4 = jack-in record, r5 = state block, r2 = sound argument) -> r0 */
Next ow_tryJackIn(void) {
    R0 = try_jack_in(G(S20364C0, R4), G(Rec_try_jack_in_state, R5), R2);
    RETURN_TO_CALLER();
}

/* ── nullsub_59 ── */
/* nullsub_59 (08028E30): an empty stub. The original only does `mov pc, lr`,
 * so there is nothing to compute and no registers or flags change. */
void nullsub_59_body(void) {
}

/* nullsub_59(void): no inputs, no outputs; returns straight to the caller. */
Next nullsub_59(void) {
    nullsub_59_body();
    RETURN_TO_CALLER();
}

/* ── customScreen_ExitSequence_8028E32 ── */
void classify_active_chip_elements(S20364C0 *base);
void update_chip_slot_selections(S20364C0 *screen);
void update_chip_slot_b_state_with_beast_out_counter(S20364C0 *battle, u32 *beast_out_counter);

void update_extra_slot_chip_keep_flag(u8 *battle_base);
/* generated wrapper: battle_updateExtraSlotChipKeepFlag_8028F84 calls its typed function update_extra_slot_chip_keep_flag directly (C values, no guest registers) */
static inline void call_battle_updateExtraSlotChipKeepFlag_8028F84(u8 *battle_base) {
    update_extra_slot_chip_keep_flag(battle_base);
}

ChipReloadResult reload_chip_entries(u32 reload_kind, u32 queue_word);

/* Exit sequence of the custom screen: finish each chip-slot update in order, then
 * reload the chip entries in mode 0. Returns the screen state it was given.
 * last_offset is set from the last reload_custom_screen_from_chip_entries call.
 * last_word is set by the last of these calls: update_chip_slot_selections, update_chip_slot_b_state, reload_chip_entries. */
S20364C0 *customScreen_exitSequence_with_last_offset(S20364C0 *selectedSlot, u32 *last_offset, u32 *last_word) {
    classify_active_chip_elements(selectedSlot);
    /* The second argument is a scratch value; the result is not used here. */
    update_chip_slot_selections(selectedSlot);
    *last_word = 0;
    update_chip_slot_b_state_with_beast_out_counter(selectedSlot, last_word);
    call_battle_updateExtraSlotChipKeepFlag_8028F84((u8 *)selectedSlot);
    ChipReloadResult reload_result = reload_chip_entries(0, *last_word);
    *last_word = reload_result.last_word;
    *last_offset = reload_result.last_offset;

    return selectedSlot;
}

/* The same for callers that do not need last_offset. */
S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot) {
    u32 last_word = 0;
    u32 last_offset = 0;
    return customScreen_exitSequence_with_last_offset(selectedSlot, &last_offset, &last_word);
}

/* Thin adapter: the screen state comes in on R5 and goes back out on R5; R4, R6 and R7 are kept. */
Next customScreen_ExitSequence_8028E32(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = (u32)(uintptr_t)customScreen_exitSequence_with_last_offset(G(S20364C0, R5), &R2, &R3);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── classifyActiveChipElements_8028E4C ── */
u32 get_chip_id(u32 chip_id);
u32 chip_id_is_13f(u32 chip_id);
ActiveChipLoc locate_active_chip(u32 slot);

/* An active-chip list entry, layout as this function uses it. */
typedef struct {
    u8 excluded; /* nonzero: the entry is left out of the classification */
    u8 pad_01[7];
    u16 *chipAndCode; /* chip ID in the low 9 bits, chip code above them */
} ClassifiedChipEntry;

/* Active-chip classification (bn6f 0x08028E4C).
 * Walks the chips selected on the Custom screen. Stores a chip code of 0x1B or
 * 0x1C in Unk_0a (otherwise 0). The other chips decide the common chip ID
 * (Unk_20) and the common chip code (Unk_09). */

enum {
    CHIP_ID_BITS = 9,
    CHIP_ID_MASK_classifyActiveChipElements_8028E4C = 0x1FF,
    CHIP_CODE_NONE = 0x1A,           /* no chip code collected yet */
    CHIP_CODE_MIXED = 0xFF,          /* chips with different codes were seen */
    CHIP_CODE_SEPARATE_FIRST = 0x1B, /* codes in this range count toward neither result */
    CHIP_CODE_SEPARATE_LAST = 0x1C
};

#define CHIP_ID_NONE  0xFFFFFFFFu /* no chip ID collected yet */
#define CHIP_ID_MIXED 0xFFFFFFFEu /* chips with different IDs were seen */

void classify_active_chip_elements(S20364C0 *base) {
    u32 commonId = CHIP_ID_NONE;
    u32 commonCode = CHIP_CODE_NONE;
    const u8 *selectedSlot = &base->Unk_48;
    u32 remaining;

    base->Unk_0a = 0;
    remaining = base->NumChipsSelected;

    while (remaining != 0) {
        ClassifiedChipEntry *entry = (ClassifiedChipEntry *)locate_active_chip(*selectedSlot).entry;

        if (entry->excluded == 0) {
            u32 chipInfo = get_chip_id(*entry->chipAndCode);
            u32 chipId = chipInfo & CHIP_ID_MASK_classifyActiveChipElements_8028E4C;
            u32 chipCode = chipInfo >> CHIP_ID_BITS;

            if (chip_id_is_13f(chipId) == 0) {
                if (chipCode >= CHIP_CODE_SEPARATE_FIRST && chipCode <= CHIP_CODE_SEPARATE_LAST) {
                    base->Unk_0a = chipCode;
                } else {
                    if (chipCode != CHIP_CODE_NONE) {
                        if (commonCode == CHIP_CODE_NONE) {
                            commonCode = chipCode;
                        } else if (commonCode != chipCode) {
                            commonCode = CHIP_CODE_MIXED;
                        }
                    }
                    if (commonId == CHIP_ID_NONE) {
                        commonId = chipId;
                    } else if (commonId != chipId) {
                        commonId = CHIP_ID_MIXED;
                    }
                }
            }
        }

        remaining--;
        selectedSlot++;
    }

    base->Unk_20 = commonId;
    base->Unk_09 = commonCode;
}

Next classifyActiveChipElements_8028E4C(void) {
    u32 saved2 = R2, saved6 = R6;
    classify_active_chip_elements(G(S20364C0, R5));
    R2 = saved2;
    R6 = saved6;
    RETURN_TO_CALLER();
}

/* ── updateCustomScreen_WhenUnselectingChip_8028EC8 ── */
ActiveChipLoc locate_active_chip(u32 slot);
u32 get_chip_id(u32 chip_id);
u32 chip_id_is_13f(u32 chip_id);

enum {
    HAND_PLACES = 10,
    PLACE_HOLDS_CHIP = 0,
    PLACE_SELECTABLE = 0, /* states of a place */
    PLACE_BLOCKED = 1,
    PLACE_PICKED = 2,
    PICKED_CHIPS_MAX = 5,
    PLACE_CHIP_ID_MASK = 0x1FF,
    PLACE_CHIP_CODE_SHIFT = 9,
    CODE_ASTERISK = 0x1A,
    CODE_SPECIAL_FIRST = 0x1B,
    CODE_SPECIAL_LAST = 0x1C,
    COMMON_CODE_NONE = 0xFF, /* the picked chips have different codes */
    COMMON_CHIP_NONE = -1
};

/* Whether a chip may join the ones that are picked: it needs the same name or a code that fits. */
static bool chip_fits_selection(const S20364C0 *screen, u32 id_and_code) {
    u32 code = id_and_code >> PLACE_CHIP_CODE_SHIFT;
    u32 id = id_and_code & PLACE_CHIP_ID_MASK;
    s32 common_chip = (s16)screen->Unk_20;
    u32 common_code = screen->Unk_09;

    if (chip_id_is_13f(id)) {
        return true;
    }
    if (code >= CODE_SPECIAL_FIRST && code <= CODE_SPECIAL_LAST) {
        return screen->Unk_0a == 0 || screen->Unk_0a == code;
    }
    if (common_chip != COMMON_CHIP_NONE && id == common_chip) {
        return true;
    }
    if (common_code == COMMON_CODE_NONE) {
        return false;
    }
    return common_code == CODE_ASTERISK || code == CODE_ASTERISK || code == common_code;
}

/* Mark which chips of the custom screen can still be picked. */
void update_chip_slot_selections(S20364C0 *screen) {
    ActiveChipEntry *places = locate_active_chip(0).entry;

    for (u32 i = 0; i < HAND_PLACES; i++) {
        ActiveChipEntry *place = &places[i];
        if (place->unk_00 != PLACE_HOLDS_CHIP || place->unk_07 == PLACE_PICKED) {
            continue;
        }
        bool fits = screen->NumChipsSelected < PICKED_CHIPS_MAX &&
                    chip_fits_selection(screen, get_chip_id(*(const u16 *)(uintptr_t)place->unk_08));
        place->unk_07 = fits ? PLACE_SELECTABLE : PLACE_BLOCKED;
    }
}

/* updateCustomScreen_WhenUnselectingChip_8028EC8(r5 = custom screen) */
Next updateCustomScreen_WhenUnselectingChip_8028EC8(void) {
    update_chip_slot_selections(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateActiveChipSlotB_state_8028F48 ── */
ActiveChipLoc locate_active_chip(u32 slot);
EmotionCheck check_emotion(S20364C0 *actor);

enum {
    CHIP_SLOT_B = 0xB,      /* active-chip list entry of slot B */
    CHIP_STATE_PENDING = 2, /* entry state in which the mark is updated */
    CHIP_MARK_CLEAR = 0,
    CHIP_MARK_SET = 1,
    CHIP_MARK_LOCKED = 2,        /* an entry with this mark is left as it is */
    EMOTION_CHECK_CHIP_LIMIT = 5 /* the emotion is only checked below this many selected chips */
};

/* Chip slot B: when its chip is in state 2 (and not already marked 2), clear
 * the slot's mark if the battle actor's emotion allows the action, else set it.
 * beast_out_counter is set from the last check_emotion_ok call; it stays as it is when there is none. */
void update_chip_slot_b_state_with_beast_out_counter(S20364C0 *battle, u32 *beast_out_counter) {

    ActiveChipEntry *slot = locate_active_chip(CHIP_SLOT_B).entry;
    bool allowed = false;

    if (slot->unk_00 != CHIP_STATE_PENDING || slot->unk_07 == CHIP_MARK_LOCKED) {
        return;
    }

    if (battle->NumChipsSelected < EMOTION_CHECK_CHIP_LIMIT) {
        EmotionCheck emotion_check = check_emotion(battle);
        *beast_out_counter = emotion_check.beastOutCounter;
        if (emotion_check.allowed != 0 &&
            ((Rec_battle_checkEmotionAllowsAction_802A57E_result_r5 *)battle)->unk_19 == 0) {
            allowed = true;
        }
    }

    slot->unk_07 = allowed ? CHIP_MARK_CLEAR : CHIP_MARK_SET;
}

/* The same for callers that do not need beast_out_counter. */
void update_chip_slot_b_state(S20364C0 *battle) {
    u32 beast_out_counter = 0;
    update_chip_slot_b_state_with_beast_out_counter(battle, &beast_out_counter);
}

/* battle_updateActiveChipSlotB_state_8028F48: input r5 = battle object pointer. */
Next battle_updateActiveChipSlotB_state_8028F48(void) {
    update_chip_slot_b_state_with_beast_out_counter(G(S20364C0, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battle_updateExtraSlotChipKeepFlag_8028F84 ── */
/* The customize-screen state, seen as the list of active-chip slots of the selected chips;
 * layout as this function uses it: entry n (counting from 1) belongs to the nth selected chip. */
typedef struct {
    u8 pad_00[0x47];
    u8 SlotOfSelection[]; /* 0x47 */
} SelectedChipSlots;

ActiveChipLoc locate_active_chip(u32 slot);

enum {
    EXTRA_CHIP_SLOT = 8,       /* active-chip entry that this function updates */
    EXTRA_CHIP_ENTRY_TYPE = 8, /* first byte of that entry when it needs the update */
    KEEP_FLAG_UNTOUCHED = 2,   /* flag value that is left as it is */
    KEEP_FLAG_ALWAYS_KEEP = 3  /* flag value that is set to "keep" without looking further */
};

/* Sets the keep flag of the extra active-chip slot to 1 or 0.
 * Nothing happens unless the entry has the expected type and its flag is not 2.
 * The flag becomes 0 only when it is not 3, at least one chip is selected, and the
 * active-chip entry of the last selected chip has a zero first byte. Otherwise it becomes 1. */
void update_extra_slot_chip_keep_flag(u8 *battle_base) {

    ActiveChipEntry *extra_entry = locate_active_chip(EXTRA_CHIP_SLOT).entry;
    if (extra_entry->unk_00 != EXTRA_CHIP_ENTRY_TYPE) {
        return;
    }
    if (extra_entry->unk_07 == KEEP_FLAG_UNTOUCHED) {
        return;
    }

    u8 keep_flag = 1;
    if (extra_entry->unk_07 != KEEP_FLAG_ALWAYS_KEEP) {
        u8 num_selected = ((S20364C0 *)battle_base)->NumChipsSelected;
        if (num_selected != 0) {
            u8 linked_slot = ((SelectedChipSlots *)battle_base)->SlotOfSelection[num_selected];
            ActiveChipEntry *linked_entry = locate_active_chip(linked_slot).entry;
            if (linked_entry->unk_00 == 0) {
                keep_flag = 0;
            }
        }
    }
    extra_entry->unk_07 = keep_flag;
}

/* battle_updateExtraSlotChipKeepFlag_8028F84(r5 = customize-screen state) */
Next battle_updateExtraSlotChipKeepFlag_8028F84(void) {
    update_extra_slot_chip_keep_flag(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateActiveChipEntry8And9Byte7_8028FC0 ── */
/*
 * battle_updateActiveChipEntry8And9Byte7_8028FC0: Proposed name: battle_refreshActiveChipStatusFlags_8028FC0. Updates per-chip status bytes in the
 * active chip entry based on whether a chip has a specific data flag set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08028FC0-08029032 THUMB, bn6f asm03_0.s:6495). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8028FC0_typed) */
static Next L_battle_updateActiveChipEntry8And9Byte7_8028FC0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08028FC0: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 08028FC2: mov r0, #8 */
    r0 = 8;
    /* 08028FC4: bl getLocOfActiveChips_8027E1C // (int a1) -> void* */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8028FC8 | 1u;
        CALL_LEAF(getLocOfActiveChips_8027E1C, 0x8028FC8);
        SYNC_CHECK(0x8028FC8, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8028FC8);
    }
    /* 08028FC8: mov r4, r0 */
    r4 = r0;
    /* 08028FCA: ldrb r0, [r4] */
    r0 = LD8(r4);
    /* 08028FCC: cmp r0, #6 */
    if (r0 != 6) {
        goto L_08029030;
    }
    /* 08028FCE: bne locret_8029030 */
    /* 08028FD0: ldrb r0, [r5,#8] */
    r0 = LD8(r5 + 8);
    /* 08028FD2: cmp r0, #0 */
    if (r0 == 0) {
        goto L_0802901C;
    }
    /* 08028FD4: beq loc_802901C */
    /* 08028FD6: add r0, #0x47 */
    r0 = r0 + 0x47;
    /* 08028FD8: ldrb r0, [r5,r0] */
    r0 = LD8(r5 + r0);
    /* 08028FDA: mov r7, r0 */
    r7 = r0;
    /* 08028FDC: bl getLocOfActiveChips_8027E1C // (int a1) -> void* */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8028FE0 | 1u;
        CALL_LEAF(getLocOfActiveChips_8027E1C, 0x8028FE0);
        SYNC_CHECK(0x8028FE0, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8028FE0);
    }
    /* 08028FE0: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 08028FE2: cmp r1, #0 */
    if (r1 != 0) {
        goto L_0802901C;
    }
    /* 08028FE4: bne loc_802901C */
    /* 08028FE6: ldrb r1, [r0,#5] */
    r1 = LD8(r0 + 5);
    /* 08028FE8: cmp r1, #0 */
    if (r1 != 0) {
        goto L_0802901C;
    }
    /* 08028FEA: bne loc_802901C */
    /* 08028FEC: ldr r0, [r0,#8] */
    r0 = LD32(r0 + 8);
    /* 08028FEE: ldrh r0, [r0] */
    r0 = LD16(r0);
    /* 08028FF0: bl getChipID_802A54E // (int a1) -> int */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5, R6) LR = (u32)0x8028FF4 | 1u;
        CALL_LEAF(getChipID_802A54E, 0x8028FF4);
        SYNC_CHECK(0x8028FF4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8028FF4);
    }
    /* 08028FF4: lsl r0, r0, #0x17 */
    r0 = (r0 << 23);
    /* 08028FF6: lsr r0, r0, #0x17 */
    r0 = (r0 >> 23);
    /* 08028FF8: mov r6, r0 */
    r6 = r0;
    /* 08028FFA: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8028FFE | 1u;
        CALL_LEAF(getChip8021DA8, 0x8028FFE);
        SYNC_CHECK(0x8028FFE, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8028FFE);
    }
    /* 08028FFE: ldrb r0, [r0,#9] */
    r0 = LD8(r0 + 9);
    /* 08029000: mov r1, #2 */
    r1 = 2;
    /* 08029002: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0802901C;
    }
    /* 08029004: beq loc_802901C */
    /* 08029006: ldrb r0, [r4,#7] */
    r0 = LD8(r4 + 7);
    /* 08029008: cmp r0, #2 */
    if (r0 == 2) {
        goto L_08029010;
    }
    /* 0802900A: beq loc_8029010 */
    /* 0802900C: mov r0, #0 */
    r0 = 0;
    /* 0802900E: strb r0, [r4,#7] */
    ST8(r4 + 7, r0);
L_08029010:;
    /* 08029010: ldrb r0, [r4,#0x13] */
    r0 = LD8(r4 + 0x13);
    /* 08029012: cmp r0, #2 */
    if (r0 == 2) {
        goto L_08029030;
    }
    /* 08029014: beq locret_8029030 */
    /* 08029016: mov r0, #0 */
    r0 = 0;
    /* 08029018: strb r0, [r4,#0x13] */
    ST8(r4 + 0x13, r0);
    /* 0802901A: b locret_8029030 */
    goto L_08029030;
L_0802901C:;
    /* 0802901C: ldrb r0, [r4,#7] */
    r0 = LD8(r4 + 7);
    /* 0802901E: cmp r0, #2 */
    if (r0 == 2) {
        goto L_08029026;
    }
    /* 08029020: beq loc_8029026 */
    /* 08029022: mov r0, #1 */
    r0 = 1;
    /* 08029024: strb r0, [r4,#7] */
    ST8(r4 + 7, r0);
L_08029026:;
    /* 08029026: ldrb r0, [r4,#0x13] */
    r0 = LD8(r4 + 0x13);
    /* 08029028: cmp r0, #2 */
    if (r0 == 2) {
        goto L_08029030;
    }
    /* 0802902A: beq locret_8029030 */
    /* 0802902C: mov r0, #1 */
    r0 = 1;
    /* 0802902E: strb r0, [r4,#0x13] */
    ST8(r4 + 0x13, r0);
L_08029030:;
    /* 08029030: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_8028FC0_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_updateActiveChipEntry8And9Byte7_8028FC0);
    LR = return_address;
}

/*
 * battle_updateActiveChipEntry8And9Byte7_8028FC0(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_updateActiveChipEntry8And9Byte7_8028FC0(void) {
    sub_8028FC0_typed(R5);
    return DONE;
}

/* ── customScreen_ExitAction_8029032 ── */
#define TILE_VRAM_SLOT 0x1FF
#define SOUND_CONFIRM  0x1D2 /* 0xd3 + 0xff */

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_sub_8029032(u32 sound_id) {
    R0 = sound_id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls battle_ClearPendingEventFlag_802A0EC outside this file, which has no typed C interface yet */
static void clear_pending_event_flag(void) {
    GUEST_CALL(battle_ClearPendingEventFlag_802A0EC);
}

/* register form: calls getLocOfActiveChips_8027E1C outside this file, which has no typed C interface yet */
static Rec_custom_screen_exit_action_chip_ptr *get_active_chips_loc(u32 index) {
    R0 = index;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return G(Rec_custom_screen_exit_action_chip_ptr, R0);
}

/* register form: calls sprite_CopyObjTilesToVramSlot_80281D4 outside this file, which has no typed C interface yet */
static void copy_obj_tiles(u32 slot, u32 counter, u32 chip_ptr) {
    R0 = slot;
    R1 = counter;
    R4 = chip_ptr;
    GUEST_CALL(sprite_CopyObjTilesToVramSlot_80281D4);
}

/* register form: calls customScreen_redrawChipSlot_8029CD4 outside this file, which has no typed C interface yet */
static void update_chip_display(u32 count) {
    R0 = count;
    R1 = 0;
    R2 = 0;
    GUEST_CALL(customScreen_redrawChipSlot_8029CD4);
}

/* register form: calls customScreen_checkSpecialIdMatch_802A00C outside this file, which has no typed C interface yet */
static u32 check_chip_condition(u32 value, u32 chip_ptr) {
    R0 = value;
    R4 = chip_ptr;
    GUEST_CALL(customScreen_checkSpecialIdMatch_802A00C);
    return R0;
}

/* register form: calls customScreen_ExitSequence_8028E32 outside this file, which has no typed C interface yet */
static void exit_custom_screen(void) {
    GUEST_CALL(customScreen_ExitSequence_8028E32);
}

/* register form: calls battleObject_runCustomScreenChipPickerEffect_8028476 outside this file, which has no typed C interface yet */
static void post_exit_cleanup(void) {
    GUEST_CALL(battleObject_runCustomScreenChipPickerEffect_8028476);
}

/* Handle the confirm/exit action on the custom battle-screen chip submenu.
 * state_ptr points to screen state: byte at +8 = selection count,
 * +0x19 = jack-in pending flag, +0x1a/+0x1b/+0x55+idx = pending attribute slots. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void custom_screen_exit_action_inner(u8 *state_ptr, u32 entry_r2, u32 entry_r4, u32 entry_r6) {
    u8 selection = state_ptr[8];

    if (selection == 0) {
        if (state_ptr[25] == 0) {
            play_sound_sub_8029032(SOUND_CANT_JACK_IN);
            return;
        }
        u8 pending_idx = state_ptr[27];
        state_ptr[pending_idx + 85] = 0;
        state_ptr[26] = 0;
        state_ptr[25] = 0;
        play_sound_sub_8029032(SOUND_CONFIRM);
        clear_pending_event_flag();
    } else {
        Rec_custom_screen_exit_action_chip_ptr *chip_ptr = get_active_chips_loc(state_ptr[selection + 71]);

        if (chip_ptr->unk_00 == 2) {
            u8 new_sel = state_ptr[8] - 1;
            state_ptr[8] = new_sel;
            copy_obj_tiles(TILE_VRAM_SLOT, new_sel, (u32)(uintptr_t)chip_ptr);
            update_chip_display(new_sel);
            clear_pending_event_flag();
            play_sound_sub_8029032(SOUND_EXIT_SUBMENU);
            play_sound_sub_8029032(SOUND_CONFIRM);
            state_ptr[23] = 0;
        } else {
            u16 chip_data = LD16(chip_ptr->unk_08);
            if (check_chip_condition(chip_data, (u32)(uintptr_t)chip_ptr) != 0) {
                play_sound_sub_8029032(SOUND_EXIT_SUBMENU);
                play_sound_sub_8029032(SOUND_CONFIRM);
                clear_pending_event_flag();
            }
            u8 new_sel = state_ptr[8] - 1;
            state_ptr[8] = new_sel;
            copy_obj_tiles(TILE_VRAM_SLOT, new_sel, (u32)(uintptr_t)chip_ptr);
            update_chip_display(new_sel);

            if (chip_ptr->unk_05 != 0) {
                u8 extra = chip_ptr->unk_05;
                chip_ptr->unk_05 = 0;
                chip_ptr->unk_04 = chip_ptr->unk_04 & ~0x3E;
                Rec_custom_screen_exit_action_chip_ptr *extra_loc = get_active_chips_loc(extra);
                extra_loc->unk_07 = 0;
            }
        }
        chip_ptr->unk_07 = 0;
    }
    exit_custom_screen();
    post_exit_cleanup();
    play_sound_sub_8029032(SOUND_EXIT_SUBMENU);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void custom_screen_exit_action(u8 *state_ptr, u32 entry_r2, u32 entry_r4, u32 entry_r6) {
    u32 kept_r4 = R4;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = (u32)(uintptr_t)state_ptr;
    custom_screen_exit_action_inner(state_ptr, entry_r2, entry_r4, entry_r6);
    R4 = kept_r4;
}

/* customScreen_ExitAction_8029032(r5 = screen state ptr) -> outputs r2 r3 r5 r6 r7 r8 r9 r10 r11 r12; preserves r4 r7 */
Next customScreen_ExitAction_8029032(void) {
    u32 saved_r4 = R4;
    custom_screen_exit_action(G(u8, R5), R2, R4, R6);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── custMenu_confirmAndProcessSelectedChips_8029110 ── */

void zero_fill_by_word(u32 dest, u32 size);
ActiveChipLoc locate_active_chip(u32 slot);
void queue_emotion_request(Rec_battle_getActorEmotion_actor *actor);
u32 get_chip_id(u32 chip_id);
ChipEffectResult dispatch_chip_effect(u32 which_chip, u32 alliance, u32 leftover);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
ComboMatch match_chip_combo_default(const s16 *chips, u32 seen_word, u32 pattern_in,
                                    const ComboPatternRef *normal_table, const ComboPatternRef *alt_table);
u32 count_used_list_entries(u32 record_offset, u32 length);
void form_program_advance(u32 chipId, u32 handOffset, u32 used);
HalfwordListResult store_halfword_list_record(u32 header_halfword, u32 header_byte6, u32 header_byte7, const s16 *list,
                                              u32 list_addr, u32 tag_entries);
void process_chip_command_queue(ChipFlagMergeRecord *target_obj);

enum {
    HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110 = 6,
    HAND_SLOT_EMPTY = 0xFFFF,
    HAND_EMPTY = 0xFF,
    PICKED_CROSS = 2, /* kinds of a place of the custom screen */
    PICKED_CHIP = 0,
    PICKED_CHIP_ID_MASK = 0x1FF,
    PICKED_CHIP_CODE_SHIFT = 9,
    NAVI_CHIPS_START = 0x190,
    WORD_BITS = 32,
    CONFIRM_STEP_FRAMES = 20,
    CONFIRM_STEP_FRAMES_ADVANCE = 16
};

/* The chips of the turn while their modifiers and Program Advances are worked out */
typedef struct {
    u16 Id[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
    u16 Damage[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
    u16 DamageBonus[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
    u16 Unk_24[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110]; /* byte 6 of the chip's record */
    u16 Code[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
    u16 Flags[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
} HandWork;

/* The chips of the turn, as the battle gets them */
typedef struct {
    u8 Empty;
    u8 pad_01;
    u16 Id[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
    u16 Damage[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
    u16 DamageBonus[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
    u16 Unk_26[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
    u16 IdAndCode[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110]; /* 0x32 */
    u8 Turn[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];       /* 0x3E */
    u8 Flags[HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110];
} TurnHand;

/* Keep a mark for each high chip number that was ever picked in this battle. */
static void mark_high_chip_used(u32 chip) {
    u32 bit = chip - NAVI_CHIPS_START + 1;

    word_20349AC |= bit < WORD_BITS ? 1u << bit : 0;
}

/* Copy the picked chips from the custom screen. A picked Cross is asked for instead. Returns the number of chips. */
static u32 collect_picked_chips(S20364C0 *menu, HandWork *work, TurnHand *hand) {
    const u8 *picked = &menu->Unk_48;
    u32 chips = 0;

    for (u32 i = 0; i < menu->NumChipsSelected; i++) {
        const ActiveChipEntry *place = locate_active_chip(picked[i]).entry;
        if (place->unk_00 == PICKED_CROSS) {
            queue_emotion_request((Rec_battle_getActorEmotion_actor *)menu);
            continue;
        }
        if (place->unk_00 == PICKED_CHIP) {
            work->Flags[chips] = place->unk_04;
        }

        u32 id_and_code = get_chip_id(*(const u16 *)(uintptr_t)place->unk_08);
        u32 id = id_and_code & PICKED_CHIP_ID_MASK;
        hand->IdAndCode[chips] = id_and_code;
        work->Id[chips] = id;
        work->Code[chips] = id_and_code >> PICKED_CHIP_CODE_SHIFT;
        if (id >= NAVI_CHIPS_START) {
            mark_high_chip_used(id);
        }
        work->Damage[chips] = dispatch_chip_effect(id, eToolkit.BattleStatePtr->PlayerSide, 0).value;
        work->Unk_24[chips] =
            ((const Rec_confirm_selected_chips_chip_data *)(uintptr_t)chip_data_ptr_getChip8021DA8(id).addr)->unk_06;
        chips++;
    }
    return chips;
}

/* Turn chips that make a Program Advance into it. Returns the address that the modifier step takes: what the original has
 * in that register, which depends on the path. */
static u32 form_picked_program_advance(S20364C0 *menu, TurnHand *hand, u32 chips) {
    s16 *list = hand->IdAndCode;
    ComboMatch match = match_chip_combo_default(list, 0, (uintptr_t)hand + chips * sizeof(u16),
                                                (const ComboPatternRef *)(uintptr_t)A_off_802BCB0,
                                                (const ComboPatternRef *)(uintptr_t)A_off_802BC60);

    if (match.result == 0 || count_used_list_entries(match.chip, match.combo_length) != 0) {
        return match.combo_pattern;
    }
    form_program_advance(match.result, match.chip, match.combo_length);
    u32 list_end =
        store_halfword_list_record(match.result, match.chip / sizeof(u16), match.combo_length, list, (uintptr_t)list, 0)
            .list_end;
    menu->CustMenuStepTimer = CONFIRM_STEP_FRAMES_ADVANCE;
    return list_end;
}

/* The player confirmed the chips: work out Program Advances and modifiers, and hand the result to the battle. */
void confirm_selected_chips(S20364C0 *menu) {
    HandWork *work = (HandWork *)&dword_2033000[0];
    TurnHand *hand = (TurnHand *)&byte_20366C0;

    menu->CustMenuStepTimer = CONFIRM_STEP_FRAMES;
    zero_fill_by_word((uintptr_t)work, sizeof(HandWork));
    for (u32 i = 0; i < HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110; i++) {
        work->Id[i] = HAND_SLOT_EMPTY;
        hand->IdAndCode[i] = HAND_SLOT_EMPTY;
    }

    if (menu->NumChipsSelected != 0) {
        u32 chips = collect_picked_chips(menu, work, hand);
        u32 merge_address = form_picked_program_advance(menu, hand, chips);
        process_chip_command_queue((ChipFlagMergeRecord *)(uintptr_t)merge_address);
    }

    hand->Empty = menu->NumChipsSelected == 0 ? HAND_EMPTY : 0;
    for (u32 i = 0; i < HAND_SLOTS_custMenu_confirmAndProcessSelectedChips_8029110; i++) {
        hand->Id[i] = work->Id[i];
        hand->Damage[i] = work->Damage[i];
        hand->DamageBonus[i] = work->DamageBonus[i];
        hand->Unk_26[i] = 0;
        hand->Turn[i] = eToolkit.BattleStatePtr->BattlePhase - 1;
        hand->Flags[i] = work->Flags[i];
    }
}

/* custMenu_confirmAndProcessSelectedChips_8029110(r5 = custom screen) */
Next custMenu_confirmAndProcessSelectedChips_8029110(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    confirm_selected_chips(G(S20364C0, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── processChipCommandQueue_8029224 ── */
/* Chip command queue layout. */
enum {
    CHIP_QUEUE_SLOTS = 6,
    CHIP_QUEUE_END = 0xFFFF, /* chip ID that terminates the queue */
    FIRST_MODIFIER_SLOT = 1, /* a modifier applies to the chip before it */

    /* modifier chip IDs */
    MODIFIER_CHIP_SET_FIRST_FLAG = 0xB8,
    MODIFIER_CHIP_SET_SECOND_FLAG = 0xB9,
    MODIFIER_CHIP_DAMAGE_A = 0xC0,
    MODIFIER_CHIP_DAMAGE_ATTR_C1 = 0xC1,
    MODIFIER_CHIP_DAMAGE_B = 0xC3,

    /* bits of the target chip's attribute byte */
    CHIP_ATTR_EXCLUDES_SECOND_FLAG = 1,
    CHIP_ATTR_ACCEPTS_MODIFIER = 2,
    CHIP_ATTR_ACCEPTS_MODIFIER_C1 = 4,

    /* bits of a queue entry's flags */
    QUEUE_FLAG_FIRST = 2,
    QUEUE_FLAG_SECOND = 4,

    MERGED_STATUS_BIT = 1,
};

/* Selected chips as parallel arrays, one element per slot; layout as this function uses it. */
typedef struct {
    u16 ChipId[CHIP_QUEUE_SLOTS];      /* 0x00 */
    u16 Damage[CHIP_QUEUE_SLOTS];      /* 0x0C */
    u16 DamageBonus[CHIP_QUEUE_SLOTS]; /* 0x18 */
    u16 unk_24[CHIP_QUEUE_SLOTS];      /* 0x24 */
    u8 pad_30[12];
    u16 Flags[CHIP_QUEUE_SLOTS]; /* 0x3C */
} ChipCommandQueue;

/* The two halfwords merged after each applied modifier; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x3A];
    u16 unk_3A; /* 0x3A */
    u16 unk_3C; /* 0x3C */
} ChipStatusMerge;

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_process_chip_command_queue_chip *call_get_chip_data_sub_8029224(u32 chip_id) {
    return G(Rec_process_chip_command_queue_chip, chip_data_ptr_getChip8021DA8(chip_id).addr);
}

/* Walk the chip command queue and apply each modifier chip to the chip before it.
 *
 * A modifier takes effect only if the previous chip's attribute byte allows it.
 * It then sets a flag on that chip or adds its damage to that chip's bonus,
 * merges a status bit in the target object, and is removed by shifting the
 * following slots down until the end marker has been copied. The same slot is
 * then examined again.
 *
 * The shift moves the merge target: after the first removal, later merges act
 * on the memory just past the last chip ID that was read, not on the object
 * passed in (as in the original). */
void process_chip_command_queue(ChipFlagMergeRecord *target_obj) {
    ChipCommandQueue *queue = (ChipCommandQueue *)&dword_2033000[0];
    ChipStatusMerge *merge_target = (ChipStatusMerge *)target_obj;
    u32 slot = FIRST_MODIFIER_SLOT;

    while (queue->ChipId[slot] != CHIP_QUEUE_END) {
        u8 needed_attr;
        u8 forbidden_attr = 0;

        switch (queue->ChipId[slot]) {
        case MODIFIER_CHIP_DAMAGE_A:
        case MODIFIER_CHIP_DAMAGE_B:
        case MODIFIER_CHIP_SET_FIRST_FLAG:
            needed_attr = CHIP_ATTR_ACCEPTS_MODIFIER;
            break;
        case MODIFIER_CHIP_DAMAGE_ATTR_C1:
            needed_attr = CHIP_ATTR_ACCEPTS_MODIFIER_C1;
            break;
        case MODIFIER_CHIP_SET_SECOND_FLAG:
            needed_attr = CHIP_ATTR_ACCEPTS_MODIFIER;
            forbidden_attr = CHIP_ATTR_EXCLUDES_SECOND_FLAG;
            break;
        default:
            slot++;
            continue;
        }

        u32 target_slot = slot - 1;
        u8 attr = call_get_chip_data_sub_8029224(queue->ChipId[target_slot])->unk_09;

        if ((attr & needed_attr) == 0 || (attr & forbidden_attr) != 0) {
            slot++;
            continue;
        }

        /* the modifier ID is read again after the chip data lookup */
        u16 modifier = queue->ChipId[slot];
        if (modifier == MODIFIER_CHIP_SET_FIRST_FLAG) {
            queue->Flags[target_slot] |= QUEUE_FLAG_FIRST;
        } else if (modifier == MODIFIER_CHIP_SET_SECOND_FLAG) {
            queue->Flags[target_slot] |= QUEUE_FLAG_SECOND;
        } else {
            queue->DamageBonus[target_slot] += queue->Damage[slot];
        }

        merge_target->unk_3A |= merge_target->unk_3C & MERGED_STATUS_BIT;

        /* remove the modifier: shift the following slots down, end marker included */
        u32 dst = slot;
        u16 moved_id;
        do {
            u32 src = dst + 1;
            queue->Flags[dst] = queue->Flags[src];
            queue->Damage[dst] = queue->Damage[src];
            queue->unk_24[dst] = queue->unk_24[src];
            moved_id = queue->ChipId[src];
            queue->ChipId[dst] = moved_id;
            dst = src;
        } while (moved_id != CHIP_QUEUE_END);

        merge_target = (ChipStatusMerge *)&queue->ChipId[dst + 1];
    }
}

/* processChipCommandQueue_8029224(r3 = target object) — no outputs, clobbers r0–r3, flags, lr */
Next processChipCommandQueue_8029224(void) {
    process_chip_command_queue(G(ChipFlagMergeRecord, R3));
    RETURN_TO_CALLER();
}

/* ── custMenu_formProgramAdvance_80292CC ── */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_getChip8021DA8_sub_80292CC_result *call_getChip8021DA8_sub_80292CC(u32 which_chip) {
    return G(Rec_getChip8021DA8_sub_80292CC_result, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 chip_effect_dispatch(u32 which_chip, u32 arg);

enum {
    HAND_SLOTS = 6,         /* entries in each of the hand's arrays */
    HAND_END = 0xFFFF,      /* chip id that terminates the hand */
    CHIP_FLAG_INHERITED = 1 /* flag bit a Program Advance takes over from its chips */
};

/* The hand is a set of parallel halfword arrays; layout as this function uses it. */
typedef struct {
    u16 chipId[HAND_SLOTS];
    u16 damage[HAND_SLOTS]; /* value computed by the chip effect dispatcher */
    u8 pad_18[HAND_SLOTS * sizeof(u16)];
    u16 extra[HAND_SLOTS]; /* byte 6 of the chip's data */
    u8 pad_30[HAND_SLOTS * sizeof(u16)];
    u16 flags[HAND_SLOTS];
} ChipHand;

/* Program Advance: the `used` chips at the start of a run are replaced by the single chip
 * `chipId`, and the rest of the hand moves up behind it. */
void form_program_advance(u32 chipId, u32 handOffset, u32 used) {
    /* handOffset is a byte offset into the hand data */
    ChipHand *hand = (ChipHand *)&dword_2033000[handOffset / sizeof(u16)];
    u32 src = used;
    u32 dst;
    u32 slot = 1;
    u32 remaining = used - 1;
    u16 movedId;

    /* the new chip takes the first slot */
    hand->chipId[0] = chipId;
    hand->damage[0] = chip_effect_dispatch(chipId, eToolkit.BattleStatePtr->PlayerSide);
    hand->extra[0] = call_getChip8021DA8_sub_80292CC(chipId)->unk_06;

    /* it inherits the flag bit of every other chip used */
    do {
        hand->flags[0] |= hand->flags[slot] & CHIP_FLAG_INHERITED;
        slot++;
    } while (--remaining != 0);

    /* move the chips after the used ones up, including the terminator */
    dst = 1;
    do {
        hand->flags[dst] = hand->flags[src];
        hand->damage[dst] = hand->damage[src];
        hand->extra[dst] = hand->extra[src];
        movedId = hand->chipId[src];
        hand->chipId[dst] = movedId;
        src++;
        dst++;
    } while (movedId != HAND_END);
}

/* custMenu_formProgramAdvance_80292CC(r0 = new chip id, r1 = hand offset, r2 = number of chips used) */
Next custMenu_formProgramAdvance_80292CC(void) {
    u32 savedR6 = R6; /* the original preserves r6 across its calls */
    form_program_advance(R0, R1, R2);
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── custMenu_countUsedChipQueueEntries_8029328 ── */
/* Bits of a list entry that make it count (bit 0 and the high byte are ignored). */
#define LIST_ENTRY_MASK 0xFE

/* A record in dword_2033000, layout as this function uses it: its halfword list. */
typedef struct {
    u8 pad_00[0x3C];
    u16 Entries[];
} UsedChipQueueRecord;

/* Count the entries with any of bits 1-7 set, among the first `length` halfwords
 * of the list in the record at byte offset `record_offset` into dword_2033000.
 * `length` must be nonzero: it is only tested after each entry. */
u32 count_used_list_entries(u32 record_offset, u32 length) {
    UsedChipQueueRecord *record = (UsedChipQueueRecord *)((u8 *)dword_2033000 + record_offset);
    u16 *entry = record->Entries;
    u32 used = 0;

    do {
        if (*entry & LIST_ENTRY_MASK) {
            used++;
        }
        entry++;
    } while (--length != 0);

    return used;
}

/* custMenu_countUsedChipQueueEntries_8029328(r1 = record offset, r2 = list length) -> r0 = count, r3 = entry mask */
Next custMenu_countUsedChipQueueEntries_8029328(void) {
    R0 = count_used_list_entries(R1, R2);
    R3 = LIST_ENTRY_MASK; /* the original leaves its mask in r3 */
    RETURN_TO_CALLER();
}

/* ── battle_queueEmotionRequestSetPending_8029344 ── */
/* Declarations of the game functions it calls. */
u32 navi_stat_with_bonus_saturated(u32 stat_slot);
BattleEmotion battle_getActorEmotion(Rec_battle_getActorEmotion_actor *actor);
void store_request_bytes(u32 value0, u32 value1, u32 value2);

/* Request codes sent to the request store. These are IDs with no existing name. */
enum {
    REQUEST_CODE_EMOTION_ONE = 0x18,    /* ID: request when the emotion id is 1 */
    REQUEST_CODE_NO_TRANSFORM = 0x0C,   /* ID: request when the transformation is 0 */
    REQUEST_CODE_TRANSFORM_BASE = 0x12, /* ID: base code for the other transformations */
    FIRST_TRANSFORM_OFFSET = 6          /* subtracted from the transformation before adding the base */
};

/* Look up the navi stat and the actor's emotion, pick a request code (one for
 * emotion id 1, one for no transformation, otherwise the base plus the
 * transformation's offset), store the request with the navi stat, and set the
 * request-pending byte. */
void queue_emotion_request(Rec_battle_getActorEmotion_actor *actor) {
    u32 navi_stat = navi_stat_with_bonus_saturated(0);
    BattleEmotion emotion = battle_getActorEmotion(actor);

    u32 request_code;
    if (emotion.emotion == 1) {
        request_code = REQUEST_CODE_EMOTION_ONE;
    } else if (emotion.transformation == 0) {
        request_code = REQUEST_CODE_NO_TRANSFORM;
    } else {
        request_code = REQUEST_CODE_TRANSFORM_BASE + (emotion.transformation - FIRST_TRANSFORM_OFFSET);
    }

    store_request_bytes(request_code, 0, navi_stat);
    byte_20349B0 = 1;
}

/* battle_queueEmotionRequestSetPending_8029344: r5 = actor; every other register it touches is
 * restored to its entry value, as the original's pop does. */
Next battle_queueEmotionRequestSetPending_8029344(void) {
    u32 saved0 = R0, saved1 = R1, saved2 = R2, saved3 = R3, saved4 = R4, saved6 = R6;
    queue_emotion_request(G(Rec_battle_getActorEmotion_actor, R5));
    R0 = saved0, R1 = saved1, R2 = saved2, R3 = saved3, R4 = saved4, R6 = saved6;
    RETURN_TO_CALLER();
}

/* ── battle_queueEmotionSpriteRequestBit_802937A ── */
u32 navi_stat_with_bonus_saturated(u32 stat_slot);
/* generated wrapper: battle_getNaviStatWithBonusSaturated calls its typed function navi_stat_with_bonus_saturated directly (C values, no guest registers) */
static inline u32 call_battle_getNaviStatWithBonusSaturated_sub_802937A(u32 stat_slot) {
    return navi_stat_with_bonus_saturated(stat_slot);
}

void store_request_bytes(u32 value0, u32 value1, u32 value2);
/* generated wrapper: storeRequestBytes_8015952 calls its typed function store_request_bytes directly (C values, no guest registers) */
static inline void call_storeRequestBytes_8015952_sub_802937A(u32 value0, u32 value1, u32 value2) {
    store_request_bytes(value0, value1, value2);
}

BattleEmotion battle_getActorEmotion(Rec_battle_getActorEmotion_actor *actor);

/* battle_queueEmotionSpriteRequestBit_802937A: emotion sprite request.
 * Reads the actor's emotion state. The sprite base is 6, or 0x12 when the
 * transformation value (signed) is 11 or more. Requests the sprite with the navi
 * stat as the extra argument, then sets bit (variant + 5) in the emotion request
 * bitmask.
 *
 * The caller's values are all left as they were on entry, so they are passed
 * in and returned unchanged. */

enum {
    FIRST_ALTERNATE_TRANSFORMATION = 11, /* from this transformation on, the second sprite base is used */
    SPRITE_BASE_LOW = 6,                 /* sprite base below that transformation */
    SPRITE_BASE_HIGH = 0x12,             /* sprite base from that transformation on */
    FIRST_EMOTION_BIT = 5,               /* request bit used by sprite variant 0 */
    NAVI_STAT_SLOT = 1,                  /* bonus slot for the navi stat lookup */
    BITMASK_BITS = 32                    /* width of the request bitmask */
};

/* Values the caller gets back exactly as it passed them. */

caller_values queue_emotion_sprite(caller_values kept, S20364C0 *actor) {
    /* The transformation decides which sprite base is used. */
    BattleEmotion state = battle_getActorEmotion((Rec_battle_getActorEmotion_actor *)actor);
    u32 base;
    if ((s32)state.transformation < FIRST_ALTERNATE_TRANSFORMATION) {
        base = SPRITE_BASE_LOW;
    } else {
        base = SPRITE_BASE_HIGH;
    }

    /* The navi stat is the extra argument for the sprite request. */
    u32 navi_stat = call_battle_getNaviStatWithBonusSaturated_sub_802937A(NAVI_STAT_SLOT);

    call_storeRequestBytes_8015952_sub_802937A(actor->EmotionSpriteVariant + base, 0, navi_stat);

    /* Set the bit for this variant. Only the low byte of the index counts, and
     * an index past the end of the mask sets nothing. */
    u32 shift = (actor->EmotionSpriteVariant + FIRST_EMOTION_BIT) & 0xFF;
    u32 bit;
    if (shift < BITMASK_BITS) {
        bit = 1u << shift;
    } else {
        bit = 0;
    }
    dword_20349A0 |= bit;

    return kept;
}

/* battle_queueEmotionSpriteRequestBit_802937A(r5 = actor; r0-r5 end as on entry) */
Next battle_queueEmotionSpriteRequestBit_802937A(void) {
    caller_values kept = queue_emotion_sprite((caller_values){R0, R1, R2, R3, R4, G(S20364C0, R5)}, G(S20364C0, R5));
    R0 = kept.first;
    R1 = kept.second;
    R2 = kept.third;
    R3 = kept.fourth;
    R4 = kept.fifth;
    R5 = (u32)(uintptr_t)kept.actor_addr;
    RETURN_TO_CALLER();
}

/* ── custMenu_storeRequestFromCursorPhase_80293B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_request_bytes(u32 value0, u32 value1, u32 value2);
/* generated wrapper: storeRequestBytes_8015952 calls its typed function store_request_bytes directly (C values, no guest registers) */
static inline void call_storeRequestBytes_8015952_sub_80293B0(u32 value0, u32 value1, u32 value2) {
    store_request_bytes(value0, value1, value2);
}

/* layout as this function uses it: only the request counter is known */

enum {
    TRANSFORM_CROSS_BEAST_BASE = 0xD, /* transformation id base: cross beasts from a cross */
    TRANSFORM_REQUEST_KIND = 3        /* last argument of this transformation request */
};

/* Custom menu: request the transformation picked by the cursor phase
 * (base id + phase - 1), then count the request in the state object. */
void advance_cursor_anim(S20364C0 *anim, CursorRequestRecord *state) {
    u32 phase = anim->CursorAnimPhase;
    call_storeRequestBytes_8015952_sub_80293B0(phase - 1 + TRANSFORM_CROSS_BEAST_BASE, 0, TRANSFORM_REQUEST_KIND);
    state->RequestCount++;
}

/* custMenu_storeRequestFromCursorPhase_80293B0(r3 = state object, r5 = animation object). The original's
 * push/pop restores r0-r4 to their entry values, so the call's argument
 * registers r0-r2 are saved here and written back before returning. */
Next custMenu_storeRequestFromCursorPhase_80293B0(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2;
    advance_cursor_anim(G(S20364C0, R5), G(CursorRequestRecord, R3));
    R0 = saved_r0;
    R1 = saved_r1;
    R2 = saved_r2;
    RETURN_TO_CALLER();
}

/* ── custom_resetSelectedChipState_80293F8 ── */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_sub_80293F8(void) {
    return get_battle_mode();
}

ActiveChipLoc locate_active_chip(u32 slot);

enum {
    CHIP_KIND_ACTIVE = 0, /* entry whose in-flight state is reset */
    CHIP_KIND_LINKED = 2  /* entry that points on to another active-chip slot */
};

/* Active-chip list entry, layout as this function uses it */
typedef struct {
    u8 kind;
    u8 pad_01[3];
    u8 linkOrFlags; /* linked: slot of the real entry; active: bit 0 = chip is firing */
    u8 pad_05[3];
    u16 *hitCounter;
} SelectedActiveChip;

/* Walk the selected-chip list of the chip-select HUD and look up each entry's active-chip record,
 * following a linked record when the battle mode is 1. For each active chip: clear the battle's
 * pending regular chip if the chip is firing, write -1 to its hit counter and, while the battle has
 * a tag chip pair, lower the tag chip folder index. */
ChipWalkResult walk_selected_chips(S20364C0 *chips_base, u32 tag_value) {
    u32 count = chips_base->NumChipsSelected;
    u32 i = 0;

    while (count != 0) {
        u32 slot = (&chips_base->Unk_48)[i];
        SelectedActiveChip *chip = (SelectedActiveChip *)locate_active_chip(slot).entry;
        u32 kind = chip->kind;

        if (kind == CHIP_KIND_LINKED) {
            /* linked chip: only followed in battle mode 1 */
            if (call_GetBattleMode_sub_80293F8() != 1) {
                i++;
                count--;
                continue;
            }
            chip = (SelectedActiveChip *)locate_active_chip(chip->linkOrFlags).entry;
            kind = chip->kind;
        }

        if (kind == CHIP_KIND_ACTIVE) {
            if (chip->linkOrFlags & 1) {
                eToolkit.BattleStatePtr->RegularChipPending = 0;
            }

            *chip->hitCounter = -1;

            BattleState *battle = eToolkit.BattleStatePtr;
            tag_value = battle->HasTagChipPair;
            if (tag_value != 0) {
                tag_value = battle->TagChipFolderIndex - 1;
                battle->TagChipFolderIndex = tag_value;
            }
        }

        i++;
        count--;
    }

    ChipWalkResult result = {tag_value};
    return result;
}

Next custom_resetSelectedChipState_80293F8(void) {
    ChipWalkResult res = walk_selected_chips(G(S20364C0, R5), R3);
    R3 = res.tag_value;
    /* r4, r6, r7 preserved by the original's push/pop – left unchanged */
    RETURN_TO_CALLER();
}

/* ── battle_compactFolderChipList_802945A ── */
/* Folder chip list: 30 halfword slots, empty slots hold 0xFFFF (reads back as -1).
 * Note: bn6f_data.h declares eBattleFolder with 28 entries, but this list walks
 * all 30 slots, as the original does. Check the declared size against the RAM layout. */
#define FOLDER_SLOT_COUNT 30
#define FOLDER_EMPTY_SLOT 0xFFFF

/* Pack the filled chip slots of the folder list to the front, keeping their
 * order, then fill the freed slots at the end with the empty marker. */
void compact_folder_chip_list(void) {
    u32 write_index = 0;

    /* Walk every slot; keep the ones that are not empty. */
    for (u32 read_index = 0; read_index < FOLDER_SLOT_COUNT; read_index++) {
        u16 chip = eBattleFolder[read_index];
        if (chip != FOLDER_EMPTY_SLOT) {
            eBattleFolder[write_index] = chip;
            write_index++;
        }
    }

    /* Mark the remaining slots as empty. */
    for (; write_index < FOLDER_SLOT_COUNT; write_index++) {
        eBattleFolder[write_index] = FOLDER_EMPTY_SLOT;
    }
}

/* battle_compactFolderChipList_802945A: no register inputs beyond lr; returns to caller. */
Next battle_compactFolderChipList_802945A(void) {
    compact_folder_chip_list();
    RETURN_TO_CALLER();
}

/* ── sub_8029488 ── */
/*
 * sub_8029488: Proposed name: battle_folderRotateTripleStep_8029488. Steps through a list of battle folder
 * entries by rotating a three-entry window, and stops when the list ends or an empty slot is reached.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08029488-080294E0
 * THUMB, bn6f asm03_0.s:7197). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8029488_typed) */
static Next L_sub_8029488(void) {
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
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08029488: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0802948A: mov r4, r10 */
    r4 = r10;
    /* 0802948C: ldr r4, [r4,#oToolkit_BattleStatePtr] */
    r4 = LD32(r4 + oToolkit_BattleStatePtr);
    /* 0802948E: mov r0, #0x44 */
    r0 = 0x44;
    /* 08029490: ldrb r0, [r4,r0] */
    r0 = LD8(r4 + r0);
    /* 08029492: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080294DE;
    }
    /* 08029494: beq locret_80294DE */
    /* 08029496: mov r0, #0x45 */
    r0 = 0x45;
    /* 08029498: ldrb r6, [r4,r0] */
    r6 = LD8(r4 + r0);
    /* 0802949A: ldrb r1, [r5,#6] */
    r1 = LD8(r5 + 6);
    /* 0802949C: sub r2, r1, #1 */
    r2 = r1 - 1;
    /* 0802949E: cmp r6, r2 */
    if (r6 == r2) {
        goto L_080294A8;
    }
    /* 080294A0: beq loc_80294A8 */
    /* 080294A2: cmp r6, r2 */
    if ((s32)r6 < (s32)r2) {
        goto L_080294D8;
    }
    /* 080294A4: blt loc_80294D8 */
    /* 080294A6: b locret_80294DE */
    goto L_080294DE;
L_080294A8:;
    /* 080294A8: ldr r3, off_8029510 // =eBattleFolder */
    r3 = A_eBattleFolder;
    /* 080294AA: lsl r6, r6, #1 */
    r6 = (r6 << 1);
    /* 080294AC: add r3, r3, r6 */
    r3 = r3 + r6;
    /* 080294AE: mov r7, #4 */
    r7 = 4;
    /* 080294B0: ldrsh r0, [r3,r7] */
    r0 = LDS16(r3 + r7);
    /* 080294B2: mov r1, #0 */
    r1 = 0;
    /* 080294B4: sub r1, #1 */
    r1 = r1 - 1;
    /* 080294B6: cmp r0, r1 */
    if (r0 == r1) {
        goto L_080294D8;
    }
    /* 080294B8: beq loc_80294D8 */
    /* 080294BA: mov r7, #0 */
    r7 = 0;
    /* 080294BC: ldrsh r1, [r3,r7] */
    r1 = LDS16(r3 + r7);
    /* 080294BE: mov r7, #2 */
    r7 = 2;
    /* 080294C0: ldrsh r2, [r3,r7] */
    r2 = LDS16(r3 + r7);
    /* 080294C2: mov r7, #0 */
    r7 = 0;
    /* 080294C4: strh r0, [r3,r7] */
    ST16(r3 + r7, r0);
    /* 080294C6: mov r7, #2 */
    r7 = 2;
    /* 080294C8: strh r1, [r3,r7] */
    ST16(r3 + r7, r1);
    /* 080294CA: mov r7, #4 */
    r7 = 4;
    /* 080294CC: strh r2, [r3,r7] */
    ST16(r3 + r7, r2);
    /* 080294CE: mov r0, #0x45 */
    r0 = 0x45;
    /* 080294D0: ldrb r1, [r4,r0] */
    r1 = LD8(r4 + r0);
    /* 080294D2: add r1, #1 */
    r1 = r1 + 1;
    /* 080294D4: strb r1, [r4,r0] */
    ST8(r4 + r0, r1);
    /* 080294D6: b locret_80294DE */
    goto L_080294DE;
L_080294D8:;
    /* 080294D8: mov r0, #0x44 */
    r0 = 0x44;
    /* 080294DA: mov r1, #0 */
    r1 = 0;
    /* 080294DC: strb r1, [r4,r0] */
    ST8(r4 + r0, r1);
L_080294DE:;
    /* 080294DE: pop {r4,r6,r7,pc} */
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
static void sub_8029488_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8029488);
    LR = return_address;
}

/*
 * sub_8029488(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8029488(void) {
    sub_8029488_typed(R5);
    return DONE;
}

/* ── battle_refillFolderFromDiscardPile ── */
enum { FOLDER_SLOTS = 30, EMPTY_FOLDER_SLOT = -1 };

/* The discard pile inside S20364C0 (a gap in the header struct); layout as this function uses it. */
typedef struct {
    u8 pad_00[0x60];
    u16 DiscardPile[]; /* the discarded cards, S20364C0.DiscardCount of them */
} DiscardPileRecord;

/* Move cards from the discard pile back into the empty slots of the battle folder,
 * newest discard first. The pile and its count are left as they are.
 * The first pass runs even when the count is 0 (it then reads the halfword just
 * before the pile), as in the original. */
void refill_folder_from_discard_pile(S20364C0 *owner) {
    DiscardPileRecord *pile = (DiscardPileRecord *)owner;
    s32 remaining = owner->DiscardCount;

    do {
        /* put this discarded card in the first empty folder slot, if there is one */
        for (s32 slot = 0; slot < FOLDER_SLOTS; slot++) {
            if ((s16)eBattleFolder[slot] == EMPTY_FOLDER_SLOT) {
                eBattleFolder[slot] = pile->DiscardPile[remaining - 1];
                break;
            }
        }
        remaining--;
    } while (remaining > 0);
}

/* battle_refillFolderFromDiscardPile(r5 = struct holding the discard pile) */
Next battle_refillFolderFromDiscardPile(void) {
    refill_folder_from_discard_pile(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_enterLoc802952AWithFlag1_8029514 ── */
ComboMatch match_chip_combo_alternate(const s16 *chips, u32 seen_word, u32 pattern_in);

/* battle_enterLoc802952AWithFlag1_8029514(r0 = chip list, r1 = seen argument) -> r0 (r1-r3 scratch):
 * match the selected chips against the alternate pattern table */
Next battle_enterLoc802952AWithFlag1_8029514(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ComboMatch match = match_chip_combo_alternate(G(s16, R0), R1, R3);
    R0 = match.result, R1 = match.chip;
    R2 = match.combo_length, R3 = match.combo_pattern;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── custMenu_matchChipComboPattern ── */
u32 mark_id_if_new(u32 id, u32 wordIndex);
void apply_pack_and_set_flag(u32 packIndex);
SeqScanResult scan_chip_sequence(u32 count, const u16 *recipe, const u16 *chip_ids, u32 offset);
HalfwordMatchResult match_halfword_pattern_entry(u32 count, const u16 *record, const u16 *run, u32 run_offset);

enum {
    COMBO_FRAME_SIZE = 0x20, /* locals of the function */
    COMBO_MAX_CHIPS = 5,
    COMBO_MIN_CHIPS = 3,
    CHIP_ID_MASK_custMenu_matchChipComboPattern = 0x1FF, /* a selected chip is its id in the low bits ... */
    CHIP_CODE_SHIFT = 9,                                 /* ... with its code above them */
    MATCH_SEQUENCE = 0,                                  /* pattern checked by the chip sequence scan */
    MATCH_HALFWORDS = 4                                  /* pattern checked halfword by halfword */
};

/* The matcher's working buffer (layout as this function uses it). */
typedef struct {
    u16 ids[COMBO_MAX_CHIPS];
    u16 codes[COMBO_MAX_CHIPS];
    u8 pad_14[4];
    u32 seen_word;     /* word index handed to the "mark seen" call */
    u32 use_alt_table; /* nonzero: use the alternate pattern table */
} ComboFrame;

/* Find the first chip combo that matches the selected chips and apply it.
 * `chips` is a -1 terminated list of up to 5 chips. */
static ComboMatch match_chip_combo(ComboFrame *frame, const s16 *chips, u32 seen_word, u32 length_in, u32 pattern_in,
                                   const ComboPatternRef *normal_table, const ComboPatternRef *alt_table) {
    ComboMatch match;
    u32 count = 0;
    u32 first = 0;

    match.result = 0;
    match.chip = 0;
    match.combo_length = length_in;
    match.combo_pattern = pattern_in;

    frame->seen_word = seen_word;

    /* split each chip into id and code */
    do {
        s32 chip = chips[count];
        match.chip = chip;
        if (chip == -1) {
            break;
        }
        match.combo_length = (u32)chip >> CHIP_CODE_SHIFT;
        match.chip = chip & CHIP_ID_MASK_custMenu_matchChipComboPattern;
        frame->ids[count] = match.chip;
        frame->codes[count] = match.combo_length;
        count++;
    } while (count != COMBO_MAX_CHIPS);

    if (count < COMBO_MIN_CHIPS) {
        return match;
    }

    /* try every pattern, then again without the first remaining chip */
    do {
        const ComboPatternRef *list = normal_table;
        if (frame->use_alt_table != 0) {
            list = alt_table;
        }

        for (;; list++) {
            const ComboPattern *pattern = *list;
            u32 length;
            u32 found = 0;

            match.combo_pattern = (uintptr_t)pattern;
            if (pattern == NULL) {
                break;
            }

            length = pattern->length;
            match.combo_length = length;
            if (count < length) {
                continue;
            }

            switch (pattern->matcher) {
            case MATCH_SEQUENCE: {
                SeqScanResult scan =
                    scan_chip_sequence(length, (const u16 *)pattern, &frame->ids[first], first * sizeof(u16));
                found = scan.result_chip;
                match.chip = scan.scan_value;
                break;
            }
            case MATCH_HALFWORDS: {
                HalfwordMatchResult entry =
                    match_halfword_pattern_entry(length, (const u16 *)pattern, &frame->ids[first], first * sizeof(u16));
                found = entry.value;
                match.chip = entry.detail;
                break;
            }
            default: /* no such matcher */
                break;
            }

            if (found != 0) {
                u32 new_id = mark_id_if_new(found, frame->seen_word);
                if (new_id != 0) {
                    match.result = new_id;
                    /* the alternate table with a nonzero seen word only reports the match */
                    if (frame->use_alt_table == 0 || frame->seen_word == 0) {
                        apply_pack_and_set_flag(new_id);
                    }
                    return match;
                }
            }
        }

        first++;
        count--;
    } while (count >= COMBO_MIN_CHIPS);

    return match;
}

/* Match the selected chips against the normal pattern table. */
ComboMatch match_chip_combo_default(const s16 *chips, u32 seen_word, u32 pattern_in,
                                    const ComboPatternRef *normal_table, const ComboPatternRef *alt_table) {
    ComboFrame frame = {0};

    frame.use_alt_table = 0;
    return match_chip_combo(&frame, chips, seen_word, 0, pattern_in, normal_table, alt_table);
}

/* Match the selected chips against the alternate pattern table. */
ComboMatch match_chip_combo_alternate(const s16 *chips, u32 seen_word, u32 pattern_in) {
    ComboFrame frame = {0};

    frame.use_alt_table = 1;
    return match_chip_combo(&frame, chips, seen_word, 1, pattern_in, (const ComboPatternRef *)(uintptr_t)A_off_802BCB0,
                            (const ComboPatternRef *)(uintptr_t)A_off_802BC60);
}

/* custMenu_matchChipComboPattern(r0 = chip list, r1 = seen argument) -> r0 (r1-r3 scratch) */
Next custMenu_matchChipComboPattern(void) {
    ComboMatch match = match_chip_combo_default(G(s16, R0), R1, R3, G(ComboPatternRef, A_off_802BCB0),
                                                G(ComboPatternRef, A_off_802BC60));
    R0 = match.result;
    R1 = match.chip;
    R2 = match.combo_length;
    R3 = match.combo_pattern;
    RETURN_TO_CALLER();
}

/* Entry with the frame already built (r7) and the table choice already stored in it. */
/* register form: releases the locals of the guest frame before popping r4-r7 and lr */
Next loc_802952A(void) {
    ComboMatch match = match_chip_combo(G(ComboFrame, R7), G(s16, R0), R1, R2, R3, G(ComboPatternRef, A_off_802BCB0),
                                        G(ComboPatternRef, A_off_802BC60));
    R0 = match.result;
    R1 = match.chip;
    R2 = match.combo_length;
    R3 = match.combo_pattern;
    SP += COMBO_FRAME_SIZE;
    RETURN_POP_FRAME(0xF0);
}

/* ── battle_scanChipSeq_80295C8 ── */
/* Checks whether the chips at a position in the battle buffer complete a recipe:
 * `count` chip IDs in a row must all equal the recipe's first chip, and their codes
 * (a later list in the same buffer), read from last to first, must step down by one
 * each. At most one '*' code may stand in, and the run must not go below code 0.
 * Returns the recipe's resulting chip and the start position, or 0 on failure. */

enum {
    RECIPE_RESULT_CHIP = 1,   /* recipe entry: chip produced by the combination */
    RECIPE_FIRST_CHIP = 2,    /* recipe entry: chip ID every slot must match */
    CODE_GAP_SLOTS = 4,       /* entries from the end of the matched IDs to the last code */
    CHIP_CODE_ASTERISK = 26,  /* wildcard chip code */
    PREV_CODE_TO_EXPECTED = 2 /* from the preceding code to one above the wildcard's value */
};

SeqScanResult scan_chip_sequence(u32 count, const u16 *recipe, const u16 *chip_ids, u32 offset) {
    u32 target = recipe[RECIPE_FIRST_CHIP];
    const u16 *cursor = chip_ids;

    /* First pass: all `count` chip IDs must be the target chip */
    u32 remaining = count;
    do {
        u32 chip_id = *cursor;
        if (chip_id != target) {
            return (SeqScanResult){0, target};
        }
        cursor++;
    } while (--remaining != 0);

    /* Move to the last chip code; `expected` is one above the code due next */
    cursor += CODE_GAP_SLOTS;
    u32 expected = *cursor + 1;
    u32 wildcard_count = 0;

    /* Second pass: walk the codes backwards, checking that they descend */
    u32 iterations = count;
    do {
        u32 code = *cursor;
        if (code == CHIP_CODE_ASTERISK) {
            /* A wildcard in the last slot: take the expected value from the code before it */
            if (wildcard_count == 0 && expected == CHIP_CODE_ASTERISK + 1) {
                expected = cursor[-1] + PREV_CODE_TO_EXPECTED;
            }
            code = expected - 1;
            wildcard_count++;
        }
        expected--;
        if (expected != code) {
            return (SeqScanResult){0, code};
        }
        cursor--;
    } while (--iterations != 0);

    /* At most one wildcard, and the codes must not go below 0 */
    u32 last_code = *chip_ids; /* placeholder-free: see below */
    (void)last_code;
    if ((s32)wildcard_count > 1) {
        return (SeqScanResult){0, expected};
    }
    if ((s32)expected < 0) {
        return (SeqScanResult){0, expected};
    }

    /* Success: return the resulting chip and the start position */
    u32 result_chip = recipe[RECIPE_RESULT_CHIP];
    return (SeqScanResult){result_chip, offset};
}

/* battle_scanChipSeq_80295C8(r2 = count, r3 = data_ptr, r6 = buffer_offset, r7 = buffer_base) -> r0, r1 */
Next battle_scanChipSeq_80295C8(void) {
    SeqScanResult res = scan_chip_sequence(R2, G(u16, R3), G(u16, R7 + R6), R6);
    R0 = res.result_chip;
    R1 = res.scan_value;
    RETURN_TO_CALLER();
}

/* ── matchHalfwordPatternEntry_802961A ── */
/* Positions, in halfwords, within a pattern record. */
enum {
    RECORD_VALUE_INDEX = 1,  /* the value the record yields on a full match */
    RECORD_PATTERN_INDEX = 2 /* first halfword of the pattern to compare */
};

/* Outcome of comparing a buffer run against a pattern record. */

/* Compares `count` halfwords of the buffer run (found `run_offset` bytes into
 * the buffer) against the record's pattern. */
HalfwordMatchResult match_halfword_pattern_entry(u32 count, const u16 *record, const u16 *run, u32 run_offset) {
    HalfwordMatchResult result;
    const u16 *expected = &record[RECORD_PATTERN_INDEX];
    u32 remaining = count;

    /* The loop runs at least once and wraps on a zero count,
     * so it tests the decremented count. */
    do {
        u32 actual_halfword = *run;
        u32 expected_halfword = *expected;

        if (actual_halfword != expected_halfword) {
            result.value = 0;
            result.detail = expected_halfword;
            return result;
        }

        expected++;
        run++;
        remaining--;
    } while (remaining != 0);

    result.value = record[RECORD_VALUE_INDEX];
    result.detail = run_offset;
    return result;
}

/* matchHalfwordPatternEntry_802961A(r2 = count, r3 = record, r6 = run offset,
 * r7 = buffer base) -> r0, r1. r2, r4 and r7 are restored on return. */
Next matchHalfwordPatternEntry_802961A(void) {
    HalfwordMatchResult match = match_halfword_pattern_entry(R2, G(u16, R3), G(u16, R7 + R6), R6);
    R0 = match.value;
    R1 = match.detail;
    RETURN_TO_CALLER();
}

/* ── encryption_applyPackAndSetEventFlag_802963C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void encryption_apply_pack_byte(u32 index);
/* generated wrapper: encryption_applyPack_8006e70 calls its typed function encryption_apply_pack_byte directly (C values, no guest registers) */
static inline void call_encryption_applyPack_8006e70(u32 index) {
    encryption_apply_pack_byte(index);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

/* Event flag number = index - 0x140 + 0x1F60 */
#define PACK_INDEX_BASE 0x140
#define PACK_FLAG_BASE  0x1F60

/* Apply the encryption pack for this index and set its matching event flag. */
void apply_pack_and_set_flag(u32 packIndex) {
    call_encryption_applyPack_8006e70(packIndex);
    call_SetEventFlag(packIndex - PACK_INDEX_BASE + PACK_FLAG_BASE);
}

/* encryption_applyPackAndSetEventFlag_802963C(r0 = pack index); r0-r3 are returned unchanged */
Next encryption_applyPackAndSetEventFlag_802963C(void) {
    u32 packIndex = R0, savedR1 = R1, savedR2 = R2, savedR3 = R3;
    apply_pack_and_set_flag(packIndex);
    R0 = packIndex;
    R1 = savedR1;
    R2 = savedR2;
    R3 = savedR3;
    RETURN_TO_CALLER();
}

/* ── custMenu_markIdSeenIfNew_8029652 ── */
/* IDs tracked by this bitfield are numbered from here. */
#define FIRST_TRACKED_ID 0x140

enum { SEEN_FLAGS_PER_BYTE = 8 };

/* Mark `id` as seen in the bitfield that starts at word `wordIndex` of dword_203CA48.
 * Returns `id` if it was newly marked, or 0 if its bit was already set. */
u32 mark_id_if_new(u32 id, u32 wordIndex) {
    u8 *seenBytes = (u8 *)&dword_203CA48;
    u32 bitNumber = id - FIRST_TRACKED_ID;
    u32 byteIndex = (wordIndex << 2) + (bitNumber >> 3);
    u32 mask = 1u << (bitNumber & (SEEN_FLAGS_PER_BYTE - 1));
    u32 bits = seenBytes[byteIndex];

    if (bits & mask) {
        return 0;
    }

    seenBytes[byteIndex] = bits | mask;
    return id;
}

/* custMenu_markIdSeenIfNew_8029652(r0 = id, r1 = bitfield word index) -> r0 */
Next custMenu_markIdSeenIfNew_8029652(void) {
    R0 = mark_id_if_new(R0, R1);
    RETURN_TO_CALLER();
}

/* ── customScreen_shuffleBattleFolderStep_8029688 ── */
/* prototype of the callee */
ActiveChipLoc locate_active_chip(u32 slot);

u32 shuffle_hword_list(u16 *list, u32 count, u32 divisor);
/* generated wrapper: ShuffleHwordList_SecondaryRNG calls its typed function shuffle_hword_list directly (C values, no guest registers) */
static inline void call_ShuffleHwordList_SecondaryRNG(u16 *list, u32 divisor, u32 count) {
    shuffle_hword_list(list, count, divisor);
}

enum {
    ACTIVE_SLOT_STATE_FIXED = 2, /* slot state that keeps the chip in place */
    ACTIVE_SLOT_FLAG_FIXED = 1,  /* flag bit that keeps the chip in place */
    TAG_PAIR_SLOTS_customScreen_shuffleBattleFolderStep_8029688 =
        2 /* folder slots taken by the tag chip and the one after it */
};

/* Active-chip entry, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 pad_01[3];
    u8 flags;
    u8 pad_05[2];
    u8 state;
} ActiveChipSlot_customScreen_shuffleBattleFolderStep_8029688;

/* An active-chip slot takes part in the shuffle unless its state or its flag keeps it in place. */
static bool active_slot_is_shuffled(const ActiveChipSlot_customScreen_shuffleBattleFolderStep_8029688 *chip) {
    return chip->state != ACTIVE_SLOT_STATE_FIXED && !(chip->flags & ACTIVE_SLOT_FLAG_FIXED);
}

/* Walk the first `active` chip locations. Each one whose first byte is 0 takes up a folder slot;
 * the shufflable ones are copied folder -> list (gathering) or list -> folder (writing back).
 * Returns how many chips were copied. */
static u32 copy_active_slots(u16 **folder, u16 *list, u32 active, bool gathering) {
    u32 copied = 0;

    for (u32 i = 0; i < active; i++) {
        const ActiveChipSlot_customScreen_shuffleBattleFolderStep_8029688 *chip =
            (const ActiveChipSlot_customScreen_shuffleBattleFolderStep_8029688 *)locate_active_chip(i).entry;

        if (chip->unk_00 != 0) {
            continue;
        }
        if (active_slot_is_shuffled(chip)) {
            if (gathering) {
                *list = **folder;
            } else {
                **folder = *list;
            }
            list++;
            copied++;
        }
        (*folder)++;
    }
    return copied;
}

/* Same copy for the rest of the folder. The tag chip slot (if any) and the one after it
 * stay where they are. Returns how many chips were copied. */
static u32 copy_remaining_slots(u16 **folder, u16 *list, s32 remaining, u32 tag_slot, bool gathering) {
    u32 copied = 0;

    if (remaining <= 0) {
        return 0;
    }
    do {
        if (tag_slot != 0 && &eBattleFolder[tag_slot] == *folder) {
            *folder += TAG_PAIR_SLOTS_customScreen_shuffleBattleFolderStep_8029688;
            remaining -= TAG_PAIR_SLOTS_customScreen_shuffleBattleFolderStep_8029688;
        } else {
            if (gathering) {
                *list = **folder;
            } else {
                **folder = *list;
            }
            (*folder)++;
            list++;
            copied++;
            remaining--;
        }
    } while (remaining != 0);
    return copied;
}

/* Shuffle the battle folder, using the secondary RNG.
 * `hand` holds the folder size (+5) and the number of active chips (+6).
 * `count` is only used as the starting list length when there are no active chips. */
void shuffle_battle_folder(u32 count, S20364C0 *hand) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 tag_slot = 0;
    if (battle_state->HasTagChipPair != 0) {
        tag_slot = battle_state->TagChipFolderIndex;
    }

    /* Gather the shufflable chips into the scratch list. */
    u16 *folder = eBattleFolder;
    u16 *list = dword_2033000;
    u32 active = hand->Unk_06;
    if (active != 0) {
        count = copy_active_slots(&folder, list, active, true);
        list += count;
    }
    s32 remaining = hand->Unk_05 - hand->Unk_06;
    count += copy_remaining_slots(&folder, list, remaining, tag_slot, true);

    if (count == 0) {
        return;
    }
    call_ShuffleHwordList_SecondaryRNG(dword_2033000, count, count);

    /* Write the shuffled chips back into the same folder slots. */
    list = dword_2033000;
    active = hand->Unk_06;
    if (active != 0) {
        folder = eBattleFolder;
        list += copy_active_slots(&folder, list, active, false);
    }
    remaining = hand->Unk_05 - hand->Unk_06;
    copy_remaining_slots(&folder, list, remaining, tag_slot, false);
}

/* customScreen_shuffleBattleFolderStep_8029688(r2 = list length if no active chips, r5 = hand data, r10 = toolkit) */
Next customScreen_shuffleBattleFolderStep_8029688(void) {
    shuffle_battle_folder(R2, G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── customScreen_buildShuffledChipList_8029788 ── */
u32 shuffle_hword_list(u16 *list, u32 count, u32 divisor);
/* generated wrapper: ShuffleHwordList_SecondaryRNG calls its typed function shuffle_hword_list directly (C values, no guest registers) */
static inline void call_ShuffleHwordList_SecondaryRNG_sub_8029788(u16 *list, u32 divisor, u32 count) {
    shuffle_hword_list(list, count, divisor);
}

ActiveChipLoc locate_active_chip(u32 slot);

enum {
    ACTIVE_CHIP_USED = 2,     /* entry state: the chip has been used up */
    ACTIVE_CHIP_DISABLED = 1, /* entry flag bit: the chip cannot return to the deck */
    TAG_PAIR_SLOTS = 2        /* folder slots skipped at the excluded tag chip */
};

/* Rebuild the list of folder chips at word_2036660 and shuffle it.
 * First come the chips of the active entries that can go back into the deck, then
 * the chips that are not active at all. */
void rebuild_and_shuffle_chip_list(S20364C0 *deck) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    /* Folder slot to leave out of the untouched chips (0 = none). */
    u32 excluded_slot = 0;
    if (battle_state->HasTagChipPair != 0) {
        excluded_slot = battle_state->TagChipFolderIndex;
    }

    u16 *folder_cursor = eBattleFolder;
    u16 *list = (u16 *)&word_2036660;
    u16 *list_cursor = list;
    u32 count = 0;

    /* Keep the chips of active entries that are still available. */
    u32 active_count = deck->Unk_06;
    for (u32 index = 0; index < active_count; index++) {

        const ActiveChipEntry *entry = locate_active_chip(index).entry;
        /* Entries with a non-zero first byte do not advance the folder cursor. */
        if (entry->unk_00 == 0) {
            if (entry->unk_07 != ACTIVE_CHIP_USED && (entry->unk_04 & ACTIVE_CHIP_DISABLED) == 0) {
                *list_cursor++ = *folder_cursor;
                count++;
            }
            folder_cursor++;
        }
    }
    u32 returned_count = count;

    /* Append the rest of the folder. */
    s32 left = deck->Unk_05 - deck->Unk_06;
    if (left > 0) {
        do {
            if (excluded_slot != 0 && folder_cursor == &eBattleFolder[excluded_slot]) {
                /* Reaching the excluded slot skips two folder entries. */
                folder_cursor += TAG_PAIR_SLOTS;
                left -= TAG_PAIR_SLOTS;
            } else {
                *list_cursor++ = *folder_cursor++;
                count++;
                left--;
            }
        } while (left != 0);
    }

    if (count == 0) {
        return;
    }

    /* The table gives how many leading chips form their own group: shuffle the
     * returned chips among themselves, then shuffle everything after that group. */
    u32 front_size = byte_80298C8[returned_count];
    if (front_size != 0) {
        call_ShuffleHwordList_SecondaryRNG_sub_8029788(list, returned_count, returned_count);
    }

    u32 rest_count = count - front_size;
    call_ShuffleHwordList_SecondaryRNG_sub_8029788(&list[front_size], rest_count, rest_count);
}

/* Build the shuffled chip list for the deck state; the saved registers are left unchanged. */
Next customScreen_buildShuffledChipList_8029788(void) {
    rebuild_and_shuffle_chip_list(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── customScreen_refillFolderFromShuffle_802983C ── */
/* Rebuilds the front of the battle folder (eBattleFolder, one halfword per chip) after a turn:
 * first it refills the places of the active chips, then it fills the rest of the open places,
 * both from the shuffled chip queue at word_2036660. */

ActiveChipLoc locate_active_chip(u32 slot);

enum {
    CHIP_KIND_STAYS = 2,   /* active chip of this kind keeps its folder place as it is */
    CHIP_FLAG_STAYS = 1,   /* flag bit: the chip keeps its folder place as it is */
    TAG_CHIP_PAIR_SIZE = 2 /* folder places taken by the reserved tag chip pair */
};

/* Returns the count of places left over: 0, or negative if there were more active chips
 * than places. */
s32 refill_battle_folder(Rec_refill_battle_folder_hand *hand) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 reserved_index = 0; /* 0 means nothing is reserved */
    if (battle_state->HasTagChipPair != 0) {
        reserved_index = battle_state->TagChipFolderIndex;
    }

    const u16 *next_chip = (const u16 *)&word_2036660;
    u16 *folder_slot = eBattleFolder;

    u32 active_count = hand->unk_06;
    for (u32 i = 0; i < active_count; i++) {
        /* the lookup gives the entry's address as a number */
        const ActiveChipEntry *chip = locate_active_chip(i).entry;
        if (chip->unk_00 != 0) { /* this entry has no folder place */
            continue;
        }
        if (chip->unk_07 != CHIP_KIND_STAYS && !(chip->unk_04 & CHIP_FLAG_STAYS)) {
            *folder_slot = *next_chip++;
        }
        folder_slot++;
    }

    s32 remaining = hand->unk_05 - hand->unk_06;
    if (remaining <= 0) {
        return remaining;
    }

    do {
        if (reserved_index != 0 && &eBattleFolder[reserved_index] == folder_slot) {
            /* step over the reserved pair */
            folder_slot += TAG_CHIP_PAIR_SIZE;
            remaining -= TAG_CHIP_PAIR_SIZE;
        } else {
            *folder_slot++ = *next_chip++;
            remaining--;
        }
    } while (remaining != 0);

    return remaining;
}

/* customScreen_refillFolderFromShuffle_802983C(r5 = hand data, r10 = toolkit) -> r3 = places left over */
Next customScreen_refillFolderFromShuffle_802983C(void) {
    R3 = (u32)refill_battle_folder(G(Rec_refill_battle_folder_hand, R5));
    RETURN_TO_CALLER();
}

/* ── battle_pushFifoRecordD796_80298D8 ── */
u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3);

#define RECORD_FIFO_REGION 0x40600000u
#define RECORD_TAG_D796    0xD796u

/* The last two words of every record pushed here. */
#define RECORD_WORD2 1
#define RECORD_WORD3 0

/* Push one 16-byte record for the object: its first word is the FIFO region
 * base plus the object's word at StepTimer2, followed by the tag 0xD796. */
void push_object_record(S20364C0 *object) {
    u32 record_address = RECORD_FIFO_REGION + object->StepTimer2;
    fifo_push_record16(record_address, RECORD_TAG_D796, RECORD_WORD2, RECORD_WORD3);
}

/* battle_pushFifoRecordD796_80298D8(r5 = object) -> r2 r3 (the record's last two words) */
Next battle_pushFifoRecordD796_80298D8(void) {
    push_object_record(G(S20364C0, R5));
    R2 = RECORD_WORD2;
    R3 = RECORD_WORD3;
    RETURN_TO_CALLER();
}

/* ── custMenu_80298F4 ── */
u32 tutorial_check_custom_screen(Rec_tutorial_check_custom_screen_battle_obj *battle_obj);
PrepResult get_prep_status(BattleObject *battle_obj, u32 aux_in);
u32 battleTutorial_pick_message(BattleState *battle_state);
TutorialEmotionCheck tutorialCheckEmotionMsg(BattleObject *actor);
u32 tutorial_hint_message_id(BattleObject *battle_object);

/* The steps of the first battle tutorial that can show a text while the custom screen is open. */
enum {
    CUST_TUTORIAL_STEP_START = 0,
    CUST_TUTORIAL_STEP_PREPARE = 1,
    CUST_TUTORIAL_STEP_MESSAGE = 3,
    CUST_TUTORIAL_STEP_EMOTION_A = 4,
    CUST_TUTORIAL_STEP_EMOTION_B = 5,
    CUST_TUTORIAL_STEP_CHIP_HINT = 6
};

enum { CUST_MENU_WAITS_FOR_TUTORIAL = 0x34 };

/* The script of the current step's text archive that shall play now, 0 for none. */
static u32 cust_menu_tutorial_script(S20364C0 *menu) {
    /* each check looks at the menu with its own layout */
    switch (menu->FirstBattleTutorialStep) {
    case CUST_TUTORIAL_STEP_START:
        return tutorial_check_custom_screen((Rec_tutorial_check_custom_screen_battle_obj *)menu);
    case CUST_TUTORIAL_STEP_PREPARE:
        return get_prep_status((BattleObject *)menu, 0).status;
    case CUST_TUTORIAL_STEP_MESSAGE:
        return battleTutorial_pick_message((BattleState *)menu);
    case CUST_TUTORIAL_STEP_EMOTION_A:
    case CUST_TUTORIAL_STEP_EMOTION_B:
        return tutorialCheckEmotionMsg((BattleObject *)menu).message;
    case CUST_TUTORIAL_STEP_CHIP_HINT:
        return tutorial_hint_message_id((BattleObject *)menu);
    default: /* step 2, and 0xFF after the tutorial, have no text */
        return 0;
    }
}

/* Start the tutorial text that the current step asks for, and let the custom screen wait for
 * it; the state to go back to is kept. Returns whether a text was started. */
u32 first_battle_tutorial_menu(S20364C0 *menu) {
    u32 script = cust_menu_tutorial_script(menu);
    if (script == 0) {
        return false;
    }
    chatbox_runScript_impl((u16 *)(uintptr_t)TextScriptFirstBattleTutorials[menu->FirstBattleTutorialStep], script);
    menu->Unk_0d = menu->CustMenuState;
    menu->CustMenuState = CUST_MENU_WAITS_FOR_TUTORIAL;
    menu->StateHandledAndCustMenuStep = 0;
    return true;
}

/* custMenu_80298F4(r5 = custom screen) -> r0 */
Next custMenu_80298F4(void) {
    R0 = first_battle_tutorial_menu(G(S20364C0, R5));
    RETURN_TO_CALLER();
}
