/*
 * battle/screen_effects.c
 * The battle message layer, the white flash and the blur of the battle scene.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_dispatchTable_804C058 ── */
u32 chatbox_setup(Rec_chatbox_setup_chatbox *chatbox);
ChatboxGateResult chatbox_stepIfGatesOpen(Rec_chatbox_setup_chatbox *naviArg);

/* The chatbox's open state is a byte offset into the table of step handlers. */
enum { STEP_SETUP = 0, STEP_RUN_IF_GATES_OPEN = 4 };

/* Run the chatbox step chosen by its open state. Returns the value the step
 * leaves behind, or lastValue if no step ran. */
u32 chatbox_run_state_handler(Chatbox *chatbox, u32 lastValue) {
    switch (chatbox->OpenState_10) {
    case STEP_SETUP:
        lastValue = chatbox_setup((Rec_chatbox_setup_chatbox *)chatbox);
        break;
    case STEP_RUN_IF_GATES_OPEN:
        lastValue = chatbox_stepIfGatesOpen((Rec_chatbox_setup_chatbox *)chatbox).lastValue;
        break;
    default: /* past the end of the handler table: not a valid state */
        break;
    }
    return lastValue;
}

/* chatbox_dispatchTable_804C058(r5 = chatbox) -> r2 = value left by the step */
Next chatbox_dispatchTable_804C058(void) {
    R2 = chatbox_run_state_handler(G(Chatbox, R5), R2);
    RETURN_TO_CALLER();
}

/* ── chatbox_clearEventAndRenderFlag_804C074 ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

/* Clear event flag EVENT_4FE, then clear bit 0x400 in the render-info
 * flags of the toolkit. */
#define EVENT_FLAG_RENDER_INFO_PENDING_HIGH_BYTE 4 /* high byte of flag 0x4FE */
#define RENDER_INFO_FLAG_0400                    0x400u

ClearedRenderFlag clear_render_info_flag(void) {
    EventFlagByte flag =
        story_flag_clear_from_immediate(EVENT_FLAG_RENDER_INFO_PENDING_HIGH_BYTE, EVENT_FLAG_RENDER_INFO_PENDING);

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl &= ~RENDER_INFO_FLAG_0400;
    return (ClearedRenderFlag){RENDER_INFO_FLAG_0400, flag.address};
}

Next chatbox_clearEventAndRenderFlag_804C074(void) {
    ClearedRenderFlag cleared = clear_render_info_flag();
    R2 = cleared.cleared_mask;
    R3 = cleared.flag_address;
    RETURN_TO_CALLER();
}

/* ── battleToolkit_initHud_804C08C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_sub_804C08C(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void restore_saved_settings(Rec_chatbox_setup_chatbox *object);
/* generated wrapper: battleToolkit_restoreSavedSettings_804C2D0 calls its typed function restore_saved_settings directly (C values, no guest registers) */
static inline void call_sub_804C2D0(Rec_chatbox_setup_chatbox *object) {
    restore_saved_settings(object);
}

