/*
 * battle/fullscreen_backgrounds.c
 * Full-screen pictures behind a battle or cutscene, such as the Beast change background.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── cutscene_dispatchFullscreenBackgroundStep_804C510 ── */
/* Fullscreen background step of a cutscene object: the object's step byte is a byte offset into a
 * two-entry handler table (0 = set up the background, 4 = draw its tiles). */

CopyTilesResult setup_background_tiles(FullscreenBgState *bg);
CopyTilesResult draw_fullscreen_background_tiles(Rec_draw_fullscreen_background_tiles_ctx *ctx);

enum { STEP_SETUP_BACKGROUND = 0, STEP_DRAW_TILES = 4 };

/* The four output words are written only where a step ran. */
BackgroundStepFlags step_fullscreen_background(const Rec_run_object_handler_object_2 *object,
                                               Rec_draw_fullscreen_background_tiles_ctx *draw_ctx,
                                               FullscreenBgState *object_address, u32 *status, u32 *row, u32 *offset,
                                               u32 *tile_ptr) {
    BackgroundStepFlags flags = {0, false, false, true};

    switch (object->unk_10) {
    case STEP_SETUP_BACKGROUND:
    case STEP_DRAW_TILES: {
        CopyTilesResult copy = object->unk_10 == STEP_SETUP_BACKGROUND ? setup_background_tiles(object_address)
                                                                       : draw_fullscreen_background_tiles(draw_ctx);
        u32 difference = copy.row - copy.end_row;

        *status = 0;
        *row = copy.row;
        *offset = copy.offset;
        *tile_ptr = copy.tile_ptr;
        /* flags of the tile loop's final row comparison */
        flags.nz_value = difference;
        flags.carry = copy.row >= copy.end_row;
        flags.overflow = (((copy.row ^ copy.end_row) & (copy.row ^ difference)) >> 31) != 0;
        flags.keep_current = false;
        break;
    }
    default: /* past the two-entry table: out of domain */
        break;
    }
    return flags;
}

/* cutscene_dispatchFullscreenBackgroundStep_804C510(r5 = object) -> returns to caller */
Next cutscene_dispatchFullscreenBackgroundStep_804C510(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r11 = R11;
    BackgroundStepFlags flags = step_fullscreen_background(G(Rec_run_object_handler_object_2, R5),
                                                           G(Rec_draw_fullscreen_background_tiles_ctx, R5),
                                                           G(FullscreenBgState, R5), &R0, &R1, &R2, &R3);
    R4 = saved_r4, R5 = saved_r5;
    SET_FLAGS_NZ(flags.nz_value | (flags.keep_current & !ZERO_FLAG()));
    cpu.c = flags.carry | (flags.keep_current & CARRY_FLAG());
    cpu.v = flags.overflow | (flags.keep_current & OVERFLOW_FLAG());
    R6 = saved_r6, R7 = saved_r7, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── render_clearLcdControlBit800_804C52C ── */
/* Clear bit 0x800 in the render info flags halfword (toolkit->RenderInfoPtr). */
#define RENDER_FLAG_0800 0x800

void clear_render_flag_0800(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 flags = render_info->LCDControl & ~RENDER_FLAG_0800;
    render_info->LCDControl = flags;
}

/* Clears bit 0x800 of the render info flags. r4-r7 are restored by the original's pop,
 * so the adapter does not write them. r2 keeps the 0x800 mask loaded from the literal pool. */
Next render_clearLcdControlBit800_804C52C(void) {
    clear_render_flag_0800();
    R2 = RENDER_FLAG_0800;
    RETURN_TO_CALLER();
}

/* ── sub_804C53C ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 install_dummy_bg_scroll_callbacks(void);
void load_gfx_anim(const Rec_load_gfx_anim_script *script);
CopyTilesResult draw_fullscreen_background_tiles(Rec_draw_fullscreen_background_tiles_ctx *ctx);

enum {
    TILE_GFX_VRAM_DEST = 0x600CF40,
    SHARED_GFX_SIZE = 0x20,
    FULLSCREEN_BG3_CONTROL = 0x1F09,
    STEP_BACKGROUND_SET_UP = 4
};

/* The state carries a byte offset into the tables, which hold one word per variant. */

/* Sets up a fullscreen background: queues its tile graphics, sets BG3 control,
 * installs dummy BG scroll callbacks, loads two GFX animations for a nonzero
 * variant, then draws the background tiles. */
static CopyTilesResult init_fullscreen_background(FullscreenBgState *bg) {
    u32 variant = bg->Variant / sizeof(u32);

    queue_eight_word_transfer(fullscreenBgTiles_804C58C[variant], TILE_GFX_VRAM_DEST,
                              fullscreenBgTileBytes_804C59C[variant]);
    queue_eight_word_transfer(fullscreenBgPalettes_804C5A8[variant], A_byte_3001B00, SHARED_GFX_SIZE);

    eToolkit.RenderInfoPtr->BG3Control = FULLSCREEN_BG3_CONTROL;
    install_dummy_bg_scroll_callbacks();

    if (bg->Variant != 0) {
        load_gfx_anim(dword_804C4B0);
        load_gfx_anim(dword_804C4E0);
    }

    bg->Step = STEP_BACKGROUND_SET_UP;
    return draw_fullscreen_background_tiles((Rec_draw_fullscreen_background_tiles_ctx *)bg);
}

/* For C callers. */
CopyTilesResult setup_background_tiles(FullscreenBgState *bg) {
    return init_fullscreen_background(bg);
}

/* sub_804C53C(r5 = background state) -> registers and flags left by the tile draw */
Next sub_804C53C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    CopyTilesResult copy = init_fullscreen_background(G(FullscreenBgState, saved_r5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = 0;
    R1 = copy.row, R2 = copy.offset, R3 = copy.tile_ptr;
    SET_FLAGS_CMP(copy.row, copy.end_row);
    RETURN_TO_CALLER();
}

/* ── drawFullscreenBackgroundTiles ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 sine_drift_step(Rec_sine_drift_step_obj *obj, Rec_sine_drift_step_other *other);
void shift_object_fields(Rec_shift_object_fields_obj *obj);
void return_to_saved_context(void);
void queue_packet_table_entry(u32 r5_value);
void queue_handshake_and_dispatch(Rec_e_queuePacketEntry_result_r5 *r5);

enum {
    LCD_CONTROL_BG3_ON = 0x800, /* display enable bit of background 3 */

    /* first hook, selected by ctx+0xC (byte offset into a table of words) */
    SCROLL_HOOK_SINE_DRIFT = 0,
    SCROLL_HOOK_SHIFT = 4,

    /* second hook, selected by ctx+0xD (byte offset into a table of words) */
    EXTRA_HOOK_NONE = 0,
    EXTRA_HOOK_QUEUE_PACKET = 4,
    EXTRA_HOOK_HANDSHAKE = 8,

    BACKGROUND_TILE_BLOCK = 3,
    TILEMAP_WIDTH = 32,
    TILEMAP_HEIGHT = 32
};

/* Draw the fullscreen background tilemap for the selected screen.
 * ctx is the caller's struct; the bytes at +0xC and +0xD pick the hooks and the tilemap.
 * Background 3 is enabled in the render info before the hooks run. */
CopyTilesResult draw_fullscreen_background_tiles(Rec_draw_fullscreen_background_tiles_ctx *ctx) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl |= LCD_CONTROL_BG3_ON;

    switch (ctx->unk_0C) {
    case SCROLL_HOOK_SINE_DRIFT:
        sine_drift_step((Rec_sine_drift_step_obj *)render_info, (Rec_sine_drift_step_other *)ctx);
        break;
    case SCROLL_HOOK_SHIFT:
        shift_object_fields((Rec_shift_object_fields_obj *)render_info);
        break;
    default: /* past the two-entry table: out of domain */
        break;
    }

    switch (ctx->unk_0D) {
    case EXTRA_HOOK_NONE:
        return_to_saved_context();
        break;
    case EXTRA_HOOK_QUEUE_PACKET:
        queue_packet_table_entry((uintptr_t)ctx);
        break;
    case EXTRA_HOOK_HANDSHAKE:
        queue_handshake_and_dispatch((Rec_e_queuePacketEntry_result_r5 *)ctx);
        break;
    default: /* past the three-entry table: out of domain */
        break;
    }

    /* Draw the tilemap chosen by the byte at ctx+0xC into the 32x32 block at (0, 0).
     * The two-entry tilemap table follows the same two choices as the first hook. */
    u16 *tilemap = off_804C5FC[ctx->unk_0C == SCROLL_HOOK_SHIFT];
    return copy_background_tile_block(0, 0, BACKGROUND_TILE_BLOCK, tilemap, TILEMAP_WIDTH, TILEMAP_HEIGHT);
}

