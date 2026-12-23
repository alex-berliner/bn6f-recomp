/*
 * asm03_1_0.c: readable functions of bn6f asm03_1_0.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── triggerSomeUpdateForInternetOrRealWorld_8033948 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_triggerSomeUpdateForInternetOrRealWorld_8033948(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

typedef struct { u32 current_navi, game_state; } call_GetCurPETNavi_result_triggerSomeUpdateForInternetOrRealWorld_8033948;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_triggerSomeUpdateForInternetOrRealWorld_8033948 call_GetCurPETNavi_triggerSomeUpdateForInternetOrRealWorld_8033948(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_triggerSomeUpdateForInternetOrRealWorld_8033948){ R0, R3 };
}

typedef struct { u32 max_hp, cur_hp, spare_1, spare_2, spare_3; } call_GetMaxAndCurHPForCurPETNavi_80010D4_result_triggerSomeUpdateForInternetOrRealWorld_8033948;
/* register form: generated wrapper: GetMaxAndCurHPForCurPETNavi_80010D4 has no typed C interface yet */
static inline call_GetMaxAndCurHPForCurPETNavi_80010D4_result_triggerSomeUpdateForInternetOrRealWorld_8033948 call_GetMaxAndCurHPForCurPETNavi_80010D4_triggerSomeUpdateForInternetOrRealWorld_8033948(u32 navi) {
    R0 = navi;
    GUEST_CALL(GetMaxAndCurHPForCurPETNavi_80010D4);
    return (call_GetMaxAndCurHPForCurPETNavi_80010D4_result_triggerSomeUpdateForInternetOrRealWorld_8033948){ R0, R4, R5, R6, R7 };
}

void load_map_gfx(void);
/* generated wrapper: gfxTransfer_8033978 calls its typed function load_map_gfx directly (C values, no guest registers) */
static inline void call_gfxTransfer_8033978(void) {
    load_map_gfx();
}

/* Refresh the S2011E30 status block, then run the GFX transfer.
 * Real-world maps only flag the update. Internet maps first cache the
 * current PET navi's max HP. Both paths end with the GFX transfer.
 * The block is always addressed through A_eS2011E30, not through any
 * register returned by a callee. */
static void refresh_status_block(void) {
    call_ZeroFillByWord_triggerSomeUpdateForInternetOrRealWorld_8033948(A_eS2011E30, sizeof(eS2011E30));

    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;

    if (map_group < INTERNET_MAP_GROUP_START) {
        /* Real-world map: just flag the update. */
        eS2011E30.Idx_04 = 1;
    } else {
        /* Internet map: cache the current navi's max HP, then flag the update. */
        call_GetCurPETNavi_result_triggerSomeUpdateForInternetOrRealWorld_8033948 navi = call_GetCurPETNavi_triggerSomeUpdateForInternetOrRealWorld_8033948();
        call_GetMaxAndCurHPForCurPETNavi_80010D4_result_triggerSomeUpdateForInternetOrRealWorld_8033948 hp =
            call_GetMaxAndCurHPForCurPETNavi_80010D4_triggerSomeUpdateForInternetOrRealWorld_8033948(navi.current_navi);
        eS2011E30.CurPETNaviMaxHP = hp.max_hp;
        eS2011E30.Idx_04 = 1;
    }

    call_gfxTransfer_8033978();
}

/* 08033948: the toolkit is the global eToolkit.
 * The GetMaxAndCurHP wrapper overwrites r4-r7 with the callee's values,
 * but the original's pop restores them, so put back the entry values. */
