/*
 * chatbox.c: readable functions of bn6f chatbox.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_uncompMapTextArchives_803FD08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CompTextLookup select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(u32 idx);
/* generated wrapper: chatbox_selectCompTextByMap_8040730 calls its typed function select_comp_text_by_map_chatbox_selectCompTextByMap_8040730 directly (C values, no guest registers) */
static inline u32 call_chatbox_selectCompTextByMap_8040730(u32 idx) {
    return select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(idx).text;
}

CompTextLookup_chatbox_selectCompTextByMap_8040794 lookup_comp_text(void);
/* generated wrapper: chatbox_selectCompTextByMap_8040794 calls its typed function lookup_comp_text directly (C values, no guest registers) */
static inline u32 call_chatbox_selectCompTextByMap_8040794(void) {
    return lookup_comp_text().comp_text;
}

CompTextSelection select_comp_text_by_map_chatbox_selectCompTextByMap_80407C8(void);
/* generated wrapper: chatbox_selectCompTextByMap_80407C8 calls its typed function select_comp_text_by_map_chatbox_selectCompTextByMap_80407C8 directly (C values, no guest registers) */
static inline u32 call_chatbox_selectCompTextByMap_80407C8(void) {
    return select_comp_text_by_map_chatbox_selectCompTextByMap_80407C8().text;
}

/* Decompress the three map text archives into their destination buffers.
 * The original never changes the output value it is given, so it is passed in and returned unchanged. */
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value) {
    /* Archive A: CompText for slot 0 -> eDecompressedTextArchive202DA00 */
    u32 comp_text_a = call_chatbox_selectCompTextByMap_8040730(0);
    bios_lz77_unpack((const void *)(uintptr_t)comp_text_a, A_eDecompressedTextArchive202DA00);

    /* Archive B: current CompText -> DecompressionBuf2033400 */
    u32 comp_text_b = call_chatbox_selectCompTextByMap_8040794();
    bios_lz77_unpack((const void *)(uintptr_t)comp_text_b, A_DecompressionBuf2033400);

    /* Archive C: text script archive -> eDecompressedTextArchive202FA00 */
    u32 comp_text_c = call_chatbox_selectCompTextByMap_80407C8();
    bios_lz77_unpack((const void *)(uintptr_t)comp_text_c, A_eDecompressedTextArchive202FA00);

    return unchanged_value;
}

/* chatbox_uncompMapTextArchives_803FD08: 0803FD08-0803FD3C THUMB, bn6f chatbox.s:7
 * inputs: r10 lr; outputs: r5; clobbers: nz c v r0 r1 r2 r3 lr; preserved: r4 r5 r6 r7 */
Next chatbox_uncompMapTextArchives_803FD08(void) {
    R5 = (u32)(uintptr_t)chatbox_uncomp_map_text_archives(G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_uncompMapTextArchives_803FD3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CompTextLookup select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(u32 idx);
/* generated wrapper: chatbox_selectCompTextByMap_8040730 calls its typed function select_comp_text_by_map_chatbox_selectCompTextByMap_8040730 directly (C values, no guest registers) */
static inline u32 call_chatbox_selectCompTextByMap_8040730_chatbox_uncompMapTextArchives_803FD3C(u32 idx) {
    return select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(idx).text;
}

/* Select the map's compressed text archive and decompress it into the shared buffer.
 * The original returns 0 in r0, which is in the clobber list, so nothing is passed back. */
void chatbox_uncomp_map_text_archives_chatbox_uncompMapTextArchives_803FD3C(void) {
    u32 comp_text = call_chatbox_selectCompTextByMap_8040730_chatbox_uncompMapTextArchives_803FD3C(1);
    bios_lz77_unpack((const void *)(uintptr_t)comp_text, A_eDecompressionBuf2034A00);
}

/* chatbox_uncompMapTextArchives_803FD3C(): no inputs read, no outputs. */
Next chatbox_uncompMapTextArchives_803FD3C(void) {
    chatbox_uncomp_map_text_archives_chatbox_uncompMapTextArchives_803FD3C();
    RETURN_TO_CALLER();
}

/* ── chatbox_uncompMapTextArchives_803FD54 ── */
CompTextLookup_chatbox_selectCompTextByMap_8040794 lookup_comp_text(void);

/* Decompress the current map's text archive into the shared decompression buffer. Returns where the text ends. */
static u32 uncomp_map_text_archives(void) {
    CompTextLookup_chatbox_selectCompTextByMap_8040794 lookup = lookup_comp_text();
    /* pointer field comp_text is still u32 */
    return bios_lz77_unpack((const void *)(uintptr_t)lookup.comp_text, A_DecompressionBuf2033400);
}

/* chatbox_uncompMapTextArchives_803FD54() -> r0 = 0, r1 = end of the unpacked text, flags from r0 */
Next chatbox_uncompMapTextArchives_803FD54(void) {
    R1 = uncomp_map_text_archives();
    R3 = 0; /* the BIOS's count of bytes to repeat, used up */
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_202da04 ── */
void chatbox_runScript_impl(u16 *archive, u32 script_idx);

/* Run script number script_id from the fixed eTextScript202DA04 text archive
 * in the chatbox. */
void play_chatbox_script(u32 script_id) {
    chatbox_runScript_impl(eTextScript202DA04, script_id);
}

/* (u8 scriptID) -> void */
Next chatbox_runScript_202da04(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    play_chatbox_script(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD78 ── */
void chatbox_runScript_impl(u16 *archive, u32 script_idx);
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);

enum {
    NEXT_SCRIPT_DESC_BYTES = 8 /* four halfwords: 0x7E, 0x83, 0x7F, 0x81 */
};

/* Copy the four-halfword script descriptor into the chatbox's next-script slot.
 * The chatbox pointer is read here, after the script has run, since the script
 * may change it. */
static void queue_next_script_desc(void) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    copy_halfwords_CopyHalfwords(A_byte_803FD94, (uintptr_t)&chatbox->NextScriptDesc, NEXT_SCRIPT_DESC_BYTES);
}

/* Run the chatbox script at (archive, scriptIdx), then queue the fixed
 * next-script descriptor. */
void chatbox_run_and_queue_next(u16 *archive, u32 scriptIdx) {
    /* the callers pass the text script archive as a number */
    chatbox_runScript_impl(archive, scriptIdx);
    queue_next_script_desc();
}

CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);

/* chatbox_runScript_803FD78(r0 = archive, r1 = scriptIdx, r10 = toolkit).
 * r2 is left holding the copy size and r3 what the script run left there (the
 * copy keeps it); r4 to r7 are kept across the calls. */
Next chatbox_runScript_803FD78(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 leftByScript = reset_and_run_chatbox_script(G(u16, R0), R1).carried_word;
    queue_next_script_desc();
    R2 = NEXT_SCRIPT_DESC_BYTES, R3 = leftByScript;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD9C ── */
u32 run_chatbox_script_and_load_graphics(u16 *archive, u32 script_idx, u32 palette_flag);

/* Start the given chatbox script and load its tiles with palette variant A.
 * Returns the word left by queueing the tile transfer. */
u32 run_script_from_top(u32 archive, u32 script_index) {
    return run_chatbox_script_and_load_graphics((u16 *)(uintptr_t)archive, script_index, FALSE);
}

/* chatbox_runScript_803FD9C(r0 = archive, r1 = script index): the original pushes r4, r5 and lr */
Next chatbox_runScript_803FD9C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_lr = LR;
    R3 = run_script_from_top(R0, R1);
    R4 = saved_r4, R5 = saved_r5, LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FDA4 ── */
void chatbox_runScript_impl(u16 *archive, u32 script_idx);
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);

enum { SCRIPT_GFX_VRAM_DEST = 0x600DC80, SCRIPT_GFX_SIZE = 0x280, PALETTE_SIZE = 0x20, CHATBOX_FRAME_ENTRIES = 4 };

/* The chatbox memory, layout as this function uses it: only the frame entries are known. */
typedef struct {
    u8 pad_00[0x68];
    u16 FrameEntries[CHATBOX_FRAME_ENTRIES];
} ChatboxFrameRecord;

/* Runs the chatbox script, uploads its tiles, loads palette variant B when
 * palette_flag == TRUE (otherwise variant A), then copies the chatbox frame.
 * Returns the word left by queueing the tile transfer. */
static u32 load_chatbox_script_and_graphics(u16 *archive, u32 script_idx, u32 palette_flag) {
    chatbox_runScript_impl(archive, script_idx);

    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        queue_eight_word_transfer(A_chatboxScriptGfxTiles_86BFBA0, SCRIPT_GFX_VRAM_DEST, SCRIPT_GFX_SIZE);
    u32 queue_word = queued.count_address_or_queue_word;

    if (palette_flag == TRUE) {
        copy_by_eight_words_CopyByEightWords(A_chatboxPaletteVariantB_86BFE40, A_unk_3001B40, PALETTE_SIZE, queue_word);
    } else {
        copy_by_eight_words_CopyByEightWords(A_chatboxPaletteVariantA_86BFE20, A_unk_3001B40, PALETTE_SIZE, queue_word);
    }

    ChatboxFrameRecord *chatbox = (ChatboxFrameRecord *)eToolkit.ChatboxPtr;
    copy_halfwords_CopyHalfwords(A_byte_803FDE4, (uintptr_t)chatbox->FrameEntries, sizeof(chatbox->FrameEntries));

    return queue_word;
}

/* Shared body of chatbox_runScript_803FDA4 and loc_803FDA8, as called from other files. */
u32 run_chatbox_script_and_load_graphics(u16 *archive, u32 script_idx, u32 palette_flag) {
    return load_chatbox_script_and_graphics(archive, script_idx, palette_flag);
}

/* Head of chatbox_runScript_803FDA4: runs the shared body with the flag set to TRUE.
 * The values the original saves are kept in locals and restored afterwards. */
Next chatbox_runScript_803FDA4(void) {
    u32 caller_r4 = R4, caller_r5 = R5, caller_r6 = R6, caller_r7 = R7, caller_lr = LR;
    R4 = TRUE;
    R3 = load_chatbox_script_and_graphics(G(u16, R0), R1, TRUE);
    R4 = caller_r4, R5 = caller_r5;
    R6 = caller_r6, R7 = caller_r7;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* Entry at loc_803FDA8: r4 is the caller's flag, and the caller's {r4, r5, lr}
 * are still on the guest stack, so the final pop takes them off. */
Next loc_803FDA8(void) {
    u32 caller_r6 = R6, caller_r7 = R7;
    R3 = load_chatbox_script_and_graphics(G(u16, R0), R1, R4);
    /* the source, target and size of the last copy, and the flags of its count */
    R2 = sizeof(((ChatboxFrameRecord *)0)->FrameEntries);
    R0 = A_byte_803FDE4, R1 = (u32)(uintptr_t)((ChatboxFrameRecord *)eToolkit.ChatboxPtr)->FrameEntries;
    SET_FLAGS_NZ(CHATBOX_FRAME_ENTRIES);
    R6 = caller_r6, R7 = caller_r7;
    RETURN_POP_FRAME(1u << 4 | 1u << 5);
}

/* ── chatbox_runScript_803FE08 ── */
void chatbox_run_script_and_refresh(u16 *archive, u32 scriptIdx, bool useVariantB);

/* Run script `script_index` of a text archive in the chatbox, in the first of the
 * shared script-start routine's two variants. */
void run_chatbox_script_without_flag(u16 *archive, u32 script_index) {
    chatbox_run_script_and_refresh(archive, script_index, false);
}

/* chatbox_runScript_803FE08(r0 = text script archive, r1 = script index) */
Next chatbox_runScript_803FE08(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_chatbox_script_without_flag(G(u16, R0), R1);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FE10 ── */
void chatbox_runScript_impl(u16 *archive, u32 script_idx);

/* Chatbox layout as this function uses it: a short row of halfwords in the chatbox window. */
typedef struct {
    u8 pad_00[0x68];
    u16 WindowRow[];
} ChatboxWindowLayout;

enum {
    CHATBOX_TILES_VRAM = 0x600DC80,
    CHATBOX_TILES_SIZE = 0x320,
    CHATBOX_PALETTE_SIZE = 0x20,
    CHATBOX_WINDOW_ROW_SIZE = 8
};

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);

/* Run the chatbox text script, then reload the chatbox tiles, the palette variant
 * and the chatbox window's halfword row. useVariantB selects palette variant B. */
void chatbox_run_script_and_refresh(u16 *archive, u32 scriptIdx, bool useVariantB) {

    chatbox_runScript_impl(archive, scriptIdx);

    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        queue_eight_word_transfer(A_chatboxTileGraphics_86C05E0, CHATBOX_TILES_VRAM, CHATBOX_TILES_SIZE);

    u32 paletteSrc = useVariantB ? A_chatboxPaletteVariantB_86C0920 : A_chatboxPaletteVariantA_86C0900;
    copy_by_eight_words_CopyByEightWords(paletteSrc, A_unk_3001B40, CHATBOX_PALETTE_SIZE,
                                         queued.count_address_or_queue_word);

    ChatboxWindowLayout *chatbox = (ChatboxWindowLayout *)eToolkit.ChatboxPtr;
    copy_halfwords_CopyHalfwords(A_byte_803FE50, (uintptr_t)chatbox->WindowRow, CHATBOX_WINDOW_ROW_SIZE);
}

/* Entry from the head: v0 starts as TRUE, so palette variant B is used.
 * The head's push {r4,r5,lr} is not reproduced here, so the caller's saved
 * registers are kept and restored by hand. */
Next chatbox_runScript_803FE10(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedLr = LR;
    chatbox_run_script_and_refresh(G(u16, R0), R1, TRUE);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLr;
    RETURN_TO_CALLER();
}

/* Entry at loc_803FE14: r4 holds v0 from the jumping function, and its pushed
 * {r4,r5,lr} frame is popped here. */
Next loc_803FE14(void) {
    u32 savedR6 = R6, savedR7 = R7;
    chatbox_run_script_and_refresh(G(u16, R0), R1, R4 == TRUE);
    R6 = savedR6;
    R7 = savedR7;
    RETURN_POP_FRAME(1u << 4 | 1u << 5);
}

/* ── chatbox_runScriptAndSetWhiteDot803FE74 ── */
void chatbox_runScript_impl(u16 *archive, u32 script_idx);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

#define WHITE_DOT_TILES_VRAM 0x600DC80
#define WHITE_DOT_TILES_SIZE 0x6F8
#define WHITE_DOT_COPY_SIZE  0x20

/* Start a chatbox script and load the white dot's tiles: queued for video memory, and copied to IWRAM. */
WhiteDotLoadResult run_script_and_load_white_dot(u16 *archive, u32 script_index) {
    WhiteDotLoadResult result;
    u32 a, b;

    chatbox_runScript_impl(archive, script_index);
    result.queued = queue_eight_word_transfer(A_spriteWhiteDot, WHITE_DOT_TILES_VRAM, WHITE_DOT_TILES_SIZE);
    /* The copy only hands its last argument back; the queue's leftover value is taken from its own result. */
    result.copied = copy_by_eight_words_CopyByEightWords(A_spriteWhiteDot, A_unk_3001B40, WHITE_DOT_COPY_SIZE, 0);

    /* The copy leaves overflow alone, so it is still the one from the queue's flag operands (as a compare). */
    a = result.queued.flag_a;
    b = result.queued.flag_b;
    result.overflow = (((a ^ b) & (a ^ (a - b))) >> 31) != 0;
    return result;
}

/* chatbox_runScriptAndSetWhiteDot803FE74(r0 = script archive, r1 = script index) */
Next chatbox_runScriptAndSetWhiteDot803FE74(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    WhiteDotLoadResult r = run_script_and_load_white_dot(G(u16, R0), R1);
    R2 = r.copied.size;
    cpu.c = r.copied.carry;
    cpu.v = r.overflow;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_onUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2;
} call_chatbox_clear_eFlags2009F38_result_chatbox_onUpdate;
/* register form: generated wrapper: chatbox_clear_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_clear_eFlags2009F38_result_chatbox_onUpdate
call_chatbox_clear_eFlags2009F38_chatbox_onUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
    return (call_chatbox_clear_eFlags2009F38_result_chatbox_onUpdate){R1, R2};
}

typedef struct {
    u32 r1;
    bool z, n;
} call_chatbox_mask_eFlags2009F38_result_chatbox_onUpdate;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_onUpdate call_chatbox_mask_eFlags2009F38_chatbox_onUpdate(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_onUpdate){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    bool z, n;
} call_chatbox_maskFlags_3e_result_chatbox_onUpdate;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_onUpdate call_chatbox_maskFlags_3e_chatbox_onUpdate(
    u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_onUpdate){ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r2;
} call_chatbox_checkAdvanceTextPrint_8040154_result;
/* register form: generated wrapper: chatbox_checkAdvanceTextPrint_8040154 has no typed C interface yet */
static inline call_chatbox_checkAdvanceTextPrint_8040154_result call_chatbox_checkAdvanceTextPrint_8040154(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_checkAdvanceTextPrint_8040154);
    return (call_chatbox_checkAdvanceTextPrint_8040154_result){R2};
}

void draw_chatbox_icons(const Chatbox *chatbox);

/* Run the selected dialog interpreter with the current chatbox and input context. */
static Chatbox *call_dialog_interpreter(
    u32 address, u32 tableOffset, u32 chatbox,
    u32 joypad) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = address;
    R1 = tableOffset;
    R5 = chatbox;
    R7 = joypad;
    GUEST_CALL_ADDR(address);
    return G(Chatbox, R5);
}

static void update_chatbox(Joypad *joypad) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    if (!chatbox->Visible) {
        return;
    }

    call_chatbox_clear_eFlags2009F38_chatbox_onUpdate(0x338);

    /* Ignore joypad input while flag 0x40 is set. */
    if (call_chatbox_mask_eFlags2009F38_chatbox_onUpdate(0x40).z) {
        joypad = eToolkit.JoypadPtr;
        chatbox->JoypadHeld = joypad->Held;
        chatbox->JoypadPressed = joypad->Pressed;
        chatbox->JoypadDown = joypad->LowSensitivityHeld;
    } else {
        chatbox->JoypadHeld = 0;
        chatbox->JoypadPressed = 0;
        chatbox->JoypadDown = 0;
    }

    /* Check whether text can advance only after the print delay expires. */
    if (!call_chatbox_maskFlags_3e_chatbox_onUpdate(FLAGS_3E_UNK_0001, chatbox).z) {
        chatbox->JumpTableOffset_11 = 1;
    } else {
        u32 delay = chatbox->PrintDelay;
        if (delay != 0) {
            chatbox->PrintDelay = delay - 1;
            chatbox->JumpTableOffset_11 = 1;
        } else {
            call_chatbox_checkAdvanceTextPrint_8040154((uintptr_t)chatbox);
        }
    }

    u32 tableOffset = chatbox->JumpTableOffset_11 * 4;
    u32 interpreter = jt_803FF30[tableOffset / sizeof(*jt_803FF30)];
    chatbox = call_dialog_interpreter(interpreter, tableOffset, (uintptr_t)chatbox, (uintptr_t)joypad);

    if (LD16((uintptr_t)chatbox + off_803FF3C) != 0) {
        draw_chatbox_icons(chatbox);
    }
}

Next chatbox_onUpdate(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    update_chatbox(G(Joypad, saved7));
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── chatbox_interpreteAndDrawDialogChar ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: chatbox_advanceNextState_8040C9C has no typed C interface yet */
static inline u32 call_chatbox_advanceNextState_8040C9C(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_advanceNextState_8040C9C);
    return R0;
}

typedef struct {
    u32 r1;
} call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar
call_chatbox_clearFlags_3e_chatbox_interpreteAndDrawDialogChar(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar){R1};
}

typedef struct {
    u32 r1;
    bool z, n;
} call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar
call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r1, r4, r5, r7, r10;
} call_PlaySoundEffect_result_chatbox_interpreteAndDrawDialogChar;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_interpreteAndDrawDialogChar
call_PlaySoundEffect_chatbox_interpreteAndDrawDialogChar(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_interpreteAndDrawDialogChar){R1, R4, R5, R7, R10};
}

typedef struct {
    u32 r1, r2, r3, r4;
    Chatbox *r5;
    bool c, v;
} call_chatbox_8040C44_result;
/* register form: generated wrapper: chatbox_8040C44 has no typed C interface yet */
static inline call_chatbox_8040C44_result call_chatbox_8040C44(u32 r1, Chatbox *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_8040C44);
    return (call_chatbox_8040C44_result){R1, R2, R3, R4, G(Chatbox, R5), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3;
    Chatbox *r5;
} call_chatbox_CopyBackgroundTiles_8040344_result;
/* register form: generated wrapper: chatbox_CopyBackgroundTiles_8040344 has no typed C interface yet */
static inline call_chatbox_CopyBackgroundTiles_8040344_result call_chatbox_CopyBackgroundTiles_8040344(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_CopyBackgroundTiles_8040344);
    return (call_chatbox_CopyBackgroundTiles_8040344_result){R2, R3, G(Chatbox, R5)};
}

typedef struct {
    u32 r1;
    bool z, n;
} call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r2, r3;
    Chatbox *r5;
    u32 r8, r9, r10, r12;
} call_chatbox_emitTextGridOAM_804021C_result;
/* register form: generated wrapper: chatbox_emitTextGridOAM_804021C has no typed C interface yet */
static inline call_chatbox_emitTextGridOAM_804021C_result call_chatbox_emitTextGridOAM_804021C(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_emitTextGridOAM_804021C);
    return (call_chatbox_emitTextGridOAM_804021C_result){R2, R3, G(Chatbox, R5), R8, R9, R10, R12};
}

typedef struct {
    u32 r2, r3;
    Chatbox *r5;
    u32 r8, r9, r10, r11, r12;
} call_chatbox_8040B8C_result;
/* register form: generated wrapper: chatbox_8040B8C has no typed C interface yet */
static inline call_chatbox_8040B8C_result call_chatbox_8040B8C(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_8040B8C);
    return (call_chatbox_8040B8C_result){R2, R3, G(Chatbox, R5), R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: chatbox_804082C has no typed C interface yet */
static inline void call_chatbox_804082C(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_804082C);
}

#define CHATBOX_TEXT_SOUND    0x68 /* halfword: sound played as text prints */
#define GLYPH_TWO_BYTE_PREFIX 0xE4

typedef struct {
    u32 status; /* 0 = stop for this frame, 2 = don't advance the state */
    u32 cursor; /* script cursor after the command */
    Chatbox *chatbox;
} TextCommandResult;

/* register form: calls a text script command through its jump table entry; the
 * handler returns its status in r0 and may move the cursor (r4) and r5. */
static TextCommandResult run_text_command(u32 handler, u32 cursor, u32 chatbox) {
    R0 = 0;
    R1 = handler;
    R2 = A_TextScriptBytecodeJumptable;
    R4 = cursor;
    R5 = chatbox;
    GUEST_CALL_ADDR(handler);
    return (TextCommandResult){R0, R4, G(Chatbox, R5)};
}

/* register form: calls chatbox_blitGlyph through its code address */
static void blit_glyph(u32 glyph, u32 cursor, u32 chatbox, u32 tile_dest) {
    R1 = glyph;
    R3 = A_chatbox_blitGlyph + 1;
    R4 = cursor;
    R5 = chatbox;
    R6 = tile_dest;
    GUEST_CALL_ADDR(A_chatbox_blitGlyph + 1);
}

/* register form: calls chatbox_drawCustomBoxTiles_30070B4 through its code address */
static void draw_custom_box_tiles(u32 line) {
    R0 = line;
    R1 = A_chatbox_drawCustomBoxTiles_30070B4 + 1;
    GUEST_CALL_ADDR(A_chatbox_drawCustomBoxTiles_30070B4 + 1);
}

/* register form: the print countdown is left in r2, which the closing calls can
 * pass through to this function's r2 output */
static void leave_countdown_in_r2(u32 frames_left) {
    R2 = frames_left;
}

/* Run the text script for this frame (commands and glyphs) until something
 * waits, then draw the chatbox. */
static void interpret_and_draw_dialog(Chatbox *chatbox) {
    u32 keep_going;

    chatbox->JumpTableOffset_11 = 1;

    do {
        u32 cursor = chatbox->TextScriptCursorPtr;
        u32 byte = LD8(cursor);
        bool is_command = byte >= TS_COMMANDS_START;
        u32 frames_left;

        if (!is_command) {
            call_chatbox_clearFlags_3e_chatbox_interpreteAndDrawDialogChar(FLAGS_3E_UNK_0001, (u32)(uintptr_t)chatbox);
        }

        frames_left = chatbox->CharInPrint;
        if (frames_left != 0) {
            /* still waiting before the next character or command */
            frames_left--;
            chatbox->CharInPrint = frames_left;
            leave_countdown_in_r2(frames_left);
            keep_going = 0;
        } else if (is_command) {
            u32 handler = TextScriptBytecodeJumptable[(byte - TS_COMMANDS_START)];
            TextCommandResult result = run_text_command(handler, cursor, (u32)(uintptr_t)chatbox);

            cursor = result.cursor;
            chatbox = result.chatbox;
            keep_going = result.status;
            if (result.status != 2) {
                call_chatbox_advanceNextState_8040C9C(chatbox);
            }
        } else {
            /* print one character */
            u32 glyph = byte;
            u32 length = 1;

            chatbox->CharInPrint = chatbox->TextScriptPrintSpeed;
            if (call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar(FLAGS_3E_UNK_0040, chatbox).z) {
                call_PlaySoundEffect_chatbox_interpreteAndDrawDialogChar(chatbox->NextScriptDesc, CHATBOX_TEXT_SOUND);
            }

            if (byte == GLYPH_TWO_BYTE_PREFIX) {
                glyph = LD8(cursor + 1) + GLYPH_TWO_BYTE_PREFIX;
                length = 2;
            }
            blit_glyph(glyph, cursor, (u32)(uintptr_t)chatbox, chatbox->TextDrawBitPos);
            cursor += length;
            chatbox = call_chatbox_8040C44(glyph, chatbox).r5;
            keep_going = 1;
        }

        chatbox->TextScriptCursorPtr = cursor;
    } while (keep_going != 0);

    if (call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar(FLAGS_3E_HIDE_CHATBOX, chatbox).z) {
        chatbox = call_chatbox_CopyBackgroundTiles_8040344(chatbox).r5;
    }

    if (!call_chatbox_mask_eFlags2009F38(0x80).z &&
        (!call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar(FLAGS_3E_HIDE_CHATBOX, chatbox).z ||
         chatbox->OpenState_10 == 3)) {
        u32 line = chatbox->PrintLine;

        if (chatbox->DroppedName != 2) {
            if (line != 0) {
                line = chatbox->CurrLine;
            }
            draw_custom_box_tiles(line);
            chatbox->CurrLine = chatbox->PrintLine;
        }
        chatbox = call_chatbox_emitTextGridOAM_804021C((u32)(uintptr_t)chatbox).r5;
    }

    chatbox = call_chatbox_8040B8C(chatbox).r5;
    call_chatbox_804082C((u32)(uintptr_t)chatbox);
}

/* chatbox_interpreteAndDrawDialogChar(r5 = chatbox); r2, r3, r5, r8-r12 are
 * left as the closing calls leave them */
Next chatbox_interpreteAndDrawDialogChar(void) {
    interpret_and_draw_dialog(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_interpreteAndDrawDialogChar_1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: chatbox_advanceNextState_8040C9C has no typed C interface yet */
static inline u32 call_chatbox_advanceNextState_8040C9C_chatbox_interpreteAndDrawDialogChar_1(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_advanceNextState_8040C9C);
    return R0;
}

typedef struct {
    u32 r1;
} call_chatbox_setflags_3e_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result_chatbox_interpreteAndDrawDialogChar_1
call_chatbox_setflags_3e_chatbox_interpreteAndDrawDialogChar_1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result_chatbox_interpreteAndDrawDialogChar_1){R1};
}

typedef struct {
    u32 r1;
} call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1
call_chatbox_clearFlags_3e_chatbox_interpreteAndDrawDialogChar_1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1){R1};
}

typedef struct {
    u32 r1;
    bool z, n;
} call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1
call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar_1(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: chatbox_CopyBackgroundTiles_8040344 has no typed C interface yet */
static inline void call_chatbox_CopyBackgroundTiles_8040344_chatbox_interpreteAndDrawDialogChar_1(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_CopyBackgroundTiles_8040344);
}

typedef struct {
    u32 r1;
    bool z, n;
} call_chatbox_mask_eFlags2009F38_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_interpreteAndDrawDialogChar_1
call_chatbox_mask_eFlags2009F38_chatbox_interpreteAndDrawDialogChar_1(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_interpreteAndDrawDialogChar_1){R1, ZERO_FLAG(),
                                                                                          NEGATIVE_FLAG()};
}

/* register form: generated wrapper: chatbox_emitTextGridOAM_804021C has no typed C interface yet */
static inline void call_chatbox_emitTextGridOAM_804021C_chatbox_interpreteAndDrawDialogChar_1(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_emitTextGridOAM_804021C);
}

/* register form: generated wrapper: chatbox_8040B8C has no typed C interface yet */
static inline void call_chatbox_8040B8C_chatbox_interpreteAndDrawDialogChar_1(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_8040B8C);
}

/* register form: generated wrapper: chatbox_804082C has no typed C interface yet */
static inline void call_chatbox_804082C_chatbox_interpreteAndDrawDialogChar_1(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_804082C);
}

#define SCRIPT_FIRST_CMD 0xE5 /* script bytes from here up are commands */
#define SCRIPT_EXT_GLYPH 0xE4 /* prefix: the next byte selects a glyph past 0xE3 */

/* register form: script command handlers take the script cursor in r4 and advance it there. */
static Rec_run_script_token_cursor *run_script_command(u32 handler, u32 cursor) {
    R1 = handler;
    R2 = A_TextScriptBytecodeJumptable;
    R4 = cursor;
    GUEST_CALL_ADDR(handler);
    return G(Rec_run_script_token_cursor, R4);
}

/* register form: chatbox_blitGlyph is called through its address, with the glyph in r1
 * and the chatbox's +0x7C word in r6. */
static void blit_glyph_chatbox_interpreteAndDrawDialogChar_1(u32 glyph, u32 cursor, u32 unk_7c) {
    R0 = 0;
    R1 = glyph;
    R3 = A_chatbox_blitGlyph + 1;
    R4 = cursor;
    R6 = unk_7c;
    GUEST_CALL_ADDR(A_chatbox_blitGlyph + 1);
}

/* register form: the box tile routine is called through its address. */
static void draw_box_tiles(u32 line) {
    R0 = line;
    R1 = A_chatbox_drawCustomBoxTiles_30070B4 + 1;
    GUEST_CALL_ADDR(A_chatbox_drawCustomBoxTiles_30070B4 + 1);
}

/* register form: r2/r3 are outputs that the later drawing calls can leave untouched,
 * so the values of the loop's exit test have to stay in them. */
static void leave_exit_test_values(u32 wait_bit, u32 sum) {
    R2 = wait_bit;
    R3 = sum;
    SET_FLAGS_CMP(sum, 0);
}

/* register form: C/V are outputs that the later drawing calls can leave untouched. */
static void leave_compare_flags(u32 value, u32 limit) {
    SET_FLAGS_CMP(value, limit);
}

/* Run one script token (a command or a character) and return the new cursor. */
static Rec_run_script_token_cursor *run_script_token(Chatbox *chatbox, Rec_run_script_token_cursor *cursor) {
    u32 byte = cursor->unk_00;

    if (byte >= SCRIPT_FIRST_CMD) {
        u32 handler = TextScriptBytecodeJumptable[(byte - SCRIPT_FIRST_CMD)];
        cursor = run_script_command(handler, (u32)(uintptr_t)cursor);
        call_chatbox_advanceNextState_8040C9C_chatbox_interpreteAndDrawDialogChar_1(chatbox);
        return cursor;
    }

    call_chatbox_setflags_3e_chatbox_interpreteAndDrawDialogChar_1(FLAGS_3E_UNK_0800 | FLAGS_3E_UNK_0040,
                                                                   (uintptr_t)chatbox);

    u32 glyph = byte;
    u32 length = 1;
    if (byte == SCRIPT_EXT_GLYPH) {
        glyph = (u32)cursor->unk_01 + SCRIPT_EXT_GLYPH;
        length = 2;
    }
    blit_glyph_chatbox_interpreteAndDrawDialogChar_1(glyph, (u32)(uintptr_t)cursor, chatbox->TextDrawBitPos);
    call_chatbox_advanceNextState_8040C9C_chatbox_interpreteAndDrawDialogChar_1(chatbox);
    return G(Rec_run_script_token_cursor, (u32)(uintptr_t)cursor + length);
}

/* Redraw the chatbox after the script has paused. Returns 1. */
static u32 redraw_chatbox(Chatbox *chatbox) {
    if (!call_chatbox_mask_eFlags2009F38_chatbox_interpreteAndDrawDialogChar_1(0x80).z) {
        bool draw = !call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar_1(FLAGS_3E_HIDE_CHATBOX, chatbox).z;
        if (!draw) {
            u32 open_state = chatbox->OpenState_10;
            leave_compare_flags(open_state, 3);
            draw = open_state == 3;
        }
        if (draw) {
            /* draw the box tiles line by line up to the loaded line count */
            for (;;) {
                draw_box_tiles(chatbox->CurrLine);
                u32 last_line = chatbox->PrintLine;
                u32 next_line = chatbox->CurrLine + 1;
                if (last_line < next_line) {
                    break;
                }
                chatbox->CurrLine = next_line;
            }
            call_chatbox_emitTextGridOAM_804021C_chatbox_interpreteAndDrawDialogChar_1((uintptr_t)chatbox);
        }
    }

    call_chatbox_8040B8C_chatbox_interpreteAndDrawDialogChar_1(chatbox);
    call_chatbox_804082C_chatbox_interpreteAndDrawDialogChar_1((uintptr_t)chatbox);
    chatbox->JumpTableOffset_11 = 1;
    return 1;
}

/* Keep interpreting the script until it asks to pause, then redraw. Returns 1.
 * `cursor` is the position just after the token that was last run. */
static u32 continue_script(Chatbox *chatbox, Rec_run_script_token_cursor *cursor) {
    for (;;) {
        chatbox->TextScriptCursorPtr = (u32)(uintptr_t)cursor;

        u32 wait_bit = chatbox->flags_3E & 1;
        if ((chatbox->ScriptYieldFlag | wait_bit) != 0) {
            u32 sum = chatbox->JumpTableOffset_11 + wait_bit;
            if (sum != 0) {
                leave_exit_test_values(wait_bit, sum);
                break;
            }
        }
        cursor = run_script_token(chatbox, cursor);
    }

    call_chatbox_clearFlags_3e_chatbox_interpreteAndDrawDialogChar_1(FLAGS_3E_UNK_0040, (uintptr_t)chatbox);
    if (call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar_1(FLAGS_3E_HIDE_CHATBOX, chatbox).z) {
        call_chatbox_CopyBackgroundTiles_8040344_chatbox_interpreteAndDrawDialogChar_1(chatbox);
    }

    return redraw_chatbox(chatbox);
}

/* Reset the per-run state, then interpret dialog text from the saved cursor. Returns 1. */
static u32 interpret_and_draw_dialog_chatbox_interpreteAndDrawDialogChar_1(Chatbox *chatbox) {
    chatbox->JumpTableOffset_11 = 0;
    chatbox->ScriptYieldFlag = 0;
    chatbox->DroppedName = 1;
    chatbox->CurrLine = chatbox->PrintLine;

    u32 cursor = chatbox->TextScriptCursorPtr;
    cursor = (u32)(uintptr_t)run_script_token(chatbox, G(Rec_run_script_token_cursor, cursor));
    return continue_script(chatbox, G(Rec_run_script_token_cursor, cursor));
}

Next chatbox_interpreteAndDrawDialogChar_1(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R0 = interpret_and_draw_dialog_chatbox_interpreteAndDrawDialogChar_1(G(Chatbox, R5));
    SET_FLAGS_NZ(R0);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

Next loc_8040086(void) {
    R0 = continue_script(G(Chatbox, R5), G(Rec_run_script_token_cursor, R4));
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

Next loc_80400E2(void) {
    R0 = redraw_chatbox(G(Chatbox, R5));
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── chatbox_checkAdvanceTextPrint_8040154 ── */
/* Joypad masks checked by the text-advance test. */
#define CHATBOX_HELD_MASK 0x0002 /* B, held */
#define CHATBOX_UP_MASK   0x0001 /* A, pressed */

/* Results returned to the caller. */
#define CHATBOX_RESULT_B_HELD 2 /* B is held: skip to the next text-print phase */
#define CHATBOX_RESULT_NO_B   1 /* no advance requested */

/* Decides whether the chatbox should stop waiting on the text printer. Clears JumpTableOffset_11
 * unless printing is still running (non-zero print speed and no advance key), in which case it is left
 * alone. */
static void chatbox_check_advance_text_print(Chatbox *chatbox) {
    u16 held_keys = chatbox->JoypadHeld;
    u16 up_keys = chatbox->JoypadPressed;
    u8 print_speed = chatbox->TextScriptPrintSpeed;
    u32 result;

    if (held_keys & CHATBOX_HELD_MASK) {
        result = CHATBOX_RESULT_B_HELD;
    } else if (up_keys & CHATBOX_UP_MASK) {
        result = CHATBOX_RESULT_NO_B;
    } else if (print_speed == 0) {
        result = CHATBOX_RESULT_NO_B;
    } else {
        return; /* text is still printing: leave the jump offset as it is */
    }

    chatbox->JumpTableOffset_11 = 0;
}

Next chatbox_checkAdvanceTextPrint_8040154(void) {
    chatbox_check_advance_text_print(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_804017C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_chatbox_804017C(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    CHATBOX_SPRITE_COLUMNS = 6,
    CHATBOX_SPRITE_ROWS = 3,
    CHATBOX_SPRITE_WIDTH = 32,    /* pixels between neighbouring sprites */
    CHATBOX_ROW_HEIGHT = 16,      /* pixels between rows */
    CHATBOX_TILES_PER_ROW = 48,   /* attr2 tile step from one row to the next */
    CHATBOX_FIRST_ATTR2 = 0xE2B8, /* attr2 (tile + palette) of the top-left sprite */
    CHATBOX_SPRITE_ORDER = 3      /* position in the OAM queue list */
};

/* Queue the grid of sprites that makes up the chatbox (3 rows of 6), drawn from the
 * bottom-right sprite to the top-left one. The box origin is read from the chatbox state. */
static void chatbox_queue_box_sprites(Rec_chatbox_queue_box_sprites_chatbox *chatbox) {
    u32 originX = chatbox->unk_18;
    u32 originY = chatbox->unk_19;

    for (s32 row = CHATBOX_SPRITE_ROWS - 1; row >= 0; row--) {
        u32 tableOffset = row * sizeof(u32); /* both ROM tables hold one word per row */

        for (s32 column = CHATBOX_SPRITE_COLUMNS - 1; column >= 0; column--) {
            u32 x = originX + column * CHATBOX_SPRITE_WIDTH;
            u32 y = originY + row * CHATBOX_ROW_HEIGHT;
            /* per-row OAM shape/size bits, combined with the position */
            u32 attr01 = byte_8040200[tableOffset / sizeof(*byte_8040200)] | (x << 16) | y;
            /* per-row shift: how far apart neighbouring sprites' tiles are */
            u32 tileShift = byte_8040210[tableOffset / sizeof(*byte_8040210)] & 0xFF;
            u32 attr2 = CHATBOX_FIRST_ATTR2 + row * CHATBOX_TILES_PER_ROW + (column << tileShift);

            call_sprite_queueOamEntryThunk_802FE28_chatbox_804017C(attr01, attr2, 0, CHATBOX_SPRITE_ORDER);
        }
    }
}

/* chatbox_804017C(chatbox state) */
Next chatbox_804017C(void) {
    chatbox_queue_box_sprites(G(Rec_chatbox_queue_box_sprites_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_emitTextGridOAM_804021C ── */
/* ROM data tables for the chatbox OAM emitter */
#define TILE_BASE         0xE2B8
#define COL_STRIDE        0x20
#define CHAR_TABLE_STRIDE 8

enum { GRID_ROWS = 3, GRID_COLUMNS = 6, GRID_OAM_LAYER = 0, GRID_OAM_ORDER = 3 };

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Emit 3 rows × 6 columns of OAM sprite entries for the chatbox text grid.
 * attr01 = (x << 16) | packed_y_attr | (row_pixel_offset + font_shift)
 * tile   = TILE_BASE + per-cell char offset from the layout table */
static void emit_chatbox_grid(Chatbox *chatbox) {
    u32 text_coord = chatbox->TextScriptCharIdx;
    u32 font_shift = chatbox->CursorY;
    u32 *y_table = byte_8040314;
    const u8 *row_offsets = dword_8040340;

    for (u32 row = 0; row < GRID_ROWS; row++) {
        u32 y_attr = y_table[row];
        u32 row_y = row_offsets[row] + font_shift;

        for (u32 col = 0; col < GRID_COLUMNS; col++) {
            u32 x = COL_STRIDE * col + text_coord;
            u32 attr01 = (x << 16) | y_attr | row_y;
            u32 tile = TILE_BASE + byte_8040324[row * CHAR_TABLE_STRIDE + col];
            queue_sprite_oam_entry(attr01, tile, GRID_OAM_LAYER, GRID_OAM_ORDER);
        }
    }
}

/* r2/r3 hold the layer and order arguments of the last queued sprite. */
Next chatbox_emitTextGridOAM_804021C(void) {
    u32 saved_r12 = R12;
    emit_chatbox_grid(G(Chatbox, R5));
    R2 = GRID_OAM_LAYER;
    R3 = GRID_OAM_ORDER;
    RETURN_TO_CALLER();
}

/* ── chatbox_CopyBackgroundTiles_8040344 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    OPEN_STATES_PER_BACKGROUND = 8, /* tile-id arrays in one row of the table */
    CHATBOX_TILE_BLOCK = 0          /* the chatbox's 32x32 background tile block */
};

/* Chatbox bytes past the header struct's named members, layout as this function uses it. */
typedef struct {
    u8 pad_000[0x1D2];
    u8 BackgroundGraphic;
} ChatboxBackgroundRecord;

/* One row of the tile-id table: an array for each open state, layout as this function uses it. */
typedef struct {
    u16 *TileIds[OPEN_STATES_PER_BACKGROUND];
} ChatboxTileIdRow;

/* Copy the tile ids for the chatbox's background graphic and open state
 * into its window rectangle on the background. */
static CopyTilesResult copy_chatbox_background_tiles(Chatbox *chatbox) {
    const ChatboxBackgroundRecord *background = (const ChatboxBackgroundRecord *)chatbox;
    const ChatboxTileIdRow *table = (const ChatboxTileIdRow *)spritePtrArr8045CEC;
    u16 *tile_ids = table[background->BackgroundGraphic].TileIds[chatbox->OpenState_10];

    return copy_background_tile_block(chatbox->WindowTileX, chatbox->WindowTileY, CHATBOX_TILE_BLOCK, tile_ids,
                                      chatbox->WindowTileWidth, chatbox->WindowTileHeight);
}

Next chatbox_CopyBackgroundTiles_8040344(void) {
    /* The chatbox pointer is kept across the copy */
    u32 chatbox_address = R5;
    CopyTilesResult copy = copy_chatbox_background_tiles(G(Chatbox, chatbox_address));
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    R5 = chatbox_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_runTrainScript ── */
void chatbox_runScript_impl(u16 *archive, u32 script_idx);

/* Run a training-tutorial (train ride) text script from the TextScript2034A04 archive.
 * script_idx is passed through unchanged to the generic chatbox script runner. */
void run_train_script(u32 script_idx) {
    /* the archive has no typed global in the headers yet */
    chatbox_runScript_impl(eTextScript2034A04, script_idx);
}

/* chatbox_runTrainScript(r0 = script index) */
Next chatbox_runTrainScript(void) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7;
    run_train_script(R0);
    R4 = sr4;
    R5 = sr5;
    R6 = sr6;
    R7 = sr7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript ── */
#define CHATBOX_SIZE                            0x230
#define FLAGS_3E_HIDE_CHATBOX_chatbox_runScript 0x100
#define GFX_TRANSFER_SIZE                       0x160
#define TILE_COPY_SIZE                          0x20

enum {
    PRINT_SPEED_DEFAULT = 2,
    PRINT_DELAY_DEFAULT = 4,
    TILE_GEOMETRY_HALFWORDS = 8,
    WINDOW_TILE_Y = 0xC,
    WINDOW_TILE_WIDTH = 0x1E,
    WINDOW_TILE_HEIGHT = 8,
    ICON_X_DEFAULT = 0xE2,
    CURSOR_X_DEFAULT = 0x8D,
    CURSOR_Y_DEFAULT = 0x6C,
    CHAR_INDEX_START = 0x33,
    MUGSHOT_X_DEFAULT = 0x19,
    MUGSHOT_Y_DEFAULT = 0x80,
    MUGSHOT_PALETTE_BANK = 0xD,
    SCRIPT_PAIR_1F0_DEFAULT = 2,
    SCRIPT_PAIR_1F4_DEFAULT = 3,
    TEXT_EVENT_FLAG_ON_LOAD = 0x80,
    CHATBOX_WINDOW_TILES_VRAM = 0x600DC80
};

/* Chatbox bytes that the header struct leaves unnamed; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1F0];
    u8 unk_1F0;
    u8 unk_1F1;
    u8 unk_1F2;
    u8 unk_1F3;
    u8 unk_1F4;
    u8 unk_1F5;
} ChatboxRunScriptRecord;

void zero_fill_by_word(u32 dest, u32 size);
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
void chatbox_or_eFlags2009F38(u32 bits);
void chatbox_clear_buffers(Chatbox *chatbox);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 carried_word);

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_set_flags_3e(u32 mask, Chatbox *chatbox) {
    chatbox_set_flags(mask, chatbox);
}

/* Reset the chatbox, load a script entry from a TextScriptArchive, configure display defaults,
 * queue tilemap transfer, and copy tile/font data into work buffers.
 * Returns what the last palette copy reports. */
CopyByEightWordsResult reset_and_run_chatbox_script(u16 *archive, u32 script_idx) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;

    /* Preserve four fields across the zero-fill that resets the rest of the struct. */
    u32 text_param1 = chatbox->TextParam1;
    u32 text_param2 = chatbox->TextParam2;
    u32 text_param3 = chatbox->TextParam3;
    u32 text_param4 = chatbox->TextParam4;

    zero_fill_by_word((uintptr_t)chatbox, CHATBOX_SIZE);

    chatbox->TextParam1 = text_param1;
    chatbox->TextParam2 = text_param2;
    chatbox->TextParam3 = text_param3;
    chatbox->TextParam4 = text_param4;

    /* Store the script archive pointer and selected index. */
    chatbox->TextScriptPtr = (uintptr_t)archive;
    chatbox->TextScriptIdx = script_idx;
    chatbox->SavedScriptIdx = script_idx;

    /* Resolve the per-script byte offset from the archive's u16 index table. */
    u32 cursor = (uintptr_t)archive + archive[script_idx];
    chatbox->TextScriptCursorPtr = cursor;
    chatbox->CurrTextScriptPtr = cursor;

    /* Configure initial display parameters. */
    chatbox->Visible = 1;
    chatbox->TextScriptPrintSpeed = PRINT_SPEED_DEFAULT;
    chatbox->TextScriptSourcePtr = A_unk_200B2B0;
    chatbox->BoxY = 1;
    chatbox->ScriptYieldFlag = 1;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->PrintDelay = PRINT_DELAY_DEFAULT;

    /* Copy the tile-geometry constants from ROM into the chatbox. */
    copy_halfwords_CopyHalfwords(A_byte_8040494, (uintptr_t)&chatbox->NextScriptDesc, TILE_GEOMETRY_HALFWORDS);

    /* Tile coordinate and cursor defaults. */
    chatbox->WindowTileY = WINDOW_TILE_Y;
    chatbox->WindowTileWidth = WINDOW_TILE_WIDTH;
    chatbox->WindowTileHeight = WINDOW_TILE_HEIGHT;
    chatbox->IconX = ICON_X_DEFAULT;
    chatbox->CursorX = CURSOR_X_DEFAULT;
    chatbox->TextScriptCharIdx = CHAR_INDEX_START;
    chatbox->CursorY = CURSOR_Y_DEFAULT;

    /* Additional per-script state slots. */
    chatbox->MugshotX = MUGSHOT_X_DEFAULT;
    chatbox->MugshotY = MUGSHOT_Y_DEFAULT;

    /* Script-phase state bytes (idle pair values). */
    ChatboxRunScriptRecord *script_state = (ChatboxRunScriptRecord *)chatbox;
    script_state->unk_1F0 = SCRIPT_PAIR_1F0_DEFAULT;
    script_state->unk_1F1 = SCRIPT_PAIR_1F0_DEFAULT;
    script_state->unk_1F2 = 0;
    script_state->unk_1F3 = 0;
    script_state->unk_1F4 = SCRIPT_PAIR_1F4_DEFAULT;
    script_state->unk_1F5 = SCRIPT_PAIR_1F4_DEFAULT;

    /* Clear the text-event flag word, mark it dirty, then reset buffers. */
    eFlags2009F38 = 0;
    chatbox_or_eFlags2009F38(TEXT_EVENT_FLAG_ON_LOAD);
    chatbox_clear_buffers(chatbox);
    call_set_flags_3e(FLAGS_3E_HIDE_CHATBOX_chatbox_runScript, chatbox);

    /* Mirror the character index and set the page-transfer counter. */
    chatbox->Unk_94 = chatbox->TextScriptCharIdx;
    chatbox->MugshotPaletteBank = MUGSHOT_PALETTE_BANK;

    /* Queue the tilemap BG transfer and copy tile/font data. */
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        queue_eight_word_transfer(A_chatboxWindowTiles_86BEB20, CHATBOX_WINDOW_TILES_VRAM, GFX_TRANSFER_SIZE);
    CopyByEightWordsResult window_palette = copy_by_eight_words_CopyByEightWords(
        A_chatboxPalette_86BEC80, A_unk_3001B40, TILE_COPY_SIZE, queued.count_address_or_queue_word);
    return copy_by_eight_words_CopyByEightWords(A_ChatboxPalette, A_chatboxTileRowScratchBuf, TILE_COPY_SIZE,
                                                window_palette.carried_word);
}

void chatbox_runScript_impl(u16 *archive, u32 script_idx) {
    reset_and_run_chatbox_script(archive, script_idx);
}

/* chatbox_runScript(r0 = archive, r1 = script_idx, r10 = toolkit) -> r1, r2, r3 as the last copy leaves them */
Next chatbox_runScript(void) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7;
    CopyByEightWordsResult last_copy = reset_and_run_chatbox_script(G(u16, R0), R1);
    R1 = last_copy.dest, R2 = last_copy.size, R3 = last_copy.carried_word;
    R4 = sr4, R5 = sr5, R6 = sr6, R7 = sr7;
    RETURN_TO_CALLER();
}

/* ── chatbox_reqBBS_80404C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_chatbox_reqBBS_80404C0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyHalfwords calls its typed function copy_halfwords_CopyHalfwords directly (C values, no guest registers) */
static inline void call_CopyHalfwords_chatbox_reqBBS_80404C0(u32 src, u32 dest, u32 size) {
    copy_halfwords_CopyHalfwords(src, dest, size);
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_chatbox_reqBBS_80404C0(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

void chatbox_clear_buffers(Chatbox *chatbox);
/* generated wrapper: chatbox_resetAndClearBuffers_8045F60 calls its typed function chatbox_clear_buffers directly (C values, no guest registers) */
static inline void call_chatbox_resetAndClearBuffers_8045F60_chatbox_reqBBS_80404C0(Chatbox *chatbox) {
    chatbox_clear_buffers(chatbox);
}

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_reqBBS_80404C0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_chatbox_reqBBS_80404C0(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_CopyByEightWords(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

#define CHATBOX_STRUCT_SIZE 0x230

enum {
    BBS_PRINT_SPEED = 2,
    BBS_PRINT_DELAY = 4,

    /* window, icon, cursor, text and mugshot placement */
    BBS_WINDOW_TILE_Y = 12,
    BBS_WINDOW_TILE_WIDTH = 30,
    BBS_WINDOW_TILE_HEIGHT = 8,
    BBS_ICON_X = 0xE2,
    BBS_CURSOR_X = 0x8D,
    BBS_CURSOR_Y = 0x6C,
    BBS_TEXT_CHAR_INDEX = 0x33,
    BBS_MUGSHOT_X = 0x19,
    BBS_MUGSHOT_Y = 0x80,
    BBS_MUGSHOT_PALETTE_BANK = 0xD,

    BBS_UNK_1F0_INIT = 2,
    BBS_UNK_1F2_INIT = 0,
    BBS_UNK_1F4_INIT = 3,

    BBS_EVENT_FLAGS = 0x80,

    /* graphics loaded for the BBS window */
    BBS_WINDOW_TILES_VRAM = 0x600DC80,
    BBS_WINDOW_TILES_SIZE = 0x160,
    BBS_PALETTE_SIZE = 0x20,
    BBS_TILE_ROW_SIZE = 0x20
};

/* Chatbox bytes that the BBS layout initialises; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x68];
    u8 unk_68[8];
    u8 pad_70[0x180];
    u8 unk_1F0;
    u8 unk_1F1;
    u8 unk_1F2;
    u8 unk_1F3;
    u8 unk_1F4;
    u8 unk_1F5;
} ChatboxBbsRecord;

/* Open the chatbox in its BBS layout and start script `script_index` of `script_array`.
 * `row_tiles` is copied into the chatbox's tile row scratch buffer.
 * Returns `caller_gui` unchanged. */
ReqBBSGui *chatbox_request_bbs(u16 *script_array, u32 script_index, u32 row_tiles, ReqBBSGui *caller_gui) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    ChatboxBbsRecord *bbs_bytes = (ChatboxBbsRecord *)chatbox;

    /* Clear the chatbox state, keeping the four text parameter words */
    u32 kept_param1 = chatbox->TextParam1;
    u32 kept_param2 = chatbox->TextParam2;
    u32 kept_param3 = chatbox->TextParam3;
    u32 kept_param4 = chatbox->TextParam4;
    call_ZeroFillByWord_chatbox_reqBBS_80404C0((uintptr_t)eToolkit.ChatboxPtr, CHATBOX_STRUCT_SIZE);
    chatbox->TextParam1 = kept_param1;
    chatbox->TextParam2 = kept_param2;
    chatbox->TextParam3 = kept_param3;
    chatbox->TextParam4 = kept_param4;

    /* Point at the requested script (the array starts with 16-bit offsets) */
    chatbox->TextScriptPtr = (uintptr_t)script_array;
    chatbox->TextScriptIdx = script_index;
    chatbox->SavedScriptIdx = script_index;
    u32 script = (uintptr_t)script_array + script_array[script_index];
    chatbox->TextScriptCursorPtr = script;
    chatbox->CurrTextScriptPtr = script;

    chatbox->Visible = 1;
    chatbox->TextScriptPrintSpeed = BBS_PRINT_SPEED;
    chatbox->TextScriptSourcePtr = A_unk_200B2B0;
    chatbox->BoxY = 1;
    chatbox->ScriptYieldFlag = 1;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->PrintDelay = BBS_PRINT_DELAY;
    call_CopyHalfwords_chatbox_reqBBS_80404C0(A_byte_80405CC, (uintptr_t)bbs_bytes->unk_68, sizeof(bbs_bytes->unk_68));

    /* BBS window geometry */
    chatbox->WindowTileY = BBS_WINDOW_TILE_Y;
    chatbox->WindowTileWidth = BBS_WINDOW_TILE_WIDTH;
    chatbox->WindowTileHeight = BBS_WINDOW_TILE_HEIGHT;
    chatbox->IconX = BBS_ICON_X;
    chatbox->CursorX = BBS_CURSOR_X;
    chatbox->TextScriptCharIdx = BBS_TEXT_CHAR_INDEX;
    chatbox->CursorY = BBS_CURSOR_Y;
    chatbox->MugshotX = BBS_MUGSHOT_X;
    chatbox->MugshotY = BBS_MUGSHOT_Y;
    bbs_bytes->unk_1F0 = BBS_UNK_1F0_INIT;
    bbs_bytes->unk_1F1 = BBS_UNK_1F0_INIT;
    bbs_bytes->unk_1F2 = BBS_UNK_1F2_INIT;
    bbs_bytes->unk_1F3 = BBS_UNK_1F2_INIT;
    bbs_bytes->unk_1F4 = BBS_UNK_1F4_INIT;
    bbs_bytes->unk_1F5 = BBS_UNK_1F4_INIT;

    /* Reset flags and buffers; the chatbox starts hidden */
    eFlags2009F38 = 0;
    call_chatbox_set_eFlags2009F38_chatbox_reqBBS_80404C0(BBS_EVENT_FLAGS);
    call_chatbox_resetAndClearBuffers_8045F60_chatbox_reqBBS_80404C0(chatbox);
    call_chatbox_setflags_3e_chatbox_reqBBS_80404C0(FLAGS_3E_HIDE_CHATBOX, chatbox);

    chatbox->Unk_94 = chatbox->TextScriptCharIdx;
    chatbox->MugshotPaletteBank = BBS_MUGSHOT_PALETTE_BANK;

    /* Load the BBS graphics */
    call_QueueEightWordAlignedGFXTransfer_chatbox_reqBBS_80404C0(A_chatboxWindowTiles_86BEB20, BBS_WINDOW_TILES_VRAM,
                                                                 BBS_WINDOW_TILES_SIZE);
    call_CopyByEightWords(A_chatboxPalette_86BEC80, A_unk_3001B40, BBS_PALETTE_SIZE);
    call_CopyByEightWords(row_tiles, A_chatboxTileRowScratchBuf, BBS_TILE_ROW_SIZE);

    return caller_gui;
}

/* chatbox_reqBBS_80404C0(r0 = script array, r1 = script index, r2 = row tiles) */
Next chatbox_reqBBS_80404C0(void) {
    R5 = (u32)(uintptr_t)chatbox_request_bbs(G(u16, R0), R1, R2, G(ReqBBSGui, R5));
    RETURN_TO_CALLER();
}

/* ── dead_80405F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_dead_80405F8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyHalfwords calls its typed function copy_halfwords_CopyHalfwords directly (C values, no guest registers) */
static inline void call_CopyHalfwords_dead_80405F8(u32 src, u32 dest, u32 size) {
    copy_halfwords_CopyHalfwords(src, dest, size);
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_dead_80405F8(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

void chatbox_clear_buffers(Chatbox *chatbox);
/* generated wrapper: chatbox_resetAndClearBuffers_8045F60 calls its typed function chatbox_clear_buffers directly (C values, no guest registers) */
static inline void call_chatbox_resetAndClearBuffers_8045F60_dead_80405F8(Chatbox *chatbox) {
    chatbox_clear_buffers(chatbox);
}

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_dead_80405F8(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_dead_80405F8(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_CopyByEightWords_dead_80405F8(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

enum {
    CHATBOX_CLEAR_SIZE = 0x230,
    HIDDEN_PRINT_SPEED = 2,
    HIDDEN_PRINT_DELAY = 4,
    HIDDEN_WINDOW_TILE_Y = 0x0C,
    HIDDEN_WINDOW_TILE_WIDTH = 0x1E,
    HIDDEN_WINDOW_TILE_HEIGHT = 8,
    HIDDEN_ICON_X = 0xE2,
    HIDDEN_CURSOR_X = 0x8D,
    HIDDEN_CURSOR_Y = 0x6C,
    HIDDEN_FIRST_CHAR_IDX = 0x33,
    HIDDEN_MUGSHOT_X = 0x19,
    HIDDEN_MUGSHOT_Y = 0x80,
    HIDDEN_MUGSHOT_PALETTE_BANK = 0x0D,
    UNK_1F0_INIT = 2,
    UNK_1F4_INIT = 3,
    CHATBOX_INIT_EVENT_BIT = 0x80,
    WINDOW_TILES_VRAM = 0x0600DC80,
    PALETTE_BYTES = 0x20
};

/* Chatbox memory without header members, layout as this function uses it. */
typedef struct {
    u8 pad_000[0x68];
    u16 unk_068[4];
    u8 pad_070[0x180];
    u8 unk_1F0;
    u8 unk_1F1;
    u8 unk_1F2;
    u8 unk_1F3;
    u8 unk_1F4;
    u8 unk_1F5;
} ChatboxInitRecord;

/* Initialize a hidden chatbox with the selected script and window graphics. */
static void init_hidden_chatbox(u16 *archive, u32 script_index, u32 window_tiles, u32 tile_size, u32 palette) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    ChatboxInitRecord *record = (ChatboxInitRecord *)chatbox;

    /* Preserve the four persistent fields across the chatbox reset. */
    u32 text_param_1 = chatbox->TextParam1;
    u32 text_param_2 = chatbox->TextParam2;
    u32 text_param_3 = chatbox->TextParam3;
    u32 text_param_4 = chatbox->TextParam4;

    call_ZeroFillByWord_dead_80405F8((uintptr_t)chatbox, CHATBOX_CLEAR_SIZE);
    chatbox->TextParam1 = text_param_1;
    chatbox->TextParam2 = text_param_2;
    chatbox->TextParam3 = text_param_3;
    chatbox->TextParam4 = text_param_4;

    /* Resolve the script's offset within the text archive. */
    chatbox->TextScriptPtr = (uintptr_t)archive;
    chatbox->TextScriptIdx = script_index;
    chatbox->SavedScriptIdx = script_index;
    u32 script = (uintptr_t)archive + archive[script_index];
    chatbox->TextScriptCursorPtr = script;
    chatbox->CurrTextScriptPtr = script;

    chatbox->Visible = 1;
    chatbox->TextScriptPrintSpeed = HIDDEN_PRINT_SPEED;
    chatbox->TextScriptSourcePtr = A_unk_200B2B0;
    chatbox->BoxY = 1;
    chatbox->ScriptYieldFlag = 1;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->PrintDelay = HIDDEN_PRINT_DELAY;
    call_CopyHalfwords_dead_80405F8(A_byte_8040704, (uintptr_t)record->unk_068, sizeof(record->unk_068));

    /* Set the initial chatbox layout and text position. */
    chatbox->WindowTileY = HIDDEN_WINDOW_TILE_Y;
    chatbox->WindowTileWidth = HIDDEN_WINDOW_TILE_WIDTH;
    chatbox->WindowTileHeight = HIDDEN_WINDOW_TILE_HEIGHT;
    chatbox->IconX = HIDDEN_ICON_X;
    chatbox->CursorX = HIDDEN_CURSOR_X;
    chatbox->TextScriptCharIdx = HIDDEN_FIRST_CHAR_IDX;
    chatbox->CursorY = HIDDEN_CURSOR_Y;
    chatbox->MugshotX = HIDDEN_MUGSHOT_X;
    chatbox->MugshotY = HIDDEN_MUGSHOT_Y;

    record->unk_1F0 = UNK_1F0_INIT;
    record->unk_1F1 = UNK_1F0_INIT;
    record->unk_1F2 = 0;
    record->unk_1F3 = 0;
    record->unk_1F4 = UNK_1F4_INIT;
    record->unk_1F5 = UNK_1F4_INIT;

    /* Clear the text buffers and keep the window hidden. */
    eFlags2009F38 = 0;
    call_chatbox_set_eFlags2009F38_dead_80405F8(CHATBOX_INIT_EVENT_BIT);
    call_chatbox_resetAndClearBuffers_8045F60_dead_80405F8(chatbox);
    call_chatbox_setflags_3e_dead_80405F8(FLAGS_3E_HIDE_CHATBOX, chatbox);
    chatbox->Unk_94 = chatbox->TextScriptCharIdx;
    chatbox->MugshotPaletteBank = HIDDEN_MUGSHOT_PALETTE_BANK;

    /* Queue the window tiles and initialize both palette buffers. */
    call_QueueEightWordAlignedGFXTransfer_dead_80405F8(window_tiles, WINDOW_TILES_VRAM, tile_size);
    call_CopyByEightWords_dead_80405F8(palette, A_unk_3001B40, PALETTE_BYTES);
    call_CopyByEightWords_dead_80405F8(A_ChatboxPalette, A_chatboxTileRowScratchBuf, PALETTE_BYTES);
}

/* The palette source is the entry value of r4.
 * Preserve r5 across the wrappers that use it for the chatbox pointer. */
Next dead_80405F8(void) {
    u32 saved_r5 = R5;
    init_hidden_chatbox(G(u16, R0), R1, R2, R3, R4);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_selectCompTextByMap_8040730 ── */
/* Pick the compressed text script that matches the map the player is standing on.
 *
 * off_8040770 holds two rows of two table roots (real world, internet):
 *   row 0 (idx 0): normal per-map completion text
 *   row 1 (idx 1): L-button textscripts
 * Within a row the lookup goes [world][map group] and, for the normal tables
 * only, one level further down by [map number]; the final index into the
 * resulting pointer array is the chatbox message slot. */

enum { WORLD_REAL = 0, WORLD_INTERNET = 1, WORLDS_PER_ROW = 2, ROW_MAP_TEXT = 0 };

CompTextLookup select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(u32 idx) {
    CompTextLookup out;

    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;
    u32 textSlot = gameState->ChatboxMessageSlot;

    /* Real-world and internet areas use separate halves of every table. */
    u32 world = WORLD_REAL;
    if (mapGroup >= INTERNET_MAP_GROUP_START) {
        world = WORLD_INTERNET;
        mapGroup -= INTERNET_MAP_GROUP_START;
    }
    u32 *const *groupTable = (u32 *const *)off_8040770[idx * WORLDS_PER_ROW + world];
    u32 *slotTable = groupTable[mapGroup];

    /* The normal tables narrow down by map number inside each group first;
     * the L-button tables point straight at the per-slot pointer arrays. */
    if (idx == ROW_MAP_TEXT) {
        slotTable = ((u32 *const *)slotTable)[mapNumber];
    }

    out.slotOffset = textSlot << 2;
    out.slotTable = (uintptr_t)slotTable;
    out.slotPtr = slotTable + textSlot;
    out.text = *out.slotPtr;
    return out;
}

/* Returns the address of the selected compressed text script. */
Next chatbox_selectCompTextByMap_8040730(void) {
    CompTextLookup out = select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(R0);
    R0 = out.text;
    RETURN_TO_CALLER();
}

/* ── chatbox_selectCompTextByMap_8040794 ── */
/* Result of looking up a comp text: the text pointer, the game progress byte,
 * and the address of the table slot it came from. */

/* Finds the comp text for the current map. Internet maps use the second table
 * and are indexed relative to INTERNET_MAP_GROUP_START. */
CompTextLookup_chatbox_selectCompTextByMap_8040794 lookup_comp_text(void) {
    enum { REAL_WORLD_TABLE, INTERNET_TABLE };

    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;
    u32 game_progress = game_state->GameProgress;

    /* Internet maps live in the second world table */
    u32 world = REAL_WORLD_TABLE;
    if ((s32)map_group >= (s32)INTERNET_MAP_GROUP_START) {
        world = INTERNET_TABLE;
        map_group -= INTERNET_MAP_GROUP_START;
    }

    /* World table -> group table -> entry for this map number.
     * Each world table entry is a pointer to a group table. */
    u32 **world_table = (u32 **)mapPtrs80407C0[world];
    u32 *group_table = world_table[map_group];
    u32 *slot_addr = &group_table[map_number];

    CompTextLookup_chatbox_selectCompTextByMap_8040794 lookup;
    lookup.comp_text = *slot_addr;
    lookup.game_progress = game_progress;
    lookup.slot_addr = (uintptr_t)slot_addr;
    return lookup;
}

/* chatbox_selectCompTextByMap_8040794() -> r0 = comp text, r2 = game progress, r3 = slot address */
Next chatbox_selectCompTextByMap_8040794(void) {
    CompTextLookup_chatbox_selectCompTextByMap_8040794 lookup = lookup_comp_text();
    R0 = lookup.comp_text;
    R2 = lookup.game_progress;
    R3 = lookup.slot_addr;
    RETURN_TO_CALLER();
}

/* ── chatbox_selectCompTextByMap_80407C8 ── */
/* Selects the NPC chat text archive for the current map.
 *
 * The text tables are three nested pointer arrays: one per world (real world or
 * internet, picked by whether the map group is >= INTERNET_MAP_GROUP_START, which is
 * subtracted to index the internet table), then one per map group, then one per map
 * number. Each map entry is an array of five archive pointers. This lookup always
 * takes index 4, the archive the NPC text opcode (0x4C) uses.
 *
 * The address of the chosen slot is returned alongside the text pointer. */

enum { NPC_TEXT_ARCHIVE_INDEX = 4 };

CompTextSelection select_comp_text_by_map_chatbox_selectCompTextByMap_80407C8(void) {
    CompTextSelection result;

    GameState *gameState = eToolkit.GameStatePtr;
    u32 group = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;

    /* Pick the world table; internet groups are numbered from INTERNET_MAP_GROUP_START. */
    u32 worldIndex = 0;
    if (group >= INTERNET_MAP_GROUP_START) {
        worldIndex = 1;
        group -= INTERNET_MAP_GROUP_START;
    }

    /* World table -> map group table -> map entry (the map's archive pointers). */
    u32 ***worldTable = (u32 ***)mapPtrs80407FC[worldIndex];
    u32 **groupTable = worldTable[group];
    u32 *mapArchives = groupTable[mapNumber];

    u32 *slotAddress = &mapArchives[NPC_TEXT_ARCHIVE_INDEX];
    result.text = *slotAddress;
    result.slotAddress = (uintptr_t)slotAddress;
    return result;
}

/* chatbox_selectCompTextByMap_80407C8
 * (toolkit = A_eToolkit) -> text script in r0; the slot address and the flags
 * come from the address computation. */
Next chatbox_selectCompTextByMap_80407C8(void) {
    CompTextSelection sel = select_comp_text_by_map_chatbox_selectCompTextByMap_80407C8();
    R0 = sel.text;
    R3 = sel.slotAddress;
    RETURN_TO_CALLER();
}

/* ── chatbox_8040818 ── */
enum {
    CHATBOX_HIDE_CLEARED_FLAGS = 0xC8 /* eFlags2009F38 bits dropped when the chatbox is hidden */
};

u32 clear_eflags_bits(u32 mask);

/* Hide the chatbox and clear its effects. */
u32 hide_chatbox_visible(void) {
    eToolkit.ChatboxPtr->Visible = 0;

    return clear_eflags_bits(CHATBOX_HIDE_CLEARED_FLAGS);
}

/* chatbox_8040818: inputs r10 lr; preserved r1 r2 r5 */
Next chatbox_8040818(void) {
    u32 remaining_flags = hide_chatbox_visible();
    RETURN_TO_CALLER();
}

/* ── chatbox_804082C ── */
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    CHATBOX_MASK_FLAG = 0x20,
    CHATBOX_MUGSHOT_VRAM_DEST = 0x6017F00,
    MUGSHOT_FRAME_BYTES = 0x80,
    MUGSHOT_FRAMES_PER_SET = 3, /* tile frames stored for each table entry */
    MUGSHOT_ANIM_END = 0xFF,    /* terminates a frame sequence */
    OAM_ATTR_BASE_BIT = 0x40000000,
    MUGSHOT_OAM_ATTR2 = 0xE3F8,
    MUGSHOT_OAM_ORDER = 4
};

/* The sprite arguments left behind for the caller, and the carry/overflow flags. */
typedef struct {
    u32 layer;
    u32 order;
    bool carry;
    bool overflow;
} MugshotStepResult;

/* Advances the chatbox mugshot animation and queues its OAM entry.
 * When the mask bit is clear, the incoming sprite argument values are returned unchanged. */
static MugshotStepResult step_chatbox_mugshot(Chatbox *chatbox, u32 layer, u32 order) {
    if (mask_chatbox_flags_3e(CHATBOX_MASK_FLAG, chatbox) == 0) {
        /* flags of comparing the zero mask result with zero */
        return (MugshotStepResult){layer, order, true, false};
    }

    u32 subState = chatbox->SubState;
    u8 *frameTable = off_8040898[subState];
    u32 frame = frameTable[chatbox->BoxIconAnimIdx];

    /* Upload the current mugshot frame to VRAM. */
    u32 src = A_chatboxMugshotAnimTiles_86A4740 + (subState * MUGSHOT_FRAMES_PER_SET + frame) * MUGSHOT_FRAME_BYTES;
    GfxQueueResult_QueueEightWordAlignedGFXTransfer transfer =
        queue_eight_word_transfer(src, CHATBOX_MUGSHOT_VRAM_DEST, MUGSHOT_FRAME_BYTES);

    /* Advance to the next frame; the sequence restarts at entry 1 when it reaches the end marker. */
    u32 position = (chatbox->IconX << 16) | chatbox->CursorX;
    u32 nextIdx = chatbox->BoxIconAnimIdx + 1;
    if (frameTable[nextIdx] == MUGSHOT_ANIM_END) {
        nextIdx = 1;
    }
    chatbox->BoxIconAnimIdx = nextIdx;

    /* Queue the mugshot sprite. */
    queue_sprite_oam_entry(position | OAM_ATTR_BASE_BIT, MUGSHOT_OAM_ATTR2, 0, MUGSHOT_OAM_ORDER);

    /* Queueing the sprite leaves the flags alone, so the transfer's compare is what remains. */
    u32 a = transfer.flag_a;
    u32 b = transfer.flag_b;
    bool carry = a >= b;
    bool overflow = (((a ^ b) & (a ^ (a - b))) >> 31) != 0;
    return (MugshotStepResult){0, MUGSHOT_OAM_ORDER, carry, overflow};
}

Next chatbox_804082C(void) {
    MugshotStepResult result = step_chatbox_mugshot(G(Chatbox, R5), R2, R3);
    R2 = result.layer;
    R3 = result.order;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_config_80408D0 ── */
void chatbox_clear_buffers(Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);

/* Fields that are cleared as whole words, with the unused bytes behind them. */
typedef struct {
    u8 pad_00[0x64];
    u32 ScriptTimerWord;
    u8 pad_68[0x18];
    u32 ChoiceSlotCountWord;
} ChatboxClearedWords;

/* Point the chatbox at script number script_idx of its text archive and reset its script
 * state. Returns the script. flag_left receives the second of the two flags cleared here. */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *flag_left) {
    /* the archive starts with the scripts' offsets */
    const u16 *script_offsets = (const u16 *)(uintptr_t)chatbox->TextScriptPtr;
    u8 *script = (u8 *)script_offsets + script_offsets[script_idx];

    chatbox->TextScriptIdx = script_idx;
    chatbox->TextScriptCursorPtr = (uintptr_t)script;
    chatbox->CurrTextScriptPtr = (uintptr_t)script;

    chatbox->CommandState = 0;
    ((ChatboxClearedWords *)chatbox)->ScriptTimerWord = 0;
    chatbox->ChoicesPageTag = 0;
    chatbox->CurrLine = 0;
    chatbox->BoxIconAnimIdx = 0;
    chatbox->DroppedName = 0;
    ((ChatboxClearedWords *)chatbox)->ChoiceSlotCountWord = 0;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->ScriptYieldFlag = 1;
    chatbox->Unk_94 = chatbox->TextScriptCharIdx;

    chatbox_clear_buffers(chatbox);
    chatbox_clear_flags(FLAGS_3E_UNK_0400 | FLAGS_3E_UNK_0800, chatbox);

    *flag_left = FLAGS_3E_UNK_0800;
    return (Rec_run_chatbox_entry_chatbox_8041670_entry *)script;
}

/* chatbox_config_80408D0(r5 = chatbox, r1 = script) -> r4 = its address, r1 */
Next chatbox_config_80408D0(void) {
    u32 flag_left;
    R4 = (u32)(uintptr_t)chatbox_config(G(Chatbox, R5), R1, &flag_left);
    R1 = flag_left;
    SET_FLAGS_NZ(FLAGS_3E_UNK_0400 | FLAGS_3E_UNK_0800);
    RETURN_TO_CALLER();
}

/* ── chatbox_maskFlags_3e ── */
/* Return those of the given bits that are set in the chatbox's 16-bit flag word. */
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox) {
    return bits & chatbox->flags_3E;
}

/* chatbox_maskFlags_3e(r0 = bits, r5 = chatbox) -> r0 = set bits, nz from it */
Next chatbox_maskFlags_3e(void) {
    R0 = mask_chatbox_flags_3e(R0, G(Chatbox, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_ED_select_8040944 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    ED_SELECT_TILE_VRAM = 0x6017F80, /* OBJ VRAM slot of the cursor tiles */
    ED_SELECT_TILE_BYTES = 0x80,     /* size of one animation frame's tiles */
    ED_SELECT_FRAME_END = 0xFF,      /* end marker of the frame table */
    ED_SELECT_FRAME_RESTART = 1,     /* table index the animation wraps to */
    ED_SELECT_X_BACKSTEP = 6,        /* cursor sits this far left of the text position */
    ED_SELECT_LINE_HEIGHT = 0xE,     /* pixels per chatbox text line */
    ED_SELECT_Y_RAISE = 1,
    ED_SELECT_OAM_SIZE = 0x40000000, /* OAM size bits within attr0/attr1 */
    ED_SELECT_OAM_ATTR2 = 0xE3FC,    /* tile number and palette of the cursor */
    ED_SELECT_OAM_LAYER = 0,
    ED_SELECT_OAM_ORDER = 4 /* list position in the OAM queue */
};

/* The sprite queue arguments the function leaves behind for its caller. */

/* Drives one frame of the chatbox ED-select animation: streams the frame's tiles into VRAM,
 * advances the frame index (wrapping to 1 at the end) and queues the cursor sprite. */
EdSelectOamArgs chatbox_ed_select_load_frame(Chatbox *chatbox) {
    u32 tiles = (dword_80409B2.unk_00[chatbox->SelectCursorFrame] << 7) + A_chatboxEdSelectTileGFX_86A48C0;
    queue_eight_word_transfer(tiles, ED_SELECT_TILE_VRAM, ED_SELECT_TILE_BYTES);

    u32 column_offset = chatbox->Unk_94;
    u32 x = chatbox->TileBufferOffset + column_offset - ED_SELECT_X_BACKSTEP;
    u32 y = chatbox->PrintLine * ED_SELECT_LINE_HEIGHT + chatbox->CursorY - ED_SELECT_Y_RAISE;

    /* Advance the frame counter, wrapping when the next table entry is the end marker. */
    u32 next_frame = chatbox->SelectCursorFrame + 1;
    if (dword_80409B2.unk_00[next_frame] == ED_SELECT_FRAME_END) {
        next_frame = ED_SELECT_FRAME_RESTART;
        (void)dword_80409B2.unk_00_u16; /* read by the game, value unused */
    }
    chatbox->SelectCursorFrame = next_frame;

    u32 attr01 = (x << 16) | y | ED_SELECT_OAM_SIZE;
    EdSelectOamArgs args = {ED_SELECT_OAM_ATTR2, ED_SELECT_OAM_LAYER, ED_SELECT_OAM_ORDER};
    queue_sprite_oam_entry(attr01, args.attr2, args.layer, args.order);
    return args;
}

Next chatbox_ED_select_8040944(void) {
    EdSelectOamArgs args = chatbox_ed_select_load_frame(G(Chatbox, R5));
    R2 = args.layer;
    RETURN_TO_CALLER();
}

/* ── chatbox_80409C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_chatbox_80409C8(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Queue the chatbox tile graphics (0x80 bytes) for transfer to VRAM at 0x06017F80. */
#define CHATBOX_TILE_VRAM_DEST 0x6017F80u
#define CHATBOX_TILE_BYTES     0x80u

static void queue_chatbox_tile_graphics(void) {
    call_QueueEightWordAlignedGFXTransfer_chatbox_80409C8(A_chatboxTileGraphics_86A4A40, CHATBOX_TILE_VRAM_DEST,
                                                          CHATBOX_TILE_BYTES);
}

/* chatbox_80409C8: no inputs, no outputs. */
Next chatbox_80409C8(void) {
    queue_chatbox_tile_graphics();
    RETURN_TO_CALLER();
}

/* ── chatbox_80409E0 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* chatbox_80409E0: animate the choice cursor and place its two OAM sprites.
 * Upload the cursor tile for the current blink frame, place the two cursor sprites
 * from the cursor's text position and line, then advance the blink frame. */

#define CURSOR_TILE_VRAM_DEST 0x6017F80 /* VRAM destination of the cursor tile */
#define CURSOR_TILE_SIZE      0x80
#define CURSOR_ANIM_END       0xFF   /* blink table terminator: restart the cycle at frame 1 */
#define CURSOR_OAM_FLAGS      0x8000 /* OR'd into attr0/1 of both cursor sprites */
#define CURSOR_OAM_ATTR2_LEFT 0xE3FC
/* The literal word of the second sprite: low half 0xE3FE is the attribute; the high half is
 * the bytes that follow the function in ROM. Kept whole, as the game passes it. */
#define CURSOR_OAM_ATTR2_RIGHT 0xB550E3FEu

enum {
    CURSOR_X_MARGIN = 4,            /* added to the text position to get the cursor X */
    CURSOR_LAST_CHOICE_X_SHIFT = 7, /* extra X when the last choice is highlighted */
    CURSOR_LINE_HEIGHT = 14,        /* Y step per printed line */
    CURSOR_Y_RAISE = 2,
    CURSOR_RIGHT_X_OFFSET = 8,         /* second sprite, relative to the first */
    CURSOR_RIGHT_X_OFFSET_LAST = 0x12, /* same, on the last choice */
    CURSOR_OAM_LAYER = 0,
    CURSOR_OAM_ORDER = 1,
};

static u32 last_choice_index(Chatbox *chatbox) {
    return chatbox->ChoiceSlotCount - 1;
}

void update_choice_cursor(Chatbox *chatbox) {
    u32 frame = chatbox->SelectCursorFrame;
    u32 animValue = byte_8040A80.unk_00[frame];
    u32 cursorX;
    u32 cursorY;
    u32 packedPos;
    u32 rightOffset;
    u32 nextFrame;
    u32 next;

    /* Upload the cursor tile for the current blink frame. */
    queue_eight_word_transfer(A_chatboxTileGraphics_86A4A40 + (animValue << 7), CURSOR_TILE_VRAM_DEST,
                              CURSOR_TILE_SIZE);

    /* X: text position plus a margin, shifted further on the last choice. */
    cursorX = chatbox->TileBufferOffset + chatbox->TextScriptCharIdx + CURSOR_X_MARGIN;
    if (chatbox->ChoiceCursorPos == last_choice_index(chatbox)) {
        cursorX += CURSOR_LAST_CHOICE_X_SHIFT;
    }

    /* Y: printed line and cursor Y. X goes in the high half-word. */
    cursorY = chatbox->PrintLine * CURSOR_LINE_HEIGHT + chatbox->CursorY - CURSOR_Y_RAISE;
    packedPos = (cursorX << 16) | cursorY;

    /* First sprite: the cursor at the packed position. */
    queue_sprite_oam_entry(packedPos | CURSOR_OAM_FLAGS, CURSOR_OAM_ATTR2_LEFT, CURSOR_OAM_LAYER, CURSOR_OAM_ORDER);

    /* Second sprite: to the right of the first, farther out on the last choice. */
    rightOffset = CURSOR_RIGHT_X_OFFSET;
    if (chatbox->ChoiceCursorPos == last_choice_index(chatbox)) {
        rightOffset = CURSOR_RIGHT_X_OFFSET_LAST;
    }
    queue_sprite_oam_entry((packedPos + (rightOffset << 16)) | CURSOR_OAM_FLAGS, CURSOR_OAM_ATTR2_RIGHT,
                           CURSOR_OAM_LAYER, CURSOR_OAM_ORDER);

    /* Advance the blink frame (re-read after the sprite calls). The terminator
     * entry ends the cycle: restart at frame 1 and report the halfword at the table start. */
    nextFrame = chatbox->SelectCursorFrame + 1;
    next = byte_8040A80.unk_00[nextFrame];
    if (next == CURSOR_ANIM_END) {
        nextFrame = 1;
        next = byte_8040A80.unk_00_u16;
    }
    chatbox->SelectCursorFrame = nextFrame;
}

Next chatbox_80409E0(void) {
    update_choice_cursor(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_8040A9A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_chatbox_8040A9A(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Cursor animation constants for the chatbox select cursor. */
#define CHATBOX_CURSOR_GFX_DEST_VRAM   0x6017F80u  /* VRAM destination for the cursor tiles */
#define CHATBOX_CURSOR_GFX_SIZE        0x80u       /* bytes copied per cursor frame */
#define CHATBOX_CURSOR_FRAME_END       0xFFu       /* terminator in the frame table */
#define CHATBOX_CURSOR_COLUMN_GAP      4           /* added to the character position for x */
#define CHATBOX_CURSOR_ROW_STRIDE      14u         /* screen rows per box graphics step */
#define CHATBOX_CURSOR_ROW_RAISE       2           /* subtracted from the line position for y */
#define CHATBOX_OAM_ATTR0_FLAG         0x8000u     /* attr0 bit set on both cursor sprites */
#define CHATBOX_OAM_ATTR1_LEFT         0xE3FCu     /* attr1 of the left cursor sprite */
#define CHATBOX_OAM_ATTR1_RIGHT        0xB520E3FEu /* attr1 of the right cursor sprite */
#define CHATBOX_RIGHT_SPRITE_X_SPACING 0x160000u   /* x distance (<<16) to the right sprite */

/* Packed screen position (x << 16 | y) of the select cursor. */
static u32 chatbox_cursor_screen_pos(Chatbox *chatbox) {
    u32 tile_column = chatbox->TileBufferOffset + chatbox->TextScriptCharIdx + CHATBOX_CURSOR_COLUMN_GAP;
    u32 row = chatbox->PrintLine * CHATBOX_CURSOR_ROW_STRIDE + chatbox->CursorY - CHATBOX_CURSOR_ROW_RAISE;
    return (tile_column << 16) | row;
}

/* Uploads the current cursor frame's tiles, queues its two sprites, and advances the
 * animation frame (wrapping back to 1 at the table terminator). Returns the new frame. */
static u32 draw_chatbox_cursor_and_advance_frame(Chatbox *chatbox) {
    u8 *frame_table = word_8040B20;
    u32 frame = chatbox->SelectCursorFrame;

    /* Upload this frame's cursor tiles. */
    u32 gfx_src = A_chatboxTileGraphics_86A4A40 + (frame_table[frame] << 7);
    call_QueueEightWordAlignedGFXTransfer_chatbox_8040A9A(gfx_src, CHATBOX_CURSOR_GFX_DEST_VRAM,
                                                          CHATBOX_CURSOR_GFX_SIZE);

    /* Queue the left and right cursor sprites. */
    u32 pos = chatbox_cursor_screen_pos(chatbox);
    queue_sprite_oam_entry(pos | CHATBOX_OAM_ATTR0_FLAG, CHATBOX_OAM_ATTR1_LEFT, 0, 1);
    queue_sprite_oam_entry((pos + CHATBOX_RIGHT_SPRITE_X_SPACING) | CHATBOX_OAM_ATTR0_FLAG, CHATBOX_OAM_ATTR1_RIGHT, 0,
                           1);

    /* Advance the animation frame; wrap to 1 when the next entry is the terminator. */
    u32 next_frame = chatbox->SelectCursorFrame + 1;
    if (frame_table[next_frame] == CHATBOX_CURSOR_FRAME_END) {
        next_frame = 1;
    }
    chatbox->SelectCursorFrame = next_frame;
    return next_frame;
}

/* chatbox_8040A9A: r5 = chatbox -> r2 = new cursor frame */
Next chatbox_8040A9A(void) {
    R2 = draw_chatbox_cursor_and_advance_frame(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_loadMugshotPortrait_8040B3A ── */
/* Fixed values of the chatbox's mugshot sprite. */
enum {
    CHATBOX_SPRITE_OFFSET = 0x1F8, /* where the sprite sits inside the chatbox object */
    MUGSHOT_SPRITE_EXTRA = 3,
    MUGSHOT_SPRITE_FLAGS2 = 6,
    MUGSHOT_TILE_ATTRIBUTES = 0x3C0, /* fixed tile/attribute base */
    CHOICE_COUNT_COPIED_TO_STATE = 3 /* this choice count is copied into the sprite */
};

/* The chatbox's mugshot sprite, layout as this function uses it. */
typedef struct {
    u8 State;
    u8 pad_01[2];
    u8 SpriteFlags2;
    u8 unk_04;
    u8 pad_05[3];
    u16 TileAttributes;
    u16 SpriteExtraBytes;
    u16 X;
    u8 Y;
    u8 pad_0F[5];
    union {
        u16 unk_14;
        struct {
            u8 pad_14[1];
            u8 OamPalettePriority;
        };
    };
} MugshotSprite;

/* The chatbox object seen as the holder of its mugshot sprite. */
typedef struct {
    u8 pad_000[CHATBOX_SPRITE_OFFSET];
    MugshotSprite Sprite;
} ChatboxMugshot;

void load_mugshot_sprite(u32 mugshot_index, ObjectSprite *sprite_addr, ObjectSprite *sprite);
AnimLoadResult call_sprite_loadAnimationData_by_address(ObjectSprite *sprite);
/* generated wrapper: spriteLoadMugshot_800275A calls its typed function load_mugshot_sprite directly (C values, no guest registers) */
static inline void call_loadMugshotGraphics(u32 mugshotId, u32 attr01, ObjectSprite *spriteObj) {
    load_mugshot_sprite(mugshotId, spriteObj, spriteObj);
}

/* Set up the chatbox's sprite to show a character mugshot: load the portrait
 * graphics, reset the sprite's state fields and point it at the mugshot's
 * animation data. Returns what loading the animation leaves. */
static AnimLoadResult showMugshotInChatbox(u32 mugshotId, u32 attr01, Chatbox *chatbox) {
    MugshotSprite *sprite = &((ChatboxMugshot *)chatbox)->Sprite;

    call_loadMugshotGraphics(mugshotId, attr01, (ObjectSprite *)sprite);

    sprite->unk_04 = attr01;
    sprite->SpriteExtraBytes = MUGSHOT_SPRITE_EXTRA;
    sprite->State = 0; /* sprite state: idle */
    sprite->SpriteFlags2 = MUGSHOT_SPRITE_FLAGS2;
    sprite->unk_14 = 0;

    /* If the chatbox already has this choice count, carry it over. */
    u8 choiceCount = chatbox->ChoiceNumOptions;
    if (choiceCount == CHOICE_COUNT_COPIED_TO_STATE) {
        sprite->State = choiceCount;
    }

    /* The mugshot's palette bank goes in the upper bits of the palette byte. */
    sprite->OamPalettePriority = chatbox->MugshotPaletteBank << 4;
    AnimLoadResult frame = call_sprite_loadAnimationData_by_address((ObjectSprite *)sprite);

    sprite->TileAttributes = MUGSHOT_TILE_ATTRIBUTES;
    sprite->X = chatbox->MugshotX;
    sprite->Y = chatbox->MugshotY;
    return frame;
}

/* chatbox_loadMugshotPortrait_8040B3A(r0 = mugshotId, r1 = attr01, r4 = unused, r5 = chatbox)
 * -> r2 r3 (as the animation loader leaves them) r7 (r4/r5 preserved) */
Next chatbox_loadMugshotPortrait_8040B3A(void) {
    u32 return_address = LR;
    u32 chatbox_address = R5;
    AnimLoadResult frame = showMugshotInChatbox(R0, R1, G(Chatbox, chatbox_address));
    R2 = frame.sum, R3 = frame.subframe;
    R5 = chatbox_address; /* the original restores r5; r7 ends up pointing at the chatbox */
    R7 = chatbox_address;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_8040B8C ── */
/* Chatbox mugshot fade filter step + sprite render sequence.
 * Original saves r4/r5/r6 via push/pop; the adapter takes care of that. */

#define FLAG_MUGSHOT_ACTIVE 2
#define FLAG_UNK_0004       4
#define FLAG_UNK_0008       8
#define FILTER_DEC          0x421
#define FILTER_INC          0x842
#define OPEN_STATE_OFFSET   oChatbox_OpenState_10
#define FILTER_OFFSET       oChatbox_MugshotColorFilter_40
#define PALETTE_IDX_OFFSET  oChatbox_MugshotPaletteIdx
#define CUR_FRAME_OFFSET    0x1F2
#define PREV_FRAME_OFFSET   0x1F3
#define ANIM_ID_OFFSET      0x1F0
#define SPRITE_BASE_OFFSET  0x1F8
#define SPRITE_ANIM_ID_SLOT 0
#define SPRITE_PALETTE_SLOT 4
#define SPRITE_FILTER_HWORD 6

/* register form: chatbox_maskFlags_3e (no typed C interface) returns Z set when mask is unset */
static bool flag_3e_is_set(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_maskFlags_3e);
    return !ZERO_FLAG();
}

/* register form: chatbox_clearFlags_3e (no typed C interface), r1 = companion value */
static void flag_3e_clear(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_clearFlags_3e);
}

/* register form: sprite_render_sequence chains several sprite helpers that thread register
 * state between calls. Reproduces the original sequence exactly. */
static void sprite_render_sequence(u32 chatbox, u32 sprite_ptr, u32 orig_filter) {
    /* store palette index into the sprite header */
    ST8(sprite_ptr + SPRITE_PALETTE_SLOT, LD8(chatbox + PALETTE_IDX_OFFSET));

    u32 cur = LD8(chatbox + CUR_FRAME_OFFSET);
    u32 prev = LD8(chatbox + PREV_FRAME_OFFSET);
    if (cur != prev) {
        ST8(chatbox + PREV_FRAME_OFFSET, (u8)cur);
        ST8(sprite_ptr + SPRITE_ANIM_ID_SLOT, LD8(chatbox + ANIM_ID_OFFSET));
        R5 = sprite_ptr;
        GUEST_CALL(sprite_loadAnimationData_spritePtrProvidedDirectly);
    }

    R5 = sprite_ptr;
    GUEST_CALL(sprite_chatbox_80026D6);

    ST16(sprite_ptr + SPRITE_FILTER_HWORD, (u16)orig_filter);

    R5 = sprite_ptr;
    GUEST_CALL(sprite_loadPalette_8002818);

    R5 = sprite_ptr;
    GUEST_CALL(sprite_loadAnimFrameTiles_8002874);

    R0 = 0;
    R1 = 3;
    R5 = sprite_ptr;
    GUEST_CALL(sprite_queueFramePiecesViaSub_8002694);
}

/* chatbox_update_mugshot: drive one step of the mugshot fade and render the sprite. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void chatbox_update_mugshot_inner(Chatbox *chatbox) {
    if (!flag_3e_is_set(FLAG_MUGSHOT_ACTIVE)) {
        return;
    }

    if (!flag_3e_is_set(0x100)) {
        if (LD8((u32)(uintptr_t)chatbox + OPEN_STATE_OFFSET) != 3) {
            return;
        }
    }

    u32 orig_filter = LD32((u32)(uintptr_t)chatbox + FILTER_OFFSET);
    u32 adjusted = orig_filter;

    if (flag_3e_is_set(FLAG_UNK_0004)) {
        s32 dec = orig_filter - FILTER_DEC;
        if (dec < 0) {
            adjusted = 0;
            flag_3e_clear(FLAG_UNK_0004);
        } else {
            adjusted = dec;
        }
        ST32((u32)(uintptr_t)chatbox + FILTER_OFFSET, adjusted);
    } else if (flag_3e_is_set(FLAG_UNK_0008)) {
        u32 inc = orig_filter + FILTER_INC;
        adjusted = inc;
        u32 low5 = inc & 0x1F;
        if (low5 >= 6) {
            flag_3e_clear(FLAG_UNK_0008 | FLAG_MUGSHOT_ACTIVE);
        }
        ST32((u32)(uintptr_t)chatbox + FILTER_OFFSET, adjusted);
    }

    Rec_load_anim_frame_tiles_obj *sprite_ptr =
        G(Rec_load_anim_frame_tiles_obj, (u32)(uintptr_t)chatbox + SPRITE_BASE_OFFSET);
    sprite_render_sequence((u32)(uintptr_t)chatbox, (u32)(uintptr_t)sprite_ptr, orig_filter);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void chatbox_update_mugshot(Chatbox *chatbox) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)chatbox;
    chatbox_update_mugshot_inner(chatbox);
    R5 = kept_r5;
}

Next chatbox_8040B8C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    chatbox_update_mugshot(G(Chatbox, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── chatbox_8040C44 ── */
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);

enum {
    STEP_EVERY_CHAR_FLAG = 0x10, /* chatbox flag: every character steps the text state */

    STEPPING_CHAR = 0x25,         /* single character that steps the text state */
    STEPPING_RANGE_FIRST = 0x40,  /* first character of the stepping range */
    ADVANCING_RANGE_FIRST = 0x59, /* first character of the advancing range */
    STEPPING_TAIL_FIRST = 0x5D,   /* this character and all above it step */

    TEXT_STATE_LOWERED = 1, /* what the replaced state turns into when stepping */
    TEXT_STATE_REPLACED = 2,
    TEXT_STATE_FINISHED = 3, /* a finished chat is left alone */

    AUTO_ADVANCE_OFF = 0,
    AUTO_ADVANCE_ON = 1,

    TEXT_ADVANCE_OFFSET = 0x1F0 /* position of the text-advance bytes in the chatbox */
};

/* Text-advance bytes of the chatbox, layout as this function uses it. */
typedef struct {
    u8 pad_00[TEXT_ADVANCE_OFFSET];
    u8 NextState;
    u8 CurState;
    u8 AutoAdvance;
} ChatboxTextAdvance;

typedef struct {
    u32 fieldOffset; /* offset of the next-state byte, left behind for the caller */
    u32 leftover;    /* previous next state if stepping, else the value passed in */
} ChatboxCharResult;

/* Chatbox character handler: decides from the current character whether the text
 * keeps auto-advancing or the text-advance state is stepped. */
static ChatboxCharResult handle_chatbox_char(s32 character, Chatbox *chatbox, u32 leftover) {
    ChatboxTextAdvance *text = (ChatboxTextAdvance *)chatbox;
    ChatboxCharResult result;
    bool stepping;

    result.fieldOffset = TEXT_ADVANCE_OFFSET;

    if (mask_chatbox_flags_3e(STEP_EVERY_CHAR_FLAG, chatbox) != 0) {
        stepping = true;
    } else if (character == 0 || character == STEPPING_CHAR) {
        stepping = true;
    } else if (character < STEPPING_RANGE_FIRST) {
        stepping = false;
    } else if (character < ADVANCING_RANGE_FIRST) {
        stepping = true;
    } else {
        stepping = character >= STEPPING_TAIL_FIRST;
    }

    if (stepping) {
        /* Stop auto-advancing and step the state, unless the chat is finished. */
        text->AutoAdvance = AUTO_ADVANCE_OFF;
        u8 state = text->CurState;
        if (state == TEXT_STATE_REPLACED) {
            state = TEXT_STATE_LOWERED;
        }
        u8 previousNext = text->NextState;
        if (previousNext != TEXT_STATE_FINISHED) {
            text->NextState = state;
        }

        result.leftover = previousNext;
    } else {
        /* Keep advancing: the current state carries over. */
        text->AutoAdvance = AUTO_ADVANCE_ON;
        text->NextState = text->CurState;

        result.leftover = leftover;
    }
    return result;
}

Next chatbox_8040C44(void) {
    ChatboxCharResult result = handle_chatbox_char((s32)R1, G(Chatbox, R5), R3);
    R2 = result.fieldOffset;
    R3 = result.leftover;
    RETURN_TO_CALLER();
}

/* ── chatbox_advanceNextState_8040C9C ── */
/* Tail of the chatbox work area, layout as this function uses it (not described by Chatbox). */
typedef struct {
    u8 pad_000[0x1F0];
    u8 NextState; /* 0x1F0 */
    u8 unk_1F1;
    u8 NextSubStep; /* 0x1F2: cleared when the state restarts */
} ChatboxNextStateRecord;

enum {
    NEXT_STATE_IDLE = 0,    /* holds */
    NEXT_STATE_RESTART = 1, /* where an interrupted state resumes */
    NEXT_STATE_WAIT = 3     /* holds */
};

/* Next states other than idle and wait restart at state 1 with the byte at 0x1F2 cleared.
 * The original also reads the byte at 0x1F1 but overwrites the result without
 * using it, so that read is dropped here. */
static void chatbox_advance_next_state(Chatbox *chatbox) {
    ChatboxNextStateRecord *work = (ChatboxNextStateRecord *)chatbox;
    u8 state = work->NextState;
    u8 next_state = state;

    if (state != NEXT_STATE_IDLE && state != NEXT_STATE_WAIT) {
        work->NextSubStep = 0;
        next_state = NEXT_STATE_RESTART;
    }
    work->NextState = next_state;
}

/* chatbox_advanceNextState_8040C9C(r5 = chatbox) -> nothing (r0, r1 restored by the original's pop) */
Next chatbox_advanceNextState_8040C9C(void) {
    /* The original's push/pop of r0, r1, lr is not reproduced: r0 and r1 end unchanged. */
    chatbox_advance_next_state(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_8040CD0 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    CHATBOX_ICON_SLOTS = 4,
    ICON_ROW_HEIGHT = 14, /* pixels from one text row to the next */
    ICON_ROW_RISE = 4,    /* the icon starts this many pixels above its text row */
    ICON_LAYER = 0,
    ICON_ORDER = 4
};

/* The icons shown next to the chatbox's text, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1D6];
    u16 IconCount;
    u32 IconX[CHATBOX_ICON_SLOTS];
    u8 IconRow[CHATBOX_ICON_SLOTS];
    u8 IconKind[CHATBOX_ICON_SLOTS];
} ChatboxIcons;

/* One kind of icon: its sprite, and the tiles and palette it needs. */
typedef struct {
    u32 Attr01;
    u32 Attr2;
    u32 TilesSource, TilesDest, TilesSize;
    u32 PaletteSource, PaletteDest, PaletteSize;
} ChatboxIconGfx;

#define CHATBOX_ICON_GFX ((const ChatboxIconGfx *const *)(uintptr_t)A_off_8045DD4)

/* Draw the icons that stand next to the text. */
void draw_chatbox_icons(const Chatbox *chatbox) {
    const ChatboxIcons *icons = (const ChatboxIcons *)chatbox;

    for (s32 i = icons->IconCount - 1; i >= 0; i--) {
        const ChatboxIconGfx *gfx = CHATBOX_ICON_GFX[icons->IconKind[i]];

        queue_eight_word_transfer(gfx->TilesSource, gfx->TilesDest, gfx->TilesSize);
        queue_eight_word_transfer(gfx->PaletteSource, gfx->PaletteDest, gfx->PaletteSize);

        u32 y = icons->IconRow[i] * ICON_ROW_HEIGHT + chatbox->CursorY - ICON_ROW_RISE;
        u32 x = icons->IconX[i] + chatbox->Unk_94;
        queue_sprite_oam_entry(gfx->Attr01 | y | (x << 16), gfx->Attr2, ICON_LAYER, ICON_ORDER);
    }
}

/* chatbox_8040CD0(r5 = chatbox) */
Next chatbox_8040CD0(void) {
    draw_chatbox_icons(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_8040D5C ── */
enum { CHATBOX_DIGIT_STARTED_MASK = 0xF };

ChatDigitStep chatbox_digit_step(u32 digit_index, u32 value, u32 started_flags) {
    ChatDigitStep out;
    u32 divisor;
    u32 quotient = 0;
    u32 remainder = value;
    bool forced;

    /* Always display the units digit. */
    if (digit_index == 1) {
        started_flags = 1;
    }

    divisor = byte_8040D98[digit_index - 1];

    /* Count whole place values, then undo the subtraction that went negative. */
    do {
        remainder -= divisor;
        quotient++;
    } while ((s32)remainder >= 0);
    remainder += divisor;
    quotient--;

    out.remainder = remainder;
    forced = (started_flags & CHATBOX_DIGIT_STARTED_MASK) != 0;

    if (!forced && quotient == 0) {
        /* Leave leading zeros blank until the number starts. */
        out.tile = 0;
        out.started = started_flags;
    } else {
        out.tile = quotient + 1;
        out.started = forced ? started_flags : started_flags + 1;
    }

    return out;
}

Next chatbox_8040D5C(void) {
    ChatDigitStep step = chatbox_digit_step(R0, R1, R7);
    R0 = step.tile;
    R1 = step.remainder;
    R7 = step.started;
    RETURN_TO_CALLER();
}

/* ── chatbox_8040DBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_chatbox_8040DBC(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* chatbox_8040DBC: clears the 14 rows of the chatbox text buffer.
 * Each row is CHATBOX_ROW_STRIDE bytes after the previous one, and
 * CHATBOX_ROW_BYTES bytes at each row are zeroed by word.
 * All argument and scratch values are restored to their entry values on return. */

#define CHATBOX_TEXT_BUFFER A_unk_200BEA0
#define CHATBOX_ROW_COUNT   14
#define CHATBOX_ROW_STRIDE  0x60
#define CHATBOX_ROW_BYTES   0x40

/* The caller's values, kept unchanged across the fill calls, which clobber them. */

ChatboxCallerRegs clear_chatbox_rows(ChatboxCallerRegs saved) {
    u32 row_addr = CHATBOX_TEXT_BUFFER;

    for (u32 row = 0; row < CHATBOX_ROW_COUNT; row++) {
        call_ZeroFillByWord_chatbox_8040DBC(row_addr, CHATBOX_ROW_BYTES);
        row_addr += CHATBOX_ROW_STRIDE;
    }

    /* The original saves and restores every value it uses around the calls,
     * so the entry values are what the caller sees on return. */
    return saved;
}

Next chatbox_8040DBC(void) {
    ChatboxCallerRegs saved = clear_chatbox_rows((ChatboxCallerRegs){R0, R1, R2, R3, R4, G(Chatbox, R5)});
    R0 = saved.saved_a;
    R1 = saved.saved_b;
    R2 = saved.saved_c;
    R3 = saved.saved_d;
    R4 = saved.saved_e;
    R5 = (u32)(uintptr_t)saved.saved_f;
    RETURN_TO_CALLER();
}

/* ── chatbox_clearWorkBuffers_8040DDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum { CHATBOX_WORK_SLOT_COUNT = 14, CHATBOX_WORK_SLOT_BYTES = 0x60 };

/* Clear each chatbox script work slot. Larger fills can overlap adjacent slots. */
void clear_chatbox_work_buffers(u32 size_units) {
    /* Preserve the original unsigned overflow before halving the size. */
    u32 fill_size = (size_units << 4) >> 1;

    for (u32 slot = 0; slot < CHATBOX_WORK_SLOT_COUNT; ++slot) {
        call_ZeroFillByWord(A_unk_200BEA0 + slot * CHATBOX_WORK_SLOT_BYTES, fill_size);
    }
}

Next chatbox_clearWorkBuffers_8040DDC(void) {
    clear_chatbox_work_buffers(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_E5_nop ── */
/* chatbox_E5_nop: 08040E90-08040E98 THUMB, bn6f chatbox.s:2529
 * Script opcode E5 is a no-op that only advances the script cursor past its
 * operand byte. Returns the opcode's operand length and the advanced cursor.
 * Flags are clobbered, so none are set. */
enum {
    CHATBOX_NOP_OPERAND_LENGTH = 2 /* bytes the no-op opcode consumes after itself */
};

typedef struct {
    u32 operand_length;
    u32 script_cursor;
} ChatboxNopResult;

static ChatboxNopResult chatbox_E5_nop_body(u32 script_cursor) {
    ChatboxNopResult result;
    result.script_cursor = script_cursor + 1; /* skip the operand byte */
    result.operand_length = CHATBOX_NOP_OPERAND_LENGTH;
    return result;
}

Next chatbox_E5_nop(void) {
    ChatboxNopResult result = chatbox_E5_nop_body(R4);
    R0 = result.operand_length;
    R4 = result.script_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_E6_end ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);
u32 chatbox_hide_step(Chatbox *chatbox);
u32 clear_eflags_bits(u32 mask);

enum {
    CHATBOX_SCRIPT_ENDED = 1, /* bits of flags_3E */
    CHATBOX_KEEP_OPEN = 2,
    CHATBOX_CLOSE_LATER = 8,
    CHATBOX_HIDDEN = 0x100,
    CHATBOX_OPEN_EFLAG = 0x80,
    SCRIPT_STACK_SIZE = 8
};

/* Where the chatbox keeps the scripts that called the current one; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x140];
    u32 Callers[SCRIPT_STACK_SIZE]; /* script addresses */
} ChatboxScriptStack_chatbox_E6_end;

/* A script ends. If another script called it, that one goes on. Else the chatbox starts to
 * close, and once it is closed it is made invisible. */
static ScriptEnd chatbox_end_script(Chatbox *chatbox) {
    if (chatbox->TextScriptDepth != 0) {
        u32 depth = --chatbox->TextScriptDepth;
        const u32 *caller = &((const ChatboxScriptStack_chatbox_E6_end *)chatbox)->Callers[depth];
        return (ScriptEnd){true, *caller, (uintptr_t)caller - (uintptr_t)chatbox, depth * sizeof(*caller)};
    }

    chatbox_set_flags(CHATBOX_SCRIPT_ENDED, chatbox);

    bool closed;
    if (mask_chatbox_flags_3e(CHATBOX_HIDDEN, chatbox) == 0) {
        closed = chatbox_hide_step(chatbox) != 0;
    } else {
        closed = mask_chatbox_flags_3e(CHATBOX_KEEP_OPEN, chatbox) == 0;
        if (!closed) {
            chatbox_set_flags(CHATBOX_CLOSE_LATER, chatbox);
        }
    }

    if (closed) {
        clear_eflags_bits(CHATBOX_OPEN_EFLAG);
        chatbox->Visible = 0;
        chatbox->CommandState = 0;
    }
    return (ScriptEnd){0};
}

/* chatbox_E6_end(r5 = chatbox) -> r0 = 1 with r1, r2, r4 if a calling script goes on, else 0; flags */
Next chatbox_E6_end(void) {
    ScriptEnd end = chatbox_end_script(G(Chatbox, R5));
    R1 = set_or_kept(end.resumed, end.stack_offset, R1);
    R2 = set_or_kept(end.resumed, end.stack_index_bytes, R2);
    R4 = set_or_kept(end.resumed, end.script, R4);
    R0 = end.resumed;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_E7_buttonhalt ── */
/* Flag bits managed by chatbox_setflags_3e / chatbox_clearFlags_3e */
#define FLAGS_3E_UNK_0400_chatbox_E7_buttonhalt 0x0400
#define FLAGS_3E_UNK_0020                       0x0020
#define FLAGS_3E_UNK_0001_chatbox_E7_buttonhalt 0x0001

/* Joypad bits, as stored in the chatbox's JoypadUp / JoypadHeld fields */
#define JOYPAD_A   0x0001
#define JOYPAD_B   0x0002
#define JOYPAD_ANY 0x03FF

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);

enum {
    BUTTONHALT_START = 0,      /* first frame of the pause */
    BUTTONHALT_COUNTDOWN = 1,  /* buttons not yet armed */
    BUTTONHALT_WAIT_INPUT = 2, /* waiting for a button */

    BUTTON_ARM_DELAY_FRAMES = 5,
    HOLD_B_SKIP_COUNT = 10,     /* counter value at which holding B confirms */
    BUTTONHALT_COMMAND_SIZE = 2 /* opcode and operand byte */
};

typedef struct {
    u32 script_advance; /* script bytes consumed: non-zero once the wait is over */
    u32 script_byte;    /* operand byte once the wait is active, else the value passed in */
} ButtonHaltResult;

/* Script opcode E7: pause the script until the player confirms with a button.
 *
 * self is the chatbox and script points at the opcode; the byte after it
 * selects which buttons confirm: 0 means A or B, anything else means any
 * button.  The first few frames only run the BoxYX counter down (so the
 * button that advanced the previous line is not still held), then a newly
 * pressed button -- or holding B until the counter climbs high enough -- ends
 * the pause and consumes the two opcode bytes. */
static ButtonHaltResult chatbox_buttonhalt(Chatbox *self, const u8 *script, u32 prev_script_byte) {
    ButtonHaltResult out = {0, prev_script_byte};
    bool confirmed = false;
    u16 counter;
    u16 confirm_buttons;

    /* Mark the box as waiting: 0x400 stays for the whole command, 0x21 only
     * while the wait is still running. */
    chatbox_set_flags(FLAGS_3E_UNK_0400_chatbox_E7_buttonhalt, self);
    chatbox_set_flags(FLAGS_3E_UNK_0020 | FLAGS_3E_UNK_0001_chatbox_E7_buttonhalt, self);
    self->SubState = 0;

    switch (self->CommandState) {
    case BUTTONHALT_WAIT_INPUT:
        break;

    case BUTTONHALT_COUNTDOWN: /* arm the buttons once the count runs out */
        counter = self->WaitTimer;
        if (counter == 0) {
            self->CommandState = BUTTONHALT_WAIT_INPUT;
            break;
        }
        self->WaitTimer = counter - 1;
        return out;

    default: /* first frame of the pause */
        self->WaitTimer = BUTTON_ARM_DELAY_FRAMES;
        self->CommandState = BUTTONHALT_COUNTDOWN;
        return out;
    }

    out.script_byte = script[1];
    confirm_buttons = out.script_byte != 0 ? JOYPAD_ANY : JOYPAD_A | JOYPAD_B;

    if (self->JoypadPressed & confirm_buttons) {
        confirmed = true;
    } else if (self->JoypadHeld & JOYPAD_B) {
        /* holding B ends the pause once the counter climbs high enough */
        counter = self->WaitTimer;
        if (counter >= HOLD_B_SKIP_COUNT) {
            confirmed = true;
        } else {
            self->WaitTimer = counter + 1;
        }
    }

    if (confirmed) {
        chatbox_clear_flags(FLAGS_3E_UNK_0020 | FLAGS_3E_UNK_0001_chatbox_E7_buttonhalt, self);
        self->CommandState = BUTTONHALT_START;
        self->WaitTimer = 0;
        self->ScriptYieldFlag = 1;
        out.script_advance = BUTTONHALT_COMMAND_SIZE;
    }
    return out;
}

/* 0x08040EF4: (&self@r5, char *script@r4) -> r0 (always 0), r2, r4 */
Next chatbox_E7_buttonhalt(void) {
    ButtonHaltResult out = chatbox_buttonhalt(G(Chatbox, R5), G(const u8, R4), R2);
    R0 = 0; /* the original leaves r0 = 0 on every exit path */
    R2 = out.script_byte;
    R4 += out.script_advance;
    RETURN_TO_CALLER();
}

/* ── chatbox_E8_msgbox ── */
/* register form: the jump table dispatch (GUEST_CALL_ADDR) and post-call stride
 * advance read/modify R0 and R4 directly; these registers are set up for the callee
 * and modified by it, which cannot be expressed in plain typed C. */
static u32 msgbox_run(Rec_msgbox_run_r4_in *r4_in, u32 r5_in) {
    u32 cmd = LD8((u32)(uintptr_t)r4_in + 1);
    u32 r3_pre;

    if (cmd >= 0x10) {
        ST8(r5_in + 0x1D2, 6);
        r3_pre = 6;
    } else if (cmd >= 0xC) {
        ST8(r5_in + 0x1D2, 5);
        r3_pre = 5;
    } else if (cmd >= 8) {
        ST8(r5_in + 0x1D2, 4);
        r3_pre = 4;
    } else if (cmd <= 3) {
        ST8(r5_in + 0x1D2, 0);
        r3_pre = 0;
    } else {
        u32 state = LD8((u32)(uintptr_t)r4_in + 2);
        ST8(r5_in + 0x1D2, state);
        u32 idx = LD8((u32)(uintptr_t)r4_in + 3);
        if (idx != 0xFF) {
            Rec_byte_8045DCC *entry = G(Rec_byte_8045DCC, A_byte_8045DCC + (idx << 2));
            ST8(r5_in + oChatbox_IconX, LD16((u32)(uintptr_t)entry));
            ST8(r5_in + oChatbox_CursorX, LD16((u32)(uintptr_t)entry + 2));
            r3_pre = idx << 2;
        } else {
            r3_pre = 0xFF;
        }
    }

    R4 = (u32)(uintptr_t)r4_in;
    R5 = r5_in;
    R1 = cmd;
    R2 = 0x1D2;
    R3 = r3_pre;
    R1 <<= 2;
    GUEST_CALL_ADDR(LD32(A_chatbox_EB_msgboxJumpTable + R1));

    if (R0) {
        u32 stride = LD8(0x0804102C + LD8(R4 + 1));
        R4 = R4 + stride;
        R0 = 0x0804102C;
    }
    return R0;
}

Next chatbox_E8_msgbox(void) {
    R0 = msgbox_run(G(Rec_msgbox_run_r4_in, R4), R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_stepOpenAnimation_804103E ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);

enum {
    CHATBOX_FLAG_OPEN_TICK = 0x1,         /* set on every tick, cleared once the box has finished opening */
    CHATBOX_FLAG_HOLDS_FINISH = 0x4,      /* while set, an open box is not reported as finished */
    CHATBOX_FLAG_DROPPED_OPENING = 0x100, /* cleared on every tick before the box is fully open */
    CHATBOX_OPEN_STATE_FULL = 3           /* open state of a fully open box */
};

typedef struct {
    u32 finished;
    u32 target_state;
} ChatboxOpenStep;

/* A fully open box finishes its opening unless the finish is being held back.
 * Returns 1 when it finished, else 0. */
static u32 chatbox_try_finish_open(Chatbox *chatbox) {
    if (mask_chatbox_flags_3e(CHATBOX_FLAG_HOLDS_FINISH, chatbox) != 0) {
        return 0;
    }
    chatbox_clear_flags(CHATBOX_FLAG_OPEN_TICK, chatbox);
    return 1;
}

/* Advance the chatbox open animation by one tick: count BoxY down to zero, then step the
 * open state, until the box is fully open. `finished` is 1 on the tick the opening completes.
 * `target_state` becomes the fully open state on a tick that steps the open state, and
 * otherwise stays as passed in. */
static ChatboxOpenStep chatbox_step_open_animation(Chatbox *chatbox, u32 target_state) {
    ChatboxOpenStep step;
    step.finished = 0;
    step.target_state = target_state;

    chatbox_set_flags(CHATBOX_FLAG_OPEN_TICK, chatbox);

    if (chatbox->OpenState_10 == CHATBOX_OPEN_STATE_FULL) {
        step.finished = chatbox_try_finish_open(chatbox);
        return step;
    }

    chatbox_clear_flags(CHATBOX_FLAG_DROPPED_OPENING, chatbox);

    u8 box_y = chatbox->BoxY;
    if (box_y != 0) {
        chatbox->BoxY = box_y - 1;
        return step;
    }

    u8 open_state = chatbox->OpenState_10;
    if (open_state == 0) {
        open_state = chatbox->OpenState_10; /* the original reads it again here */
    }
    open_state++;
    chatbox->OpenState_10 = open_state;

    step.target_state = CHATBOX_OPEN_STATE_FULL;
    if (open_state == CHATBOX_OPEN_STATE_FULL) {
        step.finished = chatbox_try_finish_open(chatbox);
        return step;
    }

    chatbox->BoxY = 0;
    return step;
}

Next chatbox_stepOpenAnimation_804103E(void) {
    ChatboxOpenStep step = chatbox_step_open_animation(G(Chatbox, R5), R2);
    R0 = step.finished;
    R2 = step.target_state;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041090 ── */
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_8041090(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

void chatbox_clear_buffers(Chatbox *chatbox_addr);
/* generated wrapper: chatbox_resetAndClearBuffers_8045F60 calls its typed function chatbox_clear_buffers directly (C values, no guest registers) */
static inline void call_chatbox_resetAndClearBuffers_8045F60(Chatbox *chatbox_addr) {
    chatbox_clear_buffers(chatbox_addr);
}

void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

/* chatbox_8041090: per-frame step that hides the chatbox.
 * Returns 1 on the step that finds the box fully closed, else 0. */
u32 chatbox_hide_step(Chatbox *chatbox) {
    u8 boxY;
    u8 openState;

    /* Nothing to do once the hide flag is set */
    if (mask_chatbox_flags_3e(FLAGS_3E_HIDE_CHATBOX, chatbox) != 0) {
        return 0;
    }

    call_chatbox_setflags_3e_chatbox_8041090(FLAGS_3E_UNK_0001, chatbox);
    call_chatbox_resetAndClearBuffers_8045F60(chatbox);
    call_chatbox_setflags_3e_chatbox_8041090(FLAGS_3E_UNK_0008, chatbox);

    /* Wait while the mugshot is still active before closing */
    if (mask_chatbox_flags_3e(FLAGS_3E_MUGSHOT_ACTIVE, chatbox) != 0) {
        return 0;
    }

    /* Close the box: first shrink BoxY, then step OpenState down */
    boxY = chatbox->BoxY;
    if (boxY != 0) {
        chatbox->BoxY = boxY - 1;
        return 0;
    }

    openState = chatbox->OpenState_10;
    if (openState != 0) {
        chatbox->OpenState_10 = openState - 1;
        chatbox->BoxY = 0;
        return 0;
    }

    /* Fully closed: clear the transition flags and set the hide flag */
    chatbox->BoxY = 0;
    call_chatbox_clearFlags_3e(FLAGS_3E_UNK_0008 | FLAGS_3E_UNK_0001, chatbox);
    call_chatbox_setflags_3e_chatbox_8041090(FLAGS_3E_HIDE_CHATBOX, chatbox);
    return 1;
}

Next chatbox_8041090(void) {
    R0 = chatbox_hide_step(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_closeAndReset_80410F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_closeAndReset_80410F8(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

/* Flags cleared on close: the "window open" and "text finished" bits. */
#define CHATBOX_CLOSE_CLEAR_MASK 0x101
/* Open state after close: fully closed. */
#define CHATBOX_STATE_CLOSED 3

/* chatbox_closeAndReset_80410F8: 080410F8-0804110C THUMB, bn6f chatbox.s:2922.
 * Clears the chatbox flags (mask 0x101), marks the chatbox as closed (state 3),
 * and returns 1 in r0. Flags are not outputs; callers do not read them.
 * The flag-clear wrapper takes the chatbox's guest address, so it is passed too. */
static u32 chatbox_close_and_reset(struct Chatbox *box, Chatbox *chatboxAddr) {
    call_chatbox_clearFlags_3e_chatbox_closeAndReset_80410F8(CHATBOX_CLOSE_CLEAR_MASK, chatboxAddr);
    box->OpenState_10 = CHATBOX_STATE_CLOSED;
    return 1;
}

/* inputs: r5 (chatbox), lr. outputs: r0. preserved: r1. */
Next chatbox_closeAndReset_80410F8(void) {
    R0 = chatbox_close_and_reset(G(struct Chatbox, R5), G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_804110C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* chatbox_setflags_3e returns its new flag word in R1. Nothing reads it here and the
 * contract clobbers R1, so the typed caller does not return it. */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_804110C(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

void chatbox_clear_buffers(Chatbox *chatbox_addr);
/* generated wrapper: chatbox_resetAndClearBuffers_8045F60 calls its typed function chatbox_clear_buffers directly (C values, no guest registers) */
static inline void call_chatbox_resetAndClearBuffers_8045F60_chatbox_804110C(Chatbox *chatbox_addr) {
    chatbox_clear_buffers(chatbox_addr);
}

void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_804110C(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

/* Reset the chatbox: clear its buffers, zero its Y position and open state,
 * and leave it flagged as hidden. Always returns 1.
 * The chatbox is passed both as a typed pointer and as the guest address the
 * generated wrappers need. */
static u32 reset_and_hide_chatbox(Chatbox *chatbox, Chatbox *chatbox_addr) {
    call_chatbox_setflags_3e_chatbox_804110C(FLAGS_3E_UNK_0001, chatbox_addr);
    call_chatbox_resetAndClearBuffers_8045F60_chatbox_804110C(chatbox_addr);

    chatbox->BoxY = 0;
    chatbox->OpenState_10 = 0;

    call_chatbox_setflags_3e_chatbox_804110C(FLAGS_3E_HIDE_CHATBOX, chatbox_addr);
    call_chatbox_clearFlags_3e_chatbox_804110C(FLAGS_3E_UNK_0008, chatbox_addr);
    return 1;
}

/* chatbox_804110C(chatbox address in R5) -> result in R0.
 * R2 and R3 are left as the buffer reset leaves them. */
Next chatbox_804110C(void) {
    R0 = reset_and_hide_chatbox(G(Chatbox, R5), G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_E9_newline ── */
/* Number of lines after which the chatbox's flag path is taken instead of loading a line graphic. */
enum { CHATBOX_THIRD_LINE = 3 };

/* Offset of the "box ready" flag field, returned as the line index on the flag path. */
enum { CHATBOX_READY_FLAG_FIELD = oChatbox_Und_8C };

/* Advance the chatbox to the next line. The state byte counts lines in this box;
 * on the third line it sets the ready flag, otherwise it loads the next
 * line-graphic pointer from the table at byte_803FCE4.
 * line_index: the table index, or the ready flag field offset on the flag path.
 * table_offset: the table byte offset, or the extra argument unchanged on the flag path.
 * line_count: the incoming line counter plus one. */
typedef struct {
    u32 line_index;
    u32 table_offset;
    u32 line_count;
} ChatboxNewlineResult;

static ChatboxNewlineResult chatbox_advance_line(u32 extra_arg, u32 line_count_in, Chatbox *chatbox) {
    ChatboxNewlineResult res;
    u32 line_state = chatbox->PrintLine + 1;

    chatbox->PrintLine = line_state;
    chatbox->TileBufferOffset = 0;
    res.line_count = line_count_in + 1;

    if (line_state == CHATBOX_THIRD_LINE) {
        /* Third line: set the ready flag instead of loading a graphic pointer. */
        chatbox->Und_8C = 1;
        res.line_index = CHATBOX_READY_FLAG_FIELD;
        res.table_offset = extra_arg;
    } else {
        u32 index = line_state - 1;
        u32 offset = index << 2;
        chatbox->TextDrawBitPos = byte_803FCE4[offset / sizeof(*byte_803FCE4)];
        res.line_index = index;
        res.table_offset = offset;
    }
    return res;
}

/* chatbox_E9_newline: the adapter reads the arguments, advances the chatbox and writes the results back. */
Next chatbox_E9_newline(void) {
    ChatboxNewlineResult res = chatbox_advance_line(R3, R4, G(Chatbox, R5));
    R0 = 0;
    R2 = res.line_index;
    R3 = res.table_offset;
    R4 = res.line_count;
    RETURN_TO_CALLER();
}

/* ── chatbox_EA_flag ── */
SetEventFlagStep setEventFlagAndAdvanceCursor(u32 eventFlagId, u32 eventCursor);
ChatboxEntryAdvance clear_entry_wait_flag_and_advance(u32 wait_flag, u32 entry_address);
ChatboxFlagStep toggle_entry_flag_and_advance(u32 entry_flag_bitfield, u32 entry_ptr);
ChatboxFlagRangeResult set_chatbox_flag_range(Rec_set_chatbox_flag_range_entry *entry);
ClearedFlags clear_flag_range_from_entry(Rec_clear_flag_range_from_entry_entry *entry);
u32 chatbox_cmd_set_event_flag(const u8 *cmd, const Chatbox *chatbox, u32 *flag_address);
u32 chatbox_add_mail(u32 mail_id, u32 cursor, AddMailResult *list);
u32 chatbox_advance_word(u32 ptr);
ChatboxBbsResult chatbox_advance_cursor(u32 message_flag, u32 cursor);
ChatboxRequestResult add_request_and_advance(u32 request, u32 keptValue, u8 *keptPointer, u32 cursor);

/* What a flag command does: indices of off_8041184, in its order. */
enum {
    FLAG_COMMAND_SET,
    FLAG_COMMAND_CLEAR,
    FLAG_COMMAND_TOGGLE,
    FLAG_COMMAND_SET_RANGE,
    FLAG_COMMAND_CLEAR_RANGE,
    FLAG_COMMAND_SET_FROM_CHATBOX = 6, /* entry 5 is empty */
    FLAG_COMMAND_ADD_MAIL,
    FLAG_COMMAND_SKIP,
    FLAG_COMMAND_ADD_BBS_MESSAGE,
    FLAG_COMMAND_ADD_REQUEST
};

enum { CLEAR_FLAG_RANGE_SIZE = 5 /* bytes of that command */ };

/* One flag command of a chatbox script. */
typedef struct {
    u8 Code;
    u8 Kind;
    u8 ArgumentLow;
    u8 ArgumentHigh;
} ChatboxFlagCommand;

/* What the handlers leave besides the next command; each sets only some of them. */
typedef struct {
    u32 first, second, third;
} FlagCommandLeft;

/* Run one flag command of the script and return the address of the next command. */
static u32 run_flag_command(const ChatboxFlagCommand *command, const Chatbox *chatbox, FlagCommandLeft *left) {
    u32 cursor = (uintptr_t)command;
    u32 argument = (command->ArgumentHigh << 8) | command->ArgumentLow;

    switch (command->Kind) {
    case FLAG_COMMAND_SET: {
        SetEventFlagStep step = setEventFlagAndAdvanceCursor(argument, cursor);
        left->third = step.flagAddress;
        return step.eventCursor;
    }
    case FLAG_COMMAND_CLEAR: {
        ChatboxEntryAdvance step = clear_entry_wait_flag_and_advance(argument, cursor);
        left->third = step.flag_address;
        return step.next_entry;
    }
    case FLAG_COMMAND_TOGGLE: {
        ChatboxFlagStep step = toggle_entry_flag_and_advance(argument, cursor);
        left->third = step.flag_address;
        return step.next_entry;
    }
    case FLAG_COMMAND_SET_RANGE: {
        ChatboxFlagRangeResult range = set_chatbox_flag_range((Rec_set_chatbox_flag_range_entry *)command);
        left->second = range.flag_range.remaining;
        left->third = (uintptr_t)range.flag_range.last_byte;
        return range.next_command;
    }
    case FLAG_COMMAND_CLEAR_RANGE: {
        ClearedFlags cleared = clear_flag_range_from_entry((Rec_clear_flag_range_from_entry_entry *)command);
        left->second = cleared.remaining;
        left->third = cleared.address;
        return cursor + CLEAR_FLAG_RANGE_SIZE;
    }
    case FLAG_COMMAND_SET_FROM_CHATBOX:
        return cursor + chatbox_cmd_set_event_flag((const u8 *)command, chatbox, &left->third);
    case FLAG_COMMAND_ADD_MAIL: {
        AddMailResult list;
        u32 next = chatbox_add_mail(argument, cursor, &list);
        left->first = list.shift_index;
        left->second = A_byte_2006530;
        left->third = list.last_value;
        return next;
    }
    case FLAG_COMMAND_SKIP:
        return chatbox_advance_word(cursor);
    case FLAG_COMMAND_ADD_BBS_MESSAGE: {
        ChatboxBbsResult added = chatbox_advance_cursor(argument, cursor);
        left->second = added.message_log;
        return added.cursor;
    }
    case FLAG_COMMAND_ADD_REQUEST: {
        ChatboxRequestResult added = add_request_and_advance(argument, 0, NULL, cursor);
        left->second = added.append.blockAddr;
        return added.nextCursor;
    }
    default: /* no such command */
        return cursor;
    }
}

/* chatbox_EA_flag(r4 = script, r5 = chatbox) -> r0 = 1, r1 to r3 as the handler leaves them, r4 = next command */
Next chatbox_EA_flag(void) {
    const ChatboxFlagCommand *command = G(ChatboxFlagCommand, R4);
    FlagCommandLeft left = {command->ArgumentLow, off_8041184[command->Kind], R3};
    R4 = run_flag_command(command, G(Chatbox, R5), &left);
    R1 = left.first, R2 = left.second, R3 = left.third;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_setEventFlagAndAdvanceEventCursor_80411B0 ── */
/* Set one event (story progress) flag. */
EventFlagByte story_flag_set(u32 flag);

/* Size in bytes of one entry in the event script. */
enum { EVENT_SCRIPT_ENTRY_SIZE = 4 };

/* Set the event flag with the given id, then step the event cursor forward one event-script entry. */
SetEventFlagStep setEventFlagAndAdvanceCursor(u32 eventFlagId, u32 eventCursor) {
    EventFlagByte flagByte = story_flag_set(eventFlagId);
    SetEventFlagStep step;

    step.flagAddress = flagByte.address;
    step.eventCursor = eventCursor + EVENT_SCRIPT_ENTRY_SIZE;
    return step;
}

/* chatbox_setEventFlagAndAdvanceEventCursor_80411B0: event flag id, event cursor -> advanced event cursor.
 * R3 is taken to be the flag byte's address, as SetEventFlag leaves it. */
Next chatbox_setEventFlagAndAdvanceEventCursor_80411B0(void) {
    SetEventFlagStep step = setEventFlagAndAdvanceCursor(R0, R4);
    R3 = step.flagAddress;
    R4 = step.eventCursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC ── */
/* Size in bytes of one chatbox entry record. */
enum { CHATBOX_ENTRY_BYTES = 4 };

EventFlagByte story_flag_clear(u32 flag);

/* Clear the text-advance event flag for the current chatbox entry, then step the
 * entry pointer past its record. */
ChatboxEntryAdvance clear_entry_wait_flag_and_advance(u32 wait_flag, u32 entry_address) {
    EventFlagByte cleared = story_flag_clear(wait_flag);
    return (ChatboxEntryAdvance){entry_address + CHATBOX_ENTRY_BYTES, cleared.address};
}

/* chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC: flag and entry pointer in, advanced entry pointer out */
Next chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC(void) {
    ChatboxEntryAdvance advance = clear_entry_wait_flag_and_advance(R0, R4);
    R3 = advance.flag_address;
    R4 = advance.next_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_80411C8 ── */
EventFlagByte story_flag_toggle(u32 flag);

enum {
    CHATBOX_ENTRY_SIZE_chatbox_80411C8 = 4 /* bytes in one flag-toggle entry */
};

/* Toggle the event flag named by the entry, then step the chatbox
 * entry pointer past the entry. */
ChatboxFlagStep toggle_entry_flag_and_advance(u32 entry_flag_bitfield, u32 entry_ptr) {
    EventFlagByte toggled = story_flag_toggle(entry_flag_bitfield);
    return (ChatboxFlagStep){entry_ptr + CHATBOX_ENTRY_SIZE_chatbox_80411C8, toggled.mask, toggled.address};
}

/* chatbox_80411C8(r0 = entry flag bitfield, r4 = entry pointer) -> r4 */
Next chatbox_80411C8(void) {
    ChatboxFlagStep step = toggle_entry_flag_and_advance(R0, R4);
    R3 = step.flag_address;
    R4 = step.next_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_80411D4 ── */
AddMailResult add_mail_entry(u32 raw_id);

enum { ADD_MAIL_COMMAND_SIZE = 4 };

/* Script command: put a received mail in the inbox. Returns the cursor behind the command. */
u32 chatbox_add_mail(u32 mail_id, u32 cursor, AddMailResult *list) {
    *list = add_mail_entry(mail_id);
    return cursor + ADD_MAIL_COMMAND_SIZE;
}

/* chatbox_80411D4(r0 = mail id, r4 = cursor) -> r4 = advanced cursor; r1 to r3 as adding the mail leaves them */
Next chatbox_80411D4(void) {
    AddMailResult list;
    R4 = chatbox_add_mail(R0, R4, &list);
    R1 = list.shift_index;
    R2 = A_byte_2006530;
    R3 = list.last_value;
    RETURN_TO_CALLER();
}

/* ── chatbox_80411E0 ── */
enum {
    WORD_BYTES = 4 /* size of one 32-bit word */
};

/* Advance a data pointer by one word. Returns the new pointer. */
u32 chatbox_advance_word(u32 ptr) {
    return ptr + WORD_BYTES;
}

Next chatbox_80411E0(void) {
    R4 = chatbox_advance_word(R4);
    RETURN_TO_CALLER();
}

/* ── chatbox_80411E8 ── */
SetFlagRangeResult set_event_flag_range_SetEventFlagRange(u32 first_flag, u32 count);

enum {
    FLAG_RANGE_COMMAND_SIZE = 5, /* bytes of this command in the script stream */
};

/* chatbox_80411E8: read the 16-bit first flag index (little-endian) and the flag
 * count byte from the script command, set that run of event flags, and advance
 * past the command. */
ChatboxFlagRangeResult set_chatbox_flag_range(Rec_set_chatbox_flag_range_entry *entry) {
    u32 first_flag = entry->unk_02 | (entry->unk_03 << 8);
    u32 flag_count = entry->unk_04;
    ChatboxFlagRangeResult result;

    result.flag_range = set_event_flag_range_SetEventFlagRange(first_flag, flag_count);
    result.next_command = (uintptr_t)entry + FLAG_RANGE_COMMAND_SIZE;
    return result;
}

/* chatbox_80411E8: r4 = script command pointer. Returns it advanced past the command, with flags from
 * that ADD. */
Next chatbox_80411E8(void) {
    u32 entry = R4;
    ChatboxFlagRangeResult r = set_chatbox_flag_range(G(Rec_set_chatbox_flag_range_entry, entry));

    R2 = r.flag_range.remaining;
    R3 = (u32)(uintptr_t)r.flag_range.last_byte;
    R4 = r.next_command;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041200 ── */
ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count);

enum {
    CLEAR_FLAGS_COMMAND_SIZE = 5 /* bytes the script pointer advances past this command */
};

/* Reads a 16-bit event flag index (little-endian, at entry+2) and a count byte (entry+4)
 * from the chatbox script, and clears that run of event flags. Returns what the clear
 * left behind for its last flag. */
ClearedFlags clear_flag_range_from_entry(Rec_clear_flag_range_from_entry_entry *entry) {
    u32 firstFlag = entry->unk_02 | (entry->unk_03 << 8);
    u32 flagCount = entry->unk_04;
    return clear_event_flag_range_ClearEventFlagRange(firstFlag, flagCount);
}

Next chatbox_8041200(void) {
    u32 cursor = R4;
    ClearedFlags last = clear_flag_range_from_entry(G(Rec_clear_flag_range_from_entry_entry, R4));
    R2 = last.remaining;
    R3 = last.address;
    R4 = cursor + CLEAR_FLAGS_COMMAND_SIZE;
    RETURN_TO_CALLER();
}

/* ── chatbox_cmdSetEventFlag_8041218 ── */
EventFlagByte story_flag_set(u32 flag);

/* Layout of the "set event flag" script command. */
enum {
    SET_EVENT_FLAG_CMD_PARAM_POS = 2, /* byte naming which text parameter holds the flag */
    SET_EVENT_FLAG_CMD_SIZE = 3
};

/* Set the event flag whose number is stored in the chatbox text parameter chosen
 * by the command. Returns the command's length so the script can move past it,
 * and gives back the address of the changed flag byte through flag_address. */
u32 chatbox_cmd_set_event_flag(const u8 *cmd, const Chatbox *chatbox, u32 *flag_address) {
    u32 param_index = cmd[SET_EVENT_FLAG_CMD_PARAM_POS];
    EventFlagByte flag_byte = story_flag_set((&chatbox->TextParam1)[param_index]);
    *flag_address = flag_byte.address;
    return SET_EVENT_FLAG_CMD_SIZE;
}

/* chatbox_cmdSetEventFlag_8041218: r4 = command pointer, r5 = chatbox -> r4 advanced past the command,
 * r3 = address of the flag's byte, as SetEventFlag leaves it. */
Next chatbox_cmdSetEventFlag_8041218(void) {
    u32 flag_address;
    R4 += chatbox_cmd_set_event_flag(G(u8, R4), G(Chatbox, R5), &flag_address);
    R3 = flag_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_804122C ── */
BbsAddResult add_bbs_message(u32 flag);

enum {
    BBS_CURSOR_STEP = 4 /* bytes the cursor advances per message */
};

/* Record the chatbox's message on its BBS board, then advance the cursor by one entry. */
ChatboxBbsResult chatbox_advance_cursor(u32 message_flag, u32 cursor) {
    BbsAddResult added = add_bbs_message(message_flag);
    return (ChatboxBbsResult){cursor + BBS_CURSOR_STEP, added.messageLog};
}

/* chatbox_804122C(r0 = message flag, r4 = cursor) -> r4 = advanced cursor. */
Next chatbox_804122C(void) {
    u32 cursor_in = R4;
    ChatboxBbsResult result = chatbox_advance_cursor(R0, cursor_in);
    R2 = result.message_log;
    R4 = result.cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041238 ── */
RequestAppend append_request(u32 requestPtr, u32 entryR3, u8 *entryR7);

enum {
    CHATBOX_CURSOR_STEP = 4, /* bytes the caller's cursor moves past one request */
};

/* Register one BBS request and advance the caller's cursor past it. */
ChatboxRequestResult add_request_and_advance(u32 request, u32 keptValue, u8 *keptPointer, u32 cursor) {
    ChatboxRequestResult result;

    result.append = append_request(request, keptValue, keptPointer);
    result.nextCursor = cursor + CHATBOX_CURSOR_STEP;
    return result;
}

Next chatbox_8041238(void) {
    u32 cursor = R4;
    ChatboxRequestResult r = add_request_and_advance(R0, R3, G(u8, R7), cursor);
    R2 = r.append.blockAddr;
    R4 = r.nextCursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_EB_option ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);

enum {
    CHOICE_BOX_YX = 0xA /* BoxYX value set when a choice is added */
};

/* One entry of the chatbox's choice list, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 pad_01[3];
    u8 unk_04;
    u8 unk_05;
    u8 pad_06[2];
    u32 TileBufferOffset;
    u8 GfxLoadState;
    u8 pad_0D[3];
} ChatboxChoiceSlot;

/* The chatbox's choice list: the entry count (accessed here as a word) and the entries,
 * layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    u32 ChoiceSlotCount;
    u8 pad_84[0x1C];
    ChatboxChoiceSlot ChoiceSlots[];
} ChatboxChoiceList;

typedef struct {
    u32 gfxStateOffset;   /* offset from the chatbox of the new entry's gfx-load-state byte */
    u32 tileBufferOffset; /* word copied into the new entry */
} ChatboxEbOptionResult;

/* Add one entry to the chatbox's option list. The three parameter bytes of the
 * option definition and the chatbox's tile buffer offset are copied into the next
 * free slot, the entry count is bumped, the choice cursor is reset, and the box's
 * gfx-load-state byte is copied into the slot. */
static ChatboxEbOptionResult chatbox_eb_option_run(const Rec_chatbox_eb_option_run_optionDef *optionDef,
                                                   Chatbox *chatbox) {
    ChatboxEbOptionResult res;

    chatbox_set_flags(FLAGS_3E_UNK_0010, chatbox);
    chatbox->WaitTimer = CHOICE_BOX_YX;

    ChatboxChoiceList *list = (ChatboxChoiceList *)chatbox;
    u32 count = list->ChoiceSlotCount;
    ChatboxChoiceSlot *slot = &list->ChoiceSlots[count];

    slot->unk_00 = optionDef->unk_01;
    slot->unk_04 = optionDef->unk_02;
    slot->unk_05 = optionDef->unk_03;

    u32 tileBufferOffset = chatbox->TileBufferOffset;
    slot->TileBufferOffset = tileBufferOffset;

    count++;
    list->ChoiceSlotCount = count;
    chatbox->ChoicesPageTag = count;
    chatbox->ChoiceCursorPos = 0;
    slot->GfxLoadState = chatbox->PrintLine;

    res.gfxStateOffset = &slot->GfxLoadState - (u8 *)chatbox;
    res.tileBufferOffset = tileBufferOffset;
    return res;
}

Next chatbox_EB_option(void) {
    ChatboxEbOptionResult res = chatbox_eb_option_run(G(Rec_chatbox_eb_option_run_optionDef, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = res.gfxStateOffset;
    R3 = res.tileBufferOffset;
    R4 += sizeof(Rec_chatbox_eb_option_run_optionDef);
    RETURN_TO_CALLER();
}

/* ── chatbox_EC_label ── */
/* Script entry layout: [opcode][kind][count]. */
enum {
    ENTRY_KIND_INDEX = 1,
    ENTRY_COUNT_INDEX = 2,
    ENTRY_KIND_SINGLE_TILES = 1,
    TILE_STEP_PER_COUNT = 8,
    ENTRY_SIZE = 3
};

/* Advances the chatbox tile cursor for one script entry and returns the new
 * tile buffer offset. Entry kind 1 moves by `count` tiles; any other kind moves by
 * `count * 8`. The per-step delta for Unk_7C is four times the tile step. */
static u32 advance_tile_cursor(const u8 *entry, Chatbox *chatbox) {
    u32 kind = entry[ENTRY_KIND_INDEX];
    u32 count = entry[ENTRY_COUNT_INDEX];
    u32 tile_step;

    if (kind == ENTRY_KIND_SINGLE_TILES) {
        tile_step = count;
    } else {
        tile_step = count * TILE_STEP_PER_COUNT;
    }

    chatbox->TileBufferOffset += tile_step;
    chatbox->TextDrawBitPos += tile_step << 2;

    return chatbox->TileBufferOffset;
}

/* chatbox_EC_label: r4 = script pointer, r5 = chatbox struct.
 * Returns r0 = 1, r2 = new tile buffer offset, r4 = script pointer advanced past the entry. */
Next chatbox_EC_label(void) {
    R2 = advance_tile_cursor(G(u8, R4), G(Chatbox, R5));
    R4 += ENTRY_SIZE;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_ED_select ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);
u32 clear_eflags_bits(u32 mask);
void chatbox_or_eFlags2009F38(u32 bits);
void chatbox_clear_buffers(Chatbox *chatbox);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
EdSelectOamArgs chatbox_ed_select_load_frame(Chatbox *chatbox);

/* One record per menu choice; layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u16 Neighbors; /* one target choice nibble per D-pad direction */
    u8 pad_06[2];
    u32 TileBufferOffset;
    u8 PrintLine; /* box setting used while drawing this choice */
    u8 pad_0D[3];
} EdSelectChoice;

/* The parts of the chatbox used by the choice menu; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x64];
    u32 TextScriptTimerWord; /* the script timer and the halfword after it, cleared together */
    u8 pad_68[0x18];
    u32 ChoiceCount;
    u8 pad_84[0x1C];
    EdSelectChoice Choices[];
} EdSelectChatbox;

enum {
    /* values of the command state */
    SELECT_STATE_INIT = 0,
    SELECT_STATE_CHOOSING = 1,
    SELECT_STATE_CLOSING = 2,

    /* bytes of the script command */
    SCRIPT_LENGTH = 1,
    SCRIPT_FLAGS = 2,
    SCRIPT_OPTION_SCRIPTS = 3, /* one script index per choice */

    /* bits of the command's flag byte */
    SCRIPT_DEFAULT_CHOICE_MASK = 0x0F,
    SCRIPT_FLAG_CANCEL_EXITS = 0x20,
    SCRIPT_FLAG_CANCEL_DISABLED = 0x40,
    SCRIPT_FLAG_NEW_TEXTBOX = 0x80,

    NO_OPTION_SCRIPT = 0xFF,

    /* chatbox flags */
    CHOICE_CLOSE_CLEARED_FLAGS = 0x50,
    CHATBOX_FLAG_MENU_MUTED = 0x80,

    /* chatbox event flags */
    EVENT_CHOICE_INDEX_MASK = 0x07,
    EVENT_LAST_CHOICE = 0x10,
    EVENT_CHOICE_DONE = 0x20,
    EVENT_CHOICE_CANCELLED = 0x100,

    /* buttons */
    ED_KEY_A = 0x01,
    ED_KEY_B = 0x02,
    ED_KEY_DPAD = 0xF0,

    /* neighbor table of a choice */
    NEIGHBOR_FIRST_SHIFT = 12,
    NEIGHBOR_BITS = 4,
    NEIGHBOR_MASK = 0x0F,

    /* where the choice records sit in the chatbox */
    CHOICE_RECORDS_OFFSET = 0xA0,
    CHOICE_TILES_FIELD_OFFSET = 8,

    MOVE_SOUND_PARAM = 0x6C,
    TEXT_RESUME_DELAY = 4,
    CLOSE_DELAY_FRAMES = 3
};

typedef struct {
    u32 finished;           /* 1 when the player backed out and the script should move on */
    u32 sound_param;        /* leftover scratch value, also handed to the sound effects */
    u32 pushed_value;       /* saved and restored by the original */
    const u8 *script;       /* script command pointer, possibly advanced */
    u32 tested_mask;        /* leftover D-pad mask */
    u32 tiles_field_offset; /* offset of the starting choice's tile field */
} EdSelectResult;

static EdSelectChatbox *choice_menu(Chatbox *chatbox) {
    return (EdSelectChatbox *)chatbox;
}

/* Draw using the choice's box settings. Returns the layer of the queued sprite. */
static u32 draw_choice(Chatbox *chatbox, const EdSelectChoice *choice) {
    u32 choice_line = choice->PrintLine;
    u32 saved_line = chatbox->PrintLine;
    u32 layer;

    chatbox->PrintLine = choice_line;
    layer = chatbox_ed_select_load_frame(chatbox).layer;
    chatbox->PrintLine = saved_line;
    return layer;
}

/* Move the cursor according to the newly pressed D-pad direction. */
static void move_choice_cursor(Chatbox *chatbox, u32 neighbors, u32 *sound_param, u32 *tested_mask) {
    u32 keys = chatbox->JoypadDown;
    const u16 *key_table = byte_8041484;
    s32 shift;

    for (shift = NEIGHBOR_FIRST_SHIFT; shift >= 0; shift -= NEIGHBOR_BITS) {
        u32 key = *key_table;
        if (key & keys) {
            u32 new_pos, old_pos;

            /* consume the D-pad bits */
            chatbox->JoypadDown = keys & ~ED_KEY_DPAD;
            new_pos = (neighbors >> shift) & NEIGHBOR_MASK;
            old_pos = chatbox->ChoiceCursorPos;
            chatbox->ChoiceCursorPos = new_pos;
            *sound_param = (uintptr_t)key_table;
            *tested_mask = ED_KEY_DPAD;
            if (new_pos != old_pos) {
                chatbox->WaitTimer = 0;
                *sound_param = MOVE_SOUND_PARAM;
                play_sound_effect(chatbox->CursorSoundId, MOVE_SOUND_PARAM);
            }
            return;
        }
        *tested_mask = key;
        key_table += 1;
    }
    *sound_param = (uintptr_t)key_table;
}

/* Close the menu and run the script picked by the chosen option. */
static void confirm_choice(Chatbox *chatbox, EdSelectResult *result) {
    u32 script_id;

    chatbox_clear_flags(CHOICE_CLOSE_CLEARED_FLAGS, chatbox);
    clear_eflags_bits(EVENT_CHOICE_INDEX_MASK);
    chatbox_or_eFlags2009F38(chatbox->ChoiceCursorPos);

    if (chatbox->ChoiceCursorPos == chatbox->ChoiceSlotCount - 1) {
        chatbox_or_eFlags2009F38(EVENT_LAST_CHOICE);
    }

    script_id = result->script[chatbox->ChoiceCursorPos + SCRIPT_OPTION_SCRIPTS];
    if (script_id == NO_OPTION_SCRIPT) {
        /* no script for this option: skip past the command */
        u32 length = result->script[SCRIPT_LENGTH];
        u32 flags = result->script[SCRIPT_FLAGS];

        result->script += length;
        result->sound_param = SCRIPT_FLAG_NEW_TEXTBOX;
        if (flags & SCRIPT_FLAG_NEW_TEXTBOX) {
            chatbox_clear_buffers(chatbox);
            choice_menu(chatbox)->TextScriptTimerWord = 0;
            chatbox->ScriptYieldFlag = 1;
            chatbox->TextScriptCursorPtr = (uintptr_t)result->script;
            chatbox->CurrTextScriptPtr = (uintptr_t)result->script;
        }
    } else {
        u32 unused_output;

        result->script = (const u8 *)chatbox_config(chatbox, script_id, &unused_output);
    }

    chatbox->CommandState = SELECT_STATE_INIT;
    chatbox->PrintDelay = TEXT_RESUME_DELAY;
    chatbox_or_eFlags2009F38(EVENT_CHOICE_DONE);
}

/* B button: skip the menu, or jump to the last option, depending on the command's flags. */
static void cancel_choice(Chatbox *chatbox, EdSelectResult *result) {
    u32 flags = result->script[SCRIPT_FLAGS];

    if (flags & SCRIPT_FLAG_CANCEL_EXITS) {
        /* cancelling leaves the menu immediately */
        chatbox_or_eFlags2009F38(EVENT_CHOICE_CANCELLED | EVENT_CHOICE_DONE | EVENT_LAST_CHOICE);
        result->sound_param = SCRIPT_FLAG_CANCEL_EXITS;
        result->script += result->script[SCRIPT_LENGTH];
        result->finished = 1;
        return;
    }

    if (!(flags & SCRIPT_FLAG_CANCEL_DISABLED)) {
        /* select the last option and start closing */
        u32 count;

        chatbox_or_eFlags2009F38(EVENT_CHOICE_CANCELLED | EVENT_LAST_CHOICE);
        clear_eflags_bits(EVENT_CHOICE_INDEX_MASK);
        count = choice_menu(chatbox)->ChoiceCount;
        chatbox->ChoicesPageTag = count;
        chatbox->ChoiceCursorPos = count - 1;
        chatbox_or_eFlags2009F38(count - 1);
        if (mask_chatbox_flags_3e(CHATBOX_FLAG_MENU_MUTED, chatbox) == 0) {
            play_sound_effect(chatbox->CancelSoundId, SCRIPT_FLAG_CANCEL_DISABLED);
        }
        chatbox->CommandState = SELECT_STATE_CLOSING;
        chatbox->WaitTimer = CLOSE_DELAY_FRAMES;
        chatbox_clear_flags(FLAGS_3E_UNK_0010, chatbox);
    }

    result->sound_param = draw_choice(chatbox, &choice_menu(chatbox)->Choices[chatbox->ChoiceCursorPos]);
}

/* Redraw the highlighted choice. Returns the layer of the queued sprite. */
static u32 refresh_choice(Chatbox *chatbox) {
    const EdSelectChoice *choice = &choice_menu(chatbox)->Choices[chatbox->ChoiceCursorPos];

    chatbox->TileBufferOffset = choice->TileBufferOffset;
    return draw_choice(chatbox, choice);
}

/* Text script "ED select" command: run one frame of the choice menu. */
static EdSelectResult run_ed_select(const u8 *script, Chatbox *chatbox, u32 tested_mask, u32 pushed_value) {
    EdSelectResult result;
    u32 cursor, neighbors, state;

    result.finished = 0;
    result.pushed_value = pushed_value;
    result.script = script;
    result.tested_mask = tested_mask;

    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    cursor = chatbox->ChoiceCursorPos;
    result.sound_param = sizeof(EdSelectChoice) * cursor;
    result.tiles_field_offset = CHOICE_RECORDS_OFFSET + sizeof(EdSelectChoice) * cursor + CHOICE_TILES_FIELD_OFFSET;
    neighbors = choice_menu(chatbox)->Choices[cursor].Neighbors;

    if (chatbox->CommandState != SELECT_STATE_CLOSING) {
        move_choice_cursor(chatbox, neighbors, &result.sound_param, &result.tested_mask);
    }

    state = chatbox->CommandState;

    /* count down the delay before acting on the menu */
    if (state != SELECT_STATE_INIT && chatbox->WaitTimer != 0) {
        chatbox->WaitTimer--;
        result.sound_param = refresh_choice(chatbox);
        return result;
    }

    if (state == SELECT_STATE_CHOOSING) {
        u32 buttons = chatbox->JoypadPressed;

        if (buttons & ED_KEY_A) {
            if (mask_chatbox_flags_3e(CHATBOX_FLAG_MENU_MUTED, chatbox) == 0) {
                play_sound_effect(chatbox->Unk_6E, result.sound_param); /* confirm sound */
            }
            confirm_choice(chatbox, &result);
        } else if (buttons & ED_KEY_B) {
            cancel_choice(chatbox, &result);
        } else {
            result.sound_param = refresh_choice(chatbox);
        }
    } else if (state == SELECT_STATE_CLOSING) {
        confirm_choice(chatbox, &result);
    } else {
        /* first frame: apply the command's default choice, if it has one */
        u32 default_pos = result.script[SCRIPT_FLAGS] & SCRIPT_DEFAULT_CHOICE_MASK;

        if (default_pos != 0) {
            chatbox->ChoiceCursorPos = default_pos;
        }
        chatbox->CommandState = SELECT_STATE_CHOOSING;
        chatbox_set_flags(FLAGS_3E_UNK_0010, chatbox);
    }
    return result;
}

/* chatbox_ED_select(r4 = script pointer, r5 = chatbox) -> r0, r2, r4, r6, r7; r3 is preserved */
Next chatbox_ED_select(void) {
    EdSelectResult result = run_ed_select(G(const u8, R4), G(Chatbox, R5), R6, R3);
    R0 = result.finished;
    R2 = result.sound_param;
    R3 = result.pushed_value;
    R4 = (u32)(uintptr_t)result.script;
    R6 = result.tested_mask;
    R7 = result.tiles_field_offset;
    RETURN_TO_CALLER();
}

/* ── chatbox_EE_pause ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_EE_pause(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_EE_pause(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

void chatbox_or_eFlags2009F38(u32 bits);
EventFlagByte story_flag_test(u32 flag);

/* chatbox_EE_pause (080414A8, THUMB, bn6f chatbox.s:3507).
 * Script opcode that holds the chatbox until a condition is met. The command byte selects the
 * condition. The status is 0 while still pausing, 1 once finished and the script has advanced. */

enum {
    PAUSE_CMD_LOCK_EFLAGS = 0xFF,  /* lock the box and set an eFlags 2009F38 bit */
    PAUSE_CMD_WAIT_FLAG_SET = 2,   /* wait until the event flag in the operand is set */
    PAUSE_CMD_WAIT_SCRIPT_VAR = 3, /* wait until a cutscene var equals a value */
    PAUSE_CMD_WAIT_FLAG_CLEAR = 4, /* wait until the event flag in the operand is clear */
    PAUSE_LOCK_EFLAGS_BIT = 0x8,   /* eFlags 2009F38 bit set by the lock command */
    PAUSE_STILL_WAITING = 0,
    PAUSE_FINISHED = 1,
    PAUSE_COUNTDOWN_STARTED = 1 /* command state once the wait timer is loaded */
};

/* Cutscene state, layout as this function uses it: the script variables. */
typedef struct {
    u8 pad_00[oCutsceneState_CutsceneScriptVars];
    u8 ScriptVars[];
} CutsceneScriptVarsRecord;

typedef struct {
    u32 status;                            /* PAUSE_STILL_WAITING or PAUSE_FINISHED */
    u32 varAddress;                        /* address of the cutscene var, if one was checked */
    u32 flagArray;                         /* start of the event flag array, if a flag was tested */
    Rec_chatbox_pause_step_script *script; /* script read pointer */
} ChatboxPauseResult;

/* Little-endian u16 operand of the pause command. */
static u16 pause_operand_u16(Rec_chatbox_pause_step_script *script) {
    return script->unk_02 | (script->unk_03 << 8);
}

/* Keep the box locked and keep waiting, with the script unchanged. */
static ChatboxPauseResult pause_hold(Chatbox *chatbox, ChatboxPauseResult result) {
    call_chatbox_setflags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    result.status = PAUSE_STILL_WAITING;
    return result;
}

/* Release the box, clear the state, and advance past this command. */
static ChatboxPauseResult pause_finish(Chatbox *chatbox, ChatboxPauseResult result) {
    call_chatbox_clearFlags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    chatbox->CommandState = 0;
    result.status = PAUSE_FINISHED;
    result.script++;
    return result;
}

/* Lock the box and set the eFlags 2009F38 bit, then wait. */
static ChatboxPauseResult pause_lock_eflags(Chatbox *chatbox, ChatboxPauseResult result) {
    call_chatbox_setflags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    chatbox_or_eFlags2009F38(PAUSE_LOCK_EFLAGS_BIT);
    result.status = PAUSE_STILL_WAITING;
    return result;
}

/* Finish once the event flag is set, otherwise keep waiting. */
static ChatboxPauseResult pause_wait_flag_set(Chatbox *chatbox, ChatboxPauseResult result) {
    EventFlagByte flag = story_flag_test(pause_operand_u16(result.script));
    result.flagArray = flag.array;
    if (flag.value & flag.mask) {
        return pause_finish(chatbox, result);
    }
    return pause_hold(chatbox, result);
}

/* Finish once the event flag is clear, otherwise keep waiting. */
static ChatboxPauseResult pause_wait_flag_clear(Chatbox *chatbox, ChatboxPauseResult result) {
    EventFlagByte flag = story_flag_test(pause_operand_u16(result.script));
    result.flagArray = flag.array;
    if ((flag.value & flag.mask) == 0) {
        return pause_finish(chatbox, result);
    }
    return pause_hold(chatbox, result);
}

/* Finish once the selected cutscene var equals the expected value, otherwise keep waiting. */
static ChatboxPauseResult pause_wait_script_var(Chatbox *chatbox, ChatboxPauseResult result) {
    CutsceneScriptVarsRecord *vars = (CutsceneScriptVarsRecord *)eToolkit.CutsceneStatePtr;
    u8 *scriptVar = &vars->ScriptVars[result.script->unk_02];
    u8 expected = result.script->unk_03;

    result.varAddress = (uintptr_t)scriptVar;
    if (*scriptVar == expected) {
        return pause_finish(chatbox, result);
    }
    return pause_hold(chatbox, result);
}

/* Countdown: on the first pass, load the timer from the operand and mark the state as
 * started. Each pass decrements the timer and waits. When it reaches zero, finish. */
static ChatboxPauseResult pause_countdown(Chatbox *chatbox, ChatboxPauseResult result) {
    u16 timer;

    call_chatbox_setflags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    if (chatbox->CommandState == 0) {
        chatbox->WaitTimer = pause_operand_u16(result.script);
        chatbox->CommandState = PAUSE_COUNTDOWN_STARTED;
    }

    timer = chatbox->WaitTimer;
    if (timer == 0) {
        return pause_finish(chatbox, result);
    }
    chatbox->WaitTimer = timer - 1;
    result.status = PAUSE_STILL_WAITING;
    return result;
}

/* Dispatch on the command byte. */
static ChatboxPauseResult chatbox_pause_step(Rec_chatbox_pause_step_script *script, Chatbox *chatbox, u32 varAddress,
                                             u32 flagArray) {
    ChatboxPauseResult result = {PAUSE_STILL_WAITING, varAddress, flagArray, script};
    u32 command = script->unk_01;

    if (command == PAUSE_CMD_LOCK_EFLAGS) {
        return pause_lock_eflags(chatbox, result);
    }
    if (command == PAUSE_CMD_WAIT_FLAG_SET) {
        return pause_wait_flag_set(chatbox, result);
    }
    if (command == PAUSE_CMD_WAIT_SCRIPT_VAR) {
        return pause_wait_script_var(chatbox, result);
    }
    if (command == PAUSE_CMD_WAIT_FLAG_CLEAR) {
        return pause_wait_flag_clear(chatbox, result);
    }

    /* Other commands: run the countdown when JumpTableOffset_11 is set or the
     * command is 0. Otherwise finish immediately. */
    if (chatbox->JumpTableOffset_11 != 0 || command == 0) {
        return pause_countdown(chatbox, result);
    }
    return pause_finish(chatbox, result);
}

Next chatbox_EE_pause(void) {
    ChatboxPauseResult res = chatbox_pause_step(G(Rec_chatbox_pause_step_script, R4), G(Chatbox, R5), R2, R3);
    R0 = res.status;
    R2 = res.varAddress;
    R3 = res.flagArray;
    R4 = (u32)(uintptr_t)res.script;
    RETURN_TO_CALLER();
}

/* ── chatbox_EF_checkflag ── */
/*
 * chatbox script-command dispatcher (0x0804156C).
 *
 * The chatbox work area (r4) holds a command opcode at offset 1. This function
 * looks the opcode up in the handler table jt_ctrl_8041580 and jumps to the
 * matching handler, leaving r0 = table entry and r1 = opcode*4 for the callee.
 * It is a tail call in disguise: `mov lr, pc` points back at the `pop {pc}`,
 * so the handler returns straight to this function's caller, and every register
 * and flag as the handler leaves them becomes this function's result.
 */

/* register form: calls the chatbox script handlers outside this file (the targets
 * of jt_ctrl_8041580), which have no typed C interface yet. The callee runs with
 * this function's register state; its r0..r12 and flags at return are what the
 * caller of chatbox_EF_checkflag must see, which no typed interface can express. */
static void chatbox_dispatch_command(Rec_chatbox_dispatch_command_ctx *ctx) {
    u32 cmd = LD8((u32)(uintptr_t)ctx + 1);        /* opcode byte selects the handler */
    u32 entry = LD32(A_jt_ctrl_8041580 + cmd * 4); /* handler address | 1, as the original leaves it in r0 */

    R0 = entry;
    R1 = cmd * 4; /* r1 as the original leaves it for the callee */

    switch (cmd) {
    case 0:
        GUEST_CALL(chatbox_804171C);
        break;
    case 1:
        GUEST_CALL(chatbox_cmdRunScriptByGameProgress_8041748);
        break;
    case 2:
        GUEST_CALL(chatbox_80416C4);
        break;
    case 3:
        GUEST_CALL(chatbox_8041774);
        break;
    case 4:
        GUEST_CALL(chatbox_80416F0);
        break;
    case 5:
        GUEST_CALL(chatbox_stepScriptEntry_80417A4);
        break;
    case 6:
        GUEST_CALL(chatbox_80417C0);
        break;
    case 7:
        GUEST_CALL(chatbox_80417E4);
        break;
    case 8:
    case 9:
    case 42:
        GUEST_CALL(chatbox_evaluateChipScript_8041818);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        GUEST_CALL(chatbox_8042A9C);
        break;
    case 14:
    case 15:
    case 16:
    case 17:
        GUEST_CALL(chatbox_8042B38);
        break;
    case 18:
    case 19:
    case 20:
    case 21:
        GUEST_CALL(chatbox_8042C18);
        break;
        /* slots 22-25, 31, 35-39, 44, 45, 48 and 58 are empty (0) in the table;
         * they are never dispatched on real game states, so nothing is called. */
    case 26:
        GUEST_CALL(chatbox_80418CC);
        break;
    case 27:
    case 28:
    case 29:
    case 30:
        GUEST_CALL(chatbox_8043A5C);
        break;
    case 32:
        GUEST_CALL(chatbox_8041904);
        break;
    case 33:
        GUEST_CALL(chatbox_8041944);
        break;
    case 34:
        GUEST_CALL(chatbox_processScriptEntry_80419D0);
        break;
    case 40:
        GUEST_CALL(chatbox_8041694);
        break;
    case 41:
        GUEST_CALL(chatbox_8041670);
        break;
    case 43:
        GUEST_CALL(chatbox_8041964);
        break;
    case 46:
        GUEST_CALL(chatbox_804198C);
        break;
    case 47:
        GUEST_CALL(chatbox_startCurNaviScript_80419B4);
        break;
    case 49:
        GUEST_CALL(chatbox_80419F8);
        break;
    case 50:
        GUEST_CALL(chatbox_8041A28);
        break;
    case 51:
        GUEST_CALL(chatbox_8041A4C);
        break;
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
        GUEST_CALL(chatbox_8041A7C);
        break;
    case 59:
        GUEST_CALL(chatbox_8041ABC);
        break;
    default:
        /* out-of-range opcodes would read past the table in the original and
         * jump to garbage; unreachable in practice. */
        break;
    }
}

/* chatbox_EF_checkflag: dispatch the chatbox script command in [r4+1].
 * Everything the caller sees afterwards (all registers, flags) is whatever the
 * dispatched handler left behind, so the adapter only forwards r4 and returns. */
Next chatbox_EF_checkflag(void) {
    chatbox_dispatch_command(G(Rec_chatbox_dispatch_command_ctx, R4));
    RETURN_TO_CALLER();
}

/* ── chatbox_8041670 ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    NO_SCRIPT_chatbox_8041670 = 0xFF /* script ID of a table entry that has no text script */
};

typedef struct {
    u32 script_value; /* the script ID if skipped, else what starting the script leaves */
    Rec_run_chatbox_entry_chatbox_8041670_entry *next; /* script position to continue from */
    bool started;                                      /* a text script was started */
    bool skip_carry;                                   /* carry of stepping past a skipped entry, false if started */
    bool skip_overflow;                                /* signed overflow of that step, false if started */
} ChatboxLookupResult;

/* Looks up the text script for a script entry. The entry's third byte indexes a
 * table of pointers, each pointing at a script ID byte. An ID of NO_SCRIPT_chatbox_8041670 skips
 * the 3-byte entry; any other ID is started in the chatbox. */
static ChatboxLookupResult run_chatbox_entry_chatbox_8041670(Rec_run_chatbox_entry_chatbox_8041670_entry *entry,
                                                             Chatbox *chatbox) {
    ChatboxLookupResult result;

    u8 *script_id_slot = off_8043C84[entry->unk_02];
    u32 script_id = *script_id_slot;

    if (script_id == NO_SCRIPT_chatbox_8041670) {
        u32 entry_address = (uintptr_t)entry;
        u32 next_address = (uintptr_t)(entry + 1);

        result.script_value = script_id;
        result.next = entry + 1;
        result.started = false;
        result.skip_carry = next_address < entry_address;
        result.skip_overflow = ((~(entry_address ^ sizeof(*entry)) & (entry_address ^ next_address)) >> 31) != 0;
        return result;
    }

    result.next = chatbox_config(chatbox, script_id, &result.script_value);
    result.started = true;
    result.skip_carry = false;
    result.skip_overflow = false;
    return result;
}

/* chatbox_8041670(r4 = entry, r5 = chatbox, lr) -> r0 = 1 */
Next chatbox_8041670(void) {
    ChatboxLookupResult result =
        run_chatbox_entry_chatbox_8041670(G(Rec_run_chatbox_entry_chatbox_8041670_entry, R4), G(Chatbox, R5));
    R4 = (u32)(uintptr_t)result.next;
    cpu.c = result.skip_carry | (result.started & CARRY_FLAG());
    cpu.v = result.skip_overflow | (result.started & OVERFLOW_FLAG());
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041694 ── */
EventFlagRange test_event_flag_range(u32 flag, u32 count);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* layout of the 7-byte "show textbox" command */
enum {
    SHOW_TEXTBOX_FLAG_LOW = 2,
    SHOW_TEXTBOX_FLAG_HIGH = 3,
    SHOW_TEXTBOX_FLAG_COUNT = 4,
    SHOW_TEXTBOX_ALL_SET_SLOT = 5,
    SHOW_TEXTBOX_NOT_ALL_SET_SLOT = 6,
    SHOW_TEXTBOX_COMMAND_SIZE = 7,
    SHOW_TEXTBOX_NO_SCRIPT = 0xFF
};

typedef struct {
    u32 status;
    u32 slot_offset;
    u32 last_flag_byte; /* address of the byte holding the last event flag tested */
    const u8 *script_cursor;
} chatbox_select_result;

/* Choose a text script according to a range of consecutive event flags. */
static chatbox_select_result chatbox_select_script(const u8 *command, Chatbox *chatbox) {
    u32 first_flag = (command[SHOW_TEXTBOX_FLAG_HIGH] << 8) | command[SHOW_TEXTBOX_FLAG_LOW];
    u32 flag_count = command[SHOW_TEXTBOX_FLAG_COUNT];
    EventFlagRange flags = test_event_flag_range(first_flag, flag_count);
    u32 slot_offset;
    const u8 *script_cursor;

    if (flags.allSet) {
        slot_offset = SHOW_TEXTBOX_ALL_SET_SLOT;
    } else {
        slot_offset = SHOW_TEXTBOX_NOT_ALL_SET_SLOT;
    }

    u32 script_id = command[slot_offset];

    if (script_id != SHOW_TEXTBOX_NO_SCRIPT) {
        u32 unused_config_output;
        script_cursor = (const u8 *)chatbox_config(chatbox, script_id, &unused_config_output);
    } else {
        /* An empty slot skips the entire show-textbox command. */
        script_cursor = command + SHOW_TEXTBOX_COMMAND_SIZE;
    }

    return (chatbox_select_result){
        .status = 1, .slot_offset = slot_offset, .last_flag_byte = flags.lastByte, .script_cursor = script_cursor};
}

/* chatbox_8041694: r4 = script cursor, r5 = chatbox context */
Next chatbox_8041694(void) {
    chatbox_select_result result = chatbox_select_script(G(u8, R4), G(Chatbox, R5));
    R0 = result.status;
    R2 = result.slot_offset;
    R3 = result.last_flag_byte;
    R4 = (u32)(uintptr_t)result.script_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_80416C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline u32 call_chatbox_config_80408D0(u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (u32)(uintptr_t)result;
}

enum {
    CHATBOX_MAP_MIN = 2,
    CHATBOX_MAP_MAX = 3,
    CHATBOX_SCRIPT_IN_RANGE = 4,
    CHATBOX_SCRIPT_OUT_OF_RANGE = 5,
    CHATBOX_MAP_ENTRY_SIZE = 6,
    CHATBOX_EMPTY_SCRIPT = 0xFF
};

typedef struct {
    u32 status;
    u32 range_max;
    u32 map_number;
    u32 next_entry;
} chatbox_result;

/* Select the script for the current map, skipping empty script slots. */
static chatbox_result chatbox_80416C4_body(u8 *entry, Chatbox *chatbox) {
    u32 range_min = entry[CHATBOX_MAP_MIN];
    u32 range_max = entry[CHATBOX_MAP_MAX];
    u32 map_number = eToolkit.GameStatePtr->MapNumber;

    bool in_range = map_number >= range_min && map_number <= range_max;
    u32 script_offset = in_range ? CHATBOX_SCRIPT_IN_RANGE : CHATBOX_SCRIPT_OUT_OF_RANGE;
    u32 script_id = entry[script_offset];

    chatbox_result out;
    out.status = 1;
    out.range_max = range_max;
    out.map_number = map_number;
    out.next_entry = (uintptr_t)entry + CHATBOX_MAP_ENTRY_SIZE;

    if (script_id != CHATBOX_EMPTY_SCRIPT) {
        out.next_entry = call_chatbox_config_80408D0(script_id, chatbox);
    }

    return out;
}

/* chatbox_80416C4: r4 = entry, r5 = chatbox -> r0, r2, r3, r4 */
Next chatbox_80416C4(void) {
    chatbox_result res = chatbox_80416C4_body(G(u8, R4), G(Chatbox, R5));
    R0 = res.status;
    R2 = res.range_max;
    R3 = res.map_number;
    R4 = res.next_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_80416F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline u32 call_chatbox_config_80408D0_chatbox_80416F0(u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (u32)(uintptr_t)result;
}

enum {
    ENTRY_MAP_GROUP_FIRST = 2,
    ENTRY_MAP_GROUP_LAST = 3,
    ENTRY_SCRIPT_IN_RANGE = 4,
    ENTRY_SCRIPT_OUT_OF_RANGE = 5,
    CHATBOX_ENTRY_SIZE_chatbox_80416F0 = 6,
    CHATBOX_NO_SCRIPT_chatbox_80416F0 = 0xFF
};

typedef struct {
    u32 lastGroup;
    u32 mapGroup;
    u32 next;
} ChatboxMapScriptResult;

/* Select a script according to the current map group's inclusive range. */
static ChatboxMapScriptResult run_map_group_script(const u8 *entry, Chatbox *chatbox) {
    u32 firstGroup = entry[ENTRY_MAP_GROUP_FIRST];
    u32 lastGroup = entry[ENTRY_MAP_GROUP_LAST];
    u32 mapGroup = eToolkit.GameStatePtr->MapGroup;

    bool inRange = mapGroup >= firstGroup && mapGroup <= lastGroup;
    u32 scriptId = entry[inRange ? ENTRY_SCRIPT_IN_RANGE : ENTRY_SCRIPT_OUT_OF_RANGE];

    ChatboxMapScriptResult result;
    result.lastGroup = lastGroup;
    result.mapGroup = mapGroup;

    if (scriptId != CHATBOX_NO_SCRIPT_chatbox_80416F0) {
        result.next = call_chatbox_config_80408D0_chatbox_80416F0(scriptId, chatbox);
    } else {
        /* An empty script slot skips the entire entry. */
        result.next = (uintptr_t)&entry[CHATBOX_ENTRY_SIZE_chatbox_80416F0];
    }
    return result;
}

/* chatbox_80416F0(r4 = chatbox script entry, r5 = chatbox) -> r0 = 1, r2, r3, r4 */
Next chatbox_80416F0(void) {
    ChatboxMapScriptResult result = run_map_group_script(G(u8, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = result.lastGroup;
    R3 = result.mapGroup;
    R4 = result.next;
    RETURN_TO_CALLER();
}

/* ── chatbox_804171C ── */
/* chatbox_804171C: a chatbox script command holding an event flag (little-endian
 * u16) and two text script IDs. If the flag is set, the first ID is used,
 * otherwise the second. An ID of 0xFF means nothing to run: the command is
 * skipped. Otherwise the chatbox is configured to play that script. */

EventFlagByte story_flag_test(u32 flag);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* byte positions of the operands within the command */
enum {
    CHATBOX_ENTRY_FLAG_LO = 2,
    CHATBOX_ENTRY_FLAG_HI = 3,
    CHATBOX_SCRIPT_IF_SET = 4,
    CHATBOX_SCRIPT_IF_CLEAR = 5,
    CHATBOX_ENTRY_SIZE = 6,
    CHATBOX_NO_SCRIPT = 0xFF
};

typedef struct {
    u32 keep_running;      /* always 1 */
    u32 script_operand;    /* position of the script ID that was chosen */
    u32 flag_byte_address; /* where the tested event flag is stored */
    u32 next_cursor;       /* where the chatbox script continues */
} chatbox_entry_result;

static chatbox_entry_result chatbox_entry_step(const u8 *command, u32 command_addr, Chatbox *chatbox) {
    chatbox_entry_result result;
    u32 event_flag;
    u32 script_operand;
    u32 script_id;
    u32 unused_config_value;
    EventFlagByte flag_test;

    event_flag = command[CHATBOX_ENTRY_FLAG_LO] | (command[CHATBOX_ENTRY_FLAG_HI] << 8);

    flag_test = story_flag_test(event_flag);

    if (flag_test.value & flag_test.mask) {
        script_operand = CHATBOX_SCRIPT_IF_SET;
    } else {
        script_operand = CHATBOX_SCRIPT_IF_CLEAR;
    }

    script_id = command[script_operand];

    result.keep_running = 1;
    result.script_operand = script_operand;
    result.flag_byte_address = flag_test.address;

    if (script_id == CHATBOX_NO_SCRIPT) {
        /* Nothing to run: skip this command. */
        result.next_cursor = command_addr + CHATBOX_ENTRY_SIZE;
    } else {
        /* Start the script; the callee decides where the cursor goes. */
        result.next_cursor = (uintptr_t)chatbox_config(chatbox, script_id, &unused_config_value);
    }
    return result;
}

/* chatbox_804171C: r4 = command, r5 = chatbox -> r0 r2 r3 r4 */
Next chatbox_804171C(void) {
    chatbox_entry_result res = chatbox_entry_step(G(u8, R4), R4, G(Chatbox, R5));
    R0 = res.keep_running;
    R2 = res.script_operand;
    R3 = res.flag_byte_address;
    R4 = res.next_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_cmdRunScriptByGameProgress_8041748 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4;
    bool c, v;
} call_chatbox_config_80408D0_result_chatbox_cmdRunScriptByGameProgress_8041748;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_cmdRunScriptByGameProgress_8041748
call_chatbox_config_80408D0_chatbox_cmdRunScriptByGameProgress_8041748(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_cmdRunScriptByGameProgress_8041748){R2, R3, R4, CARRY_FLAG(),
                                                                                           OVERFLOW_FLAG()};
}

/* Run the chatbox script chosen by the entry's game-progress window.
 * Entry bytes 2 and 3 bound the progress range. In range the script ID is
 * byte 4, otherwise byte 5. 0xFF means "no script": skip the 6-byte entry.
 * When a script runs, r2/r3/r4 are whatever the script routine leaves. */
typedef struct {
    u32 r0, r2, r3, r4;
} ChatboxCmdResult;

static ChatboxCmdResult chatbox_run_script_by_progress(u32 entry_ptr, u32 r5_in) {
    ChatboxCmdResult out;
    u32 range_lo = LD8(entry_ptr + 2);
    u32 range_hi = LD8(entry_ptr + 3);
    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)&eToolkit + oToolkit_GameStatePtr));
    u32 game_progress = LD8((u32)(uintptr_t)game_state + oGameState_GameProgress);
    u32 slot = 5;
    u32 script_id;
    call_chatbox_config_80408D0_result_chatbox_cmdRunScriptByGameProgress_8041748 run;

    if ((s32)game_progress >= (s32)range_lo && (s32)game_progress <= (s32)range_hi) {
        slot = 4;
    }

    script_id = LD8(entry_ptr + slot);

    if (script_id == 0xFF) {
        /* No script: skip this 6-byte entry */
        out.r0 = 1;
        out.r2 = range_hi;
        out.r3 = game_progress;
        out.r4 = entry_ptr + 6;
        return out;
    }

    /* register form: the script routine reads r0, r2 and r3 as inputs, but the
     * generated wrapper only passes r1 and r5, so the guest values must be in place
     * before the call */
    R0 = slot;
    R2 = range_hi;
    R3 = game_progress;
    run = call_chatbox_config_80408D0_chatbox_cmdRunScriptByGameProgress_8041748(script_id, r5_in);

    out.r0 = 1;
    out.r2 = run.r2;
    out.r3 = run.r3;
    out.r4 = run.r4;
    return out;
}

/* chatbox_cmdRunScriptByGameProgress_8041748(r4 = entry, r5, r10 = toolkit) -> r0 r2 r3 r4 */
Next chatbox_cmdRunScriptByGameProgress_8041748(void) {
    ChatboxCmdResult res = chatbox_run_script_by_progress(R4, R5);
    R0 = res.r0;
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041774 ── */
/* chatbox_8041774: 08041774-080417A4 THUMB, bn6f chatbox.s:3865
 *
 * Chatbox script command that branches on a game value. The value is found
 * through off_8043C64, indexed by the command's third byte. If it equals the
 * expected byte, the command jumps to its "match" script, otherwise to its
 * "mismatch" script. A script index of 0xFF means no jump: the script position
 * steps past the command. The command always returns 1.
 */

enum {
    BRANCH_NO_JUMP = 0xFF /* script index: continue with the next command */
};

/* Branch command in a chatbox script; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 ValueIndex;
    u8 ExpectedValue;
    u8 ScriptOnMatch;
    u8 ScriptOnMismatch;
} ChatboxBranchCommand_chatbox_8041774;

typedef struct {
    u32 status;
    u32 expected_value;
    const void *next_command;
} ChatboxStep_chatbox_8041774;

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

static ChatboxStep_chatbox_8041774 chatbox_step_chatbox_8041774(ChatboxBranchCommand_chatbox_8041774 *command,
                                                                Chatbox *chatbox) {
    ChatboxStep_chatbox_8041774 step;

    /* Look up the game value this command tests. */
    u8 *game_value = off_8043C64[command->ValueIndex];
    u32 value = *game_value;

    /* Choose the script to jump to. */
    u32 expected_value = command->ExpectedValue;
    u32 script_idx;
    if (value == expected_value) {
        script_idx = command->ScriptOnMatch;
    } else {
        script_idx = command->ScriptOnMismatch;
    }

    step.status = 1;
    step.expected_value = expected_value;

    if (script_idx != BRANCH_NO_JUMP) {
        /* Start the chosen script; it supplies the new script position. */
        u32 unused_config_output;
        step.next_command = chatbox_config(chatbox, script_idx, &unused_config_output);
    } else {
        step.next_command = command + 1;
    }
    return step;
}

/* chatbox_8041774(r4 = command, r5 = chatbox) -> r0 = 1, r2 = expected value, r4 = next command */
Next chatbox_8041774(void) {
    ChatboxStep_chatbox_8041774 step =
        chatbox_step_chatbox_8041774(G(ChatboxBranchCommand_chatbox_8041774, R4), G(Chatbox, R5));
    R0 = step.status;
    R2 = step.expected_value;
    R4 = (u32)(uintptr_t)step.next_command;
    RETURN_TO_CALLER();
}

/* ── chatbox_stepScriptEntry_80417A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline u32 call_chatbox_config_80408D0_chatbox_stepScriptEntry_80417A4(u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (u32)(uintptr_t)result;
}

/* Layout of the 4-byte "check game version" text script command: the byte at
 * index 3 is the script to jump to in this (Cybeast Falzar) version. */
enum {
    CHATBOX_FALZAR_SCRIPT_ARG_chatbox_stepScriptEntry_80417A4 = 3,
    CHATBOX_ENTRY_SIZE_chatbox_stepScriptEntry_80417A4 = 4,
    CHATBOX_NO_SCRIPT_chatbox_stepScriptEntry_80417A4 = 0xFF
};

/* Run the version-check command of a text script. If it names no script for this
 * version, skip past the command; otherwise start playback of that script.
 * `command` points at the bytes found at address `entry`.
 * Returns the new script cursor. */
static u32 chatbox_step_script_entry(u32 entry, const u8 *command, Chatbox *chatbox) {
    u8 script_id = command[CHATBOX_FALZAR_SCRIPT_ARG_chatbox_stepScriptEntry_80417A4];

    if (script_id == CHATBOX_NO_SCRIPT_chatbox_stepScriptEntry_80417A4) {
        return entry + CHATBOX_ENTRY_SIZE_chatbox_stepScriptEntry_80417A4;
    }

    /* Starting the script moves the cursor to where the callee left it. */
    return call_chatbox_config_80408D0_chatbox_stepScriptEntry_80417A4(script_id, chatbox);
}

/* chatbox_stepScriptEntry_80417A4(r4 = entry, r5) -> r0 = 1, r4 = next entry */
Next chatbox_stepScriptEntry_80417A4(void) {
    R4 = chatbox_step_script_entry(R4, G(u8, R4), G(Chatbox, R5));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_80417C0 ── */
u32 read_event_byte_200AD04(void);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* Layout of this script command: two candidate text script IDs follow its first two bytes. */
enum {
    SCRIPT_ARG_STATE_ZERO = 2,    /* script played when the state byte is zero */
    SCRIPT_ARG_STATE_NONZERO = 3, /* script played when the state byte is non-zero */
    COMMAND_SIZE_chatbox_80417C0 = 4,
    NO_SCRIPT_chatbox_80417C0 = 0xFF /* empty entry: skip the command */
};

/* What the command leaves behind for the script interpreter. */
typedef struct {
    u32 script_value; /* chatbox_config's secondary result, or the empty script ID */
    const u8 *cursor; /* where the script continues */
    bool carry;
    bool overflow;
} ChatboxResult_chatbox_80417C0;

/* Start the text script chosen by the state byte at 0x200AD04, or step over the command
 * if the chosen entry is empty. */
static ChatboxResult_chatbox_80417C0 chatbox_step_chatbox_80417C0(const u8 *command, Chatbox *chatbox) {
    ChatboxResult_chatbox_80417C0 res;
    u32 arg_index = read_event_byte_200AD04() == 0 ? SCRIPT_ARG_STATE_ZERO : SCRIPT_ARG_STATE_NONZERO;
    u32 script_id = command[arg_index];

    if (script_id != NO_SCRIPT_chatbox_80417C0) {
        res.cursor = (const u8 *)chatbox_config(chatbox, script_id, &res.script_value);
        /* A valid ID is below the empty marker, so checking it leaves carry and overflow clear. */
        res.carry = false;
        res.overflow = false;
        return res;
    }

    /* Empty entry: advance past the command; carry and overflow come from that addition. */
    u32 address = (uintptr_t)command;
    u32 next_address = address + COMMAND_SIZE_chatbox_80417C0;

    res.script_value = script_id;
    res.cursor = command + COMMAND_SIZE_chatbox_80417C0;
    res.carry = next_address < address;
    res.overflow = ((~(address ^ COMMAND_SIZE_chatbox_80417C0) & (address ^ next_address)) >> 31) != 0;
    return res;
}

Next chatbox_80417C0(void) {
    ChatboxResult_chatbox_80417C0 res = chatbox_step_chatbox_80417C0(G(const u8, R4), G(Chatbox, R5));
    R0 = 1;
    R4 = (u32)(uintptr_t)res.cursor;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_80417E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline u32 call_chatbox_config_80408D0_chatbox_80417E4(u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (u32)(uintptr_t)result;
}

/* chatbox_80417E4: 080417E4-08041818 THUMB, bn6f chatbox.s:3944
 *
 * Chatbox script command "check key item". The command names a key item and an
 * expected value, followed by three script ids for the outcomes equal, greater
 * and less. An id of 0xFF means "no script": the script cursor then just moves
 * past the command. Otherwise the chosen script is started. */

/* Byte positions within the command, and its total length. */
enum {
    CHECK_KEY_ITEM_INDEX_POS = 2,
    CHECK_KEY_ITEM_EXPECTED_POS = 3,
    CHECK_KEY_ITEM_SCRIPTS_POS = 4,
    CHECK_KEY_ITEM_COMMAND_SIZE = 7
};

/* Order of the three script ids. */
enum { OUTCOME_EQUAL, OUTCOME_GREATER, OUTCOME_LESS };

#define NO_SCRIPT 0xFF

typedef struct {
    u32 keepRunning; /* always 1 */
    u32 scriptPos;   /* position of the chosen script id in the command */
    u32 nextCommand; /* script cursor afterwards */
} chatbox_result_chatbox_80417E4;

static chatbox_result_chatbox_80417E4 chatbox_80417E4_body(const u8 *command, u32 commandAddr, Chatbox *chatbox) {
    chatbox_result_chatbox_80417E4 result;
    u32 ownedFlag = call_CheckKeyItem(command[CHECK_KEY_ITEM_INDEX_POS]);
    u32 expected = command[CHECK_KEY_ITEM_EXPECTED_POS];
    u32 outcome;
    u32 scriptPos;
    u8 scriptId;

    /* The greater-than test is signed. */
    if (ownedFlag == expected) {
        outcome = OUTCOME_EQUAL;
    } else if ((s32)ownedFlag > (s32)expected) {
        outcome = OUTCOME_GREATER;
    } else {
        outcome = OUTCOME_LESS;
    }

    scriptPos = outcome + CHECK_KEY_ITEM_SCRIPTS_POS;
    scriptId = command[scriptPos];

    result.keepRunning = 1;
    result.scriptPos = scriptPos;
    if (scriptId == NO_SCRIPT) {
        /* Nothing to start: skip to the next command. */
        result.nextCommand = commandAddr + CHECK_KEY_ITEM_COMMAND_SIZE;
    } else {
        /* Start the script, which also sets the new cursor. */
        result.nextCommand = call_chatbox_config_80408D0_chatbox_80417E4(scriptId, chatbox);
    }
    return result;
}

/* Thin adapter: reads r4/r5, makes one call, writes the results back. */
Next chatbox_80417E4(void) {
    chatbox_result_chatbox_80417E4 res = chatbox_80417E4_body(G(u8, R4), R4, G(Chatbox, R5));
    R0 = res.keepRunning;
    R2 = res.scriptPos;
    R4 = res.nextCommand;
    RETURN_TO_CALLER();
}

/* ── chatbox_evaluateChipScript_8041818 ── */
/* register form: calls GetChipCountOfCode outside this file, which has no typed C interface yet */
static u32 chip_count_of_code(u32 code, u32 code_param) {
    R0 = code;
    R1 = code_param;
    GUEST_CALL(GetChipCountOfCode);
    return R0;
}

/* register form: calls chatbox_countChipAcrossFolders outside this file, which has no typed C interface yet */
static u32 chip_limit_of_code(u32 code, u32 code_param) {
    R0 = code;
    R1 = code_param;
    GUEST_CALL(chatbox_countChipAcrossFolders);
    return R0;
}

/* register form: calls GetTotalChipCount outside this file, which has no typed C interface yet */
static u32 total_chip_count(u32 code) {
    R0 = code;
    GUEST_CALL(GetTotalChipCount);
    return R0;
}

/* register form: calls chatbox_config_80408D0 outside this file, which has no typed C interface yet;
 * the callee overwrites R1, R4, and leaves C/V flags that callers observe on return */
static u32 trigger_script(u32 script_id, u32 *r4_out, u32 *flag_a_out, u32 *flag_b_out) {
    R1 = script_id;
    GUEST_CALL(chatbox_config_80408D0);
    *r4_out = R4;
    /* Encode callee C,V into (a,b) so that SET_FLAGS_ADD(a,b) reproduces them:
     * c=1,v=0 → 0xFFFFFFFF+1; c=0,v=1 → 0x7FFFFFFF+1; c=1,v=1 → 0x80000000+0x80000001; c=0,v=0 → 0+0 */
    u32 carry = CARRY_FLAG();
    u32 over = OVERFLOW_FLAG();
    if (carry && over) {
        *flag_a_out = 0x80000000;
        *flag_b_out = 0x80000001;
    } else if (carry) {
        *flag_a_out = 0xFFFFFFFF;
        *flag_b_out = 1;
    } else if (over) {
        *flag_a_out = 0x7FFFFFFF;
        *flag_b_out = 1;
    } else {
        *flag_a_out = 0;
        *flag_b_out = 0;
    }
    return R1;
}

/* Three-way signed comparison index: 0=equal, 1=greater, 2=less */
static u32 cmp_index(s32 a, s32 b) {
    if (a == b) {
        return 0;
    }
    if (a > b) {
        return 1;
    }
    return 2;
}

typedef struct {
    u32 r1, r2, r4;
    u32 flag_a, flag_b;
} ChatboxRes;

/* Evaluate a chatbox chip-condition script record at *ptr, advancing past it or triggering a script.
 * Returns the new r1 (script ID or 0xFF), r2 (comparison offset), r4 (pointer advance),
 * and (flag_a, flag_b) to feed SET_FLAGS_ADD for the correct C/V at return. */
static ChatboxRes eval_chip_script(u8 *ptr) {
    ChatboxRes res;
    u32 opcode = ptr[1];
    u32 code = ptr[2] | ((u32)ptr[3] << 8);
    u32 count, offset, step;

    if (opcode == 0x2A) {
        /* Total chip count vs threshold at [ptr+4] */
        count = total_chip_count(code);
        offset = 5 + cmp_index(count, ptr[4]);
        step = 8;
    } else if (opcode == 9) {
        /* Chip count minus per-code limit vs threshold at [ptr+5] */
        u32 cp = ptr[4];
        count = chip_count_of_code(code, cp) - chip_limit_of_code(code, cp);
        offset = 6 + cmp_index(count, ptr[5]);
        step = 9;
    } else {
        /* Chip count of code vs threshold at [ptr+5] */
        u32 cp = ptr[4];
        count = chip_count_of_code(code, cp);
        offset = 6 + cmp_index(count, ptr[5]);
        step = 9;
    }

    res.r2 = offset;
    u32 script_byte = ptr[offset];

    if (script_byte != 0xFF) {
        /* Non-terminator: invoke the script handler, which may rewrite r4 */
        res.r1 = trigger_script(script_byte, &res.r4, &res.flag_a, &res.flag_b);
    } else {
        /* Terminator 0xFF: advance record pointer by step (ADDS sets C,V) */
        res.r1 = 0xFF;
        res.r4 = (u32)(uintptr_t)ptr + step;
        res.flag_a = (u32)(uintptr_t)ptr;
        res.flag_b = step;
    }
    return res;
}

/* chatbox_evaluateChipScript_8041818(r4 = script record pointer) → r0=1, r1/r2/r4 updated, flags */
Next chatbox_evaluateChipScript_8041818(void) {
    ChatboxRes res = eval_chip_script(G(u8, R4));
    R1 = res.r1;
    R2 = res.r2;
    R4 = res.r4;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_80418CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_chatbox_80418CC(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    SCRIPT_IDS_OFFSET = 4, /* position of the two script IDs within the command */
    SCRIPT_IF_OWNED = 0,
    SCRIPT_IF_NONE_OWNED = 1,
    SCRIPT_CHOICES = 2,
    NO_SCRIPT_chatbox_80418CC = 0xFF /* script ID meaning "continue with the next command" */
};

/* Key item branch command of the chatbox script, layout as this function uses it. */
typedef struct {
    u8 unk_00[2];
    u8 FirstKeyItem;
    u8 KeyItemCount;
    u8 ScriptIds[SCRIPT_CHOICES];
} KeyItemBranchCommand;

typedef struct {
    u32 script_value;     /* the skipped script ID, or what starting the script reports */
    u32 next_position;    /* script position afterwards */
    bool carry, overflow; /* flags of stepping past the command; false if a script was started */
    bool keeps_flags;     /* a script was started: its carry and overflow flags stand */
} KeyItemBranchResult;

/* Chatbox command: branch on key item ownership.
 * Checks a run of key items and starts one script if at least one of them is owned,
 * another if none is. Also reports which script ID was read (its offset in the command)
 * and the index of the first owned item (the item count if none is). */
static KeyItemBranchResult chatbox_branch_on_key_item(const KeyItemBranchCommand *command, Chatbox *chatbox,
                                                      u32 *id_offset, u32 *owned_index) {
    KeyItemBranchResult result;
    u32 item_count = command->KeyItemCount;
    u32 index = 0;
    u32 choice = SCRIPT_IF_OWNED;

    while (index != item_count) {
        u32 item = command->FirstKeyItem + index;
        if (call_CheckKeyItem_chatbox_80418CC(item) != 0) {
            break;
        }
        index++;
    }
    if (index == item_count) {
        choice = SCRIPT_IF_NONE_OWNED;
    }

    u32 script_id = command->ScriptIds[choice];
    *id_offset = SCRIPT_IDS_OFFSET + choice;
    *owned_index = index;

    if (script_id != NO_SCRIPT_chatbox_80418CC) {
        result.next_position = (uintptr_t)chatbox_config(chatbox, script_id, &result.script_value);
        result.carry = false;
        result.overflow = false;
        result.keeps_flags = true;
    } else {
        /* no script for this outcome: skip past the command */
        u32 position = (uintptr_t)command;
        u32 size = sizeof(KeyItemBranchCommand);
        u32 next = position + size;

        result.script_value = script_id;
        result.next_position = next;
        result.carry = next < position;
        result.overflow = ((~(position ^ size) & (position ^ next)) >> 31) != 0;
        result.keeps_flags = false;
    }
    return result;
}

Next chatbox_80418CC(void) {
    KeyItemBranchResult result = chatbox_branch_on_key_item(G(KeyItemBranchCommand, R4), G(Chatbox, R5), &R2, &R3);
    R4 = result.next_position;
    cpu.c = result.carry | (CARRY_FLAG() & result.keeps_flags);
    cpu.v = result.overflow | (OVERFLOW_FLAG() & result.keeps_flags);
    SET_FLAGS_NZ(R0 = 1);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041904 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_chatbox_8041904(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* Chatbox script command that picks a text script by how many of a run of key
 * items are owned; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 FirstKeyItem;
    u8 KeyItemCount;
    u8 ScriptIfTwoOwned;
    u8 ScriptOtherwise;
} KeyItemCountCommand;

enum {
    OWNED_COUNT_FOR_FIRST_SCRIPT = 2,
    SLOT_SCRIPT_IF_TWO_OWNED = 4, /* byte position of ScriptIfTwoOwned in the command */
    SLOT_SCRIPT_OTHERWISE = 5,    /* byte position of ScriptOtherwise in the command */
    KEY_ITEM_COMMAND_SIZE = 6,
    NO_SCRIPT_chatbox_8041904 = 0xFF
};

/* What the command leaves behind for its caller. */
typedef struct {
    u32 script_value;    /* the chosen script id, or what starting the script handed back */
    u32 script_slot;     /* byte position of the chosen script id in the command */
    u32 checked_count;   /* number of key items checked */
    u32 script_position; /* past this command, or what starting the script returned */
    bool carry;
    bool overflow;
} KeyItemScriptResult_chatbox_8041904;

/* Counts how many of the command's key items the player has, then starts the
 * matching text script (or skips the command when there is none).
 * The carry and overflow passed in are kept when a script is started. */
static KeyItemScriptResult_chatbox_8041904 start_script_for_key_item_count(KeyItemCountCommand *command,
                                                                           Chatbox *chatbox, bool carry,
                                                                           bool overflow) {
    KeyItemScriptResult_chatbox_8041904 result;
    u32 item_count = command->KeyItemCount;
    u32 checked = 0;
    u32 owned = 0;
    u32 script_slot;
    u32 script_id;

    while (checked != item_count) {
        u32 is_owned = call_CheckKeyItem_chatbox_8041904(command->FirstKeyItem + checked);
        checked++;
        if (is_owned != 0) {
            owned++;
        }
    }

    if (owned == OWNED_COUNT_FOR_FIRST_SCRIPT) {
        script_slot = SLOT_SCRIPT_IF_TWO_OWNED;
        script_id = command->ScriptIfTwoOwned;
    } else {
        script_slot = SLOT_SCRIPT_OTHERWISE;
        script_id = command->ScriptOtherwise;
    }

    result.script_slot = script_slot;
    result.checked_count = checked;

    if (script_id == NO_SCRIPT_chatbox_8041904) {
        /* No script: skip the command. Carry and overflow come from this addition. */
        u32 command_address = (uintptr_t)command;
        u32 next_address = command_address + KEY_ITEM_COMMAND_SIZE;

        result.script_value = script_id;
        result.script_position = next_address;
        result.carry = next_address < command_address;
        result.overflow = ((~(command_address ^ KEY_ITEM_COMMAND_SIZE) & (command_address ^ next_address)) >> 31) != 0;
    } else {
        u32 handed_back;

        result.script_position = (uintptr_t)chatbox_config(chatbox, script_id, &handed_back);
        result.script_value = handed_back;
        result.carry = carry;
        result.overflow = overflow;
    }
    return result;
}

/* chatbox_8041904: 08041904-08041944 THUMB, bn6f chatbox.s:4186
 * Returns 1 in r0. r5, r6 and r7 are left as the original leaves them. */
Next chatbox_8041904(void) {
    KeyItemScriptResult_chatbox_8041904 res =
        start_script_for_key_item_count(G(KeyItemCountCommand, R4), G(Chatbox, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = 1, R1 = res.script_value, R2 = res.script_slot, R3 = res.checked_count, R4 = res.script_position;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041944 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleResultRead read_battle_result(void);
/* generated wrapper: eStruct200A008_getBattleResult calls its typed function read_battle_result directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_getBattleResult(void) {
    return read_battle_result().result;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* chatbox_8041944: 08041944-08041964 THUMB, bn6f chatbox.s:4226
 * Looks up the chatbox script queued after the current battle result. If there is one,
 * the chatbox is set up to play it. Otherwise the script record is skipped. */

enum {
    CHATBOX_NO_SCRIPT_chatbox_8041944 = 0xFF, /* empty script slot */
    CHATBOX_RECORD_SKIP = 6                   /* bytes stepped over when the slot is empty */
};

typedef struct {
    u32 scriptValue;  /* the empty-slot marker, or the value chatbox_config hands back */
    u32 scriptOffset; /* position of the script id within the record */
    u32 cursor;       /* the skipped-to record address, or the entry chatbox_config returns */
    bool carry;
    bool overflow;
} ChatboxStep_chatbox_8041944;

static ChatboxStep_chatbox_8041944 chatbox_step_chatbox_8041944(u8 *chatboxRecord, Chatbox *chatbox) {
    ChatboxStep_chatbox_8041944 step;
    u32 battleResult = call_eStruct200A008_getBattleResult();
    u32 scriptOffset = battleResult + 1;
    u8 scriptId = chatboxRecord[scriptOffset];

    step.scriptOffset = scriptOffset;
    if (scriptId == CHATBOX_NO_SCRIPT_chatbox_8041944) {
        /* Nothing queued: skip this record. Carry and overflow come from the address addition. */
        u32 record = (uintptr_t)chatboxRecord;
        u32 next = record + CHATBOX_RECORD_SKIP;

        step.scriptValue = scriptId;
        step.cursor = next;
        step.carry = next < record;
        step.overflow = ((~(record ^ CHATBOX_RECORD_SKIP) & (record ^ next)) >> 31) != 0;
    } else {
        /* Play the script. Carry and overflow end up clear on this path. */
        step.cursor = (uintptr_t)chatbox_config(chatbox, scriptId, &step.scriptValue);
        step.carry = false;
        step.overflow = false;
    }
    return step;
}

Next chatbox_8041944(void) {
    ChatboxStep_chatbox_8041944 step = chatbox_step_chatbox_8041944(G(u8, R4), G(Chatbox, R5));
    R2 = step.scriptOffset;
    R4 = step.cursor;
    SET_FLAGS_NZ(R0 = 1);
    cpu.c = step.carry;
    cpu.v = step.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041964 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagRange test_event_flag_range(u32 flag, u32 count);
typedef struct {
    u32 lastByte;
    bool z;
} call_TestEventFlagRange_result_chatbox_8041964;
/* generated wrapper: TestEventFlagRange calls its typed function test_event_flag_range directly (C values, no guest registers) */
static inline call_TestEventFlagRange_result_chatbox_8041964 call_TestEventFlagRange_chatbox_8041964(u32 flag,
                                                                                                     u32 count) {
    EventFlagRange result = test_event_flag_range(flag, count);
    return (call_TestEventFlagRange_result_chatbox_8041964){result.lastByte, result.allSet == 0};
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
typedef struct {
    u32 value;
    u32 value2;
} call_chatbox_config_80408D0_result_chatbox_8041964;
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline call_chatbox_config_80408D0_result_chatbox_8041964 call_chatbox_config_80408D0_chatbox_8041964(
    u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (call_chatbox_config_80408D0_result_chatbox_8041964){r1_out, (u32)(uintptr_t)result};
}

enum {
    FLAG_RANGE_SIZE = 6,
    SCRIPT_IF_ALL_SET = 2,     /* command byte: script id when the whole flag range is set */
    SCRIPT_IF_NOT_ALL_SET = 3, /* command byte: script id otherwise */
    COMMAND_SIZE = 4,
    NO_JUMP = 0xFF /* script id: go on with the next command */
};

typedef struct {
    u32 script_id;      /* the chosen script id, or what starting that script leaves */
    u32 script_field;   /* which command byte held the script id */
    u32 last_flag_byte; /* from the flag range test */
    u32 position;       /* where the script goes on */
} FlagJump;

/* Script command: test 6 event flags from `flag` on, and jump to one of the command's two scripts by the outcome.
 * A script id of 0xFF goes on behind the command. */
static FlagJump jump_by_event_flags(u32 flag, const u8 *command, Chatbox *chatbox) {
    call_TestEventFlagRange_result_chatbox_8041964 flags =
        call_TestEventFlagRange_chatbox_8041964(flag, FLAG_RANGE_SIZE);
    u32 field = flags.z ? SCRIPT_IF_NOT_ALL_SET : SCRIPT_IF_ALL_SET;
    u32 script_id = command[field];

    if (script_id == NO_JUMP) {
        return (FlagJump){script_id, field, flags.lastByte, (uintptr_t)(command + COMMAND_SIZE)};
    }

    call_chatbox_config_80408D0_result_chatbox_8041964 jump =
        call_chatbox_config_80408D0_chatbox_8041964(script_id, chatbox);
    return (FlagJump){jump.value, field, flags.lastByte, jump.value2};
}

/* chatbox_8041964(r0 = first event flag, r4 = script position, r5 = chatbox) -> r0 = 1, r4 = new script position */
Next chatbox_8041964(void) {
    FlagJump next = jump_by_event_flags(R0, G(const u8, R4), G(Chatbox, R5));
    R1 = next.script_id, R2 = next.script_field, R3 = next.last_flag_byte, R4 = next.position;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_804198C ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    OPERAND_SELECTOR_chatbox_804198C = 2,        /* command byte that picks the table entry */
    SCRIPT_ID_BASE_chatbox_804198C = 3,          /* the script IDs start after the selector */
    NO_SCRIPT_chatbox_804198C = 0xFF,            /* script ID meaning "nothing to show" */
    NO_SCRIPT_COMMAND_SIZE_chatbox_804198C = 0xF /* bytes skipped when there is no script */
};

typedef struct {
    u32 next_script; /* script cursor afterwards */
    bool skipped;    /* no script: carry and overflow below come from moving the cursor */
    bool carry;
    bool overflow;
} ChatboxResult_chatbox_804198C;

/* Script command: pick a text script ID from the command's list and start it,
 * or skip over the command if that entry is empty. */
static ChatboxResult_chatbox_804198C chatbox_804198C_core(u8 *script, Chatbox *chatbox) {
    ChatboxResult_chatbox_804198C out;

    /* The selector picks a pointer whose first byte says which list entry to use. */
    u8 *entry_index = off_8043C64[script[OPERAND_SELECTOR_chatbox_804198C]];
    u32 script_id = script[*entry_index + SCRIPT_ID_BASE_chatbox_804198C];

    if (script_id == NO_SCRIPT_chatbox_804198C) {
        u32 cursor = (uintptr_t)script;
        u32 next = cursor + NO_SCRIPT_COMMAND_SIZE_chatbox_804198C;

        out.next_script = next;
        out.skipped = true;
        out.carry = next < cursor;
        out.overflow = ((~(cursor ^ NO_SCRIPT_COMMAND_SIZE_chatbox_804198C) & (cursor ^ next)) >> 31) != 0;
        return out;
    }

    u32 config_value;
    out.next_script = (uintptr_t)chatbox_config(chatbox, script_id, &config_value);
    out.skipped = false;
    out.carry = false;
    out.overflow = false;
    return out;
}

Next chatbox_804198C(void) {
    ChatboxResult_chatbox_804198C res = chatbox_804198C_core(G(u8, R4), G(Chatbox, R5));
    R4 = res.next_script;
    R0 = 1;
    cpu.c = (res.skipped && res.carry) || (!res.skipped && CARRY_FLAG());
    cpu.v = (res.skipped && res.overflow) || (!res.skipped && OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── chatbox_startCurNaviScript_80419B4 ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
CurPETNaviInfo read_cur_pet_navi(void);

enum {
    PET_NAVI_SCRIPT_SLOTS = 12, /* one script ID for each navi the PET can hold */
    NO_NAVI_SCRIPT = 0xFF       /* script slot holds no script: nothing to start */
};

/* Script command that picks a chatbox script by PET navi; layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 ScriptIds[PET_NAVI_SCRIPT_SLOTS];
} NaviScriptCommand;

/* Result of chatbox_start_cur_navi_script: the command's status, the script
 * position the caller continues with, and the game state address left by the
 * navi lookup. */
typedef struct {
    u32 status;
    const u8 *script_pos;
    u32 game_state;
} NaviScriptStartResult;

/* Start the current PET navi's chatbox script, if one is assigned.
 * The command holds one script ID per navi. If the current navi's slot is
 * empty, the whole command is skipped instead. */
static NaviScriptStartResult chatbox_start_cur_navi_script(const NaviScriptCommand *command, Chatbox *chatbox) {
    NaviScriptStartResult result;
    CurPETNaviInfo pet = read_cur_pet_navi();
    u8 script_id = command->ScriptIds[pet.navi];

    if (script_id == NO_NAVI_SCRIPT) {
        result.script_pos = (const u8 *)(command + 1);
    } else {
        u32 unused_config_value;

        /* The position left by the chatbox setup is the one the caller continues with. */
        result.script_pos = (const u8 *)chatbox_config(chatbox, script_id, &unused_config_value);
    }
    result.status = 1;
    result.game_state = pet.game_state;
    return result;
}

/* chatbox_startCurNaviScript_80419B4: r4 = script position, r5 = chatbox; outputs r0 = 1, r3 = game state, r4 updated. */
Next chatbox_startCurNaviScript_80419B4(void) {
    NaviScriptStartResult result = chatbox_start_cur_navi_script(G(NaviScriptCommand, R4), G(Chatbox, R5));
    R0 = result.status;
    R3 = result.game_state;
    R4 = (u32)(uintptr_t)result.script_pos;
    RETURN_TO_CALLER();
}

/* ── chatbox_processScriptEntry_80419D0 ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
ShopCheckResult check_shop_entry(u32 shop_index);

/* One 5-byte script entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 ShopIndex;       /* shop checked for a locked unique item */
    u8 LockedScriptIdx; /* script used when such an item is locked */
    u8 ScriptIdx;       /* script used otherwise */
} ChatboxScriptEntry;

enum { CHATBOX_SCRIPT_NONE = 0xFF };

typedef struct {
    const void *next_entry; /* where to continue from */
    ShopCheckResult shop;   /* what the shop check left behind */
} ScriptEntryResult_chatbox_processScriptEntry_80419D0;

/* Handles one script entry: picks its script ID and, unless it is empty, configures the
 * chatbox to play it. Continues from what chatbox_config returns if a script was started,
 * otherwise from the following entry. */
static ScriptEntryResult_chatbox_processScriptEntry_80419D0 chatbox_process_script_entry(
    const ChatboxScriptEntry *entry, Chatbox *chatbox) {
    ScriptEntryResult_chatbox_processScriptEntry_80419D0 result;
    result.shop = check_shop_entry(entry->ShopIndex);

    /* A locked unique item selects the alternate script ID. */
    u8 script_idx = result.shop.available != 0 ? entry->LockedScriptIdx : entry->ScriptIdx;

    if (script_idx == CHATBOX_SCRIPT_NONE) {
        result.next_entry = entry + 1;
    } else {
        u32 unused_config_value;
        result.next_entry = chatbox_config(chatbox, script_idx, &unused_config_value);
    }
    return result;
}

/* chatbox_processScriptEntry_80419D0: r4 = entry pointer, r5 = chatbox. Returns r0 = 1. */
Next chatbox_processScriptEntry_80419D0(void) {
    ScriptEntryResult_chatbox_processScriptEntry_80419D0 result =
        chatbox_process_script_entry(G(ChatboxScriptEntry, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = result.shop.entry_address;
    R3 = result.shop.active_flag;
    R4 = (u32)(uintptr_t)result.next_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_80419F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_chatbox_80419F8(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* Chatbox script entry that branches on a PET navi stat (layout as this function uses it). */
typedef struct {
    u8 pad_00[2];
    u8 ThresholdLow; /* 16-bit stat threshold, little-endian */
    u8 ThresholdHigh;
    u8 ScriptAtOrAbove; /* script when the stat is at or above the threshold */
    u8 ScriptBelow;     /* script when the stat is below it */
} ChatboxStatBranchEntry;

enum {
    SCRIPT_AT_OR_ABOVE_OFFSET = 4, /* position of ScriptAtOrAbove in the entry */
    SCRIPT_BELOW_OFFSET = 5,       /* position of ScriptBelow in the entry */
    CHATBOX_NO_SCRIPT_chatbox_80419F8 = 0xFF,
    PET_STAT_HWORD_ID = 0x3E /* navi stat compared with the threshold */
};

typedef struct {
    u32 script_value; /* the skipped script id, or the value the chatbox setup hands back */
    u32 threshold_high_bits;
    u32 script_offset;    /* position in the entry of the chosen script id */
    u32 entry_address;    /* the next entry when skipped, else what the chatbox setup returns */
    bool carry, overflow; /* of the step to the next entry when skipped, else unchanged */
} ChatboxStatBranchResult;

/* Pick a script by the current PET navi's stat and start it, or step past the entry if there is none. */
static ChatboxStatBranchResult run_stat_branch_entry(ChatboxStatBranchEntry *entry, Chatbox *chatbox, bool carry,
                                                     bool overflow) {
    ChatboxStatBranchResult result;

    u32 navi = call_GetCurPETNavi_chatbox_80419F8();
    s32 stat = call_GetCurPETNaviStatsHword(navi, PET_STAT_HWORD_ID);

    u32 threshold_low = entry->ThresholdLow;
    result.threshold_high_bits = entry->ThresholdHigh << 8;
    s32 threshold = threshold_low | result.threshold_high_bits;

    u32 script_id;
    if (stat < threshold) {
        result.script_offset = SCRIPT_BELOW_OFFSET;
        script_id = entry->ScriptBelow;
    } else {
        result.script_offset = SCRIPT_AT_OR_ABOVE_OFFSET;
        script_id = entry->ScriptAtOrAbove;
    }

    if (script_id == CHATBOX_NO_SCRIPT_chatbox_80419F8) {
        u32 address = (uintptr_t)entry;
        u32 size = sizeof(*entry);
        result.script_value = script_id;
        result.entry_address = address + size;
        result.carry = result.entry_address < address;
        result.overflow = ((~(address ^ size) & (address ^ result.entry_address)) >> 31) != 0;
    } else {
        result.entry_address = (uintptr_t)chatbox_config(chatbox, script_id, &result.script_value);
        result.carry = carry;
        result.overflow = overflow;
    }
    return result;
}

/* chatbox_80419F8: 080419F8-08041A28 THUMB, bn6f chatbox.s:4349
 * inputs: r4 r5 r10 lr  outputs: nz c v r0 r1 r2 r3 r4 lr */
Next chatbox_80419F8(void) {
    ChatboxStatBranchResult result =
        run_stat_branch_entry(G(ChatboxStatBranchEntry, R4), G(Chatbox, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = result.script_value, R2 = result.threshold_high_bits, R3 = result.script_offset, R4 = result.entry_address;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041A28 ── */
ChipTally tally_event_chips(u32 category);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* layout as this function uses it: a 4-byte script command holding two alternative text script IDs */
typedef struct {
    u8 pad_00[2];
    u8 ManyChipsScriptIdx;
    u8 FewChipsScriptIdx;
} ChipCountScriptCommand;

enum {
    COUNTED_CHIP_CATEGORY = 6, /* chip category whose event-flagged chips are counted */
    MANY_CHIPS_THRESHOLD = 12, /* this many chips or more selects the "many" script */
    NO_SCRIPT_IDX = 0xFF       /* script ID meaning "nothing to play" */
};

/* Play one of the command's two text scripts, chosen by how many chips of the category are flagged.
 * Returns where the chatbox continues: what the chatbox setup gives for a played script,
 * or the next command when there is nothing to play. */
static u8 *play_chip_count_script(ChipCountScriptCommand *command, Chatbox *chatbox, ChipTally *tally) {
    u32 script_idx;
    u32 config_extra;

    *tally = tally_event_chips(COUNTED_CHIP_CATEGORY);
    if (tally->count < MANY_CHIPS_THRESHOLD) {
        script_idx = command->FewChipsScriptIdx;
    } else {
        script_idx = command->ManyChipsScriptIdx;
    }

    if (script_idx == NO_SCRIPT_IDX) {
        return (u8 *)(command + 1);
    }

    return (u8 *)chatbox_config(chatbox, script_idx, &config_extra);
}

/* chatbox_8041A28: r4 = script command, r5 = chatbox. r4 = where to continue, r0 = 1 always. */
Next chatbox_8041A28(void) {
    ChipTally tally;
    R4 = (u32)(uintptr_t)play_chip_count_script(G(ChipCountScriptCommand, R4), G(Chatbox, R5), &tally);
    R2 = tally.chip_flag;
    R3 = tally.flag_address;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041A4C ── */
u32 count_event_chips(s32 chip_type);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* Script command layout (7 bytes):
 *   +2 chip group, +3 minimum count, +4 maximum count,
 *   +5 script ID if the count is in [min, max], +6 script ID otherwise. */
enum {
    CMD_GROUP = 2,
    CMD_MIN = 3,
    CMD_MAX = 4,
    CMD_SCRIPT_IN_RANGE = 5,
    CMD_SCRIPT_OUT_OF_RANGE = 6,
    CMD_LENGTH = 7,
    NO_SCRIPT_chatbox_8041A4C = 0xFF
};

typedef struct {
    u32 script_value;        /* the script ID, or what starting that script handed back */
    u32 max;                 /* maximum count of the command */
    u32 slot;                /* command offset the script ID was read from */
    const void *next_script; /* where the script goes on */
    bool started;            /* a script was started */
    bool carry, overflow;    /* from stepping past the command; false if a script was started */
} ChipCountBranch_chatbox_8041A4C;

/* Branch the chatbox script on how many chips of a group are counted.
 * A script ID of 0xFF means "just carry on with the next command". */
static ChipCountBranch_chatbox_8041A4C chatbox_branch_on_chip_count(const u8 *script, Chatbox *chatbox) {
    ChipCountBranch_chatbox_8041A4C out;
    s32 count = count_event_chips(byte_8041AB4[script[CMD_GROUP]]);
    u32 min = script[CMD_MIN];
    u32 max = script[CMD_MAX];
    u32 slot = CMD_SCRIPT_OUT_OF_RANGE;

    if (count >= (s32)min && count <= (s32)max) {
        slot = CMD_SCRIPT_IN_RANGE;
    }

    out.max = max;
    out.slot = slot;

    u32 script_id = script[slot];
    if (script_id != NO_SCRIPT_chatbox_8041A4C) {
        out.next_script = chatbox_config(chatbox, script_id, &out.script_value);
        out.started = true;
        out.carry = false;
        out.overflow = false;
    } else {
        u32 command_address = (uintptr_t)script;
        u32 next_address = command_address + CMD_LENGTH;

        out.script_value = script_id;
        out.next_script = script + CMD_LENGTH;
        out.started = false;
        out.carry = next_address < command_address;
        out.overflow = (s32)command_address >= 0 && (s32)next_address < 0;
    }
    return out;
}

Next chatbox_8041A4C(void) {
    ChipCountBranch_chatbox_8041A4C result = chatbox_branch_on_chip_count(G(const u8, R4), G(Chatbox, R5));
    R2 = result.max;
    R3 = result.slot;
    R4 = (u32)(uintptr_t)result.next_script;
    cpu.c = result.carry | (result.started & CARRY_FLAG()),
    cpu.v = result.overflow | (result.started & OVERFLOW_FLAG());
    SET_FLAGS_NZ(R0 = 1);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041A7C ── */
u32 count_event_chips(s32 chip_type);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    CMD_CHIP_SCRIPT_IN_RANGE_OFFSET = 4, /* position of the chosen script ID in the command */
    CMD_CHIP_SCRIPT_OUT_OF_RANGE_OFFSET = 5,

    CMD_CHIP_FIRST_SUBCOMMAND = 0x34,
    CMD_CHIP_NO_SCRIPT = 0xFF
};

/* Script command "branch on chip count", layout as this function uses it */
typedef struct {
    u8 unk_00;
    u8 Subcommand; /* selects which chip group to count (starts at 0x34) */
    u8 MinCount;
    u8 MaxCount;
    u8 ScriptInRange;
    u8 ScriptOutOfRange;
} ChipCountCommand;

typedef struct {
    u32 status;              /* always 1 */
    u32 max_count;           /* left behind by the range check */
    u32 script_offset;       /* left behind by the range check */
    const void *next_cursor; /* script position afterwards */
} ChipCountBranch;

/* Chatbox command: branch to a script depending on whether the number of
 * event-flag chips in a group lies within [min, max]. */
static ChipCountBranch branch_on_chip_count(const ChipCountCommand *command, Chatbox *chatbox) {
    u32 group_index = command->Subcommand - CMD_CHIP_FIRST_SUBCOMMAND;
    s32 count = count_event_chips(byte_8041AB4[group_index]);

    s32 min_count = command->MinCount;
    s32 max_count = command->MaxCount;
    bool in_range = count >= min_count && count <= max_count;

    ChipCountBranch result;
    result.status = 1;
    result.max_count = max_count;
    result.script_offset = in_range ? CMD_CHIP_SCRIPT_IN_RANGE_OFFSET : CMD_CHIP_SCRIPT_OUT_OF_RANGE_OFFSET;

    u32 script_id = in_range ? command->ScriptInRange : command->ScriptOutOfRange;
    if (script_id != CMD_CHIP_NO_SCRIPT) {
        /* switch to the chosen script; it sets the new cursor */
        u32 unused_config_value;
        result.next_cursor = chatbox_config(chatbox, script_id, &unused_config_value);
    } else {
        /* no script for this outcome: continue after the command */
        result.next_cursor = command + 1;
    }
    return result;
}

/* chatbox_8041A7C(r4 = script cursor, r5 = chatbox state) -> r0, r2, r3, r4 */
Next chatbox_8041A7C(void) {
    ChipCountBranch result = branch_on_chip_count(G(const ChipCountCommand, R4), G(Chatbox, R5));
    R0 = result.status;
    R2 = result.max_count;
    R3 = result.script_offset;
    R4 = (u32)(uintptr_t)result.next_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041ABC ── */
struct ReqBBSRankResult reqBBS_read_rank(void);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    CHATBOX_RANK_TABLE_OFFSET = 2,  /* the per-rank text script IDs start here in the command */
    CHATBOX_RANK_COMMAND_SIZE = 7,  /* bytes to skip when the rank has no script */
    CHATBOX_RANK_SCRIPT_NONE = 0xFF /* table entry for "no script at this rank" */
};

typedef struct {
    u32 script_value;   /* the "no script" marker, or the value chatbox_config hands back */
    const void *cursor; /* data pointer after this step */
    bool skipped;       /* no script for this rank: the command was only stepped over */
    bool carry;         /* from stepping over the command; false if a script was started */
    bool overflow;      /* likewise */
} ChatboxRankStep;

/* Start the text script stored for the player's request-BBS rank, or skip the command if there is none. */
static ChatboxRankStep run_rank_script(const u8 *command, Chatbox *chatbox) {
    u32 rank = reqBBS_read_rank().rank;
    u8 script_id = command[CHATBOX_RANK_TABLE_OFFSET + rank];
    ChatboxRankStep step;

    if (script_id == CHATBOX_RANK_SCRIPT_NONE) {
        /* carry and overflow are those of advancing the data pointer past the command */
        u32 address = (uintptr_t)command;
        u32 next_address = address + CHATBOX_RANK_COMMAND_SIZE;
        step.script_value = script_id;
        step.cursor = command + CHATBOX_RANK_COMMAND_SIZE;
        step.skipped = true;
        step.carry = next_address < address;
        step.overflow = ((~address & next_address) >> 31) != 0;
        return step;
    }

    step.cursor = chatbox_config(chatbox, script_id, &step.script_value);
    step.skipped = false;
    step.carry = false;
    step.overflow = false;
    return step;
}

Next chatbox_8041ABC(void) {
    ChatboxRankStep step = run_rank_script(G(const u8, R4), G(Chatbox, R5));
    R0 = 1;
    R4 = (u32)(uintptr_t)step.cursor;
    cpu.c = step.carry || (!step.skipped && CARRY_FLAG());
    cpu.v = step.overflow || (!step.skipped && OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── chatbox_F0_jump ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
RngStep advance_rng_GetRNG(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

/* chatbox_F0_jump: 08041ADC-08041BA4 THUMB, bn6f chatbox.s:4406 */

enum {
    CHAT_NO_SCRIPT = 0xFF, /* empty script slot */

    SUBCOMMAND_JUMP = 0,       /* jump to the script named in the command */
    SUBCOMMAND_JUMP_SAVED = 1, /* jump to the saved script */
    SUBCOMMAND_SAVE = 2,       /* save the script named in the command */

    TARGET_BYTE = 2,          /* position of the script ID in the command */
    TARGET_COMMAND_BYTES = 3, /* length of a command that names a script */
    SAVED_COMMAND_BYTES = 2,  /* length of the jump-to-saved command */

    /* Random jump: the subcommand byte holds the weight count and a flag bit. */
    WEIGHT_COUNT_MASK = 0x3F,
    FLAG_SLOT_SHIFT = 7,
    FIRST_WEIGHT = 2,   /* position of the first weight byte */
    ROLL_DRAW_MASK = 3, /* frame bits that vary the number of RNG draws */
    MIN_ROLL_DRAWS = 2,
    ROLL_MASK = 0x3FF
};

/* What the jump leaves for the text interpreter. */
typedef struct {
    u32 lookup_offset;      /* saved-script field offset, or the length of a random command's weight list */
    u32 running_weight;     /* weight sum at the chosen entry of a random jump */
    const void *next_entry; /* where the script continues */
    u32 flag_slot;          /* 1 when EVENT_1709 shifts the weights of a random jump */
    u32 chosen_entry;       /* position picked by a random jump */
} ChatboxJump;

/* Starts the named script. An empty ID just skips the command at `command`. */
static ChatboxJump dispatch_script_id(const u8 *command, Chatbox *chat, u32 script_id, ChatboxJump jump) {
    if (script_id == CHAT_NO_SCRIPT) {
        jump.next_entry = command + TARGET_COMMAND_BYTES;
    } else {
        u32 config_detail;
        jump.next_entry = chatbox_config(chat, script_id, &config_detail);
    }
    return jump;
}

static ChatboxJump chatbox_F0_jump_body(u8 *script, Chatbox *chat, u32 lookup_offset, u32 running_weight, u32 flag_slot,
                                        u32 chosen_entry) {
    u32 type = script[1];
    ChatboxJump jump = {lookup_offset, running_weight, script, flag_slot, chosen_entry};

    if (type == SUBCOMMAND_SAVE) {
        /* Store the script ID as pending (unless empty), then skip the command. */
        u32 script_id = script[TARGET_BYTE];
        if (script_id != CHAT_NO_SCRIPT) {
            chat->SavedScriptIdx = script_id;
            jump.lookup_offset = offsetof(Chatbox, SavedScriptIdx);
        }
        jump.next_entry = script + TARGET_COMMAND_BYTES;
        return jump;
    }

    if (type == SUBCOMMAND_JUMP_SAVED) {
        /* Run the pending script, or skip the command if none is pending. */
        u32 script_id = chat->SavedScriptIdx;
        jump.lookup_offset = offsetof(Chatbox, SavedScriptIdx);
        if (script_id == CHAT_NO_SCRIPT) {
            jump.next_entry = script + SAVED_COMMAND_BYTES;
        } else {
            u32 config_detail;
            jump.next_entry = chatbox_config(chat, script_id, &config_detail);
        }
        return jump;
    }

    if (type == SUBCOMMAND_JUMP) {
        return dispatch_script_id(script, chat, script[TARGET_BYTE], jump);
    }

    /* Other types: choose one of the following entries by a weighted random roll. */

    /* Roll a 10-bit random value, drawn a frame-dependent number of times. */
    u32 frame = *eToolkit.CurFramePtr;
    u32 roll_count = (frame & ROLL_DRAW_MASK) + MIN_ROLL_DRAWS;
    u32 roll = 0;
    for (u32 i = 0; i < roll_count; i++) {
        roll = advance_rng_GetRNG().result;
    }
    roll &= ROLL_MASK;

    /* The top bit of the type byte is used only if EVENT_1709 is set. */
    EventFlagByte flag = story_flag_test_from_immediate(EVENT_1709 >> 8, EVENT_1709 & 0xFF);
    u32 slot = (flag.value & flag.mask) != 0 ? type >> FLAG_SLOT_SHIFT : 0;

    u32 last_weight = (type & WEIGHT_COUNT_MASK) + FIRST_WEIGHT;
    u32 first_weight = slot + FIRST_WEIGHT;

    /* Total weight: sum of the bytes from the last one down to the first (read at least once). */
    u32 total = 0;
    u32 k = last_weight;
    do {
        total += script[k];
        k--;
    } while (k >= first_weight);

    u32 remainder = bios_divide(roll, total).remainder;

    /* Walk forward; take the first entry whose running weight exceeds the remainder.
     * If none does, fall back to the first weight position. */
    u32 running = 0;
    u32 entry = first_weight;
    do {
        running += script[entry];
        if (running > remainder) {
            break;
        }
        entry++;
    } while (entry <= last_weight);
    if (running <= remainder) {
        entry = FIRST_WEIGHT;
    }

    u32 skip = (type & WEIGHT_COUNT_MASK) + 1; /* subcommand byte and weights */
    u8 *list = &script[skip];
    u32 script_id = list[entry];

    jump.lookup_offset = skip;
    jump.running_weight = running;
    jump.flag_slot = slot;
    jump.chosen_entry = entry;
    return dispatch_script_id(list + skip - 1, chat, script_id, jump);
}

/* chatbox_F0_jump: inputs r4 r5 r10, outputs r0 r2 r3 r4 r6 r7 */
Next chatbox_F0_jump(void) {
    ChatboxJump out = chatbox_F0_jump_body(G(u8, R4), G(Chatbox, R5), R2, R3, R6, R7);
    R0 = 1;
    R2 = out.lookup_offset;
    R3 = out.running_weight;
    R4 = (u32)(uintptr_t)out.next_entry;
    R6 = out.flag_slot;
    R7 = out.chosen_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_F1_textspeed ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);

enum {
    TEXT_SPEED_COMMAND_SIZE = 3 /* bytes of the 0xF1 script command */
};

/* The chatbox's per-character text speed counter, layout as this function uses it */
typedef struct {
    u8 pad_000[0x1F3];
    u8 TextSpeedCounter;
} ChatboxTextSpeedRecord;

/* Applies the text speed from a script command (its speed byte) to the chatbox.
 * The counter gets speed+1, and speed 0 forces it to 1 and selects the instant-print flag.
 * Otherwise the 0x0800 flag is set. Stores the chatbox flag word that results in flags_word
 * and returns the script pointer advanced past the command. */
static u32 chatbox_apply_text_speed(Rec_chatbox_apply_text_speed_script *script, Chatbox *chatbox, u32 *flags_word) {
    ChatboxTextSpeedRecord *speed_record = (ChatboxTextSpeedRecord *)chatbox;
    u8 text_speed = script->unk_02;
    chatbox->TextScriptPrintSpeed = text_speed;

    speed_record->TextSpeedCounter = text_speed + 1;
    if (text_speed == 0) {
        /* Speed 0 is the instant setting: the counter is forced to 1 */
        speed_record->TextSpeedCounter = 1;
        *flags_word = chatbox_set_flags(FLAGS_3E_UNK_0040, chatbox);
    } else {
        *flags_word = chatbox_set_flags(FLAGS_3E_UNK_0800, chatbox);
    }
    return (uintptr_t)script + TEXT_SPEED_COMMAND_SIZE;
}

/* chatbox_F1_textspeed(r4 = script, r5 = chatbox) -> r0 = 1, r2 = 0x1F3, r4 = script + 3 */
Next chatbox_F1_textspeed(void) {
    u32 flags_word;
    R4 = chatbox_apply_text_speed(G(Rec_chatbox_apply_text_speed_script, R4), G(Chatbox, R5), &flags_word);
    /* The original loads the counter offset into r2 on every path and leaves it there */
    R2 = 0x1F3;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_F2_clearmsgbox ── */
/* Chatbox text-script opcode F2 ("clear message box"): abandon the message
 * currently being printed, reset the chatbox's print state, and resume the
 * text script at the opcode that follows this one. */

void chatbox_or_eFlags2009F38(u32 bits);
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_buffers(Chatbox *chatbox);

enum {
    CLEAR_MSGBOX_EVENT_FLAGS = 0x200, /* bits raised in eFlags2009F38 when a message is cleared */
    DEFAULT_PRINT_DELAY = 4           /* print delay a fresh message starts with */
};

/* What the F2 handler hands back to its caller. */
typedef struct {
    u32 result;       /* always 1 (opcode handled) */
    u32 field_offset; /* last chatbox field offset read from the offset table */
    u32 script_ptr;   /* text-script pointer advanced past the opcode */
} ClearMsgboxResult;

/* script_ptr: current text-script pointer (at the opcode);
 * chatbox:    the chatbox object. */
static ClearMsgboxResult clear_msgbox(u32 script_ptr, Chatbox *chatbox) {
    ClearMsgboxResult out;

    /* Raise the message-cleared event flags. */
    chatbox_or_eFlags2009F38(CLEAR_MSGBOX_EVENT_FLAGS);

    /* If a print speed is configured, mirror that in the 3E flag word:
     * set bit 0, clear bit 6. */
    if (chatbox->TextScriptPrintSpeed != 0) {
        chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);
        chatbox_clear_flags(FLAGS_3E_UNK_0040, chatbox);
    }

    /* Stop the "text finished" / "waiting for input" 3E flags. */
    chatbox_clear_flags(FLAGS_3E_UNK_0400 | FLAGS_3E_UNK_0800, chatbox);

    /* Step the interpreter past this opcode and reset the print state. */
    script_ptr += 1;
    chatbox->CurrTextScriptPtr = script_ptr;

    chatbox->CommandState = 0;
    *(u32 *)&chatbox->TextScriptTimer = 0; /* word store: wider than the timer member */
    chatbox->ChoicesPageTag = 0;
    chatbox->CurrLine = 0;
    chatbox->BoxIconAnimIdx = 0;
    chatbox->DroppedName = 0;
    *(u32 *)&chatbox->ChoiceSlotCount = 0; /* word store: wider than the count member */
    chatbox->PrintDelay = DEFAULT_PRINT_DELAY;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->ScriptYieldFlag = 1;

    /* Carry the current character index over to Unk_94, then have the
     * shared buffer routine reset and clear the print buffers. */
    chatbox->Unk_94 = chatbox->TextScriptCharIdx;
    chatbox_clear_buffers(chatbox);

    /* Zero the two halfword scratch fields named by the offset table. */
    const Rec_off_8041C48 *field_table = &off_8041C48;
    u8 *chatbox_bytes = (u8 *)chatbox;
    *(u16 *)&chatbox_bytes[field_table->unk_00] = 0;
    u32 last_offset = field_table->unk_04;
    *(u16 *)&chatbox_bytes[last_offset] = 0;

    out.result = 1;
    out.field_offset = last_offset;
    out.script_ptr = script_ptr;
    return out;
}

/* r3 and r5 are left untouched. */
Next chatbox_F2_clearmsgbox(void) {
    ClearMsgboxResult out = clear_msgbox(R4, G(Chatbox, R5));
    R0 = out.result;
    R2 = out.field_offset;
    R4 = out.script_ptr;
    RETURN_TO_CALLER();
}

/* ── chatbox_F3_control ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_chatbox_F3_control(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38_chatbox_F3_control(u32 mask) {
    clear_eflags_bits(mask);
}

/* chatbox_F3_control: 08041C54-08041C84 THUMB, bn6f chatbox.s:4624 */

enum {
    CHATBOX_OP_SET_DEFAULT_FLAG = 0,
    CHATBOX_OP_CLEAR_DEFAULT_FLAG = 1,
    CHATBOX_DEFAULT_FLAG = 0x40,
    CHATBOX_F3_DEFAULT_SIZE = 2,
    CHATBOX_F3_EXPLICIT_SIZE = 3
};

/* Apply the chatbox control command and return its length in script bytes. */
static u32 chatbox_F3_step(const u8 *script) {
    u8 opcode = script[1];

    if (opcode == CHATBOX_OP_SET_DEFAULT_FLAG) {
        call_chatbox_set_eFlags2009F38_chatbox_F3_control(CHATBOX_DEFAULT_FLAG);
        return CHATBOX_F3_DEFAULT_SIZE;
    }

    if (opcode == CHATBOX_OP_CLEAR_DEFAULT_FLAG) {
        call_chatbox_clear_eFlags2009F38_chatbox_F3_control(CHATBOX_DEFAULT_FLAG);
        return CHATBOX_F3_DEFAULT_SIZE;
    }

    /* Extended commands supply their own flag bits. */
    u8 bits = script[CHATBOX_F3_DEFAULT_SIZE];
    call_chatbox_set_eFlags2009F38_chatbox_F3_control(bits);
    return CHATBOX_F3_EXPLICIT_SIZE;
}

/* chatbox_F3_control: r4 = script position -> r4 advanced, r0 = 1 */
Next chatbox_F3_control(void) {
    R4 += chatbox_F3_step(G(u8, R4));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_F4_unk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r4, r5, r6, r7, r10;
} call_chatbox_8041DF4_result;
/* register form: generated wrapper: chatbox_8041DF4 has no typed C interface yet */
static inline call_chatbox_8041DF4_result call_chatbox_8041DF4(u32 r0, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_8041DF4);
    return (call_chatbox_8041DF4_result){R0, R2, R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r2, r3;
    Rec_PlaySoundEffect_result_chatbox_F4_unk_r4 *r4;
    Chatbox *r5;
    u32 r6, r7, r10;
} call_PlaySoundEffect_result_chatbox_F4_unk;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_F4_unk call_PlaySoundEffect_chatbox_F4_unk(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_F4_unk){
        R2, R3, G(Rec_PlaySoundEffect_result_chatbox_F4_unk_r4, R4), G(Chatbox, R5), R6, R7, R10};
}

/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline void call_GiveItem_chatbox_F4_unk(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
}

typedef struct {
    u32 r2, r3, r6, r7;
} call_TakeItem_result_chatbox_F4_unk;
/* register form: generated wrapper: TakeItem has no typed C interface yet */
static inline call_TakeItem_result_chatbox_F4_unk call_TakeItem_chatbox_F4_unk(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TakeItem);
    return (call_TakeItem_result_chatbox_F4_unk){R2, R3, R6, R7};
}

/* register form: generated wrapper: keyItems_RemoveFromInventoryAndGive_803CDF8 has no typed C interface yet */
static inline void call_keyItems_RemoveFromInventoryAndGive_803CDF8_chatbox_F4_unk(u32 r0, u32 r1, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(keyItems_RemoveFromInventoryAndGive_803CDF8);
}

/* Item ID byte meaning "use the number the script computed in ParamC". */
#define ITEM_FROM_PARAM_C 0xFF
/* ParamC value that maps to a displayed text parameter of 1 is this one. */
#define PARAM_C_TEXT_BASE 0x72

enum {
    ITEM_COMMAND_TAKE = 1,
    ITEM_COMMAND_GIVE_KEY_ITEM = 2,
    /* any other value gives a regular item */
};

typedef struct {
    u32 result; /* 1 when the item command ran, else what chatbox_8041DF4 returned */
    u32 script; /* script position */
    u32 chatbox;
} ItemCommandState;

/* register form: chatbox_8041DF4 runs on top of this command's saved return
 * address and may pop it to return to the interpreter itself, so the frame has
 * to be on the guest stack and SP tells whether it did.
 * Returns true if the callee already ended the command. */
static bool resolve_item_command(u32 *command, u32 *r2, u32 *script, u32 *chatbox) {
    u32 entry_sp = SP;
    SP = entry_sp - 4;
    ST32(entry_sp - 4, LR);

    call_chatbox_8041DF4_result resolved = call_chatbox_8041DF4(*command, *r2, *script, *chatbox);

    bool command_ended = (SP == entry_sp);
    SP = entry_sp;

    *command = resolved.r0;
    *r2 = resolved.r2;
    *script = resolved.r4;
    *chatbox = resolved.r5;
    return command_ended;
}

/* Chatbox script command F4: give or take an item.
 * Command layout: [F4] [sub-command] [item] [quantity/code]. */
static ItemCommandState chatbox_item_command(u32 script, u32 chatbox, u32 r2, u32 r9, u32 r11, u32 r12) {
    u32 command = LD8(script + 1);

    /* Sub-commands 0x10-0x1F are first resolved by chatbox_8041DF4. */
    if ((command & 0xF0) == 0x10) {
        if (resolve_item_command(&command, &r2, &script, &chatbox)) {
            ItemCommandState ended = {command, script, chatbox};
            return ended;
        }
    }

    if (command == ITEM_COMMAND_TAKE) {
        call_TakeItem_chatbox_F4_unk(LD8(script + 2), LD8(script + 3));
    } else if (command == ITEM_COMMAND_GIVE_KEY_ITEM) {
        call_PlaySoundEffect_result_chatbox_F4_unk sound = call_PlaySoundEffect_chatbox_F4_unk(SOUND_UNK_73, r2);
        call_keyItems_RemoveFromInventoryAndGive_803CDF8_chatbox_F4_unk(sound.r4->unk_02, sound.r4->unk_03,
                                                                        (uintptr_t)sound.r5, sound.r7);
    } else {
        call_PlaySoundEffect_result_chatbox_F4_unk sound = call_PlaySoundEffect_chatbox_F4_unk(SOUND_UNK_73, r2);
        u32 item = sound.r4->unk_02;

        if (item == ITEM_FROM_PARAM_C) {
            item = sound.r5->TextParam3;
            sound.r5->TextParam1 = item - PARAM_C_TEXT_BASE + 1;
        }
        call_GiveItem_chatbox_F4_unk(item, sound.r4->unk_03, (uintptr_t)sound.r5, sound.r7, r9, r11, r12);
    }

    /* The script pointer and chatbox are kept across the item calls. */
    ItemCommandState next = {1, script + 4, chatbox};
    return next;
}

Next chatbox_F4_unk(void) {
    ItemCommandState next = chatbox_item_command(R4, R5, R2, R9, R11, R12);
    R0 = next.result;
    R4 = next.script;
    R5 = next.chatbox;
    RETURN_TO_CALLER();
}

/* ── chatbox_F5_mugshot ── */
/* register form: calls chatbox_maskFlags_3e outside this file, which has no typed C interface yet */
static bool chatbox_flag_3e_is_set(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_maskFlags_3e);
    return !ZERO_FLAG(); /* Z=0 when (flags & mask) != 0, i.e. the flag is set */
}

/* register form: calls chatbox_setflags_3e outside this file, which has no typed C interface yet */
static void chatbox_flag_3e_set(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_setflags_3e);
}

/* register form: calls chatbox_clearFlags_3e outside this file, which has no typed C interface yet */
static void chatbox_flag_3e_clear(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_clearFlags_3e);
}

/* register form: calls chatbox_loadMugshotPortrait_8040B3A outside this file, which has no typed C interface yet.
   After the call, R1/R2/R3/R7 hold the callee's output values; the adapter does not
   rewrite them. */
static void mugshot_refresh(u32 mugshot_id, u32 flag) {
    R0 = mugshot_id;
    R1 = flag;
    GUEST_CALL(chatbox_loadMugshotPortrait_8040B3A);
}

/* Process one chatbox F5 (mugshot) command.
 * cmd points at the 3-byte command record, chatbox is the chatbox struct base.
 * Returns the advanced command pointer.
 * On the subcmd==3 and subcmd==4 paths the original explicitly leaves a register
 * (r1 or r2) that is not produced by any callee; those are written here in
 * register form because the thin adapter cannot branch to decide which output
 * to write on the non-GUEST_CALL paths (on the default path the GUEST_CALL in
 * mugshot_refresh already populates r1/r2/r3/r7 and must not be overwritten). */
static u32 chatbox_process_mugshot(Rec_chatbox_process_mugshot_cmd *cmd, u32 chatbox) {
    u8 subcmd = LD8((u32)(uintptr_t)cmd + 1);

    if (subcmd == 1) {
        /* Deactivate mugshot */
        chatbox_flag_3e_clear(FLAGS_3E_MUGSHOT_ACTIVE);
        return (u32)(uintptr_t)cmd + 2;
    }
    if (subcmd == 2) {
        /* Set palette index directly */
        ST8(chatbox + oChatbox_MugshotPaletteIdx, LD8((u32)(uintptr_t)cmd + 2));
        return (u32)(uintptr_t)cmd + 3;
    }
    if (subcmd == 3) {
        /* Set face/eye override bytes at 0x1F0 and 0x1F1 */
        u8 val = LD8((u32)(uintptr_t)cmd + 2);
        ST8(chatbox + 0x1F0, val);
        ST8(chatbox + 0x1F1, val);
        /* register form: r1 = 0x1f1 is a computed output of this path
           (ldr r1, off_8041DB8 in the original); the adapter must not
           unconditionally write r1 because on the default path r1 comes
           from the callee GUEST_CALL and must not be clobbered. */
        R1 = 0x1F1;
        return (u32)(uintptr_t)cmd + 3;
    }
    if (subcmd == 4) {
        /* Set mugshot ID as a 32-bit value at offset 0x90 */
        ST32(chatbox + 0x90, (u32)LD8((u32)(uintptr_t)cmd + 2));
        /* register form: r2 = 0x90 is a computed output of this path
           (mov r2, #0x90 in the original); same rationale as r1 above. */
        R2 = 0x90;
        return (u32)(uintptr_t)cmd + 3;
    }

    /* Default: activate and fully configure the mugshot */
    if (!chatbox_flag_3e_is_set(FLAGS_3E_MUGSHOT_ACTIVE)) {
        chatbox_flag_3e_set(FLAGS_3E_MUGSHOT_ACTIVE);
        chatbox_flag_3e_set(FLAGS_3E_UNK_0004);
        if (!chatbox_flag_3e_is_set(0x1000)) {
            ST32(chatbox + oChatbox_MugshotColorFilter_40, 0x18C6);
        }
    }

    u8 mugshot_id = LD8((u32)(uintptr_t)cmd + 2);

    /* Look up palette index in (id, palette) table terminated by 0xFF */
    u8 palette_idx = 0;
    {
        u32 tbl = A_byte_8044244;
        u8 entry;
        while ((entry = LD8(tbl)) != 0xFF) {
            if (entry == mugshot_id) {
                palette_idx = LD8(tbl + 1);
                break;
            }
            tbl += 2;
        }
    }
    ST8(chatbox + oChatbox_MugshotPaletteIdx, palette_idx);

    /* Display-state byte: keep 3 from field 0x1F0, otherwise 0 */
    u8 unk_1f0 = LD8(chatbox + 0x1F0);
    u8 extra_byte = (unk_1f0 == 3) ? unk_1f0 : 0;
    u8 flag_byte = 1;

    /* Look up display data in second (id, value) table terminated by 0xFF */
    {
        u32 tbl = A_byte_8044260;
        u8 entry;
        while ((entry = LD8(tbl)) != 0xFF) {
            if (entry == mugshot_id) {
                extra_byte = LD8(tbl + 1);
                flag_byte = 0;
                break;
            }
            tbl += 2;
        }
    }

    ST8(chatbox + oChatbox_ScriptTokenParam, flag_byte);
    ST8(chatbox + oChatbox_ChoiceNumOptions, extra_byte);
    ST8(chatbox + 0x98, extra_byte);
    ST8(chatbox + oChatbox_PageLoadReset, 0xFF);

    /* Trigger mugshot graphic refresh; callee sets R1/R2/R3/R7 as side effects */
    mugshot_refresh(mugshot_id, flag_byte);

    return (u32)(uintptr_t)cmd + 3;
}

/* chatbox_F5_mugshot(r4 = cmd, r5 = chatbox) -> r0=1, nz/c/v from final ADDS+MOV */
Next chatbox_F5_mugshot(void) {
    u32 old_r4 = R4;
    R4 = chatbox_process_mugshot(G(Rec_chatbox_process_mugshot_cmd, R4), R5);
    R0 = 1;
    SET_FLAGS_ADD(old_r4, R4 - old_r4);
    RETURN_TO_CALLER();
}

/* ── chatbox_F6_textcolor ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

enum { TEXT_PALETTE_BYTES = 0x20 };

typedef struct {
    u32 next_command;
    CopyByEightWordsResult copy;
} ChatboxTextColorResult;

/* Script command: copy one text palette into the chatbox tile row scratch buffer.
 * A zero source flag (command byte +1) picks a row of the chatbox text palettes by the index
 * (command byte +2); otherwise the source address comes from the chatbox's text parameters,
 * at the same index. Returns the address of the next script command and the copy's result. */
static ChatboxTextColorResult chatbox_textcolor_copy(const Rec_chatbox_textcolor_copy_entry *entry,
                                                     const Chatbox *chatbox, u32 saved_word) {
    ChatboxTextColorResult result;
    u32 palette_index = entry->unk_02;
    u32 source;

    if (entry->unk_01 == 0) {
        source = A_chatboxTextPalettes_86B7AA0 + (palette_index << 5);
    } else {
        source = (&chatbox->TextParam1)[palette_index];
    }

    result.copy =
        copy_by_eight_words_CopyByEightWords(source, A_chatboxTileRowScratchBuf, TEXT_PALETTE_BYTES, saved_word);
    result.next_command = (uintptr_t)(entry + 1);
    return result;
}

/* chatbox_F6_textcolor(r4 = script command, r5 = chatbox) -> r0 = 1, r4 = next command;
 * r2 as the copy leaves it, r3 unchanged */
Next chatbox_F6_textcolor(void) {
    ChatboxTextColorResult r = chatbox_textcolor_copy(G(Rec_chatbox_textcolor_copy_entry, R4), G(Chatbox, R5), R3);
    R0 = 1;
    R2 = r.copy.size;
    R4 = r.next_command;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041DF4 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 give_chips_for_flagged_ids(u32 give_status);
GiveChipsResult give_chips_keeping_status(u32 chipIdx, u32 codeLetter, u32 count, u32 priorStatus);
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
u32 set_chip_quantity(u32 chipIndex, u32 chipCode, u32 quantity);

/* Chatbox script command: sub-commands 0x10..0x12 change the player's chips.
 * Command layout: [0] opcode, [1] sub-command, [2..3] chip id (little endian),
 * [4] chip code, [5] quantity. */
enum {
    CHIP_CMD_GIVE = 0x10,
    CHIP_CMD_TAKE = 0x11,
    CHIP_CMD_SET_QUANTITY = 0x12,
};

/* Bytes the script advances by. */
enum {
    CHIP_CMD_LENGTH = 6,
    OTHER_CMD_LENGTH = 2,
};

/* Script values meaning "use the chatbox's parameter instead". */
#define CHIP_ID_FROM_PARAM   0xFFFF
#define CHIP_CODE_FROM_PARAM 0xFF

typedef struct {
    u32 chip_count;  /* count value the chip routine hands back */
    u32 next_script; /* address of the following script command */
} ChipCommandResult;

/* Read the unaligned 16-bit chip id stored in the command. */
static u32 read_script_chip_id(Rec_read_script_chip_id_script *script) {
    u32 low = script->unk_02;
    u32 high = script->unk_03;
    return low | (high << 8);
}

/* Run one chip command and return the script position just past it. */
static ChipCommandResult run_chip_command(u32 command, u32 sound_param, u32 pack_status,
                                          Rec_read_script_chip_id_script *script, Chatbox *chatbox) {
    ChipCommandResult result;

    switch (command) {
    case CHIP_CMD_GIVE: {
        play_sound_effect(SOUND_UNK_73, sound_param);

        u32 chip_id = read_script_chip_id(script);
        if (chip_id == CHIP_ID_FROM_PARAM) {
            chip_id = chatbox->TextParam3;
        }

        u32 code = script->unk_04;
        if (code == CHIP_CODE_FROM_PARAM) {
            code = chatbox->TextParam4;
        }

        u32 quantity = script->unk_05;
        result.chip_count = give_chips_keeping_status(chip_id, code, quantity, pack_status).countField;
        result.next_script = (uintptr_t)script + CHIP_CMD_LENGTH;
        break;
    }
    case CHIP_CMD_TAKE: {
        u32 chip_id = read_script_chip_id(script);
        u32 code = script->unk_04;
        u32 quantity = script->unk_05;
        result.chip_count = take_chips(chip_id, code, quantity).amount;
        result.next_script = (uintptr_t)script + CHIP_CMD_LENGTH;
        break;
    }
    case CHIP_CMD_SET_QUANTITY: {
        play_sound_effect(SOUND_UNK_73, sound_param);

        u32 chip_id = read_script_chip_id(script);
        u32 code = script->unk_04;
        u32 quantity = script->unk_05;
        result.chip_count = set_chip_quantity(chip_id, code, quantity);
        result.next_script = (uintptr_t)script + CHIP_CMD_LENGTH;
        break;
    }
    default: {
        /* Any other sub-command is only two bytes long. */
        play_sound_effect(SOUND_UNK_73, sound_param);
        result.chip_count = give_chips_for_flagged_ids(pack_status);
        result.next_script = (uintptr_t)script + OTHER_CMD_LENGTH;
        break;
    }
    }
    return result;
}

/* chatbox_8041DF4(r0 = sub-command, r2, r4 = script pointer, r5 = chatbox)
 * -> r0 = 1, r4 = next script command */
/* register form: the return address is not in LR on entry. The script dispatcher
 * pushed it on the stack, and this handler must pop it (SP + 4) and return there. */
Next chatbox_8041DF4(void) {
    u32 chatbox = R5, saved_r6 = R6, saved_r7 = R7;
    ChipCommandResult result = run_chip_command(R0, R2, R3, G(Rec_read_script_chip_id_script, R4), G(Chatbox, R5));
    R2 = result.chip_count;
    R4 = result.next_script;
    R5 = chatbox;
    R6 = saved_r6;
    R7 = saved_r7;
    R0 = 1;
    LR = LD32(SP);
    SP += 4;
    RETURN_TO_CALLER();
}

/* ── chatbox_F8_playeranimation ── */
/* layout as this function uses it: the script command that selects a player-animation handler */
typedef struct {
    u8 unk_00;
    u8 Subcommand;
} PlayerAnimationScript;

enum {
    PLAYER_ANIM_LOCK = 0,
    PLAYER_ANIM_FIXED = 1,
    PLAYER_ANIM_UNLOCK = 2,
    PLAYER_ANIM_WAIT_STEP = 3,
    PLAYER_ANIM_SYNC_TEXT_STATE = 4,
    PLAYER_ANIM_FIXED_ALT = 5,
    PLAYER_ANIM_SYNC_TEXT_STATE_ALT = 6,
};

typedef struct {
    u32 status;        /* what the handler reports to the script interpreter */
    u32 anim_value;    /* saved player state or animation index, when the handler produces one */
    u32 anim_request;  /* value the handler leaves from its animation work */
    u32 next_script;   /* script position after the handler */
    u32 player_object; /* overworld player the handler acted on */
} PlayerAnimationStep;

ChatboxLockStepResult chatbox_lock_player_step(Chatbox *chatbox, u32 cursor, u32 *address);
PlayerFixedAnimRun run_player_fixed_anim(Rec_cmd_player_fixed_anim_script *script, Chatbox *chatbox, u32 anim_request);
chatbox_advance_result_chatbox_8041F10 advance_chatbox_after_unlock(u32 cursor);
wait_player_step_result wait_player_frame_step(u32 script_ptr, Chatbox *chatbox, PlayerFrameInfo *frame_info);
SyncPlayerTextStateResult sync_player_text_state(Chatbox *chatbox, u32 script, u32 anim_request, u32 playerObject);

/* Dispatch the player-animation command selected by the chatbox script. */
static PlayerAnimationStep chatbox_play_animation(PlayerAnimationScript *script, Chatbox *chatbox, u32 anim_value,
                                                  u32 anim_request, u32 player_object) {
    u32 cursor = (uintptr_t)script;
    PlayerAnimationStep step = {0, anim_value, anim_request, cursor, player_object};

    switch (script->Subcommand) {
    case PLAYER_ANIM_LOCK: {
        ChatboxLockStepResult lock = chatbox_lock_player_step(chatbox, cursor, &step.anim_request);
        step.status = lock.finished;
        step.next_script = lock.cursor;
        break;
    }
    case PLAYER_ANIM_FIXED:
    case PLAYER_ANIM_FIXED_ALT: {
        PlayerFixedAnimRun run =
            run_player_fixed_anim((Rec_cmd_player_fixed_anim_script *)script, chatbox, anim_request);
        step.status = run.command.status;
        step.anim_value = run.command.saved_state;
        step.anim_request = run.anim_request;
        step.next_script = run.command.next_script;
        step.player_object = (uintptr_t)run.player;
        break;
    }
    case PLAYER_ANIM_UNLOCK: {
        chatbox_advance_result_chatbox_8041F10 unlock = advance_chatbox_after_unlock(cursor);
        step.status = 1;
        step.anim_request = unlock.anim_request;
        step.next_script = unlock.next_script;
        break;
    }
    case PLAYER_ANIM_WAIT_STEP: {
        PlayerFrameInfo frame_info;
        wait_player_step_result wait = wait_player_frame_step(cursor, chatbox, &frame_info);
        step.status = wait.wait_done;
        step.anim_value = frame_info.anim_index;
        step.anim_request = (uintptr_t)frame_info.sprite;
        step.next_script = wait.next_script_ptr;
        break;
    }
    case PLAYER_ANIM_SYNC_TEXT_STATE:
    case PLAYER_ANIM_SYNC_TEXT_STATE_ALT: {
        SyncPlayerTextStateResult sync = sync_player_text_state(chatbox, cursor, anim_request, player_object);
        step.status = 0;
        step.anim_request = sync.anim_request;
        step.next_script = sync.nextScript;
        step.player_object = sync.playerObject;
        break;
    }
    default: /* past the handler table: out of domain */
        break;
    }
    return step;
}

Next chatbox_F8_playeranimation(void) {
    PlayerAnimationStep step = chatbox_play_animation(G(PlayerAnimationScript, R4), G(Chatbox, R5), R2, R3, R7);
    R0 = step.status;
    R2 = step.anim_value;
    R3 = step.anim_request;
    R4 = step.next_script;
    R7 = step.player_object;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041EB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_8041EB0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

u32 lock_player_for_non_npc_dialogue(void);

u32 return_zero_returnZero_809E228(void);
/* generated wrapper: returnZero_809E228 calls its typed function return_zero_returnZero_809E228 directly (C values, no guest registers) */
static inline u32 call_returnZero_809E228(void) {
    return return_zero_returnZero_809E228();
}

u32 get_ow_player_facing_direction(void);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction();
}

EventFlagByte select_fixed_animation_and_raise_event(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select, u32 *address) {
    *address = select_fixed_animation_and_raise_event((u8)animation_select).address;
}

enum {
    STEP_LOCK_PLAYER = 0,                   /* command state: the player is not locked yet */
    STEP_WAIT_AND_FINISH = 1,               /* command state: the player has been locked */
    SCRIPT_COMMAND_SIZE_chatbox_8041EB0 = 2 /* bytes this script command occupies */
};

/* One step of the chatbox text script command that locks the overworld player.
 * The first call locks the player. A later call sets the player's fixed
 * animation from the facing direction and moves the script past the command.
 * address is set from the last set_owPlayer_fixed_animation_select call; it stays as it is when there is none. */
ChatboxLockStepResult chatbox_lock_player_step(Chatbox *chatbox, u32 cursor, u32 *address) {
    call_chatbox_setflags_3e_chatbox_8041EB0(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == STEP_LOCK_PLAYER) {
        *address = lock_player_for_non_npc_dialogue();
        chatbox->CommandState = STEP_WAIT_AND_FINISH;
        return (ChatboxLockStepResult){0, cursor, true, false, false};
    }

    if (call_returnZero_809E228() != 0) {
        /* Still waiting. The comparison with zero leaves carry set, overflow clear. */
        return (ChatboxLockStepResult){0, cursor, false, true, false};
    }

    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(call_GetOWPlayerFacingDirection(), address);
    chatbox->CommandState = STEP_LOCK_PLAYER;

    /* Carry and overflow come from advancing the script position. */
    u32 advanced = cursor + SCRIPT_COMMAND_SIZE_chatbox_8041EB0;
    bool carry = advanced < cursor;
    bool overflow = (s32)advanced < (s32)cursor;
    return (ChatboxLockStepResult){1, advanced, false, carry, overflow};
}

/* chatbox_8041EB0: r4 = cursor, r5 = chatbox -> r0 */
Next chatbox_8041EB0(void) {
    ChatboxLockStepResult res = chatbox_lock_player_step(G(Chatbox, R5), R4, &R3);
    R0 = res.finished;
    R4 = res.cursor;
    cpu.c = res.carry | (res.keeps_lock_flags & CARRY_FLAG());
    cpu.v = res.overflow | (res.keeps_lock_flags & OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── chatbox_cmd_playerFixedAnim_8041EE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_cmd_playerFixedAnim_8041EE8(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

u32 request_fixed_animation(u32 animationId, u32 passthroughValue);

enum {
    PLAYER_FIXED_ANIM_CMD_SIZE = 3 /* script bytes taken by this command */
};

/* Text script command: put the overworld player into a fixed animation.
 * The animation number is the command's third byte. The player's current
 * animation selection is saved in the chatbox first. */
PlayerFixedAnimRun run_player_fixed_anim(Rec_cmd_player_fixed_anim_script *script, Chatbox *chatbox, u32 passthrough) {
    PlayerFixedAnimRun run;

    call_chatbox_setflags_3e_chatbox_cmd_playerFixedAnim_8041EE8(FLAGS_3E_UNK_0001, chatbox);

    GameState *game_state = eToolkit.GameStatePtr;
    run.player = game_state->OverworldPlayerObjectPtr;

    run.command.saved_state = run.player->AnimationSelect;
    chatbox->Und_3C = run.command.saved_state;

    run.anim_request = request_fixed_animation(script->unk_02, passthrough);

    run.command.status = 0;
    run.command.next_script = (uintptr_t)script + PLAYER_FIXED_ANIM_CMD_SIZE;
    return run;
}

/* chatbox_cmd_playerFixedAnim_8041EE8(r3 = passthrough, r4 = script, r5 = chatbox, r10 = toolkit)
 * -> r0, r2, r3, r4, r7 */
Next chatbox_cmd_playerFixedAnim_8041EE8(void) {
    PlayerFixedAnimRun run = run_player_fixed_anim(G(Rec_cmd_player_fixed_anim_script, R4), G(Chatbox, R5), R3);
    R0 = run.command.status;
    R2 = run.command.saved_state;
    R3 = run.anim_request;
    R4 = run.command.next_script;
    R7 = (u32)(uintptr_t)run.player;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041F10 ── */
EventFlagByte end_nonnpc_dialogue(void);

enum {
    SCRIPT_STEP_SIZE = 2 /* bytes the script cursor moves past this step */
};

/* Give the player control back after a non-NPC dialogue, then move the script cursor past this step. */
chatbox_advance_result_chatbox_8041F10 advance_chatbox_after_unlock(u32 cursor) {
    EventFlagByte cleared_flag = end_nonnpc_dialogue();
    return (chatbox_advance_result_chatbox_8041F10){
        cleared_flag.mask,
        cleared_flag.address,
        cursor + SCRIPT_STEP_SIZE,
    };
}

/* chatbox_8041F10: r4 = cursor, returns r0 = 1 */
Next chatbox_8041F10(void) {
    chatbox_advance_result_chatbox_8041F10 res = advance_chatbox_after_unlock(R4);
    R3 = res.anim_request;
    R4 = res.next_script;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptWaitPlayerFrameStep_8041F1C ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* chatbox_scriptWaitPlayerFrameStep_8041F1C (0x08041F1C):
 * Waits for a player-frame step. Sets the chatbox flags mask, then checks bit 7
 * of the overworld player's current frame attribute byte. If the bit is set, the
 * script pointer advances past the 2-byte wait command and the step returns 1;
 * otherwise the script stays put and returns 0. The chatbox pointer is
 * returned unchanged. */

#define FRAME_STEP_DONE_BIT 0x80 /* frame attribute bit 7: player step reached */
#define WAIT_CMD_BYTES      2    /* size of the wait command in the script */

/* Parts of the player's frame parameters that the script step also hands back. */

wait_player_step_result wait_player_frame_step(u32 script_ptr, Chatbox *chatbox, PlayerFrameInfo *frame_info) {
    wait_player_step_result res;
    GameState *state;
    OWPlayerObject *player_object;
    struct sprite_frame_params_sprite_getFrameParameters frame;

    /* Set the chatbox flags mask (FLAGS_3E_UNK_0001). */
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    /* Find the overworld player object and read its current frame parameters. */
    state = eToolkit.GameStatePtr;
    player_object = state->OverworldPlayerObjectPtr;
    frame = read_sprite_frame_params((ObjectHeader *)player_object);
    frame_info->anim_index = frame.anim_index;
    frame_info->sprite = frame.sprite;

    res.preserved_arg = (uintptr_t)chatbox;
    if (frame.attr_flags & FRAME_STEP_DONE_BIT) {
        /* Player frame step reached: move past the wait command. */
        res.next_script_ptr = script_ptr + WAIT_CMD_BYTES;
        res.wait_done = 1;
    } else {
        res.next_script_ptr = script_ptr;
        res.wait_done = 0;
    }
    return res;
}

/* Adapter: script pointer in, wait result out. Returns 1 if the wait is done
 * (script pointer advanced), else 0. Also hands back the player's animation
 * index and sprite from the frame lookup. */
Next chatbox_scriptWaitPlayerFrameStep_8041F1C(void) {
    PlayerFrameInfo frame_info;
    wait_player_step_result res = wait_player_frame_step(R4, G(Chatbox, R5), &frame_info);
    R0 = res.wait_done;
    R2 = frame_info.anim_index;
    R3 = (u32)(uintptr_t)frame_info.sprite;
    R4 = res.next_script_ptr;
    R5 = res.preserved_arg;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptStepSyncPlayerTextState_8041F44 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
u32 request_fixed_animation(u32 animationId, u32 passthroughValue);

enum {
    PLAYER_STATE_LIMIT = 7, /* larger values are not copied to the player */
    SCRIPT_COMMAND_SIZE = 2
};

/* Chatbox script step: copy the chatbox's player state to the overworld player (if in range),
 * request the matching fixed animation and advance past this command. */
SyncPlayerTextStateResult sync_player_text_state(Chatbox *chatbox, u32 script, u32 passthroughValue, u32 playerObject) {
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    u32 state = chatbox->Und_3C;
    if (state <= PLAYER_STATE_LIMIT) {
        OWPlayerObject *player = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;
        player->FacingDirection = state;
        playerObject = (uintptr_t)player;
    }

    SyncPlayerTextStateResult result;
    result.anim_request = request_fixed_animation(state, passthroughValue);
    result.nextScript = script + SCRIPT_COMMAND_SIZE;
    result.playerObject = playerObject;
    return result;
}

/* chatbox_scriptStepSyncPlayerTextState_8041F44(r5 = chatbox, r10 = toolkit, r4 = script)
 * -> r0 = 0, r4 = next script position */
Next chatbox_scriptStepSyncPlayerTextState_8041F44(void) {
    SyncPlayerTextStateResult result = sync_player_text_state(G(Chatbox, R5), R4, R3, R7);
    R0 = 0;
    R3 = result.anim_request;
    R4 = result.nextScript;
    R7 = result.playerObject;
    RETURN_TO_CALLER();
}

/* ── chatbox_FA_print ── */
OpenScriptOutcome open_text_script(Rec_chatbox_open_text_script_cmd *cmd, Chatbox *chatbox, u32 table_offset);
u8 load_navi_text_line(Rec_chatbox_load_text_scriptPtr *scriptPtr, Chatbox *chatbox, ChatboxResult *result);
void chatbox_return_to_caller(void);
u32 chatbox_push_text_level(const TextLevelCommand *command, Chatbox *chat, u32 *formatterFirst, u32 *formatterSecond,
                            u32 *formatterThird);
u32 chatbox_print_number_command(Rec_chatbox_print_number_command *command, Chatbox *chatbox, u32 *formatterLeftFirst,
                                 u32 *formatterLeftSecond, u32 *formatterLeftThird);
ChatboxPushResult_chatbox_80430A0 push_text_script(Rec_chatbox_push_text_script_scriptPtr *scriptPtr, Chatbox *chatbox,
                                                   u8 *lastByteCopied);
BufferedStringCall chatbox_call_buffered_string(const u8 *cursor, Chatbox *chatbox);
u32 chatbox_advance(Rec_chatbox_advance_script_ptr *script_ptr, Chatbox *chatbox);
void chatbox_return_stub(void);

/* FA print sub-commands, as indices into the jump table; the numbers left out have no handler. */
enum {
    FA_PRINT_OPEN_SCRIPT = 0,
    FA_PRINT_NAVI_LINE = 1,
    FA_PRINT_RETURN = 2,
    FA_PRINT_PUSH_LEVEL = 3,
    FA_PRINT_PUSH_LEVEL_ALT = 4,
    FA_PRINT_NUMBER = 6,
    FA_PRINT_PUSH_SCRIPT = 10,
    FA_PRINT_BUFFERED_STRING = 11,
    FA_PRINT_ADVANCE = 12,
    FA_PRINT_STUB = 13,
    FA_PRINT_COMMAND_BYTES = 4 /* left by most of the handlers */
};

/* What a handler leaves for the script loop; each changes only some of these. */
typedef struct {
    u32 command_bytes;
    u32 text_byte;    /* last byte copied, or the number formatter's first leftover */
    u32 cursor;       /* script position to go on from */
    u32 table_offset; /* or the number formatter's second leftover */
    u32 slot_address;
    u32 formatter_third;
} FaPrintValues;

/* FA print sub-command dispatcher. The command byte of the parameter block selects the
 * handler. Returns the handler's status; the two handlers that do nothing keep the
 * handler address, which the original looks up into the same place. */
static u32 dispatch_fa_print(u32 block, Chatbox *chatbox, FaPrintValues *out) {
    /* a pointer to the command's bytes; each handler reads them as its own record */
    const Rec_dispatch_fa_print_param_block *param_block = (const Rec_dispatch_fa_print_param_block *)(uintptr_t)block;
    u8 command = param_block->unk_01;

    switch (command) {
    case FA_PRINT_OPEN_SCRIPT: {
        OpenScriptOutcome outcome =
            open_text_script((Rec_chatbox_open_text_script_cmd *)param_block, chatbox, out->table_offset);
        *out = (FaPrintValues){outcome.open.command_bytes, outcome.last_copied_byte,  outcome.open.slot_ptr,
                               outcome.open.table_offset,  outcome.open.slot_address, out->formatter_third};
        return outcome.open.status;
    }
    case FA_PRINT_NAVI_LINE: {
        ChatboxResult line;
        out->text_byte = load_navi_text_line((Rec_chatbox_load_text_scriptPtr *)param_block, chatbox, &line);
        out->cursor = line.dest;
        out->slot_address = line.slot_addr;
        break;
    }
    case FA_PRINT_RETURN:
        chatbox_return_to_caller();
        return jt_FA_print_8041F7C[command];
    case FA_PRINT_PUSH_LEVEL:
    case FA_PRINT_PUSH_LEVEL_ALT:
        out->cursor = chatbox_push_text_level((const TextLevelCommand *)param_block, chatbox, &out->text_byte,
                                              &out->table_offset, &out->formatter_third);
        out->slot_address = 0;
        break;
    case FA_PRINT_NUMBER:
        out->cursor = chatbox_print_number_command((Rec_chatbox_print_number_command *)param_block, chatbox,
                                                   &out->text_byte, &out->table_offset, &out->formatter_third);
        out->slot_address = 0;
        break;
    case FA_PRINT_PUSH_SCRIPT: {
        u8 last_byte;
        out->cursor = push_text_script((Rec_chatbox_push_text_script_scriptPtr *)param_block, chatbox, &last_byte).dest;
        out->text_byte = last_byte;
        out->slot_address = (uintptr_t)chatbox + offsetof(Chatbox, TextScriptTimer);
        break;
    }
    case FA_PRINT_BUFFERED_STRING: {
        BufferedStringCall call = chatbox_call_buffered_string((const u8 *)param_block, chatbox);
        out->text_byte = call.lastCopiedByte;
        out->cursor = (uintptr_t)call.slot;
        break;
    }
    case FA_PRINT_ADVANCE:
        out->cursor = chatbox_advance((Rec_chatbox_advance_script_ptr *)param_block, chatbox);
        break;
    case FA_PRINT_STUB:
        chatbox_return_stub();
        return jt_FA_print_8041F7C[command];
    default: /* no handler: no script has such a command */
        return 0;
    }
    out->command_bytes = FA_PRINT_COMMAND_BYTES;
    return 1;
}

/* chatbox_FA_print(r4 = script position, r5 = chatbox) -> r0 = status, r2-r4, r6-r8 as the handler leaves them */
Next chatbox_FA_print(void) {
    FaPrintValues values = {R2, R3, R4, R6, R7, R8};
    R0 = dispatch_fa_print(R4, G(Chatbox, R5), &values);
    R2 = values.command_bytes, R3 = values.text_byte;
    R4 = values.cursor, R6 = values.table_offset;
    R7 = values.slot_address, R8 = values.formatter_third;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041FB4 ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

/* chatbox_8041FB4: open a text script at cmd (a 4-byte script command).
 * Copies its text into the next free chatbox slot, advances the slot counter,
 * records the cursors, and returns the slot address. */

enum {
    NIBBLE_MASK_chatbox_8041FB4 = 0xF,
    TEXT_SOURCE_FOLDER_NAMES = 4, /* text source table entry */
    TEXT_SOURCE_QUARTERED_A = 5,  /* sources whose text index is divided by four */
    TEXT_SOURCE_QUARTERED_B = 6,
    FOLDER_NAMES_FROM_PARAM_1 = 0x14, /* folder names, index taken from the first saved value */
    PARAM_SOURCE_STEP_MASK = 0xF00,   /* part of a saved value that moves to a later text source */
    TEXT_SLOT_BYTES = 0x40
};

/* layout as this function uses it: the chatbox's cursor to resume at, per nesting level */
typedef struct {
    u8 pad_000[0x140];
    u32 ReturnCursors[];
} ChatboxReturnStack;

/* what opening a script yields, plus the last byte the text copy moved */

OpenScriptOutcome open_text_script(Rec_chatbox_open_text_script_cmd *cmd, Chatbox *chatbox, u32 table_offset) {
    OpenScriptOutcome out;
    u32 text_index, source_code, param_level, source, slot_address, next_cmd;
    u16 *text_base;
    u16 slot_no;
    s32 depth;

    /* Enter one nesting level. */
    chatbox->TextScriptDepth++;

    text_index = cmd->unk_02;
    source_code = cmd->unk_03;
    if (source_code == TEXT_SOURCE_FOLDER_NAMES) {
        text_index &= NIBBLE_MASK_chatbox_8041FB4;
    }

    /* A non-zero high nibble selects a saved value from an outer level
     * and derives the text index from it. */
    param_level = source_code >> 4;
    if (param_level != 0) {
        text_index = (&chatbox->TextParam1)[param_level - 1];
        if (source_code == FOLDER_NAMES_FROM_PARAM_1) {
            text_index &= NIBBLE_MASK_chatbox_8041FB4;
        }
        source_code += (text_index & PARAM_SOURCE_STEP_MASK) >> 8;

        source = source_code & NIBBLE_MASK_chatbox_8041FB4;
        if (source != TEXT_SOURCE_QUARTERED_A && source != TEXT_SOURCE_QUARTERED_B) {
            text_index &= 0xFF;
        }
        table_offset = source * sizeof(byte_8042090[0]);
        text_index -= byte_8042090[source];
        if (source == TEXT_SOURCE_QUARTERED_A || source == TEXT_SOURCE_QUARTERED_B) {
            text_index >>= 2;
        }
    }

    /* Text source: table entry picked by the low nibble, plus a 16-bit offset. */
    text_base = off_8042064[source_code & NIBBLE_MASK_chatbox_8041FB4];

    /* Copy into the next free slot, then advance the counter. */
    slot_no = chatbox->TextScriptTimer;
    slot_address = A_chatboxTextSlots + slot_no * TEXT_SLOT_BYTES;
    out.last_copied_byte = copy_bytes_backward((const u8 *)text_base + text_base[text_index],
                                               &chatboxTextSlots[slot_no * TEXT_SLOT_BYTES], TEXT_SLOT_BYTES);
    chatbox->TextScriptTimer++;

    /* Record the cursors. */
    chatbox->TextScriptCursorPtr = slot_address;
    next_cmd = (uintptr_t)(cmd + 1);
    chatbox->ReturnScriptPtr = next_cmd;
    depth = chatbox->TextScriptDepth - 1;
    ((ChatboxReturnStack *)chatbox)->ReturnCursors[depth] = next_cmd;

    /* In member order: status, step size left behind, slot, source table offset,
     * address of the slot counter. */
    out.open = (ChatboxOpenResult){1, sizeof(u32), slot_address, table_offset, (uintptr_t)&chatbox->TextScriptTimer};
    return out;
}

/* Thin adapter. r6 is read as well, not only the declared inputs: the path without a
 * saved value returns it unchanged, so it must be passed in. */
Next chatbox_8041FB4(void) {
    OpenScriptOutcome res = open_text_script(G(Rec_chatbox_open_text_script_cmd, R4), G(Chatbox, R5), R6);
    R0 = res.open.status;
    R2 = res.open.command_bytes;
    R3 = res.last_copied_byte;
    R4 = res.open.slot_ptr;
    R6 = res.open.table_offset;
    R7 = res.open.slot_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_loadNaviTextLine_80420BC ── */
CurPETNaviInfo read_cur_pet_navi(void);
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

enum {
    CHATBOX_TEXT_BLOCK_SIZE = 0x40,      /* bytes of text per buffer slot */
    CHATBOX_RETURN_STACK_OFFSET = 0x140, /* return script pointers inside the chatbox */
    LOAD_TEXT_COMMAND_SIZE = 3           /* bytes of the script command */
};

/* The chatbox's return script pointers, one per script depth; layout as this function uses it. */
typedef struct {
    u8 pad_00[CHATBOX_RETURN_STACK_OFFSET];
    u32 ReturnScriptPtrs[];
} ChatboxReturnStack_chatbox_loadNaviTextLine_80420BC;

/* Queue one line of chat text: copy the speaking navi's text into the next
 * slot of the buffer pool, advance the slot counter and remember where the
 * script resumes. Returns the byte handed back by the copy. */
u8 load_navi_text_line(Rec_chatbox_load_text_scriptPtr *scriptPtr, Chatbox *chatbox, ChatboxResult *result) {
    chatbox->TextScriptDepth++;

    /* Identify which PET navi is speaking */
    CurPETNaviInfo speaker = read_cur_pet_navi();

    /* The command's third byte is a byte offset selecting the name table, which
     * starts with one u16 text offset per navi */
    u32 table = scriptPtr->unk_02 / sizeof(off_8042118[0]);
    u16 *nameTable = off_8042118[table];
    const u8 *text = (const u8 *)nameTable + nameTable[speaker.navi];

    /* Copy one block of text into the next free slot */
    u8 *slot = &chatboxTextSlots[chatbox->TextScriptTimer * CHATBOX_TEXT_BLOCK_SIZE];
    u8 copied = copy_bytes_backward(text, slot, CHATBOX_TEXT_BLOCK_SIZE);

    chatbox->TextScriptTimer++;

    /* Point the chatbox at the newly loaded text */
    u32 dest = (uintptr_t)slot;
    chatbox->TextScriptCursorPtr = dest;

    /* Resume after this script command */
    u32 returnScript = (uintptr_t)scriptPtr + LOAD_TEXT_COMMAND_SIZE;
    chatbox->ReturnScriptPtr = returnScript;

    /* Also store it in the entry for the current script depth */
    ChatboxReturnStack_chatbox_loadNaviTextLine_80420BC *stack =
        (ChatboxReturnStack_chatbox_loadNaviTextLine_80420BC *)chatbox;
    s32 level = chatbox->TextScriptDepth - 1;
    stack->ReturnScriptPtrs[level] = returnScript;

    result->dest = dest;
    result->ptr_offset = CHATBOX_RETURN_STACK_OFFSET + level * sizeof(stack->ReturnScriptPtrs[0]);
    result->slot_addr = (uintptr_t)&chatbox->TextScriptTimer;
    return copied;
}

/* chatbox_loadNaviTextLine_80420BC(r4 = scriptPtr, r5 = chatbox) -> r0=1, r3=copied byte, r4=dest, r7=slotAddr */
Next chatbox_loadNaviTextLine_80420BC(void) {
    ChatboxResult res;
    R3 = load_navi_text_line(G(Rec_chatbox_load_text_scriptPtr, R4), G(Chatbox, R5), &res);
    R0 = 1;
    R2 = 4;
    R4 = res.dest;
    R7 = res.slot_addr;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042124 ── */
/* chatbox_8042124: the original only saves LR and pops it straight back into PC,
 * so it is a plain return with no other effect. */
void chatbox_return_to_caller(void) {
    /* Nothing to do: the adapter returns to the caller. */
}

/* chatbox_8042124 (0x08042124): return immediately to the caller. */
Next chatbox_8042124(void) {
    chatbox_return_to_caller();
    RETURN_TO_CALLER();
}

/* ── chatbox_pushTextLevel_8042128 ── */
/*
 * Chatbox nesting step (chatbox_pushTextLevel_8042128).
 *
 * A 4-byte text command opens one more nested text level: the chatbox's text
 * cursor is pointed at a text slot, which is filled by formatting a number
 * (either the one saved for that slot, or the player's zenny when the command
 * names no slot), and the outer command list's resume point is stacked for
 * when this level closes.
 */

u32 protected_zenny_or_zero(void);
void format_chatbox_number(u32 value, u32 flags, u8 *buf, u32 *out_r3, u32 *out_r6, u32 *out_r8);

enum {
    TEXT_SLOT_SHIFT_chatbox_pushTextLevel_8042128 = 6 /* each chatbox text slot is 64 bytes */
};

/* layout as this function uses it */

/* the chatbox's stack of resume points, one per open text level (layout as this function uses it) */
typedef struct {
    u8 pad_000[0x140];
    u32 ResumeAddress[];
} ChatboxResumeStack;

/* Returns the address of the text slot the new level reads from.  The three
 * formatter values are what the number formatter hands back. */
u32 chatbox_push_text_level(const TextLevelCommand *command, Chatbox *chat, u32 *formatterFirst, u32 *formatterSecond,
                            u32 *formatterThird) {
    /* one more nested text level is now open */
    chat->TextScriptDepth++;

    /* which number goes into the text? */
    u32 number;
    if (command->TextSlot != 0) {
        number = (&chat->TextParam1)[command->TextSlot - 1];
    } else {
        number = protected_zenny_or_zero(); /* the zenny query needs no input */
    }

    u32 first, second, third;
    format_chatbox_number(number, command->FormatFlags,
                          &chatboxTextSlots[command->TextSlot << TEXT_SLOT_SHIFT_chatbox_pushTextLevel_8042128], &first,
                          &second, &third);
    *formatterFirst = first;
    *formatterSecond = second;
    *formatterThird = third;

    /* the formatter has run since the slot was last read, so read it again */
    u32 textBank = A_chatboxTextSlots + (command->TextSlot << TEXT_SLOT_SHIFT_chatbox_pushTextLevel_8042128);
    chat->TextScriptCursorPtr = textBank;

    /* when this level closes, resume the command list after this command */
    u32 resumeAddress = (uintptr_t)(command + 1);
    chat->ReturnScriptPtr = resumeAddress;

    /* stack the resume point for the level just opened */
    ChatboxResumeStack *stack = (ChatboxResumeStack *)chat;
    s32 level = chat->TextScriptDepth - 1;
    stack->ResumeAddress[level] = resumeAddress;

    return textBank;
}

Next chatbox_pushTextLevel_8042128(void) {
    R4 = chatbox_push_text_level(G(TextLevelCommand, R4), G(Chatbox, R5), &R3, &R6, &R8);
    R0 = 1;
    R2 = 4; /* the original's multiply scratch survives to the end */
    R7 = 0; /* left by the number formatter */
    RETURN_TO_CALLER();
}

/* ── chatbox_8042184 ── */
void format_chatbox_number(u32 value, u32 flags, u8 *buf, u32 *out_r3, u32 *out_r6, u32 *out_r8);

enum {
    NUMBER_TEXT_SLOT_START = 0x40 /* where the formatted number goes in the text slot buffer */
};

/* layout as this function uses it: the chatbox's saved "next command" pointers, one per script depth */
typedef struct {
    u8 pad_000[0x140];
    u32 ReturnCursors[];
} ChatboxScriptStack;

/* Text script command: print a game variable as a number.
 * Formats the variable into a text slot, then runs that slot as a nested script which
 * resumes after this command.
 * The command's third byte is passed to the formatter; the fourth selects the variable.
 * The three values the formatter leaves behind go out through the pointers. */
u32 chatbox_print_number_command(Rec_chatbox_print_number_command *command, Chatbox *chatbox, u32 *formatterLeftFirst,
                                 u32 *formatterLeftSecond, u32 *formatterLeftThird) {
    u32 result;

    chatbox->TextScriptDepth++;

    u16 *variable = off_8043C8C[command->unk_03];
    u32 value = *variable;
    u8 *numberSlot = &chatboxTextSlots[NUMBER_TEXT_SLOT_START];
    format_chatbox_number(value, command->unk_02, numberSlot, formatterLeftFirst, formatterLeftSecond,
                          formatterLeftThird);

    u32 nextCommand = (uintptr_t)(command + 1);
    chatbox->TextScriptCursorPtr = (uintptr_t)numberSlot;
    chatbox->ReturnScriptPtr = nextCommand;

    /* also remember where to resume at the parent's depth level */
    ChatboxScriptStack *stack = (ChatboxScriptStack *)chatbox;
    s32 parentDepth = chatbox->TextScriptDepth - 1;
    stack->ReturnCursors[parentDepth] = nextCommand;

    result = (uintptr_t)numberSlot;
    return result;
}

/* chatbox_8042184(r4 = script command, r5 = chatbox) -> r0 = 1, r4 = new script cursor;
 * r3 and r6-r8 are left as the number formatter returns them. */
Next chatbox_8042184(void) {
    u32 result = chatbox_print_number_command(G(Rec_chatbox_print_number_command, R4), G(Chatbox, R5), &R3, &R6, &R8);
    R0 = 1;
    R2 = 4;
    R4 = result;
    R7 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_80421D8 ── */
#define TEXT_SLOT_SHIFT      6 /* 64 bytes per slot */
#define TEXT_SLOT_END_MARKER 0xE5

enum {
    SOURCE_OPERAND_OFFSET = 2,  /* command byte that selects the string pointer */
    BUFFERED_STRING_LENGTH = 3, /* bytes copied into the text slot */
    CALL_COMMAND_LENGTH = 3     /* the script resumes this far past the command */
};

/* Chatbox memory as this function uses it: string pointers
 * and the position to resume at for each script depth. */
typedef struct {
    u8 pad_00[0x4C];
    const u8 *StringPointers[6];
    u8 pad_64[0xDC];
    const u8 *ReturnCursors[];
} ChatboxBufferedCallRecord;

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

/* Script command: run a 3-byte string as a nested text script.
 * The command's operand selects a string pointer held by the chatbox. The string is
 * copied into a fresh text slot and terminated, and the position after the command
 * is saved for the return. */
BufferedStringCall chatbox_call_buffered_string(const u8 *cursor, Chatbox *chatbox) {
    ChatboxBufferedCallRecord *record = (ChatboxBufferedCallRecord *)chatbox;
    BufferedStringCall call;

    chatbox->TextScriptDepth++;

    /* the operand is a byte offset into the string pointers */
    const u8 *source = *(const u8 *const *)((const u8 *)record->StringPointers + cursor[SOURCE_OPERAND_OFFSET]);
    /* TextScriptTimer holds the next free text slot here */
    call.slot = &chatboxTextSlots[chatbox->TextScriptTimer << TEXT_SLOT_SHIFT];
    call.lastCopiedByte = copy_bytes_backward(source, call.slot, BUFFERED_STRING_LENGTH);
    call.slot[BUFFERED_STRING_LENGTH] = TEXT_SLOT_END_MARKER;

    chatbox->TextScriptTimer++;

    const u8 *next_cursor = cursor + CALL_COMMAND_LENGTH;
    chatbox->TextScriptCursorPtr = (uintptr_t)call.slot;
    chatbox->ReturnScriptPtr = (uintptr_t)next_cursor;

    record->ReturnCursors[chatbox->TextScriptDepth - 1] = next_cursor;

    return call;
}

/* chatbox_80421D8(r4 = script cursor, r5 = chatbox) -> r0 = 1, r4 = new cursor */
Next chatbox_80421D8(void) {
    BufferedStringCall call = chatbox_call_buffered_string(G(u8, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = 4;
    R3 = call.lastCopiedByte;
    R4 = (u32)(uintptr_t)call.slot;
    RETURN_TO_CALLER();
}

/* ── chatbox_804222C ── */
/* Advance one chatbox text-script entry:
 * - bump the recursion-depth byte,
 * - look up the string (source pointer + size) from the script table,
 * - copy it into the next 64-byte slot of the text ring buffer,
 * - bump the slot index, store the cursor and the advanced script pointer,
 * - record the script pointer in the depth-indexed stack.
 * Returns the address of the slot that was filled. */
enum {
    SCRIPT_ENTRY_COMMAND_SIZE = 3 /* bytes the script pointer moves past this command */
};

/* The chatbox's stack of script positions, one per depth; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x140];
    u32 ReturnScriptPtrs[];
} ChatboxScriptStack_chatbox_804222C;

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

u32 chatbox_advance(Rec_chatbox_advance_script_ptr *script_ptr, Chatbox *chatbox) {
    chatbox->TextScriptDepth++;

    /* The script command's third byte selects the string. */
    const Rec_byte_8043B54 *entry = &byte_8043B54[script_ptr->unk_02];
    u32 src = entry->unk_00;
    u32 size = entry->unk_04;

    u16 *slot_index = &chatbox->TextScriptTimer;
    u32 dest = A_chatboxTextSlots + (*slot_index << 6);

    copy_words_CopyWords(src, dest, size);

    /* Advance the ring-buffer write slot (read again after the copy). */
    (*slot_index)++;

    chatbox->TextScriptCursorPtr = dest;

    u32 next_script = (uintptr_t)script_ptr + SCRIPT_ENTRY_COMMAND_SIZE;
    chatbox->ReturnScriptPtr = next_script;

    ChatboxScriptStack_chatbox_804222C *stack = (ChatboxScriptStack_chatbox_804222C *)chatbox;
    stack->ReturnScriptPtrs[chatbox->TextScriptDepth - 1] = next_script;

    return dest;
}

/* chatbox_804222C(r4 = script ptr, r5 = chatbox ptr) -> r0=1, r2=4, r4=dst */
Next chatbox_804222C(void) {
    u32 saved_r3 = R3;
    R4 = chatbox_advance(G(Rec_chatbox_advance_script_ptr, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = 4;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── chatbox_804228C ── */
/* chatbox_804228C: 0804228C-08042290 THUMB, bn6f chatbox.s:5625
 * push {r7,lr} / pop {r7,pc}: a leaf stub that saves and restores r7 and returns
 * to the caller. r7 comes back with its entry value, so nothing is computed. */
void chatbox_return_stub(void) {
    /* Nothing to do: r7 and the return address pass through unchanged. */
}

Next chatbox_804228C(void) {
    chatbox_return_stub();
    RETURN_TO_CALLER();
}

/* ── chatbox_FD_sound ── */
/* chatbox_FD_sound: 08042290-080422D4 THUMB, bn6f chatbox.s:5505
 *
 * Script command handler: the byte after the command byte selects one of 12
 * sound and chatbox-flag sub-commands (the handlers of the table at
 * off_80422A4). Each one does its work and moves the script cursor past itself.
 */

u32 play_script_sound_cue(const u8 *command, u32 sound_param);
PlayMusicCommandResult chatbox_cmd_play_music(const u8 *script, u32 inherited_value);
ScriptOpResult chatbox_scriptOpClearFlag40(u32 script_cursor, Chatbox *chatbox);
chatbox_advance_result chatbox_advance_after_setflags(u32 cursor, Chatbox *chatbox);
ChatboxMusicOffResult chatbox_advance_cursor_chatbox_804231C(u32 state_arg0, u32 state_arg2, u32 cursor);
u32 chatbox_play_bgm_cue(Rec_chatbox_play_bgm_cue_chatbox *chatbox);
u32 chatbox_clear_and_advance(u32 script_cursor, Chatbox *chatbox);
chatbox_scriptCmdSetFlags3e80_result chatbox_scriptCmdSetFlags3e80_step(u32 scriptCursor, Chatbox *chatbox);
MapIds play_chatbox_music(void);
PlayBgmResult chatbox_skip_record(Rec_chatbox_skip_record_record *record);

/* Sub-command numbers, in the order of the handler table. */
enum {
    SOUND_CUE_PLAY_EFFECT = 0,
    SOUND_CUE_PLAY_MUSIC = 1,
    SOUND_CUE_CLEAR_FLAG_40 = 2,
    SOUND_CUE_SET_FLAG_40 = 3,
    SOUND_CUE_MUSIC_OFF = 4,
    SOUND_CUE_PLAY_BGM = 5,
    SOUND_CUE_PLAY_EFFECT_ALT_1 = 6,
    SOUND_CUE_PLAY_EFFECT_ALT_2 = 7,
    SOUND_CUE_CLEAR_FLAG_80 = 8,
    SOUND_CUE_SET_FLAG_80 = 9,
    SOUND_CUE_PLAY_MAP_MUSIC = 10,
    SOUND_CUE_PLAY_QUEUED_EFFECT = 11,

    MAP_MUSIC_COMMAND_SIZE = 2
};

typedef struct {
    u32 status; /* 1 once the sub-command has run */
    u32 cursor; /* script cursor after the sub-command */
} SoundCueResult;

/* Run the sound sub-command at the script cursor. The two extra values are
 * written only by the sub-commands that hand them back to the caller. */
static SoundCueResult play_sound_cue(u8 *script, u32 cursor, u32 sound_param, Chatbox *chatbox,
                                     u32 *map_number_or_request_word, u32 *request_function) {
    u32 command = script[1];
    u32 handler_address = off_80422A4[command];
    SoundCueResult result = {handler_address, cursor};

    switch (command) {
    case SOUND_CUE_PLAY_EFFECT:
    case SOUND_CUE_PLAY_EFFECT_ALT_1:
    case SOUND_CUE_PLAY_EFFECT_ALT_2:
        result.cursor = cursor + play_script_sound_cue(script, sound_param);
        result.status = 1;
        break;
    case SOUND_CUE_PLAY_MUSIC: {
        PlayMusicCommandResult music = chatbox_cmd_play_music(script, sound_param);
        result.status = music.completed;
        result.cursor = music.next_script_addr;
        break;
    }
    case SOUND_CUE_CLEAR_FLAG_40: {
        ScriptOpResult cleared = chatbox_scriptOpClearFlag40(cursor, chatbox);
        result.status = cleared.status;
        result.cursor = cleared.next_cursor;
        break;
    }
    case SOUND_CUE_SET_FLAG_40: {
        chatbox_advance_result flagged = chatbox_advance_after_setflags(cursor, chatbox);
        result.status = flagged.advanced;
        result.cursor = flagged.cursor;
        break;
    }
    case SOUND_CUE_MUSIC_OFF: {
        /* the music state routine also receives the handler's table word */
        ChatboxMusicOffResult music_off = chatbox_advance_cursor_chatbox_804231C(handler_address, sound_param, cursor);
        *request_function = A_sound_tickAllMusicPlayers_814EA58 + 1;
        result.status = 1;
        result.cursor = music_off.cursor;
        break;
    }
    case SOUND_CUE_PLAY_BGM:
        result.cursor = chatbox_play_bgm_cue((Rec_chatbox_play_bgm_cue_chatbox *)script);
        result.status = 1;
        break;
    case SOUND_CUE_CLEAR_FLAG_80:
        result.cursor = chatbox_clear_and_advance(cursor, chatbox);
        result.status = 1;
        break;
    case SOUND_CUE_SET_FLAG_80: {
        chatbox_scriptCmdSetFlags3e80_result flagged = chatbox_scriptCmdSetFlags3e80_step(cursor, chatbox);
        result.status = 1;
        result.cursor = flagged.cursor;
        break;
    }
    case SOUND_CUE_PLAY_MAP_MUSIC: {
        MapIds map = play_chatbox_music();
        *map_number_or_request_word = map.mapNumber;
        result.status = 1;
        result.cursor = cursor + MAP_MUSIC_COMMAND_SIZE;
        break;
    }
    case SOUND_CUE_PLAY_QUEUED_EFFECT: {
        PlayBgmResult sound = chatbox_skip_record((Rec_chatbox_skip_record_record *)script);
        *map_number_or_request_word = sound.request_word2;
        *request_function = sound.request_function;
        result.status = 1;
        result.cursor = cursor + sizeof(Rec_chatbox_skip_record_record);
        break;
    }
    default: /* past the end of the handler table: out of domain */
        break;
    }
    return result;
}

/* chatbox_FD_sound: inputs r2 (sound parameter), r4 (script cursor), r5 (chatbox) */
Next chatbox_FD_sound(void) {
    u32 caller_lr = LR; /* the handlers may overwrite LR; keep the return address */
    SoundCueResult result = play_sound_cue(G(u8, R4), R4, R2, G(Chatbox, R5), &R2, &R3);
    R0 = result.status;
    R4 = result.cursor;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── chatbox_PlayScriptSoundCue_80422D4 ── */
/* Byte layout of the chatbox script's sound cue command. */
enum { SOUND_CUE_ID_LOW_BYTE = 2, SOUND_CUE_ID_HIGH_BYTE = 3, SOUND_CUE_COMMAND_SIZE = 4 };

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* chatbox_PlayScriptSoundCue_80422D4 (080422D4): play the sound effect named by the
 * script command (a little-endian 16-bit id), then return the number of bytes the
 * script cursor moves to get past the command. The sound parameter is handed to
 * the sound effect call unchanged. */
u32 play_script_sound_cue(const u8 *command, u32 sound_param) {
    u32 id_low = command[SOUND_CUE_ID_LOW_BYTE];
    u32 id_high = command[SOUND_CUE_ID_HIGH_BYTE];
    u32 sound_id = id_low | (id_high << 8);

    play_sound_effect(sound_id, sound_param);
    return SOUND_CUE_COMMAND_SIZE;
}

/* chatbox_PlayScriptSoundCue_80422D4: r4 = script cursor, r2 = entry value -> r0 = 1, r4 = next cursor */
Next chatbox_PlayScriptSoundCue_80422D4(void) {
    R4 += play_script_sound_cue(G(u8, R4), R2);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_cmdPlayMusic_80422E8 ── */
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);

/* Byte layout of the "play music" script command. */
enum {
    PLAY_MUSIC_SONG_LOW = 2,  /* song index, low byte */
    PLAY_MUSIC_SONG_HIGH = 3, /* song index, high byte */
    PLAY_MUSIC_LENGTH = 4     /* size of the whole command */
};

/* Play the song named by the script command and advance the script past it.
 * inherited_value is handed on to PlayMusic unchanged. */
PlayMusicCommandResult chatbox_cmd_play_music(const u8 *script, u32 inherited_value) {
    u32 song_low = script[PLAY_MUSIC_SONG_LOW];
    u32 song_high = script[PLAY_MUSIC_SONG_HIGH] << 8;

    /* PlayMusic only hands the last three values back, and they are not used here. */
    play_music_PlayMusic(song_low | song_high, inherited_value, song_high, inherited_value, 0);

    PlayMusicCommandResult result;
    result.completed = 1;
    result.next_script_addr = (uintptr_t)(script + PLAY_MUSIC_LENGTH);
    return result;
}

/* chatbox_cmdPlayMusic_80422E8: 080422E8-080422FC THUMB, bn6f chatbox.s:5554 */
Next chatbox_cmdPlayMusic_80422E8(void) {
    PlayMusicCommandResult out = chatbox_cmd_play_music(G(u8, R4), R2);
    R0 = out.completed;
    R4 = out.next_script_addr;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptOpClearFlag40_80422FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_scriptOpClearFlag40_80422FC(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

/* Size in bytes of this script op. */
enum { CLEAR_FLAG40_OP_BYTES = 2 };

/* Script op: clear the FLAGS_3E_UNK_0040 bit in the chatbox flags, then step the
 * script cursor past this op. Returns status 1 and the advanced cursor. */

ScriptOpResult chatbox_scriptOpClearFlag40(u32 script_cursor, Chatbox *chatbox) {
    call_chatbox_clearFlags_3e_chatbox_scriptOpClearFlag40_80422FC(FLAGS_3E_UNK_0040, chatbox);
    return (ScriptOpResult){.status = 1, .next_cursor = script_cursor + CLEAR_FLAG40_OP_BYTES};
}

/* chatbox_scriptOpClearFlag40_80422FC: inputs r4 r5 lr; outputs r0 r4; flags clobbered */
Next chatbox_scriptOpClearFlag40_80422FC(void) {
    ScriptOpResult res = chatbox_scriptOpClearFlag40(R4, G(Chatbox, R5));
    R0 = res.status;
    R4 = res.next_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_stateSetFlag40Advance_804230C ── */
/* Note on this part: chatbox_setflags_3e has no typed C interface yet, so the only
 * way to call it is the register-form wrapper below. The contract lists nz/c/v as
 * clobbers, so the adapter does not set flags, and R0 must stay 1 (the "advanced"
 * result), so chatbox_setflags_3e's return value is not written to R0. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_stateSetFlag40Advance_804230C(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

/* chatbox_stateSetFlag40Advance_804230C: 0804230C-0804231C THUMB, bn6f chatbox.s:5586
 *
 * Sets the FLAGS_3E_UNK_0040 bit through chatbox_setflags_3e, then advances the
 * caller's cursor by 2 and returns 1.
 *
 * Registers: in cursor, chatbox | out advanced, cursor | r1 is preserved. */

/* bytes the caller's state pointer advances per step */
#define CHATBOX_STATE_STEP 2

chatbox_advance_result chatbox_advance_after_setflags(u32 cursor, Chatbox *chatbox) {
    call_chatbox_setflags_3e_chatbox_stateSetFlag40Advance_804230C(FLAGS_3E_UNK_0040, chatbox);

    chatbox_advance_result result;
    result.advanced = 1;
    result.cursor = cursor + CHATBOX_STATE_STEP;
    return result;
}

Next chatbox_stateSetFlag40Advance_804230C(void) {
    chatbox_advance_result result = chatbox_advance_after_setflags(R4, G(Chatbox, R5));
    R0 = result.advanced;
    R4 = result.cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_804231C ── */
enum {
    CHATBOX_COMMAND_SIZE = 2 /* bytes the script cursor moves past this command */
};

u32 music_game_state_tick(u32 r0_in, u32 r2_in);

/* Chatbox command: marks the background music as off through the sound driver,
 * then advances the script cursor past the command. */
ChatboxMusicOffResult chatbox_advance_cursor_chatbox_804231C(u32 state_arg0, u32 state_arg2, u32 cursor) {
    ChatboxMusicOffResult result;

    result.tick_result = music_game_state_tick(state_arg0, state_arg2);
    result.cursor = cursor + CHATBOX_COMMAND_SIZE;
    return result;
}

/* chatbox_804231C(r0, r2, r4) -> r0 = 1; r4 = cursor + 2. */
Next chatbox_804231C(void) {
    ChatboxMusicOffResult result = chatbox_advance_cursor_chatbox_804231C(R0, R2, R4);
    R3 = A_sound_tickAllMusicPlayers_814EA58 + 1; /* what the call leaves there */
    R4 = result.cursor;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042328 ── */
u32 dispatch_cue(u32 cueIndex, u32 cueArg, u32 callerContext);

enum {
    BG_MUSIC_INDICATOR_AFTER_CUE = 0x63, /* BG music indicator value set by this script command */
    CHATBOX_SOUND_COMMAND_SIZE = 4       /* bytes of script taken by this command */
};

typedef struct {
    u32 nextCommand; /* script address past this command */
    u32 cueDispatch; /* what the cue dispatcher returned */
} PlayBgmCueResult;

/* Play the sound cue named by the chatbox script command (cue id and argument),
 * then set the BG music indicator. */
static PlayBgmCueResult play_bgm_cue(Rec_chatbox_play_bgm_cue_chatbox *chatbox) {
    PlayBgmCueResult result;

    result.cueDispatch = dispatch_cue(chatbox->unk_02, chatbox->unk_03, A_eToolkit);

    GameState *gameState = eToolkit.GameStatePtr;
    gameState->BGMusicIndicator = BG_MUSIC_INDICATOR_AFTER_CUE;

    result.nextCommand = (uintptr_t)chatbox + CHATBOX_SOUND_COMMAND_SIZE;
    return result;
}

/* Run the sound cue command and return the script address past it. */
u32 chatbox_play_bgm_cue(Rec_chatbox_play_bgm_cue_chatbox *chatbox) {
    return play_bgm_cue(chatbox).nextCommand;
}

/* chatbox_8042328: r4 = chatbox script pointer.
 * Returns r0 = 1 and r4 advanced past the command; r2 is the cue dispatch result. */
Next chatbox_8042328(void) {
    PlayBgmCueResult result = play_bgm_cue(G(Rec_chatbox_play_bgm_cue_chatbox, R4));
    R2 = result.cueDispatch;
    R3 = A_battle_smashFx_SetParams_814E87C + 1; /* the cue handler the sound call ends in */
    R4 = result.nextCommand;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042340 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_8042340(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

enum {
    SCRIPT_COMMAND_SIZE_chatbox_8042340 = 2 /* bytes of script taken by this command */
};

/* chatbox_8042340 body: clear the chatbox FLAGS_3E_UNK_0080 flag, then
 * return the script cursor advanced past this command. */
u32 chatbox_clear_and_advance(u32 script_cursor, Chatbox *chatbox) {
    call_chatbox_clearFlags_3e_chatbox_8042340(FLAGS_3E_UNK_0080, chatbox);
    return script_cursor + SCRIPT_COMMAND_SIZE_chatbox_8042340;
}

/* r1 is left as the callee's wrapper left it. Returns with lr unchanged. */
Next chatbox_8042340(void) {
    u32 old_r4 = R4;
    R4 = chatbox_clear_and_advance(R4, G(Chatbox, R5));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptCmdSetFlags3e80_8042350 ── */
/* Script command size: one halfword (2 bytes). */
enum { SETFLAGS_3E_CMD_BYTES = 2 };

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);

/* Result of the command step: the advanced script cursor, and the value
 * returned by setting the chatbox flag. */

/* Sets the FLAGS_3E_UNK_0080 bit in the chatbox flag word, then steps the
 * script cursor past this 2-byte command. */
chatbox_scriptCmdSetFlags3e80_result chatbox_scriptCmdSetFlags3e80_step(u32 scriptCursor, Chatbox *chatbox) {
    chatbox_scriptCmdSetFlags3e80_result result;
    result.flagWord = chatbox_set_flags(FLAGS_3E_UNK_0080, chatbox);
    result.cursor = scriptCursor + SETFLAGS_3E_CMD_BYTES;
    return result;
}

/* chatbox_scriptCmdSetFlags3e80_8042350: r4 = script cursor, r5 = chatbox
 * -> r0 = 1 (success), r4 = cursor advanced by 2 */
Next chatbox_scriptCmdSetFlags3e80_8042350(void) {
    chatbox_scriptCmdSetFlags3e80_result result = chatbox_scriptCmdSetFlags3e80_step(R4, G(Chatbox, R5));
    R4 = result.cursor;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042360 ── */
MapIds play_map_music_for_event(void);
void play_map_music(u32 pass_through_r2);

enum {
    SCRIPT_PARAM_BYTES = 2 /* size of this script command's own parameters */
};

/* Pick the music track for the current map and start playing it.
 * Returns the map group and number that the track selection looked up. */
MapIds play_chatbox_music(void) {
    MapIds map = play_map_music_for_event();
    play_map_music(map.mapNumber);
    return map;
}

/* Script command: start the current map's music, skip the command's parameters and report 1. */
Next chatbox_8042360(void) {
    MapIds map = play_chatbox_music();
    R2 = map.mapNumber;
    R4 += SCRIPT_PARAM_BYTES;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042370 ── */
PlayBgmResult play_bgm(u32 song_id, u32 channel_arg, u32 channel_index);

enum {
    SCRIPT_SOUND_CHANNEL = 0x1F /* sound channel used for sounds queued by the chatbox script */
};

/* Play the sound queued in the chatbox script entry: its third byte is the song id
 * and its fourth byte is that sound's parameter. Returns what play_bgm leaves. */
PlayBgmResult chatbox_skip_record(Rec_chatbox_skip_record_record *record) {
    u32 sound_id = record->unk_02;
    u32 sound_param = record->unk_03;
    return play_bgm(sound_id, sound_param, SCRIPT_SOUND_CHANNEL);
}

/* chatbox_8042370(r4 = script cursor) -> r0 = 1, r2/r3 = from play_bgm, r4 = next script entry */
Next chatbox_8042370(void) {
    PlayBgmResult sound = chatbox_skip_record(G(Rec_chatbox_skip_record_record, R4));
    R2 = sound.request_word2;
    R3 = sound.request_function;
    R4 += sizeof(Rec_chatbox_skip_record_record);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_FB_special ── */
/* Chatbox "FB special" script command (08042388).
 *
 * The byte at offset 1 of the current script command selects the action (the original's
 * jump table jt_804239C). The matching handler runs, and what it leaves behind goes back
 * to whoever ran the script step. */

ChatboxGiveZennyResult chatbox_give_zenny(u32 sound_param, GiveZennyScript *script,
                                          Rec_chatbox_give_zenny_chatbox *chatbox, u32 kept_value);
ChatboxGiveChipCommand chatbox_play_and_give(Rec_chatbox_play_and_give_script *script, Chatbox *chatbox,
                                             u32 sound_param);
ChatboxBattleFade start_battle_from_chatbox(Chatbox *chatbox, u32 fade_params, u32 slot_offset);
StartBattleCommandResult chatbox_start_battle_command(u32 sound_param, u32 fade_slot_offset,
                                                      Rec_chatbox_start_battle_command_script *script,
                                                      Chatbox *chatbox);
void chatbox_open_shop_once(Rec_chatbox_open_shop_once_script_ctx *script_ctx, Chatbox *chatbox, u32 *fade_params,
                            u32 *slot_offset);
u32 run_chip_trader_command(ChipTraderCommand **cursor, Chatbox *chatbox, ScreenFadeResult *fade);
struct HpCommandResult chatbox_add_navi_hp(const u8 *script, u32 sound_param, u32 *stored_value, u32 *entry_addr);
u32 chatbox_launch_bbs_command(Rec_chatbox_launch_bbs_command_command *command, Chatbox *chatbox, u32 *fade_params,
                               u32 *slot_offset);
ChatboxWarpResult chatbox_script_step(Chatbox *chatbox, u32 chatbox_address, u32 first_leftover,
                                      MapTransitionRegs transition);
u32 run_give_folder_command(const u8 *command, u32 *last_value, u32 *last_entry_value);
ScreenFadeResult chatbox_launch_once(const Rec_chatbox_launch_once_request *request, Chatbox *chatbox);
void chatbox_launchMailOption(Chatbox *chatbox, Rec_chatbox_launchMailOption_optionPtr *optionPtr, u32 *fade_params,
                              u32 *slot_offset);

/* Action byte of the command; the other table entries are null. */
enum {
    ACTION_GIVE_ZENNY = 0,
    ACTION_GIVE_CHIP = 1,
    ACTION_RANDOM_BATTLE = 2,
    ACTION_START_BATTLE = 3,
    ACTION_OPEN_SHOP = 5,
    ACTION_CHIP_TRADER = 6,
    ACTION_ADD_NAVI_HP = 8,
    ACTION_LAUNCH_BBS = 10,
    ACTION_WARP = 11,
    ACTION_GIVE_FOLDER = 13,
    ACTION_REQUEST_BBS = 14,
    ACTION_LAUNCH_MAIL = 15
};

enum {
    HP_COMMAND_BYTES = 4,      /* size of the add-HP command in the script */
    GIVE_CHIP_HEADER_BYTES = 3 /* bytes of the give-chip command besides its entries */
};

/* What the script step hands back to its runner; each handler updates the parts it sets. */
typedef struct {
    u32 status;      /* handler's result */
    u32 fade_params; /* address of the screen fade parameters */
    u32 slot_offset; /* offset of the fade slot */
    u32 next_script; /* script position after the handler */
    u32 navi;        /* set by the add-HP action */
    u32 hp_amount;   /* set by the add-HP action */
} ChatboxSpecialState;

/* Read the action byte out of the current script command and run its handler. */
static void run_chatbox_FB_special(Rec_run_chatbox_FB_special_script_ptr *script, Chatbox *chatbox,
                                   ChatboxSpecialState *state) {
    u8 action = script->unk_01;

    state->next_script = (uintptr_t)script;

    switch (action) {
    case ACTION_GIVE_ZENNY: {
        ChatboxGiveZennyResult zenny =
            chatbox_give_zenny(state->fade_params, (GiveZennyScript *)script, (Rec_chatbox_give_zenny_chatbox *)chatbox,
                               state->slot_offset);
        state->status = 1;
        state->fade_params = zenny.deposit.game_state_address;
        state->slot_offset = zenny.deposit.deposit_status;
        state->next_script = zenny.next_script;
        break;
    }
    case ACTION_GIVE_CHIP: {
        ChatboxGiveChipCommand gift =
            chatbox_play_and_give((Rec_chatbox_play_and_give_script *)script, chatbox, state->fade_params);
        state->status = 1;
        state->fade_params = gift.chips.countField;
        state->slot_offset = gift.chips.status;
        state->next_script += gift.entryBytes + GIVE_CHIP_HEADER_BYTES;
        break;
    }
    case ACTION_RANDOM_BATTLE: {
        ChatboxBattleFade battle = start_battle_from_chatbox(chatbox, state->fade_params, state->slot_offset);
        state->status = 0;
        state->fade_params = battle.fade_params;
        state->slot_offset = battle.slot_offset;
        break;
    }
    case ACTION_START_BATTLE: {
        StartBattleCommandResult battle = chatbox_start_battle_command(
            state->fade_params, state->slot_offset, (Rec_chatbox_start_battle_command_script *)script, chatbox);
        state->status = battle.status;
        state->fade_params = battle.fade_params;
        state->slot_offset = battle.fade_slot_offset;
        break;
    }
    case ACTION_OPEN_SHOP:
        chatbox_open_shop_once((Rec_chatbox_open_shop_once_script_ctx *)script, chatbox, &state->fade_params,
                               &state->slot_offset);
        state->status = 0;
        break;
    case ACTION_CHIP_TRADER: {
        ChipTraderCommand *cursor = (ChipTraderCommand *)script;
        ScreenFadeResult fade = {.fade_params = state->fade_params, .slot_offset = state->slot_offset};
        state->status = run_chip_trader_command(&cursor, chatbox, &fade);
        state->next_script = (uintptr_t)cursor;
        state->fade_params = fade.fade_params;
        state->slot_offset = fade.slot_offset;
        break;
    }
    case ACTION_ADD_NAVI_HP: {
        struct HpCommandResult heal =
            chatbox_add_navi_hp((const u8 *)script, state->fade_params, &state->fade_params, &state->slot_offset);
        state->status = 0;
        state->next_script += HP_COMMAND_BYTES;
        state->navi = heal.navi;
        state->hp_amount = heal.hp_amount;
        break;
    }
    case ACTION_LAUNCH_BBS:
        state->status = chatbox_launch_bbs_command((Rec_chatbox_launch_bbs_command_command *)script, chatbox,
                                                   &state->fade_params, &state->slot_offset);
        break;
    case ACTION_WARP: {
        u32 chatbox_address = (uintptr_t)chatbox;
        u32 table_offset = action << 2;
        ChatboxWarpResult warp =
            chatbox_script_step(chatbox, chatbox_address, table_offset,
                                (MapTransitionRegs){state->fade_params, state->slot_offset, chatbox_address});
        state->status = 0;
        state->fade_params = warp.transition.fade_params;
        state->slot_offset = warp.transition.slot_offset;
        break;
    }
    case ACTION_GIVE_FOLDER:
        state->next_script += run_give_folder_command((const u8 *)script, &state->fade_params, &state->slot_offset);
        state->status = 0;
        break;
    case ACTION_REQUEST_BBS: {
        ScreenFadeResult fade = chatbox_launch_once((const Rec_chatbox_launch_once_request *)script, chatbox);
        state->status = 0;
        state->fade_params = (state->fade_params & ~fade.done_mask) | fade.fade_params;
        state->slot_offset = (state->slot_offset & ~fade.done_mask) | fade.slot_offset;
        break;
    }
    case ACTION_LAUNCH_MAIL:
        chatbox_launchMailOption(chatbox, (Rec_chatbox_launchMailOption_optionPtr *)script, &state->fade_params,
                                 &state->slot_offset);
        state->status = 0;
        break;
    default:
        /* Null table entries; real scripts never request them. */
        break;
    }
}

/* chatbox_FB_special(r4 = current script command, r5 = chatbox) */
Next chatbox_FB_special(void) {
    u32 chatbox = R5;
    ChatboxSpecialState state = {.fade_params = R2, .slot_offset = R3, .navi = R6, .hp_amount = R7};
    run_chatbox_FB_special(G(Rec_run_chatbox_FB_special_script_ptr, R4), G(Chatbox, chatbox), &state);
    R0 = state.status, R2 = state.fade_params, R3 = state.slot_offset;
    R4 = state.next_script, R5 = chatbox;
    R6 = state.navi, R7 = state.hp_amount;
    RETURN_TO_CALLER();
}

/* ── chatbox_80423DC ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
GiveZennyResult give_zenny(u32 amount, u32 kept1, u32 kept2, u32 kept3);

/* Script of the give-Zenny text command, layout as this function uses it: the index of the
 * amount to award, followed by a table of unaligned little-endian u32 amounts. */

/* Chatbox text command that awards Zenny.
 * The selected amount is stored in the text parameter and added to the player's Zenny.
 * Returns the script position just past that amount, and the result of the deposit. */
ChatboxGiveZennyResult chatbox_give_zenny(u32 sound_param, GiveZennyScript *script,
                                          Rec_chatbox_give_zenny_chatbox *chatbox, u32 kept_value) {
    play_sound_effect(SOUND_UNK_73, sound_param);

    Rec_chatbox_give_zenny_amount_addr *amount_bytes = &script->amounts[script->amount_index];
    u32 low_bytes = amount_bytes->unk_00 | (amount_bytes->unk_01 << 8) | (amount_bytes->unk_02 << 16);
    u32 top_byte_bits = amount_bytes->unk_03 << 24;
    u32 amount = low_bytes | top_byte_bits;

    chatbox->TextParam1 = amount;

    ChatboxGiveZennyResult result;
    /* on some paths the deposit hands these values back unchanged */
    result.deposit = give_zenny(amount, top_byte_bits, amount, kept_value);
    result.next_script = (uintptr_t)&script->amounts[script->amount_index + 1];
    return result;
}

/* chatbox_80423DC(r2 = passed to PlaySoundEffect, r3 = passed to GiveZenny, r4 = script, r5 = chatbox) -> r0 = 1, r1-r3 = left by GiveZenny, r4 = next script position */
Next chatbox_80423DC(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChatboxGiveZennyResult result =
        chatbox_give_zenny(R2, G(GiveZennyScript, R4), G(Rec_chatbox_give_zenny_chatbox, R5), R3);
    R0 = 1, R1 = result.deposit.new_balance, R2 = result.deposit.game_state_address, R3 = result.deposit.deposit_status;
    R4 = result.next_script;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042418 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
GiveChipsResult give_chips_GiveChips(u32 chipIdx, u32 codeLetter, u32 count);

enum {
    SCRIPT_CMD_FIXED_SIZE = 3 /* command bytes besides the two per counted entry */
};

/* Script command: plays a sound effect, stores the chip id and code that follow
 * the command as the text parameters, and gives the player one of that chip. */
ChatboxGiveChipCommand chatbox_play_and_give(Rec_chatbox_play_and_give_script *script, Chatbox *chatbox,
                                             u32 sound_param) {
    play_sound_effect(SOUND_UNK_73, sound_param);

    /* The chip id and code sit after the command's (count * 2 + 3) bytes. */
    u32 entry_count = script->unk_02;
    Rec_chatbox_play_and_give_params *params =
        (Rec_chatbox_play_and_give_params *)((u8 *)script + (entry_count << 1) + SCRIPT_CMD_FIXED_SIZE);

    chatbox->TextParam3 = 1;
    u32 chip_code = params->unk_01;
    chatbox->TextParam2 = chip_code;
    u32 chip_id = params->unk_00;
    chatbox->TextParam1 = chip_id;

    GiveChipsResult chips = give_chips_GiveChips(chip_id, chip_code, 1);

    /* The count is read again to skip past this command. */
    return (ChatboxGiveChipCommand){
        .chips = chips,
        .entryBytes = (script->unk_02 + 1) << 1,
    };
}

/* chatbox_8042418: 08042418-0804244C */
Next chatbox_8042418(void) {
    ChatboxGiveChipCommand res = chatbox_play_and_give(G(Rec_chatbox_play_and_give_script, R4), G(Chatbox, R5), R2);
    u32 past_entries = R4 + res.entryBytes;
    R0 = 1;
    R1 = res.chips.entryField, R2 = res.chips.countField, R3 = res.chips.status;
    R4 = past_entries + SCRIPT_CMD_FIXED_SIZE;
    RETURN_TO_CALLER();
}

/* ── chatbox_804244C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_804244C(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

PickResult_pickBattleSettingsEntry_80AA5F4 pick_battle_settings_entry(u32 filter, u32 r4, u32 r5, u32 r6, u32 r7);
void start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                              u32 sound_param);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    ENCOUNTER_FILTER = 0x1F,         /* bitmask for the random battle-settings pick */
    CHATBOX_BATTLE_FADE_TYPE = 0x2C, /* screen fade that leads into the battle */
    CHATBOX_BATTLE_FADE_STEP = 0x10,
};

/* Once per text script: start a random battle and fade the screen.
 * If it already fired, the fade values are returned as they were passed in. */
ChatboxBattleFade start_battle_from_chatbox(Chatbox *chatbox, u32 fade_params, u32 slot_offset) {
    call_chatbox_setflags_3e_chatbox_804244C(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState != 0) {
        return (ChatboxBattleFade){fade_params, slot_offset};
    }

    /* The picker only hands its last four arguments back, and they are not needed here. */
    PickResult_pickBattleSettingsEntry_80AA5F4 pick = pick_battle_settings_entry(ENCOUNTER_FILTER, 0, 0, 0, 0);

    /* The sound parameter is the encounter filter value, as in the original. */
    start_battle_StartBattle((Rec_get_battle_effects_from_settings_settings *)pick.entry, 1, ENCOUNTER_FILTER);

    ScreenFadeResult fade = set_screen_fade(CHATBOX_BATTLE_FADE_TYPE, CHATBOX_BATTLE_FADE_STEP, 0);
    chatbox->CommandState = 1;

    return (ChatboxBattleFade){fade.fade_params, fade.slot_offset};
}

/* chatbox_804244C: r5 = chatbox -> r0 = 0, r2/r3 = fade parameters and slot offset. */
Next chatbox_804244C(void) {
    u32 saved_r7 = R7; /* a callee's register code can change it; the original keeps it */
    ChatboxBattleFade fade = start_battle_from_chatbox(G(Chatbox, R5), R2, R3);
    R0 = 0;
    R2 = fade.fade_params;
    R3 = fade.slot_offset;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_804247C ── */
/* prototypes of the game functions it calls */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
Rec_get_battle_effects_from_settings_settings *battle_settings_list0_entry(u32 index);
void start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                              u32 sound_param);
u16 handle_drive_out_events(u32 event);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum { BATTLE_START_FADE_TYPE = 0x2C, BATTLE_START_FADE_STEP = 0x10, FIRST_FADE_SLOT_OFFSET = 0 };

/* What the command leaves for its caller. The two fade values are those of the screen fade when a
 * battle was started, else the ones passed in. */

/* Text script command: start the battle named by the 16-bit settings index at script bytes 2-3.
 * State 0 launches the battle and moves to state 1; any other state does nothing.
 * The status is always 0. */
StartBattleCommandResult chatbox_start_battle_command(u32 sound_param, u32 fade_slot_offset,
                                                      Rec_chatbox_start_battle_command_script *script,
                                                      Chatbox *chatbox) {
    StartBattleCommandResult result = {0, sound_param, fade_slot_offset};

    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == 0) {
        u32 settings_index = script->unk_02 | (script->unk_03 << 8);
        Rec_get_battle_effects_from_settings_settings *settings_address = battle_settings_list0_entry(settings_index);
        ScreenFadeResult fade;
        start_battle_StartBattle(settings_address, 1, sound_param);
        handle_drive_out_events(settings_index);
        fade = set_screen_fade(BATTLE_START_FADE_TYPE, BATTLE_START_FADE_STEP, FIRST_FADE_SLOT_OFFSET);
        result.fade_params = fade.fade_params;
        result.fade_slot_offset = fade.slot_offset;

        chatbox->CommandState = 1;
    }
    return result;
}

/* chatbox_804247C(r2, r3, r4 = script pointer, r5 = chatbox) -> r0, r2, r3 */
Next chatbox_804247C(void) {
    /* The battle-start callees may overwrite r4, r5 and r7, which the original saves around them. */
    u32 script = R4, chatbox = R5, savedR7 = R7;
    StartBattleCommandResult result =
        chatbox_start_battle_command(R2, R3, G(Rec_chatbox_start_battle_command_script, script), G(Chatbox, chatbox));
    R0 = result.status;
    R2 = result.fade_params;
    R3 = result.fade_slot_offset;
    R4 = script, R5 = chatbox, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── chatbox_textScriptAction_openShop_80424BC ── */
/* generated declarations of the game functions it calls (tools/abi/gen.py); called directly, no register wrappers */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ScreenFadeResult fade_out_to_shop(u32 request_arg);

/* chatbox_textScriptAction_openShop_80424BC: open the shop once per text script.
 * script_ctx: byte +2 is the shop id. chatbox: the chatbox whose flags are set.
 * Both pointers come back unchanged in r4 and r5, so the adapter does not write them.
 * r0 always comes back as 0. chatbox_set_flags' result (r1) is clobbered, so it is discarded.
 * fade_params is set from the last launch_shop call; it stays as it is when there is none.
 * slot_offset is set from the last fade_out_to_shop call; it stays as it is when there is none. */
void chatbox_open_shop_once(Rec_chatbox_open_shop_once_script_ctx *script_ctx, Chatbox *chatbox, u32 *fade_params,
                            u32 *slot_offset) {
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    /* Only open the shop the first time this text script action runs. */
    if (chatbox->CommandState == 0) {
        u32 shop_id = script_ctx->unk_02;
        ScreenFadeResult fade_result = fade_out_to_shop(shop_id);
        *slot_offset = fade_result.slot_offset;
        *fade_params = fade_result.fade_params;
        chatbox->CommandState = 1;
    }
}

Next chatbox_textScriptAction_openShop_80424BC(void) {
    chatbox_open_shop_once(G(Rec_chatbox_open_shop_once_script_ctx, R4), G(Chatbox, R5), &R2, &R3);
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_80424E0 ── */
/* layout as this function uses it: the chip trader text script command */

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ChipTraderLaunchResult launch_chip_trader(u32 requiredChips);
BugfragsCheck get_protected_bugfrags(u32 arg1);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_80424E0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

#define TRADER_TYPE_BUGFRAG 1    /* command byte 2: the BugFrag trader */
#define BUGFRAG_TRADE_COST  10   /* BugFrags needed to use the BugFrag trader */
#define NO_FALLBACK_SCRIPT  0xFF /* command byte 3: just go on with the next command */

/* Text script command that opens a chip trader.
 * cursor:  in/out, the script position at this command.
 * chatbox: the chatbox state.
 * fade:    in/out, the screen fade values left by the chip trader launcher.
 * Returns 0 while the script has to wait, 1 when it should go on (either at the
 * fallback script or at the following command). */
u32 run_chip_trader_command(ChipTraderCommand **cursor, Chatbox *chatbox, ScreenFadeResult *fade) {
    u32 fallback_script;

    /* the trader has already been launched */
    if (chatbox->CommandState != 0) {
        call_chatbox_setflags_3e_chatbox_80424E0(FLAGS_3E_UNK_0001, chatbox);
        return 0;
    }

    u32 trader_type = (*cursor)->TraderType;
    if (trader_type != TRADER_TYPE_BUGFRAG) {
        ChipTraderLaunchResult launch = launch_chip_trader(trader_type);
        *fade = launch.fade;

        if (launch.status == 0) {
            chatbox->CommandState = 1;
            call_chatbox_setflags_3e_chatbox_80424E0(FLAGS_3E_UNK_0001, chatbox);
            return 0;
        }
        /* the trader could not be launched */
        fallback_script = (*cursor)->FallbackScript;
    } else {
        /* the getter's second argument only comes back as the state pointer, unused here */
        BugfragsCheck check = get_protected_bugfrags(0);

        if ((s32)check.bugfrags >= BUGFRAG_TRADE_COST) {
            fallback_script = NO_FALLBACK_SCRIPT;
        } else {
            fallback_script = (*cursor)->FallbackScript;
        }
    }

    if (fallback_script != NO_FALLBACK_SCRIPT) {
        /* jump to the fallback script */
        u32 unused_out;
        *cursor = (ChipTraderCommand *)chatbox_config(chatbox, fallback_script, &unused_out);
    } else {
        (*cursor)++;
    }
    return 1;
}

/* chatbox_80424E0(r4 = script cursor, r5 = chatbox) -> r0 = go on, r4 = cursor */
Next chatbox_80424E0(void) {
    ChipTraderCommand *cursor = G(ChipTraderCommand, R4);
    ScreenFadeResult fade = {.fade_params = R2, .slot_offset = R3};
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = run_chip_trader_command(&cursor, G(Chatbox, R5), &fade);
    R4 = (u32)(uintptr_t)cursor;
    R2 = fade.fade_params, R3 = fade.slot_offset;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_804252C ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CurPETNaviInfo read_cur_pet_navi(void);

NaviHp get_max_and_cur_hp(u32 which_navi);
/* generated wrapper: GetMaxAndCurHPForCurPETNavi_80010D4 calls its typed function get_max_and_cur_hp directly (C values, no guest registers) */
static inline u32 call_GetMaxAndCurHPForCurPETNavi_80010D4(u32 which_navi) {
    return get_max_and_cur_hp(which_navi).cur_hp;
}

CappedStatStore clamp_and_store_navi_stat(u32 navi, u32 value);
/* generated wrapper: pet_clampNaviStatToCap_80010EC calls its typed function cap_navi_stat_and_store directly (C values, no guest registers) */
static inline void call_pet_clampNaviStatToCap_80010EC(u32 navi, u32 value, u32 *stored_value, u32 *entry_addr) {
    CappedStatStore stat_store = clamp_and_store_navi_stat(navi, value);
    *entry_addr = stat_store.entry_addr;
    *stored_value = stat_store.stored_value;
}

/* Layout of the "add HP" chatbox command in the text script. */
enum {
    HP_COMMAND_AMOUNT_LOW = 2,  /* low byte of the HP amount */
    HP_COMMAND_AMOUNT_HIGH = 3, /* high byte of the HP amount */
    HP_COMMAND_SIZE = 4         /* length of the whole command in bytes */
};

/* What the command leaves behind for the script interpreter. */

/* Chatbox command: play a sound and add the command's 16-bit HP amount to the
 * current PET navi's HP, passing the sum through the stat cap routine.
 * The amount is stored little-endian in the script.
 * stored_value is set from the last cap_navi_stat_and_store call.
 * entry_addr is set from the last clamp_and_store_navi_stat call. */
struct HpCommandResult chatbox_add_navi_hp(const u8 *script, u32 sound_param, u32 *stored_value, u32 *entry_addr) {
    play_sound_effect(SOUND_UNK_8A, sound_param);

    u32 amount_low = script[HP_COMMAND_AMOUNT_LOW];
    u32 amount_high = script[HP_COMMAND_AMOUNT_HIGH];
    u32 amount = amount_low | (amount_high << 8);

    u32 navi = read_cur_pet_navi().navi;
    u32 current_hp = call_GetMaxAndCurHPForCurPETNavi_80010D4(navi);
    call_pet_clampNaviStatToCap_80010EC(navi, current_hp + amount, stored_value, entry_addr);

    return (struct HpCommandResult){navi, amount};
}

/* chatbox_804252C(r2 = sound argument, r4 = script pointer) -> r0 = 0, r4, r6, r7 */
Next chatbox_804252C(void) {
    struct HpCommandResult result = chatbox_add_navi_hp(G(u8, R4), R2, &R2, &R3);
    R0 = 0;
    R4 += HP_COMMAND_SIZE;
    R6 = result.navi;
    R7 = result.hp_amount;
    RETURN_TO_CALLER();
}

/* ── sub_8042554 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
RngStep advance_rng_GetRNG(void);

u32 give_item_GiveItem(u32 item_id, u32 quantity, u32 entry_r5, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                       u32 entry_r12);
/* generated wrapper: GiveItem calls its typed function give_item_GiveItem directly (C values, no guest registers) */
static inline void call_GiveItem_sub_8042554(u32 item_id, u32 quantity, u32 entry_r5, u32 entry_r7, u32 entry_r9,
                                             u32 entry_r11, u32 entry_r12) {
    give_item_GiveItem(item_id, quantity, entry_r5, entry_r7, entry_r9, entry_r11, entry_r12);
}

/* Play the item-roll sound, pick a random item from the command's list, store
 * it as the chatbox's first text parameter and give one of it. The original
 * then advances its command pointer past the list, but no caller reads that,
 * so the step is omitted. The outer values are only handed on to GiveItem.
 * The command data is read through the NaviStats layout: the byte in Speed's
 * place masks the random value, and the item IDs start at Charge's place. */
static void give_random_table_item(u32 sound_param, Chatbox *chatbox, const NaviStats *command, u32 outer_value_a,
                                   u32 outer_value_b, u32 outer_value_c, u32 outer_value_d) {
    play_sound_effect(SOUND_UNK_73, sound_param);

    RngStep rng = advance_rng_GetRNG();

    u32 slot = rng.result & command->Speed;
    u32 item = (&command->Charge)[slot];

    chatbox->TextParam1 = item;
    call_GiveItem_sub_8042554(item, 1, (uintptr_t)chatbox, outer_value_a, outer_value_b, outer_value_c, outer_value_d);
}

/* sub_8042554: no register outputs. */
Next sub_8042554(void) {
    u32 saved_r6 = R6;
    give_random_table_item(R2, G(Chatbox, R5), G(NaviStats, R4), R7, R9, R11, R12);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042580 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ScreenFadeResult launch_bbs(u32 bbs);

/* Text script command: open a bulletin board (BBS).
 * Raises the chatbox flag every time, but launches the BBS only on the first pass
 * (script state 0). The BBS number is the command's third byte. fade_params and slot_offset
 * receive what starting the screen fade leaves, when it does.
 * Always returns 0. */
u32 chatbox_launch_bbs_command(Rec_chatbox_launch_bbs_command_command *command, Chatbox *chatbox, u32 *fade_params,
                               u32 *slot_offset) {
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == 0) {
        ScreenFadeResult fade = launch_bbs(command->unk_02);
        *fade_params = fade.fade_params;
        *slot_offset = fade.slot_offset;
        chatbox->CommandState = 1;
    }

    return 0;
}

/* chatbox_8042580(r4 = script command, r5 = chatbox) -> r0, r2, r3 */
Next chatbox_8042580(void) {
    R0 = chatbox_launch_bbs_command(G(Rec_chatbox_launch_bbs_command_command, R4), G(Chatbox, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── chatbox_80425A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_80425A0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

MapTransitionRegs begin_map_transition(u32 callerR5);

enum {
    MAP_WARP_STARTED = 1,          /* CommandState once the warp has been requested */
    MAP_WARP_LEFTOVER_VALUE = 0x2C /* value the map transition leaves behind for the caller */
};

/* What the script step hands back besides its zero result. */

/* Starts the map transition once for this chatbox script command.
 * The leftovers keep their incoming values unless the warp is started now. */
ChatboxWarpResult chatbox_script_step(Chatbox *chatbox, u32 chatbox_address, u32 first_leftover,
                                      MapTransitionRegs transition) {
    ChatboxWarpResult result = {first_leftover, transition, true};

    call_chatbox_setflags_3e_chatbox_80425A0(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == 0) {
        result.transition = begin_map_transition(chatbox_address);
        chatbox->CommandState = MAP_WARP_STARTED;
        result.first_leftover = MAP_WARP_LEFTOVER_VALUE;
        result.already_started = false;
    }
    return result;
}

/* chatbox_80425A0(r4, r5, r10) -> r0 = 0. N/Z come from that zero; C/V are those of the state
 * compare if the warp was already started, else those the map transition left. */
Next chatbox_80425A0(void) {
    ChatboxWarpResult result = chatbox_script_step(G(Chatbox, R5), R5, R1, (MapTransitionRegs){R2, R3, R5});
    SET_FLAGS_NZ(R0 = 0);
    R2 = result.transition.fade_params;
    R3 = result.transition.slot_offset;
    cpu.c = result.already_started || CARRY_FLAG();
    cpu.v = !result.already_started && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── chatbox_80425C0 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ScreenFadeResult launch_req_bbs(u32 initArg);

/* chatbox_80425C0: 080425C0-080425E0 THUMB, bn6f chatbox.s:5994.
 * Sets the chatbox flag mask. If the text script is not yet marked as
 * started, requests the BBS launch for the request byte at +2 and marks
 * the script as started. Returns what the launch's screen fade left, or
 * FADE_NOT_CALLED if the script had already started. */
ScreenFadeResult chatbox_launch_once(const Rec_chatbox_launch_once_request *request, Chatbox *chatbox) {
    ScreenFadeResult fade = FADE_NOT_CALLED;

    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == 0) {
        fade = launch_req_bbs(request->unk_02);
        chatbox->CommandState = 1;
    }
    return fade;
}

/* chatbox_80425C0(r4 = request, r5 = chatbox) -> r0 = 0 */
Next chatbox_80425C0(void) {
    ScreenFadeResult fade = chatbox_launch_once(G(Rec_chatbox_launch_once_request, R4), G(Chatbox, R5));
    R0 = 0;
    R2 = (R2 & ~fade.done_mask) | fade.fade_params;
    R3 = (R3 & ~fade.done_mask) | fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── chatbox_80425E0 ── */
void give_folder_with_last_value(u32 folder_id, u32 *last_value, u32 *last_entry);

/* layout of the "give folder" chatbox script command */
enum {
    GIVE_FOLDER_ARG_FOLDER_ID = 2, /* index of the folder id byte */
    GIVE_FOLDER_COMMAND_SIZE = 3   /* bytes the whole command takes */
};

/* Gives the player the folder named by the script command. Returns the number
 * of bytes the script cursor has to advance to step past the command.
 * last_value is set from the last give_folder call; it stays as it is when there is none.
 * last_entry_value is set from the last give_folder_with_last_value call; it stays as it is when there is none. */
u32 run_give_folder_command(const u8 *command, u32 *last_value, u32 *last_entry_value) {
    u32 last_entry = 0;
    give_folder_with_last_value(command[GIVE_FOLDER_ARG_FOLDER_ID], last_value, last_entry_value);
    return GIVE_FOLDER_COMMAND_SIZE;
}

/* chatbox_80425E0: r4 = cursor in, r4 = advanced cursor out, r0 = 0 */
Next chatbox_80425E0(void) {
    u32 cursor = R4, saved_r6 = R6, saved_r7 = R7;
    R4 = cursor + run_give_folder_command(G(u8, cursor), &R2, &R3);
    R6 = saved_r6;
    R7 = saved_r7;
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_launchMailOption_80425F0 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ScreenFadeResult hand_off_to_mail(u32 redraw_request);

enum { MAIL_OPTION_DONE = 1 };

/* Mail menu option: on first use, set the chatbox mask and send the mail.
 * The option is marked done only on the send path, so later calls do nothing.
 * fade_params is set from the last launch_mail call; it stays as it is when there is none.
 * slot_offset is set from the last hand_off_to_mail call; it stays as it is when there is none. */
void chatbox_launchMailOption(Chatbox *chatbox, Rec_chatbox_launchMailOption_optionPtr *optionPtr, u32 *fade_params,
                              u32 *slot_offset) {
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState != 0) {
        return;
    }

    ScreenFadeResult fade_result = hand_off_to_mail(optionPtr->unk_02);
    *slot_offset = fade_result.slot_offset;
    *fade_params = fade_result.fade_params;
    chatbox->CommandState = MAIL_OPTION_DONE;
}

/* chatbox_launchMailOption_80425F0: r4 = option pointer, r5 = chatbox. Always returns r0 = 0. */
Next chatbox_launchMailOption_80425F0(void) {
    chatbox_launchMailOption(G(Chatbox, R5), G(Rec_chatbox_launchMailOption_optionPtr, R4), &R2, &R3);
    R0 = 0;
    RETURN_TO_CALLER();
}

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
u32 give_item_GiveItem(u32 item_id, u32 quantity, u32 entry_r5, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                       u32 entry_r12);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
TakeItemResult take_item(u32 index, u32 amount);
u32 clear_key_item_slot_and_give(u32 item_index, u32 quantity, u32 caller_object, u32 caller_input, u32 caller_context,
                                 u32 caller_state, u32 caller_data);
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

        u32 outcome = give_item_GiveItem(item_id, command->Amount, (uintptr_t)chatbox, joypad, context, state, data);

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
        u32 outcome = clear_key_item_slot_and_give(command->ItemIdx, command->Amount, (uintptr_t)chatbox, joypad,
                                                   context, state, data);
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
u32 give_program_with_context(u32 lookup_key, u32 lookup_ctx, u32 quantity, u32 caller_chatbox, u32 caller_joypad,
                              u32 ctx9, u32 ctx11, u32 ctx12);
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
        give_program_with_context(program + NAVI_CUST_ITEM_BASE, variant, amount, (uintptr_t)chatbox, caller_joypad,
                                  context, state, data);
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
    u32 saved_r6 = R6;
    R4 = run_navi_cust_command(G(NaviCustCommand, R4), G(Chatbox, R5), &R2, &R3, R7, R9, R11, R12);
    R0 = 1;
    R6 = saved_r6;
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
