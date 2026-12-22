/*
 * asm03_1_1.c: readable functions of bn6f asm03_1_1.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── initGfx_80386CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_initGfx_80386CC(void) {
    zero_fill_bg_tile_id_blocks(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r1, r2, r3; } call_decompAndCopyData_result;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result call_decompAndCopyData(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result){ R1, R2, R3 };
}

/* Clears VRAM and the GFX work area, then decompresses the init reference table
 * (initRefs_80386E4) into place. Leaves r2 and r5 as the last callee and the
 * pop left them. */
static void init_graphics(void) {
    call_zeroFillVRAM();
    call_ZeroFillGFX30025c0_initGfx_80386CC();
    call_decompAndCopyData(A_initRefs_80386E4);
}

/* initGfx_80386CC: no arguments. Outputs r2 (from decompAndCopyData's return)
 * and r5 (restored by the original's pop) are left as the callees and the
 * epilogue leave them, so the adapter writes no registers. */
Next initGfx_80386CC(void) {
    init_graphics();
    RETURN_TO_CALLER();
}

/* ── title_checkIconsAndAdvanceState_8038A9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r4, r5, r6, r7; } call_GetTitleScreenIconCount_result;
/* register form: generated wrapper: GetTitleScreenIconCount has no typed C interface yet */
static inline call_GetTitleScreenIconCount_result call_GetTitleScreenIconCount(void) {
    GUEST_CALL(GetTitleScreenIconCount);
    return (call_GetTitleScreenIconCount_result){ R1, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2; bool c, v; } call_ZeroFillByWord_result_sub_8038A9C;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_sub_8038A9C call_ZeroFillByWord_sub_8038A9C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_sub_8038A9C){ R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_sub_8038A9C(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

/* r1 bits from GetTitleScreenIconCount that must all be set to take the 0xC branch */
#define TITLE_ICON_ALL_MASK 0xF6

/* call_803D1AC has no generated wrapper. The original enters it with r2 still holding the
 * icon mask, and whatever it leaves in r2 is this function's r2 result. */
static void run_call_803D1AC(u32 r2) { /* register form: calls call_803D1AC, which has no typed C interface yet (noted by the tool) */
    R2 = r2;
    GUEST_CALL(call_803D1AC);
}

/* With every masked title screen icon bit set, clear 0x10 bytes at byte_2011E40 and move the
 * main jumptable to state 0xC. Otherwise set the LCD control to 0x40 and run call_803D1AC. */
static void check_title_screen_icons(Toolkit *toolkit) {
    u32 icons = call_GetTitleScreenIconCount().r1;

    if ((icons & TITLE_ICON_ALL_MASK) == TITLE_ICON_ALL_MASK) {
        call_ZeroFillByWord_sub_8038A9C(A_byte_2011E40, 0x10);
        ST8(toolkit->MainJumptableIndexPtr, 0xC);
    } else {
        call_SetRenderInfoLCDControl_sub_8038A9C(0x40);
        run_call_803D1AC(TITLE_ICON_ALL_MASK);
    }
}

/* title_checkIconsAndAdvanceState_8038A9C(r10 = toolkit); r2 and r4-r7 are left as the callees set them */
Next title_checkIconsAndAdvanceState_8038A9C(void) {
    check_title_screen_icons(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── cb_8038AD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_callAIDispatch_8046818_result;
/* register form: generated wrapper: battle_callAIDispatch_8046818 has no typed C interface yet */
static inline call_battle_callAIDispatch_8046818_result call_battle_callAIDispatch_8046818(void) {
    GUEST_CALL(battle_callAIDispatch_8046818);
    return (call_battle_callAIDispatch_8046818_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_updateSpriteGfxForAll_8046854_result;
/* register form: generated wrapper: battleObject_updateSpriteGfxForAll_8046854 has no typed C interface yet */
static inline call_battleObject_updateSpriteGfxForAll_8046854_result call_battleObject_updateSpriteGfxForAll_8046854(void) {
    GUEST_CALL(battleObject_updateSpriteGfxForAll_8046854);
    return (call_battleObject_updateSpriteGfxForAll_8046854_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* cb_8038AD0: battle frame update. Runs the scene handler selected by the
 * byte at 0x02011E40, then the four battle update passes in order. */

/* register form: the handler is entered through a code address, so the
 * guest r0/r1/r5 must hold its arguments: r0 = handler, r1 = table index,
 * r5 = address of the scene-index byte. */
static void call_scene_handler(u32 handler_addr, u32 table_index, u32 scene_index_addr) {
    R0 = handler_addr;
    R1 = table_index;
    R5 = scene_index_addr;
    GUEST_CALL_ADDR(handler_addr);
}

/* Looks up the scene handler from the table indexed by the current scene
 * byte (byte offsets into the table), runs it, then runs the battle updates. */
static void update_battle_frame_cb_8038AD0(void) {
    u32 scene_index = LD8(A_byte_2011E40);
    u32 handler_addr = LD32(A_off_8038AF4 + scene_index);

    call_scene_handler(handler_addr, scene_index, A_byte_2011E40);

    call_battle_callAIDispatch_8046818();
    call_battleObject_updateSpriteGfxForAll_8046854();
    call_entity_runAllUpdateHandlers_80465BC();
    call_battle_updateEStructSprites_80465F8();
}

Next cb_8038AD0(void) {
    /* The callees overwrite LR, so keep the caller's return address. */
    u32 return_lr = LR;
    update_battle_frame_cb_8038AD0();
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── battle_initEmotionSlotsAndUnpackGfx_8039024 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_battle_initEmotionTableEntry_8046670_result;
/* register form: generated wrapper: battle_initEmotionTableEntry_8046670 has no typed C interface yet */
static inline call_battle_initEmotionTableEntry_8046670_result call_battle_initEmotionTableEntry_8046670(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_initEmotionTableEntry_8046670);
    return (call_battle_initEmotionTableEntry_8046670_result){ R4, R5, R6, R7 };
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

enum {
    EMOTION_ENTRY_ID = 0x3A,        /* r0 passed for every slot */
    EMOTION_SLOT0_VALUE = 0x607,
    EMOTION_LAST_SLOT = 4
};

/* Set up the battle's five emotion table slots (0, then 4 down to 1),
 * then unpack their graphics. */
static void init_emotion_slots_and_unpack_gfx(void) {
    s32 slot;

    call_battle_initEmotionTableEntry_8046670(EMOTION_ENTRY_ID, 0, EMOTION_SLOT0_VALUE);

    /* byte_8039058 holds one word for each of slots 1..4 */
    for (slot = EMOTION_LAST_SLOT; slot > 0; slot--) {
        u32 value = LD32(A_byte_8039058 + (slot - 1) * 4);
        call_battle_initEmotionTableEntry_8046670(EMOTION_ENTRY_ID, slot, value);
    }

    call_SWI_LZ77UnCompReadNormalWrite8bit(A_comp_82E8470, A_unk_201AA00);
}

Next battle_initEmotionSlotsAndUnpackGfx_8039024(void) {
    init_emotion_slots_and_unpack_gfx();
    SET_FLAGS_CMP(1, 1);    /* flags left by the loop's final slot decrement (1 - 1) */
    RETURN_TO_CALLER();
}

/* ── game_resetStateAndSetMode_8039570 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_ZeroFillByWord_result_game_resetStateAndSetMode_8039570;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_game_resetStateAndSetMode_8039570 call_ZeroFillByWord_game_resetStateAndSetMode_8039570(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_game_resetStateAndSetMode_8039570){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the shared reset body: r0 = 0xB (mode value), r1 = the main jumptable index pointer. */
typedef struct {
    u32 r0;
    u32 r1;
} ResetStateResult;

/* Clear the 0x1B0-byte game state block, set the main jumptable index to 0x18,
 * store the two parameters in the state block, and set the two 16-bit mode fields
 * to 8 and 0xB. */
static ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry) {
    u32 state = A_eS200A290;

    call_ZeroFillByWord_game_resetStateAndSetMode_8039570(state, 0x1B0);

    u32 jump_index_ptr = LD32(A_eToolkit + oToolkit_MainJumptableIndexPtr);
    ST8(jump_index_ptr, 0x18);

    ST8(state + (A_byte_200A2A4 - 0x200A290), reset_param);
    ST8(state + (A_byte_200A2A7 - 0x200A290), from_alt_entry);
    ST16(state + (A_word_200A2B4 - 0x200A290), 8);
    ST16(state + (A_word_200A2B6 - 0x200A290), 0xB);

    ResetStateResult result = { 0xB, jump_index_ptr };
    return result;
}

/* game_resetStateAndSetMode_8039570: normal call, reset param 0, not the alt entry.
 * r4-r7 are not written, so they keep their entry values as the original's pop restores them. */
Next game_resetStateAndSetMode_8039570(void) {
    ResetStateResult result = reset_state_and_set_mode(0, 0);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* loc_8039578: alt entry, reset param taken from r0, from_alt_entry set.
 * The original pushes {r4-r7,lr} at this label and its own final pop returns to the
 * entry lr, so the return goes through RETURN_TO_CALLER and the caller's frame is left alone. */
Next loc_8039578(void) {
    ResetStateResult result = reset_state_and_set_mode((u8)R0, 1);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_initScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_battle_initScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(u32 unused_toolkit);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_battle_initScene(void) {
    clear_render_info(A_eToolkit);
}

void clear_render_mosaic_size(Toolkit *toolkit);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_battle_initScene(void) {
    clear_render_mosaic_size(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r3; } call_toolkit_applyOverlayPalette_80015FC_result_battle_initScene;
/* register form: generated wrapper: toolkit_applyOverlayPalette_80015FC has no typed C interface yet */
static inline call_toolkit_applyOverlayPalette_80015FC_result_battle_initScene call_toolkit_applyOverlayPalette_80015FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
    return (call_toolkit_applyOverlayPalette_80015FC_result_battle_initScene){ R3 };
}

typedef struct { u32 r5; } call_copyData_803B2E4_result;
/* register form: generated wrapper: copyData_803B2E4 has no typed C interface yet */
static inline call_copyData_803B2E4_result call_copyData_803B2E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(copyData_803B2E4);
    return (call_copyData_803B2E4_result){ R5 };
}

typedef struct { u32 r5; } call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){ R5 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; } call_battle_runSpriteAnimsAndQueueGfx_803BE30_result;
/* register form: generated wrapper: battle_runSpriteAnimsAndQueueGfx_803BE30 has no typed C interface yet */
static inline call_battle_runSpriteAnimsAndQueueGfx_803BE30_result call_battle_runSpriteAnimsAndQueueGfx_803BE30(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_runSpriteAnimsAndQueueGfx_803BE30);
    return (call_battle_runSpriteAnimsAndQueueGfx_803BE30_result){ R2, R3, R5, R8, R9, R10, R11, R12 };
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(record);
}

typedef struct { u32 r5; } call_sub_803C40C_result;
/* register form: generated wrapper: sub_803C40C has no typed C interface yet */
static inline call_sub_803C40C_result call_sub_803C40C(void) {
    GUEST_CALL(sub_803C40C);
    return (call_sub_803C40C_result){ R5 };
}

typedef struct { u32 r3, r5; } call_sub_803C1A8_result;
/* register form: generated wrapper: sub_803C1A8 has no typed C interface yet */
static inline call_sub_803C1A8_result call_sub_803C1A8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_803C1A8);
    return (call_sub_803C1A8_result){ R3, R5 };
}

typedef struct { u32 r2; } call_sub_803C320_result;
/* register form: generated wrapper: sub_803C320 has no typed C interface yet */
static inline call_sub_803C320_result call_sub_803C320(void) {
    GUEST_CALL(sub_803C320);
    return (call_sub_803C320_result){ R2 };
}

typedef struct { u32 r1, r2, r5; bool c, v; } call_clearStructBufferPair_result;
/* register form: generated wrapper: clearStructBufferPair has no typed C interface yet */
static inline call_clearStructBufferPair_result call_clearStructBufferPair(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearStructBufferPair);
    return (call_clearStructBufferPair_result){ R1, R2, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set up the battle scene: LCD control, render setup, overlay palette, chatbox,
 * sprite animations, E-struct records, and the two struct buffers at base offsets.
 * Returns 4, the scene state value stored at base+1. */
static u32 init_battle_scene(u32 base) {
    call_SetRenderInfoLCDControl_battle_initScene(0x1F40);
    call_renderInfo_8001788_battle_initScene();
    call_renderInfo_80017A0_battle_initScene();

    call_toolkit_applyOverlayPalette_80015FC(0x12);
    base = call_copyData_803B2E4(base).r5;
    base = call_chatbox_8040818().r5;

    call_battle_runSpriteAnimsAndQueueGfx_803BE30(2);
    call_battle_resetEStructRecords_8046664();
    call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_8039390);
    base = call_sub_803C40C().r5;

    /* Four sub-buffers inside the scene block: base+0xF0, +0x30, +0x100, +0x90. */
    base = call_sub_803C1A8(base + 0xF0, base + 0x30, base + 0x100, base + 0x90, base).r5;
    call_sub_803C320();
    base = call_clearStructBufferPair(base).r5;

    ST8(base + 1, 4);
    return 4;
}

/* battle_initScene(r5 = scene base) -> r0 = 4, flags set from it. */
Next battle_initScene(void) {
    R0 = init_battle_scene(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_803A740 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r8, r9, r10, r11, r12; } call_sub_803B522_result_sub_803A740;
/* register form: generated wrapper: sub_803B522 has no typed C interface yet */
static inline call_sub_803B522_result_sub_803A740 call_sub_803B522_sub_803A740(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803B522);
    return (call_sub_803B522_result_sub_803A740){ R1, R2, R3, R4, R5, R8, R9, R10, R11, R12 };
}

/* Calls sub_803B522 for entry indices 4 through 9, as the original loop does.
 * The counter is kept here rather than read back from the callee's r4: the
 * original only works because the callee leaves r4 as the loop counter, and
 * the counter is what the next call's r0 must be. The callee's r1-r3 results
 * feed the next call's arguments, as in the original. */
void call_entries_4_to_9(u32 arg1, u32 arg2, u32 arg3) {
    s32 entry;
    for (entry = 4; entry <= 9; entry++) {
        call_sub_803B522_result_sub_803A740 res = call_sub_803B522_sub_803A740((u32)entry, arg1, arg2, arg3);
        arg1 = res.r1;
        arg2 = res.r2;
        arg3 = res.r3;
    }
}

/* sub_803A740(r1, r2, r3, r10 implicit): calls sub_803B522 for entries 4..9.
 * r5 and r8-r12 are left as the last callee call set them. */
Next sub_803A740(void) {
    call_entries_4_to_9(R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── sub_803A752 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sub_803B674_result_sub_803A752;
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline call_sub_803B674_result_sub_803A752 call_sub_803B674_sub_803A752(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    return (call_sub_803B674_result_sub_803A752){ R4, R5 };
}

enum {
    FIRST_ENTRY = 4,
    LAST_ENTRY = 15
};

typedef struct {
    u32 r4;
    u32 r5;
} CallerRegs;

/* Run battle_loadBackgroundTileBlockByIndex_803B674 on each of entries 4 through 15.
 * The callee overwrites r4 and r5, so the caller's values are handed back unchanged. */
static CallerRegs process_entries_4_to_15(CallerRegs saved) {
    for (u32 entry = FIRST_ENTRY; entry <= LAST_ENTRY; entry++)
        call_sub_803B674_sub_803A752(entry);
    return saved;
}

/* sub_803A752() -> r5 (r4 and r5 keep the caller's values) */
Next sub_803A752(void) {
    CallerRegs regs = process_entries_4_to_15((CallerRegs){ R4, R5 });
    R4 = regs.r4;
    R5 = regs.r5;
    RETURN_TO_CALLER();
}

/* ── battle_loadBackgroundTileRange_803A764 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_sub_803B674_result_sub_803A764;
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline call_sub_803B674_result_sub_803A764 call_sub_803B674_sub_803A764(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    return (call_sub_803B674_result_sub_803A764){ R0, R1, R2, R3, R4, R5 };
}

/* Calls battle_loadBackgroundTileBlockByIndex_803B674 once for each slot index 0x1D..0x20 (inclusive).
 * battle_loadBackgroundTileBlockByIndex_803B674 clobbers r5, and the original restores it from the stack,
 * so the entry value is passed in and returned unchanged. */
static u32 call_each_slot(u32 saved_r5) {
    for (u32 slot = 0x1D; slot <= 0x20; slot++)
        call_sub_803B674_sub_803A764(slot);
    return saved_r5;
}

/* battle_loadBackgroundTileRange_803A764(r5 preserved) -> r0 r1 r2 r3 from the last callee, flags from the loop's final cmp */
Next battle_loadBackgroundTileRange_803A764(void) {
    R5 = call_each_slot(R5);
    /* The original's last flag-setting instruction is "cmp r4, #0x20" after r4 was
     * incremented to 0x21, so the flags come from comparing 0x21 with 0x20. */
    SET_FLAGS_CMP(0x21, 0x20);
    RETURN_TO_CALLER();
}

/* ── sub_803A7B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_sub_803BA64_result_sub_803A7B8;
/* register form: generated wrapper: sub_803BA64 has no typed C interface yet */
static inline call_sub_803BA64_result_sub_803A7B8 call_sub_803BA64_sub_803A7B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803BA64);
    return (call_sub_803BA64_result_sub_803A7B8){ R5 };
}

typedef struct { u32 r2, r3, r5; } call_sub_803BA74_result_sub_803A7B8;
/* register form: generated wrapper: sub_803BA74 has no typed C interface yet */
static inline call_sub_803BA74_result_sub_803A7B8 call_sub_803BA74_sub_803A7B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803BA74);
    return (call_sub_803BA74_result_sub_803A7B8){ R2, R3, R5 };
}

u32 sub_803BAE2_logic(u32 table_index, BattleObject *obj_addr);
typedef struct { u32 result; u32 obj_addr; } call_sub_803BAE2_result;
/* generated wrapper: sub_803BAE2 calls its typed function sub_803BAE2_logic directly (C values, no guest registers) */
static inline call_sub_803BAE2_result call_sub_803BAE2(u32 table_index, BattleObject *obj_addr) {
    u32 result = sub_803BAE2_logic(table_index, obj_addr);
    return (call_sub_803BAE2_result){ result, (u32)(uintptr_t)obj_addr };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_sub_803B522_result_sub_803A7B8;
/* register form: generated wrapper: sub_803B522 has no typed C interface yet */
static inline call_sub_803B522_result_sub_803A7B8 call_sub_803B522_sub_803A7B8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803B522);
    return (call_sub_803B522_result_sub_803A7B8){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5; } call_sub_803B674_result_sub_803A7B8;
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline call_sub_803B674_result_sub_803A7B8 call_sub_803B674_sub_803A7B8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    return (call_sub_803B674_result_sub_803A7B8){ R1, R2, R3, R4, R5 };
}

typedef struct { u32 r5; } call_sub_803A8B4_result_sub_803A7B8;
/* register form: generated wrapper: battleObject_stepAndDrawTileBlockAtRow_803A8B4 has no typed C interface yet */
static inline call_sub_803A8B4_result_sub_803A7B8 call_sub_803A8B4_sub_803A7B8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_stepAndDrawTileBlockAtRow_803A8B4);
    return (call_sub_803A8B4_result_sub_803A7B8){ R5 };
}

/* register form: generated wrapper: sub_803A8E2 has no typed C interface yet */
static inline void call_sub_803A8E2_sub_803A7B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803A8E2);
}

/* Setup sequence: BA64, BA74, BAE2, then B522/B674 pairs for slots 0x0A/0x26 and 0x0B/0x27,
 * then B8B4 and E2. Each call's result registers feed the next call's arguments. r10 is
 * threaded through the wrappers from guest state. The last callees leave r5 and r8-r12 set. */
static void battle_setup_sequence(u32 r5) {
    call_sub_803BA74_result_sub_803A7B8 s74;
    call_sub_803BAE2_result sAe2;
    call_sub_803B674_result_sub_803A7B8 s674a, s674b;

    r5 = call_sub_803BA64_sub_803A7B8(r5).r5;

    s74 = call_sub_803BA74_sub_803A7B8(r5);
    r5 = s74.r5;

    sAe2 = call_sub_803BAE2(0, G(BattleObject, r5));
    r5 = sAe2.obj_addr;

    call_sub_803B522_sub_803A7B8(0xA, sAe2.result, s74.r2, s74.r3);

    s674a = call_sub_803B674_sub_803A7B8(0x26);
    r5 = s674a.r5;

    call_sub_803B522_sub_803A7B8(0xB, s674a.r1, s674a.r2, s674a.r3);

    s674b = call_sub_803B674_sub_803A7B8(0x27);
    r5 = s674b.r5;

    r5 = call_sub_803A8B4_sub_803A7B8(0, r5).r5;
    call_sub_803A8E2_sub_803A7B8(r5);
}

/* sub_803A7B8(r5 = arg) -> none; r5 and r8-r12 are left as the last callees set them. */
Next sub_803A7B8(void) {
    battle_setup_sequence(R5);
    RETURN_TO_CALLER();
}

/* ── sub_803A7EC ── */
/* IDs passed to the tutorial and tile-block helpers. Named by their position in
 * this sequence because their game meaning is not known yet. */
enum {
    TUTORIAL_STEP_FIRST = 0x0A,
    TUTORIAL_STEP_SECOND = 0x0B,
    TILE_BLOCK_FIRST = 0x26,
    TILE_BLOCK_SECOND = 0x27,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 state; } call_sub_803BA64_result_sub_803A7EC;
/* register form: generated wrapper: sub_803BA64 has no typed C interface yet */
static inline call_sub_803BA64_result_sub_803A7EC call_sub_803BA64_sub_803A7EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803BA64);
    return (call_sub_803BA64_result_sub_803A7EC){ R5 };
}

typedef struct { u32 markerX, markerY, state; } call_sub_803BA74_result_sub_803A7EC;
/* register form: generated wrapper: sub_803BA74 has no typed C interface yet */
static inline call_sub_803BA74_result_sub_803A7EC call_sub_803BA74_sub_803A7EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803BA74);
    return (call_sub_803BA74_result_sub_803A7EC){ R2, R3, R5 };
}

u32 sub_803BAE2_logic(u32 table_index, BattleObject *obj_addr);
typedef struct { u32 animPhase; u32 state; } call_sub_803BAE2_result_sub_803A7EC;
/* generated wrapper: sub_803BAE2 calls its typed function sub_803BAE2_logic directly (C values, no guest registers) */
static inline call_sub_803BAE2_result_sub_803A7EC call_sub_803BAE2_sub_803A7EC(u32 table_index, BattleObject *obj_addr) {
    u32 result = sub_803BAE2_logic(table_index, obj_addr);
    return (call_sub_803BAE2_result_sub_803A7EC){ result, (u32)(uintptr_t)obj_addr };
}

typedef struct { u32 scriptPos, scriptState, scriptA, scriptB, scriptC, scriptD, scriptE; } call_sub_803B522_result_sub_803A7EC;
/* register form: generated wrapper: sub_803B522 has no typed C interface yet */
static inline call_sub_803B522_result_sub_803A7EC call_sub_803B522_sub_803A7EC(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803B522);
    return (call_sub_803B522_result_sub_803A7EC){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 tileId, tileRow, tileCol, blockCursor, state; } call_sub_803B674_result_sub_803A7EC;
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline call_sub_803B674_result_sub_803A7EC call_sub_803B674_sub_803A7EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    return (call_sub_803B674_result_sub_803A7EC){ R1, R2, R3, R4, R5 };
}

typedef struct { u32 state; } call_sub_803A8B4_result_sub_803A7EC;
/* register form: generated wrapper: battleObject_stepAndDrawTileBlockAtRow_803A8B4 has no typed C interface yet */
static inline call_sub_803A8B4_result_sub_803A7EC call_sub_803A8B4_sub_803A7EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_stepAndDrawTileBlockAtRow_803A8B4);
    return (call_sub_803A8B4_result_sub_803A7EC){ R5 };
}

/* register form: generated wrapper: sub_803A8E2 has no typed C interface yet */
static inline void call_sub_803A8E2_sub_803A7EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803A8E2);
}

/* sub_803A7EC: 0803A7EC-0803A820 THUMB, bn6f asm03_1_1.s:3890.
 * Calls a fixed sequence of setup routines. The toolkit is passed implicitly
 * through the wrappers that use it, and the final script values come back
 * from the second tutorial-script call. */
typedef struct {
    u32 state, scriptA, scriptB, scriptC, scriptD, scriptE;
} sub_803A7EC_result;

static sub_803A7EC_result run_sub_803A7EC(u32 state) {
    call_sub_803BA74_result_sub_803A7EC endMarkers;
    call_sub_803BAE2_result_sub_803A7EC animStep;
    call_sub_803B674_result_sub_803A7EC firstBlock, secondBlock;
    call_sub_803B522_result_sub_803A7EC tutorialResult;
    sub_803A7EC_result out;

    state = call_sub_803BA64_sub_803A7EC(state).state;

    endMarkers = call_sub_803BA74_sub_803A7EC(state);   /* also yields the marker position for the next call */
    state = endMarkers.state;

    animStep = call_sub_803BAE2_sub_803A7EC(1, G(BattleObject, state));  /* yields the anim phase for the next call */
    state = animStep.state;

    call_sub_803B522_sub_803A7EC(TUTORIAL_STEP_FIRST, animStep.animPhase,
                                 endMarkers.markerX, endMarkers.markerY);

    firstBlock = call_sub_803B674_sub_803A7EC(TILE_BLOCK_FIRST);
    tutorialResult = call_sub_803B522_sub_803A7EC(TUTORIAL_STEP_SECOND,
                                                  firstBlock.tileId,
                                                  firstBlock.tileRow,
                                                  firstBlock.tileCol);

    secondBlock = call_sub_803B674_sub_803A7EC(TILE_BLOCK_SECOND);
    state = call_sub_803A8B4_sub_803A7EC(0, secondBlock.state).state;
    call_sub_803A8E2_sub_803A7EC(state);

    out.state = state;
    out.scriptA = tutorialResult.scriptA;
    out.scriptB = tutorialResult.scriptB;
    out.scriptC = tutorialResult.scriptC;
    out.scriptD = tutorialResult.scriptD;
    out.scriptE = tutorialResult.scriptE;
    return out;
}

/* Thin adapter: state in, state and script values out. */
Next sub_803A7EC(void) {
    sub_803A7EC_result res = run_sub_803A7EC(R5);
    R5 = res.state;
    R8 = res.scriptA;
    R9 = res.scriptB;
    R10 = res.scriptC;
    R11 = res.scriptD;
    R12 = res.scriptE;
    RETURN_TO_CALLER();
}

/* ── battle_moduleInit_803A820 ── */
/* Tutorial step IDs and background tile block indices used by this init. */
static const u32 BATTLE_TUTORIAL_STEP_A = 0xA;
static const u32 BATTLE_TUTORIAL_STEP_B = 0xB;
static const u32 BATTLE_TILE_BLOCK_A = 0x26;
static const u32 BATTLE_TILE_BLOCK_B = 0x27;

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 module_state; } call_sub_803BA64_result;
/* register form: generated wrapper: sub_803BA64 has no typed C interface yet */
static inline call_sub_803BA64_result call_sub_803BA64(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803BA64);
    return (call_sub_803BA64_result){ R5 };
}

typedef struct { u32 effect_arg_a, effect_arg_b, effect_arg_c, module_state; } call_sub_803BA74_result;
/* register form: generated wrapper: sub_803BA74 has no typed C interface yet */
static inline call_sub_803BA74_result call_sub_803BA74(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803BA74);
    return (call_sub_803BA74_result){ R1, R2, R3, R5 };
}

typedef struct { u32 entry_ptr, script_state, tile_row_a, tile_row_b, toolkit, script_arg, script_flags; } call_sub_803B522_result;
/* register form: generated wrapper: sub_803B522 has no typed C interface yet */
static inline call_sub_803B522_result call_sub_803B522(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803B522);
    return (call_sub_803B522_result){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 block_arg_a, block_arg_b, block_arg_c, block_ptr, module_state; } call_sub_803B674_result;
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline call_sub_803B674_result call_sub_803B674(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    return (call_sub_803B674_result){ R1, R2, R3, R4, R5 };
}

typedef struct { u32 module_state; } call_sub_803A8B4_result;
/* register form: generated wrapper: battleObject_stepAndDrawTileBlockAtRow_803A8B4 has no typed C interface yet */
static inline call_sub_803A8B4_result call_sub_803A8B4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_stepAndDrawTileBlockAtRow_803A8B4);
    return (call_sub_803A8B4_result){ R5 };
}

typedef struct { u32 result, redraw_arg_a, redraw_arg_b, redraw_arg_c; bool z, n, c, v; } call_sub_803A8E2_result;
/* register form: generated wrapper: sub_803A8E2 has no typed C interface yet */
static inline call_sub_803A8E2_result call_sub_803A8E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803A8E2);
    return (call_sub_803A8E2_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_moduleInit_803A820: sets up the battle module from its state. Runs the
 * two tutorial entries and loads the two background tile blocks in between, then
 * redraws the stepped object's tiles and returns that redraw's result. Each call
 * passes its screen arguments on to the next, so nothing is copied here. */
u32 battle_module_init(u32 module_state) {
    call_sub_803BA64_result standard_frame = call_sub_803BA64(module_state);
    call_sub_803BA74_result end_markers = call_sub_803BA74(standard_frame.module_state);

    /* Each tutorial call takes the screen arguments left by the previous call. */
    call_sub_803B522(BATTLE_TUTORIAL_STEP_A,
                     end_markers.effect_arg_a, end_markers.effect_arg_b, end_markers.effect_arg_c);

    call_sub_803B674_result tile_block_a = call_sub_803B674(BATTLE_TILE_BLOCK_A);
    call_sub_803B522(BATTLE_TUTORIAL_STEP_B,
                     tile_block_a.block_arg_a, tile_block_a.block_arg_b, tile_block_a.block_arg_c);
    call_sub_803B674_result tile_block_b = call_sub_803B674(BATTLE_TILE_BLOCK_B);

    call_sub_803A8B4_result stepped_object = call_sub_803A8B4(0, tile_block_b.module_state);
    call_sub_803A8E2_result redraw = call_sub_803A8E2(stepped_object.module_state);
    return redraw.result;
}

/* battle_moduleInit_803A820 (0x0803A820): thin adapter. */
Next battle_moduleInit_803A820(void) {
    R0 = battle_module_init(R5);
    RETURN_TO_CALLER();
}

/* ── battlerFinishAction_803A84E ── */
/* battlerFinishAction_803A84E: sets the finish flag (+0x1E) and clears the
 * action fields at +0x1C and +0x02 of the battler struct in r5.
 * Nothing is returned; the original clobbers only r0 and the flags. */
void battler_finish_action(u32 battler) {
    ST8(battler + 0x1E, 1);
    ST8(battler + 0x1C, 0);
    ST8(battler + 2, 0);
}

/* battlerFinishAction_803A84E(r5 = battler) */
Next battlerFinishAction_803A84E(void) {
    battler_finish_action(R5);
    RETURN_TO_CALLER();
}

/* ── sub_803A85C ── */
/* Reset a battle object: enable it, clear its pending state byte, and set its anim step to 4.
 * Returns 4, which is also the value the original leaves in r0 (nonzero, so nz is set from it). */
u32 reset_battle_object(BattleObject *battle_object) {
    battle_object->MoveToFuturePanelStepTimer = 1;     /* enable flag */
    battle_object->ContactPanelOffsetX = 0; /* pending state byte: cleared */
    battle_object->Type = 4;              /* anim step 4 */
    return 4;
}

/* sub_803A85C(r5 = object) -> r0 */
Next sub_803A85C(void) {
    R0 = reset_battle_object(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_803A86A ── */
/* Clear the object's three state bytes: +0x1F gets 1, +0x1D and +2 get 0.
 * Returns 0, which is what the original leaves in r0. */
u32 reset_object_state_sub_803A86A(u32 object) {
    ST8(object + 0x1F, 1);
    ST8(object + 0x1D, 0);
    ST8(object + 2, 0);
    return 0;
}

/* sub_803A86A(r5 = object) -> r0 = 0, with flags from that MOVS (Z set) */
Next sub_803A86A(void) {
    R0 = reset_object_state_sub_803A86A(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_markTurnCompleted_803A878 ── */
/* Marks a battle object's turn as completed: sets its AI type to 1,
 * clears its contact offset Y, and sets its type to 4.
 * Returns 4, the value the original leaves in r0 (and sets NZ from). */
u32 mark_turn_completed(BattleObject *object) {
    object->AIType = 1;
    object->ContactOffsetY = 0;
    object->Type = 4;
    return 4;
}

/* battle_markTurnCompleted_803A878(r5 = object) -> r0 */
Next battle_markTurnCompleted_803A878(void) {
    R0 = mark_turn_completed(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── objectStepTable_803A886 ── */
/* objectStepTable_803A886: advance a table-driven step.
 * base: object struct base (r5). stepOffset: byte offset of the step index (r0).
 * timerOffset: byte offset of the countdown timer (r1).
 *
 * When the step is active and the countdown runs out, the step index advances and
 * the next 8-byte table entry supplies the new timer value. A zero entry (or no
 * active step) ends the sequence. */
static void advance_object_step(u32 base, u32 stepOffset, u32 timerOffset) {
    u32 stepSlot = base + stepOffset;
    u32 timerSlot = base + timerOffset;

    if (LD8(stepSlot) == 0)
        return;

    /* Tick the countdown. It keeps running while the decremented value is positive. */
    s32 timer = (s32)LD8(timerSlot) - 1;
    ST8(timerSlot, timer);
    if (timer > 0)
        return;

    /* Countdown finished: advance the step index without truncating it.
     * Each table entry is 8 bytes: a pointer-sized word and a timer value. */
    u32 step = LD8(stepSlot) + 1;
    ST8(stepSlot, step);
    const Rec_off_803A910 *entry = &off_803A910[step];

    if (entry->unk_00 == 0) {
        /* End of the sequence: clear both the step and the timer. */
        ST8(stepSlot, 0);
        ST8(timerSlot, 0);
        return;
    }

    /* Load the next countdown from the entry. */
    ST8(timerSlot, entry->unk_04);
}

/* objectStepTable_803A886(r0 = stepOffset, r1 = timerOffset, r5 = object base) */
Next objectStepTable_803A886(void) {
    advance_object_step(R5, R0, R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepAndDrawTileBlockAtRow_803A8B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: objectStepTable_803A886 has no typed C interface yet */
static inline void call_objectStepTable_803A886(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(objectStepTable_803A886);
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

/* Draws a 2x2 block of 32x32 tiles for an object. The first object byte
 * at 0x1E picks one of the 8-byte tile-ID entries. Byte 2 picks the
 * table: nonzero uses off_803A910, zero uses off_803A960.
 * i_origin is added to the base row of 1. The results and flags of the
 * last call (CopyBackgroundTiles) are what the original returns. */
static void draw_object_tiles(u32 i_origin, u32 object) {
    call_objectStepTable_803A886(0x1E, 0x1C, object);

    u32 entry_offset = LD8(object + 0x1E) << 3;
    u32 tile_table = (LD8(object + 2) != 0) ? A_off_803A910 : A_off_803A960;
    u32 tile_ids = LD32(tile_table + entry_offset);

    call_CopyBackgroundTiles(1, 1 + i_origin, 0, tile_ids, 2, 2);
}

/* battleObject_stepAndDrawTileBlockAtRow_803A8B4(r0 = i_origin, r5 = object) -> r0..r3, flags, r5 */
Next battleObject_stepAndDrawTileBlockAtRow_803A8B4(void) {
    /* register form: CopyBackgroundTiles uses r4 and r5 as its own loop
     * values and leaves them changed. The original's pop restores the
     * entry values, so the adapter saves r4 and r5 on entry and writes
     * them back after the calls. */
    u32 entry_r4 = R4;
    u32 object = R5;
    draw_object_tiles(R0, object);
    R4 = entry_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sub_803A8E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: objectStepTable_803A886 has no typed C interface yet */
static inline void call_objectStepTable_803A886_sub_803A8E2(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(objectStepTable_803A886);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result_sub_803A8E2;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_803A8E2 call_CopyBackgroundTiles_sub_803A8E2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_803A8E2){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sub-routine of the object's step update: runs the object's step, then draws its
 * 2x2 block of background tiles. The tile set comes from the byte at +0x1F
 * (8-byte entries in a per-variant table). Variant byte at +2 == 0 selects the
 * second table. Flags and r0..r3 are left as CopyBackgroundTiles returns them. */
static void draw_object_tiles_sub_803A8E2(u32 obj) {
    call_objectStepTable_803A886_sub_803A8E2(0x1F, 0x1D, obj);

    u32 tile_set = LD8(obj + 0x1F);
    u32 table = A_off_803A910;
    if (LD8(obj + 2) == 0)
        table = A_off_803A960;

    /* Each table entry is 8 bytes; the first word is the tile-id pointer. */
    u32 tile_ids = LD32(table + tile_set * 8);

    /* j = 1, i = 4, tile block 0, 2x2 tiles */
    call_CopyBackgroundTiles_sub_803A8E2(1, 4, 0, tile_ids, 2, 2);
}

/* sub_803A8E2: inputs r5 (object pointer); outputs nz c v r0 r1 r2 r3 lr.
 * The original's pop restores r4 and r5 to their entry values after the
 * tile call clobbers them, so the adapter restores them the same way. */
Next sub_803A8E2(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    draw_object_tiles_sub_803A8E2(R5);
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── handleExitSubmenu_803AA24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_chatbox_stackPop_result;
/* register form: generated wrapper: chatbox_stackPop has no typed C interface yet */
static inline call_chatbox_stackPop_result call_chatbox_stackPop(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_stackPop);
    return (call_chatbox_stackPop_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_handleExitSubmenu_803AA24;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_handleExitSubmenu_803AA24 call_PlaySoundEffect_handleExitSubmenu_803AA24(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_handleExitSubmenu_803AA24){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void battler_finish_action(u32 battler);
/* generated wrapper: battlerFinishAction_803A84E calls its typed function battler_finish_action directly (C values, no guest registers) */
static inline void call_battlerFinishAction_803A84E(u32 battler) {
    battler_finish_action(battler);
}

/* Exit the submenu: pop the chatbox stack, and if that succeeded, clear the
 * submenu-open byte in the battler object, play the exit sound, and finish
 * the battler's action. Leaves r5 unchanged. */
static void exit_submenu_after_stack_pop(u32 battler) {
    call_chatbox_stackPop_result pop = call_chatbox_stackPop(0x10, 0x30, battler);
    if (pop.z)
        return;                              /* stack pop failed: nothing to exit */

    ST8(battler + 0x13, 0);                  /* clear the submenu-open flag */
    call_PlaySoundEffect_result_handleExitSubmenu_803AA24 sound = call_PlaySoundEffect_handleExitSubmenu_803AA24(SOUND_EXIT_SUBMENU, pop.r2);
    call_battlerFinishAction_803A84E(sound.r5);
}

/* handleExitSubmenu_803AA24: r5 = battler; the original's push/pop restores r5 and r4-r7. */
Next handleExitSubmenu_803AA24(void) {
    exit_submenu_after_stack_pop(R5);
    RETURN_TO_CALLER();
}

/* ── battleObj_dispatchSubstate_803AA40 ── */
/* Substate handler dispatch for a battle object.
 * The state byte at battle_obj+8 selects one of seven handlers; any other state
 * uses the eighth handler (the table's last entry). */

/* Table offset (0, 4, ..., 28) of the handler for a substate code. */
static u32 substate_table_offset(u8 state) {
    static const u8 handled_states[7] = {0x3F, 0x40, 0x3C, 0x3A, 0x3B, 0x3D, 0x3E};
    for (u32 i = 0; i < 7; i++) {
        if (state == handled_states[i])
            return i * 4;
    }
    return 7 * 4;   /* default handler */
}

/* register form: the handler is reached through a code address loaded from the
 * jump table, so it is called with r0 = handler address and r1 = table offset,
 * as the original `mov lr, pc; bx r0` does. */
static void call_substate_handler(u32 handler_addr, u32 table_offset) {
    GUEST_CALL_ADDR(handler_addr);
}

static void dispatch_substate(u32 battle_obj) {
    u32 table_offset = substate_table_offset(LD8(battle_obj + 8));
    u32 handler_addr = off_803AA80[table_offset / sizeof(*off_803AA80)];
    call_substate_handler(handler_addr, table_offset);
}

/* battleObj_dispatchSubstate_803AA40 (0803AA40): r5 = battle object */
Next battleObj_dispatchSubstate_803AA40(void) {
    dispatch_substate(R5);
    RETURN_TO_CALLER();
}

/* ── jackInPetMenuSelectState_803AAA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scan_list_terminator(u32 base, u32 offset);
/* generated wrapper: sub_803C248 calls its typed function scan_list_terminator directly (C values, no guest registers) */
static inline bool call_sub_803C248(u32 offset, u32 base) {
    u32 result = scan_list_terminator(base, offset);
    return result == 0;
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_803BB2C_result;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_sub_803BB2C_result call_sub_803BB2C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_sub_803BB2C_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void copy_and_blank_trailing(u32 base, u32 src_offset, u32 dest_offset, u32 byte_count);
/* generated wrapper: sub_803C0F6 calls its typed function copy_and_blank_trailing directly (C values, no guest registers) */
static inline u32 call_sub_803C0F6(u32 src_offset, u32 dest_offset, u32 byte_count, u32 base) {
    copy_and_blank_trailing(base, src_offset, dest_offset, byte_count);
    return base;
}

/* jackInPetMenuSelectState_803AAA0: pet menu "jack in" selection.
 * If sub_803C248(0x30) reports the jack-in is allowed, play the select sound,
 * run chatbox_dispatchNetworkScript_803BB2C(0x16), then sub_803C0F6(0x30, 0x70, 0x20), and set the menu
 * sub-state byte (at +1 of the menu struct) to 0x18. Otherwise play the
 * can't-jack-in sound, run chatbox_dispatchNetworkScript_803BB2C(0x14), and set the sub-state to 0x1C.
 * The entry r2 is passed to PlaySoundEffect unchanged. r10 is never modified. */
static void jack_in_pet_menu_select(u32 entry_r2, u32 menu) {
    if (call_sub_803C248(0x30, menu)) {
        /* Jack-in allowed */
        call_PlaySoundEffect_result snd = call_PlaySoundEffect(SOUND_MENU_SELECT, entry_r2);
        call_sub_803BB2C_result step = call_sub_803BB2C(0x16, snd.r4, snd.r5);
        u32 follow = call_sub_803C0F6(0x30, 0x70, 0x20, step.r5);
        ST8(follow + 1, 0x18);
    } else {
        /* Jack-in blocked */
        call_PlaySoundEffect_result snd = call_PlaySoundEffect(SOUND_CANT_JACK_IN, entry_r2);
        call_sub_803BB2C_result step = call_sub_803BB2C(0x14, snd.r4, snd.r5);
        ST8(step.r5 + 1, 0x1C);
    }
}

/* jackInPetMenuSelectState_803AAA0: r2 and r5 in, r10 unchanged, no flag outputs. */
Next jackInPetMenuSelectState_803AAA0(void) {
    jack_in_pet_menu_select(R2, R5);
    RETURN_TO_CALLER();
}

/* ── battle_advanceMoveStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scan_entry_list(u32 base, u32 countOffset, u32 listOffset);
/* generated wrapper: sub_803C040 calls its typed function scan_entry_list directly (C values, no guest registers) */
static inline void call_sub_803C040(u32 countOffset, u32 listOffset, u32 base) {
    scan_entry_list(base, countOffset, listOffset);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_advanceMoveStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CurDoneResult mark_battle_obj_cur_done(BattleObject *obj, u32 sound_arg);
/* generated wrapper: markBattleObjCurDone_803ABDC calls its typed function mark_battle_obj_cur_done directly (C values, no guest registers) */
static inline void call_markBattleObjCurDone_803ABDC_battle_advanceMoveStep(u32 sound_arg, u32 obj) {
    mark_battle_obj_cur_done(G(BattleObject, obj), sound_arg);
}

/* Advance a battle object's move step (u8 at +0x10) while steps remain (u16 at +0x24).
 * Then clear the flag at +0x13 and play the move sound. Past the last step, mark the
 * current move done instead.
 * battleObj: battle object pointer (r5). sfxArg: second argument to PlaySoundEffect (r2). */
static void advance_move_step(u32 sfxArg, u32 battleObj) {
    u32 step = LD8(battleObj + 0x10) + 1;
    u32 stepCount = LD16(battleObj + 0x24);

    if ((s32)step > (s32)stepCount) {
        call_markBattleObjCurDone_803ABDC_battle_advanceMoveStep(sfxArg, battleObj);
        return;
    }

    ST8(battleObj + 0x10, step);
    call_sub_803C040(0x10, 0x30, battleObj);
    ST8(battleObj + 0x13, 0);
    call_PlaySoundEffect_battle_advanceMoveStep(SOUND_CUR_MOVE_80, sfxArg);
}

/* battle_advanceMoveStep: 0803AB6C-0803AB94 THUMB, bn6f asm03_1_1.s:4544
 *   inputs:  r2 r5 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r10 lr
 *   preserved: r2 r4 r5 r6 r7 r10 */
Next battle_advanceMoveStep(void) {
    advance_move_step(R2, R5);
    RETURN_TO_CALLER();
}

/* ── sub_803AB94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address, u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u32 call_chatbox_reclaimFreeListTail_803C0BE_sub_803AB94(u32 count_index, u32 list_offset, u32 chatbox) {
    reclaim_free_list_tail(G(u8, chatbox), count_index, G(u8, chatbox + list_offset), chatbox + list_offset, list_offset);
    return chatbox;
}

typedef struct { u32 r1, r2, r3, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_803AB94;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_803AB94 call_PlaySoundEffect_sub_803AB94(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_803AB94){ R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox cursor delay, body of sub_803AB94. The byte at obj+0x10 counts down.
 * If it is already zero, nothing else happens and r0 is -1, as the original's
 * SUBS leaves it. Otherwise store the decremented count, reclaim the chatbox
 * free-list tail (0x10, 0x30), clear the byte at +0x13 of the object the callee
 * returns in r5, and play the cursor-move sound. Returns the value the original
 * leaves in r0. */
static u32 tick_chatbox_cursor(u32 obj, u32 r2_in) {
    u8 delay = LD8(obj + 0x10);
    if (delay == 0)
        return 0xFFFFFFFFu;

    ST8(obj + 0x10, delay - 1);
    obj = call_chatbox_reclaimFreeListTail_803C0BE_sub_803AB94(0x10, 0x30, obj);
    ST8(obj + 0x13, 0);
    call_PlaySoundEffect_sub_803AB94(SOUND_CUR_MOVE_80, r2_in);
    return SOUND_CUR_MOVE_80;
}

/* sub_803AB94: adapter.
 * Flags depend on the path. When the byte is zero, the original's last
 * flag-setting instruction is SUBS 0 - 1 (N=1, Z=0, C=0, V=0). The other path
 * ends in PlaySoundEffect, whose flags are left by the call and overwrite
 * anything set earlier. So the zero-path flags are set before the typed call:
 * that path makes no calls and keeps them, and the other path replaces them
 * with the callee's flags. The pop restores r4-r7 to their entry values, since
 * the callees change them. r1, r2, r3 and r10 are left as the callee set them. */
Next sub_803AB94(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SET_FLAGS_CMP(0, 1);
    R0 = tick_chatbox_cursor(entry_r5, R2);
    R4 = entry_r4; R5 = entry_r5; R6 = entry_r6; R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_confirm_803ABB4 ── */
/* Shop buy menu: the entry script lookup row and column (sub_803BF70). */
enum {
    SHOP_CONFIRM_SCRIPT_ROW = 0x10,
    SHOP_CONFIRM_SCRIPT_COL = 0x30,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_shopBuyMenu_confirm_803ABB4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void store_table_value_sub_803BF70(u32 base, u32 slot, u32 dest_offset);
/* generated wrapper: sub_803BF70 calls its typed function store_table_value_sub_803BF70 directly (C values, no guest registers) */
static inline u32 call_sub_803BF70_shopBuyMenu_confirm_803ABB4(u32 slot, u32 dest_offset, u32 base) {
    store_table_value_sub_803BF70(base, slot, dest_offset);
    return base;
}

u32 reset_battle_object(BattleObject *battle_object_addr);
/* generated wrapper: sub_803A85C calls its typed function reset_battle_object directly (C values, no guest registers) */
static inline void call_sub_803A85C(BattleObject *battle_object_addr) {
    reset_battle_object(battle_object_addr);
}

CurDoneResult mark_battle_obj_cur_done(BattleObject *obj, u32 sound_arg);
/* generated wrapper: markBattleObjCurDone_803ABDC calls its typed function mark_battle_obj_cur_done directly (C values, no guest registers) */
static inline void call_markBattleObjCurDone_803ABDC(u32 sound_arg, u32 obj) {
    mark_battle_obj_cur_done(G(BattleObject, obj), sound_arg);
}

/* Shop buy menu confirm on a battle object. If the buy count (the CurAnim byte
 * in this object's data) is below the limit (the HP halfword), play the menu
 * select sound, clear the panel flag, append the shop script entry and reset
 * the object's pose. Otherwise mark the object's current action done.
 * Returns the object, which is left as it was on entry. */
static BattleObject *shop_buy_menu_confirm(u32 menu_arg, BattleObject *obj) {
    u8 count = obj->CurAnim;
    u16 limit = obj->HP;

    if (count < limit) {
        call_PlaySoundEffect_shopBuyMenu_confirm_803ABB4(SOUND_MENU_SELECT, menu_arg);
        obj->PanelY = 0;
        u32 obj_addr = call_sub_803BF70_shopBuyMenu_confirm_803ABB4(SHOP_CONFIRM_SCRIPT_ROW, SHOP_CONFIRM_SCRIPT_COL, (uintptr_t)obj);
        call_sub_803A85C(G(BattleObject, obj_addr));
    } else {
        call_markBattleObjCurDone_803ABDC(menu_arg, (uintptr_t)obj);
    }
    return obj;
}

/* shopBuyMenu_confirm_803ABB4(r2, r5) -> r5 (r10 is left by the callees) */
Next shopBuyMenu_confirm_803ABB4(void) {
    R5 = (u32)(uintptr_t)shop_buy_menu_confirm(R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── markBattleObjCurDone_803ABDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { bool c; bool v; } call_PlaySoundEffect_result_markBattleObjCurDone_803ABDC;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_markBattleObjCurDone_803ABDC call_PlaySoundEffect_markBattleObjCurDone_803ABDC(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_markBattleObjCurDone_803ABDC){ (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

/* markBattleObjCurDone_803ABDC: 0803ABDC-0803ABF4 THUMB, bn6f asm03_1_1.s:4451
 * Marks a battle object's current move as done. If the object is not already
 * marked (state byte is not the "done" state), it plays the cursor-move sound,
 * clears the panel Y byte, and sets the state to "done".
 * Returns the "done" state value on both paths. */

enum {
    BATTLE_OBJ_STATE_CUR_DONE = 0x3F,
};

#define FLAG_OPERAND_SIGN_BIT 0x80000000u

/* Result: the done state, plus two operands whose CMP leaves the flags the original leaves. */

CurDoneResult mark_battle_obj_cur_done(BattleObject *obj, u32 sound_arg) {
    CurDoneResult out;
    out.doneState = BATTLE_OBJ_STATE_CUR_DONE;

    /* Already marked done: the original's CMP gives Z=1, N=0, C=1, V=0. */
    if (obj->CurState == BATTLE_OBJ_STATE_CUR_DONE) {
        out.flagOperandA = BATTLE_OBJ_STATE_CUR_DONE;
        out.flagOperandB = BATTLE_OBJ_STATE_CUR_DONE;
        return out;
    }

    call_PlaySoundEffect_result_markBattleObjCurDone_803ABDC snd = call_PlaySoundEffect_markBattleObjCurDone_803ABDC(SOUND_CUR_MOVE_80, sound_arg);

    obj->PanelY = 0;
    obj->CurState = BATTLE_OBJ_STATE_CUR_DONE;

    /* The final MOVS of the done state leaves N=0, Z=0. C and V are still the ones
     * PlaySoundEffect left behind, so pick CMP operands that reproduce them. */
    if (snd.c) {
        if (snd.v) {
            out.flagOperandA = FLAG_OPERAND_SIGN_BIT;   /* C=1, V=1 */
            out.flagOperandB = 1;
        } else {
            out.flagOperandA = 1;                       /* C=1, V=0 */
            out.flagOperandB = 0;
        }
    } else {
        if (snd.v) {
            /* C=0, V=1 with N=0, Z=0 cannot be produced by CMP. Falls back to C=1, V=1.
             * Verify that PlaySoundEffect never ends in this state. */
            out.flagOperandA = FLAG_OPERAND_SIGN_BIT;
            out.flagOperandB = 1;
        } else {
            out.flagOperandA = 0;                       /* C=0, V=0 */
            out.flagOperandB = FLAG_OPERAND_SIGN_BIT + 1;
        }
    }
    return out;
}

/* markBattleObjCurDone_803ABDC(r2 = sound arg, r5 = battle object) -> r0 = done state */
Next markBattleObjCurDone_803ABDC(void) {
    CurDoneResult res = mark_battle_obj_cur_done(G(BattleObject, R5), R2);
    R0 = res.doneState;
    SET_FLAGS_CMP(res.flagOperandA, res.flagOperandB);
    RETURN_TO_CALLER();
}

/* ── battle_playCursorMoveSfxAndMarkSlot_803ABF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_sub_803ABF4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_803ABF4 call_PlaySoundEffect_sub_803ABF4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_803ABF4){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of battle_playCursorMoveSfxAndMarkSlot_803ABF4: the registers it leaves behind for its caller. */
typedef struct {
    u32 r5;
    u32 r10;
} SoundMarkResult;

/* Play the current-move sound, then write 0x3F at offset 8 of the object
 * the sound routine returns in r5. The write uses the r5 that the callee
 * leaves, as the original does. */
static SoundMarkResult play_move_sound_and_mark(u32 arg2) {
    call_PlaySoundEffect_result_sub_803ABF4 snd = call_PlaySoundEffect_sub_803ABF4(SOUND_CUR_MOVE_80, arg2);
    ST8(snd.r5 + 8, 0x3F);
    SoundMarkResult result = { snd.r5, snd.r10 };
    return result;
}

/* battle_playCursorMoveSfxAndMarkSlot_803ABF4(r2 = arg2, r5 = object) -> r5, r10
 * The caller's r5 is not read: the callee's r5 is the one that is used. */
Next battle_playCursorMoveSfxAndMarkSlot_803ABF4(void) {
    SoundMarkResult result = play_move_sound_and_mark(R2);
    R5 = result.r5;
    R10 = result.r10;
    RETURN_TO_CALLER();
}

/* ── submenu_tryExit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_chatbox_stackPop_result_submenu_tryExit;
/* register form: generated wrapper: chatbox_stackPop has no typed C interface yet */
static inline call_chatbox_stackPop_result_submenu_tryExit call_chatbox_stackPop_submenu_tryExit(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_stackPop);
    return (call_chatbox_stackPop_result_submenu_tryExit){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { bool c; bool v; } call_PlaySoundEffect_result_submenu_tryExit;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_submenu_tryExit call_PlaySoundEffect_submenu_tryExit(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_submenu_tryExit){ (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

u32 reset_object_state_sub_803A86A(u32 object);
typedef struct { u32 result; bool z; bool n; } call_sub_803A86A_result;
/* generated wrapper: sub_803A86A calls its typed function reset_object_state_sub_803A86A directly (C values, no guest registers) */
static inline call_sub_803A86A_result call_sub_803A86A(u32 object) {
    u32 result = reset_object_state_sub_803A86A(object);
    return (call_sub_803A86A_result){ result, result == 0, (s32)result < 0 };
}

/* submenu_tryExit: 0803AD04-0803AD20 THUMB, bn6f asm03_1_1.s:4811
 *
 * If chatbox_stackPop reports nothing to pop (Z set), the flags and r0 are
 * left as that call left them. Otherwise the exit sound plays, the menu's
 * flag byte at +0x13 is cleared, and sub_803A86A runs. Its r0 is the result.
 *
 * The flags come from a two-step set: a CMP whose operands give C and V, then
 * an NZ set that fixes Z and N. Assumes SET_FLAGS_NZ leaves C and V unchanged,
 * as MOVS does. */

/* What submenu_tryExit leaves in r0 and in the flags. */
typedef struct {
    u32 r0;
    u32 cmp_a, cmp_b;   /* SET_FLAGS_CMP operands that produce C and V */
    u32 nz_value;       /* SET_FLAGS_NZ operand that produces Z and N */
} SubmenuExitResult;

/* Pick CMP operands whose result has the wanted C (no borrow) and V (signed
 * overflow). The Z and N from this CMP are overwritten by the NZ set. */
static void cmp_operands_for_cv(bool c, bool v, u32 *a, u32 *b) {
    if (c && !v) {
        *a = 5;  *b = 3;               /* 5 - 3: no borrow, no overflow */
    } else if (c && v) {
        *a = 0x80000000u; *b = 1;      /* -2^31 - 1: no borrow, overflow */
    } else if (!c && v) {
        *a = 0x7FFFFFFFu; *b = 0xFFFFFFFFu;  /* borrow, overflow */
    } else {
        *a = 0; *b = 0x80000001u;      /* borrow, no overflow */
    }
}

static SubmenuExitResult pack_result(u32 r0, bool z, bool n, bool c, bool v) {
    SubmenuExitResult res;
    res.r0 = r0;
    cmp_operands_for_cv(c, v, &res.cmp_a, &res.cmp_b);
    /* Z set means N is clear for a flag-setting result. */
    if (z)
        res.nz_value = 0;
    else if (n)
        res.nz_value = 0x80000000u;
    else
        res.nz_value = 1;
    return res;
}

static SubmenuExitResult submenu_tryExit_impl(u32 menu) {
    /* Nothing to pop: return as chatbox_stackPop left it. */
    call_chatbox_stackPop_result_submenu_tryExit pop = call_chatbox_stackPop_submenu_tryExit(0x11, 0x90, menu);
    if (pop.z)
        return pack_result(pop.r0, pop.z, pop.n, pop.c, pop.v);

    /* Clear the menu's flag byte, play the exit sound, then run the cleanup. */
    ST8(menu + 0x13, 0);
    call_PlaySoundEffect_result_submenu_tryExit sound = call_PlaySoundEffect_submenu_tryExit(SOUND_EXIT_SUBMENU, pop.r2);
    call_sub_803A86A_result menu_exit = call_sub_803A86A(menu);

    /* Z and N come from sub_803A86A; C and V come from PlaySoundEffect. */
    return pack_result(menu_exit.result, menu_exit.z, menu_exit.n, sound.c, sound.v);
}

/* sub_803A86A's caller contract: r5 -> r0, flags */
Next submenu_tryExit(void) {
    SubmenuExitResult res = submenu_tryExit_impl(R5);
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    SET_FLAGS_NZ(res.nz_value);
    RETURN_TO_CALLER();
}

/* ── chipSelect_dispatchState_803AD20 ── */
/* Battle-object state byte (obj+8) selects one of eight handlers in the
 * table at A_off_803AD60. These seven states map to slots 0..6 in order;
 * any other state uses the last slot (7). */
static const u8 chip_dispatch_states[7] = { 0x3F, 0x40, 0x3C, 0x3A, 0x3B, 0x3D, 0x3E };
#define CHIP_DISPATCH_DEFAULT_SLOT 7

/* Byte offset into the handler table for a state: 4 * matching index. */
static u32 chip_dispatch_slot_offset(u8 state) {
    for (u32 i = 0; i < 7; i++) {
        if (state == chip_dispatch_states[i])
            return i * 4;
    }
    return CHIP_DISPATCH_DEFAULT_SLOT * 4;
}

/* Calls the handler at handler_address. R0 is the handler address and R1
 * the slot offset, as the original leaves them before its bx. */
static void call_chip_dispatch_handler(u32 handler_address, u32 slot_offset) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_address);
}

/* Looks up the handler for this battle object's state and runs it. */
static void dispatch_chip_state(u32 battle_object) {
    u8 state = LD8(battle_object + 8);
    u32 slot_offset = chip_dispatch_slot_offset(state);
    u32 handler_address = off_803AD60[slot_offset / sizeof(*off_803AD60)];
    call_chip_dispatch_handler(handler_address, slot_offset);
}

/* chipSelect_dispatchState_803AD20(r5 = battle object) */
Next chipSelect_dispatchState_803AD20(void) {
    dispatch_chip_state(R5);
    RETURN_TO_CALLER();
}

/* ── handleMenuAction90_803AD80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scan_list_terminator(u32 base, u32 offset);
/* generated wrapper: sub_803C248 calls its typed function scan_list_terminator directly (C values, no guest registers) */
static inline bool call_sub_803C248_handleMenuAction90_803AD80(u32 offset, u32 base) {
    u32 result = scan_list_terminator(base, offset);
    return result == 0;
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_handleMenuAction90_803AD80;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_handleMenuAction90_803AD80 call_PlaySoundEffect_handleMenuAction90_803AD80(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_handleMenuAction90_803AD80){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_803BB2C_result_handleMenuAction90_803AD80;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_sub_803BB2C_result_handleMenuAction90_803AD80 call_sub_803BB2C_handleMenuAction90_803AD80(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_sub_803BB2C_result_handleMenuAction90_803AD80){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void copy_and_blank_trailing(u32 base, u32 src_offset, u32 dest_offset, u32 byte_count);
/* generated wrapper: sub_803C0F6 calls its typed function copy_and_blank_trailing directly (C values, no guest registers) */
static inline u32 call_sub_803C0F6_handleMenuAction90_803AD80(u32 src_offset, u32 dest_offset, u32 byte_count, u32 base) {
    copy_and_blank_trailing(base, src_offset, dest_offset, byte_count);
    return base;
}

/* Menu action 0x90 (jack in). If the check passes, play the select sound, run the
 * follow-up step, and set the menu state to 0x34. Otherwise play the refusal sound,
 * run the follow-up step, and set the menu state to 0x38. */
static void handle_menu_action_90(u32 sound_arg_r2, u32 menu_r5) {
    bool check = call_sub_803C248_handleMenuAction90_803AD80(0x90, menu_r5);

    if (!check) {
        /* Jack-in refused: play the error sound and mark the menu entry */
        call_PlaySoundEffect_result_handleMenuAction90_803AD80 snd = call_PlaySoundEffect_handleMenuAction90_803AD80(SOUND_CANT_JACK_IN, sound_arg_r2);
        call_sub_803BB2C_result_handleMenuAction90_803AD80 bb = call_sub_803BB2C_handleMenuAction90_803AD80(0x15, snd.r4, snd.r5);
        ST8(bb.r5 + 1, 0x38);
        return;
    }

    /* Jack-in accepted: play the select sound and mark the menu entry */
    call_PlaySoundEffect_result_handleMenuAction90_803AD80 snd = call_PlaySoundEffect_handleMenuAction90_803AD80(SOUND_MENU_SELECT, sound_arg_r2);
    call_sub_803BB2C_result_handleMenuAction90_803AD80 bb = call_sub_803BB2C_handleMenuAction90_803AD80(0x17, snd.r4, snd.r5);
    u32 pos = call_sub_803C0F6_handleMenuAction90_803AD80(0x90, 0xD0, 0x20, bb.r5);
    ST8(pos + 1, 0x34);
}

/* handleMenuAction90_803AD80: inputs r2 r5, no register results.
 * The callees' returned registers (r10 included) are left by their wrappers. */
Next handleMenuAction90_803AD80(void) {
    handle_menu_action_90(R2, R5);
    RETURN_TO_CALLER();
}

/* ── submenu_showScriptAndSetPhase2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_showScriptAndSetPhase2C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 read_status_byte(void);
/* generated wrapper: submenu_readResultFlagByte_803C3E0 calls its typed function read_status_byte directly (C values, no guest registers) */
static inline bool call_submenu_readResultFlagByte_803C3E0(void) {
    u32 result = read_status_byte();
    return result == 0;
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result call_chatbox_dispatchNetworkScript_803BB2C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Menu action: play the select sound, pick a network script from the result flag,
 * dispatch it, then close the menu (clear the byte at +3 and set the phase byte at +1 to 0x2C).
 * Returns 0x2C, which the adapter writes to r0. */
static u32 show_script_and_set_phase_2C(u32 r2_in, u32 menu_r5) {
    call_PlaySoundEffect_submenu_showScriptAndSetPhase2C(SOUND_MENU_SELECT, r2_in);

    /* Default script is 0x1B; use 0x19 when the result flag is not zero. */
    u32 script_id = 0x1B;
    if (!call_submenu_readResultFlagByte_803C3E0())
        script_id = 0x19;

    /* The dispatch call clobbers r5, so the menu pointer is the one it returns. */
    call_chatbox_dispatchNetworkScript_803BB2C_result dispatch =
        call_chatbox_dispatchNetworkScript_803BB2C(script_id, script_id, menu_r5);
    u32 menu = dispatch.r5;

    ST8(menu + 3, 0);
    ST8(menu + 1, 0x2C);
    return 0x2C;
}

/* sub_803ADB8(r2, r5) -> r0; the original pops r4-r7 and lr back to their entry values.
 * C and V come from the dispatch call's last flag-setting instruction and are left as they are. */
Next submenu_showScriptAndSetPhase2C(void) {
    u32 r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7, lr_in = LR;
    R0 = show_script_and_set_phase_2C(R2, r5_in);
    SET_FLAGS_NZ(R0);
    R4 = r4_in, R5 = r5_in, R6 = r6_in, R7 = r7_in, LR = lr_in;   /* restore what the original pops */
    RETURN_TO_CALLER();
}

/* ── menuSelectNextElement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scan_entry_list(u32 base, u32 countOffset, u32 listOffset);
/* generated wrapper: sub_803C040 calls its typed function scan_entry_list directly (C values, no guest registers) */
static inline u32 call_sub_803C040_menuSelectNextElement(u32 countOffset, u32 listOffset, u32 base) {
    scan_entry_list(base, countOffset, listOffset);
    return base;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_menuSelectNextElement(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ClearSelectionResult clear_element_selection(u32 menu, u32 r2);
/* generated wrapper: menuClearElementSelection calls its typed function clear_element_selection directly (C values, no guest registers) */
static inline u32 call_menuClearElementSelection_menuSelectNextElement(u32 r2, u32 menu) {
    return clear_element_selection(menu, r2).selection;
}

/* menuSelectNextElement: move the menu cursor to the next element.
 * If that would step past the last element, clear the selection instead.
 * Returns SOUND_CUR_MOVE_80 on the advance path (the value r0 holds after
 * PlaySoundEffect), or menuClearElementSelection's r0 on the other path. */
static u32 menu_select_next_element(u32 r2, u32 element) {
    u32 next_index = LD8(element + 0x11) + 1;
    u32 last_index = LD16(element + 0x26);

    if ((s32)next_index > (s32)last_index)
        return call_menuClearElementSelection_menuSelectNextElement(r2, element);

    ST8(element + 0x11, next_index);

    /* sub_803C040 hands back the element pointer in r5; use the returned value. */
    u32 element_after_move = call_sub_803C040_menuSelectNextElement(0x11, 0x90, element);
    ST8(element_after_move + 0x13, 0);

    call_PlaySoundEffect_menuSelectNextElement(SOUND_CUR_MOVE_80, r2);
    return SOUND_CUR_MOVE_80;
}

/* Flags and r1-r3, r10 come from the last callee, which the wrapper call already left in place. */
Next menuSelectNextElement(void) {
    R0 = menu_select_next_element(R2, R5);
    RETURN_TO_CALLER();
}

/* ── submenu_moveCursorBack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address, u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u32 call_chatbox_reclaimFreeListTail_803C0BE_submenu_moveCursorBack(u32 count_index, u32 list_offset, u32 chatbox) {
    reclaim_free_list_tail(G(u8, chatbox), count_index, G(u8, chatbox + list_offset), chatbox + list_offset, list_offset);
    return chatbox;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { bool z; bool n; bool c; bool v; } call_PlaySoundEffect_result_submenu_moveCursorBack;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_submenu_moveCursorBack call_PlaySoundEffect_submenu_moveCursorBack(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_submenu_moveCursorBack){ (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

/* Operands a, b of a CMP a, b that leave N, Z, C, V as given. Of the 16
 * flag combinations, only the ones listed here can come out of a CMP. The
 * n0 c0 v1 and n1 c1 v1 combinations cannot occur, so their fallback is
 * never used. */
typedef struct { u32 a; u32 b; } CmpOperands;

static CmpOperands cmp_operands_for_flags(bool z, bool n, bool c, bool v) {
    CmpOperands ops;
    if (z) {
        ops.a = 0; ops.b = 0;                  /* 0 - 0: Z=1 C=1 V=0 N=0 */
    } else if (!n && !c && !v) {
        ops.a = 0; ops.b = 0x80000001u;        /* result 0x7FFFFFFF */
    } else if (!n && c && !v) {
        ops.a = 5; ops.b = 3;                  /* result 2 */
    } else if (!n && c && v) {
        ops.a = 0x80000000u; ops.b = 1;        /* result 0x7FFFFFFF, overflow */
    } else if (n && !c && !v) {
        ops.a = 0; ops.b = 1;                  /* result -1 (also the SUBS 0 - 1 case) */
    } else if (n && !c && v) {
        ops.a = 0; ops.b = 0x80000000u;        /* result 0x80000000, overflow */
    } else if (n && c && !v) {
        ops.a = 0xFFFFFFFBu; ops.b = 3;        /* result -8 */
    } else {
        ops.a = 0; ops.b = 0x80000001u;        /* impossible combination */
    }
    return ops;
}

typedef struct { u32 r0; CmpOperands flags; } MoveCursorBackResult;

/* Moves the submenu cursor up one row unless it is already on the top row.
 * sound_r2 is the r2 value passed on to PlaySoundEffect. */
static MoveCursorBackResult submenu_move_cursor_back(u32 menu, u32 sound_r2) {
    MoveCursorBackResult res;
    u32 cursor;
    s32 new_cursor;
    u32 chatbox;
    call_PlaySoundEffect_result_submenu_moveCursorBack sound;

    cursor = LD8(menu + 0x11);
    new_cursor = cursor - 1;

    if (new_cursor < 0) {
        /* Already on the top row: r0 holds -1 and the flags are those of 0 - 1. */
        res.r0 = new_cursor;
        res.flags = cmp_operands_for_flags(false, true, false, false);
        return res;
    }

    ST8(menu + 0x11, new_cursor);

    chatbox = call_chatbox_reclaimFreeListTail_803C0BE_submenu_moveCursorBack(0x11, 0x90, menu);
    ST8(chatbox + 0x13, 0);

    /* PlaySoundEffect leaves r0 as it was passed in. Its flags are the
     * ones the original leaves behind, so reproduce them. */
    sound = call_PlaySoundEffect_submenu_moveCursorBack(SOUND_CUR_MOVE_80, sound_r2);
    res.r0 = SOUND_CUR_MOVE_80;
    res.flags = cmp_operands_for_flags(sound.z, sound.n, sound.c, sound.v);
    return res;
}

/* submenu_moveCursorBack (0x0803AE78): r2 r5 lr -> r0 and the flags */
Next submenu_moveCursorBack(void) {
    MoveCursorBackResult res = submenu_move_cursor_back(R5, R2);
    R0 = res.r0;
    SET_FLAGS_CMP(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── menuSelectElement_803AE98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_menuSelectElement_803AE98(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void store_table_value_sub_803BF70(u32 base, u32 slot, u32 dest_offset);
/* generated wrapper: sub_803BF70 calls its typed function store_table_value_sub_803BF70 directly (C values, no guest registers) */
static inline u32 call_sub_803BF70(u32 slot, u32 dest_offset, u32 base) {
    store_table_value_sub_803BF70(base, slot, dest_offset);
    return base;
}

u32 mark_turn_completed(BattleObject *object_addr);
/* generated wrapper: battle_markTurnCompleted_803A878 calls its typed function mark_turn_completed directly (C values, no guest registers) */
static inline void call_sub_803A878(BattleObject *object_addr) {
    mark_turn_completed(object_addr);
}

ClearSelectionResult clear_element_selection(u32 menu, u32 r2);
/* generated wrapper: menuClearElementSelection calls its typed function clear_element_selection directly (C values, no guest registers) */
static inline void call_menuClearElementSelection(u32 r2, u32 menu) {
    clear_element_selection(menu, r2);
}

enum {
    MENU_SELECT_SUBWINDOW = 0x11,
    MENU_SELECT_SUBWINDOW_ENTRY_ID = 0x90
};

/* menuSelectElement_803AE98: select action for a menu element.
 * If the element's index is still below its count, play the select sound,
 * clear the flag, then run the two follow-up steps on the element.
 * Otherwise clear the element's selection instead.
 * element_addr is the guest address of element; returns the element address
 * the caller is left with. */
static u32 select_menu_element(u32 aux, BattleObject *element, u32 element_addr) {
    u8 index = element->CurAnimCopy;
    u16 count = element->MaxHP;

    if (index >= count) {
        call_menuClearElementSelection(aux, element_addr);
        return element_addr;
    }

    call_PlaySoundEffect_menuSelectElement_803AE98(SOUND_MENU_SELECT, aux);
    element->PanelY = 0;
    element_addr = call_sub_803BF70(MENU_SELECT_SUBWINDOW, MENU_SELECT_SUBWINDOW_ENTRY_ID, element_addr);
    call_sub_803A878(G(BattleObject, element_addr));
    return element_addr;
}

/* menuSelectElement_803AE98(r2 = aux, r5 = element) -> r5 */
Next menuSelectElement_803AE98(void) {
    R5 = select_menu_element(R2, G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── menuClearElementSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { bool c; bool v; } call_PlaySoundEffect_result_menuClearElementSelection;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_menuClearElementSelection call_PlaySoundEffect_menuClearElementSelection(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_menuClearElementSelection){ (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

enum {
    MENU_SELECTION_OFFSET = 0x08,        /* byte: selected element, or NONE */
    MENU_SELECTION_AUX_OFFSET = 0x13,    /* byte: reset along with the selection */
    MENU_ELEMENT_NONE = 0x3F
};


/* Encode a C/V flag pair as an operand: adding it to itself yields exactly those flags. */
static u32 carry_overflow_operand(bool c, bool v) {
    return (c << 31) | ((c ^ v) << 30);
}

/* Cancel the menu's current element selection, with a cursor sound.
 * Does nothing if no element is selected. */
ClearSelectionResult clear_element_selection(u32 menu, u32 r2) {
    ClearSelectionResult result;
    result.selection = MENU_ELEMENT_NONE;

    if (LD8(menu + MENU_SELECTION_OFFSET) == MENU_ELEMENT_NONE) {
        /* flags of the "already empty" comparison: equal, so Z and C set, V clear */
        result.nzValue = 0;
        result.carryOverflow = carry_overflow_operand(true, false);
        return result;
    }

    call_PlaySoundEffect_result_menuClearElementSelection sound = call_PlaySoundEffect_menuClearElementSelection(SOUND_CUR_MOVE_80, r2);

    ST8(menu + MENU_SELECTION_AUX_OFFSET, 0);
    ST8(menu + MENU_SELECTION_OFFSET, MENU_ELEMENT_NONE);

    /* N/Z come from loading NONE; C/V are whatever the sound call left */
    result.nzValue = MENU_ELEMENT_NONE;
    result.carryOverflow = carry_overflow_operand(sound.c, sound.v);
    return result;
}

/* menuClearElementSelection(r5 = menu state, r2 = passed to PlaySoundEffect) */
Next menuClearElementSelection(void) {
    ClearSelectionResult result = clear_element_selection(R5, R2);
    R0 = result.selection;
    SET_FLAGS_ADD(result.carryOverflow, result.carryOverflow); /* C and V */
    SET_FLAGS_NZ(result.nzValue);                              /* then N and Z */
    RETURN_TO_CALLER();
}

/* ── playCurMoveSfxAndMarkObject_803AED8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_803AED8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* playCurMoveSfxAndMarkObject_803AED8: play the cursor-move sound effect, then store 0x3F at byte +8 of the object in r5.
 * r2 is forwarded to PlaySoundEffect. r5 and r10 are unchanged on return. */
static void play_cursor_move_and_mark(u32 sound_arg, u32 object) {
    call_PlaySoundEffect_sub_803AED8(SOUND_CUR_MOVE_80, sound_arg);
    ST8(object + 8, 0x3F);
}

/* playCurMoveSfxAndMarkObject_803AED8(r2 = sound arg, r5 = object) */
Next playCurMoveSfxAndMarkObject_803AED8(void) {
    play_cursor_move_and_mark(R2, R5);
    RETURN_TO_CALLER();
}

/* ── submenu_chipSelectCursorMove ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r10; } call_PlaySoundEffect_result_submenu_chipSelectCursorMove;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_chipSelectCursorMove call_PlaySoundEffect_submenu_chipSelectCursorMove(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_chipSelectCursorMove){ R2, R3, R4, R10 };
}

/* GBA key bits as they appear in the joypad words */
#define KEY_A       0x001
#define KEY_B       0x002
#define KEY_START   0x008
#define KEY_RIGHT   0x010
#define KEY_LEFT    0x020
#define KEY_UP      0x040
#define KEY_DOWN    0x080
#define KEY_R       0x100
#define KEY_L       0x200
#define KEY_DPAD    (KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN)

/* Joypad struct words read here (offsets as in the original) */
#define JOYPAD_WORD_START_CHECK 2   /* word tested for START */
#define JOYPAD_WORD_PRESSED     4   /* word tested for every other key */

/* Chip select submenu cursor fields */
#define CHIPSEL_CURSOR      8
#define CHIPSEL_PREV_CURSOR 9

/* Action reported to the caller */
enum {
    CHIPSEL_ACTION_NONE  = 0,
    CHIPSEL_ACTION_B     = 1,
    CHIPSEL_ACTION_A     = 2,
    CHIPSEL_ACTION_START = 3,
    CHIPSEL_ACTION_R     = 4,
    CHIPSEL_ACTION_L     = 5,
};

/* Navigation table column per direction: up, down, left, right */
enum { DIR_UP = 0, DIR_DOWN = 1, DIR_LEFT = 2, DIR_RIGHT = 3 };

typedef struct {
    u32 action;  /* r0 / r4 on return */
    u32 r3;      /* r3 on return */
} ChipSelectCursorResult;

/* Play the cursor-move sound; returns r3 as the sound routine leaves it. */
static u32 play_cursor_move_sound(u32 r2, u32 r3) {
    /* register form: PlaySoundEffect leaves r3 as it found it when it returns
     * early, and callers of this function read r3, so r3 must hold the same
     * value at the call as in the original */
    R3 = r3;
    return call_PlaySoundEffect_submenu_chipSelectCursorMove(SOUND_MENU_CUR_MOVE, r2).r3;
}

/* Process one frame of chip select input.
 * Remembers the current cursor, then checks B, A, START, R, L in that order
 * and reports the first one found. With none of those, a d-pad press moves the
 * cursor through the navigation table chosen by layout. A move plays the
 * cursor sound. */
static ChipSelectCursorResult chip_select_cursor_move(u32 layout, u32 r2, u32 menu,
                                                      Toolkit *toolkit) {
    ChipSelectCursorResult res;
    Joypad *joypad = toolkit->JoypadPtr;
    u32 startWord = joypad->Pressed;
    u32 pressed = joypad->LowSensitivityHeld;
    u32 action = CHIPSEL_ACTION_NONE;
    u32 r3 = startWord;

    ST8(menu + CHIPSEL_PREV_CURSOR, LD8(menu + CHIPSEL_CURSOR));

    if (pressed & KEY_B) {
        action = CHIPSEL_ACTION_B;
    } else if (pressed & KEY_A) {
        action = CHIPSEL_ACTION_A;
    } else if (startWord & KEY_START) {
        action = CHIPSEL_ACTION_START;
    } else if (pressed & KEY_R) {
        action = CHIPSEL_ACTION_R;
    } else if (pressed & KEY_L) {
        action = CHIPSEL_ACTION_L;
    } else if (pressed & KEY_DPAD) {
        u32 dir;
        if (pressed & KEY_UP)
            dir = DIR_UP;
        else if (pressed & KEY_DOWN)
            dir = DIR_DOWN;
        else if (pressed & KEY_LEFT)
            dir = DIR_LEFT;
        else
            dir = DIR_RIGHT;

        /* each cursor slot has 4 neighbours: up, down, left, right */
        u32 table = off_803B054[layout];
        u32 cursor = LD8(menu + CHIPSEL_CURSOR);
        ST8(menu + CHIPSEL_CURSOR, LD8(table + cursor * 4 + dir));
        r3 = dir;
    }

    if (LD8(menu + CHIPSEL_CURSOR) != LD8(menu + CHIPSEL_PREV_CURSOR))
        r3 = play_cursor_move_sound(r2, r3);

    res.action = action;
    res.r3 = r3;
    return res;
}

/* submenu_chipSelectCursorMove(r0 = layout, r2, r5 = menu, r10 = toolkit)
 *   -> r0 = action, r3, flags from "adds r0, r4, #0; tst r0, r0" */
Next submenu_chipSelectCursorMove(void) {
    ChipSelectCursorResult res = chip_select_cursor_move(R0, R2, R5, G(Toolkit, R10));
    R0 = res.action;
    R3 = res.r3;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_803B522 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r9, r10, r11, r12; } call_sub_8045FC6_result;
/* register form: generated wrapper: sub_8045FC6 has no typed C interface yet */
static inline call_sub_8045FC6_result call_sub_8045FC6(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_8045FC6);
    return (call_sub_8045FC6_result){ R1, R2, R3, R9, R10, R11, R12 };
}

/* sub_803B522: stores three arguments and the caller's r8 into the toolkit state, then calls
 * one of two callees with values from a 16-byte script table entry chosen by index. */

#define SCRIPT_ENTRY_SIZE 0x10
#define SCRIPT_FAST_LIMIT 0xA   /* indices at or above this use the loc_8045FE4 path */

/* register form: loc_8045FE4 has no generated wrapper, so the arguments are placed in the
 * registers and the call is made directly. Its results stay in the registers. */
static void call_loc_8045FE4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0; R1 = a1; R2 = a2; R3 = a3;
    R4 = a4; R5 = a5; R6 = a6; R7 = a7;
    GUEST_CALL(loc_8045FE4);
}

/* Stores the toolkit state fields, then calls one of the two callees with the fields of the
 * table entry selected by index. */
static void run_script_entry(Toolkit *toolkit, u32 index, u32 arg1, u32 arg2, u32 arg3, u32 caller_r8) {
    S200A220 *state = toolkit->Unk200a220_Ptr;
    state->Unk_08 = arg1;
    state->Unk_0c = arg2;
    state->Unk_10 = arg3;
    state->Unk_14 = caller_r8;

    /* Table entry: flags = byte0 | (byte3 << 16); byte1 and byte2 are passed as-is. */
    const Rec_byte_803B574 *entry = &byte_803B574[index];
    u32 flags = entry->unk_00 | ((u32)entry->unk_03 << 16);
    u32 byte1 = entry->unk_01;
    u32 byte2 = entry->unk_02;
    u32 word_04 = entry->unk_04;
    u32 word_08 = entry->unk_08;
    u32 word_0C = entry->unk_0C;

    if ((s32)index < SCRIPT_FAST_LIMIT) {
        call_sub_8045FC6(A_TextScript87E36F8, flags, word_04, word_0C,
                         byte1, byte2, A_byte_86ACD60, word_08);
    } else {
        call_loc_8045FE4(A_TextScript87E36F8, flags, word_04, word_0C,
                         byte1, byte2, A_byte_86ACD60, word_08);
    }
}

Next sub_803B522(void) {
    /* The callees overwrite r4..r8 with their own values, so save the entry values and
     * restore them after the call, as the original's pops do. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    run_script_entry(G(Toolkit, R10), R0, R1, R2, R3, saved_r8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    RETURN_TO_CALLER();
}

/* ── battle_loadBackgroundTileBlockByIndex_803B674 ── */
/* battle_loadBackgroundTileBlockByIndex_803B674(r0 = background descriptor index):
 * Sets up one of the game's scrollable backgrounds.  Each 8-byte entry of the
 * ROM table byte_803B6AC describes one background:
 *
 *   +0  u16  first parameter for fillOamTileStripes_8001930 (tile-id base/size)
 *   +2  u8   second parameter for fillOamTileStripes_8001930
 *   +3  u8   j extent (doubled when passed to CopyBackgroundTiles)
 *   +4  u8   i extent (doubled when passed to CopyBackgroundTiles)
 *   +5  u8   j position of the blit inside the 32x32 tile block
 *   +6  u8   i position of the blit inside the 32x32 tile block
 *   +7  u8   which 32x32 tile block to blit into
 *
 * fillOamTileStripes_8001930 fills the EWRAM buffer unk_2030A00 with the tile-id list for
 * this background; CopyBackgroundTiles then writes it into the tile block.
 * r10 also reaches fillOamTileStripes_8001930 and is passed through untouched. */
Next battle_loadBackgroundTileBlockByIndex_803B674(void) {
    u32 savedR4 = R4, savedR5 = R5; /* restored before returning (original push/pop) */

    u32 entry = A_byte_803B6AC + R0 * 8;
    u32 tileIds = A_unk_2030A00;

    u32 param0 = LD16(entry + 0);
    u32 param1 = LD8(entry + 2);
    u32 jSize = LD8(entry + 3);
    u32 iSize = LD8(entry + 4);

    /* Build the tile-id list for this background in unk_2030A00. */
    R0 = param0;
    R1 = param1;
    R2 = jSize;
    R3 = iSize;
    R4 = tileIds;
    GUEST_CALL(fillOamTileStripes_8001930);

    /* Blit the generated tiles into the requested 32x32 tile block. */
    R0 = LD8(entry + 5); /* j */
    R1 = LD8(entry + 6); /* i */
    R2 = LD8(entry + 7); /* which_tile_block_32x32 */
    R3 = tileIds;
    R4 = jSize * 2;
    R5 = iSize * 2;
    GUEST_CALL(CopyBackgroundTiles);

    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── toolkit_blitBgTileTableEntry_803B91C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_8001890_result;
/* register form: generated wrapper: bgTileIdBlit_8001890 has no typed C interface yet */
static inline call_sub_8001890_result call_sub_8001890(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(bgTileIdBlit_8001890);
    return (call_sub_8001890_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Table of 12-byte entries; each entry holds the six arguments for bgTileIdBlit_8001890. */
#define CALL_TABLE_ENTRY_SIZE   12
#define CALL_TABLE_ARG3_PTR      0   /* word: r3 (pointer) */
#define CALL_TABLE_ARG2          4   /* byte: r2 */
#define CALL_TABLE_ARG0          5   /* byte: r0 */
#define CALL_TABLE_ARG1          6   /* byte: r1 */
#define CALL_TABLE_ARG4          7   /* byte: r4 */
#define CALL_TABLE_ARG5          8   /* byte: r5 */

/* Look up the table entry for `index` and call bgTileIdBlit_8001890 with its six
 * arguments. The callee's results stay in the guest registers. */
static void call_table_entry(u32 index) {
    u32 entry = A_off_803B93C + index * CALL_TABLE_ENTRY_SIZE;

    u32 arg0 = LD8(entry + CALL_TABLE_ARG0);
    u32 arg1 = LD8(entry + CALL_TABLE_ARG1);
    u32 arg2 = LD8(entry + CALL_TABLE_ARG2);
    u32 arg3 = LD32(entry + CALL_TABLE_ARG3_PTR);
    u32 arg4 = LD8(entry + CALL_TABLE_ARG4);
    u32 arg5 = LD8(entry + CALL_TABLE_ARG5);

    call_sub_8001890(arg0, arg1, arg2, arg3, arg4, arg5);
}

/* toolkit_blitBgTileTableEntry_803B91C(r0 = table index) -> r0..r3, flags from bgTileIdBlit_8001890.
 * The original pops r4, r5 and lr back off the stack, so restore them. */
Next toolkit_blitBgTileTableEntry_803B91C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_lr = LR;
    call_table_entry(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── sub_803BA64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_chatbox_copyScriptExpandEndMarkers_result;
/* register form: generated wrapper: chatbox_copyScriptExpandEndMarkers has no typed C interface yet */
static inline call_chatbox_copyScriptExpandEndMarkers_result call_chatbox_copyScriptExpandEndMarkers(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(chatbox_copyScriptExpandEndMarkers);
    return (call_chatbox_copyScriptExpandEndMarkers_result){ R1, R2, R3 };
}

/* Result registers of sub_803BA64: r1..r3 from the callee, r5 as it was on entry. */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
} sub_803BA64_result;

/* Calls chatbox_copyScriptExpandEndMarkers with the fixed frame arguments
 * (0x30, 0x50, 0x20, 0x10). r5 is passed through untouched, since the
 * original restores it on return. */
static sub_803BA64_result copy_chatbox_script_standard_frame(u32 r5_in) {
    call_chatbox_copyScriptExpandEndMarkers_result res =
        call_chatbox_copyScriptExpandEndMarkers(0x30, 0x50, 0x20, 0x10, r5_in);
    sub_803BA64_result out = { res.r1, res.r2, res.r3, r5_in };
    return out;
}

/* sub_803BA64(r5 = r5) -> r1 r2 r3 r5 */
Next sub_803BA64(void) {
    sub_803BA64_result res = copy_chatbox_script_standard_frame(R5);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── sub_803BA74 ── */
/* Chatbox end-marker copy parameters: the script block's base, source offset, destination offset
 * and byte count, as the fixed battle-screen set passes them. */
static const u32 CHATBOX_SCRIPT_BLOCK_BASE = 0x90;
static const u32 CHATBOX_SCRIPT_SRC_OFFSET = 0xB0;
static const u32 CHATBOX_SCRIPT_DEST_OFFSET = 0x20;  /* not a bn6f struct field: destination offset in the script buffer */
static const u32 CHATBOX_SCRIPT_BYTE_COUNT = 0x11;

/* generated wrappers of the game functions it calls (tools/abi/gen.py)
 * The three results are the callee's copy end, scan position and remaining entry count.
 * This wrapper stays register form: its three result values have no typed interface yet,
 * and a plain u32 call would lose two of them. */
typedef struct { u32 dest_end, scan_pos, entries_left; } call_chatbox_copyScriptExpandEndMarkers_result_sub_803BA74;
/* register form: generated wrapper: chatbox_copyScriptExpandEndMarkers has no typed C interface yet */
static inline call_chatbox_copyScriptExpandEndMarkers_result_sub_803BA74 call_chatbox_copyScriptExpandEndMarkers_sub_803BA74(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(chatbox_copyScriptExpandEndMarkers);
    return (call_chatbox_copyScriptExpandEndMarkers_result_sub_803BA74){ R1, R2, R3 };
}

/* Script-copy setup for the chatbox: calls chatbox_copyScriptExpandEndMarkers with the fixed
 * end-marker parameters and the caller's count offset. The callee leaves the count offset
 * unchanged, so it is returned as is; the callee's three results go to *result. */
static u32 copy_chatbox_script_end_markers(u32 count_offset, call_chatbox_copyScriptExpandEndMarkers_result_sub_803BA74 *result) {
    *result = call_chatbox_copyScriptExpandEndMarkers_sub_803BA74(
        CHATBOX_SCRIPT_BLOCK_BASE, CHATBOX_SCRIPT_SRC_OFFSET,
        CHATBOX_SCRIPT_DEST_OFFSET, CHATBOX_SCRIPT_BYTE_COUNT, count_offset);
    return count_offset;
}

/* sub_803BA74: the count offset comes back unchanged; the three callee results are written
 * to the output registers. */
Next sub_803BA74(void) {
    call_chatbox_copyScriptExpandEndMarkers_result_sub_803BA74 res;
    R5 = copy_chatbox_script_end_markers(R5, &res);
    R1 = res.dest_end;
    R2 = res.scan_pos;
    R3 = res.entries_left;
    RETURN_TO_CALLER();
}

/* ── chatbox_copyScriptExpandEndMarkers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_CopyBytes_result_chatbox_copyScriptExpandEndMarkers;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result_chatbox_copyScriptExpandEndMarkers call_CopyBytes_chatbox_copyScriptExpandEndMarkers(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result_chatbox_copyScriptExpandEndMarkers){ R2, R3 };
}

/* Constants of the script text format used by the chatbox. */
#define SCRIPT_TERMINATOR      0xE6   /* ends the expandable run */
#define SCRIPT_END_MARK        0xE5   /* end marker that gets expanded */
#define SCRIPT_EXPAND_LEAD     0xB2   /* byte written before the end marker */

/* Rewrite the E5 end marker at addr as the pair B2 E5. */
static void expand_end_marker(u32 addr) {
    ST8(addr, SCRIPT_EXPAND_LEAD);
    ST8(addr + 1, SCRIPT_END_MARK);
}

/* Copy the script text, then expand the end markers in the copy.
 * Returns the address of the last marker expanded (the original's r1).
 * KNOWN GAP: when no marker is expanded, the original leaves r1 as CopyBytes
 * left it. Typed code cannot read that value, so this port returns dst as a
 * placeholder. Verify this path against the original before relying on it. */
static u32 expand_script_end_markers(u32 base, u32 srcOffset, u32 destOffset,
                                     u32 byteCount, u32 countOffset) {
    u32 dst = base + destOffset;
    u32 lastExpanded = dst;
    s32 pos;
    s32 limit;

    call_CopyBytes_chatbox_copyScriptExpandEndMarkers(base + srcOffset, dst, byteCount);

    /* Find the terminator at even byte offsets. */
    pos = 0;
    while (LD8(dst + pos) != SCRIPT_TERMINATOR)
        pos += 2;

    /* Limit is twice the count byte stored at base + countOffset. */
    limit = LD8(base + countOffset) << 1;

    /* Walk back from the terminator, expanding markers while above the limit. */
    while (pos > limit) {
        s32 prev = pos;
        pos -= 2;
        if (prev < 2)
            break;
        if (LD8(dst + pos) != SCRIPT_END_MARK)
            break;
        expand_end_marker(dst + pos);
        lastExpanded = dst + pos;
    }

    /* Keep walking back to the start of the text, expanding remaining markers. */
    for (;;) {
        s32 prev = pos;
        pos -= 2;
        if (prev < 2)
            return lastExpanded;
        if (LD8(dst + pos) != SCRIPT_END_MARK)
            continue;
        expand_end_marker(dst + pos);
        lastExpanded = dst + pos;
    }
}

/* chatbox_copyScriptExpandEndMarkers(r0 = srcOffset, r1 = destOffset,
 *                                    r2 = byteCount, r3 = countOffset, r5 = base) */
Next chatbox_copyScriptExpandEndMarkers(void) {
    R1 = expand_script_end_markers(R5, R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── sub_803BAE2 ── */
/* sub_803BAE2: 0803BAE2-0803BB2C THUMB
 * Animation-phase step for a battle object.
 * Advances the object's phase counter; when its low 6 bits fall in the
 * "transition" window [0,0x1F], looks up a {base,subIdx} pair from a 2-byte
 * table and rewrites the two-byte sprite record it points to:
 *   record starts with 0xE6 -> {0x25,0xE6}  (stay active)
 *   otherwise               -> {0x9F,0xE5}  (go idle)
 * Outside the window nothing is written and the result is 0x3F.
 *
 * inputs:  table index, battle object pointer
 * outputs: result (record address, sub index, or 0x3F), object pointer unchanged
 */

u32 sub_803BAE2_logic(u32 table_index, BattleObject *obj) {
    /* Table of 2-byte {base_offset, sub_index} pairs in RAM. */
    const Rec_dword_803BB28 *entry = &dword_803BB28[table_index];
    /* Address of the pair's second byte (the sub index). */
    u32 entry_sub_addr = (u32)(uintptr_t)entry + 1;

    /* Advance the phase counter (byte oBattleObject_PanelY is the animation
     * phase in this object) and take its low 6 bits for the window check. */
    u32 incremented = obj->PanelY + 1;
    obj->PanelY = incremented;
    u32 masked = incremented & 0x3F;

    if (masked >= 0x20)
        return 0x3F;  /* outside the transition window */

    /* Resolve the record: obj + base + (obj[sub_idx] << 1). */
    u32 base    = entry->unk_00;
    u32 sub_idx = LD8(entry_sub_addr);
    u32 rec     = (u32)(uintptr_t)obj + base + (LD8((u32)(uintptr_t)obj + sub_idx) << 1);
    /* Address of the record's second byte. */
    u32 rec_second = rec + 1;

    if (LD8(rec) == 0xE6) {
        /* Still active: rewrite to {0x25, 0xE6}; the result is sub_idx. */
        ST8(rec, 0x25);
        ST8(rec_second, 0xE6);
        return sub_idx;
    }

    /* Idle (or first byte != 0xE6): rewrite to {0x9F, 0xE5}; the result is the record address. */
    ST8(rec, 0x9F);
    ST8(rec_second, 0xE5);
    return rec;
}

Next sub_803BAE2(void) {
    R1 = sub_803BAE2_logic(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchNetworkScript_803BB2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_chatbox_runScriptAndSetWhiteDot803FE74_result;
/* register form: generated wrapper: chatbox_runScriptAndSetWhiteDot803FE74 has no typed C interface yet */
static inline call_chatbox_runScriptAndSetWhiteDot803FE74_result call_chatbox_runScriptAndSetWhiteDot803FE74(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScriptAndSetWhiteDot803FE74);
    return (call_chatbox_runScriptAndSetWhiteDot803FE74_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_chatbox_runScript_803FD9C_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result call_chatbox_runScript_803FD9C(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r4; } call_sub_8123360_result;
/* register form: generated wrapper: isPetNaviPresent_8123360 has no typed C interface yet */
static inline call_sub_8123360_result call_sub_8123360(void) {
    GUEST_CALL(isPetNaviPresent_8123360);
    return (call_sub_8123360_result){ R0, R4 };
}

/* Run the chatbox script for the current state, chosen by the main jumptable index.
 * Returns r4 unchanged: the original restores r4 with pop {r4-r7,pc}, and the
 * folder lookup clobbers it, so the adapter writes the entry value back. */
static u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4, u32 r5, Toolkit *toolkit) {
    u8 state = LD8(toolkit->MainJumptableIndexPtr);

    if (state == 0x28 || state == 0x30) {
        /* Connection-request state */
        call_chatbox_runScript_803FD9C(A_TextScriptNetworkRequestConnection87F2A1C, scriptIdx, r4, r5);
    } else if (state == 0x4C) {
        /* Enter-folder-name state: the script depends on the folder index */
        call_sub_8123360_result folder = call_sub_8123360();
        u32 scriptPtr = TextScriptNetworkEnterFolderNamePtrs[folder.r0];
        call_chatbox_runScript_803FD9C(scriptPtr, scriptIdx, folder.r4, r5);
    } else {
        /* Default state */
        call_chatbox_runScriptAndSetWhiteDot803FE74(A_TextScript87E36F8, scriptIdx);
    }
    return r4;
}

/* chatbox_dispatchNetworkScript_803BB2C: picks and runs the chatbox script. The callee wrappers leave
 * r0-r3 and the flags, so only r4 needs writing back. */
Next chatbox_dispatchNetworkScript_803BB2C(void) {
    R4 = run_chatbox_script_for_state(R0, R4, R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battleObject_setUseCounter_803BB7C ── */
/* Store r0 into the object at r5 + 0x28 (word field), then return to the caller.
 * Writes only the one word; no registers or flags change. */
void store_object_field_28(u32 object, u32 value) {
    ST32(object + 0x28, value);
}

/* battleObject_setUseCounter_803BB7C(r0 = value, r5 = object base) -> nothing */
Next battleObject_setUseCounter_803BB7C(void) {
    store_object_field_28(R5, R0);
    RETURN_TO_CALLER();
}

/* ── object_consumeUseCounter_803BB80 ── */
/* Decrement the 32-bit use counter at [r5 + 0x28].
 *
 * If the counter is still positive it is decremented in memory and the
 * function returns 0 ("a use was consumed"); if it is already zero or
 * negative nothing is written back and the function returns 1 ("none left").
 *
 * Flag behaviour of the original: the SUBS r0, #1 that decides the branch
 * sets C/V (and briefly N/Z), then the final MOV r0, #imm on each exit path
 * overwrites N/Z with the returned value while leaving C/V alone. */

DecResult decrement_use_counter(u32 counter_addr) {
    DecResult r;
    u32 counter = LD32(counter_addr);

    r.old = counter;
    if ((s32)counter <= 0) {
        /* Nothing left to consume: leave the counter untouched. */
        r.result = 1;
    } else {
        ST32(counter_addr, counter - 1);
        r.result = 0;
    }
    return r;
}

Next object_consumeUseCounter_803BB80(void) {
    DecResult r = decrement_use_counter(R5 + 0x28);
    R0 = r.result;
    SET_FLAGS_CMP(r.old, 1);   /* C/V exactly as the original's SUBS r0, #1 */
    SET_FLAGS_NZ(r.result);    /* N/Z from the original's final MOV r0, #imm */
    RETURN_TO_CALLER();
}

/* ── submenu_drawOverlayFrameTiles_803BC7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sub_802FE28_result_sub_803BC7C;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sub_802FE28_result_sub_803BC7C call_sub_802FE28_sub_803BC7C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sub_802FE28_result_sub_803BC7C){ R4, R5, R6, R7 };
}

/* Result of submenu_drawOverlayFrameTiles_803BC7C's tile-drawing and counter advance. */
typedef struct {
    u32 final;   /* stored row counter (0 when wrapped, next otherwise) */
    u32 cmp_b;   /* second operand for the flag-setting CMP */
} BC7C_Result;

/* Draw two half-tiles of the element overlay at the current animation frame,
 * then advance the column counter (wraps at 0x18).
 * style (r0): non-zero enables the +5 frame offset once the base frame reaches 0x3C.
 * state (r5): pointer to per-element overlay block (+0x08 frame, +0x0A column index). */
static BC7C_Result draw_overlay_tiles(u32 style, u32 state) {
    u32 frame = LD8(state + 8);

    /* Extended variant only applies when the style flag is set and
     * the frame counter has reached 0x3C (signed cmp: frame is u8 so same as unsigned). */
    if (style != 0 && frame >= 0x3C)
        frame += 5;

    /* Look up the 4-byte tile descriptor for this frame in the overlay palette table. */
    const Rec_byte_803BD18 *desc = &byte_803BD18[frame];

    /* Build tile attribute: 0x9000 | byte[1] | (byte[0] << 16). */
    u32 attr = desc->unk_01 | ((u32)desc->unk_00 << 16);
    u32 tile_left = 0x9000u | attr;

    /* Column x-offset from the per-row table, indexed by counter at +0x0A. */
    u32 row = LD8(state + 0xA);
    u32 col = byte_803BCE4[row];

    /* Draw the left half-tile. */
    call_sub_802FE28_sub_803BC7C(tile_left, col, 0, 0);

    /* Draw the right half-tile: byte[2] adds at bits 16-23, column + 2. */
    u32 tile_right = tile_left + ((u32)desc->unk_02 << 16);
    call_sub_802FE28_sub_803BC7C(tile_right, col + 2u, 0, 0);

    /* Advance the row counter; wrap to 0 at 0x18. */
    u32 next = row + 1u;
    u32 final;
    u32 cmp_b;

    if (next < 0x18) {
        /* blt taken: flags stay from CMP(next, 0x18) → N=1, Z=0, C=0, V=0 */
        final = next;
        cmp_b = 0x18u;
    } else {
        /* blt not taken, then MOV r0, #0 sets N=0 Z=1; C,V from CMP(next,0x18) are 1,0.
         * Reproduce with CMP(0, 0) → N=0, Z=1, C=1, V=0. */
        final = 0;
        cmp_b = 0;
    }
    ST8(state + 0xA, final);

    BC7C_Result res = { .final = final, .cmp_b = cmp_b };
    return res;
}

/* submenu_drawOverlayFrameTiles_803BC7C(r0 = style, r5 = overlay state pointer, lr = caller's LR)
 * → r0 (stored counter), nzcv; r1/r2/r3 and lr left by last call_sub_802FE28_sub_803BC7C. */
Next submenu_drawOverlayFrameTiles_803BC7C(void) {
    BC7C_Result res = draw_overlay_tiles(R0, R5);
    R0 = res.final;
    SET_FLAGS_CMP(res.final, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── battle_runSpriteAnimsAndQueueGfx_803BE30 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r8, r9, r10, r11, r12; } call_sprite_runAnimationScript_result;
/* register form: generated wrapper: sprite_runAnimationScript has no typed C interface yet */
static inline call_sprite_runAnimationScript_result call_sprite_runAnimationScript(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sprite_runAnimationScript);
    return (call_sprite_runAnimationScript_result){ R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result_sub_803BE30;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sub_803BE30 call_QueueEightWordAlignedGFXTransfer_sub_803BE30(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sub_803BE30){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Each 16-byte entry in the table at off_803BE8C is:
 *   +0    first sprite of the animation list
 *   +4    GFX destination (VRAM) base
 *   +8    aux value: r3 for every sprite call, r1 for the GFX transfer
 *   +0xC  GFX transfer size */
#define GFX_TABLE_ENTRY_SIZE    0x10
#define SPRITE_ENTRY_STRIDE     8       /* bytes per sprite in the animation list */
#define SPRITE_FRAME_VRAM_STEP  0x80    /* VRAM advance per sprite */
#define SPRITE_SECOND_BANK      0x2000  /* offset added to the VRAM base for each sprite call */
#define SPRITE_LIST_END_TYPE    0xE6    /* byte at sprite+2 that terminates the list */

/* Runs the animation script of every sprite in the selected list, then queues
 * the GFX transfer for the whole block. */
static void queue_sprite_frames_and_gfx(u32 table_index) {
    const Rec_off_803BE8C *entry = &off_803BE8C[table_index];
    u32 sprite = entry->unk_00;
    u32 gfx_dest = entry->unk_04;
    u32 aux = entry->unk_08;
    u32 gfx_size = entry->unk_0C;
    u32 frame_vram = gfx_dest;

    while (LD8(sprite + 2) != SPRITE_LIST_END_TYPE) {
        call_sprite_runAnimationScript(sprite, 0, frame_vram + SPRITE_SECOND_BANK, aux,
                                       1, 1, A_byte_86ACD60, frame_vram);
        sprite += SPRITE_ENTRY_STRIDE;
        frame_vram += SPRITE_FRAME_VRAM_STEP;
    }

    /* The GFX call's r1-r3 and C/V results are left in the guest registers. */
    call_QueueEightWordAlignedGFXTransfer_sub_803BE30(gfx_dest, aux, gfx_size);
}

/* battle_runSpriteAnimsAndQueueGfx_803BE30(r0 = table index) -> r1 r2 r3 r5 r8-r12, C, V (left by the callees) */
Next battle_runSpriteAnimsAndQueueGfx_803BE30(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    queue_sprite_frames_and_gfx(R0);
    /* register form: the sprite wrapper overwrites r4-r7 with its arguments and the
     * callee's leftovers; the original saves them with push/pop around each call and
     * returns them unchanged, so they are restored here. */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_buildTextRecordTable_803BEC0 ── */
/* Fills the text-record table at A_off_803BF18. Each 8-byte record holds an
 * output pointer (word 0) and a script index (word 1). The script's byte
 * codes are expanded into 8-byte output slots until an 0xE6 end marker. A
 * zero output pointer ends the table. */
void build_text_records(void) {
    const Rec_off_803BF18 *record = off_803BF18;

    while (record->unk_00 != 0) {
        u32 out = record->unk_00;
        /* Script start = base + halfword offset from the offset table. */
        u32 scriptIndex = record->unk_04;
        u32 cursor = A_TextScript87E36F8 + TextScript87E36F8[scriptIndex];

        for (;;) {
            u8 code = LD8(cursor);

            if (code == 0xE6) {            /* end of this script */
                ST8(out + 2, 0xE6);
                break;
            }

            if (code == 0xE4) {            /* two-byte code: E4 xx */
                u8 operand = LD8(cursor + 1);
                ST16(out, 2);
                ST8(out + 2, code);
                ST8(out + 3, operand);
                ST8(out + 4, 0xE6);
                cursor += 2;
            } else {                       /* single-byte code */
                ST16(out, 2);
                ST8(out + 2, code);
                ST8(out + 3, 0xE5);
                ST8(out + 4, 0xE6);
                cursor += 1;
            }
            out += 8;
        }

        record += 1;
    }
}

/* Thin adapter: the function takes no register inputs and produces no
 * register outputs, so r4-r7 are left exactly as the caller set them. */
Next chatbox_buildTextRecordTable_803BEC0(void) {
    build_text_records();
    RETURN_TO_CALLER();
}

/* ── sub_803BF70 ── */
/* Look up a 16-bit value from the table row selected by two header bytes of the
 * object at `base`, store it at (base + dest_offset) indexed by the byte at
 * (base + slot), then advance that index byte by one. */
void store_table_value_sub_803BF70(u32 base, u32 slot, u32 dest_offset) {
    u32 table = A_off_803C208;
    u32 row = LD32(table + LD8(base + 0x12) * 0x10);
    u32 value = LD16(row + LD8(base + 8) * 8 + 2);
    u32 index = LD8(base + slot);

    ST16(index * 2 + base + dest_offset, value);
    /* Re-read the index: the halfword store may have overwritten it. */
    ST8(base + slot, LD8(base + slot) + 1);
}

/* sub_803BF70(r0 = slot, r1 = dest_offset, r5 = base) -> r5 unchanged.
 * r0 and r1 are clobbered; flags are clobbered. */
Next sub_803BF70(void) {
    store_table_value_sub_803BF70(R5, R0, R1);
    RETURN_TO_CALLER();
}

/* ── sub_803C040 ── */
/* Walk a list of 2-byte entries whose count is a byte at base + countOffset.
 * Stop at a 0xE6 terminator or when the count runs out. Each 0xE5 entry is
 * rewritten to 00 E5. Returns the address where the walk stopped.
 * (Original: sub_803C040 with r0 = countOffset, r1 = listOffset, r5 = base.) */
u32 scan_entry_list(u32 base, u32 countOffset, u32 listOffset) {
    s32 limit = LD8(base + countOffset) << 1;   /* two bytes per entry */
    u32 entry = base + listOffset;

    for (s32 done = 0; done < limit; done += 2, entry += 2) {
        u8 kind = LD8(entry);
        if (kind == 0xE6)                 /* terminator: stop without advancing */
            break;
        if (kind == 0xE5) {               /* marked entry: clear it and tag it */
            ST8(entry, 0);
            ST8(entry + 1, 0xE5);
        }
    }
    return entry;
}

/* sub_803C040(r0 = countOffset, r1 = listOffset, r5 = base) -> r3 = stop address.
 * r5 is unchanged, and r0/flags are clobbered, so the adapter writes only r3. */
Next sub_803C040(void) {
    R3 = scan_entry_list(R5, R0, R1);
    RETURN_TO_CALLER();
}

/* ── chatbox_stackPop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address, u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u32 call_chatbox_reclaimFreeListTail_803C0BE_chatbox_stackPop(u32 count_index, u32 list_offset, u32 chatbox) {
    return reclaim_free_list_tail(G(u8, chatbox), count_index, G(u8, chatbox + list_offset), chatbox + list_offset, list_offset).last_cell;
}

/* Script bytes that can sit at the top of a chatbox stack entry. */
enum {
    CHATBOX_ENTRY_EMPTY = 0x00,
    CHATBOX_ENTRY_END_E5 = 0xE5,
    CHATBOX_ENTRY_END_E6 = 0xE6
};

typedef struct {
    u32 popped; /* 0 if the stack had nothing to pop, else 1 */
    u32 r1;     /* left over from reclaiming the free-list tail */
    u32 r2;     /* END_E5 if the top entry was cut short, else unchanged */
} ChatboxStackPopResult;

/* Lower a stack's depth by one, stopping at 0. Returns false if it was already 0. */
static bool chatbox_stack_drop(u32 depthAddr) {
    s32 depth = LD8(depthAddr) - 1;
    bool hadEntry = depth >= 0;

    if (!hadEntry)
        depth = 0;
    ST8(depthAddr, depth);
    return hadEntry;
}

/* Pop one of the chatbox's stacks.
 * depthOffset: offset in the chatbox of the stack's depth byte.
 * stackOffset: offset in the chatbox of the stack's 2-byte entries. */
static ChatboxStackPopResult chatbox_stack_pop(u32 depthOffset, u32 stackOffset,
                                               u32 chatbox, u32 r2) {
    u32 depthAddr = chatbox + depthOffset;
    u32 topEntry = chatbox + stackOffset + LD8(depthAddr) * 2;
    u32 topByte = LD8(topEntry);
    ChatboxStackPopResult result;

    result.popped = 1;
    result.r2 = r2;

    if (topByte == CHATBOX_ENTRY_END_E5 || topByte == CHATBOX_ENTRY_EMPTY ||
        topByte == CHATBOX_ENTRY_END_E6) {
        /* The top entry is already finished: drop it, then reclaim. */
        if (!chatbox_stack_drop(depthAddr))
            result.popped = 0;
        result.r1 = call_chatbox_reclaimFreeListTail_803C0BE_chatbox_stackPop(depthOffset, stackOffset, chatbox);
    } else {
        /* Empty the top entry and end it, reclaim, then drop it. */
        ST8(topEntry, CHATBOX_ENTRY_EMPTY);
        ST8(topEntry + 1, CHATBOX_ENTRY_END_E5);
        result.r2 = CHATBOX_ENTRY_END_E5;
        result.r1 = call_chatbox_reclaimFreeListTail_803C0BE_chatbox_stackPop(depthOffset, stackOffset, chatbox);
        chatbox_stack_drop(depthAddr);
    }

    return result;
}

/* chatbox_stackPop(r0 = depth offset, r1 = stack offset, r5 = chatbox) -> r0 = popped, nz c v */
Next chatbox_stackPop(void) {
    ChatboxStackPopResult result = chatbox_stack_pop(R0, R1, R5, R2);
    R0 = result.popped;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_ADD(result.popped, 0);
    RETURN_TO_CALLER();
}

/* ── chatbox_reclaimFreeListTail_803C0BE ── */
#define CHATBOX_END_MARK  0xE6   /* ends the used part of the list */
#define CHATBOX_FREE_MARK 0xE5   /* marks a reclaimed (free) cell */

enum {
    CHATBOX_CELL_BYTES = 2       /* size of one list cell */
};

/* last_cell: the last reclaimed cell's address, or the list offset if none were reclaimed.
 * list_address: the game address of the list. */

/* Mark the unused cells at the tail of a chatbox list as free, down to the stored entry count. */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list,
                                                u32 list_address, u32 list_offset) {
    ChatboxTailResult res;
    s32 limit = chatbox[count_index] << 1;   /* entry count, in bytes */
    s32 pos = 0;
    u32 last_cell = list_offset;

    /* Find the end marker, stepping one cell at a time. */
    while (list[pos] != CHATBOX_END_MARK)
        pos += CHATBOX_CELL_BYTES;

    /* Walk back from the end marker toward the limit. Empty (0x00) and
     * already-free cells are marked free; any other byte stops the walk. */
    while (pos >= limit) {
        u8 byte = list[pos];
        if (byte == CHATBOX_END_MARK) {
            pos -= CHATBOX_CELL_BYTES;
        } else if (byte == 0 || byte == CHATBOX_FREE_MARK) {
            list[pos] = CHATBOX_FREE_MARK;
            list[pos + 1] = CHATBOX_FREE_MARK;
            last_cell = list_address + pos;
            pos -= CHATBOX_CELL_BYTES;
        } else {
            break;
        }
    }

    res.last_cell = last_cell;
    res.list_address = list_address;
    return res;
}

/* chatbox_reclaimFreeListTail_803C0BE: 0803C0BE-0803C0F6 THUMB
 * Inputs: r0 = index, r1 = offset, r5 = base. Outputs: r1, r3.
 * r4 and r6 are internal; the original's pop restores them on return,
 * so the adapter leaves them untouched. */
Next chatbox_reclaimFreeListTail_803C0BE(void) {
    ChatboxTailResult res = reclaim_free_list_tail(G(u8, R5), R0, G(u8, R5 + R1), R5 + R1, R1);
    R1 = res.last_cell;
    R3 = res.list_address;
    RETURN_TO_CALLER();
}

/* ── sub_803C0F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes(u32 src, u32 dst, u32 count) {
    copy_bytes_backward(G(u8, src), G(u8, dst), count);
}

#define TEXT_END_MARKER 0xE6  /* end-of-string byte, skipped by the trim pass */
#define TEXT_BLANK      0xE5  /* blank filler byte */

/* Copies byte_count bytes from base+src_offset to base+dest_offset, then scans
 * the copied text at base+dest_offset. It finds the first end marker, then walks
 * backwards in steps of two. Each 0x00 or blank byte pair is overwritten with blanks,
 * and the walk stops at the first byte that is neither a marker, 0x00, nor blank. */
void copy_and_blank_trailing(u32 base, u32 src_offset, u32 dest_offset, u32 byte_count)
{
    call_CopyBytes(base + src_offset, base + dest_offset, byte_count);

    u32 text = base + dest_offset;

    /* Find the end marker, scanning forward in steps of two */
    u32 scan = 0;
    while (LD8(text + scan) != TEXT_END_MARKER)
        scan += 2;

    /* Walk back from the marker while the position is still non-negative */
    s32 pos = scan;
    while (pos >= 0) {
        u8 byte = LD8(text + pos);
        if (byte == TEXT_END_MARKER) {
            /* Marker: keep it and look further back */
        } else if (byte == 0 || byte == TEXT_BLANK) {
            ST8(text + pos, TEXT_BLANK);
            ST8(text + pos + 1, TEXT_BLANK);
        } else {
            break;
        }
        pos -= 2;
    }
}

/* sub_803C0F6(r0 = src offset, r1 = dest offset, r2 = byte count, r5 = base) -> r5 unchanged */
Next sub_803C0F6(void) {
    copy_and_blank_trailing(R5, R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── list_countEntriesToEndMarker_803C132 ── */
enum {
    LIST_ENTRY_BYTES = 2,     /* each table entry is two bytes wide */
    LIST_END_MARKER = 0xE5,   /* either marker in an entry's first byte ends the list */
    LIST_END_MARKER_ALT = 0xE6
};

/* Count the entries of a list that come before its end marker. */
u32 count_entries_to_end_marker(const u8 *entry) {
    u32 count = 0;
    for (;;) {
        u8 value = *entry;
        if (value == LIST_END_MARKER_ALT || value == LIST_END_MARKER)
            break;
        count++;
        entry += LIST_ENTRY_BYTES;
    }
    return count;
}

/* list_countEntriesToEndMarker_803C132(r0 unused, r1 = start offset, r5 = table base) -> r0 = count,
 * r3 = address of the terminating entry.
 * r0 is not read: the original's only use of it is a load into r6, which the original
 * restores on return, so that load is omitted. The final flags come from
 * ADDS r0, r4, #0, which leaves C and V clear. */
Next list_countEntriesToEndMarker_803C132(void) {
    u32 count = count_entries_to_end_marker(G(u8, R5 + R1));
    R0 = count;
    R3 = R5 + R1 + count * LIST_ENTRY_BYTES;
    SET_FLAGS_ADD(count, 0);
    RETURN_TO_CALLER();
}

/* ── ow_convertPairOfNameStrings_803C150 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_convertByteStringToCharCodes_result_ow_convertPairOfNameStrings_803C150;
/* register form: generated wrapper: convertByteStringToCharCodes has no typed C interface yet */
static inline call_convertByteStringToCharCodes_result_ow_convertPairOfNameStrings_803C150 call_convertByteStringToCharCodes_ow_convertPairOfNameStrings_803C150(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(convertByteStringToCharCodes);
    return (call_convertByteStringToCharCodes_result_ow_convertPairOfNameStrings_803C150){ R5 };
}

/* Convert the two 16-bit name fields of a record at name_block (r5) into char codes.
 * The first conversion uses the caller's arg0/arg1 and the field at +0x24.
 * The second uses the caller's arg2/arg3 and the field at +0x26, based on the
 * r5 value the first conversion returned (the original reloads r5 from the callee).
 * Returns the final r5. */
static u32 convert_name_pair(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 name_block) {
    /* First name: field at +0x24, length limit 0x20 */
    call_convertByteStringToCharCodes_result_ow_convertPairOfNameStrings_803C150 first =
        call_convertByteStringToCharCodes_ow_convertPairOfNameStrings_803C150(arg0, arg1, LD16(name_block + 0x24), 0x20);

    /* Second name: field at +0x26, using the r5 returned by the first call */
    call_convertByteStringToCharCodes_result_ow_convertPairOfNameStrings_803C150 second =
        call_convertByteStringToCharCodes_ow_convertPairOfNameStrings_803C150(arg2, arg3, LD16(first.r5 + 0x26), 0x20);

    return second.r5;
}

/* convert_name_pair: r0 r1 r2 r3 r5 -> r5 (r4 preserved) */
Next ow_convertPairOfNameStrings_803C150(void) {
    R5 = convert_name_pair(R0, R1, R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── convertByteStringToCharCodes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: HalfwordFill has no typed C interface yet */
static inline void call_HalfwordFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(HalfwordFill);
}

/* Halfword fill count the original builds as 0xE5 in both bytes (0xE5E5). */
#define CHAR_CODE_FILL_COUNT 0xE5E5u
/* End-of-string marker written just past the converted characters. */
#define CHAR_CODE_TERMINATOR 0xE6u
/* Each byte of the source string selects one 8-byte entry of eCharCodeBuffer. */
#define CHAR_CODE_ENTRY_SIZE 8u

/* Converts a zero-terminated byte string at src into halfword char codes at dst.
 * The destination is first filled, then the end marker is written at offset count * 2,
 * and each source byte is converted until a zero byte is read or count halfwords are written.
 * The loop always converts at least one byte, as the original does. */
void convert_byte_string_to_char_codes(u32 src, u32 dst, u32 count, u32 fill_value) {
    u32 glyph_table = A_eCharCodeBuffer + 2;
    u32 remaining = count;

    call_HalfwordFill(dst, fill_value, CHAR_CODE_FILL_COUNT);
    ST8(dst + (count << 1), CHAR_CODE_TERMINATOR);

    for (;;) {
        u8 byte = LD8(src);
        if (byte == 0)
            break;

        u32 entry = CHAR_CODE_ENTRY_SIZE * byte;
        ST16(dst, LD16(glyph_table + entry));
        src += 1;
        dst += 2;

        if ((s32)remaining <= 1)
            break;
        remaining--;
    }
}

/* convertByteStringToCharCodes: r0 = src, r1 = dst, r2 = count, r3 = fill value.
 * r5 is never changed, so it is left as it was on entry. */
Next convertByteStringToCharCodes(void) {
    convert_byte_string_to_char_codes(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── sub_803C248 ── */
/* Scans 2-byte-stride entries starting at base + offset. Bytes 0xE5 and 0x00
 * are skipped. The scan ends on 0xE6 (returns 1) or on any other byte (returns 0). */
u32 scan_list_terminator(u32 base, u32 offset) {
    u32 entry_addr = base + offset;
    for (;;) {
        u8 entry = LD8(entry_addr);
        entry_addr += 2;
        if (entry == 0xE6)
            return 1;
        if (entry != 0xE5 && entry != 0)
            return 0;
    }
}

/* sub_803C248(r0 = offset, r5 = list base) -> r0 = 1 or 0, with N/Z set from it.
 * The original's pop restores r4 and r5 to their entry values, so the adapter
 * leaves them untouched. */
Next sub_803C248(void) {
    R0 = scan_list_terminator(R5, R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── initStateBlock_803C352 ── */
/* Clear the 0x48-byte state block at A_word_2006770, fill two 0x20-byte regions with
 * 0xE5E5 halfwords, write the terminator byte 0xE6 after each region, then call
 * sub_802D150. */

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word(void *dst, u32 num_bytes) {
    R0 = (u32)dst;
    R1 = num_bytes;
    GUEST_CALL(ZeroFillByWord);
}

/* register form: calls HalfwordFill outside this file, which has no typed C interface yet */
static void halfword_fill(void *dst, u32 num_halfwords, u32 pattern) {
    R0 = (u32)dst;
    R1 = num_halfwords;
    R2 = pattern & 0xFFFF;
    GUEST_CALL(HalfwordFill);
}

void clear_dword_2006740(void);
/* generated wrapper: sub_802D150 calls its typed function clear_dword_2006740 directly (C values, no guest registers) */
static inline void call_sub_802D150(void) {
    clear_dword_2006740();
}

/* Initialize the state block: zero it, fill two halfword regions, write terminator
 * bytes, then invoke sub_802D150 via the register-form helper. */
void init_state_block(void) {
    void *block = (void *)A_word_2006770;
    void *region_a = block + 0x08;
    void *region_b = block + 0x28;

    zero_fill_by_word(block, 0x48);
    halfword_fill(region_a, 0x20, 0xE5E5);
    ST8(region_a + 0x10, 0xE6);
    halfword_fill(region_b, 0x20, 0xE5E5);
    ST8(region_b + 0x16, 0xE6);

    call_sub_802D150();
}

/* initStateBlock_803C352: clear & prefill the state block at A_word_2006770, then call sub_802D150.
 * The original's pop {pc} returns directly to the caller, so the C/V outputs are
 * whatever sub_802D150 leaves behind. */
Next initStateBlock_803C352(void) {
    init_state_block();
    RETURN_TO_CALLER();
}

/* ── submenu_readResultFlagByte_803C3E0 ── */
/* Read the flag byte at the end of the word at 0x2006770 (offset +2).
 * Callers test the returned value for zero. */
u32 read_status_byte(void) {
    /* No header global or member covers byte_2006772 */
    return byte_2006772;
}

/* submenu_readResultFlagByte_803C3E0(-> r0 = status byte, N/Z set from it) */
Next submenu_readResultFlagByte_803C3E0(void) {
    R0 = read_status_byte();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_setupCustomChipCursorState_803C59C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_library_isCommsBusy_8146BF4_result;
/* register form: generated wrapper: library_isCommsBusy_8146BF4 has no typed C interface yet */
static inline call_library_isCommsBusy_8146BF4_result call_library_isCommsBusy_8146BF4(void) {
    GUEST_CALL(library_isCommsBusy_8146BF4);
    return (call_library_isCommsBusy_8146BF4_result){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: sub_8146BB8 has no typed C interface yet */
static inline u32 call_sub_8146BB8(void) {
    GUEST_CALL(sub_8146BB8);
    return R0;
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r3; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CURSOR_OAM_FLAGS    0x40000000u  /* OAM attribute bits OR'd into the packed position word */
#define CURSOR_OAM_TILE     0xE3F4u      /* tile/attribute word passed to the sprite queue */
#define CURSOR_GFX_DEST     0x6017E80u   /* VRAM destination for the cursor tiles */
#define CURSOR_GFX_SIZE     0x80u        /* bytes transferred per frame (eight words) */

/* Refresh the custom chip cursor for one frame.
 * Returns false if the comms check says to skip (the original returns early, with
 * r0/r1 as they came in), true if the cursor was queued. */
static bool refresh_custom_chip_cursor(u32 x, u32 y) {
    /* Z set means skip. */
    if (call_library_isCommsBusy_8146BF4().z)
        return false;

    /* Store the frame limit (current value minus one) in the byte after the frame counter. */
    u32 frame_limit = call_sub_8146BB8() - 1;
    byte_200BC61 = frame_limit;

    /* Queue the cursor sprite: x in the high half, y in the low half, plus the OAM flags. */
    u32 position_word = CURSOR_OAM_FLAGS | (x << 16) | y;
    call_sprite_queueOamEntryThunk_802FE28(position_word, CURSOR_OAM_TILE, 0, 0);

    /* Advance the frame counter; the animation index is bits 4-5 of it. */
    u32 frame_counter = byte_200BC60 + 1;
    byte_200BC60 = frame_counter;
    u32 frame_index = (frame_counter >> 4) & 3;

    /* Wrap back to the first frame when the index passes the stored limit. */
    if (frame_index > (u32)byte_200BC61) {
        frame_index = 0;
        byte_200BC60 = 0;
    }

    /* Upload this frame's cursor tiles. */
    u32 tile_src = A_CustomChipCursorTileGraphicsTable + (frame_index << 7);
    call_QueueEightWordAlignedGFXTransfer(tile_src, CURSOR_GFX_DEST, CURSOR_GFX_SIZE);
    return true;
}

/* battleObject_setupCustomChipCursorState_803C59C: r0 = x (high half), r1 = y -> r0 r1 (early path only), flags as left by the last callee.
 * register form: on the early path the original restores r0/r1 to their entry values, but on the
 * normal path they keep whatever the GFX callee left in them. A typed return cannot express
 * "keep the callee's value", so the entry values are written back only when the refresh was skipped.
 * Flags are not set here: the last flag-setting instruction is in the callee, as in the original. */
Next battleObject_setupCustomChipCursorState_803C59C(void) {
    u32 entry_r0 = R0;
    u32 entry_r1 = R1;
    if (!refresh_custom_chip_cursor(entry_r0, entry_r1)) {
        R0 = entry_r0;
        R1 = entry_r1;
    }
    RETURN_TO_CALLER();
}

/* ── battle_drawBattleBottomBar ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result call_rfu_drawConnectedPlayerEntries(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; bool z, n, c, v; } call_submenu_queueSlotIcons_result;
/* register form: generated wrapper: submenu_queueSlotIcons has no typed C interface yet */
static inline call_submenu_queueSlotIcons_result call_submenu_queueSlotIcons(void) {
    GUEST_CALL(submenu_queueSlotIcons);
    return (call_submenu_queueSlotIcons_result){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draw the connected-player entries, then queue the slot icons.
 * The original loads r5 = eS200A290 for the first call only. Its pop restores
 * r5 on return, so the adapter saves r5 on entry and writes it back. The flags
 * and r2/r3 come from submenu_queueSlotIcons, as left by its wrapper. */
static void draw_battle_bottom_bar(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7,
                                   u32 r8, u32 r9, u32 r11, u32 r12) {
    call_rfu_drawConnectedPlayerEntries(r2, r3, r4, A_eS200A290, r6, r7, r8, r9, r11, r12);
    call_submenu_queueSlotIcons();
}

/* battle_drawBattleBottomBar: a tail sequence with no results of its own.
 * r5 is restored to its entry value, as the original's pop does. */
Next battle_drawBattleBottomBar(void) {
    u32 entry_r5 = R5;
    draw_battle_bottom_bar(R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_resetStateAndSetMainJump_803CCC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_ZeroFillByWord_result_battle_resetStateAndSetMainJump_803CCC0;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_battle_resetStateAndSetMainJump_803CCC0 call_ZeroFillByWord_battle_resetStateAndSetMainJump_803CCC0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_battle_resetStateAndSetMainJump_803CCC0){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the 8-byte battle state block at byte_2009790, then request the main jump
 * index 0x20 through the toolkit's pointer. Returns that pointer (the original leaves
 * it in r1). */
u32 battle_resetStateAndSetMainJump(void) {
    call_ZeroFillByWord_battle_resetStateAndSetMainJump_803CCC0(A_byte_2009790, 8);
    u32 mainJumpIndexPtr = LD32(A_eToolkit + oToolkit_MainJumptableIndexPtr);
    ST8(mainJumpIndexPtr, 0x20);
    return mainJumpIndexPtr;
}

/* battle_resetStateAndSetMainJump_803CCC0(void) -> r0 = 0x20, r1 = main jump index pointer */
Next battle_resetStateAndSetMainJump_803CCC0(void) {
    R1 = battle_resetStateAndSetMainJump();
    R0 = 0x20;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── keyItems_ResetInventoryAndGrantScenarioItems_803CD74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord_keyItems_ResetInventoryAndGrantScenarioItems_803CD74(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

typedef struct { u32 scratch, workPtr, savedBase, workIndex, auxValue, auxPtr, toolkit, listPtr, listEnd; } call_keyItems_RemoveFromInventoryAndGive_803CDF8_result;
/* register form: generated wrapper: keyItems_RemoveFromInventoryAndGive_803CDF8 has no typed C interface yet */
static inline call_keyItems_RemoveFromInventoryAndGive_803CDF8_result call_keyItems_RemoveFromInventoryAndGive_803CDF8(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(keyItems_RemoveFromInventoryAndGive_803CDF8);
    return (call_keyItems_RemoveFromInventoryAndGive_803CDF8_result){ R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* keyItems_ResetInventoryAndGrantScenarioItems_803CD74: 0803CD74-0803CD98 THUMB, bn6f asm03_1_1.s:8931
 *
 * Clears the key item inventory, then grants two scenario items:
 * the scenario starter item x4, then key item 0 x1.
 *
 * The original saves and restores the callee-saved registers, so the
 * first two working values leave the function with their entry values
 * even though the calls below may change them.
 */

#define KEY_ITEMS_BUFFER_BYTES 0x190

enum {
    KEY_ITEM_SCENARIO_STARTER = 0x75,
    STARTER_KEY_ITEM_COUNT = 4,
    SECOND_KEY_ITEM_COUNT = 1,
};

typedef struct {
    u32 workPtr, workIndex, auxValue, auxPtr, toolkit, listPtr, listEnd;
} KeyItemsResetResult;

static KeyItemsResetResult keyItems_ResetAndGrantScenarioItems(u32 workPtr, u32 workIndex, u32 auxPtr,
                                                               u32 listPtr, u32 listEnd) {
    /* Clear the whole key item inventory buffer. */
    u32 keyItemsBuffer = eToolkit.KeyItemsPtr;
    call_ZeroFillByWord_keyItems_ResetInventoryAndGrantScenarioItems_803CD74(keyItemsBuffer, KEY_ITEMS_BUFFER_BYTES);

    /* Grant the scenario starter key item, quantity 4. */
    call_keyItems_RemoveFromInventoryAndGive_803CDF8_result first =
        call_keyItems_RemoveFromInventoryAndGive_803CDF8(KEY_ITEM_SCENARIO_STARTER,
                                                         STARTER_KEY_ITEM_COUNT,
                                                         workPtr, workIndex, auxPtr, listPtr, listEnd);

    /* Grant key item 0, quantity 1, using the state left by the first grant. */
    call_keyItems_RemoveFromInventoryAndGive_803CDF8_result second =
        call_keyItems_RemoveFromInventoryAndGive_803CDF8(0, SECOND_KEY_ITEM_COUNT, first.workPtr, first.workIndex,
                                                         first.auxPtr, first.listPtr, first.listEnd);

    /* The first two working values are restored to their entry values by the original's pop. */
    KeyItemsResetResult out = {
        .workPtr = workPtr,
        .workIndex = workIndex,
        .auxValue = second.auxValue,
        .auxPtr = second.auxPtr,
        .toolkit = second.toolkit,
        .listPtr = second.listPtr,
        .listEnd = second.listEnd,
    };
    return out;
}

/* keyItems_ResetInventoryAndGrantScenarioItems_803CD74 (THUMB entry point) */
Next keyItems_ResetInventoryAndGrantScenarioItems_803CD74(void) {
    KeyItemsResetResult res = keyItems_ResetAndGrantScenarioItems(R5, R7, R9, R11, R12);
    R5 = res.workPtr, R7 = res.workIndex, R8 = res.auxValue, R9 = res.auxPtr,
    R10 = res.toolkit, R11 = res.listPtr, R12 = res.listEnd;
    RETURN_TO_CALLER();
}

/* ── GiveItem ── */
/* register form: callee may modify R6/R7/LR; preserved regs save/restored via guest stack */
static void call_encryption_copy(u32 item_id, u32 quantity) {
    u32 sp = SP;
    SP -= 20;
    ST32(SP, R4); ST32(SP + 4, R5); ST32(SP + 8, R6); ST32(SP + 12, R7); ST32(SP + 16, LR);
    R0 = item_id;
    R1 = quantity;
    GUEST_CALL(encryption_copyByteXor6fToToolkitBuffer_8006e3c);
    R4 = LD32(SP); R5 = LD32(SP + 4); R6 = LD32(SP + 8); R7 = LD32(SP + 12); LR = LD32(SP + 16);
    SP = sp;
}

/* register form: reload callee needs R4/R6 as inputs and may clobber preserved regs */
static void call_reload_navi(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    u32 sp = SP;
    SP -= 20;
    ST32(SP, R4); ST32(SP + 4, R5); ST32(SP + 8, R6); ST32(SP + 12, R7); ST32(SP + 16, LR);
    R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    R4 = LD32(SP); R5 = LD32(SP + 4); R6 = LD32(SP + 8); R7 = LD32(SP + 12); LR = LD32(SP + 16);
    SP = sp;
}

/* register form: pet_add callee needs R4/R6 as inputs and may clobber preserved regs */
static void call_pet_add(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    u32 sp = SP;
    SP -= 20;
    ST32(SP, R4); ST32(SP + 4, R5); ST32(SP + 8, R6); ST32(SP + 12, R7); ST32(SP + 16, LR);
    R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6;
    GUEST_CALL(pet_addCurNaviStat0x3ECapped_803CF3C);
    R4 = LD32(SP); R5 = LD32(SP + 4); R6 = LD32(SP + 8); R7 = LD32(SP + 12); LR = LD32(SP + 16);
    SP = sp;
}

/* register form: pet_updateNaviStatByte9FromKeyItems callee may clobber preserved regs */
static void call_post_item_hook(void) {
    u32 sp = SP;
    SP -= 20;
    ST32(SP, R4); ST32(SP + 4, R5); ST32(SP + 8, R6); ST32(SP + 12, R7); ST32(SP + 16, LR);
    GUEST_CALL(pet_updateNaviStatByte9FromKeyItems);
    R4 = LD32(SP); R5 = LD32(SP + 4); R6 = LD32(SP + 8); R7 = LD32(SP + 12); LR = LD32(SP + 16);
    SP = sp;
}

/* Add quantity of a key item to inventory, clamping to per-item maximum.
 * Returns: 0 = normal add, 1 = already at max (no change), 2 = capped at max. */
static u32 give_item_GiveItem(u32 item_id, u32 quantity, Toolkit *toolkit) {
    /* Copy/decrypt item data into toolkit working buffer (side-effect; R0/R1 restored after) */
    call_encryption_copy(item_id, quantity);

    u32 key_ptr = toolkit->KeyItemsPtr;

    /* Determine maximum stack size for this item slot */
    u32 max_count = 0xFF;
    if (item_id >= 0x80 && item_id <= 0x85) {
        max_count = LD8(key_ptr + 0x75);
    } else if (item_id == 0x71) {
        max_count = 2;
    } else if ((s32)item_id >= 0x90) {
        max_count = 9;
    }

    /* Read current count and compute new count + result code */
    u32 current = LD8(key_ptr + item_id);
    u32 result;

    if (current == max_count) {
        result = 1;
    } else {
        result = 0;
        u32 added = current + quantity;
        if ((s32)added > (s32)max_count) {
            result = 2;
            added = max_count;
        }
        current = added;
    }

    ST8(key_ptr + item_id, current);

    /* Reload Navi stat boosts when item 0x71 (the Navi) changes */
    if (item_id == 0x71) {
        call_reload_navi(item_id, quantity, key_ptr, result, current, max_count);
    }

    /* Update PET stat tracking and fire post-item hook */
    call_pet_add(result, quantity, key_ptr, result, item_id, max_count);
    call_post_item_hook();

    return result;
}

/* GiveItem(r0 = item_id, r1 = quantity, r10 = toolkit_ptr) -> r0 = result_code */
Next GiveItem(void) {
    R0 = give_item_GiveItem(R0, R1, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── keyItems_RemoveFromInventoryAndGive_803CDF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_GiveItem_result_keyItems_RemoveFromInventoryAndGive_803CDF8;
/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline call_GiveItem_result_keyItems_RemoveFromInventoryAndGive_803CDF8 call_GiveItem_keyItems_RemoveFromInventoryAndGive_803CDF8(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
    return (call_GiveItem_result_keyItems_RemoveFromInventoryAndGive_803CDF8){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Clears the key-item slot at item_index (writes 0 into the toolkit's key-item table),
 * then hands the item over to GiveItem with the same argument registers.
 * GiveItem's results stay in the registers, so nothing is returned here. */
static void remove_key_item_and_give(u32 item_index, u32 r1, u32 r5, u32 r7, u32 r9,
                                     u32 r11, u32 r12, Toolkit *toolkit) {
    u32 key_items = toolkit->KeyItemsPtr;
    ST8(key_items + item_index, 0);
    call_GiveItem_keyItems_RemoveFromInventoryAndGive_803CDF8(item_index, r1, r5, r7, r9, r11, r12);
}

/* keyItems_RemoveFromInventoryAndGive_803CDF8 (0803CDF8, bn6f asm03_1_1.s:9012)
 * inputs:  r0 r1 r5 r7 r9 r10 r11 r12 lr
 * outputs: r0 r2 r3 r5-r12 (as left by GiveItem) */
Next keyItems_RemoveFromInventoryAndGive_803CDF8(void) {
    remove_key_item_and_give(R0, R1, R5, R7, R9, R11, R12, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── TakeItem ── */
/* TakeItem result codes. */
enum {
    TAKE_ITEM_OK = 0,           /* count was enough; amount was subtracted */
    TAKE_ITEM_NONE_HELD = 1,    /* the slot was empty; nothing changed */
    TAKE_ITEM_NOT_ENOUGH = 2,   /* fewer than amount held; count left as it was */
};

typedef struct {
    u32 result;     /* one of the TAKE_ITEM_* codes */
    u32 keyItems;   /* base address of the key item table, returned to the caller */
} TakeItemResult;

/* Try to take `amount` items from the key item slot `index` of the toolkit.
 * The count is always written back, as the original does. */
static TakeItemResult take_item(u32 index, u32 amount) {
    u32 keyItems = eToolkit.KeyItemsPtr;
    u32 count = LD8(keyItems + index);
    u32 result;
    u32 newCount;

    if (count == 0) {
        result = TAKE_ITEM_NONE_HELD;
        newCount = 0;
    } else if ((s32)count >= (s32)amount) {
        result = TAKE_ITEM_OK;
        newCount = count - amount;
    } else {
        result = TAKE_ITEM_NOT_ENOUGH;
        newCount = count;
    }

    ST8(keyItems + index, newCount);

    TakeItemResult out = { result, keyItems };
    return out;
}

/* TakeItem(r0 = index, r1 = amount, r10 = toolkit) -> r0 = result code */
Next TakeItem(void) {
    TakeItemResult out = take_item(R0, R1);
    R0 = out.result;
    R3 = out.result;
    R2 = out.keyItems;
    RETURN_TO_CALLER();
}

/* ── CheckKeyItem ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool z, n; } call_encryption_navicustMaybe_8006e50_result;
/* register form: generated wrapper: encryption_navicustMaybe_8006e50 has no typed C interface yet */
static inline call_encryption_navicustMaybe_8006e50_result call_encryption_navicustMaybe_8006e50(u32 r0) {
    R0 = r0;
    GUEST_CALL(encryption_navicustMaybe_8006e50);
    return (call_encryption_navicustMaybe_8006e50_result){ R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* CheckKeyItem: returns the key item byte at index 'keyIndex' of the toolkit's key-item table.
 * Returns 0 if encryption_navicustMaybe_8006e50 reports a nonzero result (Z clear),
 * else the byte. r1 is the table pointer, or the callee's r1 on the early-return path. */

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit) {
    call_encryption_navicustMaybe_8006e50_result check =
        call_encryption_navicustMaybe_8006e50(keyIndex);
    CheckKeyItemResult out;

    if (!check.z) {
        /* Early-out path: r0 = 0, r1 is left as the callee returned it. */
        out.r0 = 0;
        out.r1 = check.r1;
        return out;
    }

    /* Look up the key-item table through the toolkit and read the flag byte. */
    {
        u32 keyItems = toolkit->KeyItemsPtr;
        out.r0 = LD8(keyItems + keyIndex);
        out.r1 = keyItems;
    }
    return out;
}

/* CheckKeyItem(r0 = key index, r10 = toolkit) -> r0 = flag byte or 0; Z/N from r0 */
Next CheckKeyItem(void) {
    CheckKeyItemResult result = check_key_item_CheckKeyItem(R0, G(Toolkit, R10));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_syncNaviActiveNaviMaxHP_803CE44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

typedef struct { u32 r1, r2; bool c, v; } call_SetCurPETNaviStatsHword_result;
/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline call_SetCurPETNaviStatsHword_result call_SetCurPETNaviStatsHword(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
    return (call_SetCurPETNaviStatsHword_result){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_pet_syncNaviActiveNaviMaxHP_803CE44(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44(void) {
    return read_cur_pet_navi().navi;
}

/* Stat slots of the PET navi stats table (GetCurPETNaviStatsHword / SetCurPETNaviStatsHword). */
#define NAVI_STAT_HP_BONUS  0x3E   /* base value added to the navi's max HP */
#define NAVI_STAT_CUR_HP    0x40   /* current HP */
#define NAVI_STAT_MAX_HP    0x42   /* max HP */

/* Event flag EVENT_PET_NAVI_ACTIVE, passed as the (r0, r1) pair of TestEventFlagFromImmediate. */
#define EVENT_PET_NAVI_ACTIVE_R0  0x17
#define EVENT_PET_NAVI_ACTIVE_R1  0x1D

/* Skipped unless the map group is below 0x80. Recomputes the max HP of PET navi 0 from the
 * HP bonus stat plus the base HP read through the toolkit. While the PET navi is active, copies
 * the active navi's max HP and current HP. */
void sync_active_navi_max_hp(Toolkit *toolkit) {
    GameState *gameState = toolkit->GameStatePtr;
    u8 mapGroup = gameState->MapGroup;
    if (mapGroup >= MAP_GROUP_REAL_WORLD_START)
        return;

    u32 hpBonus = call_GetCurPETNaviStatsHword(0, NAVI_STAT_HP_BONUS);
    u32 statsBlock = toolkit->Unk2004334_Ptr;
    u32 baseHp = LD16(statsBlock);
    u32 newMaxHp = baseHp + hpBonus;
    call_SetCurPETNaviStatsHword(0, NAVI_STAT_MAX_HP, newMaxHp);

    /* Only continue while EVENT_PET_NAVI_ACTIVE is set (Z clear when the flag is set). */
    if (call_TestEventFlagFromImmediate_pet_syncNaviActiveNaviMaxHP_803CE44(EVENT_PET_NAVI_ACTIVE_R0, EVENT_PET_NAVI_ACTIVE_R1))
        return;

    call_SetCurPETNaviStatsHword(0, NAVI_STAT_CUR_HP, newMaxHp);

    /* Active navi index 0 means no navi is out, so nothing more to sync. */
    if (call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44() == 0)
        return;

    u32 activeNavi = call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44();
    u32 activeHpBonus = call_GetCurPETNaviStatsHword(activeNavi, NAVI_STAT_HP_BONUS);

    u32 activeForMaxHp = call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44();
    call_SetCurPETNaviStatsHword(activeForMaxHp, NAVI_STAT_MAX_HP, activeHpBonus);

    u32 activeForCurHp = call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44();
    call_SetCurPETNaviStatsHword(activeForCurHp, NAVI_STAT_CUR_HP, activeHpBonus);
}

/* pet_syncNaviActiveNaviMaxHP_803CE44 (0x0803CE44): no register results; r10 is the toolkit. */
Next pet_syncNaviActiveNaviMaxHP_803CE44(void) {
    sync_active_navi_max_hp(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── SetCurNaviHPToFull ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_SetCurNaviHPToFull;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_SetCurNaviHPToFull call_GetCurPETNavi_SetCurNaviHPToFull(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_SetCurNaviHPToFull){ R0, R3 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsHword_result_SetCurNaviHPToFull;
/* register form: generated wrapper: GetCurPETNaviStatsHword has no typed C interface yet */
static inline call_GetCurPETNaviStatsHword_result_SetCurNaviHPToFull call_GetCurPETNaviStatsHword_SetCurNaviHPToFull(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsHword);
    return (call_GetCurPETNaviStatsHword_result_SetCurNaviHPToFull){ R0, R3 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_SetCurPETNaviStatsHword_result_SetCurNaviHPToFull;
/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline call_SetCurPETNaviStatsHword_result_SetCurNaviHPToFull call_SetCurPETNaviStatsHword_SetCurNaviHPToFull(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
    return (call_SetCurPETNaviStatsHword_result_SetCurNaviHPToFull){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* SetCurNaviHPToFull: set the current navi's current HP to its max HP.
 * The original leaves r0 = 0 and the N/Z flags from that final MOV. */
static void set_cur_navi_hp_to_full(void) {
    u32 navi = call_GetCurPETNavi_SetCurNaviHPToFull().r0;
    u32 max_hp = call_GetCurPETNaviStatsHword_SetCurNaviHPToFull(navi, oNaviStats_MaxHP).r0;
    call_SetCurPETNaviStatsHword_SetCurNaviHPToFull(navi, oNaviStats_CurHP, max_hp);
}

/* SetCurNaviHPToFull() -> r0 = 0 (N/Z from that MOV; C/V as left by the last callee) */
Next SetCurNaviHPToFull(void) {
    set_cur_navi_hp_to_full();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── petnavi_setStat42ToStat3EPlusCounter_803CED4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_petnavi_setStat42ToStat3EPlusCounter_803CED4(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_petnavi_setStat42ToStat3EPlusCounter_803CED4(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

typedef struct { u32 r2, r3; } call_SetCurPETNaviStatsHword_result_petnavi_setStat42ToStat3EPlusCounter_803CED4;
/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline call_SetCurPETNaviStatsHword_result_petnavi_setStat42ToStat3EPlusCounter_803CED4 call_SetCurPETNaviStatsHword_petnavi_setStat42ToStat3EPlusCounter_803CED4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
    return (call_SetCurPETNaviStatsHword_result_petnavi_setStat42ToStat3EPlusCounter_803CED4){ R2, R3 };
}

/* Reads the current navi's stat 0x3E, adds it to the 16-bit counter that the
 * toolkit points to, and stores the sum in stat 0x42 of the same navi. */
void set_stat42_to_stat3e_plus_counter(Toolkit *toolkit) {
    u32 navi = call_GetCurPETNavi_petnavi_setStat42ToStat3EPlusCounter_803CED4();
    u32 stat3e = call_GetCurPETNaviStatsHword_petnavi_setStat42ToStat3EPlusCounter_803CED4(navi, 0x3E);
    u32 counter_ptr = toolkit->Unk2004334_Ptr;
    u32 counter = LD16(counter_ptr);
    call_SetCurPETNaviStatsHword_petnavi_setStat42ToStat3EPlusCounter_803CED4(navi, 0x42, counter + stat3e);
}

/* petnavi_setStat42ToStat3EPlusCounter_803CED4: takes r10 (toolkit) as input.
 * r2 is left as the SetCurPETNaviStatsHword call returned it. */
Next petnavi_setStat42ToStat3EPlusCounter_803CED4(void) {
    set_stat42_to_stat3e_plus_counter(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── pet_addCurNaviStat0x3ECapped_803CF3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_pet_addCurNaviStat0x3ECapped_803CF3C(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword_pet_addCurNaviStat0x3ECapped_803CF3C(u32 navi, u32 field_offset, u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

typedef struct { u32 result_a, result_b, result_c, result_d, result_e; } call_pet_addCurNaviHPCapped_result;
/* register form: generated wrapper: pet_addCurNaviHPCapped has no typed C interface yet */
static inline call_pet_addCurNaviHPCapped_result call_pet_addCurNaviHPCapped(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(pet_addCurNaviHPCapped);
    return (call_pet_addCurNaviHPCapped_result){ R8, R9, R10, R11, R12 };
}

/* Stat index and cap for the Navi HP stat that this function adds to. */
#define NAVI_STAT_CUR_HP_pet_addCurNaviStat0x3ECapped_803CF3C   0x3E
#define NAVI_HP_CAP        0x3E8   /* 1000 */
#define NAVI_HP_PER_UNIT   0x14    /* 20 HP per unit of amount */
#define NAVI_ID_GATE       0x70    /* only this navi id gets the bump */
#define PLAYER_NAVI        0       /* the wrappers always act on navi 0 */

/* Adds amount * 20 to the player navi's current HP, capped at 1000, then runs the
 * follow-up HP routine. If navi_id is not the gate id, nothing changes. The follow-up
 * routine leaves its results in the CPU state itself, so nothing is returned here. */
static void add_navi_hp_stat(u32 amount, u32 navi_id,
                             u32 pass_through_a, u32 pass_through_b,
                             u32 pass_through_c, u32 pass_through_d)
{
    u32 hp_gain;
    u32 current_hp;
    u32 new_hp;

    if (navi_id != NAVI_ID_GATE)
        return;

    hp_gain = NAVI_HP_PER_UNIT * amount;
    current_hp = call_GetCurPETNaviStatsHword_pet_addCurNaviStat0x3ECapped_803CF3C(PLAYER_NAVI, NAVI_STAT_CUR_HP_pet_addCurNaviStat0x3ECapped_803CF3C);
    new_hp = current_hp + hp_gain;
    if ((s32)new_hp > NAVI_HP_CAP)
        new_hp = NAVI_HP_CAP;

    call_SetCurPETNaviStatsHword_pet_addCurNaviStat0x3ECapped_803CF3C(PLAYER_NAVI, NAVI_STAT_CUR_HP_pet_addCurNaviStat0x3ECapped_803CF3C, new_hp);

    call_pet_addCurNaviHPCapped(new_hp, hp_gain, PLAYER_NAVI, pass_through_a,
                                new_hp, hp_gain, pass_through_b, pass_through_c, pass_through_d);
}

/* pet_addCurNaviStat0x3ECapped_803CF3C: amount and navi id come in, the pass-through
 * values are handed on unchanged. Nothing is returned; the follow-up routine leaves
 * the outputs in the CPU state. */
Next pet_addCurNaviStat0x3ECapped_803CF3C(void) {
    add_navi_hp_stat(R1, R4, R5, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── pet_addCurNaviHPCapped ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result_pet_addCurNaviHPCapped;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_pet_addCurNaviHPCapped call_GetCurPETNavi_pet_addCurNaviHPCapped(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_pet_addCurNaviHPCapped){ R0 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_reloadCurNaviStatBoosts_813c3ac_result;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result call_reloadCurNaviStatBoosts_813c3ac(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsHword_result_pet_addCurNaviHPCapped;
/* register form: generated wrapper: GetCurPETNaviStatsHword has no typed C interface yet */
static inline call_GetCurPETNaviStatsHword_result_pet_addCurNaviHPCapped call_GetCurPETNaviStatsHword_pet_addCurNaviHPCapped(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsHword);
    return (call_GetCurPETNaviStatsHword_result_pet_addCurNaviHPCapped){ R0, R3 };
}

typedef struct { u32 r2, r3; } call_SetCurPETNaviStatsHword_result_pet_addCurNaviHPCapped;
/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline call_SetCurPETNaviStatsHword_result_pet_addCurNaviHPCapped call_SetCurPETNaviStatsHword_pet_addCurNaviHPCapped(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
    return (call_SetCurPETNaviStatsHword_result_pet_addCurNaviHPCapped){ R2, R3 };
}

/* Navi stat offsets for the PET Navi stat helpers: current HP and max HP. */
#define NAVI_STAT_CUR_HP_pet_addCurNaviHPCapped 0x40
#define NAVI_STAT_MAX_HP_pet_addCurNaviHPCapped 0x42

/* Add `amount` to the active Navi's current HP, capped at its max HP.
 * r6_in is the entry r0, which the original stores in r6 and passes to
 * reloadCurNaviStatBoosts_813c3ac. r5_in, r9_in, r11_in and r12_in are the
 * entry values that the same call reads. */
static void add_curnavi_hp_capped(u32 r6_in, u32 amount, u32 r5_in,
                                  u32 r9_in, u32 r11_in, u32 r12_in) {
    u32 navi = call_GetCurPETNavi_pet_addCurNaviHPCapped().r0;

    /* Reload the Navi's stat boosts before reading or writing HP. */
    call_reloadCurNaviStatBoosts_813c3ac(navi, r5_in, r6_in, amount,
                                         r9_in, r11_in, r12_in);

    /* Add the amount to current HP. */
    u32 cur_hp = call_GetCurPETNaviStatsHword_pet_addCurNaviHPCapped(navi, NAVI_STAT_CUR_HP_pet_addCurNaviHPCapped).r0;
    u32 new_hp = cur_hp + amount;
    call_SetCurPETNaviStatsHword_pet_addCurNaviHPCapped(navi, NAVI_STAT_CUR_HP_pet_addCurNaviHPCapped, new_hp);

    /* Clamp to max HP. The comparison is signed, as in the original bge. */
    u32 max_hp = call_GetCurPETNaviStatsHword_pet_addCurNaviHPCapped(navi, NAVI_STAT_MAX_HP_pet_addCurNaviHPCapped).r0;
    if ((s32)max_hp >= (s32)new_hp)
        return;
    call_SetCurPETNaviStatsHword_pet_addCurNaviHPCapped(navi, NAVI_STAT_CUR_HP_pet_addCurNaviHPCapped, max_hp);
}

/* Shared exit of pet_addCurNaviHPCapped. The clamp decision is already made
 * by the time control gets here, so there is no typed work left to do. */
static void pet_addCurNaviHPCapped_exit(void) {
}

/* pet_addCurNaviHPCapped: r0 = saved value for the reload, r1 = HP amount to add.
 * The generated wrappers overwrite r4-r7, but the original pushes and pops
 * them, so the adapter writes the entry values back before returning. */
Next pet_addCurNaviHPCapped(void) {
    u32 entry_regs[4] = {R4, R5, R6, R7};
    add_curnavi_hp_capped(R0, R1, R5, R9, R11, R12);
    R4 = entry_regs[0];
    R5 = entry_regs[1];
    R6 = entry_regs[2];
    R7 = entry_regs[3];
    RETURN_TO_CALLER();
}

/* locret_803CFAE is the final pop of pet_addCurNaviHPCapped. Its typed tail does
 * nothing, and the pop restores r4-r7 and the return address from the frame
 * that the jumping function pushed. */
Next locret_803CFAE(void) {
    pet_addCurNaviHPCapped_exit();
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── pet_updateNaviStatByte9FromKeyItems ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_SetCurPETNaviStatsByte_result;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result call_SetCurPETNaviStatsByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0, R3 };
}

#define NAVI_STAT_BYTE9 9        /* stat slot written by both SetCurPETNaviStatsByte calls */
#define NAVI_STAT_MAX   0x63     /* the computed value is clamped to this */

/* Recomputes the navi stat from the key items counters at toolkit->KeyItems + 0x72..0x74.
 * The value is b0 + 2*b1 + 3*b2 + 4, clamped to NAVI_STAT_MAX. It is written to
 * stat slot 9 for navi 0 and then to stat slot 9 of the current PET navi. */
static void update_navi_stat_byte9_from_key_items(Toolkit *toolkit) {
    u32 key_items = toolkit->KeyItemsPtr;

    u32 count_a = LD8(key_items + 0x72);
    u32 count_b = LD8(key_items + 0x73);
    u32 count_c = LD8(key_items + 0x74);

    s32 stat = count_a + count_b * 2 + count_c * 3 + 4;
    if (stat > NAVI_STAT_MAX)
        stat = NAVI_STAT_MAX;

    call_SetCurPETNaviStatsByte(0, NAVI_STAT_BYTE9, stat);

    call_GetCurPETNavi_result current = call_GetCurPETNavi();
    call_SetCurPETNaviStatsByte(current.r0, NAVI_STAT_BYTE9, stat);
}

/* pet_updateNaviStatByte9FromKeyItems: r10 = toolkit -> r1 r2 r3 (left by the last call) */
Next pet_updateNaviStatByte9FromKeyItems(void) {
    update_navi_stat_byte9_from_key_items(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── GiveZenny ── */
#define MAX_ZENNY 999999

/* GiveZenny(r0 = amount): add zenny to the (encrypted) player's wallet.
 * Returns 0 in r0 on success, 1 if the wallet failed its integrity check,
 * or the post-encryption status: 1 = already had the maximum, 2 = capped
 * at the maximum. */
Next GiveZenny(void) {
    u32 savedR4 = R4; /* r4-r7 are preserved for the caller */
    u32 amount = R0;

    /* Verify the wallet's checksum; a mismatch means it was tampered with. */
    GUEST_CALL(encryption_zenny_8006f78);
    if (!ZERO_FLAG()) {
        R0 = 1;
        RETURN_TO_CALLER();
    }

    u32 gameState = LD32(R10 + oToolkit_GameStatePtr);
    u32 zenny = LD32(gameState + oGameState_ProtectedZenny);
    u32 status;

    if (zenny == MAX_ZENNY) {
        /* Wallet is already full; the amount is refused. */
        status = 1;
    } else {
        zenny += amount;
        if ((s32)zenny > (s32)MAX_ZENNY) {
            /* Amount would overflow the wallet; cap it. */
            status = 2;
            zenny = MAX_ZENNY;
        } else {
            status = 0;
        }
    }
    ST32(gameState + oGameState_ProtectedZenny, zenny);

    /* Re-encrypt the wallet with the new value. */
    R0 = status;
    R1 = zenny;
    R2 = gameState;
    R3 = status;
    R4 = MAX_ZENNY;
    GUEST_CALL(encryption_zenny_8006f54);
    R4 = savedR4;

    RETURN_TO_CALLER();
}

/* ── protectZenny_803D02C ── */
u32 check_zenny_encryption(void);
/* generated wrapper: encryption_zenny_8006f78 calls its typed function check_zenny_encryption directly (C values, no guest registers) */
static inline bool call_encryption_78(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 toolkit) {
    u32 result = check_zenny_encryption();
    return !(result == 0);
}

void update_zenny_checksum_encryption_zenny_8006f54(void);
/* generated wrapper: encryption_zenny_8006f54 calls its typed function update_zenny_checksum_encryption_zenny_8006f54 directly (C values, no guest registers) */
static inline void call_encryption_54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 toolkit) {
    update_zenny_checksum_encryption_zenny_8006f54();
}

/* Write arg0 into ProtectedZenny and re-encrypt, but only when the
 * zenny integrity check (encryption_zenny_8006f78) signals success. */
static void protect_zenny(u32 arg0, u32 arg1, u32 arg2, u32 arg3,
                          u32 arg4, u32 arg5, u32 arg6, u32 arg7,
                          Toolkit *toolkit) {
    if (call_encryption_78(arg0, arg1, arg2, arg3,
                           arg4, arg5, arg6, arg7, (u32)(uintptr_t)toolkit))
        return;

    /* R0 still holds arg0 (encryption_78 preserves it) */
    GameState *game_state = toolkit->GameStatePtr;
    game_state->ProtectedZenny = arg0;
    call_encryption_54(arg0, (uintptr_t)game_state, arg2, arg3,
                       arg4, arg5, arg6, arg7, (u32)(uintptr_t)toolkit);
}

/* protectZenny_803D02C(r0..r7 = caller state, r10 = Toolkit)
 *   -> r0..r7 preserved, r1 = last callee result, nz/c/v from callee */
Next protectZenny_803D02C(void) {
    protect_zenny(R0, R1, R2, R3, R4, R5, R6, R7, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── TakeZenny ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* The check's results: check_unk0..7 are not identified yet; check_passed is the Z flag
 * (set when the zenny value passes its check); result_negative is the N flag. */
typedef struct { u32 check_unk0, check_unk1, check_unk2, check_unk3,
                  check_unk4, check_unk5, check_unk6, check_unk7;
                  bool check_passed, result_negative; } call_encryption_zenny_8006f78_result;
/* register form: generated wrapper: encryption_zenny_8006f78 has no typed C interface yet */
static inline call_encryption_zenny_8006f78_result call_encryption_zenny_8006f78(void) {
    GUEST_CALL(encryption_zenny_8006f78);
    return (call_encryption_zenny_8006f78_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* TakeZenny result codes */
enum {
    TAKE_ZENNY_OK = 0,
    TAKE_ZENNY_NONE_OWNED = 1,
    TAKE_ZENNY_FAILED = 2      /* not enough zenny, or the protection check failed */
};

/* Re-encrypts the zenny counter and its mirror in the game state, and returns the value
 * the routine leaves in its result register. Defined here because the linker needs a
 * definition; the body is the call to encryption_zenny_8006f54 that the wrapper made.
 * Note: the request gave the return type as void, but the caller reads the returned value,
 * so it is u32 here. Confirm this against the typed definition before merging.
 * register form: encryption_zenny_8006f54 has no typed C interface yet, and it reads and
 * writes r0-r3 through the caller's setup, so it is called through GUEST_CALL. */
u32 update_zenny_checksum(void) {
    GUEST_CALL(encryption_zenny_8006f54);
    return R0;
}

/* register form: encryption_zenny_8006f54 has no parameters in its wrapper, but it hands
 * r0-r3 back to TakeZenny's caller, so the values the original holds in them at the call
 * must be in the registers. Returns r0 as the callee leaves it. */
static u32 reencrypt_zenny(u32 status, u32 zenny, u32 game_state) {
    R0 = status;
    R1 = zenny;
    R2 = game_state;
    R3 = status;
    return update_zenny_checksum();
}

/* Spend `amount` zenny. The balance is left unchanged if the player cannot afford it. */
static u32 take_zenny(u32 amount) {
    /* Z clear: the protected zenny value failed its check */
    if (!call_encryption_zenny_8006f78().check_passed)
        return TAKE_ZENNY_FAILED;

    u32 game_state = (uintptr_t)eToolkit.GameStatePtr;
    u32 zenny = G(GameState, game_state)->ProtectedZenny;
    u32 status;

    if (zenny == 0) {
        status = TAKE_ZENNY_NONE_OWNED;
    } else if ((s32)zenny >= (s32)amount) {
        zenny -= amount;
        status = TAKE_ZENNY_OK;
    } else {
        status = TAKE_ZENNY_FAILED;
    }

    G(GameState, game_state)->ProtectedZenny = zenny;
    return reencrypt_zenny(status, zenny, game_state);
}

/* TakeZenny(r0 = amount) -> r0 = result code */
Next TakeZenny(void) {
    R0 = take_zenny(R0);
    RETURN_TO_CALLER();
}

/* ── protectedZennyOrZero_803D06C ── */
u32 check_zenny_encryption(void);
/* generated wrapper: encryption_zenny_8006f78 calls its typed function check_zenny_encryption directly (C values, no guest registers) */
static inline bool call_encrypted_zenny_check_failed(u32 zenny, u32 arg1, u32 toolkit) {
    u32 result = check_zenny_encryption();
    return !(result == 0);
}

/* Return the protected zenny (via toolkit → game state) when the encryption
 * check passes, or 0 when it fails.  Overwrites R1 with the game-state pointer
 * on the success path, matching the original's MOV/LDR sequence. */
u32 protected_zenny_or_zero(u32 zenny, u32 arg1, u32 toolkit) {
    if (call_encrypted_zenny_check_failed(zenny, arg1, toolkit))
        return 0;
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    /* register form: the original overwrites r1 with the game-state pointer
       before using it to load the protected zenny */
    R1 = game_state;
    return LD32(game_state + oGameState_ProtectedZenny);
}

/* protectedZennyOrZero_803D06C(r0 = zenny, r1 = arg1, r10 = toolkit) -> r0 = protected zenny or 0 */
Next protectedZennyOrZero_803D06C(void) {
    R0 = protected_zenny_or_zero(R0, R1, R10);
    RETURN_TO_CALLER();
}

/* ── GiveBugfrags ── */
/* GiveBugfrags(r0 = amount):
 * Credit BugFrags to the tamper-protected counter in the game state.
 * The counter saturates at 9999 and is re-encrypted after the update.
 * Returns a status code (also passed to the re-encryption helper):
 *   0 = added normally, 1 = counter already at the cap,
 *   2 = amount clamped at the cap.
 * If the counter's integrity check fails, returns 1 without touching it.
 *
 * Like the original (push/pop {r4-r7}), r4-r7 must come out unchanged,
 * even though r4 is temporarily loaded with the cap for the helper call. */
#define BUGFRAGS_COUNTER_MAX 0x270Fu /* dword_803D0B0: cap of 9999 frags */

Next GiveBugfrags(void) {
    u32 amount = R0;
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;

    /* Verify the protected counter's checksum before modifying it;
     * a nonzero result means the counter was tampered with. */
    GUEST_CALL(encryption_bugfrags_8006fd0);
    if (!ZERO_FLAG()) {
        R0 = 1;
        R4 = savedR4;
        R5 = savedR5;
        R6 = savedR6;
        R7 = savedR7;
        RETURN_TO_CALLER();
    }

    u32 gameState = LD32(R10 + oToolkit_GameStatePtr);
    u32 count = LD32(gameState + oGameState_ProtectedBugfrags);
    u32 status;

    if (count == BUGFRAGS_COUNTER_MAX) {
        /* Already full: keep the counter as-is. */
        status = 1;
    } else {
        count += amount;
        if ((s32)count > (s32)BUGFRAGS_COUNTER_MAX) {
            /* Overflow: clamp the counter at the cap. */
            status = 2;
            count = BUGFRAGS_COUNTER_MAX;
        } else {
            status = 0;
        }
    }

    ST32(gameState + oGameState_ProtectedBugfrags, count);

    /* Re-encrypt the counter; the status code is encrypted alongside it,
     * so pass it in r0. r1-r3 carry the updated counter/state/status,
     * and r4 holds the cap the helper compares against. */
    R1 = count;
    R2 = gameState;
    R3 = status;
    R4 = BUGFRAGS_COUNTER_MAX;
    R0 = status;
    GUEST_CALL(encryption_bugfrags_8006fac);

    /* Restore the saved registers, as the original's pop {r4-r7,pc} does. */
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── bugfrags_syncProtectedCounters ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 protectedBugfrags;                 /* the protected BugFrag count the check returns */
    u32 extra1, extra2, extra3, extra4, extra5, extra6, extra7;   /* other check outputs, not used here */
    bool z, n, c, v;
} call_encryption_bugfrags_8006fd0_result;
/* register form: generated wrapper: encryption_bugfrags_8006fd0 has no typed C interface yet */
static inline call_encryption_bugfrags_8006fd0_result call_encryption_bugfrags_8006fd0(void) {
    GUEST_CALL(encryption_bugfrags_8006fd0);
    return (call_encryption_bugfrags_8006fd0_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void encryption_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fac calls its typed function encryption_bugfrags directly (C values, no guest registers) */
static inline void call_encryption_bugfrags_8006fac(void) {
    encryption_bugfrags();
}

/* If the protected bugfrag counter passes its check, copy the value it returns
 * into the game state, then run the counter's follow-up routine (8006fac).
 * The outputs left by the last callee are kept as they are. */
static void sync_protected_bugfrags(void) {
    call_encryption_bugfrags_8006fd0_result check = call_encryption_bugfrags_8006fd0();

    if (!check.z)   /* Z clear: the check failed, leave the saved value alone */
        return;

    GameState *state = eToolkit.GameStatePtr;
    state->ProtectedBugfrags = check.protectedBugfrags;
    call_encryption_bugfrags_8006fac();
}

Next bugfrags_syncProtectedCounters(void) {
    sync_protected_bugfrags();
    RETURN_TO_CALLER();
}

/* ── TakeBugfrags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_encryption_bugfrags_8006fd0_result_TakeBugfrags;
/* register form: generated wrapper: encryption_bugfrags_8006fd0 has no typed C interface yet */
static inline call_encryption_bugfrags_8006fd0_result_TakeBugfrags call_encryption_bugfrags_8006fd0_TakeBugfrags(void) {
    GUEST_CALL(encryption_bugfrags_8006fd0);
    return (call_encryption_bugfrags_8006fd0_result_TakeBugfrags){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_encryption_bugfrags_8006fac_result;
/* register form: generated wrapper: encryption_bugfrags_8006fac has no typed C interface yet */
static inline call_encryption_bugfrags_8006fac_result call_encryption_bugfrags_8006fac_TakeBugfrags(void) {
    GUEST_CALL(encryption_bugfrags_8006fac);
    return (call_encryption_bugfrags_8006fac_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

enum {
    BUGFRAGS_TAKEN = 0,
    BUGFRAGS_EMPTY = 1,
    BUGFRAGS_FAILED = 2,
};

static u32 take_bugfrags(u32 amount) {
    call_encryption_bugfrags_8006fd0_result_TakeBugfrags check =
        call_encryption_bugfrags_8006fd0_TakeBugfrags();

    if (!check.z)
        return BUGFRAGS_FAILED;

    u32 gameState = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u32 balance = LD32(gameState + oGameState_ProtectedBugfrags);
    u32 status;

    if (balance == 0) {
        status = BUGFRAGS_EMPTY;
    } else if ((s32)balance >= (s32)amount) {
        balance -= amount;
        status = BUGFRAGS_TAKEN;
    } else {
        status = BUGFRAGS_FAILED;
    }

    ST32(gameState + oGameState_ProtectedBugfrags, balance);

    /* register form: The encryption wrapper takes no explicit arguments,
     * but must preserve the transaction results and the flags from MOV. */
    R0 = status;
    R1 = balance;
    R2 = gameState;
    R3 = status;
    SET_FLAGS_ADD(status, 0);
    return call_encryption_bugfrags_8006fac_TakeBugfrags().r0;
}

Next TakeBugfrags(void) {
    R0 = take_bugfrags(R0);
    RETURN_TO_CALLER();
}

/* ── gameState_getProtectedBugfrags_803D0F4 ── */
BugfragCheck verify_protected_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fd0 calls its typed function verify_protected_bugfrags directly (C values, no guest registers) */
static inline bool call_encryption_bugfrags_succeeded(u32 arg0, u32 arg1) {
    BugfragCheck result = verify_protected_bugfrags();
    return !(result.mismatch == 0);
}


/* Return the protected-bugfrags value from the game state, or 0 if encryption is active. */
BugfragsCheck get_protected_bugfrags(u32 arg0, u32 arg1) {
    if (call_encryption_bugfrags_succeeded(arg0, arg1))
        return (BugfragsCheck){ 0, arg1 };

    GameState *game_state = eToolkit.GameStatePtr;
    return (BugfragsCheck){ game_state->ProtectedBugfrags, (u32)(uintptr_t)game_state };
}

/* gameState_getProtectedBugfrags_803D0F4(r0, r1) -> r0 (bugfrags or 0), r1 (game state ptr) */
Next gameState_getProtectedBugfrags_803D0F4(void) {
    BugfragsCheck check = get_protected_bugfrags(R0, R1);
    R0 = check.bugfrags;
    R1 = check.state_ptr;
    RETURN_TO_CALLER();
}

/* ── GiveNaviCustPrograms ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* battleObject_findSlotByAlliance_803D148 returns the table position of the matching
 * battle object slot. aux2, aux4, aux6 and aux7 are leftovers of the lookup that
 * GiveItem's wrapper does not read. aux5 and aux7 are staged as GiveItem's inputs. */
typedef struct { u32 table_pos, aux2, aux4, aux5, aux6, aux7; } call_sub_803D148_result_GiveNaviCustPrograms;
/* register form: generated wrapper: battleObject_findSlotByAlliance_803D148 has no typed C interface yet */
static inline call_sub_803D148_result_GiveNaviCustPrograms call_sub_803D148_GiveNaviCustPrograms(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_findSlotByAlliance_803D148);
    return (call_sub_803D148_result_GiveNaviCustPrograms){ R0, R2, R4, R5, R6, R7 };
}

/* GiveItem's status plus the leftover outputs that the caller still expects. */
typedef struct { u32 status, out1, out2, out3, out5, out6, out7, out8, out9, out10, out11, out12; } call_GiveItem_result;
/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline call_GiveItem_result call_GiveItem(u32 r0, u32 r1, u32 r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
    return (call_GiveItem_result){ R0, R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* GiveNaviCustPrograms (0x0803D108): find the battle object for the lookup key, then
 * hand its program to the player through GiveItem. Returns GiveItem's status.
 *
 * Why the wrappers stay: the typed functions find_battle_object_by_alliance and
 * give_item_GiveItem are not declared in any project header (the build reports
 * implicit declarations), and GiveItem also leaves outputs (out1..out12) that the
 * caller depends on. A typed call that returns only the status would drop them,
 * so the calls go through the wrappers for now. The status is returned as a value
 * and the adapter writes it to R0. */
static u32 give_navi_cust_programs(u32 lookup_key, u32 lookup_ctx, u32 quantity,
                                   u32 ctx8, u32 ctx9, u32 ctx11, u32 ctx12) {
    /* Find the program slot for this lookup. */
    call_sub_803D148_result_GiveNaviCustPrograms found =
        call_sub_803D148_GiveNaviCustPrograms(lookup_key, lookup_ctx);

    /* Hand the program to the player. */
    call_GiveItem_result given = call_GiveItem(found.table_pos, quantity,
                                               found.aux5, found.aux7,
                                               ctx8, ctx9, ctx11, ctx12);

    return given.status;
}

/* Adapter. It restores the caller's R4 after the calls, as the original's pop does.
 * R0 carries GiveItem's status back to the caller. */
Next GiveNaviCustPrograms(void) {
    u32 saved_r4 = R4;

    R0 = give_navi_cust_programs(R0, R1, R2, R8, R9, R11, R12);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── TakeNaviCustPrograms ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_battleObject_findSlotByAlliance_803D148_result;
/* register form: generated wrapper: battleObject_findSlotByAlliance_803D148 has no typed C interface yet */
static inline call_battleObject_findSlotByAlliance_803D148_result call_battleObject_findSlotByAlliance_803D148(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_findSlotByAlliance_803D148);
    return (call_battleObject_findSlotByAlliance_803D148_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r5, r6, r7; } call_TakeItem_result;
/* register form: generated wrapper: TakeItem has no typed C interface yet */
static inline call_TakeItem_result call_TakeItem(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TakeItem);
    return (call_TakeItem_result){ R2, R3, R5, R6, R7 };
}

/* Take `count` NaviCust programs from the player's inventory.
 * findSlotByAlliance_803D148 turns (program, variant) into the inventory item to remove.
 * The count is held across that lookup and then handed to TakeItem.
 * The registers the caller reads back are the ones the two callees leave behind. */
static void take_navicust_programs(u32 program, u32 variant, u32 count) {
    u32 item = call_battleObject_findSlotByAlliance_803D148(program, variant).r0;
    call_TakeItem(item, count);
}

/* TakeNaviCustPrograms(r0 = program, r1 = variant, r2 = count) */
Next TakeNaviCustPrograms(void) {
    take_navicust_programs(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── npc_checkKeyItemTrampoline_803D138 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_battle_object_by_alliance(u32 table, u32 alliance);
/* generated wrapper: battleObject_findSlotByAlliance_803D148 calls its typed function find_battle_object_by_alliance directly (C values, no guest registers) */
static inline u32 call_sub_803D148(u32 table, u32 alliance) {
    return find_battle_object_by_alliance(table, alliance);
}

typedef struct { u32 owned_flag, aux_1, aux_2, aux_3, aux_5, aux_6, aux_7; } call_CheckKeyItem_result;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result call_CheckKeyItem(u32 r0) {
    R0 = r0;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result){ R0, R1, R2, R3, R5, R6, R7 };
}

/* Result of the key-item check sequence: only owned_flag and aux_2 are used by the caller.
 * The other values are left as the callees return them and are not read here. */
typedef struct {
    u32 owned_flag;
    u32 aux_2;
} sub_803D138_out;

/* Finds the first battle object slot matching the alliance, then checks whether the
 * player owns the key item stored in that slot. */
static sub_803D138_out do_key_item_sequence(u32 alliance, u32 search_arg) {
    u32 slot = call_sub_803D148(alliance, search_arg);
    call_CheckKeyItem_result key_item = call_CheckKeyItem(slot);

    sub_803D138_out out;
    out.owned_flag = key_item.owned_flag;
    out.aux_2 = key_item.aux_2;
    return out;
}

/* npc_checkKeyItemTrampoline_803D138(r0 = id, r1 = ?, r2 = pointer, r10 = toolkit, lr)
 * -> r0, r2  (the other registers are preserved via pop {r4} and callee behaviour) */
Next npc_checkKeyItemTrampoline_803D138(void) {
    u32 saved_r4 = R4;
    R4 = R2;  /* original: mov r4, r2 – stash pointer for callee sequence */
    sub_803D138_out out = do_key_item_sequence(R0, R1);
    R0 = out.owned_flag;
    R2 = out.aux_2;
    R4 = saved_r4;  /* original: pop {r4, pc} – restore callee-saved r4 */
    RETURN_TO_CALLER();
}

/* ── battleObject_findSlotByAlliance_803D148 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_battleObject_getByIndex_813B780_result;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result call_battleObject_getByIndex_813B780(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result){ R0, R2 };
}

/* Returns table + index for the first of the four battle objects (at
 * table - 0x90 + index, via battleObject_getByIndex_813B780) whose alliance
 * byte (offset 3) equals alliance, or 0 if none match. */
u32 find_battle_object_by_alliance(u32 table, u32 alliance) {
    u32 base = table - 0x90;
    u32 index;

    for (index = 0; index < 4; index++) {
        u32 object = call_battleObject_getByIndex_813B780(base + index).r0;
        if (LD8(object + 3) == alliance)
            return table + index;
    }
    return 0;
}

/* battleObject_findSlotByAlliance_803D148(r0 = table, r1 = alliance) -> r0; r2 is left by the last getByIndex call. */
Next battleObject_findSlotByAlliance_803D148(void) {
    R0 = find_battle_object_by_alliance(R0, R1);
    RETURN_TO_CALLER();
}

/* ── logoScreen_init_803D1A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_ZeroFillByWord_result_logoScreen_init_803D1A8;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_logoScreen_init_803D1A8 call_ZeroFillByWord_logoScreen_init_803D1A8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_logoScreen_init_803D1A8){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* logoScreen_init_803D1A8: 0803D1A8-0803D1CA THUMB, bn6f asm03_1_1.s:9946
 * Entry logoScreen_init_803D1A8 starts the logo screen with state 1.
 * Entry call_803D1AC starts it with state 0. Both share this body.
 * Records the new logo state, then asks the main loop to switch to the logo
 * dispatcher (main state 0x10). Returns r0 = 0x10 and r1 = the jump-index
 * pointer. */

#define MAIN_STATE_LOGO_DISPATCH 0x10


LogoInitResult logo_screen_begin(u8 state) {
    /* Clear the logo screen state block (8 bytes). */
    call_ZeroFillByWord_logoScreen_init_803D1A8(A_eLogoScreenState, 8);

    /* Store the requested state into the cleared block. */
    ST8(A_eLogoScreenState + oLogoScreenState_State, state);

    /* Ask the main loop to switch to the logo dispatcher. */
    u32 jump_index_ptr = LD32(A_eToolkit + oToolkit_MainJumptableIndexPtr);
    ST8(jump_index_ptr, MAIN_STATE_LOGO_DISPATCH);

    LogoInitResult result = { MAIN_STATE_LOGO_DISPATCH, jump_index_ptr };
    return result;
}

/* logoScreen_init_803D1A8: head sets state 1 (mov r0, #1), then shared body. */
Next logoScreen_init_803D1A8(void) {
    LogoInitResult result = logo_screen_begin(1);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* call_803D1AC: entry point into the shared body with state 0 (mov r0, #0). */
Next call_803D1AC(void) {
    LogoInitResult result = logo_screen_begin(0);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── logoScreen_dispatch_803D1CA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_startScreen_AnimatePressStart_803E938_result;
/* register form: generated wrapper: startScreen_AnimatePressStart_803E938 has no typed C interface yet */
static inline call_startScreen_AnimatePressStart_803E938_result call_startScreen_AnimatePressStart_803E938(u32 r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(startScreen_AnimatePressStart_803E938);
    return (call_startScreen_AnimatePressStart_803E938_result){ R2, R8, R9, R10, R11, R12 };
}

/* logoScreen_dispatch_803D1CA: 0803D1CA-0803D1FC THUMB, bn6f asm03_1_1.s:9662
 *
 * Runs the current logo-screen state handler from a table indexed by the
 * state's index byte, then runs the press-start animation step.
 * The original saves r4-r7 on entry and restores them on exit, so the
 * caller sees them unchanged.
 */

/* register form: the state handler takes its LogoScreenState block in r5,
 * which GUEST_CALL_ADDR does not set. */
static void call_state_handler(u32 handler, u32 state) {
    R5 = state;
    GUEST_CALL_ADDR(handler);
}

typedef struct {
    u32 r4, r5, r6, r7;             /* restored to their entry values */
    u32 r8, r9, r10, r11, r12;      /* results of the animation step */
} LogoDispatchRegs;

static LogoDispatchRegs logoScreen_dispatch(u32 entry_r4, u32 entry_r5,
                                            u32 entry_r6, u32 entry_r7,
                                            u32 r8_in, u32 r9_in,
                                            u32 r11_in, u32 r12_in) {

    /* The state index is a byte; each table entry is one 32-bit handler address. */
    u32 index = eLogoScreenState.Index_00;
    u32 handler = off_803D1E4[index / sizeof(*off_803D1E4)];
    call_state_handler(handler, A_eLogoScreenState);

    /* The animation step takes the state block in r5 and r7 as the original does. */
    call_startScreen_AnimatePressStart_803E938_result res =
        call_startScreen_AnimatePressStart_803E938(A_eLogoScreenState, entry_r7, r8_in, r9_in,
                                                   r11_in, r12_in);

    LogoDispatchRegs out;
    out.r4 = entry_r4;
    out.r5 = entry_r5;
    out.r6 = entry_r6;
    out.r7 = entry_r7;
    out.r8 = res.r8;
    out.r9 = res.r9;
    out.r10 = res.r10;
    out.r11 = res.r11;
    out.r12 = res.r12;
    return out;
}

Next logoScreen_dispatch_803D1CA(void) {
    LogoDispatchRegs out = logoScreen_dispatch(R4, R5, R6, R7, R8, R9, R11, R12);
    /* One statement writes back every output register. */
    (R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7, R8 = out.r8,
     R9 = out.r9, R10 = out.r10, R11 = out.r11, R12 = out.r12);
    RETURN_TO_CALLER();
}

/* ── logoScreen_init_803D1FC ── */
/* register form: calls toolkit_applyOverlayPalette_80015FC outside this file, which has no typed C interface yet */
static void call_sub_80015FC(u32 arg) {
    R0 = arg;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
}

/* register form: calls SetRenderInfoLCDControl outside this file, which has no typed C interface yet */
static void call_SetRenderInfoLCDControl(u16 lcd_control, u32 fade_mode) {
    R4 = fade_mode;
    R0 = lcd_control;
    GUEST_CALL(SetRenderInfoLCDControl);
}

/* register form: calls renderInfo_8001788 outside this file, which has no typed C interface yet */
static void call_renderInfo_8001788(void) {
    GUEST_CALL(renderInfo_8001788);
}

/* register form: calls renderInfo_80017A0 outside this file, which has no typed C interface yet */
static void call_renderInfo_80017A0(void) {
    GUEST_CALL(renderInfo_80017A0);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void call_SetScreenFade(s32 fade_mode, s32 level) {
    R0 = fade_mode;
    R1 = level;
    GUEST_CALL(SetScreenFade);
}

/* register form: calls resetAllGraphicsState_8005F40 outside this file, which has no typed C interface yet */
static void call_resetAllGraphicsState_8005F40(u32 fade_mode) {
    R4 = fade_mode;
    GUEST_CALL(resetAllGraphicsState_8005F40);
}

/* register form: calls runSetupStepAndClearWorkArea_8005F6C outside this file, which has no typed C interface yet */
static void call_runSetupStepAndClearWorkArea_8005F6C(void) {
    GUEST_CALL(runSetupStepAndClearWorkArea_8005F6C);
}

/* register form: calls sprite_initBattleFadeGfxState_80027C4 outside this file, which has no typed C interface yet */
static void call_sub_80027C4(void) {
    GUEST_CALL(sprite_initBattleFadeGfxState_80027C4);
}

/* register form: calls logoScreen_loadLogoTiles_803D2B8 outside this file, which has no typed C interface yet */
static void call_logoScreen_loadLogoTiles_803D2B8(void) {
    GUEST_CALL(logoScreen_loadLogoTiles_803D2B8);
}

/* register form: calls music_80005F2 outside this file, which has no typed C interface yet */
static void call_music_80005F2(u8 bg_music_indicator) {
    R0 = bg_music_indicator;
    GUEST_CALL(music_80005F2);
}

/* Initialise the logo/title screen: configure LCD control, fade in, reset graphics,
 * load logo tiles, start BGM, and advance the state machine to index 4.
 * Returns the fade mode (r4): 4 when the transition flag is set, 0xC otherwise. */
static u32 logoScreen_init(LogoScreenState *state) {
    call_sub_80015FC(0xe);

    /* offset 5 flag selects fade mode and LCD bits */
    u8 transition_flag = state->State;
    u32 fade_mode = (transition_flag != 0) ? 4 : 0xC;
    u16 lcd_control = (transition_flag != 0) ? 0xC0 : 0x40;

    call_SetRenderInfoLCDControl(lcd_control, fade_mode);
    call_renderInfo_8001788();
    call_renderInfo_80017A0();
    call_SetScreenFade(fade_mode, 0xFF);
    call_resetAllGraphicsState_8005F40(fade_mode);
    call_runSetupStepAndClearWorkArea_8005F6C();
    call_sub_80027C4();
    call_logoScreen_loadLogoTiles_803D2B8();

    /* Logo-screen BGM (indicator 0x63) */
    call_music_80005F2(0x63);

    /* Advance state to index 4 so logoScreen_dispatch_803D1CA triggers the next step */
    state->Index_00 = 4;

    return fade_mode;
}

/* logoScreen_init_803D1FC(r5 = *LogoScreenState) -> r0=4, r4=fade_mode, nz/c/v */
Next logoScreen_init_803D1FC(void) {
    R4 = logoScreen_init(G(LogoScreenState, R5));
    R0 = 4;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── logoScreen_setupFadeWait ── */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_logoScreen_setupFadeWait(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

typedef struct {
    u32 fadeParameter, fadeData, fadeControl, stateAddr;
    bool carry, overflow;
} call_SetScreenFade_result;

/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade_logoScreen_setupFadeWait(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LOGO_DISPLAY_CONTROL = 0x1F40,
    LOGO_FADE_ID = 8,
    LOGO_FADE_SPEED = 8,
    LOGO_WAIT_FRAMES = 180,
    LOGO_WAIT_TIMER_BYTE = 3,
    LOGO_WAIT_STATE = 8
};

/* Enable the display, start the requested fade and arm the logo wait timer. */
static void setup_logo_fade_wait(LogoScreenState *state) {
    call_SetRenderInfoLCDControl_logoScreen_setupFadeWait(LOGO_DISPLAY_CONTROL);

    u32 fadeId = state->State != 0 ? 0 : LOGO_FADE_ID;
    call_SetScreenFade_logoScreen_setupFadeWait(fadeId, LOGO_FADE_SPEED);

    state->pad_01[LOGO_WAIT_TIMER_BYTE] = LOGO_WAIT_FRAMES;
    state->Index_00 = LOGO_WAIT_STATE;
}

Next logoScreen_setupFadeWait(void) {
    setup_logo_fade_wait(G(LogoScreenState, R5));
    RETURN_TO_CALLER();
}

/* ── tickLogoScreenFade_803D274 ── */
/* LogoScreenState field offsets */
#define oLogoScreenState_Index_00_sub_803D274   0   /* u8: dispatch state index */
#define oLogoScreenState_Counter    4   /* u8: fade countdown */

#define FADE_NEXT_DURATION  0xC
#define FADE_NEXT_STRENGTH  0x10

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_fade_not_active(void) {
    u32 result = screen_fade_active_flag();
    return ((u32)result == (u32)1);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void start_next_fade(void) {
    R0 = FADE_NEXT_DURATION;
    R1 = FADE_NEXT_STRENGTH;
    GUEST_CALL(SetScreenFade);
}

/*
 * Tick the logo-screen fade countdown.
 *
 * If the screen fade is not active, or the decremented counter is still
 * positive, the countdown simply stops.  Otherwise the next fade is
 * started and the dispatch index is advanced.
 *
 * Returns the final R0 value for the caller:
 *   – 0x00 on "fade not active" (pass through IsScreenFadeActive's R0;
 *     the helper's GUEST_CALL already set r1-r3 / c / v).
 *   – the decremented counter (1..254) on "still counting" (r1-r3 / c / v
 *     remain from IsScreenFadeActive's GUEST_CALL).
 *   – 0x0C on "countdown expired" (r1-r3 / c / v remain from
 *     SetScreenFade's GUEST_CALL; flags are callee-owned).
 */
static u32 logo_fade_tick(u32 state) {
    if (call_fade_not_active())
        return 0;

    /* Decrement the u8 countdown at state+4. */
    u32 counter = LD8(state + oLogoScreenState_Counter) - 1;
    ST8(state + oLogoScreenState_Counter, counter);

    if ((s32)counter > 0)            /* still counting – stop here */
        return counter;

    /* Countdown expired: chain the next fade stage. */
    start_next_fade();
    ST8(state + oLogoScreenState_Index_00_sub_803D274, FADE_NEXT_DURATION);

    return FADE_NEXT_DURATION;       /* 0x0C */
}

/* tickLogoScreenFade_803D274(r5 = LogoScreenState*) -> (r0, nz c v, r1 r2 r3, lr) */
Next tickLogoScreenFade_803D274(void) {
    u32 r0 = logo_fade_tick(R5);
    R0 = r0;
    SET_FLAGS_NZ(r0);
    RETURN_TO_CALLER();
}

/* ── logoScreen_handleFade_803D298 ── */
/* Logo state index that queues logoScreen_finish. */
enum { LOGO_STATE_QUEUE_FINISH = 0x10 };

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_is_screen_fade_active_sub_803D298(bool *fade_active) {
    u32 result = screen_fade_active_flag();
    *fade_active = ((u32)result == (u32)1);
    return result;
}

/* Skip the logo-finish trigger while a screen fade is running.
 * While the fade is active, return the slot's active flag unchanged.
 * Otherwise set the logo state index to LOGO_STATE_QUEUE_FINISH, which queues logoScreen_finish. */
static u32 logo_screen_update(LogoScreenState *self) {
    bool fade_active;
    u32 slot_active_flag = call_is_screen_fade_active_sub_803D298(&fade_active);
    if (fade_active)
        return slot_active_flag;
    self->Index_00 = LOGO_STATE_QUEUE_FINISH;
    return LOGO_STATE_QUEUE_FINISH;
}

/* Logo screen step: passes the logo screen state object to logo_screen_update. */
Next logoScreen_handleFade_803D298(void) {
    R0 = logo_screen_update(G(LogoScreenState, R5));
    RETURN_TO_CALLER();
}

/* ── logoScreen_finish_803D2A6 ── */
/* LCD control value that restores normal rendering after the logo screen. */
enum { LCD_CONTROL_NORMAL_MODE = 0x40 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_logoScreen_finish_803D2A6(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void startScreen_clear_and_reset_index(Toolkit *toolkit);
/* generated wrapper: startScreen_init_802F530 calls its typed function startScreen_clear_and_reset_index directly (C values, no guest registers) */
static inline void call_startScreen_init_802F530(void) {
    startScreen_clear_and_reset_index(&eToolkit);
}

/* Set the LCD control to normal rendering, then reset the start-screen state.
 * Called as the last step of the logo screen. */
static void logoScreen_finish(void) {
    call_SetRenderInfoLCDControl_logoScreen_finish_803D2A6(LCD_CONTROL_NORMAL_MODE);
    call_startScreen_init_802F530();
}

/* logoScreen_finish_803D2A6: inputs r10, lr; no outputs. */
Next logoScreen_finish_803D2A6(void) {
    logoScreen_finish();
    RETURN_TO_CALLER();
}

/* ── logoScreen_loadLogoTiles_803D2B8 ── */
Next logoScreen_loadLogoTiles_803D2B8(void) {
    /* The original pushes {r4-r7, lr} and pops them at the end, so r4-r7
     * must be preserved across this routine even though we use them as
     * scratch to pass arguments to CopyBackgroundTiles. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    /* Clear VRAM and the GFX scratch buffer so the logo screen starts clean. */
    GUEST_CALL(zeroFillVRAM);
    GUEST_CALL(ZeroFillGFX30025c0);

    /* Decompress the Capcom logo tileset/tilemap (and load both palettes
     * plus the license-message tileset) via the initRefs table. */
    R0 = A_initRefs803D2F0;
    GUEST_CALL(decompAndCopyData);

    /* Copy the Capcom logo tilemap into tile block 1.
     * Args: j, i, which_tile_block_32x32, tile_ids, j_size, i_size. */
    R0 = 0;
    R1 = 0;
    R2 = 1;
    R3 = A_eDecompBuffer2013A00 + 4;
    R4 = 0x20;
    R5 = 0x14;
    GUEST_CALL(CopyBackgroundTiles);

    /* Copy the license-message tilemap into tile block 2. */
    R0 = 8;
    R1 = 0x11;
    R2 = 2;
    R3 = A_CapcomLogoLicenseTilemap_86C41B4;
    R4 = 0xE;
    R5 = 1;
    GUEST_CALL(CopyBackgroundTiles);

    /* Restore the callee-saved registers the prologue preserved. */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── setLinkStateFields_803DCD8 ── */
/* Store the three link-state fields used by the link code.
 * Offsets into eLinkState: +0x1C word, +0xA halfword, +0xE halfword. */
void store_link_state_fields(u32 word_1C, u16 half_0A, u16 half_0E) {
    eLinkState.Unk_1c = word_1C;
    eLinkState.Unk_0a = half_0A;
    eLinkState.Unk_0e = half_0E;
}

/* setLinkStateFields_803DCD8(r0 = word, r1 = halfword, r2 = halfword): no results; r4-r7 preserved. */
Next setLinkStateFields_803DCD8(void) {
    store_link_state_fields(R0, (u16)R1, (u16)R2);
    RETURN_TO_CALLER();
}

/* ── sub_803DCE8 ── */
/* Camera/screen state. Offsets are taken straight from the disassembly so the typed
 * function matches the original byte-for-byte; the field names follow the original
 * comments (eCamera.unk_*) since they are internal camera state. */
#define oCamera_unk_50   0x00
#define oCamera_unk_51   0x01
#define oCamera_unk_52   0x02
#define oCamera_unk_53   0x03
#define oCamera_unk_55   0x05
#define oCamera_unk_58   0x08
#define oCamera_unk_60   0x10
#define oCamera_unk_62   0x12
#define oCamera_unk_64   0x14
#define oCamera_unk_66   0x16
#define oCamera_unk_68   0x18
#define oCamera_unk_70   0x20
#define oCamera_unk_74   0x24
#define oCamera_unk_84   0x34
#define oCamera_unk_88   0x38
#define oCamera_unk_8C   0x3C

void zero_fill_bytes_ZeroFillByByte(u32 dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill_by_byte(void *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte((u32)dst, num_bytes);
}

/* Initialise the camera/screen state block pointed at by eLinkState.
 *   ptr       -> eCamera.unk_70 / .unk_74 (destination pointer)
 *   layout_ix <<= 4 picks a config record from off_803DC78:
 *                [0]   -> .unk_84
 *                [4]   -> .unk_88  (zero-fill target #1)
 *                [8]   -> .unk_8C  (zero-fill target #2)
 *                [0xC]  -> .unk_50 / .unk_51 (also written to 5/8/0x18 as 0 and
 *                          to 0x10/0x12/0x14/0x16 as 0xFFFF).
 *   r2 -> .unk_53 (u8), r3 -> .unk_52 (u8). */
void camera_init_sub_803DCE8(u32 ptr, u32 layout_ix, u32 r2, u32 r3) {

    ST32(A_eLinkState + oCamera_unk_70, ptr);
    ST32(A_eLinkState + oCamera_unk_74, ptr);
    ST8 (A_eLinkState + oCamera_unk_53, r2);
    ST8 (A_eLinkState + oCamera_unk_52, r3);

    {
        const Rec_off_803DC78 *cfg = &off_803DC78[layout_ix];
        u32 v;

        v = cfg->unk_00;  eLinkState.Unk_34 = v;
        v = cfg->unk_04;  ST32(A_eLinkState + oCamera_unk_88, v);
        v = cfg->unk_08;  ST32(A_eLinkState + oCamera_unk_8C, v);
        v = cfg->unk_0C;
        eLinkState.Unk_00 = v;
        ST8(A_eLinkState + oCamera_unk_51, v);
    }

    eLinkState.Unk_05 = 0;
    ST8 (A_eLinkState + oCamera_unk_58, 0);
    ST16(A_eLinkState + oCamera_unk_68, 0);

    {
        u16 all_ones = ~0;
        ST16(A_eLinkState + oCamera_unk_60, all_ones);
        ST16(A_eLinkState + oCamera_unk_62, all_ones);
        ST16(A_eLinkState + oCamera_unk_64, all_ones);
        ST16(A_eLinkState + oCamera_unk_66, all_ones);
    }

    call_zero_fill_by_byte((void *)LD32(A_eLinkState + oCamera_unk_88), LD32(A_eLinkState + oCamera_unk_74));
    call_zero_fill_by_byte((void *)LD32(A_eLinkState + oCamera_unk_8C), LD32(A_eLinkState + oCamera_unk_74));
}

Next sub_803DCE8(void) {
    camera_init_sub_803DCE8(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── link_getModeSelector_803DD30 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_link_getModeSelector_803DD30(void) {
    return read_jump_offset00().offset_byte;
}

/* Jump-offset values that select a fixed mode, and the mask that keeps the
 * two low bits of the stored selector. */
enum {
    JUMP_OFFSET_SELECTS_MODE_0 = 4,
    JUMP_OFFSET_SELECTS_MODE_1 = 8,
    LINK_MODE_SELECTOR_MASK = 3,
};

/* Chooses the link mode selector from the jump offset. Offset 4 gives 0 and
 * offset 8 gives 1. Any other offset, including 0, uses the low two bits of
 * eLinkState.Unk_48. */
u32 select_link_mode(void) {
    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_link_getModeSelector_803DD30();

    if (jumpOffset == JUMP_OFFSET_SELECTS_MODE_0)
        return 0;
    if (jumpOffset == JUMP_OFFSET_SELECTS_MODE_1)
        return 1;
    return eLinkState.Unk_48 & LINK_MODE_SELECTOR_MASK;
}

/* link_getModeSelector_803DD30: -> r0 (selector), nz from r0 */
Next link_getModeSelector_803DD30(void) {
    R0 = select_link_mode();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_803DD60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_803DD60(void) {
    return read_jump_offset00().offset_byte;
}

/* sub_803DD60: returns the result of the jump-offset check in r0, and the
 * offset (or 3 when the link-state path ran) in r1. */
typedef struct {
    u32 r0;
    u32 r1;
} JumpCheckResult;

static JumpCheckResult check_jump_offset(u32 jump_offset) {
    JumpCheckResult res;
    res.r0 = 0;
    res.r1 = jump_offset;

    /* Offsets 4 and 8 are handled directly. Any other nonzero offset,
     * or a zero offset, falls through to the link-state check. */
    if (jump_offset != 0) {
        if (jump_offset == 4)
            return res;
        if (jump_offset == 8) {
            res.r0 = 1;
            return res;
        }
    }

    /* Link-state check: true when the low two bits of the state word are set. */
    res.r1 = 3;
    u32 link_state_bits = LD32(A_eLinkState + (A_dword_2009A18 - 0x20099D0)) & 3;
    res.r0 = (link_state_bits != 0);
    return res;
}

Next sub_803DD60(void) {
    JumpCheckResult res = check_jump_offset(call_eStruct200BC30_getJumpOffset00_sub_803DD60());
    R0 = res.r0;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── initLinkState ── */
/* Reset the link state block: clear the state byte, set the two
 * camera-related bytes, and set the halfword at +0xC to 0x10. */
void init_link_state(void) {
    eLinkState.Unk_00 = 0x10;
    ST8(A_eLinkState + 0x1, 0x0C);
    ST16(A_eLinkState + 0xC, 0x10);
    ST8(A_eLinkState + 0x8, 0);
}

/* initLinkState: 0803DDA4. Clobbers r0 only; r7 is restored by the original's pop,
 * so the adapter leaves it untouched. Returns to LR. */
Next initLinkState(void) {
    init_link_state();
    RETURN_TO_CALLER();
}

/* ── rfu_isLinkBusy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 link_slot_mask_from_flags(u32 flags);
/* generated wrapper: rfu_getLinkSlotMask calls its typed function link_slot_mask_from_flags directly (C values, no guest registers) */
static inline u32 call_rfu_getLinkSlotMask(u32 flags) {
    return link_slot_mask_from_flags(flags);
}

/* eLinkState fields read here (names inferred from their use) */
#define LINK_STATE_MODE          (A_eLinkState + 0x00)  /* u8 */
#define LINK_STATE_PHASE         (A_eLinkState + 0x01)  /* u8 */
#define LINK_STATE_QUEUE_COUNT   (A_eLinkState + 0x0C)  /* u16 */
#define LINK_STATE_SLOT_REQUEST  (A_eLinkState + 0x48)  /* u32, argument of the slot mask lookup */

enum {
    LINK_PHASE_ACTIVE = 0x0C,
    LINK_MODE_ACTIVE = 0x10,
    LINK_SLOT_BITS = 0x7F,
    LINK_QUEUE_LIMIT = 8
};

/* Is the wireless link unable to take more work? Returns 1 if busy, 0 if free.
 * The link only counts as free in the active mode and phase:
 *  - with a linked slot, while fewer than LINK_QUEUE_LIMIT entries are queued;
 *  - with no linked slot, only when the queue is empty.
 * *slot_bits receives the linked slot bits if they were looked up, and is
 * otherwise left unchanged. */
static u32 link_is_busy(u32 *slot_bits) {
    u32 queued;

    if (LD8(LINK_STATE_PHASE) != LINK_PHASE_ACTIVE)
        return 1;
    if (LD8(LINK_STATE_MODE) != LINK_MODE_ACTIVE)
        return 1;

    *slot_bits = call_rfu_getLinkSlotMask(LD32(LINK_STATE_SLOT_REQUEST)) & LINK_SLOT_BITS;
    queued = LD16(LINK_STATE_QUEUE_COUNT);

    if (*slot_bits != 0)
        return queued < LINK_QUEUE_LIMIT ? 0 : 1;
    return queued == 0 ? 0 : 1;
}

/* rfu_isLinkBusy() -> r0 = busy flag, r1 = linked slot bits (unchanged if not looked up) */
Next rfu_isLinkBusy(void) {
    u32 slot_bits = R1;
    R0 = link_is_busy(&slot_bits);
    R1 = slot_bits;
    SET_FLAGS_ADD(R0, 0);   /* final `mov r0, r4` clears C and V */
    RETURN_TO_CALLER();
}

/* ── setFlag_200A284_803DE5C ── */
/* Sets the 32-bit flag word at unk_200A284 to 1. The original's push/pop of the
 * return address is replaced by the adapter's RETURN_TO_CALLER(). */
void set_unk_200A284_to_one(void) {
    /* Bare EWRAM flag word, no bn6f global */
    unk_200A284 = 1;
}

/* setFlag_200A284_803DE5C: no register inputs or outputs. */
Next setFlag_200A284_803DE5C(void) {
    set_unk_200A284_to_one();
    RETURN_TO_CALLER();
}

/* ── battle_pollSIOLinkIfActive_803DE72 ── */
/* register form: calls libSIOControlPoll_81445F8 outside this file, which has no typed C interface yet;
   the game function reads r0 (handler pointer) and writes back r0–r3 plus condition flags. */
static void check_and_call_handler(void) {
    u32 handler = LD32(A_unk_200A284);
    R0 = handler;
    if (handler != 0) {
        GUEST_CALL(libSIOControlPoll_81445F8);
    } else {
        SET_FLAGS_NZ(0);   /* replicates tst r0,r0 with r0==0: Z set, N/C/V clear */
    }
}

/* battle_pollSIOLinkIfActive_803DE72: if the global handler at unk_200A284 is non-null, invoke libSIOControlPoll_81445F8
 * (which reads r0 = that handler); otherwise return with r0 = 0 and flags from tst. */
Next battle_pollSIOLinkIfActive_803DE72(void) {
    check_and_call_handler();
    RETURN_TO_CALLER();
}

/* ── eLinkState_ResetForNewUse_803DE88 ── */
/* Clear lengths passed to ZeroFillByHalfword for each work buffer. */
enum {
    LINK_STATE_CLEAR_LENGTH = 0x58,
    SIDE_BUFFER_A_CLEAR_LENGTH = 0x10,
    SIDE_BUFFER_B_CLEAR_LENGTH = 0x40,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out_a, out_b, out_c; bool carry, overflow; } call_ZeroFillByHalfword_result_eLinkState_ResetForNewUse_803DE88;
/* register form: generated wrapper: ZeroFillByHalfword has no typed C interface yet */
static inline call_ZeroFillByHalfword_result_eLinkState_ResetForNewUse_803DE88 call_ZeroFillByHalfword_eLinkState_ResetForNewUse_803DE88(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByHalfword);
    return (call_ZeroFillByHalfword_result_eLinkState_ResetForNewUse_803DE88){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears three work buffers for a fresh link session, then stores the caller's
 * state pointer in eLinkState.Unk_58. The fills run first, in the original order. */
void reset_link_state_for_new_use(u32 state_ptr) {
    call_ZeroFillByHalfword_eLinkState_ResetForNewUse_803DE88(A_eLinkState, LINK_STATE_CLEAR_LENGTH);
    call_ZeroFillByHalfword_eLinkState_ResetForNewUse_803DE88(A_byte_200DD10, SIDE_BUFFER_A_CLEAR_LENGTH);
    call_ZeroFillByHalfword_eLinkState_ResetForNewUse_803DE88(A_unk_2009480, SIDE_BUFFER_B_CLEAR_LENGTH);
    eLinkState.Unk_58 = state_ptr;
}

/* eLinkState_ResetForNewUse_803DE88(r0 = state pointer) -> nothing.
 * r2, r3, c and v are left by the last ZeroFillByHalfword call, as in the original. */
Next eLinkState_ResetForNewUse_803DE88(void) {
    reset_link_state_for_new_use(R0);
    RETURN_TO_CALLER();
}

/* ── sub_803DEAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void link_init_and_reset(void);
/* generated wrapper: link_initAndReset_8144240 calls its typed function link_init_and_reset directly (C values, no guest registers) */
static inline void call_link_initAndReset_8144240(void) {
    link_init_and_reset();
}

/* Reset the link state, then return to the caller.
 * The original pushes and pops r4-r7 around the call, so the
 * adapter restores them after the call. */
static void link_reset_and_return(void) {
    call_link_initAndReset_8144240();
}

/* sub_803DEAC(lr = return address) -> r4-r7 unchanged, returns to lr */
Next sub_803DEAC(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    link_reset_and_return();
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateLinkState_803DEB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_link_stateMachineRunStep_8144250_result;
/* register form: generated wrapper: link_stateMachineRunStep_8144250 has no typed C interface yet */
static inline call_link_stateMachineRunStep_8144250_result call_link_stateMachineRunStep_8144250(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(link_stateMachineRunStep_8144250);
    return (call_link_stateMachineRunStep_8144250_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 timer_is_enabled(void);
/* generated wrapper: timer_IsEnabled_8144CE0 calls its typed function timer_is_enabled directly (C values, no guest registers) */
static inline u32 call_timer_IsEnabled_8144CE0(void) {
    return timer_is_enabled();
}

typedef struct { u32 r3; bool z, n, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r8, r9, r10, r11, r12; } call_sub_803E018_result;
/* register form: generated wrapper: sub_803E018 has no typed C interface yet */
static inline call_sub_803E018_result call_sub_803E018(u32 r0, u32 r2, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R2 = r2;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803E018);
    return (call_sub_803E018_result){ R0, R1, R2, R3, R4, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r8, r9, r10, r11, r12; } call_sub_803E200_result;
/* register form: generated wrapper: sub_803E200 has no typed C interface yet */
static inline call_sub_803E200_result call_sub_803E200(u32 r2, u32 r3, u32 r4, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803E200);
    return (call_sub_803E200_result){ R0, R1, R2, R3, R6, R8, R9, R10, R11, R12 };
}

/* Result of one link-battle update. r1/r2 are the scratch values the original
 * leaves behind, which callers' register state still sees. */
typedef struct {
    u32 status;
    u32 r1;
    u32 r2;
} LinkUpdateResult;

/* Fields of the received link word */
#define LINK_MSG_LOW_BITS     0x3
#define LINK_MSG_STATE_MASK   0x1C
#define LINK_MSG_STATE_SHIFT  2
#define LINK_MSG_FLAG_20      0x20
#define LINK_MSG_FLAG_40      0x40
#define LINK_MSG_FLAG_200000  0x200000

/* The state machine step can leave its return address in r1. The generated
 * wrapper's placeholder return address is translated back to the address
 * following the original call. */
#define WRAPPER_RETURN_ADDRESS    0xFFFFFFF1u
#define STATE_STEP_RETURN_ADDRESS 0x0803DEC5u

/* Run one step of the link state machine during a battle and work out the
 * resulting link status (1 by default; 4, 8 or 0x20 for special outcomes). */
static LinkUpdateResult update_link_state(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkUpdateResult result;
    call_link_stateMachineRunStep_8144250_result step =
        call_link_stateMachineRunStep_8144250(A_eLinkState + 6, A_byte_200DD10, A_unk_2009480,
                                              r4, r5, 1, A_eLinkState);
    u32 link = step.r7;
    u32 message = step.r0;
    u32 status = step.r6;

    result.r1 = step.r1 == WRAPPER_RETURN_ADDRESS ? STATE_STEP_RETURN_ADDRESS : step.r1;
    result.r2 = step.r2;
    ST32(link + (A_dword_2009A18 - A_eLinkState), message);

    if (call_timer_IsEnabled_8144CE0() == 5) {
        result.status = 4;
        return result;
    }

    u32 timer_state = call_timer_IsEnabled_8144CE0();
    if (timer_state == 1) {
        /* with the event flag set, count down before raising the byte at +6 */
        bool flag_set = !call_TestEventFlagFromImmediate(EVENT_172F >> 8, EVENT_172F & 0xFF).z;
        u32 countdown = flag_set ? LD16(link + 0xC) : 0;
        if (countdown != 0)
            ST16(link + 0xC, countdown - 1);
        else
            ST8(link + 6, 1);
    } else if (timer_state == 2) {
        result.r2 = LD8(link + 7);
        if (result.r2 == 2) {
            ST8(link + 7, 0xFF);
        } else {
            ST8(link + 7, timer_state);
            ST8(link + 6, 1);
        }
    }

    u32 low_bits = message & LINK_MSG_LOW_BITS;
    u32 state = (message & LINK_MSG_STATE_MASK) >> LINK_MSG_STATE_SHIFT;
    ST8(link + 4, state);

    bool run_handler;
    if (message & LINK_MSG_FLAG_20) {
        result.r1 = LINK_MSG_FLAG_40;
        run_handler = state >= 2 && (message & LINK_MSG_FLAG_40) != 0;
        if (!run_handler) {
            result.r1 = LINK_MSG_FLAG_200000;
            if (message & LINK_MSG_FLAG_200000)
                status = 4;
        }
    } else {
        result.r1 = LINK_MSG_FLAG_40;
        run_handler = (message & LINK_MSG_FLAG_40) != 0;
    }

    if (run_handler) {
        /* the original also has the low bits in r1 here */
        result.r1 = low_bits;
        call_sub_803E018_result handled =
            call_sub_803E018(message, state, step.r4, step.r6, link,
                             step.r8, step.r9, step.r11, step.r12);
        status = handled.r0;
        result.r1 = handled.r1;
        result.r2 = handled.r2;

        if (status == 2) {
            call_sub_803E200_result check =
                call_sub_803E200(handled.r2, handled.r3, handled.r4, state,
                                 handled.r8, handled.r9, handled.r11, handled.r12);
            result.r1 = check.r1;
            result.r2 = check.r2;
            if (check.r0 == 2)
                status = 0x20;
            else if (check.r0 == 0x20)
                status = 4;
            else if (check.r0 != 0)
                status = 8;
        }
    }

    if (status == 4) {
        /* status stays 4 whatever the byte at +5 holds; it is still read into r1 */
        result.r1 = eLinkState.Unk_05;
    }

    result.status = status;
    return result;
}

Next battle_updateLinkState_803DEB4(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkUpdateResult result = update_link_state(R4, R5, R8, R9, R11, R12);
    R0 = result.status;
    R1 = result.r1;
    R2 = result.r2;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── rfu_getLinkSlotMask ── */
/* Link-slot bits of the slot mask: bit N of the mask is link slot N. */
enum {
    LINK_SLOT_0_MASK = 0x01,
    LINK_SLOT_1_MASK = 0x02,
    LINK_SLOT_2_MASK = 0x04,
    LINK_SLOT_3_MASK = 0x08,
    LINK_SLOT_4_MASK = 0x10,
    LINK_SLOT_5_MASK = 0x20,
    LINK_SLOT_6_MASK = 0x40,
    LINK_SLOT_7_MASK = 0x80,
};

/* Map the link-slot bits of a flag word to the slot mask the link code expects.
 * Bits 16..21 and 22 and bit 8 of the input each set one slot bit in the result. */
u32 link_slot_mask_from_flags(u32 flags) {
    u32 mask = 0;

    if (flags & (1u << 8))  mask |= LINK_SLOT_7_MASK;
    if (flags & (1u << 22)) mask |= LINK_SLOT_6_MASK;
    if (flags & (1u << 17)) mask |= LINK_SLOT_1_MASK;
    if (flags & (1u << 16)) mask |= LINK_SLOT_0_MASK;
    if (flags & (1u << 18)) mask |= LINK_SLOT_2_MASK;
    if (flags & (1u << 19)) mask |= LINK_SLOT_3_MASK;
    if (flags & (1u << 20)) mask |= LINK_SLOT_4_MASK;
    if (flags & (1u << 21)) mask |= LINK_SLOT_5_MASK;

    return mask;
}

/* rfu_getLinkSlotMask(r0 = flags) -> r0 = slot mask.
 * The original preserves r4..r7 (its pop restores them), so only r0 is written. */
Next rfu_getLinkSlotMask(void) {
    R0 = link_slot_mask_from_flags(R0);
    RETURN_TO_CALLER();
}

/* ── sub_803E018 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r7, r8, r9, r10, r11, r12; } call_ho_803E114_result;
/* register form: generated wrapper: ho_803E114 has no typed C interface yet */
static inline call_ho_803E114_result call_ho_803E114(u32 r2, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ho_803E114);
    return (call_ho_803E114_result){ R2, R3, R7, R8, R9, R10, R11, R12 };
}

u32 link_slot_mask_from_flags(u32 flags);
/* generated wrapper: rfu_getLinkSlotMask calls its typed function link_slot_mask_from_flags directly (C values, no guest registers) */
static inline u32 call_rfu_getLinkSlotMask_sub_803E018(u32 flags) {
    return link_slot_mask_from_flags(flags);
}

typedef struct { u32 r0, r1, r6, r7; } call_link_getSlotHalfwordByMode_result;
/* register form: generated wrapper: link_getSlotHalfwordByMode has no typed C interface yet */
static inline call_link_getSlotHalfwordByMode_result call_link_getSlotHalfwordByMode(u32 r0) {
    R0 = r0;
    GUEST_CALL(link_getSlotHalfwordByMode);
    return (call_link_getSlotHalfwordByMode_result){ R0, R1, R6, R7 };
}

u32 debounce_input_value(u32 input, u32 state);
/* generated wrapper: t3_debounceInputValue calls its typed function debounce_input_value directly (C values, no guest registers) */
static inline u32 call_t3_debounceInputValue(u32 input, u32 state) {
    return debounce_input_value(input, state);
}

/* Result of the slot probe: the mode (the original's r0 on return) and the
 * r1 the original leaves behind on that path. */
typedef struct {
    u32 mode;
    u32 r1;
} SlotModeResult;

/* Picks the link mode from the RFU slot mask. The HO call only refreshes
 * state the original keeps, so its output registers are left by the wrapper. */
static SlotModeResult probe_slot_mode(u32 entry_r0, u32 entry_r2, u32 entry_r4,
                                      u32 entry_r6, u32 entry_r8, u32 entry_r9,
                                      u32 entry_r11, u32 entry_r12) {
    call_ho_803E114(entry_r2, entry_r4, entry_r6, entry_r8, entry_r9,
                    entry_r11, entry_r12);

    /* The original reloads r0 from the stack, so the RFU call gets the entry r0. */
    u32 slot_mask = call_rfu_getLinkSlotMask_sub_803E018(entry_r0);

    /* Low slot bits set: mode 4, with those bits left in r1. */
    u32 low_slots = slot_mask & 0x7F;
    if (low_slots != 0)
        return (SlotModeResult){4, low_slots};

    /* Bit 7 set: mode 8, with that bit left in r1. */
    u32 bit7 = slot_mask & 0x80;
    if (bit7 != 0)
        return (SlotModeResult){8, bit7};

    /* No slot bits: query the slot half-word for mode 4. r6 is callee-saved,
     * so the mode stays 2, the value set before the call. */
    call_link_getSlotHalfwordByMode_result link = call_link_getSlotHalfwordByMode(4);
    if (link.r1 != 0)
        return (SlotModeResult){2, link.r1};

    /* Nothing from the half-word: debounce the input using the link call's
     * r0 and r7 as arguments. */
    u32 debounced =
        call_t3_debounceInputValue(link.r0, link.r7);
    return (SlotModeResult){2, debounced};
}

/* sub_803E018: returns the link mode in r0 and the matching r1. */
Next sub_803E018(void) {
    SlotModeResult res = probe_slot_mode(R0, R2, R4, R6, R8, R9, R11, R12);
    R0 = res.mode;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── ho_803E114 ── */
/* register form: the handler is reached through a jump-table address, takes its
 * work-area and state pointers in r5/r7, and may trash r4-r9, which this
 * dispatcher must hand back to its caller unchanged. */
static void call_link_state_handler(u32 handler) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;

    R0 = handler;
    R1 = A_jt_803E138;
    R3 = saved_r9;
    R5 = A_byte_200DD10;
    R7 = A_eLinkState;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
}

/* Run the handler for the current link state.
 * Returns the caller's r9, which the original leaves behind in r3. */
static u32 update_link_state_ho_803E114(u32 caller_r9) {
    /* The first byte of eLinkState is a byte offset into the handler table. */
    u32 state_offset = eLinkState.Unk_00;
    u32 handler = jt_803E138[state_offset / sizeof(*jt_803E138)];

    call_link_state_handler(handler);
    return caller_r9;
}

Next ho_803E114(void) {
    R3 = update_link_state_ho_803E114(R9);
    RETURN_TO_CALLER();
}

/* ── sub_803E154 ── */
/* Copies four fields from the record at src into the record at dst, then writes
 * the 0x60 type halfword at offset 0. Returns 0x60, which the original leaves in r0. */
static u32 copy_record_fields(u32 dst, u32 src) {
    ST32(dst + 4, LD32(src + 0x1C));
    ST16(dst + 2, LD16(src + 0xA));
    ST32(dst + 0xC, LD32(src + 0x44));
    ST32(dst + 8, LD32(src + 0x20));
    ST16(dst, 0x60);
    return 0x60;
}

/* sub_803E154(r5 = dst record, r7 = src record) -> r0, NZ from r0 */
Next sub_803E154(void) {
    R0 = copy_record_fields(R5, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_803E16C ── */
/* Operands for an addition that clears C and leaves V at the given value:
 * 0 + 0 gives V = 0, and 0x7FFFFFFF + 1 gives V = 1. Neither carries. */
typedef struct {
    u32 a;
    u32 b;
} FlagOperands;

static FlagOperands carry_clear_operands(bool overflow) {
    FlagOperands operands;

    operands.a = overflow * 0x7FFFFFFF;
    operands.b = overflow;
    return operands;
}

/* register form: the handler is called through a code address and receives the dispatcher's
 * r0, r1 and flags. It can leave any of them unchanged for the caller, so they must be set
 * before the call: C clear and N/Z from the table offset (the original's LSL), V as on entry. */
static void call_handler(u32 handler, u32 table, u32 offset, u32 add_a, u32 add_b) {
    R0 = handler;
    R1 = table;
    SET_FLAGS_ADD(add_a, add_b); /* C = 0, V unchanged from entry */
    SET_FLAGS_NZ(offset);
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's type byte (+2).
 * The table holds six entries: types 0 and 5 use sub_803E198, types 1-4 use sub_803E1AC. */
static void run_type_handler(SubMenu *object, bool overflow) {
    u32 offset = (u32)object->JumpOffset02 * 4;
    u32 handler = off_803E180[offset / sizeof(*off_803E180)];
    FlagOperands flags = carry_clear_operands(overflow);

    call_handler(handler, A_off_803E180, offset, flags.a, flags.b);
}

/* sub_803E16C(r7 = object, V flag); outputs are whatever the handler leaves */
Next sub_803E16C(void) {
    run_type_handler(G(SubMenu, R7), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── sub_803E198 ── */
/* sub_803E198: copies a 16-byte block of halfwords from the pointer stored at [r7 + 0x34] to r5.
 * Returns the source pointer and the last halfword copied (r3). The loop always runs
 * 8 times, so the final compare is 0x10 vs 0x10 and the flags are Z=1, C=1, N=0, V=0. */
#define BLOCK_COPY_BYTES 0x10

typedef struct {
    u32 source;         /* r0 after the copy: pointer read from the object */
    u32 last_halfword;  /* r3 after the copy: last halfword read */
} BlockCopy;

static BlockCopy copy_block_16(u32 dst, LinkState *obj) {
    BlockCopy result;
    u32 offset;

    result.source = obj->Unk_34;
    result.last_halfword = 0;
    for (offset = 0; offset < BLOCK_COPY_BYTES; offset += 2) {
        result.last_halfword = LD16(result.source + offset);
        ST16(dst + offset, result.last_halfword);
    }
    return result;
}

/* sub_803E198(r5 = dst, r7 = object) -> r0, r2, r3, r4 and flags from the final cmp r2, r4 */
Next sub_803E198(void) {
    BlockCopy result = copy_block_16(R5, G(LinkState, R7));
    R0 = result.source;
    R2 = BLOCK_COPY_BYTES;
    R3 = result.last_halfword;
    R4 = BLOCK_COPY_BYTES;
    SET_FLAGS_CMP(R2, R4);
    RETURN_TO_CALLER();
}

/* ── sub_803E1AC ── */
/* Copies eight halfwords (0x10 bytes) from the buffer whose pointer is stored at base+0x34 to dst.
 * The results are returned so the adapter can set r0, r2, r3, r4 and the flags. */
typedef struct {
    u32 src;        /* r0: source buffer pointer read from base+0x34 */
    u32 offset;     /* r2: final byte offset, 0x10 */
    u32 last;       /* r3: last halfword copied */
    u32 length;     /* r4: copy length, 0x10 */
} CopyResult;

static CopyResult copy_eight_halfwords(LinkState *base, u32 dst) {
    CopyResult res;
    u32 src = base->Unk_34;
    u32 offset = 0;
    u32 last = 0;

    /* Always runs at least once; the length is fixed at 0x10 bytes. */
    do {
        last = LD16(src + offset);
        ST16(dst + offset, last);
        offset += 2;
    } while (offset < 0x10);

    res.src = src;
    res.offset = offset;
    res.last = last;
    res.length = 0x10;
    return res;
}

/* sub_803E1AC(r5 = dst, r7 = base) -> r0, r2, r3, r4; flags from the final CMP r2, r4 */
Next sub_803E1AC(void) {
    CopyResult res = copy_eight_halfwords(G(LinkState, R7), R5);
    R0 = res.src;
    R2 = res.offset;
    R3 = res.last;
    R4 = res.length;
    SET_FLAGS_CMP(R2, R4);
    RETURN_TO_CALLER();
}

/* ── sub_803E1D0 ── */
/* Copies a 16-bit field from src+0xA to dst+2 and a 32-bit field from src+0x1C to dst+4,
 * then writes the tag 0x62 to dst+8. Returns 0x62, which the original leaves in r0. */
static u32 copy_entry_fields(u32 dst, LinkState *src) {
    ST16(dst + 2, src->Unk_0a);
    ST32(dst + 4, src->Unk_1c);
    ST16(dst + 8, 0x62);
    return 0x62;
}

/* sub_803E1D0(r5 = dst, r7 = src) -> r0 = 0x62, with flags set from r0 */
Next sub_803E1D0(void) {
    R0 = copy_entry_fields(R5, G(LinkState, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_803E200 ── */
/* sub_803E200: flag the link state active, then call the handler table entry
 * selected by the state byte. The original indexes the table with the raw byte
 * (ldr r0, [r1, r0]), not byte * 4, so the port reads LD32(table + index) too.
 * r4-r7 and lr are restored after the handler returns, as the original's pop does. */

#define LINK_STATE_ACTIVE_OFF  0x5   /* eLinkState+0x5: active flag (eCamera.unk_55) */
#define LINK_STATE_INDEX_OFF   0x1   /* eLinkState+0x1: handler table index (eCamera.unk_51) */

/* register form: the handler is entered with r1 = handler table, r5 = unk_2009480
 * and r6 = eLinkState, as the original sets them. r4 and r7 reach the handler
 * unchanged. Afterwards r4-r7 and lr are written back to their entry values,
 * because the original's pop restores them. */
static u32 call_link_state_handler_sub_803E200(u32 handler, u32 return_lr,
                                   u32 entry_r4, u32 entry_r5,
                                   u32 entry_r6, u32 entry_r7) {
    R1 = A_off_803E21C;
    R5 = A_unk_2009480;
    R6 = A_eLinkState;
    GUEST_CALL_ADDR(handler);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    LR = return_lr;
    return R0;
}

/* Set the active flag, pick the handler by the state byte, and call it.
 * Returns the handler's R0. */
static u32 dispatch_link_state(u32 return_lr, u32 entry_r4, u32 entry_r5,
                               u32 entry_r6, u32 entry_r7) {
    eLinkState.Unk_05 = 1;
    u32 index = LD8(A_eLinkState + LINK_STATE_INDEX_OFF);
    u32 handler = off_803E21C[index / sizeof(*off_803E21C)];
    return call_link_state_handler_sub_803E200(handler, return_lr,
                                   entry_r4, entry_r5, entry_r6, entry_r7);
}

/* sub_803E200(): no arguments; outputs are the handler's registers, left in place. */
Next sub_803E200(void) {
    R0 = dispatch_link_state(LR, R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_803E234 ── */
/* Byte of the record in r6 that selects which handler to run. */
#define HANDLER_INDEX_OFFSET 2

/* register form: the handler is reached through a code address and must receive the
 * guest state the original sets up: r0 = handler, r1 = table, N/Z from the scaled index,
 * C cleared by the index shift and V as it was on entry. A handler may leave any of
 * these untouched and so pass them back to our caller. */
static void call_handler_sub_803E234(u32 handler, u32 table, u32 table_offset) {
    u32 overflow = OVERFLOW_FLAG() ? 1 : 0;

    R0 = handler;
    R1 = table;
    /* This addition never carries and reproduces the old V: 0 + 0, or 0x7FFFFFFF + 1. */
    SET_FLAGS_ADD(overflow * 0x7FFFFFFFu, overflow);
    SET_FLAGS_NZ(table_offset);
    GUEST_CALL_ADDR(handler);
}

/* Run the handler selected by the record's index byte. */
static void dispatch_by_index(u32 record) {
    u32 table_offset = LD8(record + HANDLER_INDEX_OFFSET) * 4;
    u32 handler = off_803E248[table_offset / sizeof(*off_803E248)];

    call_handler_sub_803E234(handler, A_off_803E248, table_offset);
}

/* sub_803E234(r6 = record); all results are whatever the chosen handler leaves behind. */
Next sub_803E234(void) {
    dispatch_by_index(R6);
    RETURN_TO_CALLER();
}

/* ── sub_803E260 ── */
/* sub_803E260: returns 0 to its caller. The original pushes LR and pops it
 * back into PC, so the only effect is r0 = 0, with N and Z set from that value. */
static u32 return_zero(void) {
    return 0;
}

/* sub_803E260(lr) -> r0 = 0, flags nz from r0 */
Next sub_803E260(void) {
    R0 = return_zero();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_803E564 ── */
/* register form: the state handler is called through a table address and receives
 * what the dispatch leaves behind: r0 = its own address, r1 = the table, and the
 * flags of `lsl r0, r0, #2` (N/Z of the offset, C clear, V as on entry). A handler
 * may leave any of these untouched for this function's callers. */
static void call_state_handler_sub_803E564(u32 handler, u32 table, u32 tableOffset) {
    /* Clear C while keeping V: 0x7FFFFFFF + 1 overflows without carry, 0 + 0 does neither. */
    u32 addend = OVERFLOW_FLAG() ? 1 : 0;

    SET_FLAGS_ADD(addend * 0x7FFFFFFF, addend);
    SET_FLAGS_NZ(tableOffset);
    R0 = handler;
    R1 = table;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current state (byte at +2). */
static void run_object_state(u32 object) {
    u32 tableOffset = LD8(object + 2) * 4;
    u32 handler = off_803E578[tableOffset / sizeof(*off_803E578)];

    call_state_handler_sub_803E564(handler, A_off_803E578, tableOffset);
}

/* sub_803E564(r6 = object): all results are whatever the state handler leaves. */
Next sub_803E564(void) {
    run_object_state(R6);
    RETURN_TO_CALLER();
}

/* ── sub_803E590 ── */
/* Returns 0. The original pushes r4-r7 and lr, sets r0 = 0, then pops r4-r7 and
 * returns through lr, so r4-r7 end unchanged and the only result is r0 = 0. */
static u32 zero_result(void) {
    return 0;
}

/* sub_803E590() -> r0 = 0, flags set from r0 (MOV #0 gives Z set, N clear) */
Next sub_803E590(void) {
    R0 = zero_result();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_updateChecksumCopy2 ── */
/* Copies the two bytes at src_base[0..1] into dst_base[dst_offset..] and adds each
 * byte into the running 32-bit checksum stored at checksum_ptr + 8.
 * The original's first load of [r6,#0x28] and its tst are dead: r0 is overwritten
 * before use, and the struct pointer in r6 is not needed. */
#define CHECKSUM_COPY_BYTES 2

static void copy_and_checksum_bytes(u32 dst_base, u32 checksum_ptr, u32 src_base, u32 dst_offset) {
    for (u32 i = 0; i < CHECKSUM_COPY_BYTES; i++) {
        u8 byte = LD8(src_base + i);
        ST8(dst_base + dst_offset + i, byte);
        ST32(checksum_ptr + 8, LD32(checksum_ptr + 8) + byte);
    }
}

/* Register-level entry point: the original restores r0-r7 with its pop, so only
 * memory changes are visible to callers. */
Next e_updateChecksumCopy2(void) {
    copy_and_checksum_bytes(R2, R4, R5, R7);
    RETURN_TO_CALLER();
}

/* ── link_isSlotTimerEnabled_803E78C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimerEnableRead read_timer_enable_flag(u8 index);
/* generated wrapper: battle_getTimerEnableFlag calls its typed function read_timer_enable_flag directly (C values, no guest registers) */
static inline u32 call_battle_getTimerEnableFlag(u32 index) {
    return read_timer_enable_flag((u8)index).flag_value;
}

/* Returns 1 if the slot's timer is enabled, else 0.
 * battle_getTimerEnableFlag reports 2 or 0xFF for "not enabled". */
u32 slot_timer_enabled(u32 slot) {
    u32 timerState = call_battle_getTimerEnableFlag(slot - 1);
    if (timerState == 2 || timerState == 0xFF)
        return 0;
    return 1;
}

/* link_isSlotTimerEnabled_803E78C(r0 = slot) -> Z set when the timer is not enabled, N clear.
 * r0-r3 and LR are restored as on entry (the original pops them). */
Next link_isSlotTimerEnabled_803E78C(void) {
    u32 entryR0 = R0, entryR1 = R1, entryR2 = R2, entryR3 = R3;
    u32 enabled = slot_timer_enabled(entryR0);
    R0 = entryR0;
    R1 = entryR1;
    R2 = entryR2;
    R3 = entryR3;
    SET_FLAGS_NZ(enabled);
    RETURN_TO_CALLER();
}

/* ── link_getSlotHalfwordByMode ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r7; } call_link_getModeSelector_803DD30_result_link_getSlotHalfwordByMode;
/* register form: generated wrapper: link_getModeSelector_803DD30 has no typed C interface yet */
static inline call_link_getModeSelector_803DD30_result_link_getSlotHalfwordByMode call_link_getModeSelector_803DD30_link_getSlotHalfwordByMode(void) {
    GUEST_CALL(link_getModeSelector_803DD30);
    return (call_link_getModeSelector_803DD30_result_link_getSlotHalfwordByMode){ R0, R7 };
}

/* link_getSlotHalfwordByMode: look up a halfword in the link slot table for the
 * current mode. Returns r0 = halfword, r1 = 0 if found; r0 = 0, r1 = 1 if not. */

#define SLOT_NOT_FOUND 0xFF

typedef struct {
    u32 r0;
    u32 r1;
} SlotHalfwordResult;

/* The original multiplies by r7 after the mode-selector call, so the callee's
 * returned r7 is the value used for the table offset. */
static SlotHalfwordResult slot_halfword_for_mode(void) {
    call_link_getModeSelector_803DD30_result_link_getSlotHalfwordByMode sel = call_link_getModeSelector_803DD30_link_getSlotHalfwordByMode();
    u32 mode_index = sel.r0;
    u8 table_entry = dword_803E7D4[mode_index];

    SlotHalfwordResult res;
    if (table_entry == SLOT_NOT_FOUND) {
        res.r0 = 0;
        res.r1 = 1;
        return res;
    }

    u32 offset = sel.r7 * 8 + table_entry;
    res.r0 = LD16(A_byte_2009940 + offset);
    res.r1 = 0;
    return res;
}

Next link_getSlotHalfwordByMode(void) {
    /* register form: the original copies its slot argument into r7 before the call
     * and restores the caller's r7 with pop, so r7 is saved, set, and restored here */
    u32 entry_r7 = R7;
    R7 = R0;
    SlotHalfwordResult res = slot_halfword_for_mode();
    R0 = res.r0;
    R1 = res.r1;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── t3_debounceInputValue ── */
/* Input debounce state block (r7). Offsets are the halfwords the original reads and writes. */
#define oDebounce_Stable     0x10  /* debounced input value */
#define oDebounce_Previous   0x12  /* debounced value before the last change */
#define oDebounce_Raw        0x14  /* raw input sampled last frame */
#define oDebounce_Edge       0x16  /* newly pressed inputs */
#define oDebounce_Frames     0x18  /* frames the raw input has been unchanged */

#define DEBOUNCE_STABLE_FRAMES 8

/* Feed one raw input sample through the debouncer.
 * Returns the frame count while the input is settling, or the value that
 * the stable slot held before this change (0 when nothing was held before). */
u32 debounce_input_value(u32 input, u32 state) {
    u32 frames;

    /* A changed raw value restarts the settle count. */
    if (input != LD16(state + oDebounce_Raw)) {
        ST16(state + oDebounce_Raw, input);
        ST16(state + oDebounce_Frames, 0);
    }

    frames = LD16(state + oDebounce_Frames);
    if (frames != DEBOUNCE_STABLE_FRAMES) {
        /* Still settling: count this frame and report the count. */
        frames = frames + 1;
        ST16(state + oDebounce_Frames, frames);
        return frames;
    }

    /* Input has been stable long enough: commit it. */
    if (LD16(state + oDebounce_Previous) == 0) {
        ST16(state + oDebounce_Edge, input);
        ST16(state + oDebounce_Stable, input);
        ST16(state + oDebounce_Previous, input);
        return 0;
    }

    {
        u32 old_stable = LD16(state + oDebounce_Stable);
        ST16(state + oDebounce_Previous, old_stable);
        ST16(state + oDebounce_Stable, input);
        ST16(state + oDebounce_Edge, 0);
        return old_stable;
    }
}

/* t3_debounceInputValue(r0 = input, r7 = state) -> r1 */
Next t3_debounceInputValue(void) {
    R1 = debounce_input_value(R0, R7);
    RETURN_TO_CALLER();
}

/* ── link_setStateFromObjectCoords ── */
/* Coordinates at or below this value do not start a link state. */
enum {
    LINK_COORD_THRESHOLD = 5,
    LINK_TARGET_OFFSET = 8,   /* added to the larger coordinate for the link target */
    LINK_STATE_TARGET = 0xC,  /* link state id: target state */
};

/* Set the link state's target from the larger of two coordinates: the object's
 * Element and ContactState bytes, or the incoming coordinate when Element is small.
 * Does nothing if both coordinates are at or below the threshold. */
void set_link_state_from_coords(BattleObject *obj, s32 incoming_coord) {
    s32 first_coord = obj->Element;
    s32 second_coord = incoming_coord;

    if (first_coord <= LINK_COORD_THRESHOLD) {
        second_coord = obj->ContactState;
        if (second_coord <= LINK_COORD_THRESHOLD)
            return;
    }

    /* Use the larger coordinate, offset, as the link state's target. */
    s32 larger = first_coord;
    if (first_coord < second_coord)
        larger = second_coord;

    eLinkState.Unk_54 = larger + LINK_TARGET_OFFSET;
    eLinkState.Unk_00 = LINK_STATE_TARGET;
}

/* Entry: the incoming coordinate and the object come in through the registers. */
Next link_setStateFromObjectCoords(void) {
    set_link_state_from_coords(G(BattleObject, R5), (s32)R2);
    RETURN_TO_CALLER();
}

/* ── eLinkState_setWaitTimeout ── */
/* eLinkState_setWaitTimeout: the wait timeout is max(max(f0E, x) + 8, stored floor),
 * where x is the second field f0F if f0E <= 5, or the input r2 otherwise (the original
 * never loads f0F on that path). Returns early when f0E and f0F are both <= 5.
 * Restores r0-r2 and r7 on exit, so only the record and timeout memory change. */
#define ELINK_TIMEOUT_FLOOR_ADDR (A_eLinkState + (A_dword_2009A24 - 0x20099D0))

void set_wait_timeout(u32 record, u32 entry_r2) {
    s32 first = LD8(record + 0xE);
    s32 second = entry_r2;             /* used as-is when first > 5 */

    if (first <= 5) {
        second = LD8(record + 0xF);
        if (second <= 5)
            return;                         /* both small: nothing to do */
    }

    s32 timeout = first;
    if (first < second)
        timeout = second;
    timeout += 8;

    /* Never go below the stored floor. */
    s32 floor_value = LD32(ELINK_TIMEOUT_FLOOR_ADDR);
    if (timeout < floor_value)
        timeout = floor_value;

    ST32(ELINK_TIMEOUT_FLOOR_ADDR, timeout);
    eLinkState.Unk_00 = 0x0C;
}

/* eLinkState_setWaitTimeout: r5 = link record, r2 = fallback value. r2 is left unchanged. */
Next eLinkState_setWaitTimeout(void) {
    set_wait_timeout(R5, R2);
    RETURN_TO_CALLER();
}

/* ── link_initState ── */
/* Set up a link object's state: state byte at +0x0 becomes 8, halfword at +0xC becomes 0x10.
 * Returns 0x10, the last value the original leaves in r1. */
u32 init_link_state_link_initState(u32 obj) {
    ST8(obj, 8);
    ST16(obj + 0xC, 0x10);
    return 0x10;
}

/* link_initState(r0 = object) -> r1 */
Next link_initState(void) {
    R1 = init_link_state_link_initState(R0);
    RETURN_TO_CALLER();
}

/* ── link_compareStateBytes ── */
/* Compare two bytes of eLinkState: byte +4 (pad_54) against byte +3 (unk_53).
 * The result is returned so the adapter can set the flags from CMP a, b. */
typedef struct {
    u32 base;  /* eLinkState address, left in r2 */
    u32 a;     /* byte at eLinkState + 4 (pad_54) */
    u32 b;     /* byte at eLinkState + 3 (unk_53) */
} LinkStateByteCompare;

static LinkStateByteCompare read_link_state_bytes(void) {
    LinkStateByteCompare cmp;
    cmp.base = A_eLinkState;
    cmp.a = LD8(A_eLinkState + 4);
    cmp.b = LD8(A_eLinkState + 3);
    return cmp;
}

/* link_compareStateBytes: inputs lr; outputs nz c v r1 r2; clobbers r0 */
Next link_compareStateBytes(void) {
    LinkStateByteCompare cmp = read_link_state_bytes();
    R1 = cmp.b;
    R2 = cmp.base;
    SET_FLAGS_CMP(cmp.a, cmp.b);
    RETURN_TO_CALLER();
}

/* ── link_resetStateAndInit_803E89C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 init_link_state_link_initState(u32 obj);
/* generated wrapper: link_initState calls its typed function init_link_state_link_initState directly (C values, no guest registers) */
static inline u32 call_link_initState(u32 obj) {
    return init_link_state_link_initState(obj);
}

/* Field offsets within eLinkState (purpose not identified from this function) */
#define LINK_STATE_BYTE_01        0x1
#define LINK_STATE_HALF_0E        0xE

#define LINK_STATE_BYTE_01_RESET  8

/* Reset the link state's fields at +0x0E and +0x01, then run the common link
 * state initialisation. Returns what link_initState leaves in r1. */
static u32 link_reset_state_and_init(u32 linkState) {
    ST16(linkState + LINK_STATE_HALF_0E, 0);
    ST8(linkState + LINK_STATE_BYTE_01, LINK_STATE_BYTE_01_RESET);
    return call_link_initState(linkState);
}

/* link_resetStateAndInit_803E89C() -> r1, r6 = eLinkState, c, v */
Next link_resetStateAndInit_803E89C(void) {
    R6 = A_eLinkState;
    SET_FLAGS_ADD(A_eLinkState, 0);   /* C and V clear going into link_initState */
    R1 = link_reset_state_and_init(A_eLinkState);
    RETURN_TO_CALLER();
}

/* ── sub_803E8B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C_sub_803E8B4(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

u32 select_link_mode(void);
/* generated wrapper: link_getModeSelector_803DD30 calls its typed function select_link_mode directly (C values, no guest registers) */
static inline u32 call_link_getModeSelector_803DD30_sub_803E8B4(void) {
    return select_link_mode();
}

/* sub_803E8B4(r0 = base) -> r0
 *
 * Scans timer slots 1..4. For each slot whose timer is enabled, it reads the
 * mode selector. A slot whose selector equals (slot - 1) is skipped. On the
 * first enabled slot whose selector differs, the result is base + (slot - 1) * 2.
 * If no slot stops the scan, the result is base.
 *
 * The original keeps the running value in r7, which is set from base on entry and
 * never changed by the callees' results. The callee's r7 output is not used.
 * The original's pop restores r1, r2, r3 and r7 to their entry values, so those
 * are passed in and returned unchanged. */
typedef struct {
    u32 r0;    /* result */
    u32 r1;    /* entry value, unchanged */
    u32 r2;    /* entry value, unchanged */
    u32 r3;    /* entry value, unchanged */
    u32 r7;    /* entry value, unchanged */
} SlotScanResult;

static SlotScanResult scan_enabled_slots(u32 base, u32 entry_r1, u32 entry_r2,
                                         u32 entry_r3, u32 entry_r7) {
    SlotScanResult out;
    u32 slot;

    out.r1 = entry_r1;
    out.r2 = entry_r2;
    out.r3 = entry_r3;
    out.r7 = entry_r7;
    out.r0 = base;

    for (slot = 1; slot <= 4; slot++) {
        bool timer =
            call_link_isSlotTimerEnabled_803E78C_sub_803E8B4(slot);
        if (timer)                      /* slot not enabled: try the next one */
            continue;

        u32 sel =
            call_link_getModeSelector_803DD30_sub_803E8B4();

        if (sel != slot - 1) {         /* selector differs from this slot's index */
            out.r0 = base + ((slot - 1) << 1);
            return out;
        }
    }

    return out;                           /* no slot stopped the scan: result is base */
}

/* sub_803E8B4(r0 = base) -> r0 */
Next sub_803E8B4(void) {
    SlotScanResult res = scan_enabled_slots(R0, R1, R2, R3, R7);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── get_eLinkStateUnk24 ── */
/* eLinkState keeps the camera's unk_74 field at +0x24 (eCamera.unk_74 - 0x20099d0). */
#define oELinkState_CameraUnk74 0x24

/* Return the value of eLinkState's camera unk_74 field. */
static u32 read_eLinkState_CameraUnk74(void) {
    return LD32(A_eLinkState + oELinkState_CameraUnk74);
}

/* get_eLinkStateUnk24(lr) -> r0 */
Next get_eLinkStateUnk24(void) {
    R0 = read_eLinkState_CameraUnk74();
    RETURN_TO_CALLER();
}

/* ── getLinkState ── */
/* Current link-cable connection state (eLinkState is a single byte). */
static u8 read_link_state(void) {
    return LD8(A_eLinkState);
}

/* getLinkState: 0803E8E4-0803E8F0 THUMB
 * inputs: lr; outputs: r0 = link state byte (zero-extended); no flags. */
Next getLinkState(void) {
    R0 = read_link_state();
    RETURN_TO_CALLER();
}

/* ── link_getELinkStateAddress_803E8F8 ── */
/* link_getELinkStateAddress_803E8F8: 0803E8F8-0803E900 THUMB, bn6f asm03_1_1.s:11956
 * Returns the address of the eLinkState struct in r0. Nothing else is touched. */
u32 eLinkState_address(void) {
    return A_eLinkState;
}

/* link_getELinkStateAddress_803E8F8(lr = return address) -> r0 = &eLinkState */
Next link_getELinkStateAddress_803E8F8(void) {
    R0 = eLinkState_address();
    RETURN_TO_CALLER();
}

/* ── init_eStartScreenAnimationControl200B1A0_1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool c, v; } call_ZeroFillByByte_result_init_eStartScreenAnimationControl200B1A0_1;
/* register form: generated wrapper: ZeroFillByByte has no typed C interface yet */
static inline call_ZeroFillByByte_result_init_eStartScreenAnimationControl200B1A0_1 call_ZeroFillByByte_init_eStartScreenAnimationControl200B1A0_1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByByte);
    return (call_ZeroFillByByte_result_init_eStartScreenAnimationControl200B1A0_1){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears the 8-byte start-screen animation control block, then sets its byte 3 to 0xB4.
 * Returns 0xB4, the value the original leaves in r0 for the flag update. */
u32 init_start_screen_animation_control(void) {
    u8 *control = &eStartScreenAnimationControl200B1A0;
    call_ZeroFillByByte_init_eStartScreenAnimationControl200B1A0_1((u32)(uintptr_t)control, 8);
    control[3] = 0xB4;
    return 0xB4;
}

/* init_eStartScreenAnimationControl200B1A0_1(lr) -> r0 = 0xB4, flags N/Z from r0.
 * C and V are left as the ZeroFillByByte call set them (MOVS #imm does not touch them). */
Next init_eStartScreenAnimationControl200B1A0_1(void) {
    R0 = init_start_screen_animation_control();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── init_eStartScreenAnimationControl200B1A0_2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u32 dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_init_eStartScreenAnimationControl200B1A0_2(u32 dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Clear the 8-byte state block of the start-screen animation controller,
 * then set its byte at offset 3 to 1 (the "active" flag). */
static void init_start_screen_animation_control_init_eStartScreenAnimationControl200B1A0_2(void) {
    u8 *state = &eStartScreenAnimationControl200B1A0;

    call_ZeroFillByByte_init_eStartScreenAnimationControl200B1A0_2((u32)(uintptr_t)state, 8);
    state[3] = 1;
}

/* init_eStartScreenAnimationControl200B1A0_2 (0803E914): no inputs used, no outputs. */
Next init_eStartScreenAnimationControl200B1A0_2(void) {
    init_start_screen_animation_control_init_eStartScreenAnimationControl200B1A0_2();
    RETURN_TO_CALLER();
}

/* ── startScreen_IsTitleAnimationFinished_803E928 ── */
/* State value at which the title animation counts as finished. */
enum {
    TITLE_ANIMATION_FINISHED_STATE = 2
};

/* Title animation state byte, read from the start screen control block. */
static u32 read_title_animation_state(void) {
    /* Start screen animation control state byte */
    return eStartScreenAnimationControl200B1A0;
}

/* startScreen_IsTitleAnimationFinished_803E928: compares the title animation state with the
 * finished state. Sets N/Z as the comparison would. Returns to the caller. */
Next startScreen_IsTitleAnimationFinished_803E928(void) {
    R0 = read_title_animation_state();
    SET_FLAGS_CMP(R0, TITLE_ANIMATION_FINISHED_STATE);
    RETURN_TO_CALLER();
}

/* ── startScreen_TstZero ── */
/* startScreen_TstZero: 0803E930-0803E938 THUMB.
 * Sets r0 to 0 and tests it against itself, so the result is always zero
 * and the Z flag is set. Callers branch on Z after the call. */
u32 start_screen_zero_value(void) {
    return 0;
}

/* startScreen_TstZero() -> nz (r0 is clobbered; set to 0 by the call) */
Next startScreen_TstZero(void) {
    R0 = start_screen_zero_value();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── startScreen_AnimatePressStart_803E938 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_startScreen_DecrementPressStartPauseAnimationTimer_result;
/* register form: generated wrapper: startScreen_DecrementPressStartPauseAnimationTimer has no typed C interface yet */
static inline call_startScreen_DecrementPressStartPauseAnimationTimer_result call_startScreen_DecrementPressStartPauseAnimationTimer(void) {
    GUEST_CALL(startScreen_DecrementPressStartPauseAnimationTimer);
    return (call_startScreen_DecrementPressStartPauseAnimationTimer_result){ R6, R7 };
}

typedef struct { u32 r2, r4, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_startScreen_AnimatePressStart_803E978_result;
/* register form: generated wrapper: startScreen_AnimatePressStart_803E978 has no typed C interface yet */
static inline call_startScreen_AnimatePressStart_803E978_result call_startScreen_AnimatePressStart_803E978(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(startScreen_AnimatePressStart_803E978);
    return (call_startScreen_AnimatePressStart_803E978_result){ R2, R4, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r6, r7, r8, r9, r10, r11, r12; } call_runPendingWorkIfFlagged_803EA1C_result;
/* register form: generated wrapper: runPendingWorkIfFlagged_803EA1C has no typed C interface yet */
static inline call_runPendingWorkIfFlagged_803EA1C_result call_runPendingWorkIfFlagged_803EA1C(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(runPendingWorkIfFlagged_803EA1C);
    return (call_runPendingWorkIfFlagged_803EA1C_result){ R2, R6, R7, R8, R9, R10, R11, R12 };
}

enum {
    PRESS_START_NONBLINKING = 1,
    PRESS_START_BLINKING = 2,
};

static void animate_press_start_startScreen_AnimatePressStart_803E938(u32 screen, u32 arg7, u32 arg8, u32 arg9,
                                u32 arg11, u32 arg12) {
    const u32 control = A_eStartScreenAnimationControl200B1A0;

    switch (LD8(control)) {
    case PRESS_START_NONBLINKING:
        /* Start blinking when the initial animation finishes. */
        if (call_startScreen_AnimatePressStart_803E978(
                arg7, arg8, arg9, arg11, arg12).z)
            ST8(control, PRESS_START_BLINKING);
        break;

    case PRESS_START_BLINKING:
        call_runPendingWorkIfFlagged_803EA1C(
            control, screen, arg8, arg9, arg11, arg12);
        break;

    default:
        /* Wait for the Press Start animation pause to expire. */
        call_startScreen_DecrementPressStartPauseAnimationTimer();
        break;
    }
}

Next startScreen_AnimatePressStart_803E938(void) {
    u32 savedR4 = R4;
    R4 = A_eStartScreenAnimationControl200B1A0;
    animate_press_start_startScreen_AnimatePressStart_803E938(R5, R7, R8, R9, R11, R12);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── startScreen_DecrementPressStartPauseAnimationTimer ── */
/* Counts down the press-start blink timer (byte at +3 of the animation control block).
 * When it reaches zero, sets the animation state byte to 1. Returns the new timer value. */
static u32 decrement_press_start_timer(void) {
    u8 *control = &eStartScreenAnimationControl200B1A0;
    u32 remaining = (u32)control[3] - 1;
    control[3] = remaining;
    if (remaining == 0)
        *control = 1;
    return remaining;
}

/* startScreen_DecrementPressStartPauseAnimationTimer(lr) -> none (r6/r7 preserved) */
Next startScreen_DecrementPressStartPauseAnimationTimer(void) {
    R0 = decrement_press_start_timer();
    RETURN_TO_CALLER();
}

/* ── startScreen_AnimatePressStart_803E978 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_screen_zero_value(void);
/* generated wrapper: startScreen_TstZero calls its typed function start_screen_zero_value directly (C values, no guest registers) */
static inline bool call_startScreen_TstZero(void) {
    u32 result = start_screen_zero_value();
    return result == 0;
}

typedef struct { u32 r0, r2, r5, r6, r7, r8, r9, r10, r11, r12; } call_startScreen_runJumpTable_813DA94_result;
/* register form: generated wrapper: startScreen_runJumpTable_813DA94 has no typed C interface yet */
static inline call_startScreen_runJumpTable_813DA94_result call_startScreen_runJumpTable_813DA94(void) {
    GUEST_CALL(startScreen_runJumpTable_813DA94);
    return (call_startScreen_runJumpTable_813DA94_result){ R0, R2, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1; bool z, n; } call_test0x200bc50_0x5_813D60C_result;
/* register form: generated wrapper: test0x200bc50_0x5_813D60C has no typed C interface yet */
static inline call_test0x200bc50_0x5_813D60C_result call_test0x200bc50_0x5_813D60C(void) {
    GUEST_CALL(test0x200bc50_0x5_813D60C);
    return (call_test0x200bc50_0x5_813D60C_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result call_rfu_REQ_stopMode(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { bool z, n; } call_notZero_eByte200AD04_result;
/* register form: generated wrapper: notZero_eByte200AD04 has no typed C interface yet */
static inline call_notZero_eByte200AD04_result call_notZero_eByte200AD04(void) {
    GUEST_CALL(notZero_eByte200AD04);
    return (call_notZero_eByte200AD04_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void clear_word_200AD04(void);
/* generated wrapper: clear_e200AD04 calls its typed function clear_word_200AD04 directly (C values, no guest registers) */
static inline void call_clear_e200AD04_startScreen_AnimatePressStart_803E978(void) {
    clear_word_200AD04();
}

void reset_state_for_new_battle(u32 battleType);
/* generated wrapper: battle_resetStateForNewBattle_803F6B0 calls its typed function reset_state_for_new_battle directly (C values, no guest registers) */
static inline void call_battle_resetStateForNewBattle_803F6B0(u32 battleType) {
    reset_state_for_new_battle(battleType);
}

typedef struct { u32 r1; } call_sub_803F50C_result;
/* register form: generated wrapper: sub_803F50C has no typed C interface yet */
static inline call_sub_803F50C_result call_sub_803F50C(void) {
    GUEST_CALL(sub_803F50C);
    return (call_sub_803F50C_result){ R1 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_battle_getLinkStateCode_803F560_result;
/* register form: generated wrapper: battle_getLinkStateCode_803F560 has no typed C interface yet */
static inline call_battle_getLinkStateCode_803F560_result call_battle_getLinkStateCode_803F560(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_getLinkStateCode_803F560);
    return (call_battle_getLinkStateCode_803F560_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; } call_setByte_200AD04_803F4EC_result;
/* register form: generated wrapper: setByte_200AD04_803F4EC has no typed C interface yet */
static inline call_setByte_200AD04_803F4EC_result call_setByte_200AD04_803F4EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(setByte_200AD04_803F4EC);
    return (call_setByte_200AD04_803F4EC_result){ R1 };
}

typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlagFromImmediate_result_startScreen_AnimatePressStart_803E978;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_startScreen_AnimatePressStart_803E978 call_TestEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_startScreen_AnimatePressStart_803E978){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct { u32 r1, r3; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R1, R3 };
}

/* Offsets into eStartScreenAnimationControl200B1A0 */
#define START_ANIM_LINK_INIT_DONE  1   /* set once the link battle state has been reset */
#define START_ANIM_STOP_FLAG       2   /* set when the wireless check reports 1 */

#define LINK_COUNTDOWN             (A_word_200AD04 + 2)

/* Per-frame link/wireless handling while "PRESS START" is animating.
 * Returns 1 or 0; the caller branches on whether it is zero. */
static u32 animate_press_start(void) {
    const u32 control = A_eStartScreenAnimationControl200B1A0;

    if (!call_startScreen_TstZero())
        return 1;

    call_startScreen_runJumpTable_813DA94_result jump = call_startScreen_runJumpTable_813DA94();
    u32 r8 = jump.r8, r9 = jump.r9, r11 = jump.r11, r12 = jump.r12;

    if (jump.r0 == 0) {
        call_test0x200bc50_0x5_813D60C_result wireless = call_test0x200bc50_0x5_813D60C();
        if (wireless.z)
            return 1;

        call_rfu_REQ_stopMode_result stop =
            call_rfu_REQ_stopMode(jump.r6, jump.r7, r8, r9, r11, r12);
        if (wireless.r0 == 1) {
            ST8(control + START_ANIM_STOP_FLAG, 1);
            return 0;
        }
        r8 = stop.r8;
        r9 = stop.r9;
        r11 = stop.r11;
        r12 = stop.r12;
    }

    /* first time through with nothing pending: reset the link battle state */
    if (call_notZero_eByte200AD04().z && LD8(control + START_ANIM_LINK_INIT_DONE) == 0) {
        ST8(control + START_ANIM_LINK_INIT_DONE, 1);
        call_clear_e200AD04_startScreen_AnimatePressStart_803E978();
        call_battle_resetStateForNewBattle_803F6B0(0);
        call_sub_803F50C();
        return 1;
    }

    u32 link_ready = 1;
    if (!call_battle_getLinkStateCode_803F560(link_ready, control, r8, r9, r11, r12).z) {
        /* link state code is nonzero: wait out the countdown first */
        u32 countdown = LD16(LINK_COUNTDOWN);
        link_ready = 0;
        if (countdown != 0) {
            ST16(LINK_COUNTDOWN, countdown - 1);
            return 1;
        }
    }

    call_setByte_200AD04_803F4EC(link_ready);

    /* EVENT_1E3 set: set EVENT_7A and clear EVENT_7B */
    if (link_ready && !call_TestEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(1, 0xE3).z) {
        call_SetEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(0, 0x7A);
        call_ClearEventFlagFromImmediate(0, EVENT_FLAG_PRESS_START_BLINK);
    }
    return 0;
}

/* startScreen_AnimatePressStart_803E978() -> nz; r4-r7 are preserved */
Next startScreen_AnimatePressStart_803E978(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SET_FLAGS_NZ(animate_press_start());
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── runPendingWorkIfFlagged_803EA1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04_runPendingWorkIfFlagged_803EA1C(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

typedef struct { u32 link_state_code, extra_a, extra_b, extra_c, saved_a, saved_b, toolkit_out, saved_c, saved_d; bool z, n; } call_battle_getLinkStateCode_803F560_result_runPendingWorkIfFlagged_803EA1C;
/* register form: generated wrapper: battle_getLinkStateCode_803F560 has no typed C interface yet */
static inline call_battle_getLinkStateCode_803F560_result_runPendingWorkIfFlagged_803EA1C call_battle_getLinkStateCode_803F560_runPendingWorkIfFlagged_803EA1C(u32 input_a, u32 input_b, u32 input_c, u32 input_d, u32 input_e, u32 input_f) {
    R4 = input_a;
    R5 = input_b;
    R8 = input_c;
    R9 = input_d;
    R11 = input_e;
    R12 = input_f;
    GUEST_CALL(battle_getLinkStateCode_803F560);
    return (call_battle_getLinkStateCode_803F560_result_runPendingWorkIfFlagged_803EA1C){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Runs the pending link-state work only when notZero_eByte200AD04 reports
 * zero-flag clear. If the check fails (Z set), nothing is done.
 * The callee's results stay in the guest registers, so nothing is returned. */
static void run_pending_work_if_flagged(u32 input_a, u32 input_b, u32 input_c, u32 input_d, u32 input_e, u32 input_f) {
    if (call_notZero_eByte200AD04_runPendingWorkIfFlagged_803EA1C())
        return;
    call_battle_getLinkStateCode_803F560_runPendingWorkIfFlagged_803EA1C(input_a, input_b, input_c, input_d, input_e, input_f);
}

/* runPendingWorkIfFlagged_803EA1C: no results of its own. Callee outputs
 * and preserved registers are left as the wrappers leave them. */
Next runPendingWorkIfFlagged_803EA1C(void) {
    run_pending_work_if_flagged(R4, R5, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── net_isLinkConnected_803EA2C ── */
/* eLinkState.Unk_00 holds the link state; this value means the link is fully up. */
enum {
    LINK_STATE_CONNECTED = 0x0C,
};

/* Returns 1 if the link is fully connected, else 0. */
u32 link_is_connected(void) {
    u8 link_state = eLinkState.Unk_00;
    if (link_state == LINK_STATE_CONNECTED)
        return 1;
    return 0;
}

/* net_isLinkConnected_803EA2C(-> return value = 1 if link connected, else 0) */
Next net_isLinkConnected_803EA2C(void) {
    R0 = link_is_connected();
    RETURN_TO_CALLER();
}

/* ── e_getStruct200BC30Byte2 ── */
/* Returns the byte at offset 0x2 of the eStruct200BC30 block (byte_200BC32). */
static u8 get_struct200BC30_byte2(void) {
    return LD8(A_eStruct200BC30 + 2);
}

/* e_getStruct200BC30Byte2() -> r0 = byte_200BC32. Leaves r1 clobbered, as the original does. */
Next e_getStruct200BC30Byte2(void) {
    R0 = get_struct200BC30_byte2();
    RETURN_TO_CALLER();
}

/* ── e_setLinkResult ── */
/* Stores the low byte of result at offset 2 of eStruct200BC30.
 * Returns the struct's address, which the original leaves in r1. */
static u32 store_link_result(u32 result) {
    u32 struct_addr = A_eStruct200BC30;
    ST8(struct_addr + 2, result);
    return struct_addr;
}

/* e_setLinkResult(r0 = result) -> r1 = address of eStruct200BC30 */
Next e_setLinkResult(void) {
    R1 = store_link_result(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_shouldRestartWirelessLink ── */
/* rfu_shouldRestartWirelessLink: 0803EA50-0803EA58
 * Returns the restart-request byte at eStruct200BC30 + 1 (byte_200BC31).
 * Non-zero means the wireless link should be restarted. */
u8 rfu_should_restart_wireless_link(void) {
    return LD8(A_eStruct200BC30 + 1);
}

/* rfu_shouldRestartWirelessLink(): no arguments; r0 = restart flag, r1 is clobbered */
Next rfu_shouldRestartWirelessLink(void) {
    R0 = rfu_should_restart_wireless_link();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_setByte01 ── */
/* Store the low byte of value at byte offset 1 of eStruct200BC30.
 * Returns the struct's base address, which the original leaves in r1. */
u32 set_struct_byte_01(u8 value) {
    u32 base = A_eStruct200BC30;
    ST8(base + 1, value);
    return base;
}

/* eStruct200BC30_setByte01(r0 = value) -> r1 = &eStruct200BC30 */
Next eStruct200BC30_setByte01(void) {
    R1 = set_struct_byte_01((u8)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getJumpOffset00 ── */
/* eStruct200BC30_getJumpOffset00: reads the first byte of the jump-offset record at eStruct200BC30.
 * Returns the byte and the record's address; the original leaves both in r0 and r1. */

JumpOffsetResult read_jump_offset00(void) {
    JumpOffsetResult result;
    result.table_base = A_eStruct200BC30;
    result.offset_byte = eStruct200BC30.unk_00;
    return result;
}

/* eStruct200BC30_getJumpOffset00(-> r0 = offset byte, r1 = table base) */
Next eStruct200BC30_getJumpOffset00(void) {
    JumpOffsetResult result = read_jump_offset00();
    R0 = result.offset_byte;
    R1 = result.table_base;
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getJumpOffset00_pushpop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
typedef struct { u32 jump_offset; u32 aux_value; } call_eStruct200BC30_getJumpOffset00_result;
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00(void) {
    JumpOffsetResult result = read_jump_offset00();
    return (call_eStruct200BC30_getJumpOffset00_result){ result.offset_byte, result.table_base };
}

/* eStruct200BC30_getJumpOffset00_pushpop: calls eStruct200BC30_getJumpOffset00 and
 * returns to our caller. The original saves the return address, makes the call, then
 * restores the saved address as the return target, so the callee's return address
 * must not leak back to our caller. */
typedef struct {
    u32 jump_offset;
    u32 aux_value;
    u32 return_address;   /* return address restored after the call */
} JumpOffsetPushPopResult;

static JumpOffsetPushPopResult eStruct200BC30_jump_offset_pushpop(u32 return_address) {
    call_eStruct200BC30_getJumpOffset00_result jump = call_eStruct200BC30_getJumpOffset00();
    JumpOffsetPushPopResult result = { jump.jump_offset, jump.aux_value, return_address };
    return result;
}

/* eStruct200BC30_getJumpOffset00_pushpop: inputs lr; outputs r0 r1 lr */
Next eStruct200BC30_getJumpOffset00_pushpop(void) {
    JumpOffsetPushPopResult result = eStruct200BC30_jump_offset_pushpop(LR);
    R0 = result.jump_offset;
    R1 = result.aux_value;
    LR = result.return_address;
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_setJumpOffset00 ── */
/* Store the low byte of value into the eStruct200BC30 jump-offset byte. */
void eStruct200BC30_store_jump_offset00(u8 offset) {
    eStruct200BC30.unk_00 = offset;
}

/* eStruct200BC30_setJumpOffset00(r0 = offset). Takes no results; r1 is clobbered. */
Next eStruct200BC30_setJumpOffset00(void) {
    eStruct200BC30_store_jump_offset00((u8)R0);
    RETURN_TO_CALLER();
}

/* ── link_dispatchModeHandlerByByte_803EA78 ── */
/* Dispatch to a mode handler via the jump table at off_803EA8C.
 * The mode byte at eStruct200BC30 is a byte offset (0, 4, or 8) selecting one
 * of three sub_803EAx handlers. The handler runs with r5 pointing at
 * eStruct200BC30 and r1 = table base; its results appear in r8-r12.
 * r4-r7 are saved and restored so the caller's values survive the dispatch. */

/* register form: jump-table call through a code address; r4-r7 are explicitly
 * saved around GUEST_CALL_ADDR because r5 is set to eStruct200BC30 for the callee */
static void call_mode_handler(u32 handler_addr) {
    u32 save_r4 = R4, save_r5 = R5, save_r6 = R6, save_r7 = R7;

    R5 = A_eStruct200BC30;
    R1 = A_off_803EA8C;
    R0 = handler_addr;

    GUEST_CALL_ADDR(handler_addr);

    R4 = save_r4;
    R5 = save_r5;
    R6 = save_r6;
    R7 = save_r7;
}

void mode_dispatch(void) {
    u32 mode = eStruct200BC30.unk_00;
    u32 handler_addr = off_803EA8C[mode / sizeof(*off_803EA8C)];
    call_mode_handler(handler_addr);
}

/* link_dispatchModeHandlerByByte_803EA78() -> r4 r5 r6 r7 r8 r9 r10 r11 r12 */
Next link_dispatchModeHandlerByByte_803EA78(void) {
    mode_dispatch();
    RETURN_TO_CALLER();
}

/* ── battle_resetScratchBuffersAndState_803EA98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scratch_buffers(void);
/* generated wrapper: battle_clearScratchBuffers_803EFCC calls its typed function clear_scratch_buffers directly (C values, no guest registers) */
static inline void call_battle_clearScratchBuffers_803EFCC(void) {
    clear_scratch_buffers();
}

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_sub_803EA98(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Clear the battle scratch buffers, zero-fill the 0x20-halfword struct at
 * eStruct200F360, then store 0xA6C0 into dword_200F444. */
#define SCRATCH_STRUCT_HALFWORDS 0x20u
#define DWORD_200F444_INIT_VALUE 0xA6C0u

static void init_battle_scratch_state(void) {
    call_battle_clearScratchBuffers_803EFCC();
    call_ZeroFillByHalfword_sub_803EA98(A_eStruct200F360, SCRATCH_STRUCT_HALFWORDS);
    /* Dword_200F444 has no declared global in the header */
    dword_200F444 = DWORD_200F444_INIT_VALUE;
}

/* battle_resetScratchBuffersAndState_803EA98: no arguments, no results. */
Next battle_resetScratchBuffersAndState_803EA98(void) {
    init_battle_scratch_state();
    RETURN_TO_CALLER();
}

/* ── link_dispatchModeHandler_803EAE4 ── */
/* link_dispatchModeHandler_803EAE4: mode dispatcher for the struct at eStruct200BC30.
 *
 * The byte at the start of that struct selects an entry in the handler table
 * at off_803EAF8, and the selected handler is called; its results (all
 * registers and the flags) become the results of this function:
 *   0 -> link_updateStateAndDispatch_803EB04, 1 -> sub_803EB14, 2 -> sub_803EB60.
 *
 * The original reaches the handler with "mov lr,pc; bx r0", so on entry the
 * handler sees r0 = its own table entry, r1 = the table base and
 * r5 = eStruct200BC30 (the pointer the dispatcher just loaded). The trailing
 * "pop {r4-r7,pc}" then restores the caller's r4-r7, while r0-r3, r8-r12,
 * lr and the flags stay exactly as the handler left them. */

/* register form: the handler is entered through a computed address
 * (mov lr,pc; bx r0) carrying the caller's live register state, and the
 * handler's registers and flags ARE this function's result — only r4-r7 are
 * restored afterwards, which cannot be expressed as typed C. */
static void dispatch_mode_handler(void) {
    u32 table = A_off_803EAF8;
    u32 r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7;

    u32 mode   = LD8(A_eStruct200BC30);
    u32 target = LD32(table + mode);        /* byte offset used as-is, as the original does */

    R1 = table;             /* the original leaves the table base in r1 */
    R5 = A_eStruct200BC30;  /* the handlers expect r5 -> the mode struct */
    R0 = target;            /* r0 still holds the table entry just loaded */

    GUEST_CALL_ADDR(target);

    /* pop {r4-r7}: the caller's registers are back; r0-r3, r8-r12, lr and
     * the flags remain the handler's results. */
    R4 = r4_in;
    R5 = r5_in;
    R6 = r6_in;
    R7 = r7_in;
}

Next link_dispatchModeHandler_803EAE4(void) {
    dispatch_mode_handler();
    RETURN_TO_CALLER();
}

/* ── link_updateStateAndDispatch_803EB04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 phase;                                   /* link phase code, the call's result */
    u32 out1, out2, out3, out4, out5, out6;      /* other results, passed on to the dispatch */
    u32 out7, out8, out9, out10, out11, out12;
} call_battle_updateLinkState_803DEB4_result;
/* register form: generated wrapper: battle_updateLinkState_803DEB4 has no typed C interface yet */
static inline call_battle_updateLinkState_803DEB4_result call_battle_updateLinkState_803DEB4(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_updateLinkState_803DEB4);
    return (call_battle_updateLinkState_803DEB4_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 result;                                  /* dispatch result */
    u32 out1, out2, out3;                        /* other results, not used here */
    u32 out8, out9, out10, out11, out12;
    bool z, n, c, v;
} call_e_dispatchStateHandler_result;
/* register form: generated wrapper: e_dispatchStateHandler has no typed C interface yet */
static inline call_e_dispatchStateHandler_result call_e_dispatchStateHandler(u32 r0, u32 r2, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(e_dispatchStateHandler);
    return (call_e_dispatchStateHandler_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* link_updateStateAndDispatch_803EB04: 0803EB04-0803EB14 THUMB
 * Calls battle_updateLinkState_803DEB4. If it returns 2, also calls
 * e_dispatchStateHandler. The flags come from the last flag-setting step:
 * the dispatch call if it ran, otherwise a compare of the link phase with 2.
 * inputs:  r3 r4 r5 r6 r8 r9 r10 r11 r12 lr
 * outputs: nz c v r0 r1 r2 r3 r8 r9 r10 r11 r12 lr
 * preserved: r4 r5 r6 r7 */

/* The link-state result that means the dispatch must also run. */
enum { LINK_STATE_NEEDS_DISPATCH = 2 };

/* Bit patterns used as compare operands and NZ values. */
static const u32 INT32_MIN_BITS = 0x80000000u;
static const u32 INT32_MAX_BITS = 0x7FFFFFFFu;
static const u32 ALL_BITS_SET = 0xFFFFFFFFu;

typedef struct {
    u32 result;
    bool z, n, c, v;
} flag_outcome;

/* Operands for the two flag macros that together produce the wanted NZCV.
 * SET_FLAGS_CMP sets C and V (its N and Z are overwritten next).
 * SET_FLAGS_NZ then sets N and Z and leaves C and V alone, as MOVS does. */
typedef struct {
    u32 result;
    u32 cmp_a, cmp_b;
    u32 nz_value;
} flag_plan;

static bool sign_bit(u32 x) { return (x >> 31) != 0; }

/* Flags that a compare of a with b (a - b) would leave; result is a. */
static flag_outcome cmp_outcome(u32 a, u32 b) {
    u32 diff = a - b;
    flag_outcome f;
    f.result = a;
    f.z = (a == b);
    f.n = sign_bit(diff);
    f.c = (a >= b);
    f.v = sign_bit((a ^ b) & (a ^ diff));
    return f;
}

/* Choose compare operands that give the wanted C and V, and an NZ value that
 * gives the wanted N and Z. */
static flag_plan encode_flags(flag_outcome f) {
    flag_plan p;
    p.result = f.result;

    if (f.c) {
        if (f.v) {
            p.cmp_a = INT32_MIN_BITS; p.cmp_b = 1u;      /* C=1, V=1 */
        } else {
            p.cmp_a = 1u; p.cmp_b = 0u;                  /* C=1, V=0 */
        }
    } else {
        if (f.v) {
            p.cmp_a = INT32_MAX_BITS; p.cmp_b = ALL_BITS_SET; /* C=0, V=1 */
        } else {
            p.cmp_a = 0u; p.cmp_b = 1u;                  /* C=0, V=0 */
        }
    }

    if (f.n)
        p.nz_value = INT32_MIN_BITS;   /* N=1, Z=0 */
    else if (f.z)
        p.nz_value = 0u;               /* N=0, Z=1 */
    else
        p.nz_value = 1u;               /* N=0, Z=0 */

    return p;
}

/* Runs the link-state update and, when it asks for it, the dispatch.
 * arg_a..arg_f are the inputs of the update call, in its order.
 * Returns the result and the flags the original leaves behind. */
static flag_plan link_state_dispatch_plan(u32 arg_a, u32 arg_b, u32 arg_c,
                                          u32 arg_d, u32 arg_e, u32 arg_f) {
    call_battle_updateLinkState_803DEB4_result link =
        call_battle_updateLinkState_803DEB4(arg_a, arg_b, arg_c, arg_d, arg_e, arg_f);

    flag_outcome f;
    if (link.phase != LINK_STATE_NEEDS_DISPATCH) {
        /* No dispatch: the flags are those of a compare with the link phase. */
        f = cmp_outcome(link.phase, LINK_STATE_NEEDS_DISPATCH);
    } else {
        call_e_dispatchStateHandler_result d = call_e_dispatchStateHandler(
            link.phase, link.out2, link.out3, link.out4, link.out6,
            link.out8, link.out9, link.out11, link.out12);
        f.result = d.result;
        f.z = d.z;
        f.n = d.n;
        f.c = d.c;
        f.v = d.v;
    }

    return encode_flags(f);
}

Next link_updateStateAndDispatch_803EB04(void) {
    flag_plan p = link_state_dispatch_plan(R4, R5, R8, R9, R11, R12);
    R0 = p.result;
    SET_FLAGS_CMP(p.cmp_a, p.cmp_b);
    SET_FLAGS_NZ(p.nz_value);
    RETURN_TO_CALLER();
}

/* ── clearStruct200BC30_803EBAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Results of ZeroFillByWord, as the BIOS call leaves them. */
typedef struct {
    u32 fill_end;      /* r1: end of the zeroed buffer */
    u32 cpuset_mode;   /* r2: CpuSet control word left in place */
    u32 zero_source;   /* r3: fixed-source zero word left in place */
} call_ZeroFillByWord_result_clearStruct200BC30_803EBAC;

/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_clearStruct200BC30_803EBAC call_ZeroFillByWord_clearStruct200BC30_803EBAC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_clearStruct200BC30_803EBAC){ R1, R2, R3 };
}

/* Size in bytes of the eStruct200BC30 work struct. */
enum { ESTRUCT200BC30_SIZE = 0x20 };

/* Zero the 0x20-byte eStruct200BC30 block. ZeroFillByWord leaves r2 and r3 as they are
 * after the call, so the adapter below has nothing more to write. */
void clear_eStruct200BC30(void) {
    call_ZeroFillByWord_clearStruct200BC30_803EBAC(A_eStruct200BC30, ESTRUCT200BC30_SIZE);
}

/* clearStruct200BC30_803EBAC(lr) -> r2 (r2 and r3 are left as ZeroFillByWord returns them) */
Next clearStruct200BC30_803EBAC(void) {
    clear_eStruct200BC30();
    RETURN_TO_CALLER();
}

/* ── sub_803EBB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u32 dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte(u32 dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* The cleared block starts at this offset inside eStruct200BC30 and is this many bytes long. */
enum {
    ESTRUCT200BC30_CLEAR_OFFSET = 2,
    ESTRUCT200BC30_CLEAR_SIZE = 0x20,
};

/* Clear the 32-byte block at eStruct200BC30 + 2 (ZeroFillByByte(dst, 0x20)). */
void clear_eStruct200BC30_block(void) {
    call_ZeroFillByByte(A_eStruct200BC30 + ESTRUCT200BC30_CLEAR_OFFSET, ESTRUCT200BC30_CLEAR_SIZE);
}

/* sub_803EBB8: no inputs used, no outputs; returns to the caller. */
Next sub_803EBB8(void) {
    clear_eStruct200BC30_block();
    RETURN_TO_CALLER();
}

/* ── resetAndInitStruct200BC30_803EBC8 ── */
/* Size in bytes of the eStruct200BC30 state block cleared on reset. */
enum { ESTRUCT200BC30_SIZE_resetAndInitStruct200BC30_803EBC8 = 0x20 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_link_state_34(u32 value);
/* generated wrapper: sub_803EF84 calls its typed function store_link_state_34 directly (C values, no guest registers) */
static inline void call_sub_803EF84(u32 value) {
    store_link_state_34(value);
}

/* Leftover values the fill routine leaves in its output registers; the caller does not use them. */
typedef struct { u32 buffer_end, control_word, scratch_word; bool carry, overflow; } call_ZeroFillByWord_result_resetAndInitStruct200BC30_803EBC8;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_resetAndInitStruct200BC30_803EBC8 call_ZeroFillByWord_resetAndInitStruct200BC30_803EBC8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_resetAndInitStruct200BC30_803EBC8){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void zero_fill_after_setup(void);
/* generated wrapper: sub_803EF60 calls its typed function zero_fill_after_setup directly (C values, no guest registers) */
static inline void call_sub_803EF60(void) {
    zero_fill_after_setup();
}

/* Reset the eStruct200BC30 block: clear its 0x20 bytes, after first running
 * sub_803EF84 on dword_200B1B0 and then sub_803EF60. */
void reset_and_init_struct200BC30(void) {
    call_sub_803EF84(A_dword_200B1B0);
    call_ZeroFillByWord_resetAndInitStruct200BC30_803EBC8(A_eStruct200BC30, ESTRUCT200BC30_SIZE_resetAndInitStruct200BC30_803EBC8);
    call_sub_803EF60();
}

/* resetAndInitStruct200BC30_803EBC8: no inputs beyond LR, no outputs. */
Next resetAndInitStruct200BC30_803EBC8(void) {
    reset_and_init_struct200BC30();
    RETURN_TO_CALLER();
}

/* ── e_setJumpOffset ── */
/* Store the jump offset (low byte of the argument) in eStruct200BC30.
 * Returns the struct's base address, which the original leaves in r1. */
static u32 store_jump_offset(u8 offset) {
    u32 struct_base = A_eStruct200BC30;
    /* Same address as the original: base + (JumpOffset05 - 0x200BC30) */
    ST8(struct_base + (A_eStruct200BC30_JumpOffset05 - 0x200BC30), offset);
    return struct_base;
}

/* e_setJumpOffset(r0 = offset) -> r1 = &eStruct200BC30 */
Next e_setJumpOffset(void) {
    R1 = store_jump_offset((u8)R0);
    RETURN_TO_CALLER();
}

/* ── e_getJumpOffset05 ── */
/* Returns the jump offset byte (offset 5) of the eStruct200BC30 block, zero-extended. */
static u32 get_jump_offset_05(void) {
    return LD8(A_eStruct200BC30_JumpOffset05);
}

/* e_getJumpOffset05(void) -> r0 = jump offset 05 */
Next e_getJumpOffset05(void) {
    R0 = get_jump_offset_05();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getRef ── */
/* eStruct200BC30_getRef: returns the address of the eStruct200BC30 object. */
u32 eStruct200BC30_address(void) {
    return A_eStruct200BC30;
}

/* eStruct200BC30_getRef() -> r0 = &eStruct200BC30 */
Next eStruct200BC30_getRef(void) {
    R0 = eStruct200BC30_address();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_runStep ── */
/* eStruct200BC30_runStep (0803EBFC): read the step-state byte at JumpOffset05 of
 * eStruct200BC30, look up the matching handler in the two-entry table at
 * off_803EC10, and run it. The handler gets the same registers as in the original
 * (r1 = state byte, r5 = eStruct200BC30). Returns the handler's R0 unchanged. */

/* register form: indirect call through a code address read from the jump table.
 * The original pushes and pops r4-r7 around the call, so the handler cannot
 * change them, and r5 is set to eStruct200BC30 for the handler. */
static u32 call_step_handler(u32 handler_addr, u32 state_byte) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = handler_addr;
    R1 = state_byte;
    R5 = A_eStruct200BC30;
    GUEST_CALL_ADDR(handler_addr);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    return R0;
}

static u32 run_step_handler(void) {
    u8 state = LD8(A_eStruct200BC30_JumpOffset05);
    u32 handler_addr = LD32(A_off_803EC10 + state);
    return call_step_handler(handler_addr, state);
}

/* eStruct200BC30_runStep(void) */
Next eStruct200BC30_runStep(void) {
    R0 = run_step_handler();
    RETURN_TO_CALLER();
}

/* ── e_dispatchStateHandler ── */
/* Byte offset into the handler table; it is also the current link state (0 = check state). */
#define STATE_OFFSET (A_eStruct200BC30_JumpOffset05 - A_eStruct200BC30)

typedef struct {
    u32 value;   /* what the dispatcher returns */
    u32 state;   /* state offset after the handler ran */
} DispatchResult;

/* register form: the handler is reached through a jump table and runs with r5 = the link
 * state struct and r7 = the dispatcher's argument; r4-r7 are kept for our caller. */
static u32 call_state_handler_e_dispatchStateHandler(u32 handler, u32 offset, u32 arg) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 status;

    R0 = handler;
    R1 = offset;
    R5 = A_eStruct200BC30;
    R7 = arg;
    GUEST_CALL_ADDR(handler);
    status = R0;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return status;
}

/* Run the handler for the current link state (check state table, or sync inputs).
 * Passes `arg` back, except that a handler status of 4 is returned when the state
 * is (back) at 0 afterwards. */
static DispatchResult dispatch_state_handler(u32 arg) {
    u32 offset = LD8(A_eStruct200BC30 + STATE_OFFSET);
    u32 handler = off_803ED40[offset / sizeof(*off_803ED40)];
    u32 status = call_state_handler_e_dispatchStateHandler(handler, offset, arg);
    DispatchResult result;

    result.state = LD8(A_eStruct200BC30 + STATE_OFFSET);
    result.value = arg;
    if (result.state == 0 && status == 4)
        result.value = status;
    return result;
}

/* e_dispatchStateHandler(r0 = default result) -> r0, r1 = state offset, flags of r0 */
Next e_dispatchStateHandler(void) {
    DispatchResult result = dispatch_state_handler(R0);
    R0 = result.value;
    R1 = result.state;
    SET_FLAGS_ADD(R0, 0);   /* mov r0, r7: N/Z from r0, C and V clear */
    RETURN_TO_CALLER();
}

/* ── link_syncInputs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

void set_link_state_from_coords(BattleObject *obj, s32 incoming_coord);
/* generated wrapper: link_setStateFromObjectCoords calls its typed function set_link_state_from_coords directly (C values, no guest registers) */
static inline u32 call_link_setStateFromObjectCoords(u32 r2, u32 obj) {
    set_link_state_from_coords(G(BattleObject, obj), (s32)r2);
    return r2;
}

void set_wait_timeout(u32 record, u32 entry_r2);
/* generated wrapper: eLinkState_setWaitTimeout calls its typed function set_wait_timeout directly (C values, no guest registers) */
static inline u32 call_eLinkState_setWaitTimeout(u32 entry_r2, u32 record) {
    set_wait_timeout(record, entry_r2);
    return entry_r2;
}

u32 read_link_state_word_34(void);
/* generated wrapper: sub_803EF7C calls its typed function read_link_state_word_34 directly (C values, no guest registers) */
static inline u32 call_sub_803EF7C_link_syncInputs(void) {
    return read_link_state_word_34();
}

u32 read_link_state_byte(void);
/* generated wrapper: sub_8144D18 calls its typed function read_link_state_byte directly (C values, no guest registers) */
static inline u32 call_sub_8144D18(void) {
    return read_link_state_byte();
}

u32 read_link_state_byte_sub_8144D24(void);
/* generated wrapper: sub_8144D24 calls its typed function read_link_state_byte_sub_8144D24 directly (C values, no guest registers) */
static inline u32 call_sub_8144D24(void) {
    return read_link_state_byte_sub_8144D24();
}

u32 eStruct200BC30_address(void);
/* generated wrapper: eStruct200BC30_getRef calls its typed function eStruct200BC30_address directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getRef(void) {
    return eStruct200BC30_address();
}

/* eLinkState fields used here */
#define LINK_STATE_STREAM_SIZE   0x20  /* bytes to unpack into each player's buffer */
#define LINK_STATE_FIRST_BUFFER  0x38  /* pointer: first active player's data */
#define LINK_STATE_SECOND_BUFFER 0x3C  /* pointer: second active player's data */

#define LINK_SLOT_COUNT_link_syncInputs   4
#define LINK_FRAME_SIZE   (LINK_SLOT_COUNT_link_syncInputs * 2)  /* one halfword per slot */
#define LINK_HEADER_MASK  0xFC

typedef struct {
    u32 sequence;     /* r0: outgoing packet sequence number after the increment */
    u32 sequenceRef;  /* r1: struct that holds the sequence counter */
    u32 r2;           /* last unpacked halfword, or what the header handlers left */
    u32 firstEnd;     /* r3: end of the data written to the first player's buffer */
    u32 r5;           /* caller's r5, unchanged */
} LinkSyncResult;

/* Split the received link data into the two active players' buffers, handle
 * any command header in them, then fill in this frame's outgoing packet. */
static LinkSyncResult link_sync_inputs(u32 callerR5) {
    LinkSyncResult result;
    u32 firstOffset = 0;
    u32 secondOffset = 0;
    bool foundFirst = false;

    /* Find which halfword of each received frame belongs to each active player. */
    for (u32 slot = 0; slot < LINK_SLOT_COUNT_link_syncInputs; slot++) {
        if (call_link_isSlotTimerEnabled_803E78C(slot + 1))
            continue;
        if (!foundFirst) {
            firstOffset = slot * 2;
            foundFirst = true;
        } else {
            secondOffset = slot * 2;
        }
    }

    u32 first = LD32(A_eLinkState + LINK_STATE_FIRST_BUFFER);
    u32 second = LD32(A_eLinkState + LINK_STATE_SECOND_BUFFER);
    s32 remaining = LD32(A_eLinkState + LINK_STATE_STREAM_SIZE);
    u32 received = A_unk_2009480;
    u32 halfword;
    bool more;

    /* De-interleave the received frames (always at least one halfword each). */
    do {
        ST16(first, LD16(received + firstOffset));
        halfword = LD16(received + secondOffset);
        ST16(second, halfword);
        received += LINK_FRAME_SIZE;
        first += 2;
        second += 2;
        more = remaining > 2;
        remaining -= 2;
    } while (more);

    result.r2 = halfword;
    result.firstEnd = first;

    /* A header of 0xFC..0xFF at the start of a buffer is a command. */
    u32 buffer = LD32(A_eLinkState + LINK_STATE_FIRST_BUFFER);
    if ((LD8(buffer) & LINK_HEADER_MASK) == LINK_HEADER_MASK) {
        u32 data = LD32(A_eLinkState + LINK_STATE_FIRST_BUFFER);
        result.r2 = call_link_setStateFromObjectCoords(result.r2, data);
    }

    buffer = LD32(A_eLinkState + LINK_STATE_SECOND_BUFFER);
    if ((LD8(buffer) & LINK_HEADER_MASK) == LINK_HEADER_MASK) {
        u32 data = LD32(A_eLinkState + LINK_STATE_SECOND_BUFFER);
        result.r2 = call_eLinkState_setWaitTimeout(result.r2, data);
    }

    /* Build the outgoing packet: held buttons (high byte), sequence, status. */
    u32 packet = call_sub_803EF7C_link_syncInputs();
    ST8(packet + 0xE, call_sub_8144D18());
    ST8(packet + 0xF, call_sub_8144D24());

    u32 sequenceRef = call_eStruct200BC30_getRef();
    Joypad *joypad = eToolkit.JoypadPtr;
    ST8(packet, joypad->Held >> 8);

    u32 sequence = LD8(sequenceRef + 7) + 1;
    ST8(sequenceRef + 7, sequence);
    ST8(packet + 1, sequence);

    result.sequence = sequence;
    result.sequenceRef = sequenceRef;
    result.r5 = callerR5;
    return result;
}

Next link_syncInputs(void) {
    LinkSyncResult result = link_sync_inputs(R5);
    R0 = result.sequence;
    R1 = result.sequenceRef;
    R2 = result.r2;
    R3 = result.firstEnd;
    R5 = result.r5;  /* the header-handler wrappers load r5 with their argument */
    SET_FLAGS_ADD(result.sequence - 1, 1);
    RETURN_TO_CALLER();
}

/* ── e_setFlagBits ── */
/* Byte in the global flag block (eStruct200BC30) that holds the event flag bits. */
#define FLAG_BITS_OFFSET 0xD

/* OR the given bits into the flag byte. Only the low byte is stored, as the original strb does. */
void set_flag_bits_e_setFlagBits(u32 bits) {
    u32 flag_addr = A_eStruct200BC30 + FLAG_BITS_OFFSET;
    ST8(flag_addr, (u8)(LD8(flag_addr) | bits));
}

/* e_setFlagBits(r0 = bits): sets the given bits in the flag byte. No results, flags, or other registers change. */
Next e_setFlagBits(void) {
    set_flag_bits_e_setFlagBits(R0);
    RETURN_TO_CALLER();
}

/* ── sub_803EF60 ── */
/* Byte size of the state buffer that sub_803EF7C returns. */
enum { STATE_BUFFER_BYTES = 0x100 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_link_state_word_34(void);
/* generated wrapper: sub_803EF7C calls its typed function read_link_state_word_34 directly (C values, no guest registers) */
static inline u32 call_sub_803EF7C(void) {
    return read_link_state_word_34();
}

typedef struct { u32 dest_end, fill_word, leftover; bool z, n, c, v; } call_ZeroFillByEightWords_result;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result call_ZeroFillByEightWords(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result){ R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_803EF60: resets the link state, then zero-fills the buffer that
 * sub_803EF7C returns. The fill's extra results and flags are not used. */
void zero_fill_after_setup(void) {
    u32 state_buffer = call_sub_803EF7C();
    call_ZeroFillByEightWords(state_buffer, STATE_BUFFER_BYTES);
}

/* sub_803EF60: push {lr}; bl sub_803EF7C; ldr r1, =0x100; bl ZeroFillByEightWords; pop {pc} */
Next sub_803EF60(void) {
    zero_fill_after_setup();
    RETURN_TO_CALLER();
}

/* ── get_eLinkStateUnk38 ── */
/* get_eLinkStateUnk38 (0803EF74): returns the word at offset 0x38 of the link state block.
 * The disassembly labels it eCamera.unk_88, so the field is a camera value stored in eLinkState. */
u32 get_link_state_unk38(void) {
    return LD32(A_eLinkState + 0x38);
}

/* get_eLinkStateUnk38() -> r0 */
Next get_eLinkStateUnk38(void) {
    R0 = get_link_state_unk38();
    RETURN_TO_CALLER();
}

/* ── sub_803EF7C ── */
/* Returns the 32-bit word at offset 0x34 of the link state (eLinkState.Unk_34).
 * The symbols database labels it the camera's "end" value (eCamera.unk_84). */
u32 read_link_state_word_34(void) {
    return eLinkState.Unk_34;
}

/* sub_803EF7C(lr) -> r0 = eLinkState.Unk_34 */
Next sub_803EF7C(void) {
    R0 = read_link_state_word_34();
    RETURN_TO_CALLER();
}

/* ── sub_803EF84 ── */
/* Store the value in eLinkState.Unk_34 (eCamera.unk_84 in the camera view of the same address). */
void store_link_state_34(u32 value) {
    eLinkState.Unk_34 = value;
}

/* sub_803EF84(r0 = value) -> nothing; r1 is clobbered (scratch, as in the original). */
Next sub_803EF84(void) {
    store_link_state_34(R0);
    RETURN_TO_CALLER();
}

/* ── checkAnyCounterReached360 ── */
enum {
    COUNTER_COUNT = 4,
    COUNTER_LIMIT = 360
};

typedef struct {
    u32 reached;      /* 1 if some counter is at the limit, else 0 */
    u32 last_address; /* address of the last counter examined (left in r1) */
} CounterScan;

/* Scan the four counters, stopping at the first one that has reached 360. */
static CounterScan find_counter_at_limit(void) {
    CounterScan scan;
    u32 index;

    scan.reached = 0;
    for (index = 0; index < COUNTER_COUNT; index++) {
        scan.last_address = A_word_2010420 + index * 2;
        if (LD16(scan.last_address) >= COUNTER_LIMIT) {
            scan.reached = 1;
            break;
        }
    }
    return scan;
}

/* checkAnyCounterReached360() -> nz c v, r1 = last counter address, r2 = limit */
Next checkAnyCounterReached360(void) {
    CounterScan scan = find_counter_at_limit();
    R0 = scan.reached;
    R1 = scan.last_address;
    R2 = COUNTER_LIMIT;
    SET_FLAGS_ADD(scan.reached, 0); /* N/Z from the result, C and V clear */
    RETURN_TO_CALLER();
}

/* ── battle_clearScratchBuffers_803EFCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Zero-fill the four scratch buffers (byte_200AC20 and unk_2009AC0 for 0x20 and
 * 0x40 bytes, byte_200BC70 and word_200A010 for 0x200 bytes each).
 * The last ZeroFillByWord call leaves r2, r3, C and V behind, as the original does. */
void clear_scratch_buffers(void) {
    call_ZeroFillByWord(A_byte_200AC20, ZERO_FILL_SMALL_BUFFER);
    call_ZeroFillByWord(A_unk_2009AC0, ZERO_FILL_MEDIUM_SCRATCH_BUFFER);
    call_ZeroFillByWord(A_byte_200BC70, ZERO_FILL_LARGE_SCRATCH_BUFFER);
    call_ZeroFillByWord(A_word_200A010, ZERO_FILL_LARGE_SCRATCH_BUFFER);
}

/* battle_clearScratchBuffers_803EFCC: no arguments; returns with the flags and
 * r2/r3 left by the final ZeroFillByWord call. */
Next battle_clearScratchBuffers_803EFCC(void) {
    clear_scratch_buffers();
    RETURN_TO_CALLER();
}

/* ── copyIntoRingSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R1, R2, R3 };
}

/* Ring buffer of 8 slots, 0x40 bytes each, starting at unk_2009AC0.
 * byte_200AC20 holds the index of the next slot to fill. */
#define RING_BASE            A_unk_2009AC0
#define RING_NEXT_INDEX      A_byte_200AC20
#define RING_SLOT_BYTES      0x40u
#define RING_SLOT_COUNT      8u

/* Copy `size` bytes from `src` into the next ring slot, then advance the slot index.
 * The callee's r1-r3 results are left in place for the caller. */
static void copy_into_ring_slot(u32 src, u32 size) {
    u32 slot = LD8(RING_NEXT_INDEX);
    u32 dest = RING_BASE + slot * RING_SLOT_BYTES;

    call_CopyWords(src, dest, size);

    ST8(RING_NEXT_INDEX, (slot + 1) & (RING_SLOT_COUNT - 1));
}

/* copyIntoRingSlot(r0 = src, r1 = size) -> r1-r3 from CopyWords, r4-r7 preserved */
Next copyIntoRingSlot(void) {
    copy_into_ring_slot(R0, R1);
    RETURN_TO_CALLER();
}

/* ── copyAdvanceAnimTileFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_flag_bits_e_setFlagBits(u32 bits);
/* generated wrapper: e_setFlagBits calls its typed function set_flag_bits_e_setFlagBits directly (C values, no guest registers) */
static inline void call_e_setFlagBits(u32 bits) {
    set_flag_bits_e_setFlagBits(bits);
}

typedef struct { u32 r2, r3; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R2, R3 };
}

/* Copy one 0x40-byte frame of animation tile data into the frame ring at dest_base,
 * then advance the frame index (wraps at 8) and bump the 16-bit counter at state+8.
 * If the source's first byte is zero or its byte at +0xC is zero, set event flag 1. */
static void copy_advance_anim_tile_frame(u32 src, u32 size, u32 state, u32 dest_base) {
    if (LD8(src) == 0 || LD8(src + 0xC) == 0)
        call_e_setFlagBits(1);

    /* Read the current frame index before the copy, as the original does. */
    u8 frame = LD8(state + 3);
    u32 dest = dest_base + 0x40u * frame;
    call_CopyByEightWords(src, dest, size);

    u8 next_frame = (u8)((frame + 1) & 7);
    ST8(state + 3, next_frame);
    ST16(state + 8, LD16(state + 8) + 1);
}

/* copyAdvanceAnimTileFrame(r0 = src, r1 = size, r2 = state, r3 = dest base)
 * Registers r6 and r7 are left as they were on entry. */
Next copyAdvanceAnimTileFrame(void) {
    copy_advance_anim_tile_frame(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── queue_pushRingEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_CopyWords_result_queue_pushRingEntry;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_queue_pushRingEntry call_CopyWords_queue_pushRingEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_queue_pushRingEntry){ R2, R3 };
}

#define RING_SLOT_COUNT_queue_pushRingEntry   8
#define RING_SLOT_BYTES_queue_pushRingEntry   0x40
#define RING_HALF_BYTES   0xC

/* Write both 12-byte blocks into the ring slot at the write index, then advance the index. */
static void push_ring_entry(u32 first_block, u32 second_block) {
    u32 index = LD8(A_byte_200AC23);
    u32 slot = A_byte_200BC70 + index * RING_SLOT_BYTES_queue_pushRingEntry;

    call_CopyWords_queue_pushRingEntry(first_block, slot, RING_HALF_BYTES);
    call_CopyWords_queue_pushRingEntry(second_block, slot + RING_HALF_BYTES, RING_HALF_BYTES);

    ST8(A_byte_200AC23, (index + 1) & (RING_SLOT_COUNT_queue_pushRingEntry - 1));
}

/* queue_pushRingEntry: r0 = first block source, r1 = second block source.
 * r5 and r7 are pushed and popped by the original, so they are left unchanged. */
Next queue_pushRingEntry(void) {
    push_ring_entry(R0, R1);
    RETURN_TO_CALLER();
}

/* ── get_eLinkDiffState ── */
/* Classify the link difficulty from the two bytes at 0x0200AC21 and 0x0200AC23.
 * Returns 2 when the bytes are equal, 1 when the adjusted difference is at least 6, else 0. */
static u32 classify_link_diff(void) {
    s32 diff = (s32)LD8(A_byte_200AC23) - (s32)LD8(A_byte_200AC21);
    s32 adjusted;

    if (diff == 0)
        return 2;
    if (diff > 0)
        adjusted = diff;
    else
        adjusted = diff + 8;

    return adjusted >= 6 ? 1 : 0;
}

/* get_eLinkDiffState: 0803F158-0803F17C THUMB, bn6f asm03_1_1.s:13829
 * Result goes to r1 and r3. r5 is restored by the original's pop, so it is not written. */
Next get_eLinkDiffState(void) {
    R3 = classify_link_diff();
    R1 = R3;
    RETURN_TO_CALLER();
}

/* ── clear_e200AD04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u32 dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_clear_e200AD04(u32 dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Size of the field being cleared, in bytes. */
enum { WORD_SIZE_BYTES = 4 };

/* Zero the 4-byte word at word_200AD04 by filling it with zero bytes.
 * The ZeroFillByByte wrapper leaves its loop cursor as the original does, so nothing is returned. */
void clear_word_200AD04(void) {
    call_ZeroFillByByte_clear_e200AD04(A_word_200AD04, WORD_SIZE_BYTES);
}

/* clear_e200AD04() -> () ; r2 is left by the ZeroFillByByte call */
Next clear_e200AD04(void) {
    clear_word_200AD04();
    RETURN_TO_CALLER();
}

/* ── setByte_200AD04_803F4EC ── */
/* Store the low byte of the value into the global byte variable word_200AD04.
 * Returns the address written, which the original leaves in the output register. */
u32 store_byte_word_200AD04(u8 value) {
    word_200AD04 = value; /* Single global byte in IWRAM */
    return A_word_200AD04;
}

/* setByte_200AD04_803F4EC(r0 = value) -> r1 = &word_200AD04 */
Next setByte_200AD04_803F4EC(void) {
    R1 = store_byte_word_200AD04((u8)R0);
    RETURN_TO_CALLER();
}

/* ── sub_803F500 ── */
/* Frames the timer is set to: 3 seconds at 60 fps. */
enum {
    TIMER_RESET_FRAMES = 180
};

/* Sets the timer halfword at word_200AD06 (word_200AD04 + 2) to 3 seconds.
 * Takes no arguments and returns nothing. */
static void reset_timer_to_180_frames(void) {
    /* The header declares no variable or member for this timer halfword */
    word_200AD06 = TIMER_RESET_FRAMES;
}

/* sub_803F500: no inputs or outputs; clobbers the flags and two scratch registers. */
Next sub_803F500(void) {
    reset_timer_to_180_frames();
    RETURN_TO_CALLER();
}

/* ── sub_803F50C ── */
/* Stores a halfword at the second half of word_200AD04 (word_200AD06) and
 * returns the table base address, which the original leaves in r1. */
u32 store_second_halfword(u16 value) {
    ST16(A_word_200AD04 + 2, value);
    return A_word_200AD04;
}

/* sub_803F50C: stores 0x78 into the second halfword of word_200AD04.
 * Returns to the caller in lr. */
Next sub_803F50C(void) {
    R1 = store_second_halfword(0x78);
    RETURN_TO_CALLER();
}

/* loc_803F512: stores 0xF0 into the second halfword of word_200AD04.
 * Its own push {lr} is popped by the same path, so the stack is unchanged
 * and the return goes to lr as it was on entry. */
Next loc_803F512(void) {
    R1 = store_second_halfword(0xF0);
    RETURN_TO_CALLER();
}

/* ── notZero_eByte200AD04 ── */
/* Returns the byte at word_200AD04 (the caller branches on it being zero or not). */
u32 read_event_byte_200AD04(void) {
    return word_200AD04; /* Event/state byte at 0x200AD04 */
}

/* notZero_eByte200AD04: leaves the address of word_200AD04 in R1, the byte there in R0,
 * and sets the N/Z flags from that byte. */
Next notZero_eByte200AD04(void) {
    R1 = A_word_200AD04;
    R0 = read_event_byte_200AD04();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── tickCountdownGate_803F530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04_tickCountdownGate_803F530(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

typedef struct { u32 out2, out3, flushValue, out5, gateResult, out7, out8, out9, out10, out11, out12; bool z, n; } call_battle_getLinkStateCode_803F560_result_tickCountdownGate_803F530;
/* register form: generated wrapper: battle_getLinkStateCode_803F560 has no typed C interface yet */
static inline call_battle_getLinkStateCode_803F560_result_tickCountdownGate_803F530 call_battle_getLinkStateCode_803F560_tickCountdownGate_803F530(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_getLinkStateCode_803F560);
    return (call_battle_getLinkStateCode_803F560_result_tickCountdownGate_803F530){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 store_byte_word_200AD04(u8 value);
/* generated wrapper: setByte_200AD04_803F4EC calls its typed function store_byte_word_200AD04 directly (C values, no guest registers) */
static inline void call_setByte_200AD04_803F4EC_tickCountdownGate_803F530(u32 value) {
    store_byte_word_200AD04((u8)value);
}

/* tickCountdownGate_803F530 (0x0803F530): decrements a countdown while the
 * link state is non-zero. Returns the value the original's final test
 * examines (0 sets Z, nonzero sets N/NZ). */
static u32 tick_countdown_gate(u32 contextA, u32 contextB, u32 contextC, u32 contextD, u32 contextE) {
    /* Nothing to do while the gate byte at 200AD04 is zero. */
    if (call_notZero_eByte200AD04_tickCountdownGate_803F530())
        return 0;

    /* Query the link state code with mode 1. */
    call_battle_getLinkStateCode_803F560_result_tickCountdownGate_803F530 link =
        call_battle_getLinkStateCode_803F560_tickCountdownGate_803F530(1, contextA, contextB, contextC, contextD, contextE);
    if (link.z) {
        /* Link state code is zero: flush the byte with the value the link query left. */
        call_setByte_200AD04_803F4EC_tickCountdownGate_803F530(link.flushValue);
        return link.gateResult;
    }

    /* Otherwise count the halfword at 200AD06 down by one. */
    /* Gate countdown halfword */
    u32 remaining = word_200AD06 - 1;
    word_200AD06 = remaining;
    if (remaining != 0)
        return 1;   /* Still counting. */

    /* Countdown finished: clear the gate byte. */
    call_setByte_200AD04_803F4EC_tickCountdownGate_803F530(0);
    return 0;
}

/* Thin adapter: the original pops r4 and r6 on return, so they are restored
 * to their entry values after the calls. The flags come from the typed
 * function's result. */
Next tickCountdownGate_803F530(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 flags = tick_countdown_gate(R5, R8, R9, R11, R12);
    R4 = savedR4;
    R6 = savedR6;
    SET_FLAGS_NZ(flags);
    RETURN_TO_CALLER();
}

/* ── battle_getLinkStateCode_803F560 ── */
/* Battle-mode, link-slot and link-code values used by the state-code logic. */
enum {
    LINK_MODE_POLL = 2,           /* battle mode: poll the link partner */
    LINK_MODE_KEEP = 4,           /* battle mode: keep the 0xFF code */
    LINK_SLOT_COUNT = 4,          /* number of link slots scanned */
    LINK_SLOT_DROP_STATE = 2,     /* slot state that drops the code to 0 */
    LINK_CODE_KEEP = 0xFF,        /* state code: keep the current link state */
    LINK_CODE_OTHER_MODE = 0x80,  /* state code: any battle mode other than poll or keep */
    LINK_CODE_DROPPED = 0,        /* state code: a link slot dropped out */
    LINK_POLL_NO_DATA = 0xFF,     /* partner poll result: no data arrived */
};

/* Result of battle_getLinkStateCode_803F560: the state code, the auxiliary value left
 * by the last callee, and the entry values of the preserved registers (which the
 * original pushes and pops, so they end unchanged). */
struct sub_803F560_result {
    u32 code;                     /* LINK_CODE_KEEP / LINK_CODE_OTHER_MODE / LINK_CODE_DROPPED */
    u32 aux_value;
    u32 saved_slot_base;
    u32 saved_code_arg;
    u32 saved_loop_arg;
};

/* register form: calls battle_updateLinkState_803DEB4 outside this file, which has no typed C interface yet */
static u32 current_battle_mode(u32 *r1_out) {
    R6 = LINK_CODE_KEEP;          /* the caller always passes 0xFF in r6 */
    GUEST_CALL(battle_updateLinkState_803DEB4);
    *r1_out = R1;                 /* r1 leftover: becomes the final r1 unless overwritten later */
    return R0;
}

/* register form: calls e_pickBre5TagBlock outside this file, which has no typed C interface yet */
static u32 poll_link_partner(u32 *r2_out) {
    R0 = 0;
    R1 = 1;
    R6 = LINK_CODE_KEEP;          /* r6 still holds 0xFF at this point */
    GUEST_CALL(e_pickBre5TagBlock);
    *r2_out = R2;                 /* the answer also arrives in r2; the caller moves it into r1 */
    return R0;
}

/* register form: calls battle_getTimerEnableFlag outside this file, which has no typed C interface yet */
static u32 link_player_state(u32 slot, u32 running_result, u32 entry_r4) {
    R0 = slot;
    R7 = slot;                    /* r7 is the loop counter here */
    R4 = entry_r4 + slot;         /* the original bumps r4 once per earlier iteration */
    R6 = running_result;          /* the running 0xFF/0 result is live in r6 */
    GUEST_CALL(battle_getTimerEnableFlag);
    return R0;
}

/* Work out a link-related state code.  Ask the battle mode first: the keep mode
 * keeps 0xFF, any other mode but the poll mode gives 0x80, and the poll mode asks
 * the link partner.  If the poll returns no data its auxiliary value becomes the
 * output's auxiliary value and the code stays 0xFF; otherwise scan the link slots
 * and drop the code to 0 when slot 1 or 3 is in the drop state (with the
 * auxiliary value cleared). */
static struct sub_803F560_result probe_link_state(u32 entry_slot_base, u32 entry_code_arg, u32 entry_loop_arg) {
    struct sub_803F560_result out;
    u32 mode_aux;

    u32 mode = current_battle_mode(&mode_aux);
    if (mode == LINK_MODE_POLL) {
        u32 poll_aux;
        u32 poll = poll_link_partner(&poll_aux);
        if (poll == LINK_POLL_NO_DATA) {
            /* No data: the partner's auxiliary value is passed on; the code stays 0xFF. */
            out.code = LINK_CODE_KEEP;
            out.aux_value = poll_aux;
        } else {
            u32 result = LINK_CODE_KEEP;
            for (u32 slot = 0; slot < LINK_SLOT_COUNT; slot++) {
                /* slots 1 and 3 are the odd slots */
                if (link_player_state(slot, result, entry_slot_base) == LINK_SLOT_DROP_STATE && (slot & 1))
                    result = LINK_CODE_DROPPED;
            }
            out.code = result;
            out.aux_value = 0;
        }
    } else if (mode == LINK_MODE_KEEP) {
        out.code = LINK_CODE_KEEP;
        out.aux_value = mode_aux;
    } else {
        out.code = LINK_CODE_OTHER_MODE;
        out.aux_value = mode_aux;
    }

    out.saved_slot_base = entry_slot_base;
    out.saved_code_arg = entry_code_arg;
    out.saved_loop_arg = entry_loop_arg;
    return out;
}

/* battle_getLinkStateCode_803F560: returns a link-state code in r0 (0xFF, 0x80 or 0).
 * N/Z come from the code; C/V are clear, as the original's trailing
 * "mov r0,r6" (a flag-setting ADDS with 0) plus TST leave them.
 * The auxiliary value varies by path; the other registers keep whatever the callees
 * left, and the preserved registers are restored to their entry values. */
Next battle_getLinkStateCode_803F560(void) {
    struct sub_803F560_result out = probe_link_state(R4, R6, R7);
    R0 = out.code;
    R1 = out.aux_value;
    R4 = out.saved_slot_base;
    R6 = out.saved_code_arg;
    R7 = out.saved_loop_arg;
    SET_FLAGS_ADD(out.code, 0);   /* ADDS code,#0 then TST: N/Z from code, C=V=0 */
    RETURN_TO_CALLER();
}

/* ── copy_storeHalfwordRecord ── */
/* copy_storeHalfwordRecord: 0803F618-0803F62C THUMB, bn6f asm03_1_1.s:14602
 *
 * Stores the low halfword of value at A_byte_2009940 + 2*index + 8*stride_count
 * (index = r1, stride_count = r2). The original saves r0-r7 and lr on entry and
 * pops them on return, so r4 and r5 end up with their entry values. The adapter
 * therefore writes no output registers, even though the contract lists r4 and r5.
 */
void store_halfword_record(u32 value, u32 index, u32 stride_count) {
    u32 record_stride = 4 << 1;                       /* 8 bytes per stride unit */
    u32 offset = (index << 1) + stride_count * record_stride;
    ST16(A_byte_2009940 + offset, value);
}

Next copy_storeHalfwordRecord(void) {
    store_halfword_record(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── rfu_countPlayersByStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimerEnableRead read_timer_enable_flag(u8 index);
/* generated wrapper: battle_getTimerEnableFlag calls its typed function read_timer_enable_flag directly (C values, no guest registers) */
static inline u32 call_battle_getTimerEnableFlag_rfu_countPlayersByStatus(u32 index) {
    return read_timer_enable_flag((u8)index).flag_value;
}

/* Per-status player counts for rfu_countPlayersByStatus.
 * count_status1: slots whose battle_getTimerEnableFlag returned 1.
 * count_status2: slots whose battle_getTimerEnableFlag returned 2. */
typedef struct {
    u32 count_status1;
    u32 count_status2;
} PlayerStatusCounts;

/* Bits 2..4 of the link-state word hold the number of player slots. */
#define LINK_PLAYER_COUNT_MASK 0x1C

static PlayerStatusCounts count_players_by_status(void) {
    PlayerStatusCounts counts = {0, 0};
    u32 link_flags = LD32(A_eLinkState + (A_dword_2009A18 - 0x20099D0));
    u32 player_count = (link_flags & LINK_PLAYER_COUNT_MASK) >> 2;

    for (u32 slot = 0; slot < player_count; slot++) {
        u32 status = call_battle_getTimerEnableFlag_rfu_countPlayersByStatus(slot);
        if (status == 2) {
            counts.count_status2++;
        } else if (status == 1) {
            counts.count_status1++;
        }
    }
    return counts;
}

/* rfu_countPlayersByStatus: r0 = count_status1, r1 = count_status2.
 * r4-r6 are restored by the original's pop, so the adapter leaves them alone. */
Next rfu_countPlayersByStatus(void) {
    PlayerStatusCounts counts = count_players_by_status();
    R0 = counts.count_status1;
    R1 = counts.count_status2;
    RETURN_TO_CALLER();
}

/* ── battle_resetStateForNewBattle_803F6B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_ZeroFillByHalfword_result;
/* register form: generated wrapper: ZeroFillByHalfword has no typed C interface yet */
static inline call_ZeroFillByHalfword_result call_ZeroFillByHalfword(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByHalfword);
    return (call_ZeroFillByHalfword_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4; } call_crt0_entry_trampoline_8000288_result;
/* register form: generated wrapper: crt0_entry_trampoline_8000288 has no typed C interface yet */
static inline call_crt0_entry_trampoline_8000288_result call_crt0_entry_trampoline_8000288(void) {
    GUEST_CALL(crt0_entry_trampoline_8000288);
    return (call_crt0_entry_trampoline_8000288_result){ R4 };
}

typedef struct { u32 r4, r5, r6, r7; } call_eLinkState_ResetForNewUse_803DE88_result;
/* register form: generated wrapper: eLinkState_ResetForNewUse_803DE88 has no typed C interface yet */
static inline call_eLinkState_ResetForNewUse_803DE88_result call_eLinkState_ResetForNewUse_803DE88(u32 r0) {
    R0 = r0;
    GUEST_CALL(eLinkState_ResetForNewUse_803DE88);
    return (call_eLinkState_ResetForNewUse_803DE88_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_803DEAC_result;
/* register form: generated wrapper: sub_803DEAC has no typed C interface yet */
static inline call_sub_803DEAC_result call_sub_803DEAC(void) {
    GUEST_CALL(sub_803DEAC);
    return (call_sub_803DEAC_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_803DCE8_result;
/* register form: generated wrapper: sub_803DCE8 has no typed C interface yet */
static inline call_sub_803DCE8_result call_sub_803DCE8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803DCE8);
    return (call_sub_803DCE8_result){ R4, R5, R6, R7 };
}

/* register form: generated wrapper: sub_813DBC0 has no typed C interface yet */
static inline void call_sub_813DBC0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_813DBC0);
}

typedef struct { u32 r3; bool c, v; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define LINK_STATE_TIMER_OFFSET 0x0C   /* halfword in eLinkState */
#define LINK_STATE_TIMER_INITIAL 0x3C

/* Reset the battle and link state ahead of a new battle.
 * battleType selects the word from the table at dword_803F734 that is passed to sub_813DBC0. */
void reset_state_for_new_battle(u32 battleType) {
    call_ZeroFillByHalfword(A_eStruct200F360, 0x20);
    call_crt0_entry_trampoline_8000288();

    /* reset the link state */
    call_eLinkState_ResetForNewUse_803DE88(0);
    call_sub_803DEAC();
    call_sub_803DCE8(0x10, 2, 4, 4);

    u32 typeParam = dword_803F734[battleType];
    call_sub_813DBC0(0, 0, typeParam);

    ST16(A_eLinkState + LINK_STATE_TIMER_OFFSET, LINK_STATE_TIMER_INITIAL);

    /* set event flag 0x172F (group 0x17, index 0x2F) */
    call_SetEventFlagFromImmediate(0x17, 0x2F);
}

/* battle_resetStateForNewBattle_803F6B0(r0 = battle type)
 * r2, r3, C and V are left as the final calls leave them. */
Next battle_resetStateForNewBattle_803F6B0(void) {
    reset_state_for_new_battle(R0);
    RETURN_TO_CALLER();
}

/* ── link_getSlotState_803F740 ── */
#define MODE_TABLE_ADDR   0x0803F774u
#define eLinkState_ADDR   0x20099D0u

typedef struct { u32 selector; u32 callee_r2; } ModeSelResult;

/* register form: calls link_getModeSelector_803DD30 outside this file, which has no typed C interface yet */
static ModeSelResult get_mode_selector(u32 index) {
    R0 = index;
    GUEST_CALL(link_getModeSelector_803DD30);
    /* Capture the callee's scratch r2; on the "invalid" path the original
     * never overwrites r2, so whatever the callee left is the visible output. */
    return (ModeSelResult){ R0, R2 };
}

typedef struct { u32 r0; u32 r1; u32 r2; u8 entry; } ModeLookupResult;

/* Look up the mode-selector byte for a link-player index.
 * If the table byte is 0xFF the slot is empty → r0=0, r1=1 (C set).
 * Otherwise read eCamera fields from eLinkState → r0=unk_66, r1=0, r2=unk_60 (C clear).
 * The original's 8*index+entry arithmetic is dead (r1 overwritten immediately after). */
static ModeLookupResult mode_table_lookup(u32 index) {
    ModeSelResult sel = get_mode_selector(index);
    u8 entry = LD8(MODE_TABLE_ADDR + sel.selector);

    ModeLookupResult res;
    res.entry = entry;
    if (entry == 0xFF) {
        res.r0 = 0;
        res.r1 = 1;
        res.r2 = sel.callee_r2;
    } else {
        res.r0 = LD16(eLinkState_ADDR + 0x16);   /* eCamera.unk_66 */
        res.r1 = 0;
        res.r2 = LD16(eLinkState_ADDR + 0x10);   /* eCamera.unk_60 */
    }
    return res;
}

/* link_getSlotState_803F740(r0 = link index) -> r0, r1, r2, c, v */
Next link_getSlotState_803F740(void) {
    ModeLookupResult res = mode_table_lookup(R0);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(res.entry, 0xFF);
    RETURN_TO_CALLER();
}

/* ── sub_803F798 ── */
/* Entry into the loop shared with loc_803F7A2, starting at index 0.
 *
 * register form: loc_803F7A2 is the rest of this function's body. It runs on the
 * frame pushed here (r1-r7, lr) and pops that frame itself when it finishes, so
 * the frame must be on the guest stack and the start index must be in r4. */
static void start_at_first_index(void) {
    SP -= 32;
    ST32(SP, R1);
    ST32(SP + 4, R2);
    ST32(SP + 8, R3);
    ST32(SP + 12, R4);
    ST32(SP + 16, R5);
    ST32(SP + 20, R6);
    ST32(SP + 24, R7);
    ST32(SP + 28, LR);

    R4 = 0;    /* start index */
    GUEST_CALL(loc_803F7A2);
}

/* sub_803F798: results and flags are those left by loc_803F7A2 */
Next sub_803F798(void) {
    start_at_first_index();
    RETURN_TO_CALLER();
}

/* ── save_writeAndVerifyEWRAMToSRAM_803F79E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r8, r9, r10, r11, r12; bool z, n; } call_save_BackupToGamePakWithRetry_803FAB4_result;
/* register form: generated wrapper: save_BackupToGamePakWithRetry_803FAB4 has no typed C interface yet */
static inline call_save_BackupToGamePakWithRetry_803FAB4_result call_save_BackupToGamePakWithRetry_803FAB4(u32 r8, u32 r9, u32 r11, u32 r12) {
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_BackupToGamePakWithRetry_803FAB4);
    return (call_save_BackupToGamePakWithRetry_803FAB4_result){ R4, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: rollRngSeedIntoExtraToolkitPtrs_8006e26 has no typed C interface yet */
static inline void call_rollRngSeedIntoExtraToolkitPtrs_8006e26(void) {
    GUEST_CALL(rollRngSeedIntoExtraToolkitPtrs_8006e26);
}

/* register form: generated wrapper: info_copyTimestampToWorkArea_803F8B2 has no typed C interface yet */
static inline void call_info_copyTimestampToWorkArea_803F8B2(void) {
    GUEST_CALL(info_copyTimestampToWorkArea_803F8B2);
}

typedef struct { u32 r0, r4; } call_s2001c04_ComputeChecksumOfEwramRegion_803F894_result;
/* register form: generated wrapper: s2001c04_ComputeChecksumOfEwramRegion_803F894 has no typed C interface yet */
static inline call_s2001c04_ComputeChecksumOfEwramRegion_803F894_result call_s2001c04_ComputeChecksumOfEwramRegion_803F894(void) {
    GUEST_CALL(s2001c04_ComputeChecksumOfEwramRegion_803F894);
    return (call_s2001c04_ComputeChecksumOfEwramRegion_803F894_result){ R0, R4 };
}

/* register form: generated wrapper: save_CommitWorkBufferToGamePak_803FB04 has no typed C interface yet */
static inline void call_save_CommitWorkBufferToGamePak_803FB04(u32 r0) {
    R0 = r0;
    GUEST_CALL(save_CommitWorkBufferToGamePak_803FB04);
}

/* register form: generated wrapper: encryption_xorBufferWithKey_8006df6 has no typed C interface yet */
static inline void call_encryption_xorBufferWithKey_8006df6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(encryption_xorBufferWithKey_8006df6);
}

typedef struct { u32 r3, r4, r5; } call_libSave_CopyToGamePak_result;
/* register form: generated wrapper: libSave_CopyToGamePak has no typed C interface yet */
static inline call_libSave_CopyToGamePak_result call_libSave_CopyToGamePak_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(libSave_CopyToGamePak);
    return (call_libSave_CopyToGamePak_result){ R3, R4, R5 };
}

typedef struct { u32 r0, r5, r6, r8, r9, r10, r11, r12; } call_save_runCompareRoutineFromStack_814D9C4_result;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result call_save_runCompareRoutineFromStack_814D9C4(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result){ R0, R5, R6, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: encryption_save_memSetFlags_8006E0E has no typed C interface yet */
static inline void call_encryption_save_memSetFlags_8006E0E_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(encryption_save_memSetFlags_8006E0E);
}

typedef struct { bool c, v; } call_ClearEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E call_ClearEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool c, v; } call_SetEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E call_SetEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SAVE_BUFFER_SIZE      0x6710
#define SAVE_SRAM_ADDRESS     0x0E000100
#define SAVE_VERIFY_ATTEMPTS  3
#define S2001C04_CHECKSUM     0x68
/* EVENT_1704, split into the two immediates the flag routines take */
#define SAVE_FAILED_FLAG_LO   0x17
#define SAVE_FAILED_FLAG_HI   4

/* Record where the overworld player is standing, so loading the save puts them back there. */
static void store_player_position_in_game_state(void) {
    u32 gameState = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u32 player = LD32(gameState + oGameState_OverworldPlayerObjectPtr);

    ST32(gameState + oGameState_PlayerX, LD32(player + oOWPlayerObject_X));
    ST32(gameState + oGameState_PlayerY, LD32(player + oOWPlayerObject_Y));
    ST32(gameState + oGameState_PlayerZ, LD32(player + oOWPlayerObject_Z));
    ST32(gameState + oGameState_FacingDirectionAfterWarp,
         LD8(player + oOWPlayerObject_FacingDirection));
}

/* Write the save to the cartridge and read it back to verify it.
 * keepStoredPosition == 0 first stores the player's current position in the save.
 * r8/r9/r11/r12 are only handed on to the callees.
 * Returns 0 on success, 1 on failure (and clears EVENT_1704). */
static u32 write_and_verify_save(u32 keepStoredPosition, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_save_BackupToGamePakWithRetry_803FAB4_result backup =
        call_save_BackupToGamePakWithRetry_803FAB4(r8, r9, r11, r12);
    r8 = backup.r8;
    r9 = backup.r9;
    r11 = backup.r11;
    r12 = backup.r12;

    if (backup.z) {
        if (keepStoredPosition == 0)
            store_player_position_in_game_state();

        /* The whole write is redone if the buffer's checksum no longer matches afterwards. */
        for (;;) {
            u32 attempt;
            bool verified = false;

            call_rollRngSeedIntoExtraToolkitPtrs_8006e26();
            call_info_copyTimestampToWorkArea_803F8B2();
            call_save_CommitWorkBufferToGamePak_803FB04(
                call_s2001c04_ComputeChecksumOfEwramRegion_803F894().r0);
            call_encryption_xorBufferWithKey_8006df6(A_timer_2000000, SAVE_BUFFER_SIZE);

            for (attempt = 0; attempt < SAVE_VERIFY_ATTEMPTS; attempt++) {
                call_save_runCompareRoutineFromStack_814D9C4_result compare;

                call_libSave_CopyToGamePak_save_writeAndVerifyEWRAMToSRAM_803F79E(A_timer_2000000, SAVE_SRAM_ADDRESS, SAVE_BUFFER_SIZE);
                compare = call_save_runCompareRoutineFromStack_814D9C4(
                    A_timer_2000000, SAVE_SRAM_ADDRESS, SAVE_BUFFER_SIZE,
                    attempt, r8, r9, r11, r12);
                r8 = compare.r8;
                r9 = compare.r9;
                r11 = compare.r11;
                r12 = compare.r12;

                if (compare.r0 == 0) {
                    verified = true;
                    break;
                }
            }

            call_encryption_save_memSetFlags_8006E0E_save_writeAndVerifyEWRAMToSRAM_803F79E(A_timer_2000000, SAVE_BUFFER_SIZE);
            if (!verified)
                break;

            u32 savedChecksum =
                LD32(LD32(A_eToolkit + oToolkit_S2001c04_Ptr) + S2001C04_CHECKSUM);
            if (call_s2001c04_ComputeChecksumOfEwramRegion_803F894().r0 == savedChecksum) {
                call_SetEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(SAVE_FAILED_FLAG_LO, SAVE_FAILED_FLAG_HI);
                return 0;
            }
        }
    }

    call_ClearEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(SAVE_FAILED_FLAG_LO, SAVE_FAILED_FLAG_HI);
    return 1;
}

/* save_writeAndVerifyEWRAMToSRAM_803F79E() -> r0; r1-r7 preserved. Keeps the stored position. */
Next save_writeAndVerifyEWRAMToSRAM_803F79E(void) {
    u32 r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    R0 = write_and_verify_save(1, R8, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    R1 = r1, R2 = r2, R3 = r3;
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    RETURN_TO_CALLER();
}

/* Shared entry: r4 = keep-stored-position flag, {r1-r7,lr} already pushed by the jumper. */
Next loc_803F7A2(void) {
    R0 = write_and_verify_save(R4, R8, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 1 | 1u << 2 | 1u << 3 | 1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── toolkit_initAndVerifyWorkArea_0803F838 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_814D8F0_result_toolkit_initAndVerifyWorkArea_0803F838;
/* register form: generated wrapper: sub_814D8F0 has no typed C interface yet */
static inline call_sub_814D8F0_result_toolkit_initAndVerifyWorkArea_0803F838 call_sub_814D8F0_toolkit_initAndVerifyWorkArea_0803F838(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_814D8F0);
    return (call_sub_814D8F0_result_toolkit_initAndVerifyWorkArea_0803F838){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void xor_buffer_with_key(u32 base, u32 size);
/* generated wrapper: encryption_save_memSetFlags_8006E0E calls its typed function xor_buffer_with_key directly (C values, no guest registers) */
static inline void call_encryption_save_memSetFlags_8006E0E(u32 base, u32 size) {
    xor_buffer_with_key(base, size);
}

/* register form: generated wrapper: SetExtraToolkitPointers has no typed C interface yet */
static inline void call_SetExtraToolkitPointers(void) {
    GUEST_CALL(SetExtraToolkitPointers);
}

u32 verify_ewram_work_area_checksum(Toolkit *toolkit_addr);
/* generated wrapper: verifyEwramWorkAreaChecksum_803F8C4 calls its typed function verify_ewram_work_area_checksum directly (C values, no guest registers) */
static inline bool call_verifyEwramWorkAreaChecksum_803F8C4(void) {
    u32 result = verify_ewram_work_area_checksum(G(Toolkit, A_eToolkit));
    return result == 0;
}

u32 info_text_timestamp_mismatch(Toolkit *toolkit_addr);
/* generated wrapper: infoText_IsTimestampUnchanged_803F8F4 calls its typed function info_text_timestamp_mismatch directly (C values, no guest registers) */
static inline bool call_infoText_IsTimestampUnchanged_803F8F4(void) {
    u32 result = info_text_timestamp_mismatch(G(Toolkit, A_eToolkit));
    return result == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

void seed_primary_rng(void);
/* generated wrapper: SeedRNG calls its typed function seed_primary_rng directly (C values, no guest registers) */
static inline void call_SeedRNG(void) {
    seed_primary_rng();
}

typedef struct { u32 r4; } call_RandomizeExtraToolkitPointers_result;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result call_RandomizeExtraToolkitPointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result){ R4 };
}

/* Restore the saved work area. Return TRUE if either verification fails. */
static bool init_and_verify_work_area(u32 arg7, u32 arg8, u32 arg9,
                                      u32 arg11, u32 arg12) {
    const u32 saveAddress = 0x0E000100;
    const u32 workArea = A_timer_2000000;
    const u32 workAreaSize = 0x6710;

    call_sub_814D8F0_toolkit_initAndVerifyWorkArea_0803F838(saveAddress, workArea, workAreaSize,
                     arg7, arg8, arg9, arg11, arg12);
    call_encryption_save_memSetFlags_8006E0E(workArea, workAreaSize);
    call_SetExtraToolkitPointers();

    bool valid = call_verifyEwramWorkAreaChecksum_803F8C4() &&
                 call_infoText_IsTimestampUnchanged_803F8F4();

    if (valid) {
        call_SetEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(EVENT_1704 >> 8, EVENT_1704 & 0xFF);
    } else {
        /* Reset the RNG when the saved work area cannot be trusted. */
        call_ClearEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(EVENT_1704 >> 8, EVENT_1704 & 0xFF);
        call_SeedRNG();
    }

    call_RandomizeExtraToolkitPointers();
    return !valid;
}

Next toolkit_initAndVerifyWorkArea_0803F838(void) {
    u32 saved1 = R1, saved2 = R2, saved3 = R3, saved4 = R4;
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = init_and_verify_work_area(R7, R8, R9, R11, R12);
    R1 = saved1, R2 = saved2, R3 = saved3;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── s2001c04_ComputeChecksumOfEwramRegion_803F894 ── */
/* Checksum of the 0x6710 bytes at timer_2000000 (indices 0x670F down to 0, inclusive),
 * plus 0x18, stored into the toolkit's S2001c04 record at +0x68.
 * r4 is never changed by the original, so it is passed in and returned unchanged. */
typedef struct {
    u32 r0;   /* checksum, the value also stored at +0x68 */
    u32 r4;   /* unchanged */
} ChecksumResult;

static ChecksumResult s2001c04_checksum_ewram(Toolkit *toolkit_base, u32 r4_in) {
    ChecksumResult result;
    S2001c04 *toolkit = toolkit_base->S2001c04_Ptr;
    u32 sum = 0;

    /* Clear the running value before summing. */
    ST32((uintptr_t)toolkit + 0x68, 0);

    /* Sum every byte from the last index down to 0, inclusive. */
    for (u32 offset = 0x670F; ; offset--) {
        sum += LD8(A_timer_2000000 + offset);
        if (offset == 0)
            break;
    }

    sum += 0x18;
    ST32((uintptr_t)toolkit + 0x68, sum);

    result.r0 = sum;
    result.r4 = r4_in;
    return result;
}

/* s2001c04_ComputeChecksumOfEwramRegion_803F894: r10 = toolkit base, returns r0 = checksum, r4 unchanged */
Next s2001c04_ComputeChecksumOfEwramRegion_803F894(void) {
    ChecksumResult res = s2001c04_checksum_ewram(G(Toolkit, R10), R4);
    R0 = res.r0;
    R4 = res.r4;
    RETURN_TO_CALLER();
}

/* ── info_copyTimestampToWorkArea_803F8B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 remaining_count;   /* count left over after the copy */
    u32 last_value;        /* value left behind after the copy */
} call_CopyBytes_result_info_copyTimestampToWorkArea_803F8B2;
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_info_copyTimestampToWorkArea_803F8B2(u32 src, u32 dst, u32 count) {
    copy_bytes_backward(G(u8, src), G(u8, dst), count);
}

/* Copy the 20-byte timestamp text into the toolkit's work area.
 * The destination is the S2001c04 buffer plus the timestamp slot position.
 * bn6f has no member for the S2001c04 field at this position, so the
 * destination is computed from the struct pointer as an address. */
#define TIMESTAMP_BUFFER_POS  0x6C   /* position of the timestamp slot inside S2001c04 */
#define TIMESTAMP_BYTES       0x14   /* length of the timestamp text */

static void copy_timestamp_to_work_area(void) {
    u32 work_area = (u32)eToolkit.S2001c04_Ptr + TIMESTAMP_BUFFER_POS;
    call_CopyBytes_info_copyTimestampToWorkArea_803F8B2(A_EXE6_InfoText_timestamp, work_area, TIMESTAMP_BYTES);
}

/* info_copyTimestampToWorkArea_803F8B2 -> nothing; the toolkit is the global eToolkit */
Next info_copyTimestampToWorkArea_803F8B2(void) {
    copy_timestamp_to_work_area();
    RETURN_TO_CALLER();
}

/* ── verifyEwramWorkAreaChecksum_803F8C4 ── */
/* Checksum the EWRAM work area: clear the stored checksum in the toolkit, sum the
 * bytes of the work area (timer_2000000, offsets 0x670F down to 0) plus 0x18, and
 * compare with the value the toolkit held before the clear.
 * Returns 0 if they match, else 1. */
u32 verify_ewram_work_area_checksum(Toolkit *toolkit) {
    S2001c04 *state = toolkit->S2001c04_Ptr;
    u32 stored_checksum = LD32((uintptr_t)state + 0x68);
    u32 sum = 0;

    ST32((uintptr_t)state + 0x68, 0);

    for (s32 offset = 0x670F; offset >= 0; offset--)
        sum += LD8(A_timer_2000000 + offset);

    sum += 0x18;
    return (sum == stored_checksum) ? 0 : 1;
}

/* verifyEwramWorkAreaChecksum_803F8C4(r10 = toolkit) -> nz (r0 = 0 on match, else 1) */
Next verifyEwramWorkAreaChecksum_803F8C4(void) {
    R0 = verify_ewram_work_area_checksum(G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── infoText_IsTimestampUnchanged_803F8F4 ── */
/* Timestamp block: 20 bytes at toolkit->S2001c04 + 0x6C, compared against
 * EXE6_InfoText_timestamp from the last byte (index 0x13) down to index 0. */
#define INFO_TEXT_TIMESTAMP_LAST_INDEX 0x13
#define INFO_TEXT_TIMESTAMP_OFFSET     0x6C

/* Returns 1 as soon as a byte differs, or 0 if every byte matches. */
u32 info_text_timestamp_mismatch(Toolkit *toolkit) {
    u32 block = (uintptr_t)toolkit->S2001c04_Ptr + INFO_TEXT_TIMESTAMP_OFFSET;
    const u8 *expected = EXE6_InfoText_timestamp;

    for (s32 i = INFO_TEXT_TIMESTAMP_LAST_INDEX; i >= 0; i--) {
        if (LD8(block + i) != expected[i])
            return 1;
    }
    return 0;
}

/* infoText_IsTimestampUnchanged_803F8F4(r10 = toolkit) -> r0; sets N/Z from r0.
 * Z is set when the timestamp is unchanged (result 0). */
Next infoText_IsTimestampUnchanged_803F8F4(void) {
    R0 = info_text_timestamp_mismatch(G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── save_validateInfoBlockFromSram_803FA42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_814D8F0_result;
/* register form: generated wrapper: sub_814D8F0 has no typed C interface yet */
static inline call_sub_814D8F0_result call_sub_814D8F0(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_814D8F0);
    return (call_sub_814D8F0_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_803FA42(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_sub_803FA42(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

void init_state_block(void);
/* generated wrapper: initStateBlock_803C352 calls its typed function init_state_block directly (C values, no guest registers) */
static inline void call_initStateBlock_803C352(void) {
    init_state_block();
}

#define SRAM_SAVE_INFO      0x0E007E80  /* SRAM source of the save info block */
#define SAVE_INFO_SIZE      0x78
#define SAVE_INFO_CHECKSUM  A_dword_2006744  /* checksum word inside the RAM copy */
#define SAVE_INFO_TIMESTAMP A_byte_2006750   /* timestamp inside the RAM copy */
#define TIMESTAMP_LENGTH    0x14

/* True if the loaded block carries this game's InfoText timestamp. */
static bool save_info_timestamp_matches(void) {
    for (u32 i = 0; i < TIMESTAMP_LENGTH; i++) {
        if (EXE6_InfoText_timestamp[i] != LD8(SAVE_INFO_TIMESTAMP + i))
            return false;
    }
    return true;
}

/* True if the byte sum of the loaded block equals its stored checksum.
 * The checksum word is zeroed first (and left zeroed), so it is not part of the sum. */
static bool save_info_checksum_matches(void) {
    u32 expected = LD32(SAVE_INFO_CHECKSUM);
    ST32(SAVE_INFO_CHECKSUM, 0);

    u32 sum = 0;
    for (s32 i = SAVE_INFO_SIZE - 1; i >= 0; i--)
        sum += dword_2006740.unk_00_u8[i];
    return sum == expected;
}

/* Read the save info block from SRAM and validate it, recording the result in
 * event flag 0x1737. Returns 0 if valid; otherwise resets the state block and returns 1.
 * r7-r12 are only handed through to the SRAM read. */
static u32 load_and_check_save_info(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_sub_814D8F0(SRAM_SAVE_INFO, A_dword_2006740, SAVE_INFO_SIZE, r7, r8, r9, r11, r12);

    if (save_info_timestamp_matches() && save_info_checksum_matches()) {
        call_SetEventFlagFromImmediate_sub_803FA42(0x17, 0x37);   /* EVENT_1737 */
        return 0;
    }

    call_ClearEventFlagFromImmediate_sub_803FA42(0x17, 0x37);     /* EVENT_1737 */
    call_initStateBlock_803C352();
    return 1;
}

/* save_validateInfoBlockFromSram_803FA42() -> r0 = 0 if the save info is valid, 1 if not; r1-r7 are preserved */
Next save_validateInfoBlockFromSram_803FA42(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3, saved_r7 = R7;
    R0 = load_and_check_save_info(R7, R8, R9, R11, R12);
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── save_BackupToGamePakWithRetry_803FAB4 ── */
/* save_BackupToGamePakWithRetry_803FAB4: back up the current save block to the game pak, retrying up
 * to three times.  Each attempt refills the RNG seed buffer, copies the
 * 0x80-byte block at eSaveWorkBuffer to the game pak (0xE007F80) and verifies
 * the copy.  Returns r0 = 1 if at least one attempt verified OK, r0 = 0 if
 * all three failed. */
Next save_BackupToGamePakWithRetry_803FAB4(void) {
    const u32 entryR4 = R4;
    const u32 entryR6 = R6;
    const u32 entryR7 = R7;
    u32 failures = 0;
    u32 lastR3 = 0;

    for (u32 attempt = 0; attempt < 3; attempt++) {
        /* Refresh the entropy pool the save seed is drawn from. */
        R4 = entryR4;
        R6 = failures;
        R7 = attempt;
        GUEST_CALL(rng_FillSeedBuffer_803FAEE);

        /* Copy the 0x80-byte save block into the game pak backup area. */
        R0 = A_eSaveWorkBuffer;
        R1 = 0xE007F80;
        R2 = 0x80;
        GUEST_CALL(libSave_CopyToGamePak);
        lastR3 = R3;

        /* Verify the copy; a zero result marks the attempt as failed. */
        R0 = A_eSaveWorkBuffer;
        R1 = 0xE007F80;
        R2 = 0x80;
        R7 = attempt;
        GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
        R7 = attempt; /* save_runCompareRoutineFromStack_814D9C4 may clobber r7 */
        if (R0 == 0)
            failures++;
    }

    /* Restore the caller's registers and leave the loop's last state in
     * r2/r3, as the original's pops do. */
    R6 = entryR6;
    R7 = entryR7;
    R2 = 0x80;
    R3 = lastR3;

    if (failures < 3) {
        R0 = 1;
        SET_FLAGS_NZ(R0);
    } else {
        R0 = 0;
        SET_FLAGS_NZ(R0);
    }
    RETURN_TO_CALLER();
}

/* ── rng_FillSeedBuffer_803FAEE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

#define SEED_BUFFER_SIZE 0x80

/* Fill the first 0x80 bytes of the save work buffer with random words.
 * The caller's value is handed back unchanged: the original saves and restores it,
 * while GetRNG also reports that value as one of its results. */
static u32 fill_seed_buffer(u32 caller_value) {
    for (s32 offset = 0; offset < SEED_BUFFER_SIZE; offset += sizeof(u32)) {
        u32 random = call_GetRNG();
        eSaveWorkBuffer[offset / sizeof(*eSaveWorkBuffer)] = random;
    }
    return caller_value;
}

/* rng_FillSeedBuffer_803FAEE() -> r7 (unchanged) */
Next rng_FillSeedBuffer_803FAEE(void) {
    R7 = fill_seed_buffer(R7);
    RETURN_TO_CALLER();
}

/* ── save_CommitWorkBufferToGamePak_803FB04 ── */
/* Size of the save work buffer, and the Game Pak save area it is copied to. */
#define SAVE_WORK_BUFFER_BYTES 0x80
#define GAMEPAK_SAVE_AREA_ADDR 0x0E007F80

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_to_gamepak(u32 src, u32 dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak(u32 src, u32 dst, u32 count) {
    copy_to_gamepak(src, dst, count);
}

/* Stores the work-buffer pointer in eSaveWorkBuffer, then copies the work
 * buffer to the Game Pak save area. */
static void commit_work_buffer_to_game_pak(u32 buffer_ptr) {
    eSaveWorkBuffer[0] = buffer_ptr;
    call_libSave_CopyToGamePak(A_eSaveWorkBuffer, GAMEPAK_SAVE_AREA_ADDR, SAVE_WORK_BUFFER_BYTES);
}

/* Takes the buffer pointer from the caller. The copy call leaves the argument
 * registers changed, so the adapter restores the entry values afterwards. */
Next save_CommitWorkBufferToGamePak_803FB04(void) {
    u32 buffer_ptr = R0, arg1 = R1, arg2 = R2, arg3 = R3;
    commit_work_buffer_to_game_pak(buffer_ptr);
    R0 = buffer_ptr;
    R1 = arg1;
    R2 = arg2;
    R3 = arg3;
    RETURN_TO_CALLER();
}

/* ── battle_resetS200F348StateAndDispatch_803FB28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool c, v; } call_ZeroFillByWord_result_sub_803FB28;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_sub_803FB28 call_ZeroFillByWord_sub_803FB28(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_sub_803FB28){ R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the 8-byte state buffer at eS200F348, then set the main jumptable
 * index to 0x14 so the game dispatches to cb_dispatchS200F348State_803FB3C.
 * `toolkit` is the toolkit pointer the caller passed in r10. */
static void trigger_s200f348_state(Toolkit *toolkit) {
    call_ZeroFillByWord_sub_803FB28(A_eS200F348, 8);
    u32 jumptable_index_ptr = toolkit->MainJumptableIndexPtr;
    ST8(jumptable_index_ptr, 0x14);
}

/* battle_resetS200F348StateAndDispatch_803FB28: no register results. The caller's r10 is the toolkit pointer. */
Next battle_resetS200F348StateAndDispatch_803FB28(void) {
    trigger_s200f348_state(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── cb_dispatchS200F348State_803FB3C ── */
/* cb_dispatchS200F348State_803FB3C: Dispatch the S200F348 game-state callback.
 * Reads the state index from the first byte of eS200F348, jumps to the
 * matching handler (index 0 = init, 4 = playGameOver, 8 = update), then
 * runs the common post-handler renderInfo_applyScrollDelta_803FC14.  r4-r7 are preserved (the
 * original uses push/pop). */

/* register form: calls scene_gameOverSetup_803FB64 outside this file, which has no typed C interface yet */
static void call_state_init(u32 self) {
    R5 = self;
    GUEST_CALL(scene_gameOverSetup_803FB64);
}

/* register form: calls playGameOver_803FB9C outside this file, which has no typed C interface yet */
static void call_play_game_over(u32 self) {
    R5 = self;
    GUEST_CALL(playGameOver_803FB9C);
}

/* register form: calls maybeResetStartScreen_803FBC2 outside this file, which has no typed C interface yet */
static void call_state_update(u32 self) {
    R5 = self;
    GUEST_CALL(maybeResetStartScreen_803FBC2);
}

/* register form: calls renderInfo_applyScrollDelta_803FC14 outside this file, which has no typed C interface yet */
static void call_post_dispatch(void) {
    GUEST_CALL(renderInfo_applyScrollDelta_803FC14);
}

/* register form: GUEST_CALL callees modify preserved registers as side effects;
 * the original's push {r4-r7} / pop {r4-r7} guarantees restoration, which plain
 * C cannot express without reading/writing the register file directly. */
static void dispatch_s200f348(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    u32 self = A_eS200F348;
    u8 index = LD8(self + oS200F348_Index_00);

    switch (index) {
    case 0: call_state_init(self);       break;
    case 4: call_play_game_over(self);   break;
    case 8: call_state_update(self);     break;
    default:                             break;
    }

    call_post_dispatch();

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

Next cb_dispatchS200F348State_803FB3C(void) {
    dispatch_s200f348();
    RETURN_TO_CALLER();
}

/* ── scene_gameOverSetup_803FB64 ── */
/* Constants for the game-over sequence. */
enum {
    GAME_OVER_PALETTE_SLOT = 0xF,      /* overlay palette slot used by the game-over screen */
    GAME_OVER_LCD_CONTROL = 0x1F40,    /* DISPCNT: BG0-3 and OBJ enabled, 1D object mapping */
    GAME_OVER_FADE_SPEED_scene_gameOverSetup_803FB64 = 8,          /* fade-to-black step per frame */
    GAME_OVER_FADE_TARGET = 0x20,      /* fade target level */
    GAME_OVER_SCENE_INDEX = 4,         /* scene state index for "game over" */
    GAME_OVER_COUNTDOWN_FRAMES = 0xB4, /* 180 frames, about 3 seconds */
};

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void call_show_chatbox(u32 context, u32 self) {
    R1 = context;
    R5 = self;
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls toolkit_applyOverlayPalette_80015FC outside this file, which has no typed C interface yet */
static void call_set_display_mode(u32 mode) {
    R0 = mode;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
}

/* register form: calls copyTileData_803FC64 outside this file, which has no typed C interface yet */
static void call_copy_tile_data(void) {
    GUEST_CALL(copyTileData_803FC64);
}

/* register form: calls SetRenderInfoLCDControl outside this file, which has no typed C interface yet */
static void call_set_lcd_mode(u16 control) {
    R0 = control;
    GUEST_CALL(SetRenderInfoLCDControl);
}

/* register form: calls renderInfo_8001788 outside this file, which has no typed C interface yet */
static void call_render_info_a(void) {
    GUEST_CALL(renderInfo_8001788);
}

/* register form: calls renderInfo_80017A0 outside this file, which has no typed C interface yet */
static void call_render_info_b(void) {
    GUEST_CALL(renderInfo_80017A0);
}

/* register form: calls req_runShutdownDecompJob outside this file, which has no typed C interface yet */
static void call_scene_teardown(u32 self) {
    R5 = self;
    GUEST_CALL(req_runShutdownDecompJob);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void call_screen_fade(u32 speed, u32 target) {
    R0 = speed;
    R1 = target;
    GUEST_CALL(SetScreenFade);
}

/* Trigger the game-over sequence: show the chatbox, reset rendering, fade to black,
 * then mark the scene as game-over and start the countdown timer.
 * self_addr is the scene's guest address, passed on to the wrappers that take it.
 * Returns the countdown value. */
static u32 game_over_setup(S200F348 *self, u32 self_addr, u32 chatbox_context) {
    call_show_chatbox(chatbox_context, self_addr);
    call_set_display_mode(GAME_OVER_PALETTE_SLOT);
    call_copy_tile_data();
    call_set_lcd_mode(GAME_OVER_LCD_CONTROL);
    call_render_info_a();
    call_render_info_b();
    call_scene_teardown(self_addr);
    call_screen_fade(GAME_OVER_FADE_SPEED_scene_gameOverSetup_803FB64, GAME_OVER_FADE_TARGET);

    /* Mark this scene as "game over" */
    self->Index_00 = GAME_OVER_SCENE_INDEX;
    /* Start the post-game-over countdown */
    self->DownCounter = GAME_OVER_COUNTDOWN_FRAMES;

    return GAME_OVER_COUNTDOWN_FRAMES;
}

/* scene_gameOverSetup_803FB64(self: r5, context: r1) -> r0 = countdown frames */
Next scene_gameOverSetup_803FB64(void) {
    R0 = game_over_setup(G(S200F348, R5), R5, R1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── playGameOver_803FB9C ── */
/*
 * playGameOver_803FB9C: per-frame update of the game-over sequence state.
 * Each call decrements the state's DownCounter:
 *   - when it reaches 0, start the screen fade and switch the state's Index
 *     to the next cutscene step;
 *   - when it reaches GAME_OVER_JINGLE_COUNTDOWN, play the game-over jingle.
 * Registers the adapter does not write pass through untouched.
 */

enum {
    GAME_OVER_FADE_ID = 0xC,             /* fade slot id for the game-over fade */
    GAME_OVER_FADE_SPEED = 8,            /* fade speed for the game-over fade */
    GAME_OVER_NEXT_STATE = 8,            /* sequence Index of the next cutscene step */
    GAME_OVER_JINGLE_COUNTDOWN = 0xAF,   /* DownCounter value at which the jingle starts */
};

/* Values handed back to the adapter. */
typedef struct {
    u32 result;    /* state index on expiry, song id at the jingle, else the counter */
    u32 aux_value; /* fade leftover on expiry, else the jingle countdown value */
    u32 counter;   /* decremented DownCounter; sets the flags on the countdown path */
} PlayGameOverResult;

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static u32 set_screen_fade_playGameOver_803FB9C(u32 mode, u32 speed) {
    R0 = mode;
    R1 = speed;
    GUEST_CALL(SetScreenFade);
    return R1; /* SetScreenFade may clobber r1, and the original leaves its r1 behind */
}

/* register form: calls PlayMusic outside this file, which has no typed C interface yet */
void play_music(u32 song) {
    R0 = song;
    GUEST_CALL(PlayMusic); /* PlayMusic preserves r0/r1, so r0 keeps the song id */
}

static PlayGameOverResult play_game_over(S200F348 *self) {
    PlayGameOverResult out;

    u32 counter = self->DownCounter - 1;
    self->DownCounter = counter;
    out.counter = counter;

    if (counter == 0) {
        /* Counter expired: fade the screen out, then advance to the next state. */
        u32 fade_leftover = set_screen_fade_playGameOver_803FB9C(GAME_OVER_FADE_ID,
                                                                 GAME_OVER_FADE_SPEED);
        self->Index_00 = GAME_OVER_NEXT_STATE;
        out.result = GAME_OVER_NEXT_STATE;
        out.aux_value = fade_leftover;
    } else if (counter == GAME_OVER_JINGLE_COUNTDOWN) {
        /* Point in the countdown where the game-over jingle starts. */
        play_music(SONG_GAME_OVER);
        out.result = SONG_GAME_OVER;
        out.aux_value = GAME_OVER_JINGLE_COUNTDOWN;
    } else {
        out.result = counter;
        out.aux_value = GAME_OVER_JINGLE_COUNTDOWN;
    }
    return out;
}

Next playGameOver_803FB9C(void) {
    PlayGameOverResult out = play_game_over(G(S200F348, R5));
    R0 = out.result;
    R1 = out.aux_value;
    SET_FLAGS_CMP(out.counter, GAME_OVER_JINGLE_COUNTDOWN); /* last flag write on the countdown path */
    RETURN_TO_CALLER();
}

/* ── maybeResetStartScreen_803FBC2 ── */
/* Start-screen LCD control value, written to the render info by the reset. */
enum { START_SCREEN_LCD_CONTROL = 0x40 };

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
bool screen_fade_active(void) {
    GUEST_CALL(IsScreenFadeActive);
    return ZERO_FLAG();          /* IsScreenFadeActive: Z set if a screen fade is active */
}

/* register form: calls sub_8006910 outside this file, which has no typed C interface yet */
void call_sub_8006910(void) {
    GUEST_CALL(sub_8006910);
}

/* register form: calls startScreen_init_802F530 outside this file, which has no typed C interface yet */
static void call_startScreen_init(void) {
    GUEST_CALL(startScreen_init_802F530);
}

/* register form: calls clear_e200AD04 outside this file, which has no typed C interface yet */
void call_clear_e200AD04(void) {
    GUEST_CALL(clear_e200AD04);
}

/* register form: calls init_eStartScreenAnimationControl200B1A0_2 outside this file, which has no typed C interface yet */
static void call_init_startScreenAnimationControl(void) {
    GUEST_CALL(init_eStartScreenAnimationControl200B1A0_2);
}

/* register form: calls SetRenderInfoLCDControl outside this file, which has no typed C interface yet */
void set_render_info_lcd_control(u16 val) {
    R0 = val;
    GUEST_CALL(SetRenderInfoLCDControl);
}

/* If a screen fade is in progress, do nothing. Otherwise run the start-screen reset
 * sequence (subsystem reinit, clear start-screen control, init animation control)
 * and set the LCD control to START_SCREEN_LCD_CONTROL. */
static void maybe_reset_start_screen(void) {
    if (screen_fade_active())
        return;
    call_sub_8006910();
    call_startScreen_init();
    call_clear_e200AD04();
    call_init_startScreenAnimationControl();
    set_render_info_lcd_control(START_SCREEN_LCD_CONTROL);
}

/* maybeResetStartScreen_803FBC2: THUMB, 0803FBC2 */
Next maybeResetStartScreen_803FBC2(void) {
    maybe_reset_start_screen();
    RETURN_TO_CALLER();
}

/* ── req_runShutdownDecompJob ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_req_enqueueTask_result;
/* register form: generated wrapper: req_enqueueTask has no typed C interface yet */
static inline call_req_enqueueTask_result call_req_enqueueTask(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(req_enqueueTask);
    return (call_req_enqueueTask_result){ R4, R5, R6, R7 };
}

/* Start the shutdown decompression job: enqueue the BG1X offset task, then zero the
 * decompression buffer (0x140 bytes, word by word). Callee-left r4-r7 are kept as the
 * wrapper leaves them. */
#define DECOMP_BUFFER_CLEAR_BYTES 0x140u

static void run_shutdown_decomp_job(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7) {
    /* Queue the task: buffer, BG1X_Offset, mode 1, flags 0xA2400000 */
    call_req_enqueueTask(A_eDecompBuffer2013A00, A_BG1X_Offset, 1, 0xA2400000,
                         entry_r4, entry_r5, entry_r6, entry_r7);

    /* Zero every word of the decompression buffer */
    u32 buffer = A_eDecompBuffer2013A00;
    for (u32 offset = 0; offset < DECOMP_BUFFER_CLEAR_BYTES; offset += 4)
        ST32(buffer + offset, 0);
}

/* req_runShutdownDecompJob: inputs r4 r5 r6 r7 lr, outputs r5 */
Next req_runShutdownDecompJob(void) {
    run_shutdown_decomp_job(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── renderInfo_applyScrollDelta_803FC14 ── */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmp_a, cmp_b;
} Sub803FC14Out;

/* renderInfo_applyScrollDelta_803FC14: refresh the OAM attribute buffer for one frame.
 *
 * Decrements the toolkit's render-info vertical offset (at offset 0x10)
 * by 4 and stores it back, then writes that offset into the decomp
 * buffer at eDecompBuffer2013A00: first four halfwords, then loads
 * the next halfword, subtracts a per-cell delta from byte_803FC50,
 * and writes that into the next eight halfwords, repeating. Exits
 * when either the 0x140-byte buffer is full (bge) or 0x14 cells have
 * been processed (ble). The output register values and the operands
 * of the final comparison (for flag setup) are returned. */
static Sub803FC14Out apply_vram_offset(Toolkit *toolkit_ptr, u32 r1_in) {
    Sub803FC14Out out;
    RenderInfo *render_info_ptr = toolkit_ptr->RenderInfoPtr;
    u32 decomp = A_eDecompBuffer2013A00;
    u32 end = 0x140;
    u32 offset = render_info_ptr->BGScrollXOffset - 4;
    u32 r1_val = r1_in;
    u32 inner = 4;
    u32 pos = 0;
    u32 cell = 0;

    /* Save the new vertical offset back into the toolkit. */
    render_info_ptr->BGScrollXOffset = offset;
    out.r2 = 0x140;
    out.r3 = decomp;

    for (;;) {
        /* Inner loop: store `offset` into `inner` consecutive halfwords,
         * then either loop back (bgt) or fall through to the outer step. */
        do {
            ST16(decomp + pos, offset);
            pos += 2;
            if (pos >= end) {
                /* Buffer full: exit via bge on `cmp pos, 0x140`. */
                out.r0 = offset;
                out.r1 = r1_val;
                out.cmp_a = pos;
                out.cmp_b = end;
                return out;
            }
            inner--;
        } while (inner != 0);

        /* Outer step: load the next halfword, subtract this row's delta
         * from byte_803FC50, then prepare to write it into the next 8
         * cells. The ble on `cmp cell+1, 0x14` decides whether to loop. */
        offset = LD16(decomp + pos) - (u32)byte_803FC50[cell];
        r1_val = byte_803FC50[cell];
        inner = 8;
        cell++;
        out.r0 = offset;
        out.r1 = r1_val;
        out.cmp_a = cell;
        out.cmp_b = 0x14;
        if ((s32)cell > 0x14) {
            /* 0x14 cells processed: exit via ble failure. */
            return out;
        }
    }
}

Next renderInfo_applyScrollDelta_803FC14(void) {
    Sub803FC14Out out = apply_vram_offset(G(Toolkit, R10), R1);

    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_CMP(out.cmp_a, out.cmp_b);
    RETURN_TO_CALLER();
}

/* ── copyTileData_803FC64 ── */
/* register form: calls resetAllGraphicsState_8005F40 outside this file, which has no typed C interface yet */
void reset_all_graphics_state(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
}

/* register form: calls runSetupStepAndClearWorkArea_8005F6C outside this file, which has no typed C interface yet */
void run_setup_step_and_clear_work_area(void) {
    GUEST_CALL(runSetupStepAndClearWorkArea_8005F6C);
}

/* register form: calls sprite_initBattleFadeGfxState_80027C4 outside this file, which has no typed C interface yet */
static void call_sub_80027C4_copyTileData_803FC64(void) {
    GUEST_CALL(sprite_initBattleFadeGfxState_80027C4);
}

/* register form: calls decompAndCopyData outside this file, which has no typed C interface yet */
static void decomp_and_copy_data(const u32 *init_refs) {
    R0 = (u32)init_refs;
    GUEST_CALL(decompAndCopyData);
}

/* register form: calls ZeroFillGFX30025c0 outside this file, which has no typed C interface yet */
static void zero_fill_gfx(void) {
    GUEST_CALL(ZeroFillGFX30025c0);
}

/* register form: CopyBackgroundTiles takes i_size in r5, but the caller keeps
 * r5 alive across the call by pushing/popping it around the bl; a guest
 * register save/restore around an untyped call cannot be expressed as typed C,
 * so this helper saves r5, sets up the call, and restores r5 afterwards. */
static void copy_background_tiles_copyTileData_803FC64(u32 j, u32 i, u32 which_tile_block_32x32,
                                  const u16 *tile_ids, u32 j_size, u32 i_size) {
    u32 saved_r5 = R5;
    R0 = j;
    R1 = i;
    R2 = which_tile_block_32x32;
    R3 = (u32)tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
    R5 = saved_r5;
}

/* Destination tile blocks and sizes (in tiles) of the two background maps. */
enum {
    FIRST_MAP_TILE_BLOCK = 1,
    SECOND_MAP_TILE_BLOCK = 2,
    FIRST_MAP_WIDTH_TILES = 32,
    SECOND_MAP_WIDTH_TILES = 30,
    MAP_HEIGHT_TILES = 20
};

/* One-time graphics setup: restore default graphics state, decompress the
 * shared font/palette data listed in the init table, clear the tile GFX
 * area, then blit the two background tile maps into their VRAM tile blocks. */
static void copy_tile_data(void) {
    reset_all_graphics_state();
    run_setup_step_and_clear_work_area();
    call_sub_80027C4_copyTileData_803FC64();

    decomp_and_copy_data((const u32 *)A_initRefs803FCA4);
    zero_fill_gfx();

    copy_background_tiles_copyTileData_803FC64(0, 0, FIRST_MAP_TILE_BLOCK,
                                               (const u16 *)A_eTileIds2018A04,
                                               FIRST_MAP_WIDTH_TILES, MAP_HEIGHT_TILES);
    copy_background_tiles_copyTileData_803FC64(0, 0, SECOND_MAP_TILE_BLOCK,
                                               (const u16 *)A_eTileIds2017A04,
                                               SECOND_MAP_WIDTH_TILES, MAP_HEIGHT_TILES);
}

/* Inputs r0/r1 and r2-r7/r10 are ignored. r5-r7 are preserved (the original
 * pushes/pops r5 and never touches r6/r7); r2-r4 and the flags are whatever
 * the last callee (CopyBackgroundTiles) leaves behind, which the GUEST_CALL
 * in copy_background_tiles_copyTileData_803FC64 reproduces exactly. */
Next copyTileData_803FC64(void) {
    copy_tile_data();
    RETURN_TO_CALLER();
}

/* ── clearChatboxAndEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 end_address; u32 transfer_control; u32 leftover; bool carry, overflow; } call_ZeroFillByWord_result_clearChatboxAndEvent;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_clearChatboxAndEvent call_ZeroFillByWord_clearChatboxAndEvent(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_clearChatboxAndEvent){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38(u32 mask) {
    clear_eflags_bits(mask);
}

/* Size in bytes of the chatbox buffer to zero (word-aligned). Stored as a literal in the original. */
#define CHATBOX_BUFFER_BYTES 0x230

/* Argument passed to chatbox_clear_eFlags2009F38 to clear the chatbox event. */
#define CHATBOX_CLEAR_EVENT_ID 0xC8

/* Zero the chatbox buffer of the toolkit, then clear the chatbox event. */
void clear_chatbox_and_event(void) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    call_ZeroFillByWord_clearChatboxAndEvent((uintptr_t)chatbox, CHATBOX_BUFFER_BYTES);
    call_chatbox_clear_eFlags2009F38(CHATBOX_CLEAR_EVENT_ID);
}

/* clearChatboxAndEvent(r10 = toolkit) -> nothing */
Next clearChatboxAndEvent(void) {
    clear_chatbox_and_event();
    RETURN_TO_CALLER();
}