Rec_chatbox_setup_chatbox *tick_background_animation(Rec_chatbox_setup_chatbox *object);
/* generated wrapper: battle_runScreenFlashEffect_804C144 calls its typed function tick_background_animation directly (C values, no guest registers) */
static inline void call_sub_804C144_sub_804C08C(Rec_chatbox_setup_chatbox *object) {
    tick_background_animation(object);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

ChatboxGateResult chatbox_stepIfGatesOpen(Rec_chatbox_setup_chatbox *naviArg);
/* generated wrapper: chatbox_stepIfGatesOpen_804C11C calls its typed function chatbox_stepIfGatesOpen directly (C values, no guest registers) */
static inline u32 call_chatbox_stepIfGatesOpen_804C11C(Rec_chatbox_setup_chatbox *naviArg) {
    return chatbox_stepIfGatesOpen(naviArg).lastValue;
}

enum {
    EVENT_FLAG_HIGH_BYTE = 4,   /* first half of the flag immediates used here */
    HUD_TILES_VRAM = 0x600CC00, /* VRAM destination of the HUD graphics */
    HUD_TILES_SIZE = 0xC0,
    HUD_PALETTE_SIZE = 0x20,
    HUD_BG_CONTROL = 0x1E09, /* background control value for the HUD layer */
    HUD_BLEND_CONTROL_LOW = 0x44,
    HUD_BLEND_SECOND_TARGETS = 0x3B,
    HUD_BLEND_ALPHA_FIRST = 0x00,
    HUD_BLEND_ALPHA_SECOND = 0x10,
    CHATBOX_INITIAL_UNK_14 = 0x0A,
    CHATBOX_INITIAL_UNK_18 = 2,
    CHATBOX_PHASE_READY = 4 /* stored once the setup is done */
};

/* Render info, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u16 BgControl;
} HudRenderInfo;

/* Tests one story progress flag; true when it is set. */
static bool chatbox_event_flag_set(u32 flag) {
    return !call_TestEventFlagFromImmediate(EVENT_FLAG_HIGH_BYTE, flag);
}

/* Sets up the battle HUD: graphics, background and blend settings and the chatbox object.
 * Returns the last value of the chatbox step. */
u32 chatbox_setup(Rec_chatbox_setup_chatbox *chatbox) {
    /* Queue the HUD graphics and palette transfers. */
    call_QueueEightWordAlignedGFXTransfer_sub_804C08C(A_gfxData_869D76C, HUD_TILES_VRAM, HUD_TILES_SIZE);
    call_QueueEightWordAlignedGFXTransfer_sub_804C08C(A_battleToolkitPalette_869D74C, A_byte_3001B00, HUD_PALETTE_SIZE);

    /* Set the HUD background control and reset its scroll. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    ((HudRenderInfo *)render_info)->BgControl = HUD_BG_CONTROL;
    render_info->BGScrollY2 = 0;
    render_info->BG1ScrollXAlt = 0;

    /* Blend settings. */
    S2009740 *aux = eToolkit.Unk2009740_Ptr;
    aux->BlendControlLow = HUD_BLEND_CONTROL_LOW;
    aux->BlendSecondTargets = HUD_BLEND_SECOND_TARGETS;
    aux->BlendAlphaFirst = HUD_BLEND_ALPHA_FIRST;
    aux->BlendAlphaSecond = HUD_BLEND_ALPHA_SECOND;

    /* Reset the chatbox object. */
    chatbox->unk_14 = CHATBOX_INITIAL_UNK_14;
    chatbox->unk_13 = 0;
    chatbox->unk_15 = 0;
    chatbox->unk_16 = 0;
    chatbox->unk_17 = 0;
    chatbox->unk_11 = 0;
    chatbox->unk_18 = CHATBOX_INITIAL_UNK_18;

    /* Saved settings are restored only when both gate flags are set. */
    if (chatbox_event_flag_set(EVENT_4FB) && chatbox_event_flag_set(EVENT_4FE)) {
        call_sub_804C2D0(chatbox);
    }

    call_sub_804C144_sub_804C08C(chatbox);
    chatbox->unk_10 = CHATBOX_PHASE_READY;
    call_SetEventFlagFromImmediate(EVENT_FLAG_HIGH_BYTE, EVENT_4FE);
    return call_chatbox_stepIfGatesOpen_804C11C(chatbox);
}

Next battleToolkit_initHud_804C08C(void) {
    R2 = chatbox_setup(G(Rec_chatbox_setup_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_stepIfGatesOpen_804C11C ── */
Rec_chatbox_setup_chatbox *tick_background_animation(Rec_chatbox_setup_chatbox *object);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PetMenuFlagTest test_pet_menu_flag(u32 mask);
typedef struct {
    u32 flagValue;
    bool z;
} call_TestPETMenuDataFlag_result;
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline call_TestPETMenuDataFlag_result call_TestPETMenuDataFlag(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return (call_TestPETMenuDataFlag_result){result.base, result.result == 0};
}

u32 cutscene_isAtOriginalScriptPos(void);
typedef struct {
    u32 scriptPos;
    bool z;
} call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result;
/* generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F40 calls its typed function cutscene_isAtOriginalScriptPos directly (C values, no guest registers) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result
call_cutscene_checkOriginalCutsceneScriptPos_8036F40(void) {
    u32 result = cutscene_isAtOriginalScriptPos();
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result){result, result == 0};
}

u32 cutscene_checkOriginalCutsceneScriptPos(void);
typedef struct {
    u32 scriptPos;
    bool z;
} call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result;
/* generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F58 calls its typed function cutscene_checkOriginalCutsceneScriptPos directly (C values, no guest registers) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result
call_cutscene_checkOriginalCutsceneScriptPos_8036F58(void) {
    u32 result = cutscene_checkOriginalCutsceneScriptPos();
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result){result, result == 0};
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_stepIfGatesOpen_804C11C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 copy_navi_sprite_state(Rec_copy_navi_sprite_state_navi *navi);
/* generated wrapper: chatbox_copyNaviSpriteState_804C298 calls its typed function copy_navi_sprite_state directly (C values, no guest registers) */
static inline u32 call_chatbox_copyNaviSpriteState_804C298(Rec_copy_navi_sprite_state_navi *navi) {
    return copy_navi_sprite_state(navi);
}

/* Gate flags for the chatbox step. */
#define CHATBOX_PET_MENU_FLAG 1    /* TestPETMenuDataFlag argument */
#define CHATBOX_MASK_EVENT    0x80 /* chatbox_mask_eFlags2009F38 argument */

/* Runs the chatbox gate checks in order. Each check passes when its wrapper
 * reports Z set; the first failing check ends the call. The background animation
 * is ticked and the navi sprite state copied only when every gate is open.
 * Returns the value of the last call that produced one, and the navi state. */
ChatboxGateResult chatbox_stepIfGatesOpen(Rec_chatbox_setup_chatbox *naviArg) {
    call_TestPETMenuDataFlag_result petMenu = call_TestPETMenuDataFlag(CHATBOX_PET_MENU_FLAG);
    if (!petMenu.z) {
        return (ChatboxGateResult){petMenu.flagValue, (uintptr_t)naviArg};
    }

    call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result cutsceneA =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F40();
    if (!cutsceneA.z) {
        return (ChatboxGateResult){cutsceneA.scriptPos, (uintptr_t)naviArg};
    }

    call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result cutsceneB =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F58();
    if (!cutsceneB.z) {
        return (ChatboxGateResult){cutsceneB.scriptPos, (uintptr_t)naviArg};
    }

    /* The mask call does not change the value from cutsceneB, so that value still stands. */
    bool eventMask = call_chatbox_mask_eFlags2009F38_chatbox_stepIfGatesOpen_804C11C(CHATBOX_MASK_EVENT);
    if (!eventMask) {
        return (ChatboxGateResult){cutsceneB.scriptPos, (uintptr_t)naviArg};
    }

    /* The copy uses the navi state that the background animation tick returns,
     * and it leaves that state unchanged. */
    naviArg = tick_background_animation(naviArg);
    u32 copied = call_chatbox_copyNaviSpriteState_804C298((Rec_copy_navi_sprite_state_navi *)naviArg);
    return (ChatboxGateResult){copied, (uintptr_t)naviArg};
}

Next chatbox_stepIfGatesOpen_804C11C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    ChatboxGateResult gate = chatbox_stepIfGatesOpen(G(Rec_chatbox_setup_chatbox, R5));
    R2 = gate.lastValue;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_runScreenFlashEffect_804C144 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void tick_action_timer_tickActionTimer_804C214(u8 *timer_addr);
/* generated wrapper: tickActionTimer_804C214 calls its typed function tick_action_timer_tickActionTimer_804C214 directly (C values, no guest registers) */
static inline void call_tickActionTimer_804C214(Rec_chatbox_setup_chatbox *r5) {
    tick_action_timer_tickActionTimer_804C214(G(u8, (u32)(uintptr_t)r5 + 0x18));
}

void flash_tick_frames(Rec_flash_tick_frames_state_obj *state_obj);

Rec_apply_scroll_offset_obj *apply_scroll_offset(Rec_apply_scroll_offset_obj *obj);

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Battle-field background animation. Keeps the render flag set, runs the
 * timer-driven scroll/tick step, and advances the tile-animation frame when
 * its countdown reaches zero. Returns the object pointer unchanged. */

enum {
    RENDER_FLAG_ANIM = 0x400, /* bit 10 of the display control shadow */
    IDLE_VIDEO_MODE = 4,      /* low display control byte when nothing animates */
    COUNTDOWN_RELOAD = 10,    /* countdown value after a frame change */
    FRAME_LAST = 7,           /* frame wraps to 0 after this one */
    TIMER_HIGH = 0x24,        /* timer above this runs the action timer instead of the flash */
    ANIM_TILE_BLOCK = 2,      /* background tile block the frames are copied into */
    TILE_BLOCK_SIDE = 32      /* width and height of the copied rectangle, in tiles */
};

Rec_chatbox_setup_chatbox *tick_background_animation(Rec_chatbox_setup_chatbox *object) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    Rec_chatbox_setup_chatbox *current = object;
    u32 timer;
    u32 frame;
    u32 tile_ids;

    render_info->LCDControl |= RENDER_FLAG_ANIM;

    timer = unk_2013960.unk_14; /* animation timer */

    /* Nothing to animate: switch video mode and clear the idle flag. */
    if (timer == 0) {
        *(u8 *)&render_info->LCDControl = IDLE_VIDEO_MODE;
        object->unk_11 = 0;
        return object;
    }

    if (timer > TIMER_HIGH) {
        call_tickActionTimer_804C214(current);
    } else {
        flash_tick_frames((Rec_flash_tick_frames_state_obj *)current);
    }

    current = (Rec_chatbox_setup_chatbox *)apply_scroll_offset((Rec_apply_scroll_offset_obj *)current);

    /* Count down; on expiry, reload and advance the frame (wrapping). */
    frame = current->unk_13;
    if (--current->unk_14 == 0) {
        current->unk_14 = COUNTDOWN_RELOAD;
        if (frame >= FRAME_LAST) {
            frame = 0;
        } else {
            frame++;
        }
        current->unk_13 = frame;
    }

    /* Copy the tile block for the current frame into the background layer. */
    tile_ids = off_804C1B4[frame];
    call_CopyBackgroundTiles(0, 0, ANIM_TILE_BLOCK, tile_ids, TILE_BLOCK_SIDE, TILE_BLOCK_SIDE);

    return object;
}

Next battle_runScreenFlashEffect_804C144(void) {
    /* register form: call_CopyBackgroundTiles overwrites guest r4 (its 5th
     * argument), but the original restores the caller's r4 on exit with its pop.
     * Only the adapter can read and write the guest register, so it saves r4
     * on entry and restores it here. */
    u32 saved_r4 = R4;
    R5 = (u32)(uintptr_t)tick_background_animation(G(Rec_chatbox_setup_chatbox, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── applyScrollOffset_804C1D4 ── */
/* Scroll step tables: the mode index byte at 0x2013965 selects one step from
 * each table. dword_804C208 gives the x step, byte_804C20C the y step.
 * The offsets kept in the object (+0x15, +0x16) are 8-bit and wrap on store,
 * but the full unwrapped sum is added to the BG scroll registers. */
Rec_apply_scroll_offset_obj *apply_scroll_offset(Rec_apply_scroll_offset_obj *obj) {
    u32 step_index = byte_2013965;
    u32 step_x = dword_804C208[step_index];
    u32 step_y = byte_804C20C[step_index];

    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* X: accumulate the object's offset, then scroll BG x by the new total. */
    u32 bg_x = render_info->BG1ScrollXAlt;
    u32 offset_x = obj->unk_15 + step_x;
    obj->unk_15 = offset_x;
    render_info->BG1ScrollXAlt = bg_x + offset_x;

    /* Y: same for the y scroll register. */
    u32 bg_y = render_info->BGScrollY2;
    u32 offset_y = obj->unk_16 + step_y;
    obj->unk_16 = offset_y;
    render_info->BGScrollY2 = bg_y + offset_y;

    return obj; /* the object pointer is unchanged */
}

/* applyScrollOffset_804C1D4(r5 = object, r10 = toolkit); r5 is returned unchanged. */
Next applyScrollOffset_804C1D4(void) {
    R5 = (u32)(uintptr_t)apply_scroll_offset(G(Rec_apply_scroll_offset_obj, R5));
    RETURN_TO_CALLER();
}

/* ── tickActionTimer_804C214 ── */
/* tickActionTimer_804C214 (0804C214-0804C244, THUMB, bn6f asm03_2.s:10420)
 *   inputs:  r5 = timer owner (timer byte at +0x18), r10 = toolkit base
 *   outputs: none
 *   clobbers (unused by callers): nz c v r0
 *   preserved: r4
 */

enum {
    ACTION_TIMER_REARM_FRAMES = 2, /* timer value between two phase steps */
    ACTION_PHASE_END = 0x10,       /* phase count at which the sequence is over */
    SUBSTATE_PHASES_DONE = 4       /* sub-state entered once the phases are over */
};

/* Counts down the action timer at timer_addr. When it reaches zero it re-arms
 * the timer and advances the phase counter in the toolkit's sub-state block.
 * Once the phase counter reaches its end value the sub-state changes. Otherwise
 * the phase counter goes up by one and a pending wait counter goes down by one,
 * if it is non-zero. */
void tick_action_timer_tickActionTimer_804C214(u8 *timer_addr) {
    if (--*timer_addr != 0) {
        return;
    }

    *timer_addr = ACTION_TIMER_REARM_FRAMES;

    S2009740 *substate = eToolkit.Unk2009740_Ptr;
    u8 phase = substate->BlendAlphaFirst;
    if (phase >= ACTION_PHASE_END) {
        substate->BlendControlLow = SUBSTATE_PHASES_DONE;
        return;
    }

    substate->BlendAlphaFirst = phase + 1;
    u8 wait = substate->BlendAlphaSecond;
    if (wait != 0) {
        substate->BlendAlphaSecond = wait - 1;
    }
}

/* Thin adapter: r5 is the timer owner, r10 the toolkit base. */
Next tickActionTimer_804C214(void) {
    tick_action_timer_tickActionTimer_804C214(G(u8, R5 + 0x18));
    RETURN_TO_CALLER();
}

/* ── battle_flashTickFrames ── */
/* battle_flashTickFrames: one tick of the screen flash's alpha blend fade.
 * On the first tick (step 0) it sets up the blend settings, unless the toolkit
 * byte has reached its limit, and arms a 2-frame timer. Each time the timer
 * runs out it is re-armed and, until the fade is complete, the second target's
 * blend weight goes up by one and the first target's goes down by one. */

enum {
    FLASH_TOOLKIT_BYTE_LIMIT = 0x10, /* no setup once the toolkit byte gets here */
    FLASH_BLEND_CONTROL = 0x44,      /* alpha blend mode, BG2 as first target */
    FLASH_BLEND_SECOND_TARGETS = 0x3B,
    FLASH_BLEND_WEIGHT_MAX = 0x10,
    FLASH_STEP_FRAMES = 2
};

/* The start of the toolkit, layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 unk_03;
} FlashToolkitHead;

void flash_tick_frames(Rec_flash_tick_frames_state_obj *state_obj) {
    u8 step = state_obj->unk_11;
    if (step == 0) {
        if (((const FlashToolkitHead *)&eToolkit)->unk_03 >= FLASH_TOOLKIT_BYTE_LIMIT) {
            return;
        }

        S2009740 *blend = eToolkit.Unk2009740_Ptr;
        blend->BlendControlLow = FLASH_BLEND_CONTROL;
        blend->BlendSecondTargets = FLASH_BLEND_SECOND_TARGETS;
        blend->BlendAlphaFirst = FLASH_BLEND_WEIGHT_MAX;
        blend->BlendAlphaSecond = 0;
        state_obj->unk_18 = FLASH_STEP_FRAMES;
        state_obj->unk_11 = step + 1;
    }

    if (--state_obj->unk_18 != 0) {
        return;
    }

    state_obj->unk_18 = FLASH_STEP_FRAMES;
    S2009740 *blend = eToolkit.Unk2009740_Ptr;
    if (blend->BlendAlphaSecond >= FLASH_BLEND_WEIGHT_MAX) {
        return;
    }
    blend->BlendAlphaSecond++;

    if (blend->BlendAlphaFirst != 0) {
        blend->BlendAlphaFirst--;
    }
}

/* battle_flashTickFrames(r5 = state, r10 = toolkit) -> r5 preserved */
Next battle_flashTickFrames(void) {
    flash_tick_frames(G(Rec_flash_tick_frames_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_copyNaviSpriteState_804C298 ── */
/* Copies the navi's sprite state (from the navi record at navi) into the
 * chatbox sprite-state block, using the render info and the unk2009740
 * pointer reached through the toolkit. Returns the unk2009740 pointer,
 * which the original leaves in r2. */
u32 copy_navi_sprite_state(Rec_copy_navi_sprite_state_navi *navi) {
    S2000AC0 *chatboxSprite;
    RenderInfo *renderInfo;
    S2009740 *block2009740;

    chatboxSprite = &unk_2000AC0;

    /* Byte fields of the navi record. */
    chatboxSprite->Unk_0f = navi->unk_10;
    chatboxSprite->Unk_11 = navi->unk_11;
    chatboxSprite->Unk_13 = navi->unk_13;
    chatboxSprite->Unk_15 = navi->unk_15;
    chatboxSprite->Unk_16 = navi->unk_17;
    chatboxSprite->Unk_17 = navi->unk_18;

    /* Halfwords from the render info. */
    renderInfo = eToolkit.RenderInfoPtr;
    chatboxSprite->SavedBG1ScrollX = renderInfo->BG1ScrollXAlt;
    chatboxSprite->SavedBGScrollY = renderInfo->BGScrollY2;

    /* Bytes from the unk2009740 block. */
    block2009740 = eToolkit.Unk2009740_Ptr;
    chatboxSprite->Unk_18 = block2009740->BlendAlphaFirst;
    chatboxSprite->Unk_19 = block2009740->BlendAlphaSecond;

    return (uintptr_t)block2009740;
}

/* chatbox_copyNaviSpriteState_804C298(r5 = navi record, r10 = toolkit) -> r2 */
Next chatbox_copyNaviSpriteState_804C298(void) {
    R2 = copy_navi_sprite_state(G(Rec_copy_navi_sprite_state_navi, R5));
    RETURN_TO_CALLER();
}

/* ── battleToolkit_restoreSavedSettings_804C2D0 ── */
/* Restore settings saved in the buffer at 0x2000AC0 into the object, the
 * render info and the toolkit's Unk2009740 struct. The copies keep the
 * original order. */
void restore_saved_settings(Rec_chatbox_setup_chatbox *object) {
    object->unk_10 = byte_2000ACF;
    object->unk_11 = byte_2000AD1;
    object->unk_13 = byte_2000AD3;
    object->unk_15 = byte_2000AD5;
    object->unk_17 = byte_2000AD6;
    object->unk_18 = byte_2000AD7;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BG1ScrollXAlt = word_2000ADA;
    render_info->BGScrollY2 = word_2000ADC;

    S2009740 *unk_struct = eToolkit.Unk2009740_Ptr;
    unk_struct->BlendAlphaFirst = byte_2000AD8;
    unk_struct->BlendAlphaSecond = byte_2000AD9;
}

/* battleToolkit_restoreSavedSettings_804C2D0(r5 = object, r10 = toolkit); r5 is left unchanged */
Next battleToolkit_restoreSavedSettings_804C2D0(void) {
    restore_saved_settings(G(Rec_chatbox_setup_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchByStateByte_804C30C ── */
/* chatbox_dispatchByStateByte_804C30C: 0804C30C-0804C328 THUMB, bn6f asm03_2.s:10717
 * Chatbox dispatcher: runs the handler selected by the byte at object+0x10.
 * That byte is a byte offset into the jump table off_804C320. */

FlashScreenRegs setup_battle_flash_screen(u32 saved_r4, FlashScreenRecord *saved_r5, u32 saved_r6, u32 saved_r7);
CopyTilesResult reload_text_window(void);

enum { HANDLER_INIT_TEXT_WINDOW_GFX = 0, HANDLER_REDRAW_TEXT_WINDOW = 4 };

/* The two words receive where the window's tiles ended. */
void tick_flash_screen_effect(SubMenu *object, u32 caller_value_a, FlashScreenRecord *object_address,
                              u32 caller_value_b, u32 caller_value_c, u32 *tile_offset, u32 *tile_address) {
    switch (object->TextParam) { /* handler selector stored in the object */
    case HANDLER_INIT_TEXT_WINDOW_GFX: {
        FlashScreenRegs window =
            setup_battle_flash_screen(caller_value_a, object_address, caller_value_b, caller_value_c);
        *tile_offset = window.tile_offset;
        *tile_address = window.tile_address;
        break;
    }
    case HANDLER_REDRAW_TEXT_WINDOW: {
        CopyTilesResult copy = reload_text_window();
        *tile_offset = copy.offset;
        *tile_address = copy.tile_ptr;
        break;
    }
    default: /* past the table: not a valid selector */
        break;
    }
}

/* chatbox_dispatchByStateByte_804C30C(r5 = object) -> handler results are left in the registers by the callee */
Next chatbox_dispatchByStateByte_804C30C(void) {
    u32 saved_r4 = R4, object_address = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = G(SubMenu, R5)->TextParam;
    R0 = off_804C320[R1 / sizeof(u32)];
    tick_flash_screen_effect(G(SubMenu, R5), saved_r4, G(FlashScreenRecord, object_address), saved_r6, saved_r7, &R2,
                             &R3);
    R4 = saved_r4, R5 = object_address, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_804C328_clearRenderBit800SetByte8_804C328 ── */
#define RENDER_FLAG_800     0x800u  /* bit in the render-info flags word that this routine clears */
#define RENDER_INFO_WORD_0A 0x1F0Bu /* value written to render-info halfword at +0x0A */
#define TOOLKIT_STATE_VALUE 8u      /* value stored to the toolkit state byte */

/* Clears the 0x800 flag in the render-info flags, sets the render-info word at +0x0A, and writes the
 * toolkit state byte. */
void reset_render_info_and_state(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u16 flags = render_info->LCDControl;
    S2009740 *state_ptr = eToolkit.Unk2009740_Ptr;

    render_info->LCDControl = flags & ~RENDER_FLAG_800;
    render_info->BG3Control = RENDER_INFO_WORD_0A;
    state_ptr->BlendControlLow = TOOLKIT_STATE_VALUE;
}

Next sub_804C328_clearRenderBit800SetByte8_804C328(void) {
    reset_render_info_and_state();
    R2 = RENDER_FLAG_800;
    RETURN_TO_CALLER();
}

/* ── chatbox_initTextWindowGfx_804C348 ── */
/* layout as this function uses it: one byte of the record the chatbox dispatcher hands over */
typedef struct {
    u8 pad_00[0x13];
    u8 unk_13;
} TextWindowInitRecord;

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
CopyTilesResult load_text_window_tiles(void);
CopyTilesResult reload_text_window(void);

enum {
    WINDOW_TILE_GFX_VRAM = 0x600CA00,
    WINDOW_TILE_GFX_SIZE = 0x320,
    WINDOW_PALETTE_SIZE = 0x20,
    WINDOW_BG3_CONTROL = 0x1F09,
    WINDOW_BLEND_CONTROL = 0x48,
    WINDOW_BLEND_SECOND_TARGETS = 0x37,
    WINDOW_BLEND_FIRST_ALPHA = 8,
    WINDOW_BLEND_SECOND_ALPHA = 0x10,
    RECORD_INIT_VALUE = 2,
    CLEAR_BACKGROUND = 3,
    CLEAR_SIZE_TILES = 0x20,
    WINDOW_COLUMN = 12 /* of the redrawn text window */
};

/* Set up the text window graphics, palette, background and blending, then draw the window.
 * The dispatcher's record and three other words are handed back unchanged. */
FlashScreenRegs setup_battle_flash_screen(u32 first_word, FlashScreenRecord *record, u32 second_word, u32 third_word) {
    /* Queue the window tile graphics and palette. */
    queue_eight_word_transfer(A_gfxData_86A10D0, WINDOW_TILE_GFX_VRAM, WINDOW_TILE_GFX_SIZE);
    queue_eight_word_transfer(A_battleScreenFlashPalette_86A10B0, A_byte_3001B00, WINDOW_PALETTE_SIZE);

    /* Point BG3 at the window and reset two scroll values. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BG3Control = WINDOW_BG3_CONTROL;
    render_info->BG3ScrollY = 0;
    render_info->BG2ScrollX = 0;

    /* Blending used by the window. */
    S2009740 *blend = eToolkit.Unk2009740_Ptr;
    blend->BlendControlLow = WINDOW_BLEND_CONTROL;
    blend->BlendSecondTargets = WINDOW_BLEND_SECOND_TARGETS;
    blend->BlendAlphaFirst = WINDOW_BLEND_FIRST_ALPHA;
    blend->BlendAlphaSecond = WINDOW_BLEND_SECOND_ALPHA;

    (record)->unk_13 = RECORD_INIT_VALUE;

    /* Clear the whole background with tile 0. */
    fill_background_rect(0, 0, CLEAR_BACKGROUND, 0, CLEAR_SIZE_TILES, CLEAR_SIZE_TILES);

    load_text_window_tiles();

    /* Here the original stores 4 at 0x10 past the bottom edge of the cleared area (0x30): in the BIOS, where a
     * store does nothing. */

    CopyTilesResult redraw = reload_text_window();

    FlashScreenRegs out = {WINDOW_COLUMN, redraw.row,        redraw.offset, redraw.tile_ptr,
                           first_word,    (uintptr_t)record, second_word,   third_word};
    return out;
}

/* Text window setup (entry point). */
Next chatbox_initTextWindowGfx_804C348(void) {
    FlashScreenRegs out = setup_battle_flash_screen(R4, G(FlashScreenRecord, R5), R6, R7);
    R0 = out.r0, R1 = out.r1, R2 = out.tile_offset, R3 = out.tile_address;
    R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    SET_FLAGS_CMP(out.r1, out.r1); /* the tile copy ends when its row reaches the end row */
    RETURN_TO_CALLER();
}

/* ── chatbox_redrawTextWindow ── */
CopyTilesResult load_text_window_tiles(void);

/* chatbox_redrawTextWindow: 0804C3BC-0804C3C4 THUMB, bn6f asm03_2.s:10819.
 * Reloads the chatbox's text window tiles, then returns to the caller. The
 * original saves and restores a stack frame around the call; the typed code
 * does not use the guest stack, so that is not reproduced here. */

/* Reload the text window tiles and hand back where the tile copy ended. */
CopyTilesResult reload_text_window(void) {
    return load_text_window_tiles();
}

/* Redraw the chatbox's text window. */
void redraw_text_window(void) {
    reload_text_window();
}

/* Shared tail, entered at locret_804C3C2 after the call returns. Nothing is
 * left to do in typed code; the adapter only pops the saved frame. */
static void text_window_tail(void) {
}

/* Entry point: redraw the text window and return to the caller. */
Next chatbox_redrawTextWindow(void) {
    CopyTilesResult copy = reload_text_window();
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    RETURN_TO_CALLER();
}

/* Entry point after the bl: finish the frame and return to the pushed lr. */
Next locret_804C3C2(void) {
    text_window_tail();
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── t3_loadTextWindowTiles ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    TEXT_WINDOW_BG_ENABLE = 0x800, /* LCD control bit that shows background 3 */
    TEXT_WINDOW_TILE_BLOCK = 3,    /* 32x32 background tile block of the window */
    TEXT_WINDOW_COLUMN = 12,
    TEXT_WINDOW_ROW = 0,
    TEXT_WINDOW_WIDTH = 6,
    TEXT_WINDOW_HEIGHT = 12
};

/* Turn on the text window's background in the render info, then copy the
 * text-window tile block from TextWindowTileIds into the background tiles. */
CopyTilesResult load_text_window_tiles(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl |= TEXT_WINDOW_BG_ENABLE;

    return copy_background_tile_block(TEXT_WINDOW_COLUMN, TEXT_WINDOW_ROW, TEXT_WINDOW_TILE_BLOCK, TextWindowTileIds,
                                      TEXT_WINDOW_WIDTH, TEXT_WINDOW_HEIGHT);
}

/* t3_loadTextWindowTiles: no register inputs. The scratch registers and flags
 * are left as the tile copy leaves them; the two saved registers are restored. */
Next t3_loadTextWindowTiles(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult copy = load_text_window_tiles();
    R0 = TEXT_WINDOW_COLUMN;
    R1 = copy.row, R2 = copy.offset, R3 = copy.tile_ptr;
    SET_FLAGS_CMP(copy.row, copy.end_row);
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchJumpByActorSlotAndAction_804C404 ── */
void setup_battle_blur(BlurEffectObject *effect, u32 effect_address,
                       Rec_battle_render_setBlurAndAnimUpdate_sprite *sprite);
u32 battle_render_setBlurAndAnimUpdate(u32 blur_obj, Rec_battle_render_setBlurAndAnimUpdate_sprite *sprite);

/* Selectors of off_804C420 (a byte offset; the ROM words, in order: 0x0804c43d, 0x0804c479). */
enum {
    RUN_BATTLE_RENDER_START_BLUR_EFFECT = 0,
    RUN_BATTLE_RENDER_SET_BLUR_AND_ANIM_UPDATE = 4,
};

/* Run the blur effect's current step for the sprite in its slot. */
void dispatch_actor_jump(Rec_dispatch_actor_jump_actorPtr *sprite) {
    Rec_battle_render_setBlurAndAnimUpdate_sprite *blur =
        (Rec_battle_render_setBlurAndAnimUpdate_sprite *)(uintptr_t)A_byte_804C3F0 + sprite->unk_0C;
    switch (sprite->unk_10) {
    case RUN_BATTLE_RENDER_START_BLUR_EFFECT:
        setup_battle_blur((BlurEffectObject *)sprite, (uintptr_t)sprite, blur);
        break;
    case RUN_BATTLE_RENDER_SET_BLUR_AND_ANIM_UPDATE:
        battle_render_setBlurAndAnimUpdate((uintptr_t)sprite, blur);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchJumpByActorSlotAndAction_804C404(r5 = the object) */
Next battle_dispatchJumpByActorSlotAndAction_804C404(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_actor_jump(G(Rec_dispatch_actor_jump_actorPtr, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── clearRenderFlags ── */
/* Mask of render-info bits that clearRenderFlags clears (the original's constant at dword_804C4AC). */
#define RENDER_FLAGS_CLEAR_MASK 0x4800

/* Clears the mask bits in the LCD control halfword (offset 0) of the toolkit's RenderInfo block.
 * Returns the mask so the adapter can set the output. */
u32 clear_render_flags(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl &= ~RENDER_FLAGS_CLEAR_MASK;
    return RENDER_FLAGS_CLEAR_MASK;
}

/* clearRenderFlags: the toolkit is always A_eToolkit. Outputs the mask in the output register.
 * The saved registers are left untouched by the original; the scratch registers and the flags are clobbered. */
Next clearRenderFlags(void) {
    R2 = clear_render_flags();
    RETURN_TO_CALLER();
}

/* ── battle_render_startBlurEffect_804C43C ── */
enum {
    BLUR_GFX_VRAM_DEST = 0x600CB00,
    BLUR_GFX_SIZE = 0x4C0,
    BLUR_BG3_CONTROL = 0x1F82,
    BLUR_WIN1_INSIDE_LAYERS = 0x3F,
    BLUR_OUTSIDE_WINDOW_LAYERS = 0x17,
    BLUR_STATE_STARTED = 4
};

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 battle_render_setBlurAndAnimUpdate(u32 blur_obj, Rec_battle_render_setBlurAndAnimUpdate_sprite *sprite);

/* Battle "blur" (afterimage) effect setup, used when a blur/ghost state starts:
 * queues the effect's graphics, sets up BG3 and the window layers, and runs the
 * first blur/animation update. */
void setup_battle_blur(BlurEffectObject *effect, u32 effect_address,
                       Rec_battle_render_setBlurAndAnimUpdate_sprite *sprite) {
    /* Queue the effect's tiles for transfer to VRAM. */
    queue_eight_word_transfer(A_BlurEffectGFX, BLUR_GFX_VRAM_DEST, BLUR_GFX_SIZE);

    eToolkit.RenderInfoPtr->BG3Control = BLUR_BG3_CONTROL;

    /* Choose which layers show inside window 1 and outside the windows. */
    S200F3A0 *window_state = eToolkit.Unk200f3a0_Ptr;
    window_state->Win1InsideLayers = BLUR_WIN1_INSIDE_LAYERS;
    window_state->OutsideWindowLayers = BLUR_OUTSIDE_WINDOW_LAYERS;

    effect->State = BLUR_STATE_STARTED;

    battle_render_setBlurAndAnimUpdate(effect_address, sprite);
}

/* battle_render_startBlurEffect_804C43C(r5 = blur effect object, r7 = sprite record, r10 = toolkit) */
Next battle_render_startBlurEffect_804C43C(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7; /* push {r4-r7} */
    setup_battle_blur(G(BlurEffectObject, R5), R5, G(Rec_battle_render_setBlurAndAnimUpdate_sprite, R7));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7; /* pop {r4-r7} */
    RETURN_TO_CALLER();
}

/* ── battle_render_setBlurAndAnimUpdate_804C478 ── */
u32 scroll_first_layer_to_projected_pos(Rec_project_object_to_screen_sub_8003694_obj_ptr *object, u16 *tile_ids,
                                        u32 width, u32 height);

#define WINDOW_AND_BG_DISPLAY_BITS 0x4800 /* bits set in the LCD control word: window 1 and background 3 */
#define EFFECT_WHOLE_UNIT_SHIFT    16     /* positions are 16.16 fixed point */

/* The effect object; layout as this function uses it. */
typedef struct {
    u8 pad_00[13];
    u8 Height; /* whole units that the background sits below the sprite */
} BlurEffectObject_battle_render_setBlurAndAnimUpdate_804C478;

/* Show the effect's background and its window, centred on the sprite's position on the
 * screen. Returns the window's bottom edge. */
u32 battle_render_setBlurAndAnimUpdate(u32 blur_obj, Rec_battle_render_setBlurAndAnimUpdate_sprite *sprite) {
    /* the callers hold the effect object's address as a plain word */
    const BlurEffectObject_battle_render_setBlurAndAnimUpdate_804C478 *effect =
        (const BlurEffectObject_battle_render_setBlurAndAnimUpdate_804C478 *)(uintptr_t)blur_obj;
    Rec_project_object_to_screen_sub_8003694_obj_ptr position = {
        sprite->unk_00, sprite->unk_04, sprite->unk_08 - (effect->Height << EFFECT_WHOLE_UNIT_SHIFT)};

    eToolkit.RenderInfoPtr->LCDControl |= WINDOW_AND_BG_DISPLAY_BITS;
    /* the record holds the address of the background's tile map as a word */
    return scroll_first_layer_to_projected_pos(&position, (u16 *)(uintptr_t)sprite->unk_0C, sprite->unk_10,
                                               sprite->unk_11);
}

/* battle_render_setBlurAndAnimUpdate_804C478(r5 = effect object, r7 = sprite) -> r2 */
Next battle_render_setBlurAndAnimUpdate_804C478(void) {
    R2 = battle_render_setBlurAndAnimUpdate(R5, G(Rec_battle_render_setBlurAndAnimUpdate_sprite, R7));
    RETURN_TO_CALLER();
}
