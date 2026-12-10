/*
 * dat23.c: readable functions of bn6f dat23.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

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
static u32 run_controller_state(u32 controller, u32 toolkit) {
    u32 context = LD32(controller + 4);
    u32 game_state = LD32(toolkit + TOOLKIT_GAME_STATE_PTR);
    u32 player_object = LD32(game_state + GAME_STATE_PLAYER_OBJ_PTR);
    u32 state = LD8(controller);
    u32 handler = LD32(A_cutsceneControllerStateHandlers_8089EB0 + state * 4);

    return call_state_handler(handler, A_cutsceneControllerStateHandlers_8089EB0, controller,
                              player_object, context);
}

/* dispatch_8089E90(r5 = controller, r10 = toolkit) -> Z/N from the handler's result */
Next dispatch_8089E90(void) {
    u32 result = run_controller_state(R5, R10);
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

typedef struct { u32 r1, r3; bool c, v; } call_reqBBS_setFlag_e17b0f7_8140A00_result;
/* register form: generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 has no typed C interface yet */
static inline call_reqBBS_setFlag_e17b0f7_8140A00_result call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    GUEST_CALL(reqBBS_setFlag_e17b0f7_8140A00);
    return (call_reqBBS_setFlag_e17b0f7_8140A00_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r4, r5; } call_battle_getEnemyIndexFromMapGroup_8142080_result;
/* register form: generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 has no typed C interface yet */
static inline call_battle_getEnemyIndexFromMapGroup_8142080_result call_battle_getEnemyIndexFromMapGroup_8142080(void) {
    GUEST_CALL(battle_getEnemyIndexFromMapGroup_8142080);
    return (call_battle_getEnemyIndexFromMapGroup_8142080_result){ R0, R4, R5 };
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
static u32 start_bbs_encounter(u32 object, u32 target) {
    call_ReadOWPlayerObjectCoords_result player = call_ReadOWPlayerObjectCoords();
    u32 dx = player.r0 - LD32(target + 0xC);
    u32 dy = player.r1 - LD32(target + 0x10);

    /* Facing angle toward the player */
    ST8(object + 1, call_calcAngle_800117C(dx, dy).r0);

    /* Distance to the player, scaled down */
    s32 distance = (s32)call_calc_hypotFixed12(dx, dy).r0 >> 13;
    ST16(object + 0x18, (u32)distance);

    call_ow_applyBeastOutForm();
    call_reqBBS_setFlag_e17b0f7_8140A00();

    /* Look up the four battle parameters for this map group's enemy */
    u32 enemyIndex = call_battle_getEnemyIndexFromMapGroup_8142080().r0;
    u32 entry = A_bbsEncounterParamsTable_8089F10 + enemyIndex * ENCOUNTER_PARAMS_ENTRY_SIZE;
    u32 param0 = LD32(entry);
    u32 param1 = LD32(entry + 4);
    u32 param2 = LD32(entry + 8);
    u32 param3 = LD32(entry + 0xC);
    call_req_setFourParams(param0, param1, param2, param3);

    /* r2 still holds the third parameter when the sound is played */
    call_PlaySoundEffect(SOUND_BBS_ENCOUNTER, param2);

    ST8(object + 0, 1);
    return 1;
}

/* ow_faceBbsEncounterStartBattle_8089EBC(r5 = object, r7 = target) -> r0 = 1 */
Next ow_faceBbsEncounterStartBattle_8089EBC(void) {
    R0 = start_bbs_encounter(R5, R7);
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

typedef struct { u32 r0, r2, r3, r4, r5; } call_sub_8089F70_result;
/* register form: generated wrapper: sub_8089F70 has no typed C interface yet */
static inline call_sub_8089F70_result call_sub_8089F70(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_8089F70);
    return (call_sub_8089F70_result){ R0, R2, R3, R4, R5 };
}

/* Run one step of the sequence: call sub_8089F70, count the step, and once its
 * result reaches the value from the shifted enemy table, move the state on to 2.
 * Returns the new step count. */
static u32 step_until_enemy_table_value(void) {
    /* The table lookup also hands back the r5/r7 context that sub_8089F70 works on. */
    call_battle_getShiftedEnemyTableByte_81420B0_result lookup =
        call_battle_getShiftedEnemyTableByte_81420B0();
    u32 target = lookup.r0;

    call_sub_8089F70_result step = call_sub_8089F70(lookup.r5, lookup.r7);
    u32 state = step.r5;                      /* address of the sequence's state block */

    u32 step_count = LD16(state + 0x18) + 1;
    ST16(state + 0x18, step_count);

    if (step.r0 == target)
        ST8(state, 2);                        /* target reached: advance the state */

    return step_count;
}

/* cutscene_stepPlayerSpinUntilTarget_8089F40() -> r0 = 1, r1 = step count; r2 and r3 are as sub_8089F70 leaves them */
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
static u32 set_warp_trigger_from_entry(u32 entry) {
    u32 param0 = LD32(entry + 0xC);
    u32 param1 = LD32(entry + 0x10);
    u32 param2 = LD32(entry + 0x14);
    u32 param3 = LD32(entry + 0x4);

    call_ow_setWarpTrigger(param0, param1, param2, param3);
    return 0;
}

/* cutscene_setWarpTriggerFromEntry_8089F5E(r7 = entry) -> r0 = 0. r1-r3 are left as ow_setWarpTrigger leaves them. */
Next cutscene_setWarpTriggerFromEntry_8089F5E(void) {
    R0 = set_warp_trigger_from_entry(R7);
    RETURN_TO_CALLER();
}

/* ── sub_8089F70 ── */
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

typedef struct { u32 r1; } call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result;
/* register form: generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c has no typed C interface yet */
static inline call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 r0) {
    R0 = r0;
    GUEST_CALL(owPlayer_setS200ace0_fixedAnimationSelect_809e13c);
    return (call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result){ R1 };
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
static u32 spin_player_around_center(u32 spin, u32 center) {
    u32 z = call_ReadOWPlayerObjectCoords_sub_8089F70().r2;

    u32 angle = LD8(spin + SPIN_ANGLE);
    ST8(spin + SPIN_ANGLE, angle - SPIN_ANGLE_STEP);

    /* The position uses the angle from before this frame's step */
    s32 sine = LDS16(A_math_sinTable + angle * 2);
    u32 x_offset = (u32)(LD16(spin + SPIN_RADIUS) >> 3) * (u32)sine;
    s32 cosine = LDS16(A_math_cosTable + angle * 2);
    u32 y_offset = (u32)(LD16(spin + SPIN_RADIUS) >> 3) * (u32)cosine;

    u32 x = (x_offset << 8) + LD32(center + CENTER_X);
    u32 y = (y_offset << 8) + LD32(center + CENTER_Y);
    z += SPIN_RISE_PER_FRAME;
    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(x, y, z);

    /* The facing direction (0-7) follows the updated angle, in the opposite sense */
    u32 new_angle = LD8(spin + SPIN_ANGLE);
    u32 direction = (~(new_angle >> 5) - 2) & 7;
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(SPIN_ANIMATION_BASE + direction);
    call_SetOWPlayerFacingDirection(direction);

    return z;
}

/* sub_8089F70(r5 = spin state, r7 = center point) -> r0 = new player Z */
Next sub_8089F70(void) {
    R0 = spin_player_around_center(R5, R7);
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
static u32 dispatch_object_state(u32 object, u32 toolkit) {
    u32 object_data     = LD32(object + 4);
    u32 game_state_data = LD32(LD32(toolkit + 0x3C) + 0x18);
    u8  state           = LD8(object);
    u32 handler         = LD32(A_off_808A048 + (u32)state * 4);

    return run_state_handler(handler, A_off_808A048, object,
                             game_state_data, object_data);
}

/* dispatch_808A028(r5 = object, r10 = toolkit) -> NZ from the handler's r0 */
Next dispatch_808A028(void) {
    u32 result = dispatch_object_state(R5, R10);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── cutsceneObject_aimAtOWPlayer_808A054 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_ReadOWPlayerObjectCoords_result_sub_808A054;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_808A054 call_ReadOWPlayerObjectCoords_sub_808A054(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_808A054){ R0, R1 };
}

typedef struct { u32 r0; } call_calcAngle_800117C_result_sub_808A054;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result_sub_808A054 call_calcAngle_800117C_sub_808A054(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result_sub_808A054){ R0 };
}

typedef struct { u32 r0, r1, r2, r3; } call_calc_hypotFixed12_result_sub_808A054;
/* register form: generated wrapper: calc_hypotFixed12 has no typed C interface yet */
static inline call_calc_hypotFixed12_result_sub_808A054 call_calc_hypotFixed12_sub_808A054(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calc_hypotFixed12);
    return (call_calc_hypotFixed12_result_sub_808A054){ R0, R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_sub_808A054;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_808A054 call_PlaySoundEffect_sub_808A054(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_808A054){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the moving effect's state block (r5) */
#define AIM_STATE        0x00    /* u8: 1 once the aim has been set up */
#define AIM_ANGLE        0x01    /* u8: heading toward the player */
#define AIM_DISTANCE     0x18    /* u16: scaled distance to the player */

/* Position fields of the origin object (r7) */
#define ORIGIN_X         0x0C
#define ORIGIN_Y         0x10

#define AIM_SOUND_EFFECT 0x19C

/* Aim from the origin object toward the overworld player: record the heading
 * and distance, play a sound effect and mark the aim as set up. Returns 1. */
static u32 aim_at_ow_player(u32 state, u32 origin) {
    call_ReadOWPlayerObjectCoords_result_sub_808A054 player = call_ReadOWPlayerObjectCoords_sub_808A054();
    u32 dx = player.r0 - LD32(origin + ORIGIN_X);
    u32 dy = player.r1 - LD32(origin + ORIGIN_Y);

    ST8(state + AIM_ANGLE, call_calcAngle_800117C_sub_808A054(dx, dy).r0);

    call_calc_hypotFixed12_result_sub_808A054 distance = call_calc_hypotFixed12_sub_808A054(dx, dy);
    ST16(state + AIM_DISTANCE, (u32)((s32)distance.r0 >> 13));

    /* PlaySoundEffect also takes r2, still holding what the distance routine left there */
    call_PlaySoundEffect_sub_808A054(AIM_SOUND_EFFECT, distance.r2);

    ST8(state + AIM_STATE, 1);
    return 1;
}

/* cutsceneObject_aimAtOWPlayer_808A054(r5 = aim state, r7 = origin object) -> r0 = 1; r1-r3 as left by PlaySoundEffect */
Next cutsceneObject_aimAtOWPlayer_808A054(void) {
    R0 = aim_at_ow_player(R5, R7);
    RETURN_TO_CALLER();
}

/* ── sub_808A084 ── */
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
static update_result update_countdown_state(u32 object, u32 params) {
    update_result result;
    u32 target = LD32(params + 0x14);
    u32 step_value = call_sub_808A0BE(object, params).r0;

    u32 timer = LD16(object + 0x18);
    u32 decremented = timer - 1;
    if (timer != 0)
        ST16(object + 0x18, decremented);

    if (step_value == target && LD16(object + 0x18) == 0)
        ST8(object + 0x0, 2);

    result.status = 1;
    result.timer_minus_one = decremented;
    return result;
}

/* sub_808A084(r5 = object, r7 = params) -> r0 = 1, r1 = timer - 1 */
Next sub_808A084(void) {
    update_result res = update_countdown_state(R5, R7);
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

typedef struct { u32 r4, r5, r6, r7; } call_resetStruct2000aa0State_809E3B2_result;
/* register form: generated wrapper: resetStruct2000aa0State_809E3B2 has no typed C interface yet */
static inline call_resetStruct2000aa0State_809E3B2_result call_resetStruct2000aa0State_809E3B2(void) {
    GUEST_CALL(resetStruct2000aa0State_809E3B2);
    return (call_resetStruct2000aa0State_809E3B2_result){ R4, R5, R6, R7 };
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
    u32 record = call_resetStruct2000aa0State_809E3B2().r7;

    call_reqBBS_clearFlag_8140A0C();
    call_SetOWPlayerFacingDirection_sub_808A0A6(LD8(record + 4));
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

typedef struct { u32 r1; } call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result_sub_808A0BE;
/* register form: generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c has no typed C interface yet */
static inline call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result_sub_808A0BE call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_808A0BE(u32 r0) {
    R0 = r0;
    GUEST_CALL(owPlayer_setS200ace0_fixedAnimationSelect_809e13c);
    return (call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result_sub_808A0BE){ R1 };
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
static u32 orbit_player_around_anchor(u32 orbitObj, u32 anchor) {
    u32 playerZ = call_ReadOWPlayerObjectCoords_sub_808A0BE().r2;

    /* Step the orbit angle backwards by 4 each frame */
    u32 angle = LD8(orbitObj + 1);
    ST8(orbitObj + 1, angle - 4);

    s32 sinValue = LDS16(A_math_sinTable + angle * 2);
    s32 cosValue = LDS16(A_math_cosTable + angle * 2);
    u32 radius = LD16(orbitObj + 0x18) >> 3;

    u32 x = ((radius * (u32)sinValue) << 8) + LD32(anchor + 0xC);
    u32 y = ((radius * (u32)cosValue) << 8) + LD32(anchor + 0x10);

    /* Drift down toward the anchor height when the player is above it */
    u32 z = playerZ;
    if ((s32)LD32(anchor + 0x14) < (s32)playerZ)
        z = playerZ - 0x8000;

    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_sub_808A0BE(x, y, z);

    /* Face along the orbit: one of 8 directions derived from the new angle */
    u32 direction = (~(LD8(orbitObj + 1) >> 5) - 2) & 7;
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_808A0BE(direction);
    call_SetOWPlayerFacingDirection_sub_808A0BE(direction);

    return z;
}

/* owPlayer_orbitAroundAnchor_808A0BE(r5 = orbit object, r7 = anchor struct, r10 = toolkit) -> r0 = new Z */
Next owPlayer_orbitAroundAnchor_808A0BE(void) {
    R0 = orbit_player_around_anchor(R5, R7);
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
static u32 select_table_entry(u32 object) {
    u32 entry = call_getIndexed20ByteTableEntry_80355DE(SELECTED_ENTRY_INDEX).r0;
    ST32(object + OBJECT_ENTRY_FIELD, entry);
    return 0;
}

/* cutscene_storeTableEntryInObject_808B9A0(r5 = object) -> flags of 0; r1, r2 are left as the lookup set them */
Next cutscene_storeTableEntryInObject_808B9A0(void) {
    u32 result = select_table_entry(R5);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}
