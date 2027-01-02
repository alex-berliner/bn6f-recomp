/*
 * overworld/npc.c
 * NPCs: states, walking, chat, interaction areas and busy flags.
 * NPCs: scripts, interaction areas, talk state and busy flags.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── npc_dispatch_809E570 ── */
/* the handlers of jt_809E580 (typed functions, called directly) */
void init_overworld_npc(OverworldNPCObject *npc);
void update_standard_npc(u32 npc, u32 script_r2);
void npc_inChatbox_update(OverworldNPCObject *npc, OverworldNPCObject *npc_addr);
/* Selectors of jt_809E580 (a byte offset; the ROM words, in order: 0x0809e591, 0x0809e5e3, 0x0809eadb). */
enum {
    RUN_NPC_INIT_809E590 = 0,
    RUN_NPC_STANDARD_809E5E2 = 4,
    RUN_NPC_IN_CHATBOX_809EADA = 8,
};

/* Run the overworld NPC's current state: init, standard or in-chatbox.
 * CurState is a byte offset into the handler table. */
void run_npc_state(OverworldNPCObject *npc) {
    u8 state = npc->CurState;

    switch (state) {
    case RUN_NPC_INIT_809E590:
        init_overworld_npc(npc);
        break;
    case RUN_NPC_STANDARD_809E5E2:
        update_standard_npc((uintptr_t)npc, 0);
        break;
    case RUN_NPC_IN_CHATBOX_809EADA:
        npc_inChatbox_update(npc, npc);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x0809e580) */
        break;
    }
}

/* npc_dispatch_809E570(r5 = overworld NPC object) */
Next npc_dispatch_809E570(void) {
    run_npc_state(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_init_809E590 ── */
void set_npc_script(OverworldNPCObject *npc, u32 script);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
void update_standard_npc(u32 npc, u32 script_r2);

enum {
    /* Arguments of the default sprite a new NPC loads before its script picks one. */
    NPC_INIT_SPRITE_LOAD_MODE = 0x80,
    NPC_INIT_SPRITE_CATEGORY = 0x1C,
    NPC_INIT_SPRITE_INDEX = 0xA0,

    /* No sprite or animation selected yet. */
    NPC_SPRITE_NONE = 0xFF,
    NPC_ANIMATION_NONE = 0xFF,

    NPC_DEFAULT_COLLISION_RADIUS = 4,
    NPC_DEFAULT_Z_REACH = 8,
};

/* NPC state 0: set up a freshly spawned overworld NPC from the script pointer
 * its spawner left in UnkFlags_60, load the default sprite, and run the
 * standard state once. */
void init_overworld_npc(OverworldNPCObject *npc) {
    set_npc_script(npc, npc->UnkFlags_60);

    npc->HiddenOAMPieces = 0;
    npc->HiddenOAMPiecesPrev = 0;
    npc->MovementDirection = 0;
    npc->MovementDirectionPrev = 0;
    npc->InteractionLocked = 0;
    npc->MovementCoordOffset = 0;
    npc->PaletteIndex = 0;
    npc->UnkFlags_60 = 0;
    npc->LayerPriorityOverride = 0;
    npc->InteractionFlags = 0;
    npc->InteractionAreaPtr = 0;
    npc->InteractionAreaHandle = 0;
    npc->CenterOffsetX = 0;
    npc->CenterOffsetY = 0;
    npc->CenterOffsetZ = 0;

    npc->NPCSprite = NPC_SPRITE_NONE;
    npc->LoadedNPCSprite = NPC_SPRITE_NONE;
    npc->AnimationSelect = NPC_ANIMATION_NONE;
    npc->LastAppliedAnimation = NPC_ANIMATION_NONE;

    npc->CurState = NPC_CUR_STATE_STANDARD;
    npc->CollisionRadius = NPC_DEFAULT_COLLISION_RADIUS;
    npc->ZReach = NPC_DEFAULT_Z_REACH;

    load_object_sprite_sprite_load(NPC_INIT_SPRITE_LOAD_MODE, NPC_INIT_SPRITE_CATEGORY, NPC_INIT_SPRITE_INDEX,
                                   (ObjectHeader *)npc);
    AnimLoadResult anim = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)npc);
    /* The standard state receives the palette table pointer the animation load ended on. */
    update_standard_npc((uintptr_t)npc, anim.sum);
}

/* npc_init_809E590(r5 = NPC object); r2, r3, r5, r10, r11 are left as the callees leave them */
Next npc_init_809E590(void) {
    init_overworld_npc(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_standard_809E5E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: npc_beginChatboxState_809F5FC has no typed C interface yet */
static inline void call_npc_beginChatboxState_809F5FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_beginChatboxState_809F5FC);
}

typedef struct {
    u32 r5, r10, r11;
} call_npc_runPrimaryScript_809ebdc_result;
/* register form: generated wrapper: npc_runPrimaryScript_809ebdc has no typed C interface yet */
static inline call_npc_runPrimaryScript_809ebdc_result call_npc_runPrimaryScript_809ebdc(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(npc_runPrimaryScript_809ebdc);
    return (call_npc_runPrimaryScript_809ebdc_result){R5, R10, R11};
}

typedef struct {
    u32 r2;
} call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){R2};
}

typedef struct {
    u32 r4, r5;
} call_sprite_load_result_npc_standard_809E5E2;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_npc_standard_809E5E2 call_sprite_load_npc_standard_809E5E2(u32 r0, u32 r1, u32 r2,
                                                                                                 u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_npc_standard_809E5E2){R4, R5};
}

typedef struct {
    u32 r2, r4, r5;
} call_sprite_loadAnimationData_result_npc_standard_809E5E2;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_npc_standard_809E5E2
call_sprite_loadAnimationData_npc_standard_809E5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_npc_standard_809E5E2){R2, R4, R5};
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

typedef struct {
    u32 r1, r2, r4, r5;
} call_sprite_update_result_npc_standard_809E5E2;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_npc_standard_809E5E2 call_sprite_update_npc_standard_809E5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_npc_standard_809E5E2){R1, R2, R4, R5};
}

typedef struct {
    u32 r3;
} call_sprite_setPalette_result;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result call_sprite_setPalette(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result){R3};
}

typedef struct {
    u32 r3;
    bool c, v;
} call_sprite_setUnk0x2c_result;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result call_sprite_setUnk0x2c(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r5, r10, r11;
} call_npc_createInteractionAreas_809F526_result_npc_standard_809E5E2;
/* register form: generated wrapper: npc_createInteractionAreas_809F526 has no typed C interface yet */
static inline call_npc_createInteractionAreas_809F526_result_npc_standard_809E5E2
call_npc_createInteractionAreas_809F526_npc_standard_809E5E2(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(npc_createInteractionAreas_809F526);
    return (call_npc_createInteractionAreas_809F526_result_npc_standard_809E5E2){R5, R10, R11};
}

typedef struct {
    u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_applyLayerEffectToOWObject_8035694_result;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result call_applyLayerEffectToOWObject_8035694(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result){R0, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3;
} call_sprite_setPriority_8002E14_result;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result call_sprite_setPriority_8002E14(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result){R2, R3};
}

typedef struct {
    u32 r3;
} call_recordCapsule_809F922_result_npc_standard_809E5E2;
/* register form: generated wrapper: recordCapsule_809F922 has no typed C interface yet */
static inline call_recordCapsule_809F922_result_npc_standard_809E5E2 call_recordCapsule_809F922_npc_standard_809E5E2(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(recordCapsule_809F922);
    return (call_recordCapsule_809F922_result_npc_standard_809E5E2){R3};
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

    if (!(flags & OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x80)) {
        call_sprite_noShadow_npc_standard_809E5E2(npc); /* shadow attached to the sprite */
    } else if (flags & OW_NPC_UNK_FLAGS_60_SHADOW_FLAG_0x100) {
        call_sprite_hasShadow_npc_standard_809E5E2(npc);
    } else {
        call_sprite_removeShadow_npc_standard_809E5E2(npc);
    }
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
    if (sprite != LD16(npc + oOverworldNPCObject_LoadedNPCSprite)) {
        /* the script changed the sprite: load it */
        u32 category = LD32(npc + oOverworldNPCObject_NPCSpriteCategory);
        npc = call_sprite_load_npc_standard_809E5E2(0x80, category, sprite, npc).r5;
        npc = call_sprite_loadAnimationData_npc_standard_809E5E2(npc).r5;
        apply_shadow_mode(npc);
        /* force the animation to be set again */
        ST8(npc + oOverworldNPCObject_LastAppliedAnimation, 0xFF);
    }

    u32 animation = LD8(npc + oOverworldNPCObject_AnimationSelect);
    if (animation != LD8(npc + oOverworldNPCObject_LastAppliedAnimation)) {
        call_sprite_setAnimation_npc_standard_809E5E2(animation, npc);
        npc = call_sprite_loadAnimationData_npc_standard_809E5E2(npc).r5;
    }
    return npc;
}

