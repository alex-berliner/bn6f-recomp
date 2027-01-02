/*
 * text/chatbox.c
 * The chat box: starts a text script, prints its characters, and draws the box, the mugshot and the cursor.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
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
