/*
 * npc.c: readable functions of bn6f npc.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── npc_dispatch_809E570 ── */
/* Call an NPC state handler through its code address (the handler takes the NPC in r5). */
static void call_npc_state_handler(u32 handler, u32 npc) { /* register form: calls through a guest code address (noted by the tool) */
    R5 = npc;
    GUEST_CALL_ADDR(handler);
}

/* Run the overworld NPC's current state: init, standard or in-chatbox.
 * CurState is a byte offset into the handler table. */
static void run_npc_state(u32 npc) {
    u8 state = LD8(npc + oOverworldNPCObject_CurState);
    u32 handler = LD32(A_jt_809E580 + state);

    call_npc_state_handler(handler, npc);
}

/* npc_dispatch_809E570(r5 = overworld NPC object) */
Next npc_dispatch_809E570(void) {
    run_npc_state(R5);
    RETURN_TO_CALLER();
}

/* ── npc_init_809E590 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: setNPCScript_809F506 has no typed C interface yet */
static inline void call_setNPCScript_809F506(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(setNPCScript_809F506);
}

typedef struct { u32 r4, r5; } call_sprite_load_result_npc_init_809E590;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_npc_init_809E590 call_sprite_load_npc_init_809E590(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_npc_init_809E590){ R4, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5; bool c, v; } call_sprite_loadAnimationData_result_npc_init_809E590;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_npc_init_809E590 call_sprite_loadAnimationData_npc_init_809E590(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_npc_init_809E590){ R1, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r10, r11; } call_npc_standard_809E5E2_result;
/* register form: generated wrapper: npc_standard_809E5E2 has no typed C interface yet */
static inline call_npc_standard_809E5E2_result call_npc_standard_809E5E2(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(npc_standard_809E5E2);
    return (call_npc_standard_809E5E2_result){ R2, R3, R5, R10, R11 };
}

/* Arguments of the default sprite a new NPC loads before its script picks one. */
enum {
    NPC_INIT_SPRITE_LOAD_MODE = 0x80,
    NPC_INIT_SPRITE_CATEGORY = 0x1C,
    NPC_INIT_SPRITE_INDEX = 0xA0,
};

/* NPC state 0: set up a freshly spawned overworld NPC from the script pointer
 * its spawner left in UnkFlags_60, load the default sprite, and run the
 * standard state once. */
static void init_overworld_npc(u32 npc) {
    call_setNPCScript_809F506(LD32(npc + oOverworldNPCObject_UnkFlags_60), npc);

    ST32(npc + oOverworldNPCObject_HiddenOAMPieces, 0);
    ST32(npc + oOverworldNPCObject_HiddenOAMPiecesUpdate, 0);
    ST8(npc + oOverworldNPCObject_MovementDirection, 0);
    ST8(npc + oOverworldNPCObject_MovementDirectionPrev, 0);
    ST8(npc + oOverworldNPCObject_InteractionLocked, 0);
    ST8(npc + oOverworldNPCObject_MovementCoordOffset, 0);
    ST8(npc + oOverworldNPCObject_PaletteIndex, 0);
    ST32(npc + oOverworldNPCObject_UnkFlags_60, 0);
    ST32(npc + oOverworldNPCObject_LayerPriorityOverride, 0);
    ST32(npc + oOverworldNPCObject_BusyFlag, 0);
    ST32(npc + oOverworldNPCObject_InteractionAreaPtr, 0);
    ST32(npc + oOverworldNPCObject_InteractionAreaHandle, 0);
    ST8(npc + oOverworldNPCObject_CenterOffsetX, 0);
    ST8(npc + oOverworldNPCObject_CenterOffsetY, 0);
    ST8(npc + oOverworldNPCObject_CenterOffsetZ, 0);

    /* 0xFF: no sprite or animation selected yet */
    ST16(npc + oOverworldNPCObject_NPCSprite, 0xFF);
    ST16(npc + oOverworldNPCObject_NPCSpriteUpdate, 0xFF);
    ST8(npc + oOverworldNPCObject_AnimationSelect, 0xFF);
    ST8(npc + oOverworldNPCObject_AnimationSelectUpdate, 0xFF);

    ST8(npc + oOverworldNPCObject_CurState, NPC_CUR_STATE_STANDARD);
    ST8(npc + oOverworldNPCObject_CollisionRadius, 4);
    ST8(npc + oOverworldNPCObject_ZReach, 8);

    call_sprite_load_result_npc_init_809E590 sprite = call_sprite_load_npc_init_809E590(
        NPC_INIT_SPRITE_LOAD_MODE, NPC_INIT_SPRITE_CATEGORY, NPC_INIT_SPRITE_INDEX, npc);
    call_sprite_loadAnimationData_result_npc_init_809E590 anim = call_sprite_loadAnimationData_npc_init_809E590(sprite.r5);
    call_npc_standard_809E5E2(anim.r2, anim.r5);
}

/* npc_init_809E590(r5 = NPC object); r2, r3, r5, r10, r11 are left as the callees leave them */
Next npc_init_809E590(void) {
    init_overworld_npc(R5);
    RETURN_TO_CALLER();
}

/* ── npc_standard_809E5E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: npc_beginChatboxState_809F5FC has no typed C interface yet */
static inline void call_npc_beginChatboxState_809F5FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_beginChatboxState_809F5FC);
}

typedef struct { u32 r2, r5, r10, r11; } call_npc_runPrimaryScript_809ebdc_result;
/* register form: generated wrapper: npc_runPrimaryScript_809ebdc has no typed C interface yet */
static inline call_npc_runPrimaryScript_809ebdc_result call_npc_runPrimaryScript_809ebdc(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(npc_runPrimaryScript_809ebdc);
    return (call_npc_runPrimaryScript_809ebdc_result){ R2, R5, R10, R11 };
}