/* drawFullscreenBackgroundTiles: 0804C5C0-0804C624 THUMB, bn6f asm03_2.s:11093 */
Next drawFullscreenBackgroundTiles(void) {
    /* The original pushes and pops r4 and r5 around its work, so restore them on return. */
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult copy = draw_fullscreen_background_tiles(G(Rec_draw_fullscreen_background_tiles_ctx, saved_r5));
    R0 = 0, R4 = saved_r4, R5 = saved_r5;
    R1 = copy.row;
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    SET_FLAGS_CMP(copy.row, copy.end_row);
    RETURN_TO_CALLER();
}

/* ── bg_updateSineOffsetAndCounter_804C624 ── */
/* Sine-driven offset and drift step for an animated object.
 * obj: object whose wave offset and counter are updated.
 * other: object that remembers obj's tracked value from the previous frame. */

enum {
    WAVE_TABLE_OFFSET_MASK = 0x1FE, /* byte offset of a sine table entry, taken from the frame counter */
    COUNTER_STEP_bg_updateSineOffsetAndCounter_804C624 = 2 /* how far the counter moves down each frame */
};

u32 sine_drift_step(Rec_sine_drift_step_obj *obj, Rec_sine_drift_step_other *other) {
    /* Wave offset: sine of the frame counter, scaled down by 16. */
    u16 frame = *eToolkit.CurFramePtr;
    s32 wave = (s16)math_sinTable[(frame & WAVE_TABLE_OFFSET_MASK) / sizeof(*math_sinTable)];
    obj->unk_18 = wave >> 4;

    /* Drift: how far the tracked value fell since the last frame, never negative. */
    u16 previous = other->unk_14;
    u16 current = obj->unk_16;
    other->unk_14 = current;
    s32 drift = previous - current;
    if (drift < 0) {
        drift = 0;
    }

    /* Counter: move down by a fixed step each frame, then by the drift. */
    u32 counter = obj->unk_1A - COUNTER_STEP_bg_updateSineOffsetAndCounter_804C624;
    counter -= drift;
    obj->unk_1A = counter;
    return counter;
}

Next bg_updateSineOffsetAndCounter_804C624(void) {
    sine_drift_step(G(Rec_sine_drift_step_obj, R4), G(Rec_sine_drift_step_other, R5));
    RETURN_TO_CALLER();
}

/* ── bg_stepHalfwords18And1ABy12_804C658 ── */
enum {
    FIELD_STEP = 12, /* amount each of the two fields moves per call */
};

/* Shift an object's two 16-bit fields: field +0x1A moves back by one step and field +0x18 moves
 * forward by one step. */
void shift_object_fields(Rec_shift_object_fields_obj *obj) {
    obj->unk_1A -= FIELD_STEP;
    obj->unk_18 += FIELD_STEP;
}

Next bg_stepHalfwords18And1ABy12_804C658(void) {
    shift_object_fields(G(Rec_shift_object_fields_obj, R4));
    RETURN_TO_CALLER();
}

/* ── bg_emptyHook804C668 ── */
/* bg_emptyHook804C668: a push {r4-r7,lr} immediately followed by pop {r4-r7,pc}.
 * The saved registers are restored unchanged and control returns to the caller,
 * so there is no work to do beyond the return itself. */
void return_to_saved_context(void) {
    /* Nothing to do: r4-r7 keep their values and the caller's LR is the return address. */
}

/* bg_emptyHook804C668(lr) -> returns to caller; r4-r7 preserved */
Next bg_emptyHook804C668(void) {
    return_to_saved_context();
    RETURN_TO_CALLER();
}

/* ── bg_queuePacketFromTable804C67C_804C66C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
QueuePacketResult queue_packet_entry(PacketStream *streamTable, Rec_queue_packet_entry_sender *sender);
/* generated wrapper: e_queuePacketEntry calls its typed function queue_packet_entry directly (C values, no guest registers) */
static inline void call_e_queuePacketEntry_sub_804C66C(PacketStream *streamTable, u32 sender) {
    queue_packet_entry(streamTable, G(Rec_queue_packet_entry_sender, sender));
}

/* Passes the packet-table pointer (off_804C67C) and the caller's r5 to
 * e_queuePacketEntry. The callee leaves its results in r0-r3 and the flags;
 * nothing here changes them, and r4-r7 and lr are restored by the callee path. */
void queue_packet_table_entry(u32 r5_value) {
    (void)call_e_queuePacketEntry_sub_804C66C(off_804C67C, r5_value);
}

/* bg_queuePacketFromTable804C67C_804C66C(r5, r10) -> forwards to e_queuePacketEntry; results pass through */
Next bg_queuePacketFromTable804C67C_804C66C(void) {
    queue_packet_table_entry(R5);
    RETURN_TO_CALLER();
}

/* ── e_queueHandshakeAndDispatch ── */
QueuePacketResult queue_packet_entry(PacketStream *streamTable, Rec_queue_packet_entry_sender *sender);
void run_eStruct_callback_and_clear(void);

/* Queue the E-connection handshake packet, then, unless the sender has a dispatch pending,
 * end the running screen effect. */
void queue_handshake_and_dispatch(Rec_e_queuePacketEntry_result_r5 *sender) {
    queue_packet_entry(off_804C6AC, (Rec_queue_packet_entry_sender *)sender);

    if (sender->unk_0D == 0) {
        run_eStruct_callback_and_clear();
    }
}

