/*
 * dat23.c: readable functions of bn6f dat23.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_8089E28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r7; } call_ow_restorePlayerSpriteAfterBeastOut_result_sub_8089E28;
/* register form: generated wrapper: ow_restorePlayerSpriteAfterBeastOut has no typed C interface yet */
static inline call_ow_restorePlayerSpriteAfterBeastOut_result_sub_8089E28 call_ow_restorePlayerSpriteAfterBeastOut_sub_8089E28(void) {
    GUEST_CALL(ow_restorePlayerSpriteAfterBeastOut);
    return (call_ow_restorePlayerSpriteAfterBeastOut_result_sub_8089E28){ R2, R7 };
}

void reset_struct2000aa0_state(void);
/* generated wrapper: resetStruct2000aa0State_809E3B2 calls its typed function reset_struct2000aa0_state directly (C values, no guest registers) */
static inline void call_resetStruct2000aa0State_809E3B2_sub_8089E28(void) {
    reset_struct2000aa0_state();
}

typedef struct { u32 r4, r5; } call_reqBBS_clearFlag_8140A0C_result_sub_8089E28;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result_sub_8089E28 call_reqBBS_clearFlag_8140A0C_sub_8089E28(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result_sub_8089E28){ R4, R5 };
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Finish the Beast Out teardown: restore the player sprite, reset the per-battle
 * state, clear the request flag, then clear EVENT_701 (movflag: r0 = 7, r1 = 1).
 * Returns 0, matching the original's final "mov r0, #0". */
static u32 finish_beast_out(void) {
    call_ow_restorePlayerSpriteAfterBeastOut_sub_8089E28();
    call_resetStruct2000aa0State_809E3B2_sub_8089E28();
    call_reqBBS_clearFlag_8140A0C_sub_8089E28();
    call_ClearEventFlagFromImmediate(7, 1);
    return 0;
}

/* sub_8089E28(r10) -> r0 = 0, flags N/Z set from r0 (C and V are left by the last callee) */
Next sub_8089E28(void) {
    R0 = finish_beast_out();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── dispatch_8089E90 ── */
/* Offsets used to find the overworld player object from the toolkit. */
#define TOOLKIT_GAME_STATE_PTR     0x3C
#define GAME_STATE_PLAYER_OBJ_PTR  0x18

/* register form: the state handler is reached through a jump table and takes its
 * context in r5 (controller), r6 (player object) and r7 (controller's word at +4).
 * r1 still holds the table address on entry, as in the original. The handler may
 * change r4-r7, which this function's callers expect to be preserved. */
static u32 call_state_handler(u32 handler, u32 table, u32 controller,
                              u32 player_object, u32 context) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = table;
    R5 = controller;
    R6 = player_object;
    R7 = context;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return R0;
}

/* Run the handler for the controller's current state (its first byte) and
 * return the handler's result. */
static u32 run_controller_state(Rec_run_controller_state_controller *controller, Toolkit *toolkit) {
    u32 context = controller->unk_04;
    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;
    u32 state = controller->unk_00;
    u32 handler = cutsceneControllerStateHandlers_8089EB0[state];

    return call_state_handler(handler, A_cutsceneControllerStateHandlers_8089EB0, (u32)(uintptr_t)controller,
                              (uintptr_t)player_object, context);
}

/* dispatch_8089E90(r5 = controller, r10 = toolkit) -> Z/N from the handler's result */
Next dispatch_8089E90(void) {
    u32 result = run_controller_state(G(Rec_run_controller_state_controller, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── ow_faceBbsEncounterStartBattle_8089EBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_ReadOWPlayerObjectCoords_result;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result){ R0, R1 };
}

typedef struct { u32 r0; } call_calcAngle_800117C_result;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result call_calcAngle_800117C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result){ R0 };
}

typedef struct { u32 r0; } call_calc_hypotFixed12_result;
/* register form: generated wrapper: calc_hypotFixed12 has no typed C interface yet */
static inline call_calc_hypotFixed12_result call_calc_hypotFixed12(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calc_hypotFixed12);
    return (call_calc_hypotFixed12_result){ R0 };
}

