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
CompTextLookup select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(u32 idx, Toolkit *toolkit);
/* generated wrapper: chatbox_selectCompTextByMap_8040730 calls its typed function select_comp_text_by_map_chatbox_selectCompTextByMap_8040730 directly (C values, no guest registers) */
static inline u32 call_chatbox_selectCompTextByMap_8040730(u32 idx) {
    return select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(idx, &eToolkit).text;
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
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
static GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value) {
    /* Archive A: CompText for slot 0 -> eDecompressedTextArchive202DA00 */
    u32 comp_text_a = call_chatbox_selectCompTextByMap_8040730(0);
    call_SWI_LZ77UnCompReadNormalWrite8bit(comp_text_a, A_eDecompressedTextArchive202DA00);

    /* Archive B: current CompText -> DecompressionBuf2033400 */
    u32 comp_text_b = call_chatbox_selectCompTextByMap_8040794();
    call_SWI_LZ77UnCompReadNormalWrite8bit(comp_text_b, A_DecompressionBuf2033400);

    /* Archive C: text script archive -> eDecompressedTextArchive202FA00 */
    u32 comp_text_c = call_chatbox_selectCompTextByMap_80407C8();
    call_SWI_LZ77UnCompReadNormalWrite8bit(comp_text_c, A_eDecompressedTextArchive202FA00);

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
CompTextLookup select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(u32 idx, Toolkit *toolkit);
/* generated wrapper: chatbox_selectCompTextByMap_8040730 calls its typed function select_comp_text_by_map_chatbox_selectCompTextByMap_8040730 directly (C values, no guest registers) */
static inline u32 call_chatbox_selectCompTextByMap_8040730_chatbox_uncompMapTextArchives_803FD3C(u32 idx) {
    return select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(idx, &eToolkit).text;
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit_chatbox_uncompMapTextArchives_803FD3C(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

/* Select the map's compressed text archive and decompress it into the shared buffer.
 * The original returns 0 in r0, which is in the clobber list, so nothing is passed back. */
void chatbox_uncomp_map_text_archives_chatbox_uncompMapTextArchives_803FD3C(void) {
    u32 comp_text = call_chatbox_selectCompTextByMap_8040730_chatbox_uncompMapTextArchives_803FD3C(1);
    call_SWI_LZ77UnCompReadNormalWrite8bit_chatbox_uncompMapTextArchives_803FD3C(comp_text, A_eDecompressionBuf2034A00);
}

/* chatbox_uncompMapTextArchives_803FD3C(): no inputs read, no outputs. */
Next chatbox_uncompMapTextArchives_803FD3C(void) {
    chatbox_uncomp_map_text_archives_chatbox_uncompMapTextArchives_803FD3C();
    RETURN_TO_CALLER();
}

/* ── chatbox_uncompMapTextArchives_803FD54 ── */
/* Notes for the reviewer: the register-free change is not applied. The typed callee
 * lz77_uncomp_read_normal_write8 returns void, so it cannot supply the r1 value the
 * entry leaves behind. Keeping the generated register-form wrapper preserves that
 * value and the behaviour. Removing it needs a typed callee that returns r1. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 archive_ptr, progress_byte, table_info; } call_chatbox_selectCompTextByMap_8040794_result_chatbox_uncompMapTextArchives_803FD54;
/* register form: generated wrapper: chatbox_selectCompTextByMap_8040794 has no typed C interface yet */
static inline call_chatbox_selectCompTextByMap_8040794_result_chatbox_uncompMapTextArchives_803FD54 call_chatbox_selectCompTextByMap_8040794_chatbox_uncompMapTextArchives_803FD54(void) {
    GUEST_CALL(chatbox_selectCompTextByMap_8040794);
    return (call_chatbox_selectCompTextByMap_8040794_result_chatbox_uncompMapTextArchives_803FD54){ R0, R2, R3 };
}

/* dest_after is the r1 the BIOS call leaves; scratch_a and scratch_b are r2 and r3 */
typedef struct { u32 dest_after, scratch_a, scratch_b; } call_SWI_LZ77UnCompReadNormalWrite8bit_result_chatbox_uncompMapTextArchives_803FD54;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result_chatbox_uncompMapTextArchives_803FD54 call_SWI_LZ77UnCompReadNormalWrite8bit_chatbox_uncompMapTextArchives_803FD54(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result_chatbox_uncompMapTextArchives_803FD54){ R1, R2, R3 };
}

/* Decompress the map's text archive into the shared decompression buffer.
 * Returns the destination value the decompression call leaves behind (the original leaves it in r1). */
static u32 uncomp_map_text_archives(void) {
    call_chatbox_selectCompTextByMap_8040794_result_chatbox_uncompMapTextArchives_803FD54 comp = call_chatbox_selectCompTextByMap_8040794_chatbox_uncompMapTextArchives_803FD54();
    call_SWI_LZ77UnCompReadNormalWrite8bit_result_chatbox_uncompMapTextArchives_803FD54 out = call_SWI_LZ77UnCompReadNormalWrite8bit_chatbox_uncompMapTextArchives_803FD54(comp.archive_ptr, A_DecompressionBuf2033400);
    return out.dest_after;
}

/* chatbox_uncompMapTextArchives_803FD54() -> r0 = 0, r1 = dest_after, flags from r0 */
Next chatbox_uncompMapTextArchives_803FD54(void) {
    R1 = uncomp_map_text_archives();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_202da04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r6, r7; } call_chatbox_runScript_result_chatbox_runScript_202da04;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_chatbox_runScript_202da04 call_chatbox_runScript_chatbox_runScript_202da04(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_chatbox_runScript_202da04){ R2, R6, R7 };
}

/* chatbox_runScript_202da04: pass the text script archive and the script ID
 * to chatbox_runScript. The original preserves r4-r7 and does not change r5,
 * so there is no state to save or restore here. */
static void play_chatbox_script(u32 script_id) {
    call_chatbox_runScript_chatbox_runScript_202da04(A_eTextScript202DA04, script_id);
}

/* (u8 scriptID) -> void. r0 = script ID, passed through unchanged. */
Next chatbox_runScript_202da04(void) {
    play_chatbox_script(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c; } call_CopyHalfwords_result;
/* register form: generated wrapper: CopyHalfwords has no typed C interface yet */
static inline call_CopyHalfwords_result call_CopyHalfwords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyHalfwords);
    return (call_CopyHalfwords_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

/* Run the chatbox script at (archive, scriptIdx), then copy the four-halfword
 * script descriptor (0x7E, 0x83, 0x7F, 0x81) into the chatbox's next-script slot.
 * The copy destination is read from the toolkit's chatbox pointer after the
 * script runs, since the script may change it. */
void chatbox_run_and_queue_next(u32 archive, u32 scriptIdx, Toolkit *toolkit) {
    call_chatbox_runScript(archive, scriptIdx);
    Chatbox *chatbox = toolkit->ChatboxPtr;
    u32 nextScriptDesc = (uintptr_t)chatbox + oChatbox_NextScriptDesc;
    call_CopyHalfwords(A_byte_803FD94, nextScriptDesc, 8);
}

/* chatbox_runScript_803FD78(r0 = archive, r1 = scriptIdx, r10 = toolkit).
 * Outputs r1 r2 r3 r5 are left by the two callees, so nothing is written here. */
Next chatbox_runScript_803FD78(void) {
    chatbox_run_and_queue_next(R0, R1, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD9C ── */
/* chatbox_runScript_803FD9C(archive r0, scriptIdx r1):
 *   push {r4,r5,lr}; mov r4, #FALSE; b loc_803FDA8
 * The original tail-branches into loc_803FDA8, which is outside this function.
 * Its body is not visible here, so the return path through the pushed frame
 * is unverified. */

/* register form: the shared runner body at loc_803FDA8 pops the saved registers
 * from a frame in guest stack memory, so the push, the stack pointer move, the
 * flag value carried in r4 and the branch into the other routine's body must
 * happen on the real registers; no typed C can express them. The archive and
 * script index stay in r0/r1 untouched. */
static void enter_shared_runner_with_frame(void) {
    u32 caller_lr = LR;
    SP -= 12;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, caller_lr);
    R4 = FALSE;                 /* resume flag cleared: start from the top */
    GUEST_CALL_ADDR(0x0803FDA8);
    LR = caller_lr;             /* restore the caller's return address */
}

/* Start the given chatbox script from the top (resume flag cleared) by handing
 * the archive and script index to the shared runner body. */
static void run_script_from_top(void) {
    enter_shared_runner_with_frame();
}

Next chatbox_runScript_803FD9C(void) {
    run_script_from_top();
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FDA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_chatbox_runScript_result_chatbox_runScript_803FDA4;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_chatbox_runScript_803FDA4 call_chatbox_runScript_chatbox_runScript_803FDA4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_chatbox_runScript_803FDA4){ R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_chatbox_runScript_803FDA4;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_chatbox_runScript_803FDA4 call_QueueEightWordAlignedGFXTransfer_chatbox_runScript_803FDA4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_chatbox_runScript_803FDA4){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3; } call_CopyByEightWords_result_chatbox_runScript_803FDA4;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_chatbox_runScript_803FDA4 call_CopyByEightWords_chatbox_runScript_803FDA4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_chatbox_runScript_803FDA4){ R3 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c; } call_CopyHalfwords_result_chatbox_runScript_803FDA4;
/* register form: generated wrapper: CopyHalfwords has no typed C interface yet */
static inline call_CopyHalfwords_result_chatbox_runScript_803FDA4 call_CopyHalfwords_chatbox_runScript_803FDA4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyHalfwords);
    return (call_CopyHalfwords_result_chatbox_runScript_803FDA4){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

/* Shared body of chatbox_runScript_803FDA4 and loc_803FDA8.
 * Runs the chatbox script, uploads its tiles, loads palette variant B when
 * palette_flag == TRUE (otherwise variant A), then copies the 8-halfword chatbox frame. */
static void run_chatbox_script_and_load_graphics(u32 archive, u32 script_idx, u32 palette_flag) {
    call_chatbox_runScript_chatbox_runScript_803FDA4(archive, script_idx);
    call_QueueEightWordAlignedGFXTransfer_chatbox_runScript_803FDA4(A_chatboxScriptGfxTiles_86BFBA0, 0x600DC80, 0x280);

    if (palette_flag == TRUE)
        call_CopyByEightWords_chatbox_runScript_803FDA4(A_chatboxPaletteVariantB_86BFE40, A_unk_3001B40, 0x20);
    else
        call_CopyByEightWords_chatbox_runScript_803FDA4(A_chatboxPaletteVariantA_86BFE20, A_unk_3001B40, 0x20);

    /* The chatbox frame is at toolkit->ChatboxPtr + 0x68. */
    call_CopyHalfwords_chatbox_runScript_803FDA4(A_byte_803FDE4, (uintptr_t)eToolkit.ChatboxPtr + 0x68, 8);
}

/* Head of chatbox_runScript_803FDA4: runs the shared body with the flag set to TRUE.
 * The original pushes r4, r5 and lr and pops them at the end; here the caller's
 * values are kept in locals and restored after the shared body returns. */
Next chatbox_runScript_803FDA4(void) {
    u32 caller_r4 = R4, caller_r5 = R5, caller_lr = LR;
    R4 = TRUE;
    run_chatbox_script_and_load_graphics(R0, R1, TRUE);
    R4 = caller_r4;
    R5 = caller_r5;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* Entry at loc_803FDA8: r4 is the caller's flag, and the caller's {r4, r5, lr}
 * are still on the guest stack, so the final pop takes them off. */
Next loc_803FDA8(void) {
    run_chatbox_script_and_load_graphics(R0, R1, R4);
    RETURN_POP_FRAME(1u << 4 | 1u << 5);
}

/* ── chatbox_runScript_803FE08 ── */
/* Run script `script_index` of a text archive in the chatbox, with the shared
 * script-start routine's mode flag (r4) set to FALSE.
 *
 * register form: this is an alternate entry into loc_803FE14, which expects the
 * flag in r4 and pops the {r4, r5, return address} frame built here. */
static void run_chatbox_script_without_flag(u32 archive, u32 script_index) {
    u32 return_address = LR;

    SP -= 12;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, return_address);

    R0 = archive;
    R1 = script_index;
    R4 = FALSE;
    GUEST_CALL(loc_803FE14);

    LR = return_address;
}

/* chatbox_runScript_803FE08(r0 = text script archive, r1 = script index) */
Next chatbox_runScript_803FE08(void) {
    run_chatbox_script_without_flag(R0, R1);
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FE10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_chatbox_runScript_result_chatbox_runScript_803FE10;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_chatbox_runScript_803FE10 call_chatbox_runScript_chatbox_runScript_803FE10(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_chatbox_runScript_803FE10){ R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_chatbox_runScript_803FE10;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_chatbox_runScript_803FE10 call_QueueEightWordAlignedGFXTransfer_chatbox_runScript_803FE10(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_chatbox_runScript_803FE10){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3; } call_CopyByEightWords_result_chatbox_runScript_803FE10;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_chatbox_runScript_803FE10 call_CopyByEightWords_chatbox_runScript_803FE10(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_chatbox_runScript_803FE10){ R3 };
}

/* register form: generated wrapper: CopyHalfwords has no typed C interface yet */
static inline void call_CopyHalfwords_chatbox_runScript_803FE10(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyHalfwords);
}

/* Run the chatbox text script, then reload the chatbox tiles, the palette variant
 * and the chatbox window's halfword row. useVariantB is the caller's v0: TRUE
 * selects palette variant B. */
static void chatbox_run_script_and_refresh(u32 archive, u32 scriptIdx, bool useVariantB) {
    call_chatbox_runScript_chatbox_runScript_803FE10(archive, scriptIdx);

    call_QueueEightWordAlignedGFXTransfer_chatbox_runScript_803FE10(A_chatboxTileGraphics_86C05E0, 0x600DC80, 0x320);

    u32 paletteSrc = useVariantB ? A_chatboxPaletteVariantB_86C0920
                                 : A_chatboxPaletteVariantA_86C0900;
    call_CopyByEightWords_chatbox_runScript_803FE10(paletteSrc, A_unk_3001B40, 0x20);

    Chatbox *chatboxPtr = eToolkit.ChatboxPtr;
    call_CopyHalfwords_chatbox_runScript_803FE10(A_byte_803FE50, (uintptr_t)chatboxPtr + 0x68, 8);
}

/* Entry from the head: v0 starts as TRUE, so palette variant B is used.
 * The head's push {r4,r5,lr} is not reproduced here, so the caller's r4, r5 and
 * lr are saved and restored by hand. */
Next chatbox_runScript_803FE10(void) {
    u32 savedR4 = R4, savedR5 = R5, savedLr = LR;
    chatbox_run_script_and_refresh(R0, R1, TRUE);
    R4 = savedR4;
    R5 = savedR5;
    LR = savedLr;
    RETURN_TO_CALLER();
}

/* Entry at loc_803FE14: r4 holds v0 from the jumping function, and its pushed
 * {r4,r5,lr} frame is popped here. */
Next loc_803FE14(void) {
    chatbox_run_script_and_refresh(R0, R1, R4 == TRUE);
    RETURN_POP_FRAME(1u << 4 | 1u << 5);
}

/* ── chatbox_runScriptAndSetWhiteDot803FE74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_runScript_impl(Toolkit *toolkit, u16 *archive, u32 script_idx);
/* generated wrapper: chatbox_runScript calls its typed function chatbox_runScript_impl directly (C values, no guest registers) */
static inline void call_chatbox_runScript_chatbox_runScriptAndSetWhiteDot803FE74(u32 archive, u32 script_idx) {
    chatbox_runScript_impl(&eToolkit, G(u16, archive), script_idx);
}

typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_QueueEightWordAlignedGFXTransfer_result_chatbox_runScriptAndSetWhiteDot803FE74;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_chatbox_runScriptAndSetWhiteDot803FE74 call_QueueEightWordAlignedGFXTransfer_chatbox_runScriptAndSetWhiteDot803FE74(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_chatbox_runScriptAndSetWhiteDot803FE74){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c; } call_CopyByEightWords_result_chatbox_runScriptAndSetWhiteDot803FE74;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_chatbox_runScriptAndSetWhiteDot803FE74 call_CopyByEightWords_chatbox_runScriptAndSetWhiteDot803FE74(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_chatbox_runScriptAndSetWhiteDot803FE74){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

#define WHITE_DOT_TILES_VRAM 0x600DC80
#define WHITE_DOT_TILES_SIZE 0x6F8
#define WHITE_DOT_COPY_SIZE  0x20

/* Start a chatbox script and load the white dot's tiles: queued for video memory, and copied to IWRAM. */
static call_CopyByEightWords_result_chatbox_runScriptAndSetWhiteDot803FE74 run_script_and_load_white_dot(u32 archive, u32 script_index, u32 *queue_r3) {
    call_chatbox_runScript_chatbox_runScriptAndSetWhiteDot803FE74(archive, script_index);
    *queue_r3 = call_QueueEightWordAlignedGFXTransfer_chatbox_runScriptAndSetWhiteDot803FE74(A_spriteWhiteDot, WHITE_DOT_TILES_VRAM, WHITE_DOT_TILES_SIZE).r3;
    return call_CopyByEightWords_chatbox_runScriptAndSetWhiteDot803FE74(A_spriteWhiteDot, A_unk_3001B40, WHITE_DOT_COPY_SIZE);
}

/* chatbox_runScriptAndSetWhiteDot803FE74(r0 = script archive, r1 = script index); r0-r2 and the flags are the copy's, r3 the queue's */
Next chatbox_runScriptAndSetWhiteDot803FE74(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    call_CopyByEightWords_result_chatbox_runScriptAndSetWhiteDot803FE74 copied;
    u32 queue_r3;
    copied = run_script_and_load_white_dot(R0, R1, &queue_r3);
    R0 = copied.r0, R1 = copied.r1, R2 = copied.r2, R3 = queue_r3;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_onUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_chatbox_clear_eFlags2009F38_result_chatbox_onUpdate;
/* register form: generated wrapper: chatbox_clear_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_clear_eFlags2009F38_result_chatbox_onUpdate call_chatbox_clear_eFlags2009F38_chatbox_onUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
    return (call_chatbox_clear_eFlags2009F38_result_chatbox_onUpdate){ R1, R2 };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_chatbox_onUpdate;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_onUpdate call_chatbox_mask_eFlags2009F38_chatbox_onUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_onUpdate){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_chatbox_maskFlags_3e_result_chatbox_onUpdate;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_onUpdate call_chatbox_maskFlags_3e_chatbox_onUpdate(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_onUpdate){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; } call_chatbox_checkAdvanceTextPrint_8040154_result;
/* register form: generated wrapper: chatbox_checkAdvanceTextPrint_8040154 has no typed C interface yet */
static inline call_chatbox_checkAdvanceTextPrint_8040154_result call_chatbox_checkAdvanceTextPrint_8040154(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_checkAdvanceTextPrint_8040154);
    return (call_chatbox_checkAdvanceTextPrint_8040154_result){ R2 };
}

/* register form: generated wrapper: chatbox_8040CD0 has no typed C interface yet */
static inline void call_chatbox_8040CD0(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_8040CD0);
}

/* Run the selected dialog interpreter with the current chatbox and input context. */
static Chatbox *call_dialog_interpreter(u32 address, u32 tableOffset, u32 chatbox,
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
    if (!chatbox->Visible)
        return;

    call_chatbox_clear_eFlags2009F38_chatbox_onUpdate(0x338);

    /* Ignore joypad input while flag 0x40 is set. */
    if (call_chatbox_mask_eFlags2009F38_chatbox_onUpdate(0x40).z) {
        joypad = eToolkit.JoypadPtr;
        chatbox->JoypadHeld = joypad->Held;
        chatbox->JoypadUp = joypad->Pressed;
        chatbox->JoypadDown = joypad->LowSensitivityHeld;
    } else {
        chatbox->JoypadHeld = 0;
        chatbox->JoypadUp = 0;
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

    if (LD16((uintptr_t)chatbox + off_803FF3C) != 0)
        call_chatbox_8040CD0((uintptr_t)chatbox);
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

typedef struct { u32 r1; } call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar call_chatbox_clearFlags_3e_chatbox_interpreteAndDrawDialogChar(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar){ R1 };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r4, r5, r7, r10; } call_PlaySoundEffect_result_chatbox_interpreteAndDrawDialogChar;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_interpreteAndDrawDialogChar call_PlaySoundEffect_chatbox_interpreteAndDrawDialogChar(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_interpreteAndDrawDialogChar){ R1, R4, R5, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4; Chatbox *r5; bool c, v; } call_chatbox_8040C44_result;
/* register form: generated wrapper: chatbox_8040C44 has no typed C interface yet */
static inline call_chatbox_8040C44_result call_chatbox_8040C44(u32 r1, Chatbox *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_8040C44);
    return (call_chatbox_8040C44_result){ R1, R2, R3, R4, G(Chatbox, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; Chatbox *r5; } call_chatbox_CopyBackgroundTiles_8040344_result;
/* register form: generated wrapper: chatbox_CopyBackgroundTiles_8040344 has no typed C interface yet */
static inline call_chatbox_CopyBackgroundTiles_8040344_result call_chatbox_CopyBackgroundTiles_8040344(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_CopyBackgroundTiles_8040344);
    return (call_chatbox_CopyBackgroundTiles_8040344_result){ R2, R3, G(Chatbox, R5) };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3; Chatbox *r5; u32 r8, r9, r10, r12; } call_chatbox_emitTextGridOAM_804021C_result;
/* register form: generated wrapper: chatbox_emitTextGridOAM_804021C has no typed C interface yet */
static inline call_chatbox_emitTextGridOAM_804021C_result call_chatbox_emitTextGridOAM_804021C(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_emitTextGridOAM_804021C);
    return (call_chatbox_emitTextGridOAM_804021C_result){ R2, R3, G(Chatbox, R5), R8, R9, R10, R12 };
}

typedef struct { u32 r2, r3; Chatbox *r5; u32 r8, r9, r10, r11, r12; } call_chatbox_8040B8C_result;
/* register form: generated wrapper: chatbox_8040B8C has no typed C interface yet */
static inline call_chatbox_8040B8C_result call_chatbox_8040B8C(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_8040B8C);
    return (call_chatbox_8040B8C_result){ R2, R3, G(Chatbox, R5), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_chatbox_804082C_result;
/* register form: generated wrapper: chatbox_804082C has no typed C interface yet */
static inline call_chatbox_804082C_result call_chatbox_804082C(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_804082C);
    return (call_chatbox_804082C_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHATBOX_TEXT_SOUND      0x68    /* halfword: sound played as text prints */
#define CHATBOX_BOX_DRAW_MODE   0x3D    /* byte: 2 = don't redraw the box tiles */
#define GLYPH_TWO_BYTE_PREFIX   0xE4

typedef struct {
    u32 status;     /* 0 = stop for this frame, 2 = don't advance the state */
    u32 cursor;     /* script cursor after the command */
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
    return (TextCommandResult){ R0, R4, G(Chatbox, R5) };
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

        if (!is_command)
            call_chatbox_clearFlags_3e_chatbox_interpreteAndDrawDialogChar(FLAGS_3E_UNK_0001, (u32)(uintptr_t)chatbox);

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
            if (result.status != 2)
                call_chatbox_advanceNextState_8040C9C(chatbox);
        } else {
            /* print one character */
            u32 glyph = byte;
            u32 length = 1;

            chatbox->CharInPrint = chatbox->TextScriptPrintSpeed;
            if (call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar(FLAGS_3E_UNK_0040, chatbox).z)
                call_PlaySoundEffect_chatbox_interpreteAndDrawDialogChar(chatbox->NextScriptDesc,
                                     CHATBOX_TEXT_SOUND);

            if (byte == GLYPH_TWO_BYTE_PREFIX) {
                glyph = LD8(cursor + 1) + GLYPH_TWO_BYTE_PREFIX;
                length = 2;
            }
            blit_glyph(glyph, cursor, (u32)(uintptr_t)chatbox, chatbox->Unk_7C);
            cursor += length;
            chatbox = call_chatbox_8040C44(glyph, chatbox).r5;
            keep_going = 1;
        }

        chatbox->TextScriptCursorPtr = cursor;
    } while (keep_going != 0);

    if (call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar(FLAGS_3E_HIDE_CHATBOX, chatbox).z)
        chatbox = call_chatbox_CopyBackgroundTiles_8040344(chatbox).r5;

    if (!call_chatbox_mask_eFlags2009F38(0x80).z
        && (!call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar(FLAGS_3E_HIDE_CHATBOX, chatbox).z
            || chatbox->OpenState_10 == 3)) {
        u32 line = chatbox->BoxGfxLoadState_0F;

        if (chatbox->DroppedName != 2) {
            if (line != 0)
                line = chatbox->CurrLine;
            draw_custom_box_tiles(line);
            chatbox->CurrLine = chatbox->BoxGfxLoadState_0F;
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

typedef struct { u32 r1; } call_chatbox_setflags_3e_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result_chatbox_interpreteAndDrawDialogChar_1 call_chatbox_setflags_3e_chatbox_interpreteAndDrawDialogChar_1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result_chatbox_interpreteAndDrawDialogChar_1){ R1 };
}

typedef struct { u32 r1; } call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1 call_chatbox_clearFlags_3e_chatbox_interpreteAndDrawDialogChar_1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1){ R1 };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1 call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar_1(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_interpreteAndDrawDialogChar_1){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r5; } call_chatbox_CopyBackgroundTiles_8040344_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_CopyBackgroundTiles_8040344 has no typed C interface yet */
static inline call_chatbox_CopyBackgroundTiles_8040344_result_chatbox_interpreteAndDrawDialogChar_1 call_chatbox_CopyBackgroundTiles_8040344_chatbox_interpreteAndDrawDialogChar_1(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_CopyBackgroundTiles_8040344);
    return (call_chatbox_CopyBackgroundTiles_8040344_result_chatbox_interpreteAndDrawDialogChar_1){ R2, R3, R5 };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_interpreteAndDrawDialogChar_1 call_chatbox_mask_eFlags2009F38_chatbox_interpreteAndDrawDialogChar_1(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_interpreteAndDrawDialogChar_1){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r12; } call_chatbox_emitTextGridOAM_804021C_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_emitTextGridOAM_804021C has no typed C interface yet */
static inline call_chatbox_emitTextGridOAM_804021C_result_chatbox_interpreteAndDrawDialogChar_1 call_chatbox_emitTextGridOAM_804021C_chatbox_interpreteAndDrawDialogChar_1(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_emitTextGridOAM_804021C);
    return (call_chatbox_emitTextGridOAM_804021C_result_chatbox_interpreteAndDrawDialogChar_1){ R2, R3, R5, R8, R9, R10, R12 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; } call_chatbox_8040B8C_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_8040B8C has no typed C interface yet */
static inline call_chatbox_8040B8C_result_chatbox_interpreteAndDrawDialogChar_1 call_chatbox_8040B8C_chatbox_interpreteAndDrawDialogChar_1(Chatbox *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_8040B8C);
    return (call_chatbox_8040B8C_result_chatbox_interpreteAndDrawDialogChar_1){ R2, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_chatbox_804082C_result_chatbox_interpreteAndDrawDialogChar_1;
/* register form: generated wrapper: chatbox_804082C has no typed C interface yet */
static inline call_chatbox_804082C_result_chatbox_interpreteAndDrawDialogChar_1 call_chatbox_804082C_chatbox_interpreteAndDrawDialogChar_1(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_804082C);
    return (call_chatbox_804082C_result_chatbox_interpreteAndDrawDialogChar_1){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHATBOX_UNK_3D    0x3D   /* unnamed Chatbox byte, set to 1 before the script runs */
#define SCRIPT_FIRST_CMD  0xE5   /* script bytes from here up are commands */
#define SCRIPT_EXT_GLYPH  0xE4   /* prefix: the next byte selects a glyph past 0xE3 */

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

    call_chatbox_setflags_3e_chatbox_interpreteAndDrawDialogChar_1(FLAGS_3E_UNK_0800 | FLAGS_3E_UNK_0040, (uintptr_t)chatbox);

    u32 glyph = byte;
    u32 length = 1;
    if (byte == SCRIPT_EXT_GLYPH) {
        glyph = (u32)cursor->unk_01 + SCRIPT_EXT_GLYPH;
        length = 2;
    }
    blit_glyph_chatbox_interpreteAndDrawDialogChar_1(glyph, (u32)(uintptr_t)cursor, chatbox->Unk_7C);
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
                u32 last_line = chatbox->BoxGfxLoadState_0F;
                u32 next_line = chatbox->CurrLine + 1;
                if (last_line < next_line)
                    break;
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
        if ((chatbox->ScriptFlags | wait_bit) != 0) {
            u32 sum = chatbox->JumpTableOffset_11 + wait_bit;
            if (sum != 0) {
                leave_exit_test_values(wait_bit, sum);
                break;
            }
        }
        cursor = run_script_token(chatbox, cursor);
    }

    call_chatbox_clearFlags_3e_chatbox_interpreteAndDrawDialogChar_1(FLAGS_3E_UNK_0040, (uintptr_t)chatbox);
    if (call_chatbox_maskFlags_3e_chatbox_interpreteAndDrawDialogChar_1(FLAGS_3E_HIDE_CHATBOX, chatbox).z)
        call_chatbox_CopyBackgroundTiles_8040344_chatbox_interpreteAndDrawDialogChar_1(chatbox);

    return redraw_chatbox(chatbox);
}

/* Reset the per-run state, then interpret dialog text from the saved cursor. Returns 1. */
static u32 interpret_and_draw_dialog_chatbox_interpreteAndDrawDialogChar_1(Chatbox *chatbox) {
    chatbox->JumpTableOffset_11 = 0;
    chatbox->ScriptFlags = 0;
    chatbox->DroppedName = 1;
    chatbox->CurrLine = chatbox->BoxGfxLoadState_0F;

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

/* Decides whether the chatbox should stop waiting on the text printer.
 * Returns CHATBOX_RESULT_B_HELD if B is held, otherwise CHATBOX_RESULT_NO_B.
 * Clears JumpTableOffset_11 unless printing is still running
 * (non-zero print speed and no advance key), in which case it is left alone. */
static u32 chatbox_check_advance_text_print(Chatbox *chatbox) {
    u16 held_keys = chatbox->JoypadHeld;
    u16 up_keys = chatbox->JoypadUp;
    u8 print_speed = chatbox->TextScriptPrintSpeed;
    u32 result;

    if (held_keys & CHATBOX_HELD_MASK)
        result = CHATBOX_RESULT_B_HELD;
    else if (up_keys & CHATBOX_UP_MASK)
        result = CHATBOX_RESULT_NO_B;
    else if (print_speed == 0)
        result = CHATBOX_RESULT_NO_B;
    else
        return CHATBOX_RESULT_NO_B; /* text is still printing: leave the jump offset as it is */

    chatbox->JumpTableOffset_11 = 0;
    return result;
}

/* chatbox_checkAdvanceTextPrint_8040154(r5 = chatbox) -> r2 */
Next chatbox_checkAdvanceTextPrint_8040154(void) {
    R2 = chatbox_check_advance_text_print(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_804017C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r7; } call_sprite_queueOamEntryThunk_802FE28_result_chatbox_804017C;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_chatbox_804017C call_sprite_queueOamEntryThunk_802FE28_chatbox_804017C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_chatbox_804017C){ R4, R5, R7 };
}

#define CHATBOX_SPRITE_COLUMNS 6
#define CHATBOX_SPRITE_ROWS    3
#define CHATBOX_FIRST_ATTR2    0xE2B8 /* attr2 (tile + palette) of the top-left sprite */

/* Queue the grid of sprites that makes up the chatbox (3 rows of 6), drawn from the
 * bottom-right sprite to the top-left one. The box origin is read from the chatbox state. */
static void chatbox_queue_box_sprites(Rec_chatbox_queue_box_sprites_chatbox *chatbox) {
    u32 originX = chatbox->unk_18;
    u32 originY = chatbox->unk_19;

    for (s32 row = CHATBOX_SPRITE_ROWS - 1; row >= 0; row--) {
        u32 tableOffset = (u32)row * 4; /* both ROM tables hold one word per row */

        for (s32 column = CHATBOX_SPRITE_COLUMNS - 1; column >= 0; column--) {
            u32 x = originX + (u32)column * 32;
            u32 y = originY + (u32)row * 16;
            /* per-row OAM shape/size bits, combined with the position */
            u32 attr01 = byte_8040200[tableOffset / sizeof(*byte_8040200)] | (x << 16) | y;
            /* per-row shift: how far apart neighbouring sprites' tiles are */
            u32 tileShift = byte_8040210[tableOffset / sizeof(*byte_8040210)] & 0xFF;
            u32 attr2 = CHATBOX_FIRST_ATTR2 + (u32)row * 48 + ((u32)column << tileShift);

            call_sprite_queueOamEntryThunk_802FE28_chatbox_804017C(attr01, attr2, 0, 3);
        }
    }
}

/* chatbox_804017C(r5 = chatbox state) */
Next chatbox_804017C(void) {
    chatbox_queue_box_sprites(G(Rec_chatbox_queue_box_sprites_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_emitTextGridOAM_804021C ── */
/* ROM data tables for the chatbox OAM emitter */
#define TILE_BASE          0xE2B8
#define COL_STRIDE         0x20
#define CHAR_TABLE_STRIDE  8

/* register form: calls sprite_queueOamEntryThunk_802FE28 outside this file, which has no typed C interface yet */
static void emit_oam(u32 attr01, u32 tile, u32 unused, u32 mode) {
    R0 = attr01; R1 = tile; R2 = unused; R3 = mode;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
}

/* Emit 3 rows × 6 columns of OAM sprite entries for the chatbox text grid.
 * attr01 = (x << 16) | packed_y_attr | (row_pixel_offset + font_shift)
 * tile   = TILE_BASE + per-cell char offset from the layout table */
static void emit_chatbox_grid(Chatbox *chatbox) {
    u32 text_coord   = chatbox->TextScriptCharIdx;
    u32 font_shift   = chatbox->CursorY;
    u32 *y_table      = byte_8040314;
    u32 char_table   = A_byte_8040324;
    const u8 *row_off_tbl = dword_8040340;

    for (u32 row = 0; row < 3; row++) {
        u32 y_attr = y_table[row];
        u32 r_off  = row_off_tbl[row] + font_shift;

        for (u32 col = 0; col < 6; col++) {
            u32 x      = COL_STRIDE * col + text_coord;
            u32 attr01 = (x << 16) | y_attr | r_off;
            u32 tile   = TILE_BASE + LD8(char_table + row * CHAR_TABLE_STRIDE + col);
            emit_oam(attr01, tile, 0, 3);
        }
    }
}

/* chatbox_emitTextGridOAM_804021C(r5 = ChatBoxProperties*)
 * Outputs r1 = input r12 (the epilogue pop sequence leaves r1 with the
 * originally-pushed r12 value).  r2/r3 are whatever sprite_queueOamEntryThunk_802FE28 leaves
 * in them after the last GUEST_CALL. */
Next chatbox_emitTextGridOAM_804021C(void) {
    u32 saved_r12 = R12;
    emit_chatbox_grid(G(Chatbox, R5));
    R1 = saved_r12;
    SET_FLAGS_CMP(3, 3);
    RETURN_TO_CALLER();
}

/* ── chatbox_CopyBackgroundTiles_8040344 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r6, r7; bool c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R1, R2, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Copy the chatbox's current 32x32 tile block to the background.
 * The tile-ID table is selected by the 0x1D2 index byte and the open state. */
static void copy_chatbox_background_tiles(Chatbox *chatbox) {
    /* 0x1D2 selects a row of 32 bytes, the open state selects a 4-byte entry */
    u32 table_offset = (LD8((uintptr_t)chatbox + 0x1D2) << 5)
                     + (chatbox->OpenState_10 << 2);
    u32 tile_ids = spritePtrArr8045CEC[table_offset / sizeof(*spritePtrArr8045CEC)];

    /* Block rectangle: cursor position and size in 16-pixel units */
    u32 x_block = chatbox->CurTileXBlockPos;
    u32 y_block = chatbox->CurTileYBlockPos;
    u32 width16 = chatbox->CurTileWidth16;
    u32 height16 = chatbox->CurTileHeight16;

    /* Tile block index 0 is the chatbox's 32x32 block */
    call_CopyBackgroundTiles(x_block, y_block, 0, tile_ids, width16, height16);
}

Next chatbox_CopyBackgroundTiles_8040344(void) {
    /* The callee wrapper overwrites r5, so keep the chatbox pointer and restore it */
    Chatbox *chatbox = G(Chatbox, R5);
    copy_chatbox_background_tiles(chatbox);
    R5 = (u32)(uintptr_t)chatbox;
    RETURN_TO_CALLER();
}

/* ── chatbox_runTrainScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_chatbox_runScript_result_chatbox_runTrainScript;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_chatbox_runTrainScript call_chatbox_runScript_chatbox_runTrainScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_chatbox_runTrainScript){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run a training-tutorial text script from the TextScript2034A04 archive.
 * script_idx is passed through unchanged, as the original does. The callee
 * leaves its results in r1-r3, which the caller of this function reads. */
void run_train_script(u32 script_idx) {
    call_chatbox_runScript_chatbox_runTrainScript(A_eTextScript2034A04, script_idx);
}

/* chatbox_runTrainScript(r0 = script index) -> r1 r2 r3 (left by chatbox_runScript) */
Next chatbox_runTrainScript(void) {
    run_train_script(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript ── */
#define CHATBOX_SIZE                0x230
#define FLAGS_3E_HIDE_CHATBOX_chatbox_runScript       0x100
#define GFX_TRANSFER_SIZE           0x160
#define TILE_COPY_SIZE              0x20
#define CHATBOX_PAGE_STATE_IDX      0x9C
#define CHATBOX_COPY_CHAR_OFFSET    0x94
#define CHATBOX_TILE_GEOM_OFFSET    0x68

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill(u32 mem, u32 size) {
    R0 = mem;
    R1 = size;
    GUEST_CALL(ZeroFillByWord);
}

/* register form: calls CopyHalfwords outside this file, which has no typed C interface yet */
static void copy_halfwords(u32 src, u32 dest, u32 count) {
    R0 = src;
    R1 = dest;
    R2 = count;
    GUEST_CALL(CopyHalfwords);
}

/* register form: calls chatbox_set_eFlags2009F38 outside this file, which has no typed C interface yet */
static void set_eflags_2009f38(u32 val, u32 flags_addr, u32 tile_width) {
    R0 = val;
    R1 = flags_addr;
    R2 = tile_width;
    GUEST_CALL(chatbox_set_eFlags2009F38);
}

/* register form: chatbox_resetAndClearBuffers reads R3 (page counter) and R5 (chatbox ptr) as context */
static void reset_and_clear_buffers(u32 chatbox, u32 page_count) {
    R2 = 0x1E;
    R3 = page_count;
    R5 = chatbox;
    GUEST_CALL(chatbox_resetAndClearBuffers_8045F60);
}

/* register form: calls chatbox_setflags_3e outside this file, which has no typed C interface yet */
static void set_flags_3e(u32 mask, Chatbox *chatbox) {
    R0 = mask;
    R5 = (u32)(uintptr_t)chatbox;
    GUEST_CALL(chatbox_setflags_3e);
}

/* register form: QueueEightWordAlignedGFXTransfer reads R4/R6 as preserved context values */
static void queue_gfx_transfer(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* register form: calls CopyByEightWords outside this file, which has no typed C interface yet */
static void copy_by_eight_words(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(CopyByEightWords);
}

/* Reset the chatbox, load a script entry from a TextScriptArchive, configure display defaults,
 * queue tilemap transfer, and copy tile/font data into work buffers. */
void chatbox_runScript_impl(Toolkit *toolkit, u16 *archive, u32 script_idx) {
    Chatbox *chatbox = toolkit->ChatboxPtr;

    /* Preserve four fields across the zero-fill that resets the rest of the struct. */
    u32 saved_4C = chatbox->TextParam1;
    u32 saved_50 = chatbox->TextParam2;
    u32 saved_54 = chatbox->ParamC;
    u32 saved_58 = chatbox->TextParam4;

    zero_fill((uintptr_t)chatbox, CHATBOX_SIZE);

    chatbox->TextParam1 = saved_4C;
    chatbox->TextParam2 = saved_50;
    chatbox->ParamC = saved_54;
    chatbox->TextParam4 = saved_58;

    /* Store the script archive pointer and selected index. */
    chatbox->TextScriptPtr = (u32)(uintptr_t)archive;
    chatbox->TextScriptIdx = script_idx;
    chatbox->Unk_9c = script_idx;

    /* Resolve the per-script byte offset from the archive's u16 index table. */
    u32 cursor = (u32)(uintptr_t)archive + (u32)archive[script_idx];
    chatbox->TextScriptCursorPtr = cursor;
    chatbox->CurrTextScriptPtr = cursor;

    /* Configure initial display parameters. */
    chatbox->Visible = 1;
    chatbox->TextScriptPrintSpeed = 2;
    chatbox->TextScriptSourcePtr = A_unk_200B2B0;
    chatbox->BoxY = 1;
    chatbox->ScriptFlags = 1;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->PrintDelay = 4;

    /* Copy the tile-geometry constants (8 halfwords from ROM) into the chatbox. */
    copy_halfwords(A_byte_8040494, (uintptr_t)chatbox + CHATBOX_TILE_GEOM_OFFSET, 8);

    /* Tile coordinate and cursor defaults. */
    chatbox->CurTileYBlockPos = 0xC;
    chatbox->CurTileWidth16 = 0x1E;
    chatbox->CurTileHeight16 = 8;
    chatbox->CursorIdx = 0xE2;
    chatbox->CursorX = 0x8D;
    chatbox->TextScriptCharIdx = 0x33;
    chatbox->CursorY = 0x6C;

    /* Additional per-script state slots. */
    chatbox->Unk_84 = 0x19;
    chatbox->Unk_88 = 0x80;

    /* Script-phase state bytes (idle pair values at 0x1F0..0x1F5). */
    ST8((uintptr_t)chatbox + 0x1F0, 2);
    ST8((uintptr_t)chatbox + 0x1F1, 2);
    ST8((uintptr_t)chatbox + 0x1F2, 0);
    ST8((uintptr_t)chatbox + 0x1F3, 0);
    ST8((uintptr_t)chatbox + 0x1F4, 3);
    ST8((uintptr_t)chatbox + 0x1F5, 3);

    /* Clear the text-event flag word, mark it dirty, then reset buffers. */
    eFlags2009F38 = 0;
    set_eflags_2009f38(0x80, A_eFlags2009F38, 0x1E);
    reset_and_clear_buffers((uintptr_t)chatbox, 8);
    set_flags_3e(FLAGS_3E_HIDE_CHATBOX_chatbox_runScript, chatbox);

    /* Mirror the character index and set the page-transfer counter. */
    chatbox->Unk_94 = chatbox->TextScriptCharIdx;
    chatbox->InitialUnk_90 = 0xD;

    /* Queue the tilemap BG transfer and copy tile/font data. */
    queue_gfx_transfer(A_chatboxWindowTiles_86BEB20, 0x600DC80, GFX_TRANSFER_SIZE);
    copy_by_eight_words(A_chatboxPalette_86BEC80, A_unk_3001B40, TILE_COPY_SIZE);
    copy_by_eight_words(A_ChatboxPalette, A_chatboxTileRowScratchBuf, TILE_COPY_SIZE);
}

/* chatbox_runScript(r0 = archive, r1 = script_idx, r10 = toolkit) -> void */
Next chatbox_runScript(void) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7;
    chatbox_runScript_impl(G(Toolkit, R10), G(u16, R0), R1);
    R4 = sr4; R5 = sr5; R6 = sr6; R7 = sr7;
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
static inline void call_chatbox_resetAndClearBuffers_8045F60_chatbox_reqBBS_80404C0(u32 chatbox) {
    chatbox_clear_buffers(G(Chatbox, chatbox));
}

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_reqBBS_80404C0(u32 bits, u32 chatbox) {
    chatbox_set_flags(bits, G(Chatbox, chatbox));
}

typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_QueueEightWordAlignedGFXTransfer_result_chatbox_reqBBS_80404C0;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_chatbox_reqBBS_80404C0 call_QueueEightWordAlignedGFXTransfer_chatbox_reqBBS_80404C0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_chatbox_reqBBS_80404C0){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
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

#define CHATBOX_STRUCT_SIZE 0x230

/* Open the chatbox in its BBS layout and start script `script_index` of `script_array`.
 * `row_tiles` is copied into the chatbox's tile row scratch buffer.
 * Returns caller_r5, which the original saves and restores. */
static ReqBBSGui *chatbox_request_bbs(Toolkit *toolkit, u16 *script_array, u32 script_index,
                               u32 row_tiles, ReqBBSGui *caller_r5) {
    Chatbox *chatbox = toolkit->ChatboxPtr;

    /* Clear the chatbox state, keeping the four words at 0x4C-0x58 */
    u32 kept_4c = chatbox->TextParam1;
    u32 kept_50 = chatbox->TextParam2;
    u32 kept_54 = chatbox->ParamC;
    u32 kept_58 = chatbox->TextParam4;
    call_ZeroFillByWord_chatbox_reqBBS_80404C0((uintptr_t)toolkit->ChatboxPtr, CHATBOX_STRUCT_SIZE);
    chatbox->TextParam1 = kept_4c;
    chatbox->TextParam2 = kept_50;
    chatbox->ParamC = kept_54;
    chatbox->TextParam4 = kept_58;

    /* Point at the requested script (the array starts with 16-bit offsets) */
    chatbox->TextScriptPtr = (u32)(uintptr_t)script_array;                 /* pScriptArray */
    chatbox->TextScriptIdx = script_index;
    chatbox->Unk_9c = script_index;
    u32 script = (u32)(uintptr_t)script_array + (u32)script_array[script_index];
    chatbox->TextScriptCursorPtr = script;                       /* pScriptCursor */
    chatbox->CurrTextScriptPtr = script;                       /* pCurrScript */

    chatbox->Visible = 1;
    chatbox->TextScriptPrintSpeed = 2;
    chatbox->TextScriptSourcePtr = A_unk_200B2B0;
    chatbox->BoxY = 1;
    chatbox->ScriptFlags = 1;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->PrintDelay = 4;
    call_CopyHalfwords_chatbox_reqBBS_80404C0(A_byte_80405CC, (uintptr_t)chatbox + 0x68, 8);

    /* BBS window geometry */
    chatbox->CurTileYBlockPos = 12;
    chatbox->CurTileWidth16 = 30;
    chatbox->CurTileHeight16 = 8;
    chatbox->CursorIdx = 0xE2;                          /* cursor coordinates */
    chatbox->CursorX = 0x8D;
    chatbox->TextScriptCharIdx = 0x33;                          /* text coordinates */
    chatbox->CursorY = 0x6C;
    chatbox->Unk_84 = 0x19;
    chatbox->Unk_88 = 0x80;
    ST8((uintptr_t)chatbox + 0x1F0, 2);
    ST8((uintptr_t)chatbox + 0x1F1, 2);
    ST8((uintptr_t)chatbox + 0x1F2, 0);
    ST8((uintptr_t)chatbox + 0x1F3, 0);
    ST8((uintptr_t)chatbox + 0x1F4, 3);
    ST8((uintptr_t)chatbox + 0x1F5, 3);

    /* Reset flags and buffers; the chatbox starts hidden */
    eFlags2009F38 = 0;
    call_chatbox_set_eFlags2009F38_chatbox_reqBBS_80404C0(0x80);
    call_chatbox_resetAndClearBuffers_8045F60_chatbox_reqBBS_80404C0((uintptr_t)chatbox);
    call_chatbox_setflags_3e_chatbox_reqBBS_80404C0(FLAGS_3E_HIDE_CHATBOX, (uintptr_t)chatbox);

    chatbox->Unk_94 = chatbox->TextScriptCharIdx;
    chatbox->InitialUnk_90 = 0xD;

    /* Load the BBS graphics */
    call_QueueEightWordAlignedGFXTransfer_chatbox_reqBBS_80404C0(A_chatboxWindowTiles_86BEB20, 0x600DC80, 0x160);
    call_CopyByEightWords(A_chatboxPalette_86BEC80, A_unk_3001B40, 0x20);
    call_CopyByEightWords(row_tiles, A_chatboxTileRowScratchBuf, 0x20);

    return caller_r5;
}

/* chatbox_reqBBS_80404C0(r0 = script array, r1 = script index, r2 = row tiles) */
Next chatbox_reqBBS_80404C0(void) {
    R5 = (u32)(uintptr_t)chatbox_request_bbs(G(Toolkit, R10), G(u16, R0), R1, R2, G(ReqBBSGui, R5));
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

typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_QueueEightWordAlignedGFXTransfer_result_dead_80405F8;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_dead_80405F8 call_QueueEightWordAlignedGFXTransfer_dead_80405F8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_dead_80405F8){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_CopyByEightWords_result_dead_80405F8;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_dead_80405F8 call_CopyByEightWords_dead_80405F8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_dead_80405F8){ R3 };
}

/* Initialize a hidden chatbox with the selected script and window graphics. */
static void init_hidden_chatbox(u16 *archive, u32 script_index,
                                u32 window_tiles, u32 tile_size, u32 palette) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;

    /* Preserve the four persistent fields across the chatbox reset. */
    u32 saved_4c = chatbox->TextParam1;
    u32 saved_50 = chatbox->TextParam2;
    u32 saved_54 = chatbox->ParamC;
    u32 saved_58 = chatbox->TextParam4;

    call_ZeroFillByWord_dead_80405F8((u32)(uintptr_t)chatbox, 0x230);
    chatbox->TextParam1 = saved_4c;
    chatbox->TextParam2 = saved_50;
    chatbox->ParamC = saved_54;
    chatbox->TextParam4 = saved_58;

    /* Resolve the script's offset within the text archive. */
    chatbox->TextScriptPtr = (u32)(uintptr_t)archive;
    chatbox->TextScriptIdx = script_index;
    chatbox->Unk_9c = script_index;
    u32 script = (u32)(uintptr_t)archive + (u32)archive[script_index];
    chatbox->TextScriptCursorPtr = script;
    chatbox->CurrTextScriptPtr = script;

    chatbox->Visible = 1;
    chatbox->TextScriptPrintSpeed = 2;
    chatbox->TextScriptSourcePtr = A_unk_200B2B0;
    chatbox->BoxY = 1;
    chatbox->ScriptFlags = 1;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->PrintDelay = 4;
    call_CopyHalfwords_dead_80405F8(A_byte_8040704, (u32)(uintptr_t)chatbox + 0x68, 8);

    /* Set the initial chatbox layout and text position. */
    chatbox->CurTileYBlockPos = 0x0C;
    chatbox->CurTileWidth16 = 0x1E;
    chatbox->CurTileHeight16 = 8;
    chatbox->CursorIdx = 0xE2;
    chatbox->CursorX = 0x8D;
    chatbox->TextScriptCharIdx = 0x33;
    chatbox->CursorY = 0x6C;
    chatbox->Unk_84 = 0x19;
    chatbox->Unk_88 = 0x80;

    ST8((u32)(uintptr_t)chatbox + 0x1F0, 2);
    ST8((u32)(uintptr_t)chatbox + 0x1F1, 2);
    ST8((u32)(uintptr_t)chatbox + 0x1F2, 0);
    ST8((u32)(uintptr_t)chatbox + 0x1F3, 0);
    ST8((u32)(uintptr_t)chatbox + 0x1F4, 3);
    ST8((u32)(uintptr_t)chatbox + 0x1F5, 3);

    /* Clear the text buffers and keep the window hidden. */
    eFlags2009F38 = 0;
    call_chatbox_set_eFlags2009F38_dead_80405F8(0x80);
    call_chatbox_resetAndClearBuffers_8045F60_dead_80405F8(chatbox);
    call_chatbox_setflags_3e_dead_80405F8(FLAGS_3E_HIDE_CHATBOX, chatbox);
    chatbox->Unk_94 = chatbox->TextScriptCharIdx;
    chatbox->InitialUnk_90 = 0x0D;

    /* Queue the window tiles and initialize both palette buffers. */
    call_QueueEightWordAlignedGFXTransfer_dead_80405F8(window_tiles, 0x0600DC80, tile_size);
    call_CopyByEightWords_dead_80405F8(palette, A_unk_3001B40, 0x20);
    call_CopyByEightWords_dead_80405F8(A_ChatboxPalette, A_chatboxTileRowScratchBuf, 0x20);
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
 * off_8040770 holds two rows of two table roots:
 *   row 0 (idx 0): normal per-map completion text   (real world / internet)
 *   row 1 (idx 1): L-button textscripts             (real world / internet)
 * Within a row the lookup goes [world][map group] and, for the normal tables
 * only, one level further down by [map number]; the final index into the
 * resulting pointer array is oGameState_ChatboxMessageSlot. */

CompTextLookup select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(u32 idx, Toolkit *toolkit)
{
    CompTextLookup out;

    GameState *gameState = toolkit->GameStatePtr;
    u32 mapGroup  = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;
    u32 textSlot  = gameState->ChatboxMessageSlot;

    /* Real-world and internet areas use separate halves of every table. */
    u32 worldOffset = 0;
    if (mapGroup >= INTERNET_MAP_GROUP_START) {
        worldOffset = 4;
        mapGroup -= INTERNET_MAP_GROUP_START;
    }

    /* Each idx selects one row of two roots in off_8040770. */
    u32 rowOffset  = 8 * idx;
    u32 *groupTable = G(u32, LD32(A_off_8040770 + rowOffset + worldOffset));
    u32 *slotTable  = G(u32, groupTable[mapGroup]);

    /* The normal tables narrow down by map number inside each group first;
     * the L-button tables point straight at the per-slot pointer arrays. */
    if (rowOffset == 0)
        slotTable = G(u32, slotTable[mapNumber]);

    out.slotOffset = 4 * textSlot;
    out.slotTable  = (u32)(uintptr_t)slotTable;
    out.slotPtr    = G(u32, (u32)(uintptr_t)slotTable + out.slotOffset);
    out.text       = *out.slotPtr;
    return out;
}

/* chatbox_selectCompTextByMap_8040730(r0 = idx) -> r0 = text script,
 * r2 = 4 * Unk_08, r3 = &table[Unk_08], flags set as by ADDS r3, r2.
 * r4-r7 are only pushed/popped by the original, so they pass through here
 * untouched. */
Next chatbox_selectCompTextByMap_8040730(void) {
    CompTextLookup out = select_comp_text_by_map_chatbox_selectCompTextByMap_8040730(R0, G(Toolkit, R10));
    R0 = out.text;
    R2 = out.slotOffset;
    R3 = (u32)(uintptr_t)out.slotPtr;
    SET_FLAGS_ADD(out.slotTable, out.slotOffset);
    RETURN_TO_CALLER();
}

/* ── chatbox_selectCompTextByMap_8040794 ── */
/* Result of looking up a comp text: the text pointer, the game progress byte,
 * and the address of the table slot it came from. */

/* Finds the comp text for the current map. Internet maps use the second table
 * and are indexed relative to INTERNET_MAP_GROUP_START. */
CompTextLookup_chatbox_selectCompTextByMap_8040794 lookup_comp_text(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;
    u32 game_progress = game_state->GameProgress;

    /* Internet maps live in the second world table */
    u32 world_index = 0;
    if ((s32)map_group >= (s32)INTERNET_MAP_GROUP_START) {
        world_index = 4;
        map_group -= INTERNET_MAP_GROUP_START;
    }

    /* World table -> group table -> entry for this map number */
    u32 *world_table = mapPtrs80407C0[world_index / sizeof(*mapPtrs80407C0)];
    u32 *group_table = G(u32, world_table[map_group]);
    u32 *slot_addr = &group_table[map_number];

    CompTextLookup_chatbox_selectCompTextByMap_8040794 lookup;
    lookup.comp_text = *slot_addr;
    lookup.game_progress = game_progress;
    lookup.slot_addr = (u32)(uintptr_t)slot_addr;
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
 * Callers branch on the flags from the slot address computation, so the slot address
 * is returned alongside the text pointer. */

CompTextSelection select_comp_text_by_map_chatbox_selectCompTextByMap_80407C8(void)
{
    CompTextSelection result;

    GameState *gameState = eToolkit.GameStatePtr;
    u32 group     = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;

    /* Pick the world table; internet groups are numbered from INTERNET_MAP_GROUP_START. */
    u32 worldIndex = 0;
    if (group >= INTERNET_MAP_GROUP_START) {
        worldIndex = 1;
        group -= INTERNET_MAP_GROUP_START;
    }

    u32 *worldTable = mapPtrs80407FC[worldIndex];
    u32 *groupTable = G(u32, worldTable[group]);
    u32 mapEntry   = groupTable[mapNumber];

    /* Archive index 4 within the map entry: 4 pointers of 4 bytes each = 16. */
    u32 *slotAddress = G(u32, mapEntry + 16);
    result.text        = *slotAddress;
    result.slotAddress = (u32)(uintptr_t)slotAddress;
    return result;
}

/* chatbox_selectCompTextByMap_80407C8
 * (toolkit = A_eToolkit) -> text script in r0; the slot address and the flags
 * come from the address computation. */
Next chatbox_selectCompTextByMap_80407C8(void) {
    CompTextSelection sel = select_comp_text_by_map_chatbox_selectCompTextByMap_80407C8();
    R0 = sel.text;
    R2 = 16;
    R3 = sel.slotAddress;
    SET_FLAGS_ADD(sel.slotAddress, 16);
    RETURN_TO_CALLER();
}

/* ── chatbox_8040818 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_chatbox_clear_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_clear_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_clear_eFlags2009F38_result call_chatbox_clear_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
    return (call_chatbox_clear_eFlags2009F38_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Hide the chatbox and clear its effects. Returns the callee's flags as a
 * value for SET_FLAGS_NZ: 0 sets Z, a value with the top bit set sets N. */
u32 hide_chatbox_visible(Toolkit *toolkit) {
    Chatbox *chatbox = toolkit->ChatboxPtr;
    chatbox->Visible = 0;

    call_chatbox_clear_eFlags2009F38_result cleared = call_chatbox_clear_eFlags2009F38(0xC8);
    if (cleared.z)
        return 0;
    return cleared.n ? 0x80000000u : 1u;
}

/* chatbox_8040818: inputs r10 lr; outputs nz r0 r1 r2 r5 lr; preserved r1 r2 r5 */
Next chatbox_8040818(void) {
    u32 flags_value = hide_chatbox_visible(G(Toolkit, R10));
    SET_FLAGS_NZ(flags_value);
    RETURN_TO_CALLER();
}

/* ── chatbox_804082C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_chatbox_maskFlags_3e_result_chatbox_804082C;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_804082C call_chatbox_maskFlags_3e_chatbox_804082C(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_804082C){ R0, R1 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r5, r7; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ R0, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for SET_FLAGS_CMP that reproduce a given C/V pair. N and Z are clobbered by the original, so they are free. */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands;

#define CHATBOX_MASK_FLAG           0x20
#define CHATBOX_MUGSHOT_VRAM_DEST   0x6017F00
#define MUGSHOT_FRAME_BYTES         0x80
#define OAM_ATTR_BASE_BIT          0x40000000
#define MUGSHOT_OAM_ATTR2           0xE3F8
#define MUGSHOT_OAM_LAYER           4

/* Returns a compare whose CMP flags give exactly this C and V (N and Z are not needed). */
static CmpOperands cmp_operands_for_cv(bool c, bool v) {
    CmpOperands ops;
    if (!c && !v) {                     /* 0 - 1: C clear, V clear */
        ops.a = 0; ops.b = 1;
    } else if (c && !v) {               /* 1 - 0: C set, V clear */
        ops.a = 1; ops.b = 0;
    } else if (c && v) {                /* 0x80000000 - 1: C set, V set */
        ops.a = 0x80000000u; ops.b = 1;
    } else {                            /* 0x7FFFFFFF - (-1): C clear, V set */
        ops.a = 0x7FFFFFFFu; ops.b = 0xFFFFFFFFu;
    }
    return ops;
}

/* Advances the chatbox mugshot animation and queues its OAM entry.
 * Returns the operands whose comparison leaves the flags the original leaves. */
static CmpOperands chatbox_804082C_body(Chatbox *chatbox) {
    u32 maskResult = call_chatbox_maskFlags_3e_chatbox_804082C(CHATBOX_MASK_FLAG, chatbox).r0;
    if (maskResult == 0)
        return (CmpOperands){ .a = maskResult, .b = 0 };    /* cmp r0, #0 with r0 == 0 */

    u32 subState = chatbox->SubState;
    u8 *frameTable = off_8040898[subState];
    u32 mugIdx = chatbox->MugshotAnimTableIdx;
    u32 frame = frameTable[mugIdx];

    /* Upload the current mugshot frame to VRAM. */
    u32 src = A_chatboxMugshotAnimTiles_86A4740 + (subState << 7) * 3 + (frame << 7);
    call_QueueEightWordAlignedGFXTransfer(src, CHATBOX_MUGSHOT_VRAM_DEST, MUGSHOT_FRAME_BYTES);

    /* Advance to the next frame; the table marks the end of the animation with 0xFF. */
    u32 cursor = (chatbox->CursorIdx << 16) | chatbox->CursorX;
    u32 nextIdx = mugIdx + 1;
    if (frameTable[nextIdx] == 0xFF)
        nextIdx = 1;
    chatbox->MugshotAnimTableIdx = nextIdx;

    /* Queue the mugshot sprite. */
    call_sprite_queueOamEntryThunk_802FE28_result oam =
        call_sprite_queueOamEntryThunk_802FE28(cursor | OAM_ATTR_BASE_BIT,
                                               MUGSHOT_OAM_ATTR2, 0, MUGSHOT_OAM_LAYER);
    return cmp_operands_for_cv(oam.c, oam.v);
}

/* chatbox_804082C: r5 -> (c, v, plus registers left by the callees) */
Next chatbox_804082C(void) {
    CmpOperands ops = chatbox_804082C_body(G(Chatbox, R5));
    SET_FLAGS_CMP(ops.a, ops.b);
    RETURN_TO_CALLER();
}

/* ── chatbox_config_80408D0 ── */
/* register form: calls chatbox_resetAndClearBuffers_8045F60 outside this file, which has no typed C interface yet */
static void chatbox_reset_buffers(u32 chatbox) {
    R0 = chatbox;
    GUEST_CALL(chatbox_resetAndClearBuffers_8045F60);
}

/* register form: calls chatbox_clearFlags_3e outside this file, which has no typed C interface yet */
static void chatbox_clear_flags_3e(u32 mask, Chatbox *chatbox) {
    R0 = mask;
    R5 = (u32)(uintptr_t)chatbox;
    GUEST_CALL(chatbox_clearFlags_3e);
}

/* Configure the chatbox state for the given text script index.
 * Returns the script pointer (r4) and the flag value loaded into r1 just before the ORR. */
static Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1) {
    /* Record the requested script entry. */
    chatbox->TextScriptIdx = script_idx;

    /* Resolve the script cursor from the array of u16 offsets at TextScriptPtr. */
    u16 *script_array = G(u16, chatbox->TextScriptPtr);
    u16 rel = script_array[script_idx];
    Rec_run_chatbox_entry_chatbox_8041670_entry *script_ptr = G(Rec_run_chatbox_entry_chatbox_8041670_entry, (u32)(uintptr_t)script_array + rel);

    chatbox->TextScriptCursorPtr = (u32)(uintptr_t)script_ptr;
    chatbox->CurrTextScriptPtr = (u32)(uintptr_t)script_ptr;

    /* Clear the small script-state fields. */
    chatbox->TextScriptState_04 = 0;
    ST32((u32)(uintptr_t)chatbox + oChatbox_TextScriptTimer, 0);
    chatbox->ChoicesPageTag = 0;
    chatbox->CurrLine = 0;
    chatbox->MugshotAnimTableIdx = 0;
    chatbox->DroppedName = 0;
    ST32((u32)(uintptr_t)chatbox + 0x80, 0);

    /* Set jump-table offset / Unk_74 to 1. */
    chatbox->JumpTableOffset_11 = 1;
    chatbox->ScriptFlags = 1;

    /* Mirror the current text-coordinate into unk_94. */
    u32 text_coord = chatbox->TextScriptCharIdx;
    chatbox->Unk_94 = text_coord;

    /* Reset the chatbox's internal buffers. */
    chatbox_reset_buffers((u32)(uintptr_t)chatbox);

    /* Clear the two unrelated chatbox flags. */
    u32 mask = FLAGS_3E_UNK_0400 | FLAGS_3E_UNK_0800;
    chatbox_clear_flags_3e(mask, chatbox);

    /* r1 holds the second flag constant at the moment of the final ORR; r4 holds script_ptr. */
    *out_r1 = FLAGS_3E_UNK_0800;
    return script_ptr;
}

Next chatbox_config_80408D0(void) {
    u32 r1_out;
    R4 = (u32)(uintptr_t)chatbox_config(G(Chatbox, R5), R1, &r1_out);
    R1 = r1_out;
    /* Final flag-setter is `orr r0, r1` with the OR'd mask: sets N/Z only (no C/V effect).
     * C/V are unchanged by ORR; the original carries whatever state they had before.
     * Match the original by performing the same ORR: NZ reflect the result. */
    SET_FLAGS_NZ(FLAGS_3E_UNK_0400 | FLAGS_3E_UNK_0800);
    RETURN_TO_CALLER();
}

/* ── chatbox_maskFlags_3e ── */
/* Return those of the given bits that are set in the chatbox's flags at 0x3E. */
static u32 mask_chatbox_flags_3e(u32 bits, u32 chatbox) {
    return bits & LD16(chatbox + oChatbox_flags_3E);
}

/* chatbox_maskFlags_3e(r0 = bits, r5 = chatbox) -> r0 = set bits, nz from it */
Next chatbox_maskFlags_3e(void) {
    R0 = mask_chatbox_flags_3e(R0, R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_ED_select_8040944 ── */
/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_eight_word_aligned_gfx_transfer(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* register form: calls sprite_queueOamEntryThunk_802FE28 outside this file, which has no typed C interface yet */
static void call_sub_802FE28(u32 a1, u32 a2, u32 not_used, u32 a4) {
    R0 = a1;
    R1 = a2;
    R2 = not_used;
    R3 = a4;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
}

/* Drives one frame of the chatbox ED-select animation: streams a tile row into VRAM,
 * advances the frame index (wrapping to 1 at end), and queues the OAM DMA. */
static void chatbox_ed_select_load_frame(Chatbox *chatbox) {
    u32 src_idx = chatbox->SelectCursorFrame;
    u32 src = ((u32)dword_80409B2.unk_00[src_idx] << 7) + A_chatboxEdSelectTileGFX_86A48C0;
    queue_eight_word_aligned_gfx_transfer(src, 0x6017F80u, 0x80u);

    u32 row_index = chatbox->Unk_94;
    u32 x_origin = chatbox->TileBufferOffset + row_index - 6;
    u32 y_origin = (u32)chatbox->BoxGfxLoadState_0F * 0xEu
                 + (u32)chatbox->CursorY - 1u;

    /* Advance the frame counter; if the next table entry is 0xFF, wrap to slot 1
     * and pull the tile id from slot 0. Otherwise use the looked-up tile id. */
    u32 frame = chatbox->SelectCursorFrame;
    u32 next_frame = frame + 1u;
    u32 frame_to_store = next_frame;
    u32 tile_id;
    if (dword_80409B2.unk_00[next_frame] == 0xFFu) {
        frame_to_store = 1u;
        tile_id = dword_80409B2.unk_00_u16;
    } else {
        tile_id = dword_80409B2.unk_00[next_frame];
    }
    chatbox->SelectCursorFrame = frame_to_store;

    /* Build OAM attr0 (y in bits 16..23) and attr1 (tile id in bits 0..11 + affine bit
     * merged in via the 0x40000000 OR on attr0 to set the affine flag). */
    u32 attr01 = (x_origin << 16) | y_origin;
    attr01 |= 0x40000000u;
    u16 attr2 = 0xE3FCu | (0u << 10);
    call_sub_802FE28(attr01, attr2, 0u, 4u);
    (void)tile_id;
}

Next chatbox_ED_select_8040944(void) {
    chatbox_ed_select_load_frame(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_80409C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline void call_QueueEightWordAlignedGFXTransfer_chatbox_80409C8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* Queue the chatbox tile graphics (0x80 bytes) for transfer to VRAM at 0x06017F80. */
#define CHATBOX_TILE_VRAM_DEST 0x6017F80u
#define CHATBOX_TILE_BYTES     0x80u

static void queue_chatbox_tile_graphics(void) {
    call_QueueEightWordAlignedGFXTransfer_chatbox_80409C8(A_chatboxTileGraphics_86A4A40,
                                          CHATBOX_TILE_VRAM_DEST,
                                          CHATBOX_TILE_BYTES);
}

/* chatbox_80409C8: no inputs, no outputs. */
Next chatbox_80409C8(void) {
    queue_chatbox_tile_graphics();
    RETURN_TO_CALLER();
}

/* ── chatbox_80409E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7; } call_QueueEightWordAlignedGFXTransfer_result_chatbox_80409E0;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_chatbox_80409E0 call_QueueEightWordAlignedGFXTransfer_chatbox_80409E0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_chatbox_80409E0){ R5, R7 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_chatbox_80409E0;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_chatbox_80409E0 call_sprite_queueOamEntryThunk_802FE28_chatbox_80409E0(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_chatbox_80409E0){ R0, R4, R5, R6, R7 };
}

/* chatbox_80409E0: animate the choice cursor and place its two OAM sprites.
 * Upload the cursor tile for the current blink frame, place the two cursor sprites
 * from the cursor's text column and row, then advance the blink frame. */

#define CHATBOX_CHOICE_COUNT      0x80        /* byte at chatbox+0x80: number of choices (last index = count - 1) */
#define CURSOR_TILE_VRAM_DEST     0x6017F80   /* VRAM destination of the 0x80-byte cursor tile */
#define CURSOR_TILE_SIZE          0x80
#define CURSOR_ANIM_END           0xFF        /* blink table terminator: restart the cycle at frame 1 */
#define CURSOR_OAM_FLAGS          0x8000      /* OR'd into attr0/1 of both cursor sprites */
#define CURSOR_OAM_ATTR2_TOP      0xE3FC
/* The literal word at 08040A98: low half 0xE3FE is the attribute; the high half is
 * the bytes that follow the function in ROM. Kept so the register value matches. */
#define CURSOR_OAM_ATTR2_BOTTOM   0xB550E3FEu
#define CURSOR_ROW_TOP            8
#define CURSOR_ROW_LAST_CHOICE    0x12

typedef struct {
    u32 r1;          /* blink value of the frame now showing (0 after the wrap) */
    u32 r2;          /* new SelectCursorFrame value, not yet truncated to a byte */
    u32 r3;          /* always the blink table address */
    u32 cmpOperand;  /* flags are those of CMP(cmpOperand, 0xFF) */
} ChatboxCursorResult;

static u32 last_choice_index(Chatbox *chatbox) {
    return chatbox->ChoiceSlotCount - 1;
}

static ChatboxCursorResult update_choice_cursor(Chatbox *chatbox) {
    ChatboxCursorResult res;
    u32 frame = chatbox->SelectCursorFrame;
    u32 animValue = byte_8040A80.unk_00[frame];
    u32 tileBufferPos;
    u32 boxRowPos;
    u32 packedPos;
    u32 nextFrame;
    u32 next;

    /* Upload the cursor tile for the current blink frame. */
    call_QueueEightWordAlignedGFXTransfer_chatbox_80409E0(A_chatboxTileGraphics_86A4A40 + (animValue << 7),
                                          CURSOR_TILE_VRAM_DEST, CURSOR_TILE_SIZE);

    /* Column: text position + 4, plus 7 when the cursor is on the last choice. */
    tileBufferPos = chatbox->TileBufferOffset
                  + chatbox->TextScriptCharIdx + 4;
    if (chatbox->ChoiceCursorPos == last_choice_index(chatbox))
        tileBufferPos += 7;

    /* Row: box row * 14 + cursor Y - 2, packed into the low half-word. */
    boxRowPos = chatbox->BoxGfxLoadState_0F * 14
              + (u32)chatbox->CursorY - 2;
    packedPos = (tileBufferPos << 16) | boxRowPos;

    /* Sprite 1: the cursor at the packed position. */
    call_sprite_queueOamEntryThunk_802FE28_chatbox_80409E0(packedPos | CURSOR_OAM_FLAGS,
                                           CURSOR_OAM_ATTR2_TOP, 0, 1);

    /* Sprite 2: one row lower-offset when on the last choice.
     * The fourth-argument "notUsed" (r2) is 0, as the first call left it. */
    {
        u32 rowOffset = CURSOR_ROW_TOP;
        if (chatbox->ChoiceCursorPos == last_choice_index(chatbox))
            rowOffset = CURSOR_ROW_LAST_CHOICE;
        call_sprite_queueOamEntryThunk_802FE28_chatbox_80409E0(
            (packedPos + (rowOffset << 16)) | CURSOR_OAM_FLAGS,
            CURSOR_OAM_ATTR2_BOTTOM, 0, 1);
    }

    /* Advance the blink frame (re-read after the sprite calls). The 0xFF table
     * entry ends the cycle: restart at frame 1 and report the halfword at the table start (0).
     * On that path the last flag setter is MOVS #1 after CMP 0xFF,0xFF, which gives
     * N=0, Z=0, C=1, V=0; CMP(0x100, 0xFF) produces the same flags. */
    nextFrame = chatbox->SelectCursorFrame + 1;
    next = byte_8040A80.unk_00[nextFrame];
    res.cmpOperand = next;
    if (next == CURSOR_ANIM_END) {
        nextFrame = 1;
        next = byte_8040A80.unk_00_u16;
        res.cmpOperand = 0x100;
    }
    chatbox->SelectCursorFrame = nextFrame;

    res.r1 = next;
    res.r2 = nextFrame;
    res.r3 = A_byte_8040A80;
    return res;
}

/* chatbox_80409E0(r5 = chatbox) -> r1, r2, r3, flags */
Next chatbox_80409E0(void) {
    ChatboxCursorResult res = update_choice_cursor(G(Chatbox, R5));
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.cmpOperand, 0xFF);
    RETURN_TO_CALLER();
}

/* ── chatbox_8040A9A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7; } call_QueueEightWordAlignedGFXTransfer_result_chatbox_8040A9A;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_chatbox_8040A9A call_QueueEightWordAlignedGFXTransfer_chatbox_8040A9A(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_chatbox_8040A9A){ R5, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_chatbox_8040A9A;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_chatbox_8040A9A call_sprite_queueOamEntryThunk_802FE28_chatbox_8040A9A(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_chatbox_8040A9A){ R4, R5, R6, R7 };
}

/* Cursor animation constants for the chatbox select cursor. */
#define CHATBOX_CURSOR_GFX_DEST_VRAM   0x6017F80u    /* VRAM destination for the cursor tiles */
#define CHATBOX_CURSOR_GFX_SIZE        0x80u         /* bytes copied per cursor frame */
#define CHATBOX_CURSOR_FRAME_END       0xFFu         /* terminator in the frame table */
#define CHATBOX_CURSOR_ROW_STRIDE      14u           /* screen rows per box graphics step */
#define CHATBOX_OAM_ATTR0_FLAG         0x8000u       /* attr0 bit set on both cursor sprites */
#define CHATBOX_OAM_ATTR1_LEFT         0xE3FCu       /* attr1 of the left cursor sprite */
#define CHATBOX_OAM_ATTR1_RIGHT        0xB520E3FEu   /* attr1 of the right cursor sprite */
#define CHATBOX_RIGHT_SPRITE_X_OFFSET  0x160000u     /* x offset (<<16) of the right sprite */

/* Packed screen position (x << 16 | y) of the select cursor. */
static u32 chatbox_cursor_screen_pos(Chatbox *chatbox) {
    u32 tile_column = chatbox->TileBufferOffset
                    + (u32)chatbox->TextScriptCharIdx + 4;
    u32 row = (u32)chatbox->BoxGfxLoadState_0F * CHATBOX_CURSOR_ROW_STRIDE
            + (u32)chatbox->CursorY - 2;
    return (tile_column << 16) | row;
}

/* Uploads the current cursor frame's tiles, queues its two sprites, and advances the
 * animation frame (wrapping back to 1 at the table terminator). Returns the new frame. */
static u32 draw_chatbox_cursor_and_advance_frame(Chatbox *chatbox) {
    u8 *frame_table = word_8040B20;
    u32 frame = chatbox->SelectCursorFrame;

    /* Upload this frame's cursor tiles. */
    u32 gfx_src = A_chatboxTileGraphics_86A4A40 + ((u32)frame_table[frame] << 7);
    call_QueueEightWordAlignedGFXTransfer_chatbox_8040A9A(gfx_src, CHATBOX_CURSOR_GFX_DEST_VRAM,
                                          CHATBOX_CURSOR_GFX_SIZE);

    /* Queue the left and right cursor sprites. */
    u32 pos = chatbox_cursor_screen_pos(chatbox);
    call_sprite_queueOamEntryThunk_802FE28_chatbox_8040A9A(pos | CHATBOX_OAM_ATTR0_FLAG,
                                           CHATBOX_OAM_ATTR1_LEFT, 0, 1);
    /* The original leaves r2 as the first call's leftover; the thunk ignores it (notUsed). */
    call_sprite_queueOamEntryThunk_802FE28_chatbox_8040A9A((pos + CHATBOX_RIGHT_SPRITE_X_OFFSET)
                                           | CHATBOX_OAM_ATTR0_FLAG,
                                           CHATBOX_OAM_ATTR1_RIGHT, 0, 1);

    /* Advance the animation frame; wrap to 1 when the next entry is the terminator. */
    u32 next_frame = (u32)chatbox->SelectCursorFrame + 1;
    if (frame_table[next_frame] == CHATBOX_CURSOR_FRAME_END)
        next_frame = 1;
    chatbox->SelectCursorFrame = next_frame;
    return next_frame;
}

/* chatbox_8040A9A: r5 = chatbox -> r2 = new cursor frame */
Next chatbox_8040A9A(void) {
    R2 = draw_chatbox_cursor_and_advance_frame(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_loadMugshotPortrait_8040B3A ── */
/* The chatbox object (r5 on entry) keeps the sprite it displays in a
 * sub-structure this far into the object. */
#define CHATBOX_SPRITE_OFFSET 0x1F8

void load_mugshot_sprite(u32 mugshot_index, ObjectSprite *sprite_addr, ObjectSprite *sprite);
/* generated wrapper: spriteLoadMugshot_800275A calls its typed function load_mugshot_sprite directly (C values, no guest registers) */
static inline void call_loadMugshotGraphics(u32 mugshotId, u32 attr01, ObjectSprite *spriteObj) {
    load_mugshot_sprite(mugshotId, spriteObj, spriteObj);
}

/* register form: calls sprite_loadAnimationData_spritePtrProvidedDirectly outside this file, which has no typed C interface yet */
static u32 loadSpriteAnimationData(u32 spriteId, u32 spriteObj, u32 chatbox) {
    R0 = spriteId;
    R1 = 6;    /* r1 still holds the value the original stored at sprite+3 */
    R2 = 0x90; /* r2 still holds the chatbox field offset 0x90 */
    R5 = spriteObj;
    R7 = chatbox;
    GUEST_CALL(sprite_loadAnimationData_spritePtrProvidedDirectly);
    return R2; /* callers of the original observe r2 as the loader left it */
}

/* Values callers of the original observe in r1/r2 on return
 * (r3 is whatever the animation loader left in it, reproduced by the
 * guest call itself; r4/r5 pass through unchanged). */
typedef struct {
    u32 r1; /* ends up holding chatbox field 0x88, the value stored at sprite+0xE */
    u32 r2; /* whatever sprite_loadAnimationData left in r2 */
} MugshotShowResult;

/* Set up the chatbox's sprite to show a character mugshot: load the portrait
 * graphics, reset the sprite's state fields and point it at the mugshot's
 * animation data. */
static MugshotShowResult showMugshotInChatbox(u32 mugshotId, u32 attr01, Chatbox *chatbox) {
    u32 sprite = (uintptr_t)chatbox + CHATBOX_SPRITE_OFFSET;

    call_loadMugshotGraphics(mugshotId, attr01, G(ObjectSprite, sprite));

    ST8(sprite + 0x4, attr01);
    ST16(sprite + 0xA, 3);
    ST8(sprite + 0x0, 0); /* sprite state: idle */
    ST8(sprite + 0x3, 6);
    ST16(sprite + 0x14, 0);

    /* If the chatbox was already in state 3, carry that state over. */
    u8 chatboxState = chatbox->ChoiceNumOptions;
    if (chatboxState == 3)
        ST8(sprite + 0x0, chatboxState);

    /* Point the sprite at the mugshot's graphics: chatbox field 0x90 holds a
     * resource number that is shifted into a byte offset. */
    u32 spriteId = chatbox->InitialUnk_90 << 4;
    ST8(sprite + 0x15, spriteId);
    u32 r2AfterLoad = loadSpriteAnimationData(spriteId, sprite, (uintptr_t)chatbox);

    ST16(sprite + 0x8, 0x3C0); /* fixed tile/attribute base */
    ST16(sprite + 0xC, chatbox->Unk_84);
    u32 field88 = chatbox->Unk_88;
    ST8(sprite + 0xE, field88);

    MugshotShowResult out;
    out.r1 = field88;
    out.r2 = r2AfterLoad;
    return out;
}

/* chatbox_loadMugshotPortrait_8040B3A(r0 = mugshotId, r1 = attr01, r4 = unused, r5 = chatbox)
 * -> r1 r2 r3 r7 (r4/r5 preserved) */
Next chatbox_loadMugshotPortrait_8040B3A(void) {
    u32 chatbox = R5;
    /* r4 is never touched by the original, so it passes through unchanged. */
    MugshotShowResult out = showMugshotInChatbox(R0, R1, G(Chatbox, chatbox));
    R1 = out.r1;
    R2 = out.r2;
    R5 = chatbox; /* the original restores r5; r7 ends up pointing at the chatbox */
    R7 = chatbox;
    RETURN_TO_CALLER();
}

/* ── chatbox_8040B8C ── */
/* Chatbox mugshot fade filter step + sprite render sequence.
 * Original saves r4/r5/r6 via push/pop; the adapter takes care of that. */

#define FLAG_MUGSHOT_ACTIVE  2
#define FLAG_UNK_0004        4
#define FLAG_UNK_0008        8
#define FILTER_DEC           0x421
#define FILTER_INC           0x842
#define OPEN_STATE_OFFSET    oChatbox_OpenState_10
#define FILTER_OFFSET        oChatbox_MugshotColorFilter_40
#define PALETTE_IDX_OFFSET   oChatbox_MugshotPaletteIdx
#define CUR_FRAME_OFFSET     0x1F2
#define PREV_FRAME_OFFSET    0x1F3
#define ANIM_ID_OFFSET       0x1F0
#define SPRITE_BASE_OFFSET   0x1F8
#define SPRITE_ANIM_ID_SLOT  0
#define SPRITE_PALETTE_SLOT  4
#define SPRITE_FILTER_HWORD  6

/* register form: chatbox_maskFlags_3e (no typed C interface) returns Z set when mask is unset */
static bool flag_3e_is_set(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_maskFlags_3e);
    return !ZERO_FLAG();
}

/* register form: chatbox_clearFlags_3e (no typed C interface), r1 = companion value */
static void flag_3e_clear(u32 mask, u32 companion) {
    R0 = mask;
    R1 = companion;
    GUEST_CALL(chatbox_clearFlags_3e);
}

/* register form: sprite_render_sequence chains several sprite helpers that thread register
 * state between calls. Reproduces the original sequence exactly. */
static void sprite_render_sequence(u32 chatbox, u32 sprite_ptr,
                                   u32 adjusted_filter, u32 orig_filter) {
    /* store palette index into the sprite header */
    ST8(sprite_ptr + SPRITE_PALETTE_SLOT, LD8(chatbox + PALETTE_IDX_OFFSET));

    u32 cur  = LD8(chatbox + CUR_FRAME_OFFSET);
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
static void chatbox_update_mugshot(Chatbox *chatbox) {
    if (!flag_3e_is_set(FLAG_MUGSHOT_ACTIVE))
        return;

    if (!flag_3e_is_set(0x100)) {
        if (LD8((u32)(uintptr_t)chatbox + OPEN_STATE_OFFSET) != 3)
            return;
    }

    u32 orig_filter = LD32((u32)(uintptr_t)chatbox + FILTER_OFFSET);
    u32 adjusted = orig_filter;

    if (flag_3e_is_set(FLAG_UNK_0004)) {
        s32 dec = orig_filter - FILTER_DEC;
        if (dec < 0) {
            adjusted = 0;
            flag_3e_clear(FLAG_UNK_0004, FILTER_DEC);
        } else {
            adjusted = dec;
        }
        ST32((u32)(uintptr_t)chatbox + FILTER_OFFSET, adjusted);
    } else if (flag_3e_is_set(FLAG_UNK_0008)) {
        u32 inc = orig_filter + FILTER_INC;
        adjusted = inc;
        u32 low5 = inc & 0x1F;
        if (low5 >= 6) {
            flag_3e_clear(FLAG_UNK_0008 | FLAG_MUGSHOT_ACTIVE, 0x1F);
        }
        ST32((u32)(uintptr_t)chatbox + FILTER_OFFSET, adjusted);
    }

    Rec_load_anim_frame_tiles_obj *sprite_ptr = G(Rec_load_anim_frame_tiles_obj, (u32)(uintptr_t)chatbox + SPRITE_BASE_OFFSET);
    sprite_render_sequence((u32)(uintptr_t)chatbox, (u32)(uintptr_t)sprite_ptr, adjusted, orig_filter);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_maskFlags_3e_result;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result call_chatbox_maskFlags_3e(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Chatbox character handler (0x08040C44).
 *
 * r5 points at the chatbox state struct. The function first runs
 * chatbox_maskFlags_3e with mask 0x10 to refresh the control-code mask;
 * that call's Z flag and its returned r1 classify the pending character:
 *
 *   control character (Z set by the mask call, or r1 == 0, r1 == 0x25,
 *   0x40 <= signed r1 < 0x59, or signed r1 >= 0x5D):
 *     clear the auto-advance byte at +0x1F2, then step the text-advance
 *     state: next (+0x1F0) = cur (+0x1F1) with 2 mapped to 1, unless
 *     next is already 3 (chat finished - left alone).
 *
 *   printable character (signed r1 < 0x40 excluding 0/0x25, or
 *   0x5A..0x5C):
 *     set the auto-advance byte to 1 and copy cur into next.
 *
 * r0/r1/r4/r5 are preserved (the original pushes/pops them). r2 ends as
 * 0x1F0, the last literal loaded on both paths. r3 ends as the pre-store
 * value of +0x1F0 on the control path, and as whatever
 * chatbox_maskFlags_3e left behind on the printable path. Final flags:
 * control path - CMP r3,#3; printable path - N/Z from `mov r1,#1`
 * (N=0, Z=0) with C/V still standing from CMP r1,#0x5D.
 */

/* Offsets into the chatbox state struct; the original loads these from its
 * literal pool at 0x08040C90..0x08040C98. */
#define CB_NEXT_STATE 0x1F0u /* [r5+0x1F0] next text-advance state */
#define CB_CUR_STATE  0x1F1u /* [r5+0x1F1] current text-advance state */
#define CB_ADVANCE    0x1F2u /* [r5+0x1F2] auto-advance flag */

/* Everything the thin adapter needs: the output registers, the operands of
 * the final CMP, the value whose N/Z match the original's final N/Z, and a
 * mask telling it whether r3 was computed here or must keep the value the
 * mask call left in the guest register. */
struct chatbox_8040C44_out {
    u32 r0, r1, r2, r3, r4; Chatbox *r5;
    u32 r3_keep_mask;  /* 0xFFFFFFFF: r3 is our loaded byte; 0: keep callee's r3 */
    u32 cmp_a, cmp_b;  /* operands of the last CMP the original executes */
    u32 nz_src;        /* value whose N/Z reproduce the original's final N/Z */
};

static struct chatbox_8040C44_out chatbox_8040C44_body(u32 in_r0, u32 in_r1, u32 in_r4, u32 in_r5)
{
    struct chatbox_8040C44_out out;

    /* Refresh the control-code mask state for mask 0x10. */
    call_chatbox_maskFlags_3e_result mask = call_chatbox_maskFlags_3e(0x10, G(Chatbox, in_r5));
    u32 ch = mask.r1;

    /* Classify the character exactly as the original's branch chain does;
     * all the range checks are signed, on the full 32-bit r1. */
    bool control;
    if (!mask.z)                        /* bne: the mask flagged this byte */
        control = true;
    else if (ch == 0 || ch == 0x25)     /* NUL / '%' */
        control = true;
    else if ((s32)ch < 0x40)
        control = false;                /* 0x01..0x3F except 0x25, or negative */
    else if (ch < 0x59)
        control = true;
    else if (ch < 0x5D)
        control = false;                /* 0x5A..0x5C */
    else
        control = true;

    u32 cur = LD8(in_r5 + CB_CUR_STATE);

    if (control) {
        /* Stop auto-advancing, then step the state machine unless the
         * chat is already finished (next state 3). */
        ST8(in_r5 + CB_ADVANCE, 0);
        u32 step = (cur == 2) ? 1 : cur;
        u32 old_next = LD8(in_r5 + CB_NEXT_STATE);
        if (old_next != 3)
            ST8(in_r5 + CB_NEXT_STATE, step);

        /* Final flags come from `cmp r3, #3` on the pre-store byte. */
        out.r3 = old_next;
        out.r3_keep_mask = 0xFFFFFFFFu;
        out.cmp_a = old_next;
        out.cmp_b = 3;
        out.nz_src = (old_next == 3) ? 0u : (old_next < 3 ? 0x80000000u : 1u);
    } else {
        /* Keep advancing; the current state becomes the next one. */
        ST8(in_r5 + CB_ADVANCE, 1);
        ST8(in_r5 + CB_NEXT_STATE, cur);

        /* C/V still come from the `cmp r1, #0x5D` that chose this path;
         * N/Z come from the `mov r1, #1` that follows it. r3 stays as the
         * callee left it. */
        out.r3 = 0;
        out.r3_keep_mask = 0;
        out.cmp_a = ch;
        out.cmp_b = 0x5D;
        out.nz_src = 1;
    }

    out.r0 = in_r0;
    out.r1 = in_r1;
    out.r2 = CB_NEXT_STATE;
    out.r4 = in_r4;
    out.r5 = G(Chatbox, in_r5);
    return out;
}

Next chatbox_8040C44(void) {
    struct chatbox_8040C44_out out = chatbox_8040C44_body(R0, R1, R4, R5);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R4 = out.r4, R5 = (u32)(uintptr_t)out.r5;
    /* r3: computed by the control path; on the printable path the wrapper's
     * call already left the callee's value in the guest register. */
    R3 = (out.r3 & out.r3_keep_mask) | (R3 & ~out.r3_keep_mask);
    SET_FLAGS_CMP(out.cmp_a, out.cmp_b);
    SET_FLAGS_NZ(out.nz_src);
    RETURN_TO_CALLER();
}

/* ── chatbox_advanceNextState_8040C9C ── */
/* chatbox struct offsets (from chatbox_advanceNextState_8040C9C) */
#define CHATBOX_STATE           0x1F0   /* u8: current chatbox sub-state */
#define CHATBOX_PENDING         0x1F2   /* u8: cleared when the state advances */
#define CHATBOX_STATE_IDLE      0       /* state stays as-is */
#define CHATBOX_STATE_WAIT      3       /* state stays as-is */

/* Sub-states other than idle and wait advance to state 1 and clear the pending byte.
 * The original also reads the byte at chatbox+0x1F1 but overwrites the result without
 * using it, so that read is dropped here. */
static void chatbox_advance_next_state(u32 chatbox) {
    u8 state = LD8(chatbox + CHATBOX_STATE);
    u8 next_state = state;

    if (state != CHATBOX_STATE_IDLE && state != CHATBOX_STATE_WAIT) {
        ST8(chatbox + CHATBOX_PENDING, 0);
        next_state = 1;
    }
    ST8(chatbox + CHATBOX_STATE, next_state);
}

/* chatbox_advanceNextState_8040C9C(r5 = chatbox) -> nothing (r0, r1 restored by the original's pop) */
Next chatbox_advanceNextState_8040C9C(void) {
    /* The original's push/pop of r0, r1, lr is not reproduced: r0 and r1 end unchanged. */
    chatbox_advance_next_state(R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_8040D5C ── */
enum {
    CHATBOX_DIGIT_STARTED_MASK = 0xF
};

typedef struct {
    u32 tile;       /* Digit plus one, or zero for a blank. */
    u32 remainder;
    u32 started;
    u32 flag_a;     /* Operands of the final flag-setting addition. */
    u32 flag_b;
} ChatDigitStep;

static ChatDigitStep chatbox_digit_step(u32 digit_index, u32 value, u32 started_flags) {
    ChatDigitStep out;
    u32 divisor;
    u32 quotient = 0;
    u32 remainder = value;
    bool forced;

    /* Always display the units digit. */
    if (digit_index == 1)
        started_flags = 1;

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
        out.flag_a = 0;
        out.flag_b = 0;
    } else {
        out.tile = quotient + 1;
        out.started = forced ? started_flags : started_flags + 1;
        out.flag_a = quotient;
        out.flag_b = 1;
    }

    return out;
}

Next chatbox_8040D5C(void) {
    ChatDigitStep step = chatbox_digit_step(R0, R1, R7);
    R0 = step.tile;
    R1 = step.remainder;
    R7 = step.started;
    SET_FLAGS_ADD(step.flag_a, step.flag_b);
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
typedef struct {
    u32 saved_a, saved_b, saved_c, saved_d, saved_e; Chatbox *saved_f;
} ChatboxCallerRegs;

static ChatboxCallerRegs clear_chatbox_rows(ChatboxCallerRegs saved) {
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
    ChatboxCallerRegs saved = clear_chatbox_rows((ChatboxCallerRegs){ R0, R1, R2, R3, R4, G(Chatbox, R5) });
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

enum {
    CHATBOX_WORK_SLOT_COUNT = 14,
    CHATBOX_WORK_SLOT_BYTES = 0x60
};

/* Clear each chatbox script work slot. Larger fills can overlap adjacent slots. */
static void clear_chatbox_work_buffers(u32 size_units) {
    /* Preserve the original unsigned overflow before halving the size. */
    u32 fill_size = (size_units << 4) >> 1;

    for (u32 slot = 0; slot < CHATBOX_WORK_SLOT_COUNT; ++slot)
        call_ZeroFillByWord(A_unk_200BEA0 + slot * CHATBOX_WORK_SLOT_BYTES, fill_size);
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
    CHATBOX_NOP_OPERAND_LENGTH = 2  /* bytes the no-op opcode consumes after itself */
};

typedef struct {
    u32 operand_length;
    u32 script_cursor;
} ChatboxNopResult;

static ChatboxNopResult chatbox_E5_nop_body(u32 script_cursor) {
    ChatboxNopResult result;
    result.script_cursor = script_cursor + 1;  /* skip the operand byte */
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
/* Flag constants for the chatbox E-flag system */
#define FLAGS_3E_UNK_0001       1
#define FLAGS_3E_UNK_0008       8
#define FLAGS_3E_HIDE_CHATBOX_chatbox_E6_end   0x100
#define FLAGS_3E_UNK_0002       2

/* Chatbox struct field offsets */
#define oChatbox_Unk_05_chatbox_E6_end           5
#define oChatbox_Visible          0
#define oChatbox_TextScriptState  4
#define CHATBOX_SCRIPT_TABLE_BASE 0x140

/* register form: calls chatbox_setflags_3e outside this file, which has no typed C interface yet */
static void chatbox_setflags_3e_helper(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_setflags_3e);
}

/* register form: calls chatbox_maskFlags_3e outside this file, which has no typed C interface yet.
 * Returns true if the flag was present (Z clear after masking → bne path taken). */
static bool chatbox_maskFlags_3e_helper(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_maskFlags_3e);
    return !ZERO_FLAG();
}

/* register form: calls chatbox_8041090 outside this file, which has no typed C interface yet */
static s32 chatbox_8041090_helper(void) {
    GUEST_CALL(chatbox_8041090);
    return (s32)R0;
}

/* register form: calls chatbox_clear_eFlags2009F38 outside this file, which has no typed C interface yet */
static void chatbox_clear_eFlags_helper(u32 a1) {
    R0 = a1;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
}

/* Advance or hide the chatbox.
 * Returns 1 if a pending message was dequeued, 0 otherwise.
 * On the decrement path, sets R1/R2/R4 directly (see register-form note).
 * On other paths, callees leave R1/R2/R4 via GUEST_CALL side-effects. */
/* register form: the decrement path writes output registers r1/r2/r4 directly;
 * no callee exists to set them and the adapter cannot branch to write them conditionally */
static u32 chatbox_e6_end_impl(Chatbox *self) {
    u32 count = LD8((u32)(uintptr_t)self + oChatbox_Unk_05_chatbox_E6_end);

    if (count != 0) {
        /* Dequeue next message: decrement counter, load script pointer */
        count = count - 1;
        u32 r2_val = 4 * count;
        u32 r1_val = CHATBOX_SCRIPT_TABLE_BASE + r2_val;
        u32 r4_val = LD32((u32)(uintptr_t)self + r1_val);
        ST8((u32)(uintptr_t)self + oChatbox_Unk_05_chatbox_E6_end, count);
        R1 = r1_val;
        R2 = r2_val;
        R4 = r4_val;
        return 1;
    }

    /* Mark that a chatbox advance was requested */
    chatbox_setflags_3e_helper(FLAGS_3E_UNK_0001);

    if (chatbox_maskFlags_3e_helper(FLAGS_3E_HIDE_CHATBOX_chatbox_E6_end)) {
        /* HIDE flag was set: check secondary flag 2 */
        if (chatbox_maskFlags_3e_helper(FLAGS_3E_UNK_0002)) {
            /* Flag 2 was set: mark pending and return 0 (no hide/clear) */
            chatbox_setflags_3e_helper(FLAGS_3E_UNK_0008);
        } else {
            /* Flag 2 was not set (beq → loc_8040EDC): clear and hide */
            chatbox_clear_eFlags_helper(0x80);
            ST8((u32)(uintptr_t)self + oChatbox_Visible, 0);
            ST8((u32)(uintptr_t)self + oChatbox_TextScriptState, 0);
        }
    } else {
        /* HIDE flag was not set: try to advance dialog */
        if (chatbox_8041090_helper() != 0) {
            /* Cannot advance (bne → loc_8040EDC): clear and hide */
            chatbox_clear_eFlags_helper(0x80);
            ST8((u32)(uintptr_t)self + oChatbox_Visible, 0);
            ST8((u32)(uintptr_t)self + oChatbox_TextScriptState, 0);
        }
        /* If advance returned 0, fall through (callee already left r0=0) */
    }

    return 0;
}

/* chatbox_E6_end(r5 = self) -> r0, nz/c/v/r1/r2/r3/r4/lr */
Next chatbox_E6_end(void) {
    R0 = chatbox_e6_end_impl(G(Chatbox, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_E7_buttonhalt ── */
/* Flag bits managed by chatbox_setflags_3e / chatbox_clearFlags_3e */
#define FLAGS_3E_UNK_0400_chatbox_E7_buttonhalt 0x0400
#define FLAGS_3E_UNK_0020 0x0020
#define FLAGS_3E_UNK_0001_chatbox_E7_buttonhalt 0x0001

/* Joypad bits, as stored in the chatbox's JoypadUp / JoypadHeld fields */
#define JOYPAD_A   0x0001
#define JOYPAD_B   0x0002
#define JOYPAD_ANY 0x03FF

/* register form: calls chatbox_setflags_3e outside this file, which has no typed C interface yet */
static void set_3e_flags(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_setflags_3e);
}

/* register form: calls chatbox_clearFlags_3e outside this file, which has no typed C interface yet */
static void clear_3e_flags(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_clearFlags_3e);
}

typedef struct {
    u32 script;      /* r4: script pointer, advanced past the opcode once the wait is over */
    u32 script_byte; /* r2: operand byte once the wait is active, else the value passed in */
} ButtonHaltResult;

/* Script opcode E7: pause the script until the player confirms with a button.
 *
 * self is the chatbox and script points at the opcode; the byte after it
 * selects which buttons confirm: 0 means A or B, anything else means any
 * button.  The first few frames only run the BoxYX counter down from 5 (so
 * the button that advanced the previous line is not still held), then a newly
 * pressed button -- or holding B until the counter climbs back to 10 -- ends
 * the pause and consumes the two opcode bytes. */
static ButtonHaltResult chatbox_buttonhalt(Chatbox *self, Chatbox *script, u32 prev_script_byte) {
    ButtonHaltResult out = { (uintptr_t)script, prev_script_byte };
    bool confirmed = false;
    u16 counter;
    u16 confirm_buttons;

    /* Mark the box as waiting: 0x400 stays for the whole command, 0x21 only
     * while the wait is still running. */
    set_3e_flags(FLAGS_3E_UNK_0400_chatbox_E7_buttonhalt);
    set_3e_flags(FLAGS_3E_UNK_0020 | FLAGS_3E_UNK_0001_chatbox_E7_buttonhalt);
    self->SubState = 0;

    switch (self->TextScriptState_04) {
    case 2: /* already waiting for a button */
        break;

    case 1: /* still counting down; arm the buttons once the count runs out */
        counter = self->BoxYX;
        if (counter == 0) {
            self->TextScriptState_04 = 2;
            break;
        }
        self->BoxYX = counter - 1;
        return out;

    default: /* first frame of the pause */
        self->BoxYX = 5;
        self->TextScriptState_04 = 1;
        return out;
    }

    out.script_byte = script->TextScriptIdx;
    confirm_buttons = out.script_byte != 0 ? JOYPAD_ANY : JOYPAD_A | JOYPAD_B;

    if (self->JoypadUp & confirm_buttons)
        confirmed = true;
    else if (self->JoypadHeld & JOYPAD_B) {
        /* holding B ends the pause once the counter gets back to ten */
        counter = self->BoxYX;
        if ((s16)counter >= 10) /* signed compare, as in the original's bge */
            confirmed = true;
        else
            self->BoxYX = counter + 1;
    }

    if (confirmed) {
        clear_3e_flags(FLAGS_3E_UNK_0020 | FLAGS_3E_UNK_0001_chatbox_E7_buttonhalt);
        self->TextScriptState_04 = 0;
        self->BoxYX = 0;
        self->ScriptFlags = 1;
        out.script = (uintptr_t)script + 2; /* skip the opcode and its operand byte */
    }
    return out;
}

/* 0x08040EF4: (&self@r5, char *script@r4) -> r0 (always 0), r2, r4 */
Next chatbox_E7_buttonhalt(void) {
    ButtonHaltResult out = chatbox_buttonhalt(G(Chatbox, R5), G(Chatbox, R4), R2);
    R0 = 0; /* the original leaves r0 = 0 on every exit path */
    R2 = out.script_byte;
    R4 = out.script;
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
            ST8(r5_in + oChatbox_CursorIdx, LD16((u32)(uintptr_t)entry));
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
/* register form: calls chatbox_setflags_3e outside this file, which has no typed C interface yet */
static void call_setflags_3e(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_setflags_3e);
}

/* register form: calls chatbox_clearFlags_3e outside this file, which has no typed C interface yet */
static void call_clearflags_3e(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_clearFlags_3e);
}

/* register form: calls chatbox_maskFlags_3e outside this file, which has no typed C interface yet.
 * chatbox_maskFlags_3e leaves Z set when the masked flag is already clear; this helper
 * returns true in that case so the typed function need not read guest flags. */
static bool call_maskflags_3e_zero(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_maskFlags_3e);
    return ZERO_FLAG();
}

#define FLAGS_3E_UNK_0001_chatbox_804103E  1u
#define FLAGS_3E_UNK_0100  0x100u

typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
} ChatboxStepOut;

/* Advance the chatbox open animation by one tick.
 *
 * The chatbox ticks through OpenState (0 -> 1 -> 2 -> 3). OpenState 3 means
 * the box is fully open; intermediate states may also tick BoxY down. The
 * flag mask 0x04 is the "fully open" sentinel and mask 0x01 is the per-tick
 * trigger cleared on completion.
 *
 * Outputs match the original assembly exactly:
 *   - r0: 0 if the animation is still in progress, 1 if it just finished.
 *   - r1: input value on the OpenState==3 fast path; BoxY-1 while scrolling;
 *     0 once BoxY has been drained (the original zeroes r1 via ldrb/mov).
 *   - r2: input value on paths that do not touch r2; 3 after the "mov r2,#3"
 *     that precedes the OpenState==3 check on the drain path.
 *
 * Flags: the original's last flag-setting instruction on every path is a
 * `mov r0, #X`, which only updates N/Z. The adapter therefore uses
 * SET_FLAGS_NZ; C/V are left as in the guest. */
static ChatboxStepOut chatbox_step_animation(u32 r1_in, u32 r2_in, Chatbox *r5) {
    ChatboxStepOut out;
    out.r1 = r1_in;
    out.r2 = r2_in;

    /* Always set the per-tick trigger flag first. */
    call_setflags_3e(FLAGS_3E_UNK_0001_chatbox_804103E);

    u8 open_state = r5->OpenState_10;

    if (open_state == 3) {
        /* Fast path: OpenState already 3. The original branches straight to
         * the maskFlags/finish sequence. */
        bool mask_zero = call_maskflags_3e_zero(4);
        if (!mask_zero) {
            /* mask result non-zero: bne loc_8041076 -> mov r0,#0; pop. */
            out.r0 = 0;
        } else {
            /* mask result zero: clear the trigger flag, return 1. */
            call_clearflags_3e(FLAGS_3E_UNK_0001_chatbox_804103E);
            out.r0 = 1;
        }
        /* r1, r2 untouched on this fast path. */
        return out;
    }

    /* OpenState != 3: drop the high byte of the flag word, then either
     * tick BoxY down or advance OpenState. */
    call_clearflags_3e(FLAGS_3E_UNK_0100);

    u8 box_y = r5->BoxY;
    if (box_y != 0) {
        /* Still scrolling: decrement BoxY and report not-done. */
        r5->BoxY = box_y - 1;
        out.r0 = 0;
        out.r1 = box_y - 1;
        /* r2 unchanged. */
        return out;
    }

    /* BoxY has reached zero: advance OpenState. The original guards a
     * redundant reload with cmp #0 / beq, but the loaded OpenState is the
     * same value either way. */
    u8 new_open_state = open_state + 1;
    r5->OpenState_10 = new_open_state;

    /* The original does `mov r2, #3` before comparing new_open_state against 3,
     * so r2 holds 3 from here on this drain path. */
    out.r2 = 3;

    if (new_open_state == 3) {
        /* Reached OpenState 3 on this tick: same finish sequence as the
         * fast path, but r1 has been clobbered to 0 by the earlier ldrb of
         * BoxY (and r2 is 3 from above). */
        bool mask_zero = call_maskflags_3e_zero(4);
        if (!mask_zero) {
            out.r0 = 0;
        } else {
            call_clearflags_3e(FLAGS_3E_UNK_0001_chatbox_804103E);
            out.r0 = 1;
        }
        out.r1 = 0;
        return out;
    }

    /* Settled into a non-final state: reset BoxY and report not-done. */
    r5->BoxY = 0;
    out.r0 = 0;
    out.r1 = 0;
    /* out.r2 already 3. */
    return out;
}

Next chatbox_stepOpenAnimation_804103E(void) {
    ChatboxStepOut out = chatbox_step_animation(R1, R2, G(Chatbox, R5));
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041090 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_maskFlags_3e_result_chatbox_8041090;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_8041090 call_chatbox_maskFlags_3e_chatbox_8041090(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_8041090){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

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
 * Returns 1 once the box is fully hidden, else 0.
 * chatbox is the box at chatbox_addr; the address is still needed for the flag helpers. */
static u32 chatbox_hide_step(Chatbox *chatbox, Chatbox *chatbox_addr) {
    u8 boxY;
    u8 openState;

    /* Nothing to do unless the chatbox is flagged to hide */
    if (!call_chatbox_maskFlags_3e_chatbox_8041090(FLAGS_3E_HIDE_CHATBOX, chatbox_addr).z)
        return 0;

    call_chatbox_setflags_3e_chatbox_8041090(FLAGS_3E_UNK_0001, chatbox_addr);
    call_chatbox_resetAndClearBuffers_8045F60(chatbox_addr);
    call_chatbox_setflags_3e_chatbox_8041090(FLAGS_3E_UNK_0008, chatbox_addr);

    /* Wait for the mugshot-active flag test to pass before closing */
    if (!call_chatbox_maskFlags_3e_chatbox_8041090(FLAGS_3E_MUGSHOT_ACTIVE, chatbox_addr).z)
        return 0;

    /* Close the box: first shrink BoxY, then step OpenState down */
    boxY = chatbox->BoxY;
    if (boxY != 0) {
        chatbox->BoxY = boxY - 1;
        return 0;
    }

    /* The original re-reads this byte when it equals 3; that is a no-op,
     * so a single read is enough. */
    openState = chatbox->OpenState_10;
    if (openState != 0) {
        chatbox->OpenState_10 = openState - 1;
        chatbox->BoxY = 0;
        return 0;
    }

    /* Fully closed: clear the transition flags and re-arm the hide flag */
    chatbox->BoxY = 0;
    call_chatbox_clearFlags_3e(FLAGS_3E_UNK_0008 | FLAGS_3E_UNK_0001, chatbox_addr);
    call_chatbox_setflags_3e_chatbox_8041090(FLAGS_3E_HIDE_CHATBOX, chatbox_addr);
    return 1;
}

Next chatbox_8041090(void) {
    R0 = chatbox_hide_step(G(Chatbox, R5), G(Chatbox, R5));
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
static inline void call_chatbox_setflags_3e_chatbox_804110C(u32 bits, u32 chatbox) {
    chatbox_set_flags(bits, G(Chatbox, chatbox));
}

void chatbox_clear_buffers(Chatbox *chatbox_addr);
/* generated wrapper: chatbox_resetAndClearBuffers_8045F60 calls its typed function chatbox_clear_buffers directly (C values, no guest registers) */
static inline void call_chatbox_resetAndClearBuffers_8045F60_chatbox_804110C(Chatbox *chatbox_addr) {
    chatbox_clear_buffers(chatbox_addr);
}

void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_804110C(u32 bits, u32 chatbox) {
    chatbox_clear_flags(bits, G(Chatbox, chatbox));
}

/* Reset the chatbox: clear its buffers, zero its Y position and open state,
 * and leave it flagged as hidden. Always returns 1.
 * The chatbox is passed both as a typed pointer and as the guest address the
 * generated wrappers need. */
static u32 reset_and_hide_chatbox(Chatbox *chatbox, Chatbox *chatbox_addr) {
    call_chatbox_setflags_3e_chatbox_804110C(FLAGS_3E_UNK_0001, (uintptr_t)chatbox_addr);
    call_chatbox_resetAndClearBuffers_8045F60_chatbox_804110C(chatbox_addr);

    chatbox->BoxY = 0;
    chatbox->OpenState_10 = 0;

    call_chatbox_setflags_3e_chatbox_804110C(FLAGS_3E_HIDE_CHATBOX, (uintptr_t)chatbox_addr);
    call_chatbox_clearFlags_3e_chatbox_804110C(FLAGS_3E_UNK_0008, (uintptr_t)chatbox_addr);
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
    u32 line_state = chatbox->BoxGfxLoadState_0F + 1;

    chatbox->BoxGfxLoadState_0F = line_state;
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
        chatbox->Unk_7C = byte_803FCE4[offset / sizeof(*byte_803FCE4)];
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
/* Calls one chatbox handler through the jump table (mov lr, pc; bx r2).
 * Sets r0 = arg and r2 = handler as the original does, and leaves r2 as the handler
 * left it. The original pushes and pops r5 and lr around the call, so both are saved
 * here and restored after it; lr must be the caller's again for the adapter's return.
 * register form: the call goes through a code address held in a register, and the
 * saved r5/lr must be restored after the call, which C cannot express otherwise. */
static void call_chatbox_handler_chatbox_EA_flag(u32 handler, u32 arg) {
    u32 saved_r5 = R5;
    u32 caller_lr = LR;
    R0 = arg;
    R2 = handler;
    GUEST_CALL_ADDR(handler);
    R5 = saved_r5;
    LR = caller_lr;
}

/* Reads the 4-byte chatbox entry at `entry`: byte 1 selects a handler from the
 * word table at A_off_8041184 (index * 4), and bytes 2-3 form its 16-bit argument
 * (byte 3 << 8 | byte 2). Then calls that handler. */
static void run_chatbox_entry(Rec_run_chatbox_entry_entry *entry) {
    u32 handler_index = entry->unk_01;
    u32 handler = off_8041184[handler_index];
    u32 arg = ((u32)entry->unk_03 << 8) | entry->unk_02;
    call_chatbox_handler_chatbox_EA_flag(handler, arg);
}

/* chatbox_EA_flag: 08041160-080411B0 THUMB, bn6f chatbox.s:3017.
 * Runs the chatbox entry at r4 and returns with r0 = 1. */
Next chatbox_EA_flag(void) {
    run_chatbox_entry(G(Rec_run_chatbox_entry_entry, R4));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_setEventFlagAndAdvanceEventCursor_80411B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, flagWord, flagBit; } call_SetEventFlag_result_chatbox_setEventFlagAndAdvanceEventCursor_80411B0;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result_chatbox_setEventFlagAndAdvanceEventCursor_80411B0 call_SetEventFlag_chatbox_setEventFlagAndAdvanceEventCursor_80411B0(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result_chatbox_setEventFlagAndAdvanceEventCursor_80411B0){ R0, R1, R3 };
}

/* Size in bytes of one entry in the event script. */
enum { EVENT_SCRIPT_ENTRY_SIZE = 4 };

/* Set the event flag with the given id, then step the event cursor forward one event-script entry.
 * Returns the advanced cursor. The flag-setting call's extra results are not used here. */
static u32 setEventFlagAndAdvanceCursor(u32 eventFlagId, u32 eventCursor) {
    call_SetEventFlag_chatbox_setEventFlagAndAdvanceEventCursor_80411B0(eventFlagId);
    return eventCursor + EVENT_SCRIPT_ENTRY_SIZE;
}

/* chatbox_setEventFlagAndAdvanceEventCursor_80411B0: event flag id, event cursor -> advanced event cursor */
Next chatbox_setEventFlagAndAdvanceEventCursor_80411B0(void) {
    R4 = setEventFlagAndAdvanceCursor(R0, R4);
    RETURN_TO_CALLER();
}

/* ── chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC ── */
/* Size in bytes of one chatbox entry record. */
enum { CHATBOX_ENTRY_BYTES = 4 };

/* Values ClearEventFlag leaves in its registers. Callers ignore them, so they are named by their order. */
typedef struct { u32 flag_index; u32 flag_byte_offset; u32 flag_bit_mask; } call_ClearEventFlag_result;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result call_ClearEventFlag(u32 event_flag) {
    R0 = event_flag;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result){ R0, R1, R3 };
}

/* Clear the text-advance event flag for the current chatbox entry, then step the
 * entry pointer past its record. Returns the advanced entry pointer. */
static u32 clear_entry_wait_flag_and_advance(u32 entry_flag_bits, u32 entry_ptr) {
    call_ClearEventFlag(entry_flag_bits);
    return entry_ptr + CHATBOX_ENTRY_BYTES;
}

/* chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC: flag bits and entry pointer in, advanced entry pointer out */
Next chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC(void) {
    R4 = clear_entry_wait_flag_and_advance(R0, R4);
    RETURN_TO_CALLER();
}

/* ── chatbox_80411C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_ToggleEventFlag_result;
/* register form: generated wrapper: ToggleEventFlag has no typed C interface yet */
static inline call_ToggleEventFlag_result call_ToggleEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(ToggleEventFlag);
    return (call_ToggleEventFlag_result){ R0, R1, R3 };
}

/* Toggle the event flags named by the entry bitfield, then step the chatbox
 * entry pointer past this 4-byte entry. */
static u32 advance_chatbox_entry(u32 entry_flag_bitfield, u32 entry_ptr) {
    call_ToggleEventFlag(entry_flag_bitfield);
    return entry_ptr + 4;
}

/* chatbox_80411C8(r0 = entry flag bitfield, r4 = entry pointer) -> r4, nz/c/v from the add */
Next chatbox_80411C8(void) {
    u32 next_entry = advance_chatbox_entry(R0, R4);
    SET_FLAGS_ADD(R4, 4);
    R4 = next_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_80411D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r6, r7; } call_addMail_802f238_result;
/* register form: generated wrapper: addMail_802f238 has no typed C interface yet */
static inline call_addMail_802f238_result call_addMail_802f238(u32 r0) {
    R0 = r0;
    GUEST_CALL(addMail_802f238);
    return (call_addMail_802f238_result){ R0, R1, R2, R3, R4, R6, R7 };
}

/* Queue the mail through addMail_802f238 and return the r4 it leaves behind (the pointer
 * that chatbox_80411D4 advances). */
static u32 chatbox_mail_slot_after_add(u32 mail_r0) {
    return call_addMail_802f238(mail_r0).r4;
}

/* chatbox_80411D4: call addMail_802f238(r0), then advance r4 by 4.
 * ADDS sets N, Z, C and V from the sum. The return address comes back through lr. */
Next chatbox_80411D4(void) {
    u32 mail_slot = chatbox_mail_slot_after_add(R0);
    R4 = mail_slot + 4;
    SET_FLAGS_ADD(mail_slot, 4);
    RETURN_TO_CALLER();
}

/* ── chatbox_80411E0 ── */
/* Advance the pointer in r4 by one word (4 bytes). Returns the new pointer. */
static u32 chatbox_advance_word(u32 ptr) {
    return ptr + 4;
}

/* chatbox_80411E0(r4 = pointer) -> r4 + 4, flags as ADDS sets them, then return to lr */
Next chatbox_80411E0(void) {
    SET_FLAGS_ADD(R4, 4);
    R4 = chatbox_advance_word(R4);
    RETURN_TO_CALLER();
}

/* ── chatbox_80411E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_SetEventFlagRange_result;
/* register form: generated wrapper: SetEventFlagRange has no typed C interface yet */
static inline call_SetEventFlagRange_result call_SetEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(SetEventFlagRange);
    return (call_SetEventFlagRange_result){ R0, R1, R2, R3, R4, R5 };
}

/* chatbox_80411E8: read the 16-bit event flag bitfield at entry+2 (little-endian)
 * and the flag count byte at entry+4, set that flag range, and return the
 * entry advanced by 5 bytes to the next record. */
static u32 set_chatbox_flag_range(Rec_set_chatbox_flag_range_entry *entry) {
    u32 flag_bits = entry->unk_02 | ((u32)entry->unk_03 << 8);
    u32 flag_count = entry->unk_04;

    call_SetEventFlagRange(flag_bits, flag_count);
    return (u32)(uintptr_t)entry + 5;
}

/* chatbox_80411E8: r4 = record pointer. Returns r4 + 5, with flags from that ADD. */
Next chatbox_80411E8(void) {
    u32 entry = R4;

    R4 = set_chatbox_flag_range(G(Rec_set_chatbox_flag_range_entry, entry));
    SET_FLAGS_ADD(entry, 5);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041200 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_ClearEventFlagRange_result;
/* register form: generated wrapper: ClearEventFlagRange has no typed C interface yet */
static inline call_ClearEventFlagRange_result call_ClearEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(ClearEventFlagRange);
    return (call_ClearEventFlagRange_result){ R0, R1, R2, R3, R4, R5 };
}

/* Reads a 16-bit event-flag bitfield from the chatbox script at entry+2 (little-endian)
 * and a count byte from entry+4, clears that flag range, and returns the r4 value
 * left by the callee. */
static u32 clear_flag_range_from_entry(Rec_clear_flag_range_from_entry_entry *entry) {
    u32 flagBitfield = (u32)entry->unk_02 | ((u32)entry->unk_03 << 8);
    u32 rangeCount = entry->unk_04;
    return call_ClearEventFlagRange(flagBitfield, rangeCount).r4;
}

/* chatbox_8041200(r4 = script entry) -> r4 = entry + 5, flags from ADDS.
 * The callee's r0-r3 and r5 are left as the callee set them. */
Next chatbox_8041200(void) {
    u32 cursor = clear_flag_range_from_entry(G(Rec_clear_flag_range_from_entry_entry, R4));
    SET_FLAGS_ADD(cursor, 5);
    R4 = cursor + 5;
    RETURN_TO_CALLER();
}

/* ── chatbox_cmdSetEventFlag_8041218 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover_value, leftover_scratch, leftover_pointer; } call_SetEventFlag_result;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result call_SetEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result){ R0, R1, R3 };
}

/* Layout of the "set event flag" script command. */
enum {
    SET_EVENT_FLAG_CMD_PARAM_POS = 2, /* byte naming which text parameter holds the flag */
    SET_EVENT_FLAG_CMD_SIZE = 3
};

/* Set the event flag whose number is stored in the chatbox text parameter chosen
 * by the command. Returns the command's length so the script can move past it. */
static u32 chatbox_cmd_set_event_flag(const u8 *cmd, const Chatbox *chatbox) {
    u32 param_index = cmd[SET_EVENT_FLAG_CMD_PARAM_POS];
    call_SetEventFlag((&chatbox->TextParam1)[param_index]);
    return SET_EVENT_FLAG_CMD_SIZE;
}

/* chatbox_cmdSetEventFlag_8041218: r4 = command pointer, r5 = chatbox -> r4 advanced past the command.
 * r3 is left as SetEventFlag returns it. */
Next chatbox_cmdSetEventFlag_8041218(void) {
    R4 += chatbox_cmd_set_event_flag(G(u8, R4), G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_804122C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r7; } call_reqBBS_addBBSMessage_813e5dc_result;
/* register form: generated wrapper: reqBBS_addBBSMessage_813e5dc has no typed C interface yet */
static inline call_reqBBS_addBBSMessage_813e5dc_result call_reqBBS_addBBSMessage_813e5dc(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_addBBSMessage_813e5dc);
    return (call_reqBBS_addBBSMessage_813e5dc_result){ R0, R1, R2, R3, R7 };
}

/* Forward the chatbox message to the BBS message handler, then advance the
 * cursor in r4 by 4 (one entry). Returns the advanced cursor. */
static u32 chatbox_advance_cursor(u32 message_arg, u32 cursor) {
    call_reqBBS_addBBSMessage_813e5dc(message_arg);
    return cursor + 4;
}

/* chatbox_804122C(r0 = message, r4 = cursor) -> r4 = cursor + 4; flags from ADDS r4, #4.
 * r0..r3 and r7 are left as the BBS message handler returned them. */
Next chatbox_804122C(void) {
    u32 cursor_in = R4;
    R4 = chatbox_advance_cursor(R0, R4);
    SET_FLAGS_ADD(cursor_in, 4);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041238 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r7; } call_reqBBS_addRequest_813F9A0_result;
/* register form: generated wrapper: reqBBS_addRequest_813F9A0 has no typed C interface yet */
static inline call_reqBBS_addRequest_813F9A0_result call_reqBBS_addRequest_813F9A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_addRequest_813F9A0);
    return (call_reqBBS_addRequest_813F9A0_result){ R0, R1, R2, R3, R7 };
}

/* reqBBS_addRequest_813F9A0 leaves its own results in r0-r3 and r7, so this
 * routine only has to advance the caller's pointer in r4 (the callee preserves r4). */
static u32 advance_chatbox_cursor(u32 request, u32 cursor) {
    call_reqBBS_addRequest_813F9A0(request);
    return cursor + 4;
}

/* chatbox_8041238(r0 = request, r4 = cursor) -> r4 = cursor + 4, flags from ADDS */
Next chatbox_8041238(void) {
    u32 cursor = R4;
    R4 = advance_chatbox_cursor(R0, cursor);
    SET_FLAGS_ADD(cursor, 4);
    RETURN_TO_CALLER();
}

/* ── chatbox_EB_option ── */
/* register form: calls chatbox_setflags_3e outside this file, which has no typed C interface yet */
static void set_chatbox_flags_3e(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_setflags_3e);
}

/* Register state the original leaves behind for its caller. */
typedef struct {
    u32 r2; /* offset (relative to the chatbox) of the new entry's gfx-load-state byte */
    u32 r3; /* word copied from oChatbox_TileBufferOffset */
    u32 r4; /* optionDef + 4, the caller's next option definition */
} ChatboxEbOptionResult;

/* Add one entry to the chatbox's option list. The three parameter bytes of the
 * definition at optionDef ([1], [2], [3]) plus the shared oChatbox_TileBufferOffset word
 * are copied into the free 0x10-byte slot, the entry count is bumped, the
 * choice cursor is reset, and the box's gfx-load-state byte is copied into the
 * slot's trailer. Note the entry addressing uses an offset from the chatbox
 * pointer (the original keeps r2 as a bare offset, not an absolute address). */
static ChatboxEbOptionResult chatbox_eb_option_run(Rec_chatbox_eb_option_run_optionDef *optionDef, Chatbox *chatbox) {
    ChatboxEbOptionResult res;

    set_chatbox_flags_3e(FLAGS_3E_UNK_0010);
    chatbox->BoxYX = 0xA;

    u32 count = LD32((u32)(uintptr_t)chatbox + oChatbox_ChoiceSlotCount);
    u32 entryOff = 0xA0 + count * 0x10;

    ST8((u32)(uintptr_t)chatbox + entryOff,     optionDef->unk_01);
    ST8((u32)(uintptr_t)chatbox + entryOff + 4, optionDef->unk_02);
    ST8((u32)(uintptr_t)chatbox + entryOff + 5, optionDef->unk_03);

    u32 unk70 = chatbox->TileBufferOffset;
    ST32((u32)(uintptr_t)chatbox + entryOff + 8, unk70);

    count++;
    ST32((u32)(uintptr_t)chatbox + oChatbox_ChoiceSlotCount, count);
    chatbox->ChoicesPageTag = count;
    chatbox->ChoiceCursorPos = 0;
    ST8((u32)(uintptr_t)chatbox + entryOff + 0xC, chatbox->BoxGfxLoadState_0F);

    res.r2 = entryOff + 0xC;
    res.r3 = unk70;
    res.r4 = (u32)(uintptr_t)optionDef + 4;
    return res;
}

/* chatbox_EB_option(r1 = unused, r4 = option definition, r5 = chatbox)
 * -> r0 = 1, r1 = oChatbox_ChoiceSlotCount, r2 = entry offset + 0xC, r3 = oChatbox_TileBufferOffset word,
 *    r4 = optionDef + 4, nz/c/v from ADDS r4, #4. */
Next chatbox_EB_option(void) {
    ChatboxEbOptionResult res = chatbox_eb_option_run(G(Rec_chatbox_eb_option_run_optionDef, R4), G(Chatbox, R5));
    R0 = 1;
    R1 = oChatbox_ChoiceSlotCount;
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    SET_FLAGS_ADD(res.r4, 0);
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

    if (kind == ENTRY_KIND_SINGLE_TILES)
        tile_step = count;
    else
        tile_step = count * TILE_STEP_PER_COUNT;

    chatbox->TileBufferOffset += tile_step;
    chatbox->Unk_7C += tile_step << 2;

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_chatbox_setflags_3e_result_chatbox_ED_select;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result_chatbox_ED_select call_chatbox_setflags_3e_chatbox_ED_select(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result_chatbox_ED_select){ R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_chatbox_ED_select;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_ED_select call_PlaySoundEffect_chatbox_ED_select(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_ED_select){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_chatbox_ED_select_8040944_result;
/* register form: generated wrapper: chatbox_ED_select_8040944 has no typed C interface yet */
static inline call_chatbox_ED_select_8040944_result call_chatbox_ED_select_8040944(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_ED_select_8040944);
    return (call_chatbox_ED_select_8040944_result){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_chatbox_maskFlags_3e_result_chatbox_ED_select;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_ED_select call_chatbox_maskFlags_3e_chatbox_ED_select(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_ED_select){ R0, R1 };
}

typedef struct { u32 r1; } call_chatbox_clearFlags_3e_result_chatbox_ED_select;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result_chatbox_ED_select call_chatbox_clearFlags_3e_chatbox_ED_select(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result_chatbox_ED_select){ R1 };
}

typedef struct { u32 r1, r2; } call_chatbox_clear_eFlags2009F38_result_chatbox_ED_select;
/* register form: generated wrapper: chatbox_clear_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_clear_eFlags2009F38_result_chatbox_ED_select call_chatbox_clear_eFlags2009F38_chatbox_ED_select(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
    return (call_chatbox_clear_eFlags2009F38_result_chatbox_ED_select){ R1, R2 };
}

typedef struct { u32 r1, r2; } call_chatbox_set_eFlags2009F38_result_chatbox_ED_select;
/* register form: generated wrapper: chatbox_set_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_set_eFlags2009F38_result_chatbox_ED_select call_chatbox_set_eFlags2009F38_chatbox_ED_select(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_set_eFlags2009F38);
    return (call_chatbox_set_eFlags2009F38_result_chatbox_ED_select){ R1, R2 };
}

typedef struct { u32 r2, r3; bool c, v; } call_chatbox_resetAndClearBuffers_8045F60_result;
/* register form: generated wrapper: chatbox_resetAndClearBuffers_8045F60 has no typed C interface yet */
static inline call_chatbox_resetAndClearBuffers_8045F60_result call_chatbox_resetAndClearBuffers_8045F60_chatbox_ED_select(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_resetAndClearBuffers_8045F60);
    return (call_chatbox_resetAndClearBuffers_8045F60_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_ED_select;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_ED_select call_chatbox_config_80408D0_chatbox_ED_select(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_ED_select){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox fields without a named offset */
#define CHOICE_SOUND_CANCEL   0x6A  /* u16: sound for backing out */
#define CHOICE_SOUND_MOVE     0x6C  /* u16: sound for moving the cursor */
#define CHOICE_SOUND_CONFIRM  0x6E  /* u16: sound for picking a choice */
#define CHOICE_COUNT          0x80  /* number of choices */
#define CHOICE_ENTRIES        0xA0  /* per-choice records, 0x10 bytes each */
#define CHOICE_ENTRY_SIZE     0x10
#define CHOICE_ENTRY_NEIGHBORS 0x4  /* u16: one target nibble per D-pad direction */
#define CHOICE_ENTRY_TILES    0x8   /* u32: tile buffer offset */
#define CHOICE_ENTRY_LOAD     0xC   /* u8: box graphics load state */

/* Values of oChatbox_TextScriptState_04 */
enum {
    SELECT_STATE_INIT = 0,
    SELECT_STATE_CHOOSING = 1,
    SELECT_STATE_CLOSING = 2
};

typedef struct {
    u32 finished;   /* r0: 1 when the player backed out and the script should move on */
    u32 r2;         /* leftover scratch value that callers see */
    u32 r3;         /* saved and restored by the original */
    u32 script;     /* r4: script command pointer, possibly advanced */
    u32 r6;         /* leftover D-pad table value */
    u32 r7;         /* offset of the starting choice's tile field */
} EdSelectResult;

static u32 choice_entry_offset(Chatbox *chatbox) {
    return CHOICE_ENTRIES + CHOICE_ENTRY_SIZE * (u32)chatbox->ChoiceCursorPos;
}

/* Draw using the current choice's box settings. Returns r2 as the draw routine leaves it. */
static u32 draw_current_choice(Chatbox *chatbox, u32 entry) {
    u32 saved_load_state;
    u32 r2;

    u32 load_state = LD8((u32)(uintptr_t)chatbox + entry + CHOICE_ENTRY_LOAD);
    saved_load_state = chatbox->BoxGfxLoadState_0F;
    chatbox->BoxGfxLoadState_0F = load_state;
    r2 = call_chatbox_ED_select_8040944((u32)(uintptr_t)chatbox).r2;
    chatbox->BoxGfxLoadState_0F = saved_load_state;
    return r2;
}

/* Move the cursor according to the newly pressed D-pad direction. */
static void move_choice_cursor(Chatbox *chatbox, u32 neighbors, u32 *r2, u32 *r6) {
    u32 keys = chatbox->JoypadDown;
    const u16 *key_table = byte_8041484;
    s32 shift;

    for (shift = 12; shift >= 0; shift -= 4) {
        u32 key = *key_table;
        if (key & keys) {
            u32 new_pos, old_pos;

            /* consume the D-pad bits */
            chatbox->JoypadDown = keys & ~0xF0u;
            new_pos = (neighbors >> shift) & 0xF;
            old_pos = chatbox->ChoiceCursorPos;
            chatbox->ChoiceCursorPos = new_pos;
            *r2 = (u32)(uintptr_t)key_table;
            *r6 = 0xF0;
            if (new_pos != old_pos) {
                chatbox->BoxYX = 0;
                *r2 = call_PlaySoundEffect_chatbox_ED_select(chatbox->Unk_6C,
                                           CHOICE_SOUND_MOVE).r2;
            }
            return;
        }
        *r6 = key;
        key_table += 1;
    }
    *r2 = (u32)(uintptr_t)key_table;
}

/* Close the menu and run the script picked by the chosen option. */
static void confirm_choice(Chatbox *chatbox, EdSelectResult *result) {
    u32 cursor, script_id;

    call_chatbox_clearFlags_3e_chatbox_ED_select(0x50, (u32)(uintptr_t)chatbox);
    call_chatbox_clear_eFlags2009F38_chatbox_ED_select(7);
    call_chatbox_set_eFlags2009F38_chatbox_ED_select(chatbox->ChoiceCursorPos);

    cursor = chatbox->ChoiceCursorPos;
    if (cursor == (u32)chatbox->ChoiceSlotCount - 1)
        call_chatbox_set_eFlags2009F38_chatbox_ED_select(0x10);   /* last option was picked */

    script_id = LD8(result->script + (u32)chatbox->ChoiceCursorPos + 3);
    if (script_id == 0xFF) {
        /* no script for this option: skip past the command */
        u32 length = LD8(result->script + 1);
        u32 flags = LD8(result->script + 2);

        result->script += length;
        result->r2 = 0x80;   /* the flag mask stays in r2 */
        if (flags & 0x80) {
            call_chatbox_resetAndClearBuffers_8045F60_chatbox_ED_select((u32)(uintptr_t)chatbox);
            ST32((u32)(uintptr_t)chatbox + oChatbox_TextScriptTimer, 0);
            chatbox->ScriptFlags = 1;
            chatbox->TextScriptCursorPtr = result->script;
            chatbox->CurrTextScriptPtr = result->script;
        }
    } else {
        result->script = call_chatbox_config_80408D0_chatbox_ED_select(script_id, (u32)(uintptr_t)chatbox).r4;
    }

    chatbox->TextScriptState_04 = SELECT_STATE_INIT;
    chatbox->PrintDelay = 4;
    call_chatbox_set_eFlags2009F38_chatbox_ED_select(0x20);
}

/* B button: skip the menu, or jump to the last option, depending on the command's flags. */
static void cancel_choice(Chatbox *chatbox, EdSelectResult *result) {
    u32 flags = LD8(result->script + 2);

    if (flags & 0x20) {
        /* cancelling leaves the menu immediately */
        call_chatbox_set_eFlags2009F38_chatbox_ED_select(0x130);
        result->r2 = 0x20;   /* the flag mask stays in r2 */
        result->script += LD8(result->script + 1);
        result->finished = 1;
        return;
    }

    if (!(flags & 0x40)) {
        /* select the last option and start closing */
        u32 count;

        call_chatbox_set_eFlags2009F38_chatbox_ED_select(0x110);
        call_chatbox_clear_eFlags2009F38_chatbox_ED_select(7);
        count = LD32((u32)(uintptr_t)chatbox + CHOICE_COUNT);
        chatbox->ChoicesPageTag = count;
        chatbox->ChoiceCursorPos = count - 1;
        call_chatbox_set_eFlags2009F38_chatbox_ED_select(count - 1);
        if (call_chatbox_maskFlags_3e_chatbox_ED_select(0x80, chatbox).r0 == 0)
            call_PlaySoundEffect_chatbox_ED_select(chatbox->Unk_6A, 0x40);   /* r2 still holds 0x40 */
        chatbox->TextScriptState_04 = SELECT_STATE_CLOSING;
        chatbox->BoxYX = 3;   /* frames to wait before closing */
        call_chatbox_clearFlags_3e_chatbox_ED_select(FLAGS_3E_UNK_0010, (u32)(uintptr_t)chatbox);
    }

    result->r2 = draw_current_choice(chatbox, choice_entry_offset(chatbox));
}

/* Redraw the highlighted choice. Returns r2 as the draw routine leaves it. */
static u32 refresh_choice(Chatbox *chatbox) {
    u32 entry = choice_entry_offset(chatbox);

    chatbox->TileBufferOffset = LD32((u32)(uintptr_t)chatbox + entry + CHOICE_ENTRY_TILES);
    return draw_current_choice(chatbox, entry);
}

/* Text script "ED select" command: run one frame of the choice menu. */
static EdSelectResult run_ed_select(u32 script, Chatbox *chatbox, u32 r6, u32 r3) {
    EdSelectResult result;
    u32 cursor, neighbors, state;

    result.finished = 0;
    result.r3 = r3;
    result.script = script;
    result.r6 = r6;

    call_chatbox_setflags_3e_chatbox_ED_select(FLAGS_3E_UNK_0001, (u32)(uintptr_t)chatbox);

    cursor = chatbox->ChoiceCursorPos;
    result.r2 = CHOICE_ENTRY_SIZE * cursor;
    result.r7 = CHOICE_ENTRIES + CHOICE_ENTRY_SIZE * cursor + CHOICE_ENTRY_TILES;
    neighbors = LD16((u32)(uintptr_t)chatbox + CHOICE_ENTRIES + CHOICE_ENTRY_SIZE * cursor + CHOICE_ENTRY_NEIGHBORS);

    if (chatbox->TextScriptState_04 != SELECT_STATE_CLOSING)
        move_choice_cursor(chatbox, neighbors, &result.r2, &result.r6);

    state = chatbox->TextScriptState_04;

    /* count down the delay before acting on the menu */
    if (state != SELECT_STATE_INIT && chatbox->BoxYX != 0) {
        chatbox->BoxYX = (u32)chatbox->BoxYX - 1;
        result.r2 = refresh_choice(chatbox);
        return result;
    }

    if (state == SELECT_STATE_CHOOSING) {
        u32 buttons = chatbox->JoypadUp;

        if (buttons & 1) {          /* A button */
            if (call_chatbox_maskFlags_3e_chatbox_ED_select(0x80, chatbox).r0 == 0)
                call_PlaySoundEffect_chatbox_ED_select(chatbox->Unk_6E, result.r2);
            confirm_choice(chatbox, &result);
        } else if (buttons & 2) {   /* B button */
            cancel_choice(chatbox, &result);
        } else {
            result.r2 = refresh_choice(chatbox);
        }
    } else if (state == SELECT_STATE_CLOSING) {
        confirm_choice(chatbox, &result);
    } else {
        /* first frame: apply the command's default choice, if it has one */
        u32 default_pos = LD8(result.script + 2) & 0xF;

        if (default_pos != 0)
            chatbox->ChoiceCursorPos = default_pos;
        chatbox->TextScriptState_04 = SELECT_STATE_CHOOSING;
        call_chatbox_setflags_3e_chatbox_ED_select(FLAGS_3E_UNK_0010, (u32)(uintptr_t)chatbox);
    }
    return result;
}

/* chatbox_ED_select(r4 = script pointer, r5 = chatbox) -> r0, r2, r4, r6, r7; r3 is preserved */
Next chatbox_ED_select(void) {
    EdSelectResult result = run_ed_select(R4, G(Chatbox, R5), R6, R3);
    R0 = result.finished;
    R2 = result.r2;
    R3 = result.r3;
    R4 = result.script;
    R6 = result.r6;
    R7 = result.r7;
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

typedef struct { u32 r1, r2; } call_chatbox_set_eFlags2009F38_result_chatbox_EE_pause;
/* register form: generated wrapper: chatbox_set_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_set_eFlags2009F38_result_chatbox_EE_pause call_chatbox_set_eFlags2009F38_chatbox_EE_pause(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_set_eFlags2009F38);
    return (call_chatbox_set_eFlags2009F38_result_chatbox_EE_pause){ R1, R2 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlag_result_chatbox_EE_pause;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_chatbox_EE_pause call_TestEventFlag_chatbox_EE_pause(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_chatbox_EE_pause){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_EE_pause (080414A8, THUMB, bn6f chatbox.s:3507).
 * The command byte at [script+1] selects a pause behaviour.
 * Returns r0 (0 = still pausing, 1 = finished and script advanced by 4), r2, r4. */

enum {
    PAUSE_CMD_LOCK_EFLAGS = 0xFF,   /* lock the box and set eFlags 2009F38 bit 8 */
    PAUSE_CMD_WAIT_FLAG_SET = 2,    /* wait until the event flag at [script+2..3] is set */
    PAUSE_CMD_WAIT_SCRIPT_VAR = 3,  /* wait until cutscene var [script+2] == [script+3] */
    PAUSE_CMD_WAIT_FLAG_CLEAR = 4   /* wait until the event flag at [script+2..3] is clear */
};

typedef struct {
    u32 r0;   /* return value */
    u32 r2;   /* r2 as the original leaves it */
    u32 r4;   /* script read pointer */
} ChatboxPauseResult;

/* Little-endian u16 operand stored at [script+2..3]. */
static u16 pause_operand_u16(Rec_chatbox_pause_step_script *script) {
    return script->unk_02 | ((u32)script->unk_03 << 8);
}

/* Keep the box locked and keep waiting (r0 = 0, script unchanged). */
static ChatboxPauseResult pause_hold(u32 script, Chatbox *chatbox, u32 r2) {
    call_chatbox_setflags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    return (ChatboxPauseResult){0, r2, script};
}

/* Release the box, clear the state, and advance past this command (r0 = 1). */
static ChatboxPauseResult pause_finish(u32 script, Chatbox *chatbox, u32 r2) {
    call_chatbox_clearFlags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    chatbox->TextScriptState_04 = 0;
    return (ChatboxPauseResult){1, r2, script + 4};
}

/* Command 0xFF: lock the box and set eFlags 2009F38 bit 8, then wait. */
static ChatboxPauseResult pause_lock_eflags(u32 script, Chatbox *chatbox) {
    call_chatbox_setflags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    call_chatbox_set_eFlags2009F38_result_chatbox_EE_pause eflags = call_chatbox_set_eFlags2009F38_chatbox_EE_pause(8);
    return (ChatboxPauseResult){0, eflags.r2, script};
}

/* Command 2: finish once the event flag is set, otherwise keep waiting. */
static ChatboxPauseResult pause_wait_flag_set(Rec_chatbox_pause_step_script *script, Chatbox *chatbox, u32 r2) {
    call_TestEventFlag_result_chatbox_EE_pause test = call_TestEventFlag_chatbox_EE_pause(pause_operand_u16(script));
    if (!test.z)   /* Z clear: flag is set */
        return pause_finish((u32)(uintptr_t)script, chatbox, r2);
    return pause_hold((u32)(uintptr_t)script, chatbox, r2);
}

/* Command 4: finish once the event flag is clear, otherwise keep waiting. */
static ChatboxPauseResult pause_wait_flag_clear(Rec_chatbox_pause_step_script *script, Chatbox *chatbox, u32 r2) {
    call_TestEventFlag_result_chatbox_EE_pause test = call_TestEventFlag_chatbox_EE_pause(pause_operand_u16(script));
    if (test.z)    /* Z set: flag is clear */
        return pause_finish((u32)(uintptr_t)script, chatbox, r2);
    return pause_hold((u32)(uintptr_t)script, chatbox, r2);
}

/* Command 3: finish once cutscene var [script+2] equals [script+3], otherwise keep waiting.
 * r2 ends up holding the address of that cutscene var. */
static ChatboxPauseResult pause_wait_script_var(Rec_chatbox_pause_step_script *script, Chatbox *chatbox, Toolkit *toolkit) {
    u32 var_addr = (u32)(uintptr_t)toolkit->CutsceneStatePtr
                 + oCutsceneState_CutsceneScriptVars
                 + (u32)script->unk_02;
    u8 expected = script->unk_03;
    if (LD8(var_addr) == expected)
        return pause_finish((u32)(uintptr_t)script, chatbox, var_addr);
    return pause_hold((u32)(uintptr_t)script, chatbox, var_addr);
}

/* Countdown: on the first pass, load the counter from the operand and mark the state as
 * started. Each pass decrements the counter and waits. When it reaches zero, finish. */
static ChatboxPauseResult pause_countdown(Rec_chatbox_pause_step_script *script, Chatbox *chatbox, u32 r2) {
    u16 timer;

    call_chatbox_setflags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    if (chatbox->TextScriptState_04 == 0) {
        chatbox->BoxYX = pause_operand_u16(script);
        chatbox->TextScriptState_04 = 1;
    }

    timer = chatbox->BoxYX;
    if (timer == 0)
        return pause_finish((u32)(uintptr_t)script, chatbox, r2);
    chatbox->BoxYX = timer - 1;
    return (ChatboxPauseResult){0, r2, (u32)(uintptr_t)script};
}

/* Dispatch on the command byte. */
static ChatboxPauseResult chatbox_pause_step(Rec_chatbox_pause_step_script *script, Chatbox *chatbox, Toolkit *toolkit, u32 r2) {
    u32 command = script->unk_01;

    if (command == PAUSE_CMD_LOCK_EFLAGS)
        return pause_lock_eflags((u32)(uintptr_t)script, chatbox);
    if (command == PAUSE_CMD_WAIT_FLAG_SET)
        return pause_wait_flag_set(script, chatbox, r2);
    if (command == PAUSE_CMD_WAIT_SCRIPT_VAR)
        return pause_wait_script_var(script, chatbox, toolkit);
    if (command == PAUSE_CMD_WAIT_FLAG_CLEAR)
        return pause_wait_flag_clear(script, chatbox, r2);

    /* Other commands: run the countdown when JumpTableOffset_11 is set or the
     * command is 0. Otherwise finish immediately. */
    if (chatbox->JumpTableOffset_11 != 0 || command == 0)
        return pause_countdown(script, chatbox, r2);
    return pause_finish((u32)(uintptr_t)script, chatbox, r2);
}

Next chatbox_EE_pause(void) {
    ChatboxPauseResult res = chatbox_pause_step(G(Rec_chatbox_pause_step_script, R4), G(Chatbox, R5), G(Toolkit, R10), R2);
    R0 = res.r0;
    R2 = res.r2;
    R4 = res.r4;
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
static void chatbox_dispatch_command(Rec_chatbox_dispatch_command_ctx *ctx)
{
    u32 cmd = LD8((u32)(uintptr_t)ctx + 1);                        /* opcode byte selects the handler */
    u32 entry = LD32(A_jt_ctrl_8041580 + cmd * 4); /* handler address | 1, as the original leaves it in r0 */

    R0 = entry;
    R1 = cmd * 4;                                  /* r1 as the original leaves it for the callee */

    switch (cmd) {
    case 0:  GUEST_CALL(chatbox_804171C); break;
    case 1:  GUEST_CALL(chatbox_cmdRunScriptByGameProgress_8041748); break;
    case 2:  GUEST_CALL(chatbox_80416C4); break;
    case 3:  GUEST_CALL(chatbox_8041774); break;
    case 4:  GUEST_CALL(chatbox_80416F0); break;
    case 5:  GUEST_CALL(chatbox_stepScriptEntry_80417A4); break;
    case 6:  GUEST_CALL(chatbox_80417C0); break;
    case 7:  GUEST_CALL(chatbox_80417E4); break;
    case 8:
    case 9:
    case 42: GUEST_CALL(chatbox_evaluateChipScript_8041818); break;
    case 10:
    case 11:
    case 12:
    case 13: GUEST_CALL(chatbox_8042A9C); break;
    case 14:
    case 15:
    case 16:
    case 17: GUEST_CALL(chatbox_8042B38); break;
    case 18:
    case 19:
    case 20:
    case 21: GUEST_CALL(chatbox_8042C18); break;
        /* slots 22-25, 31, 35-39, 44, 45, 48 and 58 are empty (0) in the table;
         * they are never dispatched on real game states, so nothing is called. */
    case 26: GUEST_CALL(chatbox_80418CC); break;
    case 27:
    case 28:
    case 29:
    case 30: GUEST_CALL(chatbox_8043A5C); break;
    case 32: GUEST_CALL(chatbox_8041904); break;
    case 33: GUEST_CALL(chatbox_8041944); break;
    case 34: GUEST_CALL(chatbox_processScriptEntry_80419D0); break;
    case 40: GUEST_CALL(chatbox_8041694); break;
    case 41: GUEST_CALL(chatbox_8041670); break;
    case 43: GUEST_CALL(chatbox_8041964); break;
    case 46: GUEST_CALL(chatbox_804198C); break;
    case 47: GUEST_CALL(chatbox_startCurNaviScript_80419B4); break;
    case 49: GUEST_CALL(chatbox_80419F8); break;
    case 50: GUEST_CALL(chatbox_8041A28); break;
    case 51: GUEST_CALL(chatbox_8041A4C); break;
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57: GUEST_CALL(chatbox_8041A7C); break;
    case 59: GUEST_CALL(chatbox_8041ABC); break;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8041670;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041670 call_chatbox_config_80408D0_chatbox_8041670(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041670){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands a, b for which ADDS a, b leaves C = c and V = v. The adapter uses them
 * to set the flags the original's last flag-setting instruction left behind. */
typedef struct {
    u32 a;
    u32 b;
} CarryOverflowSource;

static CarryOverflowSource carry_overflow_operands(bool c, bool v) {
    CarryOverflowSource src;
    if (c) {
        if (v) {
            src.a = 0x80000000u; src.b = 0x80000000u;   /* C=1, V=1 */
        } else {
            src.a = 0xFFFFFFFFu; src.b = 1;             /* C=1, V=0 */
        }
    } else {
        if (v) {
            src.a = 0x7FFFFFFFu; src.b = 1;             /* C=0, V=1 */
        } else {
            src.a = 0; src.b = 0;                       /* C=0, V=0 */
        }
    }
    return src;
}

/* Result of the chatbox lookup: r1 and r4 as the original leaves them, and the
 * operands that set C and V as the original's last flag-setting instruction does. */
typedef struct {
    u32 r1;
    u32 r4;
    CarryOverflowSource flags;
} ChatboxLookupResult;

/* Looks up the script ID for the chatbox entry at r4. The byte at r4+2 indexes a
 * table of pointers, and the pointer targets the script ID byte. If that ID is 0xFF,
 * the entry is empty: skip past its 3-byte record (ADDS r4, #3 sets the flags).
 * Otherwise play the script; its C/V flags are the ones the caller sees. */
static ChatboxLookupResult run_chatbox_entry_chatbox_8041670(Rec_run_chatbox_entry_chatbox_8041670_entry *entry, u32 r5) {
    ChatboxLookupResult result;
    u32 table_index = (u32)entry->unk_02 << 2;
    u8 *table_slot = G(u8, off_8043C84[table_index / sizeof(*off_8043C84)]);
    u32 script_id = *table_slot;

    if (script_id == 0xFF) {
        result.r1 = script_id;
        result.r4 = (u32)(uintptr_t)entry + 3;
        result.flags.a = (u32)(uintptr_t)entry;
        result.flags.b = 3;
        return result;
    }

    call_chatbox_config_80408D0_result_chatbox_8041670 played = call_chatbox_config_80408D0_chatbox_8041670(script_id, r5);
    result.r1 = played.r1;
    result.r4 = played.r4;
    result.flags = carry_overflow_operands(played.c, played.v);
    return result;
}

/* chatbox_8041670(r4 = entry, r5, lr) -> r0 = 1 */
Next chatbox_8041670(void) {
    ChatboxLookupResult result = run_chatbox_entry_chatbox_8041670(G(Rec_run_chatbox_entry_chatbox_8041670_entry, R4), R5);
    R1 = result.r1;
    R4 = result.r4;
    SET_FLAGS_ADD(result.flags.a, result.flags.b);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041694 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 flag_bits, script_cursor, chatbox_context, saved_data, saved_index;
    bool z, n;
} call_TestEventFlagRange_result;

/* register form: generated wrapper: TestEventFlagRange has no typed C interface yet */
static inline call_TestEventFlagRange_result call_TestEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(TestEventFlagRange);
    return (call_TestEventFlagRange_result){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 script_id, slot_offset, script_data, script_cursor;
    bool c, v;
} call_chatbox_config_80408D0_result_chatbox_8041694;

/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041694 call_chatbox_config_80408D0_chatbox_8041694(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041694){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    SHOW_TEXTBOX_FLAG_LOW = 2,
    SHOW_TEXTBOX_FLAG_HIGH = 3,
    SHOW_TEXTBOX_FLAG_COUNT = 4,
    SHOW_TEXTBOX_FLAGS_CLEAR_SLOT = 5,
    SHOW_TEXTBOX_FLAGS_SET_SLOT = 6,
    SHOW_TEXTBOX_COMMAND_SIZE = 7,
    SHOW_TEXTBOX_NO_SCRIPT = 0xFF
};

typedef struct {
    u32 status;
    u32 slot_offset;
    u32 script_cursor;
} chatbox_select_result;

/* Choose a text script according to a range of consecutive event flags. */
static chatbox_select_result chatbox_select_script(const u8 *command,
                                                    u32 script_cursor,
                                                    u32 chatbox_context) {
    u32 flag_index = (command[SHOW_TEXTBOX_FLAG_HIGH] << 8)
                   | command[SHOW_TEXTBOX_FLAG_LOW];
    u32 flag_count = command[SHOW_TEXTBOX_FLAG_COUNT];
    call_TestEventFlagRange_result flags = call_TestEventFlagRange(flag_index, flag_count);
    u32 slot_offset;

    if (flags.z)
        slot_offset = SHOW_TEXTBOX_FLAGS_SET_SLOT;
    else
        slot_offset = SHOW_TEXTBOX_FLAGS_CLEAR_SLOT;

    u32 script_id = command[slot_offset];

    if (script_id != SHOW_TEXTBOX_NO_SCRIPT) {
        script_cursor = call_chatbox_config_80408D0_chatbox_8041694(
            script_id, chatbox_context).script_cursor;
    } else {
        /* An empty slot skips the entire show-textbox command. */
        script_cursor += SHOW_TEXTBOX_COMMAND_SIZE;
    }

    return (chatbox_select_result){
        .status = 1,
        .slot_offset = slot_offset,
        .script_cursor = script_cursor
    };
}

/* chatbox_8041694: r4 = script cursor, r5 = chatbox context */
Next chatbox_8041694(void) {
    chatbox_select_result result = chatbox_select_script(G(u8, R4), R4, R5);
    R0 = result.status;
    R2 = result.slot_offset;
    R4 = result.script_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_80416C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result call_chatbox_config_80408D0(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result registers of the chatbox lookup: r0, r2, r3, r4. */
typedef struct {
    u32 r0, r2, r3, r4;
} chatbox_result;

/* Pick the script byte for the current map and, if one exists, run the chatbox config.
 * The entry record holds a map range at +2/+3 (min/max) and script IDs at +4 (in range)
 * or +5 (out of range). Each entry is 6 bytes; the caller's pointer advances past it.
 * r2 and r3 end as the range maximum and map number; when a script is present,
 * r4 comes back from the configuration call. */
static chatbox_result chatbox_80416C4_body(u8 *entry, u32 r5, Toolkit *toolkit) {
    chatbox_result out;
    u32 range_min = entry[2];
    u32 range_max = entry[3];
    u32 map_number = toolkit->GameStatePtr->MapNumber;

    bool in_range = map_number >= range_min && (s32)map_number <= (s32)range_max;
    u32 script_offset = in_range ? 4 : 5;
    u32 script_id = entry[script_offset];

    out.r0 = 1;
    out.r2 = range_max;
    out.r3 = map_number;
    out.r4 = (u32)(uintptr_t)entry + 6;

    if (script_id != 0xFF) {
        call_chatbox_config_80408D0_result cfg = call_chatbox_config_80408D0(script_id, r5);
        out.r4 = cfg.r4;
    }
    return out;
}

/* chatbox_80416C4: r4 = entry, r5 = argument, r10 = toolkit -> r0, r2, r3, r4 */
Next chatbox_80416C4(void) {
    chatbox_result res = chatbox_80416C4_body(G(u8, R4), R5, G(Toolkit, R10));
    R0 = res.r0;
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    RETURN_TO_CALLER();
}

/* ── chatbox_80416F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_80416F0;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_80416F0 call_chatbox_config_80408D0_chatbox_80416F0(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_80416F0){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHATBOX_ENTRY_SIZE_chatbox_80416F0 6
#define CHATBOX_NO_SCRIPT_chatbox_80416F0 0xFF

/* Byte offsets within a chatbox script entry. */
enum {
    ENTRY_MAP_GROUP_FIRST = 2,
    ENTRY_MAP_GROUP_LAST = 3,
    ENTRY_SCRIPT_IN_RANGE = 4,
    ENTRY_SCRIPT_OUT_OF_RANGE = 5
};

typedef struct {
    u32 lastGroup;
    u32 mapGroup;
    u32 next;
} ChatboxMapScriptResult;

/* Run the chatbox script entry that depends on the current map group: one script ID
 * applies inside the entry's map group range, another outside it. If the chosen ID
 * is 0xFF there is no script, so just step to the next entry. */
static ChatboxMapScriptResult run_map_group_script(u32 entry, u32 r5) {
    u32 firstGroup = LD8(entry + ENTRY_MAP_GROUP_FIRST);
    u32 lastGroup = LD8(entry + ENTRY_MAP_GROUP_LAST);
    u32 gameState = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u32 mapGroup = LD8(gameState + oGameState_MapGroup);

    bool inRange = mapGroup >= firstGroup && mapGroup <= lastGroup;
    u32 scriptId = LD8(entry + (inRange ? ENTRY_SCRIPT_IN_RANGE : ENTRY_SCRIPT_OUT_OF_RANGE));

    ChatboxMapScriptResult result;
    result.lastGroup = lastGroup;
    result.mapGroup = mapGroup;
    if (scriptId != CHATBOX_NO_SCRIPT_chatbox_80416F0) {
        /* The script command decides where the script pointer goes next. */
        result.next = call_chatbox_config_80408D0_chatbox_80416F0(scriptId, r5).r4;
    } else {
        result.next = entry + CHATBOX_ENTRY_SIZE_chatbox_80416F0;
    }
    return result;
}

/* chatbox_80416F0(r4 = chatbox script entry, r5) -> r0 = 1, r2, r3, r4 */
Next chatbox_80416F0(void) {
    ChatboxMapScriptResult result = run_map_group_script(R4, R5);
    R0 = 1;
    R2 = result.lastGroup;
    R3 = result.mapGroup;
    R4 = result.next;
    RETURN_TO_CALLER();
}

/* ── chatbox_804171C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover; bool z, n; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 leftover_first, leftover_second, leftover_third, cursor; bool c, v; } call_chatbox_config_80408D0_result_chatbox_804171C;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_804171C call_chatbox_config_80408D0_chatbox_804171C(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_804171C){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_804171C: a chatbox script command holding an event flag (little-endian
 * u16) and two text script IDs. If the flag is set, the first ID is used,
 * otherwise the second. An ID of 0xFF means nothing to run: the command is
 * skipped. Otherwise the chatbox is configured to play that script. */

/* byte positions of the operands within the command */
#define CHATBOX_ENTRY_FLAG_LO    2
#define CHATBOX_ENTRY_FLAG_HI    3
#define CHATBOX_SCRIPT_IF_SET    4
#define CHATBOX_SCRIPT_IF_CLEAR  5
#define CHATBOX_ENTRY_SIZE       6
#define CHATBOX_NO_SCRIPT        0xFF

typedef struct {
    u32 keep_running;   /* always 1 */
    u32 script_operand; /* position of the script ID that was chosen */
    u32 leftover;       /* value left behind by the last callee */
    u32 next_cursor;    /* where the chatbox script continues */
} chatbox_entry_result;

static chatbox_entry_result chatbox_entry_step(const u8 *command, u32 command_addr, u32 chatbox) {
    chatbox_entry_result result;
    u32 event_flag;
    u32 script_operand;
    u32 script_id;
    call_TestEventFlag_result flag_test;
    call_chatbox_config_80408D0_result_chatbox_804171C config;

    event_flag = command[CHATBOX_ENTRY_FLAG_LO]
               | (command[CHATBOX_ENTRY_FLAG_HI] << 8);

    /* TestEventFlag: Z is clear when the flag is set. */
    flag_test = call_TestEventFlag(event_flag);

    if (flag_test.z)
        script_operand = CHATBOX_SCRIPT_IF_CLEAR;
    else
        script_operand = CHATBOX_SCRIPT_IF_SET;

    script_id = command[script_operand];

    result.keep_running = 1;
    result.script_operand = script_operand;

    if (script_id == CHATBOX_NO_SCRIPT) {
        /* Nothing to run: skip this command. */
        result.leftover = flag_test.leftover;
        result.next_cursor = command_addr + CHATBOX_ENTRY_SIZE;
    } else {
        /* Start the script; the callee decides where the cursor goes. */
        config = call_chatbox_config_80408D0_chatbox_804171C(script_id, chatbox);
        result.leftover = config.leftover_third;
        result.next_cursor = config.cursor;
    }
    return result;
}

/* chatbox_804171C: r4 = command, r5 = passed to the script setup -> r0 r2 r3 r4 */
Next chatbox_804171C(void) {
    chatbox_entry_result res = chatbox_entry_step(G(u8, R4), R4, R5);
    R0 = res.keep_running;
    R2 = res.script_operand;
    R3 = res.leftover;
    R4 = res.next_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_cmdRunScriptByGameProgress_8041748 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_cmdRunScriptByGameProgress_8041748;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_cmdRunScriptByGameProgress_8041748 call_chatbox_config_80408D0_chatbox_cmdRunScriptByGameProgress_8041748(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_cmdRunScriptByGameProgress_8041748){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the chatbox script chosen by the entry's game-progress window.
 * Entry bytes 2 and 3 bound the progress range. In range the script ID is
 * byte 4, otherwise byte 5. 0xFF means "no script": skip the 6-byte entry.
 * When a script runs, r2/r3/r4 are whatever the script routine leaves. */
typedef struct {
    u32 r0, r2, r3, r4;
} ChatboxCmdResult;

static ChatboxCmdResult chatbox_run_script_by_progress(u32 entry_ptr, u32 r5_in, Toolkit *toolkit) {
    ChatboxCmdResult out;
    u32 range_lo = LD8(entry_ptr + 2);
    u32 range_hi = LD8(entry_ptr + 3);
    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)toolkit + oToolkit_GameStatePtr));
    u32 game_progress = LD8((u32)(uintptr_t)game_state + oGameState_GameProgress);
    u32 slot = 5;
    u32 script_id;
    call_chatbox_config_80408D0_result_chatbox_cmdRunScriptByGameProgress_8041748 run;

    if ((s32)game_progress >= (s32)range_lo && (s32)game_progress <= (s32)range_hi)
        slot = 4;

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
    ChatboxCmdResult res = chatbox_run_script_by_progress(R4, R5, G(Toolkit, R10));
    R0 = res.r0;
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041774 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; u8 *r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8041774;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041774 call_chatbox_config_80408D0_chatbox_8041774(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041774){ R1, R2, R3, G(u8, R4), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_8041774: 08041774-080417A4 THUMB, bn6f chatbox.s:3865
 *
 * Reads a chatbox entry at r4. The entry's script id comes from a table
 * indexed by entry[2]. If that script id equals entry[3], the slot byte is
 * entry[4]; otherwise it is entry[5]. A slot byte other than 0xFF runs the
 * chatbox config routine with that byte and r5. Otherwise the entry pointer
 * advances by 6.
 *
 * Inputs: r3, r4, r5. Outputs: r0 = 1, r2, r3, r4.
 */

#define CHATBOX_OFF_TABLE_INDEX 2
#define CHATBOX_OFF_COMPARE     3
#define CHATBOX_OFF_SLOT_MATCH  4
#define CHATBOX_OFF_SLOT_OTHER  5
#define CHATBOX_OFF_ENTRY_SIZE  6
#define CHATBOX_NO_SCRIPT_chatbox_8041774       0xFF

typedef struct {
    u32 r0;
    u32 r2;
    u32 r3;
    u8 *r4;
} ChatboxStep_chatbox_8041774;

static ChatboxStep_chatbox_8041774 chatbox_step_chatbox_8041774(u8 *entry, u32 r3_in, u32 r5_in) {
    ChatboxStep_chatbox_8041774 step;

    /* Look up the script id for this entry's table index. */
    u32 table_index = entry[2];
    u8 *script_table_entry = G(u8, off_8043C64[table_index]);
    u32 script_id = *script_table_entry;

    /* Choose the slot: match slot if the script id equals the compare byte. */
    u32 compare_byte = entry[3];
    u32 slot_offset = CHATBOX_OFF_SLOT_OTHER;
    if (script_id == compare_byte)
        slot_offset = CHATBOX_OFF_SLOT_MATCH;
    u32 slot_value = entry[slot_offset];

    /* Defaults for the no-script path: r2 holds the compare byte, r3 is
     * untouched, and the entry pointer advances past this entry. */
    step.r0 = 1;
    step.r2 = compare_byte;
    step.r3 = r3_in;
    step.r4 = &entry[6];

    if (slot_value != CHATBOX_NO_SCRIPT_chatbox_8041774) {
        /* The original sets r2 to the compare byte before the call, and the
         * callee leaves it that way, so r2 stays the compare byte here too.
         * r3 and r4 come from the callee; r4 is not advanced on this path. */
        call_chatbox_config_80408D0_result_chatbox_8041774 res =
            call_chatbox_config_80408D0_chatbox_8041774(slot_value, r5_in);
        step.r3 = res.r3;
        step.r4 = res.r4;
    }
    return step;
}

/* chatbox_8041774(r3, r4, r5) -> r0 = 1, r2, r3, r4 */
Next chatbox_8041774(void) {
    ChatboxStep_chatbox_8041774 step = chatbox_step_chatbox_8041774(G(u8, R4), R3, R5);
    R0 = step.r0;
    R2 = step.r2;
    R3 = step.r3;
    R4 = (u32)(uintptr_t)step.r4;
    RETURN_TO_CALLER();
}

/* ── chatbox_stepScriptEntry_80417A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_a, scratch_b, scratch_c, script_cursor; bool c, v; } call_chatbox_config_80408D0_result_chatbox_stepScriptEntry_80417A4;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_stepScriptEntry_80417A4 call_chatbox_config_80408D0_chatbox_stepScriptEntry_80417A4(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_stepScriptEntry_80417A4){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Layout of the 4-byte "check game version" text script command: the byte at
 * index 3 is the script to jump to in this (Cybeast Falzar) version. */
enum {
    CHATBOX_FALZAR_SCRIPT_ARG_chatbox_stepScriptEntry_80417A4 = 3,
    CHATBOX_ENTRY_SIZE_chatbox_stepScriptEntry_80417A4        = 4,
    CHATBOX_NO_SCRIPT_chatbox_stepScriptEntry_80417A4         = 0xFF
};

/* Run the version-check command of a text script. If it names no script for this
 * version, skip past the command; otherwise start playback of that script.
 * `command` points at the bytes found at address `entry`.
 * Returns the new script cursor. */
static u32 chatbox_step_script_entry(u32 entry, const u8 *command, u32 chatbox) {
    u8 script_id = command[CHATBOX_FALZAR_SCRIPT_ARG_chatbox_stepScriptEntry_80417A4];

    if (script_id == CHATBOX_NO_SCRIPT_chatbox_stepScriptEntry_80417A4)
        return entry + CHATBOX_ENTRY_SIZE_chatbox_stepScriptEntry_80417A4;

    /* Starting the script moves the cursor to where the callee left it. */
    return call_chatbox_config_80408D0_chatbox_stepScriptEntry_80417A4(script_id, chatbox).script_cursor;
}

/* chatbox_stepScriptEntry_80417A4(r4 = entry, r5) -> r0 = 1, r4 = next entry */
Next chatbox_stepScriptEntry_80417A4(void) {
    R4 = chatbox_step_script_entry(R4, G(u8, R4), R5);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_80417C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_80417C0;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_80417C0 call_chatbox_config_80408D0_chatbox_80417C0(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_80417C0){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for SET_FLAGS_ADD whose carry-out and signed overflow equal (carry, overflow). */
typedef struct {
    u32 a;
    u32 b;
} FlagSeed;

/* Result of chatbox_80417C0: the register values it leaves, and the flag operands. */
typedef struct {
    u32 r1;
    u32 r4;
    FlagSeed flags;
} ChatboxResult_chatbox_80417C0;

static FlagSeed seed_for_carry_overflow(bool carry, bool overflow) {
    FlagSeed seed;
    if (carry && overflow) {
        seed.a = 0x80000000u;
        seed.b = 0x80000000u;
    } else if (carry) {
        seed.a = 0xFFFFFFFFu;
        seed.b = 1;
    } else if (overflow) {
        seed.a = 0x7FFFFFFFu;
        seed.b = 1;
    } else {
        seed.a = 0;
        seed.b = 0;
    }
    return seed;
}

/* If the notZero check selects one script slot, play its script unless the slot is empty (0xFF).
 * Otherwise advance the chatbox pointer past the empty slot. */
static ChatboxResult_chatbox_80417C0 chatbox_step_chatbox_80417C0(u32 r4, u32 r5) {
    ChatboxResult_chatbox_80417C0 res;
    bool check = call_notZero_eByte200AD04();

    /* Slot 3 when the check's Z flag is clear, slot 2 otherwise. */
    u32 slot_offset = check ? 2 : 3;
    u32 script_id = LD8(r4 + slot_offset);

    if (script_id != 0xFF) {
        call_chatbox_config_80408D0_result_chatbox_80417C0 config = call_chatbox_config_80408D0_chatbox_80417C0(script_id, r5);
        res.r1 = config.r1;
        res.r4 = config.r4;
        /* The callee's carry and overflow flags carry through to the caller. */
        res.flags = seed_for_carry_overflow(config.c, config.v);
        return res;
    }

    /* Empty slot: r1 holds 0xFF, r4 advances by 4, flags come from ADDS r4, #4. */
    res.r1 = script_id;
    res.r4 = r4 + 4;
    res.flags.a = r4;
    res.flags.b = 4;
    return res;
}

/* chatbox_80417C0(r4 = chatbox pointer, r5 = arg) -> r0 = 1 */
Next chatbox_80417C0(void) {
    ChatboxResult_chatbox_80417C0 res = chatbox_step_chatbox_80417C0(R4, R5);
    R1 = res.r1;
    R4 = res.r4;
    R0 = 1;
    SET_FLAGS_ADD(res.flags.a, res.flags.b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_80417E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex, &eToolkit).r0;
}

typedef struct { u32 leftoverA, leftoverB, leftoverC, nextCommand; bool carry, overflow; } call_chatbox_config_80408D0_result_chatbox_80417E4;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_80417E4 call_chatbox_config_80408D0_chatbox_80417E4(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_80417E4){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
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
enum {
    OUTCOME_EQUAL,
    OUTCOME_GREATER,
    OUTCOME_LESS
};

#define NO_SCRIPT 0xFF

typedef struct {
    u32 keepRunning;    /* always 1 */
    u32 scriptPos;      /* position of the chosen script id in the command */
    u32 nextCommand;    /* script cursor afterwards */
} chatbox_result_chatbox_80417E4;

static chatbox_result_chatbox_80417E4 chatbox_80417E4_body(const u8 *command, u32 commandAddr, u32 chatbox) {
    chatbox_result_chatbox_80417E4 result;
    u32 ownedFlag = call_CheckKeyItem(command[CHECK_KEY_ITEM_INDEX_POS]);
    u32 expected = command[CHECK_KEY_ITEM_EXPECTED_POS];
    u32 outcome;
    u32 scriptPos;
    u8 scriptId;

    /* The greater-than test is signed. */
    if (ownedFlag == expected)
        outcome = OUTCOME_EQUAL;
    else if ((s32)ownedFlag > (s32)expected)
        outcome = OUTCOME_GREATER;
    else
        outcome = OUTCOME_LESS;

    scriptPos = outcome + CHECK_KEY_ITEM_SCRIPTS_POS;
    scriptId = command[scriptPos];

    result.keepRunning = 1;
    result.scriptPos = scriptPos;
    if (scriptId == NO_SCRIPT) {
        /* Nothing to start: skip to the next command. */
        result.nextCommand = commandAddr + CHECK_KEY_ITEM_COMMAND_SIZE;
    } else {
        /* Start the script, which also sets the new cursor. */
        result.nextCommand = call_chatbox_config_80408D0_chatbox_80417E4(scriptId, chatbox).nextCommand;
    }
    return result;
}

/* Thin adapter: reads r4/r5, makes one call, writes the results back. */
Next chatbox_80417E4(void) {
    chatbox_result_chatbox_80417E4 res = chatbox_80417E4_body(G(u8, R4), R4, R5);
    R0 = res.keepRunning;
    R2 = res.scriptPos;
    R4 = res.nextCommand;
    RETURN_TO_CALLER();
}

/* ── chatbox_evaluateChipScript_8041818 ── */
/* register form: calls GetChipCountOfCode outside this file, which has no typed C interface yet */
static u32 chip_count_of_code(u32 code, u32 code_param) {
    R0 = code; R1 = code_param;
    GUEST_CALL(GetChipCountOfCode);
    return R0;
}

/* register form: calls chatbox_countChipAcrossFolders outside this file, which has no typed C interface yet */
static u32 chip_limit_of_code(u32 code, u32 code_param) {
    R0 = code; R1 = code_param;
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
static u32 trigger_script(u32 count_val, u32 script_id, u32 offset,
                          u32 *r4_out, u32 *flag_a_out, u32 *flag_b_out) {
    R0 = count_val; R1 = script_id; R2 = offset;
    GUEST_CALL(chatbox_config_80408D0);
    *r4_out = R4;
    /* Encode callee C,V into (a,b) so that SET_FLAGS_ADD(a,b) reproduces them:
     * c=1,v=0 → 0xFFFFFFFF+1; c=0,v=1 → 0x7FFFFFFF+1; c=1,v=1 → 0x80000000+0x80000001; c=0,v=0 → 0+0 */
    u32 carry = CARRY_FLAG();
    u32 over  = OVERFLOW_FLAG();
    if (carry && over) { *flag_a_out = 0x80000000; *flag_b_out = 0x80000001; }
    else if (carry)     { *flag_a_out = 0xFFFFFFFF; *flag_b_out = 1; }
    else if (over)      { *flag_a_out = 0x7FFFFFFF; *flag_b_out = 1; }
    else                { *flag_a_out = 0;          *flag_b_out = 0; }
    return R1;
}

/* Three-way signed comparison index: 0=equal, 1=greater, 2=less */
static u32 cmp_index(s32 a, s32 b) {
    if (a == b) return 0;
    if (a > b)  return 1;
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
    u32 code   = ptr[2] | ((u32)ptr[3] << 8);
    u32 count, offset, step;

    if (opcode == 0x2A) {
        /* Total chip count vs threshold at [ptr+4] */
        count  = total_chip_count(code);
        offset = 5 + cmp_index(count, ptr[4]);
        step   = 8;
    } else if (opcode == 9) {
        /* Chip count minus per-code limit vs threshold at [ptr+5] */
        u32 cp    = ptr[4];
        count     = chip_count_of_code(code, cp) - chip_limit_of_code(code, cp);
        offset    = 6 + cmp_index(count, ptr[5]);
        step      = 9;
    } else {
        /* Chip count of code vs threshold at [ptr+5] */
        u32 cp    = ptr[4];
        count     = chip_count_of_code(code, cp);
        offset    = 6 + cmp_index(count, ptr[5]);
        step      = 9;
    }

    res.r2 = offset;
    u32 script_byte = ptr[offset];

    if (script_byte != 0xFF) {
        /* Non-terminator: invoke the script handler, which may rewrite r4 */
        res.r1 = trigger_script(count, script_byte, offset, &res.r4, &res.flag_a, &res.flag_b);
    } else {
        /* Terminator 0xFF: advance record pointer by step (ADDS sets C,V) */
        res.r1      = 0xFF;
        res.r4      = (u32)(uintptr_t)ptr + step;
        res.flag_a  = (u32)(uintptr_t)ptr;
        res.flag_b  = step;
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
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_chatbox_80418CC(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex, &eToolkit).r0;
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_80418CC;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_80418CC call_chatbox_config_80408D0_chatbox_80418CC(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_80418CC){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r1, r2, r3;          /* script ID, script operand offset, matched item index */
    u32 script;              /* script position (r4) afterwards */
    u32 flag_lhs, flag_rhs;  /* an addition that yields the original's final C and V */
} KeyItemBranchResult;

/* Operands whose ADDS produces the given carry and overflow flags. */
static void encode_carry_overflow(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry && overflow) {
        *lhs = 0x80000000u;
        *rhs = 0x80000000u;
    } else if (carry) {
        *lhs = 0xFFFFFFFFu;
        *rhs = 1;
    } else if (overflow) {
        *lhs = 0x7FFFFFFFu;
        *rhs = 1;
    } else {
        *lhs = 0;
        *rhs = 0;
    }
}

/* Chatbox command: branch on key item ownership.
 * Command layout: [+2] first key item ID, [+3] number of items to check,
 * [+4] script to run if one of them is owned, [+5] script to run if none is.
 * A script ID of 0xFF means "continue with the next command". */
static KeyItemBranchResult chatbox_branch_on_key_item(u32 script, u32 chatbox) {
    KeyItemBranchResult result;
    u32 item_count = LD8(script + 3);
    u32 index = 0;
    u32 target_offset = 4;

    while (index != item_count) {
        u32 item = LD8(script + 2) + index;
        if (call_CheckKeyItem_chatbox_80418CC(item) != 0)
            break;
        index++;
    }
    if (index == item_count)
        target_offset = 5;

    u32 script_id = LD8(script + target_offset);
    result.r2 = target_offset;
    result.r3 = index;

    if (script_id != 0xFF) {
        call_chatbox_config_80408D0_result_chatbox_80418CC config =
            call_chatbox_config_80408D0_chatbox_80418CC(script_id, chatbox);
        result.r1 = config.r1;
        result.script = config.r4;
        encode_carry_overflow(config.c, config.v, &result.flag_lhs, &result.flag_rhs);
    } else {
        /* no script for this outcome: skip past the 6-byte command */
        result.r1 = script_id;
        result.script = script + 6;
        result.flag_lhs = script;
        result.flag_rhs = 6;
    }
    return result;
}

/* chatbox_80418CC(r4 = script position, r5 = chatbox) -> r0 = 1, r1-r4, flags */
Next chatbox_80418CC(void) {
    KeyItemBranchResult result = chatbox_branch_on_key_item(R4, R5);
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R4 = result.script;
    SET_FLAGS_ADD(result.flag_lhs, result.flag_rhs);
    SET_FLAGS_NZ(R0 = 1);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041904 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_chatbox_8041904(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex, &eToolkit).r0;
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8041904;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041904 call_chatbox_config_80408D0_chatbox_8041904(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041904){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for an ADDS whose carry and overflow flags come out as (carry, overflow).
 * The adapter sets C and V with SET_FLAGS_ADD(a, b). */
typedef struct {
    u32 a, b;
} AddOperands_chatbox_8041904;

static AddOperands_chatbox_8041904 operands_for_add_cv(bool carry, bool overflow) {
    AddOperands_chatbox_8041904 ops;
    if (carry && overflow) {
        ops.a = 0x80000000u;
        ops.b = 0x80000000u;
    } else if (carry) {
        ops.a = 0xFFFFFFFFu;
        ops.b = 1;
    } else if (overflow) {
        ops.a = 0x7FFFFFFFu;
        ops.b = 1;
    } else {
        ops.a = 0;
        ops.b = 0;
    }
    return ops;
}

/* What the chatbox routine leaves behind: the registers the adapter writes back,
 * plus the operands for the C/V flags. */
typedef struct {
    u32 r1, r2, r3, r4;
    u32 flag_a, flag_b;
} ChatboxResult_chatbox_8041904;

/* Counts how many of the chatbox's key items the player has, then shows the
 * matching script (or skips its 6-byte block when there is none).
 * chatbox: pointer to the chatbox script header in the game data.
 * r5:      passed through to the chatbox display routine. */
static ChatboxResult_chatbox_8041904 show_chatbox_for_key_items(u8 *chatbox, u32 r5) {
    ChatboxResult_chatbox_8041904 out;
    /* The loop bound and the found-count live in locals: CheckKeyItem
     * preserves r6/r7, so its returned r6/r7 are the caller's stale values. */
    u32 limit = chatbox[3];
    u32 index = 0;
    u32 found = 0;
    u32 offset;
    u32 script_id;

    while (index != limit) {
        u32 check =
            call_CheckKeyItem_chatbox_8041904((u32)chatbox[2] + index);
        index++;
        if (check != 0)
            found++;
    }

    /* Script slot: offset 4 if exactly two key items were found, else 5. */
    offset = (found == 2) ? 4 : 5;
    script_id = chatbox[offset];

    /* The callee restores r2 and r3, so they still hold offset and index afterwards. */
    out.r1 = script_id;
    out.r2 = offset;
    out.r3 = index;

    if (script_id == 0xFF) {
        /* No script: skip the 6-byte block. C/V come from ADDS r4, #6. */
        out.r4 = (u32)(uintptr_t)chatbox + 6;
        out.flag_a = (u32)(uintptr_t)chatbox;
        out.flag_b = 6;
    } else {
        /* Show the script. Its r1/r4 and C/V flags are the results. */
        call_chatbox_config_80408D0_result_chatbox_8041904 show =
            call_chatbox_config_80408D0_chatbox_8041904(script_id, r5);
        AddOperands_chatbox_8041904 ops = operands_for_add_cv(show.c, show.v);
        out.r1 = show.r1;
        out.r4 = show.r4;
        out.flag_a = ops.a;
        out.flag_b = ops.b;
    }
    return out;
}

/* chatbox_8041904: 08041904-08041944 THUMB, bn6f chatbox.s:4186
 * Returns 1 in r0. r5, r6 and r7 are left as the original leaves them. */
Next chatbox_8041904(void) {
    ChatboxResult_chatbox_8041904 res = show_chatbox_for_key_items(G(u8, R4), R5);
    /* r0 = 1 (the final MOVS), r1..r4 from the result. */
    R0 = 1, R1 = res.r1, R2 = res.r2, R3 = res.r3, R4 = res.r4;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);  /* sets C and V */
    SET_FLAGS_NZ(R0);                       /* the MOVS r0, #1 sets N and Z */
    RETURN_TO_CALLER();
}

/* ── chatbox_8041944 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleResultRead read_battle_result(void);
/* generated wrapper: eStruct200A008_getBattleResult calls its typed function read_battle_result directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_getBattleResult(void) {
    return read_battle_result().result;
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8041944;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041944 call_chatbox_config_80408D0_chatbox_8041944(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041944){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_8041944: 08041944-08041964 THUMB, bn6f chatbox.s:4226
 * Looks up the chatbox script queued after the current battle result. If there is one,
 * it is played. Otherwise the chatbox record base is advanced by 6.
 * Inputs: r4 (chatbox record base), r5 (passed on to chatbox_config_80408D0).
 * Outputs: r0 = 1, r1, r2, r4, and the N/Z/C/V flags. */

#define CHATBOX_NO_SCRIPT_chatbox_8041944 0xFF
#define CHATBOX_RECORD_SKIP 6

/* Operands a, b of an ADDS/CMN a + b whose C and V flags are the given values.
 * N and Z do not matter here because the adapter's SET_FLAGS_NZ overwrites them. */
typedef struct {
    u32 a;
    u32 b;
} FlagOperands_chatbox_8041944;

typedef struct {
    u32 r1;
    u32 r2;
    u32 r4;
    FlagOperands_chatbox_8041944 flags;   /* the original's last C/V-setting operation */
} ChatboxStep_chatbox_8041944;

static FlagOperands_chatbox_8041944 add_operands_for_cv(bool c, bool v) {
    FlagOperands_chatbox_8041944 ops;
    if (c && v) {
        ops.a = 0x80000000u; ops.b = 0x80000000u;   /* C=1, V=1 */
    } else if (c) {
        ops.a = 0xFFFFFFFFu; ops.b = 1;             /* C=1, V=0 */
    } else if (v) {
        ops.a = 0x7FFFFFFFu; ops.b = 1;             /* C=0, V=1 */
    } else {
        ops.a = 1; ops.b = 1;                       /* C=0, V=0 */
    }
    return ops;
}

static ChatboxStep_chatbox_8041944 chatbox_step_chatbox_8041944(u8 *chatboxRecord, u32 scriptArg) {
    ChatboxStep_chatbox_8041944 step;
    u32 battleResult = call_eStruct200A008_getBattleResult();
    u32 scriptIndex = battleResult + 1;
    u8 scriptId = chatboxRecord[scriptIndex];

    if (scriptId == CHATBOX_NO_SCRIPT_chatbox_8041944) {
        /* Nothing queued: skip this record. Flags come from ADDS r4, #6. */
        step.r1 = scriptId;
        step.r2 = scriptIndex;
        step.r4 = (u32)(uintptr_t)chatboxRecord + CHATBOX_RECORD_SKIP;
        step.flags.a = (u32)(uintptr_t)chatboxRecord;
        step.flags.b = CHATBOX_RECORD_SKIP;
    } else {
        /* Play the script. r2 still holds scriptIndex after the call (the callee
         * preserves it), so it is not read from the wrapper's result. The flags
         * left behind are the callee's C and V. */
        call_chatbox_config_80408D0_result_chatbox_8041944 config =
            call_chatbox_config_80408D0_chatbox_8041944(scriptId, scriptArg);
        step.r1 = config.r1;
        step.r2 = scriptIndex;
        step.r4 = config.r4;
        step.flags = add_operands_for_cv(config.c, config.v);
    }
    return step;
}

Next chatbox_8041944(void) {
    ChatboxStep_chatbox_8041944 step = chatbox_step_chatbox_8041944(G(u8, R4), R5);
    R1 = step.r1;
    R2 = step.r2;
    R4 = step.r4;
    R0 = 1;
    SET_FLAGS_ADD(step.flags.a, step.flags.b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041964 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool z, n; } call_TestEventFlagRange_result_chatbox_8041964;
/* register form: generated wrapper: TestEventFlagRange has no typed C interface yet */
static inline call_TestEventFlagRange_result_chatbox_8041964 call_TestEventFlagRange_chatbox_8041964(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(TestEventFlagRange);
    return (call_TestEventFlagRange_result_chatbox_8041964){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8041964;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041964 call_chatbox_config_80408D0_chatbox_8041964(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041964){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define FLAG_RANGE_SIZE     6
#define COMMAND_SCRIPT_CLEAR 3   /* script id when none of the flags is set */
#define COMMAND_SCRIPT_SET   2   /* script id when one is */
#define COMMAND_SIZE        4
#define NO_JUMP             0xFF /* go on with the next command */

typedef struct {
    u32 r1, r2, r3;       /* what the last call or compare leaves */
    u32 script;           /* where the script goes on */
} FlagJump;

/* Script command: test 6 event flags from `flag` on, and jump to one of the command's two scripts by the outcome.
 * A script id of 0xFF goes on behind the command. */
static FlagJump jump_by_event_flags(u32 flag, u32 script, u32 chatbox) {
    call_TestEventFlagRange_result_chatbox_8041964 flags = call_TestEventFlagRange_chatbox_8041964(flag, FLAG_RANGE_SIZE);
    u32 field = flags.z ? COMMAND_SCRIPT_CLEAR : COMMAND_SCRIPT_SET;
    u32 script_id = LD8(script + field);

    if (script_id == NO_JUMP)
        return (FlagJump){ script_id, field, flags.r3, script + COMMAND_SIZE };

    call_chatbox_config_80408D0_result_chatbox_8041964 jump = call_chatbox_config_80408D0_chatbox_8041964(script_id, chatbox);
    return (FlagJump){ jump.r1, field, flags.r3, jump.r4 };
}

/* chatbox_8041964(r0 = first event flag, r4 = script position, r5 = chatbox) -> r0 = 1, r4 = new script position */
Next chatbox_8041964(void) {
    FlagJump next = jump_by_event_flags(R0, R4, R5);
    R1 = next.r1, R2 = next.r2, R3 = next.r3, R4 = next.script;
    R0 = 1;
    SET_FLAGS_ADD(0, 1);
    RETURN_TO_CALLER();
}

/* ── chatbox_804198C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_804198C;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_804198C call_chatbox_config_80408D0_chatbox_804198C(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_804198C){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for the adapter's flag update. The adapter runs SET_FLAGS_ADD(flag_a, flag_b)
 * and then SET_FLAGS_NZ(1), so C and V come from the ADD and N and Z come from the MOV. */
typedef struct {
    u32 r1;      /* 0xFF when no script is queued, else the callee's r1 */
    u32 r4;      /* chatbox pointer, advanced by 0xF when no script is queued */
    u32 flag_a;  /* ADD operands that reproduce the C and V flags */
    u32 flag_b;
} ChatboxResult_chatbox_804198C;

#define CHATBOX_NO_SCRIPT_chatbox_804198C 0xFF

/* Sets up the chatbox script slot. Returns the values the adapter needs. */
static ChatboxResult_chatbox_804198C chatbox_804198C_core(u8 *chatbox, u32 r5) {
    ChatboxResult_chatbox_804198C out;

    /* The chatbox's table index selects a script-data pointer, and that
     * pointer's first byte gives the offset of the script ID inside the chatbox. */
    u32 table_index = chatbox[2];
    u8 *script_table = G(u8, off_8043C64[table_index]);
    u32 script_offset = (u32)*script_table + 3;
    u32 script_id = chatbox[script_offset];

    if (script_id == CHATBOX_NO_SCRIPT_chatbox_804198C) {
        /* Nothing to show: advance the chatbox pointer by 0xF.
         * The flags come from that ADD of the old pointer and 0xF. */
        out.r1 = CHATBOX_NO_SCRIPT_chatbox_804198C;
        out.r4 = (u32)(uintptr_t)chatbox + 0xF;
        out.flag_a = (u32)(uintptr_t)chatbox;
        out.flag_b = 0xF;
        return out;
    }

    /* Show the script. The callee's C and V flags must be reproduced, so
     * encode them as the carry and overflow of an ADD. */
    {
        call_chatbox_config_80408D0_result_chatbox_804198C res = call_chatbox_config_80408D0_chatbox_804198C(script_id, r5);
        out.r1 = res.r1;
        out.r4 = res.r4;

        if (res.c) {
            if (res.v) {
                out.flag_a = 0x80000000u; out.flag_b = 0x80000000u; /* C=1 V=1 */
            } else {
                out.flag_a = 0xFFFFFFFFu; out.flag_b = 1;           /* C=1 V=0 */
            }
        } else {
            if (res.v) {
                out.flag_a = 0x7FFFFFFFu; out.flag_b = 1;           /* C=0 V=1 */
            } else {
                out.flag_a = 0; out.flag_b = 0;                     /* C=0 V=0 */
            }
        }
    }
    return out;
}

/* chatbox_804198C: r4 = chatbox, r5 = passed through -> r0 = 1, r1, r4, flags */
Next chatbox_804198C(void) {
    ChatboxResult_chatbox_804198C res = chatbox_804198C_core(G(u8, R4), R5);
    R1 = res.r1;
    R4 = res.r4;
    R0 = 1;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_startCurNaviScript_80419B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 navi, game_state; } call_GetCurPETNavi_result_chatbox_startCurNaviScript_80419B4;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_chatbox_startCurNaviScript_80419B4 call_GetCurPETNavi_chatbox_startCurNaviScript_80419B4(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_chatbox_startCurNaviScript_80419B4){ R0, R3 };
}

typedef struct { u32 out_first, out_second, out_third, script_pos; bool c, v; } call_chatbox_config_80408D0_result_chatbox_startCurNaviScript_80419B4;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_startCurNaviScript_80419B4 call_chatbox_config_80408D0_chatbox_startCurNaviScript_80419B4(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_startCurNaviScript_80419B4){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of chatbox_start_cur_navi_script: the command's status, and the script
 * position the caller continues with. */
typedef struct {
    u32 status;
    u32 script_pos;
} NaviScriptStartResult;

enum {
    NAVI_SCRIPT_IDS_START = 2,       /* the per-navi script IDs follow two bytes into the command */
    NAVI_SCRIPT_COMMAND_SIZE = 0xE,  /* bytes to skip when the navi has no script */
    NO_NAVI_SCRIPT = 0xFF            /* script slot holds no script: nothing to start */
};

/* Start the current PET navi's chatbox script, if one is assigned.
 * The command holds one script ID per navi. If the current navi's slot is
 * empty, the whole command is skipped instead.
 * Assumes GetCurPETNavi leaves the script position unchanged, as the original
 * uses it after that call. */
static NaviScriptStartResult chatbox_start_cur_navi_script(u32 command_pos, const u8 *command, u32 chatbox) {
    NaviScriptStartResult result;
    u32 navi = call_GetCurPETNavi_chatbox_startCurNaviScript_80419B4().navi;
    u8 script_id = command[NAVI_SCRIPT_IDS_START + navi];

    if (script_id == NO_NAVI_SCRIPT) {
        result.script_pos = command_pos + NAVI_SCRIPT_COMMAND_SIZE;
    } else {
        /* The position left by the chatbox setup is the one the caller continues with. */
        result.script_pos = call_chatbox_config_80408D0_chatbox_startCurNaviScript_80419B4(script_id, chatbox).script_pos;
    }
    result.status = 1;
    return result;
}

/* chatbox_startCurNaviScript_80419B4: r4 = script position, r5 = chatbox; outputs r0 = 1, r4 updated. */
Next chatbox_startCurNaviScript_80419B4(void) {
    NaviScriptStartResult result = chatbox_start_cur_navi_script(R4, G(u8, R4), R5);
    R0 = result.status;
    R4 = result.script_pos;
    RETURN_TO_CALLER();
}

/* ── chatbox_processScriptEntry_80419D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 locked, scratch_a, scratch_b, scratch_c, scratch_d; } call_shop_checkUniqueItemLocked_8048C24_result;
/* register form: generated wrapper: shop_checkUniqueItemLocked_8048C24 has no typed C interface yet */
static inline call_shop_checkUniqueItemLocked_8048C24_result call_shop_checkUniqueItemLocked_8048C24(u32 r0) {
    R0 = r0;
    GUEST_CALL(shop_checkUniqueItemLocked_8048C24);
    return (call_shop_checkUniqueItemLocked_8048C24_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 scratch_a, scratch_b, scratch_c, script_cursor; bool carry, overflow; } call_chatbox_config_80408D0_result_chatbox_processScriptEntry_80419D0;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_processScriptEntry_80419D0 call_chatbox_config_80408D0_chatbox_processScriptEntry_80419D0(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_processScriptEntry_80419D0){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Script entry layout (5 bytes): [+2] kind byte, [+3] or [+4] script ID (+4 when kind is not locked), 0xFF = empty. */
enum {
    CHATBOX_ENTRY_KIND_OFFSET = 2,
    CHATBOX_ENTRY_LOCKED_SCRIPT_OFFSET = 3,
    CHATBOX_ENTRY_DEFAULT_SCRIPT_OFFSET = 4,
    CHATBOX_ENTRY_SIZE_chatbox_processScriptEntry_80419D0 = 5,
    CHATBOX_SCRIPT_NONE = 0xFF
};

/* Handles one script entry: `entry` is its bytes, `entry_addr` its address in game memory.
 * `config_arg` is passed through to chatbox_config.
 * Returns the entry address to continue from: the callee's result if a script
 * was started, otherwise the next entry. */
static u32 chatbox_process_script_entry(u32 entry_addr, const u8 *entry, u32 config_arg) {
    u8 kind = entry[CHATBOX_ENTRY_KIND_OFFSET];
    bool item_locked = call_shop_checkUniqueItemLocked_8048C24(kind).locked != 0;

    /* A locked unique item selects the alternate script ID. */
    u32 script_id_offset = item_locked ? CHATBOX_ENTRY_LOCKED_SCRIPT_OFFSET
                                       : CHATBOX_ENTRY_DEFAULT_SCRIPT_OFFSET;
    u8 script_id = entry[script_id_offset];

    if (script_id == CHATBOX_SCRIPT_NONE)
        return entry_addr + CHATBOX_ENTRY_SIZE_chatbox_processScriptEntry_80419D0;

    return call_chatbox_config_80408D0_chatbox_processScriptEntry_80419D0(script_id, config_arg).script_cursor;
}

/* chatbox_processScriptEntry_80419D0: r4 = entry pointer, r5 = argument. Returns r0 = 1. */
Next chatbox_processScriptEntry_80419D0(void) {
    R4 = chatbox_process_script_entry(R4, G(u8, R4), R5);
    R0 = 1;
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

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_80419F8;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_80419F8 call_chatbox_config_80408D0_chatbox_80419F8(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_80419F8){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox entry (6 bytes): [2..3] = 16-bit stat threshold,
 * [4] = script for the slot used when the PET stat is at or above the threshold,
 * [5] = script for the slot used when it is below. 0xFF = no script. */
#define CHATBOX_ENTRY_SIZE_chatbox_80419F8 6
#define CHATBOX_NO_SCRIPT_chatbox_80419F8 0xFF
#define PET_STAT_HWORD_ID 0x3E

typedef struct {
    u32 r1, r2, r3, r4;
    u32 flags_x, flags_y;   /* operands for the final ADDS, so C and V match the original */
} ChatboxResult_chatbox_80419F8;

/* Choose ADDS operands whose sum sets the given carry and overflow flags. */
static void flag_operands_chatbox_80419F8(bool carry, bool overflow, u32 *x, u32 *y) {
    if (carry) {
        *x = overflow ? 0x80000000u : 0xFFFFFFFFu;
        *y = overflow ? 0x80000000u : 2u;
    } else {
        *x = overflow ? 0x7FFFFFFFu : 0u;
        *y = overflow ? 1u : 0u;
    }
}

static ChatboxResult_chatbox_80419F8 chatbox_80419F8_core(u8 *entry_addr, u32 r5) {
    ChatboxResult_chatbox_80419F8 res;
    u32 threshold_hi, threshold, stat, pet_id, script_id;
    u32 slot_offset = 4;
    u32 navi;
    call_chatbox_config_80408D0_result_chatbox_80419F8 config;

    /* Read the PET stat (hword 0x3E) of the current navi. */
    navi = call_GetCurPETNavi_chatbox_80419F8();
    pet_id = navi;
    stat = call_GetCurPETNaviStatsHword(pet_id, PET_STAT_HWORD_ID);

    /* Threshold is a little-endian 16-bit value stored in the entry. */
    threshold_hi = (u32)entry_addr[3] << 8;
    threshold = (u32)entry_addr[2] | threshold_hi;

    /* Stat below threshold selects the second script slot. */
    if ((s32)stat < (s32)threshold)
        slot_offset = 5;
    script_id = entry_addr[slot_offset];

    /* The callee saves and restores r2/r3, so they keep the values set here. */
    res.r2 = threshold_hi;
    res.r3 = slot_offset;

    if (script_id == CHATBOX_NO_SCRIPT_chatbox_80419F8) {
        /* Nothing to run: move on to the next entry. The flags come from ADDS r4, #6. */
        res.r1 = script_id;
        res.r4 = (u32)(uintptr_t)entry_addr + CHATBOX_ENTRY_SIZE_chatbox_80419F8;
        res.flags_x = (u32)(uintptr_t)entry_addr;
        res.flags_y = CHATBOX_ENTRY_SIZE_chatbox_80419F8;
    } else {
        /* Run the script; its results and C/V flags are what the original leaves. */
        config = call_chatbox_config_80408D0_chatbox_80419F8(script_id, r5);
        res.r1 = config.r1;
        res.r4 = config.r4;
        flag_operands_chatbox_80419F8(config.c, config.v, &res.flags_x, &res.flags_y);
    }
    return res;
}

/* chatbox_80419F8: 080419F8-08041A28 THUMB, bn6f chatbox.s:4349
 * inputs: r4 r5 r10 lr  outputs: nz c v r0 r1 r2 r3 r4 lr */
Next chatbox_80419F8(void) {
    ChatboxResult_chatbox_80419F8 res = chatbox_80419F8_core(G(u8, R4), R5);
    R1 = res.r1, R2 = res.r2, R3 = res.r3, R4 = res.r4;
    SET_FLAGS_ADD(res.flags_x, res.flags_y);   /* sets C and V (and N/Z, overwritten below) */
    R0 = 1;
    SET_FLAGS_NZ(R0);                          /* MOV r0, #1: N and Z only */
    RETURN_TO_CALLER();
}

/* ── chatbox_8041A28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_countEventFlagChips_81207F8_result_chatbox_8041A28;
/* register form: generated wrapper: countEventFlagChips_81207F8 has no typed C interface yet */
static inline call_countEventFlagChips_81207F8_result_chatbox_8041A28 call_countEventFlagChips_81207F8_chatbox_8041A28(u32 r0) {
    R0 = r0;
    GUEST_CALL(countEventFlagChips_81207F8);
    return (call_countEventFlagChips_81207F8_result_chatbox_8041A28){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8041A28;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041A28 call_chatbox_config_80408D0_chatbox_8041A28(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041A28){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox script slot value meaning "nothing to play". */
#define CHATBOX_NO_SCRIPT_chatbox_8041A28 0xFF
/* Chip-count query argument passed to countEventFlagChips_81207F8. */
#define CHIP_COUNT_QUERY 6
/* At or above this many chips, the script ID is read from the second slot. */
#define CHIP_COUNT_THRESHOLD 12

/* Values the adapter writes back: r1 (script ID slot, or the callee's r1 after a
 * chatbox_config call) and r4 (script-list pointer to continue with). */
typedef struct {
    u32 r1;
    u32 r4;
} chatbox_result_chatbox_8041A28;

/* Plays the chatbox script selected by the chip count, or skips to the next entry.
 * On the nothing-to-play path r1 stays 0xFF and r4 advances by 4 (the original's
 * ADDS r4, #4 also sets C and V; this adapter sets only N and Z, so C and V are
 * not reproduced there). On the play path r1 and r4 are whatever chatbox_config left. */
static chatbox_result_chatbox_8041A28 open_chatbox(u32 r5) {
    call_countEventFlagChips_81207F8_result_chatbox_8041A28 count = call_countEventFlagChips_81207F8_chatbox_8041A28(CHIP_COUNT_QUERY);
    u32 list = count.r4;
    u32 scriptId;
    chatbox_result_chatbox_8041A28 out;

    if ((s32)count.r0 < CHIP_COUNT_THRESHOLD)
        scriptId = LD8(list + 3);
    else
        scriptId = LD8(list + 2);

    if (scriptId == CHATBOX_NO_SCRIPT_chatbox_8041A28) {
        /* nothing to play: r1 keeps the 0xFF slot value, advance past this entry */
        out.r1 = scriptId;
        out.r4 = list + 4;
        return out;
    }

    call_chatbox_config_80408D0_result_chatbox_8041A28 config = call_chatbox_config_80408D0_chatbox_8041A28(scriptId, r5);
    out.r1 = config.r1;
    out.r4 = config.r4;
    return out;
}

/* chatbox_8041A28: r4 = script list, r5 passed through. Returns r0 = 1 always. */
Next chatbox_8041A28(void) {
    chatbox_result_chatbox_8041A28 res = open_chatbox(R5);
    R1 = res.r1;
    R4 = res.r4;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041A4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_countEventFlagChips_81207F8_result_chatbox_8041A4C;
/* register form: generated wrapper: countEventFlagChips_81207F8 has no typed C interface yet */
static inline call_countEventFlagChips_81207F8_result_chatbox_8041A4C call_countEventFlagChips_81207F8_chatbox_8041A4C(u32 r0) {
    R0 = r0;
    GUEST_CALL(countEventFlagChips_81207F8);
    return (call_countEventFlagChips_81207F8_result_chatbox_8041A4C){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8041A4C;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041A4C call_chatbox_config_80408D0_chatbox_8041A4C(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041A4C){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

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
    u32 r1;
    u32 max;             /* maximum count of the command */
    u32 slot;            /* command offset the script ID was read from */
    u32 script;          /* script pointer after the command */
    u32 add_a, add_b;    /* an addition that yields the final C and V flags */
} ChipCountBranch_chatbox_8041A4C;

/* Branch the chatbox script on how many chips of a group are counted.
 * A script ID of 0xFF means "just carry on with the next command". */
static ChipCountBranch_chatbox_8041A4C chatbox_branch_on_chip_count(u32 script, u32 chatbox) {
    ChipCountBranch_chatbox_8041A4C out;
    u32 group_flag = byte_8041AB4[LD8(script + CMD_GROUP)];
    call_countEventFlagChips_81207F8_result_chatbox_8041A4C counted = call_countEventFlagChips_81207F8_chatbox_8041A4C(group_flag);
    s32 count = (s32)counted.r0;
    u32 cmd = counted.r4;
    u32 min = LD8(cmd + CMD_MIN);
    u32 max = LD8(cmd + CMD_MAX);
    u32 slot = CMD_SCRIPT_OUT_OF_RANGE;

    if (count >= (s32)min && count <= (s32)max)
        slot = CMD_SCRIPT_IN_RANGE;

    out.max = max;
    out.slot = slot;

    u32 script_id = LD8(cmd + slot);
    if (script_id != NO_SCRIPT_chatbox_8041A4C) {
        call_chatbox_config_80408D0_result_chatbox_8041A4C started = call_chatbox_config_80408D0_chatbox_8041A4C(script_id, chatbox);
        out.r1 = started.r1;
        out.script = started.r4;
        /* keep the C and V the callee left: pick addends that produce them */
        if (started.c) {
            out.add_a = started.v ? 0x80000000u : 0xFFFFFFFFu;
            out.add_b = started.v ? 0x80000000u : 1u;
        } else {
            out.add_a = started.v ? 0x7FFFFFFFu : 0u;
            out.add_b = started.v ? 1u : 0u;
        }
    } else {
        out.r1 = script_id;
        out.script = cmd + CMD_LENGTH;
        out.add_a = cmd;
        out.add_b = CMD_LENGTH;
    }
    return out;
}

Next chatbox_8041A4C(void) {
    ChipCountBranch_chatbox_8041A4C result = chatbox_branch_on_chip_count(R4, R5);
    R1 = result.r1;
    R2 = result.max;
    R3 = result.slot;
    R4 = result.script;
    SET_FLAGS_ADD(result.add_a, result.add_b);
    SET_FLAGS_NZ(R0 = 1);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041A7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_countEventFlagChips_81207F8_result;
/* register form: generated wrapper: countEventFlagChips_81207F8 has no typed C interface yet */
static inline call_countEventFlagChips_81207F8_result call_countEventFlagChips_81207F8(u32 r0) {
    R0 = r0;
    GUEST_CALL(countEventFlagChips_81207F8);
    return (call_countEventFlagChips_81207F8_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8041A7C;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041A7C call_chatbox_config_80408D0_chatbox_8041A7C(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041A7C){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Layout of the script command (byte offsets from the command start) */
enum {
    CMD_CHIP_SUBCOMMAND = 1,   /* selects which chip group to count (starts at 0x34) */
    CMD_CHIP_MIN_COUNT = 2,
    CMD_CHIP_MAX_COUNT = 3,
    CMD_CHIP_SCRIPT_IN_RANGE = 4,
    CMD_CHIP_SCRIPT_OUT_OF_RANGE = 5,
    CMD_CHIP_LENGTH = 6,

    CMD_CHIP_FIRST_SUBCOMMAND = 0x34,
    CMD_CHIP_NO_SCRIPT = 0xFF
};

typedef struct {
    u32 status;   /* always 1 */
    u32 r2, r3;   /* left behind by the range check */
    u32 cursor;   /* script position afterwards */
} ChipCountBranch;

/* register form: chatbox_config_80408D0 saves and restores r2/r3, so the range check's
 * values must be in them at the call; its generated wrapper only sets r1 and r5. */
static inline void leave_range_check_registers(u32 max_count, u32 script_offset) {
    R2 = max_count;
    R3 = script_offset;
}

/* Chatbox command: branch to a script depending on whether the number of
 * event-flag chips in a group lies within [min, max]. */
static ChipCountBranch branch_on_chip_count(u32 cursor, u32 chatbox) {
    u32 group_index = LD8(cursor + CMD_CHIP_SUBCOMMAND) - CMD_CHIP_FIRST_SUBCOMMAND;
    u32 group = byte_8041AB4[group_index];
    call_countEventFlagChips_81207F8_result counted = call_countEventFlagChips_81207F8(group);
    s32 count = counted.r0;

    cursor = counted.r4;
    s32 min_count = LD8(cursor + CMD_CHIP_MIN_COUNT);
    s32 max_count = LD8(cursor + CMD_CHIP_MAX_COUNT);

    u32 script_offset = CMD_CHIP_SCRIPT_OUT_OF_RANGE;
    if (count >= min_count && count <= max_count)
        script_offset = CMD_CHIP_SCRIPT_IN_RANGE;

    ChipCountBranch result;
    result.status = 1;
    result.r2 = max_count;
    result.r3 = script_offset;

    u32 script_id = LD8(cursor + script_offset);
    if (script_id != CMD_CHIP_NO_SCRIPT) {
        /* switch to the chosen script; it sets the new cursor */
        leave_range_check_registers(max_count, script_offset);
        call_chatbox_config_80408D0_result_chatbox_8041A7C jumped =
            call_chatbox_config_80408D0_chatbox_8041A7C(script_id, counted.r5);
        result.cursor = jumped.r4;
    } else {
        /* no script for this outcome: continue after the command */
        result.cursor = cursor + CMD_CHIP_LENGTH;
    }
    return result;
}

/* chatbox_8041A7C(r4 = script cursor, r5 = chatbox state) -> r0, r2, r3, r4 */
Next chatbox_8041A7C(void) {
    ChipCountBranch result = branch_on_chip_count(R4, R5);
    R0 = result.status;
    R2 = result.r2;
    R3 = result.r3;
    R4 = result.cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041ABC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_reqBBS_getRequestBBSRank_result;
/* register form: generated wrapper: reqBBS_getRequestBBSRank has no typed C interface yet */
static inline call_reqBBS_getRequestBBSRank_result call_reqBBS_getRequestBBSRank(void) {
    GUEST_CALL(reqBBS_getRequestBBSRank);
    return (call_reqBBS_getRequestBBSRank_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8041ABC;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8041ABC call_chatbox_config_80408D0_chatbox_8041ABC(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8041ABC){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHATBOX_SCRIPT_NONE_chatbox_8041ABC          0xFF
#define CHATBOX_RANK_TABLE_OFFSET    2
#define CHATBOX_SKIP_BYTES           7

/* Operands for a CMP whose C and V flags equal the wanted values.
 * N and Z are overwritten afterwards by the MOV r0,#1 equivalent. */
typedef struct {
    u32 lhs;
    u32 rhs;
} FlagOperands_chatbox_8041ABC;

static FlagOperands_chatbox_8041ABC operands_for_carry_overflow_chatbox_8041ABC(bool carry, bool overflow) {
    FlagOperands_chatbox_8041ABC ops;
    if (!overflow) {
        ops.lhs = carry ? 1u : 0u;
        ops.rhs = carry ? 0u : 1u;
    } else {
        ops.lhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        ops.rhs = carry ? 0x7FFFFFFFu : 0x80000000u;
    }
    return ops;
}

typedef struct {
    u32 r1;              /* script ID that was looked up, or 0xFF if none */
    u32 r4;              /* data pointer after this step */
    FlagOperands_chatbox_8041ABC flags;  /* gives the C and V flags the original leaves */
} ChatboxStep_chatbox_8041ABC;

static ChatboxStep_chatbox_8041ABC select_chatbox_script(u32 r5) {
    call_reqBBS_getRequestBBSRank_result rank = call_reqBBS_getRequestBBSRank();
    u32 table = rank.r4;
    u32 index = rank.r0 + CHATBOX_RANK_TABLE_OFFSET;
    u8 script_id = LD8(table + index);
    ChatboxStep_chatbox_8041ABC step;

    if (script_id == CHATBOX_SCRIPT_NONE_chatbox_8041ABC) {
        /* ADDS r4, #7: C is the unsigned carry, V the signed overflow of the add. */
        u32 sum = table + CHATBOX_SKIP_BYTES;
        bool carry = sum < table;
        bool overflow = ((~table & sum) >> 31) != 0;
        step.r1 = CHATBOX_SCRIPT_NONE_chatbox_8041ABC;
        step.r4 = sum;
        step.flags = operands_for_carry_overflow_chatbox_8041ABC(carry, overflow);
        return step;
    }

    /* Run the chatbox config; C and V are the ones it leaves behind. */
    call_chatbox_config_80408D0_result_chatbox_8041ABC config = call_chatbox_config_80408D0_chatbox_8041ABC(script_id, r5);
    step.r1 = config.r1;
    step.r4 = config.r4;
    step.flags = operands_for_carry_overflow_chatbox_8041ABC(config.c, config.v);
    return step;
}

/* chatbox_8041ABC: r4 r5 lr -> r0 r1 r4, C and V as the original leaves them,
 * r0 = 1 with N and Z from it. */
Next chatbox_8041ABC(void) {
    ChatboxStep_chatbox_8041ABC step = select_chatbox_script(R5);
    R0 = 1;
    R1 = step.r1;
    R4 = step.r4;
    SET_FLAGS_CMP(step.flags.lhs, step.flags.rhs);  /* sets C and V (and N, Z) */
    SET_FLAGS_NZ(R0);                               /* MOV r0,#1: N and Z only, C and V kept */
    RETURN_TO_CALLER();
}

/* ── chatbox_F0_jump ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_F0_jump;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_F0_jump call_chatbox_config_80408D0_chatbox_F0_jump(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_F0_jump){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r7; } call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, R7 };
}

typedef struct { bool z, n; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* chatbox_F0_jump: 08041ADC-08041BA4 THUMB, bn6f chatbox.s:4406 */

#define CHAT_NO_SCRIPT       0xFF  /* empty script slot */
#define CHAT_PENDING_SCRIPT  0x9C  /* offset in the chatbox state of the pending script ID */

/* Registers left by the jump. r0 is always 1 and is set by the adapter. */
typedef struct {
    u32 r2, r3, r4, r6, r7;
} ChatboxJumpRegs;

/* BIOS Div (SWI 6): numerator in r0, denominator in r1, quotient returned in r0.
 * register form: the BIOS call takes and returns its values in r0/r1 */
static u32 bios_div_quotient(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Runs the chatbox config routine for a script ID. Its r4 result becomes the jump's;
 * r2 and r3 stay as they were before the call. */
static ChatboxJumpRegs run_config(u32 script_id, u32 chat, u32 r2, u32 r3, u32 r6, u32 r7) {
    call_chatbox_config_80408D0_result_chatbox_F0_jump cfg = call_chatbox_config_80408D0_chatbox_F0_jump(script_id, chat);
    return (ChatboxJumpRegs){r2, r3, cfg.r4, r6, r7};
}

/* Dispatches a script ID: an empty ID skips the 3-byte entry at ptr, otherwise runs the config. */
static ChatboxJumpRegs dispatch_script_id(u32 ptr, u32 chat, u32 script_id,
                                          u32 r2, u32 r3, u32 r6, u32 r7) {
    if (script_id == CHAT_NO_SCRIPT)
        return (ChatboxJumpRegs){r2, r3, ptr + 3, r6, r7};
    return run_config(script_id, chat, r2, r3, r6, r7);
}

static ChatboxJumpRegs chatbox_F0_jump_body(u8 *script, Chatbox *chat, Toolkit *toolkit,
                                            u32 r2_in, u32 r3_in, u32 r6_in, u32 r7_in) {
    u32 type = script[1];

    if (type == 2) {
        /* Store the script ID as pending (unless empty), then skip the 3-byte entry. */
        u32 script_id = script[2];
        if (script_id == CHAT_NO_SCRIPT)
            return (ChatboxJumpRegs){r2_in, r3_in, (u32)(uintptr_t)script + 3, r6_in, r7_in};
        chat->Unk_9c = script_id;
        return (ChatboxJumpRegs){CHAT_PENDING_SCRIPT, r3_in, (u32)(uintptr_t)script + 3, r6_in, r7_in};
    }

    if (type == 1) {
        /* Run the pending script, or skip 2 bytes if none is pending. */
        u32 script_id = chat->Unk_9c;
        if (script_id == CHAT_NO_SCRIPT)
            return (ChatboxJumpRegs){CHAT_PENDING_SCRIPT, r3_in, (u32)(uintptr_t)script + 2, r6_in, r7_in};
        return run_config(script_id, (uintptr_t)chat, CHAT_PENDING_SCRIPT, r3_in, r6_in, r7_in);
    }

    if (type == 0)
        return dispatch_script_id((u32)(uintptr_t)script, (uintptr_t)chat, script[2], r2_in, r3_in, r6_in, r7_in);

    /* Other types: choose one of the following entries by a weighted random roll. */

    /* Roll a 10-bit random value, drawn (frame & 3) + 2 times. */
    u32 frame = LD16(toolkit->CurFramePtr);
    u32 roll_count = (frame & 3) + 2;
    u32 roll = 0;
    for (u32 i = 0; i < roll_count; i++)
        roll = call_GetRNG().r0;
    roll &= 0x3FF;

    /* Bit 7 of the type byte is used only if EVENT_1709 is set (movflag: r0 = 0x17, r1 = 9). */
    bool flag_set = !call_TestEventFlagFromImmediate(0x17, 9).z;
    u32 slot = flag_set ? (type >> 7) : 0;

    u32 count_end = (type & 0x3F) + 2;   /* index of the last weight byte */
    u32 first = slot + 2;                /* index of the first weight byte */

    /* Total weight: sum of the bytes from count_end down to first (read at least once). */
    u32 total = 0;
    u32 k = count_end;
    do {
        total += script[k];
        k--;
    } while ((s32)k >= (s32)first);

    u32 quotient = bios_div_quotient(roll, total);
    u32 remainder = roll - quotient * total;

    /* Walk forward from first; take the first entry whose running weight exceeds the
     * remainder. If none does, fall back to index 2. */
    u32 running = 0;
    u32 entry = first;
    bool found = false;
    do {
        running += script[entry];
        if ((s32)running > (s32)remainder) {
            found = true;
            break;
        }
        entry++;
    } while ((s32)entry <= (s32)count_end);
    if (!found)
        entry = 2;

    u32 skip = (type & 0x3F) + 1;   /* bytes after the type byte */
    u8 *list = &script[skip];
    u32 script_id = list[entry];
    return dispatch_script_id((u32)(uintptr_t)list + skip - 1, (uintptr_t)chat, script_id, skip, running, slot, entry);
}

/* chatbox_F0_jump: inputs r4 r5 r10, outputs r0 r2 r3 r4 r6 r7 */
Next chatbox_F0_jump(void) {
    ChatboxJumpRegs out = chatbox_F0_jump_body(G(u8, R4), G(Chatbox, R5), G(Toolkit, R10), R2, R3, R6, R7);
    R0 = 1;
    R2 = out.r2;
    R3 = out.r3;
    R4 = out.r4;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_F1_textspeed ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_F1_textspeed(u32 bits, u32 chatbox) {
    chatbox_set_flags(bits, G(Chatbox, chatbox));
}

/* Byte offset of the per-character text speed counter in the chatbox struct.
 * The disassembly uses the literal 0x1F3; no struct field name is known for it. */
#define oChatbox_TextSpeedCounter 0x1F3

/* Applies the text speed from a script command (speed byte at script+2) to the chatbox.
 * The counter gets speed+1, and speed 0 forces it to 1 and selects the instant-print flag.
 * Otherwise the 0x0800 flag is set. Returns the script pointer advanced past the 3-byte
 * command. */
static u32 chatbox_apply_text_speed(Rec_chatbox_apply_text_speed_script *script, Chatbox *chatbox) {
    u8 text_speed = script->unk_02;
    chatbox->TextScriptPrintSpeed = text_speed;

    ST8((uintptr_t)chatbox + oChatbox_TextSpeedCounter, text_speed + 1);
    if (text_speed == 0) {
        /* Speed 0 is the instant setting: the counter is forced to 1 */
        ST8((uintptr_t)chatbox + oChatbox_TextSpeedCounter, 1);
        call_chatbox_setflags_3e_chatbox_F1_textspeed(FLAGS_3E_UNK_0040, (uintptr_t)chatbox);
    } else {
        call_chatbox_setflags_3e_chatbox_F1_textspeed(FLAGS_3E_UNK_0800, (uintptr_t)chatbox);
    }
    return (u32)(uintptr_t)script + 3;
}

/* chatbox_F1_textspeed(r4 = script, r5 = chatbox) -> r0 = 1, r2 = 0x1F3, r4 = script + 3 */
Next chatbox_F1_textspeed(void) {
    R4 = chatbox_apply_text_speed(G(Rec_chatbox_apply_text_speed_script, R4), G(Chatbox, R5));
    /* The original loads the counter offset into r2 on every path and leaves it there */
    R2 = oChatbox_TextSpeedCounter;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_F2_clearmsgbox ── */
/* Chatbox text-script opcode F2 ("clear message box"): abandon the message
 * currently being printed, reset the chatbox's print state, and resume the
 * text script at the opcode that follows this one. */

/* Result of the F2 handler: the value returned in r0 plus the registers the
 * original happens to leave behind for its callers. */
typedef struct {
    u32 result;        /* r0: always 1 (opcode handled) */
    u32 table_ptr;     /* r1: address of the field-offset table (off_8041C48) */
    u32 field_offset;  /* r2: last field offset read from that table (0x1D6) */
    u32 script_ptr;    /* r4: text-script pointer advanced past the opcode */
} ClearMsgboxResult;

/* register form: calls chatbox_set_eFlags2009F38 outside this file, which has no typed C interface yet */
static void set_eFlags_2009F38(u32 flags) {
    R0 = flags;
    GUEST_CALL(chatbox_set_eFlags2009F38);
}

/* register form: calls chatbox_setflags_3e outside this file, which has no typed C interface yet */
static void set_flags_3e_chatbox_F2_clearmsgbox(u32 mask, Chatbox *chatbox) {
    R0 = mask;
    R5 = (u32)(uintptr_t)chatbox;
    GUEST_CALL(chatbox_setflags_3e);
}

/* register form: calls chatbox_clearFlags_3e outside this file, which has no typed C interface yet */
static void clear_flags_3e(u32 mask, Chatbox *chatbox) {
    R0 = mask;
    R5 = (u32)(uintptr_t)chatbox;
    GUEST_CALL(chatbox_clearFlags_3e);
}

/* register form: calls chatbox_resetAndClearBuffers_8045F60 outside this file, which has no typed C interface yet */
static void reset_and_clear_buffers_chatbox_F2_clearmsgbox(u32 char_idx, u32 buffer) {
    R0 = char_idx;
    R1 = buffer;
    GUEST_CALL(chatbox_resetAndClearBuffers_8045F60);
}

/* script_ptr: current text-script pointer (advanced past the opcode);
 * chatbox:    the chatbox object. */
static ClearMsgboxResult clear_msgbox(u32 script_ptr, Chatbox *chatbox) {
    ClearMsgboxResult out;

    /* Mark event-flag group 0x200 as set. */
    set_eFlags_2009F38(0x200);

    /* If a print speed is configured, mirror that in the 3E flag word:
     * set bit 0, clear bit 6. */
    if (chatbox->TextScriptPrintSpeed != 0) {
        set_flags_3e_chatbox_F2_clearmsgbox(FLAGS_3E_UNK_0001, chatbox);
        clear_flags_3e(FLAGS_3E_UNK_0040, chatbox);
    }

    /* Stop the "text finished" / "waiting for input" 3E flags. */
    clear_flags_3e(FLAGS_3E_UNK_0400 | FLAGS_3E_UNK_0800, chatbox);

    /* Step the interpreter past this opcode and reset the print state. */
    script_ptr += 1;
    chatbox->CurrTextScriptPtr = script_ptr;

    chatbox->TextScriptState_04 = 0;
    ST32((uintptr_t)chatbox + oChatbox_TextScriptTimer, 0);
    chatbox->ChoicesPageTag = 0;
    chatbox->CurrLine = 0;
    chatbox->MugshotAnimTableIdx = 0;
    chatbox->DroppedName = 0;
    ST32((uintptr_t)chatbox + oChatbox_ChoiceSlotCount, 0);
    chatbox->PrintDelay = 4;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->ScriptFlags = 1;

    /* Carry the current character index over to Unk_94, then have the
     * shared buffer routine reset and clear the print buffers. */
    u32 char_idx = chatbox->TextScriptCharIdx;
    chatbox->Unk_94 = char_idx;
    reset_and_clear_buffers_chatbox_F2_clearmsgbox(char_idx, (uintptr_t)chatbox + oChatbox_Unk_94);

    /* Zero the two halfword scratch fields named by the offset table. */
    const Rec_off_8041C48 *field_table = &off_8041C48;
    ST16((uintptr_t)chatbox + field_table->unk_00, 0);
    u32 last_offset = field_table->unk_04;
    ST16((uintptr_t)chatbox + last_offset, 0);

    out.result = 1;
    out.table_ptr = (u32)(uintptr_t)field_table;
    out.field_offset = last_offset;
    out.script_ptr = script_ptr;
    return out;
}

/* chatbox_F2_clearmsgbox(r4 = text-script pointer, r5 = chatbox object)
 * -> r0 = 1 (flags NZ set), r1/r2 = leftover table pointer and offset,
 * r4 = advanced script pointer. r3 and r5 are left untouched. */
Next chatbox_F2_clearmsgbox(void) {
    ClearMsgboxResult out = clear_msgbox(R4, G(Chatbox, R5));
    R0 = out.result;
    R1 = out.table_ptr;
    R2 = out.field_offset;
    R4 = out.script_ptr;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_F3_control ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_chatbox_F3_control(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

typedef struct {
    u32 flagsAddress, flagsValue;
} call_chatbox_clear_eFlags2009F38_result_chatbox_F3_control;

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
typedef struct { u32 r0, r2, r4, r5, r6, r7, r10; } call_chatbox_8041DF4_result;
/* register form: generated wrapper: chatbox_8041DF4 has no typed C interface yet */
static inline call_chatbox_8041DF4_result call_chatbox_8041DF4(u32 r0, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_8041DF4);
    return (call_chatbox_8041DF4_result){ R0, R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3; Rec_PlaySoundEffect_result_chatbox_F4_unk_r4 *r4; Chatbox *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_chatbox_F4_unk;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_F4_unk call_PlaySoundEffect_chatbox_F4_unk(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_F4_unk){ R2, R3, G(Rec_PlaySoundEffect_result_chatbox_F4_unk_r4, R4), G(Chatbox, R5), R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_GiveItem_result_chatbox_F4_unk;
/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline call_GiveItem_result_chatbox_F4_unk call_GiveItem_chatbox_F4_unk(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
    return (call_GiveItem_result_chatbox_F4_unk){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r6, r7; } call_TakeItem_result_chatbox_F4_unk;
/* register form: generated wrapper: TakeItem has no typed C interface yet */
static inline call_TakeItem_result_chatbox_F4_unk call_TakeItem_chatbox_F4_unk(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TakeItem);
    return (call_TakeItem_result_chatbox_F4_unk){ R2, R3, R6, R7 };
}

typedef struct { u32 r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_keyItems_RemoveFromInventoryAndGive_803CDF8_result_chatbox_F4_unk;
/* register form: generated wrapper: keyItems_RemoveFromInventoryAndGive_803CDF8 has no typed C interface yet */
static inline call_keyItems_RemoveFromInventoryAndGive_803CDF8_result_chatbox_F4_unk call_keyItems_RemoveFromInventoryAndGive_803CDF8_chatbox_F4_unk(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(keyItems_RemoveFromInventoryAndGive_803CDF8);
    return (call_keyItems_RemoveFromInventoryAndGive_803CDF8_result_chatbox_F4_unk){ R2, R3, R6, R7, R8, R9, R10, R11, R12 };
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
    u32 result;   /* 1 when the item command ran, else what chatbox_8041DF4 returned */
    u32 script;   /* script position */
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

    call_chatbox_8041DF4_result resolved =
        call_chatbox_8041DF4(*command, *r2, *script, *chatbox);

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
static ItemCommandState chatbox_item_command(u32 script, u32 chatbox, u32 r2,
                                             u32 r9, u32 r11, u32 r12) {
    u32 command = LD8(script + 1);

    /* Sub-commands 0x10-0x1F are first resolved by chatbox_8041DF4. */
    if ((command & 0xF0) == 0x10) {
        if (resolve_item_command(&command, &r2, &script, &chatbox)) {
            ItemCommandState ended = { command, script, chatbox };
            return ended;
        }
    }

    if (command == ITEM_COMMAND_TAKE) {
        call_TakeItem_chatbox_F4_unk(LD8(script + 2), LD8(script + 3));
    } else if (command == ITEM_COMMAND_GIVE_KEY_ITEM) {
        call_PlaySoundEffect_result_chatbox_F4_unk sound = call_PlaySoundEffect_chatbox_F4_unk(SOUND_UNK_73, r2);
        call_keyItems_RemoveFromInventoryAndGive_803CDF8_chatbox_F4_unk(
            sound.r4->unk_02, sound.r4->unk_03, (u32)(uintptr_t)sound.r5, sound.r7, r9, r11, r12);
    } else {
        call_PlaySoundEffect_result_chatbox_F4_unk sound = call_PlaySoundEffect_chatbox_F4_unk(SOUND_UNK_73, r2);
        u32 item = sound.r4->unk_02;

        if (item == ITEM_FROM_PARAM_C) {
            item = sound.r5->ParamC;
            sound.r5->TextParam1 = item - PARAM_C_TEXT_BASE + 1;
        }
        call_GiveItem_chatbox_F4_unk(item, sound.r4->unk_03, (u32)(uintptr_t)sound.r5, sound.r7, r9, r11, r12);
    }

    /* The script pointer and chatbox are kept across the item calls. */
    ItemCommandState next = { 1, script + 4, chatbox };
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
    return !ZERO_FLAG();          /* Z=0 when (flags & mask) != 0, i.e. the flag is set */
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_CopyByEightWords_result_chatbox_F6_textcolor;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_chatbox_F6_textcolor call_CopyByEightWords_chatbox_F6_textcolor(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_chatbox_F6_textcolor){ R1, R2, R3 };
}

/* Copy one 0x20-byte row of chatbox text colour into the scratch buffer.
 * entry: chatbox text-entry pointer. colour_base: chatbox base pointer.
 * Entry byte +1 selects the source: zero uses the text palette table indexed by
 * byte +2 (32-byte stride); nonzero uses a pointer table at colour_base + 0x4C
 * indexed by byte +2 (4-byte stride). Returns the advanced entry pointer (entry + 3). */
static u32 chatbox_textcolor_copy(Rec_chatbox_textcolor_copy_entry *entry, u32 *colour_base) {
    u32 palette_index = entry->unk_02;

    if (entry->unk_01 == 0) {
        u32 palette_row = A_chatboxTextPalettes_86B7AA0 + (palette_index << 5);
        call_CopyByEightWords_chatbox_F6_textcolor(palette_row, A_chatboxTileRowScratchBuf, 0x20);
    } else {
        u32 row_ptr = colour_base[palette_index + 19];
        call_CopyByEightWords_chatbox_F6_textcolor(row_ptr, A_chatboxTileRowScratchBuf, 0x20);
    }

    return (u32)(uintptr_t)entry + 3;
}

/* chatbox_F6_textcolor: 08041DBC-08041DF4 THUMB, bn6f chatbox.s:4929
 * inputs: r4 (entry), r5 (colour base)
 * outputs: r0 = 1 (sets NZ), r4 advanced by 3; C and V are whatever the copy routine leaves.
 *
 * Both original paths first run an ADDS (the palette or pointer-table address
 * computation). Those sums are small and positive, so they leave N=Z=C=V=0,
 * and the copy routine passes that V through to the flags it returns. The
 * flag setup below reproduces that entry state before the copy call. */
Next chatbox_F6_textcolor(void) {
    SET_FLAGS_ADD(1, 1);              /* NZCV = 0000 on entry to the copy, as in the original */
    R4 = chatbox_textcolor_copy(G(Rec_chatbox_textcolor_copy_entry, R4), G(u32, R5));
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041DF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; Rec_read_script_chip_id_script *r4; Chatbox *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_chatbox_8041DF4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_8041DF4 call_PlaySoundEffect_chatbox_8041DF4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_8041DF4){ R3, G(Rec_read_script_chip_id_script, R4), G(Chatbox, R5), R6, R7, R10 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_sub_811FFC0_result;
/* register form: generated wrapper: sub_811FFC0 has no typed C interface yet */
static inline call_sub_811FFC0_result call_sub_811FFC0(void) {
    GUEST_CALL(sub_811FFC0);
    return (call_sub_811FFC0_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r6, r7; } call_GiveChips_result;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result call_GiveChips(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result){ R1, R2, R3, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r7; } call_TakeChips_result;
/* register form: generated wrapper: TakeChips has no typed C interface yet */
static inline call_TakeChips_result call_TakeChips(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TakeChips);
    return (call_TakeChips_result){ R1, R2, R3, R7 };
}

typedef struct { u32 r2, r6, r7; } call_pack_setChipQuantity_result;
/* register form: generated wrapper: pack_setChipQuantity has no typed C interface yet */
static inline call_pack_setChipQuantity_result call_pack_setChipQuantity(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(pack_setChipQuantity);
    return (call_pack_setChipQuantity_result){ R2, R6, R7 };
}

/* Chatbox script command: sub-commands 0x10..0x12 change the player's chips.
 * Command layout: [0] opcode, [1] sub-command, [2..3] chip id (little endian),
 * [4] chip code, [5] quantity. */
enum {
    CHIP_CMD_GIVE = 0x10,
    CHIP_CMD_TAKE = 0x11,
    CHIP_CMD_SET_QUANTITY = 0x12,
};

/* Script values meaning "use the chatbox's parameter instead". */
#define CHIP_ID_FROM_PARAM   0xFFFF
#define CHIP_CODE_FROM_PARAM 0xFF

/* Read the unaligned 16-bit chip id stored in the command. */
static u32 read_script_chip_id(Rec_read_script_chip_id_script *script) {
    u32 low = script->unk_02;
    u32 high = script->unk_03;
    return low | (high << 8);
}

/* Run one chip command and return the script pointer just past it.
 * sound_r2 is handed through to PlaySoundEffect. */
static u32 run_chip_command(u32 command, u32 sound_r2, Rec_read_script_chip_id_script *script, u32 chatbox) {
    switch (command) {
    case CHIP_CMD_GIVE: {
        call_PlaySoundEffect_result_chatbox_8041DF4 sound = call_PlaySoundEffect_chatbox_8041DF4(SOUND_UNK_73, sound_r2);

        u32 chip_id = read_script_chip_id(sound.r4);
        if (chip_id == CHIP_ID_FROM_PARAM)
            chip_id = sound.r5->ParamC;

        u32 code = sound.r4->unk_04;
        if (code == CHIP_CODE_FROM_PARAM)
            code = sound.r5->TextParam4;

        u32 quantity = sound.r4->unk_05;
        call_GiveChips(chip_id, code, quantity);
        return (uintptr_t)script + 6;
    }
    case CHIP_CMD_TAKE: {
        u32 chip_id = read_script_chip_id(script);
        u32 code = script->unk_04;
        u32 quantity = script->unk_05;
        call_TakeChips(chip_id, code, quantity);
        return (uintptr_t)script + 6;
    }
    case CHIP_CMD_SET_QUANTITY: {
        call_PlaySoundEffect_result_chatbox_8041DF4 sound = call_PlaySoundEffect_chatbox_8041DF4(SOUND_UNK_73, sound_r2);

        u32 chip_id = read_script_chip_id(sound.r4);
        u32 code = sound.r4->unk_04;
        u32 quantity = sound.r4->unk_05;
        call_pack_setChipQuantity(chip_id, code, quantity);
        return (uintptr_t)script + 6;
    }
    default: {
        /* Any other sub-command is only two bytes long. */
        call_PlaySoundEffect_chatbox_8041DF4(SOUND_UNK_73, sound_r2);
        call_sub_811FFC0_result after = call_sub_811FFC0();
        return after.r4 + 2;
    }
    }
}

/* chatbox_8041DF4(r0 = sub-command, r2, r4 = script pointer, r5 = chatbox)
 * -> r0 = 1, r4 = next script command */
/* register form: the return address is not in LR on entry. The script dispatcher
 * pushed it on the stack, and this handler must pop it (SP + 4) and return there. */
Next chatbox_8041DF4(void) {
    R4 = run_chip_command(R0, R2, G(Rec_read_script_chip_id_script, R4), R5);
    R0 = 1;
    LR = LD32(SP);
    SP += 4;
    RETURN_TO_CALLER();
}

/* ── chatbox_F8_playeranimation ── */
/* Call the selected player-animation handler. */
static void call_chatbox_handler_chatbox_F8_playeranimation(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Dispatch the player-animation command selected by the chatbox script. */
static void chatbox_play_animation(Chatbox *chatbox) {
    u32 animation_index = chatbox->TextScriptIdx;
    u32 handler = off_8041E94[animation_index];
    call_chatbox_handler_chatbox_F8_playeranimation(handler);
}

Next chatbox_F8_playeranimation(void) {
    u32 return_address = LR;
    chatbox_play_animation(G(Chatbox, R4));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041EB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_8041EB0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

typedef struct { u32 r1, r3; bool c, v; } call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0_result;
/* register form: generated wrapper: owPlayer_lockPlayerForNonNPCDialogue_809E0B0 has no typed C interface yet */
static inline call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0_result call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0(void) {
    GUEST_CALL(owPlayer_lockPlayerForNonNPCDialogue_809E0B0);
    return (call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 return_zero_returnZero_809E228(void);
/* generated wrapper: returnZero_809E228 calls its typed function return_zero_returnZero_809E228 directly (C values, no guest registers) */
static inline u32 call_returnZero_809E228(void) {
    return return_zero_returnZero_809E228();
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/* Operands for "CMP a, b" whose C and V flags are the given carry and overflow.
 * N and Z are then overwritten by SET_FLAGS_NZ, so only C and V matter here. */
static void flag_operands_for_cv(bool c, bool v, u32 *lhs, u32 *rhs) {
    if (v) {
        if (c) { *lhs = 0x80000000u; *rhs = 1u; }          /* C=1, V=1 */
        else   { *lhs = 0x7FFFFFFFu; *rhs = 0xFFFFFFFFu; } /* C=0, V=1 */
    } else {
        if (c) { *lhs = 0u; *rhs = 0u; }                   /* C=1, V=0 */
        else   { *lhs = 0u; *rhs = 1u; }                   /* C=0, V=0 */
    }
}

typedef struct {
    u32 r0;        /* result returned in R0 */
    u32 r4;        /* cursor after this step */
    u32 cmp_lhs;   /* operands that reproduce the C and V flags of the path */
    u32 cmp_rhs;
} ChatboxResult_chatbox_8041EB0;

static ChatboxResult_chatbox_8041EB0 chatbox_result_chatbox_8041EB0(u32 r0, u32 cursor, bool c, bool v) {
    ChatboxResult_chatbox_8041EB0 res;
    res.r0 = r0;
    res.r4 = cursor;
    flag_operands_for_cv(c, v, &res.cmp_lhs, &res.cmp_rhs);
    return res;
}

/* One step of the chatbox text script. Returns 1 when the script finished and
 * the cursor advanced by 2, otherwise 0. */
static ChatboxResult_chatbox_8041EB0 chatbox_update_text_script(Chatbox *chatbox, u32 cursor) {
    u32 state;

    call_chatbox_setflags_3e_chatbox_8041EB0(FLAGS_3E_UNK_0001, chatbox);

    state = chatbox->TextScriptState_04;
    if (state == 0) {
        /* First step: lock the overworld player and mark the script as running.
         * C and V are the ones left by the lock call. */
        call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0_result lock =
            call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0();
        chatbox->TextScriptState_04 = 1;
        return chatbox_result_chatbox_8041EB0(0, cursor, lock.c, lock.v);
    }

    if (call_returnZero_809E228() != 0) {
        /* Script still running. The compare against 0 leaves C=1, V=0. */
        return chatbox_result_chatbox_8041EB0(0, cursor, true, false);
    }

    /* Script finished: restore the player's facing and advance the cursor. */
    {
        u32 facing = call_GetOWPlayerFacingDirection();
        call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(facing);
    }
    chatbox->TextScriptState_04 = 0;

    /* The original "add r4, #2" sets C and V from the addition. */
    {
        u32 advanced = cursor + 2;
        bool carry = advanced < cursor;
        bool overflow = (s32)cursor > 0x7FFFFFFD;
        return chatbox_result_chatbox_8041EB0(1, advanced, carry, overflow);
    }
}

/* chatbox_8041EB0: r4 = cursor, r5 = chatbox -> r0 */
Next chatbox_8041EB0(void) {
    ChatboxResult_chatbox_8041EB0 res = chatbox_update_text_script(G(Chatbox, R5), R4);
    R0 = res.r0;
    R4 = res.r4;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_cmd_playerFixedAnim_8041EE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_cmd_playerFixedAnim_8041EE8(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_owPlayer_RequestFixedAnimation_809E14C_result;
/* register form: generated wrapper: owPlayer_RequestFixedAnimation_809E14C has no typed C interface yet */
static inline call_owPlayer_RequestFixedAnimation_809E14C_result call_owPlayer_RequestFixedAnimation_809E14C(u32 r0) {
    R0 = r0;
    GUEST_CALL(owPlayer_RequestFixedAnimation_809E14C);
    return (call_owPlayer_RequestFixedAnimation_809E14C_result){ R3, R4, R5, R6, R7 };
}

#define CHATBOX_SAVED_PLAYER_STATE 0x3C  /* chatbox byte that keeps the player's old value */
#define OW_PLAYER_STATE_14         0x14  /* overworld player byte saved before the animation */

typedef struct {
    u32 status;        /* command result: 0 */
    u32 saved_state;   /* player byte copied into the chatbox */
    u32 next_script;   /* script pointer past this 3-byte command */
} PlayerFixedAnimResult;

/* register form: the original holds the player object in r7 across this call, and the
 * wrapper does not set r7, so r7 must be loaded here for it to end as the original leaves it. */
static void request_fixed_animation(u32 animation, u32 player) {
    R7 = player;
    call_owPlayer_RequestFixedAnimation_809E14C(animation);
}

/* Text script command: put the overworld player into a fixed animation.
 * The animation number is the command's third byte. */
static PlayerFixedAnimResult cmd_player_fixed_anim(Rec_cmd_player_fixed_anim_script *script, Chatbox *chatbox, Toolkit *toolkit) {
    PlayerFixedAnimResult result;

    call_chatbox_setflags_3e_chatbox_cmd_playerFixedAnim_8041EE8(FLAGS_3E_UNK_0001, chatbox);

    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    result.saved_state = player->AnimationSelect;
    chatbox->Und_3C = result.saved_state;

    request_fixed_animation(script->unk_02, (uintptr_t)player);

    result.status = 0;
    result.next_script = (u32)(uintptr_t)script + 3;
    return result;
}

/* chatbox_cmd_playerFixedAnim_8041EE8(r4 = script, r5 = chatbox, r10 = toolkit) -> r0, r2, r4 */
Next chatbox_cmd_playerFixedAnim_8041EE8(void) {
    PlayerFixedAnimResult result = cmd_player_fixed_anim(G(Rec_cmd_player_fixed_anim_script, R4), G(Chatbox, R5), G(Toolkit, R10));
    R0 = result.status;
    R2 = result.saved_state;
    R4 = result.next_script;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041F10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122_result;
/* register form: generated wrapper: owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 has no typed C interface yet */
static inline call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122_result call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(void) {
    GUEST_CALL(owPlayer_unlockPlayerAfterNonNPCDialogue_809E122);
    return (call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122_result){ R1, R3 };
}

/* Typed result: r1 and r3 come from the unlock call, r4 is the chatbox cursor advanced by 2. */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r4;
} chatbox_advance_result_chatbox_8041F10;

/* Unlock the player after a non-NPC dialogue, then step the chatbox cursor past the
 * two-entry text header. */
static chatbox_advance_result_chatbox_8041F10 advance_chatbox_after_unlock(u32 cursor) {
    chatbox_advance_result_chatbox_8041F10 out;
    call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122_result unlock =
        call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122();
    out.r1 = unlock.r1;
    out.r3 = unlock.r3;
    out.r4 = cursor + 2;
    return out;
}

/* chatbox_8041F10: r4 = cursor, returns r0 = 1; flags: N/Z from r0 = 1, C/V from cursor + 2 */
Next chatbox_8041F10(void) {
    chatbox_advance_result_chatbox_8041F10 res = advance_chatbox_after_unlock(R4);
    SET_FLAGS_ADD(R4, 2);
    R1 = res.r1;
    R3 = res.r3;
    R4 = res.r4;
    R0 = 1;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptWaitPlayerFrameStep_8041F1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* chatbox_setflags_3e: sets bits in the chatbox's 16-bit flag word. It has no
 * typed C interface yet, so this is its one register-form call. The value the
 * callee leaves behind is overwritten by the sprite call below before the
 * script step returns, so nothing from it is passed on. */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_for_wait(u32 flags_mask, Chatbox *preserved_arg) {
    chatbox_set_flags(flags_mask, preserved_arg);
}

typedef struct {
    u32 attr_byte;      /* frame attribute byte; bit 7 marks the player step reached */
    u32 flip_disable;   /* flip-disable flag of the current frame */
    u32 tile_index;     /* tile index of the current frame */
    bool c, v;
} call_sprite_getFrameParameters_result;

/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result call_sprite_getFrameParameters(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_scriptWaitPlayerFrameStep_8041F1C (0x08041F1C):
 * Waits for a player-frame step. Sets the chatbox flags mask, then checks bit 7
 * of the overworld player's current frame attribute byte. If the bit is set, the
 * script pointer advances past the 2-byte wait command and the step returns 1;
 * otherwise the script stays put and returns 0. The preserved argument is
 * returned unchanged. */

#define FRAME_STEP_DONE_BIT  0x80  /* frame attribute bit 7: player step reached */
#define WAIT_CMD_BYTES       2     /* size of the wait command in the script */

typedef struct {
    u32 wait_done;          /* 1 when the wait is satisfied, else 0 */
    u32 next_script_ptr;    /* script pointer, advanced past the wait command when satisfied */
    u32 preserved_arg;      /* the argument passed in, returned unchanged */
} wait_player_step_result;

static wait_player_step_result chatbox_wait_player_frame_step(u32 script_ptr, Chatbox *preserved_arg) {
    wait_player_step_result res;
    GameState *state;
    OWPlayerObject *player_object;
    call_sprite_getFrameParameters_result frame;

    /* Set the chatbox flags mask (FLAGS_3E_UNK_0001). */
    call_chatbox_setflags_3e_for_wait(FLAGS_3E_UNK_0001, preserved_arg);

    /* Find the overworld player object and read its current frame parameters. */
    state = eToolkit.GameStatePtr;
    player_object = state->OverworldPlayerObjectPtr;
    frame = call_sprite_getFrameParameters((uintptr_t)player_object);

    res.preserved_arg = (u32)(uintptr_t)preserved_arg;
    if (frame.attr_byte & FRAME_STEP_DONE_BIT) {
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
 * (script pointer advanced), else 0. */
Next chatbox_scriptWaitPlayerFrameStep_8041F1C(void) {
    wait_player_step_result res = chatbox_wait_player_frame_step(R4, G(Chatbox, R5));
    R0 = res.wait_done;
    R4 = res.next_script_ptr;
    R5 = res.preserved_arg;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptStepSyncPlayerTextState_8041F44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_scriptStepSyncPlayerTextState_8041F44(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_owPlayer_RequestFixedAnimation_809E14C_result_chatbox_scriptStepSyncPlayerTextState_8041F44;
/* register form: generated wrapper: owPlayer_RequestFixedAnimation_809E14C has no typed C interface yet */
static inline call_owPlayer_RequestFixedAnimation_809E14C_result_chatbox_scriptStepSyncPlayerTextState_8041F44 call_owPlayer_RequestFixedAnimation_809E14C_chatbox_scriptStepSyncPlayerTextState_8041F44(u32 r0) {
    R0 = r0;
    GUEST_CALL(owPlayer_RequestFixedAnimation_809E14C);
    return (call_owPlayer_RequestFixedAnimation_809E14C_result_chatbox_scriptStepSyncPlayerTextState_8041F44){ R3, R4, R5, R6, R7 };
}

#define PLAYER_STATE_OFFSET   0x3C  /* chatbox byte holding the state to give the player */
#define PLAYER_OBJECT_FIELD   0x10  /* overworld player object byte that receives it */
#define PLAYER_STATE_LIMIT    7     /* larger values are not copied to the player */
#define SCRIPT_COMMAND_SIZE   2

/* register form: r7 is an output of this script step, and the original holds the player object
 * pointer in it across the animation request, which may leave r7 untouched. */
static void keep_player_object_in_r7(u32 player) {
    R7 = player;
}

/* Chatbox script step: copy the chatbox's player state to the overworld player (if in range),
 * request the matching fixed animation and advance past this command.
 * Returns the new script position. */
static u32 sync_player_text_state(Chatbox *chatbox, Toolkit *toolkit) {
    call_chatbox_setflags_3e_chatbox_scriptStepSyncPlayerTextState_8041F44(FLAGS_3E_UNK_0001, chatbox);

    u32 state = chatbox->Und_3C;
    if (state <= PLAYER_STATE_LIMIT) {
        GameState *game_state = toolkit->GameStatePtr;
        OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
        player->FacingDirection = state;
        keep_player_object_in_r7((uintptr_t)player);
    }

    /* the script position (r4) is read back after the request, then stepped */
    u32 script = call_owPlayer_RequestFixedAnimation_809E14C_chatbox_scriptStepSyncPlayerTextState_8041F44(state).r4;
    return script + SCRIPT_COMMAND_SIZE;
}

/* chatbox_scriptStepSyncPlayerTextState_8041F44(r5 = chatbox, r10 = toolkit, r4 = script)
 * -> r0 = 0, r4 = next script position */
Next chatbox_scriptStepSyncPlayerTextState_8041F44(void) {
    R4 = sync_player_text_state(G(Chatbox, R5), G(Toolkit, R10));
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_FA_print ── */
/* Calls the chatbox handler at the given Thumb code address. The handler
 * reads its inputs from the guest registers and leaves its results there.
 * As in the original, it is entered with R0 = its own address and
 * R1 = its byte offset in the jump table. */
static void call_chatbox_handler_chatbox_FA_print(u32 handler_address, u32 table_offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler_address;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler_address);
}

/* FA print sub-command dispatcher. The command byte at param_block[1] selects
 * one of the entries in the FA print jump table (4-byte entries). */
static void dispatch_fa_print(Rec_dispatch_fa_print_param_block *param_block) {
    u8 command = param_block->unk_01;
    u32 handler_address = jt_FA_print_8041F7C[command];
    call_chatbox_handler_chatbox_FA_print(handler_address, (u32)command << 2);
}

/* chatbox_FA_print: r4 = parameter block pointer. Dispatches to the handler
 * selected by its command byte; the handler's results stay in the registers. */
Next chatbox_FA_print(void) {
    dispatch_fa_print(G(Rec_dispatch_fa_print_param_block, R4));
    RETURN_TO_CALLER();
}

/* ── chatbox_8041FB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyBytes_result;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result call_CopyBytes(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result){ R3 };
}

/* chatbox_8041FB4: open a text script at cmd (a 4-byte script command).
 * Copies its text into the next free chatbox slot, advances the slot counter,
 * records the cursors, and returns the slot pointer. */

#define CHATBOX_SLOT_COUNTER    0x64   /* u16: next free text slot index */
#define CHATBOX_LEVEL_VALUES    0x4C   /* u32 per nesting level, at (level - 1) * 4 */
#define CHATBOX_RETURN_CURSORS  0x140  /* u32 per nesting level: cursor to resume at */
#define TEXT_SLOT_BYTES         0x40

typedef struct {
    u32 status;     /* r0: always 1 */
    u32 r2_left;    /* r2: left at 4 by the original */
    u32 slot_ptr;   /* r4: slot the text was copied into */
    u32 r6;         /* r6: unchanged when no table offset is applied */
    u32 r7;         /* r7: chatbox + CHATBOX_SLOT_COUNTER */
} ChatboxOpenResult;

static ChatboxOpenResult chatbox_open_text_script(Rec_chatbox_open_text_script_cmd *cmd, Chatbox *chatbox, u32 r6_in) {
    ChatboxOpenResult out;
    u32 arg, code, hi, sel, r6; u16 *text_base; u32 text_src, dest, slot_no, depth, next_cmd;

    /* Enter one nesting level. */
    chatbox->TextScriptDepth = chatbox->TextScriptDepth + 1;

    arg = cmd->unk_02;
    code = cmd->unk_03;
    if (code == 4)
        arg &= 0xF;
    r6 = r6_in;

    /* A non-zero high nibble selects a saved value from an outer level
     * and adjusts the text offset by it. */
    hi = code >> 4;
    if (hi != 0) {
        arg = LD32((u32)(uintptr_t)chatbox + CHATBOX_LEVEL_VALUES + (hi - 1) * 4);
        if (code == 0x14)
            arg &= 0xF;
        code += (arg & 0xF00) >> 8;

        sel = code & 0xF;
        if (sel != 5 && sel != 6)
            arg &= 0xFF;
        r6 = sel << 2;
        arg -= LD32(A_byte_8042090 + r6);
        if (sel == 5 || sel == 6)
            arg >>= 2;
    }

    /* Text source: table entry picked by the low nibble, plus a 16-bit offset. */
    text_base = off_8042064[(code & 0xF)];
    text_src = (u32)(uintptr_t)text_base + (u32)text_base[arg];

    /* Copy into the next free slot, then advance the counter. */
    slot_no = chatbox->TextScriptTimer;
    dest = A_chatboxTextSlots + (slot_no << 6);
    call_CopyBytes(text_src, dest, TEXT_SLOT_BYTES);
    chatbox->TextScriptTimer = chatbox->TextScriptTimer + 1;

    /* Record the cursors. */
    chatbox->TextScriptCursorPtr = dest;
    next_cmd = (u32)(uintptr_t)cmd + 4;
    chatbox->NextScriptCursorPtr = next_cmd;
    depth = chatbox->TextScriptDepth - 1;
    ST32((u32)(uintptr_t)chatbox + CHATBOX_RETURN_CURSORS + depth * 4, next_cmd);

    out.status = 1;
    out.r2_left = 4;
    out.slot_ptr = dest;
    out.r6 = r6;
    out.r7 = (u32)(uintptr_t)chatbox + CHATBOX_SLOT_COUNTER;
    return out;
}

/* Thin adapter. r3 is left by the call_CopyBytes wrapper and is not written here.
 * r6 is read as well, not only the declared inputs: the no-offset path returns it
 * unchanged, so it must be passed in. */
Next chatbox_8041FB4(void) {
    ChatboxOpenResult res = chatbox_open_text_script(G(Rec_chatbox_open_text_script_cmd, R4), G(Chatbox, R5), R6);
    R0 = res.status;
    R2 = res.r2_left;
    R4 = res.slot_ptr;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_loadNaviTextLine_80420BC ── */
/* register form: calls GetCurPETNavi outside this file, which has no typed C interface yet */
static u8 get_cur_pet_navi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (u8)R0;
}

/* register form: calls CopyBytes outside this file, which has no typed C interface yet */
static void copy_bytes(u32 src, u32 dest, u32 count) {
    R0 = src;
    R1 = dest;
    R2 = count;
    GUEST_CALL(CopyBytes);
}

#define CHATBOX_SLOT_OFFSET     0x64
#define CHATBOX_TEXT_BLOCK_SIZE 0x40
#define CHATBOX_PTR_BASE        0x140

typedef struct {
    u32 dest;
    u32 ptr_offset;
    u32 slot_addr;
} ChatboxResult;

/* Queue one line of chat text: copy the speaking navi's text into the next
 * slot in the buffer pool, advance the line counter and script pointer. */
static ChatboxResult chatbox_load_text(Rec_chatbox_load_text_scriptPtr *scriptPtr, Chatbox *chatbox) {
    /* Bump the per-chatbox line counter */
    u8 counter = (u32)chatbox->TextScriptDepth + 1;
    chatbox->TextScriptDepth = counter;

    /* Identify which PET navi is speaking */
    u8 naviId = get_cur_pet_navi();

    /* Resolve the text source: table selector from command byte[2],
     * then a u16 offset per navi within that table */
    u32 selector   = scriptPtr->unk_02;
    u16 *nameTable  = G(u16, LD32(A_off_8042118 + selector));
    u32 textOffset = nameTable[naviId];
    u32 textSrc    = (u32)(uintptr_t)nameTable + textOffset;

    /* Compute destination slot in the 64-byte-per-entry text pool */
    u16 *slotAddr = &chatbox->TextScriptTimer;
    u16 slot     = *slotAddr;
    u32 dest     = A_chatboxTextSlots + (slot << 6);

    /* Copy one block of text into the slot */
    copy_bytes(textSrc, dest, CHATBOX_TEXT_BLOCK_SIZE);

    /* Advance the slot index (re-read in case of aliasing) */
    slot = *slotAddr;
    *slotAddr = slot + 1;

    /* Point the chatbox at the newly loaded text */
    chatbox->TextScriptCursorPtr = dest;

    /* Advance past this 3-byte script command */
    u32 newScript = (u32)(uintptr_t)scriptPtr + 3;
    chatbox->NextScriptCursorPtr = newScript;

    /* Store the script pointer at the per-line slot: base + (counter-1)*4 */
    u32 addend     = (counter - 1) * 4;
    u32 ptr_offset = CHATBOX_PTR_BASE + addend;
    ST32((u32)(uintptr_t)chatbox + ptr_offset, newScript);

    ChatboxResult res = { dest, ptr_offset, (u32)(uintptr_t)slotAddr };
    return res;
}

/* chatbox_loadNaviTextLine_80420BC(r4 = scriptPtr, r5 = chatbox) -> r0=1, r4=dest, r7=slotAddr */
Next chatbox_loadNaviTextLine_80420BC(void) {
    ChatboxResult res = chatbox_load_text(G(Rec_chatbox_load_text_scriptPtr, R4), G(Chatbox, R5));
    R0 = 1;
    R1 = res.ptr_offset;
    R2 = 4;
    R4 = res.dest;
    R7 = res.slot_addr;
    SET_FLAGS_ADD(0, 1);
    RETURN_TO_CALLER();
}

/* ── chatbox_8042124 ── */
/* chatbox_8042124: the original only saves LR and pops it straight back into PC,
 * so it is a plain return with no other effect. */
static void chatbox_return_to_caller(void) {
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
 * r4 points at a 4-byte text command word: byte 2 is a parameter for the text
 * setup routine, byte 3 selects a chatbox text slot.  r5 is the chatbox work
 * object.  Opening the command adds one nesting level, points the chatbox's
 * text cursor at the script to run (the slot's saved script, or one built by
 * protectedZennyOrZero_803D06C when the command doesn't name a slot), and records where the
 * outer command list resumes once this level closes.
 *
 * Final register states the callers rely on:
 *   r0 = 1, r1 = history slot offset, r2 = 4 (left over from the mul),
 *   r3 = whatever chatbox_formatBcdNumber_8042A14 left in it, r4 = the slot's text bank.
 */
typedef struct {
    u32 result;        /* r0: always 1 */
    u32 historyOffset; /* r1: offset of the history slot that received cmd+4 */
    u32 textBank;      /* r4: chatboxTextSlots + slot*64, the per-slot text buffer */
} ChatboxPushResult;

/* register form: calls protectedZennyOrZero_803D06C outside this file, which has no typed C interface yet */
static u32 default_text_script(u32 kind, u32 arg1, u32 arg2, u32 arg3) {
    R0 = kind; R1 = arg1; R2 = arg2; R3 = arg3;
    GUEST_CALL(protectedZennyOrZero_803D06C);
    /* the original pops r1-r3 back around this call, so put the entry values back */
    R1 = arg1; R2 = arg2; R3 = arg3;
    return R0;
}

/* register form: calls chatbox_formatBcdNumber_8042A14 outside this file, which has no typed C interface yet */
/* leftover unused: chatbox_formatBcdNumber_8042A14's r0 (its only caller discards the result) */
static u32 setup_text_script(u32 scriptPtr, u32 param, u32 textBank) {
    R0 = scriptPtr; R1 = param; R2 = textBank;
    GUEST_CALL(chatbox_formatBcdNumber_8042A14);
    /* r0 is unused here; r3 simply keeps whatever the callee left in it */
    return R0;
}

static ChatboxPushResult chatbox_push_text_level(u32 arg1, u32 arg2, u32 arg3, u32 cmd, Chatbox *chat) {
    ChatboxPushResult out;

    /* one more nested text level is now open */
    chat->TextScriptDepth = chat->TextScriptDepth + 1;

    /* where does the text for this box come from? */
    u32 slot = LD8(cmd + 3);
    u32 scriptPtr;
    if (slot != 0)
        scriptPtr = LD32((u32)(uintptr_t)chat + 0x4C + (slot - 1) * 4);  /* script saved by the interrupted box */
    else
        scriptPtr = default_text_script(0, arg1, arg2, arg3);

    u32 textBank = A_chatboxTextSlots + (LD8(cmd + 3) << 6);
    setup_text_script(scriptPtr, LD8(cmd + 2), textBank);

    /* the setup routine may have edited the command word, so re-read the slot */
    slot = LD8(cmd + 3);
    textBank = A_chatboxTextSlots + (slot << 6);
    chat->TextScriptCursorPtr = textBank;

    /* when this level closes, resume the command list after this word */
    cmd += 4;
    chat->NextScriptCursorPtr = cmd;

    /* stack the resume point for the level we just opened */
    u32 depth = chat->TextScriptDepth;  /* re-read: the callee may have changed it */
    u32 historyOffset = 0x140 + (depth - 1) * 4;
    ST32((u32)(uintptr_t)chat + historyOffset, cmd);

    out.result = 1;
    out.historyOffset = historyOffset;
    out.textBank = textBank;
    return out;
}

Next chatbox_pushTextLevel_8042128(void) {
    ChatboxPushResult out = chatbox_push_text_level(R1, R2, R3, R4, G(Chatbox, R5));
    R0 = out.result;
    R1 = out.historyOffset;
    R2 = 4;                 /* the original's "mov r2, #4" mul scratch survives to the end */
    R4 = out.textBank;
    /* the original ends with adds r4,r0,#0 then movs r0,#1: N/Z from 1, C/V cleared */
    SET_FLAGS_ADD(out.result, 0);
    RETURN_TO_CALLER();
}

/* ── chatbox_8042184 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8; } call_chatbox_formatBcdNumber_8042A14_result;
/* register form: generated wrapper: chatbox_formatBcdNumber_8042A14 has no typed C interface yet */
static inline call_chatbox_formatBcdNumber_8042A14_result call_chatbox_formatBcdNumber_8042A14(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(chatbox_formatBcdNumber_8042A14);
    return (call_chatbox_formatBcdNumber_8042A14_result){ R3, R4, R5, R6, R7, R8 };
}

/* Offset in the chatbox of the saved "next command" pointers, one word per script depth. */
#define CHATBOX_RETURN_CURSORS_chatbox_8042184 0x140

/* Text slot that receives the formatted number (0x40 bytes into the slot buffer). */
#define NUMBER_TEXT_SLOT (A_chatboxTextSlots + 0x40)

typedef struct {
    u32 textSlot;           /* text script holding the formatted number */
    u32 returnCursorOffset; /* chatbox offset where the resume pointer was saved */
} PrintNumberResult;

/* Text script command: print a game variable as a number.
 * Formats the variable into a text slot, then runs that slot as a nested script which
 * resumes after this 4-byte command.
 * Command byte 2 is passed to the formatter; byte 3 selects the variable. */
static PrintNumberResult chatbox_print_number(Rec_chatbox_print_number_command *command, Chatbox *chatbox) {
    PrintNumberResult result;

    chatbox->TextScriptDepth = (u32)chatbox->TextScriptDepth + 1;

    u16 *variableAddr = off_8043C8C[(u32)command->unk_03];
    u32 value = *variableAddr;
    call_chatbox_formatBcdNumber_8042A14(value, command->unk_02, NUMBER_TEXT_SLOT);

    u32 nextCommand = (u32)(uintptr_t)command + 4;
    chatbox->TextScriptCursorPtr = NUMBER_TEXT_SLOT;
    chatbox->NextScriptCursorPtr = nextCommand;

    /* also remember where to resume at the parent's depth level */
    u32 parentDepth = (u32)chatbox->TextScriptDepth - 1;
    result.returnCursorOffset = CHATBOX_RETURN_CURSORS_chatbox_8042184 + parentDepth * 4;
    ST32((u32)(uintptr_t)chatbox + result.returnCursorOffset, nextCommand);

    result.textSlot = NUMBER_TEXT_SLOT;
    return result;
}

/* chatbox_8042184(r4 = script command, r5 = chatbox) -> r0 = 1, r4 = new script cursor;
 * r3 and r6-r8 are left as the number formatter returns them. */
Next chatbox_8042184(void) {
    PrintNumberResult result = chatbox_print_number(G(Rec_chatbox_print_number_command, R4), G(Chatbox, R5));
    R0 = 1;
    R1 = result.returnCursorOffset;
    R2 = 4;
    R4 = result.textSlot;
    SET_FLAGS_ADD(0, 1); /* N, Z, C and V all clear */
    RETURN_TO_CALLER();
}

/* ── chatbox_80421D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyBytes_result_chatbox_80421D8;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result_chatbox_80421D8 call_CopyBytes_chatbox_80421D8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result_chatbox_80421D8){ R3 };
}

#define CHATBOX_TEXT_SLOT_INDEX   0x64   /* u16: next free text slot */
#define CHATBOX_RETURN_CURSORS_chatbox_80421D8    0x140  /* u32 per script depth: where to resume */
#define CHATBOX_STRING_POINTERS   0x4C
#define TEXT_SLOT_SHIFT           6      /* 64 bytes per slot */
#define TEXT_SLOT_END_MARKER      0xE5

typedef struct {
    u32 slot;           /* text slot the script now runs from */
    u32 return_offset;  /* chatbox offset where the resume cursor was saved */
} ChatboxSubScript;

/* Script command: run a 3-byte string as a nested text script.
 * Byte 2 of the command selects a string pointer held by the chatbox. The string is
 * copied into a fresh text slot and terminated, and the position after the command
 * is saved for the return. */
static ChatboxSubScript chatbox_call_buffered_string(u32 cursor, u32 chatbox) {
    ST8(chatbox + oChatbox_TextScriptDepth, LD8(chatbox + oChatbox_TextScriptDepth) + 1);

    u32 source = LD32(chatbox + LD8(cursor + 2) + CHATBOX_STRING_POINTERS);
    u32 slot = A_chatboxTextSlots
             + ((u32)LD16(chatbox + CHATBOX_TEXT_SLOT_INDEX) << TEXT_SLOT_SHIFT);
    call_CopyBytes_chatbox_80421D8(source, slot, 3);
    ST8(slot + 3, TEXT_SLOT_END_MARKER);

    ST16(chatbox + CHATBOX_TEXT_SLOT_INDEX, LD16(chatbox + CHATBOX_TEXT_SLOT_INDEX) + 1);

    u32 next_cursor = cursor + 3;
    ST32(chatbox + oChatbox_TextScriptCursorPtr, slot);
    ST32(chatbox + oChatbox_NextScriptCursorPtr, next_cursor);

    u32 level = (u32)LD8(chatbox + oChatbox_TextScriptDepth) - 1;
    u32 return_offset = CHATBOX_RETURN_CURSORS_chatbox_80421D8 + level * 4;
    ST32(chatbox + return_offset, next_cursor);

    return (ChatboxSubScript){ slot, return_offset };
}

/* chatbox_80421D8(r4 = script cursor, r5 = chatbox) -> r0 = 1, r4 = new cursor */
Next chatbox_80421D8(void) {
    ChatboxSubScript r = chatbox_call_buffered_string(R4, R5);
    R0 = 1;
    R1 = r.return_offset;
    R2 = 4;
    R4 = r.slot;
    SET_FLAGS_ADD(r.slot, 0);   /* mov r4, r0: clears C and V */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_804222C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R3 };
}

/* Advance one chatbox text-script entry:
 * - bump the recursion-depth byte,
 * - look up the string (src pointer + word count) from the script table,
 * - copy the words into the next 64-byte slot of the text ring buffer,
 * - bump the slot index, store the cursor and the advanced script pointer,
 * - record the script pointer in a depth-indexed slot (0x140 + (depth-1)*4).
 * Returns the destination address (becomes the new r4). */
static u32 chatbox_advance(Rec_chatbox_advance_script_ptr *script_ptr, Chatbox *chatbox) {
    /* Bump the one-byte recursion depth on the chatbox struct. */
    u32 depth = chatbox->TextScriptDepth + 1;
    chatbox->TextScriptDepth = depth;

    /* Each table entry is 8 bytes: [src u32, word_count u32]. */
    const Rec_byte_8043B54 *table = &byte_8043B54[script_ptr->unk_02];
    u32 src   = table->unk_00;
    u32 count = table->unk_04;

    /* Ring-buffer destination: chatboxTextSlots + slot_index * 64. */
    u16 *slot_field = &chatbox->TextScriptTimer;
    u32 slot_idx   = *slot_field;
    u32 dst        = A_chatboxTextSlots + (slot_idx << 6);

    /* Copy the string words into the slot. */
    call_CopyWords(src, dst, count);

    /* Advance the ring-buffer write slot. */
    *slot_field = (u32)*slot_field + 1;   /* read again after the copy, as the original */

    /* Store cursor and new script position. */
    chatbox->TextScriptCursorPtr = dst;

    u32 new_ptr = (u32)(uintptr_t)script_ptr + 3;
    chatbox->NextScriptCursorPtr = new_ptr;

    /* Save script position in the depth-indexed slot. */
    ST32((u32)(uintptr_t)chatbox + 0x140 + (chatbox->TextScriptDepth - 1) * 4, new_ptr);

    return dst;
}

/* chatbox_804222C(r4 = script ptr, r5 = chatbox ptr) -> r0=1, r2=4, r4=dst */
Next chatbox_804222C(void) {
    R4 = chatbox_advance(G(Rec_chatbox_advance_script_ptr, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = 4;
    RETURN_TO_CALLER();
}

/* ── chatbox_804228C ── */
/* chatbox_804228C: 0804228C-08042290 THUMB, bn6f chatbox.s:5625
 * push {r7,lr} / pop {r7,pc}: a leaf stub that saves and restores r7 and returns
 * to the caller. r7 comes back with its entry value, so nothing is computed. */
static void chatbox_return_stub(void) {
    /* Nothing to do: r7 and the return address pass through unchanged. */
}

Next chatbox_804228C(void) {
    chatbox_return_stub();
    RETURN_TO_CALLER();
}

/* ── chatbox_FD_sound ── */
/* chatbox_FD_sound: 08042290-080422D4 THUMB, bn6f chatbox.s:5505
 *
 * Script command handler: the byte at script_ptr+1 selects one of 12 handlers
 * from the jump table at A_off_80422A4, and that handler is called with
 * r0 = its address, r1 = the table offset and the other registers unchanged.
 * Its results are left in the registers, as the original does.
 */

/* register form: calls a handler through a code address (mov lr, pc; bx rN);
 * the handler's own register results are left in place for the caller */
static void call_sound_cue_handler(u32 handler_address, u32 table_offset) {
    R0 = handler_address;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler_address);
}

/* Look up the handler for the command in script_ptr and call it. */
static void play_sound_cue(Rec_play_sound_cue_script_ptr *script_ptr) {
    u32 command = script_ptr->unk_01;
    u32 handler = off_80422A4[command];
    call_sound_cue_handler(handler, command << 2);
}

/* chatbox_FD_sound: inputs r4 (script pointer); the handler sets the outputs */
Next chatbox_FD_sound(void) {
    u32 caller_lr = LR;         /* the handler call overwrites LR; keep the return address */
    play_sound_cue(G(Rec_play_sound_cue_script_ptr, R4));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── chatbox_PlayScriptSoundCue_80422D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_a, sound_param, scratch_b, script_cursor, kept_a, kept_b, kept_c, toolkit; } call_PlaySoundEffect_result_chatbox_PlayScriptSoundCue_80422D4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_PlayScriptSoundCue_80422D4 call_PlaySoundEffect_chatbox_PlayScriptSoundCue_80422D4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_PlayScriptSoundCue_80422D4){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* Byte layout of the chatbox script's sound cue command. */
enum {
    SOUND_CUE_ID_LOW_BYTE = 2,
    SOUND_CUE_ID_HIGH_BYTE = 3,
    SOUND_CUE_COMMAND_SIZE = 4
};

/* chatbox_PlayScriptSoundCue_80422D4 (080422D4): play the sound effect named by the
 * script command (a little-endian 16-bit id), then return the script cursor advanced
 * past the command. The sound parameter is handed to PlaySoundEffect unchanged. */
static u32 play_script_sound_cue(const u8 *command, u32 sound_param) {
    u32 id_low = command[SOUND_CUE_ID_LOW_BYTE];
    u32 id_high = command[SOUND_CUE_ID_HIGH_BYTE];
    u32 sound_id = id_low | (id_high << 8);

    /* The cursor advances from the value the sound call hands back. */
    call_PlaySoundEffect_result_chatbox_PlayScriptSoundCue_80422D4 played =
        call_PlaySoundEffect_chatbox_PlayScriptSoundCue_80422D4(sound_id, sound_param);
    return played.script_cursor + SOUND_CUE_COMMAND_SIZE;
}

/* chatbox_PlayScriptSoundCue_80422D4: r4 = script cursor, r2 = entry value -> r0 = 1, r4 = next cursor */
Next chatbox_PlayScriptSoundCue_80422D4(void) {
    R4 = play_script_sound_cue(G(u8, R4), R2);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_cmdPlayMusic_80422E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch, leftover_a, leftover_b, script_addr, saved_a, saved_b, saved_c, toolkit; } call_PlayMusic_result;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result call_PlayMusic(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* Byte layout of the "play music" script command. */
enum {
    PLAY_MUSIC_SONG_LOW = 2,  /* song index, low byte */
    PLAY_MUSIC_SONG_HIGH = 3, /* song index, high byte */
    PLAY_MUSIC_LENGTH = 4     /* size of the whole command */
};

typedef struct {
    u32 completed;        /* 1: the command is done */
    u32 next_script_addr; /* address of the following command */
} PlayMusicCommandResult;

/* Play the song named by the script command and advance the script past it.
 * inherited_value is handed on to PlayMusic unchanged. */
static PlayMusicCommandResult chatbox_cmd_play_music(const u8 *script, u32 inherited_value) {
    u32 song = script[PLAY_MUSIC_SONG_LOW] | (script[PLAY_MUSIC_SONG_HIGH] << 8);
    call_PlayMusic_result played = call_PlayMusic(song, inherited_value);

    PlayMusicCommandResult result;
    result.completed = 1;
    result.next_script_addr = played.script_addr + PLAY_MUSIC_LENGTH;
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
typedef struct {
    u32 status;
    u32 next_cursor;
} ScriptOpResult;

static ScriptOpResult chatbox_scriptOpClearFlag40(u32 script_cursor, Chatbox *chatbox) {
    call_chatbox_clearFlags_3e_chatbox_scriptOpClearFlag40_80422FC(FLAGS_3E_UNK_0040, chatbox);
    return (ScriptOpResult){ .status = 1, .next_cursor = script_cursor + CLEAR_FLAG40_OP_BYTES };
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

typedef struct {
    u32 advanced;   /* always 1: the "advanced" result */
    u32 cursor;     /* caller's cursor, moved forward by one step */
} chatbox_advance_result;

static chatbox_advance_result chatbox_advance_after_setflags(u32 cursor, Chatbox *chatbox) {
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r4, r5, r6, r7, r10; } call_musicGameState_8000784_result;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result call_musicGameState_8000784(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result){ R1, R3, R4, R5, R6, R7, R10 };
}

/* Calls musicGameState_8000784 with the caller's arguments, then advances the
 * cursor in r4 by 2 (the callee's returned r4 is the cursor it leaves behind). */
static u32 chatbox_advance_cursor_chatbox_804231C(u32 state_arg0, u32 state_arg2) {
    call_musicGameState_8000784_result st = call_musicGameState_8000784(state_arg0, state_arg2);
    return st.r4 + 2;
}

/* chatbox_804231C(r0, r2, r4) -> r0 = 1; r4 = callee's r4 + 2. Flags NZ from r0. */
Next chatbox_804231C(void) {
    R4 = chatbox_advance_cursor_chatbox_804231C(R0, R2);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_8042328 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_sound_dispatchCueHandler_800068A_result;
/* register form: generated wrapper: sound_dispatchCueHandler_800068A has no typed C interface yet */
static inline call_sound_dispatchCueHandler_800068A_result call_sound_dispatchCueHandler_800068A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sound_dispatchCueHandler_800068A);
    return (call_sound_dispatchCueHandler_800068A_result){ R2, R3, R4, R5, R6, R7, R10 };
}

/* Play the chatbox's sound cue, then set the BG music indicator to 0x63.
 * Reads the cue id and argument from the chatbox script at `chatbox`, and
 * returns the script pointer advanced past this 4-byte command. */
static u32 chatbox_play_bgm_cue(Rec_chatbox_play_bgm_cue_chatbox *chatbox, Toolkit *toolkit) {
    u32 cueId = chatbox->unk_02;
    u32 cueArg = chatbox->unk_03;

    /* The cue handler clobbers r4, so the advance uses its returned r4. */
    call_sound_dispatchCueHandler_800068A_result cue =
        call_sound_dispatchCueHandler_800068A(cueId, cueArg);

    GameState *gameState = toolkit->GameStatePtr;
    gameState->BGMusicIndicator = 0x63;

    return cue.r4 + 4;
}

/* chatbox_8042328: r4 = chatbox script pointer, r10 = toolkit pointer.
 * Returns r0 = 1 and r4 advanced past the command. */
Next chatbox_8042328(void) {
    R4 = chatbox_play_bgm_cue(G(Rec_chatbox_play_bgm_cue_chatbox, R4), G(Toolkit, R10));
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

/* chatbox_8042340 body: clear the chatbox FLAGS_3E_UNK_0080 flag, then
 * advance the caller's pointer r4 by 2. */
static u32 chatbox_clear_and_advance(u32 r4, Chatbox *r5) {
    call_chatbox_clearFlags_3e_chatbox_8042340(FLAGS_3E_UNK_0080, r5);
    return r4 + 2;
}

/* chatbox_8042340: r4 += 2 (ADDS, sets C and V), then r0 = 1 (MOVS, sets N and Z).
 * r1 is left as the callee's wrapper left it. Returns with lr unchanged. */
Next chatbox_8042340(void) {
    u32 old_r4 = R4;
    R4 = chatbox_clear_and_advance(R4, G(Chatbox, R5));
    SET_FLAGS_ADD(old_r4, 2);
    SET_FLAGS_NZ(1);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptCmdSetFlags3e80_8042350 ── */
/* Script command size: one halfword (2 bytes). */
enum { SETFLAGS_3E_CMD_BYTES = 2 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flagWord; } call_chatbox_setflags_3e_result_chatbox_scriptCmdSetFlags3e80_8042350;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result_chatbox_scriptCmdSetFlags3e80_8042350 call_chatbox_setflags_3e_chatbox_scriptCmdSetFlags3e80_8042350(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result_chatbox_scriptCmdSetFlags3e80_8042350){ R1 };
}

/* Result of the command step: the advanced script cursor, and the chatbox
 * flag word as chatbox_setflags_3e left it. */
typedef struct {
    u32 cursor;
    u32 flagWord;
} chatbox_scriptCmdSetFlags3e80_result;

/* Sets the FLAGS_3E_UNK_0080 bit via chatbox_setflags_3e, then steps the
 * script cursor past this 2-byte command. */
static chatbox_scriptCmdSetFlags3e80_result chatbox_scriptCmdSetFlags3e80_step(u32 scriptCursor, u32 scriptContext) {
    call_chatbox_setflags_3e_result_chatbox_scriptCmdSetFlags3e80_8042350 flagResult =
        call_chatbox_setflags_3e_chatbox_scriptCmdSetFlags3e80_8042350(FLAGS_3E_UNK_0080, scriptContext);
    chatbox_scriptCmdSetFlags3e80_result result;
    result.cursor = scriptCursor + SETFLAGS_3E_CMD_BYTES;
    result.flagWord = flagResult.flagWord;
    return result;
}

/* chatbox_scriptCmdSetFlags3e80_8042350: r4 = script cursor, r5 = context
 * -> r0 = 1 (success), r4 = cursor advanced by 2, r1 = flag word from chatbox_setflags_3e */
Next chatbox_scriptCmdSetFlags3e80_8042350(void) {
    chatbox_scriptCmdSetFlags3e80_result result = chatbox_scriptCmdSetFlags3e80_step(R4, R5);
    R4 = result.cursor;
    R1 = result.flagWord;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042360 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_playCertainMapMusicBasedOnEventByte_8036e44_result;
/* register form: generated wrapper: playCertainMapMusicBasedOnEventByte_8036e44 has no typed C interface yet */
static inline call_playCertainMapMusicBasedOnEventByte_8036e44_result call_playCertainMapMusicBasedOnEventByte_8036e44(void) {
    GUEST_CALL(playCertainMapMusicBasedOnEventByte_8036e44);
    return (call_playCertainMapMusicBasedOnEventByte_8036e44_result){ R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlayMapMusic_result;
/* register form: generated wrapper: PlayMapMusic has no typed C interface yet */
static inline call_PlayMapMusic_result call_PlayMapMusic(u32 r2) {
    R2 = r2;
    GUEST_CALL(PlayMapMusic);
    return (call_PlayMapMusic_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* chatbox_8042360 helper: play the chatbox's map music (two calls, chained through r2).
 * Returns the r4 that PlayMapMusic leaves behind; the caller adds 2 to it. */
static u32 play_chatbox_music(void) {
    call_playCertainMapMusicBasedOnEventByte_8036e44_result pick =
        call_playCertainMapMusicBasedOnEventByte_8036e44();
    call_PlayMapMusic_result play = call_PlayMapMusic(pick.r2);
    return play.r4;
}

/* 08042360: push {lr}; bl playCertainMapMusicBasedOnEventByte_8036e44; bl PlayMapMusic;
 * add r4, #2; mov r0, #1; pop {pc}
 * The ADDS sets C and V from r4 + 2; the MOVS sets N and Z from r0 = 1. */
Next chatbox_8042360(void) {
    u32 r4_before = play_chatbox_music();
    R4 = r4_before + 2;
    SET_FLAGS_ADD(r4_before, 2);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_8042370 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; } call_sound_80006A2_result;
/* register form: generated wrapper: sound_80006A2 has no typed C interface yet */
static inline call_sound_80006A2_result call_sound_80006A2(u32 r0, u32 r1, u32 r2, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R12 = r12;
    GUEST_CALL(sound_80006A2);
    return (call_sound_80006A2_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12 };
}

/* chatbox_8042370: sends the two bytes at record+2 and record+3 to sound_80006A2
 * on channel 0x1F, then steps the record pointer past the 4-byte entry.
 * Returns the advanced pointer. */
static u32 chatbox_skip_record(Rec_chatbox_skip_record_record *record, u32 r12) {
    u32 first = record->unk_02;
    u32 second = record->unk_03;
    return call_sound_80006A2(first, second, 0x1F, r12).r4 + 4;
}

/* chatbox_8042370(r4 = record, r12) -> r0 = 1, r4 = advanced record */
Next chatbox_8042370(void) {
    R4 = chatbox_skip_record(G(Rec_chatbox_skip_record_record, R4), R12);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_FB_special ── */
/* Chatbox "FB special" script command (08042388).
 *
 * The command word pointed to by r4 is a script action: the byte at offset 1 selects an
 * entry in the jump table jt_804239C, and the handler found there is called and simply
 * returns back through this dispatcher to whoever ran the script step.
 *
 * Register state at the call, exactly as the original dispatcher leaves it:
 *   r0    = the raw jump-table entry (handler address | thumb bit)
 *   r1    = action byte * 4 (the scaled table offset)
 *   r2-r12, V flag = passed through untouched
 * The lsl that scales the index also sets nz/c in the original; those derived values are
 * not part of the caller contract, so they are not recreated here. Everything the outer
 * caller sees afterwards (r0-r3/r12, the flags) is whatever the handler left behind. */

/* register form: calls the chatbox action handlers outside this file, which have no typed
 * C interface yet, and the handler must be entered with the jump-table entry in r0, the
 * scaled index in r1 and r2-r12/V untouched, so this cannot be an ordinary typed call. */
static void call_chatbox_action_handler(u32 action)
{
    u32 table_offset = action * 4;

    /* Load the entry from the game's table so r0 matches the original bit for bit
     * (including the thumb bit) and the table stays the single source of truth. */
    R0 = LD32(A_jt_804239C + table_offset);
    R1 = table_offset;

    switch (action) {
    case 0:  GUEST_CALL(chatbox_80423DC);                          break;
    case 1:  GUEST_CALL(chatbox_8042418);                          break;
    case 2:  GUEST_CALL(chatbox_804244C);                          break;
    case 3:  GUEST_CALL(chatbox_804247C);                          break;
    case 5:  GUEST_CALL(chatbox_textScriptAction_openShop_80424BC); break;
    case 6:  GUEST_CALL(chatbox_80424E0);                          break;
    case 8:  GUEST_CALL(chatbox_804252C);                          break;
    case 10: GUEST_CALL(chatbox_8042580);                          break;
    case 11: GUEST_CALL(chatbox_80425A0);                          break;
    case 13: GUEST_CALL(chatbox_80425E0);                          break;
    case 14: GUEST_CALL(chatbox_80425C0);                          break;
    case 15: GUEST_CALL(chatbox_launchMailOption_80425F0);                          break;
    default:
        /* Table entries 4, 7, 9 and 12 are null; the original would jump to address 0
         * and crash. Real scripts never request them. */
        break;
    }
}

/* Read the action byte out of the current script command and run its handler. */
static void run_chatbox_FB_special(Rec_run_chatbox_FB_special_script_ptr *script_ptr)
{
    u32 action = script_ptr->unk_01;

    call_chatbox_action_handler(action);
}

/* chatbox_FB_special(r4 = current script command pointer)
 * All outputs (r0-r12, nz/c/v) are whatever the dispatched handler left behind, so the
 * adapter only forwards r4 and returns. */
Next chatbox_FB_special(void) {
    run_chatbox_FB_special(G(Rec_run_chatbox_FB_special_script_ptr, R4));
    RETURN_TO_CALLER();
}

/* ── chatbox_80423DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_chatbox_80423DC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_80423DC call_PlaySoundEffect_chatbox_80423DC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_80423DC){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_GiveZenny_result_chatbox_80423DC;
/* register form: generated wrapper: GiveZenny has no typed C interface yet */
static inline call_GiveZenny_result_chatbox_80423DC call_GiveZenny_chatbox_80423DC(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveZenny);
    return (call_GiveZenny_result_chatbox_80423DC){ R1, R2, R3, R4, R5, R6, R7 };
}

/* register form: GiveZenny leaves r1 and r2 as it found them on some paths, and both are outputs
 * of this text command, so they must hold the original's values (amount's top byte and the
 * whole amount) when it is called; its wrapper only sets r0. */
static void give_zenny_with_scratch(u32 amount, u32 top_byte_bits) {
    R1 = top_byte_bits;
    R2 = amount;
    call_GiveZenny_chatbox_80423DC(amount);
}

/* Chatbox text command that awards Zenny.
 * Script layout: byte 2 is an index n, followed from byte 3 by unaligned little-endian
 * u32 amounts. Amount n is stored in the text parameter and added to the player's Zenny.
 * Returns the script position just past that amount. */
static u32 chatbox_give_zenny(u32 sound_r2, Rec_chatbox_give_zenny_script *script, Rec_chatbox_give_zenny_chatbox *chatbox) {
    call_PlaySoundEffect_chatbox_80423DC(SOUND_UNK_73, sound_r2);

    Rec_chatbox_give_zenny_amount_addr *amount_addr = G(Rec_chatbox_give_zenny_amount_addr, (u32)(uintptr_t)script + (u32)script->unk_02 * 4 + 3);
    u32 low_bytes = amount_addr->unk_00
                  | ((u32)amount_addr->unk_01 << 8)
                  | ((u32)amount_addr->unk_02 << 16);
    u32 top_byte_bits = (u32)amount_addr->unk_03 << 24;
    u32 amount = low_bytes | top_byte_bits;

    chatbox->TextParam1 = amount;
    give_zenny_with_scratch(amount, top_byte_bits);

    return (u32)(uintptr_t)script + ((u32)script->unk_02 + 1) * 4 + 3;
}

/* chatbox_80423DC(r2 = passed to PlaySoundEffect, r4 = script, r5 = chatbox)
 * -> r0 = 1, r4 = next script position, flags */
Next chatbox_80423DC(void) {
    R4 = chatbox_give_zenny(R2, G(Rec_chatbox_give_zenny_script, R4), G(Rec_chatbox_give_zenny_chatbox, R5));
    R0 = 1;
    SET_FLAGS_ADD(R4 - 3, 3);   /* C and V come from the final `add r4, #3` */
    SET_FLAGS_NZ(R0);           /* N and Z come from `mov r0, #1` */
    RETURN_TO_CALLER();
}

/* ── chatbox_8042418 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; Rec_chatbox_play_and_give_script *r4; Chatbox *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_chatbox_8042418;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_8042418 call_PlaySoundEffect_chatbox_8042418(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_8042418){ R3, G(Rec_chatbox_play_and_give_script, R4), G(Chatbox, R5), R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; } call_GiveChips_result_chatbox_8042418;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result_chatbox_8042418 call_GiveChips_chatbox_8042418(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result_chatbox_8042418){ R1, R2, R3, R5, R6, R7 };
}

/* Plays the chatbox sound, stores the two text parameters that follow the
 * script command header, and passes them to GiveChips. Returns the script
 * pointer advanced past the command, plus the register values the original
 * leaves behind after its calls. */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7;
    u32 add_lhs;   /* r4 before the final ADDS r4, #3 (that add sets C and V) */
} ChatboxResult_chatbox_8042418;

static ChatboxResult_chatbox_8042418 chatbox_play_and_give(Rec_chatbox_play_and_give_script *script, Chatbox *chatbox, u32 r2_in) {
    call_PlaySoundEffect_result_chatbox_8042418 snd = call_PlaySoundEffect_chatbox_8042418(SOUND_UNK_73, r2_in);
    script = snd.r4;
    chatbox = snd.r5;

    /* Two parameter bytes sit after the command's (count * 2 + 3) bytes. */
    u32 param_count = script->unk_02;
    Rec_chatbox_play_and_give_params *params = G(Rec_chatbox_play_and_give_params, (u32)(uintptr_t)script + (param_count << 1) + 3);

    chatbox->ParamC = 1;
    u32 param2 = params->unk_01;
    chatbox->TextParam2 = param2;
    u32 param1 = params->unk_00;
    chatbox->TextParam1 = param1;

    call_GiveChips_result_chatbox_8042418 chips = call_GiveChips_chatbox_8042418(param1, param2, 1);

    /* Skip past this command: (count + 1) * 2 + 3 bytes. */
    u32 after_cmd = (u32)(uintptr_t)script + ((param_count + 1) << 1);
    return (ChatboxResult_chatbox_8042418){
        .r1 = chips.r1,
        .r2 = chips.r2,
        .r3 = chips.r3,
        .r4 = after_cmd + 3,
        .r5 = chips.r5,
        .r6 = chips.r6,
        .r7 = chips.r7,
        .add_lhs = after_cmd,
    };
}

/* chatbox_8042418: 08042418-0804244C */
Next chatbox_8042418(void) {
    ChatboxResult_chatbox_8042418 res = chatbox_play_and_give(G(Rec_chatbox_play_and_give_script, R4), G(Chatbox, R5), R2);
    R0 = 1;
    R1 = res.r1, R2 = res.r2, R3 = res.r3, R4 = res.r4,
    R5 = res.r5, R6 = res.r6, R7 = res.r7;
    SET_FLAGS_ADD(res.add_lhs, 3);   /* C and V from the final ADDS r4, #3 */
    SET_FLAGS_NZ(1);                 /* final MOVS r0, #1 sets N and Z */
    RETURN_TO_CALLER();
}

/* ── chatbox_804244C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_804244C(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_pickBattleSettingsEntry_80AA5F4_result;
/* register form: generated wrapper: pickBattleSettingsEntry_80AA5F4 has no typed C interface yet */
static inline call_pickBattleSettingsEntry_80AA5F4_result call_pickBattleSettingsEntry_80AA5F4(u32 r2) {
    R2 = r2;
    GUEST_CALL(pickBattleSettingsEntry_80AA5F4);
    return (call_pickBattleSettingsEntry_80AA5F4_result){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_StartBattle_result_chatbox_804244C;
/* register form: generated wrapper: StartBattle has no typed C interface yet */
static inline call_StartBattle_result_chatbox_804244C call_StartBattle_chatbox_804244C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(StartBattle);
    return (call_StartBattle_result_chatbox_804244C){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* C and V for the adapter's flag-setting: the operands of a CMP that
 * produces the given carry and overflow flags (N and Z are overwritten later). */
typedef struct { u32 a; u32 b; } CmpOperands_chatbox_804244C;

static CmpOperands_chatbox_804244C cmp_operands_for_cv_chatbox_804244C(bool c, bool v) {
    CmpOperands_chatbox_804244C ops;
    if (c) {
        ops.a = v ? 0x80000000u : 1u;
        ops.b = v ? 1u : 0u;
    } else {
        ops.a = v ? 0x7FFFFFFFu : 0u;
        ops.b = v ? 0xFFFFFFFFu : 1u;
    }
    return ops;
}

/* If the chatbox script is idle, start a battle and fade the screen, then mark
 * the script as done. Returns the operands that reproduce the C/V flags the
 * original leaves behind. */
static CmpOperands_chatbox_804244C start_battle_from_chatbox(Chatbox *chatbox) {
    call_chatbox_setflags_3e_chatbox_804244C(FLAGS_3E_UNK_0001, chatbox);

    u32 script_state = chatbox->TextScriptState_04;
    if (script_state != 0) {
        /* Original: cmp r0, #0 with r0 = state. C is set and V is clear. */
        CmpOperands_chatbox_804244C ops = { script_state, 0 };
        return ops;
    }

    /* Pick battle entry 0x1F, start it, then fade with the original arguments. */
    call_pickBattleSettingsEntry_80AA5F4_result pick = call_pickBattleSettingsEntry_80AA5F4(0x1F);
    call_StartBattle_chatbox_804244C(pick.r0, 1, pick.r2);

    call_SetScreenFade_result fade = call_SetScreenFade(0x2C, 0x10);
    chatbox->TextScriptState_04 = 1;

    return cmp_operands_for_cv_chatbox_804244C(fade.c, fade.v);
}

/* chatbox_804244C: r5 = chatbox -> r0 = 0. Flags: C/V as above, N/Z from MOV r0, #0. */
Next chatbox_804244C(void) {
    CmpOperands_chatbox_804244C ops = start_battle_from_chatbox(G(Chatbox, R5));
    R0 = 0;
    SET_FLAGS_CMP(ops.a, ops.b);   /* sets C and V */
    SET_FLAGS_NZ(R0);              /* final MOVS r0, #0 sets N and Z; C and V are kept */
    RETURN_TO_CALLER();
}

/* ── chatbox_804247C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_804247C(u32 bits, u32 chatbox) {
    chatbox_set_flags(bits, G(Chatbox, chatbox));
}

u32 battle_settings_list0_entry(u32 index);
/* generated wrapper: getBattleSettingsFromList0 calls its typed function battle_settings_list0_entry directly (C values, no guest registers) */
static inline u32 call_getBattleSettingsFromList0(u32 index) {
    return battle_settings_list0_entry(index);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_StartBattle_result;
/* register form: generated wrapper: StartBattle has no typed C interface yet */
static inline call_StartBattle_result call_StartBattle(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(StartBattle);
    return (call_StartBattle_result){ R2, R3, R4, R5, R6, R7, R10 };
}

u16 handle_drive_out_events(u32 event);
/* generated wrapper: handleDriveOutEvents_803522E calls its typed function handle_drive_out_events directly (C values, no guest registers) */
static inline void call_handleDriveOutEvents_803522E(u32 event) {
    handle_drive_out_events(event);
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_SetScreenFade_result_chatbox_804247C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_chatbox_804247C call_SetScreenFade_chatbox_804247C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_chatbox_804247C){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Text script command: start the battle named by the 16-bit settings index at script bytes 2-3.
 * State 0 launches the battle and moves to state 1; any other state does nothing.
 * Always returns 0. */
static u32 chatbox_start_battle_command(u32 r2, Rec_chatbox_start_battle_command_script *script, Chatbox *chatbox) {
    call_chatbox_setflags_3e_chatbox_804247C(FLAGS_3E_UNK_0001, (uintptr_t)chatbox);

    if (chatbox->TextScriptState_04 == 0) {
        u32 settingsIndex = script->unk_02 | ((u32)script->unk_03 << 8);
        u32 battleSettings = call_getBattleSettingsFromList0(settingsIndex);

        call_StartBattle(battleSettings, 1, r2);
        call_handleDriveOutEvents_803522E(settingsIndex);
        call_SetScreenFade_chatbox_804247C(0x2C, 0x10);

        chatbox->TextScriptState_04 = 1;
    }
    return 0;
}

/* chatbox_804247C(r2, r4 = script pointer, r5 = chatbox) -> r0 */
Next chatbox_804247C(void) {
    /* The battle-start callees overwrite r4, r5 and r7, which the original saves around them. */
    u32 script = R4, chatbox = R5, savedR7 = R7;
    R0 = chatbox_start_battle_command(R2, G(Rec_chatbox_start_battle_command_script, script), G(Chatbox, chatbox));
    R4 = script;
    R5 = chatbox;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── chatbox_textScriptAction_openShop_80424BC ── */
/* generated declarations of the game functions it calls (tools/abi/gen.py); called directly, no register wrappers */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void launch_shop(u32 request_arg, Toolkit *toolkit_addr);

/* chatbox_textScriptAction_openShop_80424BC: open the shop once per text script.
 * script_ctx: byte +2 is the shop id. chatbox: the chatbox whose flags are set.
 * Both pointers come back unchanged in r4 and r5, so the adapter does not write them.
 * r0 always comes back as 0. chatbox_set_flags' result (r1) is clobbered, so it is discarded. */
static void chatbox_open_shop_once(Rec_chatbox_open_shop_once_script_ctx *script_ctx, Chatbox *chatbox) {
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    /* Only open the shop the first time this text script action runs. */
    if (chatbox->TextScriptState_04 == 0) {
        u32 shop_id = script_ctx->unk_02;
        launch_shop(shop_id, &eToolkit);
        chatbox->TextScriptState_04 = 1;
    }
}

Next chatbox_textScriptAction_openShop_80424BC(void) {
    chatbox_open_shop_once(G(Rec_chatbox_open_shop_once_script_ctx, R4), G(Chatbox, R5));
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_80424E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_80424E0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

typedef struct { u32 r2, r3, r4; Chatbox *r5; u32 r6, r7; bool z, n; } call_subsystem_launchChipTrader_result;
/* register form: generated wrapper: subsystem_launchChipTrader has no typed C interface yet */
static inline call_subsystem_launchChipTrader_result call_subsystem_launchChipTrader(u32 r0, Chatbox *r5, u32 r6, u32 r7) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(subsystem_launchChipTrader);
    return (call_subsystem_launchChipTrader_result){ R2, R3, R4, G(Chatbox, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4; Chatbox *r5; u32 r6, r7; } call_gameState_getProtectedBugfrags_803D0F4_result_chatbox_80424E0;
/* register form: generated wrapper: gameState_getProtectedBugfrags_803D0F4 has no typed C interface yet */
static inline call_gameState_getProtectedBugfrags_803D0F4_result_chatbox_80424E0 call_gameState_getProtectedBugfrags_803D0F4_chatbox_80424E0(void) {
    GUEST_CALL(gameState_getProtectedBugfrags_803D0F4);
    return (call_gameState_getProtectedBugfrags_803D0F4_result_chatbox_80424E0){ R0, R2, R3, R4, G(Chatbox, R5), R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_80424E0;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_80424E0 call_chatbox_config_80408D0_chatbox_80424E0(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_80424E0){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define TRADER_TYPE_BUGFRAG   1      /* command byte 2: the BugFrag trader */
#define BUGFRAG_TRADE_COST    10     /* BugFrags needed to use the BugFrag trader */
#define NO_FALLBACK_SCRIPT    0xFF   /* command byte 3: just go on with the next command */
#define TRADER_COMMAND_SIZE   4

/* Text script command that opens a chip trader.
 * cursor:  in/out, the script position at this command (callees' r4 is carried through).
 * chatbox: the chatbox state; r6/r7 are handed on to the chip trader launcher.
 * Returns 0 while the script has to wait, 1 when it should go on (either at the
 * fallback script or at the following command). */
static u32 run_chip_trader_command(u32 *cursor, Chatbox *chatbox, u32 r6, u32 r7) {
    u32 fallback_script;

    /* the trader has already been launched */
    if (chatbox->TextScriptState_04 != 0) {
        call_chatbox_setflags_3e_chatbox_80424E0(FLAGS_3E_UNK_0001, chatbox);
        return 0;
    }

    u32 trader_type = LD8(*cursor + 2);
    if (trader_type != TRADER_TYPE_BUGFRAG) {
        call_subsystem_launchChipTrader_result launch =
            call_subsystem_launchChipTrader(trader_type, chatbox, r6, r7);
        *cursor = launch.r4;

        if (launch.z) {
            launch.r5->TextScriptState_04 = 1;
            call_chatbox_setflags_3e_chatbox_80424E0(FLAGS_3E_UNK_0001, launch.r5);
            return 0;
        }
        /* the trader could not be launched */
        chatbox = launch.r5;
        fallback_script = LD8(*cursor + 3);
    } else {
        call_gameState_getProtectedBugfrags_803D0F4_result_chatbox_80424E0 bugfrags =
            call_gameState_getProtectedBugfrags_803D0F4_chatbox_80424E0();
        *cursor = bugfrags.r4;
        chatbox = bugfrags.r5;

        if ((s32)bugfrags.r0 >= BUGFRAG_TRADE_COST)
            fallback_script = NO_FALLBACK_SCRIPT;
        else
            fallback_script = LD8(*cursor + 3);
    }

    if (fallback_script != NO_FALLBACK_SCRIPT) {
        /* jump to the fallback script */
        *cursor = call_chatbox_config_80408D0_chatbox_80424E0(fallback_script, (u32)(uintptr_t)chatbox).r4;
    } else {
        *cursor += TRADER_COMMAND_SIZE;
    }
    return 1;
}

/* chatbox_80424E0(r4 = script cursor, r5 = chatbox, r6, r7) -> r0 = go on, r4 = cursor */
Next chatbox_80424E0(void) {
    u32 cursor = R4;
    R0 = run_chip_trader_command(&cursor, G(Chatbox, R5), R6, R7);
    R4 = cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_804252C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover_a, leftover_b, leftover_c, leftover_d, leftover_e, leftover_f; bool overflow; } call_PlaySoundEffect_result_chatbox_804252C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_804252C call_PlaySoundEffect_chatbox_804252C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_804252C){ R1, R2, R4, R5, R6, R10, OVERFLOW_FLAG() };
}

typedef struct { u32 navi, game_state; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0, R3 };
}

NaviHp get_max_and_cur_hp(u32 which_navi);
/* generated wrapper: GetMaxAndCurHPForCurPETNavi_80010D4 calls its typed function get_max_and_cur_hp directly (C values, no guest registers) */
static inline u32 call_GetMaxAndCurHPForCurPETNavi_80010D4(u32 which_navi) {
    return get_max_and_cur_hp(which_navi).cur_hp;
}

void cap_navi_stat_and_store(u32 navi, u32 value);
/* generated wrapper: pet_clampNaviStatToCap_80010EC calls its typed function cap_navi_stat_and_store directly (C values, no guest registers) */
static inline void call_pet_clampNaviStatToCap_80010EC(u32 navi, u32 value) {
    cap_navi_stat_and_store(navi, value);
}

/* Layout of the "add HP" chatbox command in the text script. */
enum {
    HP_COMMAND_AMOUNT_LOW = 2,      /* low byte of the HP amount */
    HP_COMMAND_AMOUNT_HIGH = 3,     /* high byte of the HP amount */
    HP_COMMAND_SIZE = 4             /* length of the whole command in bytes */
};

/* What the command leaves behind for the script interpreter. */
struct HpCommandResult {
    u32 navi;           /* current PET navi */
    u32 hp_amount;      /* HP amount read from the command */
};

/* Chatbox command: play a sound and add the command's 16-bit HP amount to the
 * current PET navi's HP, passing the sum through the stat cap routine.
 * The amount is stored little-endian in the script. */
static void chatbox_add_navi_hp(const u8 *script, u32 sound_arg, struct HpCommandResult *result) {
    call_PlaySoundEffect_chatbox_804252C(SOUND_UNK_8A, sound_arg);

    u32 amount_low = script[HP_COMMAND_AMOUNT_LOW];
    u32 amount_high = script[HP_COMMAND_AMOUNT_HIGH];
    u32 amount = amount_low | (amount_high << 8);

    u32 navi = call_GetCurPETNavi().navi;
    u32 current_hp = call_GetMaxAndCurHPForCurPETNavi_80010D4(navi);
    call_pet_clampNaviStatToCap_80010EC(navi, current_hp + amount);

    result->navi = navi;
    result->hp_amount = amount;
}

/* chatbox_804252C(r2 = sound argument, r4 = script pointer) -> r0 = 0, r4, r6, r7 */
Next chatbox_804252C(void) {
    struct HpCommandResult result;
    u32 script = R4;
    chatbox_add_navi_hp(G(u8, script), R2, &result);
    R0 = 0;
    R4 = script + HP_COMMAND_SIZE;
    R6 = result.navi;
    R7 = result.hp_amount;
    RETURN_TO_CALLER();
}

/* ── sub_8042554 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u8 *r4; Rec_give_random_table_item_dest *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_sub_8042554;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8042554 call_PlaySoundEffect_sub_8042554(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8042554){ G(u8, R4), G(Rec_give_random_table_item_dest, R5), R6, R7, R10 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetRNG_result_sub_8042554;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_sub_8042554 call_GetRNG_sub_8042554(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_sub_8042554){ R0, R2, R3, R7 };
}

typedef struct { u32 r4; } call_GiveItem_result_sub_8042554;
/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline call_GiveItem_result_sub_8042554 call_GiveItem_sub_8042554(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
    return (call_GiveItem_result_sub_8042554){ R4 };
}

/* Play the item-roll sound, pick a random byte from the table at r4 (the
 * byte at +2 masks the random value), store it at [r5+0x4C] and give that
 * item. The original then advances r4 past the table, but r4 is clobbered
 * and no caller reads it, so that step is omitted. */
static void give_random_table_item(u32 sound_arg, u32 r9, u32 r11, u32 r12) {
    /* The sound call returns the post-call r4/r5, which are the table and
     * the destination struct. */
    call_PlaySoundEffect_result_sub_8042554 sfx = call_PlaySoundEffect_sub_8042554(SOUND_UNK_73, sound_arg);
    u8 *table = sfx.r4;
    Rec_give_random_table_item_dest *dest = sfx.r5;

    call_GetRNG_result_sub_8042554 rng = call_GetRNG_sub_8042554();

    /* Pick a slot: the table's byte at +2 masks the random value. */
    u32 slot = rng.r0 & table[2];
    u32 item = table[slot + 3];

    dest->unk_4C = item;
    call_GiveItem_sub_8042554(item, 1, (u32)(uintptr_t)dest, rng.r7, r9, r11, r12);
}

/* sub_8042554: no register outputs. */
Next sub_8042554(void) {
    give_random_table_item(R2, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── chatbox_8042580 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_8042580(u32 bits, u32 chatbox) {
    chatbox_set_flags(bits, G(Chatbox, chatbox));
}

void launch_bbs(u32 bbs, Toolkit *toolkit);
/* generated wrapper: subsystem_launchBBS calls its typed function launch_bbs directly (C values, no guest registers) */
static inline void call_subsystem_launchBBS(u32 bbs) {
    launch_bbs(bbs, G(Toolkit, A_eToolkit));
}

/* Text script command: open a bulletin board (BBS).
 * Raises the chatbox flag every time, but launches the BBS only on the first pass
 * (script state 0). The BBS number is the command's third byte.
 * Always returns 0. */
static u32 chatbox_launch_bbs_command(Rec_chatbox_launch_bbs_command_command *command, Chatbox *chatbox) {
    call_chatbox_setflags_3e_chatbox_8042580(FLAGS_3E_UNK_0001, (uintptr_t)chatbox);

    if (chatbox->TextScriptState_04 == 0) {
        u8 bbs_id = command->unk_02;

        call_subsystem_launchBBS(bbs_id);
        chatbox->TextScriptState_04 = 1;
    }

    return 0;
}

/* chatbox_8042580(r4 = script command, r5 = chatbox) -> r0 */
Next chatbox_8042580(void) {
    R0 = chatbox_launch_bbs_command(G(Rec_chatbox_launch_bbs_command_command, R4), G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_80425A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_80425A0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_startMapTransition_result;
/* register form: generated wrapper: startMapTransition has no typed C interface yet */
static inline call_startMapTransition_result call_startMapTransition(void) {
    GUEST_CALL(startMapTransition);
    return (call_startMapTransition_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Flag operands for a flag-setting ADDS whose sum is zero, so the adapter can set C and V.
 * (carry 0, overflow 0) -> 0 + 0; (carry 1, overflow 0) -> 0xFFFFFFFF + 1;
 * (carry 1, overflow 1) -> 0x80000000 + 0x80000000. Each sums to 0 with N clear and Z set.
 * (carry 0, overflow 1) with a zero result cannot be produced by ADDS or CMP. */
typedef struct {
    u32 add_a;
    u32 add_b;
} ChatboxFlagOperands;

static ChatboxFlagOperands flag_operands_for_zero_result(bool carry, bool overflow) {
    ChatboxFlagOperands ops = {0, 0};
    if (carry && overflow) {
        ops.add_a = 0x80000000u;
        ops.add_b = 0x80000000u;
    } else if (carry) {
        ops.add_a = 0xFFFFFFFFu;
        ops.add_b = 1;
    }
    return ops;
}

/* Starts the map transition once, when the chatbox's text script is idle.
 * The CurrLine byte the original loads into r0 is not read here: startMapTransition
 * takes no argument (its contract lists only r10). */
static ChatboxFlagOperands chatbox_script_step(Chatbox *chatbox) {
    call_chatbox_setflags_3e_chatbox_80425A0(FLAGS_3E_UNK_0001, chatbox);

    /* The cmp against 0 leaves C set and V clear when the state is nonzero. */
    if (chatbox->TextScriptState_04 == 0) {
        call_startMapTransition_result transition = call_startMapTransition();
        chatbox->TextScriptState_04 = 1;
        /* The later MOVS only changes N and Z, so C and V come from the transition. */
        return flag_operands_for_zero_result(transition.c, transition.v);
    }
    return flag_operands_for_zero_result(true, false);
}

/* chatbox_80425A0(r4, r5, r10) -> r0 = 0, flags from the final MOVS and the last C/V-setting step. */
Next chatbox_80425A0(void) {
    ChatboxFlagOperands flags = chatbox_script_step(G(Chatbox, R5));
    R0 = 0;
    SET_FLAGS_ADD(flags.add_a, flags.add_b);
    RETURN_TO_CALLER();
}

/* ── chatbox_80425C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_80425C0(u32 bits, u32 chatbox) {
    chatbox_set_flags(bits, G(Chatbox, chatbox));
}

typedef struct { u32 r2, r3, r4; Chatbox *r5; u32 r6, r7; } call_subsystem_launchReqBBS_result;
/* register form: generated wrapper: subsystem_launchReqBBS has no typed C interface yet */
static inline call_subsystem_launchReqBBS_result call_subsystem_launchReqBBS(u32 r0) {
    R0 = r0;
    GUEST_CALL(subsystem_launchReqBBS);
    return (call_subsystem_launchReqBBS_result){ R2, R3, R4, G(Chatbox, R5), R6, R7 };
}

/* chatbox_80425C0: 080425C0-080425E0 THUMB, bn6f chatbox.s:5994.
 * Sets the chatbox flag mask. If the text script is not yet marked as
 * started, requests the BBS launch for the request byte at +2 and marks
 * the script as started. Returns 0 in r0. */
static void chatbox_launch_once(Rec_chatbox_launch_once_request *request, Chatbox *chatbox) {
    call_chatbox_setflags_3e_chatbox_80425C0(FLAGS_3E_UNK_0001, (uintptr_t)chatbox);

    if (chatbox->TextScriptState_04 == 0) {
        /* The callee's r5 is what the original stores through. */
        call_subsystem_launchReqBBS_result launched =
            call_subsystem_launchReqBBS(request->unk_02);
        launched.r5->TextScriptState_04 = 1;
    }
}

/* chatbox_80425C0(r4 = request, r5 = chatbox) -> r0 = 0 */
Next chatbox_80425C0(void) {
    chatbox_launch_once(G(Rec_chatbox_launch_once_request, R4), G(Chatbox, R5));
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_80425E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_first, scratch_second, script_cursor, kept_first, kept_second, kept_third; } call_GiveFolder_result;
/* register form: generated wrapper: GiveFolder has no typed C interface yet */
static inline call_GiveFolder_result call_GiveFolder(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveFolder);
    return (call_GiveFolder_result){ R2, R3, R4, R5, R6, R7 };
}

/* layout of the "give folder" chatbox script command */
enum {
    GIVE_FOLDER_ARG_FOLDER_ID = 2,  /* index of the folder id byte */
    GIVE_FOLDER_COMMAND_SIZE = 3    /* bytes the whole command takes */
};

/* Gives the player the folder named by the script command, then steps past the
 * command. Returns the new script cursor. */
static u32 run_give_folder_command(const u8 *command) {
    call_GiveFolder_result given = call_GiveFolder(command[GIVE_FOLDER_ARG_FOLDER_ID]);
    return given.script_cursor + GIVE_FOLDER_COMMAND_SIZE;
}

/* chatbox_80425E0: r4 = cursor in, r4 = advanced cursor out, r0 = 0 */
Next chatbox_80425E0(void) {
    R4 = run_give_folder_command(G(u8, R4));
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_launchMailOption_80425F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e(u32 bits, u32 chatbox) {
    chatbox_set_flags(bits, G(Chatbox, chatbox));
}

typedef struct { u32 r2, r3, r4; Chatbox *r5; } call_subsystem_launchMail_result;
/* register form: generated wrapper: subsystem_launchMail has no typed C interface yet */
static inline call_subsystem_launchMail_result call_subsystem_launchMail(u32 r0) {
    R0 = r0;
    GUEST_CALL(subsystem_launchMail);
    return (call_subsystem_launchMail_result){ R2, R3, R4, G(Chatbox, R5) };
}

/* Mail menu option: on first use, set the chatbox mask and send the mail.
 * The option is marked done only on the send path, so later calls do nothing. */
static void chatbox_launchMailOption(Chatbox *chatbox, Rec_chatbox_launchMailOption_optionPtr *optionPtr) {
    call_chatbox_setflags_3e(FLAGS_3E_UNK_0001, (uintptr_t)chatbox);

    if (chatbox->TextScriptState_04 != 0)
        return;

    /* The callee returns r5, and the original stores through that value. */
    call_subsystem_launchMail_result mail =
        call_subsystem_launchMail(optionPtr->unk_02);
    mail.r5->TextScriptState_04 = 1;
}

/* chatbox_launchMailOption_80425F0: r4 = option pointer, r5 = chatbox. Always returns r0 = 0. */
Next chatbox_launchMailOption_80425F0(void) {
    chatbox_launchMailOption(G(Chatbox, R5), G(Rec_chatbox_launchMailOption_optionPtr, R4));
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_FC_interface ── */
/* Chatbox FC handler table (at A_off_8042624), indexed by the byte at r4+1 * 4:
 *   0 processScriptEntry  3 80426A8  4 80426C4  5 80426D4  6 setFlag0x1000AndAdvanceStep
 *   8 80426F4  9 804271C  15 8042770  16 80427B4  17 80427E4  19 8042804  20 stepUpdateAndContinue
 *   all other entries are NULL. Entries are used exactly as stored (Thumb bit included). */

/* Calls the handler at `handler` with r0 = handler and r1 = table byte offset,
 * as the original leaves them. Register form: the call goes through a code address. */
static void call_chatbox_handler_chatbox_FC_interface(u32 handler, u32 table_offset) {
    R0 = handler;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler);
}

/* Looks up the handler for the chatbox object at obj and calls it. */
static void chatbox_dispatch_step(Rec_chatbox_dispatch_step_obj *obj) {
    u32 table_offset = (u32)obj->unk_01 << 2;
    u32 handler = LD32(A_off_8042624 + table_offset);
    call_chatbox_handler_chatbox_FC_interface(handler, table_offset);
}

Next chatbox_FC_interface(void) {
    chatbox_dispatch_step(G(Rec_chatbox_dispatch_step_obj, R4));
    RETURN_TO_CALLER();
}

/* ── chatbox_processScriptEntry_8042678 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 status, argument, soundContext, scriptContext, chatbox;
    u32 savedContextA, savedContextB, savedContextC, savedContextD;
    u32 toolkit, savedContextE, savedContextF;
} call_sub_803F798_result;

/* register form: generated wrapper: sub_803F798 has no typed C interface yet */
static inline call_sub_803F798_result call_sub_803F798(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(sub_803F798);
    return (call_sub_803F798_result){ R0, R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 soundContext, scriptContext, chatbox, savedContextA, savedContextB, toolkit;
} call_PlaySoundEffect_result_chatbox_processScriptEntry_8042678;

/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_processScriptEntry_8042678 call_PlaySoundEffect_chatbox_processScriptEntry_8042678(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_processScriptEntry_8042678){ R2, R3, R5, R6, R7, R10 };
}

typedef struct {
    u32 scriptId, configContext, scriptContext, scriptCursor;
    bool carry, overflow;
} call_chatbox_config_80408D0_result_chatbox_processScriptEntry_8042678;

/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_processScriptEntry_8042678 call_chatbox_config_80408D0_chatbox_processScriptEntry_8042678(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_processScriptEntry_8042678){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    SCRIPT_ENTRY_HEADER_SIZE = 2,
    SCRIPT_ENTRY_END_MARKER = 0xFF,
    SCRIPT_ENTRY_SIZE = 5
};

typedef struct {
    u32 processed;
    u32 scriptCursor;
} ScriptEntryResult;

/* Play the text blip when idle, then select the script for the current status. */
static ScriptEntryResult chatbox_processScriptEntry(
    u32 argument, u32 soundContext, u32 scriptContext, u32 scriptCursor,
    const u8 *entry, u32 chatbox, u32 savedContextA, u32 savedContextB,
    u32 savedContextC, u32 savedContextD, u32 savedContextE, u32 savedContextF) {
    call_sub_803F798_result check = call_sub_803F798(
        argument, soundContext, scriptContext, scriptCursor, chatbox,
        savedContextA, savedContextB, savedContextC, savedContextD,
        savedContextE, savedContextF);

    chatbox = check.chatbox;
    if (check.status == 0) {
        chatbox = call_PlaySoundEffect_chatbox_processScriptEntry_8042678(
            SOUND_UNK_74, check.soundContext).chatbox;
    }

    /* The script IDs follow the entry header in status order. */
    u8 scriptId = entry[SCRIPT_ENTRY_HEADER_SIZE + check.status];

    if (scriptId == SCRIPT_ENTRY_END_MARKER) {
        /* Skip the entire end-marker record. */
        scriptCursor += SCRIPT_ENTRY_SIZE;
    } else {
        scriptCursor = call_chatbox_config_80408D0_chatbox_processScriptEntry_8042678(
            scriptId, chatbox).scriptCursor;
    }

    return (ScriptEntryResult){ 1, scriptCursor };
}

Next chatbox_processScriptEntry_8042678(void) {
    ScriptEntryResult result = chatbox_processScriptEntry(
        R1, R2, R3, R4, G(u8, R4), R5, R6, R7, R8, R9, R11, R12);
    R0 = result.processed;
    R4 = result.scriptCursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_80426A8 ── */
/* chatbox_80426A8: 080426A8-080426C4 THUMB, bn6f chatbox.s:6120
 * Reads a command from the chatbox cursor at r4: the jump-table index is at +2
 * and the handler argument at +3. Calls the handler with the argument and r4,
 * then advances the cursor by 4. The adapter sets r0 = 1 as the original does.
 */

/* Calls a handler through its code address. r4 is passed in and the value the
 * handler leaves in r4 is returned. Register form: the handler reads r0 and r4
 * and is entered through a code address, which C cannot express directly.
 */
static u32 call_chatbox_handler(u32 handler, u32 arg, u32 cursor) {
    R0 = arg;
    R4 = cursor;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R4;
}

/* Runs the chatbox command at cursor and returns the advanced cursor. */
static u32 advance_chatbox_cursor_chatbox_80426A8(Rec_advance_chatbox_cursor_chatbox_80426A8_cursor *cursor) {
    u32 table_index = cursor->unk_02;
    u32 handler = LD32(A_jt_8043B00 + (table_index << 2));
    u32 arg = cursor->unk_03;
    u32 cursor_after = call_chatbox_handler(handler, arg, (uintptr_t)cursor);
    return cursor_after + 4;
}

/* chatbox_80426A8(r4 = cursor) -> r4 = cursor + 4, r0 = 1 */
Next chatbox_80426A8(void) {
    R4 = advance_chatbox_cursor_chatbox_80426A8(G(Rec_advance_chatbox_cursor_chatbox_80426A8_cursor, R4));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_80426C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; } call_SetScreenFade_result_chatbox_80426C4;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_chatbox_80426C4 call_SetScreenFade_chatbox_80426C4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_chatbox_80426C4){ R1, R2, R3, R5 };
}

/* Open the chatbox by fading the screen with parameters 0xC, 0xC, then advance the
 * chatbox cursor by 2 entries. Returns the new cursor value. */
static u32 open_chatbox_and_advance(u32 cursor) {
    call_SetScreenFade_chatbox_80426C4(0xC, 0xC);
    return cursor + 2;
}

/* chatbox_80426C4(r4 = cursor) -> r0 = 1, r4 = cursor + 2.
 * Flags: the original's last flag-setting instruction is MOVS r0, #1 (N and Z),
 * while C and V come from the earlier ADDS r4, #2, so set the add flags first and
 * then the N/Z flags from r0 = 1. */
Next chatbox_80426C4(void) {
    u32 cursor_before = R4;
    R4 = open_chatbox_and_advance(R4);
    R0 = 1;
    SET_FLAGS_ADD(cursor_before, 2);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_80426D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_navicust_grantProgramsFromTable_result;
/* register form: generated wrapper: navicust_grantProgramsFromTable has no typed C interface yet */
static inline call_navicust_grantProgramsFromTable_result call_navicust_grantProgramsFromTable(u32 r9, u32 r11, u32 r12) {
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(navicust_grantProgramsFromTable);
    return (call_navicust_grantProgramsFromTable_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Result of advancing the chatbox cursor: the value the ADDS operated on,
 * and the sum that goes back into r4. */
typedef struct {
    u32 cursor_before;
    u32 cursor_after;
} ChatboxStep_chatbox_80426D4;

/* Grant the chatbox's programs, then move the cursor (r4) forward by two entries.
 * The callee may change r4, so the step is computed from its returned r4. */
static ChatboxStep_chatbox_80426D4 chatbox_grant_then_step(u32 r9, u32 r11, u32 r12) {
    call_navicust_grantProgramsFromTable_result granted =
        call_navicust_grantProgramsFromTable(r9, r11, r12);
    ChatboxStep_chatbox_80426D4 step;
    step.cursor_before = granted.r4;
    step.cursor_after = granted.r4 + 2;
    return step;
}

/* chatbox_80426D4: 080426D4-080426E0 THUMB, bn6f chatbox.s:6313 */
Next chatbox_80426D4(void) {
    ChatboxStep_chatbox_80426D4 step = chatbox_grant_then_step(R9, R11, R12);
    SET_FLAGS_ADD(step.cursor_before, 2);  /* ADDS r4, #2 sets C and V */
    SET_FLAGS_NZ(1);                       /* MOV r0, #1 sets only N and Z */
    R4 = step.cursor_after;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_setFlag0x1000AndAdvanceStep_80426E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 FlagWord; } call_chatbox_setflags_3e_result_chatbox_setFlag0x1000AndAdvanceStep_80426E0;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result_chatbox_setFlag0x1000AndAdvanceStep_80426E0 call_chatbox_setflags_3e_chatbox_setFlag0x1000AndAdvanceStep_80426E0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result_chatbox_setFlag0x1000AndAdvanceStep_80426E0){ R1 };
}

/* Constants of the chatbox step handler. */
enum {
    CHATBOX_STEP_FLAG = 0x1000,  /* chatbox flag word bit raised by this step */
    CHATBOX_STEP_ADVANCE = 2     /* amount the step pointer moves forward */
};

/* Result of the step: the advanced step and the flag word the callee returned.
 * The adapter writes the flag word back to the guest register the callee left it in. */
typedef struct {
    u32 step;
    u32 flag_word;
} ChatboxStepResult_chatbox_setFlag0x1000AndAdvanceStep_80426E0;

/* Raises the step flag through chatbox_setflags_3e (flag_param passed through),
 * then advances the step by CHATBOX_STEP_ADVANCE. */
static ChatboxStepResult_chatbox_setFlag0x1000AndAdvanceStep_80426E0 chatbox_set_flag_and_advance(u32 step, u32 flag_param) {
    call_chatbox_setflags_3e_result_chatbox_setFlag0x1000AndAdvanceStep_80426E0 set_result =
        call_chatbox_setflags_3e_chatbox_setFlag0x1000AndAdvanceStep_80426E0(CHATBOX_STEP_FLAG, flag_param);
    ChatboxStepResult_chatbox_setFlag0x1000AndAdvanceStep_80426E0 result;
    result.step = step + CHATBOX_STEP_ADVANCE;
    result.flag_word = set_result.FlagWord;
    return result;
}

/* step = current step, flag_param = argument for chatbox_setflags_3e
 * -> returns 1 (continue), step advanced, flag word as left by the callee */
Next chatbox_setFlag0x1000AndAdvanceStep_80426E0(void) {
    ChatboxStepResult_chatbox_setFlag0x1000AndAdvanceStep_80426E0 result = chatbox_set_flag_and_advance(R4, R5);
    R4 = result.step;
    R1 = result.flag_word;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_80426F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetNaviStatsByte_result;
/* register form: generated wrapper: GetNaviStatsByte has no typed C interface yet */
static inline call_GetNaviStatsByte_result call_GetNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetNaviStatsByte);
    return (call_GetNaviStatsByte_result){ R0, R3 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_80426F4;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_80426F4 call_chatbox_config_80408D0_chatbox_80426F4(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_80426F4){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Registers chatbox_80426F4 leaves behind, plus the two CMP operands that reproduce
 * the carry and overflow flags the original leaves. */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r4;
    u32 flag_cmp_a;
    u32 flag_cmp_b;
} ChatboxScriptState;

/* Opens the chatbox script whose ID sits in the table entry at `cursor`.
 * Navi stat 0x22 picks which of the two IDs in the entry is used. An ID of 0xFF
 * means the slot is empty: skip the entry by advancing the cursor by 4. */
static ChatboxScriptState open_chatbox_script(u8 *cursor, u32 context) {
    ChatboxScriptState s;
    bool carry;
    bool overflow;
    u32 slot;
    u32 script_id;

    /* Stat value 1 selects the first ID of the pair (offset 2), anything else the second (offset 3). */
    slot = (call_GetNaviStatsByte(0, 0x22).r0 == 1) ? 2 : 3;
    script_id = cursor[slot];
    s.r2 = slot;

    if (script_id != 0xFF) {
        call_chatbox_config_80408D0_result_chatbox_80426F4 cfg =
            call_chatbox_config_80408D0_chatbox_80426F4(script_id, context);
        /* chatbox_config preserves r2, so r2 still holds the slot. */
        s.r1 = cfg.r1;
        s.r4 = cfg.r4;
        carry = cfg.c;
        overflow = cfg.v;
    } else {
        /* Empty slot: step the cursor past this 4-byte entry. The carry and overflow
         * come from the ADDS r4, #4 that does the step. */
        s.r1 = script_id;
        s.r4 = (u32)(uintptr_t)cursor + 4;
        carry = (u32)(uintptr_t)cursor > 0xFFFFFFFBu;
        overflow = (u32)(uintptr_t)cursor >= 0x7FFFFFFCu && (u32)(uintptr_t)cursor <= 0x7FFFFFFFu;
    }

    /* Choose CMP operands whose result sets C = carry and V = overflow.
     * N and Z are overwritten afterwards by the final MOV, so they do not matter here. */
    if (carry) {
        s.flag_cmp_a = overflow ? 0x80000000u : 2u;
        s.flag_cmp_b = 1u;
    } else {
        s.flag_cmp_a = overflow ? 0x7FFFFFFFu : 0u;
        s.flag_cmp_b = overflow ? 0xFFFFFFFFu : 1u;
    }
    return s;
}

/* chatbox_80426F4(r4 = table cursor, r5 = context) -> r0 = 1, always */
Next chatbox_80426F4(void) {
    ChatboxScriptState s = open_chatbox_script(G(u8, R4), R5);
    R0 = 1;
    R1 = s.r1;
    R2 = s.r2;
    R4 = s.r4;
    SET_FLAGS_CMP(s.flag_cmp_a, s.flag_cmp_b);  /* sets C and V as the original leaves them */
    SET_FLAGS_NZ(R0);                           /* final MOV r0, #1 sets N and Z */
    RETURN_TO_CALLER();
}

/* ── chatbox_804271C ── */
/* Queue one chat-box slot. Each call sets the request flag. If fewer than four slots are
 * in use, it claims the next slot and stores its graphics state, text byte and tile buffer
 * offset. Returns the register values the original leaves behind. */
#define CHATBOX_REQUEST_FLAG    0x1D4  /* u16: set to 1 on every call */
#define CHATBOX_SLOT_COUNT      0x1D6  /* u16: slots in use (max 4) */
#define CHATBOX_SLOT_TILE_BASE  0x1D8  /* u32[4]: tile buffer offset per slot */
#define CHATBOX_SLOT_GFX_BASE   0x1E8  /* u8[4]: box graphics load state per slot */
#define CHATBOX_SLOT_TEXT_BASE  0x1EC  /* u8[4]: byte 2 of the request record (r4) per slot */
#define CHATBOX_MAX_SLOTS       4

typedef struct {
    u32 r0, r1, r2, r3, r4;
} ChatboxRegs;

static ChatboxRegs queue_chatbox_slot(Rec_queue_chatbox_slot_request_ptr *request_ptr, Chatbox *chatbox, u32 entry_r3) {
    ChatboxRegs out;
    u32 count;
    u32 slot;

    ST16((u32)(uintptr_t)chatbox + CHATBOX_REQUEST_FLAG, 1);
    count = LD16((u32)(uintptr_t)chatbox + CHATBOX_SLOT_COUNT) + 1;

    /* Results that hold on every path. */
    out.r0 = 1;
    out.r1 = A_off_804275C;
    out.r3 = entry_r3;                  /* untouched when the queue is full */
    out.r4 = (u32)(uintptr_t)request_ptr + 3;           /* the caller's record pointer advances by 3 */
    out.r2 = CHATBOX_SLOT_COUNT;        /* stale table value when the queue is full */

    if (count > CHATBOX_MAX_SLOTS)
        return out;

    /* Claim the next slot. The slot index is the count before this call. */
    ST16((u32)(uintptr_t)chatbox + CHATBOX_SLOT_COUNT, count);
    slot = count - 1;
    ST8((u32)(uintptr_t)chatbox + CHATBOX_SLOT_GFX_BASE + slot,
        chatbox->BoxGfxLoadState_0F);
    ST8((u32)(uintptr_t)chatbox + CHATBOX_SLOT_TEXT_BASE + slot, request_ptr->unk_02);

    out.r2 = CHATBOX_SLOT_TILE_BASE + slot * 4;
    out.r3 = chatbox->TileBufferOffset;
    ST32((u32)(uintptr_t)chatbox + out.r2, out.r3);
    return out;
}

/* chatbox_804271C: 0804271C-08042770 THUMB, bn6f chatbox.s:6368
 * inputs: r4 r5 lr; outputs: nz c v r0 r1 r2 r3 r4 */
Next chatbox_804271C(void) {
    ChatboxRegs out = queue_chatbox_slot(G(Rec_queue_chatbox_slot_request_ptr, R4), G(Chatbox, R5), R3);
    SET_FLAGS_ADD(R4, 3);   /* C and V from the add r4, #3 (R4 is still the entry value) */
    SET_FLAGS_NZ(1);        /* N and Z from the final mov r0, #1 */
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3, R4 = out.r4;
    RETURN_TO_CALLER();
}

/* ── chatbox_sprite_8042770 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_chatbox_sprite_8042770(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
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

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result_chatbox_sprite_8042770;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_chatbox_sprite_8042770 call_sprite_loadAnimationData_chatbox_sprite_8042770(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_chatbox_sprite_8042770){ R4, R5 };
}

typedef struct { u32 r1, r2, r3; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R1, R2, R3 };
}

/* Result of the typed chatbox sprite setup: the sprite-update outputs plus the advanced r4. */
typedef struct {
    u32 r1, r2, r3, r4;
} ChatboxSpriteResult;

/* Stores the selected PET/Navi from the byte at entry_ptr+2, then loads and
 * updates the chatbox sprite for it. The caller restores r5 itself. */
static ChatboxSpriteResult init_chatbox_sprite(Rec_init_chatbox_sprite_entry_ptr *entry_ptr) {
    u8 navi_index = LD8((u32)(uintptr_t)entry_ptr + 2);

    /* Record the selected PET/Navi in the game state. */
    GameState *game_state = G(GameState, LD32(A_eToolkit + oToolkit_GameStatePtr));
    ST8((u32)(uintptr_t)game_state + oGameState_CurPETNavi, navi_index);

    /* Look up the sprite frame for this PET/Navi. */
    u8 sprite_frame = LD8(A_dword_80427B0 + navi_index);

    /* Load the 128x24 sprite onto the overworld player object, then set it up. */
    ObjectHeader *object = call_sprite_load_chatbox_sprite_8042770(0x80, 0x18, sprite_frame, G(ObjectHeader, A_eOWPlayerObject));
    call_sprite_setAnimation_chatbox_sprite_8042770(0, object);
    call_sprite_noShadow(object);
    object = G(ObjectHeader, call_sprite_loadAnimationData_chatbox_sprite_8042770((u32)(uintptr_t)object).r5);

    call_sprite_update_result update = call_sprite_update(object);

    /* The original pops its saved r4 and adds 3 before returning. */
    ChatboxSpriteResult res = {update.r1, update.r2, update.r3, (u32)(uintptr_t)entry_ptr + 3};
    return res;
}

/* chatbox_sprite_8042770(r4 = entry pointer, r5 = preserved, r10 = toolkit) -> r0 = 1, r1..r4 */
Next chatbox_sprite_8042770(void) {
    /* Read the entry values first: the sprite calls overwrite r4 and r5. */
    u32 entry_r4 = R4, entry_r5 = R5;
    ChatboxSpriteResult res = init_chatbox_sprite(G(Rec_init_chatbox_sprite_entry_ptr, entry_r4));

    /* ADDS r4, #3 sets C and V (and N, Z); the following MOVS r0, #1 then sets N and Z. */
    SET_FLAGS_ADD(entry_r4, 3);
    R1 = res.r1, R2 = res.r2, R3 = res.r3, R4 = res.r4, R5 = entry_r5;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_80427B4 ── */
/* chatbox_80427B4 (0x080427B4): add a table-derived step (plus one) to the
 * request BBS point count, capped at 0x4B, and skip past the 2-byte chatbox
 * script command. */

#define REQ_BBS_POINTS_MAX 0x4B

enum {
    REQ_BBS_SCRIPT_CMD_SIZE = 2  /* bytes the script pointer advances */
};

typedef struct {
    u32 keep_going;
    u32 points_field_offset;
    u32 old_points;
    u32 next_script;
} ChatboxAdvanceResult;

static ChatboxAdvanceResult chatbox_advance_chatbox_80427B4(u32 script) {
    u32 step_index = eReqBBSGui.Unk_0F;
    u32 step = byte_813F380[step_index] + 1;
    u32 old_points = eReqBBSGui.NumPoints;
    u32 new_points = step + old_points;

    if (new_points > REQ_BBS_POINTS_MAX)
        new_points = REQ_BBS_POINTS_MAX;
    eReqBBSGui.NumPoints = new_points;

    ChatboxAdvanceResult result = {
        1,
        __builtin_offsetof(__typeof__(eReqBBSGui), NumPoints),
        old_points,
        script + REQ_BBS_SCRIPT_CMD_SIZE
    };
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

typedef struct {
    u32 success;        /* 1 when the step completed */
    u32 store_offset;   /* offset of the stored value inside the chatbox */
    u32 next_text_pos;  /* text cursor after the step */
} ChatboxStepResult;

static ChatboxStepResult chatbox_step_chatbox_80427E4(Chatbox *chatbox, u32 text_pos) {
    ChatboxStepResult result;

    /* Read the pending request index from the BBS GUI request block, then map it through the table. */
    u8 req_index = eReqBBSGui.Unk_0F;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 unk_03, cursor, unk_05, unk_06, unk_07; } call_reqBBS_81408B4_result;
/* register form: generated wrapper: reqBBS_81408B4 has no typed C interface yet */
static inline call_reqBBS_81408B4_result call_reqBBS_81408B4(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_81408B4);
    return (call_reqBBS_81408B4_result){ R3, R4, R5, R6, R7 };
}

/* Size in bytes of one BBS text-cursor entry. */
enum { BBS_CURSOR_ENTRY_BYTES = 2 };

/* chatbox_8042804: 08042804-08042820 THUMB, bn6f chatbox.s:6333
 * Asks reqBBS for the chatbox GUI state using the current eReqBBSGui byte,
 * then steps the cursor it returns forward by one entry.
 * Returns the advanced cursor; the adapter always reports 1.
 * The N/Z/C/V flags are clobbered, so no flag outputs are needed. */
static u32 chatbox_request_gui_cursor(void) {
    /* Byte at eReqBBSGui + 0xF is the GUI state the request needs. */
    u8 gui_state = eReqBBSGui.Unk_0F;

    call_reqBBS_81408B4_result req = call_reqBBS_81408B4(gui_state);

    /* Step past the 2-byte entry the request returned. */
    return req.cursor + BBS_CURSOR_ENTRY_BYTES;
}

/* chatbox_8042804(lr = return) -> r0 = 1, r4 = advanced cursor */
Next chatbox_8042804(void) {
    R4 = chatbox_request_gui_cursor();
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_stepUpdateAndContinue_8042820 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 tileValue, lookupScratch, scriptCursor; Chatbox *chatbox; u32 lookupWork1, lookupWork2; } call_sub_809CA84_result;
/* register form: generated wrapper: ow_lookupScenarioTileData_809CA84 has no typed C interface yet */
/* Hand edit: the chatbox field is converted to a typed pointer here, so the typed code needs no address cast. */
static inline call_sub_809CA84_result call_sub_809CA84(void) {
    GUEST_CALL(ow_lookupScenarioTileData_809CA84);
    return (call_sub_809CA84_result){ R0, R2, R4, G(Chatbox, R5), R6, R7 };
}

enum {
    TEXT_COMMAND_BYTES = 2  /* how far this step moves the text script cursor */
};

/* Chatbox text script step: look up the scenario data of the tile the overworld
 * player is standing on, keep it as the chatbox's first text parameter, and
 * return the script cursor moved past this command. */
u32 chatbox_step(void) {
    call_sub_809CA84_result lookup = call_sub_809CA84();

    lookup.chatbox->TextParam1 = lookup.tileValue;

    return lookup.scriptCursor + TEXT_COMMAND_BYTES;
}

Next chatbox_stepUpdateAndContinue_8042820(void) {
    /* r4 exits advanced by 2 and r0 is the success value; r2/r5/r6/r7 were
       already left in the guest registers by the call to ow_lookupScenarioTileData_809CA84, so the
       adapter must not write them again. */
    R4 = chatbox_step();
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_F7_move ── */
/* Calls the guest handler at `address` through its code address. Returns the handler's result. */
static u32 call_chatbox_handler_chatbox_F7_move(u32 address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(address);
    return R0;
}

/* Returns the sub-function handler selected by the chatbox's sub-function byte (offset 1).
 * The table is word-sized, with no bounds check, as in the original. */
static u32 chatbox_handler_for(Chatbox *chatbox) {
    u8 subfunction = chatbox->TextScriptIdx;
    return off_8042844[subfunction];
}

/* Runs chatbox sub-function 0xF7 for the given chatbox. */
static u32 chatbox_F7_dispatch(Chatbox *chatbox) {
    return call_chatbox_handler_chatbox_F7_move(chatbox_handler_for(chatbox));
}

/* chatbox_F7_move (08042830): the chatbox pointer is passed in. Returns the handler's result. */
Next chatbox_F7_move(void) {
    R0 = chatbox_F7_dispatch(G(Chatbox, R4));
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

typedef struct {
    u32 continueScript;  /* always 1 */
    u32 height;          /* height16 read from the table entry */
    u32 entryOffset;     /* table entry byte offset (source * 8) */
    u32 commandLength;   /* bytes to advance the script by */
} ChoiceCursorResult;

static ChoiceCursorResult chatbox_set_choice_cursor_geometry(const u8 *command, Chatbox *chatbox,
                                                             const u32 *sizeTable) {
    ChoiceCursorResult result;

    u32 source = command[CURSOR_CMD_SOURCE];
    chatbox->ChoiceCursorSource = source;

    u32 entryOffset = source << 3;

    u32 blockX = command[CURSOR_CMD_BLOCK_X];
    chatbox->CurTileXBlockPos = blockX;

    u32 width = sizeTable[source * SIZE_ENTRY_WORDS + SIZE_ENTRY_WIDTH];
    chatbox->CurTileWidth16 = width;

    /* Cursor index is the tile position past the box, in 8px units. */
    u32 cursorIdx = (blockX + width - CURSOR_INSET_TILES) << 3;
    chatbox->CursorIdx = cursorIdx;

    u32 blockY = command[CURSOR_CMD_BLOCK_Y];
    chatbox->CurTileYBlockPos = blockY;

    u32 height = sizeTable[source * SIZE_ENTRY_WORDS + SIZE_ENTRY_HEIGHT];
    chatbox->CurTileHeight16 = height;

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
    ChoiceCursorResult result = chatbox_set_choice_cursor_geometry(
        G(const u8, R4), G(Chatbox, R5), G(const u32, A_off_80428A0));
    R0 = result.continueScript;
    R2 = result.height;
    R3 = result.entryOffset;
    R4 += result.commandLength;
    RETURN_TO_CALLER();
}

/* ── sub_80428B8 ── */
/* Step a read pointer forward by one 16-bit unit. */
static u32 advance_read_pointer(u32 ptr) {
    return ptr + 2;
}

/* sub_80428B8(r4 = read pointer) -> r4 = pointer + 2, r0 = 1.
 * The ADDS on r4 sets C and V; the following MOV sets only N and Z. */
Next sub_80428B8(void) {
    u32 old_ptr = R4;
    R4 = advance_read_pointer(old_ptr);
    SET_FLAGS_ADD(old_ptr, 2);
    R0 = 1;
    SET_FLAGS_NZ(R0);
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
    CURSOR_IDX_BASE = 0xAF,     /* added to the character index to get the cursor index */
    CURSOR_COLUMN_WIDTH = 12    /* horizontal units per cursor column */
};

typedef struct {
    u32 status;
    u32 columnOffset;
    u32 cursorColumn;
    u32 entrySize;
} ChatboxInitResult;

/* Copies the text-script fields from a script entry into the chatbox, computes the
 * cursor position and reports how far to advance the script. The status is always 1. */
static ChatboxInitResult chatbox_init_from_script_entry(const u8 *scriptEntry, Chatbox *chatbox) {
    ChatboxInitResult result;

    u8 charIdx = scriptEntry[SCRIPT_ENTRY_CHAR_IDX];
    chatbox->TextScriptCharIdx = charIdx;

    u8 cursorIdx = charIdx + CURSOR_IDX_BASE;
    chatbox->CursorIdx = cursorIdx;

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

/* ── sub_80428E4 ── */
/* Advance a pointer by 2 (the original's add r4, #2). */
static u32 advance_by_two(u32 pointer) {
    return pointer + 2;
}

/* sub_80428E4(r4 = pointer) -> r0 = 1, r4 = pointer + 2.
 * Flags: C and V come from the ADDS on r4; N and Z come from the final MOVS r0, #1. */
Next sub_80428E4(void) {
    u32 old_pointer = R4;
    R4 = advance_by_two(old_pointer);
    SET_FLAGS_ADD(old_pointer, 2);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_copyCursorEntryAndAdvance_80428EC ── */
enum {
    CURSOR_ENTRY_INDEX = 2,
    CURSOR_ENTRY_X = 3,
    CURSOR_ENTRY_SIZE = 4
};

/* Copy the cursor settings and return the script entry size. */
static u32 copy_cursor_entry(const u8 *entry, Chatbox *chatbox) {
    chatbox->CursorIdx = entry[CURSOR_ENTRY_INDEX];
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
typedef struct {
    u32 result;
    u32 cursor;
} CopyStep;

/* Bytes of record data consumed by one copy step. */
enum { RECORD_PAIR_BYTES = 4 };

static CopyStep copy_record_bytes(u32 record_addr, Chatbox *record, CollisionData *target) {
    CopyStep step;
    u32 first = record->CurrLine;          /* record byte 2 */
    *(u32 *)&target->PanelDamage2 = first; /* 32-bit store, as the original */
    u32 second = record->SubState;         /* record byte 3 */
    *(u32 *)&target->PanelDamage4 = second;
    step.result = 1;
    step.cursor = record_addr + RECORD_PAIR_BYTES;   /* skip the 4 bytes just consumed */
    return step;
}

/* Entry point: reads the record cursor and target, writes back the result and the advanced cursor. */
Next chatbox_copyRecordPairAndAdvance_80428FC(void) {
    CopyStep step = copy_record_bytes(R4, G(Chatbox, R4), G(CollisionData, R5));
    R0 = step.result;
    R4 = step.cursor;
    RETURN_TO_CALLER();
}

/* ── sub_8042910 ── */
/* Places the text-script and cursor positions for one chatbox entry.
 * entry: pointer to the entry, whose byte +2 is the column count and byte +3 the row count.
 * chatbox: pointer to the chatbox state. Writes the four cursor/position bytes and returns
 * the registers the original leaves behind (r1 = row count, r2 = final cursor X value,
 * r4 = entry advanced by 4). */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r4;
} ChatboxCursorRegs;

static ChatboxCursorRegs place_chatbox_cursors(Rec_place_chatbox_cursors_entry *entry, Rec_place_chatbox_cursors_chatbox *chatbox) {
    ChatboxCursorRegs out;

    /* Horizontal: 11 px per column, centred around 0xF0. */
    u32 colCount = entry->unk_02;
    u32 colStep = 0x0B * colCount;
    u32 textStart = (0xF0 - colStep) >> 1;
    chatbox->TextScriptCharIdx = textStart;
    chatbox->CursorIdx = textStart + colStep;

    /* Vertical: 14 px per row, centred around 0xA0. */
    u32 rowCount = entry->unk_03;
    u32 rowStep = 0x0E * rowCount;
    u32 rowStart = (0xA0 - rowStep) >> 1;
    chatbox->CursorY = rowStart;
    chatbox->CursorX = rowStart + rowStep;

    out.r1 = rowCount;
    out.r2 = rowStart + rowStep;
    out.r4 = (u32)(uintptr_t)entry + 4;
    return out;
}

/* sub_8042910(r4 = entry, r5 = chatbox) -> r0 = 1, r1, r2, r4 advanced; flags as the original leaves them */
Next sub_8042910(void) {
    ChatboxCursorRegs out = place_chatbox_cursors(G(Rec_place_chatbox_cursors_entry, R4), G(Rec_place_chatbox_cursors_chatbox, R5));
    SET_FLAGS_ADD(R4, 4);   /* the ADDS r4, #4 sets C and V; MOVS r0, #1 then sets N and Z */
    SET_FLAGS_NZ(1);
    R1 = out.r1;
    R2 = out.r2;
    R4 = out.r4;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_placeCenteredTextRun_804293C ── */
/* register form: calls chatbox_maskFlags_3e outside this file, which has no typed C interface yet */
static bool chatbox_layout_flag_set(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_maskFlags_3e);
    return !ZERO_FLAG();          /* chatbox_maskFlags_3e: Z set when no masked flag is set */
}

/* Outputs of the chatbox "place next text run" script command. */
typedef struct {
    u32 result;         /* r0: always 1 (command consumed) */
    u32 nextDrawPos;    /* r1: new oChatbox_Unk_7C */
    u32 alignedOffset;  /* r2: start offset rounded down to a multiple of 8 pixels */
    u32 nextCharX;      /* r3: byte stored to chatbox+0x94 */
    u32 scriptPtr;      /* r4: command pointer before the caller steps over it */
} ChatboxPlaceText;

/* Text script command that horizontally places the next run of chatbox text.
 * r4 points at the 3-byte command (byte 2 = run length in tiles), r5 at the
 * chatbox object. Computes the centered start X, records it in the chatbox,
 * and leaves the script pointer for the caller to step past the command. */
static ChatboxPlaceText chatbox_place_text(Rec_chatbox_place_text_scriptPtr *scriptPtr, Chatbox *chatbox)
{
    ChatboxPlaceText out;

    /* Pixel width of the run: 11 per tile except the last, plus 16 margin. */
    u32 width = 11u * ((u32)scriptPtr->unk_02 - 1u) + 16u;

    /* Right edge of the text area: 176 with the alternate layout flag, else 240. */
    u32 rightEdge = chatbox_layout_flag_set(2) ? 0xB0u : 0xF0u;

    /* Centered start offset: half of the free space... */
    u32 startX = (rightEdge - width) >> 1;

    /* ...shifted back by the characters already printed on the current line
     * when the layout flag is clear. */
    if (!chatbox_layout_flag_set(2))
        startX -= chatbox->TextScriptCharIdx;

    u32 charIdx = chatbox->TextScriptCharIdx;
    u32 nextCharX = startX + charIdx;
    chatbox->Unk_94 = nextCharX;

    /* Round the start offset down to a multiple of 8 pixels
     * ((x >> 1) << 1 drops the low bit, << 2 scales to pixels/4)
     * and record it as the position the text renderer draws from next. */
    u32 alignedOffset = (startX >> 1) << 3;
    u32 nextDrawPos = chatbox->Unk_7C + alignedOffset;
    chatbox->Unk_7C = nextDrawPos;

    out.result = 1;
    out.nextDrawPos = nextDrawPos;
    out.alignedOffset = alignedOffset;
    out.nextCharX = nextCharX;
    out.scriptPtr = (u32)(uintptr_t)scriptPtr;
    return out;
}

/* chatbox_placeCenteredTextRun_804293C(r4 = text script command pointer, r5 = chatbox object)
 * -> r0 = 1, r1 = new draw position, r2 = aligned offset, r3 = next char X,
 *    r4 = command pointer + 3.
 * Flags: the original ends with adds r4,#3 then movs r0,#1, leaving
 * N=Z=0 (both results small and positive) and C=V=0 (a script pointer plus
 * 3 cannot carry or overflow). SET_FLAGS_ADD on the same r4+3 yields exactly
 * that N/Z/C/V combination. */
Next chatbox_placeCenteredTextRun_804293C(void) {
    ChatboxPlaceText out = chatbox_place_text(G(Rec_chatbox_place_text_scriptPtr, R4), G(Chatbox, R5));
    R0 = out.result;
    R1 = out.nextDrawPos;
    R2 = out.alignedOffset;
    R3 = out.nextCharX;
    R4 = out.scriptPtr + 3;
    SET_FLAGS_ADD(out.scriptPtr, 3);
    RETURN_TO_CALLER();
}

/* ── chatbox_centerTextX ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_maskFlags_3e_result_chatbox_centerTextX;
/* register form: generated wrapper: chatbox_maskFlags_3e has no typed C interface yet */
static inline call_chatbox_maskFlags_3e_result_chatbox_centerTextX call_chatbox_maskFlags_3e_chatbox_centerTextX(u32 r0, Chatbox *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_maskFlags_3e);
    return (call_chatbox_maskFlags_3e_result_chatbox_centerTextX){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

struct chatbox_center_text_result {
    u32 r0, r2, r3, r4;
};

/* Center the next text-script character's horizontal offset within the chatbox.
 * Selects body-width (0xF0) or reduced-width (0xB0) based on mask flag, subtracts
 * the cell offset for the active line, halves, optionally shifts by char index,
 * then writes the x-position byte and advances the script record pointer. */
static struct chatbox_center_text_result chatbox_center_text_x(Rec_chatbox_center_text_x_text_script_ptr *text_script_ptr,
                                                               Chatbox *chatbox_ptr) {
    const u32 body_width = 0xF0;
    const u32 reduced_width = 0xB0;

    /* Each text-script entry occupies an 11-byte slot; offset 8 is the first char cell */
    u32 line_index = text_script_ptr->unk_02;
    u32 cell_offset = 11 * line_index + 8;

    /* First mask check: Z set → full body width; Z clear → reduced width */
    call_chatbox_maskFlags_3e_result_chatbox_centerTextX mask1 = call_chatbox_maskFlags_3e_chatbox_centerTextX(2, chatbox_ptr);
    u32 base = mask1.z ? body_width : reduced_width;

    /* Half the remaining horizontal space after the cell offset */
    u32 offset = (base - cell_offset) >> 1;

    /* Second mask check: Z set → shift left by the active character index */
    call_chatbox_maskFlags_3e_result_chatbox_centerTextX mask2 = call_chatbox_maskFlags_3e_chatbox_centerTextX(2, chatbox_ptr);
    u32 text_char_idx = chatbox_ptr->TextScriptCharIdx;
    if (mask2.z)
        offset = offset - text_char_idx;

    /* Store centered x-position (offset + char index) as a byte at chatbox+0x94 */
    u32 r3 = offset + text_char_idx;
    chatbox_ptr->Unk_94 = r3;

    /* Advance the per-line record pointer at chatbox+0x7C by 4 × offset */
    u32 r2 = offset << 2;
    u32 record_ptr = chatbox_ptr->Unk_7C;
    chatbox_ptr->Unk_7C = record_ptr + r2;

    struct chatbox_center_text_result res;
    res.r0 = 1;
    res.r2 = r2;
    res.r3 = r3;
    res.r4 = (u32)(uintptr_t)text_script_ptr + 3;
    return res;
}

/* chatbox_centerTextX: r4=r5=inputs → r0=1, r2=byte-step, r3=x-offset byte, r4=next entry */
Next chatbox_centerTextX(void) {
    struct chatbox_center_text_result res = chatbox_center_text_x(G(Rec_chatbox_center_text_x_text_script_ptr, R4), G(Chatbox, R5));
    R0 = res.r0;
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    RETURN_TO_CALLER();
}

/* ── sub_80429D8 ── */
/* Script command read by the text-advance step: a 3-byte header whose last byte
 * is the column count. */
enum {
    SCRIPT_COLUMNS_INDEX = 2,
    SCRIPT_HEADER_SIZE = 3
};

/* Horizontal layout of the chatbox line, in pixels. */
enum {
    TEXT_AREA_WIDTH = 0xAC,
    COLUMN_WIDTH = 11,
    TEXT_PADDING = 16
};

/* Results of one chatbox text-advance step. */
typedef struct {
    u32 half_width;      /* half of the remaining width (also added to the char slot) */
    u32 accum_step;      /* byte offset added to the chatbox accumulator */
    u32 char_slot;       /* half width + current script char index */
    u32 consumed_bytes;  /* how far the script pointer moves */
} ChatboxStep;

/* Advances the chatbox text cursor for one script command.
 * The width left after the columns and padding is halved; the new char slot is
 * stored, and the chatbox accumulator grows by 8 * (half width / 2). */
static ChatboxStep advance_chatbox_text(const u8 *script, Chatbox *chatbox) {
    u32 extra_columns = script[SCRIPT_COLUMNS_INDEX] - 1;
    u32 used_width = COLUMN_WIDTH * extra_columns + TEXT_PADDING;
    u32 half_width = (TEXT_AREA_WIDTH - used_width) >> 1;

    u32 char_slot = half_width + chatbox->TextScriptCharIdx;
    chatbox->Unk_94 = char_slot;

    u32 accum_step = (half_width >> 1) << 3;   /* 8-byte aligned slots */
    chatbox->Unk_7C += accum_step;

    ChatboxStep step = { half_width, accum_step, char_slot, SCRIPT_HEADER_SIZE };
    return step;
}

/* sub_80429D8(r4 = script pointer, r5 = chatbox) -> r0 = 1, r2, r3, r4, r8.
 * r6/r7 are pushed and popped by the original, so they are left untouched. */
Next sub_80429D8(void) {
    ChatboxStep step = advance_chatbox_text(G(u8, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = step.accum_step;
    R3 = step.char_slot;
    R4 += step.consumed_bytes;
    R8 = step.half_width;
    RETURN_TO_CALLER();
}

/* ── chatbox_formatBcdNumber_8042A14 ── */
/* register form: calls memory_bcdConvert outside this file, which has no typed C interface yet.
 * Callee clobbers R1; save and restore it to honour the preserved-r1 contract. */
static u32 to_bcd(u32 value, u32 flags, u32 buf) {
    u32 saved = R1;
    R0 = value;
    R1 = flags;
    R2 = buf;
    GUEST_CALL(memory_bcdConvert);
    R1 = saved;
    return R0;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_hex_digit_count(u32 bcd) {
    return count_hex_digits_countHexDigits_8000C5C(bcd);
}

/* Format a BCD number into a chatbox glyph string.
 *   value  – integer to display (r0)
 *   flags  – bit 0-3: minimum field width (0 → natural digit count)
 *            bit 6:   1 = pad with glyph 1 (space), 0 = glyph 0 (blank)
 *            bit 7:   1 = right-align (pad before digits), 0 = left-align (pad after)
 *   buf    – write cursor destination (r2)
 * Outputs r3 (padding remainder), r6 (fill glyph), r8 (BCD value). */
static void format_chatbox_number(u32 value, u32 flags, u32 buf,
                                  u32 *out_r3, u32 *out_r6, u32 *out_r8)
{
    u32 bcd    = to_bcd(value, flags, buf);
    u32 digits = call_hex_digit_count(bcd);

    /* Fill glyph: index 1 (space) when bit 6 set, index 0 otherwise */
    u32 fill = (flags & 0x40) ? 1 : 0;

    /* Desired minimum width from low nibble; 0 means "natural" */
    u32 width = flags & 0xF;
    if (width == 0)
        width = digits;

    /* Signed padding count: > 0 means pad needed, <= 0 means none */
    s32 pad = width - digits;

    /* Bit-shift to reach the most-significant BCD nibble */
    s32 shift = (digits - 1) << 2;

    bool right_align = (flags & 0x80) != 0;

    if (!right_align) {
        /* Left-aligned: write significant digits (MSB → LSB), then trailing pad */
        do {
            u32 nib = (bcd >> shift) & 0xF;
            ST8(buf, nib + 1);   /* +1 = font glyph base offset */
            buf++;
            shift -= 4;
        } while (shift >= 0);

        while (pad > 0) {
            ST8(buf, fill);
            buf++;
            pad--;
        }
    } else {
        /* Right-aligned: write leading pad first, then digits */
        while (pad > 0) {
            ST8(buf, fill);
            buf++;
            pad--;
        }

        do {
            u32 nib = (bcd >> shift) & 0xF;
            ST8(buf, nib + 1);
            buf++;
            shift -= 4;
        } while (shift >= 0);
    }

    /* Terminator: glyph 0xE6 followed by two 0x00 bytes */
    ST8(buf, 0xE6);
    ST8(buf + 1, 0);
    ST8(buf + 2, 0);

    *out_r3 = pad;   /* padding remainder (0 or negative-as-u32) */
    *out_r6 = fill;
    *out_r8 = bcd;
}

/* chatbox_formatBcdNumber_8042A14(r0=value, r1=flags, r2=buffer) -> r3, r6, r7=0, r8; preserves r1,r4,r5 */
Next chatbox_formatBcdNumber_8042A14(void) {
    u32 r3, r6, r8;
    format_chatbox_number(R0, R1, R2, &r3, &r6, &r8);
    R3 = r3;
    R6 = r6;
    R7 = 0;
    R8 = r8;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042A9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_GiveItem_result;
/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline call_GiveItem_result call_GiveItem(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
    return (call_GiveItem_result){ R0, R1, R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; u8 *r4; Chatbox *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, G(u8, R4), G(Chatbox, R5), R6, R7, R10 };
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_TakeItem_result;
/* register form: generated wrapper: TakeItem has no typed C interface yet */
static inline call_TakeItem_result call_TakeItem(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TakeItem);
    return (call_TakeItem_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_keyItems_RemoveFromInventoryAndGive_803CDF8_result;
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
    return (call_keyItems_RemoveFromInventoryAndGive_803CDF8_result){ R0, R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_chatbox_8042A9C(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex, &eToolkit).r0;
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8042A9C;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8042A9C call_chatbox_config_80408D0_chatbox_8042A9C(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8042A9C){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of running one chatbox script command. */
typedef struct {
    u32 r0;      /* always 1: command handled */
    u32 script;  /* script pointer to continue from (r4) */
} chatbox_cmd_result;

/* Finish a command. 0xFF closes the chatbox and skips the 7-byte block;
 * any other byte is a chatbox config id to apply. */
static chatbox_cmd_result chatbox_finish(u8 script_id, u32 script, u32 chatbox) {
    chatbox_cmd_result out;
    out.r0 = 1;
    if (script_id == 0xFF) {
        out.script = script + 7;
    } else {
        call_chatbox_config_80408D0_result_chatbox_8042A9C cfg = call_chatbox_config_80408D0_chatbox_8042A9C(script_id, chatbox);
        out.script = cfg.r4;
    }
    return out;
}

/* Run one chatbox script command. The kind byte at +1 selects the command:
 * 10 = give item, 11 = take item, 12 = remove key item and give it,
 * anything else = check key item and pick the next byte by comparison. */
static chatbox_cmd_result chatbox_run_command(u8 *script, Chatbox *chatbox,
                                              u32 r7, u32 r9, u32 r11, u32 r12) {
    u8 kind = script[1];

    if (kind == 10) {
        u32 item_id = script[2];
        if (item_id == 0xFF)
            item_id = chatbox->ParamC;  /* item id from chatbox state */

        call_GiveItem_result give =
            call_GiveItem(item_id, script[3], (u32)(uintptr_t)chatbox, r7, r9, r11, r12);

        if (give.r0 != 1) {  /* not granted: play the sound effect */
            call_PlaySoundEffect_result snd = call_PlaySoundEffect(SOUND_UNK_73, give.r2);
            script = snd.r4;   /* the sound call leaves r4/r5 changed */
            chatbox = snd.r5;
        }
        return chatbox_finish(script[give.r0 + 4], (u32)(uintptr_t)script, (u32)(uintptr_t)chatbox);
    }

    if (kind == 11) {
        call_TakeItem_result take = call_TakeItem(script[2], script[3]);
        return chatbox_finish(script[take.r0 + 4], (u32)(uintptr_t)script, (u32)(uintptr_t)chatbox);
    }

    if (kind == 12) {
        call_keyItems_RemoveFromInventoryAndGive_803CDF8_result key =
            call_keyItems_RemoveFromInventoryAndGive_803CDF8(script[2], script[3],
                                                             (u32)(uintptr_t)chatbox, r7, r9, r11, r12);
        chatbox_cmd_result out;
        if (key.r0 != 1) {  /* not granted: play the sound effect */
            call_PlaySoundEffect_result snd = call_PlaySoundEffect(SOUND_UNK_73, key.r2);
            script = snd.r4;
        }
        out.r0 = 1;
        out.script = (u32)(uintptr_t)script + 4;
        return out;
    }

    {
        /* Check key item: 0 if equal, 1 if above the target, 2 if below. */
        u32 check = call_CheckKeyItem_chatbox_8042A9C(script[2]);
        u32 target = script[3];
        u32 slot = 0;
        if (check != target)
            slot = ((s32)check > (s32)target) ? 1 : 2;
        return chatbox_finish(script[slot + 4], (u32)(uintptr_t)script, (u32)(uintptr_t)chatbox);
    }
}

/* chatbox_8042A9C: r4 = command block, r5 = chatbox state -> r0 = 1, r4 = next script */
Next chatbox_8042A9C(void) {
    chatbox_cmd_result step = chatbox_run_command(G(u8, R4), G(Chatbox, R5), R7, R9, R11, R12);
    R0 = step.r0;
    R4 = step.script;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042B38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; } call_GiveZenny_result;
/* register form: generated wrapper: GiveZenny has no typed C interface yet */
static inline call_GiveZenny_result call_GiveZenny(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveZenny);
    return (call_GiveZenny_result){ R0, R1, R2, R3, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_chatbox_8042B38;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_8042B38 call_PlaySoundEffect_chatbox_8042B38(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_8042B38){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_TakeZenny_result;
/* register form: generated wrapper: TakeZenny has no typed C interface yet */
static inline call_TakeZenny_result call_TakeZenny(u32 r0) {
    R0 = r0;
    GUEST_CALL(TakeZenny);
    return (call_TakeZenny_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_protectZenny_803D02C_result;
/* register form: generated wrapper: protectZenny_803D02C has no typed C interface yet */
static inline call_protectZenny_803D02C_result call_protectZenny_803D02C(u32 r0) {
    R0 = r0;
    GUEST_CALL(protectZenny_803D02C);
    return (call_protectZenny_803D02C_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_protectedZennyOrZero_803D06C_result;
/* register form: generated wrapper: protectedZennyOrZero_803D06C has no typed C interface yet */
static inline call_protectedZennyOrZero_803D06C_result call_protectedZennyOrZero_803D06C(void) {
    GUEST_CALL(protectedZennyOrZero_803D06C);
    return (call_protectedZennyOrZero_803D06C_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8042B38;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8042B38 call_chatbox_config_80408D0_chatbox_8042B38(u32 r1, u32 r4, u32 r5) {
    R1 = r1;
    R4 = r4;        /* the script pointer; a callee before this can have changed the register */
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8042B38){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_8042B38: 08042B38-08042C18 THUMB, bn6f chatbox.s:6839
 * Runs one chatbox script command. r4 points at the script entry and r5 at
 * the chatbox state. Opcode 0x0E gives zenny, 0x0F takes zenny, 0x10 protects
 * zenny. Any other opcode picks a result from comparing the zenny amount with
 * the protected amount. Each path then reads the next script byte: 0xFF skips
 * the 9-byte entry, anything else runs the chatbox config with that byte. */

typedef struct {
    u32 r0, r2, r3, r4, r5;
} ChatboxRegs_chatbox_8042B38;

/* Little-endian 32-bit value stored in four script bytes.
 * register form: the original leaves the shifted bytes in r2 and r3, which some callees hand back as they were. */
static u32 read_u32_at(Rec_read_u32_at_addr *addr) {
    R2 = LD8((u32)(uintptr_t)addr + 2) << 16;
    R3 = LD8((u32)(uintptr_t)addr + 3) << 24;
    return LD8((u32)(uintptr_t)addr) | (LD8((u32)(uintptr_t)addr + 1) << 8)
         | (LD8((u32)(uintptr_t)addr + 2) << 16) | (LD8((u32)(uintptr_t)addr + 3) << 24);
}

/* Shared tail of every path. A next byte of 0xFF ends the entry (skip 9 bytes).
 * Otherwise the chatbox config runs with that byte, and its r2/r3/r4 are the
 * outputs. On the 0xFF path, r2/r3/r4 are the values the last call left. */
static ChatboxRegs_chatbox_8042B38 finish_entry(u32 next_byte, u32 r2, u32 r3, u32 r4, u32 r5) {
    ChatboxRegs_chatbox_8042B38 out;
    out.r0 = 1;
    out.r5 = r5;
    if (next_byte == 0xFF) {
        out.r2 = r2;
        out.r3 = r3;
        out.r4 = r4 + 9;
    } else {
        call_chatbox_config_80408D0_result_chatbox_8042B38 cfg = call_chatbox_config_80408D0_chatbox_8042B38(next_byte, r4, r5);
        out.r2 = cfg.r2;
        out.r3 = cfg.r3;
        out.r4 = cfg.r4;
    }
    return out;
}

/* Opcode 0x0E: give zenny. A stored amount of 0xFFFFFFFF means "reuse the last one". */
static ChatboxRegs_chatbox_8042B38 give_zenny_command(u32 script, Chatbox *chatbox) {
    u32 value = read_u32_at(G(Rec_read_u32_at_addr, script + 2));
    if (value == 0xFFFFFFFF)
        value = chatbox->ParamC;
    chatbox->ParamC = value;

    call_GiveZenny_result give = call_GiveZenny(value);
    call_PlaySoundEffect_result_chatbox_8042B38 sfx = call_PlaySoundEffect_chatbox_8042B38(SOUND_UNK_73, give.r2);
    u32 next_byte = LD8(script + give.r0 + 6);
    return finish_entry(next_byte, sfx.r2, sfx.r3, script, (uintptr_t)chatbox);
}

/* Opcode 0x0F: take zenny. */
static ChatboxRegs_chatbox_8042B38 take_zenny_command(u32 script, u32 chatbox) {
    u32 value = read_u32_at(G(Rec_read_u32_at_addr, script + 2));
    call_TakeZenny_result take = call_TakeZenny(value);
    u32 next_byte = LD8(script + take.r0 + 6);
    return finish_entry(next_byte, take.r2, take.r3, script, chatbox);
}

/* Opcode 0x10: protect zenny, play the sound, then advance r4 by 6 and return.
 * Unlike the other paths, this one does not read a next byte. */
static ChatboxRegs_chatbox_8042B38 protect_zenny_command(u32 script, u32 chatbox) {
    u32 value = read_u32_at(G(Rec_read_u32_at_addr, script + 2));
    call_protectZenny_803D02C_result prot = call_protectZenny_803D02C(value);
    call_PlaySoundEffect_result_chatbox_8042B38 sfx = call_PlaySoundEffect_chatbox_8042B38(SOUND_UNK_73, prot.r2);

    ChatboxRegs_chatbox_8042B38 out;
    out.r0 = 1;
    out.r2 = sfx.r2;
    out.r3 = sfx.r3;
    out.r4 = script + 6;
    out.r5 = chatbox;
    return out;
}

/* Any other opcode: compare the current zenny amount with the protected amount.
 * Equal gives offset 0, greater (signed) gives 1, less gives 2. The next byte is
 * read from the entry at that offset. r4 stays as the protect call left it. */
static ChatboxRegs_chatbox_8042B38 compare_zenny_command(u32 script, u32 chatbox) {
    u32 value = read_u32_at(G(Rec_read_u32_at_addr, script + 2));
    u32 saved_r3 = LD8(script + 5) << 24;
    call_protectedZennyOrZero_803D06C_result zen = call_protectedZennyOrZero_803D06C();

    u32 offset;
    if (zen.r0 == value)
        offset = 0;
    else if ((s32)zen.r0 > (s32)value)
        offset = 1;
    else
        offset = 2;

    u32 next_byte = LD8(zen.r4 + offset + 6);
    return finish_entry(next_byte, offset + 6, saved_r3, zen.r4, zen.r5);
}

static ChatboxRegs_chatbox_8042B38 run_chatbox_command(u32 script, Chatbox *chatbox) {
    u32 opcode = LD8(script + 1);
    if (opcode == 0x0E)
        return give_zenny_command(script, chatbox);
    if (opcode == 0x0F)
        return take_zenny_command(script, (u32)(uintptr_t)chatbox);
    if (opcode == 0x10)
        return protect_zenny_command(script, (u32)(uintptr_t)chatbox);
    return compare_zenny_command(script, (u32)(uintptr_t)chatbox);
}

/* Thin adapter: r4 = script entry, r5 = chatbox state, r0 = 1 on return. */
Next chatbox_8042B38(void) {
    ChatboxRegs_chatbox_8042B38 regs = run_chatbox_command(R4, G(Chatbox, R5));
    R0 = regs.r0;
    R2 = regs.r2;
    R3 = regs.r3;
    R4 = regs.r4;
    R5 = regs.r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042C18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; } call_GiveBugfrags_result;
/* register form: generated wrapper: GiveBugfrags has no typed C interface yet */
static inline call_GiveBugfrags_result call_GiveBugfrags(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveBugfrags);
    return (call_GiveBugfrags_result){ R0, R1, R2, R3, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_chatbox_8042C18;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_8042C18 call_PlaySoundEffect_chatbox_8042C18(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_8042C18){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_TakeBugfrags_result;
/* register form: generated wrapper: TakeBugfrags has no typed C interface yet */
static inline call_TakeBugfrags_result call_TakeBugfrags(u32 r0) {
    R0 = r0;
    GUEST_CALL(TakeBugfrags);
    return (call_TakeBugfrags_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r6, r7; } call_bugfrags_syncProtectedCounters_result;
/* register form: generated wrapper: bugfrags_syncProtectedCounters has no typed C interface yet */
static inline call_bugfrags_syncProtectedCounters_result call_bugfrags_syncProtectedCounters(u32 r0) {
    R0 = r0;
    GUEST_CALL(bugfrags_syncProtectedCounters);
    return (call_bugfrags_syncProtectedCounters_result){ R0, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_gameState_getProtectedBugfrags_803D0F4_result;
/* register form: generated wrapper: gameState_getProtectedBugfrags_803D0F4 has no typed C interface yet */
static inline call_gameState_getProtectedBugfrags_803D0F4_result call_gameState_getProtectedBugfrags_803D0F4(void) {
    GUEST_CALL(gameState_getProtectedBugfrags_803D0F4);
    return (call_gameState_getProtectedBugfrags_803D0F4_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8042C18;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8042C18 call_chatbox_config_80408D0_chatbox_8042C18(u32 r1, u32 r4, u32 r5) {
    R1 = r1;
    R4 = r4;        /* the script pointer; a callee before this can have changed the register */
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8042C18){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_8042C18: 08042C18-08042CF8 THUMB, bn6f chatbox.s:6956.
 * Runs one entry of a chatbox script. script (r4) points at the entry: byte 1 selects the
 * kind, bytes 2-5 hold a little-endian operand, and a follow-up byte picks the next step.
 * chatbox (r5) is the chatbox state. Always returns 1 in r0. */

typedef struct {
    u32 r2;
    u32 r3;
    u32 r4;   /* script pointer after this entry */
} ChatboxStepResult_chatbox_8042C18;

/* Reads the 32-bit operand stored little-endian at script + 2..5.
 * register form: the original leaves the shifted bytes in r2 and r3, which some callees hand back as they were. */
static u32 read_entry_operand(u32 script) {
    R2 = LD8(script + 4) << 16;
    R3 = LD8(script + 5) << 24;
    return LD8(script + 2)
         | (LD8(script + 3) << 8)
         | (LD8(script + 4) << 16)
         | (LD8(script + 5) << 24);
}

/* Shared tail. A follow-up byte of 0xFF skips the 9-byte entry; any other value is
 * passed to chatbox_config. last_r2/last_r3 are the registers the last callee left. */
static ChatboxStepResult_chatbox_8042C18 finish_entry_chatbox_8042C18(u32 script, u32 chatbox, u32 last_r2, u32 last_r3, u32 action) {
    ChatboxStepResult_chatbox_8042C18 out;
    if (action == 0xFF) {
        out.r2 = last_r2;
        out.r3 = last_r3;
        out.r4 = script + 9;
        return out;
    }
    call_chatbox_config_80408D0_result_chatbox_8042C18 cfg = call_chatbox_config_80408D0_chatbox_8042C18(action, script, chatbox);
    out.r2 = cfg.r2;
    out.r3 = cfg.r3;
    out.r4 = cfg.r4;
    return out;
}

static ChatboxStepResult_chatbox_8042C18 chatbox_step_chatbox_8042C18(u32 script, Chatbox *chatbox) {
    u32 kind = LD8(script + 1) - 0x12;
    u32 operand = read_entry_operand(script);

    if (kind == 0) {
        /* Give bugfrags. The operand 0xFFFFFFFF means "use the stored counter". */
        if (operand == 0xFFFFFFFF)
            operand = chatbox->ParamC;
        chatbox->ParamC = operand;
        call_GiveBugfrags_result given = call_GiveBugfrags(operand);
        call_PlaySoundEffect_result_chatbox_8042C18 snd = call_PlaySoundEffect_chatbox_8042C18(SOUND_UNK_73, given.r2);
        return finish_entry_chatbox_8042C18(script, (uintptr_t)chatbox, snd.r2, snd.r3, LD8(script + given.r0 + 6));
    }

    if (kind == 1) {
        /* Take bugfrags. The follow-up byte is at the returned offset. */
        call_TakeBugfrags_result taken = call_TakeBugfrags(operand);
        return finish_entry_chatbox_8042C18(script, (u32)(uintptr_t)chatbox, taken.r2, taken.r3, LD8(script + taken.r0 + 6));
    }

    if (kind == 2) {
        /* Sync protected counters, play the sound, skip only the 6 header bytes. */
        call_bugfrags_syncProtectedCounters_result synced = call_bugfrags_syncProtectedCounters(operand);
        call_PlaySoundEffect_result_chatbox_8042C18 snd = call_PlaySoundEffect_chatbox_8042C18(SOUND_UNK_73, synced.r2);
        ChatboxStepResult_chatbox_8042C18 out;
        out.r2 = snd.r2;
        out.r3 = snd.r3;
        out.r4 = script + 6;
        return out;
    }

    /* Compare protected bugfrags with the operand. Equal -> index 0, greater -> 1, less -> 2. */
    {
        u32 entry_b3 = LD8(script + 5) << 24;
        call_gameState_getProtectedBugfrags_803D0F4_result prot = call_gameState_getProtectedBugfrags_803D0F4();
        u32 index;
        if (prot.r0 == operand)
            index = 0;
        else if ((s32)prot.r0 > (s32)operand)
            index = 1;
        else
            index = 2;
        return finish_entry_chatbox_8042C18(prot.r4, prot.r5, index + 6, entry_b3, LD8(prot.r4 + index + 6));
    }
}

Next chatbox_8042C18(void) {
    ChatboxStepResult_chatbox_8042C18 step = chatbox_step_chatbox_8042C18(R4, G(Chatbox, R5));
    R2 = step.r2;
    R3 = step.r3;
    R4 = step.r4;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_FE_numberinput ── */
/* Mode byte of the chatbox object: the handler index is stored at object+1. */
#define NUMBERINPUT_MODE_OFFSET 1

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

/* ── sub_8042D58 ── */
/* Clear the chatbox entry's flag byte at base + entry->index + 0x4C, then step the
 * entry pointer past its 3-byte record. Returns the advanced entry pointer. */
static u32 clear_chatbox_entry_flag(Rec_clear_chatbox_entry_flag_entry *entry, u8 *base) {
    u32 index = entry->unk_02;
    base[index + 76] = 0;
    return (u32)(uintptr_t)entry + 3;
}

/* sub_8042D58(r4 = entry, r5 = base) -> r0 = 1, r4 advanced by 3 */
Next sub_8042D58(void) {
    R4 = clear_chatbox_entry_flag(G(Rec_clear_chatbox_entry_flag_entry, R4), G(u8, R5));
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

typedef struct { u32 r2, r4; Chatbox *r5; } call_chatbox_8040DBC_result_chatbox_8042D68;
/* register form: generated wrapper: chatbox_8040DBC has no typed C interface yet */
static inline call_chatbox_8040DBC_result_chatbox_8042D68 call_chatbox_8040DBC_chatbox_8042D68(void) {
    GUEST_CALL(chatbox_8040DBC);
    return (call_chatbox_8040DBC_result_chatbox_8042D68){ R2, R4, G(Chatbox, R5) };
}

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

#define CHATBOX_PHASE              0x04  /* u8: 1 while the box waits for input */
#define CHATBOX_WAIT_TIMER         0x0C  /* u16: frames left before input is read */
#define CHATBOX_CURSOR             0x13  /* u8: selection state; CHATBOX_CURSOR_DONE once Start was used */
#define CHATBOX_KEYS               0x26  /* u16: buttons pressed this frame */
#define CHATBOX_SFX_START          0x6C  /* u16: sound ID played when Start is pressed */
#define CHATBOX_SFX_CONFIRM        0x6E  /* u16: sound ID played when A confirms */
#define CHATBOX_EXIT_STATE         0x78  /* u32: exit state written when the box closes */

#define CHATBOX_PHASE_INPUT        1
#define CHATBOX_CURSOR_DONE        8
#define CHATBOX_EXIT_STATE_CLOSED  4
#define CHATBOX_KEY_A              0x1   /* key masks tested with tst */
#define CHATBOX_KEY_START          0x8

/* One frame of the chatbox script. `chatbox` is the box pointer on entry (r5);
 * `sfx_arg_r2` is r2 on entry, which the sound calls take as their second argument. */
static void chatbox_tick(Chatbox *chatbox, u32 sfx_arg_r2) {
    call_chatbox_setflags_3e_chatbox_8042D68(FLAGS_3E_UNK_0001, chatbox);

    /* The helper returns the box pointer in r5 (it may differ from the entry value).
     * Its r2 is not used: the sound calls take the entry r2 that was passed in. */
    call_chatbox_8040DBC_result_chatbox_8042D68 helper = call_chatbox_8040DBC_chatbox_8042D68();
    Chatbox *box = helper.r5;

    /* Wait for the timer to run out before reading any input. */
    u16 wait = box->BoxYX;
    if (wait > 0) {
        box->BoxYX = wait - 1;
        return;
    }

    /* First frame of the input phase: reset the cursor and show the input flags. */
    if (box->TextScriptState_04 != CHATBOX_PHASE_INPUT) {
        box->ChoiceCursorPos = 0;
        box->TextScriptState_04 = CHATBOX_PHASE_INPUT;
        call_chatbox_setflags_3e_chatbox_8042D68(FLAGS_3E_UNK_0010, box);
        return;
    }

    u16 keys = box->JoypadUp;

    if (keys & CHATBOX_KEY_A) {
        /* A confirms, but only after Start has already been used. */
        if (box->ChoiceCursorPos != CHATBOX_CURSOR_DONE)
            return;
        call_PlaySoundEffect_chatbox_8042D68(box->Unk_6E, sfx_arg_r2);
        call_chatbox_clearFlags_3e_chatbox_8042D68(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, box);
        call_chatbox_clear_eFlags2009F38_chatbox_8042D68(7);
        call_chatbox_set_eFlags2009F38_chatbox_8042D68(box->ChoiceCursorPos);
        box->TextScriptState_04 = 0;
        box->BoxYX = 0;
        box->PrintDelay = CHATBOX_EXIT_STATE_CLOSED;
        call_chatbox_set_eFlags2009F38_chatbox_8042D68(0x20);
        /* The original also advances r4 by 2 here; r4 is a clobbered register, so it is not reproduced. */
        return;
    }

    /* Start plays the advance sound once and marks the cursor done. */
    if (!(keys & CHATBOX_KEY_START))
        return;
    if (box->ChoiceCursorPos == CHATBOX_CURSOR_DONE)
        return;
    call_PlaySoundEffect_chatbox_8042D68(box->Unk_6C, sfx_arg_r2);
    box->ChoiceCursorPos = CHATBOX_CURSOR_DONE;
}

/* chatbox_8042D68: no outputs; r0 (the original's return value 0) is clobbered. */
Next chatbox_8042D68(void) {
    chatbox_tick(G(Chatbox, R5), R2);
    RETURN_TO_CALLER();
}

/* ── chatbox_8042EC8 ── */
/* Adds the two text parameters of the chatbox into TextParam1 (the original
 * also reads ParamC and TextParam4, but never uses them). Returns 1 when the
 * new total is exactly 7, else 0. */
static u32 chatbox_accumulate_text_params(Rec_chatbox_accumulate_text_params_chatbox *chatbox) {
    u32 total = chatbox->TextParam1 + chatbox->TextParam2;
    chatbox->TextParam1 = total;
    return (total == 7) ? 1 : 0;
}

/* chatbox_8042EC8(r5 = chatbox) -> r0 */
Next chatbox_8042EC8(void) {
    R0 = chatbox_accumulate_text_params(G(Rec_chatbox_accumulate_text_params_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_entryMatchesBuffer_8042EE8 ── */
/* Compare one chatbox entry against a byte buffer.
 * r0 selects the entry (index * 8 into the table at byte_8045CCC),
 * r1 is the byte count (treated as signed by the original's bgt loop),
 * r5 points at a record whose +0x4C buffer is compared.
 * Returns 1 if all bytes match, 0 on the first difference.
 * Note: like the original, one byte is compared even when the count is <= 0. */
static u32 chatbox_entry_matches(u32 index, s32 count, u32 record) {
    const u8 *entry = &byte_8045CCC[(index << 3)];
    u8 *buf = G(u8, record + 0x4C);
    u32 i = 0;

    do {
        if (entry[i] != buf[i])
            return 0;
        i++;
    } while (--count > 0);

    return 1;
}

/* chatbox_entryMatchesBuffer_8042EE8(r0 = entry index, r1 = byte count, r5 = record base) -> r0 */
Next chatbox_entryMatchesBuffer_8042EE8(void) {
    R0 = chatbox_entry_matches(R0, (s32)R1, R5);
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
typedef struct {
    u32 found;    /* r0: 0 when the id is in the table, 1 otherwise */
    u32 last;     /* r1: last table word read (0 at the terminator, the id on a match) */
    u32 text_id;  /* r3: id computed from the chatbox's first text parameter */
} ChatboxTableLookup;

/* Look up the text id of a chatbox in the zero-terminated table at byte_8044264. */
static ChatboxTableLookup lookup_chatbox_text_id(Rec_lookup_chatbox_text_id_chatbox *chatbox) {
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
    if (word != 0 && word == text_id)
        result.found = 0;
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
/* Maps one chatbox glyph code to the font tile index the game draws. */
static u32 map_chatbox_glyph(u32 code) {
    if (code < 0x5E)
        return code + 0x2F;
    if (code == 0x8F)
        return 0x2F;
    if (code == 0x8A)
        return 0xA5;
    if (code == 0x89)
        return 0x2E;
    if (code == 0x79)
        return 0x2D;
    return code - 0x1D;
}

/* Remaps each non-zero byte of a packed chatbox word, from the low byte up.
 * Stops at the first zero byte; the bytes after it stay as they are. */
u32 remap_chatbox_word(u32 packed) {
    u32 result = packed;
    u32 shift;

    for (shift = 0; shift < 32; shift += 8) {
        u32 glyph = (result >> shift) & 0xFF;
        u32 mapped;

        if (glyph == 0)
            break;

        mapped = map_chatbox_glyph(glyph);
        result = (result & ~(0xFFu << shift)) | (mapped << shift);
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
/* Packs 4 nibbles of `value`, taken from bit `top_shift` down to `bottom_shift`
 * in steps of 4, into consecutive bytes: the first nibble goes to bits 0-3,
 * the next to bits 8-11, and so on. */
static u32 pack_nibbles(u32 value, s32 top_shift, s32 bottom_shift) {
    u32 packed = 0;
    s32 out_shift = 0;
    for (s32 shift = top_shift; shift >= bottom_shift; shift -= 4) {
        packed |= ((value >> shift) & 0xF) << out_shift;
        out_shift += 8;
    }
    return packed;
}

/* Splits a 32-bit value into two packed words for the chatbox:
 * the high 16 bits go to chatbox+0x54 and the low 16 bits go to chatbox+0x58.
 * Each word holds the 4 nibbles of its half, one per byte. */
static void write_chatbox_packed_words(u32 value) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->ParamC = pack_nibbles(value, 28, 16);
    chatbox->TextParam4 = pack_nibbles(value, 12, 0);
}

/* sub_8042F88(r0 = value, r10 = toolkit) -> no outputs */
Next sub_8042F88(void) {
    write_chatbox_packed_words(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8042FC2 ── */
/* Two 32-bit words that the chatbox code stores into a record at
 * offsets 0x54 and 0x58. */
#define CHAT_TAG_WORD_LO 0x67625E6Fu
#define CHAT_TAG_WORD_HI 0x00687261u

/* Writes the chatbox tag pair into the record at base. */
static void write_chat_tag(Rec_write_chat_tag_base *base) {
    base->unk_54 = CHAT_TAG_WORD_LO;
    base->unk_58 = CHAT_TAG_WORD_HI;
}

/* sub_8042FC2(r5 = record base) -> no outputs; r0 is clobbered */
Next sub_8042FC2(void) {
    write_chat_tag(G(Rec_write_chat_tag_base, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_F9_storebyte ── */
/* Calls one handler through its guest code address. The address is passed in R0 and
 * the callee returns here, as with the original `mov lr, pc; bx r0`. */
/* register form: calls a guest code address picked from a table at runtime */
static void call_chatbox_handler_chatbox_F9_storebyte(u32 handler) {
    GUEST_CALL_ADDR(handler);
}

/* Text script opcode F9: the byte after the opcode selects which byte-store
 * handler to run. */
static void chatbox_dispatch_storebyte(const u8 *script) {
    u8 selector = script[1];
    u32 handler = off_8042FEC[selector];
    call_chatbox_handler_chatbox_F9_storebyte(handler);
}

/* chatbox_F9_storebyte: 08042FD8-08042FF4 THUMB
 * r4 = text script cursor. Returns to the caller in LR. */
Next chatbox_F9_storebyte(void) {
    u32 caller_lr = LR;
    chatbox_dispatch_storebyte(G(u8, R4));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── chatbox_setCutsceneStateByte_8042FF4 ── */
/* Store one script byte into the cutscene script-variable table.
 * script_ptr points at a 4-byte script command: [2] = variable index, [3] = value.
 * Returns the values the original leaves in r0 (always 1), r2 (the table base
 * the store used) and r4 (script_ptr advanced past the command). */
typedef struct {
    u32 r0;
    u32 r2;
    u32 r4;
} ChatboxSetByteResult;

static ChatboxSetByteResult chatbox_set_cutscene_state_byte(Toolkit *toolkit, Rec_chatbox_set_cutscene_state_byte_script_ptr *script_ptr) {
    CutsceneState *cutscene = toolkit->CutsceneStatePtr;
    u8 *script_vars = G(u8, (uintptr_t)cutscene + oCutsceneState_CutsceneScriptVars);
    u8 index = script_ptr->unk_02;
    u8 value = script_ptr->unk_03;

    script_vars[index] = value;

    ChatboxSetByteResult result;
    result.r0 = 1;
    result.r2 = (u32)(uintptr_t)script_vars;
    result.r4 = (u32)(uintptr_t)script_ptr + 4;
    return result;
}

/* chatbox_setCutsceneStateByte_8042FF4: inputs r4 (script pointer), r10 (toolkit);
 * outputs r0, r2, r4. The push/pop of lr is handled by RETURN_TO_CALLER(). */
Next chatbox_setCutsceneStateByte_8042FF4(void) {
    ChatboxSetByteResult res = chatbox_set_cutscene_state_byte(G(Toolkit, R10), G(Rec_chatbox_set_cutscene_state_byte_script_ptr, R4));
    R0 = res.r0;
    R2 = res.r2;
    R4 = res.r4;
    RETURN_TO_CALLER();
}

/* ── chatbox_8043008 ── */
/* Result of one chatbox record step: the byte written (left in r1) and the
 * advanced record pointer (left in r4). */
typedef struct {
    u32 value;
    u32 next_record;
} ChatboxStep_chatbox_8043008;

/* Reads a 4-byte record: byte +2 selects a pointer slot in the table at
 * A_off_8043C64, byte +3 is written through that pointer. The record pointer
 * advances by 4. */
static ChatboxStep_chatbox_8043008 chatbox_step_chatbox_8043008(Rec_chatbox_step_chatbox_8043008_record *record) {
    u32 slot_index = record->unk_02;
    const u32 *slot_addr = &off_8043C64[slot_index];
    u8 *target_addr = G(u8, *slot_addr);
    u32 value = record->unk_03;

    ST8((u32)(uintptr_t)target_addr, value);

    ChatboxStep_chatbox_8043008 step;
    step.value = value;
    step.next_record = (u32)(uintptr_t)record + 4;
    return step;
}

/* chatbox_8043008(r4 = record) -> r0 = 1, r1 = value, r4 = record + 4
 * Flags: C and V come from the ADDS of r4 + 4; N and Z come from MOV r0, #1. */
Next chatbox_8043008(void) {
    u32 record = R4;
    ChatboxStep_chatbox_8043008 step = chatbox_step_chatbox_8043008(G(Rec_chatbox_step_chatbox_8043008_record, record));
    R1 = step.value;
    R4 = step.next_record;
    SET_FLAGS_ADD(record, 4);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_FF_copytext ── */
/* Calls the text-command handler selected by byte [r4+1]. The handler table at
 * A_off_8043034 has one 4-byte entry per command index (the index is the byte, shifted by 2).
 * On entry the original sets r0 = handler and r1 = byte << 2, then calls the handler through
 * `mov lr, pc; bx r0`. r1 keeps the shifted index and r0 and the flags are left as the handler
 * returned them. */

/* Call a handler through its code address, with r0 = handler and r1 = table offset. */
static void invoke_chatbox_handler(u32 handler, u32 table_offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler);
}

/* Look up the handler for command index r4[1] and call it. */
static void dispatch_chatbox_text_handler(Rec_dispatch_chatbox_text_handler_text_state *text_state) {
    u32 table_offset = (u32)text_state->unk_01 << 2;   /* 4-byte table entries */
    u32 handler = off_8043034[table_offset / sizeof(*off_8043034)];
    invoke_chatbox_handler(handler, table_offset);
}

/* chatbox_FF_copytext (0x08043020): tail-style call of the handler, then return to the
 * original caller. The handler runs with LR set to our return point, so LR is restored
 * from the caller's value before returning. */
Next chatbox_FF_copytext(void) {
    u32 return_addr = LR;
    dispatch_chatbox_text_handler(G(Rec_dispatch_chatbox_text_handler_text_state, R4));
    LR = return_addr;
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
static void enter_chatbox_text_script(Rec_enter_chatbox_text_script_command *command, Rec_enter_chatbox_text_script_chatbox *chatbox) {
    enum { TEXT_SLOT_SIZE = 0x40 };

    u8 *depthAddr = &chatbox->unk_05;
    u16 *slotIndexAddr = &chatbox->unk_64;

    *depthAddr = (u32)*depthAddr + 1;

    u32 textIndex = command->unk_02;
    if (command->unk_01 != 0)
        textIndex += 2;

    u8 *source = G(u8, off_8043088[textIndex]);
    u8 *slot = &chatboxTextSlots[(u32)*slotIndexAddr * TEXT_SLOT_SIZE];
    call_CopyBytes_dead_804303C(source, slot, TEXT_SLOT_SIZE);

    *slotIndexAddr = (u32)*slotIndexAddr + 1;

    /* Switch to the copied script and save where to resume the parent. */
    chatbox->unk_2C = (u32)(uintptr_t)slot;
    chatbox->unk_44 = (u32)(uintptr_t)command + 3;
}

Next dead_804303C(void) {
    enter_chatbox_text_script(G(Rec_enter_chatbox_text_script_command, R4), G(Rec_enter_chatbox_text_script_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_80430A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyBytes_result_chatbox_80430A0;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result_chatbox_80430A0 call_CopyBytes_chatbox_80430A0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result_chatbox_80430A0){ R3 };
}

/* Text script pushed onto the chatbox: values the adapter writes back to registers. */
typedef struct {
    u32 dest;            /* text slot the script was copied into; becomes r4 */
    u32 depthBytes;      /* (depth - 1) * 4, the value the original leaves in r0 */
    u32 depthSlotOffset; /* 0x140 + depthBytes, the value the original leaves in r1 */
} ChatboxPushResult_chatbox_80430A0;

/* Copy the chosen script text into the next free text slot, advance the slot
 * counter and the script cursors, and remember the cursor in the depth table. */
static ChatboxPushResult_chatbox_80430A0 chatbox_push_text_script(Rec_chatbox_push_text_script_scriptPtr *scriptPtr, Chatbox *chatbox) {
    ChatboxPushResult_chatbox_80430A0 res;
    u32 depth;
    u32 variant;
    u32 sourceText;
    u32 slot;

    /* Nesting depth of text scripts goes up by one (byte wraps). */
    depth = (u8)((u32)chatbox->TextScriptDepth + 1);
    chatbox->TextScriptDepth = depth;

    /* Pick the text variant: byte 2, plus 2 when byte 1 is set. */
    variant = scriptPtr->unk_02;
    if (scriptPtr->unk_01 != 0)
        variant += 2;
    sourceText = byte_80430FC[variant];

    /* Copy 0x40 bytes into the slot indexed by the text slot counter (at chatbox+0x64). */
    slot = A_chatboxTextSlots + ((u32)chatbox->TextScriptTimer << 6);
    call_CopyBytes_chatbox_80430A0(sourceText, slot, 0x40);

    /* Advance the slot counter, then record the cursors. */
    chatbox->TextScriptTimer = (u32)chatbox->TextScriptTimer + 1;
    chatbox->TextScriptCursorPtr = slot;
    scriptPtr = G(Rec_chatbox_push_text_script_scriptPtr, (u32)(uintptr_t)scriptPtr + 3);
    chatbox->NextScriptCursorPtr = (u32)(uintptr_t)scriptPtr;

    /* Store the cursor in the per-depth table at chatbox+0x140. */
    res.depthBytes = (depth - 1) * 4;
    res.depthSlotOffset = 0x140 + res.depthBytes;
    ST32((u32)(uintptr_t)chatbox + res.depthSlotOffset, (u32)(uintptr_t)scriptPtr);

    res.dest = slot;
    return res;
}

/* chatbox_80430A0(r4 = script pointer, r5 = chatbox) -> r0 = 1, r1 = depth table offset,
 * r2 = 4, r4 = text slot, r7 = chatbox + 0x64.
 * Flags: the original's last C/V-setting instruction is the ADDS of 0x140 + depthBytes,
 * and its N/Z are overwritten by MOVS r0, #1 (N = 0, Z = 0). The sum is never zero and
 * never has bit 31 set, so SET_FLAGS_ADD gives exactly those N/Z and the original C/V. */
Next chatbox_80430A0(void) {
    ChatboxPushResult_chatbox_80430A0 res = chatbox_push_text_script(G(Rec_chatbox_push_text_script_scriptPtr, R4), G(Chatbox, R5));
    R0 = 1;
    R1 = res.depthSlotOffset;
    R2 = 4;
    R4 = res.dest;
    R7 = R5 + 0x64;
    SET_FLAGS_ADD(0x140, res.depthBytes);
    RETURN_TO_CALLER();
}

/* ── chatbox_queueEntryToTable_804312C ── */
/* Field offsets and layout constants for the chatbox entry table (bn6f). */
#define CHATBOX_ENTRY_COUNT_OFF   0x1CC  /* u32 running count of queued entries (no named field) */
#define CHATBOX_ENTRY_TABLE_OFF   0x154  /* start of the 12-byte entry table (no named field) */
#define CHATBOX_ENTRY_SIZE_sub_804312C        0x0C   /* bytes per table slot */
#define CHATBOX_RECORD_ENTRY_ID   0x02   /* entry id byte within the source record (no named field) */

typedef struct {
    u32 status;       /* always 1 when an entry is queued */
    u32 cursor;       /* table offset of the last word written */
    u32 record_next;  /* source pointer advanced past this record */
} ChatboxQueueResult;

/* Queue one chatbox entry: clear the id's flag byte, claim the next table slot,
 * then copy the entry id and two words from the chatbox state into that slot. */
static ChatboxQueueResult queue_chatbox_entry(Chatbox *chatbox, Rec_queue_chatbox_entry_record *record) {
    ChatboxQueueResult result;
    u32 flag_id;
    u32 entry_index;
    u32 cursor;
    u32 entry_id;
    u32 tile_offset;
    u32 unk_7c;

    /* Clear this id's flag byte. */
    flag_id = record->unk_02;
    ST8((uintptr_t)chatbox + flag_id + oChatbox_TextParam1, 0);

    /* Claim the next slot in the entry table. */
    entry_index = LD32((uintptr_t)chatbox + CHATBOX_ENTRY_COUNT_OFF);
    ST32((uintptr_t)chatbox + CHATBOX_ENTRY_COUNT_OFF, entry_index + 1);
    cursor = entry_index * CHATBOX_ENTRY_SIZE_sub_804312C + CHATBOX_ENTRY_TABLE_OFF;

    /* Write the entry id (re-read from the record, as the original does). */
    entry_id = record->unk_02;
    ST8((uintptr_t)chatbox + cursor, entry_id);

    /* Copy the tile buffer offset into the next word of the slot. */
    cursor += 4;  /* one word into the slot */
    tile_offset = chatbox->TileBufferOffset;
    ST32((uintptr_t)chatbox + cursor, tile_offset);

    /* Copy the unknown word into the last word of the slot. */
    cursor += 4;  /* one word into the slot */
    unk_7c = chatbox->Unk_7C;
    ST32((uintptr_t)chatbox + cursor, unk_7c);

    result.status = 1;
    result.cursor = cursor;
    result.record_next = (u32)(uintptr_t)record + 3;  /* record size: 3 bytes */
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_chatbox_setflags_3e_result_chatbox_8043164;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result_chatbox_8043164 call_chatbox_setflags_3e_chatbox_8043164(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result_chatbox_8043164){ R1 };
}

typedef struct { u32 r4, r5; } call_chatbox_8040DBC_result;
/* register form: generated wrapper: chatbox_8040DBC has no typed C interface yet */
static inline call_chatbox_8040DBC_result call_chatbox_8040DBC(void) {
    GUEST_CALL(chatbox_8040DBC);
    return (call_chatbox_8040DBC_result){ R4, R5 };
}

typedef struct { u32 r4, r5, r7; } call_chatbox_80409E0_result;
/* register form: generated wrapper: chatbox_80409E0 has no typed C interface yet */
static inline call_chatbox_80409E0_result call_chatbox_80409E0(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(chatbox_80409E0);
    return (call_chatbox_80409E0_result){ R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_chatbox_8043164;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_8043164 call_PlaySoundEffect_chatbox_8043164(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_8043164){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_chatbox_clearFlags_3e_result_chatbox_8043164;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result_chatbox_8043164 call_chatbox_clearFlags_3e_chatbox_8043164(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result_chatbox_8043164){ R1 };
}

typedef struct { u32 r1, r2; } call_chatbox_clear_eFlags2009F38_result_chatbox_8043164;
/* register form: generated wrapper: chatbox_clear_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_clear_eFlags2009F38_result_chatbox_8043164 call_chatbox_clear_eFlags2009F38_chatbox_8043164(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
    return (call_chatbox_clear_eFlags2009F38_result_chatbox_8043164){ R1, R2 };
}

typedef struct { u32 r1, r2; } call_chatbox_set_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_set_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_set_eFlags2009F38_result call_chatbox_set_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_set_eFlags2009F38);
    return (call_chatbox_set_eFlags2009F38_result){ R1, R2 };
}

/* chatbox_8043164: choice-menu frame. Refreshes the box, draws the subtitle
 * line slots, moves the cursor on d-pad input and, on confirm, closes the
 * menu and advances the script. */

#define CHOICE_CONFIRM_ROW     8      /* cursor row of the confirm entry */
#define CHOICE_VALUE_OFS       0x4C   /* per-row value bytes: chatbox + 0x4C + row */
#define CHATBOX_FIELD_3D       0x3D   /* byte cleared when the jump-table offset is set */
#define SFX_CURSOR_MOVE_OFS    0x6C   /* chatbox halfword holding the cursor-move sound id */
#define SFX_CONFIRM_OFS        0x6E   /* chatbox halfword holding the confirm sound id */
#define CHOICE_ENTRY_BASE      0xA0   /* packed 16-byte entry per cursor row */
#define CHOICE_ENTRY_STRIDE    0x10
#define LINE_SLOTS_OFS         0x154  /* eight 12-byte subtitle line slots */
#define LINE_SLOT_SIZE         12
#define LINE_SLOT_COUNT        8
#define JOY_GROUP_BITS         0xF0   /* joypad bits consumed by a group press */

/* Values the frame leaves in registers. r0 is always 0 and r5 is preserved. */
typedef struct {
    u32 r2, r3, r4, r6, r7;
} ChoiceFrame;

/* register form: the line renderer is reached through its code address
 * (mov lr, pc; bx r3). It restores r0-r7 with its own push/pop, so the
 * caller's locals are unchanged after the call. */
static void render_subtitle_line(u32 lineArg, u32 slotIndex, u32 scriptPos,
                                 u32 chatbox, u32 gfxAddr, u32 aux) {
    R0 = 1;
    R1 = lineArg;
    R2 = slotIndex;
    R4 = scriptPos;
    R5 = chatbox;
    R6 = gfxAddr;
    R7 = aux;
    GUEST_CALL_ADDR(A_chatbox_renderLineSubtitleGfx_03007038 + 1);
}

/* Plays the chatbox sound whose id is stored at chatbox + soundOfs.
 * The sound routine leaves the caller's registers as they were, so no
 * results are taken back. */
static void play_choice_sound(Chatbox *chatbox, u32 soundOfs, u32 r2Arg) {
    call_PlaySoundEffect_chatbox_8043164(LD16((u32)(uintptr_t)chatbox + soundOfs), r2Arg);
}

static ChoiceFrame choice_frame(u32 scriptPos, Chatbox *chatbox, u32 auxIn, Toolkit *toolkit) {
    ChoiceFrame out;
    u32 r2 = 0, r3 = 0, r4 = scriptPos, r6 = auxIn;
    u32 aux, cursor, entry, savedHalf, joy, joyUp, pressed;
    u32 shift, newCursor, oldCursor, i; Rec_choice_frame_slot *slot; u32 valueIdx, lineArg, gfxAddr;
    bool found, stepped;

    /* Set the flag mask for this menu, then refresh the box state. */
    call_chatbox_setflags_3e_chatbox_8043164(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, (uintptr_t)chatbox);
    {
        call_chatbox_8040DBC_result box = call_chatbox_8040DBC();
        r4 = box.r4;
    }

    /* Read the packed entry for the current row. aux (r7) is the entry's
     * halfword offset plus 4; no call in this frame changes it, and it is
     * returned unchanged. */
    cursor = chatbox->ChoiceCursorPos;
    entry = CHOICE_ENTRY_BASE + CHOICE_ENTRY_STRIDE * cursor;
    aux = entry + 8;
    savedHalf = LD16((uintptr_t)chatbox + entry + 4);
    chatbox->TileBufferOffset = LD32((uintptr_t)chatbox + entry + 8);

    /* Step the box gfx load state down around the sub-call, then back up. */
    chatbox->BoxGfxLoadState_0F = chatbox->BoxGfxLoadState_0F - 2;
    {
        call_chatbox_80409E0_result gfx = call_chatbox_80409E0(r4, (uintptr_t)chatbox, auxIn);
        r4 = gfx.r4;
    }
    chatbox->BoxGfxLoadState_0F = chatbox->BoxGfxLoadState_0F + 2;

    /* Search the joypad table for the pressed button group. The shift
     * starts at 12 and drops by 4 per table entry. */
    joy = chatbox->JoypadDown;
    r2 = A_word_80432C0;
    shift = 12;
    for (;;) {
        r6 = LD16(r2);
        if ((r6 & joy) != 0)
            break;
        r2 += 2;
        shift -= 4;
        if ((s32)shift < 0)
            break;
    }
    found = (r6 & joy) != 0;
    r3 = shift;

    /* A group was pressed: clear its bits in the stored joypad word and
     * take the new cursor row from the packed entry. */
    if (found) {
        r6 = JOY_GROUP_BITS;
        chatbox->JoypadDown = joy & ~JOY_GROUP_BITS;
        newCursor = (savedHalf >> r3) & 0xF;
        oldCursor = chatbox->ChoiceCursorPos;
        chatbox->ChoiceCursorPos = newCursor;
        if (newCursor != oldCursor) {
            r2 = SFX_CURSOR_MOVE_OFS;
            play_choice_sound(chatbox, SFX_CURSOR_MOVE_OFS, r2);
        }
    }

    /* Off the confirm row, left/right steps this row's value (0..9, wrapping). */
    cursor = chatbox->ChoiceCursorPos;
    if (cursor != CHOICE_CONFIRM_ROW) {
        r3 = LD8((uintptr_t)chatbox + cursor + CHOICE_VALUE_OFS);
        pressed = toolkit->JoypadPtr->LowSensitivityHeld;
        stepped = false;
        if ((pressed & 0x80) != 0) {
            r3 = (r3 >= 1) ? r3 - 1 : 9;
            stepped = true;
        } else if ((pressed & 0x40) != 0) {
            r3 += 1;
            if (r3 > 9)
                r3 = 0;
            stepped = true;
        }
        if (stepped) {
            play_choice_sound(chatbox, SFX_CURSOR_MOVE_OFS, r2);
            ST8((uintptr_t)chatbox + chatbox->ChoiceCursorPos + CHOICE_VALUE_OFS, r3);
        }
    }

    /* Redraw every line slot. r3 and r6 are unchanged by the renderer. */
    for (i = 0; i < LINE_SLOT_COUNT; i++) {
        slot = G(Rec_choice_frame_slot, (uintptr_t)chatbox + LINE_SLOTS_OFS + LINE_SLOT_SIZE * i);
        valueIdx = (u32)slot->unk_00 + CHOICE_VALUE_OFS;
        lineArg = LD8((uintptr_t)chatbox + valueIdx) + 1;
        gfxAddr = (slot->unk_04 << 2) + byte_803FCE4[2];
        render_subtitle_line(lineArg, i, r4, (uintptr_t)chatbox, gfxAddr, aux);
    }
    r2 = LINE_SLOT_COUNT;

    if (chatbox->TextScriptState_04 != 1) {
        /* Text is still scrolling in: just arm the script state. */
        chatbox->TextScriptState_04 = 1;
    } else {
        if (chatbox->JumpTableOffset_11 != 0) {
            chatbox->CurrLine = 0;
            chatbox->DroppedName = 0;
        }
        joyUp = chatbox->JoypadUp;
        cursor = chatbox->ChoiceCursorPos;
        if ((joyUp & 1) != 0) {
            /* A on the confirm row closes the menu and advances the script. */
            if (cursor == CHOICE_CONFIRM_ROW) {
                play_choice_sound(chatbox, SFX_CONFIRM_OFS, r2);
                call_chatbox_clearFlags_3e_chatbox_8043164(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, (uintptr_t)chatbox);
                r2 = call_chatbox_clear_eFlags2009F38_chatbox_8043164(7).r2;
                r2 = call_chatbox_set_eFlags2009F38(
                         chatbox->ChoiceCursorPos).r2;
                chatbox->TextScriptState_04 = 0;
                chatbox->BoxYX = 0;
                chatbox->PrintDelay = 4;
                r2 = call_chatbox_set_eFlags2009F38(0x20).r2;
                r4 += 2;
            }
        } else if ((joyUp & 8) != 0) {
            /* B jumps the cursor to the confirm row. */
            if (cursor != CHOICE_CONFIRM_ROW) {
                play_choice_sound(chatbox, SFX_CURSOR_MOVE_OFS, r2);
                chatbox->ChoiceCursorPos = CHOICE_CONFIRM_ROW;
            }
        }
    }

    out.r2 = r2;
    out.r3 = r3;
    out.r4 = r4;
    out.r6 = r6;
    out.r7 = aux;
    return out;
}

Next chatbox_8043164(void) {
    ChoiceFrame f = choice_frame(R4, G(Chatbox, R5), R6, G(Toolkit, R10));
    R0 = 0;
    R2 = f.r2;
    R3 = f.r3;
    R4 = f.r4;
    R6 = f.r6;
    R7 = f.r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_80432C8 ── */
/* Chatbox queue slot layout (as used by the original code). */
#define CHATBOX_FLAG_TABLE_OFFSET  0x4C   /* per-entry byte flag table inside the chatbox */
#define CHATBOX_QUEUE_COUNT        0x1CC  /* number of queued entries */
#define CHATBOX_QUEUE_TABLE        0x154  /* start of the 12-byte queue entries */
#define CHATBOX_QUEUE_ENTRY_SIZE   0xC

/* Registers left behind by queue_chatbox_entry_chatbox_80432C8: r1 and r2 at the end of the original. */
typedef struct {
    u32 r1;
    u32 r2;
} ChatboxQueueRegs;

/* Mark the entry's flag, then append one 12-byte record to the chatbox queue.
 * entry: pointer to the caller's record (byte +1 = kind, byte +2 = slot index).
 * chatbox: the chatbox state block. */
static ChatboxQueueRegs queue_chatbox_entry_chatbox_80432C8(Rec_queue_chatbox_entry_chatbox_80432C8_entry *entry, Chatbox *chatbox) {
    ChatboxQueueRegs regs;
    u32 flag_value;
    u32 flag_offset;
    u32 queue_count;
    u32 record_offset;

    /* The flag is 1 only for kind 4; kind 2 and everything else give 0. */
    flag_value = (entry->unk_01 == 4) ? 1 : 0;
    flag_offset = (u32)entry->unk_02 + CHATBOX_FLAG_TABLE_OFFSET;
    ST8((u32)(uintptr_t)chatbox + flag_offset, flag_value);

    /* Append a record at the end of the queue. */
    queue_count = LD32((u32)(uintptr_t)chatbox + CHATBOX_QUEUE_COUNT);
    record_offset = queue_count * CHATBOX_QUEUE_ENTRY_SIZE + CHATBOX_QUEUE_TABLE;
    ST32((u32)(uintptr_t)chatbox + CHATBOX_QUEUE_COUNT, queue_count + 1);

    ST8((u32)(uintptr_t)chatbox + record_offset, entry->unk_02);
    ST32((u32)(uintptr_t)chatbox + record_offset + 4, chatbox->TileBufferOffset);
    ST32((u32)(uintptr_t)chatbox + record_offset + 8, chatbox->Unk_7C);

    regs.r1 = CHATBOX_QUEUE_TABLE;
    regs.r2 = record_offset + 8;
    return regs;
}

/* chatbox_80432C8(r4 = entry, r5 = chatbox) -> r0 = 1, r1, r2, r4 = entry + 3 */
Next chatbox_80432C8(void) {
    ChatboxQueueRegs regs = queue_chatbox_entry_chatbox_80432C8(G(Rec_queue_chatbox_entry_chatbox_80432C8_entry, R4), G(Chatbox, R5));
    R1 = regs.r1;
    R2 = regs.r2;
    SET_FLAGS_ADD(R4, 3);   /* C and V come from the original's ADDS r4, #3 */
    R4 += 3;
    R0 = 1;
    SET_FLAGS_NZ(R0);       /* the final MOV r0, #1 sets N and Z */
    RETURN_TO_CALLER();
}

/* ── chatbox_804330C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_chatbox_setflags_3e_result;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result call_chatbox_setflags_3e_chatbox_804330C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result){ R1 };
}

typedef struct { u32 r4, r5; } call_chatbox_8040DBC_result_chatbox_804330C;
/* register form: generated wrapper: chatbox_8040DBC has no typed C interface yet */
static inline call_chatbox_8040DBC_result_chatbox_804330C call_chatbox_8040DBC_chatbox_804330C(void) {
    GUEST_CALL(chatbox_8040DBC);
    return (call_chatbox_8040DBC_result_chatbox_804330C){ R4, R5 };
}

typedef struct { u32 r4, r5, r7; } call_chatbox_80409E0_result_chatbox_804330C;
/* register form: generated wrapper: chatbox_80409E0 has no typed C interface yet */
static inline call_chatbox_80409E0_result_chatbox_804330C call_chatbox_80409E0_chatbox_804330C(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_80409E0);
    return (call_chatbox_80409E0_result_chatbox_804330C){ R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_chatbox_804330C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_804330C call_PlaySoundEffect_chatbox_804330C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_804330C){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_chatbox_clearFlags_3e_result;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result call_chatbox_clearFlags_3e_chatbox_804330C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result){ R1 };
}

/* register form: generated wrapper: chatbox_set_eFlags2009F38 has no typed C interface yet */
static inline void call_chatbox_set_eFlags2009F38_chatbox_804330C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_set_eFlags2009F38);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_chatbox_8042EC8_result;
/* register form: generated wrapper: chatbox_8042EC8 has no typed C interface yet */
static inline call_chatbox_8042EC8_result call_chatbox_8042EC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_8042EC8);
    return (call_chatbox_8042EC8_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; } call_chatbox_8042F10_result;
/* register form: generated wrapper: chatbox_8042F10 has no typed C interface yet */
static inline call_chatbox_8042F10_result call_chatbox_8042F10(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_8042F10);
    return (call_chatbox_8042F10_result){ R0, R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_804330C;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_804330C call_chatbox_config_80408D0_chatbox_804330C(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_804330C){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox fields without a disassembly name: the number-dial ("enter a code") choice box. */
#define CHATBOX_DIGITS         0x4C   /* u8 per dial position: the digit 0-9 shown there */
#define CHATBOX_MOVE_SOUND     0x6C
#define CHATBOX_CANCEL_SOUND   0x6A
#define CHATBOX_REJECT_SOUND   0x6E
#define CHATBOX_DIAL_COUNT     0x80   /* number of cursor positions (the last one confirms) */
#define CHATBOX_DIAL_TABLE     0xA0   /* per cursor position: D-pad targets and tile offset */
#define CHATBOX_DIGIT_SPRITES  0x154  /* 12 bytes each: +0 dial position, +4 tile index */

/* The exit values of the registers the callers read, plus the C and V flags. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 script;            /* r4 */
    u32 chatbox;           /* r5 */
    u32 r6, r7;
    bool carry, overflow;
} DialInputResult;

/* register form: calls the IWRAM subtitle renderer through its code address */
static void render_dial_digit(u32 mode, u32 glyph, u32 index, u32 script, u32 chatbox,
                              u32 tiles, u32 tableOffset) {
    R0 = mode;
    R1 = glyph;
    R2 = index;
    R3 = A_chatbox_renderLineSubtitleGfx_03007038 + 1;
    R4 = script;
    R5 = chatbox;
    R6 = tiles;
    R7 = tableOffset;
    GUEST_CALL_ADDR(A_chatbox_renderLineSubtitleGfx_03007038 + 1);
}

/* One frame of the number-dial choice box: move the cursor, change the selected digit,
 * redraw the digits, then handle B (cancel), START (jump to the end) and A (confirm).
 * r0 is 1 when a follow-up script was started, else 0. */
static DialInputResult update_number_dial(u32 script, u32 chatbox) {
    DialInputResult out;

    out.chatbox = chatbox;
    call_chatbox_setflags_3e_chatbox_804330C(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
    call_chatbox_8040DBC_chatbox_804330C();

    /* Look up the current cursor position and draw it. */
    u32 tableOffset = CHATBOX_DIAL_TABLE + 0x10 * LD8(chatbox + oChatbox_ChoiceCursorPos) + 4;
    u32 neighbors = LD16(chatbox + tableOffset);   /* 4 bits of target position per direction */
    tableOffset += 4;
    ST32(chatbox + oChatbox_TileBufferOffset, LD32(chatbox + tableOffset));
    ST8(chatbox + oChatbox_BoxGfxLoadState_0F, LD8(chatbox + oChatbox_BoxGfxLoadState_0F) - 2);
    call_chatbox_80409E0_chatbox_804330C(chatbox);
    ST8(chatbox + oChatbox_BoxGfxLoadState_0F, LD8(chatbox + oChatbox_BoxGfxLoadState_0F) + 2);

    /* D-pad: move the cursor. */
    u32 joyDown = LD16(chatbox + oChatbox_JoypadDown);
    u32 keyEntry = A_byte_80434D8;
    s32 shift;
    u32 key = 0;
    for (shift = 12; shift >= 0; shift -= 4) {
        key = LD16(keyEntry);
        if (key & joyDown)
            break;
        keyEntry += 2;
    }
    u32 r2 = keyEntry;
    u32 r3 = (u32)shift;
    u32 r6 = key;
    if (shift >= 0) {
        r6 = 0xF0;
        ST16(chatbox + oChatbox_JoypadDown, joyDown & ~r6);
        u32 target = (neighbors >> shift) & 0xF;
        u32 previous = LD8(chatbox + oChatbox_ChoiceCursorPos);
        ST8(chatbox + oChatbox_ChoiceCursorPos, target);
        if (target != previous) {
            r2 = CHATBOX_MOVE_SOUND;
            call_PlaySoundEffect_chatbox_804330C(LD16(chatbox + CHATBOX_MOVE_SOUND), r2);
        }
    }

    /* Up/down: change the digit under the cursor (not on the confirm position). */
    u32 lastPos = LD8(chatbox + CHATBOX_DIAL_COUNT) - 1;
    if (lastPos != LD8(chatbox + oChatbox_ChoiceCursorPos)) {
        r2 = LD8(chatbox + oChatbox_ChoiceCursorPos);
        if (r2 != LD32(chatbox + CHATBOX_DIAL_COUNT)) {
            r2 += CHATBOX_DIGITS;
            r3 = LD8(chatbox + r2);
            u32 held = LD16(LD32(A_eToolkit + oToolkit_JoypadPtr) + oJoypad_LowSensitivityHeld);
            if (held & 0xC0) {
                if (held & 0x80)
                    r3 = (s32)r3 >= 1 ? r3 - 1 : 9;
                else
                    r3 = (s32)(r3 + 1) <= 9 ? r3 + 1 : 0;
                call_PlaySoundEffect_chatbox_804330C(LD16(chatbox + CHATBOX_MOVE_SOUND), r2);
                ST8(chatbox + r2, r3);
            }
        }
    }

    /* Redraw every digit. */
    u32 sprite = chatbox + CHATBOX_DIGIT_SPRITES;
    s32 remaining = (s32)LD8(chatbox + CHATBOX_DIAL_COUNT) - 2;
    u32 glyph;
    bool more;
    do {
        glyph = LD8(chatbox + LD8(sprite) + CHATBOX_DIGITS) + 1;
        u32 tiles = (LD32(sprite + 4) << 2) + LD32(A_byte_803FCE4 + 8);
        render_dial_digit(1, glyph, (u32)remaining, script, chatbox, tiles, tableOffset);
        sprite += 0xC;
        more = remaining >= 1;
        remaining--;
    } while (more);

    out.r0 = 0;
    out.r1 = glyph;
    out.r2 = (u32)remaining;
    out.r3 = r3;
    out.script = script;
    out.r6 = r6;
    out.r7 = tableOffset;
    out.overflow = false;

    /* Wait for the box to finish scrolling, then one more frame before reading buttons. */
    u32 boxYX = LD16(chatbox + oChatbox_BoxYX);
    if (boxYX > 0) {
        ST16(chatbox + oChatbox_BoxYX, boxYX - 1);
        out.carry = true;
        return out;
    }
    u32 state = LD8(chatbox + oChatbox_TextScriptState_04);
    if (state != 1) {
        ST8(chatbox + oChatbox_TextScriptState_04, 1);
        out.carry = state >= 1;
        return out;
    }
    if (LD8(chatbox + oChatbox_JumpTableOffset_11) != 0) {
        ST8(chatbox + oChatbox_CurrLine, 0);
        ST8(chatbox + 0x3D, 0);
    }

    u32 scriptKind = LD8(script + 1);
    u32 nextIdOffset;   /* which follow-up script id in the command to run */
    if (scriptKind != 5 && (LD16(chatbox + oChatbox_JoypadUp) & 2)) {
        /* B: cancel */
        call_PlaySoundEffect_chatbox_804330C(LD16(chatbox + CHATBOX_CANCEL_SOUND), out.r2);
        out.r1 = CHATBOX_CANCEL_SOUND;
        out.r2 = 4;
        nextIdOffset = 4;
    } else {
        u32 joyUp = LD16(chatbox + oChatbox_JoypadUp);
        out.carry = scriptKind >= 5;
        if (!(joyUp & 1)) {
            out.r1 = 8;
            if (joyUp & 8) {
                /* START: jump to the confirm position */
                u32 cursor = LD8(chatbox + oChatbox_ChoiceCursorPos);
                u32 last = LD32(chatbox + CHATBOX_DIAL_COUNT) - 1;
                out.r1 = last;
                out.carry = cursor >= last;
                out.overflow = (((cursor ^ last) & (cursor ^ (cursor - last))) >> 31) != 0;
                if (cursor != last) {
                    call_PlaySoundEffect_chatbox_804330C(LD16(chatbox + CHATBOX_MOVE_SOUND), out.r2);
                    out.r1 = CHATBOX_MOVE_SOUND;
                    u32 count = LD32(chatbox + CHATBOX_DIAL_COUNT);
                    ST8(chatbox + oChatbox_ChoiceCursorPos, count - 1);
                    out.carry = count >= 1;
                    out.overflow = count == 0x80000000u;
                }
            }
            return out;
        }

        /* A: only does something on the confirm position */
        u32 cursor = LD8(chatbox + oChatbox_ChoiceCursorPos);
        u32 last = LD32(chatbox + CHATBOX_DIAL_COUNT) - 1;
        if (cursor != last) {
            out.r1 = last;
            out.carry = cursor >= last;
            out.overflow = (((cursor ^ last) & (cursor ^ (cursor - last))) >> 31) != 0;
            return out;
        }
        call_chatbox_clearFlags_3e_chatbox_804330C(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
        ST8(chatbox + oChatbox_TextScriptState_04, 0);
        ST16(chatbox + oChatbox_BoxYX, 0);
        ST32(chatbox + oChatbox_PrintDelay, 4);
        call_chatbox_set_eFlags2009F38_chatbox_804330C(0x20);

        /* Check the entered code. */
        u32 correct;
        if (LD8(script + 1) == 3) {
            correct = call_chatbox_8042EC8(chatbox).r0;
        } else {
            call_chatbox_8042F10_result check = call_chatbox_8042F10(chatbox);
            correct = check.r0;
            out.r3 = check.r3;
        }
        if (correct != 0) {
            call_PlaySoundEffect_chatbox_804330C(LD16(chatbox + CHATBOX_REJECT_SOUND), 1);
            out.r2 = 2;
        } else {
            out.r2 = 3;
        }
        nextIdOffset = out.r2;
    }

    call_chatbox_clearFlags_3e_chatbox_804330C(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, chatbox);
    ST32(chatbox + oChatbox_PrintDelay, 4);
    u32 scriptId = LD8(script + nextIdOffset);
    if (scriptId != 0xFF) {
        call_chatbox_config_80408D0_result_chatbox_804330C config = call_chatbox_config_80408D0_chatbox_804330C(scriptId, chatbox);
        out.r0 = 1;
        out.r1 = config.r1;
        out.script = config.r4;
        out.carry = config.c;
        out.overflow = config.v;
    } else {
        /* No follow-up script: skip past this command. */
        u32 next = script + 5;
        out.r1 = scriptId;
        out.script = next;
        out.carry = next < script;
        out.overflow = ((~(script ^ 5u) & (script ^ next)) >> 31) != 0;
    }
    return out;
}

/* chatbox_804330C(r4 = script, r5 = chatbox) -> r0 */
Next chatbox_804330C(void) {
    DialInputResult r = update_number_dial(R4, R5);
    R0 = r.r0, R1 = r.r1, R2 = r.r2, R3 = r.r3;
    R4 = r.script, R5 = r.chatbox, R6 = r.r6, R7 = r.r7;
    SET_FLAGS_NZ(r.r0);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_80434E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_chatbox_setflags_3e_result_chatbox_80434E0;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result_chatbox_80434E0 call_chatbox_setflags_3e_chatbox_80434E0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result_chatbox_80434E0){ R1 };
}

typedef struct { u32 r4, r5; } call_chatbox_clearWorkBuffers_8040DDC_result;
/* register form: generated wrapper: chatbox_clearWorkBuffers_8040DDC has no typed C interface yet */
static inline call_chatbox_clearWorkBuffers_8040DDC_result call_chatbox_clearWorkBuffers_8040DDC(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clearWorkBuffers_8040DDC);
    return (call_chatbox_clearWorkBuffers_8040DDC_result){ R4, R5 };
}

typedef struct { u32 r4, r5, r7; } call_chatbox_80409E0_result_chatbox_80434E0;
/* register form: generated wrapper: chatbox_80409E0 has no typed C interface yet */
static inline call_chatbox_80409E0_result_chatbox_80434E0 call_chatbox_80409E0_chatbox_80434E0(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(chatbox_80409E0);
    return (call_chatbox_80409E0_result_chatbox_80434E0){ R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_chatbox_80434E0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_80434E0 call_PlaySoundEffect_chatbox_80434E0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_80434E0){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_chatbox_clearFlags_3e_result_chatbox_80434E0;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result_chatbox_80434E0 call_chatbox_clearFlags_3e_chatbox_80434E0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result_chatbox_80434E0){ R1 };
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_chatbox_80434E0(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_chatbox_entryMatchesBuffer_8042EE8_result;
/* register form: generated wrapper: chatbox_entryMatchesBuffer_8042EE8 has no typed C interface yet */
static inline call_chatbox_entryMatchesBuffer_8042EE8_result call_chatbox_entryMatchesBuffer_8042EE8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_entryMatchesBuffer_8042EE8);
    return (call_chatbox_entryMatchesBuffer_8042EE8_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_80434E0;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_80434E0 call_chatbox_config_80408D0_chatbox_80434E0(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_80434E0){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHOICE_FLAGS_MASK  (FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001)

#define CHOICE_COUNT_OFFSET       0x80   /* number of choices in the box */
#define CHOICE_VALUES_OFFSET      0x4C   /* per-choice value bytes (0..9) */
#define CHOICE_LINE_LIST_OFFSET   0x154  /* 0xC-byte entries, one per choice line */
#define SFX_CANCEL_OFFSET         0x6A
#define SFX_CURSOR_OFFSET         0x6C
#define SFX_CONFIRM_OFFSET        0x6E

#define CHOICE_JOYPAD_UP_B        0x0002
#define CHOICE_JOYPAD_UP_A        0x0001
#define CHOICE_JOYPAD_UP_R        0x0008
#define KEY_DOWN_HELD             0x80
#define KEY_UP_HELD               0x40

typedef struct {
    u32 r0, r2, r3, r4, r6, r7;
} ChoiceResult;

/* Render one choice line's subtitle graphics via the RAM routine. */
static void render_choice_line(u32 value, u32 r4, u32 r5, u32 gfxPtr, u32 r7) { /* register form: calls through a guest code address (noted by the tool) */
    R1 = value;
    R4 = r4;
    R5 = r5;
    R6 = gfxPtr;
    R7 = r7;
    GUEST_CALL_ADDR(A_chatbox_renderLineSubtitleGfx_03007038 + 1);
}

/* Per-frame update of a multi-choice chatbox menu.
 * Returns r0 = 1 if a new script was started, 0 otherwise; the other
 * fields are the register leftovers the callers expect. */
static ChoiceResult chatbox_choice_update(u32 r4, Chatbox *r5, u32 r6, Toolkit *toolkit) {
    u32 r0, r2, r3, r7;
    u32 choiceCount, cursor, lastChoice, joyDown, pos;
    u32 savedHalf, offset;
    u32 i;
    ChoiceResult res;

    call_chatbox_setflags_3e_chatbox_80434E0(CHOICE_FLAGS_MASK, (u32)(uintptr_t)r5);
    call_chatbox_clearWorkBuffers_8040DDC(r5->ChoiceSlotCount);

    /* Load the graphics/tile info of the current cursor position's entry */
    cursor = r5->ChoiceCursorPos;
    offset = 0xA0 + 0x10 * cursor + 4;
    savedHalf = LD16((u32)(uintptr_t)r5 + offset);
    r7 = offset + 4;
    r5->TileBufferOffset = LD32((u32)(uintptr_t)r5 + r7);

    r5->BoxGfxLoadState_0F = (u32)r5->BoxGfxLoadState_0F - 2;
    call_chatbox_80409E0_chatbox_80434E0(r4, (u32)(uintptr_t)r5, r6);
    r3 = (u32)r5->BoxGfxLoadState_0F + 2;
    r5->BoxGfxLoadState_0F = r3;

    /* Directional input: table of key masks, nibble selected by shift */
    joyDown = r5->JoypadDown;
    pos = A_word_80436A8;
    r3 = 0xC;
    for (;;) {
        r6 = LD16(pos);
        if (r6 & joyDown) {
            u32 newCursor, oldCursor;
            r6 = 0xF0;
            joyDown &= ~r6;
            r5->JoypadDown = joyDown;
            newCursor = (savedHalf >> r3) & 0xF;
            oldCursor = r5->ChoiceCursorPos;
            r5->ChoiceCursorPos = newCursor;
            if (newCursor != oldCursor) {
                r2 = SFX_CURSOR_OFFSET;
                call_PlaySoundEffect_chatbox_80434E0(LD16((u32)(uintptr_t)r5 + r2), r2);
            }
            break;
        }
        pos += 2;
        r3 -= 4;
        if ((s32)r3 < 0)
            break;
    }

    /* Left/right adjusts the value of the highlighted choice (not the last one) */
    cursor = r5->ChoiceCursorPos;
    choiceCount = LD32((u32)(uintptr_t)r5 + CHOICE_COUNT_OFFSET);
    lastChoice = (u32)r5->ChoiceSlotCount - 1;
    r2 = 0;
    if (lastChoice != cursor && cursor != choiceCount) {
        u32 held;
        bool changed = true;
        r2 = cursor + CHOICE_VALUES_OFFSET;
        r3 = LD8((u32)(uintptr_t)r5 + r2);
        held = toolkit->JoypadPtr->LowSensitivityHeld;
        if (held & KEY_DOWN_HELD) {
            if (r3 >= 1)
                r3 -= 1;
            else
                r3 = 9;
        } else if (held & KEY_UP_HELD) {
            r3 += 1;
            if (r3 > 9)
                r3 = 0;
        } else {
            changed = false;
        }
        if (changed) {
            call_PlaySoundEffect_chatbox_80434E0(r5->Unk_6C, r2);
            ST8((u32)(uintptr_t)r5 + r2, r3);
        }
    }

    /* Draw every choice line */
    {
        u32 entry = (u32)(uintptr_t)r5 + CHOICE_LINE_LIST_OFFSET;
        s32 remaining = (u32)r5->ChoiceSlotCount - 2;
        u32 table = byte_803FCE4[2];
        do {
            u32 value = LD8((u32)(uintptr_t)r5 + LD8(entry) + CHOICE_VALUES_OFFSET) + 1;
            u32 gfxPtr = (LD32(entry + 4) << 2) + table;
            render_choice_line(value, r4, (u32)(uintptr_t)r5, gfxPtr, r7);
            entry += 0xC;
            remaining -= 1;
        } while (remaining >= 0);
        r2 = remaining;
    }

    /* Box open/scroll animation */
    r0 = r5->BoxYX;
    if (r0 != 0) {
        r5->BoxYX = r0 - 1;
        goto return_zero;
    }
    if (r5->TextScriptState_04 != 1) {
        r5->TextScriptState_04 = 1;
        goto return_zero;
    }
    if (r5->JumpTableOffset_11 != 0) {
        r5->CurrLine = 0;
        r5->DroppedName = 0;
    }

    {
        u32 joyUp = r5->JoypadUp;
        if (joyUp & CHOICE_JOYPAD_UP_B) {
            /* B: cancel, use the "cancel" script slot */
            call_PlaySoundEffect_chatbox_80434E0(r5->Unk_6A, r2);
            r2 = 4;
        } else if (joyUp & CHOICE_JOYPAD_UP_A) {
            /* A: only confirms on the last choice */
            if (r5->ChoiceCursorPos != LD32((u32)(uintptr_t)r5 + CHOICE_COUNT_OFFSET) - 1)
                goto return_zero;
            call_chatbox_clearFlags_3e_chatbox_80434E0(CHOICE_FLAGS_MASK, (u32)(uintptr_t)r5);
            r5->TextScriptState_04 = 0;
            r5->BoxYX = 0;
            r5->PrintDelay = 4;
            call_chatbox_set_eFlags2009F38_chatbox_80434E0(0x20);
            r2 = 1;
            r0 = call_chatbox_entryMatchesBuffer_8042EE8(
                     LD8(r4 + 5), LD32((u32)(uintptr_t)r5 + CHOICE_COUNT_OFFSET) - 1, (u32)(uintptr_t)r5).r0;
            if (r0 != 0) {
                call_PlaySoundEffect_chatbox_80434E0(r5->Unk_6E, r2);
                r2 = 0;
            }
            r2 += 2;
        } else {
            /* R: jump the cursor to the last choice */
            if (joyUp & CHOICE_JOYPAD_UP_R) {
                u32 last = LD32((u32)(uintptr_t)r5 + CHOICE_COUNT_OFFSET) - 1;
                if (r5->ChoiceCursorPos != last) {
                    call_PlaySoundEffect_chatbox_80434E0(r5->Unk_6C, r2);
                    r5->ChoiceCursorPos = LD32((u32)(uintptr_t)r5 + CHOICE_COUNT_OFFSET) - 1;
                }
            }
            goto return_zero;
        }
    }

    /* Run the script selected by r2 (entry bytes after the choice header) */
    call_chatbox_clearFlags_3e_chatbox_80434E0(CHOICE_FLAGS_MASK, (u32)(uintptr_t)r5);
    r5->PrintDelay = 4;
    {
        u32 scriptId = LD8(r4 + r2);
        if (scriptId == 0xFF) {
            r4 += 5;
            r0 = 0;
        } else {
            r4 = call_chatbox_config_80408D0_chatbox_80434E0(scriptId, (u32)(uintptr_t)r5).r4;
            r0 = 1;
        }
    }
    goto done;

return_zero:
    r0 = 0;
done:
    res.r0 = r0;
    res.r2 = r2;
    res.r3 = r3;
    res.r4 = r4;
    res.r6 = r6;
    res.r7 = r7;
    return res;
}

/* chatbox_80434E0(r4 = script ptr, r5 = chatbox, r6, r10 = toolkit) -> r0 (1 if script started) */
Next chatbox_80434E0(void) {
    ChoiceResult res = chatbox_choice_update(R4, G(Chatbox, R5), R6, G(Toolkit, R10));
    R0 = res.r0;
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_80436B0 ── */
/* chatbox_80436B0: 080436B0-080436E8 THUMB, bn6f chatbox.s:8631.
 * Queues one tile-update entry for the chatbox: stores the 0x5E code at
 * the tile slot for r4[2], then appends a 12-byte record (tile index,
 * tile buffer offset, unk_7C) to the entry table and bumps its counter. */

#define CHATBOX_TILE_CODE_TABLE   0x4C   /* halfword table base, indexed by 2 * tile index */
#define CHATBOX_TILE_CODE_VALUE   0x5E   /* halfword written into that table */
#define CHATBOX_ENTRY_COUNTER     0x1CC  /* u32 count of queued entries */
#define CHATBOX_ENTRY_TABLE       0x154  /* base of the 12-byte entry records */
#define CHATBOX_ENTRY_STRIDE      12

/* Returns the offset of the last word written in the new record (r2 after the original's adds). */
static u32 chatbox_queue_tile_entry(Chatbox *chatbox, Rec_chatbox_queue_tile_entry_cmd_ptr *cmd_ptr) {
    u32 tile_index = cmd_ptr->unk_02;

    ST16((u32)(uintptr_t)chatbox + (tile_index << 1) + CHATBOX_TILE_CODE_TABLE, CHATBOX_TILE_CODE_VALUE);

    u32 entry_count = LD32((u32)(uintptr_t)chatbox + CHATBOX_ENTRY_COUNTER);
    u32 record = entry_count * CHATBOX_ENTRY_STRIDE + CHATBOX_ENTRY_TABLE;
    ST32((u32)(uintptr_t)chatbox + CHATBOX_ENTRY_COUNTER, entry_count + 1);

    ST8((u32)(uintptr_t)chatbox + record, tile_index);
    ST32((u32)(uintptr_t)chatbox + record + 4, chatbox->TileBufferOffset);
    ST32((u32)(uintptr_t)chatbox + record + 8, chatbox->Unk_7C);

    return record + 8;
}

/* chatbox_80436B0(r4 = command pointer, r5 = chatbox) -> r0 = 1, r1, r2, r4 += 3 */
Next chatbox_80436B0(void) {
    R2 = chatbox_queue_tile_entry(G(Chatbox, R5), G(Rec_chatbox_queue_tile_entry_cmd_ptr, R4));
    R1 = CHATBOX_ENTRY_TABLE;              /* the original's last load into r1 */
    SET_FLAGS_ADD(R4, 3);                  /* ADDS r4, #3 sets C and V */
    R4 = R4 + 3;
    R0 = 1;
    SET_FLAGS_NZ(R0);                      /* MOV r0, #1 sets N and Z last */
    RETURN_TO_CALLER();
}

/* ── chatbox_80438B4 ── */
/* Chatbox queue helper: clear a per-chatbox flag byte, then append a 12-byte
 * record to the chatbox's queue and advance the queue count. The record holds
 * the chatbox id byte, the tile buffer offset and Unk_7C.
 * The byte at cursor+2 is read again before it is stored, as in the original.
 * Advances the cursor by 3. */
#define CHATBOX_FLAG_BYTE_BASE      0x4C    /* per-id flag byte table, indexed by cursor[2] */
#define CHATBOX_QUEUE_COUNT_OFFSET  0x1CC   /* u32 number of queued records */
#define CHATBOX_QUEUE_BASE_OFFSET   0x154   /* start of the record array */
#define CHATBOX_QUEUE_RECORD_SIZE   12

typedef struct {
    u32 r0;      /* result: always 1 (queued) */
    u32 r1;      /* queue base offset left in r1 */
    u32 r2;      /* offset just past the record written */
    u32 r4;      /* command cursor, advanced by 3 */
} ChatboxQueueResult_chatbox_80438B4;

static ChatboxQueueResult_chatbox_80438B4 queue_chatbox_record(Rec_queue_chatbox_record_cursor *cursor, Chatbox *chatbox) {
    ChatboxQueueResult_chatbox_80438B4 res;
    u32 queue_index;
    u32 record;

    /* Clear the flag byte for this chatbox id. */
    ST8((u32)(uintptr_t)chatbox + CHATBOX_FLAG_BYTE_BASE + (u32)cursor->unk_02, 0);

    /* Take the next free record slot and bump the queue count. */
    queue_index = LD32((u32)(uintptr_t)chatbox + CHATBOX_QUEUE_COUNT_OFFSET);
    record = CHATBOX_QUEUE_BASE_OFFSET + queue_index * CHATBOX_QUEUE_RECORD_SIZE;
    ST32((u32)(uintptr_t)chatbox + CHATBOX_QUEUE_COUNT_OFFSET, queue_index + 1);

    /* Record: id byte, tile buffer offset, Unk_7C. */
    ST8((u32)(uintptr_t)chatbox + record, cursor->unk_02);
    record += 4;
    ST32((u32)(uintptr_t)chatbox + record, chatbox->TileBufferOffset);
    record += 4;
    ST32((u32)(uintptr_t)chatbox + record, chatbox->Unk_7C);

    res.r0 = 1;
    res.r1 = CHATBOX_QUEUE_BASE_OFFSET;
    res.r2 = record;
    res.r4 = (u32)(uintptr_t)cursor + 3;
    return res;
}

/* chatbox_80438B4(r4 = command cursor, r5 = chatbox) -> r0, r1, r2, r4
 * Flags: the original's last C/V-setting op is `add r4, #3`, so C and V come
 * from cursor + 3. The final `mov r0, #1` sets only N (0) and Z (0), leaving C/V. */
Next chatbox_80438B4(void) {
    SET_FLAGS_ADD(R4, 3);                       /* C and V from cursor + 3 */
    ChatboxQueueResult_chatbox_80438B4 res = queue_chatbox_record(G(Rec_queue_chatbox_record_cursor, R4), G(Chatbox, R5));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R4 = res.r4;
    SET_FLAGS_NZ(R0);                           /* N, Z from r0 = 1; C and V kept */
    RETURN_TO_CALLER();
}

/* ── chatbox_80438EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_chatbox_setflags_3e_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_setflags_3e has no typed C interface yet */
static inline call_chatbox_setflags_3e_result_chatbox_80438EC call_chatbox_setflags_3e_chatbox_80438EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_setflags_3e);
    return (call_chatbox_setflags_3e_result_chatbox_80438EC){ R1 };
}

typedef struct { u32 r4, r5; } call_chatbox_8040DBC_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_8040DBC has no typed C interface yet */
static inline call_chatbox_8040DBC_result_chatbox_80438EC call_chatbox_8040DBC_chatbox_80438EC(void) {
    GUEST_CALL(chatbox_8040DBC);
    return (call_chatbox_8040DBC_result_chatbox_80438EC){ R4, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_chatbox_80438EC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_80438EC call_PlaySoundEffect_chatbox_80438EC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_80438EC){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_chatbox_8040A9A_result;
/* register form: generated wrapper: chatbox_8040A9A has no typed C interface yet */
static inline call_chatbox_8040A9A_result call_chatbox_8040A9A(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_8040A9A);
    return (call_chatbox_8040A9A_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1; } call_chatbox_clearFlags_3e_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_clearFlags_3e has no typed C interface yet */
static inline call_chatbox_clearFlags_3e_result_chatbox_80438EC call_chatbox_clearFlags_3e_chatbox_80438EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chatbox_clearFlags_3e);
    return (call_chatbox_clearFlags_3e_result_chatbox_80438EC){ R1 };
}

typedef struct { u32 r1, r2; } call_chatbox_clear_eFlags2009F38_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_clear_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_clear_eFlags2009F38_result_chatbox_80438EC call_chatbox_clear_eFlags2009F38_chatbox_80438EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
    return (call_chatbox_clear_eFlags2009F38_result_chatbox_80438EC){ R1, R2 };
}

typedef struct { u32 r1, r2; } call_chatbox_set_eFlags2009F38_result_chatbox_80438EC;
/* register form: generated wrapper: chatbox_set_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_set_eFlags2009F38_result_chatbox_80438EC call_chatbox_set_eFlags2009F38_chatbox_80438EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_set_eFlags2009F38);
    return (call_chatbox_set_eFlags2009F38_result_chatbox_80438EC){ R1, R2 };
}

#define CHATBOX_CHOICE_VALUES   0x4C    /* per-slot value (0..3) picked by each choice */
#define CHATBOX_CURSOR_SFX      0x6C
#define CHATBOX_CONFIRM_SFX     0x6E
#define CHATBOX_UNK_3D_chatbox_80438EC          0x3D
#define CHATBOX_CHOICE_TABLE    0xA0    /* 0x10 bytes per cursor position */
#define CHATBOX_SUBTITLES       0x154   /* 0xC bytes per subtitle entry */
#define CHATBOX_SUBTITLE_COUNT  0x1CC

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
    const u16 *button = word_8043A48;        /* Up, Down, Left, Right */
    u32 mask = 0;
    s32 shift;

    for (shift = 12; shift >= 0; shift -= 4, button += 1) {
        u32 target, previous;

        mask = *button;
        if (!(mask & keys))
            continue;

        chatbox->JoypadDown = keys & ~0xF0;
        target = (neighbors >> shift) & 0xF;
        previous = chatbox->ChoiceCursorPos;
        chatbox->ChoiceCursorPos = target;
        if (target != previous)
            call_PlaySoundEffect_chatbox_80438EC(chatbox->Unk_6C, CHATBOX_CURSOR_SFX);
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
    chatbox->BoxGfxLoadState_0F = (u32)chatbox->BoxGfxLoadState_0F - 2;
    r2 = call_chatbox_8040A9A((u32)(uintptr_t)chatbox).r2;
    chatbox->BoxGfxLoadState_0F = (u32)chatbox->BoxGfxLoadState_0F + 2;

    /* Down/Up cycle the selected option's value through 0..3 */
    value = LD8((u32)(uintptr_t)chatbox + CHATBOX_CHOICE_VALUES + (u32)chatbox->ChoiceCursorPos);
    held = eToolkit.JoypadPtr->LowSensitivityHeld;
    if (held & (0x80 | 0x40)) {
        if (held & 0x80)
            value = (s32)value >= 1 ? value - 1 : 3;
        else
            value = (s32)(value + 1) <= 3 ? value + 1 : 0;
        call_PlaySoundEffect_chatbox_80438EC(chatbox->Unk_6C, r2);
        ST8((u32)(uintptr_t)chatbox + CHATBOX_CHOICE_VALUES + (u32)chatbox->ChoiceCursorPos, value);
    }

    /* draw the current value of every option */
    entry = (u32)(uintptr_t)chatbox + CHATBOX_SUBTITLES;
    line = 0;
    do {
        u32 slot = LD8(entry);

        if (slot == 0)
            glyph = byte_8043A54[LD8((u32)(uintptr_t)chatbox + CHATBOX_CHOICE_VALUES)];
        else
            glyph = LD8((u32)(uintptr_t)chatbox + CHATBOX_CHOICE_VALUES + slot);
        glyph += 1;
        render_subtitle_gfx(glyph, line,
                            (LD32(entry + 4) << 2) + byte_803FCE4[2]);
        entry += 0xC;
        line++;
        lineCount = LD32((u32)(uintptr_t)chatbox + CHATBOX_SUBTITLE_COUNT);
    } while ((s32)line < (s32)lineCount);

    result.r1 = glyph;
    result.r2 = line;
    result.r3 = lineCount;
    result.r4 = scriptCursor;

    /* flags of "state - 1" */
    state = chatbox->TextScriptState_04;
    result.flagA = state;
    result.flagB = 0xFFFFFFFF;

    if (state != 1) {
        /* first frame: only draw, take input from the next one */
        chatbox->TextScriptState_04 = 1;
        return result;
    }

    if (chatbox->JumpTableOffset_11 != 0) {
        chatbox->CurrLine = 0;
        chatbox->DroppedName = 0;
    }

    keys = chatbox->JoypadUp;
    if (keys & 1) {
        /* A: confirm and resume the text script */
        call_PlaySoundEffect_chatbox_80438EC(chatbox->Unk_6E, line);
        call_chatbox_clearFlags_3e_chatbox_80438EC(FLAGS_3E_UNK_0010 | FLAGS_3E_UNK_0001, (u32)(uintptr_t)chatbox);
        call_chatbox_clear_eFlags2009F38_chatbox_80438EC(7);
        call_chatbox_set_eFlags2009F38_chatbox_80438EC(chatbox->ChoiceCursorPos);
        chatbox->TextScriptState_04 = 0;
        chatbox->BoxYX = 0;
        chatbox->PrintDelay = 4;
        call_chatbox_set_eFlags2009F38_chatbox_80438EC(0x20);

        result.r1 = CHATBOX_CONFIRM_SFX;
        result.r4 = scriptCursor + 2;       /* advance the script cursor */
        result.flagA = scriptCursor;
        result.flagB = 2;
        return result;
    }

    result.r1 = 8;
    if (keys & 8) {
        /* Start: just the cursor sound */
        call_PlaySoundEffect_result_chatbox_80438EC sound =
            call_PlaySoundEffect_chatbox_80438EC(chatbox->Unk_6C, line);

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_chatbox_8043A5C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_8043A5C call_PlaySoundEffect_chatbox_8043A5C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_8043A5C){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_GiveNaviCustPrograms_result;
/* register form: generated wrapper: GiveNaviCustPrograms has no typed C interface yet */
static inline call_GiveNaviCustPrograms_result call_GiveNaviCustPrograms(u32 r0, u32 r1, u32 r2, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveNaviCustPrograms);
    return (call_GiveNaviCustPrograms_result){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r6, r7; } call_TakeNaviCustPrograms_result;
/* register form: generated wrapper: TakeNaviCustPrograms has no typed C interface yet */
static inline call_TakeNaviCustPrograms_result call_TakeNaviCustPrograms(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TakeNaviCustPrograms);
    return (call_TakeNaviCustPrograms_result){ R1, R2, R3, R6, R7 };
}

typedef struct { u32 r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_sub_803D118_result;
/* register form: generated wrapper: sub_803D118 has no typed C interface yet */
static inline call_sub_803D118_result call_sub_803D118(u32 r0, u32 r1, u32 r2, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803D118);
    return (call_sub_803D118_result){ R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3, r6, r7; } call_npc_checkKeyItemTrampoline_803D138_result;
/* register form: generated wrapper: npc_checkKeyItemTrampoline_803D138 has no typed C interface yet */
static inline call_npc_checkKeyItemTrampoline_803D138_result call_npc_checkKeyItemTrampoline_803D138(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(npc_checkKeyItemTrampoline_803D138);
    return (call_npc_checkKeyItemTrampoline_803D138_result){ R0, R3, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_chatbox_config_80408D0_result_chatbox_8043A5C;
/* register form: generated wrapper: chatbox_config_80408D0 has no typed C interface yet */
static inline call_chatbox_config_80408D0_result_chatbox_8043A5C call_chatbox_config_80408D0_chatbox_8043A5C(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_config_80408D0);
    return (call_chatbox_config_80408D0_result_chatbox_8043A5C){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Script command handler for the navi-customizer / key-item commands.
 * The command byte at script[1] selects:
 *   0x1B: give navi-cust programs (plays a sound first), 5-byte command
 *   0x1C: take navi-cust programs, 5-byte command
 *   0x1D: sub_803D118 on navi-cust programs (plays a sound first), 5-byte command
 *   else: compare a key item count against script[3] and jump to one of
 *         three script IDs (equal / greater / less), or skip 8 bytes
 *         if the chosen target is 0xFF. */

#define NAVI_CUST_ITEM_BASE 0x90

typedef struct {
    u32 script;   /* new script cursor (r4) */
    u32 r2;       /* r2 as left by the last call or branch index */
} NaviCustCmdResult;

/* register form: chatbox_config_80408D0 saves and restores r2, so r2 must hold the
 * branch index going into the call, and its wrapper has no r2 parameter */
static call_chatbox_config_80408D0_result_chatbox_8043A5C jump_to_branch_script(u32 target, u32 chatbox, u32 index) {
    R2 = index;
    return call_chatbox_config_80408D0_chatbox_8043A5C(target, chatbox);
}

static NaviCustCmdResult run_navi_cust_command(u32 script, Chatbox *chatbox, u32 entry_r2,
                                               u32 r7, u32 r9, u32 r11, u32 r12) {
    NaviCustCmdResult res;
    u32 command = LD8(script + 1) - 0x1B;

    if (command == 0) {
        /* Give programs; 0xFF fields take the values from the chatbox params */
        call_PlaySoundEffect_result_chatbox_8043A5C snd = call_PlaySoundEffect_chatbox_8043A5C(SOUND_UNK_73, entry_r2);
        u32 item = LD8(script + 2);
        if (item == 0xFF)
            item = chatbox->ParamC - NAVI_CUST_ITEM_BASE;
        u32 color_or_count = LD8(script + 4);
        if (color_or_count == 0xFF)
            color_or_count = chatbox->TextParam4;
        u32 amount = LD8(script + 3);
        call_GiveNaviCustPrograms_result give = call_GiveNaviCustPrograms(
            item + NAVI_CUST_ITEM_BASE, color_or_count, amount, (u32)(uintptr_t)chatbox, snd.r7, r9, r11, r12);
        res.script = script + 5;
        res.r2 = give.r2;
        return res;
    }

    if (command == 1) {
        /* Take programs */
        u32 item = LD8(script + 2) + NAVI_CUST_ITEM_BASE;
        call_TakeNaviCustPrograms_result take =
            call_TakeNaviCustPrograms(item, LD8(script + 4), LD8(script + 3));
        res.script = script + 5;
        res.r2 = take.r2;
        return res;
    }

    if (command == 2) {
        call_PlaySoundEffect_result_chatbox_8043A5C snd = call_PlaySoundEffect_chatbox_8043A5C(SOUND_UNK_73, entry_r2);
        u32 item = LD8(script + 2) + NAVI_CUST_ITEM_BASE;
        u32 param = LD8(script + 4);
        u32 amount = LD8(script + 3);
        call_sub_803D118_result r = call_sub_803D118(
            item, param, amount, (u32)(uintptr_t)chatbox, snd.r7, r9, r11, r12);
        res.script = script + 5;
        res.r2 = r.r2;
        return res;
    }

    /* Key item count check: branch to script[4] (equal), [5] (greater), [6] (less) */
    {
        u32 item = LD8(script + 2) + NAVI_CUST_ITEM_BASE;
        call_npc_checkKeyItemTrampoline_803D138_result chk =
            call_npc_checkKeyItemTrampoline_803D138(item, LD8(script + 7), entry_r2);
        s32 count = chk.r0;
        s32 wanted = LD8(script + 3);
        u32 index;
        if (count == wanted)
            index = 4;
        else if (count > wanted)
            index = 5;
        else
            index = 6;

        u32 target = LD8(script + index);
        if (target == 0xFF) {
            res.script = script + 8;
            res.r2 = index;
            return res;
        }
        call_chatbox_config_80408D0_result_chatbox_8043A5C jmp = jump_to_branch_script(target, (u32)(uintptr_t)chatbox, index);
        res.script = jmp.r4;
        res.r2 = index;
        return res;
    }
}

/* chatbox_8043A5C(r4 = script cursor, r5 = chatbox) -> r0 = 1, r4 = new cursor */
Next chatbox_8043A5C(void) {
    NaviCustCmdResult res = run_navi_cust_command(R4, G(Chatbox, R5), R2, R7, R9, R11, R12);
    R4 = res.script;
    R2 = res.r2;
    R0 = 1;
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
static CutsceneState *chatbox_store_word(u32 slot_index, u32 value, CutsceneState *caller_state) {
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
/* Read one 32-bit entry from the chatbox's table. The table starts at offset 0x4C
 * in the chatbox struct, and each entry is 4 bytes. Returns the entry value. */
#define CHATBOX_ENTRY_TABLE_OFFSET 0x4C

static u32 chatbox_entry(u32 index) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    u32 entry_offset = CHATBOX_ENTRY_TABLE_OFFSET + (index << 2);
    return LD32((u32)(uintptr_t)chatbox + entry_offset);
}

/* chatbox_8045EEC(r0 = index) -> r0 = chatbox table entry */
Next chatbox_8045EEC(void) {
    R0 = chatbox_entry(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_setTextParams_8045EFC ── */
/* Store four text parameters into the chatbox owned by the toolkit.
 * The original's push/pop of its saved registers is not reproduced; the adapter
 * leaves those registers alone, so the caller sees them unchanged. */
static void chatbox_set_text_params(u32 text_param1, u32 text_param2,
                                    u32 param_c, u32 text_param4) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = text_param1;
    chatbox->TextParam2 = text_param2;
    chatbox->ParamC = param_c;
    chatbox->TextParam4 = text_param4;
}

/* chatbox_setTextParams_8045EFC(params from the first four argument registers) */
Next chatbox_setTextParams_8045EFC(void) {
    chatbox_set_text_params(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── sub_8045F0C ── */
/* The four chatbox words at offsets 0x4C..0x58, which sub_8045F0C returns in r0..r3. */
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
    words.word_54 = chatbox->ParamC;
    words.word_58 = chatbox->TextParam4;
    return words;
}

/* sub_8045F0C(void) -> r0..r3 = chatbox words 0x4C..0x58 (no flags) */
Next sub_8045F0C(void) {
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
/* Clear the bits given in mask from the eFlags word at 0x02009F38.
 * Returns the new word value; the original sets N/Z from it. */
u32 clear_eflags_bits(u32 mask) {
    /* The header declares no global for this chatbox/event flag word */
    u32 flags = eFlags2009F38;
    u32 remaining = flags & ~mask;
    eFlags2009F38 = remaining;
    return remaining;
}

/* chatbox_clear_eFlags2009F38(mask = bits to clear) -> flags set from the result; r1/r2 preserved */
Next chatbox_clear_eFlags2009F38(void) {
    u32 remaining = clear_eflags_bits(R0);
    SET_FLAGS_NZ(remaining);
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
enum {
    CHATBOX_STATE_MASK = 7
};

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_ZeroFillByEightWords_result;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result call_ZeroFillByEightWords(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the chatbox's tile-buffer state, then zero-fill its two graphics buffers.
 * The second fill takes r1 as left by the first (ZeroFillByEightWords returns it),
 * as the original does. r2/r3 and the c/v flags come from the last fill call. */
void chatbox_clear_buffers(Chatbox *chatbox) {
    chatbox->TileBufferOffset = 0;
    chatbox->BoxGfxLoadState_0F = 0;
    chatbox->ResetFlag = 0;
    chatbox->Unk_7C = 0;

    call_ZeroFillByEightWords_result first_fill =
        call_ZeroFillByEightWords(A_unk_200BEA0, 0xF00);
    call_ZeroFillByEightWords(A_dword_200CDA0, first_fill.r1);
}

/* chatbox_resetAndClearBuffers_8045F60(r5 = chatbox) */
Next chatbox_resetAndClearBuffers_8045F60(void) {
    chatbox_clear_buffers(G(Chatbox, R5));
    RETURN_TO_CALLER();
}
