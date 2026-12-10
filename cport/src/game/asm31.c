/*
 * asm31.c: readable functions of bn6f asm31.s, up to 0x080C6CE4, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_objInitSpriteAndSpawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r12; } call_sprite_decompressTemp_result_battle_objInitSpriteAndSpawn;
/* register form: generated wrapper: sprite_decompressTemp has no typed C interface yet */
static inline call_sprite_decompressTemp_result_battle_objInitSpriteAndSpawn call_sprite_decompressTemp_battle_objInitSpriteAndSpawn(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_decompressTemp);
    return (call_sprite_decompressTemp_result_battle_objInitSpriteAndSpawn){ R4, R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_objInitSpriteAndSpawn;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_objInitSpriteAndSpawn call_sprite_load_battle_objInitSpriteAndSpawn(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_objInitSpriteAndSpawn){ R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5; } call_sprite_loadAnimationData_result_battle_objInitSpriteAndSpawn;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_objInitSpriteAndSpawn call_sprite_loadAnimationData_battle_objInitSpriteAndSpawn(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_objInitSpriteAndSpawn){ R2, R3, R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow_battle_objInitSpriteAndSpawn(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_objInitSpriteAndSpawn(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2; bool c, v; } call_object_setCoordinatesFromPanels_result_battle_objInitSpriteAndSpawn;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battle_objInitSpriteAndSpawn call_object_setCoordinatesFromPanels_battle_objInitSpriteAndSpawn(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battle_objInitSpriteAndSpawn){ R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_objInitSpriteAndSpawn;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_objInitSpriteAndSpawn call_object_getFlip_battle_objInitSpriteAndSpawn(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_objInitSpriteAndSpawn){ R0 };
}

typedef struct { u32 r2; } call_sprite_setFlip_result_battle_objInitSpriteAndSpawn;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_objInitSpriteAndSpawn call_sprite_setFlip_battle_objInitSpriteAndSpawn(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_objInitSpriteAndSpawn){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battle_objInitSpriteAndSpawn(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline void call_sprite_setColorShader_battle_objInitSpriteAndSpawn(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; bool c, v; } call_spawn_t1_0x47_probablyGeneric_80C468C_result;
/* register form: generated wrapper: spawn_t1_0x47_probablyGeneric_80C468C has no typed C interface yet */
static inline call_spawn_t1_0x47_probablyGeneric_80C468C_result call_spawn_t1_0x47_probablyGeneric_80C468C(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(spawn_t1_0x47_probablyGeneric_80C468C);
    return (call_spawn_t1_0x47_probablyGeneric_80C468C_result){ R0, R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set up the sprite of a newly created battle object, spawn its companion
 * type-1 object (0x47) and move the object to its update state.
 * Returns the new state word (CUR_STATE_UPDATE). */
static u32 init_sprite_and_spawn(u32 obj) {
    /* Load the sprite and start on its first animation */
    call_sprite_decompressTemp_battle_objInitSpriteAndSpawn(8, 0x12);
    call_sprite_load_battle_objInitSpriteAndSpawn(0x80, 8, 0x12, obj);
    call_sprite_loadAnimationData_battle_objInitSpriteAndSpawn(obj);
    call_sprite_hasShadow_battle_objInitSpriteAndSpawn(obj);

    ST8(obj + oBattleObject_CurAnim, 0);
    ST8(obj + oBattleObject_CurAnimCopy, 0);
    call_sprite_setAnimation_battle_objInitSpriteAndSpawn(0, obj);
    call_sprite_loadAnimationData_battle_objInitSpriteAndSpawn(obj);

    /* Place it on the ground of its panel, with the matching facing */
    call_object_setCoordinatesFromPanels_battle_objInitSpriteAndSpawn(obj);
    ST32(obj + oBattleObject_Z, 0);
    u32 flip = call_object_getFlip_battle_objInitSpriteAndSpawn(obj).r0;
    call_sprite_setFlip_battle_objInitSpriteAndSpawn(flip, obj);

    /* Palette is chosen by the object's first parameter */
    u32 palette = LD8(A_byte_80B8294 + LD8(obj + oBattleObject_Param1));
    call_sprite_setPalette_battle_objInitSpriteAndSpawn(palette, obj);
    call_sprite_setColorShader_battle_objInitSpriteAndSpawn(0x7FFF, obj);

    /* r1 still holds the palette table address at this call */
    u32 spawned = call_spawn_t1_0x47_probablyGeneric_80C468C(
        A_byte_80B8294, 0, 0xFF, 0x0D011208, obj).r0;
    ST32(obj + oBattleObject_ExtraVars, spawned);

    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    return CUR_STATE_UPDATE;
}

/* battle_objInitSpriteAndSpawn(r5 = battle object) -> r0 = new state; r4 is preserved */
Next battle_objInitSpriteAndSpawn(void) {
    u32 saved_r4 = R4;
    R0 = init_sprite_and_spawn(R5);
    R4 = saved_r4;          /* the spawn call used r4 as an argument */
    SET_FLAGS_NZ(R0);       /* C and V stay as the spawn call left them */
    RETURN_TO_CALLER();
}

/* ── battle_blinkOutPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_blinkOutPhase;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_blinkOutPhase call_PlaySoundEffect_battle_blinkOutPhase(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_blinkOutPhase){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BLINK_SPRITE_VISIBLE = 0x02,    /* object header flag: sprite is drawn */
    BLINK_COUNTDOWN_START = 0x1F,
    BLINK_SOUND = 0x94,
    BLINK_NEXT_PHASE = 4
};

typedef struct {
    u32 r0;
    u32 cmp_lhs;    /* a CMP of these two yields the C and V flags the phase ends with */
    u32 cmp_rhs;
} BlinkOutResult;

/* Pick CMP operands that produce a given carry/overflow pair. */
static void operands_for_carry_overflow(bool carry, bool overflow, BlinkOutResult *out) {
    if (overflow) {
        out->cmp_lhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        out->cmp_rhs = carry ? 1u : 0xFFFFFFFFu;
    } else {
        out->cmp_lhs = 0;
        out->cmp_rhs = carry ? 0u : 1u;
    }
}

/* Battle object phase: flicker the sprite every other frame while a countdown runs,
 * then leave it visible and move on to the next phase. */
static void blink_out_phase(u32 obj, u32 sound_arg, BlinkOutResult *out) {
    u32 flags, timer, countdown;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        /* First frame: show the sprite, start the countdown and play the sound. */
        flags = LD8(obj + oObjectHeader_Flags);
        ST8(obj + oObjectHeader_Flags, flags | BLINK_SPRITE_VISIBLE);
        ST8(obj + oBattleObject_WobbleOrEffectTimer, BLINK_COUNTDOWN_START);

        call_PlaySoundEffect_result_battle_blinkOutPhase sound = call_PlaySoundEffect_battle_blinkOutPhase(BLINK_SOUND, sound_arg);

        ST16(obj + oBattleObject_Timer, 0);
        ST8(obj + oBattleObject_PhaseInitialized, BLINK_NEXT_PHASE);
        out->r0 = BLINK_NEXT_PHASE;
        operands_for_carry_overflow(sound.c, sound.v, out);
        return;
    }

    /* Visible on even frames, hidden on odd frames. */
    flags = LD8(obj + oObjectHeader_Flags);
    ST8(obj + oObjectHeader_Flags, flags | BLINK_SPRITE_VISIBLE);
    timer = LD16(obj + oBattleObject_Timer) + 1;
    ST16(obj + oBattleObject_Timer, timer);
    if (timer & 1) {
        flags = LD8(obj + oObjectHeader_Flags);
        ST8(obj + oObjectHeader_Flags, flags & ~BLINK_SPRITE_VISIBLE);
    }

    countdown = LD8(obj + oBattleObject_WobbleOrEffectTimer);
    ST8(obj + oBattleObject_WobbleOrEffectTimer, countdown - 2);
    out->cmp_lhs = countdown;
    out->cmp_rhs = 2;

    if ((s32)countdown > 2) {
        out->r0 = countdown - 2;
        return;
    }

    /* Countdown over: leave the sprite visible and advance the phase. */
    flags = LD8(obj + oObjectHeader_Flags);
    ST8(obj + oObjectHeader_Flags, flags | BLINK_SPRITE_VISIBLE);
    ST8(obj + oBattleObject_WobbleOrEffectTimer, 0);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, BLINK_NEXT_PHASE);
    out->r0 = BLINK_NEXT_PHASE;
}

/* battle_blinkOutPhase(r5 = battle object, r2 = passed on to PlaySoundEffect)
 * r1 holds the visibility flag mask throughout; PlaySoundEffect receives it and
 * may replace it, so it is set before the call and not written afterwards. */
Next battle_blinkOutPhase(void) {
    BlinkOutResult result;
    R1 = BLINK_SPRITE_VISIBLE;
    blink_out_phase(R5, R2, &result);
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_findPanelColumnForward ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_findPanelColumnForward;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_findPanelColumnForward call_object_getFrontDirection_battle_findPanelColumnForward(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_findPanelColumnForward){ R0 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result){ R2, R3 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_object_getPanelsInColumnFiltered_result;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result call_object_getPanelsInColumnFiltered(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result){ R0, R4, R5, R6, R7 };
}

enum {
    /* The search stops at the first column with this many matching panels. */
    PANELS_PER_COLUMN = 3,
    /* Value the original returns in r1. */
    FIND_COLUMN_R1_RESULT = 2,
    /* The original's stack depth at the column query: saved registers, panel list and pushed args. */
    FIND_COLUMN_FRAME_SIZE = 32,
    /* Offset of the 8-byte panel list inside that frame. */
    FIND_COLUMN_LIST_OFFSET = 12
};

/* Starting just in front of the object, walk columns in its facing direction
 * until one has all 3 panels passing its alliance's panel filter.
 * Returns that column's X. */
/* register form: object_getPanelsInColumnFiltered writes its panel list to a stack
 * buffer whose guest address is passed in r7, so SP is reserved and r7 restored here. */
static u32 find_panel_column_forward(u32 object) {
    u32 saved_r7 = R7;
    SP -= FIND_COLUMN_FRAME_SIZE;
    u32 panel_list = SP + FIND_COLUMN_LIST_OFFSET;

    u32 direction = call_object_getFrontDirection_battle_findPanelColumnForward(object).r0;
    u32 column = direction + LD8(object + oBattleObject_PanelX);
    call_GetAllianceDependentPanelParamArgs_result filter =
        call_GetAllianceDependentPanelParamArgs(A_byte_80B8494, object);

    while ((s32)call_object_getPanelsInColumnFiltered(column, filter.r2, filter.r3, panel_list).r0
           < PANELS_PER_COLUMN) {
        column += direction;
    }

    SP += FIND_COLUMN_FRAME_SIZE;
    R7 = saved_r7;
    return column;
}

/* battle_findPanelColumnForward(r5 = battle object) -> r0 = column X, r1 = 2 */
Next battle_findPanelColumnForward(void) {
    R0 = find_panel_column_forward(R5);
    R1 = FIND_COLUMN_R1_RESULT;
    RETURN_TO_CALLER();
}

/* ── t1_0x2_80B85E0 ── */
/* Battle object state dispatch (0x080B85E0).
 *
 * The battle object at r5 carries a current state; this routine looks the
 * state up in a small table and tail-calls the matching handler with
 * r0 = state:
 *   0: battleObject_initVisualsFromRelatedObject  - first-time visual setup
 *   1: battleObject_syncVisualStateFromRelatedObject - refresh visuals
 *   2: object_freeMemory                          - release the object
 * Whatever r5, r8-r12 the handler leaves behind are this routine's outputs,
 * and it returns straight to its own caller afterwards. r10 is only a
 * pass-through for the handlers.
 */

/* register form: the handler address is read from the state table in guest
 * memory, so no generated wrapper covers these targets, and the handler's
 * results (r5, r8-r12) must be left in the guest register file because they
 * are this function's own outputs. */
static void call_curstate_handler_t1_0x2_80B85E0(u32 handler, u32 state, u32 object, u32 r10)
{
    R0 = state;   /* handlers are entered with r0 = the object's CurState */
    R1 = handler; /* the original still holds the table entry in r1 here */
    R5 = object;  /* the object pointer the handlers work on */
    R10 = r10;    /* pass-through value for the handlers */
    GUEST_CALL_ADDR(handler);
}

static void run_curstate_handler_t1_0x2_80B85E0(u32 object, u32 r10)
{
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80B85F4 + state);

    call_curstate_handler_t1_0x2_80B85E0(handler, state, object, r10);
}

Next t1_0x2_80B85E0(void)
{
    run_curstate_handler_t1_0x2_80B85E0(R5, R10);
    RETURN_TO_CALLER();
}

/* ── battleObject_initVisualsFromRelatedObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initVisualsFromRelatedObject;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initVisualsFromRelatedObject call_sprite_load_battleObject_initVisualsFromRelatedObject(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initVisualsFromRelatedObject){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initVisualsFromRelatedObject;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initVisualsFromRelatedObject call_sprite_loadAnimationData_battleObject_initVisualsFromRelatedObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initVisualsFromRelatedObject){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_battleObject_initVisualsFromRelatedObject;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battleObject_initVisualsFromRelatedObject call_sprite_noShadow_battleObject_initVisualsFromRelatedObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battleObject_initVisualsFromRelatedObject){ R1 };
}

/* register form: generated wrapper: sprite_getPalette has no typed C interface yet */
static inline u32 call_sprite_getPalette_battleObject_initVisualsFromRelatedObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getPalette);
    return R0;
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initVisualsFromRelatedObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initVisualsFromRelatedObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r5; } call_sprite_update_result_battleObject_initVisualsFromRelatedObject;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_initVisualsFromRelatedObject call_sprite_update_battleObject_initVisualsFromRelatedObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_initVisualsFromRelatedObject){ R5 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battleObject_syncVisualStateFromRelatedObject_80B863A_result;
/* register form: generated wrapper: battleObject_syncVisualStateFromRelatedObject_80B863A has no typed C interface yet.
 * r7 comes back as it was: battleObject_initVisualsFromRelatedObject, whose last call
 * this is, pushes and pops r7 (push {r7,lr} ... pop {r7,pc}) */
static inline call_battleObject_syncVisualStateFromRelatedObject_80B863A_result call_battleObject_syncVisualStateFromRelatedObject_80B863A(u32 r5) {
    u32 saved_r7 = R7;
    R5 = r5;
    GUEST_CALL(battleObject_syncVisualStateFromRelatedObject_80B863A);
    R7 = saved_r7;
    return (call_battleObject_syncVisualStateFromRelatedObject_80B863A_result){ R5, R8, R9, R10, R11, R12 };
}

/* Battle object visual setup from a related object:
 * load the standard battle sprite resource and its animation data, mark the
 * sprite as casting no shadow, copy the related object's palette and current
 * animation over, advance this object's state machine to "update", then let
 * the state-sync helper finish the remaining visuals.
 *
 * The original keeps the battle object pointer in r5 throughout, and several
 * sprite helpers may replace it, so the value is chained through every
 * wrapper that reports r5 back. r10 is untouched here: the sync helper takes
 * it as it was on entry, and the wrapper passes it through unchanged. */

static call_battleObject_syncVisualStateFromRelatedObject_80B863A_result
battleObject_initVisuals(u32 obj)
{
    /* Load the standard battle sprite resource (0x80 x 0x10 at 0x30) plus its
     * animation data, and mark the sprite as casting no shadow. */
    obj = call_sprite_load_battleObject_initVisualsFromRelatedObject(0x80, 0x10, 0x30, obj).r5;
    obj = call_sprite_loadAnimationData_battleObject_initVisualsFromRelatedObject(obj).r5;
    call_sprite_noShadow_battleObject_initVisualsFromRelatedObject(obj);

    /* Copy the palette of the related object onto this object. */
    u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
    u32 palette = call_sprite_getPalette_battleObject_initVisualsFromRelatedObject(related);
    call_sprite_setPalette_battleObject_initVisualsFromRelatedObject(palette, obj);

    /* Mirror the related object's current animation (kept as a value/copy
     * pair on the object) and rebuild the frame data for it. */
    related = LD32(obj + oBattleObject_RelatedObject1Ptr);
    u32 anim = LD8(related + oBattleObject_CurAnim);
    ST16(obj + oBattleObject_CurAnimAndCurAnimCopy, anim);
    call_sprite_setAnimation_battleObject_initVisualsFromRelatedObject(anim, obj);
    obj = call_sprite_loadAnimationData_battleObject_initVisualsFromRelatedObject(obj).r5;
    obj = call_sprite_update_battleObject_initVisualsFromRelatedObject(obj).r5;

    /* Advance the state machine to "update" and hand the visuals over to the
     * state-sync helper, whose register image is this function's result. */
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    return call_battleObject_syncVisualStateFromRelatedObject_80B863A(obj);
}

/* battleObject_initVisualsFromRelatedObject: 080B8600-080B863A THUMB
 * inputs: r5 r10 lr; outputs: r5 r8 r9 r10 r11 r12; preserved: r7 */
Next battleObject_initVisualsFromRelatedObject(void) {
    call_battleObject_syncVisualStateFromRelatedObject_80B863A_result out =
        battleObject_initVisuals(R5);
    R5 = out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_syncVisualStateFromRelatedObject_80B863A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_getColorShader has no typed C interface yet */
static inline u32 call_sprite_getColorShader(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getColorShader);
    return R0;
}

/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline void call_sprite_setColorShader_battleObject_syncVisualStateFromRelatedObject_80B863A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
}

typedef struct { u32 r1; } call_sprite_getFinalPalette_result;
/* register form: generated wrapper: sprite_getFinalPalette has no typed C interface yet */
static inline call_sprite_getFinalPalette_result call_sprite_getFinalPalette(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getFinalPalette);
    return (call_sprite_getFinalPalette_result){ R1 };
}

typedef struct { u32 r0, r2; } call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result;
/* register form: generated wrapper: obj_getSpriteFlag10AndRenderInfoHigh_8002F3E has no typed C interface yet */
static inline call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E(u32 r0) {
    R0 = r0;
    GUEST_CALL(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E);
    return (call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result){ R0, R2 };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_syncVisualStateFromRelatedObject_80B863A;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_syncVisualStateFromRelatedObject_80B863A call_object_getFlip_battleObject_syncVisualStateFromRelatedObject_80B863A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_syncVisualStateFromRelatedObject_80B863A){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_battleObject_syncVisualStateFromRelatedObject_80B863A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r0, r2; } call_sprite_getMosaicScalingParameters_result_battleObject_syncVisualStateFromRelatedObject_80B863A;
/* register form: generated wrapper: sprite_getMosaicScalingParameters has no typed C interface yet */
static inline call_sprite_getMosaicScalingParameters_result_battleObject_syncVisualStateFromRelatedObject_80B863A call_sprite_getMosaicScalingParameters_battleObject_syncVisualStateFromRelatedObject_80B863A(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getMosaicScalingParameters);
    return (call_sprite_getMosaicScalingParameters_result_battleObject_syncVisualStateFromRelatedObject_80B863A){ R0, R2 };
}

typedef struct { u32 r2, r3, r7; bool z, n, c, v; } call_sprite_setAlpha_result_battleObject_syncVisualStateFromRelatedObject_80B863A;
/* register form: generated wrapper: sprite_setAlpha has no typed C interface yet */
static inline call_sprite_setAlpha_result_battleObject_syncVisualStateFromRelatedObject_80B863A call_sprite_setAlpha_battleObject_syncVisualStateFromRelatedObject_80B863A(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setAlpha);
    return (call_sprite_setAlpha_result_battleObject_syncVisualStateFromRelatedObject_80B863A){ R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Propagate the hidden (bit 1) flag from the related object to self. */
static void sync_hidden_flag(u32 self, u32 related) {
    u32 merged = (LD8(self + oObjectHeader_Flags) & ~0x2u)
               | (LD8(related + oObjectHeader_Flags) & 0x2u);
    ST8(self + oObjectHeader_Flags, merged);
}

/* Apply the palette previously fetched into R1 (no typed wrapper exists). */
static void apply_final_palette(u32 self) { /* register form: GUEST_CALL for sprite_setFinalPalette */
    R5 = self;
    GUEST_CALL(sprite_setFinalPalette);
}

/* Store the sprite-flag-10 / render-info-high pair obtained from the related object. */
static void apply_render_info(u32 flag_val, u32 render_hi, u32 self) { /* register form: jump into loc_8002F02 */
    R0 = flag_val;
    R2 = render_hi;
    R5 = self;
    GUEST_CALL_ADDR(0x08002F03);
}

/* Tail-dispatch the per-action step handler through the jump table at off_80B8698. */
static void dispatch_action_step(u32 target, u32 self, u32 render_base) { /* register form: jump-table call */
    R5 = self;
    R10 = render_base;
    GUEST_CALL_ADDR(target);
}

/* Copy every visual property (flags, shader, palette, render info, flip, mosaic, alpha)
 * from the related battle object onto this one, then run the current action's step routine. */
static void sync_visual_state(u32 self, u32 render_base) {
    u32 related = LD32(self + oBattleObject_RelatedObject1Ptr);

    /* Flag bit 1 (hidden/invisible). */
    sync_hidden_flag(self, related);

    /* Colour shader: get from related, set on self. */
    u32 shader = call_sprite_getColorShader(related);
    call_sprite_setColorShader_battleObject_syncVisualStateFromRelatedObject_80B863A(shader, self);

    /* Final palette: get from related (result in R1), apply to self. */
    call_sprite_getFinalPalette(related);
    apply_final_palette(self);

    /* Sprite flag 10 + render info high byte. */
    call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result ri =
        call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E(related);
    apply_render_info(ri.r0, ri.r2, self);

    /* Direction-flip byte. */
    related = LD32(self + oBattleObject_RelatedObject1Ptr);
    ST8(self + oBattleObject_DirectionFlip,
        LD8(related + oBattleObject_DirectionFlip));

    /* Sprite flip state. */
    u32 flip = call_object_getFlip_battleObject_syncVisualStateFromRelatedObject_80B863A(self).r0;
    call_sprite_setFlip_battleObject_syncVisualStateFromRelatedObject_80B863A(flip, self);

    /* Mosaic scaling parameters → alpha on self. */
    call_sprite_getMosaicScalingParameters_result_battleObject_syncVisualStateFromRelatedObject_80B863A m =
        call_sprite_getMosaicScalingParameters_battleObject_syncVisualStateFromRelatedObject_80B863A(related);
    call_sprite_setAlpha_battleObject_syncVisualStateFromRelatedObject_80B863A(m.r0, m.r2, self);

    /* Jump through the action-step table and return its register state. */
    u32 action = LD8(self + oBattleObject_CurAction);
    u32 target = LD32(A_off_80B8698 + action);
    dispatch_action_step(target, self, render_base);
}

/* battleObject_syncVisualStateFromRelatedObject_80B863A(r5 = self, r10 = render base, lr = return) */
Next battleObject_syncVisualStateFromRelatedObject_80B863A(void) {
    sync_visual_state(R5, R10);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepSprite_80B86A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_copyCoordsFromRelatedObject_80B8800 has no typed C interface yet */
static inline void call_battleObject_copyCoordsFromRelatedObject_80B8800_battleObject_stepSprite_80B86A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_copyCoordsFromRelatedObject_80B8800);
}

/* register form: generated wrapper: battleObject_clampCurAnim_80B8810 has no typed C interface yet */
static inline void call_battleObject_clampCurAnim_80B8810_battleObject_stepSprite_80B86A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clampCurAnim_80B8810);
}

/* register form: generated wrapper: battle_getStateUnk5c_800139A has no typed C interface yet */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    GUEST_CALL(battle_getStateUnk5c_800139A);
    return R0;
}

typedef struct { u32 r5; } call_battleObject_stepSprite_80B86C4_result;
/* register form: generated wrapper: battleObject_stepSprite_80B86C4 has no typed C interface yet */
static inline call_battleObject_stepSprite_80B86C4_result call_battleObject_stepSprite_80B86C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_stepSprite_80B86C4);
    return (call_battleObject_stepSprite_80B86C4_result){ R5 };
}

/* battleObject_stepSprite_80B86A4: advance a battle object's sprite one step.
 *
 * First syncs the object's coordinates with the related object it follows and
 * clamps its current animation. Then reads the battle state word: the original
 * does "lsr r0, r0, #2" and branches on the carry it produces, which is bit 1
 * of the state word (LSR #2 shifts bit 1 into the carry). When that bit is
 * set, the object's action is interrupted — the action is forced to 4 with a
 * fresh phase counter — and the inner sprite stepper runs to update it. */
static u32 battleObject_stepSprite_battleObject_stepSprite_80B86A4(u32 obj) {
    call_battleObject_copyCoordsFromRelatedObject_80B8800_battleObject_stepSprite_80B86A4(obj);
    call_battleObject_clampCurAnim_80B8810_battleObject_stepSprite_80B86A4(obj);

    u32 state = call_battle_getStateUnk5c_800139A();

    /* carry of LSR #2 = bit 1 of the state word */
    if (state & 2) {
        ST8(obj + oBattleObject_CurAction, 4);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        obj = call_battleObject_stepSprite_80B86C4(obj).r5;
    }
    return obj;
}

/* inputs: r5 (object; r10 is read internally by battle_getStateUnk5c's wrapper)
 * outputs: r5 (possibly updated by the inner stepper) */
Next battleObject_stepSprite_80B86A4(void) {
    R5 = battleObject_stepSprite_battleObject_stepSprite_80B86A4(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepSprite_80B86C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_copyCoordsFromRelatedObject_80B8800 has no typed C interface yet */
static inline void call_battleObject_copyCoordsFromRelatedObject_80B8800_battleObject_stepSprite_80B86C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_copyCoordsFromRelatedObject_80B8800);
}

/* register form: generated wrapper: battleObject_clampCurAnim_80B8810 has no typed C interface yet */
static inline void call_battleObject_clampCurAnim_80B8810_battleObject_stepSprite_80B86C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clampCurAnim_80B8810);
}

typedef struct { u32 r0, r4, r5; } call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E_result;
/* register form: generated wrapper: battleObject_stepSpriteIfAliveAndUnfrozen_80B881E has no typed C interface yet */
static inline call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E_result call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_stepSpriteIfAliveAndUnfrozen_80B881E);
    return (call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E_result){ R0, R4, R5 };
}

/* Advance one sprite step for a battle object: first sync its coordinates
 * with the object it is attached to, clamp the current animation frame,
 * then run the sprite step if the object is alive and not frozen.
 * Returns the (possibly updated) object pointer in r5. */
static u32 battleObject_stepSprite_battleObject_stepSprite_80B86C4(u32 obj, u32 r10) {
    call_battleObject_copyCoordsFromRelatedObject_80B8800_battleObject_stepSprite_80B86C4(obj);
    call_battleObject_clampCurAnim_80B8810_battleObject_stepSprite_80B86C4(obj);
    return call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E(obj).r5;
}

Next battleObject_stepSprite_80B86C4(void) {
    R5 = battleObject_stepSprite_battleObject_stepSprite_80B86C4(R5, R10);
    RETURN_TO_CALLER();
}

/* ── battle_lobbedProjectileUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E_result_battle_lobbedProjectileUpdate;
/* register form: generated wrapper: battleObject_stepSpriteIfAliveAndUnfrozen_80B881E has no typed C interface yet */
static inline call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E_result_battle_lobbedProjectileUpdate call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E_battle_lobbedProjectileUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_stepSpriteIfAliveAndUnfrozen_80B881E);
    return (call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E_result_battle_lobbedProjectileUpdate){ R0, R5 };
}

/* Run the phase handler at `handler`. The projectile object stays in r5;
 * r0 and r1 hold the phase offset and handler address, as in the original. */
static void lobbed_projectile_run_phase(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of a lobbed projectile: step its sprite, then, if the object
 * is still alive and not frozen, run the handler for its current phase. */
static void update_lobbed_projectile(u32 object) {
    call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E_result_battle_lobbedProjectileUpdate step =
        call_battleObject_stepSpriteIfAliveAndUnfrozen_80B881E_battle_lobbedProjectileUpdate(object);
    if (step.r0 == 0)
        return;

    /* CurPhase is a byte offset into the table: land phase, then a no-op. */
    u32 phase = LD8(step.r5 + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80B86F0 + phase);
    lobbed_projectile_run_phase(phase, handler);
}

/* battle_lobbedProjectileUpdate(r5 = battle object) */
Next battle_lobbedProjectileUpdate(void) {
    update_lobbed_projectile(R5);
    RETURN_TO_CALLER();
}

/* ── battle_lobbedProjectileLandPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getPanelParameters_result_battle_lobbedProjectileLandPhase;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_lobbedProjectileLandPhase call_object_getPanelParameters_battle_lobbedProjectileLandPhase(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_lobbedProjectileLandPhase){ R0 };
}

typedef struct { u32 r5, r6, r7; } call_object_spawnCollisionRegion_result_battle_lobbedProjectileLandPhase;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result_battle_lobbedProjectileLandPhase call_object_spawnCollisionRegion_battle_lobbedProjectileLandPhase(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result_battle_lobbedProjectileLandPhase){ R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battle_lobbedProjectileLandPhase;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_lobbedProjectileLandPhase call_spawn_t1_0x0_EffectObject_battle_lobbedProjectileLandPhase(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_lobbedProjectileLandPhase){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setCoordinatesFromPanels_result_battle_lobbedProjectileLandPhase;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battle_lobbedProjectileLandPhase call_object_setCoordinatesFromPanels_battle_lobbedProjectileLandPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battle_lobbedProjectileLandPhase){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5; } call_battle_applyPanelStateColumn_result;
/* register form: generated wrapper: battle_applyPanelStateColumn has no typed C interface yet */
static inline call_battle_applyPanelStateColumn_result call_battle_applyPanelStateColumn(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_applyPanelStateColumn);
    return (call_battle_applyPanelStateColumn_result){ R5 };
}

/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline void call_camera_initShakeEffect_80302a8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_object_crackPanel_result_battle_lobbedProjectileLandPhase;
/* register form: generated wrapper: object_crackPanel has no typed C interface yet */
static inline call_object_crackPanel_result_battle_lobbedProjectileLandPhase call_object_crackPanel_battle_lobbedProjectileLandPhase(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_crackPanel);
    return (call_object_crackPanel_result_battle_lobbedProjectileLandPhase){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_lobbedProjectileLandPhase;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_lobbedProjectileLandPhase call_PlaySoundEffect_battle_lobbedProjectileLandPhase(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_lobbedProjectileLandPhase){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit of object_getPanelParameters' result that selects how the projectile lands */
#define LOB_PANEL_FLAG_CRACK_LANDING 0x10

enum {
    LOB_PHASE_LANDED = 4,
    LOB_HIT_EFFECT = 0x15,
    LOB_SOUND_IMPACT = 0xC0,
    LOB_SOUND_CRACK = 0x10D
};

/* Normal landing: hit the target panel and show the effect where the projectile is. */
static void lobbed_projectile_hit_panel(u32 obj) {
    u32 region_param = LD32(obj + oBattleObject_ExtraVars + 4);
    u32 panel_x = LD8(obj + oBattleObject_PanelX);
    u32 panel_y = LD8(obj + oBattleObject_PanelY);
    u32 damage = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler);

    call_object_spawnCollisionRegion_battle_lobbedProjectileLandPhase(panel_x, panel_y, 0, 0, region_param, obj, damage, 3);

    call_spawn_t1_0x0_EffectObject_battle_lobbedProjectileLandPhase(LD32(obj + oBattleObject_X),
                                   LD32(obj + oBattleObject_Y),
                                   LD32(obj + oBattleObject_Z),
                                   LOB_HIT_EFFECT);

    /* move the object to panel (0, 0), off the field */
    ST16(obj + oBattleObject_PanelXY, 0);
    call_object_setCoordinatesFromPanels_battle_lobbedProjectileLandPhase(obj);
}

/* Heavy landing: shake the screen and crack the target panel and those above and below. */
static void lobbed_projectile_crack_column(u32 obj) {
    u32 sound_r2;

    call_battle_applyPanelStateColumn(obj);
    call_camera_initShakeEffect_80302a8(2, 0x1E);

    call_object_crackPanel_battle_lobbedProjectileLandPhase(LD8(obj + oBattleObject_PanelX), LD8(obj + oBattleObject_PanelY));
    call_object_crackPanel_battle_lobbedProjectileLandPhase(LD8(obj + oBattleObject_PanelX), LD8(obj + oBattleObject_PanelY) - 1);
    /* PlaySoundEffect also takes r2, as left by the preceding call */
    sound_r2 = call_object_crackPanel_battle_lobbedProjectileLandPhase(LD8(obj + oBattleObject_PanelX),
                                      LD8(obj + oBattleObject_PanelY) + 1).r2;

    sound_r2 = call_PlaySoundEffect_battle_lobbedProjectileLandPhase(LOB_SOUND_IMPACT, sound_r2).r2;
    call_PlaySoundEffect_battle_lobbedProjectileLandPhase(LOB_SOUND_CRACK, sound_r2);
}

/* Advance the lobbed projectile along its arc; when its flight timer runs out,
 * resolve the landing and move on to the next phase. */
static void lobbed_projectile_land_phase(u32 obj) {
    u32 timer;
    u32 panel_flags;

    ST32(obj + oBattleObject_X,
         LD32(obj + oBattleObject_X) + LD32(obj + oBattleObject_XVelocity));
    ST32(obj + oBattleObject_Z,
         LD32(obj + oBattleObject_Z) - LD32(obj + oBattleObject_ZVelocity));

    timer = LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);
    if (timer != 0)
        return;

    panel_flags = call_object_getPanelParameters_battle_lobbedProjectileLandPhase(LD8(obj + oBattleObject_PanelX),
                                                 LD8(obj + oBattleObject_PanelY)).r0;
    if (panel_flags & LOB_PANEL_FLAG_CRACK_LANDING)
        lobbed_projectile_crack_column(obj);
    else
        lobbed_projectile_hit_panel(obj);

    ST8(obj + oBattleObject_CurPhase, LOB_PHASE_LANDED);
}

/* battle_lobbedProjectileLandPhase(r5 = battle object); r4, r6 and r7 are preserved */
Next battle_lobbedProjectileLandPhase(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    lobbed_projectile_land_phase(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType2LinkedChild ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r5, r7; } call_object_spawnType1_result_battle_spawnType2LinkedChild;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result_battle_spawnType2LinkedChild call_object_spawnType1_battle_spawnType2LinkedChild(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result_battle_spawnType2LinkedChild){ R1, R3, R5, R7 };
}

#define LINKED_CHILD_OBJ_INDEX 2
#define LINKED_CHILD_HEADER_FLAG 4

typedef struct {
    u32 child;       /* spawned object, or 0 if the spawn failed */
    u32 r1;          /* child's new header flags; the spawner's r1 on failure */
    u32 r2;          /* the flag bit that was set; y on failure */
    u32 flag_value;  /* value the N/Z flags reflect on return (C and V are clear) */
} LinkedChild;

/* Spawn object #2 and link it to its parent: the child points back to the
 * parent and takes on the parent's alliance and facing direction. */
static LinkedChild spawn_linked_child(u32 x, u32 y, u32 z, u32 params, u32 parent) {
    call_object_spawnType1_result_battle_spawnType2LinkedChild spawned =
        call_object_spawnType1_battle_spawnType2LinkedChild(LINKED_CHILD_OBJ_INDEX, x, y, z, params);
    u32 child = spawned.r5;

    if (child == 0)
        return (LinkedChild){ .child = 0, .r1 = spawned.r1, .r2 = y, .flag_value = 0 };

    ST32(child + oBattleObject_RelatedObject1Ptr, parent);
    ST16(child + oBattleObject_AllianceAndDirectionFlip,
         LD16(parent + oBattleObject_AllianceAndDirectionFlip));

    u32 header_flags = LD8(child + oObjectHeader_Flags) | LINKED_CHILD_HEADER_FLAG;
    ST8(child + oObjectHeader_Flags, header_flags);

    return (LinkedChild){ .child = child, .r1 = header_flags,
                          .r2 = LINKED_CHILD_HEADER_FLAG, .flag_value = header_flags };
}

/* battle_spawnType2LinkedChild(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent) -> r0 = child */
Next battle_spawnType2LinkedChild(void) {
    u32 parent = R5;
    LinkedChild result = spawn_linked_child(R1, R2, R3, R4, parent);
    R0 = result.child;
    R1 = result.r1;
    R2 = result.r2;
    R5 = parent;  /* the spawner leaves the child in r5; give the caller its object back */
    SET_FLAGS_ADD(result.flag_value, 0);
    RETURN_TO_CALLER();
}

/* ── sub_80B87A6 ── */
/* Store the value 8 at offset +8 of the object pointed to by r0 (an ID/state
 * field reset), leaving the stored value in r1 and the N/Z flags from it. */
static u32 set_field_to_8(u32 object) {
    ST32(object + 8, 8);
    return 8;
}

/* sub_80B87A6(r0 = object) -> r1 = 8, nz from the stored value */
Next sub_80B87A6(void) {
    R1 = set_field_to_8(R0);
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── battle_initBackstepDash ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setCoordinatesFromPanels_result_battle_initBackstepDash;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battle_initBackstepDash call_object_setCoordinatesFromPanels_battle_initBackstepDash(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battle_initBackstepDash){ R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_initBackstepDash;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_initBackstepDash call_object_getFrontDirection_battle_initBackstepDash(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_initBackstepDash){ R0 };
}

/* Battle object fields used by the backstep dash. */
enum {
    BACKSTEP_OBJ_CUR_ACTION = 0x09,
    BACKSTEP_OBJ_CUR_PHASE  = 0x0A, /* halfword: phase and its "initialized" byte */
    BACKSTEP_OBJ_CUR_ANIM   = 0x10,
    BACKSTEP_OBJ_PANEL_X    = 0x12,
    BACKSTEP_OBJ_PANEL_Y    = 0x13,
    BACKSTEP_OBJ_TIMER      = 0x20,
    BACKSTEP_OBJ_DAMAGE     = 0x2C,
    BACKSTEP_OBJ_X          = 0x34,
    BACKSTEP_OBJ_Z          = 0x3C,
    BACKSTEP_OBJ_X_VELOCITY = 0x40,
    BACKSTEP_OBJ_Z_VELOCITY = 0x48
};

/* The action the object must be in to start the dash, and the one it moves to. */
#define BACKSTEP_FROM_ACTION 4
#define BACKSTEP_DASH_ACTION 8

#define BACKSTEP_ANIM   3
#define BACKSTEP_FRAMES 3

/* Fixed-point (16.16) distances and speeds. */
#define BACKSTEP_START_OFFSET_X 0x140000
#define BACKSTEP_START_Z        0x280000
#define BACKSTEP_X_VELOCITY     0x6AAAA
#define BACKSTEP_Z_VELOCITY     0xD5555

/* Start a backstep dash: put the object on the target panel, pull it back
 * against its front direction, and let it dash forward into place. */
static void init_backstep_dash(u32 obj, u32 damage, u32 panel_x, u32 panel_y) {
    u32 front;

    if (obj == 0 || LD8(obj + BACKSTEP_OBJ_CUR_ACTION) != BACKSTEP_FROM_ACTION)
        return;

    ST32(obj + BACKSTEP_OBJ_DAMAGE, damage);
    ST8(obj + BACKSTEP_OBJ_PANEL_X, panel_x);
    ST8(obj + BACKSTEP_OBJ_PANEL_Y, panel_y);
    call_object_setCoordinatesFromPanels_battle_initBackstepDash(obj);

    front = call_object_getFrontDirection_battle_initBackstepDash(obj).r0;
    ST32(obj + BACKSTEP_OBJ_X,
         LD32(obj + BACKSTEP_OBJ_X) - BACKSTEP_START_OFFSET_X * front);
    ST32(obj + BACKSTEP_OBJ_Z, BACKSTEP_START_Z);
    ST32(obj + BACKSTEP_OBJ_X_VELOCITY, BACKSTEP_X_VELOCITY * front);
    ST32(obj + BACKSTEP_OBJ_Z_VELOCITY, BACKSTEP_Z_VELOCITY);

    ST16(obj + BACKSTEP_OBJ_TIMER, BACKSTEP_FRAMES);
    ST8(obj + BACKSTEP_OBJ_CUR_ANIM, BACKSTEP_ANIM);
    ST8(obj + BACKSTEP_OBJ_CUR_ACTION, BACKSTEP_DASH_ACTION);
    ST16(obj + BACKSTEP_OBJ_CUR_PHASE, 0);
}

/* battle_initBackstepDash(r0 = object or 0, r1 = damage, r2 = panel X, r3 = panel Y);
 * r5 is left as the caller had it. */
Next battle_initBackstepDash(void) {
    u32 caller_r5 = R5;
    init_backstep_dash(R0, R1, R2, R3);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_copyCoordsFromRelatedObject_80B8800 ── */
/* Copy the three position/coordinate words (offset 0x34) from the related
 * battle object into this one. r5 = pointer to this battle object. */
static void battleObject_copyCoordsFromRelatedObject(u32 thisObj) {
    u32 related = LD32(thisObj + oBattleObject_RelatedObject1Ptr);
    u32 src = related + 0x34;
    u32 dst = thisObj + 0x34;

    ST32(dst,      LD32(src));
    ST32(dst + 4,  LD32(src + 4));
    ST32(dst + 8,  LD32(src + 8));
}

/* battleObject_copyCoordsFromRelatedObject_80B8800(r5 = this battle object) -> nothing */
Next battleObject_copyCoordsFromRelatedObject_80B8800(void) {
    battleObject_copyCoordsFromRelatedObject(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_clampCurAnim_80B8810 ── */
/* Clamp this object's current animation index to at most 3.
 * The value is read from the related object's CurAnim, and the clamped
 * result is written back into this object's own CurAnim field. */
static void battle_object_clamp_cur_anim(u32 self) {
    u32 related = LD32(self + oBattleObject_RelatedObject1Ptr);
    u32 anim = LD8(related + oBattleObject_CurAnim);

    if (anim > 3)
        anim = 3;

    ST8(self + oBattleObject_CurAnim, anim);
}

/* battleObject_clampCurAnim_80B8810(r5 = battle object) -> nothing */
Next battleObject_clampCurAnim_80B8810(void) {
    battle_object_clamp_cur_anim(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepSpriteIfAliveAndUnfrozen_80B881E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_battle_isPaused_result;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result call_battle_isPaused(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; } call_object_updateSpritePaused_result;
/* register form: generated wrapper: object_updateSpritePaused has no typed C interface yet */
static inline call_object_updateSpritePaused_result call_object_updateSpritePaused(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpritePaused);
    return (call_object_updateSpritePaused_result){ R1, R2, R3, R5 };
}

/* battleObject_stepSpriteIfAliveAndUnfrozen_80B881E
 *
 * Advances a battle object's sprite animator by one step, but only when it is
 * actually allowed to move:
 *   - the battle must not be paused,
 *   - the object's related object must still be alive (HP != 0),
 *   - its collision ObjectFlags1 must not carry one of the bits in
 *     STEP_BLOCK_FLAGS_MASK (frozen/hidden states that stop the animation).
 *
 * r0 returns 1 when the animator was stepped, 0 otherwise.  r1/r3 leave as the
 * original leaves them: r1 is the flag mask when the mask test bails out and
 * otherwise the value left by the last callee run; r3 is the related-object
 * pointer once it has been loaded, and the incoming value before that.  r2 and
 * r5 are only ever written by the callees themselves, r4 is untouched. */

#define STEP_BLOCK_FLAGS_MASK 0x80110C00u /* ObjectFlags1 bits that block the sprite step */

typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
} SpriteStepRegs;

static SpriteStepRegs battleObject_stepSpriteIfAliveAndUnfrozen(u32 objectPtr, u32 r3In) {
    SpriteStepRegs out;

    call_battle_isPaused_result paused = call_battle_isPaused();
    if (!paused.z) {
        /* battle is paused: leave the sprite alone entirely */
        out.r0 = 0;
        out.r1 = paused.r1;
        out.r3 = r3In;
        return out;
    }

    u32 related = LD32(objectPtr + oBattleObject_RelatedObject1Ptr);
    if (LD16(related + oBattleObject_HP) == 0) {
        /* the object is dead: no step */
        out.r0 = 0;
        out.r1 = paused.r1;
        out.r3 = related;
        return out;
    }

    u32 collision = LD32(related + oBattleObject_CollisionDataPtr);
    u32 flags1 = LD32(collision + oCollisionData_ObjectFlags1);
    if ((flags1 & STEP_BLOCK_FLAGS_MASK) != 0) {
        /* frozen/hidden flag set: no step (r1 keeps the tst mask) */
        out.r0 = 0;
        out.r1 = STEP_BLOCK_FLAGS_MASK;
        out.r3 = related;
        return out;
    }

    /* all clear: run the sprite animator for this object */
    call_object_updateSpritePaused_result stepped = call_object_updateSpritePaused(objectPtr);
    out.r0 = 1;
    out.r1 = stepped.r1;
    out.r3 = stepped.r3;
    return out;
}

Next battleObject_stepSpriteIfAliveAndUnfrozen_80B881E(void) {
    SpriteStepRegs res = battleObject_stepSpriteIfAliveAndUnfrozen(R5, R3);
    R0 = res.r0;
    R1 = res.r1;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── battle_applyPanelStateColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5; } call_sub_80B8870_result;
/* register form: generated wrapper: sub_80B8870 has no typed C interface yet */
static inline call_sub_80B8870_result call_sub_80B8870(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sub_80B8870);
    return (call_sub_80B8870_result){ R0, R1, R5 };
}

/* Apply a panel state to the three panels of the object's column: the row it
 * stands on, the row above and the row below. sub_80B8870 reads the state word
 * from ExtraVars+4. Param1 >= 4 selects the second word of the table for the
 * middle panel; the outer two panels always use the first word.
 * Returns the object pointer as the last callee leaves it in r5. */
static u32 apply_panel_state_column(u32 obj) {
    u32 table_offset = LD8(obj + oBattleObject_Param1) < 4 ? 0 : 4;
    ST32(obj + (oBattleObject_ExtraVars + 4), LD32(A_byte_80B88B4 + table_offset));

    u32 panel_x = LD8(obj + oBattleObject_PanelX);
    u32 panel_y = LD8(obj + oBattleObject_PanelY);

    /* middle panel */
    call_sub_80B8870_result panel = call_sub_80B8870(panel_x, panel_y, obj);

    /* row above */
    ST32(panel.r5 + (oBattleObject_ExtraVars + 4), LD32(A_byte_80B88B4));
    panel = call_sub_80B8870(panel.r0, panel.r1 - 1, panel.r5);

    /* row below */
    panel = call_sub_80B8870(panel.r0, panel.r1 + 2, panel.r5);

    return panel.r5;
}

/* battle_applyPanelStateColumn(r5 = battle object) -> r5 */
Next battle_applyPanelStateColumn(void) {
    R5 = apply_panel_state_column(R5);
    RETURN_TO_CALLER();
}

/* ── t1_0x3_80B88D0 ── */
/* Object state dispatcher: every battle object's CurState selects one of three
 * handlers (set up the default sprite, sync the sprite from the related object,
 * or free the object's memory). The raw state byte is used directly as the
 * jump-table offset, and the handler is entered with the object in r5 and the
 * state byte in r0, exactly as the original dispatch does. */
static void run_object_state_handler_t1_0x3_80B88D0(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80B88E4 + state);

    /* register form: the state handlers are called through a computed address
     * and take their arguments in r5 (object) and r0 (state), so the guest
     * registers must be set by hand before the call; r10 and lr pass through
     * untouched, and the handler itself produces the outputs in
     * r5/r8/r9/r10/r11/r12. */
    R5 = object;
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* t1_0x3_80B88D0: dispatch the object in r5 according to its CurState.
 * Inputs arrive in r5/r10/lr; the r5/r8-r12 outputs are whatever the selected
 * handler leaves behind, so the adapter computes no results of its own. */
Next t1_0x3_80B88D0(void) {
    run_object_state_handler_t1_0x3_80B88D0(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initObjectDefaultSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result call_object_setPanelsFromCoordinates_battle_initObjectDefaultSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result){ R5, R6 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initObjectDefaultSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initObjectDefaultSprite call_sprite_load_battle_initObjectDefaultSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initObjectDefaultSprite){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initObjectDefaultSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initObjectDefaultSprite call_sprite_loadAnimationData_battle_initObjectDefaultSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initObjectDefaultSprite){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_initObjectDefaultSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_initObjectDefaultSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battle_initObjectDefaultSprite;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battle_initObjectDefaultSprite call_sprite_setPalette_battle_initObjectDefaultSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battle_initObjectDefaultSprite){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_initObjectDefaultSprite;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_initObjectDefaultSprite call_object_getFlip_battle_initObjectDefaultSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_initObjectDefaultSprite){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result_battle_initObjectDefaultSprite;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_initObjectDefaultSprite call_sprite_setFlip_battle_initObjectDefaultSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_initObjectDefaultSprite){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset a battle object to its default sprite setup: reload its standard
 * sprite resources, clear animation state, re-apply its current flip, and
 * hand it over to the normal per-frame update logic. The object pointer
 * lives in r5 throughout and is returned unchanged to the caller. */
static u32 battle_initObjectDefaultSprite_impl(u32 obj) {
    /* Recompute the object's panel coordinates from its x/y position. */
    call_object_setPanelsFromCoordinates_battle_initObjectDefaultSprite(obj);

    /* Load the default sprite resources (0x80/0x10/0x3D) and animation data,
     * then drop the shadow sprite. */
    call_sprite_load_battle_initObjectDefaultSprite(0x80, 0x10, 0x3D, obj);
    call_sprite_loadAnimationData_battle_initObjectDefaultSprite(obj);
    call_sprite_noShadow_battle_initObjectDefaultSprite(obj);

    /* Mark the object header as sprite-initialized (flag bit 1). */
    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | 2);

    /* Start at animation 0: clear the current animation and its copy,
     * select animation 0, and (re)load its animation data. */
    ST8(obj + oBattleObject_CurAnim, 0);
    ST8(obj + oBattleObject_CurAnimCopy, 0);
    call_sprite_setAnimation_battle_initObjectDefaultSprite(0, obj);
    call_sprite_loadAnimationData_battle_initObjectDefaultSprite(obj);

    /* Keep the object's existing look: default palette index 0 and the
     * flip state it already had. */
    call_sprite_setPalette_battle_initObjectDefaultSprite(0, obj);
    u32 flip = call_object_getFlip_battle_initObjectDefaultSprite(obj).r0;
    call_sprite_setFlip_battle_initObjectDefaultSprite(flip, obj);

    /* Enter the standard state-machine phase for per-frame updates. */
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);

    return obj;
}

/* battle_initObjectDefaultSprite: (r5 = battle object) -> r5 */
Next battle_initObjectDefaultSprite(void) {
    R5 = battle_initObjectDefaultSprite_impl(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_syncSpriteFromRelatedObject_80B8932 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_syncSpriteFromRelatedObject_80B8932;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_syncSpriteFromRelatedObject_80B8932 call_object_getFrontDirection_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_syncSpriteFromRelatedObject_80B8932){ R0 };
}

typedef struct { u32 r0, r1, r5, r6; } call_sprite_getShadowOffsetForFrame_80030BA_result;
/* register form: generated wrapper: sprite_getShadowOffsetForFrame_80030BA has no typed C interface yet */
static inline call_sprite_getShadowOffsetForFrame_80030BA_result call_sprite_getShadowOffsetForFrame_80030BA(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_getShadowOffsetForFrame_80030BA);
    return (call_sprite_getShadowOffsetForFrame_80030BA_result){ R0, R1, R5, R6 };
}

/* register form: generated wrapper: sprite_getColorShader has no typed C interface yet */
static inline u32 call_sprite_getColorShader_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getColorShader);
    return R0;
}

/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline void call_sprite_setColorShader_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
}

typedef struct { u32 r1; } call_sprite_getFinalPalette_result_battleObject_syncSpriteFromRelatedObject_80B8932;
/* register form: generated wrapper: sprite_getFinalPalette has no typed C interface yet */
static inline call_sprite_getFinalPalette_result_battleObject_syncSpriteFromRelatedObject_80B8932 call_sprite_getFinalPalette_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getFinalPalette);
    return (call_sprite_getFinalPalette_result_battleObject_syncSpriteFromRelatedObject_80B8932){ R1 };
}

typedef struct { u32 r0, r2; } call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_syncSpriteFromRelatedObject_80B8932;
/* register form: generated wrapper: obj_getSpriteFlag10AndRenderInfoHigh_8002F3E has no typed C interface yet */
static inline call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_syncSpriteFromRelatedObject_80B8932 call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r0) {
    R0 = r0;
    GUEST_CALL(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E);
    return (call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_syncSpriteFromRelatedObject_80B8932){ R0, R2 };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_syncSpriteFromRelatedObject_80B8932;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_syncSpriteFromRelatedObject_80B8932 call_object_getFlip_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_syncSpriteFromRelatedObject_80B8932){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r0, r2; } call_sprite_getMosaicScalingParameters_result_battleObject_syncSpriteFromRelatedObject_80B8932;
/* register form: generated wrapper: sprite_getMosaicScalingParameters has no typed C interface yet */
static inline call_sprite_getMosaicScalingParameters_result_battleObject_syncSpriteFromRelatedObject_80B8932 call_sprite_getMosaicScalingParameters_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getMosaicScalingParameters);
    return (call_sprite_getMosaicScalingParameters_result_battleObject_syncSpriteFromRelatedObject_80B8932){ R0, R2 };
}

typedef struct { u32 r2, r3, r7; bool c, v; } call_sprite_setAlpha_result_battleObject_syncSpriteFromRelatedObject_80B8932;
/* register form: generated wrapper: sprite_setAlpha has no typed C interface yet */
static inline call_sprite_setAlpha_result_battleObject_syncSpriteFromRelatedObject_80B8932 call_sprite_setAlpha_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setAlpha);
    return (call_sprite_setAlpha_result_battleObject_syncSpriteFromRelatedObject_80B8932){ R2, R3, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battleObject_syncSpriteFromRelatedObject_80B8932;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_syncSpriteFromRelatedObject_80B8932 call_battle_isTimeStop_battleObject_syncSpriteFromRelatedObject_80B8932(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_syncSpriteFromRelatedObject_80B8932){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_updateSprite_result_battleObject_syncSpriteFromRelatedObject_80B8932;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_battleObject_syncSpriteFromRelatedObject_80B8932 call_object_updateSprite_battleObject_syncSpriteFromRelatedObject_80B8932(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_battleObject_syncSpriteFromRelatedObject_80B8932){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define HEADER_FLAG_VISIBLE   0x02        /* bit of oObjectHeader_Flags copied from the related object */
#define SPRITE_FREEZE_FLAGS   0x80110C00u /* related object's collision flags that pause the animation */

/* register form: sprite_setFinalPalette has no generated wrapper */
static void set_final_palette_battleObject_syncSpriteFromRelatedObject_80B8932(u32 palette, u32 self) {
    R1 = palette;
    R5 = self;
    GUEST_CALL(sprite_setFinalPalette);
}

/* register form: loc_8002F02 has no generated wrapper */
static void apply_sprite_render_info_battleObject_syncSpriteFromRelatedObject_80B8932(u32 flag10, u32 render_info, u32 self) {
    R0 = flag10;
    R2 = render_info;
    R5 = self;
    GUEST_CALL(loc_8002F02);
}

/* Make this object's sprite follow its related object: position (offset to
 * sit by that sprite's shadow point), visibility, colors, flip, mosaic/alpha,
 * and animation. */
static void sync_sprite_from_related_object(u32 self) {
    u32 front_direction = call_object_getFrontDirection_battleObject_syncSpriteFromRelatedObject_80B8932(self).r0;

    /* Copy the related object's X, Y and Z, then nudge Y and Z. */
    u32 related = LD32(self + oBattleObject_RelatedObject1Ptr);
    u32 x = LD32(related + oBattleObject_X);
    u32 y = LD32(related + oBattleObject_X + 4);
    u32 z = LD32(related + oBattleObject_X + 8);
    ST32(self + oBattleObject_X, x);
    ST32(self + oBattleObject_X + 4, y);
    ST32(self + oBattleObject_X + 8, z);
    ST16(self + oBattleObject_Y16, LD16(self + oBattleObject_Y16) + 0x20);
    ST16(self + oBattleObject_Z16, LD16(self + oBattleObject_Z16) + 0x1F);

    /* Add the shadow offset (whole pixels), mirrored by the facing direction. */
    call_sprite_getShadowOffsetForFrame_80030BA_result offset =
        call_sprite_getShadowOffsetForFrame_80030BA(related, 1);
    u32 offset_x = (offset.r0 << 16) * front_direction;
    u32 offset_y = offset.r1 << 16;
    ST32(self + oBattleObject_X, LD32(self + oBattleObject_X) + offset_x);
    ST32(self + oBattleObject_Y, LD32(self + oBattleObject_Y) + offset_y);

    /* Match the related object's visibility. */
    related = LD32(self + oBattleObject_RelatedObject1Ptr);
    u32 own_flags = LD8(self + oObjectHeader_Flags) & ~(u32)HEADER_FLAG_VISIBLE;
    u32 visible = LD8(related + oObjectHeader_Flags) & HEADER_FLAG_VISIBLE;
    ST8(self + oObjectHeader_Flags, own_flags | visible);

    /* Color shader, palette and render info. */
    u32 shader = call_sprite_getColorShader_battleObject_syncSpriteFromRelatedObject_80B8932(LD32(self + oBattleObject_RelatedObject1Ptr));
    call_sprite_setColorShader_battleObject_syncSpriteFromRelatedObject_80B8932(shader, self);

    u32 palette = call_sprite_getFinalPalette_battleObject_syncSpriteFromRelatedObject_80B8932(LD32(self + oBattleObject_RelatedObject1Ptr)).r1;
    set_final_palette_battleObject_syncSpriteFromRelatedObject_80B8932(palette, self);

    call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_syncSpriteFromRelatedObject_80B8932 render =
        call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_battleObject_syncSpriteFromRelatedObject_80B8932(LD32(self + oBattleObject_RelatedObject1Ptr));
    apply_sprite_render_info_battleObject_syncSpriteFromRelatedObject_80B8932(render.r0, render.r2, self);

    /* Follow the related object's flip only when ExtraVars is zero. */
    if (LD32(self + oBattleObject_ExtraVars) == 0) {
        related = LD32(self + oBattleObject_RelatedObject1Ptr);
        ST8(self + oBattleObject_DirectionFlip, LD8(related + oBattleObject_DirectionFlip));
        u32 flip = call_object_getFlip_battleObject_syncSpriteFromRelatedObject_80B8932(self).r0;
        call_sprite_setFlip_battleObject_syncSpriteFromRelatedObject_80B8932(flip, self);
    }

    call_sprite_getMosaicScalingParameters_result_battleObject_syncSpriteFromRelatedObject_80B8932 mosaic =
        call_sprite_getMosaicScalingParameters_battleObject_syncSpriteFromRelatedObject_80B8932(LD32(self + oBattleObject_RelatedObject1Ptr));
    call_sprite_setAlpha_battleObject_syncSpriteFromRelatedObject_80B8932(mosaic.r0, mosaic.r2, self);

    /* Animate unless time is stopped or the related object's state forbids it. */
    if (!call_battle_isTimeStop_battleObject_syncSpriteFromRelatedObject_80B8932().z)
        return;
    related = LD32(self + oBattleObject_RelatedObject1Ptr);
    u32 collision = LD32(related + oBattleObject_CollisionDataPtr);
    if (LD32(collision + oCollisionData_ObjectFlags1) & SPRITE_FREEZE_FLAGS)
        return;
    call_object_updateSprite_battleObject_syncSpriteFromRelatedObject_80B8932(self);
}

/* battleObject_syncSpriteFromRelatedObject_80B8932(r5 = battle object) */
Next battleObject_syncSpriteFromRelatedObject_80B8932(void) {
    sync_sprite_from_related_object(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType1Obj3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_object_spawnType1_result_battle_spawnLinkedType1Obj3;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result_battle_spawnLinkedType1Obj3 call_object_spawnType1_battle_spawnLinkedType1Obj3(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result_battle_spawnLinkedType1Obj3){ R1, R2, R4, R5, R6, R7 };
}

typedef struct {
    u32 obj;  /* r0: the spawned object, or 0 if the spawn failed */
    u32 r1;
    u32 r2;
    u32 r3;   /* returned unchanged: the original pushes and pops it */
    u32 r5;   /* returned unchanged: the original pushes and pops it */
} LinkedSpawnResult_battle_spawnLinkedType1Obj3;

#define LINKED_OBJ_FLAGS 0x14

/* Spawn a type-1 object (index 3) and link it to the parent object:
 * it copies the parent's position and alliance/flip, gets a pointer back to the
 * parent, and has extra flags set. r1/r2 are returned as the original leaves them. */
static LinkedSpawnResult_battle_spawnLinkedType1Obj3 spawn_linked_type1_obj3(u32 x, u32 y, u32 extraVars, u32 params, u32 parent) {
    LinkedSpawnResult_battle_spawnLinkedType1Obj3 res;
    call_object_spawnType1_result_battle_spawnLinkedType1Obj3 spawn = call_object_spawnType1_battle_spawnLinkedType1Obj3(3, x, y, extraVars, params);
    u32 obj = spawn.r5;

    res.obj = obj;
    res.r1 = spawn.r1;
    res.r2 = spawn.r2;
    res.r3 = extraVars;
    res.r5 = parent;
    if (obj == 0)
        return res;

    ST32(obj + oBattleObject_ExtraVars, extraVars);
    ST32(obj + oBattleObject_X, LD32(parent + oBattleObject_X));
    ST32(obj + oBattleObject_Y, LD32(parent + oBattleObject_Y));
    ST32(obj + oBattleObject_Z, LD32(parent + oBattleObject_Z));
    res.r1 = LD16(parent + oBattleObject_AllianceAndDirectionFlip);
    ST16(obj + oBattleObject_AllianceAndDirectionFlip, res.r1);
    ST32(obj + oBattleObject_RelatedObject1Ptr, parent);

    res.r2 = LINKED_OBJ_FLAGS;
    res.r1 = LD8(obj + oObjectHeader_Flags) | LINKED_OBJ_FLAGS;
    ST8(obj + oObjectHeader_Flags, res.r1);
    return res;
}

/* battle_spawnLinkedType1Obj3(r1 = x, r2 = y, r3 = extra vars, r4 = params, r5 = parent) -> r0 = new object */
Next battle_spawnLinkedType1Obj3(void) {
    LinkedSpawnResult_battle_spawnLinkedType1Obj3 res = spawn_linked_type1_obj3(R1, R2, R3, R4, R5);
    R0 = res.obj;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_ADD(res.obj, 0);
    RETURN_TO_CALLER();
}

/* ── battle_setObjectPhase8_80B8A0A ── */
/* Reset a battle object's state-action phase to 8 (marks the phase initialized),
 * unless the object pointer is null. */
static void reset_battle_object_phase_sub_80B8A0A(u32 object) {
    if (object != 0)
        ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, 8);
}

/* battle_setObjectPhase8_80B8A0A(r0 = battle object pointer) -> nothing */
Next battle_setObjectPhase8_80B8A0A(void) {
    reset_battle_object_phase_sub_80B8A0A(R0);
    RETURN_TO_CALLER();
}

/* ── t1_0x5_tempAttackObject_80B8CD8 ── */
/* register form: tail-dispatch to the temp-attack object's state handler.
 * battle_initNaviSprite_80B8CF8 / battleObject_syncSpriteFromOwner_80B8DA6 / object_freeMemory have no typed C interface yet. */
static void call_temp_attack_handler(u32 state, u32 handler_addr, u32 obj_ptr) {
    R0 = state;
    R1 = handler_addr;
    R5 = obj_ptr;
    switch (state) {
    case 0: GUEST_CALL(battle_initNaviSprite_80B8CF8);      break;
    case 4: GUEST_CALL(battleObject_syncSpriteFromOwner_80B8DA6);      break;
    case 8: GUEST_CALL(object_freeMemory); break;
    }
}

/* Jump-table dispatch: look up the handler for the object's current state
 * and tail-call it, passing state in r0 and handler address in r1. */
static void temp_attack_dispatch(u32 obj_ptr) {
    u32 state = (u32)LD8(obj_ptr + oBattleObject_CurState);
    u32 handler_addr = LD32(A_off_80B8CEC + state);
    call_temp_attack_handler(state, handler_addr, obj_ptr);
}

Next t1_0x5_tempAttackObject_80B8CD8(void) {
    temp_attack_dispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initNaviSprite_80B8CF8 ── */
/* Navi/battle-sprite spawn table: each entry is 5 bytes.
 * [0] sprite tile ID, [1] animation data, [2] palette base,
 * [3] transform sprite ID, [4] arm-position index. */
#define NAVI_SPRITE_TABLE       A_byte_80B8BD4
#define SPRITE_POOL_DEFAULT     0x80
#define PARAM_GLIDE             0xF
#define NAMEID_ROLL_FIRST       0x1AC
#define NAMEID_ROLL_LAST        0x1B5
#define TRANSFORM_SPRITE_ID     0xF8
#define NAMEID_GLIDE_NO_ARM     0x1A0
#define NAMEID_GLIDE_ARM_A      0x1B6

/* ------------------------------------------------------------------ */

/* register form: sprite_load is called with R4 = table entry in the original;
 * the callee may read R4 internally, and the caller's R4 is protected by push/pop. */
static void call_sprite_load(u32 pool, u32 tileID, u32 animData, u32 tableEntry) {
    R0 = pool;
    R1 = tileID;
    R2 = animData;
    R4 = tableEntry;
    GUEST_CALL(sprite_load);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_sprite_loadAnimationData(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_sprite_noShadow(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls GetBattleNaviStatsByte outside this file, which has no typed C interface yet */
static u8 call_GetBattleNaviStatsByte(u8 alliance, u32 statOffset) {
    R0 = alliance;
    R1 = statOffset;
    GUEST_CALL(GetBattleNaviStatsByte);
    return (u8)R0;
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_sprite_setAnimation(u32 animID) {
    R0 = animID;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void call_sprite_setPalette(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: original passes arm-index from [r4,#4] and table ptr in R4
 * to getBattleArmPositionMaybe_8018810, which returns X in R0, Y in R1 */
static void call_get_arm_position(u32 tableEntry, u32 nameID, u32 armIdx,
                                  u8 alliance, u8 dirFlip,
                                  u32 *outX, u32 *outY) {
    R0 = nameID;
    R1 = armIdx;
    R2 = alliance;
    R3 = dirFlip;
    R4 = tableEntry;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    *outX = R0;
    *outY = R1;
}

/* register form: battleObject_syncSpriteFromOwner_80B8DA6 reads R4 (table entry) internally; original keeps R4
 * = table entry until after the pop restores the caller's value */
static void call_post_init_sub_80B8DA6(u32 tableEntry) {
    R4 = tableEntry;
    GUEST_CALL(battleObject_syncSpriteFromOwner_80B8DA6);
}

/* ------------------------------------------------------------------ */

/* Spawn and initialise a battle-navi sprite from the per-Param1 entry in the
 * navi-sprite table, set animation, palette, arm/velocity offset, and state. */
static void init_battle_navi_sprite(u32 obj) {
    u32 param1 = LD8(obj + oBattleObject_Param1);
    u32 entry  = NAVI_SPRITE_TABLE + param1 * 5;

    /* Load sprite, animation data, disable shadow. */
    call_sprite_load(SPRITE_POOL_DEFAULT, LD8(entry), LD8(entry + 1), entry);
    call_sprite_loadAnimationData();
    call_sprite_noShadow();

    /* Determine sprite ID: roll-family navis that are currently transformed
     * get a fixed override (0xF8); otherwise use the table's byte [3]. */
    u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
    u32 nameID  = LD16(related + oBattleObject_NameID);

    u8 sprId = LD8(entry + 3);
    if (nameID >= NAMEID_ROLL_FIRST && nameID <= NAMEID_ROLL_LAST) {
        u8 alliance  = LD8(obj + oBattleObject_Alliance);
        u8 transform = call_GetBattleNaviStatsByte(alliance, oNaviStats_Transformation);
        if (transform)
            sprId = TRANSFORM_SPRITE_ID;
    }
    ST8(obj + oBattleObject_DirectionAngle, sprId);

    /* Set initial animation from Param2. */
    u8 anim = LD8(obj + oBattleObject_Param2);
    ST8(obj + oBattleObject_CurAnim, anim);
    ST8(obj + oBattleObject_CurAnimCopy, anim);
    call_sprite_setAnimation(anim);
    call_sprite_loadAnimationData();

    /* Mark object as visible (flag bit 1). */
    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | 2);

    /* Palette: table base + per-object Param4 offset. */
    call_sprite_setPalette(LD8(entry + 2) + LD8(obj + oBattleObject_Param4));

    /* Reset velocities, then compute arm/velocity offset (16.16 fixed-point). */
    ST32(obj + oBattleObject_XVelocity, 0);
    ST32(obj + oBattleObject_ZVelocity, 0);

    if (param1 == PARAM_GLIDE) {
        /* Glide-type spawn: hard-coded offsets per related navi nameID. */
        if (nameID != NAMEID_GLIDE_NO_ARM) {
            u32 ax, az;
            if (nameID == NAMEID_GLIDE_ARM_A) {
                ax = 0xB;
                az = (u32)(s32)(-7);
            } else {
                ax = 0;
                az = 0xD;
            }
            ST32(obj + oBattleObject_XVelocity, ax << 16);
            ST32(obj + oBattleObject_ZVelocity, az << 16);
        }
    } else {
        /* Normal spawn: arm index from table byte [4] drives position lookup. */
        u8 armIdx = LD8(entry + 4);
        if (armIdx != 0) {
            u32 ax, az;
            call_get_arm_position(entry, nameID, armIdx,
                                  LD8(obj + oBattleObject_Alliance),
                                  LD8(obj + oBattleObject_DirectionFlip),
                                  &ax, &az);
            ST32(obj + oBattleObject_XVelocity, ax << 16);
            ST32(obj + oBattleObject_ZVelocity, az << 16);
        }
    }

    /* Transition into the update state and run post-init. */
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    call_post_init_sub_80B8DA6(entry);
}

/* ------------------------------------------------------------------ */

/* battle_initNaviSprite_80B8CF8(obj = R5) -> r0-r3 (from battleObject_syncSpriteFromOwner_80B8DA6), nzcv; preserves caller's r4. */
Next battle_initNaviSprite_80B8CF8(void) {
    u32 saved_r4 = R4;
    init_battle_navi_sprite(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_syncSpriteFromOwner_80B8DA6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_getColorShader has no typed C interface yet */
static inline u32 call_sprite_getColorShader_battleObject_syncSpriteFromOwner_80B8DA6(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getColorShader);
    return R0;
}

/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline void call_sprite_setColorShader_battleObject_syncSpriteFromOwner_80B8DA6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
}

typedef struct { u32 r1; } call_sprite_getFinalPalette_result_battleObject_syncSpriteFromOwner_80B8DA6;
/* register form: generated wrapper: sprite_getFinalPalette has no typed C interface yet */
static inline call_sprite_getFinalPalette_result_battleObject_syncSpriteFromOwner_80B8DA6 call_sprite_getFinalPalette_battleObject_syncSpriteFromOwner_80B8DA6(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getFinalPalette);
    return (call_sprite_getFinalPalette_result_battleObject_syncSpriteFromOwner_80B8DA6){ R1 };
}

typedef struct { u32 r0, r2; } call_sprite_getMosaicScalingParameters_result_battleObject_syncSpriteFromOwner_80B8DA6;
/* register form: generated wrapper: sprite_getMosaicScalingParameters has no typed C interface yet */
static inline call_sprite_getMosaicScalingParameters_result_battleObject_syncSpriteFromOwner_80B8DA6 call_sprite_getMosaicScalingParameters_battleObject_syncSpriteFromOwner_80B8DA6(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getMosaicScalingParameters);
    return (call_sprite_getMosaicScalingParameters_result_battleObject_syncSpriteFromOwner_80B8DA6){ R0, R2 };
}

typedef struct { u32 r7; } call_sprite_setAlpha_result_battleObject_syncSpriteFromOwner_80B8DA6;
/* register form: generated wrapper: sprite_setAlpha has no typed C interface yet */
static inline call_sprite_setAlpha_result_battleObject_syncSpriteFromOwner_80B8DA6 call_sprite_setAlpha_battleObject_syncSpriteFromOwner_80B8DA6(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setAlpha);
    return (call_sprite_setAlpha_result_battleObject_syncSpriteFromOwner_80B8DA6){ R7 };
}

/* register form: generated wrapper: sprite_getFlip has no typed C interface yet */
static inline u32 call_sprite_getFlip(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getFlip);
    return R0;
}

typedef struct { u32 r2, r3; bool c, v; } call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip_battleObject_syncSpriteFromOwner_80B8DA6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battleObject_syncSpriteFromOwner_80B8DA6;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_syncSpriteFromOwner_80B8DA6 call_battle_isTimeStop_battleObject_syncSpriteFromOwner_80B8DA6(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_syncSpriteFromOwner_80B8DA6){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isPaused_result_battleObject_syncSpriteFromOwner_80B8DA6;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battleObject_syncSpriteFromOwner_80B8DA6 call_battle_isPaused_battleObject_syncSpriteFromOwner_80B8DA6(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battleObject_syncSpriteFromOwner_80B8DA6){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_updateSprite_result_battleObject_syncSpriteFromOwner_80B8DA6;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_battleObject_syncSpriteFromOwner_80B8DA6 call_object_updateSprite_battleObject_syncSpriteFromOwner_80B8DA6(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_battleObject_syncSpriteFromOwner_80B8DA6){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Helper for sprite_setFinalPalette, which has no generated wrapper.
 * register form: the callee takes its arguments in r0 (owner) and r1 (palette). */
static void call_sprite_setFinalPalette_raw(u32 owner, u32 palette) {
    R0 = owner;
    R1 = palette;
    GUEST_CALL(sprite_setFinalPalette);
}

/* battleObject_syncSpriteFromOwner_80B8DA6: 080B8DA6-080B8E30
 * Copies the owner's sprite position (plus this object's velocity and a height
 * offset) into this object, merges the owner's bit 1 flag, and syncs the owner's
 * sprite appearance to this object's sprite. Then it updates this object's sprite
 * unless time is stopped or the battle is paused. If the extra-vars target is
 * empty, the object is marked destroyed instead. Returns the object pointer, which
 * object_updateSprite may change. */
static u32 sync_sprite_from_owner(u32 obj) {
    u32 owner = LD32(obj + oBattleObject_RelatedObject1Ptr);

    /* Position: owner position + own velocity, with Y and Z lowered by a height
     * offset taken from the signed byte at +0xC, shifted into the high halfword. */
    u32 posX = LD32(owner + 0x34) + LD32(obj + oBattleObject_XVelocity);
    u32 posY = LD32(owner + 0x38);
    u32 posZ = LD32(owner + 0x3C) + LD32(obj + oBattleObject_ZVelocity);
    u32 heightOffset = (u32)LDS8(obj + 0xC) << 16;
    posY -= heightOffset;
    posZ -= heightOffset;
    ST32(obj + 0x34, posX);
    ST32(obj + 0x38, posY);
    ST32(obj + 0x3C, posZ);

    /* Bit 1 of the flags is copied from the owner; the other bits stay. */
    u32 flags = (LD8(obj + oObjectHeader_Flags) & ~2u)
              | (LD8(owner + oObjectHeader_Flags) & 2u);
    ST8(obj + oObjectHeader_Flags, flags);

    /* Copy the owner's sprite look (colour shader, palette, alpha, flip) to this object. */
    call_sprite_setColorShader_battleObject_syncSpriteFromOwner_80B8DA6(
        call_sprite_getColorShader_battleObject_syncSpriteFromOwner_80B8DA6(LD32(obj + oBattleObject_RelatedObject1Ptr)), obj);

    {
        u32 spriteOwner = LD32(obj + oBattleObject_RelatedObject1Ptr);
        /* r0 still holds the owner after the getter, as in the original. */
        u32 palette = call_sprite_getFinalPalette_battleObject_syncSpriteFromOwner_80B8DA6(spriteOwner).r1;
        call_sprite_setFinalPalette_raw(spriteOwner, palette);
    }

    {
        call_sprite_getMosaicScalingParameters_result_battleObject_syncSpriteFromOwner_80B8DA6 mosaic =
            call_sprite_getMosaicScalingParameters_battleObject_syncSpriteFromOwner_80B8DA6(LD32(obj + oBattleObject_RelatedObject1Ptr));
        call_sprite_setAlpha_battleObject_syncSpriteFromOwner_80B8DA6(mosaic.r0, mosaic.r2, obj);
    }

    {
        u32 flip = call_sprite_getFlip(LD32(obj + oBattleObject_RelatedObject1Ptr));
        call_sprite_setFlip_battleObject_syncSpriteFromOwner_80B8DA6(flip, obj);
    }

    /* No extra-vars target: mark this object as destroyed. */
    u32 extraVars = LD32(obj + oBattleObject_ExtraVars);
    if (LD32(extraVars) == 0) {
        ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) & ~2u);
        ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
        return obj;
    }

    /* The time-stop check is skipped when Param3 is set. Z clear means time is stopped. */
    if (LD8(obj + oBattleObject_Param3) == 0) {
        if (!call_battle_isTimeStop_battleObject_syncSpriteFromOwner_80B8DA6().z)
            return obj;
    }

    /* Z clear means the battle is paused. */
    if (!call_battle_isPaused_battleObject_syncSpriteFromOwner_80B8DA6().z)
        return obj;

    return call_object_updateSprite_battleObject_syncSpriteFromOwner_80B8DA6(obj).r5;
}

Next battleObject_syncSpriteFromOwner_80B8DA6(void) {
    R5 = sync_sprite_from_owner(R5);
    RETURN_TO_CALLER();
}

/* ── spawn_t1_0x5_tempAttackObject_80B8E30 ── */
/* register form: calls object_spawnType1 outside this file, which has no typed C interface yet */
static u32 call_spawn_type1(u32 x, u32 y, u32 z, u32 params, u32 *leftover_r2) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = 5;
    R1 = x;
    R2 = y;
    R3 = z;
    R4 = params;
    GUEST_CALL(object_spawnType1);
    u32 result = R5;
    *leftover_r2 = R2;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return result;
}

typedef struct {
    u32 object;    /* spawned pointer (0 on failure) */
    u32 r1;        /* final r1: 0x14 on success, caller's original r0 on failure */
    u32 r2;        /* final r2: header flags on success, callee leftover on failure */
    u32 nz_value;  /* value for the last flag-setting instruction */
    u32 c_flag;    /* C flag: 0 on both paths (original uses ADDS/MOVS that clears C) */
} SpawnResult;

/* Spawn a temporary attack object (type 1, index 5), link it to a related
 * object, inherit panel position and alliance, and set header flag bits 0x14.
 * Writes the result pointer to *result_addr (caller's r7). */
static SpawnResult spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                     u32 related_obj, u32 result_addr,
                                     u32 orig_r0) {
    u32 leftover_r2;
    u32 obj = call_spawn_type1(x, y, z, params, &leftover_r2);

    SpawnResult res;
    res.object = obj;

    if (obj != 0) {
        /* Link the new object back to its related object */
        ST32(obj + oBattleObject_RelatedObject1Ptr, related_obj);
        /* Store the result pointer as ExtraVars */
        ST32(obj + oBattleObject_ExtraVars, result_addr);

        /* Inherit panel position and alliance/direction from the related object */
        u16 panel = LD16(related_obj + oBattleObject_PanelXY);
        ST16(obj + oBattleObject_PanelXY, panel);
        u16 alliance = LD16(related_obj + oBattleObject_AllianceAndDirectionFlip);
        ST16(obj + oBattleObject_AllianceAndDirectionFlip, alliance);

        /* Set flag bits 0x14 on the object header */
        u8 flags = LD8(obj + oObjectHeader_Flags) | 0x14;
        ST8(obj + oObjectHeader_Flags, flags);

        res.r1 = 0x14;
        res.r2 = (u32)flags;
        res.nz_value = (u32)flags;
        res.c_flag = 0;  /* C cleared by the original's flag-setting sequence */
    } else {
        res.r1 = orig_r0;
        res.r2 = leftover_r2;
        res.nz_value = 0;
        res.c_flag = 0;  /* C cleared by mov r0, r5 (ADDS encoding) */
    }

    /* Publish the spawned pointer (or 0) to the caller's result slot */
    ST32(result_addr, obj);

    return res;
}

/* spawn_t1_0x5_tempAttackObject_80B8E30
 * (r1=x, r2=y, r3=z, r4=params, r5=related_obj, r7=result_addr,
 *  r0=orig_r0 [restored into r1 on failure], r6=saved) */
Next spawn_t1_0x5_tempAttackObject_80B8E30(void) {
    SpawnResult res = spawn_temp_attack(R1, R2, R3, R4, R5, R7, R0);
    R0 = res.object;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_NZ(res.nz_value);
    /* The original's "mov r0, r5" uses ADDS encoding (clears C and V);
       the final ORRS only sets N/Z, so C stays 0 from that ADDS. */
    cpu.c = res.c_flag;
    cpu.v = 0;
    RETURN_TO_CALLER();
}

/* ── battle_resetObjectPhaseCounter_80B8E58 ── */
/* Clear a battle object's state-action phase counter, marking the current
 * phase as not yet initialized. Does nothing if the object pointer is NULL.
 *
 * Register behaviour of the original:
 *   - object == NULL: only "tst r0, r0" runs, so r1 is left unchanged and the
 *     flags come from r0 (which is 0 here, since the branch was taken).
 *   - object != NULL: r1 = 8, the value is stored, and the flags come from
 *     "mov r1, #8" (i.e. from the value 8).
 * The flag-source value is returned alongside r1 so the adapter can set the
 * flags without branching. */
typedef struct {
    u32 r1;        /* value the original leaves in r1 */
    u32 flag_val;  /* value whose N/Z the original's last flag-setting op produced */
} PhaseResetResult;

static PhaseResetResult reset_battle_object_phase_sub_80B8E58(u32 obj, u32 r1_in) {
    PhaseResetResult result;
    if (obj == 0) {
        result.r1 = r1_in;   /* r1 untouched on the skip path */
        result.flag_val = 0; /* tst r0, r0 with r0 == 0 */
    } else {
        ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, 8);
        result.r1 = 8;
        result.flag_val = 8; /* mov r1, #8 */
    }
    return result;
}

/* battle_resetObjectPhaseCounter_80B8E58(r0 = battle object) -> nz, r1 */
Next battle_resetObjectPhaseCounter_80B8E58(void) {
    PhaseResetResult result = reset_battle_object_phase_sub_80B8E58(R0, R1);
    R1 = result.r1;
    SET_FLAGS_NZ(result.flag_val);
    RETURN_TO_CALLER();
}

/* ── battle_setObjectAnim ── */
/* Set the current animation on a battle object and mark its shadow copy
 * dirty (0xFF). Passing a null object pointer leaves the anim value
 * untouched -- the original falls straight through and returns r1 as-is. */
static u32 battle_set_object_anim(u32 object, u32 anim) {
    if (object == 0)
        return anim;
    ST8(object + oBattleObject_CurAnim, anim);
    ST8(object + oBattleObject_CurAnimCopy, 0xFF);
    return 0xFF;
}

/* battle_setObjectAnim(r0 = object, r1 = anim) -> r1 */
Next battle_setObjectAnim(void) {
    R1 = battle_set_object_anim(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_setEntityField11FF ── */
/* Result of marking an object: the value left in r1 and the value that sets N/Z. */
typedef struct {
    u32 r1;
    u32 flagValue;
} SetField11Result;

/* Set byte 0x11 of an entity to 0xFF, doing nothing for a null entity.
 * For a null entity r1 is left as it was and the flags reflect the null pointer (Z set);
 * otherwise r1 and the flags reflect the stored 0xFF. */
static SetField11Result set_entity_field_11_ff(u32 entity, u32 r1) {
    SetField11Result result;

    if (entity == 0) {
        result.r1 = r1;
        result.flagValue = entity;
        return result;
    }

    ST8(entity + 0x11, 0xFF);
    result.r1 = 0xFF;
    result.flagValue = 0xFF;
    return result;
}

/* battle_setEntityField11FF(r0 = entity or null) -> r1, nz */
Next battle_setEntityField11FF(void) {
    SetField11Result result = set_entity_field_11_ff(R0, R1);
    R1 = result.r1;
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── battle_objectRunCurActionHandler ── */
/* Call an action handler through its code address, with r0/r1 as the dispatcher leaves them. */
static void call_action_handler_battle_objectRunCurActionHandler(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle object's current action.
 * CurAction is a byte offset into the handler table (one word per action).
 * The handler still receives the object in r5. */
static void run_cur_action_handler(u32 object) {
    u32 action = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80B8F1C + action);

    call_action_handler_battle_objectRunCurActionHandler(action, handler);
}

/* battle_objectRunCurActionHandler(r5 = battle object); results are those of the handler */
Next battle_objectRunCurActionHandler(void) {
    run_cur_action_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitThenNextAction ── */
#define WAIT_FRAMES_battle_objectWaitThenNextAction 30
#define PHASE_WAITING_battle_objectWaitThenNextAction 4
#define NEXT_ACTION_battle_objectWaitThenNextAction 8

typedef struct {
    u32 r0;
    u32 r1;
    /* C and V are those of `cmpLhs - cmpRhs`; N and Z are those of nzValue. */
    u32 cmpLhs;
    u32 cmpRhs;
    u32 nzValue;
} WaitResult_battle_objectWaitThenNextAction;

/* First call: stop on animation 0 and start a 30-frame wait.
 * Later calls: count the timer down, then move on to the next action.
 * The first call leaves carry and overflow as they were, so they are passed in. */
static WaitResult_battle_objectWaitThenNextAction wait_then_next_action(u32 obj, u32 r1, bool carry, bool overflow) {
    WaitResult_battle_objectWaitThenNextAction result;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, PHASE_WAITING_battle_objectWaitThenNextAction);
        ST8(obj + oBattleObject_CurAnim, 0);
        ST32(obj + oBattleObject_TimerAndTimer2, WAIT_FRAMES_battle_objectWaitThenNextAction);

        result.r0 = WAIT_FRAMES_battle_objectWaitThenNextAction;
        result.r1 = PHASE_WAITING_battle_objectWaitThenNextAction;
        result.nzValue = WAIT_FRAMES_battle_objectWaitThenNextAction;

        /* Pick a comparison that reproduces the incoming carry and overflow. */
        if (carry) {
            result.cmpLhs = overflow ? 0x80000000u : 0;
            result.cmpRhs = overflow ? 1 : 0;
        } else {
            result.cmpLhs = overflow ? 0x7FFFFFFFu : 0;
            result.cmpRhs = overflow ? 0xFFFFFFFFu : 1;
        }
        return result;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(obj + oBattleObject_Timer, remaining);

    result.r0 = remaining;
    result.r1 = r1;
    result.cmpLhs = timer;
    result.cmpRhs = 1;
    result.nzValue = remaining;

    if ((s32)remaining <= 0) {
        /* Wait is over: next action, starting again from phase 0. */
        ST8(obj + oBattleObject_CurAction, NEXT_ACTION_battle_objectWaitThenNextAction);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
        result.nzValue = 0;
    }
    return result;
}

/* battle_objectWaitThenNextAction(r5 = battle object) -> r0, r1, flags */
Next battle_objectWaitThenNextAction(void) {
    WaitResult_battle_objectWaitThenNextAction result = wait_then_next_action(R5, R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_objectDelayStep ── */
/* r0 as left by the step (it also gives N/Z), plus a compare pair that yields C/V. */
typedef struct {
    u32 value;
    u32 cmpLhs;
    u32 cmpRhs;
} DelayStepResult_battle_objectDelayStep;

/* Build operands for a CMP that leaves C and V exactly as given. */
static void keep_carry_overflow_battle_objectDelayStep(DelayStepResult_battle_objectDelayStep *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmpLhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        result->cmpRhs = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result->cmpLhs = 0;
        result->cmpRhs = carry ? 0u : 1u;
    }
}

/* Battle object action step: hold animation 0xA for 20 frames, then switch to action 0xC. */
static DelayStepResult_battle_objectDelayStep delay_step(u32 object, bool carry, bool overflow) {
    DelayStepResult_battle_objectDelayStep result;

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        /* first frame: start the animation and the countdown */
        ST8(object + oBattleObject_CurPhase, 4);
        ST8(object + oBattleObject_CurAnim, 0xA);
        ST16(object + oBattleObject_Timer, 0x14);
        result.value = 0x14;
        keep_carry_overflow_battle_objectDelayStep(&result, carry, overflow);
        return result;
    }

    u32 timer = LD16(object + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(object + oBattleObject_Timer, remaining);
    result.value = remaining;
    result.cmpLhs = timer;
    result.cmpRhs = 1;

    if ((s32)remaining <= 0) {
        /* delay over: move to the next action and reset its phase */
        ST8(object + oBattleObject_CurAction, 0xC);
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.value = 0;
    }
    return result;
}

/* battle_objectDelayStep(r5 = battle object) -> r0, flags */
Next battle_objectDelayStep(void) {
    DelayStepResult_battle_objectDelayStep result = delay_step(R5, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.value;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.value);
    RETURN_TO_CALLER();
}

/* ── battle_objectPlayAnimAndWaitAction10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_damageObjectColumn_result;
/* register form: generated wrapper: battle_damageObjectColumn has no typed C interface yet */
static inline call_battle_damageObjectColumn_result call_battle_damageObjectColumn(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_damageObjectColumn);
    return (call_battle_damageObjectColumn_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_objectPlayAnimAndWaitAction10;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_objectPlayAnimAndWaitAction10 call_PlaySoundEffect_battle_objectPlayAnimAndWaitAction10(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_objectPlayAnimAndWaitAction10){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Final r0 of the action, plus a compare (cmp_a - cmp_b) whose C and V flags
 * are the ones the original leaves behind. N and Z follow r0. */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
} AnimWaitResult;

/* Choose compare operands that produce the given carry and overflow flags. */
static void compare_operands_for(bool carry, bool overflow, AnimWaitResult *result) {
    if (overflow) {
        result->cmp_a = carry ? 0x80000000u : 0x7FFFFFFFu;
        result->cmp_b = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result->cmp_a = 0;
        result->cmp_b = carry ? 0u : 1u;
    }
}

/* Battle object action: on the first frame, start animation 0xB, damage the
 * object's column and play a sound; then wait out the timer and switch to
 * action 0x10. */
static AnimWaitResult play_anim_and_wait_action10(u32 obj) {
    AnimWaitResult result;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 4);
        ST8(obj + oBattleObject_CurAnim, 0xB);

        call_battle_damageObjectColumn_result column = call_battle_damageObjectColumn(obj);
        call_PlaySoundEffect_result_battle_objectPlayAnimAndWaitAction10 sound = call_PlaySoundEffect_battle_objectPlayAnimAndWaitAction10(0x80 + 0xFF, column.r2);

        result.r0 = 0x3C;
        ST16(obj + oBattleObject_Timer, result.r0);
        compare_operands_for(sound.c, sound.v, &result);   /* flags left by the sound call */
        return result;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    result.r0 = timer - 1;
    result.cmp_a = timer;
    result.cmp_b = 1;
    ST16(obj + oBattleObject_Timer, result.r0);

    if ((s32)result.r0 < 0) {
        /* Wait is over: move on to the next action, restarting at phase 0. */
        ST8(obj + oBattleObject_CurAction, 0x10);
        result.r0 = 0;
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, result.r0);
    }
    return result;
}

Next battle_objectPlayAnimAndWaitAction10(void) {
    AnimWaitResult result = play_anim_and_wait_action10(R5);
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objectTimedSelfDestruct ── */
#define SELF_DESTRUCT_PHASE_COUNTING 4
#define SELF_DESTRUCT_ANIM           4
#define SELF_DESTRUCT_DELAY          3

typedef struct {
    u32 r0;           /* last value left in r0; N/Z come from it */
    u32 r1;
    bool countedDown; /* the timer was decremented on this call */
    u32 oldTimer;     /* timer value before the decrement */
} SelfDestructResult;

/* Timed self-destruct for a battle object: the first call starts the animation
 * and a short timer; later calls count it down. When the timer underflows, the
 * object's collision is disabled and it switches to the destroy state. */
static SelfDestructResult timed_self_destruct(u32 obj, u32 r1) {
    SelfDestructResult result = { 0, r1, false, 0 };

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, SELF_DESTRUCT_PHASE_COUNTING);
        ST8(obj + oBattleObject_CurAnim, SELF_DESTRUCT_ANIM);
        /* word write: sets Timer and clears Timer2 */
        ST32(obj + oBattleObject_TimerAndTimer2, SELF_DESTRUCT_DELAY);
        result.r0 = SELF_DESTRUCT_DELAY;
        result.r1 = SELF_DESTRUCT_PHASE_COUNTING;
        return result;
    }

    result.countedDown = true;
    result.oldTimer = LD16(obj + oBattleObject_Timer);
    result.r0 = result.oldTimer - 1;
    ST16(obj + oBattleObject_Timer, result.r0);

    if ((s32)result.r0 < 0) {
        u32 collision = LD32(obj + oBattleObject_CollisionDataPtr);

        ST8(collision + oCollisionData_Enabled, 0);
        ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
        result.r0 = CUR_STATE_DESTROY;
        result.r1 = collision;
    }
    return result;
}

/* register form: C and V keep the caller's values on the start-up path but come
 * from the timer subtraction on the countdown path, so setting them is conditional. */
static void set_countdown_carry_overflow(bool countedDown, u32 oldTimer) {
    if (countedDown)
        SET_FLAGS_CMP(oldTimer, 1);
}

/* battle_objectTimedSelfDestruct(r5 = battle object) -> r0, r1, flags */
Next battle_objectTimedSelfDestruct(void) {
    SelfDestructResult result = timed_self_destruct(R5, R1);
    R0 = result.r0;
    R1 = result.r1;
    set_countdown_carry_overflow(result.countedDown, result.oldTimer);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_damageObjectColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_isValidPanel_result_battle_damageObjectColumn;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_battle_damageObjectColumn call_object_isValidPanel_battle_damageObjectColumn(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_battle_damageObjectColumn){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_battle_spawnObject21_result;
/* register form: generated wrapper: battle_spawnObject21 has no typed C interface yet */
static inline call_battle_spawnObject21_result call_battle_spawnObject21(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnObject21);
    return (call_battle_spawnObject21_result){ R1, R2, R3, R5, R7 };
}

/* Spawn a battle object (battle_spawnObject21) on each valid panel of the 3-panel column
 * centred on `object`: the row above it, its own row and the row below.
 * Returns what the original leaves in r1: the spawn's r1 if the bottom panel was valid,
 * else the bottom panel's row. */
static u32 damage_object_column(u32 object) {
    u32 r1 = 0;

    for (s32 row = 0; row < 3; row++) {
        u32 panelX = LD8(object + oBattleObject_PanelX);
        u32 panelY = LD8(object + oBattleObject_PanelY) - 1 + row;

        r1 = panelY;
        if (call_object_isValidPanel_battle_damageObjectColumn(panelX, panelY).r0 == 0)
            continue;

        /* The spawn's parameters depend on which side the attacker is on. */
        u32 spawnArg = 0;
        u32 variant = 1;
        if (LD8(object + oBattleObject_Alliance) != 0) {
            spawnArg = 7;
            variant = 0;
        }

        u32 element = LD8(object + oBattleObject_Element);
        u32 damage = LD32(object + oBattleObject_DamageAndStaminaDamageCounterDisabler);
        r1 = call_battle_spawnObject21(spawnArg, panelY, element, 4,
                                       (variant << 8) | 4, object, damage).r1;
    }

    return r1;
}

/* battle_damageObjectColumn(r5 = battle object) */
Next battle_damageObjectColumn(void) {
    u32 savedR4 = R4, savedR6 = R6;    /* the spawn call uses r4 and r6 as arguments */
    R1 = damage_object_column(R5);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_objWaitTimerThenSetAction ── */
typedef struct {
    u32 r0;        /* value left in r0; N and Z follow it on every path */
    bool ticked;   /* the timer was counted down (this sets C and V) */
    u32 oldTimer;  /* timer value before the countdown */
} WaitTimerResult;

/* First call: start the wait animation and arm a 10-frame timer.
 * Later calls: count the timer down, and when it runs out switch the object
 * to action 0xC with its phase reset. */
static WaitTimerResult wait_timer_then_set_action(u32 obj) {
    WaitTimerResult result = { 0, false, 0 };
    u32 timer;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 4);
        ST8(obj + oBattleObject_CurAnim, 0xF);
        ST16(obj + oBattleObject_Timer, 0xA);
        result.r0 = 0xA;
        return result;
    }

    result.ticked = true;
    result.oldTimer = LD16(obj + oBattleObject_Timer);
    timer = result.oldTimer - 1;
    ST16(obj + oBattleObject_Timer, timer);
    if ((s32)timer > 0) {
        result.r0 = timer;
        return result;
    }

    ST8(obj + oBattleObject_CurAction, 0xC);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    result.r0 = 0;
    return result;
}

/* register form: C and V come from the countdown's subtraction, but must keep
 * their incoming values when no countdown happened */
static void set_countdown_flags(bool ticked, u32 oldTimer) {
    if (ticked)
        SET_FLAGS_CMP(oldTimer, 1);
}

/* battle_objWaitTimerThenSetAction(r5 = battle object) -> r0, nz, c, v */
Next battle_objWaitTimerThenSetAction(void) {
    WaitTimerResult result = wait_timer_then_set_action(R5);
    R0 = result.r0;
    set_countdown_flags(result.ticked, result.oldTimer);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_coneAttackPhaseUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_forEachConePanel_result;
/* register form: generated wrapper: battle_forEachConePanel has no typed C interface yet */
static inline call_battle_forEachConePanel_result call_battle_forEachConePanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_forEachConePanel);
    return (call_battle_forEachConePanel_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CONE_ATTACK_SETUP_PHASE   = 4,
    CONE_ATTACK_WINDUP_ANIM   = 0x15,
    CONE_ATTACK_RECOVER_ANIM  = 0x10,
    CONE_ATTACK_DURATION      = 0x3C,
    CONE_ATTACK_RECOVER_TIME  = 0x34,
    CONE_ATTACK_NEXT_ACTION   = 0x10
};

/* r0 and the flags as the phase update leaves them. carryLhs + carryRhs is an
 * addition that produces the final C and V flags. */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 carryLhs;
    u32 carryRhs;
} ConeAttackResult;

/* Pick addition operands that yield the requested carry and overflow flags. */
static void set_carry_overflow(ConeAttackResult *result, bool carry, bool overflow) {
    if (carry) {
        result->carryLhs = overflow ? 0x80000000u : 0xFFFFFFFFu;
        result->carryRhs = overflow ? 0x80000000u : 1;
    } else {
        result->carryLhs = overflow ? 0x7FFFFFFFu : 0;
        result->carryRhs = overflow ? 1 : 0;
    }
}

/* Cone attack: on the first frame, start the attack animation and process the
 * cone's panels. Afterwards count down, switch to the recovery animation near
 * the end, and move to the next action once the timer runs out. */
static ConeAttackResult update_cone_attack_phase(u32 obj) {
    ConeAttackResult result;
    u32 phase = LD8(obj + oBattleObject_CurPhase);
    u32 timer;

    if (phase == 0) {
        ST8(obj + oBattleObject_CurPhase, CONE_ATTACK_SETUP_PHASE);
        ST8(obj + oBattleObject_CurAnim, CONE_ATTACK_WINDUP_ANIM);
        call_battle_forEachConePanel_result panels = call_battle_forEachConePanel(obj);
        ST16(obj + oBattleObject_Timer, CONE_ATTACK_DURATION);

        result.r0 = CONE_ATTACK_DURATION;
        result.nzValue = CONE_ATTACK_DURATION;
        /* C and V are left over from the panel walk */
        set_carry_overflow(&result, panels.c, panels.v);
        return result;
    }

    timer = (u32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);

    /* the timer comparisons always leave C set and V clear */
    set_carry_overflow(&result, true, false);
    result.r0 = timer;
    result.nzValue = timer;

    if (timer == CONE_ATTACK_RECOVER_TIME) {
        ST8(obj + oBattleObject_CurAnim, CONE_ATTACK_RECOVER_ANIM);
        result.r0 = CONE_ATTACK_RECOVER_ANIM;
        result.nzValue = CONE_ATTACK_RECOVER_ANIM;
    } else if ((s32)timer < 0) {
        ST8(obj + oBattleObject_CurAction, CONE_ATTACK_NEXT_ACTION);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
        result.nzValue = 0;
    }
    return result;
}

/* battle_coneAttackPhaseUpdate(r5 = battle object) */
Next battle_coneAttackPhaseUpdate(void) {
    ConeAttackResult result = update_cone_attack_phase(R5);
    R0 = result.r0;
    SET_FLAGS_ADD(result.carryLhs, result.carryRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_objectDelayThenDestroyState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_runObjectTeardownByNameID_result_battle_objectDelayThenDestroyState;
/* register form: generated wrapper: battle_runObjectTeardownByNameID has no typed C interface yet */
static inline call_battle_runObjectTeardownByNameID_result_battle_objectDelayThenDestroyState call_battle_runObjectTeardownByNameID_battle_objectDelayThenDestroyState(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_runObjectTeardownByNameID);
    return (call_battle_runObjectTeardownByNameID_result_battle_objectDelayThenDestroyState){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* What the state handler leaves behind: r0, r1 and the condition flags. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;   /* value whose sign/zero give the final N and Z */
    bool carry;
    bool overflow;
} DelayDestroyResult;

/* Operand pairs for which ADDS produces a given carry/overflow, indexed by carry * 2 + overflow. */
static const u32 sFlagAddLhs[4] = { 0, 0x7FFFFFFF, 0xFFFFFFFF, 0x80000000 };
static const u32 sFlagAddRhs[4] = { 0, 1, 1, 0x80000000 };

/* Object state: play animation 4, wait out a short timer, then tear the object down,
 * disable its collision and move it to the destroy state. */
static DelayDestroyResult delay_then_destroy(u32 object, u32 r1, bool carry, bool overflow) {
    DelayDestroyResult result;
    u32 timer;

    result.r1 = r1;
    result.carry = carry;
    result.overflow = overflow;

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        /* first tick: set up the animation and the delay */
        ST8(object + oBattleObject_CurPhase, 4);
        ST8(object + oBattleObject_CurAnim, 4);
        ST32(object + oBattleObject_TimerAndTimer2, 4);
        result.r0 = 4;
        result.r1 = 4;
        result.nzValue = 4;
        return result;
    }

    timer = LD16(object + oBattleObject_Timer);
    ST16(object + oBattleObject_Timer, timer - 1);

    if (timer != 0) {
        /* still waiting; flags are those of the decrement */
        result.r0 = timer - 1;
        result.nzValue = timer - 1;
        result.carry = true;
        result.overflow = false;
        return result;
    }

    /* delay over: run the object's teardown, then mark it for destruction */
    call_battle_runObjectTeardownByNameID_result_battle_objectDelayThenDestroyState teardown =
        call_battle_runObjectTeardownByNameID_battle_objectDelayThenDestroyState(2, 1, object);
    u32 collisionData = LD32(object + oBattleObject_CollisionDataPtr);

    ST8(collisionData + oCollisionData_Enabled, 0);
    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);

    result.r0 = CUR_STATE_DESTROY;
    result.r1 = collisionData;
    result.nzValue = CUR_STATE_DESTROY;
    result.carry = teardown.c;
    result.overflow = teardown.v;
    return result;
}

/* battle_objectDelayThenDestroyState(r5 = battle object) */
Next battle_objectDelayThenDestroyState(void) {
    DelayDestroyResult result = delay_then_destroy(R5, R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(sFlagAddLhs[result.carry * 2 + result.overflow],
                  sFlagAddRhs[result.carry * 2 + result.overflow]);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_forEachConePanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_forEachConePanel;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_forEachConePanel call_object_getFrontDirection_battle_forEachConePanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_forEachConePanel){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_80B9288_result;
/* register form: generated wrapper: sub_80B9288 has no typed C interface yet */
static inline call_sub_80B9288_result call_sub_80B9288(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sub_80B9288);
    return (call_sub_80B9288_result){ R1, R2, R3, R4, R5, R6, R7 };
}

enum {
    CONE_MIDDLE_PANELS = 3,  /* panels in the column two ahead */
    CONE_FAR_PANELS = 5      /* panels in the column three ahead */
};

/* Run sub_80B9288 on every panel of the cone in front of the object:
 * 1 panel one column ahead, 3 panels two columns ahead, 5 panels three
 * columns ahead, each column centred on the object's row.
 * The object's position is re-read for every panel.
 * Returns the final row count of the far column, which the caller's carry and
 * overflow flags come from. */
static u32 for_each_cone_panel(u32 obj) {
    /* column step towards the opponent's side */
    u32 front = call_object_getFrontDirection_battle_forEachConePanel(obj).r0;
    u32 row;

    {
        u32 x = LD8(obj + oBattleObject_PanelX) + front;
        u32 y = LD8(obj + oBattleObject_PanelY);
        call_sub_80B9288(x, y, obj);
    }

    for (row = 0; (s32)row < CONE_MIDDLE_PANELS; row++) {
        u32 x = LD8(obj + oBattleObject_PanelX) + 2 * front;
        u32 y = LD8(obj + oBattleObject_PanelY) - 1 + row;
        call_sub_80B9288(x, y, obj);
    }

    for (row = 0; (s32)row < CONE_FAR_PANELS; row++) {
        u32 x = LD8(obj + oBattleObject_PanelX) + 3 * front;
        u32 y = LD8(obj + oBattleObject_PanelY) - 2 + row;
        call_sub_80B9288(x, y, obj);
    }

    return row;
}

/* battle_forEachConePanel(r5 = battle object) -> flags c, v;
 * r1-r3 and r7 are left as the last sub_80B9288 call set them */
Next battle_forEachConePanel(void) {
    u32 rows_done = for_each_cone_panel(R5);
    SET_FLAGS_CMP(rows_done, CONE_FAR_PANELS);
    RETURN_TO_CALLER();
}

/* ── battle_reloadObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battle_reloadObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_reloadObjectSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_reloadObjectSprite call_sprite_load_battle_reloadObjectSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_reloadObjectSprite){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battle_reloadObjectSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_reloadObjectSprite call_sprite_loadAnimationData_battle_reloadObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_reloadObjectSprite){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow_battle_reloadObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_reloadObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battle_reloadObjectSprite;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battle_reloadObjectSprite call_sprite_setPalette_battle_reloadObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battle_reloadObjectSprite){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_reloadObjectSprite;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_reloadObjectSprite call_object_getFlip_battle_reloadObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_reloadObjectSprite){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result_battle_reloadObjectSprite;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_reloadObjectSprite call_sprite_setFlip_battle_reloadObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_reloadObjectSprite){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reload a battle object's sprite: snap it back to its panel on the ground,
 * load the sprite again, restart animation 0 with palette 0 and the object's
 * facing, then put the object into its update state.
 * Returns CUR_STATE_UPDATE, the value the original leaves in r0. */
static u32 reload_object_sprite(u32 obj) {
    u32 state = CUR_STATE_UPDATE;
    u32 flip;

    call_object_setCoordinatesFromPanels_battle_reloadObjectSprite(obj);
    ST32(obj + oBattleObject_Z, 0);

    call_sprite_load_battle_reloadObjectSprite(0x80, 8, 2, obj);
    call_sprite_loadAnimationData_battle_reloadObjectSprite(obj);
    call_sprite_hasShadow_battle_reloadObjectSprite(obj);

    ST8(obj + oBattleObject_CurAnim, 0);
    ST8(obj + oBattleObject_CurAnimCopy, 0);
    call_sprite_setAnimation_battle_reloadObjectSprite(0, obj);
    call_sprite_loadAnimationData_battle_reloadObjectSprite(obj);
    call_sprite_setPalette_battle_reloadObjectSprite(0, obj);

    flip = call_object_getFlip_battle_reloadObjectSprite(obj).r0;
    call_sprite_setFlip_battle_reloadObjectSprite(flip, obj);

    /* One word write covers the state, action, phase and phase-initialized bytes */
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, state);
    return state;
}

/* battle_reloadObjectSprite(r5 = battle object) -> r0, N/Z */
Next battle_reloadObjectSprite(void) {
    R0 = reload_object_sprite(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_runCustSwallow ── */
#define SWALLOW_PHASE_COUNTDOWN 4
#define SWALLOW_ANIM            0x12
#define SWALLOW_FRAMES          0xD
#define SWALLOW_NEXT_ACTION     0xC

typedef struct {
    u32 r0;           /* value left in r0 */
    u32 timerBefore;  /* timer before this frame's tick */
    bool ticked;      /* the countdown ran, so C and V come from timer - 1 */
} CustSwallowResult;

/* Start the swallow animation on the first frame, then count it down and
 * move the object on to its next action when the timer runs out. */
static CustSwallowResult run_cust_swallow(u32 obj) {
    CustSwallowResult result = { SWALLOW_FRAMES, 0, false };

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, SWALLOW_PHASE_COUNTDOWN);
        ST8(obj + oBattleObject_CurAnim, SWALLOW_ANIM);
        ST16(obj + oBattleObject_Timer, SWALLOW_FRAMES);
        return result;
    }

    result.timerBefore = LD16(obj + oBattleObject_Timer);
    result.ticked = true;
    result.r0 = result.timerBefore - 1;
    ST16(obj + oBattleObject_Timer, result.r0);

    if ((s32)result.r0 <= 0) {
        ST8(obj + oBattleObject_CurAction, SWALLOW_NEXT_ACTION);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
    }
    return result;
}

/* register form: the first-frame path must keep the caller's C and V flags, while the
 * countdown path sets them, so the flag update has to be conditional. */
Next battleObject_runCustSwallow(void) {
    CustSwallowResult result = run_cust_swallow(R5);
    if (result.ticked)
        SET_FLAGS_CMP(result.timerBefore, 1);
    R0 = result.r0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_applyElementToPanelRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; } call_object_getPanelRegion_result;
/* register form: generated wrapper: object_getPanelRegion has no typed C interface yet */
static inline call_object_getPanelRegion_result call_object_getPanelRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getPanelRegion);
    return (call_object_getPanelRegion_result){ R0, R1, R2, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; } call_sub_80D0F0C_result;
/* register form: generated wrapper: sub_80D0F0C has no typed C interface yet */
static inline call_sub_80D0F0C_result call_sub_80D0F0C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80D0F0C);
    return (call_sub_80D0F0C_result){ R0, R1, R2, R3, R5, R7 };
}

/* Table of panel-region shapes (u32 each), indexed by effect variant and alliance. */
#define REGION_SHAPE_TABLE      A_byte_80B94AC
#define PANEL_REGION_MODE       0x26    /* r4 argument of object_getPanelRegion */
#define FRAME_SIZE              0x24    /* 4-byte slot + 32-byte panel list */
#define PANEL_LIST_OFFSET       4

/* Operands of an ADDS that reproduces the original's final flags:
 *  - empty region: "adds r6, r0, #0; tst r6, r6" with r6 = 0 -> Z=1, N=0, C=0, V=0
 *  - after the loop: "cmp r6, #0" with r6 = -1             -> N=1, Z=0, C=1, V=0 */
typedef struct {
    u32 flagsLhs;
    u32 flagsRhs;
} panel_region_flags;

/* Apply the object's element to every panel of a region around it.
 * effectVariant selects the region shape (and, +1, the effect passed on to
 * sub_80D0F0C). */
static panel_region_flags apply_element_to_panel_region(u32 effectVariant, u32 obj) {
    panel_region_flags flags;

    /* register form: object_getPanelRegion writes the panel list into a
       buffer on the guest stack, whose guest address it receives in r7 */
    SP -= FRAME_SIZE;
    u32 panelList = SP + PANEL_LIST_OFFSET;

    u32 alliance = LD8(obj + oBattleObject_Alliance);
    u32 regionShape = LD32(REGION_SHAPE_TABLE + effectVariant * 8 + alliance * 4);

    call_object_getPanelRegion_result region = call_object_getPanelRegion(
        LD8(obj + oBattleObject_PanelX),
        LD8(obj + oBattleObject_PanelY),
        regionShape,
        0,
        PANEL_REGION_MODE,
        alliance,
        panelList);
    obj = region.r5;

    u32 panelCount = region.r0;
    if (panelCount == 0) {
        SP += FRAME_SIZE;
        flags.flagsLhs = 0;             /* zero, no carry */
        flags.flagsRhs = 0;
        return flags;
    }

    /* sub_80D0F0C receives whatever r3 the previous call left behind */
    u32 carriedR3 = region.r3;
    s32 i = (s32)panelCount - 1;
    do {
        u8 packed = LD8(panelList + (u32)i);       /* (y << 4) | x */
        u32 panelX = packed & 7;
        u32 panelY = packed >> 4;
        call_sub_80D0F0C_result hit = call_sub_80D0F0C(
            panelX,
            panelY,
            LD8(obj + oBattleObject_Element),
            carriedR3,
            effectVariant + 1,
            obj,
            LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler));
        carriedR3 = hit.r3;
        obj = hit.r5;
        i--;
    } while (i >= 0);

    SP += FRAME_SIZE;
    flags.flagsLhs = 0xFFFFFFFFu;       /* negative, carry set, no overflow */
    flags.flagsRhs = 0xFFFFFFFFu;
    return flags;
}

/* battle_applyElementToPanelRegion(r0 = effect variant, r5 = battle object) */
Next battle_applyElementToPanelRegion(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    panel_region_flags flags = apply_element_to_panel_region(R0, R5);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    SET_FLAGS_ADD(flags.flagsLhs, flags.flagsRhs);
    RETURN_TO_CALLER();
}

/* ── battle_initObjectDefault ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battle_initObjectDefault(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initObjectDefault;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initObjectDefault call_sprite_load_battle_initObjectDefault(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initObjectDefault){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initObjectDefault;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initObjectDefault call_sprite_loadAnimationData_battle_initObjectDefault(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initObjectDefault){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow_battle_initObjectDefault(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_initObjectDefault(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battle_initObjectDefault;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battle_initObjectDefault call_sprite_setPalette_battle_initObjectDefault(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battle_initObjectDefault){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_initObjectDefault;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_initObjectDefault call_object_getFlip_battle_initObjectDefault(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_initObjectDefault){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result_battle_initObjectDefault;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_initObjectDefault call_sprite_setFlip_battle_initObjectDefault(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_initObjectDefault){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Default setup for a newly spawned battle object: place it on its panel, load its
 * sprite with animation 0, palette 0 and the object's facing, then move it to the
 * update state. Returns the state value written. */
static u32 init_default_battle_object(u32 object) {
    call_object_setCoordinatesFromPanels_battle_initObjectDefault(object);
    ST16(object + oBattleObject_Z16, 0);

    call_sprite_load_battle_initObjectDefault(0x80, 8, 6, object);
    call_sprite_loadAnimationData_battle_initObjectDefault(object);
    call_sprite_hasShadow_battle_initObjectDefault(object);

    ST8(object + oBattleObject_CurAnim, 0);
    ST8(object + oBattleObject_CurAnimCopy, 0);
    call_sprite_setAnimation_battle_initObjectDefault(0, object);
    call_sprite_loadAnimationData_battle_initObjectDefault(object);
    call_sprite_setPalette_battle_initObjectDefault(0, object);

    u32 flip = call_object_getFlip_battle_initObjectDefault(object).r0;
    call_sprite_setFlip_battle_initObjectDefault(flip, object);

    /* Also resets the action, phase and phase-initialized bytes. */
    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    return CUR_STATE_UPDATE;
}

/* battle_initObjectDefault(r5 = battle object) */
Next battle_initObjectDefault(void) {
    R0 = init_default_battle_object(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_landingPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r10; bool v; } call_PlaySoundEffect_result_battle_landingPhase;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_landingPhase call_PlaySoundEffect_battle_landingPhase(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_landingPhase){ R4, R5, R6, R7, R10, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_sub_8010DF6_result_battle_landingPhase;
/* register form: generated wrapper: sub_8010DF6 has no typed C interface yet */
static inline call_sub_8010DF6_result_battle_landingPhase call_sub_8010DF6_battle_landingPhase(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_8010DF6);
    return (call_sub_8010DF6_result_battle_landingPhase){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelParameters_result_battle_landingPhase;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_landingPhase call_object_getPanelParameters_battle_landingPhase(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_landingPhase){ R0, R2, R3 };
}

/* How long the landing pose is held, in frames. */
#define LANDING_FRAMES 6
/* Panel parameter bits that must both be set for the object to stay on its feet. */
#define LANDING_PANEL_MASK 0x10010

/* r0/r1 as left behind, plus what the final flags come from:
 * C and V from `cmp cmp_lhs, cmp_rhs`, N and Z from nz_value. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmp_lhs;
    u32 cmp_rhs;
    u32 nz_value;
} LandingResult;

/* Landing phase of a battle object: on the first frame, start the landing
 * animation and sound; once the timer runs out, pick the next action from the
 * panel underneath. */
static LandingResult update_landing_phase(u32 object, u32 r1, u32 r2) {
    LandingResult result;

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        ST8(object + oBattleObject_CurPhase, 4);
        ST8(object + oBattleObject_CurAnim, 3);
        call_PlaySoundEffect_battle_landingPhase(0x94, r2);
        call_sub_8010DF6_result_battle_landingPhase effect = call_sub_8010DF6_battle_landingPhase(2, 6, 1, object);
        ST8(object + oObjectHeader_Flags, LD8(object + oObjectHeader_Flags) | 2);
        ST32(object + oBattleObject_TimerAndTimer2, LANDING_FRAMES);

        result.r0 = LANDING_FRAMES;
        result.r1 = 2;
        /* C and V stay as sub_8010DF6 left them: pick compare operands that
         * produce the same pair. */
        if (effect.v) {
            result.cmp_lhs = effect.c ? 0x80000000u : 0x7FFFFFFFu;
            result.cmp_rhs = effect.c ? 1u : 0xFFFFFFFFu;
        } else {
            result.cmp_lhs = 0;
            result.cmp_rhs = effect.c ? 0u : 1u;
        }
        result.nz_value = LANDING_FRAMES;
        return result;
    }

    u32 timer = LD16(object + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(object + oBattleObject_Timer, remaining);
    if ((s32)remaining > 0) {
        result.r0 = remaining;
        result.r1 = r1;
        result.cmp_lhs = timer;
        result.cmp_rhs = 1;
        result.nz_value = remaining;
        return result;
    }

    u32 panel_x = LD8(object + oBattleObject_PanelX);
    u32 panel_y = LD8(object + oBattleObject_PanelY);
    u32 panel_bits = call_object_getPanelParameters_battle_landingPhase(panel_x, panel_y).r0 & LANDING_PANEL_MASK;

    if (panel_bits == LANDING_PANEL_MASK)
        ST8(object + oBattleObject_CurAction, 4);
    else
        ST8(object + oBattleObject_CurAction, 0x18);
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    result.r0 = 0;
    result.r1 = LANDING_PANEL_MASK;
    result.cmp_lhs = panel_bits;
    result.cmp_rhs = LANDING_PANEL_MASK;
    result.nz_value = 0;
    return result;
}

/* battle_landingPhase(r5 = battle object) */
Next battle_landingPhase(void) {
    LandingResult result = update_landing_phase(R5, R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_runColumnAttackPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_runColumnAttackPhase;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_runColumnAttackPhase call_PlaySoundEffect_battle_runColumnAttackPhase(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_runColumnAttackPhase){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r5, r7; } call_battle_findFilteredColumnAhead_result;
/* register form: generated wrapper: battle_findFilteredColumnAhead has no typed C interface yet */
static inline call_battle_findFilteredColumnAhead_result call_battle_findFilteredColumnAhead(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_findFilteredColumnAhead);
    return (call_battle_findFilteredColumnAhead_result){ R0, R5, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; bool z, n, c, v; } call_battle_spawnLinkedObjectOnPanel_80C6EE0_result;
/* register form: generated wrapper: battle_spawnLinkedObjectOnPanel_80C6EE0 has no typed C interface yet */
static inline call_battle_spawnLinkedObjectOnPanel_80C6EE0_result call_battle_spawnLinkedObjectOnPanel_80C6EE0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnLinkedObjectOnPanel_80C6EE0);
    return (call_battle_spawnLinkedObjectOnPanel_80C6EE0_result){ R0, R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define COLUMN_ATTACK_SOUND   0x189  /* sound played when the attack starts */
#define COLUMN_ATTACK_FRAMES  0x5A   /* how long the attacker holds its pose */

/* Registers and flags the phase leaves behind. The flags are encoded as the
 * operands of an ADDS (for C and V) and a result value (for N and Z). */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 carryA, carryB;
    u32 nzValue;
} ColumnAttackResult;

static void encode_flags(ColumnAttackResult *out, bool n, bool z, bool c, bool v) {
    if (c) {
        out->carryA = v ? 0x80000000u : 0xFFFFFFFFu;
        out->carryB = v ? 0x80000000u : 1;
    } else {
        out->carryA = v ? 0x7FFFFFFFu : 0;
        out->carryB = v ? 1 : 0;
    }
    out->nzValue = z ? 0 : (n ? 0x80000000u : 1);
}

/* First frame: strike the pose, play the sound and spawn the attack object
 * for the column ahead. Later frames: count down, then end the action. */
static ColumnAttackResult run_column_attack_phase(u32 r1, u32 r2, u32 r3, u32 obj) {
    ColumnAttackResult out;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 4);
        ST8(obj + oBattleObject_CurAnim, 0x15);
        call_PlaySoundEffect_battle_runColumnAttackPhase(COLUMN_ATTACK_SOUND, r2);
        ST16(obj + oBattleObject_Timer, COLUMN_ATTACK_FRAMES);

        call_battle_findFilteredColumnAhead_result ahead = call_battle_findFilteredColumnAhead(obj);
        u32 self = ahead.r5;
        /* spawn parameter: column in bits 16+, duration in bits 8-15, 4 in the low byte */
        u32 params = (ahead.r0 << 16) | ((u32)LD16(self + oBattleObject_Timer) << 8) | 4;
        u32 panelX = LD8(self + oBattleObject_PanelX);
        u32 panelY = LD8(self + oBattleObject_PanelY);
        u32 element = LD8(self + oBattleObject_Element);
        u32 damage = LD32(self + oBattleObject_DamageAndStaminaDamageCounterDisabler);
        call_battle_spawnLinkedObjectOnPanel_80C6EE0_result spawn =
            call_battle_spawnLinkedObjectOnPanel_80C6EE0(panelX, panelY, element, 4, params, self, damage);

        out.r0 = spawn.r0;
        out.r1 = spawn.r1;
        out.r2 = spawn.r2;
        out.r3 = spawn.r3;
        encode_flags(&out, spawn.n, spawn.z, spawn.c, spawn.v);
        return out;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(obj + oBattleObject_Timer, remaining);

    out.r0 = remaining;
    out.r1 = r1;
    out.r2 = r2;
    out.r3 = r3;

    bool finished = (s32)remaining <= 0;
    if (finished) {
        ST8(obj + oBattleObject_CurAnim, 0);

        /* tell the linked object, if any, that the attack is over */
        u32 linked = LD32(obj + oBattleObject_ExtraVars);
        if (linked != 0) {
            out.r1 = 2;
            ST8(linked + 0xB, out.r1);
        }

        ST8(obj + oBattleObject_CurAction, 0x18);
        out.r0 = 0;
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, out.r0);
    }

    /* carry comes from the timer decrement (clear only if the timer was already 0) */
    encode_flags(&out, false, finished, timer >= 1, false);
    return out;
}

/* battle_runColumnAttackPhase(r5 = battle object) */
Next battle_runColumnAttackPhase(void) {
    u32 savedR4 = R4, savedR6 = R6;
    ColumnAttackResult result = run_column_attack_phase(R1, R2, R3, R5);
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R4 = savedR4, R6 = savedR6;
    SET_FLAGS_ADD(result.carryA, result.carryB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_findFilteredColumnAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_findFilteredColumnAhead;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_findFilteredColumnAhead call_object_getFrontDirection_battle_findFilteredColumnAhead(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_findFilteredColumnAhead){ R0 };
}

typedef struct { u32 r0, r4, r5, r6; } call_object_getPanelsInColumnFiltered_result_battle_findFilteredColumnAhead;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result_battle_findFilteredColumnAhead call_object_getPanelsInColumnFiltered_battle_findFilteredColumnAhead(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result_battle_findFilteredColumnAhead){ R0, R4, R5, R6 };
}

/* Starting with the column in front of the object, walk forward until a column has at
 * least one panel passing the alliance's filter, or the walk reaches column 1 or 6 (or
 * beyond). Returns the column where it stopped. panel_list is a guest buffer that
 * receives the matching panels. */
static u32 find_filtered_column_ahead(u32 object, u32 panel_list) {
    u32 direction = call_object_getFrontDirection_battle_findFilteredColumnAhead(object).r0;
    u32 step = 1;

    for (;;) {
        u32 column = LD8(object + oBattleObject_PanelX) + step * direction;
        u32 alliance = LD8(object + oBattleObject_Alliance);
        u32 required_flags = LD32(A_off_80B97B8 + alliance * 4);
        u32 panel_count =
            call_object_getPanelsInColumnFiltered_battle_findFilteredColumnAhead(column, required_flags, 0, panel_list).r0;

        if (panel_count != 0)
            return column;
        if ((s32)column <= 1 || (s32)column >= 6)
            return column;
        step++;
    }
}

/* battle_findFilteredColumnAhead(r5 = battle object) -> r0 = column */
/* register form: the panel list is a stack buffer whose guest address is passed to
 * object_getPanelsInColumnFiltered; r4/r6/r7 are overwritten by that call and restored. */
Next battle_findFilteredColumnAhead(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    SP -= 0x2C;
    R0 = find_filtered_column_ahead(R5, SP + 4);
    SP += 0x2C;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runCurActionHandler ── */
/* Call one action handler through its code address. The handler also receives the
 * action offset in r0 and its own address in r1, as the original leaves them; r5 still
 * holds the battle object. Whatever the handler leaves in registers and flags goes
 * back to the caller. */
static void call_action_handler_battle_runCurActionHandler(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the battle object's current action. CurAction is a byte offset into the handler
 * table (0 = panel hole check, ..., 16 = countdown then destroy). */
static void run_cur_action_handler_battle_runCurActionHandler(u32 object) {
    u32 action = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80B9834 + action);

    call_action_handler_battle_runCurActionHandler(action, handler);
}

/* battle_runCurActionHandler(r5 = battle object) */
Next battle_runCurActionHandler(void) {
    run_cur_action_handler_battle_runCurActionHandler(R5);
    RETURN_TO_CALLER();
}

/* ── battle_phaseCheckPanelHole ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_phaseCheckPanelHole;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_phaseCheckPanelHole call_PlaySoundEffect_battle_phaseCheckPanelHole(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_phaseCheckPanelHole){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelParameters_result_battle_phaseCheckPanelHole;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_phaseCheckPanelHole call_object_getPanelParameters_battle_phaseCheckPanelHole(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_phaseCheckPanelHole){ R0, R2, R3 };
}

#define PANEL_HOLE_CHECK_MASK 0x10010
#define SOUND_PANEL_HOLE      0x94

typedef struct {
    u32 r0;          /* last value computed; the N/Z flags follow it */
    u32 r1;
    u32 addA, addB;  /* an addition that reproduces the final C and V flags */
} PanelHoleResult;

/* Choose addends whose sum produces the requested carry and overflow flags. */
static void encode_carry_overflow_battle_phaseCheckPanelHole(PanelHoleResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->addA = carry ? 0x80000000u : 0x7FFFFFFFu;
        result->addB = carry ? 0x80000000u : 1u;
    } else {
        result->addA = carry ? 0xFFFFFFFFu : 0u;
        result->addB = carry ? 1u : 0u;
    }
}

/* Battle phase: play the sound and wait a few frames, then pick the object's
 * next action based on the panel it is standing on.
 * r1 is returned unchanged while the timer is still running. */
static PanelHoleResult check_panel_hole(u32 obj, u32 r1, u32 r2) {
    PanelHoleResult result;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        /* first frame: set up the animation, sound and delay */
        ST8(obj + oBattleObject_CurPhase, 4);
        ST8(obj + oBattleObject_CurAnim, 3);
        call_PlaySoundEffect_result_battle_phaseCheckPanelHole sound = call_PlaySoundEffect_battle_phaseCheckPanelHole(SOUND_PANEL_HOLE, r2);
        ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | 2);
        ST32(obj + oBattleObject_TimerAndTimer2, 3);

        result.r0 = 3;
        result.r1 = 2;
        encode_carry_overflow_battle_phaseCheckPanelHole(&result, sound.c, sound.v);  /* flags left by the sound call */
        return result;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(obj + oBattleObject_Timer, remaining);
    if ((s32)remaining > 0) {
        result.r0 = remaining;
        result.r1 = r1;
        encode_carry_overflow_battle_phaseCheckPanelHole(&result, timer >= 1, false);
        return result;
    }

    u32 panelX = LD8(obj + oBattleObject_PanelX);
    u32 panelY = LD8(obj + oBattleObject_PanelY);
    u32 panelBits = call_object_getPanelParameters_battle_phaseCheckPanelHole(panelX, panelY).r0 & PANEL_HOLE_CHECK_MASK;
    bool allBitsSet = panelBits == PANEL_HOLE_CHECK_MASK;

    /* timer expired: action 4 if the panel has both bits, otherwise action 0x10 */
    ST8(obj + oBattleObject_CurAction, allBitsSet ? 4 : 0x10);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    result.r0 = 0;
    result.r1 = PANEL_HOLE_CHECK_MASK;
    /* carry of the mask comparison: set only on a match */
    encode_carry_overflow_battle_phaseCheckPanelHole(&result, allBitsSet, false);
    return result;
}

/* battle_phaseCheckPanelHole(r5 = battle object, r2 = passed to the sound call) */
Next battle_phaseCheckPanelHole(void) {
    PanelHoleResult result = check_panel_hole(R5, R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.addA, result.addB);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownThenDestroyState ── */
typedef struct {
    u32 r0;          /* last value moved into r0; N/Z follow it on every path */
    u32 r1;
    u32 cmpA, cmpB;  /* "CMP cmpA, cmpB" gives the C and V left on return */
} CountdownResult_battle_objectCountdownThenDestroyState;

/* Make the result's compare reproduce the given carry and overflow flags. */
static void keep_carry_overflow_battle_objectCountdownThenDestroyState(CountdownResult_battle_objectCountdownThenDestroyState *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmpA = carry ? 0x80000000u : 0x7FFFFFFFu;
        result->cmpB = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result->cmpA = 0;
        result->cmpB = carry ? 0u : 1u;
    }
}

/* Object state: on the first frame, switch to animation 4 and start a 3-frame timer.
 * Afterwards count the timer down; when it runs out, turn off collision and
 * move the object to its destroy state. */
static CountdownResult_battle_objectCountdownThenDestroyState countdown_then_destroy(u32 object, u32 r1, bool carry, bool overflow) {
    CountdownResult_battle_objectCountdownThenDestroyState result;
    result.r1 = r1;

    if (LD8(object + oBattleObject_PhaseInitialized) == 0) {
        result.r1 = 4;
        ST8(object + oBattleObject_PhaseInitialized, result.r1);
        ST8(object + oBattleObject_CurAnim, 4);
        result.r0 = 3;
        ST32(object + oBattleObject_TimerAndTimer2, result.r0);
        keep_carry_overflow_battle_objectCountdownThenDestroyState(&result, carry, overflow);
        return result;
    }

    u32 timer = LD16(object + oBattleObject_Timer);
    result.cmpA = timer;
    result.cmpB = 1;
    result.r0 = timer - 1;
    ST16(object + oBattleObject_Timer, result.r0);

    if ((s32)result.r0 <= 0) {
        result.r1 = LD32(object + oBattleObject_CollisionDataPtr);
        ST8(result.r1 + oCollisionData_Enabled, 0);
        result.r0 = CUR_STATE_DESTROY;
        ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, result.r0);
    }
    return result;
}

/* battle_objectCountdownThenDestroyState(r5 = battle object) -> r0, r1, flags */
Next battle_objectCountdownThenDestroyState(void) {
    CountdownResult_battle_objectCountdownThenDestroyState result = countdown_then_destroy(R5, R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmpA, result.cmpB);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_divemanDispatchActionStep ── */
/* Call one action handler through its code address. The handlers get the
 * object in r5 (already there); r0 and r1 hold the table offset and the
 * handler address, as the original leaves them at the call. */
static void call_diveman_action(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run DiveMan's current action step.
 * CurAction is a byte offset into the handler table:
 *   0x00 play animation, then end the action
 *   0x04 phase 4 delay wait
 *   0x08 screen shake step
 *   0x0C Diving Wave attack
 *   0x10 enter vanish, then clear
 *   0x14 start object destruction */
static void diveman_dispatch_action_step(u32 object) {
    u32 action = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80B9A48 + action);

    call_diveman_action(action, handler);
}

/* battle_divemanDispatchActionStep(r5 = DiveMan battle object) */
Next battle_divemanDispatchActionStep(void) {
    diveman_dispatch_action_step(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objPlayAnimAndEndAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_objPlayAnimAndEndAction;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_objPlayAnimAndEndAction call_PlaySoundEffect_battle_objPlayAnimAndEndAction(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_objPlayAnimAndEndAction){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SOUND_END_ACTION_ANIM 0xE1

enum {
    PHASE_START_ANIM = 0,
    PHASE_WAIT_ANIM = 4,
    END_ACTION_ANIM = 7,
    END_ACTION_ANIM_FRAMES = 0x13,
    NEXT_ACTION_battle_objPlayAnimAndEndAction = 4,
    OBJECT_FLAG_BIT_1 = 0x02
};

/* Start the object's closing animation (with its sound), wait for it to
 * play out, then move the object on to its next action.
 * sound_r2 is only handed through to PlaySoundEffect. */
static void play_anim_and_end_action(u32 obj, u32 sound_r2) {
    if (LD8(obj + oBattleObject_CurPhase) == PHASE_START_ANIM) {
        ST8(obj + oBattleObject_CurPhase, PHASE_WAIT_ANIM);
        ST8(obj + oBattleObject_CurAnim, END_ACTION_ANIM);
        call_PlaySoundEffect_battle_objPlayAnimAndEndAction(SOUND_END_ACTION_ANIM, sound_r2);
        ST8(obj + oObjectHeader_Flags,
            LD8(obj + oObjectHeader_Flags) | OBJECT_FLAG_BIT_1);
        /* word store: sets Timer and clears Timer2 */
        ST32(obj + oBattleObject_TimerAndTimer2, END_ACTION_ANIM_FRAMES);
        return;
    }

    s32 frames_left = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, frames_left);
    if (frames_left <= 0) {
        ST8(obj + oBattleObject_CurAction, NEXT_ACTION_battle_objPlayAnimAndEndAction);
        /* clears both CurPhase and PhaseInitialized */
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    }
}

/* battle_objPlayAnimAndEndAction(r5 = battle object, r2 = passed to PlaySoundEffect) */
Next battle_objPlayAnimAndEndAction(void) {
    play_anim_and_end_action(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhase4DelayWait ── */
/* Phase 4 of an object's action: hold for 30 frames, then switch to action 8
 * (restarting its phase state). */
static void phase4_delay_wait(u32 obj) {
    /* First frame: mark the phase as started and arm the delay (clears Timer2). */
    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 4);
        ST32(obj + oBattleObject_TimerAndTimer2, 30);
        return;
    }

    /* Count down; the timer is unsigned in memory, but a timer of 0 also expires. */
    s32 time_left = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, time_left);
    if (time_left > 0)
        return;

    ST8(obj + oBattleObject_CurAction, 8);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
}

/* battle_objectPhase4DelayWait(r5 = battle object) */
Next battle_objectPhase4DelayWait(void) {
    phase4_delay_wait(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectShakeScreenActionStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result_battle_objectShakeScreenActionStep;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result_battle_objectShakeScreenActionStep call_camera_initShakeEffect_80302a8_battle_objectShakeScreenActionStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result_battle_objectShakeScreenActionStep){ R2 };
}

enum {
    SHAKE_PHASE_STARTED = 4,
    SHAKE_ANIM = 4,
    SHAKE_DURATION = 0x1E,   /* frames */
    SHAKE_NEXT_ACTION = 0xC
};

/* Battle object action step: shake the screen for SHAKE_DURATION frames,
 * then move the object on to its next action. */
static void shake_screen_action_step(u32 object) {
    if (LD8(object + oBattleObject_CurPhase) == 0) {
        /* First frame: set the animation and start the camera shake. */
        ST8(object + oBattleObject_CurPhase, SHAKE_PHASE_STARTED);
        ST8(object + oBattleObject_CurAnim, SHAKE_ANIM);
        ST16(object + oBattleObject_Timer, SHAKE_DURATION);
        call_camera_initShakeEffect_80302a8_battle_objectShakeScreenActionStep(0, LD16(object + oBattleObject_Timer));
        return;
    }

    /* Count down; the signed result decides when the shake is over. */
    s32 timeLeft = (s32)LD16(object + oBattleObject_Timer) - 1;
    ST16(object + oBattleObject_Timer, timeLeft);
    if (timeLeft <= 0) {
        ST8(object + oBattleObject_CurAction, SHAKE_NEXT_ACTION);
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    }
}

/* battle_objectShakeScreenActionStep(r5 = battle object) */
Next battle_objectShakeScreenActionStep(void) {
    shake_screen_action_step(R5);
    RETURN_TO_CALLER();
}

/* ── battle_divemanPhaseWaveAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_battle_divemanSpawnAttackWaves_result;
/* register form: generated wrapper: battle_divemanSpawnAttackWaves has no typed C interface yet */
static inline call_battle_divemanSpawnAttackWaves_result call_battle_divemanSpawnAttackWaves(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_divemanSpawnAttackWaves);
    return (call_battle_divemanSpawnAttackWaves_result){ R5 };
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result call_camera_initShakeEffect_80302a8_battle_divemanPhaseWaveAttack(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result){ R2 };
}

enum {
    DIVEMAN_WAVE_PHASE_ACTIVE   = 4,    /* any nonzero phase means the attack has started */
    DIVEMAN_ANIM_IDLE           = 0,
    DIVEMAN_ANIM_WAVE_ATTACK    = 5,
    DIVEMAN_WAVE_DURATION       = 0x3C, /* frames */
    DIVEMAN_WAVE_SHAKE_TIME     = 0x1E, /* timer value at which the camera shakes */
    DIVEMAN_WAVE_RECOVER_TIME   = 0x14, /* timer value at which the attack pose ends */
    DIVEMAN_ACTION_AFTER_WAVE   = 0x10
};

/* DiveMan's wave attack: spawn the waves, shake the screen partway through,
 * then move on to the next action when the timer runs out.
 * Returns the object pointer (r5), as left by the wave spawner. */
static u32 diveman_phase_wave_attack(u32 obj) {
    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, DIVEMAN_WAVE_PHASE_ACTIVE);
        ST8(obj + oBattleObject_CurAnim, DIVEMAN_ANIM_WAVE_ATTACK);
        obj = call_battle_divemanSpawnAttackWaves(obj).r5;
        ST16(obj + oBattleObject_Timer, DIVEMAN_WAVE_DURATION);
        return obj;
    }

    s32 timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);

    if (timer == DIVEMAN_WAVE_SHAKE_TIME) {
        call_camera_initShakeEffect_80302a8_battle_divemanPhaseWaveAttack(2, 0x1E);
    } else if (timer == DIVEMAN_WAVE_RECOVER_TIME) {
        ST8(obj + oBattleObject_CurAnim, DIVEMAN_ANIM_IDLE);
    } else if (timer <= 0) {
        ST8(obj + oBattleObject_CurAction, DIVEMAN_ACTION_AFTER_WAVE);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    }
    return obj;
}

/* battle_divemanPhaseWaveAttack(r5 = battle object) -> r5 */
Next battle_divemanPhaseWaveAttack(void) {
    R5 = diveman_phase_wave_attack(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectStartDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_runObjectTeardownByNameID_result_battle_objectStartDestroy;
/* register form: generated wrapper: battle_runObjectTeardownByNameID has no typed C interface yet */
static inline call_battle_runObjectTeardownByNameID_result_battle_objectStartDestroy call_battle_runObjectTeardownByNameID_battle_objectStartDestroy(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_runObjectTeardownByNameID);
    return (call_battle_runObjectTeardownByNameID_result_battle_objectStartDestroy){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Begin destroying a battle object: run its teardown, switch off its collision
 * and move it to the destroy state. */
static void start_object_destroy(u32 object) {
    /* The teardown hands back r5, which is used as the object from here on. */
    u32 self = call_battle_runObjectTeardownByNameID_battle_objectStartDestroy(2, 0xD, object).r5;

    u32 collision = LD32(self + oBattleObject_CollisionDataPtr);
    ST8(collision + oCollisionData_Enabled, 0);

    /* One word write: sets the state and zeroes action, phase and phase-initialized. */
    ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
}

/* battle_objectStartDestroy(r5 = battle object) */
Next battle_objectStartDestroy(void) {
    start_object_destroy(R5);
    RETURN_TO_CALLER();
}

/* ── battle_divemanSpawnAttackWaves ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_object_getClosestPanelMatchingRowFiltered_result;
/* register form: generated wrapper: object_getClosestPanelMatchingRowFiltered has no typed C interface yet */
static inline call_object_getClosestPanelMatchingRowFiltered_result call_object_getClosestPanelMatchingRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    return (call_object_getClosestPanelMatchingRowFiltered_result){ R0, R1, R2, R3, R4, R5 };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_battle_divemanSpawnAttackWaves;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_divemanSpawnAttackWaves call_object_checkPanelParameters_battle_divemanSpawnAttackWaves(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_divemanSpawnAttackWaves){ R0, R2, R3, R4, R5 };
}

typedef struct { u32 r1, r3, r5, r7; } call_spawnDivemanWaveObject_80CB1E2_result;
/* register form: generated wrapper: spawnDivemanWaveObject_80CB1E2 has no typed C interface yet */
static inline call_spawnDivemanWaveObject_80CB1E2_result call_spawnDivemanWaveObject_80CB1E2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(spawnDivemanWaveObject_80CB1E2);
    return (call_spawnDivemanWaveObject_80CB1E2_result){ R1, R3, R5, R7 };
}

/* Dive Man's wave attack: for each of the three panel rows, find the closest
 * matching panel for the attacker's side and spawn a wave object on it. */
static void spawn_diveman_wave_attacks(u32 self) {
    for (u32 row = 1; row <= 3; row++) {
        u32 alliance = LD8(self + oBattleObject_Alliance);

        /* per-alliance pair of panel parameter masks used for the row search */
        u32 search = A_byte_80B9BF0 + (LD8(self + oBattleObject_Alliance) << 3);
        call_object_getClosestPanelMatchingRowFiltered_result panel =
            call_object_getClosestPanelMatchingRowFiltered(
                alliance, row, LD32(search), LD32(search + 4));
        if (panel.r0 == 0)
            continue;   /* no matching panel in this row */

        /* The original also compares the column with the far edge (1 or 6)
         * here, but never uses the result. */
        u32 check = A_byte_80B9C04 + (LD8(self + oBattleObject_Alliance) << 3);
        call_object_checkPanelParameters_result_battle_divemanSpawnAttackWaves valid =
            call_object_checkPanelParameters_battle_divemanSpawnAttackWaves(
                panel.r0, panel.r1, LD32(check), LD32(check + 4));
        if (valid.r0 == 0)
            continue;

        /* r3 is passed on as the panel check left it */
        call_spawnDivemanWaveObject_80CB1E2(
            panel.r0,                                   /* panel column */
            panel.r1,                                   /* panel row */
            LD8(self + oBattleObject_Element),
            valid.r3,
            4,
            self,
            LD32(self + oBattleObject_DamageAndStaminaDamageCounterDisabler));
    }
}

/* battle_divemanSpawnAttackWaves(r5 = attacking battle object) */
Next battle_divemanSpawnAttackWaves(void) {
    /* the spawn call takes arguments in r4 and r6, which callers expect back unchanged */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    spawn_diveman_wave_attacks(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectActPlayAnimAdvance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_objectActPlayAnimAdvance;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_objectActPlayAnimAdvance call_PlaySoundEffect_battle_objectActPlayAnimAdvance(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_objectActPlayAnimAdvance){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands whose addition leaves a chosen carry/overflow pair, so the adapter
 * can restore C and V without branching. */
typedef struct {
    u32 a, b;
} FlagOperands;

typedef struct {
    u32 r0;            /* also the value N and Z reflect */
    u32 r1;
    FlagOperands carry_overflow;
} PlayAnimAdvanceResult;

static FlagOperands operands_for_carry_overflow_battle_objectActPlayAnimAdvance(bool carry, bool overflow) {
    FlagOperands ops = { 0, 0 };                /* C=0 V=0 */

    if (carry && overflow) {
        ops.a = 0x80000000;
        ops.b = 0x80000000;
    } else if (carry) {
        ops.a = 0xFFFFFFFF;
        ops.b = 1;
    } else if (overflow) {
        ops.a = 0x7FFFFFFF;
        ops.b = 1;
    }
    return ops;
}

/* Object action step: start animation 3 with its sound, wait a few frames,
 * then advance to action 4. r1 is only changed on the setup frame. */
static PlayAnimAdvanceResult play_anim_then_advance(u32 obj, u32 r1, u32 r2) {
    PlayAnimAdvanceResult result;
    result.r1 = r1;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        /* First frame: set up the animation and the wait timer */
        ST8(obj + oBattleObject_CurPhase, 4);
        ST8(obj + oBattleObject_CurAnim, 3);

        call_PlaySoundEffect_result_battle_objectActPlayAnimAdvance sound = call_PlaySoundEffect_battle_objectActPlayAnimAdvance(0x94, r2);

        result.r1 = 2;
        ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | result.r1);

        result.r0 = 3;
        ST32(obj + oBattleObject_TimerAndTimer2, result.r0);
        /* C and V are whatever the sound call left */
        result.carry_overflow = operands_for_carry_overflow_battle_objectActPlayAnimAdvance(sound.c, sound.v);
    } else {
        /* Count down; once the timer runs out, move on to the next action */
        u32 timer = LD16(obj + oBattleObject_Timer);

        result.r0 = timer - 1;
        ST16(obj + oBattleObject_Timer, result.r0);
        /* C and V of timer - 1: no borrow unless timer was 0, never overflows */
        result.carry_overflow = operands_for_carry_overflow_battle_objectActPlayAnimAdvance(timer != 0, false);

        if ((s32)result.r0 <= 0) {
            ST8(obj + oBattleObject_CurAction, 4);
            result.r0 = 0;
            ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, result.r0);
        }
    }
    return result;
}

/* battle_objectActPlayAnimAdvance(r5 = battle object, r2 = passed to the sound call) */
Next battle_objectActPlayAnimAdvance(void) {
    PlayAnimAdvanceResult result = play_anim_then_advance(R5, R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.carry_overflow.a, result.carry_overflow.b);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objPhase4Wait30ThenSetAction8 ── */
enum {
    PHASE_COUNTDOWN = 4,
    WAIT_FRAMES_battle_objPhase4Wait30ThenSetAction8 = 30,
    NEXT_ACTION_battle_objPhase4Wait30ThenSetAction8 = 8,
};

typedef struct {
    u32 r0;          /* last value left in r0; N/Z always reflect it */
    u32 r1;          /* new phase on the first call, else unchanged */
    u32 timerBefore; /* timer value before this frame's tick */
    bool ticked;     /* the timer was decremented (C/V come from that subtraction) */
} Wait30Result;

/* First call: start a 30-frame wait. After that, count it down and, once it
 * runs out, switch the object to action 8 and reset its phase. */
static Wait30Result wait_30_then_set_action8(u32 obj, u32 r1) {
    Wait30Result result = { 0, r1, 0, false };
    u32 timer;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, PHASE_COUNTDOWN);
        ST32(obj + oBattleObject_TimerAndTimer2, WAIT_FRAMES_battle_objPhase4Wait30ThenSetAction8);
        result.r0 = WAIT_FRAMES_battle_objPhase4Wait30ThenSetAction8;
        result.r1 = PHASE_COUNTDOWN;
        return result;
    }

    timer = LD16(obj + oBattleObject_Timer);
    ST16(obj + oBattleObject_Timer, timer - 1);
    result.timerBefore = timer;
    result.ticked = true;

    if ((s32)timer > 1) {
        result.r0 = timer - 1;
        return result;
    }

    /* Wait is over. */
    ST8(obj + oBattleObject_CurAction, NEXT_ACTION_battle_objPhase4Wait30ThenSetAction8);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    result.r0 = 0;
    return result;
}

/* register form: C and V must stay as on entry on the first-call path but come from
 * the timer subtraction on the countdown path, so the flag update needs a branch. */
Next battle_objPhase4Wait30ThenSetAction8(void) {
    Wait30Result result = wait_30_then_set_action8(R5, R1);

    R0 = result.r0;
    R1 = result.r1;
    if (result.ticked)
        SET_FLAGS_CMP(result.timerBefore, 1);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objLiftOffPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_sprite_noShadow_result_battle_objLiftOffPhase;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battle_objLiftOffPhase call_sprite_noShadow_battle_objLiftOffPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battle_objLiftOffPhase){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define LIFT_OFF_PHASE_STARTED   4
#define LIFT_OFF_ANIM            4
#define LIFT_OFF_DURATION        0x17
#define LIFT_OFF_SHADOW_OFF_TIME 0x14  /* timer value at which the shadow is removed */
#define LIFT_OFF_Z               0xFF
#define LIFT_OFF_NEXT_ACTION     0xC

typedef struct {
    u32 r0;          /* value left in r0 */
    u32 flag_value;  /* value whose sign/zero give the final N and Z */
    u32 add_a;       /* add_a + add_b produces the final C and V */
    u32 add_b;
} LiftOffResult;

static LiftOffResult lift_off_result(u32 r0, u32 flag_value, bool carry, bool overflow) {
    LiftOffResult result;

    result.r0 = r0;
    result.flag_value = flag_value;
    if (carry) {
        result.add_a = overflow ? 0x80000000 : 0xFFFFFFFF;
        result.add_b = overflow ? 0x80000000 : 1;
    } else {
        result.add_a = overflow ? 0x7FFFFFFF : 0;
        result.add_b = overflow ? 1 : 0;
    }
    return result;
}

/* Battle object lift-off: start the animation, drop the shadow partway through
 * while moving the object to its lifted Z, then advance to the next action. */
static LiftOffResult obj_lift_off_phase(u32 obj, bool carry, bool overflow) {
    u32 timer;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        /* first frame: set up the phase (C and V stay as on entry) */
        ST8(obj + oBattleObject_CurPhase, LIFT_OFF_PHASE_STARTED);
        ST8(obj + oBattleObject_CurAnim, LIFT_OFF_ANIM);
        ST16(obj + oBattleObject_Timer, LIFT_OFF_DURATION);
        return lift_off_result(LIFT_OFF_DURATION, LIFT_OFF_DURATION, carry, overflow);
    }

    timer = (u32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);

    if (timer == LIFT_OFF_SHADOW_OFF_TIME) {
        ST16(obj + oBattleObject_Z16, LIFT_OFF_Z);
        call_sprite_noShadow_result_battle_objLiftOffPhase sprite = call_sprite_noShadow_battle_objLiftOffPhase(obj);
        /* pass the callee's N and Z through */
        u32 sprite_flags = sprite.z ? 0 : (sprite.n ? 0x80000000 : 1);
        return lift_off_result(sprite.r0, sprite_flags, sprite.c, sprite.v);
    }

    /* still counting down: flags are those of comparing the timer with 0 */
    if ((s32)timer > 0)
        return lift_off_result(timer, timer, true, false);

    /* finished: move on to the next action and reset the phase */
    ST8(obj + oBattleObject_CurAction, LIFT_OFF_NEXT_ACTION);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    return lift_off_result(0, 0, true, false);
}

/* battle_objLiftOffPhase(r5 = battle object) -> r0, nzcv (r1, r3, lr as left by sprite_noShadow) */
Next battle_objLiftOffPhase(void) {
    LiftOffResult result = obj_lift_off_phase(R5, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    SET_FLAGS_ADD(result.add_a, result.add_b);
    SET_FLAGS_NZ(result.flag_value);
    RETURN_TO_CALLER();
}

/* ── battle_objDispatchCurAction ── */
/* Run an action handler from the table. The handler also receives the action
 * offset in r0 and its own address in r1, as the original leaves them. Whatever
 * it leaves in the registers and flags is passed on to our caller. */
static void call_action_handler_battle_objDispatchCurAction(u32 actionOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = actionOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the battle object's current action. CurAction is a byte offset into the
 * table of handlers (a multiple of 4). */
static void dispatch_cur_action_battle_objDispatchCurAction(u32 object) {
    u32 actionOffset = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80B9FB8 + actionOffset);

    call_action_handler_battle_objDispatchCurAction(actionOffset, handler);
}

/* battle_objDispatchCurAction(r5 = battle object); results are the handler's */
Next battle_objDispatchCurAction(void) {
    dispatch_cur_action_battle_objDispatchCurAction(R5);
    RETURN_TO_CALLER();
}

/* ── battleObjectFindPanelAndWait ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_findNearestColumnInFront_result;
/* register form: generated wrapper: battle_findNearestColumnInFront has no typed C interface yet */
static inline call_battle_findNearestColumnInFront_result call_battle_findNearestColumnInFront(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_findNearestColumnInFront);
    return (call_battle_findNearestColumnInFront_result){ R0, R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* r0 as the original leaves it, plus the operands of a compare that yields the final C and V */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
} FindPanelAndWaitResult;

/* Pick compare operands (a - b) that produce the given carry and overflow flags. */
static void operands_for_carry_overflow_battleObjectFindPanelAndWait(bool carry, bool overflow, FindPanelAndWaitResult *result) {
    if (carry && overflow) {
        result->cmp_a = 0x80000000;
        result->cmp_b = 1;
    } else if (carry) {
        result->cmp_a = 0;
        result->cmp_b = 0;
    } else if (overflow) {
        result->cmp_a = 0x7FFFFFFF;
        result->cmp_b = 0xFFFFFFFF;
    } else {
        result->cmp_a = 0;
        result->cmp_b = 1;
    }
}

/* Attack phase of a battle object: first look for the nearest column in front.
 * If one is found, remember it, switch animation and wait 10 frames before moving
 * on to action 0xC. If none is found, go to action 0x10 right away. */
static FindPanelAndWaitResult find_panel_and_wait(u32 obj) {
    FindPanelAndWaitResult result;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 4);

        call_battle_findNearestColumnInFront_result search = call_battle_findNearestColumnInFront(obj);
        /* the search's carry and overflow survive to the return */
        operands_for_carry_overflow_battleObjectFindPanelAndWait(search.c, search.v, &result);

        if (search.r0 != 0) {
            ST8(obj + oBattleObject_Param2, search.r0);
            ST8(obj + oBattleObject_CurAnim, 0x14);
            ST16(obj + oBattleObject_Timer, 10);
            result.r0 = 10;
        } else {
            ST8(obj + oBattleObject_CurAction, 0x10);
            ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
            result.r0 = 0;
        }
        return result;
    }

    /* waiting: count the timer down */
    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(obj + oBattleObject_Timer, remaining);

    result.cmp_a = timer;
    result.cmp_b = 1;
    result.r0 = remaining;

    if ((s32)remaining <= 0) {
        ST8(obj + oBattleObject_CurAction, 0xC);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
    }
    return result;
}

/* battleObjectFindPanelAndWait(r5 = battle object) -> r0, flags */
Next battleObjectFindPanelAndWait(void) {
    FindPanelAndWaitResult result = find_panel_and_wait(R5);
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);  /* C and V */
    SET_FLAGS_NZ(result.r0);                    /* N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_objectDelayActionStep ── */
enum {
    DELAY_PHASE_COUNTING = 4,
    DELAY_FRAMES_battle_objectDelayActionStep = 0x3C,
    ACTION_AFTER_DELAY_battle_objectDelayActionStep = 0x14
};

/* r0/r1 results, plus what the flags are built from: C and V come from
 * (cmpLhs - cmpRhs), N and Z from nzValue. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmpLhs;
    u32 cmpRhs;
    u32 nzValue;
} DelayStepResult;

/* Pick operands whose subtraction reproduces the given C and V flags,
 * so that the entry flags can be left as they were. */
static void keep_carry_overflow_battle_objectDelayActionStep(DelayStepResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmpLhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        result->cmpRhs = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result->cmpLhs = 0;
        result->cmpRhs = carry ? 0u : 1u;
    }
}

/* Wait DELAY_FRAMES_battle_objectDelayActionStep frames, then move the object on to its next action. */
static DelayStepResult delay_action_step(u32 obj, u32 r1, bool carry, bool overflow) {
    DelayStepResult result;
    u32 phase = LD8(obj + oBattleObject_CurPhase);
    u32 timer;

    result.r1 = r1;

    if (phase == 0) {
        /* first frame: start the countdown */
        result.r1 = DELAY_PHASE_COUNTING;
        ST8(obj + oBattleObject_CurPhase, DELAY_PHASE_COUNTING);
        ST32(obj + oBattleObject_TimerAndTimer2, DELAY_FRAMES_battle_objectDelayActionStep);
        result.r0 = DELAY_FRAMES_battle_objectDelayActionStep;
        result.nzValue = DELAY_FRAMES_battle_objectDelayActionStep;
        keep_carry_overflow_battle_objectDelayActionStep(&result, carry, overflow);
        return result;
    }

    timer = LD16(obj + oBattleObject_Timer);
    ST16(obj + oBattleObject_Timer, timer - 1);
    result.r0 = timer - 1;
    result.cmpLhs = timer;
    result.cmpRhs = 1;

    if (timer <= 1) {
        /* countdown over: switch action and restart its phases */
        ST8(obj + oBattleObject_CurAction, ACTION_AFTER_DELAY_battle_objectDelayActionStep);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
    }

    result.nzValue = result.r0;
    return result;
}

/* battle_objectDelayActionStep(r5 = battle object) -> r0, r1, nzcv */
Next battle_objectDelayActionStep(void) {
    DelayStepResult result = delay_action_step(R5, R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_objMoveToPanelPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_checkFrontPanelLine_result;
/* register form: generated wrapper: battle_checkFrontPanelLine has no typed C interface yet */
static inline call_battle_checkFrontPanelLine_result call_battle_checkFrontPanelLine(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkFrontPanelLine);
    return (call_battle_checkFrontPanelLine_result){ R0, R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setCoordinatesFromPanels_result_battle_objMoveToPanelPhase;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battle_objMoveToPanelPhase call_object_setCoordinatesFromPanels_battle_objMoveToPanelPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battle_objMoveToPanelPhase){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define MOVE_PHASE_STARTED      4     /* any nonzero phase means the move is under way */
#define MOVE_DURATION           0x10  /* total frames of the move */
#define MOVE_WARP_TIME          0xD   /* frames left when the object switches panels */
#define MOVE_ANIM_LEAVE         4
#define MOVE_ANIM_ARRIVE        3
#define ACTION_AFTER_MOVE       0x18
#define ACTION_NO_PANEL_TO_MOVE 0x1C

typedef struct {
    u32 r0;           /* value left in r0; N and Z follow it */
    u32 addA, addB;   /* an addition that reproduces the final C and V flags */
} MovePhaseResult;

/* Pack r0 with the carry and overflow flags the move step ends with. */
static MovePhaseResult move_phase_result(u32 r0, bool carry, bool overflow) {
    MovePhaseResult result;

    result.r0 = r0;
    if (carry && overflow) {
        result.addA = 0x80000000;
        result.addB = 0x80000000;
    } else if (carry) {
        result.addA = 0xFFFFFFFF;
        result.addB = 1;
    } else if (overflow) {
        result.addA = 0x7FFFFFFF;
        result.addB = 1;
    } else {
        result.addA = 0;
        result.addB = 0;
    }
    return result;
}

/* Switch to another action, restarting its phase counter. */
static void set_action(u32 obj, u32 action) {
    ST8(obj + oBattleObject_CurAction, action);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
}

/* First frame: pick the destination panel and start the leaving animation.
 * With no panel available, the object changes action instead. */
static MovePhaseResult start_panel_move(u32 obj) {
    ST8(obj + oBattleObject_CurPhase, MOVE_PHASE_STARTED);

    call_battle_checkFrontPanelLine_result panel = call_battle_checkFrontPanelLine(obj);
    if (panel.r0 == 0) {
        set_action(obj, ACTION_NO_PANEL_TO_MOVE);
        return move_phase_result(0, panel.c, panel.v);
    }

    ST8(obj + oBattleObject_FuturePanelX, panel.r0);
    ST8(obj + oBattleObject_FuturePanelY, panel.r1);
    ST8(obj + oBattleObject_CurAnim, MOVE_ANIM_LEAVE);
    ST16(obj + oBattleObject_Timer, MOVE_DURATION);
    return move_phase_result(MOVE_DURATION, panel.c, panel.v);
}

/* Later frames: count down, warp to the destination partway through,
 * and change action when the timer runs out. */
static MovePhaseResult continue_panel_move(u32 obj) {
    s32 timeLeft = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u32)timeLeft);

    if (timeLeft == MOVE_WARP_TIME) {
        u32 panelX = LD8(obj + oBattleObject_FuturePanelX);
        u32 panelY = LD8(obj + oBattleObject_FuturePanelY);
        ST8(obj + oBattleObject_PanelX, panelX);
        ST8(obj + oBattleObject_PanelY, panelY);

        call_object_setCoordinatesFromPanels_result_battle_objMoveToPanelPhase coords = call_object_setCoordinatesFromPanels_battle_objMoveToPanelPhase(obj);
        ST8(obj + oBattleObject_CurAnim, MOVE_ANIM_ARRIVE);
        return move_phase_result(MOVE_ANIM_ARRIVE, coords.c, coords.v);
    }

    /* The remaining paths end with the flags of a compare against zero: C set, V clear. */
    if (timeLeft > 0)
        return move_phase_result((u32)timeLeft, true, false);

    set_action(obj, ACTION_AFTER_MOVE);
    return move_phase_result(0, true, false);
}

/* One frame of an object's move to another panel. */
static MovePhaseResult move_to_panel_phase(u32 obj) {
    if (LD8(obj + oBattleObject_CurPhase) == 0)
        return start_panel_move(obj);
    return continue_panel_move(obj);
}

/* battle_objMoveToPanelPhase(r5 = battle object) -> r0, flags */
Next battle_objMoveToPanelPhase(void) {
    MovePhaseResult result = move_to_panel_phase(R5);
    R0 = result.r0;
    SET_FLAGS_ADD(result.addA, result.addB);  /* C and V */
    SET_FLAGS_NZ(result.r0);                  /* N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_objectDespawnTimerHandler ── */
typedef struct {
    u32 r0;           /* value left in r0; N and Z always reflect it */
    u32 r1;
    bool countedDown; /* true if the timer was ticked, which also sets C and V */
    u32 timerBefore;  /* timer value before the tick */
} DespawnResult;

/* Despawn state of a battle object. The first call starts the despawn animation
 * and a short timer. Later calls count the timer down, and when it runs out they
 * disable the object's collision and move it to the destroy state. */
static DespawnResult tick_despawn_timer(u32 obj, u32 r1) {
    DespawnResult result;
    result.r1 = r1;
    result.countedDown = false;
    result.timerBefore = 0;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 4);
        ST8(obj + oBattleObject_CurAnim, 4);
        ST32(obj + oBattleObject_TimerAndTimer2, 3);
        result.r0 = 3;
        result.r1 = 4;
        return result;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    result.countedDown = true;
    result.timerBefore = timer;
    result.r0 = timer - 1;
    ST16(obj + oBattleObject_Timer, result.r0);

    if ((s32)result.r0 < 0) {
        u32 collision = LD32(obj + oBattleObject_CollisionDataPtr);
        ST8(collision + oCollisionData_Enabled, 0);
        ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
        result.r0 = CUR_STATE_DESTROY;
        result.r1 = collision;
    }
    return result;
}

/* register form: the first call leaves C and V as the caller had them, while a
 * timer tick sets them from the subtraction, so the flag update must branch */
Next battle_objectDespawnTimerHandler(void) {
    DespawnResult result = tick_despawn_timer(R5, R1);
    R0 = result.r0;
    R1 = result.r1;
    if (result.countedDown)
        SET_FLAGS_CMP(result.timerBefore, 1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_findNearestColumnInFront ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_findNearestColumnInFront;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_findNearestColumnInFront call_object_getFrontDirection_battle_findNearestColumnInFront(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_findNearestColumnInFront){ R0 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_object_getPanelsInColumnFiltered_result_battle_findNearestColumnInFront;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result_battle_findNearestColumnInFront call_object_getPanelsInColumnFiltered_battle_findNearestColumnInFront(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result_battle_findNearestColumnInFront){ R0, R1, R2, R3, R4, R5, R6 };
}

/* Result of the column search, plus the operands of the comparison whose
 * C and V flags the callers see. */
typedef struct {
    u32 column;             /* 1..6, or 0 if no column was found */
    u32 flagLhs, flagRhs;
} ColumnSearch;

/* Scan columns one at a time, starting at the far edge of the field and moving
 * against the object's front direction, until reaching a column that has a panel
 * passing the alliance's filter. The object's own column ends the search.
 *
 * register form: the panel list is a stack buffer whose guest address is passed
 * to object_getPanelsInColumnFiltered in r7; r4, r6 and r7 are restored after
 * that call, and r1 holds the object's column when the search stops there. */
static ColumnSearch find_nearest_column(u32 object) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    ColumnSearch search;

    SP -= 0x2C;                         /* [SP] = step, SP+4 = panel list */
    ST32(SP, 0 - call_object_getFrontDirection_battle_findNearestColumnInFront(object).r0);

    u32 column = LD8(object + oBattleObject_Alliance) != 0 ? 1 : 6;

    for (;;) {
        u32 ownColumn = LD8(object + oBattleObject_PanelX);
        if (column == ownColumn) {
            R1 = ownColumn;
            search.column = 0;
            search.flagLhs = column;
            search.flagRhs = ownColumn;
            break;
        }

        /* two filter words per alliance */
        u32 filter = A_byte_80BA228 + (LD8(object + oBattleObject_Alliance) << 3);
        u32 panelCount = call_object_getPanelsInColumnFiltered_battle_findNearestColumnInFront(
            column, LD32(filter), LD32(filter + 4), SP + 4).r0;
        if (panelCount != 0) {
            search.column = column;
            search.flagLhs = 0;         /* found: C and V both clear */
            search.flagRhs = 1;
            break;
        }

        column += LD32(SP);
        if ((s32)column < 1) {
            search.column = 0;
            search.flagLhs = column;
            search.flagRhs = 1;
            break;
        }
        if ((s32)column > 6) {
            search.column = 0;
            search.flagLhs = column;
            search.flagRhs = 6;
            break;
        }
    }

    SP += 0x2C;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    return search;
}

/* battle_findNearestColumnInFront(r5 = battle object) -> r0 = column or 0, c, v */
Next battle_findNearestColumnInFront(void) {
    ColumnSearch search = find_nearest_column(R5);
    R0 = search.column;
    SET_FLAGS_CMP(search.flagLhs, search.flagRhs);
    RETURN_TO_CALLER();
}

/* ── battle_checkFrontPanelLine ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_checkFrontPanelLine;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_checkFrontPanelLine call_object_getFrontDirection_battle_checkFrontPanelLine(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_checkFrontPanelLine){ R0 };
}

typedef struct { u32 r0; bool c, v; } call_object_isValidPanel_result_battle_checkFrontPanelLine;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_battle_checkFrontPanelLine call_object_isValidPanel_battle_checkFrontPanelLine(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_battle_checkFrontPanelLine){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_object_getPanelsInColumnFiltered_result_battle_checkFrontPanelLine;
/* register form: generated wrapper: object_getPanelsInColumnFiltered has no typed C interface yet */
static inline call_object_getPanelsInColumnFiltered_result_battle_checkFrontPanelLine call_object_getPanelsInColumnFiltered_battle_checkFrontPanelLine(u32 r0, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(object_getPanelsInColumnFiltered);
    return (call_object_getPanelsInColumnFiltered_result_battle_checkFrontPanelLine){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r5; bool c, v; } call_object_checkPanelParameters_result_battle_checkFrontPanelLine;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_checkFrontPanelLine call_object_checkPanelParameters_battle_checkFrontPanelLine(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_checkFrontPanelLine){ R0, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define FRONT_LINE_MAX_DISTANCE 6   /* columns 1..5 ahead are searched */
#define PANEL_LIST_FRAME 0x24       /* 0x18-byte panel list below the original's 3 saved words */

/* Search the columns in front of the object for the first one holding a panel that matches
 * the alliance's filter, then step back one column from it.
 * Returns that column if its panel passes the second check or is the object's own panel,
 * else 0. Also leaves r1-r3 and C/V as the original does. */
/* register form: the panel list is a stack buffer whose guest address is passed to
 * object_getPanelsInColumnFiltered (r7), and exit r1-r3 and C/V differ per path */
static u32 check_front_panel_line(u32 obj) {
    u32 saved_r7 = R7;
    u32 result = 0;
    u32 panel_list;
    u32 distance;

    SP -= PANEL_LIST_FRAME;
    panel_list = SP;

    for (distance = 1; ; distance++) {
        u32 column = call_object_getFrontDirection_battle_checkFrontPanelLine(obj).r0 * distance
                     + LD8(obj + oBattleObject_PanelX);

        /* off the field: give up (C/V stay as object_isValidPanel left them) */
        if (call_object_isValidPanel_battle_checkFrontPanelLine(column, 1).r0 == 0) {
            R1 = 1;
            break;
        }

        u32 filter = LD32(A_off_80BA308 + LD8(obj + oBattleObject_Alliance) * 4);
        if (call_object_getPanelsInColumnFiltered_battle_checkFrontPanelLine(column, filter, 0, panel_list).r0 != 0) {
            /* first listed panel: low 3 bits = column, high nibble = row */
            u32 back_step = 0 - call_object_getFrontDirection_battle_checkFrontPanelLine(obj).r0;
            u32 packed = LD8(panel_list);
            u32 row = packed >> 4;
            u32 prev_column = (packed & 7) + back_step;

            u32 passed = call_object_checkPanelParameters_battle_checkFrontPanelLine(
                prev_column, row, LD32(A_dword_80BA314), LD32(A_dword_80BA318)).r0;
            R1 = row;

            if (passed != 0) {
                result = prev_column;
            } else {
                /* otherwise only the object's own panel is accepted */
                u32 own_x = LD8(obj + oBattleObject_PanelX);
                u32 own_y = LD8(obj + oBattleObject_PanelY);
                R2 = own_x;
                R3 = own_y;
                SET_FLAGS_CMP(prev_column, own_x);
                if (prev_column == own_x) {
                    SET_FLAGS_CMP(row, own_y);
                    if (row == own_y)
                        result = prev_column;
                }
            }
            break;
        }

        if (distance + 1 >= FRONT_LINE_MAX_DISTANCE) {
            /* nothing found in range */
            SET_FLAGS_CMP(distance + 1, FRONT_LINE_MAX_DISTANCE);
            break;
        }
    }

    SP += PANEL_LIST_FRAME;
    R7 = saved_r7;
    return result;
}

/* battle_checkFrontPanelLine(r5 = battle object) -> r0 = panel column or 0 */
Next battle_checkFrontPanelLine(void) {
    R0 = check_front_panel_line(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteEffectObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battle_initSpriteEffectObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r12; } call_sprite_decompressTemp_result_battle_initSpriteEffectObject;
/* register form: generated wrapper: sprite_decompressTemp has no typed C interface yet */
static inline call_sprite_decompressTemp_result_battle_initSpriteEffectObject call_sprite_decompressTemp_battle_initSpriteEffectObject(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_decompressTemp);
    return (call_sprite_decompressTemp_result_battle_initSpriteEffectObject){ R4, R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initSpriteEffectObject;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initSpriteEffectObject call_sprite_load_battle_initSpriteEffectObject(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initSpriteEffectObject){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initSpriteEffectObject;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initSpriteEffectObject call_sprite_loadAnimationData_battle_initSpriteEffectObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initSpriteEffectObject){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_initSpriteEffectObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_initSpriteEffectObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battle_initSpriteEffectObject;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battle_initSpriteEffectObject call_sprite_setPalette_battle_initSpriteEffectObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battle_initSpriteEffectObject){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_initSpriteEffectObject;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_initSpriteEffectObject call_object_getFlip_battle_initSpriteEffectObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_initSpriteEffectObject){ R0 };
}

typedef struct { bool v; } call_sprite_setFlip_result_battle_initSpriteEffectObject;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_initSpriteEffectObject call_sprite_setFlip_battle_initSpriteEffectObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_initSpriteEffectObject){ OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_sub_8010DF6_result;
/* register form: generated wrapper: sub_8010DF6 has no typed C interface yet */
static inline call_sub_8010DF6_result call_sub_8010DF6(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_8010DF6);
    return (call_sub_8010DF6_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set up a newly spawned sprite effect object: place it on its panel at ground
 * height, load its sprite and first animation, apply palette and facing, then
 * advance it to the update state.
 * Returns the new state word (CUR_STATE_UPDATE). */
static u32 init_sprite_effect_object(u32 object) {
    call_object_setCoordinatesFromPanels_battle_initSpriteEffectObject(object);
    ST16(object + oBattleObject_Z16, 0);

    /* Sprite 0x0E of category 8 */
    call_sprite_decompressTemp_battle_initSpriteEffectObject(8, 0xE);
    call_sprite_load_battle_initSpriteEffectObject(0x80, 8, 0xE, object);
    call_sprite_loadAnimationData_battle_initSpriteEffectObject(object);
    call_sprite_noShadow_battle_initSpriteEffectObject(object);

    /* Start on animation 0 */
    ST8(object + oBattleObject_CurAnim, 0);
    ST8(object + oBattleObject_CurAnimCopy, 0);
    call_sprite_setAnimation_battle_initSpriteEffectObject(0, object);
    call_sprite_loadAnimationData_battle_initSpriteEffectObject(object);

    call_sprite_setPalette_battle_initSpriteEffectObject(0, object);

    /* Face the same way as the object */
    u32 flip = call_object_getFlip_battle_initSpriteEffectObject(object).r0;
    call_sprite_setFlip_battle_initSpriteEffectObject(flip, object);

    /* The state is stored through r5 as sub_8010DF6 leaves it */
    u32 updated_object = call_sub_8010DF6(2, 0xE, 1, object).r5;
    ST32(updated_object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);

    return CUR_STATE_UPDATE;
}

/* battle_initSpriteEffectObject(r5 = battle object) */
Next battle_initSpriteEffectObject(void) {
    R0 = init_sprite_effect_object(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchCurActionHandler ── */
/* Call one action handler through its code address.
 * Handlers are entered with r0 = action offset and r1 = their own address.
 * Whatever they leave in the registers and flags is passed on to our caller. */
static void call_action_handler_battle_dispatchCurActionHandler(u32 actionOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = actionOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle object's current action.
 * CurAction is already a byte offset into the handler table (a multiple of 4). */
static void dispatch_cur_action(u32 battleObject) {
    u32 actionOffset = LD8(battleObject + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80BA3EC + actionOffset);

    call_action_handler_battle_dispatchCurActionHandler(actionOffset, handler);
}

/* battle_dispatchCurActionHandler(r5 = battle object) */
Next battle_dispatchCurActionHandler(void) {
    dispatch_cur_action(R5);
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_checkPanelAction;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_checkPanelAction call_PlaySoundEffect_battle_checkPanelAction(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_checkPanelAction){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelParameters_result_battle_checkPanelAction;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_checkPanelAction call_object_getPanelParameters_battle_checkPanelAction(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_checkPanelAction){ R0, R2, R3 };
}

#define SOUND_PANEL_ACTION     0x94
#define PANEL_ACTION_ANIM      0x13
#define PANEL_ACTION_DELAY     10
#define PANEL_ACTION_PHASE     4
#define PANEL_FLAGS_REQUIRED   0x10010
#define ACTION_PANEL_OK        0x04
#define ACTION_PANEL_BAD       0x24
#define HEADER_FLAG_BIT1       0x02

struct panel_action_result {
    u32 r0;               /* also the value N/Z are taken from */
    u32 r1;
    u32 addend_a;         /* a + b reproduces the final C and V flags */
    u32 addend_b;
};

/* Pick two addends whose sum sets exactly the given carry and overflow flags. */
static void set_carry_overflow_addends(struct panel_action_result *out, bool carry, bool overflow) {
    if (carry && overflow) {
        out->addend_a = 0x80000000;
        out->addend_b = 0x80000000;
    } else if (carry) {
        out->addend_a = 0xFFFFFFFF;
        out->addend_b = 1;
    } else if (overflow) {
        out->addend_a = 0x7FFFFFFF;
        out->addend_b = 1;
    } else {
        out->addend_a = 0;
        out->addend_b = 0;
    }
}

/* First frame: start the animation, play the sound and arm a short timer.
 * Once the timer runs out, choose the next action from the flags of the panel
 * the object is on. r1 is returned unchanged while the timer is still running. */
static struct panel_action_result check_panel_action(u32 object, u32 r1, u32 r2) {
    struct panel_action_result result;

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        ST8(object + oBattleObject_CurPhase, PANEL_ACTION_PHASE);
        ST8(object + oBattleObject_CurAnim, PANEL_ACTION_ANIM);
        call_PlaySoundEffect_result_battle_checkPanelAction sound = call_PlaySoundEffect_battle_checkPanelAction(SOUND_PANEL_ACTION, r2);
        ST8(object + oObjectHeader_Flags,
            LD8(object + oObjectHeader_Flags) | HEADER_FLAG_BIT1);
        ST32(object + oBattleObject_TimerAndTimer2, PANEL_ACTION_DELAY);

        result.r0 = PANEL_ACTION_DELAY;
        result.r1 = HEADER_FLAG_BIT1;
        set_carry_overflow_addends(&result, sound.c, sound.v);
        return result;
    }

    u32 timer = LD16(object + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(object + oBattleObject_Timer, remaining);
    if ((s32)remaining > 0) {
        result.r0 = remaining;
        result.r1 = r1;
        set_carry_overflow_addends(&result, timer >= 1, false);
        return result;
    }

    u32 x = LD8(object + oBattleObject_PanelX);
    u32 y = LD8(object + oBattleObject_PanelY);
    u32 panel_flags = call_object_getPanelParameters_battle_checkPanelAction(x, y).r0 & PANEL_FLAGS_REQUIRED;

    if (panel_flags == PANEL_FLAGS_REQUIRED)
        ST8(object + oBattleObject_CurAction, ACTION_PANEL_OK);
    else
        ST8(object + oBattleObject_CurAction, ACTION_PANEL_BAD);
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    result.r0 = 0;
    result.r1 = PANEL_FLAGS_REQUIRED;
    set_carry_overflow_addends(&result, panel_flags >= PANEL_FLAGS_REQUIRED, false);
    return result;
}

/* battle_checkPanelAction(r5 = battle object, r2 = passed on to the sound call) */
Next battle_checkPanelAction(void) {
    struct panel_action_result result = check_panel_action(R5, R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.addend_a, result.addend_b);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_phaseWaitTimerHandler ── */
enum {
    WAIT_PHASE_COUNTING_battle_phaseWaitTimerHandler = 4,
    WAIT_ANIM = 0xD,
    WAIT_FRAMES_battle_phaseWaitTimerHandler = 0x13,
    ACTION_AFTER_WAIT_battle_phaseWaitTimerHandler = 0xC,
};

typedef struct {
    u32 r0;
    /* operands of an addition that leaves the wanted C and V flags */
    u32 flagLhs;
    u32 flagRhs;
} WaitTimerResult_battle_phaseWaitTimerHandler;

/* Pick addition operands whose ADDS produces exactly this carry and overflow. */
static void encode_carry_overflow_battle_phaseWaitTimerHandler(WaitTimerResult_battle_phaseWaitTimerHandler *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->flagLhs = 0x80000000u;
        result->flagRhs = 0x80000000u;
    } else if (carry) {
        result->flagLhs = 0xFFFFFFFFu;
        result->flagRhs = 1;
    } else if (overflow) {
        result->flagLhs = 0x7FFFFFFFu;
        result->flagRhs = 1;
    } else {
        result->flagLhs = 0;
        result->flagRhs = 0;
    }
}

/* Battle phase that holds an animation for a few frames, then moves the object to its next action.
 * The first call only starts the wait, and leaves carry and overflow as they were. */
static WaitTimerResult_battle_phaseWaitTimerHandler wait_timer_phase(u32 object, bool carry, bool overflow) {
    WaitTimerResult_battle_phaseWaitTimerHandler result;

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        ST8(object + oBattleObject_CurPhase, WAIT_PHASE_COUNTING_battle_phaseWaitTimerHandler);
        ST8(object + oBattleObject_CurAnim, WAIT_ANIM);
        ST16(object + oBattleObject_Timer, WAIT_FRAMES_battle_phaseWaitTimerHandler);
        result.r0 = WAIT_FRAMES_battle_phaseWaitTimerHandler;
    } else {
        u32 timer = LD16(object + oBattleObject_Timer);
        u32 remaining = timer - 1;

        ST16(object + oBattleObject_Timer, remaining);
        /* carry and overflow come from the countdown subtraction */
        carry = timer >= 1;
        overflow = false;

        if ((s32)remaining > 0) {
            result.r0 = remaining;
        } else {
            ST8(object + oBattleObject_CurAction, ACTION_AFTER_WAIT_battle_phaseWaitTimerHandler);
            ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);
            result.r0 = 0;
        }
    }

    encode_carry_overflow_battle_phaseWaitTimerHandler(&result, carry, overflow);
    return result;
}

/* battle_phaseWaitTimerHandler(r5 = battle object) -> r0, flags */
Next battle_phaseWaitTimerHandler(void) {
    WaitTimerResult_battle_phaseWaitTimerHandler result = wait_timer_phase(R5, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    SET_FLAGS_ADD(result.flagLhs, result.flagRhs);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_leapForwardPhaseHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_leapForwardPhaseHandler;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_leapForwardPhaseHandler call_object_getFrontDirection_battle_leapForwardPhaseHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_leapForwardPhaseHandler){ R0 };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setCoordinatesFromPanels_result_battle_leapForwardPhaseHandler;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battle_leapForwardPhaseHandler call_object_setCoordinatesFromPanels_battle_leapForwardPhaseHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battle_leapForwardPhaseHandler){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; bool v; } call_object_getPanelParameters_result_battle_leapForwardPhaseHandler;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_leapForwardPhaseHandler call_object_getPanelParameters_battle_leapForwardPhaseHandler(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_leapForwardPhaseHandler){ R0, R3, OVERFLOW_FLAG() };
}

#define LEAP_TILES          3     /* panels covered by the leap, in the facing direction */
#define LEAP_HEIGHT         0x1E  /* starting height above the floor */
#define LEAP_FALL_SPEED     6     /* height lost per frame */
#define LEAP_ANIM           0xE
#define LEAP_FRAMES         5
#define ACTION_LANDED_ON_FLAGGED_PANEL  0x10
#define ACTION_LANDED_ELSEWHERE         0x1C

/* Register results of one frame of the leap. flag_a + flag_b is an addition
 * whose carry and overflow are the ones the handler leaves behind. */
typedef struct {
    u32 r0, r1, r2;
    u32 flag_a, flag_b;
} LeapResult;

/* Pick addition operands that produce the given carry and overflow flags. */
static void set_carry_overflow_battle_leapForwardPhaseHandler(LeapResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->flag_a = 0x80000000;
        result->flag_b = 0x80000000;
    } else if (carry) {
        result->flag_a = 0xFFFFFFFF;
        result->flag_b = 1;
    } else if (overflow) {
        result->flag_a = 0x7FFFFFFF;
        result->flag_b = 1;
    } else {
        result->flag_a = 0;
        result->flag_b = 0;
    }
}

/* Battle object leaps three panels forward. The first frame moves it to the target
 * panel and raises it; later frames lower it until the timer runs out, then the
 * next action depends on the panel it landed on. */
static LeapResult leap_forward_phase(u32 obj, u32 r1, u32 r2) {
    LeapResult result;
    result.r1 = r1;
    result.r2 = r2;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 4);

        u32 direction = call_object_getFrontDirection_battle_leapForwardPhaseHandler(obj).r0;
        u32 target_x = direction * LEAP_TILES + LD8(obj + oBattleObject_PanelX);
        ST8(obj + oBattleObject_PanelX, target_x);

        call_object_setCoordinatesFromPanels_result_battle_leapForwardPhaseHandler coords =
            call_object_setCoordinatesFromPanels_battle_leapForwardPhaseHandler(obj);
        ST16(obj + oBattleObject_Z16, LEAP_HEIGHT);
        ST8(obj + oBattleObject_CurAnim, LEAP_ANIM);
        ST32(obj + oBattleObject_TimerAndTimer2, LEAP_FRAMES);

        result.r0 = LEAP_FRAMES;
        result.r1 = coords.r1;
        result.r2 = coords.r2;
        set_carry_overflow_battle_leapForwardPhaseHandler(&result, coords.c, coords.v);
        return result;
    }

    /* Fall towards the floor. */
    ST16(obj + oBattleObject_Z16, LD16(obj + oBattleObject_Z16) - LEAP_FALL_SPEED);

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 frames_left = timer - 1;
    ST16(obj + oBattleObject_Timer, frames_left);
    if ((s32)frames_left > 0) {
        result.r0 = frames_left;
        set_carry_overflow_battle_leapForwardPhaseHandler(&result, true, false);
        return result;
    }

    /* Landed: test the panel's flags against the mask for this object's side. */
    call_object_getPanelParameters_result_battle_leapForwardPhaseHandler panel = call_object_getPanelParameters_battle_leapForwardPhaseHandler(
        LD8(obj + oBattleObject_PanelX), LD8(obj + oBattleObject_PanelY));
    u32 alliance = LD8(obj + oBattleObject_Alliance);
    u32 side_mask = LD32(A_off_80BA520 + alliance * 4);

    if (panel.r0 & side_mask)
        ST8(obj + oBattleObject_CurAction, ACTION_LANDED_ON_FLAGGED_PANEL);
    else
        ST8(obj + oBattleObject_CurAction, ACTION_LANDED_ELSEWHERE);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    result.r0 = 0;
    result.r1 = side_mask;
    result.r2 = A_off_80BA520;
    set_carry_overflow_battle_leapForwardPhaseHandler(&result, false, panel.v);
    return result;
}

/* battle_leapForwardPhaseHandler(r5 = battle object) -> r0, r1, r2, flags */
Next battle_leapForwardPhaseHandler(void) {
    LeapResult result = leap_forward_phase(R5, R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_ADD(result.flag_a, result.flag_b);  /* carry and overflow */
    SET_FLAGS_NZ(result.r0);                      /* N and Z follow r0 on every path */
    RETURN_TO_CALLER();
}

/* ── battle_phaseTimerCountdownHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_battle_shiftY16Z16ByOne_result;
/* register form: generated wrapper: battle_shiftY16Z16ByOne has no typed C interface yet */
static inline call_battle_shiftY16Z16ByOne_result call_battle_shiftY16Z16ByOne(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shiftY16Z16ByOne);
    return (call_battle_shiftY16Z16ByOne_result){ R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler call_PlaySoundEffect_battle_phaseTimerCountdownHandler(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    PHASE_START_ACTION = 0,
    PHASE_COUNTDOWN_battle_phaseTimerCountdownHandler = 4,
    ANIM_COUNTDOWN = 0xF,
    COUNTDOWN_FRAMES = 0x2E,
    COUNTDOWN_SOUND_FRAME = 0x15,
    ACTION_AFTER_COUNTDOWN = 0x14,
    SFX_COUNTDOWN_START = 0xAB + 0xFF,
    SFX_COUNTDOWN_WARNING = 0x15 + 0xFF
};

/* Exit flags: a value giving N/Z, and a pair of addends giving C/V. */
typedef struct {
    u32 nz_value;
    u32 add_a;
    u32 add_b;
} PhaseTimerFlags;

static PhaseTimerFlags phase_timer_flags(u32 nz_value, bool carry, bool overflow) {
    PhaseTimerFlags flags;

    flags.nz_value = nz_value;
    if (carry && overflow) {
        flags.add_a = 0x80000000u;
        flags.add_b = 0x80000000u;
    } else if (carry) {
        flags.add_a = 0xFFFFFFFFu;
        flags.add_b = 1;
    } else if (overflow) {
        flags.add_a = 0x7FFFFFFFu;
        flags.add_b = 1;
    } else {
        flags.add_a = 0;
        flags.add_b = 0;
    }
    return flags;
}

/* Battle object phase: on the first frame, start the countdown animation and
 * timer. Afterwards count down, play a warning sound partway through, and move
 * to the next action when the timer runs out.
 * *r0 is left as PlaySoundEffect leaves it on the warning-sound frame. */
static PhaseTimerFlags phase_timer_countdown(u32 object, u32 r2, u32 *r0) {
    if (LD8(object + oBattleObject_CurPhase) == PHASE_START_ACTION) {
        ST8(object + oBattleObject_CurPhase, PHASE_COUNTDOWN_battle_phaseTimerCountdownHandler);
        ST8(object + oBattleObject_CurAnim, ANIM_COUNTDOWN);
        call_battle_shiftY16Z16ByOne(object);
        call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler sound = call_PlaySoundEffect_battle_phaseTimerCountdownHandler(SFX_COUNTDOWN_START, r2);

        ST16(object + oBattleObject_Timer, COUNTDOWN_FRAMES);
        *r0 = COUNTDOWN_FRAMES;
        return phase_timer_flags(COUNTDOWN_FRAMES, sound.c, sound.v);
    }

    u32 timer = LD16(object + oBattleObject_Timer) - 1;
    ST16(object + oBattleObject_Timer, timer);

    if (timer == COUNTDOWN_SOUND_FRAME) {
        call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler sound = call_PlaySoundEffect_battle_phaseTimerCountdownHandler(SFX_COUNTDOWN_WARNING, r2);
        u32 nz_value = 1;

        if (sound.z)
            nz_value = 0;
        else if (sound.n)
            nz_value = 0x80000000u;
        return phase_timer_flags(nz_value, sound.c, sound.v);
    }

    if ((s32)timer > 0) {
        /* still counting: flags of comparing the timer with 0 */
        *r0 = timer;
        return phase_timer_flags(timer, true, false);
    }

    /* time is up: next action, starting from its first phase */
    ST8(object + oBattleObject_CurAction, ACTION_AFTER_COUNTDOWN);
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    *r0 = 0;
    return phase_timer_flags(0, true, false);
}

/* battle_phaseTimerCountdownHandler(r5 = battle object, r2 = passed to the sound call) */
Next battle_phaseTimerCountdownHandler(void) {
    PhaseTimerFlags flags = phase_timer_countdown(R5, R2, &R0);
    SET_FLAGS_ADD(flags.add_a, flags.add_b);
    SET_FLAGS_NZ(flags.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_actionPanelElementSpawnTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnPanelElementCollisionRegion_result;
/* register form: generated wrapper: battle_spawnPanelElementCollisionRegion has no typed C interface yet */
static inline call_battle_spawnPanelElementCollisionRegion_result call_battle_spawnPanelElementCollisionRegion(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_spawnPanelElementCollisionRegion);
    return (call_battle_spawnPanelElementCollisionRegion_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_effectAtObjectPanelWithRandomOffset_result;
/* register form: generated wrapper: spawn_effectAtObjectPanelWithRandomOffset has no typed C interface yet */
static inline call_spawn_effectAtObjectPanelWithRandomOffset_result call_spawn_effectAtObjectPanelWithRandomOffset(u32 r5) {
    R5 = r5;
    GUEST_CALL(spawn_effectAtObjectPanelWithRandomOffset);
    return (call_spawn_effectAtObjectPanelWithRandomOffset_result){ R1, R2, R3, R4, R5, R6, R7 };
}

enum {
    SPAWN_PHASE_RUNNING = 4,
    SPAWN_ANIM = 0x10,
    SPAWN_DURATION = 0x48,      /* total frames the action lasts */
    SPAWN_INTERVAL = 0xC,       /* frames between element spawns */
    SPAWN_NEXT_ACTION = 0x18
};

/* One frame of the panel-element spawning action: every SPAWN_INTERVAL frames
 * spawn a panel element hit region and an effect, until the duration runs out.
 * Stores the duration timer's value from before this tick in *durationBefore.
 * Returns what is left in r0: the remaining duration, or 0 once the action ends. */
static u32 tick_panel_element_spawn(u32 obj, u32 *durationBefore) {
    u32 intervalBefore;
    u32 duration;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, SPAWN_PHASE_RUNNING);
        ST8(obj + oBattleObject_CurAnim, SPAWN_ANIM);
        ST16(obj + oBattleObject_Timer, SPAWN_DURATION);
        ST16(obj + oBattleObject_Timer2, 0);    /* spawn on the first frame */
    }

    intervalBefore = LD16(obj + oBattleObject_Timer2);
    ST16(obj + oBattleObject_Timer2, intervalBefore - 1);
    if (intervalBefore <= 1) {
        call_battle_spawnPanelElementCollisionRegion(obj);
        ST16(obj + oBattleObject_Timer2, SPAWN_INTERVAL);
        call_spawn_effectAtObjectPanelWithRandomOffset(obj);
    }

    *durationBefore = LD16(obj + oBattleObject_Timer);
    duration = *durationBefore - 1;
    ST16(obj + oBattleObject_Timer, duration);
    if (*durationBefore > 1)
        return duration;

    /* Time is up: move on to the next action, resetting the phase. */
    ST8(obj + oBattleObject_CurAction, SPAWN_NEXT_ACTION);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    return 0;
}

/* battle_actionPanelElementSpawnTick(r5 = battle object) */
Next battle_actionPanelElementSpawnTick(void) {
    u32 durationBefore;

    R0 = tick_panel_element_spawn(R5, &durationBefore);
    SET_FLAGS_CMP(durationBefore, 1);   /* C and V come from the duration countdown */
    SET_FLAGS_NZ(R0);                   /* N and Z match the value left in r0 */
    RETURN_TO_CALLER();
}

/* ── battle_phaseCheckPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_phaseCheckPanel;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_phaseCheckPanel call_PlaySoundEffect_battle_phaseCheckPanel(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_phaseCheckPanel){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelParameters_result_battle_phaseCheckPanel;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_phaseCheckPanel call_object_getPanelParameters_battle_phaseCheckPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_phaseCheckPanel){ R0, R2, R3 };
}

#define CHECK_PANEL_SOUND         0x94
#define CHECK_PANEL_ANIM          3
#define CHECK_PANEL_WAIT_FRAMES   2
#define CHECK_PANEL_PHASE_WAIT    4
#define CHECK_PANEL_OBJECT_FLAG   0x02
#define CHECK_PANEL_REQUIRED      0x10010  /* panel parameter bits that must all be set */
#define CHECK_PANEL_ACTION_PASS   4
#define CHECK_PANEL_ACTION_FAIL   0x18

typedef struct {
    u32 r0;             /* also decides N and Z */
    u32 r1;
    u32 cmpLhs, cmpRhs; /* a compare that leaves the original's C and V */
} CheckPanelResult;

/* Pick compare operands that produce the given carry and overflow flags. */
static void operands_for_carry_overflow_battle_phaseCheckPanel(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (overflow) {
        *lhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        *rhs = carry ? 1u : 0xFFFFFFFFu;
    } else {
        *lhs = 0;
        *rhs = carry ? 0u : 1u;
    }
}

/* Battle object phase: play a sound and wait briefly, then choose the next
 * action depending on the panel the object is on. */
static CheckPanelResult check_panel_phase(u32 object, u32 r1, u32 soundArg) {
    CheckPanelResult result;
    u32 phase = LD8(object + oBattleObject_CurPhase);
    u32 timer, panelFlags, action;

    if (phase == 0) {
        /* First frame: set up the animation, sound and wait timer */
        ST8(object + oBattleObject_CurPhase, CHECK_PANEL_PHASE_WAIT);
        ST8(object + oBattleObject_CurAnim, CHECK_PANEL_ANIM);
        call_PlaySoundEffect_result_battle_phaseCheckPanel sound = call_PlaySoundEffect_battle_phaseCheckPanel(CHECK_PANEL_SOUND, soundArg);
        ST8(object + oObjectHeader_Flags,
            LD8(object + oObjectHeader_Flags) | CHECK_PANEL_OBJECT_FLAG);
        ST32(object + oBattleObject_TimerAndTimer2, CHECK_PANEL_WAIT_FRAMES);

        result.r0 = CHECK_PANEL_WAIT_FRAMES;
        result.r1 = CHECK_PANEL_OBJECT_FLAG;
        operands_for_carry_overflow_battle_phaseCheckPanel(sound.c, sound.v, &result.cmpLhs, &result.cmpRhs);
        return result;
    }

    /* Count down the wait */
    timer = LD16(object + oBattleObject_Timer);
    ST16(object + oBattleObject_Timer, timer - 1);
    if ((s32)(timer - 1) > 0) {
        result.r0 = timer - 1;
        result.r1 = r1;
        result.cmpLhs = timer;
        result.cmpRhs = 1;
        return result;
    }

    /* Wait is over: check the panel under the object */
    panelFlags = call_object_getPanelParameters_battle_phaseCheckPanel(LD8(object + oBattleObject_PanelX),
                                                LD8(object + oBattleObject_PanelY)).r0;
    panelFlags &= CHECK_PANEL_REQUIRED;
    action = (panelFlags == CHECK_PANEL_REQUIRED) ? CHECK_PANEL_ACTION_PASS
                                                  : CHECK_PANEL_ACTION_FAIL;
    ST8(object + oBattleObject_CurAction, action);
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    result.r0 = 0;
    result.r1 = CHECK_PANEL_REQUIRED;
    result.cmpLhs = panelFlags;
    result.cmpRhs = CHECK_PANEL_REQUIRED;
    return result;
}

/* battle_phaseCheckPanel(r5 = battle object, r2 = passed to PlaySoundEffect) */
Next battle_phaseCheckPanel(void) {
    CheckPanelResult result = check_panel_phase(R5, R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_actionWaitFrames ── */
enum {
    WAIT_PHASE_COUNTING = 4,
    WAIT_FRAME_COUNT = 30,
    ACTION_AFTER_WAIT_battle_actionWaitFrames = 8
};

typedef struct {
    u32 r0;           /* last value the action worked with; N and Z follow it */
    u32 r1;
    bool counted;     /* true if the timer was ticked this frame */
    u32 timer_before; /* timer value before the tick (sets C and V) */
} WaitFramesResult;

/* Battle action: hold the object still for 30 frames, then move on to action 8. */
static WaitFramesResult wait_frames(u32 object, u32 r1) {
    WaitFramesResult result = { 0, r1, false, 0 };

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        /* First frame: set the animation and start the timer. */
        ST8(object + oBattleObject_CurPhase, WAIT_PHASE_COUNTING);
        ST8(object + oBattleObject_CurAnim, 0);
        ST32(object + oBattleObject_TimerAndTimer2, WAIT_FRAME_COUNT);
        result.r0 = WAIT_FRAME_COUNT;
        result.r1 = WAIT_PHASE_COUNTING;
        return result;
    }

    u32 timer = LD16(object + oBattleObject_Timer);
    ST16(object + oBattleObject_Timer, timer - 1);
    result.counted = true;
    result.timer_before = timer;
    result.r0 = timer - 1;

    if ((s32)timer <= 1) {
        /* Time is up: switch action and reset its phase. */
        ST8(object + oBattleObject_CurAction, ACTION_AFTER_WAIT_battle_actionWaitFrames);
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
    }
    return result;
}

/* register form: the first-frame path must leave C and V untouched while the countdown path
 * sets them, so the flags can only be written conditionally. */
Next battle_actionWaitFrames(void) {
    WaitFramesResult result = wait_frames(R5, R1);
    R0 = result.r0;
    R1 = result.r1;
    if (result.counted)
        SET_FLAGS_CMP(result.timer_before, 1);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objPhase4Anim6Wait15 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_spawnRelatedType4Object_result;
/* register form: generated wrapper: battle_spawnRelatedType4Object has no typed C interface yet */
static inline call_battle_spawnRelatedType4Object_result call_battle_spawnRelatedType4Object(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnRelatedType4Object);
    return (call_battle_spawnRelatedType4Object_result){ R0, R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands of a CMP that leaves the carry and overflow flags the routine ends with. */
typedef struct {
    u32 lhs;
    u32 rhs;
} FlagOperands_battle_objPhase4Anim6Wait15;

/* Pick CMP operands that reproduce a given carry/overflow pair. */
static FlagOperands_battle_objPhase4Anim6Wait15 operands_for_carry_overflow_battle_objPhase4Anim6Wait15(bool carry, bool overflow) {
    FlagOperands_battle_objPhase4Anim6Wait15 ops;

    if (overflow) {
        ops.lhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        ops.rhs = carry ? 1u : 0xFFFFFFFFu;
    } else {
        ops.lhs = 0;
        ops.rhs = carry ? 0u : 1u;
    }
    return ops;
}

/* Battle object phase 4, animation 6: spawn the related effect object, wait 15 frames,
 * then switch to action 0xC.
 * Returns the value left in r0; *flags receives the operands behind the final C and V. */
static u32 obj_phase4_anim6_wait15(u32 r1, u32 r2, u32 r3, u32 obj, FlagOperands_battle_objPhase4Anim6Wait15 *flags) {
    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        /* first frame: start the animation and the wait timer */
        ST8(obj + oBattleObject_CurPhase, 4);
        ST8(obj + oBattleObject_CurAnim, 6);

        call_battle_spawnRelatedType4Object_result spawned =
            call_battle_spawnRelatedType4Object(r1, r2, r3, 1, obj);
        ST32(obj + oBattleObject_ExtraVars, spawned.r0);
        ST16(obj + oBattleObject_Timer, 0xF);

        /* C and V are whatever the spawn routine left */
        *flags = operands_for_carry_overflow_battle_objPhase4Anim6Wait15(spawned.c, spawned.v);
        return 0xF;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(obj + oBattleObject_Timer, remaining);

    /* C and V come from the countdown subtraction */
    flags->lhs = timer;
    flags->rhs = 1;

    if ((s32)remaining > 0)
        return remaining;

    /* wait is over: move on to the next action */
    ST8(obj + oBattleObject_CurAction, 0xC);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    return 0;
}

Next battle_objPhase4Anim6Wait15(void) {
    FlagOperands_battle_objPhase4Anim6Wait15 flags;
    R0 = obj_phase4_anim6_wait15(R1, R2, R3, R5, &flags);
    SET_FLAGS_CMP(flags.lhs, flags.rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_objTimedWaitHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_80BAA0C_result;
/* register form: generated wrapper: sub_80BAA0C has no typed C interface yet */
static inline call_sub_80BAA0C_result call_sub_80BAA0C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80BAA0C);
    return (call_sub_80BAA0C_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r0;
    u32 r1;
} TimedWaitResult;

enum {
    TIMED_WAIT_PHASE_RUNNING = 4,
    TIMED_WAIT_ANIM = 5,
    TIMED_WAIT_FRAMES = 30,
    TIMED_WAIT_EVENT_TIME = 15,   /* frames left when sub_80BAA0C fires */
    TIMED_WAIT_NEXT_ACTION = 0x14
};

/* Battle object action: play an animation for 30 frames, run sub_80BAA0C halfway
 * through, then move on to the next action. */
/* register form: each path leaves different flags (C/V kept from entry on the first
 * frame, the callee's own after sub_80BAA0C, a CMP's otherwise), which the adapter
 * cannot select without branching. */
static TimedWaitResult timed_wait(u32 obj, u32 r1) {
    TimedWaitResult result;
    u32 timer;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        /* first frame: start the animation and the countdown */
        ST8(obj + oBattleObject_CurPhase, TIMED_WAIT_PHASE_RUNNING);
        ST8(obj + oBattleObject_CurAnim, TIMED_WAIT_ANIM);
        ST16(obj + oBattleObject_Timer, TIMED_WAIT_FRAMES);
        SET_FLAGS_NZ(TIMED_WAIT_FRAMES);
        result.r0 = TIMED_WAIT_FRAMES;
        result.r1 = TIMED_WAIT_PHASE_RUNNING;
        return result;
    }

    timer = (u32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);

    if (timer == TIMED_WAIT_EVENT_TIME) {
        call_sub_80BAA0C_result event = call_sub_80BAA0C(obj);
        result.r0 = event.r0;
        result.r1 = event.r1;
        return result;
    }

    if ((s32)timer <= 0) {
        /* time is up: switch action and reset its phase */
        ST8(obj + oBattleObject_CurAction, TIMED_WAIT_NEXT_ACTION);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        timer = 0;
    }

    SET_FLAGS_CMP(timer, 0);
    result.r0 = timer;
    result.r1 = r1;
    return result;
}

/* battle_objTimedWaitHandler(r5 = battle object) */
Next battle_objTimedWaitHandler(void) {
    TimedWaitResult result = timed_wait(R5, R1);
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── battle_claimTypedPanelForAlliance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4; } call_object_checkPanelTypeMatchesValue_800D618_result;
/* register form: generated wrapper: object_checkPanelTypeMatchesValue_800D618 has no typed C interface yet */
static inline call_object_checkPanelTypeMatchesValue_800D618_result call_object_checkPanelTypeMatchesValue_800D618(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_checkPanelTypeMatchesValue_800D618);
    return (call_object_checkPanelTypeMatchesValue_800D618_result){ R0, R2, R3, R4 };
}

typedef struct { u32 r1, r2; } call_object_setPanelAllianceTimerShort_result;
/* register form: generated wrapper: object_setPanelAllianceTimerShort has no typed C interface yet */
static inline call_object_setPanelAllianceTimerShort_result call_object_setPanelAllianceTimerShort(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_setPanelAllianceTimerShort);
    return (call_object_setPanelAllianceTimerShort_result){ R1, R2 };
}

#define CLAIM_COLUMNS      4  /* columns tried per alliance */
#define CLAIM_PANEL_ROWS   3  /* panel rows are 1..3 */

/* For each of the four columns listed for the object's alliance, look down the rows
 * for a panel whose type matches the alliance value. The first match hands that
 * column to object_setPanelAllianceTimerShort, and the search moves to the next column.
 * Returns what the original leaves in r1: the setter's r1 if the last column matched,
 * else the last row checked. */
static u32 claim_typed_panels_for_alliance(u32 object) {
    u32 left_in_r1 = 0;

    for (u32 column = 0; column < CLAIM_COLUMNS; column++) {
        for (u32 row = 1; row <= CLAIM_PANEL_ROWS; row++) {
            u32 alliance = LD8(object + oBattleObject_Alliance);
            /* Column order table: 4 panel X positions per alliance. */
            u32 panel_x = LD8(A_off_80BAA84 + alliance * CLAIM_COLUMNS + column);

            left_in_r1 = row;
            if (call_object_checkPanelTypeMatchesValue_800D618(
                    panel_x, row, LD8(object + oBattleObject_Alliance)).r0 != 0) {
                left_in_r1 = call_object_setPanelAllianceTimerShort(panel_x).r1;
                break;
            }
        }
    }
    return left_in_r1;
}

/* battle_claimTypedPanelForAlliance(r5 = battle object) */
Next battle_claimTypedPanelForAlliance(void) {
    R1 = claim_typed_panels_for_alliance(R5);
    /* C and V come from the column loop's final compare (4 against 3). */
    SET_FLAGS_CMP(CLAIM_COLUMNS, CLAIM_COLUMNS - 1);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseCheckPanelVoid ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_objectPhaseCheckPanelVoid;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_objectPhaseCheckPanelVoid call_PlaySoundEffect_battle_objectPhaseCheckPanelVoid(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_objectPhaseCheckPanelVoid){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelParameters_result_battle_objectPhaseCheckPanelVoid;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_objectPhaseCheckPanelVoid call_object_getPanelParameters_battle_objectPhaseCheckPanelVoid(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_objectPhaseCheckPanelVoid){ R0, R2, R3 };
}

/* Operands of a compare, used to describe the carry/overflow flags a path ends with. */
typedef struct {
    u32 lhs;
    u32 rhs;
} FlagCompare;

typedef struct {
    u32 r0;            /* also the value the N/Z flags reflect */
    u32 r1;
    FlagCompare carry; /* comparing these gives the final C and V flags */
} PanelVoidResult;

enum {
    PANEL_VOID_ANIM = 3,
    PANEL_VOID_SOUND = 0x94,
    PANEL_VOID_OBJECT_FLAG = 2,
    PANEL_VOID_DURATION = 2,
    PANEL_VOID_SOLID_MASK = 0x10010,
    PANEL_VOID_ACTION_ON_SOLID = 4,
    PANEL_VOID_ACTION_ON_VOID = 0x18
};

/* A pair of operands whose comparison reproduces the given C and V flags,
 * so that the sound effect's leftover flags can be passed through. */
static FlagCompare compare_yielding(bool c, bool v) {
    FlagCompare operands;

    if (v) {
        operands.lhs = c ? 0x80000000u : 0x7FFFFFFFu;
        operands.rhs = c ? 1u : 0xFFFFFFFFu;
    } else {
        operands.lhs = 0;
        operands.rhs = c ? 0u : 1u;
    }
    return operands;
}

/* Battle object phase: play the "fall into a hole" effect for a couple of frames,
 * then pick the next action based on the panel the object is on.
 * soundArg is passed through to PlaySoundEffect; r1 is returned unchanged while waiting. */
static PanelVoidResult check_panel_void_phase(u32 obj, u32 r1, u32 soundArg) {
    PanelVoidResult result;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST8(obj + oBattleObject_PhaseInitialized, 4);
        ST8(obj + oBattleObject_CurAnim, PANEL_VOID_ANIM);
        call_PlaySoundEffect_result_battle_objectPhaseCheckPanelVoid sound = call_PlaySoundEffect_battle_objectPhaseCheckPanelVoid(PANEL_VOID_SOUND, soundArg);
        ST8(obj + oObjectHeader_Flags,
            LD8(obj + oObjectHeader_Flags) | PANEL_VOID_OBJECT_FLAG);
        ST16(obj + oBattleObject_Timer, PANEL_VOID_DURATION);

        result.r0 = PANEL_VOID_DURATION;
        result.r1 = PANEL_VOID_OBJECT_FLAG;
        result.carry = compare_yielding(sound.c, sound.v);
        return result;
    }

    /* count the timer down */
    u32 oldTimer = LD16(obj + oBattleObject_Timer);
    u32 timer = oldTimer - 1;
    ST16(obj + oBattleObject_Timer, timer);
    if ((s32)timer > 0) {
        result.r0 = timer;
        result.r1 = r1;
        result.carry.lhs = oldTimer;
        result.carry.rhs = 1;
        return result;
    }

    /* timer expired: check the panel under the object */
    u32 panelX = LD8(obj + oBattleObject_PanelX);
    u32 panelY = LD8(obj + oBattleObject_PanelY);
    u32 panelBits = call_object_getPanelParameters_battle_objectPhaseCheckPanelVoid(panelX, panelY).r0 & PANEL_VOID_SOLID_MASK;

    if (panelBits == PANEL_VOID_SOLID_MASK)
        ST8(obj + oBattleObject_CurAction, PANEL_VOID_ACTION_ON_SOLID);
    else
        ST8(obj + oBattleObject_CurAction, PANEL_VOID_ACTION_ON_VOID);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    result.r0 = 0;
    result.r1 = PANEL_VOID_SOLID_MASK;
    result.carry.lhs = panelBits;
    result.carry.rhs = PANEL_VOID_SOLID_MASK;
    return result;
}

/* battle_objectPhaseCheckPanelVoid(r2 = sound argument, r5 = battle object) */
Next battle_objectPhaseCheckPanelVoid(void) {
    PanelVoidResult result = check_panel_void_phase(R5, R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.carry.lhs, result.carry.rhs);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWait10ThenAction8 ── */
enum {
    WAIT_FRAMES_battle_objectPhaseWait10ThenAction8 = 10,
    NEXT_ACTION_battle_objectPhaseWait10ThenAction8 = 8,
    PHASE_WAITING = 4
};

typedef struct {
    u32 r0;
    u32 r1;
    u32 cmpLeft;    /* CMP operands that yield the final C and V flags */
    u32 cmpRight;
} PhaseWaitResult_battle_objectPhaseWait10ThenAction8;

/* Operands of a CMP that leaves exactly the given carry and overflow flags. */
static void operands_for_carry_overflow_battle_objectPhaseWait10ThenAction8(bool carry, bool overflow, u32 *left, u32 *right) {
    if (overflow) {
        *left = carry ? 0x80000000u : 0x7FFFFFFFu;
        *right = carry ? 1u : 0xFFFFFFFFu;
    } else {
        *left = carry ? 1u : 0u;
        *right = carry ? 0u : 1u;
    }
}

/* Battle object phase: wait 10 frames, then switch to action 8.
 * r1, carry and overflow are the caller's values, kept where the original leaves them alone. */
static PhaseWaitResult_battle_objectPhaseWait10ThenAction8 phase_wait_10_then_action_8(u32 object, u32 r1, bool carry, bool overflow) {
    PhaseWaitResult_battle_objectPhaseWait10ThenAction8 result;
    u32 timer;

    result.r1 = r1;

    if (LD8(object + oBattleObject_PhaseInitialized) == 0) {
        /* first frame: reset the animation and start the countdown */
        ST8(object + oBattleObject_PhaseInitialized, PHASE_WAITING);
        ST8(object + oBattleObject_CurAnim, 0);
        ST16(object + oBattleObject_Timer, WAIT_FRAMES_battle_objectPhaseWait10ThenAction8);

        result.r0 = WAIT_FRAMES_battle_objectPhaseWait10ThenAction8;
        result.r1 = PHASE_WAITING;
        operands_for_carry_overflow_battle_objectPhaseWait10ThenAction8(carry, overflow, &result.cmpLeft, &result.cmpRight);
        return result;
    }

    timer = LD16(object + oBattleObject_Timer);
    ST16(object + oBattleObject_Timer, timer - 1);

    /* C and V come from the timer decrement */
    result.cmpLeft = timer;
    result.cmpRight = 1;
    result.r0 = timer - 1;

    if ((s32)timer <= 1) {
        /* wait is over: change action and restart its phase state */
        ST8(object + oBattleObject_CurAction, NEXT_ACTION_battle_objectPhaseWait10ThenAction8);
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
    }
    return result;
}

/* battle_objectPhaseWait10ThenAction8(r5 = battle object) -> r0, r1, nz, c, v */
Next battle_objectPhaseWait10ThenAction8(void) {
    PhaseWaitResult_battle_objectPhaseWait10ThenAction8 result = phase_wait_10_then_action_8(R5, R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmpLeft, result.cmpRight);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_phaseTimerDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_80BAF06_result;
/* register form: generated wrapper: sub_80BAF06 has no typed C interface yet */
static inline call_sub_80BAF06_result call_sub_80BAF06(u32 r7) {
    R7 = r7;
    GUEST_CALL(sub_80BAF06);
    return (call_sub_80BAF06_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_battle_phaseTimerDispatch;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_phaseTimerDispatch call_PlaySoundEffect_battle_phaseTimerDispatch(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_phaseTimerDispatch){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the phase handler: r0, plus the condition flags encoded as data.
 * N/Z are those of `flagValue`; C/V are those of the addition addA + addB. */
typedef struct {
    u32 r0;
    u32 flagValue;
    u32 addA, addB;
} PhaseTimerResult_battle_phaseTimerDispatch;

static PhaseTimerResult_battle_phaseTimerDispatch phase_result(u32 value, u32 flagValue, bool carry, bool overflow) {
    PhaseTimerResult_battle_phaseTimerDispatch result;

    result.r0 = value;
    result.flagValue = flagValue;
    if (carry) {
        result.addA = overflow ? 0x80000000u : 0xFFFFFFFFu;
        result.addB = overflow ? 0x80000000u : 1;
    } else {
        result.addA = overflow ? 0x7FFFFFFFu : 0;
        result.addB = overflow ? 1 : 0;
    }
    return result;
}

/* Timed action phase: show animation 5 for 0x23 frames, switch to animation 7
 * when 0x10 frames remain, then move on to action 0x10. ExtraVars selects the
 * variant; variant 3 also runs sub_80BAF06 and plays a sound when the phase starts. */
static PhaseTimerResult_battle_phaseTimerDispatch run_phase_timer(u32 obj, u32 spawnArg) {
    u32 timer, variant, nextPhase;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST8(obj + oBattleObject_PhaseInitialized, 4);
        ST8(obj + oBattleObject_CurAnim, 5);
        ST16(obj + oBattleObject_Timer, 0x23);

        variant = LD32(obj + oBattleObject_ExtraVars);
        if (variant == 3) {
            u32 soundId = 0x1C + 0xFF;
            call_sub_80BAF06_result setup = call_sub_80BAF06(spawnArg);
            call_PlaySoundEffect_result_battle_phaseTimerDispatch sound = call_PlaySoundEffect_battle_phaseTimerDispatch(soundId, setup.r2);
            /* the flags are the ones the sound routine left behind */
            u32 soundFlagValue = sound.n ? 0x80000000u : (sound.z ? 0 : 1);
            return phase_result(soundId, soundFlagValue, sound.c, sound.v);
        }
        /* flags of comparing the variant with 3 */
        return phase_result(variant, variant - 3, variant >= 3,
                            (s32)variant < (s32)0x80000003u);
    }

    timer = (u32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);

    if (timer == 0x10) {
        ST8(obj + oBattleObject_CurAnim, 7);
        return phase_result(7, 7, true, false);
    }
    if ((s32)timer > 0)
        return phase_result(timer, timer, true, false);

    /* time is up: next action, starting at the phase chosen by the variant */
    ST8(obj + oBattleObject_CurAction, 0x10);
    variant = LD32(obj + oBattleObject_ExtraVars);
    nextPhase = variant << 2;
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, nextPhase);
    return phase_result(nextPhase, nextPhase, (variant >> 30) & 1, false);
}

/* battle_phaseTimerDispatch(r5 = battle object, r7) -> r0, flags */
Next battle_phaseTimerDispatch(void) {
    PhaseTimerResult_battle_phaseTimerDispatch result = run_phase_timer(R5, R7);
    R0 = result.r0;
    SET_FLAGS_ADD(result.addA, result.addB);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── battle_breakFrontPanelsWaitPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_breakFrontPanels_result;
/* register form: generated wrapper: battle_breakFrontPanels has no typed C interface yet */
static inline call_battle_breakFrontPanels_result call_battle_breakFrontPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_breakFrontPanels);
    return (call_battle_breakFrontPanels_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_breakFrontPanelsWaitPhase;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_breakFrontPanelsWaitPhase call_PlaySoundEffect_battle_breakFrontPanelsWaitPhase(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_breakFrontPanelsWaitPhase){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r0;                 /* value left in r0; N/Z follow it */
    u32 cmpLeft, cmpRight;  /* a CMP of these gives the final C and V flags */
} BreakPanelsWaitResult;

/* CMP operands that reproduce a given pair of carry and overflow flags. */
static void flags_as_compare(bool c, bool v, BreakPanelsWaitResult *result) {
    if (v) {
        result->cmpLeft = c ? 0x80000000u : 0x7FFFFFFFu;
        result->cmpRight = c ? 1u : 0xFFFFFFFFu;
    } else {
        result->cmpLeft = 0;
        result->cmpRight = c ? 0u : 1u;
    }
}

/* On the first frame, break the front panels, play the sound and start a 30-frame wait.
 * After that, count the timer down and move on to action 0x14 when it runs out. */
static BreakPanelsWaitResult break_front_panels_wait(u32 obj) {
    BreakPanelsWaitResult result;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST8(obj + oBattleObject_PhaseInitialized, 4);

        call_battle_breakFrontPanels_result panels = call_battle_breakFrontPanels(obj);
        call_PlaySoundEffect_result_battle_breakFrontPanelsWaitPhase sound = call_PlaySoundEffect_battle_breakFrontPanelsWaitPhase(0x99, panels.r2);

        ST16(obj + oBattleObject_Timer, 0x1E);
        result.r0 = 0x1E;
        flags_as_compare(sound.c, sound.v, &result);  /* C/V are left over from the sound call */
        return result;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(obj + oBattleObject_Timer, remaining);

    /* C/V come from the timer decrement */
    result.cmpLeft = timer;
    result.cmpRight = 1;
    result.r0 = remaining;

    if ((s32)timer <= 1) {
        /* Wait is over: next action, with its phase state reset */
        ST8(obj + oBattleObject_CurAction, 0x14);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
    }
    return result;
}

Next battle_breakFrontPanelsWaitPhase(void) {
    BreakPanelsWaitResult result = break_front_panels_wait(R5);
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmpLeft, result.cmpRight);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objectThreeStepDelayUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_objectSpawnStepEffect_result;
/* register form: generated wrapper: battle_objectSpawnStepEffect has no typed C interface yet */
static inline call_battle_objectSpawnStepEffect_result call_battle_objectSpawnStepEffect(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_objectSpawnStepEffect);
    return (call_battle_objectSpawnStepEffect_result){ R1, R2, R3, R4, R5, R6, R7 };
}

#define STEP_COUNT        3     /* step effects spawned before the action ends */
#define FIRST_STEP_DELAY  4     /* frames before the first step effect */
#define NEXT_STEP_DELAY   0x10  /* frames between step effects */
#define NEXT_ACTION_battle_objectThreeStepDelayUpdate       0x14  /* CurAction once all step effects have spawned */

typedef struct {
    u32 r0;               /* value left in r0; N and Z follow it */
    u32 cmpLhs, cmpRhs;   /* a comparison that yields the final C and V */
} StepDelayResult;

/* Spawn three step effects for the object, each after a delay, then switch
 * the object to its next action. carryIn/overflowIn are the entry C and V,
 * which survive the setup frame. */
static StepDelayResult update_three_step_delay(u32 r3, u32 obj, bool carryIn, bool overflowIn) {
    StepDelayResult result;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        /* The initialized marker doubles as a non-zero value; the timer starts at 0,
         * so the first effect spawns on the next update. */
        ST8(obj + oBattleObject_PhaseInitialized, FIRST_STEP_DELAY);
        ST8(obj + oBattleObject_Param3, 0);   /* steps spawned so far */
        ST16(obj + oBattleObject_Timer, 0);
        result.r0 = 0;
        /* operands whose subtraction gives back the entry C and V */
        result.cmpLhs = overflowIn ? (carryIn ? 0x80000000u : 0x7FFFFFFFu) : 0;
        result.cmpRhs = overflowIn ? (carryIn ? 1 : 0xFFFFFFFFu) : (carryIn ? 0 : 1);
        return result;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 timeLeft = timer - 1;
    ST16(obj + oBattleObject_Timer, timeLeft);
    if ((s32)timeLeft > 0) {
        result.r0 = timeLeft;
        result.cmpLhs = timer;
        result.cmpRhs = 1;
        return result;
    }

    call_battle_objectSpawnStepEffect(LD8(obj + oBattleObject_Param3), r3, obj);

    u32 stepsSpawned = LD8(obj + oBattleObject_Param3) + 1;
    ST8(obj + oBattleObject_Param3, stepsSpawned);
    result.cmpLhs = stepsSpawned;
    result.cmpRhs = STEP_COUNT;

    if ((s32)stepsSpawned < STEP_COUNT) {
        ST16(obj + oBattleObject_Timer, NEXT_STEP_DELAY);
        result.r0 = NEXT_STEP_DELAY;
    } else {
        ST8(obj + oBattleObject_CurAction, NEXT_ACTION_battle_objectThreeStepDelayUpdate);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
    }
    return result;
}

/* battle_objectThreeStepDelayUpdate(r3, r5 = battle object) -> r0, flags */
Next battle_objectThreeStepDelayUpdate(void) {
    StepDelayResult result = update_three_step_delay(R3, R5, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objStateBriefAnimThenDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_runObjectTeardownByNameID_result_battle_objStateBriefAnimThenDestroy;
/* register form: generated wrapper: battle_runObjectTeardownByNameID has no typed C interface yet */
static inline call_battle_runObjectTeardownByNameID_result_battle_objStateBriefAnimThenDestroy call_battle_runObjectTeardownByNameID_battle_objStateBriefAnimThenDestroy(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_runObjectTeardownByNameID);
    return (call_battle_runObjectTeardownByNameID_result_battle_objStateBriefAnimThenDestroy){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: C and V are outputs of this routine, and when the timer is still running
 * they come from the countdown subtraction. The other paths must not overwrite them here
 * (first frame leaves them alone; teardown takes them from the teardown call). */
static void set_countdown_flags_battle_objStateBriefAnimThenDestroy(u32 old_timer) {
    SET_FLAGS_CMP(old_timer, 1);
}

/* Object state: play animation 4 for two frames, then tear the object down and switch it
 * to the destroy state.
 * Returns the value left in r0; *r1 changes only on the first frame and on teardown. */
static u32 brief_anim_then_destroy(u32 obj, u32 *r1) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        /* first frame: start the animation and its timer */
        ST8(obj + oBattleObject_PhaseInitialized, 4);
        ST8(obj + oBattleObject_CurAnim, 4);
        ST16(obj + oBattleObject_Timer, 2);
        *r1 = 4;
        return 2;
    }

    u32 old_timer = LD16(obj + oBattleObject_Timer);
    u32 timer = old_timer - 1;
    ST16(obj + oBattleObject_Timer, timer);
    if ((s32)old_timer > 1) {
        set_countdown_flags_battle_objStateBriefAnimThenDestroy(old_timer);
        return timer;                          /* still animating */
    }

    /* time is up: run the name-specific teardown, disable collision, destroy */
    u32 self = call_battle_runObjectTeardownByNameID_battle_objStateBriefAnimThenDestroy(2, 0x10, obj).r5;
    u32 collision = LD32(self + oBattleObject_CollisionDataPtr);
    ST8(collision + oCollisionData_Enabled, 0);
    ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    *r1 = collision;
    return CUR_STATE_DESTROY;
}

/* battle_objStateBriefAnimThenDestroy(r5 = battle object) */
Next battle_objStateBriefAnimThenDestroy(void) {
    u32 second = R1;
    R0 = brief_anim_then_destroy(R5, &second);
    R1 = second;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_collectPanelsByAllianceMask ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r6; bool c, v; } call_object_getPanelsExceptCurrentFiltered_result;
/* register form: generated wrapper: object_getPanelsExceptCurrentFiltered has no typed C interface yet */
static inline call_object_getPanelsExceptCurrentFiltered_result call_object_getPanelsExceptCurrentFiltered(u32 r2, u32 r3, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_getPanelsExceptCurrentFiltered);
    return (call_object_getPanelsExceptCurrentFiltered_result){ R0, R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset in the battle object of the buffer that receives the collected panels. */
#define PANEL_LIST_OFFSET_battle_collectPanelsByAllianceMask 0x64

/* Collect the panels matching the object's alliance mask, excluding the panel it
 * is currently on, into the object's panel list.  The results (panel count and
 * the other registers and flags) are those left by the panel search. */
static void collect_panels_by_alliance(u32 object) {
    u32 alliance = LD8(object + oBattleObject_Alliance);
    u32 required_flags = LD32(A_off_80BAE58 + alliance * 4);
    u32 forbidden_flags = 0;
    u32 panel_list = object + PANEL_LIST_OFFSET_battle_collectPanelsByAllianceMask;

    call_object_getPanelsExceptCurrentFiltered(required_flags, forbidden_flags,
                                               object, panel_list);
}

/* battle_collectPanelsByAllianceMask(r5 = battle object) -> r0-r4, r6, c, v from the search */
Next battle_collectPanelsByAllianceMask(void) {
    u32 saved_r7 = R7;   /* r7 carries the list pointer into the search; the caller keeps its own */
    collect_panels_by_alliance(R5);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_applyCollectedPanelEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5, r7; } call_battle_spawnObject8dAtPanelWithDamage_result;
/* register form: generated wrapper: battle_spawnObject8dAtPanelWithDamage has no typed C interface yet */
static inline call_battle_spawnObject8dAtPanelWithDamage_result call_battle_spawnObject8dAtPanelWithDamage(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnObject8dAtPanelWithDamage);
    return (call_battle_spawnObject8dAtPanelWithDamage_result){ R2, R3, R5, R7 };
}

/* Offset in the battle object of the list of collected panels, one byte each:
 * low 3 bits = panel X, high nibble = panel Y. */
#define COLLECTED_PANELS_OFFSET 0x64

/* Spawn an object8d, carrying this object's damage, on the panel stored at
 * position `index` of its collected-panel list. */
static void apply_collected_panel_entry(u32 index, u32 r3_param, u32 object) {
    u32 panel = LD8(object + index + COLLECTED_PANELS_OFFSET);
    u32 panel_x = panel & 7;
    u32 panel_y = panel >> 4;
    u32 damage = LD32(object + oBattleObject_DamageAndStaminaDamageCounterDisabler);

    call_battle_spawnObject8dAtPanelWithDamage(panel_x, panel_y, 1, r3_param, 1, object, damage);
}

/* battle_applyCollectedPanelEntry(r0 = list index, r3 = passed through to the spawn, r5 = object) */
Next battle_applyCollectedPanelEntry(void) {
    /* r4 and r6 double as arguments of the spawn call, but the caller's values must survive */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    apply_collected_panel_entry(R0, R3, R5);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_breakFrontPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_breakFrontPanels;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_breakFrontPanels call_object_getFrontDirection_battle_breakFrontPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_breakFrontPanels){ R0 };
}

typedef struct { u32 r5, r7; } call_battle_spawnPanelBreakEffect_result;
/* register form: generated wrapper: battle_spawnPanelBreakEffect has no typed C interface yet */
static inline call_battle_spawnPanelBreakEffect_result call_battle_spawnPanelBreakEffect(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnPanelBreakEffect);
    return (call_battle_spawnPanelBreakEffect_result){ R5, R7 };
}

typedef struct { u32 r0, r2, r3; } call_object_isPanelSolid_result;
/* register form: generated wrapper: object_isPanelSolid has no typed C interface yet */
static inline call_object_isPanelSolid_result call_object_isPanelSolid(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isPanelSolid);
    return (call_object_isPanelSolid_result){ R0, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_setPanelType_result;
/* register form: generated wrapper: object_setPanelType has no typed C interface yet */
static inline call_object_setPanelType_result call_object_setPanelType(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(object_setPanelType);
    return (call_object_setPanelType_result){ R1, R2, R3, R4, R5, R6, R7 };
}

enum {
    PANEL_BREAK_EFFECT_KIND = 2,
    PANEL_BREAK_EFFECT_PARAMS = 0x11E00,  /* r4 argument of the break effect */
    PANEL_BREAK_EFFECT_R3 = 0x10000,
    BROKEN_PANEL_TYPE = 7
};

/* Break the column of three panels directly in front of the battle object
 * (rows PanelY-1 to PanelY+1). The break effect is spawned for every row, but
 * only solid panels change type.
 * Returns the value the original leaves in r1 after the last row. */
static u32 break_front_panels(u32 obj) {
    u32 r1_out = 0;

    for (s32 row_offset = -1; row_offset <= 1; row_offset++) {
        u32 x = call_object_getFrontDirection_battle_breakFrontPanels(obj).r0 + LD8(obj + oBattleObject_PanelX);
        u32 y = LD8(obj + oBattleObject_PanelY) + row_offset;

        call_battle_spawnPanelBreakEffect(
            x, y, PANEL_BREAK_EFFECT_KIND, PANEL_BREAK_EFFECT_R3, PANEL_BREAK_EFFECT_PARAMS, obj,
            LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler));

        r1_out = y;
        if (call_object_isPanelSolid(x, y).r0 != 0)
            r1_out = call_object_setPanelType(x, y, BROKEN_PANEL_TYPE, row_offset).r1;
    }

    return r1_out;
}

/* battle_breakFrontPanels(r5 = battle object) -> r1; r2/r3 are left by the last callee.
 * The calls load arguments into r4/r6/r7, so those are put back afterwards. */
Next battle_breakFrontPanels(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = break_front_panels(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectSpawnStepEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_objectSpawnStepEffect;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_objectSpawnStepEffect call_object_getFrontDirection_battle_objectSpawnStepEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_objectSpawnStepEffect){ R0 };
}

typedef struct { u32 r1, r2, r3, r5; } call_sub_80DC4B8_result;
/* register form: generated wrapper: sub_80DC4B8 has no typed C interface yet */
static inline call_sub_80DC4B8_result call_sub_80DC4B8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80DC4B8);
    return (call_sub_80DC4B8_result){ R1, R2, R3, R5 };
}

/* Spawn the effect an object leaves when it steps, via sub_80DC4B8.
 * effect: the caller's r0 (passed on as effect + 1).
 * r3Arg: passed through to sub_80DC4B8 unchanged. */
static void spawn_step_effect(u32 effect, u32 r3Arg, u32 object) {
    u32 frontDirection = call_object_getFrontDirection_battle_objectSpawnStepEffect(object).r0;

    /* front direction scaled to 3 columns, offset from the object's column */
    u32 position = frontDirection * 3 + LD8(object + oBattleObject_PanelX);
    u32 damageWord = LD32(object + oBattleObject_DamageAndStaminaDamageCounterDisabler);

    call_sub_80DC4B8(position, effect + 1, 3, r3Arg, effect, object, damageWord);
}

/* battle_objectSpawnStepEffect(r0 = effect, r3, r5 = battle object)
 * r1, r2, r3 and r5 are left as sub_80DC4B8 returns them. */
Next battle_objectSpawnStepEffect(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    spawn_step_effect(R0, R3, R5);
    R4 = savedR4;   /* the original preserves r4 and r6 across the call */
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectFromRelatedObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool v; } call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initObjectFromRelatedObject call_unpackVerActorTyAndAIIdx_800F29C_battle_initObjectFromRelatedObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initObjectFromRelatedObject){ R0, R1, R2, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_initObjectFromRelatedObject call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initObjectFromRelatedObject(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_initObjectFromRelatedObject){ R0, R6 };
}

typedef struct { u32 r1, r2; } call_chip_class_lookup_800FC9E_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result_battle_initObjectFromRelatedObject call_chip_class_lookup_800FC9E_battle_initObjectFromRelatedObject(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result_battle_initObjectFromRelatedObject){ R1, R2 };
}

typedef struct { u32 r0, r1, r4; } call_enemy_getArmPosition_800F26C_result;
/* register form: generated wrapper: enemy_getArmPosition_800F26C has no typed C interface yet */
static inline call_enemy_getArmPosition_800F26C_result call_enemy_getArmPosition_800F26C(u32 r0) {
    R0 = r0;
    GUEST_CALL(enemy_getArmPosition_800F26C);
    return (call_enemy_getArmPosition_800F26C_result){ R0, R1, R4 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initObjectFromRelatedObject call_sprite_load_battle_initObjectFromRelatedObject(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initObjectFromRelatedObject){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initObjectFromRelatedObject call_sprite_loadAnimationData_battle_initObjectFromRelatedObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initObjectFromRelatedObject){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow_battle_initObjectFromRelatedObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

typedef struct { u32 r1, r2, r3, r5, r6; } call_object_setPanelsFromCoordinates_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battle_initObjectFromRelatedObject call_object_setPanelsFromCoordinates_battle_initObjectFromRelatedObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battle_initObjectFromRelatedObject){ R1, R2, R3, R5, R6 };
}

typedef struct { u32 r0, r1, r2, r4, r6, r7; } call_battle_pickPaletteIndexForNavi_801002C_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: battle_pickPaletteIndexForNavi_801002C has no typed C interface yet */
static inline call_battle_pickPaletteIndexForNavi_801002C_result_battle_initObjectFromRelatedObject call_battle_pickPaletteIndexForNavi_801002C_battle_initObjectFromRelatedObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickPaletteIndexForNavi_801002C);
    return (call_battle_pickPaletteIndexForNavi_801002C_result_battle_initObjectFromRelatedObject){ R0, R1, R2, R4, R6, R7 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battle_initObjectFromRelatedObject call_sprite_setPalette_battle_initObjectFromRelatedObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battle_initObjectFromRelatedObject){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_initObjectFromRelatedObject call_object_getFlip_battle_initObjectFromRelatedObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_initObjectFromRelatedObject){ R0 };
}

typedef struct { u32 r2, r3; } call_sprite_setFlip_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_initObjectFromRelatedObject call_sprite_setFlip_battle_initObjectFromRelatedObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_initObjectFromRelatedObject){ R2, R3 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8010DF6_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: sub_8010DF6 has no typed C interface yet */
static inline call_sub_8010DF6_result_battle_initObjectFromRelatedObject call_sub_8010DF6_battle_initObjectFromRelatedObject(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_8010DF6);
    return (call_sub_8010DF6_result_battle_initObjectFromRelatedObject){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_objectCleanup_result_battle_initObjectFromRelatedObject;
/* register form: generated wrapper: battle_objectCleanup has no typed C interface yet */
static inline call_battle_objectCleanup_result_battle_initObjectFromRelatedObject call_battle_objectCleanup_battle_initObjectFromRelatedObject(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_objectCleanup);
    return (call_battle_objectCleanup_result_battle_initObjectFromRelatedObject){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectPhaseUpdate_result;
/* register form: generated wrapper: battle_objectPhaseUpdate has no typed C interface yet */
static inline call_battle_objectPhaseUpdate_result call_battle_objectPhaseUpdate(u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectPhaseUpdate);
    return (call_battle_objectPhaseUpdate_result){ R0, R1, R2, R3, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OBJECT_WORLD_COORDS 0x34   /* X, Y, Z: three consecutive words */

enum {
    INIT_ACTOR_KIND_NAVI = 2,
    INIT_NAVI_STAT_29    = 0x29,
    INIT_NAVI_STAT_2C    = 0x2C,
    INIT_SPRITE_LOAD_ARG = 0x80,
    INIT_HEADER_FLAG_02  = 0x02,
};

/* Set up a battle object as a visual copy of its related object: load the same
 * sprite, take over its position, palette and facing, then run the first update. */
static void init_object_from_related_object(u32 object) {
    u32 source = LD32(object + oBattleObject_RelatedObject1Ptr);
    u32 sprite_category, sprite_index;

    /* register form: the callees below receive the related object in r4 without
     * it being a wrapper argument, and the final update depends on that value. */
    R4 = source;

    /* Pick the sprite: navis depend on their stats, other actors on their name ID. */
    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initObjectFromRelatedObject actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_initObjectFromRelatedObject(LD16(source + oBattleObject_NameID));
    if (actor.r0 == INIT_ACTOR_KIND_NAVI) {
        u32 navi = LD32(object + oBattleObject_RelatedObject1Ptr);
        u32 stat_2c =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initObjectFromRelatedObject(INIT_NAVI_STAT_2C, navi).r0;
        u32 stat_29 =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initObjectFromRelatedObject(INIT_NAVI_STAT_29, navi).r0;
        call_chip_class_lookup_800FC9E_result_battle_initObjectFromRelatedObject sprite =
            call_chip_class_lookup_800FC9E_battle_initObjectFromRelatedObject(stat_29, stat_2c);
        sprite_category = sprite.r1;
        sprite_index = sprite.r2;
    } else {
        call_enemy_getArmPosition_800F26C_result sprite =
            call_enemy_getArmPosition_800F26C(LD16(source + oBattleObject_NameID));
        sprite_category = sprite.r0;
        sprite_index = sprite.r1;
    }

    u32 self = call_sprite_load_battle_initObjectFromRelatedObject(INIT_SPRITE_LOAD_ARG, sprite_category, sprite_index, object).r5;
    self = call_sprite_loadAnimationData_battle_initObjectFromRelatedObject(self).r5;
    call_sprite_hasShadow_battle_initObjectFromRelatedObject(self);

    /* Reset the animation state so that animation 0 starts afresh. */
    ST8(self + oBattleObject_CurAnim, 0);
    ST8(self + oBattleObject_CurAnimCopy, 0xFF);
    ST8(self + oObjectHeader_Flags, LD8(self + oObjectHeader_Flags) | INIT_HEADER_FLAG_02);

    /* Copy the related object's coordinates and derive the panel from them. */
    u32 from = LD32(self + oBattleObject_RelatedObject1Ptr) + OBJECT_WORLD_COORDS;
    u32 to = self + OBJECT_WORLD_COORDS;
    u32 x = LD32(from);
    u32 y = LD32(from + 4);
    u32 z = LD32(from + 8);
    ST32(to, x);
    ST32(to + 4, y);
    ST32(to + 8, z);
    self = call_object_setPanelsFromCoordinates_battle_initObjectFromRelatedObject(self).r5;

    /* Use the related object's palette and match the facing. */
    call_battle_pickPaletteIndexForNavi_801002C_result_battle_initObjectFromRelatedObject palette =
        call_battle_pickPaletteIndexForNavi_801002C_battle_initObjectFromRelatedObject(LD32(self + oBattleObject_RelatedObject1Ptr));
    call_sprite_setPalette_battle_initObjectFromRelatedObject(palette.r0, self);
    call_sprite_setFlip_battle_initObjectFromRelatedObject(call_object_getFlip_battle_initObjectFromRelatedObject(self).r0, self);

    /* Run the actor-specific setup. palette.r4 is the object still held in r4. */
    actor = call_unpackVerActorTyAndAIIdx_800F29C_battle_initObjectFromRelatedObject(LD16(palette.r4 + oBattleObject_NameID));
    call_sub_8010DF6_result_battle_initObjectFromRelatedObject setup = call_sub_8010DF6_battle_initObjectFromRelatedObject(actor.r0, actor.r1, 1, self);

    call_battle_objectCleanup_result_battle_initObjectFromRelatedObject cleanup =
        call_battle_objectCleanup_battle_initObjectFromRelatedObject(LD32(setup.r5 + oBattleObject_RelatedObject1Ptr), 0xF);

    ST32(cleanup.r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    /* The update's registers and flags are this function's results. */
    call_battle_objectPhaseUpdate(cleanup.r3, cleanup.r4, cleanup.r5, cleanup.r6, cleanup.r7,
                                  cleanup.r8, cleanup.r9, cleanup.r11, cleanup.r12);
}

/* battle_initObjectFromRelatedObject(r5 = object); r4 and r7 are preserved */
Next battle_initObjectFromRelatedObject(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    init_object_from_related_object(R5);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6; bool c, v; } call_battle_findPlayerByAlliance_800EB6C_result;
/* register form: generated wrapper: battle_findPlayerByAlliance_800EB6C has no typed C interface yet */
static inline call_battle_findPlayerByAlliance_800EB6C_result call_battle_findPlayerByAlliance_800EB6C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayerByAlliance_800EB6C);
    return (call_battle_findPlayerByAlliance_800EB6C_result){ R0, R2, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object header flag held while the object's side still has a player. */
enum { PHASE_UPDATE_OBJECT_FLAG = 0x02 };

/* Jump into a phase handler through its code address.
 * The handler receives r0 = phase offset and r1 = its own address. */
static u32 call_phase_handler_battle_objectPhaseUpdate(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Per-frame phase update of a battle object: flag it (unless its alliance has
 * no player), then run the handler for its current phase. */
static void update_object_phase_battle_objectPhaseUpdate(u32 object) {
    u32 flags = LD8(object + oObjectHeader_Flags);
    ST8(object + oObjectHeader_Flags, flags | PHASE_UPDATE_OBJECT_FLAG);

    u32 alliance = LD8(object + oBattleObject_Alliance);
    if (call_battle_findPlayerByAlliance_800EB6C(alliance).r0 == 0) {
        /* no player on this side: take the flag back off */
        flags = LD8(object + oObjectHeader_Flags);
        ST8(object + oObjectHeader_Flags, flags & ~(u32)PHASE_UPDATE_OBJECT_FLAG);
    }

    /* CurPhase is a byte offset into the table of handler pointers */
    u32 phase = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80BB038 + phase);
    call_phase_handler_battle_objectPhaseUpdate(phase, handler);
}

/* battle_objectPhaseUpdate(r5 = battle object); r4 is preserved, all other
 * results are whatever the phase handler leaves behind. */
Next battle_objectPhaseUpdate(void) {
    u32 savedR4 = R4;
    update_object_phase_battle_objectPhaseUpdate(R5);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_mirrorTimerStateUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_ho_80BB170_result;
/* register form: generated wrapper: ho_80BB170 has no typed C interface yet */
static inline call_ho_80BB170_result call_ho_80BB170(u32 r2, u32 r3, u32 r4, u32 r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ho_80BB170);
    return (call_ho_80BB170_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_mirrorTimerStateUpdate;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_mirrorTimerStateUpdate call_PlaySoundEffect_battle_mirrorTimerStateUpdate(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_mirrorTimerStateUpdate){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define MIRROR_FLASH_PERIOD   6            /* frames between mirror flashes */
#define MIRROR_SOUND_FLASH    (0xF + 0xFF) /* played on each flash */
#define MIRROR_SOUND_END      0xBD         /* played when the mirror ends */
#define MIRROR_PHASE_END      8
#define MIRROR_HELD_MASK      1

typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;        /* value that decides N and Z */
    u32 cmpLhs, cmpRhs; /* compare operands that reproduce C and V */
} MirrorTimerResult;

/* Choose compare operands that leave the given carry and overflow flags. */
static void set_carry_overflow_operands(MirrorTimerResult *out, bool carry, bool overflow) {
    if (overflow) {
        out->cmpLhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        out->cmpRhs = carry ? 1u : 0xFFFFFFFFu;
    } else {
        out->cmpLhs = 0;
        out->cmpRhs = carry ? 0u : 1u;
    }
}

/* Tick the mirror's lifetime and flash timers. The mirror ends when its
 * lifetime runs out, or when its owner's "mirror held" bit is set. */
static void update_mirror_timers(MirrorTimerResult *out, u32 r2, u32 r3, u32 r4, u32 object,
                                 u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 lifetime = LD16(object + oBattleObject_Timer2) - 1;
    ST16(object + oBattleObject_Timer2, lifetime);

    if (lifetime != 0) {
        u32 flashTimer = LD16(object + oBattleObject_Timer);
        set_carry_overflow_operands(out, flashTimer >= 1, false);
        ST16(object + oBattleObject_Timer, flashTimer - 1);

        if (flashTimer == 1) {
            ST16(object + oBattleObject_Timer, MIRROR_FLASH_PERIOD);
            call_ho_80BB170_result flash =
                call_ho_80BB170(r2, r3, r4, object, r7, r8, r9, r11, r12);
            call_PlaySoundEffect_result_battle_mirrorTimerStateUpdate sound =
                call_PlaySoundEffect_battle_mirrorTimerStateUpdate(MIRROR_SOUND_FLASH, flash.r2);
            r2 = sound.r2;
            set_carry_overflow_operands(out, sound.c, sound.v);
        }

        u32 owner = LD32(object + oBattleObject_RelatedObject1Ptr);
        u32 aiData = LD32(owner + oBattleObject_AIDataPtr);
        u32 mirrorHeld = LD16(aiData + oAIData_TimeStopMirrorHeld);

        out->r1 = MIRROR_HELD_MASK;
        if ((mirrorHeld & MIRROR_HELD_MASK) == 0) {
            out->r0 = mirrorHeld;
            out->nzValue = 0;
            return;
        }
    }

    /* End the mirror */
    call_PlaySoundEffect_result_battle_mirrorTimerStateUpdate sound = call_PlaySoundEffect_battle_mirrorTimerStateUpdate(MIRROR_SOUND_END, r2);
    if (lifetime == 0)
        out->r1 = sound.r1;
    set_carry_overflow_operands(out, sound.c, sound.v);
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, MIRROR_PHASE_END);
    out->r0 = MIRROR_PHASE_END;
    out->nzValue = MIRROR_PHASE_END;
}

/* battle_mirrorTimerStateUpdate(r5 = battle object) */
Next battle_mirrorTimerStateUpdate(void) {
    MirrorTimerResult result;
    update_mirror_timers(&result, R2, R3, R4, R5, R7, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownPhaseAdvance ── */
/* Outcome of one countdown step, with the values the adapter needs for r0, r1 and flags. */
struct CountdownResult_battle_objectCountdownPhaseAdvance {
    u32 r0;       /* 8 if the phase advanced, else the trigger value */
    u32 counter;  /* countdown after this step */
    u32 trigger;  /* countdown value at which the phase advances */
    u32 nzValue;  /* value that determines N and Z on return */
};

/* Tick the object's countdown down by `step`. When it hits the trigger value,
 * store 8 into the object's PhaseInitialized byte to advance its phase. */
static struct CountdownResult_battle_objectCountdownPhaseAdvance countdown_phase_advance(u32 object, u32 step) {
    struct CountdownResult_battle_objectCountdownPhaseAdvance result;
    u32 counter = LD32(object + (oBattleObject_ExtraVars + 0x14)) - step;
    ST32(object + (oBattleObject_ExtraVars + 0x14), counter);

    u32 trigger = LD32(object + (oBattleObject_ExtraVars + 0x10));
    result.counter = counter;
    result.trigger = trigger;
    result.r0 = trigger;
    result.nzValue = trigger - counter;

    if (trigger == counter) {
        ST8(object + oBattleObject_PhaseInitialized, 8);
        result.r0 = 8;
        result.nzValue = 8;
    }
    return result;
}

/* battle_objectCountdownPhaseAdvance(r5 = battle object, r6 = step) -> r0, r1, nz, c, v */
Next battle_objectCountdownPhaseAdvance(void) {
    struct CountdownResult_battle_objectCountdownPhaseAdvance result = countdown_phase_advance(R5, R6);
    R0 = result.r0;
    R1 = result.counter;
    SET_FLAGS_CMP(result.trigger, result.counter);  /* C and V come from the compare */
    SET_FLAGS_NZ(result.nzValue);                   /* N and Z: the later mov wins if taken */
    RETURN_TO_CALLER();
}

/* ── battle_objectAdvanceTimer ── */
typedef struct {
    u32 duration;   /* frame count at which the phase ends */
    u32 elapsed;    /* timer value after advancing */
    u32 r0;         /* 0 if the phase ended, else the duration */
} PhaseTimerResult_battle_objectAdvanceTimer;

/* Advance a battle object's phase timer by `step`. When it exactly reaches the
 * duration, clear PhaseInitialized so that the next phase gets set up. */
static PhaseTimerResult_battle_objectAdvanceTimer advance_phase_timer(u32 object, u32 step) {
    u32 timerAddr = object + oBattleObject_ExtraVars + 0x14;
    PhaseTimerResult_battle_objectAdvanceTimer result;

    result.elapsed = LD32(timerAddr) + step;
    ST32(timerAddr, result.elapsed);

    result.duration = LD32(object + oBattleObject_ExtraVars + 0xC);
    result.r0 = result.duration;

    if (result.duration == result.elapsed) {
        result.r0 = 0;
        ST8(object + oBattleObject_PhaseInitialized, 0);
    }
    return result;
}

/* battle_objectAdvanceTimer(r5 = battle object, r6 = timer step) -> r0, r1, flags */
Next battle_objectAdvanceTimer(void) {
    PhaseTimerResult_battle_objectAdvanceTimer timer = advance_phase_timer(R5, R6);
    R0 = timer.r0;
    R1 = timer.elapsed;
    /* When equal, the original's later `mov r0, #0` leaves the same flags as the compare. */
    SET_FLAGS_CMP(timer.duration, timer.elapsed);
    RETURN_TO_CALLER();
}

/* ── battle_highlightTwoVerticalPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_highlightPanelIfSomeCondition_8109660_result;
/* register form: generated wrapper: highlightPanelIfSomeCondition_8109660 has no typed C interface yet */
static inline call_highlightPanelIfSomeCondition_8109660_result call_highlightPanelIfSomeCondition_8109660(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(highlightPanelIfSomeCondition_8109660);
    return (call_highlightPanelIfSomeCondition_8109660_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Highlight the panel at the object's stored position and the one below it
 * (Y + 1). The highlight blinks: it is skipped while bit 2 of Timer2 is set.
 * Returns the value left in r1: 4 (the blink mask) when skipped, otherwise
 * whatever the second highlight call leaves there. */
static u32 highlight_two_vertical_panels(u32 object) {
    const u32 blinkMask = 4;
    const u32 highlightType = 2;
    u32 panelX, panelY, alliance;

    if (LD16(object + oBattleObject_Timer2) & blinkMask)
        return blinkMask;

    panelX = LD32(object + (oBattleObject_ExtraVars + 0x14));
    panelY = LD32(object + (oBattleObject_ExtraVars + 0x18));
    alliance = LD8(object + oBattleObject_Alliance);
    call_highlightPanelIfSomeCondition_8109660(panelX, panelY, highlightType, alliance);

    /* read the position again for the lower panel */
    panelX = LD32(object + (oBattleObject_ExtraVars + 0x14));
    panelY = LD32(object + (oBattleObject_ExtraVars + 0x18)) + 1;
    alliance = LD8(object + oBattleObject_Alliance);
    return call_highlightPanelIfSomeCondition_8109660(panelX, panelY, highlightType, alliance).r1;
}

/* battle_highlightTwoVerticalPanels(r5 = battle object) -> r1
 * r2 and r3 are left as the last highlight call (or the caller) set them. */
Next battle_highlightTwoVerticalPanels(void) {
    R1 = highlight_two_vertical_panels(R5);
    RETURN_TO_CALLER();
}

/* ── battle_phasePeriodicSoundWait ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_80BB4CE_result;
/* register form: generated wrapper: sub_80BB4CE has no typed C interface yet */
static inline call_sub_80BB4CE_result call_sub_80BB4CE(u32 r2, u32 r3, u32 r4, u32 r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_80BB4CE);
    return (call_sub_80BB4CE_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_phasePeriodicSoundWait;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_phasePeriodicSoundWait call_PlaySoundEffect_battle_phasePeriodicSoundWait(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_phasePeriodicSoundWait){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PERIODIC_SOUND_INTERVAL 0xC
#define PERIODIC_SOUND_ID       0x10E
#define NEXT_PHASE_AND_INIT     8

typedef struct {
    u32 r0;
    u32 r1;
    u32 flagValue;    /* value the negative/zero flags are taken from */
    u32 cvLhs, cvRhs; /* operands whose addition yields the final carry/overflow flags */
} PeriodicSoundWaitResult;

/* Choose addends that produce the wanted carry and overflow flags. */
static void set_carry_overflow_battle_phasePeriodicSoundWait(PeriodicSoundWaitResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->cvLhs = 0x80000000;
        result->cvRhs = 0x80000000;
    } else if (carry) {
        result->cvLhs = 0xFFFFFFFF;
        result->cvRhs = 1;
    } else if (overflow) {
        result->cvLhs = 0x7FFFFFFF;
        result->cvRhs = 1;
    } else {
        result->cvLhs = 0;
        result->cvRhs = 0;
    }
}

/* Battle phase: wait for Timer2 frames, playing a sound every few frames.
 * Holding the time stop mirror input ends the wait early. */
static PeriodicSoundWaitResult periodic_sound_wait(u32 r1, u32 r2, u32 r3, u32 r4, u32 self,
                                                   u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    PeriodicSoundWaitResult result;
    u32 waitTimer = LD16(self + oBattleObject_Timer2);
    bool waitOver;

    result.r1 = r1;
    set_carry_overflow_battle_phasePeriodicSoundWait(&result, waitTimer >= 1, false);
    ST16(self + oBattleObject_Timer2, waitTimer - 1);
    waitOver = waitTimer == 1;

    if (!waitOver) {
        u32 soundTimer = LD16(self + oBattleObject_Timer);
        u32 aiData, held;

        set_carry_overflow_battle_phasePeriodicSoundWait(&result, soundTimer >= 1, false);
        ST16(self + oBattleObject_Timer, soundTimer - 1);

        if (soundTimer == 1) {
            call_sub_80BB4CE_result effect;
            call_PlaySoundEffect_result_battle_phasePeriodicSoundWait sound;

            ST16(self + oBattleObject_Timer, PERIODIC_SOUND_INTERVAL);
            effect = call_sub_80BB4CE(r2, r3, r4, self, r7, r8, r9, r11, r12);
            sound = call_PlaySoundEffect_battle_phasePeriodicSoundWait(PERIODIC_SOUND_ID, effect.r2);
            self = sound.r5;
            set_carry_overflow_battle_phasePeriodicSoundWait(&result, sound.c, sound.v);
        }

        aiData = LD32(LD32(self + oBattleObject_RelatedObject1Ptr) + oBattleObject_AIDataPtr);
        held = LD16(aiData + oAIData_TimeStopMirrorHeld);
        result.r1 = 1;
        result.r0 = held;
        result.flagValue = held & 1;
        waitOver = (held & 1) != 0;
    }

    if (waitOver) {
        /* remember the init state, then advance to the next phase */
        ST32(self + (oBattleObject_ExtraVars + 0x1C), LD8(self + oBattleObject_PhaseInitialized));
        ST16(self + oBattleObject_CurPhaseAndPhaseInitialized, NEXT_PHASE_AND_INIT);
        result.r0 = NEXT_PHASE_AND_INIT;
        result.flagValue = NEXT_PHASE_AND_INIT;
    }

    return result;
}

Next battle_phasePeriodicSoundWait(void) {
    PeriodicSoundWaitResult result = periodic_sound_wait(R1, R2, R3, R4, R5, R7, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.cvLhs, result.cvRhs);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── battle_decrementAndDespawnObjectOnTimerExpiry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool v; } call_unpackVerActorTyAndAIIdx_800F29C_result_battle_decrementAndDespawnObjectOnTimerExpiry;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_decrementAndDespawnObjectOnTimerExpiry call_unpackVerActorTyAndAIIdx_800F29C_battle_decrementAndDespawnObjectOnTimerExpiry(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_decrementAndDespawnObjectOnTimerExpiry){ R0, R1, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runObjectTeardownByNameID_result_battle_decrementAndDespawnObjectOnTimerExpiry;
/* register form: generated wrapper: battle_runObjectTeardownByNameID has no typed C interface yet */
static inline call_battle_runObjectTeardownByNameID_result_battle_decrementAndDespawnObjectOnTimerExpiry call_battle_runObjectTeardownByNameID_battle_decrementAndDespawnObjectOnTimerExpiry(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_runObjectTeardownByNameID);
    return (call_battle_runObjectTeardownByNameID_result_battle_decrementAndDespawnObjectOnTimerExpiry){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_killObjectWithDependents_result_battle_decrementAndDespawnObjectOnTimerExpiry;
/* register form: generated wrapper: battle_killObjectWithDependents has no typed C interface yet */
static inline call_battle_killObjectWithDependents_result_battle_decrementAndDespawnObjectOnTimerExpiry call_battle_killObjectWithDependents_battle_decrementAndDespawnObjectOnTimerExpiry(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_killObjectWithDependents);
    return (call_battle_killObjectWithDependents_result_battle_decrementAndDespawnObjectOnTimerExpiry){ R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r0;             /* remaining timer, or 0 after despawning */
    u32 r1;             /* ExtraVars pointer after despawning, else unchanged */
    u32 cmpLhs, cmpRhs; /* a CMP whose C and V match the original's final C and V */
} DespawnTimerResult;

/* Count down the object's timer. Once it drops below zero, tear down the related
 * actor, put this object into its destroy state and clear the flag byte its
 * ExtraVars points to. */
static DespawnTimerResult decrement_and_despawn_on_expiry(u32 object, u32 r1) {
    DespawnTimerResult result;
    s32 timer = (s32)LD16(object + oBattleObject_Timer) - 1;
    ST16(object + oBattleObject_Timer, (u32)timer);

    if (timer >= 0) {
        /* Still running: flags are those of the decrement (no borrow, no overflow). */
        result.r0 = (u32)timer;
        result.r1 = r1;
        result.cmpLhs = 0;
        result.cmpRhs = 0;
        return result;
    }

    u32 related = LD32(object + oBattleObject_RelatedObject1Ptr);
    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_decrementAndDespawnObjectOnTimerExpiry actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_decrementAndDespawnObjectOnTimerExpiry(LD16(related + oBattleObject_NameID));
    call_battle_runObjectTeardownByNameID_result_battle_decrementAndDespawnObjectOnTimerExpiry teardown =
        call_battle_runObjectTeardownByNameID_battle_decrementAndDespawnObjectOnTimerExpiry(actor.r0, actor.r1, object);
    object = teardown.r5;

    ST8(object + oObjectHeader_Flags, LD8(object + oObjectHeader_Flags) & ~2u);
    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);

    call_battle_killObjectWithDependents_result_battle_decrementAndDespawnObjectOnTimerExpiry kill =
        call_battle_killObjectWithDependents_battle_decrementAndDespawnObjectOnTimerExpiry(LD32(object + oBattleObject_RelatedObject1Ptr));
    object = kill.r5;

    u32 extraVars = LD32(object + oBattleObject_ExtraVars);
    ST8(extraVars, 0);

    result.r0 = 0;
    result.r1 = extraVars;
    /* C and V are left over from the kill call; encode them as CMP operands. */
    if (kill.v) {
        result.cmpLhs = kill.c ? 0x80000000u : 0x7FFFFFFFu;
        result.cmpRhs = kill.c ? 1u : 0xFFFFFFFFu;
    } else {
        result.cmpLhs = 0;
        result.cmpRhs = kill.c ? 0u : 1u;
    }
    return result;
}

/* battle_decrementAndDespawnObjectOnTimerExpiry(r5 = object) */
Next battle_decrementAndDespawnObjectOnTimerExpiry(void) {
    u32 savedR4 = R4;
    DespawnTimerResult result = decrement_and_despawn_on_expiry(R5, R1);
    R0 = result.r0;
    R1 = result.r1;
    R4 = savedR4;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_fieldBreakAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_fieldBreakAttack;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_fieldBreakAttack call_object_getFrontDirection_battle_fieldBreakAttack(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_fieldBreakAttack){ R0 };
}

typedef struct { u32 r4, r5, r6; } call_object_spawnDimmingCollisionRegion_result_battle_fieldBreakAttack;
/* register form: generated wrapper: object_spawnDimmingCollisionRegion has no typed C interface yet */
static inline call_object_spawnDimmingCollisionRegion_result_battle_fieldBreakAttack call_object_spawnDimmingCollisionRegion_battle_fieldBreakAttack(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnDimmingCollisionRegion);
    return (call_object_spawnDimmingCollisionRegion_result_battle_fieldBreakAttack){ R4, R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_object_breakPanel_dup2_result;
/* register form: generated wrapper: object_breakPanel_dup2 has no typed C interface yet */
static inline call_object_breakPanel_dup2_result call_object_breakPanel_dup2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_breakPanel_dup2);
    return (call_object_breakPanel_dup2_result){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battle_fieldBreakAttack;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battle_fieldBreakAttack call_object_getCoordinatesForPanels_battle_fieldBreakAttack(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battle_fieldBreakAttack){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battle_fieldBreakAttack;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_fieldBreakAttack call_spawn_t1_0x0_EffectObject_battle_fieldBreakAttack(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_fieldBreakAttack){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_fieldBreakAttack;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_fieldBreakAttack call_PlaySoundEffect_battle_fieldBreakAttack(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_fieldBreakAttack){ R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result_battle_fieldBreakAttack;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result_battle_fieldBreakAttack call_camera_initShakeEffect_80302a8_battle_fieldBreakAttack(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result_battle_fieldBreakAttack){ R2 };
}

#define PANEL_LIST_END       0x7F
#define BREAK_PATTERN_NORMAL 4
#define BREAK_PATTERN_ALT    0x1D
#define SOUND_FIELD_BREAK    0x10F

/* Field break attack: for every panel in the attack's offset list, spawn a hit region,
 * break the panel and show an effect on it. Then play the sound and shake the camera.
 * r2 is only handed on to PlaySoundEffect (it keeps the caller's value if the list is empty). */
static void field_break_attack(u32 attacker, u32 r2) {
    call_object_getFrontDirection_battle_fieldBreakAttack(attacker); /* result is not used */

    u32 pattern = BREAK_PATTERN_NORMAL;
    if (LD32(attacker + (oBattleObject_ExtraVars + 0x1C)) != 0)
        pattern = BREAK_PATTERN_ALT;

    /* list of signed (x, y) panel offsets */
    u32 offsets = LD32(A_PanelOffsetListsPointerTable + pattern * 4);

    for (; LDS8(offsets) != PANEL_LIST_END; offsets += 2) {
        u32 panelX = LDS8(offsets) + LD32(attacker + (oBattleObject_ExtraVars + 0x14));
        u32 panelY = LDS8(offsets + 1) + LD32(attacker + (oBattleObject_ExtraVars + 0x18));

        u32 element = LD8(attacker + oBattleObject_Element);
        u32 damage = LD32(attacker + oBattleObject_DamageAndStaminaDamageCounterDisabler);
        call_object_spawnDimmingCollisionRegion_battle_fieldBreakAttack(panelX, panelY, element, 0,
                                                0x0A050601, attacker, damage, 3);

        call_object_breakPanel_dup2(panelX, panelY);

        call_object_getCoordinatesForPanels_result_battle_fieldBreakAttack coords =
            call_object_getCoordinatesForPanels_battle_fieldBreakAttack(panelX, panelY);
        r2 = call_spawn_t1_0x0_EffectObject_battle_fieldBreakAttack(coords.r0, coords.r1, 0, 0).r2;
    }

    call_PlaySoundEffect_battle_fieldBreakAttack(SOUND_FIELD_BREAK, r2);
    call_camera_initShakeEffect_80302a8_battle_fieldBreakAttack(1, 0x1E);
}

/* battle_fieldBreakAttack(r5 = attacking object, r2); r4, r6 and r7 are preserved */
Next battle_fieldBreakAttack(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    field_break_attack(R5, R2);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_drawPanelAreaMarkers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battle_drawPanelAreaMarkers;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battle_drawPanelAreaMarkers call_object_getCoordinatesForPanels_battle_drawPanelAreaMarkers(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battle_drawPanelAreaMarkers){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r7; } call_sub_80BB5DC_result;
/* register form: generated wrapper: sub_80BB5DC has no typed C interface yet */
static inline call_sub_80BB5DC_result call_sub_80BB5DC(u32 r1, u32 r2, u32 r3, u32 r4, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R7 = r7;
    GUEST_CALL(sub_80BB5DC);
    return (call_sub_80BB5DC_result){ R1, R2, R3, R4, R5, R7 };
}

/* Draw the markers for an object's target panel area: one on the centre panel and one on each
 * of two neighbouring panels.
 * markerArgA/markerArgB are handed on unchanged to the marker drawer (sub_80BB5DC) in r4/r7.
 * The position and other values it returns are fed into the next draw. */
static void draw_panel_area_markers(u32 markerArgA, u32 markerArgB, u32 object) {
    u32 panelX = LD32(object + (oBattleObject_ExtraVars + 0x14));
    u32 panelY = LD32(object + (oBattleObject_ExtraVars + 0x18));
    call_object_getCoordinatesForPanels_result_battle_drawPanelAreaMarkers center =
        call_object_getCoordinatesForPanels_battle_drawPanelAreaMarkers(panelX, panelY);   /* r0 = X, r1 = Y (16.16) */

    call_sub_80BB5DC_result marker =
        call_sub_80BB5DC(center.r0, center.r1, 0, markerArgA, markerArgB);

    if (LD8(marker.r5 + oBattleObject_PhaseInitialized) == 0) {
        /* Vertical neighbours: one panel (24px) above, then one below the centre. */
        marker = call_sub_80BB5DC(marker.r1, marker.r2 - 0x180000, marker.r3, marker.r4, marker.r7);
        marker = call_sub_80BB5DC(marker.r1, marker.r2 + 0x300000, marker.r3, marker.r4, marker.r7);
    } else {
        /* Horizontal neighbours: one panel (40px) left, then one right of the centre. */
        marker = call_sub_80BB5DC(marker.r1 - 0x280000, marker.r2, marker.r3, marker.r4, marker.r7);
        marker = call_sub_80BB5DC(marker.r1 + 0x500000, marker.r2, marker.r3, marker.r4, marker.r7);
    }
}

/* battle_drawPanelAreaMarkers(r0, r1 = marker drawer arguments, r5 = battle object)
 * r1-r3 and r5 are left as the last marker draw set them; r4 and r7 are the caller's again. */
Next battle_drawPanelAreaMarkers(void) {
    u32 callerR4 = R4;
    u32 callerR7 = R7;
    draw_panel_area_markers(R0, R1, R5);
    R4 = callerR4;
    R7 = callerR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchCurActionPhaseHandler ── */
/* Run one phase handler through its code address. The original calls it with
 * the action offset still in r0 and the handler address in r1. */
static void call_phase_handler_battle_objectDispatchCurActionPhaseHandler(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Dispatch the battle object's current action to its phase handler
 * (hole check, wait step, animation delay, vanish, ...). Whatever the handler
 * leaves in the registers and flags is passed back to the caller. */
static void dispatch_cur_action_phase(u32 object) {
    /* CurAction is stored as a byte offset into the handler table */
    u32 action = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80BB67C + action);

    call_phase_handler_battle_objectDispatchCurActionPhaseHandler(action, handler);
}

/* battle_objectDispatchCurActionPhaseHandler(r5 = battle object) */
Next battle_objectDispatchCurActionPhaseHandler(void) {
    dispatch_cur_action_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectHoleCheckPhaseHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_objectHoleCheckPhaseHandler;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_objectHoleCheckPhaseHandler call_PlaySoundEffect_battle_objectHoleCheckPhaseHandler(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_objectHoleCheckPhaseHandler){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelParameters_result_battle_objectHoleCheckPhaseHandler;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_objectHoleCheckPhaseHandler call_object_getPanelParameters_battle_objectHoleCheckPhaseHandler(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_objectHoleCheckPhaseHandler){ R0, R2, R3 };
}

#define HOLE_CHECK_SOUND      0x94
#define HOLE_CHECK_DELAY      3
#define OBJECT_FLAG_BIT_1_battle_objectHoleCheckPhaseHandler     0x02
#define PANEL_HOLE_CHECK_MASK_battle_objectHoleCheckPhaseHandler 0x10010

/* Register results, plus what the original leaves in the flags:
 * C and V as from CMP(cmp_a, cmp_b), N and Z as from nz_value. */
typedef struct {
    u32 r0, r1;
    u32 cmp_a, cmp_b;
    u32 nz_value;
} HoleCheckResult;

/* Pick CMP operands that reproduce the given carry and overflow flags. */
static void encode_carry_overflow_battle_objectHoleCheckPhaseHandler(HoleCheckResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmp_a = carry ? 0x80000000 : 0x7FFFFFFF;
        result->cmp_b = carry ? 1 : 0xFFFFFFFF;
    } else {
        result->cmp_a = 0;
        result->cmp_b = carry ? 0 : 1;
    }
}

/* Phase 0 starts the animation and sound with a short delay. Once the delay
 * runs out, the panel under the object picks its next action.
 * r1 is returned unchanged while the delay is still running. */
static HoleCheckResult hole_check_phase(u32 object, u32 r1, u32 r2) {
    HoleCheckResult result;

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        ST8(object + oBattleObject_CurPhase, 4);
        ST8(object + oBattleObject_CurAnim, 3);
        call_PlaySoundEffect_result_battle_objectHoleCheckPhaseHandler sound = call_PlaySoundEffect_battle_objectHoleCheckPhaseHandler(HOLE_CHECK_SOUND, r2);
        ST8(object + oObjectHeader_Flags,
            LD8(object + oObjectHeader_Flags) | OBJECT_FLAG_BIT_1_battle_objectHoleCheckPhaseHandler);
        ST32(object + oBattleObject_TimerAndTimer2, HOLE_CHECK_DELAY);

        result.r0 = HOLE_CHECK_DELAY;
        result.r1 = OBJECT_FLAG_BIT_1_battle_objectHoleCheckPhaseHandler;
        result.nz_value = HOLE_CHECK_DELAY;
        encode_carry_overflow_battle_objectHoleCheckPhaseHandler(&result, sound.c, sound.v); /* C/V come from the sound call */
        return result;
    }

    u32 timer = LD16(object + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(object + oBattleObject_Timer, remaining);
    if ((s32)remaining > 0) {
        result.r0 = remaining;
        result.r1 = r1;
        result.cmp_a = timer;
        result.cmp_b = 1;
        result.nz_value = remaining;
        return result;
    }

    u32 panel_x = LD8(object + oBattleObject_PanelX);
    u32 panel_y = LD8(object + oBattleObject_PanelY);
    u32 panel_bits = call_object_getPanelParameters_battle_objectHoleCheckPhaseHandler(panel_x, panel_y).r0 & PANEL_HOLE_CHECK_MASK_battle_objectHoleCheckPhaseHandler;

    if (panel_bits == PANEL_HOLE_CHECK_MASK_battle_objectHoleCheckPhaseHandler)
        ST8(object + oBattleObject_CurAction, 4);
    else
        ST8(object + oBattleObject_CurAction, 0x14);
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    result.r0 = 0;
    result.r1 = PANEL_HOLE_CHECK_MASK_battle_objectHoleCheckPhaseHandler;
    result.cmp_a = panel_bits;
    result.cmp_b = PANEL_HOLE_CHECK_MASK_battle_objectHoleCheckPhaseHandler;
    result.nz_value = 0;
    return result;
}

/* battle_objectHoleCheckPhaseHandler(r5 = battle object) */
Next battle_objectHoleCheckPhaseHandler(void) {
    HoleCheckResult result = hole_check_phase(R5, R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhase4WaitStep ── */
enum {
    WAIT_PHASE = 4,       /* phase value while the wait is running */
    WAIT_FRAMES_battle_objectPhase4WaitStep = 30,     /* length of the wait */
    ACTION_AFTER_WAIT_battle_objectPhase4WaitStep = 8 /* action entered once the wait is over */
};

typedef struct {
    u32 r0;
    u32 r1;
    bool carry;
    bool overflow;
} WaitStepResult;

/* Operands of an addition that yields a given carry / overflow pair. */
typedef struct {
    u32 a;
    u32 b;
} FlagOperands_battle_objectPhase4WaitStep;

static FlagOperands_battle_objectPhase4WaitStep operands_for_carry_overflow_battle_objectPhase4WaitStep(bool carry, bool overflow) {
    FlagOperands_battle_objectPhase4WaitStep ops = { 0, 0 };

    if (carry && overflow) {
        ops.a = 0x80000000u;
        ops.b = 0x80000000u;
    } else if (carry) {
        ops.a = 0xFFFFFFFFu;
        ops.b = 1;
    } else if (overflow) {
        ops.a = 0x7FFFFFFFu;
        ops.b = 1;
    }
    return ops;
}

/* Phase 4 of a battle object: hold still for 30 frames, then move on to action 8.
 * r1, carry and overflow are returned unchanged where the original does not touch them. */
static WaitStepResult object_phase4_wait_step(u32 object, u32 r1, bool carry, bool overflow) {
    WaitStepResult result = { 0, r1, carry, overflow };
    u32 timer;

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        /* First frame: set up the wait. */
        ST8(object + oBattleObject_CurPhase, WAIT_PHASE);
        ST8(object + oBattleObject_CurAnim, 0);
        ST32(object + oBattleObject_TimerAndTimer2, WAIT_FRAMES_battle_objectPhase4WaitStep);
        result.r0 = WAIT_FRAMES_battle_objectPhase4WaitStep;
        result.r1 = WAIT_PHASE;
        return result;
    }

    /* Count down one frame. */
    timer = LD16(object + oBattleObject_Timer);
    ST16(object + oBattleObject_Timer, timer - 1);
    result.carry = timer >= 1;  /* no borrow from timer - 1 */
    result.overflow = false;

    if ((s32)(timer - 1) > 0) {
        result.r0 = timer - 1;
        return result;
    }

    /* Wait finished: change action and restart its phase. */
    ST8(object + oBattleObject_CurAction, ACTION_AFTER_WAIT_battle_objectPhase4WaitStep);
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    result.r0 = 0;
    return result;
}

/* battle_objectPhase4WaitStep(r5 = battle object) -> r0, r1, flags */
Next battle_objectPhase4WaitStep(void) {
    WaitStepResult result = object_phase4_wait_step(R5, R1, CARRY_FLAG(), OVERFLOW_FLAG());
    FlagOperands_battle_objectPhase4WaitStep ops = operands_for_carry_overflow_battle_objectPhase4WaitStep(result.carry, result.overflow);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(ops.a, ops.b);  /* C and V */
    SET_FLAGS_NZ(result.r0);      /* N and Z follow r0 on every path */
    RETURN_TO_CALLER();
}

/* ── battle_objectPlayAnimDelayPhaseHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_hitForwardRay_result;
/* register form: generated wrapper: battle_hitForwardRay has no typed C interface yet */
static inline call_battle_hitForwardRay_result call_battle_hitForwardRay(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_hitForwardRay);
    return (call_battle_hitForwardRay_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_objectPlayAnimDelayPhaseHandler;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_objectPlayAnimDelayPhaseHandler call_PlaySoundEffect_battle_objectPlayAnimDelayPhaseHandler(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_objectPlayAnimDelayPhaseHandler){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    PHASE_DELAY_WAITING = 4,    /* CurPhase once the attack has been started */
    ANIM_DELAY_ATTACK = 0x12,
    SOUND_DELAY_ATTACK = 0xBA,
    DELAY_FRAMES_battle_objectPlayAnimDelayPhaseHandler = 0x3C,
    ACTION_AFTER_DELAY_battle_objectPlayAnimDelayPhaseHandler = 0x14
};

typedef struct {
    u32 r0;                 /* value left in r0; N and Z follow it */
    u32 cmpLeft, cmpRight;  /* a comparison that yields the final C and V */
} AnimDelayResult;

/* Pick operands whose comparison produces exactly the given carry and overflow
 * (used to carry PlaySoundEffect's C and V through to the caller). */
static void set_compare_for_carry_overflow(AnimDelayResult *result, bool carry, bool overflow) {
    if (!overflow) {
        result->cmpLeft = 0;
        result->cmpRight = carry ? 0 : 1;
    } else if (carry) {
        result->cmpLeft = 0x80000000u;
        result->cmpRight = 1;
    } else {
        result->cmpLeft = 0x7FFFFFFFu;
        result->cmpRight = 0xFFFFFFFFu;
    }
}

/* First call: play the attack animation and sound, hit along the forward ray and
 * start the delay. Later calls: count the delay down, then switch actions. */
static AnimDelayResult play_anim_delay_phase(u32 obj) {
    AnimDelayResult result;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, PHASE_DELAY_WAITING);
        ST8(obj + oBattleObject_CurAnim, ANIM_DELAY_ATTACK);

        call_battle_hitForwardRay_result ray = call_battle_hitForwardRay(obj);
        call_PlaySoundEffect_result_battle_objectPlayAnimDelayPhaseHandler sound = call_PlaySoundEffect_battle_objectPlayAnimDelayPhaseHandler(SOUND_DELAY_ATTACK, ray.r2);

        ST16(obj + oBattleObject_Timer, DELAY_FRAMES_battle_objectPlayAnimDelayPhaseHandler);
        result.r0 = DELAY_FRAMES_battle_objectPlayAnimDelayPhaseHandler;
        set_compare_for_carry_overflow(&result, sound.c, sound.v);
        return result;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(obj + oBattleObject_Timer, remaining);

    /* C and V are those of the timer decrement */
    result.cmpLeft = timer;
    result.cmpRight = 1;
    result.r0 = remaining;

    if ((s32)remaining <= 0) {
        ST8(obj + oBattleObject_CurAction, ACTION_AFTER_DELAY_battle_objectPlayAnimDelayPhaseHandler);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
    }
    return result;
}

/* battle_objectPlayAnimDelayPhaseHandler(r5 = battle object) -> r0, flags */
Next battle_objectPlayAnimDelayPhaseHandler(void) {
    AnimDelayResult result = play_anim_delay_phase(R5);
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmpLeft, result.cmpRight);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_objectVanishUpdate ── */
enum {
    VANISH_PHASE_COUNTDOWN = 4,
    VANISH_ANIM = 4,
    VANISH_FRAMES = 3
};

typedef struct {
    u32 r0;             /* last value the update worked with; N/Z follow it */
    u32 r1;
    bool ticked;        /* the timer was counted down this frame */
    u32 timer_before;   /* timer value before the countdown, for C/V */
} VanishResult;

/* Vanish state of a battle object: on the first frame start the vanish animation,
 * then count the timer down; when it runs out, disable the object's collision
 * and switch it to the destroy state. */
static VanishResult update_vanish(u32 object, u32 r1) {
    VanishResult result;
    result.r1 = r1;
    result.ticked = false;
    result.timer_before = 0;

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        ST8(object + oBattleObject_CurPhase, VANISH_PHASE_COUNTDOWN);
        ST8(object + oBattleObject_CurAnim, VANISH_ANIM);
        ST32(object + oBattleObject_TimerAndTimer2, VANISH_FRAMES);
        result.r0 = VANISH_FRAMES;
        result.r1 = VANISH_PHASE_COUNTDOWN;
        return result;
    }

    u32 timer = LD16(object + oBattleObject_Timer);
    ST16(object + oBattleObject_Timer, timer - 1);
    result.ticked = true;
    result.timer_before = timer;
    result.r0 = timer - 1;

    if (timer == 0) {
        u32 collision = LD32(object + oBattleObject_CollisionDataPtr);
        ST8(collision + oCollisionData_Enabled, 0);
        ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
        result.r0 = CUR_STATE_DESTROY;
        result.r1 = collision;
    }
    return result;
}

/* register form: only the countdown path sets C and V (from `timer - 1`); the setup
 * path must leave the caller's C and V untouched, and the adapter cannot branch. */
static void set_countdown_flags_battle_objectVanishUpdate(bool ticked, u32 timer_before) {
    if (ticked)
        SET_FLAGS_CMP(timer_before, 1);
}

/* battle_objectVanishUpdate(r5 = battle object) -> r0, r1, nzcv */
Next battle_objectVanishUpdate(void) {
    VanishResult result = update_vanish(R5, R1);
    R0 = result.r0;
    R1 = result.r1;
    set_countdown_flags_battle_objectVanishUpdate(result.ticked, result.timer_before);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_selectNextSweepPhase ── */
#define SWEEP_ROW_LENGTH 5     /* bytes per panel row in byte_80BB88C */
#define SWEEP_LIST_END   0xFF  /* marks the end of a row's phase list */

/* Advance the object to the next sweep phase in the list for its panel row,
 * wrapping back to the first entry when the list ends.
 * ExtraVars word 0 is the position in the list, word 1 the selected phase. */
static void select_next_sweep_phase(u32 obj) {
    u32 row = LD8(obj + oBattleObject_PanelY) - 1;  /* PanelY is 1-based */
    u32 phase_list = A_byte_80BB88C + row * SWEEP_ROW_LENGTH;
    u32 step = LD32(obj + oBattleObject_ExtraVars) + 1;
    u32 phase = LD8(phase_list + step);

    if (phase == SWEEP_LIST_END) {
        step = 0;
        phase = LD8(phase_list);
    }

    ST32(obj + oBattleObject_ExtraVars + 4, phase);
    ST32(obj + oBattleObject_ExtraVars, step);
}

/* battle_selectNextSweepPhase(r5 = battle object) */
Next battle_selectNextSweepPhase(void) {
    select_next_sweep_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_isTimeStopMirrorActive ── */
#define TIME_STOP_MIRROR_HELD_BIT 1

typedef struct {
    u32 active;     /* 1 if the mirror bit is set, else 0 */
    u32 held;       /* the raw TimeStopMirrorHeld halfword */
    u32 mask;       /* the bit that was tested */
} TimeStopMirrorState;

/* Check whether the related object's AI data has the time-stop mirror held. */
static TimeStopMirrorState check_time_stop_mirror(u32 battle_object) {
    TimeStopMirrorState state;
    u32 related_object = LD32(battle_object + oBattleObject_RelatedObject1Ptr);
    u32 ai_data = LD32(related_object + oBattleObject_AIDataPtr);

    state.held = LD16(ai_data + oAIData_TimeStopMirrorHeld);
    state.mask = TIME_STOP_MIRROR_HELD_BIT;
    state.active = (state.held & state.mask) != 0;
    return state;
}

/* battle_isTimeStopMirrorActive(r5 = battle object) -> r0 = active, r1 = held value, r2 = mask */
Next battle_isTimeStopMirrorActive(void) {
    TimeStopMirrorState state = check_time_stop_mirror(R5);
    R0 = state.active;
    R1 = state.held;
    R2 = state.mask;
    RETURN_TO_CALLER();
}

/* ── battle_hitForwardRay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_hitForwardRay;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_hitForwardRay call_object_getFrontDirection_battle_hitForwardRay(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_hitForwardRay){ R0 };
}

typedef struct { u32 r0; } call_object_isValidPanel_result_battle_hitForwardRay;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_battle_hitForwardRay call_object_isValidPanel_battle_hitForwardRay(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_battle_hitForwardRay){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_battle_spawnType195Object_result;
/* register form: generated wrapper: battle_spawnType195Object has no typed C interface yet */
static inline call_battle_spawnType195Object_result call_battle_spawnType195Object(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnType195Object);
    return (call_battle_spawnType195Object_result){ R1, R2, R3, R5, R7 };
}

/* Per-pattern step of the ray: signed (columns ahead, rows down) byte pairs. */
#define RAY_STEP_TABLE A_byte_80BB908
#define RAY_MAX_DISTANCE 5
#define RAY_SPAWN_PARAM_FLAGS (0x3C << 8)

/* The values the original leaves in r1-r3 when it returns. */
typedef struct {
    u32 r1, r2, r3;
} ForwardRayRegs;

/* Spawn a type 0x195 object on each panel of a ray going forward from the object,
 * up to 5 steps, stopping at the first panel that is not valid.
 * ExtraVars+4 selects the ray's step pattern. */
static ForwardRayRegs hit_forward_ray(u32 self) {
    ForwardRayRegs regs;
    s32 distance = 1;

    do {
        u32 forward = call_object_getFrontDirection_battle_hitForwardRay(self).r0 * distance;
        u32 step = RAY_STEP_TABLE + (LD32(self + (oBattleObject_ExtraVars + 4)) << 1);
        u32 offsetX = (u32)LDS8(step) * forward;
        u32 offsetY = (u32)LDS8(step + 1) * distance;
        u32 panelX = LD8(self + oBattleObject_PanelX) + offsetX;
        u32 panelY = LD8(self + oBattleObject_PanelY) + offsetY;

        if (call_object_isValidPanel_battle_hitForwardRay(panelX, panelY).r0 == 0) {
            regs.r1 = panelY;
            regs.r2 = offsetY;
            regs.r3 = 1;
            break;
        }

        u32 element = LD8(self + oBattleObject_Element);
        u32 params = LD32(self + (oBattleObject_ExtraVars + 4)) | RAY_SPAWN_PARAM_FLAGS;
        u32 damage = LD32(self + oBattleObject_DamageAndStaminaDamageCounterDisabler);
        call_battle_spawnType195Object_result spawned =
            call_battle_spawnType195Object(panelX, panelY, element, 0, params, self, damage);
        regs.r1 = spawned.r1;
        regs.r2 = spawned.r2;
        regs.r3 = spawned.r3;
        self = spawned.r5;

        distance++;
    } while (distance <= RAY_MAX_DISTANCE);

    return regs;
}

/* battle_hitForwardRay(r5 = battle object) -> r1, r2, r3; r4 and r6 are preserved */
Next battle_hitForwardRay(void) {
    u32 savedR4 = R4, savedR6 = R6;
    ForwardRayRegs regs = hit_forward_ray(R5);
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_phaseCheckPanelAfterAppear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_phaseCheckPanelAfterAppear;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_phaseCheckPanelAfterAppear call_PlaySoundEffect_battle_phaseCheckPanelAfterAppear(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_phaseCheckPanelAfterAppear){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelParameters_result_battle_phaseCheckPanelAfterAppear;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battle_phaseCheckPanelAfterAppear call_object_getPanelParameters_battle_phaseCheckPanelAfterAppear(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battle_phaseCheckPanelAfterAppear){ R0, R2, R3 };
}

/* Panel flags that must all be set for the object to stay on the panel it appeared on */
#define APPEAR_PANEL_FLAGS 0x10010
#define APPEAR_SOUND       0x94
#define APPEAR_FRAMES      3

enum {
    ACTION_PANEL_OK_battle_phaseCheckPanelAfterAppear  = 0x4,
    ACTION_PANEL_BAD_battle_phaseCheckPanelAfterAppear = 0xC
};

typedef struct {
    u32 r0, r1;
    u32 cmp_a, cmp_b;   /* a compare that yields the final C and V flags */
    u32 nz_value;       /* value that yields the final N and Z flags */
} AppearResult;

/* Pick compare operands (a - b) that produce the given carry and overflow flags. */
static void operands_for_carry_overflow_battle_phaseCheckPanelAfterAppear(bool carry, bool overflow, u32 *a, u32 *b) {
    if (overflow) {
        *a = carry ? 0x80000000u : 0x7FFFFFFFu;
        *b = carry ? 1u : 0xFFFFFFFFu;
    } else {
        *a = 0;
        *b = carry ? 0u : 1u;
    }
}

/* Appear phase of a battle object: on the first frame, start the appear animation and sound.
 * Once the timer runs out, choose the next action based on the panel under the object. */
static AppearResult check_panel_after_appear(u32 obj, u32 r1, u32 r2) {
    AppearResult result;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 4);
        ST8(obj + oBattleObject_CurAnim, 3);
        call_PlaySoundEffect_result_battle_phaseCheckPanelAfterAppear sound = call_PlaySoundEffect_battle_phaseCheckPanelAfterAppear(APPEAR_SOUND, r2);
        ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | 2);
        ST32(obj + oBattleObject_TimerAndTimer2, APPEAR_FRAMES);

        result.r0 = APPEAR_FRAMES;
        result.r1 = 2;
        /* C and V are still whatever the sound call left */
        operands_for_carry_overflow_battle_phaseCheckPanelAfterAppear(sound.c, sound.v, &result.cmp_a, &result.cmp_b);
        result.nz_value = APPEAR_FRAMES;
        return result;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 time_left = timer - 1;
    ST16(obj + oBattleObject_Timer, time_left);
    if ((s32)time_left > 0) {
        result.r0 = time_left;
        result.r1 = r1;
        result.cmp_a = timer;
        result.cmp_b = 1;
        result.nz_value = time_left;
        return result;
    }

    u32 panel_x = LD8(obj + oBattleObject_PanelX);
    u32 panel_y = LD8(obj + oBattleObject_PanelY);
    u32 panel_flags = call_object_getPanelParameters_battle_phaseCheckPanelAfterAppear(panel_x, panel_y).r0 & APPEAR_PANEL_FLAGS;

    if (panel_flags == APPEAR_PANEL_FLAGS)
        ST8(obj + oBattleObject_CurAction, ACTION_PANEL_OK_battle_phaseCheckPanelAfterAppear);
    else
        ST8(obj + oBattleObject_CurAction, ACTION_PANEL_BAD_battle_phaseCheckPanelAfterAppear);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    result.r0 = 0;
    result.r1 = APPEAR_PANEL_FLAGS;
    result.cmp_a = panel_flags;
    result.cmp_b = APPEAR_PANEL_FLAGS;
    result.nz_value = 0;
    return result;
}

/* battle_phaseCheckPanelAfterAppear(r5 = battle object, r2 = passed to the sound call) */
Next battle_phaseCheckPanelAfterAppear(void) {
    AppearResult result = check_panel_after_appear(R5, R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_attackPanelLine ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_attackPanelLine;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_attackPanelLine call_object_getFrontDirection_battle_attackPanelLine(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_attackPanelLine){ R0 };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_battle_attackPanelLine;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_attackPanelLine call_object_checkPanelParameters_battle_attackPanelLine(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_attackPanelLine){ R0, R2, R3, R4, R5 };
}

typedef struct { u32 r1, r2, r3, r5; } call_battle_spawnLinkedChildObject_result;
/* register form: generated wrapper: battle_spawnLinkedChildObject has no typed C interface yet */
static inline call_battle_spawnLinkedChildObject_result call_battle_spawnLinkedChildObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnLinkedChildObject);
    return (call_battle_spawnLinkedChildObject_result){ R1, R2, R3, R5 };
}

/* Result of the panel line: how many panels got a hitbox, and what is left in r1. */
typedef struct {
    u32 panels;
    u32 r1;
} PanelLine;

enum {
    PANEL_LINE_LENGTH = 5,
    PANEL_LINE_SPAWN_ARG7 = 0x40000
};

/* Spawn an attack hitbox on each of up to five panels in a straight line next to
 * the attacker, stopping at the first panel that fails the parameter check. */
static PanelLine attack_panel_line(u32 attacker) {
    PanelLine line;
    u32 i = 0;

    do {
        u32 direction = call_object_getFrontDirection_battle_attackPanelLine(attacker).r0;
        /* the line extends opposite to the object's front direction */
        u32 panel_x = (0 - direction) * (i + 1) + LD8(attacker + oBattleObject_PanelX);
        u32 panel_y = LD8(attacker + oBattleObject_PanelY);
        u32 required_flags = LD32(A_dword_80BBB8C);
        u32 forbidden_flags = LD32(A_dword_80BBB90);

        if (call_object_checkPanelParameters_battle_attackPanelLine(panel_x, panel_y, required_flags, forbidden_flags).r0 == 0) {
            line.panels = i;
            line.r1 = panel_y;
            return line;
        }

        u32 element = LD8(attacker + oBattleObject_Element);
        /* packed hitbox parameters: panel index in the line in byte 1 */
        u32 params = (i << 8) | 1 | (0x3Cu << 16) | (0xFFu << 24);
        u32 damage = LD32(attacker + oBattleObject_DamageAndStaminaDamageCounterDisabler);

        line.r1 = call_battle_spawnLinkedChildObject(panel_x, panel_y, element, 0xFFu << 24,
                                                     params, attacker, damage,
                                                     PANEL_LINE_SPAWN_ARG7).r1;
        i++;
    } while (i < PANEL_LINE_LENGTH);

    line.panels = i;
    return line;
}

/* battle_attackPanelLine(r5 = attacking object) -> r0 = number of panels attacked */
Next battle_attackPanelLine(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    PanelLine line = attack_panel_line(R5);
    R0 = line.panels;
    R1 = line.r1;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;   /* the spawn call uses these for arguments */
    SET_FLAGS_ADD(line.panels, 0);
    RETURN_TO_CALLER();
}

/* ── battle_objectStepBack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_objectStepBack;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_objectStepBack call_object_getFrontDirection_battle_objectStepBack(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_objectStepBack){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_battle_objectStepBack;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_objectStepBack call_PlaySoundEffect_battle_objectStepBack(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_objectStepBack){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The step-back animation is a countdown of STEPBACK_FRAMES. The object only
 * slides while the timer is inside the move window. */
#define STEPBACK_FRAMES     0x28
#define STEPBACK_MOVE_FIRST 0x19
#define STEPBACK_MOVE_LAST  0x0A
#define STEPBACK_LAND_TIME  0x19    /* time left when the landing pose and sound start */
#define STEPBACK_SPEED      0x8000  /* X units per frame */

/* Values that reproduce the flags left behind: C and V come from comparing
 * cmpLeft with cmpRight, then N and Z come from nzResult. */
typedef struct {
    u32 cmpLeft;
    u32 cmpRight;
    u32 nzResult;
} StepBackFlags;

/* Express the sound routine's flag results as StepBackFlags. */
static StepBackFlags flags_from_sound(bool negative, bool zero, bool carry, bool overflow) {
    StepBackFlags flags;

    if (overflow) {
        flags.cmpLeft = carry ? 0x80000000u : 0x7FFFFFFFu;
        flags.cmpRight = carry ? 1u : 0xFFFFFFFFu;
    } else {
        flags.cmpLeft = 0;
        flags.cmpRight = carry ? 0u : 1u;
    }
    flags.nzResult = zero ? 0u : (negative ? 0x80000000u : 1u);
    return flags;
}

/* Make a battle object hop one step back, away from the direction it faces.
 * r0 and r1 are written only on the paths where this routine produces them. */
static StepBackFlags step_back(u32 obj, u32 r2, u32 *r0, u32 *r1) {
    StepBackFlags flags;
    u32 timer;

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        /* First frame: set the backwards velocity and start the countdown */
        u32 frontDirection;

        ST8(obj + oBattleObject_CurPhase, 4);
        ST8(obj + oBattleObject_CurAnim, 0);
        frontDirection = call_object_getFrontDirection_battle_objectStepBack(obj).r0;
        ST32(obj + oBattleObject_XVelocity, (0u - frontDirection) * STEPBACK_SPEED);
        ST32(obj + oBattleObject_TimerAndTimer2, STEPBACK_FRAMES);

        *r0 = STEPBACK_FRAMES;
        *r1 = STEPBACK_SPEED;
        /* C and V are left over from negating the direction */
        flags.cmpLeft = 0;
        flags.cmpRight = frontDirection;
        flags.nzResult = STEPBACK_FRAMES;
        return flags;
    }

    timer = LD16(obj + oBattleObject_Timer);
    if (timer <= STEPBACK_MOVE_FIRST && timer >= STEPBACK_MOVE_LAST) {
        u32 x = LD32(obj + oBattleObject_X);

        ST32(obj + oBattleObject_X, LD32(obj + oBattleObject_XVelocity) + x);
        *r1 = x;
    }

    timer = (u32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);

    if (timer == STEPBACK_LAND_TIME) {
        call_PlaySoundEffect_result_battle_objectStepBack sound;

        ST8(obj + oBattleObject_CurAnim, 0x11);
        sound = call_PlaySoundEffect_battle_objectStepBack(0xE6, r2);
        *r1 = sound.r1;
        return flags_from_sound(sound.n, sound.z, sound.c, sound.v);
    }

    /* C and V as from comparing the timer with zero */
    flags.cmpLeft = 0;
    flags.cmpRight = 0;
    if ((s32)timer > 0) {
        *r0 = timer;
        flags.nzResult = timer;
    } else {
        /* Countdown over: go to action 8 and reset the phase */
        ST8(obj + oBattleObject_CurAction, 8);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        *r0 = 0;
        flags.nzResult = 0;
    }
    return flags;
}

/* battle_objectStepBack(r5 = battle object) */
Next battle_objectStepBack(void) {
    StepBackFlags flags = step_back(R5, R2, &R0, &R1);
    SET_FLAGS_CMP(flags.cmpLeft, flags.cmpRight);
    SET_FLAGS_NZ(flags.nzResult);
    RETURN_TO_CALLER();
}

/* ── battle_objectTimedSelfDestructUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_sub_80E78AE_result;
/* register form: generated wrapper: sub_80E78AE has no typed C interface yet */
static inline call_sub_80E78AE_result call_sub_80E78AE(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_80E78AE);
    return (call_sub_80E78AE_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_runObjectTeardownByNameID_result_battle_objectTimedSelfDestructUpdate;
/* register form: generated wrapper: battle_runObjectTeardownByNameID has no typed C interface yet */
static inline call_battle_runObjectTeardownByNameID_result_battle_objectTimedSelfDestructUpdate call_battle_runObjectTeardownByNameID_battle_objectTimedSelfDestructUpdate(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_runObjectTeardownByNameID);
    return (call_battle_runObjectTeardownByNameID_result_battle_objectTimedSelfDestructUpdate){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r0, r1;
} SelfDestructRegs;

/* Update for an object that destroys itself when its timer runs out.
 * The first tick sets the animation and a 4-frame timer; later ticks count down.
 * r1 is passed through unchanged while the countdown is still running. */
/* register form: C and V stay as on entry on the first tick, come from the timer
 * subtraction while counting down, and from the teardown call on expiry, so the
 * flags have to be set on each path here rather than in the adapter. */
static SelfDestructRegs update_timed_self_destruct(u32 object, u32 r1) {
    SelfDestructRegs regs;

    if (LD8(object + oBattleObject_CurPhase) == 0) {
        ST8(object + oBattleObject_CurPhase, 4);
        ST8(object + oBattleObject_CurAnim, 4);
        ST32(object + oBattleObject_TimerAndTimer2, 4);

        u32 extra = LD32(object + oBattleObject_ExtraVars);
        regs.r0 = extra;
        regs.r1 = 4;
        if (extra != 0)
            regs.r1 = call_sub_80E78AE(extra).r1;   /* its N/Z flags are the result flags */
        else
            SET_FLAGS_NZ(extra);
        return regs;
    }

    u32 timer = LD16(object + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(object + oBattleObject_Timer, remaining);
    SET_FLAGS_CMP(timer, 1);
    if ((s32)remaining >= 0) {
        regs.r0 = remaining;
        regs.r1 = r1;
        return regs;
    }

    /* Time is up: tear the object down, disable its collision and mark it for destruction */
    object = call_battle_runObjectTeardownByNameID_battle_objectTimedSelfDestructUpdate(2, 9, object).r5;

    u32 collision = LD32(object + oBattleObject_CollisionDataPtr);
    ST8(collision + oCollisionData_Enabled, 0);
    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    SET_FLAGS_NZ(CUR_STATE_DESTROY);

    regs.r0 = CUR_STATE_DESTROY;
    regs.r1 = collision;
    return regs;
}

/* battle_objectTimedSelfDestructUpdate(r5 = battle object) */
Next battle_objectTimedSelfDestructUpdate(void) {
    SelfDestructRegs regs = update_timed_self_destruct(R5, R1);
    R0 = regs.r0;
    R1 = regs.r1;
    RETURN_TO_CALLER();
}

/* ── battle_objectTickRepeatingEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_buildKind51Desc_result;
/* register form: generated wrapper: battle_buildKind51Desc has no typed C interface yet */
static inline call_battle_buildKind51Desc_result call_battle_buildKind51Desc(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_buildKind51Desc);
    return (call_battle_buildKind51Desc_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_objectTickRepeatingEffect;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_objectTickRepeatingEffect call_PlaySoundEffect_battle_objectTickRepeatingEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_objectTickRepeatingEffect){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_spawnB3FromParamSlot_result;
/* register form: generated wrapper: battle_spawnB3FromParamSlot has no typed C interface yet */
static inline call_battle_spawnB3FromParamSlot_result call_battle_spawnB3FromParamSlot(u32 r3, u32 r4, u32 r5) {
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnB3FromParamSlot);
    return (call_battle_spawnB3FromParamSlot_result){ R2, R3, R4, R5, R6, R7 };
}

/* Frames between two repetitions of the effect (also the frames of lifetime per repetition). */
enum { REPEAT_INTERVAL = 0x14 };

typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;  /* value that determines N and Z on return */
    u32 carryLhs; /* C and V on return are those of "cmp carryLhs, #1" */
} RepeatingEffectResult;

/* Per-frame tick of an object that repeats an effect (Param1 + 1) times, one every
 * REPEAT_INTERVAL frames. Timer counts the total lifetime, Timer2 the time to the next
 * repetition, and Param2 the repetitions spawned after the first phase. */
static RepeatingEffectResult tick_repeating_effect(u32 r1, u32 r3, u32 r4, u32 obj) {
    RepeatingEffectResult result = { 0, r1, 0, 0 };

    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        /* First frame: build the effect, play its sound and start both timers. */
        ST8(obj + oBattleObject_CurPhase, 4);
        call_battle_buildKind51Desc_result desc = call_battle_buildKind51Desc(r3, obj);
        call_PlaySoundEffect_battle_objectTickRepeatingEffect(0xFF, desc.r2);

        ST8(obj + oBattleObject_Param2, 0);
        u32 lifetime = (LD8(obj + oBattleObject_Param1) + 1) * REPEAT_INTERVAL;
        ST16(obj + oBattleObject_Timer, lifetime);
        ST16(obj + oBattleObject_Timer2, REPEAT_INTERVAL);

        result.r0 = lifetime;
        result.r1 = REPEAT_INTERVAL;
        result.nzValue = lifetime;
        return result;
    }

    u32 oldLifetime = LD16(obj + oBattleObject_Timer);
    u32 lifetime = oldLifetime - 1;
    ST16(obj + oBattleObject_Timer, lifetime);
    if ((s32)lifetime <= 0) {
        /* Lifetime over: move on to the next action. */
        ST8(obj + oBattleObject_CurAction, 0x10);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);

        result.r0 = 0;
        result.nzValue = 0;
        result.carryLhs = oldLifetime;
        return result;
    }

    u32 oldInterval = LD16(obj + oBattleObject_Timer2);
    u32 interval = oldInterval - 1;
    ST16(obj + oBattleObject_Timer2, interval);
    if ((s32)interval > 0) {
        /* Still waiting for the next repetition. */
        result.r0 = interval;
        result.nzValue = interval;
        result.carryLhs = oldInterval;
        return result;
    }

    /* Spawn the next repetition and restart the interval. */
    call_battle_spawnB3FromParamSlot_result spawn = call_battle_spawnB3FromParamSlot(r3, r4, obj);
    call_PlaySoundEffect_battle_objectTickRepeatingEffect(0xFF, spawn.r2);

    u32 repetitions = LD8(obj + oBattleObject_Param2) + 1;
    ST8(obj + oBattleObject_Param2, repetitions);
    ST16(obj + oBattleObject_Timer2, REPEAT_INTERVAL);

    result.r0 = repetitions;
    result.r1 = REPEAT_INTERVAL;
    result.nzValue = REPEAT_INTERVAL;
    return result;
}

/* battle_objectTickRepeatingEffect(r3, r4, r5 = object) -> r0, r1, flags */
Next battle_objectTickRepeatingEffect(void) {
    RepeatingEffectResult result = tick_repeating_effect(R1, R3, R4, R5);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.carryLhs, 1);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_collectStandardObjectIds ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_idIsStandard has no typed C interface yet */
static inline u32 call_battle_idIsStandard(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_idIsStandard);
    return R0;
}

typedef struct { u32 r1, r2, r5; } call_sub_800F884_result;
/* register form: generated wrapper: sub_800F884 has no typed C interface yet */
static inline call_sub_800F884_result call_sub_800F884(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_800F884);
    return (call_sub_800F884_result){ R1, R2, R5 };
}

enum {
    OBJECT_LIST_SLOTS = 8,
    OBJECT_NAME_ID_OFFSET = 0x28,
    STANDARD_ID_LIST_OFFSET = 0x60   /* word array of collected IDs in the caller's buffer */
};

/* count is the number of IDs collected. r1 and r2 are what the original leaves
 * behind in those registers after the last occupied slot. */
typedef struct {
    u32 count;
    u32 r1;
    u32 r2;
} CollectResult;

/* Walk the battle's object list and record the name ID of every standard object
 * in the buffer's ID array, running sub_800F884 on each one that is recorded.
 * r1 and r2 are returned unchanged if every slot is empty. */
static CollectResult collect_standard_object_ids(u32 buffer, u32 toolkit, u32 r1, u32 r2) {
    u32 object_list = LD32(toolkit + oToolkit_BattleStatePtr) + oBattleState_BattleObjectList;
    CollectResult result = { 0, r1, r2 };

    for (u32 slot = 0; slot < OBJECT_LIST_SLOTS; slot++) {
        u32 object = LD32(object_list + slot * 4);
        if (object == 0)
            continue;

        u32 entry_offset = result.count * 4 + STANDARD_ID_LIST_OFFSET;
        u32 name_id = LD16(object + OBJECT_NAME_ID_OFFSET);
        result.r1 = entry_offset;
        result.r2 = name_id;

        if (call_battle_idIsStandard(name_id) == 0)
            continue;

        ST32(buffer + entry_offset, name_id);
        result.count++;

        call_sub_800F884_result after = call_sub_800F884(object);
        result.r1 = after.r1;
        result.r2 = after.r2;
    }

    return result;
}

/* battle_collectStandardObjectIds(r5 = buffer, r10 = toolkit) -> r0 = number of IDs */
Next battle_collectStandardObjectIds(void) {
    CollectResult result = collect_standard_object_ids(R5, R10, R1, R2);
    R0 = result.count;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_ADD(result.count, 0);   /* mov r0, r6 clears C and V */
    RETURN_TO_CALLER();
}

/* ── battle_buildKind51Desc ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r7; } call_object_spawnLinkedCopy_result;
/* register form: generated wrapper: object_spawnLinkedCopy has no typed C interface yet */
static inline call_object_spawnLinkedCopy_result call_object_spawnLinkedCopy(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(object_spawnLinkedCopy);
    return (call_object_spawnLinkedCopy_result){ R3, R5, R7 };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_buildKind51Desc;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_buildKind51Desc call_object_getFlip_battle_buildKind51Desc(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_buildKind51Desc){ R0 };
}

typedef struct {
    u32 y;
    u32 z;
} Kind51Position;

/* Spawn a linked copy of the object on its own panel, carrying over its element
 * and damage word, and return the object's Y and Z coordinates.
 * spawnArg3 is passed through untouched to the spawn routine. */
static Kind51Position build_kind51_desc(u32 obj, u32 spawnArg3) {
    Kind51Position position;
    u32 panelX = LD8(obj + oBattleObject_PanelX);
    u32 panelY = LD8(obj + oBattleObject_PanelY);
    u32 element = LD8(obj + oBattleObject_Element);
    u32 damage = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler);

    call_object_spawnLinkedCopy(panelX, panelY, element, spawnArg3, 1, obj, damage);

    /* The original packs the flip with 0x51 into r4, then discards it when it
     * restores r4, so only the call itself remains. */
    call_object_getFlip_battle_buildKind51Desc(obj);

    position.y = LD32(obj + oBattleObject_Y);
    position.z = LD32(obj + oBattleObject_Z);
    return position;
}

/* battle_buildKind51Desc(r3 = spawn argument, r5 = object) -> r2 = Y, r3 = Z */
Next battle_buildKind51Desc(void) {
    u32 savedR4 = R4, savedR6 = R6;
    Kind51Position position = build_kind51_desc(R5, R3);
    R2 = position.y;
    R3 = position.z;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

/* register form: generated wrapper: sprite_getColorShader has no typed C interface yet */
static inline u32 call_sprite_getColorShader_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getColorShader);
    return R0;
}

/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline void call_sprite_setColorShader_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
}

typedef struct { u32 r1; } call_sprite_getFinalPalette_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA;
/* register form: generated wrapper: sprite_getFinalPalette has no typed C interface yet */
static inline call_sprite_getFinalPalette_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA call_sprite_getFinalPalette_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getFinalPalette);
    return (call_sprite_getFinalPalette_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA){ R1 };
}

typedef struct { u32 r0, r2; } call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA;
/* register form: generated wrapper: obj_getSpriteFlag10AndRenderInfoHigh_8002F3E has no typed C interface yet */
static inline call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 r0) {
    R0 = r0;
    GUEST_CALL(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E);
    return (call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA){ R0, R2 };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA call_object_getFlip_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r0, r2; } call_sprite_getMosaicScalingParameters_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA;
/* register form: generated wrapper: sprite_getMosaicScalingParameters has no typed C interface yet */
static inline call_sprite_getMosaicScalingParameters_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA call_sprite_getMosaicScalingParameters_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getMosaicScalingParameters);
    return (call_sprite_getMosaicScalingParameters_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA){ R0, R2 };
}

typedef struct { u32 r2, r3, r7; bool z, n, c, v; } call_sprite_setAlpha_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA;
/* register form: generated wrapper: sprite_setAlpha has no typed C interface yet */
static inline call_sprite_setAlpha_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA call_sprite_setAlpha_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setAlpha);
    return (call_sprite_setAlpha_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA){ R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Header flag bits touched here */
#define MIRRORED_FLAG_VISIBLE      0x02  /* copied from the related object every frame */
#define MIRRORED_FLAG_BIT2         0x04  /* dropped in one specific battle setup */

/* sprite_setFinalPalette has no generated wrapper: r1 = palette, r5 = object. */
static void set_final_palette_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 palette, u32 obj) { /* register form: calls sprite_setFinalPalette, which has no typed C interface yet (noted by the tool) */
    R1 = palette;
    R5 = obj;
    GUEST_CALL(sprite_setFinalPalette);
}

/* loc_8002F02 has no generated wrapper: applies the sprite flag 0x10 / render info
 * pair (r0, r2) to the sprite of the object in r5. */
static void apply_sprite_render_info_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 flag10, u32 render_info, u32 obj) { /* register form: calls loc_8002F02, which has no typed C interface yet (noted by the tool) */
    R0 = flag10;
    R2 = render_info;
    R5 = obj;
    GUEST_CALL(loc_8002F02);
}

/* Run the handler for the object's current action (r4 = related object, r5 = object). */
static void run_action_handler_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(u32 action, u32 handler, u32 related, u32 obj) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    R4 = related;
    R5 = obj;
    GUEST_CALL_ADDR(handler);
}

/* Make this battle object's sprite mirror its related object (visibility, color shader,
 * palette, render info, facing, mosaic/alpha), then run its current action. */
static void mirror_related_sprite_and_dispatch(u32 obj, u32 toolkit) {
    /* In battle mode 6 with battle state index 0xC, clear header flag bit 2 if set */
    if (call_GetBattleMode() == 6
            && (LD8(obj + oObjectHeader_Flags) & MIRRORED_FLAG_BIT2) != 0) {
        u32 battle_state = LD32(toolkit + oToolkit_BattleStatePtr);
        if (LD8(battle_state + oBattleState_Index_01) == 0xC) {
            u32 flags = LD8(obj + oObjectHeader_Flags);
            ST8(obj + oObjectHeader_Flags, flags & ~MIRRORED_FLAG_BIT2);
        }
    }

    /* Copy the related object's visibility */
    u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
    u32 own_flags = LD8(obj + oObjectHeader_Flags) & ~MIRRORED_FLAG_VISIBLE;
    u32 related_visible = LD8(related + oObjectHeader_Flags) & MIRRORED_FLAG_VISIBLE;
    ST8(obj + oObjectHeader_Flags, own_flags | related_visible);

    u32 shader = call_sprite_getColorShader_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(LD32(obj + oBattleObject_RelatedObject1Ptr));
    call_sprite_setColorShader_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(shader, obj);

    u32 palette = call_sprite_getFinalPalette_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(LD32(obj + oBattleObject_RelatedObject1Ptr)).r1;
    set_final_palette_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(palette, obj);

    call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA info =
        call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(LD32(obj + oBattleObject_RelatedObject1Ptr));
    apply_sprite_render_info_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(info.r0, info.r2, obj);

    /* Face the same way as the related object */
    u32 source = LD32(obj + oBattleObject_RelatedObject1Ptr);
    ST8(obj + oBattleObject_DirectionFlip, LD8(source + oBattleObject_DirectionFlip));
    u32 flip = call_object_getFlip_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(obj).r0;
    call_sprite_setFlip_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(flip, obj);

    call_sprite_getMosaicScalingParameters_result_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA mosaic =
        call_sprite_getMosaicScalingParameters_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(LD32(obj + oBattleObject_RelatedObject1Ptr));
    call_sprite_setAlpha_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(mosaic.r0, mosaic.r2, obj);

    /* CurAction is a byte offset into the handler table */
    u32 action = LD8(obj + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80BC258 + action);
    run_action_handler_battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(action, handler, related, obj);
}

/* battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(r5 = battle object, r10 = toolkit) */
Next battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(void) {
    mirror_related_sprite_and_dispatch(R5, R10);
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchPhaseAfterSpriteUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_battle_spawnOnPartnerDeath_result;
/* register form: generated wrapper: battle_spawnOnPartnerDeath has no typed C interface yet */
static inline call_battle_spawnOnPartnerDeath_result call_battle_spawnOnPartnerDeath(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_spawnOnPartnerDeath);
    return (call_battle_spawnOnPartnerDeath_result){ R0, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r5; } call_battle_tryUpdateObjectSprite_result;
/* register form: generated wrapper: battle_tryUpdateObjectSprite has no typed C interface yet */
static inline call_battle_tryUpdateObjectSprite_result call_battle_tryUpdateObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tryUpdateObjectSprite);
    return (call_battle_tryUpdateObjectSprite_result){ R0, R1, R2, R3, R5 };
}

/* Per-phase movement handler, run after the object's sprite has been updated.
 * Register form: the handler is reached through a jump table and takes the phase and its
 * own address in r0/r1; r2, r3 and r5 are as the sprite update left them. */
static void run_phase_handler_battle_objectDispatchPhaseAfterSpriteUpdate(u32 phase, u32 handler) {
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Handle a partner's death, update the battle object's sprite, then run the handler for its
 * current phase. Either of the first two steps can end the update by returning 0. */
static void dispatch_phase_after_sprite_update(u32 r1, u32 r2, u32 r3, u32 object) {
    call_battle_spawnOnPartnerDeath_result partner =
        call_battle_spawnOnPartnerDeath(r1, r2, r3, object);
    if (partner.r0 == 0)
        return;

    call_battle_tryUpdateObjectSprite_result sprite =
        call_battle_tryUpdateObjectSprite(partner.r5);
    if (sprite.r0 == 0)
        return;

    /* CurPhase is a byte offset into the table:
     * 0 = decelerating flight, 4 = decelerating slide. */
    u32 phase = LD8(sprite.r5 + oBattleObject_CurPhase);
    run_phase_handler_battle_objectDispatchPhaseAfterSpriteUpdate(phase, LD32(A_off_80BC2C0 + phase));
}

/* battle_objectDispatchPhaseAfterSpriteUpdate(r1, r2, r3, r5 = battle object) */
Next battle_objectDispatchPhaseAfterSpriteUpdate(void) {
    dispatch_phase_after_sprite_update(R1, R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── battle_objUpdateDeceleratingFlight ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_copyRelatedObjectField34 has no typed C interface yet */
static inline void call_battle_copyRelatedObjectField34_battle_objUpdateDeceleratingFlight(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_copyRelatedObjectField34);
}

typedef struct { u32 r2, r3, r5, r6; bool c, v; } call_object_setPanelsFromCoordinates_result_battle_objUpdateDeceleratingFlight;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battle_objUpdateDeceleratingFlight call_object_setPanelsFromCoordinates_battle_objUpdateDeceleratingFlight(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battle_objUpdateDeceleratingFlight){ R2, R3, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_battle_linkRelatedObjectToOwner_result;
/* register form: generated wrapper: battle_linkRelatedObjectToOwner has no typed C interface yet */
static inline call_battle_linkRelatedObjectToOwner_result call_battle_linkRelatedObjectToOwner(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_linkRelatedObjectToOwner);
    return (call_battle_linkRelatedObjectToOwner_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Halfword countdown: frames of flight left. */
#define FLIGHT_TIMER_OFFSET 0x68

/* Move a flying object horizontally, slowing it each frame (the Y velocity field
 * holds the deceleration). When the flight timer runs out, reset the related
 * object's state and switch this object to its next animation and action. */
static void update_decelerating_flight(u32 obj) {
    u32 timer = (u32)LD16(obj + FLIGHT_TIMER_OFFSET) - 1;
    ST16(obj + FLIGHT_TIMER_OFFSET, timer);

    if (timer != 0) {
        ST32(obj + oBattleObject_X,
             LD32(obj + oBattleObject_XVelocity) + LD32(obj + oBattleObject_X));
        ST32(obj + oBattleObject_XVelocity,
             LD32(obj + oBattleObject_XVelocity) - LD32(obj + oBattleObject_YVelocity));
    } else {
        call_battle_copyRelatedObjectField34_battle_objUpdateDeceleratingFlight(obj);

        ST32(LD32(obj + oBattleObject_RelatedObject1Ptr) + oBattleObject_ExtraVars, 0);
        ST32(LD32(obj + oBattleObject_RelatedObject1Ptr) + oBattleObject_ExtraVars + 0xC, 1);

        ST8(obj + oBattleObject_CurAnim, 3);
        ST8(obj + oBattleObject_CurAction, 4);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    }

    /* Refresh the panel position, then update the link to the related object.
     * The second call takes r5 as the first one leaves it. */
    call_object_setPanelsFromCoordinates_result_battle_objUpdateDeceleratingFlight panels =
        call_object_setPanelsFromCoordinates_battle_objUpdateDeceleratingFlight(obj);
    call_battle_linkRelatedObjectToOwner(panels.r5);
}

/* battle_objUpdateDeceleratingFlight(r5 = battle object) -> r5 (as left by the callees) */
Next battle_objUpdateDeceleratingFlight(void) {
    update_decelerating_flight(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectTimerExpire ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; } call_battle_tryUpdateObjectSprite_result_battle_objectTimerExpire;
/* register form: generated wrapper: battle_tryUpdateObjectSprite has no typed C interface yet */
static inline call_battle_tryUpdateObjectSprite_result_battle_objectTimerExpire call_battle_tryUpdateObjectSprite_battle_objectTimerExpire(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tryUpdateObjectSprite);
    return (call_battle_tryUpdateObjectSprite_result_battle_objectTimerExpire){ R1, R2, R3, R5 };
}

typedef struct { u32 r1; } call_sub_80E1A86_result_battle_objectTimerExpire;
/* register form: generated wrapper: sub_80E1A86 has no typed C interface yet */
static inline call_sub_80E1A86_result_battle_objectTimerExpire call_sub_80E1A86_battle_objectTimerExpire(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_80E1A86);
    return (call_sub_80E1A86_result_battle_objectTimerExpire){ R1 };
}

/* Count down a battle object's timer; when it runs out, release the object that
 * spawned it and switch this object to its destroy state. */
static void object_timer_expire(u32 object) {
    /* Keep the object's sprite updated while it waits. Later accesses use the
     * object pointer as the sprite update leaves it. */
    u32 self = call_battle_tryUpdateObjectSprite_battle_objectTimerExpire(object).r5;

    u32 remaining = LD16(self + oBattleObject_Timer) - 1;
    ST16(self + oBattleObject_Timer, remaining);
    if (remaining != 0)
        return;

    u32 ai_data = LD32(self + oBattleObject_AIDataPtr);
    call_sub_80E1A86_battle_objectTimerExpire(LD32(ai_data + oAIData_SpawnedSourceObjectPtr));

    /* One word write: sets the state and clears the action, phase and init flag. */
    ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
}

/* battle_objectTimerExpire(r5 = battle object) */
Next battle_objectTimerExpire(void) {
    object_timer_expire(R5);
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttackLaunch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setCoordinatesFromPanels_result_ai_chargeAttackLaunch;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_ai_chargeAttackLaunch call_object_setCoordinatesFromPanels_ai_chargeAttackLaunch(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_ai_chargeAttackLaunch){ R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_ai_chargeAttackLaunch;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_ai_chargeAttackLaunch call_object_getFrontDirection_ai_chargeAttackLaunch(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_ai_chargeAttackLaunch){ R0 };
}

typedef struct { u32 r0, r5, r7; } call_object_spawnA2FromSource_result;
/* register form: generated wrapper: object_spawnA2FromSource has no typed C interface yet */
static inline call_object_spawnA2FromSource_result call_object_spawnA2FromSource(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(object_spawnA2FromSource);
    return (call_object_spawnA2FromSource_result){ R0, R5, R7 };
}

typedef struct { u32 r1, r3; } call_battle_copyRelatedObjectField34_result;
/* register form: generated wrapper: battle_copyRelatedObjectField34 has no typed C interface yet */
static inline call_battle_copyRelatedObjectField34_result call_battle_copyRelatedObjectField34(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_copyRelatedObjectField34);
    return (call_battle_copyRelatedObjectField34_result){ R1, R3 };
}

/* Per-object variables of the charge attack (numeric offsets into BattleObject). */
#define oChargeAttack_TargetPanelX 0x60   /* u8 */
#define oChargeAttack_TargetPanelY 0x61   /* u8 */
#define oChargeAttack_SpeedIndex   0x64   /* u8: selects speed and lifetime table entries */
#define oChargeAttack_Timer        0x68   /* u16 */

#define CHARGE_ACTION_WAITING   4
#define CHARGE_ACTION_LAUNCHED  8
#define CHARGE_ANIM_LAUNCH      4

/* Launch a waiting charge attack toward the given panel: place it there, set its
 * velocity in the facing direction and spawn the object that accompanies it.
 * Does nothing if there is no object or it is not waiting to be launched.
 * Returns what is left in r2: 0 after a launch, else panelX unchanged. */
static u32 launch_charge_attack(u32 obj, u32 damage, u32 panelX, u32 panelY) {
    if (obj == 0 || LD8(obj + oBattleObject_CurAction) != CHARGE_ACTION_WAITING)
        return panelX;

    ST32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler, damage);
    ST8(obj + oChargeAttack_TargetPanelX, panelX);
    ST8(obj + oChargeAttack_TargetPanelY, panelY);
    ST8(obj + oBattleObject_PanelX, panelX);
    ST8(obj + oBattleObject_PanelY, panelY);
    call_object_setCoordinatesFromPanels_ai_chargeAttackLaunch(obj);
    ST8(obj + oBattleObject_CurAnim, CHARGE_ANIM_LAUNCH);

    u32 direction = call_object_getFrontDirection_ai_chargeAttackLaunch(obj).r0;
    u32 speedIndex = LD8(obj + oChargeAttack_SpeedIndex);
    u32 velocityOffset = speedIndex * 4;   /* word tables */
    ST32(obj + oBattleObject_XVelocity, LD32(A_byte_810AA3C + velocityOffset) * direction);
    ST32(obj + oBattleObject_YVelocity, LD32(A_byte_810AA54 + velocityOffset) * direction);

    u32 timerOffset = speedIndex * 2;      /* halfword table */
    u32 timer = LD16(A_byte_810AA30 + timerOffset);
    ST16(obj + oChargeAttack_Timer, timer);

    /* Spawn the accompanying object, passing the owner's HP and the attack's damage. */
    u32 relatedHp = LD16(LD32(obj + oBattleObject_RelatedObject1Ptr) + oBattleObject_HP);
    u32 attackDamage = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    u32 spawned = call_object_spawnA2FromSource(obj + 9, 4, relatedHp, timerOffset,
                                                1, obj, attackDamage).r0;
    ST32(obj + (oBattleObject_ExtraVars + 0xC), spawned);

    call_battle_copyRelatedObjectField34(obj);   /* its r3 result is left for the caller */
    ST8(obj + oBattleObject_CurAction, CHARGE_ACTION_LAUNCHED);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    return 0;
}

/* ai_chargeAttackLaunch(r0 = object, r1 = damage, r2 = panel X, r3 = panel Y)
 * r5 is preserved for the caller: the calls inside use it for the object. */
Next ai_chargeAttackLaunch(void) {
    u32 callerR5 = R5;
    R2 = launch_charge_attack(R0, R1, R2, R3);
    R5 = callerR5;
    RETURN_TO_CALLER();
}

/* ── battle_copyRelatedObjectField34 ── */
/* Offset of the three-word field copied between battle objects
 * (likely the X, Y, Z position). */
enum { BATTLE_OBJECT_FIELD34 = 0x34 };

typedef struct {
    u32 word0;
    u32 word1;
    u32 word2;
} Field34;

/* Copy the 12-byte field at 0x34 from the object's first related object into
 * the object itself, and return the copied words. */
static Field34 copy_related_object_field34(u32 object) {
    u32 related = LD32(object + oBattleObject_RelatedObject1Ptr);
    u32 source = related + BATTLE_OBJECT_FIELD34;
    u32 dest = object + BATTLE_OBJECT_FIELD34;
    Field34 field;

    field.word0 = LD32(source);
    field.word1 = LD32(source + 4);
    field.word2 = LD32(source + 8);

    ST32(dest, field.word0);
    ST32(dest + 4, field.word1);
    ST32(dest + 8, field.word2);

    return field;
}

/* battle_copyRelatedObjectField34(r5 = battle object) -> r1, r2, r3 = copied words */
Next battle_copyRelatedObjectField34(void) {
    Field34 field = copy_related_object_field34(R5);
    R1 = field.word0;
    R2 = field.word1;
    R3 = field.word2;
    RETURN_TO_CALLER();
}

/* ── battle_linkRelatedObjectToOwner ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isPaused_result_battle_linkRelatedObjectToOwner;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battle_linkRelatedObjectToOwner call_battle_isPaused_battle_linkRelatedObjectToOwner(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battle_linkRelatedObjectToOwner){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_801DCCC_result;
/* register form: generated wrapper: sub_801DCCC has no typed C interface yet */
static inline call_sub_801DCCC_result call_sub_801DCCC(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sub_801DCCC);
    return (call_sub_801DCCC_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* HP-collision object flags that stop the owner from being updated */
#define LINK_BLOCKING_OBJECT_FLAGS 0x110C00

typedef struct {
    u32 r0, r1, r3;
    u32 object;           /* the calling object, handed back in r5 */
    u32 nz_value;         /* a value with the final N and Z flags */
    u32 cmp_lhs, cmp_rhs; /* a comparison with the final C and V flags */
} LinkOwnerResult;

/* A value whose N/Z flags are the given ones. */
static u32 value_with_nz(bool n, bool z) {
    if (n)
        return 0x80000000u;
    return z ? 0 : 1;
}

/* Pick CMP operands that produce the given C and V flags. */
static void set_compare_for_cv(LinkOwnerResult *result, bool c, bool v) {
    if (c) {
        result->cmp_lhs = v ? 0x80000000u : 0;
        result->cmp_rhs = v ? 1 : 0;
    } else {
        result->cmp_lhs = v ? 0x7FFFFFFFu : 0;
        result->cmp_rhs = v ? 0xFFFFFFFFu : 1;
    }
}

/* Unless the battle is paused, pass the horizontal distance between this object and
 * its related (owner) object to sub_801DCCC, running it on the owner. Nothing happens
 * if the owner has no HP left or has one of the blocking collision flags. */
static LinkOwnerResult link_related_object_to_owner(u32 object, u32 entry_r3,
                                                    bool entry_c, bool entry_v) {
    LinkOwnerResult result;
    result.object = object;

    call_battle_isPaused_result_battle_linkRelatedObjectToOwner paused = call_battle_isPaused_battle_linkRelatedObjectToOwner();
    if (!paused.z) {
        result.r0 = paused.r0;
        result.r1 = paused.r1;
        result.r3 = entry_r3;
        result.nz_value = value_with_nz(paused.n, paused.z);
        set_compare_for_cv(&result, entry_c, entry_v);
        return result;
    }

    u32 owner = LD32(object + oBattleObject_RelatedObject1Ptr);
    u32 owner_hp = LD16(owner + oBattleObject_HP);
    result.r3 = owner;

    /* comparing the HP with 0 leaves C set and V clear for both early exits below */
    set_compare_for_cv(&result, true, false);

    if (owner_hp == 0) {
        result.r0 = owner_hp;
        result.r1 = paused.r1;
        result.nz_value = owner_hp;
        return result;
    }

    u32 collision = LD32(owner + oBattleObject_CollisionDataPtr);
    u32 object_flags = LD32(collision + oCollisionData_ObjectFlags1);
    if (object_flags & LINK_BLOCKING_OBJECT_FLAGS) {
        result.r0 = object_flags;
        result.r1 = LINK_BLOCKING_OBJECT_FLAGS;
        result.nz_value = object_flags & LINK_BLOCKING_OBJECT_FLAGS;
        return result;
    }

    /* whole-pixel part of the 16.16 X difference */
    u32 owner_x = LD32(owner + oBattleObject_X);
    u32 object_x = LD32(object + oBattleObject_X);
    u32 distance_x = (object_x - owner_x) >> 16;

    call_sub_801DCCC_result update = call_sub_801DCCC(distance_x, 0, owner);
    result.r0 = update.r0;
    result.r1 = update.r1;
    result.r3 = update.r3;
    result.nz_value = value_with_nz(update.n, update.z);
    set_compare_for_cv(&result, update.c, update.v);
    return result;
}

/* battle_linkRelatedObjectToOwner(r5 = battle object) */
Next battle_linkRelatedObjectToOwner(void) {
    LinkOwnerResult result = link_related_object_to_owner(R5, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    R1 = result.r1;
    R3 = result.r3;
    R5 = result.object;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── t1_0x1b_80BC650 ── */
/* Battle object template t1_0x1b state dispatcher (0x080BC650).
 *
 * The object's CurState byte selects one of three handlers from the jump
 * table off_80BC664 (the stored values are already word offsets):
 *   0 -> battleObject_beastSpecial_init_80BC670, 4 -> battleObject_beastChangeLeapUpdate_80BC78C, 8 -> object_freeMemory.
 * The handler runs with the same r2/r5/r10 arguments this function received
 * and produces its results in r5 and r8-r12. The caller's lr is only saved
 * for the return (push {lr}/pop {pc}); the handler itself is called with the
 * return address, so the incoming lr is never read. */

typedef struct {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
} ObjectStateResult;

/* register form: the handler address is taken from the object's jump table,
 * so no typed wrapper covers it; the call must go through the guest
 * registers and the results are read back from r5/r8-r12 after the call. */
static ObjectStateResult run_state_handler_t1_0x1b_80BC650(u32 handler, u32 arg2, u32 object, u32 arg10)
{
    R2 = arg2;
    R5 = object;
    R10 = arg10;
    GUEST_CALL_ADDR(handler);

    ObjectStateResult result = { R5, R8, R9, R10, R11, R12 };
    return result;
}

static ObjectStateResult object_state_dispatch(u32 arg2, u32 object, u32 arg10)
{
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80BC664 + state); /* table is byte-indexed */
    return run_state_handler_t1_0x1b_80BC650(handler, arg2, object, arg10);
}

Next t1_0x1b_80BC650(void) {
    ObjectStateResult result = object_state_dispatch(R2, R5, R10);
    R5 = result.r5;
    R8 = result.r8;
    R9 = result.r9;
    R10 = result.r10;
    R11 = result.r11;
    R12 = result.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpecial_init_80BC670 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_chip_class_lookup_800FC9E_result;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result call_chip_class_lookup_800FC9E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result){ R1, R2 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_beastSpecial_init_80BC670;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_beastSpecial_init_80BC670 call_sprite_load_battleObject_beastSpecial_init_80BC670(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_beastSpecial_init_80BC670){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_beastSpecial_init_80BC670;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_beastSpecial_init_80BC670 call_sprite_loadAnimationData_battleObject_beastSpecial_init_80BC670(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_beastSpecial_init_80BC670){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_removeShadow has no typed C interface yet */
static inline void call_sprite_removeShadow_battleObject_beastSpecial_init_80BC670(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_removeShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_beastSpecial_init_80BC670(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battleObject_beastSpecial_init_80BC670;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battleObject_beastSpecial_init_80BC670 call_sprite_setPalette_battleObject_beastSpecial_init_80BC670(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battleObject_beastSpecial_init_80BC670){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_beastSpecial_init_80BC670;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_beastSpecial_init_80BC670 call_object_getFlip_battleObject_beastSpecial_init_80BC670(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_beastSpecial_init_80BC670){ R0 };
}

typedef struct { u32 r2, r3; } call_sprite_setFlip_result_battleObject_beastSpecial_init_80BC670;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_beastSpecial_init_80BC670 call_sprite_setFlip_battleObject_beastSpecial_init_80BC670(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_beastSpecial_init_80BC670){ R2, R3 };
}

typedef struct { u32 r2; } call_object_setCoordinatesFromPanels_result_battleObject_beastSpecial_init_80BC670;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battleObject_beastSpecial_init_80BC670 call_object_setCoordinatesFromPanels_battleObject_beastSpecial_init_80BC670(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battleObject_beastSpecial_init_80BC670){ R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_beastSpecial_init_80BC670;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_beastSpecial_init_80BC670 call_object_getFrontDirection_battleObject_beastSpecial_init_80BC670(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_beastSpecial_init_80BC670){ R0 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_objectNameIdToPopupHandler_8010DD0_result;
/* register form: generated wrapper: battle_objectNameIdToPopupHandler_8010DD0 has no typed C interface yet */
static inline call_battle_objectNameIdToPopupHandler_8010DD0_result call_battle_objectNameIdToPopupHandler_8010DD0(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_objectNameIdToPopupHandler_8010DD0);
    return (call_battle_objectNameIdToPopupHandler_8010DD0_result){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_forceWhitePalette_result;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result call_sprite_forceWhitePalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: GBA BIOS SVC 6 (Random) has no generated wrapper */
static u32 bios_random(u32 max, u32 range) {
    R0 = max;
    R1 = range;
    swi_call(6);
    return R0;
}

/* Initialize a beast-special chip popup: loads sprite/animation data, computes
 * screen position with a random X jitter and a Y/Z pop-in lift, creates the
 * associated text popup, and sets CUR_STATE_UPDATE so the state machine advances. */
static void init_chip_popup_sprite(u32 obj) {
    /* Sprite name table ID: chip-class index + 0x1A0 */
    u8 param1 = LD8(obj + oBattleObject_Param1);
    ST16(obj + oBattleObject_NameID, (u16)(param1 + 0x1A0));

    /* Look up sprite class for this chip index */
    call_chip_class_lookup_800FC9E_result cls =
        call_chip_class_lookup_800FC9E(param1, 0);

    /* Load sprite tiles, animation frames, remove shadow */
    call_sprite_load_battleObject_beastSpecial_init_80BC670(0x80, cls.r1, cls.r2, obj);
    call_sprite_loadAnimationData_battleObject_beastSpecial_init_80BC670(obj);
    call_sprite_removeShadow_battleObject_beastSpecial_init_80BC670(obj);

    /* Mark object active (bit 1 of header flags), reset animation index */
    ST8(obj + oObjectHeader_Flags,
        (u8)(LD8(obj + oObjectHeader_Flags) | 0x2));
    ST8(obj + oBattleObject_CurAnim, 0);
    ST8(obj + oBattleObject_CurAnimCopy, 0);

    /* Apply animation 0, reload frames, set palette 4 */
    call_sprite_setAnimation_battleObject_beastSpecial_init_80BC670(0, obj);
    call_sprite_loadAnimationData_battleObject_beastSpecial_init_80BC670(obj);
    call_sprite_setPalette_battleObject_beastSpecial_init_80BC670(4, obj);

    /* Copy facing from parent */
    call_sprite_setFlip_result_battleObject_beastSpecial_init_80BC670 flipRes =
        call_sprite_setFlip_battleObject_beastSpecial_init_80BC670(call_object_getFlip_battleObject_beastSpecial_init_80BC670(obj).r0, obj);

    /* Clear anchor field at +0x68 */
    ST32(obj + 0x68, 0xFFFFFFFF);

    /* BIOS Random(0x280000, panelCol) → ExtraVars+4 */
    u16 panelCol = LD16(obj + 0x62);
    u32 rnd = bios_random(0x280000, panelCol);
    ST32(obj + oBattleObject_ExtraVars + 4, rnd);

    /* Anchor to panel, then add random X offset: X += rnd * panelCol * frontDir */
    call_object_setCoordinatesFromPanels_battleObject_beastSpecial_init_80BC670(obj);
    u32 frontDir = call_object_getFrontDirection_battleObject_beastSpecial_init_80BC670(obj).r0;
    ST32(obj + oBattleObject_X,
         LD32(obj + oBattleObject_X) + rnd * panelCol * frontDir);

    /* Y/Z pop-in lift: (4 - panelY) * 0x180000 */
    u32 lift = (4 - LD8(obj + oBattleObject_PanelY)) * 0x180000;
    ST32(obj + oBattleObject_Y, LD32(obj + oBattleObject_Y) + lift);
    ST32(obj + oBattleObject_Z, lift);
    ST32(obj + oBattleObject_ExtraVars + 0xC, lift);

    /* Z bias from per-chip table at byte_80BC758 */
    u32 zBias = LD32(A_byte_80BC758 + ((u32)param1 << 2));
    ST32(obj + oBattleObject_ExtraVars + 0x10, zBias);
    ST32(obj + oBattleObject_Z, LD32(obj + oBattleObject_Z) + zBias);

    /* Create popup text object; set its ExtraVars[0] = 1 for chip class 6 */
    call_battle_objectNameIdToPopupHandler_8010DD0_result popupRes =
        call_battle_objectNameIdToPopupHandler_8010DD0(flipRes.r3, obj);
    obj = popupRes.r5;
    if (LD8(obj + oBattleObject_Param1) == 6)
        ST32(popupRes.r0 + oBattleObject_ExtraVars, 1);

    /* Force white palette, clear ExtraVars+0x14, advance state machine */
    call_sprite_forceWhitePalette(obj);
    ST32(obj + oBattleObject_ExtraVars + 0x14, 0);
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
}

/* battleObject_beastSpecial_init_80BC670(r5 = obj, lr) -> r5 r8 r9 r10 r11 r12 */
Next battleObject_beastSpecial_init_80BC670(void) {
    init_chip_popup_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastChangeLeapUpdate_80BC78C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_sprite_forceWhitePalette_result_battleObject_beastChangeLeapUpdate_80BC78C;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battleObject_beastChangeLeapUpdate_80BC78C call_sprite_forceWhitePalette_battleObject_beastChangeLeapUpdate_80BC78C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battleObject_beastChangeLeapUpdate_80BC78C){ R2, R3 };
}

typedef struct { u32 r3; } call_sprite_clearFinalPalette_result;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result call_sprite_clearFinalPalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result){ R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_beastChangeLeapUpdate_80BC78C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_beastChangeLeapUpdate_80BC78C call_PlaySoundEffect_battleObject_beastChangeLeapUpdate_80BC78C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_beastChangeLeapUpdate_80BC78C){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2; } call_object_setCoordinatesFromPanels_result_battleObject_beastChangeLeapUpdate_80BC78C;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battleObject_beastChangeLeapUpdate_80BC78C call_object_setCoordinatesFromPanels_battleObject_beastChangeLeapUpdate_80BC78C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battleObject_beastChangeLeapUpdate_80BC78C){ R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_beastChangeLeapUpdate_80BC78C;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_beastChangeLeapUpdate_80BC78C call_object_getFrontDirection_battleObject_beastChangeLeapUpdate_80BC78C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_beastChangeLeapUpdate_80BC78C){ R0 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_updateSprite_result_battleObject_beastChangeLeapUpdate_80BC78C;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_battleObject_beastChangeLeapUpdate_80BC78C call_object_updateSprite_battleObject_beastChangeLeapUpdate_80BC78C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_battleObject_beastChangeLeapUpdate_80BC78C){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_getObjectNameID_8011020_result;
/* register form: generated wrapper: battle_getObjectNameID_8011020 has no typed C interface yet */
static inline call_battle_getObjectNameID_8011020_result call_battle_getObjectNameID_8011020(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getObjectNameID_8011020);
    return (call_battle_getObjectNameID_8011020_result){ R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_beastChangeLeapUpdate_80BC78C;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_beastChangeLeapUpdate_80BC78C call_object_getCoordinatesForPanels_battleObject_beastChangeLeapUpdate_80BC78C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_beastChangeLeapUpdate_80BC78C){ R0, R1 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battleObject_beastChangeLeapUpdate_80BC78C;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_beastChangeLeapUpdate_80BC78C call_spawn_t1_0x0_EffectObject_battleObject_beastChangeLeapUpdate_80BC78C(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_beastChangeLeapUpdate_80BC78C){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battleObject_beastChangeLeapUpdate_80BC78C;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battleObject_beastChangeLeapUpdate_80BC78C call_object_freeMemory_battleObject_beastChangeLeapUpdate_80BC78C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battleObject_beastChangeLeapUpdate_80BC78C){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Extra-var slots of the Beast Change leap object */
#define LEAP_SOUND_PLAYED   (oBattleObject_ExtraVars + 0x14)  /* nonzero once the jump sound has played */
#define LEAP_STEP_X         (oBattleObject_ExtraVars + 0x4)
#define LEAP_STEP_Y         (oBattleObject_ExtraVars + 0xC)
#define LEAP_Z_OFFSET       (oBattleObject_ExtraVars + 0x10)
#define LEAP_HOPS_LEFT      0x62                              /* u16: hops still to do */
#define LEAP_ZIGZAG_SIGN    0x68                              /* s32: flips +/- every hop */

#define SE_BEAST_LEAP       0x8C

/* Leap update: flash white, wait, then zig-zag hop forward a fixed number of
 * times; when out of hops spawn a landing effect and free the object.
 * `r2_in` is the entry r2, which PlaySoundEffect receives unchanged unless the
 * white-palette call replaced it. */
static void beast_change_leap_update(u32 obj, u32 r2_in) {
    u32 sound_r2 = r2_in;

    if (LD8(obj + oBattleObject_CurAction) == 0) {
        /* Phase 0: flash white until the timer runs out */
        sound_r2 = call_sprite_forceWhitePalette_battleObject_beastChangeLeapUpdate_80BC78C(obj).r2;
        u32 timer = LD16(obj + oBattleObject_Timer) - 1;
        ST16(obj + oBattleObject_Timer, timer);
        if (timer != 0) {
            call_object_updateSprite_battleObject_beastChangeLeapUpdate_80BC78C(obj);
            return;
        }
        call_sprite_clearFinalPalette(obj);
        ST16(obj + oBattleObject_Timer, 10);
        ST8(obj + oBattleObject_CurAction, 1);
    }

    /* Phase 1: wait between hops */
    u32 timer = LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);
    if (timer != 0) {
        call_object_updateSprite_battleObject_beastChangeLeapUpdate_80BC78C(obj);
        return;
    }

    if (LD32(obj + LEAP_SOUND_PLAYED) == 0) {
        ST32(obj + LEAP_SOUND_PLAYED, 1);
        call_PlaySoundEffect_battleObject_beastChangeLeapUpdate_80BC78C(SE_BEAST_LEAP, sound_r2);
    }

    s32 hops_left = (s32)LD16(obj + LEAP_HOPS_LEFT) - 1;
    ST16(obj + LEAP_HOPS_LEFT, hops_left);

    if (hops_left > 0) {
        /* Next hop: snap to panel, then offset diagonally in a zig-zag */
        ST16(obj + oBattleObject_Timer, 2);
        call_object_setCoordinatesFromPanels_battleObject_beastChangeLeapUpdate_80BC78C(obj);
        u32 facing = call_object_getFrontDirection_battleObject_beastChangeLeapUpdate_80BC78C(obj).r0;

        u32 sign = LD32(obj + LEAP_ZIGZAG_SIGN);
        u32 dx = sign * LD32(obj + LEAP_STEP_X) * LD16(obj + LEAP_HOPS_LEFT) * facing;
        ST32(obj + oBattleObject_X, dx + LD32(obj + oBattleObject_X));

        u32 step_y = LD32(obj + LEAP_STEP_Y);
        ST32(obj + oBattleObject_Y, LD32(obj + oBattleObject_Y) + step_y);
        ST32(obj + oBattleObject_Z, step_y);
        ST32(obj + oBattleObject_Z, LD32(obj + LEAP_Z_OFFSET) + LD32(obj + oBattleObject_Z));

        ST32(obj + LEAP_ZIGZAG_SIGN, 0u - LD32(obj + LEAP_ZIGZAG_SIGN));

        call_object_updateSprite_battleObject_beastChangeLeapUpdate_80BC78C(obj);
        return;
    }

    /* Out of hops: landing effect at the current panel, then free self */
    obj = call_battle_getObjectNameID_8011020(obj).r5;
    call_object_getCoordinatesForPanels_result_battleObject_beastChangeLeapUpdate_80BC78C pos =
        call_object_getCoordinatesForPanels_battleObject_beastChangeLeapUpdate_80BC78C(LD8(obj + oBattleObject_PanelX),
                                            LD8(obj + oBattleObject_PanelY));
    u32 effect = call_spawn_t1_0x0_EffectObject_battleObject_beastChangeLeapUpdate_80BC78C(pos.r0, pos.r1, 0x10 << 16, 3).r0;
    ST8(effect + oObjectHeader_Flags, LD8(effect + oObjectHeader_Flags) | 4);
    call_object_freeMemory_battleObject_beastChangeLeapUpdate_80BC78C(obj);
}

/* battleObject_beastChangeLeapUpdate_80BC78C(r5 = object, r2 passed on to PlaySoundEffect).
 * The original pushes/pops r4, r6, r7; callees clobber them, so restore them here. */
Next battleObject_beastChangeLeapUpdate_80BC78C(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    beast_change_leap_update(R5, R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType1b ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType1_result_battle_spawnLinkedType1b;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result_battle_spawnLinkedType1b call_object_spawnType1_battle_spawnLinkedType1b(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result_battle_spawnLinkedType1b){ R4, R5, R6, R7 };
}

#define LINKED_TYPE1B_OBJECT_ID  0x1B
#define OBJECT_TIMER_START       6
#define OBJECT_FLAGS_LINKED_battle_spawnLinkedType1b      0x14
#define OBJECT_FIELD_62          0x62

/* Spawn a type-0x1B object linked to a parent object.
 * If the spawn fails (no object returned), nothing else happens.
 * Otherwise the new object gets the panel position, a value at +0x62, the
 * parent's alliance/direction-flip, a pointer to the parent, a 6-frame timer
 * and two extra header flags set.
 * Returns the parent pointer unchanged (the original restores r5 after the spawn). */
static u32 spawn_linked_type1b(u32 panel_x, u32 panel_y, u32 spawn_arg2, u32 value62,
                               u32 spawn_arg4, u32 parent) {
    call_object_spawnType1_result_battle_spawnLinkedType1b spawn =
        call_object_spawnType1_battle_spawnLinkedType1b(LINKED_TYPE1B_OBJECT_ID, panel_y, spawn_arg2, value62, spawn_arg4);
    u32 obj = spawn.r5;

    if (obj == 0)
        return parent;

    ST8(obj + oBattleObject_PanelX, panel_x);
    ST8(obj + oBattleObject_PanelY, panel_y);
    ST16(obj + OBJECT_FIELD_62, value62);
    ST16(obj + oBattleObject_AllianceAndDirectionFlip,
         LD16(parent + oBattleObject_AllianceAndDirectionFlip));
    ST32(obj + oBattleObject_RelatedObject1Ptr, parent);
    ST16(obj + oBattleObject_Timer, OBJECT_TIMER_START);
    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | OBJECT_FLAGS_LINKED_battle_spawnLinkedType1b);
    return parent;
}

/* battle_spawnLinkedType1b(r0 = panel X, r1 = panel Y, r2, r3, r4, r5 = parent object) -> r5 (r7 from spawn)
 * r3 is preserved: the original pushes and pops it around the spawn call. */
Next battle_spawnLinkedType1b(void) {
    u32 saved_r3 = R3;
    R5 = spawn_linked_type1b(R0, R1, R2, R3, R4, R5);
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── UpdateBattleObjectSpriteIfStatusPermits ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_battle_isPaused_result_UpdateBattleObjectSpriteIfStatusPermits;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_UpdateBattleObjectSpriteIfStatusPermits call_battle_isPaused_UpdateBattleObjectSpriteIfStatusPermits(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_UpdateBattleObjectSpriteIfStatusPermits){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result_UpdateBattleObjectSpriteIfStatusPermits;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_UpdateBattleObjectSpriteIfStatusPermits call_battle_isTimeStop_UpdateBattleObjectSpriteIfStatusPermits(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_UpdateBattleObjectSpriteIfStatusPermits){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3; } call_UpdateBattleObjectSprite_result;
/* register form: generated wrapper: UpdateBattleObjectSprite has no typed C interface yet */
static inline call_UpdateBattleObjectSprite_result call_UpdateBattleObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(UpdateBattleObjectSprite);
    return (call_UpdateBattleObjectSprite_result){ R1, R2, R3 };
}

/* Status effects on the related object that freeze this object's sprite in place. */
#define SPRITE_HOLD_STATUS_FLAGS \
    (OBJECT_FLAGS_BUBBLED | OBJECT_FLAGS_DRAG | OBJECT_FLAGS_FROZEN | \
     OBJECT_FLAGS_PARALYZED | OBJECT_FLAGS_FLINCHING)

/* Advance the object's sprite, unless the battle is paused, the related object
 * is held by a status effect, or time is stopped.
 * Returns 1 if the sprite was updated, 0 otherwise. */
static u32 update_sprite_if_status_permits(u32 object) {
    if (!call_battle_isPaused_UpdateBattleObjectSpriteIfStatusPermits().z)
        return 0;

    u32 related = LD32(object + oBattleObject_RelatedObject1Ptr);
    u32 collision = LD32(related + oBattleObject_CollisionDataPtr);
    if (LD32(collision + oCollisionData_ObjectFlags1) & SPRITE_HOLD_STATUS_FLAGS)
        return 0;

    if (!call_battle_isTimeStop_UpdateBattleObjectSpriteIfStatusPermits().z)
        return 0;

    call_UpdateBattleObjectSprite(object);
    return 1;
}

/* UpdateBattleObjectSpriteIfStatusPermits(r5 = battle object) -> r0 = updated; r5 unchanged */
Next UpdateBattleObjectSpriteIfStatusPermits(void) {
    R0 = update_sprite_if_status_permits(R5);
    RETURN_TO_CALLER();
}

/* ── GetRelatedObject1HP ── */
/* HP of the battle object linked as this object's first related object. */
static u32 related_object1_hp(u32 object) {
    u32 related = LD32(object + oBattleObject_RelatedObject1Ptr);
    return LD16(related + oBattleObject_HP);
}

/* GetRelatedObject1HP(r5 = battle object) -> r0 = related object's HP */
Next GetRelatedObject1HP(void) {
    R0 = related_object1_hp(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initAttachedEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initAttachedEffect;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initAttachedEffect call_sprite_load_battle_initAttachedEffect(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initAttachedEffect){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initAttachedEffect;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initAttachedEffect call_sprite_loadAnimationData_battle_initAttachedEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initAttachedEffect){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_battle_initAttachedEffect;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battle_initAttachedEffect call_sprite_noShadow_battle_initAttachedEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battle_initAttachedEffect){ R1 };
}

/* register form: generated wrapper: sprite_getPalette has no typed C interface yet */
static inline u32 call_sprite_getPalette_battle_initAttachedEffect(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getPalette);
    return R0;
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battle_initAttachedEffect(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_initAttachedEffect(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r5; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R5 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_syncSpriteStateFromRelated_result;
/* register form: generated wrapper: battle_syncSpriteStateFromRelated has no typed C interface yet */
static inline call_battle_syncSpriteStateFromRelated_result call_battle_syncSpriteStateFromRelated(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_syncSpriteStateFromRelated);
    return (call_battle_syncSpriteStateFromRelated_result){ R5, R8, R9, R10, R11, R12 };
}

/* Initialize an effect object attached to its related object: load its sprite,
 * borrow the parent's palette, place it just off the parent's position, start
 * animation 5 and move to the update state. */
static void init_attached_effect(u32 effect) {
    effect = call_sprite_load_battle_initAttachedEffect(0x80, 4, 0x13, effect).r5;
    effect = call_sprite_loadAnimationData_battle_initAttachedEffect(effect).r5;
    call_sprite_noShadow_battle_initAttachedEffect(effect);

    /* use the same palette as the parent's sprite */
    u32 palette = call_sprite_getPalette_battle_initAttachedEffect(LD32(effect + oBattleObject_RelatedObject1Ptr));
    call_sprite_setPalette_battle_initAttachedEffect(palette, effect);

    /* position relative to the parent: Y + 2, Z + 0x18 */
    u32 parent = LD32(effect + oBattleObject_RelatedObject1Ptr);
    ST32(effect + oBattleObject_X, LD32(parent + oBattleObject_X));
    ST16(effect + oBattleObject_Y16, LD16(parent + oBattleObject_Y16) + 2);
    ST16(effect + oBattleObject_Z16, LD16(parent + oBattleObject_Z16) + 0x18);

    /* the halfword store sets both CurAnim and CurAnimCopy */
    ST16(effect + oBattleObject_CurAnimAndCurAnimCopy, 5);
    call_sprite_setAnimation_battle_initAttachedEffect(5, effect);
    effect = call_sprite_loadAnimationData_battle_initAttachedEffect(effect).r5;
    effect = call_sprite_update(effect).r5;

    ST32(effect + oBattleObject_ExtraVars, 0);
    ST32(effect + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);

    /* leaves r5 and r8-r12 as the caller expects them */
    call_battle_syncSpriteStateFromRelated(effect);
}

/* battle_initAttachedEffect(r5 = effect object) */
Next battle_initAttachedEffect(void) {
    init_attached_effect(R5);
    RETURN_TO_CALLER();
}

/* ── battle_naviSpritePhaseUpdate ── */
/* Call a navi phase handler through its code address. The handler works on the
 * battle object already in r5; r0 and r1 hold the table offset and the handler
 * address, as at the original call site. */
static void call_navi_phase_handler(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of a navi's action. CurPhase is a byte offset into the
 * handler table: attack the panel in front, wait out the delay, then swap the
 * related actor. */
static void update_navi_sprite_phase(u32 object) {
    u32 phase = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80BCC20 + phase);

    call_navi_phase_handler(phase, handler);
}

/* battle_naviSpritePhaseUpdate(r5 = battle object); results are the phase handler's */
Next battle_naviSpritePhaseUpdate(void) {
    update_navi_sprite_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_phaseAttackPanelInFront ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_phaseAttackPanelInFront;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_phaseAttackPanelInFront call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_phaseAttackPanelInFront(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_phaseAttackPanelInFront){ R1, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_phaseAttackPanelInFront;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_phaseAttackPanelInFront call_object_getFrontDirection_battle_phaseAttackPanelInFront(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_phaseAttackPanelInFront){ R0 };
}

typedef struct { u32 r2, r3, r5; } call_sub_80DAB9C_result;
/* register form: generated wrapper: sub_80DAB9C has no typed C interface yet */
static inline call_sub_80DAB9C_result call_sub_80DAB9C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80DAB9C);
    return (call_sub_80DAB9C_result){ R2, R3, R5 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_battle_phaseAttackPanelInFront;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_phaseAttackPanelInFront call_PlaySoundEffect_battle_phaseAttackPanelInFront(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_phaseAttackPanelInFront){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frames spent in the wind-up before the panel in front is struck. */
#define ATTACK_PANEL_WINDUP_FRAMES 0xA
#define ATTACK_PANEL_SOUND_EFFECT  0x180

typedef struct {
    u32 r0;           /* timer while winding up, else the new phase value */
    u32 r1;
    u32 nzValue;      /* value that gives the final N and Z flags */
    u32 cmpLeft;      /* a compare of these two gives the final C and V flags */
    u32 cmpRight;
} AttackPanelResult;

/* Pick operands whose compare yields the requested carry and overflow flags. */
static void operands_for_carry_overflow_battle_phaseAttackPanelInFront(bool carry, bool overflow, AttackPanelResult *result) {
    if (overflow) {
        result->cmpLeft = carry ? 0x80000000u : 0x7FFFFFFFu;
        result->cmpRight = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result->cmpLeft = 0;
        result->cmpRight = carry ? 0u : 1u;
    }
}

/* Attack phase: spawn the temporary attack object, wait out the wind-up,
 * then hit the panel in front of the object and end the phase. */
static AttackPanelResult attack_panel_in_front(u32 r1, u32 r2, u32 r3, u32 obj) {
    AttackPanelResult result;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST8(obj + oBattleObject_CurAnim, 0xA);
        r1 = call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_phaseAttackPanelInFront(0xA, r1, r2, r3, 0x10018, obj,
                                                        obj + 0x64).r1;
        ST16(obj + oBattleObject_Timer, 0);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    u32 timer = LD16(obj + oBattleObject_Timer) + 1;
    ST16(obj + oBattleObject_Timer, timer);
    if ((s32)timer < ATTACK_PANEL_WINDUP_FRAMES) {
        result.r0 = timer;
        result.r1 = r1;
        result.nzValue = timer - ATTACK_PANEL_WINDUP_FRAMES;
        result.cmpLeft = timer;
        result.cmpRight = ATTACK_PANEL_WINDUP_FRAMES;
        return result;
    }

    u32 targetX = call_object_getFrontDirection_battle_phaseAttackPanelInFront(obj).r0 + LD8(obj + oBattleObject_PanelX);
    u32 targetY = LD8(obj + oBattleObject_PanelY);
    u32 element = LD8(obj + oBattleObject_Element);
    u32 damage = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    call_sub_80DAB9C_result hit = call_sub_80DAB9C(targetX, targetY, element, 0, 0xFF, obj,
                                                   damage, obj + oBattleObject_Param4);

    /* Count this strike in the data the object's extra variables point to. */
    u32 counterData = LD32(obj + (oBattleObject_ExtraVars + 4));
    u32 strikeCount = LD8(counterData + 0x10) + 1;
    ST8(counterData + 0x10, strikeCount);

    call_PlaySoundEffect_result_battle_phaseAttackPanelInFront sound = call_PlaySoundEffect_battle_phaseAttackPanelInFront(ATTACK_PANEL_SOUND_EFFECT, hit.r2);

    /* Next phase, not yet initialized. */
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 4);

    result.r0 = 4;
    result.r1 = strikeCount;
    result.nzValue = 4;
    operands_for_carry_overflow_battle_phaseAttackPanelInFront(sound.c, sound.v, &result);
    return result;
}

/* battle_phaseAttackPanelInFront(r5 = battle object; r1-r3 passed on to the spawn)
 * r4, r6 and r7 are handed back as they came in. */
Next battle_phaseAttackPanelInFront(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    AttackPanelResult result = attack_panel_in_front(R1, R2, R3, R5);
    R0 = result.r0, R1 = result.r1;
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    SET_FLAGS_CMP(result.cmpLeft, result.cmpRight);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_delayedSwapRelatedActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool v; } call_unpackVerActorTyAndAIIdx_800F29C_result_battle_delayedSwapRelatedActor;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_delayedSwapRelatedActor call_unpackVerActorTyAndAIIdx_800F29C_battle_delayedSwapRelatedActor(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_delayedSwapRelatedActor){ R0, R1, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_runObjectTeardownByNameID_result_battle_delayedSwapRelatedActor;
/* register form: generated wrapper: battle_runObjectTeardownByNameID has no typed C interface yet */
static inline call_battle_runObjectTeardownByNameID_result_battle_delayedSwapRelatedActor call_battle_runObjectTeardownByNameID_battle_delayedSwapRelatedActor(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_runObjectTeardownByNameID);
    return (call_battle_runObjectTeardownByNameID_result_battle_delayedSwapRelatedActor){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_resetObjectPhaseCounter_80B8E58 has no typed C interface yet */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_battle_delayedSwapRelatedActor(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_resetObjectPhaseCounter_80B8E58);
}

typedef struct { u32 r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_killObjectWithDependents_result_battle_delayedSwapRelatedActor;
/* register form: generated wrapper: battle_killObjectWithDependents has no typed C interface yet */
static inline call_battle_killObjectWithDependents_result_battle_delayedSwapRelatedActor call_battle_killObjectWithDependents_battle_delayedSwapRelatedActor(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_killObjectWithDependents);
    return (call_battle_killObjectWithDependents_result_battle_delayedSwapRelatedActor){ R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* What the adapter needs to leave behind: r0, r1 and the final flags. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;          /* N and Z are those of this value */
    u32 addendA, addendB; /* adding these gives the final C and V */
} DelayedSwapResult;

/* Pick two addends whose sum produces the wanted carry and overflow flags. */
static void encode_carry_overflow_battle_delayedSwapRelatedActor(DelayedSwapResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->addendA = 0x80000000;
        result->addendB = 0x80000000;
    } else if (carry) {
        result->addendA = 0xFFFFFFFF;
        result->addendB = 1;
    } else if (overflow) {
        result->addendA = 0x7FFFFFFF;
        result->addendB = 1;
    } else {
        result->addendA = 0;
        result->addendB = 0;
    }
}

/* Wait 30 frames, then tear down the related actor, kill it along with its
 * dependents and move this object to its destroy state. */
static DelayedSwapResult delayed_swap_related_actor(u32 self, u32 r1) {
    DelayedSwapResult result;

    /* first frame: start the delay */
    if (LD8(self + oBattleObject_PhaseInitialized) == 0) {
        ST16(self + oBattleObject_Timer, 30);
        ST8(self + oBattleObject_PhaseInitialized, 4);
    }

    u32 timer = LD16(self + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(self + oBattleObject_Timer, remaining);
    if (timer >= 1) {
        /* still waiting; flags are those of the countdown subtraction */
        result.r0 = remaining;
        result.r1 = r1;
        result.nzValue = remaining;
        encode_carry_overflow_battle_delayedSwapRelatedActor(&result, true, false);
        return result;
    }

    u32 related = LD32(self + oBattleObject_RelatedObject1Ptr);
    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_delayedSwapRelatedActor actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_delayedSwapRelatedActor(LD16(related + oBattleObject_NameID));
    call_battle_runObjectTeardownByNameID_battle_delayedSwapRelatedActor(actor.r0, actor.r1, self);
    call_battle_resetObjectPhaseCounter_80B8E58_battle_delayedSwapRelatedActor(LD32(self + (oBattleObject_ExtraVars + 4)));

    ST8(self + oObjectHeader_Flags, LD8(self + oObjectHeader_Flags) & ~2u);
    ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);

    call_battle_killObjectWithDependents_result_battle_delayedSwapRelatedActor killed =
        call_battle_killObjectWithDependents_battle_delayedSwapRelatedActor(LD32(self + oBattleObject_RelatedObject1Ptr));

    /* clear the byte this object's first extra variable points to */
    u32 doneFlagPtr = LD32(self + oBattleObject_ExtraVars);
    ST8(doneFlagPtr, 0);

    /* N/Z come from the zero being stored; C/V are left over from the kill */
    result.r0 = 0;
    result.r1 = doneFlagPtr;
    result.nzValue = 0;
    encode_carry_overflow_battle_delayedSwapRelatedActor(&result, killed.c, killed.v);
    return result;
}

/* battle_delayedSwapRelatedActor(r5 = battle object) */
Next battle_delayedSwapRelatedActor(void) {
    DelayedSwapResult result = delayed_swap_related_actor(R5, R1);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.addendA, result.addendB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_initDblHeroSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool v; } call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initDblHeroSprite;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initDblHeroSprite call_unpackVerActorTyAndAIIdx_800F29C_battle_initDblHeroSprite(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initDblHeroSprite){ R0, R1, R2, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_initDblHeroSprite;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_initDblHeroSprite call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initDblHeroSprite(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_initDblHeroSprite){ R0, R6 };
}

typedef struct { u32 r1, r2; } call_chip_class_lookup_800FC9E_result_battle_initDblHeroSprite;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result_battle_initDblHeroSprite call_chip_class_lookup_800FC9E_battle_initDblHeroSprite(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result_battle_initDblHeroSprite){ R1, R2 };
}

typedef struct { u32 r0, r1, r4; } call_enemy_getArmPosition_800F26C_result_battle_initDblHeroSprite;
/* register form: generated wrapper: enemy_getArmPosition_800F26C has no typed C interface yet */
static inline call_enemy_getArmPosition_800F26C_result_battle_initDblHeroSprite call_enemy_getArmPosition_800F26C_battle_initDblHeroSprite(u32 r0) {
    R0 = r0;
    GUEST_CALL(enemy_getArmPosition_800F26C);
    return (call_enemy_getArmPosition_800F26C_result_battle_initDblHeroSprite){ R0, R1, R4 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initDblHeroSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initDblHeroSprite call_sprite_load_battle_initDblHeroSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initDblHeroSprite){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initDblHeroSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initDblHeroSprite call_sprite_loadAnimationData_battle_initDblHeroSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initDblHeroSprite){ R2, R4, R5 };
}

typedef struct { u32 r3; } call_sprite_hasShadow_result_battle_initDblHeroSprite;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result_battle_initDblHeroSprite call_sprite_hasShadow_battle_initDblHeroSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result_battle_initDblHeroSprite){ R3 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_initDblHeroSprite;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_initDblHeroSprite call_object_getFrontDirection_battle_initDblHeroSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_initDblHeroSprite){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r6; } call_object_setPanelsFromCoordinates_result_battle_initDblHeroSprite;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battle_initDblHeroSprite call_object_setPanelsFromCoordinates_battle_initDblHeroSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battle_initDblHeroSprite){ R1, R2, R3, R5, R6 };
}

typedef struct { u32 r0, r1, r2, r4, r6, r7; } call_battle_pickPaletteIndexForNavi_801002C_result_battle_initDblHeroSprite;
/* register form: generated wrapper: battle_pickPaletteIndexForNavi_801002C has no typed C interface yet */
static inline call_battle_pickPaletteIndexForNavi_801002C_result_battle_initDblHeroSprite call_battle_pickPaletteIndexForNavi_801002C_battle_initDblHeroSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickPaletteIndexForNavi_801002C);
    return (call_battle_pickPaletteIndexForNavi_801002C_result_battle_initDblHeroSprite){ R0, R1, R2, R4, R6, R7 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battle_initDblHeroSprite;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battle_initDblHeroSprite call_sprite_setPalette_battle_initDblHeroSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battle_initDblHeroSprite){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_initDblHeroSprite;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_initDblHeroSprite call_object_getFlip_battle_initDblHeroSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_initDblHeroSprite){ R0 };
}

typedef struct { u32 r2, r3; } call_sprite_setFlip_result_battle_initDblHeroSprite;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_initDblHeroSprite call_sprite_setFlip_battle_initDblHeroSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_initDblHeroSprite){ R2, R3 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8010DF6_result_battle_initDblHeroSprite;
/* register form: generated wrapper: sub_8010DF6 has no typed C interface yet */
static inline call_sub_8010DF6_result_battle_initDblHeroSprite call_sub_8010DF6_battle_initDblHeroSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_8010DF6);
    return (call_sub_8010DF6_result_battle_initDblHeroSprite){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_objectCleanup_result_battle_initDblHeroSprite;
/* register form: generated wrapper: battle_objectCleanup has no typed C interface yet */
static inline call_battle_objectCleanup_result_battle_initDblHeroSprite call_battle_objectCleanup_battle_initDblHeroSprite(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_objectCleanup);
    return (call_battle_objectCleanup_result_battle_initDblHeroSprite){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r3, r4, r6, r7; } call_spawnDblHeroObject_80BD20A_result;
/* register form: generated wrapper: spawnDblHeroObject_80BD20A has no typed C interface yet */
static inline call_spawnDblHeroObject_80BD20A_result call_spawnDblHeroObject_80BD20A(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(spawnDblHeroObject_80BD20A);
    return (call_spawnDblHeroObject_80BD20A_result){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_80BCE4C_result;
/* register form: generated wrapper: sub_80BCE4C has no typed C interface yet */
static inline call_sub_80BCE4C_result call_sub_80BCE4C(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(sub_80BCE4C);
    return (call_sub_80BCE4C_result){ R0, R1, R2, R3, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define DBL_HERO_NAME_ID     0x1AB   /* NameID used by the Param1 == 1 variant */
#define OBJECT_POSITION      0x34    /* X, Y, Z: three consecutive 16.16 words */
#define NAVI_ACTOR_TYPE      2
#define NAVI_STAT_29_battle_initDblHeroSprite         0x29
#define NAVI_STAT_2C_battle_initDblHeroSprite         0x2C

/* Set up the Double Hero battle object that accompanies its related (parent) object:
 * copy the parent's AI data, load the sprite, place it beside the parent and, for
 * Param1 == 0, spawn its partner object. Then run the first update. */
static void init_double_hero_sprite(u32 self) {
    u32 parent = LD32(self + oBattleObject_RelatedObject1Ptr);
    ST32(self + oBattleObject_AIDataPtr, LD32(parent + oBattleObject_AIDataPtr));

    if (LD8(self + oBattleObject_Param1) == 1)
        ST16(self + oBattleObject_NameID, DBL_HERO_NAME_ID);
    else
        ST32(self + oBattleObject_NameIDAndChip,
             LD32(LD32(self + oBattleObject_RelatedObject1Ptr) + oBattleObject_NameIDAndChip));

    /* pick the sprite (category, index) */
    u32 spriteCategory;
    u32 spriteIndex;
    if (LD8(self + oBattleObject_Param1) == 1) {
        spriteCategory = 8;
        spriteIndex = 0xB;
    } else if (call_unpackVerActorTyAndAIIdx_800F29C_battle_initDblHeroSprite(LD16(self + oBattleObject_NameID)).r0
               == NAVI_ACTOR_TYPE) {
        /* a navi: the sprite depends on the parent's navi stats */
        u32 naviObject = LD32(self + oBattleObject_RelatedObject1Ptr);
        u32 stat2C = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initDblHeroSprite(NAVI_STAT_2C_battle_initDblHeroSprite, naviObject).r0;
        u32 stat29 = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_initDblHeroSprite(NAVI_STAT_29_battle_initDblHeroSprite, naviObject).r0;
        call_chip_class_lookup_800FC9E_result_battle_initDblHeroSprite sprite = call_chip_class_lookup_800FC9E_battle_initDblHeroSprite(stat29, stat2C);
        spriteCategory = sprite.r1;
        spriteIndex = sprite.r2;
    } else {
        call_enemy_getArmPosition_800F26C_result_battle_initDblHeroSprite sprite =
            call_enemy_getArmPosition_800F26C_battle_initDblHeroSprite(LD16(self + oBattleObject_NameID));
        spriteCategory = sprite.r0;
        spriteIndex = sprite.r1;
    }

    self = call_sprite_load_battle_initDblHeroSprite(0x80, spriteCategory, spriteIndex, self).r5;
    self = call_sprite_loadAnimationData_battle_initDblHeroSprite(self).r5;
    call_sprite_hasShadow_battle_initDblHeroSprite(self);
    ST8(self + oBattleObject_CurAnim, 0);
    ST8(self + oBattleObject_CurAnimCopy, 0xFF);
    ST8(self + oObjectHeader_Flags, LD8(self + oObjectHeader_Flags) | 2);

    /* stand at an offset from the parent, mirrored by the facing direction */
    u32 frontDirection = call_object_getFrontDirection_battle_initDblHeroSprite(self).r0;
    u32 parentPosition = LD32(self + oBattleObject_RelatedObject1Ptr) + OBJECT_POSITION;
    u32 x = LD32(parentPosition);
    u32 y = LD32(parentPosition + 4);
    u32 z = LD32(parentPosition + 8);
    u32 offsetEntry = A_dword_80BCE44 + LD8(self + oBattleObject_Param1) * 2;
    x += ((u32)LDS8(offsetEntry) * frontDirection) << 16;
    y += (u32)LDS8(offsetEntry + 1) << 16;
    ST32(self + OBJECT_POSITION, x);
    ST32(self + OBJECT_POSITION + 4, y);
    ST32(self + OBJECT_POSITION + 8, z);
    self = call_object_setPanelsFromCoordinates_battle_initDblHeroSprite(self).r5;
    ST32(self + oBattleObject_Z, 0);

    /* use the parent's navi palette */
    if (LD8(self + oBattleObject_Param1) != 1) {
        u32 palette = call_battle_pickPaletteIndexForNavi_801002C_battle_initDblHeroSprite(
            LD32(self + oBattleObject_RelatedObject1Ptr)).r0;
        call_sprite_setPalette_battle_initDblHeroSprite(palette, self);
    }
    call_sprite_setFlip_battle_initDblHeroSprite(call_object_getFlip_battle_initDblHeroSprite(self).r0, self);

    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initDblHeroSprite actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_initDblHeroSprite(LD16(self + oBattleObject_NameID));
    self = call_sub_8010DF6_battle_initDblHeroSprite(actor.r0, actor.r1, 1, self).r5;

    call_battle_objectCleanup_result_battle_initDblHeroSprite cleanup =
        call_battle_objectCleanup_battle_initDblHeroSprite(LD32(self + oBattleObject_RelatedObject1Ptr), 0);
    self = cleanup.r5;

    /* registers handed on to the first update */
    u32 r2 = cleanup.r2;
    u32 r3 = cleanup.r3;
    u32 r4 = cleanup.r4;
    u32 r6 = cleanup.r6;
    u32 r7 = cleanup.r7;

    if (LD8(self + oBattleObject_Param1) == 0) {
        call_spawnDblHeroObject_80BD20A_result partner = call_spawnDblHeroObject_80BD20A(
            LD8(self + oBattleObject_PanelX),
            LD8(self + oBattleObject_PanelY),
            LD8(self + oBattleObject_Element),
            r3,
            1,
            LD32(self + oBattleObject_RelatedObject1Ptr),
            LD32(self + oBattleObject_DamageAndStaminaDamageCounterDisabler),
            0);
        /* link the two objects to each other */
        ST32(partner.r0 + (oBattleObject_ExtraVars + 0x10), self);
        ST32(self + (oBattleObject_ExtraVars + 0x10), partner.r0);
        r2 = partner.r2;
        r3 = partner.r3;
        r4 = partner.r4;
        r6 = partner.r6;
        r7 = partner.r7;
    }

    ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    call_sub_80BCE4C(r2, r3, r4, self, r6, r7,
                     cleanup.r8, cleanup.r9, cleanup.r11, cleanup.r12);
}

/* battle_initDblHeroSprite(r5 = battle object); r4 and r7 are preserved */
Next battle_initDblHeroSprite(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    init_double_hero_sprite(R5);
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWaitThenGoto4 ── */
/* Result of one tick: the r0 the original leaves, and the timer value before
 * the decrement (the carry and overflow flags come from `timerBefore - 1`). */
typedef struct {
    u32 r0;
    u32 timerBefore;
} PhaseWaitResult;

/* Wait in the current phase, then move the object on to phase 4.
 * The timer is cleared when the phase starts, so the first decrement takes it
 * below zero and the phase changes on that same call. */
static PhaseWaitResult phase_wait_then_goto4(u32 object) {
    PhaseWaitResult result;
    s32 remaining;

    if (LD8(object + oBattleObject_PhaseInitialized) == 0) {
        ST16(object + oBattleObject_Timer, 0);
        ST8(object + oBattleObject_PhaseInitialized, 4);
    }

    result.timerBefore = LD16(object + oBattleObject_Timer);
    remaining = (s32)result.timerBefore - 1;
    ST16(object + oBattleObject_Timer, remaining);
    result.r0 = (u32)remaining;

    if (remaining <= 0) {
        ST16(object + oBattleObject_Timer2, 10);
        /* Phase 4, with its "initialized" byte cleared. */
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 4);
        result.r0 = 4;
    }
    return result;
}

/* battle_objectPhaseWaitThenGoto4(r5 = battle object) -> r0, nz, c, v */
Next battle_objectPhaseWaitThenGoto4(void) {
    PhaseWaitResult result = phase_wait_then_goto4(R5);
    R0 = result.r0;
    SET_FLAGS_CMP(result.timerBefore, 1);  /* c, v: from the timer decrement */
    SET_FLAGS_NZ(result.r0);               /* nz: of the last value put in r0 */
    RETURN_TO_CALLER();
}

/* ── battle_busterShotAttackPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_busterShotAttackPhase;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_busterShotAttackPhase call_PlaySoundEffect_battle_busterShotAttackPhase(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_busterShotAttackPhase){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_battle_resetObjectPhaseCounter_80B8E58_result;
/* register form: generated wrapper: battle_resetObjectPhaseCounter_80B8E58 has no typed C interface yet */
static inline call_battle_resetObjectPhaseCounter_80B8E58_result call_battle_resetObjectPhaseCounter_80B8E58(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_resetObjectPhaseCounter_80B8E58);
    return (call_battle_resetObjectPhaseCounter_80B8E58_result){ R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9; bool v; } call_battle_spawnTempAttackFromActorState_result;
/* register form: generated wrapper: battle_spawnTempAttackFromActorState has no typed C interface yet */
static inline call_battle_spawnTempAttackFromActorState_result call_battle_spawnTempAttackFromActorState(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_spawnTempAttackFromActorState);
    return (call_battle_spawnTempAttackFromActorState_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_busterShotAttackPhase;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_busterShotAttackPhase call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_busterShotAttackPhase(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_busterShotAttackPhase){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5; } call_battle_EndObjectCurrentAnim_80C44D2_result;
/* register form: generated wrapper: battle_EndObjectCurrentAnim_80C44D2 has no typed C interface yet */
static inline call_battle_EndObjectCurrentAnim_80C44D2_result call_battle_EndObjectCurrentAnim_80C44D2(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_EndObjectCurrentAnim_80C44D2);
    return (call_battle_EndObjectCurrentAnim_80C44D2_result){ R2, R3, R4, R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnThreeDimmingCollisionRegions_result;
/* register form: generated wrapper: battle_spawnThreeDimmingCollisionRegions has no typed C interface yet */
static inline call_battle_spawnThreeDimmingCollisionRegions_result call_battle_spawnThreeDimmingCollisionRegions(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_spawnThreeDimmingCollisionRegions);
    return (call_battle_spawnThreeDimmingCollisionRegions_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_spawnEffectOnRandomEnemyPanel_result;
/* register form: generated wrapper: battle_spawnEffectOnRandomEnemyPanel has no typed C interface yet */
static inline call_battle_spawnEffectOnRandomEnemyPanel_result call_battle_spawnEffectOnRandomEnemyPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_spawnEffectOnRandomEnemyPanel);
    return (call_battle_spawnEffectOnRandomEnemyPanel_result){ R1, R2, R3, R4, R5, R6, R7 };
}

enum {
    ANIM_BUSTER_SHOT = 0xE,
    ANIM_COPY_FORCE_RELOAD = 0xFF,
    BUSTER_SHOT_FRAMES = 0xF,
    BUSTER_SHOT_INITIALIZED = 4,
    BUSTER_SHOT_NEXT_PHASE = 8,         /* next phase, not yet initialized */
    BUSTER_SHOT_ATTACK_PARAMS = 0x10005
};

typedef struct {
    u32 r0;             /* value the phase leaves in r0 */
    u32 counted_down;   /* last timer that was decremented (sets C and V) */
    u32 nz_value;       /* last value that set N and Z */
} BusterShotResult;

/* Start one shot: fire animation and sound, then spawn the attack and its effects.
 * sound_arg is passed through to PlaySoundEffect from the caller. */
static void buster_shot_init(u32 self, u32 sound_arg) {
    ST8(self + oBattleObject_CurAnim, ANIM_BUSTER_SHOT);
    ST8(self + oBattleObject_CurAnimCopy, ANIM_COPY_FORCE_RELOAD);
    ST16(self + oBattleObject_Timer, BUSTER_SHOT_FRAMES);
    call_PlaySoundEffect_battle_busterShotAttackPhase(SOUND_BUSTER_6A, sound_arg);

    call_battle_resetObjectPhaseCounter_80B8E58(LD32(self + (oBattleObject_ExtraVars + 4)));
    call_battle_spawnTempAttackFromActorState_result actor_attack =
        call_battle_spawnTempAttackFromActorState(self + 0x64, 1, self);

    u32 phase_object = LD32(self + (oBattleObject_ExtraVars + 0xC));
    call_battle_resetObjectPhaseCounter_80B8E58_result reset =
        call_battle_resetObjectPhaseCounter_80B8E58(phase_object);
    call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_busterShotAttackPhase(
        phase_object, reset.r1, actor_attack.r2, actor_attack.r3,
        BUSTER_SHOT_ATTACK_PARAMS, self, self + 0x6C);

    call_battle_EndObjectCurrentAnim_80C44D2(LD32(self + oBattleObject_RelatedObject2Ptr));
    call_battle_spawnThreeDimmingCollisionRegions(self);
    call_battle_spawnEffectOnRandomEnemyPanel(self);

    ST8(self + oBattleObject_PhaseInitialized, BUSTER_SHOT_INITIALIZED);
}

/* Buster shot attack phase: fire, add hit effects partway through, and repeat
 * while shots remain (Timer2); afterwards move on to the next phase. */
static BusterShotResult buster_shot_phase(u32 self, u32 sound_arg) {
    BusterShotResult result;

    if (LD8(self + oBattleObject_PhaseInitialized) == 0)
        buster_shot_init(self, sound_arg);

    if (LD16(self + oBattleObject_Timer) == 0xA)
        call_battle_spawnEffectOnRandomEnemyPanel(self);
    if (LD16(self + oBattleObject_Timer) == 5)
        call_battle_spawnEffectOnRandomEnemyPanel(self);

    u32 timer = LD16(self + oBattleObject_Timer);
    u32 timer_left = timer - 1;
    ST16(self + oBattleObject_Timer, timer_left);
    if ((s32)timer_left > 0) {
        result.r0 = timer_left;
        result.counted_down = timer;
        result.nz_value = timer_left;
        return result;
    }

    u32 shots = LD16(self + oBattleObject_Timer2);
    u32 shots_left = shots - 1;
    ST16(self + oBattleObject_Timer2, shots_left);
    result.counted_down = shots;

    if ((s32)shots_left > 0) {
        /* fire again next frame */
        ST8(self + oBattleObject_PhaseInitialized, 0);
        result.r0 = 0;
    } else {
        ST16(self + oBattleObject_CurPhaseAndPhaseInitialized, BUSTER_SHOT_NEXT_PHASE);
        result.r0 = BUSTER_SHOT_NEXT_PHASE;
    }
    result.nz_value = result.r0;
    return result;
}

Next battle_busterShotAttackPhase(void) {
    BusterShotResult result = buster_shot_phase(R5, R2);
    R0 = result.r0;
    SET_FLAGS_CMP(result.counted_down, 1);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_phaseBlinkOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_setColorShader_result_battle_phaseBlinkOut;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_battle_phaseBlinkOut call_sprite_setColorShader_battle_phaseBlinkOut(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_battle_phaseBlinkOut){ R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_phaseBlinkOut;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_phaseBlinkOut call_PlaySoundEffect_battle_phaseBlinkOut(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_phaseBlinkOut){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BLINK_FLAG_VISIBLE = 0x02,  /* bit of oObjectHeader_Flags: sprite is drawn */
    BLINK_START_ANGLE  = 0x1F,  /* initial fade-out countdown */
    BLINK_ANGLE_STEP   = 2,
    BLINK_SHADER_WHITE = 0x7FFF,
    BLINK_SOUND_battle_phaseBlinkOut        = 0x94,
    BLINK_NEXT_PHASE_battle_phaseBlinkOut   = 4      /* written to CurPhase, clearing PhaseInitialized */
};

typedef struct {
    u32 r0;              /* also the value N/Z are taken from */
    u32 r1;
    u32 cmp_lhs;         /* a CMP of these two reproduces the final C and V flags */
    u32 cmp_rhs;
} BlinkOutResult_battle_phaseBlinkOut;

/* Battle object phase: turn the sprite white, then flicker it every other frame
 * while counting DirectionAngle down; once it runs out, move to the next phase. */
static BlinkOutResult_battle_phaseBlinkOut blink_out_phase_battle_phaseBlinkOut(u32 obj, u32 r2) {
    BlinkOutResult_battle_phaseBlinkOut result;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        call_sprite_setColorShader_battle_phaseBlinkOut(BLINK_SHADER_WHITE, obj);
        ST8(obj + oBattleObject_DirectionAngle, BLINK_START_ANGLE);
        call_PlaySoundEffect_result_battle_phaseBlinkOut sound = call_PlaySoundEffect_battle_phaseBlinkOut(BLINK_SOUND_battle_phaseBlinkOut, r2);
        ST16(obj + oBattleObject_Timer, 0);
        ST8(obj + oBattleObject_PhaseInitialized, 4);

        result.r0 = 4;
        result.r1 = sound.r1;
        /* C and V are whatever PlaySoundEffect left: pick operands that yield them */
        if (sound.v) {
            result.cmp_lhs = sound.c ? 0x80000000u : 0x7FFFFFFFu;
            result.cmp_rhs = sound.c ? 1u : 0xFFFFFFFFu;
        } else {
            result.cmp_lhs = sound.c ? 1u : 0u;
            result.cmp_rhs = sound.c ? 0u : 1u;
        }
        return result;
    }

    /* show the sprite, then hide it again on odd frames */
    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | BLINK_FLAG_VISIBLE);
    u32 timer = LD16(obj + oBattleObject_Timer) + 1;
    ST16(obj + oBattleObject_Timer, timer);
    if (timer & 1)
        ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) & ~BLINK_FLAG_VISIBLE);

    u32 angle = LD8(obj + oBattleObject_DirectionAngle);
    u32 remaining = angle - BLINK_ANGLE_STEP;
    ST8(obj + oBattleObject_DirectionAngle, remaining);

    result.r0 = remaining;
    result.r1 = BLINK_FLAG_VISIBLE;
    result.cmp_lhs = angle;
    result.cmp_rhs = BLINK_ANGLE_STEP;

    if ((s32)remaining <= 0) {
        /* blink finished: leave the sprite visible and advance the phase */
        ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | BLINK_FLAG_VISIBLE);
        ST8(obj + oBattleObject_DirectionAngle, 0);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, BLINK_NEXT_PHASE_battle_phaseBlinkOut);
        result.r0 = BLINK_NEXT_PHASE_battle_phaseBlinkOut;
    }
    return result;
}

/* battle_phaseBlinkOut(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next battle_phaseBlinkOut(void) {
    BlinkOutResult_battle_phaseBlinkOut result = blink_out_phase_battle_phaseBlinkOut(R5, R2);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_phaseDispatch ── */
/* Run one battle phase handler through its code address.
 * The handler receives the phase offset in r0 and its own address in r1, as the
 * original dispatcher leaves them. Its registers and flags pass through to our caller. */
static void run_phase_handler(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle object's current phase:
 * initial delay, striking random enemy panels, or the 30-frame wait. */
static void dispatch_battle_phase_battle_phaseDispatch(u32 battle_object) {
    /* CurPhase is already a byte offset into the word table (0, 4, 8). */
    u32 phase = LD8(battle_object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80BD128 + phase);

    run_phase_handler(phase, handler);
}

/* battle_phaseDispatch(r5 = battle object) */
Next battle_phaseDispatch(void) {
    dispatch_battle_phase_battle_phaseDispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initPhase4Delay ── */
typedef struct {
    u32 r0;          /* value left in r0; N and Z follow it */
    u32 timerBefore; /* timer before this frame's tick; C and V come from (timerBefore - 1) */
} Phase4DelayResult;

/* Phase delay of a battle object: wait out the Timer, then arm Timer2 and
 * move on to phase 4 (with its "initialized" byte cleared). */
static Phase4DelayResult tick_phase4_delay(u32 obj) {
    Phase4DelayResult result;

    /* First frame of this phase: set up the countdown. */
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, 0);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    result.timerBefore = LD16(obj + oBattleObject_Timer);
    result.r0 = result.timerBefore - 1;
    ST16(obj + oBattleObject_Timer, result.r0);

    if ((s32)result.r0 <= 0) {
        ST16(obj + oBattleObject_Timer2, 10);
        /* Halfword write: CurPhase = 4, PhaseInitialized = 0. */
        result.r0 = 4;
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, result.r0);
    }
    return result;
}

/* battle_initPhase4Delay(r5 = battle object) -> r0, flags */
Next battle_initPhase4Delay(void) {
    Phase4DelayResult result = tick_phase4_delay(R5);
    R0 = result.r0;
    SET_FLAGS_CMP(result.timerBefore, 1);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_phaseStrikeRandomEnemyPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_battle_resetObjectPhaseCounter_80B8E58_result_battle_phaseStrikeRandomEnemyPanels;
/* register form: generated wrapper: battle_resetObjectPhaseCounter_80B8E58 has no typed C interface yet */
static inline call_battle_resetObjectPhaseCounter_80B8E58_result_battle_phaseStrikeRandomEnemyPanels call_battle_resetObjectPhaseCounter_80B8E58_battle_phaseStrikeRandomEnemyPanels(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_resetObjectPhaseCounter_80B8E58);
    return (call_battle_resetObjectPhaseCounter_80B8E58_result_battle_phaseStrikeRandomEnemyPanels){ R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_phaseStrikeRandomEnemyPanels;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_phaseStrikeRandomEnemyPanels call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_phaseStrikeRandomEnemyPanels(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battle_phaseStrikeRandomEnemyPanels){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_phaseStrikeRandomEnemyPanels;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_phaseStrikeRandomEnemyPanels call_PlaySoundEffect_battle_phaseStrikeRandomEnemyPanels(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_phaseStrikeRandomEnemyPanels){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_spawnEffectOnRandomEnemyPanel_result_battle_phaseStrikeRandomEnemyPanels;
/* register form: generated wrapper: battle_spawnEffectOnRandomEnemyPanel has no typed C interface yet */
static inline call_battle_spawnEffectOnRandomEnemyPanel_result_battle_phaseStrikeRandomEnemyPanels call_battle_spawnEffectOnRandomEnemyPanel_battle_phaseStrikeRandomEnemyPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_spawnEffectOnRandomEnemyPanel);
    return (call_battle_spawnEffectOnRandomEnemyPanel_result_battle_phaseStrikeRandomEnemyPanels){ R1, R2, R3, R4, R5, R6, R7 };
}

enum {
    STRIKE_ANIM = 5,
    STRIKE_ANIM_COPY_RESET = 0xFF,       /* differs from CurAnim, so the animation restarts */
    STRIKE_SPAWN_PARAMS = 0x10B03,       /* r4 argument of the temporary attack object */
    STRIKE_SPAWN_DATA_OFFSET = 0x64,     /* r7 argument: this offset into the attacker */
    STRIKE_SOUND = 0xB0,
    STRIKE_DURATION = 15,                /* frames per volley */
    STRIKE_SECOND_HIT_TIME = 10,
    STRIKE_THIRD_HIT_TIME = 5,
    STRIKE_INITIALIZED = 4,
    STRIKE_NEXT_PHASE = 8
};

typedef struct {
    u32 r0;           /* value left in r0 */
    u32 last_counter; /* counter value before the last decrement (for carry/overflow) */
} StrikePhaseResult;

/* Attack phase: each volley hits a random enemy panel three times (at timer 15, 10 and 5).
 * Timer2 counts the volleys left; when it runs out the object moves to the next phase.
 * r2 and r3 are only passed through to the attack object spawn. */
static StrikePhaseResult strike_random_enemy_panels(u32 obj, u32 r2, u32 r3) {
    StrikePhaseResult result;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST8(obj + oBattleObject_CurAnim, STRIKE_ANIM);
        ST8(obj + oBattleObject_CurAnimCopy, STRIKE_ANIM_COPY_RESET);

        u32 counter_arg = LD32(obj + (oBattleObject_ExtraVars + 4));
        u32 r1 = call_battle_resetObjectPhaseCounter_80B8E58_battle_phaseStrikeRandomEnemyPanels(counter_arg).r1;
        u32 sound_r2 = call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_phaseStrikeRandomEnemyPanels(
            counter_arg, r1, r2, r3,
            STRIKE_SPAWN_PARAMS, obj, obj + STRIKE_SPAWN_DATA_OFFSET).r2;
        call_PlaySoundEffect_battle_phaseStrikeRandomEnemyPanels(STRIKE_SOUND, sound_r2);

        ST16(obj + oBattleObject_Timer, STRIKE_DURATION);
        call_battle_spawnEffectOnRandomEnemyPanel_battle_phaseStrikeRandomEnemyPanels(obj);
        ST8(obj + oBattleObject_PhaseInitialized, STRIKE_INITIALIZED);
    }

    if (LD16(obj + oBattleObject_Timer) == STRIKE_SECOND_HIT_TIME)
        call_battle_spawnEffectOnRandomEnemyPanel_battle_phaseStrikeRandomEnemyPanels(obj);
    if (LD16(obj + oBattleObject_Timer) == STRIKE_THIRD_HIT_TIME)
        call_battle_spawnEffectOnRandomEnemyPanel_battle_phaseStrikeRandomEnemyPanels(obj);

    u32 timer = LD16(obj + oBattleObject_Timer);
    ST16(obj + oBattleObject_Timer, timer - 1);
    result.r0 = timer - 1;
    result.last_counter = timer;
    if ((s32)timer > 1)
        return result;

    u32 volleys = LD16(obj + oBattleObject_Timer2);
    ST16(obj + oBattleObject_Timer2, volleys - 1);
    result.last_counter = volleys;
    if ((s32)volleys > 1) {
        /* start another volley next frame */
        ST8(obj + oBattleObject_PhaseInitialized, 0);
        result.r0 = 0;
    } else {
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, STRIKE_NEXT_PHASE);
        result.r0 = STRIKE_NEXT_PHASE;
    }
    return result;
}

/* battle_phaseStrikeRandomEnemyPanels(r5 = battle object) */
Next battle_phaseStrikeRandomEnemyPanels(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    StrikePhaseResult result = strike_random_enemy_panels(R5, R2, R3);
    R0 = result.r0;
    R4 = saved_r4;
    R7 = saved_r7;
    SET_FLAGS_CMP(result.last_counter, 1);   /* C and V from the last decrement */
    SET_FLAGS_NZ(result.r0);                 /* N and Z from the value left in r0 */
    RETURN_TO_CALLER();
}

/* ── battle_objectWait30Frames ── */
enum {
    WAIT_FRAMES_battle_objectWait30Frames = 30,
    PHASE_RUNNING_battle_objectWait30Frames = 4,
    NEXT_ACTION = 0xC,
};

typedef struct {
    u32 r0;          /* decremented timer, or 0 once the wait has ended */
    u32 timerBefore; /* timer before this frame's tick, for the carry/overflow flags */
} WaitResult_battle_objectWait30Frames;

/* Wait 30 frames, then move the battle object on to its next action.
 * The first call starts the timer; every call (including the first) ticks it once. */
static WaitResult_battle_objectWait30Frames object_wait_30_frames(u32 object) {
    WaitResult_battle_objectWait30Frames result;

    if (LD8(object + oBattleObject_PhaseInitialized) == 0) {
        ST16(object + oBattleObject_Timer, WAIT_FRAMES_battle_objectWait30Frames);
        ST8(object + oBattleObject_PhaseInitialized, PHASE_RUNNING_battle_objectWait30Frames);
    }

    result.timerBefore = LD16(object + oBattleObject_Timer);
    result.r0 = result.timerBefore - 1;
    ST16(object + oBattleObject_Timer, result.r0);

    if ((s32)result.r0 < 0) {
        /* Time is up: switch action and reset the phase state. */
        ST8(object + oBattleObject_CurAction, NEXT_ACTION);
        result.r0 = 0;
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, result.r0);
    }
    return result;
}

/* battle_objectWait30Frames(r5 = battle object) -> r0, flags */
Next battle_objectWait30Frames(void) {
    WaitResult_battle_objectWait30Frames result = object_wait_30_frames(R5);
    R0 = result.r0;
    SET_FLAGS_CMP(result.timerBefore, 1); /* C and V come from the timer decrement */
    SET_FLAGS_NZ(R0);                     /* N and Z follow the final r0 on both paths */
    RETURN_TO_CALLER();
}

/* ── battle_dispatchCurPhase ── */
/* Call a battle phase handler through its code address. The handler receives
 * the phase offset in r0 and its own address in r1, as the original leaves them. */
static u32 call_phase_handler_battle_dispatchCurPhase(u32 phaseOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phaseOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run the handler for the battle object's current phase.
 * CurPhase is a byte offset into the handler table (0 or 4). */
static void dispatch_battle_phase(u32 battleObject) {
    u32 phaseOffset = LD8(battleObject + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80BD82C + phaseOffset);

    call_phase_handler_battle_dispatchCurPhase(phaseOffset, handler);
}

/* battle_dispatchCurPhase(r5 = battle object) -> whatever the phase handler leaves */
Next battle_dispatchCurPhase(void) {
    dispatch_battle_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_advancePhaseAfterTimer30 ── */
enum {
    PHASE_TIMER_FRAMES = 30,
    PHASE_INITIALIZED = 4,
    NEXT_PHASE = 4, /* halfword write: sets CurPhase and clears PhaseInitialized */
};

typedef struct {
    u32 r0;    /* value left in r0 */
    u32 timer; /* timer value before this frame's decrement (for C/V) */
} PhaseTimerResult;

/* Wait 30 frames in the current phase of a battle object, then advance to the next phase.
 * The timer is started on the first call of the phase. */
static PhaseTimerResult advance_phase_after_timer30(u32 obj) {
    PhaseTimerResult result;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, PHASE_TIMER_FRAMES);
        ST8(obj + oBattleObject_PhaseInitialized, PHASE_INITIALIZED);
    }

    result.timer = LD16(obj + oBattleObject_Timer);
    result.r0 = result.timer - 1;
    ST16(obj + oBattleObject_Timer, result.r0);

    if ((s32)result.r0 <= 0) {
        result.r0 = NEXT_PHASE;
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, result.r0);
    }
    return result;
}

/* battleObject_advancePhaseAfterTimer30(r5 = battle object) -> r0, nz, c, v */
Next battleObject_advancePhaseAfterTimer30(void) {
    PhaseTimerResult result = advance_phase_after_timer30(R5);
    R0 = result.r0;
    SET_FLAGS_CMP(result.timer, 1); /* C and V come from the timer decrement */
    SET_FLAGS_NZ(result.r0);        /* N and Z follow the final r0 */
    RETURN_TO_CALLER();
}

/* ── battle_setPhase4ResetTimers ── */
/* Restart a battle object's phase sequence: clear both timers and switch to
 * phase 4, not yet initialized. Returns the phase value written. */
static u32 set_phase4_reset_timers(u32 object) {
    const u32 phase4 = 4; /* low byte: phase, high byte: initialized flag (0) */

    ST16(object + oBattleObject_Timer, 0);
    ST16(object + oBattleObject_Timer2, 0);
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, phase4);
    return phase4;
}

/* battle_setPhase4ResetTimers(r5 = battle object) -> r0, nz */
Next battle_setPhase4ResetTimers(void) {
    R0 = set_phase4_reset_timers(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchPhase ── */
/* Call a phase handler through its code address. The original calls it with
 * r0 = phase offset and r1 = handler address still loaded. */
static u32 call_phase_handler_battle_objectDispatchPhase(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run the battle object's current phase: panel offset setup, or the wait timer.
 * CurPhase is a byte offset into the handler table (0 or 4).
 * Returns whatever the handler leaves in r0. */
static u32 dispatch_object_phase(u32 object) {
    u32 phase = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80BEBD0 + phase);

    return call_phase_handler_battle_objectDispatchPhase(phase, handler);
}

/* battle_objectDispatchPhase(r5 = battle object) */
Next battle_objectDispatchPhase(void) {
    R0 = dispatch_object_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_dimmingRegionAttackPhaseDispatch ── */
/* Call a phase handler through its code address. The handler works on the battle object
 * still held in r5, and whatever it leaves in the registers and flags goes back to our caller. */
static void call_phase_handler_battle_dimmingRegionAttackPhaseDispatch(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of a dimming region attack object:
 * phase 0 is battle_dimmingRegionAttackUpdate, phase 4 is sub_80BEDCC. */
static void dispatch_dimming_region_attack_phase(u32 object) {
    u32 phase = LD8(object + oBattleObject_CurPhase);   /* byte offset into the handler table */
    u32 handler = LD32(A_off_80BED04 + phase);

    call_phase_handler_battle_dimmingRegionAttackPhaseDispatch(phase, handler);
}

/* battle_dimmingRegionAttackPhaseDispatch(r5 = battle object) */
Next battle_dimmingRegionAttackPhaseDispatch(void) {
    dispatch_dimming_region_attack_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitTimerStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_sub_80BEEA2_result;
/* register form: generated wrapper: sub_80BEEA2 has no typed C interface yet */
static inline call_sub_80BEEA2_result call_sub_80BEEA2(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_80BEEA2);
    return (call_sub_80BEEA2_result){ R0, R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    WAIT_FRAMES_battle_objectWaitTimerStep = 10,
    WAIT_PHASE_INITIALIZED_battle_objectWaitTimerStep = 4,
    NEXT_PHASE_battle_objectWaitTimerStep = 4,
};

typedef struct {
    u32 value;          /* r0: frames left, or sub_80BEEA2's result once the wait is over */
    u32 nzValue;        /* a value with the final N and Z flags */
    u32 addendA;        /* an addition with the final C and V flags */
    u32 addendB;
} WaitTimerResult_battle_objectWaitTimerStep;

/* Addend (used twice, or paired with -1) that reproduces a given carry/overflow pair */
static void encode_carry_overflow(WaitTimerResult_battle_objectWaitTimerStep *result, bool carry, bool overflow) {
    if (overflow) {
        /* 0x80000000 * 2 carries and overflows; 0x40000000 * 2 only overflows */
        result->addendA = carry ? 0x80000000u : 0x40000000u;
        result->addendB = result->addendA;
    } else {
        /* 1 + 0xFFFFFFFF carries; 0 + 0xFFFFFFFF does not */
        result->addendA = carry ? 1 : 0;
        result->addendB = 0xFFFFFFFFu;
    }
}

/* Wait 10 frames, then move the object on to its next phase and run sub_80BEEA2. */
static WaitTimerResult_battle_objectWaitTimerStep wait_timer_step(u32 object, u32 r1, u32 r2, u32 r3) {
    WaitTimerResult_battle_objectWaitTimerStep result;

    if (LD8(object + oBattleObject_PhaseInitialized) == 0) {
        ST16(object + oBattleObject_Timer, WAIT_FRAMES_battle_objectWaitTimerStep);
        ST8(object + oBattleObject_PhaseInitialized, WAIT_PHASE_INITIALIZED_battle_objectWaitTimerStep);
    }

    u32 timer = LD16(object + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(object + oBattleObject_Timer, remaining);

    if ((s32)remaining > 0) {
        /* still waiting: flags are those of the decrement (timer + -1) */
        result.value = remaining;
        result.nzValue = remaining;
        result.addendA = timer;
        result.addendB = 0xFFFFFFFFu;
        return result;
    }

    /* also resets PhaseInitialized, which shares this halfword */
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, NEXT_PHASE_battle_objectWaitTimerStep);
    call_sub_80BEEA2_result done = call_sub_80BEEA2(r1, r2, r3, object);

    result.value = done.r0;
    result.nzValue = done.z ? 0 : (done.n ? 0x80000000u : 1);
    encode_carry_overflow(&result, done.c, done.v);
    return result;
}

/* battle_objectWaitTimerStep(r5 = battle object; r1-r3 passed on to sub_80BEEA2) */
Next battle_objectWaitTimerStep(void) {
    WaitTimerResult_battle_objectWaitTimerStep result = wait_timer_step(R5, R1, R2, R3);
    R0 = result.value;
    SET_FLAGS_ADD(result.addendA, result.addendB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_phaseWait5Frames ── */
enum {
    WAIT_FRAMES_battle_phaseWait5Frames            = 5,
    PHASE_INITIALIZED_MARK = 4,
    ACTION_AFTER_WAIT_battle_phaseWait5Frames      = 0x20
};

/* Battle object phase: count down a 5-frame wait, then switch to action 0x20
 * with its phase reset.
 * *timer_before gets the timer value the countdown started from this frame.
 * Returns the decremented timer while waiting, or 0 once the wait is over. */
static u32 wait_5_frames_phase(u32 obj, u32 *timer_before) {
    u32 timer;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, WAIT_FRAMES_battle_phaseWait5Frames);
        ST8(obj + oBattleObject_PhaseInitialized, PHASE_INITIALIZED_MARK);
    }

    timer = LD16(obj + oBattleObject_Timer);
    *timer_before = timer;
    ST16(obj + oBattleObject_Timer, timer - 1);

    /* The timer was already 0, so the countdown went negative: wait is over */
    if (timer == 0) {
        ST8(obj + oBattleObject_CurAction, ACTION_AFTER_WAIT_battle_phaseWait5Frames);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        return 0;
    }
    return timer - 1;
}

/* battle_phaseWait5Frames(r5 = battle object) -> r0, flags */
Next battle_phaseWait5Frames(void) {
    u32 timer_before;

    R0 = wait_5_frames_phase(R5, &timer_before);
    SET_FLAGS_CMP(timer_before, 1);   /* C and V come from the countdown subtraction */
    SET_FLAGS_NZ(R0);                 /* N and Z match the value left in r0 */
    RETURN_TO_CALLER();
}

/* ── battle_objectRunPhaseHandler ── */
/* Run the handler for the battle object's current phase. CurPhase is a byte offset into the
 * table: sub_80BF4EC, then battle_waitPhase. The handler gets the phase offset in r0 and its
 * own address in r1, and its results are left in the registers for our caller. */
static u32 call_phase_handler_battle_objectRunPhaseHandler(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

static void run_current_phase(u32 object) {
    u32 phase = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80BF4E4 + phase);

    call_phase_handler_battle_objectRunPhaseHandler(phase, handler);
}

/* battle_objectRunPhaseHandler(r5 = battle object) */
Next battle_objectRunPhaseHandler(void) {
    run_current_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_lungePhaseDispatch ── */
/* Call a lunge phase handler through its code address. At the call the original
 * has the phase offset in r0 and the handler address in r1. */
static void call_lunge_phase_handler(u32 phaseOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phaseOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of a battle object's lunge:
 * either the lunge movement itself, or the wait before the next action.
 * CurPhase is a byte offset into the handler table (steps of 4). */
static void run_lunge_phase(u32 object) {
    u32 phaseOffset = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80BFA30 + phaseOffset);

    call_lunge_phase_handler(phaseOffset, handler);
}

/* battle_lungePhaseDispatch(r5 = battle object); results are the phase handler's */
Next battle_lungePhaseDispatch(void) {
    run_lunge_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchCurAction ── */
/* Call the current-action handler at a code address. The handler works on the
 * battle object already in r5; r0/r1 hold the table offset and the target, as
 * the original leaves them at the call. */
static void call_action_handler_battle_objectDispatchCurAction(u32 handler, u32 action) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle object's current action. CurAction is used as
 * a byte offset into the handler table, whose only entry here is
 * sprite_syncFromRelatedObject. */
static void dispatch_current_action(u32 object) {
    u32 action = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80BFE88 + action);

    call_action_handler_battle_objectDispatchCurAction(handler, action);
}

/* battle_objectDispatchCurAction(r5 = battle object) */
Next battle_objectDispatchCurAction(void) {
    dispatch_current_action(R5);
    RETURN_TO_CALLER();
}

/* ── battle_checkRelatedObjectAlive ── */
/* State word written when the related object has died: CurState = 8, with
 * CurAction, CurPhase and PhaseInitialized all cleared. */
#define STATE_AFTER_RELATED_OBJECT_DIED 8

/* If this object's first related object has run out of HP, move this object
 * to state 8. Returns the related object's remaining HP (0 = dead). */
static u32 check_related_object_alive(u32 object) {
    u32 related = LD32(object + oBattleObject_RelatedObject1Ptr);
    u32 related_hp = LD16(related + oBattleObject_HP);

    if (related_hp == 0)
        ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized,
             STATE_AFTER_RELATED_OBJECT_DIED);

    return related_hp;
}

/* battle_checkRelatedObjectAlive(r5 = battle object) -> r0 = related object's HP */
Next battle_checkRelatedObjectAlive(void) {
    R0 = check_related_object_alive(R5);
    RETURN_TO_CALLER();
}

/* ── t1_0x2c_80C07BC ── */
/* Jump-table trampoline for a battle object's per-state update. */

/* register form: dispatch through a computed code address (jump-table entry) */
static u32 call_handler_addr(u32 addr, u32 state) {
    R0 = state;
    R1 = addr;
    GUEST_CALL_ADDR(addr);
    return R0;
}

/* Read the battle object's state byte (r5 = object pointer), look up the
 * handler in JumpTable80C07CC, and call it.  The handler modifies
 * r5, r8–r12 which emerge as this dispatcher's outputs. */
static void dispatch_battle_object_state(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_JumpTable80C07CC + state);
    call_handler_addr(handler, state);
}

/* t1_0x2c_80C07BC(r5 = battle object) -> r5, r8, r9, r10, r11, r12 */
Next t1_0x2c_80C07BC(void) {
    dispatch_battle_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_init_80C07DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r12; } call_sprite_decompressTemp_result;
/* register form: generated wrapper: sprite_decompressTemp has no typed C interface yet */
static inline call_sprite_decompressTemp_result call_sprite_decompressTemp(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_decompressTemp);
    return (call_sprite_decompressTemp_result){ R4, R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80C07DC;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80C07DC call_sprite_load_sub_80C07DC(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sub_80C07DC){ R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5; } call_sprite_loadAnimationData_result_sub_80C07DC;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80C07DC call_sprite_loadAnimationData_sub_80C07DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80C07DC){ R2, R3, R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_80C07DC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2; bool c, v; } call_object_setCoordinatesFromPanels_result_sub_80C07DC;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_sub_80C07DC call_object_setCoordinatesFromPanels_sub_80C07DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_sub_80C07DC){ R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_sub_80C07DC;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_sub_80C07DC call_object_getFlip_sub_80C07DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_sub_80C07DC){ R0 };
}

typedef struct { u32 r2; } call_sprite_setFlip_result_sub_80C07DC;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_sub_80C07DC call_sprite_setFlip_sub_80C07DC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_sub_80C07DC){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_80C07DC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setColorShader_result;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result call_sprite_setColorShader(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_80C0840_result;
/* register form: generated wrapper: battleObject_dispatchActionUpdate_80C0840 has no typed C interface yet */
static inline call_sub_80C0840_result call_sub_80C0840(u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battleObject_dispatchActionUpdate_80C0840);
    return (call_sub_80C0840_result){ R5, R8, R9, R10, R11, R12 };
}

#define CUR_STATE_UPDATE_sub_80C07DC 4

typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} sub_80C07DC_out;

static sub_80C07DC_out sub_80C07DC_init(u32 r4, u32 r5, u32 r7) {
    /* Decompress tile data from archive 0x0C, slot 0x50. */
    call_sprite_decompressTemp(0xC, 0x50);

    /* Mark the object header as initialized (set bit 1). */
    ST8(r5 + oObjectHeader_Flags, LD8(r5 + oObjectHeader_Flags) | 0x2);

    /* Load the decompressed graphics into VRAM tile-bank 0x80. */
    call_sprite_load_result_sub_80C07DC ld = call_sprite_load_sub_80C07DC(0x80, 0xC, 0x50, r5);
    r5 = ld.r5;

    /* Fetch animation script for the sprite. */
    call_sprite_loadAnimationData_result_sub_80C07DC an1 = call_sprite_loadAnimationData_sub_80C07DC(r5);
    r5 = an1.r5;

    /* Probe for an attached shadow sprite (side-effect only). */
    call_sprite_hasShadow(r5);

    /* Reset the current animation index to frame 0 (live and shadowed copy). */
    ST8(r5 + oBattleObject_CurAnim, 0);
    ST8(r5 + oBattleObject_CurAnimCopy, 0);

    /* Apply animation frame 0. */
    call_sprite_setAnimation_sub_80C07DC(0, r5);

    /* Reload animation data after the frame reset. */
    call_sprite_loadAnimationData_result_sub_80C07DC an2 = call_sprite_loadAnimationData_sub_80C07DC(r5);
    r5 = an2.r5;
    r4 = an2.r4;

    /* Position the object from its home-panel coordinates. */
    call_object_setCoordinatesFromPanels_sub_80C07DC(r5);

    /* Drop depth to ground level. */
    ST32(r5 + oBattleObject_Z, 0);

    /* Mirror sprite to match the object's facing direction. */
    call_object_getFlip_result_sub_80C07DC fl = call_object_getFlip_sub_80C07DC(r5);
    call_sprite_setFlip_result_sub_80C07DC sf = call_sprite_setFlip_sub_80C07DC(fl.r0, r5);
    u32 r2 = sf.r2;

    /* Alternate palette selection when Param1 == 4. */
    u32 pal = (LD8(r5 + oBattleObject_Param1) == 4) ? 1 : 0;
    call_sprite_setPalette_sub_80C07DC(pal, r5);

    /* Full-bright colour shader (0x7FFF = no tint). */
    call_sprite_setColorShader_result cs = call_sprite_setColorShader(0x7FFF, r5);
    u32 r3 = cs.r3;

    /* Transition the state machine to the update phase. */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE_sub_80C07DC);

    /* Run the state-specific post-init routine. */
    call_sub_80C0840_result fin = call_sub_80C0840(r2, r3, r4, r5, r7);

    sub_80C07DC_out out = {
        .r5  = fin.r5,
        .r8  = fin.r8,
        .r9  = fin.r9,
        .r10 = fin.r10,
        .r11 = fin.r11,
        .r12 = fin.r12,
    };
    return out;
}

/* battleObject_init_80C07DC(r4, r5, r7, r10) -> r5, r8, r9, r10, r11, r12 */
Next battleObject_init_80C07DC(void) {
    sub_80C07DC_out r = sub_80C07DC_init(R4, R5, R7);
    R5  = r.r5;
    R8  = r.r8;
    R9  = r.r9;
    R10 = r.r10;
    R11 = r.r11;
    R12 = r.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchActionUpdate_80C0840 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5; } call_object_updateSprite_result_sub_80C0840;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_sub_80C0840 call_object_updateSprite_sub_80C0840(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_sub_80C0840){ R2, R4, R5 };
}

/* register form: generated wrapper: battleObject_applyWobbleColorShader_80C0DB0 has no typed C interface yet */
static inline void call_sub_80C0DB0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_applyWobbleColorShader_80C0DB0);
}

/* Per-frame update of one battle object (r5 = object).
 *
 * Runs the handler selected by the object's current action through a jump
 * table, then refreshes the object's sprite and applies the shared
 * end-of-update processing. The handler may advance r5 to another object, and
 * so may object_updateSprite; the object current at the end is the one the
 * follow-up processing runs on and the one handed back to the caller in r5. */

/* register form: the per-action handlers are reached through a jump table
 * (mov lr, pc; bx r1) and run on the live guest register state -- r0 carries
 * the action byte, r1 the table entry, r5 the object, and r2/r3/r4/r7/r10 the
 * caller's context -- so this dispatch cannot be expressed as a typed call.
 * The handler's resulting object pointer is read back from r5. */
static u32 run_action_handler(u32 action, u32 entry, u32 object) {
    R0 = action;
    R1 = entry;
    R5 = object;
    GUEST_CALL_ADDR(entry);
    return R5;
}

/* r5 = battle object; returns the object the update ended on. */
static u32 battle_object_update_sub_80C0840(u32 object) {
    u32 action = LD8(object + oBattleObject_CurAction);

    /* The table is indexed with the raw action byte, exactly like the
     * original's ldr r1, [r1, r0] -- no scaling of any kind. */
    u32 entry = LD32(A_off_80C0858 + action);

    /* Dispatch the handler for the current action. */
    u32 obj = run_action_handler(action, entry, object);

    /* Refresh the object's sprite; object_updateSprite hands back the
     * (possibly advanced) current object in r5. */
    obj = call_object_updateSprite_sub_80C0840(obj).r5;

    /* Shared end-of-update processing on the resulting object. */
    call_sub_80C0DB0(obj);

    return obj;
}

Next battleObject_dispatchActionUpdate_80C0840(void) {
    R5 = battle_object_update_sub_80C0840(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseHandler_80C0870 ── */
/* Battle object phase dispatcher (0x080C0870).
 *
 * Reads the battle object's current phase byte and uses it directly as a
 * byte offset into the handler table at off_80C0884:
 *   phase 0 -> battleObject_runIntroFlashPhase_80C088C
 *   phase 4 -> battleObject_runFirstTurnPhase_80C08EE
 * The original reaches the handler with `mov lr, pc; bx r1`, so the handler
 * returns straight back to this function's caller (the `pop {pc}` here is
 * merely the handler's return path). The handler leaves the outputs r5 and
 * r8-r12 behind; r0/r1 and the flags are scratch. */

/* register form: the handler address is read from the phase table at
 * off_80C0884, so no generated wrapper covers this call. The helper makes
 * that one call with r0 = phase byte and r1 = handler address, exactly as
 * the original's `mov lr, pc; bx r1` does. */
static u32 call_phase_handler_sub_80C0870(u32 handler, u32 phase) {
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Look up the handler for the object's current phase and run it. The
 * handler's register results (r5, r8-r12) stay in place for the caller. */
static void run_battle_object_phase(u32 object) {
    u32 phase = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80C0884 + phase);
    call_phase_handler_sub_80C0870(handler, phase);
}

/* battleObject_dispatchPhaseHandler_80C0870(r5 = battle object) */
Next battleObject_dispatchPhaseHandler_80C0870(void) {
    run_battle_object_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runIntroFlashPhase_80C088C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_80C088C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80C088C call_PlaySoundEffect_sub_80C088C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80C088C){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_runIntroFlashPhase_80C088C: drive one phase of a battle object's flashing intro effect.
 *   - First visit (PhaseInitialized == 0): spawn the effect configured by the three
 *     words at object+0x34 (with +0x140000 added to the third, a coordinate bias),
 *     play the phase sound, reset the tick timer and mark the phase initialized.
 *   - Later visits: set the hide flag, count down the animation length stored in
 *     Unk_19 by 2 per tick, clearing the hide flag on odd ticks to make the object
 *     flash, and once it runs out lock the hide flag, clear the counter and finish
 *     the phase by writing 4 into the cur-phase/initialized halfword.
 */
static void advance_battle_object_phase(u32 object) {
    if (!LD8(object + oBattleObject_PhaseInitialized)) {
        /* Phase start: spawn the effect, sound it off, reset timer, mark initialized. */
        u32 effect_type  = LD32(object + 0x34);
        u32 effect_param = LD32(object + 0x38);
        u32 effect_coord = LD32(object + 0x3C) + 0x00140000;

        /* spawn_t1_0x0_EffectObject takes r1..r4. r0 is loaded with 0x34+r5 but
         * is the address of the args: the caller's r0 already holds that pointer
         * value, and we passed it to spawn through r1 (effect_type). The original
         * leaves r1..r7/NZCV whatever the callee leaves; only the caller's r2 is
         * then reused as the second argument to PlaySoundEffect. */
        call_spawn_t1_0x0_EffectObject_result spawn_result =
            call_spawn_t1_0x0_EffectObject(effect_type, effect_param, effect_coord, 0x26);

        ST8(object + oBattleObject_WobbleOrEffectTimer, 0x1F);
        /* PlaySoundEffect: r0 = sound id, r2 = bank/voice; r2 is whatever the
         * effect spawner left behind, which the wrapper preserves for us. */
        call_PlaySoundEffect_sub_80C088C(0x94, spawn_result.r2);
        ST16(object + oBattleObject_Timer, 0);
        ST8(object + oBattleObject_PhaseInitialized, 4);
        return;
    }

    /* Phase already running: flashing hide animation. */
    {
        u32 flags = LD8(object + oObjectHeader_Flags);
        ST8(object + oObjectHeader_Flags, flags | 0x02);

        u32 tick = LD16(object + oBattleObject_Timer) + 1;
        ST16(object + oBattleObject_Timer, tick);
        if (tick & 1) {
            /* odd tick: clear the hide bit again */
            flags = LD8(object + oObjectHeader_Flags);
            ST8(object + oObjectHeader_Flags, flags & ~0x02);
        }
    }

    {
        s32 frames_left = (s32)LD8(object + oBattleObject_WobbleOrEffectTimer) - 2;
        ST8(object + oBattleObject_WobbleOrEffectTimer, (u8)frames_left);
        if (frames_left > 0)
            return;

        /* Animation over: keep the object hidden and complete the phase. */
        ST8(object + oObjectHeader_Flags, LD8(object + oObjectHeader_Flags) | 0x02);
        ST8(object + oBattleObject_WobbleOrEffectTimer, 0);
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 4);
    }
}

/* battleObject_runIntroFlashPhase_80C088C(r5 = battle object) -> r5, r10 unchanged */
Next battleObject_runIntroFlashPhase_80C088C(void) {
    advance_battle_object_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runFirstTurnPhase_80C08EE ── */
/* battleObject_runFirstTurnPhase_80C08EE: advance the first-turn phase of a battle object.
 * r5 = object pointer. On the first call, set the phase timer to 15 and mark the phase
 * as initialized. On later calls, count the timer down. When it reaches zero, switch the
 * object's action to 4 and clear its current phase. */
static void battleObject_runFirstTurnPhase(u32 obj) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, 0xF);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
        return;
    }

    /* Timer is a zero-extended halfword; the original's signed "greater than" test is on the decremented value. */
    s32 timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);
    if (timer > 0)
        return;

    ST8(obj + oBattleObject_CurAction, 4);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
}

/* Entry point: no results or flags; r0 is a clobber. */
Next battleObject_runFirstTurnPhase_80C08EE(void) {
    battleObject_runFirstTurnPhase(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurPhase_80C0912 ── */
/* battleObject_runCurPhase_80C0912 -- phase dispatcher for one battle object (r5).
 *
 * Reads the object's current phase byte and calls the matching handler
 * from the table at off_80C0924:
 *   0 battle_panelObject_tryTargetAndSetPhase_80C0938
 *   1 battleObject_runIntroDelayStep_80C0956
 *   2 battleObject_jumpUpPhase_80C0988
 *   3 battleObject_runBounceStep_80C09C6
 *   4 battleObject_runSpawnEffectDelay_80C0A0E
 *
 * The handler is entered with the state the original sets up:
 *   r0 = phase byte
 *   r1 = table entry that was jumped through (the handler's own address)
 *   r2 = forwarded unchanged from the dispatcher's caller
 *   r5 = battle object pointer
 * Whatever the handler leaves in r5 and r8-r12 is this function's result;
 * r0-r4/r6/r7 and the flags are scratch, lr returns to the caller. */

struct PhaseDispatchResult {
    u32 object;   /* r5 */
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
};

/* register form: the phase handler is reached through a jump-table address
 * (ldr r1, [table, phase]; mov lr, pc; bx r1), so no generated wrapper
 * covers it. The helper reproduces the original's register state, makes the
 * single call, and reads the surviving outputs back out of the register
 * file once the handler returns. */
static struct PhaseDispatchResult run_phase_handler_sub_80C0912(u32 handler, u32 phase,
                                                    u32 arg2, u32 object)
{
    R0 = phase;   /* CurPhase value, as the original passes it */
    R1 = handler; /* table entry the original jumps through */
    R2 = arg2;    /* argument forwarded from the dispatcher's caller */
    R5 = object;  /* battle object pointer */

    GUEST_CALL_ADDR(handler);

    struct PhaseDispatchResult out;
    out.object = R5;
    out.r8 = R8;
    out.r9 = R9;
    out.r10 = R10;
    out.r11 = R11;
    out.r12 = R12;
    return out;
}

/* Look up the handler for the object's current phase and run it. */
static struct PhaseDispatchResult dispatch_battle_object_phase(u32 arg2, u32 object)
{
    u32 phase = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80C0924 + phase);
    return run_phase_handler_sub_80C0912(handler, phase, arg2, object);
}

/* r2 = forwarded argument, r5 = battle object -> r5 r8 r9 r10 r11 r12 */
Next battleObject_runCurPhase_80C0912(void) {
    struct PhaseDispatchResult out = dispatch_battle_object_phase(R2, R5);
    R5 = out.object;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battle_panelObject_tryTargetAndSetPhase_80C0938 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5; } call_object_findNearestFrontPanelTarget_result;
/* register form: generated wrapper: object_findNearestFrontPanelTarget has no typed C interface yet */
static inline call_object_findNearestFrontPanelTarget_result call_object_findNearestFrontPanelTarget(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_findNearestFrontPanelTarget);
    return (call_object_findNearestFrontPanelTarget_result){ R0, R1, R5 };
}

/* Look for a front-panel target for this battle object. If one is found, record its
 * panel coordinates and enter phase 4. Otherwise cancel the action (0x0C) and reset
 * the phase to 0. The object pointer (r5) is preserved. */
#define TARGET_FOUND_PHASE 4
#define ACTION_NO_TARGET 0x0C
#define PHASE_RESET 0

static void try_target_and_set_phase(u32 object) {
    call_object_findNearestFrontPanelTarget_result found =
        call_object_findNearestFrontPanelTarget(object);

    if (found.r0 != 0) {
        ST8(object + oBattleObject_Param3, (u8)found.r0);
        ST8(object + oBattleObject_Param4, (u8)found.r1);
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, TARGET_FOUND_PHASE);
    } else {
        ST8(object + oBattleObject_CurAction, ACTION_NO_TARGET);
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, PHASE_RESET);
    }
}

Next battle_panelObject_tryTargetAndSetPhase_80C0938(void) {
    try_target_and_set_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runIntroDelayStep_80C0956 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_80C0956;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80C0956 call_PlaySoundEffect_sub_80C0956(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80C0956){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object phase step for battleObject_runIntroDelayStep_80C0956 (080C0956-080C0988).
 * First tick (PhaseInitialized == 0): start the animation, play the sound,
 * arm a 5-tick timer and mark the phase as initialized.
 * Later ticks: count the timer down. When it reaches zero, clear the
 * object's bit 1 in its header flags and advance to phase 8. */
#define SOUND_EFFECT_PHASE_START 0xBE

static void battle_object_phase_step(u32 obj, u32 sound_param) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_CurAnimAndCurAnimCopy, 2);
        /* sound_param (r2) is passed through to PlaySoundEffect unchanged. */
        call_PlaySoundEffect_sub_80C0956(SOUND_EFFECT_PHASE_START, sound_param);
        ST16(obj + oBattleObject_Timer, 5);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
        return;
    }

    s32 timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u16)timer);
    if (timer > 0)
        return;

    u8 flags = LD8(obj + oObjectHeader_Flags);
    ST8(obj + oObjectHeader_Flags, (u8)(flags & ~2u));
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 8);
}

/* battleObject_runIntroDelayStep_80C0956: r5 = object, r2 = sound parameter. r5 and r10 are unchanged. */
Next battleObject_runIntroDelayStep_80C0956(void) {
    battle_object_phase_step(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_jumpUpPhase_80C0988 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_80C0DC2_result_battleObject_jumpUpPhase_80C0988;
/* register form: generated wrapper: battleObject_spawnJitteredEffect_80C0DC2 has no typed C interface yet */
static inline call_sub_80C0DC2_result_battleObject_jumpUpPhase_80C0988 call_sub_80C0DC2_battleObject_jumpUpPhase_80C0988(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_spawnJitteredEffect_80C0DC2);
    return (call_sub_80C0DC2_result_battleObject_jumpUpPhase_80C0988){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_jumpUpPhase_80C0988 (080C0988-080C09C6).
 * Jump-up phase: on the first frame, set the timer, start the upward
 * velocity and mark the phase initialized. Otherwise, apply gravity-free
 * velocity to Z and switch to phase 0xC once the object reaches height 0xA0.
 * Then count the timer down and, when it expires, reset it to 5 and run
 * battleObject_spawnJitteredEffect_80C0DC2 on the object. */
static u32 battleObject_jumpUpPhase(u32 obj) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, 4);
        ST32(obj + oBattleObject_ZVelocity, 0x000F0000u);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    } else {
        u32 z = LD32(obj + oBattleObject_Z) + LD32(obj + oBattleObject_ZVelocity);
        ST32(obj + oBattleObject_Z, z);
        if (((s32)z >> 16) >= 0xA0) {
            ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0xC);
            return obj;
        }
    }

    /* Count the timer down; keep running while it stays positive. */
    s32 timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u16)timer);
    if (timer > 0)
        return obj;

    ST16(obj + oBattleObject_Timer, 5);
    return call_sub_80C0DC2_battleObject_jumpUpPhase_80C0988(obj).r5;
}

/* battleObject_spawnJitteredEffect_80C0DC2 is reached through the generated wrapper; r5 is the only output. */
Next battleObject_jumpUpPhase_80C0988(void) {
    R5 = battleObject_jumpUpPhase(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runBounceStep_80C09C6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_setCoordinatesFromPanels_result_sub_80C09C6;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_sub_80C09C6 call_object_setCoordinatesFromPanels_sub_80C09C6(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_sub_80C09C6){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_80C0DC2_result;
/* register form: generated wrapper: battleObject_spawnJitteredEffect_80C0DC2 has no typed C interface yet */
static inline call_sub_80C0DC2_result call_sub_80C0DC2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_spawnJitteredEffect_80C0DC2);
    return (call_sub_80C0DC2_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Update a bouncing battle object each frame.
 * Manages initialization, vertical movement, ground snap, and phase timer.
 * Returns the (possibly changed) object pointer since battleObject_spawnJitteredEffect_80C0DC2 may
 * move the object to a different slot. */
static u32 update_bounce(u32 obj) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        /* First-time bounce setup: timer=1, flip velocity, load panel coords */
        ST16(obj + oBattleObject_Timer, 1);
        ST32(obj + oBattleObject_ZVelocity, 0 - LD32(obj + oBattleObject_ZVelocity));
        ST16(obj + oBattleObject_PanelXY, LD16(obj + oBattleObject_Param3));
        call_object_setCoordinatesFromPanels_sub_80C09C6(obj);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    } else {
        /* Advance height: Z += ZVelocity */
        u32 z = LD32(obj + oBattleObject_Z);
        u32 z_vel = LD32(obj + oBattleObject_ZVelocity);
        u32 new_z = z + z_vel;
        ST32(obj + oBattleObject_Z, new_z);
        /* ASR by 16 extracts the integer height (signed upper 16 bits) */
        s32 z_high = (s32)new_z >> 16;
        /* BGT uses N==V && Z==0:  N,Z from ASR; V from the ADD */
        bool n = (z_high < 0);
        bool z_is_zero = (z_high == 0);
        bool v_add = ((s32)z >= 0 && (s32)z_vel >= 0 && (s32)new_z < 0) ||
                     ((s32)z < 0 && (s32)z_vel < 0 && (s32)new_z >= 0);
        bool still_above = (n == v_add) && !z_is_zero;

        if (!still_above) {
            /* Landed (or below ground): snap Z, mark phase complete, skip timer */
            ST32(obj + oBattleObject_Z, 0);
            ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0x10);
            return obj;
        }
        /* Still above ground: fall through to timer tick */
    }

    /* Tick the phase timer down */
    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 decremented = timer - 1;
    ST16(obj + oBattleObject_Timer, decremented);
    /* BGT after 32-bit SUBS: equivalent to signed > 0 for 16-bit-range values */
    if ((s32)decremented > 0) {
        return obj;
    }

    /* Timer expired: reset and advance to the next bounce sub-phase */
    ST16(obj + oBattleObject_Timer, 3);
    return call_sub_80C0DC2(obj).r5;
}

/* battleObject_runBounceStep_80C09C6(r5 = object pointer) -> r5 */
Next battleObject_runBounceStep_80C09C6(void) {
    R5 = update_bounce(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runSpawnEffectDelay_80C0A0E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_spawn_t1_0x0_EffectObject_result_sub_80C0A0E;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_80C0A0E call_spawn_t1_0x0_EffectObject_sub_80C0A0E(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_80C0A0E){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object phase update. On the first pass (phase not yet initialized),
 * arm a 5-tick timer, spawn the effect described by the 12-byte parameter block
 * at obj+0x34 (the Y position gets +0x140000), and mark the object as
 * initialized. On later passes, count the timer down and, when it reaches zero,
 * switch the current action to 8 and clear the phase.
 * Returns the object pointer (r5); the effect spawn may have changed it. */
static u32 update_battle_object(u32 obj) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        u32 params = obj + 0x34;
        u32 effect_pos_y = LD32(params + 8) + (0x14u << 16);
        ST16(obj + oBattleObject_Timer, 5);

        obj = call_spawn_t1_0x0_EffectObject_sub_80C0A0E(LD32(params), LD32(params + 4),
                                             effect_pos_y, 0x26).r5;

        ST8(obj + oObjectHeader_Flags,
            (u8)(LD8(obj + oObjectHeader_Flags) | 2));
        ST8(obj + oBattleObject_PhaseInitialized, 4);
        return obj;
    }

    /* Count the timer down; keep going while it is still above zero. */
    s32 remaining = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u16)remaining);
    if (remaining > 0)
        return obj;

    ST8(obj + oBattleObject_CurAction, 8);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    return obj;
}

/* battleObject_runSpawnEffectDelay_80C0A0E(r5 = battle object) -> r5 */
Next battleObject_runSpawnEffectDelay_80C0A0E(void) {
    R5 = update_battle_object(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseHandler_80C0A4C ── */
/* Phase handler dispatch for a battle object: looks up the handler by the
 * object's current phase and tail-calls it. The handler runs with SP four
 * bytes below the caller's SP (one slot below LR's slot) and the saved LR
 * is consumed by the pop, so control returns straight to battleObject_dispatchPhaseHandler_80C0A4C's
 * caller; the handler's r5/r8-r12 leak back as outputs. */
static u32 phase_handler_addr(u32 phase) {
    return LD32(A_off_80C0A60 + phase);
}

Next battleObject_dispatchPhaseHandler_80C0A4C(void) {
    u32 phase = LD8(R5 + oBattleObject_CurPhase);
    /* register form: the handler is dispatched through the table at
     * off_80C0A60 with bx, which means it runs with a shifted SP and the
     * guest-link slot populated for the pop {pc} to return to the caller. */
    SP -= 4;
    ST32(SP, LR);
    R0 = phase;
    R1 = phase_handler_addr(phase);
    GUEST_CALL_ADDR(R1);
    SP += 4;
    RETURN_TO_CALLER();
}

/* ── advancePhase3ToPhase4_80C0A6C ── */
/* Phase 3 -> 4 transition for a battle object (r5 = object).
 * First call: set the animation to 3, load the timer with 9, and mark the phase as
 * initialized (4). Later calls: count the timer down, and once it has run out, move
 * the object to phase 4. Leaves r0, the flags and the callee-saved registers alone. */
static void advance_phase3_to_phase4(u32 obj) {
    s32 timer;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST8(obj + oBattleObject_CurAnim, 3);
        ST16(obj + oBattleObject_Timer, 9);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
        return;
    }

    timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u16)timer);
    if (timer > 0)
        return;

    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 4);
}

/* advancePhase3ToPhase4_80C0A6C: r5 = object, returns nothing. */
Next advancePhase3ToPhase4_80C0A6C(void) {
    advance_phase3_to_phase4(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_shootAtFrontPanel_80C0A90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result call_spawn_t1_0x5_tempAttackObject_80B8E30(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result){ R0, R3, R4, R5, R6 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_sub_80C0A90;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_sub_80C0A90 call_object_getFrontDirection_sub_80C0A90(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_sub_80C0A90){ R0 };
}

typedef struct { u32 r5; } call_sub_80C0D98_result;
/* register form: generated wrapper: battleObject_spawnDimmingCollisionRegion_80C0D98 has no typed C interface yet */
static inline call_sub_80C0D98_result call_sub_80C0D98(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_spawnDimmingCollisionRegion_80C0D98);
    return (call_sub_80C0D98_result){ R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80C0A90;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80C0A90 call_PlaySoundEffect_sub_80C0A90(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80C0A90){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* Attack object shooter. On its first frame (PhaseInitialized == 0) it spawns
 * the attack object, arms the shot timers and fires at the panel in front.
 * On later frames it animates, plays the shot sound on animation frame 1, and
 * counts the timers down, firing again each time the shot timer runs out. */

/* Spawn parameter packed into three bytes. The original's Param1 == 4 branch
 * sets the high byte to 1 and then back to 0, so the value is always 0x010512. */
#define SHOT_SPAWN_PARAM 0x010512u
#define SHOT_SOUND       0xBFu
#define CHILD_SLOT_OFFSET 0x6Cu  /* spawn-result slot inside the battle object */

/* Aim one panel ahead of the object's front direction and fire there. */
static void fire_at_front_panel(u32 obj) {
    u32 front = call_object_getFrontDirection_sub_80C0A90(obj).r0;
    u32 target_x = front + LD8(obj + oBattleObject_PanelX);
    u32 target_y = LD8(obj + oBattleObject_PanelY);
    call_sub_80C0D98(target_x, target_y, obj);
}

/* First frame: spawn the attack object, arm the timers, fire the first shot. */
static void shot_start(u32 arg1, u32 arg2, u32 arg3, u32 obj) {
    u32 param1 = LD8(obj + oBattleObject_Param1);
    u32 attack = call_spawn_t1_0x5_tempAttackObject_80B8E30(
        param1, arg1, arg2, arg3, SHOT_SPAWN_PARAM, obj, obj + CHILD_SLOT_OFFSET).r0;

    /* Flag bit 4 on the new attack object. */
    ST8(attack + oObjectHeader_Flags,
        LD8(attack + oObjectHeader_Flags) | 0x10u);

    ST16(obj + oBattleObject_Timer, 10);
    ST16(obj + oBattleObject_Timer2, 3);

    /* Param1 is read again here, as the original does after the spawn. */
    u32 shots_left = 1;
    if (LD8(obj + oBattleObject_Param1) == 5)
        shots_left = 3;
    ST32(obj + oBattleObject_ExtraVars, shots_left);

    fire_at_front_panel(obj);
    ST8(obj + oBattleObject_PhaseInitialized, 4);
}

/* Later frames: animate, play the sound on frame 1, count the timers down. */
static void shot_countdown(u32 arg2, u32 obj) {
    /* Animation counter wraps at 8. */
    u32 anim = (LD32(obj + (oBattleObject_ExtraVars + 8)) + 1) & 7u;
    ST32(obj + (oBattleObject_ExtraVars + 8), anim);
    if (anim == 1)
        call_PlaySoundEffect_sub_80C0A90(SHOT_SOUND, arg2);

    /* Frame timer: 32-bit signed result, as the original's bgt sees it. */
    s32 frame_timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, frame_timer);
    if (frame_timer > 0)
        return;

    ST16(obj + oBattleObject_Timer, 10);

    /* Shot timer: when it is still positive, fire again. */
    s32 shot_timer = (s32)LD16(obj + oBattleObject_Timer2) - 1;
    ST16(obj + oBattleObject_Timer2, shot_timer);
    if (shot_timer > 0) {
        fire_at_front_panel(obj);
        return;
    }

    /* Shot timer ran out: spend one of the remaining shots. */
    u32 shots_left = LD32(obj + oBattleObject_ExtraVars) - 1;
    ST32(obj + oBattleObject_ExtraVars, shots_left);
    if (shots_left != 0) {
        ST16(obj + oBattleObject_Timer2, 3);
        fire_at_front_panel(obj);
        ST8(obj + oBattleObject_CurAnimCopy, 0xFF);
        return;
    }

    /* No shots left: move on to phase 8. */
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 8);
}

static void battle_object_tick(u32 arg1, u32 arg2, u32 arg3, u32 obj) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0)
        shot_start(arg1, arg2, arg3, obj);
    else
        shot_countdown(arg2, obj);
}

Next battleObject_shootAtFrontPanel_80C0A90(void) {
    battle_object_tick(R1, R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseTimer_80C0B4A ── */
/* Per-frame phase update for a battle object (r5 = object pointer).
 * First frame of a phase: reset the animation and extra var, arm a 10-frame timer,
 * and mark the phase as initialized. Later frames: count the timer down, and when it
 * runs out, switch the action to 0x0C and clear the phase. */
#define PHASE_INIT_TIMER_FRAMES 10
#define PHASE_INITIALIZED_VALUE 4
#define PHASE_EXPIRED_ACTION    0x0C

static void update_battle_object_phase(u32 obj) {
    u8 phase_initialized = LD8(obj + oBattleObject_PhaseInitialized);

    if (phase_initialized == 0) {
        /* First frame of this phase: reset state and arm the timer */
        ST8(obj + oBattleObject_CurAnim, 0);
        ST32(obj + (oBattleObject_ExtraVars + 0xC), 0);
        ST16(obj + oBattleObject_Timer, PHASE_INIT_TIMER_FRAMES);
        ST8(obj + oBattleObject_PhaseInitialized, PHASE_INITIALIZED_VALUE);
        return;
    }

    /* Count the timer down; the stored value is 16 bits wide */
    s32 remaining = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u16)remaining);
    if (remaining > 0)
        return;

    /* Timer expired: advance to the expired action and clear the phase */
    ST8(obj + oBattleObject_CurAction, PHASE_EXPIRED_ACTION);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
}

/* battleObject_tickPhaseTimer_80C0B4A(r5 = battle object) */
Next battleObject_tickPhaseTimer_80C0B4A(void) {
    update_battle_object_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseTick_80C0B76 ── */
/* battleObject_dispatchPhaseTick_80C0B76: per-phase tick dispatcher for a battle object.
 *
 * Reads the object's CurPhase byte, looks the phase up in the two-entry
 * handler table at off_80C0B88 and tail-calls that handler with
 * r0 = phase, r1 = the handler's own address and r2 = the caller's r2.
 * The original reaches the handler through "mov lr, pc; bx r1" so the
 * handler returns straight back to this function's caller; whatever the
 * handler leaves in r5 and r8-r12 is what the caller sees. */

/* register form: the phase handler is reached through its table address
 * (mov lr, pc; bx r1), which no call_NAME wrapper covers, and it is
 * entered with r0 = phase, r1 = its own address, r2 = the caller's r2. */
static void call_phase_handler_sub_80C0B76(u32 phase, u32 handler, u32 arg2) {
    R0 = phase;
    R1 = handler;
    R2 = arg2;
    GUEST_CALL_ADDR(handler);
}

/* Run the battle object's phase handler. The handler's register results
 * (r5, r8-r12) stay in the guest register file, so nothing is returned. */
static void run_phase_handler_sub_80C0B76(u32 objPtr, u32 arg2) {
    u32 phase = LD8(objPtr + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80C0B88 + phase);
    call_phase_handler_sub_80C0B76(phase, handler, arg2);
}

Next battleObject_dispatchPhaseTick_80C0B76(void) {
    run_phase_handler_sub_80C0B76(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickHitReact_80C0B90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect_battleObject_tickHitReact_80C0B90(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the hit-react tick: the battle object pointer and r10, as the caller expects them. */
typedef struct {
    u32 r5;
    u32 r10;
} HitReactRegs;

/* Hit-react state machine for one battle object.
 * Phase 0 (not yet initialized): start the hit animation, play sound 0xBE, and arm a 5-tick timer.
 * Otherwise: count the timer down; when it runs out, clear the "hit reacting" flag and move on. */
static HitReactRegs tickHitReact(u32 r2, u32 r5, u32 r10) {
    HitReactRegs out = { r5, r10 };

    if (LD8(r5 + oBattleObject_PhaseInitialized) == 0) {
        ST16(r5 + oBattleObject_CurAnimAndCurAnimCopy, 2);

        /* The callee may change r5 and r10, so continue with the values it returns. */
        call_PlaySoundEffect_result snd = call_PlaySoundEffect_battleObject_tickHitReact_80C0B90(0xBE, r2);
        out.r5 = snd.r5;
        out.r10 = snd.r10;

        ST16(out.r5 + oBattleObject_Timer, 5);
        ST8(out.r5 + oBattleObject_PhaseInitialized, 4);
        return out;
    }

    /* Count the timer down. The branch is taken only while the new value is still positive. */
    s32 timer = (s32)LD16(r5 + oBattleObject_Timer) - 1;
    ST16(r5 + oBattleObject_Timer, (u16)timer);
    if (timer > 0)
        return out;

    /* Timer expired: clear the hit-reacting bit and advance the phase. */
    u8 flags = LD8(r5 + oObjectHeader_Flags);
    ST8(r5 + oObjectHeader_Flags, (u8)(flags & ~2u));
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, 4);
    return out;
}

/* battleObject_tickHitReact_80C0B90(r2, r5, r10 as on entry) -> r5, r10 */
Next battleObject_tickHitReact_80C0B90(void) {
    HitReactRegs out = tickHitReact(R2, R5, R10);
    R5 = out.r5;
    R10 = out.r10;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseStep_80C0C04 ── */
/* Call the guest handler at 'handler' with r0 = phase and r1 = handler address.
 * The original's `mov lr, pc; bx r1` is the call; the helper is register form
 * because it is a call through a code address. */
static void call_phase_handler(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle object's current phase.
 * The handler table is indexed by the phase byte, not scaled by 4. */
static void run_battle_object_phase_sub_80C0C04(u32 battle_object) {
    u32 phase = LD8(battle_object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80C0C18 + phase);
    call_phase_handler(phase, handler);
}

/* battleObject_dispatchPhaseStep_80C0C04(r5 = battle object) -> r5 r8 r9 r10 r11 r12 as the handler leaves them.
 * The original's push {lr} / pop {pc} is replaced by RETURN_TO_CALLER(). */
Next battleObject_dispatchPhaseStep_80C0C04(void) {
    run_battle_object_phase_sub_80C0C04(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhase3_80C0C20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_80E1332_result;
/* register form: generated wrapper: sub_80E1332 has no typed C interface yet */
static inline call_sub_80E1332_result call_sub_80E1332(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(sub_80E1332);
    return (call_sub_80E1332_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_tickPhase3_80C0C20 (080C0C20-080C0C48): phase 3 of a battle object.
 * On first entry, set a 10-frame timer and mark the phase as initialized.
 * Afterwards, count the timer down. When it reaches zero, call the related
 * object's handler with r1 = 0 and advance the current phase to 4. */

#define PHASE3_START_TIMER     10
#define PHASE_INITIALIZED_FLAG 4
#define PHASE_NEXT             4

static void tick_phase3(u32 obj, u32 r2, u32 r3, u32 r4) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        /* First frame of the phase: arm the timer and mark it initialized. */
        ST16(obj + oBattleObject_Timer, PHASE3_START_TIMER);
        ST8(obj + oBattleObject_PhaseInitialized, PHASE_INITIALIZED_FLAG);
        return;
    }

    /* Count down. Keep signed arithmetic so that a timer already at 0 goes negative. */
    s32 timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u16)timer);
    if (timer > 0)
        return;

    /* Timer expired: run the related object's handler, then advance the phase. */
    call_sub_80E1332(LD32(obj + oBattleObject_RelatedObject1Ptr), 0, r2, r3, r4);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, PHASE_NEXT);
}

Next battleObject_tickPhase3_80C0C20(void) {
    tick_phase3(R5, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnSubObjectThenTimedDestroy_80C0C48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_baitSlotToByteOffset_80E199A has no typed C interface yet */
static inline u32 call_sub_80E199A(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_baitSlotToByteOffset_80E199A);
    return R0;
}

/* register form: generated wrapper: battle_spawnPanelChildObject_80CE224 has no typed C interface yet */
static inline void call_sub_80CE224(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnPanelChildObject_80CE224);
}

/* Phase step for a battle object (battleObject_spawnSubObjectThenTimedDestroy_80C0C48).
 * Phase not yet initialized: compute the damage result, call the related
 * object's setup routine (battle_spawnPanelChildObject_80CE224) with the object's direction angle and
 * move sub-state, then arm a 90-frame timer and mark the phase as initialized (4).
 * Phase initialized: count the timer down, and when it runs out, switch the
 * object to CUR_STATE_DESTROY.
 * ctx2..ctx4 are the caller's r2..r4, passed through unchanged to battle_spawnPanelChildObject_80CE224.
 * Returns the object pointer unchanged (the original leaves r5 as it was). */
static u32 battle_object_phase_step_sub_80C0C48(u32 object, u32 ctx2, u32 ctx3, u32 ctx4) {
    if (LD8(object + oBattleObject_PhaseInitialized) == 0) {
        u32 damage_result = call_sub_80E199A(LD16(object + oBattleObject_Damage));
        u32 direction_angle = LD8(object + oBattleObject_DirectionAngle);
        u32 move_sub_state = LD8(object + oBattleObject_MoveSubState);
        u32 related_object = LD32(object + oBattleObject_RelatedObject1Ptr);

        call_sub_80CE224(direction_angle, move_sub_state, ctx2, ctx3, ctx4,
                         related_object, damage_result);

        ST16(object + oBattleObject_Timer, 0x5A);   /* 90 frames */
        ST8(object + oBattleObject_PhaseInitialized, 4);
    } else {
        s32 timer = (s32)LD16(object + oBattleObject_Timer) - 1;
        ST16(object + oBattleObject_Timer, (u16)timer);
        if (timer <= 0)
            ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized,
                 CUR_STATE_DESTROY);
    }
    return object;
}

/* battleObject_spawnSubObjectThenTimedDestroy_80C0C48: r2 r3 r4 r5 (in) -> r5 (out). r6 is preserved. */
Next battleObject_spawnSubObjectThenTimedDestroy_80C0C48(void) {
    u32 entry_r6 = R6;
    R5 = battle_object_phase_step_sub_80C0C48(R5, R2, R3, R4);
    /* The battle_spawnPanelChildObject_80CE224 wrapper leaves r6 holding the damage result, so restore
     * the entry value, as the original's pop {r6,pc} does. */
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_freeAndClear_80C0C8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result call_object_freeMemory(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the byte that the object's extra-vars pointer refers to, then free the object's memory.
 * Returns the object pointer as object_freeMemory leaves it in r5. */
static u32 clear_extra_byte_and_free(u32 object) {
    u32 extra_ptr = LD32(object + (oBattleObject_ExtraVars + 4));
    ST8(extra_ptr, 0);
    return call_object_freeMemory(object).r5;
}

/* battleObject_freeAndClear_80C0C8C(r5 = object) -> r5 */
Next battleObject_freeAndClear_80C0C8C(void) {
    R5 = clear_extra_byte_and_free(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnDimmingCollisionRegion_80C0D98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_object_spawnDimmingCollisionRegion_result;
/* register form: generated wrapper: object_spawnDimmingCollisionRegion has no typed C interface yet */
static inline call_object_spawnDimmingCollisionRegion_result call_object_spawnDimmingCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnDimmingCollisionRegion);
    return (call_object_spawnDimmingCollisionRegion_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawns the dimming collision region for a battle object. The region
 * parameters are fixed; the object's damage-counter disabler is read
 * from the object and passed along. The callee's r5 is left in place. */
static void spawn_dimming_collision_region(u32 arg0, u32 arg1, u32 battleObject) {
    u32 counterDisabler = LD32(battleObject + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    call_object_spawnDimmingCollisionRegion(arg0, arg1, 0, 0x140000, 0x4050001,
                                            battleObject, counterDisabler, 3);
}

/* battleObject_spawnDimmingCollisionRegion_80C0D98(r0, r1, r5 = battle object); r5 is left as the callee leaves it. */
Next battleObject_spawnDimmingCollisionRegion_80C0D98(void) {
    spawn_dimming_collision_region(R0, R1, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_applyWobbleColorShader_80C0DB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setColorShader_result_sub_80C0DB0;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_sub_80C0DB0 call_sprite_setColorShader_sub_80C0DB0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_sub_80C0DB0){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Passes the object's wobble/effect timer, scaled by 1057 (the original's
 * shift-and-add chain computes timer * 33 * 32 + timer), as the shader
 * index to sprite_setColorShader. The object pointer is passed through as r5. */
static void set_wobble_color_shader(u32 object) {
    u32 timer = LD8(object + oBattleObject_WobbleOrEffectTimer);
    u32 shader_index = timer * 1057u;
    call_sprite_setColorShader_sub_80C0DB0(shader_index, object);
}

/* No outputs: r0, r1, r3 and the flags are clobbers. */
Next battleObject_applyWobbleColorShader_80C0DB0(void) {
    set_wobble_color_shader(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnJitteredEffect_80C0DC2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r6, r7; } call_AddRandomVarianceToTwoCoords_result;
/* register form: generated wrapper: AddRandomVarianceToTwoCoords has no typed C interface yet */
static inline call_AddRandomVarianceToTwoCoords_result call_AddRandomVarianceToTwoCoords(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(AddRandomVarianceToTwoCoords);
    return (call_AddRandomVarianceToTwoCoords_result){ R1, R2, R3, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_spawn_t1_0x0_EffectObject_result_sub_80C0DC2;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_80C0DC2 call_spawn_t1_0x0_EffectObject_sub_80C0DC2(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_80C0DC2){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define EFFECT_VARIANCE 0x10  /* random spread applied to the effect's position */
#define EFFECT_ID       0x26  /* effect object to spawn */

/* Spawn effect 0x26 at a randomly jittered point around a battle object.
 * Only X and Z go through the variance routine; Y is used as it is.
 * The registers and flags left behind are those of the spawn call. */
static void spawn_effect_near_object(u32 object) {
    u32 x = LD32(object + oBattleObject_X);
    u32 y = LD32(object + oBattleObject_Y);
    u32 z = LD32(object + oBattleObject_Z);

    call_AddRandomVarianceToTwoCoords_result jittered =
        call_AddRandomVarianceToTwoCoords(EFFECT_VARIANCE, x, z);

    call_spawn_t1_0x0_EffectObject_sub_80C0DC2(jittered.r1, y, jittered.r3, EFFECT_ID);
}

/* battleObject_spawnJitteredEffect_80C0DC2(r5 = battle object) */
Next battleObject_spawnJitteredEffect_80C0DC2(void) {
    spawn_effect_near_object(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80C0DD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType1_result;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result call_object_spawnType1(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result){ R4, R5, R6, R7 };
}

/* sub_80C0DD8: spawn a type-0x2C object at a panel and link it to `source`.
 * Entry: r0 = panel x, r1 = panel y (also the spawn's x argument), r2 = y, r3 = z,
 * r4 = params, r5 = source object. The spawn's returned r6 and r7 are stored
 * as they come back. Nothing is written when the spawn returns NULL. */
static void spawn_and_link_object(u32 panel_x, u32 panel_y, u32 y, u32 z, u32 params, u32 source) {
    call_object_spawnType1_result spawned = call_object_spawnType1(0x2C, panel_y, y, z, params);
    u32 obj = spawned.r5;
    if (obj == 0)
        return;

    ST8(obj + oBattleObject_PanelX, panel_x);
    ST8(obj + oBattleObject_DirectionAngle, panel_x);
    ST8(obj + oBattleObject_PanelY, panel_y);
    ST8(obj + oBattleObject_MoveSubState, panel_y);
    ST16(obj + oBattleObject_AllianceAndDirectionFlip,
         LD16(source + oBattleObject_AllianceAndDirectionFlip));
    ST32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler, spawned.r6);
    ST32(obj + oBattleObject_RelatedObject1Ptr, source);
    ST32(obj + (oBattleObject_ExtraVars + 4), spawned.r7);
    ST8(spawned.r7, 1);
}

Next sub_80C0DD8(void) {
    u32 entry_r3 = R3;
    u32 source = R5;
    spawn_and_link_object(R0, R1, R2, entry_r3, R4, source);
    /* register form: the spawn wrapper leaves R3 and R5 at the callee's values;
     * the original pops its saved r3 and r5 back, so restore them here */
    R3 = entry_r3;
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── t1_0x2d_80C0E04 ── */
/* t1_0x2d_80C0E04 — battle object state dispatcher.
 *
 * r5 holds a battle object. The object's current-state byte selects a
 * handler from the table at off_80C0E18:
 *   state 0 -> battleObject_spawnOrUpdateFromRelated_80C0E24
 *   state 1 -> battleObject_timedTeardownState_80C0EE2
 *   state 2 -> object_freeMemory
 * The handler is entered with the state byte in r0 and the table entry
 * (the handler's own address) in r1, exactly as the original's
 * "ldr r1, [r1,r0]; mov lr, pc; bx r1" sequence leaves them. The caller's
 * r5-r12 stay live throughout, so whatever the handler leaves in
 * r5/r8-r12 is this function's result; those registers are never touched
 * by any C code here and simply pass through the guest register file.
 */

/* register form: the handler is reached through a code address read from
 * the state table (the original's "mov lr, pc; bx r1" idiom), so the call
 * must go through GUEST_CALL_ADDR. The handler must also see the caller's
 * live r5-r12, which no typed parameter passing can express — they are
 * left untouched in the guest registers and read back by the callee. */
static void run_state_handler(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80C0E18 + state);

    R0 = state;      /* handler argument: the object's current state */
    R1 = handler;    /* the original leaves the table entry in r1 as well */
    GUEST_CALL_ADDR(handler);
}

Next t1_0x2d_80C0E04(void) {
    run_state_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOrUpdateFromRelated_80C0E24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_spawnOrUpdateFromRelated_80C0E24;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_spawnOrUpdateFromRelated_80C0E24 call_unpackVerActorTyAndAIIdx_800F29C_battleObject_spawnOrUpdateFromRelated_80C0E24(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_spawnOrUpdateFromRelated_80C0E24){ R0, R2 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_spawnOrUpdateFromRelated_80C0E24;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_spawnOrUpdateFromRelated_80C0E24 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_spawnOrUpdateFromRelated_80C0E24(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_spawnOrUpdateFromRelated_80C0E24){ R0, R6 };
}

typedef struct { u32 r1, r2; } call_chip_class_lookup_800FC9E_result_battleObject_spawnOrUpdateFromRelated_80C0E24;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result_battleObject_spawnOrUpdateFromRelated_80C0E24 call_chip_class_lookup_800FC9E_battleObject_spawnOrUpdateFromRelated_80C0E24(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result_battleObject_spawnOrUpdateFromRelated_80C0E24){ R1, R2 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load_battleObject_spawnOrUpdateFromRelated_80C0E24(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData_battleObject_spawnOrUpdateFromRelated_80C0E24(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow_battleObject_spawnOrUpdateFromRelated_80C0E24(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

typedef struct { u32 r0, r1, r2, r4, r6, r7; } call_battle_pickPaletteIndexForNavi_801002C_result;
/* register form: generated wrapper: battle_pickPaletteIndexForNavi_801002C has no typed C interface yet */
static inline call_battle_pickPaletteIndexForNavi_801002C_result call_battle_pickPaletteIndexForNavi_801002C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickPaletteIndexForNavi_801002C);
    return (call_battle_pickPaletteIndexForNavi_801002C_result){ R0, R1, R2, R4, R6, R7 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result call_sprite_setPalette_battleObject_spawnOrUpdateFromRelated_80C0E24(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result){ R3 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8011420_result;
/* register form: generated wrapper: sub_8011420 has no typed C interface yet */
static inline call_sub_8011420_result call_sub_8011420(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_8011420);
    return (call_sub_8011420_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; } call_object_getFlip_result;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result call_object_getFlip_battleObject_spawnOrUpdateFromRelated_80C0E24(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result){ R0 };
}

typedef struct { u32 r2, r3; } call_sprite_setFlip_result_battleObject_spawnOrUpdateFromRelated_80C0E24;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_spawnOrUpdateFromRelated_80C0E24 call_sprite_setFlip_battleObject_spawnOrUpdateFromRelated_80C0E24(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_spawnOrUpdateFromRelated_80C0E24){ R2, R3 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_80C0EE2_result;
/* register form: generated wrapper: battleObject_timedTeardownState_80C0EE2 has no typed C interface yet */
static inline call_sub_80C0EE2_result call_sub_80C0EE2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_timedTeardownState_80C0EE2);
    return (call_sub_80C0EE2_result){ R5, R8, R9, R10, R11, R12 };
}

#define ACTOR_TYPE_NAVI        2
#define NAVI_STAT_29           0x29
#define NAVI_STAT_2C           0x2C
#define OBJECT_POSITION_OFFSET 0x34   /* three words: x, y, z */

/* Set up a new object that mirrors its parent (RelatedObject1), then move it to the
 * update state and run the first update.  Only a navi parent gets a sprite. */
static void spawn_from_related(u32 self) {
    u32 parent = LD32(self + oBattleObject_RelatedObject1Ptr);
    u32 actorType = call_unpackVerActorTyAndAIIdx_800F29C_battleObject_spawnOrUpdateFromRelated_80C0E24(LD16(parent + oBattleObject_NameID)).r0;
    ST32(self + oBattleObject_ExtraVars, actorType);

    if (actorType == ACTOR_TYPE_NAVI) {
        /* load the sprite chosen by two of the parent's navi stats */
        u32 statsOwner = LD32(self + oBattleObject_RelatedObject1Ptr);
        u32 stat2C = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_spawnOrUpdateFromRelated_80C0E24(NAVI_STAT_2C, statsOwner).r0;
        u32 stat29 = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_spawnOrUpdateFromRelated_80C0E24(NAVI_STAT_29, statsOwner).r0;
        call_chip_class_lookup_800FC9E_result_battleObject_spawnOrUpdateFromRelated_80C0E24 sprite = call_chip_class_lookup_800FC9E_battleObject_spawnOrUpdateFromRelated_80C0E24(stat29, stat2C);
        call_sprite_load_battleObject_spawnOrUpdateFromRelated_80C0E24(0x80, sprite.r1, sprite.r2, self);
        call_sprite_loadAnimationData_battleObject_spawnOrUpdateFromRelated_80C0E24(self);
        call_sprite_hasShadow_battleObject_spawnOrUpdateFromRelated_80C0E24(self);
        ST8(self + oObjectHeader_Flags, LD8(self + oObjectHeader_Flags) | 2);

        /* take over the parent's position */
        u32 source = LD32(self + oBattleObject_RelatedObject1Ptr) + OBJECT_POSITION_OFFSET;
        u32 x = LD32(source);
        u32 y = LD32(source + 4);
        u32 z = LD32(source + 8);
        ST32(self + OBJECT_POSITION_OFFSET, x);
        ST32(self + OBJECT_POSITION_OFFSET + 4, y);
        ST32(self + OBJECT_POSITION_OFFSET + 8, z);

        u32 palette = call_battle_pickPaletteIndexForNavi_801002C(parent).r0;
        u32 paletteR3 = call_sprite_setPalette_battleObject_spawnOrUpdateFromRelated_80C0E24(palette, self).r3;   /* passed on to sub_8011420 */

        if (LD32(self + oBattleObject_ExtraVars) == ACTOR_TYPE_NAVI) {
            statsOwner = LD32(self + oBattleObject_RelatedObject1Ptr);
            stat2C = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_spawnOrUpdateFromRelated_80C0E24(NAVI_STAT_2C, statsOwner).r0;
            stat29 = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_spawnOrUpdateFromRelated_80C0E24(NAVI_STAT_29, statsOwner).r0;
            self = call_sub_8011420(stat29, stat2C, 1, paletteR3, self).r5;

            statsOwner = LD32(self + oBattleObject_RelatedObject1Ptr);
            if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_spawnOrUpdateFromRelated_80C0E24(NAVI_STAT_2C, statsOwner).r0 != 0) {
                u32 companion = LD32(self + oBattleObject_RelatedObject2Ptr);
                if (companion != 0) {
                    ST8(companion + oBattleObject_Param3, 1);
                    ST8(companion + oObjectHeader_Flags, LD8(companion + oObjectHeader_Flags) | 0x14);
                }
            }
        }

        /* face the same way and pick the animation; 0xFF forces it to restart */
        call_sprite_setFlip_battleObject_spawnOrUpdateFromRelated_80C0E24(call_object_getFlip_battleObject_spawnOrUpdateFromRelated_80C0E24(self).r0, self);
        ST8(self + oBattleObject_CurAnim, 3 + LD8(self + oBattleObject_Param4));
        ST8(self + oBattleObject_CurAnimCopy, 0xFF);
    }

    ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    call_sub_80C0EE2(self);   /* leaves r5 and r8-r12 as this function returns them */
}

/* battleObject_spawnOrUpdateFromRelated_80C0E24(r5 = object) */
Next battleObject_spawnOrUpdateFromRelated_80C0E24(void) {
    spawn_from_related(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_timedTeardownState_80C0EE2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_objectCleanup_result;
/* register form: generated wrapper: battle_objectCleanup has no typed C interface yet */
static inline call_battle_objectCleanup_result call_battle_objectCleanup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_objectCleanup);
    return (call_battle_objectCleanup_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_80E146C_result;
/* register form: generated wrapper: sub_80E146C has no typed C interface yet */
static inline call_sub_80E146C_result call_sub_80E146C(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_80E146C);
    return (call_sub_80E146C_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1; bool v; } call_unpackVerActorTyAndAIIdx_800F29C_result;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result call_unpackVerActorTyAndAIIdx_800F29C(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result){ R0, R1, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_runObjectTeardownByNameID_result;
/* register form: generated wrapper: battle_runObjectTeardownByNameID has no typed C interface yet */
static inline call_battle_runObjectTeardownByNameID_result call_battle_runObjectTeardownByNameID(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_runObjectTeardownByNameID);
    return (call_battle_runObjectTeardownByNameID_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_killObjectWithDependents_result;
/* register form: generated wrapper: battle_killObjectWithDependents has no typed C interface yet */
static inline call_battle_killObjectWithDependents_result call_battle_killObjectWithDependents(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_killObjectWithDependents);
    return (call_battle_killObjectWithDependents_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_flagSelfAndRelatedForRemoval_result;
/* register form: generated wrapper: battle_flagSelfAndRelatedForRemoval has no typed C interface yet */
static inline call_battle_flagSelfAndRelatedForRemoval_result call_battle_flagSelfAndRelatedForRemoval(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_flagSelfAndRelatedForRemoval);
    return (call_battle_flagSelfAndRelatedForRemoval_result){ R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_updateSpriteTimestop_result;
/* register form: generated wrapper: object_updateSpriteTimestop has no typed C interface yet */
static inline call_object_updateSpriteTimestop_result call_object_updateSpriteTimestop(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteTimestop);
    return (call_object_updateSpriteTimestop_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ExtraVars value that selects the "clean up / kill with dependents" handling
 * of the related object */
#define RELATED_KIND_WITH_DEPENDENTS 2

/* Frames to wait before the related object is torn down */
#define TEARDOWN_DELAY_FRAMES 4

/* Battle object update: wait a few frames, tear down the related object,
 * then switch this object to its destroy state. */
static void update_related_object_teardown(u32 self) {
    if (LD8(self + oBattleObject_PhaseInitialized) == 0) {
        /* First frame: with Param4 set, the related object is removed right away */
        if (LD8(self + oBattleObject_Param4) != 0) {
            u32 related = LD32(self + oBattleObject_RelatedObject1Ptr);
            if (LD32(self + oBattleObject_ExtraVars) == RELATED_KIND_WITH_DEPENDENTS)
                call_battle_objectCleanup(related, 0);
            else
                call_sub_80E146C(related);
        }
        ST16(self + oBattleObject_Timer, TEARDOWN_DELAY_FRAMES);
        ST8(self + oBattleObject_PhaseInitialized, 4);
    }

    s32 timer = (s32)LD16(self + oBattleObject_Timer) - 1;
    ST16(self + oBattleObject_Timer, timer);

    if (timer <= 0) {
        /* Clear flag bit 1 of the object header */
        ST8(self + oObjectHeader_Flags, LD8(self + oObjectHeader_Flags) & ~2);

        /* Run the name-specific teardown for the related object */
        u32 related = LD32(self + oBattleObject_RelatedObject1Ptr);
        call_unpackVerActorTyAndAIIdx_800F29C_result name =
            call_unpackVerActorTyAndAIIdx_800F29C(LD16(related + oBattleObject_NameID));
        self = call_battle_runObjectTeardownByNameID(name.r0, name.r1, self).r5;

        /* Without Param4, the related object has not been removed yet */
        if (LD8(self + oBattleObject_Param4) == 0) {
            if (LD32(self + oBattleObject_ExtraVars) == RELATED_KIND_WITH_DEPENDENTS)
                call_battle_killObjectWithDependents(related);
            else
                call_battle_flagSelfAndRelatedForRemoval(related);
        }

        ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    }

    call_object_updateSpriteTimestop(self);
}

/* battleObject_timedTeardownState_80C0EE2(r5 = battle object) */
Next battleObject_timedTeardownState_80C0EE2(void) {
    update_related_object_teardown(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObjType2d ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_object_spawnType1_result_battle_spawnLinkedObjType2d;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result_battle_spawnLinkedObjType2d call_object_spawnType1_battle_spawnLinkedObjType2d(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result_battle_spawnLinkedObjType2d){ R3, R4, R5, R6, R7 };
}

/* Results of battle_spawnLinkedObjType2d: r0 (the new object or 0), r1, r2, r5. */
typedef struct {
    u32 obj;
    u32 r1;
    u32 r2;
    u32 r5;
} LinkedSpawnResult;

/* Spawns a type-0x2D battle object. If the spawn succeeded, links the new object
 * to its parent and copies the parent's alliance/direction flags.
 * The original pops its saved registers in the wrong order, so the caller's r0 (parent)
 * comes back in r1 and the caller's r1 (param) comes back in r2. */
static LinkedSpawnResult spawn_linked_obj_type2d(u32 parent, u32 param, u32 y, u32 z,
                                                 u32 params, u32 callerR5) {
    LinkedSpawnResult res;
    u32 obj = call_object_spawnType1_battle_spawnLinkedObjType2d(0x2D, param, y, z, params).r5;

    res.obj = obj;
    res.r1 = parent;
    res.r2 = param;
    res.r5 = callerR5;

    if (obj == 0)
        return res;   /* spawn failed: nothing to link */

    ST32(obj + oBattleObject_RelatedObject1Ptr, parent);
    ST8(obj + oBattleObject_Param4, (u8)param);
    res.r2 = LD16(parent + oBattleObject_AllianceAndDirectionFlip);
    ST16(obj + oBattleObject_AllianceAndDirectionFlip, res.r2);
    return res;
}

/* battle_spawnLinkedObjType2d(r0 = parent, r1 = param, r2 = y, r3 = z, r4 = params, r5)
 * -> r0 r1 r2 r5. The original's "mov r0, r5" (low registers, flag-setting form)
 * sets N and Z from the object pointer and clears C and V, which is what the
 * adapter reproduces with SET_FLAGS_ADD(obj, 0). */
Next battle_spawnLinkedObjType2d(void) {
    LinkedSpawnResult out = spawn_linked_obj_type2d(R0, R1, R2, R3, R4, R5);
    R0 = out.obj;
    R1 = out.r1;
    R2 = out.r2;
    R5 = out.r5;
    SET_FLAGS_ADD(out.obj, 0);
    RETURN_TO_CALLER();
}

/* ── battle_countdownNotifySourceThenDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5; } call_battle_updateRelatedObjectSprite_result;
/* register form: generated wrapper: battle_updateRelatedObjectSprite has no typed C interface yet */
static inline call_battle_updateRelatedObjectSprite_result call_battle_updateRelatedObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_updateRelatedObjectSprite);
    return (call_battle_updateRelatedObjectSprite_result){ R1, R2, R3, R4, R5 };
}

typedef struct { u32 r1; } call_sub_80E1A86_result_battle_countdownNotifySourceThenDestroy;
/* register form: generated wrapper: sub_80E1A86 has no typed C interface yet */
static inline call_sub_80E1A86_result_battle_countdownNotifySourceThenDestroy call_sub_80E1A86_battle_countdownNotifySourceThenDestroy(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_80E1A86);
    return (call_sub_80E1A86_result_battle_countdownNotifySourceThenDestroy){ R1 };
}

/* Final values the callers can observe from the countdown. */
typedef struct {
    u32 timer_before; /* timer value before this tick (sets C and V) */
    u32 last_value;   /* decremented timer, or the destroy state (r0, N and Z) */
} CountdownResult;

/* Keep the object's sprite updated while its timer runs down. When the timer
 * reaches zero, notify the object that spawned it and switch to the destroy state. */
static CountdownResult countdown_notify_source_then_destroy(u32 object) {
    CountdownResult result;
    u32 timer;

    call_battle_updateRelatedObjectSprite(object);

    result.timer_before = LD16(object + oBattleObject_Timer);
    timer = result.timer_before - 1;
    ST16(object + oBattleObject_Timer, timer);
    result.last_value = timer;

    if (timer == 0) {
        u32 ai_data = LD32(object + oBattleObject_AIDataPtr);

        call_sub_80E1A86_battle_countdownNotifySourceThenDestroy(LD32(ai_data + oAIData_SpawnedSourceObjectPtr));

        /* Writes the state and clears the action, phase and init bytes. */
        ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
        result.last_value = CUR_STATE_DESTROY;
    }
    return result;
}

/* battle_countdownNotifySourceThenDestroy(r5 = battle object) -> r0, flags */
Next battle_countdownNotifySourceThenDestroy(void) {
    CountdownResult result = countdown_notify_source_then_destroy(R5);
    R0 = result.last_value;
    SET_FLAGS_CMP(result.timer_before, 1);
    SET_FLAGS_NZ(result.last_value);
    RETURN_TO_CALLER();
}

/* ── battle_countdownNotifySourceAndDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_sub_80C1466_result;
/* register form: generated wrapper: sub_80C1466 has no typed C interface yet */
static inline call_sub_80C1466_result call_sub_80C1466(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80C1466);
    return (call_sub_80C1466_result){ R5 };
}

typedef struct { u32 r1; } call_sub_80E1A86_result;
/* register form: generated wrapper: sub_80E1A86 has no typed C interface yet */
static inline call_sub_80E1A86_result call_sub_80E1A86(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_80E1A86);
    return (call_sub_80E1A86_result){ R1 };
}

/* Tick the battle object's countdown. When it reaches zero, notify the object
 * that spawned it and move this object to its destroy state. */
static void countdown_notify_source_and_destroy(u32 object) {
    /* sub_80C1466 hands back the object pointer used from here on */
    u32 self = call_sub_80C1466(object).r5;

    u32 timer = LD16(self + oBattleObject_Timer) - 1;
    ST16(self + oBattleObject_Timer, timer);

    if (timer == 0) {
        u32 ai_data = LD32(self + oBattleObject_AIDataPtr);
        u32 source = LD32(ai_data + oAIData_SpawnedSourceObjectPtr);

        call_sub_80E1A86(source);
        ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    }
}

/* battle_countdownNotifySourceAndDestroy(r5 = battle object) -> r5 (as left by sub_80C1466) */
Next battle_countdownNotifySourceAndDestroy(void) {
    countdown_notify_source_and_destroy(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runPhaseHandlerByCurPhase ── */
/* Call a phase handler through its code address.
 * The handler gets r0 = phase and r1 = its own address, as the original leaves them.
 * Whatever it returns in registers and flags passes straight back to our caller. */
static void call_phase_handler_battleObject_runPhaseHandlerByCurPhase(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the battle object's handler for its current phase.
 * CurPhase is a byte offset into the handler table (0, 4, 8, 12). */
static void run_cur_phase_handler(u32 object) {
    u32 phase = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80C16D0 + phase);

    call_phase_handler_battleObject_runPhaseHandlerByCurPhase(phase, handler);
}

/* battleObject_runPhaseHandlerByCurPhase(r5 = battle object) -> whatever the handler leaves */
Next battleObject_runPhaseHandlerByCurPhase(void) {
    run_cur_phase_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battle_delayThenSetAction20 ── */
#define DELAY_FRAMES      0x1E
#define DELAY_PHASE_READY 4
#define ACTION_AFTER_DELAY 0x20

/* register form: callers read N/Z/C/V, and the first-call path must leave C and V as they were
 * on entry while the countdown paths replace them, so the flags are written conditionally here. */
/* Wait DELAY_FRAMES frames, then move the battle object to action 0x20.
 * Returns the value the original leaves in r0. */
static u32 delay_then_set_action_20(u32 object) {
    /* First call: start the timer. */
    if (LD8(object + oBattleObject_PhaseInitialized) == 0) {
        ST8(object + oBattleObject_PhaseInitialized, DELAY_PHASE_READY);
        ST16(object + oBattleObject_Timer, DELAY_FRAMES);
        SET_FLAGS_NZ(DELAY_FRAMES);
        return DELAY_FRAMES;
    }

    /* Later calls: tick the timer down. */
    u32 timer = LD16(object + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(object + oBattleObject_Timer, remaining);
    SET_FLAGS_CMP(timer, 1);
    if ((s32)remaining > 0)
        return remaining;

    /* Delay over: change action and reset the phase state. */
    ST8(object + oBattleObject_CurAction, ACTION_AFTER_DELAY);
    ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    SET_FLAGS_NZ(0);
    return 0;
}

/* battle_delayThenSetAction20(r5 = battle object) -> r0, flags */
Next battle_delayThenSetAction20(void) {
    R0 = delay_then_set_action_20(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objPhaseWait30FramesThenAction18 ── */
enum {
    WAIT_PHASE_INITIALIZED = 4,
    WAIT_FRAMES = 30,
    ACTION_AFTER_WAIT = 0x18
};

/* r0 as the original leaves it, plus the operands of a compare that yields its final C and V */
struct WaitResult {
    u32 r0;
    u32 cmpLeft;
    u32 cmpRight;
};

/* Pick compare operands that reproduce the given carry and overflow flags. */
static struct WaitResult keep_carry_overflow(u32 r0, bool carry, bool overflow) {
    struct WaitResult result;

    result.r0 = r0;
    if (overflow) {
        result.cmpLeft = carry ? 0x80000000 : 0x7FFFFFFF;
        result.cmpRight = carry ? 1 : 0xFFFFFFFF;
    } else {
        result.cmpLeft = carry ? 1 : 0;
        result.cmpRight = carry ? 0 : 1;
    }
    return result;
}

/* Object phase: wait 30 frames, then switch the object to action 0x18. */
static struct WaitResult wait_then_change_action(u32 obj, bool carry, bool overflow) {
    struct WaitResult result;
    u32 timer;

    /* First frame: start the timer. Carry and overflow are left untouched. */
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST8(obj + oBattleObject_PhaseInitialized, WAIT_PHASE_INITIALIZED);
        ST16(obj + oBattleObject_Timer, WAIT_FRAMES);
        return keep_carry_overflow(WAIT_FRAMES, carry, overflow);
    }

    /* Count down; C and V come from the subtraction (timer - 1). */
    timer = LD16(obj + oBattleObject_Timer);
    result.r0 = timer - 1;
    result.cmpLeft = timer;
    result.cmpRight = 1;
    ST16(obj + oBattleObject_Timer, result.r0);

    /* Time is up: change action and reset the phase. */
    if ((s32)result.r0 <= 0) {
        ST8(obj + oBattleObject_CurAction, ACTION_AFTER_WAIT);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        result.r0 = 0;
    }
    return result;
}

/* battle_objPhaseWait30FramesThenAction18(r5 = battle object) -> r0, nz, c, v */
Next battle_objPhaseWait30FramesThenAction18(void) {
    struct WaitResult result = wait_then_change_action(R5, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmpLeft, result.cmpRight);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_applyObjectColorShader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setColorShader_result_battle_applyObjectColorShader;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_battle_applyObjectColorShader call_sprite_setColorShader_battle_applyObjectColorShader(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_battle_applyObjectColorShader){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* One step in each of the red, green and blue channels of a BGR555 colour. */
#define COLOR_SHADER_GRAY_STEP 0x421

/* Tint the object's sprite with a gray shade whose intensity is its effect timer.
 * Returns the timer value, which the original leaves in r1. */
static u32 apply_object_color_shader(u32 object) {
    u32 intensity = LD8(object + oBattleObject_WobbleOrEffectTimer);

    /* sprite_setColorShader finds the sprite through r5, the object itself */
    call_sprite_setColorShader_battle_applyObjectColorShader(intensity * COLOR_SHADER_GRAY_STEP, object);
    return intensity;
}

/* battle_applyObjectColorShader(r5 = battle object) */
Next battle_applyObjectColorShader(void) {
    R1 = apply_object_color_shader(R5);
    RETURN_TO_CALLER();
}

/* ── battle_bassChipObjectPhaseDispatch ── */
/* register form: calls a phase handler through its table address, and the original
 * hands r4, r6 and r7 back to its caller unchanged whatever the handler does to them.
 * All other registers and flags are left as the handler returns them. */
static void call_bass_chip_phase_handler(u32 phaseOffset, u32 handler) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R0 = phaseOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the Bass chip object's current phase:
 *   battle_bassChipEvAnimEndCheck, bassChipObject_80C3ACA, then object_updateWaitThenDestroy.
 * CurPhase is a byte offset into the handler table. */
static void dispatch_bass_chip_phase(u32 object) {
    u32 phaseOffset = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80C3A8C + phaseOffset);

    call_bass_chip_phase_handler(phaseOffset, handler);
}

/* battle_bassChipObjectPhaseDispatch(r5 = battle object); results are the phase handler's */
Next battle_bassChipObjectPhaseDispatch(void) {
    dispatch_bass_chip_phase(R5);
    RETURN_TO_CALLER();
}

/* ── bassChipObject_decrementUnkPanelCounts_80C3CD0 ── */
/* What the countdown loop leaves behind for the caller. */
typedef struct {
    u32 last_decrement;  /* entry 0's old count minus 1 (0xFFFFFFFF if it was already 0) */
    u32 counts;          /* address of the panel counter array */
    u32 end_index;       /* loop index after running past entry 0 (-1) */
} PanelCountdown;

/* Tick down each of Bass's per-panel counters by one, stopping at zero.
 * The counters are bytes in the chip object's ExtraVars, walked from last to first. */
static PanelCountdown decrement_panel_counts(u32 object) {
    PanelCountdown result;
    u32 counts = object + oBattleObject_ExtraVars;
    s32 i = BASS_CHIP_EV_UNK_PANEL_COUNTS_LAST_ENTRY;
    u32 decremented;

    do {
        u32 count = LD8(counts + i);
        decremented = count - 1;
        if (count != 0)
            ST8(counts + i, decremented);
        i--;
    } while (i >= 0);

    result.last_decrement = decremented;
    result.counts = counts;
    result.end_index = (u32)i;
    return result;
}

/* bassChipObject_decrementUnkPanelCounts_80C3CD0(r5 = chip object) -> r1, r2, r3 */
Next bassChipObject_decrementUnkPanelCounts_80C3CD0(void) {
    PanelCountdown result = decrement_panel_counts(R5);
    R1 = result.last_decrement;
    R2 = result.counts;
    R3 = result.end_index;
    RETURN_TO_CALLER();
}

/* ── battle_callPhaseHandler ── */
/* register form: the handler is reached through a code address, and it may overwrite
 * r4/r6/r7, which this function's callers expect to keep. */
static void call_phase_handler_battle_callPhaseHandler(u32 phase, u32 handler) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the handler for the battle object's current phase:
 * wait for animation, two intermediate steps, then timer countdown and destroy.
 * CurPhase is stored as a byte offset into the table (0, 4, 8, 12). */
static void battle_run_phase_handler(u32 object) {
    u32 phase = LD8(object + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80C3DF0 + phase);

    call_phase_handler_battle_callPhaseHandler(phase, handler);
}

/* battle_callPhaseHandler(r5 = battle object); results and flags are the handler's. */
Next battle_callPhaseHandler(void) {
    battle_run_phase_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battle_decrementTimerAndDestroyOnExpire ── */
/* Count down the object's timer; once it runs past zero, put the object in the destroy state
 * (which also resets its action, phase and phase-initialized bytes).
 * Returns the new timer value, or CUR_STATE_DESTROY if it expired.
 * *old_timer receives the timer value before the decrement, which decides the carry flag. */
static u32 decrement_timer_and_destroy_on_expire(u32 object, u32 *old_timer) {
    u32 timer = LD16(object + oBattleObject_Timer);
    u32 remaining = timer - 1;

    *old_timer = timer;
    ST16(object + oBattleObject_Timer, remaining);

    if ((s32)remaining >= 0)
        return remaining;

    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    return CUR_STATE_DESTROY;
}

/* battle_decrementTimerAndDestroyOnExpire(r5 = battle object) -> r0, flags */
Next battle_decrementTimerAndDestroyOnExpire(void) {
    u32 old_timer;
    R0 = decrement_timer_and_destroy_on_expire(R5, &old_timer);
    SET_FLAGS_CMP(old_timer, 1);   /* C and V come from the timer decrement */
    SET_FLAGS_NZ(R0);              /* N and Z match the value left in r0 */
    RETURN_TO_CALLER();
}

/* ── battleObj_initSprite_80C3F00 ── */
/* battleObj_initSprite_80C3F00: initialize a battle object's sprite (panels, sprite, anim, palette, flip),
 * set the state phase to CUR_STATE_UPDATE_sub_80C3F00, then tail-call t1_0x54_updateFromRelatedObject_80C3F52. */

#define CUR_STATE_UPDATE_sub_80C3F00 4

/* register form: calls object_setPanelsFromCoordinates outside this file, which has no typed C interface yet */
static void call_object_setPanelsFromCoordinates(void) {
    GUEST_CALL(object_setPanelsFromCoordinates);
}

/* register form: calls sprite_load outside this file, which has no typed C interface yet */
static void call_sprite_load_sub_80C3F00(u32 bank, u32 a1, u32 a2) {
    R0 = bank;
    R1 = a1;
    R2 = a2;
    GUEST_CALL(sprite_load);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_sprite_loadAnimationData_sub_80C3F00(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_sprite_noShadow_sub_80C3F00(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_sprite_setAnimation_sub_80C3F00(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_getPalette outside this file, which has no typed C interface yet */
static u32 call_sprite_getPalette(u32 obj) {
    R0 = obj;
    GUEST_CALL(sprite_getPalette);
    return R0;
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void call_sprite_setPalette_sub_80C3F00(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls object_getFlip outside this file, which has no typed C interface yet */
static u32 call_object_getFlip(void) {
    GUEST_CALL(object_getFlip);
    return R0;
}

/* register form: calls sprite_setFlip outside this file, which has no typed C interface yet */
static void call_sprite_setFlip(u32 flip) {
    R0 = flip;
    GUEST_CALL(sprite_setFlip);
}

/* register form: calls t1_0x54_updateFromRelatedObject_80C3F52 outside this file, which has no typed C interface yet.
 * The original ends with `pop {r4-r7, pc}` whose loaded PC value is the SAVED lr pushed at
 * entry (the caller's lr, not a within-function address). We model that: this function is
 * tail-called by the adapter, which supplies the correct LR. */
/* leftover unused: t1_0x54_updateFromRelatedObject_80C3F52's r0 (battleObj_initSprite_80C3F00's callers read only r5) */
static u32 call_sub_80C3F52(void) {
    GUEST_CALL(t1_0x54_updateFromRelatedObject_80C3F52);
    return R0;
}

/* Typed implementation. The original pops the caller-saved LR pushed at entry and jumps to it,
 * so the visible outputs are whatever R0..R7 end up as after t1_0x54_updateFromRelatedObject_80C3F52, plus the saved R4..R7
 * and LR restored from the stack frame. Since the helpers above already preserve R4..R7 and we
 * never touch them in typed code, only R0 matters here as a flag/source. */
static u32 sub_80C3F00_typed(u32 obj_ptr) {
    u32 obj = obj_ptr;

    call_object_setPanelsFromCoordinates();

    /* sprite_load(0x80, Param1, Param2) */
    call_sprite_load_sub_80C3F00(0x80, LD8(obj + oBattleObject_Param1), LD8(obj + oBattleObject_Param2));

    call_sprite_loadAnimationData_sub_80C3F00();
    call_sprite_noShadow_sub_80C3F00();

    /* OR 0x02 into object header flags. */
    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | 2);

    /* Animation id from ExtraVars[4]; store as current anim and call sprite_setAnimation. */
    {
        u32 anim = LD32(obj + oBattleObject_ExtraVars + 4);
        ST8(obj + oBattleObject_CurAnim, anim);
        ST8(obj + oBattleObject_CurAnimCopy, anim);
        call_sprite_setAnimation_sub_80C3F00((u8)anim);
    }

    call_sprite_loadAnimationData_sub_80C3F00();

    /* Palette: default to Param4; if Param3 == 0, inherit from RelatedObject1Ptr's palette. */
    {
        u32 param3 = LD8(obj + oBattleObject_Param3);
        u32 palette;
        if (param3 == 0) {
            u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
            palette = call_sprite_getPalette(related);
        } else {
            palette = LD8(obj + oBattleObject_Param4);
        }
        call_sprite_setPalette_sub_80C3F00(palette);
    }

    call_sprite_setFlip(call_object_getFlip());

    /* Mark the object as being in the update phase, then tail-call t1_0x54_updateFromRelatedObject_80C3F52. */
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE_sub_80C3F00);

    return call_sub_80C3F52();
}

Next battleObj_initSprite_80C3F00(void) {
    u32 r0 = sub_80C3F00_typed(R5);
    SET_FLAGS_NZ(r0);
    R0 = r0;
    RETURN_TO_CALLER();
}

/* ── battle_spawnOwnedObject54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_object_spawnType1_result_battle_spawnOwnedObject54;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result_battle_spawnOwnedObject54 call_object_spawnType1_battle_spawnOwnedObject54(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result_battle_spawnOwnedObject54){ R5, R6, R7 };
}

/* Registers that battle_spawnOwnedObject54 leaves behind after the spawn. */
typedef struct {
    u32 r0, r1, r2, r3, r5;
} SpawnOwnedResult;

/* Spawn object 0x54 owned by `owner`. On success, copy the four entry arguments into the
 * new object's extra vars, copy the owner's position and alliance, and link it back to the
 * owner. On failure, return the entry values the original leaves in r1 and r2.
 * arg0..arg4 are r0..r4 on entry, owner is r5. */
static SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3,
                                             u32 arg4, u32 owner) {
    call_object_spawnType1_result_battle_spawnOwnedObject54 spawned = call_object_spawnType1_battle_spawnOwnedObject54(0x54, arg1, arg2, arg3, arg4);
    u32 obj = spawned.r5;

    SpawnOwnedResult res;
    res.r3 = arg2;
    res.r5 = owner;

    if (obj == 0) {
        /* Spawn failed. The original pops the entry values back into r1 and r2. */
        res.r0 = 0;
        res.r1 = arg0;
        res.r2 = arg1;
        return res;
    }

    /* Store the entry arguments in the new object's extra vars. */
    ST32(obj + (oBattleObject_ExtraVars + 0xC), arg0);
    ST32(obj + (oBattleObject_ExtraVars + 8), arg1);
    ST32(obj + (oBattleObject_ExtraVars + 4), arg2);
    ST32(obj + oBattleObject_ExtraVars, arg3);

    /* Copy the owner's position and alliance, and link back to the owner. */
    ST32(obj + oBattleObject_X, LD32(owner + oBattleObject_X));
    ST32(obj + oBattleObject_Y, LD32(owner + oBattleObject_Y));
    ST32(obj + oBattleObject_Z, LD32(owner + oBattleObject_Z));
    ST16(obj + oBattleObject_AllianceAndDirectionFlip,
         LD16(owner + oBattleObject_AllianceAndDirectionFlip));
    ST32(obj + oBattleObject_RelatedObject1Ptr, owner);

    /* Set bits 0x14 in the object header flags. */
    {
        u8 flags = LD8(obj + oObjectHeader_Flags);
        ST8(obj + oObjectHeader_Flags, flags | 0x14);
    }

    /* Clear the two trailing extra vars. */
    ST32(obj + (oBattleObject_ExtraVars + 0x10), 0);
    ST32(obj + (oBattleObject_ExtraVars + 0x14), 0);

    /* The success path ends with r1 = 0 and r2 = 0x14 from the code above. */
    res.r0 = obj;
    res.r1 = 0;
    res.r2 = 0x14;
    return res;
}

/* battle_spawnOwnedObject54(r0..r5 = entry args, owner in r5) -> r0..r3, r5.
 * The original's `mov r0, r5` is an ADDS r0, r5, #0, which sets C = 0 and V = 0.
 * The later MOVS and ORR instructions leave C and V alone, so both paths end with
 * N = 0, Z = 1, C = 0, V = 0. That is exactly what ADDS 0 + 0 produces. */
Next battle_spawnOwnedObject54(void) {
    SpawnOwnedResult res = spawn_owned_object54(R0, R1, R2, R3, R4, R5);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_ResetObjectTimerTo8_80C4072 ── */
/* battle_ResetObjectTimerTo8_80C4072(r0 = object pointer):
 * If the object exists, reset the field at offset +8 to 8 (likely a wait/counter).
 * Leaves r1 untouched when the pointer is null. */
Next battle_ResetObjectTimerTo8_80C4072(void) {
    if (R0 != 0) {
        R1 = 8;
        ST32(R0 + 8, R1);
    }
    RETURN_TO_CALLER();
}

/* ── battle_SetObjectExtraFlag14_80C4086 ── */
/* battle_SetObjectExtraFlag14_80C4086(r0 = battle object):
 * Mark the object's "extra vars" flag at ExtraVars+0x14 (e.g. an on-field
 * status trigger); does nothing when passed a null object pointer. */
Next battle_SetObjectExtraFlag14_80C4086(void) {
    if (R0 != 0)
        ST32(R0 + oBattleObject_ExtraVars + 0x14, 1);
    RETURN_TO_CALLER();
}

/* ── t1_0x55_80C40D8 ── */
/* State dispatch for battle object template 0x55.
 *
 * The object's CurState byte selects one of three handlers from a table:
 *   0 -> battle_object_spawnBeast_80C40F8      (state init)
 *   1 -> t1_0x55_updateFromRelatedObject_80C4146      (state update)
 *   2 -> object_freeMemory
 * The original jumps through the table with the state byte as a raw word
 * offset (no bounds check, exactly as in the game), so out-of-range states
 * read past the table just like the original does.
 *
 * The handler is entered with r0 = state byte, r1 = its own entry address,
 * r5 = object pointer, and r10 passed through untouched.  Its results are
 * the final r5/r8/r9/r10/r11/r12, which the guest call leaves in the
 * register file, so nothing needs to be copied through return values.
 */

/* helper (register form): the call goes through a code address taken from
 * the state table, so no wrapper covers it. */
static void call_object55_state_handler(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;           /* original enters the handler with r1 = its own address */
    GUEST_CALL_ADDR(handler);
}

static void t1_0x55_80C40D8_dispatch(u32 object) {
    u32 state   = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80C40EC + state);
    call_object55_state_handler(handler, state);
}

/* t1_0x55_80C40D8(r5 = object, r10 = pass-through) -> r5 r8 r9 r10 r11 r12 */
Next t1_0x55_80C40D8(void) {
    t1_0x55_80C40D8_dispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battle_object_spawnBeast_80C40F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_battle_object_spawnBeast_80C40F8;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battle_object_spawnBeast_80C40F8 call_object_setPanelsFromCoordinates_battle_object_spawnBeast_80C40F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battle_object_spawnBeast_80C40F8){ R5, R6 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_object_spawnBeast_80C40F8;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_object_spawnBeast_80C40F8 call_sprite_load_battle_object_spawnBeast_80C40F8(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_object_spawnBeast_80C40F8){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battle_object_spawnBeast_80C40F8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_object_spawnBeast_80C40F8 call_sprite_loadAnimationData_battle_object_spawnBeast_80C40F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_object_spawnBeast_80C40F8){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_object_spawnBeast_80C40F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_object_spawnBeast_80C40F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: generated wrapper: sprite_getPalette has no typed C interface yet */
static inline u32 call_sprite_getPalette_battle_object_spawnBeast_80C40F8(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getPalette);
    return R0;
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battle_object_spawnBeast_80C40F8;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battle_object_spawnBeast_80C40F8 call_sprite_setPalette_battle_object_spawnBeast_80C40F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battle_object_spawnBeast_80C40F8){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_object_spawnBeast_80C40F8;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_object_spawnBeast_80C40F8 call_object_getFlip_battle_object_spawnBeast_80C40F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_object_spawnBeast_80C40F8){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result_battle_object_spawnBeast_80C40F8;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_object_spawnBeast_80C40F8 call_sprite_setFlip_battle_object_spawnBeast_80C40F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_object_spawnBeast_80C40F8){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn a beast object: place it on its panel, load its sprite and animation,
 * then give it the update state. Returns the object pointer (unchanged). */
static u32 spawn_beast_object(u32 object) {
    u32 table_entry, palette, flip;

    /* Place the object on its panel before loading its sprite. */
    object = call_object_setPanelsFromCoordinates_battle_object_spawnBeast_80C40F8(object).r5;

    /* Param1 indexes a table of 2-byte entries: sprite id and variant. */
    table_entry = A_dword_80C40D4 + 2 * LD8(object + oBattleObject_Param1);
    object = call_sprite_load_battle_object_spawnBeast_80C40F8(0x80,
                              LD8(table_entry),
                              LD8(table_entry + 1),
                              object).r5;
    object = call_sprite_loadAnimationData_battle_object_spawnBeast_80C40F8(object).r5;
    call_sprite_noShadow_battle_object_spawnBeast_80C40F8(object);

    /* Set the sprite-active bit in the header flags and reset the animation. */
    ST8(object + oObjectHeader_Flags,
        LD8(object + oObjectHeader_Flags) | 2);
    ST8(object + oBattleObject_CurAnim, 0);
    ST8(object + oBattleObject_CurAnimCopy, 0);

    call_sprite_setAnimation_battle_object_spawnBeast_80C40F8(0, object);
    object = call_sprite_loadAnimationData_battle_object_spawnBeast_80C40F8(object).r5;

    /* Copy palette and flip from the related object. */
    palette = call_sprite_getPalette_battle_object_spawnBeast_80C40F8(LD32(object + oBattleObject_RelatedObject1Ptr));
    call_sprite_setPalette_battle_object_spawnBeast_80C40F8(palette, object);
    flip = call_object_getFlip_battle_object_spawnBeast_80C40F8(object).r0;
    call_sprite_setFlip_battle_object_spawnBeast_80C40F8(flip, object);

    /* Hand the object to the update state. */
    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized,
         CUR_STATE_UPDATE);
    return object;
}

/* battle_object_spawnBeast_80C40F8: 080C40F8-080C4146 THUMB
 * inputs: r5 lr   outputs: r5   preserved: r4 r5 r6 */
Next battle_object_spawnBeast_80C40F8(void) {
    R5 = spawn_beast_object(R5);
    RETURN_TO_CALLER();
}

/* ── t1_0x55_updateFromRelatedObject_80C4146 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_getPalette has no typed C interface yet */
static inline u32 call_sprite_getPalette_t1_0x55_updateFromRelatedObject_80C4146(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getPalette);
    return R0;
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_t1_0x55_updateFromRelatedObject_80C4146(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_getColorShader has no typed C interface yet */
static inline u32 call_sprite_getColorShader_t1_0x55_updateFromRelatedObject_80C4146(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getColorShader);
    return R0;
}

/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline void call_sprite_setColorShader_t1_0x55_updateFromRelatedObject_80C4146(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
}

typedef struct { u32 r1; } call_sprite_getFinalPalette_result_t1_0x55_updateFromRelatedObject_80C4146;
/* register form: generated wrapper: sprite_getFinalPalette has no typed C interface yet */
static inline call_sprite_getFinalPalette_result_t1_0x55_updateFromRelatedObject_80C4146 call_sprite_getFinalPalette_t1_0x55_updateFromRelatedObject_80C4146(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getFinalPalette);
    return (call_sprite_getFinalPalette_result_t1_0x55_updateFromRelatedObject_80C4146){ R1 };
}

typedef struct { u32 r0, r2; } call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_t1_0x55_updateFromRelatedObject_80C4146;
/* register form: generated wrapper: obj_getSpriteFlag10AndRenderInfoHigh_8002F3E has no typed C interface yet */
static inline call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_t1_0x55_updateFromRelatedObject_80C4146 call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_t1_0x55_updateFromRelatedObject_80C4146(u32 r0) {
    R0 = r0;
    GUEST_CALL(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E);
    return (call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_t1_0x55_updateFromRelatedObject_80C4146){ R0, R2 };
}

typedef struct { u32 r0; } call_object_getFlip_result_t1_0x55_updateFromRelatedObject_80C4146;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_t1_0x55_updateFromRelatedObject_80C4146 call_object_getFlip_t1_0x55_updateFromRelatedObject_80C4146(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_t1_0x55_updateFromRelatedObject_80C4146){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_t1_0x55_updateFromRelatedObject_80C4146(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r0, r2; } call_sprite_getMosaicScalingParameters_result_t1_0x55_updateFromRelatedObject_80C4146;
/* register form: generated wrapper: sprite_getMosaicScalingParameters has no typed C interface yet */
static inline call_sprite_getMosaicScalingParameters_result_t1_0x55_updateFromRelatedObject_80C4146 call_sprite_getMosaicScalingParameters_t1_0x55_updateFromRelatedObject_80C4146(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getMosaicScalingParameters);
    return (call_sprite_getMosaicScalingParameters_result_t1_0x55_updateFromRelatedObject_80C4146){ R0, R2 };
}

typedef struct { u32 r2, r3, r7; bool c, v; } call_sprite_setAlpha_result_t1_0x55_updateFromRelatedObject_80C4146;
/* register form: generated wrapper: sprite_setAlpha has no typed C interface yet */
static inline call_sprite_setAlpha_result_t1_0x55_updateFromRelatedObject_80C4146 call_sprite_setAlpha_t1_0x55_updateFromRelatedObject_80C4146(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setAlpha);
    return (call_sprite_setAlpha_result_t1_0x55_updateFromRelatedObject_80C4146){ R2, R3, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_t1_0x55_updateFromRelatedObject_80C4146;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_t1_0x55_updateFromRelatedObject_80C4146 call_battle_isTimeStop_t1_0x55_updateFromRelatedObject_80C4146(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_t1_0x55_updateFromRelatedObject_80C4146){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isPaused_result_t1_0x55_updateFromRelatedObject_80C4146;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_t1_0x55_updateFromRelatedObject_80C4146 call_battle_isPaused_t1_0x55_updateFromRelatedObject_80C4146(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_t1_0x55_updateFromRelatedObject_80C4146){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_updateSprite_result_t1_0x55_updateFromRelatedObject_80C4146;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_t1_0x55_updateFromRelatedObject_80C4146 call_object_updateSprite_t1_0x55_updateFromRelatedObject_80C4146(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_t1_0x55_updateFromRelatedObject_80C4146){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Helper: sprite_setFinalPalette has no generated wrapper; reads r1 (palette) and r5 (target). */
static void call_sprite_setFinalPalette(u32 target, u32 palette) {
    /* register form: no generated wrapper for sprite_setFinalPalette */
    R5 = target;
    R1 = palette;
    GUEST_CALL(sprite_setFinalPalette);
}

/* Helper: loc_8002F02 applies sprite flag 10 / render-info-high to the destination.
 * Called through a code address (local label, no public symbol or generated wrapper). */
static void call_8002F02(u32 flag_info, u32 render_high) {
    /* register form: call through code address to local label */
    R0 = flag_info;
    R2 = render_high;
    GUEST_CALL_ADDR(0x8002F02);
}

/* Mirror sprite and render state from RelatedObject1 onto the battle object (r5).
 * Returns r5 (possibly modified by object_updateSprite). */
static u32 update_from_related_object(u32 r5) {
    u32 src = LD32(r5 + oBattleObject_RelatedObject1Ptr);

    /* Copy the 3-dword sprite data block at offset 0x34 */
    ST32(r5 + 0x34,     LD32(src + 0x34));
    ST32(r5 + 0x34 + 4, LD32(src + 0x34 + 4));
    ST32(r5 + 0x34 + 8, LD32(src + 0x34 + 8));

    /* Merge active flag (bit 1) from source, preserving other bits */
    u8 flags = LD8(r5) & ~0x02;
    flags |= LD8(src) & 0x02;
    ST8(r5, flags);

    /* Copy palette */
    call_sprite_setPalette_t1_0x55_updateFromRelatedObject_80C4146(call_sprite_getPalette_t1_0x55_updateFromRelatedObject_80C4146(src), r5);

    /* Copy color shader */
    call_sprite_setColorShader_t1_0x55_updateFromRelatedObject_80C4146(call_sprite_getColorShader_t1_0x55_updateFromRelatedObject_80C4146(src), r5);

    /* Copy final palette */
    call_sprite_setFinalPalette(r5, call_sprite_getFinalPalette_t1_0x55_updateFromRelatedObject_80C4146(src).r1);

    /* Copy sprite flag 10 / render info high */
    {
        call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_t1_0x55_updateFromRelatedObject_80C4146 info =
            call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_t1_0x55_updateFromRelatedObject_80C4146(src);
        call_8002F02(info.r0, info.r2);
    }

    /* Copy direction flip */
    ST8(r5 + oBattleObject_DirectionFlip, LD8(src + oBattleObject_DirectionFlip));

    /* Copy horizontal flip */
    call_sprite_setFlip_t1_0x55_updateFromRelatedObject_80C4146(call_object_getFlip_t1_0x55_updateFromRelatedObject_80C4146(r5).r0, r5);

    /* Copy mosaic scaling / alpha settings */
    {
        call_sprite_getMosaicScalingParameters_result_t1_0x55_updateFromRelatedObject_80C4146 ms =
            call_sprite_getMosaicScalingParameters_t1_0x55_updateFromRelatedObject_80C4146(src);
        call_sprite_setAlpha_t1_0x55_updateFromRelatedObject_80C4146(ms.r0, ms.r2, r5);
    }

    /* If no custom extra vars, derive Z-depth from the related object's animation index */
    if (LD32(r5 + oBattleObject_ExtraVars) == 0) {
        u8 anim = LD8(src + oBattleObject_CurAnim);
        ST16(r5 + oBattleObject_Z16, anim != 0 ? 0xFF : 0);
    }

    /* Update sprite visuals only when neither time-stop nor pause is active */
    if (call_battle_isTimeStop_t1_0x55_updateFromRelatedObject_80C4146().z && call_battle_isPaused_t1_0x55_updateFromRelatedObject_80C4146().z) {
        r5 = call_object_updateSprite_t1_0x55_updateFromRelatedObject_80C4146(r5).r5;
    }

    return r5;
}

/* t1_0x55_updateFromRelatedObject_80C4146(r5 = battle object) -> r5 */
Next t1_0x55_updateFromRelatedObject_80C4146(void) {
    R5 = update_from_related_object(R5);
    RETURN_TO_CALLER();
}

/* ── object_spawnType55Linked ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7; } call_object_spawnType1_result_object_spawnType55Linked;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result_object_spawnType55Linked call_object_spawnType1_object_spawnType55Linked(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result_object_spawnType55Linked){ R1, R2, R3, R5, R6, R7 };
}

/* object_spawnType55Linked: spawn a type-0x55 object at (x, y, z) with params.
 * On success, link it to the parent object: copy the parent's position and
 * alliance, point its RelatedObject1Ptr at the parent, and set the 0x14 flag bits.
 * Returns the new object, or 0 if the spawn failed. */
#define OBJECT_TYPE_LINKED 0x55
#define OBJECT_FLAGS_LINKED 0x14

static u32 spawn_linked_object_object_spawnType55Linked(u32 parent, u32 x, u32 y, u32 z, u32 params) {
    u32 child = call_object_spawnType1_object_spawnType55Linked(OBJECT_TYPE_LINKED, x, y, z, params).r5;
    u8 flags;

    if (child == 0)
        return 0;

    /* Inherit the parent's position and alliance. */
    ST32(child + oBattleObject_X, LD32(parent + oBattleObject_X));
    ST32(child + oBattleObject_Y, LD32(parent + oBattleObject_Y));
    ST32(child + oBattleObject_Z, LD32(parent + oBattleObject_Z));
    ST8(child + oBattleObject_Alliance, LD8(parent + oBattleObject_Alliance));

    /* Link the child back to the parent and mark it with the linked flags. */
    ST32(child + oBattleObject_RelatedObject1Ptr, parent);
    flags = LD8(child + oObjectHeader_Flags);
    ST8(child + oObjectHeader_Flags, flags | OBJECT_FLAGS_LINKED);

    return child;
}

Next object_spawnType55Linked(void) {
    u32 parent = R5;   /* the spawner's R5 is restored on exit */
    R0 = spawn_linked_object_object_spawnType55Linked(parent, R1, R2, R3, R4);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_setActionPhase8 ── */
/* battle_setActionPhase8(r0 = battle object or NULL, r1 = passed in) -> r1
 * Sets the object's action phase to 8 when the pointer is non-null.
 * Returns 8 if the phase was set, else r1 unchanged (the original leaves r1 alone). */
static u32 set_action_phase_8(u32 battle_object, u32 r1) {
    if (battle_object == 0)
        return r1;
    ST32(battle_object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, 8);
    return 8;
}

/* battle_setActionPhase8: 080C4204-080C420C, bn6f asm31.s:28169
 * inputs: r0 lr; outputs: r1; clobbers: nz; preserved: - */
Next battle_setActionPhase8(void) {
    R1 = set_action_phase_8(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_setupSprite_80C4368 ── */
/* CUR_STATE_UPDATE_sub_80C4368 is the value used by the original when priming the state machine. */
#define CUR_STATE_UPDATE_sub_80C4368 4

/* register form: calls sprite_load outside this file, which has no typed C interface yet */
static void sprite_load_guest(u8 sprite_id, u8 tile_id, u8 anim_id) {
    R0 = sprite_id;
    R1 = tile_id;
    R2 = anim_id;
    GUEST_CALL(sprite_load);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_loadAnimationData_guest(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_noShadow_guest(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_getPalette outside this file, which has no typed C interface yet */
static u32 sprite_getPalette_guest(u32 related_object_ptr) {
    R0 = related_object_ptr;
    GUEST_CALL(sprite_getPalette);
    return R0;
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void sprite_setPalette_guest(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_setAnimation_guest(u8 anim_id) {
    R0 = anim_id;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_update outside this file, which has no typed C interface yet */
static void sprite_update_guest(void) {
    GUEST_CALL(sprite_update);
}

/* register form: calls battleObject_syncSpriteWithRelatedObject_80C43C4 outside this file, which has no typed C interface yet */
static void sub_80C43C4_guest(void) {
    GUEST_CALL(battleObject_syncSpriteWithRelatedObject_80C43C4);
}

/* Palette pass-through: if the object has no partner (Param2 == 0), use the related
 * object's pointer as the palette; otherwise use palette 0 (the original's `mov r0, #0`). */
static u32 pick_palette(u32 battle_object_ptr) {
    if (LD8(battle_object_ptr + oBattleObject_Param2) == 0)
        return LD32(battle_object_ptr + oBattleObject_RelatedObject1Ptr);
    return 0;
}

/* Set up a battle object's sprite: collision data, sprite/animation data, palette,
 * initial animation, then hand off to battleObject_syncSpriteWithRelatedObject_80C43C4 to finish the state init. */
static void battle_object_sprite_setup(u32 battle_object_ptr) {
    u8 param1 = LD8(battle_object_ptr + oBattleObject_Param1);

    /* Collision data table indexed by Param1. */
    ST32(battle_object_ptr + oBattleObject_CollisionDataPtr,
         LD32(A_off_80C42D4 + ((u32)param1 << 2)));

    /* Sprite tile/anim ids from the per-Param1 entry table. */
    u32 sprite_table_entry = A_byte_80C4320 + (u32)param1 * 2;
    u8 tile_id  = LD8(sprite_table_entry);
    u8 anim_raw = LD8(sprite_table_entry + 1);

    sprite_load_guest(0x80, tile_id, anim_raw);
    sprite_loadAnimationData_guest();
    sprite_noShadow_guest();

    /* Pick a palette: 0 by default, or the related object's pointer when Param2 == 0. */
    u32 palette = pick_palette(battle_object_ptr);
    if (LD8(battle_object_ptr + oBattleObject_Param2) == 0)
        palette = sprite_getPalette_guest(palette);
    sprite_setPalette_guest(palette);

    /* Kick off the requested initial animation. */
    u8 initial_anim = LD8(battle_object_ptr + oBattleObject_Param4);
    ST16(battle_object_ptr + oBattleObject_CurAnimAndCurAnimCopy, initial_anim);
    sprite_setAnimation_guest(initial_anim);
    sprite_loadAnimationData_guest();
    sprite_update_guest();

    ST32(battle_object_ptr + oBattleObject_CurStateActionPhaseAndPhaseInitialized,
         CUR_STATE_UPDATE_sub_80C4368);
    sub_80C43C4_guest();
}

Next battleObject_setupSprite_80C4368(void) {
    battle_object_sprite_setup(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_syncSpriteWithRelatedObject_80C43C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_getPalette has no typed C interface yet */
static inline u32 call_sprite_getPalette_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getPalette);
    return R0;
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_getColorShader has no typed C interface yet */
static inline u32 call_sprite_getColorShader_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getColorShader);
    return R0;
}

/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline void call_sprite_setColorShader_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
}

typedef struct { u32 r1; } call_sprite_getFinalPalette_result_battleObject_syncSpriteWithRelatedObject_80C43C4;
/* register form: generated wrapper: sprite_getFinalPalette has no typed C interface yet */
static inline call_sprite_getFinalPalette_result_battleObject_syncSpriteWithRelatedObject_80C43C4 call_sprite_getFinalPalette_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getFinalPalette);
    return (call_sprite_getFinalPalette_result_battleObject_syncSpriteWithRelatedObject_80C43C4){ R1 };
}

typedef struct { u32 r0, r2; } call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_syncSpriteWithRelatedObject_80C43C4;
/* register form: generated wrapper: obj_getSpriteFlag10AndRenderInfoHigh_8002F3E has no typed C interface yet */
static inline call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_syncSpriteWithRelatedObject_80C43C4 call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 r0) {
    R0 = r0;
    GUEST_CALL(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E);
    return (call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_syncSpriteWithRelatedObject_80C43C4){ R0, R2 };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_syncSpriteWithRelatedObject_80C43C4;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_syncSpriteWithRelatedObject_80C43C4 call_object_getFlip_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_syncSpriteWithRelatedObject_80C43C4){ R0 };
}

typedef struct { u32 r2, r3; bool z, n, c, v; } call_sprite_setFlip_result_battleObject_syncSpriteWithRelatedObject_80C43C4;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_syncSpriteWithRelatedObject_80C43C4 call_sprite_setFlip_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_syncSpriteWithRelatedObject_80C43C4){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_syncSpriteWithRelatedObject_80C43C4: 080C43C4-080C4484 THUMB, bn6f asm31.s:28298 */

#define RELATED_BLOCK_OFFSET 0x34     /* 12-byte block copied from the related object */
#define FIXED_POINT_ONE      0x10000  /* one unit in 16.16 fixed point, added to Y and Z */
#define HEADER_SYNC_FLAG     0x02     /* header flag bit copied from the related object */

/* The object this one follows. */
static u32 related_of(u32 object) {
    return LD32(object + oBattleObject_RelatedObject1Ptr);
}

/* Advance the animation by this object's Param4, using the related object's CurAnim. */
static void advance_animation(u32 object, u32 related) {
    u32 anim = LD8(related + oBattleObject_CurAnim) + LD8(object + oBattleObject_Param4);
    ST8(object + oBattleObject_CurAnim, anim);
}

/* Copy the 12-byte block at +0x34 from the related object. All three words are read before any is written. */
static void copy_related_block(u32 object, u32 related) {
    u32 word0 = LD32(related + RELATED_BLOCK_OFFSET);
    u32 word1 = LD32(related + RELATED_BLOCK_OFFSET + 4);
    u32 word2 = LD32(related + RELATED_BLOCK_OFFSET + 8);
    ST32(object + RELATED_BLOCK_OFFSET, word0);
    ST32(object + RELATED_BLOCK_OFFSET + 4, word1);
    ST32(object + RELATED_BLOCK_OFFSET + 8, word2);
}

/* Set the Y and Z heights. With extra vars, rise one unit. Otherwise, use the collision
 * table at (CurAnim - Param4): if that entry is 0, drop one unit, else copy both heights
 * from the related object. */
static void update_height(u32 object, u32 related) {
    if (LD32(object + oBattleObject_ExtraVars) != 0) {
        ST32(object + oBattleObject_Z, LD32(object + oBattleObject_Z) + FIXED_POINT_ONE);
        ST32(object + oBattleObject_Y, LD32(object + oBattleObject_Y) + FIXED_POINT_ONE);
    } else {
        u32 index = (u32)LD8(object + oBattleObject_CurAnim) - (u32)LD8(object + oBattleObject_Param4);
        u8 collision = LD8(LD32(object + oBattleObject_CollisionDataPtr) + index);
        if (collision == 0) {
            ST32(object + oBattleObject_Z, LD32(object + oBattleObject_Z) - FIXED_POINT_ONE);
            ST32(object + oBattleObject_Y, LD32(object + oBattleObject_Y) - FIXED_POINT_ONE);
        } else {
            ST32(object + oBattleObject_Z, LD32(related + oBattleObject_Z));
            ST32(object + oBattleObject_Y, LD32(related + oBattleObject_Y));
        }
    }
}

/* While the phase is not initialised, copy the sync flag bit from the related object
 * into this object's header flags. */
static void sync_header_flag(u32 object, u32 related) {
    if (LD8(object + oBattleObject_PhaseInitialized) == 0) {
        u32 own_flags = LD8(object + oObjectHeader_Flags) & (u32)~HEADER_SYNC_FLAG;
        u32 related_flag = LD8(related + oObjectHeader_Flags) & HEADER_SYNC_FLAG;
        ST8(object + oObjectHeader_Flags, own_flags | related_flag);
    }
}

/* register form: the original keeps the related object in r4 for the whole function,
 * so the callees and the action handler see it there */
static void set_r4(u32 value) {
    R4 = value;
}

/* register form: sprite_setFinalPalette has no typed wrapper; it reads the palette in r1
 * and the object in r5, and r0 is left as the previous call returned it */
static void set_final_palette_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 palette, u32 object) {
    R1 = palette;
    R5 = object;
    GUEST_CALL(sprite_setFinalPalette);
}

/* register form: loc_8002F02 has no typed wrapper; it reads r0 and r2 from the render query */
static void apply_render_info_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 r0_value, u32 r2_value) {
    R0 = r0_value;
    R2 = r2_value;
    GUEST_CALL(loc_8002F02);
}

/* register form: the action handler is a jump-table entry called through its address. It runs
 * with r4 = related object and r5 = this object, and r0 left as sprite_setFlip returned it.
 * Afterwards the caller's r4 and lr are restored, as the original's pop {r4,pc} does. */
static void call_action_handler_battleObject_syncSpriteWithRelatedObject_80C43C4(u32 handler, u32 related, u32 object,
                                u32 caller_r4, u32 caller_lr) {
    R4 = related;
    R5 = object;
    GUEST_CALL_ADDR(handler);
    R4 = caller_r4;
    LR = caller_lr;
}

static void sync_sprite_with_related(u32 object, u32 caller_r4, u32 caller_lr) {
    u32 related = related_of(object);
    set_r4(related);

    advance_animation(object, related);
    copy_related_block(object, related);
    update_height(object, related);
    sync_header_flag(object, related);

    /* Copy the palette unless Param2 is set. */
    if (LD8(object + oBattleObject_Param2) == 0) {
        u32 palette = call_sprite_getPalette_battleObject_syncSpriteWithRelatedObject_80C43C4(related_of(object));
        call_sprite_setPalette_battleObject_syncSpriteWithRelatedObject_80C43C4(palette, object);
    }

    /* Copy the colour shader and the final palette. */
    u32 shader = call_sprite_getColorShader_battleObject_syncSpriteWithRelatedObject_80C43C4(related_of(object));
    call_sprite_setColorShader_battleObject_syncSpriteWithRelatedObject_80C43C4(shader, object);

    u32 final_palette = call_sprite_getFinalPalette_battleObject_syncSpriteWithRelatedObject_80C43C4(related_of(object)).r1;
    set_final_palette_battleObject_syncSpriteWithRelatedObject_80C43C4(final_palette, object);

    /* Sprite render info, then the direction flip. */
    call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_syncSpriteWithRelatedObject_80C43C4 render =
        call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_battleObject_syncSpriteWithRelatedObject_80C43C4(related_of(object));
    apply_render_info_battleObject_syncSpriteWithRelatedObject_80C43C4(render.r0, render.r2);

    ST8(object + oBattleObject_DirectionFlip,
        LD8(related_of(object) + oBattleObject_DirectionFlip));

    u32 flip = call_object_getFlip_battleObject_syncSpriteWithRelatedObject_80C43C4(object).r0;
    call_sprite_setFlip_battleObject_syncSpriteWithRelatedObject_80C43C4(flip, object);

    /* Run the handler for the current action from the jump table. */
    u32 action = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80C4480 + action);
    call_action_handler_battleObject_syncSpriteWithRelatedObject_80C43C4(handler, related, object, caller_r4, caller_lr);
}

Next battleObject_syncSpriteWithRelatedObject_80C43C4(void) {
    sync_sprite_with_related(R5, R4, LR);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSprite_80C4484 ── */
/* battleObject_updateSprite_80C4484: update a battle object's sprite each frame.
 *
 * Reads the "related object" pointer from the battle object (r5) and runs the
 * standard mosaic-scaling + alpha setup on that sprite. Then dispatches by
 * the Param3 byte of the battle object:
 *   - Param3 != 0   -> call battleObject_updateSpriteAnimIfChanged_801BCD0 (alternate update path).
 *   - Param3 == 0   -> if the battle isn't currently time-stopped, run the
 *                      generic object_updateSprite.
 *
 * Inputs  (registers): r4 r5 r7 r10 lr
 * Outputs (registers): nz c v r0 r1 r2 r3 r4 r5 r7 lr
 * Preserved: r4 r5 r7 (the original never modifies them, so the adapter
 * leaves them as-is).
 */

/* register form: calls sprite_getMosaicScalingParameters outside this file, which has no typed C interface yet */
static void get_mosaic_scaling(u32 related_obj_ptr) {
    R0 = related_obj_ptr;
    GUEST_CALL(sprite_getMosaicScalingParameters);
}

/* register form: calls sprite_setAlpha outside this file, which has no typed C interface yet */
static void set_sprite_alpha(void) {
    GUEST_CALL(sprite_setAlpha);
}

/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet */
static bool battle_is_time_stopped(void) {
    GUEST_CALL(battle_isTimeStop);
    return !ZERO_FLAG();          /* Z set -> not time-stopped; Z clear -> time-stopped */
}

/* register form: calls object_updateSprite outside this file, which has no typed C interface yet */
static void update_sprite(void) {
    GUEST_CALL(object_updateSprite);
}

/* register form: calls battleObject_updateSpriteAnimIfChanged_801BCD0 outside this file, which has no typed C interface yet */
static void alt_object_update(void) {
    GUEST_CALL(battleObject_updateSpriteAnimIfChanged_801BCD0);
}

/* Typed implementation. Performs the same work the original does, with the
 * same memory writes and the same control flow. */
static void sub_80C4484_impl(u32 battle_obj_ptr) {
    /* Pull the related-object pointer out of the battle object and run the
     * standard sprite setup (mosaic scaling parameters, then alpha). */
    get_mosaic_scaling(LD32(battle_obj_ptr + oBattleObject_RelatedObject1Ptr));
    set_sprite_alpha();

    /* Param3 selects which update path to take. */
    if (LD8(battle_obj_ptr + oBattleObject_Param3) != 0) {
        alt_object_update();
    } else if (!battle_is_time_stopped()) {
        update_sprite();
    }
}

/* Thin adapter: pulls the one argument (r5) from the guest register file,
 * calls the typed function, and returns. r4/r7/r10/lr are not touched, so
 * they round-trip unchanged, as does r5 (the original never modifies it). */
Next battleObject_updateSprite_80C4484(void) {
    sub_80C4484_impl(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56LinkedToOwner_80C44A8 ── */
/* battle_spawnObject56LinkedToOwner_80C44A8(r1..r3 = spawn x/y/z, r5 = owner BattleObject):
 * Spawns battle object type 0x56 via object_spawnType1. The original pushes
 * r5 (the owner pointer) before the call, so the callee sees it as its fifth
 * (`params`) stack argument at [SP]. On success the new object is linked
 * back to the owner, the owner's AllianceAndDirectionFlip halfword is copied
 * over, and header flag bits 0x04|0x10 are set. r0 = new object pointer, or
 * NULL if the spawn failed.
 * Flags: `mov r0, r5` is really ADDS r0, r5, #0, so it sets N/Z and clears
 * C/V; on the success path the final ORRS only updates N/Z, leaving C/V at
 * those cleared values. */

/* The flags byte sits at offset 0 of the object header; provide the offset
 * locally in case the shared header does not define the symbolic name. */

Next battle_spawnObject56LinkedToOwner_80C44A8(void) {
    u32 owner = R5;

    /* Reserve the two pushed words ({lr}, {r5}); the callee reads the saved
     * owner pointer at [SP] as its params argument. */
    SP -= 8;
    ST32(SP, owner);
    ST32(SP + 4, LR);

    R0 = 0x56;
    GUEST_CALL(object_spawnType1);

    SP += 8;

    u32 spawned = R5;          /* object_spawnType1 returns its pointer in r5 */
    R0 = spawned;
    SET_FLAGS_ADD(spawned, 0); /* mov r0, r5 == ADDS r0, r5, #0: N/Z set, C=0, V=0 */
    R5 = owner;                /* pop {r5} restores the owner pointer */

    if (spawned == 0)
        RETURN_TO_CALLER();

    ST32(spawned + oBattleObject_RelatedObject1Ptr, owner);
    ST16(spawned + oBattleObject_AllianceAndDirectionFlip,
         LD16(owner + oBattleObject_AllianceAndDirectionFlip));

    /* Set header flag bits 0x04|0x10 in the new object. */
    u32 flags = LD8(spawned + oObjectHeader_Flags) | 0x14;
    R1 = flags;
    R2 = 0x14;
    ST8(spawned + oObjectHeader_Flags, flags);
    SET_FLAGS_NZ(flags);       /* ORRS updates N/Z only; C/V stay 0/0 from the MOV */
    RETURN_TO_CALLER();
}

/* ── battle_objectSetStateActionPhase8 ── */
/* Start action phase 8 on a battle object, if there is one.
 * Returns 8 when the object was updated, else the incoming value unchanged
 * (the original leaves r1 alone when the object pointer is null). */
static u32 set_object_action_phase8(u32 battle_object, u32 incoming_r1) {
    if (battle_object == 0)
        return incoming_r1;
    ST32(battle_object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, 8);
    return 8;
}

/* battle_objectSetStateActionPhase8(r0 = battle object, r1 = passthrough) -> r1 */
Next battle_objectSetStateActionPhase8(void) {
    R1 = set_object_action_phase8(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_EndObjectCurrentAnim_80C44D2 ── */
/* battle_EndObjectCurrentAnim_80C44D2(r0 = battle object):
 * End the object's current animation: write 0xFF (finished) into its
 * current-animation slot and call battleObject_updateSpriteAnimIfChanged_801BCD0 to refresh its animation
 * state. A NULL object pointer is a no-op. r4/r5 are preserved.
 * Flags: with a NULL object they come from the tst; otherwise the last
 * flag-setting instruction before the call is the Thumb "mov r5, r0",
 * which is really "adds r5, r0, #0" and clears C/V. */
Next battle_EndObjectCurrentAnim_80C44D2(void) {
    u32 savedR5 = R5;

    SET_FLAGS_NZ(R0);              /* tst r0, r0 */
    if (R0 == 0)
        RETURN_TO_CALLER();

    ST8(R0 + oBattleObject_CurAnimCopy, 0xFF);
    R5 = R0;                       /* helper takes the object in r5 */
    SET_FLAGS_ADD(R0, 0);          /* "mov r5, r0" == adds r5, r0, #0 */
    GUEST_CALL(battleObject_updateSpriteAnimIfChanged_801BCD0);
    R5 = savedR5;                  /* pop {r5} restores the caller's r5 */
    RETURN_TO_CALLER();
}

/* ── battle_setExtraVars ── */
/* Store the extra-vars word of a battle object.
 * r0 = battle object address, r1 = value to write into ExtraVars. */
static void battle_setExtraVars_impl(u32 object, u32 extraVars) {
    ST32(object + oBattleObject_ExtraVars, extraVars);
}

Next battle_setExtraVars(void) {
    battle_setExtraVars_impl(R0, R1);
    RETURN_TO_CALLER();
}

/* ── t1_0x57_80C4530 ── */
/* t1_0x57_80C4530 -- battle-object state handler dispatch.
 *
 * r5 holds a battle object. Its CurState byte selects an entry from the
 * handler table at off_80C4544 (init from related object + load sprite /
 * copy state & sync sprite from related / free memory), and that routine
 * runs with r0 = object. r10 is only forwarded to the handler, and the
 * results in r5/r8-r12 are whatever the handler leaves behind, so neither
 * the typed function nor the adapter touches them. */

/* Call the handler at `handler` with r0 = object.
 * register form: dispatch through a code address read from the state table. */
static u32 call_state_handler_t1_0x57_80C4530(u32 handler, u32 object) {
    R0 = object;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Look up and run the state handler for this object. The original indexes
 * the table with the raw state byte (ldr r1, [r1, r0]), so keep that. */
static void battle_object_state_dispatch(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80C4544 + state);
    call_state_handler_t1_0x57_80C4530(handler, object);
}

Next t1_0x57_80C4530(void) {
    battle_object_state_dispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initFromRelatedAndLoadSprite_80C4550 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initFromRelatedAndLoadSprite_80C4550;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initFromRelatedAndLoadSprite_80C4550 call_sprite_load_battleObject_initFromRelatedAndLoadSprite_80C4550(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initFromRelatedAndLoadSprite_80C4550){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initFromRelatedAndLoadSprite_80C4550;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initFromRelatedAndLoadSprite_80C4550 call_sprite_loadAnimationData_battleObject_initFromRelatedAndLoadSprite_80C4550(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initFromRelatedAndLoadSprite_80C4550){ R2, R4, R5 };
}

typedef struct { u32 r1, r3; } call_sprite_noShadow_result_battleObject_initFromRelatedAndLoadSprite_80C4550;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battleObject_initFromRelatedAndLoadSprite_80C4550 call_sprite_noShadow_battleObject_initFromRelatedAndLoadSprite_80C4550(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battleObject_initFromRelatedAndLoadSprite_80C4550){ R1, R3 };
}

/* register form: generated wrapper: battleObject_getDamageElementOrPalette_80C46CC has no typed C interface yet */
static inline u32 call_battleObject_getDamageElementOrPalette_80C46CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_getDamageElementOrPalette_80C46CC);
    return R0;
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initFromRelatedAndLoadSprite_80C4550(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initFromRelatedAndLoadSprite_80C4550(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r5; } call_sprite_update_result_battleObject_initFromRelatedAndLoadSprite_80C4550;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_initFromRelatedAndLoadSprite_80C4550 call_sprite_update_battleObject_initFromRelatedAndLoadSprite_80C4550(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_initFromRelatedAndLoadSprite_80C4550){ R2, R5 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battleObject_copyStateAndSyncSpriteFromRelated_80C458C_result;
/* register form: generated wrapper: battleObject_copyStateAndSyncSpriteFromRelated_80C458C has no typed C interface yet */
static inline call_battleObject_copyStateAndSyncSpriteFromRelated_80C458C_result call_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_copyStateAndSyncSpriteFromRelated_80C458C);
    return (call_battleObject_copyStateAndSyncSpriteFromRelated_80C458C_result){ R5, R8, R9, R10, R11, R12 };
}

/* Bring a freshly created battle object into play: load its sprite resource
 * from the parameters copied off the related object, apply its damage-element
 * palette, start the related object's current animation (offset by Param4),
 * and mark it as entering the CUR_STATE_UPDATE phase. r10 is only used by the
 * final copy/sync helper, which reads it as it stands. On return r5 and
 * r8-r12 hold whatever battleObject_copyStateAndSyncSpriteFromRelated_80C458C
 * leaves behind. */
static void battleObject_initFromRelatedAndLoadSprite(u32 obj) {
    /* Load the sprite resource described by the object's parameters. */
    u32 param1 = LD8(obj + oBattleObject_Param1);
    u32 param2 = LD8(obj + oBattleObject_Param2);
    call_sprite_load_battleObject_initFromRelatedAndLoadSprite_80C4550(0x80, param1, param2, obj);
    call_sprite_loadAnimationData_battleObject_initFromRelatedAndLoadSprite_80C4550(obj);
    call_sprite_noShadow_battleObject_initFromRelatedAndLoadSprite_80C4550(obj);

    /* Apply the palette for this object's damage element. */
    u32 palette = call_battleObject_getDamageElementOrPalette_80C46CC(obj);
    call_sprite_setPalette_battleObject_initFromRelatedAndLoadSprite_80C4550(palette, obj);

    /* Start the animation the related object is currently in, advanced by
     * Param4, and record it in the object's CurAnim pair. */
    u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
    u32 anim = LD8(related + oBattleObject_CurAnim) + LD8(obj + oBattleObject_Param4);
    ST16(obj + oBattleObject_CurAnimAndCurAnimCopy, anim);
    call_sprite_setAnimation_battleObject_initFromRelatedAndLoadSprite_80C4550(anim, obj);

    /* Load the new animation's frame data and run one sprite update. */
    call_sprite_loadAnimationData_battleObject_initFromRelatedAndLoadSprite_80C4550(obj);
    call_sprite_update_battleObject_initFromRelatedAndLoadSprite_80C4550(obj);

    /* Enter the update state, then sync state and sprite with the related object. */
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    call_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(obj);
}

/* battleObject_initFromRelatedAndLoadSprite_80C4550(r5 = battle object, r10 passes through)
 * -> r5 r8 r9 r10 r11 r12, all left by the copy/sync call. */
Next battleObject_initFromRelatedAndLoadSprite_80C4550(void) {
    battleObject_initFromRelatedAndLoadSprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_copyStateAndSyncSpriteFromRelated_80C458C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C call_sprite_loadAnimationData_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C){ R4, R5 };
}

/* register form: generated wrapper: battleObject_getDamageElementOrPalette_80C46CC has no typed C interface yet */
static inline u32 call_battleObject_getDamageElementOrPalette_80C46CC_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_getDamageElementOrPalette_80C46CC);
    return R0;
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_getColorShader has no typed C interface yet */
static inline u32 call_sprite_getColorShader_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getColorShader);
    return R0;
}

/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline void call_sprite_setColorShader_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
}

typedef struct { u32 r1; } call_sprite_getFinalPalette_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C;
/* register form: generated wrapper: sprite_getFinalPalette has no typed C interface yet */
static inline call_sprite_getFinalPalette_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C call_sprite_getFinalPalette_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getFinalPalette);
    return (call_sprite_getFinalPalette_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C){ R1 };
}

typedef struct { u32 r0, r2; } call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C;
/* register form: generated wrapper: obj_getSpriteFlag10AndRenderInfoHigh_8002F3E has no typed C interface yet */
static inline call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r0) {
    R0 = r0;
    GUEST_CALL(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E);
    return (call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C){ R0, R2 };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C call_object_getFlip_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C){ R0 };
}

typedef struct { u32 r2, r3; bool z, n, c, v; } call_sprite_setFlip_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C call_sprite_setFlip_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OBJ_POS_X          0x34
#define OBJ_POS_Y          0x38
#define OBJ_POS_Z          0x3C
#define OBJ_FLAG_VISIBLE   0x02
#define FOLLOWER_OFFSET    0x10000   /* 1.0 in 16.16 fixed point */

/* register form: sprite_setFinalPalette has no generated wrapper. */
static void set_final_palette(u32 palette, u32 self) {
    R1 = palette;
    R5 = self;
    GUEST_CALL(sprite_setFinalPalette);
}

/* register form: loc_8002F02 has no generated wrapper. It applies the values
 * returned by obj_getSpriteFlag10AndRenderInfoHigh_8002F3E to this sprite. */
static void apply_sprite_render_info(u32 flag, u32 render_info, u32 self) {
    R0 = flag;
    R2 = render_info;
    R5 = self;
    GUEST_CALL(loc_8002F02);
}

/* register form: call through the per-action jump table. r4 still holds the
 * related object, as it does in the original. */
static void run_action_handler_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(u32 handler, u32 action, u32 related, u32 self) {
    R0 = action;
    R1 = handler;
    R4 = related;
    R5 = self;
    GUEST_CALL_ADDR(handler);
}

/* Make this object mirror its related object (animation, position, visibility,
 * palette, shading and facing), then run the handler for its current action. */
static void copy_state_from_related(u32 self) {
    u32 related = LD32(self + oBattleObject_RelatedObject1Ptr);

    /* Animation is the related object's, shifted by Param4; restart it only on change. */
    u32 anim = LD8(related + oBattleObject_CurAnim) + LD8(self + oBattleObject_Param4);
    ST8(self + oBattleObject_CurAnim, anim);
    if (anim != LD8(self + oBattleObject_CurAnimCopy)) {
        call_sprite_setAnimation_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(anim, self);
        call_sprite_loadAnimationData_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(self);
    }

    /* Copy the position, pulling Y and Z back by one unit if ExtraVars is set. */
    u32 x = LD32(related + OBJ_POS_X);
    u32 y = LD32(related + OBJ_POS_Y);
    u32 z = LD32(related + OBJ_POS_Z);
    if (LD32(self + oBattleObject_ExtraVars) != 0) {
        y -= FOLLOWER_OFFSET;
        z -= FOLLOWER_OFFSET;
    }
    ST32(self + OBJ_POS_X, x);
    ST32(self + OBJ_POS_Y, y);
    ST32(self + OBJ_POS_Z, z);

    /* Take over the related object's visibility bit. */
    u32 own_flags = LD8(self + oObjectHeader_Flags) & ~(u32)OBJ_FLAG_VISIBLE;
    u32 visible = LD8(related + oObjectHeader_Flags) & OBJ_FLAG_VISIBLE;
    ST8(self + oObjectHeader_Flags, own_flags | visible);

    /* Palette and color effects. */
    call_sprite_setPalette_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(call_battleObject_getDamageElementOrPalette_80C46CC_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(self), self);

    u32 shader = call_sprite_getColorShader_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(LD32(self + oBattleObject_RelatedObject1Ptr));
    call_sprite_setColorShader_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(shader, self);

    u32 final_palette =
        call_sprite_getFinalPalette_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(LD32(self + oBattleObject_RelatedObject1Ptr)).r1;
    set_final_palette(final_palette, self);

    call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result_battleObject_copyStateAndSyncSpriteFromRelated_80C458C info =
        call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(
            LD32(self + oBattleObject_RelatedObject1Ptr));
    apply_sprite_render_info(info.r0, info.r2, self);

    /* Face the same way as the related object. */
    u32 source = LD32(self + oBattleObject_RelatedObject1Ptr);
    ST8(self + oBattleObject_DirectionFlip, LD8(source + oBattleObject_DirectionFlip));
    call_sprite_setFlip_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(call_object_getFlip_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(self).r0, self);

    /* CurAction is a byte offset into the handler table. */
    u32 action = LD8(self + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80C4614 + action);
    run_action_handler_battleObject_copyStateAndSyncSpriteFromRelated_80C458C(handler, action, related, self);
}

/* battleObject_copyStateAndSyncSpriteFromRelated_80C458C(r5 = battle object) */
Next battleObject_copyStateAndSyncSpriteFromRelated_80C458C(void) {
    copy_state_from_related(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sprite_getMosaicScalingParameters_result_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C;
/* register form: generated wrapper: sprite_getMosaicScalingParameters has no typed C interface yet */
static inline call_sprite_getMosaicScalingParameters_result_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C call_sprite_getMosaicScalingParameters_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getMosaicScalingParameters);
    return (call_sprite_getMosaicScalingParameters_result_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C){ R0, R2 };
}

typedef struct { u32 r1, r2, r3, r7; bool c, v; } call_sprite_setAlpha_result_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C;
/* register form: generated wrapper: sprite_setAlpha has no typed C interface yet */
static inline call_sprite_setAlpha_result_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C call_sprite_setAlpha_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setAlpha);
    return (call_sprite_setAlpha_result_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C){ R1, R2, R3, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_getStateUnk5c_800139A has no typed C interface yet */
static inline u32 call_battle_getStateUnk5c_800139A_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C(void) {
    GUEST_CALL(battle_getStateUnk5c_800139A);
    return R0;
}

typedef struct { u32 r5; } call_battleObject_updateSprite_80C464C_result;
/* register form: generated wrapper: battleObject_updateSprite_80C464C has no typed C interface yet */
static inline call_battleObject_updateSprite_80C464C_result call_battleObject_updateSprite_80C464C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateSprite_80C464C);
    return (call_battleObject_updateSprite_80C464C_result){ R5 };
}

/* Update a battle object's mosaic-scaled sprite, then force it into its
 * "done acting" state unless the battle state says the mosaic is still in
 * effect. r5 is the battle object; r10 is the battle state, untouched here. */

/* Typed body: takes the object pointer, returns the object pointer as the
 * original leaves it in r5 (unchanged on the early-exit path, or whatever
 * battleObject_updateSprite_80C464C leaves behind). */
static u32 battleObject_updateSpriteMosaicAndExitIfNotScaled(u32 self)
{
    /* Fetch the mosaic scaling of the related sprite and apply it as alpha. */
    call_sprite_getMosaicScalingParameters_result_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C mosaic =
        call_sprite_getMosaicScalingParameters_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C(LD32(self + oBattleObject_RelatedObject1Ptr));
    call_sprite_setAlpha_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C(mosaic.r0, mosaic.r2, self);

    /* Bit 1 of the battle state word decides whether we bail out early
     * (lsr #2 puts that bit into the carry flag; bcc exits when it is clear). */
    u32 state = call_battle_getStateUnk5c_800139A_battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C();
    if (((state >> 1) & 1u) == 0u)
        return self;

    /* While acting, clear the object's "active" flag if Param3 says so. */
    if (LD8(self + oBattleObject_Param3) == 0) {
        u32 flags = LD8(self + oObjectHeader_Flags);
        ST8(self + oObjectHeader_Flags, flags & ~4u);
    }

    /* Record that the object has finished its current action... */
    ST8(self + oBattleObject_CurAction, 4);
    ST16(self + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    /* ...and refresh its sprite. */
    return call_battleObject_updateSprite_80C464C(self).r5;
}

/* inputs: r5 r10 lr; outputs: r5; clobbers: nz c v r0-r3 lr */
Next battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C(void)
{
    R5 = battleObject_updateSpriteMosaicAndExitIfNotScaled(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSprite_80C464C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sprite_getMosaicScalingParameters_result;
/* register form: generated wrapper: sprite_getMosaicScalingParameters has no typed C interface yet */
static inline call_sprite_getMosaicScalingParameters_result call_sprite_getMosaicScalingParameters(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getMosaicScalingParameters);
    return (call_sprite_getMosaicScalingParameters_result){ R0, R2 };
}

typedef struct { u32 r2, r3, r7; } call_sprite_setAlpha_result;
/* register form: generated wrapper: sprite_setAlpha has no typed C interface yet */
static inline call_sprite_setAlpha_result call_sprite_setAlpha(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setAlpha);
    return (call_sprite_setAlpha_result){ R2, R3, R7 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battleObject_updateSprite_80C464C;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_updateSprite_80C464C call_battle_isTimeStop_battleObject_updateSprite_80C464C(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_updateSprite_80C464C){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result_battleObject_updateSprite_80C464C;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_battleObject_updateSprite_80C464C call_object_updateSprite_battleObject_updateSprite_80C464C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_battleObject_updateSprite_80C464C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpriteTimestop_result_battleObject_updateSprite_80C464C;
/* register form: generated wrapper: object_updateSpriteTimestop has no typed C interface yet */
static inline call_object_updateSpriteTimestop_result_battleObject_updateSprite_80C464C call_object_updateSpriteTimestop_battleObject_updateSprite_80C464C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteTimestop);
    return (call_object_updateSpriteTimestop_result_battleObject_updateSprite_80C464C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_battleObject_updateSpriteAnimIfChanged_801BCD0_result;
/* register form: generated wrapper: battleObject_updateSpriteAnimIfChanged_801BCD0 has no typed C interface yet */
static inline call_battleObject_updateSpriteAnimIfChanged_801BCD0_result call_battleObject_updateSpriteAnimIfChanged_801BCD0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateSpriteAnimIfChanged_801BCD0);
    return (call_battleObject_updateSpriteAnimIfChanged_801BCD0_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Update a battle object's sprite for this frame.
 *
 * First the object's related object is asked for its mosaic scaling parameters
 * and they are applied as the alpha/blend settings. Then the sprite update
 * itself is picked by the object's Param3:
 *   1 -> timestop-aware sprite update,
 *   2 -> only advance the animation if it changed,
 *   otherwise -> normal sprite update, but skipped while time is stopped.
 * In the "otherwise" case the update is also skipped when the object carries
 * one of the collision flags 0x100800 (and ExtraVars+0xC is set), e.g. while
 * it is in a state where its sprite must not be touched.
 *
 * object (r5) is passed through unchanged, as the original leaves it. */
static u32 battleObject_updateSprite_body(u32 object) {
    u32 related = LD32(object + oBattleObject_RelatedObject1Ptr);

    call_sprite_getMosaicScalingParameters_result mosaic =
        call_sprite_getMosaicScalingParameters(related);
    call_sprite_setAlpha(mosaic.r0, mosaic.r2, object);

    u32 extra = LD32(object + oBattleObject_ExtraVars + 0xC);
    if (extra != 0) {
        u32 collision = LD32(related + oBattleObject_CollisionDataPtr);
        u32 flags1 = LD32(collision + oCollisionData_ObjectFlags1);
        if (flags1 & 0x100800)
            return object;              /* flagged: leave the sprite alone */
    }

    u32 param3 = LD8(object + oBattleObject_Param3);
    if (param3 == 1) {
        call_object_updateSpriteTimestop_battleObject_updateSprite_80C464C(object);
    } else if (param3 == 2) {
        call_battleObject_updateSpriteAnimIfChanged_801BCD0(object);
    } else {
        /* battle_isTimeStop: flags Z set when time is NOT stopped. */
        if (!call_battle_isTimeStop_battleObject_updateSprite_80C464C().z)
            return object;              /* time stopped: no update */
        call_object_updateSprite_battleObject_updateSprite_80C464C(object);
    }
    return object;
}

/* battleObject_updateSprite_80C464C(r5 = object, r10 = battle state) -> r5 */
Next battleObject_updateSprite_80C464C(void) {
    R5 = battleObject_updateSprite_body(R5);
    RETURN_TO_CALLER();
}

/* ── spawn_t1_0x47_probablyGeneric_80C468C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4, r5, r6, r7; } call_object_spawnType1_result_spawn_t1_0x47_probablyGeneric_80C468C;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result_spawn_t1_0x47_probablyGeneric_80C468C call_object_spawnType1_spawn_t1_0x47_probablyGeneric_80C468C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result_spawn_t1_0x47_probablyGeneric_80C468C){ R1, R4, R5, R6, R7 };
}

enum {
    SPAWNED_OBJECT_ID = 0x57,   /* type-1 object index passed to the spawner */
    SPAWNED_FLAG_BIT  = 0x04,   /* header flag set on the new object */
};

typedef struct {
    u32 object;     /* the new object, or 0 if none could be spawned */
    u32 r1;         /* new header flags, or what the spawner left in r1 */
    u32 r2;         /* the flag bit, or the first extra var if nothing spawned */
    u32 extra_var1; /* second extra var, handed back unchanged */
    u32 parent;     /* spawning object, handed back unchanged */
} ChildSpawn;

/* Spawn object 0x57 as a child of `parent`: link it back to the parent, copy the
 * parent's alliance, store two extra vars and set a header flag. */
static ChildSpawn spawn_child_object(u32 x, u32 y, u32 z, u32 params, u32 parent) {
    call_object_spawnType1_result_spawn_t1_0x47_probablyGeneric_80C468C spawned =
        call_object_spawnType1_spawn_t1_0x47_probablyGeneric_80C468C(SPAWNED_OBJECT_ID, x, y, z, params);
    u32 child = spawned.r5;
    ChildSpawn result = { child, spawned.r1, y, z, parent };

    if (child == 0)
        return result;

    ST32(child + oBattleObject_RelatedObject1Ptr, parent);
    ST8(child + oBattleObject_Alliance, LD8(parent + oBattleObject_Alliance));
    /* the y and z arguments double as the child's first two extra vars */
    ST32(child + oBattleObject_ExtraVars, y);
    ST32(child + oBattleObject_ExtraVars + 4, z);

    u32 flags = LD8(child + oObjectHeader_Flags) | SPAWNED_FLAG_BIT;
    ST8(child + oObjectHeader_Flags, flags);

    result.r1 = flags;
    result.r2 = SPAWNED_FLAG_BIT;
    return result;
}

/* spawn_t1_0x47(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent) -> r0 = new object or 0 */
Next spawn_t1_0x47_probablyGeneric_80C468C(void) {
    ChildSpawn spawn = spawn_child_object(R1, R2, R3, R4, R5);
    R0 = spawn.object;
    R1 = spawn.r1;
    R2 = spawn.r2;
    R3 = spawn.extra_var1;
    R5 = spawn.parent;
    SET_FLAGS_ADD(R0, 0);   /* C and V clear, from `mov r0, r5` */
    RETURN_TO_CALLER();
}

/* ── battle_setObjectStateActionPhase8 ── */
/* Advance an object into action phase 8: store the phase and report it in r1. */
static u32 battle_setObjectStateActionPhase8_impl(u32 object) {
    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, 8);
    return 8;
}

Next battle_setObjectStateActionPhase8(void) {
    R1 = battle_setObjectStateActionPhase8_impl(R0);
    RETURN_TO_CALLER();
}

/* ── object_setFlag ── */
/* Set the "flag" slot of a battle object's extra vars to 1.
 * (object_setFlag: writes 1 to [object + oBattleObject_ExtraVars + 8].)
 * Returns 1 — the value stored, which is also what the original leaves in r1
 * and tests for the N/Z flags. */
static u32 object_setFlag_impl(u32 object) {
    ST32(object + oBattleObject_ExtraVars + 8, 1);
    return 1;
}

/* object_setFlag(r0 = battle object) -> r1 = 1, nz from the stored value */
Next object_setFlag(void) {
    R1 = object_setFlag_impl(R0);
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── battle_setObjectExtraFlagC_80C46C6 ── */
/* Mark a battle object's 13th extra var as 1 (likely a "has acted"/reset flag). */
static void set_object_extra_flag(u32 object) {
    ST32(object + oBattleObject_ExtraVars + 0xC, 1);
}

/* battle_setObjectExtraFlagC_80C46C6(r0 = battle object) */
Next battle_setObjectExtraFlagC_80C46C6(void) {
    set_object_extra_flag(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_getDamageElementOrPalette_80C46CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_getPalette has no typed C interface yet */
static inline u32 call_sprite_getPalette_battleObject_getDamageElementOrPalette_80C46CC(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getPalette);
    return R0;
}

typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result call_GetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result){ R0, R1, R6 };
}

/* Get the damage-element / palette selector for a battle object (r5 = object).
 *
 * - If ExtraVars+4 holds 0xFF, the object defers to its related object and the
 *   result is that object's sprite palette.
 * - Otherwise ExtraVars+4 itself is the result, unless ExtraVars+8 holds a
 *   Navi ID: then the Navi's alliance stats (byte 0x0E) are looked up instead,
 *   with unknown IDs (0xFF from the table) becoming 0x0C.
 */
static u32 battleObject_getDamageElementOrPalette(u32 object) {
    u32 override = LD32(object + (oBattleObject_ExtraVars + 4));

    if (override == 0xFF) {
        u32 related = LD32(object + oBattleObject_RelatedObject1Ptr);
        return call_sprite_getPalette_battleObject_getDamageElementOrPalette_80C46CC(related);
    }

    u32 naviId = LD32(object + (oBattleObject_ExtraVars + 8));
    if (naviId == 0)
        return override;

    u32 statsByte = call_GetBattleNaviStatsByte_AllianceFromBattleObject(0xE, object).r0;
    if (statsByte == 0xFF)
        return 0x0C;
    return override;
}

/* battleObject_getDamageElementOrPalette_80C46CC(r5 = battle object) -> r0 */
Next battleObject_getDamageElementOrPalette_80C46CC(void) {
    R0 = battleObject_getDamageElementOrPalette(R5);
    RETURN_TO_CALLER();
}

/* ── t1_0x5e_pinkRingOnCounter_80C4B18 ── */
/* t1_0x5e_pinkRingOnCounter_80C4B18: tick function of the tutorial battle
 * object that draws the pink "counter hit" ring over MegaMan.
 *
 * Each tick it runs the handler for the object's current state (the handler
 * table holds one routine per state: init, update, free), and then animates
 * the object's sprite unless the battle is in a time-stop or is paused.
 * Omitting those two guards is what keeps the pink ring from showing up when
 * MegaMan lands a counter hit. */
enum {
    PINKRING_STATE_INIT = 0,
    PINKRING_STATE_RUN  = 4,
    PINKRING_STATE_FREE = 8,
};

/* Offset of the current-state byte in a battle object (oBattleObject_CurState). */
#define OBJ_CUR_STATE_OFFSET 8

Next t1_0x5e_pinkRingOnCounter_80C4B18(void) {
    u32 state = LD8(R5 + OBJ_CUR_STATE_OFFSET);

    /* Dispatch to the state handler; the handler sees R0 = state and
     * R1 = handler address, exactly as the original leaves them. */
    R0 = state;
    R1 = LD32(A_off_80C4B3C + state);
    switch (state) {
    case PINKRING_STATE_INIT: GUEST_CALL(battle_stateEnter_loadSprite0x80_80C4B48);       break;
    case PINKRING_STATE_RUN:  GUEST_CALL(battleObject_refreshAndMirrorRelated_80C4B84);       break;
    case PINKRING_STATE_FREE: GUEST_CALL(object_freeMemory); break;
    }

    /* Freeze the sprite while time-stopped (e.g. during a counter hit). */
    GUEST_CALL(battle_isTimeStop);
    if (R0 != 0)
        RETURN_TO_CALLER();

    /* ...and while the battle is paused. */
    GUEST_CALL(battle_isPaused);
    if (R0 != 0)
        RETURN_TO_CALLER();

    GUEST_CALL(UpdateBattleObjectSprite);

    RETURN_TO_CALLER();
}

/* ── battle_stateEnter_loadSprite0x80_80C4B48 ── */
/* battle_stateEnter_loadSprite0x80_80C4B48: state-entry handler for a battle object (r5 = object).
 *
 * Loads the object's sprite resources, selects and starts the animation for
 * this state, switches the object into the "update" phase, and then runs the
 * per-frame update hook (battleObject_refreshAndMirrorRelated_80C4B84).
 *
 * The original pushes/pops r4 around the calls, so R4 must be preserved even
 * though callees clobber it. r5, r6 and r10 are left untouched. */

/* Phase value stored into oBattleObject_CurPhaseAndPhaseInitialized. */
#define CUR_STATE_UPDATE 4

Next battle_stateEnter_loadSprite0x80_80C4B48(void) {
    u32 saved_r4 = R4;

    /* Load sprite resources: sprite 0x80, animation 0x14, palette 0x16. */
    R0 = 0x80;
    R1 = 0x14;
    R2 = 0x16;
    GUEST_CALL(sprite_load);

    GUEST_CALL(sprite_loadAnimationData);
    GUEST_CALL(sprite_noShadow);

    /* Set flag bit 1 in the object header flags (at offset 0). */
    ST8(R5, LD8(R5) | 2);

    /* Ask which animation this state starts with (result in r1) and apply it. */
    GUEST_CALL(battleObject_decideDeathEffectKind_80C4C52);
    u32 anim = R1;
    ST8(R5 + oBattleObject_CurAnim, anim);
    ST8(R5 + oBattleObject_CurAnimCopy, anim);
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);

    GUEST_CALL(sprite_loadAnimationData);
    GUEST_CALL(sprite_update);

    /* Advance to the "update" phase of the current state action. */
    ST32(R5 + oBattleObject_CurPhaseAndPhaseInitialized, CUR_STATE_UPDATE);

    /* Run the per-frame update for this state; its results in r0-r3 are ours. */
    GUEST_CALL(battleObject_refreshAndMirrorRelated_80C4B84);

    /* pop {r4, pc}: restore the caller's r4. */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_refreshAndMirrorRelated_80C4B84 ── */
/* battleObject_refreshAndMirrorRelated_80C4B84: refresh a battle object – update its animation, alliance gate,
 * mirror related-object state (extra vars, direction/sprite flip), and
 * handle emotion data before freeing memory. */

#define ANIM_ACTIVE     0x02u
#define ANIM_CLEAR_MASK 0xFDu  /* ~ANIM_ACTIVE */
#define REL_FLAG_4      0x04u
#define EXTRA_VARS_OFF  0x34u

/* register form: calls battleObject_decideDeathEffectKind_80C4C52 outside this file, which has no typed C interface yet */
static u32 get_new_anim(u32 obj) {
    R5 = obj;
    GUEST_CALL(battleObject_decideDeathEffectKind_80C4C52);
    return R1;
}

/* register form: calls battle_findPlayerByAlliance_800EB6C outside this file, which has no typed C interface yet */
static u32 check_alliance_valid(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(battle_findPlayerByAlliance_800EB6C);
    return R0;
}

/* register form: calls nullsub_10 outside this file, which has no typed C interface yet */
static void call_nullsub_10(void) {
    GUEST_CALL(nullsub_10);
}

/* register form: calls object_getFlag outside this file, which has no typed C interface yet */
static u32 object_flag(u32 related) {
    R5 = related;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* register form: calls object_getFlip outside this file, which has no typed C interface yet */
static u32 object_flip(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_getFlip);
    return R0;
}

/* register form: calls sprite_setFlip outside this file, which has no typed C interface yet */
static void call_sprite_set_flip(u32 obj, u32 flip) {
    R5 = obj;
    R0 = flip;
    GUEST_CALL(sprite_setFlip);
}

/* register form: calls callPossiblyGetBattleEmotion_8015B54 outside this file, which has no typed C interface yet */
static u32 get_battle_emotion(u32 obj, u32 alliance, u32 related) {
    R0 = alliance;
    R4 = related;
    R5 = obj;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return R0;
}

/* register form: calls object_freeMemory outside this file, which has no typed C interface yet */
static void call_object_free_memory(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_freeMemory);
}

/* register form: replicates the original's final "cmp r0, #2" flag state on the emotion==2 early-return path */
static void set_flags_emotion_eq2(void) {
    SET_FLAGS_CMP(2, 2);
}

/* Mark this object as active, then gate on alliance validity. */
static void update_active_flag(u32 obj) {
    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | ANIM_ACTIVE);

    u32 valid = check_alliance_valid(LD8(obj + oBattleObject_Alliance));

    if (valid == 0) {
        ST8(obj + oObjectHeader_Flags,
            LD8(obj + oObjectHeader_Flags) & ANIM_CLEAR_MASK);
    } else {
        ST8(obj + oObjectHeader_Flags,
            LD8(obj + oObjectHeader_Flags) | ANIM_ACTIVE);

        if (LD8(obj + oBattleObject_DirectionAngle) == 0) {
            ST8(obj + oObjectHeader_Flags,
                LD8(obj + oObjectHeader_Flags) & ANIM_CLEAR_MASK);
        }
    }
}

/* Mirror related-object properties into this object. Returns the related pointer (R4). */
static u32 mirror_related(u32 obj) {
    u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);

    /* Clear active flag if the related object carries the hidden bit. */
    if (object_flag(related) & REL_FLAG_4) {
        ST8(obj + oObjectHeader_Flags,
            LD8(obj + oObjectHeader_Flags) & ANIM_CLEAR_MASK);
    }

    related = LD32(obj + oBattleObject_RelatedObject1Ptr);

    /* Copy three extra-variable words from related → obj. */
    ST32(obj + EXTRA_VARS_OFF,       LD32(related + EXTRA_VARS_OFF));
    ST32(obj + EXTRA_VARS_OFF + 4,   LD32(related + EXTRA_VARS_OFF + 4));
    ST32(obj + EXTRA_VARS_OFF + 8,   LD32(related + EXTRA_VARS_OFF + 8));

    /* Sync direction flip byte. */
    ST8(obj + oBattleObject_DirectionFlip,
        LD8(related + oBattleObject_DirectionFlip));

    /* Sync sprite horizontal flip. */
    call_sprite_set_flip(obj, object_flip(obj));

    return related;
}

/* If the emotion pointer is set, query battle emotion; otherwise fall through to free.
 * Returns 0 on all paths (the only difference is whether freeMemory was called).
 * Flags and R0–R3 are left in the global register file by the helpers. */
static void process_emotion(u32 obj, u32 related) {
    u32 emotion_data = LD32(LD32(obj + oBattleObject_ExtraVars + 4));

    if (emotion_data != 0) {
        u32 alliance = LD8(obj + oBattleObject_Alliance);
        u32 emotion = get_battle_emotion(obj, alliance, related);

        if (emotion == 2) {
            set_flags_emotion_eq2();
            return;
        }

        /* Clear the emotion pointer. */
        ST32(LD32(obj + oBattleObject_ExtraVars + 4), 0);
    }

    call_object_free_memory(obj);
}

/* Main body: returns the related-object pointer (becomes R4 for the caller). */
static u32 sub_80C4B84_body(u32 obj) {
    /* Update current animation slot. */
    u32 anim = get_new_anim(obj);
    ST8(obj + oBattleObject_CurAnim, anim);

    /* Alliance-gated active flag. */
    update_active_flag(obj);

    call_nullsub_10();

    /* Mirror related-object state. */
    u32 related = mirror_related(obj);

    /* Emotion / free-memory handling. */
    process_emotion(obj, related);

    return related;
}

/* battleObject_refreshAndMirrorRelated_80C4B84(r5 = battle object) -> r4 = related object; r0–r3/flags from last callee */
Next battleObject_refreshAndMirrorRelated_80C4B84(void) {
    R4 = sub_80C4B84_body(R5);
    RETURN_TO_CALLER();
}

/* ── SpawnCounterPinkRingMaybe_80C4C12 ── */
/* OBJECT_FLAG_PAUSE_UPDATE: bit in oObjectHeader_Flags that suspends an
 * object's normal update until something clears it. */

/* SpawnCounterPinkRingMaybe_80C4C12
 *   r1 = x, r2 = y, r3 = z, r4 = spawn params,
 *   r5 = owner BattleObject (the one that scored the counter hit),
 *   r7 = pointer that receives the new object.
 *
 * Spawns battle object type 0x5E -- the pink ring that hovers over MegaMan
 * after a counter hit -- copies the owner's alliance/direction-flip state
 * into it, links the two objects together, reports the new ring through the
 * out pointer, and pauses its updates until its script takes over. */
Next SpawnCounterPinkRingMaybe_80C4C12(void) {
    u32 owner = R5;

    /* object_spawnType1(r0 = object type, r1..r3 = x/y/z, r4 = params);
     * the new object comes back in r5. */
    R0 = 0x5E;
    GUEST_CALL(object_spawnType1);
    u32 ring = R5;
    R5 = owner; /* the callee returns in r5, but r5 is preserved for the caller */

    if (ring != 0) {
        /* inherit the owner's alliance / direction-flip halfword */
        ST16(ring + oBattleObject_AllianceAndDirectionFlip,
             LD16(owner + oBattleObject_AllianceAndDirectionFlip));

        /* link ring -> owner, and hand the ring back through the out pointer */
        ST32(ring + oBattleObject_RelatedObject1Ptr, owner);
        ST32(ring + oBattleObject_ExtraVars + 4, R7);
        ST32(R7, ring);

        ST8(ring + oBattleObject_DirectionAngle, 1);

        /* set the pause-update flag on the ring's object header;
         * the original leaves the flag value in r2 */
        R2 = OBJECT_FLAG_PAUSE_UPDATE;
        ST8(ring, LD8(ring) | R2);
    }

    RETURN_TO_CALLER();
}

/* ── battleObject_decideDeathEffectKind_80C4C52 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_decideDeathEffectKind_80C4C52;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_decideDeathEffectKind_80C4C52 call_unpackVerActorTyAndAIIdx_800F29C_battleObject_decideDeathEffectKind_80C4C52(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_decideDeathEffectKind_80C4C52){ R1, R2 };
}

/* Pick the death effect kind for a battle object from the actor type of its related object.
 * Types below 0x23 are returned unchanged; 0x23, 0x25-0x29 and 0x2F give kind 0xC;
 * 0x24 and every other higher type give kind 0xD. */
static u32 decide_death_effect_kind(u32 battleObject) {
    u32 relatedObject = LD32(battleObject + oBattleObject_RelatedObject1Ptr);
    u32 nameId = LD16(relatedObject + oBattleObject_NameID);
    u32 actorType = call_unpackVerActorTyAndAIIdx_800F29C_battleObject_decideDeathEffectKind_80C4C52(nameId).r1;

    if ((s32)actorType < 0x23)
        return actorType;
    if (actorType == 0x23 || actorType == 0x2F)
        return 0xC;
    if (actorType == 0x24)
        return 0xD;
    if ((s32)actorType <= 0x29)
        return 0xC;
    return 0xD;
}

/* battleObject_decideDeathEffectKind_80C4C52(r5 = battle object) -> r1 = death effect kind */
Next battleObject_decideDeathEffectKind_80C4C52(void) {
    R1 = decide_death_effect_kind(R5);
    RETURN_TO_CALLER();
}

/* ── t3_0x0_80C4E58 ── */
/* register form: calls battleObject_initAttackFromDefTable_80C4E7C outside this file, which has no typed C interface yet */
static void call_idle_handler(u32 state, u32 object_ptr) {
    R0 = state;
    R5 = object_ptr;
    GUEST_CALL(battleObject_initAttackFromDefTable_80C4E7C);
}

/* register form: calls battle_object_collisionPhase_80C4F02 outside this file, which has no typed C interface yet */
static void call_active_handler(u32 state, u32 object_ptr) {
    R0 = state;
    R5 = object_ptr;
    GUEST_CALL(battle_object_collisionPhase_80C4F02);
}

/* register form: calls object_genericDestroy outside this file, which has no typed C interface yet */
static void call_destroy_handler(u32 state, u32 object_ptr) {
    R0 = state;
    R5 = object_ptr;
    GUEST_CALL(object_genericDestroy);
}

/* register form: calls object_updateSprite outside this file, which has no typed C interface yet */
static void call_update_sprite_t3_0x0_80C4E58(u32 object_ptr) {
    R5 = object_ptr;
    GUEST_CALL(object_updateSprite);
}

/* Dispatch the battle object's per-state handler (jump table keyed by CurState byte),
 * then unconditionally refresh its sprite. */
static void battle_object_state_update(u32 object_ptr) {
    u32 state = LD8(object_ptr + oBattleObject_CurState);
    switch (state) {
    case 0:
        call_idle_handler(state, object_ptr);
        break;
    case 4:
        call_active_handler(state, object_ptr);
        break;
    case 8:
        call_destroy_handler(state, object_ptr);
        break;
    }
    call_update_sprite_t3_0x0_80C4E58(object_ptr);
}

/* t3_0x0_80C4E58(r5 = battle object pointer) */
Next t3_0x0_80C4E58(void) {
    battle_object_state_update(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initAttackFromDefTable_80C4E7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initAttackFromDefTable_80C4E7C;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initAttackFromDefTable_80C4E7C call_sprite_load_battleObject_initAttackFromDefTable_80C4E7C(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initAttackFromDefTable_80C4E7C){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initAttackFromDefTable_80C4E7C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initAttackFromDefTable_80C4E7C call_sprite_loadAnimationData_battleObject_initAttackFromDefTable_80C4E7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initAttackFromDefTable_80C4E7C){ R2, R4, R5 };
}

typedef struct { u32 r3; } call_sprite_noShadow_result;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result call_sprite_noShadow_battleObject_initAttackFromDefTable_80C4E7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_initAttackFromDefTable_80C4E7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

/* register form: generated wrapper: battle_objectStepUpOntoElevatedPanel_80C5090 has no typed C interface yet */
static inline void call_battle_objectStepUpOntoElevatedPanel_80C5090(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_objectStepUpOntoElevatedPanel_80C5090);
}

typedef struct { u32 r0, r4; } call_object_createCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C call_object_createCollisionData_battleObject_initAttackFromDefTable_80C4E7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C){ R0, R4 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battleObject_initAttackFromDefTable_80C4E7C;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battleObject_initAttackFromDefTable_80C4E7C call_object_freeMemory_battleObject_initAttackFromDefTable_80C4E7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battleObject_initAttackFromDefTable_80C4E7C){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r4, r6, r7; } call_object_setupCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C call_object_setupCollisionData_battleObject_initAttackFromDefTable_80C4E7C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C){ R1, R2, R4, R6, R7 };
}

typedef struct { u32 r3; } call_object_setCollisionHitEffect_result_battleObject_initAttackFromDefTable_80C4E7C;
/* register form: generated wrapper: object_setCollisionHitEffect has no typed C interface yet */
static inline call_object_setCollisionHitEffect_result_battleObject_initAttackFromDefTable_80C4E7C call_object_setCollisionHitEffect_battleObject_initAttackFromDefTable_80C4E7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionHitEffect);
    return (call_object_setCollisionHitEffect_result_battleObject_initAttackFromDefTable_80C4E7C){ R3 };
}

typedef struct { u32 r3; } call_object_setCollisionStatusEffect1_result;
/* register form: generated wrapper: object_setCollisionStatusEffect1 has no typed C interface yet */
static inline call_object_setCollisionStatusEffect1_result call_object_setCollisionStatusEffect1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionStatusEffect1);
    return (call_object_setCollisionStatusEffect1_result){ R3 };
}

typedef struct { u32 r1, r3; bool c, v; } call_battle_collisionSetPackedParam_result;
/* register form: generated wrapper: battle_collisionSetPackedParam has no typed C interface yet */
static inline call_battle_collisionSetPackedParam_result call_battle_collisionSetPackedParam(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_collisionSetPackedParam);
    return (call_battle_collisionSetPackedParam_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8; } call_object_presentCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C call_object_presentCollisionData_battleObject_initAttackFromDefTable_80C4E7C(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C){ R3, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r5, r8, r10; } call_battle_object_collisionPhase_80C4F02_result;
/* register form: generated wrapper: battle_object_collisionPhase_80C4F02 has no typed C interface yet */
static inline call_battle_object_collisionPhase_80C4F02_result call_battle_object_collisionPhase_80C4F02(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_object_collisionPhase_80C4F02);
    return (call_battle_object_collisionPhase_80C4F02_result){ R5, R8, R10 };
}

/* One 12-byte entry of the attack definition table (off_80C4C78), indexed by Param1. */
enum {
    ATTACK_DEF_SIZE             = 0xC,

    ATTACK_DEF_COLLISION_ARG1   = 0x0,   /* three arguments of object_setupCollisionData */
    ATTACK_DEF_COLLISION_ARG2   = 0x1,
    ATTACK_DEF_COLLISION_ARG3   = 0x2,
    ATTACK_DEF_ELEMENT          = 0x3,
    ATTACK_DEF_HIT_EFFECT       = 0x4,
    ATTACK_DEF_SPRITE_CATEGORY  = 0x5,   /* NO_SPRITE if the attack has no sprite */
    ATTACK_DEF_SPRITE_INDEX     = 0x6,
    ATTACK_DEF_ANIMATION        = 0x7,
    ATTACK_DEF_STATUS_EFFECT    = 0x9,   /* 0 = none */
    ATTACK_DEF_PACKED_PARAM     = 0xA,   /* 0 = none */
    ATTACK_DEF_PACKED_PARAM_ARG = 0xB,

    NO_SPRITE                   = 0xFF
};

typedef struct {
    u32 object;
    u32 r8;
} AttackInitResult;

/* First-frame setup of an attack object from its definition table entry: sprite,
 * element, position and collision data. Then runs the first collision phase.
 * The object is freed if no collision data could be allocated. */
static AttackInitResult init_attack_from_def_table(u32 object, u32 r8) {
    u32 def = A_off_80C4C78 + LD8(object + oBattleObject_Param1) * ATTACK_DEF_SIZE;
    ST32(object + oBattleObject_RelatedObject1Ptr, def);

    u32 sprite_category = LD8(def + ATTACK_DEF_SPRITE_CATEGORY);
    if (sprite_category != NO_SPRITE) {
        call_sprite_load_battleObject_initAttackFromDefTable_80C4E7C(0x80, sprite_category, LD8(def + ATTACK_DEF_SPRITE_INDEX), object);
        call_sprite_loadAnimationData_battleObject_initAttackFromDefTable_80C4E7C(object);
        call_sprite_noShadow_battleObject_initAttackFromDefTable_80C4E7C(object);
        ST8(object + oObjectHeader_Flags, LD8(object + oObjectHeader_Flags) | 2);
        ST8(object + oBattleObject_CurAnim, LD8(def + ATTACK_DEF_ANIMATION));
        /* differs from CurAnim, so the animation gets (re)started */
        ST8(object + oBattleObject_CurAnimCopy, 0xFF);
    }

    ST8(object + oBattleObject_Element, LD8(def + ATTACK_DEF_ELEMENT));
    call_object_setCoordinatesFromPanels_battleObject_initAttackFromDefTable_80C4E7C(object);
    call_battle_objectStepUpOntoElevatedPanel_80C5090(object);
    ST16(object + oBattleObject_Timer2, 1);

    u32 collision = call_object_createCollisionData_battleObject_initAttackFromDefTable_80C4E7C(object).r0;
    if (collision == 0) {
        AttackInitResult freed = { call_object_freeMemory_battleObject_initAttackFromDefTable_80C4E7C(object).r5, r8 };
        return freed;
    }

    call_object_setupCollisionData_battleObject_initAttackFromDefTable_80C4E7C(collision,
                                   LD8(def + ATTACK_DEF_COLLISION_ARG1),
                                   LD8(def + ATTACK_DEF_COLLISION_ARG2),
                                   LD8(def + ATTACK_DEF_COLLISION_ARG3),
                                   object);
    call_object_setCollisionHitEffect_battleObject_initAttackFromDefTable_80C4E7C(LD8(def + ATTACK_DEF_HIT_EFFECT), object);

    u32 status_effect = LD8(def + ATTACK_DEF_STATUS_EFFECT);
    if (status_effect != 0)
        call_object_setCollisionStatusEffect1(status_effect, object);

    u32 packed_param = LD8(def + ATTACK_DEF_PACKED_PARAM);
    u32 present_arg = LD8(def + ATTACK_DEF_PACKED_PARAM_ARG);
    if (packed_param != 0)
        present_arg = call_battle_collisionSetPackedParam(packed_param, present_arg, object).r1;

    call_object_presentCollisionData_result_battleObject_initAttackFromDefTable_80C4E7C presented =
        call_object_presentCollisionData_battleObject_initAttackFromDefTable_80C4E7C(present_arg, object, r8);

    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);

    call_battle_object_collisionPhase_80C4F02_result phase =
        call_battle_object_collisionPhase_80C4F02(presented.r4, object, def, presented.r8);

    AttackInitResult result = { phase.r5, phase.r8 };
    return result;
}

/* battleObject_initAttackFromDefTable_80C4E7C(r5 = battle object, r8) -> r5, r8 */
Next battleObject_initAttackFromDefTable_80C4E7C(void) {
    u32 caller_r7 = R7;   /* callee-saved: the collision phase call is given def in r7 */
    AttackInitResult result = init_attack_from_def_table(R5, R8);
    R5 = result.object;
    R8 = result.r8;
    R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── battle_object_collisionPhase_80C4F02 ── */
/* Collision phase handler for a battle object.
 * Processes the object's collision data, advances its panel-movement timer,
 * reacts to solid/breakable/crackable panel hits, and either re-presents
 * collision data or destroys the object. */

#define CUR_STATE_DESTROY_sub_80C4F02  8

/* register form: calls object_removeCollisionData outside this file, which has no typed C interface yet */
static void remove_collision_data_sub_80C4F02(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_removeCollisionData);
}

/* register form: calls object_spawnCollisionEffect outside this file, which has no typed C interface yet */
static void spawn_collision_effect_sub_80C4F02(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_spawnCollisionEffect);
}

/* register form: calls battle_isBattleOver outside this file, which has no typed C interface yet */
static bool is_battle_over(u32 obj) {
    R5 = obj;
    GUEST_CALL(battle_isBattleOver);
    return R0 != 0;
}

/* register form: calls object_getFrontDirection outside this file, which has no typed C interface yet */
static s32 get_front_direction(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_getFrontDirection);
    return (s32)R0;
}

/* register form: calls object_isValidPanel outside this file, which has no typed C interface yet */
static bool is_valid_panel(u32 x, u32 y) {
    R0 = x; R1 = y;
    GUEST_CALL(object_isValidPanel);
    return R0 != 0;
}

/* register form: calls object_executeQuakeStrikeAttack outside this file, which has no typed C interface yet */
static void sub_80c5014(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_executeQuakeStrikeAttack);
}

/* register form: calls object_setCoordinatesFromPanels outside this file, which has no typed C interface yet */
static void set_coords_from_panels(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

/* register form: calls battle_objectStepUpOntoElevatedPanel_80C5090 outside this file, which has no typed C interface yet */
static void step_up_elevated_panel(u32 obj) {
    R5 = obj;
    GUEST_CALL(battle_objectStepUpOntoElevatedPanel_80C5090);
}

/* register form: calls object_updateCollisionPanels outside this file, which has no typed C interface yet */
static void update_collision_panels(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_updateCollisionPanels);
}

/* register form: calls sub_80C5050 outside this file, which has no typed C interface yet */
static void sub_80c5050(u32 obj) {
    R5 = obj;
    GUEST_CALL(sub_80C5050);
}

/* register form: calls object_crackPanel outside this file, which has no typed C interface yet */
static void crack_panel(u32 x, u32 y) {
    R0 = x; R1 = y;
    GUEST_CALL(object_crackPanel);
}

/* register form: calls object_breakPanel_dup2 outside this file, which has no typed C interface yet */
static void break_panel(u32 x, u32 y) {
    R0 = x; R1 = y;
    GUEST_CALL(object_breakPanel_dup2);
}

/* register form: calls object_isPanelSolid outside this file, which has no typed C interface yet */
static bool is_panel_solid(u32 x, u32 y) {
    R0 = x; R1 = y;
    GUEST_CALL(object_isPanelSolid);
    return !ZERO_FLAG();
}

/* register form: calls object_setPanelType outside this file, which has no typed C interface yet */
static void set_panel_type(u32 x, u32 y, u32 type) {
    R0 = x; R1 = y; R2 = type;
    GUEST_CALL(object_setPanelType);
}

/* register form: calls object_clearCollisionRegion outside this file, which has no typed C interface yet */
static void clear_collision_region_sub_80C4F02(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_clearCollisionRegion);
}

/* register form: calls object_presentCollisionData outside this file, which has no typed C interface yet */
static u32 present_collision_data_sub_80C4F02(u32 obj) {
    R5 = obj;
    GUEST_CALL(object_presentCollisionData);
    return R0;
}

/* Mark the object as destroyed: clear its collision region and set the destroy state. */
static void destroy_object(u32 obj) {
    clear_collision_region_sub_80C4F02(obj);
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY_sub_80C4F02);
}

/* Handle the case where the object has NOT been hit (no collision flags).
 * Advances the panel-movement timer and shifts the object one panel per tick. */
static u32 handle_no_collision(u32 obj) {
    /* Initialize the phase timer on first entry */
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, LD16(obj + oBattleObject_Timer2));
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    /* Decrement timer; if still counting, re-present collision data and return */
    s32 timer = (s32)(LD16(obj + oBattleObject_Timer) - 1);
    ST16(obj + oBattleObject_Timer, (u32)timer);
    if (timer >= 0)
        return present_collision_data_sub_80C4F02(obj);

    /* Timer expired: move the object forward one panel */
    s32 dir = get_front_direction(obj);
    u32 new_x = (u32)dir + LD8(obj + oBattleObject_PanelX);
    ST8(obj + oBattleObject_PanelX, new_x);

    s8 y_shift = (s8)LD8(obj + oBattleObject_Param2);
    u32 new_y = LD8(obj + oBattleObject_PanelY) + y_shift;
    ST8(obj + oBattleObject_PanelY, new_y);
    ST8(obj + oBattleObject_Param2, 0);

    if (is_valid_panel(new_x, new_y)) {
        /* Successfully stepped onto a valid panel */
        set_coords_from_panels(obj);
        step_up_elevated_panel(obj);
        update_collision_panels(obj);
        ST8(obj + oBattleObject_PhaseInitialized, 0);
        return present_collision_data_sub_80C4F02(obj);
    }

    /* Invalid panel: special handling for Param1 == 0xC */
    if (LD8(obj + oBattleObject_Param1) == 0xC)
        sub_80c5014(obj);

    destroy_object(obj);
    return present_collision_data_sub_80C4F02(obj);
}

/* Handle the case where the object HAS been hit (collision flags set).
 * Reacts based on Param1 (the panel/object type that was contacted). */
static u32 handle_collision(u32 obj) {
    u32 param1 = LD8(obj + oBattleObject_Param1);

    if (param1 == 0xC)
        sub_80c5050(obj);

    u32 x = LD8(obj + oBattleObject_PanelX);
    u32 y = LD8(obj + oBattleObject_PanelY);

    if (param1 == 7 || param1 == 0x15) {
        /* Crackable panel types */
        crack_panel(x, y);
    } else if (param1 == 0x16) {
        /* Breakable panel */
        break_panel(x, y);
    } else if (param1 == 0x22) {
        /* Solid panel: set to type 0xC (NPC) or keep related object's state (Player) */
        if (is_panel_solid(x, y)) {
            u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
            u32 type = LD8(related + oBattleObject_CurState);
            if (LD8(obj + oBattleObject_Alliance) != 0)
                type = 0xC;
            set_panel_type(x, y, type);
        }
    } else if (param1 == 0x24) {
        /* Solid panel: set to type 0xB (NPC) or keep related object's state (Player) */
        if (is_panel_solid(x, y)) {
            u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
            u32 type = LD8(related + oBattleObject_CurState);
            if (LD8(obj + oBattleObject_Alliance) != 0)
                type = 0xB;
            set_panel_type(x, y, type);
        }
    } else {
        /* Default solid panel: use related object's state unless it is 0xFF */
        if (is_panel_solid(x, y)) {
            u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
            u32 type = LD8(related + oBattleObject_CurState);
            if (type != 0xFF)
                set_panel_type(x, y, type);
        }
    }

    destroy_object(obj);
    return present_collision_data_sub_80C4F02(obj);
}

/* Main collision-phase routine for a battle object (object pointer in obj). */
static u32 process_collision_phase(u32 obj) {
    remove_collision_data_sub_80C4F02(obj);
    spawn_collision_effect_sub_80C4F02(obj);

    if (is_battle_over(obj)) {
        destroy_object(obj);
        return present_collision_data_sub_80C4F02(obj);
    }

    u32 coll_data = LD32(obj + oBattleObject_CollisionDataPtr);
    if (LD32(coll_data + oCollisionData_FlagsFromCollision) != 0)
        return handle_collision(obj);

    return handle_no_collision(obj);
}

/* battle_object_collisionPhase_80C4F02(r5 = obj) -> r0, r1, r2, r3, nz, c, v */
Next battle_object_collisionPhase_80C4F02(void) {
    R0 = process_collision_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_SpawnAndInitObjectType3_80C4FFE ── */
/* battle_SpawnAndInitObjectType3_80C4FFE(r0-r2 = init arguments, r1-r3 also passed to the spawner):
 * Spawns a type-3 battle object via object_spawnType3 (called with r0 = 0;
 * the other arguments pass straight through). The new object comes back in
 * r5; if it is non-NULL, BasicBattleObjectInitialize is run on it with this
 * thunk's original r0-r2 shifted down into its r1-r3. The stack shuffling in
 * the original (push {r0-r2,r5,r6} / pop {r1-r3,r5,r6}) just preserves the
 * incoming arguments across the calls and slides r0-r2 into r1-r3.
 * Flags on the "nothing spawned" path: the "mov r0, r5" is really
 * "adds r0, r5, #0", so N/Z come from the object pointer and C/V are 0
 * (adding zero never carries or overflows). */
Next battle_SpawnAndInitObjectType3_80C4FFE(void) {
    u32 arg0 = R0, arg1 = R1, arg2 = R2;
    u32 savedR5 = R5, savedR6 = R6;

    /* Spawn with type = 0; r1-r3 are still the caller's values here. */
    R0 = 0;
    GUEST_CALL(object_spawnType3);

    u32 object = R5;

    /* adds r0, object, #0: N/Z from the pointer, C = V = 0. */
    SET_FLAGS_ADD(object, 0);

    /* Restore the incoming arguments for the initializer:
     * init(object, arg0, arg1, arg2). */
    R0 = object;
    R1 = arg0;
    R2 = arg1;
    R3 = arg2;
    R5 = savedR5;
    R6 = savedR6;

    if (object != 0)
        GUEST_CALL(BasicBattleObjectInitialize);

    RETURN_TO_CALLER();
}

/* ── battle_objectStepUpOntoElevatedPanel_80C5090 ── */
/* battle_objectStepUpOntoElevatedPanel_80C5090(r5 = battle object):
 * Once this object's Param1 (offset 4) reaches 0x1D, shift it one tile
 * upward — both its Y and Z fixed-point coordinates move by 0x10000.
 * Used when an object steps up onto an elevated panel. */
Next battle_objectStepUpOntoElevatedPanel_80C5090(void) {
    if (LD8(R5 + 4) == 0x1D) {
        ST32(R5 + oBattleObject_Y, LD32(R5 + oBattleObject_Y) + 0x10000);
        ST32(R5 + oBattleObject_Z, LD32(R5 + oBattleObject_Z) + 0x10000);
    }
    RETURN_TO_CALLER();
}

/* ── battle_t3id3_main_80c52b0 ── */
/* Register form: calls a state handler through a code address taken from the
 * state table. The guest callee reads r0 = current state, r1 = handler address,
 * r5 = object, so those registers are set here before the call. */
static void call_state_handler_battle_t3id3_main_80c52b0(u32 cur_state, u32 handler, u32 object) {
    R0 = cur_state;
    R1 = handler;
    R5 = object;
    GUEST_CALL_ADDR(handler);
}

/* Runs the handler for the object's current state. The table is indexed by the
 * raw state byte, so each state's entry is at table + state. */
static void run_current_state_handler(u32 object) {
    u32 cur_state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80C52C4 + cur_state);
    call_state_handler_battle_t3id3_main_80c52b0(cur_state, handler, object);
}

/* battle_t3id3_main_80c52b0: dispatches the current state's handler for object r5. */
Next battle_t3id3_main_80c52b0(void) {
    run_current_state_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepInitializeChainedCollision_80C52D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_isCurrentPanelValid_result_battleObject_stepInitializeChainedCollision_80C52D0;
/* register form: generated wrapper: object_isCurrentPanelValid has no typed C interface yet */
static inline call_object_isCurrentPanelValid_result_battleObject_stepInitializeChainedCollision_80C52D0 call_object_isCurrentPanelValid_battleObject_stepInitializeChainedCollision_80C52D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_isCurrentPanelValid);
    return (call_object_isCurrentPanelValid_result_battleObject_stepInitializeChainedCollision_80C52D0){ R0 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_stepInitializeChainedCollision_80C52D0;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_stepInitializeChainedCollision_80C52D0 call_object_getCoordinatesForPanels_battleObject_stepInitializeChainedCollision_80C52D0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_stepInitializeChainedCollision_80C52D0){ R0, R1 };
}

typedef struct { u32 r0, r4; } call_object_createCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0 call_object_createCollisionData_battleObject_stepInitializeChainedCollision_80C52D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0){ R0, R4 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battleObject_stepInitializeChainedCollision_80C52D0;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battleObject_stepInitializeChainedCollision_80C52D0 call_object_freeMemory_battleObject_stepInitializeChainedCollision_80C52D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battleObject_stepInitializeChainedCollision_80C52D0){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r6, r7; } call_object_setupCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0 call_object_setupCollisionData_battleObject_stepInitializeChainedCollision_80C52D0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0){ R2, R4, R6, R7 };
}

typedef struct { u32 r3; } call_object_setCollisionHitEffect_result_battleObject_stepInitializeChainedCollision_80C52D0;
/* register form: generated wrapper: object_setCollisionHitEffect has no typed C interface yet */
static inline call_object_setCollisionHitEffect_result_battleObject_stepInitializeChainedCollision_80C52D0 call_object_setCollisionHitEffect_battleObject_stepInitializeChainedCollision_80C52D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionHitEffect);
    return (call_object_setCollisionHitEffect_result_battleObject_stepInitializeChainedCollision_80C52D0){ R3 };
}

typedef struct { u32 r3; } call_object_setCollisionStatusEffect1_result_battleObject_stepInitializeChainedCollision_80C52D0;
/* register form: generated wrapper: object_setCollisionStatusEffect1 has no typed C interface yet */
static inline call_object_setCollisionStatusEffect1_result_battleObject_stepInitializeChainedCollision_80C52D0 call_object_setCollisionStatusEffect1_battleObject_stepInitializeChainedCollision_80C52D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionStatusEffect1);
    return (call_object_setCollisionStatusEffect1_result_battleObject_stepInitializeChainedCollision_80C52D0){ R3 };
}

typedef struct { u32 r1, r3; bool c, v; } call_battle_collisionSetPackedParam_result_battleObject_stepInitializeChainedCollision_80C52D0;
/* register form: generated wrapper: battle_collisionSetPackedParam has no typed C interface yet */
static inline call_battle_collisionSetPackedParam_result_battleObject_stepInitializeChainedCollision_80C52D0 call_battle_collisionSetPackedParam_battleObject_stepInitializeChainedCollision_80C52D0(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_collisionSetPackedParam);
    return (call_battle_collisionSetPackedParam_result_battleObject_stepInitializeChainedCollision_80C52D0){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8; } call_object_presentCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0 call_object_presentCollisionData_battleObject_stepInitializeChainedCollision_80C52D0(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0){ R3, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r5, r8; } call_battle_object_stepLifetimeDestroyOnHit_80C532E_result;
/* register form: generated wrapper: battle_object_stepLifetimeDestroyOnHit_80C532E has no typed C interface yet */
static inline call_battle_object_stepLifetimeDestroyOnHit_80C532E_result call_battle_object_stepLifetimeDestroyOnHit_80C532E(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_object_stepLifetimeDestroyOnHit_80C532E);
    return (call_battle_object_stepLifetimeDestroyOnHit_80C532E_result){ R5, R8 };
}

/* First step of a chained collision object: snap it to its panel, build and present
 * its collision data, then run the first update step. The object is freed instead if
 * its panel is invalid or no collision data could be created.
 * The final r5/r8 are whatever the last callee leaves in those registers. */
static void init_chained_collision(u32 obj, u32 r8) {
    if (call_object_isCurrentPanelValid_battleObject_stepInitializeChainedCollision_80C52D0(obj).r0 == 0) {
        call_object_freeMemory_battleObject_stepInitializeChainedCollision_80C52D0(obj);
        return;
    }

    /* place the object at the world position of its panel */
    u32 panel_x = LD8(obj + oBattleObject_PanelX);
    u32 panel_y = LD8(obj + oBattleObject_PanelY);
    call_object_getCoordinatesForPanels_result_battleObject_stepInitializeChainedCollision_80C52D0 pos =
        call_object_getCoordinatesForPanels_battleObject_stepInitializeChainedCollision_80C52D0(panel_x, panel_y);
    ST32(obj + oBattleObject_X, pos.r0);
    ST32(obj + oBattleObject_Y, pos.r1);

    u32 collision = call_object_createCollisionData_battleObject_stepInitializeChainedCollision_80C52D0(obj).r0;
    if (collision == 0) {
        call_object_freeMemory_battleObject_stepInitializeChainedCollision_80C52D0(obj);
        return;
    }

    /* configure the collision from the object's spawn parameters */
    u32 param4 = LD8(obj + oBattleObject_Param4);
    u32 param3 = LD8(obj + oBattleObject_Param3);
    u32 extra0 = LD32(obj + oBattleObject_ExtraVars);
    call_object_setupCollisionData_battleObject_stepInitializeChainedCollision_80C52D0(collision, param4, param3, extra0, obj);

    u32 region = LD8(obj + oBattleObject_Param1);
    ST8(collision + oCollisionData_Region, region);
    call_object_setCollisionHitEffect_battleObject_stepInitializeChainedCollision_80C52D0(LD8(obj + oBattleObject_Param2), obj);

    u32 status_effect = LD32(obj + oBattleObject_ExtraVars + 4);
    if (status_effect != 0)
        call_object_setCollisionStatusEffect1_battleObject_stepInitializeChainedCollision_80C52D0(status_effect, obj);

    /* r1 still holds the region when presenting, unless the packed param call replaces it */
    u32 present_r1 = region;
    u32 packed_param = LD32(obj + oBattleObject_ExtraVars + 8);
    if (packed_param != 0) {
        u32 packed_arg = LD32(obj + oBattleObject_ExtraVars + 0xC);
        present_r1 = call_battle_collisionSetPackedParam_battleObject_stepInitializeChainedCollision_80C52D0(packed_param, packed_arg, obj).r1;
    }

    call_object_presentCollisionData_result_battleObject_stepInitializeChainedCollision_80C52D0 presented =
        call_object_presentCollisionData_battleObject_stepInitializeChainedCollision_80C52D0(present_r1, obj, r8);

    /* switch to the update state and run its first step right away */
    ST32(presented.r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    call_battle_object_stepLifetimeDestroyOnHit_80C532E(presented.r4, presented.r5,
                                                        presented.r7, presented.r8);
}

/* battleObject_stepInitializeChainedCollision_80C52D0(r5 = battle object, r8) -> r5, r8 */
Next battleObject_stepInitializeChainedCollision_80C52D0(void) {
    init_chained_collision(R5, R8);
    RETURN_TO_CALLER();
}

/* ── battle_object_stepLifetimeDestroyOnHit_80C532E ── */
/* battle_object_stepLifetimeDestroyOnHit_80C532E(r5 = battle object):
 * Tear-down/step handler for a battle object that owns collision data.
 * Removes the object's collision data, spawns its "hit" effect, copies the
 * collision result flags into the object's extra var (if it keeps one), then
 * either lets the object live another tick (no collision flags and its
 * lifetime timer is still positive) or destroys it: clears its collision
 * region, frees the collision data block and frees the object itself.
 *
 * Exit state: r5/r4/r6/r8/r10 preserved, r7 = the object's collision data
 * pointer; r0-r3 and the flags are whatever the last helper call left. */
Next battle_object_stepLifetimeDestroyOnHit_80C532E(void) {
    u32 obj = R5;

    GUEST_CALL(object_removeCollisionData);
    GUEST_CALL(object_spawnCollisionEffect);

    u32 colData = LD32(obj + oBattleObject_CollisionDataPtr);
    u32 hitFlags = LD32(colData + oCollisionData_FlagsFromCollision);
    u32 flagsOut = LD32(obj + oBattleObject_ExtraVars + 0x10);
    R7 = colData;

    /* If the object records collision results, store just the flag bits it
     * cares about (bits 26-27 of the collision flags). */
    if (flagsOut != 0) {
        u32 masked = hitFlags & 0xC000000;
        ST32(flagsOut, masked);
        R2 = masked;
    }

    if (hitFlags != 0) {
        /* Collided with something: destroy the object this frame. */
        R0 = hitFlags;
        R1 = flagsOut;
    } else {
        /* Count the lifetime timer down; destroy it once it expires. */
        u32 timer = LD16(obj + oBattleObject_Timer) - 1;
        ST16(obj + oBattleObject_Timer, (u16)timer);
        R0 = timer;
        R1 = flagsOut;
        if ((s32)timer > 0) {
            /* Still alive: refresh the (now empty) collision data and return. */
            GUEST_CALL(object_presentCollisionData);
            RETURN_TO_CALLER();
        }
    }

    GUEST_CALL(object_clearCollisionRegion);
    R0 = LD32(obj + oBattleObject_CollisionDataPtr);
    GUEST_CALL(object_freeCollisionData);
    GUEST_CALL(object_freeMemory);
    RETURN_TO_CALLER();
}

/* ── object_spawnCollisionRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType3_result_object_spawnCollisionRegion;
/* register form: generated wrapper: object_spawnType3 has no typed C interface yet */
static inline call_object_spawnType3_result_object_spawnCollisionRegion call_object_spawnType3_object_spawnCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType3);
    return (call_object_spawnType3_result_object_spawnCollisionRegion){ R4, R5, R6, R7 };
}

/* object_spawnCollisionRegion: 080C536A-080C53A6 THUMB, bn6f asm31.s:30357
 *
 * Spawns a type-3 object. If that succeeds, copies the template object's
 * alliance/direction flip, sets the spawned object's panel position and
 * element, and stores the bytes of the color argument in its extra vars.
 *
 * Results written by the adapter:
 *   r0 = spawned object, or 0 if the spawn failed
 *   r1, r2 = panel_x, panel_y on failure; 0, 0xFF on success
 *   r3 = element
 *   r5 = template object (restored from the stack)
 *   r4, r6, r7 are left by the object_spawnType3 wrapper.
 *
 * Flags: N=0 and Z=1 on both paths. C is bit 23 of the color on success.
 * The original keeps the carry object_spawnType3 left on failure, but the
 * wrapper returns no flags and no SET_FLAGS form sets C alone, so C is 0 there.
 * SET_FLAGS_ADD also clears V on both paths, where the original leaves it as
 * object_spawnType3 left it. */

typedef struct {
    u32 r0, r1, r2, r3, r5;
    u32 flag_a, flag_b;   /* SET_FLAGS_ADD operands: sum 0, carry = C */
} CollisionRegionResult;

static CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y,
                                                         u32 element, u32 spawn_r3,
                                                         u32 spawn_r4, u32 template_obj) {
    call_object_spawnType3_result_object_spawnCollisionRegion spawn =
        call_object_spawnType3_object_spawnCollisionRegion(3, panel_y, element, spawn_r3, spawn_r4);
    u32 obj = spawn.r5;
    u32 carry = 0;
    CollisionRegionResult res;

    /* Values that hold on failure; the success path overwrites r1 and r2. */
    res.r0 = obj;
    res.r1 = panel_x;
    res.r2 = panel_y;
    res.r3 = element;
    res.r5 = template_obj;

    if (obj != 0) {
        /* Panel position, element and damage-disabler from the spawn arguments. */
        ST8(obj + oBattleObject_PanelX, panel_x);
        ST8(obj + oBattleObject_PanelY, panel_y);
        ST8(obj + oBattleObject_Element, element);
        ST32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler, spawn.r6);

        /* Copy the alliance/direction flip from the template object. */
        ST16(obj + oBattleObject_AllianceAndDirectionFlip,
             LD16(template_obj + oBattleObject_AllianceAndDirectionFlip));

        /* Split the color into four bytes in the extra vars (each slot 4 bytes apart). */
        {
            u32 color = spawn.r7;
            ST32(obj + oBattleObject_ExtraVars, color & 0xFF);
            ST32(obj + oBattleObject_ExtraVars + 4, (color >> 8) & 0xFF);
            ST32(obj + oBattleObject_ExtraVars + 8, (color >> 16) & 0xFF);
            ST32(obj + oBattleObject_ExtraVars + 0xC, (color >> 24) & 0xFF);
            ST32(obj + oBattleObject_ExtraVars + 0x10, 0);

            /* The last LSR by 24 leaves bit 23 in the carry flag. */
            carry = (color >> 23) & 1;
        }

        res.r1 = 0;
        res.r2 = 0xFF;
    }

    /* Result 0 with carry = 'carry': 0xFFFFFFFF + 1 carries, 0 + 0 does not. */
    res.flag_a = 0u - carry;
    res.flag_b = carry;
    return res;
}

/* object_spawnCollisionRegion(r0 = panel_x, r1 = panel_y, r2 = element,
 *                             r3, r4, r5 = template object) -> r0, r1, r2, r3, r5 */
Next object_spawnCollisionRegion(void) {
    CollisionRegionResult res =
        spawn_collision_region_impl(R0, R1, R2, R3, R4, R5);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── object_spawnDimmingCollisionRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_object_spawnCollisionRegion_result;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result call_object_spawnCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* object_spawnDimmingCollisionRegion: spawn a collision region and, if one was
 * created, flag it to keep updating during time-stop. */

typedef struct {
    u32 r0;   /* region pointer, or 0 if the spawn failed */
    u32 r1;   /* new flags byte if flagged, else the callee's r1 */
    u32 r2;   /* OBJECT_FLAG_UPDATE_DURING_TIMESTOP if flagged, else the callee's r2 */
    u32 cmp;  /* value the original's last flag-setting compare or orr saw:
                 0 when no region, otherwise the new flags byte */
} DimmingRegionResult;

static DimmingRegionResult spawn_dimming_region(u32 r0, u32 r1, u32 r2, u32 r3,
                                                u32 r4, u32 r5, u32 r6, u32 r7) {
    call_object_spawnCollisionRegion_result spawned =
        call_object_spawnCollisionRegion(r0, r1, r2, r3, r4, r5, r6, r7);

    DimmingRegionResult result;
    result.r0 = spawned.r0;
    result.r1 = spawned.r1;
    result.r2 = spawned.r2;
    result.cmp = 0;

    /* No region: everything stays as the callee returned it. */
    if (spawned.r0 == 0)
        return result;

    /* Region created: set the time-stop flag in its header, keeping the other flags. */
    u32 flags = LD8(spawned.r0 + oObjectHeader_Flags) | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    ST8(spawned.r0 + oObjectHeader_Flags, flags);

    result.r1 = flags;
    result.r2 = OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    result.cmp = flags;
    return result;
}

/* object_spawnDimmingCollisionRegion(r0..r7) -> r0 r1 r2, flags set from the last compare */
Next object_spawnDimmingCollisionRegion(void) {
    DimmingRegionResult result = spawn_dimming_region(R0, R1, R2, R3, R4, R5, R6, R7);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_CMP(result.cmp, 0);
    RETURN_TO_CALLER();
}

/* ── t3_0x4_80C53C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result call_object_updateSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: replicate `mov lr, pc; bx r1` through the
 * jump-table entry at `addr`. The handler may advance the object pointer. */
static u32 dispatch_state_handler(u32 addr, u32 state, u32 obj) {
    /* register form: jump-table GUEST_CALL_ADDR dispatch */
    R0 = state;
    R5 = obj;
    GUEST_CALL_ADDR(addr);
    return R5;
}

/* One frame of battle-object logic: run the per-state handler from
 * the small jump table, then refresh the object's sprite. */
static u32 battle_object_update(u32 obj) {
    u32 state   = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80C53D8 + state);
    obj = dispatch_state_handler(handler, state, obj);
    call_object_updateSprite_result res = call_object_updateSprite(obj);
    return res.r5;
}

/* t3_0x4_80C53C0 (r5 = battle object) -> r5 (+ r8–r12 via callees) */
Next t3_0x4_80C53C0(void) {
    R5 = battle_object_update(R5);
    RETURN_TO_CALLER();
}

/* ── object_destroyWithPanelCrack_80C53E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_object_crackPanel_result;
/* register form: generated wrapper: object_crackPanel has no typed C interface yet */
static inline call_object_crackPanel_result call_object_crackPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_crackPanel);
    return (call_object_crackPanel_result){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_object_genericDestroy_result;
/* register form: generated wrapper: object_genericDestroy has no typed C interface yet */
static inline call_object_genericDestroy_result call_object_genericDestroy(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_genericDestroy);
    return (call_object_genericDestroy_result){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_crackPanel can leave a new value in r5, so genericDestroy gets
 * whatever r5 it returns when the crack branch ran. */
static u32 crack_panel_then_destroy(u32 battle_object) {
    if (LD8(battle_object + oBattleObject_Param3) != 0) {
        u32 panel_x = LD8(battle_object + oBattleObject_PanelX);
        u32 panel_y = LD8(battle_object + oBattleObject_PanelY);
        battle_object = call_object_crackPanel(panel_x, panel_y).r5;
    }
    return call_object_genericDestroy(battle_object).r5;
}

/* object_destroyWithPanelCrack_80C53E4(r5 = battle object) -> r5 */
Next object_destroyWithPanelCrack_80C53E4(void) {
    R5 = crack_panel_then_destroy(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initSnakeArm_80C53FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_isCurrentPanelValid_result;
/* register form: generated wrapper: object_isCurrentPanelValid has no typed C interface yet */
static inline call_object_isCurrentPanelValid_result call_object_isCurrentPanelValid(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_isCurrentPanelValid);
    return (call_object_isCurrentPanelValid_result){ R0 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initSnakeArm_80C53FA call_sprite_load_battleObject_initSnakeArm_80C53FA(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initSnakeArm_80C53FA){ R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initSnakeArm_80C53FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initSnakeArm_80C53FA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initSnakeArm_80C53FA call_sprite_loadAnimationData_battleObject_initSnakeArm_80C53FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initSnakeArm_80C53FA){ R1, R2, R4, R5 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battleObject_initSnakeArm_80C53FA call_sprite_setPalette_battleObject_initSnakeArm_80C53FA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battleObject_initSnakeArm_80C53FA){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_initSnakeArm_80C53FA call_object_getFlip_battleObject_initSnakeArm_80C53FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_initSnakeArm_80C53FA){ R0 };
}

typedef struct { u32 r3; } call_sprite_setFlip_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_initSnakeArm_80C53FA call_sprite_setFlip_battleObject_initSnakeArm_80C53FA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_initSnakeArm_80C53FA){ R3 };
}

typedef struct { u32 r2; } call_object_setCoordinatesFromPanels_result;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result call_object_setCoordinatesFromPanels_battleObject_initSnakeArm_80C53FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result){ R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_initSnakeArm_80C53FA call_object_getFrontDirection_battleObject_initSnakeArm_80C53FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_initSnakeArm_80C53FA){ R0 };
}

typedef struct { u32 r0, r1, r4, r5, r6; } call_getBattleArmPositionMaybe_8018810_result;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result call_getBattleArmPositionMaybe_8018810(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result){ R0, R1, R4, R5, R6 };
}

typedef struct { u32 r0, r4; } call_object_createCollisionData_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result_battleObject_initSnakeArm_80C53FA call_object_createCollisionData_battleObject_initSnakeArm_80C53FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result_battleObject_initSnakeArm_80C53FA){ R0, R4 };
}

typedef struct { u32 r2, r4, r6, r7; } call_object_setupCollisionData_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result_battleObject_initSnakeArm_80C53FA call_object_setupCollisionData_battleObject_initSnakeArm_80C53FA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result_battleObject_initSnakeArm_80C53FA){ R2, R4, R6, R7 };
}

typedef struct { u32 r3; } call_object_setCollisionHitEffect_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: object_setCollisionHitEffect has no typed C interface yet */
static inline call_object_setCollisionHitEffect_result_battleObject_initSnakeArm_80C53FA call_object_setCollisionHitEffect_battleObject_initSnakeArm_80C53FA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionHitEffect);
    return (call_object_setCollisionHitEffect_result_battleObject_initSnakeArm_80C53FA){ R3 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r8; bool c, v; } call_object_presentCollisionData_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_battleObject_initSnakeArm_80C53FA call_object_presentCollisionData_battleObject_initSnakeArm_80C53FA(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_battleObject_initSnakeArm_80C53FA){ R1, R2, R3, R5, R6, R8, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battleObject_initSnakeArm_80C53FA;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battleObject_initSnakeArm_80C53FA call_object_freeMemory_battleObject_initSnakeArm_80C53FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battleObject_initSnakeArm_80C53FA){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_initSnakeArm_80C53FA: 080C53FA-080C54E0
 * Sets up a snake arm battle object. If the object has no valid panel,
 * or its collision data cannot be created, the object is freed instead.
 * entry_r8 is passed through unchanged to object_presentCollisionData. */
static void init_snake_arm_battleObject_initSnakeArm_80C53FA(u32 obj, u32 entry_r8) {
    if (call_object_isCurrentPanelValid(obj).r0 == 0) {
        call_object_freeMemory_battleObject_initSnakeArm_80C53FA(obj);
        return;
    }

    /* Flag bit 0x80 in Param2 means "reset the extra var to 0x80" and is then cleared. */
    u8 param2 = LD8(obj + oBattleObject_Param2);
    if (param2 & 0x80) {
        ST8(obj + oBattleObject_Param2, (u8)(param2 & ~0x80));
        ST32(obj + oBattleObject_ExtraVars + 4, 0x80);
    }

    /* Load sprite graphics and set up the animation. */
    call_sprite_load_battleObject_initSnakeArm_80C53FA(0x80, 0xC, 0xE, obj);
    call_sprite_noShadow_battleObject_initSnakeArm_80C53FA(obj);

    ST8(obj + oObjectHeader_Flags, (u8)(LD8(obj + oObjectHeader_Flags) | 2));

    /* Pick the animation from the table by Param4. */
    u8 anim = LD8(A_byte_80C54DC + LD8(obj + oBattleObject_Param4));
    ST8(obj + oBattleObject_CurAnim, anim);
    ST8(obj + oBattleObject_CurAnimCopy, anim);
    call_sprite_setAnimation_battleObject_initSnakeArm_80C53FA(anim, obj);
    call_sprite_loadAnimationData_battleObject_initSnakeArm_80C53FA(obj);
    call_sprite_setPalette_battleObject_initSnakeArm_80C53FA(0, obj);

    u32 flip = call_object_getFlip_battleObject_initSnakeArm_80C53FA(obj).r0;
    call_sprite_setFlip_battleObject_initSnakeArm_80C53FA(flip, obj);
    call_object_setCoordinatesFromPanels_battleObject_initSnakeArm_80C53FA(obj);

    /* Position the arm: Param4 == 1 moves X by a table offset; otherwise
     * X16 moves back and the arm position comes from the related object. */
    u32 direction = call_object_getFrontDirection_battleObject_initSnakeArm_80C53FA(obj).r0;
    u8 param4 = LD8(obj + oBattleObject_Param4);
    if (param4 == 1) {
        u32 scale = LD32(A_byte_80C54D0 + ((u32)param4 << 2));
        ST32(obj + oBattleObject_X, LD32(obj + oBattleObject_X) + direction * scale);
    } else {
        ST16(obj + oBattleObject_X16,
             (u16)(LD16(obj + oBattleObject_X16) - 0x28 * direction));

        u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
        u16 name_id = LD16(related + oBattleObject_NameID);
        u8 alliance = LD8(obj + oBattleObject_Alliance);
        u8 dir_flip = LD8(obj + oBattleObject_DirectionFlip);
        call_getBattleArmPositionMaybe_8018810_result arm =
            call_getBattleArmPositionMaybe_8018810(name_id, 0x12, alliance, dir_flip);

        ST32(obj + oBattleObject_X, LD32(obj + oBattleObject_X) + (arm.r0 << 16));
        ST32(obj + oBattleObject_Z, LD32(obj + oBattleObject_Z) + (arm.r1 << 16));
    }

    /* Apply the Param2 offset to Y and Z. */
    u32 param2_offset = (u32)LD8(obj + oBattleObject_Param2) << 16;
    ST32(obj + oBattleObject_Y, LD32(obj + oBattleObject_Y) + param2_offset);
    ST32(obj + oBattleObject_Z, LD32(obj + oBattleObject_Z) + param2_offset);

    /* Create the collision box. Without one, free the object. */
    u32 collision = call_object_createCollisionData_battleObject_initSnakeArm_80C53FA(obj).r0;
    if (collision == 0) {
        call_object_freeMemory_battleObject_initSnakeArm_80C53FA(obj);
        return;
    }
    call_object_setupCollisionData_battleObject_initSnakeArm_80C53FA(collision, 0xA, 5, 3, obj);
    ST8(collision + 1, 1);
    call_object_setCollisionHitEffect_battleObject_initSnakeArm_80C53FA(1, obj);
    call_object_presentCollisionData_battleObject_initSnakeArm_80C53FA(1, obj, entry_r8);  /* r1 still holds 1 */

    ST16(obj + oBattleObject_Timer, 4);
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
}

/* Entry point: r5 = battle object, r8 passed through. Outputs r5 and r8 are unchanged. */
Next battleObject_initSnakeArm_80C53FA(void) {
    init_snake_arm_battleObject_initSnakeArm_80C53FA(R5, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_snakeArmUpdate_80C54E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result_battleObject_snakeArmUpdate_80C54E0;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_battleObject_snakeArmUpdate_80C54E0 call_object_removeCollisionData_battleObject_snakeArmUpdate_80C54E0(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_battleObject_snakeArmUpdate_80C54E0){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_spawnCollisionEffect_result_battleObject_snakeArmUpdate_80C54E0;
/* register form: generated wrapper: object_spawnCollisionEffect has no typed C interface yet */
static inline call_object_spawnCollisionEffect_result_battleObject_snakeArmUpdate_80C54E0 call_object_spawnCollisionEffect_battleObject_snakeArmUpdate_80C54E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_spawnCollisionEffect);
    return (call_object_spawnCollisionEffect_result_battleObject_snakeArmUpdate_80C54E0){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_battleObject_snakeArmUpdate_80C54E0;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battleObject_snakeArmUpdate_80C54E0 call_battle_isBattleOver_battleObject_snakeArmUpdate_80C54E0(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battleObject_snakeArmUpdate_80C54E0){ R0, R3 };
}

typedef struct { u32 r1; bool z, n; } call_object_clearCollisionRegion_result_battleObject_snakeArmUpdate_80C54E0;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_battleObject_snakeArmUpdate_80C54E0 call_object_clearCollisionRegion_battleObject_snakeArmUpdate_80C54E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_battleObject_snakeArmUpdate_80C54E0){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8; } call_object_presentCollisionData_result_battleObject_snakeArmUpdate_80C54E0;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_battleObject_snakeArmUpdate_80C54E0 call_object_presentCollisionData_battleObject_snakeArmUpdate_80C54E0(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_battleObject_snakeArmUpdate_80C54E0){ R2, R3, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_highlightPanel_result_battleObject_snakeArmUpdate_80C54E0;
/* register form: generated wrapper: object_highlightPanel has no typed C interface yet */
static inline call_object_highlightPanel_result_battleObject_snakeArmUpdate_80C54E0 call_object_highlightPanel_battleObject_snakeArmUpdate_80C54E0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanel);
    return (call_object_highlightPanel_result_battleObject_snakeArmUpdate_80C54E0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the action handler at `handler` through its code address, with r0 = action.
 * Returns r1, the handler's second result, which object_presentCollisionData takes as its first argument.
 * register form: a call through a code address has no typed way to return r1, so the value is read from the register file */
static u32 call_action_handler(u32 handler, u32 action) {
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R1;
}

/* Snake arm per-frame update. Ends the arm when the battle is over; otherwise refreshes its
 * collision, runs the handler for its current action, then presents and highlights its panel. */
static void snake_arm_update(u32 in_r4, u32 battle_object, u32 in_r7, u32 in_r8) {
    call_object_removeCollisionData_battleObject_snakeArmUpdate_80C54E0(in_r4, battle_object, in_r7);
    call_object_spawnCollisionEffect_battleObject_snakeArmUpdate_80C54E0(battle_object);

    if (call_battle_isBattleOver_battleObject_snakeArmUpdate_80C54E0().r0 != 0) {
        /* Battle over: drop the arm's collision and switch the object to its destroy state. */
        call_object_clearCollisionRegion_battleObject_snakeArmUpdate_80C54E0(battle_object);
        ST32(battle_object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
        return;
    }

    /* Clear the old collision region only if the collision data reports one. */
    u32 collision_data = LD32(battle_object + oBattleObject_CollisionDataPtr);
    if (LD32(collision_data + oCollisionData_FlagsFromCollision) != 0)
        call_object_clearCollisionRegion_battleObject_snakeArmUpdate_80C54E0(battle_object);

    /* Run the handler for the current action; its r1 result feeds the presentation call. */
    u32 cur_action = LD8(battle_object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80C551C + cur_action);
    u32 handler_r1 = call_action_handler(handler, cur_action);
    call_object_presentCollisionData_battleObject_snakeArmUpdate_80C54E0(handler_r1, battle_object, in_r8);

    call_object_highlightPanel_battleObject_snakeArmUpdate_80C54E0(LD8(battle_object + oBattleObject_PanelX),
                               LD8(battle_object + oBattleObject_PanelY));
}

/* Thin adapter: r4, r5, r7, r8 in; the callees leave r5/r8 and the rest as the original does. */
Next battleObject_snakeArmUpdate_80C54E0(void) {
    snake_arm_update(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_snakeArmUpdate_80C552A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_snakeArmUpdate_80C552A;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_snakeArmUpdate_80C552A call_object_getFrontDirection_battleObject_snakeArmUpdate_80C552A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_snakeArmUpdate_80C552A){ R0 };
}

typedef struct { u32 r0, r1, r5; } call_sub_80C5590_result;
/* register form: generated wrapper: battleObject_spawnSibling_80C5590 has no typed C interface yet */
static inline call_sub_80C5590_result call_sub_80C5590(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_spawnSibling_80C5590);
    return (call_sub_80C5590_result){ R0, R1, R5 };
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result_battleObject_snakeArmUpdate_80C552A;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_battleObject_snakeArmUpdate_80C552A call_object_clearCollisionRegion_battleObject_snakeArmUpdate_80C552A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_battleObject_snakeArmUpdate_80C552A){ R1 };
}

/* Snake arm: counts down its firing timer and remaining life. When the timer runs
 * out with shots left, it fires along the front direction; the extra arm also
 * fires one panel above and one below. When life runs out, or the arm has no
 * state, it clears its collision and marks itself destroyed. r1 passes through
 * unchanged when nothing fires and nothing is destroyed. */
typedef struct {
    u32 r1;
    u32 r5;
} snake_arm_result;

static snake_arm_result snake_arm_update_battleObject_snakeArmUpdate_80C552A(u32 r1In, u32 obj) {
    snake_arm_result out;
    u32 r1 = r1In;
    bool destroyNow = false;
    u16 timer;
    u8 shotsLeft;
    u8 lifeLeft;
    u32 front, panelX, panelY;
    call_sub_80C5590_result shot;

    if (LD32(LD32(obj + oBattleObject_ExtraVars)) == 0) {
        destroyNow = true;
    } else {
        timer = (u16)(LD16(obj + oBattleObject_Timer) - 1);
        ST16(obj + oBattleObject_Timer, timer);

        if (timer == 0) {
            shotsLeft = LD8(obj + oBattleObject_Param2);
            if (shotsLeft != 0) {
                ST8(obj + oBattleObject_Param2, (u8)(shotsLeft - 1));

                /* Centre shot at the panel in front of the arm. */
                front = call_object_getFrontDirection_battleObject_snakeArmUpdate_80C552A(obj).r0;
                panelX = LD8(obj + oBattleObject_PanelX);
                panelY = LD8(obj + oBattleObject_PanelY);
                shot = call_sub_80C5590(front + panelX, panelY, obj);

                /* Extra arm: one shot above and one below. */
                if (LD32(obj + (oBattleObject_ExtraVars + 4)) != 0) {
                    shot = call_sub_80C5590(shot.r0, shot.r1 - 1, shot.r5);
                    shot = call_sub_80C5590(shot.r0, shot.r1 + 2, shot.r5);
                }
                r1 = shot.r1;
            }
        }

        /* Count down the remaining life; zero means the arm is finished. */
        lifeLeft = (u8)(LD8(obj + oBattleObject_Param1) - 1);
        ST8(obj + oBattleObject_Param1, lifeLeft);
        if (lifeLeft == 0)
            destroyNow = true;
    }

    if (destroyNow) {
        r1 = call_object_clearCollisionRegion_battleObject_snakeArmUpdate_80C552A(obj).r1;
        ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    }

    out.r1 = r1;
    out.r5 = obj;
    return out;
}

/* battleObject_snakeArmUpdate_80C552A: r5 = object, r1 in; returns r1 and r5.
 * register form: the calls above clobber r4, r6 and r7, and the original restores
 * them from its stack frame on return (push/pop), so the adapter saves and
 * reinstates them. */
Next battleObject_snakeArmUpdate_80C552A(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    snake_arm_result res = snake_arm_update_battleObject_snakeArmUpdate_80C552A(R1, R5);
    R1 = res.r1;
    R5 = res.r5;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4WithExtraVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType3_result_battle_spawnType4WithExtraVars;
/* register form: generated wrapper: object_spawnType3 has no typed C interface yet */
static inline call_object_spawnType3_result_battle_spawnType4WithExtraVars call_object_spawnType3_battle_spawnType4WithExtraVars(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType3);
    return (call_object_spawnType3_result_battle_spawnType4WithExtraVars){ R4, R5, R6, R7 };
}

typedef struct { u32 r1; } call_BasicBattleObjectInitialize_result_battle_spawnType4WithExtraVars;
/* register form: generated wrapper: BasicBattleObjectInitialize has no typed C interface yet */
static inline call_BasicBattleObjectInitialize_result_battle_spawnType4WithExtraVars call_BasicBattleObjectInitialize_battle_spawnType4WithExtraVars(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(BasicBattleObjectInitialize);
    return (call_BasicBattleObjectInitialize_result_battle_spawnType4WithExtraVars){ R1 };
}

/* Values the caller sees after the spawn. The three caller arguments come back
 * shifted down one register, as the original's pop {r1-r3,r5} leaves them, and
 * the caller's r5 is restored. */
typedef struct {
    u32 object;      /* r0: the new battle object, or 0 if none was free */
    u32 r1;          /* r1: arg0, or what BasicBattleObjectInitialize left in r1 */
    u32 r2;          /* r2: arg1 */
    u32 r3;          /* r3: arg2 */
    u32 savedR5;     /* r5: caller's r5, restored */
} SpawnType4Result;

/* Spawn a type-4 battle object, store the extra-vars pointer in it and run the
 * basic battle object initialization with the caller's three arguments.
 * If no object could be allocated, nothing is initialized and 0 is returned. */
static SpawnType4Result spawn_type4_with_extra_vars(u32 arg0, u32 arg1, u32 arg2,
                                                     u32 spawnArg3, u32 spawnArg4,
                                                     u32 callerR5) {
    SpawnType4Result result;

    call_object_spawnType3_result_battle_spawnType4WithExtraVars spawn = call_object_spawnType3_battle_spawnType4WithExtraVars(4, arg1, arg2, spawnArg3, spawnArg4);
    u32 object = spawn.r5;

    result.object = object;
    result.r1 = arg0;
    result.r2 = arg1;
    result.r3 = arg2;
    result.savedR5 = callerR5;

    if (object == 0)
        return result;

    /* r7 as left by object_spawnType3 points to the extra variables */
    ST32(object + oBattleObject_ExtraVars, spawn.r7);
    result.r1 = call_BasicBattleObjectInitialize_battle_spawnType4WithExtraVars(object, arg0, arg1, arg2,
                                                 callerR5, spawn.r6).r1;
    return result;
}

/* battle_spawnType4WithExtraVars(r0-r2 = init args, r3/r4 = spawn args, r5, r7)
 *   -> r0 = object, r1, r2, r3, r5 */
Next battle_spawnType4WithExtraVars(void) {
    SpawnType4Result res = spawn_type4_with_extra_vars(R0, R1, R2, R3, R4, R5);
    R0 = res.object;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.savedR5;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnSibling_80C5590 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5; } call_battle_spawnType4WithExtraVars_result;
/* register form: generated wrapper: battle_spawnType4WithExtraVars has no typed C interface yet */
static inline call_battle_spawnType4WithExtraVars_result call_battle_spawnType4WithExtraVars(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnType4WithExtraVars);
    return (call_battle_spawnType4WithExtraVars_result){ R0, R2, R3, R5 };
}

/* Result of battleObject_spawnSibling_80C5590: r0 and r1 are the caller's values, returned unchanged
 * (the original pops them back from the stack). r5 is the callee's r5 output. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r5;
} spawn_linked_result;

/* Spawn a type-4 object owned by `owner` and link its RelatedObject1Ptr to the
 * new object's owner-side related object. */
static spawn_linked_result spawn_linked_object(u32 caller_r0, u32 caller_r1, u32 owner) {
    u32 params = LD32(owner + oBattleObject_Params);
    u32 disabler = LD32(owner + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    u32 extra_vars = LD32(owner + oBattleObject_ExtraVars);
    u32 element = LD8(owner + oBattleObject_Element);

    call_battle_spawnType4WithExtraVars_result spawned =
        call_battle_spawnType4WithExtraVars(caller_r0, caller_r1, element, 0,
                                            params, owner, disabler, extra_vars);

    /* Copy the related-object pointer from the callee's r5 into the object in r0. */
    u32 related = LD32(spawned.r5 + oBattleObject_RelatedObject1Ptr);
    ST32(spawned.r0 + oBattleObject_RelatedObject1Ptr, related);

    spawn_linked_result result = { caller_r0, caller_r1, spawned.r5 };
    return result;
}

/* battleObject_spawnSibling_80C5590: r0 and r1 pass through unchanged; r5 becomes the callee's r5. */
Next battleObject_spawnSibling_80C5590(void) {
    spawn_linked_result res = spawn_linked_object(R0, R1, R5);
    R0 = res.r0;
    R1 = res.r1;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x5_80C55B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result_t3_0x5_80C55B0;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_t3_0x5_80C55B0 call_object_updateSprite_t3_0x5_80C55B0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_t3_0x5_80C55B0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/*
 * Beast Out battle object step.
 *
 * r5 holds the battle object. The object's current state selects a handler
 * from the jump table at off_80C55C8 (byte-indexed):
 *   0: battleObject_initBeastOut_80C55E4
 *   4: battleObject_beastOutUpdate_80C5654
 *   8: sub_80C55D4
 * After the state handler runs, the common sprite update is performed and
 * the (possibly updated) object pointer is left in r5 for the caller.
 */

/*
 * Calls the selected Beast Out state handler through its table entry — this
 * is the original's "mov lr, pc; bx r1" dispatch, which no wrapper covers,
 * so it needs a register-form helper. The handler receives the state in r0
 * and the battle object in r5, and like the rest of the object code it may
 * revise r5; the caller needs that value for the sprite update, so hand it
 * back through *objectOut. Returns the handler's r0 (unused here).
 */
static u32 call_beastOutStateHandler(u32 handler, u32 state, u32 object, u32 *objectOut) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    R5 = object;
    GUEST_CALL_ADDR(handler);
    *objectOut = R5;
    return R0;
}

/* Run the Beast Out state handler for the object's current state, then the
 * common sprite update. Returns the object pointer as the original leaves it. */
static u32 beastOut_runStateHandler(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80C55C8 + state);

    u32 handlerObject;
    call_beastOutStateHandler(handler, state, object, &handlerObject);

    call_object_updateSprite_result_t3_0x5_80C55B0 upd = call_object_updateSprite_t3_0x5_80C55B0(handlerObject);
    return upd.r5;
}

/* t3_0x5_80C55B0(r5 = battle object) -> r5 */
Next t3_0x5_80C55B0(void) {
    R5 = beastOut_runStateHandler(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutUpdate_80C5654 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result_battleObject_beastOutUpdate_80C5654;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_battleObject_beastOutUpdate_80C5654 call_object_removeCollisionData_battleObject_beastOutUpdate_80C5654(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_battleObject_beastOutUpdate_80C5654){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_spawnCollisionEffect_result_battleObject_beastOutUpdate_80C5654;
/* register form: generated wrapper: object_spawnCollisionEffect has no typed C interface yet */
static inline call_object_spawnCollisionEffect_result_battleObject_beastOutUpdate_80C5654 call_object_spawnCollisionEffect_battleObject_beastOutUpdate_80C5654(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_spawnCollisionEffect);
    return (call_object_spawnCollisionEffect_result_battleObject_beastOutUpdate_80C5654){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_isBattleOver_result;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result call_battle_isBattleOver(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result){ R0, R3 };
}

typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_object_clearCollisionRegion_result_battleObject_beastOutUpdate_80C5654;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_battleObject_beastOutUpdate_80C5654 call_object_clearCollisionRegion_battleObject_beastOutUpdate_80C5654(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_battleObject_beastOutUpdate_80C5654){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8; bool z, n, c, v; } call_object_presentCollisionData_result_battleObject_beastOutUpdate_80C5654;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_battleObject_beastOutUpdate_80C5654 call_object_presentCollisionData_battleObject_beastOutUpdate_80C5654(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_battleObject_beastOutUpdate_80C5654){ R0, R1, R2, R3, R4, R5, R6, R7, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_spawn_t1_0x0_EffectObject_result_battleObject_beastOutUpdate_80C5654;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_beastOutUpdate_80C5654 call_spawn_t1_0x0_EffectObject_battleObject_beastOutUpdate_80C5654(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_beastOutUpdate_80C5654){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of dispatching the current action handler: the handler leaves
 * r1/r5/r8 behind, and those are exactly the registers
 * object_presentCollisionData consumes afterwards. */
typedef struct { u32 r1, r5, r8; } action_dispatch_result;

/* register form: the per-action update handler is reached with the original's
 * mov lr,pc; bx r1 idiom, i.e. through its jump-table code address. It is
 * entered with r0 = CurAction and r1 = its own jump-table entry, and returns
 * with r1/r5/r8 as the presentCollisionData inputs. */
static action_dispatch_result dispatch_action_update(u32 action, u32 entry, u32 r5) {
    R0 = action;
    R1 = entry;
    R5 = r5;
    GUEST_CALL_ADDR(entry);
    action_dispatch_result res = { R1, R5, R8 };
    return res;
}

typedef struct { u32 r5, r8; } beast_out_result;

/* Per-frame update of a Beast-Out battle object: refresh its collision data,
 * then either run the object's current action, or, if the battle is over,
 * explode the object and mark it for destruction.
 * Returns the object pointer (r5) and the collision work pointer (r8). */
static beast_out_result beast_out_update(u32 r4, u32 r5, u32 r7, u32 r8) {
    /* Drop last frame's collision data and show the hit flash. */
    call_object_removeCollisionData_result_battleObject_beastOutUpdate_80C5654 removed =
        call_object_removeCollisionData_battleObject_beastOutUpdate_80C5654(r4, r5, r7);
    r5 = removed.r5;

    call_object_spawnCollisionEffect_result_battleObject_beastOutUpdate_80C5654 flash =
        call_object_spawnCollisionEffect_battleObject_beastOutUpdate_80C5654(r5);
    r5 = flash.r5;

    /* Battle is over: blow the object up, deactivate it and destroy it. */
    if (call_battle_isBattleOver().r0 != 0) {
        /* Three effect parameters are stored at obj+0x34. */
        u32 arg1 = LD32(r5 + 0x34);
        u32 arg2 = LD32(r5 + 0x38);
        u32 arg3 = LD32(r5 + 0x3C);
        call_spawn_t1_0x0_EffectObject_result_battleObject_beastOutUpdate_80C5654 boom =
            call_spawn_t1_0x0_EffectObject_battleObject_beastOutUpdate_80C5654(arg1, arg2, arg3, 0x14);
        r5 = boom.r5;

        /* Clear the "active" bit in the object flags. */
        ST8(r5 + oObjectHeader_Flags,
            LD8(r5 + oObjectHeader_Flags) & ~2u);

        call_object_clearCollisionRegion_battleObject_beastOutUpdate_80C5654(r5);

        /* Switch the object to the destroy state. */
        ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized,
             CUR_STATE_DESTROY);
        return (beast_out_result){ r5, r8 };
    }

    call_battle_isTimeStop_result timestop = call_battle_isTimeStop();
    u32 present_r1 = timestop.r1;

    if (timestop.z) {   /* time is running: update the object normally */
        /* A pending hit clears the collision region before the update. */
        u32 collision = LD32(r5 + oBattleObject_CollisionDataPtr);
        if (LD32(collision + oCollisionData_FlagsFromCollision) != 0)
            call_object_clearCollisionRegion_battleObject_beastOutUpdate_80C5654(r5);

        /* Run the handler for the current action (toss / bomb fuse). */
        u32 action = LD8(r5 + oBattleObject_CurAction);
        u32 entry  = LD32(A_off_80C56AC + action);
        action_dispatch_result ran = dispatch_action_update(action, entry, r5);
        present_r1 = ran.r1;
        r5 = ran.r5;
        r8 = ran.r8;
    }

    /* Publish this frame's collision region data. */
    call_object_presentCollisionData_result_battleObject_beastOutUpdate_80C5654 present =
        call_object_presentCollisionData_battleObject_beastOutUpdate_80C5654(present_r1, r5, r8);
    return (beast_out_result){ present.r5, present.r8 };
}

/* battleObject_beastOutUpdate_80C5654(r4 r5 r7 r8 r10) -> r5 r8
 * (r9/r10/r11/r12 are outputs the original leaves untouched.) */
Next battleObject_beastOutUpdate_80C5654(void) {
    beast_out_result res = beast_out_update(R4, R5, R7, R8);
    R5 = res.r5;
    R8 = res.r8;
    RETURN_TO_CALLER();
}

/* ── battleObject_tossUpdate_80C56B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_tossUpdate_80C56B4;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_tossUpdate_80C56B4 call_object_getCoordinatesForPanels_battleObject_tossUpdate_80C56B4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_tossUpdate_80C56B4){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r5; } call_math_getThrowSpeeds_result_battleObject_tossUpdate_80C56B4;
/* register form: generated wrapper: math_getThrowSpeeds has no typed C interface yet */
static inline call_math_getThrowSpeeds_result_battleObject_tossUpdate_80C56B4 call_math_getThrowSpeeds_battleObject_tossUpdate_80C56B4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(math_getThrowSpeeds);
    return (call_math_getThrowSpeeds_result_battleObject_tossUpdate_80C56B4){ R0, R1, R2, R3, R5 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_tossUpdate_80C56B4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r2, r3; bool z, n, c, v; } call_object_isCurrentPanelSolid_result;
/* register form: generated wrapper: object_isCurrentPanelSolid has no typed C interface yet */
static inline call_object_isCurrentPanelSolid_result call_object_isCurrentPanelSolid(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_isCurrentPanelSolid);
    return (call_object_isCurrentPanelSolid_result){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_spawn_t1_0x0_EffectObject_result_battleObject_tossUpdate_80C56B4;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_tossUpdate_80C56B4 call_spawn_t1_0x0_EffectObject_battleObject_tossUpdate_80C56B4(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_tossUpdate_80C56B4){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result_battleObject_tossUpdate_80C56B4;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result_battleObject_tossUpdate_80C56B4 call_object_setCollisionRegion_battleObject_tossUpdate_80C56B4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result_battleObject_tossUpdate_80C56B4){ R1 };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_battleObject_tossUpdate_80C56B4;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_tossUpdate_80C56B4 call_object_setPanelsFromCoordinates_battleObject_tossUpdate_80C56B4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_tossUpdate_80C56B4){ R5, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r6; bool v; } call_object_updateCollisionPanels_result_battleObject_tossUpdate_80C56B4;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_tossUpdate_80C56B4 call_object_updateCollisionPanels_battleObject_tossUpdate_80C56B4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_tossUpdate_80C56B4){ R1, R2, R3, R4, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_highlightPanel_result_battleObject_tossUpdate_80C56B4;
/* register form: generated wrapper: object_highlightPanel has no typed C interface yet */
static inline call_object_highlightPanel_result_battleObject_tossUpdate_80C56B4 call_object_highlightPanel_battleObject_tossUpdate_80C56B4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanel);
    return (call_object_highlightPanel_result_battleObject_tossUpdate_80C56B4){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_tossUpdate_80C56B4: per-frame update of a tossed object (bn6f, 0x080C56B4).
 * On the first frame the launch velocities are computed. Each frame the timer counts down:
 * while it is positive the object flies, and once it runs out the object lands. */

#define TOSS_THROW_BLOCK 0x34      /* offset of the three-word throw data block in the object */
#define TOSS_GRAVITY 0xFFFFA000u   /* added to the Z velocity every frame */
#define TOSS_EFFECT_KIND 0x14      /* effect spawned when the object lands on a free panel */

/* First frame: compute launch velocities toward the target panel. The callees hand the
 * object pointer back in r5, so it is taken from their results. */
static u32 toss_launch(u32 obj) {
    u8 targetA = LD8(obj + oBattleObject_Param3);
    u8 targetB = LD8(obj + oBattleObject_Param4);
    call_object_getCoordinatesForPanels_result_battleObject_tossUpdate_80C56B4 target =
        call_object_getCoordinatesForPanels_battleObject_tossUpdate_80C56B4(targetA, targetB);

    u8 throwParam = LD8(obj + oBattleObject_Param2);
    call_math_getThrowSpeeds_result_battleObject_tossUpdate_80C56B4 speeds =
        call_math_getThrowSpeeds_battleObject_tossUpdate_80C56B4(obj + TOSS_THROW_BLOCK, target.r0, target.r1, 0,
                                 throwParam, TOSS_GRAVITY);
    obj = speeds.r5;

    ST32(obj + oBattleObject_XVelocity, speeds.r0);
    ST32(obj + oBattleObject_YVelocity, speeds.r1);
    ST32(obj + oBattleObject_ZVelocity, speeds.r2);
    ST16(obj + oBattleObject_Timer, LD8(obj + oBattleObject_Param2));
    ST8(obj + oBattleObject_PhaseInitialized, 4);
    return obj;
}

/* One flight step: integrate position and velocity, apply gravity, then re-derive
 * the panels under the object. Returns the object pointer as the callee passes it back. */
static u32 toss_fly(u32 obj) {
    ST32(obj + oBattleObject_X, LD32(obj + oBattleObject_X) + LD32(obj + oBattleObject_XVelocity));
    ST32(obj + oBattleObject_Y, LD32(obj + oBattleObject_Y) + LD32(obj + oBattleObject_YVelocity));

    u32 zVel = LD32(obj + oBattleObject_ZVelocity);
    ST32(obj + oBattleObject_Z, LD32(obj + oBattleObject_Z) + zVel);
    ST32(obj + oBattleObject_ZVelocity, zVel + TOSS_GRAVITY);

    return call_object_setPanelsFromCoordinates_battleObject_tossUpdate_80C56B4(obj).r5;
}

/* The landing panel is blocked: the object stops where it is and stays as a collision region. */
static void toss_settle(u32 obj) {
    ST16(obj + oBattleObject_Timer, 1);
    ST16(obj + oBattleObject_Timer2, 1);
    ST8(obj + oObjectHeader_Flags, (u8)(LD8(obj + oObjectHeader_Flags) & ~2u));

    call_object_setCollisionRegion_battleObject_tossUpdate_80C56B4(1, obj);
    ST8(obj + oBattleObject_CurAction, 4);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
}

/* The landing panel is free: spawn the landing effect and destroy the object. */
static void toss_explode(u32 obj) {
    u32 block = obj + TOSS_THROW_BLOCK;
    call_spawn_t1_0x0_EffectObject_result_battleObject_tossUpdate_80C56B4 fx = call_spawn_t1_0x0_EffectObject_battleObject_tossUpdate_80C56B4(
        LD32(block), LD32(block + 4), LD32(block + 8), TOSS_EFFECT_KIND);
    obj = fx.r5;

    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
}

/* Timer has run out: snap to the panel grid, then settle or explode. */
static void toss_land(u32 obj) {
    call_object_setCoordinatesFromPanels_battleObject_tossUpdate_80C56B4(obj);
    ST32(obj + oBattleObject_Z, 0);

    call_object_isCurrentPanelSolid_result panel = call_object_isCurrentPanelSolid(obj);
    if (!panel.z)
        toss_settle(obj);
    else
        toss_explode(obj);
}

static void toss_update(u32 obj) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0)
        obj = toss_launch(obj);

    /* Count the timer down; a negative result means the flight is over. */
    s32 timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u16)timer);
    if (timer < 0) {
        toss_land(obj);
        return;
    }

    obj = toss_fly(obj);
    call_object_updateCollisionPanels_battleObject_tossUpdate_80C56B4(obj);

    /* Flash the target panel while bit 2 of the timer is set. */
    if (LD16(obj + oBattleObject_Timer) & 4)
        call_object_highlightPanel_battleObject_tossUpdate_80C56B4(LD8(obj + oBattleObject_Param3),
                                   LD8(obj + oBattleObject_Param4));
}

/* r5 = object. The callees leave their returned r5 in the guest register, so r5 needs no write here. */
Next battleObject_tossUpdate_80C56B4(void) {
    u32 entryR4 = R4, entryR6 = R6, entryR7 = R7;
    toss_update(R5);
    /* register form: the wrappers overwrite r4, r6 and r7 with their own arguments; the original
     * pops the entry values back at exit, so they are restored here. */
    R4 = entryR4;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType5ObjectFromSource_80C579E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7; } call_object_spawnType3_result_sub_80C579E;
/* register form: generated wrapper: object_spawnType3 has no typed C interface yet */
static inline call_object_spawnType3_result_sub_80C579E call_object_spawnType3_sub_80C579E(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType3);
    return (call_object_spawnType3_result_sub_80C579E){ R1, R2, R3, R5, R6, R7 };
}

/* Result of spawning and initializing the object: the values the caller reads
 * back in r1/r2, plus the caller's own r5 passed through untouched. */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r5;
} SpawnType5Result;

/* Spawn a type-5 battle object (object_spawnType3 with kind 5 and the four
 * caller-supplied spawn parameters) and, if one actually appeared, initialize
 * it from the source object:
 *   - copy the source's alliance/direction-flip halfword,
 *   - set its element to 4,
 *   - store the damage/stamina-counter value and the related-object link.
 * When the spawn fails (null object pointer), the initialization is skipped
 * and r1 keeps whatever the spawner left in it; r2 always comes from the
 * spawner. */
static SpawnType5Result spawn_type5_from_object(u32 param1, u32 param2, u32 param3, u32 param4,
                                                u32 sourceObject, u32 damage, u32 relatedObject)
{
    SpawnType5Result result;

    call_object_spawnType3_result_sub_80C579E spawned =
        call_object_spawnType3_sub_80C579E(5, param1, param2, param3, param4);

    u32 object = spawned.r5;
    if (object != 0) {
        ST16(object + oBattleObject_AllianceAndDirectionFlip,
             LD16(sourceObject + oBattleObject_AllianceAndDirectionFlip));
        ST8(object + oBattleObject_Element, 4);
        ST32(object + oBattleObject_DamageAndStaminaDamageCounterDisabler, damage);
        ST32(object + oBattleObject_RelatedObject1Ptr, relatedObject);
        result.r1 = 4;
    } else {
        result.r1 = spawned.r1;
    }

    result.r2 = spawned.r2;
    result.r5 = sourceObject;
    return result;
}

/* battle_spawnType5ObjectFromSource_80C579E(r1..r4 = spawn parameters, r5 = source object,
 *             r6 = damage value, r7 = related object) -> r1 r2 r5 */
Next battle_spawnType5ObjectFromSource_80C579E(void) {
    SpawnType5Result result = spawn_type5_from_object(R1, R2, R3, R4, R5, R6, R7);
    R1 = result.r1;
    R2 = result.r2;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x6_80C57C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result_t3_0x6_80C57C0;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_t3_0x6_80C57C0 call_object_updateSprite_t3_0x6_80C57C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_t3_0x6_80C57C0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* t3_0x6_80C57C0 -- per-frame update for battle object type 3.
 *
 * The object's CurState selects one of three state handlers through the jump
 * table at off_80C57D8 (the original does "ldrb state; ldr handler,[table,state];
 * mov lr,pc; bx handler", i.e. the handler returns straight into the call of
 * object_updateSprite).  After the handler returns, the shared sprite update
 * runs on the object; its r5 result is this routine's r5 output.
 */

/* register form: jump-table dispatch -- the handler address is computed at
 * runtime, the callee is entered with r0 = state and r1 = its own address
 * (exactly what "ldr r1,[r1,r0]; bx r1" leaves behind), and it may clobber
 * r5, so the post-call r5 is returned for the object_updateSprite call. */
static u32 call_state_handler_t3_0x6_80C57C0(u32 state) {
    u32 handler = LD32(A_off_80C57D8 + state);

    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Typed body: r5 is the battle object.  Runs the state handler for the
 * object's current state, then the common sprite update, and returns the r5
 * value the caller is left with (r8-r12 pass through untouched, as in the
 * original). */
static u32 type3_object_update(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);

    u32 updated_object = call_state_handler_t3_0x6_80C57C0(state);

    call_object_updateSprite_result_t3_0x6_80C57C0 sprite = call_object_updateSprite_t3_0x6_80C57C0(updated_object);
    return sprite.r5;
}

/* t3_0x6_80C57C0(r5 = object) -> r5 */
Next t3_0x6_80C57C0(void) {
    R5 = type3_object_update(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_throwAndLandAction_80C58E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_throwAndLandAction_80C58E0;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_throwAndLandAction_80C58E0 call_object_getCoordinatesForPanels_battleObject_throwAndLandAction_80C58E0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_throwAndLandAction_80C58E0){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r5; } call_math_getThrowSpeeds_result;
/* register form: generated wrapper: math_getThrowSpeeds has no typed C interface yet */
static inline call_math_getThrowSpeeds_result call_math_getThrowSpeeds(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(math_getThrowSpeeds);
    return (call_math_getThrowSpeeds_result){ R0, R1, R2, R3, R5 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_throwAndLandAction_80C58E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_battleObject_throwAndLandAction_80C58E0;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_throwAndLandAction_80C58E0 call_object_updateCollisionPanels_battleObject_throwAndLandAction_80C58E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_throwAndLandAction_80C58E0){ R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result_battleObject_throwAndLandAction_80C58E0;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result_battleObject_throwAndLandAction_80C58E0 call_object_setCollisionRegion_battleObject_throwAndLandAction_80C58E0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result_battleObject_throwAndLandAction_80C58E0){ R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool v; } call_PlaySoundEffect_result_battleObject_throwAndLandAction_80C58E0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_throwAndLandAction_80C58E0 call_PlaySoundEffect_battleObject_throwAndLandAction_80C58E0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_throwAndLandAction_80C58E0){ R1, R2, R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_highlightPanel_result_battleObject_throwAndLandAction_80C58E0;
/* register form: generated wrapper: object_highlightPanel has no typed C interface yet */
static inline call_object_highlightPanel_result_battleObject_throwAndLandAction_80C58E0 call_object_highlightPanel_battleObject_throwAndLandAction_80C58E0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanel);
    return (call_object_highlightPanel_result_battleObject_throwAndLandAction_80C58E0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Drive a BattleObject through its throw-arc animation each tick.
 *
 * On the first call (CurPhase == 0): compute destination panel coordinates,
 * fill in throw-arc velocities via math_getThrowSpeeds, and start the timer
 * at 0x30 frames.
 *
 * Every call: advance X/Y/Z by their velocities, subtract gravity from Z-vel,
 * pick an animation frame from ExtraVars at specific timer checkpoints, then
 * decrement the timer.  When the timer underflows the object snaps onto its
 * target panel, refreshes collision, plays the landing SFX, and transitions
 * to the next action.  A panel blink fires whenever bit 2 of the post-
 * decrement timer is set.
 *
 * Output r1: highlight result if the blink fired, otherwise the ExtraVars
 * pointer loaded earlier in the animation-selection block. */

static u32 throw_and_land_tick(u32 obj) {
    /* register form: R4, R6, R7 are preserved registers; wrapper calls
       (math_getThrowSpeeds, updateCollisionPanels, PlaySoundEffect) write
       them as arguments or return values and do not restore them. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    /* Phase 0 -> 1: initialize trajectory */
    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 1);

        u32 panel_x = LD8(obj + oBattleObject_Param3);
        u32 panel_y = LD8(obj + oBattleObject_Param4);
        call_object_getCoordinatesForPanels_result_battleObject_throwAndLandAction_80C58E0 coords =
            call_object_getCoordinatesForPanels_battleObject_throwAndLandAction_80C58E0(panel_x, panel_y);

        ST16(obj + oBattleObject_Timer, 0x30);
        call_math_getThrowSpeeds_result speeds = call_math_getThrowSpeeds(
            obj + 0x34,          /* r0: velocity buffer address */
            coords.r0,           /* r1: target coordinate n1 */
            coords.r1,           /* r2: target coordinate n2 */
            0xB0000,             /* r3: horizontal reach */
            0x30,                /* r4: flight duration */
            0xFFFFB000);         /* r6: gravity decrement per tick */

        ST32(obj + oBattleObject_XVelocity, speeds.r0);
        ST32(obj + oBattleObject_YVelocity, speeds.r1);
        ST32(obj + oBattleObject_ZVelocity, speeds.r2);
    }

    /* Integrate position by velocity; apply Z gravity */
    u32 xv = LD32(obj + oBattleObject_XVelocity);
    u32 yv = LD32(obj + oBattleObject_YVelocity);
    u32 zv = LD32(obj + oBattleObject_ZVelocity);
    ST32(obj + oBattleObject_X, LD32(obj + oBattleObject_X) + xv);
    ST32(obj + oBattleObject_Y, LD32(obj + oBattleObject_Y) + yv);
    ST32(obj + oBattleObject_Z, LD32(obj + oBattleObject_Z) + zv);
    ST32(obj + oBattleObject_ZVelocity, zv + 0xFFFFB000);

    /* Select animation frame from ExtraVars at timer checkpoints */
    u32 extra_vars = LD32(obj + oBattleObject_ExtraVars);
    u32 timer = LD16(obj + oBattleObject_Timer);

    if      (timer == 0x28) ST8(obj + oBattleObject_CurAnim, LD8(extra_vars + 1));
    else if (timer == 0x20) ST8(obj + oBattleObject_CurAnim, LD8(extra_vars + 2));
    else if (timer == 0x18) ST8(obj + oBattleObject_CurAnim, LD8(extra_vars + 3));
    else if (timer == 0x10) ST8(obj + oBattleObject_CurAnim, LD8(extra_vars + 4));
    else if (timer == 0x04) ST8(obj + oBattleObject_CurAnim, LD8(extra_vars + 5));

    /* Decrement timer (SUBS in 32-bit, stored as u16) */
    u32 new_timer = timer - 1;
    ST16(obj + oBattleObject_Timer, (u16)new_timer);

    /* Timer underflow (was 0) -> landing sequence */
    if ((s32)new_timer < 0) {
        u32 px = LD8(obj + oBattleObject_Param3);
        u32 py = LD8(obj + oBattleObject_Param4);
        ST8(obj + oBattleObject_PanelX, (u8)px);
        ST8(obj + oBattleObject_PanelY, (u8)py);
        ST32(obj + oBattleObject_Z, 0x30000);

        call_object_setCoordinatesFromPanels_battleObject_throwAndLandAction_80C58E0(obj);
        call_object_updateCollisionPanels_result_battleObject_throwAndLandAction_80C58E0 col =
            call_object_updateCollisionPanels_battleObject_throwAndLandAction_80C58E0(obj);
        call_object_setCollisionRegion_battleObject_throwAndLandAction_80C58E0(1, obj);
        ST8(obj + oBattleObject_CurAnim, 5);
        /* PlaySoundEffect(r0=0x1D0, r2=col.r2 from updateCollisionPanels) */
        call_PlaySoundEffect_battleObject_throwAndLandAction_80C58E0(0x1D0, col.r2);
        ST8(obj + oBattleObject_CurAction, 4);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    }

    /* Blink destination panel when timer bit 2 is set */
    u32 current_timer = LD16(obj + oBattleObject_Timer);
    u32 out_r1 = extra_vars;  /* default r1: ExtraVars pointer from checkpoint block */
    if ((current_timer >> 2) & 1) {
        call_object_highlightPanel_result_battleObject_throwAndLandAction_80C58E0 hl =
            call_object_highlightPanel_battleObject_throwAndLandAction_80C58E0(
                LD8(obj + oBattleObject_Param3),
                LD8(obj + oBattleObject_Param4));
        out_r1 = hl.r1;
    }

    /* register form: restore preserved registers clobbered by wrapper
       argument writes and callee side-effects */
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;

    return out_r1;
}

/* battleObject_throwAndLandAction_80C58E0(r5 = object) -> r1 */
Next battleObject_throwAndLandAction_80C58E0(void) {
    R1 = throw_and_land_tick(R5);
    RETURN_TO_CALLER();
}

/* ── object_blinkTimedDespawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_object_clearCollisionRegion_result_object_blinkTimedDespawn;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_object_blinkTimedDespawn call_object_clearCollisionRegion_object_blinkTimedDespawn(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_object_blinkTimedDespawn){ R1 };
}

/* object_blinkTimedDespawn: blink an object during its last frames, then despawn it.
 * Inputs: obj (r5), r1_in (the original's r1 on entry; returned unchanged when no path sets it).
 * Returns r1: 2 if the blink window ran, the callee's r1 if the object was just activated,
 * otherwise r1_in. */
#define OBJECT_BLINK_FLAG      0x02u   /* bit of oObjectHeader_Flags toggled during blinking */
#define OBJECT_BLINK_START_TIME 0x1Au  /* timer value when the despawn countdown begins */
#define OBJECT_BLINK_WINDOW    8       /* blink while timer <= this value */

static u32 blink_timed_despawn(u32 obj, u32 r1_in) {
    u32 r1 = r1_in;

    /* First call: mark the phase, clear the collision region, start the countdown. */
    if (LD8(obj + oBattleObject_CurPhase) == 0) {
        ST8(obj + oBattleObject_CurPhase, 1);
        r1 = call_object_clearCollisionRegion_object_blinkTimedDespawn(obj).r1;
        ST16(obj + oBattleObject_Timer, OBJECT_BLINK_START_TIME);
    }

    /* Blink: inside the window, the flag bit follows the low bit of the timer. */
    s32 timer = (s32)LD16(obj + oBattleObject_Timer);
    if (timer <= OBJECT_BLINK_WINDOW) {
        u8 flags = LD8(obj + oObjectHeader_Flags);
        flags = flags & ~OBJECT_BLINK_FLAG;
        ST8(obj + oObjectHeader_Flags, flags);

        if ((LD16(obj + oBattleObject_Timer) & 2) != 0) {
            flags = flags | OBJECT_BLINK_FLAG;
            ST8(obj + oObjectHeader_Flags, flags);
        }
        r1 = 2;
    }

    /* Count down; when the timer runs out (was 0), switch the object to its destroy state. */
    s32 remaining = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, remaining);
    if (remaining < 0) {
        ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    }

    return r1;
}

/* Thin adapter: r5 = object, r1 = passed through as the original leaves it when no path sets it. */
Next object_blinkTimedDespawn(void) {
    R1 = blink_timed_despawn(R5, R1);
    RETURN_TO_CALLER();
}

/* ── sub_80C59F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType3_result_sub_80C59F6;
/* register form: generated wrapper: object_spawnType3 has no typed C interface yet */
static inline call_object_spawnType3_result_sub_80C59F6 call_object_spawnType3_sub_80C59F6(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType3);
    return (call_object_spawnType3_result_sub_80C59F6){ R1, R2, R3, R4, R5, R6, R7 };
}

/* sub_80C59F6: spawn a type-6 object. If the spawn succeeds, copy the caller's
 * alliance/direction flip into it, set its element to 2, and store the r6
 * counter-disabler value. Returns the caller's object in r5 (restored) and r1
 * (2 if the copy was made, otherwise the spawn's r1). */
typedef struct {
    u32 r1;
    u32 r5;
} SpawnCopyResult;

static SpawnCopyResult spawn_copy_of_object(u32 r1, u32 r2, u32 r3, u32 r4, u32 srcObj) {
    call_object_spawnType3_result_sub_80C59F6 spawn = call_object_spawnType3_sub_80C59F6(6, r1, r2, r3, r4);

    SpawnCopyResult result;
    result.r1 = spawn.r1;
    result.r5 = srcObj;                    /* the original r5 is popped back */

    u32 newObj = spawn.r5;
    if (newObj == 0)                       /* spawn failed: nothing to copy */
        return result;

    u16 flip = LD16(srcObj + oBattleObject_AllianceAndDirectionFlip);
    ST16(newObj + oBattleObject_AllianceAndDirectionFlip, flip);
    ST8(newObj + oBattleObject_Element, 2);
    ST32(newObj + oBattleObject_DamageAndStaminaDamageCounterDisabler, spawn.r6);

    result.r1 = 2;
    return result;
}

/* sub_80C59F6(r1 r2 r3 r4 = spawn args, r5 = source object, r6 = counter value) */
Next sub_80C59F6(void) {
    SpawnCopyResult result = spawn_copy_of_object(R1, R2, R3, R4, R5);
    R1 = result.r1;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x8_80C5BB0 ── */
/*
 * t3_0x8_80C5BB0 — battle-object state-machine dispatcher.
 *
 * The jump table off_80C5BC8 is indexed by CurState (byte offsets 0, 4, 8):
 *   0 → battleObject_initSnakeArmEvent_80C5BD4       (spawn / initialize)
 *   4 → battle_processCollisionEvent_80C5C40       (active / per-frame logic)
 *   8 → object_genericDestroy (death cleanup)
 * After the handler returns, object_updateSprite is called every frame.
 */

/* register form: dispatches via the state jump table and then refreshes the sprite */
static void dispatch_state_and_update_sprite(u32 object) {
    R5 = object;
    u32 state = LD8(R5 + oBattleObject_CurState);
    R0 = state;
    switch (state) {
        case 0: GUEST_CALL(battleObject_initSnakeArmEvent_80C5BD4); break;
        case 4: GUEST_CALL(battle_processCollisionEvent_80C5C40); break;
        case 8: GUEST_CALL(object_genericDestroy); break;
    }
    GUEST_CALL(object_updateSprite);
}

/* t3_0x8_80C5BB0(r5 = battle object) → dispatch on CurState, then update sprite */
Next t3_0x8_80C5BB0(void) {
    dispatch_state_and_update_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initSnakeArmEvent_80C5BD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initSnakeArmEvent_80C5BD4;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initSnakeArmEvent_80C5BD4 call_sprite_load_battleObject_initSnakeArmEvent_80C5BD4(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initSnakeArmEvent_80C5BD4){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initSnakeArmEvent_80C5BD4;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initSnakeArmEvent_80C5BD4 call_sprite_loadAnimationData_battleObject_initSnakeArmEvent_80C5BD4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initSnakeArmEvent_80C5BD4){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow_battleObject_initSnakeArmEvent_80C5BD4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initSnakeArmEvent_80C5BD4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r0, r4; } call_object_createCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4 call_object_createCollisionData_battleObject_initSnakeArmEvent_80C5BD4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4){ R0, R4 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battleObject_initSnakeArmEvent_80C5BD4;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battleObject_initSnakeArmEvent_80C5BD4 call_object_freeMemory_battleObject_initSnakeArmEvent_80C5BD4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battleObject_initSnakeArmEvent_80C5BD4){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r4, r6, r7; } call_object_setupCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4 call_object_setupCollisionData_battleObject_initSnakeArmEvent_80C5BD4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4){ R1, R2, R4, R6, R7 };
}

typedef struct { u32 r3; } call_object_setCollisionHitEffect_result_battleObject_initSnakeArmEvent_80C5BD4;
/* register form: generated wrapper: object_setCollisionHitEffect has no typed C interface yet */
static inline call_object_setCollisionHitEffect_result_battleObject_initSnakeArmEvent_80C5BD4 call_object_setCollisionHitEffect_battleObject_initSnakeArmEvent_80C5BD4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionHitEffect);
    return (call_object_setCollisionHitEffect_result_battleObject_initSnakeArmEvent_80C5BD4){ R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8; } call_object_presentCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4 call_object_presentCollisionData_battleObject_initSnakeArmEvent_80C5BD4(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4){ R3, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_processCollisionEvent_80C5C40_result;
/* register form: generated wrapper: battle_processCollisionEvent_80C5C40 has no typed C interface yet */
static inline call_battle_processCollisionEvent_80C5C40_result call_battle_processCollisionEvent_80C5C40(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_processCollisionEvent_80C5C40);
    return (call_battle_processCollisionEvent_80C5C40_result){ R5, R8, R9, R10, R11, R12 };
}

/* Per-variant data table, indexed by the object's Param1: 4 bytes per entry. */
#define SNAKE_ARM_VARIANT_SIZE_SHIFT 2
#define SNAKE_ARM_COLLISION_ARG1     0
#define SNAKE_ARM_COLLISION_ARG2     1
#define SNAKE_ARM_COLLISION_ARG3     2
#define SNAKE_ARM_PALETTE            3

/* First-frame setup of a snake arm battle object: load its sprite, pick the
 * animation and palette for its variant, create its collision data, then run
 * its first update. The object is freed if no collision data is available. */
static void init_snake_arm(u32 object, u32 r8) {
    call_sprite_load_battleObject_initSnakeArmEvent_80C5BD4(0x80, 0xC, 2, object);
    call_sprite_loadAnimationData_battleObject_initSnakeArmEvent_80C5BD4(object);
    call_sprite_hasShadow_battleObject_initSnakeArmEvent_80C5BD4(object);
    ST8(object + oObjectHeader_Flags, LD8(object + oObjectHeader_Flags) | 2);

    /* variant 2 uses a different animation */
    u32 anim = 1;
    if (LD8(object + oBattleObject_Param1) == 2)
        anim = 3;
    ST8(object + oBattleObject_CurAnim, anim);
    ST8(object + oBattleObject_CurAnimCopy, 0xFF);

    u32 variant = A_byte_80C5BA0 +
        ((u32)LD8(object + oBattleObject_Param1) << SNAKE_ARM_VARIANT_SIZE_SHIFT);
    ST32(object + oBattleObject_ExtraVars, variant);
    call_sprite_setPalette_battleObject_initSnakeArmEvent_80C5BD4(LD8(variant + SNAKE_ARM_PALETTE), object);

    u32 collision = call_object_createCollisionData_battleObject_initSnakeArmEvent_80C5BD4(object).r0;
    if (collision == 0) {
        call_object_freeMemory_battleObject_initSnakeArmEvent_80C5BD4(object);
        return;
    }

    call_object_setupCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4 setup = call_object_setupCollisionData_battleObject_initSnakeArmEvent_80C5BD4(
        collision,
        LD8(variant + SNAKE_ARM_COLLISION_ARG1),
        LD8(variant + SNAKE_ARM_COLLISION_ARG2),
        LD8(variant + SNAKE_ARM_COLLISION_ARG3),
        object);
    call_object_setCollisionHitEffect_battleObject_initSnakeArmEvent_80C5BD4(0xFF, object);
    call_object_presentCollisionData_result_battleObject_initSnakeArmEvent_80C5BD4 presented =
        call_object_presentCollisionData_battleObject_initSnakeArmEvent_80C5BD4(setup.r1, object, r8);

    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    call_battle_processCollisionEvent_80C5C40(presented.r4, presented.r5,
                                              presented.r7, presented.r8);
}

/* battleObject_initSnakeArmEvent_80C5BD4(r5 = battle object) */
Next battleObject_initSnakeArmEvent_80C5BD4(void) {
    init_snake_arm(R5, R8);
    RETURN_TO_CALLER();
}

/* ── battle_processCollisionEvent_80C5C40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result_battle_processCollisionEvent_80C5C40;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_battle_processCollisionEvent_80C5C40 call_object_removeCollisionData_battle_processCollisionEvent_80C5C40(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_battle_processCollisionEvent_80C5C40){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_spawnCollisionEffect_result_battle_processCollisionEvent_80C5C40;
/* register form: generated wrapper: object_spawnCollisionEffect has no typed C interface yet */
static inline call_object_spawnCollisionEffect_result_battle_processCollisionEvent_80C5C40 call_object_spawnCollisionEffect_battle_processCollisionEvent_80C5C40(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_spawnCollisionEffect);
    return (call_object_spawnCollisionEffect_result_battle_processCollisionEvent_80C5C40){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_battle_processCollisionEvent_80C5C40;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battle_processCollisionEvent_80C5C40 call_battle_isBattleOver_battle_processCollisionEvent_80C5C40(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battle_processCollisionEvent_80C5C40){ R0, R3 };
}

typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result_battle_processCollisionEvent_80C5C40;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_processCollisionEvent_80C5C40 call_battle_isTimeStop_battle_processCollisionEvent_80C5C40(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_processCollisionEvent_80C5C40){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7, r8; bool z, n, c, v; } call_object_presentCollisionData_result_battle_processCollisionEvent_80C5C40;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_battle_processCollisionEvent_80C5C40 call_object_presentCollisionData_battle_processCollisionEvent_80C5C40(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_battle_processCollisionEvent_80C5C40){ R0, R1, R2, R3, R5, R6, R7, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_spawn_t1_0x0_EffectObject_result_battle_processCollisionEvent_80C5C40;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_processCollisionEvent_80C5C40 call_spawn_t1_0x0_EffectObject_battle_processCollisionEvent_80C5C40(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_processCollisionEvent_80C5C40){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result_battle_processCollisionEvent_80C5C40;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_battle_processCollisionEvent_80C5C40 call_object_clearCollisionRegion_battle_processCollisionEvent_80C5C40(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_battle_processCollisionEvent_80C5C40){ R1 };
}

/* Jump table of per-action collision handlers, indexed by the object's
 * current action byte (already a multiple of 4). */
#define COLLISION_ACTION_TABLE  A_off_80C5C94
#define COLLISION_OBJECT_POS    0x34   /* x, y, z words used to place the effect */
#define COLLISION_EFFECT_KIND   0x14
#define OBJECT_FLAG_ACTIVE_BIT  2

typedef struct {
    u32 r1;   /* left in r1 by the handler, passed on to object_presentCollisionData */
    u32 r8;   /* left in r8 by the handler, passed on to object_presentCollisionData */
} ActionHandlerResult;

/* register form: indirect call through the action jump table; the handler's
 * r1 and r8 feed object_presentCollisionData, so both are read back. */
static ActionHandlerResult call_collision_action_handler(u32 handler, u32 action) {
    ActionHandlerResult result;
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    result.r1 = R1;
    result.r8 = R8;
    return result;
}

/* Process a collision event for a battle object (e.g. a panel bomb).
 * - If the battle is over: spawn an effect at the object and destroy it.
 * - If time is stopped: just re-present the collision data.
 * - If the collision reported flags: destroy the object.
 * - Otherwise run the per-action handler, then re-present the collision data. */
static void process_collision_event(u32 savedR4, u32 obj, u32 r7, u32 r8) {
    call_object_removeCollisionData_battle_processCollisionEvent_80C5C40(savedR4, obj, r7);
    call_object_spawnCollisionEffect_battle_processCollisionEvent_80C5C40(obj);

    bool spawnEffect = false;

    if (call_battle_isBattleOver_battle_processCollisionEvent_80C5C40().r0 != 0) {
        spawnEffect = true;
    } else {
        call_battle_isTimeStop_result_battle_processCollisionEvent_80C5C40 timeStop = call_battle_isTimeStop_battle_processCollisionEvent_80C5C40();
        if (!timeStop.z) {
            /* Time stop: keep the object, only refresh its collision data */
            call_object_presentCollisionData_battle_processCollisionEvent_80C5C40(timeStop.r1, obj, r8);
            return;
        }

        u32 collisionData = LD32(obj + oBattleObject_CollisionDataPtr);
        if (LD32(collisionData + oCollisionData_FlagsFromCollision) == 0) {
            u32 action = LD8(obj + oBattleObject_CurAction);
            u32 handler = LD32(COLLISION_ACTION_TABLE + action);
            ActionHandlerResult res = call_collision_action_handler(handler, action);
            call_object_presentCollisionData_battle_processCollisionEvent_80C5C40(res.r1, obj, res.r8);
            return;
        }
    }

    /* Destroy the object (with a burst effect if the battle ended) */
    if (spawnEffect) {
        u32 pos = obj + COLLISION_OBJECT_POS;
        call_spawn_t1_0x0_EffectObject_battle_processCollisionEvent_80C5C40(LD32(pos), LD32(pos + 4), LD32(pos + 8),
                                       COLLISION_EFFECT_KIND);
    }
    ST8(obj + oObjectHeader_Flags,
        LD8(obj + oObjectHeader_Flags) & ~OBJECT_FLAG_ACTIVE_BIT);
    call_object_clearCollisionRegion_battle_processCollisionEvent_80C5C40(obj);
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
}

/* battle_processCollisionEvent_80C5C40(r5 = battle object, r4/r7/r8 passed through to callees);
 * r4 is saved and restored as the original's push/pop does. */
Next battle_processCollisionEvent_80C5C40(void) {
    u32 savedR4 = R4;
    process_collision_event(savedR4, R5, R7, R8);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBombPanelBomb_80C5C9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_updateBombPanelBomb_80C5C9C;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_updateBombPanelBomb_80C5C9C call_object_getFrontDirection_battleObject_updateBombPanelBomb_80C5C9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_updateBombPanelBomb_80C5C9C){ R0 };
}

typedef struct { u32 r0, r1, r5; } call_convertBattleObjectXYToPanelXY_800E24C_result;
/* register form: generated wrapper: convertBattleObjectXYToPanelXY_800E24C has no typed C interface yet */
static inline call_convertBattleObjectXYToPanelXY_800E24C_result call_convertBattleObjectXYToPanelXY_800E24C(u32 r5) {
    R5 = r5;
    GUEST_CALL(convertBattleObjectXYToPanelXY_800E24C);
    return (call_convertBattleObjectXYToPanelXY_800E24C_result){ R0, R1, R5 };
}

typedef struct { u32 r0; bool c, v; } call_object_isValidPanel_result;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result call_object_isValidPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_isCurrentPanelSolid_result_battleObject_updateBombPanelBomb_80C5C9C;
/* register form: generated wrapper: object_isCurrentPanelSolid has no typed C interface yet */
static inline call_object_isCurrentPanelSolid_result_battleObject_updateBombPanelBomb_80C5C9C call_object_isCurrentPanelSolid_battleObject_updateBombPanelBomb_80C5C9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_isCurrentPanelSolid);
    return (call_object_isCurrentPanelSolid_result_battleObject_updateBombPanelBomb_80C5C9C){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8; } call_sub_801BD3C_result_battleObject_updateBombPanelBomb_80C5C9C;
/* register form: generated wrapper: battleObject_spawnPanelEffects_801BD3C has no typed C interface yet */
static inline call_sub_801BD3C_result_battleObject_updateBombPanelBomb_80C5C9C call_sub_801BD3C_battleObject_updateBombPanelBomb_80C5C9C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R7 = r7;
    GUEST_CALL(battleObject_spawnPanelEffects_801BD3C);
    return (call_sub_801BD3C_result_battleObject_updateBombPanelBomb_80C5C9C){ R1, R2, R3, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_battleObject_updateBombPanelBomb_80C5C9C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_updateBombPanelBomb_80C5C9C call_PlaySoundEffect_battleObject_updateBombPanelBomb_80C5C9C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_updateBombPanelBomb_80C5C9C){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_spawn_t1_0x0_EffectObject_result_battleObject_updateBombPanelBomb_80C5C9C;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_updateBombPanelBomb_80C5C9C call_spawn_t1_0x0_EffectObject_battleObject_updateBombPanelBomb_80C5C9C(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_updateBombPanelBomb_80C5C9C){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion_battleObject_updateBombPanelBomb_80C5C9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

/* Bomb on a panel: each frame it advances along its arc. When the timer runs out
 * it lands on the panel beneath it. If that panel is solid it hits the panel;
 * otherwise it spawns a landing effect and is destroyed. Returns the final r1. */

#define BOMB_POS_OFF   0x34   /* position words: x, y, z */
#define BOMB_STEP_OFF  0x40   /* per-frame step words: x, y, z */

static void bomb_clearFlag2(u32 obj) {
    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) & ~2u);
}

/* Remove the bomb: clear its collision region, mark it destroyed, clear flag 2. */
static void bomb_finish(u32 obj) {
    call_object_clearCollisionRegion_battleObject_updateBombPanelBomb_80C5C9C(obj);
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    bomb_clearFlag2(obj);
}

/* Solid panel: apply the bomb's hit to the panel and play the hit sound.
 * Returns the sound routine's r1. */
static u32 bomb_hitPanel(u32 obj) {
    u32 param = LD8(obj + oBattleObject_Param1);
    u32 region = LD8(A_dword_80C5D7C + param);
    u32 collision = LD32(obj + oBattleObject_CollisionDataPtr);
    ST8(collision + oCollisionData_Region, region);

    u32 hitParam = LD8(A_dword_80C5D80 + param);
    u32 panelX = LD8(collision + oCollisionData_PanelX);
    u32 panelY = LD8(collision + oCollisionData_PanelY);
    u32 alliance = LD8(obj + oBattleObject_Alliance);

    call_sub_801BD3C_result_battleObject_updateBombPanelBomb_80C5C9C hit =
        call_sub_801BD3C_battleObject_updateBombPanelBomb_80C5C9C(panelX, panelY, hitParam, region, alliance, 0);
    call_PlaySoundEffect_result_battleObject_updateBombPanelBomb_80C5C9C sound = call_PlaySoundEffect_battleObject_updateBombPanelBomb_80C5C9C(SOUND_HIT_BOMB_1, hit.r2);

    ST8(obj + oBattleObject_CurAction, 4);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    return sound.r1;
}

static u32 update_bombPanelBomb(u32 obj) {
    u32 x, y, z, vx, vy, vz, zStep, timerLeft;

    /* First frame: launch velocity depends on the facing direction; start the timer. */
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        u32 facing = call_object_getFrontDirection_battleObject_updateBombPanelBomb_80C5C9C(obj).r0;
        u32 table = A_byte_80C5D58;
        ST32(obj + BOMB_STEP_OFF, LD32(table) * facing);
        ST32(obj + BOMB_STEP_OFF + 4, LD32(table + 4));
        ST32(obj + BOMB_STEP_OFF + 8, LD32(table + 8));
        ST16(obj + oBattleObject_Timer, 0x28);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    /* Advance the position by the step words. The Z velocity is kept for later use. */
    x = LD32(obj + BOMB_POS_OFF);
    y = LD32(obj + BOMB_POS_OFF + 4);
    z = LD32(obj + BOMB_POS_OFF + 8);
    vx = LD32(obj + BOMB_STEP_OFF);
    vy = LD32(obj + BOMB_STEP_OFF + 4);
    vz = LD32(obj + BOMB_STEP_OFF + 8);
    zStep = vz + vy;
    ST32(obj + BOMB_POS_OFF, x + vx);
    ST32(obj + BOMB_POS_OFF + 4, y);
    ST32(obj + BOMB_POS_OFF + 8, z + zStep);
    ST32(obj + oBattleObject_ZVelocity, zStep);

    /* Count down; keep flying until the timer reaches zero. */
    timerLeft = (u32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timerLeft);
    if (timerLeft != 0)
        return y;

    /* Landing: clear flag 2 and convert the position to a panel. */
    bomb_clearFlag2(obj);
    {
        call_convertBattleObjectXYToPanelXY_800E24C_result landing =
            call_convertBattleObjectXYToPanelXY_800E24C(obj);
        u32 panelX = landing.r0;
        u32 panelY = landing.r1;
        u32 collision;

        ST8(obj + oBattleObject_PanelX, panelX);
        ST8(obj + oBattleObject_PanelY, panelY);
        collision = LD32(obj + oBattleObject_CollisionDataPtr);
        ST8(collision + oCollisionData_PanelX, panelX);
        ST8(collision + oCollisionData_PanelY, panelY);

        /* Off the grid: just remove the bomb. */
        if (call_object_isValidPanel(panelX, panelY).r0 == 0) {
            bomb_finish(obj);
            return panelY;
        }
    }

    /* Solid panel: hit it. */
    if (call_object_isCurrentPanelSolid_battleObject_updateBombPanelBomb_80C5C9C(obj).r0 != 0)
        return bomb_hitPanel(obj);

    /* Open panel: spawn a landing effect at the bomb's position, then remove it. */
    x = LD32(obj + BOMB_POS_OFF);
    y = LD32(obj + BOMB_POS_OFF + 4);
    z = LD32(obj + BOMB_POS_OFF + 8);
    call_spawn_t1_0x0_EffectObject_battleObject_updateBombPanelBomb_80C5C9C(x, y, z, 1);
    bomb_finish(obj);
    return x;
}

Next battleObject_updateBombPanelBomb_80C5C9C(void) {
    /* register form: the wrapped calls leave r4, r6 and r7 holding their own values.
     * The original pops the entry values of r4, r6 and r7 back before returning,
     * so restore them here. */
    u32 entryR4 = R4;
    u32 entryR6 = R6;
    u32 entryR7 = R7;
    R1 = update_bombPanelBomb(R5);
    R4 = entryR4;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── sub_80C5D84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_object_clearCollisionRegion_result_sub_80C5D84;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_sub_80C5D84 call_object_clearCollisionRegion_sub_80C5D84(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_sub_80C5D84){ R1 };
}

typedef struct { u32 r1, r5; } call_object_spawnType3PanelHit_result;
/* register form: generated wrapper: object_spawnType3PanelHit has no typed C interface yet */
static inline call_object_spawnType3PanelHit_result call_object_spawnType3PanelHit(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(object_spawnType3PanelHit);
    return (call_object_spawnType3PanelHit_result){ R1, R5 };
}

typedef struct { u32 r1, r5; } call_object_spawnType17PanelHit_result;
/* register form: generated wrapper: object_spawnType17PanelHit has no typed C interface yet */
static inline call_object_spawnType17PanelHit_result call_object_spawnType17PanelHit(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(object_spawnType17PanelHit);
    return (call_object_spawnType17PanelHit_result){ R1, R5 };
}

/* Result of sub_80C5D84: the r1 and r5 values the original leaves behind. */
typedef struct {
    u32 r1;
    u32 r5;
} PanelHitResult;

/* Clears the object's collision region, then for Param1 == 1 or 2 spawns the
 * matching panel hit, and finally marks the object as destroyed. Any other
 * Param1 only clears the collision region. */
static PanelHitResult destroy_panel_hit_object(u32 entry_r4, u32 object) {
    PanelHitResult result;
    call_object_clearCollisionRegion_result_sub_80C5D84 cleared = call_object_clearCollisionRegion_sub_80C5D84(object);
    u32 r1 = cleared.r1;
    u32 r5 = object;
    u32 param1 = LD8(object + oBattleObject_Param1);

    if (param1 == 1) {
        u32 panel_x = LD8(object + oBattleObject_PanelX);
        u32 panel_y = LD8(object + oBattleObject_PanelY);
        u32 element = LD8(object + oBattleObject_Element);
        u32 disabler = LD32(object + oBattleObject_DamageAndStaminaDamageCounterDisabler);
        call_object_spawnType3PanelHit_result hit =
            call_object_spawnType3PanelHit(panel_x, panel_y, element, 0, (0x3C << 8), object, disabler);
        r1 = hit.r1;
        r5 = hit.r5;
    } else if (param1 == 2) {
        u32 panel_x = LD8(object + oBattleObject_PanelX);
        u32 panel_y = LD8(object + oBattleObject_PanelY);
        u32 element = LD8(object + oBattleObject_Element);
        u32 disabler = LD32(object + oBattleObject_DamageAndStaminaDamageCounterDisabler);
        call_object_spawnType17PanelHit_result hit =
            call_object_spawnType17PanelHit(panel_x, panel_y, element, 0, entry_r4, object, disabler);
        r1 = hit.r1;
        r5 = hit.r5;
    }

    /* The store uses r5 as it stands after any spawn call. */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);

    result.r1 = r1;
    result.r5 = r5;
    return result;
}

/* sub_80C5D84(r4 = entry r4, r5 = battle object) -> r1, r5 */
Next sub_80C5D84(void) {
    PanelHitResult res = destroy_panel_hit_object(R4, R5);
    R1 = res.r1;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType3_result_battle_spawnLinkedObject;
/* register form: generated wrapper: object_spawnType3 has no typed C interface yet */
static inline call_object_spawnType3_result_battle_spawnLinkedObject call_object_spawnType3_battle_spawnLinkedObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType3);
    return (call_object_spawnType3_result_battle_spawnLinkedObject){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Spawn a child object (type 8) and link it back to the caller's object.
 * `related` is the caller's object (r5 on entry), `damage_disabler` is r6.
 * The spawned object's pointer is only used here; r5 is restored to `related`. */
static u32 spawn_linked_object_battle_spawnLinkedObject(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                               u32 related, u32 damage_disabler) {
    u32 spawned = call_object_spawnType3_battle_spawnLinkedObject(8, arg1, arg2, arg3, arg4).r5;

    if (spawned != 0) {
        ST8(spawned + oBattleObject_Element, 0);
        ST16(spawned + oBattleObject_AllianceAndDirectionFlip,
             LD16(related + oBattleObject_AllianceAndDirectionFlip));
        ST32(spawned + oBattleObject_DamageAndStaminaDamageCounterDisabler, damage_disabler);
        ST32(spawned + oBattleObject_RelatedObject1Ptr, related);
    }
    return related;
}

/* battle_spawnLinkedObject (080C5DBC): r1-r4 are passed to object_spawnType3,
 * r5 is the object to link to, r6 is the damage/stamina disabler value.
 * Outputs: r3 is left by the spawn call; r5 is restored to its entry value. */
Next battle_spawnLinkedObject(void) {
    R5 = spawn_linked_object_battle_spawnLinkedObject(R1, R2, R3, R4, R5, R6);
    RETURN_TO_CALLER();
}

/* ── t3_0x9_80C5DDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result_t3_0x9_80C5DDC;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_t3_0x9_80C5DDC call_object_updateSprite_t3_0x9_80C5DDC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_t3_0x9_80C5DDC){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* t3_0x9_80C5DDC: per-state update for the battle object whose pointer is in r5.
 *
 * The object's CurState indexes the jump table at off_80C5DF4
 *   (0 -> battleObject_placeOnPanelAndSetupCollision_80C5E00, 1 -> sub_80C5E44, 2 -> object_genericDestroy),
 * the selected handler is invoked exactly as the original's
 * `mov lr, pc; bx r1` sequence does -- r0 = CurState, r1 = the handler's own
 * entry address, every other register passing through untouched -- and then
 * object_updateSprite refreshes the object's sprite.
 *
 * Outputs r8/r9/r10/r11/r12 are whatever the handler and object_updateSprite
 * leave in the guest register file; the adapter never touches them, so they
 * end exactly as the original leaves them.
 */

/* Invoke one state handler through its jump-table address.
 * register form: the call goes through a table address (the original's
 * `mov lr, pc; bx r1`), so the handler's results exist only in the live
 * guest registers; the object pointer it leaves in r5 is returned from
 * there, since object_updateSprite must run on that (possibly updated)
 * pointer afterwards. */
static u32 call_state_handler(u32 handler, u32 state) {
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Typed body: dispatch the object's current state, then update its sprite.
 * Returns the object pointer object_updateSprite leaves in r5. */
static u32 t3_object_stateUpdate(u32 r5) {
    u32 state   = LD8(r5 + oBattleObject_CurState);
    u32 handler = LD32(A_off_80C5DF4 + state);   /* off_80C5DF4: the table the literal pool points at */

    r5 = call_state_handler(handler, state);
    return call_object_updateSprite_t3_0x9_80C5DDC(r5).r5;
}

Next t3_0x9_80C5DDC(void) {
    R5 = t3_object_stateUpdate(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_placeOnPanelAndSetupCollision_80C5E00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r0, r4; } call_object_createCollisionData_result;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result call_object_createCollisionData(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result){ R0, R4 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_sub_80C5E00;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_sub_80C5E00 call_object_freeMemory_sub_80C5E00(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_sub_80C5E00){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r4, r6, r7; } call_object_setupCollisionData_result;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result call_object_setupCollisionData(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result){ R1, R2, R4, R6, R7 };
}

typedef struct { u32 r3; } call_object_setCollisionHitEffect_result;
/* register form: generated wrapper: object_setCollisionHitEffect has no typed C interface yet */
static inline call_object_setCollisionHitEffect_result call_object_setCollisionHitEffect(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionHitEffect);
    return (call_object_setCollisionHitEffect_result){ R3 };
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result_sub_80C5E00;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_sub_80C5E00 call_object_clearCollisionRegion_sub_80C5E00(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_sub_80C5E00){ R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r8; bool c, v; } call_object_presentCollisionData_result_sub_80C5E00;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_sub_80C5E00 call_object_presentCollisionData_sub_80C5E00(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_sub_80C5E00){ R1, R2, R3, R4, R5, R6, R8, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Map the object's Param3 to the mode passed to object_setupCollisionData:
 * 0 -> 3, 1 -> 1, anything else -> 0. */
static u32 collision_mode_from_param3(u8 param3) {
    if (param3 == 0)
        return 3;
    if (param3 == 1)
        return 1;
    return 0;
}

/* Rebuild the object's collision for this update. If no collision data can be
 * created, free the object's memory and stop. Otherwise set up the data, present
 * it, and move the object to its update state. */
static void rebuild_object_collision(u32 obj, u32 arg8) {
    call_object_setCoordinatesFromPanels(obj);

    ST16(obj + oBattleObject_Timer, LD8(obj + oBattleObject_Param2));

    call_object_createCollisionData_result created = call_object_createCollisionData(obj);
    if (created.r0 == 0) {
        call_object_freeMemory_sub_80C5E00(obj);
        return;
    }

    u32 mode = collision_mode_from_param3(LD8(obj + oBattleObject_Param3));
    call_object_setupCollisionData(created.r0, 10, 5, mode, obj);
    call_object_setCollisionHitEffect(0, obj);

    u32 region = call_object_clearCollisionRegion_sub_80C5E00(obj).r1;
    u32 presentedObj = call_object_presentCollisionData_sub_80C5E00(region, obj, arg8).r5;
    ST32(presentedObj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
}

/* battleObject_placeOnPanelAndSetupCollision_80C5E00(r5 = object, r8 = arg8) */
Next battleObject_placeOnPanelAndSetupCollision_80C5E00(void) {
    rebuild_object_collision(R5, R8);
    RETURN_TO_CALLER();
}

/* ── sub_80C5E44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result_sub_80C5E44;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_sub_80C5E44 call_object_removeCollisionData_sub_80C5E44(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_sub_80C5E44){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_object_spawnCollisionEffect_result_sub_80C5E44;
/* register form: generated wrapper: object_spawnCollisionEffect has no typed C interface yet */
static inline call_object_spawnCollisionEffect_result_sub_80C5E44 call_object_spawnCollisionEffect_sub_80C5E44(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_spawnCollisionEffect);
    return (call_object_spawnCollisionEffect_result_sub_80C5E44){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_sub_80C5E44;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_sub_80C5E44 call_battle_isBattleOver_sub_80C5E44(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_sub_80C5E44){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r8; bool z, n, c, v; } call_object_presentCollisionData_result_sub_80C5E44;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_sub_80C5E44 call_object_presentCollisionData_sub_80C5E44(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_sub_80C5E44){ R0, R1, R2, R3, R5, R6, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result_sub_80C5E44;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_sub_80C5E44 call_object_clearCollisionRegion_sub_80C5E44(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_sub_80C5E44){ R1 };
}

/* Collision step for a battle object: drop old collision data, spawn the hit
 * effect, then either tear the object down (battle over) or run its current
 * action handler and present the collision data. */

/* Registers the callers of sub_80C5E44 rely on after it returns. */
typedef struct {
    u32 obj;   /* r5 on exit: battle object pointer */
    u32 arg8;  /* r8 on exit */
} CollisionRegs;

/* Registers left by the action handler, which the following presentation call uses. */
typedef struct {
    u32 presentArg1;  /* r1 after the handler returns */
    u32 obj;          /* r5 after the handler returns */
    u32 arg8;         /* r8 after the handler returns */
} HandlerRegs;

/* register form: the handler is reached through a code address read from the
 * action table, so the call is made with r0 = action index and r1 = handler
 * address. r5 and r8 are set for the handler, and its r1, r5 and r8 are read back
 * because the caller passes them on. */
static HandlerRegs call_action_handler_sub_80C5E44(u32 action, u32 handler, u32 obj, u32 arg8) {
    R0 = action;
    R1 = handler;
    R5 = obj;
    R8 = arg8;
    GUEST_CALL_ADDR(handler);
    return (HandlerRegs){ R1, R5, R8 };
}

static CollisionRegs resolve_battle_object_collision(u32 removeArg4, u32 obj,
                                                     u32 removeArg7, u32 arg8) {
    CollisionRegs out;
    u8 flags;
    bool battleOver;

    /* Drop the old collision data and spawn the hit effect. Both may change r5. */
    obj = call_object_removeCollisionData_sub_80C5E44(removeArg4, obj, removeArg7).r5;
    obj = call_object_spawnCollisionEffect_sub_80C5E44(obj).r5;

    /* Only a battle object without the 0x10 flag is checked for the battle ending. */
    flags = LD8(obj + oObjectHeader_Flags);
    battleOver = (flags & 0x10) == 0 && call_battle_isBattleOver_sub_80C5E44().r0 != 0;

    if (battleOver) {
        /* Clear the collision region and switch the object to the destroy state. */
        call_object_clearCollisionRegion_sub_80C5E44(obj);
        ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
        out.obj = obj;
        out.arg8 = arg8;
        return out;
    }

    /* Otherwise run the current action handler from the table, then present the collision data. */
    {
        u32 action = LD8(obj + oBattleObject_CurAction);
        u32 handler = LD32(A_off_80C5E7C + action);
        HandlerRegs h = call_action_handler_sub_80C5E44(action, handler, obj, arg8);
        call_object_presentCollisionData_result_sub_80C5E44 presented =
            call_object_presentCollisionData_sub_80C5E44(h.presentArg1, h.obj, h.arg8);
        out.obj = presented.r5;
        out.arg8 = presented.r8;
    }
    return out;
}

Next sub_80C5E44(void) {
    CollisionRegs out = resolve_battle_object_collision(R4, R5, R7, R8);
    R5 = out.obj;
    R8 = out.arg8;
    RETURN_TO_CALLER();
}

/* ── battleObject_panelBreakEffectTimer_80C5E84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_object_highlightPanel_result;
/* register form: generated wrapper: object_highlightPanel has no typed C interface yet */
static inline call_object_highlightPanel_result call_object_highlightPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_highlightPanel);
    return (call_object_highlightPanel_result){ R1, R2, R3 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_object_getPanelParameters_result;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result call_object_getPanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80C5E84;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80C5E84 call_sprite_load_sub_80C5E84(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sub_80C5E84){ R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sub_80C5E84(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_80C5E84(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_sprite_loadAnimationData_result_sub_80C5E84;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80C5E84 call_sprite_loadAnimationData_sub_80C5E84(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80C5E84){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_sub_80C5E84;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_sub_80C5E84 call_object_getFlip_sub_80C5E84(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_sub_80C5E84){ R0 };
}

typedef struct { u32 r2, r3; bool c, v; } call_sprite_setFlip_result_sub_80C5E84;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_sub_80C5E84 call_sprite_setFlip_sub_80C5E84(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_sub_80C5E84){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result call_object_setCollisionRegion(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result){ R1 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7, r10; } call_sub_8109794_result;
/* register form: generated wrapper: object_crackPanelIfAllowed_8109794 has no typed C interface yet */
static inline call_sub_8109794_result call_sub_8109794(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_crackPanelIfAllowed_8109794);
    return (call_sub_8109794_result){ R1, R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_80C5E84;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80C5E84 call_PlaySoundEffect_sub_80C5E84(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80C5E84){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result call_object_clearCollisionRegion(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result){ R1 };
}

/* battleObject_panelBreakEffectTimer_80C5E84: per-frame handler for the "highlight → teleport" battle-object action.
 * While the timer's bit 2 is clear it repaints the panel highlight; once the timer
 * expires it either swaps to a teleport sprite (success) or aborts (destroy).
 * Returns the final value of R1 (output). R5/R10 are preserved by the callees. */
static u32 battle_highlight_teleport(u32 obj) {
    u32 r1;

    /* --- Highlight phase (every frame while timer bit 2 is clear) --- */
    u16 timer = LD16(obj + oBattleObject_Timer);
    r1 = 4;
    if ((timer & 4) == 0) {
        u32 px = LD8(obj + oBattleObject_PanelX);
        u32 py = LD8(obj + oBattleObject_PanelY);
        r1 = call_object_highlightPanel(px, py).r1;
    }

    /* --- Tick timer; return early if it hasn't expired yet --- */
    timer = LD16(obj + oBattleObject_Timer);
    u16 new_timer = (u16)(timer - 1);
    ST16(obj + oBattleObject_Timer, new_timer);
    if ((s32)(timer - 1) > 0)
        return r1;

    /* --- Timer expired: check whether the destination panel is still valid --- */
    if (LD8(obj + oBattleObject_Param4) != 0) {
        u32 px = LD8(obj + oBattleObject_PanelX);
        u32 py = LD8(obj + oBattleObject_PanelY);
        call_object_getPanelParameters_result params =
            call_object_getPanelParameters(px, py);
        r1 = 0x10;
        if ((params.r0 & 0x10) == 0) {
            /* Destination invalid – cancel: clear collision, mark for destruction */
            r1 = call_object_clearCollisionRegion(obj).r1;
            ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized,
                 CUR_STATE_DESTROY);
            return r1;
        }
    }

    /* --- Success path: teleport complete, swap sprite --- */
    r1 = 0x10;
    call_sprite_load_sub_80C5E84(0x80, 0x10, 0x26, obj);
    call_sprite_noShadow_sub_80C5E84(obj);

    /* Set "sprite-visible" flag bit 1 */
    ST8(obj, LD8(obj) | 2);
    ST8(obj + oBattleObject_CurAnim, 0);
    ST8(obj + oBattleObject_CurAnimCopy, 0);

    call_sprite_setAnimation_sub_80C5E84(0, obj);
    call_sprite_loadAnimationData_sub_80C5E84(obj);

    call_object_getFlip_result_sub_80C5E84 flip = call_object_getFlip_sub_80C5E84(obj);
    call_sprite_setFlip_result_sub_80C5E84 setflip = call_sprite_setFlip_sub_80C5E84(flip.r0, obj);

    r1 = call_object_setCollisionRegion(1, obj).r1;

    /* If Param1 is set, update the panel the object is linked to */
    u32 sound_r2 = setflip.r2;
    if (LD8(obj + oBattleObject_Param1) != 0) {
        u32 px = LD8(obj + oBattleObject_PanelX);
        u32 py = LD8(obj + oBattleObject_PanelY);
        call_sub_8109794_result moved = call_sub_8109794(px, py);
        r1 = moved.r1;
        sound_r2 = moved.r2;
    }

    /* Play the teleport sound effect */
    r1 = call_PlaySoundEffect_sub_80C5E84(0xB9, sound_r2).r1;

    ST8(obj + oBattleObject_CurAction, 4);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    return r1;
}

/* battleObject_panelBreakEffectTimer_80C5E84(r5 = battle object pointer) -> r1 */
Next battleObject_panelBreakEffectTimer_80C5E84(void) {
    R1 = battle_highlight_teleport(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_waitForFrameEndThenDestroy_80C5F0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion_sub_80C5F0C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result call_sprite_getFrameParameters(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit 7 of the frame parameters from sprite_getFrameParameters. When set, the object enters the destroy state. */
#define FRAME_PARAM_DESTROY_MASK 0x80

/* Clears the object's collision region once, on its first update. Ends the object
 * when its current sprite frame has the destroy bit set.
 * Returns the mask used for that test (the original leaves r1 = 0x80). */
static u32 update_object_phase(u32 object) {
    if (LD8(object + oBattleObject_CurPhase) == 0) {
        ST8(object + oBattleObject_CurPhase, 1);
        call_object_clearCollisionRegion_sub_80C5F0C(object);
    }

    call_sprite_getFrameParameters_result frame = call_sprite_getFrameParameters(object);
    if (frame.r0 & FRAME_PARAM_DESTROY_MASK)
        ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);

    return FRAME_PARAM_DESTROY_MASK;
}

/* battleObject_waitForFrameEndThenDestroy_80C5F0C(r5 = object) -> r1 */
Next battleObject_waitForFrameEndThenDestroy_80C5F0C(void) {
    R1 = update_object_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAttackAtPanel_80C5F2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType3_result;
/* register form: generated wrapper: object_spawnType3 has no typed C interface yet */
static inline call_object_spawnType3_result call_object_spawnType3(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType3);
    return (call_object_spawnType3_result){ R4, R5, R6, R7 };
}

typedef struct {
    u32 object;   /* spawned object, or 0 if no slot was free */
    u32 panelX;
    u32 panelY;
    u32 r3;       /* parent's alliance/flip if spawned, else the element */
    u32 parent;
} SpawnAttackResult;

/* Spawn type-3 object #9 on a panel with the given element and damage,
 * facing the same way and on the same side as the parent object. */
static SpawnAttackResult spawn_type3_object_9(u32 panelX, u32 panelY, u32 element,
                                              u32 spawnArg3, u32 spawnArg4, u32 parent) {
    call_object_spawnType3_result spawned =
        call_object_spawnType3(9, panelY, element, spawnArg3, spawnArg4);
    SpawnAttackResult result = { spawned.r5, panelX, panelY, element, parent };

    /* the damage word is passed in r6, read after the spawn call */
    u32 damage = spawned.r6;

    if (result.object != 0) {
        ST8(result.object + oBattleObject_PanelX, panelX);
        ST8(result.object + oBattleObject_PanelY, panelY);
        ST8(result.object + oBattleObject_Element, element);
        ST32(result.object + oBattleObject_DamageAndStaminaDamageCounterDisabler, damage);
        result.r3 = LD16(parent + oBattleObject_AllianceAndDirectionFlip);
        ST16(result.object + oBattleObject_AllianceAndDirectionFlip, result.r3);
    }
    return result;
}

/* battleObject_spawnAttackAtPanel_80C5F2C(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn args,
 *             r5 = parent object, r6 = damage) -> r0 = object, r1-r3, r5, c, v */
Next battleObject_spawnAttackAtPanel_80C5F2C(void) {
    SpawnAttackResult result = spawn_type3_object_9(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.panelX;
    R2 = result.panelY;
    R3 = result.r3;
    R5 = result.parent;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnSummonWithFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5, r6, r7; } call_sub_80C5F2C_result;
/* register form: generated wrapper: battleObject_spawnAttackAtPanel_80C5F2C has no typed C interface yet */
static inline call_sub_80C5F2C_result call_sub_80C5F2C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_spawnAttackAtPanel_80C5F2C);
    return (call_sub_80C5F2C_result){ R0, R2, R3, R5, R6, R7 };
}

/* Object header flag bit that marks a summon spawned through this entry point. */
#define SUMMON_SPAWN_FLAG 0x10

/* Spawn a summon object through battleObject_spawnAttackAtPanel_80C5F2C and, if one was created, set its
 * extra header flag. The arguments are passed straight on to the spawner. */
static void spawn_summon_with_flag(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    u32 summon = call_sub_80C5F2C(r0, r1, r2, r3, r4, r5, r6).r0;

    if (summon != 0) {
        u8 flags = LD8(summon + oObjectHeader_Flags);
        ST8(summon + oObjectHeader_Flags, flags | SUMMON_SPAWN_FLAG);
    }
}

/* battleObject_spawnSummonWithFlag(r0-r6 = spawn arguments) -> r5, as left by battleObject_spawnAttackAtPanel_80C5F2C */
Next battleObject_spawnSummonWithFlag(void) {
    spawn_summon_with_flag(R0, R1, R2, R3, R4, R5, R6);
    RETURN_TO_CALLER();
}

/* ── t3_0xb_80C60A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result_t3_0xb_80C60A8;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_t3_0xb_80C60A8 call_object_updateSprite_t3_0xb_80C60A8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_t3_0xb_80C60A8){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-state handler table for this battle object type (off_80C60C0):
 * indexed by the raw CurState byte exactly as the original does
 * (ldr r1, [table, state]), giving battleObject_initTrainArrowVariant_80C60CC / trainArrow_80C619C /
 * object_genericDestroy. */

/* The original dispatches the handler with "mov lr, pc; bx r1", entering it
 * with r0 = current state, r1 = handler address and r5 = object pointer.
 * No wrapper covers this call, so it goes through a code-address helper. */
static void call_object_state_handler_t3_0xb_80C60A8(u32 handler, u32 state, u32 object) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    R5 = object; /* handlers receive the object pointer in r5 */
    GUEST_CALL_ADDR(handler);
}

/* Run the object's current-state handler, then refresh its sprite. */
static void object_run_state_handler_and_update_sprite(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80C60C0 + state);

    call_object_state_handler_t3_0xb_80C60A8(handler, state, object);
    call_object_updateSprite_t3_0xb_80C60A8(object);
}

/* t3_0xb_80C60A8: state handler dispatch + sprite update for the object in r5.
 * r5/r8-r12 end as the original leaves them: r5 comes back from the calls,
 * the others are never touched, so the adapter writes nothing itself. */
Next t3_0xb_80C60A8(void) {
    object_run_state_handler_and_update_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initTrainArrowVariant_80C60CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initTrainArrowVariant_80C60CC call_sprite_load_battleObject_initTrainArrowVariant_80C60CC(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initTrainArrowVariant_80C60CC){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initTrainArrowVariant_80C60CC call_sprite_loadAnimationData_battleObject_initTrainArrowVariant_80C60CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initTrainArrowVariant_80C60CC){ R2, R4, R5 };
}

typedef struct { u32 r3; } call_sprite_hasShadow_result;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result call_sprite_hasShadow_battleObject_initTrainArrowVariant_80C60CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result){ R3 };
}

typedef struct { u32 r3; } call_sprite_noShadow_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battleObject_initTrainArrowVariant_80C60CC call_sprite_noShadow_battleObject_initTrainArrowVariant_80C60CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battleObject_initTrainArrowVariant_80C60CC){ R3 };
}

/* register form: generated wrapper: sub_8002EAC has no typed C interface yet */
static inline void call_sub_8002EAC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8002EAC);
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_initTrainArrowVariant_80C60CC call_object_getFlip_battleObject_initTrainArrowVariant_80C60CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_initTrainArrowVariant_80C60CC){ R0 };
}

typedef struct { u32 r1, r2; } call_sprite_setFlip_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_initTrainArrowVariant_80C60CC call_sprite_setFlip_battleObject_initTrainArrowVariant_80C60CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_initTrainArrowVariant_80C60CC){ R1, R2 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battleObject_initTrainArrowVariant_80C60CC call_sprite_setPalette_battleObject_initTrainArrowVariant_80C60CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battleObject_initTrainArrowVariant_80C60CC){ R3 };
}

typedef struct { u32 r2, r3, r5, r6; } call_object_setPanelsFromCoordinates_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_initTrainArrowVariant_80C60CC call_object_setPanelsFromCoordinates_battleObject_initTrainArrowVariant_80C60CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_initTrainArrowVariant_80C60CC){ R2, R3, R5, R6 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_initTrainArrowVariant_80C60CC call_object_getFrontDirection_battleObject_initTrainArrowVariant_80C60CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_initTrainArrowVariant_80C60CC){ R0 };
}

typedef struct { u32 r0, r4; } call_object_createCollisionData_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result_battleObject_initTrainArrowVariant_80C60CC call_object_createCollisionData_battleObject_initTrainArrowVariant_80C60CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result_battleObject_initTrainArrowVariant_80C60CC){ R0, R4 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battleObject_initTrainArrowVariant_80C60CC call_object_freeMemory_battleObject_initTrainArrowVariant_80C60CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battleObject_initTrainArrowVariant_80C60CC){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r4, r6, r7; } call_object_setupCollisionData_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result_battleObject_initTrainArrowVariant_80C60CC call_object_setupCollisionData_battleObject_initTrainArrowVariant_80C60CC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result_battleObject_initTrainArrowVariant_80C60CC){ R1, R2, R4, R6, R7 };
}

typedef struct { u32 r3; } call_object_setCollisionHitEffect_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: object_setCollisionHitEffect has no typed C interface yet */
static inline call_object_setCollisionHitEffect_result_battleObject_initTrainArrowVariant_80C60CC call_object_setCollisionHitEffect_battleObject_initTrainArrowVariant_80C60CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionHitEffect);
    return (call_object_setCollisionHitEffect_result_battleObject_initTrainArrowVariant_80C60CC){ R3 };
}

typedef struct { u32 r3; } call_object_setCollisionStatusEffect1_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: object_setCollisionStatusEffect1 has no typed C interface yet */
static inline call_object_setCollisionStatusEffect1_result_battleObject_initTrainArrowVariant_80C60CC call_object_setCollisionStatusEffect1_battleObject_initTrainArrowVariant_80C60CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionStatusEffect1);
    return (call_object_setCollisionStatusEffect1_result_battleObject_initTrainArrowVariant_80C60CC){ R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8; } call_object_presentCollisionData_result_battleObject_initTrainArrowVariant_80C60CC;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_battleObject_initTrainArrowVariant_80C60CC call_object_presentCollisionData_battleObject_initTrainArrowVariant_80C60CC(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_battleObject_initTrainArrowVariant_80C60CC){ R3, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r5, r8, r10; } call_trainArrow_80C619C_result;
/* register form: generated wrapper: trainArrow_80C619C has no typed C interface yet */
static inline call_trainArrow_80C619C_result call_trainArrow_80C619C(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(trainArrow_80C619C);
    return (call_trainArrow_80C619C_result){ R5, R8, R10 };
}

#define TRAIN_ARROW_ENTRY_SIZE     0x10
#define TRAIN_ARROW_CUSTOM_VARIANT 6           /* sprite and animation come from ExtraVars */
#define TRAIN_ARROW_RISING_Z_VEL   0xFFFEE000u

/* Field offsets within an entry of the variant table (byte_80C6038) */
enum {
    ARROW_COLLISION_ARG1  = 0x0,
    ARROW_COLLISION_ARG2  = 0x1,
    ARROW_COLLISION_ARG3  = 0x2,
    ARROW_ELEMENT         = 0x3,
    ARROW_HIT_EFFECT      = 0x4,
    ARROW_SPRITE_CATEGORY = 0x5,
    ARROW_SPRITE_INDEX    = 0x6,
    ARROW_ANIM            = 0x7,
    ARROW_EXTRA_VAR       = 0x8,
    ARROW_PARAM4          = 0x9,
    ARROW_HAS_SHADOW      = 0xA,
    ARROW_STATUS_EFFECT   = 0xB,
    ARROW_SPEED           = 0xC
};

/* Set up a newly spawned train arrow object (sprite, motion, collision) according to
 * the variant in Param1, then run its first update. */
static void init_train_arrow_variant(u32 obj, u32 r8) {
    u32 custom = LD32(obj + oBattleObject_ExtraVars);
    u32 variant = LD8(obj + oBattleObject_Param1);
    u32 entry = A_byte_80C6038 + variant * TRAIN_ARROW_ENTRY_SIZE;
    ST32(obj + oBattleObject_RelatedObject1Ptr, entry);

    /* sprite */
    u32 category = LD8(entry + ARROW_SPRITE_CATEGORY);
    u32 index = LD8(entry + ARROW_SPRITE_INDEX);
    if (variant == TRAIN_ARROW_CUSTOM_VARIANT) {
        category = (custom >> 16) & 0xFF;
        index = (custom >> 24) & 0xFF;
    }
    call_sprite_load_battleObject_initTrainArrowVariant_80C60CC(0x80, category, index, obj);
    call_sprite_loadAnimationData_battleObject_initTrainArrowVariant_80C60CC(obj);

    if (LD8(entry + ARROW_HAS_SHADOW) != 0)
        call_sprite_hasShadow_battleObject_initTrainArrowVariant_80C60CC(obj);
    else
        call_sprite_noShadow_battleObject_initTrainArrowVariant_80C60CC(obj);

    u32 anim = LD8(entry + ARROW_ANIM);
    if (variant == TRAIN_ARROW_CUSTOM_VARIANT)
        anim = (custom >> 4) & 0xF;
    ST8(obj + oBattleObject_CurAnim, anim);
    ST8(obj + oBattleObject_CurAnimCopy, 0xFF);
    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | 2);

    if (variant == TRAIN_ARROW_CUSTOM_VARIANT && (custom >> 24) == 0x23)
        call_sub_8002EAC(obj);
    else
        call_sprite_setFlip_battleObject_initTrainArrowVariant_80C60CC(call_object_getFlip_battleObject_initTrainArrowVariant_80C60CC(obj).r0, obj);
    call_sprite_setPalette_battleObject_initTrainArrowVariant_80C60CC(LD8(obj + oBattleObject_Param4), obj);

    /* stats and horizontal motion (towards the front) */
    ST8(obj + oBattleObject_Element, LD8(entry + ARROW_ELEMENT));
    ST8(obj + oBattleObject_Param4, LD8(entry + ARROW_PARAM4));
    call_object_setPanelsFromCoordinates_battleObject_initTrainArrowVariant_80C60CC(obj);
    u32 direction = call_object_getFrontDirection_battleObject_initTrainArrowVariant_80C60CC(obj).r0;
    ST32(obj + oBattleObject_XVelocity, direction * LD32(entry + ARROW_SPEED));
    ST32(obj + oBattleObject_ExtraVars + 4, LD8(entry + ARROW_EXTRA_VAR));

    /* collision; give up on the object if none can be allocated */
    u32 collision = call_object_createCollisionData_battleObject_initTrainArrowVariant_80C60CC(obj).r0;
    if (collision == 0) {
        call_object_freeMemory_battleObject_initTrainArrowVariant_80C60CC(obj);
        return;
    }
    u32 setup_r1 = call_object_setupCollisionData_battleObject_initTrainArrowVariant_80C60CC(collision,
                                                  LD8(entry + ARROW_COLLISION_ARG1),
                                                  LD8(entry + ARROW_COLLISION_ARG2),
                                                  LD8(entry + ARROW_COLLISION_ARG3),
                                                  obj).r1;
    call_object_setCollisionHitEffect_battleObject_initTrainArrowVariant_80C60CC(LD8(entry + ARROW_HIT_EFFECT), obj);
    u32 status_effect = LD8(entry + ARROW_STATUS_EFFECT);
    if (status_effect != 0)
        call_object_setCollisionStatusEffect1_battleObject_initTrainArrowVariant_80C60CC(status_effect, obj);
    u32 present_r8 = call_object_presentCollisionData_battleObject_initTrainArrowVariant_80C60CC(setup_r1, obj, r8).r8;

    u32 z_velocity = 0;
    if (LD8(obj + oBattleObject_Param3) != 0)
        z_velocity = TRAIN_ARROW_RISING_Z_VEL;
    ST32(obj + oBattleObject_ZVelocity, z_velocity);
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);

    call_trainArrow_80C619C(variant, obj, entry, present_r8);
}

/* battleObject_initTrainArrowVariant_80C60CC(r5 = battle object, r8) */
/* register form: the call wrappers load r4/r6/r7 for the callees, and the caller expects
 * them preserved (the original's push/pop), so they are saved and restored here. */
Next battleObject_initTrainArrowVariant_80C60CC(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    init_train_arrow_variant(R5, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_spawnLinkedType3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType3_result_object_spawnLinkedType3;
/* register form: generated wrapper: object_spawnType3 has no typed C interface yet */
static inline call_object_spawnType3_result_object_spawnLinkedType3 call_object_spawnType3_object_spawnLinkedType3(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType3);
    return (call_object_spawnType3_result_object_spawnLinkedType3){ R1, R2, R3, R4, R5, R6, R7 };
}

/* object_spawnLinkedType3: 080C6248-080C6264 THUMB, bn6f asm31.s:32396
 * Spawns object type 0xB and, if the spawn succeeded, links it to the caller's
 * object (owner): copies the owner's alliance/direction flags, points the new
 * object back at the owner, and passes on the owner's extra variables.
 * Returns the spawned object (0 on failure) in r0; r1 is the copied halfword
 * on success, else the callee's r1; r5 is restored to the owner. */

typedef struct {
    u32 object;   /* r0: new object pointer, or 0 if the spawn failed */
    u32 r1;       /* r1 after the call */
    u32 owner;    /* r5: restored to the caller's value */
} SpawnLinkedResult;

static SpawnLinkedResult spawn_linked_type3(u32 r1, u32 r2, u32 r3, u32 r4, u32 owner) {
    call_object_spawnType3_result_object_spawnLinkedType3 spawned = call_object_spawnType3_object_spawnLinkedType3(0xB, r1, r2, r3, r4);
    u32 object = spawned.r5;
    SpawnLinkedResult result = { object, spawned.r1, owner };

    if (object == 0)
        return result;

    /* Link the new object to its owner. */
    ST32(object + oBattleObject_DamageAndStaminaDamageCounterDisabler, spawned.r6);
    result.r1 = LD16(owner + oBattleObject_AllianceAndDirectionFlip);
    ST16(object + oBattleObject_AllianceAndDirectionFlip, result.r1);
    ST32(object + oBattleObject_RelatedObject1Ptr, owner);
    ST32(object + oBattleObject_ExtraVars, spawned.r7);

    return result;
}

Next object_spawnLinkedType3(void) {
    SpawnLinkedResult result = spawn_linked_type3(R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R5 = result.owner;
    RETURN_TO_CALLER();
}

/* ── t3_0xf_80C6414 ── */
/* t3_0xf_80C6414 (0x080C6414): Battle-object state-machine dispatch.
 * Reads CurState from the object, looks up the handler in a ROM jump table,
 * calls it, then refreshes the object's sprite for timestop before returning. */

/* register form: calls sub_80C6438 outside this file, which has no typed C interface yet */
static void state_init(u32 state, u32 handlerAddr, u32 battleObj) {
    R0 = state;
    R1 = handlerAddr;
    R5 = battleObj;
    GUEST_CALL(sub_80C6438);
}

/* register form: calls battle_objectUpdateByAction outside this file, which has no typed C interface yet */
static void state_active(u32 state, u32 handlerAddr, u32 battleObj) {
    R0 = state;
    R1 = handlerAddr;
    R5 = battleObj;
    GUEST_CALL(battle_objectUpdateByAction);
}

/* register form: calls object_genericDestroy outside this file, which has no typed C interface yet */
static void state_destroy(u32 state, u32 handlerAddr, u32 battleObj) {
    R0 = state;
    R1 = handlerAddr;
    R5 = battleObj;
    GUEST_CALL(object_genericDestroy);
}

/* register form: calls object_updateSpriteTimestop outside this file, which has no typed C interface yet */
static void update_sprite_timestop(void) {
    GUEST_CALL(object_updateSpriteTimestop);
}

static void dispatch_state(u32 battleObj) {
    u32 state       = LD8(battleObj + oBattleObject_CurState);
    u32 handlerAddr = LD32(A_off_80C642C + state);

    /* Jump-table entries are at byte offsets 0, 4, 8 (word-sized) */
    if (state == 0)
        state_init(state, handlerAddr, battleObj);
    else if (state == 4)
        state_active(state, handlerAddr, battleObj);
    else
        state_destroy(state, handlerAddr, battleObj);

    /* After the handler returns, update the sprite for timestop visibility */
    update_sprite_timestop();
}

/* t3_0xf_80C6414(r5 = BattleObject*) */
Next t3_0xf_80C6414(void) {
    dispatch_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80C6438 ── */
/* register form: calls sprite_load outside this file, which has no typed C interface yet */
static void call_sprite_load_sub_80C6438(u32 a, u32 b, u32 c) {
    R0 = a; R1 = b; R2 = c;
    GUEST_CALL(sprite_load);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_sprite_noShadow_sub_80C6438(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls object_getCoordinatesForPanels outside this file, which has no typed C interface yet */
static void call_object_getCoordinatesForPanels(u32 obj, u32 px, u32 py) {
    R0 = px; R1 = py;
    GUEST_CALL(object_getCoordinatesForPanels);
    ST32(obj + oBattleObject_X, R0);
    ST32(obj + oBattleObject_Y, R1);
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void call_PlaySoundEffect(u32 effect) {
    R0 = effect;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls battle_objectUpdateByAction outside this file, which has no typed C interface yet */
static void call_sub_80C647C(void) {
    GUEST_CALL(battle_objectUpdateByAction);
}

/* "Item get" reaction: flag the object active, load its sprite, snap it to its panel's
 * world coordinates with a quick upward hop, play the pickup SFX, then advance to the
 * per-state update routine. */
static void battleobject_item_react(u32 obj) {
    ST8(obj + oObjectHeader_Flags, (u8)(LD8(obj + oObjectHeader_Flags) | 0x02));
    call_sprite_load_sub_80C6438(0x80, 0x0C, 0x13);
    call_sprite_noShadow_sub_80C6438();
    ST8(obj + oBattleObject_CurAnim, 0);
    ST8(obj + oBattleObject_CurAnimCopy, 0xFF);
    ST32(obj + oBattleObject_ZVelocity, 0x80000);
    call_object_getCoordinatesForPanels(obj, LD8(obj + oBattleObject_PanelX), LD8(obj + oBattleObject_PanelY));
    ST32(obj + oBattleObject_Z, 0x1000000);
    call_PlaySoundEffect(0xA1);
    ST8(obj + oBattleObject_CurState, CUR_STATE_UPDATE);
    call_sub_80C647C();
}

Next sub_80C6438(void) {
    battleobject_item_react(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateByAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result_battle_objectUpdateByAction;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_battle_objectUpdateByAction call_object_updateSprite_battle_objectUpdateByAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_battle_objectUpdateByAction){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the update handler for the object's current action. The handler table
 * is at off_80C6494 and is indexed by the raw CurAction byte, unscaled, as the
 * original does: the pointer is read at table + CurAction. */

/* register form: calls a code address (mov lr, pc; bx rN). The handler gets
 * r0 = CurAction, r1 = handler address, r5 = object, as the original sets them. */
static void call_action_handler_battle_objectUpdateByAction(u32 handler, u32 object, u32 cur_action) {
    R0 = cur_action;
    R1 = handler;
    R5 = object;
    GUEST_CALL_ADDR(handler);
}

static void run_action_handler_battle_objectUpdateByAction(u32 object) {
    u32 cur_action = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80C6494 + cur_action);
    call_action_handler_battle_objectUpdateByAction(handler, object, cur_action);
}

/* Runs the action handler, then the sprite update on the same object.
 * Assumes the handler leaves the object pointer in r5, as the original
 * reloads r5 = R5 after the handler and passes it on to object_updateSprite.
 * Returns r5 as object_updateSprite leaves it. */
static u32 update_object_by_action(u32 object) {
    run_action_handler_battle_objectUpdateByAction(object);
    return call_object_updateSprite_battle_objectUpdateByAction(object).r5;
}

/* battle_objectUpdateByAction: 080C647C-080C64A0 THUMB, bn6f asm31.s:32742
 * inputs: r2 r5 r10 lr   outputs: r5 r8 r9 r10 r11 r12
 * clobbers: nz c v r0 r1 r2 r3 r4 r6 r7 lr   preserved: - */
Next battle_objectUpdateByAction(void) {
    R5 = update_object_by_action(R5);
    RETURN_TO_CALLER();
}

/* ── object_landAndClaimPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6; } call_object_spawnCollisionRegion_result_object_landAndClaimPanel;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result_object_landAndClaimPanel call_object_spawnCollisionRegion_object_landAndClaimPanel(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result_object_landAndClaimPanel){ R0, R4, R5, R6 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool c, v; } call_object_checkPanelParameters_result;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result call_object_checkPanelParameters(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result){ R0, R1, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_800D668_result;
/* register form: generated wrapper: sub_800D668 has no typed C interface yet */
static inline call_sub_800D668_result call_sub_800D668(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_800D668);
    return (call_sub_800D668_result){ R0, R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_object_setPanelAlliance_result;
/* register form: generated wrapper: object_setPanelAlliance has no typed C interface yet */
static inline call_object_setPanelAlliance_result call_object_setPanelAlliance(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(object_setPanelAlliance);
    return (call_object_setPanelAlliance_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setPanelAllianceTimerLong_result;
/* register form: generated wrapper: object_setPanelAllianceTimerLong has no typed C interface yet */
static inline call_object_setPanelAllianceTimerLong_result call_object_setPanelAllianceTimerLong(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_setPanelAllianceTimerLong);
    return (call_object_setPanelAllianceTimerLong_result){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define LAND_ELEMENT_COLLISION_FLAGS 0x0A05FF01u
#define OBJECT_FLAG_LANDED_COLLISION 0x10
#define ACTION_LANDED 4

/* Apply Z velocity; once the object reaches the ground, spawn its landing
 * collision region, claim the panel for its side if allowed, and switch action. */
static void land_and_claim_panel(u32 obj) {
    s32 z = (s32)LD32(obj + oBattleObject_Z);
    s32 zVelocity = (s32)LD32(obj + oBattleObject_ZVelocity);
    s32 newZ = z - zVelocity;
    ST32(obj + oBattleObject_Z, newZ);
    if (z > zVelocity)
        return;                                /* still in the air */

    ST32(obj + oBattleObject_Z, 0);

    u32 panelX = LD8(obj + oBattleObject_PanelX);
    u32 panelY = LD8(obj + oBattleObject_PanelY);
    u32 element = LD8(obj + oBattleObject_Element);
    u32 z0 = LD32(obj + oBattleObject_Z);
    u32 damageDisabler = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler);

    call_object_spawnCollisionRegion_result_object_landAndClaimPanel region =
        call_object_spawnCollisionRegion_object_landAndClaimPanel(panelX, panelY, element, z0,
                                         LAND_ELEMENT_COLLISION_FLAGS, obj, damageDisabler, 1);
    if (region.r0 != 0) {
        u32 flags = LD8(region.r0 + oObjectHeader_Flags);
        ST8(region.r0 + oObjectHeader_Flags, flags | OBJECT_FLAG_LANDED_COLLISION);
    }

    panelX = LD8(obj + oBattleObject_PanelX);
    panelY = LD8(obj + oBattleObject_PanelY);
    u32 alliance = LD8(obj + oBattleObject_Alliance);
    u32 entry = A_byte_80C6514 + (alliance << 3);
    u32 param2 = LD32(entry + 4);
    u32 param3 = LD32(entry);

    call_object_checkPanelParameters_result check =
        call_object_checkPanelParameters(panelX, panelY, param2, param3);
    if (check.r0 != 0) {
        panelX = LD8(obj + oBattleObject_PanelX);
        panelY = LD8(obj + oBattleObject_PanelY);
        alliance = LD8(obj + oBattleObject_Alliance);

        call_sub_800D668_result other =
            call_sub_800D668(panelX, panelY, alliance ^ 1,
                             LAND_ELEMENT_COLLISION_FLAGS, obj, damageDisabler, entry);
        if (other.r0 != 0) {
            panelX = LD8(obj + oBattleObject_PanelX);
            panelY = LD8(obj + oBattleObject_PanelY);
            u32 param1 = LD8(obj + oBattleObject_Param1);
            call_object_setPanelAlliance(panelX, panelY, param1, entry);
            call_object_setPanelAllianceTimerLong(panelX);
        }
    }

    ST8(obj + oBattleObject_CurAction, ACTION_LANDED);
}

/* object_landAndClaimPanel(r5 = battle object) -> r5 (unchanged)
 * r4, r6, r7 are preserved like the original's push/pop. */
Next object_landAndClaimPanel(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    land_and_claim_panel(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_PlayHurtAnimAndSetAction8_80C6524 ── */
/* battleObject_PlayHurtAnimAndSetAction8_80C6524(r5 = battle object):
 * Switch the object to animation 1, play sound effect 0xA2, and set its
 * current action to 8 (field at offset 9, same as the assembly's literal).
 * Exits with r0 = 8 and flags set from that value. */
Next battleObject_PlayHurtAnimAndSetAction8_80C6524(void) {
    ST8(R5 + oBattleObject_CurAnim, 1);

    R0 = 0xA2;
    GUEST_CALL(PlaySoundEffect);

    R0 = 8;
    SET_FLAGS_NZ(R0);
    ST8(R5 + 9, R0);

    RETURN_TO_CALLER();
}

/* ── battle_destroyObjectOnFrameFlag_80C6536 ── */
/* battle_destroyObjectOnFrameFlag_80C6536(r5 = battle object):
 * Query the object's sprite for its current frame parameters; if the frame
 * carries the 0x80 "self-destruct" flag, move the object into the destroyed
 * state. Flag outputs come from the AND (or the MOV on the destroy path),
 * with c/v left as sprite_getFrameParameters left them. */
Next battle_destroyObjectOnFrameFlag_80C6536(void) {
    GUEST_CALL(sprite_getFrameParameters);

    R1 = 0x80;
    R0 &= R1;
    SET_FLAGS_NZ(R0);

    if (R0 != 0) {
        R0 = 8; /* CUR_STATE_DESTROY */
        SET_FLAGS_NZ(R0);
        ST8(R5 + 8 /* oBattleObject_CurState */, R0);
    }

    RETURN_TO_CALLER();
}

/* ── battle_spawnTypeFObjectInitState_80C6548 ── */
/* battle_spawnTypeFObjectInitState_80C6548: spawn a battle object and fill in its starting state.
 *
 * The caller passes the new object's state in the registers:
 *   r0 = panel X, r1 = panel Y, r2 = element, r3 = extra spawn argument,
 *   r5 = object whose alliance byte the new object inherits,
 *   r6 = value for the damage/stamina counter disabler field.
 *
 * The registers are stashed, object_spawnType3 is called with r0 = 0xF
 * (r1-r3 still holding the caller's values), and it leaves the new object
 * pointer in r5 (NULL if the spawn failed). That pointer becomes the store
 * target for the field initialisation and is also what ends up in r0.
 * The stashed r0-r2 are restored shifted into r1-r3, r5 gets its entry
 * value back, and on the success path r1 is finally reloaded with the
 * source object's alliance byte on the way out. */
Next battle_spawnTypeFObjectInitState_80C6548(void) {
    u32 panelX    = R0;
    u32 panelY    = R1;
    u32 element   = R2;
    u32 srcObject = R5; /* alliance source; also what r5 is restored to */
    u32 damageSet = R6;

    R0 = 0xF;
    GUEST_CALL(object_spawnType3);

    u32 newObject = R5; /* spawn result as left by object_spawnType3 */

    R1 = panelX;
    R2 = panelY;
    R3 = element;
    R5 = srcObject;
    R0 = newObject;

    if (newObject != 0) {
        ST8(newObject + oBattleObject_PanelX, panelX);
        ST8(newObject + oBattleObject_PanelY, panelY);
        ST8(newObject + oBattleObject_Element, element);

        u32 alliance = LD8(srcObject + oBattleObject_Alliance);
        R1 = alliance;
        ST8(newObject + oBattleObject_Alliance, alliance);

        ST32(newObject + oBattleObject_DamageAndStaminaDamageCounterDisabler, damageSet);
    }

    RETURN_TO_CALLER();
}

/* ── battle_bombBreakPanelExecPhase ── */
/* Call a bomb phase handler through its code address. The original leaves the
 * phase offset in r0 and the handler address in r1 on entry to the handler.
 * The handler works on the battle object still held in r5. */
static u32 call_bomb_phase_handler(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run the current phase of a panel-breaking bomb:
 * battle_bombBreakPanelPhase, then object_bombBlastTick.
 * CurPhase is a byte offset into the handler table. */
static void bomb_break_panel_exec_phase(u32 obj) {
    u32 phase = LD8(obj + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80C6690 + phase);

    call_bomb_phase_handler(phase, handler);
}

/* battle_bombBreakPanelExecPhase(r5 = battle object); results are the phase handler's */
Next battle_bombBreakPanelExecPhase(void) {
    bomb_break_panel_exec_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_refreshCollisionReapplyElement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r6, r7; bool c, v; } call_object_updateCollisionData_result;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result call_object_updateCollisionData(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result){ R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_battleObject_setElement_8019F8C_result;
/* register form: generated wrapper: battleObject_setElement_8019F8C has no typed C interface yet */
static inline call_battleObject_setElement_8019F8C_result call_battleObject_setElement_8019F8C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_setElement_8019F8C);
    return (call_battleObject_setElement_8019F8C_result){ R2 };
}

/* Refresh the battle object's collision data, then reapply the element it currently has.
 * r6 is an output only because object_updateCollisionData leaves it behind. */
static void refresh_collision_reapply_element(u32 object) {
    call_object_updateCollisionData(4, 5, 1, object);
    call_battleObject_setElement_8019F8C(LD8(object + oBattleObject_Element), object);
}

/* battle_refreshCollisionReapplyElement(r5 = battle object) -> r6 (from the collision update) */
Next battle_refreshCollisionReapplyElement(void) {
    refresh_collision_reapply_element(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectInitSpawnCollision_80C6964 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels_sub_80C6964(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1, R2 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result call_object_getFrontDirection(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result){ R0 };
}

typedef struct { u32 r0, r4; } call_object_createCollisionData_result_sub_80C6964;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result_sub_80C6964 call_object_createCollisionData_sub_80C6964(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result_sub_80C6964){ R0, R4 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_sub_80C6964;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_sub_80C6964 call_object_freeMemory_sub_80C6964(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_sub_80C6964){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r6, r7; } call_object_setupCollisionData_result_sub_80C6964;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result_sub_80C6964 call_object_setupCollisionData_sub_80C6964(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result_sub_80C6964){ R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r8; bool c, v; } call_object_presentCollisionData_result_sub_80C6964;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_sub_80C6964 call_object_presentCollisionData_sub_80C6964(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_sub_80C6964){ R1, R2, R3, R4, R5, R6, R8, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Places a battle object on its panel, sets its facing and collision data, and
 * presents that collision data. If no collision data could be created, frees
 * the object's memory instead. */
static void init_battle_object_on_panel(u32 obj, u32 present_param) {
    /* Convert the panel coordinates to world coordinates. */
    u32 panel_x = LD8(obj + oBattleObject_PanelX);
    u32 panel_y = LD8(obj + oBattleObject_PanelY);
    call_object_getCoordinatesForPanels_result coords =
        call_object_getCoordinatesForPanels_sub_80C6964(panel_x, panel_y);
    ST32(obj + oBattleObject_X, coords.r0);
    ST32(obj + oBattleObject_Y, coords.r1);

    /* Point the extra vars at this variant's 6-byte table entry. */
    u32 variant = LD8(obj + oBattleObject_Param1);
    ST32(obj + oBattleObject_ExtraVars, A_byte_80C68D4 + variant * 6);

    /* Face the object in its default direction. */
    call_object_getFrontDirection_result facing = call_object_getFrontDirection(obj);
    ST32(obj + oBattleObject_XVelocity, facing.r0);

    /* Allocate collision data; bail out and free the object if that failed. */
    call_object_createCollisionData_result_sub_80C6964 create = call_object_createCollisionData_sub_80C6964(obj);
    if (create.r0 == 0) {
        call_object_freeMemory_sub_80C6964(obj);
        return;
    }

    /* Set up the collision data (0x3D, 5, 0 are the original's fixed parameters),
     * clear its primary element, and present it. */
    call_object_setupCollisionData_sub_80C6964(create.r0, 0x3D, 5, 0, obj);
    u32 collision_data = LD32(obj + oBattleObject_CollisionDataPtr);
    ST8(collision_data + oCollisionData_PrimaryElement, 0);
    call_object_presentCollisionData_sub_80C6964(collision_data, obj, present_param);

    /* Hand the object over to the update state. */
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
}

/* battle_objectInitSpawnCollision_80C6964(r5 = object, r8 = present parameter) */
Next battle_objectInitSpawnCollision_80C6964(void) {
    init_battle_object_on_panel(R5, R8);
    RETURN_TO_CALLER();
}

/* ── battle_object_stepTick_80C69AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result call_object_removeCollisionData(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6; bool c, v; } call_object_spawnCollisionEffect_result;
/* register form: generated wrapper: object_spawnCollisionEffect has no typed C interface yet */
static inline call_object_spawnCollisionEffect_result call_object_spawnCollisionEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_spawnCollisionEffect);
    return (call_object_spawnCollisionEffect_result){ R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_80C69AC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r2; } call_object_setFlag1_result_sub_80C69AC;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80C69AC call_object_setFlag1_sub_80C69AC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80C69AC){ R2 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r8; bool z, n, c, v; } call_object_presentCollisionData_result;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result call_object_presentCollisionData(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result){ R0, R1, R2, R3, R4, R5, R6, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_object_stepTick_80C69AC: battle-object per-tick step.
 * Clears collision bookkeeping, respawns effect, handles landing action,
 * dispatches via jump table, then presents collision data.
 *
 * Inputs:  r4, r5 (BattleObject), r7 (preserved), r8, r10, lr
 * Outputs: r5, r8, r9, r10, r11, r12
 * Clobbers: nz c v r0 r1 r2 r3 r4 r6 lr
 * Preserved: r7
 *
 * register form: jump-table dispatch (bx rN to 0x80C6A08 or 0x80C6A34) whose target
 * may branch to 0x80C69E8 (destroy path within this function's range) instead of
 * returning to 0x80C69E2; C control flow cannot express the intra-function branch
 * target, so GUEST_CALL_ADDR's caller-side register state must be set and read
 * directly through the register lvalues. */

/* Jump-table targets: r0=CurAction (byte offset), r1=target addr, r5=object, r7=CollisionDataPtr. */
#define JT_RETURN_ADDR    0x080C69E2u
#define JT_DESTROY_ADDR   0x080C69E8u
#define LANDED_FLAG       0x100u   /* bit 8: 1<<8 */

static u32 battle_object_step_tick(u32 r4_in, u32 obj, u32 r7_entry, u32 r8_in,
                                   u32 r9_in, u32 r10_in, u32 r11_in, u32 r12_in,
                                   u32 *out_r8) {
    /* 1. Remove this tick's collision bookkeeping. */
    call_object_removeCollisionData(r4_in, obj, r7_entry);

    /* 2. Respawn the collision visual effect. */
    obj = call_object_spawnCollisionEffect(obj).r5;

    /* 3. Read collision-data pointer. */
    u32 coll_data = LD32(obj + oBattleObject_CollisionDataPtr);

    /* 4. If contact was recorded and the landed flag is not yet set, lock it in
     *    and switch to action 4 (landed), resetting the phase counter. */
    if (LD32(coll_data + oCollisionData_FlagsFromCollision) != 0) {
        u32 obj_flags = call_object_getFlag_sub_80C69AC(obj);
        if ((obj_flags & LANDED_FLAG) == 0) {
            call_object_setFlag1_sub_80C69AC(LANDED_FLAG, obj);
            ST8(obj + oBattleObject_CurAction, 4);
            ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        }
    }

    /* 5. Jump-table dispatch: load target from off_80C6A00[CurAction], set guest
     *    registers, call through the address.  The callee runs to completion
     *    (either returning to JT_RETURN_ADDR or branching to JT_DESTROY_ADDR). */
    u32 cur_action = LD8(obj + oBattleObject_CurAction);
    u32 target = LD32(A_off_80C6A00 + cur_action);

    /* register form: see file comment */
    R0 = cur_action;
    R1 = target;
    R5 = obj;
    R7 = coll_data;
    R8 = r8_in;
    R9 = r9_in;
    R10 = r10_in;
    R11 = r11_in;
    R12 = r12_in;
    GUEST_CALL_ADDR(target);
    obj = R5;
    u32 r1_after = R1;
    r8_in = R8;

    /* 6. Present the (possibly updated) collision data. */
    call_object_presentCollisionData_result pres =
        call_object_presentCollisionData(r1_after, obj, r8_in);

    obj = pres.r5;
    *out_r8 = pres.r8;
    return obj;
}

/* battle_object_stepTick_80C69AC(r4, r5=BattleObject, r7, r8, r10, lr) -> r5 r8 r9 r10 r11 r12 */
Next battle_object_stepTick_80C69AC(void) {
    u32 saved_r7 = R7;
    u32 out_r8;
    R5 = battle_object_step_tick(R4, R5, saved_r7, R8, R9, R10, R11, R12, &out_r8);
    R8 = out_r8;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepObjectXByVelocityAndDestroyIfInvalidPanel_80C6A08 ── */
/* battle_stepObjectXByVelocityAndDestroyIfInvalidPanel_80C6A08: step an object sideways by its X velocity and destroy it if the
 * panel it ends up on is not a valid standing spot.  r5 = battle object.
 * Leaves nz/c/v reflecting the panel-validity test (or the destroy state value). */
Next battle_stepObjectXByVelocityAndDestroyIfInvalidPanel_80C6A08(void) {
    /* PanelX is a byte, so the velocity add wraps to one tile dimension. */
    u32 newX = LD8(R5 + oBattleObject_PanelX) + LD32(R5 + oBattleObject_XVelocity);
    ST8(R5 + oBattleObject_PanelX, newX);

    GUEST_CALL(object_setCoordinatesFromPanels);
    GUEST_CALL(object_updateCollisionPanels);
    GUEST_CALL(object_isCurrentPanelValid);

    /* tst r0, r0: is the panel we now occupy walkable? */
    SET_FLAGS_NZ(R0);
    if (R0 == 0) {
        /* Invalid panel: drop the collision region and mark the object for
         * destruction, clearing its "active" flag bit (bit 1, at offset 0). */
        GUEST_CALL(object_clearCollisionRegion);

        R1 = 2;
        ST8(R5, LD8(R5) & ~R1);

        R0 = 8; /* CUR_STATE_DESTROY */
        SET_FLAGS_NZ(R0);
        ST32(R5 + oBattleObject_CurPhaseAndPhaseInitialized, R0);
    }
    RETURN_TO_CALLER();
}

/* ── battle_object_dispatchPhaseHandler_80C6A34 ── */
/* register form: calls the phase handler by name; the target is a function pointer
 * read from a table indexed by CurPhase, so no single typed C interface covers it. */
static void dispatch_phase_handler(u32 phase, u32 handler_addr) {
    R0 = phase;
    R1 = handler_addr;
    if (phase == 0)
        GUEST_CALL(object_destroySpawnEffectAndDespawn);
    else
        GUEST_CALL(battle_object_destroy_80C6AAC);
}

/* Dispatch a battle object's per-frame update through its current-phase handler table. */
static void battle_object_phase_update(u32 battle_obj) {
    u32 phase  = LD8(battle_obj + oBattleObject_CurPhase);
    u32 handler = LD32(A_off_80C6A48 + phase);
    dispatch_phase_handler(phase, handler);
}

/* battle_object_dispatchPhaseHandler_80C6A34(r5 = BattleObject*) -> r0, r1, nzcv
 * Looks up CurPhase in the two-entry handler table and tail-calls the result. */
Next battle_object_dispatchPhaseHandler_80C6A34(void) {
    battle_object_phase_update(R5);
    RETURN_TO_CALLER();
}

/* ── object_destroySpawnEffectAndDespawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_battle_refreshObjectCollisionFromExtraVars_80C6AB8_result;
/* register form: generated wrapper: battle_refreshObjectCollisionFromExtraVars_80C6AB8 has no typed C interface yet */
static inline call_battle_refreshObjectCollisionFromExtraVars_80C6AB8_result call_battle_refreshObjectCollisionFromExtraVars_80C6AB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_refreshObjectCollisionFromExtraVars_80C6AB8);
    return (call_battle_refreshObjectCollisionFromExtraVars_80C6AB8_result){ R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8; } call_sub_801BD3C_result;
/* register form: generated wrapper: battleObject_spawnPanelEffects_801BD3C has no typed C interface yet */
static inline call_sub_801BD3C_result call_sub_801BD3C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R7 = r7;
    GUEST_CALL(battleObject_spawnPanelEffects_801BD3C);
    return (call_sub_801BD3C_result){ R1, R2, R3, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r0; } call_object_getFlip_result_object_destroySpawnEffectAndDespawn;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_object_destroySpawnEffectAndDespawn call_object_getFlip_object_destroySpawnEffectAndDespawn(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_object_destroySpawnEffectAndDespawn){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_spawn_t1_0x0_EffectObject_result_object_destroySpawnEffectAndDespawn;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_object_destroySpawnEffectAndDespawn call_spawn_t1_0x0_EffectObject_object_destroySpawnEffectAndDespawn(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_object_destroySpawnEffectAndDespawn){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6, r10; bool c, v; } call_PlaySoundEffect_result_object_destroySpawnEffectAndDespawn;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_destroySpawnEffectAndDespawn call_PlaySoundEffect_object_destroySpawnEffectAndDespawn(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_destroySpawnEffectAndDespawn){ R1, R2, R3, R5, R6, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Refresh collision data, handle panel reaction or special spawn effect,
 * play any queued sound, and advance the battle object to phase 4. */
static u32 object_destroySpawnEffectAndDespawn_body(u32 obj) {
    /* register form: the original saves r4 and r7 with push {r4,r7,lr} and
     * restores them with pop; wrapper calls whose callees list r4 or r7 as
     * both input and output leave those guest registers changed. */
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;

    /* Refresh the live collision record from ExtraVars; the callee returns
     * the (possibly relocated) pointer in r7. */
    u32 collision = call_battle_refreshObjectCollisionFromExtraVars_80C6AB8(obj).r7;

    /* Copy the region byte (ExtraVars[0]) into the collision record. */
    u32 extra = LD32(obj + oBattleObject_ExtraVars);
    u32 region = LD8(extra);
    ST8(collision + oCollisionData_Region, region);

    /* Branch on Param1: five special values spawn a flip-encoded effect
     * object; everything else resolves a tile-panel reaction. */
    u32 param = LD8(obj + oBattleObject_Param1);
    u32 r1, r2;

    if (param == 0x0C || param == 0x0E || param == 0x10 ||
        param == 0x11 || param == 0x12) {
        /* Special spawn path: build arg4 = (flip << 8) | extra[2],
         * load the three effect-object fields at +0x34, spawn T1/0x0. */
        u32 flip = call_object_getFlip_object_destroySpawnEffectAndDespawn(obj).r0;
        extra = LD32(obj + oBattleObject_ExtraVars);
        u32 arg4 = (flip << 8) + LD8(extra + 2);
        u32 arg1 = LD32(obj + 0x34);
        u32 arg2 = LD32(obj + 0x38);
        u32 arg3 = LD32(obj + 0x3C);
        call_spawn_t1_0x0_EffectObject_result_object_destroySpawnEffectAndDespawn sp =
            call_spawn_t1_0x0_EffectObject_object_destroySpawnEffectAndDespawn(arg1, arg2, arg3, arg4);
        r1 = sp.r1;
        r2 = sp.r2;
    } else {
        /* Normal panel-reaction path: look up tile at (panelX, panelY). */
        u32 px = LD8(collision + oCollisionData_PanelX);
        u32 py = LD8(collision + oCollisionData_PanelY);
        u32 extra_byte2 = LD8(extra + 2);
        u32 ally = LD8(obj + oBattleObject_Alliance);
        u32 z = LD32(obj + oBattleObject_Z);
        call_sub_801BD3C_result rx =
            call_sub_801BD3C(px, py, extra_byte2, region, ally, z);
        r1 = rx.r1;
        r2 = rx.r2;
    }

    /* If ExtraVars holds a non-zero sound ID, play it. */
    extra = LD32(obj + oBattleObject_ExtraVars);
    u16 snd = LD16(extra + 4);
    if (snd)
        r1 = call_PlaySoundEffect_object_destroySpawnEffectAndDespawn(snd, r2).r1;

    /* Advance the object's script phase to 4 (collision/spawn handled). */
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 4);

    R4 = saved_r4;
    R7 = saved_r7;
    return r1;
}

/* object_destroySpawnEffectAndDespawn(r5 = battle object, r10 = toolkit) -> r1 */
Next object_destroySpawnEffectAndDespawn(void) {
    R1 = object_destroySpawnEffectAndDespawn_body(R5);
    RETURN_TO_CALLER();
}

/* ── battle_object_destroy_80C6AAC ── */
/* battle_object_destroy_80C6AAC(r5 = battle object):
 * Destroy this battle object: clear its collision region, then switch it to
 * the "destroyed" state (CUR_STATE_DESTROY, stored into the packed
 * state/action/phase field at offset 8). Leaves NZ set as the MOV of the
 * state constant does, since callers branch on the state value. */

Next battle_object_destroy_80C6AAC(void) {
    GUEST_CALL(object_clearCollisionRegion);

    R0 = CUR_STATE_DESTROY;
    SET_FLAGS_NZ(R0);
    /* str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(R5 + 8, R0);

    RETURN_TO_CALLER();
}

/* ── battle_refreshObjectCollisionFromExtraVars_80C6AB8 ── */
/* battle_refreshObjectCollisionFromExtraVars_80C6AB8(r5 = battle object):
 * Refresh the object's collision box from its extra-vars data, reapply its
 * panel element effect, and mark a collision status effect if requested.
 * r2 comes back from the element update; r4/r6/r7 pass through untouched. */
Next battle_refreshObjectCollisionFromExtraVars_80C6AB8(void) {
    u32 object = R5;

    /* Update the hitbox: extra-vars byte 1 selects the box, 4x5 its size.
     * (R0 is left as-is; the callee does not read it.) */
    u32 extraVars = LD32(object + oBattleObject_ExtraVars);
    u32 shapeId = LD8(extraVars + 1);
    R1 = 4;
    R2 = 5;
    R3 = shapeId;
    GUEST_CALL(object_updateCollisionData);

    /* Reapply the effect of the panel element this object stands on. */
    R0 = LD8(object + oBattleObject_Element);
    GUEST_CALL(battleObject_setElement_8019F8C);

    /* Extra-vars byte 3 non-zero: flag the collision status effect. */
    extraVars = LD32(object + oBattleObject_ExtraVars);
    u32 statusEffect = LD8(extraVars + 3);
    if (statusEffect != 0) {
        R0 = statusEffect;
        GUEST_CALL(object_setCollisionStatusEffect1);
    }
    RETURN_TO_CALLER();
}

/* ── spawn_t3_0x12_80C6ADA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType3_result_spawn_t3_0x12_80C6ADA;
/* register form: generated wrapper: object_spawnType3 has no typed C interface yet */
static inline call_object_spawnType3_result_spawn_t3_0x12_80C6ADA call_object_spawnType3_spawn_t3_0x12_80C6ADA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType3);
    return (call_object_spawnType3_result_spawn_t3_0x12_80C6ADA){ R4, R5, R6, R7 };
}

typedef struct { u32 r1; } call_BasicBattleObjectInitialize_result;
/* register form: generated wrapper: BasicBattleObjectInitialize has no typed C interface yet */
static inline call_BasicBattleObjectInitialize_result call_BasicBattleObjectInitialize(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(BasicBattleObjectInitialize);
    return (call_BasicBattleObjectInitialize_result){ R1 };
}

/* spawn_t3_0x12_80C6ADA (080C6ADA): spawn a type-3 object with ID 0x12, then
 * initialize it with BasicBattleObjectInitialize if the spawn returned a
 * nonzero handle in r5.
 *
 * Entry: r0-r2 are saved and r3/r4 are passed through unchanged. After the spawn
 * the original restores r1-r3 and r5 from the stack, so r1 = entry r0,
 * r2 = entry r1, r3 = entry r2, r5 = entry r5, whatever the spawn returned. */

#define OBJECT_SPAWN_TYPE3_ID 0x12

typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r7;
} SpawnT3Result;

static SpawnT3Result spawn_t3_then_init(u32 saved_r0, u32 saved_r1, u32 saved_r2,
                                        u32 arg3, u32 arg4, u32 saved_r5) {
    call_object_spawnType3_result_spawn_t3_0x12_80C6ADA spawned =
        call_object_spawnType3_spawn_t3_0x12_80C6ADA(OBJECT_SPAWN_TYPE3_ID, saved_r1, saved_r2, arg3, arg4);

    /* Values restored from the stack, which the spawn call does not change. */
    SpawnT3Result out;
    out.r1 = saved_r0;
    out.r2 = saved_r1;
    out.r3 = saved_r2;
    out.r5 = saved_r5;
    out.r7 = spawned.r7;

    /* The original branches on the flags from `mov r0, r5` (the spawn's r5).
     * Zero means nothing was spawned, so skip the initialization. */
    if (spawned.r5 != 0) {
        /* r0 = spawn handle, r1-r3 = saved entry r0-r2, r5 = saved entry r5,
         * r6 = r6 as returned by the spawn. */
        call_BasicBattleObjectInitialize_result init =
            call_BasicBattleObjectInitialize(spawned.r5, saved_r0, saved_r1, saved_r2,
                                             saved_r5, spawned.r6);
        /* Only r1 is visible through the wrapper. The original's r2, r3, r5 and r7
         * after this call are whatever BasicBattleObjectInitialize leaves, so
         * they keep the values set above. */
        out.r1 = init.r1;
    }
    return out;
}

/* spawn_t3_0x12_80C6ADA: r0 r1 r2 r3 r4 r5 r6 lr in, r1 r2 r3 r5 r7 out */
Next spawn_t3_0x12_80C6ADA(void) {
    SpawnT3Result out = spawn_t3_then_init(R0, R1, R2, R3, R4, R5);
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R5 = out.r5;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── t3_0x16_80C6B40 ── */
/* t3_0x16_80C6B40 — per-frame update for battle object type 3, id 0x16.
 *
 * Runs the handler selected by the object's current state (r5 = battle
 * object), then refreshes the object's sprite. The dispatch table at
 * off_80C6B58 is indexed by the raw state byte; because the table holds
 * 32-bit entries and there is no shift before the load, the state byte
 * stores word offsets:
 *   0 -> battle_objectInitFromParamTable_80C6B64            (state handler 0)
 *   4 -> battleObject_kind0x16Handler_80C6C14            (state handler 1)
 *   8 -> object_genericDestroy  (final state: remove the object)
 *
 * The handler is entered with r0 = state byte and r1 = its own table
 * entry; r2-r12 pass through untouched. The original calls it with
 * mov lr, pc / bx r1, so control comes back right after the bx — the
 * state handler returns here rather than tail-calling. Afterwards
 * object_updateSprite finishes the frame using whatever the handler
 * left in the argument registers.
 */
Next t3_0x16_80C6B40(void) {
    u32 state = LD8(R5 + 8 /* oBattleObject_CurState */);

    R0 = state;
    R1 = LD32(A_off_80C6B58 + state); /* handler address from the table */

    switch (state) {
    case 0:
        GUEST_CALL(battle_objectInitFromParamTable_80C6B64);
        break;
    case 4:
        GUEST_CALL(battleObject_kind0x16Handler_80C6C14);
        break;
    case 8:
        GUEST_CALL(object_genericDestroy);
        break;
    default:
        /* Unreachable in practice: the original would jump through a
         * garbage table entry here and crash. */
        break;
    }

    /* The state handler has returned; refresh the sprite. */
    GUEST_CALL(object_updateSprite);

    RETURN_TO_CALLER();
}

/* ── battle_objectInitFromParamTable_80C6B64 ── */
#define TABLE_ENTRY_SIZE 4
#define PANEL_TYPE_FLAG  0x10
#define OBJ_FLAG_HAS_SPRITE 2
#define CUR_STATE_UPDATE_sub_80C6B64 4
#define NO_TARGET 0xFF
#define SPAWN_SFX 0xA6

/* register form: calls object_isCurrentPanelValid outside this file, which has no typed C interface yet */
static u32 guest_is_current_panel_valid(void) {
    GUEST_CALL(object_isCurrentPanelValid);
    return R0;
}

/* register form: calls object_getPanelParameters outside this file, which has no typed C interface yet */
static u32 guest_get_panel_params(u32 x, u32 y) {
    R0 = x; R1 = y;
    GUEST_CALL(object_getPanelParameters);
    return R0;
}

/* register form: calls sprite_load outside this file, which has no typed C interface yet */
static void guest_sprite_load(u32 gfx, u32 mode, u32 id, u32 entry) {
    R0 = gfx; R1 = mode; R2 = id; R4 = entry;
    GUEST_CALL(sprite_load);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void guest_sprite_no_shadow(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void guest_sprite_set_animation(u32 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void guest_load_animation_data(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void guest_set_palette(u32 pal) {
    R0 = pal;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls object_getFlip outside this file, which has no typed C interface yet */
static u32 guest_get_flip(void) {
    GUEST_CALL(object_getFlip);
    return R0;
}

/* register form: calls sprite_setFlip outside this file, which has no typed C interface yet */
static void guest_set_flip(u32 flip) {
    R0 = flip;
    GUEST_CALL(sprite_setFlip);
}

/* register form: calls battle_objectDispatchPanelChange_80C6CFC outside this file, which has no typed C interface yet */
static void guest_dispatch_panel_change(u32 x, u32 y, u32 target) {
    R0 = x; R1 = y; R2 = target;
    GUEST_CALL(battle_objectDispatchPanelChange_80C6CFC);
}

/* register form: calls object_setCoordinatesFromPanels outside this file, which has no typed C interface yet */
static void guest_set_coords_from_panels(void) {
    GUEST_CALL(object_setCoordinatesFromPanels);
}

/* register form: calls object_createCollisionData outside this file, which has no typed C interface yet */
static u32 guest_create_collision(void) {
    GUEST_CALL(object_createCollisionData);
    return R0;
}

/* register form: calls object_setupCollisionData outside this file, which has no typed C interface yet */
static void guest_setup_collision(u32 col, u32 width, u32 height, u32 flag) {
    R0 = col; R1 = width; R2 = height; R3 = flag; R7 = col;
    GUEST_CALL(object_setupCollisionData);
}

/* register form: calls object_setCollisionHitEffect outside this file, which has no typed C interface yet */
static void guest_set_hit_effect(u32 effect) {
    R0 = effect; R1 = 1;
    GUEST_CALL(object_setCollisionHitEffect);
}

/* register form: calls object_presentCollisionData outside this file, which has no typed C interface yet */
static void guest_present_collision(void) {
    GUEST_CALL(object_presentCollisionData);
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void guest_play_sound(u32 sfx) {
    R0 = sfx;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls object_freeMemory outside this file, which has no typed C interface yet */
static u32 guest_free_object(void) {
    GUEST_CALL(object_freeMemory);
    return R0;
}

/* Spawn a battle object from the per-Param1 sprite table (byte_80C6B00).
 * Validates panel, loads sprite/animation/palette, sets up collision with
 * width depending on movement target, plays spawn SFX, and enters the
 * update phase. Returns CUR_STATE_UPDATE_sub_80C6B64 on success or object_freeMemory's
 * result on any early-exit path. */
static u32 init_object_from_table(u32 obj) {
    if (guest_is_current_panel_valid() == 0)
        return guest_free_object();

    /* Panel must carry the spawnable-type bit */
    u32 px = LD8(obj + oBattleObject_PanelX);
    u32 py = LD8(obj + oBattleObject_PanelY);
    if ((guest_get_panel_params(px, py) & PANEL_TYPE_FLAG) == 0)
        return guest_free_object();

    /* Table entry (4 bytes): [0]=gfx id, [1]=anim, [2]=timer, [3]=target panel */
    u32 entry = A_byte_80C6B00 + LD8(obj + oBattleObject_Param1) * TABLE_ENTRY_SIZE;
    ST32(obj + oBattleObject_ExtraVars, entry);

    /* Load sprite from the table entry's graphic ID */
    guest_sprite_load(0x80, 0x10, LD8(entry), entry);
    guest_sprite_no_shadow();

    /* Mark object as having a sprite, set animation from table */
    ST8(obj + oObjectHeader_Flags, (u8)(LD8(obj + oObjectHeader_Flags) | OBJ_FLAG_HAS_SPRITE));
    u32 anim = LD8(entry + 1);
    ST8(obj + oBattleObject_CurAnim, anim);
    ST8(obj + oBattleObject_CurAnimCopy, anim);
    guest_sprite_set_animation(anim);
    guest_load_animation_data();

    /* Initialize frame timers and palette */
    ST16(obj + oBattleObject_Timer, LD8(entry + 2));
    ST16(obj + oBattleObject_Timer2, 4);
    guest_set_palette(0);

    /* Apply the object's current horizontal flip */
    guest_set_flip(guest_get_flip());

    /* Dispatch toward the target panel and place at panel coordinates */
    u32 target = LD8(entry + 3);
    guest_dispatch_panel_change(
        LD8(obj + oBattleObject_PanelX),
        LD8(obj + oBattleObject_PanelY),
        target);
    guest_set_coords_from_panels();

    /* Allocate collision data; abort on failure */
    u32 col = guest_create_collision();
    if (col == 0)
        return guest_free_object();

    /* Fixed objects (target 0xFF) get 4-wide collision; others get 10 */
    u32 width = (target == NO_TARGET) ? 4 : 0xA;
    guest_setup_collision(col, width, 5, 3);

    /* Activate collision, set generic hit effect, and present */
    ST8(col + 1, 1);
    guest_set_hit_effect(0xFF);
    guest_present_collision();

    /* Spawn sound and transition to update phase */
    guest_play_sound(SPAWN_SFX);
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE_sub_80C6B64);
    return CUR_STATE_UPDATE_sub_80C6B64;
}

/* battle_objectInitFromParamTable_80C6B64(r5 = battle object ptr) -> r0, flags from last callee */
/* register form: original saves r4/r7 via push/pop; helpers pass args through R4/R7
 * which remain modified after callee returns, so restore them here */
Next battle_objectInitFromParamTable_80C6B64(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    R0 = init_object_from_table(R5);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_kind0x16Handler_80C6C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result_battleObject_kind0x16Handler_80C6C14;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_battleObject_kind0x16Handler_80C6C14 call_object_removeCollisionData_battleObject_kind0x16Handler_80C6C14(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_battleObject_kind0x16Handler_80C6C14){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_spawnCollisionEffect_result_battleObject_kind0x16Handler_80C6C14;
/* register form: generated wrapper: object_spawnCollisionEffect has no typed C interface yet */
static inline call_object_spawnCollisionEffect_result_battleObject_kind0x16Handler_80C6C14 call_object_spawnCollisionEffect_battleObject_kind0x16Handler_80C6C14(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_spawnCollisionEffect);
    return (call_object_spawnCollisionEffect_result_battleObject_kind0x16Handler_80C6C14){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_battleObject_kind0x16Handler_80C6C14;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battleObject_kind0x16Handler_80C6C14 call_battle_isBattleOver_battleObject_kind0x16Handler_80C6C14(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battleObject_kind0x16Handler_80C6C14){ R0, R3 };
}

typedef struct { u32 r0, r2; bool c, v; } call_object_getPanelParameters_result_battleObject_kind0x16Handler_80C6C14;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_battleObject_kind0x16Handler_80C6C14 call_object_getPanelParameters_battleObject_kind0x16Handler_80C6C14(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_battleObject_kind0x16Handler_80C6C14){ R0, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_object_clearCollisionRegion_result_battleObject_kind0x16Handler_80C6C14;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_battleObject_kind0x16Handler_80C6C14 call_object_clearCollisionRegion_battleObject_kind0x16Handler_80C6C14(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_battleObject_kind0x16Handler_80C6C14){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8; } call_object_presentCollisionData_result_battleObject_kind0x16Handler_80C6C14;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_battleObject_kind0x16Handler_80C6C14 call_object_presentCollisionData_battleObject_kind0x16Handler_80C6C14(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_battleObject_kind0x16Handler_80C6C14){ R4, R5, R6, R7, R8 };
}

typedef struct { u32 r0, r1, r2, r3, r4; bool z, n, c, v; } call_object_highlightCurrentCollisionPanels_result;
/* register form: generated wrapper: object_highlightCurrentCollisionPanels has no typed C interface yet */
static inline call_object_highlightCurrentCollisionPanels_result call_object_highlightCurrentCollisionPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_highlightCurrentCollisionPanels);
    return (call_object_highlightCurrentCollisionPanels_result){ R0, R1, R2, R3, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PANEL_PARAM_FLAG_10 0x10  /* panel flag the object needs in order to stay alive */

/* Registers the action handler leaves behind that the collision update reads. */
typedef struct {
    u32 r1;
    u32 object;
    u32 r8;
} Kind0x16ActionResult;

/* Run the current action's handler through the jump table.
 * The handler gets the object in r5 and its collision data in r7. */
static Kind0x16ActionResult run_kind0x16_action(u32 action, u32 handler, u32 object,
                                                u32 collision_data) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    R5 = object;
    R7 = collision_data;
    GUEST_CALL_ADDR(handler);
    return (Kind0x16ActionResult){ R1, R5, R8 };
}

/* Per-frame update of battle object kind 0x16 (the Snakearm attack).
 * The object is destroyed once the battle is over or its panel lacks flag 0x10.
 * Otherwise it runs its current action and re-presents its collision region. */
static void update_kind0x16_object(u32 r4, u32 object, u32 r7) {
    u32 self = call_object_removeCollisionData_battleObject_kind0x16Handler_80C6C14(r4, object, r7).r5;
    self = call_object_spawnCollisionEffect_battleObject_kind0x16Handler_80C6C14(self).r5;

    if (call_battle_isBattleOver_battleObject_kind0x16Handler_80C6C14().r0 == 0) {
        u32 panel_x = LD8(self + oBattleObject_PanelX);
        u32 panel_y = LD8(self + oBattleObject_PanelY);

        if (call_object_getPanelParameters_battleObject_kind0x16Handler_80C6C14(panel_x, panel_y).r0 & PANEL_PARAM_FLAG_10) {
            u32 collision_data = LD32(self + oBattleObject_CollisionDataPtr);

            /* something hit the object: drop its collision region */
            if (LD32(collision_data + oCollisionData_FlagsFromCollision) != 0)
                call_object_clearCollisionRegion_battleObject_kind0x16Handler_80C6C14(self);

            /* action is a byte offset into the handler table */
            u32 action = LD8(self + oBattleObject_CurAction);
            u32 handler = LD32(A_off_80C6C58 + action);
            Kind0x16ActionResult after =
                run_kind0x16_action(action, handler, self, collision_data);

            u32 presented = call_object_presentCollisionData_battleObject_kind0x16Handler_80C6C14(after.r1, after.object, after.r8).r5;
            call_object_highlightCurrentCollisionPanels(presented);
            return;
        }
    }

    call_object_clearCollisionRegion_battleObject_kind0x16Handler_80C6C14(self);
    ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
}

/* battleObject_kind0x16Handler_80C6C14(r4, r5 = battle object, r7); r7 is preserved */
Next battleObject_kind0x16Handler_80C6C14(void) {
    u32 saved_r7 = R7;
    update_kind0x16_object(R4, R5, R7);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_kind0x16SnakearmStep_80C6C6A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r5; } call_battle_pickFrontTargetPanel_result;
/* register form: generated wrapper: battle_pickFrontTargetPanel has no typed C interface yet */
static inline call_battle_pickFrontTargetPanel_result call_battle_pickFrontTargetPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickFrontTargetPanel);
    return (call_battle_pickFrontTargetPanel_result){ R0, R1, R2, R5 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_kind0x16SnakearmStep_80C6C6A;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_kind0x16SnakearmStep_80C6C6A call_object_getFrontDirection_battleObject_kind0x16SnakearmStep_80C6C6A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_kind0x16SnakearmStep_80C6C6A){ R0 };
}

typedef struct { u32 r5, r7; } call_battle_spawnBasicObjectKind0x16_80C6CE4_result;
/* register form: generated wrapper: battle_spawnBasicObjectKind0x16_80C6CE4 has no typed C interface yet */
static inline call_battle_spawnBasicObjectKind0x16_80C6CE4_result call_battle_spawnBasicObjectKind0x16_80C6CE4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnBasicObjectKind0x16_80C6CE4);
    return (call_battle_spawnBasicObjectKind0x16_80C6CE4_result){ R5, R7 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_battleObject_kind0x16SnakearmStep_80C6C6A;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_battleObject_kind0x16SnakearmStep_80C6C6A call_sprite_getFrameParameters_battleObject_kind0x16SnakearmStep_80C6C6A(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_battleObject_kind0x16SnakearmStep_80C6C6A){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_object_clearCollisionRegion_result_battleObject_kind0x16SnakearmStep_80C6C6A;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_battleObject_kind0x16SnakearmStep_80C6C6A call_object_clearCollisionRegion_battleObject_kind0x16SnakearmStep_80C6C6A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_battleObject_kind0x16SnakearmStep_80C6C6A){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Result registers of battleObject_kind0x16SnakearmStep_80C6C6A: r1 and r5,
 * plus r4 and r6, which the original restores from the stack before returning. */
typedef struct {
    u32 r1;
    u32 r5;   /* the object pointer as the last callee left it */
    u32 r4;   /* entry value, restored after the spawn call */
    u32 r6;   /* entry value, restored after the spawn call */
} SnakearmStepResult;

/* Picks the target panel (the panel in front for Param1 outside 0x0C..0x0E),
 * spawns the snake-arm object there, and marks the action as 4.
 * Returns the object pointer the spawn call leaves in r5. */
static u32 snakearm_launch(u32 obj, u32 entry_r2) {
    u32 targetX, targetY, spawnR2 = entry_r2;
    u32 param1 = LD8(obj + oBattleObject_Param1);

    if (param1 >= 0xC && param1 <= 0xE) {
        /* Pick a panel in front of the target area. */
        call_battle_pickFrontTargetPanel_result pick = call_battle_pickFrontTargetPanel(obj);
        targetX = pick.r0;
        targetY = pick.r1;
        spawnR2 = pick.r2;
        obj = pick.r5;
    } else {
        /* Spawn one panel ahead of the object's current panel. */
        u32 frontOffset = call_object_getFrontDirection_battleObject_kind0x16SnakearmStep_80C6C6A(obj).r0;
        targetX = frontOffset + LD8(obj + oBattleObject_PanelX);
        targetY = LD8(obj + oBattleObject_PanelY);
    }

    u32 params = LD32(obj + oBattleObject_Params);
    u32 damageDisabler = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    call_battle_spawnBasicObjectKind0x16_80C6CE4_result spawned =
        call_battle_spawnBasicObjectKind0x16_80C6CE4(targetX, targetY, spawnR2, 0,
                                                     params, obj, damageDisabler);
    ST8(spawned.r5 + oBattleObject_CurAction, 4);
    return spawned.r5;
}

/* Per-frame step of the snake arm. entry_r4 and entry_r6 are the values the
 * caller holds; they are handed back unchanged because the original pops them. */
static SnakearmStepResult snakearm_step(u32 obj, u32 entry_r2, u32 entry_r4, u32 entry_r6) {
    SnakearmStepResult out;
    u32 timer;

    /* First step moves the object from phase 0 to phase 1. */
    if (LD8(obj + oBattleObject_CurPhase) == 0)
        ST8(obj + oBattleObject_CurPhase, 1);

    /* Timer is a halfword. Subtract in 32 bits so that a stored 1 reaches
     * zero exactly as the original's sub/strh/bne sequence does. */
    timer = LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, timer);
    if (timer == 0)
        obj = snakearm_launch(obj, entry_r2);

    /* Clear the X position once the sprite frame has bit 0x80 set,
     * and free the collision region. Otherwise r1 is left as 0x80. */
    call_sprite_getFrameParameters_result_battleObject_kind0x16SnakearmStep_80C6C6A frame = call_sprite_getFrameParameters_battleObject_kind0x16SnakearmStep_80C6C6A(obj);
    if ((frame.r0 & 0x80) != 0) {
        ST16(obj + oBattleObject_X16, 0xF0);
        out.r1 = call_object_clearCollisionRegion_battleObject_kind0x16SnakearmStep_80C6C6A(obj).r1;
    } else {
        out.r1 = 0x80;
    }

    out.r5 = obj;
    out.r4 = entry_r4;
    out.r6 = entry_r6;
    return out;
}

/* battleObject_kind0x16SnakearmStep_80C6C6A: r2 r5 -> r1 r5 (r4 and r6 preserved) */
Next battleObject_kind0x16SnakearmStep_80C6C6A(void) {
    /* register form: the spawn wrapper overwrites r4 and r6 with its arguments;
     * the original pops the saved values back, so they are written back here. */
    SnakearmStepResult out = snakearm_step(R5, R2, R4, R6);
    R1 = out.r1;
    R5 = out.r5;
    R4 = out.r4;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_dyingTickDespawn_80C6CBA ── */
/* Field offsets/state constants used here that game.h spells differently
 * (the assembler listing calls them oBattleObject_Param1 /
 * oBattleObject_CurStateActionPhaseAndPhaseInitialized / CUR_STATE_DESTROY):
 *   +0x04: Param1            (u8, per-object behaviour parameter)
 *   +0x08: current state word (CUR_STATE_DESTROY = 8 marks the object dead) */
#define oBattleObject_Param1 4
#define oBattleObject_CurStateActionPhaseAndPhaseInitialized 8
#define CUR_STATE_DESTROY 8

/* battleObject_dyingTickDespawn_80C6CBA(r5 = battle object):
 * Death tick. Objects with Param1 < 12 vanish as soon as their sprite
 * animation reports the end-of-animation bit (0x80); objects with
 * Param1 >= 12 linger for Timer2 more ticks first. Once the trigger fires,
 * the object is parked offscreen (X = 0xF0), its collision region is
 * cleared, and it is marked destroyed. Flags: nz from the last test/mov,
 * c/v carried over from the getFrameParameters call or the timer subtract. */
Next battleObject_dyingTickDespawn_80C6CBA(void) {
    if (LD8(R5 + oBattleObject_Param1) < 0xC) {
        /* Ask the current sprite whether its animation has finished. */
        GUEST_CALL(sprite_getFrameParameters);
        R1 = 0x80;
        SET_FLAGS_NZ(R0 & R1);
        if ((R0 & 0x80) == 0)
            RETURN_TO_CALLER();          /* still animating, keep the object */
    } else {
        /* Linger phase: count Timer2 down to zero before vanishing. */
        u32 timer = LD16(R5 + oBattleObject_Timer2);
        SET_FLAGS_CMP(timer, 1);
        R0 = timer - 1;
        ST16(R5 + oBattleObject_Timer2, R0);
        if (R0 != 0)
            RETURN_TO_CALLER();          /* time not up yet */
    }

    /* Vanish: park offscreen, drop the hitbox, mark the object destroyed. */
    ST16(R5 + oBattleObject_X16, 0xF0);
    GUEST_CALL(object_clearCollisionRegion);
    R0 = CUR_STATE_DESTROY;
    SET_FLAGS_NZ(R0);
    ST32(R5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, R0);
    RETURN_TO_CALLER();
}