typedef struct { u32 r2; } call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){ R2 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_npc_standard_809E5E2;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_npc_standard_809E5E2 call_sprite_load_npc_standard_809E5E2(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_npc_standard_809E5E2){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_npc_standard_809E5E2;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_npc_standard_809E5E2 call_sprite_loadAnimationData_npc_standard_809E5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_npc_standard_809E5E2){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_npc_standard_809E5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow_npc_standard_809E5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: sprite_removeShadow has no typed C interface yet */
static inline void call_sprite_removeShadow_npc_standard_809E5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_removeShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_npc_standard_809E5E2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_update_result_npc_standard_809E5E2;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_npc_standard_809E5E2 call_sprite_update_npc_standard_809E5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_npc_standard_809E5E2){ R1, R2, R4, R5 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result call_sprite_setPalette(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result){ R3 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setUnk0x2c_result;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result call_sprite_setUnk0x2c(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r10, r11; } call_npc_createInteractionAreas_809F526_result_npc_standard_809E5E2;
/* register form: generated wrapper: npc_createInteractionAreas_809F526 has no typed C interface yet */
static inline call_npc_createInteractionAreas_809F526_result_npc_standard_809E5E2 call_npc_createInteractionAreas_809F526_npc_standard_809E5E2(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(npc_createInteractionAreas_809F526);
    return (call_npc_createInteractionAreas_809F526_result_npc_standard_809E5E2){ R5, R10, R11 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result call_applyLayerEffectToOWObject_8035694(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_sprite_setPriority_8002E14_result;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result call_sprite_setPriority_8002E14(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result){ R2, R3 };
}

typedef struct { u32 r3; } call_recordCapsule_809F922_result_npc_standard_809E5E2;
/* register form: generated wrapper: recordCapsule_809F922 has no typed C interface yet */
static inline call_recordCapsule_809F922_result_npc_standard_809E5E2 call_recordCapsule_809F922_npc_standard_809E5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(recordCapsule_809F922);
    return (call_recordCapsule_809F922_result_npc_standard_809E5E2){ R3 };
}

/* Run the NPC's current movement/wait action (an NPCCurActionJumptable entry).
 * Register form: the call goes through a code address. Returns r5, the NPC the
 * action leaves selected. */
static u32 run_current_action(u32 action, u32 handler, u32 npc) {
    R0 = action;
    R5 = npc;
    R7 = handler;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Pick the sprite's shadow mode from the NPC's flags. */
static void apply_shadow_mode(u32 npc) {
    u32 flags = LD32(npc + oOverworldNPCObject_UnkFlags_60);

    if (!(flags & OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x80))
        call_sprite_noShadow_npc_standard_809E5E2(npc);       /* shadow attached to the sprite */
    else if (flags & OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x100)
        call_sprite_hasShadow_npc_standard_809E5E2(npc);
    else
        call_sprite_removeShadow_npc_standard_809E5E2(npc);
}

/* Step the script and the current action, then bring the sprite's mirroring,
 * graphics and animation up to date. Returns the NPC pointer (r5). */
static u32 step_script_and_action(u32 npc, u32 script_r2) {
    npc = call_npc_runPrimaryScript_809ebdc(script_r2, npc).r5;

    u32 action = LD8(npc + oOverworldNPCObject_CurAction);
    npc = run_current_action(action, LD32(A_NPCCurActionJumptable + action), npc);

    u32 flags = LD32(npc + oOverworldNPCObject_UnkFlags_60);
    u32 mirrored = (flags & OW_NPC_UNK_FLAGS_60_SPRITE_MIRRORED) ? 1 : 0;
    call_sprite_setFlip(mirrored, npc);

    u32 sprite = LD16(npc + oOverworldNPCObject_NPCSprite);
    if (sprite != LD16(npc + oOverworldNPCObject_NPCSpriteUpdate)) {
        /* the script changed the sprite: load it */
        u32 category = LD32(npc + oOverworldNPCObject_NPCSpriteCategory);
        npc = call_sprite_load_npc_standard_809E5E2(0x80, category, sprite, npc).r5;
        npc = call_sprite_loadAnimationData_npc_standard_809E5E2(npc).r5;
        apply_shadow_mode(npc);
        /* force the animation to be set again */
        ST8(npc + oOverworldNPCObject_AnimationSelectUpdate, 0xFF);
    }

    u32 animation = LD8(npc + oOverworldNPCObject_AnimationSelect);
    if (animation != LD8(npc + oOverworldNPCObject_AnimationSelectUpdate)) {
        call_sprite_setAnimation_npc_standard_809E5E2(animation, npc);
        npc = call_sprite_loadAnimationData_npc_standard_809E5E2(npc).r5;
    }
    return npc;
}

/* Per-frame update of a standard overworld NPC: run its script and action (or
 * the chat reaction if the player started a conversation), update the sprite,
 * rebuild the interaction areas and pick the drawing layer. */
static void update_standard_npc(u32 npc, u32 script_r2) {
    if (LD8(npc + oOverworldNPCObject_ChatTriggered))
        call_npc_beginChatboxState_809F5FC(npc);
    else
        npc = step_script_and_action(npc, script_r2);

    npc = call_sprite_update_npc_standard_809E5E2(npc).r5;

    u32 palette = LD8(npc + oOverworldNPCObject_PaletteIndex);
    u32 r3 = call_sprite_setPalette(palette, npc).r3;

    u32 hidden_pieces = LD32(npc + oOverworldNPCObject_HiddenOAMPieces);
    if (hidden_pieces != LD32(npc + oOverworldNPCObject_HiddenOAMPiecesUpdate))
        r3 = call_sprite_setUnk0x2c(hidden_pieces, npc).r3;

    /* remember what the sprite now shows */
    ST8(npc + oOverworldNPCObject_MovementDirectionPrev,
        LD8(npc + oOverworldNPCObject_MovementDirection));
    ST8(npc + oOverworldNPCObject_AnimationSelectUpdate,
        LD8(npc + oOverworldNPCObject_AnimationSelect));
    ST16(npc + oOverworldNPCObject_NPCSpriteUpdate,
         LD16(npc + oOverworldNPCObject_NPCSprite));
    ST32(npc + oOverworldNPCObject_HiddenOAMPiecesUpdate,
         LD32(npc + oOverworldNPCObject_HiddenOAMPieces));

    npc = call_npc_createInteractionAreas_809F526_npc_standard_809E5E2(r3, npc).r5;

    /* use the override layer if set, else derive it from the NPC's position */
    u32 layer = LD32(npc + oOverworldNPCObject_LayerPriorityOverride);
    if (!layer) {
        call_applyLayerEffectToOWObject_8035694_result effect =
            call_applyLayerEffectToOWObject_8035694(npc + oOverworldNPCObject_Coords);
        layer = effect.r0;
        npc = effect.r5;
    }
    call_sprite_setPriority_8002E14(layer, npc);

    if (LD32(npc + oOverworldNPCObject_UnkFlags_60) & OW_NPC_UNK_FLAGS_60_0x40)
        call_recordCapsule_809F922_npc_standard_809E5E2(npc);
}

/* npc_standard_809E5E2(r5 = NPC object, r2 = passed on to the primary script) */
Next npc_standard_809E5E2(void) {
    update_standard_npc(R5, R2);
    RETURN_TO_CALLER();
}

/* ── npc_waitTimer_809e6c8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: npc_enableScript0x19_809f516 has no typed C interface yet */
static inline void call_npc_enableScript0x19_809f516_npc_waitTimer_809e6c8(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_enableScript0x19_809f516);
}

typedef struct { u32 r5, r10, r11; } call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_waitTimer_809e6c8;
/* register form: generated wrapper: npc_runSecondaryScriptMaybe_809ebf8 has no typed C interface yet */
static inline call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_waitTimer_809e6c8 call_npc_runSecondaryScriptMaybe_809ebf8_npc_waitTimer_809e6c8(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(npc_runSecondaryScriptMaybe_809ebf8);
    return (call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_waitTimer_809e6c8){ R5, R10, R11 };
}

/* Action 0: count the wait timer down; when it runs out, let the script continue.
 * The secondary script runs every frame either way. */
static void wait_timer(u32 r2, u32 npc) {
    u32 timer = LD16(npc + oOverworldNPCObject_Timer) - 1;
    ST16(npc + oOverworldNPCObject_Timer, timer);
    if (timer == 0)
        call_npc_enableScript0x19_809f516_npc_waitTimer_809e6c8(npc);
    call_npc_runSecondaryScriptMaybe_809ebf8_npc_waitTimer_809e6c8(r2, npc);
}

/* npc_waitTimer_809e6c8(r2, r5 = NPC object) -> r5, r10, r11 (as the secondary script leaves them) */
Next npc_waitTimer_809e6c8(void) {
    wait_timer(R2, R5);
    RETURN_TO_CALLER();
}

/* ── npc_doNonCutsceneMovement_809E6DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r10, r11; } call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_doNonCutsceneMovement_809E6DC;
/* register form: generated wrapper: npc_runSecondaryScriptMaybe_809ebf8 has no typed C interface yet */
static inline call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_doNonCutsceneMovement_809E6DC call_npc_runSecondaryScriptMaybe_809ebf8_npc_doNonCutsceneMovement_809E6DC(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(npc_runSecondaryScriptMaybe_809ebf8);
    return (call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_doNonCutsceneMovement_809E6DC){ R5, R10, R11 };
}

/* The r2 and r5 a movement step leaves behind; the secondary script takes them. */
typedef struct {
    u32 r2;
    u32 object;
} NpcStepResult;

/* register form: calls a movement step through its code address and collects the
 * r2/r5 it leaves for the secondary script. */
static NpcStepResult run_npc_movement_step(u32 movement_flag, u32 r2, u32 object, u32 step) {
    NpcStepResult result;

    R0 = movement_flag;
    R2 = r2;
    R5 = object;
    R7 = step;
    GUEST_CALL_ADDR(step);

    result.r2 = R2;
    result.object = R5;
    return result;
}

/* Non-cutscene NPC movement: run the current movement step (init, update, vertical
 * or diagonal, chosen by MovementFlag_0a as a jump table offset), then the NPC's
 * secondary script. */
static void npc_do_non_cutscene_movement(u32 r2, u32 object) {
    u32 movement_flag = LD8(object + oOverworldNPCObject_MovementFlag_0a);
    u32 step = LD32(A_jt_809E6F0 + movement_flag);
    NpcStepResult after_step = run_npc_movement_step(movement_flag, r2, object, step);

    call_npc_runSecondaryScriptMaybe_809ebf8_npc_doNonCutsceneMovement_809E6DC(after_step.r2, after_step.object);
}

/* npc_doNonCutsceneMovement_809E6DC(r2, r5 = NPC object) -> r5, r10, r11 (left by the callee) */
Next npc_doNonCutsceneMovement_809E6DC(void) {
    npc_do_non_cutscene_movement(R2, R5);
    RETURN_TO_CALLER();
}

/* ── npc_nonCutsceneMovementInit_809E704 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_SWI_Div_result;
/* register form: generated wrapper: SWI_Div has no typed C interface yet */
static inline call_SWI_Div_result call_SWI_Div(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_Div);
    return (call_SWI_Div_result){ R0, R2 };
}

typedef struct { u32 r2, r5; } call_npc_rebuildInteractionArea_809F5B0_result;
/* register form: generated wrapper: npc_rebuildInteractionArea_809F5B0 has no typed C interface yet */
static inline call_npc_rebuildInteractionArea_809F5B0_result call_npc_rebuildInteractionArea_809F5B0(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_rebuildInteractionArea_809F5B0);
    return (call_npc_rebuildInteractionArea_809F5B0_result){ R2, R5 };
}

/* Start one walking step (8 pixels) in MovementDirection (0-7; only the odd
 * directions move). Sets the step's target, its length in frames at
 * MovementSpeed and the per-frame deltas, then hands over to the walking
 * update (movement state 4). */
void start_npc_walk_step(u32 npc) {
    /* Target position: {s16 x, s16 y} in pixels, added as 16.16 fixed point */
    u32 step = A_NPCMovementIterationDeltas
             + LD8(npc + oOverworldNPCObject_MovementDirection) * 4;
    ST32(npc + oOverworldNPCObject_NextYBackup,
         LD32(npc + oOverworldNPCObject_X) + ((u32)LDS16(step) << 16));
    ST32(npc + oOverworldNPCObject_Unk_74,
         LD32(npc + oOverworldNPCObject_Y) + ((u32)LDS16(step + 2) << 16));

    /* frames = ceil((0x80000 / speed) / 0x1000) */
    u32 quotient = call_SWI_Div(0x80000, LD8(npc + oOverworldNPCObject_MovementSpeed)).r0;
    ST16(npc + oOverworldNPCObject_Timer, (quotient + 0xFFF) >> 12);

    /* Per-frame delta: {s8 x, s8 y} unit vector scaled by speed */
    u32 unit = A_NPCMovementSubiterationDeltas
             + LD8(npc + oOverworldNPCObject_MovementDirection) * 2;
    u32 speed = LD8(npc + oOverworldNPCObject_MovementSpeed);
    ST32(npc + oOverworldNPCObject_DeltaX, ((u32)LDS8(unit) * speed) << 12);
    ST32(npc + oOverworldNPCObject_DeltaY, ((u32)LDS8(unit + 1) * speed) << 12);
    ST32(npc + oOverworldNPCObject_DeltaZ, 0);

    ST8(npc + oOverworldNPCObject_MovementFlag_0a, 4);

    /* Position after the first frame */
    u32 delta_x = LD32(npc + oOverworldNPCObject_DeltaX);
    ST32(npc + oOverworldNPCObject_NextX, LD32(npc + oOverworldNPCObject_X) + delta_x);
    u32 delta_y = LD32(npc + oOverworldNPCObject_DeltaY);
    ST32(npc + oOverworldNPCObject_NextY, LD32(npc + oOverworldNPCObject_Y) + delta_y);
    u32 delta_z = LD32(npc + oOverworldNPCObject_DeltaZ);
    ST32(npc + oOverworldNPCObject_NextZ, LD32(npc + oOverworldNPCObject_Z) + delta_z);

    call_npc_rebuildInteractionArea_809F5B0(npc);
}

/* npc_nonCutsceneMovementInit_809E704(r5 = NPC object) -> r2, r5 as left by
 * npc_rebuildInteractionArea_809F5B0 */
Next npc_nonCutsceneMovementInit_809E704(void) {
    start_npc_walk_step(R5);
    RETURN_TO_CALLER();
}

/* ── npc_nonCutsceneMovementUpdate_809E7D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 enable_npc_script_0x19(u32 npc);
/* generated wrapper: npc_enableScript0x19_809f516 calls its typed function enable_npc_script_0x19 directly (C values, no guest registers) */
static inline void call_npc_enableScript0x19_809f516_npc_nonCutsceneMovementUpdate_809E7D8(u32 npc) {
    enable_npc_script_0x19(npc);
}

void start_npc_walk_step(u32 npc);
/* generated wrapper: npc_nonCutsceneMovementInit_809E704 calls its typed function start_npc_walk_step directly (C values, no guest registers) */
static inline void call_npc_nonCutsceneMovementInit_809E704(u32 npc) {
    start_npc_walk_step(npc);
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_checkZCoordModifiers_8031612_result_npc_nonCutsceneMovementUpdate_809E7D8;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_npc_nonCutsceneMovementUpdate_809E7D8 call_checkZCoordModifiers_8031612_npc_nonCutsceneMovementUpdate_809E7D8(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_npc_nonCutsceneMovementUpdate_809E7D8){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r5; } call_npc_rebuildInteractionArea_809F5B0_result_npc_nonCutsceneMovementUpdate_809E7D8;
/* register form: generated wrapper: npc_rebuildInteractionArea_809F5B0 has no typed C interface yet */
static inline call_npc_rebuildInteractionArea_809F5B0_result_npc_nonCutsceneMovementUpdate_809E7D8 call_npc_rebuildInteractionArea_809F5B0_npc_nonCutsceneMovementUpdate_809E7D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_rebuildInteractionArea_809F5B0);
    return (call_npc_rebuildInteractionArea_809F5B0_result_npc_nonCutsceneMovementUpdate_809E7D8){ R2, R5 };
}

/* The assembly builds this mask as OW_NPC_UNK_FLAGS_60_0x20 << 4. NPCs with it set keep their Z. */
#define NPC_FLAGS_60_KEEP_Z (OW_NPC_UNK_FLAGS_60_0x20 << 4)

/* register form: the build declares no call_ wrapper for this callee, so the call
 * is made here. Returns nonzero if the NPC is blocked this frame. */
static u32 check_npc_blocked(u32 npc) {
    R5 = npc;
    GUEST_CALL(npc_overworld_CheckStateFlags50000_809F638);
    return R0;
}

/* The current step's frames have run out: land exactly on its target, then
 * start the next step or end the walk. */
static void finish_npc_step(u32 npc) {
    ST32(npc + oOverworldNPCObject_X, LD32(npc + oOverworldNPCObject_NextYBackup));
    ST32(npc + oOverworldNPCObject_Y, LD32(npc + oOverworldNPCObject_Unk_74));

    u32 steps_left = LD8(npc + oOverworldNPCObject_MovementDistance) - 1;
    ST8(npc + oOverworldNPCObject_MovementDistance, steps_left);

    if (steps_left == 0)
        call_npc_enableScript0x19_809f516_npc_nonCutsceneMovementUpdate_809E7D8(npc);          /* walk finished */
    else
        call_npc_nonCutsceneMovementInit_809E704(npc);   /* next step */
}

/* Advance Next* by one frame's movement and, unless the NPC keeps its own Z,
 * put it at the ground height found there. */
static void advance_npc_target(u32 npc) {
    u32 next_x = LD32(npc + oOverworldNPCObject_NextX) + LD32(npc + oOverworldNPCObject_DeltaX);
    ST32(npc + oOverworldNPCObject_NextX, next_x);
    u32 next_y = LD32(npc + oOverworldNPCObject_NextY) + LD32(npc + oOverworldNPCObject_DeltaY);
    ST32(npc + oOverworldNPCObject_NextY, next_y);

    if (!(LD32(npc + oOverworldNPCObject_UnkFlags_60) & NPC_FLAGS_60_KEEP_Z)) {
        u32 ground = call_checkZCoordModifiers_8031612_npc_nonCutsceneMovementUpdate_809E7D8(npc + oOverworldNPCObject_Coords).r0;
        u32 z = ground << 16;
        ST32(npc + oOverworldNPCObject_Z, z);
        ST32(npc + oOverworldNPCObject_NextZ, z);
    }
}

/* Per-frame update of a walking NPC outside cutscenes. A blocked NPC does not
 * move this frame; NPCs with collision disabled are never checked for that. */
static void update_npc_walk(u32 npc) {
    u32 flags60 = LD32(npc + oOverworldNPCObject_UnkFlags_60);
    if (!(flags60 & OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION_0x10)) {
        if (check_npc_blocked(npc) != 0) {
            call_npc_rebuildInteractionArea_809F5B0_npc_nonCutsceneMovementUpdate_809E7D8(npc);
            return;
        }
    }

    /* Move to the position prepared last frame. */
    ST32(npc + oOverworldNPCObject_X, LD32(npc + oOverworldNPCObject_NextX));
    ST32(npc + oOverworldNPCObject_Y, LD32(npc + oOverworldNPCObject_NextY));
    ST32(npc + oOverworldNPCObject_Z, LD32(npc + oOverworldNPCObject_NextZ));

    u32 frames_left = LD16(npc + oOverworldNPCObject_Timer) - 1;
    ST16(npc + oOverworldNPCObject_Timer, frames_left);
    if (frames_left == 0) {
        finish_npc_step(npc);
        return;
    }

    advance_npc_target(npc);
    call_npc_rebuildInteractionArea_809F5B0_npc_nonCutsceneMovementUpdate_809E7D8(npc);
}

/* npc_nonCutsceneMovementUpdate_809E7D8(r5 = NPC object) */
Next npc_nonCutsceneMovementUpdate_809E7D8(void) {
    update_npc_walk(R5);
    RETURN_TO_CALLER();
}

/* ── npc_doHopMovement_809e8cc ── */
/*
 * npc_doHopMovement_809e8cc — run one step of an overworld NPC's hop/leap movement.
 *
 * The NPC's oOverworldNPCObject_MovementFlag_0a byte selects one of six handlers
 * (init/update × hop/leap/diagonal leap) through a jump table; the raw byte is used
 * directly as a byte offset, so the stored values are 0, 4, 8, 12, 16, 20.
 * Afterwards the NPC's secondary script callback always runs.
 */

#define HANDLER_ENTRY_BYTES 4    /* each jump table entry is one u32 */

/* The six movement handlers as indexes into jt_809E8E0. The movement flag byte is
 * the entry's byte offset: index * HANDLER_ENTRY_BYTES. */
enum {
    MOVEMENT_HOP_INIT,
    MOVEMENT_HOP_UPDATE,
    MOVEMENT_LEAP_INIT,
    MOVEMENT_LEAP_UPDATE,
    MOVEMENT_DIAGONAL_LEAP_INIT,
    MOVEMENT_DIAGONAL_LEAP_UPDATE,
};

/* register form: calls npc_initHopMovement_809e8fc outside this file, which has no typed C interface yet */
static void call_npc_initHopMovement(u32 flag, u32 handler) {
    R0 = flag;              /* the movement flag byte, as the original passes it */
    R7 = handler;           /* original leaves the table entry in r7 across the call */
    GUEST_CALL(npc_initHopMovement_809e8fc);
}

/* register form: calls npc_updateHopMovement_809e916 outside this file, which has no typed C interface yet */
static void call_npc_updateHopMovement(u32 flag, u32 handler) {
    R0 = flag;
    R7 = handler;
    GUEST_CALL(npc_updateHopMovement_809e916);
}

/* register form: calls npc_initLeapMovement_809e944 outside this file, which has no typed C interface yet */
static void call_npc_initLeapMovement(u32 flag, u32 handler) {
    R0 = flag;
    R7 = handler;
    GUEST_CALL(npc_initLeapMovement_809e944);
}

/* register form: calls npc_updateLeapMovement_809e95e outside this file, which has no typed C interface yet */
static void call_npc_updateLeapMovement(u32 flag, u32 handler) {
    R0 = flag;
    R7 = handler;
    GUEST_CALL(npc_updateLeapMovement_809e95e);
}

/* register form: calls npc_initDiagonalLeapMovement_809e9c0 outside this file, which has no typed C interface yet */
static void call_npc_initDiagonalLeapMovement(u32 flag, u32 handler) {
    R0 = flag;
    R7 = handler;
    GUEST_CALL(npc_initDiagonalLeapMovement_809e9c0);
}

/* register form: calls npc_updateDiagonalLeapMovement_809e9da outside this file, which has no typed C interface yet */
static void call_npc_updateDiagonalLeapMovement(u32 flag, u32 handler) {
    R0 = flag;
    R7 = handler;
    GUEST_CALL(npc_updateDiagonalLeapMovement_809e9da);
}

/* register form: calls npc_runSecondaryScriptMaybe_809ebf8 outside this file, which has no typed C interface yet */
static void run_secondary_script_maybe_npc_doHopMovement_809e8cc(void) {
    /* r0 still holds whatever the movement handler left; the original passes it on unchanged */
    GUEST_CALL(npc_runSecondaryScriptMaybe_809ebf8);
}

/* Run the movement handler selected by the NPC's movement flag, then its secondary
 * script. Returns nothing: no caller of npc_doHopMovement_809e8cc reads its r0 or
 * flags (its contract), which stay as npc_runSecondaryScriptMaybe_809ebf8 left them. */
static void npc_doHopMovement(OverworldNPCObject *npc) {
    u32 movement_flag = npc->MovementFlag_0a;

    /* Only the six byte offsets below select a handler. The original reads the table
     * entry before the switch for every value; for any other value that read is unused,
     * and jumping through it would only reach unrelated ROM, which cannot happen in
     * practice, so nothing is called. */
    switch (movement_flag) {
    case MOVEMENT_HOP_INIT * HANDLER_ENTRY_BYTES:
        call_npc_initHopMovement(movement_flag, jt_809E8E0[MOVEMENT_HOP_INIT]);
        break;
    case MOVEMENT_HOP_UPDATE * HANDLER_ENTRY_BYTES:
        call_npc_updateHopMovement(movement_flag, jt_809E8E0[MOVEMENT_HOP_UPDATE]);
        break;
    case MOVEMENT_LEAP_INIT * HANDLER_ENTRY_BYTES:
        call_npc_initLeapMovement(movement_flag, jt_809E8E0[MOVEMENT_LEAP_INIT]);
        break;
    case MOVEMENT_LEAP_UPDATE * HANDLER_ENTRY_BYTES:
        call_npc_updateLeapMovement(movement_flag, jt_809E8E0[MOVEMENT_LEAP_UPDATE]);
        break;
    case MOVEMENT_DIAGONAL_LEAP_INIT * HANDLER_ENTRY_BYTES:
        call_npc_initDiagonalLeapMovement(movement_flag, jt_809E8E0[MOVEMENT_DIAGONAL_LEAP_INIT]);
        break;
    case MOVEMENT_DIAGONAL_LEAP_UPDATE * HANDLER_ENTRY_BYTES:
        call_npc_updateDiagonalLeapMovement(movement_flag, jt_809E8E0[MOVEMENT_DIAGONAL_LEAP_UPDATE]);
        break;
    default:
        break;
    }

    run_secondary_script_maybe_npc_doHopMovement_809e8cc();
}

/* npc_doHopMovement_809e8cc(r5 = overworld NPC object) -> nothing callers read */
Next npc_doHopMovement_809e8cc(void) {
    npc_doHopMovement(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_initHopMovement_809e8fc ── */
/* Movement flag value that puts an NPC into the hop state. */
#define NPC_MOVEMENT_FLAG_HOP 4

/* Start an NPC's hop: set the hop speed deltas, lock interaction, and set the movement flag to hop. */
static void npc_init_hop_movement(OverworldNPCObject *npc) {
    u32 speed = npc->MovementSpeed;
    npc->HopDeltaCompounded = speed << 12;

    /* signed byte at offset 5 is the per-frame hop delta */
    s32 hop_delta = (s8)npc->MovementDistance;
    npc->HopDelta = hop_delta << 12;

    npc->InteractionLocked = 1;
    npc->MovementFlag_0a = NPC_MOVEMENT_FLAG_HOP;
}

/* npc_initHopMovement_809e8fc(r5 = NPC object) */
Next npc_initHopMovement_809e8fc(void) {
    npc_init_hop_movement(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_updateHopMovement_809e916 ── */
/* register form: calls checkZCoordModifiers_8031612 outside this file, which has no typed C interface yet */
static u32 get_ground_z(u32 coords_addr) {
    R0 = coords_addr;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return R0;
}

/* register form: calls npc_enableScript0x19_809f516 outside this file, which has no typed C interface yet */
static u32 fire_hop_completion(u32 npc_ptr) {
    R0 = 0;
    GUEST_CALL(npc_enableScript0x19_809f516);
    return R0;
}

/* HopResult: exit register values for the non-finished path.
 * For the finished path, r0 comes from the callee, r1/r2 are the same as here. */
typedef struct {
    u32 r0;          /* non-finished: new_z;  finished: callee return */
    u32 r1;          /* current Z (same both paths) */
    u32 r2;          /* ground_scaled (same both paths) */
    u32 cmp_a;       /* for SET_FLAGS_CMP */
    u32 cmp_b;
} HopResult;

/* Advance one hop-movement frame for the NPC at npc_ptr.
 * Accumulates hopDelta into hopDeltaCompounded, adds to Z.
 * If new Z is below ground (signed <), the hop lands: Z snaps to ground,
 * interaction is unlocked, and the completion script fires.
 * Otherwise Z is simply stored for the next frame. */
static HopResult hop_advance(OverworldNPCObject *npc_ptr) {
    /* Ground-level Z scaled into the NPC's fixed-point coordinate space */
    u32 ground_scaled = get_ground_z((uintptr_t)npc_ptr + oOverworldNPCObject_Coords) << 16;

    /* Compound the per-frame delta into the running total */
    u32 hop_compounded = npc_ptr->HopDeltaCompounded
                       + npc_ptr->HopDelta;
    npc_ptr->HopDeltaCompounded = hop_compounded;

    /* Apply compounded delta to the current Z */
    u32 current_z = LD32((uintptr_t)npc_ptr + oOverworldNPCObject_Z);
    u32 new_z = hop_compounded + current_z;

    HopResult res;
    res.r1 = current_z;
    res.r2 = ground_scaled;
    res.cmp_a = new_z;
    res.cmp_b = ground_scaled;

    if ((s32)(new_z - ground_scaled) < 0) {
        /* Hop finished: snap Z to ground, unlock interaction, fire script */
        ST32((uintptr_t)npc_ptr + oOverworldNPCObject_Z, ground_scaled);
        npc_ptr->InteractionLocked = 0;
        res.r0 = fire_hop_completion((uintptr_t)npc_ptr);
    } else {
        /* Hop continues: store intermediate Z */
        ST32((uintptr_t)npc_ptr + oOverworldNPCObject_Z, new_z);
        res.r0 = new_z;
    }

    return res;
}

/* npc_updateHopMovement_809e916(r5 = NPC object pointer) -> r0 r1 r2 nzcv */
Next npc_updateHopMovement_809e916(void) {
    HopResult r = hop_advance(G(OverworldNPCObject, R5));
    R0 = r.r0;
    R1 = r.r1;
    R2 = r.r2;
    SET_FLAGS_CMP(r.cmp_a, r.cmp_b);
    RETURN_TO_CALLER();
}

/* ── npc_initLeapMovement_809e944 ── */
#define LEAP_MOVEMENT_FLAG 0xC

/* Set up an overworld NPC's leap: convert its movement speed and distance into
 * hop deltas, lock interaction and set the movement flag.
 * Returns the signed movement distance. */
static s32 init_leap_movement(Rec_init_leap_movement_npc *npc) {
    u32 speed = npc->MovementSpeed;
    npc->HopDeltaCompounded = speed << 12;

    s32 distance = npc->MovementDistance;
    npc->HopDelta = distance << 12;

    npc->InteractionLocked = 1;
    npc->MovementFlag_0a = LEAP_MOVEMENT_FLAG;
    return distance;
}

/* npc_initLeapMovement_809e944(r5 = overworld NPC object) -> r0, r3, nz, c */
Next npc_initLeapMovement_809e944(void) {
    s32 distance = init_leap_movement(G(Rec_init_leap_movement_npc, R5));
    R0 = LEAP_MOVEMENT_FLAG;
    R3 = oOverworldNPCObject_MovementDistance;
    SET_FLAGS_NZ(R0);
    /* register form: callers read C, and V must keep its entry value; the ADD/CMP
     * flag macros overwrite V, so only C is written here. C is the last bit shifted
     * out of distance << 12, which is the sign of the distance. */
    cpu.c = (u32)distance >> 31;
    RETURN_TO_CALLER();
}

/* ── npc_updateLeapMovement_809e95e ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result_npc_updateLeapMovement_809e95e;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_npc_updateLeapMovement_809e95e call_checkZCoordModifiers_8031612_npc_updateLeapMovement_809e95e(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_npc_updateLeapMovement_809e95e){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; bool z, n; } call_npc_enableScript0x19_809f516_result_npc_updateLeapMovement_809e95e;
/* register form: generated wrapper: npc_enableScript0x19_809f516 has no typed C interface yet */
static inline call_npc_enableScript0x19_809f516_result_npc_updateLeapMovement_809e95e call_npc_enableScript0x19_809f516_npc_updateLeapMovement_809e95e(OverworldNPCObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_enableScript0x19_809f516);
    return (call_npc_enableScript0x19_809f516_result_npc_updateLeapMovement_809e95e){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 r0;          /* new Z, or what the script enable left behind on landing */
    u32 previousZ;   /* Z before this step */
    u32 floorZ;      /* ground height under the NPC, 16.16 */
    u32 newZ;        /* Z after this step's hop delta */
    u32 nzValue;     /* value whose N/Z match the flags on return */
} NpcLeapResult;

/* One frame of an overworld NPC's leap: move along the leap direction, apply the
 * accelerating hop delta to Z, and land once Z drops below the floor. */
static NpcLeapResult update_npc_leap(OverworldNPCObject *npc) {
    NpcLeapResult result;

    result.floorZ = call_checkZCoordModifiers_8031612_npc_updateLeapMovement_809e95e((u32)(uintptr_t)npc + oOverworldNPCObject_Coords).r0 << 16;

    /* Table entry: which coordinate to move, and whether to subtract or add. */
    Rec_NPCLeapDirectionTable *entry = G(Rec_NPCLeapDirectionTable, A_NPCLeapDirectionTable + (u32)npc->Undetected_06 * 2);
    u32 axisOffset = entry->unk_00;
    u32 isNegative = entry->unk_01;
    u32 step = npc->MovementCoordOffset;

    if (isNegative != 0)
        ST16((u32)(uintptr_t)npc + axisOffset, LD16((u32)(uintptr_t)npc + axisOffset) - step);
    else
        ST16((u32)(uintptr_t)npc + axisOffset, LD16((u32)(uintptr_t)npc + axisOffset) + step);

    u32 compounded = npc->HopDeltaCompounded
                   + npc->HopDelta;
    npc->HopDeltaCompounded = compounded;

    result.previousZ = LD32((u32)(uintptr_t)npc + oOverworldNPCObject_Z);
    result.newZ = compounded + result.previousZ;

    if ((s32)(result.newZ - result.floorZ) < 0) {
        /* Landed: snap to the floor, unlock interaction and resume the script. */
        ST32((u32)(uintptr_t)npc + oOverworldNPCObject_Z, result.floorZ);
        npc->InteractionLocked = 0;
        call_npc_enableScript0x19_809f516_result_npc_updateLeapMovement_809e95e script = call_npc_enableScript0x19_809f516_npc_updateLeapMovement_809e95e(npc);
        result.r0 = script.r0;
        result.nzValue = script.n ? 0x80000000u : (script.z ? 0u : 1u);
    } else {
        ST32((u32)(uintptr_t)npc + oOverworldNPCObject_Z, result.newZ);
        result.r0 = result.newZ;
        result.nzValue = result.newZ - result.floorZ;
    }
    return result;
}

/* npc_updateLeapMovement_809e95e(r5 = overworld NPC object) */
Next npc_updateLeapMovement_809e95e(void) {
    NpcLeapResult result = update_npc_leap(G(OverworldNPCObject, R5));
    R0 = result.r0;
    R1 = result.previousZ;
    R2 = result.floorZ;
    R3 = oOverworldNPCObject_MovementCoordOffset;
    SET_FLAGS_CMP(result.newZ, result.floorZ);   /* C and V come from the landing compare */
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── npc_initDiagonalLeapMovement_809e9c0 ── */
/* Start an overworld NPC's diagonal leap: set its Z and Y velocities,
 * lock interaction with it and switch its movement flag. */
static void init_diagonal_leap_movement(u32 npc) {
    u32 speed = LD8(npc + oOverworldNPCObject_MovementSpeed);
    s32 distance;

    ST32(npc + oOverworldNPCObject_DeltaZ, speed << 12);

    /* the distance is signed: it gives the direction of travel along Y */
    distance = LDS8(npc + oOverworldNPCObject_MovementDistance);
    ST32(npc + oOverworldNPCObject_DeltaY, (u32)distance << 12);

    ST8(npc + oOverworldNPCObject_InteractionLocked, TRUE);
    ST8(npc + oOverworldNPCObject_MovementFlag_0a, 0x14);
}

/* npc_initDiagonalLeapMovement_809e9c0(r5 = overworld NPC object) */
Next npc_initDiagonalLeapMovement_809e9c0(void) {
    init_diagonal_leap_movement(R5);
    RETURN_TO_CALLER();
}

/* ── npc_updateDiagonalLeapMovement_809e9da ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result call_checkZCoordModifiers_8031612(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; bool z, n; } call_npc_enableScript0x19_809f516_result;
/* register form: generated wrapper: npc_enableScript0x19_809f516 has no typed C interface yet */
static inline call_npc_enableScript0x19_809f516_result call_npc_enableScript0x19_809f516_npc_updateDiagonalLeapMovement_809e9da(OverworldNPCObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_enableScript0x19_809f516);
    return (call_npc_enableScript0x19_809f516_result){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* npc_updateDiagonalLeapMovement_809e9da: 0809E9DA-0809EA3C THUMB, bn6f npc.s:786
 *
 * Advances an NPC's diagonal leap by one frame: nudges one screen coordinate
 * by the movement step, accumulates the hop delta into Z, and when the hop
 * is finished (compounded delta <= 0) ends the leap and re-enables the NPC's
 * script.
 */

/* Table of {coordinate field, direction} pairs, indexed by Undetected_06.
 * Direction 0 = add the step, 1 = subtract it. */
#define LEAP_TABLE A_byte_809EA34

typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    /* The original's last flag-setting instruction is an ADDS of flag_a + flag_b. */
    u32 flag_a;
    u32 flag_b;
} LeapUpdateResult;

static LeapUpdateResult update_diagonal_leap(OverworldNPCObject *npc) {
    LeapUpdateResult out;

    /* The Z-coordinate check result is pushed and popped back into r2 unchanged. */
    u32 z_check = call_checkZCoordModifiers_8031612((u32)(uintptr_t)npc + oOverworldNPCObject_Coords).r0;
    u32 z_check_shifted = z_check << 16;

    /* Move the coordinate chosen by the leap table by one step, down or up. */
    Rec_byte_809EA34 *table_entry = G(Rec_byte_809EA34, LEAP_TABLE + (u32)npc->Undetected_06 * 2);
    u32 field_offset = table_entry->unk_00;
    u32 decrease = table_entry->unk_01;
    u32 step = npc->MovementCoordOffset;

    u16 *coord_addr = G(u16, (u32)(uintptr_t)npc + field_offset);
    u16 coord = *coord_addr;
    if (decrease != 0)
        coord = (u16)(coord - step);
    else
        coord = (u16)(coord + step);
    *coord_addr = coord;

    /* Accumulate the hop delta. */
    u32 hop_delta = npc->HopDelta;
    u32 compounded = npc->HopDeltaCompounded + hop_delta;
    npc->HopDeltaCompounded = compounded;

    out.r2 = z_check_shifted;
    out.r3 = oOverworldNPCObject_MovementCoordOffset;

    if ((s32)compounded > 0) {
        /* Still hopping: raise Z by the compounded delta. The last flag-setting
         * instruction is ADDS(compounded, old Z). */
        u32 old_z = LD32((u32)(uintptr_t)npc + oOverworldNPCObject_Z);
        u32 new_z = compounded + old_z;
        ST32((u32)(uintptr_t)npc + oOverworldNPCObject_Z, new_z);

        out.r0 = new_z;
        out.r1 = old_z;
        out.flag_a = compounded;
        out.flag_b = old_z;
    } else {
        /* Hop finished: unlock interaction and re-enable the NPC's script.
         * Before the callee runs, the original's flags are C=1, V=0 (from
         * CMP r0, #0 with r0 <= 0). The callee sets N and Z. r1 keeps the hop
         * delta it held. The flags are encoded as an ADDS whose result gives
         * the same N and Z, with C=1 and V=0. */
        call_npc_enableScript0x19_809f516_result enable;
        npc->InteractionLocked = 0;
        enable = call_npc_enableScript0x19_809f516_npc_updateDiagonalLeapMovement_809e9da(npc);

        out.r0 = enable.r0;
        out.r1 = hop_delta;
        out.flag_a = 0xFFFFFFFFu;
        if (enable.z)
            out.flag_b = 1u;             /* sum 0: Z set */
        else if (enable.n)
            out.flag_b = 0x80000001u;    /* sum 0x80000000: N set */
        else
            out.flag_b = 2u;             /* sum 1: N and Z clear */
    }
    return out;
}

/* npc_updateDiagonalLeapMovement_809e9da(r5 = npc) -> r0, r1, r2, r3, flags */
Next npc_updateDiagonalLeapMovement_809e9da(void) {
    LeapUpdateResult res = update_diagonal_leap(G(OverworldNPCObject, R5));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── npc_waitAnimFrame_809ea3c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 frameId, frameParam1, frameParam2, frameParam3; bool carry, overflow; } call_sprite_getFrameParameters_result;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result call_sprite_getFrameParameters(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: npc_enableScript0x19_809f516 has no typed C interface yet */
static inline void call_npc_enableScript0x19_809f516(OverworldNPCObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_enableScript0x19_809f516);
}

typedef struct { u32 npcAddr, toolkitAddr, scriptState; } call_npc_runSecondaryScriptMaybe_809ebf8_result;
/* register form: generated wrapper: npc_runSecondaryScriptMaybe_809ebf8 has no typed C interface yet */
static inline call_npc_runSecondaryScriptMaybe_809ebf8_result call_npc_runSecondaryScriptMaybe_809ebf8(u32 r2, OverworldNPCObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_runSecondaryScriptMaybe_809ebf8);
    return (call_npc_runSecondaryScriptMaybe_809ebf8_result){ R5, R10, R11 };
}

enum {
    MOVEMENT_FLAG_AWAITING_FRAME = 4,   /* the wait for the target frame has started */
    FRAME_TARGET_MASK_BITS = 0xC0       /* any of these set: the target is a bit mask */
};

/* Wait for an NPC's sprite to reach a target animation frame.
 * On the first run, only mark the NPC as waiting. After that, read the target word:
 * - if it has mask bits set, any matching bit in the current frame parameter
 *   fires script 0x19;
 * - otherwise it is an exact frame number that must match.
 * In every case it then hands off to the secondary script runner, which gets the
 * caller's argument on the first run, or a sprite frame parameter afterwards. */
static void npc_wait_anim_frame(OverworldNPCObject *npc, u32 secondaryArg) {
    OverworldNPCObject *npcAddr = npc;

    if (npc->MovementFlag_0a == 0) {
        npc->MovementFlag_0a = MOVEMENT_FLAG_AWAITING_FRAME;
    } else {
        u32 target = npc->Unk_80;
        call_sprite_getFrameParameters_result frame = call_sprite_getFrameParameters((u32)(uintptr_t)npcAddr);
        bool reached;

        secondaryArg = frame.frameParam2;
        if (target & FRAME_TARGET_MASK_BITS)
            reached = (frame.frameId & target) != 0;   /* frame bit mask */
        else
            reached = frame.frameId == target;         /* exact frame number */

        if (reached)
            call_npc_enableScript0x19_809f516(npcAddr);
    }
    call_npc_runSecondaryScriptMaybe_809ebf8(secondaryArg, npcAddr);
}

/* npc_waitAnimFrame_809ea3c(r2, r5 = NPC object, r10) -> r5 r10 r11 (from the secondary script runner) */
Next npc_waitAnimFrame_809ea3c(void) {
    npc_wait_anim_frame(G(OverworldNPCObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── npc_runNativeCallback_809ea74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r10, r11; } call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_runNativeCallback_809ea74;
/* register form: generated wrapper: npc_runSecondaryScriptMaybe_809ebf8 has no typed C interface yet */
static inline call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_runNativeCallback_809ea74 call_npc_runSecondaryScriptMaybe_809ebf8_npc_runNativeCallback_809ea74(u32 r2, OverworldNPCObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_runSecondaryScriptMaybe_809ebf8);
    return (call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_runNativeCallback_809ea74){ R5, R10, R11 };
}

/* Run an overworld NPC's native (C/ASM) callback, then its secondary script.
 * r5, r10 and r11 are left as the secondary script runner leaves them. */
/* register form: the callback is reached through a code address, and whatever it
 * leaves in r2 and r5 is handed straight on to the secondary script runner. */
static void run_npc_native_callback(OverworldNPCObject *npc) {
    u32 callback = LD32((u32)(uintptr_t)npc + oOverworldNPCObject_Undetected_7c);

    GUEST_CALL_ADDR(callback);                       /* r2 and r5 pass through from entry */
    call_npc_runSecondaryScriptMaybe_809ebf8_npc_runNativeCallback_809ea74(R2, G(OverworldNPCObject, R5));
}

/* npc_runNativeCallback_809ea74(r2, r5 = NPC object) -> r5, r10, r11 */
Next npc_runNativeCallback_809ea74(void) {
    run_npc_native_callback(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_waitCutsceneVar_809ea82 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: npc_enableScript0x19_809f516 has no typed C interface yet */
static inline void call_npc_enableScript0x19_809f516_npc_waitCutsceneVar_809ea82(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_enableScript0x19_809f516);
}

typedef struct { u32 r5, r10, r11; } call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_waitCutsceneVar_809ea82;
/* register form: generated wrapper: npc_runSecondaryScriptMaybe_809ebf8 has no typed C interface yet */
static inline call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_waitCutsceneVar_809ea82 call_npc_runSecondaryScriptMaybe_809ebf8_npc_waitCutsceneVar_809ea82(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(npc_runSecondaryScriptMaybe_809ebf8);
    return (call_npc_runSecondaryScriptMaybe_809ebf8_result_npc_waitCutsceneVar_809ea82){ R5, R10, R11 };
}

/* Cutscene NPC wait step: once cutscene variable N reaches the value V stored in
 * the NPC object, enable its script 0x19. Its secondary script runs either way.
 * The registers the secondary script leaves behind (r5, r10, r11) pass straight
 * through to the caller. */
static void npc_wait_cutscene_var(u32 r2, u32 npc) {
    u32 cutsceneState = LD32(A_eToolkit + oToolkit_CutsceneStatePtr);
    u32 varIndex = LD32(npc + oOverworldNPCObject_CutsceneVarIndexToWaitFor);
    u32 awaitedValue = LD32(npc + oOverworldNPCObject_CutsceneVarValueToWaitFor);

    if (LD8(cutsceneState + varIndex) == awaitedValue)
        call_npc_enableScript0x19_809f516_npc_waitCutsceneVar_809ea82(npc);

    call_npc_runSecondaryScriptMaybe_809ebf8_npc_waitCutsceneVar_809ea82(r2, npc);
}

/* npc_waitCutsceneVar_809ea82(r2, r5 = overworld NPC object) -> r5, r10, r11 */
Next npc_waitCutsceneVar_809ea82(void) {
    u32 saved_r4 = R4, saved_r7 = R7;   /* the original pushes and pops r4, r7 */
    npc_wait_cutscene_var(R2, R5);
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── npc_waitMysteryDataTaken_809eaa0 ── */
/* register form: calls TestEventFlag outside this file, which has no typed C interface yet */
static bool event_flag_set_npc_waitMysteryDataTaken_809eaa0(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG();          /* TestEventFlag: Z set if the flag is clear */
}

/* register form: calls npc_enableScript0x19_809f516 outside this file, which has no typed C interface yet */
static void npc_enable_script19(void) {
    GUEST_CALL(npc_enableScript0x19_809f516);
}

/* register form: calls sprite_load outside this file, which has no typed C interface yet */
void call_sprite_load(u32 tileset, u32 attr, u32 anim) {
    R0 = tileset; R1 = attr; R2 = anim;
    GUEST_CALL(sprite_load);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_sprite_load_anim(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls FreeOverworldNPCObject outside this file, which has no typed C interface yet */
static void call_free_overworld_npc(void) {
    GUEST_CALL(FreeOverworldNPCObject);
}

/* register form: calls npc_disableScript0x19_809f51e outside this file, which has no typed C interface yet */
static void npc_disable_script19(void) {
    GUEST_CALL(npc_disableScript0x19_809f51e);
}

/* Holds the outputs of npc_runSecondaryScriptMaybe_809ebf8: the NPC object pointer
 * it leaves behind, and the return address. Its other leftovers are not read by
 * any caller of npc_waitMysteryDataTaken_809eaa0. */
typedef struct {
    u32 npc_ptr;
    u32 return_address;
} ScriptResult;

/* register form: calls npc_runSecondaryScriptMaybe_809ebf8 outside this file, which has no typed C interface yet */
static ScriptResult run_secondary_script_maybe(void) {
    ScriptResult res;
    GUEST_CALL(npc_runSecondaryScriptMaybe_809ebf8);
    res.npc_ptr = R5;
    res.return_address = LR;
    return res;
}

/* Replacement sprite loaded once the NPC's mystery data is taken. */
enum {
    REPLACEMENT_SPRITE_TILESET = 0x80,
    REPLACEMENT_SPRITE_ATTR = 0x1C,
    REPLACEMENT_SPRITE_ANIM = 0xA0,
};

/* Overworld NPC handler: if the MysteryData event flag is taken, disable the NPC
 * interaction, swap its sprite, free it, and toggle its script. Then always
 * run the secondary script pass. The final register/flag state comes from
 * npc_runSecondaryScriptMaybe. */
static ScriptResult mystery_data_taken_logic(OverworldNPCObject *npc) {
    u32 mystery_id = npc->MysteryDataId;

    if (event_flag_set_npc_waitMysteryDataTaken_809eaa0(mystery_id)) {
        /* Mystery data collected – retire this NPC from the overworld. */
        npc_enable_script19();

        /* Mark interaction as disabled. */
        npc->UnkFlags_60 |= OW_NPC_UNK_FLAGS_60_DISABLE_INTERACTION;

        /* Flag the object as active (needed for the sprite swap/free sequence). */
        npc->Flags = OBJECT_FLAG_ACTIVE;

        /* Load the replacement sprite, then free the NPC's object slot. */
        call_sprite_load(REPLACEMENT_SPRITE_TILESET, REPLACEMENT_SPRITE_ATTR,
                         REPLACEMENT_SPRITE_ANIM);
        call_sprite_load_anim();
        call_free_overworld_npc();

        npc_disable_script19();
    }

    /* Both paths end with the secondary-script check. */
    return run_secondary_script_maybe();
}

/* npc_waitMysteryDataTaken_809eaa0(r5 = NPC object ptr) -> r5 lr; r4/r7 end as they
 * started (the original pushes and pops them; npc_runSecondaryScriptMaybe_809ebf8
 * enters each script command's handler with it in r7) */
Next npc_waitMysteryDataTaken_809eaa0(void) {
    u32 saved_r4 = R4, saved_r7 = R7;   /* register form: original's push {r4,r7,lr} */
    ScriptResult res = mystery_data_taken_logic(G(OverworldNPCObject, R5));
    R5 = res.npc_ptr;
    LR = res.return_address;
    R4 = saved_r4;                      /* register form: original's pop {r4,r7,pc} */
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── npc_inChatbox_809EADA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(OverworldNPCObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r10, r11; } call_npc_createInteractionAreas_809F526_result;
/* register form: generated wrapper: npc_createInteractionAreas_809F526 has no typed C interface yet */
static inline call_npc_createInteractionAreas_809F526_result call_npc_createInteractionAreas_809F526(u32 r3, OverworldNPCObject *r5) {
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_createInteractionAreas_809F526);
    return (call_npc_createInteractionAreas_809F526_result){ R2, R3, R5, R10, R11 };
}

typedef struct { u32 r3; } call_recordCapsule_809F922_result;
/* register form: generated wrapper: recordCapsule_809F922 has no typed C interface yet */
static inline call_recordCapsule_809F922_result call_recordCapsule_809F922(u32 r5) {
    R5 = r5;
    GUEST_CALL(recordCapsule_809F922);
    return (call_recordCapsule_809F922_result){ R3 };
}

/* Chatbox NPC per-frame update: runs the handler for the current action,
 * refreshes the sprite and interaction areas, and records a capsule when
 * the object's flag 0x40 is set. */

/* Calls the action handler whose code address comes from the table at
 * A_off_809EAFC. The handler is expected to leave the NPC object unchanged.
 * The handler's address is also left in r7, which is read further down its call chain. */
static void call_chatbox_action(u32 handler, u32 action_index, u32 npc) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action_index;
    R5 = npc;
    R7 = handler;
    GUEST_CALL_ADDR(handler);
}

/* The interaction areas take a value that the sprite update leaves behind. */
static void refresh_sprite_and_areas(OverworldNPCObject *npc_addr) { /* register form: sprite_update's leftover r3 and r5 are handed straight to the next callee */
    call_sprite_update(npc_addr);
    call_npc_createInteractionAreas_809F526(R3, G(OverworldNPCObject, R5));
}

/* npc and npc_addr are the same NPC object: the struct view and the address
 * the callees take. */
static void npc_inChatbox_update(OverworldNPCObject *npc, OverworldNPCObject *npc_addr) {
    u32 action_index = npc->CurAction;
    u32 handler = off_809EAFC[action_index / sizeof(*off_809EAFC)]; /* Action handler table */
    call_chatbox_action(handler, action_index, (u32)(uintptr_t)npc_addr);

    refresh_sprite_and_areas(npc_addr);

    /* Record a capsule only when flag 0x40 is set in UnkFlags_60. */
    if (npc->UnkFlags_60 & OW_NPC_UNK_FLAGS_60_0x40)
        call_recordCapsule_809F922((u32)(uintptr_t)npc_addr);
}

/* npc_inChatbox_809EADA(r5 = OverworldNPCObject) */
Next npc_inChatbox_809EADA(void) {
    npc_inChatbox_update(G(OverworldNPCObject, R5), G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_inChatbox_curAction_809EB04 ── */
/* Call a guest function through a code address.
 * register form: the callee reads r3, r5, r10 and leaves results in r5, r10, r11,
 * so those registers must stay as they are across the call. */
void call_action_handler(u32 handler) {
    R7 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current chatbox action of an overworld NPC.
 * The NPC's movement flag (0 or 4) indexes a two-entry table:
 * 0 = init handler, 4 = wait-for-close handler. */
static void npc_inChatbox_run_current_action(OverworldNPCObject *npc) {
    u32 flag = npc->MovementFlag_0a;
    /* Table of chatbox action handlers, indexed by the movement flag */
    u32 handler = off_809EB14[flag / sizeof(*off_809EB14)];
    call_action_handler(handler);
}

/* npc_inChatbox_curAction_809EB04(r3, r5 = NPC object, r10) -> r5, r10, r11 */
Next npc_inChatbox_curAction_809EB04(void) {
    npc_inChatbox_run_current_action(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_inChatbox_curAction_init_809EB20 ── */
/* register form: calls calcAngle_800117C outside this file, which has no typed C interface yet */
static s32 call_calc_angle(s32 dy, s32 dx) {
    R0 = (u32)dy; R1 = (u32)dx;
    GUEST_CALL(calcAngle_800117C);
    return (s32)R0;
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_sprite_set_animation(u8 dir) {
    R0 = dir;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file; clobbers r0 and r3 */
static void call_load_animation_data(u32 *out_r0, u32 *out_r3) {
    GUEST_CALL(sprite_loadAnimationData);
    *out_r0 = R0; *out_r3 = R3;
}

/* register form: calls mysteryData_lookupForNavi_809FC96 outside this file; passes r0 and r7, returns r0/r1/r2/r3 */
static void call_mystery_setup(u32 chatbox_data, u32 chatbox_ptr,
                               u32 *out_r0, u32 *out_r1, u32 *out_r2, u32 *out_r3) {
    R0 = chatbox_data; R7 = chatbox_ptr;
    GUEST_CALL(mysteryData_lookupForNavi_809FC96);
    *out_r0 = R0; *out_r1 = R1; *out_r2 = R2; *out_r3 = R3;
}

/* register form: calls GetCurPETNavi outside this file, which has no typed C interface yet */
static u8 call_get_cur_pet_navi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (u8)R0;
}

/* register form: calls chatbox_runScript outside this file, which has no typed C interface yet */
static void call_chatbox_run_script(u32 archive, u8 idx, OverworldNPCObject *npc_ptr) {
    R0 = archive; R1 = idx; R5 = (u32)(uintptr_t)npc_ptr;
    GUEST_CALL(chatbox_runScript);
}

/* register form: calls chatbox_runScript_202da04 outside this file, which has no typed C interface yet */
static void call_run_map_script(u8 script_id, u32 npc_ptr) {
    R0 = script_id; R5 = npc_ptr;
    GUEST_CALL(chatbox_runScript_202da04);
}

/* register form: calls npc_inChatbox_curAction_waitClose_809EBBC outside this file;
 * its GUEST_CALL sets the final r0/r1/r2/r3/r7 and flags for this function */
static void call_wait_close(void) {
    GUEST_CALL(npc_inChatbox_curAction_waitClose_809EBBC);
}

/* Select the NPC's facing animation, choose which text script to run, set movement to "wait",
 * and transition into the wait-close state.  The last call (waitClose) produces the function's
 * register and flag outputs. */
static void chatbox_cur_action_init(OverworldNPCObject *npc_ptr, Toolkit *toolkit_ptr, u32 r3) {
    /* ---- face the player if the NPC hasn't already turned ---- */
    u32 flags = npc_ptr->UnkFlags_60;
    u32 cur_r0 = flags; /* r0 carries the flag value when we skip the face-player block */

    if (!(flags & OW_NPC_UNK_FLAGS_60_FACE_PLAYER_WHEN_INTERACTED)) {
        GameState *gs = toolkit_ptr->GameStatePtr;
        OWPlayerObject *pl = gs->OverworldPlayerObjectPtr;

        s32 dy = pl->Y - LD32((u32)(uintptr_t)npc_ptr + oOverworldNPCObject_Y);
        s32 dx = pl->X - LD32((u32)(uintptr_t)npc_ptr + oOverworldNPCObject_X);

        u32 angle = call_calc_angle(dy, dx);

        /* map angle to 8-direction sprite animation index (1,3,5,7) */
        u8 dir = (((angle + 0x20) & 0xC0) >> 6) * 2 + 1;
        call_sprite_set_animation(dir);

        /* this callee clobbers r0 and r3; r3 feeds the later HP-memory check */
        u32 anim_r0, anim_r3;
        call_load_animation_data(&anim_r0, &anim_r3);
        cur_r0 = anim_r0;
        r3 = anim_r3;
    }

    /* ---- choose and run the appropriate text script ---- */
    flags = npc_ptr->UnkFlags_60;

    bool run_npc_script = false;

    if (flags & OW_NPC_UNK_FLAGS_60_CHATBOX_FLAG_0x400) {
        /* NPC has an in-memory chatbox script */

        if (flags & OW_NPC_UNK_FLAGS_60_CHATBOX_FLAG_0x800) {
            /* mystery-data path: set up the chatbox and extract script info */
            Chatbox *chatbox_ptr = toolkit_ptr->ChatboxPtr;
            u32 cb_data = npc_ptr->Chatbox_90;
            chatbox_ptr->TextParam1 = cb_data;

            u32 mys_r0, mys_r1, mys_r2, mys_r3;
            call_mystery_setup(cb_data, (u32)(uintptr_t)chatbox_ptr, &mys_r0, &mys_r1, &mys_r2, &mys_r3);
            chatbox_ptr->ParamC = mys_r0;
            chatbox_ptr->TextParam4 = mys_r1;
            npc_ptr->TextScriptIndex = mys_r2;
            cur_r0 = mys_r0;
            r3 = mys_r3;
        }

        /* HP-memory special case: script type 8 and sub-type 0x70 with a live PET navi */
        if (r3 == 8 && cur_r0 == 0x70) {
            u8 navi = call_get_cur_pet_navi();
            if (navi != 0) {
                u32 archive = npc_ptr->TextScriptPtr;
                call_chatbox_run_script(archive, 0x78, npc_ptr);
                goto done;
            }
        }

        /* normal NPC chatbox script */
        u32 archive = npc_ptr->TextScriptPtr;
        u8 idx = npc_ptr->TextScriptIndex;
        call_chatbox_run_script(archive, idx, npc_ptr);
    } else {
        /* map-loaded text script */
        u8 sid = npc_ptr->TextScriptIndex;
        call_run_map_script(sid, (u32)(uintptr_t)npc_ptr);
    }

done:
    npc_ptr->MovementFlag_0a = 4;
    call_wait_close();
}

/* npc_inChatbox_curAction_init_809EB20(r5 = NPC ptr, r10 = toolkit ptr, r3 = script type) */
Next npc_inChatbox_curAction_init_809EB20(void) {
    chatbox_cur_action_init(G(OverworldNPCObject, R5), G(Toolkit, R10), R3);
    RETURN_TO_CALLER();
}

/* ── npc_inChatbox_curAction_waitClose_809EBBC ── */
#define EVENT_CUR_DIR_LOCKED_PRIMARY 0x17u
#define EVENT_CUR_DIR_LOCKED_SUB     0x15u

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool test_event_cur_dir_locked(void) {
    R0 = EVENT_CUR_DIR_LOCKED_PRIMARY;
    R1 = EVENT_CUR_DIR_LOCKED_SUB;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();  /* bne taken when Z is clear, i.e. flag is set */
}

/* register form: calls npc_resetToStandardState_809F612 outside this file, which has no typed C interface yet.
 * Sets R0=0 (the original's mov r0,#0) and R7=game_state_ptr before the call. */
static void npc_reset_to_standard(u32 game_state_ptr) {
    R0 = 0;
    R7 = game_state_ptr;
    GUEST_CALL(npc_resetToStandardState_809F612);
}

/* register form: the guest tst r0,r0 writes R0 and flags simultaneously,
 * which the typed C function cannot express; adapter is branch-free. */
static void emit_tst_r0(u32 val) {
    R0 = val;
    SET_FLAGS_NZ(val);
}

/* Wait-close action for an in-chatbox overworld NPC.
 * Returns the game-state pointer, or state_on_entry unchanged when the
 * direction-lock event is set. The status flags come from the helper that ran last. */
static u32 npc_wait_close(OverworldNPCObject *npc, u32 state_on_entry) {
    /* Path 1: direction-lock event is set; the callee's results and flags stand. */
    if (test_event_cur_dir_locked())
        return state_on_entry;

    /* Read the close-animation gate from the game state. */
    GameState *game_state_ptr = eToolkit.GameStatePtr;
    u8 anim_state = game_state_ptr->OWPlayerBusyOrCutscene;

    if (anim_state != 0) {
        emit_tst_r0(anim_state);
        return (uintptr_t)game_state_ptr;
    }

    /* Path 3: animation finished. Clear the NPC sub-state byte and reset to standard. */
    npc->MovementCoordOffset = 0;
    npc_reset_to_standard((uintptr_t)game_state_ptr);
    return (uintptr_t)game_state_ptr;
}

/* npc_inChatbox_curAction_waitClose_809EBBC(npc, game-state pointer in) -> game-state pointer */
Next npc_inChatbox_curAction_waitClose_809EBBC(void) {
    R7 = npc_wait_close(G(OverworldNPCObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── npc_runPrimaryScript_809ebdc ── */
/* One step of an NPC's animation script: dispatch the command at `script`
 * through NPCCommandsJumptable. The handler reads the script cursor from r6 and
 * advances it there, and GUEST_CALL_ADDR can return only r0, so the cursor is
 * read back from r6.
 * register form: the handler takes the NPC in r5 and the cursor in r6, and
 * returns the advanced cursor in r6. Returns that new cursor. */
static u32 run_npc_command(u32 npc, u8 *script) {
    u32 table_offset = (u32)LD8((u32)(uintptr_t)script) << 2;   /* jumptable index, left in r0 */
    R0 = table_offset;
    R5 = npc;
    R6 = (u32)(uintptr_t)script;
    GUEST_CALL_ADDR(LD32(A_NPCCommandsJumptable + table_offset));
    return R6;
}

/* Run an NPC's primary animation script until it sets TerminateScript or the
 * script's command handlers stop it. Each command handler advances the cursor.
 * npc_addr is the guest address of the object, which the command handlers need;
 * npc is the same object viewed as a struct. */
static void run_npc_primary_script(u32 npc_addr, OverworldNPCObject *npc) {
    while (npc->TerminateScript_19 == 0) {
        u32 script = npc->AnimationScriptPtr;
        u32 next_script = run_npc_command(npc_addr, G(u8, script));
        npc->AnimationScriptPtr = next_script;
    }
}

/* npc_runPrimaryScript_809ebdc: r5 = NPC object; returns with r2, r5, r10, r11 as left by the handlers. */
Next npc_runPrimaryScript_809ebdc(void) {
    run_npc_primary_script(R5, G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_runSecondaryScriptMaybe_809ebf8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: npc_decrementSecondaryTimer_809ec1c has no typed C interface yet */
static inline void call_npc_decrementSecondaryTimer_809ec1c(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_decrementSecondaryTimer_809ec1c);
}

typedef struct {
    u32 npc;     /* r5 after the command */
    u32 script;  /* r6: the advanced script pointer */
} NpcCommandResult;

/* Run one NPC script command through its NPCCommandsJumptable handler.
 * register form: the handler is called through a code address. It is entered with
 * r0 = opcode * 4, r6 = script pointer and r7 = handler, and returns the new
 * script pointer in r6 (r5 is read back as the handler leaves it). */
static NpcCommandResult run_npc_command_npc_runSecondaryScriptMaybe_809ebf8(u32 tableOffset, u32 script, u32 handler) {
    NpcCommandResult result;

    R0 = tableOffset;
    R6 = script;
    R7 = handler;
    GUEST_CALL_ADDR(handler);

    result.npc = R5;
    result.script = R6;
    return result;
}

/* Run the NPC's secondary script until a command stops it. Once it is stopped
 * (TerminateScript_1f set), count down the secondary timer instead.
 * An NPC without a secondary script does nothing. */
static void run_npc_secondary_script(u32 npc) {
    while (LD8(npc + oOverworldNPCObject_TerminateScript_1f) == 0) {
        u32 script = LD32(npc + oOverworldNPCObject_UnkNPCScriptPtr_5c);
        if (script == 0)
            return;

        u32 tableOffset = (u32)LD8(script) << 2;
        u32 handler = LD32(A_NPCCommandsJumptable + tableOffset);
        NpcCommandResult result = run_npc_command_npc_runSecondaryScriptMaybe_809ebf8(tableOffset, script, handler);

        npc = result.npc;
        ST32(npc + oOverworldNPCObject_UnkNPCScriptPtr_5c, result.script);
    }

    call_npc_decrementSecondaryTimer_809ec1c(npc);
}

/* npc_runSecondaryScriptMaybe_809ebf8(r5 = NPC object) */
Next npc_runSecondaryScriptMaybe_809ebf8(void) {
    run_npc_secondary_script(R5);
    RETURN_TO_CALLER();
}

/* ── npc_decrementSecondaryTimer_809ec1c ── */
/* Decrement the NPC secondary-script timer. When it reaches zero, mark the script for
 * teardown so the script loop will drop it next tick.
 * Returns the post-decrement timer (or 0 on the terminate path) and reports the pre-decrement
 * value so the adapter can reproduce the SUBS flags exactly. */
typedef struct {
    u32 timer_after;  /* post-decrement timer, or 0 on the terminate path */
    u32 timer_before; /* value before the decrement, so the adapter can reproduce the SUBS flags */
} NpcDecTimerResult;

static NpcDecTimerResult npc_decrement_secondary_timer(OverworldNPCObject *npc) {
    u32 timer_before = npc->Timer_22;
    u32 timer_after = timer_before - 1;
    npc->Timer_22 = timer_after;

    /* Timer expired: flag the script for teardown; the timer reads back as 0. */
    if (timer_after == 0) {
        npc->TerminateScript_1f = 0;
    }

    NpcDecTimerResult result = { .timer_after = timer_after, .timer_before = timer_before };
    return result;
}

Next npc_decrementSecondaryTimer_809ec1c(void) {
    NpcDecTimerResult res = npc_decrement_secondary_timer(G(OverworldNPCObject, R5));
    R0 = res.timer_after;
    /* SUBS sets N/Z/C/V from the pre-decrement value minus 1. */
    SET_FLAGS_CMP(res.timer_before, 1);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_end ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline u32 call_npc_disableScript0x19_809f51e_NPCCommand_end(OverworldNPCObject *npc) {
    npc_terminate_script_19(npc);
    return 1;
}

/* NPCCommand_end: script command that ends the running NPC script.
 * Passes the NPC context (r5) to npc_disableScript0x19_809f51e and returns its r0. */
static u32 npc_command_end(OverworldNPCObject *npc) {
    return call_npc_disableScript0x19_809f51e_NPCCommand_end(npc);
}

/* 0809ED80: NPCCommand_end(r5 = npc) -> r0, flags from r0 */
Next NPCCommand_end(void) {
    R0 = npc_command_end(G(OverworldNPCObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadNPCScriptWord_result_NPCCommand_jump;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_jump call_ReadNPCScriptWord_NPCCommand_jump(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_jump){ R0, R1, R2, R3 };
}

/* "jump" NPC script command: the operand following the opcode byte is the
 * address where the script continues. Returns the new script pointer. */
static u32 npc_command_jump(u32 script) {
    return call_ReadNPCScriptWord_NPCCommand_jump(script + 1).r0;
}

/* NPCCommand_jump(r6 = script pointer at the opcode) -> r6 = jump target */
Next NPCCommand_jump(void) {
    R6 = npc_command_jump(R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_free_and_end ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 sprite, object; } call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load_NPCCommand_free_and_end(u32 r0, u32 r1, u32 r2, ObjectHeader *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result){ R4, R5 };
}

typedef struct { u32 sprite, object; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R4, R5 };
}

typedef struct { u32 slotMask, object; bool carry; } call_FreeOverworldNPCObject_result;
/* register form: generated wrapper: FreeOverworldNPCObject has no typed C interface yet */
static inline call_FreeOverworldNPCObject_result call_FreeOverworldNPCObject(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FreeOverworldNPCObject);
    return (call_FreeOverworldNPCObject_result){ R2, R5, CARRY_FLAG() };
}

void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline void call_npc_disableScript0x19_809f51e(u32 npc) {
    npc_terminate_script_19(G(OverworldNPCObject, npc));
}

/* Sprite load parameters for the NPC placeholder. */
enum {
    NPC_PLACEHOLDER_SPRITE_BANK = 0x80,
    NPC_PLACEHOLDER_SPRITE_INDEX = 0x1C,
    NPC_PLACEHOLDER_SPRITE_VARIANT = 0xA0
};

/* Replace the NPC's sprite before freeing its slot and ending its script. */
static void npc_free_and_end(ObjectHeader *npc) {
    npc->Flags = OBJECT_FLAG_ACTIVE;
    call_sprite_load_NPCCommand_free_and_end(NPC_PLACEHOLDER_SPRITE_BANK,
                                            NPC_PLACEHOLDER_SPRITE_INDEX,
                                            NPC_PLACEHOLDER_SPRITE_VARIANT,
                                            npc);
    call_sprite_loadAnimationData((uintptr_t)npc);
    call_FreeOverworldNPCObject(npc);
    call_npc_disableScript0x19_809f51e((uintptr_t)npc);
}

/* NPCCommand_free_and_end(r5 = NPC object) */
Next NPCCommand_free_and_end(void) {
    npc_free_and_end(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump_if_flag_set ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);
/* generated wrapper: ReadNPCScriptHalfword calls its typed function read_npc_script_halfword_ReadNPCScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr) {
    return read_npc_script_halfword_ReadNPCScriptHalfword(addr);
}

typedef struct {
    u32 flag_value, flag_mask, flag_address;
    bool z, n;
} call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 word, operand_scratch1, operand_scratch2, operand_scratch3;
} call_ReadNPCScriptWord_result_NPCCommand_jump_if_flag_set;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_jump_if_flag_set call_ReadNPCScriptWord_NPCCommand_jump_if_flag_set(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_jump_if_flag_set){ R0, R1, R2, R3 };
}

enum {
    NPC_JUMP_IF_FLAG_SET_FLAG_OFFSET = 1,
    NPC_JUMP_IF_FLAG_SET_TARGET_OFFSET = 3,
    NPC_JUMP_IF_FLAG_SET_SIZE = 7
};

/* Jump to the script target if the story flag is set, otherwise skip the command. */
static u32 npc_jump_if_flag_set(u32 script_ptr) {
    u32 flag = call_ReadNPCScriptHalfword(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script_ptr + NPC_JUMP_IF_FLAG_SET_FLAG_OFFSET));

    if (call_TestEventFlag(flag).z)
        return script_ptr + NPC_JUMP_IF_FLAG_SET_SIZE;

    return call_ReadNPCScriptWord_NPCCommand_jump_if_flag_set(
        script_ptr + NPC_JUMP_IF_FLAG_SET_TARGET_OFFSET).word;
}

/* NPCCommand_jump_if_flag_set(r6 = script pointer) -> r6 = next script pointer */
Next NPCCommand_jump_if_flag_set(void) {
    R6 = npc_jump_if_flag_set(R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump_if_flag_clear ── */
/* register form: calls ReadNPCScriptHalfword outside this file, which has no typed C interface yet */
static u16 read_npc_script_halfword(u32 addr) {
    R0 = addr;
    GUEST_CALL(ReadNPCScriptHalfword);
    return (u16)R0;
}

/* register form: calls TestEventFlag outside this file, which has no typed C interface yet */
bool test_event_flag(u16 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG(); /* Z set when the flag is clear */
}

/* register form: calls ReadNPCScriptWord outside this file, which has no typed C interface yet */
static u32 read_npc_script_word(u32 addr) {
    R0 = addr;
    GUEST_CALL(ReadNPCScriptWord);
    return R0;
}

enum {
    NPC_JUMP_IF_FLAG_CLEAR_FLAG_OFFSET = 1,
    NPC_JUMP_IF_FLAG_CLEAR_TARGET_OFFSET = 3,
    NPC_JUMP_IF_FLAG_CLEAR_SIZE = 7
};

/* Skip the command if the event flag is set, otherwise jump to its target. */
static u32 npc_jump_if_flag_clear(u32 script_ptr) {
    u16 flag = read_npc_script_halfword(script_ptr + NPC_JUMP_IF_FLAG_CLEAR_FLAG_OFFSET);

    if (test_event_flag(flag))
        return script_ptr + NPC_JUMP_IF_FLAG_CLEAR_SIZE;

    return read_npc_script_word(script_ptr + NPC_JUMP_IF_FLAG_CLEAR_TARGET_OFFSET);
}

/* NPCCommand_jump_if_flag_clear(r6 = script_ptr, r10, lr) -> r6 */
Next NPCCommand_jump_if_flag_clear(void) {
    R6 = npc_jump_if_flag_clear(R6);
    SET_FLAGS_NZ(R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_event_flag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* ReadNPCScriptHalfword: reads the little-endian halfword at addr, cursor unchanged */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

/* NPCCommand_set_event_flag (0x0809EDEE):
 * Script command "set event flag". The NPC script pointer points at the
 * opcode byte; the next halfword is the flag id. Read it, set the flag, and
 * advance the script pointer past opcode + halfword. */

#define SET_EVENT_FLAG_CMD_BYTES 3  /* opcode byte + flag id halfword */

static u32 set_event_flag_from_script(u32 script_ptr) {
    u32 flag_id = read_npc_script_halfword_ReadNPCScriptHalfword(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script_ptr + 1));

    call_SetEventFlag(flag_id);

    return script_ptr + SET_EVENT_FLAG_CMD_BYTES;
}

Next NPCCommand_set_event_flag(void) {
    R6 = set_event_flag_from_script(R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_clear_event_flag ── */
/* prototype of the typed NPC script reader (ReadNPCScriptHalfword): returns the little-endian
 * 16-bit operand at addr without moving the script cursor */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag(u32 flag) {
    story_flag_clear(flag);
}

/* Size of the "clear event flag" command: the opcode byte plus the 16-bit flag bitfield. */
enum { NPC_CLEAR_EVENT_FLAG_CMD_SIZE = 3 };

/* NPCCommand_clear_event_flag: read the 16-bit flag bitfield that follows the opcode
 * in the NPC script, clear every event flag named in it, and advance the script
 * pointer past the opcode and the bitfield. */
static u32 clear_event_flag_advance(u32 script_ptr) {
    Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *bitfield_addr = G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script_ptr + 1);
    u16 flag_bits = read_npc_script_halfword_ReadNPCScriptHalfword(bitfield_addr);
    call_ClearEventFlag(flag_bits);
    return script_ptr + NPC_CLEAR_EVENT_FLAG_CMD_SIZE;
}

/* inputs: r6 (script pointer), r10 (flag context for ClearEventFlag), lr
 * outputs: r6 (advanced past "clear event flag" command) */
Next NPCCommand_clear_event_flag(void) {
    R6 = clear_event_flag_advance(R6);
    SET_FLAGS_NZ(R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_active_and_visible ── */
/* NPC script command: mark the object active and visible, then step past
 * the one-byte command. Returns the advanced script pointer. */
static u32 npc_set_active_and_visible(ObjectHeader *object, u32 script) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    return script + 1;
}

/* NPCCommand_set_active_and_visible(r5 = object, r6 = script pointer) -> r6 */
Next NPCCommand_set_active_and_visible(void) {
    R6 = npc_set_active_and_visible(G(ObjectHeader, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_active_and_invisible ── */
/* Mark an NPC object active and invisible, then advance the script pointer past this command.
 * Returns the advanced script pointer. */
static u32 npc_set_active_and_invisible(ObjectHeader *object, u32 script_pos) {
    object->Flags = OBJECT_FLAG_ACTIVE;
    return script_pos + 1;
}

/* NPCCommand_set_active_and_invisible: r5 = object, r6 = script pointer -> r6 */
Next NPCCommand_set_active_and_invisible(void) {
    R6 = npc_set_active_and_invisible(G(ObjectHeader, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_collision_radius ── */
/* NPCCommand_set_collision_radius: the command's operand byte is the collision radius.
 * Stores it in the NPC object.
 * Returns the length of the command, by which the script pointer advances. */
static u32 set_collision_radius(OverworldNPCObject *npc, const u8 *script) {
    enum { SET_COLLISION_RADIUS_CMD_SIZE = 2 };   /* opcode byte + radius byte */

    u8 radius = script[1];
    npc->CollisionRadius = radius;
    return SET_COLLISION_RADIUS_CMD_SIZE;
}

/* NPCCommand_set_collision_radius(r5 = NPC object, r6 = script pointer) -> r6 */
Next NPCCommand_set_collision_radius(void) {
    R6 += set_collision_radius(G(OverworldNPCObject, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_z_reach ── */
/* NPCCommand_set_z_reach: 0809EE2A-0809EE32 THUMB, bn6f npc.s:1467.
 * Script command: copies the byte after the opcode into the NPC's Z-reach field,
 * then steps the script pointer past the two-byte command.
 * Returns the loaded byte (r0) and the advanced script pointer (r6). */
typedef struct {
    u32 r0;
    u32 r6;
} ZReachCommandResult;

static ZReachCommandResult npc_command_set_z_reach(OverworldNPCObject *npc, Rec_npc_command_set_z_reach_script *script) {
    u8 z_reach = LD8((u32)(uintptr_t)script + 1);
    ST8((u32)(uintptr_t)npc + oOverworldNPCObject_ZReach, z_reach);

    ZReachCommandResult result = { z_reach, (u32)(uintptr_t)script + 2 };
    return result;
}

/* Flags come from the final ADDS r6, #2, so they are those of script + 2. */
Next NPCCommand_set_z_reach(void) {
    Rec_npc_command_set_z_reach_script *script = G(Rec_npc_command_set_z_reach_script, R6);
    ZReachCommandResult result = npc_command_set_z_reach(G(OverworldNPCObject, R5), script);
    R0 = result.r0;
    R6 = result.r6;
    SET_FLAGS_ADD((u32)(uintptr_t)script, 2);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_shift_center ── */
/* Layout of the shift_center script command: the opcode, then three signed offsets. */
enum {
    SHIFT_CENTER_ARG_X = 1,
    SHIFT_CENTER_ARG_Y,
    SHIFT_CENTER_ARG_Z,
    SHIFT_CENTER_CMD_SIZE
};

/* Sets the NPC's center offset (X, Y, Z) from the bytes of the script command.
 * Returns the command's size, so the script can move on to the next one. */
static u32 shift_center_from_stream(OverworldNPCObject *npc, const s8 *command) {
    npc->CenterOffsetX = command[SHIFT_CENTER_ARG_X];
    npc->CenterOffsetY = command[SHIFT_CENTER_ARG_Y];
    npc->CenterOffsetZ = command[SHIFT_CENTER_ARG_Z];
    return SHIFT_CENTER_CMD_SIZE;
}

/* NPCCommand_shift_center: r5 = NPC object, r6 = command stream -> r6 = next command */
Next NPCCommand_shift_center(void) {
    R6 += shift_center_from_stream(G(OverworldNPCObject, R5), G(s8, R6));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_enable_npc_interaction ── */
/* Clear the "disable interaction" bit in an overworld NPC's unk flags word.
 * Returns the updated flags word (the original leaves it in r1). */
static u32 enable_npc_interaction(Rec_enable_npc_interaction_npc *npc) {
    u32 flags = npc->UnkFlags_60;
    flags &= ~OW_NPC_UNK_FLAGS_60_DISABLE_INTERACTION;
    npc->UnkFlags_60 = flags;
    return flags;
}

/* NPCCommand_enable_npc_interaction: r5 = NPC object, r6 = script position counter.
 * Clears the interaction-disable flag, advances r6 by one, and sets the flags as ADDS r6, #1 does.
 * Outputs: r0 = ~OW_NPC_UNK_FLAGS_60_DISABLE_INTERACTION, r1 = new flags word, r6 = r6 + 1. */
Next NPCCommand_enable_npc_interaction(void) {
    u32 old_r6 = R6;
    R1 = enable_npc_interaction(G(Rec_enable_npc_interaction_npc, R5));
    R0 = ~(u32)OW_NPC_UNK_FLAGS_60_DISABLE_INTERACTION;
    R6 = old_r6 + 1;
    SET_FLAGS_ADD(old_r6, 1);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_disable_npc_interaction ── */
/* Mark an overworld NPC as unable to be interacted with, and advance the
 * command counter. Returns the new counter value. Only the counter is a
 * result; the scratch values the original uses are not returned. */
static u32 disable_npc_interaction(OverworldNPCObject *npc, u32 command_counter) {
    npc->UnkFlags_60 |= OW_NPC_UNK_FLAGS_60_DISABLE_INTERACTION;
    return command_counter + 1;
}

/* NPCCommand_disable_npc_interaction(r5 = npc, r6 = command counter) -> r6 */
Next NPCCommand_disable_npc_interaction(void) {
    R6 = disable_npc_interaction(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_npc_palette_index ── */
/* NPCCommand_set_npc_palette_index: 0809EE62-0809EE6C THUMB, bn6f npc.s:1515
 *   inputs:  r5 r6 lr
 *   outputs: r6
 *   clobbers (unused by callers): nz c v r0
 *   preserved: - */

enum {
    SET_PALETTE_INDEX_CMD_SIZE = 2  /* opcode byte + palette index byte */
};

/* Store the palette index byte that follows the command opcode in the NPC object.
 * Returns the command's size, by which the script pointer advances. */
static u32 set_npc_palette_index(OverworldNPCObject *npc, const u8 *script) {
    npc->PaletteIndex = script[1];
    return SET_PALETTE_INDEX_CMD_SIZE;
}

Next NPCCommand_set_npc_palette_index(void) {
    R6 += set_npc_palette_index(G(OverworldNPCObject, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_pause ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline void call_npc_disableScript0x19_809f51e_NPCCommand_pause(u32 npc) {
    npc_terminate_script_19(G(OverworldNPCObject, npc));
}

/* "pause" NPC script command: halt the NPC, clear its movement flags, start a
 * timer with the length given by the operand byte, and disable its script
 * handler. Returns the script pointer advanced past the opcode and operand. */
static u32 npc_command_pause(u32 npc, u32 script) {
    ST8(npc + oOverworldNPCObject_CurAction, MOVEMENT_FLAG_STOP);
    ST16(npc + oOverworldNPCObject_MovementFlag_0a_Unk_0b, 0);
    ST16(npc + oOverworldNPCObject_Timer, LD8(script + 1));

    call_npc_disableScript0x19_809f51e_NPCCommand_pause(npc);

    return script + 2;
}

/* NPCCommand_pause(r5 = NPC object, r6 = script pointer) -> r6 */
Next NPCCommand_pause(void) {
    R6 = npc_command_pause(R5, R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_init_hop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline void call_npc_disableScript0x19_809f51e_NPCCommand_init_hop(OverworldNPCObject *npc) {
    npc_terminate_script_19(npc);
}

/* Layout of the hop script command: opcode, speed, distance. */
enum {
    HOP_SPEED_OPERAND = 1,
    HOP_DISTANCE_OPERAND = 2,
    HOP_COMMAND_SIZE = 3
};

/* Script command: start a hop. Copies the speed and distance operands into the
 * NPC, sets the hop action, clears the movement flag, then suspends the NPC's
 * primary script while the hop runs. Returns the size of the command, which the
 * script pointer advances by. */
static u32 npc_command_init_hop(OverworldNPCObject *npc, OverworldNPCObject *npc_address, const u8 *script) {
    npc->MovementSpeed = script[HOP_SPEED_OPERAND];
    npc->MovementDistance = script[HOP_DISTANCE_OPERAND];

    npc->CurAction = MOVEMENT_FLAG_HOP_OR_LEAP;
    npc->MovementFlag_0a_Unk_0b = 0;

    call_npc_disableScript0x19_809f51e_NPCCommand_init_hop(npc_address);

    return HOP_COMMAND_SIZE;
}

/* NPCCommand_init_hop(r5 = npc, r6 = script pointer) -> r6 advanced by 3 */
Next NPCCommand_init_hop(void) {
    R6 += npc_command_init_hop(G(OverworldNPCObject, R5), G(OverworldNPCObject, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_face_player_when_interacted ── */
/* NPC script command: stop this overworld NPC from turning to face the player
 * when interacted with. The command has no arguments.
 * Returns the script position of the next command. */
static u32 npc_command_face_player_when_interacted(OverworldNPCObject *npc, u32 script) {
    u32 flags = npc->UnkFlags_60;

    flags &= ~OW_NPC_UNK_FLAGS_60_FACE_PLAYER_WHEN_INTERACTED;
    npc->UnkFlags_60 = flags;

    return script + 1; /* skip the command byte */
}

/* NPCCommand_face_player_when_interacted(r5 = NPC object, r6 = script pointer) -> r6 */
Next NPCCommand_face_player_when_interacted(void) {
    R6 = npc_command_face_player_when_interacted(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_do_not_face_player_when_interacted ── */
/* Set the "face player when interacted" bit on an overworld NPC object, then
 * advance the script counter. Returns the new counter value. */
static u32 npc_set_face_player_when_interacted(OverworldNPCObject *npc, u32 counter) {
    npc->UnkFlags_60 |= OW_NPC_UNK_FLAGS_60_FACE_PLAYER_WHEN_INTERACTED;
    return counter + 1;
}

/* r5 = NPC object, r6 = counter -> r6 */
Next NPCCommand_do_not_face_player_when_interacted(void) {
    R6 = npc_set_face_player_when_interacted(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_coords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);
/* generated wrapper: ReadNPCScriptHalfword calls its typed function read_npc_script_halfword_ReadNPCScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadNPCScriptHalfword_NPCCommand_set_coords(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr) {
    return read_npc_script_halfword_ReadNPCScriptHalfword(addr);
}

/* Layout of the set_coords script command: opcode byte, then X, Y, Z halfwords. */
enum {
    SET_COORDS_X_OPERAND = 1,
    SET_COORDS_Y_OPERAND = 3,
    SET_COORDS_Z_OPERAND = 5,
    SET_COORDS_COMMAND_SIZE = 7,
};

/* NPCCommand_set_coords: reads three script halfwords and stores each one, shifted
 * left 16 bits (a 32-bit fixed-point value), as the X, Y and Z coordinates of the
 * overworld NPC object. Advances the script read position past the command.
 * Returns the advanced script position.
 *
 * The header only exposes X/Y/Z as u16 members, but the original writes the
 * full 32-bit coordinate word, so each store goes through the member's address
 * as a 32-bit value. */
static u32 npc_set_coords(OverworldNPCObject *npc, u32 script_pos) {
    u32 x = call_ReadNPCScriptHalfword_NPCCommand_set_coords(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script_pos + SET_COORDS_X_OPERAND)) << 16;
    *(u32 *)&npc->X = x;

    u32 y = call_ReadNPCScriptHalfword_NPCCommand_set_coords(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script_pos + SET_COORDS_Y_OPERAND)) << 16;
    *(u32 *)&npc->Y = y;

    u32 z = call_ReadNPCScriptHalfword_NPCCommand_set_coords(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script_pos + SET_COORDS_Z_OPERAND)) << 16;
    *(u32 *)&npc->Z = z;

    return script_pos + SET_COORDS_COMMAND_SIZE;
}

/* NPCCommand_set_coords(r5 = NPC object, r6 = script position) -> r6 */
Next NPCCommand_set_coords(void) {
    R6 = npc_set_coords(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_move_in_direction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline void call_npc_disableScript0x19_809f51e_NPCCommand_move_in_direction(u32 npc) {
    npc_terminate_script_19(G(OverworldNPCObject, npc));
}

enum {
    NPC_MOVE_DIRECTION = 1,
    NPC_MOVE_SPEED = 2,
    NPC_MOVE_DISTANCE = 3,
    NPC_MOVE_COMMAND_SIZE = 4
};

typedef struct {
    u32 distance;
    const u8 *nextCommand;
} NPCMoveCommandResult;

/* Start a move and suspend the NPC's script until the action finishes. */
static NPCMoveCommandResult move_npc_in_direction(OverworldNPCObject *npc, const u8 *script) {
    npc->MovementDirection = script[NPC_MOVE_DIRECTION];
    npc->MovementSpeed = script[NPC_MOVE_SPEED];

    u32 distance = script[NPC_MOVE_DISTANCE];
    npc->MovementDistance = distance;

    npc->CurAction = MOVEMENT_FLAG_DEFAULT_MOVING;
    npc->MovementFlag_0a_Unk_0b = 0;

    call_npc_disableScript0x19_809f51e_NPCCommand_move_in_direction((uintptr_t)npc);

    return (NPCMoveCommandResult){
        .distance = distance,
        .nextCommand = script + NPC_MOVE_COMMAND_SIZE
    };
}

Next NPCCommand_move_in_direction(void) {
    NPCMoveCommandResult result = move_npc_in_direction(G(OverworldNPCObject, R5), G(u8, R6));
    R2 = result.distance;
    R6 = (u32)(uintptr_t)result.nextCommand;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_animation ── */
/* Size in bytes of the set-animation command: opcode plus animation ID. */
enum { SET_ANIMATION_COMMAND_SIZE = 2 };

/* NPCCommand_set_animation (0809EEF8): copy the animation byte that follows the
 * command into the NPC object, then step the script pointer past the 2-byte
 * command. Returns the advanced script pointer (the original leaves a scratch register clobbered). */
static u32 npc_command_set_animation(OverworldNPCObject *npc, const u8 *script_bytes, u32 script_cursor) {
    npc->AnimationSelect = script_bytes[1]; /* animation ID follows the opcode */
    return script_cursor + SET_ANIMATION_COMMAND_SIZE;
}

/* NPCCommand_set_animation(r5 = NPC object, r6 = script pointer) -> r6 */
Next NPCCommand_set_animation(void) {
    R6 = npc_command_set_animation(G(OverworldNPCObject, R5), G(u8, R6), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_sprite ── */
/* Result of NPCCommand_set_sprite: r2 (the matched table id, or 0xFF) and the advanced script pointer r6. */
typedef struct {
    u32 matched_id;
    u32 next_script;
} NPCSpriteSetResult;

/* Looks up sprite_id in the overworld NPC sprite variation table. On a match, copies
 * that variation's hidden OAM piece count and palette index into the NPC.
 * Returns the last table id read: sprite_id on a match, 0xFF if the table ends first. */
static u32 apply_sprite_variation(OverworldNPCObject *npc, u32 sprite_id) {
    const u8 *table = OverworldNPCSpriteVariations;
    u32 offset = oOverworldNPCSpriteVariations_SpriteId;
    u32 entry_id = table[offset];

    /* Walk the table until the id matches or the 0xFF terminator is reached. */
    while (entry_id != sprite_id && entry_id != 0xFF) {
        offset += oOverworldNPCSpriteVariations_Size;
        entry_id = table[offset];
    }

    if (entry_id == sprite_id) {
        /* Found: take the hidden OAM piece count (stored in the top byte) and the palette. */
        offset += oOverworldNPCSpriteVariations_HiddenOAMPieces;
        u32 hidden_pieces = table[offset];
        npc->HiddenOAMPieces = hidden_pieces << 24;

        offset += oOverworldNPCSpriteVariations_PaletteIndex - oOverworldNPCSpriteVariations_HiddenOAMPieces;
        npc->PaletteIndex = table[offset];
    }
    return entry_id;
}

/* NPCCommand_set_sprite: reads the sprite id from the script, applies the matching
 * sprite variation (if any), and sets the NPC's sprite category and shadow flag. */
static NPCSpriteSetResult npc_set_sprite(OverworldNPCObject *npc, Rec_npc_set_sprite_script *script) {
    NPCSpriteSetResult out;
    u32 sprite_id = script->unk_01;

    npc->NPCSprite = sprite_id;
    npc->PaletteIndex = 0;
    npc->HiddenOAMPieces = 0;

    out.matched_id = apply_sprite_variation(npc, sprite_id);

    npc->NPCSpriteCategory = 0x18;
    npc->UnkFlags_60 = npc->UnkFlags_60 & ~OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x80;

    out.next_script = (u32)(uintptr_t)script + 2;
    return out;
}

/* NPCCommand_set_sprite(r5 = npc, r6 = script) -> r2, r6 */
Next NPCCommand_set_sprite(void) {
    NPCSpriteSetResult result = npc_set_sprite(G(OverworldNPCObject, R5), G(Rec_npc_set_sprite_script, R6));
    R2 = result.matched_id;
    R6 = result.next_script;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_text_script_index ── */
/* Script command: set the NPC's text script index from the next script byte.
 * The command is two bytes (opcode, index). Stores the index in the NPC object
 * and returns the number of script bytes the command takes up. */
static u32 npc_command_set_text_script_index(OverworldNPCObject *npc, const u8 *command) {
    enum { SET_TEXT_SCRIPT_COMMAND_SIZE = 2 };

    u8 text_script_index = command[1];
    npc->TextScriptIndex = text_script_index;
    return SET_TEXT_SCRIPT_COMMAND_SIZE;
}

/* NPCCommand_set_text_script_index(r5 = NPC object, r6 = script pointer) -> r6 */
Next NPCCommand_set_text_script_index(void) {
    R6 += npc_command_set_text_script_index(G(OverworldNPCObject, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_disable_layer_priority_override ── */
/* Clears the NPC's layer priority override and returns the script cursor advanced past this command. */
static u32 disable_layer_priority_override(Rec_disable_layer_priority_override_npc *npc, u32 script_pos) {
    npc->LayerPriorityOverride = 0;
    return script_pos + 1;
}

/* NPCCommand_disable_layer_priority_override: r5 = NPC, r6 = script cursor.
 * Outputs r0 = 0, r6 = cursor + 1, and flags from the ADDS of the cursor. */
Next NPCCommand_disable_layer_priority_override(void) {
    u32 script_pos = R6;
    R6 = disable_layer_priority_override(G(Rec_disable_layer_priority_override_npc, R5), script_pos);
    R0 = 0;
    SET_FLAGS_ADD(script_pos, 1);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_layer_priority_override_to_2 ── */
/* Layer priority override value this command selects (layer 2). */
enum { LAYER_PRIORITY_OVERRIDE_LAYER = 2 };

/* Points the NPC's layer priority override at layer 2, then advances the script
 * cursor by one. Returns the new cursor value. */
static u32 set_layer_priority_override_to_2(OverworldNPCObject *npc, u32 script_cursor) {
    npc->LayerPriorityOverride = LAYER_PRIORITY_OVERRIDE_LAYER;
    return script_cursor + 1;
}

/* NPCCommand_set_layer_priority_override_to_2(r5 = NPC object, r6 = script cursor) -> r6 */
Next NPCCommand_set_layer_priority_override_to_2(void) {
    R6 = set_layer_priority_override_to_2(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_layer_priority_override_to_3 ── */
/* Script opcode: set the NPC's layer priority override to the script value, then
 * advance the command cursor past this one-byte command. */
#define SCRIPT_LAYER_PRIORITY_OVERRIDE 3  /* value a script sets as the NPC's layer priority override */

static u32 set_layer_priority_override_to_3(OverworldNPCObject *npc, u32 command_cursor) {
    npc->LayerPriorityOverride = SCRIPT_LAYER_PRIORITY_OVERRIDE;
    return command_cursor + 1;
}

/* NPCCommand_set_layer_priority_override_to_3(r5 = NPC object, r6 = command cursor) -> r6 */
Next NPCCommand_set_layer_priority_override_to_3(void) {
    R6 = set_layer_priority_override_to_3(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_write_hidden_oam_pieces ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 word, callee_scratch1, callee_scratch2, callee_scratch3; } call_ReadNPCScriptWord_result_NPCCommand_write_hidden_oam_pieces;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_write_hidden_oam_pieces call_ReadNPCScriptWord_NPCCommand_write_hidden_oam_pieces(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_write_hidden_oam_pieces){ R0, R1, R2, R3 };
}

/* Bytes in one command: the opcode plus a 32-bit operand word. */
enum { WRITE_HIDDEN_OAM_PIECES_BYTES = 5 };

/* Command: read a 32-bit script operand at script_pos+1 and store it as this
 * NPC's hidden OAM piece count. The script position advances past the command.
 * Returns the new script position. */
static u32 npc_command_write_hidden_oam_pieces(OverworldNPCObject *npc, u32 script_pos) {
    u32 operand = call_ReadNPCScriptWord_NPCCommand_write_hidden_oam_pieces(script_pos + 1).word;
    npc->HiddenOAMPieces = operand;
    return script_pos + WRITE_HIDDEN_OAM_PIECES_BYTES;
}

/* NPCCommand_write_hidden_oam_pieces(r5 = npc object, r6 = script position) -> r6 */
Next NPCCommand_write_hidden_oam_pieces(void) {
    R6 = npc_command_write_hidden_oam_pieces(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_individual_hidden_oam_piece ── */
/* Hide one OAM piece of an overworld NPC: sets bit (0x80000000 >> piece) in the
 * NPC's hidden-piece mask. A piece index >= 32 yields an empty bit, matching
 * the ARM register-shift result. Returns the updated mask, the bit used, and
 * the script pointer advanced past the 2-byte command. */
typedef struct {
    u32 hidden_pieces;
    u32 piece_bit;
    u32 next_script_ptr;
} HiddenPieceResult;

static HiddenPieceResult set_npc_hidden_oam_piece(Rec_set_npc_hidden_oam_piece_npc *npc, Rec_set_npc_hidden_oam_piece_script_ptr *script_ptr) {
    u32 piece_index = script_ptr->unk_01;
    u32 piece_bit = (piece_index >= 32) ? 0 : (0x80000000u >> piece_index);
    u32 hidden = npc->HiddenOAMPieces | piece_bit;

    npc->HiddenOAMPieces = hidden;

    HiddenPieceResult result = { hidden, piece_bit, (u32)(uintptr_t)script_ptr + 2 };
    return result;
}

/* NPCCommand_set_individual_hidden_oam_piece: 0809EF6E-0809EF82 THUMB
 *   inputs:  r5 r6 lr
 *   outputs: nz c v r0 r1 r6
 *   clobbers: -
 *   preserved: - */
Next NPCCommand_set_individual_hidden_oam_piece(void) {
    HiddenPieceResult result = set_npc_hidden_oam_piece(G(Rec_set_npc_hidden_oam_piece_npc, R5), G(Rec_set_npc_hidden_oam_piece_script_ptr, R6));
    SET_FLAGS_ADD(R6, 2);   /* final flag-setting instruction is ADDS r6, #2 */
    R0 = result.hidden_pieces;
    R1 = result.piece_bit;
    R6 = result.next_script_ptr;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_clear_individual_hidden_oam_piece ── */
/* Clear one bit in the NPC's hidden-OAM-piece mask, selected by the script byte at [r6+1].
 * A shift amount of 32 or more gives a zero bit, so the mask is left unchanged. */
typedef struct {
    u32 hidden_oam_pieces;  /* new value of the NPC's hidden-piece mask */
    u32 keep_mask;          /* inverted bit that was ANDed out (r1) */
    u32 next_script;        /* script pointer advanced past this 2-byte command */
} ClearPieceResult;

static ClearPieceResult clear_individual_hidden_oam_piece(Rec_clear_individual_hidden_oam_piece_npc *npc, Rec_clear_individual_hidden_oam_piece_script *script) {
    u32 piece_index = script->unk_01;
    u32 piece_bit = (piece_index < 32) ? (0x80000000u >> piece_index) : 0;
    u32 keep_mask = ~piece_bit;

    u32 hidden = npc->HiddenOAMPieces & keep_mask;
    npc->HiddenOAMPieces = hidden;

    ClearPieceResult result = { hidden, keep_mask, (u32)(uintptr_t)script + 2 };
    return result;
}

/* NPCCommand_clear_individual_hidden_oam_piece: 0809EF82-0809EF9A THUMB, bn6f npc.s:1878
 *   inputs:  r5 r6 lr
 *   outputs: nz c v r0 r1 r6
 *   clobbers: -
 *   preserved: - */
Next NPCCommand_clear_individual_hidden_oam_piece(void) {
    u32 script = R6;
    ClearPieceResult result = clear_individual_hidden_oam_piece(G(Rec_clear_individual_hidden_oam_piece_npc, R5), G(Rec_clear_individual_hidden_oam_piece_script, script));
    R0 = result.hidden_oam_pieces;
    R1 = result.keep_mask;
    R6 = result.next_script;
    SET_FLAGS_ADD(script, 2);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_disable_collision ── */
/* Set the NPC's "disable collision" flag and advance the command counter.
 * Returns the incremented counter. */
static u32 npc_disable_collision(OverworldNPCObject *npc, u32 command_counter) {
    npc->UnkFlags_60 |= OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION;
    return command_counter + 1;
}

/* NPCCommand_disable_collision: NPC object, command counter -> command counter */
Next NPCCommand_disable_collision(void) {
    R6 = npc_disable_collision(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_enable_collision ── */
/* Disable collision for an overworld NPC and advance the command pointer (r6).
 * Returns the updated UnkFlags_60 value, which the original leaves in r1. */
#define NPC_COLLISION_CLEAR_MASK ((u32)~(u32)OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION)

static u32 npc_disable_collision_NPCCommand_enable_collision(Rec_npc_disable_collision_NPCCommand_enable_collision_npc *npc) {
    u32 flags = npc->UnkFlags_60;
    flags &= NPC_COLLISION_CLEAR_MASK;
    npc->UnkFlags_60 = flags;
    return flags;
}

/* NPCCommand_enable_collision: 0809EFA6-0809EFB4 THUMB, bn6f npc.s:1915
 *   inputs:  r5 r6 lr
 *   outputs: nz c v r0 r1 r6
 *   clobbers: -
 *   preserved: - */
Next NPCCommand_enable_collision(void) {
    u32 old_r6 = R6;
    R1 = npc_disable_collision_NPCCommand_enable_collision(G(Rec_npc_disable_collision_NPCCommand_enable_collision_npc, R5));
    R0 = NPC_COLLISION_CLEAR_MASK;
    R6 = old_r6 + 1;
    /* The last flag-setting instruction is ADDS r6, #1. */
    SET_FLAGS_ADD(old_r6, 1);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_give_attached_shadow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Clears the shadow flag on the NPC and hides its attached shadow sprite,
 * then returns the script position advanced by one. npc_addr is the guest
 * address of the same NPC object, which the sprite call needs. */
static u32 give_attached_shadow(OverworldNPCObject *npc, ObjectHeader *npc_addr, u32 script_pos) {
    npc->UnkFlags_60 &= ~OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x80;
    call_sprite_noShadow(npc_addr);
    return script_pos + 1;
}

/* NPCCommand_give_attached_shadow(npc = object, script position) -> script position */
Next NPCCommand_give_attached_shadow(void) {
    R6 = give_attached_shadow(G(OverworldNPCObject, R5), G(ObjectHeader, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_give_detatched_shadow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 shadow_flag;    /* sprite_hasShadow result 0 (unused by the caller) */
    u32 sprite_state;   /* sprite_hasShadow result 1 (unused by the caller) */
    u32 shadow_slot;    /* sprite_hasShadow result 3 (unused by the caller) */
} call_sprite_hasShadow_result;
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow(u32 object) {
    set_sprite_shadow_flags(G(ObjectHeader, object));
}

/* NPCCommand_give_detatched_shadow: sets the shadow flags on an overworld NPC,
 * checks its sprite for a shadow (the result is not used here), and advances
 * the command counter.
 * Returns the incremented counter. */
static u32 give_detatched_shadow(OverworldNPCObject *npc, u32 command_counter) {
    npc->UnkFlags_60 |= OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x100
                      | OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x80;

    call_sprite_hasShadow((uintptr_t)npc);   /* sprite_hasShadow(npc); its results are discarded */

    return command_counter + 1;
}

/* NPCCommand_give_detatched_shadow(r5 = npc, r6 = counter) -> r6 */
Next NPCCommand_give_detatched_shadow(void) {
    R6 = give_detatched_shadow(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_remove_shadow ── */
/* register form: calls sprite_removeShadow outside this file, which has no typed C interface yet */
static void call_sprite_removeShadow(void) {
    GUEST_CALL(sprite_removeShadow);
}

/* Set the NPC's shadow flag bits (set 0x80, clear 0x100), drop its shadow sprite,
 * then return the advanced cursor (r6). */
static u32 remove_npc_shadow(OverworldNPCObject *obj_addr, u32 cursor) {
    u32 flags = obj_addr->UnkFlags_60;
    flags |= OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x80;
    flags &= ~OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x100;
    obj_addr->UnkFlags_60 = flags;

    call_sprite_removeShadow();
    return cursor + 1;
}

/* NPCCommand_remove_shadow: set the NPC's "no shadow" flag pair, drop the shadow sprite,
 * then advance the command-list cursor by one. */
Next NPCCommand_remove_shadow(void) {
    R6 = remove_npc_shadow(G(OverworldNPCObject, R5), R6);
    SET_FLAGS_NZ(R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_sprite_to_cur_pet_navi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_NPCCommand_set_sprite_to_cur_pet_navi(void) {
    return read_cur_pet_navi().navi;
}

/* Sprite category value that selects the NPC sprite set. */
enum {
    NPC_SPRITE_CATEGORY_NPC_SET = 0x18
};

/* Give an overworld NPC the sprite of the player's current pet Navi:
 * look up which Navi is in the PET, translate it to an NPC sprite id,
 * store the sprite and its category (NPC sprite set), clear the
 * shadow flag so a fresh shadow gets attached, and bump the command counter. */
static u32 set_npc_sprite_to_cur_pet_navi(OverworldNPCObject *npc, u32 counter) {
    u32 cur_navi = call_GetCurPETNavi_NPCCommand_set_sprite_to_cur_pet_navi();   /* game state result unused */

    u32 sprite = PETNaviToNPCSpriteTable[cur_navi];   /* Navi -> NPC sprite table (ROM) */
    npc->NPCSprite = sprite;
    npc->NPCSpriteCategory = NPC_SPRITE_CATEGORY_NPC_SET;

    /* detach any existing shadow from the NPC */
    u32 flags = npc->UnkFlags_60;
    flags &= ~OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x80;
    npc->UnkFlags_60 = flags;

    return counter + 1;
}

/* NPCCommand_set_sprite_to_cur_pet_navi(r5 = NPC object, r6 = command counter) -> r6 */
Next NPCCommand_set_sprite_to_cur_pet_navi(void) {
    R6 = set_npc_sprite_to_cur_pet_navi(G(OverworldNPCObject, R5), R6);
    SET_FLAGS_ADD(R6, 1);   /* original: adds r6, #1 */
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_sprite_with_category ── */
/* Layout of the "set sprite with category" script command. */
enum {
    CMD_SPRITE_OFFSET = 1,   /* sprite id argument */
    CMD_CATEGORY_OFFSET = 2, /* sprite category argument */
    CMD_SIZE = 3             /* command byte plus its two arguments */
};

/* NPC command: set sprite id and sprite category, and clear the shadow flag
 * (OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x80) in the NPC's unk flags.
 * Reads the sprite id and category from the script.
 * Returns the number of script bytes the command occupies. */
static u32 npc_set_sprite_with_category(OverworldNPCObject *npc, const u8 *command) {
    u32 sprite = command[CMD_SPRITE_OFFSET];
    u32 category = command[CMD_CATEGORY_OFFSET];

    npc->NPCSprite = sprite;
    npc->NPCSpriteCategory = category;

    npc->UnkFlags_60 &= ~OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x80;

    return CMD_SIZE;
}

/* NPCCommand_set_sprite_with_category: r5 = NPC object, r6 = script pointer -> r6 */
Next NPCCommand_set_sprite_with_category(void) {
    R6 += npc_set_sprite_with_category(G(OverworldNPCObject, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_toggle_sprite_mirror ── */
/* Toggle the sprite-mirrored bit in the NPC's unk flags word and return the new value.
 * The caller advances the list position and sets the flags. */
static u32 toggle_npc_sprite_mirror(Rec_toggle_npc_sprite_mirror_npc *npc) {
    u32 flags = npc->UnkFlags_60;
    flags ^= OW_NPC_UNK_FLAGS_60_SPRITE_MIRRORED;
    npc->UnkFlags_60 = flags;
    return flags;
}

/* NPCCommand_toggle_sprite_mirror: 0809F030-0809F03C THUMB, bn6f npc.s:2048
 * r0 = mask, r1 = new unk flags word, r6 = list position + 1.
 * Flags come from the final ADDS r6, #1. */
Next NPCCommand_toggle_sprite_mirror(void) {
    u32 old_r6 = R6;
    R1 = toggle_npc_sprite_mirror(G(Rec_toggle_npc_sprite_mirror_npc, R5));
    R0 = OW_NPC_UNK_FLAGS_60_SPRITE_MIRRORED;
    R6 = old_r6 + 1;
    SET_FLAGS_ADD(old_r6, 1);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_disable_collision_alternate ── */
/* Set the disable-collision bit in the NPC's unk-flags word, then advance the
 * command cursor past this one-byte command. Returns the new cursor. */
static u32 npc_command_disable_collision(OverworldNPCObject *npc, u32 script_pos) {
    npc->UnkFlags_60 |= OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION_0x10;
    return script_pos + 1;
}

/* NPCCommand_disable_collision_alternate: NPC object and script position -> new script position */
Next NPCCommand_disable_collision_alternate(void) {
    R6 = npc_command_disable_collision(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_play_sound ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);
/* generated wrapper: ReadNPCScriptHalfword calls its typed function read_npc_script_halfword_ReadNPCScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadNPCScriptHalfword_NPCCommand_play_sound(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr) {
    return read_npc_script_halfword_ReadNPCScriptHalfword(addr);
}

/* The values PlaySoundEffect leaves behind; only the script position is used here. */
typedef struct {
    u32 value_a, value_b, value_c, value_d, value_e;
    u32 script_pos;
    u32 value_f, value_g;
} call_PlaySoundEffect_result_NPCCommand_play_sound;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_NPCCommand_play_sound call_PlaySoundEffect_NPCCommand_play_sound(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_NPCCommand_play_sound){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* An NPC play-sound command is one opcode byte plus a halfword sound ID. */
#define NPC_PLAY_SOUND_COMMAND_BYTES 3

/* NPCCommand_play_sound (0x0809F048): plays the sound effect whose ID is the
 * halfword following the command in the NPC script, then advances the script
 * position past the command. Returns the new script position. */
static u32 npc_command_play_sound(u32 script_pos, u32 effect_arg) {
    u32 sound_id = call_ReadNPCScriptHalfword_NPCCommand_play_sound(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script_pos + 1));
    call_PlaySoundEffect_result_NPCCommand_play_sound after_play = call_PlaySoundEffect_NPCCommand_play_sound(sound_id, effect_arg);
    /* Advance from the script position PlaySoundEffect left behind, as the original does. */
    return after_play.script_pos + NPC_PLAY_SOUND_COMMAND_BYTES;
}

/* NPCCommand_play_sound(r2 = r2, r6 = script position) -> r6 */
Next NPCCommand_play_sound(void) {
    R6 = npc_command_play_sound(R6, R2);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_init_mystery_data ── */
/* Result of the mystery-data lookup mysteryData_registerNpcVisit, which answers in r0/r1/r2. */
typedef struct {
    u32 variant;    /* r0: 0 = nothing to spawn (data already collected), 1..7 = data variant */
    u32 flag_scale; /* r1: multiplier for one bit of UnkFlags_60 (its source field is always 0) */
    u32 position;   /* r2: guest pointer to the spawn coordinates, three s16s (x, y, z) */
} MysteryDataLookup;

/* register form: calls ReadNPCScriptHalfword outside this file, which has no typed C interface yet */
static u16 read_npc_script_halfword_NPCCommand_init_mystery_data(u32 script_arg) {
    R0 = script_arg;
    GUEST_CALL(ReadNPCScriptHalfword);
    return (u16)R0;
}

/* register form: calls mysteryData_registerNpcVisit outside this file, which has no typed C interface yet */
static MysteryDataLookup lookup_mystery_data(u32 mystery_data_id) {
    R0 = mystery_data_id; /* the original enters with r0 = the halfword just stored in Chatbox_90 */
    GUEST_CALL(mysteryData_registerNpcVisit);
    MysteryDataLookup md;
    md.variant    = R0;
    md.flag_scale = R1;
    md.position   = R2;
    return md;
}

/* register form: calls sprite_load outside this file, which has no typed C interface yet */
static void load_sprite(u32 a1, u32 a2, u32 a3) {
    R0 = a1;
    R1 = a2;
    R2 = a3;
    GUEST_CALL(sprite_load);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void load_sprite_animation_data(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls FreeOverworldNPCObject outside this file, which has no typed C interface yet */
static void free_overworld_npc_object(void) {
    GUEST_CALL(FreeOverworldNPCObject);
}

/* register form: calls npc_disableScript0x19_809f51e outside this file, which has no typed C interface yet */
static void disable_npc_script_0x19(void) {
    GUEST_CALL(npc_disableScript0x19_809f51e);
}

/* NPC script command "init mystery data": turn the NPC being built into a
 * mystery data orb, or despawn it outright when that mystery data is gone.
 * npc    - the OverworldNPCObject (r5)
 * script - pointer into the NPC script at this command's opcode byte (r6);
 *          the command is the opcode plus one halfword argument.
 * Returns the new script pointer (r6): past the argument on success,
 * unchanged when the data was already collected. r2 (the position pointer
 * the lookup leaves behind, or whatever the despawn calls leave) and r5 are
 * never written here, so they end exactly as in the original. */
static u32 setup_mystery_data_npc(OverworldNPCObject *npc, u32 script) {
    /* Give the NPC a chatbox and make it face the player when talked to. */
    npc->UnkFlags_60 = npc->UnkFlags_60
             | OW_NPC_UNK_FLAGS_60_CHATBOX_FLAG_0x400
             | OW_NPC_UNK_FLAGS_60_CHATBOX_FLAG_0x800
             | OW_NPC_UNK_FLAGS_60_FACE_PLAYER_WHEN_INTERACTED;

    /* Halfword argument after the opcode = this mystery data's id, kept in Chatbox_90. */
    u16 mystery_data_id = read_npc_script_halfword_NPCCommand_init_mystery_data(script + 1);
    npc->Chatbox_90 = mystery_data_id;

    MysteryDataLookup md = lookup_mystery_data(mystery_data_id);

    if (md.variant == 0) {
        /* Already collected: retire this NPC instead of spawning an orb. */
        npc->Flags = OBJECT_FLAG_ACTIVE;
        load_sprite(0x80, 0x1C, 0xA0);
        load_sprite_animation_data();
        free_overworld_npc_object();
        disable_npc_script_0x19();
        return script;
    }

    /* Pick the orb's palette from the variant (table byte_809F0E4 =
     * { 0xFF, 0, 0, 2, 2, 1, 3, 0xFF }) and fold in the flag bit the lookup
     * scales; reload the flags word since the calls above may have touched it. */
    npc->PaletteIndex = byte_809F0E4[md.variant];
    npc->UnkFlags_60 = npc->UnkFlags_60 | OW_NPC_UNK_FLAGS_60_0x40 * md.flag_scale;

    /* All mystery data share one text script; the id picks the message. */
    npc->TextScriptIndex = 0xFF;
    npc->TextScriptPtr = A_text_873D108;

    /* 16.16 fixed-point spawn coordinates from the three s16s at md.position. */
    ST32((u32)(uintptr_t)npc + oOverworldNPCObject_X, LDS16(md.position + 0) << 16);
    ST32((u32)(uintptr_t)npc + oOverworldNPCObject_Y, LDS16(md.position + 2) << 16);
    ST32((u32)(uintptr_t)npc + oOverworldNPCObject_Z, LDS16(md.position + 4) << 16);

    /* A small orb: tight collision circle with its center at (+2, -2). */
    npc->CollisionRadius = 4;
    npc->CenterOffsetX = 2;
    npc->CenterOffsetY = -2;

    return script + 3; /* skip the opcode byte and the halfword argument */
}

/* NPCCommand_init_mystery_data(r5 = npc object, r6 = npc script position) -> r6;
 * r2 and r5 end exactly as the original leaves them (untouched here). */
Next NPCCommand_init_mystery_data(void) {
    R6 = setup_mystery_data_npc(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_wait_anim_frame ── */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline u32 call_npc_disable_script(OverworldNPCObject *npc_obj) {
    npc_terminate_script_19(npc_obj);
    return 1;
}

/* Layout of the wait_anim_frame script command. */
enum {
    WAIT_ANIM_ARG_FRAMES = 1,   /* byte: number of animation frames to wait */
    WAIT_ANIM_CMD_SIZE = 2      /* command byte plus the frame count */
};

/* Make the NPC idle for the number of animation frames given by the script
 * command: store the count, switch to the waiting action, clear a movement
 * sub-flag and suspend the NPC's primary script.
 * Returns what the script suspend leaves behind. */
static u32 wait_anim_frame(OverworldNPCObject *npc, OverworldNPCObject *npc_addr, const u8 *cmd) {
    /* the count is stored as a whole word, wider than the member's declared type */
    *(u32 *)&npc->Unk_80 = cmd[WAIT_ANIM_ARG_FRAMES];
    npc->CurAction = MOVEMENT_FLAG_WAIT_ANIM_FRAME;
    npc->MovementFlag_0a_Unk_0b = 0;

    return call_npc_disable_script(npc_addr);
}

/* NPCCommand_wait_anim_frame(r5 = NPC object, r6 = command stream) -> r0, r6, r7 */
Next NPCCommand_wait_anim_frame(void) {
    u32 old_cmd = R6;
    R0 = wait_anim_frame(G(OverworldNPCObject, R5), G(OverworldNPCObject, R5), G(const u8, old_cmd));
    R6 = old_cmd + WAIT_ANIM_CMD_SIZE;
    R7 = oOverworldNPCObject_Unk_80;
    SET_FLAGS_ADD(old_cmd, WAIT_ANIM_CMD_SIZE);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_color_shader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);
/* generated wrapper: ReadNPCScriptHalfword calls its typed function read_npc_script_halfword_ReadNPCScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadNPCScriptHalfword_NPCCommand_set_color_shader(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr) {
    return read_npc_script_halfword_ReadNPCScriptHalfword(addr);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* Size of the set-color-shader command in the script: opcode byte plus 16-bit operand. */
enum { NPC_SET_COLOR_SHADER_COMMAND_BYTES = 3 };

/* NPC script command: set the color shader of the NPC sprite.
 * Reads a halfword operand at script+1, applies it as the sprite's color shader,
 * and returns the script pointer advanced past the 3-byte command. */
static u32 npc_set_color_shader(u32 script, ObjectHeader *sprite) {
    u32 shader = call_ReadNPCScriptHalfword_NPCCommand_set_color_shader(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script + 1));
    call_sprite_setColorShader(shader, sprite);
    return script + NPC_SET_COLOR_SHADER_COMMAND_BYTES;
}

/* NPCCommand_set_color_shader(sprite, script pointer) -> next command */
Next NPCCommand_set_color_shader(void) {
    R6 = npc_set_color_shader(R6, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_mosaic ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_clearMosaic_result;
/* register form: generated wrapper: sprite_clearMosaic has no typed C interface yet */
static inline call_sprite_clearMosaic_result call_sprite_clearMosaic(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearMosaic);
    return (call_sprite_clearMosaic_result){ R3 };
}

typedef struct { u32 r0, r1, r2, r3; } call_sprite_setMosaicSize_result;
/* register form: generated wrapper: sprite_setMosaicSize has no typed C interface yet */
static inline call_sprite_setMosaicSize_result call_sprite_setMosaicSize(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setMosaicSize);
    return (call_sprite_setMosaicSize_result){ R0, R1, R2, R3 };
}

/* NPC script command: set the sprite mosaic from two script bytes.
 * Layout: byte 1 = horizontal mosaic, byte 2 = vertical mosaic; the command is 3 bytes long.
 * The sprite is always cleared first. The mosaic size is set only when the two bytes are not both zero. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r6;   /* script pointer past this command */
} MosaicCommandResult;

static MosaicCommandResult set_npc_mosaic(u32 r5, Rec_set_npc_mosaic_script *script) {
    MosaicCommandResult res;

    call_sprite_clearMosaic(r5);

    u32 horizontal = script->unk_01;
    u32 vertical = script->unk_02;
    u32 sum = horizontal + vertical;

    if (sum == 0) {
        res.r0 = horizontal;
        res.r1 = vertical;
        res.r2 = sum;
    } else {
        call_sprite_setMosaicSize_result size = call_sprite_setMosaicSize(horizontal, vertical, r5);
        res.r0 = size.r0;
        res.r1 = size.r1;
        res.r2 = size.r2;
    }

    res.r6 = (u32)(uintptr_t)script + 3;
    return res;
}

/* NPCCommand_set_mosaic(r5, r6 = script pointer) -> r0 r1 r2 r6, flags from the final ADDS r6, #3 */
Next NPCCommand_set_mosaic(void) {
    u32 script = R6;
    MosaicCommandResult res = set_npc_mosaic(R5, G(Rec_set_npc_mosaic_script, R6));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R6 = res.r6;
    SET_FLAGS_ADD(script, 3);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_animation_force_update ── */
/* Byte length of the NPCCommand_set_animation_force_update script command: opcode plus one operand byte. */
#define SET_ANIMATION_FORCE_UPDATE_CMD_BYTES 2

/* Read one byte of the script stream, counted from the cursor.
 * The script is a raw byte stream, not a struct, so the offset is a byte index, not a field. */
u8 read_script_byte(u8 *script_ptr, u32 byte_offset) {
    return script_ptr[byte_offset];
}

/* Copy the animation selection from the script byte at script+1 into the NPC object,
 * and store its bitwise complement in the update field so the animation is forced to refresh.
 * Advances the script pointer past the two-byte command. Returns the new script pointer. */
static u32 set_animation_force_update(OverworldNPCObject *npc, u8 *script_ptr) {
    u8 animation = read_script_byte(script_ptr, 1);  /* operand byte after the opcode */
    npc->AnimationSelect = animation;
    npc->AnimationSelectUpdate = ~animation;
    return (uintptr_t)script_ptr + SET_ANIMATION_FORCE_UPDATE_CMD_BYTES;
}

/* NPCCommand_set_animation_force_update: 0809F12C-0809F138 THUMB, bn6f npc.s:2215
 *   inputs:  r5 r6 lr
 *   outputs: r6
 *   clobbers (unused by callers): nz c v r0
 *   preserved: - */
Next NPCCommand_set_animation_force_update(void) {
    R6 = set_animation_force_update(G(OverworldNPCObject, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_transform ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover, object; } call_sprite_makeUnscalable_result;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result call_sprite_makeUnscalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result){ R2, R5 };
}

typedef struct { u32 object, leftover; } call_sprite_makeScalable_result;
/* register form: generated wrapper: sprite_makeScalable has no typed C interface yet */
static inline call_sprite_makeScalable_result call_sprite_makeScalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeScalable);
    return (call_sprite_makeScalable_result){ R5, R7 };
}

typedef struct { u32 leftover_a, transform_value, leftover_b, leftover_c, object, command, leftover_d; } call_sprite_setScaleParameters_result;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result call_sprite_setScaleParameters(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* NPC script opcode "set transform": make the sprite unscalable, then scalable,
 * then apply the three scale bytes that follow the command opcode.
 * Returns the command pointer advanced past this 4-byte command.
 * object_out receives the object left by making the sprite scalable;
 * transform_out receives the value left by applying the scale. */
static u32 npc_command_set_transform(u32 object, u8 *command,
                                     u32 *object_out, u32 *transform_out) {
    call_sprite_makeUnscalable_result unscalable = call_sprite_makeUnscalable(object);
    call_sprite_makeScalable_result scalable = call_sprite_makeScalable(unscalable.object);

    /* Script bytes: [0] is the opcode, [1..3] are the scale arguments.
     * They are read after the two transform calls, as in the original. */
    const u8 *script = command;
    u8 scale_x = script[1];
    u8 scale_y = script[2];
    u8 scale_z = script[3];

    call_sprite_setScaleParameters_result scaled =
        call_sprite_setScaleParameters(scale_x, scale_y, scale_z, scalable.object);

    *object_out = scalable.object;
    *transform_out = scaled.transform_value;

    /* Advance from the command pointer handed back by the scale routine. */
    return scaled.command + 4;
}

/* Thin adapter. Assumes the generated wrappers hand LR back unchanged,
 * so RETURN_TO_CALLER returns to the original caller (the original pop {pc}). */
Next NPCCommand_set_transform(void) {
    u32 object;
    u32 transform_value;
    R6 = npc_command_set_transform(R5, G(u8, R6), &object, &transform_value);
    R5 = object;
    R2 = transform_value;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_remove_transform ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; } call_sprite_makeUnscalable_result_NPCCommand_remove_transform;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_NPCCommand_remove_transform call_sprite_makeUnscalable_NPCCommand_remove_transform(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_NPCCommand_remove_transform){ R0, R1, R2, R3, R5 };
}

/* NPC script command "remove transform": restore the NPC's sprite to normal
 * (unscaled) drawing, then advance the script past this one-byte command.
 * Returns the updated script pointer. */
static u32 npc_cmd_remove_transform(u32 npc, u32 script) {
    call_sprite_makeUnscalable_NPCCommand_remove_transform(npc);
    return script + 1;
}

/* NPCCommand_remove_transform(r5 = NPC object, r6 = script pointer) -> r6
 * (r2 is left behind by sprite_makeUnscalable; r5 is unchanged) */
Next NPCCommand_remove_transform(void) {
    R6 = npc_cmd_remove_transform(R5, R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_alpha ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 sprite_flags;
    u32 sprite_address;
} call_sprite_disableAlpha_result;

/* register form: generated wrapper: sprite_disableAlpha has no typed C interface yet */
static inline call_sprite_disableAlpha_result call_sprite_disableAlpha(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_disableAlpha);
    return (call_sprite_disableAlpha_result){ R1, R3 };
}

typedef struct {
    u32 alpha_level;
    u32 sprite_flags;
    u32 blend_value;
    u32 sprite_address;
    u32 blend_state;
} call_sprite_setAlpha_8002c7a_result;

void set_sprite_alpha_blend(u32 alpha_level, u32 object);
/* generated wrapper: sprite_setAlpha_8002c7a calls its typed function set_sprite_alpha_blend directly (C values, no guest registers) */
static inline void call_sprite_setAlpha_8002c7a(u32 alpha_level, u32 object) {
    set_sprite_alpha_blend(alpha_level, object);
}

enum {
    NPC_SET_ALPHA_COMMAND_SIZE = 2
};

typedef struct {
    u32 object;
    u32 command_size;
} NPCSetAlphaResult;

static NPCSetAlphaResult npc_command_set_alpha(const u8 *script, u32 object) {
    /* Clear the previous blend effect. An alpha of zero leaves the NPC opaque. */
    call_sprite_disableAlpha(object);

    u8 alpha = script[1];
    if (alpha != 0)
        call_sprite_setAlpha_8002c7a(alpha, object);

    return (NPCSetAlphaResult){ object, NPC_SET_ALPHA_COMMAND_SIZE };
}

Next NPCCommand_set_alpha(void) {
    u32 saved_r7 = R7;
    NPCSetAlphaResult result = npc_command_set_alpha(G(u8, R6), R5);
    R5 = result.object;
    R6 += result.command_size;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_run_secondary_script ── */
/* Bytes one secondary-script command occupies: opcode plus 32-bit address. */
#define SECONDARY_SCRIPT_COMMAND_SIZE 5

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 value;   /* the 32-bit word read at script_ptr + 1 */
    u32 extra1;  /* other output of ReadNPCScriptWord, not used here */
    u32 extra2;  /* other output of ReadNPCScriptWord, not used here */
    u32 extra3;  /* other output of ReadNPCScriptWord, not used here */
} call_ReadNPCScriptWord_result_NPCCommand_run_secondary_script;

/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_run_secondary_script call_ReadNPCScriptWord_NPCCommand_run_secondary_script(u32 script_addr) {
    R0 = script_addr;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_run_secondary_script){ R0, R1, R2, R3 };
}

/* Advance an NPC's secondary script: read the script word at script_ptr + 1,
 * store it in the NPC's secondary-script pointer, and step past the 5-byte command.
 * Returns the advanced script pointer. */
static u32 npc_run_secondary_script(OverworldNPCObject *npc, u32 script_ptr) {
    call_ReadNPCScriptWord_result_NPCCommand_run_secondary_script word =
        call_ReadNPCScriptWord_NPCCommand_run_secondary_script(script_ptr + 1);
    npc->UnkNPCScriptPtr_5c = word.value;
    return script_ptr + SECONDARY_SCRIPT_COMMAND_SIZE;
}

/* NPCCommand_run_secondary_script: NPC object and script pointer in, advanced script pointer out */
Next NPCCommand_run_secondary_script(void) {
    R6 = npc_run_secondary_script(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_pause_secondary_script ── */
enum { NPC_PAUSE_COMMAND_SIZE = 2 };

static u32 npc_pause_secondary_script(OverworldNPCObject *npc, const u8 *script, u32 script_ptr) {
    u8 wait_frames = script[1];

    npc->ScriptPauseFlag = 0;
    npc->Timer_22 = wait_frames;
    npc->TerminateScript_1f = 1;

    return script_ptr + NPC_PAUSE_COMMAND_SIZE;
}

Next NPCCommand_pause_secondary_script(void) {
    R6 = npc_pause_secondary_script(G(OverworldNPCObject, R5), G(u8, R6), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_end_secondary_script ── */
/* NPCCommand_end_secondary_script: clear the NPC's secondary script pointer and
 * its timer, then return 0 as the command's result. */
static u32 end_secondary_script(OverworldNPCObject *npc) {
    npc->UnkNPCScriptPtr_5c = 0;  /* no secondary script */
    npc->Timer_22 = 0;
    return 0;
}

/* NPCCommand_end_secondary_script: NPC object in, result out. */
Next NPCCommand_end_secondary_script(void) {
    R6 = end_secondary_script(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_init_native_callback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 word, aux; } call_ReadNPCScriptWord_result_NPCCommand_init_native_callback;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_init_native_callback call_ReadNPCScriptWord_NPCCommand_init_native_callback(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_init_native_callback){ R0, R3 };
}

void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline void call_npc_disableScript0x19_809f51e_NPCCommand_init_native_callback(OverworldNPCObject *npc) {
    npc_terminate_script_19(npc);
}

/* The native callback command is an opcode followed by the callback's 4-byte address. */
enum { NATIVE_CALLBACK_COMMAND_BYTES = 5 };

/* The callback's scratch area is NativeFunctionVars followed by LinkRegister:
 * four words in all, each zeroed in turn. */
enum { NATIVE_SCRATCH_WORDS = 4 };

/* NPC script command: switch the NPC over to running a native (code) callback.
 * The command is 5 bytes long: an opcode followed by the callback's address.
 * Returns the script position just past the command. */
static u32 init_native_callback(OverworldNPCObject *npc, u32 script) {
    u32 next_command = script + NATIVE_CALLBACK_COMMAND_BYTES;
    u32 *scratch_words;
    u32 i;

    npc->LinkRegister = next_command;
    npc->Undetected_7c = call_ReadNPCScriptWord_NPCCommand_init_native_callback(script + 1).word;
    npc->CurAction = MOVEMENT_FLAG_CALL_NATIVE_FUNCTION;
    npc->MovementFlag_0a_Unk_0b = 0;

    /* Zero the callback's scratch variables, word by word. The last word is
     * LinkRegister, which the original also clears. */
    scratch_words = (u32 *)npc->NativeFunctionVars;
    for (i = 0; i < NATIVE_SCRATCH_WORDS; i++)
        scratch_words[i] = 0;

    call_npc_disableScript0x19_809f51e_NPCCommand_init_native_callback(npc);
    return next_command;
}

/* NPCCommand_init_native_callback(r5 = NPC object, r6 = script pointer) -> r2, r6 */
Next NPCCommand_init_native_callback(void) {
    R6 = init_native_callback(G(OverworldNPCObject, R5), R6);
    R2 = oOverworldNPCObject_LinkRegister;   /* left over from the clear loop's bound */
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump_with_link ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 word, other1, other2, other3; } call_ReadNPCScriptWord_result_NPCCommand_jump_with_link;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_jump_with_link call_ReadNPCScriptWord_NPCCommand_jump_with_link(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_jump_with_link){ R0, R1, R2, R3 };
}

/* Size of the call-subroutine command: the opcode byte plus a 32-bit target. */
enum { CALL_SUBROUTINE_COMMAND_BYTES = 5 };

/* NPCCommand_jump_with_link: save the return point in the NPC's link register,
 * then read the jump target word that follows the command byte.
 * Returns the jump target (the new script position). */
static u32 npc_command_jump_with_link(OverworldNPCObject *npc, u32 script_pos) {
    npc->LinkRegister = script_pos + CALL_SUBROUTINE_COMMAND_BYTES;
    /* skip the opcode byte to reach the target word */
    return call_ReadNPCScriptWord_NPCCommand_jump_with_link(script_pos + 1).word;
}

/* NPCCommand_jump_with_link(r5 = NPC object, r6 = script position) -> r6 */
Next NPCCommand_jump_with_link(void) {
    R6 = npc_command_jump_with_link(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_init_native_callback_with_args ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_ReadNPCScriptWord_result_NPCCommand_init_native_callback_with_args;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_init_native_callback_with_args call_ReadNPCScriptWord_NPCCommand_init_native_callback_with_args(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_init_native_callback_with_args){ R0, R3 };
}

typedef struct { u32 r0; } call_npc_disableScript0x19_809f51e_result_NPCCommand_init_native_callback_with_args;
/* register form: generated wrapper: npc_disableScript0x19_809f51e has no typed C interface yet */
static inline call_npc_disableScript0x19_809f51e_result_NPCCommand_init_native_callback_with_args call_npc_disableScript0x19_809f51e_NPCCommand_init_native_callback_with_args(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_disableScript0x19_809f51e);
    return (call_npc_disableScript0x19_809f51e_result_NPCCommand_init_native_callback_with_args){ R0 };
}

/* Result of the native-callback setup: the script pointer past this command, the end offset
 * of the native-variable clear loop, and the LinkRegister offset (r2 and r4 in the original). */
typedef struct {
    u32 script_next;
    u32 clear_end;
    u32 link_offset;
} NativeCallbackInit;

/* Sets up an NPC's native-callback command: stores the return script pointer, the movement
 * fields and the callback argument word, clears the native function variables (the loop also
 * overwrites LinkRegister, as the original does), then disables the NPC's script 0x19. */
static NativeCallbackInit init_native_callback_command(OverworldNPCObject *npc, Rec_init_native_callback_command_script *script) {
    u32 link_offset = oOverworldNPCObject_LinkRegister;

    /* Return address for the native function: the next command after this one. */
    ST32((u32)(uintptr_t)npc + link_offset, (u32)(uintptr_t)script + 9);

    /* Movement parameters, copied from the command bytes. */
    npc->MovementDirection = script->unk_01;
    npc->MovementSpeed = script->unk_02;
    npc->MovementDistance = script->unk_03;
    npc->Timer = script->unk_04;

    /* The 32-bit word that follows is read from the script stream. */
    {
        u32 callback_arg = call_ReadNPCScriptWord_NPCCommand_init_native_callback_with_args((u32)(uintptr_t)script + 5).r0;
        npc->Undetected_7c = callback_arg;
    }

    /* Mark the NPC as running a native callback and reset its movement flag. */
    npc->CurAction = MOVEMENT_FLAG_CALL_NATIVE_FUNCTION;
    npc->MovementFlag_0a_Unk_0b = 0;

    /* Zero every native function variable, from NativeFunctionVars up to and including
     * LinkRegister (the original loop is a do-while using a signed compare). */
    {
        u32 offset = oOverworldNPCObject_NativeFunctionVars;
        do {
            ST32((u32)(uintptr_t)npc + offset, 0);
            offset += 4;
        } while ((s32)offset <= (s32)link_offset);

        /* Disable script 0x19 for this NPC. */
        call_npc_disableScript0x19_809f51e_NPCCommand_init_native_callback_with_args((u32)(uintptr_t)npc);

        {
            NativeCallbackInit init;
            init.script_next = (u32)(uintptr_t)script + 9;
            init.clear_end = offset;
            init.link_offset = link_offset;
            return init;
        }
    }
}

/* NPCCommand_init_native_callback_with_args: 0809F1D8-0809F218 THUMB, bn6f npc.s:2449
 * inputs:  r5 (npc), r6 (script pointer)
 * outputs: r1 (loop end offset), r2/r4 (LinkRegister offset), r6 (advanced script pointer),
 *          flags from the final ADDS r6, #9; r0 and r3 are left by the last callee. */
Next NPCCommand_init_native_callback_with_args(void) {
    NativeCallbackInit init = init_native_callback_command(G(OverworldNPCObject, R5), G(Rec_init_native_callback_command_script, R6));
    SET_FLAGS_ADD(R6, 9);
    R1 = init.clear_end;
    R2 = init.link_offset;
    R4 = init.link_offset;
    R6 = init.script_next;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_init_movement ── */
typedef struct {
    u32 word, scriptCursor, partialWord, scriptByte;
} call_ReadNPCScriptWord_result_NPCCommand_init_movement;

/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_init_movement call_ReadNPCScriptWord_NPCCommand_init_movement(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_init_movement){ R0, R1, R2, R3 };
}

enum {
    MOVEMENT_DIRECTION_BYTE = 1,
    MOVEMENT_SPEED_BYTE = 2,
    MOVEMENT_DISTANCE_BYTE = 3,
    MOVEMENT_TARGET_WORD = 4,
    INIT_MOVEMENT_COMMAND_SIZE = 8
};

static u32 npc_command_init_movement(OverworldNPCObject *npc, const u8 *command,
                                     u32 scriptAddress) {
    /* Resume after this command when the movement script returns. */
    npc->LinkRegister = scriptAddress + INIT_MOVEMENT_COMMAND_SIZE;

    npc->MovementDirectionReload = command[MOVEMENT_DIRECTION_BYTE];
    npc->MovementSpeedReload = command[MOVEMENT_SPEED_BYTE];
    npc->MovementDistanceReload = command[MOVEMENT_DISTANCE_BYTE];

    /* Continue at the movement script's unaligned target word. */
    return call_ReadNPCScriptWord_NPCCommand_init_movement(
        scriptAddress + MOVEMENT_TARGET_WORD).word;
}

Next NPCCommand_init_movement(void) {
    R6 = npc_command_init_movement(G(OverworldNPCObject, R5), G(u8, R6), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_change_movement_direction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline void call_npc_disableScript0x19_809f51e_NPCCommand_change_movement_direction(OverworldNPCObject *npc) {
    npc_terminate_script_19(npc);
}

enum {
    DIRECTION_MASK = 7,             /* eight facing directions */
    TURN_COMMAND_LENGTH = 2         /* script command byte and its turn operand */
};

/* Result of turning an NPC: the distance reload value and the number of script bytes used. */
typedef struct {
    u32 distance_reload;
    u32 command_length;
} NpcTurnResult;

/* Turn an NPC by a relative amount (0, 2, 4 or 6 for 0/90/180/270 degrees), then copy its
 * movement speed and distance reload values into the active movement fields. */
static NpcTurnResult npc_change_movement_direction(OverworldNPCObject *npc, OverworldNPCObject *npc_addr,
                                                   const u8 *script) {
    u32 turn = script[1];
    u32 direction = npc->MovementDirectionReload;

    /* Wrap the new direction around the eight directions. */
    npc->MovementDirection = (direction + turn) & DIRECTION_MASK;

    /* Transfer the movement speed and distance reload values. */
    npc->MovementSpeed = npc->MovementSpeedReload;
    u32 distance_reload = npc->MovementDistanceReload;
    npc->MovementDistance = distance_reload;

    /* Set the default moving action and clear the movement flags. */
    npc->CurAction = MOVEMENT_FLAG_DEFAULT_MOVING;
    npc->MovementFlag_0a_Unk_0b = 0;

    /* Suspend the NPC's primary script while it moves. */
    call_npc_disableScript0x19_809f51e_NPCCommand_change_movement_direction(npc_addr);

    NpcTurnResult result = { distance_reload, TURN_COMMAND_LENGTH };
    return result;
}

/* NPCCommand_change_movement_direction: r5 = NPC object, r6 = script pointer. Outputs r2 and r6. */
Next NPCCommand_change_movement_direction(void) {
    NpcTurnResult result = npc_change_movement_direction(G(OverworldNPCObject, R5), G(OverworldNPCObject, R5), G(u8, R6));
    R2 = result.distance_reload;
    R6 += result.command_length;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_return_to_link ── */
/* NPCCommand_return_to_link: 0809F26A-0809F270 THUMB, bn6f npc.s:2579.
 * Loads the NPC's saved link register (the return address for the NPC's
 * command script) from the NPC object at r5 into r6. r4 ends up holding the
 * field offset, and the flags are set from that offset value. */
static u32 read_npc_link_register(Rec_read_npc_link_register_npc_object *npc_object) {
    return npc_object->LinkRegister;
}

/* inputs: r5 (NPC object), lr. outputs: nz, r4, r6. */
Next NPCCommand_return_to_link(void) {
    R6 = read_npc_link_register(G(Rec_read_npc_link_register_npc_object, R5));
    R4 = oOverworldNPCObject_LinkRegister;
    SET_FLAGS_NZ(R4);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump_if_progress_in_range ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadNPCScriptWord_result_NPCCommand_jump_if_progress_in_range;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_jump_if_progress_in_range call_ReadNPCScriptWord_NPCCommand_jump_if_progress_in_range(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_jump_if_progress_in_range){ R0, R1, R2, R3 };
}

/* NPCCommand_jump_if_progress_in_range (0809F270)
 * Jump target r6 is a script pointer. Bytes [1] and [2] of the command hold the
 * minimum and maximum GameProgress values. If progress is in range, the 32-bit
 * word after the command's first byte becomes the new script pointer. Otherwise
 * the pointer skips past this command (7 bytes).
 * r2 is returned unchanged unless the progress check reaches the max byte.
 * On the in-range path, r2 is the value left by ReadNPCScriptWord. */
typedef struct {
    u32 r2;
    u32 r6;
} NpcJumpResult;

static NpcJumpResult npc_jump_if_progress_in_range(u32 r2_in, Rec_npc_jump_if_progress_in_range_r6_in *r6_in, Toolkit *toolkit) {
    NpcJumpResult out;
    GameState *game_state = toolkit->GameStatePtr;
    u32 progress = game_state->GameProgress;
    u32 min_progress = r6_in->unk_01;

    if (progress < min_progress) {
        /* Below range: skip this command. r2 was not touched. */
        out.r2 = r2_in;
        out.r6 = (u32)(uintptr_t)r6_in + 7;
        return out;
    }

    u32 max_progress = r6_in->unk_02;
    if (progress > max_progress) {
        /* Above range: skip this command. r2 holds the max byte. */
        out.r2 = max_progress;
        out.r6 = (u32)(uintptr_t)r6_in + 7;
        return out;
    }

    /* In range: read the jump target word that follows the command byte. */
    call_ReadNPCScriptWord_result_NPCCommand_jump_if_progress_in_range read = call_ReadNPCScriptWord_NPCCommand_jump_if_progress_in_range((u32)(uintptr_t)r6_in + 3);
    out.r2 = read.r2;
    out.r6 = read.r0;
    return out;
}

/* Thin adapter: r2 and r6 in, r2 and r6 out (r10 = toolkit pointer). No flags are set. */
Next NPCCommand_jump_if_progress_in_range(void) {
    NpcJumpResult res = npc_jump_if_progress_in_range(R2, G(Rec_npc_jump_if_progress_in_range_r6_in, R6), G(Toolkit, R10));
    R2 = res.r2;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_write_cutscene_var ── */
/* NPCCommand_write_cutscene_var: 0809F292-0809F2A2 THUMB, bn6f npc.s:2571.
 * Script command: stores one byte into the cutscene variable table.
 * Operands follow the command byte: variable index, then value.
 * The caller advances the script pointer past the whole command. */
enum {
    SETVAR_OPERAND_INDEX = 1,
    SETVAR_OPERAND_VALUE = 2,
    SETVAR_COMMAND_SIZE = 3,
};

static void write_cutscene_var(u8 *script) {
    u8 *cutscene_vars = (u8 *)eToolkit.CutsceneStatePtr; /* no struct member: the state is used as a byte table */
    u32 var_index = script[SETVAR_OPERAND_INDEX];
    u8 value = script[SETVAR_OPERAND_VALUE];

    cutscene_vars[var_index] = value;
}

/* sub_0809F292 (NPCCommand_write_cutscene_var): r6 = script pointer -> r6 (advanced past the command) */
Next NPCCommand_write_cutscene_var(void) {
    write_cutscene_var(G(u8, R6));
    R6 += SETVAR_COMMAND_SIZE;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump_if_cutscene_var_equals ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 word, scratchByte1, scratchByte2, scratchByte3;
} call_ReadNPCScriptWord_result_NPCCommand_jump_if_cutscene_var_equals;

/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_jump_if_cutscene_var_equals call_ReadNPCScriptWord_NPCCommand_jump_if_cutscene_var_equals(u8 *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_jump_if_cutscene_var_equals){ R0, R1, R2, R3 };
}

enum {
    CUTSCENE_JUMP_VAR_INDEX = 1,
    CUTSCENE_JUMP_EXPECTED_VALUE = 2,
    CUTSCENE_JUMP_TARGET = 3,
    CUTSCENE_JUMP_COMMAND_SIZE = 7
};

/* Jump to the script target if the selected cutscene byte matches.
 * Otherwise advance past the entire command. */
static u32 jump_if_cutscene_var_equals(const u8 *script) {
    const CutsceneState *state = eToolkit.CutsceneStatePtr;
    u8 var_index = script[CUTSCENE_JUMP_VAR_INDEX];
    u8 expected = script[CUTSCENE_JUMP_EXPECTED_VALUE];
    u8 actual = ((const u8 *)state)[var_index];

    if (actual != expected)
        return (uintptr_t)&script[CUTSCENE_JUMP_COMMAND_SIZE];

    return call_ReadNPCScriptWord_NPCCommand_jump_if_cutscene_var_equals(
        &script[CUTSCENE_JUMP_TARGET]).word;
}

/* NPCCommand_jump_if_cutscene_var_equals: 0809F2A2-0809F2C0 THUMB */
Next NPCCommand_jump_if_cutscene_var_equals(void) {
    R6 = jump_if_cutscene_var_equals(G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump_if_cutscene_var_not_equal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadNPCScriptWord_result_NPCCommand_jump_if_cutscene_var_not_equal;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_jump_if_cutscene_var_not_equal call_ReadNPCScriptWord_NPCCommand_jump_if_cutscene_var_not_equal(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_jump_if_cutscene_var_not_equal){ R0, R1, R2, R3 };
}

/* Cutscene variable test for a script command. The script holds the variable index
 * at +1 and the expected value at +2. If the variable matches, the command is
 * skipped (7 bytes). Otherwise the script jumps to the pointer word at +3.
 *
 * The jump path calls ReadNPCScriptWord, which leaves r0-r4 as it returns. The
 * adapter therefore keeps the callee's r0 and r1 on that path, and r4 is the
 * cutscene state pointer on both paths. Flags: on the skip path the original's
 * ADDS of script_ptr + 7 sets them. On the jump path the original's MOVS sets N
 * and Z only, and C and V are the callee's leftovers. The wrapper does not return
 * those, so C and V are approximated as 0 there. */
typedef struct {
    u32 script_ptr;     /* new script pointer (r6) */
    bool equal;         /* variable matched the expected value */
    u32 var_value;      /* cutscene variable value (r0 when equal) */
    u32 expected;       /* expected value (r1 when equal) */
    u32 cutscene_state; /* cutscene state pointer (r4 on both paths) */
    u32 flags_a;        /* operands for SET_FLAGS_ADD */
    u32 flags_b;
} CutsceneJumpResult;

static CutsceneJumpResult cutscene_var_jump(u32 script_ptr) {
    CutsceneJumpResult res;
    CutsceneState *cutscene_state = eToolkit.CutsceneStatePtr;
    u32 var_index = LD8(script_ptr + 1);
    u32 expected = LD8(script_ptr + 2);
    u32 var_value = LD8((u32)(uintptr_t)cutscene_state + var_index);

    res.equal = (var_value == expected);
    res.var_value = var_value;
    res.expected = expected;
    res.cutscene_state = (u32)(uintptr_t)cutscene_state;

    if (res.equal) {
        /* Variable matched: skip the 7-byte command. */
        res.script_ptr = script_ptr + 7;
        res.flags_a = script_ptr;
        res.flags_b = 7;
    } else {
        /* Variable differs: jump to the pointer stored after the command. */
        res.script_ptr = call_ReadNPCScriptWord_NPCCommand_jump_if_cutscene_var_not_equal(script_ptr + 3).r0;
        res.flags_a = res.script_ptr;
        res.flags_b = 0;
    }
    return res;
}

/* Thin adapter. On the skip path r0 and r1 take the loaded values. On the jump path
 * they keep what the callee left in them, so they are selected with a mask. r4 is
 * the cutscene state pointer on both paths. */
Next NPCCommand_jump_if_cutscene_var_not_equal(void) {
    CutsceneJumpResult res = cutscene_var_jump(R6);
    u32 mask = 0u - (u32)res.equal;   /* all ones when the variable matched */

    R0 = (res.var_value & mask) | (R0 & ~mask);
    R1 = (res.expected & mask) | (R1 & ~mask);
    R4 = res.cutscene_state;
    R6 = res.script_ptr;
    SET_FLAGS_ADD(res.flags_a, res.flags_b);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_wait_cutscene_var ── */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline void call_npc_disableScript0x19_809f51e_NPCCommand_wait_cutscene_var(OverworldNPCObject *npc) {
    npc_terminate_script_19(npc);
}

enum {
    WAIT_CUTSCENE_VAR_INDEX = 1,
    WAIT_CUTSCENE_VAR_VALUE = 2,
    WAIT_CUTSCENE_VAR_COMMAND_SIZE = 3
};

/* Suspend the NPC's script until the cutscene variable reaches the requested value. */
static u32 npc_wait_for_cutscene_var(OverworldNPCObject *npc, u16 *movementFlags,
                                     OverworldNPCObject *npcAddress, const u8 *script, u32 scriptAddress) {
    npc->CurAction = MOVEMENT_FLAG_WAIT_CUTSCENE_VAR;
    *movementFlags = 0;

    npc->CutsceneVarIndexToWaitFor = script[WAIT_CUTSCENE_VAR_INDEX];
    npc->CutsceneVarValueToWaitFor = script[WAIT_CUTSCENE_VAR_VALUE];

    call_npc_disableScript0x19_809f51e_NPCCommand_wait_cutscene_var(npcAddress);
    return scriptAddress + WAIT_CUTSCENE_VAR_COMMAND_SIZE;
}

Next NPCCommand_wait_cutscene_var(void) {
    R6 = npc_wait_for_cutscene_var(G(OverworldNPCObject, R5),
                                    G(u16, R5 + oOverworldNPCObject_MovementFlag_0a_Unk_0b),
                                    G(OverworldNPCObject, R5), G(u8, R6), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_unk_flags_60_flag_0x200 ── */
/* NPC script command: clear flag 0x200 in the NPC's UnkFlags_60 (despite the
 * "set" in the command's name). The command has no arguments, so the script
 * pointer only advances past the command byte. */
static u32 npc_command_clear_flag_0x200(OverworldNPCObject *npc, u32 script) {
    u32 flags = npc->UnkFlags_60;
    npc->UnkFlags_60 = flags & ~OW_NPC_UNK_FLAGS_60_0x200;
    return script + 1;
}

/* r5 = overworld NPC object, r6 = NPC script pointer -> r6 = next command */
Next NPCCommand_set_unk_flags_60_flag_0x200(void) {
    R6 = npc_command_clear_flag_0x200(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_clear_unk_flags_60_flag_0x200 ── */
/* Set the 0x200 bit of an overworld NPC's UnkFlags_60 and bump the command
 * counter (r6) by one. Returns the incremented counter. */
static u32 npc_command_set_unk_flag_0x200(OverworldNPCObject *npc, u32 counter) {
    u32 flags = npc->UnkFlags_60;
    npc->UnkFlags_60 = flags | OW_NPC_UNK_FLAGS_60_0x200;
    return counter + 1;
}

/* NPCCommand_clear_unk_flags_60_flag_0x200(r5 = NPC object, r6 = counter) -> r6 */
Next NPCCommand_clear_unk_flags_60_flag_0x200(void) {
    R6 = npc_command_set_unk_flag_0x200(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_text_script_index_and_ptr ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_ReadNPCScriptWord_result_NPCCommand_set_text_script_index_and_ptr;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_set_text_script_index_and_ptr call_ReadNPCScriptWord_NPCCommand_set_text_script_index_and_ptr(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_set_text_script_index_and_ptr){ R0, R2, R3 };
}

/* Typed part of NPCCommand_set_text_script_index_and_ptr (0809F31C).
 * Stores the NPC's text-script index (byte at script+1) and the script pointer
 * (word at script+2, read by ReadNPCScriptWord), sets the chatbox flag, and
 * advances the script cursor past this 6-byte command. */
typedef struct {
    u32 text_script_ptr;   /* value stored in the NPC's TextScriptPtr field (returned in r0) */
    u32 next_script_pos;   /* script cursor after this command (returned in r6) */
} NPCTextScriptResult;

static NPCTextScriptResult set_npc_text_script(Rec_set_npc_text_script_npc *npc, Rec_set_npc_text_script_script_pos *script_pos) {
    NPCTextScriptResult out;

    /* Text script index is the byte right after the command opcode. */
    npc->TextScriptIndex = script_pos->unk_01;

    /* Mark the NPC as having a chatbox attached. */
    npc->UnkFlags_60 = npc->UnkFlags_60 | OW_NPC_UNK_FLAGS_60_CHATBOX_FLAG_0x400;

    /* The script pointer is a 32-bit word that starts 2 bytes into the command. */
    out.text_script_ptr = call_ReadNPCScriptWord_NPCCommand_set_text_script_index_and_ptr((u32)(uintptr_t)script_pos + 2).r0;
    npc->TextScriptPtr = out.text_script_ptr;

    /* Skip the whole 6-byte command. */
    out.next_script_pos = (u32)(uintptr_t)script_pos + 6;
    return out;
}

/* NPCCommand_set_text_script_index_and_ptr(r5 = NPC object, r6 = script position)
 *   -> r0 = text script pointer, r1 = TextScriptPtr field offset, r6 = next position.
 * Flags come from the final ADDS r6, #6. */
Next NPCCommand_set_text_script_index_and_ptr(void) {
    u32 old_script_pos = R6;
    NPCTextScriptResult result = set_npc_text_script(G(Rec_set_npc_text_script_npc, R5), G(Rec_set_npc_text_script_script_pos, R6));
    R0 = result.text_script_ptr;
    R1 = oOverworldNPCObject_TextScriptPtr;
    R6 = result.next_script_pos;
    SET_FLAGS_ADD(old_script_pos, 6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_wait_mystery_data_taken ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);
/* generated wrapper: ReadNPCScriptHalfword calls its typed function read_npc_script_halfword_ReadNPCScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadNPCScriptHalfword_NPCCommand_wait_mystery_data_taken(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr) {
    return read_npc_script_halfword_ReadNPCScriptHalfword(addr);
}

void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline void call_npc_disableScript0x19_809f51e_NPCCommand_wait_mystery_data_taken(u32 npc) {
    npc_terminate_script_19(G(OverworldNPCObject, npc));
}

/* Size of the wait_mystery_data_taken script command in bytes:
 * the opcode followed by the 16-bit mystery data id. */
enum { WAIT_MYSTERY_DATA_TAKEN_COMMAND_BYTES = 3 };

/* NPCCommand_wait_mystery_data_taken (0x0809F338): put the NPC into the
 * "wait for mystery data to be taken" state, record the mystery data id
 * that follows the opcode, disable the NPC's script, and advance the
 * script position past this command. Returns the new script position. */
static u32 npc_command_wait_mystery_data_taken(OverworldNPCObject *npc, u32 script_pos) {
    u32 mystery_data_id;

    npc->CurAction = MOVEMENT_FLAG_WAIT_MYSTERY_DATA_TAKEN;
    npc->MovementFlag_0a_Unk_0b = 0;

    /* The mystery data id is a halfword in the script right after the opcode. */
    mystery_data_id = call_ReadNPCScriptHalfword_NPCCommand_wait_mystery_data_taken(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script_pos + 1));
    npc->MysteryDataId = mystery_data_id;

    call_npc_disableScript0x19_809f51e_NPCCommand_wait_mystery_data_taken((uintptr_t)npc);

    return script_pos + WAIT_MYSTERY_DATA_TAKEN_COMMAND_BYTES;
}

/* NPCCommand_wait_mystery_data_taken: r5 = NPC object, r6 = script position -> r6 */
Next NPCCommand_wait_mystery_data_taken(void) {
    R6 = npc_command_wait_mystery_data_taken(G(OverworldNPCObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_obj_window_mode ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_sprite_disableObjWindowMode_result;
/* register form: generated wrapper: sprite_disableObjWindowMode has no typed C interface yet */
static inline call_sprite_disableObjWindowMode_result call_sprite_disableObjWindowMode(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_disableObjWindowMode);
    return (call_sprite_disableObjWindowMode_result){ R1, R3 };
}

typedef struct { u32 r0, r1, r3; } call_sprite_setObjWindowMode_result;
/* register form: generated wrapper: sprite_setObjWindowMode has no typed C interface yet */
static inline call_sprite_setObjWindowMode_result call_sprite_setObjWindowMode(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_setObjWindowMode);
    return (call_sprite_setObjWindowMode_result){ R0, R1, R3 };
}

/* NPCCommand_set_obj_window_mode (0809F354): always disables OBJ window mode, then enables it
 * unless the command's flag byte (at r6 + 1) is nonzero. Advances the script pointer by 2.
 * Returns the values the original leaves in r0, r4, r6 and r7. */
typedef struct {
    u32 r0;
    u32 r4;
    u32 r6;
    u32 r7;
} NpcWindowModeResult;

static NpcWindowModeResult npc_set_obj_window_mode(u32 r5, Rec_npc_set_obj_window_mode_r6_in *r6_in) {
    NpcWindowModeResult res;

    /* The original reads this toolkit field and loads the groundman text pointer
     * without using either; both are kept so r4 and r7 end with the same values. */
    res.r4 = (u32)(uintptr_t)eToolkit.Unk200f3a0_Ptr;
    res.r7 = A_TextScriptGroundmanMinigame;

    call_sprite_disableObjWindowMode(r5);

    u8 enable_flag = r6_in->unk_01;
    if (enable_flag == 0)
        res.r0 = call_sprite_setObjWindowMode(r5).r0;
    else
        res.r0 = enable_flag;

    res.r6 = (u32)(uintptr_t)r6_in + 2;
    return res;
}

/* NPCCommand_set_obj_window_mode(r5, r6) -> r0, r4, r6, r7; flags from the final ADDS r6, #2 */
Next NPCCommand_set_obj_window_mode(void) {
    u32 r6_in = R6;
    NpcWindowModeResult res = npc_set_obj_window_mode(R5, G(Rec_npc_set_obj_window_mode_r6_in, r6_in));
    R0 = res.r0;
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    SET_FLAGS_ADD(r6_in, 2);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_play_music ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);
/* generated wrapper: ReadNPCScriptHalfword calls its typed function read_npc_script_halfword_ReadNPCScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadNPCScriptHalfword_NPCCommand_play_music(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr) {
    return read_npc_script_halfword_ReadNPCScriptHalfword(addr);
}

/* Field names are the callee's role where known: `cursor` is the script cursor it passes back.
 * The others have no known meaning yet, so they are named by position only. */
typedef struct {
    u32 status;
    u32 echoed_arg;
    u32 scratch_a;
    u32 scratch_b;
    u32 kept_context;
    u32 cursor;
    u32 scratch_c;
    u32 toolkit;
} call_PlayMusic_result;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result call_PlayMusic(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* NPCCommand_play_music: 0809F36E-0809F37E THUMB, bn6f npc.s:2780
 *
 * Script command: reads a halfword from the NPC script at (cursor + 1) and
 * plays it as a song, then advances the script cursor past the command.
 * Returns the advanced cursor. The callee's other outputs are left in place
 * by the adapter, as the original leaves them.
 */
enum {
    NPC_PLAY_MUSIC_COMMAND_BYTES = 3   /* size of the play-music command in the script */
};

static u32 npc_command_play_music(u32 script_cursor, u32 arg2) {
    /* The song is the halfword that follows the command byte. */
    u32 song = call_ReadNPCScriptHalfword_NPCCommand_play_music(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script_cursor + 1));

    /* PlayMusic takes the song as a u8, so only the low byte is used there. */
    call_PlayMusic_result played = call_PlayMusic(song, arg2);

    /* Skip the whole command. */
    return played.cursor + NPC_PLAY_MUSIC_COMMAND_BYTES;
}

Next NPCCommand_play_music(void) {
    R6 = npc_command_play_music(R6, R2);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_sprite_0x3_bit5 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_sprite_setField0x3Bit5_result;
/* register form: generated wrapper: sprite_setField0x3Bit5 has no typed C interface yet */
static inline call_sprite_setField0x3Bit5_result call_sprite_setField0x3Bit5(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_setField0x3Bit5);
    return (call_sprite_setField0x3Bit5_result){ R0, R1, R3 };
}

/* Set bit 5 of the sprite's field 0x3 (via sprite_setField0x3Bit5), then
 * advance the NPC command cursor r6 by one. Returns the new cursor value. */
static u32 npc_cmd_set_sprite_bit5_advance(u32 sprite, u32 cmd_cursor) {
    call_sprite_setField0x3Bit5(sprite);
    return cmd_cursor + 1;
}

/* NPCCommand_set_sprite_0x3_bit5(r5 = sprite, r6 = command cursor) */
Next NPCCommand_set_sprite_0x3_bit5(void) {
    u32 old_cursor = R6;
    R6 = npc_cmd_set_sprite_bit5_advance(R5, R6);
    SET_FLAGS_ADD(old_cursor, 1);   /* the final ADDS r6, #1 sets N Z C V */
    RETURN_TO_CALLER();
}

/* ── NPCCommand_remove_shadow_ignore_flags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_sprite_removeShadow_result;
/* register form: generated wrapper: sprite_removeShadow has no typed C interface yet */
static inline call_sprite_removeShadow_result call_sprite_removeShadow_NPCCommand_remove_shadow_ignore_flags(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_removeShadow);
    return (call_sprite_removeShadow_result){ R0, R1, R3 };
}

/* NPCCommand_remove_shadow_ignore_flags (0x0809F388): remove the sprite's shadow,
 * then advance the command counter in r6 regardless of the shadow state. */

/* sprite_removeShadow(r5 = sprite) -> r0 r1 r3; this wrapper leaves those registers set. */
static void remove_shadow_of_sprite(u32 sprite) {
    call_sprite_removeShadow_NPCCommand_remove_shadow_ignore_flags(sprite);
}

/* Flags come from the final ADDS r6, #1, computed from r6 as the callee left it. */
Next NPCCommand_remove_shadow_ignore_flags(void) {
    remove_shadow_of_sprite(R5);
    SET_FLAGS_ADD(R6, 1);
    R6 = R6 + 1;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_do_camera_shake ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);
/* generated wrapper: ReadNPCScriptHalfword calls its typed function read_npc_script_halfword_ReadNPCScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadNPCScriptHalfword_NPCCommand_do_camera_shake(u32 addr) {
    return read_npc_script_halfword_ReadNPCScriptHalfword(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, addr));
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result call_camera_initShakeEffect_80302a8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result){ R2 };
}

/* Camera shake NPC command. The script stream pointer is r6: byte +1 selects the
 * shake kind, halfword +2 gives its parameter, and the command is 4 bytes long.
 * Returns the advanced script pointer. */
static u32 advance_camera_shake_command(Rec_advance_camera_shake_command_script_ptr *script_ptr) {
    u32 shake_param = call_ReadNPCScriptHalfword_NPCCommand_do_camera_shake((u32)(uintptr_t)script_ptr + 2);
    u32 shake_kind = script_ptr->unk_01;
    call_camera_initShakeEffect_80302a8(shake_kind, shake_param);
    return (u32)(uintptr_t)script_ptr + 4;
}

/* Adapter. The original's last flag-setting instruction is the final ADDS of r6 + 4,
 * so the flags come from that add, using the pointer as it was on entry. */
Next NPCCommand_do_camera_shake(void) {
    u32 script_ptr = R6;
    R6 = advance_camera_shake_command(G(Rec_advance_camera_shake_command_script_ptr, script_ptr));
    SET_FLAGS_ADD(script_ptr, 4);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump_if_anim_not_equal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadNPCScriptWord_result_NPCCommand_jump_if_anim_not_equal;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_jump_if_anim_not_equal call_ReadNPCScriptWord_NPCCommand_jump_if_anim_not_equal(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_jump_if_anim_not_equal){ R0, R1, R2, R3 };
}

/* NPCCommand_jump_if_anim_not_equal: 0809F3A6-0809F3C0 THUMB, bn6f npc.s:2902
 *
 * Script command: if the NPC's current animation differs from the byte in the
 * script, jump to the script word that follows (skipping 2 bytes of the command
 * and reading the target from the next word). Otherwise skip the whole 6-byte
 * command. The script pointer is returned in r6.
 *
 * Flags come from the last flag-setting op: ADDS(script, 6) when falling through,
 * ADDS(jump target, 0) when jumping. The result struct carries both operands.
 */
typedef struct {
    u32 r0, r1, r2, r3;   /* outputs */
    u32 r6;               /* new script pointer */
    u32 flag_lhs;         /* operands of the final ADDS, for the N/Z/C/V flags */
    u32 flag_rhs;
} NPCJumpResult;

static NPCJumpResult jump_if_anim_not_equal(Rec_jump_if_anim_not_equal_npc *npc, Rec_jump_if_anim_not_equal_script *script, u32 r2, u32 r3) {
    NPCJumpResult res;
    u32 script_anim = script->unk_01;
    u32 current_anim = npc->AnimationSelect;

    res.r2 = r2;
    res.r3 = r3;
    res.r0 = script_anim;
    res.r1 = current_anim;

    if (current_anim == script_anim) {
        /* Animation matches: skip this command. */
        res.r6 = (u32)(uintptr_t)script + 6;
        res.flag_lhs = (u32)(uintptr_t)script;
        res.flag_rhs = 6;
        return res;
    }

    /* Animation differs: read the jump target that follows the command. */
    {
        u32 next_word = (u32)(uintptr_t)script + 2;
        call_ReadNPCScriptWord_result_NPCCommand_jump_if_anim_not_equal read = call_ReadNPCScriptWord_NPCCommand_jump_if_anim_not_equal(next_word);
        res.r0 = read.r0;
        res.r1 = read.r1;
        res.r2 = read.r2;
        res.r3 = read.r3;
        res.r6 = read.r0;
        res.flag_lhs = read.r0;
        res.flag_rhs = 0;
    }
    return res;
}

/* sub_809F3A6(r5 = NPC object, r6 = script pointer, r2, r3) -> r0, r1, r2, r3, r6, flags */
Next NPCCommand_jump_if_anim_not_equal(void) {
    NPCJumpResult res = jump_if_anim_not_equal(G(Rec_jump_if_anim_not_equal_npc, R5), G(Rec_jump_if_anim_not_equal_script, R6), R2, R3);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R6 = res.r6;
    SET_FLAGS_ADD(res.flag_lhs, res.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_set_text_script_index_and_ptr_to_decomp_buffer ── */
/* Layout of the "set text script" script command. */
enum {
    SET_TEXT_SCRIPT_ARG_INDEX = 1,      /* byte holding the text script index */
    SET_TEXT_SCRIPT_COMMAND_LENGTH = 2  /* opcode byte plus the index byte */
};

/* Set the NPC's text script index and text script pointer from a script command, and
 * turn on the chatbox flag. Returns the command's length so the script can advance past it. */
static u32 npc_set_text_script_from_command(OverworldNPCObject *npc, const u8 *command) {
    npc->TextScriptIndex = command[SET_TEXT_SCRIPT_ARG_INDEX];

    /* Turn on the chatbox flag, keeping the other unk flags. */
    npc->UnkFlags_60 |= OW_NPC_UNK_FLAGS_60_CHATBOX_FLAG_0x400;

    /* Point the NPC at the decompressed text script buffer. */
    npc->TextScriptPtr = A_byte_202FA04;

    return SET_TEXT_SCRIPT_COMMAND_LENGTH;
}

/* NPCCommand_set_text_script_index_and_ptr_to_decomp_buffer: r5 = NPC, r6 = command ptr -> r6 */
Next NPCCommand_set_text_script_index_and_ptr_to_decomp_buffer(void) {
    R6 += npc_set_text_script_from_command(G(OverworldNPCObject, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump_alt ── */
/* NPC script operand layout: the jump argument (a 32-bit script word) sits
 * this many bytes after the opcode's script pointer. */
enum { NPC_JUMP_OPERAND_OFFSET = 5 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, extra1, extra2, extra3; } call_ReadNPCScriptWord_result;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result call_ReadNPCScriptWord(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result){ R0, R1, R2, R3 };
}

/* NPCCommand_jump_alt -- NPC script "jump alt" command.
 * The NPC script pointer lives in r6 on entry. The command reads a word from
 * the script at pointer+5 (its jump argument) and that word becomes the new
 * script position in r6. ReadNPCScriptWord leaves its extra results behind in
 * r1-r3; r2 is one of this routine's outputs and stays exactly as the callee
 * set it, so the adapter does not need to write it. */
static u32 npc_command_jump_alt_read_target(u32 script_ptr) {
    call_ReadNPCScriptWord_result read =
        call_ReadNPCScriptWord(script_ptr + NPC_JUMP_OPERAND_OFFSET);
    return read.value;
}

Next NPCCommand_jump_alt(void) {
    R6 = npc_command_jump_alt_read_target(R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_init_leap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline u32 call_npc_disableScript0x19_809f51e_NPCCommand_init_leap(OverworldNPCObject *npc) {
    npc_terminate_script_19(npc);
    return 1;
}

/* NPC leap setup: copies four parameter bytes from the script into the NPC object,
 * sets the current action to hop/leap with a movement flag of 8, then runs the
 * disable-script step. Returns that step's r0. The adapter advances the script pointer by 5. */
static u32 npc_init_leap_from_script(OverworldNPCObject *npc, Rec_npc_init_leap_from_script_script *script) {
    npc->MovementSpeed = script->unk_01;
    npc->MovementDistance = script->unk_02;
    npc->Undetected_06 = script->unk_03;
    npc->MovementCoordOffset = script->unk_04;
    npc->CurAction = MOVEMENT_FLAG_HOP_OR_LEAP;
    npc->MovementFlag_0a_Unk_0b = 8;
    return call_npc_disableScript0x19_809f51e_NPCCommand_init_leap(npc);
}

/* NPCCommand_init_leap: r5 = NPC object, r6 = script pointer.
 * Returns r0 from the disable-script step. r6 advances by 5 and sets nz/c/v as ADDS does. */
Next NPCCommand_init_leap(void) {
    R0 = npc_init_leap_from_script(G(OverworldNPCObject, R5), G(Rec_npc_init_leap_from_script_script, R6));
    SET_FLAGS_ADD(R6, 5);
    R6 = R6 + 5;
    RETURN_TO_CALLER();
}

/* ── NPCCommand_init_vertical_movement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline u32 call_npc_disableScript0x19_809f51e_NPCCommand_init_vertical_movement(OverworldNPCObject *npc) {
    npc_terminate_script_19(npc);
    return 1;
}

/* NPC command 0x?? "init vertical movement": copies the movement speed, distance and
 * the Undetected_06 byte from the script command, sets the default moving action and a
 * flag value of 8, then runs the NPC's disable-script helper. Returns the helper's r0,
 * the byte read for r2, and the advanced script pointer. */
typedef struct {
    u32 r0;
    u32 r2;
    u32 r6;
} VerticalMovementInit;

static VerticalMovementInit init_vertical_movement(OverworldNPCObject *npc, Rec_init_vertical_movement_command *command) {
    VerticalMovementInit out;
    u32 movement_speed = command->unk_01;
    u32 movement_distance = command->unk_02;
    u32 undetected_06 = command->unk_03;

    npc->MovementSpeed = movement_speed;
    npc->MovementDistance = movement_distance;
    npc->Undetected_06 = undetected_06;

    npc->CurAction = MOVEMENT_FLAG_DEFAULT_MOVING;
    npc->MovementFlag_0a_Unk_0b = 8;

    out.r0 = call_npc_disableScript0x19_809f51e_NPCCommand_init_vertical_movement(npc);
    out.r2 = undetected_06;
    out.r6 = (u32)(uintptr_t)command + 4;   /* skip the 4-byte command */
    return out;
}

/* NPCCommand_init_vertical_movement: 0809F418-0809F438 THUMB, bn6f npc.s:3037
 *   inputs:  r5 r6 lr
 *   outputs: nz c v r0 r2 r6 lr */
Next NPCCommand_init_vertical_movement(void) {
    u32 entry_r6 = R6;
    VerticalMovementInit res = init_vertical_movement(G(OverworldNPCObject, R5), G(Rec_init_vertical_movement_command, R6));
    R0 = res.r0;
    R2 = res.r2;
    R6 = res.r6;
    SET_FLAGS_ADD(entry_r6, 4);   /* the original's last flag-setting op is ADDS r6, #4 */
    RETURN_TO_CALLER();
}

/* ── NPCCommand_init_diagonal_leap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline u32 call_npc_disableScript0x19_809f51e_NPCCommand_init_diagonal_leap(OverworldNPCObject *npc) {
    npc_terminate_script_19(npc);
    return 1;
}

/* Start a diagonal hop/leap for an NPC from its command bytes:
 * copy speed, distance, flag and coordinate offset from the command, mark the NPC
 * as hopping, set the 0x10 movement flag, and stop its script (npc_disableScript0x19_809f51e).
 * Returns the callee's r0 and the command pointer advanced past the 5-byte command. */
typedef struct {
    u32 r0;
    u32 cmd_next;
} LeapInitResult;

static LeapInitResult init_diagonal_leap(OverworldNPCObject *npc, Rec_init_diagonal_leap_cmd *cmd) {
    LeapInitResult out;

    npc->MovementSpeed = cmd->unk_01;
    npc->MovementDistance = cmd->unk_02;
    npc->Undetected_06 = cmd->unk_03;
    npc->MovementCoordOffset = cmd->unk_04;

    npc->CurAction = MOVEMENT_FLAG_HOP_OR_LEAP;
    npc->MovementFlag_0a_Unk_0b = 0x10;

    out.r0 = call_npc_disableScript0x19_809f51e_NPCCommand_init_diagonal_leap(npc);
    out.cmd_next = (u32)(uintptr_t)cmd + 5;
    return out;
}

/* NPCCommand_init_diagonal_leap: r5 = NPC object, r6 = command pointer.
 * Outputs: r0 = callee result, r6 = command pointer + 5, flags from that ADDS. */
Next NPCCommand_init_diagonal_leap(void) {
    u32 cmd = R6;
    LeapInitResult res = init_diagonal_leap(G(OverworldNPCObject, R5), G(Rec_init_diagonal_leap_cmd, cmd));
    R0 = res.r0;
    R6 = res.cmd_next;
    SET_FLAGS_ADD(cmd, 5);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_init_groundman_minigame_prog ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr);
/* generated wrapper: ReadNPCScriptHalfword calls its typed function read_npc_script_halfword_ReadNPCScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadNPCScriptHalfword_NPCCommand_init_groundman_minigame_prog(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr) {
    return read_npc_script_halfword_ReadNPCScriptHalfword(addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_NPCCommand_init_groundman_minigame_prog(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r1, r2, r5, r6; } call_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex_result;
/* register form: generated wrapper: GetGroundmanMinigameProgGridCoordsAndTextScriptIndex has no typed C interface yet */
static inline call_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex_result call_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetGroundmanMinigameProgGridCoordsAndTextScriptIndex);
    return (call_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex_result){ R1, R2, R5, R6 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; } call_ConvertGroundmanMinigameGridCoordsToMapCoords_result;
/* register form: generated wrapper: ConvertGroundmanMinigameGridCoordsToMapCoords has no typed C interface yet */
static inline call_ConvertGroundmanMinigameGridCoordsToMapCoords_result call_ConvertGroundmanMinigameGridCoordsToMapCoords(u32 r0) {
    R0 = r0;
    GUEST_CALL(ConvertGroundmanMinigameGridCoordsToMapCoords);
    return (call_ConvertGroundmanMinigameGridCoordsToMapCoords_result){ R0, R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_NPCCommand_init_groundman_minigame_prog;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_NPCCommand_init_groundman_minigame_prog call_sprite_load_NPCCommand_init_groundman_minigame_prog(u32 r0, u32 r1, u32 r2, ObjectHeader *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_NPCCommand_init_groundman_minigame_prog){ R4, R5 };
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result_NPCCommand_init_groundman_minigame_prog;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_NPCCommand_init_groundman_minigame_prog call_sprite_loadAnimationData_NPCCommand_init_groundman_minigame_prog(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_NPCCommand_init_groundman_minigame_prog){ R4, R5 };
}

typedef struct { u32 r2, r5; bool c; } call_FreeOverworldNPCObject_result_NPCCommand_init_groundman_minigame_prog;
/* register form: generated wrapper: FreeOverworldNPCObject has no typed C interface yet */
static inline call_FreeOverworldNPCObject_result_NPCCommand_init_groundman_minigame_prog call_FreeOverworldNPCObject_NPCCommand_init_groundman_minigame_prog(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FreeOverworldNPCObject);
    return (call_FreeOverworldNPCObject_result_NPCCommand_init_groundman_minigame_prog){ R2, R5, CARRY_FLAG() };
}

void npc_terminate_script_19(OverworldNPCObject *npc);
/* generated wrapper: npc_disableScript0x19_809f51e calls its typed function npc_terminate_script_19 directly (C values, no guest registers) */
static inline void call_npc_disableScript0x19_809f51e_NPCCommand_init_groundman_minigame_prog(u32 npc) {
    npc_terminate_script_19(G(OverworldNPCObject, npc));
}

/* Remove a minigame prog that should not appear: set up a placeholder sprite,
 * then free the NPC object and disable its script. */
static void remove_groundman_prog(ObjectHeader *npc) {
    npc->Flags = OBJECT_FLAG_ACTIVE;
    call_sprite_load_NPCCommand_init_groundman_minigame_prog(0x80, 0x1C, 0xA0, npc);
    call_sprite_loadAnimationData_NPCCommand_init_groundman_minigame_prog((uintptr_t)npc);
    call_FreeOverworldNPCObject_NPCCommand_init_groundman_minigame_prog(npc);
    call_npc_disableScript0x19_809f51e_NPCCommand_init_groundman_minigame_prog((uintptr_t)npc);
}

/* NPC script command: spawn one prog of the GroundMan minigame.
 * `script` points at the command byte; the u16 after it is the prog's event flag.
 * Returns the new script position (unchanged if the prog was removed). */
static u32 init_groundman_minigame_prog(u32 npc_addr, u32 script) {
    OverworldNPCObject *npc = G(OverworldNPCObject, npc_addr);
    u32 progFlag = call_ReadNPCScriptHalfword_NPCCommand_init_groundman_minigame_prog(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script + 1));

    /* flag set: this prog was already picked up */
    if (!call_TestEventFlag_NPCCommand_init_groundman_minigame_prog(progFlag)) {
        remove_groundman_prog(G(ObjectHeader, npc_addr));
        return script;
    }

    progFlag = call_ReadNPCScriptHalfword_NPCCommand_init_groundman_minigame_prog(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, script + 1));
    call_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex_result prog =
        call_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex(progFlag);
    u32 gridCoords = prog.r1;
    u32 textScriptIndex = prog.r2;

    /* no grid coordinates: this prog entry does not exist */
    if (gridCoords == 0) {
        remove_groundman_prog(G(ObjectHeader, npc_addr));
        return script;
    }

    npc->TextScriptIndex = textScriptIndex;
    npc->TextScriptPtr = A_TextScriptGroundmanMinigame;

    call_ConvertGroundmanMinigameGridCoordsToMapCoords_result pos =
        call_ConvertGroundmanMinigameGridCoordsToMapCoords(gridCoords);
    ST32(npc_addr + oOverworldNPCObject_X, pos.r0);
    ST32(npc_addr + oOverworldNPCObject_Y, pos.r1);
    ST32(npc_addr + oOverworldNPCObject_Z, pos.r2);

    u32 flags = npc->UnkFlags_60;
    flags |= OW_NPC_UNK_FLAGS_60_0x1000 | OW_NPC_UNK_FLAGS_60_CHATBOX_FLAG_0x400;
    npc->UnkFlags_60 = flags;

    return script + 3;
}

/* NPCCommand_init_groundman_minigame_prog(r5 = NPC object, r6 = script pointer) -> r6
 * r2 is left as the last callee set it; r5 is unchanged. */
Next NPCCommand_init_groundman_minigame_prog(void) {
    R6 = init_groundman_minigame_prog(R5, R6);
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jack_out ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sprite_getFrameParameters_result_NPCCommand_jack_out;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_NPCCommand_jack_out call_sprite_getFrameParameters_NPCCommand_jack_out(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_NPCCommand_jack_out){ R2 };
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* NPC script command "jack out": play the log-out animation on the current NPC,
 * make it non-interactable and non-solid, spawn the jack-out effect at its
 * position and play the log-out sound.
 * Returns the script pointer advanced past this one-byte command. */
static u32 npc_command_jack_out(OverworldNPCObject *npc) {
    /* The jack-out animations (palette fades to clear) come in 8 facing directions. */
    u32 facing = call_sprite_getFrameParameters_NPCCommand_jack_out((uintptr_t)npc).r2 & 7;
    u32 animation = facing + 0x21;

    npc->AnimationSelect = animation;
    /* A value that differs from the selection forces an animation update. */
    npc->AnimationSelectUpdate = ~animation;

    u32 flags = npc->UnkFlags_60;
    npc->UnkFlags_60 = flags | (OW_NPC_UNK_FLAGS_60_DISABLE_INTERACTION
                  | OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION_0x10);

    call_SpawnOverworldMapObject_result effect = call_SpawnOverworldMapObject(
        0,
        LD32((uintptr_t)npc + oOverworldNPCObject_X),
        LD32((uintptr_t)npc + oOverworldNPCObject_Y),
        LD32((uintptr_t)npc + oOverworldNPCObject_Z),
        1);

    /* PlaySoundEffect also takes r2, as left by the spawn call. */
    call_PlaySoundEffect_result sound = call_PlaySoundEffect(SOUND_LOG_OUT_76, effect.r2);

    return sound.r6 + 1;
}

/* NPCCommand_jack_out(r5 = NPC object, r6 = script pointer) -> r6 */
Next NPCCommand_jack_out(void) {
    u32 npc = R5;
    R6 = npc_command_jack_out(G(OverworldNPCObject, npc));
    R5 = npc; /* spawning the effect leaves its object in r5 */
    RETURN_TO_CALLER();
}

/* ── NPCCommand_jump_if_screen_fade_active ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_screenFade_80062C8_result;
/* register form: generated wrapper: screenFade_80062C8 has no typed C interface yet */
static inline call_screenFade_80062C8_result call_screenFade_80062C8(void) {
    GUEST_CALL(screenFade_80062C8);
    return (call_screenFade_80062C8_result){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3; } call_ReadNPCScriptWord_result_NPCCommand_jump_if_screen_fade_active;
/* register form: generated wrapper: ReadNPCScriptWord has no typed C interface yet */
static inline call_ReadNPCScriptWord_result_NPCCommand_jump_if_screen_fade_active call_ReadNPCScriptWord_NPCCommand_jump_if_screen_fade_active(u32 r0) {
    R0 = r0;
    GUEST_CALL(ReadNPCScriptWord);
    return (call_ReadNPCScriptWord_result_NPCCommand_jump_if_screen_fade_active){ R0, R1, R2, R3 };
}

/* NPCCommand_jump_if_screen_fade_active: 0809F4EE-0809F506 THUMB, bn6f npc.s:3224
 *
 * If a screen fade is running, the script jumps to the position that
 * ReadNPCScriptWord reads from the byte after the command. Otherwise the
 * command is skipped (5 bytes).
 *
 * The flags come from an ADDS: on the jump path it is "value + 0", and on the
 * skip path it is "old position + 5". Returning the operands lets the adapter
 * set the flags without branching. */
typedef struct {
    u32 script_pos;  /* new script position (r6) */
    u32 flag_a;      /* first operand of the flag-setting add */
    u32 flag_b;      /* second operand of the flag-setting add */
} ScreenFadeJumpResult;

static ScreenFadeJumpResult npc_jump_if_screen_fade_active(u32 script_pos) {
    ScreenFadeJumpResult res;

    if (call_screenFade_80062C8().r1 == 0) {
        /* No fade running: skip this command. */
        res.script_pos = script_pos + 5;
        res.flag_a = script_pos;
        res.flag_b = 5;
        return res;
    }

    /* Fade running: jump to the address stored after the command. */
    u32 target = call_ReadNPCScriptWord_NPCCommand_jump_if_screen_fade_active(script_pos + 1).r0;
    res.script_pos = target;
    res.flag_a = target;
    res.flag_b = 0;
    return res;
}

Next NPCCommand_jump_if_screen_fade_active(void) {
    ScreenFadeJumpResult res = npc_jump_if_screen_fade_active(R6);
    R6 = res.script_pos;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── setNPCScript_809F506 ── */
/* Point an overworld NPC at a new animation script and clear its script state:
 * the terminate and chat-trigger flags and the secondary script pointer. */
static void set_npc_script(OverworldNPCObject *npc, u32 script) {
    npc->AnimationScriptPtr = script;
    npc->TerminateScript_19 = 0;
    npc->ChatTriggered = 0;
    npc->TerminateScript_1f = 0;
    npc->UnkNPCScriptPtr_5c = 0;
}

/* setNPCScript_809F506(r0 = script, r5 = NPC object); returns nothing.
 * The original leaves r0 at 0 on return. */
Next setNPCScript_809F506(void) {
    set_npc_script(G(OverworldNPCObject, R5), R0);
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── npc_enableScript0x19_809f516 ── */
/* Clear the overworld NPC's script-0x19 "terminate script" flag, which re-enables
 * the script. Returns 0, the value stored (left in r0 by the original). */
u32 enable_npc_script_0x19(u32 npc) {
    ST8(npc + oOverworldNPCObject_TerminateScript_19, 0);
    return 0;
}

/* npc_enableScript0x19_809f516(r5 = NPC object) -> r0 = 0, nz */
Next npc_enableScript0x19_809f516(void) {
    R0 = enable_npc_script_0x19(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── npc_createInteractionAreas_809F526 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result_npc_createInteractionAreas_809F526;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_npc_createInteractionAreas_809F526 call_checkZCoordModifiers_8031612_npc_createInteractionAreas_809F526(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_npc_createInteractionAreas_809F526){ R0, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r7; } call_createOWObjectInteractionArea_80037ac_result_npc_createInteractionAreas_809F526;
/* register form: generated wrapper: createOWObjectInteractionArea_80037ac has no typed C interface yet */
static inline call_createOWObjectInteractionArea_80037ac_result_npc_createInteractionAreas_809F526 call_createOWObjectInteractionArea_80037ac_npc_createInteractionAreas_809F526(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(createOWObjectInteractionArea_80037ac);
    return (call_createOWObjectInteractionArea_80037ac_result_npc_createInteractionAreas_809F526){ R2, R3, R7 };
}

typedef struct {
    u32 r2;
    u32 r3;
} InteractionAreaLeftovers;

/* Offset from the NPC's position to the center of its interaction areas, in 16.16 fixed point. */
static u32 npc_center_offset(u32 npc, u32 field) {
    return (u32)LDS8(npc + field) << 16;
}

/* Register this frame's interaction areas for an active overworld NPC, then clear its
 * two area fields. r2/r3 are leftovers of the area requests; an inactive NPC leaves
 * the values passed in. */
static InteractionAreaLeftovers npc_create_interaction_areas(u32 npc, u32 r2, u32 r3) {
    InteractionAreaLeftovers out = { r2, r3 };
    u32 npcFlags = LD32(npc + oOverworldNPCObject_UnkFlags_60);

    if (LD8(npc + oOverworldNPCObject_ObjectHeader) & OBJECT_FLAG_ACTIVE) {
        u32 bodyFlags = OW_OBJECT_INTERACTION_AREA_FLAG_0x20000;
        if (npcFlags & OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION)
            bodyFlags = 0;

        u32 x = LD32(npc + oOverworldNPCObject_X)
              + npc_center_offset(npc, oOverworldNPCObject_CenterOffsetX);
        u32 y = LD32(npc + oOverworldNPCObject_Y)
              + npc_center_offset(npc, oOverworldNPCObject_CenterOffsetY);

        /* While interaction is locked, the height comes from the map's Z modifiers. */
        u32 z;
        if (LD8(npc + oOverworldNPCObject_InteractionLocked) != 0)
            z = call_checkZCoordModifiers_8031612_npc_createInteractionAreas_809F526(npc + oOverworldNPCObject_Coords).r0 << 16;
        else
            z = LD32(npc + oOverworldNPCObject_Z);
        z += npc_center_offset(npc, oOverworldNPCObject_CenterOffsetZ);

        u32 radiusAndZReach = LD16(npc + oOverworldNPCObject_CollisionRadius_ZReach);

        /* First area: the NPC's body. */
        call_createOWObjectInteractionArea_80037ac_npc_createInteractionAreas_809F526(
            x, y, z, radiusAndZReach, bodyFlags,
            OW_OBJECT_INTERACTION_AREA_FLAG_0x1
                | OW_OBJECT_INTERACTION_AREA_FLAG_0x10000
                | OW_OBJECT_INTERACTION_AREA_FLAG_0x40000,
            npc + oOverworldNPCObject_BusyFlag);

        if (npcFlags & (OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION
                        | OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION_0x10)) {
            out.r2 = z;
            out.r3 = radiusAndZReach;
        } else {
            /* Second area: where the NPC can be interacted with. */
            call_createOWObjectInteractionArea_80037ac_result_npc_createInteractionAreas_809F526 area =
                call_createOWObjectInteractionArea_80037ac_npc_createInteractionAreas_809F526(
                    x, y, z, radiusAndZReach,
                    OW_OBJECT_INTERACTION_AREA_FLAG_0x400000,
                    OW_OBJECT_INTERACTION_AREA_FLAG_0x200000
                        | OW_OBJECT_INTERACTION_AREA_FLAG_0x800000,
                    npc + oOverworldNPCObject_InteractionAreaHandle);
            out.r2 = area.r2;
            out.r3 = area.r3;
        }
    }

    ST32(npc + oOverworldNPCObject_BusyFlag, 0);
    ST32(npc + oOverworldNPCObject_InteractionAreaHandle, 0);
    return out;
}

/* npc_createInteractionAreas_809F526(r5 = overworld NPC object) -> r2, r3; r5 kept */
Next npc_createInteractionAreas_809F526(void) {
    u32 npc = R5;
    InteractionAreaLeftovers out = npc_create_interaction_areas(npc, R2, R3);
    R2 = out.r2;
    R3 = out.r3;
    R5 = npc;
    RETURN_TO_CALLER();
}

/* ── npc_rebuildInteractionArea_809F5B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r7; } call_createOWObjectInteractionArea_80037ac_result;
/* register form: generated wrapper: createOWObjectInteractionArea_80037ac has no typed C interface yet */
static inline call_createOWObjectInteractionArea_80037ac_result call_createOWObjectInteractionArea_80037ac(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(createOWObjectInteractionArea_80037ac);
    return (call_createOWObjectInteractionArea_80037ac_result){ R2, R3, R7 };
}

/* Rebuild this NPC's overworld interaction area around its next position:
 * NextX/Y/Z plus the signed-byte center offsets, shifted into the upper
 * 16 bits like all overworld coordinates. Then clear the NPC's Unk_54 slot
 * (the callee writes through the r6 pointer, so the store must come after).
 * Skipped entirely when the disable-collision flag is set. On that path r2
 * passes through unchanged; after the call r2 is the callee's result. The
 * original restores r5 (push/pop around the call), so r5 always ends as it
 * came in — the wrapper clobbers the guest R5 register, hence the out-param. */
static void refresh_npc_interaction_area(OverworldNPCObject *npc_ptr, u32 r2_in, u32 *r2_out, u32 *r5_out)
{
    u32 flags = npc_ptr->UnkFlags_60;
    u32 r2 = r2_in;

    if ((flags & OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION) == 0) {
        s32 center_x = (s8)npc_ptr->CenterOffsetX;
        s32 center_y = (s8)npc_ptr->CenterOffsetY;
        s32 center_z = (s8)npc_ptr->CenterOffsetZ;

        u32 x = npc_ptr->NextX + (center_x << 16);
        u32 y = npc_ptr->NextY + (center_y << 16);
        u32 z = npc_ptr->NextZ + (center_z << 16);

        r2 = call_createOWObjectInteractionArea_80037ac(
                 x, y, z,
                 0x804,
                 OW_OBJECT_INTERACTION_AREA_FLAG_0x80000,
                 OW_OBJECT_INTERACTION_AREA_FLAG_0x10000 | OW_OBJECT_INTERACTION_AREA_FLAG_0x40000,
                 (u32)(uintptr_t)npc_ptr + oOverworldNPCObject_InteractionAreaPtr).r2;
    }

    npc_ptr->InteractionAreaPtr = 0;
    *r2_out = r2;
    *r5_out = (u32)(uintptr_t)npc_ptr;
}

/* npc_rebuildInteractionArea_809F5B0(r5 = NPC object pointer) -> r2 (call result or pass-through), r5 (unchanged) */
Next npc_rebuildInteractionArea_809F5B0(void) {
    u32 r2_out;
    u32 r5_out;
    refresh_npc_interaction_area(G(OverworldNPCObject, R5), R2, &r2_out, &r5_out);
    R2 = r2_out;
    R5 = r5_out;
    RETURN_TO_CALLER();
}

/* ── npc_beginChatboxState_809F5FC ── */
/* Start the chatbox state for an overworld NPC: save its current action and
 * movement flag so they can be restored afterwards, then clear the action and
 * the halfword that follows the movement flag. */
static void npc_begin_chatbox_state(OverworldNPCObject *npc) {
    npc->CurActionBackup = npc->CurAction;
    npc->MovementFlagBackup = npc->MovementFlag_0a;
    npc->CurState = NPC_CUR_STATE_IN_CHATBOX;
    npc->CurAction = 0;
    npc->MovementFlag_0a_Unk_0b = 0;
}

/* npc_beginChatboxState_809F5FC: input is the NPC object; no outputs. */
Next npc_beginChatboxState_809F5FC(void) {
    npc_begin_chatbox_state(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_resetToStandardState_809F612 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation(u32 animation_index, u32 object_addr) {
    R0 = animation_index;
    R5 = object_addr;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct {
    u32 first_out, second_out, third_out, fourth_out, fifth_out;
    bool carry_out, overflow_out;
} call_sprite_loadAnimationData_result_npc_resetToStandardState_809F612;

/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_npc_resetToStandardState_809F612
call_sprite_loadAnimationData_npc_resetToStandardState_809F612(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_npc_resetToStandardState_809F612){
        R1, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG()
    };
}

/* Reset an overworld NPC to its standard state: restore the backed-up action and
 * movement flag, restart its idle animation unless it is flagged to face the
 * player when interacted with, and clear the chat-triggered flag. */
static void reset_npc_standard_state(OverworldNPCObject *npc) {
    u32 object_addr = (uintptr_t)npc;

    npc->CurState = NPC_CUR_STATE_STANDARD;
    npc->CurAction = npc->CurActionBackup;
    npc->MovementFlag_0a = npc->MovementFlagBackup;

    /* Skip the animation reset for NPCs that turn to face the player. */
    if ((npc->UnkFlags_60 &
         (OW_NPC_UNK_FLAGS_60_0x1000 | OW_NPC_UNK_FLAGS_60_FACE_PLAYER_WHEN_INTERACTED)) == 0) {
        call_sprite_setAnimation(npc->AnimationSelect, object_addr);
        call_sprite_loadAnimationData_npc_resetToStandardState_809F612(object_addr);
    }

    npc->ChatTriggered = 0;
}

/* npc_resetToStandardState_809F612: r5 = NPC object pointer, preserved except
 * where the animation reload leaves it (set by the wrapper). */
Next npc_resetToStandardState_809F612(void) {
    reset_npc_standard_state(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_overworld_CheckStateFlags50000_809F638 ── */
/* Mask of interaction-area state bits (0x50000) tested by this NPC check. */
#define INTERACTION_STATE_MASK_50000 0x50000u

/* Result of the state-flag test: result is 1 if any masked bit is set, else 0.
 * mask is the bit mask that was tested, returned because the original leaves it in the output. */
typedef struct {
    u32 result;
    u32 mask;
} StateFlagCheck;

/* Returns 1 if the NPC's interaction-area state word has any bit from 0x50000 set, else 0. */
static StateFlagCheck npc_check_interaction_state_50000(OverworldNPCObject *npc) {
    StateFlagCheck check;
    u32 interaction_area_state = npc->InteractionAreaPtr;

    check.mask = INTERACTION_STATE_MASK_50000;
    if ((interaction_area_state & check.mask) != 0)
        check.result = 1;
    else
        check.result = 0;
    return check;
}

/* Entry point. Takes the NPC object, returns 0 or 1 and the tested mask.
 * The original's tst sets flags, but callers don't read them, so no flags are set. */
Next npc_overworld_CheckStateFlags50000_809F638(void) {
    StateFlagCheck check = npc_check_interaction_state_50000(G(OverworldNPCObject, R5));
    R0 = check.result;
    R2 = check.mask;
    RETURN_TO_CALLER();
}

/* ── ReadNPCScriptHalfword ── */
/* Read a little-endian halfword from a script stream at addr.
 * Returns the 16-bit value zero-extended to 32 bits. */
u32 read_npc_script_halfword_ReadNPCScriptHalfword(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr *addr) {
    u32 low_byte = addr->unk_00;
    u32 high_byte = addr->unk_01;
    return (high_byte << 8) | low_byte;
}

/* ReadNPCScriptHalfword(r0 = script pointer) -> r0 = halfword */
Next ReadNPCScriptHalfword(void) {
    R0 = read_npc_script_halfword_ReadNPCScriptHalfword(G(Rec_read_npc_script_halfword_ReadNPCScriptHalfword_addr, R0));
    RETURN_TO_CALLER();
}

/* ── ReadNPCScriptWord ── */
/* A script word, plus the shifted low three bytes that the original leaves in r1..r3. */
struct NPCScriptWord {
    u32 value;
    u32 byte0;
    u32 byte1;
    u32 byte2;
};

/* Read a 32-bit little-endian word from the NPC script stream.
 * It is read byte by byte because the script pointer may be unaligned. */
static struct NPCScriptWord read_npc_script_word_ReadNPCScriptWord(u32 script) {
    struct NPCScriptWord word;

    word.byte0 = LD8(script);
    word.byte1 = (u32)LD8(script + 1) << 8;
    word.byte2 = (u32)LD8(script + 2) << 16;
    u32 byte3 = (u32)LD8(script + 3) << 24;

    word.value = byte3 | word.byte0 | word.byte1 | word.byte2;
    return word;
}

/* ReadNPCScriptWord(r0 = script pointer) -> r0 = word, r1..r3 = its low three bytes, shifted */
Next ReadNPCScriptWord(void) {
    struct NPCScriptWord word = read_npc_script_word_ReadNPCScriptWord(R0);
    R0 = word.value;
    R1 = word.byte0;
    R2 = word.byte1;
    R3 = word.byte2;
    RETURN_TO_CALLER();
}

/* ── sub_809F66C ── */
/* Overworld NPC object table: 16 slots of 0xD8 bytes each. The owner id is a byte at +0x10. */
#define NPC_SLOT_COUNT   0x10
#define NPC_OBJECT_SIZE  0xD8
#define NPC_ID_OFFSET    0x10

/* Return the address of the first NPC object whose id byte equals id, or 0 if none match. */
static u32 find_overworld_npc(u32 id) {
    u32 slot_addr = A_eOverworldNPCObjects;

    for (u32 slot = 0; slot < NPC_SLOT_COUNT; slot++) {
        if (LD8(slot_addr + NPC_ID_OFFSET) == id)
            return slot_addr;
        slot_addr += NPC_OBJECT_SIZE;
    }
    return 0;
}

/* sub_809F66C(r0 = id) -> r0 = matching NPC object address, or 0 */
Next sub_809F66C(void) {
    R0 = find_overworld_npc(R0);
    RETURN_TO_CALLER();
}

/* ── npc_clearAllBusyFlags_809F68C ── */
enum { NPC_ARRAY_BYTES = 0xD80 };

/* Release every overworld NPC from its current interaction. */
Sub809F68C_Result clear_npc_busy_flags(void) {
    OverworldNPCObject *npc = (OverworldNPCObject *)eOverworldNPCObjects;
    u32 cursor = A_eOverworldNPCObjects;
    u32 end = cursor + NPC_ARRAY_BYTES;

    do {
        npc->BusyFlag &= ~1u;
        ++npc;
        cursor += sizeof(OverworldNPCObject);
    } while (cursor < end);

    return (Sub809F68C_Result){ 1, end, cursor };
}

Next npc_clearAllBusyFlags_809F68C(void) {
    Sub809F68C_Result result = clear_npc_busy_flags();
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_CMP(result.r3, result.r2);
    RETURN_TO_CALLER();
}

/* ── sub_809F904 ── */
/* Byte at +0x19 of the current NPC object */
#define NPC_BYTE_19 0x19

/* Clear the NPC's byte at +0x19. Returns 0, which is also what callers see in the N/Z flags. */
u32 clear_npc_byte_19(OverworldNPCObject *npc) {
    npc->TerminateScript_19 = 0;
    return 0;
}

/* sub_809F904(r5 = NPC object) -> r0 = 0, nz */
Next sub_809F904(void) {
    R0 = clear_npc_byte_19(G(OverworldNPCObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── clearBattleStateIfEvent1708Pending_809F90C ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_1708_set(void) {
    EventFlagByte result = story_flag_test_from_immediate(0x17, 0x08);
    return !((result.value & result.mask) == 0);
}

/* Reset the state variable at byte_2000210 (u8 at +0, u32 at +8)
 * if event flag 0x1708 has NOT yet been triggered. */
void clear_battle_state_if_pending(void) {
    if (call_event_1708_set())
        return;  /* flag already set – nothing to reset */
    byte_2000210.Unk_00 = 0;
    byte_2000210.Unk_08 = 0;
}

/* clearBattleStateIfEvent1708Pending_809F90C() – clobbers r0, r1, nz; outputs c, v, r3 (left by GUEST_CALL) */
Next clearBattleStateIfEvent1708Pending_809F90C(void) {
    clear_battle_state_if_pending();
    RETURN_TO_CALLER();
}

/* ── recordCapsule_809F922 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Record a capsule value in the next free slot of a 16-entry table at byte_2000210.
 * The table holds a count byte followed by 32-bit entries at +0x10. Does nothing if
 * the event flag is already set or the table is full. */
void record_capsule(u32 value) {
    /* TestEventFlagFromImmediate(flag 0x17, index 8): Z set means the flag is not set */
    if (!call_TestEventFlagFromImmediate(0x17, 8).z)
        return;

    u8 count = byte_2000210.Unk_00;
    if (count >= 0x10)
        return;

    byte_2000210.Unk_00 = count + 1;
    ST32(A_byte_2000210 + 0x10 + count * 4, value);
}

/* recordCapsule_809F922(r5 = value, r10 preserved) -> r3 is left as the callee set it */
Next recordCapsule_809F922(void) {
    record_capsule(R5);
    RETURN_TO_CALLER();
}

/* ── npc_checkProximityDiamond_809F942 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct { u32 address; bool z; } call_TestEventFlagFromImmediate_result_sub_809F942;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_sub_809F942 call_TestEventFlagFromImmediate_sub_809F942(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_sub_809F942){ result.address, (result.value & result.mask) == 0 };
}

typedef struct { u32 r3; } call_clearBattleStateIfEvent1708Pending_809F90C_result;
/* register form: generated wrapper: clearBattleStateIfEvent1708Pending_809F90C has no typed C interface yet */
/* leftover unused: clearBattleStateIfEvent1708Pending_809F90C's r3 (it becomes npc_checkProximityDiamond_809F942's r3, which no
   caller reads: its contract's outputs are r4 r6) */
static inline call_clearBattleStateIfEvent1708Pending_809F90C_result call_clearBattleStateIfEvent1708Pending_809F90C(void) {
    GUEST_CALL(clearBattleStateIfEvent1708Pending_809F90C);
    return (call_clearBattleStateIfEvent1708Pending_809F90C_result){ R3 };
}

/* npc_checkProximityDiamond_809F942: scan the NPC proximity list (count at byte_2000210[0], entries at +0x10)
 * for an NPC inside the player's collision diamond (same Z, and dx/dy within the
 * diamond bounds). On a hit, store the NPC pointer at byte_2000210+8. Short-circuits
 * when event flag 0x0817 is set. r3 is the only register output that changes. */

/* Collision diamond half-widths (in 1/65536-pixel units, matching the subpixel coords). */
#define DIAMOND_DX_MAX       0x00240000
#define DIAMOND_DY_MIN      (-0x00380000)
#define DIAMOND_SUM_MAX      0x001C0000
#define DIAMOND_SUM_MIN     (-0x001C0000)

static u32 check_npc_collision(Toolkit *toolkit) {
    /* If event 0x0817 is already set, nothing to do. */
    call_TestEventFlagFromImmediate_result_sub_809F942 evt = call_TestEventFlagFromImmediate_sub_809F942(0x17, 8);
    if (!evt.z)
        return evt.address;

    /* Resolve the player's overworld object: toolkit → gameState → player. */
    OWPlayerObject *player_obj = toolkit->GameStatePtr->OverworldPlayerObjectPtr;

    s32  remaining = byte_2000210.Unk_00;
    u32  list_ptr  = A_byte_2000210 + 0x10;
    u32  hit_npc   = 0;
    bool found     = false;

    while (remaining != 0) {
        remaining -= 1;
        Rec_check_npc_collision_npc *npc = G(Rec_check_npc_collision_npc, LD32(list_ptr));

        /* NPC must be on the same Z-plane as the player. */
        if (npc->unk_2C == player_obj->Z) {
            s32 dx   = npc->unk_24 - player_obj->X;
            s32 dy   = npc->unk_28 - player_obj->Y;
            s32 diff = dx - dy;
            s32 sum  = dx + dy;

            /* Diamond test: |dx-dy| within bounds and |dx+dy| within bounds. */
            if (diff <= DIAMOND_DX_MAX && diff >= DIAMOND_DY_MIN &&
                sum  <= DIAMOND_SUM_MAX && sum >= DIAMOND_SUM_MIN) {
                found   = true;
                hit_npc = (u32)(uintptr_t)npc;
                break;
            }
        }

        list_ptr += 4;
    }

    /* Clear the event-1708 battle-state flag (output r3, clobbers some regs). */
    call_clearBattleStateIfEvent1708Pending_809F90C_result cl =
        call_clearBattleStateIfEvent1708Pending_809F90C();

    if (found)
        byte_2000210.Unk_08 = hit_npc;

    return cl.r3;
}

/* npc_checkProximityDiamond_809F942(r10 = toolkit pointer) -> r3;  r4-r7 preserved */
Next npc_checkProximityDiamond_809F942(void) {
    R3 = check_npc_collision(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── getMysteryDataId ── */
/* Read the current mystery data id: the word at offset 8 of the block at byte_2000210. */
u32 get_mystery_data_id(void) {
    return byte_2000210.Unk_08;
}

/* getMysteryDataId() -> r7 */
Next getMysteryDataId(void) {
    R7 = get_mystery_data_id();
    RETURN_TO_CALLER();
}
