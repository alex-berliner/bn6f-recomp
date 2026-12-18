/*
 * asm36.c: readable functions of bn6f asm36.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── submenu_getStateBlockPtr_81312F4 ── */
/* submenu_getStateBlockPtr_81312F4: returns the address of the submenu state block.
 * Returns it in r0; the original does not touch any other register. */
static u32 submenu_get_state_block_ptr(void) {
    return A_unk_2037700;
}

/* submenu_getStateBlockPtr_81312F4(lr) -> r0 */
Next submenu_getStateBlockPtr_81312F4(void) {
    R0 = submenu_get_state_block_ptr();
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD9C_on_eTextScript201BA20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_result_chatbox_runScript_803FD9C_on_eTextScript201BA20;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result_chatbox_runScript_803FD9C_on_eTextScript201BA20 call_chatbox_runScript_803FD9C_chatbox_runScript_803FD9C_on_eTextScript201BA20(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result_chatbox_runScript_803FD9C_on_eTextScript201BA20){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the text script `script_idx` from the eTextScript201BA20 archive.
 * The archive is the first argument of the game routine, the script index is the second.
 * r4 and r5 pass through to the callee unchanged. */
static void run_chatbox_text_script(u32 script_idx, u32 r4_arg, u32 r5_arg) {
    call_chatbox_runScript_803FD9C_chatbox_runScript_803FD9C_on_eTextScript201BA20(A_eTextScript201BA20, script_idx, r4_arg, r5_arg);
}

/* chatbox_runScript_803FD9C_on_eTextScript201BA20: r0 = script index, r4, r5 pass through.
 * The callee leaves r0-r7, flags and lr as it sets them. */
Next chatbox_runScript_803FD9C_on_eTextScript201BA20(void) {
    run_chatbox_text_script(R0, R4, R5);
    RETURN_TO_CALLER();
}

/* ── menu_dispatchStateHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: link_getELinkStateAddress_803E8F8 has no typed C interface yet */
static inline u32 call_sub_803E8F8_menu_dispatchStateHandler(void) {
    GUEST_CALL(link_getELinkStateAddress_803E8F8);
    return R0;
}

/* Offset of the menu's current state index within its state block (r5). */
#define MENU_STATE_INDEX 0xE

/* Calls a menu state handler through its code address. The handler receives
 * r2 = the value from link_getELinkStateAddress_803E8F8, with r0/r1 still holding the handler address
 * and jump table base. Whatever it leaves in the registers goes to our caller. */
static void call_state_handler_menu_dispatchStateHandler(u32 handler, u32 table, u32 value) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    R2 = value;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the menu's current state. */
static void dispatch_menu_state(u32 menu) {
    u32 value = call_sub_803E8F8_menu_dispatchStateHandler();
    u32 state = LD8(menu + MENU_STATE_INDEX);
    u32 handler = LD32(A_jt_81322AC + state * 4);

    call_state_handler_menu_dispatchStateHandler(handler, A_jt_81322AC, value);
}

/* menu_dispatchStateHandler(r5 = menu state block) */
Next menu_dispatchStateHandler(void) {
    dispatch_menu_state(R5);
    RETURN_TO_CALLER();
}

/* ── menu_lookupStateTableEntry_81322B8 ── */
/* Reads the byte at offset 0x12 of the object in r5 and uses it as an index
 * into the 4-byte table at byte_81322C4. Returns the table entry. */
static u32 lookup_table_by_object_index(u32 object) {
    u32 index = LD8(object + 0x12);
    return byte_81322C4[index];
}

/* menu_lookupStateTableEntry_81322B8(r5 = object) -> r0 = table entry, r1 = table address */
Next menu_lookupStateTableEntry_81322B8(void) {
    R0 = lookup_table_by_object_index(R5);
    R1 = A_byte_81322C4;
    RETURN_TO_CALLER();
}

/* ── menu_lookupStateTableByte_81322C8 ── */
/* Result of the table lookup: r0 = looked-up byte, r1 = table address. */
typedef struct {
    u32 value;
    u32 table;
} TableLookup;

/* Reads the byte at offset 0x12 of the object, uses it as an index into the
 * byte table at A_byte_81322D4, and returns the entry together with the
 * table address (the original leaves that address in r1). */
static TableLookup lookup_table_byte(u32 object) {
    TableLookup result;
    u32 table = A_byte_81322D4;
    u32 index = LD8(object + 0x12);

    result.table = table;
    result.value = LD8(table + index);
    return result;
}

/* menu_lookupStateTableByte_81322C8(r5 = object) -> r0 = table entry, r1 = table address */
Next menu_lookupStateTableByte_81322C8(void) {
    TableLookup lookup = lookup_table_byte(R5);
    R0 = lookup.value;
    R1 = lookup.table;
    RETURN_TO_CALLER();
}

/* ── sub_81322D8 ── */
/* Table lookup: the entry selected by the object's sub-index byte, plus the table address.
 * The original leaves the table address in the second output, so both are returned. */
typedef struct {
    u32 entry;          /* table entry selected by the object's sub-index byte */
    u32 table_address;  /* address of the 4-entry constant table */
} TableLookupResult;

static TableLookupResult lookup_table_byte_sub_81322D8(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    TableLookupResult result;
    /* The sub-index byte at the object's +0x12 is taken to be its panel X (table index).
     * The object's struct is inferred from the summary, not confirmed by the part. */
    u32 sub_index = object->PanelX;
    result.table_address = A_byte_81322E4;                  /* table base address */
    result.entry = LD8(result.table_address + sub_index);   /* unsigned byte load */
    return result;
}

/* sub_81322D8(object) -> entry = table entry, table_address = table address */
Next sub_81322D8(void) {
    TableLookupResult result = lookup_table_byte_sub_81322D8(R5);
    R0 = result.entry;
    R1 = result.table_address;
    RETURN_TO_CALLER();
}

/* ── dispatchObjectMethod_81322E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 eLinkState_address(void);
/* generated wrapper: link_getELinkStateAddress_803E8F8 calls its typed function eLinkState_address directly (C values, no guest registers) */
static inline u32 call_sub_803E8F8(void) {
    return eLinkState_address();
}

/* Class-method dispatcher.
 *
 * link_getELinkStateAddress_803E8F8 looks up the runtime record for the object (its result is the
 * value the eventual handler receives in its third argument). The object's Element byte is the
 * method index; the table at off_8132304 holds one thunk address per index.
 * Control is transferred to that thunk, and whatever it leaves in the output
 * registers is what our callers see: this function only sets the call up and
 * lets the guest state flow through.
 *
 * Callee entry state (as in the original at the call):
 *   first  = the thunk address just loaded,
 *   second = table base (off_8132304),
 *   third  = the link state address,
 *   the rest untouched from our caller.
 */

/* register form: indirect call through a code address (mov lr, pc; bx r0).
 * The thunk must be entered with a specific guest register image, which no
 * typed wrapper can express; the helper builds it and makes the one call. */
static void call_method_thunk(u32 target, u32 table_base, u32 lookup_result) {
    R0 = target;
    R1 = table_base;
    R2 = lookup_result;
    GUEST_CALL_ADDR(target);
}

/* obj = the battle object whose element selects the method thunk */
static void run_class_dispatch(BattleObject *obj) {
    u32 linkStateAddress = call_sub_803E8F8();
    u32 methodIndex = obj->Element;
    /* Table of method thunk addresses, one word per method index */
    u32 methodThunk = off_8132304[methodIndex];
    call_method_thunk(methodThunk, A_off_8132304, linkStateAddress);
}

Next dispatchObjectMethod_81322E8(void) {
    run_class_dispatch(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8132310 ── */
/* Menu/object state dispatcher: the byte at object+0x12 selects one of several
 * handlers from the jump table at jt_8132324. The chosen handler is called and
 * its register results (r2-r12) flow straight through to this routine's own
 * caller; r0, r1 and the flags are scratch. */

/* register form: one-shot helper for a call through a code address (the
 * original's "mov lr, pc; bx rN"). It loads R0/R1 with the handler address and
 * jump-table base exactly as the original leaves them, and replicates the
 * original's push {lr} so the callee runs with the same guest SP and the same
 * leftover stack word is left behind in memory. */
static void call_menu_handler(u32 handler, u32 tableBase, u32 returnAddress) {
    R0 = handler;
    R1 = tableBase;
    SP -= 4;
    ST32(SP, returnAddress);
    GUEST_CALL_ADDR(handler);
    SP += 4;
}

/* Read the object's state byte, pick the matching handler from the jump table
 * and call it. r2 and r5 reach the handler untouched through the guest
 * register file, and whatever the handler leaves in r2-r12 is the result. */
static void dispatch_menu_handler(u32 objectPtr, u32 returnAddress) {
    u32 state = LD8(objectPtr + 0x12);
    u32 handler = LD32(A_jt_8132324 + (state << 2));
    call_menu_handler(handler, A_jt_8132324, returnAddress);
}

/* sub_8132310(r2 = argument, r5 = object, lr = caller return) -> r2..r12 */
Next sub_8132310(void) {
    dispatch_menu_handler(R5, LR);
    RETURN_TO_CALLER();
}

/* ── sub_8132330 ── */
/* Lookup table at A_byte_8132340: 16-bit entries, indexed by the chatbox's choice cursor byte (scaled by 2).
 * Stores the selected entry at the chatbox's halfword field at +0xA (the summary names this a menu lookup). */
static void store_table_halfword(u32 dest_addr, u32 obj_addr) {
    Chatbox *dest = G(Chatbox, dest_addr);
    Chatbox *obj = G(Chatbox, obj_addr);
    u32 index = obj->ChoiceCursorPos;
    u16 value = LD16(A_byte_8132340 + index * 2);
    ST16(dest_addr + oChatbox_ChoiceNumOptions, value);
}

/* sub_8132330(r2 = dest, r5 = obj) */
Next sub_8132330(void) {
    store_table_halfword(R2, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8132344 ── */
/* Copies a halfword from a small two-entry table into the destination's phase field.
 * The table index is the battle object's state/phase byte at oBattleObject_PanelY,
 * scaled by 2 (halfword entries). */
static void copy_table_halfword_to_field(u32 object_addr, u32 dest_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    BattleObject *dest = G(BattleObject, dest_addr);
    u32 index = object->PanelY;
    u16 entry = LD16(A_byte_8132354 + (index << 1));
    ST16(dest_addr + oBattleObject_CurPhase, entry);
}

/* sub_8132344(r2 = dest, r5 = object) -> no results; r0/r1 are clobbered */
Next sub_8132344(void) {
    copy_table_halfword_to_field(R5, R2);
    RETURN_TO_CALLER();
}

/* ── sub_8132358 ── */
/* Copy the 16-bit table entry selected by the object's PanelY byte into the
 * destination's phase field. The table is indexed by byte * 2 (halfword entries). */
static void copy_table_halfword(u32 obj_addr, u32 dest_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    BattleObject *dest = G(BattleObject, dest_addr);
    u32 table_index = obj->PanelY;
    u16 entry = LD16(A_byte_8132368 + table_index * 2);
    ST16(dest_addr + oBattleObject_CurPhase, entry); /* destination is a battle object (per the function name) */
}

/* sub_8132358(r2 = dest, r5 = obj) -> no outputs; clobbered flags are not used by callers */
Next sub_8132358(void) {
    copy_table_halfword(R5, R2);
    RETURN_TO_CALLER();
}

/* ── sub_813236C ── */
/* Store a halfword from a fixed table into the object's CurPhase field.
 * The table index is the u8 at offset 0x12 of the source struct, doubled
 * because each table entry is a halfword. The source struct is assumed to
 * be the battle state, whose field at 0x12 is the held chip index. */
static void store_table_value(u32 object_addr, u32 source_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    BattleState *source = G(BattleState, source_addr);
    u32 table_index = LD8(source_addr + oBattleState_HeldChipIndex);
    u16 table_value = LD16(A_byte_813237C + table_index * 2);
    ST16(object_addr + oBattleObject_CurPhase, table_value);
}

/* sub_813236C(object, source struct) -> nothing */
Next sub_813236C(void) {
    store_table_value(R2, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8132380 ── */
/* Look up a 16-bit value in a small table, indexed by the byte at obj+0x12
 * (two bytes per entry), and store it at dest+0xA. */
static void store_table_value_sub_8132380(u32 obj, u32 dest) {
    u32 index = LD8(obj + 0x12);
    u16 value = byte_8132390[index];
    ST16(dest + 0xA, value);
}

/* sub_8132380(r2 = dest, r5 = object) -> no outputs */
Next sub_8132380(void) {
    store_table_value_sub_8132380(R5, R2);
    RETURN_TO_CALLER();
}

/* ── sub_81325E4 ── */
/* Returns the byte at table[index], zero-extended, as the original's ldrb does.
 * The table data is the bytes 0x08 0x0C 0x10 0x00. */
static u32 lookup_table_byte_sub_81325E4(u32 index) {
    return dword_81325F0[index];
}

/* sub_81325E4(r0 = index) -> r0 = table byte, r1 = table base address */
Next sub_81325E4(void) {
    R0 = lookup_table_byte_sub_81325E4(R0);
    R1 = A_dword_81325F0;
    RETURN_TO_CALLER();
}

/* ── sub_81325F4 ── */
/* Byte lookup table at byte_8132600 (0x14, 0x18, 0x1C, 0x00, 0x01, ...). */

/* Result of the lookup: the byte at table[index] and the table's address. */
typedef struct {
    u32 value;
    u32 table;
} TableLookup_sub_81325F4;

/* Reads one byte of the table at byte_8132600, indexed by 'index'. */
static TableLookup_sub_81325F4 lookup_table_byte_sub_81325F4(u32 index) {
    TableLookup_sub_81325F4 result;
    result.table = A_byte_8132600;
    result.value = LD8(result.table + index);
    return result;
}

/* sub_81325F4(r0 = index) -> r0 = table byte, r1 = table address */
Next sub_81325F4(void) {
    TableLookup_sub_81325F4 lookup = lookup_table_byte_sub_81325F4(R0);
    R0 = lookup.value;
    R1 = lookup.table;
    RETURN_TO_CALLER();
}

/* ── sub_8132614 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_eStruct200BC30_block(void);
/* generated wrapper: sub_803EBB8 calls its typed function clear_eStruct200BC30_block directly (C values, no guest registers) */
static inline void call_sub_803EBB8(void) {
    clear_eStruct200BC30_block();
}

typedef struct {
    u32 state;          /* the menu state the dispatch handled */
    u32 scratch1;
    u32 scratch2;
    u32 scratch3;
    u32 scratch4;
    u32 object;         /* the object address the dispatch leaves behind */
    u32 scratch6;
    u32 scratch7;
    u32 scratch8;
    u32 scratch9;
    u32 toolkit;        /* the toolkit pointer, unchanged */
    u32 scratch11;
    u32 scratch12;
} call_menu_dispatchStateHandler_result;
/* register form: generated wrapper: menu_dispatchStateHandler has no typed C interface yet */
static inline call_menu_dispatchStateHandler_result call_menu_dispatchStateHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_dispatchStateHandler);
    return (call_menu_dispatchStateHandler_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 code;           /* the sub-state code looked up from the table */
    u32 scratch;
} call_sub_81325F4_result;
/* register form: generated wrapper: sub_81325F4 has no typed C interface yet */
static inline call_sub_81325F4_result call_sub_81325F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81325F4);
    return (call_sub_81325F4_result){ R0, R1 };
}

/* Named values of the menu sub-state logic. */
enum {
    MENU_OBJECT_INDEX_SET = 8,          /* Index written before the dispatch */
    MENU_OBJECT_LIST_INDEX_SET = 4,     /* ListIndex written last */
    MENU_RESULT_VALUE = 4,              /* return value of the sub-state update */
    MENU_STATE_LOOKUP_FIRST = 0x18,     /* states that use the table lookup */
    MENU_STATE_LOOKUP_SECOND = 0x1C,
    MENU_STATE_ALT_CODE_A = 0x20,       /* state that gets the alternate code */
    MENU_STATE_ALT_CODE_B = 0x24,       /* state that gets the alternate code */
    SUB_STATE_CODE_ALT = 0x0C,          /* Type written for the alternate states */
    SUB_STATE_CODE_DEFAULT = 0x10       /* Type written for all other states */
};

/* Result of update_menu_sub_state. value is the function's return value. objectAddr is
 * the object address the dispatch leaves behind, written back for the caller. cmpLhs and
 * cmpRhs are the operands of the last compare the original runs, so the adapter can
 * reproduce its C and V flags. */
typedef struct {
    u32 value;
    u32 objectAddr;
    u32 cmpLhs;
    u32 cmpRhs;
} SubStateResult;

/* Sets the menu object's sub-state codes and returns the flag operands.
 * Index is set to 8 before the dispatch. After it, Type gets a code chosen by the dispatch
 * state: 0x0C for states 0x20 and 0x24, the table lookup for states 0x18 and 0x1C, and 0x10
 * otherwise. ListIndex is set to 4 last. The adapter passes the same object twice: as the
 * address for the dispatch call, and as the typed pointer for the stores. */
static SubStateResult update_menu_sub_state(u32 objectAddr, BattleObject *object) {
    call_menu_dispatchStateHandler_result dispatch;
    u32 state;
    u32 subCode;
    SubStateResult result;

    call_sub_803EBB8();
    object->Index = MENU_OBJECT_INDEX_SET;

    /* The dispatch hands back the object address. The stores below go through the typed
     * pointer, which assumes the dispatch leaves the same object address behind. */
    dispatch = call_menu_dispatchStateHandler(objectAddr);
    state = dispatch.state;

    if (state == MENU_STATE_LOOKUP_FIRST || state == MENU_STATE_LOOKUP_SECOND) {
        /* KNOWN GAP: on this path the original's C and V come from the last flag-setting
         * instruction inside sub_81325F4, and its wrapper does not return flags. The
         * operands below are a placeholder, so C and V will differ here until that
         * wrapper exposes .c and .v. */
        subCode = call_sub_81325F4(object->PanelX).code;
        result.cmpLhs = state;
        result.cmpRhs = MENU_STATE_LOOKUP_FIRST;
    } else if (state == MENU_STATE_ALT_CODE_A) {
        subCode = SUB_STATE_CODE_ALT;
        result.cmpLhs = state;
        result.cmpRhs = MENU_STATE_ALT_CODE_A;
    } else {
        /* Both the 0x24 case and the default case end on the same compare. */
        if (state == MENU_STATE_ALT_CODE_B) {
            subCode = SUB_STATE_CODE_ALT;
        } else {
            subCode = SUB_STATE_CODE_DEFAULT;
        }
        result.cmpLhs = state;
        result.cmpRhs = MENU_STATE_ALT_CODE_B;
    }

    object->Type = subCode;
    object->ListIndex = MENU_OBJECT_LIST_INDEX_SET;

    result.value = MENU_RESULT_VALUE;
    result.objectAddr = dispatch.object;
    return result;
}

/* sub_8132614: input is the menu object address; output is the value 4 and the object
 * address written back. The original's final MOV sets N and Z, while its last CMP sets C
 * and V, so the flags are set in that order. */
Next sub_8132614(void) {
    SubStateResult result = update_menu_sub_state(R5, G(BattleObject, R5));
    R0 = result.value;
    R5 = result.objectAddr;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── HandleSaveMenu8132B88 ── */
/* Calls a handler through its code address (a jump table entry, Thumb bit set).
 * The handler sees the same registers the original passes it (r5 = menu state,
 * r4 and r10 untouched) and returns with its results left in the registers. */
static void call_save_menu_handler(u32 handler_address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_address);
}

/* Save menu state dispatcher. The state byte at [state+1] selects a handler
 * from SaveMenuJumpTable8132B9C (entries: open, update, exit). The index is the
 * raw byte with no scaling, as in the original `ldr r0, [r0, r1]`. */
static void dispatch_save_menu_phase(u32 state) {
    u8 phase = LD8(state + 1);
    u32 handler = SaveMenuJumpTable8132B9C[phase / sizeof(*SaveMenuJumpTable8132B9C)];
    call_save_menu_handler(handler);
}

/* HandleSaveMenu8132B88: r5 = menu state pointer. Returns to the caller
 * with the handler's results left in the registers. */
Next HandleSaveMenu8132B88(void) {
    dispatch_save_menu_phase(R5);
    RETURN_TO_CALLER();
}

/* ── OpenSaveMenu8132BA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_zeroFillVRAM_result_OpenSaveMenu8132BA8;
/* register form: generated wrapper: zeroFillVRAM has no typed C interface yet */
static inline call_zeroFillVRAM_result_OpenSaveMenu8132BA8 call_zeroFillVRAM_OpenSaveMenu8132BA8(void) {
    GUEST_CALL(zeroFillVRAM);
    return (call_zeroFillVRAM_result_OpenSaveMenu8132BA8){ R2, R3 };
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_OpenSaveMenu8132BA8(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(u32 toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_OpenSaveMenu8132BA8(void) {
    zero_fill_bg_tile_id_blocks(A_eToolkit);
}

/* register form: generated wrapper: toolkit_applyOverlayPalette_80015FC has no typed C interface yet */
static inline void call_toolkit_applyOverlayPalette_80015FC_OpenSaveMenu8132BA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
}

typedef struct { u32 r2, r3, r5; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R2, R3, R5 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result_OpenSaveMenu8132BA8;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_OpenSaveMenu8132BA8 call_battle_resetEStructRecords_8046664_OpenSaveMenu8132BA8(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_OpenSaveMenu8132BA8){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_countEventFlagChips_81207F8_result;
/* register form: generated wrapper: countEventFlagChips_81207F8 has no typed C interface yet */
static inline call_countEventFlagChips_81207F8_result call_countEventFlagChips_81207F8(u32 r0) {
    R0 = r0;
    GUEST_CALL(countEventFlagChips_81207F8);
    return (call_countEventFlagChips_81207F8_result){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r4, r5; } call_battle_countValidChipSlots_8021CA8_result;
/* register form: generated wrapper: battle_countValidChipSlots_8021CA8 has no typed C interface yet */
static inline call_battle_countValidChipSlots_8021CA8_result call_battle_countValidChipSlots_8021CA8(void) {
    GUEST_CALL(battle_countValidChipSlots_8021CA8);
    return (call_battle_countValidChipSlots_8021CA8_result){ R0, R4, R5 };
}

typedef struct { u32 r4, r5; } call_saveMenu_config_textscript_8132CB8_result;
/* register form: generated wrapper: saveMenu_config_textscript_8132CB8 has no typed C interface yet */
static inline call_saveMenu_config_textscript_8132CB8_result call_saveMenu_config_textscript_8132CB8(void) {
    GUEST_CALL(saveMenu_config_textscript_8132CB8);
    return (call_saveMenu_config_textscript_8132CB8_result){ R4, R5 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_saveMenu_8132D9C_result;
/* register form: generated wrapper: saveMenu_8132D9C has no typed C interface yet */
static inline call_saveMenu_8132D9C_result call_saveMenu_8132D9C(void) {
    GUEST_CALL(saveMenu_8132D9C);
    return (call_saveMenu_8132D9C_result){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5; } call_gfx_fillAllBandedTilemaps_81330AC_result;
/* register form: generated wrapper: gfx_fillAllBandedTilemaps_81330AC has no typed C interface yet */
static inline call_gfx_fillAllBandedTilemaps_81330AC_result call_gfx_fillAllBandedTilemaps_81330AC(void) {
    GUEST_CALL(gfx_fillAllBandedTilemaps_81330AC);
    return (call_gfx_fillAllBandedTilemaps_81330AC_result){ R4, R5 };
}

typedef struct { u32 r4, r5; } call_saveMenu_8132EF4_result;
/* register form: generated wrapper: saveMenu_8132EF4 has no typed C interface yet */
static inline call_saveMenu_8132EF4_result call_saveMenu_8132EF4(u32 r5) {
    R5 = r5;
    GUEST_CALL(saveMenu_8132EF4);
    return (call_saveMenu_8132EF4_result){ R4, R5 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_saveMenuTextGfx_8132F4C_result;
/* register form: generated wrapper: saveMenuTextGfx_8132F4C has no typed C interface yet */
static inline call_saveMenuTextGfx_8132F4C_result call_saveMenuTextGfx_8132F4C(void) {
    GUEST_CALL(saveMenuTextGfx_8132F4C);
    return (call_saveMenuTextGfx_8132F4C_result){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5; } call_decomposeTileBlock_8132FD0_result;
/* register form: generated wrapper: decomposeTileBlock_8132FD0 has no typed C interface yet */
static inline call_decomposeTileBlock_8132FD0_result call_decomposeTileBlock_8132FD0(u32 r5) {
    R5 = r5;
    GUEST_CALL(decomposeTileBlock_8132FD0);
    return (call_decomposeTileBlock_8132FD0_result){ R4, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_result_OpenSaveMenu8132BA8;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result_OpenSaveMenu8132BA8 call_chatbox_runScript_803FD9C_OpenSaveMenu8132BA8(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result_OpenSaveMenu8132BA8){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

/* OpenSaveMenu8132BA8 (08132BA8-08132C34): clears VRAM and palettes, sets up the
 * render registers and the save-menu header, runs the screen fade, counts chips,
 * builds the menu tiles and opens the save dialog.
 * Callees return r4/r5 as scratch values, so the menu pointer is threaded through
 * each call's returned r5. Returns the final r5. */
static u32 open_save_menu(u32 toolkit_addr, u32 menuState) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    RenderInfo *renderInfo;
    call_countEventFlagChips_81207F8_result chips;
    call_battle_countValidChipSlots_8021CA8_result validSlots;
    call_decomposeTileBlock_8132FD0_result tiles;

    /* Reset video memory and the overlay palette. */
    call_zeroFillVRAM_OpenSaveMenu8132BA8();
    call_ZeroFill_byte_3001960_OpenSaveMenu8132BA8();
    call_ZeroFillGFX30025c0_OpenSaveMenu8132BA8();
    call_toolkit_applyOverlayPalette_80015FC_OpenSaveMenu8132BA8(0x10);

    /* Render setup: write 0x1F40, then clear six halfwords. */
    renderInfo = toolkit->RenderInfoPtr;
    renderInfo->LCDControl = 0x1F40;
    renderInfo->BGScrollXOffset = 0;
    renderInfo->BGScrollY = 0;
    renderInfo->BG1ScrollXAlt = 0;
    renderInfo->BGScrollY2 = 0;
    renderInfo->BG2ScrollX = 0;
    renderInfo->BG3ScrollY = 0;

    /* Menu state header. */
    ST8(menuState + 1, 4);
    ST8(menuState + 2, 0);

    /* Fade the screen and reset the e-structure records. */
    menuState = call_SetScreenFade(8, 0x10).r5;
    menuState = call_battle_resetEStructRecords_8046664_OpenSaveMenu8132BA8().r5;

    /* Chip counts for event flags 0, 1 and 2. */
    chips = call_countEventFlagChips_81207F8(0);
    menuState = chips.r5;
    ST16(menuState + 0xC, chips.r0);

    chips = call_countEventFlagChips_81207F8(1);
    menuState = chips.r5;
    ST16(menuState + 0xE, chips.r0);

    chips = call_countEventFlagChips_81207F8(2);
    menuState = chips.r5;
    ST16(menuState + 0x10, chips.r0);

    validSlots = call_battle_countValidChipSlots_8021CA8();
    menuState = validSlots.r5;
    ST32(menuState + 0x14, validSlots.r0);

    /* Build the menu text, tilemaps and tile blocks. */
    menuState = call_saveMenu_config_textscript_8132CB8().r5;
    menuState = call_saveMenu_8132D9C().r5;
    menuState = call_gfx_fillAllBandedTilemaps_81330AC().r5;
    menuState = call_saveMenu_8132EF4(menuState).r5;
    menuState = call_saveMenuTextGfx_8132F4C().r5;

    tiles = call_decomposeTileBlock_8132FD0(menuState);
    menuState = tiles.r5;

    /* Run text script 0xA in the chat box, then set the e-flags for the menu. */
    menuState = call_chatbox_runScript_803FD9C_OpenSaveMenu8132BA8(A_eTextScript201BF00, 0xA, tiles.r4, menuState).r5;
    call_chatbox_set_eFlags2009F38(0x40);

    return menuState;
}

/* OpenSaveMenu8132BA8: r10 = toolkit, r5 = menu state; returns the final r5.
 * r8-r12 are left by the callees, as in the original. */
Next OpenSaveMenu8132BA8(void) {
    R5 = open_save_menu(R10, R5);
    RETURN_TO_CALLER();
}

/* ── SaveMenuUpdate8132C34 ── */
/* Calls one handler of the save-menu jump table. Like the original's
 * `mov lr, pc; bx r0`, the handler gets r0 = its address and r1 = the state index. */
static void run_save_menu_handler(u32 handler, u32 state_index) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state_index;
    GUEST_CALL_ADDR(handler);
}

/* Runs the save-menu handler for the current state. The state byte at +2
 * indexes the handler table, which is read directly from the table base. */
static void save_menu_update(u32 state) {
    u32 state_index = LD8(state + 2);
    u32 handler = JumpTable8132C48[state_index / sizeof(*JumpTable8132C48)];
    run_save_menu_handler(handler, state_index);
}

/* SaveMenuUpdate8132C34: r5 = save-menu state; returns with r5 as the handler left it. */
Next SaveMenuUpdate8132C34(void) {
    save_menu_update(R5);
    RETURN_TO_CALLER();
}

/* ── SaveMenuOpenUpdate8132C50 ── */
/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active_SaveMenuOpenUpdate8132C50(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();   /* Z set → fade is not active */
}

/* register form: calls chatbox_clear_eFlags2009F38 outside this file, which has no typed C interface yet */
static void clear_chatbox_flags(u32 eflags) {
    R0 = eflags;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
}

/* register form: calls saveMenuTextGfx_8132F4C outside this file, which has no typed C interface yet */
static void call_save_menu_text_gfx(void) {
    GUEST_CALL(saveMenuTextGfx_8132F4C);
}

/* While the screen is fading, clear the chatbox eFlags and mark the save-menu
 * state byte.  Always refresh the save-menu text graphics at the end.
 * menu_ptr is the save-menu object (r5), preserved by every callee. */
static void save_menu_open_update(u32 menu_ptr) {
    if (screen_fade_active_SaveMenuOpenUpdate8132C50()) {
        clear_chatbox_flags(0x40);
        ST8(menu_ptr + 2, 4);   /* state = SAVE_MENU_FADING */
    }
    call_save_menu_text_gfx();
}

/* SaveMenuOpenUpdate8132C50(r5 = menu object ptr) → all regs/flags from saveMenuTextGfx */
Next SaveMenuOpenUpdate8132C50(void) {
    save_menu_open_update(R5);
    RETURN_TO_CALLER();
}

/* ── SaveMenuUpdate8132C68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_SaveMenuUpdate8132C68;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_SaveMenuUpdate8132C68 call_chatbox_mask_eFlags2009F38_SaveMenuUpdate8132C68(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_SaveMenuUpdate8132C68){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_SaveMenuUpdate8132C68;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_SaveMenuUpdate8132C68 call_SetScreenFade_SaveMenuUpdate8132C68(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_SaveMenuUpdate8132C68){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_SaveMenuUpdate8132C68(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_saveMenuTextGfx_8132F4C_result_SaveMenuUpdate8132C68;
/* register form: generated wrapper: saveMenuTextGfx_8132F4C has no typed C interface yet */
static inline call_saveMenuTextGfx_8132F4C_result_SaveMenuUpdate8132C68 call_saveMenuTextGfx_8132F4C_SaveMenuUpdate8132C68(void) {
    GUEST_CALL(saveMenuTextGfx_8132F4C);
    return (call_saveMenuTextGfx_8132F4C_result_SaveMenuUpdate8132C68){ R4, R5, R8, R9, R10, R11, R12 };
}

/* Chatbox gate: true when the save panel should be shown and faded in.
 * The original tests flag 0x08 first, then flags 0x20 and 0x110 (both must be set),
 * and stops at the first decisive check. */
static bool save_panel_requested(void) {
    if (!call_chatbox_mask_eFlags2009F38_SaveMenuUpdate8132C68(0x08).z)
        return true;
    if (call_chatbox_mask_eFlags2009F38_SaveMenuUpdate8132C68(0x20).z)
        return false;
    return !call_chatbox_mask_eFlags2009F38_SaveMenuUpdate8132C68(0x110).z;
}

/* SaveMenuUpdate8132C68: r5 = menu state pointer. Shows the save panel when the
 * gate passes (sets the state byte at offset 1 to 8, fades the screen, sets the
 * chatbox flag 0x40), then always refreshes the save menu text graphics. */
static void save_menu_update_SaveMenuUpdate8132C68(u32 menu_state) {
    if (save_panel_requested()) {
        ST8(menu_state + 1, 8);
        call_SetScreenFade_SaveMenuUpdate8132C68(0x0C, 0x0C);
        call_chatbox_set_eFlags2009F38_SaveMenuUpdate8132C68(0x40);
    }
    call_saveMenuTextGfx_8132F4C_SaveMenuUpdate8132C68();
}

/* sub_8132C68(r5 = menu state, r10 = as on entry) -> r5 r8 r9 r10 r11 r12 (left by the callee) */
Next SaveMenuUpdate8132C68(void) {
    save_menu_update_SaveMenuUpdate8132C68(R5);
    RETURN_TO_CALLER();
}

/* ── ExitSaveMenu8132CA0 ── */
/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active_ExitSaveMenu8132CA0(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();       /* Z set means no fade is active */
}

/* register form: calls chatbox_set_eFlags2009F38 outside this file, which has no typed C interface yet */
static void chatbox_set_eflags(void) {
    R0 = 0x40;
    GUEST_CALL(chatbox_set_eFlags2009F38);
}

/* register form: calls pet_menuExitToMap_811F708 outside this file, which has no typed C interface yet */
static void pet_menu_exit_to_map(void) {
    GUEST_CALL(pet_menuExitToMap_811F708);
}

/* register form: calls saveMenuTextGfx_8132F4C outside this file, which has no typed C interface yet */
static void save_menu_text_gfx(void) {
    GUEST_CALL(saveMenuTextGfx_8132F4C);
}

/* Exit the save menu: when a screen fade is in progress, reset chatbox e-flags and
 * transition the PET menu back to the map; then refresh save-menu text graphics.
 * All output registers and flags come from the final saveMenuTextGfx call. */
static void exit_save_menu(void) {
    if (screen_fade_active_ExitSaveMenu8132CA0()) {
        chatbox_set_eflags();
        pet_menu_exit_to_map();
    }
    save_menu_text_gfx();
}

/* ExitSaveMenu8132CA0: outputs r0-r3, r10-r12, lr, nz, c, v from saveMenuTextGfx_8132F4C */
Next ExitSaveMenu8132CA0(void) {
    exit_save_menu();
    RETURN_TO_CALLER();
}

/* ── saveMenu_config_textscript_8132CB8 ── */
/* saveMenu_config_textscript_8132CB8: rebuilds the save menu's init-ref list,
 * decompresses the background data, loads the network text script and draws
 * the text-script background tiles.
 *
 * Register contract: the original pushes r4-r7 on entry and pops them on
 * exit, so the listed outputs r4-r7 are just the incoming values restored.
 * Because the CopyBackgroundTiles helper passes its 5th/6th argument in
 * guest R4/R5, the adapter saves the incoming r4-r7 and restores them after
 * the typed function has run. */

/* register form: calls getKeyedTableEntry_811FB84 outside this file, which has no typed C interface yet */
static u32 convert_init_ref(u32 data, u32 size) {
    R0 = data;
    R1 = size;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return R0;
}

/* register form: calls decompAndCopyData outside this file, which has no typed C interface yet */
static void decomp_and_copy(u32 list) {
    R0 = list;
    GUEST_CALL(decompAndCopyData);
}

/* register form: calls battle_loadTileGridByNavi_8123300 outside this file, which has no typed C interface yet */
static void load_network_text_script(u32 ptr_table, u32 script_area, u32 decomp_buffer) {
    R0 = ptr_table;
    R1 = script_area;
    R2 = decomp_buffer;
    GUEST_CALL(battle_loadTileGridByNavi_8123300);
}

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet
 * (r4/r5 carry the 5th and 6th arguments; the adapter restores the caller's r4-r7 afterwards) */
static void copy_background_tiles_saveMenu_config_textscript_8132CB8(u32 j, u32 i, u32 tile_block, u32 tile_ids,
                                  u32 j_size, u32 i_size) {
    R0 = j;
    R1 = i;
    R2 = tile_block;
    R3 = tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
}

/* Table at off_8132D58: two entries of four words each --
 * { data pointer, size, extra word, extra word } -- describing the records
 * that get assembled into the init-ref list at eDecompInitRefsBuffer. */

/* Build the init-ref list: for each table entry, store the pointer produced by
 * convert_init_ref() followed by the entry's two extra words verbatim, then a
 * zero terminator. */
static void build_init_ref_list(void) {
    u32 dest = A_eDecompInitRefsBuffer;
    u32 table = A_off_8132D58;
    u32 out = 0;

    for (u32 src = 0; src < 0x20; src += 16) {
        u32 data = LD32(table + src);
        u32 size = LD32(table + src + 4);

        ST32(dest + out, convert_init_ref(data, size));
        out += 4;

        for (u32 k = 2; k < 4; k++) {
            ST32(dest + out, LD32(table + src + k * 4));
            out += 4;
        }
    }

    ST32(dest + out, 0);
}

/* Set up everything the save menu needs before it opens. */
static void save_menu_config_textscript(void) {
    build_init_ref_list();

    /* Decompressing the assembled list supplies part of the background
     * (omitting it leaves the background partially drawn). */
    decomp_and_copy(A_eDecompInitRefsBuffer);

    /* Second compressed blob for the background
     * (omitting it leaves the background black). */
    decomp_and_copy(A_off_8132D80);

    /* Decompress the network text script (omitting it crashes the save menu). */
    load_network_text_script(A_TextScriptNetworkPtrs8132D18,
                             A_eTextScript201BF00,
                             A_eDecompBuffer2013A00);

    /* Copy the 30x20 grid of text-script background tiles from tile block 1. */
    copy_background_tiles_saveMenu_config_textscript_8132CB8(0, 0, 1, A_eTextScript201BA00, 0x1E, 0x14);
}

Next saveMenu_config_textscript_8132CB8(void) {
    /* The original's push/pop of r4-r7: outputs are the incoming values. */
    u32 r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7;
    save_menu_config_textscript();
    R4 = r4_in; R5 = r5_in; R6 = r6_in; R7 = r7_in;
    RETURN_TO_CALLER();
}

/* ── saveMenu_8132D9C ── */
/* register form: calls renderTextGfx_8045F8C outside this file, which has no typed C interface yet.
 * Saves/restores R4–R7 because the callee uses them as scratch after consuming them as parameters. */
static void render_text(u32 script, u32 index, u32 dest, u32 tilemap,
                        u32 width, u32 height, u32 font, u32 flag) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = script; R1 = index; R2 = dest; R3 = tilemap;
    R4 = width;  R5 = height; R6 = font; R7 = flag;
    GUEST_CALL(renderTextGfx_8045F8C);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
}

/* register form: calls sub_8132FB8 outside this file, which has no typed C interface yet */
static void save_slot_update(u32 value, u32 data) {
    R0 = value; R1 = data;
    GUEST_CALL(sub_8132FB8);
}

/* register form: calls storeTableEntryIntoUnk200a220Field8_8132FC4 outside this file, which has no typed C interface yet */
static void store_table_entry(u32 index, u32 data) {
    R0 = index; R1 = data;
    GUEST_CALL(storeTableEntryIntoUnk200a220Field8_8132FC4);
}

/* register form: calls protectedZennyOrZero_803D06C outside this file, which has no typed C interface yet */
static u32 query_save_state(void) {
    GUEST_CALL(protectedZennyOrZero_803D06C);
    return R0;
}

/* Render all text elements of the save-game menu into tilemap 0x6004000–0x6005400.
 * menu_ctx is the save-menu state pointer (r10): field 0x34 = per-slot data,
 * field 0x38 = status-block pointer whose +8 receives the save-state query result. */
static void saveMenu_render(u32 menu_ctx) {
    u32 script  = A_eTextScript201BF00;
    u32 font    = A_dword_86B7AE0;
    u32 slot    = LD32(menu_ctx + 0x34);

    /* Tile-name headers: 4 columns, 8×1 tiles each */
    render_text(script, 0, A_byte_2017A00, 0x6004000, 8, 1, font, 0);
    render_text(script, 1, A_unk_2017E00,  0x6004200, 8, 1, font, 0);
    render_text(script, 2, A_unk_2018200,  0x6004400, 8, 1, font, 0);
    render_text(script, 3, A_unk_2018600,  0x6004600, 8, 1, font, 0);

    /* Three save-file name rows (3×1 tiles), each preceded by a slot update */
    save_slot_update(0x0C, slot);
    render_text(script, 7, A_unk_2018E00, 0x6004A00, 3, 1, font, 0);

    save_slot_update(0x0E, slot);
    render_text(script, 7, A_unk_2019200, 0x6004C00, 3, 1, font, 0);

    save_slot_update(0x10, slot);
    render_text(script, 7, A_unk_2019600, 0x6004E00, 3, 1, font, 0);

    store_table_entry(0x14, slot);

    /* Info line (7×1 tiles) */
    render_text(script, 8, A_byte_2019A00, 0x6005000, 7, 1, font, 0);

    /* Query save state and store result into the status block */
    u32 state = query_save_state();
    u32 status = LD32(menu_ctx + 0x38);
    ST32(status + 8, state);

    /* Footer lines */
    render_text(script, 6, A_savemenuFilenameBuffer, 0x6005200, 7, 1, font, 0);
    render_text(script, 5, A_unk_201A200, 0x6005400, 5, 1, font, 0);
}

/* saveMenu_8132D9C(r10 = save-menu context pointer) – renders the entire save menu.
 * R4–R9 are preserved; R0–R3, R10–R12, LR and flags are clobbered by callees. */
Next saveMenu_8132D9C(void) {
    saveMenu_render(R10);
    RETURN_TO_CALLER();
}

/* ── saveMenu_8132EF4 ── */
/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet */
static void copy_background_tiles_saveMenu_8132EF4(u32 j, u32 i, u32 tile_block_32x32, const u16 *tile_ids,
                                  u32 j_size, u32 i_size) {
    R0 = j;
    R1 = i;
    R2 = tile_block_32x32;
    R3 = (u32)tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
}

/* Values the original passes through untouched (it pushes r4-r7 and pops them back). */
typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
} PreservedRegs;

/* Draw the save menu's background: the header text tilemap and three window
 * pieces, blitted into tile block 2 of the background at fixed positions. */
static PreservedRegs draw_save_menu_background(u32 r4, u32 r5, u32 r6, u32 r7) {
    copy_background_tiles_saveMenu_8132EF4(6, 3, 2, (const u16 *)A_unk_201C400, 8, 8);
    copy_background_tiles_saveMenu_8132EF4(0x12, 3, 2, (const u16 *)A_unk_201C480, 7, 2);
    copy_background_tiles_saveMenu_8132EF4(0x12, 7, 2, (const u16 *)A_unk_201C4A0, 7, 2);
    copy_background_tiles_saveMenu_8132EF4(0x12, 9, 2, (const u16 *)A_unk_201C4C0, 7, 2);
    {
        PreservedRegs preserved = { r4, r5, r6, r7 };
        return preserved;
    }
}

/* saveMenu_8132EF4() -> r2 r3 r4 r5 r6 r7
 * r4-r7 are preserved; r2/r3 are whatever CopyBackgroundTiles last leaves there. */
Next saveMenu_8132EF4(void) {
    PreservedRegs preserved = draw_save_menu_background(R4, R5, R6, R7);
    R4 = preserved.r4;
    R5 = preserved.r5;
    R6 = preserved.r6;
    R7 = preserved.r7;
    RETURN_TO_CALLER();
}

/* ── saveMenuTextGfx_8132F4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void refresh_bcd_counters(u32 toolkit);
/* generated wrapper: sub_8132F78 calls its typed function refresh_bcd_counters directly (C values, no guest registers) */
static inline void call_sub_8132F78(void) {
    refresh_bcd_counters(A_eToolkit);
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_renderTextGfx_8045F8C_result_saveMenuTextGfx_8132F4C;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_saveMenuTextGfx_8132F4C call_renderTextGfx_8045F8C_saveMenuTextGfx_8132F4C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_saveMenuTextGfx_8132F4C){ R0, R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draw the save menu's text: run the setup step, then render the text script
 * at eTextScript201BF00 through the buffer at unk_2018A00 into BG VRAM. */
static void render_save_menu_text(void) {
    call_sub_8132F78();
    call_renderTextGfx_8045F8C_saveMenuTextGfx_8132F4C(A_eTextScript201BF00,
                               4,
                               A_unk_2018A00,    /* graphics work buffer */
                               0x6004800,        /* VRAM destination */
                               7,
                               1,
                               A_dword_86B7AE0,
                               0);
}

/* register form: the renderTextGfx_8045F8C wrapper leaves its r4-r7 arguments in
 * those registers, but callers of this function expect their own r4-r7 back. */
static void draw_save_menu_text(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    render_save_menu_text();

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* saveMenuTextGfx_8132F4C() */
Next saveMenuTextGfx_8132F4C(void) {
    draw_save_menu_text();
    RETURN_TO_CALLER();
}

/* ── sub_8132F78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_memory_bcd_8000D84_result;
/* register form: generated wrapper: memory_bcd_8000D84 has no typed C interface yet */
static inline call_memory_bcd_8000D84_result call_memory_bcd_8000D84(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcd_8000D84);
    return (call_memory_bcd_8000D84_result){ R0 };
}

/* Two-digit decimal from one BCD byte: high nibble = tens, low nibble = ones. */
static u32 bcd_byte_to_decimal(u32 bcd_byte) {
    u32 tens = (bcd_byte >> 4) & 0xF;
    u32 ones = bcd_byte & 0xF;
    return tens * 10 + ones;
}

/* Converts the BCD value at toolkit->S2001c04->+0x18 into two decimal counters
 * in the block at toolkit->Unk200a220:
 *   +0x0C = decimal of bits 16-23 of the BCD value
 *   +0x08 = decimal of bits 24-31 of the BCD value */
void refresh_bcd_counters(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S2001c04 *state = toolkit->S2001c04_Ptr;
    S200A220 *counters = toolkit->Unk200a220_Ptr;

    u32 bcd = call_memory_bcd_8000D84(state->GameTimeFrames).r0;

    counters->Unk_0c = bcd_byte_to_decimal(bcd >> 16);
    counters->Unk_08 = bcd_byte_to_decimal(bcd >> 24);
}

/* sub_8132F78(r10 = toolkit) -> no results, no flags */
Next sub_8132F78(void) {
    refresh_bcd_counters(R10);
    RETURN_TO_CALLER();
}

/* ── sub_8132FB8 ── */
/* Reads a halfword from base + index and stores it, zero-extended, at offset 8
 * of the block that the toolkit's Unk200a220 pointer refers to. */
static void store_table_halfword_sub_8132FB8(u32 index, u32 base, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S200A220 *block = toolkit->Unk200a220_Ptr;
    u32 value = LD16(base + index);
    block->Unk_08 = value;
}

/* sub_8132FB8(r0 = index, r1 = table base, r10 = toolkit) -> nothing.
 * r0 and r2 are clobbers, so the loaded value is not returned in r0. */
Next sub_8132FB8(void) {
    store_table_halfword_sub_8132FB8(R0, R1, R10);
    RETURN_TO_CALLER();
}

/* ── storeTableEntryIntoUnk200a220Field8_8132FC4 ── */
/* Copy the table entry at table_base + offset into the field at +8 of the
 * Unk200a220 block that the toolkit points to. */
static void store_table_entry_into_unk200a220(u32 table_base, u32 offset, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S200A220 *unk200a220 = toolkit->Unk200a220_Ptr;
    u32 entry = LD32(table_base + offset);
    unk200a220->Unk_08 = entry;
}

/* storeTableEntryIntoUnk200a220Field8_8132FC4(r0 = offset, r1 = table base, r10 = toolkit) */
Next storeTableEntryIntoUnk200a220Field8_8132FC4(void) {
    store_table_entry_into_unk200a220(R1, R0, R10);
    RETURN_TO_CALLER();
}

/* ── decomposeTileBlock_8132FD0 ── */
/* register form: calls SWI 6 (game-custom tile-chain decompression), no typed C interface yet */
static u32 swi6_decompress_tile(u32 tile, u32 param) {
    R0 = tile;
    R1 = param;
    swi_call(6);
    return R0;  /* next tile in chain; 0 means end */
}

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet */
static void copy_bg_tiles_sub_8132FD0(u32 j, u32 i, u32 which_block, u32 tile_ids,
                          u32 j_size, u32 i_size) {
    R0 = j; R1 = i; R2 = which_block; R3 = tile_ids; R4 = j_size; R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
}

/* Build the interleaved tile-ID list for one 3-block strip into eDecompBuffer2013A00,
 * then blit it via CopyBackgroundTiles.
 * tile_block_header points to a structure whose u16 fields at +0xC/+0xE/+0x10 give
 * the starting tile of each block's compression chain. */
static void decompose_tile_block(u32 tile_block_header) {
    /* Phase 1: count the chain length of each of the 3 blocks via SWI 6. */
    u32 counts[3];
    u32 total = 5;            /* 5 fixed non-sequential entries per column */
    u32 hdr_off = 0xC;

    for (int blk = 0; blk < 3; blk++) {
        u32 tile = LD16(tile_block_header + hdr_off);
        u32 n = 0;
        do {
            n++;
            tile = swi6_decompress_tile(tile, 0xA);
        } while (tile != 0);
        counts[blk] = n;
        total += n;
        hdr_off += 2;
    }

    /* Phase 2: fill the two-column (left/right) tile-ID buffer.
     * right byte-offset tracks the second column; left tracks the first. */
    u32 buf   = A_eDecompBuffer2013A00;
    u32 left  = 0;
    u32 right = total << 1;   /* byte position where right column begins */

    /* Fixed header pair from word_201C4E0 */
    ST16(buf + left,  LD16(A_word_201C4E0));
    left  += 2;
    ST16(buf + right, LD16(A_word_201C4E0 + 2));
    right += 2;

    /* Block 0: sequential tile IDs from VRAM base 0x30B250 */
    u32 base = 0x30B250;
    for (u32 i = counts[0]; i != 0; i--) {
        ST16(buf + left,  base); left  += 2; base++;
        ST16(buf + right, base); right += 2; base++;
    }
    /* Block 0 trailer: two pairs from unk_201C4F0 (offsets 0,2→left; 4,6→right) */
    u32 extra = A_unk_201C4F0;
    ST16(buf + left,  LD16(extra + 0)); left  += 2;
    ST16(buf + right, LD16(extra + 4)); right += 2;
    ST16(buf + left,  LD16(extra + 2)); left  += 2;
    ST16(buf + right, LD16(extra + 6)); right += 2;

    /* Block 1: sequential tile IDs from VRAM base 0x30B260 */
    base = 0x30B260;
    for (u32 i = counts[1]; i != 0; i--) {
        ST16(buf + left,  base); left  += 2; base++;
        ST16(buf + right, base); right += 2; base++;
    }
    /* Block 1 trailer: two pairs from BandedTilemapBufferA */
    extra = A_BandedTilemapBufferA;
    ST16(buf + left,  LD16(extra + 0)); left  += 2;
    ST16(buf + right, LD16(extra + 4)); right += 2;
    ST16(buf + left,  LD16(extra + 2)); left  += 2;
    ST16(buf + right, LD16(extra + 6)); right += 2;

    /* Block 2: sequential tile IDs from VRAM base 0x30B270 (no trailer) */
    base = 0x30B270;
    for (u32 i = counts[2]; i != 0; i--) {
        ST16(buf + left,  base); left  += 2; base++;
        ST16(buf + right, base); right += 2; base++;
    }

    /* Phase 3: blit the assembled tile list as a 32x32 BG block on layer 2. */
    u32 j_size = right >> 2;   /* number of tile entries in the right column */
    u32 j      = 0x19 - j_size;/* columns remaining (25 total minus used) */
    copy_bg_tiles_sub_8132FD0(j, 5, 2, buf, j_size, 2);
}

/* decomposeTileBlock_8132FD0(r5 = tile_block_header) -> preserves r4-r7 */
Next decomposeTileBlock_8132FD0(void) {
    u32 save_r4 = R4, save_r5 = R5, save_r6 = R6, save_r7 = R7;
    decompose_tile_block(R5);
    R4 = save_r4; R5 = save_r5; R6 = save_r6; R7 = save_r7;
    RETURN_TO_CALLER();
}

/* ── gfx_fillAllBandedTilemaps_81330AC ── */
/* register form: calls gfx_fillTilemapConsecutiveBanded_8120C94 outside this file,
 * which has no typed C interface yet */
static void fill_tilemap_banded(u32 dst, u32 rows, u32 bands, u32 src) {
    R0 = dst;
    R1 = rows;
    R2 = bands;
    R3 = src;
    GUEST_CALL(gfx_fillTilemapConsecutiveBanded_8120C94);
}

/* Descriptor for one banded tilemap fill, as laid out at off_81330E8 and friends. */
typedef struct {
    u32 dst;    /* +00: destination tilemap buffer   */
    u32 src;    /* +04: tile data in IWRAM           */
    u8  rows;   /* +08: number of rows to fill       */
    u8  bands;  /* +09: banding parameter            */
} TilemapFillDesc;

#define TILEMAP_FILL_COUNT 7   /* loop runs while index < 0x1C, stepping by 4 */

/* Refill every background tilemap listed in the off_81330CC descriptor table. */
static void fill_all_tilemaps(void) {
    for (u32 i = 0; i < TILEMAP_FILL_COUNT; i++) {
        u32 desc = off_81330CC[i];
        fill_tilemap_banded(
            LD32(desc + 0),          /* -> dst   */
            LD8(desc + 8),           /* -> rows  */
            LD8(desc + 9),           /* -> bands */
            LD32(desc + 4));         /* -> src   */
    }
}

/* gfx_fillAllBandedTilemaps_81330AC() -> r4 r5 r6 r7 preserved; nz c from the loop's final CMP r6, #0x1C */
Next gfx_fillAllBandedTilemaps_81330AC(void) {
    fill_all_tilemaps();
    SET_FLAGS_CMP(0x1C, 0x1C);       /* loop always exits with r6 == 0x1C: equal */
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchUpdateByState_8133200 ── */
/* Jump table off_8133214 contains 5 word-sized handler addresses.
   The byte at [r5+1] is used as a *byte* offset into this table
   (so valid values are 0, 4, 8, 12, 16). */

/* register form: indirect dispatch through the guest jump table at
   A_off_8133214.  The handler address must be read from a guest-memory
   table and invoked via GUEST_CALL_ADDR; r4-r7 are pushed/popped around
   the call by the original, so they are saved and restored here as plain
   u32 locals -- no way to express the bx-with-lr-return pattern in
   ordinary typed C. */
static void dispatch_battle_update(void) {
    /* push {r4-r7, lr} */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    /* ldr r0, off_8133210  (=off_8133214)
       ldrb r1, [r5,#1]
       ldr r0, [r0,r1] */
    u32 state_byte = LD8(R5 + 1);
    R0 = LD32(A_off_8133214 + state_byte);
    R1 = state_byte;

    /* mov lr, pc ; bx r0 */
    GUEST_CALL_ADDR(R0);

    /* pop {r4-r7, pc} */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* battleObject_dispatchUpdateByState_8133200
   Inputs:  r2 r4 r5 r6 r7 r8 r10 lr
   Outputs: nz c v r0 r1 r2 r3 r5 r8 r9 r10 r11 r12 lr   (from handler)
   Preserved: r4 r5 r6 r7 */
Next battleObject_dispatchUpdateByState_8133200(void) {
    dispatch_battle_update();
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectUpdateOrEffect_81333A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_setFieldsFromObj_81340FC_result;
/* register form: generated wrapper: battle_setFieldsFromObj_81340FC has no typed C interface yet */
static inline call_battle_setFieldsFromObj_81340FC_result call_battle_setFieldsFromObj_81340FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_setFieldsFromObj_81340FC);
    return (call_battle_setFieldsFromObj_81340FC_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_menu_drawSubmenuBox_8134490_result;
/* register form: generated wrapper: menu_drawSubmenuBox_8134490 has no typed C interface yet */
static inline call_menu_drawSubmenuBox_8134490_result call_menu_drawSubmenuBox_8134490(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_drawSubmenuBox_8134490);
    return (call_menu_drawSubmenuBox_8134490_result){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battleObject_runActionShieldOrStatusEffect_81345D4_result;
/* register form: generated wrapper: battleObject_runActionShieldOrStatusEffect_81345D4 has no typed C interface yet */
static inline call_battleObject_runActionShieldOrStatusEffect_81345D4_result call_battleObject_runActionShieldOrStatusEffect_81345D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runActionShieldOrStatusEffect_81345D4);
    return (call_battleObject_runActionShieldOrStatusEffect_81345D4_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_spawnFixedArgEffect_wrapper_81345E8_result;
/* register form: generated wrapper: battle_spawnFixedArgEffect_wrapper_81345E8 has no typed C interface yet */
static inline call_battle_spawnFixedArgEffect_wrapper_81345E8_result call_battle_spawnFixedArgEffect_wrapper_81345E8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_spawnFixedArgEffect_wrapper_81345E8);
    return (call_battle_spawnFixedArgEffect_wrapper_81345E8_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battleObject_queueOamPanelGrid_8134610_result;
/* register form: generated wrapper: battleObject_queueOamPanelGrid_8134610 has no typed C interface yet */
static inline call_battleObject_queueOamPanelGrid_8134610_result call_battleObject_queueOamPanelGrid_8134610(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_queueOamPanelGrid_8134610);
    return (call_battleObject_queueOamPanelGrid_8134610_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_81345FC_result;
/* register form: generated wrapper: battleObject_applyShieldStatusEffect_81345FC has no typed C interface yet */
static inline call_sub_81345FC_result call_sub_81345FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_applyShieldStatusEffect_81345FC);
    return (call_sub_81345FC_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Flags are set by the adapter in two steps: SET_FLAGS_CMP(cmp_a, cmp_b) fixes C and V,
 * then SET_FLAGS_NZ(nz_value) fixes N and Z (an NZ-setting op leaves C and V alone). */
typedef struct {
    u32 cmp_a;
    u32 cmp_b;
    u32 nz_value;
} FlagSource;

typedef struct {
    u32 r0;
    u32 r1;
    FlagSource flags;
} DispatchResult;

/* Flags of CMP(value, compared): C and V from the compare, N and Z from value - compared. */
static FlagSource flags_from_cmp(u32 value, u32 compared) {
    FlagSource f;
    f.cmp_a = value;
    f.cmp_b = compared;
    f.nz_value = value - compared;
    return f;
}

/* Operands that reproduce the given N, Z, C, V. Used when the flags were left by a callee. */
static FlagSource flags_from_bits(bool n, bool z, bool c, bool v) {
    FlagSource f;
    if (c && v) {
        f.cmp_a = 0x80000000u; f.cmp_b = 1;              /* C=1 V=1 */
    } else if (c) {
        f.cmp_a = 1; f.cmp_b = 0;                        /* C=1 V=0 */
    } else if (v) {
        f.cmp_a = 0x7FFFFFFFu; f.cmp_b = 0xFFFFFFFFu;    /* C=0 V=1 */
    } else {
        f.cmp_a = 0; f.cmp_b = 1;                        /* C=0 V=0 */
    }
    if (z)
        f.nz_value = 0;
    else if (n)
        f.nz_value = 0x80000000u;
    else
        f.nz_value = 1;
    return f;
}

/* Calls the update handler at a code address read from the table, with r5 = object.
 * Assumes the handler preserves r5, as a callee-saved register. */
/* register form: indirect call through a code address read at run time */
static void call_handler_through_address(u32 handler, u32 object) {
    R5 = object;
    GUEST_CALL_ADDR(handler);
}

static DispatchResult dispatch_object_update_or_effect(u32 object) {
    DispatchResult out;
    u32 handler_index = LD8(object + 2);
    u32 handler = LD32(A_off_81333EC + handler_index);
    u32 kind;
    u32 sub_flag;
    u32 byte3;
    u32 r1_after_update;
    call_battle_updateEStructSprites_80465F8_result update;
    call_sub_81345FC_result sub;
    call_battleObject_queueOamPanelGrid_8134610_result grid;

    call_handler_through_address(handler, object);

    /* Several wrappers return r5 as well, so the object pointer is carried forward. */
    object = call_battle_setFieldsFromObj_81340FC(object).r5;
    object = call_menu_drawSubmenuBox_8134490(object).r5;
    object = call_entity_runAllUpdateHandlers_80465BC().r5;
    update = call_battle_updateEStructSprites_80465F8();
    object = update.r5;
    r1_after_update = update.r1;

    kind = LD8(object + 2);
    if (kind == 0xC) {
        sub_flag = LD8(object + 3);
        if (sub_flag == 0) {
            out.r0 = sub_flag;
            out.r1 = r1_after_update;
            out.flags = flags_from_cmp(sub_flag, 0);
            return out;
        }
        /* Exit ends in a callee: its flags are the ones left at its return. */
        sub = call_sub_81345FC(object);
        out.r0 = sub.r0;
        out.r1 = sub.r1;
        out.flags = flags_from_bits(sub.n, sub.z, sub.c, sub.v);
        return out;
    }

    if (kind == 4) {
        byte3 = LD8(object + 3);
        if (byte3 == 0xC) {
            out.r0 = byte3;
            out.r1 = r1_after_update;
            out.flags = flags_from_cmp(byte3, 0xC);
            return out;
        }
    }

    /* Shield/status effect, fixed-arg effect, then the panel grid. */
    object = call_battleObject_runActionShieldOrStatusEffect_81345D4(object).r5;
    object = call_battle_spawnFixedArgEffect_wrapper_81345E8(object).r5;
    grid = call_battleObject_queueOamPanelGrid_8134610(object);
    out.r0 = grid.r0;
    out.r1 = grid.r1;
    out.flags = flags_from_bits(grid.n, grid.z, grid.c, grid.v);
    return out;
}

Next battle_dispatchObjectUpdateOrEffect_81333A0(void) {
    DispatchResult res = dispatch_object_update_or_effect(R5);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.flags.cmp_a, res.flags.cmp_b);
    SET_FLAGS_NZ(res.flags.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdate_8133400 ── */
/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active_sub_8133400(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();  /* Z clear (return value non-zero) means a fade transition is running */
}

/* register form: calls submenu_clearBgIfClosed_8134594 outside this file, which has no typed C interface yet */
static void call_update_battle_logic(void) {
    GUEST_CALL(submenu_clearBgIfClosed_8134594);
}

/* register form: calls object_resolveTableEntryByIndex_8134538 outside this file, which has no typed C interface yet */
static void call_update_animations(void) {
    GUEST_CALL(object_resolveTableEntryByIndex_8134538);
}

/* register form: calls battleObject_submenuRenderFolderAndChips_81341A0 outside this file, which has no typed C interface yet */
static void call_update_camera(void) {
    GUEST_CALL(battleObject_submenuRenderFolderAndChips_81341A0);
}

/* register form: calls battleObject_alignRowOffsetCheckSN3_81353DC outside this file, which has no typed C interface yet */
static void call_reset_turn_state(void) {
    GUEST_CALL(battleObject_alignRowOffsetCheckSN3_81353DC);
}

/* register form: calls battle_aiRunTurnHandler_81353F0 outside this file, which has no typed C interface yet */
static void call_set_substate(u32 state, u32 param) {
    R0 = state;
    R1 = param;
    GUEST_CALL(battle_aiRunTurnHandler_81353F0);
}

/*
 * Main per-frame update for a battle object.
 * If a screen fade is in progress, force the object's state byte to 4 and
 * its timer byte to 0 so it idles until the fade finishes.  Then advance
 * battle logic, animations, camera, reset the turn, and enter sub-state 5/0
 * followed by 6/1 (the standard "idle / ready" transition pair).
 *
 * The outputs r0-r3, nz, c, v are whatever the final battle_aiRunTurnHandler_81353F0 call leaves
 * in the guest registers (callee pass-through); r4-r7 are preserved.
 */
static void battle_object_update(u32 object_ptr) {
    if (screen_fade_active_sub_8133400()) {
        ST8(object_ptr + 2, 4);  /* state → idle */
        ST8(object_ptr + 3, 0);  /* timer  → clear */
    }

    call_update_battle_logic();
    call_update_animations();
    call_update_camera();
    call_reset_turn_state();
    call_set_substate(5, 0);
    call_set_substate(6, 1);
}

/* battle_objectUpdate_8133400(r4, r5=battle obj ptr, r6, r7, r10, lr) → r0 r1 r2 r3 nz c v */
Next battle_objectUpdate_8133400(void) {
    battle_object_update(R5);
    /* r0-r3, nz, c, v were set by the last GUEST_CALL in call_set_substate; nothing to write */
    RETURN_TO_CALLER();
}

/* ── submenu_handleSelectAFromList_8133434 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_submenu_clearBgIfClosed_8134594_result_submenu_handleSelectAFromList_8133434;
/* register form: generated wrapper: submenu_clearBgIfClosed_8134594 has no typed C interface yet */
static inline call_submenu_clearBgIfClosed_8134594_result_submenu_handleSelectAFromList_8133434 call_submenu_clearBgIfClosed_8134594_submenu_handleSelectAFromList_8133434(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_clearBgIfClosed_8134594);
    return (call_submenu_clearBgIfClosed_8134594_result_submenu_handleSelectAFromList_8133434){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_resolveTableEntryByIndex_8134538_result_submenu_handleSelectAFromList_8133434;
/* register form: generated wrapper: object_resolveTableEntryByIndex_8134538 has no typed C interface yet */
static inline call_object_resolveTableEntryByIndex_8134538_result_submenu_handleSelectAFromList_8133434 call_object_resolveTableEntryByIndex_8134538_submenu_handleSelectAFromList_8133434(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryByIndex_8134538);
    return (call_object_resolveTableEntryByIndex_8134538_result_submenu_handleSelectAFromList_8133434){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battleObject_runBeastStatusEffect_81345B0_result_submenu_handleSelectAFromList_8133434;
/* register form: generated wrapper: battleObject_runBeastStatusEffect_81345B0 has no typed C interface yet */
static inline call_battleObject_runBeastStatusEffect_81345B0_result_submenu_handleSelectAFromList_8133434 call_battleObject_runBeastStatusEffect_81345B0_submenu_handleSelectAFromList_8133434(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runBeastStatusEffect_81345B0);
    return (call_battleObject_runBeastStatusEffect_81345B0_result_submenu_handleSelectAFromList_8133434){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_object_resolveTableEntryWrapper_8134548_result_submenu_handleSelectAFromList_8133434;
/* register form: generated wrapper: object_resolveTableEntryWrapper_8134548 has no typed C interface yet */
static inline call_object_resolveTableEntryWrapper_8134548_result_submenu_handleSelectAFromList_8133434 call_object_resolveTableEntryWrapper_8134548_submenu_handleSelectAFromList_8133434(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryWrapper_8134548);
    return (call_object_resolveTableEntryWrapper_8134548_result_submenu_handleSelectAFromList_8133434){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_submenu_handleSelectAFromList_8133434;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_submenu_handleSelectAFromList_8133434 call_chatbox_mask_eFlags2009F38_submenu_handleSelectAFromList_8133434(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_submenu_handleSelectAFromList_8133434){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; } call_chatbox_GetState_8045F4C_result_submenu_handleSelectAFromList_8133434;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_submenu_handleSelectAFromList_8133434 call_chatbox_GetState_8045F4C_submenu_handleSelectAFromList_8133434(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_submenu_handleSelectAFromList_8133434){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_submenu_handleSelectAFromList_8133434;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_handleSelectAFromList_8133434 call_PlaySoundEffect_submenu_handleSelectAFromList_8133434(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_handleSelectAFromList_8133434){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_submenu_ConfirmExitAndFade_811FB64_result;
/* register form: generated wrapper: submenu_ConfirmExitAndFade_811FB64 has no typed C interface yet */
static inline call_submenu_ConfirmExitAndFade_811FB64_result call_submenu_ConfirmExitAndFade_811FB64(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_ConfirmExitAndFade_811FB64);
    return (call_submenu_ConfirmExitAndFade_811FB64_result){ R2, R4, R5, R6, R7, R10 };
}

/* Handles A on a select-from-list submenu. The list is closed unless chatbox flag 0x80
 * is set. Flag 0x20 gates the confirm path, and the sound/confirm choice depends on
 * chatbox state. Returns the menu pointer as the resolve calls leave it (r5). */
static u32 submenu_handleSelectAFromList(u32 menu) {
    call_object_resolveTableEntryWrapper_8134548_result_submenu_handleSelectAFromList_8133434 resolved;

    menu = call_submenu_clearBgIfClosed_8134594_submenu_handleSelectAFromList_8133434(menu).r5;
    menu = call_object_resolveTableEntryByIndex_8134538_submenu_handleSelectAFromList_8133434(menu).r5;
    menu = call_battleObject_runBeastStatusEffect_81345B0_submenu_handleSelectAFromList_8133434(menu).r5;
    resolved = call_object_resolveTableEntryWrapper_8134548_submenu_handleSelectAFromList_8133434(menu);
    menu = resolved.r5;

    /* Flag 0x80 clear: just close the list. */
    if (call_chatbox_mask_eFlags2009F38_submenu_handleSelectAFromList_8133434(0x80).z) {
        ST8(menu + 2, 4);
        ST8(menu + 3, LD8(menu + 0xD));
        return menu;
    }

    /* Flag 0x20 clear: nothing to do. */
    if (call_chatbox_mask_eFlags2009F38_submenu_handleSelectAFromList_8133434(0x20).z)
        return menu;

    /* Chatbox has a state: play the select sound and close the list. r2 is the value
     * left by the resolve wrapper, which the sound and confirm calls read. */
    if (call_chatbox_GetState_8045F4C_submenu_handleSelectAFromList_8133434().r0 != 0) {
        call_PlaySoundEffect_submenu_handleSelectAFromList_8133434(SOUND_MENU_SELECT, resolved.r2);
        ST8(menu + 2, 4);
        ST8(menu + 3, LD8(menu + 0xD));
        return menu;
    }

    /* Otherwise confirm the exit and fade out. */
    menu = call_submenu_ConfirmExitAndFade_811FB64(8, resolved.r2, menu).r5;
    ST8(menu + 2, 4);
    return menu;
}

/* submenu_handleSelectAFromList_8133434: r5 = menu -> r5 */
Next submenu_handleSelectAFromList_8133434(void) {
    R5 = submenu_handleSelectAFromList(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuDispatchByBeastSpIndex_8133484 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_battleObject_submenuRenderFolderAndChips_81341A0_result_battleObject_submenuDispatchByBeastSpIndex_8133484;
/* register form: generated wrapper: battleObject_submenuRenderFolderAndChips_81341A0 has no typed C interface yet */
static inline call_battleObject_submenuRenderFolderAndChips_81341A0_result_battleObject_submenuDispatchByBeastSpIndex_8133484 call_battleObject_submenuRenderFolderAndChips_81341A0_battleObject_submenuDispatchByBeastSpIndex_8133484(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_submenuRenderFolderAndChips_81341A0);
    return (call_battleObject_submenuRenderFolderAndChips_81341A0_result_battleObject_submenuDispatchByBeastSpIndex_8133484){ R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_submenu_clearBgIfClosed_8134594_result_battleObject_submenuDispatchByBeastSpIndex_8133484;
/* register form: generated wrapper: submenu_clearBgIfClosed_8134594 has no typed C interface yet */
static inline call_submenu_clearBgIfClosed_8134594_result_battleObject_submenuDispatchByBeastSpIndex_8133484 call_submenu_clearBgIfClosed_8134594_battleObject_submenuDispatchByBeastSpIndex_8133484(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_clearBgIfClosed_8134594);
    return (call_submenu_clearBgIfClosed_8134594_result_battleObject_submenuDispatchByBeastSpIndex_8133484){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_resolveTableEntryByIndex_8134538_result_battleObject_submenuDispatchByBeastSpIndex_8133484;
/* register form: generated wrapper: object_resolveTableEntryByIndex_8134538 has no typed C interface yet */
static inline call_object_resolveTableEntryByIndex_8134538_result_battleObject_submenuDispatchByBeastSpIndex_8133484 call_object_resolveTableEntryByIndex_8134538_battleObject_submenuDispatchByBeastSpIndex_8133484(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryByIndex_8134538);
    return (call_object_resolveTableEntryByIndex_8134538_result_battleObject_submenuDispatchByBeastSpIndex_8133484){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5; } call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battleObject_submenuDispatchByBeastSpIndex_8133484;
/* register form: generated wrapper: battleObject_alignRowOffsetCheckSN3_81353DC has no typed C interface yet */
static inline call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battleObject_submenuDispatchByBeastSpIndex_8133484 call_battleObject_alignRowOffsetCheckSN3_81353DC_battleObject_submenuDispatchByBeastSpIndex_8133484(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_alignRowOffsetCheckSN3_81353DC);
    return (call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battleObject_submenuDispatchByBeastSpIndex_8133484){ R4, R5 };
}

typedef struct { u32 r2, r5, r6; } call_battle_aiRunTurnHandler_81353F0_result_battleObject_submenuDispatchByBeastSpIndex_8133484;
/* register form: generated wrapper: battle_aiRunTurnHandler_81353F0 has no typed C interface yet */
static inline call_battle_aiRunTurnHandler_81353F0_result_battleObject_submenuDispatchByBeastSpIndex_8133484 call_battle_aiRunTurnHandler_81353F0_battleObject_submenuDispatchByBeastSpIndex_8133484(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_aiRunTurnHandler_81353F0);
    return (call_battle_aiRunTurnHandler_81353F0_result_battleObject_submenuDispatchByBeastSpIndex_8133484){ R2, R5, R6 };
}

/* Calls a guest handler through its code address (Thumb bit set) with the battle
 * object in r5. The handler may leave a new r5, which the caller needs next, so
 * both r0 and r5 are returned. */
/* register form: the handler is reached only through a code address (mov lr, pc; bx r0),
 * and it can change r5, so the caller must see the r5 it leaves behind. */
typedef struct { u32 r0; u32 r5; } HandlerRegs;

static HandlerRegs call_submenu_handler(u32 handler, u32 battle_object) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
    return (HandlerRegs){ R0, R5 };
}

/* Runs the submenu handler picked by the byte at +3 of the battle object, then
 * refreshes the submenu and runs the AI turn handlers for slots 5 and 6.
 * Returns the battle object in r5 (the original leaves r5 as the last call set it). */
static u32 battleObject_submenuDispatch(u32 battle_object) {
    /* Table of handler code addresses, indexed by the byte at +3 (unscaled byte offset) */
    u32 handler = LD32(A_off_81334B8 + LD8(battle_object + 3));
    HandlerRegs after_handler = call_submenu_handler(handler, battle_object);
    battle_object = after_handler.r5;

    battle_object = call_battleObject_submenuRenderFolderAndChips_81341A0_battleObject_submenuDispatchByBeastSpIndex_8133484(battle_object).r5;
    battle_object = call_submenu_clearBgIfClosed_8134594_battleObject_submenuDispatchByBeastSpIndex_8133484(battle_object).r5;
    battle_object = call_object_resolveTableEntryByIndex_8134538_battleObject_submenuDispatchByBeastSpIndex_8133484(battle_object).r5;
    battle_object = call_battleObject_alignRowOffsetCheckSN3_81353DC_battleObject_submenuDispatchByBeastSpIndex_8133484(battle_object).r5;

    /* AI turn handlers for slot 5 (flag 0) and slot 6 (flag 1) */
    battle_object = call_battle_aiRunTurnHandler_81353F0_battleObject_submenuDispatchByBeastSpIndex_8133484(5, 0, battle_object).r5;
    battle_object = call_battle_aiRunTurnHandler_81353F0_battleObject_submenuDispatchByBeastSpIndex_8133484(6, 1, battle_object).r5;
    return battle_object;
}

/* battleObject_submenuDispatchByBeastSpIndex_8133484: r5 -> r5 */
Next battleObject_submenuDispatchByBeastSpIndex_8133484(void) {
    R5 = battleObject_submenuDispatch(R5);
    RETURN_TO_CALLER();
}

/* ── beastsp_handleInputAndScripts ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_submenu_isOpen_81355D8_result_beastsp_handleInputAndScripts;
/* register form: generated wrapper: submenu_isOpen_81355D8 has no typed C interface yet */
static inline call_submenu_isOpen_81355D8_result_beastsp_handleInputAndScripts call_submenu_isOpen_81355D8_beastsp_handleInputAndScripts(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return (call_submenu_isOpen_81355D8_result_beastsp_handleInputAndScripts){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: submenu_getUnk02 has no typed C interface yet */
static inline u32 call_submenu_getUnk02(void) {
    GUEST_CALL(submenu_getUnk02);
    return R0;
}

typedef struct { u32 flag_bits; bool z, n; } call_chatbox_mask_eFlags2009F38_result_beastsp_handleInputAndScripts;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_beastsp_handleInputAndScripts call_chatbox_mask_eFlags2009F38_beastsp_handleInputAndScripts(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_beastsp_handleInputAndScripts){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 pressed_mask; bool z, n; } call_IsButtonPressed_result_beastsp_handleInputAndScripts;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_beastsp_handleInputAndScripts call_IsButtonPressed_beastsp_handleInputAndScripts(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_beastsp_handleInputAndScripts){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 scratch1, scratch2, scratch3, saved4, saved5, saved6, saved7, saved10; bool c, v; } call_PlaySoundEffect_result_beastsp_handleInputAndScripts;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_beastsp_handleInputAndScripts call_PlaySoundEffect_beastsp_handleInputAndScripts(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_beastsp_handleInputAndScripts){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 scratch0, scratch1, scratch2, scratch3, saved5, saved6, saved7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result call_chatbox_runScript_803FD9C_on_eTextScript2028A20(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 state; } call_chatbox_GetState_8045F4C_result;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result call_chatbox_GetState_8045F4C(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result){ R0 };
}

u32 reset_battle_object_slots(u32 obj);
/* generated wrapper: battleObject_resetSlotFieldsAndFlags_8134FE0 calls its typed function reset_battle_object_slots directly (C values, no guest registers) */
static inline void call_sub_8134FE0(u32 obj) {
    reset_battle_object_slots(obj);
}

/* Highlighted submenu entries */
enum {
    SUBMENU_SELECTION_OK = 0x24,
    SUBMENU_SELECTION_CANCEL = 0x30,
};

/* Chatbox event flag bit: a selection prompt is showing */
#define CHATBOX_FLAG_PROMPT_SHOWING 0x20

/* Chatbox sub-states written by this handler */
enum {
    CHATBOX_SUBSTATE_DONE = 4,
    CHATBOX_SUBSTATE_NEXT_PAGE = 8,
    CHATBOX_SUBSTATE_CANCEL = 0xC,
};

/* Value stored in the next-script descriptor when another page follows */
#define CHATBOX_NEXT_SCRIPT_PAGE_PENDING 0xC

/* Value stored in the current-line byte when the player exits */
#define CHATBOX_LINE_EXIT 0x10

/* Text scripts run by this handler */
enum {
    BEASTSP_SCRIPT_EXIT = 0xB,
    BEASTSP_SCRIPT_NEXT_PAGE = 0x10,
    BEASTSP_SCRIPT_DONE = 0x11,
};

/*
 * Beast SP sub-menu tick handler.
 *
 * Each input frame this dispatches based on whether the sub-menu is open:
 *  - If open: check the current highlight (OK / Cancel / other).
 *  - If closed: either exit on SELECT+B, or advance the chatbox script
 *    when the chatbox is displaying a selection prompt.
 *
 * Returns the chatbox address, which the caller keeps unchanged.
 */
static u32 beastsp_handleInputAndScripts_impl(u32 sound_arg, u32 battle_state, Chatbox *chatbox) {
    u32 chatbox_addr = (u32)(uintptr_t)chatbox;

    /* --- Sub-menu open case: decide via the current highlight value --- */
    call_submenu_isOpen_81355D8_result_beastsp_handleInputAndScripts is_open = call_submenu_isOpen_81355D8_beastsp_handleInputAndScripts();

    if (!is_open.z) {
        u32 selection = call_submenu_getUnk02();

        if (selection == SUBMENU_SELECTION_OK) {
            /* "OK" highlighted: consume the input, do nothing else. */
            return chatbox_addr;
        }
        if (selection == SUBMENU_SELECTION_CANCEL) {
            /* "Cancel" highlighted: mark the state and close. */
            chatbox->SubState = CHATBOX_SUBSTATE_CANCEL;
            return chatbox_addr;
        }
        /* Other value: fall through to the closed-submenu path below. */
    }

    call_chatbox_mask_eFlags2009F38_result_beastsp_handleInputAndScripts flag_check =
        call_chatbox_mask_eFlags2009F38_beastsp_handleInputAndScripts(CHATBOX_FLAG_PROMPT_SHOWING);

    if (!flag_check.z) {
        /* A chatbox prompt is showing: play select sound, then advance or finish the script. */
        (void)call_PlaySoundEffect_beastsp_handleInputAndScripts(SOUND_MENU_SELECT, sound_arg);

        call_chatbox_GetState_8045F4C_result chatbox_state =
            call_chatbox_GetState_8045F4C();

        if (chatbox_state.state != 0) {
            /* Chatbox still has content: push next page. */
            (void)call_sub_8134FE0(chatbox_addr);
            chatbox->NextScriptDesc = CHATBOX_NEXT_SCRIPT_PAGE_PENDING;
            (void)call_chatbox_runScript_803FD9C_on_eTextScript2028A20(BEASTSP_SCRIPT_NEXT_PAGE, battle_state, chatbox_addr);
            chatbox->SubState = CHATBOX_SUBSTATE_NEXT_PAGE;
        } else {
            /* Chatbox exhausted: run the "done" script, reset state. */
            (void)call_chatbox_runScript_803FD9C_on_eTextScript2028A20(BEASTSP_SCRIPT_DONE, battle_state, chatbox_addr);
            chatbox->SubState = CHATBOX_SUBSTATE_DONE;
            chatbox->NextScriptDesc = 0;
        }
    } else {
        /* No prompt showing: check for exit on SELECT or B. */
        call_IsButtonPressed_result_beastsp_handleInputAndScripts button =
            call_IsButtonPressed_beastsp_handleInputAndScripts(JOYPAD_SELECT | JOYPAD_B);

        if (!button.z) {
            /* Button pressed: mark exit, play sound, run exit script. */
            chatbox->CurrLine = CHATBOX_LINE_EXIT;
            (void)call_PlaySoundEffect_beastsp_handleInputAndScripts(SOUND_EXIT_SUBMENU, sound_arg);
            (void)call_chatbox_runScript_803FD9C_on_eTextScript2028A20(BEASTSP_SCRIPT_EXIT, battle_state, chatbox_addr);
        }
    }
    return chatbox_addr;
}

/* beastsp_handleInputAndScripts(r2, r4, r5) -> r5 */
Next beastsp_handleInputAndScripts(void) {
    R5 = beastsp_handleInputAndScripts_impl(R2, R4, G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchModeHandler_8133540 ── */
/* Mode dispatcher for a battle object: the word at [objectPtr + 0x68] selects
 * one of four handlers in the table at off_8133554 (offset 0, 4, 8 or 12).
 * The selected handler runs with r0 = its own address and r1 = the mode index,
 * and whatever registers it leaves behind (r5, r8-r12) are this function's
 * outputs, so the call must happen in register form. */

/* register form: the handler is reached through a computed code address, and
 * the registers the handler leaves behind (r5, r8-r12) are the caller's
 * outputs; they must pass through live, which a typed wrapper cannot do. */
static void call_mode_handler(u32 handler, u32 modeIndex) {
    R0 = handler;   /* the original still holds the handler's address in r0 */
    R1 = modeIndex;
    GUEST_CALL_ADDR(handler);
}

/* Typed body: pick the handler matching the object's current mode and run it. */
static void dispatch_mode_handler(u32 objectPtr) {
    u32 modeIndex = LD32(objectPtr + 0x68);
    u32 handler = off_8133554[modeIndex / sizeof(*off_8133554)];
    call_mode_handler(handler, modeIndex);
}

/* battle_dispatchModeHandler_8133540: dispatch on [r5+0x68]; outputs r5, r8-r12 are whatever the
 * chosen handler leaves in those registers (r0 is a clobber, not a result). */
Next battle_dispatchModeHandler_8133540(void) {
    dispatch_mode_handler(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_handleConfirmOrExitInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_submenu_handleConfirmOrExitInput;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_submenu_handleConfirmOrExitInput call_chatbox_mask_eFlags2009F38_submenu_handleConfirmOrExitInput(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_submenu_handleConfirmOrExitInput){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; bool c, v; } call_menu_adjustCursorOrValue_811F7F8_result_submenu_handleConfirmOrExitInput;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result_submenu_handleConfirmOrExitInput call_menu_adjustCursorOrValue_811F7F8_submenu_handleConfirmOrExitInput(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result_submenu_handleConfirmOrExitInput){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_submenu_handleConfirmOrExitInput;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_submenu_handleConfirmOrExitInput call_IsButtonPressed_submenu_handleConfirmOrExitInput(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_submenu_handleConfirmOrExitInput){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r5, r6, r7, r10; } call_PlaySoundEffect_result_submenu_handleConfirmOrExitInput;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_handleConfirmOrExitInput call_PlaySoundEffect_submenu_handleConfirmOrExitInput(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_handleConfirmOrExitInput){ R2, R3, R5, R6, R7, R10 };
}

typedef struct { bool z, n; } call_submenu_isOpen_81355D8_result_submenu_handleConfirmOrExitInput;
/* register form: generated wrapper: submenu_isOpen_81355D8 has no typed C interface yet */
static inline call_submenu_isOpen_81355D8_result_submenu_handleConfirmOrExitInput call_submenu_isOpen_81355D8_submenu_handleConfirmOrExitInput(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return (call_submenu_isOpen_81355D8_result_submenu_handleConfirmOrExitInput){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_submenu_handleConfirmOrExitInput;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_submenu_handleConfirmOrExitInput call_chatbox_runScript_803FD9C_on_eTextScript2028A20_submenu_handleConfirmOrExitInput(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_submenu_handleConfirmOrExitInput){ R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Handle A/B input on an open submenu.
 *
 *  If chatbox flag 0x80 is active, nothing happens (bne -> return).
 *  Otherwise feed the low-sensitivity held mask to the cursor/value adjuster;
 *  if it signals a pending adjustment (non-zero r0), also return.
 *  A pressed: store 4 at state+0x68 (defer to main loop), return.
 *  B pressed: play exit sound, choose script (0x1B if submenu is open, else 0x0A),
 *  run the chatbox script, clear state+3 (u8) and state+0x68 (u32).
 */
static void submenu_confirm_or_exit(u32 r5, u32 r10_addr) {
    Toolkit *r10 = G(Toolkit, r10_addr);
    /* bne after chatbox_mask: Z clear means flag present -> return */
    if (!call_chatbox_mask_eFlags2009F38_submenu_handleConfirmOrExitInput(0x80).z)
        return;

    /* Read the low-sensitivity held-button mask from the toolkit's joypad struct */
    Joypad *joypad = r10->JoypadPtr;
    u32 held = joypad->LowSensitivityHeld;

    /* Let the menu adjuster process held keys against this submenu */
    call_menu_adjustCursorOrValue_811F7F8_result_submenu_handleConfirmOrExitInput cursor =
        call_menu_adjustCursorOrValue_811F7F8_submenu_handleConfirmOrExitInput(held, 7, 0, 0, r5);
    if (cursor.r0 != 0)
        return;

    /* A pressed? (Z clear means pressed) */
    if (!call_IsButtonPressed_submenu_handleConfirmOrExitInput(JOYPAD_A).z) {
        ST32(r5 + 0x68, 4);
        return;
    }

    /* B pressed?  beq -> Z set means not pressed, return */
    if (call_IsButtonPressed_submenu_handleConfirmOrExitInput(JOYPAD_B).z)
        return;

    /* B held: exit the submenu */
    call_PlaySoundEffect_submenu_handleConfirmOrExitInput(SOUND_EXIT_SUBMENU, cursor.r2);

    /* Pick the closing script: 0x0A if submenu closed, 0x1B if still open */
    u32 script = 0xA;
    if (!call_submenu_isOpen_81355D8_submenu_handleConfirmOrExitInput().z)
        script = 0x1B;

    call_chatbox_runScript_803FD9C_on_eTextScript2028A20_submenu_handleConfirmOrExitInput(script, script, r5);

    /* Clear the "input pending" byte and the deferred-action word */
    ST8(r5 + 3, 0);
    ST32(r5 + 0x68, 0);
}

/* submenu_handleConfirmOrExitInput(r5 = submenu state ptr, r10 = toolkit) */
Next submenu_handleConfirmOrExitInput(void) {
    /* r4 comes back as it was: the original pushes and pops it, and
     * chatbox_runScript_803FD9C_on_eTextScript2028A20 gets the script number in r4 as well as
     * r0 */
    u32 saved_r4 = R4;
    submenu_confirm_or_exit(R5, R10);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_confirmSpawnPanelWrap ── */
/* battle_confirmSpawnPanel: confirms a panel choice for placing a battle object.
 * Defined elsewhere in the port. */
void confirm_spawn_panel(u32 picked_panel, u32 object);

/* battle_confirmSpawnPanelWrap: 081335B8-081335C0 THUMB, bn6f asm36.s:7029
 * Tail call: passes the picked panel and the object to battle_confirmSpawnPanel
 * and returns to the caller. The callee does not change the picked panel, so the
 * picked panel is returned unchanged for the adapter to write back. */
static u32 spawn_panel_and_return(u32 picked_panel, u32 object) {
    confirm_spawn_panel(picked_panel, object);
    return picked_panel;
}

/* battle_confirmSpawnPanelWrap: passes the picked panel and object on, then returns. */
Next battle_confirmSpawnPanelWrap(void) {
    R4 = spawn_panel_and_return(R4, R5);
    RETURN_TO_CALLER();
}

/* ── sub_81335D8 ── */
/* Chatbox event flag bit tested before updating an object (bit of eFlags2009F38). */
static const u32 CHATBOX_EVENT_FLAG = 0x80;
/* Object state set while the chatbox flag is up. */
static const u8 OBJECT_STATE_CHATBOX = 4;

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flag_bits, aux; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_81335D8;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_81335D8 call_chatbox_mask_eFlags2009F38_sub_81335D8(u32 flag_mask) {
    R0 = flag_mask;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_81335D8){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* If the chatbox flag is clear, do nothing. Otherwise set the object's
 * state to the chatbox state and copy its move sub-state into the list index. */
static void update_chatbox_state_fields(BattleObject *obj) {
    if (!call_chatbox_mask_eFlags2009F38_sub_81335D8(CHATBOX_EVENT_FLAG).z)
        return;
    obj->Type = OBJECT_STATE_CHATBOX;
    obj->ListIndex = obj->MoveSubState;
}

/* sub_81335D8(r5 = object) */
Next sub_81335D8(void) {
    update_chatbox_state_fields(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_dispatchState ── */
/* register form: calls a state handler through its code address. r0 = handler,
 * r1 = the state's table offset, as the original sets them before bx r0. */
static u32 call_state_handler_object_dispatchState(u32 handler, u32 stateOffset) {
    R0 = handler;
    R1 = stateOffset;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Looks up this object's state handler in the table (indexed by the object's
 * state offset at +0x68) and runs it with the object in r5. */
static void run_object_state_handler(u32 object) {
    u32 stateOffset = LD32(object + 0x68);
    u32 handler = off_8133600[stateOffset / sizeof(*off_8133600)];
    call_state_handler_object_dispatchState(handler, stateOffset);
}

/* object_dispatchState (0x081335EC): r5 = object. The handler may change the
 * registers it outputs, so the adapter only restores the return address the
 * call overwrote in lr. */
Next object_dispatchState(void) {
    u32 returnAddress = LR;
    run_object_state_handler(R5);
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── chatbox_handleJackInResult ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r10; } call_sub_8133D64_result;
/* register form: generated wrapper: sub_8133D64 has no typed C interface yet */
static inline call_sub_8133D64_result call_sub_8133D64(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8133D64);
    return (call_sub_8133D64_result){ R0, R2, R4, R5, R10 };
}

typedef struct { u32 r5, r10; } call_chatbox_showCantJackInMsg_result;
/* register form: generated wrapper: chatbox_showCantJackInMsg has no typed C interface yet */
static inline call_chatbox_showCantJackInMsg_result call_chatbox_showCantJackInMsg(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_showCantJackInMsg);
    return (call_chatbox_showCantJackInMsg_result){ R5, R10 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_chatbox_handleJackInResult;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_handleJackInResult call_PlaySoundEffect_chatbox_handleJackInResult(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_handleJackInResult){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_chatbox_handleJackInResult;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_chatbox_handleJackInResult call_chatbox_runScript_803FD9C_on_eTextScript2028A20_chatbox_handleJackInResult(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_chatbox_handleJackInResult){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Handles the result of sub_8133D64 (the jack-in check) for the chat box.
 * Takes the chat object pointer (r5) and returns it as the original leaves it.
 *   result 0    : accepted. Play the menu sound, set state 0x0C, run the jack-in script.
 *   result 0x10 : set state 0x08.
 *   other       : show the "can't jack in" message, then set state 0x10.
 * The state word lives at chat + 0x68. */
static u32 handle_jack_in_result(u32 chat) {
    call_sub_8133D64_result check = call_sub_8133D64(chat);
    u32 chat_obj = check.r5;

    if (check.r0 == 0) {
        call_PlaySoundEffect_result_chatbox_handleJackInResult sound = call_PlaySoundEffect_chatbox_handleJackInResult(SOUND_MENU_SELECT, check.r2);
        chat_obj = sound.r5;
        ST32(chat_obj + 0x68, 0x0C);
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_chatbox_handleJackInResult script =
            call_chatbox_runScript_803FD9C_on_eTextScript2028A20_chatbox_handleJackInResult(0x0C, sound.r4, sound.r5);
        return script.r5;
    }

    if (check.r0 == 0x10) {
        ST32(chat_obj + 0x68, 0x08);
        return chat_obj;
    }

    call_chatbox_showCantJackInMsg_result msg =
        call_chatbox_showCantJackInMsg(check.r0, check.r4, check.r5);
    chat_obj = msg.r5;
    ST32(chat_obj + 0x68, 0x10);
    return chat_obj;
}

/* chatbox_handleJackInResult: 08133618-08133648 THUMB, bn6f asm36.s:7209
 * Thin adapter. r10 (toolkit) is untouched on every path, so it is not written. */
Next chatbox_handleJackInResult(void) {
    R5 = handle_jack_in_result(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8133648 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r10; } call_sub_8133D64_result_sub_8133648;
/* register form: generated wrapper: sub_8133D64 has no typed C interface yet */
static inline call_sub_8133D64_result_sub_8133648 call_sub_8133D64_sub_8133648(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8133D64);
    return (call_sub_8133D64_result_sub_8133648){ R0, R2, R4, R5, R10 };
}

typedef struct { u32 r5, r10; } call_chatbox_showCantJackInMsg_result_sub_8133648;
/* register form: generated wrapper: chatbox_showCantJackInMsg has no typed C interface yet */
static inline call_chatbox_showCantJackInMsg_result_sub_8133648 call_chatbox_showCantJackInMsg_sub_8133648(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_showCantJackInMsg);
    return (call_chatbox_showCantJackInMsg_result_sub_8133648){ R5, R10 };
}

typedef struct { u32 r2, r4, r5; } call_sub_8135404_result;
/* register form: generated wrapper: sub_8135404 has no typed C interface yet */
static inline call_sub_8135404_result call_sub_8135404(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8135404);
    return (call_sub_8135404_result){ R2, R4, R5 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_8133648;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8133648 call_PlaySoundEffect_sub_8133648(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8133648){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_8133648;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_8133648 call_chatbox_runScript_803FD9C_on_eTextScript2028A20_sub_8133648(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_8133648){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_8133D64 result (r0): 0 = jack-in allowed, 0x10 = special case, anything else = blocked.
 * Returns the battle object's r5 after the reaction. */
static u32 react_to_jack_in_check(u32 battleObj) {
    call_sub_8133D64_result_sub_8133648 check = call_sub_8133D64_sub_8133648(battleObj);

    if (check.r0 == 0) {
        /* Jack-in allowed: run the hook, play the select sound, start the jack-in script. */
        call_sub_8135404_result hook = call_sub_8135404(check.r5);
        call_PlaySoundEffect_result_sub_8133648 sound = call_PlaySoundEffect_sub_8133648(SOUND_SELECT_82, hook.r2);
        ST32(sound.r5 + 0x68, 0x14);
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_8133648 script =
            call_chatbox_runScript_803FD9C_on_eTextScript2028A20_sub_8133648(0x1A, sound.r4, sound.r5);
        return script.r5;
    }

    if (check.r0 == 0x10) {
        /* Special case: set the state field to 0xC and leave. */
        ST32(check.r5 + 0x68, 0xC);
        return check.r5;
    }

    /* Blocked: show the "can't jack in" message and set the state field to 8. */
    call_chatbox_showCantJackInMsg_result_sub_8133648 msg =
        call_chatbox_showCantJackInMsg_sub_8133648(check.r0, check.r4, check.r5);
    ST32(msg.r5 + 0x68, 8);
    return msg.r5;
}

/* sub_8133648: r5 -> r5 (r4 and r10 are not read; r10 is preserved by the callees). */
Next sub_8133648(void) {
    R5 = react_to_jack_in_check(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_chatboxInputHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_submenu_chatboxInputHandler;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_submenu_chatboxInputHandler call_chatbox_mask_eFlags2009F38_submenu_chatboxInputHandler(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_submenu_chatboxInputHandler){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; bool c, v; } call_menu_adjustCursorOrValue_811F7F8_result_submenu_chatboxInputHandler;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result_submenu_chatboxInputHandler call_menu_adjustCursorOrValue_811F7F8_submenu_chatboxInputHandler(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result_submenu_chatboxInputHandler){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_submenu_chatboxInputHandler;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_submenu_chatboxInputHandler call_IsButtonPressed_submenu_chatboxInputHandler(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_submenu_chatboxInputHandler){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_submenu_chatboxInputHandler;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_chatboxInputHandler call_PlaySoundEffect_submenu_chatboxInputHandler(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_chatboxInputHandler){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_submenu_chatboxInputHandler;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_submenu_chatboxInputHandler call_chatbox_runScript_803FD9C_on_eTextScript2028A20_submenu_chatboxInputHandler(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_submenu_chatboxInputHandler){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 reset_battle_object_slots(u32 obj);
/* generated wrapper: battleObject_resetSlotFieldsAndFlags_8134FE0 calls its typed function reset_battle_object_slots directly (C values, no guest registers) */
static inline void call_battleObject_resetSlotFieldsAndFlags_8134FE0(u32 obj) {
    reset_battle_object_slots(obj);
}

typedef struct { bool z, n; } call_submenu_isOpen_81355D8_result_submenu_chatboxInputHandler;
/* register form: generated wrapper: submenu_isOpen_81355D8 has no typed C interface yet */
static inline call_submenu_isOpen_81355D8_result_submenu_chatboxInputHandler call_submenu_isOpen_81355D8_submenu_chatboxInputHandler(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return (call_submenu_isOpen_81355D8_result_submenu_chatboxInputHandler){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* submenu_chatboxInputHandler(r5 = menu object) -> r5
 * Handles A (confirm) and B (cancel) for the chatbox submenu. Returns the menu
 * object, which the callees may have updated. */
static u32 submenu_chatbox_input(u32 obj) {
    /* Chatbox is busy (flag 0x80 set): do nothing. */
    if (!call_chatbox_mask_eFlags2009F38_submenu_chatboxInputHandler(0x80).z)
        return obj;

    /* Read the held d-pad/buttons and move the cursor. Stop if it reports a change. */
    u32 joy_held = LD16(LD32(A_eToolkit + oToolkit_JoypadPtr) + oJoypad_LowSensitivityHeld);
    call_menu_adjustCursorOrValue_811F7F8_result_submenu_chatboxInputHandler cursor =
        call_menu_adjustCursorOrValue_811F7F8_submenu_chatboxInputHandler(joy_held, 7, 0, 0, obj);
    obj = cursor.r5;
    if (cursor.r0 != 0)
        return obj;

    /* A pressed: store 0 if the state is the 0xFFFF sentinel, otherwise 4. */
    if (!call_IsButtonPressed_submenu_chatboxInputHandler(JOYPAD_A).z) {
        u32 state;
        if (LD32(obj + 0x5C) == 0xFFFF)     /* 0x5C: sentinel check field */
            state = 0;
        else
            state = 4;
        ST32(obj + 0x68, state);
        return obj;
    }

    /* Neither A nor B pressed: nothing to do. */
    if (call_IsButtonPressed_submenu_chatboxInputHandler(JOYPAD_B).z)
        return obj;

    /* B pressed: play the exit sound and close the submenu. */
    call_PlaySoundEffect_result_submenu_chatboxInputHandler sound = call_PlaySoundEffect_submenu_chatboxInputHandler(SOUND_EXIT_SUBMENU, cursor.r2);
    obj = sound.r5;

    if (LD32(obj + 0x5C) == 0xFFFF) {
        /* Sentinel state: show the text for open/closed, then clear the menu state. */
        u32 text = 0x0A;
        if (!call_submenu_isOpen_81355D8_submenu_chatboxInputHandler().z)
            text = 0x1B;
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_submenu_chatboxInputHandler script =
            call_chatbox_runScript_803FD9C_on_eTextScript2028A20_submenu_chatboxInputHandler(text, text, obj);
        obj = script.r5;
        ST8(obj + 3, 0);
        ST32(obj + 0x68, 0);
        return obj;
    }

    /* Normal state: run the exit script, reset the slot, and move to state 8. */
    call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_submenu_chatboxInputHandler exit_script =
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_submenu_chatboxInputHandler(0x0D, sound.r4, obj);
    obj = exit_script.r5;
    call_battleObject_resetSlotFieldsAndFlags_8134FE0(obj);
    ST32(obj + 0x68, 8);
    return obj;
}

/* Thin adapter: r5 in, r5 out. The callees may change r4, but the original
 * preserves it (push/pop), so restore its entry value before returning. */
Next submenu_chatboxInputHandler(void) {
    u32 entry_r4 = R4;
    R5 = submenu_chatbox_input(R5);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── submenu_checkFlagAndAdvanceState_813375C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_submenu_checkFlagAndAdvanceState_813375C;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_submenu_checkFlagAndAdvanceState_813375C call_chatbox_mask_eFlags2009F38_submenu_checkFlagAndAdvanceState_813375C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_submenu_checkFlagAndAdvanceState_813375C){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Sets the state byte if chatbox flag 0x80 is clear. The state is at stateBase + 2,
 * and the value copied to stateBase + 3 comes from stateBase + 0xD. */
static void checkFlagAndAdvanceState(u32 stateBase) {
    call_chatbox_mask_eFlags2009F38_result_submenu_checkFlagAndAdvanceState_813375C flag = call_chatbox_mask_eFlags2009F38_submenu_checkFlagAndAdvanceState_813375C(0x80);

    /* bne: Z clear means the flag is not set, so leave the state alone. */
    if (!flag.z)
        return;

    ST8(stateBase + 2, 4);
    ST8(stateBase + 3, LD8(stateBase + 0xD));
}

/* r5 = state base pointer */
Next submenu_checkFlagAndAdvanceState_813375C(void) {
    checkFlagAndAdvanceState(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastOutMenuStateUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_submenu_isOpen_81355D8_result_battle_beastOutMenuStateUpdate;
/* register form: generated wrapper: submenu_isOpen_81355D8 has no typed C interface yet */
static inline call_submenu_isOpen_81355D8_result_battle_beastOutMenuStateUpdate call_submenu_isOpen_81355D8_battle_beastOutMenuStateUpdate(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return (call_submenu_isOpen_81355D8_result_battle_beastOutMenuStateUpdate){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_beastOutMenuStateUpdate;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_beastOutMenuStateUpdate call_chatbox_runScript_803FD9C_on_eTextScript2028A20_battle_beastOutMenuStateUpdate(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_beastOutMenuStateUpdate){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_submenu_clearBgIfClosed_8134594_result_battle_beastOutMenuStateUpdate;
/* register form: generated wrapper: submenu_clearBgIfClosed_8134594 has no typed C interface yet */
static inline call_submenu_clearBgIfClosed_8134594_result_battle_beastOutMenuStateUpdate call_submenu_clearBgIfClosed_8134594_battle_beastOutMenuStateUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_clearBgIfClosed_8134594);
    return (call_submenu_clearBgIfClosed_8134594_result_battle_beastOutMenuStateUpdate){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_resolveTableEntryByIndex_8134538_result_battle_beastOutMenuStateUpdate;
/* register form: generated wrapper: object_resolveTableEntryByIndex_8134538 has no typed C interface yet */
static inline call_object_resolveTableEntryByIndex_8134538_result_battle_beastOutMenuStateUpdate call_object_resolveTableEntryByIndex_8134538_battle_beastOutMenuStateUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryByIndex_8134538);
    return (call_object_resolveTableEntryByIndex_8134538_result_battle_beastOutMenuStateUpdate){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battleObject_runBeastStatusEffect_81345B0_result_battle_beastOutMenuStateUpdate;
/* register form: generated wrapper: battleObject_runBeastStatusEffect_81345B0 has no typed C interface yet */
static inline call_battleObject_runBeastStatusEffect_81345B0_result_battle_beastOutMenuStateUpdate call_battleObject_runBeastStatusEffect_81345B0_battle_beastOutMenuStateUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runBeastStatusEffect_81345B0);
    return (call_battleObject_runBeastStatusEffect_81345B0_result_battle_beastOutMenuStateUpdate){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_object_resolveTableEntryWrapper_8134548_result_battle_beastOutMenuStateUpdate;
/* register form: generated wrapper: object_resolveTableEntryWrapper_8134548 has no typed C interface yet */
static inline call_object_resolveTableEntryWrapper_8134548_result_battle_beastOutMenuStateUpdate call_object_resolveTableEntryWrapper_8134548_battle_beastOutMenuStateUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryWrapper_8134548);
    return (call_object_resolveTableEntryWrapper_8134548_result_battle_beastOutMenuStateUpdate){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_beastOutMenuStateUpdate: 08133788-081337C4 THUMB, bn6f asm36.s:7312.
 * Runs the beast-out menu: shows the prompt script when the menu is open,
 * otherwise copies the stored beast-out value, then refreshes the battle
 * objects in order. r5 is the beast-out state block. */

#define BEAST_OUT_MENU_FLAG      0x80  /* chatbox mask bit that gates the menu */
#define BEAST_OUT_SCRIPT_ID      0x17  /* text script shown when the menu is open */
#define BEAST_OUT_PROMPT_STATE   0x10  /* state byte at +1 while the menu is open */
#define BEAST_OUT_DONE_STATE     4     /* state byte at +2 while the menu is closed */

/* Field offsets within the state block at r5 (names not yet known). */
#define BEAST_OUT_STATE_1  1
#define BEAST_OUT_STATE_2  2
#define BEAST_OUT_STATE_3  3
#define BEAST_OUT_STORED   0xD

static void beast_out_menu_update(u32 r4, u32 r5) {
    if (call_chatbox_mask_eFlags2009F38(BEAST_OUT_MENU_FLAG).z) {
        if (call_submenu_isOpen_81355D8_battle_beastOutMenuStateUpdate().z) {
            /* Menu closed: mark it done and copy the stored value across. */
            ST8(r5 + BEAST_OUT_STATE_2, BEAST_OUT_DONE_STATE);
            ST8(r5 + BEAST_OUT_STATE_3, LD8(r5 + BEAST_OUT_STORED));
        } else {
            /* Menu open: set the prompt state and run its script. */
            ST8(r5 + BEAST_OUT_STATE_1, BEAST_OUT_PROMPT_STATE);
            ST8(r5 + BEAST_OUT_STATE_2, 0);
            r5 = call_chatbox_runScript_803FD9C_on_eTextScript2028A20_battle_beastOutMenuStateUpdate(
                     BEAST_OUT_SCRIPT_ID, r4, r5).r5;
        }
    }

    /* Refresh the battle objects in order; each returns the (possibly updated) r5. */
    r5 = call_submenu_clearBgIfClosed_8134594_battle_beastOutMenuStateUpdate(r5).r5;
    r5 = call_object_resolveTableEntryByIndex_8134538_battle_beastOutMenuStateUpdate(r5).r5;
    r5 = call_battleObject_runBeastStatusEffect_81345B0_battle_beastOutMenuStateUpdate(r5).r5;
    call_object_resolveTableEntryWrapper_8134548_battle_beastOutMenuStateUpdate(r5);
}

Next battle_beastOutMenuStateUpdate(void) {
    beast_out_menu_update(R4, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchSubmenuFolderEditState_81337C4 ── */
/* Folder-edit menu state dispatcher (0x081337C4).
 *
 * The original is a trampoline: it reads the current menu state from byte
 * [r5+3], picks one of four handler entry points from a jump table at
 * off_81337D8, and tail-calls it ("mov lr,pc; bx r0" followed by "pop {pc}",
 * so the handler ultimately returns straight to this function's caller).
 * Everything except r0/r1 (and the flags) flows through to the handler
 * untouched; the handler's final r5/r8-r12 are this function's results.
 */

/* register form: indirect call through a jump table address (the original's
 * "mov lr,pc; bx r0"); the handler must run with SP four bytes below the
 * entry SP and the caller's return address stored there, exactly as the
 * original's "push {lr}" leaves it, since the handler runs in that window. */
static u32 call_state_step(u32 target, u32 step, u32 return_addr) {
    SP -= 4;
    ST32(SP, return_addr);      /* the original's push {lr} */
    R0 = target;                /* the handler sees the table word in r0 ... */
    R1 = step;                  /* ... and the state byte in r1 */
    GUEST_CALL_ADDR(target);
    SP += 4;                    /* the original's pop {pc} discards the slot */
    return R0;
}

/* Pick the handler for the current folder-edit state and call it. */
static u32 folder_edit_dispatch(u32 state_ptr, u32 return_addr) {
    u32 step = LD8(state_ptr + 3);            /* current menu state */
    u32 target = off_81337D8[step / sizeof(*off_81337D8)];  /* Thumb entry point (+1) */
    return call_state_step(target, step, return_addr);
}

/* battleObject_dispatchSubmenuFolderEditState_81337C4(r2 r4 r5 r6 r7 r8 r10 lr) -> r5 r8 r9 r10 r11 r12 (flags clobbered) */
Next battleObject_dispatchSubmenuFolderEditState_81337C4(void) {
    R0 = folder_edit_dispatch(R5, LR);
    RETURN_TO_CALLER();
}

/* ── battleObject_runSubmenuInputHandler_81337E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_submenu_isOpen_81355D8_result;
/* register form: generated wrapper: submenu_isOpen_81355D8 has no typed C interface yet */
static inline call_submenu_isOpen_81355D8_result call_submenu_isOpen_81355D8(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return (call_submenu_isOpen_81355D8_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_IsButtonPressed_result_sub_81337E8;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_sub_81337E8 call_IsButtonPressed_sub_81337E8(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_sub_81337E8){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_81337E8;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_81337E8 call_chatbox_runScript_803FD9C_on_eTextScript2028A20_sub_81337E8(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_81337E8){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_81337E8;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_81337E8 call_PlaySoundEffect_sub_81337E8(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_81337E8){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r5, r10; bool z, n; } call_sub_8133BB4_result;
/* register form: generated wrapper: battleObject_submenuHandleBPress_8133BB4 has no typed C interface yet */
static inline call_sub_8133BB4_result call_sub_8133BB4(u32 r2, u32 r4, u32 r5) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_submenuHandleBPress_8133BB4);
    return (call_sub_8133BB4_result){ R2, R5, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; bool z, n; } call_sub_8133C0C_result;
/* register form: generated wrapper: battleObject_submenuHandleExitStartOrB_8133C0C has no typed C interface yet */
static inline call_sub_8133C0C_result call_sub_8133C0C(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battleObject_submenuHandleExitStartOrB_8133C0C);
    return (call_sub_8133C0C_result){ R2, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r5, r10; bool z, n; } call_sub_8134A3C_result;
/* register form: generated wrapper: folderEdit_AConfirmPress_8134A3C has no typed C interface yet */
static inline call_sub_8134A3C_result call_sub_8134A3C(u32 r5) {
    R5 = r5;
    GUEST_CALL(folderEdit_AConfirmPress_8134A3C);
    return (call_sub_8134A3C_result){ R2, R5, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r10; bool z, n; } call_chatbox_selectPress_8133C58_result;
/* register form: generated wrapper: chatbox_selectPress_8133C58 has no typed C interface yet */
static inline call_chatbox_selectPress_8133C58_result call_chatbox_selectPress_8133C58(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(chatbox_selectPress_8133C58);
    return (call_chatbox_selectPress_8133C58_result){ R5, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; } call_sub_811F7F8_result;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_sub_811F7F8_result call_sub_811F7F8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_sub_811F7F8_result){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12 };
}

typedef struct { u32 r5, r10; bool z, n; } call_checkLeftRightInputForFolderEdit_8133E3C_result;
/* register form: generated wrapper: checkLeftRightInputForFolderEdit_8133E3C has no typed C interface yet */
static inline call_checkLeftRightInputForFolderEdit_8133E3C_result call_checkLeftRightInputForFolderEdit_8133E3C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(checkLeftRightInputForFolderEdit_8133E3C);
    return (call_checkLeftRightInputForFolderEdit_8133E3C_result){ R5, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void save_state_and_set_state8(u32 obj);
/* generated wrapper: object_saveStateAndSetState8_8133E7C calls its typed function save_state_and_set_state8 directly (C values, no guest registers) */
static inline void call_object_saveStateAndSetState8_8133E7C(u32 obj) {
    save_state_and_set_state8(obj);
}

typedef struct { u32 r5, r7; } call_entity_setLookupEntryStateFromFlag_8117D10_result;
/* register form: generated wrapper: entity_setLookupEntryStateFromFlag_8117D10 has no typed C interface yet */
static inline call_entity_setLookupEntryStateFromFlag_8117D10_result call_entity_setLookupEntryStateFromFlag_8117D10(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(entity_setLookupEntryStateFromFlag_8117D10);
    return (call_entity_setLookupEntryStateFromFlag_8117D10_result){ R5, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_81341A0_result;
/* register form: generated wrapper: battleObject_submenuRenderFolderAndChips_81341A0 has no typed C interface yet */
static inline call_sub_81341A0_result call_sub_81341A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_submenuRenderFolderAndChips_81341A0);
    return (call_sub_81341A0_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_submenu_clearBgIfClosed_8134594_result;
/* register form: generated wrapper: submenu_clearBgIfClosed_8134594 has no typed C interface yet */
static inline call_submenu_clearBgIfClosed_8134594_result call_submenu_clearBgIfClosed_8134594(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_clearBgIfClosed_8134594);
    return (call_submenu_clearBgIfClosed_8134594_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_8134538_result;
/* register form: generated wrapper: object_resolveTableEntryByIndex_8134538 has no typed C interface yet */
static inline call_sub_8134538_result call_sub_8134538(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryByIndex_8134538);
    return (call_sub_8134538_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_81353DC_result;
/* register form: generated wrapper: battleObject_alignRowOffsetCheckSN3_81353DC has no typed C interface yet */
static inline call_sub_81353DC_result call_sub_81353DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_alignRowOffsetCheckSN3_81353DC);
    return (call_sub_81353DC_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_sub_81353F0_result;
/* register form: generated wrapper: battle_aiRunTurnHandler_81353F0 has no typed C interface yet */
static inline call_sub_81353F0_result call_sub_81353F0(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_aiRunTurnHandler_81353F0);
    return (call_sub_81353F0_result){ R2, R4, R5, R6, R7 };
}

/* Per-frame update of the submenu scene object.
 * r5 is the object address (state bytes at +1/+2), toolkit the Toolkit whose
 * JoypadPtr feeds the held-button probe; r8/r9/r12 are threaded through because
 * the button-probe helper leaves new values in them on the select path. */
typedef struct { u32 r5, r8, r9, r12; } submenu_tick_result;

/* Common tail: refresh the submenu layout and the two windowed button groups. */
static u32 submenu_refresh_tail(u32 r5) {
    r5 = call_sub_81341A0(r5).r5;
    r5 = call_submenu_clearBgIfClosed_8134594(r5).r5;
    r5 = call_sub_8134538(r5).r5;
    r5 = call_sub_81353DC(r5).r5;
    r5 = call_sub_81353F0(5, 0, r5).r5;
    return call_sub_81353F0(6, 1, r5).r5;
}

/* Select-button handling: confirm the current entry, then probe the folder-edit
 * arrows and, if accepted, persist the object state and update the target entity. */
static submenu_tick_result submenu_select_flow(u32 r2, u32 r5, u32 toolkit_addr,
                                               u32 r8, u32 r9, u32 r12) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    submenu_tick_result res = { r5, r8, r9, r12 };

    call_chatbox_selectPress_8133C58_result s = call_chatbox_selectPress_8133C58(r2, r5);
    r5 = s.r5;
    res.r5 = r5;
    if (!s.z) {
        res.r5 = submenu_refresh_tail(r5);
        return res;
    }

    /* Ask the generic button-handler whether a Start/A/B button is held. */
    Joypad *joypad = toolkit->JoypadPtr;
    u32 held = joypad->LowSensitivityHeld;
    call_sub_811F7F8_result f = call_sub_811F7F8(held, 7, 0, 0, r5);
    r5 = f.r5;
    res.r8 = f.r8;
    res.r9 = f.r9;
    res.r12 = f.r12;
    res.r5 = r5;
    if (f.r0 != 0) {
        res.r5 = submenu_refresh_tail(r5);
        return res;
    }

    /* No button held: while the submenu is still open, watch the arrows. */
    if (!call_submenu_isOpen_81355D8().z) {
        res.r5 = submenu_refresh_tail(r5);
        return res;
    }
    call_checkLeftRightInputForFolderEdit_8133E3C_result lr =
        call_checkLeftRightInputForFolderEdit_8133E3C(3, r5);
    r5 = lr.r5;
    if (lr.z) {
        /* An arrow was pressed: commit the selection. */
        call_object_saveStateAndSetState8_8133E7C(r5);
        r5 = call_entity_setLookupEntryStateFromFlag_8117D10(1, 3).r5;
    }
    res.r5 = submenu_refresh_tail(r5);
    return res;
}

static submenu_tick_result submenu_tick(u32 r2, u32 r4, u32 r5,
                                        u32 r8, u32 r9, u32 r12, u32 toolkit) {
    submenu_tick_result res = { r5, r8, r9, r12 };

    if (call_submenu_isOpen_81355D8().z) {
        /* Submenu open: advance the flow handlers; each must say "continue" (Z). */
        call_sub_8133BB4_result b = call_sub_8133BB4(r2, r4, r5);
        r2 = b.r2;
        r5 = b.r5;
        if (b.z) {
            call_sub_8133C0C_result c = call_sub_8133C0C(r2, r5);
            r2 = c.r2;
            r4 = c.r4;
            r5 = c.r5;
            if (c.z) {
                call_sub_8134A3C_result a = call_sub_8134A3C(r5);
                r2 = a.r2;
                r5 = a.r5;
                if (a.z)
                    return submenu_select_flow(r2, r5, toolkit, r8, r9, r12);
            }
        }
    } else if (LD8(A_sSubmenu + 0x02) != 0x24
            && (LD8(A_sSubmenu + 0x1B) & 0x40) == 0) {
        /* Submenu closed: Start/A/B opens the close-out dialog. */
        r2 = 0x40;
        if (call_IsButtonPressed_sub_81337E8(JOYPAD_START | JOYPAD_B | JOYPAD_A).z)
            return submenu_select_flow(r2, r5, toolkit, r8, r9, r12);
        ST8(r5 + 1, 0x10);
        ST8(r5 + 2, 0);
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_81337E8 scr =
            call_chatbox_runScript_803FD9C_on_eTextScript2028A20_sub_81337E8(0x17, r4, r5);
        r2 = scr.r2;
        r5 = scr.r5;
        r5 = call_PlaySoundEffect_sub_81337E8(SOUND_UNSELECT_7B, r2).r5;
    }

    res.r5 = submenu_refresh_tail(r5);
    return res;
}

/* battleObject_runSubmenuInputHandler_81337E8(r2 r4 r5 r10) -> r5 r8 r9 r10 r12 */
Next battleObject_runSubmenuInputHandler_81337E8(void) {
    submenu_tick_result r = submenu_tick(R2, R4, R5, R8, R9, R12, R10);
    R5 = r.r5;
    R8 = r.r8;
    R9 = r.r9;
    R12 = r.r12;
    RETURN_TO_CALLER();
}

/* ── folderEdit_step_813388C ── */
/* register form: calls battleObject_submenuHandleBPress_8133BB4 outside this file, which has no typed C interface yet */
static bool guard_8133BB4_passed(void) {
    GUEST_CALL(battleObject_submenuHandleBPress_8133BB4);
    return ZERO_FLAG();          /* Z set: returned 0, continue past guard */
}

/* register form: calls battleObject_submenuHandleExitStartOrB_8133C0C outside this file, which has no typed C interface yet */
static bool guard_8133C0C_passed(void) {
    GUEST_CALL(battleObject_submenuHandleExitStartOrB_8133C0C);
    return ZERO_FLAG();
}

/* register form: calls folderEdit_AConfirmPress_8134A3C outside this file, which has no typed C interface yet */
static bool guard_8134A3C_passed(void) {
    GUEST_CALL(folderEdit_AConfirmPress_8134A3C);
    return ZERO_FLAG();
}

/* register form: calls menu_adjustCursorOrValue_811F7F8 outside this file, which has no typed C interface yet */
static bool folder_edit_gesture_matched(u32 joypad_low) {
    R0 = joypad_low;
    R1 = 7;
    R2 = 0;
    R3 = 0xA;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return R0 != 0;              /* original: tst r0,r0; bne post -> matched when R0!=0 */
}

/* register form: calls checkLeftRightInputForFolderEdit_8133E3C outside this file, which has no typed C interface yet */
static bool left_right_for_folder_edit_handled(int arg) {
    R0 = (u32)arg;
    GUEST_CALL(checkLeftRightInputForFolderEdit_8133E3C);
    return !ZERO_FLAG();         /* original: bne post -> handled (skip save) when returned nonzero */
}

/* register form: calls object_saveStateAndSetState8_8133E7C outside this file, which has no typed C interface yet */
static void save_state_and_set_state_8(void) {
    GUEST_CALL(object_saveStateAndSetState8_8133E7C);
}

/* register form: calls battleObject_drawFolderEditScreenGfx_8134310 outside this file, which has no typed C interface yet */
static void post_step_8134310(void) { GUEST_CALL(battleObject_drawFolderEditScreenGfx_8134310); }

/* register form: calls battleObject_runBeastStatusEffect_81345B0 outside this file, which has no typed C interface yet */
static void post_step_81345B0(void) { GUEST_CALL(battleObject_runBeastStatusEffect_81345B0); }

/* register form: calls object_resolveTableEntryWrapper_8134548 outside this file, which has no typed C interface yet */
static void post_step_8134548(void) { GUEST_CALL(object_resolveTableEntryWrapper_8134548); }

/* One frame of the folder-edit object step.
 *
 * folder_obj's +0x28 word is the input-locked flag; toolkit's joypad pointer
 * gives the held buttons. All three outer guards must return 0 to proceed;
 * if any returns nonzero we skip straight to the post-step helpers. With the
 * guards passed: when the object is input-locked, the low-sensitivity held
 * buttons are checked for the folder-edit gesture (menu_adjustCursorOrValue_811F7F8 with id 7,
 * arg2=0, arg3=0xA); a match skips the rest of the body. Otherwise the L/R
 * folder-edit handler runs with argument 3; if it returns nonzero we skip
 * saving, else we save state and switch into state 8. The post-step helpers
 * run unconditionally on every path. */
static void folder_edit_step(u32 folder_obj, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    if (guard_8133BB4_passed()
        && guard_8133C0C_passed()
        && guard_8134A3C_passed()) {
        u16 locked = LD16(folder_obj + 0x28);
        if (locked) {
            Joypad *joypad_ptr = toolkit->JoypadPtr;
            u16 joypad_low = joypad_ptr->LowSensitivityHeld;
            if (folder_edit_gesture_matched(joypad_low))
                goto post;
        }
        if (left_right_for_folder_edit_handled(3))
            goto post;
        save_state_and_set_state_8();
    }
post:
    post_step_8134310();
    post_step_81345B0();
    post_step_8134548();
}

/* folderEdit_step_813388C(r2 r3 r4 r5 r6 r7 r8 r10 lr) -> nz c v r0..r10 r12 lr */
Next folderEdit_step_813388C(void) {
    folder_edit_step(R5, R10);
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuFolderEditTick_81338D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_entity_setLookupEntryStateFromFlag_8117D10_result_battleObject_submenuFolderEditTick_81338D4;
/* register form: generated wrapper: entity_setLookupEntryStateFromFlag_8117D10 has no typed C interface yet */
static inline call_entity_setLookupEntryStateFromFlag_8117D10_result_battleObject_submenuFolderEditTick_81338D4 call_entity_setLookupEntryStateFromFlag_8117D10_battleObject_submenuFolderEditTick_81338D4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(entity_setLookupEntryStateFromFlag_8117D10);
    return (call_entity_setLookupEntryStateFromFlag_8117D10_result_battleObject_submenuFolderEditTick_81338D4){ R7 };
}

typedef struct { u32 r5; } call_sub_8133E88_result;
/* register form: generated wrapper: bg_redrawScrollingLayers_8133E88 has no typed C interface yet */
static inline call_sub_8133E88_result call_sub_8133E88(u32 r5) {
    R5 = r5;
    GUEST_CALL(bg_redrawScrollingLayers_8133E88);
    return (call_sub_8133E88_result){ R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_submenu_clearBgIfClosed_8134594_result_battleObject_submenuFolderEditTick_81338D4;
/* register form: generated wrapper: submenu_clearBgIfClosed_8134594 has no typed C interface yet */
static inline call_submenu_clearBgIfClosed_8134594_result_battleObject_submenuFolderEditTick_81338D4 call_submenu_clearBgIfClosed_8134594_battleObject_submenuFolderEditTick_81338D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_clearBgIfClosed_8134594);
    return (call_submenu_clearBgIfClosed_8134594_result_battleObject_submenuFolderEditTick_81338D4){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battleObject_runBeastStatusEffect_81345B0_result;
/* register form: generated wrapper: battleObject_runBeastStatusEffect_81345B0 has no typed C interface yet */
static inline call_battleObject_runBeastStatusEffect_81345B0_result call_battleObject_runBeastStatusEffect_81345B0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runBeastStatusEffect_81345B0);
    return (call_battleObject_runBeastStatusEffect_81345B0_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_resolveTableEntryByIndex_8134538_result;
/* register form: generated wrapper: object_resolveTableEntryByIndex_8134538 has no typed C interface yet */
static inline call_object_resolveTableEntryByIndex_8134538_result call_object_resolveTableEntryByIndex_8134538(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryByIndex_8134538);
    return (call_object_resolveTableEntryByIndex_8134538_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_resolveTableEntryWrapper_8134548_result;
/* register form: generated wrapper: object_resolveTableEntryWrapper_8134548 has no typed C interface yet */
static inline call_object_resolveTableEntryWrapper_8134548_result call_object_resolveTableEntryWrapper_8134548(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryWrapper_8134548);
    return (call_object_resolveTableEntryWrapper_8134548_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5; } call_battleObject_submenuRenderFolderAndChips_81341A0_result;
/* register form: generated wrapper: battleObject_submenuRenderFolderAndChips_81341A0 has no typed C interface yet */
static inline call_battleObject_submenuRenderFolderAndChips_81341A0_result call_battleObject_submenuRenderFolderAndChips_81341A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_submenuRenderFolderAndChips_81341A0);
    return (call_battleObject_submenuRenderFolderAndChips_81341A0_result){ R5 };
}

typedef struct { u32 r5; } call_battleObject_drawFolderEditScreenGfx_8134310_result;
/* register form: generated wrapper: battleObject_drawFolderEditScreenGfx_8134310 has no typed C interface yet */
static inline call_battleObject_drawFolderEditScreenGfx_8134310_result call_battleObject_drawFolderEditScreenGfx_8134310(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_drawFolderEditScreenGfx_8134310);
    return (call_battleObject_drawFolderEditScreenGfx_8134310_result){ R5 };
}

typedef struct { u32 r4, r5; } call_battleObject_alignRowOffsetCheckSN3_81353DC_result;
/* register form: generated wrapper: battleObject_alignRowOffsetCheckSN3_81353DC has no typed C interface yet */
static inline call_battleObject_alignRowOffsetCheckSN3_81353DC_result call_battleObject_alignRowOffsetCheckSN3_81353DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_alignRowOffsetCheckSN3_81353DC);
    return (call_battleObject_alignRowOffsetCheckSN3_81353DC_result){ R4, R5 };
}

typedef struct { u32 r2, r5, r6; } call_battle_aiRunTurnHandler_81353F0_result;
/* register form: generated wrapper: battle_aiRunTurnHandler_81353F0 has no typed C interface yet */
static inline call_battle_aiRunTurnHandler_81353F0_result call_battle_aiRunTurnHandler_81353F0(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_aiRunTurnHandler_81353F0);
    return (call_battle_aiRunTurnHandler_81353F0_result){ R2, R5, R6 };
}

/* Per-frame tick of the folder-edit submenu object (r5 = battle object).
 *
 * The slide value at +0x18 is copied to +0x1A, then moved by 2 each frame:
 * opening slides up toward 0x1E (clamped there, state byte +0xD set to 4),
 * closing (state byte already 4) slides down toward 0. Sliding past the
 * bottom notifies the lookup-entry machinery (state 3) and resets both the
 * slide value and the state byte to 0. Afterwards the regular submenu update
 * pipeline runs and the AI turn handler is poked with (5,0) then (6,1).
 *
 * Returns the entry r5 unchanged: the original moves the object pointer from
 * r5 into r7 for the state machine, passes r5 down through the pipeline
 * (each callee may update it), and finally pops r4-r7, restoring the
 * caller's r5. */
static u32 submenuFolderEditTick(u32 obj) {
    u32 callerR5 = obj;

    /* remember this frame's slide value */
    ST16(obj + 0x1A, LD16(obj + 0x18));

    if (LD8(obj + 0xD) == 4) {
        /* closing: slide down by 2 */
        s32 slide = LDS16(obj + 0x18) - 2;
        ST16(obj + 0x18, slide);
        if (slide < 0) {
            /* slid past the bottom: tell the lookup table, then reset */
            call_entity_setLookupEntryStateFromFlag_8117D10_battleObject_submenuFolderEditTick_81338D4(0, 3);
            ST16(obj + 0x18, 0);
            ST8(obj + 3, 0);
        }
    } else {
        /* opening: slide up by 2, clamped at 0x1E */
        s32 slide = LDS16(obj + 0x18) + 2;
        ST16(obj + 0x18, slide);
        if (slide > 0x1E) {
            ST16(obj + 0x18, 0x1E);
            ST8(obj + 3, 4);
        }
    }

    /* submenu update pipeline; each callee takes r5 and may update it */
    obj = call_sub_8133E88(obj).r5;
    obj = call_submenu_clearBgIfClosed_8134594_battleObject_submenuFolderEditTick_81338D4(obj).r5;
    obj = call_battleObject_runBeastStatusEffect_81345B0(obj).r5;
    obj = call_object_resolveTableEntryByIndex_8134538(obj).r5;
    obj = call_object_resolveTableEntryWrapper_8134548(obj).r5;
    obj = call_battleObject_submenuRenderFolderAndChips_81341A0(obj).r5;
    obj = call_battleObject_drawFolderEditScreenGfx_8134310(obj).r5;
    obj = call_battleObject_alignRowOffsetCheckSN3_81353DC(obj).r5;
    call_battle_aiRunTurnHandler_81353F0(5, 0, obj);
    call_battle_aiRunTurnHandler_81353F0(6, 1, obj);

    /* pop {r4-r7} restores the caller's r5 */
    return callerR5;
}

Next battleObject_submenuFolderEditTick_81338D4(void) {
    R5 = submenuFolderEditTick(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuLoopStep_8133944 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r10; bool z, n; } call_battleObject_submenuHandleExitStartOrB_8133C0C_result;
/* register form: generated wrapper: battleObject_submenuHandleExitStartOrB_8133C0C has no typed C interface yet */
static inline call_battleObject_submenuHandleExitStartOrB_8133C0C_result call_battleObject_submenuHandleExitStartOrB_8133C0C(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battleObject_submenuHandleExitStartOrB_8133C0C);
    return (call_battleObject_submenuHandleExitStartOrB_8133C0C_result){ R2, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_battleObject_selectAIDataHandler_81347A4_result;
/* register form: generated wrapper: battleObject_selectAIDataHandler_81347A4 has no typed C interface yet */
static inline call_battleObject_selectAIDataHandler_81347A4_result call_battleObject_selectAIDataHandler_81347A4(u32 r2, u32 r5, u32 r8) {
    R2 = r2;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(battleObject_selectAIDataHandler_81347A4);
    return (call_battleObject_selectAIDataHandler_81347A4_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result call_menu_moveCursorUpDown_811FA22(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result){ R0, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r5; } call_copyBackgroundTiles_sub_813471C_result;
/* register form: generated wrapper: copyBackgroundTiles_sub_813471C has no typed C interface yet */
static inline call_copyBackgroundTiles_sub_813471C_result call_copyBackgroundTiles_sub_813471C(u32 r5) {
    R5 = r5;
    GUEST_CALL(copyBackgroundTiles_sub_813471C);
    return (call_copyBackgroundTiles_sub_813471C_result){ R5 };
}

typedef struct { u32 r5; } call_battleObject_submenuRenderAngerGauge_8134740_result;
/* register form: generated wrapper: battleObject_submenuRenderAngerGauge_8134740 has no typed C interface yet */
static inline call_battleObject_submenuRenderAngerGauge_8134740_result call_battleObject_submenuRenderAngerGauge_8134740(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_submenuRenderAngerGauge_8134740);
    return (call_battleObject_submenuRenderAngerGauge_8134740_result){ R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_submenu_clearBgIfClosed_8134594_result_battleObject_submenuLoopStep_8133944;
/* register form: generated wrapper: submenu_clearBgIfClosed_8134594 has no typed C interface yet */
static inline call_submenu_clearBgIfClosed_8134594_result_battleObject_submenuLoopStep_8133944 call_submenu_clearBgIfClosed_8134594_battleObject_submenuLoopStep_8133944(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_clearBgIfClosed_8134594);
    return (call_submenu_clearBgIfClosed_8134594_result_battleObject_submenuLoopStep_8133944){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battleObject_runBeastStatusEffect_81345B0_result_battleObject_submenuLoopStep_8133944;
/* register form: generated wrapper: battleObject_runBeastStatusEffect_81345B0 has no typed C interface yet */
static inline call_battleObject_runBeastStatusEffect_81345B0_result_battleObject_submenuLoopStep_8133944 call_battleObject_runBeastStatusEffect_81345B0_battleObject_submenuLoopStep_8133944(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runBeastStatusEffect_81345B0);
    return (call_battleObject_runBeastStatusEffect_81345B0_result_battleObject_submenuLoopStep_8133944){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_resolveTableEntryByIndex_8134538_result_battleObject_submenuLoopStep_8133944;
/* register form: generated wrapper: object_resolveTableEntryByIndex_8134538 has no typed C interface yet */
static inline call_object_resolveTableEntryByIndex_8134538_result_battleObject_submenuLoopStep_8133944 call_object_resolveTableEntryByIndex_8134538_battleObject_submenuLoopStep_8133944(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryByIndex_8134538);
    return (call_object_resolveTableEntryByIndex_8134538_result_battleObject_submenuLoopStep_8133944){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_resolveTableEntryWrapper_8134548_result_battleObject_submenuLoopStep_8133944;
/* register form: generated wrapper: object_resolveTableEntryWrapper_8134548 has no typed C interface yet */
static inline call_object_resolveTableEntryWrapper_8134548_result_battleObject_submenuLoopStep_8133944 call_object_resolveTableEntryWrapper_8134548_battleObject_submenuLoopStep_8133944(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_resolveTableEntryWrapper_8134548);
    return (call_object_resolveTableEntryWrapper_8134548_result_battleObject_submenuLoopStep_8133944){ R4, R5, R6, R7 };
}

typedef struct { u32 r5; } call_battleObject_submenuRenderFolderAndChips_81341A0_result_battleObject_submenuLoopStep_8133944;
/* register form: generated wrapper: battleObject_submenuRenderFolderAndChips_81341A0 has no typed C interface yet */
static inline call_battleObject_submenuRenderFolderAndChips_81341A0_result_battleObject_submenuLoopStep_8133944 call_battleObject_submenuRenderFolderAndChips_81341A0_battleObject_submenuLoopStep_8133944(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_submenuRenderFolderAndChips_81341A0);
    return (call_battleObject_submenuRenderFolderAndChips_81341A0_result_battleObject_submenuLoopStep_8133944){ R5 };
}

typedef struct { u32 r5; } call_battleObject_drawFolderEditScreenGfx_8134310_result_battleObject_submenuLoopStep_8133944;
/* register form: generated wrapper: battleObject_drawFolderEditScreenGfx_8134310 has no typed C interface yet */
static inline call_battleObject_drawFolderEditScreenGfx_8134310_result_battleObject_submenuLoopStep_8133944 call_battleObject_drawFolderEditScreenGfx_8134310_battleObject_submenuLoopStep_8133944(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_drawFolderEditScreenGfx_8134310);
    return (call_battleObject_drawFolderEditScreenGfx_8134310_result_battleObject_submenuLoopStep_8133944){ R5 };
}

typedef struct { u32 r4, r5; } call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battleObject_submenuLoopStep_8133944;
/* register form: generated wrapper: battleObject_alignRowOffsetCheckSN3_81353DC has no typed C interface yet */
static inline call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battleObject_submenuLoopStep_8133944 call_battleObject_alignRowOffsetCheckSN3_81353DC_battleObject_submenuLoopStep_8133944(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_alignRowOffsetCheckSN3_81353DC);
    return (call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battleObject_submenuLoopStep_8133944){ R4, R5 };
}

typedef struct { u32 r2, r5, r6; } call_battle_aiRunTurnHandler_81353F0_result_battleObject_submenuLoopStep_8133944;
/* register form: generated wrapper: battle_aiRunTurnHandler_81353F0 has no typed C interface yet */
static inline call_battle_aiRunTurnHandler_81353F0_result_battleObject_submenuLoopStep_8133944 call_battle_aiRunTurnHandler_81353F0_battleObject_submenuLoopStep_8133944(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_aiRunTurnHandler_81353F0);
    return (call_battle_aiRunTurnHandler_81353F0_result_battleObject_submenuLoopStep_8133944){ R2, R5, R6 };
}

/* Moves the submenu cursor from the held direction keys. The cursor row lives at +0x34.
 * Returns the object pointer as the menu call left it. */
static u32 submenu_stepCursorFromJoypad(u32 obj, u32 toolkit_addr, u32 extra4, u32 extra6, u32 extra7) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    Joypad *joypad = toolkit->JoypadPtr;
    u32 heldKeys = joypad->LowSensitivityHeld;
    u32 cursorRow = LD16(obj + 0x34);

    call_menu_moveCursorUpDown_811FA22_result moved =
        call_menu_moveCursorUpDown_811FA22(heldKeys, 7, 1, cursorRow, extra4, obj, extra6, extra7);
    ST16(moved.r5 + 0x34, moved.r0);
    return moved.r5;
}

/* Per-frame update for the battle submenu. Start/B closes it; otherwise the AI data step
 * may move the cursor, and the rendering and battle-turn steps run either way. */
static void battleObject_submenuLoopStep(u32 ctxA, u32 obj, u32 aiArg) {
    call_battleObject_submenuHandleExitStartOrB_8133C0C_result exitResult =
        call_battleObject_submenuHandleExitStartOrB_8133C0C(ctxA, obj);
    obj = exitResult.r5;

    if (exitResult.z) {
        call_battleObject_selectAIDataHandler_81347A4_result aiResult =
            call_battleObject_selectAIDataHandler_81347A4(exitResult.r2, exitResult.r5, aiArg);
        obj = aiResult.r5;

        if (aiResult.z) {
            obj = submenu_stepCursorFromJoypad(obj, aiResult.r10, aiResult.r4, aiResult.r6, aiResult.r7);
        }

        obj = call_copyBackgroundTiles_sub_813471C(obj).r5;
        obj = call_battleObject_submenuRenderAngerGauge_8134740(obj).r5;
    }

    obj = call_submenu_clearBgIfClosed_8134594_battleObject_submenuLoopStep_8133944(obj).r5;
    obj = call_battleObject_runBeastStatusEffect_81345B0_battleObject_submenuLoopStep_8133944(obj).r5;
    obj = call_object_resolveTableEntryByIndex_8134538_battleObject_submenuLoopStep_8133944(obj).r5;
    obj = call_object_resolveTableEntryWrapper_8134548_battleObject_submenuLoopStep_8133944(obj).r5;
    obj = call_battleObject_submenuRenderFolderAndChips_81341A0_battleObject_submenuLoopStep_8133944(obj).r5;
    obj = call_battleObject_drawFolderEditScreenGfx_8134310_battleObject_submenuLoopStep_8133944(obj).r5;
    obj = call_battleObject_alignRowOffsetCheckSN3_81353DC_battleObject_submenuLoopStep_8133944(obj).r5;
    obj = call_battle_aiRunTurnHandler_81353F0_battleObject_submenuLoopStep_8133944(5, 0, obj).r5;
    call_battle_aiRunTurnHandler_81353F0_battleObject_submenuLoopStep_8133944(6, 1, obj);
}

/* battleObject_submenuLoopStep_8133944(r2 = ctx, r5 = object, r8 = AI argument) */
Next battleObject_submenuLoopStep_8133944(void) {
    battleObject_submenuLoopStep(R2, R5, R8);
    RETURN_TO_CALLER();
}

/* ── sub_813399C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_menu_drawSubmenuBox_8134490_result_sub_813399C;
/* register form: generated wrapper: menu_drawSubmenuBox_8134490 has no typed C interface yet */
static inline call_menu_drawSubmenuBox_8134490_result_sub_813399C call_menu_drawSubmenuBox_8134490_sub_813399C(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_drawSubmenuBox_8134490);
    return (call_menu_drawSubmenuBox_8134490_result_sub_813399C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the handler found in the state table through its code address
 * (the original's `mov lr, pc; bx r0`). r0 = handler, r1 = state index.
 * Returns r5 as the handler left it, because the menu call that follows
 * takes r5 as its argument. */
/* register form: the handler's r5 result is the argument of the next call */
static u32 call_state_handler_sub_813399C(u32 handler, u32 state) {
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Runs the per-state handler for the object in r5, then draws the submenu box
 * for that object. The state index is the byte at object + 2. */
static void run_state_handler_and_draw_box(u32 object) {
    u32 state = LD8(object + 2);
    u32 handler = LD32(A_off_81339B4 + state);
    u32 object_after_handler = call_state_handler_sub_813399C(handler, state);
    call_menu_drawSubmenuBox_8134490_sub_813399C(object_after_handler);
}

/* sub_813399C: 0813399C-081339BC THUMB, bn6f asm36.s:7586
 * inputs: r5 r10 lr; outputs: nz c v r0 r1 r2 r3 r8 r9 r10 r11 r12 lr
 * The wrapper call leaves r0-r3 and the flags as the callee set them. */
Next sub_813399C(void) {
    run_state_handler_and_draw_box(R5);
    RETURN_TO_CALLER();
}

/* ── petNavi_perFrameUpdate_81339BC ── */
/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool screen_fade_active(void) {
    GUEST_CALL(IsScreenFadeActive);
    return !ZERO_FLAG();
}

/* register form: calls battle_setFieldsFromObj_81340FC outside this file, which has no typed C interface yet */
static void sub_81340FC_call(void) {
    GUEST_CALL(battle_setFieldsFromObj_81340FC);
}

/* register form: calls entity_runAllUpdateHandlers_80465BC outside this file, which has no typed C interface yet */
static void entity_runAllUpdateHandlers_80465BC_call(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
}

/* register form: calls battle_updateEStructSprites_80465F8 outside this file, which has no typed C interface yet */
static void sub_80465F8_call(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
}

/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet */
static void sub_8046664_call(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls zeroFill_e2002230 outside this file, which has no typed C interface yet */
static void zeroFill_e2002230_call(void) {
    GUEST_CALL(zeroFill_e2002230);
}

/* register form: calls timer_setNoTimeout_8137700 outside this file, which has no typed C interface yet */
static void timer_setNoTimeout_8137700_call(void) {
    GUEST_CALL(timer_setNoTimeout_8137700);
}

/* register form: calls chip_giveRewardEntryList_81206C4 outside this file, which has no typed C interface yet */
static void sub_81206C4_call(u32 addr) {
    R0 = addr;
    GUEST_CALL(chip_giveRewardEntryList_81206C4);
}

/* register form: calls pack_reAddChipsFromFolders outside this file, which has no typed C interface yet */
static void sub_8120740_call(u32 value) {
    R0 = value;
    GUEST_CALL(pack_reAddChipsFromFolders);
}

/* register form: calls pack_installChipFolderFromChipList outside this file, which has no typed C interface yet */
static void sub_81206F8_call(u32 addr, u32 value) {
    R0 = addr;
    R1 = value;
    GUEST_CALL(pack_installChipFolderFromChipList);
}

/* register form: calls SetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static void SetCurPETNaviStatsByte_call(u32 a1, u32 a2, u32 a3) {
    R0 = a1;
    R1 = a2;
    R2 = a3;
    GUEST_CALL(SetCurPETNaviStatsByte);
}

/* register form: calls submenu_clearBgIfClosed_8134594 outside this file, which has no typed C interface yet */
static void sub_8134594_call(void) {
    GUEST_CALL(submenu_clearBgIfClosed_8134594);
}

/* register form: calls object_resolveTableEntryByIndex_8134538 outside this file, which has no typed C interface yet */
static void sub_8134538_call(void) {
    GUEST_CALL(object_resolveTableEntryByIndex_8134538);
}

/* register form: calls battleObject_runBeastStatusEffect_81345B0 outside this file, which has no typed C interface yet */
static void sub_81345B0_call(void) {
    GUEST_CALL(battleObject_runBeastStatusEffect_81345B0);
}

/* register form: calls object_resolveTableEntryWrapper_8134548 outside this file, which has no typed C interface yet */
static void sub_8134548_call(void) {
    GUEST_CALL(object_resolveTableEntryWrapper_8134548);
}

/* Per-frame PET/Navi update: drive the update pipeline, and while a screen fade
 * is active, refresh the current PET/Navi stats from `state` and reset its
 * small header fields. */
static void refresh_pet_navi_stats(u32 state) {
    sub_81340FC_call();
    entity_runAllUpdateHandlers_80465BC_call();
    sub_80465F8_call();

    if (!screen_fade_active()) {
        /* Stable screen: just run the trailing update pipeline. */
        sub_8134594_call();
        sub_8134538_call();
        sub_81345B0_call();
        sub_8134548_call();
        return;
    }

    /* Screen is fading: clear scratch buffers, disable timeouts, then sync
     * the current PET/Navi's stats from `state` before resetting its header. */
    sub_8046664_call();
    zeroFill_e2002230_call();
    timer_setNoTimeout_8137700_call();

    sub_81206C4_call(A_unk_202A3E0);
    sub_8120740_call(LD8(state + 0xC));
    sub_81206F8_call(A_word_202A020, LD8(state + 0xC));

    if (LD8(state + 2) == 0) {
        u32 navi_idx = LD8(state + 0xC);

        /* Sync the half-word at state+0x1C into stats byte 0x2E+navi. */
        SetCurPETNaviStatsByte_call(
            LD8(state + 0x14),
            navi_idx + 0x2E,
            LD16(state + 0x1C)
        );

        /* Copy the two words at state+0x5C..0x60 into stats bytes
         * 0x56..0x57 (one stats byte per word, indexed by navi). */
        u32 off = 0x5C;
        u32 stats_byte = 0x56;
        while (off <= 0x60) {
            SetCurPETNaviStatsByte_call(
                LD8(state + 0x14),
                (LD8(state + 0xC) << 1) + stats_byte,
                LD32(state + off)
            );
            stats_byte += 1;
            off += 4;
        }
    }

    /* Reset the small header fields of the state struct. */
    ST8(state + 0, 0);
    ST8(state + 1, 0xC);
    ST8(state + 2, 0);

    sub_8134594_call();
    sub_8134538_call();
    sub_81345B0_call();
    sub_8134548_call();
}

Next petNavi_perFrameUpdate_81339BC(void) {
    refresh_pet_navi_stats(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuHandleBPress_8133BB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_sub_8133BB4;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_sub_8133BB4 call_IsButtonPressed_sub_8133BB4(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_sub_8133BB4){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_8133BB4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8133BB4 call_PlaySoundEffect_sub_8133BB4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8133BB4){ R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_8133BB4;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_8133BB4 call_chatbox_runScript_803FD9C_on_eTextScript2028A20_sub_8133BB4(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_8133BB4){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_submenu_ConfirmExitAndFade_811FB64_result_sub_8133BB4;
/* register form: generated wrapper: submenu_ConfirmExitAndFade_811FB64 has no typed C interface yet */
static inline call_submenu_ConfirmExitAndFade_811FB64_result_sub_8133BB4 call_submenu_ConfirmExitAndFade_811FB64_sub_8133BB4(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_ConfirmExitAndFade_811FB64);
    return (call_submenu_ConfirmExitAndFade_811FB64_result_sub_8133BB4){ R2, R4, R5, R6, R7, R10 };
}

/* Handle a B-button press in the Navi submenu.
 * Depending on state, either clears the "awaiting exit" flag,
 * confirms quit-and-fade, or launches a chatbox script.
 * Returns the final NZ flags plus the r2/r5/r10 values left
 * by the last callee (or the original inputs if no callee ran). */
struct b_submenu_out {
    u32 nz_val; /* pass to SET_FLAGS_NZ */
    u32 r2, r5, r10;
};

static struct b_submenu_out navi_submenu_handle_b(u32 r2, u32 r4, u32 r5, u32 r10_addr) {
    Toolkit *r10 = G(Toolkit, r10_addr);
    struct b_submenu_out out = { .nz_val = 0, .r2 = r2, .r5 = r5, .r10 = r10_addr };

    call_IsButtonPressed_result_sub_8133BB4 btn = call_IsButtonPressed_sub_8133BB4(JOYPAD_B);
    if (btn.z)
        return out; /* B not pressed – flags already reflect Z set */

    /* AFA_SUBMENU_EXIT_FLAG at r5+0x44: non-zero means we are mid-exit */
    if (LD8(r5 + 0x44)) {
        ST32(r5 + 0x44, 0);
        call_PlaySoundEffect_result_sub_8133BB4 sfx =
            call_PlaySoundEffect_sub_8133BB4(SOUND_EXIT_SUBMENU, r2);
        out.nz_val = (sfx.z ? 0u : (sfx.n ? 0x80000000u : 1u));
        out.r2 = sfx.r2; out.r5 = sfx.r5; out.r10 = sfx.r10;
        return out;
    }

    /* AFA_CHAT_STATE at r5+0x17 == 0x1E: special exit-confirmation mode */
    if (LD8(r5 + 0x17) == 0x1E) {
        call_submenu_ConfirmExitAndFade_811FB64_result_sub_8133BB4 sub =
            call_submenu_ConfirmExitAndFade_811FB64_sub_8133BB4(8, r2, r5);
        ST8(sub.r5 + 2, 0); /* clear chatbox-state byte */
        out.nz_val = 1;     /* mov #1; tst → Z=0, N=0 */
        out.r2 = sub.r2; out.r5 = sub.r5; out.r10 = sub.r10;
        return out;
    }

    /* Normal path: set up chatbox with a script reference and play SFX */
    ST8(r5 + 0xD, LD8(r5 + 3)); /* copy source-identifier byte */
    ST8(r5 + 2, 8);             /* transition state → 8 */

    u32 script_idx = LD8(r5 + 0x1E);
    Chatbox *chatbox = r10->ChatboxPtr;
    chatbox->TextParam1 = script_idx; /* stash script index in chatbox */

    call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_sub_8133BB4 scr =
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_sub_8133BB4(2, r4, r5);

    /* asm: r2 at bl PlaySoundEffect is what the chatbox call left (it lands in the sound request record) */
    call_PlaySoundEffect_result_sub_8133BB4 sfx =
        call_PlaySoundEffect_sub_8133BB4(SOUND_CANT_JACK_IN, scr.r2);

    out.nz_val = 1; /* mov #1; tst → Z=0, N=0 */
    out.r2 = sfx.r2; out.r5 = sfx.r5; out.r10 = sfx.r10;
    return out;
}

/* battleObject_submenuHandleBPress_8133BB4(r2, r4, r5, r10) -> nz, r2, r5, r10 */
Next battleObject_submenuHandleBPress_8133BB4(void) {
    struct b_submenu_out res = navi_submenu_handle_b(R2, R4, R5, R10);
    R2 = res.r2;
    R5 = res.r5;
    R10 = res.r10;
    SET_FLAGS_NZ(res.nz_val);
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuHandleExitStartOrB_8133C0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result call_IsButtonPressed(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_8133C0C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8133C0C call_PlaySoundEffect_sub_8133C0C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8133C0C){ R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Toggle a sub-menu on or off in response to START, or B while inside a sub-menu.
 *
 * The menu struct at `menu` (r5 on entry) uses:
 *   +0x03  current menu state byte (0x0C = inside a sub-menu)
 *   +0x0D  saved previous state, swapped in/out when entering/exiting a sub-menu
 *   +0x34  u16 sub-menu timer, zeroed when the sub-menu opens
 *   +0x44  busy flag – blocks the toggle while non-zero
 *
 * `sound_extra` is r2 on entry (passed through to PlaySoundEffect).
 *
 * Returns the value whose N/Z the adapter writes back: a positive number when
 * PlaySoundEffect ended with Z clear and N clear, a negative one when N was set,
 * and 0 for the no-action paths and when PlaySoundEffect ended with Z set.
 * That exactly reproduces the final N and Z of every original path while leaving
 * r2/r4/r5/r6/r7/r10 in the registers (PlaySoundEffect's wrapper handles that). */
static s32 handle_submenu_toggle(u32 menu, u32 sound_extra) {
    u8 state = LD8(menu + 3);
    bool proceed;

    /* Start pressed → go straight to the toggle.
     * Start not pressed → only continue if state == 0x0C and B is pressed. */
    if (!call_IsButtonPressed(JOYPAD_START).z) {
        proceed = true;
    } else if (state == 0x0C && !call_IsButtonPressed(JOYPAD_B).z) {
        proceed = true;
    } else {
        proceed = false;
    }

    if (!proceed)
        return 0;

    /* While the menu is busy (locked), the toggle is suppressed. */
    if (LD8(menu + 0x44) != 0)
        return 0;

    if (state == 0x0C) {
        /* Exit sub-menu: restore the saved previous state. */
        ST8(menu + 3, LD8(menu + 0x0D));
        call_PlaySoundEffect_result_sub_8133C0C snd =
            call_PlaySoundEffect_sub_8133C0C(SOUND_EXIT_SUBMENU, sound_extra);
        if (snd.z) return 0;
        return snd.n ? -1 : 1;
    }

    /* Enter sub-menu: save current state, switch to 0x0C, reset timer. */
    ST8(menu + 0x0D, state);
    ST8(menu + 3, 0x0C);
    ST16(menu + 0x34, 0);
    call_PlaySoundEffect_result_sub_8133C0C snd =
        call_PlaySoundEffect_sub_8133C0C(SOUND_MENU_SELECT, sound_extra);
    if (snd.z) return 0;
    return snd.n ? -1 : 1;
}

/* battleObject_submenuHandleExitStartOrB_8133C0C(r2, r5, r10, lr) -> nz r2 r4 r5 r6 r7 r10 */
Next battleObject_submenuHandleExitStartOrB_8133C0C(void) {
    SET_FLAGS_NZ(handle_submenu_toggle(R5, R2));
    RETURN_TO_CALLER();
}

/* ── chatbox_selectPress_8133C58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_chatbox_selectPress_8133C58;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_chatbox_selectPress_8133C58 call_IsButtonPressed_chatbox_selectPress_8133C58(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_chatbox_selectPress_8133C58){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r5, r7, r10; } call_PlaySoundEffect_result_chatbox_selectPress_8133C58;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_selectPress_8133C58 call_PlaySoundEffect_chatbox_selectPress_8133C58(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_selectPress_8133C58){ R2, R3, R5, R7, R10 };
}

typedef struct { bool z, n; } call_submenu_isOpen_81355D8_result_chatbox_selectPress_8133C58;
/* register form: generated wrapper: submenu_isOpen_81355D8 has no typed C interface yet */
static inline call_submenu_isOpen_81355D8_result_chatbox_selectPress_8133C58 call_submenu_isOpen_81355D8_chatbox_selectPress_8133C58(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return (call_submenu_isOpen_81355D8_result_chatbox_selectPress_8133C58){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r7; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_chatbox_selectPress_8133C58;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_chatbox_selectPress_8133C58 call_chatbox_runScript_803FD9C_on_eTextScript2028A20_chatbox_selectPress_8133C58(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_chatbox_selectPress_8133C58){ R4, R5, R7 };
}

/* Select button on the chatbox: play the select sound, reset the cursor
 * byte, run the script for the chosen action and remember the new state.
 * Returns 1 if the press was handled, 0 otherwise (used for the Z flag). */
static u32 chatbox_select_press(u32 sfx_arg, u32 box) {
    u32 script_id;
    u32 next_state;

    /* Select not pressed: nothing to do */
    if (call_IsButtonPressed_chatbox_selectPress_8133C58(JOYPAD_SELECT).z)
        return 0;

    /* Ignore the press while the blocking flag is set */
    if (LD8(box + 0x44) != 0)
        return 0;

    box = call_PlaySoundEffect_chatbox_selectPress_8133C58(SOUND_MENU_SELECT, sfx_arg).r5;
    ST8(box + 3, 0);

    next_state = 0xC;
    script_id = 0xA;
    if (!call_submenu_isOpen_81355D8_chatbox_selectPress_8133C58().z)
        script_id = 0x1B;   /* a submenu is open: use its script instead */

    {
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_chatbox_selectPress_8133C58 res =
            call_chatbox_runScript_803FD9C_on_eTextScript2028A20_chatbox_selectPress_8133C58(script_id, next_state, box);
        next_state = res.r4;
        box = res.r5;
    }

    ST8(box + 2, next_state);
    ST8(box + 0xD, LD8(box + 3));
    return 1;
}

/* chatbox_selectPress_8133C58(r2 = sound arg, r5 = chatbox state, r10 = ctx) -> nz, r5, r10
 * r4 is saved and restored, as the original's push/pop does. */
Next chatbox_selectPress_8133C58(void) {
    u32 saved_r4 = R4;
    u32 handled = chatbox_select_press(R2, R5);
    R4 = saved_r4;
    SET_FLAGS_NZ(handled);
    RETURN_TO_CALLER();
}

/* ── battle_confirmSpawnPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_getStructFrom2008450_result_battle_confirmSpawnPanel;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_battle_confirmSpawnPanel call_getStructFrom2008450_battle_confirmSpawnPanel(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_battle_confirmSpawnPanel){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_confirmSpawnPanel;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_confirmSpawnPanel call_PlaySoundEffect_battle_confirmSpawnPanel(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_confirmSpawnPanel){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_confirmSpawnPanel;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_confirmSpawnPanel call_chatbox_runScript_803FD9C_on_eTextScript2028A20_battle_confirmSpawnPanel(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_confirmSpawnPanel){ R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r4, r5; } call_battle_checkSpawnCellCost_result;
/* register form: generated wrapper: battle_checkSpawnCellCost has no typed C interface yet */
static inline call_battle_checkSpawnCellCost_result call_battle_checkSpawnCellCost(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkSpawnCellCost);
    return (call_battle_checkSpawnCellCost_result){ R0, R1, R4, R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_confirmSpawnPanel;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_confirmSpawnPanel call_battle_spawnEStructRecordsFromTable_80465A0_battle_confirmSpawnPanel(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_confirmSpawnPanel){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5; } call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battle_confirmSpawnPanel;
/* register form: generated wrapper: battleObject_alignRowOffsetCheckSN3_81353DC has no typed C interface yet */
static inline call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battle_confirmSpawnPanel call_battleObject_alignRowOffsetCheckSN3_81353DC_battle_confirmSpawnPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_alignRowOffsetCheckSN3_81353DC);
    return (call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battle_confirmSpawnPanel){ R2, R4, R5 };
}

/* Spawn-panel cursor states written to the object's +0x68 field */
#define SPAWN_STATE_CLOSED   0x0
#define SPAWN_STATE_MESSAGE  0x8
#define SPAWN_STATE_DONE     0xC

#define SPAWN_FLAG_PLACED    1      /* bit 0 of +0x4C: a spawn panel is currently placed */

/* The player confirmed the panel under the cursor (obj + 0x20 + obj + 0x24).
 * - Confirming the panel that is already placed takes the placement back.
 * - Panels listed in +0x5C/+0x60 are refused with a message.
 * - Otherwise the cell cost is checked, then the panel is placed.
 * caller_r4 is the r4 the caller passed in, still live for the message script. */
void confirm_spawn_panel(u32 caller_r4, u32 obj) {
    call_getStructFrom2008450_result_battle_confirmSpawnPanel menu = call_getStructFrom2008450_battle_confirmSpawnPanel(4);
    u32 cell = LD16(obj + 0x20) + LD16(obj + 0x24);

    /* Same panel confirmed again while the menu struct exists: undo the placement */
    if (!menu.z && cell == LD16(obj + 0x1C)) {
        ST8(menu.r1 + 8, 8);
        ST32(obj + 0x4C, LD32(obj + 0x4C) & ~SPAWN_FLAG_PLACED);
        ST16(obj + 0x1C, 0xFFFF);
        call_PlaySoundEffect_result_battle_confirmSpawnPanel snd = call_PlaySoundEffect_battle_confirmSpawnPanel(SOUND_EXIT_SUBMENU, menu.r2);
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_confirmSpawnPanel msg =
            call_chatbox_runScript_803FD9C_on_eTextScript2028A20_battle_confirmSpawnPanel(0x21, snd.r4, obj);
        ST32(msg.r5 + 0x68, SPAWN_STATE_DONE);
        return;
    }

    /* Panels blocked for spawning (0xFFFF marks an unused slot) */
    for (u32 slot = 0x5C; slot <= 0x60; slot += 4) {
        u32 blocked = LD32(obj + slot);
        if (blocked != 0xFFFF && blocked == cell) {
            call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_confirmSpawnPanel msg =
                call_chatbox_runScript_803FD9C_on_eTextScript2028A20_battle_confirmSpawnPanel(0xE, caller_r4, obj);
            ST32(msg.r5 + 0x68, SPAWN_STATE_MESSAGE);
            return;
        }
    }

    call_battle_checkSpawnCellCost_result cost = call_battle_checkSpawnCellCost(obj);
    if (cost.r0 & 1) {
        /* Can't place here */
        call_PlaySoundEffect_result_battle_confirmSpawnPanel snd = call_PlaySoundEffect_battle_confirmSpawnPanel(SOUND_CANT_JACK_IN, cost.r1);
        if (cost.r1 == 0) {
            ST8(obj + 3, 4);
            ST32(obj + 0x68, SPAWN_STATE_CLOSED);
        } else {
            call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_confirmSpawnPanel msg =
                call_chatbox_runScript_803FD9C_on_eTextScript2028A20_battle_confirmSpawnPanel(1, snd.r4, obj);
            ST32(msg.r5 + 0x68, SPAWN_STATE_MESSAGE);
        }
        return;
    }

    /* First placement: spawn the panel's effect objects */
    if (!(LD32(obj + 0x4C) & SPAWN_FLAG_PLACED))
        call_battle_spawnEStructRecordsFromTable_80465A0_battle_confirmSpawnPanel(A_byte_8133154);

    ST16(obj + 0x1C, LD16(obj + 0x20) + LD16(obj + 0x24));
    call_battleObject_alignRowOffsetCheckSN3_81353DC_result_battle_confirmSpawnPanel align =
        call_battleObject_alignRowOffsetCheckSN3_81353DC_battle_confirmSpawnPanel(obj);
    ST32(obj + 0x4C, LD32(obj + 0x4C) | SPAWN_FLAG_PLACED);
    call_PlaySoundEffect_result_battle_confirmSpawnPanel snd = call_PlaySoundEffect_battle_confirmSpawnPanel(SOUND_SELECT_82, align.r2);
    call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_battle_confirmSpawnPanel msg =
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_battle_confirmSpawnPanel(0x19, snd.r4, obj);
    ST32(msg.r5 + 0x68, SPAWN_STATE_DONE);
}

/* battle_confirmSpawnPanel(r4 = caller value, r5 = spawn-panel object) */
Next battle_confirmSpawnPanel(void) {
    confirm_spawn_panel(R4, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8133D64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool z, n; } call_getStructFrom2008450_result_sub_8133D64;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_sub_8133D64 call_getStructFrom2008450_sub_8133D64(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_sub_8133D64){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r4, r5; } call_battle_checkSpawnCellCost_result_sub_8133D64;
/* register form: generated wrapper: battle_checkSpawnCellCost has no typed C interface yet */
static inline call_battle_checkSpawnCellCost_result_sub_8133D64 call_battle_checkSpawnCellCost_sub_8133D64(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkSpawnCellCost);
    return (call_battle_checkSpawnCellCost_result_sub_8133D64){ R0, R1, R4, R5 };
}

typedef struct { u32 r1, r2, r3, r7, r10; } call_PlaySoundEffect_result_sub_8133D64;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8133D64 call_PlaySoundEffect_sub_8133D64(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8133D64){ R1, R2, R3, R7, R10 };
}

typedef struct { u32 r4, r5, r6; } call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_8133D64;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_8133D64 call_battle_spawnEStructRecordsFromTable_80465A0_sub_8133D64(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_8133D64){ R4, R5, R6 };
}

typedef struct { u32 r2, r5, r6; } call_battle_aiRunTurnHandler_81353F0_result_sub_8133D64;
/* register form: generated wrapper: battle_aiRunTurnHandler_81353F0 has no typed C interface yet */
static inline call_battle_aiRunTurnHandler_81353F0_result_sub_8133D64 call_battle_aiRunTurnHandler_81353F0_sub_8133D64(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_aiRunTurnHandler_81353F0);
    return (call_battle_aiRunTurnHandler_81353F0_result_sub_8133D64){ R2, R5, R6 };
}

/* Finish a successful jack-in: bump the running total at +0x64, spawn the slot's
 * E-struct records if its flag bit is clear, record the slot's span, run the AI turn
 * handler, set the slot's flag bit, and play the menu-select sound. */
static void commit_jack_in(u32 battle_obj, u32 index, u32 cost_extra) {
    u32 mask;
    u32 span_offset;
    call_battle_aiRunTurnHandler_81353F0_result_sub_8133D64 ai;

    ST32(battle_obj + 0x64, LD32(battle_obj + 0x64) + cost_extra);

    mask = LD32(A_byte_8133E1C + 4 * index);
    if ((LD32(battle_obj + 0x4C) & mask) == 0)
        call_battle_spawnEStructRecordsFromTable_80465A0_sub_8133D64(LD32(A_off_8133E0C + 4 * index));

    span_offset = LD32(A_off_8133E28 + 4 * index);
    ST32(battle_obj + span_offset,
         (u32)LD16(battle_obj + 0x20) + (u32)LD16(battle_obj + 0x24));

    ai = call_battle_aiRunTurnHandler_81353F0_sub_8133D64(
        LD32(A_byte_8133E34 + 4 * index), index, battle_obj);

    ST32(battle_obj + 0x4C, LD32(battle_obj + 0x4C) | mask);
    call_PlaySoundEffect_sub_8133D64(SOUND_MENU_SELECT, ai.r2);
}

/* Try to jack a program into one of the battle object's free slots.
 * Returns 0 on success, else the refusal code (the original returns r7). */
static u32 try_jack_in(u32 battle_obj) {
    u32 slot = 5;
    u32 index;
    u32 reason = 0;
    u32 sound_arg = 2;
    call_battle_checkSpawnCellCost_result_sub_8133D64 cost;

    /* Scan slots 5..6 for one the getStruct check accepts.
     * If none matches, the slot ends at 7, which gives index 2. */
    for (;;) {
        if (call_getStructFrom2008450_sub_8133D64(slot).z)
            break;
        slot++;
        if ((s32)slot > 6)
            break;
    }
    index = slot - 5;

    cost = call_battle_checkSpawnCellCost_sub_8133D64(battle_obj);

    if (cost.r0 & 2) {
        /* Blocked by the cell cost flag */
        reason = (cost.r1 == 0) ? 0x10 : 0x4;
    } else {
        u32 span = (u32)LD16(battle_obj + 0x20) + (u32)LD16(battle_obj + 0x24);
        sound_arg = LD16(battle_obj + 0x24);

        if (LD16(battle_obj + 0x1C) == span) {
            reason = 0xC;
        } else {
            u32 expected = LD32(battle_obj + LD32(A_off_8133E28 + 4 * (1 ^ index)));
            if (span == expected)
                reason = 0x8;
        }
    }

    if (reason != 0)
        call_PlaySoundEffect_sub_8133D64(SOUND_CANT_JACK_IN, sound_arg);
    else
        commit_jack_in(battle_obj, index, cost.r1);

    return reason;
}

/* sub_8133D64(r5 = battle object) -> r0 = status. The original pops r4 on return,
 * so r4 is restored to its entry value. */
Next sub_8133D64(void) {
    u32 entry_r4 = R4;
    R0 = try_jack_in(R5);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── checkLeftRightInputForFolderEdit_8133E3C ── */
#define oToolkit_JoypadPtr          4
#define oJoypad_LowSensitivityHeld  4

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet.
 * Saves/restores r4–r7 to mimic the original's push {r4-r7}/pop {r4-r7} frame. */
static void play_buzzer(u32 sound_id, u32 held_buttons, u32 view_bit, u32 dir_mask) {
    u32 sv_r4 = R4, sv_r5 = R5, sv_r6 = R6, sv_r7 = R7;
    R0 = sound_id;
    R2 = dir_mask;
    R4 = held_buttons;
    R6 = view_bit;
    R7 = 0;
    GUEST_CALL(PlaySoundEffect);
    R4 = sv_r4; R5 = sv_r5; R6 = sv_r6; R7 = sv_r7;
}

/* Check left/right d-pad for folder-edit navigation.
 * Returns 1 = direction accepted (switch view), 0 = denied (buzzer played),
 * 2 = no direction pressed.
 *   mode_offset: byte offset into the mode table (r0)
 *   mode_base:   pointer to the mode table (r5)
 *   toolkit:     pointer to the toolkit (r10) */
static s32 check_folder_edit(u32 mode_offset, u32 mode_base, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    Joypad *joypad_ptr = G(Joypad, toolkit->JoypadPtr);
    u32 held = joypad_ptr->LowSensitivityHeld;
    u32 view = LD8(mode_base + mode_offset) >> 2; /* bit 2: 0=folder, 1=pack */

    s32 result = 2; /* no direction pressed */
    u32 dir = JOYPAD_LEFT;

    if (held & JOYPAD_LEFT) {
        /* Left arrow: allowed in folder view, denied in pack view */
        result = view ? 0 : 1;
    } else {
        dir = JOYPAD_RIGHT;
        if (held & JOYPAD_RIGHT) {
            /* Right arrow: allowed in pack view, denied in folder view */
            result = view ? 1 : 0;
        }
    }

    if (result == 0)
        play_buzzer(0x7A, held, view, dir);

    return result;
}

/* checkLeftRightInputForFolderEdit_8133E3C(r0=offset, r5=base, r10=toolkit) -> r0, nz */
Next checkLeftRightInputForFolderEdit_8133E3C(void) {
    R0 = check_folder_edit(R0, R5, R10);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_saveStateAndSetState8_8133E7C ── */
/* Object field offsets used by this routine (the original uses literal offsets). */
#define OBJ_STATE_OFFSET_object_saveStateAndSetState8_8133E7C        0x03   /* current state byte */
#define OBJ_SAVED_STATE_OFFSET  0x0D   /* where the previous state is kept */
#define OBJ_STATE_NEXT          8      /* state the object switches to */

/* Remember the object's current state, then switch it to state 8.
 * The original leaves r0 holding the new state; callers do not use it. */
void save_state_and_set_state8(u32 obj) {
    u8 current_state = LD8(obj + OBJ_STATE_OFFSET_object_saveStateAndSetState8_8133E7C);
    ST8(obj + OBJ_SAVED_STATE_OFFSET, current_state);
    ST8(obj + OBJ_STATE_OFFSET_object_saveStateAndSetState8_8133E7C, OBJ_STATE_NEXT);
}

/* object_saveStateAndSetState8_8133E7C(r5 = object) */
Next object_saveStateAndSetState8_8133E7C(void) {
    save_state_and_set_state8(R5);
    RETURN_TO_CALLER();
}

/* ── bg_redrawScrollingLayers_8133E88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles_sub_8133E88(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R3, R4, R5, R6, R7 };
}

void update_battle_sprite_pos(u32 obj_ptr);
/* generated wrapper: sprite_battleUpdatePosAndFlipSide_8134138 calls its typed function update_battle_sprite_pos directly (C values, no guest registers) */
static inline void call_sub_8134138(u32 obj_ptr) {
    update_battle_sprite_pos(obj_ptr);
}

/* bg_redrawScrollingLayers_8133E88: 08133E88-08133EC0 THUMB, bn6f asm36.s:8250
 * Redraws the two background tile layers from the layout block at `layout`.
 * Layer 1: fixed 30x20 block at (0, 0).
 * Layer 2: 60x17 block at (0, 2), shifted by the signed 16-bit value at layout+0x18.
 * Then calls sprite_battleUpdatePosAndFlipSide_8134138 with the layout pointer.
 * The original pops r4-r7 on exit, so the caller's values are restored.
 * r5 is the layout pointer on return. */

typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
} RestoredRegs;

static RestoredRegs reload_background_tiles(u32 layout, u32 entry_r4, u32 entry_r6, u32 entry_r7) {
    /* Layer 1: fixed 30x20 block at (0, 0). */
    call_CopyBackgroundTiles_sub_8133E88(0, 0, 1, A_unk_201CA20, 0x1E, 0x14);

    /* Layer 2: 60x17 block at (0, 2), shifted by the layout's signed offset (negated). */
    s16 offset = LDS16(layout + 0x18);
    u32 negated_offset = 0u - offset;
    call_CopyBackgroundTiles_sub_8133E88(negated_offset, 2, 1, A_unk_2020A20, 0x3C, 0x11);

    call_sub_8134138(layout);

    /* The wrapper calls above overwrite r4, r6 and r7; hand back the entry values. */
    RestoredRegs regs = { entry_r4, layout, entry_r6, entry_r7 };
    return regs;
}

/* bg_redrawScrollingLayers_8133E88(r5 = layout, r4/r6/r7 preserved) -> r5 */
Next bg_redrawScrollingLayers_8133E88(void) {
    RestoredRegs regs = reload_background_tiles(R5, R4, R6, R7);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── screen_initData_8133EC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_getKeyedTableEntry_811FB84_result;
/* register form: generated wrapper: getKeyedTableEntry_811FB84 has no typed C interface yet */
static inline call_getKeyedTableEntry_811FB84_result call_getKeyedTableEntry_811FB84(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return (call_getKeyedTableEntry_811FB84_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_decompAndCopyData_result;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result call_decompAndCopyData(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r7; } call_sub_8123300_result;
/* register form: generated wrapper: battle_loadTileGridByNavi_8123300 has no typed C interface yet */
static inline call_sub_8123300_result call_sub_8123300(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_loadTileGridByNavi_8123300);
    return (call_sub_8123300_result){ R7 };
}

typedef struct { u32 r2, r3, r6, r7; } call_CopyBackgroundTiles_result_sub_8133EC0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_8133EC0 call_CopyBackgroundTiles_sub_8133EC0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_8133EC0){ R2, R3, R6, R7 };
}

/* Build the screen's relocation table, decompress the referenced data,
 * load the text-script table, and blit two background tile blocks.
 * The original saves r4-r7 on the stack and restores them at exit,
 * so every caller-visible register is preserved. */
static void init_screen_data(void) {
    u32 out_base = A_eDecompInitRefsBuffer;
    u32 in_base  = A_off_8133F70;
    u32 out_off  = 0;
    u32 in_off   = 0;

    /* Four 16-byte records: look up a keyed table entry, then copy
     * the two raw destination/length words that follow it. */
    while (in_off < 0x40) {
        u32 key  = LD32(in_base + in_off);  in_off += 4;
        u32 size = LD32(in_base + in_off);  in_off += 4;
        ST32(out_base + out_off, call_getKeyedTableEntry_811FB84(key, size).r0);
        out_off += 4;
        for (s32 i = 0; i < 2; i++) {
            ST32(out_base + out_off, LD32(in_base + in_off));
            out_off += 4;
            in_off  += 4;
        }
    }
    ST32(out_base + out_off, 0);           /* null terminator */

    /* Decompress-and-copy using the tables we just built. */
    call_decompAndCopyData(out_base);       /* relocation entries */
    call_decompAndCopyData(A_off_8133FB8);  /* static init entries */

    /* Load the script-text pointer table. */
    call_sub_8123300(A_off_8133F30, A_eTextScript2028A20, A_eDecompBuffer2013A00);

    /* Background tile block 1: 30×20 tiles from unk_201CA20. */
    call_CopyBackgroundTiles_sub_8133EC0(0, 0, 1, A_unk_201CA20, 0x1e, 0x14);
    /* Background tile block 1: 60×17 tiles from unk_2020A20. */
    call_CopyBackgroundTiles_sub_8133EC0(0, 2, 1, A_unk_2020A20, 0x3c, 0x11);
}

/* screen_initData_8133EC0: initialises a screen's table data and background tiles.
 * r4-r7 are saved/restored by the original's push/pop; wrappers along the
 * way clobber them, so we snapshot and restore explicitly. */
Next screen_initData_8133EC0(void) {
    u32 save_r4 = R4, save_r5 = R5, save_r6 = R6, save_r7 = R7;
    init_screen_data();
    R4 = save_r4;
    R5 = save_r5;
    R6 = save_r6;
    R7 = save_r7;
    RETURN_TO_CALLER();
}

/* ── battle_setupChipSelectEStructs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_setupChipSelectEStructs;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_setupChipSelectEStructs call_battle_spawnEStructRecordsFromTable_80465A0_battle_setupChipSelectEStructs(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_setupChipSelectEStructs){ R4, R5, R7 };
}

typedef struct { u32 r1, r2; bool z, n; } call_getStructFrom2008450_result_battle_setupChipSelectEStructs;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_battle_setupChipSelectEStructs call_getStructFrom2008450_battle_setupChipSelectEStructs(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_battle_setupChipSelectEStructs){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; } call_sprite_setCoordinates_result;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result call_sprite_setCoordinates(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result){ R3 };
}

/* Sprite placement for the chip-select E-structs. The first valid struct
 * (slot 0) becomes the owner; every valid slot gets placed at (0x30, 0x58)
 * and points its +0x14 field at the owner. */
static void setup_chip_select_e_structs(u32 fallback_owner) {
    u32 owner = fallback_owner;

    call_battle_spawnEStructRecordsFromTable_80465A0_battle_setupChipSelectEStructs(A_byte_813313C);

    for (u32 slot = 0; slot <= 2; slot++) {
        call_getStructFrom2008450_result_battle_setupChipSelectEStructs found = call_getStructFrom2008450_battle_setupChipSelectEStructs(slot);
        if (found.z)
            continue;                       /* no struct in this slot */

        if (slot == 0)
            owner = found.r1;

        call_sprite_setCoordinates(0x30, 0x58, found.r1);
        ST32(found.r1 + 0x14, owner);
    }
}

/* battle_setupChipSelectEStructs: the callees above overwrite r4-r7 in guest
 * state; the original restores them from the stack on return, so do the same. */
Next battle_setupChipSelectEStructs(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    setup_chip_select_e_structs(saved_r7);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnChipSelectHeaderEntries_81340DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Chip-select header layout: the eStruct entry index, and the sprite position (x, y). */
#define CHIP_SELECT_HEADER_ENTRY 3     /* eStruct entry index of the header */
#define CHIP_SELECT_HEADER_X     0xC0  /* header sprite x */
#define CHIP_SELECT_HEADER_Y     3     /* header sprite y */

typedef struct { u32 walk_cursor, record_ptr, last_slot, last_param; } call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnChipSelectHeaderEntries_81340DC;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnChipSelectHeaderEntries_81340DC call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnChipSelectHeaderEntries_81340DC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnChipSelectHeaderEntries_81340DC){ R4, R5, R6, R7 };
}

typedef struct { u32 resource_ptr, entry_detail; bool entry_unused, high_bit_set; } call_getStructFrom2008450_result_battle_spawnChipSelectHeaderEntries_81340DC;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_battle_spawnChipSelectHeaderEntries_81340DC call_getStructFrom2008450_battle_spawnChipSelectHeaderEntries_81340DC(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_battle_spawnChipSelectHeaderEntries_81340DC){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 scratch; } call_sprite_setCoordinates_result_battle_spawnChipSelectHeaderEntries_81340DC;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_battle_spawnChipSelectHeaderEntries_81340DC call_sprite_setCoordinates_battle_spawnChipSelectHeaderEntries_81340DC(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_battle_spawnChipSelectHeaderEntries_81340DC){ R3 };
}

/* Spawn the chip-select header entries: load the record table, then place the
 * header sprite at (CHIP_SELECT_HEADER_X, CHIP_SELECT_HEADER_Y) if the header
 * eStruct entry is in use. The callees clobber the saved registers and the
 * return address; the adapter restores them. */
static void spawn_chip_select_header_entries(void) {
    call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnChipSelectHeaderEntries_81340DC(A_byte_813314C);

    call_getStructFrom2008450_result_battle_spawnChipSelectHeaderEntries_81340DC header =
        call_getStructFrom2008450_battle_spawnChipSelectHeaderEntries_81340DC(CHIP_SELECT_HEADER_ENTRY);
    if (header.entry_unused)
        return;

    call_sprite_setCoordinates_battle_spawnChipSelectHeaderEntries_81340DC(
        CHIP_SELECT_HEADER_X, CHIP_SELECT_HEADER_Y, header.resource_ptr);
}

/* battle_spawnChipSelectHeaderEntries_81340DC: takes the return address and
 * restores the callee-saved registers and the return address on exit. */
Next battle_spawnChipSelectHeaderEntries_81340DC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, return_addr = LR;

    spawn_chip_select_header_entries();

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_setFieldsFromObj_81340FC ── */
/* Table entry size in bytes (0x20 per entry). */
#define TABLE_ENTRY_SIZE 0x20

/* Offset of the packed data field within a table entry. */
#define ENTRY_DATA_OFFSET 0x1C

/*
 * Call setFieldsInThreeTableEntries_811980C with the extracted fields.
 * The callee writes r1/r2/r3 and sets c/v; those remain in the guest
 * registers after GUEST_CALL returns.
 */
/* register form: calls setFieldsInThreeTableEntries_811980C outside this file, which has no typed C interface yet */
static void call_setFieldsInThreeTableEntries(u32 fieldHi, u32 fieldLo, u32 zero, u32 entryIdx) {
    R0 = fieldHi;
    R1 = fieldLo;
    R2 = zero;
    R3 = entryIdx;
    GUEST_CALL(setFieldsInThreeTableEntries_811980C);
}

/*
 * Select the appropriate battle-table entry for the object at @p obj,
 * extract its packed fields, and forward them to the shared three-table
 * setter (which writes r1/r2/r3 and sets c/v in the guest registers).
 *
 * If the flag byte at obj+0xE is set, use the "secondary" index fields
 * (obj+0x2A + obj+0x2E) and the alternate table pointer unk_202A3E0;
 * otherwise use (obj+0x20 + obj+0x24) and word_202A020.
 */
static void setBattleFieldsFromObject(u32 obj) {
    u32 tableBase;
    u32 entryIdx;

    u8 secondaryFlag = LD8(obj + 0xE);
    if (secondaryFlag != 0) {
        tableBase = A_unk_202A3E0;
        entryIdx  = LD16(obj + 0x2A) + LD16(obj + 0x2E);
    } else {
        tableBase = A_word_202A020;
        entryIdx  = LD16(obj + 0x20) + LD16(obj + 0x24);
    }

    u32 packedData = LD32(tableBase + entryIdx * TABLE_ENTRY_SIZE + ENTRY_DATA_OFFSET);

    /* Bits [15:7] of packedData — extracted via lsl #16 / lsr #23 in the original. */
    u32 fieldHi = (packedData << 16) >> 23;
    /* Bits [6:0] of packedData. */
    u32 fieldLo = packedData & 0x7F;

    call_setFieldsInThreeTableEntries(fieldHi, fieldLo, 0, entryIdx);
}

/* battle_setFieldsFromObj_81340FC(r5 = battle object ptr) -> c v r1 r2 r3 from callee */
Next battle_setFieldsFromObj_81340FC(void) {
    setBattleFieldsFromObject(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_battleUpdatePosAndFlipSide_8134138 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r7; } call_sprite_setPositionForIdRange3_8119854_result;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result call_sprite_setPositionForIdRange3_8119854(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result){ R2, R3, R7 };
}

/* Snap sprite x from a per-type base table (indexed by sub-id at +0xE),
 * subtract (s16)x * 8, hand the offset to the range-3 setter, copy
 * sub-id to +0xF, then re-derive sub-id at +0xE from the signed
 * x-distance to target at +0x1A and a threshold on x itself. */
void update_battle_sprite_pos(u32 obj_ptr) {
    u8 sub_id = LD8(obj_ptr + 0xE);
    u16 base = LD16(A_dword_813418C + (u32)sub_id * 2);
    s32 x_raw = LDS16(obj_ptr + 0x18);
    u32 adj = base - (x_raw << 3);

    call_sprite_setPositionForIdRange3_8119854(adj, 0x58, 0);

    /* Copy sub-id to the "previous" slot at +0xF */
    ST8(obj_ptr + 0xF, LD8(obj_ptr + 0xE));

    u8 cur_type = LD8(obj_ptr + 0xE);
    u16 cur_x   = LD16(obj_ptr + 0x18);
    u16 tgt_x   = LD16(obj_ptr + 0x1A);
    s32 diff    = cur_x - tgt_x;
    u8 flag;

    if (cur_type == 0) {
        /* Moving left: flip to 1 only when x > target and x >= 11 */
        flag = (diff > 0 && cur_x >= 0xB) ? 1 : 0;
    } else {
        /* Moving right: flip to 0 only when x < target and x <= 19 */
        flag = (diff < 0 && cur_x <= 0x13) ? 0 : 1;
    }

    ST8(obj_ptr + 0xE, flag);
}

Next sprite_battleUpdatePosAndFlipSide_8134138(void) {
    update_battle_sprite_pos(R7);
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD9C_on_eTextScript2028A20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* chatbox_runScript_803FD9C has no typed interface, so its results are named by position. */
typedef struct { u32 out0, out1, out2, out3, out4, out5, out6, out7; bool zero, negative, carry, overflow; } call_chatbox_runScript_803FD9C_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result call_chatbox_runScript_803FD9C(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_runScript_803FD9C_on_eTextScript2028A20: 08134190-081341A0 THUMB, bn6f asm36.s:8603.
 * Runs the eTextScript2028A20 archive's script at index scriptIdx by tail-forwarding
 * to chatbox_runScript_803FD9C. Callee's results and flags are left in place by the wrapper. */
static void run_eTextScript2028A20_script(u32 scriptIdx, u32 extra_arg_first, u32 extra_arg_second) {
    call_chatbox_runScript_803FD9C(A_eTextScript2028A20, scriptIdx, extra_arg_first, extra_arg_second);
}

/* Thin adapter. The original's push {lr} / pop {pc} keeps the caller's return address,
 * so LR is saved before the call and restored before returning. */
Next chatbox_runScript_803FD9C_on_eTextScript2028A20(void) {
    u32 return_addr = LR;
    run_eTextScript2028A20_script(R0, R4, R5);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuRenderFolderAndChips_81341A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_battle_drawChipSelectFighterNames_81200EC_result_battleObject_submenuRenderFolderAndChips_81341A0;
/* register form: generated wrapper: battle_drawChipSelectFighterNames_81200EC has no typed C interface yet */
static inline call_battle_drawChipSelectFighterNames_81200EC_result_battleObject_submenuRenderFolderAndChips_81341A0 call_battle_drawChipSelectFighterNames_81200EC_battleObject_submenuRenderFolderAndChips_81341A0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_drawChipSelectFighterNames_81200EC);
    return (call_battle_drawChipSelectFighterNames_81200EC_result_battleObject_submenuRenderFolderAndChips_81341A0){ R7 };
}

typedef struct { u32 r3, r6, r7; } call_CopyBackgroundTiles_result_battleObject_submenuRenderFolderAndChips_81341A0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battleObject_submenuRenderFolderAndChips_81341A0 call_CopyBackgroundTiles_battleObject_submenuRenderFolderAndChips_81341A0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battleObject_submenuRenderFolderAndChips_81341A0){ R3, R6, R7 };
}

typedef struct { u32 r7; } call_battle_loadFolderChipGfx_8120390_result_battleObject_submenuRenderFolderAndChips_81341A0;
/* register form: generated wrapper: battle_loadFolderChipGfx_8120390 has no typed C interface yet */
static inline call_battle_loadFolderChipGfx_8120390_result_battleObject_submenuRenderFolderAndChips_81341A0 call_battle_loadFolderChipGfx_8120390_battleObject_submenuRenderFolderAndChips_81341A0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_loadFolderChipGfx_8120390);
    return (call_battle_loadFolderChipGfx_8120390_result_battleObject_submenuRenderFolderAndChips_81341A0){ R7 };
}

void build_chip_slot_list(u32 entry_index, u32 entry_base, u32 out_list, u32 slot_base, u32 count);
/* generated wrapper: battle_buildChipFolderOamPack_81203E4 calls its typed function build_chip_slot_list directly (C values, no guest registers) */
static inline void call_battle_buildChipFolderOamPack_81203E4_battleObject_submenuRenderFolderAndChips_81341A0(u32 entry_index, u32 entry_base, u32 out_list, u32 slot_base, u32 unused_r4, u32 count) {
    build_chip_slot_list(entry_index, entry_base, out_list, slot_base, count);
}

typedef struct { u32 r7; } call_battle_loadChipIconSlots_8120458_result_battleObject_submenuRenderFolderAndChips_81341A0;
/* register form: generated wrapper: battle_loadChipIconSlots_8120458 has no typed C interface yet */
static inline call_battle_loadChipIconSlots_8120458_result_battleObject_submenuRenderFolderAndChips_81341A0 call_battle_loadChipIconSlots_8120458_battleObject_submenuRenderFolderAndChips_81341A0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_loadChipIconSlots_8120458);
    return (call_battle_loadChipIconSlots_8120458_result_battleObject_submenuRenderFolderAndChips_81341A0){ R7 };
}

typedef struct { u32 r7; } call_battle_fillChipPackEntries_81204C4_result_battleObject_submenuRenderFolderAndChips_81341A0;
/* register form: generated wrapper: battle_fillChipPackEntries_81204C4 has no typed C interface yet */
static inline call_battle_fillChipPackEntries_81204C4_result_battleObject_submenuRenderFolderAndChips_81341A0 call_battle_fillChipPackEntries_81204C4_battleObject_submenuRenderFolderAndChips_81341A0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_fillChipPackEntries_81204C4);
    return (call_battle_fillChipPackEntries_81204C4_result_battleObject_submenuRenderFolderAndChips_81341A0){ R7 };
}

typedef struct { u32 r2, r6, r7; bool c, v; } call_call_sub_3005EBA_result_battleObject_submenuRenderFolderAndChips_81341A0;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_battleObject_submenuRenderFolderAndChips_81341A0 call_call_sub_3005EBA_battleObject_submenuRenderFolderAndChips_81341A0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_battleObject_submenuRenderFolderAndChips_81341A0){ R2, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Submenu object fields */
#define SUBMENU_SLIDE       0x18   /* s16: how many tile columns the panel has slid left */
#define SUBMENU_PREV_SLIDE  0x1A   /* s16: slide amount to erase the old picture from */
#define SUBMENU_LIST_POS    0x24   /* u16: position in the chip list */

#define LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0     7            /* chip rows shown at once */
#define PANEL_BLOCK   2            /* background tile block the panel is drawn on */
#define PANEL_TOP_battleObject_submenuRenderFolderAndChips_81341A0     4
#define PANEL_HEIGHT_battleObject_submenuRenderFolderAndChips_81341A0  0xE

/* Copy one vertical strip of the panel to the background, shifted by the slide amount. */
static void draw_panel_strip(u32 submenu, s32 homeColumn, u32 tileIds, u32 width) {
    s32 slide = LDS16(submenu + SUBMENU_SLIDE);

    call_CopyBackgroundTiles_battleObject_submenuRenderFolderAndChips_81341A0(homeColumn - slide, PANEL_TOP_battleObject_submenuRenderFolderAndChips_81341A0, PANEL_BLOCK,
                             tileIds, width, PANEL_HEIGHT_battleObject_submenuRenderFolderAndChips_81341A0);
}

/* Blank the columns uncovered at the left edge when the panel moves back right.
 * The area is clipped at the left side of the screen. */
static void clear_left_of_panel(s32 homeColumn, s32 slide, s32 width, u32 top, u32 height) {
    s32 column = homeColumn - slide - width;

    if (column < 0) {
        width += column;
        if (width < 0)
            return;
        column = 0;
    }
    call_call_sub_3005EBA_battleObject_submenuRenderFolderAndChips_81341A0(column, top, PANEL_BLOCK, 0, width, height);
}

/* Build the chip folder submenu's tiles, draw each strip at its sliding position,
 * then erase whatever the panel no longer covers. */
static void render_folder_and_chips(u32 submenu) {
    /* fighter names */
    call_battle_drawChipSelectFighterNames_81200EC_battleObject_submenuRenderFolderAndChips_81341A0(
        LD16(submenu + SUBMENU_LIST_POS), A_word_202A020, A_unk_2034458, 0xB, LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, 0xF, A_unk_2034458, 8);

    /* chip graphics */
    call_battle_loadFolderChipGfx_8120390_battleObject_submenuRenderFolderAndChips_81341A0(
        LD16(submenu + SUBMENU_LIST_POS), A_word_202A020, A_submenuChipPanelTileIds,
        A_byte_813317C, 0x6007200, LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, 0xD, A_submenuChipPanelTileIds, 2);

    call_battle_buildChipFolderOamPack_81203E4_battleObject_submenuRenderFolderAndChips_81341A0(
        LD16(submenu + SUBMENU_LIST_POS), A_word_202A020, A_chipFolderPageTileIds,
        0xA35C, 0x6006B80, LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, 0x17, A_chipFolderPageTileIds, 2);

    /* chip icons */
    call_battle_loadChipIconSlots_8120458_battleObject_submenuRenderFolderAndChips_81341A0(
        LD16(submenu + SUBMENU_LIST_POS), A_word_202A020, A_unk_20345A8, 0xB216, LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, 0x19, A_unk_20345A8, 1);

    call_battle_fillChipPackEntries_81204C4_battleObject_submenuRenderFolderAndChips_81341A0(
        LD16(submenu + SUBMENU_LIST_POS), A_word_202A020, A_unk_20345C4, 0x934F, LIST_ROWS_battleObject_submenuRenderFolderAndChips_81341A0);
    draw_panel_strip(submenu, 0x1A, A_unk_20345C4, 2);

    s32 slide = LDS16(submenu + SUBMENU_SLIDE);
    s32 prevSlide = LDS16(submenu + SUBMENU_PREV_SLIDE);

    if (slide >= prevSlide) {
        /* moved left (or not at all): blank the columns uncovered on the right */
        s32 column = 0x1C - slide;

        if (column >= 0)
            call_call_sub_3005EBA_battleObject_submenuRenderFolderAndChips_81341A0(column, 2, PANEL_BLOCK, 0,
                                  slide - prevSlide, 0x10);
    } else {
        /* moved right: blank the columns uncovered on the left, in two parts */
        s32 distance = prevSlide - slide;

        clear_left_of_panel(0xB, slide, distance, 2, 2);
        clear_left_of_panel(0xD, slide, distance, PANEL_TOP_battleObject_submenuRenderFolderAndChips_81341A0, PANEL_HEIGHT_battleObject_submenuRenderFolderAndChips_81341A0);
    }
}

/* register form: r4 and r5 must come back unchanged, but the callee wrappers load both
 * with their arguments, so the adapter saves and restores them. */
/* battleObject_submenuRenderFolderAndChips_81341A0(r5 = submenu object) -> r5 unchanged */
Next battleObject_submenuRenderFolderAndChips_81341A0(void) {
    u32 savedR4 = R4;
    u32 submenu = R5;

    render_folder_and_chips(submenu);
    R4 = savedR4;
    R5 = submenu;
    RETURN_TO_CALLER();
}

/* ── battleObject_drawFolderEditScreenGfx_8134310 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_battle_drawChipSelectFighterNames_81200EC_result;
/* register form: generated wrapper: battle_drawChipSelectFighterNames_81200EC has no typed C interface yet */
static inline call_battle_drawChipSelectFighterNames_81200EC_result call_battle_drawChipSelectFighterNames_81200EC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_drawChipSelectFighterNames_81200EC);
    return (call_battle_drawChipSelectFighterNames_81200EC_result){ R7 };
}

typedef struct { u32 r6, r7; } call_CopyBackgroundTiles_result_battleObject_drawFolderEditScreenGfx_8134310;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battleObject_drawFolderEditScreenGfx_8134310 call_CopyBackgroundTiles_battleObject_drawFolderEditScreenGfx_8134310(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battleObject_drawFolderEditScreenGfx_8134310){ R6, R7 };
}

typedef struct { u32 r7; } call_battle_loadFolderChipGfx_8120390_result;
/* register form: generated wrapper: battle_loadFolderChipGfx_8120390 has no typed C interface yet */
static inline call_battle_loadFolderChipGfx_8120390_result call_battle_loadFolderChipGfx_8120390(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_loadFolderChipGfx_8120390);
    return (call_battle_loadFolderChipGfx_8120390_result){ R7 };
}

void build_chip_slot_list(u32 entry_index, u32 entry_base, u32 out_list, u32 slot_base, u32 count);
/* generated wrapper: battle_buildChipFolderOamPack_81203E4 calls its typed function build_chip_slot_list directly (C values, no guest registers) */
static inline void call_battle_buildChipFolderOamPack_81203E4(u32 entry_index, u32 entry_base, u32 out_list, u32 slot_base, u32 unused_r4, u32 count) {
    build_chip_slot_list(entry_index, entry_base, out_list, slot_base, count);
}

typedef struct { u32 r7; } call_battle_loadChipIconSlots_8120458_result;
/* register form: generated wrapper: battle_loadChipIconSlots_8120458 has no typed C interface yet */
static inline call_battle_loadChipIconSlots_8120458_result call_battle_loadChipIconSlots_8120458(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_loadChipIconSlots_8120458);
    return (call_battle_loadChipIconSlots_8120458_result){ R7 };
}

typedef struct { u32 r7; } call_battle_fillChipPackEntries_81204C4_result;
/* register form: generated wrapper: battle_fillChipPackEntries_81204C4 has no typed C interface yet */
static inline call_battle_fillChipPackEntries_81204C4_result call_battle_fillChipPackEntries_81204C4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_fillChipPackEntries_81204C4);
    return (call_battle_fillChipPackEntries_81204C4_result){ R7 };
}

void decode_panels(u32 first, u32 table_base, u32 dst, u32 src_base, u32 count);
/* generated wrapper: battle_decodePanelTiles_8120618 calls its typed function decode_panels directly (C values, no guest registers) */
static inline void call_sub_8120618(u32 first, u32 table_base, u32 dst, u32 src_base, u32 count) {
    decode_panels(first, table_base, dst, src_base, count);
}

typedef struct { bool c, v; } call_call_sub_3005EBA_result;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result call_call_sub_3005EBA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the folder edit screen object */
#define FOLDER_SCROLL_X       0x18  /* s16: current horizontal scroll, in tiles */
#define FOLDER_PREV_SCROLL_X  0x1A  /* s16: scroll the columns are compared against to clear leftovers */
#define FOLDER_LIST_TOP       0x2E  /* u16: chip list position passed to the row builders */

enum {
    LIST_ROWS = 7,            /* chip rows shown at once */
    PANEL_TOP = 4,            /* tile row where the list starts */
    PANEL_HEIGHT = 14,        /* two tiles per chip row */
    PANEL_TILE_BLOCK = 2
};

/* Copy one column group of the chip list to the background, shifted left by the scroll. */
static void copy_list_column(u32 object, u32 base_x, u32 tile_ids, u32 width) {
    u32 x = base_x - LDS16(object + FOLDER_SCROLL_X);

    call_CopyBackgroundTiles_battleObject_drawFolderEditScreenGfx_8134310(x, PANEL_TOP, PANEL_TILE_BLOCK, tile_ids, width, PANEL_HEIGHT);
}

/* Fill a vertical strip of the list area with tile 0. */
static void clear_list_strip(s32 x, s32 width) {
    call_call_sub_3005EBA(x, PANEL_TOP, PANEL_TILE_BLOCK, 0, width, PANEL_HEIGHT);
}

/* Clear the columns that the list has scrolled away from. */
static void clear_scrolled_columns(u32 object) {
    s32 scroll = LDS16(object + FOLDER_SCROLL_X);
    s32 delta = scroll - LDS16(object + FOLDER_PREV_SCROLL_X);

    if (delta >= 0) {
        /* clear to the right of the list */
        s32 x = 0x30 - scroll;
        if (x >= 0)
            clear_list_strip(x, delta);
    } else {
        /* clear to the left of the list, clipped at column 0 */
        s32 width = -delta;
        s32 x = 0x1F - scroll - width;
        if (x < 0) {
            width += x;
            if (width < 0)
                return;
            x = 0;
        }
        clear_list_strip(x, width);
    }
}

/* Build and draw every column of the folder edit screen's chip list. */
static void draw_folder_edit_screen(u32 object) {
    /* chip names */
    call_battle_drawChipSelectFighterNames_81200EC(
        LD16(object + FOLDER_LIST_TOP), A_unk_202A3E0, A_eTileIds20345FC, 0xB, LIST_ROWS);
    copy_list_column(object, 0x21, A_eTileIds20345FC, 8);

    /* chip graphics */
    call_battle_loadFolderChipGfx_8120390(
        LD16(object + FOLDER_LIST_TOP), A_unk_202A3E0, A_eTileIds20346DC,
        A_byte_81331B4, 0x6007600, LIST_ROWS);
    copy_list_column(object, 0x1F, A_eTileIds20346DC, 2);

    call_battle_buildChipFolderOamPack_81203E4(
        LD16(object + FOLDER_LIST_TOP), A_unk_202A3E0, A_eTileIds2034714,
        (0xA << 12) | 0x35C, 0x6006B80, LIST_ROWS);
    copy_list_column(object, 0x29, A_eTileIds2034714, 2);

    call_battle_loadChipIconSlots_8120458(
        LD16(object + FOLDER_LIST_TOP), A_unk_202A3E0, A_eTileIds203474C,
        (0xB << 12) | 0x216, LIST_ROWS);
    copy_list_column(object, 0x2B, A_eTileIds203474C, 1);

    call_battle_fillChipPackEntries_81204C4(
        LD16(object + FOLDER_LIST_TOP), A_unk_202A3E0, A_eTileIds2034768,
        (9 << 12) | 0x34F, LIST_ROWS);
    copy_list_column(object, 0x2C, A_eTileIds2034768, 2);

    call_sub_8120618(
        LD16(object + FOLDER_LIST_TOP), A_unk_202A3E0, A_eTileIds20347A0,
        (0xB << 12) | 0x200, LIST_ROWS);
    copy_list_column(object, 0x2E, A_eTileIds20347A0, 2);

    clear_scrolled_columns(object);
}

/* battleObject_drawFolderEditScreenGfx_8134310(r5 = object); r4 and r5 are preserved */
Next battleObject_drawFolderEditScreenGfx_8134310(void) {
    u32 object = R5;
    u32 saved_r4 = R4;   /* the calls below load r4 and r5 with their own arguments */
    draw_folder_edit_screen(object);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── menu_drawSubmenuBox_8134490 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_submenu_isOpen_81355D8_result_menu_drawSubmenuBox_8134490;
/* register form: generated wrapper: submenu_isOpen_81355D8 has no typed C interface yet */
static inline call_submenu_isOpen_81355D8_result_menu_drawSubmenuBox_8134490 call_submenu_isOpen_81355D8_menu_drawSubmenuBox_8134490(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return (call_submenu_isOpen_81355D8_result_menu_drawSubmenuBox_8134490){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r7; } call_chatbox_initFolderNameDisplayBuffer_81202FC_result;
/* register form: generated wrapper: chatbox_initFolderNameDisplayBuffer_81202FC has no typed C interface yet */
static inline call_chatbox_initFolderNameDisplayBuffer_81202FC_result call_chatbox_initFolderNameDisplayBuffer_81202FC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(chatbox_initFolderNameDisplayBuffer_81202FC);
    return (call_chatbox_initFolderNameDisplayBuffer_81202FC_result){ R7 };
}

typedef struct { u32 r7; } call_sub_8120348_result;
/* register form: generated wrapper: chatbox_fillBlankRowsAndExpandText_8120348 has no typed C interface yet */
static inline call_sub_8120348_result call_sub_8120348(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(chatbox_fillBlankRowsAndExpandText_8120348);
    return (call_sub_8120348_result){ R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_CopyBackgroundTiles_result_menu_drawSubmenuBox_8134490;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_menu_drawSubmenuBox_8134490 call_CopyBackgroundTiles_menu_drawSubmenuBox_8134490(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_menu_drawSubmenuBox_8134490){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_menu_drawSubmenuBox_8134490;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_menu_drawSubmenuBox_8134490 call_GetCurPETNavi_menu_drawSubmenuBox_8134490(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_menu_drawSubmenuBox_8134490){ R0, R3 };
}

typedef struct { u32 r0; } call_GetCurPETNaviStatsByte_result;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result call_GetCurPETNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result){ R0 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battleObject_drawIndicatorOrStatusIcon_812053C_result;
/* register form: generated wrapper: battleObject_drawIndicatorOrStatusIcon_812053C has no typed C interface yet */
static inline call_battleObject_drawIndicatorOrStatusIcon_812053C_result call_battleObject_drawIndicatorOrStatusIcon_812053C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleObject_drawIndicatorOrStatusIcon_812053C);
    return (call_battleObject_drawIndicatorOrStatusIcon_812053C_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draws the submenu box for one battle object. battle_object is the pointer the
 * original keeps in r7 (copied from r5 on entry). It is re-read from memory at each
 * use, as the original does, and is never replaced by a callee's result. */
static void draw_submenu_box(u32 battle_object) {
    s32 column;
    u32 status_value;

    /* Header box: an open submenu shows the chatbox text, a closed one uses the byte at +0xC */
    if (!call_submenu_isOpen_81355D8_menu_drawSubmenuBox_8134490().z) {
        call_chatbox_initFolderNameDisplayBuffer_81202FC(7, A_unk_20347D8, 0xB, 1, 0xF);
    } else {
        call_sub_8120348(LD8(battle_object + 0xC), A_unk_20347D8, 0xB, 1, 0xF);
    }

    /* Top tile block, placed by the column stored at +0x18 */
    column = LDS16(battle_object + 0x18);
    call_CopyBackgroundTiles_menu_drawSubmenuBox_8134490(0xB - column, 2, 2, A_unk_20347D8, 0xF, 2);

    /* Bottom text block and its tiles */
    call_chatbox_initFolderNameDisplayBuffer_81202FC(0xA, A_unk_2034814, 0xB, 0xC, 0x14);
    column = LDS16(battle_object + 0x18);
    call_CopyBackgroundTiles_menu_drawSubmenuBox_8134490(0x1F - column, 2, 2, A_unk_2034814, 0x14, 2);

    /* Status value: 0x1E while the submenu is open, otherwise the PET navi's stat byte */
    if (call_submenu_isOpen_81355D8_menu_drawSubmenuBox_8134490().z) {
        status_value = call_GetCurPETNaviStatsByte(call_GetCurPETNavi_menu_drawSubmenuBox_8134490().r0, 9).r0;
    } else {
        status_value = 0x1E;
    }

    /* Indicator icon; its horizontal offset comes from the column (re-read after the calls above) */
    column = LDS16(battle_object + 0x18);
    call_battleObject_drawIndicatorOrStatusIcon_812053C(
        status_value, 0x8160, 0xC20016 - (column << 19));
}

/* menu_drawSubmenuBox_8134490: r5 = battle object pointer.
 * The wrappers overwrite r4-r7 as argument and result registers, so the entry values
 * are restored here, as the original's pop does. r0-r3 and the flags are left by the
 * final indicator call, which is the last call in draw_submenu_box. */
Next menu_drawSubmenuBox_8134490(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    draw_submenu_box(entry_r5);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── object_resolveTableEntryByIndex_8134538 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value_a, value_b, value_c, value_d; bool c, v; } call_object_resolveTableEntry_8134558_result;
/* register form: generated wrapper: object_resolveTableEntry_8134558 has no typed C interface yet */
static inline call_object_resolveTableEntry_8134558_result call_object_resolveTableEntry_8134558(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_resolveTableEntry_8134558);
    return (call_object_resolveTableEntry_8134558_result){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fixed arguments of the table-entry lookup. The symbols database names the
 * table index and sub-identifier; the meaning of the last two is not yet known. */
enum {
    ENTRY_TABLE_INDEX = 0xE2,
    ENTRY_SUB_ID = 0x1C,
    ENTRY_LOOKUP_ARG_B = 0x1E,
    ENTRY_LOOKUP_ARG_C = 0x24,
};

/* Callee results: the four values the table-entry resolver leaves behind. */
typedef struct {
    u32 value_a, value_b, value_c, value_d;
} object_resolve_regs;

/* Resolve the table entry for the fixed table index and sub-identifier.
 * The object is passed through to the resolver unchanged. */
static object_resolve_regs resolve_table_entry_by_index(u32 object) {
    call_object_resolveTableEntry_8134558_result res =
        call_object_resolveTableEntry_8134558(ENTRY_TABLE_INDEX, ENTRY_SUB_ID,
                                              ENTRY_LOOKUP_ARG_B, ENTRY_LOOKUP_ARG_C, object);
    object_resolve_regs out = { res.value_a, res.value_b, res.value_c, res.value_d };
    return out;
}

/* object_resolveTableEntryByIndex_8134538: inputs the object, outputs four values.
 * Flags and the scratch values are clobbered, so nothing else needs to be set. */
Next object_resolveTableEntryByIndex_8134538(void) {
    object_resolve_regs regs = resolve_table_entry_by_index(R5);
    R4 = regs.value_a;
    R5 = regs.value_b;
    R6 = regs.value_c;
    R7 = regs.value_d;
    RETURN_TO_CALLER();
}

/* ── object_resolveTableEntryWrapper_8134548 ── */
/* Fixed arguments of the lookup of a packed object ID. The callee's meaning:
 * table index, two attribute field offsets, and a sub-identifier. */
enum {
    ENTRY_LOOKUP_TABLE = 0x182,   /* table: entry table to look in */
    ENTRY_FIELD_A_OFFSET = 0x1C,  /* offset of the first 16-bit attribute */
    ENTRY_FIELD_B_OFFSET = 0x28,  /* offset of the second 16-bit attribute */
    ENTRY_SUB_ID_object_resolveTableEntryWrapper_8134548 = 0x2E,          /* sub-identifier of the entry */
};

/* register form: object_resolveTableEntry_8134558 has no typed C interface yet,
 * so it is called through its guest address. Returns the resolved value it leaves
 * in its first output. The other outputs and flags stay as the callee leaves them. */
static u32 call_object_resolveTableEntry(u32 table_entry_arg) {
    R0 = ENTRY_LOOKUP_TABLE;
    R1 = ENTRY_FIELD_A_OFFSET;
    R2 = ENTRY_FIELD_B_OFFSET;
    R3 = ENTRY_SUB_ID_object_resolveTableEntryWrapper_8134548;
    R5 = table_entry_arg;
    GUEST_CALL(object_resolveTableEntry_8134558);
    return R0;
}

/* object_resolveTableEntryWrapper_8134548: looks up the packed object ID with the
 * fixed table and field arguments, passing the caller's entry argument through.
 * Returns the resolved value. */
static u32 resolve_table_entry_fixed_args(u32 table_entry_arg) {
    return call_object_resolveTableEntry(table_entry_arg);
}

Next object_resolveTableEntryWrapper_8134548(void) {
    R0 = resolve_table_entry_fixed_args(R5);
    RETURN_TO_CALLER();
}

/* ── object_resolveTableEntry_8134558 ── */
/* Lookup constants baked into the original via literal-pool loads. */
#define LOOKUP_TYPE       0x20002   /* passed as r1 to object_computeAndQueueOamEntry_811FA98 */
#define LOOKUP_FIELD_ID   0xC24C    /* passed as r6 to object_computeAndQueueOamEntry_811FA98 */
#define LOOKUP_COUNT      0x64      /* passed as r7 to object_computeAndQueueOamEntry_811FA98 */
#define ENTRY_STRIDE_FLD  0x18      /* s16 field in the table entry (stride in 8-byte units) */
#define ENTRY_TYPE_FLD    7         /* passed as r4 to object_computeAndQueueOamEntry_811FA98 */

/* register form: calls object_computeAndQueueOamEntry_811FA98 outside this file, which has no typed C interface yet.
 * Saves and restores r4-r7 so the outer function preserves them for its own callers
 * (the original does this via push/pop). */
static void call_811FA98(u32 arg0, u32 arg1, u32 arg2, u32 arg3,
                         u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = arg0; R1 = arg1; R2 = arg2; R3 = arg3;
    R4 = arg4; R5 = arg5; R6 = arg6; R7 = arg7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    R4 = saved4; R5 = saved5; R6 = saved6; R7 = saved7;
}

/* Compute an object-lookup id from a table entry base and index, load two attributes
 * from the entry, and delegate to object_computeAndQueueOamEntry_811FA98 to resolve or query the object.
 *
 * The id packs a row number (index minus stride × 8, scaled left by 16) with a
 * caller-supplied sub-identifier.  The two attribute values are unsigned half-words
 * read at offsets attr_a_off / attr_b_off inside the entry pointed to by table_ptr. */
static void lookup_object_entry(u32 index, u32 table_ptr,
                                u32 sub_id, u32 attr_a_off, u32 attr_b_off) {
    /* Read the per-entry stride (signed 16-bit) and scale by 8-byte entry size. */
    u32 stride_shifted = LDS16(table_ptr + ENTRY_STRIDE_FLD) << 3;

    /* id = ((index - stride*8) << 16) | sub_id */
    u32 obj_id = ((index - stride_shifted) << 16) | sub_id;

    /* Two unsigned attribute words at caller-chosen offsets within the entry. */
    u32 attr_a = LD16(table_ptr + attr_a_off);
    u32 attr_b = LD16(table_ptr + attr_b_off);

    call_811FA98(obj_id, LOOKUP_TYPE, attr_a, attr_b,
                 ENTRY_TYPE_FLD, table_ptr, LOOKUP_FIELD_ID, LOOKUP_COUNT);
}

/* object_resolveTableEntry_8134558(r0 = index, r1 = sub_id, r2 = attr_a_off, r3 = attr_b_off,
 *             r5 = entry pointer;  r4 r6 r7 lr preserved) */
Next object_resolveTableEntry_8134558(void) {
    lookup_object_entry(R0, R5, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── submenu_clearBgIfClosed_8134594 ── */
/* register form: calls submenu_isOpen_81355D8 outside this file, which has no typed C interface yet */
static bool submenu_is_open_sub_8134594(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return !ZERO_FLAG();          /* Z clear → R0 ≠ 0 → submenu is open */
}

/* register form: calls battleObject_updateShieldOrStatusEffect_813468C outside this file, which has no typed C interface yet.
 * Saves/restores R4 and R6 because the original push/pop hides the caller's register
 * modifications from the outer function's output contract. */
static void call_813468C_sub_8134594(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a6) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R0 = a0; R1 = a1; R2 = a2; R3 = a3; R4 = a4; R6 = a6;
    GUEST_CALL(battleObject_updateShieldOrStatusEffect_813468C);
    R4 = saved_r4; R6 = saved_r6;
}

/* Arguments for the submenu background clear. The values are the call's
 * arguments as the original passes them; their exact game meaning is not
 * confirmed yet, so the names describe their role in this call only. */
enum {
    SUBMENU_BG_CLEAR_TILE_ID   = 0xE7,  /* first argument: tile id */
    SUBMENU_BG_CLEAR_PARAM     = 0x16,  /* second argument */
    SUBMENU_BG_CLEAR_SIZE      = 0x10   /* fourth argument: size or count */
};

/* Clear the submenu background tile unless the submenu is already open. */
static void ensure_submenu_cleared(void) {
    if (submenu_is_open_sub_8134594())
        return;
    call_813468C_sub_8134594(
        SUBMENU_BG_CLEAR_TILE_ID,
        SUBMENU_BG_CLEAR_PARAM,
        0,
        SUBMENU_BG_CLEAR_SIZE,
        A_byte_81331EC,
        0);
}

/* submenu_clearBgIfClosed_8134594(): clears the submenu background tile if the submenu is not open. */
Next submenu_clearBgIfClosed_8134594(void) {
    ensure_submenu_cleared();
    RETURN_TO_CALLER();
}

/* ── battleObject_runBeastStatusEffect_81345B0 ── */
/* register form: calls battleObject_updateShieldOrStatusEffect_813468C outside this file, which has no typed C interface yet */
static void call_813468C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 ptr, u32 flag) {
    /* Original pushes {r4-r7} before this call and pops them after, so we save/restore. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = arg0; R1 = arg1; R2 = arg2; R3 = arg3; R4 = ptr; R6 = flag;
    GUEST_CALL(battleObject_updateShieldOrStatusEffect_813468C);
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
}

/* Fixed arguments of the beast status effect call, taken from the ROM table.
 * Only the effect id is known to be the beast status effect; the other values have no name yet. */
enum {
    BEAST_STATUS_EFFECT_ID = 0xF3,      /* effect id: beast status */
    BEAST_STATUS_PARAM_1 = 0x16,        /* effect parameter 1 (meaning not yet known) */
    BEAST_STATUS_PARAM_3 = 0x11,        /* effect parameter 3 (meaning not yet known) */
    BEAST_STATUS_FLAG = 0x10000000      /* effect flag (meaning not yet known) */
};

/* Apply the beast status effect overlay to the active battle object, using the fixed
 * effect id, parameters and flag from the ROM table at byte_81331EC.
 * The saved registers are restored by call_813468C. */
static void invoke_813468C(void) {
    call_813468C(BEAST_STATUS_EFFECT_ID,
                 BEAST_STATUS_PARAM_1,
                 0,
                 BEAST_STATUS_PARAM_3,
                 A_byte_81331EC,
                 BEAST_STATUS_FLAG);
}

/* battleObject_runBeastStatusEffect_81345B0: run the beast status effect update with fixed arguments. */
Next battleObject_runBeastStatusEffect_81345B0(void) {
    invoke_813468C();
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionShieldOrStatusEffect_81345D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_updateShieldOrStatusEffect_813468C has no typed C interface yet */
static inline void call_battleObject_updateShieldOrStatusEffect_813468C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_updateShieldOrStatusEffect_813468C);
}

/* Parameters this action passes to the shared shield/status-effect update */
#define SHIELD_EFFECT_ARG0   0x5A
#define SHIELD_EFFECT_ARG1   0x20
#define SHIELD_EFFECT_ARG2   0x20
#define SHIELD_EFFECT_ARG3   0x12
#define SHIELD_EFFECT_FLAGS  0x40000000

/* Run the shield/status-effect action of a battle object, using this variant's
 * parameters and data table. */
static void run_shield_or_status_effect_action(u32 object) {
    call_battleObject_updateShieldOrStatusEffect_813468C(
        SHIELD_EFFECT_ARG0,
        SHIELD_EFFECT_ARG1,
        SHIELD_EFFECT_ARG2,
        SHIELD_EFFECT_ARG3,
        A_byte_81331F4,
        object,
        SHIELD_EFFECT_FLAGS);
}

/* battleObject_runActionShieldOrStatusEffect_81345D4(r5 = battle object)
 * r4-r7 are preserved for the caller. */
Next battleObject_runActionShieldOrStatusEffect_81345D4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_shield_or_status_effect_action(saved_r5);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFixedArgEffect_wrapper_81345E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first, second, third; } call_battleObject_updateShieldOrStatusEffect_813468C_result;
/* register form: generated wrapper: battleObject_updateShieldOrStatusEffect_813468C has no typed C interface yet */
static inline call_battleObject_updateShieldOrStatusEffect_813468C_result call_battleObject_updateShieldOrStatusEffect_813468C_battle_spawnFixedArgEffect_wrapper_81345E8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_updateShieldOrStatusEffect_813468C);
    return (call_battleObject_updateShieldOrStatusEffect_813468C_result){ R1, R2, R3 };
}

/* Fixed spawn position (x, y), the two effect parameters and the flag word passed with this effect.
 * The effect parameters are not named in the game data yet (42 and 19 in the summary). */
enum {
    EFFECT_SPAWN_X = 0xF0,
    EFFECT_SPAWN_Y = 0x20,
    EFFECT_PARAM_FIRST = 0x2A,
    EFFECT_PARAM_SECOND = 0x13,
    EFFECT_FLAG_BIT30 = 0x40000000,
};

/* Result of battle_spawnFixedArgEffect_wrapper: the callee's three results, plus the
 * three values the caller keeps, which the original restores from its stack pop. */
typedef struct {
    u32 first, second, third;
    u32 kept_a, kept_b, kept_c;
} spawn_fixed_arg_result;

/* Spawn the fixed-argument battle effect. Calls the shield/status-effect updater with
 * the fixed spawn position and parameters, the effect table byte_81331F4, the
 * caller's effect context, and the flag word. The three kept values are passed in and
 * returned unchanged; only the callee's three results are new. The disassembly comment
 * on the flag literal reads 0, but the translation uses bit 30. Kept as before; verify
 * against the ROM. */
static spawn_fixed_arg_result battle_spawnFixedArgEffect_wrapper(u32 kept_a, u32 effect_context, u32 kept_c) {
    call_battleObject_updateShieldOrStatusEffect_813468C_result fx =
        call_battleObject_updateShieldOrStatusEffect_813468C_battle_spawnFixedArgEffect_wrapper_81345E8(
            EFFECT_SPAWN_X, EFFECT_SPAWN_Y,
            EFFECT_PARAM_FIRST, EFFECT_PARAM_SECOND,
            A_byte_81331F4, effect_context, EFFECT_FLAG_BIT30);

    spawn_fixed_arg_result out;
    out.first = fx.first;
    out.second = fx.second;
    out.third = fx.third;
    out.kept_a = kept_a;
    out.kept_b = effect_context;
    out.kept_c = kept_c;
    return out;
}

/* Entry point: the typed inputs come from the original's registers and the results go back to them. */
Next battle_spawnFixedArgEffect_wrapper_81345E8(void) {
    spawn_fixed_arg_result res = battle_spawnFixedArgEffect_wrapper(R4, R5, R6);
    R1 = res.first;
    R2 = res.second;
    R3 = res.third;
    R4 = res.kept_a;
    R5 = res.kept_b;
    R6 = res.kept_c;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyShieldStatusEffect_81345FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, out1, out2, out3; bool z, n, c, v; } call_sub_813468C_result;
/* register form: generated wrapper: battleObject_updateShieldOrStatusEffect_813468C has no typed C interface yet */
static inline call_sub_813468C_result call_sub_813468C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_updateShieldOrStatusEffect_813468C);
    return (call_sub_813468C_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fixed arguments of the shield/status effect update. The roles are not yet
 * known from the code, so they are named by position. */
enum {
    SHIELD_EFFECT_ARG_1 = 0x5A,
    SHIELD_EFFECT_ARG_2 = 0x20,
    SHIELD_EFFECT_ARG_3 = 0x20,
    SHIELD_EFFECT_ARG_4 = 0x13,
};

/* Flag word passed to the update: bit 30 set. */
static const u32 SHIELD_EFFECT_FLAG_WORD = 1u << 30;

/* battleObject_applyShieldStatusEffect_81345FC: fixed-argument front end for
 * battleObject_updateShieldOrStatusEffect_813468C.
 *
 * It calls the shield/status effect update with the same fixed argument
 * set, the data table byte_81331F4, the flag word above, and the caller's
 * sixth argument forwarded untouched. The results and condition flags the
 * caller sees afterwards are whatever the callee left behind.
 *
 * The caller's four saved values are kept aside across the call and handed
 * back afterwards, because the callee's arguments overwrite them. */

/* register form: the original's pop {r4-r7} restores the caller's r4-r7
 * after the call; typed C may not assign guest registers outside the
 * adapter, so the restoration has to be done here in register form. */
static void pop_saved_r4_to_r7(u32 saved_r4, u32 saved_r5, u32 saved_r6, u32 saved_r7) {
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

static void run_sub_81345FC_body(u32 caller_saved_a, u32 forwarded_arg, u32 caller_saved_b, u32 caller_saved_c) {
    /* call battleObject_updateShieldOrStatusEffect_813468C with the fixed argument set; its results and
     * condition flags are left as the callee leaves them, so nothing is copied here. */
    call_sub_813468C(
        SHIELD_EFFECT_ARG_1,
        SHIELD_EFFECT_ARG_2,
        SHIELD_EFFECT_ARG_3,
        SHIELD_EFFECT_ARG_4,
        A_byte_81331F4,       /* data table of the shield/status effect */
        forwarded_arg,        /* forwarded from the caller */
        SHIELD_EFFECT_FLAG_WORD);

    /* hand the caller's saved values back unchanged. */
    pop_saved_r4_to_r7(caller_saved_a, forwarded_arg, caller_saved_b, caller_saved_c);
}

/* battleObject_applyShieldStatusEffect_81345FC(r5 forwarded, r10 untouched) -> r0 r1 r2 r3 nz c v lr from the callee */
Next battleObject_applyShieldStatusEffect_81345FC(void) {
    run_sub_81345FC_body(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_queueOamPanelGrid_8134610 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_queueOamPanelGrid_8134610;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_queueOamPanelGrid_8134610 call_battleObject_queueOamFromTableRow_811FAF4_battleObject_queueOamPanelGrid_8134610(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_queueOamPanelGrid_8134610){ R0, R3, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r3; bool v; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueOamPanelGrid_8134610;
/* register form: generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 has no typed C interface yet */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueOamPanelGrid_8134610 call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_queueOamPanelGrid_8134610(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueOamPanelGrid_8134610){ R0, R1, R3, OVERFLOW_FLAG() };
}

#define PANEL_GRID_OAM_ATTR_BASE   0x20u        /* base X/size bits ORed into attr0/1 */
#define PANEL_GRID_ROW_STEP        0x10u        /* one grid row = 16 px */
#define PANEL_GRID_MAX_ROW         6
#define PANEL_GRID_OAM_ATTR2       0x20003u
#define PANEL_GRID_PALETTE_FLAG    0x80000000u  /* bit 31 ORed into the frame index */
#define PANEL_GRID_OAM_FLAGS       0x40000000u
#define PANEL_GRID_STATE_ALT_REF   2            /* state that measures from field 0x2E */

typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmp_a, cmp_b;   /* operands whose CMP yields the final C and V flags */
    u32 nz_value;       /* value the final N/Z flags reflect */
} PanelGridResult;

/* register form: the queueOamFromTableRow wrapper loads its r4 argument into the
 * guest r4, which the original saves with push {r4} and restores with pop {r4};
 * this puts the caller's value back after that call. */
static void restore_caller_r4(u32 value) {
    R4 = value;
}

/* Pick CMP operands that leave exactly the given carry / overflow flags. */
static void cmp_operands_for_cv(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry && !overflow)      { *a = 0;          *b = 0; }
    else if (!carry && !overflow){ *a = 0;          *b = 1; }
    else if (carry && overflow)  { *a = 0x80000000; *b = 1; }
    else                         { *a = 0;          *b = 0x80000000; }
}

/* Draw the panel grid sprite of a battle object: one row of a 7-row grid,
 * chosen from how far the object has travelled. Also steps the animation
 * nibble pair stored in byte 0x16 (low nibble = frame, high nibble = timer). */
static PanelGridResult queue_oam_panel_grid(u32 obj, u32 in_r1, u32 in_r2, u32 in_r3,
                                            u32 caller_r4, bool in_carry, bool in_overflow) {
    PanelGridResult res;

    /* Sprite not enabled: nothing drawn, C/V and r1-r3 untouched. */
    if (LD8(obj + 0x44) == 0) {
        res.r0 = 0;
        res.r1 = in_r1;
        res.r2 = in_r2;
        res.r3 = in_r3;
        cmp_operands_for_cv(in_carry, in_overflow, &res.cmp_a, &res.cmp_b);
        res.nz_value = 0;
        return res;
    }

    u32 state = LD32(obj + 0x40);
    u32 base_y = LD32(A_byte_813470C + state * 4);
    s32 offset = LDS16(obj + 0x18);
    u32 attr01 = (base_y - (offset << 3)) << 16;

    u32 travelled = LD16(obj + 0x3E) + LD16(obj + 0x3C);
    u32 reference = (state == PANEL_GRID_STATE_ALT_REF) ? LD16(obj + 0x2E) : LD16(obj + 0x24);
    u32 row = travelled - reference;

    res.r0 = attr01;
    res.r1 = PANEL_GRID_OAM_ATTR_BASE;
    res.r2 = row;
    res.r3 = state;

    /* Off the top of the grid. */
    if ((s32)row < 0) {
        res.cmp_a = travelled;
        res.cmp_b = reference;
        res.nz_value = row;
        return res;
    }
    /* Past the last row. */
    if ((s32)row > PANEL_GRID_MAX_ROW) {
        res.cmp_a = row;
        res.cmp_b = PANEL_GRID_MAX_ROW;
        res.nz_value = row - PANEL_GRID_MAX_ROW;
        return res;
    }

    attr01 |= PANEL_GRID_OAM_ATTR_BASE + row * PANEL_GRID_ROW_STEP;

    u32 anim = LD8(obj + 0x16);
    u32 frame = (anim & 0xF) | PANEL_GRID_PALETTE_FLAG;
    call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_queueOamPanelGrid_8134610 q =
        call_battleObject_queueOamFromTableRow_811FAF4_battleObject_queueOamPanelGrid_8134610(attr01, PANEL_GRID_OAM_ATTR2, frame,
                                                       A_byte_81331F4, PANEL_GRID_OAM_FLAGS);
    restore_caller_r4(caller_r4);
    u32 last_r3 = q.r3;

    /* Count the frame timer down; when it expires, advance to the next frame. */
    u32 timer = (anim >> 4) - 1;
    bool overflow = false;   /* the timer decrement never overflows */
    if (timer == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueOamPanelGrid_8134610 adv =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_queueOamPanelGrid_8134610(q.r0, A_dword_81331FC);
        ST8(obj + 0x16, adv.r0);
        timer = adv.r1;
        last_r3 = adv.r3;
        overflow = adv.v;
    }

    u32 packed = (LD8(obj + 0x16) & 0xF) | (timer << 4);
    ST8(obj + 0x16, packed);

    res.r0 = packed;
    res.r1 = timer << 4;
    res.r2 = 0xF;
    res.r3 = last_r3;
    cmp_operands_for_cv(((timer >> 28) & 1) != 0, overflow, &res.cmp_a, &res.cmp_b);
    res.nz_value = packed;
    return res;
}

/* battleObject_queueOamPanelGrid_8134610(r5 = battle object) -> r0-r3, flags */
Next battleObject_queueOamPanelGrid_8134610(void) {
    PanelGridResult res = queue_oam_panel_grid(R5, R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    SET_FLAGS_NZ(res.nz_value);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateShieldOrStatusEffect_813468C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result call_battleObject_queueOamFromTableRow_811FAF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result){ R0, R5, R6, R7 };
}

typedef struct { u32 r0, r1; bool v; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* register form: generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 has no typed C interface yet */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){ R0, R1, OVERFLOW_FLAG() };
}

#define SHIELD_OBJECT_HEIGHT_FIELD 0x18      /* s16 in the object, in units of 8 */
#define SHIELD_OAM_PARAMS          0x20003
#define SHIELD_FRAME_MASK          0xF       /* low nibble of the animation state byte */

typedef struct {
    u32 state;              /* new animation state byte (r0) */
    u32 shifted_timer;      /* new timer, shifted into the high nibble (r1) */
    u32 state_offset;       /* offset of the state byte in the object (r2) */
    u32 sprite_table;       /* caller's r4, preserved across the sprite queue call */
    u32 flag_a, flag_b;     /* addends that reproduce the final C and V flags */
} ShieldEffectUpdate;

/* Draw a battle object's shield / status effect sprite and tick its animation.
 * The state byte at object + state_offset holds the frame in its low nibble and
 * a countdown in its high nibble.  y_offset_field is the offset of an optional
 * u16 in the object that moves the sprite in steps of 16 (0 = none). */
static ShieldEffectUpdate update_shield_effect(u32 height, u32 base_position, u32 y_offset_field,
                                               u32 state_offset, u32 sprite_table, u32 object,
                                               u32 sprite_attr) {
    ShieldEffectUpdate result;

    /* Pack the sprite position: adjusted height on top, base position plus offset below */
    s32 object_height = LDS16(object + SHIELD_OBJECT_HEIGHT_FIELD);
    u32 upper = (height - (object_height << 3)) << 16;

    u32 extra = 0;
    if (y_offset_field != 0)
        extra = LD16(object + y_offset_field);
    u32 position = upper | (base_position + extra * 16);

    u32 state = LD8(object + state_offset);
    u32 drawn = call_battleObject_queueOamFromTableRow_811FAF4(
        position, SHIELD_OAM_PARAMS, state & SHIELD_FRAME_MASK, sprite_table, sprite_attr).r0;

    /* Count down; when the timer runs out, step to the next animation entry */
    u32 timer = (state >> 4) - 1;
    bool overflow = false;
    if (timer == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result next =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8(drawn, A_dword_81331FC);
        ST8(object + state_offset, next.r0);
        timer = next.r1;
        overflow = next.v;
    }

    /* Keep the frame nibble and store the new timer above it */
    u32 frame = LD8(object + state_offset) & SHIELD_FRAME_MASK;
    result.shifted_timer = timer << 4;
    result.state = frame | result.shifted_timer;
    result.state_offset = state_offset;
    result.sprite_table = sprite_table;
    ST8(object + state_offset, result.state);

    /* Callers see C from the timer shift and V from the countdown or the table advance */
    bool carry = (timer >> 28) & 1;
    if (carry && overflow) {
        result.flag_a = 0x80000000;
        result.flag_b = 0x80000000;
    } else if (carry) {
        result.flag_a = 0xFFFFFFFF;
        result.flag_b = 1;
    } else if (overflow) {
        result.flag_a = 0x7FFFFFFF;
        result.flag_b = 1;
    } else {
        result.flag_a = 0;
        result.flag_b = 0;
    }
    return result;
}

/* battleObject_updateShieldOrStatusEffect_813468C(r0 = height, r1 = base position,
 * r2 = y offset field, r3 = state byte offset, r4 = sprite table, r5 = object,
 * r6 = sprite attribute) */
Next battleObject_updateShieldOrStatusEffect_813468C(void) {
    ShieldEffectUpdate update = update_shield_effect(R0, R1, R2, R3, R4, R5, R6);
    R0 = update.state;
    R1 = update.shifted_timer;
    R2 = update.state_offset;
    R3 = SHIELD_FRAME_MASK, R4 = update.sprite_table;   /* r4 is preserved */
    SET_FLAGS_ADD(update.flag_a, update.flag_b);        /* C and V */
    SET_FLAGS_NZ(update.state);                         /* N and Z */
    RETURN_TO_CALLER();
}

/* ── copyBackgroundTiles_sub_813471C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* copyBackgroundTiles_sub_813471C: 0813471C-08134740 THUMB, bn6f asm36.s:9397 */

enum {
    SMALL_SOURCE_COLUMNS = 2,   /* narrow source rectangle */
    LARGE_SOURCE_COLUMNS = 0x15, /* wide source rectangle */
    SOURCE_ROWS = 2,
    TILE_BLOCK_INDEX = 0,
    DEST_TILE_X = 8,
    DEST_TILE_Y = 0x11
};

/* Copies the background tiles for an object into tile block 0. A non-zero
 * flag byte in the object selects the wide source rectangle. */
static void copy_background_tiles_813471C(BattleObject *object) {
    u32 columns = SMALL_SOURCE_COLUMNS;

    if (object->MoveSubState != 0)
        columns = LARGE_SOURCE_COLUMNS;

    call_CopyBackgroundTiles(columns, SOURCE_ROWS, TILE_BLOCK_INDEX, A_unk_203486C,
                             DEST_TILE_X, DEST_TILE_Y);
}

/* copyBackgroundTiles_sub_813471C(r5 = object) -> r5 (unchanged).
 * The callee overwrites r4 and r5 with its arguments, so both are restored. */
Next copyBackgroundTiles_sub_813471C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    copy_background_tiles_813471C(G(BattleObject, saved_r5));
    R5 = saved_r5;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuRenderAngerGauge_8134740 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_sub_811FAF4_result;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_sub_811FAF4_result call_sub_811FAF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_sub_811FAF4_result){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r3; } call_sub_8120CC8_result;
/* register form: generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 has no typed C interface yet */
static inline call_sub_8120CC8_result call_sub_8120CC8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    return (call_sub_8120CC8_result){ R0, R1, R3 };
}

/* Process one battle object's tile row and high-nibble animation counter.
 *
 * Chooses a mode mask from the palette-slot byte (obj+0xD), builds a tile
 * source descriptor from the X coordinate (obj+0x34), blits via battleObject_queueOamFromTableRow_811FAF4,
 * then decrements the animation counter stored in obj+0x15's upper nibble.
 * When the counter hits zero, battleObject_advanceAnimTableBy0xFF_8120CC8 supplies a new high-nibble value. */
static void process_object_tiles(u32 obj) {
    /* register form: the original's push {r4} / pop {r4} keeps the caller's
     * R4 intact across battleObject_queueOamFromTableRow_811FAF4 which overwrites R4; the generated wrapper
     * has no callee-preserved semantics, so save/restore explicitly. */
    u32 saved_r4 = R4;

    /* Mode: 0xC0000 when palette slot is zero, 0xA40000 otherwise. */
    u32 mode = (LD8(obj + 0xD) != 0) ? 0xA40000u : 0xC0000u;

    /* Tile-source = mode | (x * 0x10 + 0x20). */
    u32 tile_src = mode | ((u32)LD16(obj + 0x34) * 0x10u + 0x20u);

    /* Snapshot the state byte (high nibble = animation counter, low nibble = flag). */
    u32 orig_byte = LD8(obj + 0x15);

    /* Blit the tile row. */
    call_sub_811FAF4_result faf4 = call_sub_811FAF4(
        tile_src,
        2u,
        orig_byte & 0xFu,
        A_byte_81331F4,
        0x40000000u);

    /* Decrement the animation counter (high nibble of the saved state byte). */
    u32 counter = (orig_byte >> 4) - 1u;

    if (counter == 0u) {
        /* Counter reached 0: fetch a new value from battleObject_advanceAnimTableBy0xFF_8120CC8. */
        call_sub_8120CC8_result cc8 = call_sub_8120CC8(faf4.r0, A_dword_81331FC);
        ST8(obj + 0x15, (u8)cc8.r0);
        counter = cc8.r1;
    }

    /* Rebuild state byte: keep current low nibble, write shifted counter into upper nibble. */
    u32 cur_low = LD8(obj + 0x15) & 0xFu;
    ST8(obj + 0x15, (u8)(cur_low | (counter << 4)));

    R4 = saved_r4;
}

/* battleObject_submenuRenderAngerGauge_8134740(r5 = battle-object pointer) -> r5 preserved */
Next battleObject_submenuRenderAngerGauge_8134740(void) {
    u32 obj = R5;
    process_object_tiles(obj);
    R5 = obj;
    RETURN_TO_CALLER();
}

/* ── battleObject_selectAIDataHandler_81347A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_battleObject_selectAIDataHandler_81347A4;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_battleObject_selectAIDataHandler_81347A4 call_IsButtonPressed_battleObject_selectAIDataHandler_81347A4(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_battleObject_selectAIDataHandler_81347A4){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r10; } call_PlaySoundEffect_result_battleObject_selectAIDataHandler_81347A4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_selectAIDataHandler_81347A4 call_PlaySoundEffect_battleObject_selectAIDataHandler_81347A4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_selectAIDataHandler_81347A4){ R5, R10 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_fieldLockDispatch_8120018_result;
/* register form: generated wrapper: battle_fieldLockDispatch_8120018 has no typed C interface yet.
 * r4-r7 come back as they were (r5 as it comes out of the call stays in the result):
 * battleObject_selectAIDataHandler_81347A4, its only caller, pushes and pops r4-r7, and
 * this is the last call it makes; the routine the dispatch calls may change them */
static inline call_battle_fieldLockDispatch_8120018_result call_battle_fieldLockDispatch_8120018(u32 r0, u32 r1, u32 r2, u32 r3, u32 r8) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R8 = r8;
    GUEST_CALL(battle_fieldLockDispatch_8120018);
    call_battle_fieldLockDispatch_8120018_result out = { R5, R8, R9, R10, R11, R12 };
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return out;
}

/* Select-A AI data handler for the battle object.
 * When the A button is pressed: saves current selection indices into a stack
 * buffer, plays the confirm sound, updates the toolkit navigation byte,
 * dispatches a field-lock change, then scans up to 30 table entries to
 * resolve the saved indices back to loop positions.  Returns 1 (Z clear)
 * when A was pressed, 0 (Z set) otherwise. */

#define SEL_STRIDE      0x20
#define SEL_TABLE_COUNT 30

struct select_aid_result {
    u32 r8, r9, r10, r11, r12;
    u32 nz_val; /* 1 = A pressed, 0 = not */
};

/* Read the u32 at table_base + index * 32. */
static u32 sel_entry_battleObject_selectAIDataHandler_81347A4(u32 table_base, u32 index) {
    return LD32(table_base + index * SEL_STRIDE);
}

static struct select_aid_result select_aid_data(
        u32 r2_in, u32 r5_in,
        u32 r8_in, u32 r9_in, u32 r10_in, u32 r11_in, u32 r12_in) {

    struct select_aid_result out;
    out.r8 = r8_in; out.r9 = r9_in; out.r10 = r10_in;
    out.r11 = r11_in; out.r12 = r12_in;

    /* Exit early when the A button is not pressed (Z set from IsButtonPressed). */
    if (call_IsButtonPressed_battleObject_selectAIDataHandler_81347A4(JOYPAD_A).z) {
        out.nz_val = 0;
        return out;
    }

    /* ---- Save current selection indices to a 4-slot stack buffer ---- */
    /* register form: the buffer lives at the guest SP and its slots are
     * read back by address later in the function, exactly like the
     * original's str/ldr against SP. */
    SP -= 0x10;

    u32 r5 = r5_in;
    u32 alliance = LD8(r5 + 0xD);
    u32 sound_r2 = r2_in;

    if (alliance == 0) {
        u32 flags = LD32(r5 + 0x4C);
        u32 tbase = LD32(A_off_81348D4);
        if (flags & 0x01) {
            ST32(SP + 0x0, sel_entry_battleObject_selectAIDataHandler_81347A4(tbase, LD16(r5 + 0x1C)));
            sound_r2 = 0x20;
        }
        if (flags & 0x20) {
            ST32(SP + 0x8, sel_entry_battleObject_selectAIDataHandler_81347A4(tbase, LD32(r5 + 0x5C)));
            ST32(SP + 0xC, sel_entry_battleObject_selectAIDataHandler_81347A4(tbase, LD32(r5 + 0x60)));
            sound_r2 = 0x20;
        }
    }

    /* ---- Play the menu-select sound; callee may change r5 and r10 ---- */
    call_PlaySoundEffect_result_battleObject_selectAIDataHandler_81347A4 ps = call_PlaySoundEffect_battleObject_selectAIDataHandler_81347A4(SOUND_MENU_SELECT, sound_r2);
    r5 = ps.r5;
    u32 r10 = ps.r10;

    /* ---- Update the toolkit navigation byte and lock flag ---- */
    u8 alliance_now = LD8(r5 + 0xD);
    u32 toolkit = LD32(r10 + oToolkit_S2001c04_Ptr);
    u16 nav = (u16)LD16(r5 + 0x34);

    u32 prev_off, flag_off;
    if (alliance_now == 0) { prev_off = 0; flag_off = 1; }
    else                   { prev_off = 2; flag_off = 3; }

    u8 old_val = LD8(toolkit + prev_off);
    ST8(toolkit + prev_off, nav);

    if (nav != old_val) {
        /* Selection changed: map through lookup table, XOR 4. */
        u8 mapped = LD8(IWRAM_ROM(A_byte_30069A0) + nav);
        ST8(toolkit + flag_off, mapped ^ 4);
    } else {
        /* Same selection: toggle the lock bit. */
        ST8(toolkit + flag_off, LD8(toolkit + flag_off) ^ 4);
    }

    /* ---- Dispatch the field-lock change ---- */
    u32 table_ptr = LD32(A_off_81348D4 + alliance_now);
    u32 offset = alliance_now ? 0x28 : 0x1E;
    u16 field_val = LD16(r5 + offset);
    u32 r3 = LD8(toolkit + flag_off);

    call_battle_fieldLockDispatch_8120018_result fl =
        call_battle_fieldLockDispatch_8120018(table_ptr, field_val, nav, r3, r8_in);
    r5 = fl.r5;
    out.r8 = fl.r8; out.r9 = fl.r9; out.r10 = fl.r10;
    out.r11 = fl.r11; out.r12 = fl.r12;

    /* ---- Resolve saved indices: scan 30 entries back to loop positions ---- */
    /* Only runs when alliance (post-dispatch r5) is zero. */
    if (LD8(r5 + 0xD) == 0) {
        u32 flags = LD32(r5 + 0x4C);
        u32 tbase = LD32(A_off_81348D4);
        u32 resolved = 0; /* bitmask: bit 0=A, bit 1=B, bit 2=C */

        for (u32 i = 0; i < SEL_TABLE_COUNT; i++) {
            u32 val = sel_entry_battleObject_selectAIDataHandler_81347A4(tbase, i);

            /* A-index: gated by flag bit 0. */
            if ((flags & 0x01) && !(resolved & 0x01) && val == LD32(SP + 0x0)) {
                ST16(r5 + 0x1C, i);
                resolved |= 0x01;
                continue;
            }
            /* B and C are both gated by flag bit 5 (0x20). */
            if (!(flags & 0x20))
                continue;

            if (!(resolved & 0x02) && val == LD32(SP + 0x8)) {
                ST32(r5 + 0x5C, i);
                resolved |= 0x02;
                continue;
            }

            if (!(resolved & 0x04) && val == LD32(SP + 0xC)) {
                ST32(r5 + 0x60, i);
                resolved |= 0x04;
            }
        }
    }

    SP += 0x10; /* register form: matching the guest-SP buffer above */
    out.nz_val = 1;
    return out;
}

/* battleObject_selectAIDataHandler_81347A4(r2, r5, r8, r9, r10, r11, r12) -> nz r8-r12 */
Next battleObject_selectAIDataHandler_81347A4(void) {
    struct select_aid_result res = select_aid_data(R2, R5, R8, R9, R10, R11, R12);
    R8 = res.r8; R9 = res.r9; R10 = res.r10; R11 = res.r11; R12 = res.r12;
    SET_FLAGS_NZ(res.nz_val);
    RETURN_TO_CALLER();
}

/* ── battle_alignRowCheck_81348DC ── */
/* register form: calls battleObject_setFlags6Bit_81171F4 outside this file, which has no typed C interface yet */
static void call_set_valid_flag(u32 val, u32 flag_obj) {
    R0 = val;
    R1 = flag_obj;
    GUEST_CALL(battleObject_setFlags6Bit_81171F4);
}

/* register form: calls battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4 outside this file, which has no typed C interface yet */
static void call_move_position(u32 x, u32 y, u32 flag_obj, u32 threshold, u32 row_off) {
    u32 saved_r4 = R4;   /* preserve R4 across callee that may clobber it */
    R0 = x; R1 = y; R2 = flag_obj; R3 = threshold; R4 = row_off;
    GUEST_CALL(battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4);
    R4 = saved_r4;
}

/* battle_alignRowCheck_81348DC: position/row alignment check for a battle object.
 * gate bit-0 (obj+0x4C): 0 → early exit, 1 → verify diff is in [0, threshold]. */
static void battle_align_check(u32 obj, u32 row_off, u32 cur_x, u32 cur_y,
                               u32 flag_obj, u32 threshold) {
    u32 gate = LD32(obj + 0x4C);

    if (!(gate & 1)) {
        /* register form: early-exit path has no callee; MOVS/TST set R0, R1, flags directly */
        R0 = 1;
        R1 = gate;
        SET_FLAGS_NZ(gate & 1);
        return;
    }

    s32 scroll = (s32)LDS16(obj + 0x18);
    u32 adj_x  = cur_x - (u32)(scroll << 3);

    u32 row_top = LD16(obj + 0x1C);
    u32 row_idx = LD16(obj + row_off);
    s32 diff    = (s32)(row_top - row_idx);

    if (diff < 0 || diff > (s32)threshold) {
        call_set_valid_flag(1, flag_obj);
        return;
    }

    u32 adj_y = cur_y + ((u32)diff << 4);
    call_move_position(adj_x, adj_y, flag_obj, threshold, row_off);
    call_set_valid_flag(0, flag_obj);
}

/* battle_alignRowCheck_81348DC(r0=row_off r1=cur_x r2=cur_y r3=flag_obj r4=threshold r5=obj) */
Next battle_alignRowCheck_81348DC(void) {
    battle_align_check(R5, R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battle_aiCheckPanelRangeAndDoAttack_8134930 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_battleObject_setFlags6Bit_81171F4_result;
/* register form: generated wrapper: battleObject_setFlags6Bit_81171F4 has no typed C interface yet */
static inline call_battleObject_setFlags6Bit_81171F4_result call_battleObject_setFlags6Bit_81171F4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setFlags6Bit_81171F4);
    return (call_battleObject_setFlags6Bit_81171F4_result){ R2 };
}

typedef struct { u32 r5; } call_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4_result;
/* register form: generated wrapper: battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4 has no typed C interface yet */
static inline call_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4_result call_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4);
    return (call_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4_result){ R5 };
}

/* Result of the panel check: the r2 and r5 values the original leaves behind. */
typedef struct {
    u32 r2;
    u32 r5;
} AiPanelResult;

/* Check whether the object's panel slot (selected by index) is active and whether
 * the object's cell position lies within maxRange of the target. If it does, the
 * object is placed at the target and the attack is armed; otherwise the attack flag
 * is set. Mutable object fields are read from `obj` (the r5 base).
 *   cellPosOffset: halfword field offset of the object's cell position
 *   targetX, targetY: target coordinates (x is scaled and offset into the sprite origin)
 *   index: slot index (selects the flag bit and the position field)
 *   maxRange: caller's r4, the allowed distance
 *   attackParam: caller's r7, passed to the attack helpers */
static AiPanelResult ai_checkPanelRangeAndAttack(u32 cellPosOffset, u32 targetX, u32 targetY,
                                                 u32 index, u32 maxRange, u32 obj,
                                                 u32 attackParam) {
    AiPanelResult res;
    u32 offset = index << 2;
    u32 slotMask = LD32(A_byte_8134994 + offset);
    u32 slotPosField;
    u32 panelValue;
    u32 cellPos;
    u32 diff;
    u32 ownerX;
    u32 spriteX;
    u32 spriteY;

    /* Without the slot's bit set, nothing happens; r2 keeps the slot offset. */
    res.r2 = offset;
    res.r5 = obj;
    if ((LD32(obj + 0x4C) & slotMask) == 0)
        return res;

    slotPosField = LD32(A_off_81349A0 + offset);
    panelValue = LD32(obj + slotPosField);
    cellPos = LD16(obj + cellPosOffset);
    diff = panelValue - cellPos;

    /* Out of range (below the cell, or too far): arm the attack flag and stop. */
    if ((s32)panelValue < (s32)cellPos || (s32)diff > (s32)maxRange) {
        res.r2 = call_battleObject_setFlags6Bit_81171F4(1, attackParam).r2;
        return res;
    }

    /* In range: move the object to the target and clear the attack flag. */
    ownerX = LDS16(obj + 0x18) << 3;
    spriteX = targetX - ownerX;
    spriteY = targetY + (diff << 4);
    res.r5 = call_battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4(
                 spriteX, spriteY, attackParam).r5;
    res.r2 = call_battleObject_setFlags6Bit_81171F4(0, attackParam).r2;
    return res;
}

/* battle_aiCheckPanelRangeAndDoAttack_8134930(r0..r7 as contract) -> r2, r5 */
Next battle_aiCheckPanelRangeAndDoAttack_8134930(void) {
    AiPanelResult res = ai_checkPanelRangeAndAttack(R0, R1, R2, R3, R4, R5, R7);
    R2 = res.r2;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_checkSpawnCellCost ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_submenu_isOpen_81355D8_result_battle_checkSpawnCellCost;
/* register form: generated wrapper: submenu_isOpen_81355D8 has no typed C interface yet */
static inline call_submenu_isOpen_81355D8_result_battle_checkSpawnCellCost call_submenu_isOpen_81355D8_battle_checkSpawnCellCost(void) {
    GUEST_CALL(submenu_isOpen_81355D8);
    return (call_submenu_isOpen_81355D8_result_battle_checkSpawnCellCost){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 navi_stats_addr_for_cur_pet_navi(u32 cur_pet_navi);
/* generated wrapper: GetNaviStatsAddrGivenCurPETNavi calls its typed function navi_stats_addr_for_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsAddrGivenCurPETNavi(u32 cur_pet_navi) {
    return navi_stats_addr_for_cur_pet_navi(cur_pet_navi);
}

/* Result registers of check_spawn_cell_cost: r0 = unsatisfied check bits,
 * r1 = threshold; r4 and r5 are returned as they came in. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r4;
    u32 r5;
} SpawnCellCostResult;

/* Checks a spawn cell against the battle object's cost thresholds.
 * Bit 1 of the result is set until the time-left check passes, and bit 0
 * until the navi RegUP check passes. A disabled cell leaves both bits set
 * and the threshold at 0. */
static SpawnCellCostResult check_spawn_cell_cost(u32 battle_obj, u32 saved_r4) {
    SpawnCellCostResult res;
    u32 unsatisfied = 3;
    u32 threshold = 0;
    u32 cell_index;
    u32 cell;
    u32 limit = 0;

    /* The cell lives at (x + y) * 0x20 in the cell table */
    cell_index = LD16(battle_obj + 0x20) + LD16(battle_obj + 0x24);
    cell = A_word_202A020 + cell_index * 0x20;

    /* Only enabled cells (bit 7 of the half-word at +0x1C) are checked */
    if ((LD16(cell + 0x1C) >> 7) != 0) {
        threshold = LD32(cell + 0x18) >> 16;

        /* Time-left check: 0x3C minus the counter at +0x64 must reach the threshold */
        if ((s32)(0x3C - LD32(battle_obj + 0x64)) >= (s32)threshold)
            unsatisfied &= ~2u;

        /* If the submenu is not open, use the navi's RegUP stat;
         * otherwise use the fixed limit 0x1E */
        if (call_submenu_isOpen_81355D8_battle_checkSpawnCellCost().z) {
            limit = LD8(call_GetNaviStatsAddrGivenCurPETNavi(LD8(battle_obj + 0x14))
                        + oNaviStats_RegUP);
        } else {
            limit = 0x1E;
        }

        if ((s32)limit >= (s32)threshold)
            unsatisfied &= ~1u;
    }

    res.r0 = unsatisfied;
    res.r1 = threshold;
    res.r4 = saved_r4;
    res.r5 = battle_obj;
    return res;
}

/* battle_checkSpawnCellCost: inputs r5 r10 lr; outputs r0 r1 r4 r5 */
Next battle_checkSpawnCellCost(void) {
    SpawnCellCostResult res = check_spawn_cell_cost(R5, R4);
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── folderEdit_AConfirmPress_8134A3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_IsButtonPressed_result_folderEdit_AConfirmPress_8134A3C;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_folderEdit_AConfirmPress_8134A3C call_IsButtonPressed_folderEdit_AConfirmPress_8134A3C(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_folderEdit_AConfirmPress_8134A3C){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; } call_sub_8134ABC_result;
/* register form: generated wrapper: sub_8134ABC has no typed C interface yet */
static inline call_sub_8134ABC_result call_sub_8134ABC(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_8134ABC);
    return (call_sub_8134ABC_result){ R2 };
}

typedef struct { u32 r2, r5, r6, r10; } call_sub_8134ADC_result;
/* register form: generated wrapper: folder_moveSelectedChip_8134ADC has no typed C interface yet */
static inline call_sub_8134ADC_result call_sub_8134ADC(u32 r5) {
    R5 = r5;
    GUEST_CALL(folder_moveSelectedChip_8134ADC);
    return (call_sub_8134ADC_result){ R2, R5, R6, R10 };
}

typedef struct { u32 r2, r5, r6, r10; } call_folder_moveChipEntry_result;
/* register form: generated wrapper: folder_moveChipEntry has no typed C interface yet */
static inline call_folder_moveChipEntry_result call_folder_moveChipEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(folder_moveChipEntry);
    return (call_folder_moveChipEntry_result){ R2, R5, R6, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* folderEdit_AConfirmPress_8134A3C: A-button handling on the folder edit screen.
 * state (r5) points at the folder-edit state block. Returns the handled flag from the
 * last step taken, or 0 if A was not pressed.
 * Assumption: sub_8134ABC leaves r0 as passed in (its wrapper reports only r2), so
 * newValue still holds r0 after the call. */

#define FOLDER_SLOT_A         0x44  /* first slot byte; its shadow is at +1 */
#define FOLDER_SLOT_B         0x48  /* second slot byte; its shadow is at +1 */
#define FOLDER_SOURCE_OFFSET  3     /* byte the new slot value is derived from */

static u32 folder_AConfirmPress(u32 state) {
    if (call_IsButtonPressed_folderEdit_AConfirmPress_8134A3C(JOYPAD_A).z)
        return 0;

    /* Use the second slot when the first is already in use. */
    bool firstSlotFilled = LD8(state + FOLDER_SLOT_A) != 0;
    u32 slot = firstSlotFilled ? FOLDER_SLOT_B : FOLDER_SLOT_A;
    u32 newValue = (LD8(state + FOLDER_SOURCE_OFFSET) >> 2) + 1;
    ST8(state + slot, newValue);

    call_sub_8134ABC_result lookup = call_sub_8134ABC(newValue, slot, state);

    if (!firstSlotFilled)
        return call_PlaySoundEffect(SOUND_MENU_SELECT, lookup.r2).r6;

    if (newValue == LD8(state + FOLDER_SLOT_A)) {
        /* Copy each slot into its shadow byte, then move the chip entry. */
        ST8(state + FOLDER_SLOT_A + 1, LD8(state + FOLDER_SLOT_A));
        ST8(state + FOLDER_SLOT_B + 1, LD8(state + FOLDER_SLOT_B));
        return call_folder_moveChipEntry(state).r6;
    }

    /* Swap the slots into their shadow bytes, then run folder_moveSelectedChip_8134ADC. */
    ST8(state + FOLDER_SLOT_B + 1, LD8(state + FOLDER_SLOT_A));
    ST8(state + FOLDER_SLOT_A + 1, LD8(state + FOLDER_SLOT_B));
    return call_sub_8134ADC(state).r6;
}

Next folderEdit_AConfirmPress_8134A3C(void) {
    R0 = folder_AConfirmPress(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8134ABC ── */
/* record_timing_pair(state, slot_offset, object) -> 2
 * Saves the state and a pair of timing values in the object. The pair is the
 * default one, or the alternate one when state == 1. Their sum goes into the
 * slot at slot_offset + oBattleObject_Type. Returns 2, the value the adapter
 * writes to its output register. */
static u32 record_timing_pair(u32 state, u32 slot_offset, u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 first = object->Chip;
    u32 second = object->StaminaDamageCounterDisabler;
    if (state == 1) {
        first = object->Timer;
        second = object->HP;
    }
    object->XVelocity = state;
    object->Z = first;
    object->Z16 = second;
    ST16(object_addr + slot_offset + oBattleObject_Type, first + second);
    return 2;
}

/* sub_8134ABC: 08134ABC-08134ADC THUMB, bn6f asm36.s:9928 */
/*   inputs:  r0 r4 r5 lr
 *   outputs: r2
 *   clobbers: nz c v r1
 *   preserved: r4 */
Next sub_8134ABC(void) {
    R2 = record_timing_pair(R0, R4, R5);
    RETURN_TO_CALLER();
}

/* ── folder_moveSelectedChip_8134ADC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n; } call_sub_8135080_result_sub_8134ADC;
/* register form: generated wrapper: folder_checkChipAllowedByLimits_8135080 has no typed C interface yet */
static inline call_sub_8135080_result_sub_8134ADC call_sub_8135080_sub_8134ADC(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(folder_checkChipAllowedByLimits_8135080);
    return (call_sub_8135080_result_sub_8134ADC){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r5, r10; } call_folder_chipMoveError_result_sub_8134ADC;
/* register form: generated wrapper: folder_chipMoveError has no typed C interface yet */
static inline call_folder_chipMoveError_result_sub_8134ADC call_folder_chipMoveError_sub_8134ADC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(folder_chipMoveError);
    return (call_folder_chipMoveError_result_sub_8134ADC){ R2, R5, R10 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_8134ADC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8134ADC call_PlaySoundEffect_sub_8134ADC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8134ADC){ R3, R4, R5, R6, R7, R10 };
}

void release_object_if_id_matches(u32 id, u32 obj);
/* register form: generated wrapper: battleObject_releaseIfIdMatches_8134F88 runs its typed function release_object_if_id_matches directly (the adapter's statements, no GUEST_CALL) */
static inline void call_sub_8134F88_sub_8134ADC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    release_object_if_id_matches(R0, R5);
}

typedef struct { u32 r2, r5, r6, r7; } call_sub_8134FB0_result_sub_8134ADC;
u32 update_status_bits(u32 key, u32 obj);
/* register form: generated wrapper: sub_8134FB0 runs its typed function update_status_bits directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8134FB0_result_sub_8134ADC call_sub_8134FB0_sub_8134ADC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    R2 = update_status_bits(R0, R5);
    return (call_sub_8134FB0_result_sub_8134ADC){ R2, R5, R6, R7 };
}

void mark_toolkit_status_done(u32 toolkit);
/* generated wrapper: sub_8134F78 calls its typed function mark_toolkit_status_done directly (C values, no guest registers) */
static inline void call_sub_8134F78_sub_8134ADC(void) {
    mark_toolkit_status_done(A_eToolkit);
}

typedef struct { u32 r2, r3; } call_CopyByEightWords_result_sub_8134ADC;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_sub_8134ADC call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_sub_8134ADC){ R2, R3 };
}

typedef struct { u32 r0, r1; } call_sub_8135244_result_sub_8134ADC;
void tick_countdowns(u32 obj);
/* register form: generated wrapper: tickDualTimer_8135244 runs its typed function tick_countdowns directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8135244_result_sub_8134ADC call_sub_8135244_sub_8134ADC(u32 r5) {
    R5 = r5;
    tick_countdowns(R5);
    return (call_sub_8135244_result_sub_8134ADC){ R0, R1 };
}

typedef struct { u32 r2, r5; } call_battle_copyStateSlotsAndZeroNext_813527C_result_sub_8134ADC;
void copy_then_zero_fill(u32 src, u32 dst, u32 count);
/* register form: generated wrapper: battle_copyStateSlotsAndZeroNext_813527C runs its typed function copy_then_zero_fill directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_copyStateSlotsAndZeroNext_813527C_result_sub_8134ADC call_battle_copyStateSlotsAndZeroNext_813527C_sub_8134ADC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    copy_then_zero_fill(R0, R1, R2);
    return (call_battle_copyStateSlotsAndZeroNext_813527C_result_sub_8134ADC){ R2, R5 };
}

/* register form: generated wrapper: chatbox_clampScrollToTextEnd_813525C has no typed C interface yet */
static inline void call_chatbox_clampScrollToTextEnd_813525C_sub_8134ADC(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_clampScrollToTextEnd_813525C);
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_sub_8134F40_result_sub_8134ADC;
u32 bump_matching_slots(u32 key, u32 owner);
/* register form: generated wrapper: battle_incHitCounter_8134F40 runs its typed function bump_matching_slots directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8134F40_result_sub_8134ADC call_sub_8134F40_sub_8134ADC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    R0 = bump_matching_slots(R0, R5);
    return (call_sub_8134F40_result_sub_8134ADC){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r5; } call_e_recountChipCopies_result_sub_8134ADC;
/* register form: generated wrapper: e_recountChipCopies has no typed C interface yet */
static inline call_e_recountChipCopies_result_sub_8134ADC call_e_recountChipCopies_sub_8134ADC(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_recountChipCopies);
    return (call_e_recountChipCopies_result_sub_8134ADC){ R0, R2, R5 };
}

/* One side of the folder edit: which chip list (looked up through the
 * pointer table at dword_8134E94), which entry in it, and whether this
 * side is the one being moved into. */
typedef struct {
    u32 listBase;   /* address of the 0x20-byte chip entries */
    u32 index;      /* entry index within that list */
    u32 isTarget;   /* 1 = destination side */
} ChipSelection;

#define CHIP_ENTRY_SIZE_sub_8134ADC 0x20

static ChipSelection read_selection(u32 menu, u32 offset) {
    ChipSelection sel;
    sel.listBase = LD32(A_dword_8134E94 + LD8(menu + offset) * 4);
    sel.index    = LD16(menu + offset + 2);
    sel.isTarget = LD8(menu + offset + 1);
    return sel;
}

/* Replace the copy count kept in the upper half-word of entry +0x14. */
static void set_copy_count(u32 chip, u32 count) {
    ST32(chip + 0x14, (count << 16) | (LD32(chip + 0x14) & 0xFFFF));
}

/* The last copy of the source entry left its list: shrink the list by one,
 * close the gap and keep the scroll position valid. */
static void remove_source_entry(u32 menu, u32 srcChip, u32 srcIndex) {
    u32 hiddenRows = LD16(menu + 0x2A) + LD16(menu + 0x2E);
    u32 oldCount = LD16(menu + 0x28);
    ST16(menu + 0x28, oldCount - 1);
    if (oldCount - 1 - hiddenRows == 0)
        call_sub_8135244_sub_8134ADC(menu);
    call_battle_copyStateSlotsAndZeroNext_813527C_sub_8134ADC(srcChip + CHIP_ENTRY_SIZE_sub_8134ADC, srcChip,
                                                  oldCount - 1 - srcIndex);
    call_chatbox_clampScrollToTextEnd_813525C_sub_8134ADC(menu);
}

/* Move one copy of the selected chip from the source list into the
 * destination slot (swapping or appending the displaced chip), or report
 * why it cannot be moved. Then clears both selections. */
static void move_selected_chip(u32 menu) {
    ChipSelection sel[2];
    sel[0] = read_selection(menu, 0x44);
    sel[1] = read_selection(menu, 0x48);

    const ChipSelection *dst, *src;
    if (sel[0].isTarget == 1) {
        src = &sel[0];
        dst = &sel[1];
    } else {
        src = &sel[1];
        dst = &sel[0];
    }

    u32 srcChip = src->listBase + src->index * CHIP_ENTRY_SIZE_sub_8134ADC;
    u32 dstChip = dst->listBase + dst->index * CHIP_ENTRY_SIZE_sub_8134ADC;
    u32 srcId = LD16(srcChip);
    u32 soundArg = LD16(dstChip);   /* r2 handed on to PlaySoundEffect */

    if (srcId != soundArg) {
        call_sub_8135080_result_sub_8134ADC check = call_sub_8135080_sub_8134ADC(
            srcId, LD16(srcChip + 0x1C) >> 7, LD16(dstChip + 0x1C) >> 7, menu);
        if (!check.z) {
            u32 error = (check.r0 == 2) ? 2 : 0;
            call_folder_chipMoveError_result_sub_8134ADC err = call_folder_chipMoveError_sub_8134ADC(
                error, check.r1, check.r2, check.r3, check.r4, menu);
            menu = err.r5;
            goto clear_selection;
        }
        soundArg = check.r2;
    }

    call_PlaySoundEffect_sub_8134ADC(SOUND_MENU_SELECT, soundArg);
    call_sub_8134F88_sub_8134ADC(dst->index, menu);
    call_sub_8134FB0_sub_8134ADC(dst->index, menu);
    call_sub_8134F78_sub_8134ADC();

    u32 srcIndex = src->index;
    srcChip = src->listBase + srcIndex * CHIP_ENTRY_SIZE_sub_8134ADC;
    dstChip = dst->listBase + dst->index * CHIP_ENTRY_SIZE_sub_8134ADC;

    if (LD16(dstChip + 0x14) == 0) {
        /* Destination slot is empty */
        u32 remaining = (LD32(srcChip + 0x14) >> 16) - 1;
        if (remaining == 0) {
            call_CopyByEightWords(srcChip, dstChip, CHIP_ENTRY_SIZE_sub_8134ADC);
            remove_source_entry(menu, srcChip, srcIndex);
        } else {
            set_copy_count(srcChip, remaining);
            call_CopyByEightWords(srcChip, dstChip, 0x14);
        }
    } else if (call_sub_8134F40_sub_8134ADC(LD16(dstChip + 0x1C), menu).r0 != 0) {
        /* Destination chip can be overwritten directly */
        call_CopyByEightWords(srcChip, dstChip, CHIP_ENTRY_SIZE_sub_8134ADC);
        u32 remaining = (LD32(srcChip + 0x14) >> 16) - 1;
        if (remaining != 0)
            set_copy_count(srcChip, remaining);
        else
            remove_source_entry(menu, srcChip, srcIndex);
    } else {
        /* Destination chip is displaced back into the source side */
        u32 remaining = (LD32(srcChip + 0x14) >> 16) - 1;
        if (remaining == 0) {
            /* Last copy: plain swap through the temp buffer */
            call_CopyByEightWords(dstChip, A_unk_2035C6C, CHIP_ENTRY_SIZE_sub_8134ADC);
            call_CopyByEightWords(srcChip, dstChip, CHIP_ENTRY_SIZE_sub_8134ADC);
            call_CopyByEightWords(A_unk_2035C6C, srcChip, CHIP_ENTRY_SIZE_sub_8134ADC);
            set_copy_count(srcChip, 1);
        } else {
            /* Keep the source entry, append the displaced chip to the pack */
            set_copy_count(srcChip, remaining);
            call_CopyByEightWords(dstChip, A_unk_2035C6C, CHIP_ENTRY_SIZE_sub_8134ADC);
            call_CopyByEightWords(srcChip, dstChip, CHIP_ENTRY_SIZE_sub_8134ADC);
            u32 newCount = LD16(menu + 0x28) + 1;
            ST16(menu + 0x28, newCount);
            u32 appended = A_unk_202A3E0 + (newCount - 1) * CHIP_ENTRY_SIZE_sub_8134ADC;
            call_CopyByEightWords(A_unk_2035C6C, appended, CHIP_ENTRY_SIZE_sub_8134ADC);
            set_copy_count(appended, 1);
        }
    }

    ST8(menu + 0x17, call_e_recountChipCopies_sub_8134ADC(LD16(menu + 0x1E)).r0);

clear_selection:
    ST32(menu + 0x3C, 0x7FFF);
    ST32(menu + 0x44, 0);
    ST32(menu + 0x48, 0);
}

/* folder_moveSelectedChip_8134ADC(r5 = folder edit menu) */
Next folder_moveSelectedChip_8134ADC(void) {
    move_selected_chip(R5);
    RETURN_TO_CALLER();
}

/* ── folder_moveChipEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_folder_moveChipEntry;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_folder_moveChipEntry call_PlaySoundEffect_folder_moveChipEntry(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_folder_moveChipEntry){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_sub_8134F40_result;
u32 bump_matching_slots(u32 key, u32 owner);
/* register form: generated wrapper: battle_incHitCounter_8134F40 runs its typed function bump_matching_slots directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8134F40_result call_sub_8134F40(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    R0 = bump_matching_slots(R0, R5);
    return (call_sub_8134F40_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords_folder_moveChipEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R1, R2, R3 };
}

typedef struct { u32 r2, r3; } call_ZeroFillByEightWords_result;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result call_ZeroFillByEightWords(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result){ R2, R3 };
}

typedef struct { u32 r0, r2, r5, r7; } call_e_recountChipCopies_result;
/* register form: generated wrapper: e_recountChipCopies has no typed C interface yet */
static inline call_e_recountChipCopies_result call_e_recountChipCopies(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_recountChipCopies);
    return (call_e_recountChipCopies_result){ R0, R2, R5, R7 };
}

void release_object_if_id_matches(u32 id, u32 obj);
/* generated wrapper: battleObject_releaseIfIdMatches_8134F88 calls its typed function release_object_if_id_matches directly (C values, no guest registers) */
static inline void call_sub_8134F88(u32 id, u32 obj) {
    release_object_if_id_matches(id, obj);
}

typedef struct { u32 r2, r5, r6, r7; } call_sub_8134FB0_result;
u32 update_status_bits(u32 key, u32 obj);
/* register form: generated wrapper: sub_8134FB0 runs its typed function update_status_bits directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8134FB0_result call_sub_8134FB0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    R2 = update_status_bits(R0, R5);
    return (call_sub_8134FB0_result){ R2, R5, R6, R7 };
}

void mark_toolkit_status_done(u32 toolkit);
/* generated wrapper: sub_8134F78 calls its typed function mark_toolkit_status_done directly (C values, no guest registers) */
static inline void call_sub_8134F78(void) {
    mark_toolkit_status_done(A_eToolkit);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n; } call_sub_8135080_result;
/* register form: generated wrapper: folder_checkChipAllowedByLimits_8135080 has no typed C interface yet */
static inline call_sub_8135080_result call_sub_8135080(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(folder_checkChipAllowedByLimits_8135080);
    return (call_sub_8135080_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r5, r10; } call_folder_chipMoveError_result;
/* register form: generated wrapper: folder_chipMoveError has no typed C interface yet */
static inline call_folder_chipMoveError_result call_folder_chipMoveError(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(folder_chipMoveError);
    return (call_folder_chipMoveError_result){ R2, R5, R10 };
}

void tick_countdowns(u32 obj);
/* generated wrapper: tickDualTimer_8135244 calls its typed function tick_countdowns directly (C values, no guest registers) */
static inline void call_sub_8135244(u32 obj) {
    tick_countdowns(obj);
}

typedef struct { u32 r2, r5; } call_battle_copyStateSlotsAndZeroNext_813527C_result;
void copy_then_zero_fill(u32 src, u32 dst, u32 count);
/* register form: generated wrapper: battle_copyStateSlotsAndZeroNext_813527C runs its typed function copy_then_zero_fill directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_copyStateSlotsAndZeroNext_813527C_result call_battle_copyStateSlotsAndZeroNext_813527C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    copy_then_zero_fill(R0, R1, R2);
    return (call_battle_copyStateSlotsAndZeroNext_813527C_result){ R2, R5 };
}

void chatbox_clamp_scroll_to_text_end(u32 chatbox);
/* generated wrapper: chatbox_clampScrollToTextEnd_813525C calls its typed function chatbox_clamp_scroll_to_text_end directly (C values, no guest registers) */
static inline void call_chatbox_clampScrollToTextEnd_813525C(u32 chatbox) {
    chatbox_clamp_scroll_to_text_end(chatbox);
}

typedef struct { u32 r4; } call_folder_retargetIndex_result;
void folder_retarget_index(u32 obj, u32 new_index, u32 alt_index);
/* register form: generated wrapper: folder_retargetIndex runs its typed function folder_retarget_index directly (the adapter's statements, no GUEST_CALL) */
static inline call_folder_retargetIndex_result call_folder_retargetIndex(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    folder_retarget_index(R5, R2, R3);
    return (call_folder_retargetIndex_result){ R4 };
}

void folder_swap_cursor_value(u32 base, u32 selector, u32 valueA, u32 valueB);
/* generated wrapper: folder_swapCursorIndex calls its typed function folder_swap_cursor_value directly (C values, no guest registers) */
static inline void call_folder_swapCursorIndex(u32 selector, u32 valueA, u32 valueB, u32 base) {
    folder_swap_cursor_value(base, selector, valueA, valueB);
}

#define CHIP_ENTRY_SIZE 0x20

/* Move a chip copy between folder slots: jack out/in, or swap two slots.
 * Returns the final value of r2 (the only non-preserved output). */
static u32 folder_moveChipEntry_impl(u32 r5_in) {
    u32 r5 = r5_in;

    u8 folder_idx = LD8(r5 + 0x44);
    u32 chip_data = LD32(A_dword_8134E94 + (u32)folder_idx * 4);
    u16 slot_a = LD16(r5 + 0x46);
    u16 slot_b = LD16(r5 + 0x4A);

    u32 r2_result;

    if (slot_a == slot_b) {
        /* ---- same slot: jack out from one folder into another ---- */
        if (chip_data == A_word_202A020) {
            /* Active-folder jack: take the chip out and re-insert into buffer. */
            u32 entry = chip_data + (u32)slot_a * CHIP_ENTRY_SIZE;

            if (LD16(entry + 0x14) == 0) {
                r2_result = call_PlaySoundEffect_folder_moveChipEntry(SOUND_CANT_JACK_IN, slot_a).r2;
                goto epilogue;
            }

            call_sub_8134F40_result s = call_sub_8134F40(LD16(entry + 0x1C), r5);
            r5 = s.r5;

            if (s.r0 == 0) {
                /* Destination slot is free: copy entry into the pending buffer. */
                u32 dest = A_unk_202A3E0 + LD16(r5 + 0x28) * CHIP_ENTRY_SIZE;
                ST16(entry + 0x16, 1);
                call_CopyByEightWords_folder_moveChipEntry(entry, dest, CHIP_ENTRY_SIZE);
                ST16(r5 + 0x28, LD16(r5 + 0x28) + 1);
            }

            call_ZeroFillByEightWords(entry, CHIP_ENTRY_SIZE);
            call_e_recountChipCopies_result rc = call_e_recountChipCopies(LD16(r5 + 0x1E));
            r5 = rc.r5;
            ST8(r5 + 0x17, rc.r0);

            call_PlaySoundEffect_result_folder_moveChipEntry ps = call_PlaySoundEffect_folder_moveChipEntry(SOUND_MENU_SELECT, rc.r2);
            r5 = ps.r5;

            u16 row_off = LD16(r5 + 0x20) + LD16(r5 + 0x24);
            call_sub_8134F88(row_off, r5);

            call_sub_8134FB0_result fb = call_sub_8134FB0(row_off, r5);
            r5 = fb.r5;
            r2_result = fb.r2;

            call_sub_8134F78();

        } else {
            /* Non-active-folder jack: take one copy from a side folder. */
            u32 entry = chip_data + (u32)slot_a * CHIP_ENTRY_SIZE;
            u32 flags32 = LD32(entry + 0x14);
            u32 copies = flags32 >> 16;

            if (copies == 0) {
                r2_result = call_PlaySoundEffect_folder_moveChipEntry(SOUND_CANT_JACK_IN, flags32).r2;
                goto epilogue;
            }

            /* Find the first empty slot in the active folder. */
            u32 byte_limit = LD16(r5 + 0x1E) * CHIP_ENTRY_SIZE;
            u32 search_off = 0;
            bool found = false;

            for (;;) {
                if (LD16(A_word_202A020 + search_off) == 0) {
                    found = true;
                    break;
                }
                search_off += CHIP_ENTRY_SIZE;
                if ((s32)search_off >= (s32)byte_limit)
                    break;
            }

            if (!found) {
                r2_result = call_PlaySoundEffect_folder_moveChipEntry(SOUND_CANT_JACK_IN, byte_limit).r2;
                goto epilogue;
            }

            call_sub_8135080_result chk = call_sub_8135080(
                LD16(entry), LD16(entry + 0x1C) >> 7, 0, r5);
            r5 = chk.r5;

            if (!chk.z) {
                u32 err = (chk.r0 == 2) ? 2 : 0;
                call_folder_chipMoveError_result ce = call_folder_chipMoveError(
                    err, chk.r1, chk.r2, chk.r3, chk.r4, r5);
                r5 = ce.r5;
                r2_result = ce.r2;
                goto epilogue;
            }

            call_PlaySoundEffect_result_folder_moveChipEntry ps2 = call_PlaySoundEffect_folder_moveChipEntry(SOUND_MENU_SELECT, chk.r2);
            r5 = ps2.r5;
            copies -= 1;

            if (copies == 0) {
                /* Last copy removed: move the whole entry into the active folder. */
                call_CopyByEightWords_folder_moveChipEntry(entry, A_word_202A020 + search_off, CHIP_ENTRY_SIZE);

                call_e_recountChipCopies_result rc2 = call_e_recountChipCopies(LD16(r5 + 0x1E));
                r5 = rc2.r5;
                ST8(r5 + 0x17, rc2.r0);

                u32 r0 = entry + CHIP_ENTRY_SIZE;
                u32 r1 = entry;
                u32 r2 = LD16(r5 + 0x2A);
                u32 r3 = LD16(r5 + 0x2E) + r2;
                r2 = LD16(r5 + 0x28);
                r2 -= 1;
                ST16(r5 + 0x28, r2);
                r2 = r2 - r3;

                if (r2 == 0) {
                    /* tickDualTimer_8135244 does push {r0-r2,lr}/pop {r0-r2,pc}: r0-r2 come back as the caller's locals
                     * (battle_copyStateSlotsAndZeroNext_813527C reads r1/r2), not the global R0-R2 the wrapper returns. */
                    (void)call_sub_8135244(r5);
                }

                call_battle_copyStateSlotsAndZeroNext_813527C_result bc =
                    call_battle_copyStateSlotsAndZeroNext_813527C(r0, r1, r2);
                r5 = bc.r5;
                r2_result = bc.r2;

                call_chatbox_clampScrollToTextEnd_813525C(r5);
                call_sub_8134F78();
            } else {
                /* More copies remain: decrement the count in the source entry. */
                u32 low16 = LD32(entry + 0x14) & 0xFFFF;
                ST32(entry + 0x14, (copies << 16) | low16);

                call_CopyByEightWords_folder_moveChipEntry(entry, A_word_202A020 + search_off, CHIP_ENTRY_SIZE);

                call_e_recountChipCopies_result rc3 = call_e_recountChipCopies(LD16(r5 + 0x1E));
                r5 = rc3.r5;
                ST8(r5 + 0x17, rc3.r0);
                r2_result = rc3.r2;

                call_sub_8134F78();
            }
        }

    } else {
        /* ---- different slots: swap two entries within the same folder ---- */
        u32 addr_a = chip_data + slot_a * CHIP_ENTRY_SIZE;
        u32 addr_b = chip_data + slot_b * CHIP_ENTRY_SIZE;

        if (chip_data == A_word_202A020) {
            /* Active folder: fix up cursor indices before swapping. */
            call_folder_retargetIndex(slot_a, slot_b, r5);
            call_folder_swapCursorIndex(0, slot_a, slot_b, r5);
            call_folder_swapCursorIndex(4, slot_a, slot_b, r5);
        }

        /* Three-way swap through the temp buffer at unk_2035C6C. */
        u32 temp = A_unk_2035C6C;
        call_CopyByEightWords_result c1 = call_CopyByEightWords_folder_moveChipEntry(addr_a, temp, CHIP_ENTRY_SIZE);
        u32 r2_tmp = c1.r2;
        call_CopyByEightWords_folder_moveChipEntry(addr_b, addr_a, CHIP_ENTRY_SIZE);
        call_CopyByEightWords_result c3 = call_CopyByEightWords_folder_moveChipEntry(temp, addr_b, CHIP_ENTRY_SIZE);
        r2_tmp = c3.r2;

        call_PlaySoundEffect_result_folder_moveChipEntry ps3 = call_PlaySoundEffect_folder_moveChipEntry(SOUND_MENU_SELECT, r2_tmp);
        r2_result = ps3.r2;
        r5 = ps3.r5;

        call_sub_8134F78();
    }

epilogue:
    ST32(r5 + 0x3C, 0x7FFF);
    ST32(r5 + 0x44, 0);
    ST32(r5 + 0x48, 0);

    return r2_result;
}

/* folder_moveChipEntry(r5 = folder state ptr, r10 = context) -> r2 (r5/r6/r10 preserved) */
Next folder_moveChipEntry(void) {
    /* r5 comes back as it was: the original pushes and pops r4-r7, and folder_chipMoveError may
     * change r5 */
    u32 saved_r5 = R5;
    R2 = folder_moveChipEntry_impl(R5);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── e_recountChipCopies ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_ZeroFillByEightWords_result_e_recountChipCopies;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result_e_recountChipCopies call_ZeroFillByEightWords_e_recountChipCopies(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result_e_recountChipCopies){ R1, R2, R3 };
}

/* e_recountChipCopies: 08134EA8-08134F40 THUMB, bn6f asm36.s:10423 */

#define CHIP_ROW_SIZE          0x20   /* one chip slot is a 0x20-byte row */
#define CHIP_ROW_ID            0x00   /* u16 chip id in the row, first pass */
#define CHIP_ROW_TAG           0x14   /* u16 chip id in the row, second pass; the word here gets the copy count */
#define CHIP_TABLE_ENTRY_SIZE  4      /* table entry: u16 chip id, u16 copy count */
#define CHIP_TABLE_CLEAR_WORDS 0x78   /* second argument of ZeroFillByEightWords */

/* Offset of the entry for chip_id, or of the first empty entry if chip_id is not in the table. */
static u32 find_chip_entry(u32 table, u32 chip_id) {
    u32 off = 0;
    while (LD16(table + off) != 0 && LD16(table + off) != chip_id)
        off += CHIP_TABLE_ENTRY_SIZE;
    return off;
}

/* First pass for one row: count one copy of its chip. Returns false for empty rows. */
static bool tally_chip_row(u32 row, u32 table) {
    u32 chip_id = LD16(row + CHIP_ROW_ID);
    if (chip_id == 0)
        return false;

    u32 entry = table + find_chip_entry(table, chip_id);
    if (LD16(entry) == 0) {
        /* New chip: store its id and a copy count of 1 (low byte only). */
        ST16(entry, chip_id);
        ST8(entry + 2, 1);
    } else {
        ST16(entry + 2, LD16(entry + 2) + 1);
    }
    return true;
}

/* Second pass for one row: put the table's copy count in the high half of the row word. */
static void stamp_row_copies(u32 row, u32 table) {
    u32 chip_id = LD16(row + CHIP_ROW_TAG);
    if (chip_id == 0)
        return;

    u32 entry = table + find_chip_entry(table, chip_id);
    u32 copies = LD16(entry + 2);
    u32 old_word = LD32(row + CHIP_ROW_TAG);
    ST32(row + CHIP_ROW_TAG, (copies << 16) | (old_word & 0xFFFF));
}

/* Rebuilds the copy table for chip slot `chip_slot` and returns the number of chips counted. */
static u32 recount_chip_copies(u32 chip_slot) {
    u32 table = A_unk_20343E0;
    u32 first = A_word_202A020;
    u32 end = first + chip_slot * CHIP_ROW_SIZE;
    u32 copies = 0;
    u32 row;

    call_ZeroFillByEightWords_e_recountChipCopies(table, CHIP_TABLE_CLEAR_WORDS);

    /* Pass 1: tally every row from the first slot up to the chip slot (at least one row). */
    row = first;
    do {
        if (tally_chip_row(row, table))
            copies++;
        row += CHIP_ROW_SIZE;
    } while ((s32)row < (s32)end);

    /* Pass 2: write each row's copy count. */
    row = first;
    do {
        stamp_row_copies(row, table);
        row += CHIP_ROW_SIZE;
    } while ((s32)row < (s32)end);

    return copies;
}

/* Adapter. r0 = chip slot; returns the count in r0. r2 becomes the count only when it is
 * nonzero; otherwise it keeps the value left by ZeroFillByEightWords. r5 and r7 are restored
 * by the original's pop, so they are not written here. */
Next e_recountChipCopies(void) {
    u32 copies = recount_chip_copies(R0);
    u32 keep = 0u - (u32)(copies != 0);   /* all ones when at least one copy was counted */
    R0 = copies;
    R2 = (copies & keep) | (R2 & ~keep);
    RETURN_TO_CALLER();
}

/* ── battle_incHitCounter_8134F40 ── */
/* Slot table at unk_202A3E0: 0x20-byte records. Within a record, u16 +0x14 is
 * the in-use marker (zero ends the list), u16 +0x16 is a hit counter, and
 * u16 +0x1C is the key that is matched. */
#define SLOT_TABLE             A_unk_202A3E0
#define SLOT_RECORD_SIZE       0x20
#define OWNER_SLOT_COUNT_OFF   0x28
#define SLOT_IN_USE_OFF        0x14
#define SLOT_HIT_COUNT_OFF     0x16
#define SLOT_KEY_OFF           0x1C

/* Walks the slot table up to the owner's slot count, stopping at the first
 * unused slot. Each slot whose key matches has its hit counter incremented.
 * Returns 1 if any slot matched, else 0. */
u32 bump_matching_slots(u32 key, u32 owner) {
    u32 matched = 0;
    u32 slot_count = LD16(owner + OWNER_SLOT_COUNT_OFF);
    if (slot_count == 0)
        return 0;

    u32 slot = SLOT_TABLE;
    u32 end = SLOT_TABLE + slot_count * SLOT_RECORD_SIZE;
    while ((s32)slot < (s32)end) {
        if (LD16(slot + SLOT_IN_USE_OFF) == 0)
            break;
        if (key == LD16(slot + SLOT_KEY_OFF)) {
            u32 hits = LD16(slot + SLOT_HIT_COUNT_OFF) + 1;
            ST16(slot + SLOT_HIT_COUNT_OFF, hits);
            /* The original leaves the new count in the key register, so the
             * remaining slots are compared against it. Kept to match behavior. */
            key = hits;
            matched = 1;
        }
        slot += SLOT_RECORD_SIZE;
    }
    return matched;
}

/* battle_incHitCounter_8134F40(r0 = key, r5 = owner) -> r0 = 1 if a slot matched, else 0 */
Next battle_incHitCounter_8134F40(void) {
    R0 = bump_matching_slots(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8134F78 ── */
/* Marks the toolkit's S2001c04 status bytes as 0xFF (done). Byte 0 and byte 2
 * of the block that the toolkit points to are set. */
void mark_toolkit_status_done(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S2001c04 *status = toolkit->S2001c04_Ptr;
    ST8((u32)(uintptr_t)status, 0xFF);
    ST8((u32)(uintptr_t)status + 2, 0xFF);
}

/* sub_8134F78(r10 = toolkit) -> no results; r0/r1 are clobbered. */
Next sub_8134F78(void) {
    mark_toolkit_status_done(R10);
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseIfIdMatches_8134F88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_getStructFrom2008450_result;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Guest struct offsets and values for the battle object (names inferred from use). */
#define BATTLE_OBJ_ID            0x1C      /* u16: id this object answers to */
#define BATTLE_OBJ_FLAGS         0x4C      /* u32: status flags, bit 0 is "active" */
#define BATTLE_OBJ_FLAG_ACTIVE   0x1u
#define BATTLE_OBJ_ID_RELEASED   0xFFFF    /* id written once the object is released */
#define OBJ_POOL_KIND            4         /* argument to getStructFrom2008450 */
#define OBJ_POOL_STATE_BYTE      0x8       /* byte offset in the pooled struct */
#define OBJ_POOL_STATE_RELEASED  0x8       /* value written to that byte */

/* Release a battle object if its id matches: take a pool slot, mark it,
 * clear the object's active flag and mark the object as released.
 * Does nothing if the id differs or no pool slot is available. */
void release_object_if_id_matches(u32 id, u32 obj) {
    if (id != LD16(obj + BATTLE_OBJ_ID))
        return;

    call_getStructFrom2008450_result slot = call_getStructFrom2008450(OBJ_POOL_KIND);
    if (slot.z)
        return;

    ST8(slot.r1 + OBJ_POOL_STATE_BYTE, OBJ_POOL_STATE_RELEASED);
    ST32(obj + BATTLE_OBJ_FLAGS, LD32(obj + BATTLE_OBJ_FLAGS) & ~BATTLE_OBJ_FLAG_ACTIVE);
    ST16(obj + BATTLE_OBJ_ID, BATTLE_OBJ_ID_RELEASED);
}

/* battleObject_releaseIfIdMatches_8134F88(r0 = id, r5 = object) -> no outputs */
Next battleObject_releaseIfIdMatches_8134F88(void) {
    release_object_if_id_matches(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8134FB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sub_8134FE0_result_sub_8134FB0;
/* register form: generated wrapper: battleObject_resetSlotFieldsAndFlags_8134FE0 has no typed C interface yet */
static inline call_sub_8134FE0_result_sub_8134FB0 call_sub_8134FE0_sub_8134FB0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_resetSlotFieldsAndFlags_8134FE0);
    return (call_sub_8134FE0_result_sub_8134FB0){ R2 };
}

/* Table-driven status update for the object at obj (the original's r5).
 * For each of the two table slots, if key matches the word at obj + offset,
 * clear that slot's mask bits in obj's status word (0x4C). The original reuses
 * r0 for the mask, so the mask becomes the key for the next slot.
 * Then, unless the status word masked with 0x60 already equals 0x60, call
 * battleObject_resetSlotFieldsAndFlags_8134FE0. Returns r2: the last table offset, or the callee's r2 if called. */
u32 update_status_bits(u32 key, u32 obj) {
    u32 last_offset = 0;

    for (u32 slot = 0; slot < 2; slot++) {
        u32 offset = off_8135018[slot];
        last_offset = offset;

        if (key == LD32(obj + offset)) {
            key = byte_8135030[slot];   /* mask replaces the key */
            u32 status = LD32(obj + 0x4C);
            ST32(obj + 0x4C, status & ~key);
        }
    }

    if ((LD32(obj + 0x4C) & 0x60) == 0x60)
        return last_offset;

    return call_sub_8134FE0_sub_8134FB0(obj).r2;
}

/* sub_8134FB0(r0 = key, r5 = object) -> r2.
 * r4-r7 are restored by the original's pop, so they are left untouched. */
Next sub_8134FB0(void) {
    R2 = update_status_bits(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_resetSlotFieldsAndFlags_8134FE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_getStructFrom2008450_result_sub_8134FE0;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_sub_8134FE0 call_getStructFrom2008450_sub_8134FE0(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_sub_8134FE0){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* battleObject_resetSlotFieldsAndFlags_8134FE0(r5 = battle object) -> r2
 * Two rounds over offsets {0, 4}: look up the struct for the id in the byte table
 * (5, then 6). If it is found, set its byte at +8 to 8. Then set the object's field
 * at the offset from the word table (0x5C, then 0x60) to 0xFFFF. After the loop,
 * clear bits 0x60 of the word at +0x4C and zero the word at +0x64.
 * Returns the last field offset used (r2 = 0x60). r4 is saved and restored by the
 * original, so it is not written here. */
u32 reset_battle_object_slots(u32 obj) {
    u32 last_field_offset = 0;

    for (u32 off = 0; off <= 4; off += 4) {
        u32 struct_id = byte_8135024[off / sizeof(*byte_8135024)];
        call_getStructFrom2008450_result_sub_8134FE0 found = call_getStructFrom2008450_sub_8134FE0(struct_id);
        if (!found.z)
            ST8(found.r1 + 8, 8);

        last_field_offset = off_8135018[off / sizeof(*off_8135018)];
        ST32(obj + last_field_offset, 0xFFFF);
    }

    /* Clear bits 0x60 of the flags word at +0x4C, then zero the word at +0x64. */
    u32 flags = LD32(obj + 0x4C);
    ST32(obj + 0x4C, flags & ~0x60u);
    ST32(obj + 0x64, 0);

    return last_field_offset;
}

Next battleObject_resetSlotFieldsAndFlags_8134FE0(void) {
    R2 = reset_battle_object_slots(R5);
    RETURN_TO_CALLER();
}

/* ── folder_retargetIndex ── */
/* folder_retargetIndex: 08135038-08135054 THUMB, bn6f asm36.s:10675
 *
 * Checks the 16-bit folder index at obj+0x1C.
 * If it equals new_index, it is replaced with alt_index.
 * Else if it equals alt_index, it is replaced with new_index.
 * Otherwise the field is left alone.
 *
 * The original's r4 result (0 or 1) is overwritten by its final
 * pop {r4,pc}, so callers see r4 unchanged and nothing is returned.
 */
#define FOLDER_INDEX_OFFSET 0x1C   /* obj+0x1C: current folder index (u16) */

void folder_retarget_index(u32 obj, u32 new_index, u32 alt_index) {
    u32 current = LD16(obj + FOLDER_INDEX_OFFSET);

    if (current == new_index) {
        ST16(obj + FOLDER_INDEX_OFFSET, alt_index);
    } else if (current == alt_index) {
        ST16(obj + FOLDER_INDEX_OFFSET, new_index);
    }
}

/* folder_retargetIndex(r2 = new index, r3 = alt index, r5 = object)
 * r4 is restored by the original's pop, so it is not written here. */
Next folder_retargetIndex(void) {
    folder_retarget_index(R5, R2, R3);
    RETURN_TO_CALLER();
}

/* ── folder_swapCursorIndex ── */
/* Swap a cursor index between two values. The field offset comes from a
 * table indexed by selector. If the current value equals valueA it becomes
 * valueB, and if it equals valueB it becomes valueA. Otherwise nothing is
 * written. */
void folder_swap_cursor_value(u32 base, u32 selector, u32 valueA, u32 valueB) {
    u32 field = off_8135078[selector / sizeof(*off_8135078)];
    u32 current = LD32(base + field);

    if (current == valueA)
        ST32(base + field, valueB);
    else if (current == valueB)
        ST32(base + field, valueA);
}

/* folder_swapCursorIndex(r0 = selector, r2 = valueA, r3 = valueB, r5 = base).
 * r4 and r6 are restored by the original's pop, so they are left untouched. */
Next folder_swapCursorIndex(void) {
    folder_swap_cursor_value(R5, R0, R2, R3);
    RETURN_TO_CALLER();
}

/* ── folder_checkChipAllowedByLimits_8135080 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_getChip8021DA8_result_sub_8135080;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_sub_8135080 call_getChip8021DA8_sub_8135080(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_sub_8135080){ R0, R1, R2 };
}

typedef struct { u32 r0, r2, r5, r7; } call_getFolderMegaChipCount_result;
/* register form: generated wrapper: getFolderMegaChipCount has no typed C interface yet */
static inline call_getFolderMegaChipCount_result call_getFolderMegaChipCount(u32 r5) {
    R5 = r5;
    GUEST_CALL(getFolderMegaChipCount);
    return (call_getFolderMegaChipCount_result){ R0, R2, R5, R7 };
}

typedef struct { u32 r0, r2, r5, r7; } call_sub_8135184_result;
/* register form: generated wrapper: countChipsInFolderById_8135184 has no typed C interface yet */
static inline call_sub_8135184_result call_sub_8135184(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(countChipsInFolderById_8135184);
    return (call_sub_8135184_result){ R0, R2, R5, R7 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_sub_8135080;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_sub_8135080 call_GetCurPETNavi_sub_8135080(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_sub_8135080){ R0, R3 };
}

typedef struct { u32 r0; } call_GetCurPETNaviStatsByte_result_sub_8135080;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_sub_8135080 call_GetCurPETNaviStatsByte_sub_8135080(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_sub_8135080){ R0 };
}

typedef struct { u32 r0, r1, r2, r7; } call_battle_CheckSpawnLimit_8135500_result;
/* register form: generated wrapper: battle_CheckSpawnLimit_8135500 has no typed C interface yet */
static inline call_battle_CheckSpawnLimit_8135500_result call_battle_CheckSpawnLimit_8135500(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_CheckSpawnLimit_8135500);
    return (call_battle_CheckSpawnLimit_8135500_result){ R0, R1, R2, R7 };
}

/* folder_checkChipAllowedByLimits_8135080: may chip_id be placed right now? Applies the per-type navi limits, the
 * mega-chip limit and the spawn-limit check. Returns the original's r0..r3; the adapter
 * sets N/Z from r0.
 *
 * The original also scans a table counting entries whose chip id matches. That count
 * never reaches a call or a result, so it is dropped. */

#define CHIP_OFF_TYPE       7      /* byte: chip type */
#define CHIP_OFF_FLAGS      9      /* byte: chip flags */
#define CHIP_FLAG_MEGA      0x20   /* mega-chip bit in CHIP_OFF_FLAGS */
#define PET_STAT_LIMIT_1    0x0B   /* navi stat that limits type-1 chips */
#define PET_STAT_LIMIT_2    0x0C   /* navi stat that limits other chip types */
#define MEGA_LIMIT          3      /* mega chips allowed in the folder */
#define MEGA_LIMIT_CODE     5      /* value reported in r2 when the mega limit is hit */

typedef struct {
    u32 r0, r1, r2, r3;
} ChipCheckResult;

/* Spawn-limit check, used when no per-type limit applies. The callee's r7 is the
 * result code when the check passes; otherwise the code is 0. */
static ChipCheckResult check_spawn_limit(u32 chip_id) {
    call_getChip8021DA8_result_sub_8135080 chip = call_getChip8021DA8_sub_8135080(chip_id);
    call_battle_CheckSpawnLimit_8135500_result spawn =
        call_battle_CheckSpawnLimit_8135500(chip.r0, chip_id);
    u32 code = (spawn.r0 != 0) ? spawn.r7 : 0;
    return (ChipCheckResult){code, spawn.r1, spawn.r0, spawn.r2};
}

/* Mega chip: count mega chips in the folder, minus the other slot's mega chip if
 * it has one, and compare with the limit. */
static ChipCheckResult check_mega_limit(u32 chip_id, u32 other_id, u32 battle) {
    call_getFolderMegaChipCount_result folder = call_getFolderMegaChipCount(battle);
    s32 mega_count = folder.r0;
    u32 r2_last = folder.r2;

    if (other_id != 0) {
        call_getChip8021DA8_result_sub_8135080 other = call_getChip8021DA8_sub_8135080(other_id);
        r2_last = other.r2;
        if (LD8(other.r0 + CHIP_OFF_FLAGS) & CHIP_FLAG_MEGA)
            mega_count--;
    }

    if (mega_count >= MEGA_LIMIT)
        return (ChipCheckResult){folder.r7, MEGA_LIMIT, MEGA_LIMIT_CODE, r2_last};
    return check_spawn_limit(chip_id);
}

/* Non-mega chip with a type: count chips of the same kind in use (via the battle
 * object) and compare with the navi's stat for that kind. */
static ChipCheckResult check_type_limit(u32 type, u32 chip_id, u32 other_id, u32 battle) {
    u32 kind = (type == 1) ? 1 : 2;
    u32 stat_index = (kind == 1) ? PET_STAT_LIMIT_1 : PET_STAT_LIMIT_2;

    call_sub_8135184_result used = call_sub_8135184(kind, battle);
    s32 count = used.r0;
    u32 r2_last = used.r2;

    if (other_id != 0) {
        call_getChip8021DA8_result_sub_8135080 other = call_getChip8021DA8_sub_8135080(other_id);
        r2_last = other.r2;
        if (LD8(other.r0 + CHIP_OFF_TYPE) == kind)
            count--;
    }

    u32 navi = call_GetCurPETNavi_sub_8135080().r0;
    u32 limit = call_GetCurPETNaviStatsByte_sub_8135080(navi, stat_index).r0;

    if (count >= (s32)limit)
        return (ChipCheckResult){used.r7, limit, type, r2_last};
    return check_spawn_limit(chip_id);
}

static ChipCheckResult check_chip_limits(u32 r0_in, u32 chip_id, u32 other_id, u32 battle) {
    call_getChip8021DA8_result_sub_8135080 chip;
    u32 type;

    /* Same chip in both slots, or no chip: reject. r0_in is passed back in r2. */
    if (chip_id == other_id)
        return (ChipCheckResult){0, chip_id, r0_in, other_id};
    if (chip_id == 0)
        return (ChipCheckResult){0, chip_id, chip_id, other_id};

    chip = call_getChip8021DA8_sub_8135080(chip_id);
    if (LD8(chip.r0 + CHIP_OFF_FLAGS) & CHIP_FLAG_MEGA)
        return check_mega_limit(chip_id, other_id, battle);

    type = LD8(chip.r0 + CHIP_OFF_TYPE);
    if (type == 0)
        return check_spawn_limit(chip_id);
    return check_type_limit(type, chip_id, other_id, battle);
}

/* folder_checkChipAllowedByLimits_8135080(r0 = r0_in, r1 = chip_id, r2 = other_id, r5 = battle object) -> r0..r3 */
Next folder_checkChipAllowedByLimits_8135080(void) {
    ChipCheckResult res = check_chip_limits(R0, R1, R2, R5);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── countChipsInFolderById_8135184 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0, R2 };
}

/* Counts the table entries whose chip has a chip-data byte at +7 equal to `wanted`.
 * The entry count is the u16 at +0x1E of `owner`. The scan always runs at least once,
 * as the original's do/while loop does. Each table entry is 0x20 bytes, starting at
 * offset 0x1C, and its chip id is bits 7..15 of the first word. */
static u32 count_matching_chips(u32 wanted, u32 owner) {
    u32 matches = 0;
    u32 entry_total = LD16(owner + 0x1E);
    u32 entry = 0;

    do {
        u32 table_word = LD32(A_word_202A020 + entry * 0x20 + 0x1C);
        u32 chip_id = (table_word & 0xFFFF) >> 7;
        u32 chip_data = call_getChip8021DA8(chip_id).r0;
        u32 chip_class = LD8(chip_data + 7);

        if (chip_class == wanted)
            matches++;
        entry++;
    } while (entry < entry_total);

    return matches;
}

/* countChipsInFolderById_8135184(r0 = wanted class, r5 = owner struct) -> r0 = match count.
 * r2 is left by the getChip call and r4-r7 are restored, so neither is written here. */
Next countChipsInFolderById_8135184(void) {
    R0 = count_matching_chips(R0, R5);
    RETURN_TO_CALLER();
}

/* ── folder_chipMoveError ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_folder_chipMoveError;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript2028A20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_folder_chipMoveError call_chatbox_runScript_803FD9C_on_eTextScript2028A20_folder_chipMoveError(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript2028A20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_folder_chipMoveError){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r10; } call_PlaySoundEffect_result_folder_chipMoveError;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_folder_chipMoveError call_PlaySoundEffect_folder_chipMoveError(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_folder_chipMoveError){ R1, R2, R3, R5, R10 };
}

/* Show the chip-move error line in the chatbox, play the error sound, and
 * mark the folder slot as rejected. The original leaves r4 holding its entry
 * value on the mode-5 rejection path, so `chatbox` starts as `entry_r4`. */
static void chip_move_error_show(u32 flag, u32 message, u32 mode, u32 index,
                                 u32 entry_r4, u32 state, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    Chatbox *chatbox = G(Chatbox, entry_r4);
    u32 script;

    if (flag == 0) {
        if (mode == 5) {
            script = 8;
        } else {
            /* Script id comes from a table indexed by the slot */
            script = LD8(A_byte_813523C + index);
            chatbox = toolkit->ChatboxPtr;
            chatbox->TextParam1 = message;
        }
    } else {
        chatbox = toolkit->ChatboxPtr;
        chatbox->TextParam1 = message;
        if (mode == 5) {
            script = 9;
        } else {
            script = 7;
            if (mode == 1)
                script = 6;
        }
    }

    /* Show the chatbox line; its r2 result is what the sound call receives. */
    call_chatbox_runScript_803FD9C_on_eTextScript2028A20_result_folder_chipMoveError text =
        call_chatbox_runScript_803FD9C_on_eTextScript2028A20_folder_chipMoveError(script, (uintptr_t)chatbox, state);
    call_PlaySoundEffect_result_folder_chipMoveError sound =
        call_PlaySoundEffect_folder_chipMoveError(SOUND_CANT_JACK_IN, text.r2);

    /* Continue with r5 as the sound call left it. */
    u32 slot = sound.r5;
    ST8(slot + 0xD, LD8(slot + 3));   /* copy the slot's byte 3 to byte 0xD */
    ST8(slot + 2, 8);                 /* mark the slot as rejected */
}

/* folder_chipMoveError: 081351F4-08135244 THUMB, bn6f asm36.s:10942
 * inputs: r0 r1 r2 r3 r4 r5 r10; outputs: r2 r5 r10 (left by the callees)
 * r4 is preserved: the original pops its entry value back from the stack. */
Next folder_chipMoveError(void) {
    u32 entry_r4 = R4;
    chip_move_error_show(R0, R1, R2, R3, entry_r4, R5, R10);
    /* register form: the callee wrappers leave r4 holding the chatbox pointer,
     * and no typed result carries r4, so the entry value is restored here */
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── tickDualTimer_8135244 ── */
/* Counts down the frame timer at oBattleObject_Chip of the object. Once that
 * timer has reached zero, counts down the second timer at
 * oBattleObject_StaminaDamageCounterDisabler instead, stopping at zero. The
 * object's other fields are left untouched. The battle-object struct is
 * assumed from the object's use; the field names are the nearest offset
 * matches. */
void tick_countdowns(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u16 primary_timer = object->Chip;
    if (primary_timer != 0) {
        object->Chip = primary_timer - 1;
        return;
    }
    u16 secondary_timer = object->StaminaDamageCounterDisabler;
    if (secondary_timer != 0)
        object->StaminaDamageCounterDisabler = secondary_timer - 1;
}

/* tickDualTimer_8135244(object) -> nothing. The caller's other registers are
 * left as they were. */
Next tickDualTimer_8135244(void) {
    tick_countdowns(R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_clampScrollToTextEnd_813525C ── */
/* chatbox struct fields (byte offsets) */
#define CHATBOX_TEXT_LINES  0x28  /* u16: number of text lines in the box */
#define CHATBOX_SCROLL_OFS  0x2A  /* u16: accumulated scroll offset */
#define CHATBOX_TOP_LINE    0x2E  /* u16: first visible text line */
#define CHATBOX_VIEW_LINES  7     /* lines shown in the chatbox window */

/* Keep the view from scrolling past the last line of text. If the text is
 * shorter than the window, or the window already ends at or past the last
 * line, nothing changes. Otherwise move the top line back by the overshoot
 * and add the same amount to the scroll offset. */
void chatbox_clamp_scroll_to_text_end(u32 chatbox) {
    s32 lineCount = (s32)LD16(chatbox + CHATBOX_TEXT_LINES);
    if (lineCount < CHATBOX_VIEW_LINES)
        return;

    s32 topLine = (s32)LD16(chatbox + CHATBOX_TOP_LINE);
    s32 lastVisibleLine = topLine + CHATBOX_VIEW_LINES;
    if (lastVisibleLine <= lineCount)
        return;

    s32 overshoot = lastVisibleLine - lineCount;
    ST16(chatbox + CHATBOX_TOP_LINE, topLine - overshoot);
    ST16(chatbox + CHATBOX_SCROLL_OFS,
         LD16(chatbox + CHATBOX_SCROLL_OFS) + overshoot);
}

/* chatbox_clampScrollToTextEnd_813525C: inputs r5 (chatbox), lr; no outputs */
Next chatbox_clampScrollToTextEnd_813525C(void) {
    chatbox_clamp_scroll_to_text_end(R5);
    RETURN_TO_CALLER();
}

/* ── battle_copyStateSlotsAndZeroNext_813527C ── */
/* Size of one data slot in bytes (toolkit/battle-state entry). */
#define SLOT_SIZE 0x20

/* register form: calls CopyByEightWords outside this file, which has no typed C interface yet */
static void copy_by_eight_words(u32 src, u32 dst, u32 size) {
    R0 = src;
    R1 = dst;
    R2 = size;
    /* register form: original writes r3=#0x20 before the call; callee preserves r3,
       so the value must appear in R3 as an output of this function */
    R3 = SLOT_SIZE;
    GUEST_CALL(CopyByEightWords);
}

/* register form: calls ZeroFillByEightWords outside this file, which has no typed C interface yet */
static void zero_fill_by_eight_words(u32 addr, u32 size) {
    R0 = addr;
    R1 = size;
    GUEST_CALL(ZeroFillByEightWords);
}

/* Copy 'count' slots of SLOT_SIZE bytes from src to dst, then zero-fill the
 * next slot at dst + count*SLOT_SIZE.  If count is zero, only the zero-fill
 * happens at dst (and r2/r3 are not written before the fill call). */
void copy_then_zero_fill(u32 src, u32 dst, u32 count) {
    if (count != 0) {
        u32 total_bytes = count * SLOT_SIZE;
        copy_by_eight_words(src, dst, total_bytes);
        dst += total_bytes;
    }
    zero_fill_by_eight_words(dst, SLOT_SIZE);
}

/* battle_copyStateSlotsAndZeroNext_813527C(r0=src, r1=dst, r2=slot_count) -> copies slots then zero-fills the next one;
 * r4-r7 preserved via push/pop, r0/r1/lr/nz/c/v clobbered. */
Next battle_copyStateSlotsAndZeroNext_813527C(void) {
    copy_then_zero_fill(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_setupPETNavis_8135314 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_battle_setupPETNavis_8135314;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_battle_setupPETNavis_8135314 call_GetCurPETNavi_battle_setupPETNavis_8135314(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_battle_setupPETNavis_8135314){ R0, R3 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsByte_result_battle_setupPETNavis_8135314;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_battle_setupPETNavis_8135314 call_GetCurPETNaviStatsByte_battle_setupPETNavis_8135314(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_battle_setupPETNavis_8135314){ R0, R3 };
}

typedef struct { u32 r4, r5, r6; } call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_setupPETNavis_8135314;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_setupPETNavis_8135314 call_battle_spawnEStructRecordsFromTable_80465A0_battle_setupPETNavis_8135314(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_setupPETNavis_8135314){ R4, R5, R6 };
}

typedef struct { u32 r2, r5; } call_battle_aiCheckPanelRangeAndDoAttack_8134930_result;
/* register form: generated wrapper: battle_aiCheckPanelRangeAndDoAttack_8134930 has no typed C interface yet */
static inline call_battle_aiCheckPanelRangeAndDoAttack_8134930_result call_battle_aiCheckPanelRangeAndDoAttack_8134930(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiCheckPanelRangeAndDoAttack_8134930);
    return (call_battle_aiCheckPanelRangeAndDoAttack_8134930_result){ R2, R5 };
}

/* Number of PET navi slots set up per battle object. */
#define PET_NAVI_SLOT_COUNT 2

/* For each of the two PET navi slots, look up the current navi's stat byte for that slot.
 * If a slot has an entry (not 0xFF):
 *   - add the upper half of the entry's word at +0x18 (32-byte records in recordTable)
 *     to the running total,
 *   - spawn the slot's eStruct records,
 *   - store the entry index in the battle object's slot field (+0x5C / +0x60),
 *   - start its AI panel-range attack (mode 0x24, timer 6),
 *   - set the slot's flag bit (0x20 / 0x40) in the object's flags word at +0x4C.
 * The total is stored at +0x64 at the end. */
static void setup_pet_navis(u32 recordTable, u32 spawnTables, u32 attackArg1,
                            u32 attackArg2, u32 attackParamTable, u32 battleObj) {
    u32 total = 0;

    for (u32 slot = 0; slot < PET_NAVI_SLOT_COUNT; slot++) {
        u32 kind = LD8(battleObj + 0xC);
        u32 statIndex = LD8(A_byte_81353B4 + kind) + slot;

        u32 navi = call_GetCurPETNavi_battle_setupPETNavis_8135314().r0;
        u32 entry = call_GetCurPETNaviStatsByte_battle_setupPETNavis_8135314(navi, statIndex).r0;
        if (entry == 0xFF)
            continue;

        total += LD32(recordTable + entry * 0x20 + 0x18) >> 16;

        call_battle_spawnEStructRecordsFromTable_80465A0_battle_setupPETNavis_8135314(LD32(spawnTables + slot * 4));

        u32 slotFieldOffset = LD32(A_off_813539C + slot * 4);
        ST16(battleObj + slotFieldOffset, entry);

        u32 attackParam = LD32(attackParamTable + slot * 4);
        call_battle_aiCheckPanelRangeAndDoAttack_8134930(0x24, attackArg1, attackArg2,
                                                         slot, 6, battleObj, attackParam);

        u32 slotFlag = LD32(A_byte_81353A8 + slot * 4);
        ST32(battleObj + 0x4C, LD32(battleObj + 0x4C) | slotFlag);
    }

    ST32(battleObj + 0x64, total);
}

/* battle_setupPETNavis_8135314(r0 = record table, r1 = spawn tables, r2/r3 = attack args,
 *                              r4 = attack param table, r5 = battle object); r4-r7 preserved
 * (the callees overwrite them; the original restores them with its final pop). */
Next battle_setupPETNavis_8135314(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    setup_pet_navis(R0, R1, R2, R3, savedR4, savedR5);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_alignRowOffsetCheckSN3_81353DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 check_result, check_context; } call_battle_alignRowCheck_81348DC_result;
/* register form: generated wrapper: battle_alignRowCheck_81348DC has no typed C interface yet */
static inline call_battle_alignRowCheck_81348DC_result call_battle_alignRowCheck_81348DC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_alignRowCheck_81348DC);
    return (call_battle_alignRowCheck_81348DC_result){ R2, R5 };
}

/* Fixed arguments of the row-alignment check. Their game meanings are not known yet,
 * so they are named by position and keep the original's values. */
enum {
    ALIGN_CHECK_ARG_FIRST = 0x24,
    ALIGN_CHECK_ARG_SECOND = 0xA5,
    ALIGN_CHECK_ARG_THIRD = 0x28,
    ALIGN_CHECK_ARG_FOURTH = 4,
    ALIGN_PANEL_COLUMN = 6,
};

/* battleObject_alignRowOffsetCheckSN3_81353DC: 081353DC-081353F0 THUMB, bn6f asm36.s:11230
 * Calls battle_alignRowCheck_81348DC with fixed arguments and the panel column 6.
 * The original pops its saved value on return, so the caller's value comes back as it was on entry. */
typedef struct {
    u32 check_result;
    u32 preserved_value;
    u32 check_context;
} align_row_offset_result;

static align_row_offset_result battleObject_alignRowOffsetCheckSN3(u32 preserved_value, u32 check_context_in) {
    call_battle_alignRowCheck_81348DC_result res =
        call_battle_alignRowCheck_81348DC(ALIGN_CHECK_ARG_FIRST, ALIGN_CHECK_ARG_SECOND,
                                          ALIGN_CHECK_ARG_THIRD, ALIGN_CHECK_ARG_FOURTH,
                                          ALIGN_PANEL_COLUMN, check_context_in);

    align_row_offset_result out;
    out.check_result = res.check_result;
    out.preserved_value = preserved_value;   /* restored from the stack by the original's pop */
    out.check_context = res.check_context;
    return out;
}

/* battleObject_alignRowOffsetCheckSN3_81353DC: inputs r5 lr, outputs r2 r4 r5 */
Next battleObject_alignRowOffsetCheckSN3_81353DC(void) {
    align_row_offset_result res = battleObject_alignRowOffsetCheckSN3(R4, R5);
    R2 = res.check_result;
    R4 = res.preserved_value;
    R5 = res.check_context;
    RETURN_TO_CALLER();
}

/* ── battle_aiRunTurnHandler_81353F0 ── */
/* Panel-range routine arguments. Their game meaning is not yet known, so they are
 * named by position. PANEL_RANGE_COUNT is the number of panels the routine checks. */
enum {
    PANEL_RANGE_ARG_0 = 0x24,
    PANEL_RANGE_ARG_1 = 0xA5,
    PANEL_RANGE_ARG_2 = 0x28,
    PANEL_RANGE_COUNT = 6
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result; } call_battle_aiCheckPanelRangeAndDoAttack_8134930_result_battle_aiRunTurnHandler_81353F0;
/* register form: generated wrapper: battle_aiCheckPanelRangeAndDoAttack_8134930 has no typed C interface yet */
static inline call_battle_aiCheckPanelRangeAndDoAttack_8134930_result_battle_aiRunTurnHandler_81353F0 call_battle_aiCheckPanelRangeAndDoAttack_8134930_battle_aiRunTurnHandler_81353F0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiCheckPanelRangeAndDoAttack_8134930);
    return (call_battle_aiCheckPanelRangeAndDoAttack_8134930_result_battle_aiRunTurnHandler_81353F0){ R2 };
}

/* Forwards the turn to the panel-range attack routine. The first three arguments are
 * fixed (PANEL_RANGE_ARG_0..2), then the sub-mode, the panel count and the turn argument.
 * Returns the routine's result. */
static u32 battle_ai_run_turn(u32 panel_context, u32 sub_mode, u32 turn_arg) {
    return call_battle_aiCheckPanelRangeAndDoAttack_8134930_battle_aiRunTurnHandler_81353F0(
        PANEL_RANGE_ARG_0,
        PANEL_RANGE_ARG_1,
        PANEL_RANGE_ARG_2,
        sub_mode,
        PANEL_RANGE_COUNT,
        turn_arg,
        panel_context).result;
}

/* battle_aiRunTurnHandler_81353F0 (r0 = panel context, r1 = arg, r5 = arg) -> r2.
 * r5 and r6 come back from the callee unchanged, so they need no handling here. */
Next battle_aiRunTurnHandler_81353F0(void) {
    /* register form: the callee wrapper overwrites r4 and r7 with its own arguments,
     * but the original restores them with pop, so the entry values are kept and written back. */
    u32 entry_r4 = R4;
    u32 entry_r7 = R7;
    R2 = battle_ai_run_turn(R0, R1, R5);
    R4 = entry_r4;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8135404 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_CopyByEightWords_result_sub_8135404;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_sub_8135404 call_CopyByEightWords_sub_8135404(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_sub_8135404){ R2, R3 };
}

/* Field offsets of the history object (r5). Names are inferred from use. */
#define oHistory_Last    0x5C   /* word: last slot of the span (r4 in the original) */
#define oHistory_Cursor  0x60   /* word: current slot index; 0xFFFF = none */
#define oHistory_Marker  0x1C   /* halfword: marked slot index; 0xFFFF = none */
#define oHistory_Offset  0x20   /* halfword: offset output */
#define oHistory_Span    0x24   /* halfword: span size, capped at 0x17 */

#define HISTORY_NONE        0xFFFF
#define HISTORY_SLOT_BYTES  0x20   /* one slot is 8 words */

/* Address of history slot `index`. */
static u32 history_slot(u32 index) {
    return A_word_202A020 + HISTORY_SLOT_BYTES * index;
}

/* Move the cursor slot to the far end of the span (up or down), shifting the
 * slots in between by one, keep the marker on its slot, and update the
 * offset and span outputs. Returns the value r2 must hold on exit. */
static u32 update_history(u32 obj, u32 entry_r2) {
    u32 cursor = LD32(obj + oHistory_Cursor);
    if (cursor == HISTORY_NONE)
        return entry_r2;

    /* Save the cursor slot in the scratch buffer. */
    u32 copy_r2 = call_CopyByEightWords_sub_8135404(history_slot(cursor), A_unk_203768C,
                                        HISTORY_SLOT_BYTES).r2;
    u32 last = LD32(obj + oHistory_Last);
    u32 new_cursor;

    if ((s32)last < (s32)cursor) {
        /* Cursor is above last: the cursor slot moves down to last+1. */
        u32 slot = cursor;
        u32 stop = last + 1;
        while (slot != stop) {
            copy_r2 = call_CopyByEightWords_sub_8135404(history_slot(slot - 1), history_slot(slot),
                                            HISTORY_SLOT_BYTES).r2;
            slot--;
        }
        copy_r2 = call_CopyByEightWords_sub_8135404(A_unk_203768C, history_slot(slot),
                                        HISTORY_SLOT_BYTES).r2;

        /* Keep the marker on its slot when it lies inside the moved range. */
        u32 marker = LD16(obj + oHistory_Marker);
        if (marker != HISTORY_NONE && (s32)marker >= (s32)last && (s32)marker <= (s32)cursor)
            ST16(obj + oHistory_Marker, marker + 1);

        new_cursor = last + 1;
    } else {
        /* Cursor is at or below last: the cursor slot moves up to last. */
        u32 slot = cursor;
        do {
            copy_r2 = call_CopyByEightWords_sub_8135404(history_slot(slot + 1), history_slot(slot),
                                            HISTORY_SLOT_BYTES).r2;
            slot++;
        } while ((s32)last > (s32)slot);
        copy_r2 = call_CopyByEightWords_sub_8135404(A_unk_203768C, history_slot(slot),
                                        HISTORY_SLOT_BYTES).r2;

        u32 marker = LD16(obj + oHistory_Marker);
        if (marker != HISTORY_NONE && (s32)marker >= (s32)cursor && (s32)marker <= (s32)last)
            ST16(obj + oHistory_Marker, marker - 1);
        ST32(obj + oHistory_Last, last - 1);

        new_cursor = last;
    }
    ST32(obj + oHistory_Cursor, new_cursor);

    /* r2 is the callee's leftover unless the span branch below sets it. */
    u32 out_r2 = copy_r2;
    u32 span = LD16(obj + oHistory_Span);
    if ((s32)new_cursor > (s32)span) {
        out_r2 = span + 7;
        if ((s32)new_cursor < (s32)out_r2) {
            /* Inside the span: the offset is the distance from its base. */
            ST16(obj + oHistory_Offset, new_cursor - span);
            return out_r2;
        }
    }

    /* Outside the span: step by one, or by six once the span is at its cap. */
    u32 step = 1;
    u32 new_span = new_cursor - 1;
    if ((s32)new_span > 0x17) {
        step = 6;
        new_span = 0x17;
    }
    ST16(obj + oHistory_Span, new_span);
    ST16(obj + oHistory_Offset, step);
    return out_r2;
}

/* sub_8135404(r5 = history object, r2 = entry r2) -> r2.
 * r4 and r5 are restored by the original's pop, so they are left untouched. */
Next sub_8135404(void) {
    R2 = update_history(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battle_CheckSpawnLimit_8135500 ── */
/* battle_CheckSpawnLimit_8135500: Count battle objects whose alliance matches a given value,
 * bucketed by HP tier, then check whether the current object's tier bucket
 * would exceed the per-tier spawn limit.
 *
 * A_word_202A020 is an array of 30 battle objects (stride 0x20).
 *   oBattleObject_ContactPanelOffsetX (u16): alliance ID stored in bits 7..15
 *   oBattleObject_PreventAnim (u32): HP stored in bits 16..31 (tier category)
 * The current object has its own tier byte at oBattleObject_CurState.
 *
 * Tier thresholds: <=0x13, <=0x1D, <=0x27, <=0x31, else (buckets 0-4)
 * Tier limits:     5, 4, 3, 2, 1
 *
 * Returns:
 *   exceeded: 1 if the limit is reached, 0 otherwise
 *   count:    the capped limit (exceeded), or the new count with this object added
 *   bucket:   the overflowing bucket 0-4 (exceeded), or the caller's bucket unchanged
 */

typedef struct {
    u32 exceeded;
    u32 count;
    u32 bucket;
} TierResult;

static TierResult check_tier_limit(u32 current_object_addr, u32 alliance_id, u32 caller_bucket) {
    BattleObject *current_object = G(BattleObject, current_object_addr);
    /* Per-bucket counts of matching objects, and the spawn limit of each bucket */
    u32 bucket_counts[5] = {0, 0, 0, 0, 0};
    const u32 tier_limits[5] = {5, 4, 3, 2, 1};

    u32 object_array = A_word_202A020;
    for (u32 byte_offset = 0; byte_offset < 0x3C0; byte_offset += 0x20) {
        BattleObject *object = G(BattleObject, object_array + byte_offset);

        /* Alliance ID: bits 7..15 of the u16 field at oBattleObject_ContactPanelOffsetX */
        u32 object_alliance = LD16((uintptr_t)object + oBattleObject_ContactPanelOffsetX) >> 7;
        if (object_alliance != alliance_id)
            continue;

        /* HP tier: upper 16 bits of the u32 field at oBattleObject_PreventAnim */
        u32 object_hp_tier = LD32((uintptr_t)object + oBattleObject_PreventAnim) >> 16;

        if (object_hp_tier <= 0x13)       bucket_counts[0]++;
        else if (object_hp_tier <= 0x1D)  bucket_counts[1]++;
        else if (object_hp_tier <= 0x27)  bucket_counts[2]++;
        else if (object_hp_tier <= 0x31)  bucket_counts[3]++;
        else                              bucket_counts[4]++;
    }

    /* Tier byte of the current object, at oBattleObject_CurState */
    u32 current_hp_tier = current_object->CurState;
    u32 current_bucket;
    if (current_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET0_MAX)       current_bucket = 0;
    else if (current_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET1_MAX)  current_bucket = 1;
    else if (current_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET2_MAX)  current_bucket = 2;
    else if (current_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET3_MAX)  current_bucket = 3;
    else                               current_bucket = 4;

    /* Check whether adding the current object would exceed its bucket's limit */
    u32 new_count = bucket_counts[current_bucket] + 1;
    TierResult result;
    if (new_count > tier_limits[current_bucket]) {
        /* Limit reached: report the capped count and the overflowing bucket */
        result.exceeded = 1;
        result.count    = tier_limits[current_bucket];
        result.bucket   = current_bucket;
    } else {
        /* Room available: report the new count; the caller's bucket passes through */
        result.exceeded = 0;
        result.count    = new_count;
        result.bucket   = caller_bucket;
    }
    return result;
}

/* battle_CheckSpawnLimit_8135500(current object, alliance ID, caller bucket)
 *   -> exceeded flag, count, bucket */
Next battle_CheckSpawnLimit_8135500(void) {
    TierResult res = check_tier_limit(R0, R1, R2);
    R0 = res.exceeded;
    R1 = res.count;
    R2 = res.bucket;
    RETURN_TO_CALLER();
}

/* ── submenu_isOpen_81355D8 ── */
/* Submenu state byte value that the original compares against (0x20). */
#define SUBMENU_STATE_0X20 0x20

/* Returns 0 when sSubmenu holds 0x20, otherwise 1. The Z flag that the
 * caller sees is set exactly when this returns 0. */
static u32 submenu_state_not_0x20(void) {
    u8 state = sSubmenu.idx_00;
    if (state == SUBMENU_STATE_0X20)
        return 0;
    return 1;
}

/* submenu_isOpen_81355D8(lr) -> flags nz (r1 is clobbered, so only nz is set) */
Next submenu_isOpen_81355D8(void) {
    u32 result = submenu_state_not_0x20();
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── registerBattleStartScript_81355EC ── */
/* battle_setupPETNavis_8135314 is the underlying "register a script block" routine; it lives outside this file
 * and currently has no typed C interface, so the simplest helper is a register-form passthrough. */
/* register form: calls battle_setupPETNavis_8135314 outside this file, which has no typed C interface yet */
static void call_sub_8135314(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    R0 = arg0;
    R1 = arg1;
    R2 = arg2;
    R3 = arg3;
    R4 = arg4;
    GUEST_CALL(battle_setupPETNavis_8135314);
}

/* Register the Battle Start script: source data table, script byte-pool base, total script length,
 * step count, and the init-record pointer. Clobbers r0..r3 (battle_setupPETNavis_8135314 may use them); r4..r7
 * are preserved exactly as before the call (they are inputs and outputs). */
Next registerBattleStartScript_81355EC(void) {
    /* Save the incoming r4..r7 across the call. The original only pushes {r4, lr} since r4 is
     * the only callee-clobbered among the preserved set, but we keep the contract clean. */
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;

    call_sub_8135314(A_word_202A020, A_off_8135604, 0xA5, 0x28, A_byte_8135610);

    R4 = r4; R5 = r5; R6 = r6; R7 = r7;
    RETURN_TO_CALLER();
}

/* ── beastsp_dispatchHandler_81356D4 ── */
/* Handler addresses in the table are Thumb addresses (bit 0 set), as the original stores them.
 * Table entry = A_off_81356E8 + the battle object's dispatch index (used as a byte offset). */
static u32 beastsp_handler_address(BattleObject *object) {
    u8 dispatch_index = object->Index;
    return off_81356E8[dispatch_index / sizeof(*off_81356E8)]; /* Handler address table in ROM */
}

/* Calls guest code at address (mov lr, pc; bx r0). The callee reads and writes the guest
 * registers directly, so its results are left in place for the caller. */
void call_guest_handler(u32 address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(address);
}

/* Run the beastsp handler selected by the battle object's dispatch byte. */
static void dispatch_beastsp_handler(BattleObject *object) {
    call_guest_handler(beastsp_handler_address(object));
}

/* beastsp_dispatchHandler_81356D4: 081356D4-081356F4 THUMB, bn6f asm36.s:11614
 * Tail of the original push {lr} / pop {pc} pair is handled by RETURN_TO_CALLER(). */
Next beastsp_dispatchHandler_81356D4(void) {
    dispatch_beastsp_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initNaviCustomizerScene_81356F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_zeroFillVRAM_result;
/* register form: generated wrapper: zeroFillVRAM has no typed C interface yet */
static inline call_zeroFillVRAM_result call_zeroFillVRAM(void) {
    GUEST_CALL(zeroFillVRAM);
    return (call_zeroFillVRAM_result){ R2, R3 };
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(u32 toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(A_eToolkit);
}

typedef struct { u32 r3; } call_toolkit_applyOverlayPalette_80015FC_result;
/* register form: generated wrapper: toolkit_applyOverlayPalette_80015FC has no typed C interface yet */
static inline call_toolkit_applyOverlayPalette_80015FC_result call_toolkit_applyOverlayPalette_80015FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
    return (call_toolkit_applyOverlayPalette_80015FC_result){ R3 };
}

typedef struct { u32 r2; } call_zeroFill_e2009740_result;
u32 zero_fill_toolkit_buffer(u32 toolkit);
/* register form: generated wrapper: zeroFill_e2009740 runs its typed function zero_fill_toolkit_buffer directly (the adapter's statements, no GUEST_CALL) */
static inline call_zeroFill_e2009740_result call_zeroFill_e2009740(void) {
    R2 = zero_fill_toolkit_buffer(R10);
    return (call_zeroFill_e2009740_result){ R2 };
}

typedef struct { u32 r2, r3, r5; } call_SetScreenFade_result_battle_initNaviCustomizerScene_81356F4;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_initNaviCustomizerScene_81356F4 call_SetScreenFade_battle_initNaviCustomizerScene_81356F4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_initNaviCustomizerScene_81356F4){ R2, R3, R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_resetEStructRecords_8046664_result;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result call_battle_resetEStructRecords_8046664(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: storeWorkByte_813B920 has no typed C interface yet */
static inline void call_sub_813B920_battle_initNaviCustomizerScene_81356F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(storeWorkByte_813B920);
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_CheckKeyItem_result_battle_initNaviCustomizerScene_81356F4;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result_battle_initNaviCustomizerScene_81356F4 call_CheckKeyItem_battle_initNaviCustomizerScene_81356F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result_battle_initNaviCustomizerScene_81356F4){ R0, R3, R4, R5, R6, R7 };
}

u32 get_indexed_data_table_getIndexedDataTable_813B9E0(u32 index);
/* generated wrapper: getIndexedDataTable_813B9E0 calls its typed function get_indexed_data_table_getIndexedDataTable_813B9E0 directly (C values, no guest registers) */
static inline u32 call_getIndexedDataTable_813B9E0(u32 index) {
    return get_indexed_data_table_getIndexedDataTable_813B9E0(index);
}

typedef struct { u32 r5, r7; } call_battle_loadNaviCustomizerGfx_result;
/* register form: generated wrapper: battle_loadNaviCustomizerGfx has no typed C interface yet */
static inline call_battle_loadNaviCustomizerGfx_result call_battle_loadNaviCustomizerGfx(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_loadNaviCustomizerGfx);
    return (call_battle_loadNaviCustomizerGfx_result){ R5, R7 };
}

void copy_toolkit_buffers(u32 toolkit);
/* generated wrapper: sub_813BAA8 calls its typed function copy_toolkit_buffers directly (C values, no guest registers) */
static inline void call_sub_813BAA8(void) {
    copy_toolkit_buffers(A_eToolkit);
}

void copy_work_block(void);
/* generated wrapper: battle_copyWorkBlockToBattleWork_813676C calls its typed function copy_work_block directly (C values, no guest registers) */
static inline void call_sub_813676C(void) {
    copy_work_block();
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_813660C_result_battle_initNaviCustomizerScene_81356F4;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_sub_813660C_result_battle_initNaviCustomizerScene_81356F4 call_sub_813660C_battle_initNaviCustomizerScene_81356F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_sub_813660C_result_battle_initNaviCustomizerScene_81356F4){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_navicust_drawBoardTilemap_result_battle_initNaviCustomizerScene_81356F4;
u32 draw_board_tilemap(u32 arg, u32 toolkit);
/* register form: generated wrapper: navicust_drawBoardTilemap runs its typed function draw_board_tilemap directly (the adapter's statements, no GUEST_CALL) */
static inline call_navicust_drawBoardTilemap_result_battle_initNaviCustomizerScene_81356F4 call_navicust_drawBoardTilemap_battle_initNaviCustomizerScene_81356F4(u32 r0) {
    R0 = r0;
    R2 = draw_board_tilemap(R0, R10);
    return (call_navicust_drawBoardTilemap_result_battle_initNaviCustomizerScene_81356F4){ R2, R4, R5, R6, R7 };
}

void set_pose_from_table(u32 obj);
/* register form: generated wrapper: navicust_setObjPoseFromTable_81362F8 runs its typed function set_pose_from_table directly (the adapter's statements, no GUEST_CALL) */
static inline void call_sub_81362F8_battle_initNaviCustomizerScene_81356F4(u32 r5) {
    R5 = r5;
    set_pose_from_table(R5);
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_navicust_giveKeyItem14C_result;
/* register form: generated wrapper: navicust_giveKeyItem14C has no typed C interface yet */
static inline call_navicust_giveKeyItem14C_result call_navicust_giveKeyItem14C(u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(navicust_giveKeyItem14C);
    return (call_navicust_giveKeyItem14C_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_submenu_rebuildKeyItemList_result;
/* register form: generated wrapper: submenu_rebuildKeyItemList has no typed C interface yet */
static inline call_submenu_rebuildKeyItemList_result call_submenu_rebuildKeyItemList(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_rebuildKeyItemList);
    return (call_submenu_rebuildKeyItemList_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result call_battle_spawnEStructRecordsFromTable_80465A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result){ R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlayMusic_result;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result call_PlayMusic(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Initialize the Navi Customizer screen: clear VRAM/GFX, set up render info,
 * configure fade, populate the screen state struct, draw the board, and play
 * the customizer BGM. */
static void init_navi_customizer(u32 r5, u32 r9, u32 r10_addr, u32 r11, u32 r12) {
    Toolkit *r10 = G(Toolkit, r10_addr);
    /* Clear VRAM and tile/palette buffers. */
    call_zeroFillVRAM();
    call_ZeroFill_byte_3001960();
    call_ZeroFillGFX30025c0();

    /* Apply overlay palette for the customizer layer. */
    call_toolkit_applyOverlayPalette_80015FC(0x10);

    /* Set up render info: assign BG0 and clear scrolling registers. */
    RenderInfo *render_info = r10->RenderInfoPtr;
    render_info->LCDControl = 0xDF40;
    render_info->BGScrollXOffset = 0;
    render_info->BGScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    /* Clear the screen buffer region. */
    call_zeroFill_e2009740();

    /* Configure display/palette settings block. */
    S200F3A0 *unk = G(S200F3A0, r10->Unk200f3a0_Ptr);
    unk->Unk_09 = 0x2F;
    unk->Unk_0a = 0x3F;
    unk->Unk_0b = 0x3F;
    unk->Unk_03 = 6;
    unk->Unk_07 = 0;
    unk->Unk_02 = 0xF0;
    unk->Unk_06 = 0xE;

    /* Set screen mode fields. */
    ST8(r5 + 1, 4);
    ST8(r5 + 2, 0);

    /* Begin fade-in. */
    call_SetScreenFade_battle_initNaviCustomizerScene_81356F4(8, 0x10);

    /* Reset all E-Struct records. */
    call_battle_resetEStructRecords_8046664();

    /* Clear screen-state fields. */
    ST8(r5 + 0x17, 0);
    ST8(r5 + 0x0C, 0);
    ST8(r5 + 0x13, 0);
    ST16(r5 + 0x1E, 0);
    ST16(r5 + 0x20, 0);
    ST16(r5 + 0x24, 0);
    ST16(r5 + 0x22, 0);
    ST16(r5 + 0x26, 0);
    ST16(r5 + 0x38, 0);
    ST16(r5 + 0x3A, 0);
    ST8(r5 + 0x0D, 0);
    ST8(r5 + 0x0E, 0);
    ST8(r5 + 0x14, 0);
    ST16(r5 + 0x30, 0);
    ST16(r5 + 0x32, 0);

    /* Query the number of owned Navi Customizers. */
    call_sub_813B920_battle_initNaviCustomizerScene_81356F4(0);
    ST8(r5 + 0x10, 0);

    /* Check whether the Navi Customizer key item was obtained. */
    call_CheckKeyItem_result_battle_initNaviCustomizerScene_81356F4 ki = call_CheckKeyItem_battle_initNaviCustomizerScene_81356F4(0x71);
    ST8(r5 + 0x0F, ki.r0);

    /* Retrieve the indexed data table for customizer content. */
    u32 data_table = call_getIndexedDataTable_813B9E0(ki.r0);
    ST32(r5 + 0x44, data_table);

    /* Load Navi Customizer tile graphics. */
    call_battle_loadNaviCustomizerGfx_result gfx = call_battle_loadNaviCustomizerGfx(r5);

    /* Set up internal sub-screen state. */
    call_sub_813BAA8();
    call_sub_813676C();

    /* Initialize the sub-screen state struct. */
    call_sub_813660C_result_battle_initNaviCustomizerScene_81356F4 sub60c = call_sub_813660C_battle_initNaviCustomizerScene_81356F4(0);

    /* Draw the Navi Customizer board tilemap. */
    call_navicust_drawBoardTilemap_result_battle_initNaviCustomizerScene_81356F4 tile = call_navicust_drawBoardTilemap_battle_initNaviCustomizerScene_81356F4(0);

    /* Refresh customizer display elements. */
    call_sub_81362F8_battle_initNaviCustomizerScene_81356F4(tile.r5);

    /* Process the Navi Customizer key-item grant routine. */
    call_navicust_giveKeyItem14C(tile.r5, tile.r7, r9, r11, r12);

    /* Rebuild the key-item list display. */
    call_submenu_rebuildKeyItemList_result rebuild = call_submenu_rebuildKeyItemList(tile.r5);

    /* Spawn E-Struct records from the customizer table. */
    call_battle_spawnEStructRecordsFromTable_80465A0_result spawn =
        call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_8135628);

    /* Play the Navi Customizer BGM. */
    call_PlayMusic(SONG_NAVI_CUSTOMIZER, spawn.r2);
}

/* battle_initNaviCustomizerScene_81356F4
 * (r5 = state ptr, r9/r10/r11/r12 = toolkit and caller regs) -> outputs: r5 r8 r9 r10 r11 r12 */
Next battle_initNaviCustomizerScene_81356F4(void) {
    init_navi_customizer(R5, R9, R10, R11, R12);
    RETURN_TO_CALLER();
}

/* ── beastsp_dispatchHandler_81357C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_beastsp_dispatchHandler_81357C4;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_beastsp_dispatchHandler_81357C4 call_entity_runAllUpdateHandlers_80465BC_beastsp_dispatchHandler_81357C4(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_beastsp_dispatchHandler_81357C4){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result_beastsp_dispatchHandler_81357C4;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_beastsp_dispatchHandler_81357C4 call_battle_updateEStructSprites_80465F8_beastsp_dispatchHandler_81357C4(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_beastsp_dispatchHandler_81357C4){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* beastsp_dispatchHandler_81357C4: 081357C4-0813581C THUMB
 * Runs the BeastSP state handler selected by the byte at object+2, then
 * refreshes the entity update handlers and the battle sprites.
 * Register contract: see the adapter. Handler table: A_off_81357E0 (word entries). */

/* register form: the handler is called through its code address (mov lr, pc; bx r0),
 * with r0 = handler address and r1 = the state offset, as the original sets them. */
static void call_state_handler(u32 handler, u32 offset) {
    R0 = handler;
    R1 = offset;
    GUEST_CALL_ADDR(handler);
}

/* object: the entity pointer the original keeps in r5. */
static void dispatch_state_handler(u32 object) {
    /* The state byte at +2 is a byte offset into the table (4-byte entries). */
    u32 offset = LD8(object + 2);
    u32 handler = LD32(A_off_81357E0 + offset);

    call_state_handler(handler, offset);

    /* Results are left in the guest registers by the wrappers, as in the original. */
    call_entity_runAllUpdateHandlers_80465BC_beastsp_dispatchHandler_81357C4();
    call_battle_updateEStructSprites_80465F8_beastsp_dispatchHandler_81357C4();
}

/* beastsp_dispatchHandler_81357C4(r5 = object) -> r5 r8 r9 r10 r11 r12 */
Next beastsp_dispatchHandler_81357C4(void) {
    dispatch_state_handler(R5);
    RETURN_TO_CALLER();
}

/* ── sub_813581C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_813581C;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_813581C call_IsScreenFadeActive_sub_813581C(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_813581C){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_navicust_getCellProgramId_result;
/* register form: generated wrapper: navicust_getCellProgramId has no typed C interface yet */
static inline call_navicust_getCellProgramId_result call_navicust_getCellProgramId(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_getCellProgramId);
    return (call_navicust_getCellProgramId_result){ R4, R5, R8, R9, R10, R11, R12 };
}

/* Mark the navicust cell at r5 with program value 4, unless a screen fade is running.
 * navicust_getCellProgramId returns the cell pointer in its r5, which the store uses. */
static void mark_cell_after_fade(u32 cell_ptr) {
    /* IsScreenFadeActive: Z set when no fade is active */
    if (call_IsScreenFadeActive_sub_813581C().z)
        return;

    call_navicust_getCellProgramId_result cell = call_navicust_getCellProgramId(cell_ptr);
    ST8(cell.r5 + 2, 4);
}

/* sub_813581C(r5 = cell pointer, r10 preserved) */
Next sub_813581C(void) {
    mark_cell_after_fade(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_handleBoardInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_IsButtonPressed_result_navicust_handleBoardInput;
/* register form: generated wrapper: IsButtonPressed has no typed C interface yet */
static inline call_IsButtonPressed_result_navicust_handleBoardInput call_IsButtonPressed_navicust_handleBoardInput(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsButtonPressed);
    return (call_IsButtonPressed_result_navicust_handleBoardInput){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r10; } call_object_setState30IfAnyUnk2004190EntryActive_result;
void set_state30_if_entry_active(u32 obj);
/* register form: generated wrapper: object_setState30IfAnyUnk2004190EntryActive runs its typed function set_state30_if_entry_active directly (the adapter's statements, no GUEST_CALL) */
static inline call_object_setState30IfAnyUnk2004190EntryActive_result call_object_setState30IfAnyUnk2004190EntryActive(u32 r5) {
    R5 = r5;
    set_state30_if_entry_active(R5);
    return (call_object_setState30IfAnyUnk2004190EntryActive_result){ R5, R10 };
}

typedef struct { u32 r5, r10; } call_navicust_boardCursorUp_result;
void navicust_board_cursor_up(u32 sound_arg2, u32 board);
/* register form: generated wrapper: navicust_boardCursorUp runs its typed function navicust_board_cursor_up directly (the adapter's statements, no GUEST_CALL) */
static inline call_navicust_boardCursorUp_result call_navicust_boardCursorUp(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    navicust_board_cursor_up(R2, R5);
    return (call_navicust_boardCursorUp_result){ R5, R10 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_navicust_getCellProgramId_result_navicust_handleBoardInput;
/* register form: generated wrapper: navicust_getCellProgramId has no typed C interface yet */
static inline call_navicust_getCellProgramId_result_navicust_handleBoardInput call_navicust_getCellProgramId_navicust_handleBoardInput(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_getCellProgramId);
    return (call_navicust_getCellProgramId_result_navicust_handleBoardInput){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r10; } call_beastsp_feedBoardCodeInput_result;
/* register form: generated wrapper: beastsp_feedBoardCodeInput has no typed C interface yet */
static inline call_beastsp_feedBoardCodeInput_result call_beastsp_feedBoardCodeInput(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(beastsp_feedBoardCodeInput);
    return (call_beastsp_feedBoardCodeInput_result){ R5, R10 };
}

typedef struct { u32 r5, r10; } call_navicust_boardInputCancelExit_result;
/* register form: generated wrapper: navicust_boardInputCancelExit has no typed C interface yet */
static inline call_navicust_boardInputCancelExit_result call_navicust_boardInputCancelExit(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(navicust_boardInputCancelExit);
    return (call_navicust_boardInputCancelExit_result){ R5, R10 };
}

typedef struct { u32 r5, r10; } call_navicust_handleBoardConfirm_result;
void handle_board_confirm(u32 menu);
/* register form: generated wrapper: navicust_handleBoardConfirm runs its typed function handle_board_confirm directly (the adapter's statements, no GUEST_CALL) */
static inline call_navicust_handleBoardConfirm_result call_navicust_handleBoardConfirm(u32 r5) {
    R5 = r5;
    handle_board_confirm(R5);
    return (call_navicust_handleBoardConfirm_result){ R5, R10 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_navicust_handleBoardInput;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_navicust_handleBoardInput call_PlaySoundEffect_navicust_handleBoardInput(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_navicust_handleBoardInput){ R4, R5, R6, R7, R10 };
}

/* register form: generated wrapper: navicust_loadSelectedCellParams has no typed C interface yet */
static inline void call_navicust_loadSelectedCellParams(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_loadSelectedCellParams);
}

typedef struct { u32 r5; } call_sub_8135F5C_result;
/* register form: generated wrapper: sub_8135F5C has no typed C interface yet */
static inline call_sub_8135F5C_result call_sub_8135F5C(void) {
    GUEST_CALL(sub_8135F5C);
    return (call_sub_8135F5C_result){ R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_813660C_result_navicust_handleBoardInput;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_sub_813660C_result_navicust_handleBoardInput call_sub_813660C_navicust_handleBoardInput(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_sub_813660C_result_navicust_handleBoardInput){ R4, R5, R6, R7 };
}

u32 draw_board_tilemap(u32 arg, u32 toolkit);
/* generated wrapper: navicust_drawBoardTilemap calls its typed function draw_board_tilemap directly (C values, no guest registers) */
static inline void call_navicust_drawBoardTilemap_navicust_handleBoardInput(u32 arg) {
    draw_board_tilemap(arg, A_eToolkit);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; } call_menu_adjustCursorOrValue_811F7F8_result;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result call_menu_adjustCursorOrValue_811F7F8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12 };
}

u32 navicust_moveDirCode(u32 flagArg, u32 obj);
/* register form: generated wrapper: navicust_getMoveDir runs its typed function navicust_moveDirCode directly (the adapter's statements, no GUEST_CALL) */
static inline u32 call_navicust_getMoveDir(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    R0 = navicust_moveDirCode(R1, R5);
    return R0;
}

/* NavCust board input handler: processes joypad input for the in-battle NavCust board,
 * dispatching SELECT/START/A/B and D-pad navigation, updating the board cursor and
 * committing position snapshots at the end of each frame. */

static void navicust_board_handle_input(u32 object, u32 toolkit_addr, u32 initial_r2) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    /* Mirror current (x, y) into the "previous" slots. */
    ST16(object + 0x22, LD16(object + 0x20));
    ST16(object + 0x26, LD16(object + 0x24));

    bool need_state_check = true;
    /* The original keeps r4 (push {r4,lr}; mov r4, #0; mov r4, r1 after a cursor move) and
     * navicust_getMoveDir reads it as r1 (nonzero = skip the cursor-delta computation). */
    u32 moveFlag = 0;

    if (LD8(object + 0xD) != 0) {
        /* Object is busy (awaiting animation) – skip all input. */
    } else {
        /* SELECT – open the object's state-30 sub-menu if any entry is active. */
        if (!call_IsButtonPressed_navicust_handleBoardInput(JOYPAD_SELECT).z) {
            call_object_setState30IfAnyUnk2004190EntryActive(object);
            need_state_check = false;
        } else if (!call_IsButtonPressed_navicust_handleBoardInput(JOYPAD_START).z) {
            /* START – move cursor up, then read the new cell's program ID. */
            call_navicust_getCellProgramId_navicust_handleBoardInput(
                call_navicust_boardCursorUp(initial_r2, object).r5);
            need_state_check = false;
        } else {
            Joypad *joypad = toolkit->JoypadPtr;
            if ((joypad->Held & 0x10) != 0) {
                /* Code-input mode bit held – feed the board code to beast-spirit. */
                call_beastsp_feedBoardCodeInput(joypad->Pressed, object);
                need_state_check = false;
            } else {
                /* Clear the "cancel pending" flag. */
                ST8(object + 0x17, 0);

                if (!call_IsButtonPressed_navicust_handleBoardInput(JOYPAD_START | JOYPAD_B).z) {
                    /* START|B – cancel and exit the board. */
                    call_navicust_boardInputCancelExit(0, object);
                    need_state_check = false;
                } else if (!call_IsButtonPressed_navicust_handleBoardInput(JOYPAD_A).z) {
                    /* A – confirm the selected cell. */
                    call_navicust_handleBoardConfirm(object);
                    need_state_check = false;
                } else if ((joypad->Pressed & 0x20) != 0) {
                    /* D-pad pressed bit – select cell: play SFX, enter state 8,
                     * load cell params, redraw tilemap. */
                    call_PlaySoundEffect_navicust_handleBoardInput(SOUND_MENU_SELECT, (u32)(uintptr_t)joypad);
                    ST8(object + 2, 8);
                    call_navicust_loadSelectedCellParams(object);
                    call_sub_8135F5C();
                    call_sub_813660C_navicust_handleBoardInput(1);
                    call_navicust_drawBoardTilemap_navicust_handleBoardInput(1);
                    need_state_check = false;
                } else {
                    /* Low-sensitivity held D-pad: attempt cursor movement. */
                    call_menu_adjustCursorOrValue_811F7F8_result cur =
                        call_menu_adjustCursorOrValue_811F7F8(
                            joypad->LowSensitivityHeld, 4, 0, 0, object);
                    if (cur.r0 != 0) {
                        moveFlag = cur.r1;  /* mov r4, r1: navicust_getMoveDir reads it as r1 */
                        /* Cursor moved – mark object busy and refresh program ID. */
                        call_navicust_getCellProgramId_navicust_handleBoardInput(cur.r5);
                        ST8(object + 0xD, 0x7F);
                    }
                    /* Falls through to state check (need_state_check stays true). */
                }
            }
        }
    }

    if (need_state_check && LD8(object + 0xC) != 0xC) {
        /* Advance the board state machine unless it is already at state 0xC. */
        ST8(object + 0xC, call_navicust_getMoveDir(moveFlag, object));
    }

    /* Commit: write latest (x, y) into the draw back-buffer and clear flag 0x13. */
    ST16(object + 0x3A, LD16(object + 0x24));
    ST16(object + 0x38, LD16(object + 0x20));
    ST8(object + 0x13, 0);
}

/* navicust_handleBoardInput(r2 = initial cursor field, r5 = object, r10 = toolkit)
 * -> outputs r5 r8 r9 r10 r11 r12 (all set by callee wrappers) */
Next navicust_handleBoardInput(void) {
    /* r4 comes back as it was: the original pushes and pops it;
     * object_setState30IfAnyUnk2004190EntryActive may change it and
     * navicust_boardInputCancelExit gets an argument in it */
    u32 saved_r4 = R4;
    navicust_board_handle_input(R5, R10, R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── navicust_stepSnapshotCoordsThenInput_81358FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_8135FDC_result;
/* register form: generated wrapper: sub_8135FDC has no typed C interface yet */
static inline call_sub_8135FDC_result call_sub_8135FDC(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_8135FDC);
    return (call_sub_8135FDC_result){ R5, R8, R9, R10, R11, R12 };
}

/* Fields of the NaviCust screen state (r5) */
enum {
    NAVICUST_INPUT_LOCK = 0x0D, /* u8: nonzero skips input handling */
    NAVICUST_STEP_FLAG  = 0x13, /* u8: cleared at the end of every step */
    NAVICUST_X          = 0x28, /* u16 */
    NAVICUST_PREV_X     = 0x2A, /* u16 */
    NAVICUST_Y          = 0x2C, /* u16 */
    NAVICUST_PREV_Y     = 0x2E  /* u16 */
};

/* Remember the current coordinates as the previous ones, then handle input
 * (unless it is locked). input_arg is passed through to the input handler. */
static void step_snapshot_coords_then_input(u32 input_arg, u32 navicust) {
    ST16(navicust + NAVICUST_PREV_X, LD16(navicust + NAVICUST_X));
    ST16(navicust + NAVICUST_PREV_Y, LD16(navicust + NAVICUST_Y));

    if (LD8(navicust + NAVICUST_INPUT_LOCK) == 0)
        navicust = call_sub_8135FDC(input_arg, navicust).r5;

    ST8(navicust + NAVICUST_STEP_FLAG, 0);
}

/* navicust_stepSnapshotCoordsThenInput_81358FC(r2 = input handler argument,
 * r5 = NaviCust state); r8-r12 are left as the input handler leaves them */
Next navicust_stepSnapshotCoordsThenInput_81358FC(void) {
    step_snapshot_coords_then_input(R2, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8135918 ── */
/* Fields of the object in r5 that this routine touches (named by how they are used here). */
#define SUB8135918_STATE      0x02
#define SUB8135918_SKIP_SETUP 0x0D
#define SUB8135918_BYTE_10    0x10
#define SUB8135918_BYTE_13    0x13
#define SUB8135918_SRC_LOW    0x20 /* halfword copied to 0x38 */
#define SUB8135918_SRC_HIGH   0x24 /* halfword copied to 0x3A */
#define SUB8135918_DST_LOW    0x38
#define SUB8135918_DST_HIGH   0x3A

/* Unless the skip byte is set, put the object into state 4, copy its two halfwords at
 * 0x20/0x24 to 0x38/0x3A and clear byte 0x10. Byte 0x13 is cleared in either case. */
static void enter_object_state_4(u32 object) {
    if (LD8(object + SUB8135918_SKIP_SETUP) == 0) {
        ST8(object + SUB8135918_STATE, 4);

        u16 high = LD16(object + SUB8135918_SRC_HIGH);
        u16 low = LD16(object + SUB8135918_SRC_LOW);
        ST16(object + SUB8135918_DST_HIGH, high);
        ST16(object + SUB8135918_DST_LOW, low);

        ST8(object + SUB8135918_BYTE_10, 0);
    }
    ST8(object + SUB8135918_BYTE_13, 0);
}

/* sub_8135918(r5 = object) */
Next sub_8135918(void) {
    enter_object_state_4(R5);
    RETURN_TO_CALLER();
}

/* ── beastsp_clearObjectState_8135938 ── */
/* Clear the move sub-state of a battle object (PanelY is the state byte at +0x13).
 * If the move sub-state at +0x0D is set, first store 0x14 to the object's type byte at +0x02.
 * Callers do not read the return value or the flags. */
static void clear_object_state(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    if (obj->MoveSubState != 0)
        obj->Type = 0x14;
    obj->PanelY = 0;
}

/* beastsp_clearObjectState_8135938(object) -> nothing; clobbers nz, r0 */
Next beastsp_clearObjectState_8135938(void) {
    clear_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── ow_objectStepSavePos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_navicust_handlePlacementCursorInput_result;
/* register form: generated wrapper: navicust_handlePlacementCursorInput has no typed C interface yet */
static inline call_navicust_handlePlacementCursorInput_result call_navicust_handlePlacementCursorInput(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(navicust_handlePlacementCursorInput);
    return (call_navicust_handlePlacementCursorInput_result){ R5, R8, R9, R10, R11, R12 };
}

/* Object step helper: saves the object's current position words into their
 * "previous" slots, then runs the placement cursor handler unless the object's
 * gate byte is set. Always clears the byte at offset 0x13 afterwards.
 * Returns the object pointer, which the cursor handler may have changed. */

#define OW_OBJ_COORD_A        0x28  /* halfword: current position word A */
#define OW_OBJ_SAVED_COORD_A  0x2A  /* halfword: saved copy of word A */
#define OW_OBJ_COORD_B        0x2C  /* halfword: current position word B */
#define OW_OBJ_SAVED_COORD_B  0x2E  /* halfword: saved copy of word B */
#define OW_OBJ_GATE_FLAG      0x0D  /* byte: nonzero skips cursor input */
#define OW_OBJ_CLEARED_BYTE   0x13  /* byte: cleared to 0 every step */

static u32 ow_object_step_save_pos(u32 r2, u32 obj) {
    /* Save the current position words. */
    ST16(obj + OW_OBJ_SAVED_COORD_A, LD16(obj + OW_OBJ_COORD_A));
    ST16(obj + OW_OBJ_SAVED_COORD_B, LD16(obj + OW_OBJ_COORD_B));

    /* Handle placement cursor input only when the gate flag is clear. */
    if (LD8(obj + OW_OBJ_GATE_FLAG) == 0) {
        obj = call_navicust_handlePlacementCursorInput(r2, obj).r5;
    }

    /* Clear the byte at 0x13 of the object as it is after the call. */
    ST8(obj + OW_OBJ_CLEARED_BYTE, 0);
    return obj;
}

/* ow_objectStepSavePos(r2 = layer arg, r5 = object) -> r5 */
Next ow_objectStepSavePos(void) {
    R5 = ow_object_step_save_pos(R2, R5);
    RETURN_TO_CALLER();
}

/* ── navicust_initScreenState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void refill_text_script_buffers(void);
/* generated wrapper: sub_813BA80 calls its typed function refill_text_script_buffers directly (C values, no guest registers) */
static inline void call_sub_813BA80(void) {
    refill_text_script_buffers();
}

typedef struct { u32 r5, r6; } call_submenu_rebuildKeyItemList_result_navicust_initScreenState;
/* register form: generated wrapper: submenu_rebuildKeyItemList has no typed C interface yet */
static inline call_submenu_rebuildKeyItemList_result_navicust_initScreenState call_submenu_rebuildKeyItemList_navicust_initScreenState(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_rebuildKeyItemList);
    return (call_submenu_rebuildKeyItemList_result_navicust_initScreenState){ R5, R6 };
}

typedef struct { u32 r5, r6, r7; } call_battle_beastOut_uploadSprites_813660C_result_navicust_initScreenState;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_battle_beastOut_uploadSprites_813660C_result_navicust_initScreenState call_battle_beastOut_uploadSprites_813660C_navicust_initScreenState(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_battle_beastOut_uploadSprites_813660C_result_navicust_initScreenState){ R5, R6, R7 };
}

typedef struct { u32 r2, r5, r6, r7; } call_navicust_drawBoardTilemap_result_navicust_initScreenState;
/* register form: generated wrapper: navicust_drawBoardTilemap has no typed C interface yet */
static inline call_navicust_drawBoardTilemap_result_navicust_initScreenState call_navicust_drawBoardTilemap_navicust_initScreenState(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawBoardTilemap);
    return (call_navicust_drawBoardTilemap_result_navicust_initScreenState){ R2, R5, R6, R7 };
}

/* register form: generated wrapper: storeWorkByte_813B920 has no typed C interface yet */
static inline void call_storeWorkByte_813B920_navicust_initScreenState(u32 r0) {
    R0 = r0;
    GUEST_CALL(storeWorkByte_813B920);
}

/* navicust_initScreenState: r5 points at the Navi Customizer screen state.
 * If the busy byte at +0xD is clear, reset the screen: set field +2, rebuild
 * the key item list, set field +0xC, upload the beast-out sprites, redraw the
 * board tilemap, and clear fields +0xE, +0x14 and +0x10. Always clears +0x13.
 * The helpers return r5 as the state pointer, so each result feeds the next
 * store. Returns the state pointer. */
static u32 navicust_init_screen_state(u32 screen) {
    if (LD8(screen + 0xD) == 0) {
        ST8(screen + 0x2, 8);
        call_sub_813BA80();
        screen = call_submenu_rebuildKeyItemList_navicust_initScreenState(screen).r5;
        ST8(screen + 0xC, 0x10);
        screen = call_battle_beastOut_uploadSprites_813660C_navicust_initScreenState(1).r5;
        screen = call_navicust_drawBoardTilemap_navicust_initScreenState(1).r5;
        ST8(screen + 0xE, 0);
        ST8(screen + 0x14, 0);
        call_storeWorkByte_813B920_navicust_initScreenState(0);
        ST8(screen + 0x10, 0);
    }
    ST8(screen + 0x13, 0);
    return screen;
}

/* Thin adapter: r5 in, r5 out; flags are clobbered and not part of the contract. */
Next navicust_initScreenState(void) {
    R5 = navicust_init_screen_state(R5);
    RETURN_TO_CALLER();
}

/* ── e_confirmSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r10; } call_submenu_navigateThreeChoiceCursor_result;
/* register form: generated wrapper: submenu_navigateThreeChoiceCursor has no typed C interface yet */
static inline call_submenu_navigateThreeChoiceCursor_result call_submenu_navigateThreeChoiceCursor(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_navigateThreeChoiceCursor);
    return (call_submenu_navigateThreeChoiceCursor_result){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_getStructFrom2008450_result_e_confirmSelection;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_e_confirmSelection call_getStructFrom2008450_e_confirmSelection(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_e_confirmSelection){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; bool z, n; } call_sub_81365F0_result;
/* register form: generated wrapper: sub_81365F0 has no typed C interface yet */
static inline call_sub_81365F0_result call_sub_81365F0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_81365F0);
    return (call_sub_81365F0_result){ R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_e_confirmSelection;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_e_confirmSelection call_PlaySoundEffect_e_confirmSelection(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_e_confirmSelection){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_8046696_result_e_confirmSelection;
/* register form: generated wrapper: sub_8046696 has no typed C interface yet */
static inline call_sub_8046696_result_e_confirmSelection call_sub_8046696_e_confirmSelection(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8046696);
    return (call_sub_8046696_result_e_confirmSelection){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r5; } call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_e_confirmSelection;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201D280 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_e_confirmSelection call_chatbox_runScript_803FD9C_on_eTextScript201D280_e_confirmSelection(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201D280);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_e_confirmSelection){ R2, R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_removeObjectTagFromList_result;
/* register form: generated wrapper: battle_removeObjectTagFromList has no typed C interface yet */
static inline call_battle_removeObjectTagFromList_result call_battle_removeObjectTagFromList(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_removeObjectTagFromList);
    return (call_battle_removeObjectTagFromList_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5; } call_navicust_loadSelectedPartInfo_result;
/* register form: generated wrapper: navicust_loadSelectedPartInfo has no typed C interface yet */
static inline call_navicust_loadSelectedPartInfo_result call_navicust_loadSelectedPartInfo(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_loadSelectedPartInfo);
    return (call_navicust_loadSelectedPartInfo_result){ R5 };
}

/* e_confirmSelection: 081359A0-08135A10 THUMB, bn6f asm36.s:12137.
 * cursorArg is r2 on entry (argument to the cursor logic). r4, r6 and r7 are carried
 * through the calls as the original does. obj is the menu object (r5). The function
 * returns the menu object's final r5. r10 is always the toolkit and is not passed in. */
static u32 confirm_selection(u32 cursorArg, u32 r4, u32 obj, u32 r6, u32 r7) {
    /* Latch the chosen cell so the cursor logic can compare against it. */
    ST16(obj + 0x32, LD16(obj + 0x30));

    call_submenu_navigateThreeChoiceCursor_result nav =
        call_submenu_navigateThreeChoiceCursor(cursorArg, obj);
    r4 = nav.r4;
    obj = nav.r5;
    r6 = nav.r6;
    r7 = nav.r7;

    /* Only proceed when the menu-state query reports Z set. */
    if (call_getStructFrom2008450_e_confirmSelection(0xA).z) {
        u32 choice = LD16(obj + 0x30);

        if (choice == 0) {
            /* Nothing chosen: reload the part info and switch to the idle state. */
            obj = call_navicust_loadSelectedPartInfo(obj).r5;
            ST8(obj + 0x11, 0x24);
        } else if (choice == 0xFF) {
            /* Cancel was chosen. */
            ST8(obj + 2, 8);
        } else {
            call_sub_81365F0_result check = call_sub_81365F0(obj);
            r4 = check.r4;
            obj = check.r5;
            r6 = check.r6;
            r7 = check.r7;

            /* Leave the submenu only if the check passed and the map group is 0x80 or higher. */
            u32 gameState = 0;
            bool leaveSubmenu = false;
            if (!check.z) {
                gameState = LD32(A_eToolkit + oToolkit_GameStatePtr);
                leaveSubmenu = LD8(gameState + oGameState_MapGroup) >= MAP_GROUP_REAL_WORLD_START;
            }

            if (leaveSubmenu) {
                /* Play the exit sound, close the submenu, and run the exit script. */
                call_PlaySoundEffect_result_e_confirmSelection sfx =
                    call_PlaySoundEffect_e_confirmSelection(SOUND_EXIT_SUBMENU, gameState);
                r4 = sfx.r4;
                obj = sfx.r5;
                r6 = sfx.r6;
                r7 = sfx.r7;

                call_sub_8046696_result_e_confirmSelection closed = call_sub_8046696_e_confirmSelection(0xA);
                r4 = closed.r4;
                obj = closed.r5;
                r6 = closed.r6;
                r7 = closed.r7;

                ST16(obj + 0x30, 0xFF);
                obj = call_chatbox_runScript_803FD9C_on_eTextScript201D280_e_confirmSelection(5, r4, obj).r5;
                ST8(obj + 2, 0x38);
            } else {
                /* Otherwise remove the object tag and show the selected part's info. */
                call_battle_removeObjectTagFromList_result removed =
                    call_battle_removeObjectTagFromList(r4, obj, r6, r7);
                r4 = removed.r4;
                obj = removed.r5;
                r6 = removed.r6;
                r7 = removed.r7;

                obj = call_navicust_loadSelectedPartInfo(obj).r5;
                ST8(obj + 0x11, 0x28);
                ST8(obj + 0xC, 0x10);
            }
        }
    }

    /* Every path ends by clearing the byte at obj+0x13. */
    ST8(obj + 0x13, 0);
    return obj;
}

Next e_confirmSelection(void) {
    R5 = confirm_selection(R2, R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── beastsp_applyPendingStateFromSave_8135A10 ── */
/* If the object's mode byte (MoveSubState) is non-zero, copy its pending saved value
 * (CurAnimCopy) into its state byte (Type). The flag byte (PanelY) is cleared in either case.
 * The struct is inferred from the parameter name and the summary; the field names
 * come from the offsets. */
static void sub_8135A10_update_object(BattleObject *object) {
    if (object->MoveSubState != 0) {
        object->Type = object->CurAnimCopy;
    }
    object->PanelY = 0;
}

/* beastsp_applyPendingStateFromSave_8135A10(r5 = object) */
Next beastsp_applyPendingStateFromSave_8135A10(void) {
    sub_8135A10_update_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8135A24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: storeWorkByte_813B920 has no typed C interface yet */
static inline void call_storeWorkByte_813B920_sub_8135A24(u32 r0) {
    R0 = r0;
    GUEST_CALL(storeWorkByte_813B920);
}

/* Byte fields of the object in r5 (meaning not known from this function) */
#define SUB8135A24_OBJ_STATE     0x02
#define SUB8135A24_OBJ_SKIP_INIT 0x0D  /* nonzero: leave the state as it is */
#define SUB8135A24_OBJ_BYTE_0E   0x0E
#define SUB8135A24_OBJ_BYTE_10   0x10
#define SUB8135A24_OBJ_BYTE_13   0x13
#define SUB8135A24_OBJ_BYTE_14   0x14

#define SUB8135A24_NEW_STATE     8

/* Unless the object's skip byte is set, switch it to state 8 and clear its
 * related bytes and the work byte. Byte 0x13 is cleared either way. */
static void reset_object_to_state_8(u32 obj) {
    if (LD8(obj + SUB8135A24_OBJ_SKIP_INIT) == 0) {
        ST8(obj + SUB8135A24_OBJ_STATE, SUB8135A24_NEW_STATE);
        ST8(obj + SUB8135A24_OBJ_BYTE_0E, 0);
        ST8(obj + SUB8135A24_OBJ_BYTE_14, 0);
        call_storeWorkByte_813B920_sub_8135A24(0);
        ST8(obj + SUB8135A24_OBJ_BYTE_10, 0);
    }
    ST8(obj + SUB8135A24_OBJ_BYTE_13, 0);
}

/* sub_8135A24(r5 = object) */
Next sub_8135A24(void) {
    reset_object_to_state_8(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_updateScroll ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_submenu_updateScroll;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_submenu_updateScroll call_chatbox_mask_eFlags2009F38_submenu_updateScroll(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_submenu_updateScroll){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_GetState_8045F4C_result_submenu_updateScroll;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_submenu_updateScroll call_chatbox_GetState_8045F4C_submenu_updateScroll(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_submenu_updateScroll){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r5; bool z, n; } call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){ R0, R1, R2, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result call_toolkit_getUnk2004190EntryPtr_813B9FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result){ R0 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_81366F4_result;
/* register form: generated wrapper: sub_81366F4 has no typed C interface yet */
static inline call_sub_81366F4_result call_sub_81366F4(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_81366F4);
    return (call_sub_81366F4_result){ R4, R5, R6, R7 };
}

void release_matching_slots(u32 id, u32 toolkit);
/* generated wrapper: navicust_clearPartIdFromGrid_813B9C4 calls its typed function release_matching_slots directly (C values, no guest registers) */
static inline void call_sub_813B9C4(u32 id) {
    release_matching_slots(id, A_eToolkit);
}

void clear_toolkit_slot(u32 toolkit, u32 slot_index);
/* generated wrapper: sub_813BA48 calls its typed function clear_toolkit_slot directly (C values, no guest registers) */
static inline void call_sub_813BA48(u32 slot_index) {
    clear_toolkit_slot(A_eToolkit, slot_index);
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_submenu_rebuildKeyItemList_result_submenu_updateScroll;
/* register form: generated wrapper: submenu_rebuildKeyItemList has no typed C interface yet */
static inline call_submenu_rebuildKeyItemList_result_submenu_updateScroll call_submenu_rebuildKeyItemList_submenu_updateScroll(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_rebuildKeyItemList);
    return (call_submenu_rebuildKeyItemList_result_submenu_updateScroll){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_813660C_result;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_sub_813660C_result call_sub_813660C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_sub_813660C_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_navicust_drawBoardTilemap_result;
/* register form: generated wrapper: navicust_drawBoardTilemap has no typed C interface yet */
static inline call_navicust_drawBoardTilemap_result call_navicust_drawBoardTilemap(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawBoardTilemap);
    return (call_navicust_drawBoardTilemap_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0; } call_sub_8135DF8_result;
/* register form: generated wrapper: sub_8135DF8 has no typed C interface yet */
static inline call_sub_8135DF8_result call_sub_8135DF8(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8135DF8);
    return (call_sub_8135DF8_result){ R0 };
}

/* submenu_updateScroll: 0x08135A44
 * Updates the submenu scroll state. Gates on two chatbox event flags, mirrors the
 * substate byte, iterates toolkit entries, rebuilds the key-item list, draws the
 * board tilemap, and clamps the 2D scroll window when substate == 4. */

#define SUBMENU_TOOLKIT_ENTRY_COUNT 0x19

static void submenu_updateScroll_impl(u32 r5, u32 r6, u32 r7) {
    /* Bail if either chatbox event gate flag is absent. */
    if (call_chatbox_mask_eFlags2009F38_submenu_updateScroll(0x80).z)
        return;
    if (call_chatbox_mask_eFlags2009F38_submenu_updateScroll(0x20).z)
        return;

    /* Mirror substate byte (+0x16) into scratch slot (+0x2). */
    ST8(r5 + 0x2, LD8(r5 + 0x16));

    /* Non-idle chatbox: just refresh and leave. */
    if (!call_chatbox_GetState_8045F4C_submenu_updateScroll().z) {
        call_chatbox_8040818();
        return;
    }

    /* Idle chatbox: enter the chip-list rebuild flow. */
    call_chatbox_8040818_result chat = call_chatbox_8040818();
    r5 = chat.r5;

    ST8(r5 + 0xc, 0x10);
    ST8(r5 + 0x10, 0);

    /* Clear all toolkit 0x2004190 entries. */
    u32 r4 = 0;
    for (;;) {
        u32 entryPtr = call_toolkit_getUnk2004190EntryPtr_813B9FC(r4).r0;
        call_sub_81366F4_result s = call_sub_81366F4(
            LD16(entryPtr), r4, r4, r5, r6, r7);
        r4 = s.r4; r5 = s.r5; r6 = s.r6; r7 = s.r7;

        call_sub_813B9C4(r4);
        call_sub_813BA48(r4);

        r4++;
        if ((s32)r4 >= SUBMENU_TOOLKIT_ENTRY_COUNT)
            break;
    }

    /* Rebuild key-item list, draw board tilemap. */
    call_submenu_rebuildKeyItemList_result_submenu_updateScroll rl =
        call_submenu_rebuildKeyItemList_submenu_updateScroll(r5);
    r5 = rl.r5;

    call_sub_813660C(1);

    call_navicust_drawBoardTilemap_result nd1 =
        call_navicust_drawBoardTilemap(1);
    r5 = nd1.r5;

    /* Branch on substate: != 4 redraws with scroll=1; == 4 clamps the scroll window. */
    if (LD8(r5 + 0x16) != 4) {
        call_sub_813660C(1);
        call_navicust_drawBoardTilemap(1);
        return;
    }

    /* Substate == 4: adjust scroll offset. */
    call_sub_813660C_result c2 = call_sub_813660C(0);
    r5 = c2.r5;

    call_navicust_drawBoardTilemap_result nd2 =
        call_navicust_drawBoardTilemap(0);
    r5 = nd2.r5;

    call_sub_8135DF8_result df = call_sub_8135DF8(LD16(r5 + 0x1a));
    s32 scrollVal = df.r0;

    if (scrollVal <= 3) {
        /* Entire content fits: offset = scrollVal, top = 0. */
        ST16(r5 + 0x20, scrollVal);
        ST16(r5 + 0x24, 0);
        return;
    }

    /* Content taller than viewport: compute overflow. */
    s32 viewportH = LD16(r5 + 0x1e);
    s32 curOffset = LD16(r5 + 0x20);
    s32 remaining = viewportH - scrollVal + curOffset;

    if (remaining < 4) {
        /* Underflow: store deficit at +0x24, shrink +0x20. */
        s32 top = viewportH - 4;
        ST16(r5 + 0x24, top);
        ST16(r5 + 0x20, scrollVal - top);
        return;
    }

    ST16(r5 + 0x24, scrollVal - curOffset);
}

/* submenu_updateScroll(r5, r6, r7, r10) → r5 (restored via pop)
 * Preserves r4-r7; clobbers r0-r3, lr, nz, c, v. */
Next submenu_updateScroll(void) {
    /* register form: callee wrappers (chatbox_8040818, sub_81366F4,
     * submenu_rebuildKeyItemList, battle_beastOut_uploadSprites_813660C, navicust_drawBoardTilemap)
     * write R4-R7 as part of their return protocol; the original's
     * push/pop restores caller values. Save and restore in the adapter. */
    u32 sv4 = R4, sv5 = R5, sv6 = R6, sv7 = R7;
    submenu_updateScroll_impl(R5, R6, R7);
    R4 = sv4; R5 = sv5; R6 = sv6; R7 = sv7;
    RETURN_TO_CALLER();
}

/* ── t4_waitChatboxThenFadeScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_t4_waitChatboxThenFadeScene;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_t4_waitChatboxThenFadeScene call_chatbox_mask_eFlags2009F38_t4_waitChatboxThenFadeScene(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_t4_waitChatboxThenFadeScene){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_GetState_8045F4C_result_t4_waitChatboxThenFadeScene;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_t4_waitChatboxThenFadeScene call_chatbox_GetState_8045F4C_t4_waitChatboxThenFadeScene(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_t4_waitChatboxThenFadeScene){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3, r5; bool v; } call_SetScreenFade_result_t4_waitChatboxThenFadeScene;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_t4_waitChatboxThenFadeScene call_SetScreenFade_t4_waitChatboxThenFadeScene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_t4_waitChatboxThenFadeScene){ R3, R5, OVERFLOW_FLAG() };
}

void load_toolkit_scene_buffers(void);
/* generated wrapper: t4_loadToolkitSceneBuffers calls its typed function load_toolkit_scene_buffers directly (C values, no guest registers) */
static inline void call_t4_loadToolkitSceneBuffers(void) {
    load_toolkit_scene_buffers();
}

typedef struct { u32 r0, r1, r2, r5; bool z, n; } call_chatbox_8040818_result_t4_waitChatboxThenFadeScene;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_t4_waitChatboxThenFadeScene call_chatbox_8040818_t4_waitChatboxThenFadeScene(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_t4_waitChatboxThenFadeScene){ R0, R1, R2, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Waits for the chatbox to close, then starts the scene fade.
 * status_base is the state block in r5: byte +1 is the phase, byte +2 the substate.
 * While either chatbox flag (0x80, 0x20) is set, nothing happens and the chatbox
 * update below is skipped. */
static void t4_wait_chatbox_then_fade_scene(u32 status_base) {
    if (call_chatbox_mask_eFlags2009F38_t4_waitChatboxThenFadeScene(0x80).z)
        return;
    if (call_chatbox_mask_eFlags2009F38_t4_waitChatboxThenFadeScene(0x20).z)
        return;

    if (call_chatbox_GetState_8045F4C_t4_waitChatboxThenFadeScene().z) {
        /* Chatbox is idle: enter the fade phase and load the next scene. */
        ST8(status_base + 1, 8);
        ST8(status_base + 2, 0);
        call_SetScreenFade_t4_waitChatboxThenFadeScene(0xC, 0x10);
        call_t4_loadToolkitSceneBuffers();
    } else {
        /* Chatbox still busy: switch to the waiting substate. */
        ST8(status_base + 2, 4);
    }

    /* Both paths finish by updating the chatbox. */
    call_chatbox_8040818_t4_waitChatboxThenFadeScene();
}

Next t4_waitChatboxThenFadeScene(void) {
    t4_wait_chatbox_then_fade_scene(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastSpExitOrFinishBattle_8135B54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_beastSpExitOrFinishBattle_8135B54;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_beastSpExitOrFinishBattle_8135B54 call_entity_runAllUpdateHandlers_80465BC_battle_beastSpExitOrFinishBattle_8135B54(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_beastSpExitOrFinishBattle_8135B54){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_battle_beastSpExitOrFinishBattle_8135B54;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_beastSpExitOrFinishBattle_8135B54 call_battle_updateEStructSprites_80465F8_battle_beastSpExitOrFinishBattle_8135B54(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_beastSpExitOrFinishBattle_8135B54){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r5; } call_chatbox_8040818_result_battle_beastSpExitOrFinishBattle_8135B54;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_battle_beastSpExitOrFinishBattle_8135B54 call_chatbox_8040818_battle_beastSpExitOrFinishBattle_8135B54(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_battle_beastSpExitOrFinishBattle_8135B54){ R1, R2, R5 };
}

typedef struct { u32 r2; } call_chatbox_clear_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_clear_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_clear_eFlags2009F38_result call_chatbox_clear_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
    return (call_chatbox_clear_eFlags2009F38_result){ R2 };
}

typedef struct { u32 r1, r2, r3; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R1, R2, R3 };
}

void unlock_player_after_nonnpc_dialogue(void);
/* generated wrapper: owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 calls its typed function unlock_player_after_nonnpc_dialogue directly (C values, no guest registers) */
static inline void call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(void) {
    unlock_player_after_nonnpc_dialogue();
}

void exit_to_map(u32 toolkit);
/* generated wrapper: next_exitToMap_811F728 calls its typed function exit_to_map directly (C values, no guest registers) */
static inline void call_next_exitToMap_811F728(void) {
    exit_to_map(A_eToolkit);
}

void play_map_music(u32 pass_through_r2, u32 toolkit);
/* generated wrapper: PlayMapMusic calls its typed function play_map_music directly (C values, no guest registers) */
static inline void call_PlayMapMusic(u32 pass_through_r2) {
    play_map_music(pass_through_r2, A_eToolkit);
}

/* battle_beastSpExitOrFinishBattle_8135B54: once the screen fade has finished, close the
 * chatbox and clear the submenu buffer. If the state byte is 0x28, leave the battle for the
 * overworld. Otherwise set the state to 0x0C and restart the map music. */
static void beast_exit_or_finish_battle(void) {
    call_entity_runAllUpdateHandlers_80465BC_battle_beastSpExitOrFinishBattle_8135B54();

    /* The toolkit pointer comes back in r10 from the sprite update. */
    u32 toolkit = call_battle_updateEStructSprites_80465F8_battle_beastSpExitOrFinishBattle_8135B54().r10;

    /* Wait for the screen fade to finish. */
    if (call_IsScreenFadeActive().z)
        return;

    /* The chatbox call returns the state byte's address in r5. */
    u32 stateAddr = call_chatbox_8040818_battle_beastSpExitOrFinishBattle_8135B54().r5;
    call_chatbox_clear_eFlags2009F38(0x40);

    u8 state = LD8(stateAddr);

    /* Clear the submenu buffer (128 bytes). */
    SubMenu *submenuBuf = G(SubMenu, G(Toolkit, toolkit)->SubmenuPtr);
    call_ZeroFillByWord_result fill = call_ZeroFillByWord((uintptr_t)submenuBuf, ZERO_FILL_SUBMENU_BUFFER);

    if (state == 0x28) {
        call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122();
        call_next_exitToMap_811F728();
        return;
    }

    ST8(stateAddr, 0x0C);
    call_PlayMapMusic(fill.r2);
}

/* battle_beastSpExitOrFinishBattle_8135B54: no arguments; results are left in the guest
 * registers by the callees. */
Next battle_beastSpExitOrFinishBattle_8135B54(void) {
    beast_exit_or_finish_battle();
    RETURN_TO_CALLER();
}

/* ── battle_loadNaviCustomizerGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_getKeyedTableEntry_811FB84_result_battle_loadNaviCustomizerGfx;
/* register form: generated wrapper: getKeyedTableEntry_811FB84 has no typed C interface yet */
static inline call_getKeyedTableEntry_811FB84_result_battle_loadNaviCustomizerGfx call_getKeyedTableEntry_811FB84_battle_loadNaviCustomizerGfx(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return (call_getKeyedTableEntry_811FB84_result_battle_loadNaviCustomizerGfx){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool v; } call_decompAndCopyData_result_battle_loadNaviCustomizerGfx;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_battle_loadNaviCustomizerGfx call_decompAndCopyData_battle_loadNaviCustomizerGfx(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_battle_loadNaviCustomizerGfx){ R1, R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline void call_CopyByEightWords_battle_loadNaviCustomizerGfx(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
}

typedef struct { u32 r3, r6, r7; bool v; } call_CopyBackgroundTiles_result_battle_loadNaviCustomizerGfx;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battle_loadNaviCustomizerGfx call_CopyBackgroundTiles_battle_loadNaviCustomizerGfx(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battle_loadNaviCustomizerGfx){ R3, R6, R7, OVERFLOW_FLAG() };
}

/* battle_loadNaviCustomizerGfx: initialise the Navi Customizer screen.
 *
 * Builds a decomp/init-references table at eDecompInitRefsBuffer from the keyed table
 * at off_8135C2C (one getKeyedTableEntry per triple, plus its two extra
 * words, terminated by a NULL word), runs the two init-ref decomp/copy
 * passes, copies the 0x100-byte palette block into IWRAM, and lays out the
 * three background tile blocks of the screen. */

/* The callees (decompAndCopyData / CopyBackgroundTiles) leave guest r4-r7
 * dirty, while this function's contract preserves them; the original restored
 * them with pop {r4-r7}. The adapter saves and restores them. */

/* base (entry R5) is the Navi Customizer object whose byte 0xF selects the
 * per-Navi tile source. */
static void load_navi_customizer_gfx(u32 base) {
    u32 dest = A_eDecompInitRefsBuffer;   /* table under construction */
    u32 src = A_off_8135C2C;    /* key/size/extras table */
    u32 d = 0;                  /* write offset into dest */
    u32 s = 0;                  /* read offset into src */

    while (s < 0x30) {
        u32 key = LD32(src + s);  s += 4;
        u32 size = LD32(src + s); s += 4;
        u32 ptr = call_getKeyedTableEntry_811FB84_battle_loadNaviCustomizerGfx(key, size).r0;
        ST32(dest + d, ptr); d += 4;
        for (u32 k = 0; k < 2; k++) {   /* the two extra words after each pair */
            ST32(dest + d, LD32(src + s));
            d += 4; s += 4;
        }
    }
    ST32(dest + d, 0);                  /* terminate the init-refs list */

    call_decompAndCopyData_battle_loadNaviCustomizerGfx(A_eDecompInitRefsBuffer);
    call_decompAndCopyData_battle_loadNaviCustomizerGfx(A_off_8135C64);
    call_CopyByEightWords_battle_loadNaviCustomizerGfx(A_unk_201CF80, A_unk_30019E0, 0x100);

    /* Panel body: full 0x1E x 0x14 tile block. */
    call_CopyBackgroundTiles_battle_loadNaviCustomizerGfx(0, 0, 1, A_eNaviCustomizerPanelTileIds, 0x1E, 0x14);

    /* Per-Navi panel: the tile source comes from a 3-entry jump table indexed
     * by the Navi index stored at offset 0xF of the customizer object. */
    u32 tile_src = LD32(A_off_8135D80 + (LD8(base + 0xF) << 2));
    call_CopyBackgroundTiles_battle_loadNaviCustomizerGfx(1, 2, 1, tile_src, 0x11, 0x11);

    /* Button/extra panel: 0xC x 9 block. */
    call_CopyBackgroundTiles_battle_loadNaviCustomizerGfx(0x11, 0xB, 2, A_unk_201D180, 0xC, 9);
}

/* battle_loadNaviCustomizerGfx(r5 = customizer object, r10) -> r5 r7 unchanged */
Next battle_loadNaviCustomizerGfx(void) {
    /* register form: callees clobber r4-r7; the original restored them on
     * return via its saved registers, so save/restore r4, r6, r7 and r5 here. */
    u32 base = R5;
    u32 save_r4 = R4, save_r6 = R6, save_r7 = R7;
    load_navi_customizer_gfx(base);
    R4 = save_r4;
    R5 = base;
    R6 = save_r6;
    R7 = save_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_giveKeyItem14C ── */
/* navicust_giveKeyItem14C: gives key item 0x14C (count 1) through
 * keyItems_RemoveFromInventoryAndGive_803CDF8, which clears the item's slot and
 * then hands the item over.
 *
 * Open problems this rewrite does not solve:
 * - The callee has no typed C interface, so the one call that reaches it is a
 *   register-form helper below. Its other outputs stay in the registers after
 *   the call, so the adapter writes only the value the helper returns.
 * - The parameter names ctx_a..ctx_e are placeholders. The symbol summaries do
 *   not say what those forwarded values hold in game terms.
 */

#define KEY_ITEM_14C 0x14C
#define KEY_ITEM_GIVE_COUNT 1

/* register form: keyItems_RemoveFromInventoryAndGive_803CDF8 has no typed C interface yet.
 * This helper sets its register inputs, makes the one call and returns the
 * callee's second context value after the call, which the caller needs. */
static u32 remove_and_give_key_item(u32 item_index, u32 item_count, u32 ctx_a, u32 ctx_b,
                                    u32 ctx_c, u32 ctx_d, u32 ctx_e) {
    R0 = item_index;
    R1 = item_count;
    R5 = ctx_a;
    R7 = ctx_b;
    R9 = ctx_c;
    R11 = ctx_d;
    R12 = ctx_e;
    GUEST_CALL(keyItems_RemoveFromInventoryAndGive_803CDF8);
    return R7;
}

/* Gives key item 0x14C to the player. Returns the callee's second context value. */
static u32 giveKeyItem14C(u32 ctx_a, u32 ctx_b, u32 ctx_c, u32 ctx_d, u32 ctx_e) {
    return remove_and_give_key_item(KEY_ITEM_14C, KEY_ITEM_GIVE_COUNT,
                                    ctx_a, ctx_b, ctx_c, ctx_d, ctx_e);
}

/* navicust_giveKeyItem14C: returns to LR. The other outputs are left by the callee. */
Next navicust_giveKeyItem14C(void) {
    R7 = giveKeyItem14C(R5, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── submenu_rebuildKeyItemList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_ZeroFillByWord_result_submenu_rebuildKeyItemList;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_submenu_rebuildKeyItemList call_ZeroFillByWord_submenu_rebuildKeyItemList(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_submenu_rebuildKeyItemList){ R1, R2, R3 };
}

typedef struct { u32 r2, r5, r6; } call_battle_collectKeyItemSurplus_result;
/* register form: generated wrapper: battle_collectKeyItemSurplus has no typed C interface yet */
static inline call_battle_collectKeyItemSurplus_result call_battle_collectKeyItemSurplus(u32 r6) {
    R6 = r6;
    GUEST_CALL(battle_collectKeyItemSurplus);
    return (call_battle_collectKeyItemSurplus_result){ R2, R5, R6 };
}

typedef struct { u32 r2, r5, r6; } call_battle_collectKeyItemCounts_result;
/* register form: generated wrapper: battle_collectKeyItemCounts has no typed C interface yet */
static inline call_battle_collectKeyItemCounts_result call_battle_collectKeyItemCounts(u32 r6) {
    R6 = r6;
    GUEST_CALL(battle_collectKeyItemCounts);
    return (call_battle_collectKeyItemCounts_result){ R2, R5, R6 };
}

/* submenu_rebuildKeyItemList: 08135D9C-08135DF8 */
/*   inputs:  r5 r10 lr
 *   outputs: r2 r5 r6
 *   preserved: r3 r4 r5 r6 r7 */

#define KEY_ITEM_BUF        A_word_201DA80
#define KEY_ITEM_BUF_BYTES  (0xBC << 2)

/* Offsets in the list record. The scroll and row values are each mirrored at a second offset. */
#define LIST_COUNT_OFF      0x1E   /* u16: number of key items collected */
#define LIST_ROW_OFF        0x20   /* u16: cursor row */
#define LIST_ROW_MIRROR     0x38
#define LIST_SCROLL_OFF     0x24   /* u16: scroll offset */
#define LIST_SCROLL_MIRROR  0x3A

/* Keep the cursor and scroll values consistent with the entry count. */
static void update_list_scroll(u32 record, u32 count) {
    if ((s32)count < 4) {
        /* Short list: no scrolling. Clamp the cursor to the count and reset the scroll. */
        u32 row = LD16(record + LIST_ROW_OFF);
        if ((s32)row >= (s32)count)
            row = count;
        ST16(record + LIST_ROW_OFF, row);
        ST16(record + LIST_ROW_MIRROR, row);
        ST16(record + LIST_SCROLL_OFF, 0);
        ST16(record + LIST_SCROLL_MIRROR, 0);
        return;
    }

    /* Long list: keep at most 4 rows visible by scrolling. */
    u32 scroll = count - 4;
    if ((s32)LD16(record + LIST_SCROLL_OFF) <= (s32)scroll)
        return;
    ST16(record + LIST_SCROLL_OFF, scroll);
    ST16(record + LIST_SCROLL_MIRROR, scroll);

    u32 row = LD16(record + LIST_ROW_OFF) - scroll;
    if ((s32)row <= 4)
        return;
    ST16(record + LIST_ROW_OFF, row);
    ST16(record + LIST_ROW_MIRROR, row);
}

/* Fill the key item buffer, collect the entries, and update the list record.
 * The collector returns the record pointer (r5) and the buffer end pointer (r6);
 * the record used for the writes is the one the collector returned. */
static void rebuild_key_item_list(u32 record) {
    u32 list_rec;   /* record pointer as returned by the collector */
    u32 end_ptr;    /* buffer write cursor after the collector */
    u32 count;

    call_ZeroFillByWord_submenu_rebuildKeyItemList(KEY_ITEM_BUF, KEY_ITEM_BUF_BYTES);

    /* Collect key items: surplus listing for type 0x28, otherwise counts. */
    if (LD8(record) == 0x28) {
        call_battle_collectKeyItemSurplus_result res = call_battle_collectKeyItemSurplus(KEY_ITEM_BUF);
        list_rec = res.r5;
        end_ptr = res.r6;
    } else {
        call_battle_collectKeyItemCounts_result res = call_battle_collectKeyItemCounts(KEY_ITEM_BUF);
        list_rec = res.r5;
        end_ptr = res.r6;
    }

    /* Entry count = bytes written / 4. */
    count = (end_ptr - KEY_ITEM_BUF) >> 2;
    ST16(list_rec + LIST_COUNT_OFF, count);

    update_list_scroll(list_rec, count);
}

/* Thin adapter: r5 = list record. The original's pop {r4-r7,pc} restores r5 and r6
 * to their entry values, so they are written back here. r2 is left by the last callee. */
Next submenu_rebuildKeyItemList(void) {
    u32 entry_r5 = R5;
    u32 entry_r6 = R6;
    rebuild_key_item_list(R5);
    R5 = entry_r5;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── sub_8135DF8 ── */
/* sub_8135DF8: 08135DF8-08135E18 THUMB, bn6f asm36.s:12529
 * Looks up the caller's id (r0) in the 4-byte-stride table at word_201DA80.
 * Compares the 16-bit key at each entry against id + 0x90 and returns the
 * index of the first match (0..0xBC), or 0 if no entry matches.
 *   inputs:  r0 lr
 *   outputs: r0
 *   clobbers (unused by callers): nz c v r1 r2 r4 r6
 *   preserved: - */

#define SLOT_KEY_OFFSET       0x90
#define SLOT_TABLE_STRIDE     4
#define SLOT_TABLE_LAST_INDEX 0xBC

/* Scan entries 0..SLOT_TABLE_LAST_INDEX for a key match. */
u32 find_slot_index(u32 id) {
    u32 key = id + SLOT_KEY_OFFSET;
    u32 entry = A_word_201DA80;
    u32 index;

    for (index = 0; index <= SLOT_TABLE_LAST_INDEX; index++) {
        if (key == LD16(entry))
            return index;
        entry += SLOT_TABLE_STRIDE;
    }
    return 0;
}

Next sub_8135DF8(void) {
    R0 = find_slot_index(R0);
    RETURN_TO_CALLER();
}

/* ── battle_collectKeyItemCounts ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_CheckKeyItem_result_battle_collectKeyItemCounts;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result_battle_collectKeyItemCounts call_CheckKeyItem_battle_collectKeyItemCounts(u32 r0) {
    R0 = r0;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result_battle_collectKeyItemCounts){ R0, R1, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r0, r2; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result_battle_collectKeyItemCounts;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result_battle_collectKeyItemCounts call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_collectKeyItemCounts(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result_battle_collectKeyItemCounts){ R0, R2 };
}

typedef struct { u32 r0, r2; } call_battleObject_getByIndex_813B780_result_battle_collectKeyItemCounts;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result_battle_collectKeyItemCounts call_battleObject_getByIndex_813B780_battle_collectKeyItemCounts(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result_battle_collectKeyItemCounts){ R0, R2 };
}

/* battle_collectKeyItemCounts: 08135E18-08135E6C
 *
 * For each key item id in 0x91..0x14C that the player has (CheckKeyItem != 0),
 * subtract one for every slot in the 25-entry table that already holds that id,
 * and if anything is left and the matching battle object has its flag set,
 * append a 4-byte record {u16 id, u16 count} at the output cursor.
 *
 * Takes the output cursor and returns the advanced cursor.
 * The original leaves r0-r5, r7 unchanged on exit (the push/pop is not reproduced). */

#define KEY_ITEM_FIRST_ID    0x91
#define KEY_ITEM_LAST_ID     0x14C
#define KEY_ENTRY_TABLE_LEN  0x19   /* number of slots in the entry table */
#define KEY_ID_BIAS          0x90   /* table ids and battle-object indices are key id - 0x90 */

static u32 collect_key_item_counts(u32 out) {
    for (u32 key_id = KEY_ITEM_FIRST_ID; key_id <= KEY_ITEM_LAST_ID; key_id++) {
        u32 count = call_CheckKeyItem_battle_collectKeyItemCounts(key_id).r0;
        if (count == 0)
            continue;

        /* Each table slot that already holds this key item is not counted. */
        for (u32 slot = 0; slot < KEY_ENTRY_TABLE_LEN; slot++) {
            u32 entry = call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_collectKeyItemCounts(slot).r0;
            if (LD16(entry) + KEY_ID_BIAS == key_id)
                count--;
        }
        if (count == 0)
            continue;

        /* Only record it if the matching battle object has its flag byte (+3) set. */
        u32 battle_object = call_battleObject_getByIndex_813B780_battle_collectKeyItemCounts(key_id - KEY_ID_BIAS).r0;
        if (LD8(battle_object + 3) == 0)
            continue;

        ST16(out, key_id);
        ST16(out + 2, count);
        out += 4;
    }
    return out;
}

/* battle_collectKeyItemCounts(r6 = output cursor) -> r6 = advanced cursor */
Next battle_collectKeyItemCounts(void) {
    R6 = collect_key_item_counts(R6);
    RETURN_TO_CALLER();
}

/* ── battle_collectKeyItemSurplus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_CheckKeyItem_result;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result call_CheckKeyItem(u32 r0) {
    R0 = r0;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result){ R0, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r0; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result_battle_collectKeyItemSurplus;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result_battle_collectKeyItemSurplus call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_collectKeyItemSurplus(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result_battle_collectKeyItemSurplus){ R0 };
}

typedef struct { u32 r0, r2; } call_battleObject_getByIndex_813B780_result_battle_collectKeyItemSurplus;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result_battle_collectKeyItemSurplus call_battleObject_getByIndex_813B780_battle_collectKeyItemSurplus(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result_battle_collectKeyItemSurplus){ R0, R2 };
}

/* For each of four key-item IDs in a table, if CheckKeyItem reports the player owns
 * surplus copies, scan the 0x19 toolkit entries subtracting one per ID match,
 * then (if surplus remains and the battle-object byte-3 flag is set) append a
 * (key_id, surplus) pair to the caller's output list and advance the write pointer. */
static u32 collect_key_item_surplus(u32 out_ptr) {
    for (s32 i = 0; i < 4; i++) {
        u32 key_id = LD32(A_off_8135EDC + i * 4);

        /* CheckKeyItem: r0 = number of surplus copies (0 = skip this ID) */
        call_CheckKeyItem_result ck = call_CheckKeyItem(key_id);
        s32 surplus = ck.r0;
        if (surplus == 0)
            continue;

        /* Scan toolkit entries; each whose +0x90 field equals key_id uses one copy */
        for (s32 e = 0; e < 0x19; e++) {
            u32 ep = call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_collectKeyItemSurplus(e).r0;
            if ((LD16(ep) + 0x90) == key_id)
                surplus--;
        }
        if (surplus == 0)
            continue;

        /* Look up the battle object (index = key_id - 0x90); require its byte-3 flag */
        call_battleObject_getByIndex_813B780_result_battle_collectKeyItemSurplus bo =
            call_battleObject_getByIndex_813B780_battle_collectKeyItemSurplus(key_id - 0x90);
        if (LD8(bo.r0 + 3) == 0)
            continue;

        /* Record (key_id, surplus) into the output list */
        ST16(out_ptr, key_id);
        ST16(out_ptr + 2, surplus);
        out_ptr += 4;
    }
    return out_ptr;
}

/* battle_collectKeyItemSurplus(r6 = output list ptr, r10 = toolkit base) -> r2 r3 r5 r6 */
Next battle_collectKeyItemSurplus(void) {
    R6 = collect_key_item_surplus(R6);
    RETURN_TO_CALLER();
}

/* ── navicust_getMoveDir ── */
/* Direction code for a move from the position at +0x24 to the one at +0x26.
 * Returns 0xC when the flag argument is set (the object is not read in that case),
 * 0xC when the move is exactly 4 units, 0 when the positions are equal,
 * 8 when the first is greater, else 4. */
u32 navicust_moveDirCode(u32 flagArg, u32 obj) {
    u32 from, to, distance;
    u32 fromAddr, toAddr;

    /* A nonzero flag argument short-circuits before the object is read. */
    if (flagArg != 0)
        return 0xC;

    /* Addresses of the cursor's start and destination coordinates (halfwords).
     * The struct type of the object is not identified in this part, so the
     * field offsets stay as plain numbers. */
    fromAddr = obj + 0x24;      /* start coordinate */
    toAddr = obj + 0x26;        /* destination coordinate */
    from = LD16(fromAddr);
    to = LD16(toAddr);

    if (from >= to)
        distance = from - to;
    else
        distance = to - from;

    if (distance == 4)
        return 0xC;
    if (from == to)
        return 0;
    if (from > to)
        return 8;
    return 4;
}

/* navicust_getMoveDir(r1 = flag argument, r5 = object) -> r0 */
Next navicust_getMoveDir(void) {
    R0 = navicust_moveDirCode(R1, R5);
    RETURN_TO_CALLER();
}

/* ── navicust_getCellProgramId ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_sub_8135F34_result;
/* register form: generated wrapper: navicust_drawLabelText_8135F34 has no typed C interface yet */
static inline call_sub_8135F34_result call_sub_8135F34(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawLabelText_8135F34);
    return (call_sub_8135F34_result){ R2, R8, R9, R10, R11, R12 };
}

/* Looks up the program id for the Navicust cell whose record is at `cell`.
 * Reads two halfword counters from the record, indexes a 4-byte-per-entry
 * table with their sum, and passes (entry - 0x90) / 4 to navicust_drawLabelText_8135F34. */
static call_sub_8135F34_result navicust_program_for_cell(u32 cell) {
    u32 table_index = (LD16(cell + 0x20) + LD16(cell + 0x24)) << 2;
    u32 entry = word_201DA80[table_index / sizeof(*word_201DA80)];
    u32 program_id = (entry - 0x90) >> 2;
    return call_sub_8135F34(program_id);
}

/* navicust_getCellProgramId: r5 = cell record -> r8..r12 (from navicust_drawLabelText_8135F34) */
Next navicust_getCellProgramId(void) {
    call_sub_8135F34_result res = navicust_program_for_cell(R5);
    R8 = res.r8;
    R9 = res.r9;
    R10 = res.r10;
    R11 = res.r11;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── navicust_drawLabelText_8135F34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 text_left_a, text_left_b, text_left_c, text_left_d, text_left_e, text_left_f, text_left_g; } call_renderTextGfx_8045F8C_result_sub_8135F34;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_sub_8135F34 call_renderTextGfx_8045F8C_sub_8135F34(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_sub_8135F34){ R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 copy_left_a, copy_left_b, copy_left_value, copy_left_c; bool z, n, c, v; } call_CopyBackgroundTiles_result_sub_8135F34;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_8135F34 call_CopyBackgroundTiles_sub_8135F34(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_8135F34){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Renders the Navi Customizer text string `text_id` into the GFX buffer, then
 * copies its tile block onto the background map. Returns the value the tile copy
 * leaves behind for the caller. */
static u32 draw_navi_customizer_text(u32 text_id) {
    enum {
        LABEL_TILES_VRAM = 0x600B800,  /* VRAM destination of the rendered glyphs */
        LABEL_WIDTH_TILES = 10,
        LABEL_TEXT_LINES = 3,
        LABEL_HEIGHT_TILES = 6,
        LABEL_MAP_X = 0x12,
        LABEL_MAP_Y = 0xD,
        LABEL_BG_BLOCK = 3
    };

    call_renderTextGfx_8045F8C_sub_8135F34(A_eNaviCustomizerGfxBuffer, text_id, A_byte_201B200,
                               LABEL_TILES_VRAM, LABEL_WIDTH_TILES, LABEL_TEXT_LINES,
                               A_textFontGlyphTiles_86A5D60, 0);
    return call_CopyBackgroundTiles_sub_8135F34(LABEL_MAP_X, LABEL_MAP_Y, LABEL_BG_BLOCK, A_byte_813565C,
                                                LABEL_WIDTH_TILES, LABEL_HEIGHT_TILES).copy_left_value;
}

/* navicust_drawLabelText_8135F34(r0 = text_id) -> r2 (r5 r8-r12 are left by the callees) */
Next navicust_drawLabelText_8135F34(void) {
    /* register form: the original pushes r4-r7 on entry and pops them back before
     * returning, but the callee wrappers leave their own values in these registers.
     * C has no way to restore a register the callee clobbered, so save the entry
     * values here and write them back. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = draw_navi_customizer_text(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8135F5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 callee_result; bool overflow; } call_call_sub_3005EBA_result_sub_8135F5C;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_8135F5C call_call_sub_3005EBA_sub_8135F5C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_8135F5C){ R2, OVERFLOW_FLAG() };
}

/* Fixed arguments of the shared BG tile routine (sub_3005EBA) used for the board redraw.
 * Their game meaning is not identified yet, so each is named by its argument slot. */
enum {
    NAVICUST_BG_LOAD_ARG0 = 0x12,
    NAVICUST_BG_LOAD_ARG1 = 0xD,
    NAVICUST_BG_LOAD_ARG2 = 3,
    NAVICUST_BG_LOAD_ARG4 = 0xA,
    NAVICUST_BG_LOAD_ARG5 = 6
};

/* sub_8135F5C: start the navi customizer graphics load.
 * Calls sub_3005EBA with fixed arguments (argument slots 0..5 = 0x12, 0xD, 3, 0, 0xA, 6).
 * The callee's result is whatever it leaves in the result register; it is not used here. */
static void start_navi_customizer_gfx_load(void) {
    call_call_sub_3005EBA_sub_8135F5C(NAVICUST_BG_LOAD_ARG0, NAVICUST_BG_LOAD_ARG1,
                                      NAVICUST_BG_LOAD_ARG2, 0,
                                      NAVICUST_BG_LOAD_ARG4, NAVICUST_BG_LOAD_ARG5);
}

/* Entry point: the original saves r4-r7 and restores them after the call. */
Next sub_8135F5C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    start_navi_customizer_gfx_load();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD9C_on_eTextScript201D280 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 firstResult, secondResult, thirdResult, fifthResult, sixthResult, seventhResult; bool carry, overflow; } call_chatbox_runScript_803FD9C_result_chatbox_runScript_803FD9C_on_eTextScript201D280;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result_chatbox_runScript_803FD9C_on_eTextScript201D280 call_chatbox_runScript_803FD9C_chatbox_runScript_803FD9C_on_eTextScript201D280(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result_chatbox_runScript_803FD9C_on_eTextScript201D280){ R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the text script at eTextScript201D280 for script index scriptIdx.
 * The callee's results are left in the guest registers by the wrapper. */
static void run_eTextScript201D280(u32 scriptIdx, u32 runnerArgA, u32 runnerArgB) {
    call_chatbox_runScript_803FD9C_chatbox_runScript_803FD9C_on_eTextScript201D280(A_eTextScript201D280, scriptIdx, runnerArgA, runnerArgB);
}

/* Adapter: script index in R0, the two runner arguments in R4 and R5; the callee's results are left in place. */
Next chatbox_runScript_803FD9C_on_eTextScript201D280(void) {
    run_eTextScript201D280(R0, R4, R5);
    RETURN_TO_CALLER();
}

/* ── navicust_loadSelectedCellParams ── */
/* Reads the selected cell's (row, column) from the entity, looks up a two-byte
 * parameter pair in the cell table, and stores both values as halfwords in the
 * entity's result fields. Each table row is 8 bytes; each column entry is 2 bytes. */
static void navicust_load_selected_cell_params(u32 entity) {
    u32 row = LD8(entity + 0xF);        /* row index byte */
    u32 column = LD16(entity + 0x20);   /* column index halfword */
    u32 entry = A_byte_8135FC4 + (row << 3) + (column << 1);

    ST16(entity + 0x28, LD8(entry));        /* first parameter */
    ST16(entity + 0x2C, LD8(entry + 1));    /* second parameter */
}

/* navicust_loadSelectedCellParams(r5 = entity) -> (no registers) */
Next navicust_loadSelectedCellParams(void) {
    navicust_load_selected_cell_params(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8135FDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r10; } call_navicust_boardCursorUp_result_sub_8135FDC;
/* register form: generated wrapper: navicust_boardCursorUp has no typed C interface yet */
static inline call_navicust_boardCursorUp_result_sub_8135FDC call_navicust_boardCursorUp_sub_8135FDC(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(navicust_boardCursorUp);
    return (call_navicust_boardCursorUp_result_sub_8135FDC){ R5, R10 };
}

void exit_navicust_board_screen(u32 menu);
/* generated wrapper: navicust_exitBoardScreen calls its typed function exit_navicust_board_screen directly (C values, no guest registers) */
static inline void call_navicust_exitBoardScreen(u32 menu) {
    exit_navicust_board_screen(menu);
}

void set_state30_if_entry_active(u32 obj);
/* generated wrapper: object_setState30IfAnyUnk2004190EntryActive calls its typed function set_state30_if_entry_active directly (C values, no guest registers) */
static inline void call_object_setState30IfAnyUnk2004190EntryActive_sub_8135FDC(u32 obj) {
    set_state30_if_entry_active(obj);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_8135FDC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8135FDC call_PlaySoundEffect_sub_8135FDC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8135FDC){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_navicust_exitScreen_result;
/* register form: generated wrapper: navicust_exitScreen has no typed C interface yet */
static inline call_navicust_exitScreen_result call_navicust_exitScreen(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_exitScreen);
    return (call_navicust_exitScreen_result){ R8, R9, R10, R11, R12 };
}

void play_item_sound(u32 obj);
/* generated wrapper: sub_8136100 calls its typed function play_item_sound directly (C values, no guest registers) */
static inline void call_sub_8136100(u32 obj) {
    play_item_sound(obj);
}

typedef struct { u32 r0; bool z, n; } call_battle_checkItemFlagFor_813B9B4_result_sub_8135FDC;
/* register form: generated wrapper: battle_checkItemFlagFor_813B9B4 has no typed C interface yet */
static inline call_battle_checkItemFlagFor_813B9B4_result_sub_8135FDC call_battle_checkItemFlagFor_813B9B4_sub_8135FDC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkItemFlagFor_813B9B4);
    return (call_battle_checkItemFlagFor_813B9B4_result_sub_8135FDC){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r5; } call_sub_8135F5C_result_sub_8135FDC;
/* register form: generated wrapper: sub_8135F5C has no typed C interface yet */
static inline call_sub_8135F5C_result_sub_8135FDC call_sub_8135F5C_sub_8135FDC(void) {
    GUEST_CALL(sub_8135F5C);
    return (call_sub_8135F5C_result_sub_8135FDC){ R2, R5 };
}

typedef struct { u32 r0; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result_sub_8135FDC;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result_sub_8135FDC call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_8135FDC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result_sub_8135FDC){ R0 };
}

typedef struct { u32 r2, r5, r8, r9, r10, r11, r12; } call_navicust_drawLabelText_8135F34_result;
/* register form: generated wrapper: navicust_drawLabelText_8135F34 has no typed C interface yet */
static inline call_navicust_drawLabelText_8135F34_result call_navicust_drawLabelText_8135F34(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawLabelText_8135F34);
    return (call_navicust_drawLabelText_8135F34_result){ R2, R5, R8, R9, R10, R11, R12 };
}

/* Navicust board screen: handle joypad input for the cursor/menu.
 * Returns the final r5 (board pointer; boardCursorUp and the redraw helpers may change it). */
static u32 navicust_board_handle_input_sub_8135FDC(u32 r2, u32 board) {
    u32 joypad = LD32(A_eToolkit + oToolkit_JoypadPtr);
    u32 pressed = LD16(joypad + 2);
    u32 limits = A_byte_81360AC + LD8(board + 0xF) * 2;   /* {max column, max row} for this board */

    if (pressed & 8) {
        board = call_navicust_boardCursorUp_sub_8135FDC(r2, board).r5;
        call_navicust_exitBoardScreen(board);
        return board;
    }
    if (pressed & 4) {
        call_object_setState30IfAnyUnk2004190EntryActive_sub_8135FDC(board);
        return board;
    }
    if (pressed & 2) {
        call_PlaySoundEffect_sub_8135FDC(SOUND_EXIT_SUBMENU, r2);
        call_navicust_exitScreen(board);
        return board;
    }
    if (pressed & 1) {
        call_sub_8136100(board);
        return board;
    }

    /* Repeating directional input */
    joypad = LD32(A_eToolkit + oToolkit_JoypadPtr);
    u32 held = LD16(joypad + 4);

    if (held & 0xC0) {                       /* up / down: move row */
        s32 max = (s32)LD8(limits + 1);
        r2 = (u32)max;
        s32 step = (held & 0x40) ? -1 : 1;
        s32 row = (s32)(LD16(board + 0x2C) + step);
        if (row < 0 || row >= max)
            row = (s32)LD16(board + 0x2E);   /* wrap */
        ST16(board + 0x2C, row);
    }

    if (held & 0x30) {                       /* left / right: move column */
        s32 max = (s32)LD8(limits);
        r2 = (u32)max;
        s32 step = (held & 0x20) ? -1 : 1;
        s32 col = (s32)(LD16(board + 0x28) + step);
        if (col >= 0 && col >= max) {        /* ran off the right edge: leave */
            call_navicust_exitScreen(board);
            return board;
        }
        if (col < 0)
            col = (s32)LD16(board + 0x2A);   /* wrap */
        ST16(board + 0x28, col);
    }

    /* Update the label text for the selected cell */
    {
        u32 item = LD16(board + 0x28);
        u32 col2 = LD16(board + 0x2C);
        call_battle_checkItemFlagFor_813B9B4_result_sub_8135FDC chk = call_battle_checkItemFlagFor_813B9B4_sub_8135FDC(item, col2);
        if (chk.z) {
            call_sub_8135F5C_result_sub_8135FDC res = call_sub_8135F5C_sub_8135FDC();
            r2 = res.r2;
            board = res.r5;
        } else {
            u32 entry = call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_8135FDC(chk.r0 - 1).r0;
            u32 label = LD16(entry) >> 2;
            call_navicust_drawLabelText_8135F34_result res = call_navicust_drawLabelText_8135F34(label);
            r2 = res.r2;
            board = res.r5;
        }
    }

    /* Cursor moved: play the move sound */
    if (LD16(board + 0x28) != LD16(board + 0x2A) ||
        LD16(board + 0x2C) != LD16(board + 0x2E)) {
        call_PlaySoundEffect_sub_8135FDC(SOUND_MENU_CUR_MOVE, r2);
    }
    return board;
}

/* sub_8135FDC(r2, r5 = board) -> r5
 * The original pushes/pops r4-r7, so the callee-clobbered r4/r6/r7 are restored here. */
Next sub_8135FDC(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = navicust_board_handle_input_sub_8135FDC(R2, R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_exitScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_81362B8 has no typed C interface yet */
static inline void call_sub_81362B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_81362B8);
}

/* register form: generated wrapper: navicust_setObjPoseFromTable_81362F8 has no typed C interface yet */
static inline void call_navicust_setObjPoseFromTable_81362F8_navicust_exitScreen(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_setObjPoseFromTable_81362F8);
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_navicust_getCellProgramId_result_navicust_exitScreen;
/* register form: generated wrapper: navicust_getCellProgramId has no typed C interface yet */
static inline call_navicust_getCellProgramId_result_navicust_exitScreen call_navicust_getCellProgramId_navicust_exitScreen(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_getCellProgramId);
    return (call_navicust_getCellProgramId_result_navicust_exitScreen){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7; } call_battle_beastOut_uploadSprites_813660C_result_navicust_exitScreen;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_battle_beastOut_uploadSprites_813660C_result_navicust_exitScreen call_battle_beastOut_uploadSprites_813660C_navicust_exitScreen(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_battle_beastOut_uploadSprites_813660C_result_navicust_exitScreen){ R5, R6, R7 };
}

typedef struct { u32 r2, r5, r6, r7; } call_navicust_drawBoardTilemap_result_navicust_exitScreen;
/* register form: generated wrapper: navicust_drawBoardTilemap has no typed C interface yet */
static inline call_navicust_drawBoardTilemap_result_navicust_exitScreen call_navicust_drawBoardTilemap_navicust_exitScreen(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawBoardTilemap);
    return (call_navicust_drawBoardTilemap_result_navicust_exitScreen){ R2, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_navicust_exitScreen;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_navicust_exitScreen call_PlaySoundEffect_navicust_exitScreen(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_navicust_exitScreen){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Leave the navicust screen: mark the menu state as exiting, reset the
 * object pose and cell program, redraw the sprites and board, then play
 * the exit sound. The callees leave r8-r12 as the wrappers return them. */
static void exit_navicust_screen(u32 menu) {
    ST8(menu + 2, 0x0C);
    call_sub_81362B8(menu);
    call_navicust_setObjPoseFromTable_81362F8_navicust_exitScreen(menu);
    call_navicust_getCellProgramId_navicust_exitScreen(menu);

    call_battle_beastOut_uploadSprites_813660C_navicust_exitScreen(0);
    call_navicust_drawBoardTilemap_result_navicust_exitScreen tilemap = call_navicust_drawBoardTilemap_navicust_exitScreen(0);
    call_PlaySoundEffect_navicust_exitScreen(SOUND_EXIT_SUBMENU, tilemap.r2);
}

/* navicust_exitScreen(r5 = menu) -> r8-r12 left by navicust_getCellProgramId */
Next navicust_exitScreen(void) {
    exit_navicust_screen(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_exitBoardScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: navicust_setObjPoseFromTable_81362F8 has no typed C interface yet */
static inline void call_navicust_setObjPoseFromTable_81362F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_setObjPoseFromTable_81362F8);
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_navicust_getCellProgramId_result_navicust_exitBoardScreen;
/* register form: generated wrapper: navicust_getCellProgramId has no typed C interface yet */
static inline call_navicust_getCellProgramId_result_navicust_exitBoardScreen call_navicust_getCellProgramId_navicust_exitBoardScreen(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_getCellProgramId);
    return (call_navicust_getCellProgramId_result_navicust_exitBoardScreen){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7; } call_battle_beastOut_uploadSprites_813660C_result;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_battle_beastOut_uploadSprites_813660C_result call_battle_beastOut_uploadSprites_813660C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_battle_beastOut_uploadSprites_813660C_result){ R5, R6, R7 };
}

typedef struct { u32 r2, r5, r6, r7; } call_navicust_drawBoardTilemap_result_navicust_exitBoardScreen;
/* register form: generated wrapper: navicust_drawBoardTilemap has no typed C interface yet */
static inline call_navicust_drawBoardTilemap_result_navicust_exitBoardScreen call_navicust_drawBoardTilemap_navicust_exitBoardScreen(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawBoardTilemap);
    return (call_navicust_drawBoardTilemap_result_navicust_exitBoardScreen){ R2, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_navicust_exitBoardScreen;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_navicust_exitBoardScreen call_PlaySoundEffect_navicust_exitBoardScreen(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_navicust_exitBoardScreen){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    NAVICUST_MENU_STATE_OFFSET = 0x2,  /* state byte in the NaviCust menu struct */
    NAVICUST_STATE_EXIT_BOARD  = 0xC
};

/* Leave the NaviCust board screen: switch the menu to its exit state,
 * restore the object pose and board graphics, and play the exit sound. */
void exit_navicust_board_screen(u32 menu) {
    ST8(menu + NAVICUST_MENU_STATE_OFFSET, NAVICUST_STATE_EXIT_BOARD);

    call_navicust_setObjPoseFromTable_81362F8(menu);
    call_navicust_getCellProgramId_navicust_exitBoardScreen(menu);
    call_battle_beastOut_uploadSprites_813660C(0);

    /* PlaySoundEffect also takes r2, which is whatever the tilemap draw left there. */
    call_navicust_drawBoardTilemap_result_navicust_exitBoardScreen tilemap = call_navicust_drawBoardTilemap_navicust_exitBoardScreen(0);
    call_PlaySoundEffect_navicust_exitBoardScreen(SOUND_EXIT_SUBMENU, tilemap.r2);
}

/* navicust_exitBoardScreen(r5 = NaviCust menu struct) */
Next navicust_exitBoardScreen(void) {
    exit_navicust_board_screen(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8136100 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool z, n; } call_battle_checkItemFlagFor_813B9B4_result_sub_8136100;
/* register form: generated wrapper: battle_checkItemFlagFor_813B9B4 has no typed C interface yet */
static inline call_battle_checkItemFlagFor_813B9B4_result_sub_8136100 call_battle_checkItemFlagFor_813B9B4_sub_8136100(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkItemFlagFor_813B9B4);
    return (call_battle_checkItemFlagFor_813B9B4_result_sub_8136100){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r4, r5, r6; } call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_8136100;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_8136100 call_battle_spawnEStructRecordsFromTable_80465A0_sub_8136100(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_8136100){ R1, R2, R4, R5, R6 };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_sub_8136100;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8136100 call_PlaySoundEffect_sub_8136100(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8136100){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sound effect IDs: 0x69 when the item flag check fails, 0x81 when items spawn. */
#define SFX_NO_ITEM_CHECK  0x69
#define SFX_ITEM_SPAWNED   0x81

/* Reads the item check inputs from the block at obj (r5). If the check sets Z,
 * plays the plain sound. Otherwise clears the block's two counters, sets its
 * state byte to 0x1C, spawns the E-struct records, and plays the spawn sound. */
void play_item_sound(u32 obj) {
    call_battle_checkItemFlagFor_813B9B4_result_sub_8136100 check;
    call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_8136100 spawn;

    check = call_battle_checkItemFlagFor_813B9B4_sub_8136100((u32)LD16(obj + 0x28),
                                                 (u32)LD16(obj + 0x2C));
    if (check.z) {
        call_PlaySoundEffect_sub_8136100(SFX_NO_ITEM_CHECK, check.r2);
        return;
    }

    ST16(obj + 0x30, 0);
    ST16(obj + 0x32, 0);
    ST8(obj + 0x02, 0x1C);

    spawn = call_battle_spawnEStructRecordsFromTable_80465A0_sub_8136100(A_byte_8135654);
    call_PlaySoundEffect_sub_8136100(SFX_ITEM_SPAWNED, spawn.r2);
}

/* sub_8136100(r5 = block) -> nothing (r10 is left by the sound callee) */
Next sub_8136100(void) {
    play_item_sound(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_handlePlacementCursorInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r8, r9, r10, r11, r12; } call_navicust_confirmPartPlacement_result;
/* register form: generated wrapper: navicust_confirmPartPlacement has no typed C interface yet */
static inline call_navicust_confirmPartPlacement_result call_navicust_confirmPartPlacement(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(navicust_confirmPartPlacement);
    return (call_navicust_confirmPartPlacement_result){ R8, R9, R10, R11, R12 };
}

typedef struct { u32 r10; } call_navicust_handlePlacementCancelInput_result;
/* register form: generated wrapper: navicust_handlePlacementCancelInput has no typed C interface yet */
static inline call_navicust_handlePlacementCancelInput_result call_navicust_handlePlacementCancelInput(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(navicust_handlePlacementCancelInput);
    return (call_navicust_handlePlacementCancelInput_result){ R10 };
}

typedef struct { u32 r4, r5, r7; bool z, n; } call_battleObject_hasKeyItem_result;
/* register form: generated wrapper: battleObject_hasKeyItem has no typed C interface yet */
static inline call_battleObject_hasKeyItem_result call_battleObject_hasKeyItem(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_hasKeyItem);
    return (call_battleObject_hasKeyItem_result){ R4, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 navicust_get_placement_cursor_step(void);
/* generated wrapper: navicust_getPlacementCursorStep calls its typed function navicust_get_placement_cursor_step directly (C values, no guest registers) */
static inline u32 call_navicust_getPlacementCursorStep(void) {
    return navicust_get_placement_cursor_step();
}

/* register form: generated wrapper: storeWorkByte_813B920 has no typed C interface yet */
static inline void call_storeWorkByte_813B920(u32 r0) {
    R0 = r0;
    GUEST_CALL(storeWorkByte_813B920);
}

typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_sub_8136384_result;
/* register form: generated wrapper: navicust_clampPlacementCursorToGrid_8136384 has no typed C interface yet */
static inline call_sub_8136384_result call_sub_8136384(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_clampPlacementCursorToGrid_8136384);
    return (call_sub_8136384_result){ R2, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r4, r5, r8, r9, r10, r11, r12; } call_sub_813633C_result;
/* register form: generated wrapper: sub_813633C has no typed C interface yet */
static inline call_sub_813633C_result call_sub_813633C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_813633C);
    return (call_sub_813633C_result){ R0, R1, R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r4, r5, r8, r9, r10, r11, r12; } call_sub_8136318_result;
/* register form: generated wrapper: navicust_getPlacementGridOffset_8136318 has no typed C interface yet */
static inline call_sub_8136318_result call_sub_8136318(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(navicust_getPlacementGridOffset_8136318);
    return (call_sub_8136318_result){ R0, R1, R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_navicust_handlePlacementCursorInput;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_navicust_handlePlacementCursorInput call_PlaySoundEffect_navicust_handlePlacementCursorInput(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_navicust_handlePlacementCursorInput){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Scroll a menu cursor position by dir inside [lo, hi). A move out of range wraps back to
 * the first position, stored 2 bytes after pos_off. Returns the stored position. */
static s32 scroll_menu_cursor(u32 cursor, u32 pos_off, s32 dir, s32 lo, s32 hi) {
    s32 pos = LD16(cursor + pos_off) + dir;
    if (pos < lo || pos >= hi)
        pos = LD16(cursor + pos_off + 2);
    ST16(cursor + pos_off, pos);
    return pos;
}

/* Placement-mode cursor input. r2_in is forwarded unchanged to the confirm and cancel
 * helpers. Cursor moves play the menu cursor sound. */
static void handle_placement_cursor_input(u32 r2_in, u32 cursor, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    Joypad *joypad = toolkit->JoypadPtr;
    u32 held = joypad->Pressed;
    u32 table;
    bool has_key;

    /* A confirms the placement, B cancels it. */
    if (held & 1) {
        call_navicust_confirmPartPlacement(r2_in, cursor);
        return;
    }
    if (held & 2) {
        call_navicust_handlePlacementCancelInput(r2_in, cursor);
        return;
    }

    /* Each cursor kind has a pair of list limits in byte_8136210. */
    table = A_byte_8136210 + (LD8(cursor + 0xF) << 1);
    has_key = !call_battleObject_hasKeyItem(cursor).z;

    /* With the key item, L/R (0x200/0x100) steps through the four cursor slots. */
    if (has_key && (held & 0x300)) {
        s32 dir = (held & 0x200) ? -1 : 1;
        u32 slot = (call_navicust_getPlacementCursorStep() + dir) & 3;
        u32 sound_r2;

        call_storeWorkByte_813B920(slot);
        ST8(cursor + 0xE, slot);
        sound_r2 = call_sub_8136384(cursor).r2;
        call_PlaySoundEffect_navicust_handlePlacementCursorInput(SOUND_MENU_CUR_MOVE, sound_r2);
        return;
    }

    /* D-pad: move within the list limits, reading the joypad state again. */
    {
        u32 pressed = toolkit->JoypadPtr->LowSensitivityHeld;

        if (pressed & 0xC0) {
            call_sub_813633C_result limits = call_sub_813633C(LD8(table + 1), cursor);
            s32 dir;
            s32 pos;

            if (limits.r0 == limits.r1)
                return;
            dir = (pressed & 0x40) ? -1 : 1;
            pos = scroll_menu_cursor(cursor, 0x2C, dir, limits.r0, limits.r1);
            if (pos != LD16(cursor + 0x2E))
                call_PlaySoundEffect_navicust_handlePlacementCursorInput(SOUND_MENU_CUR_MOVE, pos);
            return;
        }

        if (pressed & 0x30) {
            call_sub_8136318_result limits = call_sub_8136318(LD8(table), cursor);
            s32 dir;
            s32 pos;

            if (limits.r0 == limits.r1)
                return;
            dir = (pressed & 0x20) ? -1 : 1;
            pos = scroll_menu_cursor(cursor, 0x28, dir, limits.r0, limits.r1);
            if (pos != LD16(cursor + 0x2A))
                call_PlaySoundEffect_navicust_handlePlacementCursorInput(SOUND_MENU_CUR_MOVE, pos);
            return;
        }
    }
}

/* navicust_handlePlacementCursorInput: r2 r5 r10 -> r5 r8 r9 r10 r11 r12 (callee wrappers
 * leave r8-r12 as the callees do; r5 is restored by the original's pop). */
Next navicust_handlePlacementCursorInput(void) {
    handle_placement_cursor_input(R2, R5, R10);
    RETURN_TO_CALLER();
}

/* ── navicust_handleBoardConfirm ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u32 call_beastsp_getCodeEntry_navicust_handleBoardConfirm(u32 index) {
    return beastsp_code_entry_address(index);
}

typedef struct { u32 r2, r5, r6, r7; bool z, n; } call_navicust_hasBoardJackInKeyItem_result;
u32 board_jack_key_item_held(u32 position);
/* register form: generated wrapper: navicust_hasBoardJackInKeyItem runs its typed function board_jack_key_item_held directly (the adapter's statements, no GUEST_CALL) */
static inline call_navicust_hasBoardJackInKeyItem_result call_navicust_hasBoardJackInKeyItem(u32 r0) {
    R0 = r0;
    R0 = board_jack_key_item_held(R0);
    SET_FLAGS_NZ(R0);
    return (call_navicust_hasBoardJackInKeyItem_result){ R2, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result_navicust_handleBoardConfirm;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_navicust_handleBoardConfirm call_battle_resetEStructRecords_8046664_navicust_handleBoardConfirm(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_navicust_handleBoardConfirm){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r5, r6, r7; } call_sub_813660C_result_navicust_handleBoardConfirm;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_sub_813660C_result_navicust_handleBoardConfirm call_sub_813660C_navicust_handleBoardConfirm(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_sub_813660C_result_navicust_handleBoardConfirm){ R5, R6, R7 };
}

typedef struct { u32 r2, r5, r6, r7; } call_navicust_drawBoardTilemap_result_navicust_handleBoardConfirm;
u32 draw_board_tilemap(u32 arg, u32 toolkit);
/* register form: generated wrapper: navicust_drawBoardTilemap runs its typed function draw_board_tilemap directly (the adapter's statements, no GUEST_CALL) */
static inline call_navicust_drawBoardTilemap_result_navicust_handleBoardConfirm call_navicust_drawBoardTilemap_navicust_handleBoardConfirm(u32 r0) {
    R0 = r0;
    R2 = draw_board_tilemap(R0, R10);
    return (call_navicust_drawBoardTilemap_result_navicust_handleBoardConfirm){ R2, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_navicust_handleBoardConfirm;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_navicust_handleBoardConfirm call_PlaySoundEffect_navicust_handleBoardConfirm(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_navicust_handleBoardConfirm){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void setup_beast_out_object(u32 obj, u32 toolkit);
/* register form: generated wrapper: object_beastOutSetup runs its typed function setup_beast_out_object directly (the adapter's statements, no GUEST_CALL) */
static inline void call_object_beastOutSetup(u32 r5) {
    R5 = r5;
    setup_beast_out_object(R5, R10);
}

void copy_state_to_work_buffer(void);
/* generated wrapper: battle_copyTrackedTagsToWorkBuffer_813677C calls its typed function copy_state_to_work_buffer directly (C values, no guest registers) */
static inline void call_sub_813677C(void) {
    copy_state_to_work_buffer();
}

/* Menu state fields (offsets from the r5 menu struct) */
#define MENU_STATE          0x02   /* u8: current menu sub-state */
#define MENU_LIST_SCROLL    0x20   /* u16: first visible list entry */
#define MENU_LIST_CURSOR    0x24   /* u16: cursor row within the visible list */

/* Values written to MENU_STATE */
#define MENU_STATE_OPEN_BOARD   0x10
#define MENU_STATE_BEAST_OUT    0x2C

/* Board code that starts the Beast Out sequence instead of opening a board */
#define BOARD_CODE_BEAST_OUT    0x14C

/* Handle confirming the selected entry: reject it, open its board,
 * or start the Beast Out sequence. */
void handle_board_confirm(u32 menu) {
    u32 index = LD16(menu + MENU_LIST_CURSOR) + LD16(menu + MENU_LIST_SCROLL);
    u32 entry = call_beastsp_getCodeEntry_navicust_handleBoardConfirm(index);
    u32 code = LD16(entry);

    /* r2 left by the preceding call is handed on to PlaySoundEffect */
    call_navicust_hasBoardJackInKeyItem_result keyItem =
        call_navicust_hasBoardJackInKeyItem(code);

    if (keyItem.z) {
        /* the required key item is missing */
        u32 r2 = call_battle_resetEStructRecords_8046664_navicust_handleBoardConfirm().r2;
        call_PlaySoundEffect_navicust_handleBoardConfirm(SOUND_CANT_JACK_IN, r2);
    } else if (code == BOARD_CODE_BEAST_OUT) {
        call_PlaySoundEffect_navicust_handleBoardConfirm(SOUND_SELECT_82, keyItem.r2);
        ST8(menu + MENU_STATE, MENU_STATE_BEAST_OUT);
        call_object_beastOutSetup(menu);
        call_sub_813677C();
    } else if (LD16(entry + 2) == 0) {
        /* the entry has nothing to open */
        call_PlaySoundEffect_navicust_handleBoardConfirm(SOUND_CANT_JACK_IN, keyItem.r2);
    } else {
        ST8(menu + MENU_STATE, MENU_STATE_OPEN_BOARD);
        call_sub_813660C_navicust_handleBoardConfirm(1);
        u32 r2 = call_navicust_drawBoardTilemap_navicust_handleBoardConfirm(1).r2;
        call_PlaySoundEffect_navicust_handleBoardConfirm(SOUND_MENU_SELECT, r2);
    }
}

/* navicust_handleBoardConfirm(r5 = menu state) */
Next navicust_handleBoardConfirm(void) {
    handle_board_confirm(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_boardInputCancelExit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5; } call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_navicust_boardInputCancelExit;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201D280 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_navicust_boardInputCancelExit call_chatbox_runScript_803FD9C_on_eTextScript201D280_navicust_boardInputCancelExit(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201D280);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_navicust_boardInputCancelExit){ R2, R5 };
}

typedef struct { u32 r2, r3, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_navicust_boardInputCancelExit;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_navicust_boardInputCancelExit call_PlaySoundEffect_navicust_boardInputCancelExit(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_navicust_boardInputCancelExit){ R2, R3, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* navicust_boardInputCancelExit: plays the cancel sound and stores 0x34 at byte
 * offset 2 of the object at r5. The chatbox script runs first with argument 0.
 * Returns r5 as PlaySoundEffect left it, which is the value the store uses. */
static u32 navicust_board_input_cancel_exit(u32 r4, u32 r5) {
    call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_navicust_boardInputCancelExit chat =
        call_chatbox_runScript_803FD9C_on_eTextScript201D280_navicust_boardInputCancelExit(0, r4, r5);

    call_PlaySoundEffect_result_navicust_boardInputCancelExit sfx =
        call_PlaySoundEffect_navicust_boardInputCancelExit(SOUND_UNSELECT_7B, chat.r2);

    u32 object = sfx.r5;
    ST8(object + 2, 0x34);
    return object;
}

/* navicust_boardInputCancelExit (0813627C): r4, r5 in; r5 out. */
Next navicust_boardInputCancelExit(void) {
    R5 = navicust_board_input_cancel_exit(R4, R5);
    RETURN_TO_CALLER();
}

/* ── beastsp_getCodeEntry ── */
/* Address of the code entry for index: word_201DA80 + index * 4.
 * Index is a word index, so it is scaled by 4 before the base is added. */
u32 beastsp_code_entry_address(u32 index) {
    return (index << 2) + A_word_201DA80;
}

/* beastsp_getCodeEntry(r0 = index) -> r0 = address of the entry */
Next beastsp_getCodeEntry(void) {
    R0 = beastsp_code_entry_address(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_hasBoardJackInKeyItem ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battleObject_getByIndex_813B780_result_navicust_hasBoardJackInKeyItem;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result_navicust_hasBoardJackInKeyItem call_battleObject_getByIndex_813B780_navicust_hasBoardJackInKeyItem(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result_navicust_hasBoardJackInKeyItem){ R0 };
}

typedef struct { u32 r0, r2, r3, r5, r6, r7; } call_npc_checkKeyItemTrampoline_803D138_result;
/* register form: generated wrapper: npc_checkKeyItemTrampoline_803D138 has no typed C interface yet */
static inline call_npc_checkKeyItemTrampoline_803D138_result call_npc_checkKeyItemTrampoline_803D138(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(npc_checkKeyItemTrampoline_803D138);
    return (call_npc_checkKeyItemTrampoline_803D138_result){ R0, R2, R3, R5, R6, R7 };
}

/* Key-item check for the battle object at (position - 0x90). The key-item id is
 * the position rounded down to a multiple of 4. Returns the callee's r0, which
 * is nonzero when the key item is held. */
u32 board_jack_key_item_held(u32 position) {
    u32 object = call_battleObject_getByIndex_813B780_navicust_hasBoardJackInKeyItem(position - 0x90).r0;
    u32 key_item = position & ~3u;
    u32 object_byte = LD8(object + 3);   /* byte 3 of the battle object */
    return call_npc_checkKeyItemTrampoline_803D138(key_item, object_byte, object).r0;
}

/* navicust_hasBoardJackInKeyItem(r0 = position) -> r0; Z set when the key item is not held */
Next navicust_hasBoardJackInKeyItem(void) {
    R0 = board_jack_key_item_held(R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81362B8 ── */
/* Cap a per-object slot value by a table lookup, then store it at +0x20.
 * The cap comes from the 8-byte row selected by the byte at +0x0F, indexed
 * by the halfword at +0x2C. Caps of 4 or more become 3. If the cap is below
 * the halfword limit at +0x1E, it is stored; otherwise limit - 1 is stored. */
static void update_slot_cap(u32 obj) {
    u32 index = LD16(obj + 0x2C);
    s32 limit = (s32)LD16(obj + 0x1E);
    u32 row = A_byte_81362E0 + ((u32)LD8(obj + 0x0F) << 3);
    s32 cap = (s32)LD8(row + index);

    if (cap >= 4)
        cap = 3;
    if (cap < limit)
        ST16(obj + 0x20, (u32)cap);
    else
        ST16(obj + 0x20, (u32)(limit - 1));
}

/* sub_81362B8(r5 = object) */
Next sub_81362B8(void) {
    update_slot_cap(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_setObjPoseFromTable_81362F8 ── */
/* Read one byte of the pose table at byte_8136310. The table index is a byte offset. */
static u32 pose_table_byte(u32 table_offset) {
    return LD8(A_byte_8136310 + table_offset);
}

/* Look up a 2-byte pose entry in byte_8136310, indexed by the object's
 * ContactState byte, and store its two bytes as halfwords at the object's
 * NameID and Damage fields.
 */
void set_pose_from_table(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 table_index = obj->ContactState;
    u32 entry_offset = table_index * 2;
    obj->NameID = pose_table_byte(entry_offset);
    obj->Damage = pose_table_byte(entry_offset + 1);
}

/* navicust_setObjPoseFromTable_81362F8(object pointer argument) -> nothing (r0/r1 are scratch and are clobbered) */
Next navicust_setObjPoseFromTable_81362F8(void) {
    set_pose_from_table(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_getPlacementGridOffset_8136318 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u32 call_beastsp_getCodeEntry_sub_8136318(u32 index) {
    return beastsp_code_entry_address(index);
}

typedef struct { u32 r0, r1, r3, r4, r8, r9, r10, r11, r12; } call_ai_getGridMargins_result;
/* register form: generated wrapper: ai_getGridMargins has no typed C interface yet */
static inline call_ai_getGridMargins_result call_ai_getGridMargins(u32 r0) {
    R0 = r0;
    GUEST_CALL(ai_getGridMargins);
    return (call_ai_getGridMargins_result){ R0, R1, R3, R4, R8, R9, R10, R11, R12 };
}

/* Grid-margin lookup result: r0 and r1 are the returned values. r4 is the caller's
 * own r4, passed through because the original restores it with pop. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r4;
} GridMarginPos;

/* Looks up the object's code entry and computes its grid position from the margins.
 * entry_r0 is the r0 value on entry; the original keeps (entry_r0 - 6) for its
 * final r1 adjustment. */
static GridMarginPos grid_margin_position(u32 obj, u32 entry_r0, u32 saved_r4) {
    u32 lookup_key = LD16(obj + 0x3A) + LD16(obj + 0x38);
    u32 code_entry = call_beastsp_getCodeEntry_sub_8136318(lookup_key);
    u32 margin_key = LD16(code_entry) - 0x90u;
    call_ai_getGridMargins_result margins = call_ai_getGridMargins(margin_key);

    u32 row_offset = entry_r0 - 6u;

    GridMarginPos pos;
    pos.r0 = 3u - margins.r0;
    pos.r1 = margins.r1 + 3u + row_offset;
    pos.r4 = saved_r4;
    return pos;
}

/* navicust_getPlacementGridOffset_8136318(r0 = entry value, r4 = caller's r4, r5 = object) -> r0, r1; r4 is restored. */
Next navicust_getPlacementGridOffset_8136318(void) {
    GridMarginPos pos = grid_margin_position(R5, R0, R4);
    R0 = pos.r0;
    R1 = pos.r1;
    R4 = pos.r4;
    RETURN_TO_CALLER();
}

/* ── sub_813633C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u32 call_beastsp_getCodeEntry_sub_813633C(u32 index) {
    return beastsp_code_entry_address(index);
}

typedef struct { u32 r2, r3, r4, r8, r9, r10, r11, r12; } call_ai_getGridMargins_result_sub_813633C;
/* register form: generated wrapper: ai_getGridMargins has no typed C interface yet */
static inline call_ai_getGridMargins_result_sub_813633C call_ai_getGridMargins_sub_813633C(u32 r0) {
    R0 = r0;
    GUEST_CALL(ai_getGridMargins);
    return (call_ai_getGridMargins_result_sub_813633C){ R2, R3, R4, R8, R9, R10, R11, R12 };
}

/* Bounds computed from the grid margins of the current Beast SP code entry. */
typedef struct {
    u32 first;   /* returned in r0 */
    u32 second;  /* returned in r1 */
} GridBounds;

/* Look up the code entry selected by the object's two halfword indices (+0x38, +0x3A),
 * fetch the grid margins for it, and turn them into a pair of bounds around `position`. */
static GridBounds get_code_grid_bounds(u32 position, u32 object) {
    u32 code_index = LD16(object + 0x3A) + LD16(object + 0x38);
    u32 code_entry = call_beastsp_getCodeEntry_sub_813633C(code_index);

    /* the entry's first halfword, rebased by 0x90, selects the margins */
    call_ai_getGridMargins_result_sub_813633C margins = call_ai_getGridMargins_sub_813633C(LD16(code_entry) - 0x90);

    GridBounds bounds;
    bounds.first = 3 - margins.r2;
    bounds.second = margins.r3 + 3 + (position - 6);
    return bounds;
}

/* sub_813633C(r0 = position, r5 = object) -> r0, r1 = bounds */
Next sub_813633C(void) {
    GridBounds bounds = get_code_grid_bounds(R0, R5);
    R0 = bounds.first;
    R1 = bounds.second;
    RETURN_TO_CALLER();
}

/* ── battleObject_hasKeyItem ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u32 call_beastsp_getCodeEntry(u32 index) {
    return beastsp_code_entry_address(index);
}

typedef struct { u32 r0, r2; } call_battleObject_getByIndex_813B780_result;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result call_battleObject_getByIndex_813B780(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result){ R0, R2 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_CheckKeyItem_result_battleObject_hasKeyItem;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result_battleObject_hasKeyItem call_CheckKeyItem_battleObject_hasKeyItem(u32 r0) {
    R0 = r0;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result_battleObject_hasKeyItem){ R0, R2, R3, R4, R5, R6, R7 };
}

/* Key-item check for the battle object in r5 (bn6f: battleObject_hasKeyItem, 08136364).
 * The object's code index is the sum of two halfwords at +0x38 and +0x3A. That index
 * resolves through beastsp_getCodeEntry to a code entry, and the entry's 16-bit ID
 * minus 0x90 selects a battle object. Byte +3 of that object plus 0x4F is the key item
 * ID to test. Returns CheckKeyItem's result (nonzero when the key item is held). */
static u32 has_key_item_for_object(u32 battleObj) {
    u32 codeIndex = LD16(battleObj + 0x3A) + LD16(battleObj + 0x38);
    u32 codeEntry = call_beastsp_getCodeEntry(codeIndex);
    u32 objectId = LD16(codeEntry) - 0x90;
    u32 targetObject = call_battleObject_getByIndex_813B780(objectId).r0;
    u32 keyItemId = LD8(targetObject + 3) + 0x4F;
    return call_CheckKeyItem_battleObject_hasKeyItem(keyItemId).r0;
}

/* battleObject_hasKeyItem(r5 = battle object) -> r0; nz from r0 */
Next battleObject_hasKeyItem(void) {
    R0 = has_key_item_for_object(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_clampPlacementCursorToGrid_8136384 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u32 call_beastsp_getCodeEntry_navicust_clampPlacementCursorToGrid_8136384(u32 index) {
    return beastsp_code_entry_address(index);
}

typedef struct { u32 r0, r1, r2, r3, r5, r8, r9, r10, r11, r12; } call_ai_getGridMargins_result_navicust_clampPlacementCursorToGrid_8136384;
/* register form: generated wrapper: ai_getGridMargins has no typed C interface yet */
static inline call_ai_getGridMargins_result_navicust_clampPlacementCursorToGrid_8136384 call_ai_getGridMargins_navicust_clampPlacementCursorToGrid_8136384(u32 r0) {
    R0 = r0;
    GUEST_CALL(ai_getGridMargins);
    return (call_ai_getGridMargins_result_navicust_clampPlacementCursorToGrid_8136384){ R0, R1, R2, R3, R5, R8, R9, R10, R11, R12 };
}

/* Clamp one cursor coordinate into its allowed range. The low bound is
 * 3 - lowMargin and the high bound is (cellCount - 1) - (3 - highMargin).
 * The low bound is applied first, then the high bound (same order as the original). */
static u32 clamp_cursor_coord(u32 pos, u32 lowMargin, u32 highMargin, u32 cellCount) {
    s32 low = (s32)(3u - lowMargin);
    s32 high = (s32)((cellCount - 1u) - (3u - highMargin));
    s32 value = (s32)pos;
    if (value < low)
        value = low;
    if (value > high)
        value = high;
    return (u32)value;
}

/* Keep the placement cursor (at cursor + 0x28 and cursor + 0x2C) inside the
 * grid for its shape. Returns the final r2 value (3 - m2), which the original
 * leaves behind. */
static u32 clamp_placement_cursor(u32 cursor) {
    /* Look up the grid margins for this placement's code entry. */
    u32 codeIndex = LD16(cursor + 0x3A) + LD16(cursor + 0x38);
    u32 codeEntry = call_beastsp_getCodeEntry_navicust_clampPlacementCursorToGrid_8136384(codeIndex);
    call_ai_getGridMargins_result_navicust_clampPlacementCursorToGrid_8136384 margins =
        call_ai_getGridMargins_navicust_clampPlacementCursorToGrid_8136384(LD16(codeEntry) - 0x90);

    u32 m0 = margins.r0, m1 = margins.r1, m2 = margins.r2, m3 = margins.r3;

    /* A margin pair of (3, 3) pulls that edge in by one cell. */
    if (m0 == 3 && m1 == 3) {
        m0 = m0 - 1;
        m1 = m1 - 1;
    }
    if (m2 == 3 && m3 == 3) {
        m2 = m2 - 1;
        m3 = m3 - 1;
    }

    /* Two-byte shape entry chosen by the byte at cursor + 0x0F:
     * byte 0 = cells on the first axis, byte 1 = cells on the second axis. */
    u32 shape = A_byte_8136404 + (LD8(cursor + 0x0F) << 1);

    /* Second axis (field 0x2C) */
    u32 pos2C = clamp_cursor_coord(LD16(cursor + 0x2C), m2, m3, LD8(shape + 1));
    ST16(cursor + 0x2C, pos2C);

    /* First axis (field 0x28) */
    u32 pos28 = clamp_cursor_coord(LD16(cursor + 0x28), m0, m1, LD8(shape));
    ST16(cursor + 0x28, pos28);

    return 3u - m2;
}

/* navicust_clampPlacementCursorToGrid_8136384: r5 = cursor; r2 = 3 - adjusted margin */
Next navicust_clampPlacementCursorToGrid_8136384(void) {
    R2 = clamp_placement_cursor(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_handlePlacementCancelInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_navicust_handlePlacementCancelInput;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_navicust_handlePlacementCancelInput call_PlaySoundEffect_navicust_handlePlacementCancelInput(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_navicust_handlePlacementCancelInput){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: storeWorkByte_813B920 has no typed C interface yet */
static inline void call_storeWorkByte_813B920_navicust_handlePlacementCancelInput(u32 r0) {
    R0 = r0;
    GUEST_CALL(storeWorkByte_813B920);
}

typedef struct { u32 r5, r6, r7; } call_battle_beastOut_uploadSprites_813660C_result_navicust_handlePlacementCancelInput;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_battle_beastOut_uploadSprites_813660C_result_navicust_handlePlacementCancelInput call_battle_beastOut_uploadSprites_813660C_navicust_handlePlacementCancelInput(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_battle_beastOut_uploadSprites_813660C_result_navicust_handlePlacementCancelInput){ R5, R6, R7 };
}

typedef struct { u32 r2, r5, r6, r7; } call_navicust_drawBoardTilemap_result_navicust_handlePlacementCancelInput;
/* register form: generated wrapper: navicust_drawBoardTilemap has no typed C interface yet */
static inline call_navicust_drawBoardTilemap_result_navicust_handlePlacementCancelInput call_navicust_drawBoardTilemap_navicust_handlePlacementCancelInput(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawBoardTilemap);
    return (call_navicust_drawBoardTilemap_result_navicust_handlePlacementCancelInput){ R2, R5, R6, R7 };
}

/* register form: generated wrapper: navicust_setObjPoseFromTable_81362F8 has no typed C interface yet */
static inline void call_navicust_setObjPoseFromTable_81362F8_navicust_handlePlacementCancelInput(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_setObjPoseFromTable_81362F8);
}

/* Placement-cancel handler for the Navi Customizer board.
 * If the cursor's staged position is confirmed (flag at +0x10 set), copy the
 * staged position back and return to the board. Otherwise leave placement
 * mode, clear the pending flags, and redraw the board. */
static void navicust_placement_cancel(u32 r2, u32 r5) {
    if (LD8(r5 + 0x10) != 0) {
        u16 staged_x = LD16(r5 + 0x3C);
        u16 staged_y = LD16(r5 + 0x3E);

        ST16(r5 + 0x28, staged_x);
        ST16(r5 + 0x2C, staged_y);
        ST8(r5 + 2, 0x18);
        call_PlaySoundEffect_navicust_handlePlacementCancelInput(SOUND_MENU_SELECT, r2);
        return;
    }

    ST8(r5 + 2, 0x0C);
    ST8(r5 + 0x0E, 0);
    ST8(r5 + 0x14, 0);
    call_storeWorkByte_813B920_navicust_handlePlacementCancelInput(0);
    call_battle_beastOut_uploadSprites_813660C_navicust_handlePlacementCancelInput(0);

    /* The board redraw returns the registers the rest of the sequence uses. */
    call_navicust_drawBoardTilemap_result_navicust_handlePlacementCancelInput drawn = call_navicust_drawBoardTilemap_navicust_handlePlacementCancelInput(0);
    call_navicust_setObjPoseFromTable_81362F8_navicust_handlePlacementCancelInput(drawn.r5);
    call_PlaySoundEffect_navicust_handlePlacementCancelInput(SOUND_EXIT_SUBMENU, drawn.r2);
}

/* Thin adapter: r10 is preserved and r0-r3 are clobbered, so only the
 * typed function needs to run here. */
Next navicust_handlePlacementCancelInput(void) {
    navicust_placement_cancel(R2, R5);
    RETURN_TO_CALLER();
}

/* ── navicust_confirmPartPlacement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r5, r8, r9, r10, r11, r12; bool z, n; } call_navicust_checkPartPlacement_result;
/* register form: generated wrapper: navicust_checkPartPlacement has no typed C interface yet */
static inline call_navicust_checkPartPlacement_result call_navicust_checkPartPlacement(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_checkPartPlacement);
    return (call_navicust_checkPartPlacement_result){ R0, R2, R5, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_navicust_installSelectedPart_result;
/* register form: generated wrapper: navicust_installSelectedPart has no typed C interface yet */
static inline call_navicust_installSelectedPart_result call_navicust_installSelectedPart(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(navicust_installSelectedPart);
    return (call_navicust_installSelectedPart_result){ R5, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: storeWorkByte_813B920 has no typed C interface yet */
static inline void call_sub_813B920_navicust_confirmPartPlacement(u32 r0) {
    R0 = r0;
    GUEST_CALL(storeWorkByte_813B920);
}

/* register form: generated wrapper: navicust_setObjPoseFromTable_81362F8 has no typed C interface yet */
static inline void call_sub_81362F8_navicust_confirmPartPlacement(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_setObjPoseFromTable_81362F8);
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_navicust_getCellProgramId_result_navicust_confirmPartPlacement;
/* register form: generated wrapper: navicust_getCellProgramId has no typed C interface yet */
static inline call_navicust_getCellProgramId_result_navicust_confirmPartPlacement call_navicust_getCellProgramId_navicust_confirmPartPlacement(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_getCellProgramId);
    return (call_navicust_getCellProgramId_result_navicust_confirmPartPlacement){ R4, R5, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: battle_trackObjectIdInList has no typed C interface yet */
static inline void call_battle_trackObjectIdInList(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_trackObjectIdInList);
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_813660C_result_navicust_confirmPartPlacement;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_sub_813660C_result_navicust_confirmPartPlacement call_sub_813660C_navicust_confirmPartPlacement(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_sub_813660C_result_navicust_confirmPartPlacement){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_navicust_drawBoardTilemap_result_navicust_confirmPartPlacement;
/* register form: generated wrapper: navicust_drawBoardTilemap has no typed C interface yet */
static inline call_navicust_drawBoardTilemap_result_navicust_confirmPartPlacement call_navicust_drawBoardTilemap_navicust_confirmPartPlacement(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawBoardTilemap);
    return (call_navicust_drawBoardTilemap_result_navicust_confirmPartPlacement){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_navicust_confirmPartPlacement;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_navicust_confirmPartPlacement call_PlaySoundEffect_navicust_confirmPartPlacement(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_navicust_confirmPartPlacement){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Confirm a part-placement selection on the NavICust board.
 *
 * Flow:
 *   1. checkPartPlacement validates the slot; if rejected (Z clear) → "can't jack in" beep.
 *   2. Otherwise store the slot halfword at +0x18, commit via installSelectedPart.
 *   3. Branch on the submenu-state byte at +0x10:
 *        0  → entering a submenu: status=4, clear counters, run init/repaint chain.
 *        ≠0 → leaving back to parent: clear +0x10, repaint, clear counters.
 *   Both accept paths finish with SOUND_MENU_SELECT.
 */
static void do_confirm_part_placement(u32 navicust_state) {
    call_navicust_checkPartPlacement_result check =
        call_navicust_checkPartPlacement(navicust_state);

    if (!check.z) {
        /* Invalid slot – rejection beep only. */
        call_PlaySoundEffect_navicust_confirmPartPlacement(SOUND_CANT_JACK_IN, check.r2);
        return;
    }

    /* Valid slot – store it and commit the selection. */
    ST16(navicust_state + 0x18, check.r0);
    call_navicust_installSelectedPart(check.r0, navicust_state);

    if (LD8(navicust_state + 0x10) == 0) {
        /* Entering submenu: set busy status, clear tick counters, run open chain. */
        ST8(navicust_state + 2, 4);
        ST8(navicust_state + 0xE, 0);
        ST8(navicust_state + 0x14, 0);
        call_sub_813B920_navicust_confirmPartPlacement(0);
        call_sub_81362F8_navicust_confirmPartPlacement(navicust_state);
        call_navicust_getCellProgramId_navicust_confirmPartPlacement(navicust_state);
        call_battle_trackObjectIdInList(navicust_state);
        call_sub_813660C_navicust_confirmPartPlacement(0);
        call_navicust_drawBoardTilemap_result_navicust_confirmPartPlacement draw = call_navicust_drawBoardTilemap_navicust_confirmPartPlacement(0);
        call_PlaySoundEffect_navicust_confirmPartPlacement(SOUND_MENU_SELECT, draw.r2);
    } else {
        /* Leaving back to parent menu: clear state flag, repaint, reset counters. */
        ST8(navicust_state + 0x10, 0);
        call_sub_813660C_navicust_confirmPartPlacement(1);
        call_navicust_drawBoardTilemap_result_navicust_confirmPartPlacement draw = call_navicust_drawBoardTilemap_navicust_confirmPartPlacement(1);
        ST8(navicust_state + 0xE, 0);
        ST8(navicust_state + 0x14, 0);
        call_sub_813B920_navicust_confirmPartPlacement(0);
        call_PlaySoundEffect_navicust_confirmPartPlacement(SOUND_MENU_SELECT, draw.r2);
    }
}

/* navicust_confirmPartPlacement(r5 = state ptr) -> r8 r9 r10 r11 r12 (callee side-effects) */
Next navicust_confirmPartPlacement(void) {
    do_confirm_part_placement(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_checkPartPlacement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u32 call_beastsp_getCodeEntry_navicust_checkPartPlacement(u32 index) {
    return beastsp_code_entry_address(index);
}

typedef struct { u32 r0, r2, r5, r7, r8, r9, r10, r11, r12; } call_navicust_validatePartPlacement_result;
/* register form: generated wrapper: navicust_validatePartPlacement has no typed C interface yet */
static inline call_navicust_validatePartPlacement_result call_navicust_validatePartPlacement(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(navicust_validatePartPlacement);
    return (call_navicust_validatePartPlacement_result){ R0, R2, R5, R7, R8, R9, R10, R11, R12 };
}

/* navicust_checkPartPlacement: 081364BC-081364E8 THUMB, bn6f asm36.s:13500
 *
 * Looks up the code entry for a placed part. If the entry has a nonzero
 * halfword at +2, it validates the placement and returns the shape value
 * (entry[0] - 0x90). Otherwise it returns the entry pointer.
 * The nz flags come from the last test: the entry's +2 halfword on the
 * zero path, the validation result otherwise. */

typedef struct {
    u32 r0;          /* value returned in r0 */
    u32 flag_value;  /* the original's last tst operand, for nz */
} PartPlacementResult;

static PartPlacementResult check_part_placement(u32 piece) {
    PartPlacementResult result;

    /* Code key = piece->field_0x3A + piece->field_0x38 */
    u32 code_key = LD16(piece + 0x3A) + LD16(piece + 0x38);
    u32 entry = call_beastsp_getCodeEntry_navicust_checkPartPlacement(code_key);

    u32 entry_flags = LD16(entry + 2);
    if (entry_flags == 0) {
        /* No validation needed: return the entry pointer, flags from entry_flags (Z set). */
        result.r0 = entry;
        result.flag_value = entry_flags;
        return result;
    }

    /* Shape value is the entry's first halfword minus 0x90. */
    u32 shape = LD16(entry) - 0x90;
    u32 validation = call_navicust_validatePartPlacement(
        shape,
        LD32(piece + 0x44),
        LD16(piece + 0x28),
        LD16(piece + 0x2C)).r0;

    result.r0 = shape;
    result.flag_value = validation;
    return result;
}

/* navicust_checkPartPlacement(r5 = piece) -> r0; nz from the last test */
Next navicust_checkPartPlacement(void) {
    PartPlacementResult result = check_part_placement(R5);
    R0 = result.r0;
    SET_FLAGS_NZ(result.flag_value);
    RETURN_TO_CALLER();
}

/* ── navicust_installSelectedPart ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r5, r7; } call_req_queueAddEntry_result;
/* register form: generated wrapper: req_queueAddEntry has no typed C interface yet */
static inline call_req_queueAddEntry_result call_req_queueAddEntry(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(req_queueAddEntry);
    return (call_req_queueAddEntry_result){ R0, R5, R7 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_ai_stampAreaPattern_result;
/* register form: generated wrapper: ai_stampAreaPattern has no typed C interface yet */
static inline call_ai_stampAreaPattern_result call_ai_stampAreaPattern(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(ai_stampAreaPattern);
    return (call_ai_stampAreaPattern_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r5, r6; } call_submenu_rebuildKeyItemList_result_navicust_installSelectedPart;
/* register form: generated wrapper: submenu_rebuildKeyItemList has no typed C interface yet */
static inline call_submenu_rebuildKeyItemList_result_navicust_installSelectedPart call_submenu_rebuildKeyItemList_navicust_installSelectedPart(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_rebuildKeyItemList);
    return (call_submenu_rebuildKeyItemList_result_navicust_installSelectedPart){ R2, R5, R6 };
}

/* navicust_installSelectedPart: 081364E8-0813652C THUMB, bn6f asm36.s:13529
 * Installs the navi-cust part whose id is in r0 into the placement record in r5.
 * The original pops r4 and r7 on return, so their entry values are handed back.
 * The stamping and menu calls leave r5 and r8-r12 in the guest registers. */

#define NAVICUST_PART_FLAG_BASE 0x2660

/* Entry values of the registers the original restores with its pop. */
typedef struct {
    u32 r4, r7;
} PreservedRegs_navicust_installSelectedPart;

static PreservedRegs_navicust_installSelectedPart install_selected_part(u32 part, u32 record, u32 entryR4, u32 entryR7) {
    PreservedRegs_navicust_installSelectedPart kept = { entryR4, entryR7 };

    /* A part whose event flag is already set is queued as "already owned" (flag = 1). */
    u32 alreadyOwned = 0;
    if (!call_TestEventFlag(NAVICUST_PART_FLAG_BASE + part).z)
        alreadyOwned = 1;

    call_req_queueAddEntry_result queued = call_req_queueAddEntry(
        part,
        LD16(record + 0x28),
        LD16(record + 0x2C),
        LD8(record + 0xE),
        alreadyOwned);
    record = queued.r5;

    call_ai_stampAreaPattern_result stamped = call_ai_stampAreaPattern(
        queued.r0,
        part,
        LD16(record + 0x28),
        LD16(record + 0x2C));
    record = stamped.r5;

    record = call_submenu_rebuildKeyItemList_navicust_installSelectedPart(record).r5;

    /* Mark the record as ready and copy the placement fields into the display slots. */
    ST8(record + 0xC, 0x10);
    ST8(record + 0x2, 8);
    ST16(record + 0x3A, LD16(record + 0x24));
    ST16(record + 0x38, LD16(record + 0x20));

    return kept;
}

Next navicust_installSelectedPart(void) {
    /* register form: the req_queueAddEntry wrapper overwrites r4 with the
     * "already owned" flag, and r7 is clobbered by the callees. The original
     * restores both from its stack, so the entry values are written back here. */
    PreservedRegs_navicust_installSelectedPart kept = install_selected_part(R0, R5, R4, R7);
    R4 = kept.r4;
    R7 = kept.r7;
    RETURN_TO_CALLER();
}

/* ── submenu_navigateThreeChoiceCursor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_submenu_navigateThreeChoiceCursor;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_navigateThreeChoiceCursor call_PlaySoundEffect_submenu_navigateThreeChoiceCursor(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_navigateThreeChoiceCursor){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r3, r5, r6, r7; } call_sub_8046696_result_submenu_navigateThreeChoiceCursor;
/* register form: generated wrapper: sub_8046696 has no typed C interface yet */
static inline call_sub_8046696_result_submenu_navigateThreeChoiceCursor call_sub_8046696_submenu_navigateThreeChoiceCursor(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8046696);
    return (call_sub_8046696_result_submenu_navigateThreeChoiceCursor){ R3, R5, R6, R7 };
}

/* Moves the three-choice submenu cursor from the joypad state.
 *   B:      close the submenu (cursor set to 0xFF)
 *   A:      select (cursor unchanged)
 *   Up/Down: step the cursor. Down past the end wraps to 0, and a step below zero becomes 1.
 * sfx_arg is the r2 passed through to PlaySoundEffect. menu is r5, the cursor's owner. */
static void navigate_three_choice_cursor(u32 sfx_arg, u32 menu) {
    u32 joypad = LD32(A_eToolkit + oToolkit_JoypadPtr);
    u32 keys = LD16(joypad + 2);

    if (keys & 0x0002) {                              /* B: leave the submenu */
        /* Callees may change r5, so keep the r5 they return for the store below. */
        menu = call_PlaySoundEffect_submenu_navigateThreeChoiceCursor(SOUND_EXIT_SUBMENU, sfx_arg).r5;
        menu = call_sub_8046696_submenu_navigateThreeChoiceCursor(0xA).r5;
        ST16(menu + 0x30, 0xFF);
    } else if (keys & 0x0001) {                       /* A: select the current entry */
        menu = call_PlaySoundEffect_submenu_navigateThreeChoiceCursor(SOUND_MENU_SELECT, sfx_arg).r5;
        call_sub_8046696_submenu_navigateThreeChoiceCursor(0xA);
    } else if (keys & 0x00C0) {                       /* Up (bit 6) or Down (bit 7) */
        s32 step = (keys & 0x0040) ? -1 : 1;
        s32 next = (s32)LD16(menu + 0x30) + step;

        if (next < 0)
            next = 1;
        else if (next >= 2)
            next = 0;

        ST16(menu + 0x30, (u32)next);
        call_PlaySoundEffect_submenu_navigateThreeChoiceCursor(SOUND_MENU_CUR_MOVE, sfx_arg);
    }
}

Next submenu_navigateThreeChoiceCursor(void) {
    navigate_three_choice_cursor(R2, R5);
    RETURN_TO_CALLER();
}

/* ── navicust_loadSelectedPartInfo ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battle_checkItemFlagFor_813B9B4_result_navicust_loadSelectedPartInfo;
/* register form: generated wrapper: battle_checkItemFlagFor_813B9B4 has no typed C interface yet */
static inline call_battle_checkItemFlagFor_813B9B4_result_navicust_loadSelectedPartInfo call_battle_checkItemFlagFor_813B9B4_navicust_loadSelectedPartInfo(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkItemFlagFor_813B9B4);
    return (call_battle_checkItemFlagFor_813B9B4_result_navicust_loadSelectedPartInfo){ R0 };
}

typedef struct { u32 r0; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result_navicust_loadSelectedPartInfo;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result_navicust_loadSelectedPartInfo call_toolkit_getUnk2004190EntryPtr_813B9FC_navicust_loadSelectedPartInfo(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result_navicust_loadSelectedPartInfo){ R0 };
}

void reset_text_script_buffers(void);
/* generated wrapper: textScript_resetBuffers calls its typed function reset_text_script_buffers directly (C values, no guest registers) */
static inline void call_textScript_resetBuffers(void) {
    reset_text_script_buffers();
}

/* register form: generated wrapper: storeWorkByte_813B920 has no typed C interface yet */
static inline void call_storeWorkByte_813B920_navicust_loadSelectedPartInfo(u32 r0) {
    R0 = r0;
    GUEST_CALL(storeWorkByte_813B920);
}

void release_matching_slots(u32 id, u32 toolkit);
/* generated wrapper: navicust_clearPartIdFromGrid_813B9C4 calls its typed function release_matching_slots directly (C values, no guest registers) */
static inline void call_navicust_clearPartIdFromGrid_813B9C4(u32 id) {
    release_matching_slots(id, A_eToolkit);
}

void clear_toolkit_slot(u32 toolkit, u32 slot_index);
/* generated wrapper: sub_813BA48 calls its typed function clear_toolkit_slot directly (C values, no guest registers) */
static inline void call_sub_813BA48_navicust_loadSelectedPartInfo(u32 slot_index) {
    clear_toolkit_slot(A_eToolkit, slot_index);
}

typedef struct { u32 r5, r6, r7; } call_battle_beastOut_uploadSprites_813660C_result_navicust_loadSelectedPartInfo;
/* register form: generated wrapper: battle_beastOut_uploadSprites_813660C has no typed C interface yet */
static inline call_battle_beastOut_uploadSprites_813660C_result_navicust_loadSelectedPartInfo call_battle_beastOut_uploadSprites_813660C_navicust_loadSelectedPartInfo(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_beastOut_uploadSprites_813660C);
    return (call_battle_beastOut_uploadSprites_813660C_result_navicust_loadSelectedPartInfo){ R5, R6, R7 };
}

typedef struct { u32 r2, r5, r6, r7; } call_navicust_drawBoardTilemap_result_navicust_loadSelectedPartInfo;
/* register form: generated wrapper: navicust_drawBoardTilemap has no typed C interface yet */
static inline call_navicust_drawBoardTilemap_result_navicust_loadSelectedPartInfo call_navicust_drawBoardTilemap_navicust_loadSelectedPartInfo(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawBoardTilemap);
    return (call_navicust_drawBoardTilemap_result_navicust_loadSelectedPartInfo){ R2, R5, R6, R7 };
}

typedef struct { u32 r5, r6; } call_submenu_rebuildKeyItemList_result_navicust_loadSelectedPartInfo;
/* register form: generated wrapper: submenu_rebuildKeyItemList has no typed C interface yet */
static inline call_submenu_rebuildKeyItemList_result_navicust_loadSelectedPartInfo call_submenu_rebuildKeyItemList_navicust_loadSelectedPartInfo(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_rebuildKeyItemList);
    return (call_submenu_rebuildKeyItemList_result_navicust_loadSelectedPartInfo){ R5, R6 };
}

u32 find_slot_index(u32 id);
/* generated wrapper: sub_8135DF8 calls its typed function find_slot_index directly (C values, no guest registers) */
static inline u32 call_sub_8135DF8_navicust_loadSelectedPartInfo(u32 id) {
    return find_slot_index(id);
}

/* navicust_loadSelectedPartInfo: loads the selected part's record into the Navi Cust
 * screen state, clears its grid cells, and refreshes the screen.
 * Takes the screen state pointer and returns it, possibly moved by the callees. */
static u32 load_selected_part_info(u32 screen) {
    u32 item_id = LD16(screen + 0x28);
    u32 item_variant = LD16(screen + 0x2C);

    /* Grid slot of the selected part: lookup result minus 1. */
    u32 slot = call_battle_checkItemFlagFor_813B9B4_navicust_loadSelectedPartInfo(item_id, item_variant).r0 - 1;
    u32 entry = call_toolkit_getUnk2004190EntryPtr_813B9FC_navicust_loadSelectedPartInfo(slot).r0;

    u32 part_key;
    u32 field3;
    u32 field4;
    u32 field5;
    u32 key_value;

    call_textScript_resetBuffers();

    /* The part's key id is read from its record after the buffers are reset. */
    part_key = LD16(entry);

    /* Copy the part's display fields into the screen state. */
    field3 = LD8(entry + 3);
    ST16(screen + 0x28, field3);
    ST16(screen + 0x3C, field3);

    field4 = LD8(entry + 4);
    ST16(screen + 0x2C, field4);
    ST16(screen + 0x3E, field4);

    ST8(screen + 0x14, LD8(entry + 6));

    /* The byte from entry+5 is also the argument to storeWorkByte. */
    field5 = LD8(entry + 5);
    ST8(screen + 0x0E, field5);
    call_storeWorkByte_813B920_navicust_loadSelectedPartInfo(field5);

    /* Clear the part's cells from the grid, then reset the slot's state. */
    call_navicust_clearPartIdFromGrid_813B9C4(slot);
    call_sub_813BA48_navicust_loadSelectedPartInfo(slot);

    /* Redraw the beast-out sprites, the board tilemap, and the key-item list.
     * Each call hands back the (possibly moved) screen pointer. */
    screen = call_battle_beastOut_uploadSprites_813660C_navicust_loadSelectedPartInfo(1).r5;
    screen = call_navicust_drawBoardTilemap_navicust_loadSelectedPartInfo(1).r5;
    screen = call_submenu_rebuildKeyItemList_navicust_loadSelectedPartInfo(screen).r5;

    /* Store the lookup result for the part's key, then reset the cursor state. */
    key_value = call_sub_8135DF8_navicust_loadSelectedPartInfo(part_key);
    ST16(screen + 0x3A, key_value);
    ST16(screen + 0x38, 0);
    ST8(screen + 0x02, 0x20);
    ST8(screen + 0x10, 1);

    return screen;
}

/* navicust_loadSelectedPartInfo: r5 = screen state; returns the updated r5.
 * The original pushes and pops r4, r6 and r7, so they are restored here. */
Next navicust_loadSelectedPartInfo(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = load_selected_part_info(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_81365F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battle_checkItemFlagFor_813B9B4_result_sub_81365F0;
/* register form: generated wrapper: battle_checkItemFlagFor_813B9B4 has no typed C interface yet */
static inline call_battle_checkItemFlagFor_813B9B4_result_sub_81365F0 call_battle_checkItemFlagFor_813B9B4_sub_81365F0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkItemFlagFor_813B9B4);
    return (call_battle_checkItemFlagFor_813B9B4_result_sub_81365F0){ R0 };
}

typedef struct { u32 r0; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result_sub_81365F0;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result_sub_81365F0 call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_81365F0(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result_sub_81365F0){ R0 };
}

/* Looks up the Unk2004190 entry for the item named by the two halfwords at
 * +0x28 and +0x2C of the object. Neither lookup result is kept: the function
 * always reports 0, so callers see the Z flag set. */
static u32 lookup_item_entry_and_report_none(u32 object) {
    u32 first_key = LD16(object + 0x28);
    u32 second_key = LD16(object + 0x2C);

    /* the item flag check gives a 1-based number; the entry table is 0-based */
    u32 entry_index = call_battle_checkItemFlagFor_813B9B4_sub_81365F0(first_key, second_key).r0 - 1;
    call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_81365F0(entry_index);

    return 0;
}

/* sub_81365F0(r5 = object) -> Z set, N clear */
Next sub_81365F0(void) {
    u32 result = lookup_item_entry_and_report_none(R5);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_uploadSprites_813660C ── */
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

typedef struct { u32 r5, r6, r7; } call_sprite_writeBeastOutOamAttr0_result;
/* register form: generated wrapper: sprite_writeBeastOutOamAttr0 has no typed C interface yet */
static inline call_sprite_writeBeastOutOamAttr0_result call_sprite_writeBeastOutOamAttr0(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_writeBeastOutOamAttr0);
    return (call_sprite_writeBeastOutOamAttr0_result){ R5, R6, R7 };
}

/* Copy 0x100 words of beast sprite data from unk_201CF80 into unk_30019E0,
 * then write the beast OAM attributes. A nonzero select reads the buffer from
 * its start, and zero reads it from 0x100 bytes in. The writer gets 1 or 0
 * to match. Returns the registers the writer leaves (r5, r6, r7). */
static call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select) {
    u32 src = A_unk_201CF80;
    u32 writer_arg;

    if (select != 0) {
        call_CopyWords(src, A_unk_30019E0, 0x100);
        writer_arg = 1;
    } else {
        call_CopyWords(src + 0x100, A_unk_30019E0, 0x100);
        writer_arg = 0;
    }
    return call_sprite_writeBeastOutOamAttr0(writer_arg);
}

/* battle_beastOut_uploadSprites_813660C(r0 = select) -> r5 r6 r7 */
Next battle_beastOut_uploadSprites_813660C(void) {
    call_sprite_writeBeastOutOamAttr0_result w = upload_beast_sprites(R0);
    R5 = w.r5;
    R6 = w.r6;
    R7 = w.r7;
    RETURN_TO_CALLER();
}

/* ── sprite_writeBeastOutOamAttr0 ── */
/* Write six u16 OAM attribute values for a Beast Out sprite.
 * For each entry i (0..5), read the index byte from eBattleState_TrackedObjectTags[i],
 * then fetch the corresponding u16 from the lookup table selected by mode.
 * If i >= 4 and the index byte is 0, a special "empty" entry (u16 element 7 of the
 * table) is used instead. The result is stored into unk_30019E0 at a position
 * given by byte_81366C8[i]. */
static void write_beast_oam_attr0(u32 mode) {
    /* mode selects which table pointer to use from off_81366A0 */
    u32 table_ptr = off_81366A0[mode];

    for (u32 i = 0; i < 6; i++) {
        u8 idx = eBattleState_TrackedObjectTags[i];
        u16 value;

        if (i >= 4 && idx == 0) {
            /* Empty-slot path: u16 element 7 of the table */
            value = LD16(table_ptr + 7 * 2);
        } else {
            /* Normal path: index*2 byte offset into the table */
            value = LD16(table_ptr + idx * 2);
        }

        /* Output slot index from the constant table at byte_81366C8 */
        u8 slot = byte_81366C8[i];
        unk_30019E0[slot] = value;
    }
}

/* sprite_writeBeastOutOamAttr0(r0 = mode) -> r4-r7 preserved */
Next sprite_writeBeastOutOamAttr0(void) {
    write_beast_oam_attr0(R0);
    RETURN_TO_CALLER();
}

/* ── battle_trackObjectIdInList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battleObject_getByIndex_813B780_result_battle_trackObjectIdInList;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result_battle_trackObjectIdInList call_battleObject_getByIndex_813B780_battle_trackObjectIdInList(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result_battle_trackObjectIdInList){ R0 };
}

/* Tag slots in eBattleState_TrackedObjectTags, one byte per tracked object id. */
#define TRACKED_OBJECT_TAG_SLOTS 6

/* Record a battle object's id in the tracked-tag list. Does nothing if the id is
 * already present. Otherwise claims the first empty (zero) slot, or does nothing
 * if the list is full. */
static void track_object_in_list(u32 object) {
    /* The object's list index is a halfword at +0x18 of the object struct. */
    u16 object_index = LD16(object + 0x18);
    u32 battle_object = call_battleObject_getByIndex_813B780_battle_trackObjectIdInList(object_index).r0;
    u8 object_id = LD8(battle_object + 3);

    for (u32 slot = 0; slot < TRACKED_OBJECT_TAG_SLOTS; slot++) {
        u8 tag = eBattleState_TrackedObjectTags[slot];
        if (tag == object_id)
            return;                                   /* already tracked */
        if (tag == 0) {
            eBattleState_TrackedObjectTags[slot] = object_id;  /* claim free slot */
            return;
        }
    }
}

/* battle_trackObjectIdInList(r5 = object) -> no outputs */
Next battle_trackObjectIdInList(void) {
    track_object_in_list(R5);
    RETURN_TO_CALLER();
}

/* ── sub_81366F4 ── */
/* sub_81366F4: push {r4-r7,lr}; sub sp, #4; str r1, [sp]; b loc_8136712.
 *
 * The push and the sub build a 24-byte frame below the caller's SP. With F the
 * new SP: [F+0] = r1 (the argument), [F+4] = r4, [F+8] = r5, [F+12] = r6,
 * [F+16] = r7, [F+20] = lr. The original then branches to loc_8136712 without
 * returning here. loc_8136712 is not in this context, so the branch is
 * approximated by a call through its address, and it is assumed to pop the
 * frame and return to the original caller. That assumption must be checked
 * against loc_8136712 before the port is trusted.
 */

/* Writes the saved-register frame at F (the new SP, after sub sp, #4). */
static void save_frame_regs(u32 frame, u32 arg, u32 r4, u32 r5, u32 r6, u32 r7, u32 lr) {
    ST32(frame, arg);
    ST32(frame + 4, r4);
    ST32(frame + 8, r5);
    ST32(frame + 12, r6);
    ST32(frame + 16, r7);
    ST32(frame + 20, lr);
}

/* register form: loc_8136712 is reached by a branch in the original, so it is
 * called through its code address here. The label has no A_ macro, so the
 * literal address is used. The callee works on the guest registers directly. */
static void branch_to_loc_8136712(void) {
    GUEST_CALL_ADDR(0x08136712);
}

/* Thin adapter. */
Next sub_81366F4(void) {
    /* register form: SP is moved down by the push (20) and the sub (4), as in the
     * original. The 24 bytes are not restored here, since loc_8136712 pops them. */
    SP -= 24;
    save_frame_regs(SP, R1, R4, R5, R6, R7, LR);
    branch_to_loc_8136712();
    RETURN_TO_CALLER();
}

/* ── battle_copyWorkBlockToBattleWork_813676C ── */
/* Size of the work block copied by copy_work_block, in bytes. */
#define WORK_BLOCK_SIZE 8

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 copy_result; bool overflow; } call_CopyBytes_result_sub_813676C;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result_sub_813676C call_CopyBytes_sub_813676C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result_sub_813676C){ R3, OVERFLOW_FLAG() };
}

/* Copy the work block from the save/work buffer at 0x2000090 into the
 * battle work area at 0x2022B70 (probably refreshing a small mirrored block). */
void copy_work_block(void) {
    call_CopyBytes_sub_813676C(A_unk_2000090, A_eBattleState_TrackedObjectTags, WORK_BLOCK_SIZE);
}

/* battle_copyWorkBlockToBattleWork_813676C() -> void */
Next battle_copyWorkBlockToBattleWork_813676C(void) {
    copy_work_block();
    RETURN_TO_CALLER();
}

/* ── battle_copyTrackedTagsToWorkBuffer_813677C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum { TRACKED_TAGS_SIZE = 8 };   /* bytes of battle state tracked object tags */

typedef struct { u32 bytes_left, last_read; bool c, v; } call_CopyBytes_result_sub_813677C;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result_sub_813677C call_CopyBytes_sub_813677C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result_sub_813677C){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Copy the tracked object tags from the battle state (0x2022B70) to the work buffer (0x2000090). */
void copy_state_to_work_buffer(void) {
    call_CopyBytes_sub_813677C(A_eBattleState_TrackedObjectTags, A_unk_2000090, TRACKED_TAGS_SIZE);
}

/* battle_copyTrackedTagsToWorkBuffer_813677C() -> void */
Next battle_copyTrackedTagsToWorkBuffer_813677C(void) {
    copy_state_to_work_buffer();
    RETURN_TO_CALLER();
}

/* ── navicust_boardCursorUp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_navicust_boardCursorUp;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_navicust_boardCursorUp call_PlaySoundEffect_navicust_boardCursorUp(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_navicust_boardCursorUp){ R2, R3, R4, R5, R6, R7, R10 };
}

/* Offsets into the Navicust board state struct (passed in r5). */
#define BOARD_CURSOR_SLOT    0x1E  /* halfword: slot the cursor is on */
#define BOARD_CURSOR_TARGET  0x24  /* halfword: slot the cursor moves to */
#define BOARD_MOVE_AUX       0x20  /* halfword: companion value for the move */
#define BOARD_REFRESH_TIMER  0x0C  /* byte: refresh/state timer */

/* Move the Navicust board cursor up one row (four slots). The destination
 * slot is written to +0x24 (clamped to 0 when the cursor is already on the
 * top row), with a companion value in +0x20: 3 on a normal move, or the old
 * slot minus 1 on the clamped one. The refresh timer at +0xC is set to 12
 * and the menu-select sound plays. r2 reaches the sound call untouched, and
 * r5/r10 end up as PlaySoundEffect leaves them. */
void navicust_board_cursor_up(u32 sound_arg2, u32 board) {
    u32 slot = LD16(board + BOARD_CURSOR_SLOT);

    u32 target;
    u32 aux;
    if (slot >= 4) {
        target = slot - 4;      /* one row up */
        aux = 3;
    } else {
        target = 0;             /* already on the top row */
        aux = slot - 1;
    }

    ST16(board + BOARD_CURSOR_TARGET, target);
    ST16(board + BOARD_MOVE_AUX, aux);
    ST8(board + BOARD_REFRESH_TIMER, 0xC);

    call_PlaySoundEffect_navicust_boardCursorUp(SOUND_MENU_SELECT, sound_arg2);
}

/* inputs: r2 (sound-call context, passed through), r5 (board state), lr */
/* outputs: r5 r10 (left in place by the PlaySoundEffect wrapper) */
Next navicust_boardCursorUp(void) {
    navicust_board_cursor_up(R2, R5);
    RETURN_TO_CALLER();
}

/* ── object_setState30IfAnyUnk2004190EntryActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result_object_setState30IfAnyUnk2004190EntryActive;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result_object_setState30IfAnyUnk2004190EntryActive call_toolkit_getUnk2004190EntryPtr_813B9FC_object_setState30IfAnyUnk2004190EntryActive(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result_object_setState30IfAnyUnk2004190EntryActive){ R0, R2 };
}

u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u32 call_beastsp_getCodeEntry_object_setState30IfAnyUnk2004190EntryActive(u32 index) {
    return beastsp_code_entry_address(index);
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_setState30IfAnyUnk2004190EntryActive;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_setState30IfAnyUnk2004190EntryActive call_PlaySoundEffect_object_setState30IfAnyUnk2004190EntryActive(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_setState30IfAnyUnk2004190EntryActive){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r5; } call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_object_setState30IfAnyUnk2004190EntryActive;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201D280 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_object_setState30IfAnyUnk2004190EntryActive call_chatbox_runScript_803FD9C_on_eTextScript201D280_object_setState30IfAnyUnk2004190EntryActive(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201D280);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201D280_result_object_setState30IfAnyUnk2004190EntryActive){ R2, R5 };
}

/* object_setState30IfAnyUnk2004190EntryActive: 081367C0-08136804 THUMB, bn6f asm36.s:13957
 *
 * Scans the 0x19 entry slots for the first active one. If one is found, the
 * object's state is set to 0x30 (exit submenu), with a few side effects first:
 * a type-4 object takes its display value from the matching code entry, and the
 * exit sound and a chat script are triggered. If no slot is active, nothing
 * changes. */

#define ENTRY_SLOT_COUNT 0x19

/* Finishes the state change for an object whose entry is active.
 * entryR2 is the r2 the slot lookup left behind; it is passed to PlaySoundEffect. */
static void finish_state30(u32 obj, u32 entryR2) {
    /* Type-4 objects copy a derived value from a code entry. */
    if (LD8(obj + 2) == 4) {
        u32 codeEntry = call_beastsp_getCodeEntry_object_setState30IfAnyUnk2004190EntryActive(LD16(obj + 0x24) + LD16(obj + 0x20));
        ST16(obj + 0x1A, LD16(codeEntry) - 0x90);
    }

    /* Remember the old state, then switch to state 0x30. */
    ST8(obj + 0x16, LD8(obj + 2));
    ST8(obj + 2, 0x30);

    /* Play the exit sound, then run chat script 4. The sound call's r4/r5
     * outputs are what the chat call receives. */
    call_PlaySoundEffect_result_object_setState30IfAnyUnk2004190EntryActive sound = call_PlaySoundEffect_object_setState30IfAnyUnk2004190EntryActive(SOUND_EXIT_SUBMENU, entryR2);
    call_chatbox_runScript_803FD9C_on_eTextScript201D280_object_setState30IfAnyUnk2004190EntryActive(4, sound.r4, sound.r5);
}

/* Looks for the first active entry slot and finishes the state change if one is found. */
void set_state30_if_entry_active(u32 obj) {
    for (u32 slot = 0; slot < ENTRY_SLOT_COUNT; slot++) {
        call_toolkit_getUnk2004190EntryPtr_813B9FC_result_object_setState30IfAnyUnk2004190EntryActive entry =
            call_toolkit_getUnk2004190EntryPtr_813B9FC_object_setState30IfAnyUnk2004190EntryActive(slot);

        /* A non-zero halfword at the slot means the entry is active. */
        if (LD16(entry.r0) != 0) {
            finish_state30(obj, entry.r2);
            return;
        }
    }
}

/* Entry point: r5 = object pointer. Sets r5 and r10 as the callees leave them. */
Next object_setState30IfAnyUnk2004190EntryActive(void) {
    set_state30_if_entry_active(R5);
    RETURN_TO_CALLER();
}

/* ── beastsp_feedBoardCodeInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u32 call_beastsp_getCodeEntry_beastsp_feedBoardCodeInput(u32 index) {
    return beastsp_code_entry_address(index);
}

typedef struct { u32 r0, r5, r10; } call_beastsp_checkSecretCode_result;
/* register form: generated wrapper: beastsp_checkSecretCode has no typed C interface yet */
static inline call_beastsp_checkSecretCode_result call_beastsp_checkSecretCode(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(beastsp_checkSecretCode);
    return (call_beastsp_checkSecretCode_result){ R0, R5, R10 };
}

/* Feed-board code input. The mask selects the input bits that feed a board code.
 * The two halfwords at +0x24 and +0x20 index a code-table entry, and the entry's
 * halfword minus 0x90 is checked against the current code state at +0x17. */
#define FEED_INPUT_MASK 0x303

typedef struct {
    u32 r5;   /* battle object pointer, returned after the secret-code check */
    u32 r10;  /* context pointer, passed through unchanged */
} FeedResult;

static FeedResult feed_board_code_input(u32 pressed, u32 battle_obj, u32 context) {
    FeedResult out = { battle_obj, context };

    if ((pressed & FEED_INPUT_MASK) == 0)
        return out;

    u32 table_index = LD16(battle_obj + 0x24) + LD16(battle_obj + 0x20);
    u32 entry_addr = call_beastsp_getCodeEntry_beastsp_feedBoardCodeInput(table_index);
    u32 code_value = LD16(entry_addr) - 0x90;
    u32 current_state = LD8(battle_obj + 0x17);

    call_beastsp_checkSecretCode_result res =
        call_beastsp_checkSecretCode(code_value, current_state);

    /* Store the new state into the object the check returned. */
    ST8(res.r5 + 0x17, res.r0);

    out.r5 = res.r5;
    out.r10 = res.r10;
    return out;
}

Next beastsp_feedBoardCodeInput(void) {
    FeedResult res = feed_board_code_input(R0, R5, R10);
    R5 = res.r5;
    R10 = res.r10;
    RETURN_TO_CALLER();
}

/* ── object_beastOutSetup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_object_beastOutSetup;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_object_beastOutSetup call_battle_spawnEStructRecordsFromTable_80465A0_object_beastOutSetup(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_object_beastOutSetup){ R4, R5, R6, R7 };
}

/* register form: generated wrapper: copy_loadBackgroundChunk has no typed C interface yet */
static inline void call_copy_loadBackgroundChunk_object_beastOutSetup(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(copy_loadBackgroundChunk);
}

/* Sets up the beast-out object: its state fields, the toolkit's sprite,
 * render and background records, and loads the background chunk. */
void setup_beast_out_object(u32 obj, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    /* Object state */
    ST8(obj + 3, 0);
    ST8(obj + 0x12, 8);
    ST16(obj + 0x1C, 10);

    /* Spawn the E-structure records from the fixed table. */
    call_battle_spawnEStructRecordsFromTable_80465A0_object_beastOutSetup(A_byte_8136828);

    /* Sprite palette/attribute bytes */
    S200F3A0 *sprite = G(S200F3A0, toolkit->Unk200f3a0_Ptr);
    sprite->Unk_09 = 0x27;
    sprite->Unk_0a = 0x37;
    sprite->Unk_0b = 0x3F;

    /* Render info: value picked from the table by the object's index byte */
    RenderInfo *render = G(RenderInfo, toolkit->RenderInfoPtr);
    u32 tableIndex = LD8(obj + 0xF) << 2;
    u32 renderValue = LD32(A_byte_81368C8 + tableIndex);
    render->BG2ScrollX = renderValue;
    render->BG3ScrollY = 0;

    /* Background setup */
    S2009740 *background = G(S2009740, toolkit->Unk2009740_Ptr);
    background->Unk_00 = 0x48;
    background->Unk_02 = 0xC;
    background->Unk_03 = 0x10;
    background->Unk_01 = 0x37;

    /* Load background chunk 0 for this object. */
    call_copy_loadBackgroundChunk_object_beastOutSetup(0, obj);
}

/* object_beastOutSetup: inputs r5 (object), r10 (toolkit). No outputs. */
Next object_beastOutSetup(void) {
    setup_beast_out_object(R5, R10);
    RETURN_TO_CALLER();
}

/* ── e_beastSpStepDispatch ── */
/* Calls the handler at the given Thumb code address with r0 = handler and r1 = step,
 * as the original's "mov lr, pc; bx r0" does. The original keeps its return address on
 * the stack (push {lr} / pop {pc}), so the return address is saved here and restored after. */
static void call_step_handler(u32 handler, u32 step) {
    /* register form: an indirect call through a code address; the caller's return
     * address in LR is saved and restored around it, matching the original's push/pop */
    u32 return_lr = LR;
    GUEST_CALL_ADDR(handler);
    LR = return_lr;
}

/* Runs the beast step handler selected by the byte at obj+3. The handler address is
 * read from the dispatch table at A_off_81368E8, indexed by that byte. */
static void dispatch_beast_step(u32 obj) {
    u32 step = LD8(obj + 3);
    u32 handler = off_81368E8[step / sizeof(*off_81368E8)];
    call_step_handler(handler, step);
}

/* e_beastSpStepDispatch: 081368D4-0813691C THUMB, bn6f asm36.s:14091
 * inputs: r2 r4 r5 r6 r7 r9 r10 r11 r12 lr; outputs: r5 r8 r9 r10 r11 r12 */
Next e_beastSpStepDispatch(void) {
    dispatch_beast_step(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastOutStepSlotEvery20Frames_813691C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; bool z, n; } call_battle_checkItemFlagFor_813B9B4_result;
/* register form: generated wrapper: battle_checkItemFlagFor_813B9B4 has no typed C interface yet */
static inline call_battle_checkItemFlagFor_813B9B4_result call_battle_checkItemFlagFor_813B9B4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkItemFlagFor_813B9B4);
    return (call_battle_checkItemFlagFor_813B9B4_result){ R0, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result_battle_beastOutStepSlotEvery20Frames_813691C;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result_battle_beastOutStepSlotEvery20Frames_813691C call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_beastOutStepSlotEvery20Frames_813691C(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result_battle_beastOutStepSlotEvery20Frames_813691C){ R0, R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_8046696_result;
/* register form: generated wrapper: sub_8046696 has no typed C interface yet */
static inline call_sub_8046696_result call_sub_8046696(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8046696);
    return (call_sub_8046696_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_beastOutStepSlotEvery20Frames_813691C;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_beastOutStepSlotEvery20Frames_813691C call_battle_spawnEStructRecordsFromTable_80465A0_battle_beastOutStepSlotEvery20Frames_813691C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_beastOutStepSlotEvery20Frames_813691C){ R4, R5, R6, R7 };
}

typedef struct { u32 r5; } call_copy_loadBackgroundChunk_result;
/* register form: generated wrapper: copy_loadBackgroundChunk has no typed C interface yet */
static inline call_copy_loadBackgroundChunk_result call_copy_loadBackgroundChunk(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(copy_loadBackgroundChunk);
    return (call_copy_loadBackgroundChunk_result){ R5 };
}

typedef struct { u32 r5; } call_battle_beastOutReapplyCrossLevels_result;
/* register form: generated wrapper: battle_beastOutReapplyCrossLevels has no typed C interface yet */
static inline call_battle_beastOutReapplyCrossLevels_result call_battle_beastOutReapplyCrossLevels(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_beastOutReapplyCrossLevels);
    return (call_battle_beastOutReapplyCrossLevels_result){ R5 };
}

#define BEASTOUT_STEP_TIMER   0x12   /* frame counter, one step every 20 frames */
#define BEASTOUT_STEP_PERIOD  0x14
#define BEASTOUT_CELL_X       0x03   /* step cell column, advances by 4 per step */
#define BEASTOUT_CELL_X_STEP  4
#define BEASTOUT_ROW          0x0F   /* row selects a 7-byte lookup row */
#define BEASTOUT_ROW_STRIDE   7
#define BEASTOUT_CHANGED      0x13   /* cleared at the end of every tick */
#define BEASTOUT_HALF_POS     0x1C
#define BEASTOUT_SPAWN_ID     0x0B

/* Advance the step cell and do its per-cell work. Returns the object pointer
 * (r5), as the callees leave it. */
static u32 battle_beastOutAdvanceCell(u32 obj) {
    u32 oldX = LD8(obj + BEASTOUT_CELL_X);
    ST8(obj + BEASTOUT_CELL_X, oldX + BEASTOUT_CELL_X_STEP);
    ST8(obj + BEASTOUT_STEP_TIMER, 0);

    /* Cell table: 7 bytes per row, indexed by cell number (oldX / 4). */
    u32 row = LD8(obj + BEASTOUT_ROW);
    u32 cellFlag = LD8(A_byte_81369A0 + row * BEASTOUT_ROW_STRIDE + (oldX >> 2));
    if (cellFlag != 0)
        return obj;

    /* Cell number after the advance, minus one step, as a 32-bit value. */
    u32 slot = (LD8(obj + BEASTOUT_CELL_X) - BEASTOUT_CELL_X_STEP) >> 2;
    call_battle_checkItemFlagFor_813B9B4_result itemFlag =
        call_battle_checkItemFlagFor_813B9B4(slot, 3);

    u32 entryValue = 0;
    if (!itemFlag.z) {
        u32 entry = call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_beastOutStepSlotEvery20Frames_813691C(itemFlag.r0 - 1).r0;
        entryValue = LD16(entry);
        if (entryValue == 0)
            return obj;
    }
    ST16(obj + BEASTOUT_HALF_POS, entryValue >> 2);

    obj = call_sub_8046696(BEASTOUT_SPAWN_ID).r5;
    obj = call_battle_spawnEStructRecordsFromTable_80465A0_battle_beastOutStepSlotEvery20Frames_813691C(A_byte_8136834).r5;

    /* Load the threshold for this row and compare it with the cell column. */
    u32 threshold = LD8(A_byte_81369B5 + LD8(obj + BEASTOUT_ROW));
    if (LD8(obj + BEASTOUT_CELL_X) >= threshold)
        obj = call_copy_loadBackgroundChunk(1, obj).r5;

    return obj;
}

/* Every 20 frames the beast-out step advances. Every tick ends by
 * clearing the changed flag and reapplying the cross levels. */
static u32 battle_beastOutStepTick(u32 obj) {
    u32 timer = LD8(obj + BEASTOUT_STEP_TIMER) + 1;
    ST8(obj + BEASTOUT_STEP_TIMER, timer);
    if (timer >= BEASTOUT_STEP_PERIOD)
        obj = battle_beastOutAdvanceCell(obj);

    ST8(obj + BEASTOUT_CHANGED, 0);
    return call_battle_beastOutReapplyCrossLevels(1, obj).r5;
}

Next battle_beastOutStepSlotEvery20Frames_813691C(void) {
    R5 = battle_beastOutStepTick(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beginInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 Unk4, ObjectPtr, Unk6, Unk7, Unk8, Unk9, ToolkitPtr, Unk11, Unk12; } call_battle_initState_813BBD4_result;
/* register form: generated wrapper: battle_initState_813BBD4 has no typed C interface yet */
static inline call_battle_initState_813BBD4_result call_battle_initState_813BBD4(void) {
    GUEST_CALL(battle_initState_813BBD4);
    return (call_battle_initState_813BBD4_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 ObjectPtr; } call_battle_beastOutReapplyCrossLevels_result_battle_beginInit;
/* register form: generated wrapper: battle_beastOutReapplyCrossLevels has no typed C interface yet */
static inline call_battle_beastOutReapplyCrossLevels_result_battle_beginInit call_battle_beastOutReapplyCrossLevels_battle_beginInit(u32 level_mode, u32 object_ptr) {
    R0 = level_mode;
    R5 = object_ptr;
    GUEST_CALL(battle_beastOutReapplyCrossLevels);
    return (call_battle_beastOutReapplyCrossLevels_result_battle_beginInit){ R5 };
}

/* Value written to the sub-phase init flag while a battle begins. */
enum { SUB_PHASE_INIT_FLAG_SET = 0x20 };

/* battle_beginInit: 081369B8-081369D0 THUMB, bn6f asm36.s:14198.
 * Sets the sub-phase init flag and clears the alive alliance count,
 * rebuilds the battle state, then reapplies beast-out cross levels in mode 1. */
static void begin_init(BattleState *state) {
    state->SubPhaseInitFlag = SUB_PHASE_INIT_FLAG_SET;
    state->AliveAllianceCount = 0;

    /* The rebuild may change the object pointer, so pass on the one it returns. */
    call_battle_initState_813BBD4_result init = call_battle_initState_813BBD4();
    call_battle_beastOutReapplyCrossLevels_battle_beginInit(1, init.ObjectPtr);
}

Next battle_beginInit(void) {
    begin_init(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── pet_naviHealCutsceneStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_reloadCurNaviStatBoosts_813c3ac_result;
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
    return (call_reloadCurNaviStatBoosts_813c3ac_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_8046696_result_pet_naviHealCutsceneStep;
/* register form: generated wrapper: sub_8046696 has no typed C interface yet */
static inline call_sub_8046696_result_pet_naviHealCutsceneStep call_sub_8046696_pet_naviHealCutsceneStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8046696);
    return (call_sub_8046696_result_pet_naviHealCutsceneStep){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_pet_naviHealCutsceneStep;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_pet_naviHealCutsceneStep call_battle_spawnEStructRecordsFromTable_80465A0_pet_naviHealCutsceneStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_pet_naviHealCutsceneStep){ R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_pet_naviHealCutsceneStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_pet_naviHealCutsceneStep call_PlaySoundEffect_pet_naviHealCutsceneStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_pet_naviHealCutsceneStep){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r5; } call_battle_beastOutReapplyCrossLevels_result_pet_naviHealCutsceneStep;
/* register form: generated wrapper: battle_beastOutReapplyCrossLevels has no typed C interface yet */
static inline call_battle_beastOutReapplyCrossLevels_result_pet_naviHealCutsceneStep call_battle_beastOutReapplyCrossLevels_pet_naviHealCutsceneStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_beastOutReapplyCrossLevels);
    return (call_battle_beastOutReapplyCrossLevels_result_pet_naviHealCutsceneStep){ R5 };
}

/* pet_naviHealCutsceneStep (0x081369D0): advances the cutscene timer byte at state+0x12.
 * When the timer reaches 0x50, it runs the heal finale. Every path ends with
 * battle_beastOutReapplyCrossLevels(2, state). Each callee returns its r5, which is the
 * state pointer as updated by that callee, so later accesses use the returned value. */
static void pet_naviHealCutsceneStep_body(u32 state, u32 input_r4, u32 input_r6,
                                          u32 input_r7, u32 input_r9,
                                          u32 input_r11, u32 input_r12) {
    /* The compare uses the unwrapped sum, so 0xFF + 1 = 0x100 still triggers the finale. */
    u32 timer = LD8(state + 0x12) + 1;
    ST8(state + 0x12, timer);

    if (timer >= 0x50) {
        call_battle_spawnEStructRecordsFromTable_80465A0_result_pet_naviHealCutsceneStep spawn;

        /* Reload Navi stat boosts, then set the state field at +0x1C to 0xB. */
        state = call_reloadCurNaviStatBoosts_813c3ac(input_r4, state, input_r6, input_r7,
                                                     input_r9, input_r11, input_r12).r5;
        ST16(state + 0x1C, 0xB);

        call_sub_8046696_pet_naviHealCutsceneStep(0xB);

        /* Spawn the E-struct records for the heal effect. PlaySoundEffect takes r2 from
         * this call's result, since the original leaves r2 set by it. */
        spawn = call_battle_spawnEStructRecordsFromTable_80465A0_pet_naviHealCutsceneStep(A_byte_813683C);
        state = spawn.r5;

        /* Set the phase byte at +3 to 0x30 and clear the byte at +0x15. */
        ST8(state + 0x03, 0x30);
        ST8(state + 0x15, 0);

        state = call_PlaySoundEffect_pet_naviHealCutsceneStep(SOUND_UNK_74, spawn.r2).r5;
    }

    call_battle_beastOutReapplyCrossLevels_pet_naviHealCutsceneStep(2, state);
}

/* Thin adapter: reads the guest registers the body needs and returns to the caller. */
Next pet_naviHealCutsceneStep(void) {
    pet_naviHealCutsceneStep_body(R5, R4, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTimerTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_sub_8136B74_result;
/* register form: generated wrapper: sub_8136B74 has no typed C interface yet */
static inline call_sub_8136B74_result call_sub_8136B74(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8136B74);
    return (call_sub_8136B74_result){ R5 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_sub_8046696_result_battle_beastOutTimerTick;
/* register form: generated wrapper: sub_8046696 has no typed C interface yet */
static inline call_sub_8046696_result_battle_beastOutTimerTick call_sub_8046696_battle_beastOutTimerTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8046696);
    return (call_sub_8046696_result_battle_beastOutTimerTick){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_renderTextBoxToBg3_result;
/* register form: generated wrapper: renderTextBoxToBg3 has no typed C interface yet */
static inline call_renderTextBoxToBg3_result call_renderTextBoxToBg3(u32 r0) {
    R0 = r0;
    GUEST_CALL(renderTextBoxToBg3);
    return (call_renderTextBoxToBg3_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_battle_beastOutReapplyCrossLevels_result_battle_beastOutTimerTick;
/* register form: generated wrapper: battle_beastOutReapplyCrossLevels has no typed C interface yet */
static inline call_battle_beastOutReapplyCrossLevels_result_battle_beastOutTimerTick call_battle_beastOutReapplyCrossLevels_battle_beastOutTimerTick(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_beastOutReapplyCrossLevels);
    return (call_battle_beastOutReapplyCrossLevels_result_battle_beastOutTimerTick){ R5 };
}

/* Beast-out timer tick. Each frame the timer byte at beast+0x12 counts down, and the
 * overlay byte at +2 shows the remaining time as timer / 4. When the timer runs out,
 * the closing sequence runs; otherwise the cross-level reapply step runs. */

/* Zero the four bytes of the beast-out overlay block. */
static void clear_beast_out_overlay(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S2009740 *overlay = G(S2009740, toolkit->Unk2009740_Ptr);
    overlay->Unk_00 = 0;
    overlay->Unk_02 = 0;
    overlay->Unk_03 = 0;
    overlay->Unk_01 = 0;
}

/* Clear the two 16-bit render offsets in the render info block. */
static void clear_render_offsets(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    RenderInfo *renderInfo = G(RenderInfo, toolkit->RenderInfoPtr);
    renderInfo->BG2ScrollX = 0;
    renderInfo->BG3ScrollY = 0;
}

/* Set the three fade bytes used for the beast-out effect. */
static void set_beast_out_fade_bytes(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S200F3A0 *fade = G(S200F3A0, toolkit->Unk200f3a0_Ptr);
    fade->Unk_09 = 0x2F;
    fade->Unk_0a = 0x3F;
    fade->Unk_0b = 0x3F;
}

/* Timer expired: play the closing sequence and reset the beast-out display.
 * Returns the beast object pointer as the last closing call left it. */
static u32 finish_beast_out(u32 beast, u32 toolkit) {
    ST8(beast + 3, 0x28);
    ST8(beast + 0x12, 0);
    clear_beast_out_overlay(toolkit);
    clear_render_offsets(toolkit);
    set_beast_out_fade_bytes(toolkit);
    beast = call_sub_8136B74(beast).r5;
    beast = call_sub_8046696_battle_beastOutTimerTick(10).r5;
    beast = call_sub_8046696_battle_beastOutTimerTick(11).r5;
    beast = call_renderTextBoxToBg3(11).r5;
    return beast;
}

/* Count the beast-out timer down by one frame and return the beast object pointer. */
static u32 beast_out_timer_tick(u32 beast, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S2009740 *overlay = G(S2009740, toolkit->Unk2009740_Ptr);
    u8 timer = LD8(beast + 0x12);
    overlay->Unk_02 = timer >> 2;
    if (timer != 0) {
        ST8(beast + 0x12, timer - 1);
        beast = call_battle_beastOutReapplyCrossLevels_battle_beastOutTimerTick(3, beast).r5;
    } else {
        beast = finish_beast_out(beast, toolkit_addr);
    }
    ST8(beast + 0x13, 0);
    return beast;
}

/* battle_beastOutTimerTick: r5 = beast object, r10 = toolkit. Returns r5. */
Next battle_beastOutTimerTick(void) {
    R5 = beast_out_timer_tick(R5, R10);
    RETURN_TO_CALLER();
}

/* ── navicust_stateWaitFramesThenAdvance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5; } call_chatbox_runScript_803FD9C_on_eTextScript201D280_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201D280 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201D280_result call_chatbox_runScript_803FD9C_on_eTextScript201D280(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201D280);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201D280_result){ R2, R5 };
}

typedef struct { u32 r2, r5, r6, r7; } call_navicust_drawBoardTilemap_result_navicust_stateWaitFramesThenAdvance;
/* register form: generated wrapper: navicust_drawBoardTilemap has no typed C interface yet */
static inline call_navicust_drawBoardTilemap_result_navicust_stateWaitFramesThenAdvance call_navicust_drawBoardTilemap_navicust_stateWaitFramesThenAdvance(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawBoardTilemap);
    return (call_navicust_drawBoardTilemap_result_navicust_stateWaitFramesThenAdvance){ R2, R5, R6, R7 };
}

/* navicust state at +0x00 = phase, +0x03 = next phase, +0x12 = frame counter, +0x13 = per-frame flag */
#define NAVICUST_WAIT_FRAMES      0x20
#define NAVICUST_PHASE_SKIP_TEXT  0x28
#define NAVICUST_PHASE_REDRAW     0x2C

/* Counts one frame. After NAVICUST_WAIT_FRAMES frames, runs the chatbox script
 * (unless already in NAVICUST_PHASE_SKIP_TEXT), switches to the redraw phase,
 * redraws the board tilemap, and restarts the counter. Always clears the per-frame flag.
 * Returns the (possibly updated) state pointer; script_arg is passed through to the script call. */
static u32 navicust_waitFramesThenAdvance(u32 state, u32 script_arg) {
    u32 frames = LD8(state + 0x12) + 1;
    ST8(state + 0x12, frames);

    if (frames >= NAVICUST_WAIT_FRAMES) {
        if (LD8(state) != NAVICUST_PHASE_SKIP_TEXT)
            state = call_chatbox_runScript_803FD9C_on_eTextScript201D280(1, script_arg, state).r5;

        ST8(state + 0x03, NAVICUST_PHASE_REDRAW);
        state = call_navicust_drawBoardTilemap_navicust_stateWaitFramesThenAdvance(0).r5;
        ST8(state + 0x12, 0);
    }

    ST8(state + 0x13, 0);
    return state;
}

/* navicust_stateWaitFramesThenAdvance: 08136A74-08136AA0 THUMB
 *   inputs: r4 r5   outputs: r5   preserved: r4 r6 r7 r10 */
Next navicust_stateWaitFramesThenAdvance(void) {
    R5 = navicust_waitFramesThenAdvance(R5, R4);
    RETURN_TO_CALLER();
}

/* ── e_waitChatboxThenFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_e_waitChatboxThenFadeOut;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_e_waitChatboxThenFadeOut call_chatbox_mask_eFlags2009F38_e_waitChatboxThenFadeOut(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_e_waitChatboxThenFadeOut){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void copy_toolkit_buffers(u32 toolkit);
/* generated wrapper: sub_813BAA8 calls its typed function copy_toolkit_buffers directly (C values, no guest registers) */
static inline void call_sub_813BAA8_e_waitChatboxThenFadeOut(void) {
    copy_toolkit_buffers(A_eToolkit);
}

typedef struct { u32 r1; bool z, n; } call_chatbox_GetState_8045F4C_result_e_waitChatboxThenFadeOut;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_e_waitChatboxThenFadeOut call_chatbox_GetState_8045F4C_e_waitChatboxThenFadeOut(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_e_waitChatboxThenFadeOut){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r5; bool z, n; } call_chatbox_8040818_result_e_waitChatboxThenFadeOut;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_e_waitChatboxThenFadeOut call_chatbox_8040818_e_waitChatboxThenFadeOut(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_e_waitChatboxThenFadeOut){ R0, R1, R2, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_8136BDC_result;
/* register form: generated wrapper: sub_8136BDC has no typed C interface yet */
static inline call_sub_8136BDC_result call_sub_8136BDC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8136BDC);
    return (call_sub_8136BDC_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_e_waitChatboxThenFadeOut;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_e_waitChatboxThenFadeOut call_SetScreenFade_e_waitChatboxThenFadeOut(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_e_waitChatboxThenFadeOut){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox fade-out steps (bn6f): state byte at [r5], flag masks passed to chatbox_mask_eFlags2009F38. */
#define CHATBOX_STATE_DONE   0x28   /* state byte value meaning the chatbox has finished */
#define CHATBOX_FLAG_HOLD    0x80   /* flag that holds the fade while set */
#define CHATBOX_FLAG_BUSY    0x20   /* second flag that holds the fade while set */
#define FADE_STYLE           0xC    /* SetScreenFade mode used for the chatbox fade */
#define FADE_STEPS           0x10   /* SetScreenFade duration */

/* Set the chatbox to its closing state, then start the screen fade. */
static void begin_fade_out(u32 state) {
    ST8(state + 1, 8);
    ST8(state + 2, 0);
    ST8(state + 3, 0);
    call_SetScreenFade_e_waitChatboxThenFadeOut(FADE_STYLE, FADE_STEPS);
    call_chatbox_8040818_e_waitChatboxThenFadeOut();
}

/* Wait until the chatbox is free to close, then fade out.
 * Returns early (leaving the chatbox alone) while either flag is held
 * or the chatbox is still busy. */
static void wait_chatbox_then_fade_out(u32 state) {
    if (LD8(state) != CHATBOX_STATE_DONE) {
        /* Z set means the flag test came back zero: keep waiting. */
        if (call_chatbox_mask_eFlags2009F38_e_waitChatboxThenFadeOut(CHATBOX_FLAG_HOLD).z)
            return;
        if (call_chatbox_mask_eFlags2009F38_e_waitChatboxThenFadeOut(CHATBOX_FLAG_BUSY).z)
            return;

        call_sub_813BAA8_e_waitChatboxThenFadeOut();

        /* Z clear means the chatbox is still open: finish its update and stop. */
        if (!call_chatbox_GetState_8045F4C_e_waitChatboxThenFadeOut().z) {
            call_chatbox_8040818_result_e_waitChatboxThenFadeOut chatbox = call_chatbox_8040818_e_waitChatboxThenFadeOut();
            call_sub_8136BDC(chatbox.r5);
            return;
        }
    }
    begin_fade_out(state);
}

/* Thin adapter: r5 holds the chatbox state pointer on entry. */
Next e_waitChatboxThenFadeOut(void) {
    wait_chatbox_then_fade_out(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8136AE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_camera_subScrollOffset_result;
/* register form: generated wrapper: camera_subScrollOffset has no typed C interface yet */
static inline call_camera_subScrollOffset_result call_camera_subScrollOffset(u32 r0) {
    R0 = r0;
    GUEST_CALL(camera_subScrollOffset);
    return (call_camera_subScrollOffset_result){ R5 };
}

typedef struct { u32 r5; } call_sub_8136BE8_result;
/* register form: generated wrapper: battleObject_requeueOamEntry_8136BE8 has no typed C interface yet */
static inline call_sub_8136BE8_result call_sub_8136BE8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_requeueOamEntry_8136BE8);
    return (call_sub_8136BE8_result){ R5 };
}

/* Per-frame camera update for the battle screen. If either low button bit (mask 3)
 * is held in the low-sensitivity state, set two camera fields to fixed values.
 * Always clear the byte at +0x13, then refresh the camera and return its r5 result. */
static u32 camera_update_for_input(u32 toolkit_addr, u32 camera) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    Joypad *joypad = toolkit->JoypadPtr;
    u16 held = joypad->LowSensitivityHeld;

    if ((held & 3) != 0) {
        ST8(camera + 3, 0x24);
        ST8(camera + 0x12, 0x30);
    }
    ST8(camera + 0x13, 0);

    camera = call_camera_subScrollOffset(1).r5;
    return call_sub_8136BE8(camera).r5;
}

/* sub_8136AE8(r5 = camera, r10 = toolkit) -> r5 */
Next sub_8136AE8(void) {
    R5 = camera_update_for_input(R10, R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastOutReapplyCrossLevels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_battle_beastOutApplyCrossChanges_813C06C_result;
/* register form: generated wrapper: battle_beastOutApplyCrossChanges_813C06C has no typed C interface yet */
static inline call_battle_beastOutApplyCrossChanges_813C06C_result call_battle_beastOutApplyCrossChanges_813C06C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_beastOutApplyCrossChanges_813C06C);
    return (call_battle_beastOutApplyCrossChanges_813C06C_result){ R4, R6, R7 };
}

static void reapply_cross_levels(u32 decrement, u32 beastOutState) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG2ScrollX = (u32)renderInfo->BG2ScrollX - decrement;

    /* Alternate the cross effect every eight frames. */
    u32 frame = LD16(eToolkit.CurFramePtr);
    u32 phase = (frame >> 3) & 1;
    u32 levelCount = LD8(beastOutState + 3) >> 2;
    if (levelCount > 7)
        levelCount = 7;

    /* Always apply the first level, even when the count is zero. */
    u32 level = 0;
    do {
        call_battle_beastOutApplyCrossChanges_813C06C(level, 3, phase);
        ++level;
    } while (level < levelCount);
}

Next battle_beastOutReapplyCrossLevels(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    reapply_cross_levels(R0, R5);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── camera_subScrollOffset ── */
/* camera_subScrollOffset helper: subtract an offset from the 16-bit value at
 * render-info +0x18 (the original's ldrh/sub/strh sequence). */
static void camera_subtract_scroll_offset(u32 toolkit_addr, u16 offset) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    RenderInfo *render_info = G(RenderInfo, toolkit->RenderInfoPtr);
    u16 scroll = render_info->BG2ScrollX;
    render_info->BG2ScrollX = scroll - offset;
}

/* camera_subScrollOffset(r0 = offset, r10 = toolkit) -> nothing.
 * r4-r7 and lr are preserved, so the adapter returns to the caller unchanged. */
Next camera_subScrollOffset(void) {
    camera_subtract_scroll_offset(R10, (u16)R0);
    RETURN_TO_CALLER();
}

/* ── copy_loadBackgroundChunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_copy_loadBackgroundChunk(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* Copy one 32x32 background chunk's tile ids into the tile buffer.
 * chunk_index selects the tile-id table entry (word table, index << 2).
 * chunk points at the chunk descriptor; its byte at +0xF indexes a
 * byte table that gives the destination tile block.
 * Returns chunk unchanged (the original restores r5 from the stack). */
static u32 load_background_chunk(u32 chunk_index, u32 chunk) {
    u32 table_offset = chunk_index << 2;
    u32 block_index = LD8(chunk + 0xF);
    u32 tile_block = dword_8136B9C[block_index];
    u32 tile_ids = off_8136B90[table_offset / sizeof(*off_8136B90)];

    /* Copy a 0x20 x 3 tile region starting at column 0 of the block. */
    call_CopyBackgroundTiles_copy_loadBackgroundChunk(0, tile_block, 3, tile_ids, 0x20, 3);
    return chunk;
}

/* copy_loadBackgroundChunk(r0 = chunk index, r5 = chunk) -> r5 */
Next copy_loadBackgroundChunk(void) {
    /* register form: the CopyBackgroundTiles wrapper overwrites r4 with its
     * argument (0x20), but the original pops r4 back from the stack, so the
     * adapter restores the entry value after the call. */
    u32 entry_r4 = R4;
    R5 = load_background_chunk(R0, R5);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── sub_8136B74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_call_sub_3005EBA_result_sub_8136B74;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_8136B74 call_call_sub_3005EBA_sub_8136B74(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_8136B74){ R2 };
}

/* Look up a byte in the table at dword_8136B9C, indexed by the object's byte at +0xF,
 * then call sub_3005EBA with fixed arguments. The original ignores the callee's result. */
static void call_table_handler(u32 object) {
    u32 index = LD8(object + 0xF);
    u32 table_value = LD8(A_dword_8136B9C + index);
    call_call_sub_3005EBA_sub_8136B74(0, table_value, 3, 0, 0x20, 3);
}

/* sub_8136B74(r5 = object) -> r5 is left as the callee leaves it.
 * The original's pop restores r4-r7 to their entry values, so the adapter
 * saves r4 and r5 before the call and restores them afterwards. */
Next sub_8136B74(void) {
    u32 object = R5;
    u32 saved_r4 = R4;
    call_table_handler(object);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── renderTextBoxToBg3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result;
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
    return (call_renderTextGfx_8045F8C_result){ R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_CopyBackgroundTiles_result_renderTextBoxToBg3;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_renderTextBoxToBg3 call_CopyBackgroundTiles_renderTextBoxToBg3(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_renderTextBoxToBg3){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* renderTextBoxToBg3 (0x08136BA0): draws the text box into BG3.
 * Renders the text graphics from the source in r0, then copies a 10x6 tile block into the
 * 32x32 BG3 block 3. The caller's r10 passes through both callees via their wrappers. */
static void render_text_box_to_bg3(u32 text_source) {
    /* Render text into VRAM 0x600B800: 10 rows, 3 columns, with the palette table. */
    call_renderTextGfx_8045F8C(A_eTextScript201D280, text_source, A_byte_201B200, 0x600B800,
                               10, 3, A_textFontGlyphTiles_86A5D60, 0);

    /* Copy the 10x6 tile block at (0x12, 0xD) from byte_813565C into 32x32 block 3. */
    call_CopyBackgroundTiles_renderTextBoxToBg3(0x12, 0xD, 3, A_byte_813565C, 10, 6);
}

/* renderTextBoxToBg3(r0 = text source, r4-r7 = caller's values) -> r4-r7 as on entry,
 * r5 returned as on entry (the original pops r4-r7 from the stack on exit). */
Next renderTextBoxToBg3(void) {
    /* register form: the call wrappers overwrite r4-r7 with their own arguments, and the
     * original restores the caller's r4-r7 from the stack on exit. The typed function cannot
     * hand those values back through a return, so the adapter holds the entry values and
     * writes them back. */
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    u32 entry_r6 = R6;
    u32 entry_r7 = R7;

    render_text_box_to_bg3(R0);

    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8136BDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_navicust_getCellProgramId_result_sub_8136BDC;
/* register form: generated wrapper: navicust_getCellProgramId has no typed C interface yet */
static inline call_navicust_getCellProgramId_result_sub_8136BDC call_navicust_getCellProgramId_sub_8136BDC(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_getCellProgramId);
    return (call_navicust_getCellProgramId_result_sub_8136BDC){ R4, R5, R8, R9, R10, R11, R12 };
}

/* Mark the navicust cell at cell_ptr with state 4 (byte at +2), then look up its program ID.
 * The lookup's results are left in the registers by the wrapper call. */
static void mark_cell_and_get_program_id(u32 cell_ptr) {
    ST8(cell_ptr + 2, 4);
    call_navicust_getCellProgramId_sub_8136BDC(cell_ptr);
}

/* sub_8136BDC(r5 = cell pointer) -> r5 r8-r12 (left by navicust_getCellProgramId) */
Next sub_8136BDC(void) {
    mark_cell_and_get_program_id(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_requeueOamEntry_8136BE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r5, r6, r7; bool c, v; } call_battleObject_queueOamFromTableRow_811FAF4_result_sub_8136BE8;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_sub_8136BE8 call_battleObject_queueOamFromTableRow_811FAF4_sub_8136BE8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_sub_8136BE8){ R0, R1, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Re-queues one battle object's OAM entry from the shared table. Object kind 0x28 is
 * skipped while the shared OAM budget byte is at or above 0x84. The OAM slot returned
 * by the queue call is stored back into the object at +0x15. Returns the object pointer
 * unchanged (the original never modifies r5). */
static u32 requeue_battle_object_oam(u32 object) {
    u32 kind = LD8(object);
    if (kind == 0x28 && (u32)byte_2009390 >= 0x84)
        return object;

    {
        /* attr0/attr1 word = 0x00D80090, attr2 = 0x00010102, flags = 0x40000000 */
        u32 attr01 = (0xD8u << 16) | 0x90u;
        u32 attr2 = 0x10102u;
        u32 layer = LD8(object + 0x15);
        u32 table = A_byte_8136844;
        u32 flags = 0x40000000u;

        ST8(object + 0x15,
            call_battleObject_queueOamFromTableRow_811FAF4_sub_8136BE8(attr01, attr2, layer, table, flags).r0);
    }
    return object;
}

/* battleObject_requeueOamEntry_8136BE8(r5 = battle object) -> r5 (unchanged) */
Next battleObject_requeueOamEntry_8136BE8(void) {
    R5 = requeue_battle_object_oam(R5);
    RETURN_TO_CALLER();
}

/* ── battle_refreshPETNaviStats_8136C24 ── */
/* Register-form helpers for the PET Navi stats API (no typed C interface yet). */

/* register form: calls GetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static u32 get_pet_navi_byte(u32 navi, u32 stat) {
    R0 = navi;
    R1 = stat;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return R0;
}

/* register form: calls GetCurPETNaviStatsHword outside this file, which has no typed C interface yet */
static u32 get_pet_navi_hword(u32 navi, u32 stat) {
    R0 = navi;
    R1 = stat;
    GUEST_CALL(GetCurPETNaviStatsHword);
    return R0;
}

/* register form: calls SetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static void set_pet_navi_byte(u32 navi, u32 stat, u32 value) {
    R0 = navi;
    R1 = stat;
    R2 = value;
    GUEST_CALL(SetCurPETNaviStatsByte);
}

/* register form: calls SetCurPETNaviStatsHword outside this file, which has no typed C interface yet */
static void set_pet_navi_hword(u32 navi, u32 stat, u32 value) {
    R0 = navi;
    R1 = stat;
    R2 = value;
    GUEST_CALL(SetCurPETNaviStatsHword);
}

/* register form: calls GetNaviStatsIndexGivenCurPETNavi outside this file, which has no typed C interface yet */
static u32 get_pet_navi_stats_index(u32 navi) {
    R0 = navi;
    GUEST_CALL(GetNaviStatsIndexGivenCurPETNavi);
    return R0;
}

/* register form: calls init_8013B4E outside this file, which has no typed C interface yet */
static void init_pet_navi_stats(u32 stats_index, u32 flag) {
    R0 = stats_index;
    R1 = flag;
    GUEST_CALL(init_8013B4E);
}

/*
 * Save the current PET Navi's stat block, run the stats-init routine,
 * then restore every stat so the navi keeps its battle values.
 *
 * Stat layout snapshotted (17 fields, one slot unused):
 *   byte:  0x0E, 0x21, 0x22, 0x2C, 0x2D, 0x2E, 0x2F, 0x30,
 *          0x09, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B
 *   hword: 0x3E, oNaviStats_CurHP (restored to 0x40)
 */
static void save_restore_pet_navi_stats(void) {
    u32 snap[17];  /* slot [8] of the original stack is never used; packed here */
    u32 i = 0;

    /* Snapshot all PET Navi (index 0) stats into the local buffer. */
    snap[i++] = get_pet_navi_byte(0, 0x0E);
    snap[i++] = get_pet_navi_byte(0, 0x21);
    snap[i++] = get_pet_navi_byte(0, 0x22);
    snap[i++] = get_pet_navi_hword(0, 0x3E);
    snap[i++] = get_pet_navi_byte(0, 0x2C);
    snap[i++] = get_pet_navi_byte(0, 0x2D);
    snap[i++] = get_pet_navi_byte(0, 0x2E);
    snap[i++] = get_pet_navi_byte(0, 0x2F);
    snap[i++] = get_pet_navi_byte(0, 0x30);
    snap[i++] = get_pet_navi_byte(0, 0x09);
    snap[i++] = get_pet_navi_hword(0, oNaviStats_CurHP);
    snap[i++] = get_pet_navi_byte(0, 0x56);
    snap[i++] = get_pet_navi_byte(0, 0x57);
    snap[i++] = get_pet_navi_byte(0, 0x58);
    snap[i++] = get_pet_navi_byte(0, 0x59);
    snap[i++] = get_pet_navi_byte(0, 0x5A);
    snap[i++] = get_pet_navi_byte(0, 0x5B);

    /* Run the per-navi stats initialization (e.g. apply equipment/Cross-Flavor). */
    u32 stats_index = get_pet_navi_stats_index(0);
    init_pet_navi_stats(stats_index, 0);

    /* Restore the saved stat block so the navi's battle values survive init. */
    i = 0;
    set_pet_navi_byte(0, 0x0E, snap[i++]);
    set_pet_navi_byte(0, 0x21, snap[i++]);
    set_pet_navi_byte(0, 0x22, snap[i++]);
    set_pet_navi_hword(0, 0x3E, snap[i++]);
    set_pet_navi_byte(0, 0x2C, snap[i++]);
    set_pet_navi_byte(0, 0x2D, snap[i++]);
    set_pet_navi_byte(0, 0x2E, snap[i++]);
    set_pet_navi_byte(0, 0x2F, snap[i++]);
    set_pet_navi_byte(0, 0x30, snap[i++]);
    set_pet_navi_byte(0, 0x09, snap[i++]);
    set_pet_navi_hword(0, 0x40, snap[i++]);  /* CurHP restored at stat 0x40 */
    set_pet_navi_byte(0, 0x56, snap[i++]);
    set_pet_navi_byte(0, 0x57, snap[i++]);
    set_pet_navi_byte(0, 0x58, snap[i++]);
    set_pet_navi_byte(0, 0x59, snap[i++]);
    set_pet_navi_byte(0, 0x5A, snap[i++]);
    set_pet_navi_byte(0, 0x5B, snap[i++]);
    /* The last SetCurPETNaviStatsByte leaves r1, r2, c, v for the caller. */
}

/* battle_refreshPETNaviStats_8136C24() — no meaningful inputs used; outputs (r1,r2,c,v) left by last callee GUEST_CALL. */
Next battle_refreshPETNaviStats_8136C24(void) {
    save_restore_pet_navi_stats();
    RETURN_TO_CALLER();
}

/* ── pet_returnToPetMenu ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SetEventFlagFromImmediate_result_pet_returnToPetMenu;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_pet_returnToPetMenu call_SetEventFlagFromImmediate_pet_returnToPetMenu(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_pet_returnToPetMenu){ R3 };
}

typedef struct { u32 r1, r2; } call_ZeroFillByByte_result;
/* register form: generated wrapper: ZeroFillByByte has no typed C interface yet */
static inline call_ZeroFillByByte_result call_ZeroFillByByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByByte);
    return (call_ZeroFillByByte_result){ R1, R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result_pet_returnToPetMenu;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_pet_returnToPetMenu call_decompAndCopyData_pet_returnToPetMenu(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_pet_returnToPetMenu){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5; } call_pet_prepareMenuOnReturn_811F6C0_result_pet_returnToPetMenu;
/* register form: generated wrapper: pet_prepareMenuOnReturn_811F6C0 has no typed C interface yet */
static inline call_pet_prepareMenuOnReturn_811F6C0_result_pet_returnToPetMenu call_pet_prepareMenuOnReturn_811F6C0_pet_returnToPetMenu(void) {
    GUEST_CALL(pet_prepareMenuOnReturn_811F6C0);
    return (call_pet_prepareMenuOnReturn_811F6C0_result_pet_returnToPetMenu){ R4, R5 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; } call_mainState_resetGameAndGoto28_8005524_result;
/* register form: generated wrapper: mainState_resetGameAndGoto28_8005524 has no typed C interface yet */
static inline call_mainState_resetGameAndGoto28_8005524_result call_mainState_resetGameAndGoto28_8005524(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(mainState_resetGameAndGoto28_8005524);
    return (call_mainState_resetGameAndGoto28_8005524_result){ R1, R2, R3, R8, R9, R10, R11, R12 };
}

/* Re-arm the two return event flags, clear the 16-byte scratch block, rebuild the
 * pet menu, then reset into state 0x28. The callees' arguments come from their
 * own results, as in the original. Returns with r9-r12 as the final callee left them. */
static void pet_return_to_menu(u32 r9, u32 r10, u32 r11, u32 r12) {
    call_SetEventFlagFromImmediate_pet_returnToPetMenu(0, EVENT_F4);
    call_SetEventFlagFromImmediate_pet_returnToPetMenu(0, EVENT_F2);

    call_ZeroFillByByte(A_byte_2009390, 0x10);

    call_decompAndCopyData_result_pet_returnToPetMenu decomp = call_decompAndCopyData_pet_returnToPetMenu(A_off_8136EC8);
    call_pet_prepareMenuOnReturn_811F6C0_result_pet_returnToPetMenu menu = call_pet_prepareMenuOnReturn_811F6C0_pet_returnToPetMenu();

    /* Write state 0x28 through the pointer stored at [r10 + 0x34]. */
    ST8(LD32(r10 + 0x34), 0x28);

    call_mainState_resetGameAndGoto28_8005524(menu.r4, menu.r5, decomp.r6, decomp.r7, r9, r11, r12);
}

/* register form: every callee wrapper leaves its own argument values in r4-r7, and
 * the original pops r4-r7 from its stack on return, so the entry values are restored
 * here after the call. Nothing else in the adapter touches the guest registers. */
Next pet_returnToPetMenu(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    pet_return_to_menu(R9, R10, R11, R12);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runBeastSpFunction_8136DE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r8, r9, r10, r11, r12; } call_beastsp_dispatchHandler_81356D4_result;
/* register form: generated wrapper: beastsp_dispatchHandler_81356D4 has no typed C interface yet */
static inline call_beastsp_dispatchHandler_81356D4_result call_beastsp_dispatchHandler_81356D4(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(beastsp_dispatchHandler_81356D4);
    return (call_beastsp_dispatchHandler_81356D4_result){ R8, R9, R10, R11, R12 };
}

/* battleObject_runBeastSpFunction_8136DE0
 *
 * Saves the 3-halfword dialog-function triple from [r10+4] into a scratch
 * area at byte_2009390, clears the live triple, dispatches to one of 36
 * thumb-mode dialog handlers via a jump table indexed by byte[2009390],
 * calls beastsp_dispatchHandler_81356D4, then restores the triple.
 *
 * r4, r5, r6, r7 are preserved (push/pop in the original).
 * r5 is also listed as an output but is restored before return, so it is
 * effectively unchanged for callers. */

/* register form: jump-table handler invoked by computed address;
 * preserved registers (r4-r7) saved/restored around the guest call
 * to emulate the original push/pop. */
static call_beastsp_dispatchHandler_81356D4_result beastsp_run_handler(
    u32 handler_addr, u32 idx, u32 scratch, u32 owner,
    u32 r2, u32 r4, u32 r6, u32 r9, u32 r10, u32 r11, u32 r12) {

    /* Save callee-saved-equivalent registers the original protects via push */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    /* Set up the argument registers the dialog handler expects */
    R0  = handler_addr;
    R1  = idx;
    R2  = r2;
    R4  = r4;
    R5  = scratch;
    R6  = r6;
    R7  = owner;
    R9  = r9;
    R10 = r10;
    R11 = r11;
    R12 = r12;

    /* mov lr, pc; bx r0 — invoke handler via computed address */
    GUEST_CALL_ADDR(R0);

    /* Read post-handler register state (handler may have modified anything) */
    u32 h_r2  = R2;
    u32 h_r4  = R4;
    u32 h_r6  = R6;
    u32 h_r7  = R7;
    u32 h_r9  = R9;
    u32 h_r10 = R10;
    u32 h_r11 = R11;
    u32 h_r12 = R12;

    /* Original: mov r5, r10; ldr r5, [r5, #0x34] */
    u32 owner_from_r10 = LD32(h_r10 + 0x34);

    call_beastsp_dispatchHandler_81356D4_result res =
        call_beastsp_dispatchHandler_81356D4(
            h_r2, h_r4, owner_from_r10, h_r6, h_r7, h_r9, h_r11, h_r12);

    /* Restore preserved registers (pop {r4-r7} in original) */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;

    return res;
}

/* Typed implementation: save/clear triple, dispatch handler + sub-call,
 * then restore triple. Returns the beastsp_dispatchHandler result struct. */
static call_beastsp_dispatchHandler_81356D4_result run_beastsp_dialog(
    u32 r2, u32 r4, u32 r6, u32 r9, u32 r10, u32 r11, u32 r12) {

    u32 scratch = A_byte_2009390;
    u32 owner   = LD32(r10 + 0x34);
    u32 triple  = LD32(r10 + 4);

    /* Copy the 3-halfword dialog function triple to scratch+8..+0xc */
    ST16(scratch + 8,   LD16(triple));
    ST16(scratch + 0xa, LD16(triple + 2));
    ST16(scratch + 0xc, LD16(triple + 4));

    /* Clear the live triple in the toolkit */
    ST16(triple,     0);
    ST16(triple + 2, 0);
    ST16(triple + 4, 0);

    /* Jump table: handler = *(off_8136E2C + LD8(scratch)) */
    u32 idx = LD8(scratch);
    u32 handler_addr = LD32(A_off_8136E2C + idx);

    /* Dispatch to the selected dialog handler, then call the beast SP dispatcher */
    call_beastsp_dispatchHandler_81356D4_result res =
        beastsp_run_handler(handler_addr, idx, scratch, owner,
                            r2, r4, r6, r9, r10, r11, r12);

    /* Restore the triple from scratch into [r10+4] (r10 from wrapper) */
    u32 triple2 = LD32(res.r10 + 4);
    ST16(triple2,     LD16(scratch + 8));
    ST16(triple2 + 2, LD16(scratch + 0xa));
    ST16(triple2 + 4, LD16(scratch + 0xc));

    return res;
}

/* battleObject_runBeastSpFunction_8136DE0
 * inputs: r2 r4 r6 r9 r10 r11 r12  ->  outputs: r8 r9 r10 r11 r12
 * preserved: r4 r5 r6 r7 */
Next battleObject_runBeastSpFunction_8136DE0(void) {
    call_beastsp_dispatchHandler_81356D4_result out =
        run_beastsp_dialog(R2, R4, R6, R9, R10, R11, R12);
    R8  = out.r8;
    R9  = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── npc_tickTimerPhaseEnd4_8136EE4 ── */
/* Advance the object's phase timer by one frame. When the new count reaches
 * 0x14 (20), set the object's state byte to 4 to end the phase. */
static void tick_phase_timer(u32 object_addr) {
    AIState *object = G(AIState, object_addr);
    /* The comparison uses the full 32-bit count, so 0xFFFF + 1 still ends the
     * phase even though the stored halfword wraps to 0. */
    u32 ticks = LD16(object_addr + oAIState_Unk_0e) + 1; /* used here as the halfword phase timer */
    ST16(object_addr + oAIState_Unk_0e, ticks);
    if (ticks >= 0x14)
        object->ScriptId = AI_SCRIPT_WAIT; /* offset 0: state byte */
}

Next npc_tickTimerPhaseEnd4_8136EE4(void) {
    tick_phase_timer(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_showDialogStore8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: clearBeastSpState has no typed C interface yet */
static inline void call_clearBeastSpState_navicust_showDialogStore8(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearBeastSpState);
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_showDialogStore8;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_showDialogStore8 call_RunTextScriptNaviCustDialog_navicust_showDialogStore8(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_showDialogStore8){ R2, R4, R5, R6, R7 };
}

/* Clear the beast special state, run the navi-cust dialog script (id 0),
 * then store 8 at the byte that status_ptr points to. The dialog call
 * leaves its results in r2 r4 r6 r7; status_ptr is preserved across it. */
static void navicust_show_dialog_store8(u32 status_ptr) {
    call_clearBeastSpState_navicust_showDialogStore8(status_ptr);
    call_RunTextScriptNaviCustDialog_navicust_showDialogStore8(0);
    ST8(status_ptr, 8);
}

/* navicust_showDialogStore8: r5 = status byte pointer; r2 r4 r6 r7 come from the dialog call */
Next navicust_showDialogStore8(void) {
    navicust_show_dialog_store8(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_advanceBeastEventDialog ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_navicust_advanceBeastEventDialog;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_navicust_advanceBeastEventDialog call_TestEventFlagFromImmediate_navicust_advanceBeastEventDialog(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_navicust_advanceBeastEventDialog){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_sub_81375F4_result;
/* register form: generated wrapper: sub_81375F4 has no typed C interface yet */
static inline call_sub_81375F4_result call_sub_81375F4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_81375F4);
    return (call_sub_81375F4_result){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_navicust_countBeastOutUses_result;
/* register form: generated wrapper: navicust_countBeastOutUses has no typed C interface yet */
static inline call_navicust_countBeastOutUses_result call_navicust_countBeastOutUses(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_countBeastOutUses);
    return (call_navicust_countBeastOutUses_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_navicust_advanceBeastEventDialog;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_navicust_advanceBeastEventDialog call_chatbox_mask_eFlags2009F38_navicust_advanceBeastEventDialog(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_navicust_advanceBeastEventDialog){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: clearBeastSpState has no typed C interface yet */
static inline void call_clearBeastSpState(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearBeastSpState);
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_advanceBeastEventDialog;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_advanceBeastEventDialog call_RunTextScriptNaviCustDialog_navicust_advanceBeastEventDialog(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_advanceBeastEventDialog){ R2, R4, R5, R6, R7 };
}

/* navicust_advanceBeastEventDialog: if EVENT_EE is set and the chatbox mask
 * check passes, clear the Beast SP state, run the NaviCust dialog, and set
 * the dialog state byte to 0x0C. */
static void advance_beast_event_dialog(u32 dialog_state_addr) {
    /* beq returns when Z is set: the EVENT_EE check fails if Z is set. */
    if (call_TestEventFlagFromImmediate_navicust_advanceBeastEventDialog(0, 0xEE).z)
        return;

    call_sub_81375F4(0x48, 0x40, 0);
    call_navicust_countBeastOutUses(dialog_state_addr);

    /* beq returns when Z is set: the chatbox mask check fails if Z is set. */
    if (call_chatbox_mask_eFlags2009F38_navicust_advanceBeastEventDialog(8).z)
        return;

    call_clearBeastSpState(dialog_state_addr);
    call_RunTextScriptNaviCustDialog_navicust_advanceBeastEventDialog(1);
    ST8(dialog_state_addr, 0x0C);
}

/* navicust_advanceBeastEventDialog: no results or flags to write back;
 * the callees leave their output registers in place. */
Next navicust_advanceBeastEventDialog(void) {
    advance_beast_event_dialog(R5);
    RETURN_TO_CALLER();
}

/* ── beastSp_triggerBeastOutDialog_8136F40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_8136F40;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_8136F40 call_TestEventFlagFromImmediate_sub_8136F40(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_8136F40){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_sub_81375F4_result_sub_8136F40;
/* register form: generated wrapper: sub_81375F4 has no typed C interface yet */
static inline call_sub_81375F4_result_sub_8136F40 call_sub_81375F4_sub_8136F40(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_81375F4);
    return (call_sub_81375F4_result_sub_8136F40){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_navicust_countBeastOutUses_result_sub_8136F40;
/* register form: generated wrapper: navicust_countBeastOutUses has no typed C interface yet */
static inline call_navicust_countBeastOutUses_result_sub_8136F40 call_navicust_countBeastOutUses_sub_8136F40(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_countBeastOutUses);
    return (call_navicust_countBeastOutUses_result_sub_8136F40){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_8136F40;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_8136F40 call_chatbox_mask_eFlags2009F38_sub_8136F40(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_8136F40){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: clearBeastSpState has no typed C interface yet */
static inline void call_clearBeastSpState_sub_8136F40(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearBeastSpState);
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_sub_8136F40;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_sub_8136F40 call_RunTextScriptNaviCustDialog_sub_8136F40(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_sub_8136F40){ R2, R4, R5, R6, R7 };
}

/* beastSp_triggerBeastOutDialog_8136F40: Beast Out dialog trigger. Runs only when event flag EVENT_EE (0xEE)
 * is set. If chatbox mask bit 8 is also set, it clears the Beast SP state, shows
 * NaviCust dialog 2, and writes 0x10 to the status byte at status_addr. */
static void trigger_beast_out_dialog(u32 status_addr) {
    /* TestEventFlagFromImmediate: Z is set when the flag is clear */
    if (call_TestEventFlagFromImmediate_sub_8136F40(0, 0xEE).z)
        return;

    /* Count Beast Out uses and refresh the related state (args: 0x7A, 0x30, 1) */
    call_sub_81375F4_sub_8136F40(0x7A, 0x30, 1);
    call_navicust_countBeastOutUses_sub_8136F40(status_addr);

    /* chatbox_mask_eFlags2009F38: Z is set when mask bit 8 is clear */
    if (call_chatbox_mask_eFlags2009F38_sub_8136F40(8).z)
        return;

    call_clearBeastSpState_sub_8136F40(status_addr);
    call_RunTextScriptNaviCustDialog_sub_8136F40(2);
    ST8(status_addr, 0x10);
}

/* beastSp_triggerBeastOutDialog_8136F40(r5 = status address) */
Next beastSp_triggerBeastOutDialog_8136F40(void) {
    trigger_beast_out_dialog(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_runOnceDialog ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_navicust_runOnceDialog;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_navicust_runOnceDialog call_TestEventFlagFromImmediate_navicust_runOnceDialog(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_navicust_runOnceDialog){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_sub_81375F4_result_navicust_runOnceDialog;
/* register form: generated wrapper: sub_81375F4 has no typed C interface yet */
static inline call_sub_81375F4_result_navicust_runOnceDialog call_sub_81375F4_navicust_runOnceDialog(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_81375F4);
    return (call_sub_81375F4_result_navicust_runOnceDialog){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool z, n; } call_navicust_countBeastOutUses_result_navicust_runOnceDialog;
/* register form: generated wrapper: navicust_countBeastOutUses has no typed C interface yet */
static inline call_navicust_countBeastOutUses_result_navicust_runOnceDialog call_navicust_countBeastOutUses_navicust_runOnceDialog(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_countBeastOutUses);
    return (call_navicust_countBeastOutUses_result_navicust_runOnceDialog){ R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_navicust_runOnceDialog;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_navicust_runOnceDialog call_chatbox_mask_eFlags2009F38_navicust_runOnceDialog(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_navicust_runOnceDialog){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_runOnceDialog;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_runOnceDialog call_RunTextScriptNaviCustDialog_navicust_runOnceDialog(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_runOnceDialog){ R2, R4, R5, R6, R7 };
}

/* Outputs of navicust_runOnceDialog: the original's r2 r4 r6 r7 r10. */
typedef struct {
    u32 r2, r4, r6, r7, r10;
} NaviCustDialogRegs;

/* Show the NaviCust dialog once. The dialog is shown only when the event flag is set,
 * the beast-out count check passes, and the chatbox is not masked. On success the
 * "seen" byte at seenPtr is set to 0x14. Returns the final register values. */
static NaviCustDialogRegs navicust_runOnceDialog_body(u32 seenPtr, u32 r2, u32 r4,
                                                      u32 r6, u32 r7, u32 r10) {
    NaviCustDialogRegs out = { r2, r4, r6, r7, r10 };

    /* Stop unless EVENT_EE is set (TestEventFlagFromImmediate: Z clear when set). */
    if (call_TestEventFlagFromImmediate_navicust_runOnceDialog(0, EVENT_EE).z)
        return out;

    /* Only r10 from this call survives: the next call overwrites r4 to r7. */
    out.r10 = call_sub_81375F4_navicust_runOnceDialog(0x48, 0x61, 0).r10;

    /* Stop unless the beast-out count check reports a nonzero result. */
    {
        call_navicust_countBeastOutUses_result_navicust_runOnceDialog beast = call_navicust_countBeastOutUses_navicust_runOnceDialog(seenPtr);
        out.r2 = beast.r2;
        out.r4 = beast.r4;
        out.r6 = beast.r6;
        out.r7 = beast.r7;
        if (beast.z)
            return out;
    }

    /* Stop if the chatbox mask 0x80 is set (bne: Z clear). */
    if (!call_chatbox_mask_eFlags2009F38_navicust_runOnceDialog(0x80).z)
        return out;

    /* Run the dialog script and mark it as seen. */
    {
        call_RunTextScriptNaviCustDialog_result_navicust_runOnceDialog script = call_RunTextScriptNaviCustDialog_navicust_runOnceDialog(3);
        out.r2 = script.r2;
        out.r4 = script.r4;
        out.r6 = script.r6;
        out.r7 = script.r7;
    }
    ST8(seenPtr, 0x14);
    return out;
}

/* navicust_runOnceDialog: 08136F74-08136FA4 THUMB, bn6f asm36.s:14958
 * inputs: r5 r10 lr; outputs: r2 r4 r6 r7 r10 */
Next navicust_runOnceDialog(void) {
    NaviCustDialogRegs out = navicust_runOnceDialog_body(R5, R2, R4, R6, R7, R10);
    R2 = out.r2;
    R4 = out.r4;
    R6 = out.r6;
    R7 = out.r7;
    R10 = out.r10;
    RETURN_TO_CALLER();
}

/* ── npc_holdTimerDuringChatbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_npc_holdTimerDuringChatbox;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_npc_holdTimerDuringChatbox call_chatbox_mask_eFlags2009F38_npc_holdTimerDuringChatbox(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_npc_holdTimerDuringChatbox){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Mask for the chatbox event flag checked by this NPC's hold logic. */
#define CHATBOX_FLAG_MASK 0x80

/* State byte value the NPC is set to when its hold timer is cleared. */
#define NPC_STATE_RESET 0x18

/* While the chatbox is open (flag set), the NPC holds: its hold timer
 * (byte +4) is cleared and its state byte (byte +0) is reset. When the
 * chatbox is closed, nothing changes. */
static void npc_hold_timer_during_chatbox(u32 npc) {
    /* Z clear means the flag is not set; leave the NPC alone. */
    if (!call_chatbox_mask_eFlags2009F38_npc_holdTimerDuringChatbox(CHATBOX_FLAG_MASK).z)
        return;

    ST8(npc + 4, 0);                  /* clear hold timer */
    ST8(npc, NPC_STATE_RESET);        /* reset state */
}

/* npc_holdTimerDuringChatbox: r5 = NPC base; no outputs; clobbers nz, r0, lr. */
Next npc_holdTimerDuringChatbox(void) {
    npc_hold_timer_during_chatbox(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_runObjectDialogScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sub_8137670_result_navicust_runObjectDialogScript;
/* register form: generated wrapper: battle_copyMaskedJoypadState_8137670 has no typed C interface yet */
static inline call_sub_8137670_result_navicust_runObjectDialogScript call_sub_8137670_navicust_runObjectDialogScript(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_copyMaskedJoypadState_8137670);
    return (call_sub_8137670_result_navicust_runObjectDialogScript){ R2 };
}

typedef struct { u32 r2; bool z, n; } call_navicust_testFlag_result_navicust_runObjectDialogScript;
/* register form: generated wrapper: navicust_testFlag has no typed C interface yet */
static inline call_navicust_testFlag_result_navicust_runObjectDialogScript call_navicust_testFlag_navicust_runObjectDialogScript(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(navicust_testFlag);
    return (call_navicust_testFlag_result_navicust_runObjectDialogScript){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_runObjectDialogScript;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_runObjectDialogScript call_RunTextScriptNaviCustDialog_navicust_runObjectDialogScript(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_runObjectDialogScript){ R2, R4, R5, R6, R7 };
}

/* Set the object's dialog-state byte at state_ptr (r5) to next_state, after
 * running the text script for dialog_id. The text script returns the state
 * pointer it leaves in r5, so the store goes through that value. */
#define OBJECT_STATE_AFTER_DIALOG 0x1C
#define OBJECT_STATE_IDLE_SET     0x20

static void run_dialog_and_set_state(u32 state_ptr, u32 dialog_id, u8 next_state) {
    call_sub_8137670_navicust_runObjectDialogScript(0, state_ptr);
    u32 state_after = call_RunTextScriptNaviCustDialog_navicust_runObjectDialogScript(dialog_id).r5;
    ST8(state_after, next_state);
}

/* Per-frame check for a navicust object's dialog. state_ptr is the state byte
 * (r5) and object is the object record (r7). */
static void navicust_object_dialog_step(u32 state_ptr, u32 object) {
    call_sub_8137670_navicust_runObjectDialogScript(0x3F8, state_ptr);

    /* Flag 0x0A must be set; testFlag returns Z clear when it is set. */
    if (call_navicust_testFlag_navicust_runObjectDialogScript(0, 0xA, state_ptr).z)
        return;

    /* Only act when the object's byte at +2 is 4. */
    if (LD8(object + 2) != 4)
        return;

    u16 kind = LD16(object + 0x20);
    if (kind == 1 || kind == 2) {
        run_dialog_and_set_state(state_ptr, 0xA, OBJECT_STATE_AFTER_DIALOG);
    } else if (kind == 3) {
        run_dialog_and_set_state(state_ptr, 0xB, OBJECT_STATE_AFTER_DIALOG);
    } else {
        call_sub_8137670_navicust_runObjectDialogScript(1, state_ptr);
        ST8(state_ptr, OBJECT_STATE_IDLE_SET);
    }
}

/* navicust_runObjectDialogScript: 08136FB8-08137018 THUMB */
Next navicust_runObjectDialogScript(void) {
    navicust_object_dialog_step(R5, R7);
    RETURN_TO_CALLER();
}

/* ── navicust_tryPlacePieceOnBoard_8137028 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sub_8137670_result_sub_8137028;
/* register form: generated wrapper: battle_copyMaskedJoypadState_8137670 has no typed C interface yet */
static inline call_sub_8137670_result_sub_8137028 call_sub_8137670_sub_8137028(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_copyMaskedJoypadState_8137670);
    return (call_sub_8137670_result_sub_8137028){ R2 };
}

typedef struct { u32 r2; bool z, n; } call_navicust_testFlag_result_sub_8137028;
/* register form: generated wrapper: navicust_testFlag has no typed C interface yet */
static inline call_navicust_testFlag_result_sub_8137028 call_navicust_testFlag_sub_8137028(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(navicust_testFlag);
    return (call_navicust_testFlag_result_sub_8137028){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_navicust_checkPieceFitsInBoard_result_sub_8137028;
/* register form: generated wrapper: navicust_checkPieceFitsInBoard has no typed C interface yet */
static inline call_navicust_checkPieceFitsInBoard_result_sub_8137028 call_navicust_checkPieceFitsInBoard_sub_8137028(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(navicust_checkPieceFitsInBoard);
    return (call_navicust_checkPieceFitsInBoard_result_sub_8137028){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_sub_8137028;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_sub_8137028 call_RunTextScriptNaviCustDialog_sub_8137028(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_sub_8137028){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_navicust_checkRowOccupied_result_sub_8137028;
/* register form: generated wrapper: navicust_checkRowOccupied has no typed C interface yet */
static inline call_navicust_checkRowOccupied_result_sub_8137028 call_navicust_checkRowOccupied_sub_8137028(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(navicust_checkRowOccupied);
    return (call_navicust_checkRowOccupied_result_sub_8137028){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Constants from the disassembly, named by role. */
#define NAVICUST_SRC_STATE       0x14  /* byte at src+2 that must match */
#define NAVICUST_BOARD_ID        0x34  /* board argument to the board checks */
#define NAVICUST_PIECE_X_OFF     0x28  /* halfword at src+0x28 */
#define NAVICUST_PIECE_Y_OFF     0x2C  /* halfword at src+0x2C */
#define NAVICUST_STATUS_REJECTED 0x24  /* status byte written on failure */
#define NAVICUST_STATUS_PLACED   0x28  /* status byte written on success */

/* Writes the rejected status and clears the pending piece (battle_copyMaskedJoypadState_8137670 with 0). */
static void reject_navicust_placement(u32 dst) {
    call_sub_8137670_sub_8137028(0, dst);
    ST8(dst, NAVICUST_STATUS_REJECTED);
}

/* Records the placed piece's position and marks the placement as done. */
static void accept_navicust_placement(u32 dst, u32 src) {
    ST8(dst + 5, LD16(src + NAVICUST_PIECE_X_OFF));
    ST8(dst + 6, LD16(src + NAVICUST_PIECE_Y_OFF));
    call_sub_8137670_sub_8137028(1, dst);
    ST16(dst + 0xE, 0);
    ST8(dst, NAVICUST_STATUS_PLACED);
}

/* Checks whether the piece at src can go on the NaviCust board, and either
 * records the placement at dst or shows the matching rejection dialog.
 * Each callee may return a new r5, so dst is updated from every call result. */
static void confirm_navicust_piece_placement(u32 dst, u32 src) {
    call_navicust_checkPieceFitsInBoard_result_sub_8137028 fit;
    call_navicust_checkRowOccupied_result_sub_8137028 row;
    call_RunTextScriptNaviCustDialog_result_sub_8137028 dialog;

    call_sub_8137670_sub_8137028(0x3F8, dst);

    if (LD8(src + 2) != NAVICUST_SRC_STATE)
        return;
    if (LD8(src + 0xD) != 0)
        return;
    if (call_navicust_testFlag_sub_8137028(0, 0xA, dst).z)
        return;

    fit = call_navicust_checkPieceFitsInBoard_sub_8137028(NAVICUST_BOARD_ID,
                                              LD16(src + NAVICUST_PIECE_X_OFF),
                                              LD16(src + NAVICUST_PIECE_Y_OFF));
    dst = fit.r5;
    if (!fit.z) {
        /* Piece does not fit on the board. */
        dialog = call_RunTextScriptNaviCustDialog_sub_8137028(0xD);
        reject_navicust_placement(dialog.r5);
        return;
    }

    row = call_navicust_checkRowOccupied_sub_8137028(NAVICUST_BOARD_ID,
                                         LD16(src + NAVICUST_PIECE_X_OFF),
                                         LD16(src + NAVICUST_PIECE_Y_OFF));
    dst = row.r5;
    if (row.z) {
        /* Target row is already occupied. */
        dialog = call_RunTextScriptNaviCustDialog_sub_8137028(0xC);
        reject_navicust_placement(dialog.r5);
        return;
    }

    accept_navicust_placement(dst, src);
}

Next navicust_tryPlacePieceOnBoard_8137028(void) {
    confirm_navicust_piece_placement(R5, R7);
    RETURN_TO_CALLER();
}

/* ── beastOutDialogDelayStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result call_RunTextScriptNaviCustDialog(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result){ R2, R4, R5, R6, R7 };
}

/* Dialog-delay tick for the beast-out sequence. The state struct at r5 keeps a
 * 16-bit frame counter at +0xE. Each call increments it. Once it reaches 20
 * frames, the Navi custom dialog (script 0xF) is started and the state byte at
 * +0 advances to 0x2C. Registers the callee touches are left as the wrapper
 * leaves them, so no outputs are written here. */
#define BEAST_OUT_TIMER_OFFSET     0xE
#define BEAST_OUT_TIMER_LIMIT      0x14
#define BEAST_OUT_DIALOG_SCRIPT    0xF
#define BEAST_OUT_NEXT_STATE       0x2C

static void tick_beast_out_dialog_delay(u32 state) {
    u32 timer = LD16(state + BEAST_OUT_TIMER_OFFSET) + 1;
    ST16(state + BEAST_OUT_TIMER_OFFSET, timer);
    if (timer < BEAST_OUT_TIMER_LIMIT)
        return;

    /* The callee may change r5, so the state pointer is taken from its result. */
    call_RunTextScriptNaviCustDialog_result dialog = call_RunTextScriptNaviCustDialog(BEAST_OUT_DIALOG_SCRIPT);
    ST8(dialog.r5, BEAST_OUT_NEXT_STATE);
}

/* beastOutDialogDelayStep(r5 = state pointer, r10 = unchanged) */
Next beastOutDialogDelayStep(void) {
    tick_beast_out_dialog_delay(R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_writeState30IfFlag80Clear_81370C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 maskedFlags, leftover; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_81370C4;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_81370C4 call_chatbox_mask_eFlags2009F38_sub_81370C4(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_81370C4){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

enum {
    /* chatbox event flag that, once set, stops the state byte from being written */
    CHATBOX_FLAG_BLOCKS_STATE_WRITE = 0x80,
    /* chatbox state byte stored while that flag is clear; the name gives only
     * this role, as what the state itself does is not known from this code */
    CHATBOX_STATE_WHILE_UNBLOCKED = 0x30,
};

/* Chatbox: set the state byte only while the blocking chatbox event flag
 * is clear; do nothing once it is set. */
static void set_chatbox_state_unless_blocked(u8 *chatboxState) {
    /* Z is set when the masked flag bits are all zero (flag not set). */
    if (!call_chatbox_mask_eFlags2009F38_sub_81370C4(CHATBOX_FLAG_BLOCKS_STATE_WRITE).z)
        return;                     /* flag already set: leave the state alone */

    *chatboxState = CHATBOX_STATE_WHILE_UNBLOCKED;
}

Next chatbox_writeState30IfFlag80Clear_81370C4(void) {
    set_chatbox_state_unless_blocked(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_checkEquipDialogs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sub_8137670_result;
/* register form: generated wrapper: battle_copyMaskedJoypadState_8137670 has no typed C interface yet */
static inline call_sub_8137670_result call_sub_8137670(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_copyMaskedJoypadState_8137670);
    return (call_sub_8137670_result){ R2 };
}

typedef struct { u32 r2; bool z, n; } call_navicust_testFlag_result;
/* register form: generated wrapper: navicust_testFlag has no typed C interface yet */
static inline call_navicust_testFlag_result call_navicust_testFlag(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(navicust_testFlag);
    return (call_navicust_testFlag_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_checkEquipDialogs;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_checkEquipDialogs call_RunTextScriptNaviCustDialog_navicust_checkEquipDialogs(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_checkEquipDialogs){ R2, R4, R5, R6, R7 };
}

/* register form: generated wrapper: clearBeastSpState has no typed C interface yet */
static inline void call_clearBeastSpState_navicust_checkEquipDialogs(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearBeastSpState);
}

typedef struct { u32 r0, r2; bool z, n; } call_battle_checkItemFlagFor_813B9B4_result_navicust_checkEquipDialogs;
/* register form: generated wrapper: battle_checkItemFlagFor_813B9B4 has no typed C interface yet */
static inline call_battle_checkItemFlagFor_813B9B4_result_navicust_checkEquipDialogs call_battle_checkItemFlagFor_813B9B4_navicust_checkEquipDialogs(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkItemFlagFor_813B9B4);
    return (call_battle_checkItemFlagFor_813B9B4_result_navicust_checkEquipDialogs){ R0, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Dialog state byte values written after a navicust equip dialog. */
#define EQUIP_DIALOG_STATE_BEAST  0x38
#define EQUIP_DIALOG_STATE_DONE   0x34

/* Show the navicust equip dialog that applies to the battle object at battleObj,
 * then update the dialog state byte at dialogState. Callee-set registers are left
 * as the wrappers leave them. */
static void check_navicust_equip_dialogs(u32 dialogState, u32 battleObj) {
    u8 kind;
    u16 subKind;

    call_sub_8137670(0x3F8, dialogState);

    /* Bail out if the object's flag byte is set, or if the navicust flag is not set. */
    if (LD8(battleObj + 0xD) != 0)
        return;
    if (call_navicust_testFlag(0, 0xA, dialogState).z)
        return;

    kind = LD8(battleObj + 2);
    if (kind == 4) {
        subKind = LD16(battleObj + 0x20);
        if (subKind == 1) {
            call_sub_8137670(0, dialogState);
            call_RunTextScriptNaviCustDialog_navicust_checkEquipDialogs(0x10);
            ST8(dialogState, EQUIP_DIALOG_STATE_DONE);
        } else if (subKind == 2) {
            call_sub_8137670(0, dialogState);
            call_RunTextScriptNaviCustDialog_navicust_checkEquipDialogs(0x11);
            ST8(dialogState, EQUIP_DIALOG_STATE_DONE);
        } else {
            /* Beast SP case: show the dialog, then clear the beast SP state. */
            call_sub_8137670(1, dialogState);
            call_RunTextScriptNaviCustDialog_navicust_checkEquipDialogs(0x14);
            call_clearBeastSpState_navicust_checkEquipDialogs(dialogState);
            ST8(dialogState, EQUIP_DIALOG_STATE_BEAST);
        }
        return;
    }

    if (kind != 8)
        return;

    /* Kind 8: show the dialog only if the item flag check passes. */
    if (call_battle_checkItemFlagFor_813B9B4_navicust_checkEquipDialogs(LD16(battleObj + 0x28), LD16(battleObj + 0x2C)).z)
        return;
    call_RunTextScriptNaviCustDialog_navicust_checkEquipDialogs(0x12);
    ST8(dialogState, EQUIP_DIALOG_STATE_DONE);
    call_sub_8137670(0, dialogState);
}

/* navicust_checkEquipDialogs: r5 = dialog state pointer, r7 = battle object pointer.
 * No results are computed here; the callee wrappers leave r2/r4/r6/r7 as the original does. */
Next navicust_checkEquipDialogs(void) {
    check_navicust_equip_dialogs(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_8137170 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_8137170;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_8137170 call_TestEventFlagFromImmediate_sub_8137170(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_8137170){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_sub_81375F4_result_sub_8137170;
/* register form: generated wrapper: sub_81375F4 has no typed C interface yet */
static inline call_sub_81375F4_result_sub_8137170 call_sub_81375F4_sub_8137170(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_81375F4);
    return (call_sub_81375F4_result_sub_8137170){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool z, n; } call_navicust_countBeastOutUses_result_sub_8137170;
/* register form: generated wrapper: navicust_countBeastOutUses has no typed C interface yet */
static inline call_navicust_countBeastOutUses_result_sub_8137170 call_navicust_countBeastOutUses_sub_8137170(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_countBeastOutUses);
    return (call_navicust_countBeastOutUses_result_sub_8137170){ R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_8137170;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_8137170 call_chatbox_mask_eFlags2009F38_sub_8137170(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_8137170){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_sub_8137170;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_sub_8137170 call_RunTextScriptNaviCustDialog_sub_8137170(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_sub_8137170){ R2, R4, R5, R6, R7 };
}

/* Registers the original leaves behind for its caller: r2, r4, r6, r7.
 * r5 is the dialog's text-box pointer, tracked through the calls. */
typedef struct {
    u32 r2, r4, r6, r7;
} NaviCustRegs;

/* Shows the "Beast Out" navi-cust dialog and clears the flag byte at r5, when every
 * gate passes: event flag EVENT_EE set, Beast Out usable, and chatbox mask 0x80 clear.
 * Otherwise the registers are returned as the original leaves them. */
static NaviCustRegs navicust_beast_out_dialog(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7) {
    NaviCustRegs regs = { r2, r4, r6, r7 };

    /* Gate 1: the event flag must be set (Z clear when set). */
    call_TestEventFlagFromImmediate_result_sub_8137170 flag = call_TestEventFlagFromImmediate_sub_8137170(0, EVENT_EE);
    if (flag.z)
        return regs;

    /* Gate 2: Beast Out must be usable. Its result also updates the registers. */
    call_sub_81375F4_result_sub_8137170 layout = call_sub_81375F4_sub_8137170(0x40, 0x40, 0);
    regs.r4 = layout.r4;
    regs.r6 = layout.r6;
    regs.r7 = layout.r7;
    r5 = layout.r5;

    call_navicust_countBeastOutUses_result_sub_8137170 beast = call_navicust_countBeastOutUses_sub_8137170(r5);
    regs.r2 = beast.r2;
    regs.r4 = beast.r4;
    regs.r6 = beast.r6;
    regs.r7 = beast.r7;
    r5 = beast.r5;
    if (beast.z)
        return regs;

    /* Gate 3: chatbox mask 0x80 must be clear (Z set when clear). */
    call_chatbox_mask_eFlags2009F38_result_sub_8137170 mask = call_chatbox_mask_eFlags2009F38_sub_8137170(0x80);
    if (!mask.z)
        return regs;

    /* Show the dialog, then clear the byte at r5 to 0x3C. */
    call_RunTextScriptNaviCustDialog_result_sub_8137170 dialog = call_RunTextScriptNaviCustDialog_sub_8137170(0x15);
    regs.r2 = dialog.r2;
    regs.r4 = dialog.r4;
    regs.r6 = dialog.r6;
    regs.r7 = dialog.r7;
    r5 = dialog.r5;
    ST8(r5, 0x3C);

    return regs;
}

/* sub_8137170(r2, r4, r5, r6, r7 as on entry) -> r2 r4 r6 r7 */
Next sub_8137170(void) {
    NaviCustRegs out = navicust_beast_out_dialog(R2, R4, R5, R6, R7);
    R2 = out.r2;
    R4 = out.r4;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_store40IfFlag80Clear_81371A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_81371A0;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_81371A0 call_chatbox_mask_eFlags2009F38_sub_81371A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_81371A0){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Test chatbox eFlags bit 0x80; if that flag is clear (the original's bne not
 * taken), store 0x40 to the byte at dest. r0 ends as 0x40 on the store path
 * and as the mask-test result otherwise, but callers treat r0 as clobbered. */
static void store_40h_if_chatbox_flag_clear(u32 dest) {
    call_chatbox_mask_eFlags2009F38_result_sub_81371A0 mask =
        call_chatbox_mask_eFlags2009F38_sub_81371A0(0x80);
    if (mask.z)                     /* Z set = masked flag value was zero */
        ST8(dest, 0x40);
}

/* chatbox_store40IfFlag80Clear_81371A0(r5 = destination byte pointer) -> nothing (r0/nz clobbered) */
Next chatbox_store40IfFlag80Clear_81371A0(void) {
    store_40h_if_chatbox_flag_clear(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_finalizePieceDrop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sub_8137670_result_navicust_finalizePieceDrop;
/* register form: generated wrapper: battle_copyMaskedJoypadState_8137670 has no typed C interface yet */
static inline call_sub_8137670_result_navicust_finalizePieceDrop call_sub_8137670_navicust_finalizePieceDrop(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_copyMaskedJoypadState_8137670);
    return (call_sub_8137670_result_navicust_finalizePieceDrop){ R2 };
}

typedef struct { u32 r2; bool z, n; } call_navicust_testFlag_result_navicust_finalizePieceDrop;
/* register form: generated wrapper: navicust_testFlag has no typed C interface yet */
static inline call_navicust_testFlag_result_navicust_finalizePieceDrop call_navicust_testFlag_navicust_finalizePieceDrop(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(navicust_testFlag);
    return (call_navicust_testFlag_result_navicust_finalizePieceDrop){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_navicust_checkPieceOverlap_result_navicust_finalizePieceDrop;
/* register form: generated wrapper: navicust_checkPieceOverlap has no typed C interface yet */
static inline call_navicust_checkPieceOverlap_result_navicust_finalizePieceDrop call_navicust_checkPieceOverlap_navicust_finalizePieceDrop(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(navicust_checkPieceOverlap);
    return (call_navicust_checkPieceOverlap_result_navicust_finalizePieceDrop){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_finalizePieceDrop;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_finalizePieceDrop call_RunTextScriptNaviCustDialog_navicust_finalizePieceDrop(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_finalizePieceDrop){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_navicust_checkPieceFitsInBoard_result_navicust_finalizePieceDrop;
/* register form: generated wrapper: navicust_checkPieceFitsInBoard has no typed C interface yet */
static inline call_navicust_checkPieceFitsInBoard_result_navicust_finalizePieceDrop call_navicust_checkPieceFitsInBoard_navicust_finalizePieceDrop(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(navicust_checkPieceFitsInBoard);
    return (call_navicust_checkPieceFitsInBoard_result_navicust_finalizePieceDrop){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_navicust_checkRowOccupied_result_navicust_finalizePieceDrop;
/* register form: generated wrapper: navicust_checkRowOccupied has no typed C interface yet */
static inline call_navicust_checkRowOccupied_result_navicust_finalizePieceDrop call_navicust_checkRowOccupied_navicust_finalizePieceDrop(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(navicust_checkRowOccupied);
    return (call_navicust_checkRowOccupied_result_navicust_finalizePieceDrop){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Field offsets of the piece being dropped, and the values used by the drop code. */
#define DROP_PIECE_BLOCK_FLAG   0x0D   /* byte: nonzero means the drop is not allowed */
#define DROP_PIECE_SHAPE_PTR    0x44   /* word: shape data for the overlap check */
#define DROP_PIECE_X            0x28   /* halfword */
#define DROP_PIECE_Y            0x2C   /* halfword */
#define DROP_STATE_RESULT_HALF  0x0E   /* halfword in the drop state, cleared on success */

#define DROP_BOARD_ARG          0x8C   /* first argument of the board checks */
#define DROP_TEST_FLAG_INDEX    0x0A   /* second argument of navicust_testFlag */
#define DROP_START_ARG          0x3F8  /* battle_copyMaskedJoypadState_8137670 argument at the start of a drop */
#define DROP_PLACED_ARG         1      /* battle_copyMaskedJoypadState_8137670 argument when the piece is placed */

#define DROP_DIALOG_OVERLAP     0x17
#define DROP_DIALOG_NO_FIT      0x18
#define DROP_DIALOG_ROW_OCCUPIED 0x16

#define DROP_STATE_REJECTED     0x44
#define DROP_STATE_ACCEPTED     0x48

/* Validate a piece drop and set the drop state.
 * Callees can change r5 and r7 (the wrappers report them), so the
 * locals are refreshed from each call's result, as the original reads them. */
static void finalize_piece_drop(u32 state_ptr, u32 piece_ptr) {
    call_navicust_checkPieceOverlap_result_navicust_finalizePieceDrop overlap;
    call_navicust_checkPieceFitsInBoard_result_navicust_finalizePieceDrop fit;
    call_navicust_checkRowOccupied_result_navicust_finalizePieceDrop row;
    call_RunTextScriptNaviCustDialog_result_navicust_finalizePieceDrop dialog;

    call_sub_8137670_navicust_finalizePieceDrop(DROP_START_ARG, state_ptr);

    if (LD8(piece_ptr + DROP_PIECE_BLOCK_FLAG) != 0)
        return;
    if (call_navicust_testFlag_navicust_finalizePieceDrop(0, DROP_TEST_FLAG_INDEX, state_ptr).z)
        return;

    /* Overlaps an existing piece: show the message and reject. */
    overlap = call_navicust_checkPieceOverlap_navicust_finalizePieceDrop(DROP_BOARD_ARG,
                                              LD32(piece_ptr + DROP_PIECE_SHAPE_PTR),
                                              LD16(piece_ptr + DROP_PIECE_X),
                                              LD16(piece_ptr + DROP_PIECE_Y));
    state_ptr = overlap.r5;
    piece_ptr = overlap.r7;
    if (!overlap.z) {
        dialog = call_RunTextScriptNaviCustDialog_navicust_finalizePieceDrop(DROP_DIALOG_OVERLAP);
        state_ptr = dialog.r5;
        ST8(state_ptr, DROP_STATE_REJECTED);
        return;
    }

    /* Does not fit on the board. */
    fit = call_navicust_checkPieceFitsInBoard_navicust_finalizePieceDrop(DROP_BOARD_ARG,
                                              LD16(piece_ptr + DROP_PIECE_X),
                                              LD16(piece_ptr + DROP_PIECE_Y));
    state_ptr = fit.r5;
    piece_ptr = fit.r7;
    if (!fit.z) {
        dialog = call_RunTextScriptNaviCustDialog_navicust_finalizePieceDrop(DROP_DIALOG_NO_FIT);
        state_ptr = dialog.r5;
    } else {
        /* Fits: check that the target row is free. */
        row = call_navicust_checkRowOccupied_navicust_finalizePieceDrop(DROP_BOARD_ARG,
                                             LD16(piece_ptr + DROP_PIECE_X),
                                             LD16(piece_ptr + DROP_PIECE_Y));
        state_ptr = row.r5;
        piece_ptr = row.r7;
        if (row.z) {
            /* Free: place the piece. */
            call_sub_8137670_navicust_finalizePieceDrop(DROP_PLACED_ARG, state_ptr);
            ST16(state_ptr + DROP_STATE_RESULT_HALF, 0);
            ST8(state_ptr, DROP_STATE_ACCEPTED);
            return;
        }
        dialog = call_RunTextScriptNaviCustDialog_navicust_finalizePieceDrop(DROP_DIALOG_ROW_OCCUPIED);
        state_ptr = dialog.r5;
    }

    /* Shared rejection tail for the no-fit and row-occupied cases. */
    call_sub_8137670_navicust_finalizePieceDrop(0, state_ptr);
    ST8(state_ptr, DROP_STATE_REJECTED);
}

/* navicust_finalizePieceDrop: r5 = drop state pointer, r7 = piece pointer */
Next navicust_finalizePieceDrop(void) {
    finalize_piece_drop(R5, R7);
    RETURN_TO_CALLER();
}

/* ── navicust_delayedDialogTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_delayedDialogTimer;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_delayedDialogTimer call_RunTextScriptNaviCustDialog_navicust_delayedDialogTimer(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_delayedDialogTimer){ R2, R4, R5, R6, R7 };
}

/* Result registers of navicust_delayedDialogTimer. r2, r4, r6 and r7 are
 * passed through unchanged unless the dialog script ran. */
typedef struct {
    u32 r2, r4, r6, r7;
} NaviDialogTimerRegs;

/* Advance the dialog delay counter at obj+0x0E. Once it reaches 20 ticks,
 * open the NaviCust dialog (script 0x19) and set the object's state byte to 0x4C. */
static NaviDialogTimerRegs navicust_delayedDialogTimer_body(u32 obj, u32 r2, u32 r4, u32 r6, u32 r7) {
    NaviDialogTimerRegs out = { r2, r4, r6, r7 };

    /* The timer is a 16-bit field, but the comparison uses the 32-bit sum (signed, as blt does). */
    u32 timer = LD16(obj + 0xE) + 1;
    ST16(obj + 0xE, timer);
    if (timer < 0x14)
        return out;

    /* The dialog call may change r5, so the state byte is written through the returned r5. */
    call_RunTextScriptNaviCustDialog_result_navicust_delayedDialogTimer dialog = call_RunTextScriptNaviCustDialog_navicust_delayedDialogTimer(0x19);
    ST8(dialog.r5, 0x4C);

    out.r2 = dialog.r2;
    out.r4 = dialog.r4;
    out.r6 = dialog.r6;
    out.r7 = dialog.r7;
    return out;
}

/* navicust_delayedDialogTimer: 08137244 (r5 = object, r2/r4/r6/r7 passed through) */
Next navicust_delayedDialogTimer(void) {
    NaviDialogTimerRegs regs = navicust_delayedDialogTimer_body(R5, R2, R4, R6, R7);
    R2 = regs.r2;
    R4 = regs.r4;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_setState50IfFlag80Clear_813725C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_813725C;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_813725C call_chatbox_mask_eFlags2009F38_sub_813725C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_813725C){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* If chatbox flag 0x80 (in eFlags2009F38) is clear, write 0x50 to the byte at r5.
 * The 0x50 looks like a textbox/screen state code stored into the caller's object. */
static void set_state_byte_if_flag_clear(u32 target) {
    u32 mask = call_chatbox_mask_eFlags2009F38_sub_813725C(0x80).r0;
    if (mask == 0)                      /* flag not set -> bne not taken -> store runs */
        ST8(target, 0x50);
}

/* chatbox_setState50IfFlag80Clear_813725C(r5 = target byte address) -> nothing (r1 preserved, r0/nz clobbered) */
Next chatbox_setState50IfFlag80Clear_813725C(void) {
    set_state_byte_if_flag_clear(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_checkBeastSpState_813726C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sub_8137670_result_sub_813726C;
/* register form: generated wrapper: battle_copyMaskedJoypadState_8137670 has no typed C interface yet */
static inline call_sub_8137670_result_sub_813726C call_sub_8137670_sub_813726C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_copyMaskedJoypadState_8137670);
    return (call_sub_8137670_result_sub_813726C){ R2 };
}

typedef struct { u32 r2; bool z, n; } call_navicust_testFlag_result_sub_813726C;
/* register form: generated wrapper: navicust_testFlag has no typed C interface yet */
static inline call_navicust_testFlag_result_sub_813726C call_navicust_testFlag_sub_813726C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(navicust_testFlag);
    return (call_navicust_testFlag_result_sub_813726C){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_sub_813726C;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_sub_813726C call_RunTextScriptNaviCustDialog_sub_813726C(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_sub_813726C){ R2, R4, R5, R6, R7 };
}

/* register form: generated wrapper: clearBeastSpState has no typed C interface yet */
static inline void call_clearBeastSpState_sub_813726C(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearBeastSpState);
}

typedef struct { u32 r0, r2; bool z, n; } call_battle_checkItemFlagFor_813B9B4_result_sub_813726C;
/* register form: generated wrapper: battle_checkItemFlagFor_813B9B4 has no typed C interface yet */
static inline call_battle_checkItemFlagFor_813B9B4_result_sub_813726C call_battle_checkItemFlagFor_813B9B4_sub_813726C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkItemFlagFor_813B9B4);
    return (call_battle_checkItemFlagFor_813B9B4_result_sub_813726C){ R0, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Dialog IDs and state bytes used by the beast/item check below.
 * The NaviCust test ID is the flag index passed to navicust_testFlag(0, id, ...). */
enum {
    NAVICUST_TEST_FLAG_ID = 0x0A,
    DIALOG_BEAST_SP_SETUP = 0x1C,
    DIALOG_BEAST_SP_DONE  = 0x1A,
    DIALOG_ITEM_CHECK     = 0x1B,
    STATE_BEAST_SP_SET    = 0x58,
    STATE_DONE           = 0x54,
};

/* Checks the battle object's NaviCust state and, if a condition holds, shows the
 * matching dialog and writes the next state byte to *state_ptr.
 * Callees may return a changed r5 (the state pointer), so the pointer is
 * re-read from each dialog call's result. */
static void check_beast_sp_state(u32 state_ptr, u32 battle_obj) {
    /* Always runs first, whatever the object's state. */
    call_sub_8137670_sub_813726C(0x3F8, state_ptr);

    /* Bail out while the object's busy byte is set. */
    if (LD8(battle_obj + 0xD) != 0)
        return;

    /* Bail out unless NaviCust flag NAVICUST_TEST_FLAG_ID is set. */
    if (call_navicust_testFlag_sub_813726C(0, NAVICUST_TEST_FLAG_ID, state_ptr).z)
        return;

    if (LD8(battle_obj + 2) == 4) {
        if (LD16(battle_obj + 0x20) == 1) {
            /* Completed-beast path. */
            call_sub_8137670_sub_813726C(0, state_ptr);
            state_ptr = call_RunTextScriptNaviCustDialog_sub_813726C(DIALOG_BEAST_SP_DONE).r5;
            ST8(state_ptr, STATE_DONE);
        } else {
            /* Setup path: reset beast SP state, then mark the state byte. */
            call_sub_8137670_sub_813726C(1, state_ptr);
            state_ptr = call_RunTextScriptNaviCustDialog_sub_813726C(DIALOG_BEAST_SP_SETUP).r5;
            call_clearBeastSpState_sub_813726C(state_ptr);
            ST8(state_ptr, STATE_BEAST_SP_SET);
        }
    } else if (LD8(battle_obj + 2) == 8) {
        /* Item-check path: only proceeds if the item flag is set. */
        if (call_battle_checkItemFlagFor_813B9B4_sub_813726C(LD16(battle_obj + 0x28),
                                                 LD16(battle_obj + 0x2C)).z)
            return;
        state_ptr = call_RunTextScriptNaviCustDialog_sub_813726C(DIALOG_ITEM_CHECK).r5;
        ST8(state_ptr, STATE_DONE);
        call_sub_8137670_sub_813726C(0, state_ptr);
    }
}

/* battleObject_checkBeastSpState_813726C: 0813726C-081372E4 THUMB, bn6f asm36.s:15407
 * inputs: r5 (state pointer), r7 (battle object); outputs left by callees: r2 r4 r6 r7 */
Next battleObject_checkBeastSpState_813726C(void) {
    check_beast_sp_state(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_81372F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_81372F4;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_81372F4 call_TestEventFlagFromImmediate_sub_81372F4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_81372F4){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_sub_81375F4_result_sub_81372F4;
/* register form: generated wrapper: sub_81375F4 has no typed C interface yet */
static inline call_sub_81375F4_result_sub_81372F4 call_sub_81375F4_sub_81372F4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_81375F4);
    return (call_sub_81375F4_result_sub_81372F4){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool z, n; } call_navicust_countBeastOutUses_result_sub_81372F4;
/* register form: generated wrapper: navicust_countBeastOutUses has no typed C interface yet */
static inline call_navicust_countBeastOutUses_result_sub_81372F4 call_navicust_countBeastOutUses_sub_81372F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_countBeastOutUses);
    return (call_navicust_countBeastOutUses_result_sub_81372F4){ R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_81372F4;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_81372F4 call_chatbox_mask_eFlags2009F38_sub_81372F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_81372F4){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: clearBeastSpState has no typed C interface yet */
static inline void call_clearBeastSpState_sub_81372F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearBeastSpState);
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_sub_81372F4;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_sub_81372F4 call_RunTextScriptNaviCustDialog_sub_81372F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_sub_81372F4){ R2, R4, R5, R6, R7 };
}

/* Beast-out check on a battle object: if EVENT_EE is set and the Navi-cust
 * beast-out count is nonzero, and the 0x80 chatbox flag is clear, clear the
 * beast special state, run the NaviCust dialog, and mark the object as 0x5C.
 * Assumes the object's state byte is at offset 0, and the position bytes at
 * offsets 5 and 6. */
static void update_beast_out_state(u32 object) {
    call_TestEventFlagFromImmediate_result_sub_81372F4 event = call_TestEventFlagFromImmediate_sub_81372F4(0, EVENT_EE);
    if (event.z)                                  /* flag not set */
        return;

    /* Screen position derived from the object's grid cells (20 units per cell) */
    u32 x_pos = (u32)LD8(object + 5) * 0x14 + 4;
    u32 y_pos = (u32)LD8(object + 6) * 0x14 + 0x1A;

    call_sub_81375F4_result_sub_81372F4 placed = call_sub_81375F4_sub_81372F4(x_pos, y_pos, 1);

    call_navicust_countBeastOutUses_result_sub_81372F4 beast = call_navicust_countBeastOutUses_sub_81372F4(placed.r5);
    if (beast.z)                                  /* no beast-out uses */
        return;

    call_chatbox_mask_eFlags2009F38_result_sub_81372F4 chatbox = call_chatbox_mask_eFlags2009F38_sub_81372F4(0x80);
    if (!chatbox.z)                               /* chatbox mask flag is set */
        return;

    call_clearBeastSpState_sub_81372F4(beast.r5);
    call_RunTextScriptNaviCustDialog_result_sub_81372F4 dialog = call_RunTextScriptNaviCustDialog_sub_81372F4(0x1D);
    ST8(dialog.r5, 0x5C);
}

/* sub_81372F4(r5 = battle object) -> no results; the callees leave r2 r4 r6 r7 r10 */
Next sub_81372F4(void) {
    update_beast_out_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8137334 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_8137334;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_8137334 call_TestEventFlagFromImmediate_sub_8137334(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_8137334){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_sub_81375F4_result_sub_8137334;
/* register form: generated wrapper: sub_81375F4 has no typed C interface yet */
static inline call_sub_81375F4_result_sub_8137334 call_sub_81375F4_sub_8137334(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_81375F4);
    return (call_sub_81375F4_result_sub_8137334){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool z, n; } call_navicust_countBeastOutUses_result_sub_8137334;
/* register form: generated wrapper: navicust_countBeastOutUses has no typed C interface yet */
static inline call_navicust_countBeastOutUses_result_sub_8137334 call_navicust_countBeastOutUses_sub_8137334(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_countBeastOutUses);
    return (call_navicust_countBeastOutUses_result_sub_8137334){ R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_8137334;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_8137334 call_chatbox_mask_eFlags2009F38_sub_8137334(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_8137334){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: clearBeastSpState has no typed C interface yet */
static inline void call_clearBeastSpState_sub_8137334(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearBeastSpState);
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_sub_8137334;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_sub_8137334 call_RunTextScriptNaviCustDialog_sub_8137334(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_sub_8137334){ R2, R4, R5, R6, R7 };
}

/* Event flag EE for movflag EVENT_EE: r0 = group 0, r1 = flag id 0xEE. */
#define EVENT_EE_GROUP 0
#define EVENT_EE_ID    0xEE

/* Arguments for the Beast Out setup call (sub_81375F4). */
#define BEAST_SETUP_ARG0 0x48
#define BEAST_SETUP_ARG1 0x52
#define BEAST_SETUP_ARG2 0

#define CHATBOX_MASK_BEAST    0x80
#define BEAST_DIALOG_SCRIPT   0x1E
#define BEAST_STATE_DONE      0x60

/* Show the Beast Out dialog once, if the event flag is set, the
 * Beast Out count is nonzero, and the chatbox mask is clear.
 * beast_state_addr is the guest address of the Beast Out state byte. */
static void beast_out_dialog_check(u32 beast_state_addr) {
    /* Stop unless the event flag is set. */
    if (call_TestEventFlagFromImmediate_sub_8137334(EVENT_EE_GROUP, EVENT_EE_ID).z)
        return;

    call_sub_81375F4_sub_8137334(BEAST_SETUP_ARG0, BEAST_SETUP_ARG1, BEAST_SETUP_ARG2);

    /* Stop unless at least one Beast Out use is counted. */
    if (call_navicust_countBeastOutUses_sub_8137334(beast_state_addr).z)
        return;

    /* Stop if the chatbox mask is set. */
    if (!call_chatbox_mask_eFlags2009F38_sub_8137334(CHATBOX_MASK_BEAST).z)
        return;

    call_clearBeastSpState_sub_8137334(beast_state_addr);
    call_RunTextScriptNaviCustDialog_sub_8137334(BEAST_DIALOG_SCRIPT);

    /* Mark the Beast Out state as done. */
    ST8(beast_state_addr, BEAST_STATE_DONE);
}

/* sub_8137334(r5 = beast state address) */
Next sub_8137334(void) {
    beast_out_dialog_check(R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_resetCounterIfFlag80Clear_8137368 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 maskedFlags, preserved; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_8137368;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_8137368 call_chatbox_mask_eFlags2009F38_sub_8137368(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_8137368){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

enum {
    CHATBOX_FLAG_HOLD_COUNTER = 0x80,  /* while set, the counter is not reset */
    CHATBOX_COUNTER_RESET_VALUE = 100
};

/* Reset the chatbox byte counter unless the hold flag is set.
 * Callers use no outputs. */
static void reset_counter_if_flag_clear(u8 *counter) {
    call_chatbox_mask_eFlags2009F38_result_sub_8137368 test =
        call_chatbox_mask_eFlags2009F38_sub_8137368(CHATBOX_FLAG_HOLD_COUNTER);

    if (test.z) {                      /* flag clear */
        *counter = CHATBOX_COUNTER_RESET_VALUE;
    }
}

Next chatbox_resetCounterIfFlag80Clear_8137368(void) {
    reset_counter_if_flag_clear(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_checkPiecePlacement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sub_8137670_result_navicust_checkPiecePlacement;
/* register form: generated wrapper: battle_copyMaskedJoypadState_8137670 has no typed C interface yet */
static inline call_sub_8137670_result_navicust_checkPiecePlacement call_sub_8137670_navicust_checkPiecePlacement(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_copyMaskedJoypadState_8137670);
    return (call_sub_8137670_result_navicust_checkPiecePlacement){ R2 };
}

typedef struct { u32 r2; bool z, n; } call_navicust_testFlag_result_navicust_checkPiecePlacement;
/* register form: generated wrapper: navicust_testFlag has no typed C interface yet */
static inline call_navicust_testFlag_result_navicust_checkPiecePlacement call_navicust_testFlag_navicust_checkPiecePlacement(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(navicust_testFlag);
    return (call_navicust_testFlag_result_navicust_checkPiecePlacement){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_navicust_checkPieceOverlap_result;
/* register form: generated wrapper: navicust_checkPieceOverlap has no typed C interface yet */
static inline call_navicust_checkPieceOverlap_result call_navicust_checkPieceOverlap(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(navicust_checkPieceOverlap);
    return (call_navicust_checkPieceOverlap_result){ R1, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_checkPiecePlacement;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_checkPiecePlacement call_RunTextScriptNaviCustDialog_navicust_checkPiecePlacement(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_checkPiecePlacement){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_navicust_checkPieceFitsInBoard_result;
/* register form: generated wrapper: navicust_checkPieceFitsInBoard has no typed C interface yet */
static inline call_navicust_checkPieceFitsInBoard_result call_navicust_checkPieceFitsInBoard(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(navicust_checkPieceFitsInBoard);
    return (call_navicust_checkPieceFitsInBoard_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_navicust_checkRowOccupied_result;
/* register form: generated wrapper: navicust_checkRowOccupied has no typed C interface yet */
static inline call_navicust_checkRowOccupied_result call_navicust_checkRowOccupied(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(navicust_checkRowOccupied);
    return (call_navicust_checkRowOccupied_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result_navicust_checkPiecePlacement;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result_navicust_checkPiecePlacement call_toolkit_getUnk2004190EntryPtr_813B9FC_navicust_checkPiecePlacement(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result_navicust_checkPiecePlacement){ R0 };
}

/* navicust_checkPiecePlacement: 08137378-0813749C THUMB, bn6f asm36.s:15550 */

/* Registers the original leaves behind: r6 (entry value unless a neighbour
 * check ran) and r7 (the piece pointer). */
typedef struct {
    u32 r6;
    u32 r7;
} PlacementRegs;

/* Dialog message IDs passed to RunTextScriptNaviCustDialog. */
enum {
    DIALOG_PIECE_OVERLAPS    = 0x20,
    DIALOG_PIECE_OUT_OF_BOARD = 0x22,
    DIALOG_ROW_BLOCKED       = 0x1F,
    DIALOG_TOUCHES_MARKED    = 0x21,
};

#define BOARD_PARAM      0x90  /* first argument to the board checks */
#define ENTRY_MARKER     0x34  /* entry ID that forbids a touching placement */
#define PLACEMENT_REJECT 0x68  /* status written to the placement state */
#define PLACEMENT_OK     0x6C  /* status written when the piece is placed */

/* Shows the dialog for a refused placement, resets the sub-state and
 * marks the placement as rejected. */
static void reject_placement(u32 r5, u32 message) {
    call_RunTextScriptNaviCustDialog_navicust_checkPiecePlacement(message);
    call_sub_8137670_navicust_checkPiecePlacement(0, r5);
    ST8(r5, PLACEMENT_REJECT);
}

/* Resets the sub-state and marks the placement as accepted. */
static void accept_placement(u32 r5) {
    call_sub_8137670_navicust_checkPiecePlacement(1, r5);
    ST16(r5 + 0xE, 0);
    ST8(r5, PLACEMENT_OK);
}

/* True when the cell at (dx, dy) from the piece overlaps an entry whose
 * first halfword is ENTRY_MARKER. Offsets wrap as 32-bit values, like the
 * original sub/add on r2/r3. */
static bool neighbour_has_marked_entry(u32 piece_ptr, s32 dx, s32 dy) {
    call_navicust_checkPieceOverlap_result overlap = call_navicust_checkPieceOverlap(
        BOARD_PARAM,
        LD32(piece_ptr + 0x44),
        LD16(piece_ptr + 0x28) + dx,
        LD16(piece_ptr + 0x2C) + dy);
    if (overlap.z)
        return false;

    u32 entry = call_toolkit_getUnk2004190EntryPtr_813B9FC_navicust_checkPiecePlacement(overlap.r1 - 1).r0;
    return LD16(entry) == ENTRY_MARKER;
}

/* Checks whether the piece at piece_ptr may be placed. r6_entry is the
 * value of r6 on entry; it is returned unchanged on the early exits. */
static PlacementRegs check_piece_placement(u32 r5, u32 r6_entry, u32 piece_ptr) {
    const s32 dx[4] = { -1, 1, 0, 0 };
    const s32 dy[4] = { 0, 0, -1, 1 };
    call_navicust_checkPieceOverlap_result overlap;
    call_navicust_checkPieceFitsInBoard_result fits;
    call_navicust_checkRowOccupied_result row;
    int i;

    call_sub_8137670_navicust_checkPiecePlacement(0x3F8, r5);

    /* Piece-state flag set: nothing to do. */
    if (LD8(piece_ptr + 0xD) != 0)
        return (PlacementRegs){ r6_entry, piece_ptr };

    /* Test flag 0xA; Z set means it is not usable here. */
    if (call_navicust_testFlag_navicust_checkPiecePlacement(0, 0xA, r5).z)
        return (PlacementRegs){ r6_entry, piece_ptr };

    /* Piece must not overlap existing pieces. */
    overlap = call_navicust_checkPieceOverlap(BOARD_PARAM,
                                              LD32(piece_ptr + 0x44),
                                              LD16(piece_ptr + 0x28),
                                              LD16(piece_ptr + 0x2C));
    if (!overlap.z) {
        reject_placement(r5, DIALOG_PIECE_OVERLAPS);
        return (PlacementRegs){ r6_entry, piece_ptr };
    }

    /* Piece must fit inside the board. */
    fits = call_navicust_checkPieceFitsInBoard(BOARD_PARAM,
                                               LD16(piece_ptr + 0x28),
                                               LD16(piece_ptr + 0x2C));
    if (!fits.z) {
        reject_placement(r5, DIALOG_PIECE_OUT_OF_BOARD);
        return (PlacementRegs){ r6_entry, piece_ptr };
    }

    /* The piece's row must not be blocked. */
    row = call_navicust_checkRowOccupied(BOARD_PARAM,
                                         LD16(piece_ptr + 0x28),
                                         LD16(piece_ptr + 0x2C));
    if (!row.z) {
        reject_placement(r5, DIALOG_ROW_BLOCKED);
        return (PlacementRegs){ r6_entry, piece_ptr };
    }

    /* Check the four orthogonal neighbours: left, right, up, down. */
    for (i = 0; i < 4; i++) {
        if (neighbour_has_marked_entry(piece_ptr, dx[i], dy[i])) {
            reject_placement(r5, DIALOG_TOUCHES_MARKED);
            return (PlacementRegs){ piece_ptr, piece_ptr };
        }
    }

    accept_placement(r5);
    return (PlacementRegs){ piece_ptr, piece_ptr };
}

/* navicust_checkPiecePlacement: r5 = state pointer, r6 = entry value,
 * r7 = piece pointer. Returns r6 and r7 as the original leaves them. */
Next navicust_checkPiecePlacement(void) {
    PlacementRegs regs = check_piece_placement(R5, R6, R7);
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── navicust_counterThenShowDialog ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_counterThenShowDialog;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_counterThenShowDialog call_RunTextScriptNaviCustDialog_navicust_counterThenShowDialog(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_counterThenShowDialog){ R2, R4, R5, R6, R7 };
}

/* NaviCust dialog counter. Object fields used here (offsets from the original):
 *   +0x00  state byte, set to NAVICUST_DONE_STATE once the dialog has been shown
 *   +0x0E  16-bit counter, incremented on every call
 */
#define NAVICUST_COUNTER_OFFSET   0xE
#define NAVICUST_DIALOG_THRESHOLD 0x14
#define NAVICUST_DIALOG_SCRIPT    0x23
#define NAVICUST_DONE_STATE       0x70

/* Increment the counter. Once it reaches the threshold, run the NaviCust
 * dialog script and mark the object as done. The dialog call can change r5,
 * so the state byte is written through the r5 the callee returns. */
static void navicust_counter_then_show_dialog(u32 obj) {
    u32 counter = LD16(obj + NAVICUST_COUNTER_OFFSET) + 1;
    ST16(obj + NAVICUST_COUNTER_OFFSET, counter);

    if (counter < NAVICUST_DIALOG_THRESHOLD)
        return;

    call_RunTextScriptNaviCustDialog_result_navicust_counterThenShowDialog dialog =
        call_RunTextScriptNaviCustDialog_navicust_counterThenShowDialog(NAVICUST_DIALOG_SCRIPT);
    ST8(dialog.r5, NAVICUST_DONE_STATE);
}

/* r5 = object pointer. Outputs r2/r4/r6/r7 are left as the callee set them, or unchanged when no dialog is shown. */
Next navicust_counterThenShowDialog(void) {
    navicust_counter_then_show_dialog(R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_store74IfFlag80Clear_81374C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 maskedFlags, secondResult; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_81374C4;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_81374C4 call_chatbox_mask_eFlags2009F38_sub_81374C4(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_81374C4){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

enum {
    CHATBOX_FLAG_BLOCKS_STORE = 0x80, /* chatbox event flag that suppresses the write */
    CHATBOX_UNFLAGGED_BYTE = 0x74     /* byte written while that flag is clear */
};

/* Write the chatbox byte to the caller's destination, unless the blocking chatbox flag is set. */
static void check_chatbox_flag_and_store(u8 *dest) {
    /* the flag test sets Z when the tested flag is clear */
    if (call_chatbox_mask_eFlags2009F38_sub_81374C4(CHATBOX_FLAG_BLOCKS_STORE).z)
        *dest = CHATBOX_UNFLAGGED_BYTE;
}

Next chatbox_store74IfFlag80Clear_81374C4(void) {
    check_chatbox_flag_and_store(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_dialogStateHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sub_8137670_result_navicust_dialogStateHandler;
/* register form: generated wrapper: battle_copyMaskedJoypadState_8137670 has no typed C interface yet */
static inline call_sub_8137670_result_navicust_dialogStateHandler call_sub_8137670_navicust_dialogStateHandler(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_copyMaskedJoypadState_8137670);
    return (call_sub_8137670_result_navicust_dialogStateHandler){ R2 };
}

typedef struct { u32 r2; bool z, n; } call_navicust_testFlag_result_navicust_dialogStateHandler;
/* register form: generated wrapper: navicust_testFlag has no typed C interface yet */
static inline call_navicust_testFlag_result_navicust_dialogStateHandler call_navicust_testFlag_navicust_dialogStateHandler(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(navicust_testFlag);
    return (call_navicust_testFlag_result_navicust_dialogStateHandler){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2; bool z, n; } call_battle_checkItemFlagFor_813B9B4_result_navicust_dialogStateHandler;
/* register form: generated wrapper: battle_checkItemFlagFor_813B9B4 has no typed C interface yet */
static inline call_battle_checkItemFlagFor_813B9B4_result_navicust_dialogStateHandler call_battle_checkItemFlagFor_813B9B4_navicust_dialogStateHandler(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_checkItemFlagFor_813B9B4);
    return (call_battle_checkItemFlagFor_813B9B4_result_navicust_dialogStateHandler){ R0, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_dialogStateHandler;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_dialogStateHandler call_RunTextScriptNaviCustDialog_navicust_dialogStateHandler(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_dialogStateHandler){ R4, R5, R6, R7 };
}

/* navicust_dialogStateHandler: 081374D4-08137528 THUMB
 * Per-frame check for the Navi Cust dialog triggers. Reads the state at r7
 * and writes a dialog-state byte through the pointer in r5.
 *   r2 = result of the last call made on the taken path
 *   r4, r6, r7 = unchanged unless the text script ran
 */

typedef struct {
    u32 r2;
    u32 r4;
    u32 r6;
    u32 r7;
} NaviCustDialogStepResult;

static NaviCustDialogStepResult navicust_dialogStep(u32 state, u32 statusPtr, u32 r4, u32 r6) {
    NaviCustDialogStepResult out;
    out.r4 = r4;
    out.r6 = r6;
    out.r7 = state;

    /* Always refresh the navicust display with flag 0x3F8 first. */
    out.r2 = call_sub_8137670_navicust_dialogStateHandler(0x3F8, statusPtr).r2;

    /* Bail out while the state's busy byte (+0xD) is set. */
    if (LD8(state + 0xD) != 0)
        return out;

    /* Bail out unless navicust flag 0x0A is set (Z clear). */
    call_navicust_testFlag_result_navicust_dialogStateHandler flag = call_navicust_testFlag_navicust_dialogStateHandler(0, 0xA, statusPtr);
    out.r2 = flag.r2;
    if (flag.z)
        return out;

    /* Mode 4: show the first dialog, set status to 0x7C, done. */
    if (LD8(state + 2) == 4) {
        out.r2 = call_sub_8137670_navicust_dialogStateHandler(1, statusPtr).r2;
        ST8(statusPtr, 0x7C);
        return out;
    }

    /* Only mode 8 continues; anything else exits. */
    if (LD8(state + 2) != 8)
        return out;

    /* Mode 8: check the item pair at +0x28/+0x2C; exit if it is not set. */
    call_battle_checkItemFlagFor_813B9B4_result_navicust_dialogStateHandler item =
        call_battle_checkItemFlagFor_813B9B4_navicust_dialogStateHandler(LD16(state + 0x28), LD16(state + 0x2C));
    out.r2 = item.r2;
    if (item.z)
        return out;

    /* Run text script 0x24, then set the status to 0x78 and refresh the display.
     * The call's returned r5 is the pointer the original stores through. */
    call_RunTextScriptNaviCustDialog_result_navicust_dialogStateHandler text = call_RunTextScriptNaviCustDialog_navicust_dialogStateHandler(0x24);
    out.r4 = text.r4;
    out.r6 = text.r6;
    out.r7 = text.r7;
    ST8(text.r5, 0x78);
    out.r2 = call_sub_8137670_navicust_dialogStateHandler(0, text.r5).r2;
    return out;
}

Next navicust_dialogStateHandler(void) {
    NaviCustDialogStepResult result = navicust_dialogStep(R7, R5, R4, R6);
    R2 = result.r2;
    R4 = result.r4;
    R6 = result.r6;
    R7 = result.r7;
    RETURN_TO_CALLER();
}

/* ── sub_8137538 ── */
/* sub_8137538: if the record at r7 has 0x2C at +2 and 0x30 at +3, clear the
 * halfword at entity+0xE and set the entity's state byte to 0x80.
 * Otherwise nothing changes. Flags and r0 are clobbered and not returned. */
static void reset_matched_entity(u32 entity, u32 record) {
    if (LD8(record + 2) != 0x2C)
        return;
    if (LD8(record + 3) != 0x30)
        return;
    ST16(entity + 0xE, 0);
    ST8(entity, 0x80);
}

/* sub_8137538(r5 = entity, r7 = record) */
Next sub_8137538(void) {
    reset_matched_entity(R5, R7);
    RETURN_TO_CALLER();
}

/* ── navicust_dialogDelayTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: clearBeastSpState has no typed C interface yet */
static inline void call_clearBeastSpState_navicust_dialogDelayTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearBeastSpState);
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_dialogDelayTick;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_dialogDelayTick call_RunTextScriptNaviCustDialog_navicust_dialogDelayTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_dialogDelayTick){ R2, R4, R5, R6, R7 };
}

/* Field offset of the 16-bit delay counter in the dialog object. */
#define DIALOG_OBJ_DELAY_TICKS   0xE
/* Ticks to wait before the dialog script runs. */
#define DIALOG_DELAY_TICK_LIMIT  0x3C
/* Text script that the dialog runs once the delay has elapsed. */
#define DIALOG_SCRIPT_ID         0x25
/* State byte the dialog object switches to after the script starts. */
#define DIALOG_STATE_DONE        0x84

/* Advance the dialog's delay counter. Once it reaches the limit, clear the
 * beast special-attack state and start the dialog script. The callee results
 * (r2, r4, r6, r7) are left in place by the call wrapper, so they are not
 * returned here. */
static void tick_navicust_dialog_delay(u32 dialog) {
    u32 ticks = LD16(dialog + DIALOG_OBJ_DELAY_TICKS) + 1;
    ST16(dialog + DIALOG_OBJ_DELAY_TICKS, ticks);
    if (ticks < DIALOG_DELAY_TICK_LIMIT)
        return;
    call_clearBeastSpState_navicust_dialogDelayTick(dialog);
    call_RunTextScriptNaviCustDialog_navicust_dialogDelayTick(DIALOG_SCRIPT_ID);
    ST8(dialog, DIALOG_STATE_DONE);
}

Next navicust_dialogDelayTick(void) {
    tick_navicust_dialog_delay(R5);
    RETURN_TO_CALLER();
}

/* ── navicust_queueBeastOutDialog ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_navicust_queueBeastOutDialog;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_navicust_queueBeastOutDialog call_TestEventFlagFromImmediate_navicust_queueBeastOutDialog(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_navicust_queueBeastOutDialog){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_sub_81375F4_result_navicust_queueBeastOutDialog;
/* register form: generated wrapper: sub_81375F4 has no typed C interface yet */
static inline call_sub_81375F4_result_navicust_queueBeastOutDialog call_sub_81375F4_navicust_queueBeastOutDialog(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_81375F4);
    return (call_sub_81375F4_result_navicust_queueBeastOutDialog){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool z, n; } call_navicust_countBeastOutUses_result_navicust_queueBeastOutDialog;
/* register form: generated wrapper: navicust_countBeastOutUses has no typed C interface yet */
static inline call_navicust_countBeastOutUses_result_navicust_queueBeastOutDialog call_navicust_countBeastOutUses_navicust_queueBeastOutDialog(u32 r5) {
    R5 = r5;
    GUEST_CALL(navicust_countBeastOutUses);
    return (call_navicust_countBeastOutUses_result_navicust_queueBeastOutDialog){ R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_navicust_queueBeastOutDialog;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_navicust_queueBeastOutDialog call_chatbox_mask_eFlags2009F38_navicust_queueBeastOutDialog(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_navicust_queueBeastOutDialog){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_RunTextScriptNaviCustDialog_result_navicust_queueBeastOutDialog;
/* register form: generated wrapper: RunTextScriptNaviCustDialog has no typed C interface yet */
static inline call_RunTextScriptNaviCustDialog_result_navicust_queueBeastOutDialog call_RunTextScriptNaviCustDialog_navicust_queueBeastOutDialog(u32 r0) {
    R0 = r0;
    GUEST_CALL(RunTextScriptNaviCustDialog);
    return (call_RunTextScriptNaviCustDialog_result_navicust_queueBeastOutDialog){ R2, R4, R5, R6, R7 };
}

/* navicust_queueBeastOutDialog: show the Beast Out dialog when the EE event
 * flag is set, Beast Out still has uses left, and the chatbox is free.
 * Sets the dialog marker byte at the navi state pointer it gets back from
 * the text script. Callee wrappers leave r2/r4/r6/r7/r10 as the original does. */
static void queue_beast_out_dialog(void) {
    u32 navi_state;

    /* movflag EVENT_EE: r0 = 0, r1 = 0xEE. Z set means the flag is clear. */
    if (call_TestEventFlagFromImmediate_navicust_queueBeastOutDialog(0, 0xEE).z)
        return;

    /* Setup call with r0 = 0x3C, r1 = 0x20, r2 = 0; its r5 feeds the count. */
    navi_state = call_sub_81375F4_navicust_queueBeastOutDialog(0x3C, 0x20, 0).r5;

    /* No Beast Out uses left. */
    if (call_navicust_countBeastOutUses_navicust_queueBeastOutDialog(navi_state).z)
        return;

    /* Chatbox mask 8 is busy. */
    if (call_chatbox_mask_eFlags2009F38_navicust_queueBeastOutDialog(8).z)
        return;

    /* Run the Beast Out text script, then mark the dialog as queued. */
    navi_state = call_RunTextScriptNaviCustDialog_navicust_queueBeastOutDialog(0x26).r5;
    ST8(navi_state, 0x88);
}

Next navicust_queueBeastOutDialog(void) {
    /* Save the return address first: the calls above overwrite LR. */
    u32 return_addr = LR;
    queue_beast_out_dialog();
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── chatbox_queueCmd8C_ifFlag80Clear_813759C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flags, scratch; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_813759C;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_813759C call_chatbox_mask_eFlags2009F38_sub_813759C(u32 flag_mask) {
    R0 = flag_mask;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_813759C){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Bit of the chatbox event flag word that, when set, blocks the command queue. */
enum { CHATBOX_EVENT_FLAG_CMD8C_GATE = 0x80 };

/* Textbox command byte queued when the gate flag is clear (ID, no name yet). */
enum { CHATBOX_CMD_QUEUED = 0x8C };

/* If the gate flag is clear, write the textbox command to the byte at cmd_slot.
 * Does nothing otherwise. */
static void queue_cmd8C_if_flag80_clear(u8 *cmd_slot)
{
    /* chatbox_mask_eFlags2009F38: Z clear when the flag is set */
    if (call_chatbox_mask_eFlags2009F38_sub_813759C(CHATBOX_EVENT_FLAG_CMD8C_GATE).z)
        *cmd_slot = CHATBOX_CMD_QUEUED;
}

/* chatbox_queueCmd8C_ifFlag80Clear_813759C(r5 = destination byte pointer) -> r0 */
Next chatbox_queueCmd8C_ifFlag80Clear_813759C(void) {
    queue_cmd8C_if_flag80_clear(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpDialogInjectKeyStep_81375AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 keyMask; } call_ow_forceKeyState_result;
/* register form: generated wrapper: ow_forceKeyState has no typed C interface yet */
static inline call_ow_forceKeyState_result call_ow_forceKeyState(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_forceKeyState);
    return (call_ow_forceKeyState_result){ R2 };
}

/* Values identifying the trigger entry. */
#define OW_ENTRY_KIND_TRIGGER     0x2C
#define OW_ENTRY_SUBKIND_TRIGGER  0x30

/* Key state passed to ow_forceKeyState. */
#define OW_FORCED_KEY_STATE       1

/* If the entry is the trigger entry, force the overworld key state
 * and write the marker flags to the state object. Otherwise do nothing.
 * The callee leaves its result in a register the caller keeps, so no value is returned. */
static void force_key_for_trigger(BattleObject *stateObj, BattleObject *entry) {
    if (entry->Type != OW_ENTRY_KIND_TRIGGER)
        return;
    if (entry->ListIndex != OW_ENTRY_SUBKIND_TRIGGER)
        return;
    call_ow_forceKeyState(OW_FORCED_KEY_STATE);
    stateObj->Flags = (OBJECT_FLAG_UPDATE_DURING_TIMESTOP | OBJECT_FLAG_UNK_80);
}

/* battleObject_beastSpDialogInjectKeyStep_81375AC(r5 = state object, r7 = entry) */
Next battleObject_beastSpDialogInjectKeyStep_81375AC(void) {
    force_key_for_trigger(G(BattleObject, R5), G(BattleObject, R7));
    RETURN_TO_CALLER();
}

/* ── sub_81375CC ── */
/* Re-store the byte at the patch site unchanged.
 *
 * The original loads the byte, adds 0 and stores it back, so the value never
 * changes. The flags from the add are discarded and no caller uses them.
 * It is most likely a breakpoint/patch site kept as a plain memory round-trip.
 * The pointer is volatile so the load and the store are both kept.
 */
static void rewrite_patch_site_byte(volatile u8 *patch_site) {
    u8 value = *patch_site;
    *patch_site = value;
}

/* sub_81375CC(patch site address in r5) -> nothing (r0 and flags clobbered) */
Next sub_81375CC(void) {
    rewrite_patch_site_byte(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── clearBeastSpState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result_clearBeastSpState;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_clearBeastSpState call_ClearEventFlagFromImmediate_clearBeastSpState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_clearBeastSpState){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* clearBeastSpState: 081375D8-081375F4 THUMB, bn6f asm36.s:15917
 * Resets the two beast SP state bytes (+2, +3) of the object in r5,
 * then clears event flags EVENT_EE and EVENT_EF.
 * inputs: r5 (object pointer); outputs: none. */
static void clear_beast_sp_state(u32 object) {
    ST8(object + 2, 0);
    ST8(object + 3, 0);
    call_ClearEventFlagFromImmediate_clearBeastSpState(0, EVENT_EE);
    call_ClearEventFlagFromImmediate_clearBeastSpState(0, EVENT_EF);
}

Next clearBeastSpState(void) {
    clear_beast_sp_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_81375F4 ── */
/* Table entry selected by index: 0x40000000 for entry 0, 0x50000000 for entry 1. */
static u32 select_handler_arg(u32 table_index) {
    return LD32(A_byte_813760C + (table_index << 2));
}

/* register form: loc_8001048 has no generated wrapper and takes its arguments in
 * guest registers, so this call cannot be written as typed C. The first two
 * arguments pass through unchanged, the third is the selected table entry, and
 * the last three are fixed values (0x2E40, 1, 2). The callee-saved values are
 * restored afterwards, as the original push/pop does. */
static void jump_table_dispatch(u32 table_index) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;

    R2 = select_handler_arg(table_index);
    R3 = 0x2E40;
    R4 = 1;
    R5 = 2;

    GUEST_CALL(loc_8001048);

    R4 = saved_r4;
    R5 = saved_r5;
}

/* sub_81375F4: the first two arguments pass through unchanged, the third is an
 * index into the table at byte_813760C. Calls loc_8001048 with the selected entry
 * and the fixed values. The callee-saved registers are preserved. */
Next sub_81375F4(void) {
    jump_table_dispatch(R2);
    RETURN_TO_CALLER();
}

/* ── navicust_countBeastOutUses ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool z, n; } call_navicust_testFlag_result_navicust_countBeastOutUses;
/* register form: generated wrapper: navicust_testFlag has no typed C interface yet */
static inline call_navicust_testFlag_result_navicust_countBeastOutUses call_navicust_testFlag_navicust_countBeastOutUses(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(navicust_testFlag);
    return (call_navicust_testFlag_result_navicust_countBeastOutUses){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r3; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3 };
}

/* navicust_countBeastOutUses: 08137618-08137648 THUMB, bn6f asm36.s:15958
 *
 * Bumps the Beast Out use counter stored at +3 of the given entry. The counter is
 * capped at 0x4F and the EVENT_EF flag is set when the cap is reached. The cap applies
 * when the navicust_testFlag check fails and the count is at least 0x20, or when the
 * count is above 0x4F. Returns 1 if the cap was hit, else 0.
 */
static u32 count_beast_out_uses(u32 entry) {
    u32 capped = 0;
    u32 uses = LD8(entry + 3) + 1;

    call_navicust_testFlag_result_navicust_countBeastOutUses flag_check = call_navicust_testFlag_navicust_countBeastOutUses(2, 8, entry);

    if (!flag_check.z && uses >= 0x20)
        capped = 1;
    else if (uses > 0x4F)
        capped = 1;

    if (capped) {
        uses = 0x4F;
        call_SetEventFlagFromImmediate(0, EVENT_EF);
    }

    ST8(entry + 3, uses);
    return capped;
}

Next navicust_countBeastOutUses(void) {
    u32 capped = count_beast_out_uses(R5);
    SET_FLAGS_NZ(capped);
    RETURN_TO_CALLER();
}

/* ── navicust_testFlag ── */
/* Flag-word table lookup used by navicust_testFlag.
 * tableOffset selects a 16-bit flag word from the table at byte_813765C.
 * maskOffset + maskBase addresses a 16-bit mask. Returns the bitwise AND
 * of the two halfwords; zero means none of the mask's bits are set. */
static u32 navicust_flag_match(u32 tableOffset, u32 maskOffset, u32 maskBase) {
    u32 flagWord = byte_813765C[tableOffset / sizeof(*byte_813765C)];
    u32 mask = LD16(maskBase + maskOffset);
    return flagWord & mask;
}

/* navicust_testFlag(r0 = table offset, r1 = mask offset, r5 = mask base)
 * Sets Z when no bits match. Leaves r2 = byte_813765C. */
Next navicust_testFlag(void) {
    u32 match = navicust_flag_match(R0, R1, R5);
    R2 = A_byte_813765C;
    SET_FLAGS_NZ(match);
    RETURN_TO_CALLER();
}

/* ── battle_copyMaskedJoypadState_8137670 ── */
/* Joypad update for battle_copyMaskedJoypadState_8137670.
 * Ands three 16-bit input words from the input block with the button mask and
 * stores them into the joypad block: +0 gets word 0x8, +4 gets word 0xC,
 * +2 gets word 0xA. Returns the joypad block pointer (left in r2). */
static u32 update_joypad_state(u32 buttonMask, u32 inputBlock, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    Joypad *joypad = toolkit->JoypadPtr;

    joypad->Held = LD16(inputBlock + 0x8) & buttonMask;
    joypad->LowSensitivityHeld = LD16(inputBlock + 0xC) & buttonMask;
    joypad->Pressed = LD16(inputBlock + 0xA) & buttonMask;

    return (u32)(uintptr_t)joypad;
}

/* battle_copyMaskedJoypadState_8137670(r0 = button mask, r5 = input block, r10 = toolkit) -> r2 = joypad block */
Next battle_copyMaskedJoypadState_8137670(void) {
    R2 = update_joypad_state(R0, R5, R10);
    RETURN_TO_CALLER();
}

/* ── ow_forceKeyState ── */
/* Force the given key bits on in the joypad state: OR them into the current
 * value, the held-keys word, and the 16-bit word at +2 (the same three fields
 * the original writes). Returns the joypad state pointer, which the original
 * leaves in r2. */
static u32 force_keys_on(u16 keyMask, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    Joypad *joypad = G(Joypad, toolkit->JoypadPtr);

    joypad->Held = joypad->Held | keyMask;
    joypad->LowSensitivityHeld = joypad->LowSensitivityHeld | keyMask;
    joypad->Pressed = joypad->Pressed | keyMask;

    return (uintptr_t)joypad;
}

/* ow_forceKeyState(r0 = key mask, r10 = toolkit) -> r2 = joypad state pointer */
Next ow_forceKeyState(void) {
    R2 = force_keys_on((u16)R0, R10);
    RETURN_TO_CALLER();
}

/* ── RunTextScriptNaviCustDialog ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Field names are inferred from chatbox_runScript's summary: the chatbox tile base,
 * the dialog state it leaves behind, the text cursor, and the queued transfer. */
typedef struct {
    u32 script_result;
    u32 tile_base;
    u32 font_base;
    u32 dialog_state;
    u32 text_cursor;
    u32 transfer_size;
    u32 transfer_dest;
    bool c, v;
} call_chatbox_runScript_result;

/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* RunTextScriptNaviCustDialog:
 * Runs the fixed NaviCust dialog script in the chatbox. The archive pointer is
 * the constant TextScriptNaviCustDialog. The chatbox context is the toolkit,
 * which chatbox_runScript uses directly.
 * Callers read back the tile base, dialog state, text cursor and transfer values
 * that chatbox_runScript leaves behind. */

typedef struct {
    u32 tile_base;
    u32 dialog_state;
    u32 text_cursor;
    u32 transfer_size;
    u32 transfer_dest;
} NaviCustDialogResult;

/* Load the NaviCust dialog archive and hand it to the chatbox script runner,
 * returning the callee's resulting chatbox values to the caller. */
static NaviCustDialogResult run_navicust_dialog(u32 script_idx) {
    call_chatbox_runScript_result res =
        call_chatbox_runScript(A_TextScriptNaviCustDialog, script_idx);

    NaviCustDialogResult out;
    out.tile_base = res.tile_base;
    out.dialog_state = res.dialog_state;
    out.text_cursor = res.text_cursor;
    out.transfer_size = res.transfer_size;
    out.transfer_dest = res.transfer_dest;
    return out;
}

/* script index in, chatbox values out (see the typed function above) */
Next RunTextScriptNaviCustDialog(void) {
    NaviCustDialogResult out = run_navicust_dialog(R0);
    R2 = out.tile_base;
    R4 = out.dialog_state;
    R5 = out.text_cursor;
    R6 = out.transfer_size;
    R7 = out.transfer_dest;
    RETURN_TO_CALLER();
}

/* ── setUnkFieldOfChipCodeInChipPack_81376b8 ── */
/* Chip-pack update: the counter at byte_20065B4 is a 16-bit value. Its current
 * value is written to the slot at (base + index + 4), and then the counter is
 * decremented. Returns the doubled index (the original leaves it in r1) and the
 * counter's address (left in r2). */
typedef struct {
    u32 doubled_index;
    u32 counter_addr;
} ChipPackUpdate;

static ChipPackUpdate store_chip_slot_and_decrement(u32 base, u32 index) {
    u32 counter_addr = A_byte_20065B4;
    u32 count = LD16(counter_addr);

    ST16(base + index + 4, count);
    ST16(counter_addr, count - 1);

    ChipPackUpdate result;
    result.doubled_index = index << 1;
    result.counter_addr = counter_addr;
    return result;
}

/* setUnkFieldOfChipCodeInChipPack_81376b8(r0 = base, r1 = index) -> r1, r2 */
Next setUnkFieldOfChipCodeInChipPack_81376b8(void) {
    ChipPackUpdate update = store_chip_slot_and_decrement(R0, R1);
    R1 = update.doubled_index;
    R2 = update.counter_addr;
    RETURN_TO_CALLER();
}

/* ── loadU16FromTableEntry_81376CC ── */
/* Reads a halfword from a table at base + index + 4. The original's
 * sub/lsl/add sequence nets out to base + index, and the table pointer it
 * loads into r2/r3 is dead on this path, so it is omitted. */
static u32 load_u16_from_table_entry(u32 base, u32 index) {
    u32 entry_address = base + index + 4;
    return LD16(entry_address);
}

/* loadU16FromTableEntry_81376CC(r0 = base, r1 = index) -> r0 */
Next loadU16FromTableEntry_81376CC(void) {
    R0 = load_u16_from_table_entry(R0, R1);
    RETURN_TO_CALLER();
}

/* ── clearToolkitUnk2002230RecordFields_81376E8 ── */
/* Clears the 0x140 twelve-byte records of the toolkit's Unk2002230 table.
 * Each record's four halfwords at offsets 4..0xA are set to zero. */
#define UNK2002230_RECORD_COUNT 0x140
#define UNK2002230_RECORD_SIZE  0xC

static void clear_toolkit_unk2002230_records(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    u32 record = toolkit->Unk2002230_Ptr;
    for (u32 i = 0; i < UNK2002230_RECORD_COUNT; i++) {
        ST16(record + 4, 0);
        ST16(record + 6, 0);
        ST16(record + 8, 0);
        ST16(record + 0xA, 0);
        record += UNK2002230_RECORD_SIZE;
    }
}

/* clearToolkitUnk2002230RecordFields_81376E8(r10 = toolkit) -> nothing */
Next clearToolkitUnk2002230RecordFields_81376E8(void) {
    clear_toolkit_unk2002230_records(R10);
    RETURN_TO_CALLER();
}

/* ── timer_setNoTimeout_8137700 ── */
/* Timer value meaning "no timeout": 0x7F00 | 0xFF = 0x7FFF. */
#define TIMER_NO_TIMEOUT_VALUE 0x7FFF

/* Store the no-timeout value into the timer halfword at byte_20065B4. */
static void timer_set_no_timeout(void) {
    byte_20065B4 = TIMER_NO_TIMEOUT_VALUE;
}

/* timer_setNoTimeout_8137700(): no inputs, no outputs. */
Next timer_setNoTimeout_8137700(void) {
    timer_set_no_timeout();
    RETURN_TO_CALLER();
}

/* ── GiveFolder ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_isFolderSlotInUse_81377EC_result;
/* register form: generated wrapper: isFolderSlotInUse_81377EC has no typed C interface yet */
static inline call_isFolderSlotInUse_81377EC_result call_isFolderSlotInUse_81377EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(isFolderSlotInUse_81377EC);
    return (call_isFolderSlotInUse_81377EC_result){ R0 };
}

typedef struct { u32 r2, r4, r6, r7; } call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_result;
/* register form: generated wrapper: takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C has no typed C interface yet */
static inline call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_result call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(u32 r0) {
    R0 = r0;
    GUEST_CALL(takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C);
    return (call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_result){ R2, R4, R6, R7 };
}

typedef struct { u32 r0, r2, r4, r6, r7; } call_sub_8137790_result;
/* register form: generated wrapper: chipCycle_rotateSChipSlotsAndReapply_8137790 has no typed C interface yet */
static inline call_sub_8137790_result call_sub_8137790(u32 r4, u32 r7) {
    R4 = r4;
    R7 = r7;
    GUEST_CALL(chipCycle_rotateSChipSlotsAndReapply_8137790);
    return (call_sub_8137790_result){ R0, R2, R4, R6, R7 };
}

void load_record_into_slot(u32 src, u32 slot_index, u32 toolkit);
/* generated wrapper: sChip_loadRecordIntoSlot_8021AB4 calls its typed function load_record_into_slot directly (C values, no guest registers) */
static inline void call_sChip_loadRecordIntoSlot_8021AB4(u32 src, u32 slot_index) {
    load_record_into_slot(src, slot_index, A_eToolkit);
}

void fill_folder_name_window(u32 folderName);
/* generated wrapper: folder_fillNameWindow_804A1D0 calls its typed function fill_folder_name_window directly (C values, no guest registers) */
static inline void call_sub_804A1D0(u32 folderName) {
    fill_folder_name_window(folderName);
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0, R3 };
}

void copy_pet_navi_stats(void);
/* generated wrapper: pet_copyNaviStatsToCurrent_8120BE4 calls its typed function copy_pet_navi_stats directly (C values, no guest registers) */
static inline void call_pet_copyNaviStatsToCurrent_8120BE4(void) {
    copy_pet_navi_stats();
}

#define NO_FREE_FOLDER_SLOT     3     /* slot lookup result: every folder slot is taken */
#define FOLDER_REPLACE_CURSOR   5     /* byte in S2001c04: next slot to overwrite */
#define LAST_REPLACE_CURSOR     3
#define FIRST_EXTRA_FOLDER_ID   0x22

/* Give the player a folder: pick a folder slot, load the folder's chips into it,
 * and refresh the current navi stats when needed. */
static void give_folder(u32 folder_id, u32 toolkit) {
    u32 folder_data = LD32(A_FolderTable + (folder_id & 0xF) * 4);
    u32 slot = call_isFolderSlotInUse_81377EC(folder_id).r0;
    bool replacing_slot = false;

    /* No free slot: overwrite the one at the replace cursor. */
    if (slot == NO_FREE_FOLDER_SLOT) {
        replacing_slot = true;
        slot = LD8(LD32(toolkit + oToolkit_S2001c04_Ptr) + FOLDER_REPLACE_CURSOR);
    }

    call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(folder_id);

    if (call_sub_8137790(folder_data, folder_id).r0 == 0) {
        call_sChip_loadRecordIntoSlot_8021AB4(folder_data, slot);
        if ((s32)folder_id >= FIRST_EXTRA_FOLDER_ID)
            call_sub_804A1D0(folder_id & 0xF);
    }

    /* Advance the replace cursor, stopping at its last value. */
    if (replacing_slot) {
        u32 s2001c04 = LD32(toolkit + oToolkit_S2001c04_Ptr);
        s32 next_cursor = LD8(s2001c04 + FOLDER_REPLACE_CURSOR) + 1;
        if (next_cursor <= LAST_REPLACE_CURSOR)
            ST8(s2001c04 + FOLDER_REPLACE_CURSOR, next_cursor);
    }

    /* Copy the navi stats unless EVENT_163 is set and a non-zero PET navi is active. */
    if (call_TestEventFlagFromImmediate(EVENT_163 >> 8, EVENT_163 & 0xFF).z
        || call_GetCurPETNavi().r0 == 0)
        call_pet_copyNaviStatsToCurrent_8120BE4();
}

/* GiveFolder(r0 = folder id, r10 = toolkit); r4-r7 are preserved for the caller. */
Next GiveFolder(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    give_folder(R0, R10);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipCycle_rotateSChipSlotsAndReapply_8137790 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline void call_CopyWords_sub_8137790(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
}

void load_record_into_slot(u32 src, u32 slot_index, u32 toolkit_addr);
/* generated wrapper: sChip_loadRecordIntoSlot_8021AB4 calls its typed function load_record_into_slot directly (C values, no guest registers) */
static inline void call_sChip_loadRecordIntoSlot_8021AB4_sub_8137790(u32 src, u32 slot_index) {
    load_record_into_slot(src, slot_index, A_eToolkit);
}

typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsByte_result_sub_8137790;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_sub_8137790 call_GetCurPETNaviStatsByte_sub_8137790(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_sub_8137790){ R0, R3 };
}

typedef struct { u32 r2; } call_SetCurPETNaviStatsByte_result;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result call_SetCurPETNaviStatsByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result){ R2 };
}

/* chipCycle_rotateSChipSlotsAndReapply_8137790: rotates two saved PET state bytes. When the high nibble of the
 * newer byte is 1, it copies one chip record and re-applies PET stat 0x2D.
 * Returns 1 if the rotation ran, else 0. r4, r6 and r7 are restored to their
 * entry values, as the original's pop does. */

#define CHIP_RECORD_STRIDE 0x3C
#define PET_STAT_INDEX     0x2D

typedef struct {
    u32 result;
    u32 r4;
    u32 r6;
    u32 r7;
} ChipCycleResult;

static ChipCycleResult cycle_chip_record(u32 r4, u32 r6, u32 r7, u32 toolkit) {
    /* The original restores r4..r7 on exit, so they come back unchanged. */
    ChipCycleResult out = { 0, r4, r6, r7 };

    u32 state = LD8(A_byte_20018EE);
    if ((state >> 4) != 1)
        return out;
    out.result = 1;

    /* Shift the state bytes: the newer byte takes the older one's slot. */
    u32 previous = LD8(A_byte_20018ED);
    ST8(A_byte_20018ED, state);
    ST8(A_byte_20018EE, previous);

    /* Copy chip record 1 over record 2 in the toolkit's chip table. */
    u32 chip = LD32(toolkit + oToolkit_S_Chip_2002178_Ptr);
    call_CopyWords_sub_8137790(chip + 1 * CHIP_RECORD_STRIDE,
                   chip + 2 * CHIP_RECORD_STRIDE,
                   CHIP_RECORD_STRIDE);

    call_sChip_loadRecordIntoSlot_8021AB4_sub_8137790(r4, 1);

    /* If the PET stat reads back as 1, write it back as 2. */
    if (call_GetCurPETNaviStatsByte_sub_8137790(0, PET_STAT_INDEX).r0 == 1)
        call_SetCurPETNaviStatsByte(0, PET_STAT_INDEX, 2);

    return out;
}

/* Thin adapter: r0 = flag, r4/r6/r7 restored to their entry values. */
Next chipCycle_rotateSChipSlotsAndReapply_8137790(void) {
    ChipCycleResult res = cycle_chip_record(R4, R6, R7, R10);
    R0 = res.result;
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── isFolderSlotInUse_81377EC ── */
/* Result of scanning the folder slot table: the matching slot index (0..2, or 3
 * if none matched), plus the high nibble of the last byte read. */
typedef struct {
    u32 slotIndex;
    u32 lastNibble;
} FolderSlotScan;

#define FOLDER_SLOT_COUNT      3
#define FOLDER_SLOT_NOT_FOUND  3

/* Looks for a slot whose high nibble equals the high nibble of key. */
static FolderSlotScan scan_folder_slots(u32 key) {
    FolderSlotScan result;
    u32 keyNibble = key >> 4;
    u32 slot;
    u32 nibble = 0;

    for (slot = 0; slot < FOLDER_SLOT_COUNT; slot++) {
        nibble = unk_20018EC[slot] >> 4;
        if (keyNibble == nibble) {
            result.slotIndex = slot;
            result.lastNibble = nibble;
            return result;
        }
    }

    /* No match: the last byte read is from the final slot, so its nibble is still in nibble. */
    result.slotIndex = FOLDER_SLOT_NOT_FOUND;
    result.lastNibble = nibble;
    return result;
}

/* isFolderSlotInUse_81377EC(key) -> slot index, last nibble read */
Next isFolderSlotInUse_81377EC(void) {
    FolderSlotScan scan = scan_folder_slots(R0);
    R0 = scan.slotIndex;
    R2 = scan.lastNibble;
    RETURN_TO_CALLER();
}

/* ── clearChipGiftRecordAndTakeChipsSlot0_8137808 ── */
/* Size in bytes of the chip gift record at unk_20018EC. */
enum { CHIP_GIFT_RECORD_BYTES = 4 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByByte has no typed C interface yet */
static inline void call_ZeroFillByByte_clearChipGiftRecordAndTakeChipsSlot0_8137808(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByByte);
}

/* The summary does not yet say what the two results hold, so they keep neutral names. */
typedef struct { u32 ResultA, ResultB; } call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_result_clearChipGiftRecordAndTakeChipsSlot0_8137808;
/* register form: generated wrapper: takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C has no typed C interface yet */
static inline call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_result_clearChipGiftRecordAndTakeChipsSlot0_8137808 call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_clearChipGiftRecordAndTakeChipsSlot0_8137808(u32 r0) {
    R0 = r0;
    GUEST_CALL(takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C);
    return (call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_result_clearChipGiftRecordAndTakeChipsSlot0_8137808){ R6, R7 };
}

/* clearChipGiftRecordAndTakeChipsSlot0_8137808 (0x08137808):
 * Zero the chip gift record at unk_20018EC, then run the
 * chip-take routine with argument 0. The callee's results are
 * left in place as the original leaves them; r4 is restored by the
 * original's pop, so it is not written here. */
static void clear_chip_gift_record_and_take_slot0(void) {
    call_ZeroFillByByte_clearChipGiftRecordAndTakeChipsSlot0_8137808(A_unk_20018EC, CHIP_GIFT_RECORD_BYTES);
    call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_clearChipGiftRecordAndTakeChipsSlot0_8137808(0);
}

/* Entry point: no arguments, no results written by this adapter. */
Next clearChipGiftRecordAndTakeChipsSlot0_8137808(void) {
    clear_chip_gift_record_and_take_slot0();
    RETURN_TO_CALLER();
}

/* ── takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_isFolderSlotInUse_81377EC_result_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C;
/* register form: generated wrapper: isFolderSlotInUse_81377EC has no typed C interface yet */
static inline call_isFolderSlotInUse_81377EC_result_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C call_isFolderSlotInUse_81377EC_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(u32 r0) {
    R0 = r0;
    GUEST_CALL(isFolderSlotInUse_81377EC);
    return (call_isFolderSlotInUse_81377EC_result_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C){ R0, R2 };
}

typedef struct { u32 r0, r1; } call_split9BitsFromBitfield_8021AE0_result;
/* register form: generated wrapper: split9BitsFromBitfield_8021AE0 has no typed C interface yet */
static inline call_split9BitsFromBitfield_8021AE0_result call_split9BitsFromBitfield_8021AE0(u32 r0) {
    R0 = r0;
    GUEST_CALL(split9BitsFromBitfield_8021AE0);
    return (call_split9BitsFromBitfield_8021AE0_result){ R0, R1 };
}

typedef struct { u32 r2, r3, r4, r7; } call_TakeChips_result;
/* register form: generated wrapper: TakeChips has no typed C interface yet */
static inline call_TakeChips_result call_TakeChips(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TakeChips);
    return (call_TakeChips_result){ R2, R3, R4, R7 };
}

static void give_folder_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(u32 folderId) {
    enum { FOLDER_BYTES = 0x3C };
    u32 slot = call_isFolderSlotInUse_81377EC_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(folderId).r0;

    if (slot == 3) {
        /* Use the selected folder slot. */
        u32 folderState = LD32(A_eToolkit + oToolkit_S2001c04_Ptr);
        slot = LD8(folderState + 5);
    } else if ((folderId >> 4) == 2) {
        /* Take one copy of each chip in the existing folder. */
        u32 folders = LD32(A_eToolkit + oToolkit_S_Chip_2002178_Ptr);
        u32 folder = folders + slot * FOLDER_BYTES;

        for (u32 offset = 0; offset < FOLDER_BYTES; offset += 2) {
            call_split9BitsFromBitfield_8021AE0_result chip =
                call_split9BitsFromBitfield_8021AE0(LD16(folder + offset));
            call_TakeChips(chip.r0, chip.r1, 1);
        }
    }

    ST8(A_unk_20018EC + slot, folderId);
}

Next takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    give_folder_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(R0);
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerCurState_8137884 ── */
/* battle_getPlayerCurState_8137884: returns the current state byte for the player
 * at the given index, read from the player state table.
 * Result is zero-extended to 32 bits. */
u32 battle_getPlayerCurState(u32 playerIndex) {
    return (u32)unk_20018EC[playerIndex];
}

/* battle_getPlayerCurState_8137884(r0 = player index) -> r0 */
Next battle_getPlayerCurState_8137884(void) {
    R0 = battle_getPlayerCurState(R0);
    RETURN_TO_CALLER();
}

/* ── game_clearSceneStructAndSetMode_8138294 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_unk_2011CE0(void);
/* generated wrapper: scene_getStateBlockPtr_8138750 calls its typed function get_unk_2011CE0 directly (C values, no guest registers) */
static inline u32 call_sub_8138750_sub_8138294(void) {
    return get_unk_2011CE0();
}

typedef struct { u32 r2; bool c, v; } call_ZeroFillByWord_result_sub_8138294;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_sub_8138294 call_ZeroFillByWord_sub_8138294(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_sub_8138294){ R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CLEARED_STATE_SIZE = 0x24,
    NEXT_MAIN_JUMPTABLE_INDEX = 0x38,
};

/* Clear the 0x24-byte block returned by scene_getStateBlockPtr_8138750, then move the main
 * jumptable on to entry 0x38. */
void clear_state_and_advance(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    u32 block = call_sub_8138750_sub_8138294();
    call_ZeroFillByWord_sub_8138294(block, CLEARED_STATE_SIZE);

    u32 jumptableIndexPtr = toolkit->MainJumptableIndexPtr;
    ST8(jumptableIndexPtr, NEXT_MAIN_JUMPTABLE_INDEX);
}

/* game_clearSceneStructAndSetMode_8138294(r10 = toolkit) -> r2 as left by ZeroFillByWord */
Next game_clearSceneStructAndSetMode_8138294(void) {
    clear_state_and_advance(R10);
    RETURN_TO_CALLER();
}

/* ── cb_81382AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_unk_2011CE0(void);
/* generated wrapper: scene_getStateBlockPtr_8138750 calls its typed function get_unk_2011CE0 directly (C values, no guest registers) */
static inline u32 call_sub_8138750(void) {
    return get_unk_2011CE0();
}

/* register form: the mode handlers are reached through a jump table and take the
 * scene state pointer in r5, which they (and this function's caller) see afterwards.
 * The mode byte and the table entry are read here, right before the jump, because
 * neither has a struct type in the headers (no struct: scene state block, first byte
 * is the mode, already scaled: 0, 4 or 8; and the mode handler jump table). */
static void call_credits_mode_handler(u32 scene_state) {
    u32 mode_offset = LD8(scene_state);
    u32 handler = LD32(A_JumpTable81382C4 + mode_offset);

    R0 = handler;
    R1 = mode_offset;
    R5 = scene_state;
    GUEST_CALL_ADDR(handler);
}

/* Run one step of the credits scene according to its current mode. */
static void run_credits_scene_mode(void) {
    u32 scene_state = call_sub_8138750();

    call_credits_mode_handler(scene_state);
}

/* cb_81382AC: credits scene callback */
Next cb_81382AC(void) {
    run_credits_scene_mode();
    RETURN_TO_CALLER();
}

/* ── playCreditsScene_81382D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_zeroFillVRAM_result_playCreditsScene_81382D0;
/* register form: generated wrapper: zeroFillVRAM has no typed C interface yet */
static inline call_zeroFillVRAM_result_playCreditsScene_81382D0 call_zeroFillVRAM_playCreditsScene_81382D0(void) {
    GUEST_CALL(zeroFillVRAM);
    return (call_zeroFillVRAM_result_playCreditsScene_81382D0){ R2, R3 };
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_playCreditsScene_81382D0(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(u32 toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_playCreditsScene_81382D0(void) {
    zero_fill_bg_tile_id_blocks(A_eToolkit);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_ow_initCreditsOverworld_result;
/* register form: generated wrapper: ow_initCreditsOverworld has no typed C interface yet */
static inline call_ow_initCreditsOverworld_result call_ow_initCreditsOverworld(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ow_initCreditsOverworld);
    return (call_ow_initCreditsOverworld_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 reset_render_info_control(u32 toolkit);
/* generated wrapper: sub_8138758 calls its typed function reset_render_info_control directly (C values, no guest registers) */
static inline u32 call_sub_8138758_playCreditsScene_81382D0(void) {
    return reset_render_info_control(A_eToolkit);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result_playCreditsScene_81382D0;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_playCreditsScene_81382D0 call_battle_resetEStructRecords_8046664_playCreditsScene_81382D0(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_playCreditsScene_81382D0){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_sub_8138768_result;
/* register form: generated wrapper: sub_8138768 has no typed C interface yet */
static inline call_sub_8138768_result call_sub_8138768(void) {
    GUEST_CALL(sub_8138768);
    return (call_sub_8138768_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r3; } call_sub_8000E28_result;
/* register form: generated wrapper: sub_8000E28 has no typed C interface yet */
static inline call_sub_8000E28_result call_sub_8000E28(void) {
    GUEST_CALL(sub_8000E28);
    return (call_sub_8000E28_result){ R0, R3 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_countEventFlagChips_81207F8_result_playCreditsScene_81382D0;
/* register form: generated wrapper: countEventFlagChips_81207F8 has no typed C interface yet */
static inline call_countEventFlagChips_81207F8_result_playCreditsScene_81382D0 call_countEventFlagChips_81207F8_playCreditsScene_81382D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(countEventFlagChips_81207F8);
    return (call_countEventFlagChips_81207F8_result_playCreditsScene_81382D0){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlayMusic_result_playCreditsScene_81382D0;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_playCreditsScene_81382D0 call_PlayMusic_playCreditsScene_81382D0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_playCreditsScene_81382D0){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the six 16-bit counters at +0x10..+0x1A of the overworld block. */
static void clear_credits_counters(u32 block) {
    for (u32 off = 0x10; off <= 0x1A; off += 2)
        ST16(block + off, 0);
}

/* Set up the credits scene. `scene` is the scene state block (r5 in the original).
 * Each callee returns r5, so it is threaded through the calls that return it. */
static void init_credits_scene(u32 scene, u32 r6, u32 r7) {
    call_zeroFillVRAM_playCreditsScene_81382D0();
    call_ZeroFill_byte_3001960_playCreditsScene_81382D0();
    call_ZeroFillGFX30025c0_playCreditsScene_81382D0();

    call_ow_initCreditsOverworld_result ow = call_ow_initCreditsOverworld(scene, r6, r7);
    scene = ow.r5;

    clear_credits_counters(call_sub_8138758_playCreditsScene_81382D0());

    call_battle_resetEStructRecords_8046664_result_playCreditsScene_81382D0 reset = call_battle_resetEStructRecords_8046664_playCreditsScene_81382D0();
    scene = reset.r5;

    call_sub_8138768_result sub = call_sub_8138768();
    scene = sub.r5;

    call_sub_8000E28_result e28 = call_sub_8000E28();
    s32 total = (s32)e28.r0;
    ST32(scene + 0x20, (u32)total);

    /* Two signed divisions (the BIOS Div): the quotient by 0x34BC0 goes to +0xA,
     * and the remainder divided by 0xE10 goes to +0xB. C truncation matches Div. */
    ST8(scene + 0xA, (u8)(total / 0x34BC0));
    ST8(scene + 0xB, (u8)((total % 0x34BC0) / 0xE10));

    /* Count the event flag chips in each of the three groups. */
    call_countEventFlagChips_81207F8_result_playCreditsScene_81382D0 chips0 = call_countEventFlagChips_81207F8_playCreditsScene_81382D0(0);
    scene = chips0.r5;
    ST16(scene + 0xE, (u16)chips0.r0);

    call_countEventFlagChips_81207F8_result_playCreditsScene_81382D0 chips1 = call_countEventFlagChips_81207F8_playCreditsScene_81382D0(1);
    scene = chips1.r5;
    ST16(scene + 0x10, (u16)chips1.r0);

    call_countEventFlagChips_81207F8_result_playCreditsScene_81382D0 chips2 = call_countEventFlagChips_81207F8_playCreditsScene_81382D0(2);
    scene = chips2.r5;
    ST16(scene + 0x12, (u16)chips2.r0);

    /* PlayMusic also takes r2 as it was left by the last count call. */
    call_PlayMusic_result_playCreditsScene_81382D0 music = call_PlayMusic_playCreditsScene_81382D0(SONG_CREDITS, chips2.r2);
    scene = music.r5;

    ST16(scene + 4, 0x78);
    ST8(scene, 4);
    ST8(scene + 1, 0);
}

/* playCreditsScene_81382D0: thin adapter. Registers in and out are handled by the wrappers. */
Next playCreditsScene_81382D0(void) {
    init_credits_scene(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── game_runModeHandlersAndFrameTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_game_runModeHandlersAndFrameTick;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_game_runModeHandlersAndFrameTick call_entity_runAllUpdateHandlers_80465BC_game_runModeHandlersAndFrameTick(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_game_runModeHandlersAndFrameTick){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_game_runModeHandlersAndFrameTick;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_game_runModeHandlersAndFrameTick call_battle_updateEStructSprites_80465F8_game_runModeHandlersAndFrameTick(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_game_runModeHandlersAndFrameTick){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r8, r9, r10, r11, r12; } call_ow_perFrameUpdateAndRender_result;
/* register form: generated wrapper: ow_perFrameUpdateAndRender has no typed C interface yet */
static inline call_ow_perFrameUpdateAndRender_result call_ow_perFrameUpdateAndRender(u32 r2, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ow_perFrameUpdateAndRender);
    return (call_ow_perFrameUpdateAndRender_result){ R4, R5, R6, R8, R9, R10, R11, R12 };
}

/* Calls one mode handler. r0 = handler address, r1 = state index, as the original sets them. */
static void call_mode_handler_game_runModeHandlersAndFrameTick(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Runs the mode handler selected by the state byte at +1, repeating while the byte at +0
 * is 4 and the step counter has not run out. Then runs the entity update, sprite update
 * and overworld render. */
/* register form: the step counter is guest r7, which a mode handler may change, so it is
 * read back from R7 after every call, as the original does. The original pushes and pops
 * r7, so the entry value is saved and restored here. */
static void run_mode_handler_steps(u32 record) {
    u32 saved_r7 = R7;

    /* Counter starts at 0x10 when the byte at +9 is set, otherwise 1. */
    R7 = (LD8(record + 9) != 0) ? 0x10 : 1;

    for (;;) {
        u32 state = LD8(record + 1);
        call_mode_handler_game_runModeHandlersAndFrameTick(LD32(A_off_813837C + state), state);

        if (LD8(record) != 4)
            break;

        R7 -= 1;
        if (R7 == 0)
            break;
    }

    call_entity_runAllUpdateHandlers_80465BC_game_runModeHandlersAndFrameTick();
    call_battle_updateEStructSprites_80465F8_game_runModeHandlersAndFrameTick();
    call_ow_perFrameUpdateAndRender(R2, R8, R9, R11, R12);

    R7 = saved_r7;
}

/* game_runModeHandlersAndFrameTick: 08138348-08138376 THUMB, bn6f asm36.s:17998
 * The callees leave their results in the guest registers; the adapter writes no outputs. */
Next game_runModeHandlersAndFrameTick(void) {
    run_mode_handler_steps(R5);
    RETURN_TO_CALLER();
}

/* ── t4_delayedScreenScrollFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_t4_delayedScreenScrollFade;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_t4_delayedScreenScrollFade call_SetScreenFade_t4_delayedScreenScrollFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_t4_delayedScreenScrollFade){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Screen-fade hold timer: a u16 countdown at state+4. While it stays positive
 * after the decrement, nothing else happens. When it runs out, program the
 * render info registers, start the screen fade, clear the timer, and set the
 * state byte at +1 to 4. */
#define SCREEN_FADE_RENDER_CTRL   0x1240   /* render info +0 */
#define SCREEN_FADE_RENDER_BLEND  0x1D00   /* render info +6 */
#define SCREEN_FADE_RENDER_LEVEL  0x1E89   /* render info +8 */
#define SCREEN_FADE_STATE_DONE    4

static void tick_delayed_screen_fade(u32 state) {
    s32 timer = (s32)LD16(state + 4) - 1;
    ST16(state + 4, (u16)timer);
    if (timer > 0)
        return;

    RenderInfo *render = eToolkit.RenderInfoPtr;
    render->LCDControl = SCREEN_FADE_RENDER_CTRL;
    ST16((u32)(uintptr_t)render + 6, SCREEN_FADE_RENDER_BLEND);
    ST16((u32)(uintptr_t)render + 8, SCREEN_FADE_RENDER_LEVEL);

    call_SetScreenFade_t4_delayedScreenScrollFade(8, 4);

    ST16(state + 4, 0);
    ST8(state + 1, SCREEN_FADE_STATE_DONE);
}

/* t4_delayedScreenScrollFade(r5 = state) -> r2 r5 (r5 unchanged) */
Next t4_delayedScreenScrollFade(void) {
    tick_delayed_screen_fade(R5);
    RETURN_TO_CALLER();
}

/* ── startFadeState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_startFadeState;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_startFadeState call_IsScreenFadeActive_startFadeState(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_startFadeState){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_startFadeState;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_startFadeState call_SetScreenFade_startFadeState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_startFadeState){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the screen fade-in script on the fade object at fade_state (r5),
 * unless the wrapper's Z flag from IsScreenFadeActive is set. */
static void start_fade_state(u32 fade_state) {
    if (call_IsScreenFadeActive_startFadeState().z)
        return;

    call_SetScreenFade_startFadeState(0x80, 0xFF);
    ST32(fade_state + 0x18, A_screenFadeScriptPrimary_8138944);  /* script pointer */
    ST32(fade_state + 0x1C, A_byte_8138B90);                     /* script data */
    ST8(fade_state + 0x0C, 0);
    ST8(fade_state + 0x01, 8);
    ST8(fade_state + 0x02, 0);
}

/* startFadeState: r5 = fade object -> (r2 r5 as left by the callees) */
Next startFadeState(void) {
    start_fade_state(R5);
    RETURN_TO_CALLER();
}

/* ── game_dispatchStepThenSubstep_81383F4 ── */
/* game_dispatchStepThenSubstep_81383F4 (081383F4): runs the step handler and then the
 * substep handler for the object in r5. Each handler is looked up in a jump table, using
 * a byte offset read from the object: the step table is indexed by byte +2, the substep
 * table by byte +3. The table entries hold the handler addresses, and the offset is
 * also passed to the handler in r1. */

/* Calls the guest handler at `entry` with r1 = `offset`, as `mov lr, pc; bx r0` does.
 * The original keeps r5 across the call, so the object pointer stays valid. */
static void call_table_entry(u32 entry, u32 offset) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(entry);
}

static void dispatch_step_then_substep(u32 object) {
    /* Step handler: table at A_off_8138410, byte offset from object+2. */
    u32 step_offset = LD8(object + 2);
    call_table_entry(off_8138410[step_offset / sizeof(*off_8138410)], step_offset);

    /* Substep handler: table at A_off_8138420, byte offset from object+3.
     * The object pointer is read from the parameter after the first call. */
    u32 substep_offset = LD8(object + 3);
    call_table_entry(off_8138420[substep_offset / sizeof(*off_8138420)], substep_offset);
}

/* Thin adapter: r5 is the object pointer; the handlers' register results are left as
 * the wrappers return them. */
Next game_dispatchStepThenSubstep_81383F4(void) {
    dispatch_step_then_substep(R5);
    RETURN_TO_CALLER();
}

/* ── game_dispatchSequenceOpcodes_813842C ── */
/* Call one opcode handler through its code address, with the registers the
 * original leaves set at the call: r0 = handler, r1 = table base, r3 = script pointer.
 * Returns the handler's R0. */
static u32 call_opcode_handler(u32 handler, u32 table, u32 scriptPtr) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    R3 = scriptPtr;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run sequence opcodes for the object until a handler returns nonzero.
 * The script pointer is at object+0x18; the opcode byte is already a byte offset
 * into the handler table. A handler that returns 0 means "keep going". */
static void dispatch_sequence_opcodes(u32 object) {
    u32 result;
    do {
        u32 scriptPtr = LD32(object + 0x18);
        u32 opcode = LD8(scriptPtr);
        u32 table = A_off_8138444;
        u32 handler = LD32(table + opcode);
        result = call_opcode_handler(handler, table, scriptPtr);
    } while (result == 0);
}

Next game_dispatchSequenceOpcodes_813842C(void) {
    dispatch_sequence_opcodes(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_advanceAnimFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r8, r9, r10, r11, r12; } call_sub_8045FC6_result;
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
    return (call_sub_8045FC6_result){ R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_sprite_queueSheetGfxUpload_result;
/* register form: generated wrapper: sprite_queueSheetGfxUpload has no typed C interface yet */
static inline call_sprite_queueSheetGfxUpload_result call_sprite_queueSheetGfxUpload(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_queueSheetGfxUpload);
    return (call_sprite_queueSheetGfxUpload_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_bg_copyTilesetStrip_result;
/* register form: generated wrapper: bg_copyTilesetStrip has no typed C interface yet */
static inline call_bg_copyTilesetStrip_result call_bg_copyTilesetStrip(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(bg_copyTilesetStrip);
    return (call_bg_copyTilesetStrip_result){ R2, R3, R4, R5, R6, R7 };
}

/* register form: the original's `pop {r0-r7}` puts the entry values of r0-r7 back after
 * sub_8045FC6 has used them as arguments; C cannot express writing guest registers. */
static void restore_entry_regs(u32 r0, u32 r1, u32 r2, u32 r3,
                               u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
}

/* Decompress the current animation frame's graphics, queue the sprite sheet upload and
 * copy the tileset strip, then advance the sprite's frame counter (wraps at 16) and
 * point it at the next animation entry (current entry + 4).
 * Always returns 0 (r0). */
static u32 sprite_advance_anim_frame(u32 r0, u32 r1, u32 r2, u32 animEntry,
                                     u32 r4, u32 sprite, u32 r6, u32 r7) {
    /* Decompress the frame (frame index = second byte of the animation entry). */
    call_sub_8045FC6(A_byte_2017A00,
                     LD8(animEntry + 1),
                     A_eDecompBuffer2013A00,
                     A_eDecompBuffer2014A00,
                     0xC,
                     1,
                     A_byte_86ACD60,
                     A_unk_2014000);

    /* The original pops r0-r7 here, restoring the entry values. */
    restore_entry_regs(r0, r1, r2, animEntry, r4, sprite, r6, r7);

    /* Queue the sheet's graphics upload, then copy the tileset strip. */
    call_sprite_queueSheetGfxUpload_result queued = call_sprite_queueSheetGfxUpload(sprite);
    call_bg_copyTilesetStrip_result strip = call_bg_copyTilesetStrip(queued.r3, queued.r5);

    u32 obj = strip.r5;

    /* Advance the frame counter, wrapping at 16. */
    ST8(obj + 0xD, (LD8(obj + 0xD) + 1) & 0xF);

    /* Point the sprite at the next animation entry. */
    ST32(obj + 0x18, strip.r3 + 4);

    return 0;
}

/* sprite_advanceAnimFrame(r3 = animation entry, r5 = sprite) -> r0 = 0 */
Next sprite_advanceAnimFrame(void) {
    R0 = sprite_advance_anim_frame(R0, R1, R2, R3, R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sprite_queueSheetGfxUpload ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline void call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* Upload one sheet's graphics to VRAM. Each sheet slot is 0x600 bytes, and the
 * slot index is the byte at offset 0xD of the sheet structure in r5. The data is
 * copied from the shared decompression buffer to VRAM at base + index * 0x600. */
#define VRAM_BASE           0x6000000
#define SHEET_GFX_BYTES     0x600
#define SHEET_INDEX_OFFSET  0xD

static void queue_sheet_gfx_upload(u32 sheet) {
    u32 slot = (u32)LD8(sheet + SHEET_INDEX_OFFSET);
    u32 vram_dest = VRAM_BASE + slot * SHEET_GFX_BYTES;

    call_QueueEightWordAlignedGFXTransfer(A_eDecompBuffer2014A00, vram_dest, SHEET_GFX_BYTES);
}

/* sprite_queueSheetGfxUpload(r5 = sheet) -> r3-r7 preserved.
 * The original pushes and pops r3, so r3 is restored after the transfer call
 * (the callee's wrapper changes it). */
Next sprite_queueSheetGfxUpload(void) {
    u32 saved_r3 = R3;
    queue_sheet_gfx_upload(R5);
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── game_startBgScrollYFromScript_81384E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_game_stepBgScrollYWithTimer_81385BC_result;
/* register form: generated wrapper: game_stepBgScrollYWithTimer_81385BC has no typed C interface yet */
static inline call_game_stepBgScrollYWithTimer_81385BC_result call_game_stepBgScrollYWithTimer_81385BC(u32 r5) {
    R5 = r5;
    GUEST_CALL(game_stepBgScrollYWithTimer_81385BC);
    return (call_game_stepBgScrollYWithTimer_81385BC_result){ R2, R3, R4, R5, R6, R7 };
}

/* Start a vertical background scroll step from a script command.
 * `command` points at the command bytes; byte 1 is the timer length in units of 0x40 frames-fraction.
 * Stores the timer, switches the scroll object to state 4 and runs the first step right away.
 * Then saves the position of the next command and returns 1. */
static u32 start_bg_scroll_y_with_timer(u32 command, u32 scroll) {
    u32 duration = LD8(command + 1);

    ST16(scroll + 4, duration * 0x40);
    ST8(scroll + 2, 4);

    /* the step routine leaves its own r3; the saved pointer is 2 bytes past that */
    call_game_stepBgScrollYWithTimer_81385BC_result step =
        call_game_stepBgScrollYWithTimer_81385BC(scroll);
    ST32(scroll + 0x18, step.r3 + 2);

    return 1;
}

/* game_startBgScrollYFromScript_81384E0(r3 = command pointer, r5 = scroll object) -> r0 = 1 */
Next game_startBgScrollYFromScript_81384E0(void) {
    R0 = start_bg_scroll_y_with_timer(R3, R5);
    RETURN_TO_CALLER();
}

/* ── sub_81384FC ── */
/* Call loc_81385F0 with the script position in r3 and the object in r5.
 * (register form: no generated wrapper covers this call) */
static void call_loc_81385F0_helper(u32 script, u32 obj) {
    R3 = script;
    R5 = obj;
    GUEST_CALL(loc_81385F0);
}

/* Script command with a one-byte argument: store the argument at obj+4, switch
 * the object to mode 8, run loc_81385F0, then save the position of the next
 * command (this one is 2 bytes long). Always returns 1. */
static u32 start_script_command(u32 script, u32 obj) {
    u8 argument = LD8(script + 1);

    ST16(obj + 4, argument);
    ST8(obj + 2, 8);
    call_loc_81385F0_helper(script, obj);

    ST32(obj + 0x18, script + 2);
    return 1;
}

/* sub_81384FC(r3 = script position, r5 = object) -> r0 */
Next sub_81384FC(void) {
    R0 = start_script_command(R3, R5);
    RETURN_TO_CALLER();
}

/* ── object_clearType25AndAdvance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_object_freeAllOfType25_result;
/* register form: generated wrapper: object_freeAllOfType25 has no typed C interface yet */
static inline call_object_freeAllOfType25_result call_object_freeAllOfType25(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_freeAllOfType25);
    return (call_object_freeAllOfType25_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Offsets in the controlling structure (r5) */
#define CLEAR25_STATE_OFFSET   0x01
#define CLEAR25_RESULT_OFFSET  0x18
#define CLEAR25_NEXT_STATE     0x0C

/* Move the controller to state 0xC, free every type 25 object, then record the
 * callee's r3 result plus one in the controller. Always returns 1.
 * r4, r6 and r7 are only handed through to the free routine. */
static u32 clear_type25_and_advance(u32 r4, u32 controller, u32 r6, u32 r7) {
    ST8(controller + CLEAR25_STATE_OFFSET, CLEAR25_NEXT_STATE);

    call_object_freeAllOfType25_result freed =
        call_object_freeAllOfType25(r4, controller, r6, r7);

    ST32(freed.r5 + CLEAR25_RESULT_OFFSET, freed.r3 + 1);
    return 1;
}

/* object_clearType25AndAdvance(r4, r5 = controller, r6, r7) -> r0 = 1 */
Next object_clearType25AndAdvance(void) {
    R0 = clear_type25_and_advance(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_8138528 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_copyBgTileBand_result;
/* register form: generated wrapper: copyBgTileBand has no typed C interface yet */
static inline call_copyBgTileBand_result call_copyBgTileBand(u32 r5) {
    R5 = r5;
    GUEST_CALL(copyBgTileBand);
    return (call_copyBgTileBand_result){ R2, R3, R4, R5, R6, R7 };
}

/* Offsets in the work struct pointed to by r5 (names inferred from use here). */
#define WORK_STEP        0x08   /* u8: step/state of the routine */
#define WORK_NEXT_VALUE  0x18   /* u32: one past the value left by the tile copy */

/* Copy one band of background tiles, record the position following it and
 * move the routine to step 1. Always returns 0. */
static u32 copy_tile_band_and_advance(u32 work) {
    u32 last = call_copyBgTileBand(work).r3;

    ST32(work + WORK_NEXT_VALUE, last + 1);
    ST8(work + WORK_STEP, 1);
    return 0;
}

/* sub_8138528(r5 = work struct) -> r0 = 0; r2, r4-r7 as copyBgTileBand leaves them */
Next sub_8138528(void) {
    R0 = copy_tile_band_and_advance(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_loadFrameParamsAndAdvance_813853C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sprite_advanceAnimFrame_result;
/* register form: generated wrapper: sprite_advanceAnimFrame has no typed C interface yet */
static inline call_sprite_advanceAnimFrame_result call_sprite_advanceAnimFrame(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sprite_advanceAnimFrame);
    return (call_sprite_advanceAnimFrame_result){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Publish the object's bytes at +0xA and +0xB as two words in the toolkit's
 * unk200a220 block, then step the sprite animation by one frame.
 * r1 and r3 are only forwarded to sprite_advanceAnimFrame. The registers it
 * leaves behind are this function's results. */
static void publish_params_and_animate(u32 r1, u32 r3, u32 object, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S200A220 *block = toolkit->Unk200a220_Ptr;
    u32 first = LD8(object + 0xA);
    u32 second;

    block->Unk_08 = first;
    second = LD8(object + 0xB);
    block->Unk_0c = second;

    /* r0 and r2 still hold the second byte and the block pointer at the call */
    call_sprite_advanceAnimFrame(second, r1, (u32)(uintptr_t)block, r3, object);
}

/* sprite_loadFrameParamsAndAdvance_813853C(r1, r3, r5 = object, r10 = toolkit) */
Next sprite_loadFrameParamsAndAdvance_813853C(void) {
    publish_params_and_animate(R1, R3, R5, R10);
    RETURN_TO_CALLER();
}

/* ── sprite_copyHalfwordAndAdvanceAnim_8138550 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sprite_advanceAnimFrame_result_sub_8138550;
/* register form: generated wrapper: sprite_advanceAnimFrame has no typed C interface yet */
static inline call_sprite_advanceAnimFrame_result_sub_8138550 call_sprite_advanceAnimFrame_sub_8138550(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sprite_advanceAnimFrame);
    return (call_sprite_advanceAnimFrame_result_sub_8138550){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Publish the object's halfword at +0xE to word 8 of the toolkit's 0x200A220 block,
 * then advance the object's sprite animation by one frame.
 * The published value and the block pointer are still in r0/r2 when the animation
 * routine is entered, so they are passed on to it. */
static void publish_value_and_advance_anim(u32 toolkit_addr, u32 object, u32 r1, u32 r3) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S200A220 *block = toolkit->Unk200a220_Ptr;
    u32 value = LD16(object + 0xE);

    block->Unk_08 = value;
    call_sprite_advanceAnimFrame_sub_8138550(value, r1, (u32)(uintptr_t)block, r3, object);
}

/* sprite_copyHalfwordAndAdvanceAnim_8138550(r5 = object, r10 = toolkit; r1, r3 passed through to the animation routine)
 * Output registers are whatever sprite_advanceAnimFrame leaves in them. */
Next sprite_copyHalfwordAndAdvanceAnim_8138550(void) {
    publish_value_and_advance_anim(R10, R5, R1, R3);
    RETURN_TO_CALLER();
}

/* ── sprite_copyHalfwordAndAdvanceAnim_8138560 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sprite_advanceAnimFrame_result_sub_8138560;
/* register form: generated wrapper: sprite_advanceAnimFrame has no typed C interface yet */
static inline call_sprite_advanceAnimFrame_result_sub_8138560 call_sprite_advanceAnimFrame_sub_8138560(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sprite_advanceAnimFrame);
    return (call_sprite_advanceAnimFrame_result_sub_8138560){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Publish the object's current animation halfword (object +0x10) to the
 * Unk200a220 work area (+8), then advance its sprite animation by one frame.
 * The callee's output registers are left as it returns them. */
static void record_anim_and_advance_sprite(u32 toolkit_addr, u32 r1, u32 r3, u32 object) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S200A220 *work = toolkit->Unk200a220_Ptr;
    u32 anim = LD16(object + 0x10);

    work->Unk_08 = anim;
    call_sprite_advanceAnimFrame_sub_8138560(anim, r1, (u32)(uintptr_t)work, r3, object);
}

/* sprite_copyHalfwordAndAdvanceAnim_8138560(r5 = object, r10 = toolkit; r1, r3 passed on to sprite_advanceAnimFrame) */
Next sprite_copyHalfwordAndAdvanceAnim_8138560(void) {
    record_anim_and_advance_sprite(R10, R1, R3, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_copyHalfwordAndAdvanceAnim_8138570 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sprite_advanceAnimFrame_result_sub_8138570;
/* register form: generated wrapper: sprite_advanceAnimFrame has no typed C interface yet */
static inline call_sprite_advanceAnimFrame_result_sub_8138570 call_sprite_advanceAnimFrame_sub_8138570(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sprite_advanceAnimFrame);
    return (call_sprite_advanceAnimFrame_result_sub_8138570){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Copy the object's halfword at +0x12 into word 8 of the toolkit's
 * Unk200a220 block, then advance the object's sprite animation by one frame.
 * The callee's results are left in the registers for the caller. */
static void publish_and_advance_anim(u32 r1, u32 r3, u32 object, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    S200A220 *unk_block = toolkit->Unk200a220_Ptr;
    u32 value = LD16(object + 0x12);

    unk_block->Unk_08 = value;
    call_sprite_advanceAnimFrame_sub_8138570(value, r1, (u32)(uintptr_t)unk_block, r3, object);
}

/* sprite_copyHalfwordAndAdvanceAnim_8138570(r1, r3, r5 = object, r10 = toolkit) */
Next sprite_copyHalfwordAndAdvanceAnim_8138570(void) {
    publish_and_advance_anim(R1, R3, R5, R10);
    RETURN_TO_CALLER();
}

/* ── scriptCmdFadeScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_scriptCmdFadeScreen;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_scriptCmdFadeScreen call_SetScreenFade_scriptCmdFadeScreen(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_scriptCmdFadeScreen){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset in the script state (r5) of the pointer to the next script command */
#define SCRIPT_CMD_PTR 0x18

/* Script command: start a screen fade.
 * Format: [opcode][fade speed], 2 bytes. The fade type is always 0xC.
 * Returns 0. */
static u32 run_fade_screen_command(u32 script_state, u32 cmd) {
    u32 fade_speed = LD8(cmd + 1);

    /* advance past this command before starting the fade */
    ST32(script_state + SCRIPT_CMD_PTR, cmd + 2);
    call_SetScreenFade_scriptCmdFadeScreen(0xC, fade_speed);
    return 0;
}

/* scriptCmdFadeScreen(r5 = script state, r3 = current command) -> r0 = 0 */
Next scriptCmdFadeScreen(void) {
    R0 = run_fade_screen_command(R5, R3);
    RETURN_TO_CALLER();
}

/* ── sub_8138598 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_8138598;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8138598 call_SetScreenFade_sub_8138598(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8138598){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fade type passed to SetScreenFade by this script command. */
#define SCRIPT_FADE_TYPE 8

/* Offset in the script state (r5) where the script cursor is saved. */
#define SCRIPT_CURSOR_OFFSET 0x18

/* Script command, 2 bytes: [opcode, fade speed].
 * Saves the cursor past the command, then starts the screen fade.
 * Always returns 0. */
static u32 script_cmd_start_fade(u32 cursor, u32 script_state) {
    u8 fade_speed = LD8(cursor + 1);

    ST32(script_state + SCRIPT_CURSOR_OFFSET, cursor + 2);
    call_SetScreenFade_sub_8138598(SCRIPT_FADE_TYPE, fade_speed);
    return 0;
}

/* sub_8138598(r3 = script cursor, r5 = script state) -> r0 = 0
 * r2 and r5 are left as SetScreenFade leaves them. */
Next sub_8138598(void) {
    R0 = script_cmd_start_fade(R3, R5);
    RETURN_TO_CALLER();
}

/* ── sub_81385AC ── */
/* Offsets within the r5 object that this script command updates. */
enum {
    SCRIPT_STATE_ARG    = 0x09, /* u8: the command's one-byte argument */
    SCRIPT_STATE_CURSOR = 0x18, /* u32: address of the next script byte */
};

/* Script command with one byte of argument (command byte at `script`, argument
 * after it): store the argument and move the cursor past the 2-byte command.
 * Always returns 0. */
static u32 store_script_byte_arg(u32 script, u32 state) {
    u8 argument = LD8(script + 1);

    ST8(state + SCRIPT_STATE_ARG, argument);
    ST32(state + SCRIPT_STATE_CURSOR, script + 2);
    return 0;
}

/* sub_81385AC(r3 = script cursor, r5 = script state) -> r0 */
Next sub_81385AC(void) {
    R0 = store_script_byte_arg(R3, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8138600 ── */
/* Overworld NPC script interpreter.
 * The script cursor is stored in the actor's work area. Each command starts with
 * an opcode byte, which is the byte offset of its handler in the table at
 * off_8138618: spawn NPC group, set state and wait frames, or sub_81386E4.
 * A handler returns 0 to run the next command right away, or nonzero to stop
 * for this frame. */

enum { NPC_SCRIPT_CURSOR = 0x1C };

/* register form: calls a script command handler through its table address.
 * r1 (table) and r3 (script cursor) are live on entry to the handler. */
static u32 run_npc_script_command(u32 handler, u32 table, u32 cursor) {
    R0 = handler;
    R1 = table;
    R3 = cursor;
    GUEST_CALL_ADDR(handler);
    return R0;
}

static void run_npc_script(u32 actor) {
    u32 yield;

    do {
        u32 cursor = LD32(actor + NPC_SCRIPT_CURSOR);
        u32 opcode = LD8(cursor);
        u32 handler = LD32(A_off_8138618 + opcode);

        yield = run_npc_script_command(handler, A_off_8138618, cursor);
    } while (yield == 0);
}

/* sub_8138600(r5 = actor running the script) */
Next sub_8138600(void) {
    run_npc_script(R5);
    RETURN_TO_CALLER();
}

/* ── ow_scriptOpSpawnNpcGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r5; } call_SetScreenFade_result_ow_scriptOpSpawnNpcGroup;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_ow_scriptOpSpawnNpcGroup call_SetScreenFade_ow_scriptOpSpawnNpcGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_ow_scriptOpSpawnNpcGroup){ R1, R2, R5 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result;
/* register form: generated wrapper: initUncompSpriteState_80028d4 has no typed C interface yet */
static inline call_initUncompSpriteState_80028d4_result call_initUncompSpriteState_80028d4(u32 r0) {
    R0 = r0;
    GUEST_CALL(initUncompSpriteState_80028d4);
    return (call_initUncompSpriteState_80028d4_result){ R5 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result call_uncompSprite_8002906(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result){ R2, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_freeAllObjectsThenSpawnObjectsFromList_result;
/* register form: generated wrapper: npc_freeAllObjectsThenSpawnObjectsFromList has no typed C interface yet */
static inline call_npc_freeAllObjectsThenSpawnObjectsFromList_result call_npc_freeAllObjectsThenSpawnObjectsFromList(u32 r0, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(npc_freeAllObjectsThenSpawnObjectsFromList);
    return (call_npc_freeAllObjectsThenSpawnObjectsFromList_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

#define NPC_GROUP_NONE 0x80   /* group id meaning "no group: just fade the screen" */

/* Spawn script op: load the sprites and NPC list for an overworld NPC group
 * and fade the screen in, then advance the script pointer past the 2-byte op.
 * script points at the opcode; byte 1 is the group id (0x80 = fade only).
 * Always returns 0 (script continues). */
static u32 ow_spawn_npc_group(u32 script) {
    u32 group = LD8(script + 1);
    u32 fadeR5;

    if (group == NPC_GROUP_NONE) {
        fadeR5 = call_SetScreenFade_ow_scriptOpSpawnNpcGroup(0x80, 8).r5;
    } else {
        u32 offset = group << 2;
        u32 spriteState;
        call_uncompSprite_8002906_result sprites;
        call_npc_freeAllObjectsThenSpawnObjectsFromList_result spawned;

        spriteState = call_initUncompSpriteState_80028d4(A_unk_202A000).r5;
        (void)spriteState;
        /* Decompress this group's sprite set */
        sprites = call_uncompSprite_8002906(LD32(A_off_8138694 + offset));
        /* Free old objects and spawn the group's NPCs */
        spawned = call_npc_freeAllObjectsThenSpawnObjectsFromList(
            LD32(A_off_813866C + offset), sprites.r5, sprites.r6, sprites.r7);
        (void)spawned;
        fadeR5 = call_SetScreenFade_ow_scriptOpSpawnNpcGroup(0x7C, 8).r5;
    }

    /* Store the advanced script pointer */
    ST32(fadeR5 + 0x1C, script + 2);
    return 0;
}

/* ow_scriptOpSpawnNpcGroup(r3 = script ptr, r5 = script state) -> r0 */
Next ow_scriptOpSpawnNpcGroup(void) {
    R0 = ow_spawn_npc_group(R3);
    RETURN_TO_CALLER();
}

/* ── object_setStateAndWaitFrames ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_countdownTimer has no typed C interface yet */
static inline void call_object_countdownTimer(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_countdownTimer);
}

/* Battle object fields used by this command (r5 = the object). */
#define OBJ_STATE_OFFSET      0x03  /* current state byte */
#define OBJ_WAIT_TIMER_OFFSET 0x06  /* frames left to wait (halfword) */
#define OBJ_SCRIPT_PTR_OFFSET 0x1C  /* address of the next command to run */

enum {
    OBJECT_STATE_WAIT_FRAMES = 8,
    WAIT_COMMAND_SIZE = 2            /* opcode byte + frame count byte */
};

/* Command handler: start waiting for the number of frames given in the command's
 * second byte, tick the timer once right away, and move the object's command
 * pointer past this command. Always returns 1. */
static u32 set_state_and_wait_frames(u32 command, u32 object) {
    ST16(object + OBJ_WAIT_TIMER_OFFSET, LD8(command + 1));
    ST8(object + OBJ_STATE_OFFSET, OBJECT_STATE_WAIT_FRAMES);
    call_object_countdownTimer(object);

    ST32(object + OBJ_SCRIPT_PTR_OFFSET, command + WAIT_COMMAND_SIZE);
    return 1;
}

/* object_setStateAndWaitFrames(r3 = command, r5 = object) -> r0 */
Next object_setStateAndWaitFrames(void) {
    R0 = set_state_and_wait_frames(R3, R5);
    RETURN_TO_CALLER();
}

/* ── sub_81386E4 ── */
/* Constant query that always answers 1. */
static u32 always_true(void) {
    return 1;
}

/* sub_81386E4() -> r0 = 1 */
Next sub_81386E4(void) {
    R0 = always_true();
    RETURN_TO_CALLER();
}

/* ── object_countdownTimer ── */
/* Offsets into the object in r5. */
#define COUNTDOWN_STATE_BYTE 3 /* byte cleared when the countdown expires */
#define COUNTDOWN_TIMER      6 /* u16 frames remaining */

/* Tick the object's countdown by one frame; on reaching zero, clear its byte at +3.
 * A timer that is already 0 wraps to 0xFFFF and does not count as expiring. */
static void tick_object_countdown(u32 object) {
    u32 remaining = LD16(object + COUNTDOWN_TIMER) - 1;

    ST16(object + COUNTDOWN_TIMER, remaining);
    if (remaining == 0)
        ST8(object + COUNTDOWN_STATE_BYTE, 0);
}

/* object_countdownTimer(r5 = object) */
Next object_countdownTimer(void) {
    tick_object_countdown(R5);
    RETURN_TO_CALLER();
}

/* ── scene_waitPressThenStartFade_8138700 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_scene_waitPressThenStartFade_8138700;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_scene_waitPressThenStartFade_8138700 call_IsScreenFadeActive_scene_waitPressThenStartFade_8138700(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_scene_waitPressThenStartFade_8138700){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5; } call_SetScreenFade_result_scene_waitPressThenStartFade_8138700;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_scene_waitPressThenStartFade_8138700 call_SetScreenFade_scene_waitPressThenStartFade_8138700(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_scene_waitPressThenStartFade_8138700){ R5 };
}

typedef struct { u32 r2, r3, r5, r6, r7, r10; } call_sound_dispatchCueHandler_800068A_result;
/* register form: generated wrapper: sound_dispatchCueHandler_800068A has no typed C interface yet */
static inline call_sound_dispatchCueHandler_800068A_result call_sound_dispatchCueHandler_800068A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sound_dispatchCueHandler_800068A);
    return (call_sound_dispatchCueHandler_800068A_result){ R2, R3, R5, R6, R7, R10 };
}

/* Scene state returned by the conversion: r4 and r5 as the original leaves them. */
typedef struct {
    u32 r4;
    u32 r5;
} FadeStartState;

/* Once no screen fade is running and the joypad reports a pressed button,
 * start the fade and its cue, then write the scene record at the address
 * the cue handler left in r5 (the original's r5 after the call).
 * Otherwise return r4 and r5 unchanged. */
static FadeStartState scene_startFadeOnPress(u32 r4, u32 r5) {
    FadeStartState out = { r4, r5 };

    if (call_IsScreenFadeActive_scene_waitPressThenStartFade_8138700().z)
        return out;

    if (LD16(LD32(A_eToolkit + oToolkit_JoypadPtr) + oJoypad_Pressed) == 0)
        return out;

    call_SetScreenFade_scene_waitPressThenStartFade_8138700(0xC, 8);
    call_sound_dispatchCueHandler_800068A_result cue =
        call_sound_dispatchCueHandler_800068A(0x1F, 0xE);

    /* Scene record: state word at +4, mode byte at +0, flag byte at +1. */
    u32 record = cue.r5;
    ST16(record + 4, 0xE0);
    ST8(record, 8);
    ST8(record + 1, 0);

    out.r4 = 8;
    out.r5 = record;
    return out;
}

/* sub_8138700: thin adapter, r4/r5 in and out. */
Next scene_waitPressThenStartFade_8138700(void) {
    FadeStartState s = scene_startFadeOnPress(R4, R5);
    R4 = s.r4;
    R5 = s.r5;
    RETURN_TO_CALLER();
}

/* ── sub_8138730 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_8138730;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_8138730 call_IsScreenFadeActive_sub_8138730(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_8138730){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_init_saveFresh_result;
/* register form: generated wrapper: init_saveFresh has no typed C interface yet */
static inline call_init_saveFresh_result call_init_saveFresh(u32 r0, u32 r2, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(init_saveFresh);
    return (call_init_saveFresh_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 reset_render_info_control(u32 toolkit);
/* generated wrapper: sub_8138758 calls its typed function reset_render_info_control directly (C values, no guest registers) */
static inline void call_sub_8138758(void) {
    reset_render_info_control(A_eToolkit);
}

void jump_to_post_fade_scene(void);
/* generated wrapper: start_postFadeSceneJump calls its typed function jump_to_post_fade_scene directly (C values, no guest registers) */
static inline void call_start_postFadeSceneJump(void) {
    jump_to_post_fade_scene();
}

/* Fields of the object in r5 used by this step */
#define STEP_TIMER_OFFSET     0x04  /* u16: frames left before the step may finish */
#define STEP_SAVE_ARG_OFFSET  0x20  /* u32: argument handed to init_saveFresh */

/* Count down the step timer. Once it expires and IsScreenFadeActive reports a nonzero
 * result (Z clear), set up a fresh save and start the post-fade scene jump.
 * r2, r6-r9, r11 and r12 are not used here; they are passed through to init_saveFresh. */
static void finish_fade_into_fresh_save(u32 state, u32 r2, u32 r6, u32 r7, u32 r8,
                                        u32 r9, u32 r11, u32 r12) {
    u32 timer = LD16(state + STEP_TIMER_OFFSET) - 1;
    ST16(state + STEP_TIMER_OFFSET, timer);
    if (timer != 0)
        return;

    if (call_IsScreenFadeActive_sub_8138730().z)
        return;

    call_init_saveFresh(LD32(state + STEP_SAVE_ARG_OFFSET), r2, state, r6, r7, r8, r9, r11, r12);
    call_sub_8138758();
    call_start_postFadeSceneJump();
}

/* sub_8138730(r5 = step state; r2, r6-r9, r11, r12 forwarded to init_saveFresh) */
Next sub_8138730(void) {
    finish_fade_into_fresh_save(R5, R2, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── scene_getStateBlockPtr_8138750 ── */
/* Return the guest address of the work-RAM block at unk_2011CE0. */
u32 get_unk_2011CE0(void) {
    return A_unk_2011CE0;
}

/* scene_getStateBlockPtr_8138750() -> r0 = address of unk_2011CE0 */
Next scene_getStateBlockPtr_8138750(void) {
    R0 = get_unk_2011CE0();
    RETURN_TO_CALLER();
}

/* ── sub_8138758 ── */
/* Value stored in the first halfword of the render info (presumably the
 * display control shadow, where 0x40 selects 1D OBJ tile mapping). */
#define RENDER_INFO_INIT_VALUE 0x40

/* Reset the first halfword of the toolkit's render info to 0x40.
 * Returns the render info address. */
u32 reset_render_info_control(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    RenderInfo *render_info = toolkit->RenderInfoPtr;

    render_info->LCDControl = RENDER_INFO_INIT_VALUE;
    return (u32)(uintptr_t)render_info;
}

/* sub_8138758(r10 = toolkit) -> r0 = render info address */
Next sub_8138758(void) {
    R0 = reset_render_info_control(R10);
    RETURN_TO_CALLER();
}

/* ── sub_8138768 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_ZeroFillByEightWords_result_sub_8138768;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result_sub_8138768 call_ZeroFillByEightWords_sub_8138768(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result_sub_8138768){ R3 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_decompAndCopyData_result_sub_8138768;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_sub_8138768 call_decompAndCopyData_sub_8138768(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_sub_8138768){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fill the 0x800-byte BG tile-ID block with blank tile IDs (0x300), halfword by halfword. */
#define BG_TILE_ID_BLOCK_BYTES  0x800
#define BG_TILE_ID_BLANK        0x300
#define BG_TEXT_VRAM_BASE       0x6006000

static void fill_bg_tile_id_block(void) {
    u32 block = LD32(A_eToolkit + oToolkit_iBGTileIdBlocks_Ptr) + BG_TILE_ID_BLOCK_BYTES;
    /* Walk from the last halfword down to offset 0, inclusive. */
    for (s32 offset = BG_TILE_ID_BLOCK_BYTES - 2; offset >= 0; offset -= 2)
        ST16(block + (u32)offset, BG_TILE_ID_BLANK);
}

/* Clear the text VRAM, reset the tile-ID block, then decompress the text graphics. */
static void init_text_graphics(void) {
    call_ZeroFillByEightWords_sub_8138768(BG_TEXT_VRAM_BASE, 0x20);
    fill_bg_tile_id_block();
    /* The init-refs table at A_off_8138790 holds the address A_off_8138794. */
    call_decompAndCopyData_sub_8138768(A_off_8138794);
}

/* sub_8138768: no arguments; the callees' results are already in the registers. */
Next sub_8138768(void) {
    init_text_graphics();
    RETURN_TO_CALLER();
}

/* ── ow_initCreditsOverworld ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_800260C_impl(void);
/* generated wrapper: resetOverworldScene_800260C calls its typed function copy_800260C_impl directly (C values, no guest registers) */
static inline void call_resetOverworldScene_800260C(void) {
    copy_800260C_impl();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_placement_settings(void);
/* generated wrapper: sprite_initPlacementSettings calls its typed function init_placement_settings directly (C values, no guest registers) */
static inline void call_sprite_initPlacementSettings(void) {
    init_placement_settings();
}

/* register form: generated wrapper: copy_8002668 has no typed C interface yet */
static inline void call_copy_8002668(void) {
    GUEST_CALL(copy_8002668);
}

void set_map_tiles_size_64(void);
/* generated wrapper: t3_setMapTilesSize64 calls its typed function set_map_tiles_size_64 directly (C values, no guest registers) */
static inline void call_t3_setMapTilesSize64(void) {
    set_map_tiles_size_64();
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result call_decompressCoordEventData_8030aa4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r1, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result call_camera_init_802FF4C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result){ R1, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline void call_camera_writeUnk03_14_80301b2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
}

u32 set_camera_xyz(u32 camera_x, u32 camera_y, u32 camera_z);
/* generated wrapper: SetCameraXYZ calls its typed function set_camera_xyz directly (C values, no guest registers) */
static inline void call_SetCameraXYZ(u32 camera_x, u32 camera_y, u32 camera_z) {
    set_camera_xyz(camera_x, camera_y, camera_z);
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2(void) {
    init_struct_2001010();
}

void clear_two_halfwords_at_2de(void);
/* generated wrapper: eventflags_ClearTwoHalfwordsAt2DE_802F0D8 calls its typed function clear_two_halfwords_at_2de directly (C values, no guest registers) */
static inline void call_eventflags_ClearTwoHalfwordsAt2DE_802F0D8(void) {
    clear_two_halfwords_at_2de();
}

/* register form: generated wrapper: eventFlags_ClearRangeAt2C8_802F0F4 has no typed C interface yet */
static inline void call_eventFlags_ClearRangeAt2C8_802F0F4(void) {
    GUEST_CALL(eventFlags_ClearRangeAt2C8_802F0F4);
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_cutscene_forceEndCurrent_8036EFE_result;
/* register form: generated wrapper: cutscene_forceEndCurrent_8036EFE has no typed C interface yet */
static inline call_cutscene_forceEndCurrent_8036EFE_result call_cutscene_forceEndCurrent_8036EFE(void) {
    GUEST_CALL(cutscene_forceEndCurrent_8036EFE);
    return (call_cutscene_forceEndCurrent_8036EFE_result){ R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: clearCutsceneScriptPosIfMagicValue0x1_8036F24 has no typed C interface yet */
static inline void call_clearCutsceneScriptPosIfMagicValue0x1_8036F24(void) {
    GUEST_CALL(clearCutsceneScriptPosIfMagicValue0x1_8036F24);
}

void clear_battle_state_if_pending(void);
/* generated wrapper: clearBattleStateIfEvent1708Pending_809F90C calls its typed function clear_battle_state_if_pending directly (C values, no guest registers) */
static inline void call_clearBattleStateIfEvent1708Pending_809F90C(void) {
    clear_battle_state_if_pending();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_FreeAllObjectsOfSpecifiedTypes_result_ow_initCreditsOverworld;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_ow_initCreditsOverworld call_FreeAllObjectsOfSpecifiedTypes_ow_initCreditsOverworld(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_ow_initCreditsOverworld){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset the overworld for the credits: clear the game-state pointer slot, reset the
 * scene, graphics, camera and event/cutscene state, then free the object pools. */
static void init_credits_overworld(void) {
    u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
    ST32(game_state + oGameState_Ptr_20, 0);

    call_resetOverworldScene_800260C();
    call_resetAllGraphicsState_8005F40();
    call_runSetupStepAndClearWorkArea_8005F6C();
    call_sprite_initPlacementSettings();
    call_copy_8002668();
    call_t3_setMapTilesSize64();

    /* movflag EVENT_2: map group 0, map number 2 */
    call_decompressCoordEventData_8030aa4(0, 2);

    /* Camera at the origin; r3 = 0xD0 and r4 = 0 are the map arguments. */
    call_camera_init_802FF4C_result cam = call_camera_init_802FF4C(0, 0, 0, 0xD0, 0);
    call_camera_writeUnk03_14_80301b2(0, cam.r1);
    call_SetCameraXYZ(0, 0, 0);

    call_zeroFill_80024A2();
    call_scenario_initEffectState_8003962();
    call_zeroFill_8003AB2();
    call_eventflags_ClearTwoHalfwordsAt2DE_802F0D8();
    call_eventFlags_ClearRangeAt2C8_802F0F4();

    /* The free call takes r4-r7 as left by the cutscene call; the two
     * script clears below leave them unchanged. */
    call_cutscene_forceEndCurrent_8036EFE_result cutscene = call_cutscene_forceEndCurrent_8036EFE();
    call_clearCutsceneScriptPosIfMagicValue0x1_8036F24();
    call_clearBattleStateIfEvent1708Pending_809F90C();

    call_FreeAllObjectsOfSpecifiedTypes_ow_initCreditsOverworld(0x25, cutscene.r4, cutscene.r5, cutscene.r6, cutscene.r7);
}

Next ow_initCreditsOverworld(void) {
    init_credits_overworld();
    RETURN_TO_CALLER();
}

/* ── ow_perFrameUpdateAndRender ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 clear_state; } call_ZeroFillObjectInteractionAreas_800378C_result;
/* register form: generated wrapper: ZeroFillObjectInteractionAreas_800378C has no typed C interface yet */
static inline call_ZeroFillObjectInteractionAreas_800378C_result call_ZeroFillObjectInteractionAreas_800378C(void) {
    GUEST_CALL(ZeroFillObjectInteractionAreas_800378C);
    return (call_ZeroFillObjectInteractionAreas_800378C_result){ R2 };
}

typedef struct { u32 player_update_state, player_a, player_b, player_c, player_d, player_e, player_f, player_g, player_h, player_i; } call_TryUpdateEachOWPlayerObject_8003BA2_result;
/* register form: generated wrapper: TryUpdateEachOWPlayerObject_8003BA2 has no typed C interface yet */
static inline call_TryUpdateEachOWPlayerObject_8003BA2_result call_TryUpdateEachOWPlayerObject_8003BA2(u32 r8, u32 r9, u32 r11, u32 r12) {
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(TryUpdateEachOWPlayerObject_8003BA2);
    return (call_TryUpdateEachOWPlayerObject_8003BA2_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 npc_update_state, npc_a, npc_b, npc_c, npc_d, npc_e, npc_f, npc_g, npc_h, npc_i; } call_TryUpdateEachOverworldNPCObject_800461E_result;
/* register form: generated wrapper: TryUpdateEachOverworldNPCObject_800461E has no typed C interface yet */
static inline call_TryUpdateEachOverworldNPCObject_800461E_result call_TryUpdateEachOverworldNPCObject_800461E(u32 r2) {
    R2 = r2;
    GUEST_CALL(TryUpdateEachOverworldNPCObject_800461E);
    return (call_TryUpdateEachOverworldNPCObject_800461E_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 map_a, map_b, map_c, map_d, map_e, map_f, map_g, map_h, map_i; } call_TryUpdateEachOverworldMapObject_80048D2_result;
/* register form: generated wrapper: TryUpdateEachOverworldMapObject_80048D2 has no typed C interface yet */
static inline call_TryUpdateEachOverworldMapObject_80048D2_result call_TryUpdateEachOverworldMapObject_80048D2(u32 r2) {
    R2 = r2;
    GUEST_CALL(TryUpdateEachOverworldMapObject_80048D2);
    return (call_TryUpdateEachOverworldMapObject_80048D2_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 interaction_a, interaction_b, interaction_c, interaction_d; } call_checkOWObjectInteractions_80037f4_result;
/* register form: generated wrapper: checkOWObjectInteractions_80037f4 has no typed C interface yet */
static inline call_checkOWObjectInteractions_80037f4_result call_checkOWObjectInteractions_80037f4(void) {
    GUEST_CALL(checkOWObjectInteractions_80037f4);
    return (call_checkOWObjectInteractions_80037f4_result){ R4, R5, R6, R7 };
}

typedef struct { u32 camera_a, camera_b, camera_c, camera_d, camera_e, camera_f, camera_g, camera_h, camera_i; } call_camera_802FFF4_result;
/* register form: generated wrapper: camera_802FFF4 has no typed C interface yet */
static inline call_camera_802FFF4_result call_camera_802FFF4(void) {
    GUEST_CALL(camera_802FFF4);
    return (call_camera_802FFF4_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 render_a, render_b, render_c, render_d, render_e, render_f, render_g, render_h, render_i; } call_owMapObject_renderAll_8003BF4_result;
/* register form: generated wrapper: owMapObject_renderAll_8003BF4 has no typed C interface yet */
static inline call_owMapObject_renderAll_8003BF4_result call_owMapObject_renderAll_8003BF4(void) {
    GUEST_CALL(owMapObject_renderAll_8003BF4);
    return (call_owMapObject_renderAll_8003BF4_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: scene_perFrame_paletteGroupRecordInit_8003E98 has no typed C interface yet */
static inline void call_scene_perFrame_paletteGroupRecordInit_8003E98(void) {
    GUEST_CALL(scene_perFrame_paletteGroupRecordInit_8003E98);
}

typedef struct { u32 draw_a, draw_b, draw_c, draw_d, draw_e, draw_f, draw_g, draw_h, draw_i; } call_npc_drawSprites_800467C_result;
/* register form: generated wrapper: npc_drawSprites_800467C has no typed C interface yet */
static inline call_npc_drawSprites_800467C_result call_npc_drawSprites_800467C(void) {
    GUEST_CALL(npc_drawSprites_800467C);
    return (call_npc_drawSprites_800467C_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void finalize_battle_sprite_group_queue(void);
/* generated wrapper: sprite_finalizeBattleSpriteGroupQueue_8004298 calls its typed function finalize_battle_sprite_group_queue directly (C values, no guest registers) */
static inline void call_sprite_finalizeBattleSpriteGroupQueue_8004298(void) {
    finalize_battle_sprite_group_queue();
}

void finish_sprite_group(void);
/* generated wrapper: sprite_finishGroup_8004590 calls its typed function finish_sprite_group directly (C values, no guest registers) */
static inline void call_sprite_finishGroup_8004590(void) {
    finish_sprite_group();
}

typedef struct { u32 queue_state, queue_a, queue_b, queue_c, queue_d, queue_e, queue_f, queue_g, queue_h; } call_owMapObject_queueSprites_8004934_result;
/* register form: generated wrapper: owMapObject_queueSprites_8004934 has no typed C interface yet */
static inline call_owMapObject_queueSprites_8004934_result call_owMapObject_queueSprites_8004934(void) {
    GUEST_CALL(owMapObject_queueSprites_8004934);
    return (call_owMapObject_queueSprites_8004934_result){ R2, R4, R5, R6, R8, R9, R10, R11, R12 };
}

/* Per-frame overworld update: clear interaction areas, update every object,
 * check interactions, set up the camera and palettes, draw, then queue sprites.
 * The four player_arg values feed the player-object update. The value that
 * the player update returns is passed along to the NPC and map-object updates. */
static void overworld_frame_update_and_render(u32 player_arg_a, u32 player_arg_b, u32 player_arg_c, u32 player_arg_d) {
    /* Reset the per-frame object interaction areas. */
    call_ZeroFillObjectInteractionAreas_800378C();

    /* Update the player objects, then the NPCs and map objects. */
    u32 player_update_state = call_TryUpdateEachOWPlayerObject_8003BA2(player_arg_a, player_arg_b, player_arg_c, player_arg_d).player_update_state;
    u32 npc_update_state = call_TryUpdateEachOverworldNPCObject_800461E(player_update_state).npc_update_state;
    call_TryUpdateEachOverworldMapObject_80048D2(npc_update_state);

    /* Resolve object interactions and move the camera. */
    call_checkOWObjectInteractions_80037f4();
    call_camera_802FFF4();

    /* Reset the sprite flush state and palette counter for this frame. */
    call_sprite_setRenderFlushState_80027B4();
    call_sprite_resetPaletteCount_800286C();

    /* Render the map objects, then set up palette groups and draw NPC sprites. */
    call_owMapObject_renderAll_8003BF4();
    call_scene_perFrame_paletteGroupRecordInit_8003E98();
    call_npc_drawSprites_800467C();

    /* Finish the battle sprite group and queue the map object sprites. */
    call_sprite_finalizeBattleSpriteGroupQueue_8004298();
    call_sprite_finishGroup_8004590();
    call_owMapObject_queueSprites_8004934();
}

/* ow_perFrameUpdateAndRender: no direct results. The callees leave the output
 * registers as the original does. */
Next ow_perFrameUpdateAndRender(void) {
    overworld_frame_update_and_render(R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── object_freeAllOfType25 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 out1, out2, out3, out4, out5, out6,
        out7, out8, out9, out10, out11, out12;   /* callee's leftover outputs, unused here */
} call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 type_mask, u32 forwarded_a, u32 forwarded_b, u32 forwarded_c, u32 forwarded_d) {
    R0 = type_mask;
    R4 = forwarded_a;
    R5 = forwarded_b;
    R6 = forwarded_c;
    R7 = forwarded_d;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Type selector handed to FreeAllObjectsOfSpecifiedTypes by this routine. */
#define FREE_OBJECT_TYPES_25 0x25

/* Free every battle/overworld object selected by type value 0x25.
 * The four forwarded arguments are passed to the callee unchanged. */
static void free_all_objects_of_type_25(u32 forwarded_a, u32 forwarded_b, u32 forwarded_c, u32 forwarded_d) {
    call_FreeAllObjectsOfSpecifiedTypes(FREE_OBJECT_TYPES_25, forwarded_a, forwarded_b, forwarded_c, forwarded_d);
}

/* object_freeAllOfType25: the incoming arguments are passed through; the other
 * registers are left as the callee leaves them */
Next object_freeAllOfType25(void) {
    free_all_objects_of_type_25(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── bg_copyTilesetStrip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_call_sub_3005EBA_result_bg_copyTilesetStrip;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_bg_copyTilesetStrip call_call_sub_3005EBA_bg_copyTilesetStrip(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_bg_copyTilesetStrip){ R6, R7 };
}

typedef struct { u32 r2; } call_CopyBackgroundTiles_result_bg_copyTilesetStrip;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_bg_copyTilesetStrip call_CopyBackgroundTiles_bg_copyTilesetStrip(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_bg_copyTilesetStrip){ R2 };
}

/* Build a 2-row strip of 2x2 tile blocks in a stack buffer, upload a palette/tile
 * region via sub_3005EBA, then copy the strip into the background tile map.
 * Returns r2 from CopyBackgroundTiles. */
static u32 bg_copyTilesetStrip_impl(u32 strip, u32 tileset) {
    u32 tile = LD8(tileset + 0xD) * 0x30 + 0xD000;
    u32 width = LD8(strip + 3);
    u32 count = width;
    u32 top, bottom;
    u32 palette;
    u32 result;

    /* register form: the tile ID buffer lives on the guest stack and its address is passed to a callee */
    SP -= 0x60;
    top = SP;
    bottom = SP + width * 2;

    /* Each iteration lays out one 2x2 block: two tiles in the top row, two in the bottom row */
    do {
        ST16(top, tile);
        ST16(top + 2, tile + 1);
        ST16(bottom, tile + 2);
        ST16(bottom + 2, tile + 3);
        tile += 4;
        top += 4;
        bottom += 4;
        count -= 2;
    } while (count != 0);

    palette = ((LD8(tileset + 0xC) + 0xA0) & 0xFF) >> 3;

    /* register form: the original keeps this value on the stack across the call */
    SP -= 4;
    ST32(SP, palette);
    call_call_sub_3005EBA_bg_copyTilesetStrip(0, palette, 1, 0xD300, 0x20, 2);
    palette = LD32(SP);
    SP += 4;

    result = call_CopyBackgroundTiles_bg_copyTilesetStrip(LD8(strip + 2), palette, 1, SP, width, 2).r2;

    SP += 0x60;
    return result;
}

/* bg_copyTilesetStrip(r3 = strip descriptor, r5 = tileset info) -> r2; r3-r5 restored */
Next bg_copyTilesetStrip(void) {
    u32 saved_r3 = R3;
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R2 = bg_copyTilesetStrip_impl(saved_r3, saved_r5);
    R3 = saved_r3;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_81388EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r6, r7; bool z, n, c, v; } call_call_sub_3005EBA_result_sub_81388EE;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_81388EE call_call_sub_3005EBA_sub_81388EE(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_81388EE){ R0, R1, R2, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Derive a 5-bit value from the object's byte at +0xC (offset by 0xA0, in steps
 * of 8) and hand it to call_sub_3005EBA along with its fixed settings. */
static void sub_81388EE_request(u32 object) {
    u8 biased = (u8)(LD8(object + 0xC) + 0xA0);
    u32 step = biased >> 3;

    call_call_sub_3005EBA_sub_81388EE(0, step, 1, 0xD300, 0x20, 2);
}

/* sub_81388EE(r5 = object); r4 and r5 are handed back unchanged */
Next sub_81388EE(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    sub_81388EE_request(object);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}
