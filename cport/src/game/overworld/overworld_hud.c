/*
 * overworld/overworld_hud.c
 * The display in the overworld: PET icon, HP, map name, and the battle start overlay.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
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

CurPETNaviInfo read_cur_pet_navi(void);
NaviHp get_max_and_cur_hp(u32 which_navi);

void load_map_gfx(void);
/* generated wrapper: gfxTransfer_8033978 calls its typed function load_map_gfx directly (C values, no guest registers) */
static inline void call_gfxTransfer_8033978(void) {
    load_map_gfx();
}

/* Reset the S2011E30 status block, flag the per-area update, then run the
 * GFX transfer. Internet maps first cache an HP value of the current PET navi. */
void refresh_status_block(void) {
    call_ZeroFillByWord_triggerSomeUpdateForInternetOrRealWorld_8033948(A_eS2011E30, sizeof(eS2011E30));

    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;

    if (map_group < INTERNET_MAP_GROUP_START) {
        /* Real-world map: just flag the update. */
        eS2011E30.PETStateIndex = 1;
    } else {
        /* Internet map: cache the navi's HP, then flag the update.
         * The value kept is the one the HP lookup names cur_hp. */
        CurPETNaviInfo current = read_cur_pet_navi();
        NaviHp hp = get_max_and_cur_hp(current.navi);
        eS2011E30.CurPETNaviMaxHP = hp.cur_hp;
        eS2011E30.PETStateIndex = 1;
    }

    call_gfxTransfer_8033978();
}

/* 08033948: the toolkit is the global eToolkit.
 * The original's pop restores r4-r7, so put back the entry values. */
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
void queue_navi_gfx(u32 base_offset);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    MAP_SPRITE_TILES_VRAM = 0x6017200, /* VRAM destination of the map's sprite/font tiles */
    INTERNET_SPRITE_TILES_SIZE = 0x340,
    INTERNET_HP_DIGIT_TILES_SIZE = 0x20,
    REGULAR_SPRITE_FONT_TILES_SIZE = 0x100
};

/* Queue one graphics copy into the global GFX transfer queue
 * (8-word-aligned copy type). Used by sprite and tile upload helpers in other parts. */
void queue_gfx_transfer(const void *src, void *dest, u32 size) {
    queue_eight_word_transfer((u32)src, (u32)dest, size);
}

/* Transfer graphics into VRAM for the current map group.
 * Internet maps load a richer sprite/font set; regular maps load a smaller one
 * and then trigger a follow-up transfer.
 * queue_word receives what the transfer queue reports for the last copy queued here. */
void load_map_gfx_tiles(u32 *queue_word) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;

    if (map_group >= INTERNET_MAP_GROUP_START) {
        /* Internet map: load the sprites and a small extra block of HP digits. */
        queue_eight_word_transfer(A_sharedMapSpriteTiles_86C1F80, MAP_SPRITE_TILES_VRAM, INTERNET_SPRITE_TILES_SIZE);
        *queue_word =
            queue_eight_word_transfer(A_internetHpDigitTiles_86C1F20, A_byte_30016D0, INTERNET_HP_DIGIT_TILES_SIZE)
                .count_address_or_queue_word;
    } else {
        /* Regular map: load the standard sprite block, then run the follow-up transfer. */
        *queue_word = queue_eight_word_transfer(A_mapSpriteFontTiles_86C0D20, MAP_SPRITE_TILES_VRAM,
                                                REGULAR_SPRITE_FONT_TILES_SIZE)
                          .count_address_or_queue_word;
        queue_navi_gfx(0);
    }
}

void load_map_gfx(void) {
    u32 queue_word;

    load_map_gfx_tiles(&queue_word);
}

Next gfxTransfer_8033978(void) {
    load_map_gfx_tiles(&R3);
    RETURN_TO_CALLER();
}

/* ── dispatch_80339CC ── */
/*
 * PET menu scene dispatcher (singleton scene state eS2011E30).
 *
 * Each tick this runs the handler selected by the scene's state byte
 * (PETStateIndex). The real-world and internet variants of the scene have
 * separate handler tables; in the real world the CopyBot / PetNavi event flags
 * choose between the two table entries allocated per state (PetNavi active
 * picks the even entry, otherwise the odd one). If the PET menu data check
 * fails the scene does nothing this tick.
 */

PetMenuFlagTest test_pet_menu_flag(u32 mask);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void callback_noop(void);
u32 init_battle_start_overlay(Rec_apply_offset_and_tick_state_ptr *state_ptr);
void update_real_world_battle_object(Rec_apply_offset_and_tick_state_ptr *battle_object);
void run_start_anim_frame(S2011E30 *anim_state);
void battle_resetState(S2011E30 *work);
void step_battle_start_overlay(S2011E30 *overlay);
void queue_battle_intro_oam(S2011E30 *intro);
void noop_8033B08_typed(void);
hp_draw_regs draw_internet_hud(S2011E30 *self, u32 carriedValue);
hp_draw_regs update_in_internet(S2011E30 *self, u32 digit_draw_value);
hp_draw_regs update_overworld_hud(S2011E30 *hud, u32 incoming_ease_direction);
hp_draw_regs redraw_overworld_ui(S2011E30 *ui_state, u32 incoming_ease_dir);
hp_draw_regs draw_hud_overlays(S2011E30 *hudObject, u32 hpDigitsInput);
hp_draw_regs draw_overworld_hud(S2011E30 *hud, u32 digit_carry);

#define HANDLER_ENTRY_BYTES 4 /* each jump table entry is 4 bytes */
#define STATE_SLOT_BYTES    8 /* a scene state owns two adjacent entries */

#define PET_MENU_SKIP_SCENE_MASK 1    /* PET menu flag that suspends the scene */
#define PET_MENU_FLAG_BANK       0x17 /* event flag bank for CopyBot / PetNavi */
#define PET_MENU_FLAG_COPYBOT    0x29 /* EVENT_COPYBOT_ACTIVE */
#define PET_MENU_FLAG_PET_NAVI   0x1D /* EVENT_PET_NAVI_ACTIVE */