typedef struct { u32 r5; } call_ow_applyBeastOutForm_result;
/* register form: generated wrapper: ow_applyBeastOutForm has no typed C interface yet */
static inline call_ow_applyBeastOutForm_result call_ow_applyBeastOutForm(void) {
    GUEST_CALL(ow_applyBeastOutForm);
    return (call_ow_applyBeastOutForm_result){ R5 };
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

u32 find_enemy_index_for_map_group(void);
/* generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 calls its typed function find_enemy_index_for_map_group directly (C values, no guest registers) */
static inline u32 call_battle_getEnemyIndexFromMapGroup_8142080(void) {
    return find_enemy_index_for_map_group();
}

typedef struct { u32 r5; } call_req_setFourParams_result;
/* register form: generated wrapper: req_setFourParams has no typed C interface yet */
static inline call_req_setFourParams_result call_req_setFourParams(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(req_setFourParams);
    return (call_req_setFourParams_result){ R5 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SOUND_BBS_ENCOUNTER  0x19B  /* 0x9C + 0xFF */

/* One 16-byte entry per enemy group: the four parameters passed to req_setFourParams. */
#define ENCOUNTER_PARAMS_ENTRY_SIZE 16

/* Turn the object toward the player and record the distance to it. Then start the
 * BBS encounter battle for the current map group and play its sound.
 * object: the overworld object (r5).
 * target: the struct holding the reference coordinates (r7, x at +0xC, y at +0x10).
 * Returns 1. */
static u32 start_bbs_encounter(Rec_start_bbs_encounter_object *object, OverworldMapObject *target) {
    call_ReadOWPlayerObjectCoords_result player = call_ReadOWPlayerObjectCoords();
    u32 dx = player.r0 - (u32)(u32)target->X;
    u32 dy = player.r1 - (u32)(u32)target->Y;

    /* Facing angle toward the player */
    object->unk_01 = call_calcAngle_800117C(dx, dy).r0;

    /* Distance to the player, scaled down */
    s32 distance = (s32)call_calc_hypotFixed12(dx, dy).r0 >> 13;
    object->unk_18 = distance;

    call_ow_applyBeastOutForm();
    call_reqBBS_setFlag_e17b0f7_8140A00();

    /* Look up the four battle parameters for this map group's enemy */
    u32 enemyIndex = call_battle_getEnemyIndexFromMapGroup_8142080();
    const Rec_bbsEncounterParamsTable_8089F10 *entry = &bbsEncounterParamsTable_8089F10[enemyIndex];
    u32 param0 = entry->unk_00;
    u32 param1 = entry->unk_04;
    u32 param2 = entry->unk_08;
    u32 param3 = entry->unk_0C;
    call_req_setFourParams(param0, param1, param2, param3);

    /* r2 still holds the third parameter when the sound is played */
    call_PlaySoundEffect(SOUND_BBS_ENCOUNTER, param2);

    object->unk_00 = 1;
    return 1;
}

/* ow_faceBbsEncounterStartBattle_8089EBC(r5 = object, r7 = target) -> r0 = 1 */
Next ow_faceBbsEncounterStartBattle_8089EBC(void) {
    R0 = start_bbs_encounter(G(Rec_start_bbs_encounter_object, R5), G(OverworldMapObject, R7));
    RETURN_TO_CALLER();
}

/* ── cutscene_stepPlayerSpinUntilTarget_8089F40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battle_getShiftedEnemyTableByte_81420B0_result;
/* register form: generated wrapper: battle_getShiftedEnemyTableByte_81420B0 has no typed C interface yet */
static inline call_battle_getShiftedEnemyTableByte_81420B0_result call_battle_getShiftedEnemyTableByte_81420B0(void) {
    GUEST_CALL(battle_getShiftedEnemyTableByte_81420B0);
    return (call_battle_getShiftedEnemyTableByte_81420B0_result){ R0, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r4; Rec_step_until_enemy_table_value_state *r5; } call_sub_8089F70_result;
/* register form: generated wrapper: cutscene_spinPlayerAroundCenterStep_8089F70 has no typed C interface yet */
static inline call_sub_8089F70_result call_sub_8089F70(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(cutscene_spinPlayerAroundCenterStep_8089F70);
    return (call_sub_8089F70_result){ R0, R2, R3, R4, G(Rec_step_until_enemy_table_value_state, R5) };
}

/* Run one step of the sequence: call cutscene_spinPlayerAroundCenterStep_8089F70, count the step, and once its
 * result reaches the value from the shifted enemy table, move the state on to 2.
 * Returns the new step count. */
static u32 step_until_enemy_table_value(void) {
    /* The table lookup also hands back the r5/r7 context that cutscene_spinPlayerAroundCenterStep_8089F70 works on. */
    call_battle_getShiftedEnemyTableByte_81420B0_result lookup =
        call_battle_getShiftedEnemyTableByte_81420B0();
    u32 target = lookup.r0;

    call_sub_8089F70_result step = call_sub_8089F70(lookup.r5, lookup.r7);
    Rec_step_until_enemy_table_value_state *state = step.r5;                      /* address of the sequence's state block */

    u32 step_count = (u32)state->unk_18 + 1;
    state->unk_18 = step_count;

    if (step.r0 == target)
        state->unk_00 = 2;                        /* target reached: advance the state */

    return step_count;
}

/* cutscene_stepPlayerSpinUntilTarget_8089F40() -> r0 = 1, r1 = step count; r2 and r3 are as cutscene_spinPlayerAroundCenterStep_8089F70 leaves them */
Next cutscene_stepPlayerSpinUntilTarget_8089F40(void) {
    R1 = step_until_enemy_table_value();
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── cutscene_setWarpTriggerFromEntry_8089F5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_ow_setWarpTrigger_result;
/* register form: generated wrapper: ow_setWarpTrigger has no typed C interface yet */
static inline call_ow_setWarpTrigger_result call_ow_setWarpTrigger(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(ow_setWarpTrigger);
    return (call_ow_setWarpTrigger_result){ R1 };
}

/* Register the warp trigger described by this overworld script/object entry.
 * The entry holds the trigger's parameters at +0x0C, +0x10 and +0x14, and a
 * fourth parameter at +0x04. Always returns 0. */
static u32 set_warp_trigger_from_entry(OverworldMapObject *entry) {
    u32 param0 = entry->X;
    u32 param1 = entry->Y;
    u32 param2 = entry->Z;
    u32 param3 = entry->ObjectID;

    call_ow_setWarpTrigger(param0, param1, param2, param3);
    return 0;
}

/* cutscene_setWarpTriggerFromEntry_8089F5E(r7 = entry) -> r0 = 0. r1-r3 are left as ow_setWarpTrigger leaves them. */
Next cutscene_setWarpTriggerFromEntry_8089F5E(void) {
    R0 = set_warp_trigger_from_entry(G(OverworldMapObject, R7));
    RETURN_TO_CALLER();
}

/* ── cutscene_spinPlayerAroundCenterStep_8089F70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_ReadOWPlayerObjectCoords_result_sub_8089F70;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_8089F70 call_ReadOWPlayerObjectCoords_sub_8089F70(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_8089F70){ R2 };
}

/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline void call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result call_SetOWPlayerFacingDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result){ R3 };
}

/* Offsets in the spin state (r5) */
#define SPIN_ANGLE          0x01    /* u8, 256 units per turn */
#define SPIN_RADIUS         0x18    /* u16, in eighths of a table-scaled unit */

/* Offsets of the spin's center point (r7), 16.16 fixed point */
#define CENTER_X            0x0C
#define CENTER_Y            0x10

#define SPIN_ANGLE_STEP     4
#define SPIN_RISE_PER_FRAME 0x8000  /* half a pixel */
#define SPIN_ANIMATION_BASE 0x10    /* first of the 8 directional animations */

/* One frame of the overworld player spiralling around a center point while rising:
 * place the player on the circle, advance the angle and turn them to match.
 * Returns the player's new Z coordinate. */
static u32 spin_player_around_center(Rec_spin_player_around_center_spin *spin, OverworldMapObject *center) {
    u32 z = call_ReadOWPlayerObjectCoords_sub_8089F70().r2;

    u32 angle = spin->unk_01;
    spin->unk_01 = angle - SPIN_ANGLE_STEP;

    /* The position uses the angle from before this frame's step */
    s32 sine = (s16)math_sinTable[angle];
    u32 x_offset = (spin->unk_18 >> 3) * sine;
    s32 cosine = math_cosTable[angle];
    u32 y_offset = (spin->unk_18 >> 3) * cosine;

    u32 x = (x_offset << 8) + center->X;
    u32 y = (y_offset << 8) + center->Y;
    z += SPIN_RISE_PER_FRAME;
    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(x, y, z);

    /* The facing direction (0-7) follows the updated angle, in the opposite sense */
    u32 new_angle = spin->unk_01;
    u32 direction = (~(new_angle >> 5) - 2) & 7;
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(SPIN_ANIMATION_BASE + direction);
    call_SetOWPlayerFacingDirection(direction);

    return z;
}

/* cutscene_spinPlayerAroundCenterStep_8089F70(r5 = spin state, r7 = center point) -> r0 = new player Z */
Next cutscene_spinPlayerAroundCenterStep_8089F70(void) {
    R0 = spin_player_around_center(G(Rec_spin_player_around_center_spin, R5), G(OverworldMapObject, R7));
    RETURN_TO_CALLER();
}

/* ── dispatch_808A028 ── */
/* Calls one state handler of the 0x808A048 table. Register form: the handler
 * takes its context in r1 (table base), r5 (object), r6 and r7 rather than as
 * normal arguments. Like the original's push/pop, this saves r4-r7 around the
 * call so they come back unchanged. r1-r3 and r8-r12 keep whatever the
 * handler leaves in them. Returns the handler's r0. */
static u32 run_state_handler(u32 handler, u32 table, u32 object,
                             u32 game_state_data, u32 object_data) {
    /* register form: the handler reads r1/r5/r6/r7 directly; r4-r7 are restored as by pop */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = table;
    R5 = object;
    R6 = game_state_data;
    R7 = object_data;
    GUEST_CALL_ADDR(handler);
    u32 result = R0;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return result;
}

/* Run the handler for the object's current state (the byte at offset 0 of
 * the object). The handler gets the object's data pointer (offset 4) in r7
 * and the pointer at [[toolkit + 0x3C] + 0x18] in r6.
 * Returns the handler's result; the caller tests it for zero. */
static u32 dispatch_object_state(Rec_dispatch_object_state_object_3 *object, Toolkit *toolkit) {
    u32 object_data     = object->unk_04;
    u32 game_state_data = (uintptr_t)toolkit->GameStatePtr->OverworldPlayerObjectPtr;
    u8  state           = object->unk_00;
    u32 handler         = off_808A048[state];

    return run_state_handler(handler, A_off_808A048, (u32)(uintptr_t)object,
                             game_state_data, object_data);
}

/* dispatch_808A028(r5 = object, r10 = toolkit) -> NZ from the handler's r0 */
Next dispatch_808A028(void) {
    u32 result = dispatch_object_state(G(Rec_dispatch_object_state_object_3, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── cutsceneObject_aimAtOWPlayer_808A054 ── */
typedef struct {
    u32 x, y;
} call_ReadOWPlayerObjectCoords_result_sub_808A054;

/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_808A054 call_ReadOWPlayerObjectCoords_sub_808A054(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_808A054){ R0, R1 };
}

typedef struct {
    u32 angle;
} call_calcAngle_800117C_result_sub_808A054;

/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result_sub_808A054 call_calcAngle_800117C_sub_808A054(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result_sub_808A054){ R0 };
}

typedef struct {
    u32 length, scratch, soundArg, remainder;
} call_calc_hypotFixed12_result_sub_808A054;

/* register form: generated wrapper: calc_hypotFixed12 has no typed C interface yet */
static inline call_calc_hypotFixed12_result_sub_808A054 call_calc_hypotFixed12_sub_808A054(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calc_hypotFixed12);
    return (call_calc_hypotFixed12_result_sub_808A054){ R0, R1, R2, R3 };
}

typedef struct {
    u32 soundScratch, soundArg, engineScratch, object, toolkit;
    bool carry, overflow;
} call_PlaySoundEffect_result_sub_808A054;

/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_808A054 call_PlaySoundEffect_sub_808A054(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_808A054){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define AIM_SOUND_EFFECT 0x19C

/* Aim the cutscene object at the overworld player. */
static u32 aim_at_ow_player(u8 *initialized, u8 *heading, u16 *scaledDistance,
                            const u32 *originX, const u32 *originY) {
    call_ReadOWPlayerObjectCoords_result_sub_808A054 player =
        call_ReadOWPlayerObjectCoords_sub_808A054();

    u32 dx = player.x - *originX;
    u32 dy = player.y - *originY;

    *heading = call_calcAngle_800117C_sub_808A054(dx, dy).angle;

    /* Store half the distance in whole world units. */
    call_calc_hypotFixed12_result_sub_808A054 distance =
        call_calc_hypotFixed12_sub_808A054(dx, dy);
    *scaledDistance = (s32)distance.length >> 13;

    call_PlaySoundEffect_sub_808A054(AIM_SOUND_EFFECT, distance.soundArg);

    *initialized = 1;
    return 1;
}

Next cutsceneObject_aimAtOWPlayer_808A054(void) {
    R0 = aim_at_ow_player(G(u8, R5), G(u8, R5 + 1), G(u16, R5 + 0x18),
                          G(u32, R7 + 0x0C), G(u32, R7 + 0x10));
    RETURN_TO_CALLER();
}

/* ── cutsceneObject_tickStepAndCountdown_808A084 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5; } call_sub_808A0BE_result;
/* register form: generated wrapper: owPlayer_orbitAroundAnchor_808A0BE has no typed C interface yet */
static inline call_sub_808A0BE_result call_sub_808A0BE(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(owPlayer_orbitAroundAnchor_808A0BE);
    return (call_sub_808A0BE_result){ R0, R2, R3, R4, R5 };
}

/* Result of one update step: r0 is always 1, r1 is the decremented timer value. */
typedef struct {
    u32 status;
    u32 timer_minus_one;
} update_result;

/* Run the step routine, count down the halfword timer at +0x18 (stopping at 0),
 * and once the step result reaches the target at [r7+0x14] with the timer
 * expired, switch the object's state byte to 2. Always reports 1. */
static update_result update_countdown_state(Rec_orbit_player_around_anchor_orbitObj *object, OverworldMapObject *params) {
    update_result result;
    u32 target = params->Z;
    u32 step_value = call_sub_808A0BE((u32)(uintptr_t)object, (uintptr_t)params).r0;

    u32 timer = object->unk_18;
    u32 decremented = timer - 1;
    if (timer != 0)
        object->unk_18 = decremented;

    if (step_value == target && object->unk_18 == 0)
        object->unk_00 = 2;

    result.status = 1;
    result.timer_minus_one = decremented;
    return result;
}

/* cutsceneObject_tickStepAndCountdown_808A084(r5 = object, r7 = params) -> r0 = 1, r1 = timer - 1 */
Next cutsceneObject_tickStepAndCountdown_808A084(void) {
    update_result res = update_countdown_state(G(Rec_orbit_player_around_anchor_orbitObj, R5), G(OverworldMapObject, R7));
    R0 = res.status;
    R1 = res.timer_minus_one;
    RETURN_TO_CALLER();
}

/* ── ow_restorePlayerToNormal_808A0A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r7; } call_ow_restorePlayerSpriteAfterBeastOut_result;
/* register form: generated wrapper: ow_restorePlayerSpriteAfterBeastOut has no typed C interface yet */
static inline call_ow_restorePlayerSpriteAfterBeastOut_result call_ow_restorePlayerSpriteAfterBeastOut(void) {
    GUEST_CALL(ow_restorePlayerSpriteAfterBeastOut);
    return (call_ow_restorePlayerSpriteAfterBeastOut_result){ R2, R7 };
}

typedef struct { u32 r4, r5, r6; Rec_restore_overworld_player_record *r7; } call_resetStruct2000aa0State_809E3B2_result;
/* register form: generated wrapper: resetStruct2000aa0State_809E3B2 has no typed C interface yet */
static inline call_resetStruct2000aa0State_809E3B2_result call_resetStruct2000aa0State_809E3B2(void) {
    GUEST_CALL(resetStruct2000aa0State_809E3B2);
    return (call_resetStruct2000aa0State_809E3B2_result){ R4, R5, R6, G(Rec_restore_overworld_player_record, R7) };
}

typedef struct { u32 r1, r4, r5; } call_reqBBS_clearFlag_8140A0C_result;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result call_reqBBS_clearFlag_8140A0C(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result){ R1, R4, R5 };
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result_sub_808A0A6;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result_sub_808A0A6 call_SetOWPlayerFacingDirection_sub_808A0A6(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result_sub_808A0A6){ R3 };
}

/* Put the overworld player back to normal: restore the sprite after Beast Out,
 * reset the associated state, and turn the player to the saved facing direction.
 * Always returns 0. */
static u32 restore_overworld_player(void) {
    call_ow_restorePlayerSpriteAfterBeastOut();

    /* the reset leaves r7 pointing at the record that holds the facing direction */
    Rec_restore_overworld_player_record *record = call_resetStruct2000aa0State_809E3B2().r7;

    call_reqBBS_clearFlag_8140A0C();
    call_SetOWPlayerFacingDirection_sub_808A0A6(record->unk_04);
    return 0;
}

/* ow_restorePlayerToNormal_808A0A6() -> r0 = 0 (r1-r3 are as the callees leave them) */
Next ow_restorePlayerToNormal_808A0A6(void) {
    R0 = restore_overworld_player();
    RETURN_TO_CALLER();
}

/* ── owPlayer_orbitAroundAnchor_808A0BE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_ReadOWPlayerObjectCoords_result_sub_808A0BE;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_808A0BE call_ReadOWPlayerObjectCoords_sub_808A0BE(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_808A0BE){ R2 };
}

/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline void call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_sub_808A0BE(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_808A0BE(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result_sub_808A0BE;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result_sub_808A0BE call_SetOWPlayerFacingDirection_sub_808A0BE(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result_sub_808A0BE){ R3 };
}

/* Orbit the player around a centre point: advance the orbit angle stored in the
 * object, place the player on the circle (radius from the object, centre from
 * the anchor struct), sink the player by 0x8000 when above the anchor height,
 * and turn the player to face along the orbit.
 * Returns the player's new Z coordinate. */
static u32 orbit_player_around_anchor(Rec_orbit_player_around_anchor_orbitObj *orbitObj, OverworldMapObject *anchor) {
    u32 playerZ = call_ReadOWPlayerObjectCoords_sub_808A0BE().r2;

    /* Step the orbit angle backwards by 4 each frame */
    u32 angle = orbitObj->unk_01;
    orbitObj->unk_01 = angle - 4;

    s32 sinValue = (s16)math_sinTable[angle];
    s32 cosValue = math_cosTable[angle];
    u32 radius = orbitObj->unk_18 >> 3;

    u32 x = ((radius * sinValue) << 8) + (u32)(u32)anchor->X;
    u32 y = ((radius * cosValue) << 8) + (u32)(u32)anchor->Y;

    /* Drift down toward the anchor height when the player is above it */
    u32 z = playerZ;
    if ((s32)(u32)anchor->Z < (s32)playerZ)
        z = playerZ - 0x8000;

    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_sub_808A0BE(x, y, z);

    /* Face along the orbit: one of 8 directions derived from the new angle */
    u32 direction = (~(orbitObj->unk_01 >> 5) - 2) & 7;
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_808A0BE(direction);
    call_SetOWPlayerFacingDirection_sub_808A0BE(direction);

    return z;
}

/* owPlayer_orbitAroundAnchor_808A0BE(r5 = orbit object, r7 = anchor struct, r10 = toolkit) -> r0 = new Z */
Next owPlayer_orbitAroundAnchor_808A0BE(void) {
    R0 = orbit_player_around_anchor(G(Rec_orbit_player_around_anchor_orbitObj, R5), G(OverworldMapObject, R7));
    RETURN_TO_CALLER();
}

/* ── sub_808A174 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_link_field18_and_set_event702_field18 *r0; Rec_link_field18_and_set_event702_object *r5; } call_e_getField18Ptr_result;
/* register form: generated wrapper: e_getField18Ptr has no typed C interface yet */
static inline call_e_getField18Ptr_result call_e_getField18Ptr(void) {
    GUEST_CALL(e_getField18Ptr);
    return (call_e_getField18Ptr_result){ G(Rec_link_field18_and_set_event702_field18, R0), G(Rec_link_field18_and_set_event702_object, R5) };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_sub_808A174;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_808A174 call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_808A174){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Links the current object to the field-18 record returned by e_getField18Ptr:
 * stores the record pointer at object+0x34, copies two bytes from the record
 * into the object (+6, +7) and two bytes into the toolkit's sub-struct
 * (+0x16, +0x17), then sets event flag 702. Returns the toolkit sub-struct
 * pointer, which the original leaves in r2. */
static u32 link_field18_and_set_event702(void) {
    /* The callee leaves its own r5 behind, and the original stores through
     * that value, so use the returned r5 as the object pointer. */
    call_e_getField18Ptr_result lookup = call_e_getField18Ptr();
    Rec_link_field18_and_set_event702_field18 *field18 = lookup.r0;
    Rec_link_field18_and_set_event702_object *object = lookup.r5;

    object->unk_34 = (u32)(uintptr_t)field18;

    object->unk_06 = field18->unk_10;
    object->unk_07 = field18->unk_11;

    /* Toolkit field at 0x3C points to a sub-struct that also receives two bytes. */
    GameState *toolkit_sub = eToolkit.GameStatePtr;
    toolkit_sub->EnterMapFadeParam1 = field18->unk_12;
    toolkit_sub->EnterMapFadeParam2 = field18->unk_13;

    /* EVENT_702: flag group 7, bit 2. */
    call_SetEventFlagFromImmediate(7, 2);

    return (u32)(uintptr_t)toolkit_sub;
}

/* sub_808A174: returns 0 (r0). r2 is the toolkit sub-struct pointer the
 * original leaves behind. Flags N/Z come from the result 0; C and V are left
 * by the SetEventFlagFromImmediate call. */
Next sub_808A174(void) {
    R2 = link_field18_and_set_event702();
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sub_808A19C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_enemy_flag_range(void);
/* generated wrapper: battle_clearEnemyFlagRange_8142102 calls its typed function clear_enemy_flag_range directly (C values, no guest registers) */
static inline void call_battle_clearEnemyFlagRange_8142102(void) {
    clear_enemy_flag_range();
}

u32 find_enemy_index_for_map_group(void);
/* generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 calls its typed function find_enemy_index_for_map_group directly (C values, no guest registers) */
static inline u32 call_battle_getEnemyIndexFromMapGroup_8142080_sub_808A19C(void) {
    return find_enemy_index_for_map_group();
}

/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline void call_ClearEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
}

typedef struct { u32 r3; } call_ClearEventFlagFromImmediate_result_sub_808A19C;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_sub_808A19C call_ClearEventFlagFromImmediate_sub_808A19C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_sub_808A19C){ R3 };
}

void run_both_steps(void);
/* generated wrapper: sub_814189A calls its typed function run_both_steps directly (C values, no guest registers) */
static inline void call_sub_814189A(void) {
    run_both_steps();
}

/* Clears the event flags for the current enemy group and the two fixed flags (0x677, 0x678).
 * Returns 0, as the original's final `mov r0, #0` does. */
static u32 clear_enemy_event_flags(void) {
    call_battle_clearEnemyFlagRange_8142102();

    /* Look up the flag for the current enemy index in the table at byte_808A1D0 (halfword entries). */
    u32 enemy_index = call_battle_getEnemyIndexFromMapGroup_8142080_sub_808A19C();
    u16 table_flag = byte_808A1D0[enemy_index];
    call_ClearEventFlag(table_flag);

    /* movflag EVENT_677 and EVENT_678: group 6, flags 0x77 and 0x78. */
    call_ClearEventFlagFromImmediate_sub_808A19C(6, 0x77);
    call_ClearEventFlagFromImmediate_sub_808A19C(6, 0x78);

    call_sub_814189A();
    return 0;
}

/* sub_808A19C: clears the enemy event flags. Returns r0 = 0; the original's final
 * flag-setting instruction is `mov r0, #0`, so N and Z come from that result. */
Next sub_808A19C(void) {
    R0 = clear_enemy_event_flags();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_storeTableEntryInObject_808B9A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_getIndexed20ByteTableEntry_80355DE_result;
/* register form: generated wrapper: getIndexed20ByteTableEntry_80355DE has no typed C interface yet */
static inline call_getIndexed20ByteTableEntry_80355DE_result call_getIndexed20ByteTableEntry_80355DE(u32 r0) {
    R0 = r0;
    GUEST_CALL(getIndexed20ByteTableEntry_80355DE);
    return (call_getIndexed20ByteTableEntry_80355DE_result){ R0, R1, R2 };
}

/* Index of the 20-byte table entry this routine selects. */
#define SELECTED_ENTRY_INDEX 0xD
/* Field of the r5 object that holds the selected entry. */
#define OBJECT_ENTRY_FIELD 0x34

/* Look up the table entry and remember it in the object.
 * Always returns 0, which callers test through the flags. */
static u32 select_table_entry(CutsceneState *object) {
    u32 entry = call_getIndexed20ByteTableEntry_80355DE(SELECTED_ENTRY_INDEX).r0;
    object->DefaultScriptTable = entry;
    return 0;
}

/* cutscene_storeTableEntryInObject_808B9A0(r5 = object) -> flags of 0; r1, r2 are left as the lookup set them */
Next cutscene_storeTableEntryInObject_808B9A0(void) {
    u32 result = select_table_entry(G(CutsceneState, R5));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}