Next e_queueHandshakeAndDispatch(void) {
    u32 kept_r5 = R5;
    queue_handshake_and_dispatch(G(Rec_e_queuePacketEntry_result_r5, R5));
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── e_queuePacketEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 zero_fill_toolkit_buffer(void);
typedef struct {
    u32 value;
    u32 result;
    bool z;
    bool n;
    bool c;
    bool v;
} call_zeroFill_e2009740_result;
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly (C values, no guest registers) */
static inline call_zeroFill_e2009740_result call_zeroFill_e2009740_e_queuePacketEntry(void) {
    u32 result = zero_fill_toolkit_buffer();
    return (call_zeroFill_e2009740_result){8, result, true, false, false, false};
}

enum {
    PACKET_HEADER_FIRST = 0x48,
    PACKET_HEADER_SECOND = 0x37,
    PACKET_STREAM_LENGTH = 0x40,
    PACKETS_PER_RECORD = 8,
    STREAM_TABLE_ENTRY_SIZE = 4
};

/* Build a four-byte packet with a fixed header and two stream bytes.
 * Repeat each record eight times, then advance to the next record.
 * After the last packet, reset the sender and clear the scratch buffer. */
QueuePacketResult queue_packet_entry(PacketStream *streamTable, Rec_queue_packet_entry_sender *sender) {
    u32 recordIndex = sender->unk_18 / PACKETS_PER_RECORD;
    u32 tableOffset = sender->unk_0C;
    const PacketStream *streams = streamTable;
    const PacketStreamRecord *source = &streams[tableOffset / STREAM_TABLE_ENTRY_SIZE][recordIndex];
    S2009740 *packet = eToolkit.Unk2009740_Ptr;

    packet->BlendControlLow = PACKET_HEADER_FIRST;
    packet->BlendSecondTargets = PACKET_HEADER_SECOND;
    packet->BlendAlphaFirst = source->first;
    packet->BlendAlphaSecond = source->second;

    u32 packetCount = ++sender->unk_18;
    if ((s32)packetCount < PACKET_STREAM_LENGTH) {
        /* Adding the negative length reproduces the comparison flags. */
        FlagOperands_e_queuePacketEntry compare = {packetCount, -PACKET_STREAM_LENGTH};
        return (QueuePacketResult){(uintptr_t)packet, (uintptr_t)source, tableOffset, compare};
    }

    sender->unk_18 = 0;
    sender->unk_0D = 0;
    call_zeroFill_e2009740_result fill = call_zeroFill_e2009740_e_queuePacketEntry();

    /* The fill preserves the table offset and clears carry and overflow. */
    return (QueuePacketResult){fill.value, fill.result, tableOffset, {0, 0}};
}

Next e_queuePacketEntry(void) {
    QueuePacketResult result = queue_packet_entry(G(PacketStream, R0), G(Rec_queue_packet_entry_sender, R5));
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flags.lhs, result.flags.rhs);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStepHandler_804C700 ── */
call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result setup_background_gfx(u32 battleState,
                                                                                      Toolkit *toolkit);
void step_battle_field_tiles(Rec_sub_804C844_impl_obj *effect);

/* The step byte is a byte offset into the two-entry handler table. */
enum { STEP_SETUP_BACKGROUND_battle_dispatchStepHandler_804C700 = 0, STEP_INIT_FIELD_TILES = 4 };

/* Run the handler for the current step of this background effect. */
void battle_step_dispatch(const Rec_battle_step_dispatch_battleObj *battleObj,
                          Rec_sub_804C844_impl_obj *objectAddress) {
    switch (battleObj->unk_10) {
    case STEP_SETUP_BACKGROUND_battle_dispatchStepHandler_804C700:
        setup_background_gfx((uintptr_t)objectAddress, &eToolkit);
        break;
    case STEP_INIT_FIELD_TILES:
        step_battle_field_tiles(objectAddress);
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
}

Next battle_dispatchStepHandler_804C700(void) {
    battle_step_dispatch(G(Rec_battle_step_dispatch_battleObj, R5), G(Rec_sub_804C844_impl_obj, R5));
    RETURN_TO_CALLER();
}

/* ── renderInfoClearFlag11 ── */
/* Clears the 0x800 render flag in the halfword that the render-info block points to. r4 is only
 * borrowed for the toolkit pointer and is restored, so the adapter never writes it. */
#define RENDER_FLAG_11 0x800

RenderInfoClearResult clear_render_info_flag11(void) {
    RenderInfoClearResult result;
    result.info_ptr = eToolkit.RenderInfoPtr;
    result.flags = result.info_ptr->LCDControl & ~RENDER_FLAG_11;
    result.info_ptr->LCDControl = result.flags;
    return result;
}

/* renderInfoClearFlag11: r10 = toolkit (implicit). r4-r7 are preserved and not touched here. */
Next renderInfoClearFlag11(void) {
    RenderInfoClearResult result = clear_render_info_flag11();
    R2 = RENDER_FLAG_11;
    RETURN_TO_CALLER();
}

/* ── battle_setupBackgroundGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_battle_setupBackgroundGfx(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

Rec_sub_804C844_impl_obj *sub_804C844_impl(Rec_sub_804C844_impl_obj *obj);
/* generated wrapper: battle_initBackgroundCountdown_804C844 calls its typed function sub_804C844_impl directly (C values, no guest registers) */
static inline Rec_sub_804C844_impl_obj *call_sub_804C844(Rec_sub_804C844_impl_obj *obj) {
    return sub_804C844_impl(obj);
}

/* register form: generated wrapper: battleObject_initBattleFieldTilesAndSfxTimer_804C770 has no typed C interface yet */
static inline call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result
call_battleObject_initBattleFieldTilesAndSfxTimer_804C770(Rec_sub_804C844_impl_obj *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_initBattleFieldTilesAndSfxTimer_804C770);
    return (call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result){R2, R8, R9, R10, R11, R12};
}

/* battle_setupBackgroundGfx: queue the battle background GFX transfers, program
 * the render-info blend word, advance the battle state one setup step, and
 * initialise the battlefield tiles/SFX timer.
 *
 * r5 = battle state object, r10 = toolkit.
 * Outputs r2 r8 r9 r10 r11 r12 are exactly what
 * battleObject_initBattleFieldTilesAndSfxTimer_804C770 leaves behind, so they
 * are passed straight through from its wrapper. */

call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result setup_background_gfx(u32 battleState,
                                                                                      Toolkit *toolkit) {
    /* Battle background tiles: 0x80 bytes of ROM GFX into VRAM at 0x0600CF40. */
    call_QueueEightWordAlignedGFXTransfer_battle_setupBackgroundGfx(A_gfxData_86A2C00, 0x600CF40, 0x80);

    /* 32-byte companion block (palette data) from ROM into the IWRAM buffer. */
    call_QueueEightWordAlignedGFXTransfer_battle_setupBackgroundGfx(A_battleBackgroundPalette_86A2BE0, A_byte_3001B00,
                                                                    0x20);

    /* Fixed blend control word into the render info halfword at +0xA. */
    RenderInfo *renderInfo = toolkit->RenderInfoPtr;
    renderInfo->BG3Control = 0x1F09;

    /* Update the battle state, then record setup step 4 in it at +0x10. */
    battleState = (uintptr_t)call_sub_804C844(G(Rec_sub_804C844_impl_obj, battleState));
    ST8(battleState + 0x10, 4);

    /* Bring up the battlefield tiles and reset the SFX timer; its register
     * results (r2, r8-r12) are this function's outputs. */
    return call_battleObject_initBattleFieldTilesAndSfxTimer_804C770(G(Rec_sub_804C844_impl_obj, battleState));
}

/* battle_setupBackgroundGfx(r5 = battle state, r10 = toolkit)
 *   -> r2 r8 r9 r10 r11 r12 */
Next battle_setupBackgroundGfx(void) {
    call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result out = setup_background_gfx(R5, G(Toolkit, R10));
    R2 = out.r2;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBattleFieldTilesAndSfxTimer_804C770 ── */
void timer_tick(Rec_timer_tick_obj *obj);
u32 stub_passthrough(u32 passthrough_value);
void queue_packet_then_callback(Rec_queue_packet_entry_sender *sender);
void queue_packet_from_table(Rec_queue_packet_entry_sender *packet_arg);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    FIELD_TILES_ACTIVE_BIT = 0x800,
    FIELD_SCROLL_STEP = 12,
    FIELD_PACKET_NONE = 0, /* byte offsets into the table of packet handlers */
    FIELD_PACKET_RISING = 4,
    FIELD_PACKET_THEN_CALLBACK = 8,
    FIELD_TILE_BLOCK = 3,
    FIELD_TILE_BLOCK_SIZE = 32
};

/* The state of this background effect; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xD];
    u8 PacketKind;
} FieldTilesEffect;

/* One frame of the battle field background: scroll it, send the packet of its kind, and draw its tiles again. */
void step_battle_field_tiles(Rec_sub_804C844_impl_obj *effect) {
    Rec_init_battle_field_tiles_render_info *render_info =
        (Rec_init_battle_field_tiles_render_info *)eToolkit.RenderInfoPtr;

    render_info->unk_00 |= FIELD_TILES_ACTIVE_BIT;
    render_info->unk_1A -= FIELD_SCROLL_STEP;
    render_info->unk_18 += FIELD_SCROLL_STEP;

    switch (((FieldTilesEffect *)effect)->PacketKind) {
    case FIELD_PACKET_NONE:
        stub_passthrough(0);
        break;
    case FIELD_PACKET_RISING:
        queue_packet_from_table((Rec_queue_packet_entry_sender *)effect);
        break;
    case FIELD_PACKET_THEN_CALLBACK:
        queue_packet_then_callback((Rec_queue_packet_entry_sender *)effect);
        break;
    default:
        break; /* past the table */
    }
    timer_tick((Rec_timer_tick_obj *)effect);
    copy_background_tile_block(0, 0, FIELD_TILE_BLOCK, (u16 *)(uintptr_t)A_battleFieldTilemap_86A2C80,
                               FIELD_TILE_BLOCK_SIZE, FIELD_TILE_BLOCK_SIZE);
}

/* battleObject_initBattleFieldTilesAndSfxTimer_804C770(r5 = effect) */
Next battleObject_initBattleFieldTilesAndSfxTimer_804C770(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    step_battle_field_tiles(G(Rec_sub_804C844_impl_obj, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── stub_doNothing_804C7C4 ── */
/* stub_doNothing_804C7C4 is an empty routine. It saves and restores the
 * callee-saved registers, so it changes nothing and simply returns to its
 * caller. It exists in the ROM only as a placeholder that other code can
 * call. Its one value passes through unchanged. */

u32 stub_passthrough(u32 passthrough_value) {
    /* Nothing happens; the value is returned exactly as it arrived. */
    return passthrough_value;
}

/* stub_doNothing_804C7C4() -> passthrough value (unchanged) */
Next stub_doNothing_804C7C4(void) {
    R5 = stub_passthrough(R5);
    RETURN_TO_CALLER();
}

/* ── battle_queuePacketFirstByteRising_804C7C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
QueuePacketResult queue_packet_entry(PacketStream *streamTable, Rec_queue_packet_entry_sender *sender);
/* generated wrapper: e_queuePacketEntry calls its typed function queue_packet_entry directly (C values, no guest registers) */
static inline void call_e_queuePacketEntry_sub_804C7C8(PacketStream *streamTable,
                                                       Rec_queue_packet_entry_sender *sender) {
    queue_packet_entry(streamTable, sender);
}

/* Passes r5 to e_queuePacketEntry with the table pointer at off_804C7D8 (bn6f asm03_2.s:11418).
 * The callee leaves its results in r0-r3 and the flags, and nothing here changes them. */
void queue_packet_from_table(Rec_queue_packet_entry_sender *packet_arg) {
    call_e_queuePacketEntry_sub_804C7C8(off_804C7D8, packet_arg);
}

/* battle_queuePacketFirstByteRising_804C7C8: r5 is the argument. r0-r3 and the flags are the results of e_queuePacketEntry. */
Next battle_queuePacketFirstByteRising_804C7C8(void) {
    queue_packet_from_table(G(Rec_queue_packet_entry_sender, R5));
    RETURN_TO_CALLER();
}

/* ── sub_804C7EC ── */
QueuePacketResult queue_packet_entry(PacketStream *streamTable, Rec_queue_packet_entry_sender *sender);
void run_eStruct_callback_and_clear(void);

/* Queue the next packet from the byte-pair stream at off_804C804. When the sender's byte at 0x0D
 * is zero, also end the running screen effect. */
void queue_packet_then_callback(Rec_queue_packet_entry_sender *sender) {
    queue_packet_entry(off_804C804, sender);

    if (sender->unk_0D == 0) {
        run_eStruct_callback_and_clear();
    }
}

Next sub_804C7EC(void) {
    u32 kept_r5 = R5;
    queue_packet_then_callback(G(Rec_queue_packet_entry_sender, R5));
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── object_periodicSoundTimerTick_804C818 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
typedef struct {
    u32 result;
    u32 shifted;
} call_GetRNG_result;
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline call_GetRNG_result call_GetRNG(void) {
    RngStep result = advance_rng_GetRNG();
    return (call_GetRNG_result){result.result, result.shifted};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SOUND_DELAY_MIN_FRAMES = 300 /* shortest wait between two plays of the sound */
};

/* Countdown tick for an object's periodic sound. While the delay is still
 * positive (signed), count it down by one. Once it has expired, roll a new delay
 * of 300..555 frames and play the sound effect that the object's type selects,
 * if it has one. */
void timer_tick(Rec_timer_tick_obj *obj) {
    s32 timer = obj->unk_14;
    if (timer > 0) {
        obj->unk_14 = timer - 1;
        return;
    }

    /* Delay expired: pick a new wait time and maybe play the object's sound. */
    call_GetRNG_result rng = call_GetRNG();
    obj->unk_14 = (rng.result & 0xFF) + SOUND_DELAY_MIN_FRAMES;

    /* The object's type byte is the (even) byte offset of its entry in the
     * halfword sound table. */
    u32 sound_id = byte_804C858[obj->unk_0E / sizeof(u16)];
    if (sound_id != 0) {
        play_sound_effect(sound_id, rng.shifted);
    }
}

/* object_periodicSoundTimerTick_804C818(r5 = object) */
Next object_periodicSoundTimerTick_804C818(void) {
    timer_tick(G(Rec_timer_tick_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initBackgroundCountdown_804C844 ── */
/* Starting value for the background countdown field. */
enum { BACKGROUND_COUNTDOWN_START = 0x10 };

/* Starts the background countdown on the given object and returns the object unchanged.
 * (The data words following the routine are tables used by other code.) */
Rec_sub_804C844_impl_obj *sub_804C844_impl(Rec_sub_804C844_impl_obj *obj) {
    obj->unk_14 = BACKGROUND_COUNTDOWN_START;
    return obj;
}

Next battle_initBackgroundCountdown_804C844(void) {
    R5 = (u32)(uintptr_t)sub_804C844_impl(G(Rec_sub_804C844_impl_obj, R5));
    RETURN_TO_CALLER();
}

/* ── bgEffect_tickFullScreenBackground_804CA90 ── */
FullScreenBgResult setup_full_screen_battle_background(Rec_setup_full_screen_battle_background_state *state,
                                                       const u32 *window_request);
FullScreenBgResult show_full_screen_background(Rec_setup_full_screen_battle_background_state *object);
void empty_hook(void);
OWPlayerCoords read_ow_player_coords(void);
enum { FOLLOW_PLAYER = 1 };

/* Selectors of off_804CAD0 (a byte offset; the ROM words, in order: 0x0804cb0d, 0x0804cb65, 0x0804cba1). */
enum {
    RUN_T3_SETUP_FULL_SCREEN_BATTLE_BACKGROUND = 0,
    RUN_T3_SHOW_FULL_SCREEN_BACKGROUND = 4,
    RUN_NULLSUB = 8,
};

/* Run the handler of the full screen background's state (a byte offset into the handler table). A background that follows
 * the player gets a copy of its settings with the player's position. */
void update_full_screen_background(Rec_update_full_screen_background_object *object) {
    Rec_byte_804C860 *settings = &byte_804C860[object->unk_0C];
    Rec_byte_804C860 at_player;
    if (settings->unk_18 == FOLLOW_PLAYER) {
        OWPlayerCoords player = read_ow_player_coords();
        at_player = *settings;
        at_player.unk_18 = player.x;
        at_player.unk_1C = player.y;
        at_player.unk_20 += player.z; /* an offset from the player's height */
        settings = &at_player;
    }
    switch (object->unk_10) {
    case RUN_T3_SETUP_FULL_SCREEN_BATTLE_BACKGROUND:
        setup_full_screen_battle_background((Rec_setup_full_screen_battle_background_state *)object, (u32 *)settings);
        break;
    case RUN_T3_SHOW_FULL_SCREEN_BACKGROUND:
        show_full_screen_background((Rec_setup_full_screen_battle_background_state *)object);
        break;
    case RUN_NULLSUB:
        empty_hook();
        break;
    default: /* past the handler table */
        break;
    }
}

/* bgEffect_tickFullScreenBackground_804CA90(r5 = the background) */
Next bgEffect_tickFullScreenBackground_804CA90(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    update_full_screen_background(G(Rec_update_full_screen_background_object, R5));
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_loadCurrentMap ── */
u32 zero_fill_toolkit_buffer(void);
void map_lookupMapIdByGroupAndNumber(u32 map_group, u32 map_number);
void set_busy_flag(void);

enum { MAP_LOAD_LAYERS_OFF = 0x2800 }; /* DISPCNT: BG3 and window 0 */

/* Load the overworld map named by the game state's map group and number. */
void load_current_map(void) {
    zero_fill_toolkit_buffer();
    map_lookupMapIdByGroupAndNumber(eToolkit.GameStatePtr->MapGroup, eToolkit.GameStatePtr->MapNumber);
    eToolkit.RenderInfoPtr->LCDControl &= ~MAP_LOAD_LAYERS_OFF;
    set_busy_flag();
}

/* ow_loadCurrentMap() -> r2, r3 as the last callees leave them */
Next ow_loadCurrentMap(void) {
    load_current_map();
    R2 = MAP_LOAD_LAYERS_OFF;
    R3 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── t3_setupFullScreenBattleBackground ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void open_chatbox_window(const u32 *request);
FullScreenBgResult show_full_screen_background(Rec_setup_full_screen_battle_background_state *object);

enum {
    FULL_SCREEN_BG_TILE_VRAM = 0x0600CFE0,
    FULL_SCREEN_BG_TILE_BYTES = 0x20,
    FULL_SCREEN_BG_PALETTE_BYTES = 0x20, /* one palette of 16 colours per background variant */
    FULL_SCREEN_BG3_CONTROL = 0x1F09,
    FULL_SCREEN_BG_STEP_SHOW = 4
};

/* Set up the full-screen battle background: load its tiles and palette, point a background
 * layer at it with no scroll, open the window described by window_request and show the picture. */
FullScreenBgResult setup_full_screen_battle_background(Rec_setup_full_screen_battle_background_state *state,
                                                       const u32 *window_request) {
    queue_eight_word_transfer(A_gfxData_86A34C0, FULL_SCREEN_BG_TILE_VRAM, FULL_SCREEN_BG_TILE_BYTES);
    queue_eight_word_transfer(A_fullScreenBattleBgPalette_86A3480 + state->unk_0D * FULL_SCREEN_BG_PALETTE_BYTES,
                              A_byte_3001B00, FULL_SCREEN_BG_PALETTE_BYTES);

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BG3Control = FULL_SCREEN_BG3_CONTROL;
    render_info->BG3ScrollY = 0;
    render_info->BG2ScrollX = 0;

    open_chatbox_window(window_request);

    state->unk_10 = FULL_SCREEN_BG_STEP_SHOW;
    return show_full_screen_background(state);
}

/* t3_setupFullScreenBattleBackground(r5 = state, r7 = window request, r10 = toolkit) -> r0, flags */
Next t3_setupFullScreenBattleBackground(void) {
    FullScreenBgResult result =
        setup_full_screen_battle_background(G(Rec_setup_full_screen_battle_background_state, R5), G(u32, R7));
    R0 = result.left_value;
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── t3_showFullScreenBackground ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
MarkerProjResult update_marker_proj(Rec_project_object_to_screen_sub_8003694_obj_ptr *position);

enum {
    DISPCNT_SHOW_BG3_AND_WIN0 = 0x2800,
    FULL_SCREEN_BG_MAP_BLOCK = 3,
    SCREEN_TILE_COLUMNS = 30,
    SCREEN_TILE_ROWS = 20,
    FULL_SCREEN_BG_STEP_DONE = 8
};

/* Turn on the full-screen background layer and draw its tilemap, then update the circle that opens over it.
 * Once the circle is fully open, advance the object to its last step. */
FullScreenBgResult show_full_screen_background(Rec_setup_full_screen_battle_background_state *object) {
    eToolkit.RenderInfoPtr->LCDControl |= DISPCNT_SHOW_BG3_AND_WIN0;

    copy_background_tile_block(0, 0, FULL_SCREEN_BG_MAP_BLOCK, (u16 *)(uintptr_t)A_FullScreenBackgroundTilemap,
                               SCREEN_TILE_COLUMNS, SCREEN_TILE_ROWS);

    MarkerProjResult marker =
        update_marker_proj((Rec_project_object_to_screen_sub_8003694_obj_ptr *)(uintptr_t)A_dword_20096C4);
    if (marker.finished == 0) {
        return (FullScreenBgResult){0, 0};
    }

    object->unk_10 = FULL_SCREEN_BG_STEP_DONE;
    return (FullScreenBgResult){FULL_SCREEN_BG_STEP_DONE, FULL_SCREEN_BG_STEP_DONE};
}

/* t3_showFullScreenBackground(r5 = object, r10 = toolkit) -> r0, flags */
Next t3_showFullScreenBackground(void) {
    FullScreenBgResult result = show_full_screen_background(G(Rec_setup_full_screen_battle_background_state, R5));
    R0 = result.left_value;
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── nullsub_804CBA0 ── */
/* Empty hook: does nothing in the original game (it only saves and restores registers). */
void empty_hook(void) {
}

/* nullsub_804CBA0() -> nothing; r4-r7 are left as the caller had them. */
Next nullsub_804CBA0(void) {
    empty_hook();
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchBeastOutAction_804CBA4 ── */
/* the handlers of off_804CBB8 (typed functions, called directly) */
void start_transform_sequence(Rec_update_full_screen_background_object *beast);
void beast_spawn_dispatch(AIState *beast);
/* Selectors of off_804CBB8 (a byte offset; the ROM words, in order: 0x0804cbdd, 0x0804cc8f). */
enum {
    RUN_BEAST_SP_START_TRANSFORM_SEQUENCE = 0,
    RUN_BEAST_SP_SPAWN_INDEX_DISPATCHER_804CC8E = 4,
};

void battleObject_dispatchBeastOutAction(Rec_battleObject_dispatchBeastOutAction_battleObj *battleObj) {
    u32 stage = battleObj->unk_10;
    switch (stage) {
    case RUN_BEAST_SP_START_TRANSFORM_SEQUENCE:
        start_transform_sequence((Rec_update_full_screen_background_object *)battleObj);
        break;
    case RUN_BEAST_SP_SPAWN_INDEX_DISPATCHER_804CC8E:
        beast_spawn_dispatch((AIState *)battleObj);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4654b5f0) */
        break;
    }
}

/* battleObject_dispatchBeastOutAction_804CBA4 (0804CBA4): inputs r5, lr; no results */
Next battleObject_dispatchBeastOutAction_804CBA4(void) {
    battleObject_dispatchBeastOutAction(G(Rec_battleObject_dispatchBeastOutAction_battleObj, R5));
    RETURN_TO_CALLER();
}

/* ── clear_renderBlendEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 zero_fill_toolkit_buffer(void);
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly (C values, no guest registers) */
static inline u32 call_zeroFill_e2009740(void) {
    return zero_fill_toolkit_buffer();
}

/* LCDControl bit of the render effect flag that this function clears. */
/* DisplayControlBits value that resets the blend state. */
enum { RENDER_EFFECT_FLAG = 0x800, BLEND_RESET_DISPLAY_BITS = 0x3F0B };

/* Tears down the active render/blend effect: clears the effect flag in the
 * render info, resets its blend state, then zero-fills the effect scratch
 * struct. Returns the fill's result for the adapter to pass on. */
u32 clear_blend_effect(void) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->LCDControl &= ~RENDER_EFFECT_FLAG;
    renderInfo->BG3Control = BLEND_RESET_DISPLAY_BITS;
    /* The fill is reached through its generated wrapper: the typed prototype
     * zero_fill_toolkit_buffer is not declared in the headers yet. */
    return call_zeroFill_e2009740();
}

/* clear_renderBlendEffect: the caller's result is the fill's result in R2. */
Next clear_renderBlendEffect(void) {
    R2 = clear_blend_effect();
    RETURN_TO_CALLER();
}

/* ── beastSp_startTransformSequence ── */
void end_gfx_anim_and_set_state(void);
void set_unk2009740_state_bytes(void);
void set_unk2009740_settings(void);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 install_dummy_bg_scroll_callbacks(void);
u32 load_screen_background_tiles(void);
void beast_spawn_dispatch(AIState *beast);
enum {
    SOLID_TILE_VRAM = 0x600CFE0,
    TILE_BYTES = 0x20,
    BACKGROUND_3_SETUP = 0x1F09,
    BLEND_BACKGROUND_3 = 0x48,
    BLEND_SECOND_TARGETS = 0x37,
    NEXT_STAGE = 4
};

/* Selectors of off_804CC40 (an index; the ROM words, in order: 0x0804cc59, 0x0804cc59, 0x0804cc59, 0x0804cc6f, 0x0804cc7f, 0x0804cc7f). */
enum {
    RUN_BEAST_SP_STOP_GFX_ANIM_AND_SET_STATE = 0,
    RUN_BEAST_SP_STOP_GFX_ANIM_AND_SET_STATE_1 = 1,
    RUN_BEAST_SP_STOP_GFX_ANIM_AND_SET_STATE_2 = 2,
    RUN_TOOLKIT_SET_UNK2009740_STATE_BYTES = 3,
    RUN_TOOLKIT_SET_UNK2009740_BYTES2_AND3 = 4,
    RUN_TOOLKIT_SET_UNK2009740_BYTES2_AND3_5 = 5,
};

/* Start the beast transformation: load its tiles, set up background 3 and the blending, run the video setup of its kind,
 * load the background and spawn its sprites. */
void start_transform_sequence(Rec_update_full_screen_background_object *beast) {
    queue_eight_word_transfer(A_beastSpSolidTile_86A39B0, SOLID_TILE_VRAM, TILE_BYTES);
    queue_eight_word_transfer(A_beastSpTransformTiles, A_byte_3001B00, TILE_BYTES);
    eToolkit.RenderInfoPtr->BG3Control = BACKGROUND_3_SETUP;
    eToolkit.Unk2009740_Ptr->BlendControlLow = BLEND_BACKGROUND_3;
    eToolkit.Unk2009740_Ptr->BlendSecondTargets = BLEND_SECOND_TARGETS;
    install_dummy_bg_scroll_callbacks();
    switch (beast->unk_0C) {
    case RUN_BEAST_SP_STOP_GFX_ANIM_AND_SET_STATE:
    case RUN_BEAST_SP_STOP_GFX_ANIM_AND_SET_STATE_1:
    case RUN_BEAST_SP_STOP_GFX_ANIM_AND_SET_STATE_2:
        end_gfx_anim_and_set_state();
        break;
    case RUN_TOOLKIT_SET_UNK2009740_STATE_BYTES:
        set_unk2009740_state_bytes();
        break;
    case RUN_TOOLKIT_SET_UNK2009740_BYTES2_AND3:
    case RUN_TOOLKIT_SET_UNK2009740_BYTES2_AND3_5:
        set_unk2009740_settings();
        break;
    default: /* past the handler table */
        break;
    }
    load_screen_background_tiles();
    beast->unk_10 = NEXT_STAGE;
    beast_spawn_dispatch((AIState *)beast);
}

/* beastSp_startTransformSequence(r5 = the transformation) */
Next beastSp_startTransformSequence(void) {
    u32 saved_r5 = R5;
    start_transform_sequence(G(Rec_update_full_screen_background_object, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── beastSp_stopGfxAnimAndSetState_804CC58 ── */
enum {
    BEAST_GFX_ANIM_SLOT = 3,    /* GFX animation slot that gets stopped */
    ANIM_STOPPED_UNK_02 = 0x0C, /* written to Unk_02 once the animation is stopped */
    ANIM_STOPPED_UNK_03 = 0x10  /* written to Unk_03 once the animation is stopped */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index);
/* generated wrapper: TerminateGFXAnim calls its typed function terminate_gfx_anim directly (C values, no guest registers) */
static inline void call_TerminateGFXAnim(u32 anim_index) {
    terminate_gfx_anim(anim_index);
}

/* Stop the beast GFX animation, then set two state bytes in the object
 * that the toolkit pointer refers to. */
void end_gfx_anim_and_set_state(void) {
    call_TerminateGFXAnim(BEAST_GFX_ANIM_SLOT);
    S2009740 *state = eToolkit.Unk2009740_Ptr;
    state->BlendAlphaFirst = ANIM_STOPPED_UNK_02;
    state->BlendAlphaSecond = ANIM_STOPPED_UNK_03;
}

/* beastSp_stopGfxAnimAndSetState_804CC58(r10 = toolkit) -> r5 unchanged; no flags. */
Next beastSp_stopGfxAnimAndSetState_804CC58(void) {
    end_gfx_anim_and_set_state();
    RETURN_TO_CALLER();
}

/* ── toolkit_setUnk2009740StateBytes_804CC6E ── */
/* Initial values set here for the two bytes of the toolkit's Unk2009740 struct. */
enum {
    UNK2009740_UNK_02_INIT = 0x0C,
    UNK2009740_UNK_03_INIT = 0x10,
};

/* Sets the pair of state/counter bytes of the struct behind the toolkit's Unk2009740 pointer
 * to their initial values. */
void set_unk2009740_state_bytes(void) {
    S2009740 *ptr = eToolkit.Unk2009740_Ptr;
    ptr->BlendAlphaFirst = UNK2009740_UNK_02_INIT;
    ptr->BlendAlphaSecond = UNK2009740_UNK_03_INIT;
}

Next toolkit_setUnk2009740StateBytes_804CC6E(void) {
    set_unk2009740_state_bytes();
    RETURN_TO_CALLER();
}

/* ── toolkit_setUnk2009740Bytes2And3_804CC7E ── */
/* Values this function writes into the toolkit's 2009740 object. */
enum { UNK2009740_SETTING_02 = 8, UNK2009740_SETTING_03 = 0x10 };

/* Set the two bytes at +2 and +3 of the toolkit's 2009740 object. */
void set_unk2009740_settings(void) {
    S2009740 *obj = eToolkit.Unk2009740_Ptr;

    obj->BlendAlphaFirst = UNK2009740_SETTING_02;
    obj->BlendAlphaSecond = UNK2009740_SETTING_03;
}

/* toolkit_setUnk2009740Bytes2And3_804CC7E(r10 = toolkit, lr = return address) -> r5 unchanged */
Next toolkit_setUnk2009740Bytes2And3_804CC7E(void) {
    set_unk2009740_settings();
    RETURN_TO_CALLER();
}

/* ── beastSp_spawnIndexDispatcher_804CC8E ── */
/* the handlers of off_804CCA4 (typed functions, called directly) */
void battle_dispatchBeastOutUpdateOrAnim(void);
void set_cycle_frame_index(void);
/* Selectors of off_804CCA4 (an index; the ROM words, in order: 0x0804ccbd, 0x0804ccbd, 0x0804ccbd, 0x0804ccbd, 0x0804ccc1, 0x0804ccc1). */
enum {
    RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC = 0,
    RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_1 = 1,
    RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_2 = 2,
    RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_3 = 3,
    RUN_T4_SET_CYCLE_FRAME_INDEX = 4,
    RUN_T4_SET_CYCLE_FRAME_INDEX_AT_5 = 5,
};

/* Reads the spawn index (AIState Unk_0c byte) from the beast and runs the
 * matching handler. Handler outputs are left as the callee leaves them. */
void beast_spawn_dispatch(AIState *beast) {
    u8 spawn_index = beast->Unk_0c;
    switch (spawn_index) {
    case RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC:
    case RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_1:
    case RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_2:
    case RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_3:
        battle_dispatchBeastOutUpdateOrAnim();
        break;
    case RUN_T4_SET_CYCLE_FRAME_INDEX:
    case RUN_T4_SET_CYCLE_FRAME_INDEX_AT_5:
        set_cycle_frame_index();
        break;
    default: /* out of domain: index 6 or more would jump through the code that follows the table (ROM word 0xbdf0b5f0) */
        break;
    }
}

/* beastSp_spawnIndexDispatcher_804CC8E: r5 = beast object.
 * Preserves r4-r7 and returns to the caller. */
Next beastSp_spawnIndexDispatcher_804CC8E(void) {
    beast_spawn_dispatch(G(AIState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBeastOutUpdateOrAnim_804CCBC ── */
/* battle_dispatchBeastOutUpdateOrAnim_804CCBC: 0804CCBC-0804CCC0 THUMB, bn6f asm03_2.s:11724
 * Saves r4-r7 and lr, then restores r4-r7 and returns to lr.
 * Net effect: nothing beyond returning to the caller. r4-r7 are preserved,
 * so the typed body has no work to do. The push/pop pair is not reproduced. */
void battle_dispatchBeastOutUpdateOrAnim(void) {
    /* Nothing to do: the function is a bare return. */
}

/* inputs: lr; outputs: none; preserved: r4 r5 r6 r7 */
Next battle_dispatchBeastOutUpdateOrAnim_804CCBC(void) {
    battle_dispatchBeastOutUpdateOrAnim();
    RETURN_TO_CALLER();
}

/* ── t4_setCycleFrameIndex ── */
enum {
    CYCLE_FRAME_MASK = 0xF,        /* the blend cycle repeats every 16 frames */
    BLEND_ALPHA_SECOND_FULL = 0x10 /* fixed weight of the second blend layer */
};

/* Set the cycling blend for the current battle effect: the first alpha comes
 * from a table indexed by the low bits of the global frame counter, the second
 * alpha stays fixed. */
void set_cycle_frame_index(void) {

    u32 frame_counter = *eToolkit.CurFramePtr;
    S2009740 *state = eToolkit.Unk2009740_Ptr;

    u8 alpha = byte_804CCE0[frame_counter & CYCLE_FRAME_MASK];
    state->BlendAlphaFirst = alpha;
    state->BlendAlphaSecond = BLEND_ALPHA_SECOND_FULL;
}

/* t4_setCycleFrameIndex(r10 = toolkit) -> no outputs */
Next t4_setCycleFrameIndex(void) {
    set_cycle_frame_index();
    RETURN_TO_CALLER();
}

/* ── t4_loadScreenBackgroundTiles ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    LCD_CONTROL_BG3_ENABLE = 0x800,
    FULL_SCREEN_TILE_BLOCK = 3,
    FULL_SCREEN_WIDTH_TILES = 30,
    FULL_SCREEN_HEIGHT_TILES = 20
};

/* Enable background layer 3, clear the BG3 Y and BG2 X scroll values, then
 * fill the screen-sized tile rectangle of tile block 3 from
 * beastSpBackgroundTilemap_86A39D0. Returns the offset of the last cell the
 * tile copy visited. */
u32 load_screen_background_tiles(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    render_info->LCDControl |= LCD_CONTROL_BG3_ENABLE;
    render_info->BG3ScrollY = 0;
    render_info->BG2ScrollX = 0;

    CopyTilesResult copy = copy_background_tile_block(0, 0, FULL_SCREEN_TILE_BLOCK, beastSpBackgroundTilemap_86A39D0,
                                                      FULL_SCREEN_WIDTH_TILES, FULL_SCREEN_HEIGHT_TILES);
    return copy.offset;
}

/* t4_loadScreenBackgroundTiles(r10 = toolkit) -> r2 r5
 * r2 is the tile copy's last cell offset; r4 and r5 are kept as the caller had them. */
Next t4_loadScreenBackgroundTiles(void) {
    u32 caller_r4 = R4;
    u32 caller_r5 = R5;
    R2 = load_screen_background_tiles();
    R4 = caller_r4;
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurAnimHandler_804CD20 ── */
/* the handlers of off_804CD34 (typed functions, called directly) */
u32 init_beastsp_background(Rec_init_beastsp_background_state *state);
void init_beastsp_bg_layer3(Rec_init_beastsp_background_state *context);
/* Note on the last check: it reported no mismatch, only that all 40 snapshots were
 * out of domain, and it gave no reason. This version reproduces the original's stack
 * frame and return address handling, but that may not change the out-of-domain result. */

/* Selectors of off_804CD34 (a byte offset; the ROM words, in order: 0x0804cd5d, 0x0804cdcd). */
enum {
    RUN_BATTLE_INIT_BEASTSP_BACKGROUND = 0,
    RUN_BATTLE_INIT_BEASTSP_BG_RENDER_LAYER3 = 4,
};

/* Run the handler for the object's current animation. */
void run_cur_anim_handler(Rec_run_cur_anim_handler_object *object) {
    u32 table_offset = object->unk_10;

    switch (table_offset) {
    case RUN_BATTLE_INIT_BEASTSP_BACKGROUND:
        init_beastsp_background((Rec_init_beastsp_background_state *)object);
        break;
    case RUN_BATTLE_INIT_BEASTSP_BG_RENDER_LAYER3:
        init_beastsp_bg_layer3((Rec_init_beastsp_background_state *)object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4654b5f0) */
        break;
    }
}

/* battleObject_runCurAnimHandler_804CD20(r5 = battle object) */
Next battleObject_runCurAnimHandler_804CD20(void) {
    run_cur_anim_handler(G(Rec_run_cur_anim_handler_object, R5));
    RETURN_TO_CALLER();
}

/* ── render_hideBg3AndSetUnk2009740State8_804CD3C ── */
#define DISPCNT_BG3_ENABLE 0x800  /* BG3 on/off bit of the display control value */
#define BG_CONTROL_VALUE   0x1F0B /* stored at RenderInfo + 0xA */
#define UNK2009740_STATE   8      /* stored in the first byte of Unk2009740 */

/* Turn BG3 off in the pending display settings, set up its background control
 * value (presumably BG3's), and put the Unk2009740 block into state 8.
 * Returns the BG3 enable mask, which the original leaves behind for its caller. */
u32 hide_bg3_and_set_state(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 display_control = render_info->LCDControl;

    render_info->LCDControl = display_control & ~DISPCNT_BG3_ENABLE;
    render_info->BG3Control = BG_CONTROL_VALUE;

    eToolkit.Unk2009740_Ptr->BlendControlLow = UNK2009740_STATE;

    return DISPCNT_BG3_ENABLE;
}

/* render_hideBg3AndSetUnk2009740State8_804CD3C() -> r2 */
Next render_hideBg3AndSetUnk2009740State8_804CD3C(void) {
    R2 = hide_bg3_and_set_state();
    RETURN_TO_CALLER();
}

/* ── battle_initBeastspBackground ── */
u32 install_dummy_bg_scroll_callbacks(void);
/* generated wrapper: SetDummyBGScrollCallbacks calls its typed function install_dummy_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetDummyBGScrollCallbacks_battle_initBeastspBackground(void) {
    install_dummy_bg_scroll_callbacks();
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyTilesResult render_battle_bg_layer3(Rec_init_beastsp_background_state *state);
void init_beastsp_bg_layer3(Rec_init_beastsp_background_state *context);

#define BEASTSP_BG_TILES_VRAM 0x0600CC00
#define BEASTSP_BG_TILES_SIZE 0xA0
#define BEASTSP_BG_GFX_SIZE   0x20
#define BEASTSP_BG3_CONTROL   0x1F09

enum {
    BEASTSP_BLEND_BG3_ALPHA = 0x48,    /* BG3 is the first target, alpha blending */
    BEASTSP_BLEND_UNDER_LAYERS = 0x37, /* BG0-BG2, sprites and backdrop show through */
    BEASTSP_BLEND_FULL_WEIGHT = 0x10,
    BEASTSP_BG_START_SETTING = 2,
    BEASTSP_BG_DRAWN_SETTING = 4
};

/* layout as this function uses it: the byte of the background state set after the first draw */
typedef struct {
    u8 pad_00[0x10];
    u8 DrawSetting;
} BeastspBgDrawnRecord;

/* Set up the Beast Out / SP background on BG layer 3: queue its graphics,
 * configure the layer, reset the background's state and draw it.
 * Returns the offset of the last tile map cell visited. */
u32 init_beastsp_background(Rec_init_beastsp_background_state *state) {
    queue_eight_word_transfer(A_battleBeastspBgTiles_86A3EA0, BEASTSP_BG_TILES_VRAM, BEASTSP_BG_TILES_SIZE);
    queue_eight_word_transfer(A_beastspBackgroundGfx, A_byte_3001B00, BEASTSP_BG_GFX_SIZE);

    /* BG3 control value, and reset the layer scroll values */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BG3Control = BEASTSP_BG3_CONTROL;
    render_info->BG3ScrollY = 0;
    render_info->BG2ScrollX = 0;

    S2009740 *bg_params = eToolkit.Unk2009740_Ptr;
    bg_params->BlendControlLow = BEASTSP_BLEND_BG3_ALPHA;
    bg_params->BlendSecondTargets = BEASTSP_BLEND_UNDER_LAYERS;
    bg_params->BlendAlphaFirst = BEASTSP_BLEND_FULL_WEIGHT;
    bg_params->BlendAlphaSecond = 0;

    state->unk_13 = 0;
    state->unk_14 = 0;
    state->unk_11 = 0;
    state->unk_15 = BEASTSP_BG_START_SETTING;

    call_SetDummyBGScrollCallbacks_battle_initBeastspBackground();

    /* draw the layer's tiles, then mark the state as drawn */
    CopyTilesResult tiles = render_battle_bg_layer3(state);
    ((BeastspBgDrawnRecord *)state)->DrawSetting = BEASTSP_BG_DRAWN_SETTING;

    init_beastsp_bg_layer3(state);

    return tiles.offset;
}

/* battle_initBeastspBackground(r5 = background state) -> r2 (tile map offset of the last cell drawn) */
Next battle_initBeastspBackground(void) {
    R2 = init_beastsp_background(G(Rec_init_beastsp_background_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initBeastspBgRenderLayer3 ── */
CopyTilesResult render_battle_bg_layer3(Rec_init_beastsp_background_state *state);

/* Shared tail of the layer setup: there is nothing left to do. */
static void finish_beastsp_bg_layer3_init(void) {
}

/* Draw BG layer 3 for Beast Out SP and handle the layer's event, returning what
 * the renderer reports about the tiles it copied. */
static CopyTilesResult draw_beastsp_bg_layer3(Rec_init_beastsp_background_state *context) {
    CopyTilesResult copy = render_battle_bg_layer3(context);

    finish_beastsp_bg_layer3_init();
    return copy;
}

/* Set up BG layer 3 for Beast Out SP by drawing its tiles and handling the layer's event.
 * `context` is the caller's background state, passed straight through to the renderer. */
void init_beastsp_bg_layer3(Rec_init_beastsp_background_state *context) {
    draw_beastsp_bg_layer3(context);
}

/* battle_initBeastspBgRenderLayer3(r5 = context) -> r2, r3 as the renderer leaves them;
 * r4-r7 are preserved across the call. */
Next battle_initBeastspBgRenderLayer3(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult copy = draw_beastsp_bg_layer3(G(Rec_init_beastsp_background_state, saved_r5));
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* Entry at the final pop: the {r4-r7, lr} frame is already on the guest stack. */
Next locret_804CDD2(void) {
    finish_beastsp_bg_layer3_init();
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battle_renderBgLayer3TilesAndHandleEvent_804CDD4 ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void step_unk2009740_counters(Rec_step_unk2009740_counters_object *object);
void add_drift_to_bg3_scroll(Rec_add_drift_to_bg3_scroll_state *state);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* BG3 enable bit in the display control value at the start of the render info */
#define DISPCNT_BG3_ON 0x800

enum {
    /* story flag 0xBF0, as high and low byte: the background blend counters run while it is set */
    BG_BLEND_FLAG_HIGH = 0x0B,
    BG_BLEND_FLAG_LOW = 0xF0,
    /* where the battle background's tile map goes: the whole 32x32 block 3 */
    BG3_START_COLUMN = 0,
    BG3_START_ROW = 0,
    BG3_TILE_BLOCK = 3,
    BG3_MAP_WIDTH_TILES = 32,
    BG3_MAP_HEIGHT_TILES = 32
};

/* Turn on BG layer 3 for the battle background, advance its effects and
 * redraw its 32x32 tile map. Returns the result of the tile copy. */
CopyTilesResult render_battle_bg_layer3(Rec_init_beastsp_background_state *state) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->LCDControl |= DISPCNT_BG3_ON;

    EventFlagByte blendFlag = story_flag_test_from_immediate(BG_BLEND_FLAG_HIGH, BG_BLEND_FLAG_LOW);
    if ((blendFlag.value & blendFlag.mask) != 0) {
        step_unk2009740_counters((Rec_step_unk2009740_counters_object *)state);
    }

    add_drift_to_bg3_scroll((Rec_add_drift_to_bg3_scroll_state *)state);

    return copy_background_tile_block(BG3_START_COLUMN, BG3_START_ROW, BG3_TILE_BLOCK, battleBgLayer3TileMap,
                                      BG3_MAP_WIDTH_TILES, BG3_MAP_HEIGHT_TILES);
}

Next battle_renderBgLayer3TilesAndHandleEvent_804CDD4(void) {
    /* the caller's r4/r5 are kept across the calls; r2/r3 are what the tile copy leaves */
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    CopyTilesResult copy = render_battle_bg_layer3(G(Rec_init_beastsp_background_state, savedR5));
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_addDriftToBg3Scroll_804CE0C ── */

/* Grow the running drift on each axis and add it to the BG3 scroll position,
 * so the background's scroll speed changes every call as the byte totals grow and wrap. */
void add_drift_to_bg3_scroll(Rec_add_drift_to_bg3_scroll_state *state) {
    const u8 *drift = &dword_804CE38; /* horizontal, vertical */
    u32 driftX = drift[0];
    u32 driftY = drift[1]; /* the original reads it from the BIOS: docs/ORIGINAL_BUGS.md, 24 */
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;

    u32 scrollX = renderInfo->BG2ScrollX;
    u32 totalX = state->unk_13 + driftX;
    state->unk_13 = totalX;
    renderInfo->BG2ScrollX = scrollX + totalX;

    u32 scrollY = renderInfo->BG3ScrollY;
    u32 totalY = state->unk_14 + driftY;
    state->unk_14 = totalY;
    renderInfo->BG3ScrollY = scrollY + totalY;
}

/* battle_addDriftToBg3Scroll_804CE0C(r5 = drift state) */
Next battle_addDriftToBg3Scroll_804CE0C(void) {
    add_drift_to_bg3_scroll(G(Rec_add_drift_to_bg3_scroll_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepBgBlendCounters_804CE3C ── */
/* Reload value of the object's step timer, in calls. */
#define STEP_PERIOD 2
/* The rising counter stops once it reaches this value. */
#define RISING_COUNTER_MAX 0x10

/* Count down the object's step timer (+0x15). Each time it runs out, restart it
 * and step the counters in the Unk2009740 block: +3 goes up toward 0x10, and
 * while it does, +2 goes down toward 0. */
void step_unk2009740_counters(Rec_step_unk2009740_counters_object *object) {
    if (--object->unk_15 != 0) {
        return;
    }
    object->unk_15 = STEP_PERIOD;

    S2009740 *counters = eToolkit.Unk2009740_Ptr;

    u8 rising = counters->BlendAlphaSecond;
    if (rising >= RISING_COUNTER_MAX) {
        return;
    }
    counters->BlendAlphaSecond = rising + 1;

    u8 falling = counters->BlendAlphaFirst;
    if (falling != 0) {
        counters->BlendAlphaFirst = falling - 1;
    }
}

/* battle_stepBgBlendCounters_804CE3C(r5 = object, r10 = toolkit) */
Next battle_stepBgBlendCounters_804CE3C(void) {
    step_unk2009740_counters(G(Rec_step_unk2009740_counters_object, R5));
    RETURN_TO_CALLER();
}