Next triggerSomeUpdateForInternetOrRealWorld_8033948(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    refresh_status_block();
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── gfxTransfer_8033978 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result_gfxTransfer_8033978;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_gfxTransfer_8033978 call_QueueEightWordAlignedGFXTransfer_gfxTransfer_8033978(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_gfxTransfer_8033978){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void queue_navi_gfx(u32 base_offset);
/* generated wrapper: gfxTransfer_8033DA0 calls its typed function queue_navi_gfx directly (C values, no guest registers) */
static inline void call_gfxTransfer_8033DA0_gfxTransfer_8033978(u32 base_offset) {
    queue_navi_gfx(base_offset);
}

/* Queue one graphics copy into the global GFX transfer queue
 * (8-word-aligned copy type). Used by sprite and tile upload helpers in other parts. */
void queue_gfx_transfer(const void *src, void *dest, u32 size) {
    call_QueueEightWordAlignedGFXTransfer_gfxTransfer_8033978((u32)src, (u32)dest, size);
}

/* Transfer graphics into VRAM for the current map group.
 * Internet maps load a richer sprite/font set; regular maps load a smaller one
 * and then trigger a follow-up transfer. */
void load_map_gfx(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;

    if (map_group >= INTERNET_MAP_GROUP_START) {
        /* Internet map: load sprites (0x340 bytes) and a small extra block (0x20 bytes). */
        queue_gfx_transfer((const void *)A_sharedMapSpriteTiles_86C1F80, (void *)0x6017200, 0x340);
        queue_gfx_transfer((const void *)A_internetHpDigitTiles_86C1F20, (void *)A_byte_30016D0, 0x20);
    } else {
        /* Regular map: load the standard sprite block, then run the follow-up transfer. */
        queue_gfx_transfer((const void *)A_mapSpriteFontTiles_86C0D20, (void *)0x6017200, 0x100);
        call_gfxTransfer_8033DA0_gfxTransfer_8033978(0);
    }
}

Next gfxTransfer_8033978(void) {
    load_map_gfx();
    RETURN_TO_CALLER();
}

/* ── dispatch_80339CC ── */
/*
 * PET menu scene dispatcher (singleton scene state eS2011E30).
 *
 * Each tick this runs the handler selected by the scene's state byte
 * (oS2011E30_Idx_04). The real-world and internet variants of the scene
 * have separate handler tables; in the real world the CopyBot / PetNavi
 * event flags choose between the two table entries allocated per state
 * (PetNavi active picks the even entry, otherwise the odd one). If the
 * PET menu data check fails the scene does nothing this tick.
 *
 * The original wraps the whole dispatch in a push/pop of the callee-saved
 * values: the handlers are guest code that clobber them, so the caller's
 * values always come back unchanged (handled by the adapter).
 */

#define HANDLER_ENTRY_BYTES 4      /* each jump table entry is 4 bytes */
#define STATE_SLOT_BYTES 8         /* a scene state owns two adjacent entries */

#define PET_MENU_FLAG_BANK 0x17        /* event flag bank for CopyBot / PetNavi */
#define PET_MENU_FLAG_COPYBOT 0x29     /* EVENT_COPYBOT_ACTIVE */
#define PET_MENU_FLAG_PET_NAVI 0x1D    /* EVENT_PET_NAVI_ACTIVE */

/* Byte offsets of the real-world handler table entries (entry * 4). */
enum {
    REAL_SLOT_NOOP = 0,              /* entry 0: state 0 */
    REAL_SLOT_START_OVERLAY = 4,     /* entry 1 */
    REAL_SLOT_UPDATE_A = 8,          /* entry 2 */
    REAL_SLOT_START_ANIM = 12,       /* entry 3 */
    REAL_SLOT_RESET = 16,            /* entry 4 */
    REAL_SLOT_STEP_OVERLAY = 20,     /* entry 5 */
    REAL_SLOT_INTRO_OAM = 24,        /* entry 6 */
    REAL_SLOT_UPDATE_B = 28,         /* entry 7 */
    REAL_SLOT_UPDATE_C = 32,         /* entry 8 */
    REAL_SLOT_START_OVERLAY_B = 36,  /* entry 9 */
    REAL_SLOT_START_OVERLAY_C = 40   /* entry 10 */
};

/* Byte offsets of the internet handler table entries (entry * 4). */
enum {
    INTERNET_SLOT_NOOP = 0,              /* entry 0: state 0 */
    INTERNET_SLOT_OVERLAY = 4,           /* entry 1 */
    INTERNET_SLOT_UPDATE_A = 8,          /* entry 2 */
    INTERNET_SLOT_HUD = 12,              /* entry 3 */
    INTERNET_SLOT_REDRAW = 16,           /* entry 4 */
    INTERNET_SLOT_HUD_OVERLAYS = 20,     /* entry 5 */
    INTERNET_SLOT_OVERWORLD_HUD = 24,    /* entry 6 */
    INTERNET_SLOT_UPDATE_B = 28,         /* entry 7 */
    INTERNET_SLOT_UPDATE_C = 32,         /* entry 8 */
    INTERNET_SLOT_OVERLAY_B = 36,        /* entry 9 */
    INTERNET_SLOT_OVERLAY_C = 40         /* entry 10 */
};

/* register form: calls TestPETMenuDataFlag outside this file, which has no typed C interface yet */
bool pet_menu_data_flag_set(u32 mode) {
    R0 = mode;
    GUEST_CALL(TestPETMenuDataFlag);
    return !ZERO_FLAG();          /* Z clear: check says "skip the scene update" */
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_set_dispatch_80339CC(u32 bank, u32 flag) {
    R0 = bank;                    /* movflag loads the flag bank into r0 ... */
    R1 = flag;                    /* ... and the flag index into r1 */
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();
}

/* register form: calls callback_noop_8033A7C outside this file, which has no typed C interface yet */
static void call_callback_noop_8033A7C(u32 self) {
    R5 = self;
    GUEST_CALL(callback_noop_8033A7C);
}

/* register form: calls battle_initBattleStartOverlay_8033A80 outside this file, which has no typed C interface yet */
static void call_sub_8033A80(u32 self) {
    R5 = self;
    GUEST_CALL(battle_initBattleStartOverlay_8033A80);
}

/* register form: calls onUpdateInRealWorld_8033A96 outside this file, which has no typed C interface yet */
static void call_onUpdateInRealWorld_8033A96(u32 self) {
    R5 = self;
    GUEST_CALL(onUpdateInRealWorld_8033A96);
}

/* register form: calls battle_runStartAnimFrame outside this file, which has no typed C interface yet */
static void call_sub_8033AB0(u32 self) {
    R5 = self;
    GUEST_CALL(battle_runStartAnimFrame);
}

/* register form: calls battle_resetState_8033AC4 outside this file, which has no typed C interface yet */
static void call_battle_resetState_8033AC4(u32 self) {
    R5 = self;
    GUEST_CALL(battle_resetState_8033AC4);
}

/* register form: calls battle_stepBattleStartOverlay outside this file, which has no typed C interface yet */
static void call_sub_8033ADC(u32 self) {
    R5 = self;
    GUEST_CALL(battle_stepBattleStartOverlay);
}

/* register form: calls battle_queueBattleIntroOam outside this file, which has no typed C interface yet */
static void call_sub_8033AF0(u32 self) {
    R5 = self;
    GUEST_CALL(battle_queueBattleIntroOam);
}

/* register form: calls noop_8033B08 outside this file, which has no typed C interface yet */
static void call_noop_8033B08(u32 self) {
    R5 = self;
    GUEST_CALL(noop_8033B08);
}

/* register form: calls ow_drawInternetHud outside this file, which has no typed C interface yet */
static void call_sub_8033B0C(S2011E30 *self) {
    R5 = (u32)(uintptr_t)self;
    GUEST_CALL(ow_drawInternetHud);
}

/* register form: calls onUpdateInInternet_8033B1E outside this file, which has no typed C interface yet */
static void call_onUpdateInInternet_8033B1E(S2011E30 *self) {
    R5 = (u32)(uintptr_t)self;
    GUEST_CALL(onUpdateInInternet_8033B1E);
}

/* register form: calls internet_updateOverworldHud outside this file, which has no typed C interface yet */
static void call_sub_8033B30(S2011E30 *self) {
    R5 = (u32)(uintptr_t)self;
    GUEST_CALL(internet_updateOverworldHud);
}

/* register form: calls internet_redrawOverworldUi outside this file, which has no typed C interface yet */
static void call_sub_8033B46(S2011E30 *self) {
    R5 = (u32)(uintptr_t)self;
    GUEST_CALL(internet_redrawOverworldUi);
}

/* register form: calls ow_drawHudOverlays outside this file, which has no typed C interface yet */
static void call_sub_8033B5C(S2011E30 *self) {
    R5 = (u32)(uintptr_t)self;
    GUEST_CALL(ow_drawHudOverlays);
}

/* register form: calls ow_drawOverworldHud outside this file, which has no typed C interface yet */
static void call_sub_8033B6E(S2011E30 *self) {
    R5 = (u32)(uintptr_t)self;
    GUEST_CALL(ow_drawOverworldHud);
}

/* Run the real-world handler for the table byte offset `slot`
 * (JumpTable8033A1C entry slot / 4). */
static void run_real_world_handler(u32 slot, u32 self) {
    switch (slot) {
    case REAL_SLOT_NOOP:
        call_callback_noop_8033A7C(self);
        break;
    case REAL_SLOT_START_OVERLAY:
    case REAL_SLOT_START_OVERLAY_B:
    case REAL_SLOT_START_OVERLAY_C:
        call_sub_8033A80(self);
        break;
    case REAL_SLOT_UPDATE_A:
    case REAL_SLOT_UPDATE_B:
    case REAL_SLOT_UPDATE_C:
        call_onUpdateInRealWorld_8033A96(self);
        break;
    case REAL_SLOT_START_ANIM:
        call_sub_8033AB0(self);
        break;
    case REAL_SLOT_RESET:
        call_battle_resetState_8033AC4(self);
        break;
    case REAL_SLOT_STEP_OVERLAY:
        call_sub_8033ADC(self);
        break;
    case REAL_SLOT_INTRO_OAM:
        call_sub_8033AF0(self);
        break;
    }
}

/* Run the internet handler for the table byte offset `slot`
 * (JumpTableInternet8033A4C entry slot / 4). */
static void run_internet_handler(u32 slot, S2011E30 *self) {
    switch (slot) {
    case INTERNET_SLOT_NOOP:
        call_noop_8033B08((u32)(uintptr_t)self);
        break;
    case INTERNET_SLOT_OVERLAY:
    case INTERNET_SLOT_OVERLAY_B:
    case INTERNET_SLOT_OVERLAY_C:
        call_sub_8033B0C(self);
        break;
    case INTERNET_SLOT_UPDATE_A:
    case INTERNET_SLOT_UPDATE_B:
    case INTERNET_SLOT_UPDATE_C:
        call_onUpdateInInternet_8033B1E(self);
        break;
    case INTERNET_SLOT_HUD:
        call_sub_8033B30(self);
        break;
    case INTERNET_SLOT_REDRAW:
        call_sub_8033B46(self);
        break;
    case INTERNET_SLOT_HUD_OVERLAYS:
        call_sub_8033B5C(self);
        break;
    case INTERNET_SLOT_OVERWORLD_HUD:
        call_sub_8033B6E(self);
        break;
    }
}

/* Advance the PET menu scene by one tick. The handler callees leave their
 * results in the guest registers; the adapter restores the caller's
 * saved values afterwards. */
void dispatch_pet_menu_scene(void) {
    if (pet_menu_data_flag_set(1))
        return;

    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapGroup = gameState->MapGroup;

    if (mapGroup >= INTERNET_MAP_GROUP_START) {
        /* Internet: the state byte indexes the internet table directly. */
        u32 slot = eS2011E30.Idx_04 * STATE_SLOT_BYTES;
        run_internet_handler(slot, &eS2011E30);
        return;
    }

    /* Real world: each state owns two table entries; the CopyBot/PetNavi
     * event flags pick between them. State 0 always lands on entry 0 and
     * never consults the flags. */
    u32 state = eS2011E30.Idx_04;
    u32 slot;
    if (state == 0)
        slot = REAL_SLOT_NOOP;
    else if (event_flag_set_dispatch_80339CC(PET_MENU_FLAG_BANK, PET_MENU_FLAG_COPYBOT))
        slot = state * STATE_SLOT_BYTES - HANDLER_ENTRY_BYTES;
    else if (event_flag_set_dispatch_80339CC(PET_MENU_FLAG_BANK, PET_MENU_FLAG_PET_NAVI))
        slot = state * STATE_SLOT_BYTES;
    else
        slot = state * STATE_SLOT_BYTES - HANDLER_ENTRY_BYTES;  /* neither flag: odd entry */

    run_real_world_handler(slot, A_eS2011E30);
}

/* Entry point: runs one tick of the PET menu scene dispatcher. The
 * caller's saved values are handed back unchanged, since the handlers
 * are guest code that clobbers them. */
Next dispatch_80339CC(void) {
    u32 callerR4 = R4, callerR5 = R5, callerR6 = R6, callerR7 = R7;
    dispatch_pet_menu_scene();
    R4 = callerR4, R5 = callerR5, R6 = callerR6, R7 = callerR7;
    RETURN_TO_CALLER();
}

/* ── callback_noop_8033A7C ── */
/* callback_noop_8033A7C: 08033A7C-08033A80 THUMB, bn6f asm03_1_0.s:364
 * Empty callback. The original pushes LR and pops it straight back into PC,
 * so it does nothing except return to the caller. SP and memory are unchanged. */
static void callback_noop(void) {
}

/* inputs: lr; outputs: none */
Next callback_noop_8033A7C(void) {
    callback_noop();
    RETURN_TO_CALLER();
}

/* ── battle_initBattleStartOverlay_8033A80 ── */
/* Typed callees of the battle-start overlay setup (defined elsewhere). */
void apply_offset_and_tick(u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr);
void draw_battle_start_overlay(u32 table_index);
void queue_navi_gfx(u32 base_offset);

/* Set up the battle-start overlay: queue its OAM frame (frame index 0),
 * draw the overlay (index 0), then transfer its graphics (index 0).
 * None of the calls changes the state pointer, so it is returned unchanged. */
static u32 init_battle_start_overlay(Rec_apply_offset_and_tick_state_ptr *state_ptr) {
    apply_offset_and_tick(0, state_ptr);
    draw_battle_start_overlay(0);
    queue_navi_gfx(0);
    return (uintptr_t)state_ptr;
}

/* battle_initBattleStartOverlay_8033A80(state pointer in R5) -> state pointer in R5 */
Next battle_initBattleStartOverlay_8033A80(void) {
    R5 = init_battle_start_overlay(G(Rec_apply_offset_and_tick_state_ptr, R5));
    RETURN_TO_CALLER();
}

/* ── onUpdateInRealWorld_8033A96 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_offset_and_tick(u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr);
/* generated wrapper: sprite_queueOamByFrameIndex_8033B80 calls its typed function apply_offset_and_tick directly (C values, no guest registers) */
static inline void call_sprite_queueOamByFrameIndex_8033B80_onUpdateInRealWorld_8033A96(u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr) {
    apply_offset_and_tick(index, state_ptr);
}

void draw_battle_start_overlay(u32 table_index);
/* generated wrapper: battle_drawBattleStartOverlay_8033F80 calls its typed function draw_battle_start_overlay directly (C values, no guest registers) */
static inline void call_battle_drawBattleStartOverlay_8033F80_onUpdateInRealWorld_8033A96(u32 table_index) {
    draw_battle_start_overlay(table_index);
}

u32 queue_real_world_navi_icon_oam(void);
/* generated wrapper: battleObject_queueRealWorldNaviIconOAM_8033BE8 calls its typed function queue_real_world_navi_icon_oam directly (C values, no guest registers) */
static inline void call_battleObject_queueRealWorldNaviIconOAM_8033BE8_onUpdateInRealWorld_8033A96(void) {
    queue_real_world_navi_icon_oam();
}

void queue_navi_gfx(u32 base_offset);
/* generated wrapper: gfxTransfer_8033DA0 calls its typed function queue_navi_gfx directly (C values, no guest registers) */
static inline void call_gfxTransfer_8033DA0_onUpdateInRealWorld_8033A96(u32 base_offset) {
    queue_navi_gfx(base_offset);
}

/* Per-frame update of the real-world battle object: queue its sprite frame,
 * draw the battle-start overlay, queue the Navi icon OAM entry, then run the
 * graphics transfer. Each call uses argument 0 except the sprite queue, which
 * takes the battle object. */
static void update_real_world_battle_object(Rec_apply_offset_and_tick_state_ptr *battle_object) {
    call_sprite_queueOamByFrameIndex_8033B80_onUpdateInRealWorld_8033A96(0, battle_object);
    call_battle_drawBattleStartOverlay_8033F80_onUpdateInRealWorld_8033A96(0);
    call_battleObject_queueRealWorldNaviIconOAM_8033BE8_onUpdateInRealWorld_8033A96();
    call_gfxTransfer_8033DA0_onUpdateInRealWorld_8033A96(0);
}

Next onUpdateInRealWorld_8033A96(void) {
    update_real_world_battle_object(G(Rec_apply_offset_and_tick_state_ptr, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runStartAnimFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_a, anim_state, scratch_b, scratch_c; } call_sprite_queueOamByFrameIndex_8033B80_result_battle_runStartAnimFrame;
/* register form: generated wrapper: sprite_queueOamByFrameIndex_8033B80 has no typed C interface yet */
static inline call_sprite_queueOamByFrameIndex_8033B80_result_battle_runStartAnimFrame call_sprite_queueOamByFrameIndex_8033B80_battle_runStartAnimFrame(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_queueOamByFrameIndex_8033B80);
    return (call_sprite_queueOamByFrameIndex_8033B80_result_battle_runStartAnimFrame){ R4, R5, R6, R7 };
}

typedef struct { u32 scratch_a, anim_state, scratch_b, scratch_c; } call_battle_drawBattleStartOverlay_8033F80_result_battle_runStartAnimFrame;
/* register form: generated wrapper: battle_drawBattleStartOverlay_8033F80 has no typed C interface yet */
static inline call_battle_drawBattleStartOverlay_8033F80_result_battle_runStartAnimFrame call_battle_drawBattleStartOverlay_8033F80_battle_runStartAnimFrame(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_drawBattleStartOverlay_8033F80);
    return (call_battle_drawBattleStartOverlay_8033F80_result_battle_runStartAnimFrame){ R4, R5, R6, R7 };
}

typedef struct { u32 toolkit; } call_updateChipSlotGfx_8033C68_result;
/* register form: generated wrapper: updateChipSlotGfx_8033C68 has no typed C interface yet */
static inline call_updateChipSlotGfx_8033C68_result call_updateChipSlotGfx_8033C68(u32 r5) {
    R5 = r5;
    GUEST_CALL(updateChipSlotGfx_8033C68);
    return (call_updateChipSlotGfx_8033C68_result){ R10 };
}

/* battle_runStartAnimFrame (08033AB0): draws one frame of the battle start animation.
 * Queues the start sprite frame 0, draws the start overlay, then updates the chip slot
 * graphics. The animation state returned by each callee feeds the next call.
 * Returns the animation state handed to the chip slot update, which the entry
 * leaves in the animation state register. */
static u32 run_start_anim_frame(u32 anim_state) {
    u32 state = anim_state;

    /* Queue sprite frame 0 for the start animation. */
    state = call_sprite_queueOamByFrameIndex_8033B80_battle_runStartAnimFrame(0, state).anim_state;

    /* Draw the start overlay (frame 0). */
    state = call_battle_drawBattleStartOverlay_8033F80_battle_runStartAnimFrame(0).anim_state;

    /* Refresh the chip slot graphics using the current animation state. */
    call_updateChipSlotGfx_8033C68(state);

    return state;
}

/* battle_runStartAnimFrame: r5 = animation state in and out. */
Next battle_runStartAnimFrame(void) {
    R5 = run_start_anim_frame(R5);
    RETURN_TO_CALLER();
}

/* ── battle_resetState_8033AC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_queueOamByFrameIndex_8033B80 has no typed C interface yet */
typedef struct { u32 scratch_a, state_ptr, scratch_b, scratch_c; } call_sprite_queueOamByFrameIndex_8033B80_result;
static inline call_sprite_queueOamByFrameIndex_8033B80_result call_sprite_queueOamByFrameIndex_8033B80(u32 frame_index, u32 work_ptr) { /* register form: calls sprite_queueOamByFrameIndex_8033B80, which has no typed C interface yet (noted by the tool) */
    R0 = frame_index;
    R5 = work_ptr;
    GUEST_CALL(sprite_queueOamByFrameIndex_8033B80);
    return (call_sprite_queueOamByFrameIndex_8033B80_result){ R4, R5, R6, R7 };
}

/* register form: generated wrapper: battle_drawBattleStartOverlay_8033F80 has no typed C interface yet */
typedef struct { u32 scratch_a, state_ptr, scratch_b, scratch_c; } call_battle_drawBattleStartOverlay_8033F80_result;
static inline call_battle_drawBattleStartOverlay_8033F80_result call_battle_drawBattleStartOverlay_8033F80(u32 frame_index) { /* register form: calls battle_drawBattleStartOverlay_8033F80, which has no typed C interface yet (noted by the tool) */
    R0 = frame_index;
    GUEST_CALL(battle_drawBattleStartOverlay_8033F80);
    return (call_battle_drawBattleStartOverlay_8033F80_result){ R4, R5, R6, R7 };
}

/* register form: generated wrapper: updateChipSlotGfx_8033C68 has no typed C interface yet */
typedef struct { u32 toolkit; } call_updateChipSlotGfx_8033C68_result_battle_resetState_8033AC4;
static inline call_updateChipSlotGfx_8033C68_result_battle_resetState_8033AC4 call_updateChipSlotGfx_8033C68_battle_resetState_8033AC4(u32 work_ptr) { /* register form: calls updateChipSlotGfx_8033C68, which has no typed C interface yet (noted by the tool) */
    R5 = work_ptr;
    GUEST_CALL(updateChipSlotGfx_8033C68);
    return (call_updateChipSlotGfx_8033C68_result_battle_resetState_8033AC4){ R10 };
}

/* register form: generated wrapper: battleObject_queueRealWorldNaviIconOAM_8033BE8 has no typed C interface yet */
typedef struct { u32 result_0, result_1, result_2, result_3, result_4, result_5, result_6, result_7; bool z, n, c, v; } call_battleObject_queueRealWorldNaviIconOAM_8033BE8_result;
static inline call_battleObject_queueRealWorldNaviIconOAM_8033BE8_result call_battleObject_queueRealWorldNaviIconOAM_8033BE8(void) { /* register form: calls battleObject_queueRealWorldNaviIconOAM_8033BE8, which has no typed C interface yet (noted by the tool) */
    GUEST_CALL(battleObject_queueRealWorldNaviIconOAM_8033BE8);
    return (call_battleObject_queueRealWorldNaviIconOAM_8033BE8_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_resetState: queue the battle-start sprite, draw the battle-start
 * overlay, refresh the chip slot graphics and queue the Navi icon.
 * Returns the battle work-area pointer as the Navi icon call leaves it. */
static u32 battle_resetState(u32 work_ptr) {
    /* Queue sprite frame 0. Its result carries the work-area pointer. */
    work_ptr = call_sprite_queueOamByFrameIndex_8033B80(0, work_ptr).state_ptr;

    /* Draw the battle-start overlay (frame 0). Its result carries the work-area pointer. */
    work_ptr = call_battle_drawBattleStartOverlay_8033F80(0).state_ptr;

    /* Refresh the chip slot graphics using the current work area. */
    call_updateChipSlotGfx_8033C68_battle_resetState_8033AC4(work_ptr);

    /* Queue the real-world Navi icon OAM entry. The work-area pointer is its result_5. */
    return call_battleObject_queueRealWorldNaviIconOAM_8033BE8().result_5;
}

Next battle_resetState_8033AC4(void) {
    R5 = battle_resetState(R5);
    RETURN_TO_CALLER();
}

/* ── battle_stepBattleStartOverlay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamByFrameIndex_8033B80_result_battle_stepBattleStartOverlay;
/* register form: generated wrapper: sprite_queueOamByFrameIndex_8033B80 has no typed C interface yet */
static inline call_sprite_queueOamByFrameIndex_8033B80_result_battle_stepBattleStartOverlay call_sprite_queueOamByFrameIndex_8033B80_battle_stepBattleStartOverlay(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_queueOamByFrameIndex_8033B80);
    return (call_sprite_queueOamByFrameIndex_8033B80_result_battle_stepBattleStartOverlay){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_drawBattleStartOverlay_8033F80_result_battle_stepBattleStartOverlay;
/* register form: generated wrapper: battle_drawBattleStartOverlay_8033F80 has no typed C interface yet */
static inline call_battle_drawBattleStartOverlay_8033F80_result_battle_stepBattleStartOverlay call_battle_drawBattleStartOverlay_8033F80_battle_stepBattleStartOverlay(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_drawBattleStartOverlay_8033F80);
    return (call_battle_drawBattleStartOverlay_8033F80_result_battle_stepBattleStartOverlay){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_animateIntroOverlayFrame_8033CF0_result_battle_stepBattleStartOverlay;
/* register form: generated wrapper: battle_animateIntroOverlayFrame_8033CF0 has no typed C interface yet */
static inline call_battle_animateIntroOverlayFrame_8033CF0_result_battle_stepBattleStartOverlay call_battle_animateIntroOverlayFrame_8033CF0_battle_stepBattleStartOverlay(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_animateIntroOverlayFrame_8033CF0);
    return (call_battle_animateIntroOverlayFrame_8033CF0_result_battle_stepBattleStartOverlay){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Step the battle-start overlay once: queue its sprite entry, draw the overlay,
 * then advance the intro animation. Each call returns the r5 it leaves behind,
 * and the next call uses that value. */
static void step_battle_start_overlay(u32 overlay_state) {
    u32 state = call_sprite_queueOamByFrameIndex_8033B80_battle_stepBattleStartOverlay(1, overlay_state).r5;
    state = call_battle_drawBattleStartOverlay_8033F80_battle_stepBattleStartOverlay(0).r5;
    call_battle_animateIntroOverlayFrame_8033CF0_battle_stepBattleStartOverlay(state);
}

/* battle_stepBattleStartOverlay: r5 -> (none); the callees leave their own flags and registers */
Next battle_stepBattleStartOverlay(void) {
    step_battle_start_overlay(R5);
    RETURN_TO_CALLER();
}

/* ── battle_queueBattleIntroOam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamByFrameIndex_8033B80_result_battle_queueBattleIntroOam;
/* register form: generated wrapper: sprite_queueOamByFrameIndex_8033B80 has no typed C interface yet */
static inline call_sprite_queueOamByFrameIndex_8033B80_result_battle_queueBattleIntroOam call_sprite_queueOamByFrameIndex_8033B80_battle_queueBattleIntroOam(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_queueOamByFrameIndex_8033B80);
    return (call_sprite_queueOamByFrameIndex_8033B80_result_battle_queueBattleIntroOam){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_drawBattleStartOverlay_8033F80_result_battle_queueBattleIntroOam;
/* register form: generated wrapper: battle_drawBattleStartOverlay_8033F80 has no typed C interface yet */
static inline call_battle_drawBattleStartOverlay_8033F80_result_battle_queueBattleIntroOam call_battle_drawBattleStartOverlay_8033F80_battle_queueBattleIntroOam(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_drawBattleStartOverlay_8033F80);
    return (call_battle_drawBattleStartOverlay_8033F80_result_battle_queueBattleIntroOam){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_battle_animateIntroOverlayFrame_8033CF0_result;
/* register form: generated wrapper: battle_animateIntroOverlayFrame_8033CF0 has no typed C interface yet */
static inline call_battle_animateIntroOverlayFrame_8033CF0_result call_battle_animateIntroOverlayFrame_8033CF0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_animateIntroOverlayFrame_8033CF0);
    return (call_battle_animateIntroOverlayFrame_8033CF0_result){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleObject_queueRealWorldNaviIconOAM_8033BE8_result_battle_queueBattleIntroOam;
/* register form: generated wrapper: battleObject_queueRealWorldNaviIconOAM_8033BE8 has no typed C interface yet */
static inline call_battleObject_queueRealWorldNaviIconOAM_8033BE8_result_battle_queueBattleIntroOam call_battleObject_queueRealWorldNaviIconOAM_8033BE8_battle_queueBattleIntroOam(void) {
    GUEST_CALL(battleObject_queueRealWorldNaviIconOAM_8033BE8);
    return (call_battleObject_queueRealWorldNaviIconOAM_8033BE8_result_battle_queueBattleIntroOam){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Queue the battle-intro OAM entries: the intro sprite (frame 1), the start
 * overlay (mode 0), the intro overlay frame, and the real-world Navi icon.
 * r5 is threaded through each call the way the original passes it along.
 * The final call leaves the result registers and flags for the caller. */
static void queue_battle_intro_oam(u32 r5) {
    r5 = call_sprite_queueOamByFrameIndex_8033B80_battle_queueBattleIntroOam(1, r5).r5;
    r5 = call_battle_drawBattleStartOverlay_8033F80_battle_queueBattleIntroOam(0).r5;
    call_battle_animateIntroOverlayFrame_8033CF0(r5);
    call_battleObject_queueRealWorldNaviIconOAM_8033BE8_battle_queueBattleIntroOam();
}

/* Thin adapter: r5 in, results and flags are left by the last call. */
Next battle_queueBattleIntroOam(void) {
    queue_battle_intro_oam(R5);
    RETURN_TO_CALLER();
}

/* ── noop_8033B08 ── */
/* Do nothing: this is an empty stub called for its side-effect-free placeholder role. */

static void noop_8033B08_typed(void) {
    /* The original simply pushes lr and returns immediately. */
}

Next noop_8033B08(void) {
    noop_8033B08_typed();
    RETURN_TO_CALLER();
}

/* ── ow_drawInternetHud ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8; } call_internet_drawHpDigits_8033E0C_result_ow_drawInternetHud;
/* register form: generated wrapper: internet_drawHpDigits_8033E0C has no typed C interface yet */
static inline call_internet_drawHpDigits_8033E0C_result_ow_drawInternetHud call_internet_drawHpDigits_8033E0C_ow_drawInternetHud(S2011E30 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(internet_drawHpDigits_8033E0C);
    return (call_internet_drawHpDigits_8033E0C_result_ow_drawInternetHud){ R2, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_battle_drawBattleStartOverlay_8033F80_result_ow_drawInternetHud;
/* register form: generated wrapper: battle_drawBattleStartOverlay_8033F80 has no typed C interface yet */
static inline call_battle_drawBattleStartOverlay_8033F80_result_ow_drawInternetHud call_battle_drawBattleStartOverlay_8033F80_ow_drawInternetHud(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_drawBattleStartOverlay_8033F80);
    return (call_battle_drawBattleStartOverlay_8033F80_result_ow_drawInternetHud){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_RenderMapName_8033EE8_result_ow_drawInternetHud;
/* register form: generated wrapper: RenderMapName_8033EE8 has no typed C interface yet */
static inline call_RenderMapName_8033EE8_result_ow_drawInternetHud call_RenderMapName_8033EE8_ow_drawInternetHud(void) {
    GUEST_CALL(RenderMapName_8033EE8);
    return (call_RenderMapName_8033EE8_result_ow_drawInternetHud){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draws the internet-mode HUD: HP digits for the object in r5, the battle-start
 * overlay (flag 1), then the map name. Each draw call leaves its own results in
 * the guest registers, and the original does not use them, so nothing is returned. */
static void draw_internet_hud(S2011E30 *self) {
    call_internet_drawHpDigits_8033E0C_ow_drawInternetHud(self);
    call_battle_drawBattleStartOverlay_8033F80_ow_drawInternetHud(1);
    call_RenderMapName_8033EE8_ow_drawInternetHud();
}

/* ow_drawInternetHud(r5 = self, lr = return address) */
Next ow_drawInternetHud(void) {
    draw_internet_hud(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── onUpdateInInternet_8033B1E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8; } call_internet_drawHpDigits_8033E0C_result_onUpdateInInternet_8033B1E;
/* register form: generated wrapper: internet_drawHpDigits_8033E0C has no typed C interface yet */
static inline call_internet_drawHpDigits_8033E0C_result_onUpdateInInternet_8033B1E call_internet_drawHpDigits_8033E0C_onUpdateInInternet_8033B1E(S2011E30 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(internet_drawHpDigits_8033E0C);
    return (call_internet_drawHpDigits_8033E0C_result_onUpdateInInternet_8033B1E){ R2, R4, R5, R6, R7, R8 };
}

void draw_battle_start_overlay(u32 table_index);
/* generated wrapper: battle_drawBattleStartOverlay_8033F80 calls its typed function draw_battle_start_overlay directly (C values, no guest registers) */
static inline void call_battle_drawBattleStartOverlay_8033F80_onUpdateInInternet_8033B1E(u32 table_index) {
    draw_battle_start_overlay(table_index);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_RenderMapName_8033EE8_result_onUpdateInInternet_8033B1E;
/* register form: generated wrapper: RenderMapName_8033EE8 has no typed C interface yet */
static inline call_RenderMapName_8033EE8_result_onUpdateInInternet_8033B1E call_RenderMapName_8033EE8_onUpdateInInternet_8033B1E(void) {
    GUEST_CALL(RenderMapName_8033EE8);
    return (call_RenderMapName_8033EE8_result_onUpdateInInternet_8033B1E){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draw the Internet HP digits, draw the battle-start overlay with flag 1,
 * then render the map name. Matches the original's three calls in order. */
static void update_in_internet(S2011E30 *self) {
    call_internet_drawHpDigits_8033E0C_onUpdateInInternet_8033B1E(self);
    call_battle_drawBattleStartOverlay_8033F80_onUpdateInInternet_8033B1E(1);
    call_RenderMapName_8033EE8_onUpdateInInternet_8033B1E();
}

/* onUpdateInInternet_8033B1E: (r5 = self) -> r8 r9 r10 r11 r12 (left by RenderMapName) */
Next onUpdateInInternet_8033B1E(void) {
    update_in_internet(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── internet_updateOverworldHud ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8; } call_internet_drawHpDigits_8033E0C_result_internet_updateOverworldHud;
/* register form: generated wrapper: internet_drawHpDigits_8033E0C has no typed C interface yet */
static inline call_internet_drawHpDigits_8033E0C_result_internet_updateOverworldHud call_internet_drawHpDigits_8033E0C_internet_updateOverworldHud(S2011E30 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(internet_drawHpDigits_8033E0C);
    return (call_internet_drawHpDigits_8033E0C_result_internet_updateOverworldHud){ R2, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_battle_drawBattleStartOverlay_8033F80_result_internet_updateOverworldHud;
/* register form: generated wrapper: battle_drawBattleStartOverlay_8033F80 has no typed C interface yet */
static inline call_battle_drawBattleStartOverlay_8033F80_result_internet_updateOverworldHud call_battle_drawBattleStartOverlay_8033F80_internet_updateOverworldHud(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_drawBattleStartOverlay_8033F80);
    return (call_battle_drawBattleStartOverlay_8033F80_result_internet_updateOverworldHud){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_internet_tickAlertSoundTimer_result_internet_updateOverworldHud;
/* register form: generated wrapper: internet_tickAlertSoundTimer has no typed C interface yet */
static inline call_internet_tickAlertSoundTimer_result_internet_updateOverworldHud call_internet_tickAlertSoundTimer_internet_updateOverworldHud(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(internet_tickAlertSoundTimer);
    return (call_internet_tickAlertSoundTimer_result_internet_updateOverworldHud){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_RenderMapName_8033EE8_result_internet_updateOverworldHud;
/* register form: generated wrapper: RenderMapName_8033EE8 has no typed C interface yet */
static inline call_RenderMapName_8033EE8_result_internet_updateOverworldHud call_RenderMapName_8033EE8_internet_updateOverworldHud(void) {
    GUEST_CALL(RenderMapName_8033EE8);
    return (call_RenderMapName_8033EE8_result_internet_updateOverworldHud){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Refresh the overworld HUD: HP digits, battle-start overlay, alert sound timer, map name.
 * `hud` is the HUD state pointer the original passes in r5 (S2011E30). */
static void update_overworld_hud(S2011E30 *hud) {
    call_internet_drawHpDigits_8033E0C_internet_updateOverworldHud(hud);

    /* Overlay mode 1 reports its result registers (r2, r5) to the alert timer. */
    call_battle_drawBattleStartOverlay_8033F80_result_internet_updateOverworldHud overlay =
        call_battle_drawBattleStartOverlay_8033F80_internet_updateOverworldHud(1);
    call_internet_tickAlertSoundTimer_internet_updateOverworldHud(overlay.r2, overlay.r5);

    call_RenderMapName_8033EE8_internet_updateOverworldHud();
}

/* internet_updateOverworldHud(r5 = HUD state) -> nothing; flags and registers
 * are left by the last wrapper call (RenderMapName). */
Next internet_updateOverworldHud(void) {
    update_overworld_hud(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── internet_redrawOverworldUi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* result field names are inferred from the callees' summaries */
typedef struct { u32 hp_block_template, oam_dst, ui_state, digit_count, hp_block_index, hp_value; } call_internet_drawHpDigits_8033E0C_result;
/* register form: generated wrapper: internet_drawHpDigits_8033E0C has no typed C interface yet */
static inline call_internet_drawHpDigits_8033E0C_result call_internet_drawHpDigits_8033E0C(S2011E30 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(internet_drawHpDigits_8033E0C);
    return (call_internet_drawHpDigits_8033E0C_result){ R2, R4, R5, R6, R7, R8 };
}

typedef struct { u32 alert_timer, overlay_dma_src; S2011E30 *ui_state; u32 oam_entry, frame_index; } call_battle_drawBattleStartOverlay_8033F80_result_internet_redrawOverworldUi;
/* register form: generated wrapper: battle_drawBattleStartOverlay_8033F80 has no typed C interface yet */
static inline call_battle_drawBattleStartOverlay_8033F80_result_internet_redrawOverworldUi call_battle_drawBattleStartOverlay_8033F80_internet_redrawOverworldUi(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_drawBattleStartOverlay_8033F80);
    return (call_battle_drawBattleStartOverlay_8033F80_result_internet_redrawOverworldUi){ R2, R4, G(S2011E30, R5), R6, R7 };
}

TimerTickResult_internet_tickAlertSoundTimer tick_alert_sound_timer(u32 r2, S2011E30 *r5);
/* generated wrapper: internet_tickAlertSoundTimer calls its typed function tick_alert_sound_timer directly (C values, no guest registers) */
static inline void call_internet_tickAlertSoundTimer(u32 r2, S2011E30 *r5) {
    tick_alert_sound_timer(r2, r5);
}

typedef struct { u32 name_text, name_len, banner_tile, banner_rows, text_dst, text_src, tile_count, char_index, tile_base, text_row, toolkit, text_x, text_y; bool z, n, c, v; } call_RenderMapName_8033EE8_result;
/* register form: generated wrapper: RenderMapName_8033EE8 has no typed C interface yet */
static inline call_RenderMapName_8033EE8_result call_RenderMapName_8033EE8(void) {
    GUEST_CALL(RenderMapName_8033EE8);
    return (call_RenderMapName_8033EE8_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Redraw the overworld UI: HP digits, battle-start overlay, alert sound timer,
 * then the map name. The map name's outputs are what the caller sees. */
static void redraw_overworld_ui(S2011E30 *self_state) {
    /* HP digits read the caller's UI state. */
    call_internet_drawHpDigits_8033E0C(self_state);

    /* Battle-start overlay in mode 1. The alert timer takes the overlay's timer and UI state. */
    call_battle_drawBattleStartOverlay_8033F80_result_internet_redrawOverworldUi overlay =
        call_battle_drawBattleStartOverlay_8033F80_internet_redrawOverworldUi(1);
    call_internet_tickAlertSoundTimer(overlay.alert_timer, overlay.ui_state);

    /* Map name draws last; its outputs stay in the guest registers. */
    call_RenderMapName_8033EE8();
}

/* internet_redrawOverworldUi: self state from the caller; outputs come from RenderMapName. */
Next internet_redrawOverworldUi(void) {
    redraw_overworld_ui(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── ow_drawHudOverlays ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8; } call_internet_drawHpDigits_8033E0C_result_ow_drawHudOverlays;
/* register form: generated wrapper: internet_drawHpDigits_8033E0C has no typed C interface yet */
static inline call_internet_drawHpDigits_8033E0C_result_ow_drawHudOverlays call_internet_drawHpDigits_8033E0C_ow_drawHudOverlays(S2011E30 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(internet_drawHpDigits_8033E0C);
    return (call_internet_drawHpDigits_8033E0C_result_ow_drawHudOverlays){ R2, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_battle_drawBattleStartOverlay_8033F80_result_ow_drawHudOverlays;
/* register form: generated wrapper: battle_drawBattleStartOverlay_8033F80 has no typed C interface yet */
static inline call_battle_drawBattleStartOverlay_8033F80_result_ow_drawHudOverlays call_battle_drawBattleStartOverlay_8033F80_ow_drawHudOverlays(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_drawBattleStartOverlay_8033F80);
    return (call_battle_drawBattleStartOverlay_8033F80_result_ow_drawHudOverlays){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_RenderMapName_8033EE8_result_ow_drawHudOverlays;
/* register form: generated wrapper: RenderMapName_8033EE8 has no typed C interface yet */
static inline call_RenderMapName_8033EE8_result_ow_drawHudOverlays call_RenderMapName_8033EE8_ow_drawHudOverlays(void) {
    GUEST_CALL(RenderMapName_8033EE8);
    return (call_RenderMapName_8033EE8_result_ow_drawHudOverlays){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draw the overlay HUD elements for the overworld: the HP digits for the
 * object in r5, the battle-start overlay (argument 1), then the map name.
 * Each step is a call into the game's own draw routines, which leave their
 * results in the registers the caller expects. */
static void draw_hud_overlays(S2011E30 *hudObject) {
    call_internet_drawHpDigits_8033E0C_ow_drawHudOverlays(hudObject);
    call_battle_drawBattleStartOverlay_8033F80_ow_drawHudOverlays(1);
    call_RenderMapName_8033EE8_ow_drawHudOverlays();
}

/* ow_drawHudOverlays: r5 = HUD object. Outputs come from the last draw call. */
Next ow_drawHudOverlays(void) {
    draw_hud_overlays(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── ow_drawOverworldHud ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8; } call_internet_drawHpDigits_8033E0C_result_ow_drawOverworldHud;
/* register form: generated wrapper: internet_drawHpDigits_8033E0C has no typed C interface yet */
static inline call_internet_drawHpDigits_8033E0C_result_ow_drawOverworldHud call_internet_drawHpDigits_8033E0C_ow_drawOverworldHud(S2011E30 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(internet_drawHpDigits_8033E0C);
    return (call_internet_drawHpDigits_8033E0C_result_ow_drawOverworldHud){ R2, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_battle_drawBattleStartOverlay_8033F80_result_ow_drawOverworldHud;
/* register form: generated wrapper: battle_drawBattleStartOverlay_8033F80 has no typed C interface yet */
static inline call_battle_drawBattleStartOverlay_8033F80_result_ow_drawOverworldHud call_battle_drawBattleStartOverlay_8033F80_ow_drawOverworldHud(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_drawBattleStartOverlay_8033F80);
    return (call_battle_drawBattleStartOverlay_8033F80_result_ow_drawOverworldHud){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_RenderMapName_8033EE8_result_ow_drawOverworldHud;
/* register form: generated wrapper: RenderMapName_8033EE8 has no typed C interface yet */
static inline call_RenderMapName_8033EE8_result_ow_drawOverworldHud call_RenderMapName_8033EE8_ow_drawOverworldHud(void) {
    GUEST_CALL(RenderMapName_8033EE8);
    return (call_RenderMapName_8033EE8_result_ow_drawOverworldHud){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draw the overworld HUD: the HP digits, then the battle-start overlay (mode 1), then the map name.
 * hud is the pointer the original keeps in r5 (the S2011E30 state) and passes to the HP digit drawer. */
static void draw_overworld_hud(S2011E30 *hud) {
    call_internet_drawHpDigits_8033E0C_ow_drawOverworldHud(hud);
    call_battle_drawBattleStartOverlay_8033F80_ow_drawOverworldHud(1);
    call_RenderMapName_8033EE8_ow_drawOverworldHud();
}

/* ow_drawOverworldHud: no results of its own; the callees leave their registers and flags as they set them. */
Next ow_drawOverworldHud(void) {
    draw_overworld_hud(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamByFrameIndex_8033B80 ── */
/* register form: calls sprite_queueOamEntryThunk_802FE28 outside this file, which has no typed C interface yet */
static void call_sub_802FE28_sub_8033B80(u32 a1, u16 a2, int a3, int a4) {
    R0 = a1;
    R1 = a2;
    R2 = a3;
    R3 = a4;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
}

/* Address of the per-index offset table in guest ROM. Indexed at runtime by
 * (state byte at r5+5) + r0*0x18, so it must be loaded as raw guest memory. */
#define A_byte_8033BB8 0x08033BB8u

/* Apply the per-index offset and advance the state frame counter.
 * The byte at (byte_8033BB8 + state_byte + r0*0x18) is shifted left 16 and added
 * to a fixed base, forming the routine address handed to sprite_queueOamEntryThunk_802FE28.
 * The state's frame counter (byte at state+5) is then incremented and wrapped at 0x18. */
void apply_offset_and_tick(u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr) {
    u32 state_byte = state_ptr->unk_05;
    u32 table_index = state_byte + index * 0x18u;
    u32 offset = byte_8033BB8[table_index];
    u32 routine_addr = 0x80028003u + (offset << 16);
    u32 frame = state_byte + 1;

    call_sub_802FE28_sub_8033B80(routine_addr, 0xC790, 1, 0);

    if (frame >= 0x18)
        frame = 0;
    state_ptr->unk_05 = frame;
}

Next sprite_queueOamByFrameIndex_8033B80(void) {
    apply_offset_and_tick(R0, G(Rec_apply_offset_and_tick_state_ptr, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_queueRealWorldNaviIconOAM_8033BE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result_battleObject_queueRealWorldNaviIconOAM_8033BE8;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_battleObject_queueRealWorldNaviIconOAM_8033BE8 call_GetCurPETNavi_battleObject_queueRealWorldNaviIconOAM_8033BE8(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_battleObject_queueRealWorldNaviIconOAM_8033BE8){ R0 };
}

typedef struct { u32 r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_battleObject_queueRealWorldNaviIconOAM_8033BE8;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_battleObject_queueRealWorldNaviIconOAM_8033BE8 call_TestEventFlagFromImmediate_battleObject_queueRealWorldNaviIconOAM_8033BE8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_battleObject_queueRealWorldNaviIconOAM_8033BE8){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool z, n; } call_notZero_eByte200AD04_result_battleObject_queueRealWorldNaviIconOAM_8033BE8;
/* register form: generated wrapper: notZero_eByte200AD04 has no typed C interface yet */
static inline call_notZero_eByte200AD04_result_battleObject_queueRealWorldNaviIconOAM_8033BE8 call_notZero_eByte200AD04_battleObject_queueRealWorldNaviIconOAM_8033BE8(void) {
    GUEST_CALL(notZero_eByte200AD04);
    return (call_notZero_eByte200AD04_result_battleObject_queueRealWorldNaviIconOAM_8033BE8){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; } call_QueueWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueWordAlignedGFXTransfer_result call_QueueWordAlignedGFXTransfer_battleObject_queueRealWorldNaviIconOAM_8033BE8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueWordAlignedGFXTransfer);
    return (call_QueueWordAlignedGFXTransfer_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result_battleObject_queueRealWorldNaviIconOAM_8033BE8;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_battleObject_queueRealWorldNaviIconOAM_8033BE8 call_sprite_queueOamEntryThunk_802FE28_battleObject_queueRealWorldNaviIconOAM_8033BE8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_battleObject_queueRealWorldNaviIconOAM_8033BE8){ R0, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Upload the current PET navi's icon graphics to VRAM and queue its OAM entry.
 * Falls back to icon slot 0xC when the navi lookup is invalid, unless the
 * event flag is set. Returns the table offset (index * 4), which the original
 * leaves in r4. */
#define NAVI_ICON_FALLBACK_INDEX  0xC
#define NAVI_ICON_VRAM_DEST       0x6017380
#define NAVI_ICON_TILE_BYTES      0x80
#define NAVI_ICON_OAM_ATTR        0x40120006
#define NAVI_ICON_OAM_POS         0xC79C

u32 queue_real_world_navi_icon_oam(void) {
    u32 icon_index = call_GetCurPETNavi_battleObject_queueRealWorldNaviIconOAM_8033BE8().r0;

    /* EVENT_163 (movflag: r0 = 1, r1 = 99). The fallback check runs only
     * while the flag is clear. */
    bool event_flag_set = !call_TestEventFlagFromImmediate_battleObject_queueRealWorldNaviIconOAM_8033BE8(1, 0x63).z;
    if (!event_flag_set && !call_notZero_eByte200AD04_battleObject_queueRealWorldNaviIconOAM_8033BE8().z)
        icon_index = NAVI_ICON_FALLBACK_INDEX;

    /* Table entries are one word each, so the offset is index * 4. */
    u32 table_offset = icon_index << 2;
    u32 icon_gfx = off_8033C24[table_offset / sizeof(*off_8033C24)];
    call_QueueWordAlignedGFXTransfer_battleObject_queueRealWorldNaviIconOAM_8033BE8(icon_gfx, NAVI_ICON_VRAM_DEST, NAVI_ICON_TILE_BYTES);

    call_sprite_queueOamEntryThunk_802FE28_battleObject_queueRealWorldNaviIconOAM_8033BE8(NAVI_ICON_OAM_ATTR, NAVI_ICON_OAM_POS, 1, 0);
    return table_offset;
}

/* 08033BE8: battleObject_queueRealWorldNaviIconOAM_8033BE8 */
Next battleObject_queueRealWorldNaviIconOAM_8033BE8(void) {
    /* The original's last write to r4 is the table offset (mov/lsl), and the
     * callee wrappers clobber it, so set it here after all calls. */
    R4 = queue_real_world_navi_icon_oam();
    RETURN_TO_CALLER();
}

/* ── updateChipSlotGfx_8033C68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
/* generated wrapper: QueueWordAlignedGFXTransfer calls its typed function queue_gfx_transfer_QueueWordAlignedGFXTransfer directly (C values, no guest registers) */
static inline void call_QueueWordAlignedGFXTransfer_updateChipSlotGfx_8033C68(u32 src, u32 dest, u32 size) {
    queue_gfx_transfer_QueueWordAlignedGFXTransfer(src, dest, size, 3);
}

void queue_navi_gfx(u32 base_offset);
/* generated wrapper: gfxTransfer_8033DA0 calls its typed function queue_navi_gfx directly (C values, no guest registers) */
static inline void call_gfxTransfer_8033DA0(u32 base_offset) {
    queue_navi_gfx(base_offset);
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_updateChipSlotGfx_8033C68;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_updateChipSlotGfx_8033C68 call_sprite_queueOamEntryThunk_802FE28_updateChipSlotGfx_8033C68(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_updateChipSlotGfx_8033C68){ R4, R5, R6, R7 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_updateChipSlotGfx_8033C68(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Chip slot animation step. obj+6 is the animation frame (0..0x11, wrapping to 0).
 * obj+7 is a countdown; when it runs out, the slot plays its sound and resets to 0x60. */
static void update_chip_slot_gfx(Rec_update_chip_slot_gfx_obj *obj) {
    u32 frame = obj->unk_06;
    u32 src = off_8033D2C[frame];
    call_QueueWordAlignedGFXTransfer_updateChipSlotGfx_8033C68(src, 0x6017400, 0x100);

    frame = obj->unk_06;
    call_gfxTransfer_8033DA0(byte_8033CC4[frame]);

    /* Advance to the next frame, wrapping after 18 frames. */
    frame = (u32)obj->unk_06 + 1;
    if (frame >= 0x12)
        frame = 0;
    obj->unk_06 = frame;

    call_sprite_queueOamEntryThunk_802FE28_updateChipSlotGfx_8033C68(0x801740FD, 0xC7A0, 1, 0);
    call_sprite_queueOamEntryThunk_802FE28_updateChipSlotGfx_8033C68(0xA017400D, 0xC7A0, 1, 0);

    /* Tick the countdown. At zero or below, play the sound and restart it.
     * r2 = 1 is still the value set for the second sprite call. */
    s32 timer = (s32)obj->unk_07 - 1;
    if (timer > 0) {
        obj->unk_07 = timer;
    } else {
        call_PlaySoundEffect_updateChipSlotGfx_8033C68(0x9A, 1);
        obj->unk_07 = 0x60;
    }
}

Next updateChipSlotGfx_8033C68(void) {
    update_chip_slot_gfx(G(Rec_update_chip_slot_gfx_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_animateIntroOverlayFrame_8033CF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_battle_animateIntroOverlayFrame_8033CF0;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_animateIntroOverlayFrame_8033CF0 call_QueueEightWordAlignedGFXTransfer_battle_animateIntroOverlayFrame_8033CF0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_animateIntroOverlayFrame_8033CF0){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result_battle_animateIntroOverlayFrame_8033CF0;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_battle_animateIntroOverlayFrame_8033CF0 call_sprite_queueOamEntryThunk_802FE28_battle_animateIntroOverlayFrame_8033CF0(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_battle_animateIntroOverlayFrame_8033CF0){ R0, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Intro overlay: pick this frame's graphics block, copy it to VRAM, then advance
 * the frame counter (wrapping back to 0 after 18 frames) and queue two sprite entries. */
#define INTRO_OVERLAY_FRAME_OFFSET 6
#define INTRO_OVERLAY_FRAME_COUNT  0x12
#define INTRO_OVERLAY_VRAM_DEST    0x6017400
#define INTRO_OVERLAY_COPY_SIZE    0x100

static void battle_animateIntroOverlayFrame(Rec_battle_animateIntroOverlayFrame_overlay *overlay) {
    /* Look up this frame's source graphics from the per-frame pointer table. */
    u32 frame = overlay->unk_06;
    u32 frame_gfx = off_8033D2C[frame];
    call_QueueEightWordAlignedGFXTransfer_battle_animateIntroOverlayFrame_8033CF0(frame_gfx, INTRO_OVERLAY_VRAM_DEST,
                                          INTRO_OVERLAY_COPY_SIZE);

    /* Advance the frame counter, wrapping to 0 at the end of the animation.
     * The counter is re-read after the copy, as the original does. */
    frame = (u32)overlay->unk_06 + 1;
    if (frame >= INTRO_OVERLAY_FRAME_COUNT)
        frame = 0;
    overlay->unk_06 = frame;

    /* Queue the two intro sprite entries. */
    call_sprite_queueOamEntryThunk_802FE28_battle_animateIntroOverlayFrame_8033CF0(0x801740FD, 0xC7A0, 1, 0);
    call_sprite_queueOamEntryThunk_802FE28_battle_animateIntroOverlayFrame_8033CF0(0xA017400D, 0xC7A0, 1, 0);
}

/* battle_animateIntroOverlayFrame_8033CF0(r5 = overlay) */
Next battle_animateIntroOverlayFrame_8033CF0(void) {
    battle_animateIntroOverlayFrame(G(Rec_battle_animateIntroOverlayFrame_overlay, R5));
    RETURN_TO_CALLER();
}

/* ── internet_tickAlertSoundTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R4, R5, R6, R7, R10 };
}

/* Alert sound countdown. The byte at +7 counts down once per tick. When it
 * reaches 1 or below, play the alert sound and reload the counter with 0x60. */
#define ALERT_SOUND_ID      0x9A
#define ALERT_SOUND_RELOAD  0x60
#define OFS_TIMER           7


/* Returns the r2 and r5 values to leave behind. */
TimerTickResult_internet_tickAlertSoundTimer tick_alert_sound_timer(u32 r2, S2011E30 *r5) {
    u32 timer = r5->EffectPending;
    TimerTickResult_internet_tickAlertSoundTimer out = { r2, r5 };

    if (timer > 1) {
        r5->EffectPending = timer - 1;
        return out;
    }

    /* The sound call clobbers r2 and r5, so the reload uses the returned r5. */
    call_PlaySoundEffect_result snd = call_PlaySoundEffect(ALERT_SOUND_ID, r2);
    out.r2 = snd.r2;
    out.r5 = G(S2011E30, snd.r5);
    out.r5->EffectPending = ALERT_SOUND_RELOAD;
    return out;
}

/* internet_tickAlertSoundTimer(r2, r5) -> r2 r5 (r4 r6 r7 r10 come from the sound call) */
Next internet_tickAlertSoundTimer(void) {
    TimerTickResult_internet_tickAlertSoundTimer t = tick_alert_sound_timer(R2, G(S2011E30, R5));
    R2 = t.r2;
    R5 = (u32)(uintptr_t)t.r5;
    RETURN_TO_CALLER();
}

/* ── gfxTransfer_8033DA0 ── */
typedef struct { u32 navi_slot; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0 };
}

typedef struct { u32 flag_value; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool z, n; } call_notZero_eByte200AD04_result;
/* register form: generated wrapper: notZero_eByte200AD04 has no typed C interface yet */
static inline call_notZero_eByte200AD04_result call_notZero_eByte200AD04(void) {
    GUEST_CALL(notZero_eByte200AD04);
    return (call_notZero_eByte200AD04_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 queue_result; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define EVENT_163_GROUP     1
#define EVENT_163_ID        0x63
#define NAVI_FALLBACK_SLOT  0xC
#define GFX_TRANSFER_SIZE   0x20

/* Use the fallback tileset when the story flag is clear and the state byte is nonzero. */
static u32 pick_source_slot(void) {
    u32 slot = call_GetCurPETNavi().navi_slot;

    if (call_TestEventFlagFromImmediate(EVENT_163_GROUP, EVENT_163_ID).z &&
        !call_notZero_eByte200AD04().z)
        slot = NAVI_FALLBACK_SLOT;

    return slot;
}

/* Queue one PET Navi tile for the VRAM staging area. */
void queue_navi_gfx(u32 base_offset) {
    u32 slot = pick_source_slot();
    u32 source = off_8033DD4[slot] + base_offset;

    call_QueueEightWordAlignedGFXTransfer(source, A_byte_30016D0, GFX_TRANSFER_SIZE);
}

Next gfxTransfer_8033DA0(void) {
    queue_navi_gfx(R0);
    RETURN_TO_CALLER();
}

/* ── internet_drawHpDigits_8033E0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_internet_drawHpDigits_8033E0C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_internet_drawHpDigits_8033E0C(void) {
    return read_cur_pet_navi().navi;
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; } call_GetMaxAndCurHPForCurPETNavi_80010D4_result;
/* register form: generated wrapper: GetMaxAndCurHPForCurPETNavi_80010D4 has no typed C interface yet */
static inline call_GetMaxAndCurHPForCurPETNavi_80010D4_result call_GetMaxAndCurHPForCurPETNavi_80010D4(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetMaxAndCurHPForCurPETNavi_80010D4);
    return (call_GetMaxAndCurHPForCurPETNavi_80010D4_result){ R0, R1, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords_internet_drawHpDigits_8033E0C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R2, R3 };
}

typedef struct { u32 r0; } call_memory_bcdConvert_result;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result call_memory_bcdConvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result){ R0 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_internet_drawHpDigits_8033E0C;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_internet_drawHpDigits_8033E0C call_sprite_queueOamEntryThunk_802FE28_internet_drawHpDigits_8033E0C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_internet_drawHpDigits_8033E0C){ R4, R5, R6, R7 };
}

/* internet_drawHpDigits_8033E0C (08033E0C): ease the displayed HP toward the navi's real HP
 * (unless EVENT_1732 is set), then draw the HP value as four digit sprites.
 * Outputs follow the original's final register state: r4 and r8 hold the
 * "a nonzero digit was drawn" flag, r7 ends at -4 (the loop counter), and r6 is
 * the ease direction when the ease block ran, otherwise it is unchanged. */

#define EVENT_1732_ARG0      0x17u    /* movflag EVENT_1732: r0 = 0x17, r1 = 0x32 */
#define EVENT_1732_ARG1      0x32u
#define OBJ_DISPLAY_HP       8        /* displayed HP (u16) at object + 8 */
#define HP_EASE_STEP         4        /* displayed HP moves 4 points per frame */
#define HP_DIR_STEADY        0u
#define HP_DIR_FALLING       1u
#define HP_DIR_RISING        2u
#define HP_ROW_BYTES         0x20u    /* one tile row of the HP graphics */
#define HP_BLANK_TILE        0xBu     /* hides leading zeros */
#define DIGIT_TILE_BASE      0xC792u
#define HP_LABEL_TILE        0xC790u

struct hp_draw_regs {
    u32 r4, r5, r6, r7, r8;
};

static struct hp_draw_regs draw_hp_digits(S2011E30 *entryObj, u32 r6In) {
    struct hp_draw_regs out;
    S2011E30 *obj = entryObj;
    u32 easeDir = HP_DIR_STEADY;
    u32 r6Out = r6In;   /* the original only changes r6 when the ease block runs */

    if (call_TestEventFlagFromImmediate_internet_drawHpDigits_8033E0C(EVENT_1732_ARG0, EVENT_1732_ARG1)) {
        /* Event flag clear: move the displayed HP one step toward the real HP. */
        u32 navi = call_GetCurPETNavi_internet_drawHpDigits_8033E0C();
        call_GetMaxAndCurHPForCurPETNavi_80010D4_result hp =
            call_GetMaxAndCurHPForCurPETNavi_80010D4(navi);
        obj = G(S2011E30, hp.r5);   /* the original keeps using the r5 this call returns */

        s32 target = hp.r0;
        s32 shown = obj->CurPETNaviMaxHP;
        s32 newShown = shown;
        if (target < shown) {
            easeDir = HP_DIR_FALLING;
            newShown = shown - HP_EASE_STEP;
            if (newShown < target)
                newShown = target;
        } else if (target > shown) {
            easeDir = HP_DIR_RISING;
            newShown = shown + HP_EASE_STEP;
            if (newShown > target)
                newShown = target;
        }
        obj->CurPETNaviMaxHP = newShown;
        r6Out = easeDir;

        /* Pick which HP-graphics row to upload. */
        navi = call_GetCurPETNavi_internet_drawHpDigits_8033E0C();
        hp = call_GetMaxAndCurHPForCurPETNavi_80010D4(navi);
        obj = G(S2011E30, hp.r5);

        u32 rowOffset;
        if (easeDir != HP_DIR_STEADY)
            rowOffset = easeDir << 5;   /* falling: 0x20, rising: 0x40 */
        else
            rowOffset = ((s32)hp.r0 <= (s32)(hp.r1 >> 2)) ? HP_ROW_BYTES : 0;
        call_CopyByEightWords_internet_drawHpDigits_8033E0C(A_internetHpDigitTiles_86C1F20 + rowOffset, A_byte_30016D0, HP_ROW_BYTES);
    }

    /* Draw the HP value as four digits, most significant first. */
    u32 bcd = call_memory_bcdConvert(obj->CurPETNaviMaxHP).r0;
    u32 printedNonZero = 0;
    for (u32 i = 0; i < 4; i++) {
        u32 shift = 12 - 4 * i;
        u32 x = 8 + 8 * i;
        u32 digit = (bcd >> shift) & 0xF;
        u32 tile = digit;

        if (digit != 0)
            printedNonZero = 1;
        else if (!printedNonZero && shift != 0)
            tile = HP_BLANK_TILE;   /* leading zero: blank it, but always keep the ones digit */

        call_sprite_queueOamEntryThunk_802FE28_internet_drawHpDigits_8033E0C((x << 16) | 0x8000, DIGIT_TILE_BASE + tile * 2, 1, 0);
    }

    /* Two fixed HP label sprites. */
    call_sprite_queueOamEntryThunk_802FE28_internet_drawHpDigits_8033E0C(0x8000, HP_LABEL_TILE, 1, 0);
    call_sprite_queueOamEntryThunk_802FE28_internet_drawHpDigits_8033E0C(0x10288000, HP_LABEL_TILE, 1, 0);

    out.r4 = printedNonZero;
    out.r5 = (u32)(uintptr_t)entryObj;               /* the original pops its entry r5 back on exit */
    out.r6 = r6Out;
    out.r7 = -4;                /* the digit loop ends with its counter at -4 */
    out.r8 = printedNonZero;
    return out;
}

Next internet_drawHpDigits_8033E0C(void) {
    struct hp_draw_regs out = draw_hp_digits(G(S2011E30, R5), R6);
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R7 = out.r7;
    R8 = out.r8;
    RETURN_TO_CALLER();
}

/* ── RenderMapName_8033EE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_RenderMapName_8033EE8;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_RenderMapName_8033EE8 call_TestEventFlagFromImmediate_RenderMapName_8033EE8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_RenderMapName_8033EE8){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline u32 call_IsCutsceneScriptNonNull(void) {
    return cutscene_script_position();
}

/* register form: generated wrapper: getCurrentMapBgm_811F290 has no typed C interface yet */
static inline u32 call_getCurrentMapBgm_811F290(void) {
    GUEST_CALL(getCurrentMapBgm_811F290);
    return R0;
}

typedef struct { u32 r0, r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R0, R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline void call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    MAP_NAME_TILE_VRAM = 0x600D000,  /* VRAM destination of the rendered name */
    MAP_NAME_PALETTE_SIZE = 0x20,    /* one 16-colour palette, in bytes */
    SCREEN_WIDTH_TILES = 30,
    MAP_NAME_ROW = 18,
    MAP_NAME_COLUMNS = 12,
    MAP_NAME_ROWS = 2
};

/* Show the current map's name, right-aligned near the bottom of the screen. */
static void render_map_name(void) {
    /* EVENT_1731 (Z clear when set) shows the name even during a cutscene script */
    if (call_TestEventFlagFromImmediate_RenderMapName_8033EE8(0x17, 0x31).z
            && (s32)call_IsCutsceneScriptNonNull() > 1)
        return;

    /* the current map's BGM getter supplies the index into the map name scripts */
    u32 name_index = call_getCurrentMapBgm_811F290();

    /* render the name's glyphs; the result is how many tile columns it takes */
    u32 name_width = call_renderTextGfx_8045F8C(A_TextScriptMapNames, name_index,
                                                A_unk_2027400, MAP_NAME_TILE_VRAM,
                                                0xB, 1, A_dword_86B7AE0, 0).r0;

    call_CopyByEightWords(A_mapNamePalette, A_unk_3001B20, MAP_NAME_PALETTE_SIZE);

    /* place the name's tilemap so that the text ends at the right screen edge */
    call_CopyBackgroundTiles(SCREEN_WIDTH_TILES - name_width, MAP_NAME_ROW, 0,
                             A_byte_8033F50, MAP_NAME_COLUMNS, MAP_NAME_ROWS);
}

Next RenderMapName_8033EE8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_map_name();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawBattleStartOverlay_8033F80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04_battle_drawBattleStartOverlay_8033F80(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

typedef struct { u32 kept_a, kept_b, kept_c, kept_d; } call_QueueEightWordAlignedGFXTransfer_result_battle_drawBattleStartOverlay_8033F80;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_drawBattleStartOverlay_8033F80 call_QueueEightWordAlignedGFXTransfer_battle_drawBattleStartOverlay_8033F80(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_drawBattleStartOverlay_8033F80){ R4, R5, R6, R7 };
}

typedef struct { bool c, v; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    OVERLAY_TILES_VRAM_DEST = 0x6017580,  /* VRAM destination of the overlay tiles */
    OVERLAY_TILES_SIZE      = 0x80,       /* bytes transferred */
    OVERLAY_OAM_ATTR2       = 0xC7AC      /* second OAM attribute / position word */
};

/* Draw the battle-start overlay. Skipped when the state check reports zero.
 * Otherwise queue the tile transfer into VRAM, then queue one OAM entry whose
 * first attribute comes from a table indexed by the argument. The index is
 * the argument itself, not what the transfer wrapper hands back. */
void draw_battle_start_overlay(u32 table_index) {
    if (call_notZero_eByte200AD04_battle_drawBattleStartOverlay_8033F80())
        return;

    call_QueueEightWordAlignedGFXTransfer_battle_drawBattleStartOverlay_8033F80(
        A_battleStartOverlayTiles,          /* source tile data */
        OVERLAY_TILES_VRAM_DEST,
        OVERLAY_TILES_SIZE);

    /* Table of overlay OAM attributes, one word per index */
    u32 oam_attr = byte_8033FB4[table_index];

    call_sprite_queueOamEntryThunk_802FE28(oam_attr, OVERLAY_OAM_ATTR2, 1, 0);
}

/* battle_drawBattleStartOverlay_8033F80: adapter. First argument = table index; no results. */
Next battle_drawBattleStartOverlay_8033F80(void) {
    draw_battle_start_overlay(R0);
    RETURN_TO_CALLER();
}

/* ── doPETEffect_8033fc0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 ret_status, ret_voice, ret_track, ret_param, ret_mix, ret_aux, ret_toolkit; bool z, n, c, v; } call_PlaySoundEffect_result_doPETEffect_8033fc0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_doPETEffect_8033fc0 call_PlaySoundEffect_doPETEffect_8033fc0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_doPETEffect_8033fc0){ R1, R2, R3, R4, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* doPETEffect_8033fc0: 08033FC0-08033FDC THUMB, bn6f asm03_1_0.s:1080 */

#define SOUND_PET_EFFECT 0x9B
/* effect index whose request also plays SOUND_PET_EFFECT */
#define PET_EFFECT_PLAY_SOUND 3

/* Records the requested PET effect and clears the pending flag. For the
 * effect that plays a sound, also plays SOUND_PET_EFFECT. Returns
 * SOUND_PET_EFFECT when the sound was played, otherwise the effect index. */
static u32 do_pet_effect(u32 effect_index, u32 sound_arg) {
    eS2011E30.EffectPending = 0;
    eS2011E30.Idx_04 = effect_index;

    if (effect_index != PET_EFFECT_PLAY_SOUND)
        return effect_index;

    /* The sound call's results and flags are not needed here. */
    call_PlaySoundEffect_doPETEffect_8033fc0(SOUND_PET_EFFECT, sound_arg);
    return SOUND_PET_EFFECT;
}

/* doPETEffect_8033fc0(effect index, sound argument) -> result */
Next doPETEffect_8033fc0(void) {
    u32 effect_index = R0;

    /* Flags from the compare with the sound effect index apply when the sound is not played.
     * The sound call overwrites them otherwise. */
    SET_FLAGS_CMP(effect_index, PET_EFFECT_PLAY_SOUND);
    /* Result register is cleared on the no-call path. The sound call overwrites it otherwise. */
    R1 = 0;

    R0 = do_pet_effect(effect_index, R2);
    RETURN_TO_CALLER();
}

/* ── resetPetNaviSetup_8033FDC ── */
/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void reload_navi_stat_boosts(void) {
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag_sub_8033FDC(u32 entry, u32 byte_idx) {
    R0 = entry; R1 = byte_idx;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* register form: calls SetEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void set_event_flag_sub_8033FDC(u32 entry, u32 byte_idx) {
    R0 = entry; R1 = byte_idx;
    GUEST_CALL(SetEventFlagFromImmediate);
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool test_event_flag_sub_8033FDC(u32 entry, u32 byte_idx) {
    R0 = entry; R1 = byte_idx;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG(); /* Z clear → flag is set */
}

/* register form: calls ClearEventFlagRangeFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag_range(u32 entry, u32 byte_idx, u32 count) {
    R0 = entry; R1 = byte_idx; R2 = count;
    GUEST_CALL(ClearEventFlagRangeFromImmediate);
}

/* register form: calls SetEventFlagRangeFromImmediate outside this file, which has no typed C interface yet */
static void set_event_flag_range(u32 entry, u32 byte_idx, u32 count) {
    R0 = entry; R1 = byte_idx; R2 = count;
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
static void reset_pet_navi_setup(Toolkit *toolkit) {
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
        set_event_flag_range(0x01, 0x8E, 9); /* EVENT_18E */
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
    S2001c04 *s2001c04 = toolkit->S2001c04_Ptr;
    s2001c04->EncounterStepAccumulator = 0;
    s2001c04->EncounterRollValue = 0;

    /* Reset navi data via gameState_setUnk09_8001172 */
    call_sub_8001172(0);

    /* Set "navi initialized" flag and clear session-state flags */
    set_event_flag_sub_8033FDC(0x00, 0x79);     /* EVENT_79 */
    clear_event_flag_sub_8033FDC(0x10, 0x06);   /* EVENT_1006 */
    clear_event_flag_sub_8033FDC(0x10, 0x09);   /* EVENT_1009 */
    clear_event_flag_sub_8033FDC(0x10, 0x0A);   /* EVENT_100A */
    clear_event_flag_sub_8033FDC(0x10, 0x1C);   /* EVENT_101C */

    /* Clear/set flag ranges for quest/state tracking */
    clear_event_flag_range(0x01, 0xBC, 0xC); /* EVENT_1BC range */
    clear_event_flag_range(0x01, 0xC8, 6);   /* EVENT_1C8 range */
    set_event_flag_range(0x01, 0xCE, 6);     /* EVENT_1CE range */

    /* If EVENT_1008 is set, swap 1C8/1CE ranges and re-set 101C */
    if (test_event_flag_sub_8033FDC(0x10, 0x08)) { /* EVENT_1008 */
        set_event_flag_sub_8033FDC(0x10, 0x1C);             /* EVENT_101C */
        set_event_flag_range(0x01, 0xC8, 6);    /* EVENT_1C8 range */
        clear_event_flag_range(0x01, 0xCE, 6);  /* EVENT_1CE range */
    }
}

/* resetPetNaviSetup_8033FDC(r10 = toolkit ptr) — resets PET Nav and clears related event flags */
Next resetPetNaviSetup_8033FDC(void) {
    reset_pet_navi_setup(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── endOfSection_NaviSetup_80340F6 ── */
/* Story event flags used by the Navi setup, as (group, bit) pairs. */
enum {
    EVENT_163_GROUP_endOfSection_NaviSetup_80340F6 = 0x01,                  EVENT_163_BIT = 0x63,
    EVENT_172A_GROUP = 0x17,                 EVENT_172A_BIT = 0x2A,
    EVENT_PET_NAVI_ACTIVE_GROUP = 0x17,      EVENT_PET_NAVI_ACTIVE_BIT = 0x1D,
    EVENT_170A_GROUP = 0x17,                 EVENT_170A_BIT = 0x0A,
    EVENT_170B_GROUP = 0x17,                 EVENT_170B_BIT = 0x0B,
    EVENT_1709_GROUP = 0x17,                 EVENT_1709_BIT = 0x09,
    EVENT_4E9_GROUP = 0x04,                  EVENT_4E9_BIT = 0xE9,
    EVENT_5F2_GROUP = 0x05,                  EVENT_5F2_BIT = 0xF2,
    EVENT_5DF_GROUP = 0x05,                  EVENT_5DF_BIT = 0xDF,
    EVENT_1721_GROUP = 0x17,                 EVENT_1721_BIT = 0x21,
    EVENT_1700_GROUP = 0x17,                 EVENT_1700_BIT = 0x00,
};

/* GameProgress value that asks for the progress to be reloaded from save slot 0. */
#define GAME_PROGRESS_RELOAD_FROM_SAVE 0x80

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool test_event_flag_navi_80340F6(u32 group, u32 bit) {
    R0 = group;
    R1 = bit;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();
}

/* register form: calls SetEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void set_event_flag_navi_80340F6(u32 group, u32 bit) {
    R0 = group;
    R1 = bit;
    GUEST_CALL(SetEventFlagFromImmediate);
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void clear_event_flag_navi_80340F6(u32 group, u32 bit) {
    R0 = group;
    R1 = bit;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* register form: calls writeCurPETNaviToS2001c04_Unk07_80010c6 outside this file, which has no typed C interface yet */
void write_cur_pet_navi_to_s2001c04(void) {
    GUEST_CALL(writeCurPETNaviToS2001c04_Unk07_80010c6);
}

/* register form: calls SetCurPETNavi outside this file, which has no typed C interface yet */
void set_cur_pet_navi(u32 slot) {
    R0 = slot;
    GUEST_CALL(SetCurPETNavi);
}

/* register form: calls reloadCurNaviBaseStats_8120df0 outside this file, which has no typed C interface yet */
void reload_cur_navi_base_stats(void) {
    GUEST_CALL(reloadCurNaviBaseStats_8120df0);
}

/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
void reload_cur_navi_stat_boosts(void) {
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* register form: calls SetCurNaviHPToFull outside this file, which has no typed C interface yet */
void set_cur_navi_hp_to_full(void) {
    GUEST_CALL(SetCurNaviHPToFull);
}

/* register form: calls enableGhostNavi_80351C8 outside this file, which has no typed C interface yet */
static void enable_ghost_navi_navi_80340F6(void) {
    GUEST_CALL(enableGhostNavi_80351C8);
}

/* register form: calls SetBeastOutCounterTo3 outside this file, which has no typed C interface yet */
void set_beast_out_counter_to_3(void) {
    GUEST_CALL(SetBeastOutCounterTo3);
}

/* register form: calls ZeroAllNaviStatsMood outside this file, which has no typed C interface yet */
static void zero_all_navi_stats_mood_navi_80340F6(void) {
    GUEST_CALL(ZeroAllNaviStatsMood);
}

/* register form: calls clearBattleStateCounter_800A908 outside this file, which has no typed C interface yet */
static void sub_800a908_call(void) {
    GUEST_CALL(clearBattleStateCounter_800A908);
}

/* register form: calls loadGameProgressFromGameProgressBuffer_8035354 outside this file, which has no typed C interface yet */
static void load_game_progress_from_buffer(u32 slot) {
    R0 = slot;
    GUEST_CALL(loadGameProgressFromGameProgressBuffer_8035354);
}

/* Finishing step of the Navi setup. Its last callee leaves the final outputs
 * and flags that the setup returns to its caller, so it must run last. */
static void navi_tail(void) {
    zero_all_navi_stats_mood_navi_80340F6();
    sub_800a908_call();
}

/* End-of-section Navi setup. Optionally reloads the chapter save slot, fully
 * reloads the active PET Navi (or just refreshes stat boosts if no swap is
 * required), makes sure the "PET navi active" flag is set, refills the navi's
 * HP, clears a batch of transient event flags, enables the ghost Navi, and
 * zeroes a few scratch fields in the S2001c04 Navi struct. The mood reset and
 * the post-setup routine follow in navi_tail from the adapter. */
static void navi_80340F6_impl(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    if (game_state->GameProgress == GAME_PROGRESS_RELOAD_FROM_SAVE)
        load_game_progress_from_buffer(0);

    if (!test_event_flag_navi_80340F6(EVENT_163_GROUP_endOfSection_NaviSetup_80340F6, EVENT_163_BIT)) {
        write_cur_pet_navi_to_s2001c04();
        set_cur_pet_navi(0);
        reload_cur_navi_base_stats();
        reload_cur_navi_stat_boosts();
        write_cur_pet_navi_to_s2001c04();
    } else {
        reload_cur_navi_stat_boosts();
    }

    if (!test_event_flag_navi_80340F6(EVENT_172A_GROUP, EVENT_172A_BIT))
        set_event_flag_navi_80340F6(EVENT_PET_NAVI_ACTIVE_GROUP, EVENT_PET_NAVI_ACTIVE_BIT);

    set_cur_navi_hp_to_full();

    S2001c04 *navi = eToolkit.S2001c04_Ptr;
    navi->EncounterGate = 0;
    navi->EncounterGateFlag = 0;

    clear_event_flag_navi_80340F6(EVENT_170A_GROUP, EVENT_170A_BIT);
    clear_event_flag_navi_80340F6(EVENT_170B_GROUP, EVENT_170B_BIT);
    clear_event_flag_navi_80340F6(EVENT_1709_GROUP, EVENT_1709_BIT);
    clear_event_flag_navi_80340F6(EVENT_4E9_GROUP, EVENT_4E9_BIT);
    clear_event_flag_navi_80340F6(EVENT_5F2_GROUP, EVENT_5F2_BIT);
    set_event_flag_navi_80340F6(EVENT_5DF_GROUP, EVENT_5DF_BIT);

    enable_ghost_navi_navi_80340F6();

    clear_event_flag_navi_80340F6(EVENT_1721_GROUP, EVENT_1721_BIT);
    clear_event_flag_navi_80340F6(EVENT_1700_GROUP, EVENT_1700_BIT);

    navi = eToolkit.S2001c04_Ptr;
    navi->EncounterStepAccumulator = 0;
    navi->EncounterRollValue = 0;

    set_beast_out_counter_to_3();
}

Next endOfSection_NaviSetup_80340F6(void) {
    navi_80340F6_impl();
    navi_tail();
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

static void clear_work_buffer_clearWorkBuffer_2011A40_80341AA(void) {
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
 * world, that step selects a handler from one of two ROM jump tables, and the
 * handler runs with:
 *   r0 = its own address, as loaded from the table (entered via bx r0),
 *   r1 = the step offset,
 *   r2 = the game state pointer,
 *   r5 = &byte_2011A40 (the handlers advance the step through it),
 * and the flags from the map-group comparison. The handler's r0-r3 and flag
 * results flow straight through to our caller; r4-r7 come back from the
 * original's pop {r4-r7,pc}, i.e. exactly as our caller left them. */

typedef struct { u32 r4, r5, r6, r7; } JackInSavedRegs;

/* register form: calls transmission_BeginTransmissionScene_80341F8 outside this file, which has no typed C interface yet */
static void call_transmission_scene(u32 stepByte, u32 gameState, u32 mapGroup)
{
    R0 = LD32(A_off_80341DC + stepByte);    /* handler address, entered via bx r0 */
    R1 = stepByte;                          /* current jack-in step (word offset) */
    R2 = gameState;
    R5 = A_byte_2011A40;                    /* handlers reach the step through r5 */
    SET_FLAGS_CMP(mapGroup, INTERNET_MAP_GROUP_START);
    GUEST_CALL(transmission_BeginTransmissionScene_80341F8);
}

/* register form: calls ho_8034218 outside this file, which has no typed C interface yet */
static void call_ho_8034218(u32 stepByte, u32 gameState, u32 mapGroup)
{
    R0 = LD32(A_off_80341DC + stepByte);
    R1 = stepByte;
    R2 = gameState;
    R5 = A_byte_2011A40;
    SET_FLAGS_CMP(mapGroup, INTERNET_MAP_GROUP_START);
    GUEST_CALL(ho_8034218);
}

/* register form: calls map_setupEnterMapAfterWarp_803423C outside this file, which has no typed C interface yet */
static void call_setup_enter_map_after_warp(u32 stepByte, u32 gameState, u32 mapGroup)
{
    R0 = LD32(A_off_80341DC + stepByte);
    R1 = stepByte;
    R2 = gameState;
    R5 = A_byte_2011A40;
    SET_FLAGS_CMP(mapGroup, INTERNET_MAP_GROUP_START);
    GUEST_CALL(map_setupEnterMapAfterWarp_803423C);
}

/* register form: calls sub_80342DC outside this file, which has no typed C interface yet */
static void call_sub_80342DC(u32 stepByte, u32 gameState, u32 mapGroup)
{
    R0 = LD32(A_off_80341E8 + stepByte);
    R1 = stepByte;
    R2 = gameState;
    R5 = A_byte_2011A40;
    SET_FLAGS_CMP(mapGroup, INTERNET_MAP_GROUP_START);
    GUEST_CALL(sub_80342DC);
}

/* register form: calls sub_80342E4 outside this file, which has no typed C interface yet */
static void call_sub_80342E4(u32 stepByte, u32 gameState, u32 mapGroup)
{
    R0 = LD32(A_off_80341E8 + stepByte);
    R1 = stepByte;
    R2 = gameState;
    R5 = A_byte_2011A40;
    SET_FLAGS_CMP(mapGroup, INTERNET_MAP_GROUP_START);
    GUEST_CALL(sub_80342E4);
}

/* register form: calls map_beginEnterMapOnWarpStep4_80342EC outside this file, which has no typed C interface yet */
static void call_begin_enter_map_on_warp_step4(u32 stepByte, u32 gameState, u32 mapGroup)
{
    R0 = LD32(A_off_80341E8 + stepByte);
    R1 = stepByte;
    R2 = gameState;
    R5 = A_byte_2011A40;
    SET_FLAGS_CMP(mapGroup, INTERNET_MAP_GROUP_START);
    GUEST_CALL(map_beginEnterMapOnWarpStep4_80342EC);
}

/* Run the handler for the current jack-in step and return the caller's r4-r7,
 * which the original restores with pop {r4-r7,pc} after the handler returns. */
static JackInSavedRegs run_jack_in_step(Toolkit *toolkit, u32 callerR4, u32 callerR5,
                                        u32 callerR6, u32 callerR7)
{
    JackInSavedRegs restored = { callerR4, callerR5, callerR6, callerR7 };
    GameState *gameState = toolkit->GameStatePtr;
    u32 mapGroup  = gameState->MapGroup;
    u32 stepByte  = byte_2011A40;

    if (mapGroup >= INTERNET_MAP_GROUP_START) {
        /* internet map groups */
        if (stepByte == 4)
            call_sub_80342E4(stepByte, (u32)(uintptr_t)gameState, mapGroup);
        else if (stepByte == 8)
            call_begin_enter_map_on_warp_step4(stepByte, (u32)(uintptr_t)gameState, mapGroup);
        else
            call_sub_80342DC(stepByte, (u32)(uintptr_t)gameState, mapGroup);
    } else {
        /* real-world map groups */
        if (stepByte == 4)
            call_ho_8034218(stepByte, (u32)(uintptr_t)gameState, mapGroup);
        else if (stepByte == 8)
            call_setup_enter_map_after_warp(stepByte, (u32)(uintptr_t)gameState, mapGroup);
        else
            call_transmission_scene(stepByte, (u32)(uintptr_t)gameState, mapGroup);
    }

    return restored;
}

Next ho_jackIn_80341B6(void) {
    JackInSavedRegs restored = run_jack_in_step(G(Toolkit, R10), R4, R5, R6, R7);
    R4 = restored.r4;
    R5 = restored.r5;
    R6 = restored.r6;
    R7 = restored.r7;
    RETURN_TO_CALLER();
}

/* ── transmission_BeginTransmissionScene_80341F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_transmission_BeginTransmissionScene_80341F8(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(u32 unused_toolkit);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788(void) {
    clear_render_info(A_eToolkit);
}

void clear_render_mosaic_size(Toolkit *toolkit_addr);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0(void) {
    clear_render_mosaic_size(&eToolkit);
}

typedef struct {
    u32 musicResult;
    u32 musicArgument;
    u32 musicScratch;
    u32 savedContext;
    u32 sceneState;
    u32 savedData;
    u32 savedWork;
    u32 toolkit;
    bool carry;
    bool overflow;
} call_PlayMusic_result;

/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result call_PlayMusic(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    TRANSMISSION_SCENE_ACTIVE = 4,
    TRANSMISSION_LCD_CONTROL = 0x40
};

/* Activate the transmission screen and start its background music. */
static void begin_transmission_scene(u32 music_argument, u8 *scene_state) {
    *scene_state = TRANSMISSION_SCENE_ACTIVE;

    /* Configure the display and reset the render counters. */
    call_SetRenderInfoLCDControl_transmission_BeginTransmissionScene_80341F8(TRANSMISSION_LCD_CONTROL);
    call_renderInfo_8001788();
    call_renderInfo_80017A0();

    call_PlayMusic(SONG_TRANSMISSION, music_argument);
}

Next transmission_BeginTransmissionScene_80341F8(void) {
    begin_transmission_scene(R2, G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── ho_8034218 ── */
/* ho_8034218: per-object state tick. Calls the handler selected by the object's
 * state byte (+1) through the jump table, then increments its tick counter (+8).
 * Inputs: r5 = object pointer. Outputs: none (r8-r12 are whatever callees leave).
 * Flags and r0-r4 are not used by callers. */
#define OBJ_STATE_INDEX_OFFSET 1
#define OBJ_TICK_COUNT_OFFSET  8

/* Calls guest code at `address` (Thumb address, low bit set) and returns when it
 * returns. The handlers are ordinary AAPCS functions, so r5 (the object pointer)
 * is preserved across the call. */
static void call_through_address(u32 address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(address);
}

static void run_object_state_tick(Rec_run_object_state_tick_obj *obj) {
    /* The state byte is used directly as a byte offset into the table, unscaled. */
    u32 state_index = obj->unk_01;
    u32 handler = jt_8034230[state_index / sizeof(*jt_8034230)];

    call_through_address(handler);

    obj->unk_08 = obj->unk_08 + 1;
}

Next ho_8034218(void) {
    run_object_state_tick(G(Rec_run_object_state_tick_obj, R5));
    RETURN_TO_CALLER();
}

/* ── map_setupEnterMapAfterWarp_803423C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_map_setupEnterMapAfterWarp_803423C(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_map_setupEnterMapAfterWarp_803423C(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

/* register form: generated wrapper: sub_8006910 has no typed C interface yet */
static inline void call_sub_8006910(void) {
    GUEST_CALL(sub_8006910);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_map_triggerEnterMapOnWarp_8005C04_result_map_setupEnterMapAfterWarp_803423C;
/* register form: generated wrapper: map_triggerEnterMapOnWarp_8005C04 has no typed C interface yet */
static inline call_map_triggerEnterMapOnWarp_8005C04_result_map_setupEnterMapAfterWarp_803423C call_map_triggerEnterMapOnWarp_8005C04_map_setupEnterMapAfterWarp_803423C(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(map_triggerEnterMapOnWarp_8005C04);
    return (call_map_triggerEnterMapOnWarp_8005C04_result_map_setupEnterMapAfterWarp_803423C){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r8, r9, r10, r11, r12; } call_resetPetNaviSetup_8033FDC_result;
/* register form: generated wrapper: resetPetNaviSetup_8033FDC has no typed C interface yet */
static inline call_resetPetNaviSetup_8033FDC_result call_resetPetNaviSetup_8033FDC(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(resetPetNaviSetup_8033FDC);
    return (call_resetPetNaviSetup_8033FDC_result){ R0, R2, R8, R9, R10, R11, R12 };
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in, Toolkit *toolkit);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in, &eToolkit);
}

/* Jump-table index that selects the "enter map" main state. */
#define MAIN_JUMPTABLE_INDEX_ENTER_MAP 4

/* Final stage of the warp-into-map setup: reset the VRAM and GFX state, clear
 * the map fade parameter, then run the warp-entry, pet-navi and music setup.
 * r4, r6: pass-through values from the caller.
 * toolkit: the toolkit pointer (guest r10), which stays the same across the calls. */
static void setup_enter_map_after_warp(u32 r4, u32 r6, Toolkit *toolkit) {
    /* Select the enter-map state in the main jump table. */
    u8 *main_index_ptr = G(u8, toolkit->MainJumptableIndexPtr);
    *main_index_ptr = MAIN_JUMPTABLE_INDEX_ENTER_MAP;

    call_zeroFillVRAM_map_setupEnterMapAfterWarp_803423C();
    call_ZeroFillGFX30025c0_map_setupEnterMapAfterWarp_803423C();
    call_sub_8006910();

    /* Clear the fade parameter used when entering the map. */
    GameState *game_state = toolkit->GameStatePtr;
    game_state->EnterMapFadeParam1 = 0;

    /* Run the warp-entry setup, then the pet-navi setup with its results. */
    call_map_triggerEnterMapOnWarp_8005C04_result_map_setupEnterMapAfterWarp_803423C warp =
        call_map_triggerEnterMapOnWarp_8005C04_map_setupEnterMapAfterWarp_803423C(r4, r6, (uintptr_t)toolkit);
    call_resetPetNaviSetup_8033FDC_result navi =
        call_resetPetNaviSetup_8033FDC(warp.r4, warp.r5, warp.r6, warp.r7,
                                       warp.r9, warp.r11, warp.r12);

    /* Start the music for the new game state. */
    call_musicGameState_8000784(navi.r0, navi.r2);
}

/* map_setupEnterMapAfterWarp_803423C: r4 r6 r10 in, no results (r8-r12 left by the callees). */
Next map_setupEnterMapAfterWarp_803423C(void) {
    setup_enter_map_after_warp(R4, R6, G(Toolkit, R10));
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

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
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

typedef struct { SubMenu *r5; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ G(SubMenu, R5) };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_80343B0_result;
/* register form: generated wrapper: ow_worldMapAnimTableAdvance_80343B0 has no typed C interface yet */
static inline call_sub_80343B0_result call_sub_80343B0(Rec_update_world_map_state *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(ow_worldMapAnimTableAdvance_80343B0);
    return (call_sub_80343B0_result){ R5, R8, R9, R10, R11, R12 };
}

/* Set up the Jack In animation screen: clear VRAM and graphics, load the
 * animation graphics, set the LCD mode and fade, then run the per-frame
 * setup sub-routine. state is the screen's state block (r5 on entry). */
static call_sub_80343B0_result init_jack_in_animation_screen(u32 state) {
    call_toolkit_applyOverlayPalette_80015FC(9);
    call_zeroFillVRAM();
    call_ZeroFillGFX30025c0();
    state = (u32)(uintptr_t)call_decompJackInAnimationGfx_8034314(G(Rec_jack_in_animation_gfx_obj, state));
    call_SetRenderInfoLCDControl(0x1341);

    ST16(state + 4, 0x50);
    ST32(state + 8, 0);
    state = (u32)(uintptr_t)call_SetScreenFade(0, 4).r5;
    ST8(state + 1, 4);

    return call_sub_80343B0(G(Rec_update_world_map_state, state));
}

/* initJackInAnimationScreen: r5 = state block. Returns r5 and r8-r12 as set by
 * the per-frame setup sub-routine. */
Next initJackInAnimationScreen(void) {
    call_sub_80343B0_result out = init_jack_in_animation_screen(R5);
    R5 = out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── fadeTimerTick_80342A4 ── */
/* Offset within the screen-fade state structure (pointed to by R5) */
#define FADE_PHASE    1
#define FADE_TIMER    4

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active_sub_80342A4(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();              /* Z set → no fade active */
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void set_screen_fade(u32 phase, u32 intensity) {
    R0 = phase;
    R1 = intensity;
    GUEST_CALL(SetScreenFade);
}

/* register form: calls ow_worldMapAnimTableAdvance_80343B0 outside this file, which has no typed C interface yet */
static void post_fade_update(void) {
    GUEST_CALL(ow_worldMapAnimTableAdvance_80343B0);
}

/* Advance the fade countdown for one frame.
 * If a fade is active, decrement its timer; when the timer reaches zero,
 * start the next fade phase at intensity 0x10 and mark the structure
 * phase byte as 8.  Always runs the post-update routine at the end. */
static void fade_timer_tick(Rec_fade_timer_tick_fade_state *fade_state) {
    if (screen_fade_active_sub_80342A4()) {
        u32 timer = fade_state->unk_04;
        timer -= 1;
        fade_state->unk_04 = timer;

        if ((s32)timer <= 0) {
            set_screen_fade(4, 0x10);
            fade_state->unk_01 = 8;
        }
    }

    post_fade_update();               /* final callee sets r0-r3 and flags */
}

/* fadeTimerTick_80342A4 (r5 = fade state ptr) → void */
Next fadeTimerTick_80342A4(void) {
    fade_timer_tick(G(Rec_fade_timer_tick_fade_state, R5));
    RETURN_TO_CALLER();
}

/* ── ow_worldMapTick ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    u32 state, savedContextA, savedContextB, toolkit, updateContext, savedScratch;
} call_sub_80343B0_result_ow_worldMapTick;
/* register form: generated wrapper: ow_worldMapAnimTableAdvance_80343B0 has no typed C interface yet */
static inline call_sub_80343B0_result_ow_worldMapTick call_sub_80343B0_ow_worldMapTick(Rec_update_world_map_state *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(ow_worldMapAnimTableAdvance_80343B0);
    return (call_sub_80343B0_result_ow_worldMapTick){ R5, R8, R9, R10, R11, R12 };
}

static void world_map_tick(ObjectHeader *state, Rec_update_world_map_state *stateAddress) {
    /* Reset the map state when the fade flag differs from 1. */
    if (!call_IsScreenFadeActive()) {
        state->Flags = OBJECT_FLAG_STOP_SPRITE_UPDATE;
        state->Index = 0;
    }

    call_sub_80343B0_ow_worldMapTick(stateAddress);
}

Next ow_worldMapTick(void) {
    world_map_tick(G(ObjectHeader, R5), G(Rec_update_world_map_state, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80342DC ── */
/* Jack-in state machine values. The name follows the symbol database's proposed
 * "set step phase 4"; what that phase does is not confirmed. */
enum { JACK_IN_STEP_PHASE_4 = 4 };

/* Moves the jack-in sequence on by setting its step phase byte. */
static void set_jack_in_step_phase(u8 *step_phase) {
    *step_phase = JACK_IN_STEP_PHASE_4;
}

/* sub_80342DC(r5 = step phase byte). r0 and the NZ flags are free to clobber. */
Next sub_80342DC(void) {
    set_jack_in_step_phase(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80342E4 ── */
/* Store 8 into the byte at addr. Called with the target address in r5.
 * The original also clobbers r0 and the flags; callers do not use them. */
static void store_byte_eight(S20364C0 *addr) {
    addr->JumpOffset00 = 8;
}

/* sub_80342E4(r5 = byte address) -> nothing (clobbers r0 and flags) */
Next sub_80342E4(void) {
    store_byte_eight(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── map_beginEnterMapOnWarpStep4_80342EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_map_beginEnterMapOnWarpStep4_80342EC(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_map_beginEnterMapOnWarpStep4_80342EC(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_map_triggerEnterMapOnWarp_8005C04_result;
/* register form: generated wrapper: map_triggerEnterMapOnWarp_8005C04 has no typed C interface yet */
static inline call_map_triggerEnterMapOnWarp_8005C04_result call_map_triggerEnterMapOnWarp_8005C04(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(map_triggerEnterMapOnWarp_8005C04);
    return (call_map_triggerEnterMapOnWarp_8005C04_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r7, r8, r9, r10, r11, r12; } call_endOfSection_NaviSetup_80340F6_result;
/* register form: generated wrapper: endOfSection_NaviSetup_80340F6 has no typed C interface yet */
static inline call_endOfSection_NaviSetup_80340F6_result call_endOfSection_NaviSetup_80340F6(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(endOfSection_NaviSetup_80340F6);
    return (call_endOfSection_NaviSetup_80340F6_result){ R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

/* Mega Man Battle Network 6: begin the enter-map warp, step 4.
 * Resets the jumptable step to 4, clears VRAM and GFX state, sets the
 * enter-map fade parameters, then triggers the warp and runs the section
 * setup for Navi. */

typedef struct {
    u32 r8, r9, r10, r11, r12;
} MapEnterRegs;

static MapEnterRegs beginEnterMapOnWarpStep4(Toolkit *toolkit, u32 r4, u32 r6) {
    /* Advance the main jumptable to step 4 */
    u8 *jumptableIndexPtr = G(u8, toolkit->MainJumptableIndexPtr);
    *jumptableIndexPtr = 4;

    /* Clear VRAM and the GFX buffers */
    call_zeroFillVRAM_map_beginEnterMapOnWarpStep4_80342EC();
    call_ZeroFillGFX30025c0_map_beginEnterMapOnWarpStep4_80342EC();

    /* Set the enter-map fade parameters */
    GameState *gameState = toolkit->GameStatePtr;
    gameState->EnterMapFadeParam1 = 0;
    gameState->EnterMapFadeParam2 = 0x10;

    /* Trigger the warp, then run the section setup with its results */
    call_map_triggerEnterMapOnWarp_8005C04_result warp =
        call_map_triggerEnterMapOnWarp_8005C04(r4, r6, (uintptr_t)toolkit);
    call_endOfSection_NaviSetup_80340F6_result navi =
        call_endOfSection_NaviSetup_80340F6(warp.r4, warp.r5, warp.r6, warp.r7,
                                            warp.r8, warp.r9, warp.r11, warp.r12);

    MapEnterRegs out = { navi.r8, navi.r9, navi.r10, navi.r11, navi.r12 };
    return out;
}

/* Thin adapter: r10 holds the toolkit pointer, r4 and r6 are the warp arguments. */
Next map_beginEnterMapOnWarpStep4_80342EC(void) {
    MapEnterRegs regs = beginEnterMapOnWarpStep4(G(Toolkit, R10), R4, R6);
    R8 = regs.r8;
    R9 = regs.r9;
    R10 = regs.r10;
    R11 = regs.r11;
    R12 = regs.r12;
    RETURN_TO_CALLER();
}

/* ── decompJackInAnimationGfx_8034314 ── */
/* register form: calls decompAndCopyData outside this file, which has no typed C interface yet */
static void call_decompAndCopyData(u32 table) {
    R0 = table;
    GUEST_CALL(decompAndCopyData);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_sub_8046664(u32 table) {
    reset_entity_records();
}

u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_sub_80465A0(u32 frameList) {
    spawn_emotion_records(frameList);
}

/* Decompress the jack-in animation graphics (chip selection screen) and set up the
 * animation state at `obj`: reset its byte at +3, copy the frame count from the
 * animation table header, initialise the animator from that table, and hand it the
 * frame list (tile 0x39 entries for tiles 0..E, 0xFF terminator).
 * r3 and the condition flags are left exactly as the original leaves them: by the
 * callees themselves, not by this code. */
void jack_in_animation_gfx(Rec_jack_in_animation_gfx_obj *obj) {
    call_decompAndCopyData(A_initRefs_8034338);

    obj->unk_03 = 0;                            /* obj+3 = 0 */
    obj->unk_06 = off_8034400.unk_08;     /* obj+6 = dword_8034408 */

    call_sub_8046664(A_off_8034400);
    call_sub_80465A0(A_byte_8034370);
}

/* decompJackInAnimationGfx_8034314(r5 = animation state object) -> r2 r3 r4-r7, nz c v */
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

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_CopyBackgroundTiles_result_sub_80343B0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_80343B0 call_CopyBackgroundTiles_sub_80343B0(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_80343B0){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_sub_80465F8_result call_sub_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_sub_80465F8_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
} UpdateWorldResult;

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
static UpdateWorldResult update_world_map(Rec_update_world_map_state *state, u32 r10_in) {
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
    return res;
}

Next ow_worldMapAnimTableAdvance_80343B0(void) {
    UpdateWorldResult res = update_world_map(G(Rec_update_world_map_state, R5), R10);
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
typedef struct { u32 r3; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_playCertainMapMusicBasedOnEventByte_8036e44_result;
/* register form: generated wrapper: playCertainMapMusicBasedOnEventByte_8036e44 has no typed C interface yet */
static inline call_playCertainMapMusicBasedOnEventByte_8036e44_result call_playCertainMapMusicBasedOnEventByte_8036e44(void) {
    GUEST_CALL(playCertainMapMusicBasedOnEventByte_8036e44);
    return (call_playCertainMapMusicBasedOnEventByte_8036e44_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r6, r7, r10, r11; } call_sub_8035028_result;
/* register form: generated wrapper: map_dispatchInternetGroupHook has no typed C interface yet */
static inline call_sub_8035028_result call_sub_8035028(void) {
    GUEST_CALL(map_dispatchInternetGroupHook);
    return (call_sub_8035028_result){ R5, R6, R7, R10, R11 };
}

typedef struct { u32 r5, r6, r7; } call_owPlayer_80350a8_result;
/* register form: generated wrapper: owPlayer_80350a8 has no typed C interface yet */
static inline call_owPlayer_80350a8_result call_owPlayer_80350a8(void) {
    GUEST_CALL(owPlayer_80350a8);
    return (call_owPlayer_80350a8_result){ R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_spawnOverworldNPCObjectsForMap_result;
/* register form: generated wrapper: npc_spawnOverworldNPCObjectsForMap has no typed C interface yet */
static inline call_npc_spawnOverworldNPCObjectsForMap_result call_npc_spawnOverworldNPCObjectsForMap(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(npc_spawnOverworldNPCObjectsForMap);
    return (call_npc_spawnOverworldNPCObjectsForMap_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void apply_autoinc_event_28(Toolkit *tool);
/* generated wrapper: map_rearmEvent28ByMapGroup_803537C calls its typed function apply_autoinc_event_28 directly (C values, no guest registers) */
static inline void call_sub_803537C(void) {
    apply_autoinc_event_28(&eToolkit);
}

typedef struct { u32 r2, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_80353DA_result;
/* register form: generated wrapper: ow_loadEventGfxAnims has no typed C interface yet */
static inline call_sub_80353DA_result call_sub_80353DA(void) {
    GUEST_CALL(ow_loadEventGfxAnims);
    return (call_sub_80353DA_result){ R2, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r10, r11; } call_StoreMapScriptsThenRunOnInitMapScript_result;
/* register form: generated wrapper: StoreMapScriptsThenRunOnInitMapScript has no typed C interface yet */
static inline call_StoreMapScriptsThenRunOnInitMapScript_result call_StoreMapScriptsThenRunOnInitMapScript(u8 *r0, u32 r1) {
    R0 = (u32)(uintptr_t)r0;
    R1 = r1;
    GUEST_CALL(StoreMapScriptsThenRunOnInitMapScript);
    return (call_StoreMapScriptsThenRunOnInitMapScript_result){ R2, R10, R11 };
}

void play_map_music(u32 pass_through_r2, Toolkit *toolkit);
/* generated wrapper: PlayMapMusic calls its typed function play_map_music directly (C values, no guest registers) */
static inline void call_PlayMapMusic(u32 pass_through_r2) {
    play_map_music(pass_through_r2, &eToolkit);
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
static void load_map(u32 map_group, u32 map_number) {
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
    call_npc_spawnOverworldNPCObjectsForMap(R5, R6, R7);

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
    Rec_load_map_group_entry *group_entry = G(Rec_load_map_group_entry, (u32)(uintptr_t)script_tables + (map_group << 3));
    u8 *on_init_script  = G(u8, LD32(LD32((u32)(uintptr_t)group_entry)     + (map_number << 2)));
    u32 on_update_script = LD32(LD32((u32)(uintptr_t)group_entry + 4) + (map_number << 2));

    /* Store the script pair (which runs on_init for this map) and start music. */
    call_StoreMapScriptsThenRunOnInitMapScript(on_init_script, on_update_script);
    call_PlayMapMusic(R2);

    /* Restore the saved high registers exactly as the original's epilogue does. */
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

/* map_8034B4C(r0 = map_group, r1 = map_number) -> () */
Next map_8034B4C(void) {
    load_map(R0, R1);
    RETURN_TO_CALLER();
}

/* ── cutscene_8034BB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull_cutscene_8034BB8(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

typedef struct { u32 r2, r8, r9, r10, r11; } call_RunContinuousMapScript_result;
void run_continuous_script_loop(void);
/* register form: generated wrapper: RunContinuousMapScript runs its typed function run_continuous_script_loop directly (the adapter's statements, no GUEST_CALL) */
static inline call_RunContinuousMapScript_result call_RunContinuousMapScript(u32 r2, u32 r8, u32 r9, u32 r11) {
    R2 = r2;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    run_continuous_script_loop();
    return (call_RunContinuousMapScript_result){ R2, R8, R9, R10, R11 };
}

typedef struct { u32 r2, r10; } call_overworldCoordInteractionUpdate_809C968_result;
u32 overworld_coord_interaction_update(Toolkit *toolkit, u32 r2);
/* register form: generated wrapper: overworldCoordInteractionUpdate_809C968 runs its typed function overworld_coord_interaction_update directly (the adapter's statements, no GUEST_CALL) */
static inline call_overworldCoordInteractionUpdate_809C968_result call_overworldCoordInteractionUpdate_809C968(void) {
    R2 = overworld_coord_interaction_update(G(Toolkit, R10), R2);
    return (call_overworldCoordInteractionUpdate_809C968_result){ R2, R10 };
}

u32 can_player_advance_forward(void);
/* generated wrapper: playerAdvanceForwardCheck_8034C6E calls its typed function can_player_advance_forward directly (C values, no guest registers) */
static inline bool call_playerAdvanceForwardCheck_8034C6E(void) {
    u32 result = can_player_advance_forward();
    return result == 0;
}

typedef struct { u32 r2; } call_HandleCoordinateInteractionCutscene_result;
void handle_coordinate_interaction_cutscene(Toolkit *toolkit);
/* register form: generated wrapper: HandleCoordinateInteractionCutscene runs its typed function handle_coordinate_interaction_cutscene directly (the adapter's statements, no GUEST_CALL) */
static inline call_HandleCoordinateInteractionCutscene_result call_HandleCoordinateInteractionCutscene(void) {
    handle_coordinate_interaction_cutscene(G(Toolkit, R10));
    return (call_HandleCoordinateInteractionCutscene_result){ R2 };
}

typedef struct { u32 r2, r8, r9, r10, r11; } call_maybeStartEntranceCutscene_8034F68_result;
/* register form: generated wrapper: maybeStartEntranceCutscene_8034F68 has no typed C interface yet */
static inline call_maybeStartEntranceCutscene_8034F68_result call_maybeStartEntranceCutscene_8034F68(void) {
    GUEST_CALL(maybeStartEntranceCutscene_8034F68);
    return (call_maybeStartEntranceCutscene_8034F68_result){ R2, R8, R9, R10, R11 };
}

typedef struct { u32 r2; } call_npc_80350BC_result;
void npc_trigger_cutscenes(Toolkit *toolkit);
/* register form: generated wrapper: npc_80350BC runs its typed function npc_trigger_cutscenes directly (the adapter's statements, no GUEST_CALL) */
static inline call_npc_80350BC_result call_npc_80350BC(void) {
    npc_trigger_cutscenes(G(Toolkit, R10));
    return (call_npc_80350BC_result){ R2 };
}

typedef struct { u32 r2; } call_cutscene_runTriggeredOverworldCutscene_8034DB0_result;
/* register form: generated wrapper: cutscene_runTriggeredOverworldCutscene_8034DB0 has no typed C interface yet */
static inline call_cutscene_runTriggeredOverworldCutscene_8034DB0_result call_cutscene_runTriggeredOverworldCutscene_8034DB0(void) {
    GUEST_CALL(cutscene_runTriggeredOverworldCutscene_8034DB0);
    return (call_cutscene_runTriggeredOverworldCutscene_8034DB0_result){ R2 };
}

typedef struct { u32 r2, r8, r9, r10, r11; } call_cutscene_tryJackInOrJackOut_8034CB6_result;
/* register form: generated wrapper: cutscene_tryJackInOrJackOut_8034CB6 has no typed C interface yet */
static inline call_cutscene_tryJackInOrJackOut_8034CB6_result call_cutscene_tryJackInOrJackOut_8034CB6(void) {
    GUEST_CALL(cutscene_tryJackInOrJackOut_8034CB6);
    return (call_cutscene_tryJackInOrJackOut_8034CB6_result){ R2, R8, R9, R10, R11 };
}

u32 try_start_l_message_cutscene(Toolkit *toolkit);
/* generated wrapper: cutscene_tryStartLMessageCutscene_8034D7C calls its typed function try_start_l_message_cutscene directly (C values, no guest registers) */
static inline u32 call_cutscene_tryStartLMessageCutscene_8034D7C(void) {
    return try_start_l_message_cutscene(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r2, r8, r9, r10, r11; } call_ghostNaviCheck_8035274_result;
void ghost_navi_check(Toolkit *toolkit);
/* register form: generated wrapper: ghostNaviCheck_8035274 runs its typed function ghost_navi_check directly (the adapter's statements, no GUEST_CALL) */
static inline call_ghostNaviCheck_8035274_result call_ghostNaviCheck_8035274(void) {
    ghost_navi_check(G(Toolkit, R10));
    return (call_ghostNaviCheck_8035274_result){ R2, R8, R9, R10, R11 };
}

typedef struct { u32 r2; } call_tryStartNotificationCutscene_8035054_result;
/* register form: generated wrapper: tryStartNotificationCutscene_8035054 has no typed C interface yet */
static inline call_tryStartNotificationCutscene_8035054_result call_tryStartNotificationCutscene_8035054(void) {
    GUEST_CALL(tryStartNotificationCutscene_8035054);
    return (call_tryStartNotificationCutscene_8035054_result){ R2 };
}

typedef struct { u32 r2; } call_cutscene_TryStartNotification_8035084_result;
/* register form: generated wrapper: cutscene_TryStartNotification_8035084 has no typed C interface yet */
static inline call_cutscene_TryStartNotification_8035084_result call_cutscene_TryStartNotification_8035084(void) {
    GUEST_CALL(cutscene_TryStartNotification_8035084);
    return (call_cutscene_TryStartNotification_8035084_result){ R2 };
}

typedef struct { u32 r1, r2, r3; } call_tryStartBbsGuiCutscene_809CF2C_result;
/* register form: generated wrapper: tryStartBbsGuiCutscene_809CF2C has no typed C interface yet */
static inline call_tryStartBbsGuiCutscene_809CF2C_result call_tryStartBbsGuiCutscene_809CF2C(void) {
    GUEST_CALL(tryStartBbsGuiCutscene_809CF2C);
    return (call_tryStartBbsGuiCutscene_809CF2C_result){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r9, r10, r11; } call_RunSecondaryContinuousMapScript_result;
void run_secondary_continuous_map_script_body(void);
/* register form: generated wrapper: RunSecondaryContinuousMapScript runs its typed function run_secondary_continuous_map_script_body directly (the adapter's statements, no GUEST_CALL) */
static inline call_RunSecondaryContinuousMapScript_result call_RunSecondaryContinuousMapScript(u32 r2, u32 r8, u32 r9, u32 r11) {
    R2 = r2;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    run_secondary_continuous_map_script_body();
    return (call_RunSecondaryContinuousMapScript_result){ R1, R2, R3, R9, R10, R11 };
}

typedef struct { u32 r10, r11; } call_RunCutscene_result;
/* register form: generated wrapper: RunCutscene has no typed C interface yet */
static inline call_RunCutscene_result call_RunCutscene(u32 r1, u32 r2, u32 r3, u32 r9, u32 r11) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(RunCutscene);
    return (call_RunCutscene_result){ R10, R11 };
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_cutscene_8034BB8(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Cutscene step, run once per frame by the overworld loop.
 * While no script is active, map triggers are checked first. A running
 * secondary map script and an active cutscene are always advanced.
 * ctx8, ctx9 and ctx11 hold the map-script context values; last_r2 holds
 * the most recent r2 result. */
static void cutscene_frame(u32 ctx8, u32 ctx9, u32 ctx11) {
    u32 last_r2 = ctx8;

    /* No script active: check for triggers. */
    if (call_IsCutsceneScriptNonNull_cutscene_8034BB8()) {
        call_RunContinuousMapScript_result map =
            call_RunContinuousMapScript(last_r2, ctx8, ctx9, ctx11);
        last_r2 = map.r2;
        ctx8 = map.r8;
        ctx9 = map.r9;
        ctx11 = map.r11;

        last_r2 = call_overworldCoordInteractionUpdate_809C968().r2;

        /* Skip the trigger chain while the player is advancing forward. */
        if (!call_playerAdvanceForwardCheck_8034C6E()) {
            last_r2 = call_HandleCoordinateInteractionCutscene().r2;

            call_maybeStartEntranceCutscene_8034F68_result entrance =
                call_maybeStartEntranceCutscene_8034F68();
            last_r2 = entrance.r2;
            ctx8 = entrance.r8;
            ctx9 = entrance.r9;
            ctx11 = entrance.r11;

            last_r2 = call_npc_80350BC().r2;
            last_r2 = call_cutscene_runTriggeredOverworldCutscene_8034DB0().r2;

            call_cutscene_tryJackInOrJackOut_8034CB6_result jack_in_out =
                call_cutscene_tryJackInOrJackOut_8034CB6();
            last_r2 = jack_in_out.r2;
            ctx8 = jack_in_out.r8;
            ctx9 = jack_in_out.r9;
            ctx11 = jack_in_out.r11;

            last_r2 = call_cutscene_tryStartLMessageCutscene_8034D7C();

            call_ghostNaviCheck_8035274_result ghost = call_ghostNaviCheck_8035274();
            last_r2 = ghost.r2;
            ctx8 = ghost.r8;
            ctx9 = ghost.r9;
            ctx11 = ghost.r11;

            last_r2 = call_tryStartNotificationCutscene_8035054().r2;
            last_r2 = call_cutscene_TryStartNotification_8035084().r2;
            last_r2 = call_tryStartBbsGuiCutscene_809CF2C().r2;
        }
    }

    /* The secondary map script always runs. */
    call_RunSecondaryContinuousMapScript_result secondary =
        call_RunSecondaryContinuousMapScript(last_r2, ctx8, ctx9, ctx11);

    /* If a cutscene is now active, run it and clear its one-shot flags. */
    if (!call_IsCutsceneScriptNonNull_cutscene_8034BB8()) {
        call_RunCutscene(secondary.r1, secondary.r2, secondary.r3,
                         secondary.r9, secondary.r11);
        call_ClearEventFlagFromImmediate_cutscene_8034BB8(0x07, 0x42);   /* EVENT_742 */
        call_ClearEventFlagFromImmediate_cutscene_8034BB8(0x07, 0x43);   /* EVENT_743 */
        call_ClearEventFlagFromImmediate_cutscene_8034BB8(0x09, 0x62);   /* EVENT_962 */
        call_ClearEventFlagFromImmediate_cutscene_8034BB8(0x09, 0x63);   /* EVENT_963 */
    }
}

/* Thin entry point. The original pops its saved r8, r9 and r12 copies back
 * on return, so r2, r8 and r9 are restored to their entry values here. */
Next cutscene_8034BB8(void) {
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;
    cutscene_frame(saved_r8, saved_r9, R11);
    R2 = saved_r8;
    R8 = saved_r8;
    R9 = saved_r9;
    RETURN_TO_CALLER();
}

/* ── check_playerCanAdvanceForward_8034C36 ── */
/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active_sub_8034C36(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();          /* Z set when fade is NOT active */
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_set_sub_8034C36(u32 group, u32 flag) {
    R0 = group;
    R1 = flag;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();          /* Z set when flag is NOT set */
}

/* register form: calls owPlayer_isBusyOrCutsceneActive_809E462 outside this file, which has no typed C interface yet */
static bool func_809E462_nonzero(void) {
    GUEST_CALL(owPlayer_isBusyOrCutsceneActive_809E462);
    return !ZERO_FLAG();          /* Z set when result is 0 */
}

/* register form: calls chatbox_mask_eFlags2009F38 outside this file, which has no typed C interface yet */
/* register form: relies on chatbox_mask_eFlags2009F38 leaving r0: its Z is r0 == 0 (and r0, r1), so testing
 * r0 is the original's branch on Z */
s32 chatbox_mask_flag(s32 flag) {
    R0 = (u32)flag;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (s32)R0;
}

/* register form: calls IsCutsceneScriptNonNull outside this file, which has no typed C interface yet */
static bool cutscene_script_nonnull(void) {
    GUEST_CALL(IsCutsceneScriptNonNull);
    return !ZERO_FLAG();          /* Z set when script IS null */
}

/* Event flags tested by the gate (group and flag number) and the chatbox mask bit. */
enum {
    EVENT_GROUP_PLAYER_MOVEMENT = 0x17,
    EVENT_FLAG_PLAYER_ADVANCE_FORWARD = 0x17,
    EVENT_FLAG_IN_SLIPRUN_STATE = 0x3D,
    CHATBOX_MASK_BLOCKS_ADVANCE = 0x80
};

/* Gate check for player movement: returns true only when the screen is fading,
 * neither the advance-forward nor sliprun event flags are set, owPlayer_isBusyOrCutsceneActive_809E462
 * returns zero, the chatbox mask bit is clear, and no cutscene script is loaded. */
bool player_advance_allowed(void) {
    if (!screen_fade_active_sub_8034C36())
        return false;
    if (event_flag_set_sub_8034C36(EVENT_GROUP_PLAYER_MOVEMENT, EVENT_FLAG_PLAYER_ADVANCE_FORWARD))
        return false;
    if (event_flag_set_sub_8034C36(EVENT_GROUP_PLAYER_MOVEMENT, EVENT_FLAG_IN_SLIPRUN_STATE))
        return false;
    if (func_809E462_nonzero())
        return false;
    if (chatbox_mask_flag(CHATBOX_MASK_BLOCKS_ADVANCE) != 0)
        return false;
    if (cutscene_script_nonnull())
        return false;
    return true;
}

/* check_playerCanAdvanceForward_8034C36() -> r0 (0 or 1), flags from final MOV */
Next check_playerCanAdvanceForward_8034C36(void) {
    R0 = (u32)player_advance_allowed();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── playerAdvanceForwardCheck_8034C6E ── */
/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active_sub_8034C6E(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();   /* Z set → fade not active */
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_set_sub_8034C6E(u8 page, u8 bit) {
    R0 = page;
    R1 = bit;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();   /* Z set → flag is clear */
}

/* register form: calls owPlayer_isBusyOrCutsceneActive_809E462 outside this file, which has no typed C interface yet */
static bool sub_809E462_nonzero(void) {
    GUEST_CALL(owPlayer_isBusyOrCutsceneActive_809E462);
    return !ZERO_FLAG();
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_active(u32 flag) {
    u32 result = chatbox_mask_eFlags(flag);
    return !(result == 0);
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_cutscene_script_present(void) {
    u32 result = cutscene_script_position();
    return !(result == 0);
}

/* Event flag (page, bit) that is set once the player has been allowed to advance forward. */
enum {
    EVENT_PLAYER_ADVANCE_FORWARD_PAGE = 0x17,
    EVENT_PLAYER_ADVANCE_FORWARD_BIT  = 0x17
};

/* Chatbox/cutscene flag bit that blocks automatic forward advance. */
#define CHATBOX_ADVANCE_BLOCK_FLAG 0x80

/* Return 1 if all conditions for player forward-advance are met:
 * screen fade active, advance flag clear, no blocking state. */
u32 can_player_advance_forward(void) {
    if (!screen_fade_active_sub_8034C6E())
        return 0;
    if (event_flag_set_sub_8034C6E(EVENT_PLAYER_ADVANCE_FORWARD_PAGE,
                                   EVENT_PLAYER_ADVANCE_FORWARD_BIT))
        return 0;
    if (sub_809E462_nonzero())
        return 0;
    if (call_chatbox_mask_active(CHATBOX_ADVANCE_BLOCK_FLAG))
        return 0;
    if (call_cutscene_script_present())
        return 0;
    return 1;
}

/* playerAdvanceForwardCheck_8034C6E() -> r0 (1 or 0), flags nz */
Next playerAdvanceForwardCheck_8034C6E(void) {
    R0 = can_player_advance_forward();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── IsNotSlipRunningAndNotInCutscene ── */
#define EVENT_IN_SLIPRUN_STATE 0x17

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool sliprun_flag_set(void) {
    R0 = EVENT_IN_SLIPRUN_STATE;
    R1 = 61;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();  /* Z clear → flag is set */
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_cutscene_script_non_null(void) {
    u32 result = cutscene_script_position();
    return !(result == 0);
}

/* Returns true unless the slip-run state flag is active or a cutscene is running. */
bool is_not_slip_running_and_not_in_cutscene(void) {
    if (sliprun_flag_set())
        return false;
    if (call_cutscene_script_non_null())
        return false;
    return true;
}

/* IsNotSlipRunningAndNotInCutscene() -> r0 (TRUE=1/FALSE=0), nz */
Next IsNotSlipRunningAndNotInCutscene(void) {
    R0 = is_not_slip_running_and_not_in_cutscene();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_tryJackInOrJackOut_8034CB6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_IsNotSlipRunningAndNotInCutscene_result;
/* register form: generated wrapper: IsNotSlipRunningAndNotInCutscene has no typed C interface yet */
static inline call_IsNotSlipRunningAndNotInCutscene_result call_IsNotSlipRunningAndNotInCutscene(void) {
    GUEST_CALL(IsNotSlipRunningAndNotInCutscene);
    return (call_IsNotSlipRunningAndNotInCutscene_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct { u32 mask; bool z; } call_TestEventFlagFromImmediate_result_cutscene_tryJackInOrJackOut_8034CB6;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_cutscene_tryJackInOrJackOut_8034CB6 call_TestEventFlagFromImmediate_cutscene_tryJackInOrJackOut_8034CB6(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_cutscene_tryJackInOrJackOut_8034CB6){ result.mask, (result.value & result.mask) == 0 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkCoordinateTrigger_8031a7a_result;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result call_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_cutscene_tryJackInOrJackOut_8034CB6(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_cutscene_tryJackInOrJackOut_8034CB6(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_cutscene_tryJackInOrJackOut_8034CB6(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

/* cutscene_tryJackInOrJackOut_8034CB6: 08034CB6-08034D7C THUMB, bn6f asm03_1_0.s:2198
 *
 * Tries to start a jack-in or jack-out cutscene. Returns 1 when nothing was
 * started (the original's r0 = 1 path) and 0 after a jack-in cutscene starts.
 * r2 is tracked explicitly: some exits leave the joypad halfword or the
 * 0x16D0 flag base in r2, and the rest take it from the last callee. */

/* Return value of the jack-in check, plus the value r2 holds on exit. */
typedef struct {
    u32 r0;
    u32 r2;
} jack_in_result;

/* Result of checkCoordinateTrigger: its r0 value and the r2 it leaves. */
typedef struct {
    u32 value;
    u32 r2;
} coord_trigger_result;

/* Table at dword_8034D6C: 8-byte entries { map key, offset }, ended by key 0xFF.
 * Returns the offset for map_key, or 0 when the map is not listed. */
static u32 find_jack_in_offset(u16 map_key) {
    const Rec_dword_8034D6C *entry = dword_8034D6C;
    while (entry->unk_00 != 0xFF) {
        if (entry->unk_00 == map_key)
            return entry->unk_04;
        entry += 1;
    }
    return 0;
}

/* Checks the player's position against the jack-in tiles.
 * register form: checkCoordinateTrigger takes the guest address of a 3-word
 * block, so the block is built in guest stack memory. The address must match
 * the original's (below its 0x14 bytes of saved registers), and r2 holds z
 * at the call. */
static coord_trigger_result check_player_coordinate(u32 x, u32 y, u32 z) {
    SP -= 0x14 + 0xC;
    ST32(SP, x);
    ST32(SP + 4, y);
    ST32(SP + 8, z);
    R2 = z;
    call_checkCoordinateTrigger_8031a7a_result check = call_checkCoordinateTrigger_8031a7a(SP);
    SP += 0x14 + 0xC;
    return (coord_trigger_result){ check.r0, check.r2 };
}

/* Starts a cutscene and returns the r2 it leaves.
 * register form: StartCutscene saves and restores r2, so r2 must hold the
 * original's value at the call, and that value is still there afterwards. */
static u32 start_cutscene_keeping_r2(u32 script, u32 param, u32 r2) {
    R2 = r2;
    call_StartCutscene_cutscene_tryJackInOrJackOut_8034CB6(script, param);
    return r2;
}

/* Plays the "can't jack in" sound and refuses the request (r0 = 1). */
static jack_in_result refuse_jack_in(u32 r2) {
    u32 r2_after_sound = call_PlaySoundEffect_cutscene_tryJackInOrJackOut_8034CB6(SOUND_CANT_JACK_IN, r2);
    return (jack_in_result){ 1, r2_after_sound };
}

static jack_in_result try_jack_in_or_jack_out(Toolkit *toolkit, u32 r2_entry) {
    /* Nothing happens while a slip is running or a cutscene is playing. */
    if (call_IsNotSlipRunningAndNotInCutscene().z)
        return (jack_in_result){ 1, r2_entry };

    /* Bit 0x100 of the joypad halfword (offset 2) must be set. */
    u32 buttons = toolkit->JoypadPtr->Pressed;
    if ((buttons & 0x100) == 0)
        return (jack_in_result){ 1, buttons };

    /* movflag EVENT_1727 is passed as r0 = 0x17, r1 = 0x27.
     * Z clear means the flag is set, and then we do nothing. */
    call_TestEventFlagFromImmediate_result_cutscene_tryJackInOrJackOut_8034CB6 immediate = call_TestEventFlagFromImmediate_cutscene_tryJackInOrJackOut_8034CB6(0x17, 0x27);
    if (!immediate.z)
        return (jack_in_result){ 1, buttons };

    GameState *game_state = toolkit->GameStatePtr;
    u16 map_key = game_state->MapId;
    u8 map_group = game_state->MapGroup;

    /* High map groups (0x80 and up) offer a jack-out instead.
     * The original passes r1 from the flag check unchanged. */
    if (map_group >= MAP_GROUP_REAL_WORLD_START) {
        u32 r2_after_ask = start_cutscene_keeping_r2(A_CutsceneScriptAskJackOut_80988E4, immediate.mask, buttons);
        return (jack_in_result){ 1, r2_after_ask };
    }

    /* Find the map's offset, then check the player's Z position with it. */
    u32 map_offset = find_jack_in_offset(map_key);
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    coord_trigger_result trigger = check_player_coordinate(
        player->X,
        player->Y,
        player->Z + map_offset);

    /* The tile index is trigger.value - 0x40 and must be in 0..0x17. */
    if ((s32)trigger.value < 0x40 || (s32)trigger.value >= 0x58)
        return refuse_jack_in(trigger.r2);

    u32 index = trigger.value - 0x40;

    /* Flag 0x16D0 + index set means this tile is already used. */
    bool blocked = call_TestEventFlag_cutscene_tryJackInOrJackOut_8034CB6(0x16D0 + index);
    if (!blocked)
        return refuse_jack_in(0x16D0);

    /* The tile table entry must be valid (not 0xFF). */
    u8 *tile_table = G(u8, game_state->Unk_64);
    u8 tile_value = tile_table[index];
    if (tile_value == 0xFF)
        return refuse_jack_in(0x16D0);

    /* Start the jack-in cutscene with (index << 8) | tile_value. */
    u32 r2_after_jack_in = start_cutscene_keeping_r2(
        A_CutsceneScriptJackIn_8098824,
        tile_value | (index << 8),
        0x16D0);
    return (jack_in_result){ 0, r2_after_jack_in };
}

/* Thin adapter: r10 is the toolkit pointer, r2 is passed in so it can be returned unchanged. */
Next cutscene_tryJackInOrJackOut_8034CB6(void) {
    jack_in_result result = try_jack_in_or_jack_out(G(Toolkit, R10), R2);
    R0 = result.r0;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── cutscene_tryStartLMessageCutscene_8034D7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_IsNotSlipRunningAndNotInCutscene_result_cutscene_tryStartLMessageCutscene_8034D7C;
/* register form: generated wrapper: IsNotSlipRunningAndNotInCutscene has no typed C interface yet */
static inline call_IsNotSlipRunningAndNotInCutscene_result_cutscene_tryStartLMessageCutscene_8034D7C call_IsNotSlipRunningAndNotInCutscene_cutscene_tryStartLMessageCutscene_8034D7C(void) {
    GUEST_CALL(IsNotSlipRunningAndNotInCutscene);
    return (call_IsNotSlipRunningAndNotInCutscene_result_cutscene_tryStartLMessageCutscene_8034D7C){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct { u32 mask; bool z; } call_TestEventFlagFromImmediate_result_cutscene_tryStartLMessageCutscene_8034D7C;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_cutscene_tryStartLMessageCutscene_8034D7C call_TestEventFlagFromImmediate_cutscene_tryStartLMessageCutscene_8034D7C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_cutscene_tryStartLMessageCutscene_8034D7C){ result.mask, (result.value & result.mask) == 0 };
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_cutscene_tryStartLMessageCutscene_8034D7C(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* cutscene_tryStartLMessageCutscene_8034D7C (08034D7C-08034DB0 THUMB, bn6f asm03_1_0.s:2298)
 *
 * Starts the L-message cutscene when the player may start one: not slipping and not
 * already in a cutscene, L (0x200) held on the joypad, and the L-message event flag clear.
 *
 * Returns the value of r2 the original leaves behind: the incoming r2 if IsNotSlip says no,
 * otherwise the joypad halfword (StartCutscene preserves r2). The r0
 * result (0 = started, 1 = not) is clobbered for every caller, so it is not returned.
 */
static u32 try_start_l_message_cutscene_keeping_r2(Toolkit *toolkit, u32 r2) {
    /* beq: IsNotSlip reported slipping or in a cutscene */
    if (call_IsNotSlipRunningAndNotInCutscene_cutscene_tryStartLMessageCutscene_8034D7C().z)
        return r2;

    /* Read the joypad's held-buttons halfword and check for L */
    Joypad *joypad = toolkit->JoypadPtr;
    u32 held = joypad->Pressed;
    if ((held & 0x200) == 0)
        return held;

    /* EVENT_L_MESSAGE_ACTIVE (movflag expands to r0 = 0x17, r1 = 0x28).
     * bne: the flag is already set, so do not start the cutscene. */
    call_TestEventFlagFromImmediate_result_cutscene_tryStartLMessageCutscene_8034D7C flag = call_TestEventFlagFromImmediate_cutscene_tryStartLMessageCutscene_8034D7C(0x17, 0x28);
    if (!flag.z)
        return held;

    /* Start the L-message cutscene script; r1 is passed through from the flag test.
     * StartCutscene preserves r2, so it still holds the joypad halfword. */
    call_StartCutscene_cutscene_tryStartLMessageCutscene_8034D7C(A_CutsceneScriptLMessage_80991F4, flag.mask);
    return held;
}

/* Entry for direct C callers, which have no incoming r2 to keep. */
u32 try_start_l_message_cutscene(Toolkit *toolkit) {
    return try_start_l_message_cutscene_keeping_r2(toolkit, 0);
}

/* 08034D7C: entry point. Inputs: r10 (toolkit), r2 (kept on the first early exit). Outputs: r2. */
Next cutscene_tryStartLMessageCutscene_8034D7C(void) {
    R2 = try_start_l_message_cutscene_keeping_r2(G(Toolkit, R10), R2);
    RETURN_TO_CALLER();
}

/* ── cutscene_runTriggeredOverworldCutscene_8034DB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsNotSlipRunningAndNotInCutscene_result_cutscene_runTriggeredOverworldCutscene_8034DB0;
/* register form: generated wrapper: IsNotSlipRunningAndNotInCutscene has no typed C interface yet */
static inline call_IsNotSlipRunningAndNotInCutscene_result_cutscene_runTriggeredOverworldCutscene_8034DB0 call_IsNotSlipRunningAndNotInCutscene_cutscene_runTriggeredOverworldCutscene_8034DB0(void) {
    GUEST_CALL(IsNotSlipRunningAndNotInCutscene);
    return (call_IsNotSlipRunningAndNotInCutscene_result_cutscene_runTriggeredOverworldCutscene_8034DB0){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_cutscene_runTriggeredOverworldCutscene_8034DB0(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

typedef struct { u32 r0, r2, r4; bool z, n; } call_cutscene_findTriggerListEntryOffset_8034E3C_result;
/* register form: generated wrapper: cutscene_findTriggerListEntryOffset_8034E3C has no typed C interface yet */
static inline call_cutscene_findTriggerListEntryOffset_8034E3C_result call_cutscene_findTriggerListEntryOffset_8034E3C(u32 r1, u32 r7) {
    R1 = r1;
    R7 = r7;
    GUEST_CALL(cutscene_findTriggerListEntryOffset_8034E3C);
    return (call_cutscene_findTriggerListEntryOffset_8034E3C_result){ R0, R2, R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r7; bool z, n; } call_story_checkEntryAlliance_8034E88_result;
/* register form: generated wrapper: story_checkEntryAlliance_8034E88 has no typed C interface yet */
static inline call_story_checkEntryAlliance_8034E88_result call_story_checkEntryAlliance_8034E88(u32 r0, u32 r1, u32 r4) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    GUEST_CALL(story_checkEntryAlliance_8034E88);
    return (call_story_checkEntryAlliance_8034E88_result){ R1, R2, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

#define TRIGGER_LIST_COUNT 3

/* Cutscene started by each overworld trigger list, in the order they are checked. */
static const u32 sTriggerListScripts[TRIGGER_LIST_COUNT] = {
    A_byte_8099EA0,
    A_byte_809AA34,
    A_byte_809CAD8,
};

/* Start the overworld cutscene that is due, if any: either the one requested in
 * eS200AC80, or one triggered by the coordinate interaction the player is on. */
/* register form: the original holds the coordinate interaction value in r4 while it searches
 * the trigger lists, and the search wrapper has no parameter for it. */
static void start_due_overworld_cutscene(void) {
    call_IsNotSlipRunningAndNotInCutscene_result_cutscene_runTriggeredOverworldCutscene_8034DB0 gate = call_IsNotSlipRunningAndNotInCutscene_cutscene_runTriggeredOverworldCutscene_8034DB0();
    if (gate.z)
        return;

    if (LD16(A_eS200AC80 + (A_word_200AC84 - 0x200AC80)) != 0) {
        call_StartCutscene_cutscene_runTriggeredOverworldCutscene_8034DB0(A_byte_809A8A8, gate.r1);
        return;
    }

    GameState *gameState = G(GameState, LD32(A_eToolkit + oToolkit_GameStatePtr));
    u32 interaction = LD8((u32)(uintptr_t)gameState + oGameState_CoordInteractionValue);
    if (interaction == 0)
        return;

    R4 = interaction;

    /* The entry check hands back a new r7, which the next list search takes as input. */
    u32 searchContext = (u32)(uintptr_t)gameState;
    for (u32 list = 0; list < TRIGGER_LIST_COUNT; list++) {
        call_cutscene_findTriggerListEntryOffset_8034E3C_result entry =
            call_cutscene_findTriggerListEntryOffset_8034E3C(list, searchContext);
        if (!entry.z)
            continue;

        call_story_checkEntryAlliance_8034E88_result check =
            call_story_checkEntryAlliance_8034E88(entry.r0, list, entry.r4);
        searchContext = check.r7;
        if (!check.z)
            continue;

        call_StartCutscene_cutscene_runTriggeredOverworldCutscene_8034DB0(sTriggerListScripts[list], check.r1);
        return;
    }
}

/* register form: the searches and entry checks overwrite r4 and r7, which this function's
 * caller expects to get back unchanged. */
static void run_triggered_overworld_cutscene(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;

    start_due_overworld_cutscene();

    R4 = savedR4;
    R7 = savedR7;
}

/* cutscene_runTriggeredOverworldCutscene_8034DB0() -> r2 (left behind by the callees) */
Next cutscene_runTriggeredOverworldCutscene_8034DB0(void) {
    run_triggered_overworld_cutscene();
    RETURN_TO_CALLER();
}

/* ── cutscene_findTriggerListEntryOffset_8034E3C ── */
/* Result of scanning a 0xFFFF-terminated list of u16 entries. */
typedef struct {
    u32 offset;          /* byte offset of the match, or just past the terminator */
    u32 hit_terminator;  /* 1 if the 0xFFFF end marker was reached, 0 on a match */
} SearchResult;

/* Scan the list selected by table_index for the u16 at record+4.
 * The list is a sequence of u16 values ending with 0xFFFF. */
static SearchResult find_list_entry(u32 table_index, GameState *record) {
    /* Pointer table of lists, one word per index. */
    u32 list = off_8034E64[table_index];
    u16 wanted = record->MapId;
    u32 offset = 0;

    for (;;) {
        u16 entry = LD16(list + offset);
        if (entry == wanted) {
            SearchResult found = { offset, 0 };
            return found;
        }
        offset += 2;
        if (entry == 0xFFFF) {
            SearchResult end = { offset, 1 };
            return end;
        }
    }
}

/* cutscene_findTriggerListEntryOffset_8034E3C(r1 = table index, r7 = record pointer) -> r0 = r2 = offset.
 * r4 is not written: the original pushes and pops it, so it returns with its
 * entry value (the terminator flag only lives in a local there).
 * Flags: the original's tst r4, r4 sets Z when no terminator was hit. */
Next cutscene_findTriggerListEntryOffset_8034E3C(void) {
    SearchResult result = find_list_entry(R1, G(GameState, R7));
    R0 = result.offset;
    R2 = result.offset;
    SET_FLAGS_NZ(result.hit_terminator);
    RETURN_TO_CALLER();
}

/* ── story_checkEntryAlliance_8034E88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_8034E88(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Check if a menu entry (by index and category) is selectable given the current alliance.
 * Returns: result in r1 (1 = selectable, 0 = not, or the raw byte on mismatch),
 *          the byte-table pointer in r2, and a value for flag setting in flags_sub. */
typedef struct {
    u32 r1;
    u32 r2;
    u32 flags_sub;
} EntryCheckResult;

static EntryCheckResult check_entry_selectable(u32 entry, u32 category, u32 alliance) {
    u8 *byte_table = off_8034EDC[category];

    /* Category 0 has special shortcut checks before the byte-table lookup. */
    if (category == 0) {
        if (entry == 6) {
            /* Flag EVENT_E00 (0xE00) not set → entry 6 is selectable. */
            if (call_TestEventFlagFromImmediate_sub_8034E88(0xE, 0))
                return (EntryCheckResult){ 1, (u32)(uintptr_t)byte_table, 0 };
        }
        if (entry == 0xA)
            return (EntryCheckResult){ 1, (u32)(uintptr_t)byte_table, 0 };
    }

    /* General path: look up the required alliance byte for this entry. */
    u8 table_byte = byte_table[(entry >> 1)];
    if (table_byte != alliance)
        return (EntryCheckResult){ table_byte, (u32)(uintptr_t)byte_table, alliance };

    /* Alliance matches; entry 8 additionally requires flag 0x0084 NOT set. */
    if (entry == 8) {
        if (!call_TestEventFlagFromImmediate_sub_8034E88(0, 0x84))
            return (EntryCheckResult){ 0, (u32)(uintptr_t)byte_table, 0 };
        return (EntryCheckResult){ 1, (u32)(uintptr_t)byte_table, 0 };
    }

    return (EntryCheckResult){ 0, (u32)(uintptr_t)byte_table, 0 };
}

/* story_checkEntryAlliance_8034E88(r0 = entry, r1 = category, r4 = alliance) -> r1 = result, r2 = table ptr */
Next story_checkEntryAlliance_8034E88(void) {
    EntryCheckResult res = check_entry_selectable(R0, R1, R4);
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(R1, res.flags_sub);
    RETURN_TO_CALLER();
}

/* ── HandleCoordinateInteractionCutscene ── */
bool is_not_slip_running_and_not_in_cutscene(void);
/* generated wrapper: IsNotSlipRunningAndNotInCutscene calls its typed function is_not_slip_running_and_not_in_cutscene directly (C values, no guest registers) */
static inline bool call_not_slipping_and_not_in_cutscene(void) {
    bool result = is_not_slip_running_and_not_in_cutscene();
    return !(result == 0);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set_HandleCoordinateInteractionCutscene(u16 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_start_cutscene_HandleCoordinateInteractionCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* Start the object-interaction cutscene for the coordinate interaction the player is
 * standing on.  Interaction value 0 means "none"; 0xF0-0xFF are the sixteen ordinary
 * slots of the current map (each guarded by a one-shot event flag), and Graveyard 2
 * additionally has sixteen extra slots at 0x60-0x6F. */
void handle_coordinate_interaction_cutscene(Toolkit *toolkit) {
    if (!call_not_slipping_and_not_in_cutscene())
        return;

    GameState *gameState = toolkit->GameStatePtr;
    u8 interaction = gameState->CoordInteractionValue;
    if (interaction == 0)
        return;

    u8 mapGroup  = gameState->MapGroup;
    u8 mapNumber = gameState->MapNumber;

    const u32 *tableBase;   /* array, per map group, of pointers to per-map text-index tables */
    u32 groupIndex;  /* index into tableBase */
    u32 slot;        /* index into the selected map's text-index table */

    if (mapGroup == GROUP_GRAVEYARD_IMMORTAL_AREA
        && mapNumber == MAP_GRAVEYARD2
        && interaction >= 0x60 && interaction <= 0x6F) {
        /* Graveyard 2's extra interactions are listed in the internet-area table,
         * in slots 0x10-0x1F right after the ordinary ones. */
        tableBase  = off_8034728;
        groupIndex = mapGroup - INTERNET_MAP_GROUP_START;
        slot       = interaction - 0x60 + 0x10;
    } else {
        if (interaction < 0xF0)
            return;                        /* not an ordinary interaction slot */
        slot = interaction - 0xF0;
        if (call_event_flag_set_HandleCoordinateInteractionCutscene(EVENT_16C0 + slot))
            return;                        /* one-shot interaction, already triggered */

        if (mapGroup >= INTERNET_MAP_GROUP_START) {
            tableBase  = off_8034728;
            groupIndex = mapGroup - INTERNET_MAP_GROUP_START;
        } else {
            tableBase  = off_803461C;
            groupIndex = mapGroup;
        }
    }

    u32 *groupTables = G(u32, tableBase[groupIndex]);
    u8 *mapTexts    = G(u8, groupTables[mapNumber]);
    u8 textIndex    = mapTexts[slot];
    if (textIndex == 0xFF)
        return;                            /* 0xFF = nothing to show for this slot */

    call_start_cutscene_HandleCoordinateInteractionCutscene(A_CutsceneScriptObjectInteract_8098358, textIndex);
}

/* HandleCoordinateInteractionCutscene(r10 = toolkit) -> r2 unchanged */
Next HandleCoordinateInteractionCutscene(void) {
    handle_coordinate_interaction_cutscene(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── maybeStartEntranceCutscene_8034F68 ── */
u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_cutscene_script_non_null_sub_8034F68(void) {
    u32 result = cutscene_script_position();
    return !(result == 0);
}

/* register form: calls checkCoordinateTrigger_8031a7a outside this file, which has no typed C interface yet.
 * Writes its trigger-id result into *out_id (game semantics: the second return register). */
static void check_coordinate_trigger_sub_8034F68(u32 coords, u32 *out_id) {
    R0 = coords;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    *out_id = R1;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_start_cutscene_sub_8034F68(u32 script_addr, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script_addr, param);
}

/* Door-entrance cutscene trigger: when the player's overworld position sits on a door,
 * if the per-door event flag is set and the door's slot is enabled, start the entrance
 * cutscene script for that door (slot id 1..15). */
static void maybe_start_entrance_cutscene(Toolkit *toolkit_r10, u32 saved_r2) {
    (void)saved_r2;               /* caller-preserved; original never wrote r2 here */

    if (call_cutscene_script_non_null_sub_8034F68())
        return;

    GameState *game_state = toolkit_r10->GameStatePtr;
    OWPlayerObject *player_obj = game_state->OverworldPlayerObjectPtr;
    u32 coords = (u32)(uintptr_t)player_obj + 0x1C;

    u32 trigger_id;
    check_coordinate_trigger_sub_8034F68(coords, &trigger_id);

    if (trigger_id < 1 || trigger_id > 0xF)
        return;

    u32 flag = 0x16F0 + trigger_id;
    if (!call_event_flag_set(flag))
        return;

    u32 slot_addr = A_unk_2011EA0 + trigger_id * 4;
    if (LD8(slot_addr) == 0)
        return;

    call_start_cutscene_sub_8034F68(A_CutsceneScriptEntranceInteract_8098384, LD32(slot_addr));
}

Next maybeStartEntranceCutscene_8034F68(void) {
    /* inputs: r4..r12, lr; outputs: r2, r4..r12 */
    u32 r2_in = R2;
    u32 r10_in = R10;
    R2 = r2_in;     /* caller-preserved on this path; original leaves r2 unchanged */
    maybe_start_entrance_cutscene(G(Toolkit, r10_in), r2_in);
    RETURN_TO_CALLER();
}

/* ── cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct { u32 mask; bool z; } call_TestEventFlagFromImmediate_result_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 call_TestEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8){ result.mask, (result.value & result.mask) == 0 };
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* True when the game state's current map or map group differs from the last one,
 * i.e. the player just arrived on a new map. */
static bool map_changed_since_last(GameState *game_state_addr) {
    GameState *game_state = game_state_addr;
    if (game_state->MapNumber != game_state->LastMapNumber)
        return true;
    return game_state->MapGroup != game_state->LastMapGroup;
}

/* Starts the on-map-enter cutscene after a jack-in, if conditions allow.
 * The three jack-in flags are cleared on every path. */
void try_start_cutscene_on_map_enter_after_jack_in(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;

    /* Start only if the map changed, EVENT_1703 is clear and no cutscene is running.
     * Each call's Z flag is clear when the condition is false (the flag is set, or
     * a script is present), so we continue when Z is set. */
    bool may_start = map_changed_since_last(game_state)
                  && call_TestEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(0x17, 3).z        /* EVENT_1703 */
                  && call_IsCutsceneScriptNonNull_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8();

    if (!may_start) {
        call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(0x17, 3);                     /* EVENT_1703 */
        call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(0x17, 0x24);                  /* EVENT_1724 */
        call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(1, 0x27);                     /* EVENT_127 */
        return;
    }

    /* EVENT_127 selects the alternate script. The test's r1 result is passed on
     * to StartCutscene as its parameter, as the original leaves it in r1. */
    u32 script = A_CutsceneScriptOnMapEnterAfterJackIn_809895C;
    call_TestEventFlagFromImmediate_result_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 ev127 = call_TestEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(1, 0x27);
    if (!ev127.z)
        script = A_cutsceneAfterJackInAltScript_80989C1;

    call_StartCutscene(script, ev127.mask);
    call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(0x17, 3);                         /* EVENT_1703 */
    call_ClearEventFlagFromImmediate_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(1, 0x27);                         /* EVENT_127 */
}

/* cutscene_TryStartOnMapEnterAfterJackIn_8034FB8: r10 = toolkit -> (no outputs) */
Next cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(void) {
    try_start_cutscene_on_map_enter_after_jack_in(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── map_dispatchInternetGroupHook ── */
/* map_dispatchInternetGroupHook: 08035028-08035054 THUMB (bn6f asm03_1_0.s:2677).
 * Calls the per-group hook from the internet map group jump table, if the
 * current map group has one. r1 and r2 are the results; r4-r7 are preserved. */

struct internet_hook_regs {
    u32 r1;
    u32 r2;
};

/* Calls the hook with the registers the original sets up. Returns r1 and r2 as the
 * callee leaves them, and restores r4-r7 to their entry values as the original's
 * pop does. */
/* register form: the hook is a guest code address reached through a jump table,
 * and the original's push/pop restores r4-r7 after the call, so they are saved and
 * restored here. */
static struct internet_hook_regs call_internet_group_hook(u32 hook, u32 map_index,
                                                          u32 map_number, u32 game_state,
                                                          u32 table_offset) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    struct internet_hook_regs out;

    R0 = map_index;
    R1 = map_number;
    R2 = 0xFF;
    R5 = game_state;
    R6 = hook;
    R7 = table_offset;
    GUEST_CALL_ADDR(hook);

    out.r1 = R1;
    out.r2 = R2;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return out;
}

/* Runs the hook of the current internet map group, passing it the two bytes of the
 * saved real-world map id. Without a hook, the results are the id's upper byte and
 * the byte mask used to split the id. */
static struct internet_hook_regs dispatch_internet_group_hook(void) {
    enum { MAP_ID_BYTE_MASK = 0xFF };

    GameState *game_state = eToolkit.GameStatePtr;
    u32 saved_map_id = game_state->SavedRealWorldMapId;
    u32 map_number = saved_map_id >> 8;
    u32 map_index = saved_map_id & MAP_ID_BYTE_MASK;
    u32 map_group = game_state->MapGroup;
    struct internet_hook_regs no_hook = { map_number, MAP_ID_BYTE_MASK };
    u32 table_offset;
    u32 hook;

    /* Only map groups at or above INTERNET_MAP_GROUP_START have a hook. */
    if (map_group < INTERNET_MAP_GROUP_START)
        return no_hook;

    table_offset = (map_group - INTERNET_MAP_GROUP_START) << 2;
    hook = UnkInternetMapGroupJumptable_8034784[table_offset / sizeof(*UnkInternetMapGroupJumptable_8034784)];
    if (hook == 0)
        return no_hook;

    return call_internet_group_hook(hook, map_index, map_number, (uintptr_t)game_state, table_offset);
}

/* map_dispatchInternetGroupHook: r1, r2 are written back. */
Next map_dispatchInternetGroupHook(void) {
    struct internet_hook_regs out = dispatch_internet_group_hook();
    R1 = out.r1;
    R2 = out.r2;
    RETURN_TO_CALLER();
}

/* ── tryStartNotificationCutscene_8035054 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_IsNotSlipRunningAndNotInCutscene_result_tryStartNotificationCutscene_8035054;
/* register form: generated wrapper: IsNotSlipRunningAndNotInCutscene has no typed C interface yet */
static inline call_IsNotSlipRunningAndNotInCutscene_result_tryStartNotificationCutscene_8035054 call_IsNotSlipRunningAndNotInCutscene_tryStartNotificationCutscene_8035054(void) {
    GUEST_CALL(IsNotSlipRunningAndNotInCutscene);
    return (call_IsNotSlipRunningAndNotInCutscene_result_tryStartNotificationCutscene_8035054){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct { u32 cutscene_param; bool z; } call_TestEventFlagFromImmediate_result_tryStartNotificationCutscene_8035054;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_tryStartNotificationCutscene_8035054 call_TestEventFlagFromImmediate_tryStartNotificationCutscene_8035054(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_tryStartNotificationCutscene_8035054){ result.mask, (result.value & result.mask) == 0 };
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_tryStartNotificationCutscene_8035054(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* Notification event flag 0x171A, passed to TestEventFlagFromImmediate as two bytes. */
#define NOTIFICATION_FLAG_HIGH_BYTE 0x17u
#define NOTIFICATION_FLAG_LOW_BYTE  0x1Au

/* Map-change counter value meaning that no map change is pending. */
#define MAP_CHANGE_COUNTER_NONE 0xFFu

/* Start the notification cutscene if the player is free to move, the map has changed
 * since the last check, and the notification event flag is set. */
static void try_start_notification_cutscene(void) {
    /* Bail out if a slip is running or a cutscene is already active. */
    if (call_IsNotSlipRunningAndNotInCutscene_tryStartNotificationCutscene_8035054().z)
        return;

    /* Bail out if the map-change counter is MAP_CHANGE_COUNTER_NONE (no map change pending). */
    GameState *state = eToolkit.GameStatePtr;
    if (state->LastMapChangeCounter == MAP_CHANGE_COUNTER_NONE)
        return;

    /* Bail out unless the notification event flag is set. The flag test also returns the
     * cutscene parameter, which is passed on to StartCutscene. */
    call_TestEventFlagFromImmediate_result_tryStartNotificationCutscene_8035054 flag =
        call_TestEventFlagFromImmediate_tryStartNotificationCutscene_8035054(NOTIFICATION_FLAG_HIGH_BYTE, NOTIFICATION_FLAG_LOW_BYTE);
    if (flag.z)
        return;

    call_StartCutscene_tryStartNotificationCutscene_8035054(A_CutsceneScriptNotification_809AE68, flag.cutscene_param);
}

/* tryStartNotificationCutscene_8035054: takes no arguments (the Toolkit is the global eToolkit).
 * Returns nothing. */
Next tryStartNotificationCutscene_8035054(void) {
    try_start_notification_cutscene();
    RETURN_TO_CALLER();
}

/* ── cutscene_TryStartNotification_8035084 ── */
/* Slip/cutscene check: the game's Z flag is set when a slip is running or a
 * cutscene is active, so the field is free when Z is clear. */
bool is_not_slip_running_and_not_in_cutscene(void);
/* generated wrapper: IsNotSlipRunningAndNotInCutscene calls its typed function is_not_slip_running_and_not_in_cutscene directly (C values, no guest registers) */
static inline bool call_is_not_slip_running_and_not_in_cutscene_cutscene_TryStartNotification_8035084(void) {
    bool result = is_not_slip_running_and_not_in_cutscene();
    return !(result == 0);
}

/* Takes the next pending notification request from the queue; returns 0 if none is available. */
u32 claim_pending_request(void);
/* generated wrapper: claimNextPendingRequest_8035756 calls its typed function claim_pending_request directly (C values, no guest registers) */
static inline u32 call_claim_pending_request_cutscene_TryStartNotification_8035084(void) {
    return claim_pending_request();
}

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_cutscene_TryStartNotification_8035084(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* cutscene_TryStartNotification_8035084: if the field is free and a notification
 * is pending, start its cutscene. Returns 0 if a cutscene was started, else 1.
 * The result left behind by the StartCutscene call is not written here. */
static u32 try_start_notification(void) {
    /* Bail out if a slip is running or a cutscene is already active. */
    if (!call_is_not_slip_running_and_not_in_cutscene_cutscene_TryStartNotification_8035084())
        return 1;

    /* Take the next pending request; bail out if there is none. */
    u32 claimed_request = call_claim_pending_request_cutscene_TryStartNotification_8035084();
    if (claimed_request == 0)
        return 1;

    call_StartCutscene_cutscene_TryStartNotification_8035084(A_CutsceneScriptNotification_8098BB8, claimed_request);
    return 0;
}

/* Entry point: returns 0 in R0 if a cutscene was started, else 1. */
Next cutscene_TryStartNotification_8035084(void) {
    R0 = try_start_notification();
    RETURN_TO_CALLER();
}

/* ── owPlayer_80350a8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_spawnOWPlayerObjectForEnterMap_809e064_result;
/* register form: generated wrapper: spawnOWPlayerObjectForEnterMap_809e064 has no typed C interface yet */
static inline call_spawnOWPlayerObjectForEnterMap_809e064_result call_spawnOWPlayerObjectForEnterMap_809e064(u32 r1, u32 r2, u32 r3) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(spawnOWPlayerObjectForEnterMap_809e064);
    return (call_spawnOWPlayerObjectForEnterMap_809e064_result){ R5, R6, R7 };
}

typedef struct { u32 r2; } call_camera_writeUnk03_14_80301b2_result;
/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline call_camera_writeUnk03_14_80301b2_result call_camera_writeUnk03_14_80301b2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
    return (call_camera_writeUnk03_14_80301b2_result){ R2 };
}

/* Spawn the overworld player object, then point the camera at its coordinates.
 * The original restores the caller's r5 from the stack on return, so the
 * typed function hands back the r5 it was given and the adapter writes it
 * into R5. r6/r7 and r2 come from the callees and are left as they are. */
static u32 spawn_and_focus_owplayer(u32 spawn_arg1, u32 spawn_arg2,
                                    u32 spawn_arg3, u32 caller_r5) {
    call_spawnOWPlayerObjectForEnterMap_809e064_result spawned =
        call_spawnOWPlayerObjectForEnterMap_809e064(spawn_arg1, spawn_arg2, spawn_arg3);

    /* Camera target is the player object's coordinates block. */
    u32 player_coords = spawned.r5 + oOWPlayerObject_Coords;
    call_camera_writeUnk03_14_80301b2(1, player_coords);

    return caller_r5;
}

/* owPlayer_80350a8: 080350A8-080350BC THUMB, bn6f asm03_1_0.s:2762
 * inputs: r1 r2 r3 r10 lr; outputs: r2 r5 r6 r7; preserved: r3 r4 r5 r6 r7 */
Next owPlayer_80350a8(void) {
    R5 = spawn_and_focus_owplayer(R1, R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── npc_80350BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_IsNotSlipRunningAndNotInCutscene_result_npc_80350BC;
/* register form: generated wrapper: IsNotSlipRunningAndNotInCutscene has no typed C interface yet */
static inline call_IsNotSlipRunningAndNotInCutscene_result_npc_80350BC call_IsNotSlipRunningAndNotInCutscene_npc_80350BC(void) {
    GUEST_CALL(IsNotSlipRunningAndNotInCutscene);
    return (call_IsNotSlipRunningAndNotInCutscene_result_npc_80350BC){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct { u32 mask; bool z; } call_TestEventFlagFromImmediate_result_npc_80350BC;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_npc_80350BC call_TestEventFlagFromImmediate_npc_80350BC(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_npc_80350BC){ result.mask, (result.value & result.mask) == 0 };
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_npc_80350BC(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Starts a cutscene for the NPC on the current map, based on event flags 170A and 170B.
 * Only runs on map groups >= 0x80, and only when the slip/cutscene check passes.
 * Returns nothing: the original's r0 result is clobbered and not part of the contract. */
void npc_trigger_cutscenes(Toolkit *toolkit) {
    u8 map_group = toolkit->GameStatePtr->MapGroup;
    if (map_group < 0x80)
        return;
    if (call_IsNotSlipRunningAndNotInCutscene_npc_80350BC().z)
        return;

    /* EVENT_1708: if set, play the first cutscene (its param is the flag call's r1) */
    call_TestEventFlagFromImmediate_result_npc_80350BC first = call_TestEventFlagFromImmediate_npc_80350BC(0x17, 0x08);
    if (!first.z) {
        call_StartCutscene_npc_80350BC(A_byte_8099E04, first.mask);
        return;
    }

    /* EVENT_170A: if set and the object's field at +0x24 is zero, consume it and play cutscene 1 */
    S2001c04 *s2001c04 = toolkit->S2001c04_Ptr;
    call_TestEventFlagFromImmediate_result_npc_80350BC ev170a = call_TestEventFlagFromImmediate_npc_80350BC(0x17, 0x0A);
    if (!ev170a.z) {
        if (s2001c04->EncounterGate == 0) {
            call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, 0x0A);
            call_StartCutscene_npc_80350BC(A_byte_8099DC0, 1);
            return;
        }
    }

    /* EVENT_170B: same pattern with field +0x28 and cutscene 2 (param 0) */
    call_TestEventFlagFromImmediate_result_npc_80350BC ev170b = call_TestEventFlagFromImmediate_npc_80350BC(0x17, 0x0B);
    if (ev170b.z)
        return;
    if (s2001c04->EncounterGateFlag != 0)
        return;
    call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, 0x0B);
    call_StartCutscene_npc_80350BC(A_byte_8099DC0, 0);
}

/* npc_80350BC(r10 = toolkit) -> r2 (r2 is left as StartCutscene leaves it, if called) */
Next npc_80350BC(void) {
    npc_trigger_cutscenes(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── npc_spawnOverworldNPCObjectsForMap ── */
/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_1721_set(void) {
    R0 = 0x17;  /* EVENT_1721 >> 8 */
    R1 = 0x21;  /* EVENT_1721 & 0xFF */
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();  /* Z set if flag is clear */
}

/* register form: calls npc_freeAllObjectsThenSpawnObjectsFromList outside this file, which has no typed C interface yet */
static void spawn_npc_object_list(u32 script_ptr, u32 map_num_x4, u32 area_array, u32 game_state) {
    R0 = script_ptr;
    R1 = map_num_x4;
    R2 = area_array;
    R3 = game_state;
    GUEST_CALL(npc_freeAllObjectsThenSpawnObjectsFromList);
}

/* Spawn overworld NPC objects for the current map, unless EVENT_1721 is set.
 * Indexes into the per-group NPC list table (real-world or internet) using
 * MapGroup and MapNumber from the game state, then delegates to the spawn routine. */
void npc_spawn_overworld_npc_objects(Toolkit *toolkit) {
    if (event_flag_1721_set())
        return;

    GameState *game_state = toolkit->GameStatePtr;
    u32 map_group  = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;

    const u32 *npc_list_base;
    if (map_group >= INTERNET_MAP_GROUP_START) {
        npc_list_base = NPCList_maps80;
        map_group -= INTERNET_MAP_GROUP_START;
    } else {
        npc_list_base = NPCList_maps00;
    }

    u32 area_array = npc_list_base[map_group];
    u32 map_num_x4 = map_number << 2;
    u32 script_ptr = LD32(area_array + map_num_x4);

    /* The callee reads R0-R3; mirror what the original assembly had in those
     * registers at the point of the bl. */
    spawn_npc_object_list(script_ptr, map_num_x4, area_array, (uintptr_t)game_state);
}

/* npc_spawnOverworldNPCObjectsForMap(r10 = toolkit ptr) -> r0-r3 from callees */
Next npc_spawnOverworldNPCObjectsForMap(void) {
    npc_spawn_overworld_npc_objects(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── mapObject_spawnMapObjectsForMap ── */
/* register form: the callee takes its arguments in R0, R2 and R3 and is reached
 * through a code address loaded from a jump table, so the call cannot be typed. */
void call_spawn_handler(u32 handler, u32 table_offset, u32 game_state) {
    R0 = table_offset;
    R2 = handler;
    R3 = game_state;
    GUEST_CALL_ADDR(handler);
}

/* Spawn objects using the current map group's real-world or internet handler. */
void spawn_map_objects_for_map(u32 unused) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    const u32 *handlers;
    u32 group_index;

    (void)unused;

    if (map_group >= INTERNET_MAP_GROUP_START) {
        handlers = (const u32 *)A_InternetSpawnMapObjectJumptable;
        group_index = map_group - INTERNET_MAP_GROUP_START;
    } else {
        handlers = (const u32 *)A_RealWorldSpawnMapObjectJumptable;
        group_index = map_group;
    }

    u32 handler = handlers[group_index];
    u32 table_offset = group_index * sizeof(*handlers);
    call_spawn_handler(handler, table_offset, (uintptr_t)game_state);
}

Next mapObject_spawnMapObjectsForMap(void) {
    spawn_map_objects_for_map(A_eToolkit);
    RETURN_TO_CALLER();
}

/* ── LoadBGAnimForMapGroup ── */
/* register form: the loader is reached through a jump table and leaves its own value in r3,
 * which callers see; it may also use r4-r7, which this function must give back unchanged. */
static u32 call_internet_bg_anim_loader(u32 table_offset, u32 loader, u32 game_state) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = table_offset;
    R2 = loader;
    R3 = game_state;
    GUEST_CALL_ADDR(loader);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return R3;
}

/* Only Internet map groups have background animation loaders in this table. */
static u32 load_bg_anim_for_map_group(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;

    if (map_group < INTERNET_MAP_GROUP_START)
        return (uintptr_t)game_state;

    const u32 *loaders = (const u32 *)A_InternetLoadBGAnimJumptable;
    u32 loader_index = map_group - INTERNET_MAP_GROUP_START;
    u32 table_offset = loader_index * sizeof(*loaders);
    u32 loader = loaders[loader_index];

    return call_internet_bg_anim_loader(table_offset, loader, (uintptr_t)game_state);
}

Next LoadBGAnimForMapGroup(void) {
    R3 = load_bg_anim_for_map_group();
    RETURN_TO_CALLER();
}

/* ── npc_freeAllObjectsIfDifferentMap_80351b4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 spawn_out0, spawn_out1, spawn_out2, spawn_out3, spawn_out8, spawn_out9, spawn_out10, spawn_out11, spawn_out12; bool z, n, c, v; } call_npc_freeAllObjectsThenSpawnObjectsFromList_result;
/* register form: generated wrapper: npc_freeAllObjectsThenSpawnObjectsFromList has no typed C interface yet */
static inline call_npc_freeAllObjectsThenSpawnObjectsFromList_result call_npc_freeAllObjectsThenSpawnObjectsFromList(u32 r0, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(npc_freeAllObjectsThenSpawnObjectsFromList);
    return (call_npc_freeAllObjectsThenSpawnObjectsFromList_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free every NPC object, then spawn the objects described by the list at dword_80351C4.
 * The three extra arguments are passed through to the callee unchanged. */
static void reset_npc_objects_from_list(u32 spawn_extra0, u32 spawn_extra1, u32 spawn_extra2) {
    call_npc_freeAllObjectsThenSpawnObjectsFromList(A_dword_80351C4, spawn_extra0, spawn_extra1, spawn_extra2);
}

/* npc_freeAllObjectsIfDifferentMap_80351b4: no outputs of its own. The callee's
 * registers and flags are already left in place by the wrapper call. */
Next npc_freeAllObjectsIfDifferentMap_80351b4(void) {
    reset_npc_objects_from_list(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── enableGhostNavi_80351C8 ── */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_test_event_flag(u16 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_set_event_flag_enableGhostNavi_80351C8(u16 flag) {
    story_flag_set(flag);
}

/* Enable ghost navi events: for each (condition, target) pair in the table,
 * if the condition event flag is already set, set the target event flag.
 * Table is terminated by a 0x0000 condition entry. */
static void enable_ghost_navi(void) {
    const Rec_word_80351EC *table = word_80351EC;
    u16 condition;

    while ((condition = table->unk_00) != 0) {
        if (call_test_event_flag(condition))
            call_set_event_flag_enableGhostNavi_80351C8(table->unk_02);
        table += 1; /* one (condition, target) pair = 4 bytes */
    }
}

/* enableGhostNavi_80351C8: r4-r7 preserved, clobbers r0-r3/lr/nz/c/v */
Next enableGhostNavi_80351C8(void) {
    enable_ghost_navi();
    RETURN_TO_CALLER();
}

/* ── handleDriveOutEvents_803522E ── */
/* register form: calls SetEventFlag outside this file, which has no typed C interface yet */
static void set_event_flag_sub_803522E(u32 flag) {
    R0 = flag;
    GUEST_CALL(SetEventFlag);
}

/* Scan the drive-out event table in guest RAM and set the flag whose trigger
 * matches `event`. The table at A_word_8035250 is a flat array of {trigger,
 * flag} u16 pairs, terminated by a 0xFFFF trigger entry.
 * Returns the final r1 value left in the guest register: the 0xFFFF sentinel
 * that was loaded on the iteration which took the branch to return. */
u16 handle_drive_out_events(u32 event) {
    const Rec_word_8035250 *p = word_8035250;
    u16 r1;
    for (;;) {
        r1 = p->unk_00;
        if (r1 == 0xFF) break;
        if (event == r1) {
            set_event_flag_sub_803522E(p->unk_02);
        }
        p += 1;
    }
    return r1;
}

Next handleDriveOutEvents_803522E(void) {
    u16 r1 = handle_drive_out_events(R0);
    R1 = r1;
    SET_FLAGS_CMP(r1, 0xFF);
    RETURN_TO_CALLER();
}

/* ── ghostNaviCheck_8035274 ── */
/* ------------------------------------------------------------------ */
/* Local constants (not defined in the shared headers of this build)  */
/* ------------------------------------------------------------------ */

/* One-shot gate flag: once set, ghost Navi encounters are disabled.
 * movflag EVENT_1700 loads it as group 0x17 / index 0x00. */
#define EVENT_1700 0x1700

/* GameState field holding the current map group (ldrb r0,[r7,#4]). */
#define oGameState_MapGroup_ghostNaviCheck_8035274 4

/* ------------------------------------------------------------------ */
/* Register-form call helpers                                         */
/* ------------------------------------------------------------------ */

bool is_not_slip_running_and_not_in_cutscene(void);
/* generated wrapper: IsNotSlipRunningAndNotInCutscene calls its typed function is_not_slip_running_and_not_in_cutscene directly (C values, no guest registers) */
static inline u32 call_no_slip_or_cutscene_running(void) {
    bool result = is_not_slip_running_and_not_in_cutscene();
    return !(result == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline u32 call_immediate_flag_set(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline u32 call_event_flag_set_ghostNaviCheck_8035274(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

/* register form: calls checkCoordinateTrigger_8031a7a outside this file, which has no typed C interface yet */
static s32 check_coordinate_trigger(u32 coords) {
    R0 = coords;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (s32)R0;               /* coordinate trigger id the player stands on */
}

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_start_cutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* ------------------------------------------------------------------ */
/* Ghost Navi encounter check                                         */
/* ------------------------------------------------------------------ */

/* Table over the ghost Navi coordinate triggers (map groups 0xD0..0xD6),
 * one 6-byte entry per map: { trigger id, required flag, cleared flag },
 * terminated by a trigger id of 0. */
#define GHOST_NAVI_TABLE        A_word_80352DC
#define GHOST_NAVI_ENTRY_SIZE   6

/* Cutscene parameter words, 4 bytes per table entry above. */
#define GHOST_NAVI_PARAMS       byte_803530C
#define GHOST_NAVI_PARAM_SIZE   4

/* Shared cutscene script run for every ghost Navi encounter. */
#define GHOST_NAVI_SCRIPT       A_byte_80990B8

/* If the player stands on a ghost Navi coordinate trigger in a high map
 * group (>= 0x80), that ghost's encounter flag is set and its "already
 * beaten" flag is clear, start the ghost Navi cutscene for that map. */
void ghost_navi_check(Toolkit *toolkit) {
    /* Only act while the player has normal overworld control. */
    if (!call_no_slip_or_cutscene_running())
        return;
    /* One-shot gate: once this event flag is set, the check is disabled. */
    if (call_immediate_flag_set(EVENT_1700))
        return;

    GameState *game_state = toolkit->GameStatePtr;
    if ((u32)game_state->MapGroup < MAP_GROUP_REAL_WORLD_START)
        return;

    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    s32 trigger = check_coordinate_trigger((u32)(uintptr_t)player + 0x1C);
    if (trigger < 0xD0 || trigger > 0xEF)
        return;                   /* not on a ghost Navi trigger */

    for (u32 i = 0; ; i++) {
        Rec_word_80352DC *entry = G(Rec_word_80352DC, GHOST_NAVI_TABLE + i * GHOST_NAVI_ENTRY_SIZE);
        u16 id = entry->unk_00;
        if (id == 0)
            return;               /* end of table */
        if (id != (u16)trigger)
            continue;             /* different map's ghost */
        if (!call_event_flag_set_ghostNaviCheck_8035274(entry->unk_02))
            continue;             /* this ghost hasn't appeared yet */
        if (call_event_flag_set_ghostNaviCheck_8035274(entry->unk_04))
            continue;             /* this ghost was already deleted */

        call_start_cutscene(GHOST_NAVI_SCRIPT,
                       GHOST_NAVI_PARAMS[i]);
        return;
    }
}

/* ghostNaviCheck_8035274: no results in registers; r2/r4-r12 are left as
 * they arrived, and callers do not branch on the flags. */
Next ghostNaviCheck_8035274(void) {
    ghost_navi_check(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── initGameProgressBuffer_803532c ── */
/* Copy the 25-entry default game-progress table into gameProgressBuffer,
 * then reset the current game's progress byte to 0.
 * The table is read at 2-byte stride: only the first byte of each pair is used. */
static void init_game_progress_buffer(Toolkit *toolkit) {
    const Rec_byte_8037694 *src = byte_8037694;
    u8 *dst = gameProgressBuffer_20010f0;

    for (s32 i = 0; i < 0x19; i++) {
        *dst = src->unk_00;
        src += 1;
        dst += 1;
    }

    GameState *game_state = toolkit->GameStatePtr;
    game_state->GameProgress = 0;
}

/* initGameProgressBuffer_803532c: reads the toolkit pointer from r10.
 * No results; r4 and r7 are restored to their entry values by the original's pop. */
Next initGameProgressBuffer_803532c(void) {
    init_game_progress_buffer(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── loadGameProgressFromGameProgressBuffer_8035354 ── */
/* Copy one byte of game-progress data from the save buffer into the live GameState.
 * save_offset selects the byte within gameProgressBuffer. */
void copy_game_progress_byte(u32 save_offset) {
    u8 *src = &gameProgressBuffer_20010f0[save_offset];
    GameState *gameState = eToolkit.GameStatePtr;

    gameState->GameProgress = *src;
}

/* Load one byte of game-progress data from the save buffer into the live game state.
 * The callee-saved registers are never written, so they pass through unchanged. */
Next loadGameProgressFromGameProgressBuffer_8035354(void) {
    copy_game_progress_byte(R0);
    RETURN_TO_CALLER();
}

/* ── storeGameProgressToGameProgressBuffer_8035364 ── */
enum { NO_PROGRESS_TO_SAVE = 0xFF };

/* Archive the current progress and prevent it from being saved twice. */
void store_game_progress(u32 slot) {
    GameState *state = eToolkit.GameStatePtr;

    gameProgressBuffer_20010f0[slot] = state->GameProgress;
    state->GameProgress = NO_PROGRESS_TO_SAVE;
}

Next storeGameProgressToGameProgressBuffer_8035364(void) {
    store_game_progress(R0);
    RETURN_TO_CALLER();
}

/* ── map_rearmEvent28ByMapGroup_803537C ── */
/* Table of (map_group, event_flag) pairs used to auto-fire EVENT_28 when the player
 * enters a matching map. Terminated by an entry with map_group == 0. */
struct autoinc_entry { u16 map_group; u16 event_flag; };

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_clear_event_flag_immediate(u32 flag) {
    story_flag_clear_from_immediate(0, flag);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_test_event_flag_sub_803537C(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_set_event_flag_immediate(u32 flag) {
    story_flag_set_from_immediate(0, flag);
}

/* Scan the EVENT_28 auto-increment table: if the current map group has an entry whose
 * event flag is set, re-arm EVENT_28 (which we cleared first so this routine can also
 * be the trigger). tool is the value the caller had in r10 (toolkit pointer). */
void apply_autoinc_event_28(Toolkit *tool) {
    GameState *game_state = tool->GameStatePtr;
    u16 map_group = game_state->MapId;

    call_clear_event_flag_immediate(0x28);

    const struct autoinc_entry *tbl = (const struct autoinc_entry *)A_word_80353B8;
    for (;;) {
        if (tbl->map_group == 0)
            break;
        if (tbl->map_group == map_group && call_test_event_flag_sub_803537C(tbl->event_flag)) {
            call_set_event_flag_immediate(0x28);
            break;
        }
        tbl++;
    }
}

Next map_rearmEvent28ByMapGroup_803537C(void) {
    apply_autoinc_event_28(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── ow_loadEventGfxAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_ow_loadEventGfxAnims;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_ow_loadEventGfxAnims call_TestEventFlagFromImmediate_ow_loadEventGfxAnims(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_ow_loadEventGfxAnims){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_ow_loadEventGfxAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_ow_loadEventGfxAnims call_LoadGFXAnims_ow_loadEventGfxAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_ow_loadEventGfxAnims){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flag that gates the overworld event graphics (movflag EVENT_28: r0 = 0, r1 = 0x28). */
#define OW_EVENT_FLAG_28 0x28

/* Shared tail, also the entry at loc_80353EA: load the event GFX animation table.
 * The original leaves r0 = 0 on this path. */
static u32 load_event_gfx_anims(void) {
    call_LoadGFXAnims_ow_loadEventGfxAnims(A_off_80353FC);
    return 0;
}

/* Load the event GFX animations only when EVENT_28 is set. Returns 0 on both paths. */
u32 ow_load_event_gfx_anims_if_flagged(void) {
    /* TestEventFlagFromImmediate: Z clear when the flag is set */
    if (!call_TestEventFlagFromImmediate_ow_loadEventGfxAnims(0, OW_EVENT_FLAG_28).z)
        return load_event_gfx_anims();
    return 0;
}

/* ow_loadEventGfxAnims(r10, lr) -> r0 = 0 */
Next ow_loadEventGfxAnims(void) {
    R0 = ow_load_event_gfx_anims_if_flagged();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* loc_80353EA: entered at the second push, so the frame is pushed here and popped
 * on return. No frame exists beforehand, so the plain return is correct. */
Next loc_80353EA(void) {
    R0 = load_event_gfx_anims();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_loadBeastSpAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_sprite_loadBeastSpAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* sprite_loadBeastSpAnims: 08035408-08035424 THUMB, bn6f asm03_1_0.s:3241
 * Registers the two GFX animation scripts of the Beast-SP scenario sprites.
 * The callee's register results are left in place by the wrapper call; only
 * the 0 result is returned here. */
u32 load_beast_sp_anims(void) {
    /* NULL/negative-terminated list of GFX animation script pointers */
    call_LoadGFXAnims_sprite_loadBeastSpAnims(off_8035418);
    return 0;
}

/* sprite_loadBeastSpAnims(lr) -> r0 = 0 */
Next sprite_loadBeastSpAnims(void) {
    R0 = load_beast_sp_anims();
    RETURN_TO_CALLER();
}

/* ── battle_loadDeathAnims_8035424 ── */
/* Battle-effects bitmask bit that blocks the alternate death-animation load. */
enum { BATTLE_EFFECT_FLAG_BIT3 = 0x8 };

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_28_active(void) {
    EventFlagByte result = story_flag_test_from_immediate(0, 0x28);
    return !((result.value & result.mask) == 0);
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline s32 call_get_battle_effects_sub_8035424(void) {
    u32 result = get_battle_effects_GetBattleEffects(&eToolkit);
    return (s32)result;
}

u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_load_gfx_anims(u32 *gfx_anim_data) {
    load_gfx_anim_list(gfx_anim_data);
}

/* Load death-animation GFX scripts only when EVENT_28 is active
 * and no battle-effect flag bit 3 (value 8) is set. */
void gate_load_death_gfx_anims(void) {
    if (!call_event_28_active())
        return;
    if (call_get_battle_effects_sub_8035424() & BATTLE_EFFECT_FLAG_BIT3)
        return;
    call_load_gfx_anims(off_8035448);
}

Next battle_loadDeathAnims_8035424(void) {
    gate_load_death_gfx_anims();
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectListByIndex_8035450 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_SpawnObjectsFromList_result;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result call_SpawnObjectsFromList(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle-setup object spawner: r0 selects an entry of the pointer table at
 * off_8035464, and the SpawnObjectsFromList descriptor it points to is spawned
 * with r5 forwarded as its argument.
 *
 * Everything the caller sees afterwards is exactly what the original leaves
 * behind: the spawner's outputs (r1-r3, r8-r12, c/v) are left in the guest
 * registers by the generated wrapper's call, and r4-r7 plus the entry value of
 * r5 pass through unchanged, just as the original's push/pop of r4-r7 does. */

void spawn_selected_object_list(u32 list_index, u32 spawn_arg) {
    /* Pick the descriptor for this index out of the table and spawn it. */
    u32 descriptor = off_8035464[list_index];
    call_SpawnObjectsFromList(descriptor, spawn_arg);
}

/* battle_spawnObjectListByIndex_8035450(r0 = list index, r5 = spawn argument) -> r2 r3 r5 r7 r8 r9 r10 r11 r12 */
Next battle_spawnObjectListByIndex_8035450(void) {
    spawn_selected_object_list(R0, R5);
    RETURN_TO_CALLER();
}

/* ── testSetClearFlags_803553c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 savedState, savedObject, savedContext, savedData;
} call_clearSetFlags_80355a8_result;
u32 reset_story_event_flags(void);
/* generated wrapper: clearSetFlags_80355a8 calls its typed function reset_story_event_flags directly (C values, no guest registers) */
static inline void call_clearSetFlags_80355a8(void) {
    reset_story_event_flags();
}

typedef struct { bool z, n; } call_TestEventFlagFromImmediate_result_testSetClearFlags_803553c;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_testSetClearFlags_803553c call_TestEventFlagFromImmediate_testSetClearFlags_803553c(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_testSetClearFlags_803553c){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_testSetClearFlags_803553c(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct {
    u32 flagIndex, flagMask;
} call_ClearEventFlagFromImmediate_result_testSetClearFlags_803553c;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_testSetClearFlags_803553c call_ClearEventFlagFromImmediate_testSetClearFlags_803553c(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_testSetClearFlags_803553c){ R1, R3 };
}

/* Set the derived story flag when its source flag is set. */
static void set_derived_story_flag(u32 sourceFlag, u32 derivedFlag) {
    if (!call_TestEventFlagFromImmediate_testSetClearFlags_803553c(
            sourceFlag >> 8, sourceFlag & 0xFF).z) {
        call_SetEventFlagFromImmediate_testSetClearFlags_803553c(
            derivedFlag >> 8, derivedFlag & 0xFF);
    }
}

/* Rebuild the derived story flags, then clear the refresh trigger. */
static void synchronize_story_flags(void) {
    call_clearSetFlags_80355a8();

    set_derived_story_flag(EVENT_67B, EVENT_682);
    set_derived_story_flag(EVENT_856, EVENT_85F);
    set_derived_story_flag(EVENT_A44, EVENT_ABA);
    set_derived_story_flag(EVENT_C6D, EVENT_CDC);
    set_derived_story_flag(EVENT_CA7, EVENT_CE0);

    call_ClearEventFlagFromImmediate_testSetClearFlags_803553c(
        EVENT_120 >> 8, EVENT_120 & 0xFF);
}

Next testSetClearFlags_803553c(void) {
    synchronize_story_flags();
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── clearSetFlags_80355a8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_clearSetFlags_80355a8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r1, r3; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3 };
}

void clear_event_flag(u32 word, u32 bits) {
    call_ClearEventFlagFromImmediate_clearSetFlags_80355a8(word, bits);
}

void set_event_flag(u32 word, u32 bits) {
    call_SetEventFlagFromImmediate(word, bits);
}

/* Reset five story flags and set EVENT_120. */
u32 reset_story_event_flags(void) {
    clear_event_flag(EVENT_682 >> 8, EVENT_682 & 0xFF);
    clear_event_flag(EVENT_85F >> 8, EVENT_85F & 0xFF);
    clear_event_flag(EVENT_ABA >> 8, EVENT_ABA & 0xFF);
    clear_event_flag(EVENT_CDC >> 8, EVENT_CDC & 0xFF);
    clear_event_flag(EVENT_CE0 >> 8, EVENT_CE0 & 0xFF);

    set_event_flag(EVENT_120 >> 8, EVENT_120 & 0xFF);
    return 0;
}

Next clearSetFlags_80355a8(void) {
    R0 = reset_story_event_flags();
    RETURN_TO_CALLER();
}

/* ── getIndexed20ByteTableEntry_80355DE ── */
/* Size in bytes of one overworld object record in overworldObjectRecordTable_80984C8. */
enum {
    OVERWORLD_OBJECT_RECORD_SIZE = 0x14,
};

/* Result of the 20-byte table lookup: the entry address (r0), the table base (r1),
 * and the byte offset of the entry (r2). */
typedef struct {
    u32 entry_address;
    u32 table_base;
    u32 byte_offset;
} Indexed20ByteEntry;

/* Returns the address of entry `index` in the 20-byte-per-entry table at overworldObjectRecordTable_80984C8. */
static Indexed20ByteEntry get_indexed_20_byte_entry(u32 index) {
    Indexed20ByteEntry result;
    result.table_base = A_overworldObjectRecordTable_80984C8;
    result.byte_offset = index * OVERWORLD_OBJECT_RECORD_SIZE;
    result.entry_address = result.table_base + result.byte_offset;
    return result;
}

/* getIndexed20ByteTableEntry_80355DE(r0 = index) -> r0 = entry address, r1 = table base, r2 = byte offset */
Next getIndexed20ByteTableEntry_80355DE(void) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(R0);
    R0 = entry.entry_address;
    R1 = entry.table_base;
    R2 = entry.byte_offset;
    RETURN_TO_CALLER();
}

/* ── navi_updateRealWorldMapFlag_80355EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_navi_stats_byte(u32 flag, u32 field, u8 value);
/* generated wrapper: SetNaviStatsByte calls its typed function set_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetNaviStatsByte(u32 flag, u32 field, u32 value) {
    set_navi_stats_byte(flag, field, (u8)value);
}

/* Update the "real-world map" flag (byte 0x22) in Navi 0's stats.
 * Walks a packed u16 table of special map IDs terminated by 0xFFFF.
 * If the current map ID is found in the table, the flag is set to 1;
 * otherwise it is cleared to 0. */
static void update_navi_stats_real_world(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    u8 map_group_byte = game_state->MapGroup;
    u32 map_id = game_state->MapId;

    /* High-byte of MapGroup >= 0x80 means we are in a real-world map;
     * use the saved real-world map ID instead of the live halfword. */
    if (map_group_byte >= MAP_GROUP_REAL_WORLD_START)
        map_id = game_state->SavedRealWorldMapId;

    /* Scan the u16 table (entry size 2 bytes, sentinel 0xFFFF). */
    const Rec_word_803562C *entry = word_803562C;
    for (;;) {
        u8 low_byte = entry->unk_00_u8;
        if (low_byte == 0xFF) {
            /* Sentinel reached – no match found. */
            call_SetNaviStatsByte(0, 0x22, 0);
            return;
        }
        u32 table_value = entry->unk_00;
        if (table_value == map_id) {
            /* Map ID present in table – set the real-world flag. */
            call_SetNaviStatsByte(0, 0x22, 1);
            return;
        }
        entry += 1;
    }
}

/* navi_updateRealWorldMapFlag_80355EC(r10 = toolkit ptr) -> preserved r4-r7; clobbers r0-r3, lr, flags */
Next navi_updateRealWorldMapFlag_80355EC(void) {
    update_navi_stats_real_world(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── object_loadGfxAnimsIfEventFlagSet_8035640 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Table at byte_8035670: 4-byte entries of { u16 key, u16 event flag },
 * terminated by a zero key. Find the entry whose key matches the u16 at
 * offset 4 of the object's info block (object + 0x3C). If that entry's
 * event flag is set, load the GFX anims from off_8035688.
 * *comparedMapId gets the u16 last compared against a key (the original
 * leaves it in r1); it is not written if the table is empty. */
static void load_gfx_anims_for_object(Toolkit *object, u32 *comparedMapId) {
    GameState *info = object->GameStatePtr;
    const Rec_byte_8035670 *entry = byte_8035670;
    u16 key = entry->unk_00;

    while (key != 0) {
        *comparedMapId = info->MapId;
        if (key == info->MapId)
            break;
        entry += 1;
        key = entry->unk_00;
    }
    if (key == 0)
        return;

    /* TestEventFlag: Z clear when the flag is set */
    if (!call_TestEventFlag(entry->unk_02).z)
        call_LoadGFXAnims(off_8035688);
}

/* object_loadGfxAnimsIfEventFlagSet_8035640(r10 = object) -> r1 = last map id compared;
 * callees' results are left in registers by their wrappers */
Next object_loadGfxAnimsIfEventFlagSet_8035640(void) {
    load_gfx_anims_for_object(G(Toolkit, R10), &R1);
    RETURN_TO_CALLER();
}

/* ── applyLayerEffectToOWObject_8035694 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9, r10, r11, r12; } call_checkLayerPriority_80318b0_result;
/* register form: generated wrapper: checkLayerPriority_80318b0 has no typed C interface yet */
static inline call_checkLayerPriority_80318b0_result call_checkLayerPriority_80318b0(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkLayerPriority_80318b0);
    return (call_checkLayerPriority_80318b0_result){ R0, R8, R9, R10, R11, R12 };
}

/* Is the object inside this region's box? Bounds are inclusive and signed.
 * A region whose X bounds are equal covers any X and Y, so only Z is tested. */
static bool layer_region_contains(u32 object, u32 region) {
    s32 xLower = (s32)LD32(region + oStruct8034460_XLowerBound);
    s32 xUpper = (s32)LD32(region + oStruct8034460_XUpperBound);

    if (xLower != xUpper) {
        s32 x = (s32)LD32(object + oOWObjectCoords_XFull);
        if (x < xLower || x > xUpper)
            return false;

        s32 y = (s32)LD32(object + oOWObjectCoords_YFull);
        s32 yLower = (s32)LD32(region + oStruct8034460_YLowerBound);
        s32 yUpper = (s32)LD32(region + oStruct8034460_YUpperBound);
        if (y < yLower || y > yUpper)
            return false;
    }

    s32 z = (s32)LD32(object + oOWObjectCoords_ZFull);
    s32 zLower = (s32)LD32(region + oStruct8034460_ZLowerBound);
    s32 zUpper = (s32)LD32(region + oStruct8034460_ZUpperBound);
    return z >= zLower && z <= zUpper;
}

/* Find the layer effect for an overworld object: the first region of the current
 * map that contains it supplies the value. If none does, fall back to the
 * normal layer priority check. */
static u32 apply_layer_effect_to_ow_object(u32 object) {
    u32 gameState = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u32 mapId = LD16(gameState + oGameState_MapId);

    /* A negative map id terminates the region table. */
    for (u32 region = A_Struct8034460;
         (s32)LD32(region + oStruct8034460_MapId) >= 0;
         region += oStruct8034460_Size) {
        if (LD32(region + oStruct8034460_MapId) == mapId && layer_region_contains(object, region))
            return LD32(region + oStruct8034460_Unk_0c);
    }

    return call_checkLayerPriority_80318b0(object).r0;
}

/* applyLayerEffectToOWObject_8035694(r0 = object coords) -> r0 */
Next applyLayerEffectToOWObject_8035694(void) {
    R0 = apply_layer_effect_to_ow_object(R0);
    RETURN_TO_CALLER();
}

/* ── clearWorkBuffer_2000DC0_80356EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearWorkBuffer_2000DC0_80356EC(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size of the work buffer in bytes. */
enum { WORK_BUFFER_BYTES_clearWorkBuffer_2000DC0_80356EC = 0x100 };

/* Zero-fill the 256-byte work buffer at dword_2000DC0 (256 bytes = 0x100). */
static void clear_work_buffer(void) {
    call_ZeroFillByWord_clearWorkBuffer_2000DC0_80356EC(A_dword_2000DC0, WORK_BUFFER_BYTES_clearWorkBuffer_2000DC0_80356EC);
}

/* clearWorkBuffer_2000DC0_80356EC: no inputs or outputs beyond the preserved registers. */
Next clearWorkBuffer_2000DC0_80356EC(void) {
    clear_work_buffer();
    RETURN_TO_CALLER();
}

/* ── req_enqueue ── */
#define REQ_QUEUE_SLOTS 0x20   /* 32 request slots */
#define REQ_SLOT_SIZE   8      /* one slot: head word, then payload */
/* Byte offset of the payload word inside a slot. No bn6f struct describes this queue entry, so it is named locally. */
#define REQ_SLOT_PAYLOAD 4
/* Index of the payload word when a slot is viewed as an array of u32 words. */
#define REQ_SLOT_PAYLOAD_WORD (REQ_SLOT_PAYLOAD / sizeof(u32))

/* Store a request in the first free slot of the queue at dword_2000DC0.
 * Returns 0 if a slot was taken. Otherwise returns the head word of the last
 * slot checked, which is nonzero because the whole queue is full. */
static u32 enqueue_request(u32 payload, u32 head_word) {
    Rec_dword_2000DC0 *slot = dword_2000DC0;
    u32 last_head_word = 0;

    for (u32 i = 0; i < REQ_QUEUE_SLOTS; i++) {
        last_head_word = slot->unk_00;
        if (last_head_word == 0) {
            /* The slot's payload word is written before its head word, as in the original.
             * Viewing the slot as u32 words gives a typed access to the payload word. */
            u32 *slot_words = (u32 *)slot;
            slot_words[REQ_SLOT_PAYLOAD_WORD] = payload;
            slot->unk_00 = head_word;
            return 0;
        }
        slot += 1;
    }
    return last_head_word;
}

/* req_enqueue: the adapter passes the payload and head word, then writes the result to the result register.
 * The original's push/pop restores the saved registers, so the adapter leaves them alone. */
Next req_enqueue(void) {
    R3 = enqueue_request(R0, R1);
    RETURN_TO_CALLER();
}

/* ── clearActiveEntryById ── */
/* Clear the active-table entry whose id byte (offset 6) matches entry_id.
 * Each entry is 8 bytes: a 32-bit word at +0 (zero when unused), a 32-bit
 * word at +4, and the id byte at +6. Only the first match is cleared. */
#define ACTIVE_ENTRY_COUNT 0x20
#define ACTIVE_ENTRY_SIZE  8

static void clear_active_entry_by_id(u32 entry_id) {
    u32 entry = A_dword_2000DC0;

    for (u32 i = 0; i < ACTIVE_ENTRY_COUNT; i++, entry += ACTIVE_ENTRY_SIZE) {
        bool in_use = LD32(entry) != 0;
        if (!in_use)
            continue;
        if (LD8(entry + 6) != entry_id)
            continue;

        /* Free the entry and stop: only one entry is cleared. */
        ST32(entry + 4, 0);
        ST32(entry, 0);
        return;
    }
}

/* clearActiveEntryById(r0 = entry id) */
Next clearActiveEntryById(void) {
    clear_active_entry_by_id(R0);
    RETURN_TO_CALLER();
}

/* ── timer_tickCountdownTable_8035738 ── */
/* timer_tickCountdownTable_8035738: 08035738-08035756 THUMB, bn6f asm03_1_0.s:3610
 * Ticks down every active slot of the 32-entry countdown table once. The scan
 * stops early at the first slot whose countdown has already run out. */

#define TIMER_SLOT_SIZE       8     /* bytes per table slot */
#define TIMER_SLOT_COUNT      0x20  /* slots scanned per tick */
#define TIMER_SLOT_COUNTDOWN  0     /* s32: ticks remaining */
#define TIMER_SLOT_ACTIVE     4     /* nonzero while the slot is running */

/* Result of the tick: the value the original leaves in r3, and the two operands
 * of the last SUBS/CMP, which set the C and V flags the caller reads. */

TickResult tick_countdown_table(void) {
    u32 last_value = 0;
    Rec_dword_2000DC0 *slot = dword_2000DC0;

    for (u32 i = 0; i < TIMER_SLOT_COUNT; i++, slot += 1) {
        last_value = slot->unk_04;
        if (last_value == 0)
            continue;                     /* idle slot: nothing to count down */

        u32 countdown = slot->unk_00;
        last_value = countdown - 1;
        if ((s32)countdown < 1)           /* already expired: stop the whole scan, no store */
            return (TickResult){ last_value, countdown, 1 };

        slot->unk_00 = last_value;
    }

    /* Scan finished: the original's final cmp of the loop counter against 0x20 */
    return (TickResult){ last_value, TIMER_SLOT_COUNT, TIMER_SLOT_COUNT };
}

Next timer_tickCountdownTable_8035738(void) {
    TickResult result = tick_countdown_table();
    R3 = result.value;
    SET_FLAGS_CMP(result.flags_lhs, result.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── claimNextPendingRequest_8035756 ── */
/* Pending-request pool: 32 slots of 8 bytes at dword_2000DC0.
 * Each slot is two words: [slot + 0] is a busy marker, [slot + 4] is the request value. */
#define PENDING_SLOT_COUNT 0x20
#define PENDING_SLOT_SIZE  8

/* Claims the first slot holding a request, clearing it. Returns the request value,
 * or 0 if no slot has one. Empty slots get their marker word cleared as they are scanned. */
u32 claim_pending_request(void) {
    Rec_dword_2000DC0 *slot = dword_2000DC0;
    for (s32 i = 0; i < PENDING_SLOT_COUNT; i++) {
        u32 request = slot->unk_04;
        if (request == 0) {
            slot->unk_00 = 0;                      /* empty slot: clear its marker word */
        } else if (slot->unk_00 == 0) {
            u32 claimed = request;              /* request present and not marked busy: take it */
            slot->unk_04 = 0;
            slot->unk_00 = 0;
            return claimed;
        }
        /* request present but slot marked: leave it alone */
        slot += 1;
    }
    return 0;
}

/* claimNextPendingRequest_8035756: r0 = claimed request, or 0. Sets N/Z from r0. */
Next claimNextPendingRequest_8035756(void) {
    R0 = claim_pending_request();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── start_postFadeSceneJump ── */
/* After the screen fade: switch the main loop to the start-screen render path and point
 * the game state at map group 0, map 0, so that EnterMap runs from a fresh subsystem. */
void jump_to_post_fade_scene(void) {
    ST8(eToolkit.MainJumptableIndexPtr, 4);

    GameState *game_state = eToolkit.GameStatePtr;
    game_state->MapGroup = 0;
    game_state->MapNumber = 0;
    game_state->SubsystemIndex = 0;
    game_state->GameProgress = 0x65;
    game_state->MapSubArea = 0x62;
}

/* start_postFadeSceneJump: the toolkit is always A_eToolkit, so no argument is passed. */
Next start_postFadeSceneJump(void) {
    jump_to_post_fade_scene();
    RETURN_TO_CALLER();
}

/* ── ow_checkCoordInteractionAllowed_80357AE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool z, n; } call_sub_809CA40_result;
/* register form: generated wrapper: sub_809CA40 has no typed C interface yet */
static inline call_sub_809CA40_result call_sub_809CA40(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_809CA40);
    return (call_sub_809CA40_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex, &eToolkit).r0;
}

/* Interaction values that are never acted on: a zero-terminated list in ROM. */
static bool value_in_blocked_list(u8 value) {
    for (u32 entry = A_byte_80357F0; LD8(entry) != 0; entry++) {
        if (LD8(entry) == value)
            return true;
    }
    return false;
}

/* Returns 1 if the current coordinate interaction may proceed, else 0.
 * Values 0x30..0x33 also need sub_809CA40 to match and key item 0x2C to be held. */
u32 coord_interaction_allowed(Toolkit *toolkit) {
    u8 value = toolkit->GameStatePtr->CoordInteractionValue;

    if (value == 0)
        return 0;
    if (value_in_blocked_list(value))
        return 0;
    if (value < 0x30 || value > 0x33)
        return 1;
    if (!call_sub_809CA40(value).z)
        return 0;
    if (call_CheckKeyItem(0x2C) == 0)
        return 0;
    return 1;
}

/* ow_checkCoordInteractionAllowed_80357AE(r10 = toolkit) -> r0 0 or 1, flags set from r0 */
Next ow_checkCoordInteractionAllowed_80357AE(void) {
    R0 = coord_interaction_allowed(G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