/* Per-frame update of a standard overworld NPC: run its script and action (or
 * the chat reaction if the player started a conversation), update the sprite,
 * rebuild the interaction areas and pick the drawing layer. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_standard_npc(u32 npc, u32 script_r2) {
    /* the guest calls below take these registers from here */
    R2 = script_r2;
    R5 = npc;
    if (LD8(npc + oOverworldNPCObject_ChatTriggered)) {
        call_npc_beginChatboxState_809F5FC(npc);
    } else {
        npc = step_script_and_action(npc, script_r2);
    }

    npc = call_sprite_update_npc_standard_809E5E2(npc).r5;

    u32 palette = LD8(npc + oOverworldNPCObject_PaletteIndex);
    u32 r3 = call_sprite_setPalette(palette, npc).r3;

    u32 hidden_pieces = LD32(npc + oOverworldNPCObject_HiddenOAMPieces);
    if (hidden_pieces != LD32(npc + oOverworldNPCObject_HiddenOAMPiecesPrev)) {
        r3 = call_sprite_setUnk0x2c(hidden_pieces, npc).r3;
    }

    /* remember what the sprite now shows */
    ST8(npc + oOverworldNPCObject_MovementDirectionPrev, LD8(npc + oOverworldNPCObject_MovementDirection));
    ST8(npc + oOverworldNPCObject_LastAppliedAnimation, LD8(npc + oOverworldNPCObject_AnimationSelect));
    ST16(npc + oOverworldNPCObject_LoadedNPCSprite, LD16(npc + oOverworldNPCObject_NPCSprite));
    ST32(npc + oOverworldNPCObject_HiddenOAMPiecesPrev, LD32(npc + oOverworldNPCObject_HiddenOAMPieces));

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

    if (LD32(npc + oOverworldNPCObject_UnkFlags_60) & OW_NPC_UNK_FLAGS_60_0x40) {
        call_recordCapsule_809F922_npc_standard_809E5E2(npc);
    }
}

/* npc_standard_809E5E2(r5 = NPC object, r2 = passed on to the primary script) */
Next npc_standard_809E5E2(void) {
    update_standard_npc(R5, R2);
    RETURN_TO_CALLER();
}

/* ── npc_waitTimer_809e6c8 ── */
u32 enable_npc_script_0x19(OverworldNPCObject *npc);
void run_npc_secondary_script(u32 npc);

/* Action 0: count the wait timer down; when it runs out, let the script continue.
 * The secondary script runs every frame either way. */
static void wait_timer(OverworldNPCObject *npc, u32 npc_address) {
    if (--npc->Timer == 0) {
        enable_npc_script_0x19(npc);
    }
    run_npc_secondary_script(npc_address);
}

