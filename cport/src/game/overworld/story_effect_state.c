/*
 * overworld/story_effect_state.c
 * Start and state of scripted story effects, and the scenario effect stack.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── story_initStateAndSetEventFlag700_814187C ── */
/* Event-block constants (story progress flag lives in group 7, index 0) */
enum {
    EVENT_BLOCK_FILL_BYTES = 0x10, /* bytes cleared at eStruct2001010.Unk_08 */
    EVENT_BLOCK_MARKER = 0x50,     /* byte stored at eStruct2001010.Unk_10 (meaning not yet known) */
    STORY_FLAG_GROUP = 7,          /* event flag group for story progress */
};

void zero_fill_by_word(u32 dest, u32 size);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* Clear the event block at eStruct2001010.Unk_08, store the marker byte at Unk_10,
 * then set the story event flag (group 7, index 0).
 * Returns where that flag lives, as reported by the flag setter.
 * Unk_10 is declared u32 but only one byte is written there, so the store goes
 * through a u8 pointer to the member to keep the access width. */
EventFlagByte reset_event_block_and_set_flag(void) {
    zero_fill_by_word((uintptr_t)&eStruct2001010.Unk_08, EVENT_BLOCK_FILL_BYTES);
    *(u8 *)&eStruct2001010.Unk_10 = EVENT_BLOCK_MARKER;
    return story_flag_set_from_immediate(STORY_FLAG_GROUP, 0);
}

/* story_initStateAndSetEventFlag700_814187C: no inputs.
 * Returns 0 with the flags of a move of 0 (Z set); the flag's bit mask and byte
 * address stay behind as setting the event flag left them. */