/* Byte offsets of the real-world handler table entries (entry * 4). */
enum {
    REAL_SLOT_NOOP = 0,             /* entry 0: state 0 */
    REAL_SLOT_START_OVERLAY = 4,    /* entry 1 */
    REAL_SLOT_UPDATE_A = 8,         /* entry 2 */
    REAL_SLOT_START_ANIM = 12,      /* entry 3 */
    REAL_SLOT_RESET = 16,           /* entry 4 */
    REAL_SLOT_STEP_OVERLAY = 20,    /* entry 5 */
    REAL_SLOT_INTRO_OAM = 24,       /* entry 6 */
    REAL_SLOT_UPDATE_B = 28,        /* entry 7 */
    REAL_SLOT_UPDATE_C = 32,        /* entry 8 */
    REAL_SLOT_START_OVERLAY_B = 36, /* entry 9 */
    REAL_SLOT_START_OVERLAY_C = 40  /* entry 10 */
};

/* Byte offsets of the internet handler table entries (entry * 4). */
enum {
    INTERNET_SLOT_NOOP = 0,           /* entry 0: state 0 */
    INTERNET_SLOT_OVERLAY = 4,        /* entry 1 */
    INTERNET_SLOT_UPDATE_A = 8,       /* entry 2 */
    INTERNET_SLOT_HUD = 12,           /* entry 3 */
    INTERNET_SLOT_REDRAW = 16,        /* entry 4 */
    INTERNET_SLOT_HUD_OVERLAYS = 20,  /* entry 5 */
    INTERNET_SLOT_OVERWORLD_HUD = 24, /* entry 6 */
    INTERNET_SLOT_UPDATE_B = 28,      /* entry 7 */
    INTERNET_SLOT_UPDATE_C = 32,      /* entry 8 */
    INTERNET_SLOT_OVERLAY_B = 36,     /* entry 9 */
    INTERNET_SLOT_OVERLAY_C = 40      /* entry 10 */
};

/* True when the given story event flag is set. */
static bool event_flag_set_dispatch_80339CC(u32 bank, u32 flag) {
    EventFlagByte eventFlag = story_flag_test_from_immediate(bank, flag);
    return (eventFlag.value & eventFlag.mask) != 0;
}

/* Run the real-world handler for the table byte offset `slot`
 * (JumpTable8033A1C entry slot / 4). */
static void run_real_world_handler(u32 slot, S2011E30 *self) {
    switch (slot) {
    case REAL_SLOT_NOOP:
        callback_noop();
        break;
    case REAL_SLOT_START_OVERLAY:
    case REAL_SLOT_START_OVERLAY_B:
    case REAL_SLOT_START_OVERLAY_C:
        init_battle_start_overlay((Rec_apply_offset_and_tick_state_ptr *)self);
        break;
    case REAL_SLOT_UPDATE_A:
    case REAL_SLOT_UPDATE_B:
    case REAL_SLOT_UPDATE_C:
        update_real_world_battle_object((Rec_apply_offset_and_tick_state_ptr *)self);
        break;
    case REAL_SLOT_START_ANIM:
        run_start_anim_frame(self);
        break;
    case REAL_SLOT_RESET:
        battle_resetState(self);
        break;
    case REAL_SLOT_STEP_OVERLAY:
        step_battle_start_overlay(self);
        break;
    case REAL_SLOT_INTRO_OAM:
        queue_battle_intro_oam(self);
        break;
    default: /* outside the table */
        break;
    }
}

/* Run the internet handler for the table byte offset `slot`
 * (JumpTableInternet8033A4C entry slot / 4). Returns what the HUD drawing
 * handler produced, or `hud` unchanged if no HUD was drawn. */
static hp_draw_regs run_internet_handler(u32 slot, S2011E30 *self, u32 easeDirection, hp_draw_regs hud) {
    switch (slot) {
    case INTERNET_SLOT_NOOP:
        noop_8033B08_typed();
        break;
    case INTERNET_SLOT_OVERLAY:
    case INTERNET_SLOT_OVERLAY_B:
    case INTERNET_SLOT_OVERLAY_C:
        hud = draw_internet_hud(self, easeDirection);
        break;
    case INTERNET_SLOT_UPDATE_A:
    case INTERNET_SLOT_UPDATE_B:
    case INTERNET_SLOT_UPDATE_C:
        hud = update_in_internet(self, easeDirection);
        break;
    case INTERNET_SLOT_HUD:
        hud = update_overworld_hud(self, easeDirection);
        break;
    case INTERNET_SLOT_REDRAW:
        hud = redraw_overworld_ui(self, easeDirection);
        break;
    case INTERNET_SLOT_HUD_OVERLAYS:
        hud = draw_hud_overlays(self, easeDirection);
        break;
    case INTERNET_SLOT_OVERWORLD_HUD:
        hud = draw_overworld_hud(self, easeDirection);
        break;
    default: /* outside the table */
        break;
    }
    return hud;
}

/* Advance the PET menu scene by one tick. `easeDirection` goes to the internet
 * HUD drawers; `hudValue` is the drawers' last output value, kept when nothing
 * draws the HUD this tick. */
hp_draw_regs run_pet_menu_scene(u32 easeDirection, u32 hudValue) {
    hp_draw_regs hud = {0, 0, 0, hudValue};

    if (test_pet_menu_flag(PET_MENU_SKIP_SCENE_MASK).result != 0) {
        return hud;
    }

    if (eToolkit.GameStatePtr->MapGroup >= INTERNET_MAP_GROUP_START) {
        /* Internet: the state byte indexes the internet table directly. */
        u32 internetSlot = eS2011E30.PETStateIndex * STATE_SLOT_BYTES;
        return run_internet_handler(internetSlot, &eS2011E30, easeDirection, hud);
    }

    /* Real world: each state owns two table entries; the CopyBot/PetNavi
     * event flags pick between them. State 0 always lands on entry 0 and
     * never consults the flags. */
    u32 state = eS2011E30.PETStateIndex;
    u32 slot;
    if (state == 0) {
        slot = REAL_SLOT_NOOP;
    } else if (event_flag_set_dispatch_80339CC(PET_MENU_FLAG_BANK, PET_MENU_FLAG_COPYBOT)) {
        slot = state * STATE_SLOT_BYTES - HANDLER_ENTRY_BYTES;
    } else if (event_flag_set_dispatch_80339CC(PET_MENU_FLAG_BANK, PET_MENU_FLAG_PET_NAVI)) {
        slot = state * STATE_SLOT_BYTES;
    } else {
        slot = state * STATE_SLOT_BYTES - HANDLER_ENTRY_BYTES; /* neither flag: odd entry */
    }

    run_real_world_handler(slot, &eS2011E30);
    return hud;
}

