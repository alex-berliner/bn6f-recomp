/*
 * asm37_1.c: readable functions of bn6f asm37_1.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── story_initStateAndSetEventFlag700_814187C ── */
/* Event-block constants (story progress flag lives in group 7, index 0) */
enum {
    EVENT_BLOCK_FILL_BYTES = 0x10,  /* bytes cleared at eStruct2001010.Unk_08 */
    EVENT_BLOCK_MARKER = 0x50,      /* byte stored at eStruct2001010.Unk_10 (meaning not yet known) */
    STORY_FLAG_GROUP = 7,           /* event flag group for story progress */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fill_end; } call_ZeroFillByWord_result_sub_814187C;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_sub_814187C call_ZeroFillByWord_sub_814187C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_sub_814187C){ R2 };
}

typedef struct { u32 out_first, out_second; bool c, v; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the event block at eStruct2001010.Unk_08, store the marker byte at Unk_10,
 * then set the story event flag (group 7, index 0).
 * Returns 0, which the original leaves in r0.
 * Unk_10 is declared u32 but the original writes one byte there (ST8), so the
 * store goes through a u8 pointer to the member to keep the access width.
 * The guest address of the block is the member's address in the global struct. */
static u32 reset_event_block_and_set_flag(void) {
    call_ZeroFillByWord_sub_814187C((uintptr_t)&eStruct2001010.Unk_08, EVENT_BLOCK_FILL_BYTES);
    *(u8 *)&eStruct2001010.Unk_10 = EVENT_BLOCK_MARKER;
    call_SetEventFlagFromImmediate(STORY_FLAG_GROUP, 0);
    return 0;
}

/* story_initStateAndSetEventFlag700_814187C: no inputs.
 * Returns r0 = 0 and sets flags as "MOV r0, #0" does (Z set). */
Next story_initStateAndSetEventFlag700_814187C(void) {
    R0 = reset_event_block_and_set_flag();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_814189A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r7; } call_sub_814187C_result;
/* register form: generated wrapper: story_initStateAndSetEventFlag700_814187C has no typed C interface yet */
static inline call_sub_814187C_result call_sub_814187C(void) {
    GUEST_CALL(story_initStateAndSetEventFlag700_814187C);
    return (call_sub_814187C_result){ R2, R3, R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sub_81418F0_result;
/* register form: generated wrapper: battle_sumBeastSpFlagGroups_81418F0 has no typed C interface yet */
static inline call_sub_81418F0_result call_sub_81418F0(void) {
    GUEST_CALL(battle_sumBeastSpFlagGroups_81418F0);
    return (call_sub_81418F0_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_814189A: runs story_initStateAndSetEventFlag700_814187C, then battle_sumBeastSpFlagGroups_81418F0, then returns to the caller.
 * The original's r5 literal load is dropped: r4-r7 are preserved, and
 * story_initStateAndSetEventFlag700_814187C only reads r10. r0 is a clobber, so the original's mov r0, #0 is
 * not needed. r1-r3 and c/v are left by the battle_sumBeastSpFlagGroups_81418F0 call and are not
 * re-set here. */
void run_both_steps(void) {
    call_sub_814187C();
    call_sub_81418F0();
}

/* sub_814189A(): thin adapter. */
Next sub_814189A(void) {
    run_both_steps();
    RETURN_TO_CALLER();
}

/* ── eventStruct_setActiveFlag_81418AA ── */
/* eventStruct_setActiveFlag_81418AA: raise the "event struct active" flag byte (0x200101D <- 1) and
 * return 0 with Z set (the final Thumb "mov r0,#0" sets N/Z).
 * r4/r5/r7 are pushed and popped unchanged, so the caller's values survive. */
static void set_event_struct_flag(void) {
    /* ldr r5, =eStruct2001010 ; strb 1, [r5, #0xD] -- the flag byte is the
     * second byte of dword_200101C, i.e. eStruct2001010 + 0xD. */
    dword_200101C.unk_01 = 1;
}

Next eventStruct_setActiveFlag_81418AA(void) {
    set_event_struct_flag();
    SET_FLAGS_NZ(0);   /* mov r0, #0: Z set, N clear */
    RETURN_TO_CALLER();
}

/* ── clear_eStruct2001010_flagByte0D_81418B6 ── */
/* clear_eStruct2001010_flagByte0D_81418B6 clears one status byte in the fixed struct at 0x2001010:
 * the byte at offset 0x0D (labelled dword_200101C+1 in the disassembly)
 * is written with zero. The original saves and restores the registers it uses,
 * so nothing else changes. The result is zero, so Z is set and N is clear for the caller.
 */

static void clear_struct_flag_byte(void) {
    eStruct2001010.Unk_0d = 0;
}

/* clear_eStruct2001010_flagByte0D_81418B6() -> nz (the other outputs are unchanged) */
Next clear_eStruct2001010_flagByte0D_81418B6(void) {
    clear_struct_flag_byte();
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sub_81418C2 ── */
/* Clear the byte at eStruct2001010+0xE (dword_200101C+2) and return 0.
 * Returns 0 in r0, as the original leaves it. */
static u32 clear_struct2001010_byte_e(void) {
    ST8(A_eStruct2001010 + (A_dword_200101C + 2 - 0x2001010), 0);
    return 0;
}

/* sub_81418C2(void) -> r0 = 0 */
Next sub_81418C2(void) {
    R0 = clear_struct2001010_byte_e();
    RETURN_TO_CALLER();
}

/* ── sub_81418CE ── */
/* Sets the byte at eStruct2001010 + 0xE (dword_200101C + 2) to 1. */
static void set_struct_2001010_flag(void) {
    ST8(A_eStruct2001010 + (A_dword_200101C + 2 - 0x2001010), 1);
}

/* sub_81418CE: sets the flag byte, returns r0 = 0 */
Next sub_81418CE(void) {
    set_struct_2001010_flag();
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── beast_setSpawnCoords ── */
/* Store the two spawn coordinate bytes in the eStruct2001010 block
 * (offsets 0x14 and 0x15, i.e. dword_2001024 and the byte after it).
 * r5 is saved and restored by the original, so it is left unchanged. */
static void store_spawn_coords(u8 x, u8 y) {
    eStruct2001010.Unk_14 = x;
    eStruct2001010.Unk_15 = y;
}

/* beast_setSpawnCoords(r0 = x, r1 = y) -> nothing */
Next beast_setSpawnCoords(void) {
    store_spawn_coords((u8)R0, (u8)R1);
    RETURN_TO_CALLER();
}

/* ── battle_getAIDataVersionFields_81418E4 ── */
/* The three version bytes stored in the AI data block (eStruct2001010 + 0x14..0x16). */

AIDataVersionFields read_ai_data_version_fields(void) {
    AIDataVersionFields fields;

    fields.field16 = dword_2001024.unk_02;
    fields.field15 = dword_2001024.unk_01;
    fields.field14 = dword_2001024.unk_00_u8;
    return fields;
}

/* battle_getAIDataVersionFields_81418E4() -> r0 = byte 0x16, r1 = byte 0x15, r2 = byte 0x14
 * r5 and r7 are left as the caller had them. */
Next battle_getAIDataVersionFields_81418E4(void) {
    AIDataVersionFields fields = read_ai_data_version_fields();
    R0 = fields.field16;
    R1 = fields.field15;
    R2 = fields.field14;
    RETURN_TO_CALLER();
}

/* ── battle_sumBeastSpFlagGroups_81418F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5; } call_getSetFlagCount_result;
/* register form: generated wrapper: getSetFlagCount has no typed C interface yet */
static inline call_getSetFlagCount_result call_getSetFlagCount(u32 r0) {
    R0 = r0;
    GUEST_CALL(getSetFlagCount);
    return (call_getSetFlagCount_result){ R0, R3, R4, R5 };
}

/* getSetFlagCount(0), (1), (2) summed into one byte at
 * eStruct2001010 + 0x16. Returns the two popped counts and the
 * partial sum needed for the final flag-setting add. */
typedef struct {
    u32 count1;   /* popped into r1: getSetFlagCount(1) */
    u32 count0;   /* popped into r2: getSetFlagCount(0) */
    u32 partial;  /* getSetFlagCount(2) + getSetFlagCount(1), before the last add */
} FlagSumResult;

static FlagSumResult sum_flag_counts_and_store(void) {
    u32 count0 = call_getSetFlagCount(0).r0;
    u32 count1 = call_getSetFlagCount(1).r0;
    u32 count2 = call_getSetFlagCount(2).r0;

    u32 total = count2 + count1 + count0;
    ST8(A_eStruct2001010 + (A_dword_2001024 + 2 - 0x2001010), total);

    FlagSumResult result;
    result.count1 = count1;
    result.count0 = count0;
    result.partial = count2 + count1;
    return result;
}

/* battle_sumBeastSpFlagGroups_81418F0: sums three getSetFlagCount results, stores the low byte,
 * and sets C/V from the final add, as the original's ADDS does. */
Next battle_sumBeastSpFlagGroups_81418F0(void) {
    /* register form: getSetFlagCount clobbers r4/r5; the original pops them back on return */
    u32 entry_r4 = R4, entry_r5 = R5;

    FlagSumResult sum = sum_flag_counts_and_store();
    R1 = sum.count1;
    R2 = sum.count0;

    /* register form: restore r4/r5 to their entry values, as the original's pop does */
    R4 = entry_r4;
    R5 = entry_r5;

    SET_FLAGS_ADD(sum.partial, sum.count0);
    RETURN_TO_CALLER();
}

/* ── ow_setWarpTrigger ── */
/* Warp trigger table: 8 bytes per entry, two 32-bit offsets (dx, dy) added to the position. */

/* Sets the warp trigger from the position (x, y, z) and table entry 'index', using the
 * map group and number from the game state. Returns the adjusted y (the original's r1). */
static u32 set_warp_trigger(u32 x, u32 y, u32 z, u32 index, Toolkit *toolkit) {
    const Rec_byte_8141958 *entry = &byte_8141958[index];
    GameState *game_state;

    /* Offset the trigger position by the table entry. */
    x += entry->unk_00;
    y += entry->unk_04;

    /* Store the trigger position and its index. */
    eStruct2001010.Unk_1c = x;
    eStruct2001010.Unk_20 = y;
    eStruct2001010.Unk_24 = z;
    eStruct2001010.Unk_1b = index;

    /* Record the current map group and number, and clear the third byte. */
    game_state = toolkit->GameStatePtr;
    eStruct2001010.Unk_18 = game_state->MapGroup;
    eStruct2001010.Unk_19 = game_state->MapNumber;
    eStruct2001010.Unk_1a = 0;

    /* Set the trigger's fixed parameters (0x0C, 0x08, 0xFF, 0xFF). */
    eStruct2001010.Unk_28 = 0x0C;
    eStruct2001010.Unk_29 = 0x08;
    eStruct2001010.Unk_2a = 0xFF;
    eStruct2001010.Unk_2b = 0xFF;

    return y;
}

/* ow_setWarpTrigger(r0 = x, r1 = y, r2 = z, r3 = index, r10 = toolkit) -> r1 */
Next ow_setWarpTrigger(void) {
    R1 = set_warp_trigger(R0, R1, R2, R3, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── e_getField18Ptr ── */
/* Address of field 0x18 inside the eStruct2001010 block.
 * The original's push/pop restores r4-r7, so only r0 is written. */
static Rec_link_field18_and_set_event702_field18 *eStruct2001010_field18_address(void) {
    return G(Rec_link_field18_and_set_event702_field18, A_eStruct2001010 + 0x18);
}

/* e_getField18Ptr(void) -> r0 = &eStruct2001010.field18 */
Next e_getField18Ptr(void) {
    R0 = (u32)(uintptr_t)eStruct2001010_field18_address();
    RETURN_TO_CALLER();
}

/* ── battle_performBeastOutBattleAiTick_81419A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool z, n; } call_pet_testIsMapGroupAllowed_8141AA8_result;
/* register form: generated wrapper: pet_testIsMapGroupAllowed_8141AA8 has no typed C interface yet */
static inline call_pet_testIsMapGroupAllowed_8141AA8_result call_pet_testIsMapGroupAllowed_8141AA8(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(pet_testIsMapGroupAllowed_8141AA8);
    return (call_pet_testIsMapGroupAllowed_8141AA8_result){ R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

work_area_init_result do_work_area_init(void);
/* generated wrapper: initWorkArea5_80468BA calls its typed function do_work_area_init directly (C values, no guest registers) */
static inline void call_sub_80468BA(void) {
    do_work_area_init();
}

AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_callAIDispatch_8046818_result;
/* register form: generated wrapper: battle_callAIDispatch_8046818 has no typed C interface yet */
static inline call_battle_callAIDispatch_8046818_result call_battle_callAIDispatch_8046818(void) {
    GUEST_CALL(battle_callAIDispatch_8046818);
    return (call_battle_callAIDispatch_8046818_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9; Toolkit *r10; u32 r11, r12; } call_battleObject_updateSpriteGfxForAll_8046854_result;
/* register form: generated wrapper: battleObject_updateSpriteGfxForAll_8046854 has no typed C interface yet */
static inline call_battleObject_updateSpriteGfxForAll_8046854_result call_battleObject_updateSpriteGfxForAll_8046854(void) {
    GUEST_CALL(battleObject_updateSpriteGfxForAll_8046854);
    return (call_battleObject_updateSpriteGfxForAll_8046854_result){ R2, R3, R4, R5, R6, R7, R8, R9, G(Toolkit, R10), R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_gfx_renderLatticeOrSpinner_811E0BA_result;
/* register form: generated wrapper: battle_gfx_renderLatticeOrSpinner_811E0BA has no typed C interface yet */
static inline call_battle_gfx_renderLatticeOrSpinner_811E0BA_result call_battle_gfx_renderLatticeOrSpinner_811E0BA(void) {
    GUEST_CALL(battle_gfx_renderLatticeOrSpinner_811E0BA);
    return (call_battle_gfx_renderLatticeOrSpinner_811E0BA_result){ R4, R5, R6, R7 };
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_performBeastOutBattleAiTick_81419A0(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_performBeastOutBattleAiTick_81419A0(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r4, r5, r6, r7; bool z, n; } call_battle_canBeastOut_8141AD2_result;
/* register form: generated wrapper: battle_canBeastOut_8141AD2 has no typed C interface yet */
static inline call_battle_canBeastOut_8141AD2_result call_battle_canBeastOut_8141AD2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_canBeastOut_8141AD2);
    return (call_battle_canBeastOut_8141AD2_result){ R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: battle_beastSpEvolveStep_8141A10 has no typed C interface yet */
static inline void call_battle_beastSpEvolveStep_8141A10(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_beastSpEvolveStep_8141A10);
}

void tickBeastOutActionCooldown(BattleObject *obj);
/* generated wrapper: battleObject_tickBeastOutActionCooldown_8141A70 calls its typed function tickBeastOutActionCooldown directly (C values, no guest registers) */
static inline void call_battleObject_tickBeastOutActionCooldown_8141A70(BattleObject *obj) {
    tickBeastOutActionCooldown(obj);
}

/* Per-frame beast-out battle AI tick.
 * Gates beast evolution / action-cooldown behind map-group check, one-shot init,
 * per-frame helpers, cutscene/busy/fade/chatbox gates, and the pet subsystem.
 * Original saves r4-r7 via push/pop; we restore r5 (the only preserved register
 * not also listed as an input) in the adapter. */

#define A_byte_2001013  0x2001013u  /* offset +3 within eStruct2001010 */

static void performBeastOutBattleAiTick(u32 r4, u32 r6, u32 r7, u32 r10) {
    /* Check whether the pet's map group is allowed in battle. */
    call_pet_testIsMapGroupAllowed_8141AA8_result petOk =
        call_pet_testIsMapGroupAllowed_8141AA8(r4, A_eStruct2001010, r6, r7);
    if (!petOk.z)
        return;                         /* group not allowed → exit */

    /* One-shot "initialise this battle" flag at eStruct2001010 + 3. */
    u8 *flagAddr = &eStruct2001010.Unk_03;
    if (*flagAddr != 0) {
        *flagAddr = 0;              /* consume the flag */
        call_sub_80468BA();
        call_battleObject_initAIChipQueueSlot_80468C6(1, 0, 0);
        call_battleObject_initAIChipQueueSlot_80468C6(2, 1, 0);
    }

    /* Unconditional per-frame helpers (these set r4-r12, r10). */
    call_battle_callAIDispatch_8046818();
    call_battleObject_updateSpriteGfxForAll_8046854_result gfx =
        call_battleObject_updateSpriteGfxForAll_8046854();
    call_battle_gfx_renderLatticeOrSpinner_811E0BA_result lattice =
        call_battle_gfx_renderLatticeOrSpinner_811E0BA();

    /* r10 (toolkit ptr) is live from updateSpriteGfxForAll; subsequent
     * gate calls read it but do not modify it. */
    Toolkit *toolkitPtr = gfx.r10;

    /* Gate: no cutscene script running (Z must be set). */
    if (!call_IsCutsceneScriptNonNull())
        return;

    /* Gate: overworld player not busy / no cutscene (Z must be set). */
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462())
        return;

    /* Gate: screen fade must be active (Z clear → NE to continue). */
    if (call_IsScreenFadeActive_battle_performBeastOutBattleAiTick_81419A0())
        return;

    /* Gate: chatbox mask flag 0x80 must be clear (Z set → continue). */
    if (!call_chatbox_mask_eFlags2009F38_battle_performBeastOutBattleAiTick_81419A0(0x80))
        return;

    /* Gate: game subsystem index must be 4 (pet subsystem). */
    GameState *gameStatePtr = G(GameState, G(Toolkit, toolkitPtr)->GameStatePtr);
    if (gameStatePtr->SubsystemIndex != 4)
        return;

    /* Decide: beast-out or tick the action cooldown.
     * Uses the live r5 left by renderLatticeOrSpinner. */
    call_battle_canBeastOut_8141AD2_result can =
        call_battle_canBeastOut_8141AD2(lattice.r5);

    if (can.z)
        call_battle_beastSpEvolveStep_8141A10(can.r4, can.r5, can.r6, can.r7);
    else
        call_battleObject_tickBeastOutActionCooldown_8141A70(G(BattleObject, can.r5));
}

/* battle_performBeastOutBattleAiTick_81419A0(r4, r6, r7, r10, lr) */
Next battle_performBeastOutBattleAiTick_81419A0(void) {
    /* register form: the original saves/restores r4-r7 via push {r4-r7,lr}/pop; the wrappers
     * set r5 and battle_beastSpEvolveStep_8141A10 may change r4, r6 and r7 */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    performBeastOutBattleAiTick(R4, R6, R7, R10);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpEvolveStep_8141A10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool z, n; } call_StartCutscene_result;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result call_StartCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result){ R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/*
 * INCOMPLETE PORT: the disassembly does not include loc_8141ABC or loc_8141ACA, the two
 * tail-branch targets of battle_beastSpEvolveStep_8141A10. The adapter below drops those
 * tail branches, so this does not yet reproduce the original's behavior. Convert those
 * two bodies, then branch to them from the adapter.
 *
 * Field offsets are local names (no struct declarations exist for this object). Their
 * game meanings are inferred from how the code uses them.
 */

#define SPEVO_OFS_MODE     0x0B   /* set to 2 on every step */
#define SPEVO_OFS_TIMER    0x0C   /* frames until the next stage action */
#define SPEVO_OFS_LOCK     0x0D   /* nonzero: step is paused */
#define SPEVO_OFS_STAGE    0x10   /* evolution stage; 0x27, 0x13 and 0 start cutscenes */
#define SPEVO_OFS_DONE_27  0x13   /* set once the stage 0x27 cutscene has been started */
#define SPEVO_OFS_DONE_13  0x17   /* set once the stage 0x13 cutscene has been started */

enum {
    SPEVO_RETURN,     /* fall out to the caller */
    SPEVO_TAIL_ABC,   /* StartCutscene left Z clear: original tail-branches to loc_8141ABC */
    SPEVO_TAIL_ACA,   /* stage is none of 0x27, 0x13, 0: original tail-branches to loc_8141ACA */
};

/* Advances one step of the Beast SP-evolve sequence on the object at obj (r5).
 * Returns one of the SPEVO_* exits above. */
static s32 beast_sp_evolve_step(Rec_beast_sp_evolve_step_obj *obj) {
    /* Paused while the lock byte is set. */
    if (obj->unk_0D != 0)
        return SPEVO_RETURN;

    obj->unk_0B = 2;

    /* Count the timer down; act only when it has run out. */
    s32 timer = (s32)obj->unk_0C - 1;
    obj->unk_0C = timer;
    if (timer > 0)
        return SPEVO_RETURN;
    obj->unk_0C = 0;

    /* Step the stage counter down and wait 30 frames before the next stage check. */
    u8 stage = obj->unk_10;
    if (stage != 0) {
        stage = stage - 1;
        obj->unk_10 = stage;
        obj->unk_0C = 30;
    }

    /* Pick the cutscene for the current stage. Each special stage plays once. */
    stage = obj->unk_10;
    u32 cutscene;
    if (stage == 0x27) {
        if (obj->unk_13 != 0)
            return SPEVO_RETURN;
        obj->unk_13 = 1;
        cutscene = 5;
    } else if (stage == 0x13) {
        if (obj->unk_17 != 0)
            return SPEVO_RETURN;
        obj->unk_17 = 1;
        cutscene = 6;
    } else if (stage == 0) {
        cutscene = 7;
    } else {
        return SPEVO_TAIL_ACA;
    }

    /* Start the cutscene. A Z-clear result sends the original to loc_8141ABC. */
    call_StartCutscene_result started = call_StartCutscene(A_beastSpEvolveCutscene_808A128, cutscene);
    return started.z ? SPEVO_RETURN : SPEVO_TAIL_ABC;
}

/* Adapter. Takes the object from r5 and returns with no register outputs.
 * Caveat: the exit code is ignored, so the tail branches to loc_8141ABC and
 * loc_8141ACA are not performed yet (see the note at the top). */
Next battle_beastSpEvolveStep_8141A10(void) {
    (void)beast_sp_evolve_step(G(Rec_beast_sp_evolve_step_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickBeastOutActionCooldown_8141A70 ── */
/* Beast-out action cooldown tick for one battle object. */
void tickBeastOutActionCooldown(BattleObject *battleObject) {
    /* Nothing to do while the object's move sub-state is busy. */
    if (battleObject->MoveSubState != 0)
        return;

    /* Reset the two per-action flags and reload the 30-tick frame counter. */
    battleObject->PanelY = 0;
    battleObject->DirectionFlip = 0;
    battleObject->DirectionAngle = 0x1E;

    /* Count down the action timer. Only act once it has run out. */
    u8 actionTimer = battleObject->PhaseInitialized;
    battleObject->PhaseInitialized = actionTimer - 1;
    if (actionTimer > 1)
        return;

    /* Decrement the secondary counter, stopping at zero. */
    u8 secondaryCounter = battleObject->CurAnimCopy;
    if (secondaryCounter != 0)
        battleObject->CurAnimCopy = secondaryCounter - 1;

    /* Advance the main cooldown. Past 0x50 it clears the secondary counter and waits. */
    u32 nextCooldown = (u32)battleObject->CurAnim + 1;
    if (nextCooldown > 0x50) {
        battleObject->CurAnimCopy = 0;
        return;
    }
    battleObject->CurAnim = nextCooldown;
    battleObject->PhaseInitialized = BATTLE_OBJECT_PHASE_NEXT_STEP;
}

Next battleObject_tickBeastOutActionCooldown_8141A70(void) {
    tickBeastOutActionCooldown(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── pet_testIsMapGroupAllowed_8141AA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_TestPETMenuDataFlag_result_pet_testIsMapGroupAllowed_8141AA8;
/* register form: generated wrapper: TestPETMenuDataFlag has no typed C interface yet */
static inline call_TestPETMenuDataFlag_result_pet_testIsMapGroupAllowed_8141AA8 call_TestPETMenuDataFlag_pet_testIsMapGroupAllowed_8141AA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestPETMenuDataFlag);
    return (call_TestPETMenuDataFlag_result_pet_testIsMapGroupAllowed_8141AA8){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Map-group check for pet_testIsMapGroupAllowed_8141AA8.
 * Result codes: 0 when the map group is listed in the table, 1 otherwise. */
#define MAP_GROUP_LISTED 0u
#define MAP_GROUP_NOT_LISTED 1u

static u32 map_group_result(bool listed) {
    return listed ? MAP_GROUP_LISTED : MAP_GROUP_NOT_LISTED;
}

/* Walk the 0-terminated list of u16 map groups starting at table + offset.
 * Returns LISTED if map_group is found, NOT_LISTED if the terminator is reached first. */
static u32 search_map_group_list(u32 table, u32 offset, u32 map_group) {
    for (;; offset += 2) {
        u32 entry = LD16(table + offset);
        if (entry == 0)
            return map_group_result(false);
        if (entry == map_group)
            return map_group_result(true);
    }
}

/* Head of pet_testIsMapGroupAllowed_8141AA8: a set PET menu flag short-circuits to NOT_LISTED,
 * otherwise search the allowed-group table for the current map group. */
static u32 check_map_group_allowed(void) {
    if (!call_TestPETMenuDataFlag_pet_testIsMapGroupAllowed_8141AA8(1).z)
        return map_group_result(false);
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapId;
    return search_map_group_list(A_byte_8141B08, 0, map_group);
}

/* pet_testIsMapGroupAllowed_8141AA8: head of the check. */
Next pet_testIsMapGroupAllowed_8141AA8(void) {
    R0 = check_map_group_allowed();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* loc_8141ABC: resume the list search with the table pointer (r4), offset (r6) and map group (r7). */
Next loc_8141ABC(void) {
    R0 = search_map_group_list(R4, R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* loc_8141ACA: the group was found, so the result is LISTED. */
Next loc_8141ACA(void) {
    R0 = map_group_result(true);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battle_canBeastOut_8141AD2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battle_canBeastOut_8141AD2(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Map groups where Beast Out is allowed (zero-terminated u16 list at byte_8141B08):
 * 0x0091, 0x0191, 0x0291, 0x0388. */

/* Returns 0 if Beast Out can be used now, 1 if it is blocked.
 * Allowed only when event flag 701 is set, byte 0x11 of the battle
 * object is zero, and the current map group is in the table above. */
static u32 can_beast_out(Rec_can_beast_out_battle_object *battle_object, Toolkit *toolkit) {
    /* EVENT_701 (movflag: r0 = 7, r1 = 1); Z set means the flag is clear */
    if (call_TestEventFlagFromImmediate_battle_canBeastOut_8141AD2(7, 1))
        return 1;

    if (battle_object->unk_11 != 0)
        return 1;

    GameState *game_state = toolkit->GameStatePtr;
    u16 map_group = game_state->MapId;

    for (u32 offset = 0; ; offset += 2) {
        u16 allowed_group = byte_8141B08[offset / sizeof(*byte_8141B08)];
        if (allowed_group == 0)
            return 1;
        if (allowed_group == map_group)
            return 0;
    }
}

/* battle_canBeastOut_8141AD2(r5 = battle object, r10 = toolkit) -> r0, flags NZ from r0 */
Next battle_canBeastOut_8141AD2(void) {
    u32 result = can_beast_out(G(Rec_can_beast_out_battle_object, R5), G(Toolkit, R10));
    R0 = result;
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── beast_spawnObjectsAndSetup_8141F7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; } call_ZeroFillByWord_result_beast_spawnObjectsAndSetup_8141F7C;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_beast_spawnObjectsAndSetup_8141F7C call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_beast_spawnObjectsAndSetup_8141F7C){ R2, R3 };
}

void run_both_steps(void);
/* generated wrapper: sub_814189A calls its typed function run_both_steps directly (C values, no guest registers) */
static inline void call_sub_814189A(void) {
    run_both_steps();
}

typedef struct { u32 r0, r4, r5; } call_battle_getEnemyIndexFromMapGroup_8142080_result_beast_spawnObjectsAndSetup_8141F7C;
/* register form: generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 has no typed C interface yet */
static inline call_battle_getEnemyIndexFromMapGroup_8142080_result_beast_spawnObjectsAndSetup_8141F7C call_battle_getEnemyIndexFromMapGroup_8142080_beast_spawnObjectsAndSetup_8141F7C(void) {
    GUEST_CALL(battle_getEnemyIndexFromMapGroup_8142080);
    return (call_battle_getEnemyIndexFromMapGroup_8142080_result_beast_spawnObjectsAndSetup_8141F7C){ R0, R4, R5 };
}

typedef struct { u32 r0, r4, r5, r7; } call_beast_getMapGroupIdBase_result;
/* register form: generated wrapper: beast_getMapGroupIdBase has no typed C interface yet */
static inline call_beast_getMapGroupIdBase_result call_beast_getMapGroupIdBase(u32 r0) {
    R0 = r0;
    GUEST_CALL(beast_getMapGroupIdBase);
    return (call_beast_getMapGroupIdBase_result){ R0, R4, R5, R7 };
}

typedef struct { u32 r1, r3; bool z, n, v; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R1, R2, R3 };
}

typedef struct { u32 r5; } call_beast_setSpawnCoords_result;
/* register form: generated wrapper: beast_setSpawnCoords has no typed C interface yet */
static inline call_beast_setSpawnCoords_result call_beast_setSpawnCoords_beast_spawnObjectsAndSetup_8141F7C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(beast_setSpawnCoords);
    return (call_beast_setSpawnCoords_result){ R5 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_SpawnObjectsFromList_result;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result call_SpawnObjectsFromList(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r5; } call_StartCutscene_result_beast_spawnObjectsAndSetup_8141F7C;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_beast_spawnObjectsAndSetup_8141F7C call_StartCutscene_beast_spawnObjectsAndSetup_8141F7C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_beast_spawnObjectsAndSetup_8141F7C){ R2, R5 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u8 read_elevator_hover_flag(void);
/* generated wrapper: owMapObject_isHoveringElevator_0809E3A2 calls its typed function read_elevator_hover_flag directly (C values, no guest registers) */
static inline bool call_owMapObject_isHoveringElevator_0809E3A2(void) {
    u8 result = read_elevator_hover_flag();
    return ((u32)result) == 0;
}

/* register form: generated wrapper: gameState_setUnk09_8001172 has no typed C interface yet */
static inline void call_gameState_setUnk09_8001172(u32 r0) {
    R0 = r0;
    GUEST_CALL(gameState_setUnk09_8001172);
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

/* Constants for the movflag halves: movflag EVENT_700 sets r0 = 7, r1 = 0. */
#define FLAG_EVENT_700_R0 7
#define FLAG_EVENT_700_R1 0
#define FLAG_EVENT_702_R0 7
#define FLAG_EVENT_702_R1 2

/* Battle-object setup for the beast room. Clears the saved buffer when the
 * stored spawn data no longer matches, spawns map objects for every group whose
 * flag is clear, then runs the one-off cutscene and elevator hooks. */
static void beast_spawnObjectsAndSetup(Toolkit *battle_obj) {
    GameState *spawn_data = battle_obj->GameStatePtr;
    u32 saved_a = spawn_data->MapGroup;
    u32 saved_b = spawn_data->LastMapGroup;
    u32 saved_x = spawn_data->MapNumber << 2;
    u32 saved_y = spawn_data->LastMapNumber << 2;

    /* Reset the saved buffer unless EVENT_700 is clear and both pairs match. */
    bool event700_set = !call_TestEventFlagFromImmediate(FLAG_EVENT_700_R0, FLAG_EVENT_700_R1).z;
    if (event700_set || saved_a != saved_b || saved_x != saved_y) {
        call_ZeroFillByWord(A_unk_2000BE0, ZERO_FILL_BEAST_OBJECT_BUFFER);
        call_sub_814189A();
    }

    /* Spawn an overworld object for each map group whose flag is clear.
     * r2 is carried from one spawn call to the next, starting from saved_a. */
    u32 group_index = call_battle_getEnemyIndexFromMapGroup_8142080_beast_spawnObjectsAndSetup_8141F7C().r0;
    u32 entry = off_8141B18[group_index];
    u32 carried_r2 = saved_a;
    for (u32 group = 0; LD32(entry) != 0; group++, entry += 4) {
        u32 map_group_base = call_beast_getMapGroupIdBase(group).r0;
        call_TestEventFlag_result flag = call_TestEventFlag(map_group_base);
        if (flag.z) {
            call_SpawnOverworldMapObject_result spawn =
                call_SpawnOverworldMapObject(0xD, flag.r1, carried_r2, flag.r3, group);
            carried_r2 = spawn.r2;
        }
    }

    /* Place the spawn point and load this group's object list. */
    u32 coord_index = call_battle_getEnemyIndexFromMapGroup_8142080_beast_spawnObjectsAndSetup_8141F7C().r0;
    u8 coord = dword_8142044[coord_index];
    call_beast_setSpawnCoords_beast_spawnObjectsAndSetup_8141F7C(coord, 0xF);
    call_battle_getEnemyIndexFromMapGroup_8142080_result_beast_spawnObjectsAndSetup_8141F7C enemy =
        call_battle_getEnemyIndexFromMapGroup_8142080_beast_spawnObjectsAndSetup_8141F7C();
    u32 object_list = off_8141B24[enemy.r0];
    call_SpawnObjectsFromList(object_list, enemy.r5);

    /* One-off cutscene, gated by EVENT_702. */
    if (!call_TestEventFlagFromImmediate(FLAG_EVENT_702_R0, FLAG_EVENT_702_R1).z) {
        call_StartCutscene_beast_spawnObjectsAndSetup_8141F7C(A_beastRoomOneOffCutscene_8089DF4, 0);
        call_ClearEventFlagFromImmediate(FLAG_EVENT_702_R0, FLAG_EVENT_702_R1);
    }

    /* Elevator hover hook. */
    if (!call_owMapObject_isHoveringElevator_0809E3A2()) {
        call_gameState_setUnk09_8001172(0x54);
        call_reqBBS_setFlag_e17b0f7_8140A00();
    }

    call_ClearEventFlagFromImmediate(FLAG_EVENT_700_R0, FLAG_EVENT_700_R1);
}

/* The original pushes r4-r7 on entry and pops them on exit. The callee
 * wrappers overwrite r4-r7 with their own results, so save them first
 * and restore them after the call. */
Next beast_spawnObjectsAndSetup_8141F7C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    beast_spawnObjectsAndSetup(G(Toolkit, R10));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_814204C ── */
/* sub_814204C: push {r4-r7,lr} / pop {r4-r7,pc}.
 * Saves and restores r4-r7 and returns to the caller through lr.
 * The saved registers are never changed, so the body does nothing. */
static void return_to_caller_unchanged_sub_814204C(void) {
}

/* sub_814204C(lr) -> (none). Preserves r4-r7 and returns. */
Next sub_814204C(void) {
    return_to_caller_unchanged_sub_814204C();
    RETURN_TO_CALLER();
}

/* ── battle_getAIDataForEnemyIndex_8142050 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_enemy_index_for_map_group(void);
/* generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 calls its typed function find_enemy_index_for_map_group directly (C values, no guest registers) */
static inline u32 call_battle_getEnemyIndexFromMapGroup_8142080(void) {
    return find_enemy_index_for_map_group();
}

/* battle_getAIDataForEnemyIndex_8142050: 08142050-08142068 THUMB, bn6f asm37_1.s:684 */

/* Returns the AI data pointer for an enemy index. The map group comes from
 * battle_getEnemyIndexFromMapGroup, and the per-index offset is index * 4.
 * The original keeps r4 (the index * 4 offset) live across the call, so the
 * offset is computed here and the callee's returned r4 is not used. */
static u32 battle_ai_data_for_enemy_index(u32 enemy_index) {
    u32 index_offset = enemy_index << 2;
    u32 map_group = call_battle_getEnemyIndexFromMapGroup_8142080();

    /* Table of per-group pointers, then the per-enemy-index entry. */
    u32 group_table = off_8141B18[map_group];
    return LD32(group_table + index_offset);
}

/* Thin adapter: r0 = enemy index -> r7 = AI data pointer.
 * r4 is restored to its entry value, as the original's pop does. */
Next battle_getAIDataForEnemyIndex_8142050(void) {
    u32 entry_r4 = R4;
    R7 = battle_ai_data_for_enemy_index(R0);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── battle_getAIDataPtr_8142068 ── */
/* Address of the AI data record for battle slot `slot`.
 * Records are 0x28 bytes each, packed from unk_2000BE0. */
#define AI_DATA_RECORD_SIZE 0x28

u32 ai_data_record_ptr(u32 slot) {
    return A_unk_2000BE0 + slot * AI_DATA_RECORD_SIZE;
}

/* battle_getAIDataPtr_8142068(r0 = slot) -> r6 */
Next battle_getAIDataPtr_8142068(void) {
    R6 = ai_data_record_ptr(R0);
    RETURN_TO_CALLER();
}

/* ── beast_clearSpawnCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: beast_setSpawnCoords has no typed C interface yet */
static inline void call_beast_setSpawnCoords(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(beast_setSpawnCoords);
}

/* Spawn coordinate y used when the spread attack is reset (the default pair is (0, this)). */
#define SPAWN_COORD_RESET_Y 0xF

/* Reset the spawn coordinates to the default pair (0, SPAWN_COORD_RESET_Y) and return 0. */
static u32 clear_spawn_coords(void) {
    call_beast_setSpawnCoords(0, SPAWN_COORD_RESET_Y);
    return 0;
}

/* beast_clearSpawnCoords: no arguments. Result r0 = 0, which sets Z and clears N. */
Next beast_clearSpawnCoords(void) {
    R0 = clear_spawn_coords();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getEnemyIndexFromMapGroup_8142080 ── */
/* battle_getEnemyIndexFromMapGroup_8142080
 * Looks up the current map in the zero-terminated u16 table byte_81420A8 and
 * returns the matching entry's index, or MAP_NOT_IN_TABLE if there is none. */
u32 find_enemy_index_for_map_group(void) {
    enum { MAP_NOT_IN_TABLE = 0xFF };

    GameState *game_state = eToolkit.GameStatePtr;
    /* a halfword read starting at MapGroup, so it also covers the byte after it */
    u16 map_id = *(const u16 *)&game_state->MapGroup;

    for (u32 index = 0;; index++) {
        u16 entry = byte_81420A8[index];
        if (entry == 0)                 /* end of table: the map is not listed */
            return MAP_NOT_IN_TABLE;
        if (entry == map_id)
            return index;
    }
}

/* battle_getEnemyIndexFromMapGroup_8142080 -> result
 * The original restores its saved registers, so only the result is written. */
Next battle_getEnemyIndexFromMapGroup_8142080(void) {
    R0 = find_enemy_index_for_map_group();
    RETURN_TO_CALLER();
}

/* ── battle_getShiftedEnemyTableByte_81420B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_enemy_index_for_map_group(void);
/* generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 calls its typed function find_enemy_index_for_map_group directly (C values, no guest registers) */
static inline u32 call_sub_8142080(void) {
    return find_enemy_index_for_map_group();
}

/* Look up the byte for the current map group's enemy in the table at dword_81420C4
 * and return it in bits 16-23. */
u32 get_shifted_enemy_table_byte(void) {
    u32 enemy_index = call_sub_8142080();
    return dword_81420C4[enemy_index] << 16;
}

/* battle_getShiftedEnemyTableByte_81420B0: r10 -> r0 (r4-r7 preserved) */
Next battle_getShiftedEnemyTableByte_81420B0(void) {
    R0 = get_shifted_enemy_table_byte();
    RETURN_TO_CALLER();
}

/* ── getSetFlagCount ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_TestEventFlag_result_getSetFlagCount;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_getSetFlagCount call_TestEventFlag_getSetFlagCount(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_getSetFlagCount){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Count how many event flags in a table entry are set.
 * Each 4-byte entry is { u16 firstFlag; u16 flagCount }, selected by table_index.
 * Returns the number of flags that are set. */
u32 count_set_event_flags(u32 table_index) {
    u16 *entry = G(u16, A_byte_8142120 + (table_index << 2));
    u32 set_count = 0;

    for (s32 i = 0; i < (s32)entry[1]; i++) {
        u32 flag = (u32)*entry + i;
        /* TestEventFlag: Z clear when the flag is set */
        if (!call_TestEventFlag_getSetFlagCount(flag).z)
            set_count++;
    }
    return set_count;
}

/* getSetFlagCount(r0 = table index) -> r0 = number of set flags */
Next getSetFlagCount(void) {
    R0 = count_set_event_flags(R0);
    RETURN_TO_CALLER();
}

/* ── beast_getMapGroupIdBase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 enemy_index, local_index; } call_battle_getEnemyIndexFromMapGroup_8142080_result_beast_getMapGroupIdBase;
/* register form: generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 has no typed C interface yet */
static inline call_battle_getEnemyIndexFromMapGroup_8142080_result_beast_getMapGroupIdBase call_battle_getEnemyIndexFromMapGroup_8142080_beast_getMapGroupIdBase(void) {
    GUEST_CALL(battle_getEnemyIndexFromMapGroup_8142080);
    return (call_battle_getEnemyIndexFromMapGroup_8142080_result_beast_getMapGroupIdBase){ R0, R4 };
}

/* ID base for the current map group: the value from a small table, picked by
 * the map group's table index, plus the caller's local index (as it stands
 * after the lookup). */
static u32 map_group_id_base(void) {
    call_battle_getEnemyIndexFromMapGroup_8142080_result_beast_getMapGroupIdBase lookup =
        call_battle_getEnemyIndexFromMapGroup_8142080_beast_getMapGroupIdBase();
    u32 entry_offset = lookup.enemy_index << 2;
    u32 group_base = byte_8142120[entry_offset / sizeof(*byte_8142120)]; /* ROM table of ID bases, 4-byte entries */
    return group_base + lookup.local_index;
}

/* beast_getMapGroupIdBase(r0 = local index, r10 = battle state) -> r0
 * The original saves r4 on the stack, sets r4 = r0 before the callee call,
 * and restores the saved r4 on return (pop). */
Next beast_getMapGroupIdBase(void) {
    /* register form: the local index is carried through the callee in r4, and its
     * wrapper has no parameter for r4, so it must be placed in R4 directly */
    u32 saved_r4 = R4;
    R4 = R0;
    R0 = map_group_id_base();
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_clearEnemyFlagRange_8142102 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_enemy_index_for_map_group(void);
/* generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 calls its typed function find_enemy_index_for_map_group directly (C values, no guest registers) */
static inline u32 call_battle_getEnemyIndexFromMapGroup_8142080_battle_clearEnemyFlagRange_8142102(void) {
    return find_enemy_index_for_map_group();
}

typedef struct { u32 r1, r2, r3; } call_ClearEventFlagRange_result_battle_clearEnemyFlagRange_8142102;
/* register form: generated wrapper: ClearEventFlagRange has no typed C interface yet */
static inline call_ClearEventFlagRange_result_battle_clearEnemyFlagRange_8142102 call_ClearEventFlagRange_battle_clearEnemyFlagRange_8142102(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(ClearEventFlagRange);
    return (call_ClearEventFlagRange_result_battle_clearEnemyFlagRange_8142102){ R1, R2, R3 };
}

/* Clear the event flags for the current enemy group.
 * The group's index selects a 4-byte entry in the table at A_byte_8142120.
 * The entry's first halfword is passed as r0 and its second as r2 to ClearEventFlagRange. */
void clear_enemy_flag_range(void) {
    u32 enemy_index = call_battle_getEnemyIndexFromMapGroup_8142080_battle_clearEnemyFlagRange_8142102();
    u16 *entry = G(u16, A_byte_8142120 + enemy_index * 4);
    u32 first_flag = *entry;
    u32 second_flag = entry[1];
    call_ClearEventFlagRange_battle_clearEnemyFlagRange_8142102(first_flag, second_flag);
}

/* 08142102: battle_clearEnemyFlagRange_8142102 (no inputs, no outputs) */
Next battle_clearEnemyFlagRange_8142102(void) {
    clear_enemy_flag_range();
    RETURN_TO_CALLER();
}

/* ── clearScenarioEffectState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_ZeroFillByWord_result_clearScenarioEffectState;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_clearScenarioEffectState call_ZeroFillByWord_clearScenarioEffectState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_clearScenarioEffectState){ R2 };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_clearScenarioEffectState;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_clearScenarioEffectState call_SetEventFlagFromImmediate_clearScenarioEffectState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_clearScenarioEffectState){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears the 0x40-byte scenario effect block at eScenarioEffectState2000780 + 8,
 * then sets event flag EVENT_740. Returns 0, the value the original leaves in r0. */
static u32 clear_scenario_effect_state(void) {
    u32 effect_block = A_eScenarioEffectState2000780 + 8;

    call_ZeroFillByWord_clearScenarioEffectState(effect_block, 0x40);
    /* movflag EVENT_740: flag group 7, bit 0x40 */
    call_SetEventFlagFromImmediate_clearScenarioEffectState(7, 0x40);
    return 0;
}

/* clearScenarioEffectState() -> r0 = 0, flags N/Z from r0 */
Next clearScenarioEffectState(void) {
    R0 = clear_scenario_effect_state();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_disableScenarioEffect ── */
/* Clear the scenario effect's active flag (byte at +0xD of eScenarioEffectState2000780). */
#define SCENARIO_EFFECT_ACTIVE_OFFSET 0xD

static void disable_scenario_effect(void) {
    ST8(A_eScenarioEffectState2000780 + SCENARIO_EFFECT_ACTIVE_OFFSET, 0);
}

/* e_disableScenarioEffect(void) -> r0 = 0 */
Next e_disableScenarioEffect(void) {
    disable_scenario_effect();
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── e_scenarioEffectEnable ── */
/* Scenario effect enable flag: the byte at A_eScenarioEffectState2000780 + 0xD. */
#define SCENARIO_EFFECT_ENABLE_FLAG byte_200078D

/* Turn the scenario effect on by setting its enable byte to 1. */
static void enable_scenario_effect(void) {
    SCENARIO_EFFECT_ENABLE_FLAG = 1;
}

/* e_scenarioEffectEnable: 0814215A-08142166 THUMB, bn6f asm37_1.s:905
 * inputs: lr; outputs: none; clobbers: nz r0; preserved: r4-r7 */
Next e_scenarioEffectEnable(void) {
    enable_scenario_effect();
    RETURN_TO_CALLER();
}

/* ── scenario_setEffectState0E ── */
/* Store one byte into the scenario effect state block at offset 0x0E.
 * No struct field is known at this offset, so the offset is kept as a named
 * constant. The original loads the block address and restores its registers,
 * so only the store is visible. */
static void scenario_set_effect_state_0E(u8 value) {
    const u32 effect_state_byte_offset = 0xE; /* byte 0x0E of the effect state block */
    u8 *effect_state_block = eScenarioEffectState2000780;
    effect_state_block[effect_state_byte_offset] = value;
}

/* scenario_setEffectState0E(value) -> no results; the caller's other registers are preserved */
Next scenario_setEffectState0E(void) {
    scenario_set_effect_state_0E((u8)R0);
    RETURN_TO_CALLER();
}

/* ── battleScenarioEffect_isActive_814216E ── */
/* Returns the active flag of the scenario effect state: nonzero while a
 * scenario effect is running. Callers only test it for zero or nonzero. */
u32 scenario_effect_is_active(void) {
    return byte_200078E;
}

/* battleScenarioEffect_isActive_814216E(lr) -> result, flags NZ from the result.
 * The saved registers are restored by the original's pop, so they are left alone here. */
Next battleScenarioEffect_isActive_814216E(void) {
    R0 = scenario_effect_is_active();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── scenarioEffectAdvanceStep_8142178 ── */
/* Bump the scenario effect step counter (a byte; wraps at 8 bits). */
void scenario_effect_advance_step(void) {
    /* Scenario effect step counter byte */
    u32 step = byte_200078E;

    byte_200078E = step + 1;
}

/* scenarioEffectAdvanceStep_8142178() -> nothing (r4-r7 preserved) */
Next scenarioEffectAdvanceStep_8142178(void) {
    scenario_effect_advance_step();
    RETURN_TO_CALLER();
}

/* ── e_scenarioEffectDecrementCounter ── */
/* Count the current scenario effect's counter down by one (wraps from 0 to 0xFF). */
static void decrement_scenario_effect_counter(void) {
    /* Counter byte at offset 0xE of the scenario effect state */
    u8 counter = byte_200078E;
    byte_200078E = counter - 1;
}

/* e_scenarioEffectDecrementCounter()
 * The caller's saved object pointer is restored by the original's pop, so it is left as the caller had it. */
Next e_scenarioEffectDecrementCounter(void) {
    decrement_scenario_effect_counter();
    RETURN_TO_CALLER();
}

/* ── battle_checkScenarioEffectActive_8142190 ── */
/* Reads the scenario effect state byte at the given address.
 * Returns the byte; the caller's flags come from it (Z set when it is zero). */
u32 read_scenario_effect_byte(u8 *effect_state_address) {
    return *effect_state_address;
}

/* battle_checkScenarioEffectActive_8142190(r0 = offset) -> r0, flags NZ from r0.
 * The effect state slot sits at a fixed 0x10 displacement from the scenario effect state base. */
Next battle_checkScenarioEffectActive_8142190(void) {
    R0 = read_scenario_effect_byte(G(u8, A_eScenarioEffectState2000780 + 0x10 + R0));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_scenarioEffectStateCountersAnySet ── */
enum {
    FIRST_EFFECT_COUNTER = 0x10,
    EFFECT_COUNTER_COUNT = 4
};

typedef struct {
    u32 sum;
    u32 last_byte;
} EffectCounterTotals;

/* Sum all four scenario effect counters, retaining the last counter read. */
static EffectCounterTotals sum_effect_state_counters(void) {
    EffectCounterTotals totals = { 0, 0 };

    for (u32 i = FIRST_EFFECT_COUNTER;
         i < FIRST_EFFECT_COUNTER + EFFECT_COUNTER_COUNT; ++i) {
        totals.last_byte = eScenarioEffectState2000780[i];
        totals.sum += totals.last_byte;
    }

    return totals;
}

/* Return the sum and final counter, with Z set when all counters are zero. */
Next e_scenarioEffectStateCountersAnySet(void) {
    EffectCounterTotals totals = sum_effect_state_counters();
    R0 = totals.sum;
    R1 = totals.last_byte;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutTickCountdown_81421B2 ── */
/* Decrement the 8-bit effect counter at eScenarioEffectState2000780[slot + 0x10]
 * if it is nonzero. Returns the new value as r0 (0 when the counter was already
 * zero) and as r2 (count - 1, which wraps to 0xFFFFFFFF when the count was zero). */
#define EFFECT_COUNTER_OFFSET 0x10

typedef struct {
    u32 r0;
    u32 r2;
} CounterStep;

static CounterStep decrement_effect_counter(u32 slot) {
    u8 *counter_addr = &eScenarioEffectState2000780[slot + 16];
    u32 count = *counter_addr;
    CounterStep step;

    step.r2 = count - 1;               /* wraps to 0xFFFFFFFF when count is 0 */
    if (count == 0) {
        step.r0 = 0;                   /* nothing to decrement; leave memory alone */
        return step;
    }
    *counter_addr = step.r2;
    step.r0 = step.r2;
    return step;
}

/* battleObject_beastOutTickCountdown_81421B2(r0 = slot, lr = return address) -> r0, r2; r5 is untouched */
Next battleObject_beastOutTickCountdown_81421B2(void) {
    CounterStep step = decrement_effect_counter(R0);
    R0 = step.r0;
    R2 = step.r2;
    RETURN_TO_CALLER();
}

/* ── e_setScenarioEffectStateB ── */
/* Set byte 0xB of the scenario effect state struct at 0x2000780 (byte_200078B). */
void set_scenario_effect_state_b(u8 value) {
    byte_200078B = value;
}

/* e_setScenarioEffectStateB(r0 = value); r4-r7 are left as the caller had them */
Next e_setScenarioEffectStateB(void) {
    set_scenario_effect_state_b((u8)R0);
    RETURN_TO_CALLER();
}

/* ── battle_getScenarioEffectStateField_81421D0 ── */
/* Read the scenario-effect state byte at 0x200078B (base 0x2000780 + offset 0xB).
 * Returns it zero-extended. r4-r6 are restored by the original's pop, so they are untouched. */
u32 read_scenario_effect_state_byte(void) {
    return LD8(A_eScenarioEffectState2000780 + 0xB);
}

/* battle_getScenarioEffectStateField_81421D0() -> r0 */
Next battle_getScenarioEffectStateField_81421D0(void) {
    R0 = read_scenario_effect_state_byte();
    RETURN_TO_CALLER();
}

/* ── battleObject_scenarioEffectStateAddr_81421D8 ── */
/* Offset of the sub-struct inside the scenario effect state. */
enum { SCENARIO_EFFECT_SUBSTRUCT_OFFSET = 0x18 };

/* Address of the sub-struct inside scenario effect state 2000780. */
u32 scenario_effect_state_addr(void) {
    return A_eScenarioEffectState2000780 + SCENARIO_EFFECT_SUBSTRUCT_OFFSET;
}

/* battleObject_scenarioEffectStateAddr_81421D8(lr = return) -> r0 = sub-struct address */
Next battleObject_scenarioEffectStateAddr_81421D8(void) {
    R0 = scenario_effect_state_addr();
    RETURN_TO_CALLER();
}

/* ── getField0x18OfScenarioEffectState2000780_81421e0 ── */
/* Reads the field at offset 0x18 of the scenario effect state.
 * The other saved registers pass through untouched. */
u32 read_scenario_effect_state_field_18(void) {
    /* Scenario effect state field at offset 0x18 */
    return byte_2000798;
}

/* inputs: lr (unused)   outputs: r0 (r4-r7 preserved) */
Next getField0x18OfScenarioEffectState2000780_81421e0(void) {
    R0 = read_scenario_effect_state_field_18();
    RETURN_TO_CALLER();
}

/* ── scenarioEffect_isEntryRegistered_81421E8 ── */
/* Result of scanning the scenario effect slot table for a value.
 * found: 1 if the value was in the table, else 0.
 * last:  the matching value when found, else 0 (the terminating entry). */
typedef struct {
    u32 found;
    u32 last;
} SlotSearch;

/* Walk the scenario effect state table (4-byte stride, value at +0x18)
 * until a zero entry ends the list or a matching value is found. */
static SlotSearch find_effect_slot(u32 target) {
    u32 slot = A_eScenarioEffectState2000780;
    u32 value = LD32(slot + 0x18);

    while (value != 0) {
        if (value == target) {
            SlotSearch hit = { 1, value };
            return hit;
        }
        slot += 4;
        value = LD32(slot + 0x18);
    }

    SlotSearch miss = { 0, 0 };
    return miss;
}

/* scenarioEffect_isEntryRegistered_81421E8(r0 = target) -> r0 = found (0/1), r1 = matching value or 0; sets N/Z from r0.
 * r4-r6 are restored by the original's pop, so they are left untouched here. */
Next scenarioEffect_isEntryRegistered_81421E8(void) {
    SlotSearch search = find_effect_slot(R0);
    R0 = search.found;
    R1 = search.last;
    SET_FLAGS_NZ(search.found);
    RETURN_TO_CALLER();
}

/* ── sub_8142204 ── */
/* Table of 4 bytes stored little-endian at dword_8142220: 0x00, 0x0A, 0x14, 0x1E. */

/* Append one entry to the scenario effect log. The log counter lives at
 * offset 0x28 of the scenario effect state; each entry is a 32-bit word at
 * 0x2C + counter * 4 and holds the table byte selected by `index`. */
static void append_scenario_effect_entry(u32 index) {
    u32 state = A_eScenarioEffectState2000780;
    u32 counterOffset = A_byte_20007A8 - 0x2000780;

    u32 counter = LD32(state + counterOffset);
    ST32(state + counterOffset, counter + 1);

    u32 entryOffset = (counter << 2) + 0x2C;
    u32 value = dword_8142220[index];
    ST32(state + entryOffset, value);
}

/* sub_8142204(r0 = index). The original pushes and pops r5, so the caller's
 * r5 is returned unchanged; this adapter does not write R5. */
Next sub_8142204(void) {
    append_scenario_effect_entry(R0);
    RETURN_TO_CALLER();
}

/* ── e_popScenarioEffectEntry ── */
/* The scenario effect stack: a count at byte_20007A8 (+0x28) and the entries from +0x2C. */
#define SCENARIO_EFFECT_STACK_ENTRIES (A_eScenarioEffectState2000780 + 0x2C)

/* Pop the newest scenario effect entry. Returns 0 if the stack is empty. */
static u32 pop_scenario_effect_entry(void) {
    s32 count = (s32)byte_20007A8;
    if (count <= 0)
        return 0;

    u32 top = (u32)count - 1;
    byte_20007A8 = top;
    return LD32(SCENARIO_EFFECT_STACK_ENTRIES + top * 4);
}

/* e_popScenarioEffectEntry() -> r0 = popped entry (0 if none), c and v clear.
 * r5 is saved and restored by the original, so it is left untouched. */
Next e_popScenarioEffectEntry(void) {
    R0 = pop_scenario_effect_entry();
    SET_FLAGS_ADD(R0, 0); /* mov r0, r6 clears C and V; N/Z follow the entry */
    RETURN_TO_CALLER();
}

/* ── e_clearScenarioEffectStateFlag ── */
/* Clear the scenario-effect state flag: a zero word at offset 0x28 in the
 * scenario-effect state block. The original saves and restores r5 around
 * its use, so the caller's r5 is left unchanged. */
static void clear_scenario_effect_state_flag(void) {
    u32 state = A_eScenarioEffectState2000780;
    ST32(state + (A_byte_20007A8 - 0x2000780), 0);
}

/* e_clearScenarioEffectStateFlag: 0814223E, inputs lr, outputs none (r5 preserved) */
Next e_clearScenarioEffectStateFlag(void) {
    clear_scenario_effect_state_flag();
    RETURN_TO_CALLER();
}

/* ── battleObject_perFrameUpdate_8142248 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_beast_out_availability(void);
/* generated wrapper: battle_getBeastOutAvailability_81422BE calls its typed function get_beast_out_availability directly (C values, no guest registers) */
static inline bool call_battle_getBeastOutAvailability_81422BE(void) {
    u32 result = get_beast_out_availability();
    return result == 0;
}

work_area_init_result do_work_area_init(void);
/* generated wrapper: initWorkArea5_80468BA calls its typed function do_work_area_init directly (C values, no guest registers) */
static inline void call_initWorkArea5_80468BA(void) {
    do_work_area_init();
}

AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6_battleObject_perFrameUpdate_8142248(u32 owner, u32 index, u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

void run_ai_dispatch(void);
/* generated wrapper: battle_callAIDispatch_8046818 calls its typed function run_ai_dispatch directly (C values, no guest registers) */
static inline void call_battle_callAIDispatch_8046818_battleObject_perFrameUpdate_8142248(void) {
    run_ai_dispatch();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_updateSpriteGfxForAll_8046854_result_battleObject_perFrameUpdate_8142248;
/* register form: generated wrapper: battleObject_updateSpriteGfxForAll_8046854 has no typed C interface yet */
static inline call_battleObject_updateSpriteGfxForAll_8046854_result_battleObject_perFrameUpdate_8142248 call_battleObject_updateSpriteGfxForAll_8046854_battleObject_perFrameUpdate_8142248(void) {
    GUEST_CALL(battleObject_updateSpriteGfxForAll_8046854);
    return (call_battleObject_updateSpriteGfxForAll_8046854_result_battleObject_perFrameUpdate_8142248){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void battleObject_emptyStub(void);
/* generated wrapper: battleObject_emptyStub_8142C90 calls its typed function battleObject_emptyStub directly (C values, no guest registers) */
static inline void call_battleObject_emptyStub_8142C90(void) {
    battleObject_emptyStub();
}

/* Scenario effect state: the byte at +0x3 asks for a one-time AI chip queue reset. */
#define SCENARIO_EFFECT_RESET_FLAG_OFS 0x3

/* Per-frame battle object update. The beast-out check gates the AI work. When it passes,
 * a pending reset flag is consumed once (re-initialising the AI chip queue), then AI dispatch
 * and sprite graphics run. The empty stub is called on every path. */
static void battleObject_perFrameUpdate(void) {
    bool avail =
        call_battle_getBeastOutAvailability_81422BE();

    if (avail) {
        u8 *state = eScenarioEffectState2000780;

        if (state[3] != 0) {
            state[3] = 0;
            call_initWorkArea5_80468BA();
            call_battleObject_initAIChipQueueSlot_80468C6_battleObject_perFrameUpdate_8142248(3, 0, 0);
        }

        call_battle_callAIDispatch_8046818_battleObject_perFrameUpdate_8142248();
        call_battleObject_updateSpriteGfxForAll_8046854_battleObject_perFrameUpdate_8142248();
    }

    call_battleObject_emptyStub_8142C90();
}

/* battleObject_perFrameUpdate_8142248: no arguments beyond r10 (consumed by the wrappers).
 * Results are left in r8-r12 by the callees; r0 and the flags are clobbered. */
Next battleObject_perFrameUpdate_8142248(void) {
    battleObject_perFrameUpdate();
    RETURN_TO_CALLER();
}

/* ── soulWeapons_setStateForCurrentMap_814227A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 list_index;   /* soul-weapon list position of this map, 0xFF when not listed */
    u32 list_entry;   /* second output of the lookup, not used here */
} call_GetSoulWeaponsMapIndex_result;
/* register form: generated wrapper: GetSoulWeaponsMapIndex has no typed C interface yet */
static inline call_GetSoulWeaponsMapIndex_result call_GetSoulWeaponsMapIndex(void) {
    GUEST_CALL(GetSoulWeaponsMapIndex);
    return (call_GetSoulWeaponsMapIndex_result){ R0, R5 };
}

/* Look up this map's soul-weapon effect value and store it in the scenario
 * effect state. Returns 0. */
u32 store_soul_weapon_effect(void) {
    call_GetSoulWeaponsMapIndex_result lookup = call_GetSoulWeaponsMapIndex();

    /* Table of u32 entries indexed by the soul-weapon list position. */
    u32 effect_value = byte_8142294[lookup.list_index];

    /* The store always goes to the fixed scenario state address, not to
     * anything the lookup returned. */
    dword_2000790 = effect_value;
    return 0;
}

/* soulWeapons_setStateForCurrentMap_814227A(): no inputs beyond the call;
 * the callee-saved values are left unchanged. */
Next soulWeapons_setStateForCurrentMap_814227A(void) {
    R0 = store_soul_weapon_effect();
    RETURN_TO_CALLER();
}

/* ── e_clearScenarioEffectValue ── */
/* e_clearScenarioEffectValue: 081422B4-081422BE THUMB, bn6f asm37_1.s:1155
 * Zeroes the scenario effect value (the dword at offset 0x10 of the
 * scenario effect state). */
void clear_scenario_effect_value(void) {
    /* The header lists no definition or member for the scenario effect state at this offset */
    dword_2000790 = 0;
}

/* Thin adapter: no register arguments are read; LR is used only by RETURN_TO_CALLER. */
Next e_clearScenarioEffectValue(void) {
    clear_scenario_effect_value();
    RETURN_TO_CALLER();
}

/* ── battle_getBeastOutAvailability_81422BE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PetMenuFlagTest test_pet_menu_flag(u32 mask);
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline bool call_TestPETMenuDataFlag(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return result.result == 0;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battle_getBeastOutAvailability_81422BE(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

u32 get_soul_weapons_map_index(Toolkit *toolkit);
u32 soul_weapon_base_value(void);

enum {
    PET_MENU_FLAG_BEAST_OUT_LOCK = 1,
    SOUL_WEAPON_MAP_NOT_FOUND = 0xFF
};

/* Returns 0 if the Beast Out is available, 1 if it is not.
 * Unavailable when the PET menu data flag 1 is set, when no soul weapon map
 * index exists, or when either the base event flag or the per-weapon
 * event flag is clear. */
u32 get_beast_out_availability(void) {
    u32 soulWeaponIndex;
    u32 baseEventFlag;
    u32 weaponEventFlag;

    /* PET menu data flag set: not available */
    if (!call_TestPETMenuDataFlag(PET_MENU_FLAG_BEAST_OUT_LOCK))
        return 1;

    soulWeaponIndex = get_soul_weapons_map_index(&eToolkit);
    if (soulWeaponIndex == SOUL_WEAPON_MAP_NOT_FOUND)
        return 1;

    baseEventFlag = soul_weapon_base_value();
    if (call_TestEventFlag_battle_getBeastOutAvailability_81422BE(baseEventFlag))
        return 1;

    /* Per-soul-weapon event flag table (u16 entries) */
    weaponEventFlag = byte_81422F8[soulWeaponIndex];
    if (call_TestEventFlag_battle_getBeastOutAvailability_81422BE(weaponEventFlag))
        return 1;

    return 0;
}

/* battle_getBeastOutAvailability_81422BE() -> r0 (0 = available), Z flag from r0 */
Next battle_getBeastOutAvailability_81422BE(void) {
    R0 = get_beast_out_availability();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── soulWeapons_apply_8142510 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5; } call_SetEventFlagRangeFromImmediate_result;
/* register form: generated wrapper: SetEventFlagRangeFromImmediate has no typed C interface yet */
static inline call_SetEventFlagRangeFromImmediate_result call_SetEventFlagRangeFromImmediate(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetEventFlagRangeFromImmediate);
    return (call_SetEventFlagRangeFromImmediate_result){ R1, R2, R3, R4, R5 };
}

u32 soul_weapon_base_value(void);
/* generated wrapper: battle_getSoulWeaponBase_81427CE calls its typed function soul_weapon_base_value directly (C values, no guest registers) */
static inline u32 call_battle_getSoulWeaponBase_81427CE_soulWeapons_apply_8142510(void) {
    return soul_weapon_base_value();
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlag_result_soulWeapons_apply_8142510;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_soulWeapons_apply_8142510 call_TestEventFlag_soulWeapons_apply_8142510(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_soulWeapons_apply_8142510){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 soul_weapons_map_param(void);
/* generated wrapper: getSoulWeaponsMapParam calls its typed function soul_weapons_map_param directly (C values, no guest registers) */
static inline void call_getSoulWeaponsMapParam_soulWeapons_apply_8142510(void) {
    soul_weapons_map_param();
}

typedef struct { u32 r1, r3; bool z, n, v; } call_TestEventFlagFromImmediate_result_soulWeapons_apply_8142510;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_soulWeapons_apply_8142510 call_TestEventFlagFromImmediate_soulWeapons_apply_8142510(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_soulWeapons_apply_8142510){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r6; } call_clearSoulWeaponsMapState_result;
void clear_soul_weapons_map_state(void);
/* register form: generated wrapper: clearSoulWeaponsMapState runs its typed function clear_soul_weapons_map_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_clearSoulWeaponsMapState_result call_clearSoulWeaponsMapState(void) {
    clear_soul_weapons_map_state();
    return (call_clearSoulWeaponsMapState_result){ R2, R6 };
}

typedef struct { u32 r6; } call_scenario_setEffectState0E_result;
/* register form: generated wrapper: scenario_setEffectState0E has no typed C interface yet */
static inline call_scenario_setEffectState0E_result call_scenario_setEffectState0E(u32 r0) {
    R0 = r0;
    GUEST_CALL(scenario_setEffectState0E);
    return (call_scenario_setEffectState0E_result){ R6 };
}

u32 get_soul_weapons_map_index(Toolkit *toolkit);
/* generated wrapper: GetSoulWeaponsMapIndex calls its typed function get_soul_weapons_map_index directly (C values, no guest registers) */
static inline u32 call_GetSoulWeaponsMapIndex_soulWeapons_apply_8142510(void) {
    return get_soul_weapons_map_index(&eToolkit);
}

u32 soulWeapons_formDataOffset(u32 base);
/* generated wrapper: soulWeapons_getFormDataOffset calls its typed function soulWeapons_formDataOffset directly (C values, no guest registers) */
static inline u32 call_soulWeapons_getFormDataOffset(u32 base) {
    return soulWeapons_formDataOffset(base);
}

typedef struct { u32 r2; } call_SpawnOverworldMapObject_result_soulWeapons_apply_8142510;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_soulWeapons_apply_8142510 call_SpawnOverworldMapObject_soulWeapons_apply_8142510(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_soulWeapons_apply_8142510){ R2 };
}

void scenario_effect_advance_step(void);
/* generated wrapper: scenarioEffectAdvanceStep_8142178 calls its typed function scenario_effect_advance_step directly (C values, no guest registers) */
static inline void call_scenarioEffectAdvanceStep_8142178(void) {
    scenario_effect_advance_step();
}

typedef struct { u32 r1, r3; } call_ClearEventFlag_result_soulWeapons_apply_8142510;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_soulWeapons_apply_8142510 call_ClearEventFlag_soulWeapons_apply_8142510(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_soulWeapons_apply_8142510){ R1, R3 };
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00_soulWeapons_apply_8142510(void) {
    set_event_flag_e17_b0_f7();
}

/* register form: generated wrapper: ow_setMapMusic has no typed C interface yet */
static inline void call_ow_setMapMusic(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_setMapMusic);
}

typedef struct { u32 r2, r5; } call_StartCutscene_result_soulWeapons_apply_8142510;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_soulWeapons_apply_8142510 call_StartCutscene_soulWeapons_apply_8142510(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_soulWeapons_apply_8142510){ R2, R5 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_ClearEventFlagFromImmediate_result_soulWeapons_apply_8142510;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_soulWeapons_apply_8142510 call_ClearEventFlagFromImmediate_soulWeapons_apply_8142510(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_soulWeapons_apply_8142510){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SOUL_WEAPON_OBJECT_FLAGS 0x1650   /* first of 0x18 event flags, one per target */
#define SOUL_WEAPON_MUSIC        0x21
#define SOUL_WEAPON_MAP_OBJECT   0x0F
#define TARGET_STATE_SIZE        8        /* per-target record at byte_2006670 */
#define TARGET_ENTRY_SIZE        4        /* per-target entry in the map's table */

/* No wrapper exists for loc_80353EA, so call it directly. */
static void run_loc_80353EA(void) { /* register form: calls loc_80353EA, which has no typed C interface yet (noted by the tool) */
    GUEST_CALL(loc_80353EA);
}

/* Spawn the targets listed for the current map whose event flag is not yet set.
 * When reset_state is true, each target's state record is first reloaded from
 * the map's table. r2 is the value SpawnOverworldMapObject receives in r2,
 * carried over from earlier calls. */
static void spawn_targets(bool reset_state, u32 r2) {
    u32 map_index = call_GetSoulWeaponsMapIndex_soulWeapons_apply_8142510();
    u32 entry = off_814230C[map_index];
    Rec_byte_2006670 *state = byte_2006670;

    /* The table ends with a zero halfword. */
    for (u32 i = 0; LD16(entry) != 0; i++, state += 1, entry += TARGET_ENTRY_SIZE) {
        if (reset_state) {
            state->unk_04 = LD16(entry);
            state->unk_02 = LD8(entry + 3);
            state->unk_03 = LD8(entry + 2);
        }

        u32 target_flag = call_soulWeapons_getFormDataOffset(i);
        call_TestEventFlag_result_soulWeapons_apply_8142510 test = call_TestEventFlag_soulWeapons_apply_8142510(target_flag);
        if (test.z) {
            r2 = call_SpawnOverworldMapObject_soulWeapons_apply_8142510(SOUL_WEAPON_MAP_OBJECT, test.r1, r2, test.r3, i).r2;
            call_scenarioEffectAdvanceStep_8142178();
            call_ClearEventFlag_soulWeapons_apply_8142510(SOUL_WEAPON_OBJECT_FLAGS + i);
        }
    }
}

/* Set up the Soul Weapons minigame on the current map, if it is active. */
static void soul_weapons_apply(Toolkit *toolkit) {
    /* Set all the per-target flags; spawned targets get theirs cleared below. */
    u32 r2 = call_SetEventFlagRangeFromImmediate(0x16, 0x50, 0x18).r2;

    u32 active_flag = call_battle_getSoulWeaponBase_81427CE_soulWeapons_apply_8142510();
    if (call_TestEventFlag_soulWeapons_apply_8142510(active_flag).z)
        return;

    call_getSoulWeaponsMapParam_soulWeapons_apply_8142510();

    /* EVENT_740: start the map's targets afresh. */
    bool reset_state = !call_TestEventFlagFromImmediate_soulWeapons_apply_8142510(0x07, 0x40).z;
    if (reset_state)
        r2 = call_clearSoulWeaponsMapState().r2;

    call_scenario_setEffectState0E(0);
    spawn_targets(reset_state, r2);

    call_reqBBS_setFlag_e17b0f7_8140A00_soulWeapons_apply_8142510();
    call_ow_setMapMusic(SOUL_WEAPON_MUSIC);

    if (call_TestEventFlagFromImmediate_soulWeapons_apply_8142510(0x00, 0x28).z       /* EVENT_28 clear */
        && (s32)call_GetSoulWeaponsMapIndex_soulWeapons_apply_8142510() < 6)
        run_loc_80353EA();

    /* Store the per-map byte into the struct at toolkit+0x3C. */
    u32 map_index = call_GetSoulWeaponsMapIndex_soulWeapons_apply_8142510();
    u8 map_value = byte_8142610[map_index];
    toolkit->GameStatePtr->SavedByte = map_value;

    if (!call_TestEventFlagFromImmediate_soulWeapons_apply_8142510(0x07, 0x44).z)     /* EVENT_744 */
        call_StartCutscene_soulWeapons_apply_8142510(A_byte_8089448, 0);

    call_ClearEventFlagFromImmediate_soulWeapons_apply_8142510(0x07, 0x40);           /* EVENT_740 */
    call_ClearEventFlagFromImmediate_soulWeapons_apply_8142510(0x07, 0x42);           /* EVENT_742 */
    call_ClearEventFlagFromImmediate_soulWeapons_apply_8142510(0x07, 0x43);           /* EVENT_743 */
    call_ClearEventFlagFromImmediate_soulWeapons_apply_8142510(0x07, 0x46);           /* EVENT_746 */
    call_ClearEventFlagFromImmediate_soulWeapons_apply_8142510(0x07, 0x47);           /* EVENT_747 */
}

/* soulWeapons_apply_8142510(r10 = toolkit) */
/* register form: the called game functions leave their own values in r4-r7,
 * which this function must hand back to its caller unchanged. */
Next soulWeapons_apply_8142510(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    soul_weapons_apply(G(Toolkit, R10));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── cutscene_dispatchEventFlags_8142618 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool player_advance_allowed(void);
/* generated wrapper: check_playerCanAdvanceForward_8034C36 calls its typed function player_advance_allowed directly (C values, no guest registers) */
static inline bool call_check_playerCanAdvanceForward_8034C36(void) {
    bool result = player_advance_allowed();
    return ((u32)result) == 0;
}

typedef struct { bool z, n; } call_TestEventFlag_result_cutscene_dispatchEventFlags_8142618;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_cutscene_dispatchEventFlags_8142618 call_TestEventFlag_cutscene_dispatchEventFlags_8142618(u32 flag_id) {
    R0 = flag_id;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_cutscene_dispatchEventFlags_8142618){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 flag_id_out, scratch; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_cutscene_dispatchEventFlags_8142618;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_cutscene_dispatchEventFlags_8142618 call_TestEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(u32 flag_group, u32 flag_id) {
    R0 = flag_group;
    R1 = flag_id;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_cutscene_dispatchEventFlags_8142618){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(u32 flag_group, u32 flag_id) {
    R0 = flag_group;
    R1 = flag_id;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct { u32 scratch; bool z, n; } call_sub_80357AE_result;
/* register form: generated wrapper: ow_checkCoordInteractionAllowed_80357AE has no typed C interface yet */
static inline call_sub_80357AE_result call_sub_80357AE(void) {
    GUEST_CALL(ow_checkCoordInteractionAllowed_80357AE);
    return (call_sub_80357AE_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 cutscene_state, script_ptr; bool z, n; } call_StartCutscene_result_cutscene_dispatchEventFlags_8142618;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_cutscene_dispatchEventFlags_8142618 call_StartCutscene_cutscene_dispatchEventFlags_8142618(u32 script, u32 param) {
    R0 = script;
    R1 = param;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_cutscene_dispatchEventFlags_8142618){ R2, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 flag_group_out, flag_id_out, scratch; bool z, n, c, v; } call_ClearEventFlagFromImmediate_result_cutscene_dispatchEventFlags_8142618;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_cutscene_dispatchEventFlags_8142618 call_ClearEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(u32 flag_group, u32 flag_id) {
    R0 = flag_group;
    R1 = flag_id;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_cutscene_dispatchEventFlags_8142618){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 soul_weapon_base_value(void);

/* Event flag groups and IDs for cutscene gating (from movflag macros). */
#define EVT_GROUP_7   7
#define EVT_742       0x42
#define EVT_743       0x43
#define EVT_746       0x46
#define EVT_747       0x47

/* Cutscene script addresses loaded from literal pools. */
#define SCRIPT_ADVANCE_FORWARD  A_byte_8089554
#define SCRIPT_EVENT_746        A_byte_80893CC
#define SCRIPT_EVENT_747        A_dword_8089128

/*
 * Dispatch event-flag-gated cutscenes for an overworld interaction.
 *
 * 1. Confirm the player can advance forward and the soul-weapon event flag is set.
 * 2. Check EVENT_742 / EVENT_743 to decide whether to start the "advance forward"
 *    cutscene or to set one of the flags for the first time.
 * 3. Independently check EVENT_746 and EVENT_747, starting their cutscenes if set,
 *    then clearing both.
 */
static void cutscene_dispatch(void) {
    bool do_clear_742_743;

    if (call_check_playerCanAdvanceForward_8034C36()) {
        do_clear_742_743 = true;
    } else if (call_TestEventFlag_cutscene_dispatchEventFlags_8142618(soul_weapon_base_value()).z) {
        do_clear_742_743 = true;
    } else {
        do_clear_742_743 = false;

        if (!call_TestEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_742).z) {
            /* EVENT_742 is set; check EVENT_743 */
            if (call_TestEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_743).z) {
                /* 743 not set: set it, skip clear */
                call_SetEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_743);
            } else {
                /* 743 is set: start the advance cutscene if the interaction check says so */
                if (call_sub_80357AE().z) {
                    call_StartCutscene_cutscene_dispatchEventFlags_8142618(SCRIPT_ADVANCE_FORWARD, 0);
                }
                do_clear_742_743 = true;
            }
        } else {
            /* EVENT_742 not set: set it if a coord interaction was triggered */
            GameState *game_state = eToolkit.GameStatePtr;
            if (game_state->CoordInteractionTriggered != 0)
                call_SetEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_742);
        }
    }

    if (do_clear_742_743) {
        call_ClearEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_742);
        call_ClearEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_743);
    }

    /* EVENT_746 cutscene */
    if (!call_TestEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_746).z)
        call_StartCutscene_cutscene_dispatchEventFlags_8142618(SCRIPT_EVENT_746, 0);

    /* EVENT_747 cutscene */
    if (!call_TestEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_747).z)
        call_StartCutscene_cutscene_dispatchEventFlags_8142618(SCRIPT_EVENT_747, 0);

    call_ClearEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_746);
    call_ClearEventFlagFromImmediate_cutscene_dispatchEventFlags_8142618(EVT_GROUP_7, EVT_747);
}

/* cutscene_dispatchEventFlags_8142618() -> r2, r3, r5, r7 from callees */
Next cutscene_dispatchEventFlags_8142618(void) {
    cutscene_dispatch();
    RETURN_TO_CALLER();
}

/* ── nullsub_37 ── */
/* nullsub_37 (081426CC): an empty routine. The original only returns to its caller via LR. */
static void nullsub_37_body(void) {
    /* Nothing to do. */
}

/* nullsub_37: mov pc, lr */
Next nullsub_37(void) {
    nullsub_37_body();
    RETURN_TO_CALLER();
}

/* ── GetSoulWeaponsMapIndex ── */
/* Soul weapons map table lookup (GetSoulWeaponsMapIndex, 081426CE).
 * Returns the 0-based index of map_id in SoulWeaponsMaps, or 0xFF if absent. */
#define NO_SOUL_WEAPONS_MAP 0xFF

static u32 find_soul_weapons_map_index(u32 map_id) {
    u32 offset = 0;
    for (;;) {
        u16 entry = SoulWeaponsMaps[offset / sizeof(*SoulWeaponsMaps)];
        if (entry == 0)                        /* table is zero-terminated */
            return NO_SOUL_WEAPONS_MAP;
        if (entry == map_id)
            return offset / 2;                 /* entries are halfwords */
        offset += 2;
    }
}

/* Reads the current map id from the toolkit's game state, then looks it up. */
u32 get_soul_weapons_map_index(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    u16 map_id = game_state->MapId;
    return find_soul_weapons_map_index(map_id);
}

/* GetSoulWeaponsMapIndex(r10 = toolkit) -> r0. r4-r6 are restored by the
 * original's pop, so they are left untouched. Flags are clobbered. */
Next GetSoulWeaponsMapIndex(void) {
    R0 = get_soul_weapons_map_index(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponsUnlockedCount ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_soul_weapons_map_index(Toolkit *toolkit);
/* generated wrapper: GetSoulWeaponsMapIndex calls its typed function get_soul_weapons_map_index directly (C values, no guest registers) */
static inline u32 call_GetSoulWeaponsMapIndex_getSoulWeaponsUnlockedCount(void) {
    return get_soul_weapons_map_index(G(Toolkit, A_eToolkit));
}

u32 soul_weapons_map_param(void);
/* generated wrapper: getSoulWeaponsMapParam calls its typed function soul_weapons_map_param directly (C values, no guest registers) */
static inline u32 call_getSoulWeaponsMapParam(void) {
    return soul_weapons_map_param();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_getSoulWeaponsUnlockedCount(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* Count the Soul Weapons entries of the current map whose event flags are set.
 * The map index selects a base flag ID from a u16 table; entry i's flag is base + i. */
static u32 count_soul_weapons_unlocked(void) {
    u32 map_index = call_GetSoulWeaponsMapIndex_getSoulWeaponsUnlockedCount();
    u16 flag_base = byte_8142774[map_index];
    s32 entry_count = call_getSoulWeaponsMapParam();
    u32 unlocked = 0;

    /* Walk the entries from last to first. */
    for (s32 i = entry_count - 1; i >= 0; i--) {
        /* TestEventFlag: Z clear when the flag is set. */
        if (!call_TestEventFlag_getSoulWeaponsUnlockedCount(flag_base + (u32)i))
            unlocked++;
    }
    return unlocked;
}

/* getSoulWeaponsUnlockedCount: r0 = number of unlocked Soul Weapons on the current map.
 * Clobbers r0 and the flags; no other registers change. */
Next getSoulWeaponsUnlockedCount(void) {
    R0 = count_soul_weapons_unlocked();
    RETURN_TO_CALLER();
}

/* ── clearSoulWeaponsMapState ── */
/* typed functions of the game, called directly */
u32 get_soul_weapons_map_index(Toolkit *toolkit_addr);
u32 soul_weapons_map_param(void);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag(u32 flag) {
    story_flag_clear(flag);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearSoulWeaponsMapState(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 current_soul_weapon_id(void);
/* generated wrapper: getSoulWeaponId calls its typed function current_soul_weapon_id directly (C values, no guest registers) */
static inline u32 call_getSoulWeaponId(void) {
    return current_soul_weapon_id();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_clearSoulWeaponsMapState(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

u32 store_soul_weapon_effect(void);
/* generated wrapper: soulWeapons_setStateForCurrentMap_814227A calls its typed function store_soul_weapon_effect directly (C values, no guest registers) */
static inline void call_soulWeapons_setStateForCurrentMap_814227A(void) {
    store_soul_weapon_effect();
}

/* Size in bytes of the soul weapons state block that gets wiped */
enum { SOUL_WEAPONS_STATE_SIZE = 0xA0 };

/* Clears the event flags of the current soul weapon's map entries (one per
 * entry, counted down from the last), wipes the state block at
 * A_byte_2006670, then re-runs the soul weapon's event handler only if its
 * flag is still set. */
void clear_soul_weapons_map_state(void) {
    u32 index = get_soul_weapons_map_index(&eToolkit);

    u32 flag_base = byte_8142774[index];

    u32 entry_count = soul_weapons_map_param();

    /* Clear flag_base + i for i = entry_count-1 down to 0 */
    s32 i = entry_count;
    while (i > 0) {
        i--;
        call_ClearEventFlag(flag_base + i);
    }

    call_ZeroFillByWord_clearSoulWeaponsMapState(A_byte_2006670, SOUL_WEAPONS_STATE_SIZE);

    /* Only if the soul weapon's flag is still set (Z clear) */
    u32 soul_weapon_id = call_getSoulWeaponId();
    if (!call_TestEventFlag_clearSoulWeaponsMapState(soul_weapon_id))
        call_soulWeapons_setStateForCurrentMap_814227A();
}

Next clearSoulWeaponsMapState(void) {
    clear_soul_weapons_map_state();
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponsMapParam ── */
/* Map index of the current soul-weapons map, from the game's lookup (0xFF if the map is not on the list). */
u32 get_soul_weapons_map_index(Toolkit *toolkit);

/* Returns the map parameter byte for the current soul-weapons map.
 * Indexes the byte table at byte_814279C by the map index. */
u32 soul_weapons_map_param(void) {
    u32 map_index = get_soul_weapons_map_index(&eToolkit);
    return byte_814279C[map_index];
}

/* getSoulWeaponsMapParam: game entry point. Returns the map parameter to the caller. */
Next getSoulWeaponsMapParam(void) {
    R0 = soul_weapons_map_param();
    RETURN_TO_CALLER();
}

/* ── soulWeapons_getFormDataOffset ── */
u32 get_soul_weapons_map_index(Toolkit *toolkit_addr);

/* Returns the byte offset of this soul weapon's form data: a per-map table entry
 * (indexed by the soul weapons map index) plus the caller's base value.
 * The original adds the base it saved on entry, not the callee's other result. */
u32 soulWeapons_formDataOffset(u32 base) {
    u32 soulWeaponsMapIndex = get_soul_weapons_map_index(&eToolkit);
    /* Per-map form data offset table in ROM (u16 entries) */
    u16 tableEntry = byte_81427BC[soulWeaponsMapIndex];
    return tableEntry + base;
}

/* soulWeapons_getFormDataOffset: r0 = base -> r0 = form data offset */
Next soulWeapons_getFormDataOffset(void) {
    R0 = soulWeapons_formDataOffset(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getSoulWeaponBase_81427CE ── */
u32 get_soul_weapons_map_index(Toolkit *toolkit);

/* Look up the 16-bit soul weapon base value (0x07F0..0x07F7) for the
 * soul weapon map index returned by get_soul_weapons_map_index. The table has
 * one halfword per index. */
u32 soul_weapon_base_value(void) {
    u32 map_index = get_soul_weapons_map_index(&eToolkit);
    /* ROM table of soul weapon base values, one halfword per map index */
    return byte_81427E0[map_index];
}

/* battle_getSoulWeaponBase_81427CE(void) -> r0
 * The saved registers are left alone. */
Next battle_getSoulWeaponBase_81427CE(void) {
    R0 = soul_weapon_base_value();
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponId ── */
/* Position of the current map in the soul weapons map list; 0xFF if the map is not listed. */
u32 get_soul_weapons_map_index(Toolkit *toolkit);

/* Soul weapon ID table: one u16 per map index, starting at A_byte_8142804 (halfword stride).
 * Returns the soul weapon ID for a map index. */
static u32 soul_weapon_id_from_map_index(u32 map_index) {
    const u16 *entry_addr = &byte_8142804[map_index];
    return *entry_addr;
}

/* Soul weapon ID for the current map: find the map's list position, then look up its ID. */
u32 current_soul_weapon_id(void) {
    u32 map_index = get_soul_weapons_map_index(&eToolkit);
    return soul_weapon_id_from_map_index(map_index);
}

/* getSoulWeaponId: returns the soul weapon ID for the current map. */
Next getSoulWeaponId(void) {
    R0 = current_soul_weapon_id();
    RETURN_TO_CALLER();
}

/* ── ow_getCursorMapTileIndex ── */
/* Map tile grid: 256 tiles per row, and tile indices are biased by 0x80. */
enum {
    MAP_TILE_INDEX_BIAS = 0x80,
    MAP_TILES_PER_ROW = 0x100
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void get_soul_weapon_cursor_camera_offset(s32 *out_x, s32 *out_y);
typedef struct { u32 cameraOffsetX; u32 cameraOffsetY; } call_GetSoulWeaponCursorCameraOffsetForMap_result_ow_getCursorMapTileIndex;
/* generated wrapper: GetSoulWeaponCursorCameraOffsetForMap calls its typed function get_soul_weapon_cursor_camera_offset directly (C values, no guest registers) */
static inline call_GetSoulWeaponCursorCameraOffsetForMap_result_ow_getCursorMapTileIndex call_GetSoulWeaponCursorCameraOffsetForMap_ow_getCursorMapTileIndex(void) {
    s32 x;
    s32 y;
    get_soul_weapon_cursor_camera_offset(&x, &y);
    return (call_GetSoulWeaponCursorCameraOffsetForMap_result_ow_getCursorMapTileIndex){ (u32)x, (u32)y };
}

/* Converts the cursor's position (16.16 fixed point, plus the camera offset from
 * GetSoulWeaponCursorCameraOffsetForMap) into a map tile index. The tile grid is
 * 32 pixels wide, with a 0x80 bias and 0x100 tiles per row. */
u32 cursor_map_tile_index(u32 cursorXFixed, u32 cursorYFixed) {
    call_GetSoulWeaponCursorCameraOffsetForMap_result_ow_getCursorMapTileIndex camera = call_GetSoulWeaponCursorCameraOffsetForMap_ow_getCursorMapTileIndex();

    /* Integer part of each cursor coordinate, added to the camera offset. */
    u32 pixelX = camera.cameraOffsetX + ((s32)cursorXFixed >> 16);
    u32 pixelY = camera.cameraOffsetY + ((s32)cursorYFixed >> 16);

    /* Convert pixels to tile coordinates, biased by MAP_TILE_INDEX_BIAS. */
    u32 tileX = ((s32)pixelX >> 5) + MAP_TILE_INDEX_BIAS;
    u32 tileY = ((s32)pixelY >> 5) + MAP_TILE_INDEX_BIAS;

    /* Row-major index with MAP_TILES_PER_ROW tiles per row. */
    return tileX + tileY * MAP_TILES_PER_ROW;
}

/* ow_getCursorMapTileIndex(cursor X, cursor Y) -> tile index.
 * The original's pop restores the saved registers, so the adapter leaves them untouched. */
Next ow_getCursorMapTileIndex(void) {
    R0 = cursor_map_tile_index(R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetSoulWeaponCursorCameraOffsetForMap ── */
u32 get_soul_weapons_map_index(Toolkit *toolkit);

/* One map's cursor camera offset: two signed bytes, X then Y. */
typedef s8 SoulWeaponCameraOffset[2];

/* Look up the cursor camera offset for the current soul-weapon map.
 * out_x = X offset (signed), out_y = Y offset (signed). */
void get_soul_weapon_cursor_camera_offset(s32 *out_x, s32 *out_y) {
    /* position of the current map in the soul-weapon map list */
    u32 map_index = get_soul_weapons_map_index(&eToolkit);
    SoulWeaponCameraOffset *offsets_by_map =
        G(SoulWeaponCameraOffset, A_SoulWeaponMapBasedCameraOffsets);

    *out_x = offsets_by_map[map_index][0];
    *out_y = offsets_by_map[map_index][1];
}

/* r10 in (unchanged on return), r0/r1 out: cursor X/Y camera offset for the soul-weapon map */
Next GetSoulWeaponCursorCameraOffsetForMap(void) {
    s32 x, y;
    get_soul_weapon_cursor_camera_offset(&x, &y);
    R0 = (u32)x;
    R1 = (u32)y;
    RETURN_TO_CALLER();
}

/* ── GetSoulWeaponCursorCameraCoords ── */
/* Name constants used by the cursor camera math. */
#define PACKED_TILE_ROW_STRIDE 256   /* packed pair = y * 256 + x */
#define CAMERA_CENTER_TILE     0x80  /* tile the cursor is recentred on */
#define HALF_TILE_UNITS        0x10  /* half a tile in 32-unit scale */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void get_soul_weapon_cursor_camera_offset(s32 *out_x, s32 *out_y);
typedef struct { u32 offset_x; u32 offset_y; } call_GetSoulWeaponCursorCameraOffsetForMap_result;
/* generated wrapper: GetSoulWeaponCursorCameraOffsetForMap calls its typed function get_soul_weapon_cursor_camera_offset directly (C values, no guest registers) */
static inline call_GetSoulWeaponCursorCameraOffsetForMap_result call_GetSoulWeaponCursorCameraOffsetForMap(void) {
    s32 x;
    s32 y;
    get_soul_weapon_cursor_camera_offset(&x, &y);
    return (call_GetSoulWeaponCursorCameraOffsetForMap_result){ (u32)x, (u32)y };
}

/* Camera-relative position of the soul weapon cursor, in 16.16 fixed point.
 * The input packs two tile coordinates; the BIOS Div by 256 splits them
 * (quotient = y, remainder = x). Each is recentred on tile 0x80 and scaled
 * by 32, then offset by the map's camera origin. */

CursorCameraPos soul_weapon_cursor_camera_pos(u32 packed_tiles) {
    s32 tile_y = (s32)packed_tiles / PACKED_TILE_ROW_STRIDE;
    s32 tile_x = (s32)packed_tiles % PACKED_TILE_ROW_STRIDE;
    u32 origin_x = (tile_x - CAMERA_CENTER_TILE) << 5;
    u32 origin_y = (tile_y - CAMERA_CENTER_TILE) << 5;

    call_GetSoulWeaponCursorCameraOffsetForMap_result cam =
        call_GetSoulWeaponCursorCameraOffsetForMap();

    CursorCameraPos pos;
    pos.x = (origin_x - cam.offset_x + HALF_TILE_UNITS) << 16;
    pos.y = (origin_y - cam.offset_y + HALF_TILE_UNITS) << 16;
    return pos;
}

/* GetSoulWeaponCursorCameraCoords(R0 = packed tile pair) -> R0 = x, R1 = y, R2 = 0 */
Next GetSoulWeaponCursorCameraCoords(void) {
    CursorCameraPos pos = soul_weapon_cursor_camera_pos(R0);
    R0 = pos.x;
    R1 = pos.y;
    R2 = 0;
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponCursorDir8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 camera_x;   /* camera-relative x, 16.16 fixed point */
    u32 camera_y;   /* camera-relative y, 16.16 fixed point */
    u32 spare_a, spare_b, spare_c, spare_d, spare_e;   /* other outputs the wrapper returns; not used here */
} call_GetSoulWeaponCursorCameraCoords_result;
/* register form: generated wrapper: GetSoulWeaponCursorCameraCoords has no typed C interface yet */
static inline call_GetSoulWeaponCursorCameraCoords_result call_GetSoulWeaponCursorCameraCoords(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetSoulWeaponCursorCameraCoords);
    return (call_GetSoulWeaponCursorCameraCoords_result){ R0, R1, R2, R4, R5, R6, R7 };
}

typedef struct {
    u32 angle;      /* direction of the vector, 0..255 over a full turn */
    u32 spare;      /* second output of the wrapper; not used here */
} call_calcAngle_800117C_result;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result call_calcAngle_800117C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result){ R0, R2 };
}

enum {
    ANGLE_SECTOR_SHIFT = 4,                        /* angle units per sector: 1 << 4 = 16 */
    ANGLE_SECTOR_COUNT = 16,                       /* sectors per full turn */
    ANGLE_SECTOR_BIAS = 1 << ANGLE_SECTOR_SHIFT,   /* the original adds one whole sector before dividing */
    DIRECTION_COUNT = 8,                           /* directions the sixteen sectors fold into */
};

/* Direction (0-7) from the cursor's camera position toward the other cursor point.
 * Matches the original: angle = calcAngle(x2 - x1, y1 - y2), then
 * ((angle + one sector) >> 4 & 15) >> 1, minus 1, & 7 (u32 wrap-around is intended). */
u32 soul_weapon_cursor_dir8(u32 cursor_entry, u32 target_entry) {
    call_GetSoulWeaponCursorCameraCoords_result from =
        call_GetSoulWeaponCursorCameraCoords(cursor_entry);
    call_GetSoulWeaponCursorCameraCoords_result to =
        call_GetSoulWeaponCursorCameraCoords(target_entry);

    u32 dx = to.camera_x - from.camera_x;
    u32 dy = from.camera_y - to.camera_y;
    u32 angle = call_calcAngle_800117C(dx, dy).angle;

    /* Pick the 1/16-turn sector, then fold 16 sectors into 8 directions. */
    u32 sector = ((angle + ANGLE_SECTOR_BIAS) >> ANGLE_SECTOR_SHIFT) & (ANGLE_SECTOR_COUNT - 1);
    return ((sector >> 1) - 1) & (DIRECTION_COUNT - 1);
}

/* getSoulWeaponCursorDir8(r0 = cursor, r1 = target) -> r0 (r5 unchanged) */
Next getSoulWeaponCursorDir8(void) {
    /* The original pops r5 back to its entry value; a callee wrapper may have changed it. */
    u32 saved_r5 = R5;
    R0 = soul_weapon_cursor_dir8(R0, R1);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_getByIndex_81428C2 ── */
/* Battle object pool: slots are 8 bytes apart, starting at byte_2006670. */
#define BATTLE_OBJECT_POOL_BASE A_byte_2006670
#define BATTLE_OBJECT_SLOT_SIZE 8

/* Address of battle object `index`: pool base plus index * slot size. */
u32 battleObject_slotAddress(u32 index) {
    return index * BATTLE_OBJECT_SLOT_SIZE + BATTLE_OBJECT_POOL_BASE;
}

/* battleObject_getByIndex_81428C2(r0 = index) -> r0 = slot address, r1 = slot size.
 * The original loads r5 with the pool base but restores the caller's r5 on return
 * (pop {r4-r7,pc}), so r5 is left untouched here. */
Next battleObject_getByIndex_81428C2(void) {
    R0 = battleObject_slotAddress(R0);
    R1 = BATTLE_OBJECT_SLOT_SIZE;
    RETURN_TO_CALLER();
}

/* ── selectSoulWeaponCursorDir ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_player_coords_and_process(void);
/* generated wrapper: ow_getPlayerTileMapIndex_8142990 calls its typed function get_player_coords_and_process directly (C values, no guest registers) */
static inline u32 call_ow_getPlayerTileMapIndex_8142990(void) {
    return get_player_coords_and_process();
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_selectSoulWeaponCursorDir(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

u32 move_packed_coords_by_dir(u32 packed, u32 dir, u32 scale);
/* generated wrapper: movePackedCoordsByDir calls its typed function move_packed_coords_by_dir directly (C values, no guest registers) */
static inline u32 call_movePackedCoordsByDir(u32 packed, u32 dir, u32 scale) {
    return move_packed_coords_by_dir(packed, dir, scale);
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_selectSoulWeaponCursorDir;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_selectSoulWeaponCursorDir call_ReadOWPlayerObjectCoords_selectSoulWeaponCursorDir(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_selectSoulWeaponCursorDir){ result.x, result.y };
}

CursorCameraPos soul_weapon_cursor_camera_pos(u32 packed_tiles);
typedef struct { u32 x; u32 y; } call_GetSoulWeaponCursorCameraCoords_result_selectSoulWeaponCursorDir;
/* generated wrapper: GetSoulWeaponCursorCameraCoords calls its typed function soul_weapon_cursor_camera_pos directly (C values, no guest registers) */
static inline call_GetSoulWeaponCursorCameraCoords_result_selectSoulWeaponCursorDir call_GetSoulWeaponCursorCameraCoords_selectSoulWeaponCursorDir(u32 packed_tiles) {
    CursorCameraPos result = soul_weapon_cursor_camera_pos(packed_tiles);
    return (call_GetSoulWeaponCursorCameraCoords_result_selectSoulWeaponCursorDir){ result.x, result.y };
}

typedef struct { u32 r0, r2, r3; } call_calc_hypotFixed12_result;
/* register form: generated wrapper: calc_hypotFixed12 has no typed C interface yet */
static inline call_calc_hypotFixed12_result call_calc_hypotFixed12(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calc_hypotFixed12);
    return (call_calc_hypotFixed12_result){ R0, R2, R3 };
}

/* Distance from the player's object position to the soul weapon cursor's
 * camera position, for a cursor placed on the given packed tile. */
static u32 cursor_distance_to_player(u32 tile_packed, u32 player_x, u32 player_y) {
    call_GetSoulWeaponCursorCameraCoords_result_selectSoulWeaponCursorDir cam =
        call_GetSoulWeaponCursorCameraCoords_selectSoulWeaponCursorDir(tile_packed);
    return call_calc_hypotFixed12(cam.x - player_x, cam.y - player_y).r0;
}

/* Returns the packed tile the soul weapon cursor should move to.
 * Odd facing: one step straight ahead.
 * Even facing: one step to each side; keep the candidate closer to the
 * player's object position (ties go to the clockwise-side candidate). */
u32 select_soul_weapon_cursor_dir(void) {
    u32 player_tile = call_ow_getPlayerTileMapIndex_8142990();
    u32 facing = call_GetOWPlayerFacingDirection_selectSoulWeaponCursorDir();

    if (facing & 1)
        return call_movePackedCoordsByDir(player_tile, facing, 1);

    /* Neighbouring directions, wrapped to 0..7. */
    u32 left_dir = (facing - 1) & 7;
    u32 right_dir = (facing + 1) & 7;
    u32 left_tile = call_movePackedCoordsByDir(player_tile, left_dir, 1);
    u32 right_tile = call_movePackedCoordsByDir(player_tile, right_dir, 1);

    call_ReadOWPlayerObjectCoords_result_selectSoulWeaponCursorDir player = call_ReadOWPlayerObjectCoords_selectSoulWeaponCursorDir();
    u32 left_dist = cursor_distance_to_player(left_tile, player.x, player.y);
    u32 right_dist = cursor_distance_to_player(right_tile, player.x, player.y);

    /* Signed comparison, as in the original. */
    if ((s32)right_dist <= (s32)left_dist)
        return right_tile;
    return left_tile;
}

/* selectSoulWeaponCursorDir (0x081428D4): r0 = chosen packed tile.
 * The original's pop restores r5, so r5 is left as it was on entry. */
Next selectSoulWeaponCursorDir(void) {
    R0 = select_soul_weapon_cursor_dir();
    RETURN_TO_CALLER();
}

/* ── movePackedCoordsByDir ── */
/* Moves a packed coordinate by `scale` steps in direction `dir`.
 * The packed value holds x in bits 0-7 and y from bit 8 up.
 * Direction table entries are signed (dx, dy) byte pairs, indexed by dir. */
u32 move_packed_coords_by_dir(u32 packed, u32 dir, u32 scale) {
    const Rec_byte_8142980 *entry = &byte_8142980[dir];
    s32 dx = entry->unk_00;
    s32 dy = entry->unk_01;

    /* Plain 32-bit arithmetic, no clamping: an x overflow carries into the y bits,
     * which is what the original does. */
    u32 x = (packed & 0xFF) + dx * scale;
    u32 y = (packed >> 8) + dy * scale;
    return x | (y << 8);
}

/* movePackedCoordsByDir(r0 = packed, r1 = dir, r2 = scale) -> r0 */
Next movePackedCoordsByDir(void) {
    R0 = move_packed_coords_by_dir(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── ow_getPlayerTileMapIndex_8142990 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result){ result.x, result.y };
}

u32 cursor_map_tile_index(u32 cursorXFixed, u32 cursorYFixed);
/* generated wrapper: ow_getCursorMapTileIndex calls its typed function cursor_map_tile_index directly (C values, no guest registers) */
static inline u32 call_sub_8142816(u32 cursorXFixed, u32 cursorYFixed) {
    return cursor_map_tile_index(cursorXFixed, cursorYFixed);
}

/* ow_getPlayerTileMapIndex_8142990: fetch the overworld player object's coordinates, then hand the
 * first two of them to ow_getCursorMapTileIndex and return its result.
 * r4-r7 are only saved/restored around the calls, so they end unchanged. */
u32 get_player_coords_and_process(void) {
    call_ReadOWPlayerObjectCoords_result coords = call_ReadOWPlayerObjectCoords();
    return call_sub_8142816(coords.x, coords.y);
}

/* ow_getPlayerTileMapIndex_8142990(r10 = context) -> r0; r4-r7 preserved */
Next ow_getPlayerTileMapIndex_8142990(void) {
    R0 = get_player_coords_and_process();
    RETURN_TO_CALLER();
}

/* ── get_isAdjacentPos ── */
/* Absolute value of a signed difference, using the same wrap-around as the original neg. */
static u32 abs_diff_s32(u32 diff) {
    if ((s32)diff >= 0)
        return diff;
    return 0u - diff;
}


/* Positions pack x in the high byte and y in the low byte. */
AdjacencyResult check_adjacent_pos(u32 posA, u32 posB) {
    AdjacencyResult res;
    u32 dx = abs_diff_s32((posA >> 8) - (posB >> 8));
    u32 dy = abs_diff_s32((posA & 0xFF) - (posB & 0xFF));
    u32 distance = dx + dy;

    res.adjacent = ((s32)distance > 1) ? 0 : 1;
    res.distance = distance;
    res.absDy = dy;
    return res;
}

/* get_isAdjacentPos(r0 = posA, r1 = posB) -> r0 = 1 if adjacent else 0; r2, r3 = distance, |dy| */
Next get_isAdjacentPos(void) {
    AdjacencyResult res = check_adjacent_pos(R0, R1);
    R0 = res.adjacent;
    R2 = res.distance;
    R3 = res.absDy;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA ── */
/* Generated wrappers of the game functions it calls (tools/abi/gen.py).
 * The three typed callees are called directly, so their wrappers are gone. */
u32 scenario_effect_state_addr(void);
u32 get_player_coords_and_process(void);
u32 read_scenario_effect_state_byte(void);

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

enum {
    OFFSET_MATRIX_ZERO_FILL_SIZE = 0x10,  /* 4 entries of one word each */
    OFFSET_MATRIX_ENTRY_SIZE     = 4,     /* one packed (x,y) entry in the output buffer */
    OFFSET_RECORD_SIZE           = 8,     /* one (dx,dy,...) record in a facing table */
    OFFSET_RECORD_END_MARKER     = 0x7F   /* dx value that terminates the record stream */
};

/* Initialize a 4-entry (16-byte) player-offset matrix for a scenario-effect
 * camera. Each table is indexed by a scenario-effect state field (0..3) and
 * offset by the player's even facing (0,2,4,6). Records are 8 bytes; only the
 * first two s8 bytes (dx,dy) are read, and a dx of 0x7F terminates the stream.
 *
 * For every (dx,dy) pair the function combines it with the player's tile
 * position (low byte -> x, next byte -> y), producing a 16-bit packed offset
 * written into the zero-filled destination buffer.
 *
 * Returns the dy byte of the terminating record, which the original leaves
 * in the output register on exit. */
static u32 init_player_offset_matrix(void) {
    /* Destination buffer (scenario-effect state slot) */
    u32 offset_buffer = scenario_effect_state_addr();

    /* Zero-initialize the buffer */
    call_ZeroFillByWord_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA(offset_buffer, OFFSET_MATRIX_ZERO_FILL_SIZE);

    /* Player's tile position: low byte x, next byte y */
    u32 player_tile_pos = get_player_coords_and_process();

    /* Select one of the four offset tables */
    u32 table_index = read_scenario_effect_state_byte();

    /* Table of pointers at off_8142A1C, one record list per effect */
    u32 table_base = off_8142A1C[table_index];

    /* Facing masked to even (0,2,4,6) picks the sub-record */
    u32 facing = call_GetOWPlayerFacingDirection();
    u32 record_addr = table_base + ((facing >> 1) << 1);

    /* Walk records until the end marker */
    for (;;) {
        s8 *record = G(s8, record_addr);
        s32 dx = record[0];
        s32 dy = record[1];
        if (dx == OFFSET_RECORD_END_MARKER)
            return dy;

        u32 packed_x = (player_tile_pos & 0xFF) + dx;
        u32 packed_y = ((player_tile_pos >> 8) + dy) << 8;
        G(u32, offset_buffer)[0] = packed_x | packed_y;

        offset_buffer += OFFSET_MATRIX_ENTRY_SIZE;
        record_addr += OFFSET_RECORD_SIZE;
    }
}

/* battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA:
 *   outputs: r3 (dy byte of the terminating record) */
Next battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA(void) {
    R3 = init_player_offset_matrix();
    RETURN_TO_CALLER();
}

/* ── ow_countPanelChipsAtPlayerPos_8142A84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 chip_id, out1, out2, out3, out4, out5, out6, out7; bool z, n; } call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result_sub_8142A84;
/* register form: generated wrapper: battleObject_getPanelChipByIndexAtPlayerPos_8142B28 has no typed C interface yet */
static inline call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result_sub_8142A84 call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_sub_8142A84(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(battleObject_getPanelChipByIndexAtPlayerPos_8142B28);
    return (call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result_sub_8142A84){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 matched_value, out4, out5, out6; bool z, n; } call_sub_81421E8_result;
/* register form: generated wrapper: scenarioEffect_isEntryRegistered_81421E8 has no typed C interface yet */
static inline call_sub_81421E8_result call_sub_81421E8(u32 chip_id) {
    R0 = chip_id;
    GUEST_CALL(scenarioEffect_isEntryRegistered_81421E8);
    return (call_sub_81421E8_result){ R1, R4, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

#define OVERWORLD_OBJECT_STRIDE 0x78  /* bytes per eOverworldMapObjects entry */
#define OVERWORLD_OBJECT_COUNT  0x38  /* entries scanned */

/* Counts overworld objects that have a panel chip at their player position
 * and pass the follow-up check on that chip. */
static u32 count_matching_overworld_objects(void) {
    u32 object_addr = A_eOverworldMapObjects;
    u32 count = 0;

    for (u32 index = 0; index < OVERWORLD_OBJECT_COUNT; index++) {
        call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result_sub_8142A84 panel =
            call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_sub_8142A84(object_addr);

        if (!panel.z) {
            /* A chip was found: run the follow-up check on it. */
            call_sub_81421E8_result check = call_sub_81421E8(panel.chip_id);
            if (!check.z)
                count++;
        }

        object_addr += OVERWORLD_OBJECT_STRIDE;
    }
    return count;
}

/* ow_countPanelChipsAtPlayerPos_8142A84 -> r0 = count; saved callee registers restored to entry values */
Next ow_countPanelChipsAtPlayerPos_8142A84(void) {
    /* The callees clobber r4-r7; the original restores them with pop. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R0 = count_matching_overworld_objects();

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;

    SET_FLAGS_NZ(R0);                           /* tst r0, r0 */
    RETURN_TO_CALLER();
}

/* ── e_scenarioIsActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_field_18(void);
/* generated wrapper: getField0x18OfScenarioEffectState2000780_81421e0 calls its typed function read_scenario_effect_state_field_18 directly (C values, no guest registers) */
static inline u32 call_getField0x18OfScenarioEffectState2000780_81421e0(void) {
    return read_scenario_effect_state_field_18();
}

/* Scenario slot table: 20 entries of 8 bytes at byte_2006670; each entry's
 * scenario ID is a halfword at +4, and 0 marks an empty slot. */
#define SCENARIO_SLOT_COUNT      0x14
#define SCENARIO_SLOT_SIZE       8
#define SCENARIO_ENTRY_ID_OFFSET 4

/* Returns 1 if the scenario effect currently being played is in the slot table
 * (a non-empty slot whose ID matches), else 0. */
static u32 scenario_is_active(void) {
    u32 active_id = call_getField0x18OfScenarioEffectState2000780_81421e0();

    for (u32 slot = 0; slot < SCENARIO_SLOT_COUNT; slot++) {
        Rec_byte_2006670 *entry = &byte_2006670[slot];
        u16 entry_id = entry->unk_04;
        if (entry_id != 0 && entry_id == active_id)
            return 1;
    }
    return 0;
}

/* e_scenarioIsActive: no inputs; r0 = 1 if active, else 0. Flags are not
 * part of the contract, and r4-r7 are preserved by the typed function. */
Next e_scenarioIsActive(void) {
    R0 = scenario_is_active();
    RETURN_TO_CALLER();
}

/* ── ow_countEntriesAdjacentToPlayer_8142ADA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_player_coords_and_process(void);
/* generated wrapper: ow_getPlayerTileMapIndex_8142990 calls its typed function get_player_coords_and_process directly (C values, no guest registers) */
static inline u32 call_ow_getPlayerTileMapIndex_8142990_sub_8142ADA(void) {
    return get_player_coords_and_process();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n; } call_get_isAdjacentPos_result;
/* register form: generated wrapper: get_isAdjacentPos has no typed C interface yet */
static inline call_get_isAdjacentPos_result call_get_isAdjacentPos(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(get_isAdjacentPos);
    return (call_get_isAdjacentPos_result){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* ow_countEntriesAdjacentToPlayer_8142ADA: counts the active overworld entries (table at byte_2006670, 20 slots of
 * 8 bytes, tile id at +4) that are adjacent to the player's current tile.
 * Returns the count. r1 holds the tile id of the last active entry, and r5/r7 are
 * restored to their entry values by the original's pop, so they are passed through. */
#define OW_ENTRY_TABLE  byte_2006670
#define OW_ENTRY_COUNT  0x14
#define OW_ENTRY_SIZE   8
#define OW_ENTRY_TILE   4

typedef struct {
    u32 count;   /* number of adjacent active entries */
    u32 r1;      /* last tile id read (the original leaves r1 at that value) */
    u32 r5;      /* unchanged from entry */
    u32 r7;      /* unchanged from entry */
} AdjacentScan;

static AdjacentScan count_adjacent_entries(u32 r1_in, u32 r5_in, u32 r7_in) {
    AdjacentScan out;
    u32 count = 0;
    u32 last_tile = r1_in;
    Rec_byte_2006670 *entry = OW_ENTRY_TABLE;

    for (u32 slot = 0; slot < OW_ENTRY_COUNT; slot++, entry += 1) {
        /* Skip empty slots. */
        if (entry->unk_04 == 0)
            continue;

        /* Get the player's tile, then test this entry's tile against it. */
        struct_player_placeholder_unused:;
        call_ow_getPlayerTileMapIndex_8142990_sub_8142ADA();
        last_tile = entry->unk_04;
        if (!call_get_isAdjacentPos(call_ow_getPlayerTileMapIndex_8142990_sub_8142ADA(), last_tile).z)
            count++;
    }

    out.count = count;
    out.r1 = last_tile;
    out.r5 = r5_in;
    out.r7 = r7_in;
    return out;
}

Next ow_countEntriesAdjacentToPlayer_8142ADA(void) {
    AdjacentScan scan = count_adjacent_entries(R1, R5, R7);
    R1 = scan.r1;
    R5 = scan.r5;
    R7 = scan.r7;
    SET_FLAGS_NZ(scan.count);
    RETURN_TO_CALLER();
}

/* ── owMapObject_countByChipOrSomething_8142B04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelChipLookup find_player_panel_chip(OverworldMapObject *obj);
typedef struct { u32 panel_chip; bool z; } call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result;
/* generated wrapper: battleObject_getPanelChipByIndexAtPlayerPos_8142B28 calls its typed function find_player_panel_chip directly (C values, no guest registers) */
static inline call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28(OverworldMapObject *obj) {
    PanelChipLookup result = find_player_panel_chip(obj);
    return (call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result){ result.chip, result.chip == 0 };
}

#define OW_MAP_OBJECT_COUNT 0x38
#define OW_MAP_OBJECT_SIZE  0x78

/* The match count, plus the caller's two preserved values, which come back unchanged. */
typedef struct {
    u32 count;
    u32 saved_first;
    u32 saved_second;
} MapObjectChipCount;

/* Count the overworld map objects whose panel chip equals chip. */
static MapObjectChipCount count_map_objects_with_chip(u32 chip, u32 saved_first, u32 saved_second) {
    MapObjectChipCount result = { 0, saved_first, saved_second };
    u32 object = A_eOverworldMapObjects;

    for (s32 i = 0; i < OW_MAP_OBJECT_COUNT; i++) {
        call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28_result panel =
            call_battleObject_getPanelChipByIndexAtPlayerPos_8142B28(G(OverworldMapObject, object));

        /* Z set means this object has no chip to compare */
        if (!panel.z && panel.panel_chip == chip)
            result.count++;

        object += OW_MAP_OBJECT_SIZE;
    }
    return result;
}

/* owMapObject_countByChipOrSomething_8142B04(r0 = chip) -> r0 = count, Z set if none */
Next owMapObject_countByChipOrSomething_8142B04(void) {
    MapObjectChipCount result = count_map_objects_with_chip(R0, R4, R5);
    R0 = result.count;
    R4 = result.saved_first;
    R5 = result.saved_second;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_getPanelChipByIndexAtPlayerPos_8142B28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_ReadOWPlayerObjectCoords_result_battleObject_getPanelChipByIndexAtPlayerPos_8142B28;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_battleObject_getPanelChipByIndexAtPlayerPos_8142B28 call_ReadOWPlayerObjectCoords_battleObject_getPanelChipByIndexAtPlayerPos_8142B28(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_battleObject_getPanelChipByIndexAtPlayerPos_8142B28){ R1, R2, R3 };
}

u32 battleObject_slotAddress(u32 index);
typedef struct { Rec_battleObject_getByIndex_81428C2_result_result *result; u32 value; } call_battleObject_getByIndex_81428C2_result;
/* generated wrapper: battleObject_getByIndex_81428C2 calls its typed function battleObject_slotAddress directly (C values, no guest registers) */
static inline call_battleObject_getByIndex_81428C2_result call_battleObject_getByIndex_81428C2(u32 index) {
    Rec_battleObject_getByIndex_81428C2_result_result *result = G(Rec_battleObject_getByIndex_81428C2_result_result, battleObject_slotAddress(index));
    return (call_battleObject_getByIndex_81428C2_result){ result, 8 };
}

/* battleObject_getPanelChipByIndexAtPlayerPos_8142B28: returns the panel chip index
 * of the player-position battle object's panel, or 0 when the object is not an
 * active player object standing on the queried position. r1 is 1 when no lookup
 * was made; after a lookup it is the value the last callee left in r1. */

PanelChipLookup find_player_panel_chip(OverworldMapObject *obj) {
    PanelChipLookup out;
    out.chip = 0;
    out.r1 = 1;

    /* Only an active object (byte 0 nonzero) with type 0xF qualifies. */
    if (obj->Flags == 0)
        return out;
    if (obj->Index != 0xF)
        return out;

    /* Compare the object's stored position with the player's current coordinates. */
    call_ReadOWPlayerObjectCoords_result_battleObject_getPanelChipByIndexAtPlayerPos_8142B28 coords = call_ReadOWPlayerObjectCoords_battleObject_getPanelChipByIndexAtPlayerPos_8142B28();
    out.r1 = coords.r1;
    if (obj->Z != coords.r2)
        return out;

    /* Look up the panel object by index and read its chip index. */
    call_battleObject_getByIndex_81428C2_result panel = call_battleObject_getByIndex_81428C2(obj->Param1);
    out.r1 = panel.value;
    out.chip = panel.result->unk_04;
    return out;
}

/* Thin adapter: r5 = battle object pointer -> r0 = panel chip, r1 as described above.
 * nz reflects r0. r2/r3 are left as the callees left them. */
Next battleObject_getPanelChipByIndexAtPlayerPos_8142B28(void) {
    PanelChipLookup found = find_player_panel_chip(G(OverworldMapObject, R5));
    R0 = found.chip;
    R1 = found.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── getSoulWeaponCursorDir8ByEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_field_18(void);
/* generated wrapper: getField0x18OfScenarioEffectState2000780_81421e0 calls its typed function read_scenario_effect_state_field_18 directly (C values, no guest registers) */
static inline u32 call_getField0x18OfScenarioEffectState2000780_81421e0_getSoulWeaponCursorDir8ByEffect(void) {
    return read_scenario_effect_state_field_18();
}

u32 get_player_coords_and_process(void);
/* generated wrapper: ow_getPlayerTileMapIndex_8142990 calls its typed function get_player_coords_and_process directly (C values, no guest registers) */
static inline u32 call_ow_getPlayerTileMapIndex_8142990_getSoulWeaponCursorDir8ByEffect(void) {
    return get_player_coords_and_process();
}

u32 soul_weapon_cursor_dir8(u32 cursor_entry, u32 target_entry);
/* generated wrapper: getSoulWeaponCursorDir8 calls its typed function soul_weapon_cursor_dir8 directly (C values, no guest registers) */
static inline u32 call_getSoulWeaponCursorDir8_getSoulWeaponCursorDir8ByEffect(u32 cursor_entry, u32 target_entry) {
    return soul_weapon_cursor_dir8(cursor_entry, target_entry);
}

AdjacencyResult check_adjacent_pos(u32 posA, u32 posB);
/* generated wrapper: get_isAdjacentPos calls its typed function check_adjacent_pos directly (C values, no guest registers) */
static inline bool call_get_isAdjacentPos_getSoulWeaponCursorDir8ByEffect(u32 posA, u32 posB) {
    AdjacencyResult result = check_adjacent_pos(posA, posB);
    return result.adjacent == 0;
}

/* getSoulWeaponCursorDir8ByEffect (08142B58): cursor direction toward the nearest
 * soul-weapon effect. Returns 0xFF when no effect qualifies. */

#define SOUL_EFFECT_TABLE        A_byte_2006670
#define SOUL_EFFECT_ENTRY_SIZE   8
#define SOUL_EFFECT_ENTRY_COUNT  0x14
#define SOUL_EFFECT_TILE_OFFSET  4      /* u16 tile index; 0 marks an empty slot */
#define CURSOR_DIR_NONE          0xFF

static u32 soul_effect_entry(u32 index) {
    return SOUL_EFFECT_TABLE + index * SOUL_EFFECT_ENTRY_SIZE;
}

static u32 soul_effect_tile(Rec_soul_effect_tile_entry *entry) {
    return (u32)entry->unk_04;
}

/* Pass 1: an effect lying exactly on the tile the scenario reports. */
static bool find_effect_on_scenario_tile(u32 *dir) {
    for (u32 i = 0; i < SOUL_EFFECT_ENTRY_COUNT; i++) {
        Rec_soul_effect_tile_entry *entry = G(Rec_soul_effect_tile_entry, soul_effect_entry(i));
        if (soul_effect_tile(entry) == 0)
            continue;
        if (call_getField0x18OfScenarioEffectState2000780_81421e0_getSoulWeaponCursorDir8ByEffect() != soul_effect_tile(entry))
            continue;
        *dir = call_getSoulWeaponCursorDir8_getSoulWeaponCursorDir8ByEffect(
                   call_ow_getPlayerTileMapIndex_8142990_getSoulWeaponCursorDir8ByEffect(),
                   soul_effect_tile(entry));
        return true;
    }
    return false;
}

/* Pass 2: an effect adjacent to the player's current tile. */
static bool find_effect_adjacent_to_player(u32 *dir) {
    for (u32 i = 0; i < SOUL_EFFECT_ENTRY_COUNT; i++) {
        Rec_soul_effect_tile_entry *entry = G(Rec_soul_effect_tile_entry, soul_effect_entry(i));
        if (soul_effect_tile(entry) == 0)
            continue;
        u32 playerTile = call_ow_getPlayerTileMapIndex_8142990_getSoulWeaponCursorDir8ByEffect();
        bool adjacent = !call_get_isAdjacentPos_getSoulWeaponCursorDir8ByEffect(playerTile, soul_effect_tile(entry));
        if (!adjacent)
            continue;
        *dir = call_getSoulWeaponCursorDir8_getSoulWeaponCursorDir8ByEffect(
                   call_ow_getPlayerTileMapIndex_8142990_getSoulWeaponCursorDir8ByEffect(),
                   soul_effect_tile(entry));
        return true;
    }
    return false;
}

static u32 soul_weapon_cursor_dir_by_effect(void) {
    u32 dir;
    if (find_effect_on_scenario_tile(&dir))
        return dir;
    if (find_effect_adjacent_to_player(&dir))
        return dir;
    return CURSOR_DIR_NONE;
}

/* getSoulWeaponCursorDir8ByEffect: -> r0 (the original restores r4-r7 via pop) */
Next getSoulWeaponCursorDir8ByEffect(void) {
    R0 = soul_weapon_cursor_dir_by_effect();
    RETURN_TO_CALLER();
}

/* ── battle_tickSoulWeaponCursorSlots_8142BB6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4, r5, r6; bool z, n; } call_sub_81421E8_result_sub_8142BB6;
/* register form: generated wrapper: scenarioEffect_isEntryRegistered_81421E8 has no typed C interface yet */
static inline call_sub_81421E8_result_sub_8142BB6 call_sub_81421E8_sub_8142BB6(u32 r0) {
    R0 = r0;
    GUEST_CALL(scenarioEffect_isEntryRegistered_81421E8);
    return (call_sub_81421E8_result_sub_8142BB6){ R1, R4, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r6, r7; } call_GetSoulWeaponCursorCameraCoords_result_sub_8142BB6;
/* register form: generated wrapper: GetSoulWeaponCursorCameraCoords has no typed C interface yet */
static inline call_GetSoulWeaponCursorCameraCoords_result_sub_8142BB6 call_GetSoulWeaponCursorCameraCoords_sub_8142BB6(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetSoulWeaponCursorCameraCoords);
    return (call_GetSoulWeaponCursorCameraCoords_result_sub_8142BB6){ R0, R1, R2, R6, R7 };
}

/* register form: generated wrapper: map_allocObject_8004822 has no typed C interface yet */
static inline void call_map_allocObject_8004822(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(map_allocObject_8004822);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SLOT_COUNT = 20,
    SLOT_SIZE = 8,
    SLOT_ID = 4,            /* u16: id of what occupies the slot, 0 = empty */
    SLOT_STATE = 6,         /* u8 */
    SLOT_STATE_TRIGGERED = 4,
    EFFECT_OBJECT_TYPE = 0x13,
    EFFECT_SOUND = 0x6D
};

/* register form: the original brackets the spawn with push/pop {r0-r7}, so the
 * spawn calls' leftovers in r1-r7 must not reach PlaySoundEffect or the caller. */
static void spawn_slot_effect(Rec_byte_2006670 *slot) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3;
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    call_GetSoulWeaponCursorCameraCoords_result_sub_8142BB6 coords =
        call_GetSoulWeaponCursorCameraCoords_sub_8142BB6(LD16((u32)(uintptr_t)slot + SLOT_ID));
    call_map_allocObject_8004822(EFFECT_OBJECT_TYPE, coords.r0, coords.r1, coords.r2, 0);

    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* register form: PlaySoundEffect takes the caller's current r2, which it must be handed unchanged. */
static void play_effect_sound(void) {
    call_PlaySoundEffect(EFFECT_SOUND, R2);
}

/* For every occupied slot that scenarioEffect_isEntryRegistered_81421E8 accepts: mark it triggered, spawn an
 * effect object at its on-screen position and play a sound. */
static void trigger_slot_effects(void) {
    Rec_byte_2006670 *slot = byte_2006670;

    for (s32 i = 0; i < SLOT_COUNT; i++, slot += 1) {
        u32 id = slot->unk_04;
        if (id == 0)
            continue;
        if (call_sub_81421E8_sub_8142BB6(id).z)
            continue;

        slot->unk_06 = SLOT_STATE_TRIGGERED;
        spawn_slot_effect(slot);
        play_effect_sound();
    }
}

/* battle_tickSoulWeaponCursorSlots_8142BB6(): r1-r3 are left as the last callee (or the caller) had them */
Next battle_tickSoulWeaponCursorSlots_8142BB6(void) {
    trigger_slot_effects();
    RETURN_TO_CALLER();
}

/* ── sub_8142BF4 ── */
/* The value this entry point hands to the shared routine in r7. */
#define SUB_8142BF4_R7 0x14

/* register form: loc_8142BFE is entered by a branch and pops the {r4-r7, lr} frame of its entry
 * point, so that frame has to be on the guest stack, and it takes its value in r7. */
static void run_loc_8142BFE(u32 saved_r4, u32 saved_r5, u32 saved_r6, u32 saved_r7,
                            u32 saved_lr, u32 value) {
    SP -= 20;
    ST32(SP, saved_r4);
    ST32(SP + 4, saved_r5);
    ST32(SP + 8, saved_r6);
    ST32(SP + 12, saved_r7);
    ST32(SP + 16, saved_lr);
    R7 = value;
    GUEST_CALL(loc_8142BFE);
}

/* Entry into the shared routine at loc_8142BFE with its r7 value set to 0x14.
 * The shared routine leaves the output registers and flags for the caller. */
static void enter_loc_8142BFE_with_20(u32 saved_r4, u32 saved_r5, u32 saved_r6, u32 saved_r7,
                                      u32 saved_lr) {
    run_loc_8142BFE(saved_r4, saved_r5, saved_r6, saved_r7, saved_lr, SUB_8142BF4_R7);
}

Next sub_8142BF4(void) {
    enter_loc_8142BFE_with_20(R4, R5, R6, R7, LR);
    RETURN_TO_CALLER();
}

/* ── ow_markAdjacentNavicust ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_ow_getPlayerTileMapIndex_8142990_result_ow_markAdjacentNavicust;
/* register form: generated wrapper: ow_getPlayerTileMapIndex_8142990 has no typed C interface yet */
static inline call_ow_getPlayerTileMapIndex_8142990_result_ow_markAdjacentNavicust call_ow_getPlayerTileMapIndex_8142990_ow_markAdjacentNavicust(void) {
    GUEST_CALL(ow_getPlayerTileMapIndex_8142990);
    return (call_ow_getPlayerTileMapIndex_8142990_result_ow_markAdjacentNavicust){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n; } call_get_isAdjacentPos_result_ow_markAdjacentNavicust;
/* register form: generated wrapper: get_isAdjacentPos has no typed C interface yet */
static inline call_get_isAdjacentPos_result_ow_markAdjacentNavicust call_get_isAdjacentPos_ow_markAdjacentNavicust(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(get_isAdjacentPos);
    return (call_get_isAdjacentPos_result_ow_markAdjacentNavicust){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Navicust slot table: 20 entries of 8 bytes at byte_2006670.
 * Entry +4 is a halfword tile position (0 = unused slot).
 * Entry +6 is a mark byte, set to `mark` for slots adjacent to the player. */
#define NAVICUST_SLOT_BASE A_byte_2006670
#define NAVICUST_SLOT_COUNT 0x14
#define NAVICUST_SLOT_SIZE 8
#define NAVICUST_SLOT_POS 4
#define NAVICUST_SLOT_MARK 6

/* Mark every used Navicust slot that is adjacent to the player's tile.
 * Shared by ow_markAdjacentNavicust and loc_8142BFE; `mark` is the value written. */
static void mark_adjacent_navicust_slots(u32 mark) {
    for (u32 i = 0; i < NAVICUST_SLOT_COUNT; i++) {
        Rec_byte_2006670 *slot = G(Rec_byte_2006670, NAVICUST_SLOT_BASE + i * NAVICUST_SLOT_SIZE);

        if (slot->unk_04 == 0)     /* unused slot: skip */
            continue;

        u32 player_tile = call_ow_getPlayerTileMapIndex_8142990_ow_markAdjacentNavicust().r0;
        u32 slot_tile = slot->unk_04;

        /* get_isAdjacentPos returns Z set when NOT adjacent */
        if (!call_get_isAdjacentPos_ow_markAdjacentNavicust(player_tile, slot_tile).z)
            slot->unk_06 = mark;
    }
}

/* Entry point: mark adjacent slots with 0x0C. The final loop compare
 * (r4 = 0x14 vs 0x14) leaves C set and V clear. */
Next ow_markAdjacentNavicust(void) {
    mark_adjacent_navicust_slots(0xC);
    SET_FLAGS_CMP(0x14, 0x14);
    RETURN_TO_CALLER();
}

/* Entry into the shared body with the mark value in r7; pops the caller's
 * saved {r4-r7} frame, as the original's final pop does. */
Next loc_8142BFE(void) {
    mark_adjacent_navicust_slots(R7);
    SET_FLAGS_CMP(0x14, 0x14);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battle_countAliveActorsOnTeam_8142C20 ── */
#define ACTOR_ENTRY_COUNT 20
#define ACTOR_ENTRY_SIZE  8
#define ACTOR_ENTRY_HP    4   /* halfword: zero means no living actor in this slot */
#define ACTOR_ENTRY_TEAM  6   /* byte: which team the actor belongs to */

/* Count the living actors in the battle actor table that are on the given team. */
u32 count_alive_actors_on_team(u32 team) {
    u32 alive = 0;

    for (u32 i = 0; i < ACTOR_ENTRY_COUNT; i++) {
        Rec_byte_2006670 *entry = &byte_2006670[i];

        if (entry->unk_04 != 0 && entry->unk_06 == team)
            alive++;
    }
    return alive;
}

/* battle_countAliveActorsOnTeam_8142C20(r0 = team) -> r0 = count, C and V clear */
Next battle_countAliveActorsOnTeam_8142C20(void) {
    R0 = count_alive_actors_on_team(R0);
    SET_FLAGS_ADD(R0, 0);   /* the original's `mov r0, r6` is an ADDS #0 */
    RETURN_TO_CALLER();
}

/* ── ow_dealDamageToCurrentNavi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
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

typedef struct { u32 r0, r1, r2; } call_ReadOWPlayerObjectCoords_result_ow_dealDamageToCurrentNavi;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_ow_dealDamageToCurrentNavi call_ReadOWPlayerObjectCoords_ow_dealDamageToCurrentNavi(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_ow_dealDamageToCurrentNavi){ R0, R1, R2 };
}

typedef struct { u32 r3, r4, r5; } call_map_allocObject_8004822_result;
/* register form: generated wrapper: map_allocObject_8004822 has no typed C interface yet */
static inline call_map_allocObject_8004822_result call_map_allocObject_8004822_ow_dealDamageToCurrentNavi(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(map_allocObject_8004822);
    return (call_map_allocObject_8004822_result){ R3, R4, R5 };
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result_ow_dealDamageToCurrentNavi;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result_ow_dealDamageToCurrentNavi call_camera_initShakeEffect_80302a8_ow_dealDamageToCurrentNavi(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result_ow_dealDamageToCurrentNavi){ R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_ow_dealDamageToCurrentNavi;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ow_dealDamageToCurrentNavi call_PlaySoundEffect_ow_dealDamageToCurrentNavi(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ow_dealDamageToCurrentNavi){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Hit effect parameters: object type 0x13, shake (1, 0x14), and the second hit sound (0x0D + 0xFF). */

/* Deal `damage` to the player's current Navi: subtract it from the Navi's HP (floored at 0),
 * clamp the result to the Navi's cap, then spawn the hit effect at the player's position and
 * play the hit sounds. */
void deal_damage_to_current_navi(s32 damage) {
    u32 navi = call_GetCurPETNavi();
    s32 current_hp = (s32)call_GetMaxAndCurHPForCurPETNavi_80010D4(navi);

    s32 remaining_hp = current_hp - damage;
    if (remaining_hp < 0)
        remaining_hp = 0;

    u32 navi_now = call_GetCurPETNavi();
    call_pet_clampNaviStatToCap_80010EC(navi_now, (u32)remaining_hp);

    /* Spawn the hit effect at the player's overworld position. */
    call_ReadOWPlayerObjectCoords_result_ow_dealDamageToCurrentNavi pos = call_ReadOWPlayerObjectCoords_ow_dealDamageToCurrentNavi();
    call_map_allocObject_8004822_ow_dealDamageToCurrentNavi(0x13, pos.r0, pos.r1, pos.r2, 4);

    /* Shake the camera, then play the two hit sounds. */
    call_camera_initShakeEffect_80302a8_result_ow_dealDamageToCurrentNavi shake = call_camera_initShakeEffect_80302a8_ow_dealDamageToCurrentNavi(1, 0x14);
    call_PlaySoundEffect_result_ow_dealDamageToCurrentNavi first_sound = call_PlaySoundEffect_ow_dealDamageToCurrentNavi(SOUND_HIT_6B, shake.r2);
    call_PlaySoundEffect_ow_dealDamageToCurrentNavi(0x0D + 0xFF, first_sound.r2);
}

/* ow_dealDamageToCurrentNavi(r0 = damage)
 * The original pushes and pops r4-r7, so the callees' changes to them are undone here. */
Next ow_dealDamageToCurrentNavi(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    deal_damage_to_current_navi((s32)R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_emptyStub_8142C90 ── */
/* battleObject_emptyStub_8142C90: 08142C90-08142C94 THUMB, bn6f asm37_1.s:2302
 * An empty stub. The original pushes r4-r7 and lr, then pops them back,
 * returning to the caller. Nothing is computed, so the typed body is empty.
 * The saved registers are restored unchanged, so the port does not reproduce
 * the push/pop. Stack slots below SP keep the pushed values in the original;
 * no caller reads them. */
void battleObject_emptyStub(void) {
}

/* inputs: lr. outputs: none. preserved: r4 r5 r6 r7 */
Next battleObject_emptyStub_8142C90(void) {
    battleObject_emptyStub();
    RETURN_TO_CALLER();
}

/* ── init_queueBeastSpGfx ── */
/* Beast-Out SP sprite graphics: destination in VRAM and transfer length */
enum {
    BEAST_SP_GFX_VRAM_DEST = 0x6006C00,  /* VRAM address the Beast-Out SP tiles are uploaded to */
    BEAST_SP_GFX_TRANSFER_LEN = 0x420,   /* length of the Beast-Out SP tile upload */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* field names are inferred from the queue's summary; the callee's result fields are not described yet */
typedef struct { u32 queue_slot, queue_entry, queue_tag, queue_tracking; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R4, R5, R6, R7 };
}

/* Queue a VRAM transfer that uploads the Beast-Out SP sprite graphics.
 * The callee's tracking values are passed back to the caller unchanged.
 * Returns the four result values left by QueueEightWordAlignedGFXTransfer. */
static call_QueueEightWordAlignedGFXTransfer_result queue_beast_sp_gfx(void) {
    return call_QueueEightWordAlignedGFXTransfer(A_beastSpGfxTiles, BEAST_SP_GFX_VRAM_DEST, BEAST_SP_GFX_TRANSFER_LEN);
}

/* init_queueBeastSpGfx() -> queue_slot, queue_tracking (from QueueEightWordAlignedGFXTransfer) */
Next init_queueBeastSpGfx(void) {
    call_QueueEightWordAlignedGFXTransfer_result res = queue_beast_sp_gfx();
    R4 = res.queue_slot;
    R7 = res.queue_tracking;
    RETURN_TO_CALLER();
}

/* ── battle_resolveMapTileAddr_8142CB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 calc_map_tile_offset(void);
/* generated wrapper: ow_calcMapTileOffset_8142D58 calls its typed function calc_map_tile_offset directly (C values, no guest registers) */
static inline u32 call_sub_8142D58(void) {
    return calc_map_tile_offset();
}

typedef struct { u32 r0; Rec_resolve_map_tile_address_tiles_state *r5; } call_sub_8142DA0_result;
/* register form: generated wrapper: map_resolveTileAddress_8142DA0 has no typed C interface yet */
static inline call_sub_8142DA0_result call_sub_8142DA0(u32 r0) {
    R0 = r0;
    GUEST_CALL(map_resolveTileAddress_8142DA0);
    return (call_sub_8142DA0_result){ R0, G(Rec_resolve_map_tile_address_tiles_state, R5) };
}

/* Resolve a map-tile data pointer: combines the tile offset returned by
 * map_resolveTileAddress_8142DA0 with the tile-array base inside the MapTilesState (0x200BE70). */
static u32 resolve_map_tile_address(void) {
    /* register form: call_sub_8142D58's wrapper reads R5 for the MapTilesState pointer */
    R5 = A_eMapTilesState200be70;

    u32 step1 = call_sub_8142D58();
    call_sub_8142DA0_result step2 = call_sub_8142DA0(step1);

    /* step2.r5 is the battle-relative tiles-state pointer (ow_calcMapTileOffset_8142D58's r5 output
       carried into map_resolveTileAddress_8142DA0).  Offset 0xC holds the tile-table base; the field
       at +8 gives the per-tile stride base.  The final address is the tile offset
       from step2.r0 added to the tile array computed here. */
    Rec_resolve_map_tile_address_tiles_state *tiles_state  = step2.r5;
    Rec_resolve_map_tile_address_tile_table *tile_table   = G(Rec_resolve_map_tile_address_tile_table, LD32((u32)(uintptr_t)tiles_state + 0xC));   /* dword_200BE7C */
    u32 tile_array   = LD32((u32)(uintptr_t)tile_table + 8) + (u32)(uintptr_t)tile_table;

    return step2.r0 + tile_array;
}

/* battle_resolveMapTileAddr_8142CB0(r10 = battle context) -> r0 (absolute tile address); r5-r7 preserved */
Next battle_resolveMapTileAddr_8142CB0(void) {
    u32 saved_r5 = R5;
    R0 = resolve_map_tile_address();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_stampMapTileTemplate ── */
/* Row stride in u16 units of the tile template data tables. */
#define TEMPLATE_ROW_STRIDE 8

/* Byte offset of one u16 cell in a grid of rows that are row_stride cells wide. */
static u32 cell_byte_offset(u32 row_stride, u32 row, u32 col) {
    return (row_stride * row + col) << 1;
}

/* Stamp a tile template onto a map-tile destination buffer.
 *   dest      – address of the map tile entry to write
 *   tile_type – index (0 or 1) selecting the template table entry
 *
 * Reads the destination row width from the global map-tiles state byte,
 * then copies a u16 header pair and three groups of columns from the
 * selected template into the destination at the appropriate row offsets. */
void stamp_map_tile_template(u32 dest, u32 tile_type) {
    u32 dest_row_width = eMapTilesState200be70.MapWidth;
    u32 template = off_8142D44[tile_type];

    /* Copy the two u16 header fields. They sit in row 0, columns 3 and 4
     * of the template grid, which is byte offsets 6 and 8. */
    u32 header_first = cell_byte_offset(TEMPLATE_ROW_STRIDE, 0, 3);
    u32 header_second = cell_byte_offset(TEMPLATE_ROW_STRIDE, 0, 4);
    ST16(dest + header_first, LD16(template + header_first));
    ST16(dest + header_second, LD16(template + header_second));

    /* Row 1: columns 1 through 6. */
    for (u32 col = 1; col < 7; col++) {
        u32 src_off = cell_byte_offset(TEMPLATE_ROW_STRIDE, 1, col);
        u32 dst_off = cell_byte_offset(dest_row_width, 1, col);
        ST16(dest + dst_off, LD16(template + src_off));
    }

    /* Row 2: columns 1 through 6. */
    for (u32 col = 1; col < 7; col++) {
        u32 src_off = cell_byte_offset(TEMPLATE_ROW_STRIDE, 2, col);
        u32 dst_off = cell_byte_offset(dest_row_width, 2, col);
        ST16(dest + dst_off, LD16(template + src_off));
    }

    /* Row 3: columns 3 through 4. */
    for (u32 col = 3; col < 5; col++) {
        u32 src_off = cell_byte_offset(TEMPLATE_ROW_STRIDE, 3, col);
        u32 dst_off = cell_byte_offset(dest_row_width, 3, col);
        ST16(dest + dst_off, LD16(template + src_off));
    }
}

/* ow_stampMapTileTemplate(dest address, tile type) – only guest memory is modified;
 * the callee-saved registers are left as the caller set them. */
Next ow_stampMapTileTemplate(void) {
    stamp_map_tile_template(R0, R1);
    RETURN_TO_CALLER();
}

/* ── ow_redrawMapTilemapsCb ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r8, r9, r12; } call_ow_redrawTilemapAtCamera_result;
void redraw_tilemap_at_camera_preserving(void);
/* register form: generated wrapper: ow_redrawTilemapAtCamera runs its typed function redraw_tilemap_at_camera_preserving directly (the adapter's statements, no GUEST_CALL) */
static inline call_ow_redrawTilemapAtCamera_result call_ow_redrawTilemapAtCamera(void) {
    redraw_tilemap_at_camera_preserving();
    return (call_ow_redrawTilemapAtCamera_result){ R2, R8, R9, R12 };
}

/* Redraw the overworld map tilemaps around the camera. The callee's results
 * (r2, r8, r9, r12) are left in registers by the wrapper, so nothing is returned here. */
void redraw_map_tilemaps(void) {
    call_ow_redrawTilemapAtCamera();
}

/* ow_redrawMapTilemapsCb(r10 = unchanged, lr = return address) -> r2 r8 r9 r12 from the callee.
 * r4-r7 are preserved by the original push/pop, so they need no handling here. */
Next ow_redrawMapTilemapsCb(void) {
    redraw_map_tilemaps();
    RETURN_TO_CALLER();
}

/* ── ow_calcMapTileOffset_8142D58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 ow_getAreaMapTilesOffset_impl(void);
/* generated wrapper: ow_getAreaMapTilesOffset calls its typed function ow_getAreaMapTilesOffset_impl directly (C values, no guest registers) */
static inline u32 call_ow_getAreaMapTilesOffset(void) {
    return ow_getAreaMapTilesOffset_impl();
}

enum {
    CAMERA_POSITION_CENTER = 0x80, /* camera position byte is centered on this value */
    MAP_BORDER_TILES       = 2,    /* tiles of the map width that are not part of the row stride */
    MAP_TILE_ENTRY_BYTES   = 4     /* bytes of one step of the offset */
};

/* Compute the byte offset within the area map tile array for the current
 * camera position. The position byte is centered at CAMERA_POSITION_CENTER;
 * the map width determines the row stride. */
u32 calc_map_tile_offset(void) {
    u8 map_width = eMapTilesState200be70.MapWidth;
    u8 camera_position = byte_2000B48; /* Camera position byte */

    /* Distance from center, kept as unsigned magnitude */
    u32 distance;
    if (camera_position >= CAMERA_POSITION_CENTER)
        distance = camera_position - CAMERA_POSITION_CENTER;
    else
        distance = CAMERA_POSITION_CENTER - camera_position;

    /* wraps mod 2^32 as in ARM */
    u32 offset = MAP_TILE_ENTRY_BYTES * distance * (map_width - MAP_BORDER_TILES);

    u32 base_offset = call_ow_getAreaMapTilesOffset();

    if (camera_position >= CAMERA_POSITION_CENTER)
        return base_offset - offset;
    return base_offset + offset;
}

/* ow_calcMapTileOffset_8142D58() -> r0 */
Next ow_calcMapTileOffset_8142D58(void) {
    R0 = calc_map_tile_offset();
    RETURN_TO_CALLER();
}

/* ── map_resolveTileAddress_8142DA0 ── */
/* The row index stored in the tile data is biased around this midpoint. */
enum { ROW_INDEX_CENTER = 0x80 };

/* Resolve a map tile's RAM address by moving a base pointer up or down.
 * The distance of the row index from the midpoint is the number of steps: an
 * index at or above it moves forward, one below it moves backward.
 *
 * offset = (delta * 2 * width + delta * 4) * 2 */
static u32 resolve_map_tile_addr(u32 base_addr, const MapTilesState200be70 *tiles_state, const Rec_resolve_map_tile_addr_tile_data_ptr *tile_data) {
    u32 map_width = tiles_state->MapWidth;
    u32 row_index = tile_data->unk_09;
    u32 delta, offset;

    if (row_index >= ROW_INDEX_CENTER) {
        delta = row_index - ROW_INDEX_CENTER;
        offset = ((delta << 1) * map_width + (delta << 2)) << 1;
        return base_addr + offset;
    } else {
        delta = ROW_INDEX_CENTER - row_index;
        offset = ((delta << 1) * map_width + (delta << 2)) << 1;
        return base_addr - offset;
    }
}

/* map_resolveTileAddress_8142DA0(r0 = base address) -> r0 = adjusted tile address */
Next map_resolveTileAddress_8142DA0(void) {
    R0 = resolve_map_tile_addr(R0, &eMapTilesState200be70, G(Rec_resolve_map_tile_addr_tile_data_ptr, A_unk_2000B40));
    RETURN_TO_CALLER();
}

/* ── ow_getAreaMapTilesOffset ── */
/* Tile-offset lookup table for area maps: one halfword per map area. */
#define AREA_MAP_TILE_OFFSETS byte_8142E0C

/* Return the tile offset used to draw the area map for the current map.
 * Map group 0x85 is the special Sky Area, which always uses entry 3;
 * every other group uses its own area number from the game state.
 * The game state is found through the toolkit's GameStatePtr field. */
u32 ow_getAreaMapTilesOffset_impl(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group  = game_state->MapGroup;

    u32 area_id;
    if (map_group == MAP_GROUP_OVERWORLD)
        area_id = 3;                                       /* Sky Area */
    else
        area_id = game_state->MapNumber;  /* current area number */

    return AREA_MAP_TILE_OFFSETS[area_id];
}

/* ow_getAreaMapTilesOffset() -> r0 */
Next ow_getAreaMapTilesOffset(void) {
    R0 = ow_getAreaMapTilesOffset_impl();
    RETURN_TO_CALLER();
}

/* ── sub_8142ECC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 crow_lesson_text_id(void);
/* generated wrapper: ow_crowLessonGetTextId calls its typed function crow_lesson_text_id directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetTextId_sub_8142ECC(void) {
    return crow_lesson_text_id();
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlag_result_sub_8142ECC;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_sub_8142ECC call_TestEventFlag_sub_8142ECC(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_sub_8142ECC){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool z, n; } call_TestEventFlagFromImmediate_result_sub_8142ECC;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_8142ECC call_TestEventFlagFromImmediate_sub_8142ECC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_8142ECC){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void clear_cybercrow_lesson_flags(void);
/* generated wrapper: clearCybercrowLesson calls its typed function clear_cybercrow_lesson_flags directly (C values, no guest registers) */
static inline void call_clearCybercrowLesson(void) {
    clear_cybercrow_lesson_flags();
}

u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_sub_8142ECC(void) {
    return crow_lesson_area_index();
}

typedef struct { u32 r0, r1, r4, r6, r7; } call_ow_getEventFlagIds_result_sub_8142ECC;
/* register form: generated wrapper: ow_getEventFlagIds has no typed C interface yet */
static inline call_ow_getEventFlagIds_result_sub_8142ECC call_ow_getEventFlagIds_sub_8142ECC(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_getEventFlagIds);
    return (call_ow_getEventFlagIds_result_sub_8142ECC){ R0, R1, R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3; } call_SpawnOverworldMapObject_result_sub_8142ECC;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_sub_8142ECC call_SpawnOverworldMapObject_sub_8142ECC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_sub_8142ECC){ R1, R2, R3 };
}

void store_struct2001010_byte(u8 value);
/* generated wrapper: sub_81433C2 calls its typed function store_struct2001010_byte directly (C values, no guest registers) */
static inline void call_sub_81433C2(u32 value) {
    store_struct2001010_byte((u8)value);
}

typedef struct { u32 r2; } call_reqBBS_processCompletedRewards_result;
/* register form: generated wrapper: reqBBS_processCompletedRewards has no typed C interface yet */
static inline call_reqBBS_processCompletedRewards_result call_reqBBS_processCompletedRewards(void) {
    GUEST_CALL(reqBBS_processCompletedRewards);
    return (call_reqBBS_processCompletedRewards_result){ R2 };
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result_sub_8142ECC;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_sub_8142ECC call_ClearEventFlagFromImmediate_sub_8142ECC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_sub_8142ECC){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the remaining Cybercrow objects and return the list terminator. */
static Rec_setup_cybercrow_lesson_terminator *spawn_cybercrow_objects(u32 *areaTable, bool secondList) {
    u32 area = call_ow_crowLessonGetAreaIndex_8143088_sub_8142ECC();
    u32 entry = areaTable[area];

    for (u32 index = 0; LD8(entry) != 0xFF; ++index, entry += 8) {
        call_ow_getEventFlagIds_result_sub_8142ECC flags = call_ow_getEventFlagIds_sub_8142ECC(index);
        u32 flag = secondList ? flags.r1 : flags.r0;

        if (!call_TestEventFlag_sub_8142ECC(flag).z)
            continue;

        /* Map coordinates are stored as integers and spawned in 16.16 format. */
        u32 x = LD16(entry + 2) << 16;
        u32 y = LD16(entry + 4) << 16;
        u32 z = LD16(entry + 6) << 16;
        u32 objectId = secondList ? (index | 0x100) : index;

        call_SpawnOverworldMapObject_sub_8142ECC(0x16, x, y, z, objectId);
    }

    return G(Rec_setup_cybercrow_lesson_terminator, entry);
}

static u32 setup_cybercrow_lesson(void) {
    if (!call_TestEventFlag_sub_8142ECC(call_ow_crowLessonGetTextId_sub_8142ECC()).z)
        return 0;

    GameState *gameState = eToolkit.GameStatePtr;
    u8 group = gameState->MapGroup;
    u8 lastGroup = gameState->LastMapGroup;
    u8 map = gameState->MapNumber;
    u8 lastMap = gameState->LastMapNumber;

    /* Reset the lesson on a map change or an explicit reset request. */
    if (!call_TestEventFlagFromImmediate_sub_8142ECC(9, 0x60).z ||
        group != lastGroup || map != lastMap) {
        call_clearCybercrowLesson();
    }

    Rec_setup_cybercrow_lesson_terminator *terminator = spawn_cybercrow_objects(off_8142E14, false);
    call_sub_81433C2(terminator->unk_01);
    spawn_cybercrow_objects(off_8142E1C, true);

    /* Restore an overworld object for each active lesson slot. */
    for (u32 slot = 0; slot < 8; ++slot) {
        if (byte_2000D20[slot * 0x14] != 0)
            call_SpawnOverworldMapObject_sub_8142ECC(0x18, 0, 0, 0, slot);
    }

    call_reqBBS_processCompletedRewards();
    call_ClearEventFlagFromImmediate_sub_8142ECC(9, 0x60);
    return 0;
}

Next sub_8142ECC(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = setup_cybercrow_lesson();
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonInteraction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool player_advance_allowed(void);
/* generated wrapper: check_playerCanAdvanceForward_8034C36 calls its typed function player_advance_allowed directly (C values, no guest registers) */
static inline bool call_check_playerCanAdvanceForward_8034C36_ow_crowLessonInteraction(void) {
    bool result = player_advance_allowed();
    return ((u32)result) == 0;
}

u32 crow_lesson_text_id(void);
/* generated wrapper: ow_crowLessonGetTextId calls its typed function crow_lesson_text_id directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetTextId(void) {
    return crow_lesson_text_id();
}

typedef struct { u32 unused_1, unused_3; bool z, n; } call_TestEventFlag_result_ow_crowLessonInteraction;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_ow_crowLessonInteraction call_TestEventFlag_ow_crowLessonInteraction(u32 flag_id) {
    R0 = flag_id;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_ow_crowLessonInteraction){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 unused_2, unused_4, unused_5, unused_6, unused_7; } call_sub_8143314_result;
/* register form: generated wrapper: ow_cybercrowTrySpawnAroundPlayer_8143314 has no typed C interface yet */
static inline call_sub_8143314_result call_sub_8143314(void) {
    GUEST_CALL(ow_cybercrowTrySpawnAroundPlayer_8143314);
    return (call_sub_8143314_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 interaction_state; } call_ow_crowLessonCheckCrowCollisions_result;
/* register form: generated wrapper: ow_crowLessonCheckCrowCollisions has no typed C interface yet */
static inline call_ow_crowLessonCheckCrowCollisions_result call_ow_crowLessonCheckCrowCollisions(void) {
    GUEST_CALL(ow_crowLessonCheckCrowCollisions);
    return (call_ow_crowLessonCheckCrowCollisions_result){ R2 };
}

typedef struct { u32 unused_1; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_ow_crowLessonInteraction;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_ow_crowLessonInteraction call_TestEventFlagFromImmediate_ow_crowLessonInteraction(u32 flag_group, u32 flag_id) {
    R0 = flag_group;
    R1 = flag_id;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_ow_crowLessonInteraction){ R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u8 crow_lesson_flag(void);
/* generated wrapper: ow_crowLessonFlagCheck calls its typed function crow_lesson_flag directly (C values, no guest registers) */
static inline bool call_ow_crowLessonFlagCheck(void) {
    u32 result = crow_lesson_flag();
    return result == 0;
}

typedef struct { u32 unused_1, unused_3; } call_SetEventFlagFromImmediate_result_ow_crowLessonInteraction;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_ow_crowLessonInteraction call_SetEventFlagFromImmediate_ow_crowLessonInteraction(u32 flag_group, u32 flag_id) {
    R0 = flag_group;
    R1 = flag_id;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_ow_crowLessonInteraction){ R1, R3 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_ow_crowLessonInteraction(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

typedef struct { u32 interaction_state; bool z, n; } call_ow_checkCoordInteractionAllowed_80357AE_result;
/* register form: generated wrapper: ow_checkCoordInteractionAllowed_80357AE has no typed C interface yet */
static inline call_ow_checkCoordInteractionAllowed_80357AE_result call_ow_checkCoordInteractionAllowed_80357AE(void) {
    GUEST_CALL(ow_checkCoordInteractionAllowed_80357AE);
    return (call_ow_checkCoordInteractionAllowed_80357AE_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 interaction_state, unused_5; } call_StartCutscene_result_ow_crowLessonInteraction;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_ow_crowLessonInteraction call_StartCutscene_ow_crowLessonInteraction(u32 script, u32 param) {
    R0 = script;
    R1 = param;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_ow_crowLessonInteraction){ R2, R5 };
}

void subtract_crow_lesson_counter(u32 amount);
/* generated wrapper: ow_crowLessonSubtractCounter calls its typed function subtract_crow_lesson_counter directly (C values, no guest registers) */
static inline void call_ow_crowLessonSubtractCounter(u32 amount) {
    subtract_crow_lesson_counter(amount);
}

typedef struct { u32 unused_1, unused_3; bool c, v; } call_ClearEventFlagFromImmediate_result_ow_crowLessonInteraction;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_ow_crowLessonInteraction call_ClearEventFlagFromImmediate_ow_crowLessonInteraction(u32 flag_group, u32 flag_id) {
    R0 = flag_group;
    R1 = flag_id;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_ow_crowLessonInteraction){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 unused_1, unused_3, unused_5, unused_7; bool z, n; } call_e_countSetEventFlags_result;
/* register form: generated wrapper: e_countSetEventFlags has no typed C interface yet */
static inline call_e_countSetEventFlags_result call_e_countSetEventFlags(void) {
    GUEST_CALL(e_countSetEventFlags);
    return (call_e_countSetEventFlags_result){ R1, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_ow_crowLessonInteraction(void) {
    return crow_lesson_area_index();
}

/* ow_crowLessonInteraction: 08142FC8. The crow lesson checks the player's
 * interaction each frame. The interaction state passed in is the one the
 * original keeps unless a callee overwrites it, so the typed code tracks it
 * explicitly. */

#define EVENT_FLAG_GROUP  9u      /* movflag EVENT_9xx: flag group = 9 */
#define EVENT_962_ID      0x62u   /* movflag EVENT_962: flag id = 0x62 */
#define EVENT_963_ID      0x63u   /* movflag EVENT_963: flag id = 0x63 */

/* Clear both lesson flags. */
static void crow_lesson_clear_flags(void) {
    call_ClearEventFlagFromImmediate_ow_crowLessonInteraction(EVENT_FLAG_GROUP, EVENT_962_ID);
    call_ClearEventFlagFromImmediate_ow_crowLessonInteraction(EVENT_FLAG_GROUP, EVENT_963_ID);
}

/* EVENT_962 is not set yet. If a coordinate interaction was triggered, either
 * play the "can't jack in" sound or set EVENT_962. */
static u32 crow_lesson_when_962_clear(u32 interaction_state) {
    GameState *game_state = eToolkit.GameStatePtr;
    if (game_state->CoordInteractionTriggered == 0)
        return interaction_state;
    if (call_ow_crowLessonFlagCheck())
        return call_PlaySoundEffect_ow_crowLessonInteraction(SOUND_CANT_JACK_IN, interaction_state);
    call_SetEventFlagFromImmediate_ow_crowLessonInteraction(EVENT_FLAG_GROUP, EVENT_962_ID);
    return interaction_state;
}

/* EVENT_962 is set. If EVENT_963 is also set, run the crow cutscene when the
 * coordinate interaction is allowed, then clear the flags. Otherwise set EVENT_963. */
static u32 crow_lesson_when_962_set(u32 interaction_state) {
    if (!call_TestEventFlagFromImmediate_ow_crowLessonInteraction(EVENT_FLAG_GROUP, EVENT_963_ID).z) {
        call_ow_checkCoordInteractionAllowed_80357AE_result allowed =
            call_ow_checkCoordInteractionAllowed_80357AE();
        interaction_state = allowed.interaction_state;
        if (allowed.z) {
            interaction_state = call_StartCutscene_ow_crowLessonInteraction(A_byte_808C2F0, 0).interaction_state;
            call_ow_crowLessonSubtractCounter(1);
        }
        crow_lesson_clear_flags();
        return interaction_state;
    }
    call_SetEventFlagFromImmediate_ow_crowLessonInteraction(EVENT_FLAG_GROUP, EVENT_963_ID);
    return interaction_state;
}

static u32 crow_lesson_interaction(u32 interaction_state) {
    /* Stop unless the player may advance and the text flag is still clear. */
    if (call_check_playerCanAdvanceForward_8034C36_ow_crowLessonInteraction()) {
        crow_lesson_clear_flags();
        return interaction_state;
    }
    u32 text_id = call_ow_crowLessonGetTextId();
    if (!call_TestEventFlag_ow_crowLessonInteraction(text_id).z) {   /* flag already set */
        crow_lesson_clear_flags();
        return interaction_state;
    }

    call_sub_8143314();
    interaction_state = call_ow_crowLessonCheckCrowCollisions().interaction_state;

    if (!call_TestEventFlagFromImmediate_ow_crowLessonInteraction(EVENT_FLAG_GROUP, EVENT_962_ID).z)
        interaction_state = crow_lesson_when_962_set(interaction_state);
    else
        interaction_state = crow_lesson_when_962_clear(interaction_state);

    /* If other event flags are still counting, skip the area cutscene. */
    if (!call_e_countSetEventFlags().z)
        return interaction_state;

    u32 area = call_ow_crowLessonGetAreaIndex_8143088_ow_crowLessonInteraction();
    u32 script = off_8143078[area];
    interaction_state = call_StartCutscene_ow_crowLessonInteraction(script, 0).interaction_state;
    crow_lesson_clear_flags();
    return interaction_state;
}

Next ow_crowLessonInteraction(void) {
    R2 = crow_lesson_interaction(R2);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonGetAreaIndex_8143088 ── */
/* Index of the crow lesson area for the current map group.
 * Walks the zero-terminated u16 table at byte_81430B0 and returns the
 * matching entry's position in halfwords, or CROW_LESSON_AREA_NONE if the map group is not listed. */
enum {
    CROW_LESSON_AREA_NONE = 0xFF
};

u32 crow_lesson_area_index(void) {
    GameState *state = eToolkit.GameStatePtr;
    /* the map group is read as a full halfword (the header's MapGroup member is only u8) */
    u16 mapGroup = *(u16 *)&state->MapGroup;

    for (u32 offset = 0; ; offset += sizeof(u16)) {
        /* Table of crow lesson map groups */
        u16 entry = byte_81430B0[offset / sizeof(*byte_81430B0)];
        if (entry == 0)
            return CROW_LESSON_AREA_NONE;
        if (entry == mapGroup)
            return offset >> 1;
    }
}

/* ow_crowLessonGetAreaIndex_8143088: no arguments; the area index goes in r0.
 * The original pops r4-r7 back to their entry values, so r4 and r5 are left alone. */
Next ow_crowLessonGetAreaIndex_8143088(void) {
    R0 = crow_lesson_area_index();
    RETURN_TO_CALLER();
}

/* ── ow_getEventFlagIds ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_ow_getEventFlagIds(void) {
    return crow_lesson_area_index();
}


/* Apply the base offset to both event flags for the current crow lesson area. */
event_flag_ids_result event_flag_ids_for_area(u32 base) {
    u32 area = call_ow_crowLessonGetAreaIndex_8143088_ow_getEventFlagIds();
    const Rec_byte_81430D4 *entry = &byte_81430D4[area];

    event_flag_ids_result ids;
    ids.first_flag_id = entry->unk_00 + base;
    ids.second_flag_id = entry->unk_02 + base;
    return ids;
}

/* ow_getEventFlagIds: r0 = base offset -> r0, r1 = the two offset flag IDs */
Next ow_getEventFlagIds(void) {
    event_flag_ids_result ids = event_flag_ids_for_area(R0);
    R0 = ids.first_flag_id;
    R1 = ids.second_flag_id;
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonGetTextId ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088(void) {
    return crow_lesson_area_index();
}

/* Text ID for the current crow lesson. The lesson's area index selects a
 * 16-bit entry in the text ID table. */
u32 crow_lesson_text_id(void) {
    u32 area_index = call_ow_crowLessonGetAreaIndex_8143088();
    /* Crow lesson text ID table in ROM (u16 entries) */
    return dword_81430F0[area_index];
}

/* ow_crowLessonGetTextId(void) -> r0 */
Next ow_crowLessonGetTextId(void) {
    R0 = crow_lesson_text_id();
    RETURN_TO_CALLER();
}

/* ── reqBBS_processCompletedRewards ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00_reqBBS_processCompletedRewards(void) {
    set_event_flag_e17_b0_f7();
}

u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_reqBBS_processCompletedRewards(void) {
    return crow_lesson_area_index();
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

#define REWARD_FLAG_BASE   0x16F1   /* event flag of reward slot 1 */
#define REWARD_ENTRY_SIZE  8

/* Each area has a list of 8-byte reward entries, ended by a slot byte of 0:
 *   byte 0: reward slot (1-based)
 *   word 4: value stored into that slot of the reward table
 * Every entry stores its value, then sets its slot's event flag.
 * Returns 4 if any entry was processed (the original's r2), else r2_unchanged. */
static u32 process_completed_rewards(u32 r2_unchanged) {
    call_reqBBS_setFlag_e17b0f7_8140A00_reqBBS_processCompletedRewards();
    u32 area = call_ow_crowLessonGetAreaIndex_8143088_reqBBS_processCompletedRewards();

    u32 entry = off_8143168[area];
    bool any_processed = false;
    while (LD8(entry) != 0) {
        u32 slot = LD8(entry);
        unk_2011EA0[slot] = LD32(entry + 4);
        call_SetEventFlag(REWARD_FLAG_BASE + slot - 1);
        entry += REWARD_ENTRY_SIZE;
        any_processed = true;
    }

    if (any_processed)
        return 4;
    return r2_unchanged;
}

/* reqBBS_processCompletedRewards (0x081430F4): r2 out, r4-r7 preserved. */
Next reqBBS_processCompletedRewards(void) {
    R2 = process_completed_rewards(R2);
    RETURN_TO_CALLER();
}

/* ── sub_814312C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r4, r5; } call_reqBBS_clearFlag_8140A0C_result;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result call_reqBBS_clearFlag_8140A0C(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result){ R1, R3, R4, R5 };
}

u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_sub_814312C(void) {
    return crow_lesson_area_index();
}

typedef struct { u32 r1, r3; } call_ClearEventFlag_result_sub_814312C;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_sub_814312C call_ClearEventFlag_sub_814312C(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_sub_814312C){ R1, R3 };
}

/* sub_814312C: clear the crow-lesson event flags for the current overworld area.
 * The area's record list is a run of 8-byte entries ending with a zero byte. Each entry's
 * first byte is a slot index: its slot in unk_2011EA0 is zeroed and its event flag is cleared.
 * Registers the original restores with pop (r4, r5) are passed in and returned unchanged.
 * r6 and r7 are never touched by the callees, so they need no handling here. */

#define CROW_FLAG_BASE 0x16F1

typedef struct {
    u32 r2;
    u32 r4;
    u32 r5;
} CrowFlagClearResult;

static CrowFlagClearResult clear_crow_lesson_flags(u32 entry_r2, u32 entry_r4, u32 entry_r5) {
    CrowFlagClearResult out;
    u32 loop_r2 = entry_r2;   /* r2 becomes 4 only if the loop body runs */
    u32 record;
    u32 area;

    call_reqBBS_clearFlag_8140A0C();
    area = call_ow_crowLessonGetAreaIndex_8143088_sub_814312C();

    /* Walk the 8-byte records of this area until the zero terminator. */
    record = off_8143168[area];
    while (LD8(record) != 0) {
        u32 slot = LD8(record);
        unk_2011EA0[slot] = 0;
        call_ClearEventFlag_sub_814312C(CROW_FLAG_BASE + slot - 1);
        loop_r2 = 4;
        record += 8;
    }

    out.r2 = loop_r2;
    out.r4 = entry_r4;
    out.r5 = entry_r5;
    return out;
}

/* sub_814312C(r2, r4, r5 as on entry) -> r2 r4 r5, flags set as the original's final mov r0, #0 */
Next sub_814312C(void) {
    CrowFlagClearResult res = clear_crow_lesson_flags(R2, R4, R5);
    R2 = res.r2;
    R4 = res.r4;
    R5 = res.r5;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── e_countSetEventFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_flag_total(void);
/* generated wrapper: e_getFlagTotal calls its typed function read_flag_total directly (C values, no guest registers) */
static inline u32 call_e_getFlagTotal(void) {
    return read_flag_total();
}

event_flag_ids_result event_flag_ids_for_area(u32 base);
/* generated wrapper: ow_getEventFlagIds calls its typed function event_flag_ids_for_area directly (C values, no guest registers) */
static inline u32 call_ow_getEventFlagIds(u32 base) {
    return event_flag_ids_for_area(base).first_flag_id;
}

typedef struct { u32 result_value; u32 second_value; bool z, n; } call_TestEventFlag_result_e_countSetEventFlags;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_e_countSetEventFlags call_TestEventFlag_e_countSetEventFlags(u32 flag_id) {
    R0 = flag_id;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_e_countSetEventFlags){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Count how many event flags are set, walking the flag list from the first id.
 * Returns the number of set flags and the total number of flags. */
typedef struct {
    u32 set_count;
    u32 flag_total;
} FlagCount;

static FlagCount count_set_event_flags_e_countSetEventFlags(void) {
    FlagCount result;
    u32 remaining = call_e_getFlagTotal();
    u32 flag_id = call_ow_getEventFlagIds(0);
    u32 set_count = 0;
    s32 remaining_before;

    /* Runs at least once, then continues while the count before this pass was signed > 1. */
    do {
        if (!call_TestEventFlag_e_countSetEventFlags(flag_id).z)    /* Z clear means the flag is set */
            set_count++;
        flag_id++;
        remaining_before = remaining;
        remaining--;
    } while (remaining_before > 1);

    result.set_count = set_count;
    result.flag_total = call_e_getFlagTotal();
    return result;
}

/* e_countSetEventFlags: - -> r0 (set count), r1 (total); flags from cmp r0, r1.
 * r5 and r7 are restored by the original's pop, so they stay as on entry. */
Next e_countSetEventFlags(void) {
    FlagCount counts = count_set_event_flags_e_countSetEventFlags();
    R0 = counts.set_count;
    R1 = counts.flag_total;
    SET_FLAGS_CMP(counts.set_count, counts.flag_total);
    RETURN_TO_CALLER();
}

/* ── clearCybercrowLesson ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_minigame_effect_slot2(void);
/* generated wrapper: e_initMinigameEffectSlot2 calls its typed function init_minigame_effect_slot2 directly (C values, no guest registers) */
static inline void call_e_initMinigameEffectSlot2(void) {
    init_minigame_effect_slot2();
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearCybercrowLesson(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

typedef struct {
    u32 first_entry_flags;   /* event flag bits for the first entry */
    u32 second_entry_flags;  /* event flag bits for the second entry */
    u32 extra_a, extra_b, extra_c;  /* not used by this caller */
} call_ow_getEventFlagIds_result_clearCybercrowLesson;
/* register form: generated wrapper: ow_getEventFlagIds has no typed C interface yet */
static inline call_ow_getEventFlagIds_result_clearCybercrowLesson call_ow_getEventFlagIds_clearCybercrowLesson(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_getEventFlagIds);
    return (call_ow_getEventFlagIds_result_clearCybercrowLesson){ R0, R1, R4, R6, R7 };
}

typedef struct { u32 flags_left, flag_cursor, flag_word, count_left, last_flag; } call_ClearEventFlagRange_result;
/* register form: generated wrapper: ClearEventFlagRange has no typed C interface yet */
static inline call_ClearEventFlagRange_result call_ClearEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(ClearEventFlagRange);
    return (call_ClearEventFlagRange_result){ R1, R2, R3, R4, R5 };
}

/* Sizes for the cybercrow lesson reset. */
enum {
    LESSON_BUFFER_BYTES = 0xA0,     /* size of the lesson buffer at byte_2000D20 */
    LESSON_FLAGS_PER_RANGE = 8,     /* event flags cleared per flag range */
};

/* Clears the cybercrow lesson flags. Runs the effect-slot init, zero-fills the
 * lesson buffer (byte_2000D20), then clears the event flag range for each of the
 * two entry flag bitfields returned by ow_getEventFlagIds. */
void clear_cybercrow_lesson_flags(void) {
    call_e_initMinigameEffectSlot2();
    call_ZeroFillByWord_clearCybercrowLesson(A_byte_2000D20, LESSON_BUFFER_BYTES);

    u32 first_entry_flags = call_ow_getEventFlagIds_clearCybercrowLesson(0).first_entry_flags;
    call_ClearEventFlagRange(first_entry_flags, LESSON_FLAGS_PER_RANGE);

    u32 second_entry_flags = call_ow_getEventFlagIds_clearCybercrowLesson(0).second_entry_flags;
    call_ClearEventFlagRange(second_entry_flags, LESSON_FLAGS_PER_RANGE);
}

/* clearCybercrowLesson: 081431C6-081431F8 THUMB */
Next clearCybercrowLesson(void) {
    clear_cybercrow_lesson_flags();
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowGetCrowRecord ── */
/* Address of crow record number `index`: the table at byte_2000D20 holds
 * 0x14-byte records. Returns the record's address (the original's r0 result). */
#define CYBERCROW_RECORD_SIZE 0x14

u32 cybercrow_record_address(u32 index) {
    return A_byte_2000D20 + index * CYBERCROW_RECORD_SIZE;
}

/* ow_cybercrowGetCrowRecord(r0 = index) -> r0 = record address.
 * r4-r6 are restored by the original's pop, so they keep their values
 * and the adapter does not write them. */
Next ow_cybercrowGetCrowRecord(void) {
    R0 = cybercrow_record_address(R0);
    RETURN_TO_CALLER();
}

/* ── init_setRandomTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 cybercrow_record_address(u32 index);
/* generated wrapper: ow_cybercrowGetCrowRecord calls its typed function cybercrow_record_address directly (C values, no guest registers) */
static inline u8 *call_ow_cybercrowGetCrowRecord(u32 index) {
    return G(u8, cybercrow_record_address(index));
}

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

/* Crow record field holding the random timer (halfword at +6). */
#define CROW_RECORD_TIMER_OFFSET 6

/* Timer = 30 + a random 0..63. Stores it in the crow record returned by
 * ow_cybercrowGetCrowRecord(crow_id). */
static void set_random_timer(u32 crow_id) {
    u32 record = (u32)(uintptr_t)call_ow_cybercrowGetCrowRecord(crow_id);
    u32 rng = call_GetRNG();
    u16 timer = 0x1E + (rng & 0x3F);
    ST16(record + CROW_RECORD_TIMER_OFFSET, timer);
}

/* init_setRandomTimer(r0 = crow_id) -> r4 r5 r7 (restored to their entry values).
 * The callees clobber r4 and r6 through their generated wrappers, so the
 * entry values of r4-r7 are saved and written back, as the original's pop does. */
Next init_setRandomTimer(void) {
    u32 saved[4] = { R4, R5, R6, R7 };
    set_random_timer(R0);
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowRearmRandomCountdown_8143220 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 cybercrow_record_address(u32 index);
/* generated wrapper: ow_cybercrowGetCrowRecord calls its typed function cybercrow_record_address directly (C values, no guest registers) */
static inline u8 *call_ow_cybercrowGetCrowRecord_sub_8143220(u32 index) {
    return G(u8, cybercrow_record_address(index));
}

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_sub_8143220(void) {
    return advance_rng_GetRNG().result;
}

void set_crow_record_state(u32 crowId, u8 newState);
/* generated wrapper: ow_cybercrowSetCrowRecordState calls its typed function set_crow_record_state directly (C values, no guest registers) */
static inline void call_ow_cybercrowSetCrowRecordState_sub_8143220(u32 crowId, u32 newState) {
    set_crow_record_state(crowId, (u8)newState);
}

/* Registers the original restores from its stack frame before returning. */
typedef struct {
    u32 r4;
    u32 r5;
    u32 r7;
} crow_saved_regs;

/* Give a crow record a random 30..93 value in its field at +2, then mark the record
 * state as 1. The caller's r4/r5/r7 are passed in and returned unchanged, since the
 * original restores them from the stack. */
static crow_saved_regs reseed_crow_record(u32 crowId, u32 savedR4, u32 savedR5, u32 savedR7) {
    u32 record = (u32)(uintptr_t)call_ow_cybercrowGetCrowRecord_sub_8143220(crowId);
    u32 rng = call_GetRNG_sub_8143220();
    u32 randomPart = rng & 0x3F;
    u16 value = 0x1E + randomPart;

    ST16(record + 2, value);
    call_ow_cybercrowSetCrowRecordState_sub_8143220(crowId, 1);

    crow_saved_regs saved = { savedR4, savedR5, savedR7 };
    return saved;
}

/* ow_cybercrowRearmRandomCountdown_8143220(r0 = crowId) -> r4 r5 r7 restored to their entry values */
Next ow_cybercrowRearmRandomCountdown_8143220(void) {
    crow_saved_regs saved = reseed_crow_record(R0, R4, R5, R7);
    R4 = saved.r4;
    R5 = saved.r5;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonCheckCrowCollisions ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_calc_hypotFixed12_result_ow_crowLessonCheckCrowCollisions;
/* register form: generated wrapper: calc_hypotFixed12 has no typed C interface yet */
static inline call_calc_hypotFixed12_result_ow_crowLessonCheckCrowCollisions call_calc_hypotFixed12_ow_crowLessonCheckCrowCollisions(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calc_hypotFixed12);
    return (call_calc_hypotFixed12_result_ow_crowLessonCheckCrowCollisions){ R0, R2, R3 };
}

void set_crow_record_state(u32 crowId, u8 newState);
/* generated wrapper: ow_cybercrowSetCrowRecordState calls its typed function set_crow_record_state directly (C values, no guest registers) */
static inline void call_ow_cybercrowSetCrowRecordState(u32 crowId, u32 newState) {
    set_crow_record_state(crowId, (u8)newState);
}

/* Crow slot layout: 0x14 bytes per slot, slots start at A_byte_2000D20.
 *   +0x00 u8  active flag (0 = empty slot)
 *   +0x08 s32 x position (fixed point)
 *   +0x0C s32 y position (fixed point)
 */
#define CROW_SLOT_SIZE_ow_crowLessonCheckCrowCollisions         0x14
#define CROW_SLOT_COUNT_ow_crowLessonCheckCrowCollisions        8
#define CROW_POS_X             0x08
#define CROW_POS_Y             0x0C
#define CROW_HIT_DISTANCE      (6 << 16)   /* 6.0 in 16.16 fixed point */
#define CROW_RECORD_STATE_ARG  2

/* For each active crow, look at the later slots. The first active crow
 * within CROW_HIT_DISTANCE sets the record state of the earlier crow, and
 * the scan then moves on to the next slot after it. */
static void crow_lesson_check_crow_collisions(void) {
    u32 crow = 0;
    u32 base = A_byte_2000D20;

    for (; crow < CROW_SLOT_COUNT_ow_crowLessonCheckCrowCollisions; crow++, base += CROW_SLOT_SIZE_ow_crowLessonCheckCrowCollisions) {
        if (LD8(base) == 0)
            continue;

        u32 other = crow + 1;
        u32 otherBase = base + CROW_SLOT_SIZE_ow_crowLessonCheckCrowCollisions;
        do {
            if (LD8(otherBase) != 0) {
                u32 dx = LD32(otherBase + CROW_POS_X) - LD32(base + CROW_POS_X);
                u32 dy = LD32(otherBase + CROW_POS_Y) - LD32(base + CROW_POS_Y);
                u32 dist = call_calc_hypotFixed12_ow_crowLessonCheckCrowCollisions(dx, dy).r0;

                if ((s32)dist < CROW_HIT_DISTANCE) {
                    call_ow_cybercrowSetCrowRecordState(crow, CROW_RECORD_STATE_ARG);
                    break;
                }
            }
            otherBase += CROW_SLOT_SIZE_ow_crowLessonCheckCrowCollisions;
            other++;
        } while (other < CROW_SLOT_COUNT_ow_crowLessonCheckCrowCollisions);
    }
}

/* Register output r2 is left by the last calc_hypotFixed12 call made inside
 * the typed function, so the adapter does not write R2 itself. */
Next ow_crowLessonCheckCrowCollisions(void) {
    crow_lesson_check_crow_collisions();
    RETURN_TO_CALLER();
}

/* ── t3_tickCrows ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_calc_hypotFixed12_result_t3_tickCrows;
/* register form: generated wrapper: calc_hypotFixed12 has no typed C interface yet */
static inline call_calc_hypotFixed12_result_t3_tickCrows call_calc_hypotFixed12_t3_tickCrows(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calc_hypotFixed12);
    return (call_calc_hypotFixed12_result_t3_tickCrows){ R0, R3 };
}

void set_crow_record_state(u32 crowId, u8 newState);
/* generated wrapper: ow_cybercrowSetCrowRecordState calls its typed function set_crow_record_state directly (C values, no guest registers) */
static inline void call_ow_cybercrowSetCrowRecordState_t3_tickCrows(u32 crowId, u32 newState) {
    set_crow_record_state(crowId, (u8)newState);
}

/* t3_tickCrows: 08143294-081432D8 THUMB, bn6f asm37_1.s:3144
 * For each of the 8 crow records: if it is active, alert it when the player
 * is close enough, then tick its state. The original's r3 output is the
 * calc_hypotFixed12 result left behind by the wrapper, and the callee-saved
 * registers are restored by the wrappers, so the adapter writes nothing. */

#define CROW_COUNT          8
#define CROW_RECORD_STRIDE  0x14
#define CROW_STATE_ALERTED  8
#define CROW_ALERT_RANGE    0x00FA0000u   /* distance (signed) below this alerts the crow */

/* Crow record layout (stride 0x14): +0 active flag, +1 state, +8 y, +0xC x. */
void tick_crows(void) {
    u32 crow = A_byte_2000D20;

    for (u32 slot = 0; slot < CROW_COUNT; slot++, crow += CROW_RECORD_STRIDE) {
        if (LD8(crow) == 0)
            continue;

        OWPlayerObject *player = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;
        u32 dx = LD32(crow + 0xC) - player->Y;
        u32 dy = LD32(crow + 8) - player->X;
        u32 distance = call_calc_hypotFixed12_t3_tickCrows(dx, dy).r0;

        if ((s32)distance < (s32)CROW_ALERT_RANGE)
            ST8(crow + 1, CROW_STATE_ALERTED);

        call_ow_cybercrowSetCrowRecordState_t3_tickCrows(slot, 1);
    }
}

Next t3_tickCrows(void) {
    tick_crows();
    RETURN_TO_CALLER();
}

/* ── getCybercrowCrowsState3 ── */
/* Cybercrow lesson slots have their state byte at the start of each record. */
#define CROW_SLOT_COUNT   8
#define CROW_SLOT_SIZE    0x14
#define CROW_STATE_3      3

/* Count crows in state 3. */
static u32 count_crows_in_state3(void) {
    u32 count = 0;
    u8 *slot = byte_2000D20;

    for (u32 i = 0; i < CROW_SLOT_COUNT; i++) {
        if (*slot == CROW_STATE_3)
            count++;
        slot += CROW_SLOT_SIZE;
    }
    return count;
}

/* getCybercrowCrowsState3() -> r0 = count, with N/Z set from r0. */
Next getCybercrowCrowsState3(void) {
    R0 = count_crows_in_state3();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowSetCrowRecordState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 cybercrow_record_address(u32 index);
/* generated wrapper: ow_cybercrowGetCrowRecord calls its typed function cybercrow_record_address directly (C values, no guest registers) */
static inline u8 *call_ow_cybercrowGetCrowRecord_ow_cybercrowSetCrowRecordState(u32 index) {
    return G(u8, cybercrow_record_address(index));
}

/* Set a crow's record state byte, except when it is already 3, which is never overwritten.
 * The original reads the record pointer from the wrapper's r0 and does not write r4-r7. */
void set_crow_record_state(u32 crowId, u8 newState) {
    u8 *record = call_ow_cybercrowGetCrowRecord_ow_cybercrowSetCrowRecordState(crowId);
    if (*record != 3)
        *record = newState;
}

/* ow_cybercrowSetCrowRecordState(r0 = crow id, r1 = new state) -> nothing */
Next ow_cybercrowSetCrowRecordState(void) {
    set_crow_record_state(R0, (u8)R1);
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowTrySpawnAroundPlayer_8143314 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; bool z, n, c, v; } call_crow_decrementCounter_result;
/* register form: generated wrapper: crow_decrementCounter has no typed C interface yet */
static inline call_crow_decrementCounter_result call_crow_decrementCounter(void) {
    GUEST_CALL(crow_decrementCounter);
    return (call_crow_decrementCounter_result){ R0, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; } call_sub_814343A_result_sub_8143314;
/* register form: generated wrapper: sub_814343A has no typed C interface yet */
static inline call_sub_814343A_result_sub_8143314 call_sub_814343A_sub_8143314(void) {
    GUEST_CALL(sub_814343A);
    return (call_sub_814343A_result_sub_8143314){ R1, R2, R3, R5 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetRNG_result_sub_8143314;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_sub_8143314 call_GetRNG_sub_8143314(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_sub_8143314){ R0, R2, R3, R7 };
}

typedef struct { u32 r4, r5, r7; } call_init_setRandomTimer_result;
/* register form: generated wrapper: init_setRandomTimer has no typed C interface yet */
static inline call_init_setRandomTimer_result call_init_setRandomTimer(u32 r0) {
    R0 = r0;
    GUEST_CALL(init_setRandomTimer);
    return (call_init_setRandomTimer_result){ R4, R5, R7 };
}

typedef struct { u32 r4, r5, r7; } call_ow_cybercrowRearmRandomCountdown_8143220_result;
/* register form: generated wrapper: ow_cybercrowRearmRandomCountdown_8143220 has no typed C interface yet */
static inline call_ow_cybercrowRearmRandomCountdown_8143220_result call_ow_cybercrowRearmRandomCountdown_8143220(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_cybercrowRearmRandomCountdown_8143220);
    return (call_ow_cybercrowRearmRandomCountdown_8143220_result){ R4, R5, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SpawnOverworldMapObject_result_sub_8143314;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_sub_8143314 call_SpawnOverworldMapObject_sub_8143314(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_sub_8143314){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CYBERCROW_SLOT_COUNT = 6,
    CYBERCROW_SLOT_SIZE = 0x14,
    CYBERCROW_MAP_OBJECT = 0x18
};

/* Try to spawn one cybercrow when the shared countdown expires. */
static u32 try_spawn_cybercrow(void) {
    /* register form: The counter wrapper omits the incoming slot pointer.
     * The spawn wrapper also inherits overflow from the Y subtraction,
     * and the full-pool path must replace the callee's flags. */
    R5 = A_byte_2000D20;
    call_crow_decrementCounter_result counter = call_crow_decrementCounter();
    if (!counter.z)
        return counter.r0;

    call_sub_814343A_sub_8143314();
    u32 slot = A_byte_2000D20;
    u32 active = 0;

    for (u32 index = 0; index < CYBERCROW_SLOT_COUNT; ++index, slot += CYBERCROW_SLOT_SIZE) {
        active = LD8(slot);
        if (active)
            continue;

        /* Reserve the first free slot and initialize its timers. */
        ST8(slot, 1);
        ST8(slot + 1, 0);
        u32 seed = call_GetRNG_sub_8143314().r0;
        ST16(slot + 4, seed);

        R4 = index;
        R5 = slot;
        call_init_setRandomTimer(index);
        call_ow_cybercrowRearmRandomCountdown_8143220(index);

        /* Choose one of sixteen directions around the player. */
        u32 angleOffset = (call_GetRNG_sub_8143314().r0 & 0xF0) * 2;
        u32 dx = (u32)LDS16(A_math_cosTable + angleOffset) << 16;
        u32 dy = (u32)LDS16(A_math_sinTable + angleOffset) << 16;

        GameState *gameState = G(GameState, LD32(A_eToolkit + oToolkit_GameStatePtr));
        Rec_try_spawn_cybercrow_player *player = G(Rec_try_spawn_cybercrow_player, LD32((u32)(uintptr_t)gameState + oGameState_OverworldPlayerObjectPtr));
        ST32(slot + 8, LD32((u32)(uintptr_t)player + 0x1C) - dx);
        u32 playerY = LD32((u32)(uintptr_t)player + 0x20);
        ST32(slot + 0xC, playerY - dy);

        SET_FLAGS_CMP(playerY, dy);
        return call_SpawnOverworldMapObject_sub_8143314(CYBERCROW_MAP_OBJECT, 0, 0, 0, index).r0;
    }

    /* All six slots are occupied. Leave the final loop comparison intact. */
    SET_FLAGS_CMP(CYBERCROW_SLOT_COUNT, CYBERCROW_SLOT_COUNT);
    return active;
}

Next ow_cybercrowTrySpawnAroundPlayer_8143314(void) {
    u32 saved4 = R4, saved5 = R5, saved7 = R7, returnAddress = LR;
    R0 = try_spawn_cybercrow();
    R4 = saved4;
    R5 = saved5;
    R7 = saved7;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── e_initMinigameEffectSlot2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MinigameEffectResult init_minigame_effect(u32 effect_arg);
/* generated wrapper: initMinigameEffect_8003a64 calls its typed function init_minigame_effect directly (C values, no guest registers) */
static inline void call_initMinigameEffect_8003a64_e_initMinigameEffectSlot2(u32 effect_arg) {
    init_minigame_effect(effect_arg);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_e_initMinigameEffectSlot2(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void set_minigame_effect_slot2_mode(u8 mode);
/* generated wrapper: e_setMinigameEffectSlot2Mode calls its typed function set_minigame_effect_slot2_mode directly (C values, no guest registers) */
static inline void call_e_setMinigameEffectSlot2Mode(u32 mode) {
    set_minigame_effect_slot2_mode((u8)mode);
}

void store_rng_low_bits(void);
/* generated wrapper: sub_8143406 calls its typed function store_rng_low_bits directly (C values, no guest registers) */
static inline void call_sub_8143406(void) {
    store_rng_low_bits();
}

typedef struct { u32 scratchA, scratchB; } call_sub_814343A_result;
/* register form: generated wrapper: sub_814343A has no typed C interface yet */
static inline call_sub_814343A_result call_sub_814343A(void) {
    GUEST_CALL(sub_814343A);
    return (call_sub_814343A_result){ R2, R3 };
}

enum {
    MINIGAME_EFFECT_SLOT2_INDEX = 2,        /* effect index passed to the effect init */
    MINIGAME_EFFECT_SLOT2_BUF_SIZE = 0x40,  /* bytes of the slot 2 work area to clear */
    MINIGAME_EFFECT_SLOT2_MODE = 5          /* mode set for slot 2 */
};

/* e_initMinigameEffectSlot2: 0814339C-081433C2 THUMB
 * Sets up minigame effect slot 2: initializes the effect, clears its work area
 * inside the effect block, sets mode 5, then runs the two follow-up steps.
 * The original saves one register on entry and restores it on return, so it is left unchanged. */
void init_minigame_effect_slot2(void) {
    u32 workArea = A_eStruct2001010 + offsetof(Struct2001010, Unk_08);

    call_initMinigameEffect_8003a64_e_initMinigameEffectSlot2(MINIGAME_EFFECT_SLOT2_INDEX);
    call_ZeroFillByWord_e_initMinigameEffectSlot2(workArea, MINIGAME_EFFECT_SLOT2_BUF_SIZE);
    call_e_setMinigameEffectSlot2Mode(MINIGAME_EFFECT_SLOT2_MODE);
    call_sub_8143406();
    call_sub_814343A();
}

/* e_initMinigameEffectSlot2: no register results; the saved register is restored to its entry value */
Next e_initMinigameEffectSlot2(void) {
    init_minigame_effect_slot2();
    RETURN_TO_CALLER();
}

/* ── sub_81433C2 ── */
/* Store the low byte of value at byte_2001018 (eStruct2001010 + 0x8).
 * eStruct2001010 is a fixed address, so the store needs no base register. */
void store_struct2001010_byte(u8 value) {
    byte_2001018 = value;
}

/* sub_81433C2(r0 = value) -> nothing; r4-r7 and the return address are untouched. */
Next sub_81433C2(void) {
    store_struct2001010_byte((u8)R0);
    RETURN_TO_CALLER();
}

/* ── e_getFlagTotal ── */
/* Returns the flag total byte kept at byte_2001018 (the struct at eStruct2001010, offset 8). */
u32 read_flag_total(void) {
    /* The header lists no member for this byte (total flag count) */
    return byte_2001018;
}

/* e_getFlagTotal: no inputs. Returns the flag total in r0; r4-r7 are left as the caller had them. */
Next e_getFlagTotal(void) {
    R0 = read_flag_total();
    RETURN_TO_CALLER();
}

/* ── e_setMinigameEffectSlot2Mode ── */
/* Set the minigame effect slot 2 mode byte (eStruct2001010.Unk_09). */
void set_minigame_effect_slot2_mode(u8 mode) {
    eStruct2001010.Unk_09 = mode;
}

/* e_setMinigameEffectSlot2Mode(r0 = mode) -> - */
Next e_setMinigameEffectSlot2Mode(void) {
    set_minigame_effect_slot2_mode((u8)R0);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonFlagCheck ── */
/* Crow lesson flag: the byte at 0x2001019 (eStruct2001010 + 9).
 * Returns the raw byte; the caller tests it for zero. */
u8 crow_lesson_flag(void) {
    return byte_2001019;
}

/* ow_crowLessonFlagCheck(): sets Z if the crow lesson flag byte is zero, N from its bit 7.
 * The original pops r4-r7 back to their entry values, so r5 is left untouched here
 * (not set to eStruct2001010) and r4-r7 are preserved. */
Next ow_crowLessonFlagCheck(void) {
    R0 = crow_lesson_flag();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_addByteSaturatingAt5 ── */
/* Largest value the byte at eStruct2001010.Unk_09 may hold after an add. */
enum { BYTE_SATURATION_MAX = 5 };

/* Adds the addend to eStruct2001010.Unk_09, capping the stored result at BYTE_SATURATION_MAX.
 * Only that byte and the flags change. */
void add_byte_saturating_at_5(u32 addend) {
    u32 sum = eStruct2001010.Unk_09 + addend;

    /* Signed compare: anything above the maximum saturates to it. */
    if ((s32)sum > BYTE_SATURATION_MAX)
        sum = BYTE_SATURATION_MAX;
    eStruct2001010.Unk_09 = sum;
}

/* e_addByteSaturatingAt5(addend in the first argument register) -> nothing */
Next e_addByteSaturatingAt5(void) {
    add_byte_saturating_at_5(R0);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonSubtractCounter ── */
/* Subtract `amount` from the crow lesson counter byte, clamping at zero.
 * The original compares as signed (bge), so the clamp applies when the
 * counter is below `amount` in signed terms. */
void subtract_crow_lesson_counter(u32 amount) {
    u32 counter = byte_2001019;
    u32 result = counter - amount;

    if ((s32)counter < (s32)amount)
        result = 0;

    byte_2001019 = result;
}

/* ow_crowLessonSubtractCounter(r0 = amount) -> none */
Next ow_crowLessonSubtractCounter(void) {
    subtract_crow_lesson_counter(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8143406 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum { RNG_LOW_BITS_MASK = 3 };   /* keeps the two low bits of the RNG value */

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_sub_8143406(void) {
    return advance_rng_GetRNG().result;
}

/* Store the low two bits of a fresh RNG roll in byte_200101A (eStruct2001010 + 0xA). */
void store_rng_low_bits(void) {
    u32 new_seed = call_GetRNG_sub_8143406();
    byte_200101A = new_seed & RNG_LOW_BITS_MASK;
}

/* sub_8143406() -> (no outputs; r0-r3 and lr are clobbered, r4-r7 preserved) */
Next sub_8143406(void) {
    store_rng_low_bits();
    RETURN_TO_CALLER();
}

/* ── sub_814343A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ByteFill has no typed C interface yet */
static inline void call_ByteFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(ByteFill);
}

typedef struct { u32 index, scratch_cursor, draw_count, table_pos; } call_pickWeightedIndex_8000E3A_result;
/* register form: generated wrapper: pickWeightedIndex_8000E3A has no typed C interface yet */
static inline call_pickWeightedIndex_8000E3A_result call_pickWeightedIndex_8000E3A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(pickWeightedIndex_8000E3A);
    return (call_pickWeightedIndex_8000E3A_result){ R0, R2, R3, R5 };
}

/* Scratch buffer size, fill byte, and number of weighted choices. */
#define SCRATCH_BYTES  0x10
#define SCRATCH_FILL   0x20
#define PICK_CHOICES   3

/* Fill a scratch buffer, pick a weighted index using it, and set the Cybercrow spawn cooldown to the
 * table entry at that index. */
static void fill_pick_and_store(u32 scratch) {
    call_ByteFill(scratch, SCRATCH_BYTES, SCRATCH_FILL);
    call_pickWeightedIndex_8000E3A_result pick =
        call_pickWeightedIndex_8000E3A(scratch, PICK_CHOICES);
    /* Cooldown value table */
    u32 cooldown = byte_8143464[pick.index];
    /* Cybercrow spawn cooldown word */
    dword_200101C.unk_00 = cooldown;
}

/* register form: the scratch buffer lives on the stack, so its guest address (SP)
 * is passed to the callee and the stack is restored afterwards. r5 is saved on entry
 * and restored on return, as the original's pop does. */
Next sub_814343A(void) {
    u32 entry_r5 = R5;
    SP -= SCRATCH_BYTES;
    fill_pick_and_store(SP);
    SP += SCRATCH_BYTES;
    R5 = entry_r5;
    R0 = 0;
    R1 = A_byte_8143464;
    RETURN_TO_CALLER();
}

/* ── crow_decrementCounter ── */
/* Counter value after one tick, plus the value it had before the tick.
 * The previous value is kept because the original's flags come from its
 * subtraction of 1. */
typedef struct {
    u32 remaining;
    u32 previous;
} CrowCounterStep;

/* Count the crow counter down by one, stopping at zero. */
static CrowCounterStep crow_tick_counter(void) {
    CrowCounterStep step;
    u32 counter = dword_200101C.unk_00;   /* Crow counter (eStruct2001010+0xC) */

    step.previous = counter;
    if ((s32)counter > 0)
        step.remaining = counter - 1;
    else
        step.remaining = 0;

    dword_200101C.unk_00 = step.remaining;   /* Crow counter */
    return step;
}

/* crow_decrementCounter: 08143470-08143482 THUMB, bn6f asm37_1.s:3464 */
Next crow_decrementCounter(void) {
    u32 saved_r5 = R5;   /* the original pushes and pops r5, so it comes back unchanged */
    CrowCounterStep step = crow_tick_counter();

    R0 = step.remaining;
    R5 = saved_r5;
    SET_FLAGS_CMP(step.previous, 1);   /* C and V as the original's SUBS r0, #1 */
    SET_FLAGS_NZ(step.remaining);      /* N and Z as the original's TST r0, r0 */
    RETURN_TO_CALLER();
}

/* ── sub_8143482 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; bool z, n; } call_ow_crowLessonTestAvailable_81434BA_result;
/* register form: generated wrapper: ow_crowLessonTestAvailable_81434BA has no typed C interface yet */
static inline call_ow_crowLessonTestAvailable_81434BA_result call_ow_crowLessonTestAvailable_81434BA(void) {
    GUEST_CALL(ow_crowLessonTestAvailable_81434BA);
    return (call_ow_crowLessonTestAvailable_81434BA_result){ R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

work_area_init_result do_work_area_init(void);
/* generated wrapper: initWorkArea5_80468BA calls its typed function do_work_area_init directly (C values, no guest registers) */
static inline void call_initWorkArea5_80468BA_sub_8143482(void) {
    do_work_area_init();
}

AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6_sub_8143482(u32 owner, u32 index, u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_callAIDispatch_8046818_result_sub_8143482;
/* register form: generated wrapper: battle_callAIDispatch_8046818 has no typed C interface yet */
static inline call_battle_callAIDispatch_8046818_result_sub_8143482 call_battle_callAIDispatch_8046818_sub_8143482(void) {
    GUEST_CALL(battle_callAIDispatch_8046818);
    return (call_battle_callAIDispatch_8046818_result_sub_8143482){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; } call_battleObject_updateSpriteGfxForAll_8046854_result_sub_8143482;
/* register form: generated wrapper: battleObject_updateSpriteGfxForAll_8046854 has no typed C interface yet */
static inline call_battleObject_updateSpriteGfxForAll_8046854_result_sub_8143482 call_battleObject_updateSpriteGfxForAll_8046854_sub_8143482(void) {
    GUEST_CALL(battleObject_updateSpriteGfxForAll_8046854);
    return (call_battleObject_updateSpriteGfxForAll_8046854_result_sub_8143482){ R2, R3, R8, R9, R10, R11, R12 };
}

/* sub_8143482 (0x08143482): crow lesson check, run once per frame.
 * If the lesson test is not available, do nothing. Otherwise, if the
 * lesson-pending flag is set, clear it and re-init the two AI chip queue
 * slots, then run the AI dispatch and sprite update. The outputs r8-r12
 * are left behind by the callees; on the early-out path they are untouched. */
#define CROW_LESSON_FLAG_OFS (A_byte_2001013 - 0x2001010)

static void update_crow_lesson_state(void) {
    call_ow_crowLessonTestAvailable_81434BA_result test =
        call_ow_crowLessonTestAvailable_81434BA();
    if (!test.z)                       /* bne: test not available */
        return;

    if (LD8(A_eStruct2001010 + CROW_LESSON_FLAG_OFS) != 0) {
        ST8(A_eStruct2001010 + CROW_LESSON_FLAG_OFS, 0);   /* consume the pending flag */
        call_initWorkArea5_80468BA_sub_8143482();
        call_battleObject_initAIChipQueueSlot_80468C6_sub_8143482(8, 0, 0);
        call_battleObject_initAIChipQueueSlot_80468C6_sub_8143482(9, 1, 0);
    }

    call_battle_callAIDispatch_8046818_sub_8143482();
    call_battleObject_updateSpriteGfxForAll_8046854_sub_8143482();
}

Next sub_8143482(void) {
    update_crow_lesson_state();
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonTestAvailable_81434BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PetMenuFlagTest test_pet_menu_flag(u32 mask);
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline bool call_TestPETMenuDataFlag_ow_crowLessonTestAvailable_81434BA(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return result.result == 0;
}

u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_ow_crowLessonTestAvailable_81434BA(void) {
    return crow_lesson_area_index();
}

u32 crow_lesson_text_id(void);
/* generated wrapper: ow_crowLessonGetTextId calls its typed function crow_lesson_text_id directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetTextId_ow_crowLessonTestAvailable_81434BA(void) {
    return crow_lesson_text_id();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_ow_crowLessonTestAvailable_81434BA(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    CROW_LESSON_NO_AREA = 0xFF
};

/* Return 0 if the Cybercrow lesson can be offered here, or 1 otherwise. */
static u32 ow_crow_lesson_test_available(void) {
    if (!call_TestPETMenuDataFlag_ow_crowLessonTestAvailable_81434BA(1))
        return 1;

    if (call_ow_crowLessonGetAreaIndex_8143088_ow_crowLessonTestAvailable_81434BA() == CROW_LESSON_NO_AREA)
        return 1;

    /* The lesson's text ID also identifies its event flag. */
    u32 text_id = call_ow_crowLessonGetTextId_ow_crowLessonTestAvailable_81434BA();
    if (!call_TestEventFlag_ow_crowLessonTestAvailable_81434BA(text_id))
        return 1;

    return 0;
}

Next ow_crowLessonTestAvailable_81434BA(void) {
    R0 = ow_crow_lesson_test_available();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_groundmanMinigameTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5; } call_SetEventFlagRangeFromImmediate_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: SetEventFlagRangeFromImmediate has no typed C interface yet */
static inline call_SetEventFlagRangeFromImmediate_result_ow_groundmanMinigameTick call_SetEventFlagRangeFromImmediate_ow_groundmanMinigameTick(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetEventFlagRangeFromImmediate);
    return (call_SetEventFlagRangeFromImmediate_result_ow_groundmanMinigameTick){ R1, R2, R3, R4, R5 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_get_groundmanMinigameMapId_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: get_groundmanMinigameMapId has no typed C interface yet */
static inline call_get_groundmanMinigameMapId_result_ow_groundmanMinigameTick call_get_groundmanMinigameMapId_ow_groundmanMinigameTick(void) {
    GUEST_CALL(get_groundmanMinigameMapId);
    return (call_get_groundmanMinigameMapId_result_ow_groundmanMinigameTick){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlag_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_ow_groundmanMinigameTick call_TestEventFlag_ow_groundmanMinigameTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_ow_groundmanMinigameTick){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_ow_groundmanMinigameTick call_TestEventFlagFromImmediate_ow_groundmanMinigameTick(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_ow_groundmanMinigameTick){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void reset_groundman_minigame_progress(void);
/* generated wrapper: ow_resetGroundmanMinigameProgress calls its typed function reset_groundman_minigame_progress directly (C values, no guest registers) */
static inline void call_ow_resetGroundmanMinigameProgress(void) {
    reset_groundman_minigame_progress();
}

u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_ow_groundmanMinigameTick(void) {
    return find_groundman_minigame_map_index();
}

typedef struct { u32 r0, r1, r4, r5, r7; } call_groundmanMinigame_getEntryFlagPair_8143B5E_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E has no typed C interface yet */
static inline call_groundmanMinigame_getEntryFlagPair_8143B5E_result_ow_groundmanMinigameTick call_groundmanMinigame_getEntryFlagPair_8143B5E_ow_groundmanMinigameTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(groundmanMinigame_getEntryFlagPair_8143B5E);
    return (call_groundmanMinigame_getEntryFlagPair_8143B5E_result_ow_groundmanMinigameTick){ R0, R1, R4, R5, R7 };
}

typedef struct { u32 r3; } call_ClearEventFlag_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_ow_groundmanMinigameTick call_ClearEventFlag_ow_groundmanMinigameTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_ow_groundmanMinigameTick){ R3 };
}

typedef struct { u32 r0, r1, r2, r4, r6, r7; } call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_ow_groundmanMinigameTick call_ConvertGroundmanMinigameGridCoordsToMapCoords_ow_groundmanMinigameTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_ow_groundmanMinigameTick){ R0, R1, R2, R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3; } call_SpawnOverworldMapObject_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_ow_groundmanMinigameTick call_SpawnOverworldMapObject_ow_groundmanMinigameTick(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_ow_groundmanMinigameTick){ R1, R2, R3 };
}

void store_groundman_state_word(u32 state_word);
/* generated wrapper: ow_groundmanStoreStateWord_8143F58 calls its typed function store_groundman_state_word directly (C values, no guest registers) */
static inline void call_ow_groundmanStoreStateWord_8143F58(u32 state_word) {
    store_groundman_state_word(state_word);
}

typedef struct { u32 r2, r5, r6, r7; } call_saveGroundmanMinigameData_result;
/* register form: generated wrapper: saveGroundmanMinigameData has no typed C interface yet */
static inline call_saveGroundmanMinigameData_result call_saveGroundmanMinigameData(void) {
    GUEST_CALL(saveGroundmanMinigameData);
    return (call_saveGroundmanMinigameData_result){ R2, R5, R6, R7 };
}

void switch_groundman_npc_list(void);
/* generated wrapper: ow_switchGroundmanNpcList calls its typed function switch_groundman_npc_list directly (C values, no guest registers) */
static inline void call_ow_switchGroundmanNpcList(u32 unused_r5, u32 unused_r6, u32 unused_r7) {
    switch_groundman_npc_list();
}

typedef struct { u32 r1, r2, r3, r5; } call_StartCutscene_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_ow_groundmanMinigameTick call_StartCutscene_ow_groundmanMinigameTick(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_ow_groundmanMinigameTick){ R1, R2, R3, R5 };
}

u32 set_cutscene_active_head(void);
/* generated wrapper: e_setCutsceneActive calls its typed function set_cutscene_active_head directly (C values, no guest registers) */
static inline void call_e_setCutsceneActive(void) {
    set_cutscene_active_head();
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result_ow_groundmanMinigameTick;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_ow_groundmanMinigameTick call_ClearEventFlagFromImmediate_ow_groundmanMinigameTick(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_ow_groundmanMinigameTick){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void groundman_minigame_tick(u32 npcContext, u32 entryFlag) {
    call_SetEventFlagRangeFromImmediate_ow_groundmanMinigameTick(EVENT_1670 >> 8, EVENT_1670 & 0xFF, 0x30);

    u32 mapFlag = call_get_groundmanMinigameMapId_ow_groundmanMinigameTick().r0;
    if (!call_TestEventFlag_ow_groundmanMinigameTick(mapFlag).z)
        return;

    /* Reset progress when entering a different map or restarting the minigame. */
    GameState *mapState = eToolkit.GameStatePtr;
    u8 area = mapState->MapGroup;
    u8 previousArea = mapState->LastMapGroup;
    u8 map = mapState->MapNumber;
    u8 previousMap = mapState->LastMapNumber;

    if (!call_TestEventFlagFromImmediate_ow_groundmanMinigameTick(EVENT_D30 >> 8, EVENT_D30 & 0xFF).z ||
        area != previousArea || map != previousMap) {
        call_ow_resetGroundmanMinigameProgress();
    }

    /* Spawn the remaining objects in this map's minigame layout. */
    u32 mapIndex = call_GetGroundmanMinigameMapIndex_ow_groundmanMinigameTick();
    u32 entry = off_8143804[mapIndex];

    for (u32 index = 0; LD8(entry) != 0xFF; ++index, entry += 4) {
        call_groundmanMinigame_getEntryFlagPair_8143B5E_result_ow_groundmanMinigameTick flags =
            call_groundmanMinigame_getEntryFlagPair_8143B5E_ow_groundmanMinigameTick(index);
        entryFlag = flags.r1;

        if (!call_TestEventFlag_ow_groundmanMinigameTick(flags.r0).z)
            continue;

        call_ClearEventFlag_ow_groundmanMinigameTick(entryFlag);

        call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_ow_groundmanMinigameTick position =
            call_ConvertGroundmanMinigameGridCoordsToMapCoords_ow_groundmanMinigameTick(LD16(entry + 2));
        call_SpawnOverworldMapObject_ow_groundmanMinigameTick(0x2B, position.r0, position.r1, position.r2, index);
    }

    /* The layout terminator also holds the map's minigame state. */
    call_ow_groundmanStoreStateWord_8143F58(LD8(entry + 1));
    call_saveGroundmanMinigameData();
    call_ow_switchGroundmanNpcList(npcContext, entryFlag, entry);

    /* Play the pending cutscene once. */
    if (!call_TestEventFlagFromImmediate_ow_groundmanMinigameTick(EVENT_D36 >> 8, EVENT_D36 & 0xFF).z) {
        call_StartCutscene_ow_groundmanMinigameTick(A_byte_8093358, 0);
        call_e_setCutsceneActive();
        call_ClearEventFlagFromImmediate_ow_groundmanMinigameTick(EVENT_D36 >> 8, EVENT_D36 & 0xFF);
    }

    call_ClearEventFlagFromImmediate_ow_groundmanMinigameTick(EVENT_D30 >> 8, EVENT_D30 & 0xFF);
    call_ClearEventFlagFromImmediate_ow_groundmanMinigameTick(EVENT_D34 >> 8, EVENT_D34 & 0xFF);
    call_ClearEventFlagFromImmediate_ow_groundmanMinigameTick(EVENT_D35 >> 8, EVENT_D35 & 0xFF);
}

Next ow_groundmanMinigameTick(void) {
    u32 saved[] = { R4, R5, R6, R7 };
    groundman_minigame_tick(R5, R6);
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_groundmanStartCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool player_advance_allowed(void);
/* generated wrapper: check_playerCanAdvanceForward_8034C36 calls its typed function player_advance_allowed directly (C values, no guest registers) */
static inline bool call_check_playerCanAdvanceForward_8034C36_ow_groundmanStartCutscene(void) {
    bool result = player_advance_allowed();
    return ((u32)result) == 0;
}

typedef struct { u32 map_id, aux_b, aux_c, aux_d, aux_e; } call_get_groundmanMinigameMapId_result;
/* register form: generated wrapper: get_groundmanMinigameMapId has no typed C interface yet */
static inline call_get_groundmanMinigameMapId_result call_get_groundmanMinigameMapId(void) {
    GUEST_CALL(get_groundmanMinigameMapId);
    return (call_get_groundmanMinigameMapId_result){ R0, R4, R5, R6, R7 };
}

typedef struct { bool z, n; } call_TestEventFlag_result_ow_groundmanStartCutscene;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_ow_groundmanStartCutscene call_TestEventFlag_ow_groundmanStartCutscene(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_ow_groundmanStartCutscene){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 aux_value; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_ow_groundmanStartCutscene;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_ow_groundmanStartCutscene call_TestEventFlagFromImmediate_ow_groundmanStartCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_ow_groundmanStartCutscene){ R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 aux_value, aux_b; } call_SetEventFlagFromImmediate_result_ow_groundmanStartCutscene;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_ow_groundmanStartCutscene call_SetEventFlagFromImmediate_ow_groundmanStartCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_ow_groundmanStartCutscene){ R1, R3 };
}

u32 coord_interaction_allowed(Toolkit *toolkit_addr);
/* generated wrapper: ow_checkCoordInteractionAllowed_80357AE calls its typed function coord_interaction_allowed directly (C values, no guest registers) */
static inline bool call_ow_checkCoordInteractionAllowed_80357AE_ow_groundmanStartCutscene(void) {
    u32 result = coord_interaction_allowed(G(Toolkit, A_eToolkit));
    return result == 0;
}

u32 pick_tile_toward_object(void);
/* generated wrapper: ow_groundmanMinigameGetFacingGridCell_8143DEA calls its typed function pick_tile_toward_object directly (C values, no guest registers) */
static inline u32 call_sub_8143DEA(void) {
    return pick_tile_toward_object();
}

typedef struct { u32 entry_index, aux_b; bool z, n; } call_groundmanMinigameFindActiveEntry_result;
/* register form: generated wrapper: groundmanMinigameFindActiveEntry has no typed C interface yet */
static inline call_groundmanMinigameFindActiveEntry_result call_groundmanMinigameFindActiveEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(groundmanMinigameFindActiveEntry);
    return (call_groundmanMinigameFindActiveEntry_result){ R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 groundman_player_grid_index(void);
/* generated wrapper: groundmanMinigameGetPlayerGridIndex calls its typed function groundman_player_grid_index directly (C values, no guest registers) */
static inline u32 call_groundmanMinigameGetPlayerGridIndex(void) {
    return groundman_player_grid_index();
}

u32 groundman_minigame_flag_clear(u32 key);
/* generated wrapper: sub_8143BB0 calls its typed function groundman_minigame_flag_clear directly (C values, no guest registers) */
static inline bool call_sub_8143BB0(u32 key) {
    u32 result = groundman_minigame_flag_clear(key);
    return result == 0;
}

typedef struct { u32 aux_a, aux_b, aux_c, aux_d; bool z, n; } call_StartCutscene_result_ow_groundmanStartCutscene;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_ow_groundmanStartCutscene call_StartCutscene_ow_groundmanStartCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_ow_groundmanStartCutscene){ R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 aux_a, aux_b, aux_c; bool z, n, c, v; } call_ClearEventFlagFromImmediate_result_ow_groundmanStartCutscene;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_ow_groundmanStartCutscene call_ClearEventFlagFromImmediate_ow_groundmanStartCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_ow_groundmanStartCutscene){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 set_count, total_count, aux_c, aux_d, aux_e; } call_countSetEventFlags_result;
/* register form: generated wrapper: countSetEventFlags has no typed C interface yet */
static inline call_countSetEventFlags_result call_countSetEventFlags(void) {
    GUEST_CALL(countSetEventFlags);
    return (call_countSetEventFlags_result){ R0, R1, R3, R5, R7 };
}

u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_ow_groundmanStartCutscene(void) {
    return find_groundman_minigame_map_index();
}

u32 get_minigame_flag_word(void);
/* generated wrapper: sub_8143F72 calls its typed function get_minigame_flag_word directly (C values, no guest registers) */
static inline bool call_sub_8143F72_ow_groundmanStartCutscene(void) {
    u32 result = get_minigame_flag_word();
    return result == 0;
}

/* ow_groundmanStartCutscene: runs the overworld groundman minigame check each frame.
 * Bails out (clearing the scratch flags) if the player can't advance or the map's
 * flag is already set. Otherwise it arms or handles the D34/D35 flag pair, then
 * starts the matching cutscene. */

#define EVENT_GROUP_D   0xD
#define EVENT_FLAG_D34  0x34
#define EVENT_FLAG_D35  0x35

static bool event_flag_is_set(u32 flag) {
    return !call_TestEventFlagFromImmediate_ow_groundmanStartCutscene(EVENT_GROUP_D, flag).z;
}

void event_flag_set(u32 flag) {
    call_SetEventFlagFromImmediate_ow_groundmanStartCutscene(EVENT_GROUP_D, flag);
}

static void clear_scratch_flags(void) {
    call_ClearEventFlagFromImmediate_ow_groundmanStartCutscene(EVENT_GROUP_D, EVENT_FLAG_D34);
    call_ClearEventFlagFromImmediate_ow_groundmanStartCutscene(EVENT_GROUP_D, EVENT_FLAG_D35);
}

/* True if the event flag for the groundman minigame map is already set. */
static bool groundman_map_flag_is_set(void) {
    u32 map_id = call_get_groundmanMinigameMapId().map_id;
    return !call_TestEventFlag_ow_groundmanStartCutscene(map_id).z;
}

/* Coordinate interaction: starts the dialogue or start cutscene when the player is
 * in range. Always clears the scratch flags afterwards. */
static void groundman_coord_interaction(void) {
    if (call_ow_checkCoordInteractionAllowed_80357AE_ow_groundmanStartCutscene()) {
        u32 facing_cell = call_sub_8143DEA();
        if (!call_groundmanMinigameFindActiveEntry(facing_cell).z) {
            u32 player_grid_index = call_groundmanMinigameGetPlayerGridIndex();
            if (call_sub_8143BB0(player_grid_index))
                call_StartCutscene_ow_groundmanStartCutscene(A_groundmanMinigameDialogueCutscene_8092DE8, 0);
            else
                call_StartCutscene_ow_groundmanStartCutscene(A_groundmanMinigameStartCutscene_80933B8, 0);
        }
    }
    clear_scratch_flags();
}

static void groundman_start_cutscene(void) {
    if (call_check_playerCanAdvanceForward_8034C36_ow_groundmanStartCutscene() || groundman_map_flag_is_set()) {
        clear_scratch_flags();
        return;
    }

    if (!event_flag_is_set(EVENT_FLAG_D34)) {
        /* Arm D34 when the toolkit's game state reports a coordinate interaction. */
        if (eToolkit.GameStatePtr->CoordInteractionTriggered != 0)
            event_flag_set(EVENT_FLAG_D34);
    } else if (!event_flag_is_set(EVENT_FLAG_D35)) {
        event_flag_set(EVENT_FLAG_D35);
    } else {
        groundman_coord_interaction();
    }

    /* Both counts equal: play the map's end cutscene from the table. */
    call_countSetEventFlags_result counts = call_countSetEventFlags();
    if (counts.set_count == counts.total_count) {
        u32 table_index = call_GetGroundmanMinigameMapIndex_ow_groundmanStartCutscene();
        u32 script = dword_8143B1C[table_index];
        if (!call_StartCutscene_ow_groundmanStartCutscene(script, 0).z) {
            clear_scratch_flags();
            return;
        }
    }

    /* Otherwise, if the minigame's start check passes, play the start cutscene. */
    if (!call_sub_8143F72_ow_groundmanStartCutscene())
        return;
    u32 map_index = call_GetGroundmanMinigameMapIndex_ow_groundmanStartCutscene();
    call_StartCutscene_ow_groundmanStartCutscene(A_groundmanStartCutscene, map_index);
    clear_scratch_flags();
}

Next ow_groundmanStartCutscene(void) {
    groundman_start_cutscene();
    RETURN_TO_CALLER();
}

/* ── GetGroundmanMinigameMapIndex ── */
/* Value returned when the current map group is not a Groundman minigame map. */
#define GROUNDMAN_MINIGAME_MAP_NOT_FOUND 0xFF

/* Index of the current map group in GroundmanMinigameMaps (a halfword table ended by 0),
 * or GROUNDMAN_MINIGAME_MAP_NOT_FOUND if the map group is not a minigame map. */
u32 find_groundman_minigame_map_index(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    /* the original reads a halfword here (map group and the byte after it) */
    u16 map_group = *(u16 *)&game_state->MapGroup;
    u32 index = 0;
    for (;;) {
        /* GroundmanMinigameMaps is a halfword table ended by 0 */
        u16 table_map = GroundmanMinigameMaps[index];
        if (table_map == 0)
            return GROUNDMAN_MINIGAME_MAP_NOT_FOUND;   /* end of table: not a minigame map */
        if (table_map == map_group)
            return index;                              /* found: its index in the table */
        index++;
    }
}

/* GetGroundmanMinigameMapIndex: returns the minigame map index, or 0xFF if none.
 * r4-r7 are preserved. V is always clear on return: the original's last
 * overflow-setting instruction is a cmp of two small halfwords (or the
 * cmp of the matching entry). */
Next GetGroundmanMinigameMapIndex(void) {
    R0 = find_groundman_minigame_map_index();
    SET_FLAGS_CMP(R0, R0);             /* x - x never overflows: V = 0 */
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_getEntryFlagPair_8143B5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_groundmanMinigame_getEntryFlagPair_8143B5E(void) {
    return find_groundman_minigame_map_index();
}

/* Entry-flag pair for the current Groundman minigame map: two 16-bit table
 * values, each offset by the caller's value. */

EntryFlagPair groundman_entry_flag_pair(u32 add_value) {
    u32 map_index = call_GetGroundmanMinigameMapIndex_groundmanMinigame_getEntryFlagPair_8143B5E();
    u32 table_offset = map_index << 1;   /* halfword tables */

    EntryFlagPair pair;
    /* ROM table of first event flag ids per minigame map */
    pair.first = dword_8143B7C[table_offset / sizeof(*dword_8143B7C)] + add_value;
    /* ROM table of second event flag ids per minigame map */
    pair.second = dword_8143B84[table_offset / sizeof(*dword_8143B84)] + add_value;
    return pair;
}

/* groundmanMinigame_getEntryFlagPair_8143B5E(r0 = add value) -> r0, r1 */
Next groundmanMinigame_getEntryFlagPair_8143B5E(void) {
    EntryFlagPair pair = groundman_entry_flag_pair(R0);
    R0 = pair.first;
    R1 = pair.second;
    RETURN_TO_CALLER();
}

/* ── GetGroundmanMinigameProgGridCoordsAndTextScriptIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex(void) {
    return find_groundman_minigame_map_index();
}

/* Result of the lookup: r1 = text script index, r2 = prog grid coordinate. */
typedef struct {
    u32 text_script_index;
    u32 grid_coord;
} groundman_grid_lookup_result;

/* Looks up the text script index and grid coordinate for a position on the
 * current Groundman minigame map. The position is the caller's r0; the
 * original keeps it in r4 across the map-index call, so the callee's r4
 * output is not used here. */
static groundman_grid_lookup_result groundman_prog_grid_lookup(u32 position) {
    u32 map = call_GetGroundmanMinigameMapIndex_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex();

    /* Each map has one 4-byte entry in the active-flags and script tables. */
    u32 table_offset = map << 2;

    u32 map_origin = groundmanMinigameMapActiveFlags_8143bf0[table_offset / sizeof(*groundmanMinigameMapActiveFlags_8143bf0)];
    u32 delta = position - map_origin;

    /* Halfword table of script indices for this map, indexed by delta. */
    u32 script_table = off_814380C[table_offset / sizeof(*off_814380C)];

    groundman_grid_lookup_result result;
    result.text_script_index = LD16(script_table + (delta << 1));

    /* Grid coordinate: offset from EVENT_D98, plus 0x14. */
    result.grid_coord = position - EVENT_D98 + 0x14;
    return result;
}

/* Returns r1 = text script index and r2 = grid coordinate. r0 is clobbered,
 * and r5/r6/r4/r7 are left as the original leaves them. */
Next GetGroundmanMinigameProgGridCoordsAndTextScriptIndex(void) {
    groundman_grid_lookup_result lookup = groundman_prog_grid_lookup(R0);
    R1 = lookup.text_script_index;
    R2 = lookup.grid_coord;
    RETURN_TO_CALLER();
}

/* ── sub_8143BB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_sub_8143BB0(void) {
    return find_groundman_minigame_map_index();
}

typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlag_result_sub_8143BB0;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_sub_8143BB0 call_TestEventFlag_sub_8143BB0(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_sub_8143BB0){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Groundman minigame map flags: GetGroundmanMinigameMapIndex selects a row list
 * (u16 entries, ended by 0xFFFF) and a base event flag. Row i uses flag base + i.
 * Zero entries are empty slots and never match. */
#define GROUNDMAN_ROW_END 0xFFFF

/* Returns 1 if the first row matching key has its event flag clear, else 0. */
u32 groundman_minigame_flag_clear(u32 key) {
    u32 offset = call_GetGroundmanMinigameMapIndex_sub_8143BB0() << 2;
    u32 row = off_814380C[offset / sizeof(*off_814380C)];
    u32 flag = groundmanMinigameMapActiveFlags_8143bf0[offset / sizeof(*groundmanMinigameMapActiveFlags_8143bf0)];

    for (; LD16(row) != GROUNDMAN_ROW_END; row += 2, flag += 1) {
        u32 entry = LD16(row);
        if (entry == 0 || entry != key)
            continue;
        if (!call_TestEventFlag_sub_8143BB0(flag).z)   /* Z clear: flag already set */
            return 0;
        return 1;
    }
    return 0;
}

/* sub_8143BB0(r0 = key) -> r0 = 1 if the flag is clear, else 0.
 * r3 is left by the TestEventFlag call. r5 and r7 are restored by the original's
 * pop, so this adapter does not write them. */
Next sub_8143BB0(void) {
    R0 = groundman_minigame_flag_clear(R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_getCountdownStart_8143BFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_groundmanMinigame_getCountdownStart_8143BFC(void) {
    return find_groundman_minigame_map_index();
}

/* Countdown start value for the current GroundMan minigame map
 * (ROM table byte_8143C10, one word per map). */
u32 groundman_countdown_start(void) {
    u32 map_index = call_GetGroundmanMinigameMapIndex_groundmanMinigame_getCountdownStart_8143BFC();
    /* Countdown start table in ROM, one word per minigame map */
    return byte_8143C10[map_index];
}

/* groundmanMinigame_getCountdownStart_8143BFC() -> r0 */
Next groundmanMinigame_getCountdownStart_8143BFC(void) {
    R0 = groundman_countdown_start();
    RETURN_TO_CALLER();
}

/* ── get_groundmanMinigameMapId ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_get_groundmanMinigameMapId(void) {
    return find_groundman_minigame_map_index();
}

/* Result of the GroundMan minigame map lookup. */

/* Look up the map ID for the current GroundMan minigame stage in a table of u16 IDs. */
GroundmanMapLookup lookup_groundman_minigame_map(void) {
    GroundmanMapLookup lookup;

    lookup.index = call_GetGroundmanMinigameMapIndex_get_groundmanMinigameMapId();
    lookup.map_table = dword_8143C2C;
    lookup.map_id = lookup.map_table[lookup.index];
    return lookup;
}

/* get_groundmanMinigameMapId() -> r0 = map ID, r1 = map ID table */
Next get_groundmanMinigameMapId(void) {
    GroundmanMapLookup lookup = lookup_groundman_minigame_map();
    R0 = lookup.map_id;
    R1 = (u32)(uintptr_t)lookup.map_table;
    /* N, Z, C as from `lsl index, #1`. This also clears V, whereas the original keeps the
     * callee's V; the two agree as long as GetGroundmanMinigameMapIndex returns with V clear. */
    SET_FLAGS_ADD(lookup.index, lookup.index);
    RETURN_TO_CALLER();
}

/* ── ow_resetGroundmanMinigameProgress ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_effect_struct(void);
/* generated wrapper: e_resetEffectStruct calls its typed function reset_effect_struct directly (C values, no guest registers) */
static inline void call_e_resetEffectStruct(void) {
    reset_effect_struct();
}

EntryFlagPair groundman_entry_flag_pair(u32 add_value);
/* generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E calls its typed function groundman_entry_flag_pair directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getEntryFlagPair_8143B5E_ow_resetGroundmanMinigameProgress(u32 add_value) {
    return groundman_entry_flag_pair(add_value).first;
}

typedef struct { u32 unusedA, unusedB; } call_ClearEventFlagRange_result_ow_resetGroundmanMinigameProgress;
/* register form: generated wrapper: ClearEventFlagRange has no typed C interface yet */
static inline call_ClearEventFlagRange_result_ow_resetGroundmanMinigameProgress call_ClearEventFlagRange_ow_resetGroundmanMinigameProgress(u32 firstFlag, u32 flagCount) {
    R0 = firstFlag;
    R2 = flagCount;
    GUEST_CALL(ClearEventFlagRange);
    return (call_ClearEventFlagRange_result_ow_resetGroundmanMinigameProgress){ R4, R5 };
}

typedef struct { u32 unusedA, unusedB, unusedC, unusedD, unusedE; } call_ClearEventFlagRangeFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagRangeFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagRangeFromImmediate_result call_ClearEventFlagRangeFromImmediate(u32 flagGroup, u32 firstFlag, u32 flagCount) {
    R0 = flagGroup;
    R1 = firstFlag;
    R2 = flagCount;
    GUEST_CALL(ClearEventFlagRangeFromImmediate);
    return (call_ClearEventFlagRangeFromImmediate_result){ R1, R2, R3, R4, R5 };
}

u32 groundman_countdown_start(void);
/* generated wrapper: groundmanMinigame_getCountdownStart_8143BFC calls its typed function groundman_countdown_start directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getCountdownStart_8143BFC(void) {
    return groundman_countdown_start();
}

void set_struct2001010_enable(u32 enable);
/* generated wrapper: e_setFieldC calls its typed function set_struct2001010_enable directly (C values, no guest registers) */
static inline void call_e_setFieldC(u32 fieldValue) {
    set_struct2001010_enable(fieldValue);
}

/* Groundman minigame progress: entry-pair flags, plus two blocks of ten entries in flag group 0xD. */
#define GROUNDMAN_FLAG_GROUP        0xD
#define GROUNDMAN_ENTRY_RANGE_BITS  0x30
#define GROUNDMAN_FLAG_BLOCK_A      0x98
#define GROUNDMAN_FLAG_BLOCK_B      0xA2
#define GROUNDMAN_BLOCK_ENTRIES     0xA

/* Clears the minigame's event flags and resets the field state from the countdown start. */
void reset_groundman_minigame_progress(void) {
    /* reset the active effect state */
    call_e_resetEffectStruct();

    /* clear the entry flag range for the current minigame map */
    u32 entryFlag = call_groundmanMinigame_getEntryFlagPair_8143B5E_ow_resetGroundmanMinigameProgress(0);
    call_ClearEventFlagRange_ow_resetGroundmanMinigameProgress(entryFlag, GROUNDMAN_ENTRY_RANGE_BITS);

    /* clear the two blocks of minigame entry flags */
    call_ClearEventFlagRangeFromImmediate(GROUNDMAN_FLAG_GROUP, GROUNDMAN_FLAG_BLOCK_A, GROUNDMAN_BLOCK_ENTRIES);
    call_ClearEventFlagRangeFromImmediate(GROUNDMAN_FLAG_GROUP, GROUNDMAN_FLAG_BLOCK_B, GROUNDMAN_BLOCK_ENTRIES);

    /* reset the field state to the countdown start of the current minigame map */
    u32 countdownStart = call_groundmanMinigame_getCountdownStart_8143BFC();
    call_e_setFieldC(countdownStart);
}

Next ow_resetGroundmanMinigameProgress(void) {
    reset_groundman_minigame_progress();
    RETURN_TO_CALLER();
}

/* ── ow_switchGroundmanNpcList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 map_index, kept_d, kept_a, kept_b, kept_c; } call_GetGroundmanMinigameMapIndex_result_ow_switchGroundmanNpcList;
/* register form: generated wrapper: GetGroundmanMinigameMapIndex has no typed C interface yet */
static inline call_GetGroundmanMinigameMapIndex_result_ow_switchGroundmanNpcList call_GetGroundmanMinigameMapIndex_ow_switchGroundmanNpcList(void) {
    GUEST_CALL(GetGroundmanMinigameMapIndex);
    return (call_GetGroundmanMinigameMapIndex_result_ow_switchGroundmanNpcList){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 out_c, out_d, out_e, out_f, out_g, out_h, out_i, out_j, out_k, out_l; } call_npc_freeAllObjectsThenSpawnObjectsFromList_result;
/* register form: generated wrapper: npc_freeAllObjectsThenSpawnObjectsFromList has no typed C interface yet */
static inline call_npc_freeAllObjectsThenSpawnObjectsFromList_result call_npc_freeAllObjectsThenSpawnObjectsFromList(u32 r0, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(npc_freeAllObjectsThenSpawnObjectsFromList);
    return (call_npc_freeAllObjectsThenSpawnObjectsFromList_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_ow_switchGroundmanNpcList(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* Event flag 1721 is passed to SetEventFlagFromImmediate as two bytes (high, low). */
enum {
    GROUNDMAN_NPC_EVENT_FLAG_HIGH = 0x17,
    GROUNDMAN_NPC_EVENT_FLAG_LOW = 0x21
};

/* Spawn the NPC list for the current groundman minigame map, then set the event flag.
 * The values kept by GetGroundmanMinigameMapIndex are handed on to the spawn function. */
void switch_groundman_npc_list(void) {
    call_GetGroundmanMinigameMapIndex_result_ow_switchGroundmanNpcList map = call_GetGroundmanMinigameMapIndex_ow_switchGroundmanNpcList();
    /* Table of NPC list pointers, one per groundman minigame map */
    u32 npc_spawn_list = off_8143C80[map.map_index];
    call_npc_freeAllObjectsThenSpawnObjectsFromList(npc_spawn_list, map.kept_a, map.kept_b, map.kept_c);
    call_SetEventFlagFromImmediate_ow_switchGroundmanNpcList(GROUNDMAN_NPC_EVENT_FLAG_HIGH, GROUNDMAN_NPC_EVENT_FLAG_LOW);
}

/* ow_switchGroundmanNpcList: 08143C62, no arguments; outputs come from the callees. */
Next ow_switchGroundmanNpcList(void) {
    switch_groundman_npc_list();
    RETURN_TO_CALLER();
}

/* ── saveGroundmanMinigameData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00_saveGroundmanMinigameData(void) {
    set_event_flag_e17_b0_f7();
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_saveGroundmanMinigameData(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_saveGroundmanMinigameData(void) {
    return find_groundman_minigame_map_index();
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_saveGroundmanMinigameData(u32 flag) {
    story_flag_set(flag);
}

/* saveGroundmanMinigameData (0x08143C88): sets the Groundman minigame's event flags,
 * then copies this map's save records into the save buffer. Each 8-byte record holds
 * a slot byte (0 ends the list) and a 32-bit value. The value is stored at
 * A_unk_2011EA0[slot] and event flag (0x16F1 + slot - 1) is set.
 *
 * Returns r2. The original only changes r2 inside the loop (it sets it to 4, the
 * word size used for the slot offset), so an empty list leaves r2 as it was on entry. */

#define GROUNDMAN_RECORD_SIZE    8
#define GROUNDMAN_SLOT_WORD_SIZE 4
#define GROUNDMAN_SAVE_FLAG_BASE 0x16F1

static u32 save_groundman_minigame_data(u32 r2_on_entry) {
    u32 r2 = r2_on_entry;

    call_reqBBS_setFlag_e17b0f7_8140A00_saveGroundmanMinigameData();
    call_SetEventFlagFromImmediate_saveGroundmanMinigameData(1, 0xBB);

    /* The map index selects this map's record list from the pointer table. */
    u32 map_index = call_GetGroundmanMinigameMapIndex_saveGroundmanMinigameData();
    u32 record = off_8143D0C[map_index];

    while (LD8(record) != 0) {
        u32 slot = LD8(record);

        /* The original leaves the word size in r2 after the loop body runs. */
        r2 = GROUNDMAN_SLOT_WORD_SIZE;

        unk_2011EA0[slot] = LD32(record + 4);
        call_SetEventFlag_saveGroundmanMinigameData(GROUNDMAN_SAVE_FLAG_BASE + slot - 1);

        record += GROUNDMAN_RECORD_SIZE;
    }

    return r2;
}

Next saveGroundmanMinigameData(void) {
    R2 = save_groundman_minigame_data(R2);
    RETURN_TO_CALLER();
}

/* ── clearGroundmanMinigameState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_reqBBS_clearFlag_8140A0C_result_clearGroundmanMinigameState;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result_clearGroundmanMinigameState call_reqBBS_clearFlag_8140A0C_clearGroundmanMinigameState(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result_clearGroundmanMinigameState){ R4, R5 };
}

typedef struct { u32 r1, r3; bool v; } call_ClearEventFlagFromImmediate_result_clearGroundmanMinigameState;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_clearGroundmanMinigameState call_ClearEventFlagFromImmediate_clearGroundmanMinigameState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_clearGroundmanMinigameState){ R1, R3, OVERFLOW_FLAG() };
}

u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_clearGroundmanMinigameState(void) {
    return find_groundman_minigame_map_index();
}

typedef struct { u32 r1, r3; } call_ClearEventFlag_result_clearGroundmanMinigameState;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_clearGroundmanMinigameState call_ClearEventFlag_clearGroundmanMinigameState(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_clearGroundmanMinigameState){ R1, R3 };
}

/* Groundman minigame: clear the event flags and per-slot state for the current map.
 * Map table: one word per map index, each pointing at a list of 8-byte entries.
 * An entry's first byte is a slot number (0 ends the list). For each slot the word
 * at unk_2011EA0 + slot*4 is zeroed and event flag GROUNDMAN_FLAG_BASE + slot - 1 is cleared.
 * r2 is returned as the original leaves it: 4 if any entry was processed, else unchanged. */
#define EVENT_1BB             0xBB
#define GROUNDMAN_FLAG_BASE   0x16F1
#define GROUNDMAN_ENTRY_SIZE  8

static u32 clear_groundman_minigame_state(u32 r2_in) {
    u32 r2_out = r2_in;
    u32 map_index;
    u32 entry;

    call_reqBBS_clearFlag_8140A0C_clearGroundmanMinigameState();
    call_ClearEventFlagFromImmediate_clearGroundmanMinigameState(1, EVENT_1BB);

    map_index = call_GetGroundmanMinigameMapIndex_clearGroundmanMinigameState();
    entry = off_8143D0C[map_index];

    while (LD8(entry) != 0) {
        u32 slot = LD8(entry);

        unk_2011EA0[slot] = 0;
        call_ClearEventFlag_clearGroundmanMinigameState(GROUNDMAN_FLAG_BASE + slot - 1);

        r2_out = 4;   /* the original sets r2 = 4 for its multiply each pass */
        entry += GROUNDMAN_ENTRY_SIZE;
    }
    return r2_out;
}

/* clearGroundmanMinigameState (0x08143CC8): returns 0 with Z set. */
Next clearGroundmanMinigameState(void) {
    R2 = clear_groundman_minigame_state(R2);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── countSetEventFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_struct2001010_field10(void);
/* generated wrapper: get_eStruct2001010Field10 calls its typed function read_struct2001010_field10 directly (C values, no guest registers) */
static inline u32 call_get_eStruct2001010Field10(void) {
    return read_struct2001010_field10();
}

EntryFlagPair groundman_entry_flag_pair(u32 add_value);
/* generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E calls its typed function groundman_entry_flag_pair directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getEntryFlagPair_8143B5E(u32 add_value) {
    return groundman_entry_flag_pair(add_value).first;
}

EventFlagByte story_flag_test(u32 flag);
typedef struct { u32 value; bool z; } call_TestEventFlag_result_countSetEventFlags;
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline call_TestEventFlag_result_countSetEventFlags call_TestEventFlag_countSetEventFlags(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (call_TestEventFlag_result_countSetEventFlags){ result.address, (result.value & result.mask) == 0 };
}

/* Counts how many of the entries in the groundman minigame table have their event flag set.
 * count: number of set flags (returned in R0).
 * second_count: the second entry count (returned in R1).
 * last_flag_value: value returned by the last TestEventFlag call, or the initial value
 *   if the loop never ran (returned in R3).
 * passthrough_a / passthrough_b: returned unchanged, since the original restores them
 *   to their entry values (R5 and R7). */
typedef struct {
    u32 count;
    u32 second_count;
    u32 last_flag_value;
    ObjectHeader *passthrough_a;
    u32 passthrough_b;
} CountSetEventFlagsResult;

static CountSetEventFlagsResult count_set_event_flags_countSetEventFlags(u32 initial_value, ObjectHeader *passthrough_a, u32 passthrough_b) {
    CountSetEventFlagsResult res;
    u32 total_entries = call_get_eStruct2001010Field10();
    u32 set_count = 0;
    u32 last_flag_value = initial_value;

    /* Signed comparison, as the original's blt does. */
    for (s32 index = 0; index < (s32)total_entries; index++) {
        u32 flag_id = call_groundmanMinigame_getEntryFlagPair_8143B5E(index);
        call_TestEventFlag_result_countSetEventFlags test = call_TestEventFlag_countSetEventFlags(flag_id);
        if (!test.z)            /* Z clear means the flag is set */
            set_count++;
        last_flag_value = test.value;
    }

    res.count = set_count;
    res.second_count = call_get_eStruct2001010Field10();
    res.last_flag_value = last_flag_value;
    res.passthrough_a = passthrough_a;
    res.passthrough_b = passthrough_b;
    return res;
}

/* countSetEventFlags (0x08143D4C): lr = return address.
 * Returns R0 = count, R1 = second entry count, R3/R5/R7 as described above. */
Next countSetEventFlags(void) {
    CountSetEventFlagsResult res = count_set_event_flags_countSetEventFlags(R3, G(ObjectHeader, R5), R7);
    R0 = res.count;
    R1 = res.second_count;
    R3 = res.last_flag_value;
    R5 = (u32)(uintptr_t)res.passthrough_a;
    R7 = res.passthrough_b;
    RETURN_TO_CALLER();
}

/* ── groundmanMinigamePosToGridIndex ── */
/* Grid constants for the Groundman minigame. */
enum {
    GRID_CELL_CENTER = 0x80,   /* half a 32-unit cell, added to both axes */
    GRID_ROW_STRIDE = 0x100,   /* flat index step from one row to the next */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GroundmanGridOffsets get_groundman_grid_offsets(void);
typedef struct { u32 offset_x; u32 offset_y; } call_GetGroundmanMinigameGridOffsetsForMap_result;
/* generated wrapper: GetGroundmanMinigameGridOffsetsForMap calls its typed function get_groundman_grid_offsets directly (C values, no guest registers) */
static inline call_GetGroundmanMinigameGridOffsetsForMap_result call_GetGroundmanMinigameGridOffsetsForMap(void) {
    GroundmanGridOffsets result = get_groundman_grid_offsets();
    return (call_GetGroundmanMinigameGridOffsetsForMap_result){ result.first, result.second };
}

/* Converts a minigame position (x, y in 16.16 fixed point) to a grid index.
 * The map's grid origin offsets each axis, then the value is scaled to 32-unit
 * grid cells and centred by GRID_CELL_CENTER. The result packs as column + row * GRID_ROW_STRIDE. */
u32 groundman_minigame_pos_to_grid_index(u32 pos_x, u32 pos_y) {
    call_GetGroundmanMinigameGridOffsetsForMap_result origin =
        call_GetGroundmanMinigameGridOffsetsForMap();

    s32 col = ((s32)origin.offset_x + ((s32)pos_x >> 16)) >> 5;
    s32 row = ((s32)origin.offset_y + ((s32)pos_y >> 16)) >> 5;

    col += GRID_CELL_CENTER;
    row += GRID_CELL_CENTER;

    return col + row * GRID_ROW_STRIDE;
}

/* groundmanMinigamePosToGridIndex(r0 = pos x, r1 = pos y) -> r0 */
Next groundmanMinigamePosToGridIndex(void) {
    R0 = groundman_minigame_pos_to_grid_index(R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetGroundmanMinigameGridOffsetsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex(void) {
    return find_groundman_minigame_map_index();
}

/* Signed grid offsets applied for the current GroundMan minigame map. */

/* Look up the current map's pair of signed bytes in the per-map offset table. */
GroundmanGridOffsets get_groundman_grid_offsets(void) {
    u32 map_index = call_GetGroundmanMinigameMapIndex();
    const Rec_GroundmanMinigameMapBasedGridOffsets *entry = &GroundmanMinigameMapBasedGridOffsets[map_index];
    GroundmanGridOffsets offsets;

    offsets.first = entry->unk_00;
    offsets.second = entry->unk_01;
    return offsets;
}

/* GetGroundmanMinigameGridOffsetsForMap() -> r0 = first offset, r1 = second offset */
Next GetGroundmanMinigameGridOffsetsForMap(void) {
    GroundmanGridOffsets offsets = get_groundman_grid_offsets();
    R0 = offsets.first;
    R1 = offsets.second;
    RETURN_TO_CALLER();
}

/* ── ConvertGroundmanMinigameGridCoordsToMapCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GroundmanGridOffsets get_groundman_grid_offsets(void);
typedef struct { u32 offset_x; u32 offset_y; } call_GetGroundmanMinigameGridOffsetsForMap_result_ConvertGroundmanMinigameGridCoordsToMapCoords;
/* generated wrapper: GetGroundmanMinigameGridOffsetsForMap calls its typed function get_groundman_grid_offsets directly (C values, no guest registers) */
static inline call_GetGroundmanMinigameGridOffsetsForMap_result_ConvertGroundmanMinigameGridCoordsToMapCoords call_GetGroundmanMinigameGridOffsetsForMap_ConvertGroundmanMinigameGridCoordsToMapCoords(void) {
    GroundmanGridOffsets result = get_groundman_grid_offsets();
    return (call_GetGroundmanMinigameGridOffsetsForMap_result_ConvertGroundmanMinigameGridCoordsToMapCoords){ result.first, result.second };
}

/* A packed grid cell holds the column in the low byte and the row in the high byte. */
#define GROUNDMAN_CELL_STRIDE 256   /* packed cell: column + row * stride */
#define GROUNDMAN_CELL_CENTRE 0x80  /* grid cell index of the grid centre */
#define MAP_COORD_BIAS 0x10         /* added to each axis after the grid offset is removed */

/* Converts a packed groundman minigame grid cell to map coordinates.
 * The cell arrives as one word: BIOS Div by 256 gives the column (remainder)
 * and the row (quotient). Each is centred on the grid middle, scaled by 32,
 * shifted by this map's grid offset, biased, and placed in the upper halfword. */
typedef struct {
    u32 x;
    u32 y;
} MapCoords;

static MapCoords convert_groundman_grid_to_map(u32 packed_cell) {
    s32 cell_column = (s32)packed_cell % GROUNDMAN_CELL_STRIDE;
    s32 cell_row = (s32)packed_cell / GROUNDMAN_CELL_STRIDE;

    /* Centre on the grid middle and scale by 32. */
    u32 scaled_x = (cell_column - GROUNDMAN_CELL_CENTRE) << 5;
    u32 scaled_y = (cell_row - GROUNDMAN_CELL_CENTRE) << 5;

    /* Subtract this map's grid offset, add the bias, and place in the upper halfword. */
    call_GetGroundmanMinigameGridOffsetsForMap_result_ConvertGroundmanMinigameGridCoordsToMapCoords grid_offsets = call_GetGroundmanMinigameGridOffsetsForMap_ConvertGroundmanMinigameGridCoordsToMapCoords();
    MapCoords out;
    out.x = ((scaled_x - grid_offsets.offset_x) + MAP_COORD_BIAS) << 16;
    out.y = ((scaled_y - grid_offsets.offset_y) + MAP_COORD_BIAS) << 16;
    return out;
}

/* ConvertGroundmanMinigameGridCoordsToMapCoords(packed cell) -> map x, map y; third output is 0 */
Next ConvertGroundmanMinigameGridCoordsToMapCoords(void) {
    MapCoords coords = convert_groundman_grid_to_map(R0);
    R0 = coords.x;
    R1 = coords.y;
    R2 = 0;
    RETURN_TO_CALLER();
}

/* ── ow_groundmanMinigameGetFacingGridCell_8143DEA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 playerTile, scratchA, scratchB, scratchC; } call_groundmanMinigameGetPlayerGridIndex_result_sub_8143DEA;
/* register form: generated wrapper: groundmanMinigameGetPlayerGridIndex has no typed C interface yet */
static inline call_groundmanMinigameGetPlayerGridIndex_result_sub_8143DEA call_groundmanMinigameGetPlayerGridIndex_sub_8143DEA(void) {
    GUEST_CALL(groundmanMinigameGetPlayerGridIndex);
    return (call_groundmanMinigameGetPlayerGridIndex_result_sub_8143DEA){ R0, R2, R5, R7 };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_sub_8143DEA(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

typedef struct { u32 tileIndex, scratchA, scratchB, scratchC, scratchD, scratchE; } call_grid_stepPackedTileCoordsInDirection_result;
/* register form: generated wrapper: grid_stepPackedTileCoordsInDirection has no typed C interface yet */
static inline call_grid_stepPackedTileCoordsInDirection_result call_grid_stepPackedTileCoordsInDirection(u32 tileIndex, u32 direction, u32 steps) {
    R0 = tileIndex;
    R1 = direction;
    R2 = steps;
    GUEST_CALL(grid_stepPackedTileCoordsInDirection);
    return (call_grid_stepPackedTileCoordsInDirection_result){ R0, R2, R4, R5, R6, R7 };
}

typedef struct { u32 objX, objY, objZ, scratchA; } call_ReadOWPlayerObjectCoords_result_sub_8143DEA;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_8143DEA call_ReadOWPlayerObjectCoords_sub_8143DEA(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_8143DEA){ R0, R1, R2, R3 };
}

typedef struct { u32 mapX, mapY, scratchA, scratchB, scratchC, scratchD; } call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8143DEA;
/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8143DEA call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8143DEA(u32 tileIndex) {
    R0 = tileIndex;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8143DEA){ R0, R1, R4, R5, R6, R7 };
}

typedef struct { u32 distance, scratchA, scratchB; } call_calc_hypotFixed12_result_sub_8143DEA;
/* register form: generated wrapper: calc_hypotFixed12 has no typed C interface yet */
static inline call_calc_hypotFixed12_result_sub_8143DEA call_calc_hypotFixed12_sub_8143DEA(u32 deltaX, u32 deltaY) {
    R0 = deltaX;
    R1 = deltaY;
    GUEST_CALL(calc_hypotFixed12);
    return (call_calc_hypotFixed12_result_sub_8143DEA){ R0, R2, R3 };
}

/* ow_groundmanMinigameGetFacingGridCell_8143DEA: pick the tile next to the player's grid cell that lies closest to the
 * player object. Returns the chosen packed tile index.
 *
 *   inputs:  the toolkit (implicit)
 *   outputs: the chosen tile
 *
 * Facing values are 3-bit. Odd values are the four cardinal directions, which step
 * straight ahead. Even values are diagonals, which compare the two neighbouring
 * directions and keep the one nearer the object. */

#define DIR_MASK          7u
#define DIR_CARDINAL_BIT  1u

/* Distance from the object at (objX, objY) to the map position of 'tile'. */
static u32 tile_distance_from_object(u32 tile, u32 objX, u32 objY) {
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result_sub_8143DEA map =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords_sub_8143DEA(tile);
    return call_calc_hypotFixed12_sub_8143DEA(map.mapX - objX, map.mapY - objY).distance;
}

/* Choose the tile the player should move toward. */
u32 pick_tile_toward_object(void) {
    u32 playerTile = call_groundmanMinigameGetPlayerGridIndex_sub_8143DEA().playerTile;
    u32 facing = call_GetOWPlayerFacingDirection_sub_8143DEA();

    /* Cardinal facing: the target is the tile straight ahead. */
    if (facing & DIR_CARDINAL_BIT)
        return call_grid_stepPackedTileCoordsInDirection(playerTile, facing, 1).tileIndex;

    /* Diagonal facing: candidates are the tiles one direction to either side. */
    u32 leftDir = (facing - 1) & DIR_MASK;
    u32 rightDir = (facing + 1) & DIR_MASK;
    u32 leftTile = call_grid_stepPackedTileCoordsInDirection(playerTile, leftDir, 1).tileIndex;
    u32 rightTile = call_grid_stepPackedTileCoordsInDirection(playerTile, rightDir, 1).tileIndex;

    /* Keep the candidate closer to the object; ties go to the right-hand tile. */
    call_ReadOWPlayerObjectCoords_result_sub_8143DEA obj = call_ReadOWPlayerObjectCoords_sub_8143DEA();
    u32 leftDist = tile_distance_from_object(leftTile, obj.objX, obj.objY);
    u32 rightDist = tile_distance_from_object(rightTile, obj.objX, obj.objY);

    if ((s32)rightDist <= (s32)leftDist)
        return rightTile;
    return leftTile;
}

Next ow_groundmanMinigameGetFacingGridCell_8143DEA(void) {
    R0 = pick_tile_toward_object();
    RETURN_TO_CALLER();
}

/* ── grid_stepPackedTileCoordsInDirection ── */
/* Packed tile coordinates: column in the low byte, row from bit 8 up.
 * Direction table at A_byte_8143E94: signed (dx, dy) byte pairs, two per direction. */

/* Result of stepping packed coordinates. dx_scaled is the x offset that the original
 * leaves in r2 (dx * distance). */
typedef struct {
    u32 packed;
    u32 dx_scaled;
} PackedStep;

/* Move packed tile coordinates by distance steps in a direction.
 * Adds the scaled offsets to the column and row without clamping, as the original does. */
static PackedStep step_packed_coords(u32 packed, u32 direction, u32 distance) {
    const Rec_byte_8143E94 *entry = &byte_8143E94[direction];
    s32 dx = entry->unk_00;
    s32 dy = entry->unk_01;

    u32 column = packed & 0xFF;
    u32 row = packed >> 8;

    PackedStep step;
    step.dx_scaled = dx * distance;
    column = column + step.dx_scaled;
    row = row + dy * distance;
    step.packed = column | (row << 8);
    return step;
}

/* grid_stepPackedTileCoordsInDirection(r0 = packed coords, r1 = direction, r2 = distance)
 * -> r0 = stepped packed coords, r2 = dx * distance. r4-r7 are preserved. */
Next grid_stepPackedTileCoordsInDirection(void) {
    PackedStep step = step_packed_coords(R0, R1, R2);
    R0 = step.packed;
    R2 = step.dx_scaled;
    RETURN_TO_CALLER();
}

/* ── groundmanMinigameGetPlayerGridIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 pos_x, pos_y, pos_z, object_ptr; } call_ReadOWPlayerObjectCoords_result_groundmanMinigameGetPlayerGridIndex;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_groundmanMinigameGetPlayerGridIndex call_ReadOWPlayerObjectCoords_groundmanMinigameGetPlayerGridIndex(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_groundmanMinigameGetPlayerGridIndex){ R0, R1, R2, R3 };
}

u32 groundman_minigame_pos_to_grid_index(u32 pos_x, u32 pos_y);
/* generated wrapper: groundmanMinigamePosToGridIndex calls its typed function groundman_minigame_pos_to_grid_index directly (C values, no guest registers) */
static inline u32 call_groundmanMinigamePosToGridIndex(u32 pos_x, u32 pos_y) {
    return groundman_minigame_pos_to_grid_index(pos_x, pos_y);
}

/* Grid cell of the GroundMan minigame that the overworld player is standing on. */
u32 groundman_player_grid_index(void) {
    call_ReadOWPlayerObjectCoords_result_groundmanMinigameGetPlayerGridIndex coords = call_ReadOWPlayerObjectCoords_groundmanMinigameGetPlayerGridIndex();

    /* the player's X and Y on the ground plane */
    return call_groundmanMinigamePosToGridIndex(coords.pos_x, coords.pos_y);
}

/* groundmanMinigameGetPlayerGridIndex() -> r0 = grid index
 * r2 is left as the callees leave it; r5 and r7 are untouched. */
Next groundmanMinigameGetPlayerGridIndex(void) {
    R0 = groundman_player_grid_index();
    RETURN_TO_CALLER();
}

/* ── groundmanMinigameGridDirBetween ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 map_x, map_y, aux_a, aux_b, aux_c, aux_d, aux_e; } call_ConvertGroundmanMinigameGridCoordsToMapCoords_result;
/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result call_ConvertGroundmanMinigameGridCoordsToMapCoords(u32 r0) {
    R0 = r0;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result){ R0, R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 angle, aux; } call_calcAngle_800117C_result_groundmanMinigameGridDirBetween;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result_groundmanMinigameGridDirBetween call_calcAngle_800117C_groundmanMinigameGridDirBetween(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result_groundmanMinigameGridDirBetween){ R0, R2 };
}

/* Angle arithmetic: the angle is a byte over a full turn, so one sixteenth
 * of a turn is 16 units. The bias rounds to the nearest sixteenth. */
enum {
    ANGLE_ROUNDING_BIAS = 0x10,
    SIXTEENTH_TURN_MASK = 0xF,
    DIRECTION_MASK = 7,
};

/* groundmanMinigameGridDirBetween: 08143EB0-08143EDC THUMB
 * Direction index (0..7) from one groundman minigame grid cell to another.
 * Both cells are converted to map coordinates, the offset between them is
 * turned into an angle, and the angle is quantized to one of eight directions. */
static u32 groundman_grid_dir_between(u32 from_cell, u32 to_cell) {
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result from =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords(from_cell);
    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result to =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords(to_cell);

    /* Offset from the first cell to the second, in map units (y axis is flipped). */
    u32 dx = to.map_x - from.map_x;
    u32 dy = from.map_y - to.map_y;
    u32 angle = call_calcAngle_800117C_groundmanMinigameGridDirBetween(dx, dy).angle;

    /* Round the angle to the nearest 16th of a turn, then pick one of 8 sectors. */
    u32 sector = ((angle + ANGLE_ROUNDING_BIAS) >> 4) & SIXTEENTH_TURN_MASK;
    sector = (sector >> 1) - 1;
    return sector & DIRECTION_MASK;
}

/* Thin adapter: r0 = from cell, r1 = to cell -> r0 = direction. */
Next groundmanMinigameGridDirBetween(void) {
    R0 = groundman_grid_dir_between(R0, R1);
    RETURN_TO_CALLER();
}

/* ── groundmanMinigameFindActiveEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_groundmanMinigameFindActiveEntry(void) {
    return find_groundman_minigame_map_index();
}

EntryFlagPair groundman_entry_flag_pair(u32 add_value);
/* generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E calls its typed function groundman_entry_flag_pair directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getEntryFlagPair_8143B5E_groundmanMinigameFindActiveEntry(u32 add_value) {
    return groundman_entry_flag_pair(add_value).first;
}

typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlag_result_groundmanMinigameFindActiveEntry;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_groundmanMinigameFindActiveEntry call_TestEventFlag_groundmanMinigameFindActiveEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_groundmanMinigameFindActiveEntry){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* groundmanMinigameFindActiveEntry (08143EDC): search the current map's entry list for
 * an entry whose target matches `target` and whose event flag is not yet set.
 * Returns r0 = 1 and r1 = list index on a match, else r0 = 0 and r1 = 0xFF. */

#define GROUNDMAN_ENTRY_LIST_END 0xFF

typedef struct {
    u32 r0;
    u32 r1;
} FindActiveEntryResult;

static FindActiveEntryResult find_active_entry(u32 target) {
    /* The map index selects a pointer in the table at A_off_8143804. */
    u32 map_index = call_GetGroundmanMinigameMapIndex_groundmanMinigameFindActiveEntry();
    u32 entry = off_8143804[map_index];

    u32 index = 0;
    while (LD8(entry) != GROUNDMAN_ENTRY_LIST_END) {
        /* Each entry's event flag comes from the pair lookup for this index. */
        u32 flag = call_groundmanMinigame_getEntryFlagPair_8143B5E_groundmanMinigameFindActiveEntry(index);

        /* TestEventFlag: Z set means the flag is clear (not yet active). */
        bool flag_clear = call_TestEventFlag_groundmanMinigameFindActiveEntry(flag).z;

        if (flag_clear && LD16(entry + 2) == target) {
            FindActiveEntryResult found = { 1, index };
            return found;
        }

        index++;
        entry += 4;
    }

    FindActiveEntryResult not_found = { 0, 0xFF };
    return not_found;
}

/* groundmanMinigameFindActiveEntry: r0 = target -> r0 = found flag, r1 = index or 0xFF */
Next groundmanMinigameFindActiveEntry(void) {
    FindActiveEntryResult result = find_active_entry(R0);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8143F1C ── */
/* Empty stub: does nothing in game terms. */
void sub_8143F1C_stub(void) {
}

/* sub_8143F1C() */
Next sub_8143F1C(void) {
    sub_8143F1C_stub();
    RETURN_TO_CALLER();
}

/* ── e_resetEffectStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MinigameEffectResult init_minigame_effect(u32 effect_arg);
/* generated wrapper: initMinigameEffect_8003a64 calls its typed function init_minigame_effect directly (C values, no guest registers) */
static inline void call_initMinigameEffect_8003a64(u32 effect_arg) {
    init_minigame_effect(effect_arg);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_e_resetEffectStruct(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    EFFECT_RESET_EFFECT_ID = 5,       /* minigame effect started by the reset */
    EFFECT_STRUCT_WORK_OFFSET = 8,    /* start of the work area in eStruct2001010 */
    EFFECT_STRUCT_WORK_SIZE = 0x40
};

/* Reset the effect struct: set up minigame effect 5, then clear the struct's work area. */
void reset_effect_struct(void) {
    call_initMinigameEffect_8003a64(EFFECT_RESET_EFFECT_ID);
    call_ZeroFillByWord_e_resetEffectStruct(A_eStruct2001010 + EFFECT_STRUCT_WORK_OFFSET, EFFECT_STRUCT_WORK_SIZE);
}

/* e_resetEffectStruct() */
Next e_resetEffectStruct(void) {
    /* initMinigameEffect overwrites r4, r6 and r7, which this function's callers expect to keep */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    reset_effect_struct();
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_setCutsceneActive ── */
/* Shared body at 08143F3E: stores the cutscene-active byte at eStruct2001010 + 9
 * (byte_2001019). Returns 0, as the original leaves r0 = 0 on exit. */
static u32 write_cutscene_active(u8 active) {
    eStruct2001010.Unk_09 = active;
    return 0;
}

/* Head of e_setCutsceneActive (08143F38): marks the cutscene active (r0 = 1), then runs the shared body. */
u32 set_cutscene_active_head(void) {
    return write_cutscene_active(1);
}

/* call_8143F3C: the entry at 08143F3C does `mov r0, #0` before the shared body,
 * so the stored value is always 0 whatever the caller left in r0. */
static u32 call_cutscene_active_clear(void) {
    return write_cutscene_active(0);
}

/* e_setCutsceneActive: outputs r0 = 0 and nz from that result (Z set, N clear). */
Next e_setCutsceneActive(void) {
    R0 = set_cutscene_active_head();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* call_8143F3C: enters at the shared body; r0 is overwritten with 0 first. */
Next call_8143F3C(void) {
    R0 = call_cutscene_active_clear();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8143F48 ── */
/* Store the low byte of value into the 8-bit game variable byte_2001018
 * (eStruct2001010 + 0x8). */
static void set_byte_2001018(u8 value) {
    byte_2001018 = value;
}

/* sub_8143F48(r0 = value): store r0 (low byte) to byte_2001018. Registers are preserved. */
Next sub_8143F48(void) {
    set_byte_2001018((u8)R0);
    RETURN_TO_CALLER();
}

/* ── ow_groundmanStoreStateWord_8143F58 ── */
/* Store the groundman minigame state word in the shared eStruct2001010 block. */
void store_groundman_state_word(u32 state_word) {
    eStruct2001010.Unk_10 = state_word;
}

/* ow_groundmanStoreStateWord_8143F58(value); the caller's saved registers are left unchanged. */
Next ow_groundmanStoreStateWord_8143F58(void) {
    store_groundman_state_word(R0);
    RETURN_TO_CALLER();
}

/* ── get_eStruct2001010Field10 ── */
/* Return the word at offset 0x10 of eStruct2001010. */
u32 read_struct2001010_field10(void) {
    return dword_2001020;
}

/* get_eStruct2001010Field10() -> r0 (r6 passes through unchanged) */
Next get_eStruct2001010Field10(void) {
    R0 = read_struct2001010_field10();
    RETURN_TO_CALLER();
}

/* ── e_setFieldC ── */
/* Set the 0/1 enable word at offset 0xC of the global struct at 0x2001010. */
void set_struct2001010_enable(u32 enable) {
    dword_200101C.unk_00 = enable; /* no struct member known for offset 0xC of eStruct2001010 */
}

/* e_setFieldC(r0 = enable value)
 * r4 and r5 are left as the caller had them, so there is nothing to write back. */
Next e_setFieldC(void) {
    set_struct2001010_enable(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8143F72 ── */
/* The word at eStruct2001010 + 0xC (dword_200101C): the minigame flag word. it needs a member added to
 * the header by tools/ptr_pass.py. */
u32 get_minigame_flag_word(void) {
    return dword_200101C.unk_00; /* Minigame state flag word */
}

/* sub_8143F72() -> the flag word, Z set when it is zero.
 * r4 and r5 are left as the caller had them. */
Next sub_8143F72(void) {
    R0 = get_minigame_flag_word();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_decrementCountdown ── */
/* Tick down the countdown at eStruct2001010+0xC by one, stopping at zero.
 * It only runs while the blocking byte of the owner structure is zero.
 * The owner is assumed to be a battle object: the offset name is a guess,
 * since this part does not show the owner's struct type. */
void decrement_countdown(BattleObject *owner) {
    Rec_dword_200101C *countdownAddr = &dword_200101C;
    s32 remaining;

    if (owner->CurAction != 0)
        return;

    /* Signed test: zero and negative values are left untouched. */
    remaining = countdownAddr->unk_00;
    if (remaining > 0)
        countdownAddr->unk_00 = remaining - 1;
}

/* e_decrementCountdown(r5 = owner structure) */
Next e_decrementCountdown(void) {
    decrement_countdown(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_getCountdownScaled40_8143F90 ── */
/* generated wrapper of the game function it calls (tools/abi/gen.py) */
typedef struct { u32 remaining; u32 flag_word; } call_sub_8143F72_result;
/* register form: generated wrapper: sub_8143F72 has no typed C interface yet */
static inline call_sub_8143F72_result call_sub_8143F72(void) {
    GUEST_CALL(sub_8143F72);
    return (call_sub_8143F72_result){ R0, R5 };
}

/* 40.0 in 16.16 fixed point */
#define COUNTDOWN_SCALE_FIXED (0x28 << 16)

/* Countdown start value of the current minigame map (7800 or 7500).
 * register form: the routine at groundmanMinigame_getCountdownStart_8143BFC has no typed C interface yet */
static u32 groundman_countdown_start_groundmanMinigame_getCountdownScaled40_8143F90(void) {
    GUEST_CALL(groundmanMinigame_getCountdownStart_8143BFC);
    return R0;
}

/* BIOS Div (svc 6): signed numerator / denominator, quotient in r0. */
/* Not static: other files call it directly. */
u32 bios_div(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Rescale the Groundman minigame countdown so that its starting value maps to
 * 40.0 (16.16 fixed point): (40 << 16) / start * remaining. */
static u32 groundman_countdown_scaled_40(void) {
    u32 remaining = call_sub_8143F72().remaining;
    u32 start = groundman_countdown_start_groundmanMinigame_getCountdownScaled40_8143F90();

    return bios_div(COUNTDOWN_SCALE_FIXED, start) * remaining;
}

/* Adapter: returns the scaled countdown in R0. R4 and R5 are restored
 * because the callees overwrite them and the original restores them. */
Next groundmanMinigame_getCountdownScaled40_8143F90(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R0 = groundman_countdown_scaled_40();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── e_resetStateFields ── */
/* Initial value of the state word at eStruct2001010 + 0x1C. */
#define STATE_FIELD_1C_INITIAL 0x2000

/* Reset three consecutive state words in eStruct2001010 (+0x14, +0x18, +0x1C). */
void reset_state_fields(void) {
    dword_2001024.unk_00 = 0;                       /* no struct member: state word +0x14 */
    dword_2001028 = 0;                       /* no struct member: state word +0x18 */
    dword_200102C = STATE_FIELD_1C_INITIAL;  /* no struct member: state word +0x1C */
}

/* e_resetStateFields() -> the saved registers are left unchanged */
Next e_resetStateFields(void) {
    reset_state_fields();
    RETURN_TO_CALLER();
}

/* ── e_bounceValue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r10; } call_PlaySoundEffect_result_e_bounceValue;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_e_bounceValue call_PlaySoundEffect_e_bounceValue(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_e_bounceValue){ R3, R5, R10 };
}

/* e_bounceValue: 08143FC4-08144010 THUMB, bn6f asm37_1.s:4630.
 * Advances a 16.16 fixed-point position by its velocity, clamps it to 0..100.0,
 * and reverses the velocity when it hits either edge. */
#define SFX_BOUNCE        0x1B8                              /* 0xB9 + 0xFF: played when the position rests at zero */
#define BOUNCE_TOP        0x640000                           /* 100.0 in 16.16 */
#define BOUNCE_POS_OFF    (A_dword_2001024 - A_eStruct2001010)
#define BOUNCE_VEL_OFF    (A_dword_2001028 - A_eStruct2001010)
#define BOUNCE_ACCEL_OFF  (A_dword_200102C - A_eStruct2001010)

typedef struct {
    u32 r1, r2, r3;      /* registers the original leaves behind */
    u32 flag_a, flag_b;  /* SET_FLAGS_ADD operands giving the original's C and V */
} BounceResult;

static BounceResult bounce_value(u32 entry_r2, u32 entry_r3) {
    Struct2001010 *base = &eStruct2001010;
    u32 out_r3 = entry_r3;
    u32 pos, vel, accel, next, new_pos, new_vel, reversed;
    BounceResult out;

    /* Play the bounce sound when the position is at rest at zero.
     * The sound call leaves its own r5 behind, and the struct is read from there. */
    if (LD32((u32)(uintptr_t)base + BOUNCE_POS_OFF) == 0) {
        call_PlaySoundEffect_result_e_bounceValue snd = call_PlaySoundEffect_e_bounceValue(SFX_BOUNCE, entry_r2);
        out_r3 = snd.r3;
        base = G(Struct2001010, snd.r5);
    }

    pos   = LD32((u32)(uintptr_t)base + BOUNCE_POS_OFF);
    vel   = LD32((u32)(uintptr_t)base + BOUNCE_VEL_OFF);
    accel = LD32((u32)(uintptr_t)base + BOUNCE_ACCEL_OFF);
    next    = pos + vel;
    new_vel = vel + accel;

    if ((s32)next < 0) {
        /* Below zero: clamp to 0 and reverse the velocity.
         * The last flag-setter is ADDS(reversed, accel). */
        new_pos  = 0;
        reversed = 0u - new_vel;
        new_vel  = reversed + accel;
        out.flag_a = reversed;
        out.flag_b = accel;
    } else {
        out_r3 = BOUNCE_TOP;   /* the original loads the top bound into r3 here */
        if ((s32)next < BOUNCE_TOP) {
            /* Inside the range: the last flag-setter is CMP next, TOP.
             * ADDS next, -TOP sets the same C and V. */
            new_pos = next;
            out.flag_a = next;
            out.flag_b = 0u - BOUNCE_TOP;
        } else {
            /* At or above the top: clamp to TOP and reverse the velocity. */
            new_pos  = BOUNCE_TOP;
            reversed = 0u - new_vel;
            new_vel  = reversed + accel;
            out.flag_a = reversed;
            out.flag_b = accel;
        }
    }

    ST32((u32)(uintptr_t)base + BOUNCE_POS_OFF, new_pos);
    ST32((u32)(uintptr_t)base + BOUNCE_VEL_OFF, new_vel);
    ST32((u32)(uintptr_t)base + BOUNCE_ACCEL_OFF, accel);

    out.r1 = new_vel;
    out.r2 = accel;
    out.r3 = out_r3;
    return out;
}

/* e_bounceValue(r2 = entry r2, r3 = entry r3) -> r1 r2 r3, flags C V */
Next e_bounceValue(void) {
    u32 entry_r5 = R5;
    /* register form: the PlaySoundEffect wrapper takes only r0 and r2 as parameters
     * and runs with the guest r5 as the struct base, so r5 must hold eStruct when it is called. */
    R5 = A_eStruct2001010;
    BounceResult out = bounce_value(R2, R3);
    R1 = out.r1, R2 = out.r2, R3 = out.r3, R5 = entry_r5;   /* the original pops r5 back to its entry value */
    SET_FLAGS_ADD(out.flag_a, out.flag_b);
    RETURN_TO_CALLER();
}

/* ── sub_8144010 ── */
/* Result of the level/threshold lookup: the clamped level, the index of the
 * first threshold it is below (4 if none), and that threshold byte. */

enum {
    GAUGE_LEVEL_MAX = 100,       /* the gauge value is clamped to 0..100 */
    FILL_LEVEL_MAX_INDEX = 4     /* index used when no threshold is above the gauge */
};

/* Read the signed gauge value (the halfword just after Unk_15 in the shared struct)
 * and clamp it to 0..100. Find the first of the threshold bytes that the gauge
 * is below. If there is none, the index is 4 and the threshold is the fifth byte. */
LevelLookup lookup_level_threshold(void) {
    LevelLookup found;
    /* the gauge halfword sits in the struct's padding; assemble it little-endian */
    s32 gaugeValue = (s16)(eStruct2001010.pad_16[0] | (eStruct2001010.pad_16[1] << 8));
    u32 fillIndex = 0;

    if (gaugeValue < 0)
        gaugeValue = 0;
    else if (gaugeValue > GAUGE_LEVEL_MAX)
        gaugeValue = GAUGE_LEVEL_MAX;

    /* Entries 0..3 are tested. If none is above the gauge, the index stops at 4. */
    /* Fill threshold table */
    while (fillIndex < FILL_LEVEL_MAX_INDEX && gaugeValue >= byte_8144040[fillIndex])
        fillIndex++;

    found.level = gaugeValue;
    found.index = fillIndex;
    /* Fill threshold table */
    found.threshold = byte_8144040[fillIndex];
    return found;
}

/* sub_8144010(-> r0 = level, r1 = index, r2 = threshold table, r3 = threshold).
 * The saved register is restored by the original's pop, so it is not written here. */
Next sub_8144010(void) {
    LevelLookup found = lookup_level_threshold();
    R0 = found.level;
    R1 = found.index;
    R2 = A_byte_8144040;
    R3 = found.threshold;
    RETURN_TO_CALLER();
}

/* ── battle_initMultiEnemyAIAndTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 groundman_minigame_skip_result(void);
/* generated wrapper: get_groundmanMinigameSkipCondition calls its typed function groundman_minigame_skip_result directly (C values, no guest registers) */
static inline bool call_get_groundmanMinigameSkipCondition(void) {
    u32 result = groundman_minigame_skip_result();
    return result == 0;
}

work_area_init_result do_work_area_init(void);
/* generated wrapper: initWorkArea5_80468BA calls its typed function do_work_area_init directly (C values, no guest registers) */
static inline void call_initWorkArea5_80468BA_battle_initMultiEnemyAIAndTick(void) {
    do_work_area_init();
}

AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6_battle_initMultiEnemyAIAndTick(u32 owner, u32 index, u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_callAIDispatch_8046818_result_battle_initMultiEnemyAIAndTick;
/* register form: generated wrapper: battle_callAIDispatch_8046818 has no typed C interface yet */
static inline call_battle_callAIDispatch_8046818_result_battle_initMultiEnemyAIAndTick call_battle_callAIDispatch_8046818_battle_initMultiEnemyAIAndTick(void) {
    GUEST_CALL(battle_callAIDispatch_8046818);
    return (call_battle_callAIDispatch_8046818_result_battle_initMultiEnemyAIAndTick){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_updateSpriteGfxForAll_8046854_result_battle_initMultiEnemyAIAndTick;
/* register form: generated wrapper: battleObject_updateSpriteGfxForAll_8046854 has no typed C interface yet */
static inline call_battleObject_updateSpriteGfxForAll_8046854_result_battle_initMultiEnemyAIAndTick call_battleObject_updateSpriteGfxForAll_8046854_battle_initMultiEnemyAIAndTick(void) {
    GUEST_CALL(battleObject_updateSpriteGfxForAll_8046854);
    return (call_battleObject_updateSpriteGfxForAll_8046854_result_battle_initMultiEnemyAIAndTick){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u8 test_entity_state_flag(u32 entity_index);
/* generated wrapper: battle_testEntityStateFlag calls its typed function test_entity_state_flag directly (C values, no guest registers) */
static inline bool call_battle_testEntityStateFlag(u32 entity_index) {
    u8 result = test_entity_state_flag(entity_index);
    return result == 0;
}

typedef struct { u32 r5; } call_sprite_buildGaugeTiles_result;
/* register form: generated wrapper: sprite_buildGaugeTiles has no typed C interface yet */
static inline call_sprite_buildGaugeTiles_result call_sprite_buildGaugeTiles(void) {
    GUEST_CALL(sprite_buildGaugeTiles);
    return (call_sprite_buildGaugeTiles_result){ R5 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void decrement_countdown(BattleObject *owner_addr);
/* generated wrapper: e_decrementCountdown calls its typed function decrement_countdown directly (C values, no guest registers) */
static inline void call_e_decrementCountdown(BattleObject *owner_addr) {
    decrement_countdown(owner_addr);
}

void sub_8143F1C_stub(void);
/* generated wrapper: sub_8143F1C calls its typed function sub_8143F1C_stub directly (C values, no guest registers) */
static inline void call_sub_8143F1C(void) {
    sub_8143F1C_stub();
}

/* battle_initMultiEnemyAIAndTick (08144048-081440AE).
 * If the skip condition is clear, consume the pending init flag (byte_2001013) and
 * queue the three enemy AI chip slots. Then run the AI dispatch and sprite updates,
 * and decrement the countdown while the screen is not fading and the game is in
 * subsystem 4. The sub_8143F1C tail call always runs last. */
static void run_multi_enemy_ai_tick(void) {
    bool skip = call_get_groundmanMinigameSkipCondition();
    if (skip) {

        /* byte_2001013: pending init flag, consumed once. */
        if (eStruct2001010.Unk_03 != 0) {
            eStruct2001010.Unk_03 = 0;
            call_initWorkArea5_80468BA_battle_initMultiEnemyAIAndTick();
            call_battleObject_initAIChipQueueSlot_80468C6_battle_initMultiEnemyAIAndTick(0xE, 0, 0);
            call_battleObject_initAIChipQueueSlot_80468C6_battle_initMultiEnemyAIAndTick(0xC, 1, 0);
            call_battleObject_initAIChipQueueSlot_80468C6_battle_initMultiEnemyAIAndTick(0xD, 2, 0);
        }

        call_battle_callAIDispatch_8046818_battle_initMultiEnemyAIAndTick();
        call_battleObject_updateSpriteGfxForAll_8046854_battle_initMultiEnemyAIAndTick();

        if (!call_battle_testEntityStateFlag(3))
            call_sprite_buildGaugeTiles();

        if (!call_IsScreenFadeActive()) {
            GameState *game_state = eToolkit.GameStatePtr;
            if (game_state->SubsystemIndex == 4)
                call_e_decrementCountdown(G(BattleObject, A_eStruct2001010));
        }
    }
    call_sub_8143F1C();
}

/* Thin adapter: no arguments, no results. The original's r0 = 0 is clobbered,
 * and the output registers are left by the wrappers. */
Next battle_initMultiEnemyAIAndTick(void) {
    run_multi_enemy_ai_tick();
    RETURN_TO_CALLER();
}

/* ── get_groundmanMinigameSkipCondition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PetMenuFlagTest test_pet_menu_flag(u32 mask);
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline bool call_TestPETMenuDataFlag_get_groundmanMinigameSkipCondition(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return result.result == 0;
}

/* Values the callee returns that this routine does not use. */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_get_groundmanMinigameSkipCondition(void) {
    return find_groundman_minigame_map_index();
}

/* Values the callee returns that this routine does not use. */
GroundmanMapLookup lookup_groundman_minigame_map(void);
/* generated wrapper: get_groundmanMinigameMapId calls its typed function lookup_groundman_minigame_map directly (C values, no guest registers) */
static inline u32 call_get_groundmanMinigameMapId_get_groundmanMinigameSkipCondition(void) {
    return lookup_groundman_minigame_map().map_id;
}

/* Values the callee returns that this routine does not use. */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_get_groundmanMinigameSkipCondition(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* get_groundmanMinigameSkipCondition: 081440AE-081440D8 THUMB
 * Returns 0 when the groundman minigame should be skipped, else 1.
 * Skips only when the PET menu flag 1 is clear, a valid minigame map index
 * exists (not 0xFF), and that map's event flag is clear.
 * The original saves and restores its callee-saved registers, so the
 * caller's values are unchanged on return. */
#define GROUNDMAN_MAP_INDEX_NONE 0xFF   /* map index: current map is not a minigame map */

u32 groundman_minigame_skip_result(void) {
    bool pet_flag = call_TestPETMenuDataFlag_get_groundmanMinigameSkipCondition(1);
    if (!pet_flag)
        return 1;

    u32 map_index = call_GetGroundmanMinigameMapIndex_get_groundmanMinigameSkipCondition();
    if (map_index == GROUNDMAN_MAP_INDEX_NONE)
        return 1;

    u32 map_id = call_get_groundmanMinigameMapId_get_groundmanMinigameSkipCondition();
    if (!call_TestEventFlag_get_groundmanMinigameSkipCondition(map_id))   /* TestEventFlag: Z clear when the flag is set */
        return 1;

    return 0;
}

/* Entry point: result 0 (skip) or 1 (don't skip); flags follow the result via MOV. */
Next get_groundmanMinigameSkipCondition(void) {
    R0 = groundman_minigame_skip_result();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