Next story_initStateAndSetEventFlag700_814187C(void) {
    EventFlagByte flag = reset_event_block_and_set_flag();
    R3 = flag.address;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── story_initStateAndSumFlagGroups_814189A ── */
EventFlagByte reset_event_block_and_set_flag(void);
FlagSumResult sum_flag_counts_and_store(u32 last_flag_address);

/* Reset the story event block and set event flag 700, then total the three flag groups and store the sum.
 * The address of the flag byte just set is handed on to the summing step. */
FlagSumResult init_state_and_sum_flag_groups(void) {
    EventFlagByte flag = reset_event_block_and_set_flag();
    return sum_flag_counts_and_store(flag.address);
}

/* Same two steps, for callers that need none of the results. */
void run_both_steps(void) {
    init_state_and_sum_flag_groups();
}

/* story_initStateAndSumFlagGroups_814189A(): thin adapter. */
Next story_initStateAndSumFlagGroups_814189A(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    FlagSumResult sum = init_state_and_sum_flag_groups();
    R2 = sum.first_count;
    R4 = entry_r4, R5 = entry_r5;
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
    SET_FLAGS_NZ(0); /* mov r0, #0: Z set, N clear */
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

/* ── clearByte0EOfStruct2001010_81418C2 ── */
/* eStruct2001010 as this function uses it: one byte at 0x0E, which the header struct leaves as padding. */
typedef struct {
    u8 pad_00[0x0E];
    u8 unk_0E;
} Struct2001010Byte0E_sub_81418C2;

/* Clear the byte at eStruct2001010+0x0E and return 0. */
static u32 clear_struct2001010_byte_e(void) {
    ((Struct2001010Byte0E_sub_81418C2 *)&eStruct2001010)->unk_0E = 0;
    return 0;
}

/* clearByte0EOfStruct2001010_81418C2(void) -> r0 = 0 */
Next clearByte0EOfStruct2001010_81418C2(void) {
    R0 = clear_struct2001010_byte_e();
    RETURN_TO_CALLER();
}

/* ── struct2001010_setByte0ETo1_81418CE ── */
/* Layout as this function uses it: the byte at 0x0E of eStruct2001010, a gap in Struct2001010. */
typedef struct {
    u8 pad_00[0x0E];
    u8 unk_0E;
} Struct2001010Byte0E;

/* Sets the byte at 0x0E of eStruct2001010 to 1. */
static void set_struct_2001010_flag(void) {
    ((Struct2001010Byte0E *)&eStruct2001010)->unk_0E = 1;
}

/* struct2001010_setByte0ETo1_81418CE: sets the flag byte and returns 0 */
Next struct2001010_setByte0ETo1_81418CE(void) {
    set_struct_2001010_flag();
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── beast_setSpawnCoords ── */
/* Store the two spawn coordinate bytes in the eStruct2001010 block
 * (offsets 0x14 and 0x15, i.e. dword_2001024 and the byte after it).
 * r5 is saved and restored by the original, so it is left unchanged. */
void store_spawn_coords(u8 x, u8 y) {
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
/* Groups of byte_8142120 whose set event flags are totalled. */
enum {
    BEAST_SP_FLAG_GROUP_FIRST = 0,
    BEAST_SP_FLAG_GROUP_SECOND = 1,
    BEAST_SP_FLAG_GROUP_THIRD = 2,
};

FlagGroupTally tally_flag_group(u32 table_index, u32 last_flag_address);

/* Result of totalling the three flag groups: two of the counts, the sum before
 * the last add (for the final flags) and the last flag byte tested. */

/* Count the set event flags of the three groups and store the low byte of the
 * total at eStruct2001010 + 0x16. */
FlagSumResult sum_flag_counts_and_store(u32 last_flag_address) {
    FlagGroupTally first = tally_flag_group(BEAST_SP_FLAG_GROUP_FIRST, last_flag_address);
    FlagGroupTally second = tally_flag_group(BEAST_SP_FLAG_GROUP_SECOND, first.last_flag_address);
    FlagGroupTally third = tally_flag_group(BEAST_SP_FLAG_GROUP_THIRD, second.last_flag_address);

    u32 partial = third.set_count + second.set_count;
    dword_2001024.unk_02 = partial + first.set_count;

    FlagSumResult result;
    result.second_count = second.set_count;
    result.first_count = first.set_count;
    result.partial = partial;
    result.last_flag_address = third.last_flag_address;
    return result;
}

Next battle_sumBeastSpFlagGroups_81418F0(void) {
    u32 entry_r4 = R4, entry_r5 = R5;

    FlagSumResult sum = sum_flag_counts_and_store(R3);
    R2 = sum.first_count;

    /* keep r4/r5 at their entry values, as the original's pop does */
    R4 = entry_r4, R5 = entry_r5;

    RETURN_TO_CALLER();
}

/* ── ow_setWarpTrigger ── */
/* Warp trigger table: 8 bytes per entry, two 32-bit offsets (dx, dy) added to the position. */

enum {
    /* Size of the trigger area. */
    WARP_TRIGGER_WIDTH = 12,
    WARP_TRIGGER_HEIGHT = 8,

    /* Initial values of the last two bytes of the trigger; their meaning is unknown. */
    WARP_TRIGGER_UNK_2A_INIT = 0xFF,
    WARP_TRIGGER_UNK_2B_INIT = 0xFF
};

/* Sets the warp trigger from the position (x, y, z) and table entry 'index', using the
 * map group and number from the game state. Returns the adjusted y. */
u32 set_warp_trigger(u32 x, u32 y, u32 z, u32 index) {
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
    game_state = eToolkit.GameStatePtr;
    eStruct2001010.Unk_18 = game_state->MapGroup;
    eStruct2001010.Unk_19 = game_state->MapNumber;
    eStruct2001010.Unk_1a = 0;

    /* Set the trigger's fixed parameters. */
    eStruct2001010.Unk_28 = WARP_TRIGGER_WIDTH;
    eStruct2001010.Unk_29 = WARP_TRIGGER_HEIGHT;
    eStruct2001010.Unk_2a = WARP_TRIGGER_UNK_2A_INIT;
    eStruct2001010.Unk_2b = WARP_TRIGGER_UNK_2B_INIT;

    return y;
}

Next ow_setWarpTrigger(void) {
    set_warp_trigger(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── e_getField18Ptr ── */
/* Address of field 0x18 inside the eStruct2001010 block. */
u8 *eStruct2001010_field18_address(void) {
    return &eStruct2001010.Unk_18;
}

/* e_getField18Ptr(void) -> r0 = &eStruct2001010.field18 */
Next e_getField18Ptr(void) {
    R0 = (u32)(uintptr_t)eStruct2001010_field18_address();
    RETURN_TO_CALLER();
}

/* ── battle_performBeastOutBattleAiTick_81419A0 ── */
u32 check_map_group_allowed(void);
work_area_init_result do_work_area_init(void);
AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
void run_ai_dispatch(void);
void render_lattice_or_spinner(void);
u32 cutscene_script_position(void);
OwBusyQuery owPlayer_queryBusy(void);
u32 screen_fade_active_flag(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 can_beast_out(Rec_can_beast_out_battle_object *battle_object);
s32 beast_sp_evolve_step(Rec_beast_sp_evolve_step_obj *obj);
void tickBeastOutActionCooldown(BattleObject *obj);

enum {
    PET_ACTOR = 1, /* actors of the two AI chip queues */
    PET_RIVAL_ACTOR = 2,
    SCREEN_FADE_RUNNING = 1,
    CHATBOX_OPEN = 0x80,    /* bit of the chatbox event flags */
    SUBSYSTEM_OVERWORLD = 4 /* value of SubsystemIndex */
};

/* The beast-out battle's frame on the overworld map. It sets up the two AI chip queues once, runs the AI and the sprites, and
 * with nothing else going on (cutscene, busy player, fade, chatbox, other screen) moves the beast-out on or counts
 * its cooldown down. */
void performBeastOutBattleAiTick(void) {
    if (check_map_group_allowed() != 0) {
        return;
    }

    if (eStruct2001010.Unk_03 != 0) {
        eStruct2001010.Unk_03 = 0;
        do_work_area_init();
        init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(PET_ACTOR, 0, 0);
        init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(PET_RIVAL_ACTOR, 1, 0);
    }

    run_ai_dispatch();
    battleObject_updateSpriteGfxForAll();
    render_lattice_or_spinner();

    if (cutscene_script_position() != 0 || owPlayer_queryBusy().busy != 0 ||
        screen_fade_active_flag() == SCREEN_FADE_RUNNING || chatbox_mask_eFlags(CHATBOX_OPEN) != 0 ||
        eToolkit.GameStatePtr->SubsystemIndex != SUBSYSTEM_OVERWORLD) {
        return;
    }

    if (can_beast_out((Rec_can_beast_out_battle_object *)&eStruct2001010) == 0) {
        beast_sp_evolve_step((Rec_beast_sp_evolve_step_obj *)&eStruct2001010);
    } else {
        tickBeastOutActionCooldown((BattleObject *)&eStruct2001010);
    }
}

Next battle_performBeastOutBattleAiTick_81419A0(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    performBeastOutBattleAiTick();
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpEvolveStep_8141A10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline bool call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
    return true;
}

/*
 * INCOMPLETE PORT: the disassembly does not include loc_8141ABC or loc_8141ACA, the two
 * tail-branch targets of battle_beastSpEvolveStep_8141A10. The adapter below drops those
 * tail branches, so this does not yet reproduce the original's behavior. Convert those
 * two bodies, then branch to them from the adapter.
 */

enum {
    SPEVO_MODE_STEPPING = 2,           /* value written to the mode byte on every step */
    SPEVO_STAGE_WAIT_FRAMES = 30,      /* frames until the next stage check after a stage step */
    SPEVO_STAGE_FIRST_SPECIAL = 0x27,  /* first special evolution stage (plays its cutscene once) */
    SPEVO_STAGE_SECOND_SPECIAL = 0x13, /* second special evolution stage (plays its cutscene once) */
    SPEVO_STAGE_NONE = 0,              /* final stage: plays its cutscene on every visit */
};

enum {
    SPEVO_CUTSCENE_FIRST_SPECIAL = 5,  /* cutscene played at SPEVO_STAGE_FIRST_SPECIAL */
    SPEVO_CUTSCENE_SECOND_SPECIAL = 6, /* cutscene played at SPEVO_STAGE_SECOND_SPECIAL */
    SPEVO_CUTSCENE_FINAL = 7,          /* cutscene played at SPEVO_STAGE_NONE */
};

enum {
    SPEVO_RETURN,   /* fall out to the caller */
    SPEVO_TAIL_ABC, /* StartCutscene left Z clear: original tail-branches to loc_8141ABC */
    SPEVO_TAIL_ACA, /* stage is none of the handled stages: original tail-branches to loc_8141ACA */
};

/* Advances one step of the Beast SP-evolve sequence on the object at obj (r5).
 * Returns one of the SPEVO_* exits above. */
s32 beast_sp_evolve_step(Rec_beast_sp_evolve_step_obj *obj) {
    /* Paused while the lock byte is set. */
    if (obj->unk_0D != 0) {
        return SPEVO_RETURN;
    }

    obj->unk_0B = SPEVO_MODE_STEPPING;

    /* Count the timer down; act only when it has run out. */
    s32 timer = obj->unk_0C - 1;
    obj->unk_0C = timer;
    if (timer > 0) {
        return SPEVO_RETURN;
    }
    obj->unk_0C = 0;

    /* Step the stage counter down and wait before the next stage check. */
    u8 stage = obj->unk_10;
    if (stage != SPEVO_STAGE_NONE) {
        stage = stage - 1;
        obj->unk_10 = stage;
        obj->unk_0C = SPEVO_STAGE_WAIT_FRAMES;
    }

    /* Pick the cutscene for the current stage. Each special stage plays once. */
    stage = obj->unk_10;
    u32 cutscene;
    if (stage == SPEVO_STAGE_FIRST_SPECIAL) {
        if (obj->unk_13 != 0) {
            return SPEVO_RETURN;
        }
        obj->unk_13 = 1;
        cutscene = SPEVO_CUTSCENE_FIRST_SPECIAL;
    } else if (stage == SPEVO_STAGE_SECOND_SPECIAL) {
        if (obj->unk_17 != 0) {
            return SPEVO_RETURN;
        }
        obj->unk_17 = 1;
        cutscene = SPEVO_CUTSCENE_SECOND_SPECIAL;
    } else if (stage == SPEVO_STAGE_NONE) {
        cutscene = SPEVO_CUTSCENE_FINAL;
    } else {
        return SPEVO_TAIL_ACA;
    }

    /* Start the cutscene. A Z-clear result sends the original to loc_8141ABC. */
    bool started = call_StartCutscene(A_beastSpEvolveCutscene_808A128, cutscene);
    return started ? SPEVO_RETURN : SPEVO_TAIL_ABC;
}

/* Adapter. Takes the object from r5 and returns with no register outputs.
 * Caveat: the exit code is ignored, so the tail branches to loc_8141ABC and
 * loc_8141ACA are not performed yet (see the note at the top). */
Next battle_beastSpEvolveStep_8141A10(void) {
    (void)beast_sp_evolve_step(G(Rec_beast_sp_evolve_step_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickBeastOutActionCooldown_8141A70 ── */
enum {
    FRAME_COUNTER_RELOAD = 0x1E, /* ticks */
    COOLDOWN_MAX = 0x50          /* highest value the main cooldown advances to */
};

/* Beast-out action cooldown tick for one battle object. */
void tickBeastOutActionCooldown(BattleObject *battleObject) {
    /* Nothing to do while the object's move sub-state is busy. */
    if (battleObject->MoveSubState != 0) {
        return;
    }

    /* Reset the two per-action flags and reload the frame counter. */
    battleObject->PanelY = 0;
    battleObject->DirectionFlip = 0;
    battleObject->DirectionAngle = FRAME_COUNTER_RELOAD;

    /* Count down the action timer. Only act once it has run out. */
    u8 actionTimer = battleObject->PhaseInitialized;
    battleObject->PhaseInitialized = actionTimer - 1;
    if (actionTimer > 1) {
        return;
    }

    /* Decrement the secondary counter, stopping at zero. */
    u8 secondaryCounter = battleObject->CurAnimCopy;
    if (secondaryCounter != 0) {
        battleObject->CurAnimCopy = secondaryCounter - 1;
    }

    /* Advance the main cooldown. Past its maximum, clear the secondary counter and wait. */
    u32 nextCooldown = battleObject->CurAnim + 1;
    if (nextCooldown > COOLDOWN_MAX) {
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
PetMenuFlagTest test_pet_menu_flag(u32 mask);

/* Map-group check for pet_testIsMapGroupAllowed_8141AA8.
 * Result codes: 0 when the map group is listed in the table, 1 otherwise. */
#define MAP_GROUP_LISTED     0u
#define MAP_GROUP_NOT_LISTED 1u

static u32 map_group_result(bool listed) {
    return listed ? MAP_GROUP_LISTED : MAP_GROUP_NOT_LISTED;
}

/* Walk the 0-terminated list of map groups starting at the given entry.
 * Returns LISTED if map_group is found, NOT_LISTED if the terminator is reached first. */
static u32 search_map_group_list(const u16 *list, u32 map_group) {
    for (;; list++) {
        u32 entry = *list;
        if (entry == 0) {
            return map_group_result(false);
        }
        if (entry == map_group) {
            return map_group_result(true);
        }
    }
}

/* Head of pet_testIsMapGroupAllowed_8141AA8: a set PET menu flag short-circuits to NOT_LISTED,
 * otherwise search the allowed-group table for the current map group. */
u32 check_map_group_allowed(void) {
    if (test_pet_menu_flag(1).result != 0) {
        return map_group_result(false);
    }
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapId;
    return search_map_group_list(byte_8141B08, map_group);
}

/* pet_testIsMapGroupAllowed_8141AA8: head of the check. */
Next pet_testIsMapGroupAllowed_8141AA8(void) {
    R0 = check_map_group_allowed();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* loc_8141ABC: resume the list search with the table pointer (r4), offset (r6) and map group (r7). */
Next loc_8141ABC(void) {
    R0 = search_map_group_list(G(const u16, R4 + R6), R7);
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

/* The two bytes of the event flag that must be set for Beast Out to be usable. */
enum { BEAST_OUT_ENABLE_FLAG_HIGH = 7, BEAST_OUT_ENABLE_FLAG_LOW = 1 };

/* Map groups where Beast Out is allowed (zero-terminated u16 list at byte_8141B08):
 * 0x0091, 0x0191, 0x0291, 0x0388. */

/* Returns 0 if Beast Out can be used now, 1 if it is blocked.
 * Allowed only when the enabling event flag is set, byte 0x11 of the battle
 * object is zero, and the current map group is in the table above. */
u32 can_beast_out(Rec_can_beast_out_battle_object *battle_object) {
    /* the wrapper is true when the flag is clear */
    if (call_TestEventFlagFromImmediate_battle_canBeastOut_8141AD2(BEAST_OUT_ENABLE_FLAG_HIGH,
                                                                   BEAST_OUT_ENABLE_FLAG_LOW)) {
        return 1;
    }

    if (battle_object->unk_11 != 0) {
        return 1;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u16 map_group = game_state->MapId;

    for (u32 i = 0;; i++) {
        u16 allowed_group = byte_8141B08[i];
        if (allowed_group == 0) {
            return 1;
        }
        if (allowed_group == map_group) {
            return 0;
        }
    }
}

Next battle_canBeastOut_8141AD2(void) {
    u32 result = can_beast_out(G(Rec_can_beast_out_battle_object, R5));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── beast_spawnObjectsAndSetup_8141F7C ── */
FlagSumResult init_state_and_sum_flag_groups(void);
/* generated wrapper: story_initStateAndSumFlagGroups_814189A calls its typed function run_both_steps directly (C values, no guest registers) */
static inline void call_sub_814189A(u32 *first_count) {
    *first_count = init_state_and_sum_flag_groups().first_count;
}

u32 map_group_id_base(u32 local_index);
/* generated wrapper: beast_getMapGroupIdBase calls its typed function map_group_id_base directly (C values, no guest registers) */
static inline u32 call_beast_getMapGroupIdBase(u32 local_index) {
    return map_group_id_base(local_index);
}

u8 read_elevator_hover_flag(void);
/* generated wrapper: owMapObject_isHoveringElevator_0809E3A2 calls its typed function read_elevator_hover_flag directly (C values, no guest registers) */
static inline bool call_owMapObject_isHoveringElevator_0809E3A2(void) {
    u8 result = read_elevator_hover_flag();
    return ((u32)result) == 0;
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void zero_fill_by_word(u32 dest, u32 size);
u32 find_enemy_index_for_map_group(void);
EventFlagByte story_flag_test(u32 flag);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
void store_spawn_coords(u8 x, u8 y);
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end);
u32 start_cutscene_StartCutscene(u32 script, u32 param);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
u32 set_jack_out_lock_state(u8 lock_state);

enum {
    /* Event flags, as the two bytes the flag functions take. */
    EVENT_700_HIGH = 7,
    EVENT_700_LOW = 0,
    EVENT_702_HIGH = 7,
    EVENT_702_LOW = 2,

    BEAST_MAP_OBJECT_INDEX = 0xD,  /* index given to each spawned map group object */
    BEAST_SPAWN_COORD_Y = 0xF,     /* second byte of the stored spawn coordinates */
    ELEVATOR_JACK_OUT_LOCK = 0x54, /* jack-out lock state while on the elevator */
};

static bool is_flag_set(EventFlagByte flag) {
    return (flag.value & flag.mask) != 0;
}

/* Battle-object setup for the beast room. Clears the saved buffer when the
 * stored spawn data no longer matches, spawns map objects for every group whose
 * flag is clear, then runs the one-off cutscene and elevator hooks.
 * Returns the result of clearing EVENT_700 at the end.
 * first_count is set by the last of these calls: spawn_objects_from_list, run_both_steps; it stays as it is when there is none. */
static EventFlagByte beast_spawnObjectsAndSetup(u32 map_script_state, u32 *first_count) {
    GameState *spawn_data = eToolkit.GameStatePtr;
    u32 map_group = spawn_data->MapGroup;
    u32 last_map_group = spawn_data->LastMapGroup;
    u32 map_number_offset = spawn_data->MapNumber << 2;
    u32 last_map_number_offset = spawn_data->LastMapNumber << 2;

    /* Reset the saved buffer unless EVENT_700 is clear and both pairs match. */
    bool event700_set = is_flag_set(story_flag_test_from_immediate(EVENT_700_HIGH, EVENT_700_LOW));
    if (event700_set || map_group != last_map_group || map_number_offset != last_map_number_offset) {
        zero_fill_by_word(A_unk_2000BE0, ZERO_FILL_BEAST_OBJECT_BUFFER);
        call_sub_814189A(first_count);
    }

    /* Spawn an overworld object for each map group whose flag is clear. The
     * position comes from what the flag test found and the current map group. */
    const u32 *entry = off_8141B18[find_enemy_index_for_map_group()];
    for (u32 group = 0; *entry != 0; group++, entry++) {
        u32 map_group_base = call_beast_getMapGroupIdBase(group);
        EventFlagByte flag = story_flag_test(map_group_base);
        if (!is_flag_set(flag)) {
            /* the flag test leaves no signed overflow behind */
            spawn_overworld_map_object(BEAST_MAP_OBJECT_INDEX, flag.mask, map_group, flag.address, group, false);
        }
    }

    /* Place the spawn point and load this group's object list. */
    u8 coord = dword_8142044[find_enemy_index_for_map_group()];
    store_spawn_coords(coord, BEAST_SPAWN_COORD_Y);
    Rec_spawner_entry *object_list = off_8141B24[find_enemy_index_for_map_group()];
    *first_count = spawn_listed_objects(object_list, map_script_state, *first_count, 0).last_y_or_neighbor;

    /* One-off cutscene, gated by EVENT_702. */
    if (is_flag_set(story_flag_test_from_immediate(EVENT_702_HIGH, EVENT_702_LOW))) {
        start_cutscene_StartCutscene(A_beastRoomOneOffCutscene_8089DF4, 0);
        story_flag_clear_from_immediate(EVENT_702_HIGH, EVENT_702_LOW);
    }

    /* Elevator hover hook. */
    if (!call_owMapObject_isHoveringElevator_0809E3A2()) {
        set_jack_out_lock_state(ELEVATOR_JACK_OUT_LOCK);
        call_reqBBS_setFlag_e17b0f7_8140A00();
    }

    return story_flag_clear_from_immediate(EVENT_700_HIGH, EVENT_700_LOW);
}

/* The original pushes r4-r7 on entry and pops them on exit. Register code inside
 * the callees can overwrite them, so save them first and restore them after. */
Next beast_spawnObjectsAndSetup_8141F7C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    EventFlagByte cleared = beast_spawnObjectsAndSetup(R5, &R2);
    R1 = cleared.mask;
    R3 = cleared.address;
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_814204C ── */
/* nullsub_814204C: push {r4-r7,lr} / pop {r4-r7,pc}.
 * Saves and restores r4-r7 and returns to the caller through lr.
 * The saved registers are never changed, so the body does nothing. */
static void return_to_caller_unchanged_sub_814204C(void) {
}

/* nullsub_814204C(lr) -> (none). Preserves r4-r7 and returns. */
Next nullsub_814204C(void) {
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

/* Returns the AI data pointer for an enemy index: the current map group picks
 * a table, and the enemy index picks the entry in it. */
u32 battle_ai_data_for_enemy_index(u32 enemy_index) {
    u32 map_group = call_battle_getEnemyIndexFromMapGroup_8142080();

    const u32 *group_table = off_8141B18[map_group];
    return group_table[enemy_index];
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

BattleObject *ai_data_record_ptr(u32 slot) {
    return (BattleObject *)(unk_2000BE0 + slot * AI_DATA_RECORD_SIZE);
}

/* battle_getAIDataPtr_8142068(r0 = slot) -> r6 */
Next battle_getAIDataPtr_8142068(void) {
    R6 = (u32)(uintptr_t)ai_data_record_ptr(R0);
    RETURN_TO_CALLER();
}

/* ── beast_clearSpawnCoords ── */
void store_spawn_coords(u8 x, u8 y);

/* Spawn coordinate y used when the spread attack is reset (the default pair is (0, this)). */
#define SPAWN_COORD_RESET_Y 0xF

typedef struct {
    u32 status; /* always 0 */
    u8 spawn_y; /* the y coordinate that was stored */
} ClearSpawnCoordsResult;

/* Reset the spawn coordinates to the default pair (0, SPAWN_COORD_RESET_Y). */
static ClearSpawnCoordsResult clear_spawn_coords(void) {
    ClearSpawnCoordsResult result = {0, SPAWN_COORD_RESET_Y};

    store_spawn_coords(0, result.spawn_y);
    return result;
}

/* beast_clearSpawnCoords: no arguments. Result r0 = 0, which sets Z and clears N. */
Next beast_clearSpawnCoords(void) {
    ClearSpawnCoordsResult result = clear_spawn_coords();
    R0 = result.status;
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
        if (entry == 0) { /* end of table: the map is not listed */
            return MAP_NOT_IN_TABLE;
        }
        if (entry == map_id) {
            return index;
        }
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
EventFlagByte story_flag_test(u32 flag);

/* each entry of byte_8142120 is two halfwords: a first event flag and how many follow it */
enum { GROUP_FIRST_FLAG = 0, GROUP_FLAG_COUNT = 1, GROUP_HALFWORDS = 2 };

/* Count how many of a group's contiguous event flags are set. */
FlagGroupTally tally_flag_group(u32 table_index, u32 last_flag_address) {
    const u16 *group = &byte_8142120[table_index * GROUP_HALFWORDS];
    FlagGroupTally tally = {0, last_flag_address};

    for (s32 i = 0; i < group[GROUP_FLAG_COUNT]; i++) {
        EventFlagByte flag_byte = story_flag_test(group[GROUP_FIRST_FLAG] + i);
        if (flag_byte.value & flag_byte.mask) {
            tally.set_count++;
        }
        tally.last_flag_address = flag_byte.address;
    }
    return tally;
}

/* Returns the number of set flags in the group selected by table_index. */
u32 count_set_event_flags(u32 table_index) {
    return tally_flag_group(table_index, 0).set_count;
}

Next getSetFlagCount(void) {
    FlagGroupTally tally = tally_flag_group(R0, R3);
    R0 = tally.set_count;
    RETURN_TO_CALLER();
}

/* ── beast_getMapGroupIdBase ── */
u32 find_enemy_index_for_map_group(void);

/* ID base for the current map group: the value from a small ROM table, picked by
 * the map group's table index, plus the caller's local index. */
u32 map_group_id_base(u32 local_index) {
    u32 enemy_index = find_enemy_index_for_map_group();
    u32 group_base =
        byte_8142120[(enemy_index << 2) / sizeof(*byte_8142120)]; /* ROM table of ID bases, 4-byte entries */
    return group_base + local_index;
}

/* beast_getMapGroupIdBase(r0 = local index) -> r0 */
Next beast_getMapGroupIdBase(void) {
    R0 = map_group_id_base(R0);
    RETURN_TO_CALLER();
}

/* ── battle_clearEnemyFlagRange_8142102 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_enemy_index_for_map_group(void);
/* generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 calls its typed function find_enemy_index_for_map_group directly (C values, no guest registers) */
static inline u32 call_battle_getEnemyIndexFromMapGroup_8142080_battle_clearEnemyFlagRange_8142102(void) {
    return find_enemy_index_for_map_group();
}

ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count);
/* generated wrapper: ClearEventFlagRange calls its typed function clear_event_flag_range_ClearEventFlagRange directly (C values, no guest registers) */
static inline void call_ClearEventFlagRange_battle_clearEnemyFlagRange_8142102(u32 flag, u32 count) {
    clear_event_flag_range_ClearEventFlagRange(flag, count);
}

/* each table entry is two halfwords: the first event flag, then the number of flags */
enum { FLAG_RANGE_HALFWORDS = 2 };

/* Clear the event flags for the current enemy group.
 * The group's index selects an entry of byte_8142120, which holds the run of flags to clear. */
void clear_enemy_flag_range(void) {
    u32 enemy_index = call_battle_getEnemyIndexFromMapGroup_8142080_battle_clearEnemyFlagRange_8142102();
    u32 range_start = enemy_index * FLAG_RANGE_HALFWORDS;
    u32 first_flag = byte_8142120[range_start];
    u32 flag_count = byte_8142120[range_start + 1];
    call_ClearEventFlagRange_battle_clearEnemyFlagRange_8142102(first_flag, flag_count);
}

/* 08142102: battle_clearEnemyFlagRange_8142102 (no inputs, no outputs) */
Next battle_clearEnemyFlagRange_8142102(void) {
    clear_enemy_flag_range();
    RETURN_TO_CALLER();
}

/* ── clearScenarioEffectState ── */
void zero_fill_by_word(u32 dest, u32 size);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum {
    SCENARIO_EFFECT_BLOCK_OFFSET = 8, /* start of the cleared block within the scenario effect state */
    SCENARIO_EFFECT_BLOCK_SIZE = 0x40,
};

/* Clears the scenario effect block, then sets story flag EVENT_740.
 * Returns the flag's byte, bit and address as the flag setter reports them. */
EventFlagByte clear_scenario_effect_state(void) {
    u32 effect_block = A_eScenarioEffectState2000780 + SCENARIO_EFFECT_BLOCK_OFFSET;

    zero_fill_by_word(effect_block, SCENARIO_EFFECT_BLOCK_SIZE);
    /* the flag number is passed as its high and low bytes */
    return story_flag_set_from_immediate(EVENT_740 >> 8, EVENT_740 & 0xFF);
}

Next clearScenarioEffectState(void) {
    EventFlagByte flag = clear_scenario_effect_state();
    R3 = flag.address;
    RETURN_TO_CALLER();
}

/* ── e_disableScenarioEffect ── */
/* Scenario effect state at eScenarioEffectState2000780, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xD];
    u8 Active;
} ScenarioEffectState;

/* Clear the scenario effect's active flag. */
static void disable_scenario_effect(void) {
    ScenarioEffectState *effect = (ScenarioEffectState *)eScenarioEffectState2000780;

    effect->Active = 0;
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
void scenario_set_effect_state_0E(u8 value) {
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
void decrement_scenario_effect_counter(void) {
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
enum { FIRST_EFFECT_COUNTER = 0x10, EFFECT_COUNTER_COUNT = 4 };

/* Sum all four scenario effect counters, retaining the last counter read. */
EffectCounterTotals sum_effect_state_counters(void) {
    EffectCounterTotals totals = {0, 0};

    for (u32 i = FIRST_EFFECT_COUNTER; i < FIRST_EFFECT_COUNTER + EFFECT_COUNTER_COUNT; ++i) {
        totals.last_byte = eScenarioEffectState2000780[i];
        totals.sum += totals.last_byte;
    }

    return totals;
}

/* Return the sum and final counter, with Z set when all counters are zero. */
Next e_scenarioEffectStateCountersAnySet(void) {
    EffectCounterTotals totals = sum_effect_state_counters();
    R0 = totals.sum;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutTickCountdown_81421B2 ── */
/* Decrement the 8-bit effect counter at eScenarioEffectState2000780[slot + 0x10] if it is nonzero. */
#define EFFECT_COUNTER_OFFSET 0x10

u32 decrement_effect_counter(u32 slot) {
    u8 *counter_addr = &eScenarioEffectState2000780[slot + EFFECT_COUNTER_OFFSET];
    u32 count = *counter_addr;
    u32 step;

    step = count - 1; /* wraps to 0xFFFFFFFF when count is 0 */
    if (count == 0) {
        return step;
    }
    *counter_addr = step;
    return step;
}

Next battleObject_beastOutTickCountdown_81421B2(void) {
    u32 step = decrement_effect_counter(R0);
    R2 = step;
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
/* Scenario-effect state block, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xB];
    u8 unk_0B;
} ScenarioEffectState_battle_getScenarioEffectStateField_81421D0;

/* Read the scenario-effect state byte at offset 0xB of the scenario-effect state.
 * Returns it zero-extended. */
u32 read_scenario_effect_state_byte(void) {
    const ScenarioEffectState_battle_getScenarioEffectStateField_81421D0 *effect_state =
        (const ScenarioEffectState_battle_getScenarioEffectStateField_81421D0 *)eScenarioEffectState2000780;

    return effect_state->unk_0B;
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
u32 *scenario_effect_state_addr(void) {
    return (u32 *)(eScenarioEffectState2000780 + SCENARIO_EFFECT_SUBSTRUCT_OFFSET);
}

/* battleObject_scenarioEffectStateAddr_81421D8(lr = return) -> r0 = sub-struct address */
Next battleObject_scenarioEffectStateAddr_81421D8(void) {
    R0 = (u32)(uintptr_t)scenario_effect_state_addr();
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

/* Layout of the scenario effect state as this function uses it: a zero-terminated
 * list of registered entry values. */
typedef struct {
    u8 pad_00[0x18];
    u32 RegisteredEntries[];
} ScenarioEffectEntryList;

/* Walk the scenario effect state's registered entry list until a zero entry
 * ends it or a matching value is found. */
SlotSearch find_effect_slot(u32 target) {
    ScenarioEffectEntryList *list = (ScenarioEffectEntryList *)eScenarioEffectState2000780;
    u32 slot = 0;
    u32 value = list->RegisteredEntries[slot];

    while (value != 0) {
        if (value == target) {
            SlotSearch hit = {1, value};
            return hit;
        }
        slot++;
        value = list->RegisteredEntries[slot];
    }

    SlotSearch miss = {0, 0};
    return miss;
}

/* r4-r6 are restored by the original's pop, so they are left untouched here. */
Next scenarioEffect_isEntryRegistered_81421E8(void) {
    SlotSearch search = find_effect_slot(R0);
    R1 = search.last;
    SET_FLAGS_NZ(search.found);
    RETURN_TO_CALLER();
}

/* ── scenarioEffect_appendByteTableValue_8142204 ── */
/* Table of 4 bytes stored little-endian at dword_8142220: 0x00, 0x0A, 0x14, 0x1E. */

/* Scenario effect state, layout as this function uses it: the log's words
 * follow the log counter (the global byte_20007A8). */
typedef struct {
    u8 pad_00[0x2C];
    u32 Entries[];
} ScenarioEffectLog;

/* Append one entry to the scenario effect log: the table byte selected by
 * `index`, stored as a word in the next free slot. */
void append_scenario_effect_entry(u32 index) {
    ScenarioEffectLog *log = (ScenarioEffectLog *)eScenarioEffectState2000780;

    u32 slot = byte_20007A8++;

    log->Entries[slot] = dword_8142220[index];
}

/* scenarioEffect_appendByteTableValue_8142204: append the table entry chosen by the caller to the scenario
 * effect log. */
Next scenarioEffect_appendByteTableValue_8142204(void) {
    append_scenario_effect_entry(R0);
    RETURN_TO_CALLER();
}

/* ── e_popScenarioEffectEntry ── */
/* The scenario effect stack inside the scenario effect state, layout as this function uses it.
 * Its count is the global byte_20007A8. */
typedef struct {
    u8 pad_00[0x2C];
    u32 Entries[];
} ScenarioEffectStack;

/* Pop the newest scenario effect entry. Returns 0 if the stack is empty. */
u32 pop_scenario_effect_entry(void) {
    s32 count = byte_20007A8;
    if (count <= 0) {
        return 0;
    }

    u32 top = count - 1;
    byte_20007A8 = top;

    const ScenarioEffectStack *stack = (const ScenarioEffectStack *)eScenarioEffectState2000780;
    return stack->Entries[top];
}

/* e_popScenarioEffectEntry() -> popped entry (0 if none), carry and overflow clear. */
Next e_popScenarioEffectEntry(void) {
    R0 = pop_scenario_effect_entry();
    RETURN_TO_CALLER();
}

/* ── e_clearScenarioEffectStateFlag ── */
/* Clear the scenario-effect state flag: zero the word at byte_20007A8 in the
 * scenario-effect state block. */
void clear_scenario_effect_state_flag(void) {
    byte_20007A8 = 0;
}

/* e_clearScenarioEffectStateFlag: 0814223E, inputs lr, outputs none (r5 preserved) */
Next e_clearScenarioEffectStateFlag(void) {
    clear_scenario_effect_state_flag();
    RETURN_TO_CALLER();
}

/* ── battleObject_perFrameUpdate_8142248 ── */
u32 get_beast_out_availability(void);
work_area_init_result do_work_area_init(void);
AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
void run_ai_dispatch(void);
void battleObject_emptyStub(void);

/* Scenario effect state, layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 AiResetPending; /* asks for a one-time AI chip queue reset */
} ScenarioEffectResetState;

enum {
    RESET_AI_ACTOR_TYPE = 3 /* actor type of the AI chip queue slot set up by the reset */
};

/* Per-frame battle object update. The beast-out check gates the AI work. When it passes,
 * a pending reset flag is consumed once (re-initialising the AI chip queue), then AI dispatch
 * and sprite graphics run. The empty stub is called on every path. */
void battleObject_perFrameUpdate(void) {
    if (get_beast_out_availability() == 0) {
        ScenarioEffectResetState *state = (ScenarioEffectResetState *)eScenarioEffectState2000780;

        if (state->AiResetPending != 0) {
            state->AiResetPending = 0;
            do_work_area_init();
            init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(RESET_AI_ACTOR_TYPE, 0, 0);
        }

        run_ai_dispatch();
        battleObject_updateSpriteGfxForAll();
    }

    battleObject_emptyStub();
}

/* battleObject_perFrameUpdate_8142248: no arguments; r4-r9 and r12 are kept as they were.
 * r0 and the flags are clobbered. */
Next battleObject_perFrameUpdate_8142248(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    battleObject_perFrameUpdate();
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}