/* npc_waitTimer_809e6c8(r5 = NPC object) -> r5, r10, r11 (as the secondary script leaves them) */
Next npc_waitTimer_809e6c8(void) {
    wait_timer(G(OverworldNPCObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── npc_doNonCutsceneMovement_809E6DC ── */
u32 begin_walk_step(OverworldNPCObject *npc, u32 z_radius_reach);
void update_npc_walk(OverworldNPCObject *npc, u32 z_radius_reach);
void do_vertical_movement(OverworldNPCObject *npc);
void do_diagonal_movement(OverworldNPCObject *npc);
void run_npc_secondary_script(u32 npc);

/* Movement steps in ActionStep, as byte offsets into the step table. */
enum { STEP_WALK_INIT = 0, STEP_WALK_UPDATE = 4, STEP_VERTICAL_MOVE = 8, STEP_DIAGONAL_MOVE = 12 };

/* Non-cutscene NPC movement: run the current movement step (walk init, walk update,
 * vertical or diagonal, chosen by ActionStep), then the NPC's secondary script. */
static void npc_do_non_cutscene_movement(OverworldNPCObject *npc, u32 npc_address, u32 z_radius_reach) {
    switch (npc->ActionStep) {
    case STEP_WALK_INIT:
        begin_walk_step(npc, z_radius_reach);
        break;
    case STEP_WALK_UPDATE:
        update_npc_walk(npc, z_radius_reach);
        break;
    case STEP_VERTICAL_MOVE:
        do_vertical_movement(npc);
        break;
    case STEP_DIAGONAL_MOVE:
        do_diagonal_movement(npc);
        break;
    default:
        break; /* past the step table: out of domain */
    }

    run_npc_secondary_script(npc_address);
}

/* npc_doNonCutsceneMovement_809E6DC(r2, r5 = NPC object) -> r5, r10, r11 (left by the callee) */
Next npc_doNonCutsceneMovement_809E6DC(void) {
    npc_do_non_cutscene_movement(G(OverworldNPCObject, R5), R5, R2);
    RETURN_TO_CALLER();
}

/* ── npc_nonCutsceneMovementInit_809E704 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 refresh_npc_interaction_area(OverworldNPCObject *npc, u32 z_radius_reach);

enum {
    WALK_STEP_LENGTH = 0x80000, /* 8 pixels in 16.16 fixed point */
    WALK_SPEED_SHIFT = 12,      /* MovementSpeed is in units of 1/16 pixel per frame */
    WALK_SPEED_UNIT = 1 << WALK_SPEED_SHIFT,
    NPC_ACTION_STEP_WALKING = 4 /* movement state: walking update */
};

/* layout as this function uses it: whole-pixel offset of one walking step, per direction */

/* layout as this function uses it: unit vector of the per-frame movement, per direction */

/* layout as this function uses it: the step's target Y, stored in the NPC object */
typedef struct {
    u8 pad_00[0x74];
    u32 TargetY;
} NPCWalkTargetRecord;

/* Start one walking step (8 pixels) in MovementDirection (0-7; only the odd
 * directions move). Sets the step's target, its length in frames at
 * MovementSpeed and the per-frame deltas, then hands over to the walking
 * update. Returns what rebuilding the interaction area returns. */
u32 begin_walk_step(OverworldNPCObject *npc, u32 z_radius_reach) {
    /* Target position in pixels, added as 16.16 fixed point */
    const NPCStepOffset *offset = &NPCMovementIterationDeltas[npc->MovementDirection];
    npc->NextYBackup = *(u32 *)&npc->X + (offset->x << 16); /* target X */
    ((NPCWalkTargetRecord *)npc)->TargetY = *(u32 *)&npc->Y + (offset->y << 16);

    /* frames = ceil(step length / distance per frame) */
    u32 quotient = bios_divide(WALK_STEP_LENGTH, npc->MovementSpeed).quotient;
    npc->Timer = (quotient + WALK_SPEED_UNIT - 1) >> WALK_SPEED_SHIFT;

    /* Per-frame delta: unit vector scaled by speed */
    const NPCStepUnit *unit = &NPCMovementSubiterationDeltas[npc->MovementDirection];
    u32 speed = npc->MovementSpeed;
    npc->DeltaX = (unit->x * speed) << WALK_SPEED_SHIFT;
    npc->DeltaY = (unit->y * speed) << WALK_SPEED_SHIFT;
    npc->DeltaZ = 0;

    npc->ActionStep = NPC_ACTION_STEP_WALKING;

    /* Position after the first frame */
    u32 delta_x = npc->DeltaX;
    npc->NextX = *(u32 *)&npc->X + delta_x;
    u32 delta_y = npc->DeltaY;
    npc->NextY = *(u32 *)&npc->Y + delta_y;
    u32 delta_z = npc->DeltaZ;
    npc->NextZ = *(u32 *)&npc->Z + delta_z;

    return refresh_npc_interaction_area(npc, z_radius_reach);
}

/* Start the next walking step; the caller takes no Z reach back. */
void start_npc_walk_step(OverworldNPCObject *npc) {
    begin_walk_step(npc, 0);
}

/* npc_nonCutsceneMovementInit_809E704(r5 = NPC object) -> r2 */
Next npc_nonCutsceneMovementInit_809E704(void) {
    R2 = begin_walk_step(G(OverworldNPCObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── npc_nonCutsceneMovementUpdate_809E7D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 enable_npc_script_0x19(OverworldNPCObject *npc);
/* generated wrapper: npc_enableScript0x19_809f516 calls its typed function enable_npc_script_0x19 directly (C values, no guest registers) */
static inline void call_npc_enableScript0x19_809f516_npc_nonCutsceneMovementUpdate_809E7D8(OverworldNPCObject *npc) {
    enable_npc_script_0x19(npc);
}

void start_npc_walk_step(OverworldNPCObject *npc);
/* generated wrapper: npc_nonCutsceneMovementInit_809E704 calls its typed function start_npc_walk_step directly (C values, no guest registers) */
static inline void call_npc_nonCutsceneMovementInit_809E704(OverworldNPCObject *npc) {
    start_npc_walk_step(npc);
}

s32 check_z_coord_modifiers(SourceCoords *object);
u32 refresh_npc_interaction_area(OverworldNPCObject *npc, u32 z_radius_reach);

/* The assembly builds this mask as OW_NPC_UNK_FLAGS_60_0x20 << 4. NPCs with it set keep their Z. */
#define NPC_FLAGS_60_KEEP_Z (OW_NPC_UNK_FLAGS_60_0x20 << 4)

StateFlagCheck npc_check_interaction_state_50000(OverworldNPCObject *npc);
/* generated wrapper: npc_overworld_CheckStateFlags50000_809F638 calls its typed function npc_check_interaction_state_50000 directly (C values, no guest registers) */
static inline u32 call_check_npc_blocked(OverworldNPCObject *npc) {
    return npc_check_interaction_state_50000(npc).result;
}

/* The current step's frames have run out: land exactly on its target, then
 * start the next step or end the walk. */
static void finish_npc_step(OverworldNPCObject *npc) {
    /* positions are copied as whole 32-bit words */
    *(u32 *)&npc->X = npc->NextYBackup;
    *(u32 *)&npc->Y = npc->Unk_74;

    if (--npc->MovementDistance == 0) {
        call_npc_enableScript0x19_809f516_npc_nonCutsceneMovementUpdate_809E7D8(npc); /* walk finished */
    } else {
        call_npc_nonCutsceneMovementInit_809E704(npc); /* next step */
    }
}

/* Advance Next* by one frame's movement and, unless the NPC keeps its own Z,
 * put it at the ground height found there. */
static void advance_npc_target(OverworldNPCObject *npc) {
    npc->NextX += npc->DeltaX;
    npc->NextY += npc->DeltaY;

    if (!(npc->UnkFlags_60 & NPC_FLAGS_60_KEEP_Z)) {
        u32 ground = check_z_coord_modifiers((SourceCoords *)&npc->Coords);
        u32 z = ground << 16;
        *(u32 *)&npc->Z = z;
        npc->NextZ = z;
    }
}

/* Per-frame update of a walking NPC outside cutscenes. A blocked NPC does not
 * move this frame; NPCs with collision disabled are never checked for that. */
void update_npc_walk(OverworldNPCObject *npc, u32 z_radius_reach) {
    if (!(npc->UnkFlags_60 & OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION_0x10)) {
        if (call_check_npc_blocked(npc) != 0) {
            refresh_npc_interaction_area(npc, z_radius_reach);
            return;
        }
    }

    /* Move to the position prepared last frame. */
    *(u32 *)&npc->X = npc->NextX;
    *(u32 *)&npc->Y = npc->NextY;
    *(u32 *)&npc->Z = npc->NextZ;

    if (--npc->Timer == 0) {
        finish_npc_step(npc);
        return;
    }

    advance_npc_target(npc);
    refresh_npc_interaction_area(npc, z_radius_reach);
}

/* npc_nonCutsceneMovementUpdate_809E7D8(r5 = NPC object) */
Next npc_nonCutsceneMovementUpdate_809E7D8(void) {
    update_npc_walk(G(OverworldNPCObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── npc_doHopMovement_809e8cc ── */
/*
 * npc_doHopMovement_809e8cc — run one step of an overworld NPC's hop/leap movement.
 *
 * The NPC's ActionStep byte selects one of six handlers (init/update × hop/leap/diagonal
 * leap). The original uses the raw byte as a byte offset into its jump table, so the
 * stored values are multiples of 4. Afterwards the NPC's secondary script always runs.
 */

void npc_init_hop_movement(OverworldNPCObject *npc);
void hop_advance(OverworldNPCObject *npc);
s32 init_leap_movement(Rec_init_leap_movement_npc *npc);
NpcLeapResult update_npc_leap(OverworldNPCObject *npc);
void init_diagonal_leap_movement(OverworldNPCObject *npc);
LeapUpdateResult update_diagonal_leap(OverworldNPCObject *npc);
void run_npc_secondary_script(u32 npc);

/* ActionStep values of the hop/leap movement. */
enum {
    STEP_HOP_INIT = 0,
    STEP_HOP_UPDATE = 4,
    STEP_LEAP_INIT = 8,
    STEP_LEAP_UPDATE = 12,
    STEP_DIAGONAL_LEAP_INIT = 16,
    STEP_DIAGONAL_LEAP_UPDATE = 20,
};

/* Run the movement handler selected by the NPC's action step, then its secondary
 * script. `leap_npc` and `npc_address` are the same NPC object as `npc`, in the forms
 * the leap init handler and the script runner take. */
static void npc_do_hop_movement(OverworldNPCObject *npc, Rec_init_leap_movement_npc *leap_npc, u32 npc_address) {
    switch (npc->ActionStep) {
    case STEP_HOP_INIT:
        npc_init_hop_movement(npc);
        break;
    case STEP_HOP_UPDATE:
        hop_advance(npc);
        break;
    case STEP_LEAP_INIT:
        init_leap_movement(leap_npc);
        break;
    case STEP_LEAP_UPDATE:
        update_npc_leap(npc);
        break;
    case STEP_DIAGONAL_LEAP_INIT:
        init_diagonal_leap_movement(npc);
        break;
    case STEP_DIAGONAL_LEAP_UPDATE:
        update_diagonal_leap(npc);
        break;
    default:
        /* not a step of this movement: no handler */
        break;
    }

    run_npc_secondary_script(npc_address);
}

/* npc_doHopMovement_809e8cc(r5 = overworld NPC object) -> nothing callers read */
Next npc_doHopMovement_809e8cc(void) {
    u32 return_address = LR;
    npc_do_hop_movement(G(OverworldNPCObject, R5), G(Rec_init_leap_movement_npc, R5), R5);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── npc_initHopMovement_809e8fc ── */
/* Movement flag value that puts an NPC into the hop state. */
#define NPC_MOVEMENT_FLAG_HOP 4

/* Start an NPC's hop: set the hop speed deltas, lock interaction, and set the movement flag to hop. */
void npc_init_hop_movement(OverworldNPCObject *npc) {
    u32 speed = npc->MovementSpeed;
    npc->HopDeltaCompounded = speed << 12;

    /* signed byte at offset 5 is the per-frame hop delta */
    s32 hop_delta = (s8)npc->MovementDistance;
    npc->HopDelta = hop_delta << 12;

    npc->InteractionLocked = 1;
    npc->ActionStep = NPC_MOVEMENT_FLAG_HOP;
}

/* npc_initHopMovement_809e8fc(r5 = NPC object) */
Next npc_initHopMovement_809e8fc(void) {
    npc_init_hop_movement(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_updateHopMovement_809e916 ── */
s32 check_z_coord_modifiers(SourceCoords *object);
u32 enable_npc_script_0x19(OverworldNPCObject *npc);

enum { GROUND_HEIGHT_SHIFT = 16 }; /* whole pixels to 16.16 */

/* One frame of an NPC's hop: add the compounded hop speed to its height. Once that is below the ground there,
 * put the NPC on the ground, unlock it and let its script go on. */
void hop_advance(OverworldNPCObject *npc) {
    s32 ground = check_z_coord_modifiers((SourceCoords *)&npc->X) << GROUND_HEIGHT_SHIFT;
    s32 *height = (s32 *)&npc->Z; /* whole pixels in Z16, the fraction below them in Z */

    npc->HopDeltaCompounded += npc->HopDelta;
    *height += npc->HopDeltaCompounded;

    if (*height - ground < 0) {
        *height = ground;
        npc->InteractionLocked = 0;
        enable_npc_script_0x19(npc);
    }
}

/* npc_updateHopMovement_809e916(r5 = NPC) */
Next npc_updateHopMovement_809e916(void) {
    hop_advance(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_initLeapMovement_809e944 ── */
#define LEAP_MOVEMENT_FLAG 0xC

/* Set up an overworld NPC's leap: convert its movement speed and distance into
 * hop deltas, lock interaction and set the movement flag.
 * Returns the signed movement distance. */
s32 init_leap_movement(Rec_init_leap_movement_npc *npc) {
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
u32 enable_npc_script_0x19(OverworldNPCObject *npc);
s32 check_z_coord_modifiers(SourceCoords *object);

/* One frame of an overworld NPC's leap: move along the leap direction, apply the
 * accelerating hop delta to Z, and land once Z drops below the floor.
 * floorHeight is the ground height looked up under the NPC, in whole units. */
NpcLeapResult update_npc_leap(OverworldNPCObject *npc) {
    NpcLeapResult result = {0};
    u32 floorHeight = check_z_coord_modifiers((SourceCoords *)&npc->Coords);

    result.floorZ = floorHeight << 16;

    /* Table entry: which coordinate to move (unk_00), and whether to subtract (unk_01). */
    const Rec_NPCLeapDirectionTable *entry = &NPCLeapDirectionTable + npc->LeapDirection;
    u32 axisOffset = entry->unk_00;
    u32 isNegative = entry->unk_01;
    u32 step = npc->MovementCoordOffset;
    u16 *coord = (u16 *)((u8 *)npc + axisOffset);

    if (isNegative != 0) {
        *coord -= step;
    } else {
        *coord += step;
    }

    u32 compounded = npc->HopDeltaCompounded + npc->HopDelta;
    npc->HopDeltaCompounded = compounded;

    /* The whole Z word, not only its first halfword. */
    u32 *z = (u32 *)&npc->Z;
    result.previousZ = *z;
    result.newZ = compounded + result.previousZ;

    if ((s32)(result.newZ - result.floorZ) < 0) {
        /* Landed: snap to the floor, unlock interaction and resume the script. */
        *z = result.floorZ;
        npc->InteractionLocked = 0;
        enable_npc_script_0x19(npc);
    } else {
        *z = result.newZ;
    }
    return result;
}

/* npc_updateLeapMovement_809e95e(r5 = npc) */
Next npc_updateLeapMovement_809e95e(void) {
    u32 return_address = LR; /* the callees leave these changed */
    update_npc_leap(G(OverworldNPCObject, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── npc_initDiagonalLeapMovement_809e9c0 ── */
enum {
    DIAGONAL_LEAP_MOVEMENT_FLAG = 0x14, /* value of MovementFlag_0a during a diagonal leap */
};

/* Start an overworld NPC's diagonal leap: set its Z and Y velocities,
 * lock interaction with it and switch its movement flag. */
void init_diagonal_leap_movement(OverworldNPCObject *npc) {
    s32 distance;

    npc->DeltaZ = npc->MovementSpeed << 12;

    /* the distance is signed: it gives the direction of travel along Y */
    distance = (s8)npc->MovementDistance;
    npc->DeltaY = distance << 12;

    npc->InteractionLocked = TRUE;
    npc->ActionStep = DIAGONAL_LEAP_MOVEMENT_FLAG;
}

/* npc_initDiagonalLeapMovement_809e9c0(r5 = overworld NPC object) */
Next npc_initDiagonalLeapMovement_809e9c0(void) {
    init_diagonal_leap_movement(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_updateDiagonalLeapMovement_809e9da ── */
/* npc_updateDiagonalLeapMovement_809e9da: 0809E9DA-0809EA3C THUMB, bn6f npc.s:786
 *
 * Advances an NPC's diagonal leap by one frame: nudges one screen coordinate
 * by the movement step, accumulates the hop delta into Z, and when the hop
 * is finished (compounded delta <= 0) ends the leap and re-enables the NPC's
 * script.
 */

s32 check_z_coord_modifiers(SourceCoords *object);
u32 enable_npc_script_0x19(OverworldNPCObject *npc);

/* Operands of an addition that reproduces the flags left when the hop ends:
 * carry set, overflow clear, and zero/negative following the script-enable result. */
#define RESUME_FLAGS_BASE      0xFFFFFFFFu
#define RESUME_ZERO_ADDEND     1
#define RESUME_NEGATIVE_ADDEND 0x80000001u
#define RESUME_POSITIVE_ADDEND 2u

LeapUpdateResult update_diagonal_leap(OverworldNPCObject *npc) {
    check_z_coord_modifiers((SourceCoords *)&npc->Coords);

    /* The leap table holds {coordinate field, direction} pairs, one per leap direction.
     * Direction 0 adds the step, 1 subtracts it. */
    const Rec_byte_809EA34 *leap = &(&byte_809EA34)[npc->LeapDirection];
    u16 *coord = (u16 *)((u8 *)npc + leap->unk_00);
    u8 decrease = leap->unk_01;
    u8 step = npc->MovementCoordOffset;

    if (decrease != 0) {
        *coord -= step;
    } else {
        *coord += step;
    }

    /* Accumulate the hop delta. */
    u32 hop_delta = npc->HopDelta;
    u32 compounded = npc->HopDeltaCompounded + hop_delta;
    npc->HopDeltaCompounded = compounded;

    u32 value;
    u32 second_value;
    u32 flag_lhs;
    u32 flag_rhs;

    if ((s32)compounded > 0) {
        /* Still hopping: raise Z (a full word) by the compounded delta.
         * The flags come from that addition. */
        u32 *z = (u32 *)&npc->Z;
        u32 old_z = *z;
        u32 new_z = compounded + old_z;
        *z = new_z;

        value = new_z;
        second_value = old_z;
        flag_lhs = compounded;
        flag_rhs = old_z;
    } else {
        /* Hop finished: unlock interaction and re-enable the NPC's script. */
        npc->InteractionLocked = 0;
        u32 enabled = enable_npc_script_0x19(npc);

        value = enabled;
        second_value = hop_delta;
        flag_lhs = RESUME_FLAGS_BASE;
        if (enabled == 0) {
            flag_rhs = RESUME_ZERO_ADDEND;
        } else if ((s32)enabled < 0) {
            flag_rhs = RESUME_NEGATIVE_ADDEND;
        } else {
            flag_rhs = RESUME_POSITIVE_ADDEND;
        }
    }

    /* The third slot (left by the Z-coordinate check) is supplied by the entry point. */
    return (LeapUpdateResult){
        value, second_value, 0, __builtin_offsetof(OverworldNPCObject, MovementCoordOffset), flag_lhs, flag_rhs,
    };
}

/* npc_updateDiagonalLeapMovement_809e9da(r5 = npc) -> r0, r1, r2, r3, flags */
Next npc_updateDiagonalLeapMovement_809e9da(void) {
    u32 return_address = LR;
    R0 = R5 + oOverworldNPCObject_Coords;
    LeapUpdateResult res = update_diagonal_leap(G(OverworldNPCObject, R5));
    R2 = R0 << 16, R0 = res.r0; /* what the Z-coordinate check left, read before it is replaced */
    R1 = res.r1, R3 = res.r3;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── npc_waitAnimFrame_809ea3c ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
u32 enable_npc_script_0x19(OverworldNPCObject *npc);
void run_npc_secondary_script(u32 npc);

enum {
    STEP_AWAITING_FRAME = 4,      /* the wait for the target frame has started */
    FRAME_TARGET_MASK_BITS = 0xC0 /* any of these set: the target is a bit mask */
};

/* Wait for an NPC's sprite to reach a target animation frame.
 * On the first run, only mark the NPC as waiting. After that, read the target word:
 * - if it has mask bits set, any matching bit in the current frame parameter
 *   fires script 0x19;
 * - otherwise it is an exact frame number that must match.
 * In every case it then runs the NPC's secondary script. */
static void npc_wait_anim_frame(OverworldNPCObject *npc) {
    if (npc->ActionStep == 0) {
        npc->ActionStep = STEP_AWAITING_FRAME;
    } else {
        u32 target = npc->Unk_80;
        struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)npc);
        bool reached;

        if (target & FRAME_TARGET_MASK_BITS) {
            reached = (frame.attr_flags & target) != 0; /* frame bit mask */
        } else {
            reached = frame.attr_flags == target; /* exact frame number */
        }

        if (reached) {
            enable_npc_script_0x19(npc);
        }
    }
    run_npc_secondary_script((uintptr_t)npc);
}

/* npc_waitAnimFrame_809ea3c(r5 = NPC object) -> r5 r10 r11 (as the secondary script runner leaves them) */
Next npc_waitAnimFrame_809ea3c(void) {
    npc_wait_anim_frame(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_runNativeCallback_809ea74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: npc_runSecondaryScriptMaybe_809ebf8 has no typed C interface yet */
static inline void call_npc_runSecondaryScriptMaybe_809ebf8_npc_runNativeCallback_809ea74(u32 r2,
                                                                                          OverworldNPCObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(npc_runSecondaryScriptMaybe_809ebf8);
}

/* Run an overworld NPC's native (C/ASM) callback, then its secondary script.
 * r5, r10 and r11 are left as the secondary script runner leaves them. */
/* register form: the callback is reached through a code address, and whatever it
 * leaves in r2 and r5 is handed straight on to the secondary script runner. */
static void run_npc_native_callback(OverworldNPCObject *npc) {
    u32 callback = LD32((u32)(uintptr_t)npc + oOverworldNPCObject_NativeCallbackPtr);

    GUEST_CALL_ADDR(callback); /* r2 and r5 pass through from entry */
    call_npc_runSecondaryScriptMaybe_809ebf8_npc_runNativeCallback_809ea74(R2, G(OverworldNPCObject, R5));
}

/* npc_runNativeCallback_809ea74(r2, r5 = NPC object) -> r5, r10, r11 */
Next npc_runNativeCallback_809ea74(void) {
    run_npc_native_callback(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_waitCutsceneVar_809ea82 ── */
u32 enable_npc_script_0x19(OverworldNPCObject *npc);
void run_npc_secondary_script(u32 npc);

/* Cutscene NPC wait step: once cutscene variable N reaches the value V stored in
 * the NPC object, let its primary script run again (script 0x19). Its secondary
 * script runs either way. */
static void npc_wait_cutscene_var(OverworldNPCObject *npc) {
    /* the cutscene variables are bytes indexed from the start of the cutscene state */
    const u8 *cutsceneVars = (const u8 *)eToolkit.CutsceneStatePtr;

    if (cutsceneVars[npc->CutsceneVarIndexToWaitFor] == npc->CutsceneVarValueToWaitFor) {
        enable_npc_script_0x19(npc);
    }

    run_npc_secondary_script((uintptr_t)npc);
}

/* npc_waitCutsceneVar_809ea82(r5 = overworld NPC object) -> r5, r10, r11 */
Next npc_waitCutsceneVar_809ea82(void) {
    u32 saved_r4 = R4, saved_r7 = R7; /* the original pushes and pops r4, r7 */
    npc_wait_cutscene_var(G(OverworldNPCObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── npc_waitMysteryDataTaken_809eaa0 ── */
EventFlagByte story_flag_test(u32 flag);
u32 enable_npc_script_0x19(OverworldNPCObject *npc);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
UnscalableResult free_overworld_npc_object_FreeOverworldNPCObject(OverworldNPCObject *object);
void npc_terminate_script_19(OverworldNPCObject *npc);
void run_npc_secondary_script(u32 npc);

/* The sprite that the NPC gets once its mystery data is taken. */
enum {
    TAKEN_SPRITE_FLAGS = 0x80,
    TAKEN_SPRITE_CATEGORY = 0x1C,
    TAKEN_SPRITE_INDEX = 0xA0,
};

/* Overworld NPC action: once the mystery data's event flag is set, retire the NPC. Its second
 * script runs in any case. */
static void wait_mystery_data_taken(OverworldNPCObject *npc) {
    EventFlagByte taken = story_flag_test(npc->MysteryDataId);

    if ((taken.value & taken.mask) != 0) {
        enable_npc_script_0x19(npc);
        npc->UnkFlags_60 |= OW_NPC_UNK_FLAGS_60_DISABLE_INTERACTION;
        npc->Flags = OBJECT_FLAG_ACTIVE;
        load_object_sprite_sprite_load(TAKEN_SPRITE_FLAGS, TAKEN_SPRITE_CATEGORY, TAKEN_SPRITE_INDEX,
                                       (ObjectHeader *)npc);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)npc);
        free_overworld_npc_object_FreeOverworldNPCObject(npc);
        npc_terminate_script_19(npc);
    }
    run_npc_secondary_script((uintptr_t)npc);
}

/* npc_waitMysteryDataTaken_809eaa0(r5 = NPC) */
Next npc_waitMysteryDataTaken_809eaa0(void) {
    u32 kept_r4 = R4, kept_r7 = R7;
    wait_mystery_data_taken(G(OverworldNPCObject, R5));
    R4 = kept_r4, R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── npc_inChatbox_809EADA ── */
/* the handlers of off_809EAFC (typed functions, called directly) */
void npc_inChatbox_run_current_action(OverworldNPCObject *npc);

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 npc_create_interaction_areas(OverworldNPCObject *npc, u32 coordsAddress, u32 radiusReach);
u32 record_capsule(u32 value);

/* Selectors of off_809EAFC (a byte offset into the table). */
enum {
    ACTION_RUN_CURRENT = 0,
};

/* Refresh the sprite, then rebuild the interaction areas using the last
 * sub-frame index the sprite update reports. Returns what the area rebuild
 * returns. */
static u32 refresh_sprite_and_areas(OverworldNPCObject *npc) {
    u32 last_sub_frame = sprite_update_frame((ObjectHeader *)npc).last_sub_frame;
    return npc_create_interaction_areas(npc, (uintptr_t)&npc->Coords, last_sub_frame);
}

/* Chatbox NPC per-frame update: runs the handler for the current action,
 * refreshes the sprite and interaction areas, and records a capsule when
 * the object's flag 0x40 is set. npc and npc_addr are the same NPC object.
 * Returns the value the last callee that produces one leaves behind. */
static u32 update_chatbox_npc(OverworldNPCObject *npc, OverworldNPCObject *npc_addr) {
    u32 action_index = npc->CurAction;
    switch (action_index) {
    case ACTION_RUN_CURRENT:
        npc_inChatbox_run_current_action(npc);
        break;
    default: /* out of domain: the table has a single entry */
        break;
    }

    u32 leftover = refresh_sprite_and_areas(npc_addr);

    /* Record a capsule only when flag 0x40 is set in UnkFlags_60. */
    if (npc->UnkFlags_60 & OW_NPC_UNK_FLAGS_60_0x40) {
        leftover = record_capsule((uintptr_t)npc_addr);
    }
    return leftover;
}

void npc_inChatbox_update(OverworldNPCObject *npc, OverworldNPCObject *npc_addr) {
    update_chatbox_npc(npc, npc_addr);
}

/* npc_inChatbox_809EADA(r5 = OverworldNPCObject) */
Next npc_inChatbox_809EADA(void) {
    u32 object = R5;
    R3 = update_chatbox_npc(G(OverworldNPCObject, object), G(OverworldNPCObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── npc_inChatbox_curAction_809EB04 ── */

/* the handlers of off_809EB14 (typed functions, called directly) */
void chatbox_cur_action_init(OverworldNPCObject *npc);
void npc_wait_close(OverworldNPCObject *npc);

/* Selectors of off_809EB14 (a byte offset; the ROM words, in order: 0x0809eb21, 0x0809ebbd). */
enum {
    RUN_NPC_IN_CHATBOX_CUR_ACTION_INIT_809EB20 = 0,
    RUN_NPC_IN_CHATBOX_CUR_ACTION_WAIT_CLOSE_809EBBC = 4,
};

/* Run the current chatbox action of an overworld NPC.
 * The NPC's movement flag (0 or 4) indexes a two-entry table:
 * 0 = init handler, 4 = wait-for-close handler. */
void npc_inChatbox_run_current_action(OverworldNPCObject *npc) {
    u32 flag = npc->ActionStep;
    /* Table of chatbox action handlers, indexed by the movement flag */
    switch (flag) {
    case RUN_NPC_IN_CHATBOX_CUR_ACTION_INIT_809EB20:
        chatbox_cur_action_init(npc);
        break;
    case RUN_NPC_IN_CHATBOX_CUR_ACTION_WAIT_CLOSE_809EBBC:
        npc_wait_close(npc);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x0809eb14) */
        break;
    }
}

/* npc_inChatbox_curAction_809EB04(r3, r5 = NPC object, r10) -> r5, r10, r11 */
Next npc_inChatbox_curAction_809EB04(void) {
    npc_inChatbox_run_current_action(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_inChatbox_curAction_init_809EB20 ── */
AngleResult calc_angle(u32 first, u32 second);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
MysteryDataResult_mysteryData_lookupForNavi_809FC96 look_up_mystery_data_contents(u32 navi_id);
CurPETNaviInfo read_cur_pet_navi(void);
void play_chatbox_script(u32 script_id);
void npc_wait_close(OverworldNPCObject *npc);

enum {
    ANGLE_HALF_QUADRANT = 0x20, /* rounds an angle to the nearest quadrant */
    ANGLE_QUADRANT_MASK = 0xC0,
    ANGLE_QUADRANT_SHIFT = 6,
    FACING_ANIMS_PER_QUADRANT = 2,
    FIRST_FACING_ANIM = 1,
    HP_MEMORY_REWARD_TYPE = 8,
    HP_MEMORY_REWARD_VALUE = 0x70,
    NAVI_CANNOT_USE_ITEM_SCRIPT = 0x78,
    NPC_CHATBOX_STEP_WAIT_CLOSE = 4
};

/* Select the NPC's facing animation, run the matching text script and enter the wait-close step. */
void chatbox_cur_action_init(OverworldNPCObject *npc) {
    u32 flags = npc->UnkFlags_60;
    /* what the HP memory check sees if nothing below replaces it: the flags, which are never the HP memory's value there
     * (bit 0x400 is set), so the type it starts with does not matter */
    u32 reward_value = flags;
    u32 reward_type = 0;

    /* face the player */
    if (!(flags & OW_NPC_UNK_FLAGS_60_FACE_PLAYER_WHEN_INTERACTED)) {
        GameState *state = eToolkit.GameStatePtr;
        OWPlayerObject *player = state->OverworldPlayerObjectPtr;

        /* the NPC's coordinates are read as whole 32-bit words */
        u32 dy = player->Y - *(u32 *)&npc->Y;
        u32 dx = player->X - *(u32 *)&npc->X;

        u32 angle = calc_angle(dy, dx).angle;

        /* one of the four diagonal facing animations */
        u8 facing = (((angle + ANGLE_HALF_QUADRANT) & ANGLE_QUADRANT_MASK) >> ANGLE_QUADRANT_SHIFT) *
                        FACING_ANIMS_PER_QUADRANT +
                    FIRST_FACING_ANIM;
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)npc, facing);

        /* the loader's results also reach the HP memory check */
        AnimLoadResult anim = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)npc);
        reward_value = anim.palette_offset;
        reward_type = anim.subframe;
    }

    /* choose and run the text script */
    flags = npc->UnkFlags_60;

    if (flags & OW_NPC_UNK_FLAGS_60_CHATBOX_FLAG_0x400) {
        /* script owned by the NPC */
        if (flags & OW_NPC_UNK_FLAGS_60_CHATBOX_FLAG_0x800) {
            /* mystery data: look up the contents and the script to show */
            Chatbox *chatbox = eToolkit.ChatboxPtr;
            u32 mystery_id = npc->Chatbox_90;
            chatbox->TextParam1 = mystery_id;

            MysteryDataResult_mysteryData_lookupForNavi_809FC96 mystery;
            mystery = look_up_mystery_data_contents(mystery_id);
            chatbox->TextParam3 = mystery.first_text_param;
            chatbox->TextParam4 = mystery.second_text_param;
            npc->TextScriptIndex = mystery.type_offset;
            reward_value = mystery.first_text_param;
            reward_type = mystery.reward_type;
        }

        /* a navi other than MegaMan has no use for an HP memory */
        if (reward_type == HP_MEMORY_REWARD_TYPE && reward_value == HP_MEMORY_REWARD_VALUE &&
            read_cur_pet_navi().navi != 0) {
            chatbox_runScript_impl(npc->TextScriptPtr, NAVI_CANNOT_USE_ITEM_SCRIPT);
        } else {
            chatbox_runScript_impl(npc->TextScriptPtr, npc->TextScriptIndex);
        }
    } else {
        /* map-loaded text script */
        play_chatbox_script(npc->TextScriptIndex);
    }

    npc->ActionStep = NPC_CHATBOX_STEP_WAIT_CLOSE;
    npc_wait_close(npc);
}

/* npc_inChatbox_curAction_init_809EB20(r5 = NPC ptr, r10 = toolkit ptr) */
Next npc_inChatbox_curAction_init_809EB20(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    chatbox_cur_action_init(G(OverworldNPCObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── npc_inChatbox_curAction_waitClose_809EBBC ── */
#define EVENT_CUR_DIR_LOCKED_HIGH 0x17u
#define EVENT_CUR_DIR_LOCKED_LOW  0x15u

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void reset_npc_standard_state(OverworldNPCObject *npc);

/* Wait-close action for an in-chatbox overworld NPC.
 * Does nothing while the direction-lock event is set or the player is busy or in a cutscene.
 * Otherwise clears the NPC's sub-state byte and puts it back into its standard state. */
void npc_wait_close(OverworldNPCObject *npc) {
    EventFlagByte dir_locked = story_flag_test_from_immediate(EVENT_CUR_DIR_LOCKED_HIGH, EVENT_CUR_DIR_LOCKED_LOW);
    if ((dir_locked.value & dir_locked.mask) != 0) {
        return;
    }

    if (eToolkit.GameStatePtr->OWPlayerBusyOrCutscene != 0) {
        return;
    }

    npc->MovementCoordOffset = 0;
    reset_npc_standard_state(npc);
}

/* npc_inChatbox_curAction_waitClose_809EBBC(r5 = npc) */
Next npc_inChatbox_curAction_waitClose_809EBBC(void) {
    npc_wait_close(G(OverworldNPCObject, R5));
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
    u32 table_offset = (u32)LD8((u32)(uintptr_t)script) << 2; /* jumptable index, left in r0 */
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
    while (npc->ScriptSuspended == 0) {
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
    u32 npc;    /* r5 after the command */
    u32 script; /* r6: the advanced script pointer */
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void run_npc_secondary_script(u32 npc) {
    /* the guest calls below take these registers from here */
    R5 = npc;
    while (LD8(npc + oOverworldNPCObject_SecondaryScriptPaused) == 0) {
        u32 script = LD32(npc + oOverworldNPCObject_UnkNPCScriptPtr_5c);
        if (script == 0) {
            return;
        }

        u32 tableOffset = LD8(script) << 2;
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
/* Decrement the NPC secondary-script timer. When it reaches zero, mark the script for teardown so the
 * script loop will drop it next tick. */

static void npc_decrement_secondary_timer(OverworldNPCObject *npc) {
    u32 timer_before = npc->SecondaryScriptTimer;
    u32 timer_after = timer_before - 1;
    npc->SecondaryScriptTimer = timer_after;

    /* Timer expired: flag the script for teardown; the timer reads back as 0. */
    if (timer_after == 0) {
        npc->SecondaryScriptPaused = 0;
    }
}

Next npc_decrementSecondaryTimer_809ec1c(void) {
    npc_decrement_secondary_timer(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── setNPCScript_809F506 ── */
/* Point an overworld NPC at a new animation script and clear its script state:
 * the terminate and chat-trigger flags and the secondary script pointer. */
void set_npc_script(OverworldNPCObject *npc, u32 script) {
    npc->AnimationScriptPtr = script;
    npc->ScriptSuspended = 0;
    npc->ChatTriggered = 0;
    npc->SecondaryScriptPaused = 0;
    npc->UnkNPCScriptPtr_5c = 0;
}

/* setNPCScript_809F506(r0 = script, r5 = NPC object); returns nothing. */
Next setNPCScript_809F506(void) {
    set_npc_script(G(OverworldNPCObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── npc_enableScript0x19_809f516 ── */
/* Let the overworld NPC's primary script run again by clearing its
 * script-suspended flag. Returns 0, the value stored. */
u32 enable_npc_script_0x19(OverworldNPCObject *npc) {
    npc->ScriptSuspended = 0;
    return 0;
}

Next npc_enableScript0x19_809f516(void) {
    enable_npc_script_0x19(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_createInteractionAreas_809F526 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
s32 check_z_coord_modifiers(SourceCoords *object);

InteractionAreaPacked create_ow_object_interaction_area(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags,
                                                        u32 interactionFlagMask, u32 *interactionFlags);

/* layout as this function uses it: the NPC's collision flags word */
typedef struct {
    u8 pad_00[0x60];
    u32 UnkFlags_60;
} NpcCollisionFlagsRecord;

/* Offset from the NPC's position to the center of its interaction areas, in 16.16 fixed point. */
static u32 npc_center_offset(u8 offset) {
    return (s8)offset << 16;
}

/* Register this frame's interaction areas for an active overworld NPC, then clear its
 * two area fields. Returns the radius/reach word left by the area requests; an inactive
 * NPC returns the value passed in. */
u32 npc_create_interaction_areas(OverworldNPCObject *npc, u32 coordsAddress, u32 radiusReach) {
    u32 npcFlags = (npc)->UnkFlags_60;

    if (npc->ObjectHeader & OBJECT_FLAG_ACTIVE) {
        u32 bodyFlags = OW_OBJECT_INTERACTION_AREA_FLAG_0x20000;
        if (npcFlags & OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION) {
            bodyFlags = 0;
        }

        /* Positions are whole 16.16 words. */
        u32 x = *(const u32 *)&npc->X + npc_center_offset(npc->CenterOffsetX);
        u32 y = *(const u32 *)&npc->Y + npc_center_offset(npc->CenterOffsetY);

        /* While interaction is locked, the height comes from the map's Z modifiers. */
        u32 z;
        if (npc->InteractionLocked != 0) {
            z = check_z_coord_modifiers((SourceCoords *)(uintptr_t)coordsAddress) << 16;
        } else {
            z = *(const u32 *)&npc->Z;
        }
        z += npc_center_offset(npc->CenterOffsetZ);

        /* Collision radius and Z reach, read together. */
        u32 radiusAndZReach = *(const u16 *)&npc->CollisionRadius;

        /* First area: the NPC's body. */
        create_ow_object_interaction_area(x, y, z, radiusAndZReach, bodyFlags,
                                          OW_OBJECT_INTERACTION_AREA_FLAG_0x1 |
                                              OW_OBJECT_INTERACTION_AREA_FLAG_0x10000 |
                                              OW_OBJECT_INTERACTION_AREA_FLAG_0x40000,
                                          &npc->InteractionFlags);

        if (npcFlags & (OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION | OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION_0x10)) {
            radiusReach = radiusAndZReach;
        } else {
            /* Second area: where the NPC can be interacted with. */
            InteractionAreaPacked area = create_ow_object_interaction_area(
                x, y, z, radiusAndZReach, OW_OBJECT_INTERACTION_AREA_FLAG_0x400000,
                OW_OBJECT_INTERACTION_AREA_FLAG_0x200000 | OW_OBJECT_INTERACTION_AREA_FLAG_0x800000,
                &npc->InteractionAreaHandle);
            radiusReach = area.radiusReach;
        }
    }

    npc->InteractionFlags = 0;
    npc->InteractionAreaHandle = 0;
    return radiusReach;
}

/* npc_createInteractionAreas_809F526(r5 = overworld NPC object) -> r3; r5 kept */
Next npc_createInteractionAreas_809F526(void) {
    u32 caller_lr = LR;
    u32 npc = R5;
    R3 = npc_create_interaction_areas(G(OverworldNPCObject, npc), npc + oOverworldNPCObject_Coords, R3);
    R5 = npc;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── npc_rebuildInteractionArea_809F5B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InteractionAreaPacked create_ow_object_interaction_area(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags,
                                                        u32 interactionFlagMask, u32 *interactionFlags);
/* generated wrapper: createOWObjectInteractionArea_80037ac calls its typed function create_ow_object_interaction_area directly (C values, no guest registers) */
static inline u32 call_createOWObjectInteractionArea_80037ac(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags,
                                                             u32 interactionFlagMask, u32 interactionFlags) {
    return create_ow_object_interaction_area(x, y, z, radiusAndReach, flags, interactionFlagMask,
                                             G(u32, interactionFlags))
        .zRadiusReach;
}

enum {
    NPC_INTERACTION_RADIUS_AND_REACH = 0x804, /* packed size of an NPC's interaction area */
};

/* Rebuild this NPC's overworld interaction area around its next position:
 * NextX/Y/Z plus the signed-byte center offsets, shifted into the upper
 * 16 bits like all overworld coordinates. The callee is given the address of
 * the NPC's InteractionAreaPtr slot, which is cleared afterwards.
 * No area is built when the disable-collision flag is set (the slot is still
 * cleared). Returns the callee's Z/radius/reach word, or the value passed in
 * when no area was built. */
u32 refresh_npc_interaction_area(OverworldNPCObject *npc, u32 z_radius_reach) {
    u32 flags = npc->UnkFlags_60;

    if ((flags & OW_NPC_UNK_FLAGS_60_DISABLE_COLLISION) == 0) {
        s32 center_x = (s8)npc->CenterOffsetX;
        s32 center_y = (s8)npc->CenterOffsetY;
        s32 center_z = (s8)npc->CenterOffsetZ;

        u32 x = npc->NextX + (center_x << 16);
        u32 y = npc->NextY + (center_y << 16);
        u32 z = npc->NextZ + (center_z << 16);

        z_radius_reach = call_createOWObjectInteractionArea_80037ac(
            x, y, z, NPC_INTERACTION_RADIUS_AND_REACH, OW_OBJECT_INTERACTION_AREA_FLAG_0x80000,
            OW_OBJECT_INTERACTION_AREA_FLAG_0x10000 | OW_OBJECT_INTERACTION_AREA_FLAG_0x40000,
            (uintptr_t)&npc->InteractionAreaPtr);
    }

    npc->InteractionAreaPtr = 0;
    return z_radius_reach;
}

/* npc_rebuildInteractionArea_809F5B0(r5 = NPC object pointer) -> r2 (call result or pass-through), r5 (unchanged) */
Next npc_rebuildInteractionArea_809F5B0(void) {
    R2 = refresh_npc_interaction_area(G(OverworldNPCObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── npc_beginChatboxState_809F5FC ── */
/* Start the chatbox state for an overworld NPC: save its current action and
 * movement flag so they can be restored afterwards, then clear the action and
 * the halfword that follows the movement flag. */
static void npc_begin_chatbox_state(OverworldNPCObject *npc) {
    npc->CurActionBackup = npc->CurAction;
    npc->MovementFlagBackup = npc->ActionStep;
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
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

/* Reset an overworld NPC to its standard state: restore the backed-up action and
 * movement flag, restart its idle animation unless it is flagged to face the
 * player when interacted with, and clear the chat-triggered flag. */
void reset_npc_standard_state(OverworldNPCObject *npc) {
    npc->CurState = NPC_CUR_STATE_STANDARD;
    npc->CurAction = npc->CurActionBackup;
    npc->ActionStep = npc->MovementFlagBackup;

    /* Skip the animation reset for NPCs that turn to face the player. */
    if ((npc->UnkFlags_60 & (OW_NPC_UNK_FLAGS_60_0x1000 | OW_NPC_UNK_FLAGS_60_FACE_PLAYER_WHEN_INTERACTED)) == 0) {
        ObjectHeader *object = (ObjectHeader *)npc;

        set_sprite_animation_sprite_setAnimation(object, npc->AnimationSelect);
        load_sprite_animation_data_sprite_loadAnimationData(object);
    }

    npc->ChatTriggered = 0;
}

/* npc_resetToStandardState_809F612: r5 = NPC object pointer, preserved. */
Next npc_resetToStandardState_809F612(void) {
    reset_npc_standard_state(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_overworld_CheckStateFlags50000_809F638 ── */
/* Mask of interaction-area state bits (0x50000) tested by this NPC check. */
#define INTERACTION_STATE_MASK_50000 0x50000u

/* Result of the state-flag test: result is 1 if any masked bit is set, else 0.
 * mask is the bit mask that was tested, returned because the original leaves it in the output. */

/* Returns 1 if the NPC's interaction-area state word has any bit from 0x50000 set, else 0. */
StateFlagCheck npc_check_interaction_state_50000(OverworldNPCObject *npc) {
    StateFlagCheck check;
    u32 interaction_area_state = npc->InteractionAreaPtr;

    check.mask = INTERACTION_STATE_MASK_50000;
    if ((interaction_area_state & check.mask) != 0) {
        check.result = 1;
    } else {
        check.result = 0;
    }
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
/* The four bytes of a script word; the script pointer may be unaligned. */
typedef struct {
    u8 byte0, byte1, byte2, byte3;
} ScriptWordBytes;

/* Read a 32-bit little-endian word from the NPC script stream, byte by byte.
 * Script positions travel as plain addresses, and the word is one too in most uses. */
struct NPCScriptWord read_npc_script_word_ReadNPCScriptWord(u32 script) {
    const ScriptWordBytes *bytes = (const ScriptWordBytes *)(uintptr_t)script;
    struct NPCScriptWord word;

    word.byte0 = bytes->byte0;
    word.byte1 = bytes->byte1 << 8;
    word.byte2 = bytes->byte2 << 16;
    u32 byte3 = bytes->byte3;

    word.value = (u16 *)(uintptr_t)(byte3 << 24 | word.byte0 | word.byte1 | word.byte2);
    return word;
}

Next ReadNPCScriptWord(void) {
    struct NPCScriptWord word = read_npc_script_word_ReadNPCScriptWord(R0);
    R0 = (u32)(uintptr_t)word.value;
    R2 = word.byte1;
    RETURN_TO_CALLER();
}

/* ── sub_809F66C ── */
/* One overworld NPC object slot, layout as this function uses it: 0xD8 bytes, id byte at +0x10. */
typedef struct {
    u8 pad_00[0x10];
    u8 Id;
    u8 pad_11[0xC7];
} NpcSlotRecord;

enum { NPC_SLOT_COUNT = 0x10 };

/* Return the address of the first NPC object whose id byte equals id, or 0 if none match. */
static u32 find_overworld_npc(u32 id) {
    NpcSlotRecord *npcs = (NpcSlotRecord *)eOverworldNPCObjects;

    for (u32 slot = 0; slot < NPC_SLOT_COUNT; slot++) {
        if (npcs[slot].Id == id) {
            return A_eOverworldNPCObjects + slot * sizeof(NpcSlotRecord);
        }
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
        npc->InteractionFlags &= ~1u;
        ++npc;
        cursor += sizeof(OverworldNPCObject);
    } while (cursor < end);

    return (Sub809F68C_Result){1, end, cursor};
}

Next npc_clearAllBusyFlags_809F68C(void) {
    Sub809F68C_Result result = clear_npc_busy_flags();
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── sub_809F904 ── */

/* Clear the NPC's byte at +0x19. */
u32 clear_npc_byte_19(OverworldNPCObject *npc) {
    npc->ScriptSuspended = 0;
    return 0;
}

Next sub_809F904(void) {
    clear_npc_byte_19(G(OverworldNPCObject, R5));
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
    if (call_event_1708_set()) {
        return; /* flag already set – nothing to reset */
    }
    byte_2000210.Unk_00 = 0;
    byte_2000210.Unk_08 = 0;
}

/* clearBattleStateIfEvent1708Pending_809F90C() – clobbers r0, r1, nz; outputs c, v, r3 (left by GUEST_CALL) */
Next clearBattleStateIfEvent1708Pending_809F90C(void) {
    clear_battle_state_if_pending();
    RETURN_TO_CALLER();
}

/* ── recordCapsule_809F922 ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

enum {
    CAPSULE_RECORDED_FLAG_HIGH = 0x17, /* event flag 0x1708, as its two bytes */
    CAPSULE_RECORDED_FLAG_LOW = 0x08,
    CAPSULE_SLOTS = 16,
    CAPSULE_ENTRIES_OFFSET = 0x10
};

/* The table at byte_2000210, layout as this function uses it. */
typedef struct {
    u8 Count;
    u8 pad_01[CAPSULE_ENTRIES_OFFSET - 1];
    u32 Entries[CAPSULE_SLOTS];
} CapsuleTable;

/* Record a capsule value in the next free slot of the capsule table.
 * Does nothing if the event flag is already set or the table is full.
 * Returns the address of the flag's byte, as the flag test leaves it. */
u32 record_capsule(u32 value) {
    EventFlagByte flag = story_flag_test_from_immediate(CAPSULE_RECORDED_FLAG_HIGH, CAPSULE_RECORDED_FLAG_LOW);
    if (flag.value & flag.mask) {
        return flag.address;
    }

    CapsuleTable *table = (CapsuleTable *)&byte_2000210;
    u8 count = table->Count;
    if (count >= CAPSULE_SLOTS) {
        return flag.address;
    }

    table->Count = count + 1;
    table->Entries[count] = value;
    return flag.address;
}

/* recordCapsule_809F922(r5 = value, r10 preserved) -> r3 is left as the flag test set it */
Next recordCapsule_809F922(void) {
    R3 = record_capsule(R5);
    RETURN_TO_CALLER();
}

/* ── npc_checkProximityDiamond_809F942 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct {
    u32 address;
    bool z;
} call_TestEventFlagFromImmediate_result_sub_809F942;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_sub_809F942 call_TestEventFlagFromImmediate_sub_809F942(u32 high,
                                                                                                             u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_sub_809F942){result.address, (result.value & result.mask) == 0};
}

void clear_battle_state_if_pending(void);

/* npc_checkProximityDiamond_809F942: scan the NPC proximity list (count in the first byte of
 * byte_2000210, NPC pointers further in) for an NPC inside the player's collision diamond (same Z,
 * and dx/dy within the diamond bounds). On a hit, store the NPC pointer as the interaction target.
 * Does nothing when event flag 0x1708 is set. */

/* Collision diamond bounds on dx-dy and dx+dy (in 1/65536-pixel units, matching the subpixel coords). */
#define DIAMOND_DX_MAX  0x00240000
#define DIAMOND_DY_MIN  (-0x00380000)
#define DIAMOND_SUM_MAX 0x001C0000
#define DIAMOND_SUM_MIN (-0x001C0000)

/* byte_2000210 as this function uses it: the NPC pointers of the proximity list. */
typedef struct {
    u8 pad_00[16];
    Rec_check_npc_collision_npc *Npcs[];
} NpcProximityList;

void check_npc_collision(void) {
    if (!call_TestEventFlagFromImmediate_sub_809F942(EVENT_1708 >> 8, EVENT_1708 & 0xFF).z) {
        return;
    }

    OWPlayerObject *player_obj = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;
    NpcProximityList *list = (NpcProximityList *)&byte_2000210;
    s32 count = byte_2000210.Unk_00;

    for (s32 i = 0; i < count; i++) {
        Rec_check_npc_collision_npc *npc = list->Npcs[i];

        /* NPC must be on the same Z-plane as the player. */
        if (npc->unk_2C == player_obj->Z) {
            s32 dx = npc->unk_24 - player_obj->X;
            s32 dy = npc->unk_28 - player_obj->Y;
            s32 diff = dx - dy;
            s32 sum = dx + dy;

            /* Diamond test: both dx-dy and dx+dy within bounds. */
            if (diff <= DIAMOND_DX_MAX && diff >= DIAMOND_DY_MIN && sum <= DIAMOND_SUM_MAX && sum >= DIAMOND_SUM_MIN) {
                /* The clear comes first: it may zero the target that is stored next. */
                clear_battle_state_if_pending();
                byte_2000210.Unk_08 = (uintptr_t)npc;
                return;
            }
        }
    }

    clear_battle_state_if_pending();
}

Next npc_checkProximityDiamond_809F942(void) {
    check_npc_collision();
    RETURN_TO_CALLER();
}