/* One tick of the PET menu scene for C callers, which supply no HUD input. */
void dispatch_pet_menu_scene(void) {
    run_pet_menu_scene(0, 0);
}

/* Entry point: runs one tick of the PET menu scene dispatcher. The caller's
 * saved values are handed back unchanged. */
Next dispatch_80339CC(void) {
    u32 callerR4 = R4, callerR5 = R5, callerR6 = R6, callerR7 = R7;
    R8 = run_pet_menu_scene(R6, R8).digit_printed;
    R4 = callerR4, R5 = callerR5, R6 = callerR6, R7 = callerR7;
    RETURN_TO_CALLER();
}

/* ── callback_noop_8033A7C ── */
/* callback_noop_8033A7C: 08033A7C-08033A80 THUMB, bn6f asm03_1_0.s:364
 * Empty callback. The original pushes LR and pops it straight back into PC,
 * so it does nothing except return to the caller. SP and memory are unchanged. */
void callback_noop(void) {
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
u32 init_battle_start_overlay(Rec_apply_offset_and_tick_state_ptr *state_ptr) {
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
static inline void call_sprite_queueOamByFrameIndex_8033B80_onUpdateInRealWorld_8033A96(
    u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr) {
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
void update_real_world_battle_object(Rec_apply_offset_and_tick_state_ptr *battle_object) {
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
void apply_offset_and_tick(u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr);
void draw_battle_start_overlay(u32 table_index);
void update_chip_slot_gfx(Rec_update_chip_slot_gfx_obj *obj);

enum { START_SPRITE_INDEX = 0, START_OVERLAY_INDEX = 0 };

/* battle_runStartAnimFrame (08033AB0): one tick of the battle start animation.
 * Queues the start sprite, draws the start overlay, then updates the chip slot
 * graphics. The sprite and the chip slot updates work on the same animation state. */
void run_start_anim_frame(S2011E30 *anim_state) {
    apply_offset_and_tick(START_SPRITE_INDEX, (Rec_apply_offset_and_tick_state_ptr *)anim_state);
    draw_battle_start_overlay(START_OVERLAY_INDEX);
    update_chip_slot_gfx((Rec_update_chip_slot_gfx_obj *)anim_state);
}

/* battle_runStartAnimFrame: r5 = animation state. */
Next battle_runStartAnimFrame(void) {
    run_start_anim_frame(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── battle_resetState_8033AC4 ── */
void apply_offset_and_tick(u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr);
void draw_battle_start_overlay(u32 table_index);
void update_chip_slot_gfx(Rec_update_chip_slot_gfx_obj *obj);
u32 queue_real_world_navi_icon_oam(void);

/* battle_resetState: queue the battle-start sprite, draw the battle-start
 * overlay, refresh the chip slot graphics and queue the Navi icon.
 * All steps that need the battle work area use the same one. */
void battle_resetState(S2011E30 *work) {
    /* Queue sprite frame 0. */
    apply_offset_and_tick(0, (Rec_apply_offset_and_tick_state_ptr *)work);

    /* Draw the battle-start overlay (frame 0). */
    draw_battle_start_overlay(0);

    /* Refresh the chip slot graphics using the work area. */
    update_chip_slot_gfx((Rec_update_chip_slot_gfx_obj *)work);

    /* Queue the real-world Navi icon OAM entry. */
    queue_real_world_navi_icon_oam();
}

Next battle_resetState_8033AC4(void) {
    battle_resetState(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepBattleStartOverlay ── */
void apply_offset_and_tick(u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr);
void draw_battle_start_overlay(u32 table_index);
void battle_animateIntroOverlayFrame(Rec_battle_animateIntroOverlayFrame_overlay *overlay);

/* Step the battle-start overlay once: queue its sprite entry, draw the overlay,
 * then advance the intro animation. */
void step_battle_start_overlay(S2011E30 *overlay) {
    enum { OVERLAY_SPRITE_INDEX = 1, OVERLAY_TABLE_INDEX = 0 };

    apply_offset_and_tick(OVERLAY_SPRITE_INDEX, (Rec_apply_offset_and_tick_state_ptr *)overlay);
    draw_battle_start_overlay(OVERLAY_TABLE_INDEX);
    battle_animateIntroOverlayFrame((Rec_battle_animateIntroOverlayFrame_overlay *)overlay);
}

/* battle_stepBattleStartOverlay: r5 -> (none); the callees leave their own flags and registers */
Next battle_stepBattleStartOverlay(void) {
    step_battle_start_overlay(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── battle_queueBattleIntroOam ── */
void apply_offset_and_tick(u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr);
void draw_battle_start_overlay(u32 table_index);
void battle_animateIntroOverlayFrame(Rec_battle_animateIntroOverlayFrame_overlay *overlay);
u32 queue_real_world_navi_icon_oam(void);

enum {
    INTRO_SPRITE_FRAME_INDEX = 1, /* frame index of the intro sprite's OAM entry */
};

/* Queue the battle-intro OAM entries: the intro sprite, the start overlay
 * (table entry 0), the intro overlay frame, and the real-world Navi icon.
 * The same intro state block serves the sprite and the overlay animation. */
void queue_battle_intro_oam(S2011E30 *intro) {
    apply_offset_and_tick(INTRO_SPRITE_FRAME_INDEX, (Rec_apply_offset_and_tick_state_ptr *)intro);
    draw_battle_start_overlay(0);
    battle_animateIntroOverlayFrame((Rec_battle_animateIntroOverlayFrame_overlay *)intro);
    queue_real_world_navi_icon_oam();
}

/* Thin adapter: passes the intro state block on; the other output registers are left by the callees. */
Next battle_queueBattleIntroOam(void) {
    queue_battle_intro_oam(G(S2011E30, R5));
    RETURN_TO_CALLER();
}

/* ── noop_8033B08 ── */
/* Do nothing: this is an empty stub called for its side-effect-free placeholder role. */

void noop_8033B08_typed(void) {
    /* The original simply pushes lr and returns immediately. */
}

Next noop_8033B08(void) {
    noop_8033B08_typed();
    RETURN_TO_CALLER();
}

/* ── ow_drawInternetHud ── */
void draw_battle_start_overlay(u32 table_index);
/* generated wrapper: battle_drawBattleStartOverlay_8033F80 calls its typed function draw_battle_start_overlay directly (C values, no guest registers) */
static inline void call_battle_drawBattleStartOverlay_8033F80_ow_drawInternetHud(u32 table_index) {
    draw_battle_start_overlay(table_index);
}

hp_draw_regs draw_hp_digits(S2011E30 *entryObj, u32 r6In);
void render_map_name(void);

/* Draws the internet-mode HUD: the PET navi's HP digits, the battle-start
 * overlay (table entry 1), then the map name. Returns what the HP digit drawing
 * leaves behind for the caller. */
hp_draw_regs draw_internet_hud(S2011E30 *self, u32 carriedValue) {
    hp_draw_regs hpDigits = draw_hp_digits(self, carriedValue);
    call_battle_drawBattleStartOverlay_8033F80_ow_drawInternetHud(1);
    render_map_name();
    return hpDigits;
}

/* ow_drawInternetHud(r5 = self, lr = return address) */
Next ow_drawInternetHud(void) {
    u32 object = R5;
    hp_draw_regs hpDigits = draw_internet_hud(G(S2011E30, R5), R6);
    R5 = object;
    R8 = hpDigits.digit_printed;
    RETURN_TO_CALLER();
}

/* ── onUpdateInInternet_8033B1E ── */
void draw_battle_start_overlay(u32 table_index);
hp_draw_regs draw_hp_digits(S2011E30 *entryObj, u32 r6In);
void render_map_name(void);

/* Per-frame update while browsing the Internet: draw the navi's HP digits, draw the
 * battle-start overlay (table index 1), then draw the current map's name banner.
 * Returns what the HP digit drawing leaves behind. */
hp_draw_regs update_in_internet(S2011E30 *self, u32 digit_draw_value) {
    hp_draw_regs digits = draw_hp_digits(self, digit_draw_value);

    draw_battle_start_overlay(1);
    render_map_name();
    return digits;
}

/* onUpdateInInternet_8033B1E: (r5 = self) -> r8, r10, r11, r12 */
Next onUpdateInInternet_8033B1E(void) {
    u32 entry_self = R5;
    hp_draw_regs digits = update_in_internet(G(S2011E30, R5), R6);
    R5 = entry_self;
    R8 = digits.digit_printed;
    RETURN_TO_CALLER();
}

/* ── internet_updateOverworldHud ── */
hp_draw_regs draw_hp_digits(S2011E30 *entryObj, u32 incomingEaseDir);
u32 draw_overlay_on_layer(u32 table_index, u32 previous_layer);
TimerTickResult_internet_tickAlertSoundTimer tick_alert_sound_timer(u32 sound_param, S2011E30 *ui_state);
void render_map_name(void);

enum {
    BATTLE_START_OVERLAY_INDEX_internet_updateOverworldHud = 1,
    NO_PREVIOUS_LAYER = 0,
};

/* Refresh the overworld HUD: HP digits, battle-start overlay, alert sound timer, map name.
 * Returns what the HP digit drawing leaves behind for the caller. */
hp_draw_regs update_overworld_hud(S2011E30 *hud, u32 incoming_ease_direction) {
    hp_draw_regs hp_draw = draw_hp_digits(hud, incoming_ease_direction);

    /* The overlay's layer is handed on to the alert sound timer. */
    u32 overlay_layer =
        draw_overlay_on_layer(BATTLE_START_OVERLAY_INDEX_internet_updateOverworldHud, NO_PREVIOUS_LAYER);
    tick_alert_sound_timer(overlay_layer, hud);

    render_map_name();
    return hp_draw;
}

/* internet_updateOverworldHud(r5 = HUD state) -> r8 as the HP digit drawing leaves it */
Next internet_updateOverworldHud(void) {
    u32 hud_address = R5;
    hp_draw_regs out = update_overworld_hud(G(S2011E30, R5), R6);
    R5 = hud_address;
    R8 = out.digit_printed;
    RETURN_TO_CALLER();
}

/* ── internet_redrawOverworldUi ── */
hp_draw_regs draw_hp_digits(S2011E30 *entryObj, u32 incomingEaseDir);
u32 draw_overlay_on_layer(u32 table_index, u32 previous_layer);
TimerTickResult_internet_tickAlertSoundTimer tick_alert_sound_timer(u32 layer, S2011E30 *ui_state);
void render_map_name(void);

enum {
    BATTLE_START_OVERLAY_ENTRY = 1, /* table entry this HUD asks the overlay drawer for */
    HUD_OAM_LAYER = 1               /* sprite layer the HP digit drawing leaves selected */
};

/* Redraw the overworld UI: HP digits, battle-start overlay, alert sound timer,
 * then the map name. Returns what the HP digit drawer leaves for the caller. */
hp_draw_regs redraw_overworld_ui(S2011E30 *ui_state, u32 incoming_ease_dir) {
    hp_draw_regs hp_digits = draw_hp_digits(ui_state, incoming_ease_dir);

    /* The overlay starts from the HP digits' layer; its layer result is handed on to the alert timer. */
    u32 overlay_layer = draw_overlay_on_layer(BATTLE_START_OVERLAY_ENTRY, HUD_OAM_LAYER);
    tick_alert_sound_timer(overlay_layer, ui_state);

    /* Map name draws last. */
    render_map_name();

    return hp_digits;
}

/* internet_redrawOverworldUi: UI state and HP easing direction from the caller. */
Next internet_redrawOverworldUi(void) {
    u32 ui_state_address = R5;
    hp_draw_regs hp_digits = redraw_overworld_ui(G(S2011E30, R5), R6);
    R5 = ui_state_address;
    R8 = hp_digits.digit_printed;
    RETURN_TO_CALLER();
}

/* ── ow_drawHudOverlays ── */
void draw_battle_start_overlay(u32 table_index);
/* generated wrapper: battle_drawBattleStartOverlay_8033F80 calls its typed function draw_battle_start_overlay directly (C values, no guest registers) */
static inline void call_battle_drawBattleStartOverlay_8033F80_ow_drawHudOverlays(u32 table_index) {
    draw_battle_start_overlay(table_index);
}

hp_draw_regs draw_hp_digits(S2011E30 *entryObj, u32 r6In);
void render_map_name(void);

/* Draw the overworld HUD overlays: the PET navi's HP digits, the battle-start
 * overlay, then the current map's name banner. Returns what the HP digit
 * drawing leaves behind for the caller. */
hp_draw_regs draw_hud_overlays(S2011E30 *hudObject, u32 hpDigitsInput) {
    hp_draw_regs hpDigits = draw_hp_digits(hudObject, hpDigitsInput);
    call_battle_drawBattleStartOverlay_8033F80_ow_drawHudOverlays(1);
    render_map_name();
    return hpDigits;
}

/* ow_drawHudOverlays: r5 = HUD object, which is left as it was on entry. */
Next ow_drawHudOverlays(void) {
    u32 object = R5;
    hp_draw_regs out = draw_hud_overlays(G(S2011E30, object), R6);
    R5 = object;
    R8 = out.digit_printed;
    RETURN_TO_CALLER();
}

/* ── ow_drawOverworldHud ── */
hp_draw_regs draw_hp_digits(S2011E30 *entryObj, u32 r6In);
void render_map_name(void);

void draw_battle_start_overlay(u32 table_index);
/* generated wrapper: battle_drawBattleStartOverlay_8033F80 calls its typed function draw_battle_start_overlay directly (C values, no guest registers) */
static inline void call_battle_drawBattleStartOverlay_8033F80_ow_drawOverworldHud(u32 table_index) {
    draw_battle_start_overlay(table_index);
}

/* Draw the overworld HUD: the PET navi's HP digits, then the battle-start overlay, then the map name.
 * hud is the HUD state the HP digit drawer works on; digit_carry is a value that drawer takes in and
 * hands back together with its other results, which are returned to the caller of this function. */
hp_draw_regs draw_overworld_hud(S2011E30 *hud, u32 digit_carry) {
    enum { BATTLE_START_OVERLAY_INDEX = 1 };

    hp_draw_regs digits = draw_hp_digits(hud, digit_carry);
    call_battle_drawBattleStartOverlay_8033F80_ow_drawOverworldHud(BATTLE_START_OVERLAY_INDEX);
    render_map_name();
    return digits;
}

/* ow_drawOverworldHud: keeps the HUD state pointer and passes on one value the HP digit drawer leaves;
 * the other callees set their own registers and flags. */
Next ow_drawOverworldHud(void) {
    u32 hud_address = R5;
    hp_draw_regs out = draw_overworld_hud(G(S2011E30, R5), R6);
    R5 = hud_address;
    R8 = out.digit_printed;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamByFrameIndex_8033B80 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sub_802FE28_sub_8033B80(u32 a1, u16 a2, int a3, int a4) {
    queue_sprite_oam_entry(a1, a2, a3, a4);
}

enum {
    ANIM_CYCLE_FRAMES = 0x18,        /* length of one row of the X offset table */
    SPRITE_BASE_ATTR01 = 0x80028003, /* OAM attributes 0 and 1 before the X offset is added */
    SPRITE_ATTR2 = 0xC790            /* OAM attribute 2: tile and palette */
};

/* Queue the sprite for this frame of its cycle: the table row chosen by `index`
 * gives the X offset for the current frame, which is added into attribute 1
 * (the upper halfword of attr01). Then advance the frame counter, wrapping at
 * the end of the cycle. */
void apply_offset_and_tick(u32 index, Rec_apply_offset_and_tick_state_ptr *state_ptr) {
    u32 anim_frame = state_ptr->unk_05;
    u32 x_offset = byte_8033BB8[anim_frame + index * ANIM_CYCLE_FRAMES];
    u32 attr01 = SPRITE_BASE_ATTR01 + (x_offset << 16);
    u32 next_frame = anim_frame + 1;

    call_sub_802FE28_sub_8033B80(attr01, SPRITE_ATTR2, 1, 0);

    if (next_frame >= ANIM_CYCLE_FRAMES) {
        next_frame = 0;
    }
    state_ptr->unk_05 = next_frame;
}

Next sprite_queueOamByFrameIndex_8033B80(void) {
    apply_offset_and_tick(R0, G(Rec_apply_offset_and_tick_state_ptr, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_queueRealWorldNaviIconOAM_8033BE8 ── */
CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 read_event_byte_200AD04(void);
GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Upload the current PET navi's icon graphics to VRAM and queue its OAM entry. While the story flag is
 * clear and the event byte is non-zero, the fallback icon is shown instead. */
enum {
    NAVI_ICON_KEEP_CURRENT_FLAG = 0x163, /* story flag that turns the fallback icon off */
    NAVI_ICON_FALLBACK_INDEX = 0xC,
    NAVI_ICON_VRAM_DEST = 0x6017380,
    NAVI_ICON_TILE_BYTES = 0x80,
    NAVI_ICON_GFX_COPY_TYPE = 3, /* word-aligned GFX copy */
    NAVI_ICON_OAM_ATTR = 0x40120006,
    NAVI_ICON_OAM_ATTR2 = 0xC79C,
    NAVI_ICON_OAM_LAYER = 1,
    NAVI_ICON_OAM_ORDER = 0
};

u32 queue_real_world_navi_icon_oam(void) {
    u32 icon_index = read_cur_pet_navi().navi;

    /* The fallback check runs only while the flag is clear. */
    EventFlagByte flag =
        story_flag_test_from_immediate(NAVI_ICON_KEEP_CURRENT_FLAG >> 8, NAVI_ICON_KEEP_CURRENT_FLAG & 0xFF);
    bool event_flag_set = (flag.value & flag.mask) != 0;
    if (!event_flag_set && read_event_byte_200AD04() != 0) {
        icon_index = NAVI_ICON_FALLBACK_INDEX;
    }

    /* Table entries are one word each, so the offset is index * 4. */
    u32 table_offset = icon_index << 2;
    u32 icon_gfx = off_8033C24[table_offset / sizeof(*off_8033C24)];
    queue_gfx_transfer_QueueWordAlignedGFXTransfer(icon_gfx, NAVI_ICON_VRAM_DEST, NAVI_ICON_TILE_BYTES,
                                                   NAVI_ICON_GFX_COPY_TYPE);

    queue_sprite_oam_entry(NAVI_ICON_OAM_ATTR, NAVI_ICON_OAM_ATTR2, NAVI_ICON_OAM_LAYER, NAVI_ICON_OAM_ORDER);
    return table_offset;
}

/* 08033BE8: battleObject_queueRealWorldNaviIconOAM_8033BE8 */
Next battleObject_queueRealWorldNaviIconOAM_8033BE8(void) {
    queue_real_world_navi_icon_oam();
    /* The last OAM entry's arguments stay behind for the caller. */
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

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_updateChipSlotGfx_8033C68(u32 attr01, u32 attr2, u32 layer,
                                                                                    u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_updateChipSlotGfx_8033C68(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Chip slot tiles in OBJ VRAM, rewritten with the current animation frame */
#define CHIP_SLOT_VRAM      0x6017400
#define CHIP_SLOT_GFX_BYTES 0x100
/* OAM attributes of the two sprites that draw those tiles: the lower one is flipped vertically */
#define CHIP_SLOT_TOP_ATTR01    0x801740FD
#define CHIP_SLOT_BOTTOM_ATTR01 0xA017400D
#define CHIP_SLOT_ATTR2         0xC7A0

enum { CHIP_SLOT_ANIM_FRAMES = 0x12, CHIP_SLOT_SPIN_SOUND = 0x9A, CHIP_SLOT_SOUND_PERIOD = 0x60 };

/* Chip slot animation step. obj+6 is the animation frame, wrapping to 0 after the last one.
 * obj+7 is a countdown; when it runs out, the slot plays its spin sound and the countdown restarts. */
void update_chip_slot_gfx(Rec_update_chip_slot_gfx_obj *obj) {
    u32 frame = obj->unk_06;
    u32 src = off_8033D2C[frame];
    call_QueueWordAlignedGFXTransfer_updateChipSlotGfx_8033C68(src, CHIP_SLOT_VRAM, CHIP_SLOT_GFX_BYTES);

    frame = obj->unk_06;
    call_gfxTransfer_8033DA0(byte_8033CC4[frame]);

    /* Advance to the next frame. */
    frame = obj->unk_06 + 1;
    if (frame >= CHIP_SLOT_ANIM_FRAMES) {
        frame = 0;
    }
    obj->unk_06 = frame;

    call_sprite_queueOamEntryThunk_802FE28_updateChipSlotGfx_8033C68(CHIP_SLOT_TOP_ATTR01, CHIP_SLOT_ATTR2, 1, 0);
    call_sprite_queueOamEntryThunk_802FE28_updateChipSlotGfx_8033C68(CHIP_SLOT_BOTTOM_ATTR01, CHIP_SLOT_ATTR2, 1, 0);

    /* Tick the countdown. At zero or below, play the sound (sound parameter 1) and restart it. */
    s32 timer = obj->unk_07 - 1;
    if (timer > 0) {
        obj->unk_07 = timer;
    } else {
        call_PlaySoundEffect_updateChipSlotGfx_8033C68(CHIP_SLOT_SPIN_SOUND, 1);
        obj->unk_07 = CHIP_SLOT_SOUND_PERIOD;
    }
}

Next updateChipSlotGfx_8033C68(void) {
    update_chip_slot_gfx(G(Rec_update_chip_slot_gfx_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_animateIntroOverlayFrame_8033CF0 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Intro overlay: pick this frame's graphics block, copy it to VRAM, then advance
 * the frame counter (wrapping back to 0 after 18 frames) and queue two sprite entries. */
#define INTRO_OVERLAY_FRAME_COUNT   0x12
#define INTRO_OVERLAY_VRAM_DEST     0x6017400
#define INTRO_OVERLAY_COPY_SIZE     0x100
#define INTRO_OVERLAY_TOP_ATTR01    0x801740FD
#define INTRO_OVERLAY_BOTTOM_ATTR01 0xA017400D /* lower half, vertically flipped */
#define INTRO_OVERLAY_ATTR2         0xC7A0
#define INTRO_OVERLAY_OAM_LAYER     1
#define INTRO_OVERLAY_OAM_ORDER     0

void battle_animateIntroOverlayFrame(Rec_battle_animateIntroOverlayFrame_overlay *overlay) {
    /* Look up this frame's source graphics from the per-frame pointer table. */
    u32 frame_gfx = off_8033D2C[overlay->unk_06];
    queue_eight_word_transfer(frame_gfx, INTRO_OVERLAY_VRAM_DEST, INTRO_OVERLAY_COPY_SIZE);

    /* Advance the frame counter, wrapping to 0 at the end of the animation.
     * The counter is re-read after the copy, as the original does. */
    u32 next_frame = overlay->unk_06 + 1;
    if (next_frame >= INTRO_OVERLAY_FRAME_COUNT) {
        next_frame = 0;
    }
    overlay->unk_06 = next_frame;

    /* Queue the two intro sprite entries. */
    queue_sprite_oam_entry(INTRO_OVERLAY_TOP_ATTR01, INTRO_OVERLAY_ATTR2, INTRO_OVERLAY_OAM_LAYER,
                           INTRO_OVERLAY_OAM_ORDER);
    queue_sprite_oam_entry(INTRO_OVERLAY_BOTTOM_ATTR01, INTRO_OVERLAY_ATTR2, INTRO_OVERLAY_OAM_LAYER,
                           INTRO_OVERLAY_OAM_ORDER);
}

/* battle_animateIntroOverlayFrame_8033CF0(r5 = overlay) */
Next battle_animateIntroOverlayFrame_8033CF0(void) {
    battle_animateIntroOverlayFrame(G(Rec_battle_animateIntroOverlayFrame_overlay, R5));
    /* the original ends with the arguments of the last sprite entry still loaded */
    RETURN_TO_CALLER();
}

/* ── internet_tickAlertSoundTimer ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Alert sound countdown in the Internet-overworld UI state. The counter goes down
 * once per tick. When it would reach zero, play the alert sound and reload it. */
enum { ALERT_SOUND_ID = 0x9A, ALERT_SOUND_RELOAD_TICKS = 0x60 };

/* The sound parameter and the UI state are handed back to the caller unchanged. */
TimerTickResult_internet_tickAlertSoundTimer tick_alert_sound_timer(u32 sound_param, S2011E30 *ui_state) {
    u32 ticks_left = ui_state->AlertSoundTimer;

    if (ticks_left > 1) {
        ui_state->AlertSoundTimer = ticks_left - 1;
    } else {
        play_sound_effect(ALERT_SOUND_ID, sound_param);
        ui_state->AlertSoundTimer = ALERT_SOUND_RELOAD_TICKS;
    }

    return (TimerTickResult_internet_tickAlertSoundTimer){sound_param, ui_state};
}

/* internet_tickAlertSoundTimer(r2, r5) -> r2 r5 */
Next internet_tickAlertSoundTimer(void) {
    TimerTickResult_internet_tickAlertSoundTimer t = tick_alert_sound_timer(R2, G(S2011E30, R5));
    R2 = t.r2;
    R5 = (u32)(uintptr_t)t.r5;
    RETURN_TO_CALLER();
}

/* ── gfxTransfer_8033DA0 ── */
CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 read_event_byte_200AD04(void);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    EVENT_163_GROUP = 1,
    EVENT_163_ID = 0x63,
    NAVI_FALLBACK_SLOT = 0xC, /* tileset table entry used in place of the PET navi's own */
    GFX_TRANSFER_SIZE = 0x20, /* bytes in one tile */
};

/* Use the fallback tileset when the story flag is clear and the state byte is nonzero. */
static u32 pick_source_slot(void) {
    u32 slot = read_cur_pet_navi().navi;
    EventFlagByte event = story_flag_test_from_immediate(EVENT_163_GROUP, EVENT_163_ID);

    if ((event.value & event.mask) == 0 && read_event_byte_200AD04() != 0) {
        slot = NAVI_FALLBACK_SLOT;
    }

    return slot;
}

/* Queue the PET navi's tile and return the transfer queue's result. */
static GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_navi_tile(u32 base_offset) {
    u32 slot = pick_source_slot();
    u32 source = off_8033DD4[slot] + base_offset;

    return queue_eight_word_transfer(source, A_byte_30016D0, GFX_TRANSFER_SIZE);
}

/* Queue one PET Navi tile for the VRAM staging area. */
void queue_navi_gfx(u32 base_offset) {
    queue_navi_tile(base_offset);
}

Next gfxTransfer_8033DA0(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued = queue_navi_tile(R0);
    R2 = GFX_TRANSFER_SIZE;
    R3 = queued.count_address_or_queue_word;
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

NaviHp get_max_and_cur_hp(u32 which_navi);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* internet_drawHpDigits_8033E0C (08033E0C): ease the displayed HP toward the navi's real HP (unless
 * EVENT_1732 is set), then draw the HP value as four digit sprites. */

#define EVENT_1732_ARG0       0x17u /* high byte of the EVENT_1732 flag */
#define EVENT_1732_ARG1       0x32u /* low byte of the EVENT_1732 flag */
#define HP_EASE_STEP          4     /* displayed HP moves 4 points per frame */
#define HP_DIR_STEADY         0u
#define HP_DIR_FALLING        1u
#define HP_DIR_RISING         2u
#define HP_ROW_BYTES          0x20u /* one tile row of the HP graphics */
#define HP_DIGIT_COUNT        4
#define BCD_DIGIT_BITS        4
#define BCD_DIGIT_MASK        0xFu
#define TOP_DIGIT_SHIFT       ((HP_DIGIT_COUNT - 1) * BCD_DIGIT_BITS)
#define FIRST_DIGIT_X         8
#define DIGIT_SPACING_X       8
#define HP_BLANK_TILE         0xBu /* hides leading zeros */
#define TILES_PER_DIGIT       2
#define DIGIT_ATTR01          0x8000u /* OAM attributes of a digit, before its x position */
#define DIGIT_TILE_BASE       0xC792u
#define HP_LABEL_TILE         0xC790u
#define HP_LABEL_LEFT_ATTR01  0x8000u
#define HP_LABEL_RIGHT_ATTR01 0x10288000u
#define HP_SPRITE_LAYER       1

hp_draw_regs draw_hp_digits(S2011E30 *entryObj, u32 incomingEaseDir) {
    u32 easeDirOut = incomingEaseDir; /* only changes when the ease block runs */

    if (call_TestEventFlagFromImmediate_internet_drawHpDigits_8033E0C(EVENT_1732_ARG0, EVENT_1732_ARG1)) {
        /* Event flag clear: move the displayed HP one step toward the real HP. */
        u32 navi = call_GetCurPETNavi_internet_drawHpDigits_8033E0C();
        NaviHp hp = get_max_and_cur_hp(navi);

        u32 easeDir = HP_DIR_STEADY;
        s32 target = hp.cur_hp;
        s32 shown = entryObj->CurPETNaviMaxHP;
        s32 newShown = shown;
        if (target < shown) {
            easeDir = HP_DIR_FALLING;
            newShown = shown - HP_EASE_STEP;
            if (newShown < target) {
                newShown = target;
            }
        } else if (target > shown) {
            easeDir = HP_DIR_RISING;
            newShown = shown + HP_EASE_STEP;
            if (newShown > target) {
                newShown = target;
            }
        }
        entryObj->CurPETNaviMaxHP = newShown;
        easeDirOut = easeDir;

        /* Pick which HP-graphics row to upload. */
        navi = call_GetCurPETNavi_internet_drawHpDigits_8033E0C();
        hp = get_max_and_cur_hp(navi);

        u32 rowOffset;
        if (easeDir != HP_DIR_STEADY) {
            rowOffset = easeDir << 5; /* falling: second row, rising: third row */
        } else {
            rowOffset = ((s32)hp.cur_hp <= (s32)(hp.max_hp >> 2)) ? HP_ROW_BYTES : 0; /* low HP row */
        }
        copy_by_eight_words_CopyByEightWords(A_internetHpDigitTiles_86C1F20 + rowOffset, A_byte_30016D0, HP_ROW_BYTES,
                                             0);
    }

    /* Draw the HP value as four digits, most significant first. */
    u32 bcd = bcd_convert_memory_bcdConvert(entryObj->CurPETNaviMaxHP, 0, 0).packed_digits;
    u32 printedNonZero = 0;
    for (u32 i = 0; i < HP_DIGIT_COUNT; i++) {
        u32 shift = TOP_DIGIT_SHIFT - BCD_DIGIT_BITS * i;
        u32 x = FIRST_DIGIT_X + DIGIT_SPACING_X * i;
        u32 digit = (bcd >> shift) & BCD_DIGIT_MASK;
        u32 tile = digit;

        if (digit != 0) {
            printedNonZero = 1;
        } else if (!printedNonZero && shift != 0) {
            tile = HP_BLANK_TILE; /* leading zero: blank it, but always keep the ones digit */
        }

        queue_sprite_oam_entry((x << 16) | DIGIT_ATTR01, DIGIT_TILE_BASE + tile * TILES_PER_DIGIT, HP_SPRITE_LAYER, 0);
    }

    /* Two fixed HP label sprites. */
    queue_sprite_oam_entry(HP_LABEL_LEFT_ATTR01, HP_LABEL_TILE, HP_SPRITE_LAYER, 0);
    queue_sprite_oam_entry(HP_LABEL_RIGHT_ATTR01, HP_LABEL_TILE, HP_SPRITE_LAYER, 0);

    /* In order: the HP display object, the ease direction, the final value of the digit
     * shift counter, and whether a non-zero digit was printed. */
    return (hp_draw_regs){
        (uintptr_t)entryObj,
        easeDirOut,
        -BCD_DIGIT_BITS,
        printedNonZero,
    };
}

Next internet_drawHpDigits_8033E0C(void) {
    hp_draw_regs out = draw_hp_digits(G(S2011E30, R5), R6);
    R2 = HP_SPRITE_LAYER; /* left over from the last sprite call */
    R5 = out.hud_object;
    R6 = out.ease_direction;
    R7 = out.last_digit_shift;
    R8 = out.digit_printed;
    RETURN_TO_CALLER();
}

/* ── RenderMapName_8033EE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_RenderMapName_8033EE8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline u32 call_IsCutsceneScriptNonNull(void) {
    return cutscene_script_position();
}

u32 current_map_bgm(void);

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline u32 call_renderTextGfx_8045F8C(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width,
                                             u32 lines, u32 glyph_tiles, u32 palette_offset) {
    return render_text_entry(text_base, entry_index, work_buffer, vram_dest, width, lines, glyph_tiles, palette_offset)
        .glyph_count;
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_CopyByEightWords(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr,
                                            u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, tile_ids_addr, width, height);
}

enum {
    SHOW_NAME_IN_CUTSCENE_FLAG_HIGH = 0x17, /* event flag 0x1731, high byte */
    SHOW_NAME_IN_CUTSCENE_FLAG_LOW = 0x31,  /* event flag 0x1731, low byte */
    MAP_NAME_TEXT_WIDTH = 0xB,              /* width passed to the text renderer */
    MAP_NAME_TEXT_LINES = 1,
    MAP_NAME_TILE_VRAM = 0x600D000, /* VRAM destination of the rendered name */
    MAP_NAME_PALETTE_SIZE = 0x20,   /* one 16-colour palette, in bytes */
    SCREEN_WIDTH_TILES = 30,
    MAP_NAME_ROW = 18,
    MAP_NAME_COLUMNS = 12,
    MAP_NAME_ROWS = 2
};

/* Show the current map's name, right-aligned near the bottom of the screen. */
void render_map_name(void) {
    /* event flag 0x1731 (Z clear when set) shows the name even during a cutscene script */
    if (call_TestEventFlagFromImmediate_RenderMapName_8033EE8(SHOW_NAME_IN_CUTSCENE_FLAG_HIGH,
                                                              SHOW_NAME_IN_CUTSCENE_FLAG_LOW) &&
        (s32)call_IsCutsceneScriptNonNull() > 1) {
        return;
    }

    /* the current map's BGM id is the index into the map name scripts */
    u32 name_index = current_map_bgm();

    /* render the name's glyphs; the result is how many tile columns it takes */
    u32 name_width = call_renderTextGfx_8045F8C(TextScriptMapNames, name_index, A_unk_2027400, MAP_NAME_TILE_VRAM,
                                                MAP_NAME_TEXT_WIDTH, MAP_NAME_TEXT_LINES, A_dword_86B7AE0, 0);

    call_CopyByEightWords(A_mapNamePalette, A_unk_3001B20, MAP_NAME_PALETTE_SIZE);

    /* place the name's tilemap so that the text ends at the right screen edge;
     * its tile ids are a ROM table that the headers give only as an address */
    call_CopyBackgroundTiles(SCREEN_WIDTH_TILES - name_width, MAP_NAME_ROW, 0, byte_8033F50, MAP_NAME_COLUMNS,
                             MAP_NAME_ROWS);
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

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    OVERLAY_TILES_VRAM_DEST = 0x6017580, /* VRAM destination of the overlay tiles */
    OVERLAY_TILES_SIZE = 0x80,           /* bytes transferred */
    OVERLAY_OAM_ATTR2 = 0xC7AC,          /* second OAM attribute / position word */
    OVERLAY_OAM_LAYER = 1,               /* layer the overlay's OAM entry is queued on */
    OVERLAY_OAM_ORDER = 0
};

/* Draw the battle-start overlay. Skipped when the state check reports zero.
 * Otherwise queue the tile transfer into VRAM, then queue one OAM entry whose
 * first attribute comes from a table indexed by table_index.
 * Returns the OAM layer used, or previous_layer unchanged when skipped. */
u32 draw_overlay_on_layer(u32 table_index, u32 previous_layer) {
    if (call_notZero_eByte200AD04_battle_drawBattleStartOverlay_8033F80()) {
        return previous_layer;
    }

    queue_eight_word_transfer(A_battleStartOverlayTiles, /* source tile data */
                              OVERLAY_TILES_VRAM_DEST, OVERLAY_TILES_SIZE);

    /* Table of overlay OAM attributes, one word per index */
    u32 oam_attr = byte_8033FB4[table_index];

    queue_sprite_oam_entry(oam_attr, OVERLAY_OAM_ATTR2, OVERLAY_OAM_LAYER, OVERLAY_OAM_ORDER);
    return OVERLAY_OAM_LAYER;
}

/* Draw the battle-start overlay for callers that do not need the layer. */
void draw_battle_start_overlay(u32 table_index) {
    draw_overlay_on_layer(table_index, 0);
}

/* battle_drawBattleStartOverlay_8033F80: adapter. First argument = table index. */
Next battle_drawBattleStartOverlay_8033F80(void) {
    R2 = draw_overlay_on_layer(R0, R2);
    RETURN_TO_CALLER();
}
