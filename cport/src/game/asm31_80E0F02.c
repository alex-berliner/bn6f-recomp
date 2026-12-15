/*
 * asm31_80E0F02.c: readable functions of bn6f asm31.s, 0x080E0F02-0x080EBE00, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── spawnChargeShotChargeObject_80E0F02 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_spawnChargeShotChargeObject_80E0F02;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_spawnChargeShotChargeObject_80E0F02 call_object_spawnType4_spawnChargeShotChargeObject_80E0F02(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_spawnChargeShotChargeObject_80E0F02){ R4, R5, R6, R7 };
}

/* Object-link helper: the new charge object points back to the object that
 * spawned it (related), the caller's slot receives the object pointer, and
 * the object's header gets bit 2 set. */
static void link_charge_object(u32 object, u32 related, u32 slot) {
    ST32(object + oBattleObject_RelatedObject1Ptr, related);
    ST32(slot, object);
    ST32(object + oBattleObject_ExtraVars, slot);
    ST8(object + oObjectHeader_Flags,
        LD8(object + oObjectHeader_Flags) | 0x04);
}

typedef struct {
    u32 r4;
    u32 r5;
    u32 r7;
} ChargeObjectRegs;

/* Spawns object type 8 and, if the spawn succeeded, links it to the caller.
 * caller_r5 is the caller's r5 on entry, which the original restores before
 * linking, so it is also the value linked as related and returned as r5. */
static ChargeObjectRegs spawn_charge_shot_charge(u32 r1, u32 r2, u32 r3,
                                                 u32 r4, u32 caller_r5) {
    call_object_spawnType4_result_spawnChargeShotChargeObject_80E0F02 spawned =
        call_object_spawnType4_spawnChargeShotChargeObject_80E0F02(8, r1, r2, r3, r4);
    u32 object = spawned.r5;

    if (object != 0)
        link_charge_object(object, caller_r5, spawned.r7);

    ChargeObjectRegs out = { spawned.r4, caller_r5, spawned.r7 };
    return out;
}

/* spawnChargeShotChargeObject_80E0F02: r1..r4 in, r5 in (restored), r4/r5/r7 out */
Next spawnChargeShotChargeObject_80E0F02(void) {
    ChargeObjectRegs regs = spawn_charge_shot_charge(R1, R2, R3, R4, R5);
    R4 = regs.r4;
    R5 = regs.r5;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── clearField64_80E0F22 ── */
/* Zero the 32-bit field at offset 0x64 of the caller's structure at `obj`.
 * The part does not identify the struct. oBattleState_SpriteRenderFrameCounter is
 * the best match among the structs with a field at 0x64; correct the name if the
 * caller shows a different owner.
 * Returns 0, the value the original leaves in r1. */
static u32 clear_object_field_64(u32 obj_addr) {
    BattleState *obj = G(BattleState, obj_addr);
    const u32 zero = 0;
    obj->SpriteRenderFrameCounter = zero;
    return zero;
}

/* clearField64_80E0F22(r0 = object) -> r1 = 0; flags are clobbered, not set */
Next clearField64_80E0F22(void) {
    R1 = clear_object_field_64(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80E0F28 ── */
/* Set the layer priority override of the overworld NPC object to 1.
 * The original returns the stored value in the output register. */
static u32 set_npc_layer_priority_override(OverworldNPCObject *npc) {
    const u32 value = 1;
    npc->LayerPriorityOverride = value;
    return value;
}

/* sub_80E0F28(r0 = object) -> r1 = 1 */
Next sub_80E0F28(void) {
    R1 = set_npc_layer_priority_override(G(OverworldNPCObject, R0));
    RETURN_TO_CALLER();
}

/* ── battle_setExtraAnimState_80E0F2E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battle_setExtraAnimState_80E0F2E;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_setExtraAnimState_80E0F2E call_sprite_load_battle_setExtraAnimState_80E0F2E(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_setExtraAnimState_80E0F2E){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_setExtraAnimState_80E0F2E;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_setExtraAnimState_80E0F2E call_sprite_loadAnimationData_battle_setExtraAnimState_80E0F2E(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_setExtraAnimState_80E0F2E){ R2, R4, R5 };
}

typedef struct { u32 r3; } call_sprite_noShadow_result_battle_setExtraAnimState_80E0F2E;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battle_setExtraAnimState_80E0F2E call_sprite_noShadow_battle_setExtraAnimState_80E0F2E(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battle_setExtraAnimState_80E0F2E){ R3 };
}

/* battle_setExtraAnimState_80E0F2E: 080E0F2E-080E0F5E THUMB, bn6f asm31.s:92650
 *
 * Sets the object's extra animation state to 0x15 (when the requested state is 1)
 * or 0x08 (otherwise). If the state changes, reloads the sprite and animation data,
 * clears the cached animation index, and clears the 0x08 flag bit in the header.
 */
static void battle_set_extra_anim_state(u32 requested_state, u32 obj) {
    u32 new_state = (requested_state == 1) ? 0x15 : 0x08;
    u32 old_state = LD32(obj + oBattleObject_ExtraVars + 0xC);
    u8 header_flags;

    ST32(obj + oBattleObject_ExtraVars + 0xC, new_state);
    if (old_state == new_state)
        return;

    /* Each sprite call hands back the object pointer it was given. */
    obj = call_sprite_load_battle_setExtraAnimState_80E0F2E(0x80, 0x14, new_state, obj).r5;
    obj = call_sprite_loadAnimationData_battle_setExtraAnimState_80E0F2E(obj).r5;
    call_sprite_noShadow_battle_setExtraAnimState_80E0F2E(obj);

    ST8(obj + oBattleObject_CurAnimCopy, 0xFF);

    header_flags = LD8(obj + oObjectHeader_Flags);
    ST8(obj + oObjectHeader_Flags, (u8)(header_flags & ~0x08u));
}

/* battle_setExtraAnimState_80E0F2E(r0 = requested state, r5 = object) -> r4 r5 */
Next battle_setExtraAnimState_80E0F2E(void) {
    battle_set_extra_anim_state(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_battle_networkInvert_result;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result){ R0, R1, R2 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E call_PlaySoundEffect_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E){ R4, R5, R6, R7, R10 };
}

/* battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E
 *
 * Plays the buster charge sound for a BattleObject that is charging its shot.
 *
 * r5 points to the BattleObject. Its related object's AI data names which
 * button is held: button 2 skips the alliance check entirely; any other value
 * runs the check through battle_networkInvert and stays silent for the
 * opposing side. Then, depending on the charge phase (ExtraVars+0x14) and the
 * charge tick counter (ExtraVars+0x18), one of two sounds is played:
 *   phase 1, counter 0 -> SOUND_BUSTER_CHARGE
 *   phase 2, counter 1 -> SOUND_UNK_72
 * Otherwise nothing is played. r4/r5/r10 and the flags end as the caller
 * expects (flags are listed as clobbers, so no particular values).
 */
static void play_charge_sounds(u32 object_addr)
{
    BattleObject *object = G(BattleObject, object_addr);
    BattleObject *related = G(BattleObject, object->RelatedObject1Ptr);
    AIData *aiData = G(AIData, related->AIDataPtr);
    u32 pwrAtkButton = aiData->PwrAtkButton;

    /* r2 at the PlaySoundEffect call: the AI data pointer, or whatever
     * battle_networkInvert left there when the alliance check ran. */
    u32 soundArg2 = (uintptr_t)aiData;

    if (pwrAtkButton != 2) {
        call_battle_networkInvert_result invert =
            call_battle_networkInvert(related->Alliance);
        if (invert.r0 != 0)
            return;                     /* wrong alliance: stay silent */
        soundArg2 = invert.r2;
    }

    u32 chargePhase = LD32(object_addr + oBattleObject_ExtraVars + 0x14);
    if (chargePhase == 1) {
        if (LD32(object_addr + oBattleObject_ExtraVars + 0x18) == 0)
            call_PlaySoundEffect_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(SOUND_BUSTER_CHARGE, soundArg2);
    } else if (chargePhase == BATTLE_OBJ_EXTRA_ATTACK_STEP) {
        if (LD32(object_addr + oBattleObject_ExtraVars + 0x18) == 1)
            call_PlaySoundEffect_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(SOUND_UNK_72, soundArg2);
    }
}

/* inputs: r5 = BattleObject*, r10, lr
 * outputs: r4 r5 r10 (all left unchanged; the flags are clobbered freely) */
Next battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(void)
{
    play_charge_sounds(R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x9_80E0FA0 ── */
/* Call a state handler through its code address, with r0/r1 as the original leaves them.
 * The handler takes the object in r5, which is still set from our caller. */
static void call_state_handler_t4_0x9_80E0FA0(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame entry of this battle object: run the handler for its current state
 * (spawn/init sprite, action update, or battleObject_freeMemoryTrampoline_80E107C).
 * CurState is stored as a byte offset into the table (0, 4, 8). */
static void run_object_state_t4_0x9_80E0FA0(u32 obj) {
    u8 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E0FB4 + state);

    call_state_handler_t4_0x9_80E0FA0(state, handler);
}

/* t4_0x9_80E0FA0(r5 = battle object) */
Next t4_0x9_80E0FA0(void) {
    run_object_state_t4_0x9_80E0FA0(R5);
    RETURN_TO_CALLER();
}

/* ── object_spawnInitSpriteState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 unused_0, object; } call_sprite_load_result_object_spawnInitSpriteState;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_object_spawnInitSpriteState call_sprite_load_object_spawnInitSpriteState(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_object_spawnInitSpriteState){ R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_spawnInitSpriteState(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 unused_0, object; } call_sprite_loadAnimationData_result_object_spawnInitSpriteState;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_spawnInitSpriteState call_sprite_loadAnimationData_object_spawnInitSpriteState(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_spawnInitSpriteState){ R4, R5 };
}

typedef struct { u32 unused_0, object; } call_sprite_update_result_object_spawnInitSpriteState;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_spawnInitSpriteState call_sprite_update_object_spawnInitSpriteState(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_spawnInitSpriteState){ R4, R5 };
}

typedef struct { u32 unused_0, unused_1; } call_sprite_setPriority_8002E14_result;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result call_sprite_setPriority_8002E14(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result){ R2, R3 };
}

typedef struct { u32 flip; } call_object_getFlip_result_object_spawnInitSpriteState;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_object_spawnInitSpriteState call_object_getFlip_object_spawnInitSpriteState(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_object_spawnInitSpriteState){ R0 };
}

typedef struct { u32 unused_0, unused_1; bool carry, overflow; } call_sprite_setFlip_result_object_spawnInitSpriteState;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_object_spawnInitSpriteState call_sprite_setFlip_object_spawnInitSpriteState(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_object_spawnInitSpriteState){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 object, unused_1, unused_2, unused_3, unused_4, unused_5; } call_object_actionStateUpdate_result;
/* register form: generated wrapper: object_actionStateUpdate has no typed C interface yet */
static inline call_object_actionStateUpdate_result call_object_actionStateUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_actionStateUpdate);
    return (call_object_actionStateUpdate_result){ R5, R8, R9, R10, R11, R12 };
}

/* Bits 0 and 1 of a battle object's Flags, set on spawn. */
enum { SPAWN_INIT_FLAG_BITS = (1 << 0) | (1 << 1) };

/* sprite_load arguments: spawn position X, spawn position Y, and sprite ID for the object's sprite. */
enum { SPAWN_SPRITE_X = 0x80, SPAWN_SPRITE_Y = 0x10, SPAWN_SPRITE_ID = 5 };

/* First-frame setup of a spawned battle object: load its sprite, start animation 1,
 * set priority and facing, then switch the object to its update state and run it once.
 * Returns the object address to use afterwards (the update state's result).
 * The sprite and action routines take guest addresses, so the address is kept in
 * object_address and converted to a struct pointer for each field access. */
static u32 spawn_init_sprite_state(u32 object_address) {
    ObjectHeader *header = (ObjectHeader *)(uintptr_t)object_address;
    header->Flags |= SPAWN_INIT_FLAG_BITS;

    /* Each sprite routine hands back the object address to use from then on. */
    object_address = call_sprite_load_object_spawnInitSpriteState(SPAWN_SPRITE_X, SPAWN_SPRITE_Y, SPAWN_SPRITE_ID, object_address).object;
    call_sprite_hasShadow(object_address);

    BattleObject *object = (BattleObject *)(uintptr_t)object_address;
    object->CurAnim = 1;
    call_sprite_setAnimation_object_spawnInitSpriteState(1, object_address);
    object_address = call_sprite_loadAnimationData_object_spawnInitSpriteState(object_address).object;
    object_address = call_sprite_update_object_spawnInitSpriteState(object_address).object;

    object = (BattleObject *)(uintptr_t)object_address;
    call_sprite_setPriority_8002E14(object->DirectionAngle, object_address);
    object->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;

    /* Mirror the sprite to match the object's facing. */
    u32 facing_flip = call_object_getFlip_object_spawnInitSpriteState(object_address).flip;
    call_sprite_setFlip_object_spawnInitSpriteState(facing_flip, object_address);

    /* Writes the state, action, phase and phase-initialized bytes together. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return call_object_actionStateUpdate(object_address).object;
}

/* object_spawnInitSpriteState(r5 = battle object) -> r5 */
Next object_spawnInitSpriteState(void) {
    R5 = spawn_init_sprite_state(R5);
    RETURN_TO_CALLER();
}

/* ── object_actionStateUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch0, scratch1, scratch2, scratch3, scratch4, object; bool z, n, c, v; } call_object_updateSprite_result;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result call_object_updateSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the action-state handler for the given action. The action is a byte offset into
 * the handler table (no struct covers it), so the handler address is looked up here
 * and the handler is called through that code address. */
static void call_action_handler_object_actionStateUpdate(u32 action) { /* register form: calls through a guest code address (noted by the tool) */
    u32 handler = LD32(A_off_80E1020 + action);
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of an object: run the handler for its current action
 * (0 = thrown-object physics, 4 = blink tick), then advance its sprite. */
static void update_action_state(BattleObject *object) {
    /* CurAction is stored as a byte offset into the handler table */
    u32 action = object->CurAction;

    call_action_handler_object_actionStateUpdate(action);
    call_object_updateSprite((u32)(uintptr_t)object);
}

/* object_actionStateUpdate(r5 = battle object) */
Next object_actionStateUpdate(void) {
    update_action_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectApplyThrowPhysics ── */
/* Downward acceleration applied to a thrown object's Z velocity each frame (-0x3000). */
#define THROW_GRAVITY 0xFFFFD000u

/* CurAction value the object switches to once it falls below the ground. */
#define THROW_LANDED_ACTION 4

/* Advance a thrown object one frame: move along X, apply gravity to the Z
 * velocity, move along Z, and switch to the landed action once below ground. */
static void apply_throw_physics(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 x = LD32(object_addr + oBattleObject_X) + object->XVelocity;
    ST32(object_addr + oBattleObject_X, x);

    u32 z_velocity = object->ZVelocity + THROW_GRAVITY;
    object->ZVelocity = z_velocity;

    u32 old_z = LD32(object_addr + oBattleObject_Z);
    u32 new_z = old_z + z_velocity;
    ST32(object_addr + oBattleObject_Z, new_z);

    /* The original's `bge` also sees the overflow flag of the Z addition, so
     * this tests the sign of the exact (unwrapped) sum, not just of new_z. */
    bool negative = (new_z >> 31) != 0;
    bool overflowed = ((~(old_z ^ z_velocity) & (old_z ^ new_z)) >> 31) != 0;
    if (negative != overflowed) {
        object->CurAction = THROW_LANDED_ACTION;
        /* restart the new action from its first phase, uninitialized */
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_objectApplyThrowPhysics(r5 = battle object) */
Next battle_objectApplyThrowPhysics(void) {
    apply_throw_physics(R5);
    RETURN_TO_CALLER();
}

/* ── object_blinkTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 result, arg1, arg2, arg3, object_address;
    bool zero, negative, carry, overflow;
} call_sub_80E107C_result;

/* register form: generated wrapper: battleObject_freeMemoryTrampoline_80E107C has no typed C interface yet */
static inline call_sub_80E107C_result call_sub_80E107C(u32 object_address) {
    R5 = object_address;
    GUEST_CALL(battleObject_freeMemoryTrampoline_80E107C);
    return (call_sub_80E107C_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BLINK_FLAG_VISIBLE = 0x02,  /* object header flag: the sprite is drawn */
    BLINK_PHASE_BIT    = 0x02,  /* timer bit that flips visibility every 2 frames */
};

/* One frame of a blinking object: show or hide it according to the timer,
 * then count the timer down and free the object when it reaches zero.
 * Returns the object's address, which the caller keeps in the object register.
 * The header (flags) sits at the start of the battle object. */
static u32 tick_blink(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    /* hidden by default, visible during every other 2-frame phase */
    header->Flags &= ~BLINK_FLAG_VISIBLE;
    if (object->Timer & BLINK_PHASE_BIT)
        header->Flags |= BLINK_FLAG_VISIBLE;

    /* a timer already at 0 wraps around and does not count as expired */
    if (--object->Timer != 0)
        return (u32)(uintptr_t)object;

    /* the free routine leaves the object address in the object register */
    return call_sub_80E107C((u32)(uintptr_t)object).object_address;
}

/* object_blinkTick(object = BattleObject) -> object */
Next object_blinkTick(void) {
    R5 = tick_blink(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_freeMemoryTrampoline_80E107C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_sub_80E107C;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_sub_80E107C call_object_freeMemory_sub_80E107C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_sub_80E107C){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Release the memory held by the object (the one in r5). */
static void free_object_memory(u32 object) {
    call_object_freeMemory_sub_80E107C(object);
}

/* battleObject_freeMemoryTrampoline_80E107C(r5 = object); r0-r3, r5 and the flags are as object_freeMemory leaves them */
Next battleObject_freeMemoryTrampoline_80E107C(void) {
    free_object_memory(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnVelocityParticle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnVelocityParticle;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnVelocityParticle call_object_spawnType4_battle_spawnVelocityParticle(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnVelocityParticle){ R1, R3, R4, R5, R6, R7 };
}

/* Object type 4 index of the particle spawned here */
#define VELOCITY_PARTICLE_INDEX 9

/* Spawn a battle particle at (x, y, z) that flies off with the given velocity.
 * It has no Y velocity. Returns the new object, or 0 if none could be spawned. */
static u32 spawn_velocity_particle(u32 angle, u32 x, u32 y, u32 z, u32 params,
                                   u32 xVelocity, u32 zVelocity) {
    call_object_spawnType4_result_battle_spawnVelocityParticle spawned =
        call_object_spawnType4_battle_spawnVelocityParticle(VELOCITY_PARTICLE_INDEX, x, y, z, params);
    u32 particle = spawned.r5;

    if (particle != 0) {
        G(BattleObject, particle)->DirectionAngle = angle;
        G(BattleObject, particle)->XVelocity = xVelocity;
        G(BattleObject, particle)->YVelocity = 0;
        G(BattleObject, particle)->ZVelocity = zVelocity;
    }
    return particle;
}

/* battle_spawnVelocityParticle(r0 = angle, r1 = x, r2 = y, r3 = z, r4 = spawn params,
 *                              r6 = X velocity, r7 = Z velocity) -> r2 = particle, r5 kept */
Next battle_spawnVelocityParticle(void) {
    u32 callerObject = R5;   /* the spawn call leaves the new object in r5 */
    R2 = spawn_velocity_particle(R0, R1, R2, R3, R4, R6, R7);
    R5 = callerObject;
    RETURN_TO_CALLER();
}

/* ── t4_0xa_80E10A4 ── */
/* t4_0xa_80E10A4 — flash update dispatcher for a battle object.
 *
 * r5 points to a battle object whose Param1 selects one of two flash update
 * routines (0: palette flash, 1: white flash) through a two-entry jump table.
 * This is a pure trampoline: the chosen routine runs with the live registers
 * (r5 = object, r10 = context) and its results in r5 and r8-r12 pass straight
 * through to this function's caller.
 */

/* register form: the callee is reached through a code address taken from the
 * jump table, so it must be invoked with the caller's guest registers intact —
 * r5/r10 have to reach it unchanged and its r5/r8-r12 results have to flow
 * back out untouched, which typed value parameters cannot express. */
static void dispatch_flash_update(void) {
    u32 param1 = LD8(R5 + oBattleObject_Param1);
    u32 target = LD32(A_off_80E10B8 + (param1 << 2));

    /* The original reaches the call with the scaled index in r0 and the table
     * entry in r1; reproduce that state for the dispatched routine. */
    R0 = param1 << 2;
    R1 = target;
    GUEST_CALL_ADDR(target);
}

/* t4_0xa_80E10A4(r5 = battle object, r10 = context) -> r5 r8 r9 r10 r11 r12
 * (all set by the dispatched routine; the trampoline itself only selects it) */
Next t4_0xa_80E10A4(void) {
    dispatch_flash_update();
    RETURN_TO_CALLER();
}

/* ── battle_whiteFlashUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_battle_isPaused_result_battle_whiteFlashUpdate;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battle_whiteFlashUpdate call_battle_isPaused_battle_whiteFlashUpdate(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battle_whiteFlashUpdate){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_battle_isTimeStop_result_battle_whiteFlashUpdate;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_whiteFlashUpdate call_battle_isTimeStop_battle_whiteFlashUpdate(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_whiteFlashUpdate){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3, r5, r6, r7; bool z, n, c, v; } call_palette_fillSoftwareSlot_8002378_result;
/* register form: generated wrapper: palette_fillSoftwareSlot_8002378 has no typed C interface yet */
static inline call_palette_fillSoftwareSlot_8002378_result call_palette_fillSoftwareSlot_8002378(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    return (call_palette_fillSoftwareSlot_8002378_result){ R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: Terminate_ePalette20097a0_Transform has no typed C interface yet */
static inline void call_Terminate_ePalette20097a0_Transform(u32 r0) {
    R0 = r0;
    GUEST_CALL(Terminate_ePalette20097a0_Transform);
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battle_whiteFlashUpdate;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battle_whiteFlashUpdate call_object_freeMemory_battle_whiteFlashUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battle_whiteFlashUpdate){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Param3 bit: the flash keeps running through pause and time stop. */
#define WHITE_FLASH_IGNORES_PAUSE 0x2

/* Software palette slots that the flash overrides. */
#define WHITE_FLASH_SLOT_A 0x14
#define WHITE_FLASH_SLOT_B 0x15

#define WHITE_FLASH_COLOR 0x7FFF

/* True if the flash must be hidden (and its timer frozen) because the battle
 * is paused or time is stopped. */
static bool white_flash_is_suspended(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    if (object->Param3 & WHITE_FLASH_IGNORES_PAUSE)
        return false;
    if (!call_battle_isPaused_battle_whiteFlashUpdate().z)
        return true;
    if (object->Param3 & WHITE_FLASH_IGNORES_PAUSE)
        return false;
    return !call_battle_isTimeStop_battle_whiteFlashUpdate().z;
}

/* Per-frame update of the screen's white flash effect object.
 * Param2 holds the flash duration in frames. */
static void update_white_flash(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    if (white_flash_is_suspended(object_addr)) {
        /* Refill both slots with color 0 while suspended. */
        call_palette_fillSoftwareSlot_8002378(0, 0, 9, WHITE_FLASH_SLOT_A, A_iPalette3001B60);
        call_palette_fillSoftwareSlot_8002378(0, 0, 9, WHITE_FLASH_SLOT_B, A_iPallete3001750);
        return;
    }

    if (object->CurState == 0) {
        /* First frame: start the countdown. */
        object->Timer2 = object->Param2;
        object->Timer = 0;
        object->CurState = CUR_STATE_UPDATE;
    }

    s32 frames_left = (u32)object->Timer2 - 1;
    object->Timer2 = frames_left;

    if (frames_left >= 0) {
        /* Still flashing: paint both slots white. */
        call_palette_fillSoftwareSlot_8002378(0, WHITE_FLASH_COLOR, 0xF, WHITE_FLASH_SLOT_A,
                                              A_iPalette3001B60);
        call_palette_fillSoftwareSlot_8002378(0, WHITE_FLASH_COLOR, 0xF, WHITE_FLASH_SLOT_B,
                                              A_iPallete3001750);
    } else {
        /* Flash over: drop the palette transforms and free the object. */
        call_Terminate_ePalette20097a0_Transform(WHITE_FLASH_SLOT_A);
        call_Terminate_ePalette20097a0_Transform(WHITE_FLASH_SLOT_B);
        call_object_freeMemory_battle_whiteFlashUpdate(object_addr);
    }
}

/* battle_whiteFlashUpdate(r5 = effect object) */
Next battle_whiteFlashUpdate(void) {
    update_white_flash(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnExtraVarsObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_object_spawnType4_result_battle_spawnExtraVarsObject;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnExtraVarsObject call_object_spawnType4_battle_spawnExtraVarsObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnExtraVarsObject){ R1, R2, R3, R4, R5, R6 };
}

/* battle_spawnExtraVarsObject (080E11E0): spawn a type-4 object and, if that
 * succeeds, store extra_vars in its ExtraVars field and set the extra-vars
 * bits in its header flags. */

#define OBJ_FLAGS_EXTRA_VARS 0x14

typedef struct {
    u32 r1;
    u32 r2;
} spawn_extra_regs;

/* Returns r1/r2 as the caller should see them. On failure they are the spawn
 * call's leftovers, so they are passed through unchanged. */
static spawn_extra_regs spawn_extra_vars_object(u32 r1, u32 r2, u32 r3, u32 r4,
                                                u32 extra_vars) {
    call_object_spawnType4_result_battle_spawnExtraVarsObject spawned =
        call_object_spawnType4_battle_spawnExtraVarsObject(0x0A, r1, r2, r3, r4);
    spawn_extra_regs out;
    u32 object = spawned.r5;

    out.r1 = spawned.r1;
    out.r2 = spawned.r2;

    if (object == 0)  /* spawn failed: nothing to set up */
        return out;

    ST32(object + oBattleObject_ExtraVars, extra_vars);

    out.r1 = G(ObjectHeader, object)->Flags | OBJ_FLAGS_EXTRA_VARS;
    out.r2 = OBJ_FLAGS_EXTRA_VARS;
    G(ObjectHeader, object)->Flags = out.r1;
    return out;
}

/* battle_spawnExtraVarsObject: inputs r1 r2 r3 r4 r7 lr */
Next battle_spawnExtraVarsObject(void) {
    u32 entry_r5 = R5;
    u32 entry_r7 = R7;
    spawn_extra_regs out = spawn_extra_vars_object(R1, R2, R3, R4, entry_r7);
    R1 = out.r1;
    R2 = out.r2;
    R5 = entry_r5;  /* original pops r5 and r7 back to their entry values */
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80E1332 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_spawnLinkedObjType2d_result;
/* register form: generated wrapper: battle_spawnLinkedObjType2d has no typed C interface yet */
static inline call_battle_spawnLinkedObjType2d_result call_battle_spawnLinkedObjType2d(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battle_spawnLinkedObjType2d);
    return (call_battle_spawnLinkedObjType2d_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80E1332: 080E1332-080E1339 THUMB.
 * Forwards to battle_spawnLinkedObjType2d and returns. The wrapper leaves its
 * results (r1-r7, c, v) in the guest registers, so nothing is copied here.
 * The code after the pop at 080E133A is a separate entry point and is not part
 * of this function. */
static void spawn_linked_object_type2d(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    call_battle_spawnLinkedObjType2d(arg0, arg1, arg2, arg3, arg4);
}

Next sub_80E1332(void) {
    spawn_linked_object_type2d(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battle_objectCleanup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_SetAIDataUnk0x48Flag_result_battle_objectCleanup;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result_battle_objectCleanup call_SetAIDataUnk0x48Flag_battle_objectCleanup(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result_battle_objectCleanup){ R1, R3 };
}

typedef struct { u32 r1; } call_battle_clearSubordinateObjectField0C_result;
/* register form: generated wrapper: battle_clearSubordinateObjectField0C has no typed C interface yet */
static inline call_battle_clearSubordinateObjectField0C_result call_battle_clearSubordinateObjectField0C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearSubordinateObjectField0C);
    return (call_battle_clearSubordinateObjectField0C_result){ R1 };
}

typedef struct { u32 r0, r1, r2; } call_battle_networkInvert_result_battle_objectCleanup;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_battle_objectCleanup call_battle_networkInvert_battle_objectCleanup(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_battle_objectCleanup){ R0, R1, R2 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_dispatch_801DACC_result_battle_objectCleanup;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_objectCleanup call_dispatch_801DACC_battle_objectCleanup(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_objectCleanup){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_sub_80E0F22_result;
/* register form: generated wrapper: clearField64_80E0F22 has no typed C interface yet */
static inline call_sub_80E0F22_result call_sub_80E0F22(u32 r0) {
    R0 = r0;
    GUEST_CALL(clearField64_80E0F22);
    return (call_sub_80E0F22_result){ R1 };
}

typedef struct { u32 r1; } call_battle_aIScriptClearCurrent_result;
/* register form: generated wrapper: battle_aIScriptClearCurrent has no typed C interface yet */
static inline call_battle_aIScriptClearCurrent_result call_battle_aIScriptClearCurrent(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_aIScriptClearCurrent);
    return (call_battle_aIScriptClearCurrent_result){ R1 };
}

/* Each bit set in skipMask leaves out one step of the cleanup. */
enum {
    CLEANUP_SKIP_SUBORDINATE_OBJECT = 1 << 0,
    CLEANUP_SKIP_LAST_HIT_OBJECT    = 1 << 1,
    CLEANUP_SKIP_COLLISION_OBJ_4C   = 1 << 2,
    CLEANUP_SKIP_DISPATCH_801DACC   = 1 << 3,
    CLEANUP_SKIP_SUBORDINATE_AI     = 1 << 4,
    CLEANUP_SKIP_AI_SCRIPT          = 1 << 5
};

#define OBJECT_FLAG_BIT_1      2
#define AI_UNK48_CLEANUP_FLAG  0x100000
#define COLLISION_OBJECT_4C    0x4C

typedef struct {
    u32 r1, r2, r3;          /* leftover register values callers can see */
    u32 r5;                  /* the caller's r5, handed back unchanged */
    u32 flagAddA, flagAddB;  /* addends that reproduce the final C and V flags */
} CleanupResult;

/* Clear bit 1 of an object's header flags; returns the new flags byte. */
static u32 clear_object_flag_bit1(u32 object_addr) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    u32 flags = object->Flags & ~OBJECT_FLAG_BIT_1;
    object->Flags = flags;
    return flags;
}

/* Pick a pair of addends whose ADDS yields the wanted carry and overflow. */
static void encode_carry_overflow(CleanupResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->flagAddA = 0x80000000u;
        result->flagAddB = 0x80000000u;
    } else if (carry) {
        result->flagAddA = 0xFFFFFFFFu;
        result->flagAddB = 1;
    } else if (overflow) {
        result->flagAddA = 0x7FFFFFFFu;
        result->flagAddB = 1;
    } else {
        result->flagAddA = 0;
        result->flagAddB = 0;
    }
}

/* Detach a battle object from the things that still refer to it. */
static CleanupResult cleanup_battle_object(u32 object_addr, u32 skipMask, u32 callerR5) {
    BattleObject *object = G(BattleObject, object_addr);
    CleanupResult result;
    bool overflow = false;
    CollisionData *collision = G(CollisionData, object->CollisionDataPtr);

    /* SetAIDataUnk0x48Flag takes the object in r5, so r5 must be restored on return */
    result.r5 = callerR5;

    result.r2 = clear_object_flag_bit1(object_addr);

    call_SetAIDataUnk0x48Flag_result_battle_objectCleanup aiFlag =
        call_SetAIDataUnk0x48Flag_battle_objectCleanup(AI_UNK48_CLEANUP_FLAG, object_addr);
    result.r1 = aiFlag.r1;
    result.r3 = aiFlag.r3;

    if (!(skipMask & CLEANUP_SKIP_SUBORDINATE_OBJECT)) {
        result.r2 = object->AIDataPtr;
        result.r1 = LD32(result.r2 + oAIData_SubordinateObjectPtr);
        if (result.r1 != 0)
            result.r1 = call_battle_clearSubordinateObjectField0C(result.r1).r1;
    }

    if (!(skipMask & CLEANUP_SKIP_LAST_HIT_OBJECT)) {
        result.r1 = collision->LastHitObjectPtr;
        if (result.r1 != 0) {
            result.r2 = clear_object_flag_bit1(result.r1);
            result.r3 = OBJECT_FLAG_BIT_1;
        }
    }

    if (!(skipMask & CLEANUP_SKIP_COLLISION_OBJ_4C)) {
        result.r2 = COLLISION_OBJECT_4C;
        result.r1 = LD32((u32)(uintptr_t)collision + COLLISION_OBJECT_4C);
        if (result.r1 != 0) {
            result.r2 = clear_object_flag_bit1(result.r1);
            result.r3 = OBJECT_FLAG_BIT_1;
        }
    }

    if (!(skipMask & CLEANUP_SKIP_DISPATCH_801DACC)) {
        call_battle_networkInvert_result_battle_objectCleanup side =
            call_battle_networkInvert_battle_objectCleanup(object->Alliance);
        result.r1 = side.r1;
        result.r2 = side.r2;
        if (side.r0 != 1) {
            call_dispatch_801DACC_result_battle_objectCleanup dispatched = call_dispatch_801DACC_battle_objectCleanup(2);
            result.r1 = dispatched.r1;
            result.r2 = dispatched.r2;
            result.r3 = dispatched.r3;
            overflow = dispatched.v;
        }
    }

    if (!(skipMask & CLEANUP_SKIP_SUBORDINATE_AI)) {
        u32 aiData = object->AIDataPtr;
        u32 subordinate = G(AIData, aiData)->SubordinateAIObjectPtr;
        if (subordinate != 0)
            result.r1 = call_sub_80E0F22(subordinate).r1;
    }

    if (!(skipMask & CLEANUP_SKIP_AI_SCRIPT)) {
        u32 aiData = object->AIDataPtr;
        u32 script = G(AIData, aiData)->AIScriptOffset;
        if (script != 0)
            result.r1 = call_battle_aIScriptClearCurrent(script).r1;
    }

    /* carry ends up as the last skip bit tested */
    encode_carry_overflow(&result, (skipMask & CLEANUP_SKIP_AI_SCRIPT) != 0, overflow);
    return result;
}

/* battle_objectCleanup(r0 = battle object, r1 = skip mask) -> r1, r2, r3, c, v */
Next battle_objectCleanup(void) {
    CleanupResult result = cleanup_battle_object(R0, R1, R5);
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R5 = result.r5;
    SET_FLAGS_ADD(result.flagAddA, result.flagAddB);
    RETURN_TO_CALLER();
}

/* ── battle_killObjectWithDependents ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_killObjectWithDependents(u32 object) {
    return object_read_flags(object);
}

typedef struct { u32 r0, r2, r4, r6; } call_battle_findPlayerByAlliance_800EB6C_result;
/* register form: generated wrapper: battle_findPlayerByAlliance_800EB6C has no typed C interface yet */
static inline call_battle_findPlayerByAlliance_800EB6C_result call_battle_findPlayerByAlliance_800EB6C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayerByAlliance_800EB6C);
    return (call_battle_findPlayerByAlliance_800EB6C_result){ R0, R2, R4, R6 };
}

typedef struct { u32 r3; } call_ClearAIDataUnk0x48Flag_result_battle_killObjectWithDependents;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_battle_killObjectWithDependents call_ClearAIDataUnk0x48Flag_battle_killObjectWithDependents(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_battle_killObjectWithDependents){ R3 };
}

void set_object_flag_0c(u32 object);
/* generated wrapper: sub_80E0DD0 calls its typed function set_object_flag_0c directly (C values, no guest registers) */
static inline void call_sub_80E0DD0(u32 object) {
    set_object_flag_0c(object);
}

typedef struct { u32 r0, r1, r2; } call_battle_networkInvert_result_battle_killObjectWithDependents;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_battle_killObjectWithDependents call_battle_networkInvert_battle_killObjectWithDependents(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_battle_killObjectWithDependents){ R0, R1, R2 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result call_dispatch_801DA48(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_sub_80E0F28_result;
/* register form: generated wrapper: sub_80E0F28 has no typed C interface yet */
static inline call_sub_80E0F28_result call_sub_80E0F28(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_80E0F28);
    return (call_sub_80E0F28_result){ R1 };
}

typedef struct { u32 r1; bool z, n; } call_object_markDeleted_result;
/* register form: generated wrapper: object_markDeleted has no typed C interface yet */
static inline call_object_markDeleted_result call_object_markDeleted(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_markDeleted);
    return (call_object_markDeleted_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* battle_killObjectWithDependents: 080E13DC-080E146C THUMB
 * Kills an object and its dependents: marks the owner and linked collision
 * objects as hit, clears the AI flag, and tears down subordinate objects.
 * Returns with flags from the last compare/test the original performs. */

#define AI_FLAG_CLEAR_MASK        0x100000u  /* literal pool word at 0x080E1518 */
#define OBJECT_FLAG_SKIP_BIT      0x4u       /* object_getFlag bit: skip the owner-hit check */
#define OBJECT_FLAG_HIT           0x2u       /* bit set on objects that were hit */
#define COLLISION_OFFSET_4C       0x4Cu      /* unnamed CollisionData field read as ldr r1,[r4,r2] */

typedef struct {
    u32 script_offset;   /* final r0: the AI script offset */
    u32 r3;              /* final r3 */
    u32 cmp_lhs;         /* SET_FLAGS_CMP(cmp_lhs, cmp_rhs) gives the final C and V */
    u32 cmp_rhs;
    u32 flag_source;     /* SET_FLAGS_NZ(flag_source) gives the final N and Z */
} KillResult;

/* Operands such that SET_FLAGS_CMP(*lhs, *rhs) produces the given carry and overflow. */
static void operands_for_carry_overflow(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry) {
        if (overflow) { *lhs = 0x80000000u; *rhs = 1u; }          /* signed overflow, no borrow */
        else          { *lhs = 1u;          *rhs = 0u; }
    } else {
        if (overflow) { *lhs = 0x7FFFFFFFu; *rhs = 0xFFFFFFFFu; } /* signed overflow, borrow */
        else          { *lhs = 0u;          *rhs = 1u; }
    }
}

/* Sets the "hit" bit on the object flags byte at addr. */
static void set_hit_flag(u32 addr) {
    ST8(addr, LD8(addr) | OBJECT_FLAG_HIT);
}

static KillResult kill_object_with_dependents(u32 obj) {
    KillResult out;
    u32 collision;
    u32 r3;
    u32 ai;
    u32 subordinate;
    u32 last_hit;
    u32 other;
    u32 sub_ai;
    u32 script_offset;
    call_battle_findPlayerByAlliance_800EB6C_result player;
    call_ClearAIDataUnk0x48Flag_result_battle_killObjectWithDependents cleared;
    call_battle_networkInvert_result_battle_killObjectWithDependents inverted;
    call_dispatch_801DA48_result dispatched;
    call_object_markDeleted_result deleted;

    collision = LD32(obj + oBattleObject_CollisionDataPtr);

    /* Unless flag bit 2 is set, mark the owner as hit when a player exists for
     * its alliance. The lookup also leaves its r4, which is the collision
     * pointer used by the collision steps below. */
    if ((call_object_getFlag_battle_killObjectWithDependents(obj) & OBJECT_FLAG_SKIP_BIT) == 0) {
        player = call_battle_findPlayerByAlliance_800EB6C(LD8(obj + oBattleObject_Alliance));
        collision = player.r4;
        if (player.r0 != 0)
            set_hit_flag(obj + oObjectHeader_Flags);
    }

    /* Clear the AI flag and tear down the subordinate object, if any. */
    cleared = call_ClearAIDataUnk0x48Flag_battle_killObjectWithDependents(AI_FLAG_CLEAR_MASK, obj);
    r3 = cleared.r3;

    ai = LD32(obj + oBattleObject_AIDataPtr);
    subordinate = LD32(ai + oAIData_SubordinateObjectPtr);
    if (subordinate != 0)
        call_sub_80E0DD0(subordinate);

    /* Mark the linked collision objects as hit. Each mark sets r3 to 2. */
    last_hit = LD32(collision + oCollisionData_LastHitObjectPtr);
    if (last_hit != 0) {
        set_hit_flag(last_hit);
        r3 = 2;
    }
    other = LD32(collision + COLLISION_OFFSET_4C);
    if (other != 0) {
        set_hit_flag(other);
        r3 = 2;
    }

    /* The final C and V come from comparing the network value with 1, unless
     * the dispatch call runs and sets them itself. */
    inverted = call_battle_networkInvert_battle_killObjectWithDependents(LD8(obj + oBattleObject_Alliance));
    out.cmp_lhs = inverted.r0;
    out.cmp_rhs = 1u;
    if (inverted.r0 != 1) {
        dispatched = call_dispatch_801DA48(2);
        r3 = dispatched.r3;
        operands_for_carry_overflow(dispatched.c, dispatched.v, &out.cmp_lhs, &out.cmp_rhs);
    }

    /* Tear down the subordinate AI object, if any. */
    sub_ai = LD32(LD32(obj + oBattleObject_AIDataPtr) + oAIData_SubordinateAIObjectPtr);
    if (sub_ai != 0)
        call_sub_80E0F28(sub_ai);

    /* Delete the object when it has an AI script. A zero offset leaves Z set and N clear. */
    script_offset = LD32(LD32(obj + oBattleObject_AIDataPtr) + oAIData_AIScriptOffset);
    out.script_offset = script_offset;
    out.r3 = r3;
    out.flag_source = 0u;
    if (script_offset != 0) {
        deleted = call_object_markDeleted(script_offset);
        out.flag_source = deleted.n ? 0x80000000u : (deleted.z ? 0u : 1u);
    }
    return out;
}

/* battle_killObjectWithDependents: r0 = object -> r0 = AI script offset, r3, flags */
Next battle_killObjectWithDependents(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r7 = R7;   /* the original pops these before returning */
    KillResult k = kill_object_with_dependents(R0);
    R0 = k.script_offset;
    R3 = k.r3;
    R4 = entry_r4, R5 = entry_r5, R7 = entry_r7;
    SET_FLAGS_CMP(k.cmp_lhs, k.cmp_rhs);
    SET_FLAGS_NZ(k.flag_source);
    RETURN_TO_CALLER();
}

/* ── t4_0xf_80E1520 ── */
/*
 * t4_0xf_80E1520 -- snake-arm battle object state dispatcher.
 *
 * Reads the battle object's current state (r5 points to the object) and jumps
 * to the matching handler through the table at off_80E1534:
 *   0: snakearm_initObject               (set-up on the first tick)
 *   1: battleObject_snakeArmTick_80E1566 (per-frame behaviour)
 *   2: object_freeMemoryWrapper_8016C9C                       (shared cleanup stub)
 * The handler is entered with the register file exactly as the original's
 * `mov lr, pc; bx r1` leaves it: r0 = state byte, r1 = its own table entry,
 * everything else untouched.
 */

/* The registers this dispatcher's callers expect back from it. */
typedef struct {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
} StateHandlerRegs_t4_0xf_80E1520;

/* Register form: the handler is reached through `mov lr, pc; bx r1`, so it
 * must see the live register file rather than C parameters. Only r0 and r1
 * differ from the values this function was entered with (the original
 * overwrites both with the state byte and the table entry before the jump);
 * every other register still holds its incoming value, so it is passed
 * through by simply not touching it. */
static StateHandlerRegs_t4_0xf_80E1520 call_state_handler_t4_0xf_80E1520(u32 handler, u32 state) {
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);

    StateHandlerRegs_t4_0xf_80E1520 out;
    out.r5 = R5;
    out.r8 = R8;
    out.r9 = R9;
    out.r10 = R10;
    out.r11 = R11;
    out.r12 = R12;
    return out;
}

/* Look up the handler for the object's current state and run it. */
static StateHandlerRegs_t4_0xf_80E1520 run_snake_arm_state(u32 r5_addr) {
    BattleObject *r5 = G(BattleObject, r5_addr);
    u32 state = r5->CurState;
    u32 handler = LD32(A_off_80E1534 + state);
    return call_state_handler_t4_0xf_80E1520(handler, state);
}

/* t4_0xf_80E1520(r5 = battle object) -> r5 r8 r9 r10 r11 r12 from the handler */
Next t4_0xf_80E1520(void) {
    StateHandlerRegs_t4_0xf_80E1520 out = run_snake_arm_state(R5);
    R5 = out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── snakearm_initObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_snakearm_initObject;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_snakearm_initObject call_sprite_loadAnimationData_snakearm_initObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_snakearm_initObject){ R2, R4, R5 };
}

typedef struct { u32 r3; } call_sprite_noShadow_result_snakearm_initObject;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_snakearm_initObject call_sprite_noShadow_snakearm_initObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_snakearm_initObject){ R3 };
}

typedef struct { u32 r5; } call_battleObject_snakeArmTick_80E1566_result;
/* register form: generated wrapper: battleObject_snakeArmTick_80E1566 has no typed C interface yet */
static inline call_battleObject_snakeArmTick_80E1566_result call_battleObject_snakeArmTick_80E1566(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_snakeArmTick_80E1566);
    return (call_battleObject_snakeArmTick_80E1566_result){ R5 };
}

/* Initialise a SnakeArm battle object (runs once when the object spawns):
 * load its sprite resources, mark the header as sprite-initialised, switch
 * the object to the generic UPDATE state handler, and run one tick of its
 * state machine.  Returns the (possibly updated) object pointer. */
static u32 snakearm_init_object(u32 obj, u32 tickR6, u32 tickR7)
{
    /* sprite_load(gfx 0x80, 0xC, 9, obj) fills in the object's sprite and
     * returns the object pointer (r5) alongside the loaded sprite (r4). */
    obj = call_sprite_load(0x80, 0xC, 9, obj).r5;
    obj = call_sprite_loadAnimationData_snakearm_initObject(obj).r5;
    call_sprite_noShadow_snakearm_initObject(obj);          /* snake arms cast no shadow */

    /* Set the "sprite initialised" bit in the object header flags. */
    G(ObjectHeader, obj)->Flags = G(ObjectHeader, obj)->Flags | OBJECT_FLAG_VISIBLE;

    /* Hand the object over to the UPDATE state handler. */
    G(BattleObject, obj)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* Run one tick of the snake arm state machine; its r5 result is ours. */
    return call_battleObject_snakeArmTick_80E1566(obj, tickR6, tickR7).r5;
}

/* snakearm_initObject(r5 = object, r6/r7 = tick state, r10 = context) -> r5 */
Next snakearm_initObject(void)
{
    R5 = snakearm_init_object(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_snakeArmTick_80E1566 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_snakeArmTick_80E1566;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_snakeArmTick_80E1566 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_snakeArmTick_80E1566(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_snakeArmTick_80E1566){ R0, R6 };
}

typedef struct { u32 r0, r2; } call_battle_networkInvert_result_battleObject_snakeArmTick_80E1566;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_battleObject_snakeArmTick_80E1566 call_battle_networkInvert_battleObject_snakeArmTick_80E1566(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_battleObject_snakeArmTick_80E1566){ R0, R2 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battleObject_snakeArmTick_80E1566;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_snakeArmTick_80E1566 call_battle_isTimeStop_battleObject_snakeArmTick_80E1566(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_snakeArmTick_80E1566){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_battleObject_snakeArmTick_80E1566;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battleObject_snakeArmTick_80E1566 call_battle_isBattleOver_battleObject_snakeArmTick_80E1566(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battleObject_snakeArmTick_80E1566){ R0, R3 };
}

typedef struct { u32 r0, r5; } call_battle_ai_findEnemyTargets_80E1670_result;
/* register form: generated wrapper: battle_ai_findEnemyTargets_80E1670 has no typed C interface yet */
static inline call_battle_ai_findEnemyTargets_80E1670_result call_battle_ai_findEnemyTargets_80E1670(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_ai_findEnemyTargets_80E1670);
    return (call_battle_ai_findEnemyTargets_80E1670_result){ R0, R5 };
}

typedef struct { u32 r0, r1, r4, r5; } call_getBattleArmPositionMaybe_8018810_result_battleObject_snakeArmTick_80E1566;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result_battleObject_snakeArmTick_80E1566 call_getBattleArmPositionMaybe_8018810_battleObject_snakeArmTick_80E1566(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result_battleObject_snakeArmTick_80E1566){ R0, R1, R4, R5 };
}

typedef struct { u32 r2, r3, r5, r6; } call_object_setPanelsFromCoordinates_result_battleObject_snakeArmTick_80E1566;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_snakeArmTick_80E1566 call_object_setPanelsFromCoordinates_battleObject_snakeArmTick_80E1566(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_snakeArmTick_80E1566){ R2, R3, R5, R6 };
}

typedef struct { bool z, n, c, v; } call_object_isCurrentPanelValid_result;
/* register form: generated wrapper: object_isCurrentPanelValid has no typed C interface yet */
static inline call_object_isCurrentPanelValid_result call_object_isCurrentPanelValid(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_isCurrentPanelValid);
    return (call_object_isCurrentPanelValid_result){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battleObject_snakeArmTick_80E1566;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battleObject_snakeArmTick_80E1566 call_object_freeMemory_battleObject_snakeArmTick_80E1566(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battleObject_snakeArmTick_80E1566){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_updateSpriteTimestop_result_battleObject_snakeArmTick_80E1566;
/* register form: generated wrapper: object_updateSpriteTimestop has no typed C interface yet */
static inline call_object_updateSpriteTimestop_result_battleObject_snakeArmTick_80E1566 call_object_updateSpriteTimestop_battleObject_snakeArmTick_80E1566(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteTimestop);
    return (call_object_updateSpriteTimestop_result_battleObject_snakeArmTick_80E1566){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OBJECT_FLAG_BIT_02      0x02       /* object header flag recomputed on every tick */
#define ARM_Y_Z_LIFT            (8 << 16)  /* 8 pixels, 16.16 fixed point */

/* Move the snake arm to the arm position of the enemy it targets. */
static void snake_arm_follow_target(u32 arm_addr, u32 r6, u32 r7) {
    BattleObject *arm = G(BattleObject, arm_addr);
    u32 target = call_battle_ai_findEnemyTargets_80E1670(arm_addr, r6, r7).r0;
    u32 nameId = G(BattleObject, target)->NameID;
    u32 offsetX, offsetZ;

    /* Names 0x173..0x178 playing animation 0x4F get no arm offset */
    if (nameId >= BATTLE_OBJECT_NAME_ID_SNAKE_ARM_RANGE_FIRST && nameId <= BATTLE_OBJECT_NAME_ID_SNAKE_ARM_RANGE_LAST &&
        G(BattleObject, target)->CurAnim == 0x4F) {
        offsetX = 0;
        offsetZ = 0;
    } else {
        u32 alliance = G(BattleObject, target)->Alliance;
        u32 flip = G(BattleObject, target)->DirectionFlip;
        call_getBattleArmPositionMaybe_8018810_result_battleObject_snakeArmTick_80E1566 armPos =
            call_getBattleArmPositionMaybe_8018810_battleObject_snakeArmTick_80E1566(nameId, 0x11, alliance, flip);
        offsetX = armPos.r0;
        offsetZ = armPos.r1;
    }

    /* target coordinates plus the arm offset */
    u32 x = LD32(target + oBattleObject_X);
    u32 y = LD32(target + oBattleObject_X + 4);
    u32 z = LD32(target + oBattleObject_X + 8);
    x += offsetX << 16;
    z += offsetZ << 16;
    y += ARM_Y_Z_LIFT;
    z += ARM_Y_Z_LIFT;
    ST32(arm_addr + oBattleObject_X, x);
    ST32(arm_addr + oBattleObject_X + 4, y);
    ST32(arm_addr + oBattleObject_X + 8, z);
}

/* Per-frame update of the snake arm battle object. */
static void snake_arm_tick(u32 arm_addr, u32 r6, u32 r7) {
    BattleObject *arm = G(BattleObject, arm_addr);
    arm->Flags = arm->Flags & ~OBJECT_FLAG_BIT_02;

    /* Set the flag again if navi stat 0x29 is zero, stat 0x2C is in 0xB..0x18
     * and the (network-adjusted) alliance of the arm is 0 */
    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_snakeArmTick_80E1566(0x29, arm_addr).r0 == 0) {
        s32 stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_snakeArmTick_80E1566(0x2C, arm_addr).r0;
        if (stat >= 0xB && stat <= 0x18) {
            u32 alliance = arm->Alliance;
            call_battle_networkInvert_result_battleObject_snakeArmTick_80E1566 inverted = call_battle_networkInvert_battleObject_snakeArmTick_80E1566(alliance);
            if (inverted.r0 == 0)
                arm->Flags = arm->Flags | OBJECT_FLAG_BIT_02;
        }
    }

    /* nothing else happens during time stop */
    if (!call_battle_isTimeStop_battleObject_snakeArmTick_80E1566().z)
        return;

    if (call_battle_isBattleOver_battleObject_snakeArmTick_80E1566().r0 == 0) {
        /* follow the target while the second extra var is zero */
        if (LD32(arm_addr + oBattleObject_ExtraVars + 4) == 0)
            snake_arm_follow_target(arm_addr, r6, r7);

        call_object_setPanelsFromCoordinates_battleObject_snakeArmTick_80E1566(arm_addr);
        if (call_object_isCurrentPanelValid(arm_addr).z)
            arm->Flags = arm->Flags & ~OBJECT_FLAG_BIT_02;

        /* stay alive while the word the first extra var points to is set */
        if (LD32(LD32(arm_addr + oBattleObject_ExtraVars)) != 0) {
            call_object_updateSpriteTimestop_battleObject_snakeArmTick_80E1566(arm_addr);
            return;
        }
    }

    /* battle over or arm released: clear the owner's word and free the object */
    ST32(LD32(arm_addr + oBattleObject_ExtraVars), 0);
    call_object_freeMemory_battleObject_snakeArmTick_80E1566(arm_addr);
}

/* battleObject_snakeArmTick_80E1566(r5 = arm object; r6, r7 forwarded to the target search) */
Next battleObject_snakeArmTick_80E1566(void) {
    snake_arm_tick(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndLinkTypeF_80E1620 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E1620;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E1620 call_object_spawnType4_sub_80E1620(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E1620){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Spawn a type-0xF object via object_spawnType4, then link the caller's
 * battle object (r5) to it: store r5 as RelatedObject1Ptr, store the
 * spawned object's ExtraVars (r7) and back-pointer, copy alliance/
 * direction, and set bit 2 of the object header flags byte.
 * Returns r0 (spawned ptr), r1, r2, r5, and a flags_val from which the
 * adapter derives N/Z/C/V with SET_FLAGS_ADD(flags_val, 0). */

typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r5;
    u32 flags_val;
} SpawnLinkResult;

static SpawnLinkResult spawn_and_link(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5_addr, u32 r7) {
    BattleObject *r5 = G(BattleObject, r5_addr);
    /* Call the spawner with type 0xF; caller's r5 is still live for the callee */
    call_object_spawnType4_result_sub_80E1620 spawn = call_object_spawnType4_sub_80E1620(0xF, r1, r2, r3, r4);

    u32 obj = spawn.r5;          /* spawned object address */
    r1 = spawn.r1;
    r2 = spawn.r2;
    r7 = spawn.r7;               /* extra-vars pointer for the new object */

    /* mov r0, r5 then pop r5: r0 holds the spawned ptr; r5 goes back to the caller's value */
    if (obj == 0) {
        /* beq taken – return early; flags from ADDS(0, 0) */
        SpawnLinkResult res = { 0, r1, r2, r5_addr, 0 };
        return res;
    }

    /* Store the caller's original object pointer into the new object's related slot */
    G(BattleObject, obj)->RelatedObject1Ptr = r5_addr;
    /* Link the new object's extra-vars block to the spawner's r7 */
    ST32(obj + oBattleObject_ExtraVars, r7);
    /* Back-pointer: store the new object at the head of the extra-vars list */
    ST32(r7, obj);

    /* Copy alliance and direction-flip from the caller's object */
    r1 = r5->AllianceAndDirectionFlip;
    G(BattleObject, obj)->AllianceAndDirectionFlip = r1;

    /* Set bit 2 of the object header flags */
    r1 = G(ObjectHeader, obj)->Flags;
    r2 = 4;
    r1 = r1 | r2;               /* ORR sets N/Z; C and V remain 0 */
    G(ObjectHeader, obj)->Flags = r1;

    SpawnLinkResult res = { obj, r1, r2, r5_addr, r1 };
    return res;
}

/* battle_spawnAndLinkTypeF_80E1620(r1 = spawn param, r2 = spawn param, r3 = spawn param,
 *             r4 = spawn param, r5 = battle object, r7 = extra vars)
 * -> r0 = spawned object (or 0), r1, r2, r3, r4, r5, r6, flags */
Next battle_spawnAndLinkTypeF_80E1620(void) {
    SpawnLinkResult res = spawn_and_link(R1, R2, R3, R4, R5, R7);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R5 = res.r5;
    SET_FLAGS_ADD(res.flags_val, 0);
    RETURN_TO_CALLER();
}

/* ── ai_getTargetObjectPos ── */
/* ai_getTargetObjectPos: read the target object's x/y position bytes through
 * the battle object's AI data block. r5 = battle object -> returns r0 = byte
 * 0x12, r1 = byte 0x13 of its target object. */

/* r5 = battle object; returns target position as (x, y) */
static void get_target_object_pos(BattleObject *battleObject, u32 *outX, u32 *outY) {
    AIData *aiData = G(AIData, battleObject->AIDataPtr);
    u32 target = aiData->TargetObjectPtr;
    *outX = LD8(target + 0x12);
    *outY = LD8(target + 0x13);
}

/* ai_getTargetObjectPos(r5 = battle object) -> r0 = x, r1 = y */
Next ai_getTargetObjectPos(void) {
    u32 x, y;
    get_target_object_pos(G(BattleObject, R5), &x, &y);
    R0 = x;
    R1 = y;
    RETURN_TO_CALLER();
}

/* ── battle_flagAiTarget_80E1654 ── */
/* Mark the AI's current target as ... (the target object at r5's AIData gets
 * flagged: word 1 at +0x64 and byte 1 at +0x10), returning the target pointer. */
u32 flag_ai_target(u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    AIData *aiData = G(AIData, battleObject->AIDataPtr);
    u32 target   = aiData->TargetObjectPtr;

    ST32(target + 0x64, 1);
    ST8(target + 0x10, 1);
    return target;
}

/* battle_flagAiTarget_80E1654(r5 = battle object) -> r1 = target object pointer */
Next battle_flagAiTarget_80E1654(void) {
    R1 = flag_ai_target(R5);
    RETURN_TO_CALLER();
}

/* ── battle_ai_findEnemyTargets_80E1670 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 enemy_count; u32 list_base; u32 aux_a; u32 aux_b; } call_object_getEnemyByNameRange_result_battle_ai_findEnemyTargets_80E1670;
/* register form: generated wrapper: object_getEnemyByNameRange has no typed C interface yet */
static inline call_object_getEnemyByNameRange_result_battle_ai_findEnemyTargets_80E1670 call_object_getEnemyByNameRange_battle_ai_findEnemyTargets_80E1670(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getEnemyByNameRange);
    return (call_object_getEnemyByNameRange_result_battle_ai_findEnemyTargets_80E1670){ R0, R4, R5, R7 };
}

typedef struct { u32 panel_result; u32 chain_ptr; } call_battleObject_computeMoveTargetPanel_80E16CC_result;
/* register form: generated wrapper: battleObject_computeMoveTargetPanel_80E16CC has no typed C interface yet */
static inline call_battleObject_computeMoveTargetPanel_80E16CC_result call_battleObject_computeMoveTargetPanel_80E16CC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleObject_computeMoveTargetPanel_80E16CC);
    return (call_battleObject_computeMoveTargetPanel_80E16CC_result){ R0, R4 };
}

#define ENEMY_LIST_BUF_SIZE   0x34
#define ENEMY_LIST_MAX_ENTRIES 0x1C3

/* Gather opposing-alliance enemies into the caller-provided list buffer (a guest stack
 * area), null-terminate it, then query the related object for move-target panels at
 * targets 0, 1, 2. Returns the first non-zero panel result, or zero if all three fail.
 * enemy_query_a and enemy_query_b are passed unchanged to object_getEnemyByNameRange. */
static u32 find_enemy_targets(u32 battle_obj_addr, u32 enemy_query_a, u32 enemy_query_b, u32 list_buf) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    /* Determine opposing alliance: flip the object's alliance bit */
    u32 opposing_alliance = battle_obj->Alliance ^ 1;

    /* Collect enemy names into the list buffer */
    call_object_getEnemyByNameRange_result_battle_ai_findEnemyTargets_80E1670 list =
        call_object_getEnemyByNameRange_battle_ai_findEnemyTargets_80E1670(list_buf, 0, ENEMY_LIST_MAX_ENTRIES,
                                        opposing_alliance, list_buf, battle_obj_addr,
                                        enemy_query_a, enemy_query_b);

    u32 enemy_count = list.enemy_count;
    /* Null-terminate the list at the end of the collected entries */
    ST32(list.list_base + (enemy_count << 2), 0);

    /* Ask the related object for move-target panel validity at targets 0 through 2;
     * stop at the first non-zero result. */
    BattleObject *related_obj = G(BattleObject, battle_obj->RelatedObject1Ptr);
    u32 chain_ptr = list.list_base;
    u32 result = 0;

    for (u32 target = 0; target < 3; target++) {
        call_battleObject_computeMoveTargetPanel_80E16CC_result comp =
            call_battleObject_computeMoveTargetPanel_80E16CC(target, (uintptr_t)related_obj, chain_ptr);
        result = comp.panel_result;
        if (result != 0)
            break;
        chain_ptr = comp.chain_ptr;
    }

    return result;
}

/* battle_ai_findEnemyTargets_80E1670(r5=battle obj, r6, r7, r10) -> r0
 * Adapter: the list buffer lives on the guest stack, so the adapter reserves it,
 * passes its address in, releases it, and restores the preserved register. */
Next battle_ai_findEnemyTargets_80E1670(void) {
    u32 saved_preserved = R4;
    SP -= ENEMY_LIST_BUF_SIZE;
    R0 = find_enemy_targets(R5, R6, R7, SP);
    SP += ENEMY_LIST_BUF_SIZE;
    R4 = saved_preserved;
    RETURN_TO_CALLER();
}

/* ── battleObject_computeMoveTargetPanel_80E16CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_aiIterateOverBattleObjectsByRow(u32 row_bits, u32 object_addr, u32 list_ptr);
/* generated wrapper: battle_aiIterateOverBattleObjectsByRow_80E1704 calls its typed function battle_aiIterateOverBattleObjectsByRow directly (C values, no guest registers) */
static inline u32 call_battle_aiIterateOverBattleObjectsByRow_80E1704(u32 row_bits, u32 object_addr, u32 list_ptr) {
    return battle_aiIterateOverBattleObjectsByRow(row_bits, object_addr, list_ptr);
}

/* Requested side value meaning "stay on the object's own panel". */
enum {
    REQUEST_STAY_ON_OWN_PANEL = 2,
    ROW_SELECTOR_AHEAD = 6,
    ROW_SELECTOR_BEHIND = 1
};

/* Packed panel specifier built by the helper below and handed to the row
 * iterator: low byte / high byte encode the two halves of the move
 * target depending on the direction being computed. */
typedef struct {
    u32 iterateResult; /* return value of battle_aiIterateOverBattleObjectsByRow_80E1704 */
    u32 pass_through;  /* the original pops this value back unchanged, so callers see their own copy */
} MoveTargetResult;

/* Work out which panel an object should move to and start the iteration over
 * the battle objects on that row.
 *   mode          : requested side; REQUEST_STAY_ON_OWN_PANEL means "stay on the object's own panel"
 *   object        : battle object whose panel/side fields are read
 *   object_addr   : guest address of the same object, passed on to the iterator
 *   arg2          : passed straight through to the iterator as its third argument
 *   passthrough_in: incoming value, returned untouched (the original saves and
 *                   pops it around the computation) */
static MoveTargetResult compute_move_target_panel(u32 mode, BattleObject *object, u32 object_addr,
                                                  u32 arg2, u32 passthrough_in) {
    u32 target;

    if (mode == REQUEST_STAY_ON_OWN_PANEL) {
        /* Stay on the object's panel: pack panel X into both bytes. */
        u32 panelX = object->PanelX;
        target = panelX | (panelX << 8);
    } else {
        /* Compare the requested side against the object's alliance, XORed
         * with its direction flip (a mirrored sprite fights for the other
         * side). */
        u32 side = object->Alliance
                 ^ object->DirectionFlip;

        if (mode == side) {
            /* Requested side matches the object's effective side:
             * one panel ahead. */
            target = (object->PanelX + 1) | (ROW_SELECTOR_AHEAD << 8);
        } else {
            /* Opposite side: one panel behind. */
            target = ((object->PanelX - 1) << 8) | ROW_SELECTOR_BEHIND;
        }
    }

    MoveTargetResult out;
    out.iterateResult = call_battle_aiIterateOverBattleObjectsByRow_80E1704(target, object_addr, arg2);
    out.pass_through = passthrough_in;
    return out;
}

/* inputs: r0 mode, r1 object, r2 arg2 -> outputs: r0 (iterator result), r4
 * (pass-through). The original pushes r4/r6/r7 at entry and pops them at the
 * end, so r6 and r7 must also reach the caller exactly as they arrived; the
 * wrapper call leaves them holding the iterator's arguments, hence the
 * explicit restore here. */
Next battleObject_computeMoveTargetPanel_80E16CC(void) {
    u32 r6In = R6, r7In = R7;
    MoveTargetResult res = compute_move_target_panel(R0, G(BattleObject, R1), R1, R2, R4);
    R0 = res.iterateResult;
    R4 = res.pass_through;
    R6 = r6In;
    R7 = r7In;
    RETURN_TO_CALLER();
}

/* ── battle_aiIterateOverBattleObjectsByRow_80E1704 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r6, r7; } call_battle_pickClosestPanelObject_80E1730_result;
/* register form: generated wrapper: battle_pickClosestPanelObject_80E1730 has no typed C interface yet */
static inline call_battle_pickClosestPanelObject_80E1730_result call_battle_pickClosestPanelObject_80E1730(u32 r0, u32 r3, u32 r6) {
    R0 = r0;
    R3 = r3;
    R6 = r6;
    GUEST_CALL(battle_pickClosestPanelObject_80E1730);
    return (call_battle_pickClosestPanelObject_80E1730_result){ R0, R4, R6, R7 };
}

/* Find the battle object in a row whose PanelX is closest to the row center.
 * row_bits encodes the row: byte 0 = lower PanelX bound, bits 8+ = upper PanelX bound.
 * list_ptr points to a NULL-terminated array of battle object pointers.
 * Returns the best object pointer, or 0 if no object in the list falls in range. */
u32 battle_aiIterateOverBattleObjectsByRow(u32 row_bits, u32 r6, u32 list_ptr) {
    u32 best = 0;
    u32 cur = list_ptr;

    u32 lower = row_bits & 0xFF;    /* byte 0 of row_bits: minimum PanelX */
    u32 upper = row_bits >> 8;      /* bits 8+ of row_bits: maximum PanelX */

    while (1) {
        BattleObject *obj = G(BattleObject, LD32(cur));
        if (obj == 0)
            break;

        u32 panelX = obj->PanelX;

        if ((s32)panelX >= (s32)lower && (s32)panelX <= (s32)upper) {
            if (best == 0)
                best = (uintptr_t)obj;
            else
                best = call_battle_pickClosestPanelObject_80E1730(best, (uintptr_t)obj, r6).r0;
        }

        cur += 4;   /* next pointer in the list */
    }

    return best;
}

/* battle_aiIterateOverBattleObjectsByRow_80E1704(r4 = row_bits, r6, r7 = list_ptr) -> r0 */
Next battle_aiIterateOverBattleObjectsByRow_80E1704(void) {
    R0 = battle_aiIterateOverBattleObjectsByRow(R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_pickClosestPanelObject_80E1730 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_sub_80E175C_result;
/* register form: generated wrapper: battle_pickCloserColumnObject_80E175C has no typed C interface yet */
static inline call_sub_80E175C_result call_sub_80E175C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_pickCloserColumnObject_80E175C);
    return (call_sub_80E175C_result){ R0, R6 };
}

/*
 * Pick which of two battle objects is "closest" to a reference object by
 * panel row: if the reference's PanelY matches exactly one of the two
 * candidates, that candidate is returned directly. If it matches both or
 * neither, battle_pickCloserColumnObject_80E175C breaks the tie (it is called with the candidates
 * swapped: candidate B first, then candidate A, then the reference).
 *
 * r0 = candidate A, r3 = candidate B, r6 = reference object.
 * Returns the chosen object in r0; r4/r6/r7 end exactly as they started.
 */
static u32 pick_closest_panel_object(u32 objA, u32 objB_addr, u32 ref_addr) {
    BattleObject *objB = G(BattleObject, objB_addr);
    BattleObject *ref = G(BattleObject, ref_addr);
    u32 refY = ref->PanelY;
    u32 aY   = LD8(objA + 0x13);            /* same PanelY field as above */
    u32 bY   = objB->PanelY;

    if (refY == aY) {
        if (refY == bY)                     /* row matches both: tie-break */
            return call_sub_80E175C(objB_addr, objA, ref_addr).r0;
        return objA;                        /* row matches only candidate A */
    }
    if (refY == bY)
        return objB_addr;                        /* row matches only candidate B */

    return call_sub_80E175C(objB_addr, objA, ref_addr).r0;  /* matches neither */
}

/* battle_pickClosestPanelObject_80E1730(r0 = candidate A, r3 = candidate B,
 * r6 = reference object) -> r0 = chosen object; r4/r6/r7 preserved. */
Next battle_pickClosestPanelObject_80E1730(void) {
    R0 = pick_closest_panel_object(R0, R3, R6);
    RETURN_TO_CALLER();
}

/* ── battle_pickCloserColumnObject_80E175C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 pick_closer_row_object(u32 objA_addr, u32 objB_addr, u32 reference_addr);
/* generated wrapper: battle_pickCloserRowObject calls its typed function pick_closer_row_object directly (C values, no guest registers) */
static inline u32 call_battle_pickCloserRowObject(u32 objA_addr, u32 objB_addr, u32 reference_addr) {
    return pick_closer_row_object(objA_addr, objB_addr, reference_addr);
}

/* call_battle_pickCloserRowObject(a, b, reference) is generated by the tool
 * from battle_pickCloserRowObject, so it is not defined here. */

/* Panel column of a battle object (its PanelX byte). */
static s32 object_panel_x(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    return object->PanelX;
}

static s32 abs_s32_battle_pickCloserColumnObject_80E175C(s32 value) {
    if (value < 0)
        return -value;
    return value;
}

/* Of two battle objects, returns the one whose panel column is closer to the
 * reference object. If both are equally close, the reference's facing decides
 * which one wins. If both share a column, the row picker decides. */
static u32 closer_object_to_ref(u32 object_a, u32 object_b, u32 reference_addr) {
    BattleObject *reference = G(BattleObject, reference_addr);
    s32 reference_x = object_panel_x(reference_addr);
    s32 a_x = object_panel_x(object_a);
    s32 b_x = object_panel_x(object_b);

    s32 dist_a = abs_s32_battle_pickCloserColumnObject_80E175C(a_x - reference_x);
    s32 dist_b = abs_s32_battle_pickCloserColumnObject_80E175C(b_x - reference_x);

    if (dist_a < dist_b)
        return object_a;
    if (dist_a > dist_b)
        return object_b;

    /* Equal distance and same column: let the row picker decide. */
    if (a_x == b_x)
        return call_battle_pickCloserRowObject(object_a, object_b, reference_addr);

    /* Equal distance, different columns: the reference's Alliance and
     * DirectionFlip, XORed together, flip which side wins. */
    bool a_is_right = a_x > b_x;
    bool reference_flipped =
        (reference->Alliance ^ reference->DirectionFlip) != 0;
    if (reference_flipped)
        return a_is_right ? object_b : object_a;
    return a_is_right ? object_a : object_b;
}

/* battle_pickCloserColumnObject_80E175C(a, b, reference) -> the closer object.
 * The original's pop restores the saved registers, so only the result is written. */
Next battle_pickCloserColumnObject_80E175C(void) {
    R0 = closer_object_to_ref(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_pickCloserRowObject ── */
/* Absolute value of a signed row difference. */
static s32 abs_s32(s32 value) {
    return value < 0 ? -value : value;
}

/* Return whichever of objA or objB sits on a row closer to the reference object's row.
 * Distance is the absolute row difference. Both objects are battle objects, so their
 * panel row is read from oBattleObject_PanelY. On a tie, objB wins only if the
 * reference row is above objA's row; otherwise objA wins. */
u32 pick_closer_row_object(u32 objA_addr, u32 objB_addr, u32 reference_addr) {
    BattleObject *objA = G(BattleObject, objA_addr);
    BattleObject *objB = G(BattleObject, objB_addr);
    BattleObject *reference = G(BattleObject, reference_addr);
    s32 refRow = reference->PanelY;
    s32 aRow = objA->PanelY;
    s32 bRow = objB->PanelY;

    s32 distA = abs_s32(aRow - refRow);
    s32 distB = abs_s32(bRow - refRow);

    if (distA < distB)
        return objA_addr;
    if (distA > distB)
        return objB_addr;

    /* Tie: prefer objB only when the reference is above objA's row. */
    if (refRow < aRow)
        return objB_addr;
    return objA_addr;
}

/* battle_pickCloserRowObject(r0 = objA, r1 = objB, r2 = reference) -> r0 */
Next battle_pickCloserRowObject(void) {
    R0 = pick_closer_row_object(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── t4_0x10_80E17E8 ── */
/* t4_0x10_80E17E8: state dispatcher for the time-freeze battle object.
 *
 * r5 points to the battle object. Its CurState byte is used directly as a
 * byte offset into the handler table at off_80E17FC, so the three known
 * states 0/4/8 select object_timefreezeBegin / battleObject_dispatchAction_80E1808 /
 * object_timefreezeEnd. The chosen handler runs with the caller's registers
 * intact except r0 = state byte and r1 = the loaded table entry; when it
 * returns, the original's `mov lr,pc / bx r1 / pop {pc}` idiom sends control
 * straight back to this routine's own caller, letting the handler's r5 and
 * r8-r12 flow through as the outputs. */

/* register form: the handler target is read from a table at run time and
 * reached through its code address, which no generated wrapper covers; r0
 * and r1 must hold the state byte and the table entry exactly as the
 * original leaves them before branching. */
static void run_timefreeze_state_handler(u32 objectPtr) {
    u32 state = LD8(objectPtr + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E17FC + state);

    R0 = state;    /* the original calls the handler with the state byte in r0 */
    R1 = handler;  /* ...and the loaded table entry in r1 */
    GUEST_CALL_ADDR(handler);
}

Next t4_0x10_80E17E8(void) {
    run_timefreeze_state_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAction_80E1808 ── */
/* Battle-object action dispatch. r5 points at the object; its CurAction byte
 * indexes a table of five handlers (dim screen, two generic object routines,
 * the dim-battle handler, undim screen). The chosen handler runs with the
 * object's live register state -- r0 = CurAction, r1 = its own address,
 * r2-r7/r10 as the caller left them -- and whatever it leaves in r5 and
 * r8-r12 is what our caller receives, so this whole function is one indirect
 * tail call. */

/* register form: the handler is reached by address through the object's
 * action table, so no call_NAME wrapper covers it; it is invoked with the
 * guest register file as the original leaves it, and its register results
 * (r5, r8-r12) must pass through to our caller untouched. */
static u32 run_object_action_handler(u32 handler, u32 action,
                                     u32 r2, u32 r3, u32 r4, u32 r5,
                                     u32 r6, u32 r7, u32 r10) {
    R0 = action;        /* the original calls with r0 = CurAction */
    R1 = handler;       /* ...and r1 still holding the table entry */
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R10 = r10;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Read the object's current action, pick the handler from the dispatch
 * table, and run it. */
static void dispatch_object_action(u32 r2, u32 r3, u32 r4, u32 object_addr,
                                   u32 r6, u32 r7, u32 r10) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E181C + action);
    run_object_action_handler(handler, action, r2, r3, r4, object_addr, r6, r7, r10);
}

Next battleObject_dispatchAction_80E1808(void) {
    dispatch_object_action(R2, R3, R4, R5, R6, R7, R10);
    RETURN_TO_CALLER();
}

/* ── battleObject_runPhaseHandler_80E1830 ── */
/* Battle-object phase dispatcher.
 *
 * r5 points to a battle object whose CurPhase byte selects one of four
 * per-phase handlers from the jump table at off_80E1844. The handler is
 * invoked with r0 = phase and r1 = its own entry address (the table entry
 * is still in r1 when the callee starts), with r2-r7 passing through
 * unchanged, and returns straight back to battleObject_runPhaseHandler_80E1830's caller. The
 * handler's results are the updated object pointer in r5 and r8-r12;
 * r4, r6 and r7 are preserved. */

/* register form: the handler's address is read from the object's jump table
 * at run time, so the call goes through a computed code address (the
 * original's mov lr, pc; bx r1) that no generated wrapper covers. */
static void call_phase_handler_sub_80E1830(u32 phase, u32 handler) {
    R0 = phase;      /* handlers receive the phase index in r0 */
    R1 = handler;    /* ... and their own entry address in r1 */
    GUEST_CALL_ADDR(handler);
}

/* Run the phase handler selected by the object's CurPhase byte. */
static void run_object_phase_handler(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 phase = object->CurPhase;
    u32 handler = LD32(A_off_80E1844 + phase);
    call_phase_handler_sub_80E1830(phase, handler);
}

Next battleObject_runPhaseHandler_80E1830(void) {
    run_object_phase_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_waitThirtyFramesToPhase4_80E1854 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_80E1332_result;
/* register form: generated wrapper: sub_80E1332 has no typed C interface yet */
static inline call_sub_80E1332_result call_sub_80E1332(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(sub_80E1332);
    return (call_sub_80E1332_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Battle object phase tick. On the first frame of a phase (PhaseInitialized == 0),
 * set the phase timer to 30 and mark the phase initialized. Unless the wobble/effect
 * timer is 0x17, also notify the related object with sub_80E1332(related, 1, ...).
 * Then count the timer down; when it runs out, move the phase to 4.
 * Returns the object pointer, because the notify call may change r5. */
static u32 tick_battle_object_phase(u32 obj, u32 notify_arg2, u32 notify_arg3, u32 notify_arg4) {
    if (G(BattleObject, obj)->PhaseInitialized == 0) {
        G(BattleObject, obj)->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        G(BattleObject, obj)->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
        if (G(BattleObject, obj)->WobbleOrEffectTimer != 0x17) {
            BattleObject *related = G(BattleObject, G(BattleObject, obj)->RelatedObject1Ptr);
            obj = call_sub_80E1332((uintptr_t)related, 1, notify_arg2, notify_arg3, notify_arg4).r5;
        }
    }

    u32 timer = G(BattleObject, obj)->Timer;
    G(BattleObject, obj)->Timer = timer - 1;
    if (timer == 0) {   /* the countdown went below zero: the phase is over */
        G(BattleObject, obj)->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    }
    return obj;
}

/* battleObject_waitThirtyFramesToPhase4_80E1854: r5 = object; r2, r3, r4 are forwarded to the notify call. Returns r5. */
Next battleObject_waitThirtyFramesToPhase4_80E1854(void) {
    R5 = tick_battle_object_phase(R5, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── timefreezeObjectRunFunction_80E1880 ── */
/*
 * Time-freeze object phase runner (0x080E1880).
 *
 * Runs one step of a frozen battle object's phase logic. On the first entry
 * (PhaseInitialized clear) the object's per-type handler is fetched from the
 * jump table at off_802CD5C (indexed by Unk_19) and invoked with the object's
 * panel position / element / params / damage counter in r0-r2, r4, r6, the
 * related object pointer in r5 and the object's state block (obj+0x18) in r7.
 * If the handler leaves the object's Unk_30 phase value inside 0xDD..0x118,
 * the object's key fields are snapshotted into the global buffer at
 * 0x203C960. The phase is then marked initialized (4), and unless animation
 * is suppressed the object's current phase advances to 8.
 */

#define TIMEFREEZE_SNAPSHOT_BASE   A_byte_203C960
#define TIMEFREEZE_STATE_BLOCK     0x18     /* obj + 0x18 passed to the handler in r7 */
#define PHASE_INIT_DONE            4
#define PHASE_ADVANCE              8
#define SNAPSHOT_PHASE_MIN         0xDD     /* Unk_30 in [0xDD, 0xDD+0x3B] triggers the snapshot */
#define SNAPSHOT_PHASE_RANGE       0x3B

/* register form: the per-type handler is reached through a computed jump-table
 * address (mov lr,pc / bx r3), so no generated wrapper exists for it. Its
 * arguments arrive in guest registers R0-R7 and its results are whatever it
 * leaves in R5 and R8-R12, none of which can be expressed as typed C
 * parameters or a return value; the registers the original pushes/pops around
 * the call are saved and restored here instead. */
static void call_timefreeze_handler(u32 obj) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    u32 handler = LD32(A_off_802CD5C
                       + ((u32)LD8(obj + oBattleObject_WobbleOrEffectTimer) << 2));

    R0 = LD8(obj + oBattleObject_PanelX);
    R1 = LD8(obj + oBattleObject_PanelY);
    R2 = LD8(obj + oBattleObject_Element);
    R3 = handler;
    R4 = LD32(obj + oBattleObject_Params);
    R5 = LD32(obj + oBattleObject_RelatedObject1Ptr);
    R6 = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler)
       + LD16(obj + oBattleObject_Z16Save);
    R7 = obj + TIMEFREEZE_STATE_BLOCK;

    GUEST_CALL_ADDR(handler);

    /* The original's pop {r5} / pop {r4,r6,r7,...}: the object pointer and
     * the caller's saved registers go back to their incoming values. */
    R4 = savedR4;
    R5 = obj;
    R6 = savedR6;
    R7 = savedR7;
}

/* Copy the object's current state into the global time-freeze snapshot. */
static void snapshot_object_state(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    ST8(TIMEFREEZE_SNAPSHOT_BASE,       obj->WobbleOrEffectTimer);
    ST8(A_byte_203C961,                 obj->Element);
    ST16(A_word_203C962,                obj->Z16Save);
    ST32(A_dword_203C964,               obj->DamageAndStaminaDamageCounterDisabler);
    ST32(A_byte_203C968,                obj->Params);
}

static void timefreeze_run_phase(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    if (obj->PhaseInitialized == 0) {
        call_timefreeze_handler(obj_addr);

        /* Snapshot the object if the handler left it in phase 0xDD..0x118. */
        u32 phase = obj->ChipID;
        if ((phase - SNAPSHOT_PHASE_MIN) <= SNAPSHOT_PHASE_RANGE)
            snapshot_object_state(obj_addr);

        obj->PhaseInitialized = PHASE_INIT_DONE;
    }

    /* Unless animation is suppressed, advance to the next phase. */
    if (obj->PreventAnim == 0)
        obj->CurPhaseAndPhaseInitialized = PHASE_ADVANCE;
}

/* Thin adapter: r5 is the object; r8-r12 are left behind by the handler
 * called inside the typed function (or untouched when it is not called),
 * and r5 is restored to its incoming value there, so nothing to write. */
Next timefreezeObjectRunFunction_80E1880(void) {
    timefreeze_run_phase(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E18DA ── */
/* sub_80E18DA: 080E18DA-080E18F8 THUMB, bn6f asm31.s:94149
 *
 * Per-object phase timer. On the first tick of a phase, set the timer to 30
 * frames and mark the phase as initialized (4). Each tick counts the timer
 * down; when it goes below zero, advance the object to phase 0xC.
 */
static void battle_object_tick_phase_timer(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    }

    /* The timer is a 16-bit value; the countdown is signed, so it can go negative. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining < 0)
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
}

/* sub_80E18DA(r5 = battle object) -> nothing; flags and r0 are clobbered */
Next sub_80E18DA(void) {
    battle_object_tick_phase_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── runBattleObjectPhaseTimer_80E18F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_80E1332_result_sub_80E18F8;
/* register form: generated wrapper: sub_80E1332 has no typed C interface yet */
static inline call_sub_80E1332_result_sub_80E18F8 call_sub_80E1332_sub_80E18F8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(sub_80E1332);
    return (call_sub_80E1332_result_sub_80E18F8){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Battle object phase tick. Starts a phase on first entry (the callee may
 * change the object pointer, so the returned r5 is used from then on),
 * counts the timer down, and ends the phase when it runs out. Returns the
 * object pointer, which is the value r5 holds on exit. */
#define BATTLE_OBJ_PHASE_TIMER_START 0x1E
#define BATTLE_OBJ_PHASE_STARTED     4
#define BATTLE_OBJ_ACTION_END        0x10

static u32 end_object_phase(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    obj->CurAction = BATTLE_OBJ_ACTION_END;
    obj->CurPhaseAndPhaseInitialized = 0;
    return obj_addr;
}

static u32 tick_battle_object_phase_sub_80E18F8(u32 obj, u32 r2, u32 r3, u32 r4) {
    /* First tick: start the phase unless the wobble/effect timer is 0 or 0x17. */
    if (G(BattleObject, obj)->PhaseInitialized == 0) {
        u32 wobble = G(BattleObject, obj)->WobbleOrEffectTimer;
        if (wobble == 0 || wobble == 0x17)
            return end_object_phase(obj);

        call_sub_80E1332_result_sub_80E18F8 res = call_sub_80E1332_sub_80E18F8(
            G(BattleObject, obj)->RelatedObject1Ptr, 0, r2, r3, r4);
        obj = res.r5;
        G(BattleObject, obj)->Timer = BATTLE_OBJ_PHASE_TIMER_START;
        G(BattleObject, obj)->PhaseInitialized = BATTLE_OBJ_PHASE_STARTED;
    }

    /* Count the timer down; end the phase once it goes below zero. */
    s32 remaining = G(BattleObject, obj)->Timer - 1;
    G(BattleObject, obj)->Timer = remaining;
    if (remaining >= 0)
        return obj;
    return end_object_phase(obj);
}

/* runBattleObjectPhaseTimer_80E18F8(r2, r3, r4, r5 = object) -> r5 */
Next runBattleObjectPhaseTimer_80E18F8(void) {
    R5 = tick_battle_object_phase_sub_80E18F8(R5, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battle_placeObjectOnSourcePanel_80E192C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getTable2036720EntryFields_802CE78_result;
/* register form: generated wrapper: getTable2036720EntryFields_802CE78 has no typed C interface yet */
static inline call_getTable2036720EntryFields_802CE78_result call_getTable2036720EntryFields_802CE78(u32 r0) {
    R0 = r0;
    GUEST_CALL(getTable2036720EntryFields_802CE78);
    return (call_getTable2036720EntryFields_802CE78_result){ R0 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E192C;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E192C call_object_spawnType4_sub_80E192C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E192C){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_sub_800ABC6_result;
/* register form: generated wrapper: battle_spawnPanelEffectWithSound_800ABC6 has no typed C interface yet */
static inline call_sub_800ABC6_result call_sub_800ABC6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_spawnPanelEffectWithSound_800ABC6);
    return (call_sub_800ABC6_result){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2; } call_battle_clearImpactSlot_result;
/* register form: generated wrapper: battle_clearImpactSlot has no typed C interface yet */
static inline call_battle_clearImpactSlot_result call_battle_clearImpactSlot(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearImpactSlot);
    return (call_battle_clearImpactSlot_result){ R2 };
}

u32 record_offset_from_slot(u32 raw_slot);
/* generated wrapper: battle_baitSlotToByteOffset_80E199A calls its typed function record_offset_from_slot directly (C values, no guest registers) */
static inline u32 call_sub_80E199A(u32 raw_slot) {
    return record_offset_from_slot(raw_slot);
}

typedef struct { u32 r0, r3, r4, r5, r6; } call_sub_80E37D2_result;
/* register form: generated wrapper: sub_80E37D2 has no typed C interface yet */
static inline call_sub_80E37D2_result call_sub_80E37D2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80E37D2);
    return (call_sub_80E37D2_result){ R0, R3, R4, R5, R6 };
}

/* Battle object placement (battle_placeObjectOnSourcePanel_80E192C).
 * If r3 is 0 and the panel's table entry is special, the panel-impact path runs.
 * Otherwise a new object is spawned from template 0x10 and copies the source
 * object's panel and effect state into it. */
#define TABLE_SPECIAL_PANEL  0xBD
#define IMPACT_EFFECT_ID     0xBD
#define PLACED_OBJECT_TYPE   0x10
#define IMPACT_POS_OFFSET    0x001E0000u

typedef struct {
    u32 r0, r3, r4, r5, r6, r10;
} PlaceResult;

static u32 opposite_alliance(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    return obj->Alliance ^ 1;
}

/* Panel-impact path: clear the impact slot for the source's panel, then run the impact effect. */
static PlaceResult impact_panel(u32 r0, u32 r1, u32 source_addr, u32 r6) {
    BattleObject *source = G(BattleObject, source_addr);
    u32 panelX = source->PanelX;
    u32 panelY = source->PanelY;
    call_sub_800ABC6_result panel = call_sub_800ABC6(panelX, panelY);

    call_battle_clearImpactSlot(opposite_alliance(source_addr));

    u32 effectPos = call_sub_80E199A(r6) + IMPACT_POS_OFFSET;
    call_sub_80E37D2_result fx =
        call_sub_80E37D2(r0, r1, 0, panel.r3, panel.r4, source_addr, effectPos, IMPACT_EFFECT_ID);

    PlaceResult out = { fx.r0, fx.r3, fx.r4, fx.r5, fx.r6, panel.r10 };
    return out;
}

/* Spawn path: the new object takes the panel position, element and effect state
 * of the source object. A failed spawn (null object) sets up nothing. */
static PlaceResult spawn_placed_object(u32 panelX, u32 panelY, u32 element,
                                       u32 r3, u32 r4, u32 source_addr, u32 r10) {
    BattleObject *source = G(BattleObject, source_addr);
    call_object_spawnType4_result_sub_80E192C spawned =
        call_object_spawnType4_sub_80E192C(PLACED_OBJECT_TYPE, panelY, element, r3, r4);

    PlaceResult out = { spawned.r5, element, spawned.r4, source_addr, spawned.r6, r10 };

    if (spawned.r5 != 0) {
        u32 obj = spawned.r5;
        G(BattleObject, obj)->PanelX = panelX;
        G(BattleObject, obj)->PanelY = panelY;
        G(BattleObject, obj)->Element = element;
        G(BattleObject, obj)->WobbleOrEffectTimer = LD32(obj + oBattleObject_Z);
        G(BattleObject, obj)->RelatedObject1Ptr = source_addr;
        G(BattleObject, obj)->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
        G(BattleObject, obj)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(obj + oBattleObject_ChipID, spawned.r7);
    }
    return out;
}

static PlaceResult place_panel_object(u32 r0, u32 r1, u32 r2, u32 r3,
                                      u32 r4, u32 r5, u32 r6, u32 r10) {
    if (r3 == 0) {
        u32 table = call_getTable2036720EntryFields_802CE78(opposite_alliance(r5)).r0;
        if (table == TABLE_SPECIAL_PANEL)
            return impact_panel(r0, r1, r5, r6);
    }
    return spawn_placed_object(r0, r1, r2, r3, r4, r5, r10);
}

/* battle_placeObjectOnSourcePanel_80E192C(r0..r3, r4, r5, r6, r10) -> r0 r3 r4 r5 r6 r10 */
Next battle_placeObjectOnSourcePanel_80E192C(void) {
    PlaceResult res = place_panel_object(R0, R1, R2, R3, R4, R5, R6, R10);
    R0 = res.r0;
    R3 = res.r3;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R10 = res.r10;
    RETURN_TO_CALLER();
}

/* ── battle_baitSlotToByteOffset_80E199A ── */
/* Scales the low 11 bits of the raw bait slot value into a 3-byte record offset.
 * Bit 15 selects the second half of the index range, which doubles the index.
 * Returns entry_index * 3. */
u32 record_offset_from_slot(u32 raw_slot) {
    u32 entry_index = raw_slot & 0x7FF;
    if (raw_slot & 0x8000)
        entry_index <<= 1;
    return entry_index * 3;
}

/* battle_baitSlotToByteOffset_80E199A(r0 = raw bait slot) -> r0. Clobbers nz, c, r1. */
Next battle_baitSlotToByteOffset_80E199A(void) {
    R0 = record_offset_from_slot(R0);
    RETURN_TO_CALLER();
}

/* ── t4_0x11_80E19BC ── */
#define TABLE_80E19CC  0x80E19CCu

/* register form: dispatch via raw code address (THUMB b-table target), called from outside */
static u32 call_dispatch_target(u32 code_addr, u32 cur_state, u32 table_word, u32 r5) {
    R5 = r5;
    R0 = cur_state;
    R1 = table_word;
    GUEST_CALL_ADDR(code_addr);
    return R0;
}

/* dispatch for CurState byte at R5+oBattleObject_CurState, three-entry table at 0x80E19CC */
static void dispatch_battle_object_state(u32 battle_obj_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    u32 cur_state   = battle_obj->CurState;
    u32 table_word  = LD32(TABLE_80E19CC + cur_state);
    call_dispatch_target(table_word, cur_state, table_word, battle_obj_addr);
}

Next t4_0x11_80E19BC(void) {
    dispatch_battle_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectSetTimerFromParam1Table_80E19DC ── */
/* Set the object's timer from a byte table indexed by Param1, then switch its
 * state to CUR_STATE_UPDATE. */
static void set_timer_from_param1_table(u32 obj) {
    u32 param1 = LD8(obj + oBattleObject_Param1);
    u32 table = A_dword_80E19F0;
    u16 timer = LD8(table + param1);

    ST16(obj + oBattleObject_Timer, timer);
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
}

/* battle_objectSetTimerFromParam1Table_80E19DC(r5 = object) */
Next battle_objectSetTimerFromParam1Table_80E19DC(void) {
    set_timer_from_param1_table(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionDispatcher_80E19F4 ── */
/* Register form: calls a handler through its code address. The handler reads the
 * battle object from r5 and may change any guest register, so the adapter's
 * r5..r12 outputs are the values the handler left behind. The guest LR is saved
 * and restored because the call overwrites it, and the adapter returns through it. */
static void call_action_handler(u32 handler_addr, u32 object) {
    u32 saved_lr = LR;
    R5 = object;
    GUEST_CALL_ADDR(handler_addr);
    LR = saved_lr;
}

/* Run the handler for the object's current action. The handler table at
 * A_off_80E1A08 holds one code address per CurAction value. */
static void dispatch_current_action(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 current_action = object->CurAction;
    u32 handler_addr = LD32(A_off_80E1A08 + current_action);
    call_action_handler(handler_addr, object_addr);
}

/* battleObject_runActionDispatcher_80E19F4(r5 = battle object) -> r5 r8..r12 as left by the handler */
Next battleObject_runActionDispatcher_80E19F4(void) {
    dispatch_current_action(R5);
    RETURN_TO_CALLER();
}

/* ── battle_periodicEffectEmitterState ── */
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

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_spawn_t1_0x0_EffectObject_result_battle_periodicEffectEmitterState;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_periodicEffectEmitterState call_spawn_t1_0x0_EffectObject_battle_periodicEffectEmitterState(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_periodicEffectEmitterState){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool z, n, c, v; } call_PlaySoundEffect_result_battle_periodicEffectEmitterState;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_periodicEffectEmitterState call_PlaySoundEffect_battle_periodicEffectEmitterState(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_periodicEffectEmitterState){ R1, R2, R3, R5, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Periodic effect emitter: every 16 frames, spawns an effect object near its
 * related object, and optionally plays a sound. Destroys itself when the
 * timer runs out, or when its linked extra-vars block has been cleared. */
static void periodic_effect_emitter_update(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 extraVars = LD32(obj_addr + oBattleObject_ExtraVars);

    /* A linked control block whose first word is 0 kills the emitter at once */
    if (extraVars != 0 && LD32(extraVars) == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Count down the lifetime; destroy when it reaches 0 (or was already 0) */
    u32 oldTimer = obj->Timer;
    u32 timer = oldTimer - 1;
    obj->Timer = timer;
    if (oldTimer <= 1) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Emit only once every 16 frames */
    if ((timer & 0xF) != 0xF)
        return;

    /* Spawn the effect at a randomly jittered X/Z around the related object
     * (Y kept as is), raised by 16 pixels */
    BattleObject *related = G(BattleObject, obj->RelatedObject1Ptr);
    u32 y = LD32((uintptr_t)related + oBattleObject_Y);
    call_AddRandomVarianceToTwoCoords_result pos =
        call_AddRandomVarianceToTwoCoords(0x1F,
                                          LD32((uintptr_t)related + oBattleObject_X),
                                          LD32((uintptr_t)related + oBattleObject_Z));
    u32 effectType = obj->Param2;
    call_spawn_t1_0x0_EffectObject_result_battle_periodicEffectEmitterState spawned =
        call_spawn_t1_0x0_EffectObject_battle_periodicEffectEmitterState(pos.r1, y, pos.r3 + 0x100000, effectType);

    /* Param3 == 0 means play the accompanying sound */
    if (obj->Param3 == 0)
        call_PlaySoundEffect_battle_periodicEffectEmitterState(0x6F, spawned.r2);
}

/* battle_periodicEffectEmitterState(r5 = battle object); r4/r6/r7 restored as the original pops them */
Next battle_periodicEffectEmitterState(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    periodic_effect_emitter_update(R5);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_object_freeWithPhaseReset_80E1A5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battle_object_freeWithPhaseReset_80E1A5E;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battle_object_freeWithPhaseReset_80E1A5E call_object_freeMemory_battle_object_freeWithPhaseReset_80E1A5E(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battle_object_freeWithPhaseReset_80E1A5E){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Mark the object's phase as initialised, then free its memory.
 * Returns r5 as object_freeMemory leaves it (the original tail-calls it,
 * so r5 is whatever the callee returns). */
static u32 battle_object_freeWithPhaseReset(u32 object) {
    ST8(object + oBattleObject_PhaseInitialized, 1);
    return call_object_freeMemory_battle_object_freeWithPhaseReset_80E1A5E(object).r5;
}

/* battle_object_freeWithPhaseReset_80E1A5E: r5 = object -> r5 */
Next battle_object_freeWithPhaseReset_80E1A5E(void) {
    R5 = battle_object_freeWithPhaseReset(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObject_80E1A6A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnLinkedObject_80E1A6A;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnLinkedObject_80E1A6A call_object_spawnType4_battle_spawnLinkedObject_80E1A6A(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnLinkedObject_80E1A6A){ R1, R2, R3, R4, R5, R6, R7 };
}

/* battle_spawnLinkedObject_80E1A6A: spawn object type 0x11 and link it to a parent object.
 * The new object's RelatedObject1Ptr is the parent. If a slot was given, the new object
 * pointer is written there. ExtraVars receives the slot value. Returns the parent, which
 * the original gets back from the stack, so the caller's r5 is unchanged. */
static u32 spawn_linked_object_battle_spawnLinkedObject_80E1A6A(u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 parent, u32 slot) {
    u32 spawned = call_object_spawnType4_battle_spawnLinkedObject_80E1A6A(0x11, arg1, arg2, arg3, arg4).r5;
    if (spawned == 0)
        return parent;
    ST32(spawned + oBattleObject_RelatedObject1Ptr, parent);
    if (slot != 0)
        ST32(slot, spawned);
    ST32(spawned + oBattleObject_ExtraVars, slot);
    return parent;
}

/* battle_spawnLinkedObject_80E1A6A(r1..r4 = spawn args, r5 = parent, r7 = slot) */
Next battle_spawnLinkedObject_80E1A6A(void) {
    R5 = spawn_linked_object_battle_spawnLinkedObject_80E1A6A(R1, R2, R3, R4, R5, R7);
    RETURN_TO_CALLER();
}

/* ── battle_notifySpawnerIfPresent_80E1A86 ── */
/* Stores 8 at offset 8 of the object at `obj` when it is non-null.
 * Returns 8 in that case; otherwise returns `r1_in` unchanged
 * (the original leaves r1 alone when r0 is zero). */
static u32 set_field8_if_present(u32 obj, u32 r1_in) {
    if (obj == 0)
        return r1_in;
    ST32(obj + 8, 8);
    return 8;
}

/* battle_notifySpawnerIfPresent_80E1A86(r0 = object pointer, r1 = value in) -> r1 */
Next battle_notifySpawnerIfPresent_80E1A86(void) {
    R1 = set_field8_if_present(R0, R1);
    RETURN_TO_CALLER();
}

/* ── t4_0x12_80E1A90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpritePaused_result;
/* register form: generated wrapper: object_updateSpritePaused has no typed C interface yet */
static inline call_object_updateSpritePaused_result call_object_updateSpritePaused(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpritePaused);
    return (call_object_updateSpritePaused_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* t4_0x12_80E1A90: 080E1A90-080E1AB4 THUMB, bn6f asm31.s:94457
 *
 * Runs the state handler for the object's current state (table at
 * off_80E1AA8, indexed by the raw CurState byte, not scaled), then runs
 * object_updateSpritePaused on the object.
 *
 * inputs:  r5 (object), r10, lr
 * outputs: r5 r8 r9 r10 r11 r12
 */

/* register form: the handler is a code address read from a table, so it is
 * called with mov lr, pc; bx rN. The handler may change r5, so the object
 * pointer it leaves behind is returned through obj_after. */
static void call_state_handler(u32 handler, u8 cur_state, u32 obj, u32 *obj_after) {
    R0 = cur_state;
    R1 = handler;
    R5 = obj;
    GUEST_CALL_ADDR(handler);
    *obj_after = R5;
}

/* Runs the state handler, then updates the sprite. Returns the object pointer
 * in r5 as the final sprite update leaves it. */
static u32 update_object_for_state(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u8 cur_state = obj->CurState;
    u32 handler = LD32(A_off_80E1AA8 + cur_state);
    u32 obj_after_handler = obj_addr;

    call_state_handler(handler, cur_state, obj_addr, &obj_after_handler);
    return call_object_updateSpritePaused(obj_after_handler).r5;
}

/* Thin adapter: r5 in, r5 out. */
Next t4_0x12_80E1A90(void) {
    R5 = update_object_for_state(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteOnActionEnter_80E1AB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initSpriteOnActionEnter_80E1AB4(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initSpriteOnActionEnter_80E1AB4;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initSpriteOnActionEnter_80E1AB4 call_sprite_load_battleObject_initSpriteOnActionEnter_80E1AB4(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initSpriteOnActionEnter_80E1AB4){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initSpriteOnActionEnter_80E1AB4;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initSpriteOnActionEnter_80E1AB4 call_sprite_loadAnimationData_battleObject_initSpriteOnActionEnter_80E1AB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initSpriteOnActionEnter_80E1AB4){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initSpriteOnActionEnter_80E1AB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initSpriteOnActionEnter_80E1AB4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battleObject_initSpriteOnActionEnter_80E1AB4;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battleObject_initSpriteOnActionEnter_80E1AB4 call_sprite_setPalette_battleObject_initSpriteOnActionEnter_80E1AB4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battleObject_initSpriteOnActionEnter_80E1AB4){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_initSpriteOnActionEnter_80E1AB4;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_initSpriteOnActionEnter_80E1AB4 call_object_getFlip_battleObject_initSpriteOnActionEnter_80E1AB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_initSpriteOnActionEnter_80E1AB4){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result_battleObject_initSpriteOnActionEnter_80E1AB4;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_initSpriteOnActionEnter_80E1AB4 call_sprite_setFlip_battleObject_initSpriteOnActionEnter_80E1AB4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_initSpriteOnActionEnter_80E1AB4){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set up a battle object's sprite: place it, load its sprite and animation data,
 * draw it without a shadow, flag it, start the idle animation (0xE) and palette 0,
 * apply the object's flip, and switch the object to its update state.
 * Returns the object pointer, which the sprite calls may hand back. */
static u32 setup_object_sprite(u32 object) {
    u32 obj = object;

    call_object_setCoordinatesFromPanels_battleObject_initSpriteOnActionEnter_80E1AB4(obj);
    ST16(obj + oBattleObject_Z16, 0);

    obj = call_sprite_load_battleObject_initSpriteOnActionEnter_80E1AB4(0x80, 8, 0xC, obj).r5;
    obj = call_sprite_loadAnimationData_battleObject_initSpriteOnActionEnter_80E1AB4(obj).r5;
    call_sprite_noShadow_battleObject_initSpriteOnActionEnter_80E1AB4(obj);

    ST8(obj + oObjectHeader_Flags, LD8(obj + oObjectHeader_Flags) | 2);

    ST8(obj + oBattleObject_CurAnim, 0xE);
    ST8(obj + oBattleObject_CurAnimCopy, 0xE);
    call_sprite_setAnimation_battleObject_initSpriteOnActionEnter_80E1AB4(0xE, obj);

    obj = call_sprite_loadAnimationData_battleObject_initSpriteOnActionEnter_80E1AB4(obj).r5;
    call_sprite_setPalette_battleObject_initSpriteOnActionEnter_80E1AB4(0, obj);

    call_sprite_setFlip_battleObject_initSpriteOnActionEnter_80E1AB4(call_object_getFlip_battleObject_initSpriteOnActionEnter_80E1AB4(obj).r0, obj);

    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    return obj;
}

/* battleObject_initSpriteOnActionEnter_80E1AB4(r5 = object) -> r5 */
Next battleObject_initSpriteOnActionEnter_80E1AB4(void) {
    R5 = setup_object_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_markDestroyWhenBattleOver_80E1AFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result_battleObject_markDestroyWhenBattleOver_80E1AFA;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battleObject_markDestroyWhenBattleOver_80E1AFA call_battle_isBattleOver_battleObject_markDestroyWhenBattleOver_80E1AFA(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battleObject_markDestroyWhenBattleOver_80E1AFA){ R0, R1, R3 };
}

/* battleObject_markDestroyWhenBattleOver_80E1AFA: if the battle is over, set this object's state to CUR_STATE_DESTROY.
 * The original only tests r0 from battle_isBattleOver, so a nonzero result is enough. */
static void destroy_object_if_battle_over(u32 battle_object) {
    call_battle_isBattleOver_result_battleObject_markDestroyWhenBattleOver_80E1AFA over = call_battle_isBattleOver_battleObject_markDestroyWhenBattleOver_80E1AFA();
    if (over.r0 == 0)
        return;
    ST32(battle_object + oBattleObject_CurStateActionPhaseAndPhaseInitialized,
         CUR_STATE_DESTROY);
}

/* battleObject_markDestroyWhenBattleOver_80E1AFA(r5 = battle object) */
Next battleObject_markDestroyWhenBattleOver_80E1AFA(void) {
    destroy_object_if_battle_over(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_freeAndClearExtraOwner_80E1B0A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_sub_80E1B0A;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_sub_80E1B0A call_object_freeMemory_sub_80E1B0A(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_sub_80E1B0A){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Detach the object from its ExtraVars owner slot, if this object owns it,
 * then free the object's memory. The owner slot is only cleared when it still
 * points at this object. Registers r0-r3 and r5 are left as object_freeMemory leaves them. */
static void clear_extra_owner_and_free(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 extra_vars = LD32(object_addr + oBattleObject_ExtraVars);

    if (LD32(extra_vars) == object_addr)
        ST32(extra_vars, 0);

    call_object_freeMemory_sub_80E1B0A(object_addr);
}

/* battleObject_freeAndClearExtraOwner_80E1B0A: r5 = object. Frees the object. Returns to the caller. */
Next battleObject_freeAndClearExtraOwner_80E1B0A(void) {
    clear_extra_owner_and_free(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelObjectAndLink_80E1B1E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E1B1E;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E1B1E call_object_spawnType4_sub_80E1B1E(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E1B1E){ R3, R4, R5, R6, R7 };
}

/* Spawn a battle object of type 0x12 at a panel position. On success, copy
 * the alliance and direction-flip bits from the source object, store the new
 * object's pointer through the owner pointer, and link the two.
 * Returns sourceObj unchanged (the original restores r5 on every path). */
static u32 spawn_panel_object(u32 panelX, u32 panelY, u32 arg2, u32 arg3, u32 arg4, u32 sourceObj_addr) {
    BattleObject *sourceObj = G(BattleObject, sourceObj_addr);
    call_object_spawnType4_result_sub_80E1B1E spawned = call_object_spawnType4_sub_80E1B1E(0x12, panelY, arg2, arg3, arg4);
    u32 newObj = spawned.r5;

    if (newObj != 0) {
        G(BattleObject, newObj)->PanelX = panelX;
        G(BattleObject, newObj)->PanelY = panelY;
        ST32(newObj + oBattleObject_ExtraVars, spawned.r7);
        ST32(spawned.r7, newObj);
        G(BattleObject, newObj)->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;
    }
    return sourceObj_addr;
}

/* battle_spawnPanelObjectAndLink_80E1B1E(r0 = panelX, r1 = panelY, r2, r3, r4 = spawn args, r5 = source object, r7 = owner pointer)
 * -> r5 unchanged; r3/r4/r6 are left by the spawn call. */
Next battle_spawnPanelObjectAndLink_80E1B1E(void) {
    R5 = spawn_panel_object(R0, R1, R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E1B3C ── */
/* Move the battle object to state 8, doing nothing if there is no object.
 * The word store starting at the current-state field also sets the three bytes after it to 0. */
void set_object_field8_if_valid(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    if (object_addr == 0)
        return;
    ST32(object_addr + oBattleObject_CurState, CUR_STATE_DESTROY);
}

/* sub_80E1B3C(r0 = object) -> (none); clobbers nz and r1 */
Next sub_80E1B3C(void) {
    set_object_field8_if_valid(R0);
    RETURN_TO_CALLER();
}

/* ── t4_0x14_80E1CF8 ── */
/* register form: dispatches a battle-object update through a computed
 * jump-table pointer; the target is resolved from guest memory at runtime,
 * has no typed C interface, and all guest registers pass through it */
static void battle_object_state_dispatch(void) {
    u32 state = LD8(R5 + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E1D0C + state);

    /* Reproduce the register state the callee sees:
     * r0 = state index, r1 = resolved handler pointer (as in bx r1). */
    R0 = state;
    R1 = handler;

    switch (state) {
    case 0:
        GUEST_CALL(battle_initFlyAnimObject);
        break;
    case 4:
        GUEST_CALL(battle_objectFlyAnimUpdateAndDestroy_80E1D54);
        break;
    case 8:
        GUEST_CALL(battle_objectFreeWrapper_80E1D72);
        break;
    }
}

/* t4_0x14_80E1CF8: per-frame battle-object update dispatch via state table.
 * r5 = BattleObject*; reads CurState (offset 8) to pick one of three
 * handlers; all registers pass through the callee. */
Next t4_0x14_80E1CF8(void) {
    battle_object_state_dispatch();
    RETURN_TO_CALLER();
}

/* ── battle_initFlyAnimObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initFlyAnimObject;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initFlyAnimObject call_sprite_load_battle_initFlyAnimObject(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initFlyAnimObject){ R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_initFlyAnimObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_initFlyAnimObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initFlyAnimObject;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initFlyAnimObject call_sprite_loadAnimationData_battle_initFlyAnimObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initFlyAnimObject){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battle_initFlyAnimObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r5; } call_battle_objectFlyAnimUpdateAndDestroy_80E1D54_result;
/* register form: generated wrapper: battle_objectFlyAnimUpdateAndDestroy_80E1D54 has no typed C interface yet */
static inline call_battle_objectFlyAnimUpdateAndDestroy_80E1D54_result call_battle_objectFlyAnimUpdateAndDestroy_80E1D54(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_objectFlyAnimUpdateAndDestroy_80E1D54);
    return (call_battle_objectFlyAnimUpdateAndDestroy_80E1D54_result){ R5 };
}

/* battle_initFlyAnimObject (080E1D18): set up a flying-animation object.
 * Takes the object pointer in r5 and returns it (the r5 left by the last call).
 * Entry point and typed body are split so the adapter stays thin. */
static u32 init_fly_anim_object(u32 obj) {
    /* Mark the object as active (flag bit 1). */
    u32 header_flags = G(ObjectHeader, obj)->Flags;
    G(ObjectHeader, obj)->Flags = header_flags | 2;

    /* Load the sprite and disable its shadow. The loader returns the object pointer in r5. */
    obj = call_sprite_load_battle_initFlyAnimObject(0x80, 0x14, 2, obj).r5;
    call_sprite_noShadow_battle_initFlyAnimObject(obj);

    /* Start animation 1 and remember it as the current animation. */
    G(BattleObject, obj)->CurAnim = 1;
    G(BattleObject, obj)->CurAnimCopy = 1;
    call_sprite_setAnimation_battle_initFlyAnimObject(1, obj);

    /* Load the animation data (may update the object pointer in r5). */
    obj = call_sprite_loadAnimationData_battle_initFlyAnimObject(obj).r5;

    /* Apply the palette selected by Param1. */
    u32 palette = G(BattleObject, obj)->Param1;
    call_sprite_setPalette_battle_initFlyAnimObject(palette, obj);

    /* Give the object its initial Z velocity (2.0 in 16.16 fixed point) and set the update state. */
    G(BattleObject, obj)->ZVelocity = 2u << 16;
    G(BattleObject, obj)->CurState = CUR_STATE_UPDATE;

    /* Run the first fly-anim update, which returns the object pointer. */
    return call_battle_objectFlyAnimUpdateAndDestroy_80E1D54(obj).r5;
}

/* Thin adapter: r5 in, r5 out. Flags are not part of the contract. */
Next battle_initFlyAnimObject(void) {
    R5 = init_fly_anim_object(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectFlyAnimUpdateAndDestroy_80E1D54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_update_result_battle_objectFlyAnimUpdateAndDestroy_80E1D54;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_objectFlyAnimUpdateAndDestroy_80E1D54 call_sprite_update_battle_objectFlyAnimUpdateAndDestroy_80E1D54(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_objectFlyAnimUpdateAndDestroy_80E1D54){ R4, R5 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_battle_objectFlyAnimUpdateAndDestroy_80E1D54;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_battle_objectFlyAnimUpdateAndDestroy_80E1D54 call_sprite_getFrameParameters_battle_objectFlyAnimUpdateAndDestroy_80E1D54(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_battle_objectFlyAnimUpdateAndDestroy_80E1D54){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_objectFlyAnimUpdateAndDestroy_80E1D54: advance a flying object by its Z velocity.
 * Once the current animation frame has bit 0x80 set, switch the object to the destroy state.
 * Returns the object pointer unchanged. */
static u32 battle_object_fly_anim_update_and_destroy(u32 object) {
    /* sprite_update may return a different r5 value, so take the returned one. */
    object = call_sprite_update_battle_objectFlyAnimUpdateAndDestroy_80E1D54(object).r5;

    /* Move the object along Z by its vertical velocity. */
    u32 z = LD32(object + oBattleObject_Z) + LD32(object + oBattleObject_ZVelocity);
    ST32(object + oBattleObject_Z, z);

    /* Destroy the object once the frame flag 0x80 is set. */
    u32 frame_flags = call_sprite_getFrameParameters_battle_objectFlyAnimUpdateAndDestroy_80E1D54(object).r0;
    if (frame_flags & 0x80)
        ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);

    return object;
}

/* battle_objectFlyAnimUpdateAndDestroy_80E1D54(r5 = object) -> r5 */
Next battle_objectFlyAnimUpdateAndDestroy_80E1D54(void) {
    R5 = battle_object_fly_anim_update_and_destroy(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectFreeWrapper_80E1D72 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* object_freeMemory leaves four scratch values (a..d) that the symbols database does not name yet. */
typedef struct { u32 leftover_a, leftover_b, leftover_c, leftover_d, object; bool z, n, c, v; } call_object_freeMemory_result_battle_objectFreeWrapper_80E1D72;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battle_objectFreeWrapper_80E1D72 call_object_freeMemory_battle_objectFreeWrapper_80E1D72(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battle_objectFreeWrapper_80E1D72){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Forwards the object pointer to object_freeMemory and returns the object pointer it leaves behind.
 * The original's saved return address is restored by RETURN_TO_CALLER(), so nothing else is needed here. */
static u32 free_object_memory_forward(u32 object) {
    return call_object_freeMemory_battle_objectFreeWrapper_80E1D72(object).object;
}

/* battle_objectFreeWrapper_80E1D72(r5 = object) -> r5 */
Next battle_objectFreeWrapper_80E1D72(void) {
    R5 = free_object_memory_forward(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E1D7A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E1D7A;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E1D7A call_object_spawnType4_sub_80E1D7A(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E1D7A){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Spawns an object of type 4 with the fixed parameter 0x14. The callee's results
 * (r1-r7) and flags are left in the guest registers by the wrapper call. */
static void spawn_type4_object(u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    call_object_spawnType4_sub_80E1D7A(0x14, arg1, arg2, arg3, arg4);
}

/* sub_80E1D7A: spawn a type-4 object, then restore the caller's r5 and return address. */
Next sub_80E1D7A(void) {
    u32 caller_lr = LR;   /* the callee's bl overwrites LR */
    u32 caller_r5 = R5;   /* the original restores r5 from the stack */
    spawn_type4_object(R1, R2, R3, R4);
    R5 = caller_r5;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── t4_0x15_80E1D88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpritePaused_result_t4_0x15_80E1D88;
/* register form: generated wrapper: object_updateSpritePaused has no typed C interface yet */
static inline call_object_updateSpritePaused_result_t4_0x15_80E1D88 call_object_updateSpritePaused_t4_0x15_80E1D88(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpritePaused);
    return (call_object_updateSpritePaused_result_t4_0x15_80E1D88){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run one state handler through its code address. The handler receives the
 * state offset in r0 and its own address in r1, as the original leaves them. */
static void run_panel_object_state(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of this object: run the handler for its current state
 * (spawn, destroy itself if the battle is over, or free), then update its sprite. */
static void update_panel_object(u32 object) {
    /* CurState is already a byte offset into the handler table (0, 4, 8) */
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E1DA0 + state);

    run_panel_object_state(state, handler);

    /* The result registers and flags are those the sprite update leaves behind */
    call_object_updateSpritePaused_t4_0x15_80E1D88(object);
}

/* t4_0x15_80E1D88(r5 = object) */
Next t4_0x15_80E1D88(void) {
    update_panel_object(R5);
    RETURN_TO_CALLER();
}

/* ── spawn_panelObjectRowOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_spawn_panelObjectRowOffset(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r4, r5; } call_sprite_load_result_spawn_panelObjectRowOffset;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_spawn_panelObjectRowOffset call_sprite_load_spawn_panelObjectRowOffset(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_spawn_panelObjectRowOffset){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_spawn_panelObjectRowOffset;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_spawn_panelObjectRowOffset call_sprite_loadAnimationData_spawn_panelObjectRowOffset(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_spawn_panelObjectRowOffset){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_spawn_panelObjectRowOffset(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_spawn_panelObjectRowOffset(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_spawn_panelObjectRowOffset;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_spawn_panelObjectRowOffset call_sprite_setPalette_spawn_panelObjectRowOffset(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_spawn_panelObjectRowOffset){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PANEL_OBJECT_UNSHIFTED_ROW   3
#define PANEL_OBJECT_ROW_OFFSET      0x30
#define PANEL_OBJECT_SPRITE_FLAGS    0x80
#define PANEL_OBJECT_SPRITE_CATEGORY 0x10
#define PANEL_OBJECT_SPRITE_INDEX    0x13
#define PANEL_OBJECT_ANIM            2

/* Initialise a panel object: place it on its panel (shifted in Y and Z unless
 * it is on row 3), load and start its sprite, then move to the update state.
 * Returns the new state word. */
static u32 init_panel_object(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    call_object_setCoordinatesFromPanels_spawn_panelObjectRowOffset(object_addr);
    object->Z16 = 0;

    if (object->PanelY != PANEL_OBJECT_UNSHIFTED_ROW) {
        object->Y16 = object->Y16 + PANEL_OBJECT_ROW_OFFSET;
        object->Z16 = object->Z16 + PANEL_OBJECT_ROW_OFFSET;
    }

    call_sprite_load_spawn_panelObjectRowOffset(PANEL_OBJECT_SPRITE_FLAGS, PANEL_OBJECT_SPRITE_CATEGORY,
                     PANEL_OBJECT_SPRITE_INDEX, object_addr);
    call_sprite_loadAnimationData_spawn_panelObjectRowOffset(object_addr);
    call_sprite_noShadow_spawn_panelObjectRowOffset(object_addr);

    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;
    object->CurAnim = PANEL_OBJECT_ANIM;
    object->CurAnimCopy = PANEL_OBJECT_ANIM;
    call_sprite_setAnimation_spawn_panelObjectRowOffset(PANEL_OBJECT_ANIM, object_addr);
    call_sprite_loadAnimationData_spawn_panelObjectRowOffset(object_addr);
    call_sprite_setPalette_spawn_panelObjectRowOffset(0, object_addr);

    /* Also resets the action, phase and phase-initialized bytes. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return CUR_STATE_UPDATE;
}

/* spawn_panelObjectRowOffset(r5 = battle object) -> r0, N/Z of the state value;
 * C/V and the other registers are as the callees leave them. */
Next spawn_panelObjectRowOffset(void) {
    R0 = init_panel_object(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_destroySelfIfBattleOver ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result_battle_destroySelfIfBattleOver;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battle_destroySelfIfBattleOver call_battle_isBattleOver_battle_destroySelfIfBattleOver(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battle_destroySelfIfBattleOver){ R0, R1, R3 };
}

/* Once the battle has ended, send this battle object to its destroy state.
 * The write covers the state, action, phase and phase-initialized bytes at once,
 * so the destroy state starts from its first step.
 * Returns CUR_STATE_DESTROY if it did so, else 0 (battle still running). */
static u32 destroy_self_if_battle_over(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 battle_over = call_battle_isBattleOver_battle_destroySelfIfBattleOver().r0;

    if (battle_over == 0)
        return battle_over;

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return CUR_STATE_DESTROY;
}

/* battle_destroySelfIfBattleOver(r5 = battle object) -> r0, N/Z of r0 */
Next battle_destroySelfIfBattleOver(void) {
    R0 = destroy_self_if_battle_over(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_freeClearingOwnerRef ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_object_freeClearingOwnerRef;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_object_freeClearingOwnerRef call_object_freeMemory_object_freeClearingOwnerRef(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_object_freeClearingOwnerRef){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free a battle object. First, if the owner's reference slot (pointed to by the
 * object's ExtraVars) still points at this object, clear it so that the owner
 * does not keep a dangling reference. */
static void free_object_clearing_owner_ref(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 owner_ref_slot = LD32(object_addr + oBattleObject_ExtraVars);

    /* The slot may already refer to a different object; leave it alone then. */
    if (LD32(owner_ref_slot) == object_addr)
        ST32(owner_ref_slot, 0);

    /* The result registers and flags are the ones object_freeMemory leaves. */
    call_object_freeMemory_object_freeClearingOwnerRef(object_addr);
}

/* object_freeClearingOwnerRef(r5 = object) */
Next object_freeClearingOwnerRef(void) {
    free_object_clearing_owner_ref(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAtPanelPosition_80E1E20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E1E20;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E1E20 call_object_spawnType4_sub_80E1E20(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E1E20){ R3, R4, R5, R6, R7 };
}

#define SPAWN_TYPE4_INDEX 0x15

/* Spawn type 4 object #0x15 on panel (panelX, panelY) for the parent object.
 * The new object remembers the slot (taken from r7) that points back to it, and
 * inherits the parent's alliance and facing. Nothing more happens if the spawn fails.
 * panelX also serves as nothing else: the spawner receives panelY, arg2..arg4 unchanged. */
static void spawn_linked_panel_object_sub_80E1E20(u32 panelX, u32 panelY, u32 arg2, u32 arg3, u32 arg4,
                                      u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E1E20 spawned =
        call_object_spawnType4_sub_80E1E20(SPAWN_TYPE4_INDEX, panelY, arg2, arg3, arg4);
    u32 object = spawned.r5;
    u32 ownerSlot = spawned.r7;

    if (object == 0)
        return;

    G(BattleObject, object)->PanelX = panelX;
    G(BattleObject, object)->PanelY = panelY;
    ST32(object + oBattleObject_ExtraVars, ownerSlot);
    ST32(ownerSlot, object);
    G(BattleObject, object)->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
}

/* battleObject_spawnAtPanelPosition_80E1E20(r0 = panel X, r1 = panel Y, r2-r4 = spawn arguments, r5 = parent object,
 * r7 = owner slot) -> r2 = panel Y, r5 = parent object; r4 and r6 as the spawner leaves them */
Next battleObject_spawnAtPanelPosition_80E1E20(void) {
    u32 panelY = R1;
    u32 parent = R5;
    spawn_linked_panel_object_sub_80E1E20(R0, panelY, R2, R3, R4, parent);
    R2 = panelY;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_setStateFieldIfValid_80E1E3E ── */
/* State value written to the object's state word. Teardown is state 8 (likely). */
#define OBJECT_STATE_WORD_VALUE  8

/* Set the state word of an object, if there is one. The word also holds the
 * sub-state bytes, which this write clears.
 * Returns the value stored, or prior_value unchanged when the object is null. */
static u32 set_object_state_if_present(BattleObject *object, u32 prior_value) {
    if (object == NULL)
        return prior_value;
    object->CurStateActionPhaseAndPhaseInitialized = OBJECT_STATE_WORD_VALUE;
    return OBJECT_STATE_WORD_VALUE;
}

/* battleObject_setStateFieldIfValid_80E1E3E(r0 = object or null) -> r1 */
Next battleObject_setStateFieldIfValid_80E1E3E(void) {
    R1 = set_object_state_if_present(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── t4_0x1a_80E21D8 ── */
/* Call a state handler through its code address. r0 holds the state's table offset, as in the
 * original; r2 and r5 (the object) pass through to the handler untouched. */
static void call_state_handler_t4_0x1a_80E21D8(u32 handler, u32 stateOffset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stateOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of a battle object of type 0x1A: run the handler for its current state
 * (reset timers and enter update, update, or free the object). */
static void update_object_by_state(u32 object) {
    u32 stateOffset = LD8(object + oBattleObject_CurState);  /* already a word offset: 0, 4, 8 */
    u32 handler = LD32(A_off_80E21EC + stateOffset);

    call_state_handler_t4_0x1a_80E21D8(handler, stateOffset);
}

/* t4_0x1a_80E21D8(r5 = battle object) */
Next t4_0x1a_80E21D8(void) {
    update_object_by_state(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectResetTimersToUpdateState ── */
/* Reset a battle object's timers and put it into the update state:
 * Timer = 1, Timer2 = Param2. The word store also clears the action,
 * phase and phase-initialized bytes. */
static void reset_timers_to_update_state(BattleObject *object) {
    object->Timer = 1;
    object->Timer2 = object->Param2;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_objectResetTimersToUpdateState(r5 = battle object) */
Next battle_objectResetTimersToUpdateState(void) {
    reset_timers_to_update_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80E2208 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_sub_80E2208;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_sub_80E2208 call_battle_isBattleOver_sub_80E2208(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_sub_80E2208){ R0, R3 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_sub_80E2208;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_sub_80E2208 call_battle_isTimeStop_sub_80E2208(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_sub_80E2208){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5; } call_sub_80E2388_result;
/* register form: generated wrapper: battleObject_spawnType1BChild_80E2388 has no typed C interface yet */
static inline call_sub_80E2388_result call_sub_80E2388(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_spawnType1BChild_80E2388);
    return (call_sub_80E2388_result){ R5 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_sub_80E2208;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_sub_80E2208 call_object_freeMemory_sub_80E2208(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_sub_80E2208){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* CurAction value the related object must stay in for this object to keep running */
#define PARENT_ACTION_ACTIVE 0xC
/* frames between two calls of battleObject_spawnType1BChild_80E2388 */
#define SPAWN_INTERVAL 0xA

/* Timed emitter object tied to a related object. While that object stays in its
 * action and the lifetime (Timer2) lasts, calls battleObject_spawnType1BChild_80E2388 each time the interval
 * (Timer) runs out. Otherwise frees itself. Does nothing during time stop.
 * r2 is only passed through to battleObject_spawnType1BChild_80E2388. Returns r5 as the callees leave it. */
static u32 update_timed_emitter(u32 obj, u32 r2) {
    call_battle_isBattleOver_result_sub_80E2208 battle = call_battle_isBattleOver_sub_80E2208();
    if (battle.r0 != 0)
        return call_object_freeMemory_sub_80E2208(obj).r5;

    BattleObject *parent = G(BattleObject, G(BattleObject, obj)->RelatedObject1Ptr);
    if (parent->CurAction != PARENT_ACTION_ACTIVE)
        return call_object_freeMemory_sub_80E2208(obj).r5;

    call_battle_isTimeStop_result_sub_80E2208 time_stop = call_battle_isTimeStop_sub_80E2208();
    if (!time_stop.z)
        return obj;

    /* lifetime countdown */
    s32 lifetime = G(BattleObject, obj)->Timer2 - 1;
    G(BattleObject, obj)->Timer2 = lifetime;
    if (lifetime <= 0)
        return call_object_freeMemory_sub_80E2208(obj).r5;

    /* interval countdown */
    s32 delay = G(BattleObject, obj)->Timer - 1;
    G(BattleObject, obj)->Timer = delay;
    if (delay >= 0)
        return obj;

    u32 param = G(BattleObject, obj)->Param1;
    obj = call_sub_80E2388(time_stop.r1, r2, battle.r3, param, obj).r5;
    G(BattleObject, obj)->Timer = SPAWN_INTERVAL;
    return obj;
}

/* sub_80E2208(r2, r5 = battle object) -> r5 */
Next sub_80E2208(void) {
    u32 saved_r4 = R4;   /* the call to battleObject_spawnType1BChild_80E2388 uses r4; the caller's value is kept */
    R5 = update_timed_emitter(R5, R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedType1A_80E2244 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E2244;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E2244 call_object_spawnType4_sub_80E2244(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E2244){ R3, R4, R5, R6, R7 };
}

/* Type-4 object index spawned by this function */
#define SPAWNED_OBJECT_INDEX 0x1A

/* Spawn a type-4 object at (x, y, z) belonging to `parent`: it remembers its
 * parent and takes on the parent's alliance and facing direction.
 * Does nothing more if no object slot is free. Returns `parent`, which the
 * caller keeps in r5 (the spawn call leaves the new object there). */
static u32 spawn_child_effect(u32 x, u32 y, u32 z, u32 params, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    u32 child = call_object_spawnType4_sub_80E2244(SPAWNED_OBJECT_INDEX, x, y, z, params).r5;

    if (child != 0) {
        G(BattleObject, child)->RelatedObject1Ptr = parent_addr;
        G(BattleObject, child)->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    }
    return parent_addr;
}

/* battleObject_spawnLinkedType1A_80E2244(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent object) */
Next battleObject_spawnLinkedType1A_80E2244(void) {
    R5 = spawn_child_effect(R1, R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x1b_80E225C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpritePaused_result_t4_0x1b_80E225C;
/* register form: generated wrapper: object_updateSpritePaused has no typed C interface yet */
static inline call_object_updateSpritePaused_result_t4_0x1b_80E225C call_object_updateSpritePaused_t4_0x1b_80E225C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpritePaused);
    return (call_object_updateSpritePaused_result_t4_0x1b_80E225C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Call one of the object's state handlers; r5 already points at the object. */
static void call_state_handler_t4_0x1b_80E225C(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of the object: run the handler for its current state
 * (init sweep obstacle / tick movement lifetime / free), then update its sprite. */
static void update_sweep_obstacle(u32 obj) {
    /* CurState is a byte offset into the table of handler pointers */
    u32 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E2274 + state);

    call_state_handler_t4_0x1b_80E225C(state, handler);
    call_object_updateSpritePaused_t4_0x1b_80E225C(obj);
}

/* t4_0x1b_80E225C(r5 = battle object) */
Next t4_0x1b_80E225C(void) {
    update_sweep_obstacle(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initSweepObstacle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battle_initSweepObstacle(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r0, r3, r7; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R3, R7 };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_battle_initSweepObstacle;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battle_initSweepObstacle call_object_setPanelsFromCoordinates_battle_initSweepObstacle(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battle_initSweepObstacle){ R5, R6 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initSweepObstacle;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initSweepObstacle call_sprite_load_battle_initSweepObstacle(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initSweepObstacle){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initSweepObstacle;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initSweepObstacle call_sprite_loadAnimationData_battle_initSweepObstacle(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initSweepObstacle){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_initSweepObstacle(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_initSweepObstacle(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battle_initSweepObstacle(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Param1 values 0-1 are the sweepers that get a random Y offset; 2 and up get a random X offset. */
#define FIRST_X_OFFSET_VARIANT 2

/* BIOS Div (svc 6): returns the remainder of num / den. */
static u32 bios_div_remainder(u32 num, u32 den) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = num;
    R1 = den;
    swi_call(6);
    return R1;
}

/* Set up a sweeping obstacle: pick its start position, velocity, lifetime and sprite
 * from its variant (Param1), then move it to the update state. */
static void init_sweep_obstacle(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Starting panel for this variant (X, Y byte pairs). */
    u32 start_panel = A_byte_80E233C + (u32)obj->Param1 * 2;
    u32 panel_x = LD8(start_panel);
    u32 panel_y = LD8(start_panel + 1);
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    call_object_setCoordinatesFromPanels_battle_initSweepObstacle(obj_addr);
    obj->Z16 = 0x28;

    /* Randomly shift the start position along one axis. */
    u32 random = call_GetPositiveSignedRNG().r0;
    if ((u32)obj->Param1 < FIRST_X_OFFSET_VARIANT) {
        u32 offset = bios_div_remainder(random, 0x48);
        obj->Y16 = (u32)obj->Y16 + offset;
    } else {
        u32 offset = bios_div_remainder(random, 0xF0);
        obj->X16 = (u32)obj->X16 + offset;
    }
    call_object_setPanelsFromCoordinates_battle_initSweepObstacle(obj_addr);

    /* Random speed, applied along the variant's direction (signed X, Y byte pairs). */
    u32 speed = (4 << 16) + (call_GetPositiveSignedRNG().r0 & 0x3FFFF);
    u32 direction = A_byte_80E2348 + (u32)obj->Param1 * 2;
    s32 direction_x = LDS8(direction);
    s32 direction_y = LDS8(direction + 1);
    obj->XVelocity = direction_x * speed;
    obj->YVelocity = direction_y * speed;

    u32 lifetime = (u32)obj->Param1 < FIRST_X_OFFSET_VARIANT ? 0x46 : 0x1E;
    obj->Timer = lifetime;

    /* Load the sprite, without a shadow. */
    call_sprite_load_battle_initSweepObstacle(0x80, 8, 0xC, obj_addr);
    call_sprite_loadAnimationData_battle_initSweepObstacle(obj_addr);
    call_sprite_noShadow_battle_initSweepObstacle(obj_addr);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    u32 anim = (u32)obj->Param1 < FIRST_X_OFFSET_VARIANT ? 0xF : 0x10;
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    call_sprite_setAnimation_battle_initSweepObstacle(anim, obj_addr);
    call_sprite_loadAnimationData_battle_initSweepObstacle(obj_addr);
    call_sprite_setPalette_battle_initSweepObstacle(0, obj_addr);
    call_sprite_setFlip(LD8(A_dword_80E2354 + (u32)obj->Param1), obj_addr);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initSweepObstacle(r5 = battle object) */
Next battle_initSweepObstacle(void) {
    init_sweep_obstacle(R5);
    RETURN_TO_CALLER();
}

/* ── object_tickMoveLifetime ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_object_tickMoveLifetime;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_object_tickMoveLifetime call_battle_isBattleOver_object_tickMoveLifetime(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_object_tickMoveLifetime){ R0, R3 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_object_tickMoveLifetime;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_object_tickMoveLifetime call_battle_isTimeStop_object_tickMoveLifetime(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_object_tickMoveLifetime){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_object_tickMoveLifetime;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_object_tickMoveLifetime call_object_freeMemory_object_tickMoveLifetime(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_object_tickMoveLifetime){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance a short-lived battle object by one frame: count down its timer and drift it by
 * its X/Y velocity. The object is freed once the timer runs out or the battle is over.
 * It stays frozen during a time stop. */
static void tick_move_lifetime(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    if (call_battle_isBattleOver_object_tickMoveLifetime().r0 != 0) {
        call_object_freeMemory_object_tickMoveLifetime(object_addr);
        return;
    }

    if (!call_battle_isTimeStop_object_tickMoveLifetime().z)          /* Z clear while time is stopped */
        return;

    s32 time_left = object->Timer - 1;
    object->Timer = time_left;
    if (time_left <= 0) {
        call_object_freeMemory_object_tickMoveLifetime(object_addr);
        return;
    }

    ST32(object_addr + oBattleObject_X,
         object->XVelocity + LD32(object_addr + oBattleObject_X));
    ST32(object_addr + oBattleObject_Y,
         object->YVelocity + LD32(object_addr + oBattleObject_Y));
}

/* object_tickMoveLifetime(r5 = battle object) */
Next object_tickMoveLifetime(void) {
    tick_move_lifetime(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType1BChild_80E2388 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7; } call_object_spawnType4_result_sub_80E2388;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E2388 call_object_spawnType4_sub_80E2388(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E2388){ R1, R2, R3, R5, R6, R7 };
}

/* Type-4 object spawned by this routine */
enum { SPAWNED_TYPE4_ID = 0x1B };

/* Spawn type-4 object 0x1B at (x, y, z) and give it the parent's alliance and
 * facing direction. Nothing is copied if the spawn fails.
 * Returns the parent pointer, so that r5 still holds it afterwards. */
static u32 spawn_type4_for_parent_sub_80E2388(u32 x, u32 y, u32 z, u32 params, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    u32 child = call_object_spawnType4_sub_80E2388(SPAWNED_TYPE4_ID, x, y, z, params).r5;

    if (child != 0) {
        u16 allianceAndFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, child)->AllianceAndDirectionFlip = allianceAndFlip;
    }
    return parent_addr;
}

/* battleObject_spawnType1BChild_80E2388(r1 = x, r2 = y, r3 = z, r4 = spawn params, r5 = parent object) -> r5 */
Next battleObject_spawnType1BChild_80E2388(void) {
    R5 = spawn_type4_for_parent_sub_80E2388(R1, R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x1c_80E23A4 ── */
/* Time-freeze attack object: run the handler for its current state
 * (time-freeze begin, the attack itself, time-freeze end). */

/* Calls a state handler through its code address, passing the state in r0
 * and the handler address in r1, as the original dispatch does. */
static void call_state_handler_t4_0x1c_80E23A4(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

static void update_time_freeze_object(u32 object) {
    /* CurState is a byte offset into the handler table (0, 4, 8). */
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E23B8 + state);

    call_state_handler_t4_0x1c_80E23A4(state, handler);
}

/* t4_0x1c_80E23A4(r5 = battle object) */
Next t4_0x1c_80E23A4(void) {
    update_time_freeze_object(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezeState_80E23C4 ── */
/* Call one step handler through its code address. The handlers get their
 * object in r5, which is left as the caller set it; r0 and r1 hold the table
 * offset and handler address, as in the original dispatch. */
static void call_dim_screen_handler(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the screen-dimming sequence for a battle object:
 * dim the screen, draw the chip name, set the haze cover graphics, or undim.
 * CurAction is a byte offset into the handler table (a multiple of 4). */
static void run_dim_screen_action(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 action = obj->CurAction;
    u32 handler = LD32(A_off_80E23D8 + action);

    call_dim_screen_handler(action, handler);
}

/* battleObject_dispatchTimeFreezeState_80E23C4(r5 = battle object) */
Next battleObject_dispatchTimeFreezeState_80E23C4(void) {
    run_dim_screen_action(R5);
    RETURN_TO_CALLER();
}

/* ── object_setHazeCoverGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_setEnemyCountFromNaviStats_801DF8C has no typed C interface yet */
static inline void call_battle_setEnemyCountFromNaviStats_801DF8C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setEnemyCountFromNaviStats_801DF8C);
}

typedef struct { u32 r0; bool c, v; } call_getEntryPtr_2036120_1D0_802E070_result;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result call_getEntryPtr_2036120_1D0_802E070(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r4; bool c, v; } call_battle_testFlag0x40_800A8F8_result;
/* register form: generated wrapper: battle_testFlag0x40_800A8F8 has no typed C interface yet */
static inline call_battle_testFlag0x40_800A8F8_result call_battle_testFlag0x40_800A8F8(void) {
    GUEST_CALL(battle_testFlag0x40_800A8F8);
    return (call_battle_testFlag0x40_800A8F8_result){ R0, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r3, r4, r5, r6, r7; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_battle_networkInvert_result_object_setHazeCoverGfx;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_object_setHazeCoverGfx call_battle_networkInvert_object_setHazeCoverGfx(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_object_setHazeCoverGfx){ R0, R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_sprite_queueHpGaugeEntry_result;
/* register form: generated wrapper: sprite_queueHpGaugeEntry has no typed C interface yet */
static inline call_sprite_queueHpGaugeEntry_result call_sprite_queueHpGaugeEntry(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_queueHpGaugeEntry);
    return (call_sprite_queueHpGaugeEntry_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* Offsets in the per-side entry returned by getEntryPtr_2036120_1D0_802E070. */
#define HAZE_ENTRY_FIELD_3A 0x3A
#define HAZE_ENTRY_FIELD_3C 0x3C

#define HAZE_OWN_SIDE_VALUE   0x1E0
#define HAZE_OTHER_SIDE_VALUE 0x438
#define HAZE_DURATION         0x46
#define HAZE_PHASE_STARTED    4
#define HAZE_NEXT_ACTION      0xC
#define HAZE_EFFECT_FLAG      8     /* bit of GetBattleEffects */

/* Store the value in one of the entry's two halfwords (chosen by Param1) and clear the other. */
static void set_haze_entry(u32 entry, u32 value, u32 param1) {
    if (param1 == 0) {
        ST16(entry + HAZE_ENTRY_FIELD_3C, value);
        ST16(entry + HAZE_ENTRY_FIELD_3A, 0);
    } else {
        ST16(entry + HAZE_ENTRY_FIELD_3A, value);
        ST16(entry + HAZE_ENTRY_FIELD_3C, 0);
    }
}

/* Queue the graphics transfer described by a {source, destination, size} table. */
static void queue_haze_gfx(u32 table) {
    u32 source = LD32(table);
    u32 dest = LD32(table + 4);
    u32 size = LD32(table + 8);

    call_QueueEightWordAlignedGFXTransfer(source, dest, size);
}

/* First frame: set up the side entries, load the haze graphics and start the timer. */
static void start_haze_cover(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 enemy_count_arg = obj->Param1 != 0 ? 0x40 : 0x10;
    u32 entry;

    call_battle_setEnemyCountFromNaviStats_801DF8C(enemy_count_arg);

    entry = call_getEntryPtr_2036120_1D0_802E070(obj->Alliance).r0;
    set_haze_entry(entry, HAZE_OWN_SIDE_VALUE, obj->Param1);

    /* The opposing side's entry is set too when flag 0x40 is on without the haze effect bit. */
    if (call_battle_testFlag0x40_800A8F8().r0 != 0
            && !(call_GetBattleEffects() & HAZE_EFFECT_FLAG)) {
        u32 other_side = obj->Alliance ^ 1;

        entry = call_getEntryPtr_2036120_1D0_802E070(other_side).r0;
        set_haze_entry(entry, HAZE_OTHER_SIDE_VALUE, obj->Param1);
    }

    queue_haze_gfx(A_off_80E24A0);
    queue_haze_gfx(A_off_80E24AC);

    obj->Timer = HAZE_DURATION;
    obj->PhaseInitialized = HAZE_PHASE_STARTED;
}

/* The HP gauge is hidden only when flag 0x40 and the effect bit are set
 * and battle_networkInvert is nonzero for the object's side. */
static bool haze_hides_hp_gauge(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    if (call_battle_testFlag0x40_800A8F8().r0 == 0)
        return false;
    if (!(call_GetBattleEffects() & HAZE_EFFECT_FLAG))
        return false;
    return call_battle_networkInvert_object_setHazeCoverGfx(obj->Alliance).r0 != 0;
}

/* Per-frame update of the haze cover object; moves to the next action once the timer runs out. */
static void update_haze_cover(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 timer;

    if (obj->PhaseInitialized == 0)
        start_haze_cover(obj_addr);

    if (!haze_hides_hp_gauge(obj_addr))
        call_sprite_queueHpGaugeEntry(0x78, 0xC);

    timer = obj->Timer;
    obj->Timer = timer - 1;
    if (timer == 0) {
        obj->CurAction = HAZE_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* object_setHazeCoverGfx(r5 = battle object) */
Next object_setHazeCoverGfx(void) {
    update_haze_cover(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E24B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E24B8;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E24B8 call_object_spawnType4_sub_80E24B8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E24B8){ R4, R5, R6, R7 };
}

#define EFFECT_80E24B8_ID 0x1C

/* Spawn type-4 object 0x1C on a panel with a given element, owned by `parent`
 * (inherits its alliance) and carrying the given damage and chip ID.
 * spawnArg1..4 are what the spawner receives in r1..r4.
 * Returns the new object, or 0 if none could be spawned. */
static u32 spawn_attached_object(u32 panelX, u32 panelY, u32 element, u32 parent_addr,
                                 u32 damage, u32 chipId,
                                 u32 spawnArg1, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4) {
    BattleObject *parent = G(BattleObject, parent_addr);
    u32 object = call_object_spawnType4_sub_80E24B8(EFFECT_80E24B8_ID, spawnArg1, spawnArg2,
                                        spawnArg3, spawnArg4).r5;

    if (object != 0) {
        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;
        G(BattleObject, object)->Alliance = parent->Alliance;
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;
        ST32(object + oBattleObject_ChipID, chipId);
    }
    return object;
}

/* sub_80E24B8(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object or 0, r3 = element */
Next sub_80E24B8(void) {
    u32 element = R2, parent = R5;
    R0 = spawn_attached_object(R0, R1, element, parent, R6, R7, R1, element, R3, R4);
    R3 = element;
    R5 = parent;   /* the spawner leaves the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── t4_0x1d_80E24E4 ── */
/* Make the one indirect call to a state handler. The handler receives the state
 * offset in r0 and its own address in r1, as the original's table lookup leaves them. */
static void call_state_handler_t4_0x1d_80E24E4(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Time-freeze attack object update: run the handler for the object's current state
 * (time-freeze begin, the attack itself, time-freeze end).
 * CurState is a byte offset into the table of handler pointers.
 * All registers and flags are left as the handler leaves them. */
static void update_timefreeze_object(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);

    call_state_handler_t4_0x1d_80E24E4(state, LD32(A_off_80E24F8 + state));
}

/* t4_0x1d_80E24E4(r5 = battle object) */
Next t4_0x1d_80E24E4(void) {
    update_timefreeze_object(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E2504 ── */
/* Call one step handler with the registers the original leaves for it:
 * r0 = action offset, r1 = handler address (r5 still points to the object). */
static void call_dim_step_handler(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the screen-dimming chip name sequence.
 * CurAction is a byte offset into the handler table:
 *   0x0 object_dimScreen, 0x4 object_drawChipName,
 *   0x8 battleObject_reserveAndReleasePanel_80E2528,      0xC object_undimScreen */
static void run_dim_screen_step(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 action = obj->CurAction;
    u32 handler = LD32(A_off_80E2518 + action);

    call_dim_step_handler(action, handler);
}

/* sub_80E2504(r5 = battle object); results are whatever the step handler leaves */
Next sub_80E2504(void) {
    run_dim_screen_step(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_reserveAndReleasePanel_80E2528 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_reservePanel_result_sub_80E2528;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_80E2528 call_object_reservePanel_sub_80E2528(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_80E2528){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; bool c, v; } call_battle_spawnType30Linked_result;
/* register form: generated wrapper: battle_spawnType30Linked has no typed C interface yet */
static inline call_battle_spawnType30Linked_result call_battle_spawnType30Linked(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnType30Linked);
    return (call_battle_spawnType30Linked_result){ R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_removePanelReserve_result_sub_80E2528;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_80E2528 call_object_removePanelReserve_sub_80E2528(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_80E2528){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reserve the related object's panel and spawn a linked type 30 object on it (first call only).
 * Once the byte at Param2 is zero, drop the reservation and move the object to action 0xC.
 * Returns Param2 if the object is still waiting, otherwise 0. */
static u32 hold_panel_until_released(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    if (object->PhaseInitialized == 0) {
        u32 target = object->RelatedObject1Ptr;
        call_object_reservePanel_result_sub_80E2528 reserved = call_object_reservePanel_sub_80E2528(
            G(BattleObject, target)->PanelX, G(BattleObject, target)->PanelY, object_addr);

        /* Param2 is the "still holding the panel" flag; the spawned object gets its address. */
        u32 holdFlagAddr = object_addr + oBattleObject_Param2;
        ST8(holdFlagAddr, 1);
        call_battle_spawnType30Linked(reserved.r1, reserved.r2, holdFlagAddr,
                                      object->Param1, object_addr);

        object->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    }

    u32 holding = object->Param2;
    if (holding != 0)
        return holding;

    u32 target = object->RelatedObject1Ptr;
    call_object_removePanelReserve_sub_80E2528(
        G(BattleObject, target)->PanelX, G(BattleObject, target)->PanelY, object_addr);

    object->CurAction = CUR_ACTION_WAIT_TIMER;
    object->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

/* battleObject_reserveAndReleasePanel_80E2528(r5 = battle object) -> r0, N/Z from r0.
 * r1-r3, r6, r7, C and V are whatever the callees left; r4 is preserved. */
Next battleObject_reserveAndReleasePanel_80E2528(void) {
    u32 savedR4 = R4;
    R0 = hold_panel_until_released(R5);
    R4 = savedR4;   /* the spawn call takes Param1 in r4 */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80E2566 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E2566;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E2566 call_object_spawnType4_sub_80E2566(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E2566){ R4, R5, R6, R7 };
}

#define SPAWN_TYPE4_ID_80E2566 0x1D

/* Register values left behind by the spawn: the new object plus what the caller gets back. */
typedef struct {
    u32 object;   /* r0: spawned object, 0 if none was free */
    u32 r1;       /* r1: parent's alliance if spawned, else panelX */
    u32 panelY;   /* r2 */
    u32 element;  /* r3 */
    u32 parent;   /* r5: the caller's object, restored */
} Spawn80E2566Result;

/* Spawn type-4 object #0x1D on a panel, as a child of `parent`, inheriting its alliance. */
static Spawn80E2566Result spawn_child_effect_80E2566(u32 panelX, u32 panelY, u32 element,
                                                     u32 spawnArg3, u32 spawnArg4, u32 parent_addr,
                                                     u32 damage, u32 chipId) {
    BattleObject *parent = G(BattleObject, parent_addr);
    Spawn80E2566Result result;
    u32 object = call_object_spawnType4_sub_80E2566(SPAWN_TYPE4_ID_80E2566, panelY, element,
                                        spawnArg3, spawnArg4).r5;

    result.object = object;
    result.r1 = panelX;
    result.panelY = panelY;
    result.element = element;
    result.parent = parent_addr;

    if (object != 0) {
        u32 alliance;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        alliance = parent->Alliance;
        G(BattleObject, object)->Alliance = alliance;
        result.r1 = alliance;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;
        ST32(object + oBattleObject_ChipID, chipId);
    }
    return result;
}

/* sub_80E2566(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 *             r5 = parent object, r6 = damage, r7 = chip ID) -> r0 = new object, Z if none */
Next sub_80E2566(void) {
    Spawn80E2566Result result = spawn_child_effect_80E2566(R0, R1, R2, R3, R4, R5, R6, R7);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0);   /* flags of `mov r0, r5` (adds r0, r5, #0) */
    RETURN_TO_CALLER();
}

/* ── t4_0x1e_80E25D0 ── */
/* Call a state handler through its code address. The original leaves the state
 * in r0 and the handler address in r1 on entry to it; r5 is the battle object. */
static void call_state_handler_t4_0x1e_80E25D0(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of object type 4 #0x1E: run the handler for its current
 * state. CurState is a byte offset into the table (0, 4 or 8):
 *   0: battleObject_initPanelTrail_80E25F0, 4: battle_panelTrailStepUpdate, 8: battleObject_clearRelatedFlagsAndFree_80E268C */
static void update_by_state(u32 obj) {
    u32 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E25E4 + state);

    call_state_handler_t4_0x1e_80E25D0(state, handler);
}

/* t4_0x1e_80E25D0(r5 = battle object) */
Next t4_0x1e_80E25D0(void) {
    update_by_state(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelTrail_80E25F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_panelTrailStepUpdate_result;
/* register form: generated wrapper: battle_panelTrailStepUpdate has no typed C interface yet */
static inline call_battle_panelTrailStepUpdate_result call_battle_panelTrailStepUpdate(u32 r2, u32 r3, u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_panelTrailStepUpdate);
    return (call_battle_panelTrailStepUpdate_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    PANEL_TRAIL_DATA_SIZE = 0x18,    /* bytes per trail variant in byte_80E2588 */
    PANEL_TRAIL_DATA_COLLECTOR = 1,  /* byte offset into off_80E2620 */
    PANEL_TRAIL_STEP_FRAMES = 8
};

/* Registers left by the panel collector that the first trail step takes as inputs. */
typedef struct {
    u32 r2, r3, r4, r5, r8, r9, r11, r12;
} CollectorLeftovers;

/* register form: the collector is called through a jump table, and the registers it
 * leaves behind are passed straight on to battle_panelTrailStepUpdate. */
static CollectorLeftovers call_panel_collector(u32 collector, u32 table, u32 trailData) {
    CollectorLeftovers left;

    R0 = collector;
    R1 = table;
    R2 = trailData;
    GUEST_CALL_ADDR(collector);

    left.r2 = R2;
    left.r3 = R3;
    left.r4 = R4;
    left.r5 = R5;
    left.r8 = R8;
    left.r9 = R9;
    left.r11 = R11;
    left.r12 = R12;
    return left;
}

/* Initialise a panel trail object: select its trail variant, gather the target panels,
 * switch to the update state and run the first step right away. */
static void init_panel_trail(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 trailData = A_byte_80E2588
                  + object->Param1 * PANEL_TRAIL_DATA_SIZE;
    ST32(object_addr + oBattleObject_ExtraVars, trailData);

    /* battle_collectShuffledMatchingPanels or battle_pickRandomPanelXInRow */
    u32 collector = LD32(A_off_80E2620 + LD8(trailData + PANEL_TRAIL_DATA_COLLECTOR));
    CollectorLeftovers left = call_panel_collector(collector, A_off_80E2620, trailData);

    ST16(left.r5 + oBattleObject_Timer, PANEL_TRAIL_STEP_FRAMES);
    ST8(left.r5 + oBattleObject_CurState, CUR_STATE_UPDATE);

    call_battle_panelTrailStepUpdate(left.r2, left.r3, left.r4, left.r5,
                                     left.r8, left.r9, left.r11, left.r12);
}

/* battleObject_initPanelTrail_80E25F0(r5 = battle object); registers and flags are left by the first trail step */
Next battleObject_initPanelTrail_80E25F0(void) {
    init_panel_trail(R5);
    RETURN_TO_CALLER();
}

/* ── battle_panelTrailStepUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battle_panelTrailStepUpdate;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battle_panelTrailStepUpdate call_object_getCoordinatesForPanels_battle_panelTrailStepUpdate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battle_panelTrailStepUpdate){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battle_panelTrailStepUpdate;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_panelTrailStepUpdate call_spawn_t1_0x0_EffectObject_battle_panelTrailStepUpdate(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_panelTrailStepUpdate){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool z, n, c, v; } call_PlaySoundEffect_result_battle_panelTrailStepUpdate;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_panelTrailStepUpdate call_PlaySoundEffect_battle_panelTrailStepUpdate(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_panelTrailStepUpdate){ R1, R2, R3, R5, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_80E1D7A_result;
/* register form: generated wrapper: sub_80E1D7A has no typed C interface yet */
static inline call_sub_80E1D7A_result call_sub_80E1D7A(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(sub_80E1D7A);
    return (call_sub_80E1D7A_result){ R1, R2, R3, R4, R5, R6, R7 };
}

#define TRAIL_STEP_FRAMES 8
#define TRAIL_PANEL_LIST  0x68   /* object offset of the packed panel bytes (row << 4 | column) */

typedef struct {
    u32 r0, r1;
    u32 flagValue;               /* value that gives the final N/Z flags */
    u32 addA, addB;              /* addA + addB gives the final C/V flags */
} TrailStepResult;

/* Choose ADDS operands that produce the wanted carry and overflow. */
static void set_carry_overflow(TrailStepResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->addA = 0x80000000u;
        result->addB = 0x80000000u;
    } else if (carry) {
        result->addA = 0xFFFFFFFFu;
        result->addB = 1;
    } else if (overflow) {
        result->addA = 0x7FFFFFFFu;
        result->addB = 1;
    } else {
        result->addA = 0;
        result->addB = 0;
    }
}

/* Ask the trail's own callback whether this panel gets an effect.
 * Also reports the carry and overflow flags the callback leaves behind. */
static u32 call_panel_check(u32 address, u32 column, u32 row, bool *carry, bool *overflow) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = column;
    R1 = row;
    GUEST_CALL_ADDR(address);
    *carry = CARRY_FLAG();
    *overflow = OVERFLOW_FLAG();
    return R0;
}

/* Every 8 frames, step to the next panel of the trail (counting down through the list)
 * and spawn its effect there. The object is destroyed once the list is used up. */
static TrailStepResult panel_trail_step_update(u32 obj_addr, u32 r1) {
    BattleObject *obj = G(BattleObject, obj_addr);
    TrailStepResult result;
    u32 oldTimer = obj->Timer;
    u32 timer = oldTimer - 1;

    obj->Timer = timer;
    if (timer != 0) {
        result.r0 = timer;
        result.r1 = r1;
        result.flagValue = timer;
        set_carry_overflow(&result, oldTimer >= 1, false);
        return result;
    }
    obj->Timer = TRAIL_STEP_FRAMES;

    u32 oldRemaining = LD32(obj_addr + (oBattleObject_ExtraVars + 4));
    u32 remaining = oldRemaining - 1;
    ST32(obj_addr + (oBattleObject_ExtraVars + 4), remaining);
    if ((s32)remaining < 0) {
        obj->CurState = CUR_STATE_DESTROY;
        result.r0 = CUR_STATE_DESTROY;
        result.r1 = r1;
        result.flagValue = CUR_STATE_DESTROY;
        set_carry_overflow(&result, oldRemaining >= 1, oldRemaining == 0x80000000u);
        return result;
    }

    u32 panel = LD8(obj_addr + TRAIL_PANEL_LIST + remaining);
    u32 column = panel & 7;
    u32 row = panel >> 4;

    u32 params = LD32(obj_addr + oBattleObject_ExtraVars);
    bool carry, overflow;
    if (call_panel_check(LD32(params + 0x14), column, row, &carry, &overflow) == 0) {
        result.r0 = column;
        result.r1 = row;
        result.flagValue = 0;
        set_carry_overflow(&result, carry, overflow);
        return result;
    }

    call_object_getCoordinatesForPanels_result_battle_panelTrailStepUpdate pos =
        call_object_getCoordinatesForPanels_battle_panelTrailStepUpdate(column, row);

    call_PlaySoundEffect_result_battle_panelTrailStepUpdate sound;
    if (obj->Param1 != BATTLE_OBJECT_PARAM1_PANEL_BREAK) {
        call_spawn_t1_0x0_EffectObject_result_battle_panelTrailStepUpdate effect =
            call_spawn_t1_0x0_EffectObject_battle_panelTrailStepUpdate(pos.r0, pos.r1, 0, 2);
        result.r0 = 0x97;
        sound = call_PlaySoundEffect_battle_panelTrailStepUpdate(0x97, effect.r2);
    } else {
        call_sub_80E1D7A_result effect = call_sub_80E1D7A(pos.r0, pos.r1, 0, 1);
        result.r0 = 0x90;
        sound = call_PlaySoundEffect_battle_panelTrailStepUpdate(0x90, effect.r2);
    }

    /* the sound call's flags are the final ones */
    result.r1 = sound.r1;
    result.flagValue = sound.z ? 0 : (sound.n ? 0x80000000u : 1);
    set_carry_overflow(&result, sound.c, sound.v);
    return result;
}

/* battle_panelTrailStepUpdate(r5 = effect object); r4, r6 and r7 are preserved */
Next battle_panelTrailStepUpdate(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    TrailStepResult result = panel_trail_step_update(R5, R1);
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.addA, result.addB);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedFlagsAndFree_80E268C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_sub_80E268C;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_sub_80E268C call_object_freeMemory_sub_80E268C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_sub_80E268C){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Deactivate the object's first related object, then free the object itself. */
static void free_with_related_object(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    BattleObject *related = G(BattleObject, object->RelatedObject1Ptr);

    related->Flags = 0;
    /* The result registers and flags are the ones object_freeMemory leaves behind. */
    call_object_freeMemory_sub_80E268C(object_addr);
}

/* battleObject_clearRelatedFlagsAndFree_80E268C(r5 = battle object) */
Next battleObject_clearRelatedFlagsAndFree_80E268C(void) {
    free_with_related_object(R5);
    RETURN_TO_CALLER();
}

/* ── battle_collectShuffledMatchingPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_battle_collectShuffledMatchingPanels;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_collectShuffledMatchingPanels call_object_checkPanelParameters_battle_collectShuffledMatchingPanels(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_collectShuffledMatchingPanels){ R0, R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_ShuffleByteList_PrimaryRNG_result_battle_collectShuffledMatchingPanels;
/* register form: generated wrapper: ShuffleByteList_PrimaryRNG has no typed C interface yet */
static inline call_ShuffleByteList_PrimaryRNG_result_battle_collectShuffledMatchingPanels call_ShuffleByteList_PrimaryRNG_battle_collectShuffledMatchingPanels(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(ShuffleByteList_PrimaryRNG);
    return (call_ShuffleByteList_PrimaryRNG_result_battle_collectShuffledMatchingPanels){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PANEL_LIST_OFFSET 0x68   /* byte list of matching panels inside the battle object */
#define PANEL_COLUMNS 6
#define PANEL_ROWS 3

typedef struct {
    u32 r0, r1, r2, r3, r4;
    u32 flag_a, flag_b;          /* operands of an addition that yields the final N/Z/C/V */
} CollectPanelsResult;

/* Express a set of N/Z/C/V flags as the operands of a 32-bit addition that produces them. */
static void flags_as_addition(bool n, bool z, bool c, bool v, u32 *a, u32 *b) {
    if (v && c) {
        *a = 0x80000000u;
        *b = z ? 0x80000000u : 0x80000001u;
    } else if (v) {
        *a = 0x7FFFFFFFu;
        *b = 1;
    } else if (c) {
        *a = n ? 0xFFFFFFFFu : (z ? 1 : 2);
        *b = 0xFFFFFFFFu;
    } else {
        *a = n ? 0x80000000u : (z ? 0 : 1);
        *b = 0;
    }
}

/* List every panel of the 6x3 field that passes the object's panel filter (each entry is
 * row << 4 | column), store the number found, then shuffle the list into a random order. */
static CollectPanelsResult collect_shuffled_matching_panels(u32 object_addr, u32 entry_r4) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 extra_vars = LD32(object_addr + oBattleObject_ExtraVars);
    u32 required_flags = LD32(extra_vars + 4);
    u32 forbidden_flags = LD32(extra_vars + 8);
    u32 panel_list = object_addr + PANEL_LIST_OFFSET;
    u32 count = 0;
    CollectPanelsResult result;

    for (u32 row = PANEL_ROWS; row != 0; row--) {
        for (u32 column = PANEL_COLUMNS; column != 0; column--) {
            if (call_object_checkPanelParameters_battle_collectShuffledMatchingPanels(column, row, required_flags, forbidden_flags).r0 != 0) {
                ST8(panel_list + count, (row << 4) | column);
                count++;
            }
        }
    }
    ST32(object_addr + (oBattleObject_ExtraVars + 4), count);
    result.r4 = entry_r4;

    if (count == 0) {
        /* nothing to shuffle: flags are those of "count + 0" */
        result.r0 = 0;
        result.r1 = 0;
        result.r2 = required_flags;
        result.r3 = forbidden_flags;
        result.flag_a = 0;
        result.flag_b = 0;
    } else {
        /* registers and flags are whatever the shuffle leaves behind */
        call_ShuffleByteList_PrimaryRNG_result_battle_collectShuffledMatchingPanels shuffled =
            call_ShuffleByteList_PrimaryRNG_battle_collectShuffledMatchingPanels(panel_list, count, count);
        result.r0 = shuffled.r0;
        result.r1 = shuffled.r1;
        result.r2 = shuffled.r2;
        result.r3 = shuffled.r3;
        flags_as_addition(shuffled.n, shuffled.z, shuffled.c, shuffled.v,
                          &result.flag_a, &result.flag_b);
    }
    return result;
}

/* battle_collectShuffledMatchingPanels(r5 = battle object) */
Next battle_collectShuffledMatchingPanels(void) {
    CollectPanelsResult result = collect_shuffled_matching_panels(R5, R4);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R4 = result.r4;
    SET_FLAGS_ADD(result.flag_a, result.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_spawnType30Linked ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnType30Linked;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnType30Linked call_object_spawnType4_battle_spawnType30Linked(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnType30Linked){ R1, R2, R4, R5, R6, R7 };
}

/* Object ID passed to object_spawnType4 */
#define LINKED_TYPE4_OBJECT_ID 0x1E

typedef struct {
    u32 object; /* the new object, or 0 if none could be spawned */
    u32 r1;     /* r1 as the function leaves it */
} LinkedSpawn;

/* Spawn a type-4 object belonging to `parent`: it takes the parent's alliance
 * and keeps `related` as its first related object. */
static LinkedSpawn spawn_linked_object(u32 r1, u32 r2, u32 related, u32 r4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_battle_spawnType30Linked spawned =
        call_object_spawnType4_battle_spawnType30Linked(LINKED_TYPE4_OBJECT_ID, r1, r2, related, r4);
    LinkedSpawn result;

    result.object = spawned.r5;
    result.r1 = spawned.r1;

    if (result.object != 0) {
        u8 alliance = parent->Alliance;
        ST8(result.object + oBattleObject_Alliance, alliance);
        ST32(result.object + oBattleObject_RelatedObject1Ptr, related);
        result.r1 = alliance;
    }
    return result;
}

/* battle_spawnType30Linked(r1, r2, r3 = related object, r4, r5 = parent object) */
Next battle_spawnType30Linked(void) {
    u32 related = R3;
    u32 parent = R5;
    LinkedSpawn spawn = spawn_linked_object(R1, R2, related, R4, parent);
    R1 = spawn.r1;
    R3 = related; /* r3 and r5 are saved across the spawn call */
    R5 = parent;
    SET_FLAGS_ADD(spawn.object, 0); /* C and V clear */
    RETURN_TO_CALLER();
}

/* ── t4_0x1f_80E28A8 ── */
/* Call a state handler through its code address, with r0 = state and r1 = handler
 * as the original leaves them. The handler takes its other inputs from the
 * registers already live here. */
static void call_state_handler_t4_0x1f_80E28A8(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the object's handler for its current state. CurState is a byte offset into
 * the table of three handlers (sub_80E28C8, battleObject_tickDelayedPanelChange_80E292C, sub_80E29E6). */
static void update_by_state_t4_0x1f_80E28A8(u32 obj) {
    u32 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E28BC + state);

    call_state_handler_t4_0x1f_80E28A8(state, handler);
}

/* t4_0x1f_80E28A8(r5 = object); r2 and r10 pass through to the state handler */
Next t4_0x1f_80E28A8(void) {
    update_by_state_t4_0x1f_80E28A8(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E28C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r10; } call_sub_80E292C_result;
/* register form: generated wrapper: battleObject_tickDelayedPanelChange_80E292C has no typed C interface yet */
static inline call_sub_80E292C_result call_sub_80E292C(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battleObject_tickDelayedPanelChange_80E292C);
    return (call_sub_80E292C_result){ R5, R10 };
}

/* Size of one entry in the per-variant parameter table at byte_80E272C. */
#define VARIANT_ENTRY_SIZE 0x14

/* Fields of a variant entry. */
#define VARIANT_SETUP_OFFSET 1  /* byte offset into the setup routine table */
#define VARIANT_TIMER 3         /* initial value of the object's timer */

/* register form: calls a setup routine through its address. The routine gets the
 * object in r5 and its variant entry in r4, and r2 carries through it into
 * battleObject_tickDelayedPanelChange_80E292C, so r2 is returned. r4 is restored for our own caller. */
static u32 run_variant_setup(u32 routine, u32 table, u32 r2, u32 variant, u32 obj) {
    u32 saved_r4 = R4;
    R0 = routine;
    R1 = table;
    R2 = r2;
    R4 = variant;
    R5 = obj;
    GUEST_CALL_ADDR(routine);
    R4 = saved_r4;
    return R2;
}

/* First-frame initialization of a battle object: pick its variant data, run the
 * variant's setup routine, start the timer and switch to the update state. */
static void init_variant_object(u32 obj_addr, u32 r2) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Objects on the non-zero alliance side swap variants 0x11 and 0x12. */
    if (obj->Alliance != 0) {
        u32 param = obj->Param1;
        if (param == 0x11)
            obj->Param1 = 0x12;
        else if (param == 0x12)
            obj->Param1 = 0x11;
    }

    u32 variant = A_byte_80E272C + obj->Param1 * VARIANT_ENTRY_SIZE;
    ST32(obj_addr + oBattleObject_ExtraVars, variant);

    u32 routine = LD32(A_off_80E291C + LD8(variant + VARIANT_SETUP_OFFSET));
    r2 = run_variant_setup(routine, A_off_80E291C, r2, variant, obj_addr);

    obj->Timer = LD8(variant + VARIANT_TIMER);
    obj->CurState = CUR_STATE_UPDATE;

    call_sub_80E292C(r2, obj_addr);
}

/* sub_80E28C8(r5 = battle object, r2 = passed on to the setup routine) */
Next sub_80E28C8(void) {
    init_variant_object(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickDelayedPanelChange_80E292C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r10; bool c, v; } call_PlaySoundEffect_result_sub_80E292C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80E292C call_PlaySoundEffect_sub_80E292C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80E292C){ R1, R2, R3, R4, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getPanelDataOffset_result;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result){ R0 };
}

typedef struct { u32 r0, r1, r3; } call_object_setPanelTypeBlink_result;
/* register form: generated wrapper: object_setPanelTypeBlink has no typed C interface yet */
static inline call_object_setPanelTypeBlink_result call_object_setPanelTypeBlink(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_setPanelTypeBlink);
    return (call_object_setPanelTypeBlink_result){ R0, R1, R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_setPanelType_result;
/* register form: generated wrapper: object_setPanelType has no typed C interface yet */
static inline call_object_setPanelType_result call_object_setPanelType(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(object_setPanelType);
    return (call_object_setPanelType_result){ R4, R5, R6, R7 };
}

/* Panels queued in the object: one byte each, column in bits 0-2, row in bits 4-7. */
#define PANEL_LIST_OFFSET_sub_80E292C 0x68

/* Blink every listed panel toward panelType. If apply is set, change the panel's
 * type for real first. */
static void update_listed_panels(u32 obj_addr, u32 panelType, bool apply) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 list = obj_addr + PANEL_LIST_OFFSET_sub_80E292C;
    u32 count = LD32(obj_addr + (oBattleObject_ExtraVars + 4));

    for (u32 i = count - 1; (s32)i >= 0; i--) {
        u32 entry = LD8(list + i);
        u32 x = entry & 7;
        u32 y = entry >> 4;
        u32 panelData = call_object_getPanelDataOffset(x, y).r0;
        u32 alliance = G(PanelData, panelData)->Alliance;

        if (apply)
            call_object_setPanelType(x, y, panelType, list);
        call_object_setPanelTypeBlink(x, y, panelType, alliance);
    }
}

/* Delayed panel-change object: warn by blinking the panels while the timer runs,
 * then change them and destroy the object.
 * r2 is only passed through to the warning sound call. */
static void update_panel_change(u32 obj_addr, u32 soundR2) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer != 0) {
        /* warning sound every 4 frames, except for some variants */
        if ((timer & 3) == 0) {
            u32 variant = obj->Param1;
            if (variant != 8 && variant != 7 && variant != 0xC)
                call_PlaySoundEffect_sub_80E292C(0xA3, soundR2);
        }

        u32 params = LD32(obj_addr + oBattleObject_ExtraVars);
        /* with this option set, only blink during 4 of every 8 frames */
        if (LD8(params + 2) != 0 && (timer & 4) == 0)
            return;

        update_listed_panels(obj_addr, LD8(LD32(obj_addr + oBattleObject_ExtraVars)), false);
        return;
    }

    u32 panelType = LD8(LD32(obj_addr + oBattleObject_ExtraVars));
    update_listed_panels(obj_addr, panelType, true);

    u32 variant = obj->Param1;
    if (variant != 8 && variant != 7) {
        u32 sound = (variant == 6 || variant == 0xB) ? 0x90 : 0xA4;
        call_PlaySoundEffect_sub_80E292C(sound, panelType);
    }
    obj->CurState = CUR_STATE_DESTROY;
}

/* battleObject_tickDelayedPanelChange_80E292C(r2, r5 = battle object) */
Next battleObject_tickDelayedPanelChange_80E292C(void) {
    /* register form: r7 carries an argument to object_setPanelType but is callee-saved here */
    u32 saved_r7 = R7;
    update_panel_change(R5, R2);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80E29E6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_sub_80E29E6;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_sub_80E29E6 call_object_freeMemory_sub_80E29E6(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_sub_80E29E6){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free a battle object, first zeroing the header of its related object (if it
 * has one) so that object is released along with it. */
static void free_object_with_related(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    BattleObject *related = G(BattleObject, object->RelatedObject1Ptr);

    if (related != 0)
        ST32(related + oBattleObject_ObjectHeader, 0);

    call_object_freeMemory_sub_80E29E6(object_addr);
}

/* sub_80E29E6(r5 = battle object) */
Next sub_80E29E6(void) {
    free_object_with_related(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_collectMatchingPanelList_80E29F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_sub_80E29F8;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_80E29F8 call_object_checkPanelParameters_sub_80E29F8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_80E29F8){ R0, R4, R5 };
}

/* The panel list is written into the object itself, starting at this offset. */
#define PANEL_LIST_OFFSET_sub_80E29F8 0x68
/* The number of listed panels is kept in the second word of the extra vars. */
#define PANEL_COUNT_OFFSET (oBattleObject_ExtraVars + 4)

enum {
    PANEL_COLUMNS_sub_80E29F8 = 6,
    PANEL_ROWS_sub_80E29F8 = 3
};

/* List every panel of the 6x3 field that passes the object's panel filter for its alliance.
 * Each entry is one byte, (row << 4) | column, scanned from the last row and column down.
 * The first word of the extra vars points to a table of 8-byte entries, one per alliance;
 * the two filter words are at offsets 4 and 8 from the table start plus alliance * 8.
 * Returns the first filter word (the original leaves it in r2). */
static u32 collect_matching_panels(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 filter_table = LD32(obj_addr + oBattleObject_ExtraVars);
    u32 filter = filter_table + (obj->Alliance << 3);
    u32 required_flags = LD32(filter + 4);
    u32 banned_flags = LD32(filter + 8);
    u32 panel_list = obj_addr + PANEL_LIST_OFFSET_sub_80E29F8;
    u32 count = 0;

    for (u32 row = PANEL_ROWS_sub_80E29F8; row != 0; row--) {
        for (u32 column = PANEL_COLUMNS_sub_80E29F8; column != 0; column--) {
            if (call_object_checkPanelParameters_sub_80E29F8(column, row, required_flags, banned_flags).r0 != 0) {
                ST8(panel_list + count, (row << 4) | column);
                count++;
            }
        }
    }

    ST32(obj_addr + PANEL_COUNT_OFFSET, count);
    return required_flags;
}

/* battleObject_collectMatchingPanelList_80E29F8(r5 = battle object) -> r2 */
Next battleObject_collectMatchingPanelList_80E29F8(void) {
    R2 = collect_matching_panels(R5);
    RETURN_TO_CALLER();
}

/* ── battle_scanRowForFlaggedPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5; } call_object_checkPanelParameters_result_battle_scanRowForFlaggedPanels;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_scanRowForFlaggedPanels call_object_checkPanelParameters_battle_scanRowForFlaggedPanels(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_scanRowForFlaggedPanels){ R0, R4, R5 };
}

/* battle_scanRowForFlaggedPanels: 080E2A30-080E2A64 THUMB, bn6f asm31.s:98507
 *
 * Checks the six panels of the current row. For each panel that
 * object_checkPanelParameters flags, appends a packed byte
 * ((panel row << 4) | column) to the object's panel list at obj + 0x68,
 * then stores the flagged count in ExtraVars + 4.
 */
typedef struct {
    u32 counter;   /* r0: always 0 when the scan finishes */
    u32 panel_y;   /* r1 */
    u32 param2;    /* r2 */
    u32 param3;    /* r3 */
    u32 obj;       /* r5: the object pointer after the last callee call */
} scan_row_result;

static scan_row_result scan_row_for_flagged_panels(u32 battle_object) {
    u32 obj = battle_object;
    u32 panel_y = LD8(obj + oBattleObject_PanelY);
    u32 alliance = LD8(obj + oBattleObject_Alliance);
    u32 extra_vars = LD32(obj + oBattleObject_ExtraVars);

    /* Per-alliance parameter block: two words used as the check's second and third arguments. */
    u32 panel_params = (alliance << 3) + extra_vars;
    u32 param2 = LD32(panel_params + 4);
    u32 param3 = LD32(panel_params + 8);

    u32 flagged_list = obj + 0x68;
    u32 flagged_count = 0;
    u32 column = 6;

    do {
        call_object_checkPanelParameters_result_battle_scanRowForFlaggedPanels check =
            call_object_checkPanelParameters_battle_scanRowForFlaggedPanels(column, panel_y, param2, param3);
        obj = check.r5;

        if (check.r0 != 0) {
            /* Pack row and column into one byte and append it to the list. */
            ST8(flagged_list + flagged_count, (u8)((panel_y << 4) | column));
            flagged_count++;
        }
        column--;
    } while (column != 0);

    ST32(obj + oBattleObject_ExtraVars + 4, flagged_count);

    scan_row_result result = { column, panel_y, param2, param3, obj };
    return result;
}

/* Thin adapter. The last SUBS takes the column from 1 to 0, which is the same as CMP 1, 1:
 * N=0, Z=1, C=1 (no borrow), V=0. */
Next battle_scanRowForFlaggedPanels(void) {
    scan_row_result res = scan_row_for_flagged_panels(R5);
    R0 = res.counter;
    R1 = res.panel_y;
    R2 = res.param2;
    R3 = res.param3;
    R5 = res.obj;
    SET_FLAGS_CMP(1, 1);
    RETURN_TO_CALLER();
}

/* ── sub_80E2ACA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_object_spawnType4_result_sub_80E2ACA;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E2ACA call_object_spawnType4_sub_80E2ACA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E2ACA){ R5, R6, R7 };
}

#define SPAWN_TYPE4_INDEX_sub_80E2ACA 0x1F

typedef struct {
    u32 object;        /* spawned object, 0 if the spawn failed */
    u32 r1;            /* panel X, or the copied alliance/flip halfword on success */
    u32 panelY;
    u32 relatedObject;
    u32 parent;
} SpawnAtPanelResult;

/* Spawn type-4 object 0x1F on a panel, with the parent's alliance and facing,
 * linked to a related object. r2 and r4 are only passed on to the spawner. */
static SpawnAtPanelResult spawn_type4_at_panel(u32 panelX, u32 panelY, u32 spawnArg2,
                                               u32 relatedObject, u32 spawnArg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    SpawnAtPanelResult result;

    result.object = call_object_spawnType4_sub_80E2ACA(SPAWN_TYPE4_INDEX_sub_80E2ACA, panelY, spawnArg2,
                                           relatedObject, spawnArg4).r5;
    result.r1 = panelX;
    result.panelY = panelY;
    result.relatedObject = relatedObject;
    result.parent = parent_addr;

    if (result.object != 0) {
        ST8(result.object + oBattleObject_PanelX, panelX);
        ST8(result.object + oBattleObject_PanelY, panelY);
        result.r1 = parent->AllianceAndDirectionFlip;
        ST16(result.object + oBattleObject_AllianceAndDirectionFlip, result.r1);
        ST32(result.object + oBattleObject_RelatedObject1Ptr, relatedObject);
    }
    return result;
}

/* sub_80E2ACA(r0 = panel X, r1 = panel Y, r2, r3 = related object, r4, r5 = parent) */
Next sub_80E2ACA(void) {
    SpawnAtPanelResult result = spawn_type4_at_panel(R0, R1, R2, R3, R4, R5);
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.relatedObject;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x20_80E2AE8 ── */
/* Call a time-freeze state handler through its code address. The state offset is
 * left in r0 and the handler address in r1, as at the original's call site. */
static void call_timefreeze_handler_t4_0x20_80E2AE8(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run one frame of the time-freeze object: dispatch on its current state
 * (a byte offset into the table: begin, active, end). */
static void update_timefreeze_object_t4_0x20_80E2AE8(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E2AFC + state);

    call_timefreeze_handler_t4_0x20_80E2AE8(state, handler);
}

/* t4_0x20_80E2AE8(r5 = battle object) */
Next t4_0x20_80E2AE8(void) {
    update_timefreeze_object_t4_0x20_80E2AE8(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchFreezeAction_80E2B08 ── */
/* Call a freeze-action handler through its code address. The handler reads r5 and the
 * other live registers directly, so they are passed through untouched. */
/* register form: the handler is reached through a computed code address, and the call
 * overwrites LR, so the caller's return address is restored afterwards */
static void call_freeze_handler(u32 handler, u32 action, u32 return_addr) {
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    LR = return_addr;
}

/* Pick the handler for the object's current action (dimScreen, drawChipName,
 * the sub_80E2B2C step, undimScreen) and run it. */
static void dispatch_freeze_action(u32 battleObject, u32 return_addr) {
    u8 action = LD8(battleObject + oBattleObject_CurAction);
    /* The table holds one code pointer per action; the index is the raw byte, not scaled. */
    u32 handler = LD32(A_off_80E2B1C + action);
    call_freeze_handler(handler, action, return_addr);
}

/* battleObject_dispatchFreezeAction_80E2B08: r5 = battle object, lr = return address */
Next battleObject_dispatchFreezeAction_80E2B08(void) {
    dispatch_freeze_action(R5, LR);
    RETURN_TO_CALLER();
}

/* ── sub_80E2B2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; bool c, v; } call_sub_80E2ACA_result;
/* register form: generated wrapper: sub_80E2ACA has no typed C interface yet */
static inline call_sub_80E2ACA_result call_sub_80E2ACA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_80E2ACA);
    return (call_sub_80E2ACA_result){ R1, R2, R3, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Phase setup for a battle object. On the first tick (PhaseInitialized == 0), set the
 * flag byte at +5, run sub_80E2ACA for the object's panel, and mark the phase as
 * initialized (4). If Param2 is clear, move the object to action 0xC and reset its phase.
 * Returns the object pointer as sub_80E2ACA left it in r5. */
static u32 battle_object_phase_step(u32 r2_in, u32 object) {
    if (LD8(object + oBattleObject_PhaseInitialized) == 0) {
        u32 panel_x = LD8(object + oBattleObject_PanelX);
        u32 panel_y = LD8(object + oBattleObject_PanelY);
        ST8(object + 5, 1);  /* flag byte at +5, set before the call */
        u32 param1 = LD8(object + oBattleObject_Param1);
        object = call_sub_80E2ACA(panel_x, panel_y, r2_in, object + 5, param1, object).r5;
        ST8(object + oBattleObject_PhaseInitialized, 4);
    }
    if (LD8(object + oBattleObject_Param2) == 0) {
        ST8(object + oBattleObject_CurAction, 0xC);
        ST16(object + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    }
    return object;
}

/* sub_80E2B2C(r2 = r2_in, r5 = battle object) -> r5 */
Next sub_80E2B2C(void) {
    u32 saved_r4 = R4;  /* the wrapper clobbers r4; the original pushes and pops it */
    R5 = battle_object_phase_step(R2, R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnChipAttackObjectKind20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnChipAttackObjectKind20;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnChipAttackObjectKind20 call_object_spawnType4_battle_spawnChipAttackObjectKind20(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnChipAttackObjectKind20){ R4, R5, R6, R7 };
}

#define CHIP_ATTACK_OBJECT_KIND 0x20

/* Spawn the type-4 object (kind 0x20) for a chip attack and set it up from its
 * parent: panel position, element, alliance/facing, damage and chip ID.
 * spawnArg3 and spawnArg4 are only forwarded to the spawner.
 * Returns the new object, or 0 if none could be spawned. */
static u32 spawn_chip_attack_object(u32 panelX, u32 panelY, u32 element,
                                    u32 spawnArg3, u32 spawnArg4, u32 parent_addr,
                                    u32 damage, u32 chipId) {
    BattleObject *parent = G(BattleObject, parent_addr);
    u32 object = call_object_spawnType4_battle_spawnChipAttackObjectKind20(CHIP_ATTACK_OBJECT_KIND, panelY, element,
                                        spawnArg3, spawnArg4).r5;

    if (object != 0) {
        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;
        G(BattleObject, object)->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;
        ST32(object + oBattleObject_ChipID, chipId);
    }
    return object;
}

/* battle_spawnChipAttackObjectKind20(r0 = panel X, r1 = panel Y, r2 = element,
 * r3, r4 = spawner arguments, r5 = parent object, r6 = damage word, r7 = chip ID)
 * -> r0 = new object or 0, r3 = element, r4 = as left by the spawner, r5 = parent */
Next battle_spawnChipAttackObjectKind20(void) {
    u32 element = R2;
    u32 parent = R5;
    R0 = spawn_chip_attack_object(R0, R1, element, R3, R4, parent, R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x22_80E2CA4 ── */
/* Call a time-freeze state handler through its code address, with the registers
 * the original dispatcher leaves set: r0 = state offset, r1 = handler address. */
static void call_timefreeze_handler_t4_0x22_80E2CA4(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current state: time-freeze begin, update or end.
 * CurState is a byte offset into the table of handler pointers. */
static void run_timefreeze_state(u32 obj) {
    u32 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E2CB8 + state);

    call_timefreeze_handler_t4_0x22_80E2CA4(state, handler);
}

/* t4_0x22_80E2CA4(r5 = battle object); outputs are whatever the state handler leaves */
Next t4_0x22_80E2CA4(void) {
    run_timefreeze_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E2CC4 ── */
/* Call one phase handler through its address. The handler receives the action
 * offset in r0 and its own address in r1, as the original dispatch leaves them. */
static void call_time_freeze_phase(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of a time-freeze battle object: dim the screen, draw the
 * chip name, run the freeze effect, then undim the screen.
 * CurAction is a byte offset into the handler table (0, 4, 8, 12). */
static void update_time_freeze_object_sub_80E2CC4(u32 object) {
    u8 action = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80E2CD8 + action);

    call_time_freeze_phase(action, handler);
}

/* sub_80E2CC4(r5 = battle object); registers and flags come back from the phase handler */
Next sub_80E2CC4(void) {
    update_time_freeze_object_sub_80E2CC4(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezePhase_80E2CE8 ── */
/* Run one phase handler through its code address. The handler also receives the
 * phase offset in r0 and its own address in r1, as the original leaves them.
 * Whatever the handler leaves in the registers and flags is passed on to our caller. */
static void call_phase_handler_sub_80E2CE8(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of a battle object: run the handler for its current phase.
 * CurPhase is a byte offset into the table at off_80E2CFC
 * (sub_80E2D08, battle_panelEffectTickHandler, battle_objectPhaseWait60Frames). */
static void run_object_phase(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 phase = object->CurPhase;
    u32 handler = LD32(A_off_80E2CFC + phase);

    call_phase_handler_sub_80E2CE8(phase, handler);
}

/* battleObject_dispatchTimeFreezePhase_80E2CE8(r5 = battle object) */
Next battleObject_dispatchTimeFreezePhase_80E2CE8(void) {
    run_object_phase(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E2D08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battleObject_markMatchingPanelsWithTimer_80E2D98_result;
/* register form: generated wrapper: battleObject_markMatchingPanelsWithTimer_80E2D98 has no typed C interface yet */
static inline call_battleObject_markMatchingPanelsWithTimer_80E2D98_result call_battleObject_markMatchingPanelsWithTimer_80E2D98(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_markMatchingPanelsWithTimer_80E2D98);
    return (call_battleObject_markMatchingPanelsWithTimer_80E2D98_result){ R0, R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_80E2D08;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80E2D08 call_PlaySoundEffect_sub_80E2D08(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80E2D08){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Mark matching panels for this battle object and advance its state.
 * Returns 4 if panels were marked (sound played, phase set to 4), else 0
 * (action set to 0x0C, phase cleared). The returned value is the last
 * MOV result, which the adapter uses for the N/Z flags. */
static u32 update_panel_mark_timer(u32 battleObject) {
    call_battleObject_markMatchingPanelsWithTimer_80E2D98_result mark =
        call_battleObject_markMatchingPanelsWithTimer_80E2D98(battleObject);

    if (mark.r0 != 0) {
        /* Panels were marked: play the sound and move to phase 4. */
        call_PlaySoundEffect_sub_80E2D08(0x91, mark.r2);
        ST16(battleObject + oBattleObject_Timer, 0x1E);
        ST16(battleObject + oBattleObject_CurPhaseAndPhaseInitialized, 4);
        return 4;
    }

    /* Nothing matched: reset the timer, switch to action 0x0C, clear the phase. */
    ST16(battleObject + oBattleObject_Timer, 0x1E);
    ST8(battleObject + oBattleObject_CurAction, 0x0C);
    ST16(battleObject + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    return 0;
}

/* sub_80E2D08(r5 = battle object) -> r0; N/Z set from r0 */
Next sub_80E2D08(void) {
    R0 = update_panel_mark_timer(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_panelEffectTickHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_scanFieldPanelsEffect_result;
/* register form: generated wrapper: battle_scanFieldPanelsEffect has no typed C interface yet */
static inline call_battle_scanFieldPanelsEffect_result call_battle_scanFieldPanelsEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_scanFieldPanelsEffect);
    return (call_battle_scanFieldPanelsEffect_result){ R0, R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PANEL_EFFECT_PERIOD 0x1E  /* frames between panel scans */
#define PANEL_EFFECT_END_PHASE 8  /* CurPhaseAndPhaseInitialized value that ends the effect */

/* Final r0 of the tick, plus two addends whose ADDS leaves the original's C and V flags. */
typedef struct {
    u32 value;
    u32 flag_a, flag_b;
} PanelTickResult;

static PanelTickResult panel_tick_result(u32 value, bool carry, bool overflow) {
    PanelTickResult result;

    result.value = value;
    if (overflow) {
        result.flag_a = carry ? 0x80000000u : 0x7FFFFFFFu;
        result.flag_b = carry ? 0x80000000u : 1;
    } else {
        result.flag_a = carry ? 0xFFFFFFFFu : 0;
        result.flag_b = carry ? 1 : 0;
    }
    return result;
}

/* Every PANEL_EFFECT_PERIOD frames, scan the field panels for this effect object.
 * The effect ends when a scan returns 0, or when its count of successful scans
 * (ExtraVars) runs out. */
static PanelTickResult tick_panel_effect(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 timer = object->Timer;

    object->Timer = timer - 1;
    if (timer != 0)
        return panel_tick_result(timer - 1, true, false);

    object->Timer = PANEL_EFFECT_PERIOD;

    call_battle_scanFieldPanelsEffect_result scan = call_battle_scanFieldPanelsEffect(object_addr);
    bool carry = scan.c;
    bool overflow = scan.v;

    if (scan.r0 != 0) {
        u32 scans_before = LD32(object_addr + oBattleObject_ExtraVars);
        u32 scans_left = scans_before - 1;

        ST32(object_addr + oBattleObject_ExtraVars, scans_left);
        carry = scans_before >= 1;
        overflow = scans_before == 0x80000000u;
        if (scans_left != 0)
            return panel_tick_result(scans_left, carry, overflow);
    }

    object->CurPhaseAndPhaseInitialized = PANEL_EFFECT_END_PHASE;
    return panel_tick_result(PANEL_EFFECT_END_PHASE, carry, overflow);
}

/* battle_panelEffectTickHandler(r5 = battle object) -> r0, flags */
Next battle_panelEffectTickHandler(void) {
    PanelTickResult result = tick_panel_effect(R5);
    R0 = result.value;
    SET_FLAGS_ADD(result.flag_a, result.flag_b);  /* C and V */
    SET_FLAGS_NZ(result.value);                   /* N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWait60Frames ── */
enum {
    WAIT_FRAMES_battle_objectPhaseWait60Frames = 60,
    PHASE_RUNNING = 4,      /* PhaseInitialized value once the timer is set up */
    ACTION_AFTER_WAIT_battle_objectPhaseWait60Frames = 0xC
};

typedef struct {
    u32 remainingFrames; /* frames left after this one (0 once the wait has ended) */
    u32 timerBefore;     /* timer value before this frame's decrement (for the C/V flags) */
} WaitResult_battle_objectPhaseWait60Frames;

/* Battle object phase: wait 60 frames, then switch to the next action
 * and reset the phase state. */
static WaitResult_battle_objectPhaseWait60Frames wait_60_frames(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    WaitResult_battle_objectPhaseWait60Frames result;
    u32 remaining;

    if (object->PhaseInitialized == 0) {
        object->Timer = WAIT_FRAMES_battle_objectPhaseWait60Frames;
        object->PhaseInitialized = PHASE_RUNNING;
    }

    result.timerBefore = object->Timer;
    remaining = result.timerBefore - 1;
    object->Timer = remaining;

    /* The timer has run out once it drops below zero. */
    if ((s32)remaining < 0) {
        object->CurAction = ACTION_AFTER_WAIT_battle_objectPhaseWait60Frames;
        object->CurPhaseAndPhaseInitialized = 0;
        remaining = 0;
    }

    result.remainingFrames = remaining;
    return result;
}

/* battle_objectPhaseWait60Frames(r5 = battle object) -> r0, flags */
Next battle_objectPhaseWait60Frames(void) {
    WaitResult_battle_objectPhaseWait60Frames result = wait_60_frames(R5);
    R0 = result.remainingFrames;
    SET_FLAGS_CMP(result.timerBefore, 1); /* C and V from the timer decrement */
    SET_FLAGS_NZ(result.remainingFrames); /* N and Z always match r0 */
    RETURN_TO_CALLER();
}

/* ── object_spawnChipObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_object_spawnChipObject;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_object_spawnChipObject call_object_spawnType4_object_spawnChipObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_object_spawnChipObject){ R4, R5, R6, R7 };
}

#define CHIP_OBJECT_TYPE4_INDEX 0x22

typedef struct {
    u32 object;     /* the new chip object, or 0 if none could be spawned */
    u32 r1;         /* parent's alliance on success, else panelX */
    u32 panelY;     /* handed back in r2 */
    u32 element;    /* handed back in r3 */
    u32 parent;     /* handed back in r5 */
} ChipObjectSpawn;

/* Spawn a chip's type-4 battle object on a panel, owned by `parent` and on the same side. */
static ChipObjectSpawn spawn_chip_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                         u32 spawnArg4, u32 parent_addr, u32 damage, u32 chipId) {
    BattleObject *parent = G(BattleObject, parent_addr);
    ChipObjectSpawn result;
    u32 object = call_object_spawnType4_object_spawnChipObject(CHIP_OBJECT_TYPE4_INDEX, panelY, element,
                                        spawnArg3, spawnArg4).r5;

    result.object = object;
    result.r1 = panelX;
    result.panelY = panelY;
    result.element = element;
    result.parent = parent_addr;

    if (object != 0) {
        u32 alliance;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        alliance = parent->Alliance;
        G(BattleObject, object)->Alliance = alliance;
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;
        ST32(object + oBattleObject_ChipID, chipId);

        result.r1 = alliance;
    }
    return result;
}

/* object_spawnChipObject(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn arguments,
 * r5 = parent object, r6 = damage, r7 = chip ID) -> r0 = new object or 0, Z set if 0 */
Next object_spawnChipObject(void) {
    ChipObjectSpawn spawn = spawn_chip_object(R0, R1, R2, R3, R4, R5, R6, R7);
    R0 = spawn.object;
    R1 = spawn.r1;
    R2 = spawn.panelY;
    R3 = spawn.element;
    R5 = spawn.parent;
    SET_FLAGS_ADD(spawn.object, 0);
    RETURN_TO_CALLER();
}

/* ── battleObject_markMatchingPanelsWithTimer_80E2D98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; } call_object_checkPanelTypeMatchesValue_800D618_result;
/* register form: generated wrapper: object_checkPanelTypeMatchesValue_800D618 has no typed C interface yet */
static inline call_object_checkPanelTypeMatchesValue_800D618_result call_object_checkPanelTypeMatchesValue_800D618(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_checkPanelTypeMatchesValue_800D618);
    return (call_object_checkPanelTypeMatchesValue_800D618_result){ R0, R1, R2, R3, R4 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_markMatchingPanelsWithTimer_80E2D98;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_markMatchingPanelsWithTimer_80E2D98 call_object_getCoordinatesForPanels_battleObject_markMatchingPanelsWithTimer_80E2D98(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_markMatchingPanelsWithTimer_80E2D98){ R0, R1 };
}

typedef struct { u32 r3, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battleObject_markMatchingPanelsWithTimer_80E2D98;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_markMatchingPanelsWithTimer_80E2D98 call_spawn_t1_0x0_EffectObject_battleObject_markMatchingPanelsWithTimer_80E2D98(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_markMatchingPanelsWithTimer_80E2D98){ R3, R5, R6, R7 };
}

typedef struct { u32 r1, r2; } call_object_setPanelAllianceTimerShort_result;
/* register form: generated wrapper: object_setPanelAllianceTimerShort has no typed C interface yet */
static inline call_object_setPanelAllianceTimerShort_result call_object_setPanelAllianceTimerShort(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_setPanelAllianceTimerShort);
    return (call_object_setPanelAllianceTimerShort_result){ R1, R2 };
}

/* Effect spawned on each marked panel (spawn_t1_0x0_EffectObject's r4 argument) */
#define PANEL_MARK_EFFECT 0x3B

/* For every panel of the 6x3 field that passes the panel check for this object's
 * alliance: spawn an effect on it and start its short alliance timer. The number
 * of panels marked is stored in the object's extra vars and returned. */
static u32 mark_matching_panels_with_timer(u32 object) {
    u32 marked_count = 0;

    for (u32 panel_x = 1; panel_x <= 6; panel_x++) {
        for (u32 panel_y = 1; panel_y <= 3; panel_y++) {
            u32 alliance = LD8(object + oBattleObject_Alliance);
            if (call_object_checkPanelTypeMatchesValue_800D618(panel_x, panel_y, alliance).r0 == 0)
                continue;

            call_object_getCoordinatesForPanels_result_battleObject_markMatchingPanelsWithTimer_80E2D98 coords =
                call_object_getCoordinatesForPanels_battleObject_markMatchingPanelsWithTimer_80E2D98(panel_x, panel_y);
            call_spawn_t1_0x0_EffectObject_battleObject_markMatchingPanelsWithTimer_80E2D98(coords.r0, coords.r1, 0, PANEL_MARK_EFFECT);
            call_object_setPanelAllianceTimerShort(panel_x);
            marked_count++;
        }
    }

    ST32(object + oBattleObject_ExtraVars, marked_count);
    return marked_count;
}

/* battleObject_markMatchingPanelsWithTimer_80E2D98(r5 = battle object) -> r0 = panels marked */
Next battleObject_markMatchingPanelsWithTimer_80E2D98(void) {
    u32 saved_r4 = R4; /* the effect spawn takes an argument in r4; the caller's value is kept */
    R0 = mark_matching_panels_with_timer(R5);
    R4 = saved_r4;
    SET_FLAGS_ADD(R0, 0); /* mov r0, r4 (adds r0, r4, #0): clears C and V */
    RETURN_TO_CALLER();
}

/* ── battle_scanFieldPanelsEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_object_checkPanelParameters_result_battle_scanFieldPanelsEffect;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_scanFieldPanelsEffect call_object_checkPanelParameters_battle_scanFieldPanelsEffect(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_scanFieldPanelsEffect){ R0, R5 };
}

typedef struct { u32 r5; } call_battleObject_spawnOwnedChild46_80CCD4A_result;
/* register form: generated wrapper: battleObject_spawnOwnedChild46_80CCD4A has no typed C interface yet */
static inline call_battleObject_spawnOwnedChild46_80CCD4A_result call_battleObject_spawnOwnedChild46_80CCD4A(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_spawnOwnedChild46_80CCD4A);
    return (call_battleObject_spawnOwnedChild46_80CCD4A_result){ R5 };
}

/* Panels are scanned from the last column/row down to 1. */
enum {
    FIELD_COLUMNS = 6,
    FIELD_ROWS = 3,
};

typedef struct {
    u32 spawnCount;     /* number of panels that matched */
    u32 requiredFlags;  /* panel filter used for the scan, by the object's alliance */
    u32 forbiddenFlags;
} FieldPanelScan;

/* Spawn a child (type 0x46) on every field panel that passes the panel filter
 * of the object's alliance. Each child is told how many were spawned before it. */
static FieldPanelScan scan_field_panels(u32 obj) {
    u32 filter = A_byte_80E2E24 + LD8(obj + oBattleObject_Alliance) * 8;
    FieldPanelScan scan;

    scan.requiredFlags = LD32(filter);
    scan.forbiddenFlags = LD32(filter + 4);
    scan.spawnCount = 0;

    for (u32 panelX = FIELD_COLUMNS; panelX != 0; panelX--) {
        for (u32 panelY = FIELD_ROWS; panelY != 0; panelY--) {
            if (call_object_checkPanelParameters_battle_scanFieldPanelsEffect(panelX, panelY, scan.requiredFlags,
                                                 scan.forbiddenFlags).r0 == 0)
                continue;

            u32 element = LD8(obj + oBattleObject_Element);
            u32 damageWord = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler);
            u32 z16 = LD16(obj + oBattleObject_Z16Save);
            call_battleObject_spawnOwnedChild46_80CCD4A(panelX, panelY, element, z16,
                                                        scan.spawnCount, obj, damageWord + z16);
            scan.spawnCount++;
        }
    }
    return scan;
}

/* battle_scanFieldPanelsEffect(r5 = battle object) -> r0 = number of children spawned */
Next battle_scanFieldPanelsEffect(void) {
    u32 entryR4 = R4, entryR6 = R6;     /* overwritten by the spawn call's arguments */
    FieldPanelScan scan = scan_field_panels(R5);
    R0 = scan.spawnCount, R1 = 0;       /* r1: row counter after the scan */
    R2 = scan.requiredFlags, R3 = scan.forbiddenFlags;
    R4 = entryR4, R6 = entryR6;
    SET_FLAGS_ADD(scan.spawnCount, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x24_80E2F56 ── */
/* State handlers, indexed by CurState (a byte offset: 0, 4, 8):
 *   0: battle_shuffleParamByteArray
 *   4: battle_runRepeatingPanelEffect
 *   8: battleObject_freeSlotStep_80E2FE0 */
#define STATE_HANDLERS A_off_80E2F68

/* Call a state handler through its code address. The handler works on the object in r5;
 * r0 and r1 hold the state offset and handler address, as at the original call site. */
static void call_state_handler_t4_0x24_80E2F56(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the object's handler for its current state. */
static void update_object_state(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(STATE_HANDLERS + state);

    call_state_handler_t4_0x24_80E2F56(state, handler);
}

/* t4_0x24_80E2F56(r5 = object) */
Next t4_0x24_80E2F56(void) {
    update_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── battle_shuffleParamByteArray ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_ShuffleByteList_PrimaryRNG_result;
/* register form: generated wrapper: ShuffleByteList_PrimaryRNG has no typed C interface yet */
static inline call_ShuffleByteList_PrimaryRNG_result call_ShuffleByteList_PrimaryRNG(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(ShuffleByteList_PrimaryRNG);
    return (call_ShuffleByteList_PrimaryRNG_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r5, r10; } call_battle_runRepeatingPanelEffect_result;
/* register form: generated wrapper: battle_runRepeatingPanelEffect has no typed C interface yet */
static inline call_battle_runRepeatingPanelEffect_result call_battle_runRepeatingPanelEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runRepeatingPanelEffect);
    return (call_battle_runRepeatingPanelEffect_result){ R5, R10 };
}

/* Offset of the byte list inside the battle object. */
enum { SHUFFLE_LIST_OFFSET = 0x60 };

/* Shuffle the object's byte list (Param2 entries) with the primary RNG, move the
 * object to its update state, then run the repeating panel effect right away. */
static void shuffle_param_byte_array(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 count = object->Param2;

    call_ShuffleByteList_PrimaryRNG(object_addr + SHUFFLE_LIST_OFFSET, count, count);
    object->CurState = CUR_STATE_UPDATE;
    call_battle_runRepeatingPanelEffect(object_addr);
}

/* battle_shuffleParamByteArray(r5 = battle object) */
Next battle_shuffleParamByteArray(void) {
    shuffle_param_byte_array(R5);
    RETURN_TO_CALLER();
}

/* ── battle_runRepeatingPanelEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battle_runRepeatingPanelEffect;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battle_runRepeatingPanelEffect call_object_getCoordinatesForPanels_battle_runRepeatingPanelEffect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battle_runRepeatingPanelEffect){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6; bool c, v; } call_spawn_t1_0x0_EffectObject_result_battle_runRepeatingPanelEffect;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_runRepeatingPanelEffect call_spawn_t1_0x0_EffectObject_battle_runRepeatingPanelEffect(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_runRepeatingPanelEffect){ R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r10; bool z, n, c, v; } call_PlaySoundEffect_result_battle_runRepeatingPanelEffect;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_runRepeatingPanelEffect call_PlaySoundEffect_battle_runRepeatingPanelEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_runRepeatingPanelEffect){ R1, R2, R3, R4, R5, R6, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel-effect object: each tick it counts down its timer. When the timer
 * runs out, it steps to the next panel in its list, spawns an effect there,
 * and plays the effect's sound if it has one. When the list is exhausted,
 * the object is destroyed. */
#define PANEL_LIST_OFFSET_battle_runRepeatingPanelEffect 0x60   /* the panel list lives inside the object */

static void run_repeating_panel_effect(u32 obj) {
    /* Count down; keep waiting while the timer is still running. */
    u16 timer = LD16(obj + oBattleObject_Timer);
    ST16(obj + oBattleObject_Timer, (u16)(timer - 1));
    if (timer != 0)
        return;
    ST16(obj + oBattleObject_Timer, LD16(obj + oBattleObject_Timer2));

    /* Move to the next panel; destroy the object when none are left. */
    u8 panelsLeft = LD8(obj + oBattleObject_Param2);
    u8 nextIndex = (u8)(panelsLeft - 1);
    ST8(obj + oBattleObject_Param2, nextIndex);
    if (panelsLeft == 0) {
        ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
        return;
    }

    /* Panel byte: low 3 bits are the panel index, high nibble the second argument. */
    u8 panel = LD8(obj + PANEL_LIST_OFFSET_battle_runRepeatingPanelEffect + nextIndex);
    call_object_getCoordinatesForPanels_result_battle_runRepeatingPanelEffect pos =
        call_object_getCoordinatesForPanels_battle_runRepeatingPanelEffect(panel & 7, panel >> 4);

    /* Spawn the effect chosen by the object's Param1 (two bytes per entry). */
    u32 z = LD32(obj + oBattleObject_Z);
    u32 effectEntry = A_byte_80E2F48 + ((u32)LD8(obj + oBattleObject_Param1) << 1);
    u8 effectKind = LD8(effectEntry);
    call_spawn_t1_0x0_EffectObject_result_battle_runRepeatingPanelEffect spawned =
        call_spawn_t1_0x0_EffectObject_battle_runRepeatingPanelEffect(pos.r0, pos.r1, z, effectKind);

    /* Play the entry's sound effect, if it has one. */
    u8 soundId = LD8(effectEntry + 1);
    if (soundId != 0)
        call_PlaySoundEffect_battle_runRepeatingPanelEffect(soundId, spawned.r2);
}

Next battle_runRepeatingPanelEffect(void) {
    run_repeating_panel_effect(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_freeSlotStep_80E2FE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_sub_80E2FE0;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_sub_80E2FE0 call_object_freeMemory_sub_80E2FE0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_sub_80E2FE0){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Release the current object's slot (a plain forward to object_freeMemory). */
static void free_current_object(u32 object) {
    call_object_freeMemory_sub_80E2FE0(object);
}

/* battleObject_freeSlotStep_80E2FE0(r5 = object) -> r5 (left as object_freeMemory leaves it) */
Next battleObject_freeSlotStep_80E2FE0(void) {
    free_current_object(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E2FE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; } call_object_spawnType4_result_sub_80E2FE8;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E2FE8 call_object_spawnType4_sub_80E2FE8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E2FE8){ R2, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_object_getPanelsExceptCurrentFiltered_result;
/* register form: generated wrapper: object_getPanelsExceptCurrentFiltered has no typed C interface yet */
static inline call_object_getPanelsExceptCurrentFiltered_result call_object_getPanelsExceptCurrentFiltered(u32 r2, u32 r3, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_getPanelsExceptCurrentFiltered);
    return (call_object_getPanelsExceptCurrentFiltered_result){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; } call_battle_collectMatchingPatternTiles_result;
/* register form: generated wrapper: battle_collectMatchingPatternTiles has no typed C interface yet */
static inline call_battle_collectMatchingPatternTiles_result call_battle_collectMatchingPatternTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_collectMatchingPatternTiles);
    return (call_battle_collectMatchingPatternTiles_result){ R0, R1, R2, R3 };
}

/* Values the adapter writes back: r0 and r1 as the original leaves them, and the caller's r5.
 * The original pops r0, r1 and r5 after the spawn call, so on the early exit they
 * keep their entry values. r2 and r3 come out of the last wrapper call, as in the original. */
typedef struct {
    u32 r0, r1, r5;
} PatternSpawnResult;

/* Spawn a type-4 object (type 0x24). If the spawn fails, return at once.
 * Otherwise set the object's Timer2 to the timer and fill Param2 from either
 * a panel search (bit 7 of selector set) or a pattern-tile collection (bit 7 clear).
 * selector = pattern selector, timer = Timer2 value, spawn_r2..spawn_r4 = spawn arguments,
 * caller = the caller's object (its alliance is read on the tile path). */
static PatternSpawnResult spawn_pattern_object(u32 selector, u32 timer, u32 spawn_r2,
                                               u32 spawn_r3, u32 spawn_r4, u32 caller) {
    PatternSpawnResult out = { selector, timer, caller };
    call_object_spawnType4_result_sub_80E2FE8 spawn;
    u32 object;

    spawn = call_object_spawnType4_sub_80E2FE8(0x24, timer, spawn_r2, spawn_r3, spawn_r4);
    object = spawn.r5;
    if (object == 0)
        return out;

    ST16(object + oBattleObject_Timer2, timer);

    if (selector & 0x80) {
        /* Bit 7 set: look up the 8-byte table entry chosen by bits 0..6 and search for panels. */
        u32 table = A_byte_8019C34 + ((selector & 0x7F) << 3);
        call_object_getPanelsExceptCurrentFiltered_result panels;

        ST16(object + oBattleObject_PanelXY, 0);
        panels = call_object_getPanelsExceptCurrentFiltered(LD32(table), LD32(table + 4),
                                                            object, object + 0x60);
        ST8(object + oBattleObject_Param2, panels.r0);
        out.r0 = panels.r0;
        out.r1 = panels.r1;
    } else {
        /* Bit 7 clear: collect pattern tiles matching the object's parameters and the
         * caller's alliance. The selector is passed as r4. */
        call_battle_collectMatchingPatternTiles_result tiles;

        tiles = call_battle_collectMatchingPatternTiles(
            LD8(object + oBattleObject_Param3),
            LD8(object + oBattleObject_Param4),
            0x10000,
            0,
            selector,
            LD8(caller + oBattleObject_Alliance),
            object + 0x60);
        ST8(object + oBattleObject_Param2, tiles.r0);
        out.r0 = tiles.r0;
        out.r1 = tiles.r1;
    }

    return out;
}

/* sub_80E2FE8(r0..r5) -> r0 r1 r5; r2 r3 are left by the last callee, r4 r6 r7 are preserved. */
Next sub_80E2FE8(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;   /* the original pushes and pops these */
    PatternSpawnResult res = spawn_pattern_object(R0, R1, R2, R3, R4, R5);
    R0 = res.r0;
    R1 = res.r1;
    R5 = res.r5;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t4_0x25_80E309C ── */
/* Call a time-freeze state handler through its code address. As in the original,
 * the handler is entered with r0 = state offset and r1 = its own address. */
static void call_timefreeze_handler_t4_0x25_80E309C(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of a time-freeze attack object. CurState is a byte offset
 * into the handler table: begin, show the chip name, end. */
static void update_timefreeze_object_t4_0x25_80E309C(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E30B0 + state);

    call_timefreeze_handler_t4_0x25_80E309C(state, handler);
}

/* t4_0x25_80E309C(r5 = battle object); registers and flags are left as the handler sets them */
Next t4_0x25_80E309C(void) {
    update_timefreeze_object_t4_0x25_80E309C(R5);
    RETURN_TO_CALLER();
}

/* ── object_dispatchChipNameAction ── */
/* Calls the handler for the object's current chip-name action.
 * The original indexes its handler table with the action as a byte offset, so this does too.
 * The handler gets the action index in r0 and the handler address in r1, as the original's bx sees it. */
static void call_chip_name_handler(u32 handler, u32 action) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_chip_name_action(u32 object) {
    u32 action = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80E30D0 + action);
    call_chip_name_handler(handler, action);
}

/* object_dispatchChipNameAction: 080E30BC-080E30E0 THUMB, bn6f asm31.s:99555
 * Runs the chip-name handler for the battle object in r5. Results are whatever the handler leaves in registers. */
Next object_dispatchChipNameAction(void) {
    dispatch_chip_name_action(R5);
    RETURN_TO_CALLER();
}

/* ── battle_chipCheckPanelAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_chipCheckPanelAhead;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_chipCheckPanelAhead call_object_getFrontDirection_battle_chipCheckPanelAhead(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_chipCheckPanelAhead){ R0 };
}

typedef struct { u32 r0, r2, r3, r5; } call_object_checkPanelParameters_result_battle_chipCheckPanelAhead;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_chipCheckPanelAhead call_object_checkPanelParameters_battle_chipCheckPanelAhead(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_chipCheckPanelAhead){ R0, R2, R3, R5 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_battle_spawnChipPanelObject_result;
/* register form: generated wrapper: battle_spawnChipPanelObject has no typed C interface yet */
static inline call_battle_spawnChipPanelObject_result call_battle_spawnChipPanelObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_spawnChipPanelObject);
    return (call_battle_spawnChipPanelObject_result){ R1, R2, R3, R5, R7 };
}

/* battle_chipCheckPanelAhead: 080E30E0-080E3128 THUMB, bn6f asm31.s:99578
 *
 * Every call below overwrites r4 and r6 with its arguments, and the original
 * restores them with its final pop. The typed body therefore takes their entry
 * values and returns them. Likewise r1 is restored from the stack to panel_y
 * on the no-spawn path, and it must still hold the entry value when no check
 * runs at all.
 *
 * The flags come from the final timer subtraction. Its N/Z/C/V are reproduced
 * with SET_FLAGS_ADD(flag_a, flag_b): ADD(0xFFFFFFFF, timer) when the timer was
 * nonzero (C=1, N=0, Z=(timer==1), V=0), and ADD(0, 0) when it was zero
 * (Z=1, C=0, N=0, V=0). */

typedef struct {
    u32 r0;      /* timer - 1, or 0 when the timer had run out */
    u32 r1;
    u32 r4;      /* entry values, restored */
    u32 r6;
    u32 flag_a;  /* SET_FLAGS_ADD(flag_a, flag_b) */
    u32 flag_b;
} ChipCheckPanelAheadResult;

static ChipCheckPanelAheadResult chip_check_panel_ahead(u32 obj, u32 r1_in, u32 r4_in, u32 r6_in) {
    ChipCheckPanelAheadResult res;
    u32 r1_out = r1_in;
    u32 timer;
    u32 timer_after;

    /* Phase not started yet: look at the panel ahead and spawn a chip panel if one is there. */
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        call_object_getFrontDirection_result_battle_chipCheckPanelAhead dir = call_object_getFrontDirection_battle_chipCheckPanelAhead(obj);
        u32 panel_x = LD8(obj + oBattleObject_PanelX);
        u32 panel_y = LD8(obj + oBattleObject_PanelY);
        u32 target_x = dir.r0 + panel_x;

        call_object_checkPanelParameters_result_battle_chipCheckPanelAhead check =
            call_object_checkPanelParameters_battle_chipCheckPanelAhead(target_x, panel_y, 0x10, 0x0F880080);
        obj = check.r5;
        r1_out = panel_y;   /* the original pops r1 back to panel_y here */

        if (check.r0 != 0) {
            u32 alliance_flip = LD16(obj + oBattleObject_AllianceAndDirectionFlip);
            u32 params = LD32(obj + oBattleObject_Params);
            u32 damage_disabler = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler);
            call_battle_spawnChipPanelObject_result spawn =
                call_battle_spawnChipPanelObject(target_x, panel_y, alliance_flip, 0, params, damage_disabler);
            obj = spawn.r5;
            r1_out = spawn.r1;
        }

        /* Wait 30 frames, then move to the next phase. */
        ST16(obj + oBattleObject_Timer, 0x1E);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    /* Count the timer down; when it runs out, reset the current action. */
    timer = LD16(obj + oBattleObject_Timer);
    timer_after = timer - 1;
    ST16(obj + oBattleObject_Timer, timer_after);
    if (timer != 0) {
        res.r0 = timer_after;
    } else {
        ST8(obj + oBattleObject_CurAction, 0x0C);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
        res.r0 = 0;
    }

    res.r1 = r1_out;
    res.r4 = r4_in;
    res.r6 = r6_in;
    res.flag_a = (timer != 0) ? 0xFFFFFFFFu : 0u;
    res.flag_b = timer;
    return res;
}

Next battle_chipCheckPanelAhead(void) {
    ChipCheckPanelAheadResult res = chip_check_panel_ahead(R5, R1, R4, R6);
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R6 = res.r6;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_spawnChipObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnChipObject;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnChipObject call_object_spawnType4_battle_spawnChipObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnChipObject){ R4, R5, R6, R7 };
}

/* Result of battle_spawnChipObject: the registers the original leaves behind.
 * r0 is the spawned object (0 if none); r1 is the ldrh value on the spawn path,
 * or the panel X on the no-spawn path. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
} ChipSpawnResult;

/* Spawn a chip object and, if it was created, copy its panel position,
 * element, related object and alliance/direction into it. */
static ChipSpawnResult spawn_chip_object_battle_spawnChipObject(u32 panelX, u32 panelY, u32 element,
                                         u32 r3_in, u32 r4_in, u32 relatedObj) {
    /* The original pushes r0-r2,r5 and pops them as r1-r3,r5, so the
     * panel X, panel Y and element arrive shifted by one register. */
    call_object_spawnType4_result_battle_spawnChipObject spawn =
        call_object_spawnType4_battle_spawnChipObject(0x25, panelY, element, r3_in, r4_in);

    ChipSpawnResult out = {
        .r0 = spawn.r5,
        .r1 = panelX,
        .r2 = panelY,
        .r3 = element,
        .r5 = relatedObj,
    };

    if (spawn.r5 == 0)
        return out;

    u32 obj = spawn.r5;
    ST8(obj + oBattleObject_PanelX, panelX);
    ST8(obj + oBattleObject_PanelY, panelY);
    ST8(obj + oBattleObject_Element, element);
    ST32(obj + oBattleObject_RelatedObject1Ptr, relatedObj);

    /* Copy alliance and direction flip from the related object. */
    u32 allianceAndFlip = LD16(relatedObj + oBattleObject_AllianceAndDirectionFlip);
    ST16(obj + oBattleObject_AllianceAndDirectionFlip, allianceAndFlip);

    ST32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler, spawn.r6);
    ST32(obj + oBattleObject_ChipID, spawn.r7);

    out.r1 = allianceAndFlip;
    return out;
}

/* battle_spawnChipObject(r0..r5 = args) -> r0 = spawned object or 0; flags from r0 */
Next battle_spawnChipObject(void) {
    ChipSpawnResult res = spawn_chip_object_battle_spawnChipObject(R0, R1, R2, R3, R4, R5);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── t4_0x27_80E31D8 ── */
/* Call a state handler through its code address, with r0 = state and r1 = handler
 * as the dispatcher leaves them. Everything the handler returns stays in place. */
static void call_state_handler_t4_0x27_80E31D8(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of this time-freeze object: begin, active or end.
 * CurState is a byte offset into the handler table (0, 4, 8). */
static void run_timefreeze_state_t4_0x27_80E31D8(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E31EC + state);

    call_state_handler_t4_0x27_80E31D8(state, handler);
}

/* t4_0x27_80E31D8(r5 = battle object) */
Next t4_0x27_80E31D8(void) {
    run_timefreeze_state_t4_0x27_80E31D8(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchFreezeScreenStep_80E31F8 ── */
/* Freeze-screen step dispatch: picks the handler for the object's current action
 * from the table at A_off_80E320C and calls it. The handler gets r0 = action index,
 * r1 = its own table entry, and r5 = the battle object. Its results are left in the
 * guest registers, and the caller's LR is restored afterward. */
/* register form: the handler is a code address read from a table at run time, so
 * it can only be reached through GUEST_CALL_ADDR, and it expects r0, r1 and r5 set
 * as the original leaves them. */
static void dispatch_freeze_screen_step(u32 battle_object) {
    u32 caller_lr = LR;
    u32 action = LD8(battle_object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80E320C + action);
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    LR = caller_lr;
}

Next battleObject_dispatchFreezeScreenStep_80E31F8(void) {
    dispatch_freeze_screen_step(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_timedSpawnFrontPanelVariant_80E321C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; } call_battle_spawnPairedVariantAtFrontPanel_result;
/* register form: generated wrapper: battle_spawnPairedVariantAtFrontPanel has no typed C interface yet */
static inline call_battle_spawnPairedVariantAtFrontPanel_result call_battle_spawnPairedVariantAtFrontPanel(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnPairedVariantAtFrontPanel);
    return (call_battle_spawnPairedVariantAtFrontPanel_result){ R1, R2, R3, R5, R7 };
}

/* Result of one timer tick. flags_a and flags_b are the operands for
 * SET_FLAGS_ADD: the original's final flags are reproduced by an ADD of them.
 * Countdown path: the original ends on SUBS r0, #1 (old timer - 1), which is
 * the same as CMN old_timer, -1. Expiry path: it ends on MOV r0, #0 (N=0, Z=1),
 * with C and V left from the decrement of an old timer of 0 (C=0, V=0), which
 * is the same as CMN 0, 0. */
typedef struct {
    u32 r0;
    u32 flags_a;
    u32 flags_b;
} TimerTickResult;

/* Spawns the front-panel pair once, then counts the object's timer down.
 * When the timer runs out, the object moves on to action 0xC and phase 0. */
static TimerTickResult battleObject_tickSpawnTimer(u32 obj, u32 r7) {
    TimerTickResult out;
    u32 old_timer;
    u32 new_timer;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, 0x1E);
        call_battle_spawnPairedVariantAtFrontPanel_result spawned =
            call_battle_spawnPairedVariantAtFrontPanel(obj, r7);
        obj = spawned.r5;   /* the callee may change r5 */
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    old_timer = LD16(obj + oBattleObject_Timer);
    new_timer = old_timer - 1;
    ST16(obj + oBattleObject_Timer, new_timer);

    if ((s32)new_timer >= 0) {
        out.r0 = new_timer;
        out.flags_a = old_timer;
        out.flags_b = 0xFFFFFFFF;
        return out;
    }

    /* Expired: old_timer is 0 here. */
    ST8(obj + oBattleObject_CurAction, 0xC);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    out.r0 = 0;
    out.flags_a = old_timer;
    out.flags_b = 0;
    return out;
}

Next battleObject_timedSpawnFrontPanelVariant_80E321C(void) {
    TimerTickResult t = battleObject_tickSpawnTimer(R5, R7);
    R0 = t.r0;
    SET_FLAGS_ADD(t.flags_a, t.flags_b);
    RETURN_TO_CALLER();
}

/* ── sub_80E3242 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E3242;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E3242 call_object_spawnType4_sub_80E3242(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E3242){ R4, R5, R6, R7 };
}

#define SPAWN_TYPE4_OBJECT_ID 0x27

/* What sub_80E3242 leaves in r0, r1, r2, r3 and r5. */
typedef struct {
    u32 object;   /* r0: the spawned object, or 0 if none could be spawned */
    u32 r1;       /* parent's alliance/flip if spawned, else panelX */
    u32 panelY;   /* r2 */
    u32 element;  /* r3 */
    u32 parent;   /* r5 */
} SpawnedChild;

/* Spawn type 4 object 0x27 on the given panel as a child of `parent`, facing the
 * same way and on the same side. The damage and chip ID it receives are the
 * values in r6 and r7 after the spawn call. */
static SpawnedChild spawn_child_object(u32 panelX, u32 panelY, u32 element,
                                       u32 spawnArg3, u32 spawnArg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E3242 spawn =
        call_object_spawnType4_sub_80E3242(SPAWN_TYPE4_OBJECT_ID, panelY, element, spawnArg3, spawnArg4);
    u32 object = spawn.r5;
    SpawnedChild result = { object, panelX, panelY, element, parent_addr };

    if (object != 0) {
        u32 allianceAndFlip;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        allianceAndFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = allianceAndFlip;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawn.r6;
        ST32(object + oBattleObject_ChipID, spawn.r7);
        result.r1 = allianceAndFlip;
    }
    return result;
}

/* sub_80E3242(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn arguments,
 *             r5 = parent object, r6 = damage, r7 = chip ID) -> r0 = object, Z set if none */
Next sub_80E3242(void) {
    SpawnedChild child = spawn_child_object(R0, R1, R2, R3, R4, R5);
    R0 = child.object;
    R1 = child.r1;
    R2 = child.panelY;
    R3 = child.element;
    R5 = child.parent;
    SET_FLAGS_ADD(child.object, 0);
    RETURN_TO_CALLER();
}

/* ── battle_getFirstPanelInFrontByParam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFrontDirection_result_battle_getFirstPanelInFrontByParam;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_getFirstPanelInFrontByParam call_object_getFrontDirection_battle_getFirstPanelInFrontByParam(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_getFirstPanelInFrontByParam){ R0 };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_battle_getFirstPanelInFrontByParam;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_getFirstPanelInFrontByParam call_GetAllianceDependentPanelParamArgs_battle_getFirstPanelInFrontByParam(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_getFirstPanelInFrontByParam){ R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r5; } call_object_getFirstPanelInDirectionFiltered_result;
/* register form: generated wrapper: object_getFirstPanelInDirectionFiltered has no typed C interface yet */
static inline call_object_getFirstPanelInDirectionFiltered_result call_object_getFirstPanelInDirectionFiltered(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_getFirstPanelInDirectionFiltered);
    return (call_object_getFirstPanelInDirectionFiltered_result){ R0, R1, R2, R3, R5 };
}

/* battle_getFirstPanelInFrontByParam: 080E3264-080E3290 THUMB, bn6f asm31.s:99830
 *
 * Finds the first panel in front of a battle object. The search direction is the
 * object's facing direction, and the panel-parameter table at A_off_80E3280 supplies
 * the search arguments for the object's alliance. The original preserves r4 (push/pop),
 * so the caller's r4 is passed in and returned unchanged.
 */

typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
} panel_search_result;

static panel_search_result find_first_panel_in_front(u32 object, u32 entry_r4) {
    u32 direction = call_object_getFrontDirection_battle_getFirstPanelInFrontByParam(object).r0;
    u32 panel_x = LD8(object + oBattleObject_PanelX);
    u32 panel_y = LD8(object + oBattleObject_PanelY);

    /* The literal pool at 080E327C holds A_off_80E3280, so r3 is that address directly. */
    call_GetAllianceDependentPanelParamArgs_result_battle_getFirstPanelInFrontByParam params =
        call_GetAllianceDependentPanelParamArgs_battle_getFirstPanelInFrontByParam(A_off_80E3280, object);

    call_object_getFirstPanelInDirectionFiltered_result found =
        call_object_getFirstPanelInDirectionFiltered(panel_x, panel_y,
                                                     params.r2, params.r3,
                                                     direction);

    panel_search_result result;
    result.r0 = found.r0;
    result.r1 = found.r1;
    result.r2 = found.r2;
    result.r3 = found.r3;
    result.r4 = entry_r4;   /* restored, as the original's pop {r4} does */
    result.r5 = found.r5;
    return result;
}

/* Thin adapter: r5 = battle object in, r0-r3 and r5 = search result out, r4 preserved. */
Next battle_getFirstPanelInFrontByParam(void) {
    panel_search_result found = find_first_panel_in_front(R5, R4);
    R0 = found.r0;
    R1 = found.r1;
    R2 = found.r2;
    R3 = found.r3;
    R5 = found.r5;
    R4 = found.r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPairedVariantAtFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; } call_battle_getFirstPanelInFrontByParam_result;
/* register form: generated wrapper: battle_getFirstPanelInFrontByParam has no typed C interface yet */
static inline call_battle_getFirstPanelInFrontByParam_result call_battle_getFirstPanelInFrontByParam(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getFirstPanelInFrontByParam);
    return (call_battle_getFirstPanelInFrontByParam_result){ R0, R1, R2, R3, R5 };
}

typedef struct { u32 r1, r2, r3, r5; } call_battle_spawnPairedVariantObject_result;
/* register form: generated wrapper: battle_spawnPairedVariantObject has no typed C interface yet */
static inline call_battle_spawnPairedVariantObject_result call_battle_spawnPairedVariantObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnPairedVariantObject);
    return (call_battle_spawnPairedVariantObject_result){ R1, R2, R3, R5 };
}

/* Spawn the paired-variant object on the first panel in front of the object
 * `obj`, if there is one. The spawned object gets the spawner's alliance and
 * params, and its damage value is the spawner's damage plus the halfword at
 * Z16Save. */
static void spawn_paired_variant_at_front_panel(u32 obj, u32 r7) {
    call_battle_getFirstPanelInFrontByParam_result panel =
        call_battle_getFirstPanelInFrontByParam(obj);
    u32 panelX = panel.r0;
    u32 panelY = panel.r1;
    u32 self = panel.r5;

    if (panelX == 0)
        return;

    u32 alliance = LD8(self + oBattleObject_Alliance);
    u32 params = LD32(self + oBattleObject_Params);
    u32 baseDamage = LD32(self + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    u32 bonusDamage = LD16(self + oBattleObject_Z16Save);

    call_battle_spawnPairedVariantObject(panelX, panelY, alliance, bonusDamage,
                                         params, baseDamage + bonusDamage, r7);
}

/* battle_spawnPairedVariantAtFrontPanel(r5 = spawning object, r7 = passed on to the spawn) */
Next battle_spawnPairedVariantAtFrontPanel(void) {
    u32 savedR4 = R4;    /* the spawn call loads r4 and r6 with its arguments; */
    u32 savedR6 = R6;    /* the caller expects both back unchanged */
    spawn_paired_variant_at_front_panel(R5, R7);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── t4_0x28_80E32B8 ── */
/* Battle object task step (task type 0x28): run the handler selected by the
 * object's CurState byte. r5 holds the battle object and r10 passes through
 * to the handler untouched. The table at off_80E32CC holds:
 *   0: battleObject_initSpriteFromRelatedOrParam2_80E32D8
 *   1: battleObject_updateMysteryData_80E336E
 *   2: battle_despawnEnemyObject
 * The handler is entered with r0 = state and r1 = its own address, and
 * whatever it leaves in r5/r8-r12 is what this routine leaves for its
 * caller (the original is a tail call: pop {pc} returns straight to the
 * caller's lr). */

/* register form: the handler address comes out of the state table at run
 * time, so the call must go through its address; the handler receives
 * r0 = state and r1 = handler address, and reads the object (r5) and the
 * pass-through value (r10) directly from the register file. */
static void run_curstate_handler_t4_0x28_80E32B8(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E32CC + state);
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

Next t4_0x28_80E32B8(void) {
    run_curstate_handler_t4_0x28_80E32B8(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteFromRelatedOrParam2_80E32D8 ── */
#define oBattleObject_Param1_battleObject_initSpriteFromRelatedOrParam2_80E32D8 0x4u
#define oBattleObject_CurStateActionPhaseAndPhaseInitialized_battleObject_initSpriteFromRelatedOrParam2_80E32D8 0x8u
#define CUR_STATE_UPDATE_battleObject_initSpriteFromRelatedOrParam2_80E32D8 0x4u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4; } call_enemy_getArmPosition_800F26C_result;
/* register form: generated wrapper: enemy_getArmPosition_800F26C has no typed C interface yet */
static inline call_enemy_getArmPosition_800F26C_result call_enemy_getArmPosition_800F26C(u32 r0) {
    R0 = r0;
    GUEST_CALL(enemy_getArmPosition_800F26C);
    return (call_enemy_getArmPosition_800F26C_result){ R0, R1, R4 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 call_sprite_load_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8){ R4, R5 };
}

typedef struct { u32 r0, r1; bool v; } call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 call_unpackVerActorTyAndAIIdx_800F29C_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8){ R0, R1, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8010DF6_result;
/* register form: generated wrapper: battle_dispatchSpawnHelperByKind_8010DF6 has no typed C interface yet */
static inline call_sub_8010DF6_result call_sub_8010DF6(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battle_dispatchSpawnHelperByKind_8010DF6);
    return (call_sub_8010DF6_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void battle_setExtraVars_impl(u32 object, u32 extraVars);
/* generated wrapper: battle_setExtraVars calls its typed function battle_setExtraVars_impl directly (C values, no guest registers) */
static inline void call_battle_setExtraVars(u32 object, u32 extraVars) {
    battle_setExtraVars_impl(object, extraVars);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 call_sprite_loadAnimationData_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_update_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 call_sprite_update_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 call_sprite_noShadow_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8){ R1 };
}

typedef struct { u32 r1; } call_sprite_hasShadow_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 call_sprite_hasShadow_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8){ R1 };
}

typedef struct { u32 r1; } call_sprite_removeShadow_result;
/* register form: generated wrapper: sprite_removeShadow has no typed C interface yet */
static inline call_sprite_removeShadow_result call_sprite_removeShadow_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_removeShadow);
    return (call_sprite_removeShadow_result){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r1, r2; } call_sprite_setFlip_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 call_sprite_setFlip_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8){ R1, R2 };
}

typedef struct { u32 r3; } call_sprite_setColorShader_result;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result call_sprite_setColorShader_battleObject_initSpriteFromRelatedOrParam2_80E32D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result){ R3 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battleObject_updateMysteryData_80E336E_result;
/* register form: generated wrapper: battleObject_updateMysteryData_80E336E has no typed C interface yet */
static inline call_battleObject_updateMysteryData_80E336E_result call_battleObject_updateMysteryData_80E336E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateMysteryData_80E336E);
    return (call_battleObject_updateMysteryData_80E336E_result){ R5, R8, R9, R10, R11, R12 };
}

/* Initialize a battle object's sprite: either by copying the name ID from a
 * related object (Param1 == 0xFF) or directly from Param2, then configure
 * animation, shadow, palette, flip, and color shader. */
struct battleObject_initSprite_result {
    u32 r5, r8, r9, r10, r11, r12;
};

static struct battleObject_initSprite_result
battleObject_initSprite(u32 obj)
{
    /* Mark the object as having its sprite loaded (set flag bit 2) */
    G(ObjectHeader, obj)->Flags = G(ObjectHeader, obj)->Flags | OBJECT_FLAG_VISIBLE;

    u32 param1 = LD8(obj + oBattleObject_Param1_battleObject_initSpriteFromRelatedOrParam2_80E32D8);

    if (param1 == 0xFF) {
        /* Load by related object's name ID */
        BattleObject *related = G(BattleObject, G(BattleObject, obj)->RelatedObject1Ptr);
        G(BattleObject, obj)->NameID = related->NameID;

        call_enemy_getArmPosition_800F26C_result arm =
            call_enemy_getArmPosition_800F26C(G(BattleObject, obj)->NameID);
        call_sprite_load_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 load = call_sprite_load_battleObject_initSpriteFromRelatedOrParam2_80E32D8(0x80, arm.r0, arm.r1, obj);
        obj = load.r5;

        call_unpackVerActorTyAndAIIdx_800F29C_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 unpacked =
            call_unpackVerActorTyAndAIIdx_800F29C_battleObject_initSpriteFromRelatedOrParam2_80E32D8(G(BattleObject, obj)->NameID);
        call_sub_8010DF6_result df6 = call_sub_8010DF6(unpacked.r0, unpacked.r1, 0, obj);
        obj = df6.r5;

        call_battle_setExtraVars(G(BattleObject, obj)->RelatedObject2Ptr, 1);
    } else {
        /* Load by Param2 sprite index */
        call_sprite_load_result_battleObject_initSpriteFromRelatedOrParam2_80E32D8 load =
            call_sprite_load_battleObject_initSpriteFromRelatedOrParam2_80E32D8(0x80, param1, G(BattleObject, obj)->Param2, obj);
        obj = load.r5;
    }

    /* Set initial animation slot from Param3 */
    u32 anim = G(BattleObject, obj)->Param3;
    G(BattleObject, obj)->CurAnim = anim;
    G(BattleObject, obj)->CurAnimCopy = anim;
    call_sprite_setAnimation_battleObject_initSpriteFromRelatedOrParam2_80E32D8(anim, obj);

    call_sprite_loadAnimationData_battleObject_initSpriteFromRelatedOrParam2_80E32D8(obj);
    call_sprite_update_battleObject_initSpriteFromRelatedOrParam2_80E32D8(obj);

    /* Shadow configuration lives at obj + 0x64 */
    u32 shadow_data = obj + 0x64;
    G(BattleObject, obj)->Timer2 = LD16(shadow_data);

    if (!LD8(shadow_data + 2)) {
        call_sprite_noShadow_battleObject_initSpriteFromRelatedOrParam2_80E32D8(obj);
    } else {
        call_sprite_hasShadow_battleObject_initSpriteFromRelatedOrParam2_80E32D8(obj);
        if (!LD8(shadow_data + 3))
            call_sprite_removeShadow_battleObject_initSpriteFromRelatedOrParam2_80E32D8(obj);
    }

    /* Apply palette, flip, clear action timer, set color shader */
    call_sprite_setPalette_battleObject_initSpriteFromRelatedOrParam2_80E32D8(LD32(obj + (oBattleObject_ExtraVars + 0x10)), obj);
    call_sprite_setFlip_battleObject_initSpriteFromRelatedOrParam2_80E32D8(G(BattleObject, obj)->Param4, obj);
    G(BattleObject, obj)->Timer = 0;
    call_sprite_setColorShader_battleObject_initSpriteFromRelatedOrParam2_80E32D8(LD32(obj + oBattleObject_ExtraVars), obj);

    /* Transition to the update phase */
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized_battleObject_initSpriteFromRelatedOrParam2_80E32D8, CUR_STATE_UPDATE_battleObject_initSpriteFromRelatedOrParam2_80E32D8);

    call_battleObject_updateMysteryData_80E336E_result mystery =
        call_battleObject_updateMysteryData_80E336E(obj);

    return (struct battleObject_initSprite_result){
        .r5  = mystery.r5,
        .r8  = mystery.r8,
        .r9  = mystery.r9,
        .r10 = mystery.r10,
        .r11 = mystery.r11,
        .r12 = mystery.r12,
    };
}

/* register form: the original saves and restores r7 around its whole body (push {r7,lr} ...
 * pop {r7,pc}), and battleObject_updateMysteryData_80E336E, its last call, may change r7 */
static struct battleObject_initSprite_result battleObject_initSprite_keeping_r7(u32 obj) {
    u32 saved_r7 = R7;
    struct battleObject_initSprite_result res = battleObject_initSprite(obj);
    R7 = saved_r7;
    return res;
}

/* battleObject_initSpriteFromRelatedOrParam2_80E32D8(r5 = battle object, r10) */
Next battleObject_initSpriteFromRelatedOrParam2_80E32D8(void) {
    struct battleObject_initSprite_result res = battleObject_initSprite_keeping_r7(R5);
    R5  = res.r5;
    R8  = res.r8;
    R9  = res.r9;
    R10 = res.r10;
    R11 = res.r11;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateMysteryData_80E336E ── */
#define oBattleObject_CurStateActionPhaseAndPhaseInitialized_battleObject_updateMysteryData_80E336E 0x8u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_result_battleObject_updateMysteryData_80E336E;
/* register form: generated wrapper: GetBattleNaviStatsByte has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_result_battleObject_updateMysteryData_80E336E call_GetBattleNaviStatsByte_battleObject_updateMysteryData_80E336E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetBattleNaviStatsByte);
    return (call_GetBattleNaviStatsByte_result_battleObject_updateMysteryData_80E336E){ R0, R6 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isPaused_result;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result call_battle_isPaused(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_despawnEnemyObject_result;
/* register form: generated wrapper: battle_despawnEnemyObject has no typed C interface yet */
static inline call_battle_despawnEnemyObject_result call_battle_despawnEnemyObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_despawnEnemyObject);
    return (call_battle_despawnEnemyObject_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5; } call_sprite_update_result_battleObject_updateMysteryData_80E336E;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_updateMysteryData_80E336E call_sprite_update_battleObject_updateMysteryData_80E336E(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_updateMysteryData_80E336E){ R2, R3, R4, R5 };
}

/* Destroy the mystery-data object: mark it for removal and run the despawn routine. */
static void despawn_mystery_object(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    call_battle_despawnEnemyObject(obj_addr);
}

/* Advance one mystery-data battle object each frame:
 * check alliance / related-action gates, tick the timer, and flash
 * the sprite visibility flag (bit 1) on 4-frame boundaries. */
static void update_mystery_data(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Gate 1: ExtraVars[3] == 1 → navi stat byte for this alliance must be in [0x0B, 0x18] */
    if (LD32(obj_addr + oBattleObject_ExtraVars + 0xC) == 1) {
        u32 alliance = obj->Alliance;
        u32 stat = call_GetBattleNaviStatsByte_battleObject_updateMysteryData_80E336E(alliance, 0x2C).r0;
        if (stat < 0xB || stat > 0x18) {
            despawn_mystery_object(obj_addr);
            return;
        }
    }

    /* Gate 2: ExtraVars[3] == 2 → related object's current action must be >= 0x10 */
    if (LD32(obj_addr + oBattleObject_ExtraVars + 0xC) == BATTLE_OBJ_EXTRA_ATTACK_STEP) {
        BattleObject *related = G(BattleObject, obj->RelatedObject1Ptr);
        if ((u32)related->CurAction < CUR_ACTION_PLAY_ANIM_WAIT) {
            despawn_mystery_object(obj_addr);
            return;
        }
    }

    /* Skip frame update while the battle is not paused (Z set = paused → continue). */
    if (!call_battle_isPaused().z)
        return;

    /* Tick the timer; destroy the object once it reaches the configured duration. */
    u32 new_timer = (u32)obj->Timer + 1;
    if ((s32)new_timer >= (s32)obj->Timer2) {
        despawn_mystery_object(obj_addr);
        return;
    }

    /* Timer still in range: store it and advance the sprite. */
    obj->Timer = new_timer;
    u32 updated_obj = call_sprite_update_battleObject_updateMysteryData_80E336E(obj_addr).r5;

    /* Make the object visible (set header flag bit 1). */
    G(ObjectHeader, updated_obj)->Flags = G(ObjectHeader, updated_obj)->Flags | OBJECT_FLAG_VISIBLE;

    /* ExtraVars[2] nonzero suppresses the visibility toggle. */
    if (LD32(updated_obj + oBattleObject_ExtraVars + 8) != 0)
        return;

    /* Flash off every 4 frames: only clear bit 1 when timer bit 1 is 0. */
    if (G(BattleObject, updated_obj)->Timer & BATTLE_OBJECT_TIMER_BRIEF_WAIT)
        return;
    G(ObjectHeader, updated_obj)->Flags = G(ObjectHeader, updated_obj)->Flags & ~2u;
}

/* battleObject_updateMysteryData_80E336E(r5 = battle object) */
Next battleObject_updateMysteryData_80E336E(void) {
    update_mystery_data(R5);
    RETURN_TO_CALLER();
}

/* ── battle_despawnEnemyObject ── */
#define oBattleObject_Param1_battle_despawnEnemyObject 0x4u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool v; } call_unpackVerActorTyAndAIIdx_800F29C_result;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result call_unpackVerActorTyAndAIIdx_800F29C(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result){ R0, R1, OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8011044_result;
/* register form: generated wrapper: battle_runObjectTeardownByNameID has no typed C interface yet */
static inline call_sub_8011044_result call_sub_8011044(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_runObjectTeardownByNameID);
    return (call_sub_8011044_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battle_despawnEnemyObject;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battle_despawnEnemyObject call_object_freeMemory_battle_despawnEnemyObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battle_despawnEnemyObject){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Despawn an enemy's battle object (r5 = object).
 *
 * If the object's Param1 is 0xFF it is chained to a related object; set that
 * object's "clean up with owner" flag (bit 2) so it is removed as well.
 * Then unpack the version-specific actor type / AI index from the object's
 * NameID, run the actor-slot bookkeeping (battle_runObjectTeardownByNameID), and finally free the
 * object's memory. Register and flag state on return is exactly what
 * object_freeMemory leaves behind; battle_runObjectTeardownByNameID's r4-r12 results are likewise
 * left in place by its wrapper, so nothing needs to be copied through here. */
static void despawn_enemy_object(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    if (obj->Param1 == 0xFF) {
        BattleObject *related = G(BattleObject, obj->RelatedObject2Ptr);
        if (related != 0)
            related->Flags = related->Flags | OBJECT_FLAG_PAUSE_UPDATE;
    }

    call_unpackVerActorTyAndAIIdx_800F29C_result ids =
        call_unpackVerActorTyAndAIIdx_800F29C(obj->NameID);
    call_sub_8011044_result slot = call_sub_8011044(ids.r0, ids.r1, obj_addr);
    call_object_freeMemory_battle_despawnEnemyObject(slot.r5);
}

Next battle_despawnEnemyObject(void) {
    despawn_enemy_object(R5);
    RETURN_TO_CALLER();
}

/* ── spawnIllusionObject_80E33FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5; } call_object_spawnType4_result_spawnIllusionObject_80E33FA;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_spawnIllusionObject_80E33FA call_object_spawnType4_spawnIllusionObject_80E33FA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_spawnIllusionObject_80E33FA){ R1, R2, R3, R4, R5 };
}

/* Registers the original leaves behind after spawning an illusion object. */
typedef struct {
    u32 r0, r1, r2, r3, r5;
} illusion_spawn_result;

/* Spawn a 0x28-byte object of type 4. If the spawn returns NULL, nothing is written.
 * Otherwise the new object links to the parent, copies the parent's alliance,
 * stores the two extra vars and sets header flag 4. */
static illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4,
                                                   u32 parent_addr, u32 extra0, u32 extra1) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_spawnIllusionObject_80E33FA spawned = call_object_spawnType4_spawnIllusionObject_80E33FA(0x28, r1, r2, r3, r4);
    u32 object = spawned.r5;

    illusion_spawn_result out;
    out.r0 = object;
    out.r1 = spawned.r1;
    out.r2 = spawned.r2;
    out.r3 = spawned.r3;
    out.r5 = parent_addr;              /* the original restores its saved r5 (the parent) */

    if (object == 0)
        return out;

    G(BattleObject, object)->RelatedObject1Ptr = parent_addr;
    ST32(object + oBattleObject_ExtraVars, extra0);
    ST32(object + oBattleObject_ExtraVars + 4, extra1);
    G(BattleObject, object)->Alliance = parent->Alliance;

    /* Set bit 2 in the object's header flags. */
    u8 flags = G(ObjectHeader, object)->Flags | OBJECT_FLAG_PAUSE_UPDATE;
    G(ObjectHeader, object)->Flags = flags;
    out.r1 = flags;
    out.r2 = 4;
    return out;
}

/* spawnIllusionObject_80E33FA(r1..r4 = spawn args, r5 = parent, r6/r7 = extra vars)
 * -> r0 = new object or 0, r1/r2/r3 as left by the spawn, r5 = parent. */
Next spawnIllusionObject_80E33FA(void) {
    illusion_spawn_result res = spawn_illusion_object(R1, R2, R3, R4, R5, R6, R7);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_objectSetExtraVar3_80E341E ── */
/* Store a value into a battle object's scratch slot 3 of its extra-vars block
 * (used by the AI as a general-purpose memory cell). Slot 3 sits at offset 0xC,
 * which is the field oAIState_Unk_0c in the AI state layout. */
void battle_object_set_extra_var_c(u32 object_addr, u32 value) {
    BattleObject *object = G(BattleObject, object_addr);
    ST32(object_addr + oBattleObject_ExtraVars + oAIState_Unk_0c, value);
}

/* battle_objectSetExtraVar3_80E341E(r0 = object, r1 = value) -> void */
Next battle_objectSetExtraVar3_80E341E(void) {
    battle_object_set_extra_var_c(R0, R1);
    RETURN_TO_CALLER();
}

/* ── t4_0x29_80E342C ── */
/* Call a state handler through its code address. The handler receives the state
 * offset in r0 and its own address in r1, as in the original dispatch. */
static void call_state_handler_t4_0x29_80E342C(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Time-freeze object update: run the handler for the object's current state
 * (begin the time freeze, execute the current action, or end the time freeze).
 * CurState is a byte offset into the table of handler pointers. */
static void run_timefreeze_state_t4_0x29_80E342C(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E3440 + state);

    call_state_handler_t4_0x29_80E342C(state, handler);
}

/* t4_0x29_80E342C(r5 = battle object); registers and flags are left as the handler leaves them */
Next t4_0x29_80E342C(void) {
    run_timefreeze_state_t4_0x29_80E342C(R5);
    RETURN_TO_CALLER();
}

/* ── object_execCurAction ── */
/* Call one attack-action handler through its code address. r0 and r1 hold the action offset
 * and the handler address, as the original leaves them on entry to the handler. */
static void call_action_handler_object_execCurAction(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the object's action: dim the screen, draw the chip name,
 * battleObject_runTimedFieldSpawnState_80E3470, then undim the screen. CurAction is a byte offset into the handler table.
 * Whatever the handler leaves in the registers and flags is this function's result. */
static void exec_cur_action(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E3460 + action);

    call_action_handler_object_execCurAction(action, handler);
}

/* object_execCurAction(r5 = battle object) */
Next object_execCurAction(void) {
    exec_cur_action(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runTimedFieldSpawnState_80E3470 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7; } call_battleObject_spawnFieldObject4c_80CDF60_result;
/* register form: generated wrapper: battleObject_spawnFieldObject4c_80CDF60 has no typed C interface yet */
static inline call_battleObject_spawnFieldObject4c_80CDF60_result call_battleObject_spawnFieldObject4c_80CDF60(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battleObject_spawnFieldObject4c_80CDF60);
    return (call_battleObject_spawnFieldObject4c_80CDF60_result){ R1, R2, R3, R5, R7 };
}

/* Result of one tick of a timed field-spawn state.
 * remaining:    the decremented timer, which the original also leaves in r0.
 * timer_before: the timer value before the decrement; the N/Z/C/V flags come from it. */
typedef struct {
    u32 remaining;
    u32 timer_before;
} TimerTick_battleObject_runTimedFieldSpawnState_80E3470;

/* Ticks the timed field-spawn state of the battle object at `obj`.
 * On the first tick it arms a 0x78-frame timer and spawns one field object.
 * When the timer runs out it moves the object to action 0xC and clears its phase. */
static TimerTick_battleObject_runTimedFieldSpawnState_80E3470 battleObject_tickTimedFieldSpawn(u32 obj, u32 param_r1, u32 param_r2, u32 param_r4) {
    TimerTick_battleObject_runTimedFieldSpawnState_80E3470 tick;
    u32 decremented;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, 0x78);

        u32 alliance = LD8(obj + oBattleObject_Alliance);
        u32 counterDisabler = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler);
        u32 z16 = LD16(obj + oBattleObject_Z16Save);
        call_battleObject_spawnFieldObject4c_80CDF60(alliance, param_r1, param_r2, z16, param_r4, counterDisabler + z16);

        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    tick.timer_before = LD16(obj + oBattleObject_Timer);
    decremented = tick.timer_before - 1;
    ST16(obj + oBattleObject_Timer, decremented);

    if ((s32)decremented >= 0) {
        /* Timer still running. */
        tick.remaining = decremented;
        return tick;
    }

    /* Timer expired: switch to action 0xC and clear the phase. */
    ST8(obj + oBattleObject_CurAction, 0xC);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    tick.remaining = 0;
    return tick;
}

/* battleObject_runTimedFieldSpawnState_80E3470: 080E3470-080E349E THUMB
 * r6 is saved on entry and restored after the call, because the spawn wrapper
 * overwrites it (the original pushes and pops it).
 * Flags: CMP(timer_before, 1) gives C and V for both outcomes. NZ(remaining) then
 * fixes N and Z while keeping C and V (0 on expiry, t-1 otherwise). */
Next battleObject_runTimedFieldSpawnState_80E3470(void) {
    u32 entry_r6 = R6;
    TimerTick_battleObject_runTimedFieldSpawnState_80E3470 tick = battleObject_tickTimedFieldSpawn(R5, R1, R2, R4);
    R6 = entry_r6;
    R0 = tick.remaining;
    SET_FLAGS_CMP(tick.timer_before, 1);
    SET_FLAGS_NZ(tick.remaining);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelChildObject_80E349E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E349E;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E349E call_object_spawnType4_sub_80E349E(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E349E){ R4, R5, R6, R7 };
}

/* Type-4 object spawned by this function. */
#define SPAWNED_OBJECT_ID 0x29

typedef struct {
    u32 object;   /* the spawned object, 0 if none could be spawned (r0) */
    u32 r1;       /* the parent's alliance if spawned, else panel_x unchanged */
    u32 panel_y;  /* handed back in r2 */
    u32 element;  /* handed back in r3 */
    u32 parent;   /* the spawning object, restored to r5 */
} SpawnChildResult;

/* Spawn type-4 object 0x29 on a panel as a child of `parent`, giving it the parent's
 * alliance and the given element, damage word and chip ID (the latter two in r6/r7). */
static SpawnChildResult spawn_child_object_sub_80E349E(u32 panel_x, u32 panel_y, u32 element,
                                           u32 spawn_r3, u32 spawn_r4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E349E spawned =
        call_object_spawnType4_sub_80E349E(SPAWNED_OBJECT_ID, panel_y, element, spawn_r3, spawn_r4);
    u32 object = spawned.r5;
    SpawnChildResult result = { object, panel_x, panel_y, element, parent_addr };

    if (object != 0) {
        u32 alliance;

        G(BattleObject, object)->PanelX = panel_x;
        G(BattleObject, object)->PanelY = panel_y;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        alliance = parent->Alliance;
        G(BattleObject, object)->Alliance = alliance;
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
        result.r1 = alliance;
    }
    return result;
}

/* battleObject_spawnPanelChildObject_80E349E(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent, r6 = damage, r7 = chip ID)
 * -> r0 = spawned object (flags from it) */
Next battleObject_spawnPanelChildObject_80E349E(void) {
    SpawnChildResult result = spawn_child_object_sub_80E349E(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panel_y;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0);
    RETURN_TO_CALLER();
}

/* ── battleTrapObjectMaybe_80E34C0 ── */
/* Run the handler for the trap object's current state. All three handlers are
 * time-freeze steps (begin, screen dim update, end). */
static void call_trap_state_handler(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Dispatch on CurState, which is a byte offset into the handler table. */
static void update_trap_object(u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    u32 state = battleObject->CurState;
    u32 handler = LD32(A_off_80E34D4 + state);

    call_trap_state_handler(state, handler);
}

/* battleTrapObjectMaybe_80E34C0(r5 = battle object) */
Next battleTrapObjectMaybe_80E34C0(void) {
    update_trap_object(R5);
    RETURN_TO_CALLER();
}

/* ── object_screenDimUpdate ── */
/* Run one screen-dim step handler through its jump-table address.
 * The handler is entered with r0 = action offset and r1 = its own address, as in the original. */
static void run_screen_dim_step(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Advance the screen-dim sequence of a battle object: dim the screen, use the chip,
 * wait 60 frames, then undim. CurAction is a byte offset into the handler table
 * (0, 4, 8, 12). */
static void screen_dim_update(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E34F4 + action);

    run_screen_dim_step(action, handler);
}

/* object_screenDimUpdate(r5 = battle object) */
Next object_screenDimUpdate(void) {
    screen_dim_update(R5);
    RETURN_TO_CALLER();
}

/* ── battle_wait60ThenEndPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool v; } call_battle_clearImpactSlot_result_battle_wait60ThenEndPhase;
/* register form: generated wrapper: battle_clearImpactSlot has no typed C interface yet */
static inline call_battle_clearImpactSlot_result_battle_wait60ThenEndPhase call_battle_clearImpactSlot_battle_wait60ThenEndPhase(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearImpactSlot);
    return (call_battle_clearImpactSlot_result_battle_wait60ThenEndPhase){ R2, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r5, r8, r9, r10, r11, r12; } call_battle_dispatchByParam1_result;
/* register form: generated wrapper: battle_dispatchByParam1 has no typed C interface yet */
static inline call_battle_dispatchByParam1_result call_battle_dispatchByParam1(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchByParam1);
    return (call_battle_dispatchByParam1_result){ R0, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_battle_setAllianceRecord_802CE8A_result;
/* register form: generated wrapper: battle_setAllianceRecord_802CE8A has no typed C interface yet */
static inline call_battle_setAllianceRecord_802CE8A_result call_battle_setAllianceRecord_802CE8A(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battle_setAllianceRecord_802CE8A);
    return (call_battle_setAllianceRecord_802CE8A_result){ R5 };
}

/* battle_wait60ThenEndPhase (080E3504): on the first frame of a phase, reset the
 * 60-frame timer, clear the impact slot, and record the alliance result. Every frame,
 * count the timer down; when it runs out, move the object to action 0xC and clear its phase.
 * The callees may leave r5 pointing elsewhere, so the object pointer follows their r5.
 * Returns the object pointer to leave in r5. */
static u32 wait60_then_end_phase(u32 obj) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, 0x3C);
        call_battle_clearImpactSlot_battle_wait60ThenEndPhase(LD8(obj + oBattleObject_Alliance));

        call_battle_dispatchByParam1_result dispatch = call_battle_dispatchByParam1(obj);
        obj = dispatch.r5;
        u32 allianceResult = dispatch.r0;

        call_battle_setAllianceRecord_802CE8A_result record = call_battle_setAllianceRecord_802CE8A(
            LD32(obj + oBattleObject_RelatedObject1Ptr),
            LD16(obj + oBattleObject_ChipID),
            LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler),
            LD16(obj + oBattleObject_Z16Save),
            allianceResult);
        obj = record.r5;

        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    /* Count the timer down. It has run out when the new value goes negative. */
    s32 timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u16)timer);
    if (timer >= 0)
        return obj;

    ST8(obj + oBattleObject_CurAction, 0xC);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    return obj;
}

/* battle_wait60ThenEndPhase: r5 = battle object. The original pushes and pops r4 and r6,
 * so restore them after the callees have used them. r5 is the object pointer. */
Next battle_wait60ThenEndPhase(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    R5 = wait60_then_end_phase(R5);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── spawnBattleTrapMaybe_80E353E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_spawnBattleTrapMaybe_80E353E;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_spawnBattleTrapMaybe_80E353E call_object_spawnType4_spawnBattleTrapMaybe_80E353E(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_spawnBattleTrapMaybe_80E353E){ R4, R5, R6, R7 };
}

#define TRAP_OBJECT_ID 0x2A

/* Spawn a battle trap (type 4 object 0x2A) on the given panel, owned by `parent`.
 * The trap takes its parent's alliance, plus the damage word and chip ID that are
 * in r6/r7 after the spawn. r1-r4 of the spawn call are passed through to it.
 * Returns the new object, or 0 if none could be spawned. */
static u32 spawn_battle_trap(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                             u32 spawnArg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_spawnBattleTrapMaybe_80E353E spawned =
        call_object_spawnType4_spawnBattleTrapMaybe_80E353E(TRAP_OBJECT_ID, panelY, element, spawnArg3, spawnArg4);
    u32 trap = spawned.r5;

    if (trap != 0) {
        G(BattleObject, trap)->PanelX = panelX;
        G(BattleObject, trap)->PanelY = panelY;
        G(BattleObject, trap)->Element = element;
        G(BattleObject, trap)->RelatedObject1Ptr = parent_addr;
        G(BattleObject, trap)->Alliance = parent->Alliance;
        G(BattleObject, trap)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(trap + oBattleObject_ChipID, spawned.r7);
    }
    return trap;
}

/* spawnBattleTrapMaybe_80E353E(r0 = panel X, r1 = panel Y, r2 = element, r3, r4,
 * r5 = parent object, r6 = damage, r7 = chip ID) -> r0 = trap or 0, r3 = element,
 * r4 as left by the spawn, r5 = parent object */
Next spawnBattleTrapMaybe_80E353E(void) {
    u32 element = R2;
    u32 parent = R5;
    R0 = spawn_battle_trap(R0, R1, element, R3, R4, parent);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchByParam1 ── */
/* Calls the handler through a code address (mov lr, pc; bx rN).
 * r0 is set to r0_value first, as the original's lsl result is what the handler receives.
 * Returns the handler's R0. */
/* register form: call through a code address from the jump table */
static u32 call_dispatch_target_battle_dispatchByParam1(u32 r0_value, u32 target) {
    R0 = r0_value;
    GUEST_CALL_ADDR(target);
    return R0;
}

/* The object's Param1 selects a handler from a table of code addresses.
 * Handler index 0 is battleObject_spawnRelatedFromStoredParams; 1..5 use sub_80E359E.
 * Returns the handler's R0. */
static u32 battle_dispatch_by_param1(u32 battle_object) {
    u32 table_offset = (u32)LD8(battle_object + oBattleObject_Param1) << 2;
    u32 handler = LD32(A_off_80E3574 + table_offset);
    return call_dispatch_target_battle_dispatchByParam1(table_offset, handler);
}

/* battle_dispatchByParam1(r5 = battle object) -> r0 */
Next battle_dispatchByParam1(void) {
    R0 = battle_dispatch_by_param1(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnRelatedFromStoredParams_80E358C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleObject_spawnRelatedObject4d_80CE0EC_result;
/* register form: generated wrapper: battleObject_spawnRelatedObject4d_80CE0EC has no typed C interface yet */
static inline call_battleObject_spawnRelatedObject4d_80CE0EC_result call_battleObject_spawnRelatedObject4d_80CE0EC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_spawnRelatedObject4d_80CE0EC);
    return (call_battleObject_spawnRelatedObject4d_80CE0EC_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run battleObject_spawnRelatedObject4d_80CE0EC on behalf of this battle object, passing it the object's related
 * object, element, damage word, chip ID and params. r1 and r3 go through from the
 * caller unchanged. All result registers and flags are the ones battleObject_spawnRelatedObject4d_80CE0EC leaves. */
static void forward_object_to_sub_80CE0EC(u32 obj_addr, u32 r1, u32 r3) {
    BattleObject *obj = G(BattleObject, obj_addr);
    BattleObject *related_object = G(BattleObject, obj->RelatedObject1Ptr);
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
    u32 chip_id = LD32(obj_addr + oBattleObject_ChipID);
    u32 params = obj->Params;

    call_battleObject_spawnRelatedObject4d_80CE0EC((uintptr_t)related_object, r1, element, r3, params, obj_addr, damage, chip_id);
}

/* battleObject_spawnRelatedFromStoredParams_80E358C(r1, r3, r5 = battle object) */
Next battleObject_spawnRelatedFromStoredParams_80E358C(void) {
    forward_object_to_sub_80CE0EC(R5, R1, R3);
    RETURN_TO_CALLER();
}

/* ── sub_80E359E ── */
/* Stub routine: always reports 0 (does nothing else). */
static u32 return_zero(void) {
    return 0;
}

/* sub_80E359E() -> r0 */
Next sub_80E359E(void) {
    R0 = return_zero();
    RETURN_TO_CALLER();
}

/* ── t4_0x2b_80E35A4 ── */
/* Call a state handler through its code address. The original leaves the state
 * offset in r0 and the handler address in r1 on entry to the handler. */
static void call_state_handler_t4_0x2b_80E35A4(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Time-freeze attack object: run the handler for its current state
 * (begin the time freeze, perform the attack, end the time freeze).
 * CurState is a byte offset into the handler table (0, 4 or 8). */
static void run_timefreeze_state_t4_0x2b_80E35A4(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E35B8 + state);

    call_state_handler_t4_0x2b_80E35A4(state, handler);
}

/* t4_0x2b_80E35A4(r5 = battle object); results are whatever the state handler leaves. */
Next t4_0x2b_80E35A4(void) {
    run_timefreeze_state_t4_0x2b_80E35A4(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runDimChipNameSequence_80E35C4 ── */
/* Call one dim-screen action handler. The original leaves the action offset in r0 and the
 * handler address in r1 on entry to the handler; its registers and flags go back to our caller. */
static void call_action_handler_sub_80E35C4(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the screen-dimming chip intro for this battle object:
 * dim the screen, draw the chip name, run sub_80E35E8, then undim the screen.
 * CurAction is a byte offset into the handler table (0, 4, 8, 12). */
static void run_dim_screen_action_sub_80E35C4(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E35D8 + action);

    call_action_handler_sub_80E35C4(action, handler);
}

/* battleObject_runDimChipNameSequence_80E35C4(r5 = battle object); outputs are whatever the action handler leaves */
Next battleObject_runDimChipNameSequence_80E35C4(void) {
    run_dim_screen_action_sub_80E35C4(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E35E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r7, r10; } call_sub_80E362C_result;
/* register form: generated wrapper: sub_80E362C has no typed C interface yet */
static inline call_sub_80E362C_result call_sub_80E362C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80E362C);
    return (call_sub_80E362C_result){ R1, R2, R3, R5, R7, R10 };
}

/* Result of one timer tick: the value r0 holds on return, and the timer value
 * before the decrement, which is what the final SUBS compared against 1. */
typedef struct {
    u32 result;
    u32 timer_before;
} PhaseTickResult;

/* Phase tick for a battle object. On the first tick of a phase, sets a 60-frame
 * timer and runs the sub_80E362C setup once. Then counts the timer down. When it
 * reaches zero, switches the object to action 0x0C and clears its phase. */
static PhaseTickResult battle_object_phase_tick(u32 obj) {
    PhaseTickResult out;
    u32 timer;

    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        ST16(obj + oBattleObject_Timer, 0x3C);
        call_sub_80E362C(obj);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    timer = LD16(obj + oBattleObject_Timer);
    out.timer_before = timer;
    out.result = timer - 1;
    ST16(obj + oBattleObject_Timer, (u16)(timer - 1));

    if (timer != 0) {
        return out;
    }

    /* Timer ran out: move to action 0x0C and clear the phase. */
    ST8(obj + oBattleObject_CurAction, 0xC);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    out.result = 0;
    return out;
}

/* sub_80E35E8(r5 = battle object) -> r0; flags as the final SUBS/MOVS left them */
Next sub_80E35E8(void) {
    PhaseTickResult t = battle_object_phase_tick(R5);
    R0 = t.result;
    SET_FLAGS_CMP(t.timer_before, 1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_copyObjectIdentityFields ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_spawnBattleObjectTypeFour_result;
/* register form: generated wrapper: spawnBattleObjectTypeFour has no typed C interface yet */
static inline call_spawnBattleObjectTypeFour_result call_spawnBattleObjectTypeFour(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawnBattleObjectTypeFour);
    return (call_spawnBattleObjectTypeFour_result){ R4, R5, R6, R7 };
}

/* Object-type-four id spawned by this routine. */
#define COPY_IDENTITY_OBJECT_ID 0x2B

/* Spawn type-four object 0x2B and give it the identity of its parent: the element,
 * a link back to the parent, the parent's alliance, and the damage and chip ID
 * values left in r6/r7. Returns the new object, or 0 if none could be spawned. */
static u32 spawn_with_parent_identity(u32 spawn_r1, u32 element, u32 spawn_r3,
                                      u32 spawn_r4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_spawnBattleObjectTypeFour_result spawned =
        call_spawnBattleObjectTypeFour(COPY_IDENTITY_OBJECT_ID, spawn_r1, element, spawn_r3, spawn_r4);
    u32 object = spawned.r5;

    if (object != 0) {
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;
        G(BattleObject, object)->Alliance = parent->Alliance;
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
    }
    return object;
}

/* battle_copyObjectIdentityFields(r1, r2, r3 = spawn arguments (r2 is also the element),
 * r4 = spawn argument, r5 = parent object) -> r0 = new object or 0.
 * r4, r6, r7 are left as the spawn leaves them; r5 is restored to the parent. */
Next battle_copyObjectIdentityFields(void) {
    u32 parent = R5;
    R0 = spawn_with_parent_identity(R1, R2, R3, R4, parent);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── sub_80E362C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_object_getPanelDataOffset_result_sub_80E362C;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_sub_80E362C call_object_getPanelDataOffset_sub_80E362C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_sub_80E362C){ R0, R3 };
}

typedef struct { u32 r2, r5, r6, r10; } call_PlaySoundEffect_result_sub_80E362C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80E362C call_PlaySoundEffect_sub_80E362C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80E362C){ R2, R5, R6, R10 };
}

typedef struct { u32 r2, r5; } call_object_spawnDimmingCollisionRegion_result_sub_80E362C;
/* register form: generated wrapper: object_spawnDimmingCollisionRegion has no typed C interface yet */
static inline call_object_spawnDimmingCollisionRegion_result_sub_80E362C call_object_spawnDimmingCollisionRegion_sub_80E362C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnDimmingCollisionRegion);
    return (call_object_spawnDimmingCollisionRegion_result_sub_80E362C){ R2, R5 };
}

typedef struct { u32 r1, r2, r3, r5; } call_sub_80E2FE8_result;
/* register form: generated wrapper: sub_80E2FE8 has no typed C interface yet */
static inline call_sub_80E2FE8_result call_sub_80E2FE8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_80E2FE8);
    return (call_sub_80E2FE8_result){ R1, R2, R3, R5 };
}

#define PANEL_FIRST_X     1
#define PANEL_LAST_X      6
#define PANEL_FIRST_Y     1
#define PANEL_LAST_Y      3
#define PANEL_COUNT       18
#define SPAWN_PARAMS_SIZE 8   /* bytes per element in byte_80E36EC */

/* What the attack leaves in r1 and r2 */
typedef struct {
    u32 r1;
    u32 r2;
} PanelAttackRegs;

/* Elemental field attack: spawn a dimming hit region on every panel whose flags match
 * the attacker's alliance mask, with a sound and a follow-up effect if any panel matched. */
static PanelAttackRegs attack_matching_panels(u32 obj) {
    u8 targets[PANEL_COUNT];          /* packed panel positions: x | (y << 4) */
    s32 targetCount = 0;
    u32 panelFlags = 0;
    u32 targetMask = LD32(A_byte_80E36E4 + LD8(obj + oBattleObject_Alliance) * 4);
    u32 soundId;
    u32 spawnR2 = 0;
    PanelAttackRegs regs;

    /* collect the matching panels, column by column */
    for (s32 x = PANEL_FIRST_X; x <= PANEL_LAST_X; x++) {
        for (s32 y = PANEL_FIRST_Y; y <= PANEL_LAST_Y; y++) {
            u32 panel = call_object_getPanelDataOffset_sub_80E362C(x, y).r0;
            panelFlags = LD32(panel + oPanelData_Flags);
            if (panelFlags & targetMask) {
                targets[targetCount] = x | (y << 4);
                targetCount++;
            }
        }
    }

    if (targetCount == 0) {
        /* nothing to hit: the last panel's flags and the mask are left in r1/r2 */
        regs.r1 = panelFlags;
        regs.r2 = targetMask;
        return regs;
    }

    soundId = LD16(A_byte_80E3714 + LD8(obj + oBattleObject_Element) * 2);
    if (soundId != 0)
        call_PlaySoundEffect_sub_80E362C(soundId, targetMask);

    /* spawn the hit regions, last found panel first */
    for (s32 i = targetCount - 1; i >= 0; i--) {
        u32 position = targets[i];
        u32 element = LD8(obj + oBattleObject_Element);
        u32 params = A_byte_80E36EC + element * SPAWN_PARAMS_SIZE;
        u32 damage = LD32(obj + oBattleObject_DamageAndStaminaDamageCounterDisabler)
                   + LD16(obj + oBattleObject_Z16Save);

        spawnR2 = call_object_spawnDimmingCollisionRegion_sub_80E362C(
            position & 7, position >> 4, element, 0,
            LD32(params), obj, damage, LD32(params + 4)).r2;
    }

    {
        u32 effectType = LD8(A_byte_80E371E + LD8(obj + oBattleObject_Element));
        call_sub_80E2FE8_result effect =
            call_sub_80E2FE8(0x80, 2, spawnR2, 0, effectType, obj);

        regs.r1 = effect.r1;
        regs.r2 = effect.r2;
    }
    return regs;
}

/* sub_80E362C(r5 = attacking battle object) -> r1, r2 (r3 is left by the last callee).
 * r4, r6 and r7 carry arguments to the callees, so they are restored here. */
Next sub_80E362C(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    PanelAttackRegs regs = attack_matching_panels(R5);
    R1 = regs.r1;
    R2 = regs.r2;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── t4_0x2d_80E37F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpritePaused_result_t4_0x2d_80E37F4;
/* register form: generated wrapper: object_updateSpritePaused has no typed C interface yet */
static inline call_object_updateSpritePaused_result_t4_0x2d_80E37F4 call_object_updateSpritePaused_t4_0x2d_80E37F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpritePaused);
    return (call_object_updateSpritePaused_result_t4_0x2d_80E37F4){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpriteTimestop_result_t4_0x2d_80E37F4;
/* register form: generated wrapper: object_updateSpriteTimestop has no typed C interface yet */
static inline call_object_updateSpriteTimestop_result_t4_0x2d_80E37F4 call_object_updateSpriteTimestop_t4_0x2d_80E37F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteTimestop);
    return (call_object_updateSpriteTimestop_result_t4_0x2d_80E37F4){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the state handler at the given Thumb code address. The handler takes the
 * object in r5 and the object's current state in r0. The guest only reads back r0,
 * so the caller assumes the handler leaves r5 unchanged. */
/* register form: the handler is reached through a code address, with the object in r5 */
static u32 call_state_handler_t4_0x2d_80E37F4(u32 handler, u32 obj, u32 state) {
    R5 = obj;
    R0 = state;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Runs the object's current state handler, then updates its sprite. Param1 == 4
 * selects the timestop sprite update. Returns the object pointer (r5). */
static u32 update_object_sprite(u32 obj) {
    u8 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E3818 + state);

    call_state_handler_t4_0x2d_80E37F4(handler, obj, state);

    u8 param1 = LD8(obj + oBattleObject_Param1);
    if (param1 == 4)
        return call_object_updateSpriteTimestop_t4_0x2d_80E37F4(obj).r5;
    return call_object_updateSpritePaused_t4_0x2d_80E37F4(obj).r5;
}

/* t4_0x2d_80E37F4: r5 = object. Returns the object pointer in r5. */
Next t4_0x2d_80E37F4(void) {
    R5 = update_object_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_reinitObjectDefaults ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sprite_reinitObjectDefaults(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 r4, r5; } call_sprite_load_result_sprite_reinitObjectDefaults;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sprite_reinitObjectDefaults call_sprite_load_sprite_reinitObjectDefaults(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sprite_reinitObjectDefaults){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_reinitObjectDefaults;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_reinitObjectDefaults call_sprite_loadAnimationData_sprite_reinitObjectDefaults(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_reinitObjectDefaults){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sprite_reinitObjectDefaults(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sprite_reinitObjectDefaults(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_sprite_reinitObjectDefaults;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_sprite_reinitObjectDefaults call_sprite_setPalette_sprite_reinitObjectDefaults(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_sprite_reinitObjectDefaults){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_sprite_reinitObjectDefaults;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_sprite_reinitObjectDefaults call_object_getFlip_sprite_reinitObjectDefaults(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_sprite_reinitObjectDefaults){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result_sprite_reinitObjectDefaults;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_sprite_reinitObjectDefaults call_sprite_setFlip_sprite_reinitObjectDefaults(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_sprite_reinitObjectDefaults){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset an object to its default sprite state: zero Z, load its sprite and
 * animation data, hide the shadow, set the drawn flag, clear the animation
 * indices, then reset palette and flip. Returns the object pointer, which
 * the sprite calls may update. */
static u32 reinit_object_defaults(u32 object) {
    u32 flip;

    call_object_setCoordinatesFromPanels_sprite_reinitObjectDefaults(object);
    G(BattleObject, object)->Z16 = 0;

    object = call_sprite_load_sprite_reinitObjectDefaults(0x80, 0x10, 0x1F, object).r5;
    object = call_sprite_loadAnimationData_sprite_reinitObjectDefaults(object).r5;
    call_sprite_noShadow_sprite_reinitObjectDefaults(object);

    /* Set bit 1 of the object header flags (the offset comes from the disassembly). */
    G(ObjectHeader, object)->Flags = G(ObjectHeader, object)->Flags | OBJECT_FLAG_VISIBLE;

    /* Reset the current animation index and its copy. */
    G(BattleObject, object)->CurAnim = 0;
    G(BattleObject, object)->CurAnimCopy = 0;
    call_sprite_setAnimation_sprite_reinitObjectDefaults(0, object);
    object = call_sprite_loadAnimationData_sprite_reinitObjectDefaults(object).r5;

    call_sprite_setPalette_sprite_reinitObjectDefaults(0, object);
    flip = call_object_getFlip_sprite_reinitObjectDefaults(object).r0;
    call_sprite_setFlip_sprite_reinitObjectDefaults(flip, object);

    G(BattleObject, object)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return object;
}

Next sprite_reinitObjectDefaults(void) {
    R5 = reinit_object_defaults(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runObjectFlagStateMachine_80E386A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battleObject_runObjectFlagStateMachine_80E386A;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_runObjectFlagStateMachine_80E386A call_battle_isTimeStop_battleObject_runObjectFlagStateMachine_80E386A(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_runObjectFlagStateMachine_80E386A){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Calls a per-action phase handler (the original's `mov lr, pc; bx r1`).
 * The handler receives the action in r0, its table entry in r1, and the object in r5. */
static void call_objectPhaseHandler(u32 handler, u32 object, u32 action) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    R5 = object;
    GUEST_CALL_ADDR(handler);
}

/* Syncs the object's "flag2" bit from its related object, then either runs the
 * current action's phase handler or marks the object for destruction when its
 * related object is no longer in the matching action. */
static void run_object_flag_state_machine(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u8 param1 = object->Param1;
    BattleObject *related = G(BattleObject, object->RelatedObject1Ptr);

    /* Unless Param1 is 4, the related object must be in action 0x0B; otherwise destroy this object. */
    if (param1 != BATTLE_OBJECT_PARAM1_MOVE) {
        u8 relatedAction = related->CurAction;
        if (relatedAction != CUR_ACTION_FOLLOW_OWNER) {
            object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return;
        }
    }

    /* Copy bit 1 of the related object's header flags into this object's header flags. */
    {
        u8 ownFlags = object->Flags & ~2u;
        u8 relatedFlags = related->Flags & OBJECT_FLAG_VISIBLE;
        object->Flags = ownFlags | relatedFlags;
    }

    /* Unless Param1 is 4, only continue while time is not stopped. */
    if (param1 != BATTLE_OBJECT_PARAM1_MOVE && !call_battle_isTimeStop_battleObject_runObjectFlagStateMachine_80E386A().z)
        return;

    /* Run the handler for the current action. The table is indexed by the raw CurAction byte. */
    {
        u32 handlerTable = A_off_80E38B4;
        u8 curAction = object->CurAction;
        u32 handler = LD32(handlerTable + curAction);
        call_objectPhaseHandler(handler, object_addr, curAction);
    }
}

Next battleObject_runObjectFlagStateMachine_80E386A(void) {
    run_object_flag_state_machine(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objWaitThenSetAnim3Action4 ── */
/* battle_objWaitThenSetAnim3Action4 (0x080E38C8): one step of a wait-then-animate state.
 * On the first step (CurPhase == 0) it enters phase 4 with a timer of 9. Each step
 * then counts the timer down. Once it drops to 0 or below, the object switches to
 * animation 3 and action 4, and its phase state is cleared. */
static void wait_then_set_anim3_action4(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = BATTLE_OBJECT_TIMER_NINE_FRAME_WAIT;
    }

    /* Count down. The original compares the 32-bit result of (timer - 1) against 0,
     * so a signed 32-bit subtraction matches it exactly. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0)
        return;

    /* Timer expired: switch to animation 3 / action 4 and reset the phase state. */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_objWaitThenSetAnim3Action4: the battle object pointer arrives as the first argument. */
Next battle_objWaitThenSetAnim3Action4(void) {
    wait_then_set_anim3_action4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseInit ── */
/* battle_objectPhaseInit: when the object's phase is being initialized (flag == 1),
 * start its first animation and action and clear the phase counter. */
static void object_phase_init(BattleObject *obj) {
    if (obj->PhaseInitialized != 1)
        return;
    obj->CurAnim = 1;                              /* animation: first of the phase */
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_objectPhaseInit(r5 = object) -> nothing; the original's push/pop of lr is
 * covered by RETURN_TO_CALLER. */
Next battle_objectPhaseInit(void) {
    object_phase_init(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_animSwap ── */
/* object_animSwap: 080E3904-080E3930 THUMB, bn6f asm31.s:98790
 * Battle object animation swap. The first call starts phase 4 with a timer of 0x1B.
 * Later calls count the timer down. When it runs out, the object switches to
 * animation 2 and action 0x0C, and its phase is reset to 0. */
#define ANIM_SWAP_START_TIMER 0x1B
#define ANIM_SWAP_PHASE_START 4
#define ANIM_SWAP_ANIM_START  1
#define ANIM_SWAP_ANIM_FINAL  2
#define ANIM_SWAP_ACTION_NEXT 0x0C

static void object_anim_swap(BattleObject *obj) {
    u8 phase = obj->CurPhase;

    if (phase == 0) {
        /* First call: enter phase 4 and arm the timer. */
        obj->CurPhase = ANIM_SWAP_PHASE_START;
        obj->CurAnim = ANIM_SWAP_ANIM_START;
        obj->Timer = ANIM_SWAP_START_TIMER;
        return;
    }

    /* Count the timer down. The original branches on the 32-bit result of
     * the decrement, so the countdown uses signed arithmetic. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0)
        return;

    /* Timer expired: move on to the next animation and action, then reset the phase. */
    obj->CurAnim = ANIM_SWAP_ANIM_FINAL;
    obj->CurAction = ANIM_SWAP_ACTION_NEXT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next object_animSwap(void) {
    object_anim_swap(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_statePlayAnim3ThenDestroy ── */
/* battle_statePlayAnim3ThenDestroy: battle-object state step.
 * If the object's phase-init byte is 2, switch it to the destroy state.
 * If it is 1, start animation 3 (action 0x10) and reset the phase counter.
 * Otherwise do nothing. */
static void play_anim3_then_destroy(BattleObject *obj) {
    u8 phaseInit = obj->PhaseInitialized;

    if (phaseInit == BATTLE_OBJECT_PHASE_NEXT_STEP) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else if (phaseInit == 1) {
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        obj->CurAction = CUR_ACTION_PLAY_ANIM_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_statePlayAnim3ThenDestroy: r5 = battle object. Clobbers r0 and flags only. */
Next battle_statePlayAnim3ThenDestroy(void) {
    play_anim3_then_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_finishObjectPhase_80E3950 ── */
/* Advance a battle object past its current phase: when the phase has finished
 * initializing, move it to action 8 (phase done) and clear the phase counter
 * so the next phase starts fresh. Objects not yet initialized are left alone. */
static void finish_battle_object_phase(BattleObject *obj) {
    if (obj->PhaseInitialized != 1)
        return;

    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_finishObjectPhase_80E3950(r5 = battle object) -> nothing */
Next battle_finishObjectPhase_80E3950(void) {
    finish_battle_object_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeClearingSelfRef ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_object_freeClearingSelfRef;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_object_freeClearingSelfRef call_object_freeMemory_object_freeClearingSelfRef(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_object_freeClearingSelfRef){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_freeClearingSelfRef: if the object's extra-vars slot points back at the
 * object, clear that slot, then free the object. */
static void free_object_clearing_self_ref(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 extraVars = LD32(object_addr + oBattleObject_ExtraVars);
    if (LD32(extraVars) == object_addr)
        ST32(extraVars, 0);
    call_object_freeMemory_object_freeClearingSelfRef(object_addr);
}

/* object_freeClearingSelfRef(r5 = object) -> r5 as left by object_freeMemory */
Next object_freeClearingSelfRef(void) {
    free_object_clearing_self_ref(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedPanelObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7; } call_object_spawnType4_result_battle_spawnLinkedPanelObject;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnLinkedPanelObject call_object_spawnType4_battle_spawnLinkedPanelObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnLinkedPanelObject){ R3, R5, R6, R7 };
}

/* Registers the original leaves for the caller:
 *   spawn failed: r1 = panelX and r2 = panelY (popped back from the stack), r5 = linkedObj
 *   spawn ok:     r1 = 0x10 (the original reuses r1 for the ORR constant),
 *                 r2 = new object's header flags | 0x10, r5 = linkedObj
 */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r5;
} LinkedPanelSpawn;

/* Spawn a type-4 object at a panel and link it to linkedObj.
 * On failure (no object created) nothing is written to memory. */
static LinkedPanelSpawn spawn_linked_panel_object(u32 panelX, u32 panelY,
                                                  u32 arg2, u32 arg3, u32 arg4,
                                                  u32 linkedObj_addr) {
    BattleObject *linkedObj = G(BattleObject, linkedObj_addr);
    LinkedPanelSpawn out;
    call_object_spawnType4_result_battle_spawnLinkedPanelObject spawned =
        call_object_spawnType4_battle_spawnLinkedPanelObject(0x2D, panelY, arg2, arg3, arg4);
    u32 newObj = spawned.r5;

    out.r5 = linkedObj_addr;
    if (newObj == 0) {
        out.r1 = panelX;
        out.r2 = panelY;
        return out;
    }

    /* Place the new object and link it to the source object. */
    G(BattleObject, newObj)->PanelX = panelX;
    G(BattleObject, newObj)->PanelY = panelY;
    G(BattleObject, newObj)->RelatedObject1Ptr = linkedObj_addr;
    ST32(newObj + oBattleObject_ExtraVars, spawned.r7);
    ST32(spawned.r7, newObj);

    /* Copy alliance and direction-flip from the linked object. */
    u32 alliance = linkedObj->AllianceAndDirectionFlip;
    G(BattleObject, newObj)->AllianceAndDirectionFlip = alliance;

    /* Set bit 0x10 in the new object's header flags. */
    u32 flags = G(ObjectHeader, newObj)->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    G(ObjectHeader, newObj)->Flags = flags;

    out.r1 = 0x10;
    out.r2 = flags;
    return out;
}

/* battle_spawnLinkedPanelObject(r0 = panel X, r1 = panel Y, r2..r4 passed on, r5 = linked object) */
Next battle_spawnLinkedPanelObject(void) {
    LinkedPanelSpawn out = spawn_linked_panel_object(R0, R1, R2, R3, R4, R5);
    R1 = out.r1;
    R2 = out.r2;
    R5 = out.r5;
    /* The original's last flag-setting op before the branch is ADDS r0, r5, #0,
     * which leaves C and V clear on both paths. */
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x2e_80E39A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpritePaused_result_t4_0x2e_80E39A0;
/* register form: generated wrapper: object_updateSpritePaused has no typed C interface yet */
static inline call_object_updateSpritePaused_result_t4_0x2e_80E39A0 call_object_updateSpritePaused_t4_0x2e_80E39A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpritePaused);
    return (call_object_updateSpritePaused_result_t4_0x2e_80E39A0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpriteTimestop_result_t4_0x2e_80E39A0;
/* register form: generated wrapper: object_updateSpriteTimestop has no typed C interface yet */
static inline call_object_updateSpriteTimestop_result_t4_0x2e_80E39A0 call_object_updateSpriteTimestop_t4_0x2e_80E39A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteTimestop);
    return (call_object_updateSpriteTimestop_result_t4_0x2e_80E39A0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the per-state handler (battleObject_initBeastSp, battleObject_runBeastSpActionHandler,
 * object_freeMemory) through its code address. The handler receives CurState in r0. */
static void call_state_handler_t4_0x2e_80E39A0(u32 handler, u32 cur_state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = cur_state;
    GUEST_CALL_ADDR(handler);
}

/* Runs the state handler for a beast-SP object, then updates its sprite.
 * CurState is a byte offset into the handler table (entries at +0, +4, +8). */
static void update_beast_sp_object(u32 obj) {
    u8 cur_state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E39C4 + cur_state);
    call_state_handler_t4_0x2e_80E39A0(handler, cur_state);

    /* Param3 == 1 selects the timestop sprite update, anything else the paused one. */
    u8 param3 = LD8(obj + oBattleObject_Param3);
    if (param3 == 1)
        call_object_updateSpriteTimestop_t4_0x2e_80E39A0(obj);
    else
        call_object_updateSpritePaused_t4_0x2e_80E39A0(obj);
}

Next t4_0x2e_80E39A0(void) {
    update_beast_sp_object(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastSp_80E39D0 ── */
#define CUR_STATE_UPDATE_battleObject_initBeastSp_80E39D0 0x4u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initBeastSp_80E39D0(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 spriteData, object; } call_sprite_load_result_battleObject_initBeastSp_80E39D0;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initBeastSp_80E39D0 call_sprite_load_battleObject_initBeastSp_80E39D0(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initBeastSp_80E39D0){ R4, R5 };
}

typedef struct { u32 animData, animInfo, spriteData, object; } call_sprite_loadAnimationData_result_battleObject_initBeastSp_80E39D0;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initBeastSp_80E39D0 call_sprite_loadAnimationData_battleObject_initBeastSp_80E39D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initBeastSp_80E39D0){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initBeastSp_80E39D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initBeastSp_80E39D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 spriteScratch; bool c, v; } call_sprite_setPalette_result_battleObject_initBeastSp_80E39D0;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battleObject_initBeastSp_80E39D0 call_sprite_setPalette_battleObject_initBeastSp_80E39D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battleObject_initBeastSp_80E39D0){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 facing; } call_object_getFlip_result_battleObject_initBeastSp_80E39D0;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_initBeastSp_80E39D0 call_object_getFlip_battleObject_initBeastSp_80E39D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_initBeastSp_80E39D0){ R0 };
}

typedef struct { u32 spriteScratch; bool c, v; } call_sprite_setFlip_result_battleObject_initBeastSp_80E39D0;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_initBeastSp_80E39D0 call_sprite_setFlip_battleObject_initBeastSp_80E39D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_initBeastSp_80E39D0){ R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 object, high8, high9, toolkit, high11, high12; } call_battleObject_runBeastSpActionHandler_80E3A32_result;
/* register form: generated wrapper: battleObject_runBeastSpActionHandler_80E3A32 has no typed C interface yet */
static inline call_battleObject_runBeastSpActionHandler_80E3A32_result call_battleObject_runBeastSpActionHandler_80E3A32(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runBeastSpActionHandler_80E3A32);
    return (call_battleObject_runBeastSpActionHandler_80E3A32_result){ R5, R8, R9, R10, R11, R12 };
}

/* Initialize a Beast Link SP battle object: position it, load its sprite and
 * animation, set the visible flag, configure flip, then run the per-frame
 * action handler. Returns the object value the handler leaves behind. */
static u32 battleObject_initBeastSp(u32 obj) {
    BattleObject *object = G(BattleObject, obj);
    ObjectHeader *header = G(ObjectHeader, obj);

    /* Place the object on its panel, then set its height and nudge Y by 2 px. */
    call_object_setCoordinatesFromPanels_battleObject_initBeastSp_80E39D0(obj);
    object->Z16 = 0;
    object->Z16 += 2;
    object->Y16 += 2;

    /* Load default sprite tiles (0x80) with animation slots 0x10/0x20. */
    (void)call_sprite_load_battleObject_initBeastSp_80E39D0(0x80, 0x10, 0x20, obj);
    (void)call_sprite_loadAnimationData_battleObject_initBeastSp_80E39D0(obj);
    call_sprite_noShadow_battleObject_initBeastSp_80E39D0(obj);

    /* Set bit 1 of the object header flags ("visible/drawn"). */
    header->Flags |= OBJECT_FLAG_VISIBLE;

    /* Select an animation from the Param1-indexed table at word_80E3A30. */
    u8 anim = G(u8, A_word_80E3A30)[object->Param1];
    object->CurAnim = anim;
    object->CurAnimCopy = anim;

    /* Apply animation, reload data, set palette to 0. */
    call_sprite_setAnimation_battleObject_initBeastSp_80E39D0(anim, obj);
    (void)call_sprite_loadAnimationData_battleObject_initBeastSp_80E39D0(obj);
    (void)call_sprite_setPalette_battleObject_initBeastSp_80E39D0(0, obj);

    /* Mirror the object's horizontal flip onto the sprite. */
    call_object_getFlip_result_battleObject_initBeastSp_80E39D0 flip = call_object_getFlip_battleObject_initBeastSp_80E39D0(obj);
    (void)call_sprite_setFlip_battleObject_initBeastSp_80E39D0(flip.facing, obj);

    /* Arm the update phase and run the per-frame state machine. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE_battleObject_initBeastSp_80E39D0;
    return call_battleObject_runBeastSpActionHandler_80E3A32(obj).object;
}

Next battleObject_initBeastSp_80E39D0(void) {
    R5 = battleObject_initBeastSp(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runBeastSpActionHandler_80E3A32 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result_battleObject_runBeastSpActionHandler_80E3A32;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battleObject_runBeastSpActionHandler_80E3A32 call_battle_isBattleOver_battleObject_runBeastSpActionHandler_80E3A32(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battleObject_runBeastSpActionHandler_80E3A32){ R0, R1, R3 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battleObject_runBeastSpActionHandler_80E3A32;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_runBeastSpActionHandler_80E3A32 call_battle_isTimeStop_battleObject_runBeastSpActionHandler_80E3A32(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_runBeastSpActionHandler_80E3A32){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Calls the handler for the object's current action. The handler table is
 * indexed by the byte value of CurAction, so the lookup uses a byte offset
 * from the table base, as the original does. */
/* register form: jump-table call; r0 carries curAction, the handler address is in r1 */
static void invoke_action_handler(u32 handler, u32 curAction) {
    R0 = curAction;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* The action may run if the object has Param3 == 1, or if its related object
 * is in action 0xB. */
static bool beast_action_gate_open(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    if (obj->Param3 == 1)
        return true;
    BattleObject *relatedObj = G(BattleObject, obj->RelatedObject1Ptr);
    return relatedObj->CurAction == CUR_ACTION_FOLLOW_OWNER;
}

static void runBeastSpActionHandler(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Destroy the object if the battle is over or the gate is closed. */
    if (call_battle_isBattleOver_battleObject_runBeastSpActionHandler_80E3A32().r0 != 0 || !beast_action_gate_open(obj_addr)) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Unless Param3 is 1, wait while time is stopped. */
    bool param3IsOne = obj->Param3 == 1;
    if (!param3IsOne && !call_battle_isTimeStop_battleObject_runBeastSpActionHandler_80E3A32().z)
        return;

    u32 curAction = obj->CurAction;
    u32 handler = LD32(A_off_80E3A70 + curAction);
    invoke_action_handler(handler, curAction);
}

Next battleObject_runBeastSpActionHandler_80E3A32(void) {
    runBeastSpActionHandler(R5);
    RETURN_TO_CALLER();
}

/* ── object_waitTimerThenDestroy ── */
/* object_waitTimerThenDestroy: counts a battle object's timer down.
 * On the first call (CurPhase == 0) it enters the wait phase and loads the timer from Param2.
 * Each call decrements the timer. When the timer reaches zero or below,
 * the object switches to the DESTROY state. */
static void object_waitTimerThenDestroy_step(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = obj->Param2;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining <= 0)
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Adapter: the battle object arrives in the object register. */
Next object_waitTimerThenDestroy(void) {
    object_waitTimerThenDestroy_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndPlacePanelObject_80E3A92 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E3A92;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E3A92 call_object_spawnType4_sub_80E3A92(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E3A92){ R3, R4, R5, R6, R7 };
}

#define OBJECT_SPAWN_TYPE 0x2E   /* object type spawned by this helper */
#define OBJECT_FLAG_0x10  0x10   /* object flag set on the new object */

/* Spawns an object of OBJECT_SPAWN_TYPE at the given panel. If the spawn
 * returned an object, place it on the panel, link it to the spawned object's
 * related object, copy alliance and direction-flip from srcObj, and set
 * OBJECT_FLAG_0x10. Always returns srcObj, which the original leaves unchanged. */
static u32 spawn_and_place_object(u32 panelX, u32 panelY, u32 spawnArg2,
                                  u32 spawnArg3, u32 spawnArg4, u32 srcObj_addr) {
    BattleObject *srcObj = G(BattleObject, srcObj_addr);
    call_object_spawnType4_result_sub_80E3A92 spawned =
        call_object_spawnType4_sub_80E3A92(OBJECT_SPAWN_TYPE, panelY, spawnArg2, spawnArg3, spawnArg4);
    u32 object = spawned.r5;

    if (object == 0)
        return srcObj_addr;

    G(BattleObject, object)->PanelX = panelX;
    G(BattleObject, object)->PanelY = panelY;
    G(BattleObject, object)->RelatedObject1Ptr = spawned.r7;
    G(BattleObject, object)->AllianceAndDirectionFlip = srcObj->AllianceAndDirectionFlip;
    G(ObjectHeader, object)->Flags = G(ObjectHeader, object)->Flags | OBJECT_FLAG_0x10;
    return srcObj_addr;
}

/* battle_spawnAndPlacePanelObject_80E3A92(r0 = panelX, r1 = panelY, r2..r4 = spawn args, r5 = srcObj) -> r5 */
Next battle_spawnAndPlacePanelObject_80E3A92(void) {
    R5 = spawn_and_place_object(R0, R1, R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x2f_80E3AB8 ── */
/* Calls the state handler selected by the battle object's CurState byte.
 * The handler table is indexed by the raw state byte (no scaling), as the original does. */

/* Calls the handler at a code address with the battle object in R5. */
static void call_state_handler_t4_0x2f_80E3AB8(u32 handler_address, u32 battle_object) { /* register form: calls through a guest code address (noted by the tool) */
    R5 = battle_object;
    GUEST_CALL_ADDR(handler_address);
}

/* Looks up the handler for the object's current state and runs it. */
static void run_object_state_handler(u32 battle_object) {
    u32 state = LD8(battle_object + oBattleObject_CurState);
    u32 handler_address = LD32(A_off_80E3ACC + state);
    call_state_handler_t4_0x2f_80E3AB8(handler_address, battle_object);
}

/* t4_0x2f_80E3AB8: r5 = battle object */
Next t4_0x2f_80E3AB8(void) {
    run_object_state_handler(R5);
    RETURN_TO_CALLER();
}

/* ── object_tickChipNameSequence ── */
/* Table of per-action handlers. Like the original's `ldr r1, [r1, r0]`, the index is
 * the raw CurAction byte, not a scaled index. */
static u32 chip_name_handler_for(u32 action) {
    return LD32(A_off_80E3AEC + action);
}

/* register form: calls the handler through a code address loaded from the table
 * (mov lr, pc; bx rN). Passes the registers the handler expects from the caller. */
static void run_chip_name_handler(u32 handler, u32 action, u32 battle_object,
                                  u32 r2, u32 r4, u32 r6, u32 r7) {
    R0 = action;
    R1 = handler;
    R2 = r2;
    R4 = r4;
    R5 = battle_object;
    R6 = r6;
    R7 = r7;
    GUEST_CALL_ADDR(handler);
}

/* Advance the chip-name sequence of a battle object by one step.
 * The step is chosen by the object's current action; the handler does the work. */
static void tick_chip_name_sequence(u32 battle_object, u32 r2, u32 r4, u32 r6, u32 r7) {
    u32 action = LD8(battle_object + oBattleObject_CurAction);
    u32 handler = chip_name_handler_for(action);
    run_chip_name_handler(handler, action, battle_object, r2, r4, r6, r7);
}

/* object_tickChipNameSequence (0x080E3AD8) */
Next object_tickChipNameSequence(void) {
    tick_chip_name_sequence(R5, R2, R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_80E3AFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_battle_installBarrier_result;
/* register form: generated wrapper: battle_installBarrier has no typed C interface yet */
static inline call_battle_installBarrier_result call_battle_installBarrier(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_installBarrier);
    return (call_battle_installBarrier_result){ R1, R3 };
}

typedef struct { u32 r1; } call_battleObject_setStateIfPresent_80E0DC0_result;
/* register form: generated wrapper: battleObject_setStateIfPresent_80E0DC0 has no typed C interface yet */
static inline call_battleObject_setStateIfPresent_80E0DC0_result call_battleObject_setStateIfPresent_80E0DC0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_setStateIfPresent_80E0DC0);
    return (call_battleObject_setStateIfPresent_80E0DC0_result){ R1 };
}

typedef struct { u32 r1, r2, r3; } call_sub_80E0D98_result;
/* register form: generated wrapper: sub_80E0D98 has no typed C interface yet */
static inline call_sub_80E0D98_result call_sub_80E0D98(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_80E0D98);
    return (call_sub_80E0D98_result){ R1, R2, R3 };
}

/* First-entry setup of a battle object's barrier phase, then count its timer down.
 * Returns the object pointer unchanged (the original leaves r5 as it was on entry).
 * r2_on_entry is passed on to the sub_80E0D98 call. */
static u32 battle_object_tick_phase(u32 r2_on_entry, u32 obj) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        u32 param1 = LD8(obj + oBattleObject_Param1);
        u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);

        /* Install the barrier for this object's related object. */
        call_battle_installBarrier_result barrier = call_battle_installBarrier(param1, related);
        u32 r1 = barrier.r1;
        u32 r3 = barrier.r3;

        /* Notify the subordinate object, if there is one. */
        u32 ai_data = LD32(related + oBattleObject_AIDataPtr);
        u32 subordinate = LD32(ai_data + oAIData_SubordinateObjectPtr);
        if (subordinate != 0)
            r1 = call_battleObject_setStateIfPresent_80E0DC0(subordinate).r1;

        /* The 0x60 offset points into the AI data block. */
        call_sub_80E0D98(r1, r2_on_entry, r3, param1, related, ai_data + 0x60);

        /* Start the 60-frame timer and mark the phase as initialized. */
        ST16(obj + oBattleObject_Timer, 0x3C);
        ST8(obj + oBattleObject_PhaseInitialized, 4);
    }

    /* Count the timer down; when it runs out, advance the action and clear the phase. */
    s32 timer = (s32)LD16(obj + oBattleObject_Timer) - 1;
    ST16(obj + oBattleObject_Timer, (u16)timer);
    if (timer < 0) {
        ST8(obj + oBattleObject_CurAction, 0xC);
        ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 0);
    }

    return obj;
}

/* sub_80E3AFC(r2 = caller state, r5 = battle object) -> r5
 * The callee wrappers overwrite r4, r6 and r7 as argument registers, so they are
 * saved on entry and restored before returning, as the original's push/pop does. */
Next sub_80E3AFC(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = battle_object_tick_phase(R2, R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80E3B50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E3B50;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E3B50 call_object_spawnType4_sub_80E3B50(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E3B50){ R4, R5, R6, R7 };
}

/* Spawn object type 0x2F and link it to the parent object.
 * Returns the new object, or 0 if none was spawned (no fields are written then). */
static u32 spawn_linked_object_sub_80E3B50(u32 parent, u32 element, u32 arg1, u32 arg3, u32 arg4) {
    call_object_spawnType4_result_sub_80E3B50 spawned = call_object_spawnType4_sub_80E3B50(0x2F, arg1, element, arg3, arg4);
    u32 object = spawned.r5;
    if (object == 0)
        return 0;

    ST8(object + oBattleObject_Element, element);
    ST32(object + oBattleObject_RelatedObject1Ptr, parent);
    ST8(object + oBattleObject_Alliance, LD8(parent + oBattleObject_Alliance));
    ST32(object + oBattleObject_DamageAndStaminaDamageCounterDisabler, spawned.r6);
    ST32(object + oBattleObject_ChipID, spawned.r7);
    return object;
}

/* sub_80E3B50(r0..r4, r5 = parent, r6, r7) -> r0 = new object or 0, r3 = element, r5 = parent */
Next sub_80E3B50(void) {
    u32 parent = R5;
    u32 element = R2;
    R0 = spawn_linked_object_sub_80E3B50(parent, element, R1, R3, R4);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x30_80E3B70 ── */
/* Dispatch to the BattleObject's state handler from the jump table at
 * 0x080E3B88, then always call object_updateSprite.
 *
 * Table layout (indexed by the CurState byte stored at offset 0/4/8):
 *   state 0 → battleObject_initFromRelatedObject_init_80E3B94
 *   state 4 → battle_objectUpdatePosAndRunAction_80E3BEA
 *   state 8 → object_freeMemory
 *
 * Inputs come via registers (R5 = BattleObject ptr, state byte at R5+8);
 * all output registers and flags are set by the callees. */

#define STATE_HANDLER_TABLE 0x080E3B88u

/* register form: calls battleObject_initFromRelatedObject_init_80E3B94 outside this file, which has no typed C interface yet */
static void state_handler_idle(u32 state) {
    R0 = state;
    GUEST_CALL(battleObject_initFromRelatedObject_init_80E3B94);
}

/* register form: calls battle_objectUpdatePosAndRunAction_80E3BEA outside this file, which has no typed C interface yet */
static void state_handler_run(u32 state) {
    R0 = state;
    GUEST_CALL(battle_objectUpdatePosAndRunAction_80E3BEA);
}

/* register form: calls object_freeMemory outside this file, which has no typed C interface yet */
static void state_handler_free(u32 state) {
    R0 = state;
    GUEST_CALL(object_freeMemory);
}

/* register form: calls object_updateSprite outside this file, which has no typed C interface yet */
static void call_update_sprite_t4_0x30_80E3B70(void) {
    GUEST_CALL(object_updateSprite);
}

/* battle_obj: pointer to the BattleObject (was in R5 from the caller). */
static void battle_object_state_dispatch_and_update(u32 battle_obj_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    u32 state = battle_obj->CurState;

    /* Read the handler address from the jump table (matches original memory access). */
    LD32(STATE_HANDLER_TABLE + state);

    switch (state) {
    case 0:  state_handler_idle(state); break;
    case 4:  state_handler_run(state);  break;
    case 8:  state_handler_free(state); break;
    default: break;  /* out-of-range state: original would branch to garbage */
    }

    /* Always update the sprite after the state handler, even if the handler
     * clobbered R5 — matches the original's unconditional bl. */
    call_update_sprite_t4_0x30_80E3B70();
}

/* t4_0x30_80E3B70 — BattleObject per-frame state dispatch + sprite update */
Next t4_0x30_80E3B70(void) {
    battle_object_state_dispatch_and_update(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initFromRelatedObject_init_80E3B94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_initFromRelatedObject_init_80E3B94(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initFromRelatedObject_init_80E3B94;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initFromRelatedObject_init_80E3B94 call_sprite_load_battleObject_initFromRelatedObject_init_80E3B94(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initFromRelatedObject_init_80E3B94){ R4, R5 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result call_sprite_noShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result){ R1 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result call_sprite_setPalette(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result){ R3 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result_battleObject_initFromRelatedObject_init_80E3B94;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleObject_initFromRelatedObject_init_80E3B94 call_object_getFrontDirection_battleObject_initFromRelatedObject_init_80E3B94(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleObject_initFromRelatedObject_init_80E3B94){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battleObject_initFromRelatedObject_init_80E3B94;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_initFromRelatedObject_init_80E3B94 call_PlaySoundEffect_battleObject_initFromRelatedObject_init_80E3B94(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_initFromRelatedObject_init_80E3B94){ R1, R2, R3, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* BIOS Div (SWI 6): signed numerator / denominator, as the BIOS computes it. */
static u32 bios_div(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Set up a freshly spawned battle object: place its sprite, start its idle
 * animation, and give it a horizontal speed based on its facing direction. */
static void battleObject_initSpriteAndSound(u32 obj) {
    call_object_setCoordinatesFromPanels_battleObject_initFromRelatedObject_init_80E3B94(obj);

    /* Copy the object's panel position into the buffer its extra vars point to. */
    u32 panelBuf = LD32(obj + (oBattleObject_ExtraVars + 4));
    ST16(panelBuf, G(BattleObject, obj)->PanelXY);

    call_sprite_load_result_battleObject_initFromRelatedObject_init_80E3B94 loaded = call_sprite_load_battleObject_initFromRelatedObject_init_80E3B94(0x80, 0x10, 0x27, obj);
    obj = loaded.r5;

    G(BattleObject, obj)->CurAnim = 0;
    call_sprite_setAnimation(0, obj);

    call_sprite_loadAnimationData_result anim = call_sprite_loadAnimationData(obj);
    obj = anim.r5;
    call_sprite_noShadow(obj);
    call_sprite_setPalette(0, obj);

    /* Velocity = facing direction * per-object speed. */
    u32 frontDir = call_object_getFrontDirection_battleObject_initFromRelatedObject_init_80E3B94(obj).r0;
    u32 speed = LD32(obj + oBattleObject_ExtraVars);
    G(BattleObject, obj)->XVelocity = frontDir * speed;

    /* Timer2 = 0x280000 / speed, stored as 16 bits. */
    G(BattleObject, obj)->Timer2 = bios_div(0x280000, speed);

    /* Mark the object header as active (bit 1). */
    u8 flags = G(ObjectHeader, obj)->Flags;
    G(ObjectHeader, obj)->Flags = flags | 2;

    /* Let the related object point back at this object. */
    BattleObject *related = G(BattleObject, G(BattleObject, obj)->RelatedObject1Ptr);
    ST32((u32)(uintptr_t)related + oBattleObject_ObjectHeader, obj);

    /* Sound effect 0x10E; r2 is still the value the animation load left behind. */
    call_PlaySoundEffect_result_battleObject_initFromRelatedObject_init_80E3B94 sound = call_PlaySoundEffect_battleObject_initFromRelatedObject_init_80E3B94(0x10E, anim.r2);
    obj = sound.r5;

    G(BattleObject, obj)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* r5 and r10 are left by the last wrapper call, so the adapter writes no results. */
Next battleObject_initFromRelatedObject_init_80E3B94(void) {
    battleObject_initSpriteAndSound(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdatePosAndRunAction_80E3BEA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r5; } call_battle_objectCheckPanelSideAndMark_80E3D1A_result;
/* register form: generated wrapper: battle_objectCheckPanelSideAndMark_80E3D1A has no typed C interface yet */
static inline call_battle_objectCheckPanelSideAndMark_80E3D1A_result call_battle_objectCheckPanelSideAndMark_80E3D1A(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_objectCheckPanelSideAndMark_80E3D1A);
    return (call_battle_objectCheckPanelSideAndMark_80E3D1A_result){ R0, R1, R2, R5 };
}

/* Calls the action handler at `handler` with r0 = action, r1 = handler address,
 * r2 = r2_in and r5 = r5_in. Returns r5 as the handler leaves it.
 * Register form: the handler is reached through a code address (mov lr, pc; bx rN),
 * so its inputs and the r5 result are set and read directly. */
static u32 call_action_handler_battle_objectUpdatePosAndRunAction_80E3BEA(u32 handler, u32 action, u32 r2_in, u32 r5_in) {
    R0 = action;
    R1 = handler;
    R2 = r2_in;
    R5 = r5_in;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Moves the object by its position and X velocity, then runs the handler that
 * matches its current action. Returns the object pointer (r5) after the handler. */
static u32 update_object_position_and_run_action(u32 object) {
    u32 x = LD32(object + oBattleObject_X);
    u32 y = LD32(object + oBattleObject_Y);

    call_battle_objectCheckPanelSideAndMark_80E3D1A_result step1 = call_battle_objectCheckPanelSideAndMark_80E3D1A(x, y, object);
    u32 x_velocity = LD32(step1.r5 + oBattleObject_XVelocity);

    /* Second position step: X advanced by the velocity, Y as the first call left it. */
    call_battle_objectCheckPanelSideAndMark_80E3D1A_result step2 =
        call_battle_objectCheckPanelSideAndMark_80E3D1A(step1.r0 + x_velocity, step1.r1, step1.r5);

    /* The action byte indexes the handler table by byte offset, not by entry. */
    u32 action = (u32)LD8(step2.r5 + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80E3C0C + action);

    return call_action_handler_battle_objectUpdatePosAndRunAction_80E3BEA(handler, action, step2.r2, step2.r5);
}

Next battle_objectUpdatePosAndRunAction_80E3BEA(void) {
    R5 = update_object_position_and_run_action(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_walkOneStepBounce_80E3C14 ── */
#define oBattleObject_CurStateActionPhaseAndPhaseInitialized_sub_80E3C14 0x8u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool c, v; } call_object_isCurrentPanelValid_result_sub_80E3C14;
/* register form: generated wrapper: object_isCurrentPanelValid has no typed C interface yet */
static inline call_object_isCurrentPanelValid_result_sub_80E3C14 call_object_isCurrentPanelValid_sub_80E3C14(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_isCurrentPanelValid);
    return (call_object_isCurrentPanelValid_result_sub_80E3C14){ R0, R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result){ R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_object_checkPanelParameters_result;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result call_object_checkPanelParameters(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result){ R0, R1, R2, R3, R4, R5 };
}

typedef struct { u32 r2, r3, r5, r6; } call_object_setPanelsFromCoordinates_result_sub_80E3C14;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_sub_80E3C14 call_object_setPanelsFromCoordinates_sub_80E3C14(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_sub_80E3C14){ R2, R3, R5, R6 };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setCoordinatesFromPanels_result;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result call_object_setCoordinatesFromPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CUR_STATE_DESTROY_sub_80E3C14 8

/* Walk-step AI tick: validate panel, probe ahead, advance or bounce. */
static void battle_walk_step(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Check whether the object is standing on a valid panel */
    call_object_isCurrentPanelValid_result_sub_80E3C14 panel = call_object_isCurrentPanelValid_sub_80E3C14(obj_addr);

    if (panel.r0 == 0) {
        /* Invalid: detach related object, destroy self */
        u32 rel = obj->RelatedObject1Ptr;
        ST32(rel + oBattleObject_ObjectHeader, 0);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY_sub_80E3C14;
        return;
    }

    /* Related object must still be alive */
    u32 rel = obj->RelatedObject1Ptr;
    if (LD32(rel + oBattleObject_ObjectHeader) == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY_sub_80E3C14;
        return;
    }

    /* If phase != 0 we are mid-walk: skip initialization, go to movement */
    bool go_movement = true;

    if (obj->CurPhase == 0) {
        /* Phase 0: begin a new walk step */
        go_movement = false;
        obj->CurPhase = 1;
        obj->Timer = obj->Timer2;

        /* ExtraVars[2] != 0 triggers a special action instead of walking */
        if (LD32(obj_addr + (oBattleObject_ExtraVars + 8)) != 0) {
            obj->CurAction = CUR_ACTION_WAIT_ANIM;
            obj->CurPhaseAndPhaseInitialized = 0;
            return;
        }

        /* Determine target panel one step ahead in X-velocity direction */
        s32 vx = obj->XVelocity;
        u32 step_dir = (vx < 0) ? 0xFFFFFFFFu : 1u;
        u32 next_x = (u32)obj->PanelX + step_dir;
        u32 next_y = obj->PanelY;

        call_GetAllianceDependentPanelParamArgs_result args =
            call_GetAllianceDependentPanelParamArgs(A_byte_80E3CB4, obj_addr);

        call_object_checkPanelParameters_result check =
            call_object_checkPanelParameters(next_x, next_y, args.r2, args.r3);

        if (check.r0 != 0) {
            /* Panel not walkable: proceed with movement anyway */
            go_movement = true;
        } else {
            /* Panel is walkable */
            if (obj->Param2 != 0)
                return;

            /* Bounce: reverse horizontal velocity, reset phase */
            obj->XVelocity = -obj->XVelocity;
            obj->CurPhase = 0;
            return;
        }
    }

    if (!go_movement)
        return;

    /* Movement: advance X by velocity and recompute panel position */
    u32 new_x = LD32(obj_addr + oBattleObject_X)
              + obj->XVelocity;
    ST32(obj_addr + oBattleObject_X, new_x);
    call_object_setPanelsFromCoordinates_sub_80E3C14(obj_addr);

    /* Write panel coordinates to the pointer stored in ExtraVars[1] */
    u32 xy_ptr = LD32(obj_addr + (oBattleObject_ExtraVars + 4));
    ST16(xy_ptr, obj->PanelXY);

    /* Decrement walk timer; if still positive the walk continues next frame */
    u32 timer_val = obj->Timer;
    u32 decremented = timer_val - 1;  /* 32-bit wrap for the SUBS+bgt test */
    obj->Timer = decremented;

    if ((s32)decremented > 0)
        return;

    /* Timer expired: snap coordinates to panel, end walk phase */
    call_object_setCoordinatesFromPanels(obj_addr);
    obj->CurPhase = 0;
}

/* battleObject_walkOneStepBounce_80E3C14(r5 = obj) -> preserved r5 */
Next battleObject_walkOneStepBounce_80E3C14(void) {
    battle_walk_step(R5);
    RETURN_TO_CALLER();
}

/* ── battle_timerTriggerRelatedObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_timerTriggerRelatedObject;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_timerTriggerRelatedObject call_PlaySoundEffect_battle_timerTriggerRelatedObject(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_timerTriggerRelatedObject){ R1, R2, R3, R5, R6, R7, R10 };
}

/* Advance a battle object's trigger timer. On the first run (phase 0) the object
 * switches to its active phase, starts the trigger sound and loads Param1 into the
 * timer. When the timer runs out, the related object is flagged and this object
 * moves to its destroy state. Returns the object pointer, which the sound call may
 * have changed. */
static u32 tick_trigger_timer(u32 obj, u32 sound_r2) {
    if (G(BattleObject, obj)->CurPhase == 0) {
        G(BattleObject, obj)->CurPhase = 1;
        G(BattleObject, obj)->CurAnim = 1;
        /* PlaySoundEffect reads r2 as its second argument; it may change r5. */
        obj = call_PlaySoundEffect_battle_timerTriggerRelatedObject(0xBD, sound_r2).r5;
        G(BattleObject, obj)->Timer = G(BattleObject, obj)->Param1;
    }

    /* Count down. The original branches on signed GT after the subtraction,
     * so the test is "new timer > 0". */
    s32 timer = G(BattleObject, obj)->Timer - 1;
    G(BattleObject, obj)->Timer = timer;
    if (timer > 0)
        return obj;

    /* Timer expired: mark the related object and switch this object to destroy. */
    ST32(G(BattleObject, obj)->RelatedObject1Ptr + oBattleObject_ObjectHeader, 1);
    G(BattleObject, obj)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return obj;
}

/* battle_timerTriggerRelatedObject: r5 = object, r2 passed through -> r5 */
Next battle_timerTriggerRelatedObject(void) {
    R5 = tick_trigger_timer(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelObjectAt_80E3CF2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_object_spawnType4_result_sub_80E3CF2;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E3CF2 call_object_spawnType4_sub_80E3CF2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E3CF2){ R5, R6, R7 };
}

/* Result registers of battleObject_spawnPanelObjectAt_80E3CF2. r0 is the new object (0 if none was spawned). */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r5;
} SpawnPanelObjectResult;

/* Spawn a type-4 object (type 0x30). The spawn call receives the original r1..r4
 * unchanged. If it succeeded, place the object on the panel (panel_x, panel_y),
 * copy the alliance and direction flip from the source object, set its extra vars
 * and related object, and clear bit 4 of its header flags.
 * Results: r1 is the new flags byte when spawned, otherwise panel_x. r3 is
 * extra_vars and r5 is source, both unchanged. */
static SpawnPanelObjectResult spawn_panel_object_sub_80E3CF2(u32 panel_x, u32 panel_y,
                                                 u32 extra_vars, u32 spawn_r3,
                                                 u32 spawn_r4, u32 source_addr) {
    BattleObject *source = G(BattleObject, source_addr);
    call_object_spawnType4_result_sub_80E3CF2 spawned =
        call_object_spawnType4_sub_80E3CF2(0x30, panel_y, extra_vars, spawn_r3, spawn_r4);
    u32 new_object = spawned.r5;
    SpawnPanelObjectResult result;

    result.r0 = new_object;
    result.r1 = panel_x;      /* the original's r1 is the restored panel X when nothing spawned */
    result.r3 = extra_vars;
    result.r5 = source_addr;

    if (new_object == 0)
        return result;

    G(BattleObject, new_object)->PanelX = panel_x;
    G(BattleObject, new_object)->PanelY = panel_y;
    G(BattleObject, new_object)->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
    ST32(new_object + oBattleObject_ExtraVars, extra_vars);
    ST32(new_object + oBattleObject_ExtraVars + 4, spawned.r6);
    G(BattleObject, new_object)->RelatedObject1Ptr = spawned.r7;

    {
        u32 flags = G(ObjectHeader, new_object)->Flags & ~0x10u;
        G(ObjectHeader, new_object)->Flags = flags;
        result.r1 = flags;
    }
    return result;
}

/* battleObject_spawnPanelObjectAt_80E3CF2(r0 = panel X, r1 = panel Y, r2 = extra vars, r3, r4 = spawn args,
 * r5 = source object) -> r0 = new object or 0, r1, r3, r5 */
Next battleObject_spawnPanelObjectAt_80E3CF2(void) {
    SpawnPanelObjectResult res = spawn_panel_object_sub_80E3CF2(R0, R1, R2, R3, R4, R5);
    R0 = res.r0;
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_objectCheckPanelSideAndMark_80E3D1A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r6; } call_convertXYToPanelXY_800E258_result;
/* register form: generated wrapper: convertXYToPanelXY_800E258 has no typed C interface yet */
static inline call_convertXYToPanelXY_800E258_result call_convertXYToPanelXY_800E258(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(convertXYToPanelXY_800E258);
    return (call_convertXYToPanelXY_800E258_result){ R0, R1, R5, R6 };
}

typedef struct { u32 r0, r3; } call_object_getPanelParameters_result_sub_80E3D1A;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_sub_80E3D1A call_object_getPanelParameters_sub_80E3D1A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_sub_80E3D1A){ R0, R3 };
}

/* Typed core of battle_objectCheckPanelSideAndMark_80E3D1A. The object at panel position (x, y) is checked against
 * the panel's parameter word. If the bit for the object's side is set, the object's
 * ExtraVars slot 8 is set to 1. Returns the entry x/y (the original restores r0/r1
 * from the stack) and the object's alliance byte. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 alliance;
} PanelMarkResult;

static PanelMarkResult mark_panel_hit(u32 x, u32 y, u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Convert the XY position to panel coordinates, then look up that panel's parameters. */
    call_convertXYToPanelXY_800E258_result panel = call_convertXYToPanelXY_800E258(x, y);
    u32 panelParams = call_object_getPanelParameters_sub_80E3D1A(panel.r0, panel.r1).r0;

    /* Player-side objects (alliance 0) test bit 26; enemy-side objects test bit 27. */
    u32 alliance = obj->Alliance;
    u32 sideBit = (alliance == 0) ? 0x4000000 : 0x8000000;

    if (panelParams & sideBit)
        ST32(obj_addr + oBattleObject_ExtraVars + 8, 1);

    PanelMarkResult result = { x, y, alliance };
    return result;
}

/* battle_objectCheckPanelSideAndMark_80E3D1A: inputs r0 = x, r1 = y, r5 = object; outputs r0 r1 (unchanged),
 * r2 = object alliance byte. */
Next battle_objectCheckPanelSideAndMark_80E3D1A(void) {
    PanelMarkResult result = mark_panel_hit(R0, R1, R5);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.alliance;
    RETURN_TO_CALLER();
}

/* ── t4_0x31_80E3D68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result_t4_0x31_80E3D68;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_t4_0x31_80E3D68 call_object_updateSprite_t4_0x31_80E3D68(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_t4_0x31_80E3D68){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Runs the object's state handler through its table entry, leaving the
 * handler's own register results as the guest code does. The original
 * loads the handler address into r1 and then branches to it (`bx r1`), so
 * r1 holds that address when the handler starts.
 * The handler's r0 result is discarded because the next instruction overwrites it. */
static void call_state_handler_t4_0x31_80E3D68(u32 handler, u32 state, u32 object) {
    /* register form: the original branches through r1 (`bx r1`) and passes r0 = state
     * and r5 = object. The helper only sets R0 from its parameter, so R1 and R5 are set here. */
    R0 = state;
    R1 = handler;
    R5 = object;
    GUEST_CALL_ADDR(handler);
}

/* Runs the object's state handler, then refreshes its sprite unless HP is odd.
 * Returns HP >> 1 when HP is odd (the carry-set path), else object_updateSprite's r0.
 * Known gap: on the odd-HP path the original ends on LSRS, which sets C from HP bit 0
 * and leaves V unchanged; the adapter only sets N/Z from the result, so C and V are not
 * forwarded there. */
static u32 run_object_state_t4_0x31_80E3D68(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E3D84 + state);   /* table is indexed by the raw state byte */
    call_state_handler_t4_0x31_80E3D68(handler, state, object);

    u32 hp = LD16(object + oBattleObject_HP);
    if (hp & 1)                                  /* carry set: skip the sprite update */
        return hp >> 1;
    return call_object_updateSprite_t4_0x31_80E3D68(object).r0;
}

/* Thin adapter. */
Next t4_0x31_80E3D68(void) {
    R0 = run_object_state_t4_0x31_80E3D68(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80E3D90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80E3D90;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80E3D90 call_sprite_load_sub_80E3D90(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sub_80E3D90){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80E3D90;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80E3D90 call_sprite_loadAnimationData_sub_80E3D90(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80E3D90){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sub_80E3D90(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_80E3D90(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_80E3D90(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2, r3; bool v; } call_sprite_setFlip_result_sub_80E3D90;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_sub_80E3D90 call_sprite_setFlip_sub_80E3D90(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_sub_80E3D90){ R2, R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_objectRunState_result;
/* register form: generated wrapper: battle_objectRunState has no typed C interface yet */
static inline call_battle_objectRunState_result call_battle_objectRunState(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(battle_objectRunState);
    return (call_battle_objectRunState_result){ R0, R1, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set up the sprite for a battle object from its 4-byte record in the table, indexed by Param1.
 * Record: [0] sprite load arg1, [1] sprite load arg2, [2] animation, [3] palette base.
 * Then run the object's state update. r6, r8, r9, r11 and r12 pass through to the state update.
 * The state update gets the table pointer in r7; the caller's r7 is restored by the adapter. */
static void setup_battle_object_sprite(u32 object, u32 r6_entry, u32 r8_entry,
                                       u32 r9_entry, u32 r11_entry, u32 r12_entry) {
    u32 table;
    u32 anim;
    u32 palette;
    u32 flip_value;
    call_sprite_loadAnimationData_result_sub_80E3D90 anim_data;
    call_sprite_setFlip_result_sub_80E3D90 flip;

    table = A_byte_80E3D44 + (LD8(object + oBattleObject_Param1) << 2);

    call_sprite_load_sub_80E3D90(0x80, LD8(table), LD8(table + 1), object);
    call_sprite_loadAnimationData_sub_80E3D90(object);
    call_sprite_noShadow_sub_80E3D90(object);

    anim = LD8(table + 2);
    ST8(object + oBattleObject_CurAnim, anim);
    ST8(object + oBattleObject_CurAnimCopy, anim);
    call_sprite_setAnimation_sub_80E3D90(anim, object);

    anim_data = call_sprite_loadAnimationData_sub_80E3D90(object);

    palette = LD8(table + 3) + LD8(object + oBattleObject_Param3);
    call_sprite_setPalette_sub_80E3D90(palette, object);

    flip_value = LD8(object + oBattleObject_Param2);
    flip = call_sprite_setFlip_sub_80E3D90(flip_value, object);

    /* Mark the sprite as set up, clear HP, and enter the update state. */
    ST8(object + oObjectHeader_Flags, (LD8(object + oObjectHeader_Flags) | 2));
    ST16(object + oBattleObject_HP, 0);
    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);

    call_battle_objectRunState(flip.r2, flip.r3, anim_data.r4, object, r6_entry,
                               table, r8_entry, r9_entry, r11_entry, r12_entry);
}

/* sub_80E3D90: r5 = battle object. The state update leaves its outputs in the registers.
 * The original pops r7 back to its entry value, so restore it here. */
Next sub_80E3D90(void) {
    u32 entry_r7 = R7;
    setup_battle_object_sprite(R5, R6, R8, R9, R11, R12);
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectRunState ── */
/* battle_objectRunState (080E3DE0): run the state handler selected by Param1,
 * then copy the related object's bit 1 into this object's header flags.
 * Adapter outputs: r0 = new flags, r1 = related bit, r2 = 2.
 * NZ come from the new flags; C and V are left by the handler call. */
#define FLAG_RELATED_BIT 0x2u

typedef struct {
    u32 flags;        /* new object header flags (also stored) */
    u32 related_bit;  /* the related object's bit 1 */
} RunStateResult;

/* Calls the handler through its code address (mov lr, pc; bx r1). */
static void call_state_handler_battle_objectRunState(u32 handler_addr) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_addr);
}

static RunStateResult run_object_state_battle_objectRunState(u32 object) {
    /* Pick the handler for this object's state; the table holds one code address per state. */
    u32 state = LD8(object + oBattleObject_Param1);
    u32 handler = LD32(A_off_80E3E10 + state * 4);
    call_state_handler_battle_objectRunState(handler);

    /* Re-read after the handler runs, since it may have changed these fields. */
    u32 related = LD32(object + oBattleObject_RelatedObject1Ptr);
    u32 own_flags = LD8(object + oObjectHeader_Flags) & ~FLAG_RELATED_BIT;
    u32 related_bit = LD8(related + oObjectHeader_Flags) & FLAG_RELATED_BIT;

    RunStateResult result;
    result.flags = own_flags | related_bit;
    result.related_bit = related_bit;
    ST8(object + oObjectHeader_Flags, result.flags);
    return result;
}

/* battle_objectRunState: r5 = battle object */
Next battle_objectRunState(void) {
    RunStateResult result = run_object_state_battle_objectRunState(R5);
    R0 = result.flags;
    R1 = result.related_bit;
    R2 = FLAG_RELATED_BIT;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_killObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battle_killObject;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_killObject call_battle_isTimeStop_battle_killObject(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_killObject){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

enum { RELATED_ACTION_BLOCKS_DESTROY = 0xB };

typedef struct {
    u32 r0, r1;
} KillObjectResult;

/* Kill a battle object: drop its HP to 0 and switch it to the destroy state.
 * While time is stopped it is only left at 1 HP. */
/* register form: the flags differ per path. The time-stop path keeps the flags left by
 * battle_isTimeStop (and the caller's C/V), the others take them from the compare. */
static KillObjectResult kill_object(u32 obj) {
    ST16(obj + oBattleObject_HP, 1);

    call_battle_isTimeStop_result_battle_killObject time_stop = call_battle_isTimeStop_battle_killObject();
    if (!time_stop.z)
        return (KillObjectResult){ time_stop.r0, time_stop.r1 };

    ST16(obj + oBattleObject_HP, 0);

    /* The related object's current action can hold off the destroy state */
    u32 related = LD32(obj + oBattleObject_RelatedObject1Ptr);
    u32 action = LD8(related + oBattleObject_CurAction);
    SET_FLAGS_CMP(action, RELATED_ACTION_BLOCKS_DESTROY);
    if (action == RELATED_ACTION_BLOCKS_DESTROY)
        return (KillObjectResult){ action, RELATED_ACTION_BLOCKS_DESTROY };

    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    SET_FLAGS_NZ(CUR_STATE_DESTROY);
    return (KillObjectResult){ CUR_STATE_DESTROY, RELATED_ACTION_BLOCKS_DESTROY };
}

/* battle_killObject(r5 = battle object) -> r0, r1, flags */
Next battle_killObject(void) {
    KillObjectResult result = kill_object(R5);
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── object_mirrorOwnerState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_battle_isTimeStop_result_object_mirrorOwnerState;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_object_mirrorOwnerState call_battle_isTimeStop_object_mirrorOwnerState(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_object_mirrorOwnerState){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Result of object_mirrorOwnerState: the registers it leaves behind. */
typedef struct {
    u32 end;    /* r0: one past the destination block (object + 0x34 + 12) */
    u32 word0;  /* r1: first word copied from the owner's block */
    u32 word1;  /* r2: second word */
    u32 word3;  /* r3: third word */
} MirrorResult;

/* Unless time is stopped (battle_isTimeStop leaves Z clear), this object's HP is set to 0,
 * and its state is set to DESTROY unless its owner is in action 0xD. Then the owner's
 * 12-byte block at +0x34 is copied into this object's own +0x34 block. The owner pointer
 * is read again after the kill step, as the original does. */
static MirrorResult mirror_owner_state(u32 object) {
    MirrorResult res;
    u32 owner, src, dst;
    u32 word0, word1, word2;

    ST16(object + oBattleObject_HP, 1);

    /* bne skips the kill when Z is clear, so the kill runs when Z is set. */
    if (call_battle_isTimeStop_object_mirrorOwnerState().z) {
        ST16(object + oBattleObject_HP, 0);
        owner = LD32(object + oBattleObject_RelatedObject1Ptr);
        if (LD8(owner + oBattleObject_CurAction) != 0xD)
            ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    }

    /* Copy the owner's block at +0x34 into our own +0x34 block. All loads happen before the stores. */
    owner = LD32(object + oBattleObject_RelatedObject1Ptr);
    src = owner + 0x34;
    dst = object + 0x34;
    word0 = LD32(src);
    word1 = LD32(src + 4);
    word2 = LD32(src + 8);
    ST32(dst, word0);
    ST32(dst + 4, word1);
    ST32(dst + 8, word2);

    res.end = dst + 12;
    res.word0 = word0;
    res.word1 = word1;
    res.word3 = word2;
    return res;
}

/* object_mirrorOwnerState: r5 = object. Returns r0..r3 as the original leaves them.
 * r4 is restored by the original's pop, so it is not written here.
 * The last flag-setting instruction is "add r0, r0, r5" with r0 = 0x34, so the flags come from 0x34 + r5. */
Next object_mirrorOwnerState(void) {
    MirrorResult res = mirror_owner_state(R5);
    R0 = res.end;
    R1 = res.word0;
    R2 = res.word1;
    R3 = res.word3;
    SET_FLAGS_ADD(0x34, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_waitOnRelatedThenDestroy_80E3F6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battleObject_waitOnRelatedThenDestroy_80E3F6C;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_waitOnRelatedThenDestroy_80E3F6C call_battle_isTimeStop_battleObject_waitOnRelatedThenDestroy_80E3F6C(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_waitOnRelatedThenDestroy_80E3F6C){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Result of battleObject_waitOnRelatedThenDestroy_80E3F6C: the r0/r1 it leaves,
 * plus the operands of its last flag-setting instructions. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmpA;      /* SET_FLAGS_CMP(cmpA, cmpB) sets N, Z, C and V */
    u32 cmpB;
    u32 nzValue;   /* SET_FLAGS_NZ(nzValue) then sets N and Z, leaving C and V */
} WaitOnRelatedResult;

static WaitOnRelatedResult waitOnRelatedThenDestroy(u32 self) {
    /* Keep HP at 1 while waiting; start the wait timer if no action is set yet. */
    ST16(self + oBattleObject_HP, 1);
    if (LD8(self + oBattleObject_CurAction) == 0) {
        ST8(self + oBattleObject_CurAction, 4);
        ST16(self + oBattleObject_Timer, 0x1E);
    }

    call_battle_isTimeStop_result_battleObject_waitOnRelatedThenDestroy_80E3F6C stop = call_battle_isTimeStop_battleObject_waitOnRelatedThenDestroy_80E3F6C();
    if (!stop.z) {
        /* Time stop is active: return the callee's r0, r1 and N, Z.
         * Caveat: the original keeps the callee's C and V here. The wrapper does
         * not expose them, so this port sets C = 0 and V = 0 (CMP 0, 1). */
        return (WaitOnRelatedResult){
            .r0 = stop.r0,
            .r1 = stop.r1,
            .cmpA = 0,
            .cmpB = 1,
            .nzValue = stop.n ? 0x80000000u : 1u,
        };
    }

    ST16(self + oBattleObject_HP, 0);
    u32 related = LD32(self + oBattleObject_RelatedObject1Ptr);
    u32 relatedAction = LD8(related + oBattleObject_CurAction);

    if (relatedAction != 0xB) {
        /* Related object is not in action 0xB: destroy this object now. */
        ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
        return (WaitOnRelatedResult){
            .r0 = CUR_STATE_DESTROY,
            .r1 = 0xB,
            .cmpA = relatedAction,
            .cmpB = 0xB,
            .nzValue = CUR_STATE_DESTROY,
        };
    }

    /* Related object is in action 0xB: count the timer down. */
    u16 timer = LD16(self + oBattleObject_Timer);
    s32 remaining = (s32)timer - 1;
    ST16(self + oBattleObject_Timer, (u16)remaining);
    if (remaining > 0) {
        /* Still waiting. */
        return (WaitOnRelatedResult){
            .r0 = (u32)remaining,
            .r1 = 0xB,
            .cmpA = timer,
            .cmpB = 1,
            .nzValue = (u32)remaining,
        };
    }

    /* Timer ran out: destroy this object. */
    ST32(self + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_DESTROY);
    return (WaitOnRelatedResult){
        .r0 = CUR_STATE_DESTROY,
        .r1 = 0xB,
        .cmpA = timer,
        .cmpB = 1,
        .nzValue = CUR_STATE_DESTROY,
    };
}

Next battleObject_waitOnRelatedThenDestroy_80E3F6C(void) {
    WaitOnRelatedResult res = waitOnRelatedThenDestroy(R5);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmpA, res.cmpB);
    SET_FLAGS_NZ(res.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObject31 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnLinkedObject31;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnLinkedObject31 call_object_spawnType4_battle_spawnLinkedObject31(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnLinkedObject31){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Type of the type-4 battle object this spawns */
enum { LINKED_OBJECT_31_ID = 0x31 };

/* Spawn type-4 object #0x31 and link it back to the object that created it.
 * r1-r4 are passed through to the spawner. Returns the new object. */
static u32 spawn_linked_object31(u32 r1, u32 r2, u32 r3, u32 r4, u32 parent) {
    call_object_spawnType4_result_battle_spawnLinkedObject31 spawned =
        call_object_spawnType4_battle_spawnLinkedObject31(LINKED_OBJECT_31_ID, r1, r2, r3, r4);
    u32 object = spawned.r5;

    G(BattleObject, object)->RelatedObject1Ptr = parent;
    return object;
}

/* battle_spawnLinkedObject31(r1-r4 = spawn arguments, r5 = parent object) -> r0 = new object */
Next battle_spawnLinkedObject31(void) {
    u32 parent = R5;
    u32 caller_r6 = R6;
    R0 = spawn_linked_object31(R1, R2, R3, R4, parent);
    SET_FLAGS_ADD(R0, 0);   /* mov r0, r5: N/Z from the object, C and V clear */
    R5 = parent;            /* the spawner leaves the new object in r5; give the caller's back */
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── sub_80E3FC4 ── */
/* State word of the object (offset 8): current state byte plus the action and
 * phase bytes after it, so writing the whole word also resets those to zero. */
#define OBJECT_STATE_WORD 0x08
#define OBJECT_STATE_DESTROY 8

/* Switch the object to its destroy state. Returns the state written, which the
 * original leaves in r1. */
static u32 set_object_destroy_state(u32 object) {
    u32 state = OBJECT_STATE_DESTROY;

    ST32(object + OBJECT_STATE_WORD, state);
    return state;
}

/* sub_80E3FC4(r0 = object) -> r1 = new state, flags NZ of it */
Next sub_80E3FC4(void) {
    R1 = set_object_destroy_state(R0);
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── t4_0x32_80E3FD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_battle_isPaused_result_t4_0x32_80E3FD0;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_t4_0x32_80E3FD0 call_battle_isPaused_t4_0x32_80E3FD0(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_t4_0x32_80E3FD0){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpritePaused_result_t4_0x32_80E3FD0;
/* register form: generated wrapper: object_updateSpritePaused has no typed C interface yet */
static inline call_object_updateSpritePaused_result_t4_0x32_80E3FD0 call_object_updateSpritePaused_t4_0x32_80E3FD0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpritePaused);
    return (call_object_updateSpritePaused_result_t4_0x32_80E3FD0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the state handler selected by the object's current state.
 * The handler takes the state in r0. The object stays in r5, which the
 * handler is expected to leave alone (see update_battle_object_t4_0x32_80E3FD0). */
static void run_state_handler_t4_0x32_80E3FD0(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    GUEST_CALL_ADDR(handler);
}

/* Runs the object's state handler, then refreshes its sprite unless the
 * battle is paused. The object pointer is passed through unchanged, so the
 * sprite update sees the same object the handler saw. */
static void update_battle_object_t4_0x32_80E3FD0(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    /* Jump table entries are indexed by the raw state byte, not scaled by 4. */
    u32 handler = LD32(A_off_80E3FF0 + state);

    run_state_handler_t4_0x32_80E3FD0(state, handler);

    if (call_battle_isPaused_t4_0x32_80E3FD0().r0 == 0)
        call_object_updateSpritePaused_t4_0x32_80E3FD0(object);
}

Next t4_0x32_80E3FD0(void) {
    update_battle_object_t4_0x32_80E3FD0(R5);
    RETURN_TO_CALLER();
}

/* ── spawn_initBattleObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result call_object_setPanelsFromCoordinates_spawn_initBattleObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result){ R5, R6 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_spawn_initBattleObjectSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_spawn_initBattleObjectSprite call_sprite_load_spawn_initBattleObjectSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_spawn_initBattleObjectSprite){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_spawn_initBattleObjectSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_spawn_initBattleObjectSprite call_sprite_loadAnimationData_spawn_initBattleObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_spawn_initBattleObjectSprite){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_spawn_initBattleObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_spawn_initBattleObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_spawn_initBattleObjectSprite;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_spawn_initBattleObjectSprite call_sprite_setPalette_spawn_initBattleObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_spawn_initBattleObjectSprite){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_spawn_initBattleObjectSprite;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_spawn_initBattleObjectSprite call_object_getFlip_spawn_initBattleObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_spawn_initBattleObjectSprite){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result_spawn_initBattleObjectSprite;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_spawn_initBattleObjectSprite call_sprite_setFlip_spawn_initBattleObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_spawn_initBattleObjectSprite){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set up a freshly spawned battle object's sprite: panels, sprite load,
 * shadow off, flags and animation, then palette and flip.
 * Returns the object unchanged (the original preserves r5). */
static u32 spawn_init_battle_object_sprite(u32 object) {
    call_object_setPanelsFromCoordinates_spawn_initBattleObjectSprite(object);
    call_sprite_load_spawn_initBattleObjectSprite(0x80, 0x10, 0x2A, object);
    call_sprite_loadAnimationData_spawn_initBattleObjectSprite(object);
    call_sprite_noShadow_spawn_initBattleObjectSprite(object);

    /* Mark the object as having a sprite (flag bit 1) */
    {
        u8 flags = LD8(object + oObjectHeader_Flags);
        ST8(object + oObjectHeader_Flags, flags | 2);
    }

    /* Start on animation 6 */
    ST8(object + oBattleObject_CurAnim, 6);
    ST8(object + oBattleObject_CurAnimCopy, 6);
    call_sprite_setAnimation_spawn_initBattleObjectSprite(6, object);
    call_sprite_loadAnimationData_spawn_initBattleObjectSprite(object);

    /* Palette 0, then match the object's current flip */
    call_sprite_setPalette_spawn_initBattleObjectSprite(0, object);
    {
        u32 flip = call_object_getFlip_spawn_initBattleObjectSprite(object).r0;
        call_sprite_setFlip_spawn_initBattleObjectSprite(flip, object);
    }

    ST32(object + oBattleObject_CurStateActionPhaseAndPhaseInitialized, CUR_STATE_UPDATE);
    return object;
}

/* spawn_initBattleObjectSprite: r5 = object, result r5 */
Next spawn_initBattleObjectSprite(void) {
    R5 = spawn_init_battle_object_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x33_80E40EC ── */
/* Call a state handler through its code address. It starts with the state offset in r0 and
 * its own address in r1, and whatever it leaves in the registers and flags is passed back. */
static void call_state_handler_t4_0x33_80E40EC(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Time-freeze attack object update: run the handler for the object's current state
 * (begin the time freeze, perform the attack, end the time freeze).
 * CurState is a byte offset into the table of handler pointers. */
static void update_time_freeze_object_t4_0x33_80E40EC(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E4100 + state);

    call_state_handler_t4_0x33_80E40EC(state, handler);
}

/* t4_0x33_80E40EC(r5 = battle object) */
Next t4_0x33_80E40EC(void) {
    update_time_freeze_object_t4_0x33_80E40EC(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezePhase_80E410C ── */
/* Call one phase handler through its address. The handler receives the action
 * offset in r0 and its own address in r1, as the original dispatcher leaves them. */
static void call_dim_phase_handler(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of the screen-dim sequence: dim the screen, draw the
 * chip name, wait on the front panel, then undim. CurAction is the byte offset
 * of the phase's entry in the handler table. */
static void run_dim_screen_phase(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E4120 + action);

    call_dim_phase_handler(action, handler);
}

/* battleObject_dispatchTimeFreezePhase_80E410C(r5 = battle object); results are whatever the phase handler leaves */
Next battleObject_dispatchTimeFreezePhase_80E410C(void) {
    run_dim_screen_phase(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E4164 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E4164;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E4164 call_object_spawnType4_sub_80E4164(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E4164){ R4, R5, R6, R7 };
}

/* What sub_80E4164 leaves in r0-r3 and r5. */
typedef struct {
    u32 object;     /* the spawned object, or 0 if none could be spawned */
    u32 r1;         /* parent's alliance/flip halfword if spawned, else panelX */
    u32 panelY;
    u32 element;
    u32 parent;
} SpawnChildResult_sub_80E4164;

/* Spawn type 4 object 0x33 at (panelX, panelY) as a child of `parent`. The child
 * copies the parent's alliance and facing, and takes its damage word and chip ID
 * from r6/r7 as they are after the spawn call. */
static SpawnChildResult_sub_80E4164 spawn_child_object_33(u32 panelX, u32 panelY, u32 element,
                                              u32 spawnR3, u32 spawnR4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    /* The spawn routine gets the entry r1-r3, which here are panelY, element and r3. */
    call_object_spawnType4_result_sub_80E4164 spawned =
        call_object_spawnType4_sub_80E4164(0x33, panelY, element, spawnR3, spawnR4);
    u32 object = spawned.r5;
    SpawnChildResult_sub_80E4164 result = { object, panelX, panelY, element, parent_addr };

    if (object != 0) {
        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        result.r1 = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = result.r1;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
    }
    return result;
}

/* sub_80E4164(r0 = panel X, r1 = panel Y, r2 = element, r3, r4, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = object, Z set if the spawn failed */
Next sub_80E4164(void) {
    SpawnChildResult_sub_80E4164 result = spawn_child_object_33(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(R0, 0);   /* mov r0, r5: N/Z from the object, C and V clear */
    RETURN_TO_CALLER();
}

/* ── t4_0x34_80E4188 ── */
/* Enter a state handler through its address, passing it what the original
 * leaves in the registers: r0 = state, r1 = handler address. */
static void run_state_handler_t4_0x34_80E4188(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of a time-freeze battle object: run the handler for its
 * current state (begin the time freeze, act, end the time freeze).
 * CurState is already a byte offset into the handler table (0, 4, 8). */
static void update_timefreeze_object_t4_0x34_80E4188(u32 obj) {
    u32 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E419C + state);

    run_state_handler_t4_0x34_80E4188(state, handler);
}

/* t4_0x34_80E4188(r5 = battle object); registers and flags come back as the
 * state handler leaves them. */
Next t4_0x34_80E4188(void) {
    update_timefreeze_object_t4_0x34_80E4188(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E41CC ── */
/* Call one phase handler through its code address. The handler gets the phase in r0 and its
 * own address in r1, as the original leaves them. All other registers and flags pass through,
 * and whatever the handler leaves behind is this function's result. */
static void call_phase_handler_sub_80E41CC(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of this object's action: scan for targets and begin charging,
 * sub_80E4220, dim the screen, then wait 90 frames.
 * CurPhase is a byte offset into the handler table (0, 4, 8, 12). */
static void run_current_phase(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 phase = object->CurPhase;
    u32 handler = LD32(A_off_80E41E0 + phase);

    call_phase_handler_sub_80E41CC(phase, handler);
}

/* sub_80E41CC(r5 = battle object) */
Next sub_80E41CC(void) {
    run_current_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWait90 ── */
enum {
    WAIT90_FRAMES = 0x5A,
    WAIT90_PHASE_STARTED = 4,
    WAIT90_NEXT_ACTION = 0xC
};

typedef struct {
    u32 newTimer; /* timer after this frame's tick, or 0 once the wait is over */
    u32 oldTimer; /* timer before this frame's tick; determines the C and V flags */
} Wait90Result;

/* Battle object phase: wait while the timer counts down from 90, then switch
 * to the next action and reset the phase state. */
static Wait90Result object_phase_wait90(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    Wait90Result result;

    if (object->PhaseInitialized == 0) {
        object->Timer = WAIT90_FRAMES;
        object->PhaseInitialized = WAIT90_PHASE_STARTED;
    }

    result.oldTimer = object->Timer;
    result.newTimer = result.oldTimer - 1;
    object->Timer = result.newTimer;

    if ((s32)result.newTimer < 0) {
        object->CurAction = WAIT90_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
        result.newTimer = 0;
    }
    return result;
}

/* battle_objectPhaseWait90(r5 = battle object) -> r0, flags */
Next battle_objectPhaseWait90(void) {
    Wait90Result result = object_phase_wait90(R5);
    R0 = result.newTimer;
    SET_FLAGS_CMP(result.oldTimer, 1); /* C and V come from the timer decrement */
    SET_FLAGS_NZ(R0);                  /* N and Z match r0 on both paths */
    RETURN_TO_CALLER();
}

/* ── sub_80E4288 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E4288;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E4288 call_object_spawnType4_sub_80E4288(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E4288){ R4, R5, R6, R7 };
}

#define SPAWN_OBJECT_ID 0x34

/* Register values left behind for the caller. */
typedef struct {
    u32 object;  /* the new object, or 0 if none could be spawned */
    u32 r1;      /* parent's alliance/flip halfword, or panelX if the spawn failed */
    u32 panelY;
    u32 element;
    u32 parent;
} SpawnedObject;

/* Spawn type-4 object 0x34 at the given panel, owned by `parent` and facing the
 * same way, carrying the attack's element, damage word and chip ID.
 * r1-r4 are handed through to the spawner unchanged. */
static SpawnedObject spawn_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                         u32 spawnArg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E4288 spawned =
        call_object_spawnType4_sub_80E4288(SPAWN_OBJECT_ID, panelY, element, spawnArg3, spawnArg4);
    SpawnedObject result = { spawned.r5, panelX, panelY, element, parent_addr };
    u32 object = spawned.r5;

    if (object != 0) {
        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        result.r1 = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = result.r1;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
    }
    return result;
}

/* sub_80E4288(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object (Z set if none) */
Next sub_80E4288(void) {
    SpawnedObject spawned = spawn_attack_object(R0, R1, R2, R3, R4, R5);
    R0 = spawned.object;
    R1 = spawned.r1;
    R2 = spawned.panelY;
    R3 = spawned.element;
    R5 = spawned.parent;
    SET_FLAGS_ADD(spawned.object, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x35_80E4344 ── */
/* Call one state handler through its code address. The handler is entered with
 * r0 = state table offset and r1 = its own address, as the original leaves them. */
static void call_state_handler_t4_0x35_80E4344(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Main routine of type-4 object 0x35: run the handler for its current state.
 * CurState is a byte offset into the table of word pointers:
 *   0 = object_initWithParamTable, 4 = sub_80E43A8 (update), 8 = object_freeMemory */
static void run_t4_0x35_state(u32 obj) {
    u32 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E4358 + state);

    call_state_handler_t4_0x35_80E4344(state, handler);
}

/* t4_0x35_80E4344(r5 = battle object); results are those of the state handler */
Next t4_0x35_80E4344(void) {
    run_t4_0x35_state(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnTypeAndCopyAlliance_80E43F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_object_spawnType4_result_sub_80E43F6;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E43F6 call_object_spawnType4_sub_80E43F6(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E43F6){ R1, R2, R3, R4, R5, R6 };
}

/* Type-4 object spawned by this routine */
#define SPAWNED_OBJECT_ID_sub_80E43F6 0x35

/* Spawn type-4 object 0x35 and put it on the parent's side of the battle.
 * Returns what ends up in r1: the parent's alliance if the spawn succeeded,
 * otherwise whatever object_spawnType4 left there. */
static u32 spawn_object_for_parent(u32 parent_addr, u32 r1, u32 r2, u32 r3, u32 r4) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E43F6 spawn =
        call_object_spawnType4_sub_80E43F6(SPAWNED_OBJECT_ID_sub_80E43F6, r1, r2, r3, r4);
    u32 child = spawn.r5;

    if (child == 0)               /* no free object slot */
        return spawn.r1;

    u32 alliance = parent->Alliance;
    G(BattleObject, child)->Alliance = alliance;
    return alliance;
}

/* battleObject_spawnTypeAndCopyAlliance_80E43F6(r1..r4 = spawn arguments, r5 = parent object) */
Next battleObject_spawnTypeAndCopyAlliance_80E43F6(void) {
    u32 parent = R5;
    R1 = spawn_object_for_parent(parent, R1, R2, R3, R4);
    R5 = parent;                  /* the spawn left the new object in r5 */
    SET_FLAGS_ADD(0, 0);          /* carry and overflow end up clear */
    RETURN_TO_CALLER();
}

/* ── t4_0x3b_80E4910 ── */
/* Call a time-freeze state handler through its code address.
 * r0 holds the state offset and r1 the handler address, as in the original.
 * The handler's registers and flags pass through to our caller. */
static u32 call_state_handler_t4_0x3b_80E4910(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run the handler for the object's current state:
 * time freeze begin, the active phase (battleObject_runTimeFreezeStep_80E4930), or time freeze end.
 * CurState is a byte offset into the table of handlers. */
static void run_timefreeze_state_t4_0x3b_80E4910(u32 obj) {
    u32 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E4924 + state);

    call_state_handler_t4_0x3b_80E4910(state, handler);
}

/* t4_0x3b_80E4910(r5 = battle object) */
Next t4_0x3b_80E4910(void) {
    run_timefreeze_state_t4_0x3b_80E4910(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runTimeFreezeStep_80E4930 ── */
/* Call one phase handler through its code address. The handler is entered with
 * r0 = action and r1 = its own address, as the original leaves them. */
static void call_dim_attack_phase(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of a screen-dimming attack object:
 * dim the screen, show the chip name, wait on the related navi, then undim.
 * CurAction is a byte offset into the handler table (0, 4, 8 or 12). */
static void run_dim_attack_phase(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 action = obj->CurAction;
    u32 handler = LD32(A_off_80E4944 + action);

    call_dim_attack_phase(action, handler);
}

/* battleObject_runTimeFreezeStep_80E4930(r5 = battle object); outputs are whatever the phase handler leaves */
Next battleObject_runTimeFreezeStep_80E4930(void) {
    run_dim_attack_phase(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E49A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E49A2;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E49A2 call_object_spawnType4_sub_80E49A2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E49A2){ R4, R5, R6, R7 };
}

enum { SPAWNED_OBJECT_ID_sub_80E49A2 = 0x3B };

typedef struct {
    u32 object;   /* spawned object, 0 if the spawn failed */
    u32 r1;       /* panelX, or the parent's alliance/flip halfword after a spawn */
    u32 panelY;
    u32 element;
    u32 parent;
} AttachedSpawn;

/* Spawn a type-4 object belonging to `parent` at the given panel, giving it the
 * parent's alliance and facing plus the element, damage word and chip ID. */
static AttachedSpawn spawn_attached_object_sub_80E49A2(u32 panelX, u32 panelY, u32 element,
                                           u32 spawnR3, u32 spawnR4, u32 parent_addr,
                                           u32 damage, u32 chipId) {
    BattleObject *parent = G(BattleObject, parent_addr);
    AttachedSpawn result = { 0, panelX, panelY, element, parent_addr };

    /* the spawner hands back the new object in r5 */
    result.object = call_object_spawnType4_sub_80E49A2(SPAWNED_OBJECT_ID_sub_80E49A2, panelY, element,
                                           spawnR3, spawnR4).r5;
    if (result.object != 0) {
        ST8(result.object + oBattleObject_PanelX, panelX);
        ST8(result.object + oBattleObject_PanelY, panelY);
        ST8(result.object + oBattleObject_Element, element);
        ST32(result.object + oBattleObject_RelatedObject1Ptr, parent_addr);

        result.r1 = parent->AllianceAndDirectionFlip;
        ST16(result.object + oBattleObject_AllianceAndDirectionFlip, result.r1);

        ST32(result.object + oBattleObject_DamageAndStaminaDamageCounterDisabler, damage);
        ST32(result.object + oBattleObject_ChipID, chipId);
    }
    return result;
}

/* sub_80E49A2(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawner args,
 *             r5 = parent, r6 = damage, r7 = chip ID) -> r0 = object, Z if none */
Next sub_80E49A2(void) {
    AttachedSpawn spawn = spawn_attached_object_sub_80E49A2(R0, R1, R2, R3, R4, R5, R6, R7);
    R0 = spawn.object;
    R1 = spawn.r1;
    R2 = spawn.panelY;
    R3 = spawn.element;
    R5 = spawn.parent;
    SET_FLAGS_ADD(spawn.object, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x3c_80E4A1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_battleObject_updateSpriteAnimIfChanged_801BCD0_result;
/* register form: generated wrapper: battleObject_updateSpriteAnimIfChanged_801BCD0 has no typed C interface yet */
static inline call_battleObject_updateSpriteAnimIfChanged_801BCD0_result call_battleObject_updateSpriteAnimIfChanged_801BCD0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateSpriteAnimIfChanged_801BCD0);
    return (call_battleObject_updateSpriteAnimIfChanged_801BCD0_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_battleObject_tickSpriteAnim_801BC24_result;
/* register form: generated wrapper: battleObject_tickSpriteAnim_801BC24 has no typed C interface yet */
static inline call_battleObject_tickSpriteAnim_801BC24_result call_battleObject_tickSpriteAnim_801BC24(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickSpriteAnim_801BC24);
    return (call_battleObject_tickSpriteAnim_801BC24_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* t4_0x3c_80E4A1C — per-frame tick for the arm-attack battle object (arrives in r5).
 *
 * The object's BattleObject.CurState byte indexes the handler table at
 * off_80E4A40. Note the original indexes it with the raw byte value
 * ("ldr r1, [r1, r0]" — no *4), so the dispatch must do exactly the same.
 * After the handler returns, CurState is re-read (the handler may have
 * changed it): state 8 gets the full sprite-animation update, any other
 * state just ticks the animation. r5 ends up as the last callee left it. */

/* register form: the original dispatches with "mov lr, pc / bx r1" through an
 * address read from the jump table, so no typed wrapper covers these handlers;
 * the handler may also change r5, which is handed back through out_object. */
static u32 call_curState_handler(u32 handler, u32 state, u32 object, u32 *out_object) {
    R0 = state;    /* handler is entered with r0 = the CurState byte */
    R1 = handler;  /* ... r1 = the handler's own address (as the original leaves it) */
    R5 = object;   /* ... r5 = the battle object */
    GUEST_CALL_ADDR(handler);
    *out_object = R5;   /* pick up the handler's possibly updated object pointer */
    return R0;          /* r0 is clobbered by contract; value unused */
}

/* Typed body: r5 = the battle object. r10 reaches the animation callees
 * untouched (their wrappers keep it as on entry). */
static u32 arm_attack_object_tick(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    /* Dispatch to the handler for the current state (raw byte offset). */
    u32 state = object->CurState;
    u32 handler = LD32(A_off_80E4A40 + state);

    u32 handled = object_addr;
    call_curState_handler(handler, state, object_addr, &handled);

    /* The handler may have changed the state: re-read it before branching. */
    if (G(BattleObject, handled)->CurState == CUR_STATE_DESTROY)
        return call_battleObject_updateSpriteAnimIfChanged_801BCD0(handled).r5;
    return call_battleObject_tickSpriteAnim_801BC24(handled).r5;
}

Next t4_0x3c_80E4A1C(void) {
    R5 = arm_attack_object_tick(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectTickAction3_80E4A4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sub_80E4A4C;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_80E4A4C call_sprite_getFrameParameters_sub_80E4A4C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_80E4A4C){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5; } call_sub_8016C9C_result;
/* register form: generated wrapper: object_freeMemoryWrapper_8016C9C has no typed C interface yet */
static inline call_sub_8016C9C_result call_sub_8016C9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemoryWrapper_8016C9C);
    return (call_sub_8016C9C_result){ R5 };
}

/* Tick a battle object's current action.
 * If no action is queued (CurAction == 0), start action 3 along with its animation.
 * Otherwise ask the sprite for its frame parameters and, when the 0x80 flag is set
 * (animation finished), run the action-completion routine object_freeMemoryWrapper_8016C9C.
 * The object pointer in r5 is passed through unchanged. */
static void battle_object_tick_action(u32 obj_addr)
{
    BattleObject *obj = G(BattleObject, obj_addr);
    if (obj->CurAction == 0) {
        /* Nothing queued: begin action 3 and its matching animation. */
        obj->CurAction = 3;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        return;
    }

    u32 frameParams = call_sprite_getFrameParameters_sub_80E4A4C(obj_addr).r0;
    if (frameParams & 0x80)
        call_sub_8016C9C(obj_addr);
}

/* battle_objectTickAction3_80E4A4C(r5 = battle object) -> r5 unchanged */
Next battle_objectTickAction3_80E4A4C(void) {
    battle_object_tick_action(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnArmAttackObject ── */
#define oBattleObject_CurStateActionPhaseAndPhaseInitialized_battle_spawnArmAttackObject 0x8u
#define CUR_STATE_UPDATE_battle_spawnArmAttackObject 0x4u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battle_spawnArmAttackObject;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_spawnArmAttackObject call_sprite_load_battle_spawnArmAttackObject(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_spawnArmAttackObject){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_spawnArmAttackObject;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_spawnArmAttackObject call_sprite_loadAnimationData_battle_spawnArmAttackObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_spawnArmAttackObject){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_spawnArmAttackObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_spawnArmAttackObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_spawnArmAttackObject;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_spawnArmAttackObject call_object_getFlip_battle_spawnArmAttackObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_spawnArmAttackObject){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_battle_spawnArmAttackObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r5; } call_battleObject_updateAttachedArmCoords_80E4AAE_result;
/* register form: generated wrapper: battleObject_updateAttachedArmCoords_80E4AAE has no typed C interface yet */
static inline call_battleObject_updateAttachedArmCoords_80E4AAE_result call_battleObject_updateAttachedArmCoords_80E4AAE(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateAttachedArmCoords_80E4AAE);
    return (call_battleObject_updateAttachedArmCoords_80E4AAE_result){ R5 };
}

/* Spawn the "arm attack" effect object: load its sprite, flag the object,
 * start its spawn animation and hand control to the per-frame update state. */

/* battle_spawnArmAttackObject body: obj lives in r5 throughout and is the
 * only value callers see afterwards (r4 is popped, so its callee value dies). */
static u32 spawn_arm_attack_object(u32 obj) {
    /* Load the arm-attack sprite resources (0x80/0xC/0x20 as in the original). */
    obj = call_sprite_load_battle_spawnArmAttackObject(0x80, 0xC, 0x20, obj).r5;
    obj = call_sprite_loadAnimationData_battle_spawnArmAttackObject(obj).r5;
    call_sprite_noShadow_battle_spawnArmAttackObject(obj);

    /* Mark the object with the arm-attack flag bit. */
    G(ObjectHeader, obj)->Flags = G(ObjectHeader, obj)->Flags | OBJECT_FLAG_VISIBLE;

    /* Start animation #2 (the spawn animation) and refresh its data. */
    G(BattleObject, obj)->CurAnim = CUR_ANIM_SETTLE;
    G(BattleObject, obj)->CurAnimCopy = BATTLE_OBJ_ANIM_VARIANT_SPAWN;
    call_sprite_setAnimation_battle_spawnArmAttackObject(2, obj);

    obj = call_sprite_loadAnimationData_battle_spawnArmAttackObject(obj).r5;
    obj = call_sprite_update(obj).r5;

    /* Mirror the object's facing onto the sprite. */
    call_sprite_setFlip_battle_spawnArmAttackObject(call_object_getFlip_battle_spawnArmAttackObject(obj).r0, obj);

    /* Hand the object over to the update state. */
    ST32(obj + oBattleObject_CurStateActionPhaseAndPhaseInitialized_battle_spawnArmAttackObject, CUR_STATE_UPDATE_battle_spawnArmAttackObject);
    return call_battleObject_updateAttachedArmCoords_80E4AAE(obj).r5;
}

/* battle_spawnArmAttackObject(r5 = object, r10 = battle context) -> r5 = object */
Next battle_spawnArmAttackObject(void) {
    R5 = spawn_arm_attack_object(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateAttachedArmCoords_80E4AAE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4, r5; } call_getBattleArmPositionMaybe_8018810_result_battleObject_updateAttachedArmCoords_80E4AAE;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result_battleObject_updateAttachedArmCoords_80E4AAE call_getBattleArmPositionMaybe_8018810_battleObject_updateAttachedArmCoords_80E4AAE(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result_battleObject_updateAttachedArmCoords_80E4AAE){ R0, R1, R4, R5 };
}

typedef struct { u32 r0, r2; } call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result;
/* register form: generated wrapper: obj_getSpriteFlag10AndRenderInfoHigh_8002F3E has no typed C interface yet */
static inline call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E(u32 r0) {
    R0 = r0;
    GUEST_CALL(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E);
    return (call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E_result){ R0, R2 };
}

typedef struct { u32 r0, r2; } call_sprite_getMosaicScalingParameters_result;
/* register form: generated wrapper: sprite_getMosaicScalingParameters has no typed C interface yet */
static inline call_sprite_getMosaicScalingParameters_result call_sprite_getMosaicScalingParameters(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_getMosaicScalingParameters);
    return (call_sprite_getMosaicScalingParameters_result){ R0, R2 };
}

typedef struct { u32 r3, r7; } call_sprite_setAlpha_result;
/* register form: generated wrapper: sprite_setAlpha has no typed C interface yet */
static inline call_sprite_setAlpha_result call_sprite_setAlpha(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setAlpha);
    return (call_sprite_setAlpha_result){ R3, R7 };
}

u32 set_panels_from_object(u32 obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates(u32 obj) {
    set_panels_from_object(obj);
}

typedef struct { bool z, n, c, v; } call_object_isCurrentPanelValid_result_battleObject_updateAttachedArmCoords_80E4AAE;
/* register form: generated wrapper: object_isCurrentPanelValid has no typed C interface yet */
static inline call_object_isCurrentPanelValid_result_battleObject_updateAttachedArmCoords_80E4AAE call_object_isCurrentPanelValid_battleObject_updateAttachedArmCoords_80E4AAE(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_isCurrentPanelValid);
    return (call_object_isCurrentPanelValid_result_battleObject_updateAttachedArmCoords_80E4AAE){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_updateAttachedArmCoords_80E4AAE(u32 object) {
    return object_read_flags(object);
}

/* Calls loc_8002F02 (0x08002F02), which has no generated wrapper.
 * It takes no parameters, so the r0/r2 left by the previous call pass through unchanged. */
static void invoke_loc_8002F02(void) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(0x08002F02);
}

enum {
    ARM_POSITION_SELECTOR = 0x1E,    /* second argument to getBattleArmPositionMaybe */
    ARM_BLOCK_OFFSET      = 0x34,    /* offset of the 12-byte coordinate block in a battle object */
    COORD_WORD_BIAS       = 0x20000, /* fixed-point bias subtracted from two of the copied words */
    ATTACH_FLAG_BIT       = 0x02     /* header flag bit that mirrors the arm's flag bit */
};

/* Copies the arm's coordinate block onto this object, moved by the arm's position.
 * Then, unless the object's ExtraVars word is zero, it syncs the attach flag from the arm.
 * If the arm's sync flag is clear, the object is switched to the destroy state.
 * Returns obj unchanged. */
static u32 update_attached_arm_coords(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    BattleObject *arm = G(BattleObject, obj->RelatedObject1Ptr);

    call_getBattleArmPositionMaybe_8018810_result_battleObject_updateAttachedArmCoords_80E4AAE pos =
        call_getBattleArmPositionMaybe_8018810_battleObject_updateAttachedArmCoords_80E4AAE(arm->NameID,
                                               ARM_POSITION_SELECTOR,
                                               arm->Alliance,
                                               arm->DirectionFlip);

    /* Read all three words from the arm before writing any of them to the object. */
    u32 arm_block = (uintptr_t)arm + ARM_BLOCK_OFFSET;
    u32 obj_block = obj_addr + ARM_BLOCK_OFFSET;
    u32 new_x = LD32(arm_block)     + (pos.r0 << 16);
    u32 new_z = LD32(arm_block + 4) - COORD_WORD_BIAS;
    u32 new_y = LD32(arm_block + 8) + (pos.r1 << 16) - COORD_WORD_BIAS;
    ST32(obj_block,     new_x);
    ST32(obj_block + 4, new_z);
    ST32(obj_block + 8, new_y);

    /* Sprite and panel updates. */
    call_obj_getSpriteFlag10AndRenderInfoHigh_8002F3E((uintptr_t)arm);
    invoke_loc_8002F02();
    call_sprite_getMosaicScalingParameters_result mosaic =
        call_sprite_getMosaicScalingParameters((uintptr_t)arm);
    call_sprite_setAlpha(mosaic.r0, mosaic.r2, obj_addr);
    call_object_setPanelsFromCoordinates(obj_addr);
    call_object_isCurrentPanelValid_result_battleObject_updateAttachedArmCoords_80E4AAE panel = call_object_isCurrentPanelValid_battleObject_updateAttachedArmCoords_80E4AAE(obj_addr);

    /* The original's BNE skips the clear when Z is clear, so the flag is dropped only when Z is set. */
    if (panel.z)
        obj->Flags = obj->Flags & ~ATTACH_FLAG_BIT;

    /* A zero ExtraVars word means the object has nothing to sync and goes straight to destroy. */
    if (LD32(LD32(obj_addr + oBattleObject_ExtraVars)) != 0) {
        u32 flags = (obj->Flags & ~ATTACH_FLAG_BIT)
                  | (arm->Flags & ATTACH_FLAG_BIT);
        obj->Flags = flags;

        /* Keep the object alive while the arm reports bit 31 set. */
        if (call_object_getFlag_battleObject_updateAttachedArmCoords_80E4AAE((uintptr_t)arm) & 0x80000000u)
            return obj_addr;
    }

    /* Destroy: clear the ExtraVars word and enter the destroy state. */
    ST32(LD32(obj_addr + oBattleObject_ExtraVars), 0);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return obj_addr;
}

/* 80E4AAE: r5 = object (preserved; no flags output). */
Next battleObject_updateAttachedArmCoords_80E4AAE(void) {
    R5 = update_attached_arm_coords(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObj3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_object_spawnType4_result;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result call_object_spawnType4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result){ R3, R4, R5, R6, R7 };
}

/* battle_spawnLinkedObj3C: spawn battle object type 0x3C and link it to a parent object.
 *
 * Inputs (r1-r4): spawn arguments passed straight through to object_spawnType4.
 * r5: parent battle object — the new object inherits its alliance/direction-flip
 *     halfword and stores a back-pointer to it.
 * r7: extra-vars block of the owner; its first word receives the new object.
 *
 * If the spawn fails (object_spawnType4 returns NULL in r5) nothing is linked.
 * r3 and r6 are whatever object_spawnType4 left behind; r5 passes through unchanged
 * (the original saves and restores it around the spawn call). */
typedef struct {
    u32 r3;      /* untouched leftover from object_spawnType4 */
    u32 parent;  /* r5: the parent object, unchanged */
    u32 r6;      /* untouched leftover from object_spawnType4 */
} linked_obj3c_result_t;

static linked_obj3c_result_t spawn_linked_object_3C(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                    u32 parent_addr, u32 extraVars) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result spawn = call_object_spawnType4(0x3C, arg1, arg2, arg3, arg4);
    u32 newObject = spawn.r5;

    if (newObject != 0) {
        /* Copy the parent's alliance/direction-flip and record the mutual link. */
        G(BattleObject, newObject)->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, newObject)->RelatedObject1Ptr = parent_addr;
        ST32(newObject + oBattleObject_ExtraVars, extraVars);
        ST32(extraVars, newObject);

        /* Mark the new object with flag bits 0x14. */
        G(ObjectHeader, newObject)->Flags = G(ObjectHeader, newObject)->Flags | (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
    }

    return (linked_obj3c_result_t){ spawn.r3, parent_addr, spawn.r6 };
}

/* r1-r4: spawn args, r5: parent object, r7: extra-vars block -> r3 r5 r6 */
Next battle_spawnLinkedObj3C(void) {
    linked_obj3c_result_t res = spawn_linked_object_3C(R1, R2, R3, R4, R5, R7);
    R3 = res.r3;
    R5 = res.parent;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── t4_0x40_80E50C4 ── */
/* Calls the state handler at `handler`. The handler takes its object in r5 and
 * its state in r0, so both are set before the call. */
static void invoke_state_handler(u32 handler, u32 state, u32 obj) { /* register form: calls through a guest code address (noted by the tool) */
    R5 = obj;
    R0 = state;
    GUEST_CALL_ADDR(handler);
}

/* Looks up the handler for the object's current state and runs it. The table is
 * indexed by the raw state byte, as in the original. */
static void run_state_handler(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u8 state = obj->CurState;
    u32 handler = LD32(A_off_80E50D8 + state);
    invoke_state_handler(handler, state, obj_addr);
}

/* t4_0x40_80E50C4: runs the handler for the current state of the object in r5.
 * The handler's register results are left in place, so there are no outputs to write. */
Next t4_0x40_80E50C4(void) {
    run_state_handler(R5);
    RETURN_TO_CALLER();
}

/* ── object_initExtraVarsAndEnterUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_ai_sortEnemyPanelCoords_result;
/* register form: generated wrapper: ai_sortEnemyPanelCoords has no typed C interface yet */
static inline call_ai_sortEnemyPanelCoords_result call_ai_sortEnemyPanelCoords(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(ai_sortEnemyPanelCoords);
    return (call_ai_sortEnemyPanelCoords_result){ R5 };
}

typedef struct { u32 r5; } call_object_scriptedEffectTick_result;
/* register form: generated wrapper: object_scriptedEffectTick has no typed C interface yet */
static inline call_object_scriptedEffectTick_result call_object_scriptedEffectTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_scriptedEffectTick);
    return (call_object_scriptedEffectTick_result){ R5 };
}

/* Start a battle object's update state: sort its panel coords, set up its extra
 * variables, Param2 and current state, then tick its scripted effect once.
 * Returns the object pointer (r5) from the final tick. */
#define EXTRA_VARS_BASE_OFFSET 0x64
#define PARAM2_UPDATE_VALUE    3

static u32 init_extra_vars_and_enter_update(u32 sort_arg_r4, u32 object, u32 sort_arg_r6) {
    object = call_ai_sortEnemyPanelCoords(sort_arg_r4, object, sort_arg_r6).r5;

    ST32(object + oBattleObject_ExtraVars, object + EXTRA_VARS_BASE_OFFSET);
    G(BattleObject, object)->Param2 = PARAM2_UPDATE_VALUE;
    G(BattleObject, object)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return call_object_scriptedEffectTick(object).r5;
}

/* object_initExtraVarsAndEnterUpdate(r4, r5 = object, r6) -> r5 */
Next object_initExtraVarsAndEnterUpdate(void) {
    R5 = init_extra_vars_and_enter_update(R4, R5, R6);
    RETURN_TO_CALLER();
}

/* ── object_scriptedEffectTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 over_flag, aux_a, aux_b; } call_battle_isBattleOver_result_object_scriptedEffectTick;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_object_scriptedEffectTick call_battle_isBattleOver_object_scriptedEffectTick(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_object_scriptedEffectTick){ R0, R1, R3 };
}

typedef struct { u32 spawn_a, spawn_b, spawn_c, spawn_d; } call_sub_80CE6E6_result;
/* register form: generated wrapper: battle_spawnPanelObjectFromSource_80CE6E6 has no typed C interface yet */
static inline call_sub_80CE6E6_result call_sub_80CE6E6(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnPanelObjectFromSource_80CE6E6);
    return (call_sub_80CE6E6_result){ R1, R3, R5, R7 };
}

/* Per-frame tick for a scripted-effect battle object.
 *
 * - If the battle is already over, the object is destroyed immediately.
 * - On the first tick of its action (CurAction == 0) the action is marked
 *   started, one byte is consumed from the object's extra-data stream, and
 *   battle_spawnPanelObjectFromSource_80CE6E6 spawns the scripted effect from its fields (low 3 bits,
 *   high nibble, element, param1); the action Timer is then seeded with 8.
 * - Every tick the Timer counts down; when it expires, Param2 counts the
 *   remaining repetitions: while any remain, CurAction is cleared so the
 *   effect runs again, otherwise the object is destroyed.
 *
 * Register-free: the callee's clobbers of the saved registers are restored
 * by the adapter, so this function only works on its object parameter. */
static void scripted_effect_tick(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    bool destroyed = false;

    /* battle_isBattleOver reads the toolkit battle state: non-zero means over */
    if (call_battle_isBattleOver_object_scriptedEffectTick().over_flag != 0) {
        destroyed = true;
    } else {
        /* First frame of the scripted action: kick off the sub-effect. */
        if (obj->CurAction == 0) {
            obj->CurAction = 1;

            /* Consume one extra-data byte and split it into fields. */
            u32 extra = LD32(obj_addr + oBattleObject_ExtraVars);
            ST32(obj_addr + oBattleObject_ExtraVars, extra + 1);
            u8 script = LD8(extra);
            u32 low3  = script & 0x07;
            u32 high4 = script >> 4;

            u32 element  = obj->Element;
            u32 param1   = obj->Param1;
            u32 disabler = obj->DamageAndStaminaDamageCounterDisabler;

            call_sub_80CE6E6(low3, high4, element, 0, param1, obj_addr, disabler);

            obj->Timer = BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP;
        }

        /* Countdown the action timer, then the repetition counter. */
        s32 timer = obj->Timer - 1;
        obj->Timer = timer;
        if (timer <= 0) {                       /* the action timer has run out */
            u32 repeats = obj->Param2 - 1;
            obj->Param2 = repeats;
            if (repeats != 0)
                obj->CurAction = 0;  /* restart the action */
            else
                destroyed = true;                        /* no repetitions left */
        }
    }

    if (destroyed)
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next object_scriptedEffectTick(void) {
    u32 entry_r4 = R4; /* register form: the callee clobbers r4 and r6; the original push {r4,r6} / pop restores them */
    u32 entry_r6 = R6; /* register form: saved entry r6 for the restore below */
    scripted_effect_tick(R5);
    R4 = entry_r4; /* register form: restore r4 (original pop) */
    R6 = entry_r6; /* register form: restore r6 (original pop) */
    RETURN_TO_CALLER();
}

/* ── battle_spawnHitObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r5, r6, r7; } call_object_spawnType4_result_battle_spawnHitObject;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnHitObject call_object_spawnType4_battle_spawnHitObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnHitObject){ R1, R3, R5, R6, R7 };
}

/* battle_spawnHitObject (080E5150): spawn a 0x40-type hit object and link it to the
 * source object. If the spawn fails (NULL), nothing is written.
 * Returns r1 (the callee's r1 on failure, else the cleared header flags byte) and r5 (unchanged). */
typedef struct {
    u32 r1;
    u32 r5;
} hit_object_result;

static hit_object_result spawn_hit_object(u32 spawn_r1, u32 element, u32 spawn_r3,
                                          u32 spawn_r4, u32 source_addr) {
    BattleObject *source = G(BattleObject, source_addr);
    call_object_spawnType4_result_battle_spawnHitObject spawn =
        call_object_spawnType4_battle_spawnHitObject(0x40, spawn_r1, element, spawn_r3, spawn_r4);
    u32 object = spawn.r5;
    hit_object_result out = { spawn.r1, source_addr };

    if (object == 0)
        return out;

    /* Link the new object to its source and copy the source's alliance/direction bits */
    G(BattleObject, object)->RelatedObject1Ptr = source_addr;
    G(BattleObject, object)->Element = element;
    G(BattleObject, object)->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
    G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawn.r6;

    /* Clear header flag bit 4 */
    {
        u32 flags = G(ObjectHeader, object)->Flags & ~0x10u;
        G(ObjectHeader, object)->Flags = flags;
        out.r1 = flags;
    }
    return out;
}

/* battle_spawnHitObject: r1..r4 -> spawn arguments, r5 -> source object */
Next battle_spawnHitObject(void) {
    hit_object_result out = spawn_hit_object(R1, R2, R3, R4, R5);
    R1 = out.r1;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── ai_sortEnemyPanelCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_object_getEnemyByNameRange_result_ai_sortEnemyPanelCoords;
/* register form: generated wrapper: object_getEnemyByNameRange has no typed C interface yet */
static inline call_object_getEnemyByNameRange_result_ai_sortEnemyPanelCoords call_object_getEnemyByNameRange_ai_sortEnemyPanelCoords(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getEnemyByNameRange);
    return (call_object_getEnemyByNameRange_result_ai_sortEnemyPanelCoords){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r7; } call_GetPositiveSignedRNG_result_ai_sortEnemyPanelCoords;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_ai_sortEnemyPanelCoords call_GetPositiveSignedRNG_ai_sortEnemyPanelCoords(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_ai_sortEnemyPanelCoords){ R0, R7 };
}

typedef struct { u32 r0, r1, r3; } call_battle_orderPairByAllianceFlip_result;
/* register form: generated wrapper: battle_orderPairByAllianceFlip has no typed C interface yet */
static inline call_battle_orderPairByAllianceFlip_result call_battle_orderPairByAllianceFlip(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_orderPairByAllianceFlip);
    return (call_battle_orderPairByAllianceFlip_result){ R0, R1, R3 };
}

/* Sort the panel coordinates of up to three enemies into the battle object's
 * packed byte array at offset 0x64, ordered ascending by alliance-aware comparison. */
static void ai_sortEnemyPanelCoords_impl(u32 input_r4, u32 battleObj,
                                         u32 input_r6, u32 input_r7, u32 input_r10) {
    /* register form: the enemy-pointer buffer must live at a guest-addressable
     * stack slot because object_getEnemyByNameRange writes enemy pointers there. */
    SP -= 0x10;
    u32 buf = SP;

    u32 allianceFlip = LD8(battleObj + oBattleObject_Alliance) ^ 1;

    /* Collect enemies whose name IDs fall in [0, 0xAE); writes to buf[0..count1). */
    call_object_getEnemyByNameRange_result_ai_sortEnemyPanelCoords first = call_object_getEnemyByNameRange_ai_sortEnemyPanelCoords(
        buf, 0, 0xAE, allianceFlip, input_r4, battleObj, input_r6, buf);
    u32 count1 = first.r0;

    /* Collect enemies whose name IDs fall in [0x100, 0x1C3); writes to buf[count1..total). */
    call_object_getEnemyByNameRange_result_ai_sortEnemyPanelCoords second = call_object_getEnemyByNameRange_ai_sortEnemyPanelCoords(
        buf + (count1 << 2), 0x100, 0x1C3, allianceFlip,
        count1, battleObj, input_r6, buf);
    u32 total = count1 + second.r0;

    if ((s32)total == 2) {
        /* Exactly two matches: fill the third slot with the higher-HP enemy. */
        u32 e0 = LD32(buf);
        u32 e1 = LD32(buf + 4);
        u32 hp0 = LD16(e0 + oBattleObject_HP);
        u32 hp1 = LD16(e1 + oBattleObject_HP);
        u32 chosen;
        if (hp0 < hp1) {
            chosen = e1;
        } else if (hp0 > hp1) {
            chosen = e0;
        } else {
            /* Tie: RNG masked with 4 selects buf[0] or buf[1]. */
            u32 rng = call_GetPositiveSignedRNG_ai_sortEnemyPanelCoords().r0;
            chosen = LD32(buf + (rng & 4));
        }
        ST32(buf + 8, chosen);
    } else if ((s32)total < 2) {
        /* Fewer than two matches: duplicate the first enemy in all three slots. */
        u32 e0 = LD32(buf);
        ST32(buf + 4, e0);
        ST32(buf + 8, e0);
    }
    /* total > 2: both ranges already filled three distinct entries; nothing extra. */

    /* Pack each enemy's (panelY << 4 | panelX) into the 3-byte array. */
    u32 panelArr = battleObj + 0x64;
    for (s32 i = 0; i < 3; i++) {
        u32 enemy = LD32(buf + (i << 2));
        u32 px = LD8(enemy + oBattleObject_PanelX);
        u32 py = LD8(enemy + oBattleObject_PanelY);
        ST8(panelArr + i, px | (py << 4));
    }

    /* Selection-sort style: pass 2 compares [0] vs [1] and [0] vs [2];
     * pass 1 compares [1] vs [2].  Each pair goes through the alliance-aware comparator. */
    for (s32 outer = 2; outer > 0; outer--) {
        u32 a = panelArr + (2 - outer);
        u32 b = a + 1;
        for (s32 inner = outer; inner > 0; inner--) {
            call_battle_orderPairByAllianceFlip_result pair =
                call_battle_orderPairByAllianceFlip(LD8(a), LD8(b), battleObj);
            ST8(a, pair.r0);
            ST8(b, pair.r1);
            b++;
        }
    }

    SP += 0x10;
}

/* ai_sortEnemyPanelCoords(r4, r5=battleObj, r6, r10, lr) -> r5 preserved */
Next ai_sortEnemyPanelCoords(void) {
    /* register form: original push {r4,r6,r7,lr}/pop preserves these across
     * wrapper calls that clobber them; no C equivalent exists. */
    u32 s4 = R4, s6 = R6, s7 = R7;
    ai_sortEnemyPanelCoords_impl(s4, R5, s6, s7, R10);
    R4 = s4; R6 = s6; R7 = s7;
    RETURN_TO_CALLER();
}

/* ── battle_orderPairByAllianceFlip ── */
/* Two values returned by the ordering helper. */
typedef struct {
    u32 first;
    u32 second;
} OrderedPair;

/* Mask that takes the low nibble of a value: the battle sort key. */
enum { SORT_KEY_NIBBLE_MASK = 0xF };

/* Orders a pair of values by their low nibbles (battle sort key).
 * When the object's alliance and direction-flip agree, the lower nibble
 * goes first; when they differ, the order is reversed. Equal nibbles
 * fall back to a signed compare of the full values, which is not
 * reversed by the flip. */
static OrderedPair order_pair_by_alliance_flip(u32 valueA, u32 valueB, BattleObject *object) {
    u8 alliance = object->Alliance;
    u8 directionFlip = object->DirectionFlip;
    bool flipped = (alliance ^ directionFlip) != 0;

    u32 nibbleA = valueA & SORT_KEY_NIBBLE_MASK;
    u32 nibbleB = valueB & SORT_KEY_NIBBLE_MASK;
    int nibbleOrder = (nibbleA > nibbleB) - (nibbleA < nibbleB);

    /* Positive means "swap" once the flip is taken into account. */
    int swapVote = flipped ? nibbleOrder : -nibbleOrder;

    bool swap;
    if (swapVote != 0) {
        swap = swapVote > 0;
    } else {
        swap = (s32)valueA > (s32)valueB;
    }

    OrderedPair result;
    if (swap) {
        result.first = valueB;
        result.second = valueA;
    } else {
        result.first = valueA;
        result.second = valueB;
    }
    return result;
}

/* battle_orderPairByAllianceFlip(r0 = a, r1 = b, r5 = object) -> r0, r1 */
Next battle_orderPairByAllianceFlip(void) {
    OrderedPair pair = order_pair_by_alliance_flip(R0, R1, G(BattleObject, R5));
    R0 = pair.first;
    R1 = pair.second;
    RETURN_TO_CALLER();
}

/* ── t4_0x41_80E5244 ── */
/* t4_0x41_80E5244: dispatch a battle object's current-state handler.
 * r5 points to the battle object; its CurState byte selects an entry from
 * a jump table at off_80E5258 (the original indexes with the raw byte).
 * The handler is invoked with
 *   r0  = CurState
 *   r1  = handler address (the original's bx r1 leaves the table entry in r1)
 *   r2  = argument passed through from this function's caller
 *   r10 = argument passed through from this function's caller
 * The call is linked (mov lr, pc), so the handler returns into this
 * function, which then returns to its own caller. The handler's register
 * results (r5, r8-r12) are this function's outputs and are simply left
 * in the guest register file by the call. */

/* register form: the handler is chosen at runtime through a jump table, so
 * no typed wrapper exists for it. The guest call must run with the handler's
 * arguments (including r5 and r10) live in the guest registers, and the
 * handler's own register results (r5, r8-r12) must pass through untouched
 * to this function's caller. */
static void run_state_handler_t4_0x41_80E5244(u32 obj, u32 arg2, u32 arg10) {
    u32 state   = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E5258 + state);

    R0 = state;     /* handler's first argument: the current state */
    R1 = handler;   /* r1 still holds the table entry at the bx */
    R2 = arg2;
    R5 = obj;
    R10 = arg10;
    GUEST_CALL_ADDR(handler);
}

Next t4_0x41_80E5244(void) {
    run_state_handler_t4_0x41_80E5244(R5, R2, R10);
    RETURN_TO_CALLER();
}

/* ── battle_finishActionToStateUpdate_80E5264 ── */
#define oBattleObject_CurStateActionPhaseAndPhaseInitialized_sub_80E5264 0x8u
#define CUR_STATE_UPDATE_sub_80E5264 0x4u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_80E527A_result;
/* register form: generated wrapper: battle_condDispatchRelatedPhase_80E527A has no typed C interface yet */
static inline call_sub_80E527A_result call_sub_80E527A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_condDispatchRelatedPhase_80E527A);
    return (call_sub_80E527A_result){ R5, R8, R9, R10, R11, R12 };
}

/* Shared tail of the state handler: the object has finished its current action, so
 * store the extra var (3), play sound 0xAD, switch to the "update" state phase and
 * continue into the state dispatcher, whose results are this function's outputs.
 *
 * inputs: r2 (passed through to PlaySoundEffect), r5 (battle object pointer), r10
 * outputs: r5 r8 r9 r10 r11 r12 (all from battle_condDispatchRelatedPhase_80E527A)
 */
static call_sub_80E527A_result finish_state_phase(u32 obj_addr, u32 arg2)
{
    BattleObject *obj = G(BattleObject, obj_addr);
    ST32(obj_addr + oBattleObject_ExtraVars + 0xC, BATTLE_OBJ_EXTRA_TIMER_WAIT);
    call_PlaySoundEffect(0xAD, arg2);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE_sub_80E5264;
    return call_sub_80E527A(obj_addr);
}

Next battle_finishActionToStateUpdate_80E5264(void) {
    call_sub_80E527A_result res = finish_state_phase(R5, R2);
    R5 = res.r5;
    R8 = res.r8;
    R9 = res.r9;
    R10 = res.r10;
    R11 = res.r11;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── battle_condDispatchRelatedPhase_80E527A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_object_dispatchPhaseHandler_result;
/* register form: generated wrapper: object_dispatchPhaseHandler has no typed C interface yet */
static inline call_object_dispatchPhaseHandler_result call_object_dispatchPhaseHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_dispatchPhaseHandler);
    return (call_object_dispatchPhaseHandler_result){ R5, R8, R9, R10, R11, R12 };
}

/* Result registers of object_dispatchPhaseHandler (r5 r8 r9 r10 r11 r12), which
 * this thunk passes through to its own callers. */
typedef call_object_dispatchPhaseHandler_result PhaseHandlerRegs;

/* Tail-shared thunk before object_dispatchPhaseHandler: normally the related
 * object's phase handler is dispatched, but if the related object is currently
 * performing action 4, or its collision flags report the 0x80010000 condition
 * (dword_80E546C), the call is skipped and every output register is left as it
 * came in.
 * Note: the generated wrapper takes r5 as a parameter but passes r10 through
 * from the live register, so the adapter must not have touched R10 yet when
 * this runs — it still holds the r10 the thunk was entered with. */
static PhaseHandlerRegs sub_80E527A_body(u32 object_addr, u32 r8, u32 r9, u32 r10,
                                         u32 r11, u32 r12)
{
    BattleObject *object = G(BattleObject, object_addr);
    PhaseHandlerRegs unchanged;
    unchanged.r5 = object_addr;
    unchanged.r8 = r8;
    unchanged.r9 = r9;
    unchanged.r10 = r10;
    unchanged.r11 = r11;
    unchanged.r12 = r12;

    BattleObject *related = G(BattleObject, object->RelatedObject1Ptr);
    if (related->CurAction == CUR_ACTION_WAIT_ANIM)
        return unchanged;

    CollisionData *collision = G(CollisionData, related->CollisionDataPtr);
    u32 flags1 = collision->ObjectFlags1;
    if (flags1 & 0x80010000)
        return unchanged;

    return call_object_dispatchPhaseHandler(object_addr);
}

/* battle_condDispatchRelatedPhase_80E527A(r5 = object, r10 = handler context) -> r5 r8 r9 r10 r11 r12 */
Next battle_condDispatchRelatedPhase_80E527A(void) {
    PhaseHandlerRegs out = sub_80E527A_body(R5, R8, R9, R10, R11, R12);
    R5 = out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── object_dispatchPhaseHandler ── */
/* object_dispatchPhaseHandler — hand a battle object to the handler for the
 * phase it is currently in.
 *
 * The original reads the object's CurPhase byte, uses it to index the
 * two-entry handler table at off_80E52A8, and calls the handler found there
 * with r0 = phase byte and r1 = handler address (mov lr, pc; bx r1). The
 * handler works on the object pointer in r5 and leaves the dispatcher's
 * results in r5 and r8-r12; the dispatcher itself only tails into it, so
 * those registers pass straight through to the dispatcher's caller.
 */

/* register form: the phase handler has no fixed entry point — its address
 * comes out of the jump table, so no generated wrapper covers it. The
 * original enters it with r0 = phase byte and r1 = handler address; the
 * remaining registers (r5 object, r10 context, and the scratch registers the
 * dispatcher is allowed to clobber) must reach it exactly as the caller of
 * the dispatcher left them, so they are not touched here. */
static void call_phase_handler(u32 phase, u32 handler) {
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Read the object's current phase, look up its handler in the jump table and
 * run it. Everything the handler leaves in r5/r8-r12 stays in place for the
 * dispatcher's caller. */
static void dispatch_phase_handler(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 phase = object->CurPhase;
    u32 handler = LD32(A_off_80E52A8 + phase);
    call_phase_handler(phase, handler);
}

/* object_dispatchPhaseHandler(r5 = battle object, r10 = context)
 * -> r5 r8 r9 r10 r11 r12 as left by the phase handler (results the handler
 * leaves behind, not values this code computes). */
Next object_dispatchPhaseHandler(void) {
    dispatch_phase_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battle_scanPanelRunEnd ── */
#define oBattleObject_Param1_battle_scanPanelRunEnd 0x4u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r5, r7; } call_object_findMatchingPanelRunEnd_result;
/* register form: generated wrapper: object_findMatchingPanelRunEnd has no typed C interface yet */
static inline call_object_findMatchingPanelRunEnd_result call_object_findMatchingPanelRunEnd(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_findMatchingPanelRunEnd);
    return (call_object_findMatchingPanelRunEnd_result){ R0, R1, R3, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_battle_spawnObject49_result;
/* register form: generated wrapper: battle_spawnObject49 has no typed C interface yet */
static inline call_battle_spawnObject49_result call_battle_spawnObject49(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnObject49);
    return (call_battle_spawnObject49_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_scanPanelRunEnd (0x080E52B0): periodic check, run from the scan
 * phase driver, for whether this battle object's panel run has reached its
 * end tile.
 *
 * Gates (any of these ends the scan with no side effects):
 *   - Param3 set and the alliance's battle-state slot already occupied;
 *   - both scratch bytes at obj+0x60/0x61 non-zero (run already marked).
 *
 * Otherwise the run counter at ExtraVars+0xC steps (0 wraps back to 3),
 * object_findMatchingPanelRunEnd looks for the run's end tile, and if it is
 * found object 49 is spawned and the object moves to phase 4 with a
 * 12-frame timer.
 *
 * The original pushes {r4,r6,r7} around the two calls and pops them on the
 * way out, so those registers are preserved even though both callees
 * clobber them; the saved entry values are threaded through and written
 * back by the adapter. r5 is likewise left exactly as the original leaves
 * it: untouched on early paths, and whatever battle_spawnObject49 left on
 * the success path, so the adapter does not write it.
 */
typedef struct {
    u32 r4;
    u32 r6;
    u32 r7;
} scan_panel_run_end_saved;

static scan_panel_run_end_saved scan_panel_run_end_body(u32 obj, u32 toolkit,
                                                        u32 r4_in, u32 r6_in,
                                                        u32 r7_in) {
    scan_panel_run_end_saved saved = { r4_in, r6_in, r7_in };

    /* Gate 1: with Param3 set, the alliance's battle-state slot must be free. */
    if (LD8(obj + oBattleObject_Param3) != 0) {
        u32 battleState = LD32(toolkit + oToolkit_BattleStatePtr);
        u32 slotOffset = (LD8(obj + oBattleObject_Alliance) << 2) + 0xC0;
        if (LD32(battleState + slotOffset) != 0)
            return saved;
    }

    /* Gate 2: the scratch byte pair at obj+0x60 must not both be non-zero.
     * r7 ends up pointing at the second of the two bytes either way. */
    u32 scratch = obj + 0x60;
    if (LD8(scratch) != 0) {
        scratch++;
        if (LD8(scratch) != 0)
            return saved;
    }

    /* Step the run counter, wrapping 0 back to 3. */
    u32 counterAddr = obj + oBattleObject_ExtraVars + 0xC;
    u32 count = LD32(counterAddr) - 1;
    ST32(counterAddr, count);
    if (count == 0) {
        count = 3;
        ST32(counterAddr, count);
    }

    /* register form: the original enters object_findMatchingPanelRunEnd with
     * r7 = scratch (the pointer the search works from); the wrapper's
     * parameters (r1, r5) cannot carry it. */
    R7 = scratch;

    call_object_findMatchingPanelRunEnd_result find =
        call_object_findMatchingPanelRunEnd(count, obj);
    if (find.r0 == 0)
        return saved;

    /* Run end found: spawn the follow-up object from the found tile data and
     * this object's alliance/Param1, then advance the state machine. */
    call_battle_spawnObject49(find.r0, find.r1,
                              LD16(obj + oBattleObject_AllianceAndDirectionFlip),
                              find.r3, LD8(obj + oBattleObject_Param1_battle_scanPanelRunEnd),
                              0, find.r7);

    ST16(obj + oBattleObject_Timer2, 0xC);
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, 4);
    return saved;
}

Next battle_scanPanelRunEnd(void) {
    scan_panel_run_end_saved saved =
        scan_panel_run_end_body(R5, R10, R4, R6, R7);
    R4 = saved.r4;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── battle_phaseWaitTimer2 ── */
/* Tick down a battle object's phase-wait timer; when it reaches zero, reset the
 * object's current phase (clearing the "phase initialized" bit with it). */
static void battle_phaseWaitTimer2_impl(BattleObject *obj)
{
    if (--obj->Timer2 != 0)
        return;

    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_phaseWaitTimer2(r5 = battle object) -> nothing */
Next battle_phaseWaitTimer2(void) {
    battle_phaseWaitTimer2_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_destroyObject_80E5314 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_drop_entry_by_id(u32 dropId);
/* generated wrapper: battle_clearDropEntryById calls its typed function clear_drop_entry_by_id directly (C values, no guest registers) */
static inline void call_battle_clearDropEntryById(u32 dropId) {
    clear_drop_entry_by_id(dropId);
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result call_object_freeMemory(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tear down a battle object: optionally clear its drop entry, zero its
 * extra-variable block, then return its memory to the object pool.
 * r5 = object; r5 ends unchanged (object_freeMemory preserves it). */
static void destroy_battle_object_sub_80E5314(u32 object) {
    /* Objects whose Param3 is still zero were never assigned a drop,
     * so their drop entry (if any) must be released first. */
    if (LD8(object + oBattleObject_Param3) == 0)
        call_battle_clearDropEntryById(object);

    ST32(object + oBattleObject_ExtraVars, 0);
    call_object_freeMemory(object);
}

/* battle_destroyObject_80E5314(r5 = object, r10 = context) -> r5 preserved */
Next battle_destroyObject_80E5314(void) {
    destroy_battle_object_sub_80E5314(R5);
    RETURN_TO_CALLER();
}

/* ── object_spawnLinkedType41Helper ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_getBattleDropEntry_result;
/* register form: generated wrapper: getBattleDropEntry has no typed C interface yet */
static inline call_getBattleDropEntry_result call_getBattleDropEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(getBattleDropEntry);
    return (call_getBattleDropEntry_result){ R0, R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType4_result_object_spawnLinkedType41Helper;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_object_spawnLinkedType41Helper call_object_spawnType4_object_spawnLinkedType41Helper(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_object_spawnLinkedType41Helper){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; bool c, v; } call_battle_setDropEntry_result;
/* register form: generated wrapper: battle_setDropEntry has no typed C interface yet */
static inline call_battle_setDropEntry_result call_battle_setDropEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_setDropEntry);
    return (call_battle_setDropEntry_result){ R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of spawn_linked_type41_helper: r0 = spawned child (or 0), r5 = owner, unchanged. */
typedef struct {
    u32 r0;
    u32 r5;
} LinkedSpawnResult;

/* Spawns a type-41 child linked to `owner` when the battle drop table allows it.
 * Returns the child in r0, or 0 when nothing was spawned. r5 always comes back as the owner. */
static LinkedSpawnResult spawn_linked_type41_helper(u32 r3, u32 r4, u32 owner_addr) {
    BattleObject *owner = G(BattleObject, owner_addr);
    LinkedSpawnResult result;
    result.r5 = owner_addr;

    call_getBattleDropEntry_result drop =
        call_getBattleDropEntry(owner->Alliance);

    /* A present drop entry with level below 1 means there is nothing to spawn. */
    if (drop.r0 != 0 && (s32)drop.r1 < 1) {
        result.r0 = 0;
        return result;
    }

    call_object_spawnType4_result_object_spawnLinkedType41Helper spawn =
        call_object_spawnType4_object_spawnLinkedType41Helper(0x41, drop.r1, drop.r2, r3, r4);
    u32 child = spawn.r5;
    result.r0 = child;
    if (child == 0)
        return result;

    /* Link the child to the owner: same alliance, back-pointer, clear flag 0x10. */
    u8 alliance = owner->Alliance;
    G(BattleObject, child)->Alliance = alliance;
    G(BattleObject, child)->RelatedObject1Ptr = owner_addr;
    u8 flags = G(ObjectHeader, child)->Flags;
    G(ObjectHeader, child)->Flags = flags & ~0x10u;

    call_battle_setDropEntry(child, alliance, 1);
    return result;
}

Next object_spawnLinkedType41Helper(void) {
    LinkedSpawnResult result = spawn_linked_type41_helper(R3, R4, R5);
    R0 = result.r0;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── object_findMatchingPanelRunEnd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4, r5; } call_object_getClosestPanelMatchingRowFiltered_result;
/* register form: generated wrapper: object_getClosestPanelMatchingRowFiltered has no typed C interface yet */
static inline call_object_getClosestPanelMatchingRowFiltered_result call_object_getClosestPanelMatchingRowFiltered(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_getClosestPanelMatchingRowFiltered);
    return (call_object_getClosestPanelMatchingRowFiltered_result){ R0, R1, R4, R5 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_object_getPanelParameters_result_object_findMatchingPanelRunEnd;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_object_findMatchingPanelRunEnd call_object_getPanelParameters_object_findMatchingPanelRunEnd(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_object_findMatchingPanelRunEnd){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlipDirection_result;
/* register form: generated wrapper: object_getFlipDirection has no typed C interface yet */
static inline call_object_getFlipDirection_result call_object_getFlipDirection(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getFlipDirection);
    return (call_object_getFlipDirection_result){ R0 };
}

/* object_findMatchingPanelRunEnd: 080E5386-080E5410 THUMB
 * Finds the far end of a run of panels, starting from the panel closest to the
 * object that matches its search key. The run keeps the run flag of its first
 * panel and stops at a blocked panel, at the edge of the row, or where the run
 * flag changes. Returns 0 if the first panel is blocked. */

#define PANEL_BLOCKED_BIT 0x800000u  /* panel parameter bit that blocks a run */
#define PANEL_RUN_FLAG    0x20u      /* panel parameter bit a run must keep constant */
#define PANEL_ROW_LENGTH  6          /* panels per row */

typedef struct {
    u32 r0;  /* run end position, or 0 if the first panel is blocked */
    u32 r1;  /* r1 as the original leaves it: the closest-panel search's r1 */
    u32 r3;  /* r3 as the original leaves it: last panel lookup's r3, or the run flag
              * when the walk stopped on a flag change */
    u32 r5;  /* r5 as the closest-panel search leaves it; the rest of the walk reads
              * the object through it */
} RunEndResult;

static RunEndResult find_matching_panel_run_end(u32 battle_object_addr, u32 search_arg) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    /* Two 8-byte rows of search keys, one per alliance. */
    u32 alliance = battle_object->Alliance;
    u32 dir_flip = battle_object->DirectionFlip;
    u32 table_row = A_byte_80E5400 + (alliance << 3);

    /* Find the closest panel in this row that matches the search key. */
    call_object_getClosestPanelMatchingRowFiltered_result closest =
        call_object_getClosestPanelMatchingRowFiltered(alliance ^ dir_flip ^ 1, search_arg,
                                                       LD32(table_row), LD32(table_row + 4));
    u32 pos = closest.r0;
    u32 search_r1 = closest.r1;
    u32 obj = closest.r5;

    /* A blocked first panel means there is no run. */
    call_object_getPanelParameters_result_object_findMatchingPanelRunEnd first = call_object_getPanelParameters_object_findMatchingPanelRunEnd(pos, search_r1);
    if (first.r0 & PANEL_BLOCKED_BIT)
        return (RunEndResult){0, search_r1, first.r3, obj};

    /* Objects with no run length stop at the closest panel. */
    if (G(BattleObject, obj)->Param1 == 0)
        return (RunEndResult){pos, search_r1, first.r3, obj};

    /* Walk direction depends on the object's alliance and facing. */
    u32 step = call_object_getFlipDirection(
        G(BattleObject, obj)->Alliance ^ G(BattleObject, obj)->DirectionFlip,
        G(BattleObject, obj)->DirectionFlip).r0;

    /* The run flag of the starting panel must stay the same along the run. */
    call_object_getPanelParameters_result_object_findMatchingPanelRunEnd start = call_object_getPanelParameters_object_findMatchingPanelRunEnd(pos, search_r1);
    u32 run_flag = start.r0 & PANEL_RUN_FLAG;
    u32 last_r3 = start.r3;

    /* Walk along the row while the panels keep matching. */
    for (;;) {
        pos += step;
        if (pos - 1 >= PANEL_ROW_LENGTH)  /* unsigned: walked off the edge of the row */
            break;

        call_object_getPanelParameters_result_object_findMatchingPanelRunEnd cell = call_object_getPanelParameters_object_findMatchingPanelRunEnd(pos, search_r1);
        last_r3 = cell.r3;
        if (cell.r0 & PANEL_BLOCKED_BIT)
            break;

        u32 cell_flag = cell.r0 & PANEL_RUN_FLAG;
        last_r3 = cell_flag;  /* the original keeps the masked flag in r3 */
        if (cell_flag != run_flag)
            break;
    }

    /* The walk overshot by one step; the run ends on the previous panel. */
    return (RunEndResult){pos - step, search_r1, last_r3, obj};
}

/* Thin adapter. r4 is restored to its entry value, as the original's pop does. */
Next object_findMatchingPanelRunEnd(void) {
    u32 saved_r4 = R4;
    RunEndResult res = find_matching_panel_run_end(R5, R1);
    R0 = res.r0;
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── entity_resetTimerAndCounter_80E5410 ── */
/* Initialize an entity's timer/state fields: set the 8-unit field at +8
 * and clear the counter at +0x60. Returns 0 in r1 (the last value written). */
static u32 reset_entity_fields(u32 entity) {
    ST32(entity + 8, 8);
    ST32(entity + 0x60, 0);
    return 0;
}

/* entity_resetTimerAndCounter_80E5410(r0 = entity) -> r1 */
Next entity_resetTimerAndCounter_80E5410(void) {
    R1 = reset_entity_fields(R0);
    RETURN_TO_CALLER();
}

/* ── battle_setDropEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_entity_resetTimerAndCounter_80E5410_result;
/* register form: generated wrapper: entity_resetTimerAndCounter_80E5410 has no typed C interface yet */
static inline call_entity_resetTimerAndCounter_80E5410_result call_entity_resetTimerAndCounter_80E5410(u32 r0) {
    R0 = r0;
    GUEST_CALL(entity_resetTimerAndCounter_80E5410);
    return (call_entity_resetTimerAndCounter_80E5410_result){ R1 };
}

/* battle_setDropEntry: 080E541A-080E543C THUMB, bn6f asm31.s:102863
 *
 * Stores value0 and value2 into the drop slot for index r1 in the battle state.
 * If the slot already holds an entry, that entry is first cleared through
 * entity_resetTimerAndCounter.
 */

typedef struct {
    u32 resultR1;   /* r1 after the call: the callee's r1, or the slot offset if the slot was empty */
    u32 resultR3;   /* old slot entry, left in r3 on both paths */
    u32 slot;       /* address of the drop slot, left in r4 */
    u32 flagLhs;    /* operands of the final ADDS (battleState + slotOffset) */
    u32 flagRhs;
} DropSetResult;

static DropSetResult battle_set_drop_entry(u32 value0, u32 index, u32 value2, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    DropSetResult out;

    /* Locate the drop slot: toolkit->BattleStatePtr + Drop[index] */
    BattleState *battleState = G(BattleState, toolkit->BattleStatePtr);
    u32 slotOffset = (index << 2) + oBattleState_Drop;
    u32 slot = (uintptr_t)battleState + slotOffset;
    u32 oldEntry = LD32(slot);

    /* Clear the previous entry if one is present */
    out.resultR1 = slotOffset;
    if (oldEntry != 0)
        out.resultR1 = call_entity_resetTimerAndCounter_80E5410(oldEntry).r1;
    out.resultR3 = oldEntry;

    /* Write the new entry: value0 at slot+0, value2 at slot+8 */
    ST32(slot, value0);
    ST32(slot + 8, value2);

    out.slot = slot;
    out.flagLhs = (uintptr_t)battleState;
    out.flagRhs = slotOffset;
    return out;
}

/* battle_setDropEntry(r0 = value0, r1 = index, r2 = value2, r10 = toolkit) */
Next battle_setDropEntry(void) {
    u32 value0 = R0, value2 = R2;
    DropSetResult res = battle_set_drop_entry(value0, R1, value2, R10);
    /* The callee may clobber r0 and r2; the original pops them back, so restore them. */
    R0 = value0, R2 = value2;
    R1 = res.resultR1, R3 = res.resultR3, R4 = res.slot;
    /* C and V follow the final ADDS. On the entry-present path the original keeps the
     * callee's flags, which this adapter cannot reproduce (the wrapper returns only r1). */
    SET_FLAGS_ADD(res.flagLhs, res.flagRhs);
    RETURN_TO_CALLER();
}

/* ── getBattleDropEntry ── */
/* Drop-table entry as read by getBattleDropEntry: the two words of the entry
 * and the guest address of the entry itself (returned in r2). */
typedef struct {
    u32 word0;
    u32 word8;
    u32 entry_addr;
} DropEntry;

/* Looks up drop entry `index` in the battle state that the toolkit points to.
 * Each entry is 4 bytes in the Drop array, and the word at +8 is read too. */
static DropEntry get_battle_drop_entry(u32 toolkit_addr, u32 index) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    DropEntry entry;
    BattleState *battle_state = G(BattleState, toolkit->BattleStatePtr);

    entry.entry_addr = (uintptr_t)battle_state + oBattleState_Drop + (index << 2);
    entry.word0 = LD32(entry.entry_addr);
    entry.word8 = LD32(entry.entry_addr + 8);
    return entry;
}

/* r0 = drop index, r10 = toolkit pointer -> r0, r1 = drop words, r2 = entry address */
Next getBattleDropEntry(void) {
    DropEntry entry = get_battle_drop_entry(R10, R0);

    R0 = entry.word0;
    R1 = entry.word8;
    R2 = entry.entry_addr;
    RETURN_TO_CALLER();
}

/* ── battle_clearDropEntryById ── */
/* Clear the drop entry whose id matches, in the battle state's drop table.
 *
 * The drop table hangs off the battle state, reached through the toolkit. It is
 * four words: the id words of the first and second slot, then the paired word of
 * each slot. Matching entries get both their id word and paired word zeroed.
 *
 * Returns the id word last read from the second slot (0 if the second slot
 * matched and was cleared). */
u32 clear_drop_entry_by_id(u32 dropId) {
    u32 dropTable = eToolkit.BattleStatePtr + oBattleState_Drop;
    u32 lastId = 0;

    for (u32 slot = 0; slot < 2; slot++) {
        u32 idAddr = dropTable + slot * 4;          /* id word of this slot */
        u32 pairAddr = dropTable + (slot + 2) * 4;  /* paired word of this slot */
        u32 entryId = LD32(idAddr);
        if (entryId == dropId) {
            ST32(idAddr, 0);
            ST32(pairAddr, 0);
            entryId = 0;
        }
        lastId = entryId;
    }

    return lastId;
}

/* battle_clearDropEntryById(r0 = drop id) -> r3 */
Next battle_clearDropEntryById(void) {
    R3 = clear_drop_entry_by_id(R0);
    RETURN_TO_CALLER();
}

/* ── t4_0x42_80E5470 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSprite_result_t4_0x42_80E5470;
/* register form: generated wrapper: object_updateSprite has no typed C interface yet */
static inline call_object_updateSprite_result_t4_0x42_80E5470 call_object_updateSprite_t4_0x42_80E5470(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSprite);
    return (call_object_updateSprite_result_t4_0x42_80E5470){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* t4_0x42_80E5470 -- per-tick update for a type-0x42 battle object.
 *
 * The object (r5) carries a state byte; a small table maps it to a state
 * handler that runs first (the state-specific behaviour), and afterwards the
 * shared object_updateSprite runs on the same object. The handlers keep the
 * object pointer in r5, so the pointer is unchanged across the dispatch.
 */

/* Calls the state handler at `handler` (a Thumb code address from the table
 * below) with r0 = cur_state and r5 = object. Only r0 comes back; the
 * handlers use r5 as their object pointer and preserve it. */
static u32 call_state_handler_t4_0x42_80E5470(u32 handler, u32 cur_state, u32 object) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = cur_state;
    R5 = object;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run this object's state handler, then its sprite update. Returns the
 * object pointer as object_updateSprite leaves it (for output r5). */
static u32 t4_0x42_tick(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    /* CurState is used directly as a byte offset into the handler table
     * (the game stores 0/4/8 there), so no shift is applied. */
    u32 cur_state = object->CurState;
    u32 handler   = LD32(A_off_80E5488 + cur_state);

    call_state_handler_t4_0x42_80E5470(handler, cur_state, object_addr);
    return call_object_updateSprite_t4_0x42_80E5470(object_addr).r5;
}

/* r5 = object, r10 = caller's context (passed through untouched).
 * Outputs: r5 from the tick; r8-r12 are whatever the callees left. */
Next t4_0x42_80E5470(void) {
    R5 = t4_0x42_tick(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initPanelMover ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initPanelMover(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initPanelMover;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initPanelMover call_sprite_load_battle_initPanelMover(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initPanelMover){ R4, R5 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_initPanelMover(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initPanelMover;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initPanelMover call_sprite_loadAnimationData_battle_initPanelMover(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initPanelMover){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_battle_initPanelMover;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battle_initPanelMover call_sprite_noShadow_battle_initPanelMover(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battle_initPanelMover){ R1 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result_battle_initPanelMover;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battle_initPanelMover call_sprite_setPalette_battle_initPanelMover(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battle_initPanelMover){ R3 };
}

typedef struct { u32 r0; bool c, v; } call_object_getFrontDirection_result_battle_initPanelMover;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battle_initPanelMover call_object_getFrontDirection_battle_initPanelMover(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battle_initPanelMover){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* BIOS Div (SWI 6): numerator in r0, denominator in r1, quotient returned in r0.
 * The BIOS also clobbers r1 and r3, which the caller does not use afterwards. */
static u32 bios_div_battle_initPanelMover(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Snaps the object onto its panel, loads and starts its sprite, then sets its
 * horizontal speed from the facing direction and a countdown timer.
 * sprite_load and sprite_loadAnimationData return the object pointer in r5,
 * and the original keeps using that returned value, so we do too. */
static u32 init_panel_mover(u32 object) {
    call_object_setCoordinatesFromPanels_battle_initPanelMover(object);

    object = call_sprite_load_battle_initPanelMover(0x80, 4, 2, object).r5;
    G(BattleObject, object)->CurAnim = CUR_ANIM_WINDUP;
    call_sprite_setAnimation_battle_initPanelMover(9, object);
    object = call_sprite_loadAnimationData_battle_initPanelMover(object).r5;
    call_sprite_noShadow_battle_initPanelMover(object);
    call_sprite_setPalette_battle_initPanelMover(0, object);

    /* Speed = facing direction * ExtraVars */
    u32 direction = call_object_getFrontDirection_battle_initPanelMover(object).r0;
    u32 extra_vars = LD32(object + oBattleObject_ExtraVars);
    G(BattleObject, object)->XVelocity = direction * extra_vars;

    /* Timer = 0x280000 / ExtraVars (BIOS Div) */
    u32 timer = bios_div_battle_initPanelMover(0x280000, extra_vars);
    G(BattleObject, object)->Timer2 = timer;

    /* Set the "initialized" bit (0x02) in the object header flags */
    u32 flags = G(ObjectHeader, object)->Flags;
    G(ObjectHeader, object)->Flags = flags | 2;

    /* Store the object pointer into the slot that ExtraVars+0xC points to */
    u32 owner_slot = LD32(object + oBattleObject_ExtraVars + 0xC);
    ST32(owner_slot, object);

    G(BattleObject, object)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return object;
}

/* battle_initPanelMover(r5 = object) -> r5 */
Next battle_initPanelMover(void) {
    R5 = init_panel_mover(R5);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectAction_80E54DC ── */
/* Battle-object action dispatcher (battle_dispatchObjectAction_80E54DC).
 *
 * Reads the battle object's current action (CurAction byte) and calls the
 * matching handler from the jump table at off_80E54F0:
 *   action 0x00 -> object_slideXAndCheckPanel
 *   action 0x04 -> battle_introAnimPhaseHandler
 *   action 0x08 -> object_destroyIfExtraVarTargetNull
 * (the table is indexed with the raw byte, so only those values land on entries).
 *
 * The original invokes the handler through `mov lr, pc; bx r1` with
 *   r0 = action byte, r1 = handler address, r5 = battle object,
 * and its results are the outgoing r5 and r8-r12, which the handler leaves
 * in the guest registers directly; nothing else needs to be written here.
 */

/* register form: dispatches through the game's jump table with the handler
 * address loaded from guest memory, so the call has to go through
 * GUEST_CALL_ADDR; the callee receives r0/r1/r5 exactly as the original
 * leaves them at its `bx r1`. */
static void run_battle_action_handler(u32 object) {
    u32 action  = LD8(object + oBattleObject_CurAction);
    u32 handler = LD32(A_off_80E54F0 + action);

    R0 = action;   /* handler argument: the raw action byte               */
    R1 = handler;  /* the original leaves the handler address here too    */
    R5 = object;   /* handler argument: the battle object being acted on  */

    GUEST_CALL_ADDR(handler);
}

Next battle_dispatchObjectAction_80E54DC(void) {
    run_battle_action_handler(R5);
    RETURN_TO_CALLER();
}

/* ── object_slideXAndCheckPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5, r6; } call_object_setPanelsFromCoordinates_result_object_slideXAndCheckPanel;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_object_slideXAndCheckPanel call_object_setPanelsFromCoordinates_object_slideXAndCheckPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_object_slideXAndCheckPanel){ R2, R3, R5, R6 };
}

typedef struct { u32 r0; } call_object_isCurrentPanelValid_result_object_slideXAndCheckPanel;
/* register form: generated wrapper: object_isCurrentPanelValid has no typed C interface yet */
static inline call_object_isCurrentPanelValid_result_object_slideXAndCheckPanel call_object_isCurrentPanelValid_object_slideXAndCheckPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_isCurrentPanelValid);
    return (call_object_isCurrentPanelValid_result_object_slideXAndCheckPanel){ R0 };
}

typedef struct { u32 r0, r3; } call_object_getPanelParameters_result_object_slideXAndCheckPanel;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_object_slideXAndCheckPanel call_object_getPanelParameters_object_slideXAndCheckPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_object_slideXAndCheckPanel){ R0, R3 };
}

/* Move the object along X by its X velocity and refresh the panel under it.
 * If the object has no valid panel, or its counter (pointed to by ExtraVars+0xC)
 * is already zero, the object is destroyed. Otherwise check the panel's flag for
 * this object's side and, if it is set, switch the object to action 4. */

/* Destroy: zero the counter and set the state to CUR_STATE_DESTROY. */
static void destroy_after_slide(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 counter = LD32(obj_addr + (oBattleObject_ExtraVars + 0xC));
    ST32(counter, 0);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Player objects (alliance 0) react to bit 0x4000000 of the panel parameters,
 * all other objects to bit 0x8000000. A hit switches the object to action 4. */
static void apply_panel_hit(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u8 panel_x = obj->PanelX;
    u8 panel_y = obj->PanelY;
    u32 panel_params = call_object_getPanelParameters_object_slideXAndCheckPanel(panel_x, panel_y).r0;

    u32 side_mask = 0x4000000;
    if (obj->Alliance != 0)
        side_mask = 0x8000000;
    if ((panel_params & side_mask) == 0)
        return;

    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
}

static void slide_x_and_check_panel(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* X += XVelocity, then update the panel the object is standing on. */
    u32 new_x = LD32(obj_addr + oBattleObject_X) + obj->XVelocity;
    ST32(obj_addr + oBattleObject_X, new_x);
    call_object_setPanelsFromCoordinates_object_slideXAndCheckPanel(obj_addr);

    /* Destroy if there is no valid panel or the counter is already zero.
     * The counter is read only when the panel is valid, as the original does. */
    bool panel_valid = call_object_isCurrentPanelValid_object_slideXAndCheckPanel(obj_addr).r0 != 0;
    if (!panel_valid || LD32(LD32(obj_addr + (oBattleObject_ExtraVars + 0xC))) == 0) {
        destroy_after_slide(obj_addr);
        return;
    }

    apply_panel_hit(obj_addr);
}

/* r5 = object; r5 is unchanged, so the adapter does not write it back. */
Next object_slideXAndCheckPanel(void) {
    slide_x_and_check_panel(R5);
    RETURN_TO_CALLER();
}

/* ── battle_introAnimPhaseHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool c, v; } call_object_setCoordinatesFromPanels_result_battle_introAnimPhaseHandler;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battle_introAnimPhaseHandler call_object_setCoordinatesFromPanels_battle_introAnimPhaseHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battle_introAnimPhaseHandler){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result call_sprite_getFrameParameters(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_introAnimPhaseHandler: runs each frame during the intro animation.
 * Phase 0: snap the object to its panel and start animation 0xA.
 * Later phases: once the frame parameters have bit 7 set, switch to animation 8,
 * flag the related object, and reset the phase. */
static void intro_anim_phase_handler(u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    if (battleObject->CurPhase == 0) {
        battleObject->CurPhase = 1;
        call_object_setCoordinatesFromPanels_battle_introAnimPhaseHandler(battleObject_addr);
        battleObject->CurAnim = CUR_ANIM_DELAY;
        return;
    }

    u32 frameParams = call_sprite_getFrameParameters(battleObject_addr).r0;
    if ((frameParams & 0x80) == 0)
        return;

    battleObject->CurAnim = CUR_ANIM_READY;
    BattleObject *relatedObject = G(BattleObject, battleObject->RelatedObject1Ptr);
    ST32((uintptr_t)relatedObject + oBattleObject_ExtraVars + 8, 1);
    battleObject->CurAction = CUR_ACTION_DELAY_WAIT;
    battleObject->CurPhaseAndPhaseInitialized = 0;
}

/* battle_introAnimPhaseHandler(r5 = battle object) -> no results */
Next battle_introAnimPhaseHandler(void) {
    intro_anim_phase_handler(R5);
    RETURN_TO_CALLER();
}

/* ── object_destroyIfExtraVarTargetNull ── */
/* Destroy a battle object whose ExtraVars target pointer is null.
 * The target pointer is read from the ExtraVars+0xC slot, then the value it points to is checked.
 * If that value is 0, the object's state is set to CUR_STATE_DESTROY. */
static void object_destroy_if_extra_var_target_null(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    /* Offset of the target pointer inside the ExtraVars block (no named field exists for it) */
    const u32 target_ptr_offset = 0xC;
    u32 target_ptr = LD32(battle_object_addr + oBattleObject_ExtraVars + target_ptr_offset);
    u32 target_value = LD32(target_ptr);
    if (target_value == 0)
        battle_object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* object_destroyIfExtraVarTargetNull(r5 = battle object) -> nothing; returns via lr */
Next object_destroyIfExtraVarTargetNull(void) {
    object_destroy_if_extra_var_target_null(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject42LinkedToSource ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnObject42LinkedToSource;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnObject42LinkedToSource call_object_spawnType4_battle_spawnObject42LinkedToSource(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnObject42LinkedToSource){ R4, R5, R6, R7 };
}

/* battle_spawnObject42LinkedToSource: spawns an object of type 0x42 and links it to the source
 * object (panel position, alliance/direction flip, extra vars, related-object pointer).
 * If the spawn fails (null object), the outputs are the entry values:
 * r1 = panelX, r2 = panelY, r3 = extraVar, r5 = sourceObj. */

typedef struct {
    u32 r1, r2, r3, r5;
} LinkedSpawnRegs;

static LinkedSpawnRegs spawn_object42_linked(u32 panelX, u32 panelY, u32 extraVar,
                                             u32 r3In, u32 r4In, u32 sourceObj_addr) {
    BattleObject *sourceObj = G(BattleObject, sourceObj_addr);
    call_object_spawnType4_result_battle_spawnObject42LinkedToSource spawned =
        call_object_spawnType4_battle_spawnObject42LinkedToSource(0x42, panelY, extraVar, r3In, r4In);
    u32 obj = spawned.r5;

    LinkedSpawnRegs out;
    if (obj == 0) {
        out.r1 = panelX;
        out.r2 = panelY;
        out.r3 = extraVar;
        out.r5 = sourceObj_addr;
        return out;
    }

    /* Copy position and link the new object to its source */
    G(BattleObject, obj)->PanelX = panelX;
    G(BattleObject, obj)->PanelY = panelY;
    G(BattleObject, obj)->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;
    ST32(obj + oBattleObject_ExtraVars, extraVar);
    G(BattleObject, obj)->RelatedObject1Ptr = sourceObj_addr;
    /* r7 is the value the spawn call left behind */
    ST32(obj + oBattleObject_ExtraVars + 0xC, spawned.r7);

    /* Clear bit 0x10 of the object header flags */
    u32 flags = G(ObjectHeader, obj)->Flags & ~0x10u;
    G(ObjectHeader, obj)->Flags = flags;

    out.r1 = flags;
    out.r2 = 0x10;
    out.r3 = extraVar;
    out.r5 = sourceObj_addr;
    return out;
}

Next battle_spawnObject42LinkedToSource(void) {
    LinkedSpawnRegs out = spawn_object42_linked(R0, R1, R2, R3, R4, R5);
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── t4_0x43_80E55C0 ── */
/* Call a state handler through its code address. */
static void call_state_handler_t4_0x43_80E55C0(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle object's current state:
 *   0: object_timefreezeBegin
 *   4: battle_updateRegionAttackObject
 *   8: battle_holdPanelTarget
 * CurState is already a byte offset into the handler table.
 * The handlers get the object (r5) and the other registers just as this function received them. */
static void run_attack_object_state(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E55D4 + state);

    call_state_handler_t4_0x43_80E55C0(state, handler);
}

/* t4_0x43_80E55C0(r5 = battle object) */
Next t4_0x43_80E55C0(void) {
    run_attack_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── battle_updateRegionAttackObject ── */
/* Run one region attack handler. The handler works on the object still in r5
 * (and takes r2 and r10 as they were on entry); r0/r1 hold the table offset and
 * handler address, as in the original dispatch. */
static void call_region_attack_handler(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of a region attack object: dispatch on its current action.
 * Handlers in table order: wait for the screen fade to end, the delayed region
 * attack update, then sub_80E566C. */
static void update_region_attack_object(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 action = obj->CurAction;   /* byte offset into the table */
    u32 handler = LD32(A_off_80E55F4 + action);

    call_region_attack_handler(action, handler);
}

/* battle_updateRegionAttackObject(r5 = attack object) */
Next battle_updateRegionAttackObject(void) {
    update_region_attack_object(R5);
    RETURN_TO_CALLER();
}

/* ── object_updateRelatedObject2Sprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; bool z, n, c, v; } call_object_updateSpriteTimestop_result_object_updateRelatedObject2Sprite;
/* register form: generated wrapper: object_updateSpriteTimestop has no typed C interface yet */
static inline call_object_updateSpriteTimestop_result_object_updateRelatedObject2Sprite call_object_updateSpriteTimestop_object_updateRelatedObject2Sprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteTimestop);
    return (call_object_updateSpriteTimestop_result_object_updateRelatedObject2Sprite){ R0, R1, R2, R3, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Update the sprite (timestop-aware) of the object linked two steps away:
 * obj -> RelatedObject1 -> RelatedObject2, if that second link is set.
 * Returns obj, which the caller keeps as its current object. */
static u32 update_related_object2_sprite(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    BattleObject *related = G(BattleObject, obj->RelatedObject1Ptr);
    BattleObject *target = G(BattleObject, related->RelatedObject2Ptr);

    if (target != 0)
        call_object_updateSpriteTimestop_object_updateRelatedObject2Sprite((uintptr_t)target);

    return obj_addr;
}

/* object_updateRelatedObject2Sprite(r5 = battle object) -> r5 unchanged */
Next object_updateRelatedObject2Sprite(void) {
    R5 = update_related_object2_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battle_offsetPointByAngle ── */
typedef struct {
    u32 x;
    u32 y;
    u32 yOffset;     /* vertical displacement added to y (needed for the C/V flags) */
    u32 tableOffset; /* byte offset of the angle's entry in the trig tables */
} OffsetPoint;

/* Move the point (x, y) by `distance` along `angle`.
 * The trig table entries are signed halfwords, and the product is shifted up by 8.
 * Only the horizontal part is scaled by xDirection, which mirrors it for the
 * side that is facing the other way. */
static OffsetPoint offset_point_by_angle(u32 distance, u32 angle, u32 x, u32 y, u32 xDirection) {
    OffsetPoint result;
    u32 tableOffset = angle * 2;
    u32 cosine = LDS16(A_math_cosTable + tableOffset);
    u32 xOffset = ((cosine * distance) << 8) * xDirection;
    u32 sine = LDS16(A_math_sinTable + tableOffset);
    u32 yOffset = (sine * distance) << 8;

    result.x = x + xOffset;
    result.y = y + yOffset;
    result.yOffset = yOffset;
    result.tableOffset = tableOffset;
    return result;
}

/* battle_offsetPointByAngle(r0 = distance, r1 = angle, r2 = x, r3 = y, r4 = x direction)
 * -> r0 = new x, r1 = new y; r2 and r3 are left holding the sine table address
 * and the table offset. Flags come from the final y addition. */
Next battle_offsetPointByAngle(void) {
    OffsetPoint point = offset_point_by_angle(R0, R1, R2, R3, R4);
    R0 = point.x;
    R1 = point.y;
    R2 = A_math_sinTable;
    R3 = point.tableOffset;
    SET_FLAGS_ADD(point.y - point.yOffset, point.yOffset);
    RETURN_TO_CALLER();
}

/* ── t4_0x45_80E5944 ── */
/* Call a battle object state handler through its code address.
 * register form: the handler is reached by address, with the state offset in r0
 * and its own address in r1, as the jump-table dispatch leaves them. */
static void call_state_handler_t4_0x45_80E5944(u32 state, u32 handler) {
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of this time-freeze object: begin, execute its action,
 * or end the time freeze. CurState is a byte offset into the handler table. */
static void run_timefreeze_state_t4_0x45_80E5944(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E5958 + state);

    call_state_handler_t4_0x45_80E5944(state, handler);
}

/* t4_0x45_80E5944(r5 = battle object); results are whatever the state handler leaves */
Next t4_0x45_80E5944(void) {
    run_timefreeze_state_t4_0x45_80E5944(R5);
    RETURN_TO_CALLER();
}

/* ── object_execCurActionHandler ── */
/* Call one action handler; it sees its table offset in r0 and its own address in r1. */
static void run_action_handler(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the step of the object's current action: dim the screen, draw the chip name,
 * sub_80E5988, then undim the screen. CurAction is a byte offset into the handler table. */
static void exec_cur_action_handler(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E5978 + action);

    run_action_handler(action, handler);
}

/* object_execCurActionHandler(r5 = battle object); results are whatever the handler leaves */
Next object_execCurActionHandler(void) {
    exec_cur_action_handler(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E59C6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E59C6;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E59C6 call_object_spawnType4_sub_80E59C6(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E59C6){ R4, R5, R6, R7 };
}

/* Index of the object spawned here, in the type-4 object table. */
enum { SPAWNED_TYPE4_INDEX = 0x45 };

typedef struct {
    u32 object;   /* the new object, or 0 if none could be spawned */
    u32 r1;       /* panel X if the spawn failed, else the parent's alliance and flip halfword */
    u32 panelY;
    u32 element;
    u32 parent;
} SpawnedChild_sub_80E59C6;

/* Spawn type-4 object 0x45 at (panelX, panelY) as a child of `parent`, on the parent's side.
 * The damage word (r6) and chip ID (r7) are copied into the new object. */
static SpawnedChild_sub_80E59C6 spawn_child_object_sub_80E59C6(u32 panelX, u32 panelY, u32 element, u32 arg3,
                                       u32 arg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E59C6 spawn =
        call_object_spawnType4_sub_80E59C6(SPAWNED_TYPE4_INDEX, panelY, element, arg3, arg4);
    u32 object = spawn.r5;
    SpawnedChild_sub_80E59C6 result = { object, panelX, panelY, element, parent_addr };

    if (object != 0) {
        u16 allianceAndFlip;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        allianceAndFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = allianceAndFlip;
        result.r1 = allianceAndFlip;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawn.r6;
        ST32(object + oBattleObject_ChipID, spawn.r7);
    }
    return result;
}

/* sub_80E59C6(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent, r6 = damage, r7 = chip ID)
 * -> r0 = new object or 0 (flags set from it) */
Next sub_80E59C6(void) {
    SpawnedChild_sub_80E59C6 child = spawn_child_object_sub_80E59C6(R0, R1, R2, R3, R4, R5);
    R0 = child.object;
    R1 = child.r1;
    R2 = child.panelY;
    R3 = child.element;
    R5 = child.parent;
    SET_FLAGS_ADD(child.object, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj71 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out1, out2, out3, out4, spawned_object, out6, out7; } call_object_spawnType4_result_battle_spawnType4Obj71;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnType4Obj71 call_object_spawnType4_battle_spawnType4Obj71(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnType4Obj71){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Spawn the type-4 object with kind 0x47, passing through the caller's arguments.
 * The caller's value is handed back unchanged, and whatever the callee leaves
 * in its fifth output is discarded except for the spawned object itself. */
#define OBJ_KIND_TYPE4_OBJ71 0x47

typedef struct {
    u32 spawned_object;   /* the object the spawn produced, returned to the caller */
    u32 caller_value;     /* the caller's value, handed back unchanged */
} spawn_type4_result;

static spawn_type4_result spawn_type4_obj71(u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 caller_value) {
    call_object_spawnType4_result_battle_spawnType4Obj71 spawned =
        call_object_spawnType4_battle_spawnType4Obj71(OBJ_KIND_TYPE4_OBJ71, arg1, arg2, arg3, arg4);
    spawn_type4_result result;
    result.spawned_object = spawned.spawned_object;
    result.caller_value = caller_value;
    return result;
}

/* Adapter: four arguments in, the spawned object back in the first result register,
 * and the caller's value restored in the fifth. */
Next battle_spawnType4Obj71(void) {
    spawn_type4_result result = spawn_type4_obj71(R1, R2, R3, R4, R5);
    R0 = result.spawned_object;
    R5 = result.caller_value;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getParam2RecordPtr ── */
/* Param2 record pointer for a battle object.
 * Each Param2 index selects a 12-byte record, starting at object offset 0x40.
 * The result is the record address; the input value is passed through unchanged. */
enum {
    PARAM2_RECORD_BASE = 0x40, /* offset of the record table inside the battle object */
    PARAM2_RECORD_SIZE = 12,   /* bytes per Param2 record */
};

typedef struct {
    u32 entry;   /* the input value, unchanged */
    u32 record;  /* record address = entry + PARAM2_RECORD_BASE + Param2 * PARAM2_RECORD_SIZE */
} Param2RecordPtrs;

static Param2RecordPtrs get_param2_record_ptr(u32 entry, BattleObject *object) {
    u32 param2 = object->Param2;
    Param2RecordPtrs out;

    out.entry = entry;
    out.record = entry + PARAM2_RECORD_BASE + param2 * PARAM2_RECORD_SIZE;
    return out;
}

/* battle_getParam2RecordPtr: entry value and battle object in, entry value and record pointer out */
Next battle_getParam2RecordPtr(void) {
    Param2RecordPtrs p = get_param2_record_ptr(R0, G(BattleObject, R5));

    R4 = p.entry;
    R6 = p.record;
    RETURN_TO_CALLER();
}

/* ── storeFirstFreeSlotOf3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6; } call_battle_getParam2RecordPtr_result;
/* register form: generated wrapper: battle_getParam2RecordPtr has no typed C interface yet */
static inline call_battle_getParam2RecordPtr_result call_battle_getParam2RecordPtr(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_getParam2RecordPtr);
    return (call_battle_getParam2RecordPtr_result){ R6 };
}

/* Number of 32-bit slots in the table that battle_getParam2RecordPtr returns. */
#define PARAM2_RECORD_SLOT_COUNT 3

/* Store value in the first empty slot of the record's 3-slot table.
 * If all three slots are in use, nothing is written. */
static void store_first_free_slot_of_3(u32 record_arg, u32 value) {
    u32 slot = call_battle_getParam2RecordPtr(record_arg, value).r6;

    for (u32 i = 0; i < PARAM2_RECORD_SLOT_COUNT; i++) {
        if (LD32(slot) == 0) {
            ST32(slot, value);
            return;
        }
        slot += 4;
    }
}

/* storeFirstFreeSlotOf3: r0 = record argument, r5 = value to store.
 * No outputs. The original pops r4 and r6 back from its stack frame,
 * so restore them to their entry values after the callee runs. */
Next storeFirstFreeSlotOf3(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;

    store_first_free_slot_of_3(R0, R5);

    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_releaseParam2SlotForObject_80E5BA2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6; } call_battle_getParam2RecordPtr_result_sub_80E5BA2;
/* register form: generated wrapper: battle_getParam2RecordPtr has no typed C interface yet */
static inline call_battle_getParam2RecordPtr_result_sub_80E5BA2 call_battle_getParam2RecordPtr_sub_80E5BA2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_getParam2RecordPtr);
    return (call_battle_getParam2RecordPtr_result_sub_80E5BA2){ R4, R6 };
}

/* Remove `object` from the three-slot list at `list` (slots at +0, +4, +8).
 * Later slots shift down over the gap, the last slot is cleared, and if the
 * list is now empty, the flag byte at `base` + (object's Param2 + 4) is cleared.
 * `arg0` is passed unchanged to battle_getParam2RecordPtr. */
static void release_param2_slot(u32 arg0, u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    call_battle_getParam2RecordPtr_result_sub_80E5BA2 rec =
        call_battle_getParam2RecordPtr_sub_80E5BA2(arg0, object_addr);
    u32 base = rec.r4;
    u32 list = rec.r6;

    /* Find the slot holding `object`. Slots are checked at offsets 0, 4 and 8. */
    u32 slot = 0;
    while (slot <= 8 && LD32(list + slot) != object_addr)
        slot += 4;
    if (slot > 8)
        return;                              /* not in the list: nothing to do */

    /* Shift the later slots down over the removed entry. */
    if (slot == 0)
        ST32(list, LD32(list + 4));
    if (slot != 8)
        ST32(list + 4, LD32(list + 8));
    ST32(list + 8, 0);

    /* If the list is now empty, clear the flag byte for this object. */
    if (LD32(list) != 0)
        return;
    u32 index = (u32)object->Param2 + 4;
    ST8(base + index, 0);
}

/* battle_releaseParam2SlotForObject_80E5BA2(r0 = arg0, r5 = battle object). Outputs: none.
 * The wrapper call overwrites r4 and r6 with the callee's results, but the
 * original restores them from the stack on return, so restore them here. */
Next battle_releaseParam2SlotForObject_80E5BA2(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    release_param2_slot(R0, R5);
    R4 = entry_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── t4_0x48_80E5C2C ── */
/* Call a battle object's state handler through its code address.
 * The handler is entered with r0 = state and r1 = its own address, as in the original;
 * whatever it leaves in the registers and flags is passed straight back to the caller. */
static void call_state_handler_t4_0x48_80E5C2C(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of this battle object type: run the handler for its current state.
 * Table at off_80E5C40:
 *   0: battle_initSpriteFromParams (initialize)
 *   4: sub_80E5CA0                 (update)
 *   8: object_freeMemory           (destroy)
 * CurState is already a byte offset into the table. */
static void update_object_by_state_t4_0x48_80E5C2C(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E5C40 + state);

    call_state_handler_t4_0x48_80E5C2C(state, handler);
}

/* t4_0x48_80E5C2C(r5 = battle object) */
Next t4_0x48_80E5C2C(void) {
    update_object_by_state_t4_0x48_80E5C2C(R5);
    RETURN_TO_CALLER();
}

/* ── object_setState8 ── */
/* State value 8, with action, phase and phase-initialized all cleared. */
#define OBJECT_STATE_8 8

/* Put a battle object into state 8, restarting its action and phase.
 * Returns the stored state word. */
static u32 set_object_state8(BattleObject *object) {
    u32 state_word = OBJECT_STATE_8;

    object->CurStateActionPhaseAndPhaseInitialized = state_word;
    return state_word;
}

/* object_setState8(r0 = battle object) -> r1 */
Next object_setState8(void) {
    R1 = set_object_state8(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── t4_0x4a_80E5E00 ── */
/* Call a state handler through its code address, with r0/r1 as the dispatcher leaves them.
 * Whatever the handler leaves in registers and flags is passed on to our caller. */
static void call_state_handler_t4_0x4a_80E5E00(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of this time-freeze object:
 * object_timefreezeBegin, battleObject_dispatchTimeFreezeAction_80E5E20 or object_timefreezeEnd.
 * CurState is a byte offset into the handler table (0, 4, 8). */
static void update_timefreeze_object_t4_0x4a_80E5E00(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E5E14 + state);

    call_state_handler_t4_0x4a_80E5E00(state, handler);
}

/* t4_0x4a_80E5E00(r5 = battle object) */
Next t4_0x4a_80E5E00(void) {
    update_timefreeze_object_t4_0x4a_80E5E00(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezeAction_80E5E20 ── */
/* Call a step handler through its code address. The handler is entered with
 * r0 = action offset and r1 = its own address, as the original leaves them. */
static void call_dim_step_handler_sub_80E5E20(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of a screen-dimming chip sequence:
 * dim the screen, draw the chip name, wait on the front panel phase, undim.
 * CurAction is a byte offset into the handler table (0, 4, 8, 12). */
static void run_dim_screen_action_sub_80E5E20(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E5E34 + action);

    call_dim_step_handler_sub_80E5E20(action, handler);
}

/* battleObject_dispatchTimeFreezeAction_80E5E20(r5 = battle object); registers and flags are left as the step handler sets them */
Next battleObject_dispatchTimeFreezeAction_80E5E20(void) {
    run_dim_screen_action_sub_80E5E20(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj74InitFromRelated ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnObj74InitFromRelated;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnObj74InitFromRelated call_object_spawnType4_battle_spawnObj74InitFromRelated(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnObj74InitFromRelated){ R4, R5, R6, R7 };
}

/* Type-4 battle object spawned by this function. */
#define OBJ74_TYPE_ID 0x4A

typedef struct {
    u32 object;          /* spawned object, 0 if none was free */
    u32 allianceOrPanelX;/* left in r1: the copied alliance/flip halfword, or panelX */
    u32 panelY;          /* left in r2 */
    u32 element;         /* left in r3 */
    u32 related;         /* left in r5 */
} Obj74Spawn;

/* Spawn type-4 object #0x4A on a panel, linked to the `related` object and
 * facing/allied the same way. spawnArg3 and spawnArg4 are only forwarded to
 * the spawner. */
static Obj74Spawn spawn_obj74_from_related(u32 panelX, u32 panelY, u32 element,
                                           u32 spawnArg3, u32 spawnArg4,
                                           u32 related_addr, u32 damage, u32 chipId) {
    BattleObject *related = G(BattleObject, related_addr);
    Obj74Spawn result;
    u32 object = call_object_spawnType4_battle_spawnObj74InitFromRelated(OBJ74_TYPE_ID, panelY, element,
                                        spawnArg3, spawnArg4).r5;

    result.object = object;
    result.allianceOrPanelX = panelX;
    result.panelY = panelY;
    result.element = element;
    result.related = related_addr;

    if (object != 0) {
        u32 allianceAndFlip;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = related_addr;

        allianceAndFlip = related->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = allianceAndFlip;
        result.allianceOrPanelX = allianceAndFlip;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;
        ST32(object + oBattleObject_ChipID, chipId);
    }
    return result;
}

/* battle_spawnObj74InitFromRelated(r0 = panel X, r1 = panel Y, r2 = element,
 * r5 = related object, r6 = damage, r7 = chip ID) -> r0 = object, Z set if none */
Next battle_spawnObj74InitFromRelated(void) {
    Obj74Spawn spawn = spawn_obj74_from_related(R0, R1, R2, R3, R4, R5, R6, R7);
    R0 = spawn.object;
    R1 = spawn.allianceOrPanelX;
    R2 = spawn.panelY;
    R3 = spawn.element;
    R5 = spawn.related;
    SET_FLAGS_ADD(spawn.object, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x4b_80E5ECC ── */
/* Call a state handler through its code address (`mov lr, pc; bx r1`).
 * The handler receives the state offset in r0 and its own address in r1. */
static void call_state_handler_t4_0x4b_80E5ECC(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current state of this time-freeze object:
 * object_timefreezeBegin, battleObject_dispatchTimeFreezeAltAction_80E5EEC (the attack itself) or object_timefreezeEnd.
 * CurState is already a byte offset into the table (0, 4, 8). */
static void run_timefreeze_state_t4_0x4b_80E5ECC(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E5EE0 + state);

    call_state_handler_t4_0x4b_80E5ECC(state, handler);
}

/* t4_0x4b_80E5ECC(r5 = battle object); registers and flags are left as the state handler sets them */
Next t4_0x4b_80E5ECC(void) {
    run_timefreeze_state_t4_0x4b_80E5ECC(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezeAltAction_80E5EEC ── */
/* Call one step handler of the dimming sequence. The handler receives the
 * action offset in r0 and its own address in r1, as the original's jump does. */
static void call_dim_step_handler_sub_80E5EEC(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of a screen-dimming attack: dim the screen, show the
 * chip name, wait on the front panel check, then undim.
 * CurAction is a byte offset into the handler table (0, 4, 8, 12). */
static void run_dim_screen_step_sub_80E5EEC(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 action = obj->CurAction;
    u32 handler = LD32(A_off_80E5F00 + action);

    call_dim_step_handler_sub_80E5EEC(action, handler);
}

/* battleObject_dispatchTimeFreezeAltAction_80E5EEC(r5 = battle object); registers and flags are left as the step handler leaves them */
Next battleObject_dispatchTimeFreezeAltAction_80E5EEC(void) {
    run_dim_screen_step_sub_80E5EEC(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedPanelChild_80E5F78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E5F78;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E5F78 call_object_spawnType4_sub_80E5F78(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E5F78){ R4, R5, R6, R7 };
}

#define SPAWNED_OBJECT_INDEX_sub_80E5F78 0x4B

typedef struct {
    u32 object;   /* the spawned object, or 0 if the spawn failed (r0) */
    u32 r1;       /* the parent's alliance/flip if spawned, else panelX */
    u32 panelY;   /* left in r2 */
    u32 element;  /* left in r3 */
    u32 parent;   /* r5, restored to the caller's object */
} SpawnChildResult_sub_80E5F78;

/* Spawn type-4 object 0x4B at (panelX, panelY) as a child of `parent`.
 * The child takes the parent's alliance and facing; damage and chip ID
 * come from r6 and r7. */
static SpawnChildResult_sub_80E5F78 spawn_child_object_sub_80E5F78(u32 panelX, u32 panelY, u32 element,
                                           u32 spawnArg3, u32 spawnArg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    SpawnChildResult_sub_80E5F78 result;
    call_object_spawnType4_result_sub_80E5F78 spawned =
        call_object_spawnType4_sub_80E5F78(SPAWNED_OBJECT_INDEX_sub_80E5F78, panelY, element, spawnArg3, spawnArg4);
    u32 child = spawned.r5;

    result.object = child;
    result.r1 = panelX;
    result.panelY = panelY;
    result.element = element;
    result.parent = parent_addr;

    if (child != 0) {
        u32 allianceAndFlip;

        G(BattleObject, child)->PanelX = panelX;
        G(BattleObject, child)->PanelY = panelY;
        G(BattleObject, child)->Element = element;
        G(BattleObject, child)->RelatedObject1Ptr = parent_addr;

        allianceAndFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, child)->AllianceAndDirectionFlip = allianceAndFlip;

        G(BattleObject, child)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(child + oBattleObject_ChipID, spawned.r7);

        result.r1 = allianceAndFlip;
    }

    return result;
}

/* battleObject_spawnLinkedPanelChild_80E5F78(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn args,
 *             r5 = parent object, r6 = damage, r7 = chip ID) -> r0 = child or 0 */
Next battleObject_spawnLinkedPanelChild_80E5F78(void) {
    SpawnChildResult_sub_80E5F78 result = spawn_child_object_sub_80E5F78(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0); /* `mov r0, r5` is ADDS r0, r5, #0 */
    RETURN_TO_CALLER();
}

/* ── t4_0x4e_80E6088 ── */
/* Byte offsets into the handler table, as stored in the object's CurState. */
enum {
    TIMEFREEZE_STATE_BEGIN = 0x0,  /* object_timefreezeBegin */
    TIMEFREEZE_STATE_ACTIVE = 0x4, /* battleObject_dispatchTimeFreezeMarkerPhase_80E60A8 */
    TIMEFREEZE_STATE_END = 0x8     /* object_timefreezeEnd */
};

/* register form: calls a state handler through its code address, with r0 = state
 * and r1 = handler as the original leaves them (r5 already holds the object). */
static void call_state_handler_t4_0x4e_80E6088(u32 state, u32 handler) {
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current time-freeze state (begin, active or end) of a battle object. */
static void update_timefreeze_object_t4_0x4e_80E6088(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E609C + state);

    call_state_handler_t4_0x4e_80E6088(state, handler);
}

/* t4_0x4e_80E6088(r5 = battle object); outputs are whatever the state handler leaves */
Next t4_0x4e_80E6088(void) {
    update_timefreeze_object_t4_0x4e_80E6088(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezeMarkerPhase_80E60A8 ── */
/* Call a phase handler through its code address. As in the original dispatch,
 * the handler receives the action offset in r0 and its own address in r1. */
static void call_dim_screen_phase(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of a screen-dimming battle effect: dim the screen,
 * draw the chip name, run the panel marker effect, then undim.
 * CurAction is the byte offset of the phase in the handler table. */
static void update_dim_screen_effect(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E60BC + action);

    call_dim_screen_phase(action, handler);
}

/* battleObject_dispatchTimeFreezeMarkerPhase_80E60A8(r5 = battle object); registers and flags are left as the phase handler sets them */
Next battleObject_dispatchTimeFreezeMarkerPhase_80E60A8(void) {
    update_dim_screen_effect(R5);
    RETURN_TO_CALLER();
}

/* ── battle_panelMarkerEffectDispatchPhase ── */
/* Call one phase handler through its code address, with r0 = phase offset and
 * r1 = handler address as the original dispatcher leaves them. Whatever the
 * handler returns in registers and flags passes straight back to the caller. */
static void call_phase_handler_battle_panelMarkerEffectDispatchPhase(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the panel marker effect's current phase. CurPhase is a byte offset into
 * the table of handlers (0, 4 or 8). */
static void dispatch_panel_marker_phase(u32 effect_addr) {
    BattleObject *effect = G(BattleObject, effect_addr);
    u32 phase = effect->CurPhase;
    u32 handler = LD32(A_off_80E60E0 + phase);

    call_phase_handler_battle_panelMarkerEffectDispatchPhase(phase, handler);
}

/* battle_panelMarkerEffectDispatchPhase(r5 = effect object) */
Next battle_panelMarkerEffectDispatchPhase(void) {
    dispatch_panel_marker_phase(R5);
    RETURN_TO_CALLER();
}

/* ── battle_panelMarkerEffectTickWait_80E6180 ── */
enum {
    WAIT_FRAMES = 10,
    PHASE_INITIALIZED = 4,
    NEXT_PHASE = 8
};

typedef struct {
    u32 timerBefore; /* timer value before this frame's decrement (decides C and V) */
    u32 timerOrPhase; /* new timer value, or NEXT_PHASE once the countdown ends (decides N and Z) */
} WaitPhaseResult;

/* Battle object phase that waits WAIT_FRAMES frames, then switches to NEXT_PHASE. */
static WaitPhaseResult update_wait_phase(BattleObject *object) {
    WaitPhaseResult result;
    u32 remaining;

    /* First frame of the phase: start the countdown */
    if (object->PhaseInitialized == 0) {
        object->Timer = WAIT_FRAMES;
        object->PhaseInitialized = PHASE_INITIALIZED;
    }

    result.timerBefore = object->Timer;
    remaining = result.timerBefore - 1;
    object->Timer = remaining;
    result.timerOrPhase = remaining;

    /* Countdown over: change phase (this also clears PhaseInitialized) */
    if ((s32)remaining <= 0) {
        result.timerOrPhase = NEXT_PHASE;
        object->CurPhaseAndPhaseInitialized = NEXT_PHASE;
    }
    return result;
}

/* battle_panelMarkerEffectTickWait_80E6180(battle object) -> r0, flags */
Next battle_panelMarkerEffectTickWait_80E6180(void) {
    WaitPhaseResult result = update_wait_phase(G(BattleObject, R5));
    R0 = result.timerOrPhase;
    SET_FLAGS_CMP(result.timerBefore, 1); /* C and V come from the timer decrement */
    SET_FLAGS_NZ(result.timerOrPhase);    /* N and Z follow the final value */
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelLinkedChildObject_80E61D2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E61D2;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E61D2 call_object_spawnType4_sub_80E61D2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E61D2){ R4, R5, R6, R7 };
}

#define SPAWN_TYPE4_OBJECT_ID_sub_80E61D2 0x4E

/* Spawn type 4 battle object 0x4E at the given panel, with the given element,
 * as a child of `parent` and on the parent's side. `damage` and `chip_id` are
 * stored in the new object. Returns the new object, or 0 if none could be spawned. */
static u32 spawn_object_4e(u32 panel_x, u32 panel_y, u32 element, u32 r3, u32 r4,
                           u32 parent_addr, u32 damage, u32 chip_id) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E61D2 spawned =
        call_object_spawnType4_sub_80E61D2(SPAWN_TYPE4_OBJECT_ID_sub_80E61D2, panel_y, element, r3, r4);
    u32 object = spawned.r5;

    (void)damage;
    (void)chip_id;

    if (object != 0) {
        G(BattleObject, object)->PanelX = panel_x;
        G(BattleObject, object)->PanelY = panel_y;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;
        G(BattleObject, object)->Alliance = parent->Alliance;
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
    }
    return object;
}

/* battle_spawnPanelLinkedChildObject_80E61D2(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object or 0 */
Next battle_spawnPanelLinkedChildObject_80E61D2(void) {
    u32 parent = R5;
    R0 = spawn_object_4e(R0, R1, R2, R3, R4, parent, R6, R7);
    R5 = parent;    /* the spawn call leaves the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── t4_0x52_80E6758 ── */
/* Call one time-freeze state handler through its code address.
 * The handler gets the state in r0, its own address in r1 and the object in r5. */
static void call_state_handler_t4_0x52_80E6758(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the time-freeze object's current state: begin, active (sub_80E6778) or end.
 * CurState is a byte offset into the handler table. */
static void update_timefreeze_object_t4_0x52_80E6758(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E676C + state);

    call_state_handler_t4_0x52_80E6758(state, handler);
}

/* t4_0x52_80E6758(r5 = battle object); registers and flags come back as the state handler leaves them */
Next t4_0x52_80E6758(void) {
    update_timefreeze_object_t4_0x52_80E6758(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E6778 ── */
/* Call one step of the sequence through its code address. The step gets the same r0/r1
 * the original leaves there: the action offset and its own address. */
static void call_summon_step(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the object's current step of the guardian summon sequence:
 * dim the screen, show the chip name, spawn the guardian, then undim.
 * CurAction is a byte offset into the jump table (0, 4, 8, 12). */
static void run_guardian_summon_step(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E678C + action);

    call_summon_step(action, handler);
}

/* sub_80E6778(r5 = battle object); registers and flags are left as the step leaves them */
Next sub_80E6778(void) {
    run_guardian_summon_step(R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x53_80E680C ── */
/* Call a time-freeze state handler through its code address.
 * The original has the table offset in r0 and the handler address in r1 at the call. */
static void call_time_freeze_state(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Time freeze update: run the handler for the battle object's current state
 * (begin, active, end). CurState is a byte offset into the pointer table. */
static void update_time_freeze(u32 battle_object) {
    u32 state = LD8(battle_object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E6820 + state);

    call_time_freeze_state(state, handler);
}

/* t4_0x53_80E680C(r5 = battle object); registers and flags are left as the state handler sets them */
Next t4_0x53_80E680C(void) {
    update_time_freeze(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchDimScreenSequence_80E682C ── */
/* Run one handler of the dim-screen sequence.
 * The handler receives r0 = action and r1 = its own address, as in the original.
 * Everything it leaves in registers and flags passes through to our caller. */
static void call_dim_screen_step(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Dispatch on the object's current action through off_80E6840:
 * dim screen -> draw chip name -> wait and signal -> undim screen.
 * CurAction is already a byte offset into the table (0, 4, 8, 12). */
static void update_dim_screen_sequence(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 action = obj->CurAction;
    u32 handler = LD32(A_off_80E6840 + action);

    call_dim_screen_step(action, handler);
}

/* battleObject_dispatchDimScreenSequence_80E682C(r5 = battle object) */
Next battleObject_dispatchDimScreenSequence_80E682C(void) {
    update_dim_screen_sequence(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E6878 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E6878;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E6878 call_object_spawnType4_sub_80E6878(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E6878){ R4, R5, R6, R7 };
}

enum { SPAWN_TYPE4_ID_53 = 0x53 };

/* Spawn type-4 object 0x53 on the given panel, owned by `parent` and on the same side.
 * It also takes the damage word and chip ID found in r6/r7 after the spawn.
 * Returns the new object, or 0 if none could be spawned. */
static u32 spawn_object_53(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                           u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    /* the spawner receives panel_y, element, r3 and r4 unchanged in r1-r4 */
    call_object_spawnType4_result_sub_80E6878 spawned =
        call_object_spawnType4_sub_80E6878(SPAWN_TYPE4_ID_53, panel_y, element, spawn_r3, spawn_r4);
    u32 object = spawned.r5;

    if (object != 0) {
        G(BattleObject, object)->PanelX = panel_x;
        G(BattleObject, object)->PanelY = panel_y;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;
        G(BattleObject, object)->Alliance = parent->Alliance;
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
    }
    return object;
}

/* sub_80E6878(r0 = panel X, r1 = panel Y, r2 = element, r3, r4, r5 = parent object, r6 = damage,
 * r7 = chip ID) -> r0 = new object or 0; r4 as left by the spawner, r5 unchanged */
Next sub_80E6878(void) {
    u32 parent = R5;
    R0 = spawn_object_53(R0, R1, R2, R3, R4, parent);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x57_80E6E44 ── */
/* Call a state handler by its code address. The handler works on the object in r5;
 * r0 and r1 hold the state offset and handler address, as at the original call. */
static void call_state_handler_t4_0x57_80E6E44(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of object type 4, #0x57: run the handler for its current state.
 * The table at off_80E6E58 holds: set up state entry params, run the object's
 * action, and free the object. CurState is already a byte offset into the table. */
static void update_object_by_state_t4_0x57_80E6E44(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E6E58 + state);

    call_state_handler_t4_0x57_80E6E44(state, handler);
}

/* t4_0x57_80E6E44(r5 = battle object) */
Next t4_0x57_80E6E44(void) {
    update_object_by_state_t4_0x57_80E6E44(R5);
    RETURN_TO_CALLER();
}

/* ── battle_setStateEntryParams ── */
/* Set a battle object's entry parameters and put it into the update state.
 * The word store also resets the action, phase and phase-initialized bytes. */
static void set_state_entry_params(BattleObject *object) {
    object->Param2 = 0;
    object->Param3 = 1;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_setStateEntryParams(battle object pointer) */
Next battle_setStateEntryParams(void) {
    set_state_entry_params(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectWithCopiedProps ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_object_spawnType4_result_battle_spawnObjectWithCopiedProps;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnObjectWithCopiedProps call_object_spawnType4_battle_spawnObjectWithCopiedProps(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnObjectWithCopiedProps){ R5, R6, R7 };
}

#define SPAWNED_OBJECT_TYPE4_ID 0x57

/* Spawn type-4 object 0x57 and copy the caller's properties into it: panel, element,
 * parent object, damage word, extra vars, and the parent's alliance/direction flip.
 * The damage word and extra vars are r6/r7 as they stand after the spawn call.
 * Returns what is left in r1: the copied alliance/flip halfword, or panel_x
 * if no object could be spawned. */
static u32 spawn_object_with_copied_props(u32 panel_x, u32 panel_y, u32 element,
                                          u32 spawn_r3, u32 spawn_r4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    /* the spawn routine takes r1-r4 as the caller passed them */
    call_object_spawnType4_result_battle_spawnObjectWithCopiedProps spawned =
        call_object_spawnType4_battle_spawnObjectWithCopiedProps(SPAWNED_OBJECT_TYPE4_ID, panel_y, element, spawn_r3, spawn_r4);
    u32 object = spawned.r5;
    u32 damage = spawned.r6;
    u32 extra_vars = spawned.r7;
    u32 alliance_and_flip;

    if (object == 0)
        return panel_x;

    G(BattleObject, object)->PanelX = panel_x;
    G(BattleObject, object)->PanelY = panel_y;
    G(BattleObject, object)->Element = element;
    G(BattleObject, object)->RelatedObject1Ptr = parent_addr;
    G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;
    ST32(object + oBattleObject_ExtraVars, extra_vars);

    alliance_and_flip = parent->AllianceAndDirectionFlip;
    G(BattleObject, object)->AllianceAndDirectionFlip = alliance_and_flip;
    return alliance_and_flip;
}

/* battle_spawnObjectWithCopiedProps(r0 = panel X, r1 = panel Y, r2 = element, r3, r4,
 * r5 = parent object, r6 = damage word, r7 = extra vars)
 * -> r1, r3 = element, r5 = parent */
Next battle_spawnObjectWithCopiedProps(void) {
    u32 element = R2;
    u32 parent = R5;
    R1 = spawn_object_with_copied_props(R0, R1, element, R3, R4, parent);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x58_80E6F88 ── */
/* Call a time-freeze state handler through its code address.
 * The handler is entered with r0 = state and r1 = its own address, as in the original.
 * Its registers and flags are left in place for our caller. */
static u32 call_time_freeze_state_t4_0x58_80E6F88(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run the current step of the time freeze for this battle object:
 * object_timefreezeBegin, sub_80E6FA8 or object_timefreezeEnd.
 * CurState is already a byte offset into the handler table (0, 4, 8). */
static void update_time_freeze_t4_0x58_80E6F88(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E6F9C + state);

    call_time_freeze_state_t4_0x58_80E6F88(state, handler);
}

/* t4_0x58_80E6F88(r5 = battle object); outputs are whatever the state handler leaves */
Next t4_0x58_80E6F88(void) {
    update_time_freeze_t4_0x58_80E6F88(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4LinkedCopy_80E7008 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E7008;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E7008 call_object_spawnType4_sub_80E7008(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E7008){ R4, R5, R6, R7 };
}

/* Type 4 object kind spawned by this routine. */
#define SPAWN_TYPE4_ID 0x58

struct spawn_type4_58_result {
    u32 object;        /* new object, or 0 if none could be spawned */
    u32 r1;            /* new object's alliance, or panelX if the spawn failed */
    u32 panelY;
    u32 element;
    u32 parent;        /* the caller's object (r5), restored after the spawn */
};

/* Spawn type 4 object #0x58 on a panel, owned by `parent` and sharing its alliance.
 * The damage word and chip ID are taken from r6/r7 as the spawn routine leaves them. */
static struct spawn_type4_58_result spawn_child_object_58(u32 panelX, u32 panelY, u32 element,
                                                          u32 spawnR3, u32 spawnR4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    struct spawn_type4_58_result result;
    call_object_spawnType4_result_sub_80E7008 spawned =
        call_object_spawnType4_sub_80E7008(SPAWN_TYPE4_ID, panelY, element, spawnR3, spawnR4);
    u32 object = spawned.r5;

    result.object = object;
    result.r1 = panelX;
    result.panelY = panelY;
    result.element = element;
    result.parent = parent_addr;

    if (object != 0) {
        u8 alliance;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        alliance = parent->Alliance;
        G(BattleObject, object)->Alliance = alliance;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
        result.r1 = alliance;
    }
    return result;
}

/* battle_spawnType4LinkedCopy_80E7008(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage word, r7 = chip ID) -> r0 = new object or 0, Z set if none */
Next battle_spawnType4LinkedCopy_80E7008(void) {
    struct spawn_type4_58_result result = spawn_child_object_58(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x59_80E702C ── */
/* Call a state handler through its code address. It gets the state offset in r0 and its own
 * address in r1, as the original dispatch leaves them. */
static void call_state_handler_t4_0x59_80E702C(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Time-freeze object update: run the handler for the object's current state
 * (begin the time freeze, execute the current action state, or end the time freeze).
 * CurState is a byte offset into the table of handler pointers. */
static void update_time_freeze_object_t4_0x59_80E702C(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E7040 + state);

    call_state_handler_t4_0x59_80E702C(state, handler);
}

/* t4_0x59_80E702C(r5 = battle object); result registers and flags are the handler's */
Next t4_0x59_80E702C(void) {
    update_time_freeze_object_t4_0x59_80E702C(R5);
    RETURN_TO_CALLER();
}

/* ── object_execCurActionState ── */
/* Call one action handler through its code address. r0 (the action's table offset)
 * and r1 (the handler address) hold what the original has in them at the call. */
static void call_action_handler_object_execCurActionState(u32 actionOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = actionOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run this frame's step of the object's current action: dim the screen, draw the
 * chip name, sub_80E7070, or undim the screen. CurAction is stored as a byte
 * offset into the handler table (0, 4, 8, 12). */
static void exec_cur_action_state(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 actionOffset = object->CurAction;
    u32 handler = LD32(A_off_80E7060 + actionOffset);

    call_action_handler_object_execCurActionState(actionOffset, handler);
}

/* object_execCurActionState(r5 = battle object); registers and flags are left as
 * the action handler returns them. */
Next object_execCurActionState(void) {
    exec_cur_action_state(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject59 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnObject59;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnObject59 call_object_spawnType4_battle_spawnObject59(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnObject59){ R4, R5, R6, R7 };
}

typedef struct {
    u32 object;   /* the spawned object, or 0 if none could be spawned */
    u32 r1;       /* panelX, or the copied alliance if the object was spawned */
    u32 panelY;
    u32 element;
    u32 parent;
} SpawnObject59Result;

/* Spawn type 4 object #0x59 on a panel, linked to the object that created it.
 * The new object inherits the parent's alliance. The damage and chip ID words
 * are taken from r6/r7 as they stand after the spawn call.
 *
 * panelY, element and spawnArg3 are also what the spawn routine receives in
 * r1-r3, as the original does not rearrange them before the call. */
static SpawnObject59Result spawn_object59(u32 panelX, u32 panelY, u32 element,
                                          u32 spawnArg3, u32 spawnArg4,
                                          u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_battle_spawnObject59 spawned =
        call_object_spawnType4_battle_spawnObject59(0x59, panelY, element, spawnArg3, spawnArg4);
    u32 object = spawned.r5;
    SpawnObject59Result result = { object, panelX, panelY, element, parent_addr };

    if (object != 0) {
        u8 alliance;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        alliance = parent->Alliance;
        G(BattleObject, object)->Alliance = alliance;
        result.r1 = alliance;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
    }
    return result;
}

/* battle_spawnObject59(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn arguments,
 *                      r5 = parent, r6 = damage, r7 = chip ID) -> r0 = object, Z if none.
 * r1-r3 come back as the caller's r0-r2 (r1 holds the alliance after a spawn). */
Next battle_spawnObject59(void) {
    SpawnObject59Result result = spawn_object59(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0);   /* mov r0, r5: sets N/Z, clears C and V */
    RETURN_TO_CALLER();
}

/* ── t4_0x5a_80E70C8 ── */
#define oBattleObject_Param1_t4_0x5a_80E70C8 0x4u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void update_paused_object_sprite(u32 obj);
/* generated wrapper: object_updateSpritePaused calls its typed function update_paused_object_sprite directly (C values, no guest registers) */
static inline void call_object_updateSpritePaused_t4_0x5a_80E70C8(u32 obj) {
    update_paused_object_sprite(obj);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpriteTimestop_result;
/* register form: generated wrapper: object_updateSpriteTimestop has no typed C interface yet */
static inline call_object_updateSpriteTimestop_result call_object_updateSpriteTimestop(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteTimestop);
    return (call_object_updateSpriteTimestop_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/*
 * Per-frame update of one battle object (state-handler trampoline).
 *
 * The object's current state selects a handler through the word table at
 * off_80E70EC (battle_restoreBaseSprite / battle_objectMirrorRelatedAndFlinchStep_80E7142 / object_freeMemory);
 * the game indexes that table with the raw oBattleObject_CurState byte,
 * without scaling the index. Afterwards the object's sprite is advanced,
 * either normally (Param1 == 0) or under timestop (Param1 != 0).
 *
 * The object pointer in r5 is preserved throughout (it is the callees'
 * argument and callee-saved), and r8-r12 are whatever the chosen handler
 * leaves behind, exactly as in the original.
 */

/* Call the object's current-state handler through the jump table.
 * register form: the call target is read from a jump table in guest memory,
 * so no generated wrapper covers these callees. */
static u32 call_object_state_handler_t4_0x5a_80E70C8(u32 object) {
    u32 state   = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E70EC + state);

    R0 = state;     /* the original reaches the call with the state byte in r0... */
    R1 = handler;   /* ...and the table entry in r1 */
    R5 = object;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Run the state handler, then the sprite update for this frame.
 * Returns the object pointer for the r5 output. */
static u32 battle_object_step_t4_0x5a_80E70C8(u32 object) {
    call_object_state_handler_t4_0x5a_80E70C8(object);

    if (LD8(object + oBattleObject_Param1_t4_0x5a_80E70C8) == 0)
        call_object_updateSpritePaused_t4_0x5a_80E70C8(object);   /* animation runs normally */
    else
        call_object_updateSpriteTimestop(object); /* animation frozen this frame */

    return object;
}

/* t4_0x5a_80E70C8(r5 = object) -> r5 (r8-r12 left by the state handler) */
Next t4_0x5a_80E70C8(void) {
    R5 = battle_object_step_t4_0x5a_80E70C8(R5);
    RETURN_TO_CALLER();
}

/* ── battle_restoreBaseSprite ── */
#define oBattleObject_CurStateActionPhaseAndPhaseInitialized_battle_restoreBaseSprite 0x8u
#define CUR_STATE_UPDATE_battle_restoreBaseSprite 0x4u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battle_restoreBaseSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_restoreBaseSprite call_sprite_load_battle_restoreBaseSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_restoreBaseSprite){ R4, R5 };
}

typedef struct { u32 r1, r2, r4, r5; } call_sprite_loadAnimationData_result_battle_restoreBaseSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_restoreBaseSprite call_sprite_loadAnimationData_battle_restoreBaseSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_restoreBaseSprite){ R1, R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_restoreBaseSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_restoreBaseSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_battle_restoreBaseSprite;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battle_restoreBaseSprite call_sprite_setPalette_battle_restoreBaseSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battle_restoreBaseSprite){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_restoreBaseSprite;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_restoreBaseSprite call_object_getFlip_battle_restoreBaseSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_restoreBaseSprite){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result_battle_restoreBaseSprite;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_restoreBaseSprite call_sprite_setFlip_battle_restoreBaseSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_restoreBaseSprite){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/*
 * battle_restoreBaseSprite (0x080e70f8)
 *
 * Put a battle object back onto its base (idle) sprite: copy the sprite
 * parameters the related object saved at +0x34 back into this object, reload
 * the base graphics/animation, reapply palette and flip, and switch the
 * object's state machine back to the normal update state.
 *
 * Takes the object pointer in r5 and hands it back unchanged (the callees
 * all keep it); r4/r5 end exactly as they started.
 */
static u32 battle_restore_base_sprite(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Copy the 12 saved bytes at +0x34 of the related object back onto us.
     * Load all three words first, like ldmia/stmia does, in case the ranges
     * ever overlap. */
    u32 src = obj->RelatedObject1Ptr + 0x34;
    u32 dst = obj_addr + 0x34;
    u32 saved0 = LD32(src);
    u32 saved1 = LD32(src + 4);
    u32 saved2 = LD32(src + 8);
    ST32(dst, saved0);
    ST32(dst + 4, saved1);
    ST32(dst + 8, saved2);

    /* Reload the base sprite graphics (tile 0x80, 8 x 15) and its frames. */
    call_sprite_load_battle_restoreBaseSprite(0x80, 8, 0xF, obj_addr);
    call_sprite_loadAnimationData_battle_restoreBaseSprite(obj_addr);
    call_sprite_noShadow_battle_restoreBaseSprite(obj_addr);

    /* Mark the object header as needing a sprite refresh (set flag bit 1). */
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    /* Restart the base animation (index 8) and load its frame data. */
    obj->CurAnim = CUR_ANIM_READY;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_BASE_SPRITE;
    call_sprite_setAnimation_battle_restoreBaseSprite(8, obj_addr);
    call_sprite_loadAnimationData_battle_restoreBaseSprite(obj_addr);

    /* Back to palette 0, then reapply whatever flip the object currently has. */
    call_sprite_setPalette_battle_restoreBaseSprite(0, obj_addr);
    call_sprite_setFlip_battle_restoreBaseSprite(call_object_getFlip_battle_restoreBaseSprite(obj_addr).r0, obj_addr);

    /* Hand control back to the normal per-frame update state. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE_battle_restoreBaseSprite;

    return obj_addr;   /* r5 passes through unchanged */
}

Next battle_restoreBaseSprite(void) {
    R5 = battle_restore_base_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectMirrorRelatedAndFlinchStep_80E7142 ── */
#define oBattleObject_Param1_sub_80E7142 0x4u
#define oBattleObject_CurStateActionPhaseAndPhaseInitialized_sub_80E7142 0x8u
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result call_battle_isBattleOver(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result){ R0, R1, R3 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: battle_objectFlinchStep has no typed C interface yet */
static inline void call_battle_objectFlinchStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_objectFlinchStep);
}

/* Battle object per-tick step: when the battle is over the object is switched to
 * the destroy state; otherwise it mirrors three words from its related object
 * and then performs a flinch step, unless the related object's current action
 * says otherwise and time is stopped. */

/* r5 = object pointer, r10 = battle context (used by the callees). */
static void sub_80E7142_step(u32 self_addr) {
    BattleObject *self = G(BattleObject, self_addr);
    if (call_battle_isBattleOver().r0 == 0) {
        BattleObject *related = G(BattleObject, self->RelatedObject1Ptr);

        /* Copy the related object's fields at +0x34..+0x3F onto this object. */
        u32 w0 = LD32((uintptr_t)related + 0x34);
        u32 w1 = LD32((uintptr_t)related + 0x38);
        u32 w2 = LD32((uintptr_t)related + 0x3C);
        ST32(self_addr + 0x34, w0);
        ST32(self_addr + 0x38, w1);
        ST32(self_addr + 0x3C, w2);

        /* A nonzero Param1 means the object must flinch this tick. */
        if (self->Param1 == 0) {
            u32 action = related->CurAction;
            if (action == CUR_ACTION_STEP_TOWARD) {
                /* Action 0xA only flinches when time is not stopped;
                 * battle_isTimeStop leaves Z set when time is stopped. */
                if (!call_battle_isTimeStop().z)
                    return;
            } else {
                /* Any other related action destroys this object. */
                self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
                return;
            }
        }

        call_battle_objectFlinchStep(self_addr);
        return;
    }

    /* Battle already over: destroy this object. */
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_objectMirrorRelatedAndFlinchStep_80E7142(r5 = object, r10 = battle context) -> no outputs */
Next battle_objectMirrorRelatedAndFlinchStep_80E7142(void) {
    sub_80E7142_step(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectFlinchStep ── */
/* Advance a battle object's flinch state machine:
 *  - if it is already finishing the flinch (action 8), do nothing;
 *  - if it is not yet flinching (action != 4), start the flinch pose
 *    (action 4) with a 15-frame timer;
 *  - count the timer down each frame, and once it reaches zero switch to
 *    the recovery animation (anim 9) and end the flinch (action 8). */
static void flinch_step(BattleObject *obj) {
    u32 action = obj->CurAction;

    if (action == CUR_ACTION_DELAY_WAIT)
        return;                        /* flinch already finished */

    if (action != CUR_ACTION_WAIT_ANIM) {
        /* Enter the flinch pose and start its timer. */
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->Timer = BATTLE_OBJECT_TIMER_FIFTEEN_FRAME_WAIT;
    }

    /* Tick the timer; keep flinching while it is still positive. */
    if (--obj->Timer == 0) {
        /* Timer expired: play the recovery animation and end the flinch. */
        obj->CurAnim = CUR_ANIM_WINDUP;
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
    }
}

/* battle_objectFlinchStep(r5 = battle object) -> nothing */
Next battle_objectFlinchStep(void) {
    flinch_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedType4Object ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnRelatedType4Object;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnRelatedType4Object call_object_spawnType4_battle_spawnRelatedType4Object(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnRelatedType4Object){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Spawn a type-4 object (type id 0x5A) and link it to the related object.
 * On success, the new object's RelatedObject1Ptr points at `related`, and its
 * AllianceAndDirectionFlip copies the related object's value. Returns the new
 * object pointer in r0, the flip value (or the spawn call's r1 if nothing was
 * linked) in r1, and the related pointer in r5. */
#define SPAWN_TYPE_RELATED_TYPE4 0x5A

typedef struct {
    u32 object;   /* r0: spawned object pointer (0 on failure) */
    u32 r1;       /* r1 */
    u32 related;  /* r5: unchanged input */
} spawn_related_regs;

static spawn_related_regs spawn_related_type4_object(u32 r1, u32 r2, u32 r3, u32 r4, u32 related_addr) {
    BattleObject *related = G(BattleObject, related_addr);
    spawn_related_regs out;
    call_object_spawnType4_result_battle_spawnRelatedType4Object spawned =
        call_object_spawnType4_battle_spawnRelatedType4Object(SPAWN_TYPE_RELATED_TYPE4, r1, r2, r3, r4);

    out.object = spawned.r5;
    out.r1 = spawned.r1;
    out.related = related_addr;

    /* Only link when the spawn actually produced an object. */
    if (spawned.r5 != 0) {
        ST32(spawned.r5 + oBattleObject_RelatedObject1Ptr, related_addr);
        out.r1 = related->AllianceAndDirectionFlip;
        ST16(spawned.r5 + oBattleObject_AllianceAndDirectionFlip, out.r1);
    }
    return out;
}

/* battle_spawnRelatedType4Object(r1 r2 r3 r4 r5) -> r0 r1 r5 */
Next battle_spawnRelatedType4Object(void) {
    spawn_related_regs res = spawn_related_type4_object(R1, R2, R3, R4, R5);
    R0 = res.object;
    R1 = res.r1;
    R5 = res.related;
    RETURN_TO_CALLER();
}

/* ── battle_markObjectDead_80E71B8 ── */
/* Flag a battle object as destroyed by storing 8 in its current-state field.
 * A NULL object is left alone, and the caller's unchanged value is returned. */
static u32 mark_object_at(u32 object_addr, u32 unchanged_value) {
    BattleObject *object = G(BattleObject, object_addr);
    if (object_addr == 0)
        return unchanged_value;     /* NULL pointer: nothing to write */
    ST32(object_addr + oBattleObject_CurState, CUR_STATE_DESTROY);
    return 8;
}

/* battle_markObjectDead_80E71B8(r0 = object pointer, r1 = incoming r1) -> r1 */
Next battle_markObjectDead_80E71B8(void) {
    R1 = mark_object_at(R0, R1);
    RETURN_TO_CALLER();
}

/* ── t4_0x5b_80E71C4 ── */
/* Call a state handler by its code address, with the registers the original
 * has at the call: r0 = state offset, r1 = handler address. */
static void call_state_handler_t4_0x5b_80E71C4(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of this time-freeze attack object:
 * begin the time freeze, perform the attack, then end the time freeze.
 * CurState is already a byte offset into the handler table. */
static void update_timefreeze_attack(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E71D8 + state);

    call_state_handler_t4_0x5b_80E71C4(state, handler);
}

/* t4_0x5b_80E71C4(r5 = battle object); registers and flags are left as the handler sets them */
Next t4_0x5b_80E71C4(void) {
    update_timefreeze_attack(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchFreezeStateAction_80E71E4 ── */
/* Call one dim-screen step through its code address. The step receives the action offset in r0 and
 * its own address in r1, as the original dispatcher leaves them; whatever it leaves in the registers
 * and flags is passed straight back to our caller. */
static void call_dim_screen_step_sub_80E71E4(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the screen-dimming chip sequence for this object:
 * dim the screen, draw the chip name, update the spawned linked object, then undim.
 * CurAction is a byte offset into the handler table. */
static void run_dim_screen_action_sub_80E71E4(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E71F8 + action);

    call_dim_screen_step_sub_80E71E4(action, handler);
}

/* battleObject_dispatchFreezeStateAction_80E71E4(r5 = battle object) */
Next battleObject_dispatchFreezeStateAction_80E71E4(void) {
    run_dim_screen_action_sub_80E71E4(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj5bWithChipFields ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnObj5bWithChipFields;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnObj5bWithChipFields call_object_spawnType4_battle_spawnObj5bWithChipFields(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnObj5bWithChipFields){ R4, R5, R6, R7 };
}

#define OBJ5B_SPAWN_ID 0x5B

typedef struct {
    u32 object;   /* spawned object, 0 if none was free */
    u32 r1;       /* alliance copied to the object, or panelX if nothing spawned */
    u32 panelY;
    u32 element;
    u32 owner;    /* the spawner overwrites r5, so the owner is handed back */
} SpawnObj5bResult;

/* Spawn type-4 object 0x5B for a battle chip and fill in its panel, element,
 * owner, damage and chip ID. The object inherits its owner's alliance.
 * spawnArg3 and spawnArg4 are passed through to the spawner untouched. */
static SpawnObj5bResult spawn_obj5b_with_chip_fields(u32 panelX, u32 panelY, u32 element,
                                                     u32 spawnArg3, u32 spawnArg4,
                                                     u32 owner_addr, u32 damage, u32 chipId) {
    BattleObject *owner = G(BattleObject, owner_addr);
    SpawnObj5bResult result;
    u32 object = call_object_spawnType4_battle_spawnObj5bWithChipFields(OBJ5B_SPAWN_ID, panelY, element, spawnArg3, spawnArg4).r5;

    result.object = object;
    result.r1 = panelX;
    result.panelY = panelY;
    result.element = element;
    result.owner = owner_addr;

    if (object != 0) {
        u8 alliance;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = owner_addr;
        alliance = owner->Alliance;
        G(BattleObject, object)->Alliance = alliance;
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;
        ST32(object + oBattleObject_ChipID, chipId);
        result.r1 = alliance;
    }
    return result;
}

/* battle_spawnObj5bWithChipFields(r0 = panel X, r1 = panel Y, r2 = element, r3, r4,
 * r5 = owner, r6 = damage, r7 = chip ID) -> r0 = object, N/Z set from it */
Next battle_spawnObj5bWithChipFields(void) {
    SpawnObj5bResult result = spawn_obj5b_with_chip_fields(R0, R1, R2, R3, R4, R5, R6, R7);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.element;
    R5 = result.owner;
    SET_FLAGS_ADD(result.object, 0);
    RETURN_TO_CALLER();
}

/* ── battleObject_waitTimerThenAdvancePhase_80E7394 ── */
typedef struct {
    u32 timer_or_phase; /* the new timer, or the new phase once expired */
    u32 old_timer;      /* timer before the tick, needed for the carry/overflow flags */
} TimerTick;

/* Phase the object moves to when its timer runs out (phase 8, not yet initialized). */
enum { PHASE_TIMER_EXPIRED = 8 };

/* Count down the battle object's timer by one frame. Once it runs past zero,
 * switch the object to PHASE_TIMER_EXPIRED (with the phase marked as not yet initialized). */
static TimerTick tick_phase_timer(BattleObject *obj) {
    TimerTick tick;
    s32 timer;

    tick.old_timer = obj->Timer;
    timer = tick.old_timer - 1;
    obj->Timer = timer;
    tick.timer_or_phase = timer;

    if (timer < 0) {
        tick.timer_or_phase = PHASE_TIMER_EXPIRED;
        obj->CurPhaseAndPhaseInitialized = tick.timer_or_phase;
    }
    return tick;
}

/* battleObject_waitTimerThenAdvancePhase_80E7394(battle object = R5) -> R0, flags */
Next battleObject_waitTimerThenAdvancePhase_80E7394(void) {
    TimerTick tick = tick_phase_timer(G(BattleObject, R5));
    R0 = tick.timer_or_phase;
    SET_FLAGS_CMP(tick.old_timer, 1); /* C and V come from the timer decrement */
    SET_FLAGS_NZ(tick.timer_or_phase); /* N and Z follow the final value */
    RETURN_TO_CALLER();
}

/* ── battleObject_waitTimerThenSetAction_80E7450 ── */
enum { ACTION_AFTER_TIMEOUT = 0xC };

struct TimerTick_sub_80E7450 {
    u32 old_timer;  /* timer before the decrement (determines C and V) */
    u32 new_timer;  /* new timer value, or 0 once the object has changed action */
};

/* Count down the battle object's timer. When it runs out, switch the object to
 * action 0xC and restart that action from its first phase. */
static struct TimerTick_sub_80E7450 tick_action_timer(BattleObject *object) {
    struct TimerTick_sub_80E7450 tick;
    s32 time_left;

    tick.old_timer = object->Timer;
    time_left = tick.old_timer - 1;
    object->Timer = time_left;
    tick.new_timer = time_left;

    if (time_left < 0) {
        object->CurAction = ACTION_AFTER_TIMEOUT;
        object->CurPhaseAndPhaseInitialized = 0;
        tick.new_timer = 0;
    }
    return tick;
}

/* battleObject_waitTimerThenSetAction_80E7450(r5 = battle object) -> r0, flags */
Next battleObject_waitTimerThenSetAction_80E7450(void) {
    struct TimerTick_sub_80E7450 tick = tick_action_timer(G(BattleObject, R5));
    R0 = tick.new_timer;
    SET_FLAGS_CMP(tick.old_timer, 1);   /* C and V from the decrement */
    SET_FLAGS_NZ(tick.new_timer);       /* N and Z from the final timer value */
    RETURN_TO_CALLER();
}

/* ── sub_80E7464 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E7464;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E7464 call_object_spawnType4_sub_80E7464(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E7464){ R4, R5, R6, R7 };
}

#define SPAWNED_OBJECT_INDEX_sub_80E7464 0x5C

typedef struct {
    u32 object;  /* the new object, or 0 if none could be spawned */
    u32 r1;      /* parent's alliance/flip halfword, or panelX if the spawn failed */
    u32 r2;      /* panelY */
    u32 r3;      /* element */
    u32 parent;  /* the caller's object, handed back in r5 */
} SpawnResult;

/* Spawn type 4 object 0x5C on a panel as a child of `parent`. It takes the parent's
 * alliance and facing, and carries the given damage word and chip ID.
 * spawnR3 and spawnR4 are only forwarded to the spawner. */
static SpawnResult spawn_child_object_5c(u32 panelX, u32 panelY, u32 element, u32 spawnR3,
                                         u32 spawnR4, u32 parent_addr, u32 damage, u32 chipId) {
    BattleObject *parent = G(BattleObject, parent_addr);
    SpawnResult result;
    u32 object = call_object_spawnType4_sub_80E7464(SPAWNED_OBJECT_INDEX_sub_80E7464, panelY, element, spawnR3, spawnR4).r5;

    result.object = object;
    result.r1 = panelX;
    result.r2 = panelY;
    result.r3 = element;
    result.parent = parent_addr;

    if (object != 0) {
        u16 allianceAndFlip;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        allianceAndFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = allianceAndFlip;
        result.r1 = allianceAndFlip;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;
        ST32(object + oBattleObject_ChipID, chipId);
    }
    return result;
}

/* sub_80E7464(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage word, r7 = chip ID) -> r0 = new object (Z set if none) */
Next sub_80E7464(void) {
    SpawnResult result = spawn_child_object_5c(R0, R1, R2, R3, R4, R5, R6, R7);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0);
    RETURN_TO_CALLER();
}

/* ── ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_object_getPanelParameters_result;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result call_object_getPanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PANEL_ACTOR_SLOTS 8   /* the alive-battle-actor list has 8 entries */

/* What the search leaves in r0, r1 and r3. */
typedef struct {
    u32 actor;   /* r0: battle actor whose collision is on the panel, or 0 */
    u32 r1;      /* r1 as the original leaves it */
    u32 slot;    /* r3: list slot reached, or r3 as left by object_getPanelParameters
                  * when the panel flag test fails */
} PanelActorSearch;

/* Find the alive battle actor whose collision sits on panel (panel_x, panel_y),
 * but only if the panel's flag for this layer is set. */
static PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y,
                                                           u32 layer, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    PanelActorSearch found;
    call_object_getPanelParameters_result panel;
    u32 panel_key;   /* packed PanelXY value */
    u32 flag_mask;   /* panel flag bits for this layer */
    u32 slot;
    u32 last_r1;
    u32 i;

    panel_key = (panel_y << 8) + panel_x;
    panel = call_object_getPanelParameters(panel_x, panel_y);

    /* The flag table starts at byte_80E74C4 (its address is held in the literal pool
     * at off_80E74C0); each layer selects one 32-bit mask. */
    flag_mask = LD32(A_byte_80E74C4 + (layer << 2));

    /* Default: no actor found; flag test failed. */
    found.actor = 0;
    found.r1 = flag_mask;
    found.slot = panel.r3;
    if ((panel.r0 & flag_mask) == 0)
        return found;

    /* Walk the alive battle actors looking for one whose collision is on this panel. */
    slot = (uintptr_t)toolkit->BattleStatePtr + oBattleState_AliveBattleActors;
    last_r1 = flag_mask;
    for (i = 0; i < PANEL_ACTOR_SLOTS; i++, slot += 4) {
        BattleObject *actor = G(BattleObject, LD32(slot));
        CollisionData *collision;

        if (actor == 0)
            continue;

        collision = G(CollisionData, actor->CollisionDataPtr);
        last_r1 = (uintptr_t)collision;
        if (collision == 0)
            continue;

        last_r1 = collision->PanelXY;
        if (last_r1 == panel_key) {
            found.actor = (uintptr_t)actor;
            found.r1 = last_r1;
            found.slot = slot;
            return found;
        }
    }

    /* Not found: the loop walked past the last slot. */
    found.actor = 0;
    found.r1 = last_r1;
    found.slot = slot;
    return found;
}

/* ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486 (r0 = panel X, r1 = panel Y,
 * r2 = layer, r10 = toolkit) -> r0 = actor or 0, r1, r3 */
Next ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486(void) {
    PanelActorSearch found = find_actor_with_collision_on_panel(R0, R1, R2, R10);
    R0 = found.actor;
    R1 = found.r1;
    R3 = found.slot;
    RETURN_TO_CALLER();
}

/* ── t4_0x5e_80E7568 ── */
/* Call a state handler through its code address, with r0 = state offset and
 * r1 = handler address, as the original dispatcher leaves them. */
static u32 call_state_handler_t4_0x5e_80E7568(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Time-freeze attack object: run the handler for its current state
 * (begin the time freeze, perform the action, end the time freeze).
 * CurState is already a byte offset into the table of handler pointers. */
static void run_timefreeze_object_state(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E757C + state);

    call_state_handler_t4_0x5e_80E7568(state, handler);
}

/* t4_0x5e_80E7568(r5 = battle object); registers and flags come from the handler */
Next t4_0x5e_80E7568(void) {
    run_timefreeze_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E7588 ── */
/* register form: calls a handler through its code address.
 * The handler starts with r0 = action offset and r1 = its own address. */
static void call_dim_screen_handler_sub_80E7588(u32 action, u32 handler) {
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the screen-dimming sequence: dim the screen, draw the
 * chip name, run the panel-attack phase, then undim. CurAction is a byte offset
 * into the handler table. Registers and flags are left as the handler sets them. */
static void run_dim_screen_action_sub_80E7588(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u8 action = object->CurAction;
    u32 handler = LD32(A_off_80E759C + action);

    call_dim_screen_handler_sub_80E7588(action, handler);
}

/* sub_80E7588(r5 = battle object) */
Next sub_80E7588(void) {
    run_dim_screen_action_sub_80E7588(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildAttack_80E7600 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E7600;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E7600 call_object_spawnType4_sub_80E7600(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E7600){ R4, R5, R6, R7 };
}

/* Spawn type-4 battle object 0x5E at a panel, as a child of `parent`.
 * The child copies the parent's alliance and facing, and takes the given damage word and chip ID.
 * Returns the new object, or 0 if none could be spawned.
 * *r1Out is what the original leaves in r1: the copied alliance/facing halfword,
 * or panelX if nothing was spawned. */
static u32 spawn_child_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                     u32 spawnArg4, u32 parent_addr, u32 damage, u32 chipId,
                                     u32 *r1Out) {
    BattleObject *parent = G(BattleObject, parent_addr);
    u32 child = call_object_spawnType4_sub_80E7600(0x5E, panelY, element, spawnArg3, spawnArg4).r5;

    *r1Out = panelX;
    if (child != 0) {
        G(BattleObject, child)->PanelX = panelX;
        G(BattleObject, child)->PanelY = panelY;
        G(BattleObject, child)->Element = element;
        G(BattleObject, child)->RelatedObject1Ptr = parent_addr;

        u16 allianceAndFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, child)->AllianceAndDirectionFlip = allianceAndFlip;
        *r1Out = allianceAndFlip;

        G(BattleObject, child)->DamageAndStaminaDamageCounterDisabler = damage;
        ST32(child + oBattleObject_ChipID, chipId);
    }
    return child;
}

/* battleObject_spawnChildAttack_80E7600(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn args, r5 = parent,
 *             r6 = damage word, r7 = chip ID) -> r0 = new object or 0, flags set from it */
Next battleObject_spawnChildAttack_80E7600(void) {
    u32 panelY = R1, element = R2, parent = R5, r1Result;
    R0 = spawn_child_attack_object(R0, R1, R2, R3, R4, R5, R6, R7, &r1Result);
    R1 = r1Result;
    R2 = panelY;      /* the original pops the entry r1, r2 into r2, r3 */
    R3 = element;
    R5 = parent;
    SET_FLAGS_ADD(R0, 0);   /* mov r0, r5 */
    RETURN_TO_CALLER();
}

/* ── t4_0x5f_80E7624 ── */
/* Call one state handler through its code address. The handler gets the state offset in r0
 * and its own address in r1, as the original dispatch leaves them. */
static void call_state_handler_t4_0x5f_80E7624(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of a time freeze chip object:
 * time freeze begin -> chip name screen -> time freeze end.
 * CurState is a byte offset into the handler table. */
static void update_timefreeze_chip(u32 obj) {
    u32 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E7638 + state);

    call_state_handler_t4_0x5f_80E7624(state, handler);
}

/* t4_0x5f_80E7624(r5 = battle object); registers and flags are left as the state handler sets them */
Next t4_0x5f_80E7624(void) {
    update_timefreeze_chip(R5);
    RETURN_TO_CALLER();
}

/* ── object_chipNameScreenStep ── */
/* Call a chip name screen phase handler through its code address.
 * The handler gets the action offset in r0 and its own address in r1, as in the
 * original dispatch; it reads the battle object from r5. */
static void call_chip_name_screen_phase(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run one frame of the chip name screen. The object's current action selects the phase:
 * dim the screen, draw the chip name, front panel phase, then undim the screen.
 * CurAction is already a byte offset into the handler table (0, 4, 8, 12). */
static void chip_name_screen_step(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E7658 + action);

    call_chip_name_screen_phase(action, handler);
}

/* object_chipNameScreenStep(r5 = battle object); outputs are whatever the phase handler leaves */
Next object_chipNameScreenStep(void) {
    chip_name_screen_step(R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x60_80E76F8 ── */
/* Call a state handler through its code address. The handler is entered with
 * r0 = state offset and r1 = its own address, as the original dispatcher leaves them. */
static void enter_state_handler(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of the object: run the handler for its current state
 * (0: battleObject_loadSpriteAndSetAnim_80E7718, 4: object_waitTimerThenFree, 8: object_freeMemory).
 * CurState is already a byte offset into the table of word pointers.
 * Registers and flags are left as the handler leaves them. */
static void update_object_by_state_t4_0x60_80E76F8(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E770C + state);

    enter_state_handler(state, handler);
}

/* t4_0x60_80E76F8(r5 = battle object) */
Next t4_0x60_80E76F8(void) {
    update_object_by_state_t4_0x60_80E76F8(R5);
    RETURN_TO_CALLER();
}

/* ── object_waitTimerThenFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_object_waitTimerThenFree;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_object_waitTimerThenFree call_object_freeMemory_object_waitTimerThenFree(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_object_waitTimerThenFree){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Flags to leave on return: C and V come from adding cv_lhs + cv_rhs,
 * then N and Z are taken from nz_value. */
typedef struct {
    u32 r0;
    u32 cv_lhs;
    u32 cv_rhs;
    u32 nz_value;
} WaitTimerResult;

/* Count down the object's timer (loaded from Param1 on the first frame) and
 * free the object once the timer runs out. */
static WaitTimerResult wait_timer_then_free(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    WaitTimerResult result;
    u32 timer;

    if (object->PhaseInitialized == 0) {
        object->Timer = object->Param1;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    }

    timer = object->Timer;
    object->Timer = timer - 1;

    if (timer >= 1) {
        /* Still waiting: flags of `timer - 1` (carry set, no overflow). */
        result.r0 = timer - 1;
        result.cv_lhs = 0xFFFFFFFF;
        result.cv_rhs = 1;
        result.nz_value = timer - 1;
    } else {
        /* Time's up: pass on what object_freeMemory returned, flags included. */
        call_object_freeMemory_result_object_waitTimerThenFree freed = call_object_freeMemory_object_waitTimerThenFree(object_addr);

        result.r0 = freed.r0;
        if (freed.v) {
            result.cv_lhs = freed.c ? 0x80000000 : 0x7FFFFFFF;
            result.cv_rhs = freed.c ? 0x80000000 : 1;
        } else {
            result.cv_lhs = freed.c ? 0xFFFFFFFF : 0;
            result.cv_rhs = freed.c ? 1 : 0;
        }
        result.nz_value = freed.z ? 0 : (freed.n ? 0x80000000 : 1);
    }
    return result;
}

/* object_waitTimerThenFree(r5 = object) -> r0, flags */
Next object_waitTimerThenFree(void) {
    WaitTimerResult result = wait_timer_then_free(R5);
    R0 = result.r0;
    SET_FLAGS_ADD(result.cv_lhs, result.cv_rhs);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── sub_80E7774 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 leftover_a, leftover_b, leftover_c, leftover_d;
    u32 new_object, leftover_e, leftover_f;
} call_object_spawnType4_result_sub_80E7774;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E7774 call_object_spawnType4_sub_80E7774(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E7774){ R1, R2, R3, R4, R5, R6, R7 };
}

enum { SPAWN_ID_80E7774 = 0x60 };

/* Spawn type-4 object 0x60, passing the four arguments through as its spawn arguments.
 * Returns the new object (the spawner hands it back as its new-object field). */
static u32 spawn_type4_object_60(u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    return call_object_spawnType4_sub_80E7774(SPAWN_ID_80E7774, arg1, arg2, arg3, arg4).new_object;
}

/* sub_80E7774(r1-r4 = spawn arguments) -> r0 = new object, r2 as the spawner left it, r5 unchanged */
Next sub_80E7774(void) {
    u32 caller_r5 = R5;
    R0 = spawn_type4_object_60(R1, R2, R3, R4);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedChildObject_80E7896 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7; } call_object_spawnType4_result_sub_80E7896;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E7896 call_object_spawnType4_sub_80E7896(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E7896){ R1, R2, R3, R5, R6, R7 };
}

/* Object type spawned by this routine */
enum { SPAWNED_TYPE4_ID_sub_80E7896 = 0x61 };

typedef struct {
    u32 object;   /* the spawned object, or 0 if none could be spawned */
    u32 r1;       /* parent's alliance/flip halfword, or what the spawner left if it failed */
} SpawnChildResult_sub_80E7896;

/* Spawn type 4 object #0x61 as a child of `parent`. The child is linked back to its parent
 * and takes the parent's alliance and facing direction. */
static SpawnChildResult_sub_80E7896 spawn_linked_child(u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E7896 spawn =
        call_object_spawnType4_sub_80E7896(SPAWNED_TYPE4_ID_sub_80E7896, arg1, arg2, arg3, arg4);
    SpawnChildResult_sub_80E7896 result;

    result.object = spawn.r5;
    result.r1 = spawn.r1;

    if (result.object != 0) {
        ST32(result.object + oBattleObject_RelatedObject1Ptr, parent_addr);
        result.r1 = parent->AllianceAndDirectionFlip;
        ST16(result.object + oBattleObject_AllianceAndDirectionFlip, result.r1);
    }
    return result;
}

/* battleObject_spawnLinkedChildObject_80E7896(r1..r4 = spawn arguments, r5 = parent object) -> r0 = child (or 0), flags set on r0 */
Next battleObject_spawnLinkedChildObject_80E7896(void) {
    u32 parent = R5;
    SpawnChildResult_sub_80E7896 child = spawn_linked_child(R1, R2, R3, R4, parent);
    R0 = child.object;
    R1 = child.r1;
    R5 = parent;                    /* the spawner overwrote r5; the caller expects it back */
    SET_FLAGS_ADD(child.object, 0); /* N/Z from the child pointer, C and V clear */
    RETURN_TO_CALLER();
}

/* ── battleObject_requestDespawnIfValid_80E78AE ── */
/* Value written to the object's state word to request that it be removed. */
enum {
    DESPAWN_REQUEST_STATE = 8
};

/* What battleObject_requestDespawnIfValid_80E78AE leaves behind: the passed-through value, and the value that last set N/Z. */
typedef struct {
    u32 outValue;
    u32 flagValue;
} SetWordResult;

/* Request the object's removal by setting its state word, if there is an object.
 * With a null object nothing is written and the incoming value is passed through unchanged. */
static SetWordResult request_object_despawn(BattleObject *object, u32 previousValue) {
    SetWordResult result;

    if (object == NULL) {
        result.outValue = previousValue;
        result.flagValue = 0;
        return result;
    }

    object->CurStateActionPhaseAndPhaseInitialized = DESPAWN_REQUEST_STATE;
    result.outValue = DESPAWN_REQUEST_STATE;
    result.flagValue = DESPAWN_REQUEST_STATE;
    return result;
}

/* battleObject_requestDespawnIfValid_80E78AE(r0 = object or null) -> r1, N/Z */
Next battleObject_requestDespawnIfValid_80E78AE(void) {
    SetWordResult result = request_object_despawn(G(BattleObject, R0), R1);
    R1 = result.outValue;
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── t4_0x62_80E78BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpriteTimestop_result_t4_0x62_80E78BC;
/* register form: generated wrapper: object_updateSpriteTimestop has no typed C interface yet */
static inline call_object_updateSpriteTimestop_result_t4_0x62_80E78BC call_object_updateSpriteTimestop_t4_0x62_80E78BC(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteTimestop);
    return (call_object_updateSpriteTimestop_result_t4_0x62_80E78BC){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Call one of the object's state handlers through its code address.
 * The handler is entered with r0 = state offset and r1 = its own address. */
static void call_state_handler_t4_0x62_80E78BC(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of this type-4 object: run the handler for its current state
 * (battleObject_setupTimedSpriteState_80E78E0, battle_updateTimedDespawn or object_freeMemory), then update
 * its sprite, respecting timestop. */
static void update_object(u32 object) {
    /* CurState is a byte offset into the table of handler pointers */
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E78D4 + state);

    call_state_handler_t4_0x62_80E78BC(state, handler);
    call_object_updateSpriteTimestop_t4_0x62_80E78BC(object);
}

/* t4_0x62_80E78BC(r5 = object); registers and flags are left as the sprite update leaves them */
Next t4_0x62_80E78BC(void) {
    update_object(R5);
    RETURN_TO_CALLER();
}

/* ── battle_updateTimedDespawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result_battle_updateTimedDespawn;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battle_updateTimedDespawn call_battle_isBattleOver_battle_updateTimedDespawn(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battle_updateTimedDespawn){ R0, R1, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battle_updateTimedDespawn;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battle_updateTimedDespawn call_object_freeMemory_battle_updateTimedDespawn(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battle_updateTimedDespawn){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* r0 plus the exit flags, encoded so the adapter can set them without branching:
 * C and V are those of (addA + addB), N and Z are those of nzValue. */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 addA;
    u32 addB;
} TimedDespawnResult;

/* Operand pair whose ADD produces the given carry and overflow flags. */
static void encode_carry_overflow_battle_updateTimedDespawn(TimedDespawnResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->addA = 0x80000000;
        result->addB = 0x80000000;
    } else if (carry) {
        result->addA = 0xFFFFFFFF;
        result->addB = 1;
    } else if (overflow) {
        result->addA = 0x7FFFFFFF;
        result->addB = 1;
    } else {
        result->addA = 0;
        result->addB = 0;
    }
}

/* Count down a battle object's lifetime and free it once the timer runs out,
 * or immediately if the battle is over. */
static TimedDespawnResult update_timed_despawn(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    TimedDespawnResult result;

    if (call_battle_isBattleOver_battle_updateTimedDespawn().r0 == 0) {
        u32 timeLeft = object->Timer - 1;
        object->Timer = timeLeft;

        if ((s32)timeLeft > 0) {
            /* Still alive: flags are those of the decrement (no borrow, no overflow). */
            result.r0 = timeLeft;
            result.nzValue = timeLeft;
            encode_carry_overflow_battle_updateTimedDespawn(&result, true, false);
            return result;
        }
    }

    /* Despawn: r0 and flags are whatever freeing the object left behind. */
    call_object_freeMemory_result_battle_updateTimedDespawn freed = call_object_freeMemory_battle_updateTimedDespawn(object_addr);
    result.r0 = freed.r0;
    if (freed.z)
        result.nzValue = 0;
    else if (freed.n)
        result.nzValue = 0x80000000;
    else
        result.nzValue = 1;
    encode_carry_overflow_battle_updateTimedDespawn(&result, freed.c, freed.v);
    return result;
}

/* battle_updateTimedDespawn(r5 = battle object) -> r0, nz, c, v */
Next battle_updateTimedDespawn(void) {
    TimedDespawnResult result = update_timed_despawn(R5);
    R0 = result.r0;
    SET_FLAGS_ADD(result.addA, result.addB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── sub_80E7942 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E7942;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E7942 call_object_spawnType4_sub_80E7942(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E7942){ R3, R4, R5, R6, R7 };
}

#define SUB_80E7942_OBJECT_ID 0x62

/* Spawn type-4 object 0x62 on panel (panelX, panelY), with the same alliance and
 * facing as the parent object. spawnArg2..4 are passed through to the spawner.
 * Returns the value left in r3: the copied alliance/flip halfword, or the
 * spawner's r3 if no object could be spawned. */
static u32 spawn_type4_object_on_panel(u32 panelX, u32 panelY, u32 spawnArg2,
                                       u32 spawnArg3, u32 spawnArg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    /* the spawner takes the parent in r5 and returns the new object there */
    call_object_spawnType4_result_sub_80E7942 spawned =
        call_object_spawnType4_sub_80E7942(SUB_80E7942_OBJECT_ID, panelY, spawnArg2, spawnArg3, spawnArg4);
    u32 object = spawned.r5;

    if (object == 0)
        return spawned.r3;

    G(BattleObject, object)->PanelX = panelX;
    G(BattleObject, object)->PanelY = panelY;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    G(BattleObject, object)->AllianceAndDirectionFlip = allianceAndFlip;
    return allianceAndFlip;
}

/* sub_80E7942(r0 = panel X, r1 = panel Y, r2-r4 = spawn arguments, r5 = parent object)
 * -> r1 = panel X, r2 = panel Y, r3, r5 = parent object; r6, r7 as the spawner leaves them */
Next sub_80E7942(void) {
    u32 panelX = R0;
    u32 panelY = R1;
    u32 parent = R5;
    R3 = spawn_type4_object_on_panel(panelX, panelY, R2, R3, R4, parent);
    R1 = panelX;
    R2 = panelY;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── sub_80E7BD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5, r6, r7; } call_object_spawnType4_result_sub_80E7BD8;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E7BD8 call_object_spawnType4_sub_80E7BD8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E7BD8){ R2, R3, R5, R6, R7 };
}

#define SPAWN_TYPE4_ID_sub_80E7BD8 0x64

/* Spawn type-4 object 0x64 as a child of `parent`. The child keeps a link back to
 * its parent and takes the parent's alliance and facing direction.
 * Returns the new object, or 0 if none could be spawned. */
static u32 spawn_child_object_sub_80E7BD8(u32 parent_addr, u32 r1, u32 r2, u32 r3, u32 r4) {
    BattleObject *parent = G(BattleObject, parent_addr);
    u32 child = call_object_spawnType4_sub_80E7BD8(SPAWN_TYPE4_ID_sub_80E7BD8, r1, r2, r3, r4).r5;

    if (child != 0) {
        G(BattleObject, child)->RelatedObject1Ptr = parent_addr;
        G(BattleObject, child)->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    }
    return child;
}

/* sub_80E7BD8(r1-r4 = spawn arguments, r5 = parent object) -> r0 = child object or 0 */
Next sub_80E7BD8(void) {
    u32 parent = R5;
    R0 = spawn_child_object_sub_80E7BD8(parent, R1, R2, R3, R4);
    R5 = parent;    /* the spawn call returns the child in r5; give the caller its own back */
    RETURN_TO_CALLER();
}

/* ── object_delete ── */
/* Word at +8 of a battle object: CurState, CurAction, CurPhase and CurPhaseInitialized.
 * Writing it whole sets the state and resets the other three to zero. */
#define OBJECT_STATE_DELETE 8 /* state 8: deleted/free */

/* Put an object into its delete state; a null object is ignored. */
static void delete_object(BattleObject *object) {
    if (object != NULL)
        object->CurStateActionPhaseAndPhaseInitialized = OBJECT_STATE_DELETE;
}

/* object_delete(r0 = object) */
Next object_delete(void) {
    delete_object(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── t4_0x65_80E7BFC ── */
/* Call one state handler through its code address. The handler is entered with
 * r0 = state and r1 = its own address, as the original leaves them. */
static void call_state_handler_t4_0x65_80E7BFC(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of a time-freeze chip's object: begin the freeze,
 * update the chip name display, or end the freeze. */
static void update_timefreeze_object_t4_0x65_80E7BFC(u32 object) {
    /* CurState is a byte offset into the table (0, 4, 8) */
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E7C10 + state);

    call_state_handler_t4_0x65_80E7BFC(state, handler);
}

/* t4_0x65_80E7BFC(r5 = battle object); results are whatever the state handler leaves */
Next t4_0x65_80E7BFC(void) {
    update_timefreeze_object_t4_0x65_80E7BFC(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E7CA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E7CA8;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E7CA8 call_object_spawnType4_sub_80E7CA8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E7CA8){ R4, R5, R6, R7 };
}

#define SPAWNED_OBJECT_ID_sub_80E7CA8 0x65

typedef struct {
    u32 object;   /* spawned type-4 object, 0 if none was free */
    u32 r1;       /* parent's alliance/flip if spawned, else panelX */
    u32 panelY;
    u32 element;
    u32 parent;
} SpawnChildResult_sub_80E7CA8;

/* Spawn type-4 object 0x65 as a child of `parent` and set up its panel, element,
 * side, damage and chip ID. spawnArg3 and spawnArg4 are only passed to the spawner. */
static SpawnChildResult_sub_80E7CA8 spawn_child_object_65(u32 panelX, u32 panelY, u32 element,
                                              u32 spawnArg3, u32 spawnArg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E7CA8 spawned =
        call_object_spawnType4_sub_80E7CA8(SPAWNED_OBJECT_ID_sub_80E7CA8, panelY, element, spawnArg3, spawnArg4);
    u32 object = spawned.r5;
    SpawnChildResult_sub_80E7CA8 result = { object, panelX, panelY, element, parent_addr };

    if (object != 0) {
        u16 allianceAndFlip;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        allianceAndFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = allianceAndFlip;
        result.r1 = allianceAndFlip;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
    }
    return result;
}

/* sub_80E7CA8(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object or 0 (flags set on it) */
Next sub_80E7CA8(void) {
    SpawnChildResult_sub_80E7CA8 result = spawn_child_object_65(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0);
    RETURN_TO_CALLER();
}

/* ── cornfiestaObject_80E7E9C ── */
/* Run one state handler of the Cornfiesta object through its code address.
 * The handler is entered with r0 = state offset and r1 = its own address, as in the original. */
static void call_cornfiesta_state(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of the Cornfiesta time-freeze object: dispatch on its current state
 * (0: time freeze begins, 4: the attack itself, 8: time freeze ends). */
static void update_cornfiesta_object(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 state = object->CurState;   /* byte offset into the handler table */
    u32 handler = LD32(A_off_80E7EB0 + state);

    call_cornfiesta_state(state, handler);
}

/* cornfiestaObject_80E7E9C(r5 = battle object); outputs are whatever the state handler leaves */
Next cornfiestaObject_80E7E9C(void) {
    update_cornfiesta_object(R5);
    RETURN_TO_CALLER();
}

/* ── cornfiestaObject_dispatchActionPhase_80E7EBC ── */
/* Call one action handler. It is entered with r0 = action offset and r1 = its own
 * address, and whatever it leaves in the registers and flags goes back to our caller. */
static void call_action_handler_sub_80E7EBC(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the screen-dimming sequence: dim the screen, show the chip
 * name, run the init phase or advance, then undim. CurAction is a byte offset into
 * the handler table (a multiple of 4). */
static void run_dim_screen_action_sub_80E7EBC(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E7ED0 + action);

    call_action_handler_sub_80E7EBC(action, handler);
}

/* cornfiestaObject_dispatchActionPhase_80E7EBC(r5 = battle object) */
Next cornfiestaObject_dispatchActionPhase_80E7EBC(void) {
    run_dim_screen_action_sub_80E7EBC(R5);
    RETURN_TO_CALLER();
}

/* ── object_spawnBattleChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_object_spawnBattleChip;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_object_spawnBattleChip call_object_spawnType4_object_spawnBattleChip(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_object_spawnBattleChip){ R4, R5, R6, R7 };
}

#define BATTLE_CHIP_OBJECT_INDEX 0x68

typedef struct {
    u32 object;   /* spawned chip object, 0 if no slot was free */
    u32 r1;       /* parent's alliance if spawned, else the entry panelX */
    u32 panelY;
    u32 element;
    u32 parent;
} SpawnedBattleChip;

/* Spawn the object for a battle chip used by `parent` and fill in its position,
 * element, owner, damage and chip ID. The damage and chip ID arrive in r6/r7. */
static SpawnedBattleChip spawn_battle_chip(u32 panelX, u32 panelY, u32 element,
                                           u32 r3, u32 r4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    SpawnedBattleChip result;
    call_object_spawnType4_result_object_spawnBattleChip spawn =
        call_object_spawnType4_object_spawnBattleChip(BATTLE_CHIP_OBJECT_INDEX, panelY, element, r3, r4);
    u32 object = spawn.r5;

    result.object = object;
    result.r1 = panelX;
    result.panelY = panelY;
    result.element = element;
    result.parent = parent_addr;

    if (object != 0) {
        u8 alliance;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;
        alliance = parent->Alliance;
        G(BattleObject, object)->Alliance = alliance;
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawn.r6;
        ST32(object + oBattleObject_ChipID, spawn.r7);
        result.r1 = alliance;
    }
    return result;
}

/* object_spawnBattleChip(r0 = panelX, r1 = panelY, r2 = element, r5 = parent,
 *                        r6 = damage, r7 = chip ID) -> r0 = object, Z set if none */
Next object_spawnBattleChip(void) {
    SpawnedBattleChip chip = spawn_battle_chip(R0, R1, R2, R3, R4, R5);
    R0 = chip.object;
    R1 = chip.r1;
    R2 = chip.panelY;    /* the original pops its saved r0-r2 into r1-r3 */
    R3 = chip.element;
    R5 = chip.parent;
    SET_FLAGS_ADD(chip.object, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x69_80E7F38 ── */
/* Call a state handler through its code address. The original leaves the state
 * offset in r0 and the handler address in r1 when it makes the call. */
static void call_state_handler_t4_0x69_80E7F38(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the snake arm time-freeze attack. CurState is a byte
 * offset into the handler table:
 *   0: object_timefreezeBegin
 *   4: battleObject_snakeArmStepAction
 *   8: object_timefreezeEnd */
static void run_snake_arm_state_t4_0x69_80E7F38(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E7F4C + state);

    call_state_handler_t4_0x69_80E7F38(state, handler);
}

/* t4_0x69_80E7F38(r5 = battle object); the other registers and flags are
 * passed through to the state handler and returned as it leaves them. */
Next t4_0x69_80E7F38(void) {
    run_snake_arm_state_t4_0x69_80E7F38(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Init ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnType4Init;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnType4Init call_object_spawnType4_battle_spawnType4Init(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnType4Init){ R4, R5, R6, R7 };
}

#define TYPE4_BATTLE_OBJECT_ID 0x69

/* What battle_spawnType4Init leaves in registers. */
typedef struct {
    u32 object;  /* the new type 4 object, or 0 if none could be spawned */
    u32 r1;      /* panelX on failure, else the parent's alliance/direction halfword */
    u32 panelY;
    u32 element;
    u32 parent;
} Type4Spawn;

/* Spawn type 4 battle object 0x69 on a panel and, if a slot was free, link it
 * to its parent, inheriting the parent's alliance and facing direction.
 * arg3 and arg4 are only passed through to object_spawnType4. */
static Type4Spawn spawn_type4_for_parent(u32 panelX, u32 panelY, u32 element,
                                         u32 arg3, u32 arg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_battle_spawnType4Init spawned =
        call_object_spawnType4_battle_spawnType4Init(TYPE4_BATTLE_OBJECT_ID, panelY, element, arg3, arg4);
    u32 object = spawned.r5;
    Type4Spawn result = { object, panelX, panelY, element, parent_addr };

    if (object != 0) {
        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        result.r1 = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = result.r1;

        /* damage word and chip ID come from the caller's r6 and r7 */
        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
    }
    return result;
}

/* battle_spawnType4Init(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *                       r6 = damage word, r7 = chip ID) -> r0 = new object (Z set if none) */
Next battle_spawnType4Init(void) {
    Type4Spawn spawn = spawn_type4_for_parent(R0, R1, R2, R3, R4, R5);
    R0 = spawn.object;
    R1 = spawn.r1;
    R2 = spawn.panelY;
    R3 = spawn.element;
    R5 = spawn.parent;
    SET_FLAGS_ADD(spawn.object, 0);
    RETURN_TO_CALLER();
}

/* ── dblHeroSetupObject_t4_0x6a_80E7FDC ── */
/* Run one state handler of the object. The handler receives the state offset in r0 and its own
 * address in r1, as the original dispatch leaves them; r5 still points to the object. */
static void call_state_handler_dblHeroSetupObject_t4_0x6a_80E7FDC(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Hero-setup effect object (type 4, 0x6A): dispatch on its current state.
 * States: time-freeze begin, the setup step (sub_80E7FFC), time-freeze end.
 * CurState is already a byte offset into the pointer table. */
static void update_hero_setup_object(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 state = object->CurState;
    u32 handler = LD32(A_off_80E7FF0 + state);

    call_state_handler_dblHeroSetupObject_t4_0x6a_80E7FDC(state, handler);
}

/* dblHeroSetupObject_t4_0x6a_80E7FDC(r5 = battle object); registers and flags are the handler's */
Next dblHeroSetupObject_t4_0x6a_80E7FDC(void) {
    update_hero_setup_object(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E7FFC ── */
/* Call a dim-screen state handler through its table entry.
 * r0 holds the action offset and r1 the handler address, as the original leaves them on entry. */
static void call_dim_screen_state(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the screen-dimming sequence for this battle object:
 * dim the screen, draw the chip name, the double hero spawn phase, or undim the screen.
 * CurAction is a byte offset into the handler table (0, 4, 8, 12). */
static void run_dim_screen_action_sub_80E7FFC(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E8010 + action);

    call_dim_screen_state(action, handler);
}

/* sub_80E7FFC(r5 = battle object); registers and flags come back as the handler leaves them */
Next sub_80E7FFC(void) {
    run_dim_screen_action_sub_80E7FFC(R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x6b_80E807C ── */
/* t4 battle-object state dispatcher (080E807C).
 *
 * The object pointer arrives in r5. The handler is picked from the jump table
 * at off_80E8090, indexed by the object's current-state byte, and is invoked
 * with the state in r0 while the object pointer stays in r5:
 *   state 0 -> battle_initSpriteObj, state 1 -> battle_updateAttachedSprite, state 2 -> object_freeMemory.
 * The dispatch is a tail call: the original pushes lr, calls the handler with
 * lr = 0x80E8088, and the pop {pc} there returns straight to this function's
 * caller, so whatever the handler leaves in r5 and r8-r12 is this function's
 * result. Those registers are never touched here, so they flow through. */

/* register form: the handler address comes from the state jump table and is
 * reached with mov lr, pc / bx r1, so it must be invoked via GUEST_CALL_ADDR;
 * the callee expects the state in r0 and its r5/r8-r12 results must pass
 * through unchanged to this function's caller. */
static u32 call_state_handler_t4_0x6b_80E807C(u32 handler, u32 state) {
    R0 = state;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Read the object's state byte, load the matching handler from the state
 * table (the raw byte is the word offset, exactly as ldr r1,[r1,r0] does),
 * and run it with the object pointer still in r5. */
static void run_t4_state_handler(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 state = object->CurState;
    u32 handler = LD32(A_off_80E8090 + state);
    call_state_handler_t4_0x6b_80E807C(handler, state);
}

/* r5 = object pointer. r5 and r8-r12 end as the state handler leaves them. */
Next t4_0x6b_80E807C(void) {
    run_t4_state_handler(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteObj ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battle_initSpriteObj;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_initSpriteObj call_sprite_load_battle_initSpriteObj(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_initSpriteObj){ R4, R5 };
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_initSpriteObj;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initSpriteObj call_sprite_loadAnimationData_battle_initSpriteObj(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initSpriteObj){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_initSpriteObj(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_initSpriteObj(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r4, r5; } call_sprite_update_result_battle_initSpriteObj;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_initSpriteObj call_sprite_update_battle_initSpriteObj(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_initSpriteObj){ R4, R5 };
}

typedef struct { u32 r5; } call_battle_updateAttachedSprite_result;
/* register form: generated wrapper: battle_updateAttachedSprite has no typed C interface yet */
static inline call_battle_updateAttachedSprite_result call_battle_updateAttachedSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_updateAttachedSprite);
    return (call_battle_updateAttachedSprite_result){ R5 };
}

/* Sets up a battle object's sprite: loads it, starts the animation given by
 * Param1, copies the position into the velocity fields, and marks the object
 * as initialized. The sprite calls may move the object pointer, so each
 * result's r5 is carried forward. Returns the (possibly updated) object pointer. */
static u32 init_sprite_obj(u32 obj) {
    obj = call_sprite_load_battle_initSpriteObj(0x80, 0x14, 7, obj).r5;
    obj = call_sprite_loadAnimationData_battle_initSpriteObj(obj).r5;
    call_sprite_noShadow_battle_initSpriteObj(obj);

    /* Start the animation named by Param1 and remember it in both anim fields. */
    u8 anim = G(BattleObject, obj)->Param1;
    G(BattleObject, obj)->CurAnim = anim;
    G(BattleObject, obj)->CurAnimCopy = anim;
    call_sprite_setAnimation_battle_initSpriteObj(anim, obj);

    obj = call_sprite_loadAnimationData_battle_initSpriteObj(obj).r5;
    obj = call_sprite_update_battle_initSpriteObj(obj).r5;

    /* Set bit 1 of the header flags. */
    G(ObjectHeader, obj)->Flags = G(ObjectHeader, obj)->Flags | OBJECT_FLAG_VISIBLE;

    /* Seed the velocities from the current position. */
    G(BattleObject, obj)->XVelocity = LD32(obj + oBattleObject_X);
    G(BattleObject, obj)->YVelocity = LD32(obj + oBattleObject_Y);
    G(BattleObject, obj)->ZVelocity = LD32(obj + oBattleObject_Z);

    /* Put the object into its update state. */
    G(BattleObject, obj)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return call_battle_updateAttachedSprite(obj).r5;
}

/* battle_initSpriteObj: r5 = battle object -> r5 */
Next battle_initSpriteObj(void) {
    R5 = init_sprite_obj(R5);
    RETURN_TO_CALLER();
}

/* ── battle_updateAttachedSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_sprite_getFrameParameters_result_battle_updateAttachedSprite;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_battle_updateAttachedSprite call_sprite_getFrameParameters_battle_updateAttachedSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_battle_updateAttachedSprite){ R0 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sprite_update_result_battle_updateAttachedSprite;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_updateAttachedSprite call_sprite_update_battle_updateAttachedSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_updateAttachedSprite){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_updateAttachedSprite: the attached sprite follows its parent. Its offset block
 * becomes the parent's offset plus this object's velocities, both 16-bit tick counters advance,
 * and the object is destroyed when its frame parameters have bit 0x80 set. */
static void update_attached_sprite(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    BattleObject *parent = G(BattleObject, obj->RelatedObject1Ptr);
    u32 parentOffset = (uintptr_t)parent + 0x34;
    u32 ownOffset = obj_addr + 0x34;

    /* Offset = parent's offset + velocity, per axis. */
    u32 x = LD32(parentOffset) + obj->XVelocity;
    u32 y = LD32(parentOffset + 4) + obj->YVelocity;
    u32 z = LD32(parentOffset + 8) + obj->ZVelocity;
    ST32(ownOffset, x);
    ST32(ownOffset + 4, y);
    ST32(ownOffset + 8, z);

    /* Advance the two 16-bit tick counters. */
    obj->Z16 = obj->Z16 + 1;
    obj->Y16 = obj->Y16 + 1;

    /* Frame parameters with bit 0x80 mean the sprite is finished: clear the
     * header's bit 1 and switch the object to the destroy state. */
    if (call_sprite_getFrameParameters_battle_updateAttachedSprite(obj_addr).r0 & 0x80) {
        u8 flags = obj->Flags;
        obj->Flags = flags & ~0x02;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    call_sprite_update_battle_updateAttachedSprite(obj_addr);
}

/* battle_updateAttachedSprite(r5 = object) -> r5 */
Next battle_updateAttachedSprite(void) {
    update_attached_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject6B_linkRelated_80E8124 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E8124;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E8124 call_object_spawnType4_sub_80E8124(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E8124){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Spawn battle object 0x6B and link the caller's object to it.
 *
 * r1-r4 are passed straight through to object_spawnType4; the spawner reports
 * the newly created object in its r5 result. When it did produce one, the
 * caller's r5 value (an existing battle object) is recorded in the new
 * object's RelatedObject1 slot. r5 itself is popped back unchanged, and the
 * spawner's other results (r2, r3, r6, r7) are simply left in place for the
 * caller. */
static u32 spawn_object_and_link_related(u32 a1, u32 a2, u32 a3, u32 a4, u32 related) {
    call_object_spawnType4_result_sub_80E8124 res = call_object_spawnType4_sub_80E8124(0x6B, a1, a2, a3, a4);

    if (res.r5 != 0)    /* the mov r0,r5 / beq check: skip the store if no object */
        ST32(res.r5 + oBattleObject_RelatedObject1Ptr, related);

    return related;     /* r5 is restored by the original's pop {r5} */
}

/* battle_spawnObject6B_linkRelated_80E8124 (r1-r4 = spawner arguments, r5 = object to link) -> r2 r3 r5 r6 r7 */
Next battle_spawnObject6B_linkRelated_80E8124(void) {
    R5 = spawn_object_and_link_related(R1, R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x6e_80E8268 ── */
/* Call a state handler through its code address. The handler receives the state
 * offset in r0 and its own address in r1, as the original leaves them. */
static void call_state_handler_t4_0x6e_80E8268(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of battle object type 4, 0x6E: run the handler for the
 * object's current state. CurState is a byte offset into the word table
 * (battleObject_initPeriodicDamageState_80E8288, battleObject_tickPeriodicDamageUnlessStopped_80E829E, object_freeMemory). */
static void run_object_state(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E827C + state);

    call_state_handler_t4_0x6e_80E8268(handler, state);
}

/* t4_0x6e_80E8268(r5 = battle object); registers and flags are left as the
 * state handler leaves them. */
Next t4_0x6e_80E8268(void) {
    run_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initPeriodicDamageState_80E8288 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_80E829E_result;
/* register form: generated wrapper: battleObject_tickPeriodicDamageUnlessStopped_80E829E has no typed C interface yet */
static inline call_sub_80E829E_result call_sub_80E829E(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(battleObject_tickPeriodicDamageUnlessStopped_80E829E);
    return (call_sub_80E829E_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OBJECT_NAME_ID_D3 0xD3

/* Give the battle object name ID 0xD3 with 1 HP, switch it to the update state,
 * then run battleObject_tickPeriodicDamageUnlessStopped_80E829E on it. Every result is whatever battleObject_tickPeriodicDamageUnlessStopped_80E829E leaves behind. */
static void init_one_hp_object(u32 r2, u32 r3, u32 r4, u32 object_addr, u32 r6, u32 r7,
                               u32 r8, u32 r9, u32 r11, u32 r12) {
    BattleObject *object = G(BattleObject, object_addr);
    object->NameID = OBJECT_NAME_ID_D3;
    object->HP = 1;
    object->MaxHP = 1;
    /* the word write also clears the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    call_sub_80E829E(r2, r3, r4, object_addr, r6, r7, r8, r9, r11, r12);
}

/* battleObject_initPeriodicDamageState_80E8288(r5 = battle object; r2-r12 are handed on to battleObject_tickPeriodicDamageUnlessStopped_80E829E) */
Next battleObject_initPeriodicDamageState_80E8288(void) {
    init_one_hp_object(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPeriodicDamageUnlessStopped_80E829E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 time_stop_bits, scratch_value; } call_battle_isTimeStop_result_sub_80E829E;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_sub_80E829E call_battle_isTimeStop_sub_80E829E(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_sub_80E829E){ R0, R1 };
}

/* register form: when the update is skipped, the caller gets the flags of the time-stop
 * check (TST of its result); only the guest flags can carry that, and the thin adapter
 * cannot branch to set them on this path only. */
static void leave_time_stop_flags(u32 time_stop_bits) {
    SET_FLAGS_NZ(time_stop_bits);
}

/* register form: the phase handler is looked up in the phase table (no struct: table of
 * handler addresses) and called through a code address, with the phase offset and the
 * handler address in its argument registers and the flags of the time-stop check; it
 * leaves its own nz/c/v flags for the caller, which no typed result can carry. */
static void call_phase_handler_sub_80E829E(u32 phase_offset, u32 time_stop_bits) {
    u32 handler = LD32(A_off_80E82B8 + phase_offset);
    R0 = phase_offset;
    R1 = handler;
    SET_FLAGS_NZ(time_stop_bits);
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase handler of a periodic element damage object,
 * unless time is stopped. */
static void run_periodic_element_damage(BattleObject *object) {
    u32 time_stop_bits = call_battle_isTimeStop_sub_80E829E().time_stop_bits;

    /* Periodic element damage is frozen during time stop. */
    if (time_stop_bits != 0) {
        leave_time_stop_flags(time_stop_bits);
        return;
    }

    /* CurPhase is a byte offset into the table: 0 = init, 4 = apply damage. */
    u8 phase_offset = object->CurPhase;
    call_phase_handler_sub_80E829E(phase_offset, time_stop_bits);
}

/* battleObject_tickPeriodicDamageUnlessStopped_80E829E(r5 = battle object) */
Next battleObject_tickPeriodicDamageUnlessStopped_80E829E(void) {
    run_periodic_element_damage(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateInitPeriodicElementDamage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_battle_statePeriodicElementDamage_result;
/* register form: generated wrapper: battle_statePeriodicElementDamage has no typed C interface yet */
static inline call_battle_statePeriodicElementDamage_result call_battle_statePeriodicElementDamage(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_statePeriodicElementDamage);
    return (call_battle_statePeriodicElementDamage_result){ R0, R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the periodic element damage state: set its two timers and phase,
 * then run the state's first frame right away. */
static void init_periodic_element_damage(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    object->Timer2 = BATTLE_OBJ_TIMER2_PERIODIC_TICK;
    object->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;

    /* The registers and flags this leaves behind are the function's results. */
    call_battle_statePeriodicElementDamage(object_addr);
}

/* battle_stateInitPeriodicElementDamage(r5 = battle object) */
Next battle_stateInitPeriodicElementDamage(void) {
    init_periodic_element_damage(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E8396 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E8396;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E8396 call_object_spawnType4_sub_80E8396(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E8396){ R1, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_setFieldBattleObject_800F614_result;
/* register form: generated wrapper: setFieldBattleObject_800F614 has no typed C interface yet */
static inline call_setFieldBattleObject_800F614_result call_setFieldBattleObject_800F614(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(setFieldBattleObject_800F614);
    return (call_setFieldBattleObject_800F614_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SPAWN_ID_0x6E 0x6E

typedef struct {
    u32 r2;             /* element on failure, else what the field registration left */
    u32 owner;          /* r5, restored after the spawn */
    u32 flagLhs;        /* flagLhs + flagRhs reproduces the final C and V flags */
    u32 flagRhs;
} SpawnResult80E8396;

/* Encode a C/V flag pair as the operands of an addition that produces it. */
static void encode_carry_overflow_sub_80E8396(SpawnResult80E8396 *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->flagLhs = 0x80000000;
        result->flagRhs = 0x80000000;
    } else if (carry) {
        result->flagLhs = 0xFFFFFFFF;
        result->flagRhs = 1;
    } else if (overflow) {
        result->flagLhs = 0x7FFFFFFF;
        result->flagRhs = 1;
    } else {
        result->flagLhs = 0;
        result->flagRhs = 0;
    }
}

/* Spawn type 4 object 0x6E for `owner`, give it an element, the owner's alliance
 * and the damage word, then register it on the field. */
static SpawnResult80E8396 spawn_owned_object_6e(u32 r1, u32 element, u32 r3, u32 r4,
                                                u32 owner_addr, u32 damage) {
    BattleObject *owner = G(BattleObject, owner_addr);
    SpawnResult80E8396 result;
    u32 object = call_object_spawnType4_sub_80E8396(SPAWN_ID_0x6E, r1, element, r3, r4).r5;

    result.owner = owner_addr;
    if (object == 0) {
        /* no free object slot */
        result.r2 = element;
        encode_carry_overflow_sub_80E8396(&result, false, false);
        return result;
    }

    G(BattleObject, object)->Element = element;
    u32 alliance = owner->Alliance;
    G(BattleObject, object)->Alliance = alliance;
    G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;

    call_setFieldBattleObject_800F614_result field =
        call_setFieldBattleObject_800F614(object, alliance, 1);
    result.r2 = field.r2;
    encode_carry_overflow_sub_80E8396(&result, field.c, field.v);
    return result;
}

/* sub_80E8396(r1, r2 = element, r3, r4, r5 = owner, r6 = damage) -> r2, r5, c, v */
Next sub_80E8396(void) {
    SpawnResult80E8396 result = spawn_owned_object_6e(R1, R2, R3, R4, R5, R6);
    R2 = result.r2;
    R5 = result.owner;
    SET_FLAGS_ADD(result.flagLhs, result.flagRhs);
    RETURN_TO_CALLER();
}

/* ── t4_0x70_80E857C ── */
/* Call a state handler through its code address. The handler receives the same
 * r0 (state offset) and r1 (its own address) as in the original dispatch, and
 * its results are left in the registers for our caller. */
static void call_state_handler_t4_0x70_80E857C(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of this battle object: run the handler for its current state.
 * CurState is a byte offset into the table:
 *   0: battleResetObjectActionState (init)
 *   4: sub_80E85A8                  (update)
 *   8: object_freeMemory            (destroy) */
static void update_object_by_state_t4_0x70_80E857C(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E8590 + state);

    call_state_handler_t4_0x70_80E857C(state, handler);
}

/* t4_0x70_80E857C(r5 = battle object); registers and flags come back as the handler leaves them */
Next t4_0x70_80E857C(void) {
    update_object_by_state_t4_0x70_80E857C(R5);
    RETURN_TO_CALLER();
}

/* ── battleResetObjectActionState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_80E85A8_result;
/* register form: generated wrapper: sub_80E85A8 has no typed C interface yet */
static inline call_sub_80E85A8_result call_sub_80E85A8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80E85A8);
    return (call_sub_80E85A8_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset a battle object's action state: set CurState to "update" and clear the
 * action, phase and phase-initialized bytes (all one word), then run
 * sub_80E85A8 on the object. */
static void reset_object_action_state(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    call_sub_80E85A8(object_addr);   /* its registers and flags are passed on to our caller */
}

/* battleResetObjectActionState(r5 = battle object) */
Next battleResetObjectActionState(void) {
    reset_object_action_state(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnType1BStrike ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnType1BStrike;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnType1BStrike call_object_spawnType4_battle_spawnType1BStrike(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnType1BStrike){ R4, R5, R6, R7 };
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

/* Registers the caller sees after spawning the strike */
typedef struct {
    u32 object;   /* new type-1 B-strike object, 0 if none could be spawned */
    u32 r1;       /* panelX if the spawn failed, else what the object initializer left */
    u32 element;  /* the element argument, handed back in r3 */
    u32 owner;    /* the caller's r5 object, restored */
} BStrikeSpawn;

/* Spawn the type-1 object 0x70 for a B-strike, set up its basic battle fields
 * from the caller's panel/element, and store the caller's r7 value in it. */
static BStrikeSpawn spawn_type1_b_strike(u32 panelX, u32 panelY, u32 element,
                                         u32 r3, u32 r4, u32 owner) {
    BStrikeSpawn result;
    call_object_spawnType4_result_battle_spawnType1BStrike spawned =
        call_object_spawnType4_battle_spawnType1BStrike(0x70, panelY, element, r3, r4);

    result.object = spawned.r5;
    result.r1 = panelX;
    result.element = element;
    result.owner = owner;

    if (result.object != 0) {
        result.r1 = call_BasicBattleObjectInitialize(result.object, panelX, panelY,
                                                     element, owner, spawned.r6).r1;
        ST32(result.object + (oBattleObject_ExtraVars + 0xC), spawned.r7);
    }
    return result;
}

/* battle_spawnType1BStrike(r0 = panelX, r1 = panelY, r2 = element, r3, r4, r5 = owner, r6, r7)
 *   -> r0 = object, r1, r3 = element, r5 = owner */
Next battle_spawnType1BStrike(void) {
    BStrikeSpawn spawn = spawn_type1_b_strike(R0, R1, R2, R3, R4, R5);
    R0 = spawn.object;
    R1 = spawn.r1;
    R3 = spawn.element;
    R5 = spawn.owner;
    RETURN_TO_CALLER();
}

/* ── object_restorePanelPositions ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r4, r5; } call_object_setPanelPosition_result;
/* register form: generated wrapper: object_setPanelPosition has no typed C interface yet */
static inline call_object_setPanelPosition_result call_object_setPanelPosition(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(object_setPanelPosition);
    return (call_object_setPanelPosition_result){ R1, R2, R4, R5 };
}

/* Value passed in r1 to the first object_setPanelPosition call; later calls
 * receive whatever the previous call left there. */
#define RESTORE_PANEL_ARG 2

/* Re-apply the three panel entries saved in the object's extra variables
 * (word 1, then word 2, then word 0). Does nothing without an object. */
static void restore_panel_positions(u32 object_addr, u32 r2, u32 r5) {
    BattleObject *object = G(BattleObject, object_addr);
    call_object_setPanelPosition_result result;

    if (object_addr == 0)
        return;

    result = call_object_setPanelPosition(
        LD32(object_addr + (oBattleObject_ExtraVars + 4)), RESTORE_PANEL_ARG, r2, r5);
    result = call_object_setPanelPosition(
        LD32(object_addr + (oBattleObject_ExtraVars + 8)), result.r1, result.r2, result.r5);
    call_object_setPanelPosition(
        LD32(object_addr + oBattleObject_ExtraVars), result.r1, result.r2, result.r5);
}

/* object_restorePanelPositions(r0 = object or 0, r2, r5) -> r5 (as left by the last call) */
Next object_restorePanelPositions(void) {
    restore_panel_positions(R0, R2, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType52CopyParams_80E862E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5; bool c, v; } call_battle_spawnType52_result;
/* register form: generated wrapper: battle_spawnType52 has no typed C interface yet */
static inline call_battle_spawnType52_result call_battle_spawnType52(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnType52);
    return (call_battle_spawnType52_result){ R0, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn a type-52 battle object that inherits this object's element, height,
 * parameters and damage value. The callee's results (r0, r3, r5 and the C/V
 * flags) are handed on unchanged to our caller. */
static void spawn_type52_from_object(u32 panel_x, u32 panel_y, u32 object_addr, u32 r7_arg) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 element = object->Element;
    u32 z = LD32(object_addr + oBattleObject_Z);
    u32 params = object->Params;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    call_battle_spawnType52(panel_x, panel_y, element, z, params, object_addr, damage, r7_arg);
}

/* battleObject_spawnType52CopyParams_80E862E(r0, r1 = passed to the spawn, r5 = battle object, r7 = passed to the spawn) */
Next battleObject_spawnType52CopyParams_80E862E(void) {
    u32 saved_r4 = R4, saved_r6 = R6;   /* the spawn's arguments overwrite these */
    spawn_type52_from_object(R0, R1, R5, R7);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── t4_0x71_80E8688 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpritePaused_result_t4_0x71_80E8688;
/* register form: generated wrapper: object_updateSpritePaused has no typed C interface yet */
static inline call_object_updateSpritePaused_result_t4_0x71_80E8688 call_object_updateSpritePaused_t4_0x71_80E8688(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpritePaused);
    return (call_object_updateSpritePaused_result_t4_0x71_80E8688){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run one state handler of this object through its code address.
 * The handler works on the object in r5; r0/r1 hold the state and the handler, as in the original. */
static void run_state_handler_t4_0x71_80E8688(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of battle object type 4, index 0x71:
 * run the handler for the current state (two behaviour states, then free the object),
 * then advance its sprite with the paused-aware update. */
static void update_object_0x71(u32 object) {
    /* CurState is a byte offset into the table of handler pointers. */
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E86A0 + state);

    run_state_handler_t4_0x71_80E8688(state, handler);
    call_object_updateSpritePaused_t4_0x71_80E8688(object);
}

/* t4_0x71_80E8688(r5 = battle object) */
Next t4_0x71_80E8688(void) {
    update_object_0x71(R5);
    RETURN_TO_CALLER();
}

/* ── setRelatedObject1FromR5 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType4_result_setRelatedObject1FromR5;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_setRelatedObject1FromR5 call_object_spawnType4_setRelatedObject1FromR5(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_setRelatedObject1FromR5){ R1, R2, R3, R4, R5, R6, R7 };
}

#define RELATED_OBJECT_SPAWN_ID 0x71

typedef struct {
    u32 object; /* spawned object, or 0 if none could be spawned */
    u32 r1;     /* the copied alliance/flip halfword, or what the spawner left in r1 */
} RelatedObjectSpawn;

/* Spawn type 4 object 0x71 as a child of `parent`: link it back to the parent
 * and give it the parent's alliance and facing direction. */
static RelatedObjectSpawn spawn_related_object(u32 r1, u32 r2, u32 r3, u32 r4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_setRelatedObject1FromR5 spawned =
        call_object_spawnType4_setRelatedObject1FromR5(RELATED_OBJECT_SPAWN_ID, r1, r2, r3, r4);
    RelatedObjectSpawn result;

    result.object = spawned.r5;
    result.r1 = spawned.r1;
    if (result.object != 0) {
        ST32(result.object + oBattleObject_RelatedObject1Ptr, parent_addr);
        result.r1 = parent->AllianceAndDirectionFlip;
        ST16(result.object + oBattleObject_AllianceAndDirectionFlip, result.r1);
    }
    return result;
}

/* setRelatedObject1FromR5(r1..r4 = spawn arguments, r5 = parent object) -> r0 = child or 0 */
Next setRelatedObject1FromR5(void) {
    u32 parent = R5;
    RelatedObjectSpawn spawn = spawn_related_object(R1, R2, R3, R4, parent);
    R0 = spawn.object;
    R1 = spawn.r1;
    R5 = parent; /* the spawner returns the child in r5; give the caller its own back */
    SET_FLAGS_ADD(spawn.object, 0); /* `mov r0, r5` clears C and V */
    RETURN_TO_CALLER();
}

/* ── ai_setAttackParamCooldown ── */
#define ATTACK_COOLDOWN_FRAMES 8

/* Set the cooldown in an AI attack's parameter block, if there is one.
 * *cooldown receives the value written and is left unchanged when there is no block.
 * Returns the value the caller's N/Z flags reflect: 0 for no block, else the cooldown. */
static u32 set_attack_param_cooldown(u32 attackParams, u32 *cooldown) {
    if (attackParams == 0)
        return 0;

    *cooldown = ATTACK_COOLDOWN_FRAMES;
    ST32(attackParams + 8, ATTACK_COOLDOWN_FRAMES);
    return ATTACK_COOLDOWN_FRAMES;
}

/* ai_setAttackParamCooldown(r0 = attack parameter block or 0) -> r1, nz */
Next ai_setAttackParamCooldown(void) {
    u32 cooldown = R1;
    u32 flagResult = set_attack_param_cooldown(R0, &cooldown);
    R1 = cooldown;
    SET_FLAGS_NZ(flagResult);
    RETURN_TO_CALLER();
}

/* ── t4_0x72_80E8794 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_updateSpritePaused_result_t4_0x72_80E8794;
/* register form: generated wrapper: object_updateSpritePaused has no typed C interface yet */
static inline call_object_updateSpritePaused_result_t4_0x72_80E8794 call_object_updateSpritePaused_t4_0x72_80E8794(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpritePaused);
    return (call_object_updateSpritePaused_result_t4_0x72_80E8794){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Call one of the object's state handlers through its code address.
 * The handler gets the state offset in r0 and its own address in r1, as the original leaves them. */
static void call_state_handler_t4_0x72_80E8794(u32 state_offset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of this type-4 object: run the handler for its current state
 * (init, update or free), then advance its sprite with the paused-aware updater. */
static void update_t4_0x72(u32 object) {
    u32 state_offset = LD8(object + oBattleObject_CurState);   /* byte offset into the handler table */
    u32 handler = LD32(A_off_80E87AC + state_offset);

    call_state_handler_t4_0x72_80E8794(state_offset, handler);
    call_object_updateSpritePaused_t4_0x72_80E8794(object);
}

/* t4_0x72_80E8794(r5 = battle object) */
Next t4_0x72_80E8794(void) {
    update_t4_0x72(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAllianceLinkedEffect_80E887C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E887C;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E887C call_object_spawnType4_sub_80E887C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E887C){ R1, R2, R3, R4, R5, R6, R7 };
}

#define SPAWN_ID_80E887C 0x72

typedef struct {
    u32 object;   /* the new type-4 object, or 0 if none could be spawned */
    u32 r1;       /* what is left in r1: the copied alliance/flip, or the spawner's r1 */
} SpawnChildResult_sub_80E887C;

/* Spawn type-4 object 0x72 as a child of `parent`: it points back to the parent
 * and takes over the parent's alliance and facing direction. */
static SpawnChildResult_sub_80E887C spawn_child_effect_sub_80E887C(u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E887C spawned =
        call_object_spawnType4_sub_80E887C(SPAWN_ID_80E887C, arg1, arg2, arg3, arg4);
    SpawnChildResult_sub_80E887C result;

    result.object = spawned.r5;
    result.r1 = spawned.r1;

    if (result.object != 0) {
        ST32(result.object + oBattleObject_RelatedObject1Ptr, parent_addr);
        result.r1 = parent->AllianceAndDirectionFlip;
        ST16(result.object + oBattleObject_AllianceAndDirectionFlip, result.r1);
    }
    return result;
}

/* battleObject_spawnAllianceLinkedEffect_80E887C(r1-r4 = spawn arguments, r5 = parent object) -> r0 = new object or 0 */
Next battleObject_spawnAllianceLinkedEffect_80E887C(void) {
    u32 parent = R5;
    SpawnChildResult_sub_80E887C child = spawn_child_effect_sub_80E887C(R1, R2, R3, R4, parent);
    R0 = child.object;
    R1 = child.r1;
    R5 = parent;   /* the spawner leaves the new object in r5; give the caller its own back */
    RETURN_TO_CALLER();
}

/* ── sub_80E8894 ── */
enum {
    OBJECT_STATE_DESTROY_sub_80E8894 = 8  /* CurState = destroy; the other three bytes are cleared */
};

typedef struct {
    u32 stateWord;   /* the state value written, or the caller's value if there is no object */
    u32 flagValue;   /* value the N/Z flags reflect */
} DestroyObjectResult;

/* Send an object to its destroy state, if there is one (object may be null). */
static DestroyObjectResult destroy_object_if_present(BattleObject *object, u32 previousStateWord) {
    DestroyObjectResult result;

    if (object == NULL) {
        result.stateWord = previousStateWord;
        result.flagValue = 0;
        return result;
    }

    object->CurState = OBJECT_STATE_DESTROY_sub_80E8894;
    object->CurAction = 0;
    object->CurPhase = 0;
    object->PhaseInitialized = 0;
    result.stateWord = OBJECT_STATE_DESTROY_sub_80E8894;
    result.flagValue = OBJECT_STATE_DESTROY_sub_80E8894;
    return result;
}

/* sub_80E8894(object or null) -> state word, nz */
Next sub_80E8894(void) {
    DestroyObjectResult result = destroy_object_if_present(G(BattleObject, R0), R1);
    R1 = result.stateWord;
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── t4_0x76_80E8B00 ── */
/* Call a state handler through its code address. The handler gets the state offset in r0
 * and its own address in r1, as in the original; whatever it leaves in the registers and
 * flags passes straight through to our caller. */
static void call_state_handler_t4_0x76_80E8B00(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Time-freeze attack object: run the handler for its current state
 * (begin the time freeze, perform the action, end the time freeze).
 * CurState is already a byte offset into the table of handler pointers. */
static void update_timefreeze_object_t4_0x76_80E8B00(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);

    call_state_handler_t4_0x76_80E8B00(state, LD32(A_off_80E8B14 + state));
}

/* t4_0x76_80E8B00(r5 = battle object) */
Next t4_0x76_80E8B00(void) {
    update_timefreeze_object_t4_0x76_80E8B00(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezeAction_80E8B20 ── */
/* Call one step of the screen-dimming sequence through its code address.
 * The handler receives the action offset in r0 and its own address in r1, as in the original;
 * whatever it leaves in the registers and flags is passed on to our caller. */
static void call_dim_screen_step_sub_80E8B20(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of a screen-dimming object: dim the screen, draw the chip name,
 * sub_80E8B44, then undim. CurAction is already a byte offset into the handler table. */
static void run_dim_screen_action_sub_80E8B20(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u8 action = object->CurAction;
    u32 handler = LD32(A_off_80E8B34 + action);

    call_dim_screen_step_sub_80E8B20(action, handler);
}

/* battleObject_dispatchTimeFreezeAction_80E8B20(r5 = battle object); outputs are those of the dispatched handler */
Next battleObject_dispatchTimeFreezeAction_80E8B20(void) {
    run_dim_screen_action_sub_80E8B20(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E8B44 ── */
/* Call one phase handler. It receives the phase offset in r0 and its own address in r1,
 * and leaves its results in the registers and flags for our caller. */
static void call_phase_handler_sub_80E8B44(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle object's current phase.
 * CurPhase is a byte offset into the handler table (0, 4 or 8):
 *   0: sub_80E8B64, 4: sub_80E8B70, 8: battle_waitTimerThenSetPhase4 */
static void run_current_phase_sub_80E8B44(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 phase = object->CurPhase;
    u32 handler = LD32(A_off_80E8B58 + phase);

    call_phase_handler_sub_80E8B44(phase, handler);
}

/* sub_80E8B44(r5 = battle object) */
Next sub_80E8B44(void) {
    run_current_phase_sub_80E8B44(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E8B64 ── */
/* Switch the battle object to phase 8 with a 16-frame Timer2.
 * The halfword write also clears the phase-initialized byte, so the new phase
 * runs its setup. Returns the phase value, which the original leaves in r0. */
static u32 start_timed_phase(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    const u16 duration = 0x10;
    const u16 next_phase = 8;

    obj->Timer2 = duration;
    obj->CurPhaseAndPhaseInitialized = next_phase;
    return next_phase;
}

/* sub_80E8B64(r5 = battle object) -> r0, nz */
Next sub_80E8B64(void) {
    R0 = start_timed_phase(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_waitTimerThenSetPhase4 ── */
typedef struct {
    u32 timerBefore; /* timer value before this tick (drives C and V) */
    u32 timerAfter;  /* decremented timer, or the new phase value 4 */
} WaitTimerResult_battle_waitTimerThenSetPhase4;

/* Count down the battle object's timer by one frame. Once it drops below zero,
 * switch to phase 4 (which also clears the phase-initialized byte). */
static WaitTimerResult_battle_waitTimerThenSetPhase4 wait_timer_then_set_phase4(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    WaitTimerResult_battle_waitTimerThenSetPhase4 result;

    result.timerBefore = obj->Timer;
    result.timerAfter = result.timerBefore - 1;
    obj->Timer = result.timerAfter;

    if ((s32)result.timerAfter < 0) {
        result.timerAfter = 4;
        obj->CurPhaseAndPhaseInitialized = result.timerAfter;
    }
    return result;
}

/* battle_waitTimerThenSetPhase4(battle object) -> timer result, flags */
Next battle_waitTimerThenSetPhase4(void) {
    WaitTimerResult_battle_waitTimerThenSetPhase4 result = wait_timer_then_set_phase4(R5);
    R0 = result.timerAfter;
    SET_FLAGS_CMP(result.timerBefore, 1); /* C and V come from the timer decrement */
    SET_FLAGS_NZ(R0);                     /* N and Z follow the value left in the result */
    RETURN_TO_CALLER();
}

/* ── object_spawnType76WithFields ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_object_spawnType76WithFields;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_object_spawnType76WithFields call_object_spawnType4_object_spawnType76WithFields(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_object_spawnType76WithFields){ R4, R5, R6, R7 };
}

enum { OBJECT_TYPE76_ID = 0x76 };

typedef struct {
    u32 object;   /* the spawned object, or 0 if none was free */
    u32 r1;       /* parent's alliance/flip halfword if spawned, else panelX */
    u32 panelY;
    u32 element;
    u32 parent;
} SpawnType76Result;

/* Spawn a type-4 object with ID 0x76, place it on the given panel and
 * link it to its parent, inheriting the parent's alliance and facing. */
static SpawnType76Result spawn_type76_with_fields(u32 panelX, u32 panelY, u32 element,
                                                  u32 spawnArg3, u32 spawnArg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_object_spawnType76WithFields spawned =
        call_object_spawnType4_object_spawnType76WithFields(OBJECT_TYPE76_ID, panelY, element, spawnArg3, spawnArg4);
    u32 object = spawned.r5;
    SpawnType76Result result = { object, panelX, panelY, element, parent_addr };

    if (object != 0) {
        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        result.r1 = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = result.r1;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);
    }
    return result;
}

/* object_spawnType76WithFields(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 * r5 = parent, r6 = damage, r7 = chip ID) -> r0 = new object or 0; Z set if none */
Next object_spawnType76WithFields(void) {
    SpawnType76Result result = spawn_type76_with_fields(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0);
    RETURN_TO_CALLER();
}

/* ── sub_80E8BE2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; } call_battle_setObjectFlag10Param24_result;
/* register form: generated wrapper: battle_setObjectFlag10Param24 has no typed C interface yet */
static inline call_battle_setObjectFlag10Param24_result call_battle_setObjectFlag10Param24(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_setObjectFlag10Param24);
    return (call_battle_setObjectFlag10Param24_result){ R1, R2, R3, R5 };
}

/* 120.0 in 16.16 fixed point: the third coordinate (height) handed to the callee. */
#define SPAWN_HEIGHT (0x78 << 16)

/* Call battle_setObjectFlag10Param24 on behalf of a battle object, using the object's element and
 * its damage word plus the halfword saved in Z16Save. posX, posY and param are passed through
 * from the caller (param moves from r2 to r4). */
static void set_object_param_from_battle_object(u32 posX, u32 posY, u32 param, u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 bonus = object->Z16Save;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler + bonus;
    u32 element = object->Element;

    call_battle_setObjectFlag10Param24(posX, posY, element, SPAWN_HEIGHT, param, object_addr, damage);
}

/* sub_80E8BE2(r0, r1, r2 = param, r5 = battle object); r4 and r6 are preserved */
Next sub_80E8BE2(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    set_object_param_from_battle_object(R0, R1, R2, R5);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── t4_0x78_80E8EE0 ── */
/* Call one state handler through its code address. The handler finds its object
 * in r5; r0 and r1 hold the state offset and handler address, as in the original. */
static void call_state_handler_t4_0x78_80E8EE0(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run this type-4 object's handler for its current state:
 * spawn the staggered children, run the (no-op) action, or free the object.
 * CurState is a byte offset into the table of handler pointers. */
static void update_staggered_spawner(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E8EF4 + state);

    call_state_handler_t4_0x78_80E8EE0(state, handler);
}

/* t4_0x78_80E8EE0(r5 = battle object) */
Next t4_0x78_80E8EE0(void) {
    update_staggered_spawner(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurActionNoop_80E8F5C ── */
/* Call a current-action handler through its code address. The original leaves the
 * action's table offset in r0 and the handler address in r1 for the callee. */
static void call_action_handler_battleObject_dispatchCurActionNoop_80E8F5C(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle object's current action. CurAction is a byte
 * offset into the table of handler pointers. The handler works on the same
 * object, which stays in r5. */
static void dispatch_cur_action(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 action = obj->CurAction;
    u32 handler = LD32(A_off_80E8F70 + action);

    call_action_handler_battleObject_dispatchCurActionNoop_80E8F5C(action, handler);
}

/* battleObject_dispatchCurActionNoop_80E8F5C(r5 = battle object) */
Next battleObject_dispatchCurActionNoop_80E8F5C(void) {
    dispatch_cur_action(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_doNothingAction_80E8F74 ── */
/* Empty stub in the original game: does nothing. */
static void do_nothing_80E8F74(void) {
}

/* battleObject_doNothingAction_80E8F74() */
Next battleObject_doNothingAction_80E8F74(void) {
    do_nothing_80E8F74();
    RETURN_TO_CALLER();
}

/* ── battle_linkBigEnemySubobject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7; } call_object_spawnType4_result_battle_linkBigEnemySubobject;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_linkBigEnemySubobject call_object_spawnType4_battle_linkBigEnemySubobject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_linkBigEnemySubobject){ R5, R7 };
}

#define BIG_ENEMY_SUBOBJECT_ID    0x78

/* Spawn the extra type-4 object belonging to a big enemy and attach it to its parent,
 * facing the same way and on the same side. Returns the new object, or 0 if the
 * spawn failed. */
static u32 link_big_enemy_subobject(u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    u32 child = call_object_spawnType4_battle_linkBigEnemySubobject(BIG_ENEMY_SUBOBJECT_ID, arg1, arg2, arg3, arg4).r5;

    if (child != 0) {
        G(BattleObject, child)->RelatedObject1Ptr = parent_addr;
        G(BattleObject, child)->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        G(ObjectHeader, child)->Flags = G(ObjectHeader, child)->Flags | (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
    }
    return child;
}

/* battle_linkBigEnemySubobject(r1..r4 = spawn arguments, r5 = parent object) -> r0 = child */
Next battle_linkBigEnemySubobject(void) {
    u32 parent = R5;
    R0 = link_big_enemy_subobject(R1, R2, R3, R4, parent);
    R5 = parent;    /* the spawn call leaves the child in r5; the caller keeps its parent */
    RETURN_TO_CALLER();
}

/* ── sprite_updateFlipsFromDirections ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sprite_updateFlipFromDirection_result;
/* register form: generated wrapper: sprite_updateFlipFromDirection has no typed C interface yet */
static inline call_sprite_updateFlipFromDirection_result call_sprite_updateFlipFromDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_updateFlipFromDirection);
    return (call_sprite_updateFlipFromDirection_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Update the sprite flip for each of the three entries this object holds at
 * +0x60, +0x64 and +0x68, based on each one's direction. */
static void update_flips_from_directions(u32 object) {
    call_sprite_updateFlipFromDirection(LD32(object + 0x60));
    call_sprite_updateFlipFromDirection(LD32(object + 0x64));
    call_sprite_updateFlipFromDirection(LD32(object + 0x68));
}

/* sprite_updateFlipsFromDirections(r0 = object); r0-r3 and the flags are
 * whatever the last sprite_updateFlipFromDirection call leaves behind. */
Next sprite_updateFlipsFromDirections(void) {
    /* The original's `mov r5, r0` clears C and V before the first call. */
    SET_FLAGS_ADD(R0, 0);
    update_flips_from_directions(R0);
    RETURN_TO_CALLER();
}

/* ── ai_freeAttackObjects ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_syncSpriteFlip_result;
/* register form: generated wrapper: object_syncSpriteFlip has no typed C interface yet */
static inline call_object_syncSpriteFlip_result call_object_syncSpriteFlip(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_syncSpriteFlip);
    return (call_object_syncSpriteFlip_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets of the three attack object pointers in the structure passed in r0. */
#define ATTACK_OBJECT_0 0x60
#define ATTACK_OBJECT_1 0x64
#define ATTACK_OBJECT_2 0x68

/* Sync the sprite flip of each of the three attack objects held by `ai`.
 * (Despite the label's name, nothing is freed here.) */
static void sync_attack_object_flips(u32 ai) {
    call_object_syncSpriteFlip(LD32(ai + ATTACK_OBJECT_0));
    call_object_syncSpriteFlip(LD32(ai + ATTACK_OBJECT_1));
    call_object_syncSpriteFlip(LD32(ai + ATTACK_OBJECT_2));
}

/* ai_freeAttackObjects(r0 = AI data); r0-r3 and flags are left by the last sync call */
Next ai_freeAttackObjects(void) {
    SET_FLAGS_ADD(R0, 0);   /* the original's `mov r5, r0` clears C and V before the calls */
    sync_attack_object_flips(R0);
    RETURN_TO_CALLER();
}

/* ── t4_0x7c_80E9120 ── */
/* register form: calls a state handler through its code address.
 * The handler receives r0 = state offset, r1 = handler address, and the
 * object pointer still in r5. Its registers and flags pass on to our caller. */
static void call_state_handler_t4_0x7c_80E9120(u32 state, u32 handler) {
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run one frame of this time-freeze object's current state:
 * begin (object_timefreezeBegin), active (sub_80E9140) or end
 * (object_timefreezeEnd). CurState is a byte offset into the handler table. */
static void update_timefreeze_state(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E9134 + state);

    call_state_handler_t4_0x7c_80E9120(state, handler);
}

/* t4_0x7c_80E9120(r5 = battle object) -> whatever the state handler leaves */
Next t4_0x7c_80E9120(void) {
    update_timefreeze_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E9140 ── */
/* Call one step of the sequence through its code address.
 * The step receives r0 = action offset and r1 = its own address, as in the original;
 * whatever it leaves in the registers and flags goes back to our caller. */
static void call_dim_screen_step_sub_80E9140(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the screen-dimming chip sequence: dim the screen,
 * draw the chip name, sub_80E9164, then undim.
 * CurAction is a byte offset into the handler table (0, 4, 8, 12). */
static void run_dim_screen_action_sub_80E9140(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E9154 + action);

    call_dim_screen_step_sub_80E9140(action, handler);
}

/* sub_80E9140(r5 = battle object) */
Next sub_80E9140(void) {
    run_dim_screen_action_sub_80E9140(R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x7f_80E9310 ── */
/* Call a state handler through its code address. The handler receives the state
 * offset in r0 and its own address in r1, as the original leaves them; whatever
 * it returns in registers and flags passes straight back to our caller. */
static void call_state_handler_t4_0x7f_80E9310(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the time-freeze object's state machine:
 * begin, active, or end. CurState is a byte offset into the handler table. */
static void run_timefreeze_state_t4_0x7f_80E9310(u32 obj) {
    u32 state = LD8(obj + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E9324 + state);

    call_state_handler_t4_0x7f_80E9310(state, handler);
}

Next t4_0x7f_80E9310(void) {
    run_timefreeze_state_t4_0x7f_80E9310(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runDimScreenPhase_80E9330 ── */
/* Call a phase handler through its code address. The handler receives the
 * table offset in r0 and its own address in r1, as the original leaves them. */
static void call_phase_handler_sub_80E9330(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of a screen-dimming attack object:
 * dim screen -> draw chip name -> attack-specific update -> undim screen.
 * CurAction is a byte offset into the handler table. */
static void run_dim_screen_phase_sub_80E9330(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 action = obj->CurAction;
    u32 handler = LD32(A_off_80E9344 + action);

    call_phase_handler_sub_80E9330(action, handler);
}

/* battleObject_runDimScreenPhase_80E9330(r5 = battle object); registers and flags are left as the handler returns them */
Next battleObject_runDimScreenPhase_80E9330(void) {
    run_dim_screen_phase_sub_80E9330(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objDispatchPhaseUpdate ── */
/* register form: the phase handler is reached through a code address, and the
 * dispatcher keeps r4/r6/r7 intact for its caller whatever the handler does with them.
 * The handler's r0-r3 and flags are left as the dispatcher's own results. */
static void call_phase_handler_battle_objDispatchPhaseUpdate(u32 phase, u32 handler) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run this frame's update for the battle object's current phase. CurPhase is a
 * byte offset into the handler table (0, 4, 8, 12). */
static void dispatch_phase_update_battle_objDispatchPhaseUpdate(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 phase = obj->CurPhase;
    u32 handler = LD32(A_off_80E9368 + phase);

    call_phase_handler_battle_objDispatchPhaseUpdate(phase, handler);
}

/* battle_objDispatchPhaseUpdate(r5 = battle object) */
Next battle_objDispatchPhaseUpdate(void) {
    dispatch_phase_update_battle_objDispatchPhaseUpdate(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_waitPhaseTimerThenAdvance_80E93F2 ── */
enum {
    WAIT_PHASE_INITIALIZED = 4,
    WAIT_FRAMES_sub_80E93F2 = 0x1E,
    WAIT_NEXT_PHASE = 0xC, /* stored with PhaseInitialized = 0 */
};

/* Object phase: wait WAIT_FRAMES_sub_80E93F2 frames, then switch to the next phase.
 * Returns the value the original leaves in r0.
 *
 * register form: the flags are set here because the first-call path must leave the
 * incoming C and V untouched while the countdown path replaces them, and a thin
 * adapter cannot choose between the two without branching. */
static u32 wait_then_advance_phase(u32 obj) {
    if (LD8(obj + oBattleObject_PhaseInitialized) == 0) {
        /* first frame of the phase: start the countdown */
        ST8(obj + oBattleObject_PhaseInitialized, WAIT_PHASE_INITIALIZED);
        ST16(obj + oBattleObject_Timer, WAIT_FRAMES_sub_80E93F2);
        SET_FLAGS_NZ(WAIT_FRAMES_sub_80E93F2); /* C and V unchanged */
        return WAIT_FRAMES_sub_80E93F2;
    }

    u32 timer = LD16(obj + oBattleObject_Timer);
    u32 remaining = timer - 1;
    ST16(obj + oBattleObject_Timer, remaining);
    SET_FLAGS_CMP(timer, 1);
    if ((s32)remaining > 0)
        return remaining;

    /* time is up: go to the next phase, uninitialized */
    ST16(obj + oBattleObject_CurPhaseAndPhaseInitialized, WAIT_NEXT_PHASE);
    SET_FLAGS_NZ(WAIT_NEXT_PHASE); /* C and V stay from the countdown */
    return WAIT_NEXT_PHASE;
}

/* battleObject_waitPhaseTimerThenAdvance_80E93F2(r5 = battle object) -> r0, flags */
Next battleObject_waitPhaseTimerThenAdvance_80E93F2(void) {
    R0 = wait_then_advance_phase(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E943E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E943E;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E943E call_object_spawnType4_sub_80E943E(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E943E){ R4, R5, R6, R7 };
}

/* Spawn a type-4 object (index 0x7F) on behalf of `parent`, placed on the given panel with
 * the given element, damage and chip ID. It takes the parent's alliance and facing.
 * Returns the new object, or 0 if none could be spawned. *r1Out is the value left in r1:
 * the copied alliance/facing halfword, or panelX if nothing was spawned. */
static u32 spawn_type4_attack(u32 panelX, u32 panelY, u32 element, u32 arg3, u32 arg4,
                              u32 parent_addr, u32 damage, u32 chipId, u32 *r1Out) {
    BattleObject *parent = G(BattleObject, parent_addr);
    u32 object = call_object_spawnType4_sub_80E943E(0x7F, panelY, element, arg3, arg4).r5;

    /* The spawner receives the caller's own r1-r3: panelY, element and arg3.
     * (r1 = panelY, r2 = element at the time of the call.) */
    *r1Out = panelX;
    if (object != 0) {
        u32 allianceAndFlip;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        allianceAndFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = allianceAndFlip;
        *r1Out = allianceAndFlip;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = damage;
        ST32(object + oBattleObject_ChipID, chipId);
    }
    return object;
}

/* sub_80E943E(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object or 0, Z set if none */
Next sub_80E943E(void) {
    u32 panelX = R0, panelY = R1, element = R2, parent = R5, r1Out,
        object = spawn_type4_attack(panelX, panelY, element, R3, R4, parent, R6, R7, &r1Out);
    R0 = object;
    R1 = r1Out;
    R2 = panelY;    /* the original pops its saved r0-r2 into r1-r3 */
    R3 = element;
    R5 = parent;    /* the spawner returns the new object in r5 */
    SET_FLAGS_ADD(object, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x80_80E9460 ── */
/* Call a state handler through its code address. The handler also sees the
 * state offset in r0 and its own address in r1, as the original leaves them. */
static void call_state_handler_t4_0x80_80E9460(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the battle object's current state:
 *   set the start panel X by alliance, then update while the battle is active,
 *   then free the object.
 * CurState is a byte offset into the handler table (0, 4, 8). */
static void run_battle_object_state(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E9474 + state);

    call_state_handler_t4_0x80_80E9460(state, handler);
}

/* t4_0x80_80E9460(r5 = battle object); registers and flags are left as the state handler leaves them */
Next t4_0x80_80E9460(void) {
    run_battle_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── battle_setStartPanelXByAlliance ── */
/* Starting columns for each side of the battle field. */
#define START_PANEL_X_ALLIANCE_0     6
#define START_PANEL_X_ALLIANCE_OTHER 1

/* Place a battle object in its side's starting column, reset its timer and
 * switch it to the update state (action, phase and phase-initialized cleared
 * by the same word write). Returns the state word; *alliance_out receives the
 * object's alliance. */
static u32 set_start_panel_x_by_alliance(BattleObject *object, u32 *alliance_out) {
    u32 alliance = object->Alliance;
    u32 panel_x = START_PANEL_X_ALLIANCE_0;

    if (alliance != 0)
        panel_x = START_PANEL_X_ALLIANCE_OTHER;

    object->PanelX = panel_x;
    object->Timer = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    *alliance_out = alliance;
    return CUR_STATE_UPDATE;
}

/* battle_setStartPanelXByAlliance(r5 = battle object) -> r0 = state word, r1 = alliance, nz */
Next battle_setStartPanelXByAlliance(void) {
    u32 alliance;
    R0 = set_start_panel_x_by_alliance(G(BattleObject, R5), &alliance);
    R1 = alliance;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_runUpdateIfBattleActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result_object_runUpdateIfBattleActive;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_object_runUpdateIfBattleActive call_battle_isBattleOver_object_runUpdateIfBattleActive(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_object_runUpdateIfBattleActive){ R0, R1, R3 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_object_runUpdateIfBattleActive;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_object_runUpdateIfBattleActive call_battle_isTimeStop_object_runUpdateIfBattleActive(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_object_runUpdateIfBattleActive){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_80E94B4_result;
/* register form: generated wrapper: battleObject_tickPanelSearchOrDestroy_80E94B4 has no typed C interface yet */
static inline call_sub_80E94B4_result call_sub_80E94B4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickPanelSearchOrDestroy_80E94B4);
    return (call_sub_80E94B4_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Value left in r0, plus a word whose sign and zeroness give the final N and Z flags. */
typedef struct {
    u32 r0;
    u32 flagValue;
} UpdateIfBattleActiveResult;

/* A word that reproduces the N/Z flags a callee returned with. */
static u32 value_with_flags(bool z, bool n) {
    if (z)
        return 0;
    return n ? 0x80000000u : 1u;
}

/* Run a battle object's update only while the battle is live: destroy the object
 * once the battle is over, and do nothing during time stop. */
static UpdateIfBattleActiveResult run_update_if_battle_active(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    UpdateIfBattleActiveResult result;

    if (call_battle_isBattleOver_object_runUpdateIfBattleActive().r0 != 0) {
        /* This also resets the action, phase and phase-initialized bytes. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        result.r0 = CUR_STATE_DESTROY;
        result.flagValue = CUR_STATE_DESTROY;
        return result;
    }

    call_battle_isTimeStop_result_object_runUpdateIfBattleActive timeStop = call_battle_isTimeStop_object_runUpdateIfBattleActive();
    if (!timeStop.z) {
        result.r0 = timeStop.r0;
        result.flagValue = value_with_flags(timeStop.z, timeStop.n);
        return result;
    }

    call_sub_80E94B4_result update = call_sub_80E94B4(object_addr);
    result.r0 = update.r0;
    result.flagValue = value_with_flags(update.z, update.n);
    return result;
}

/* object_runUpdateIfBattleActive(r5 = battle object) */
Next object_runUpdateIfBattleActive(void) {
    UpdateIfBattleActiveResult result = run_update_if_battle_active(R5);
    R0 = result.r0;
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── battle_spawnKind80InheritingElement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnKind80InheritingElement;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnKind80InheritingElement call_object_spawnType4_battle_spawnKind80InheritingElement(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnKind80InheritingElement){ R4, R5, R6, R7 };
}

/* What the original hands back besides the spawn call's own leftovers. */
typedef struct {
    u32 object;   /* spawned type-4 object, or 0 if none could be spawned */
    u32 r1;       /* parent's alliance/flip halfword, or the entry r0 if nothing spawned */
    u32 r2;       /* the entry r1 */
    u32 element;  /* element given to the child (the entry r2) */
    u32 parent;   /* the spawning object, kept across the call */
} SpawnKind80Result;

/* Spawn a type-4 object of kind 0x80 as a child of `parent`. The child takes the
 * given element, the damage word that the spawn call leaves in r6, and the
 * parent's alliance and facing direction. `r0_in` is only passed back in r1. */
static SpawnKind80Result spawn_kind80_inheriting_element(u32 r0_in, u32 r1, u32 element, u32 r3, u32 r4,
                                                          u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_battle_spawnKind80InheritingElement spawned = call_object_spawnType4_battle_spawnKind80InheritingElement(0x80, r1, element, r3, r4);
    SpawnKind80Result result;

    result.object = spawned.r5;
    result.r1 = r0_in;
    result.r2 = r1;
    result.element = element;
    result.parent = parent_addr;

    if (result.object != 0) {
        ST8(result.object + oBattleObject_Element, element);
        ST32(result.object + oBattleObject_RelatedObject1Ptr, parent_addr);
        ST32(result.object + oBattleObject_DamageAndStaminaDamageCounterDisabler, spawned.r6);

        result.r1 = parent->AllianceAndDirectionFlip;
        ST16(result.object + oBattleObject_AllianceAndDirectionFlip, result.r1);
    }
    return result;
}

/* battle_spawnKind80InheritingElement(r1, r2, r3, r4 = spawn arguments, r2 = element,
 * r5 = parent, r6) -> r0 = new object, Z set if the spawn failed */
Next battle_spawnKind80InheritingElement(void) {
    SpawnKind80Result result = spawn_kind80_inheriting_element(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0);
    RETURN_TO_CALLER();
}

/* ── nullsub_12 ── */
/* nullsub_12 (080E956E): empty routine. The original is a bare `mov pc, lr`,
 * so it does nothing and returns to its caller. */
void nullsub_12_body(void) {
    /* Intentionally empty. */
}

/* nullsub_12: no inputs, no outputs, no flags. */
Next nullsub_12(void) {
    nullsub_12_body();
    RETURN_TO_CALLER();
}

/* ── t4_0x84_80E9570 ── */
/* Call one state handler by address, with r0 = state and r1 = handler as the
 * original leaves them. Whatever the handler leaves in registers and flags
 * passes straight through to our caller. */
static void call_state_handler_t4_0x84_80E9570(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the time-freeze transformation sequence:
 * begin the time freeze, run the custom-screen transform, then end the freeze.
 * CurState is a byte offset into the handler table (0, 4, 8). */
static void run_timefreeze_transform_state(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E9584 + state);

    call_state_handler_t4_0x84_80E9570(state, handler);
}

/* t4_0x84_80E9570(r5 = battle object) */
Next t4_0x84_80E9570(void) {
    run_timefreeze_transform_state(R5);
    RETURN_TO_CALLER();
}

/* ── object_customScreenTransformRunAction ── */
/* Calls one step of the transform sequence through its code address.
 * The handler receives r0 = action offset and r1 = its own address, as in the original;
 * whatever it leaves in the registers and flags is passed on to our caller. */
static void call_transform_step(u32 action, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = action;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Custom-screen transformation sequence: run the handler for the object's current action
 * (dim screen, draw chip name, Beast Out transform, undim screen).
 * CurAction is a byte offset into the handler table, so it advances in steps of 4. */
static void run_custom_screen_transform_action(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 action = object->CurAction;
    u32 handler = LD32(A_off_80E95A4 + action);

    call_transform_step(action, handler);
}

/* object_customScreenTransformRunAction(r5 = battle object) */
Next object_customScreenTransformRunAction(void) {
    run_custom_screen_transform_action(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTransformRunAction ── */
/* register form: the handler is entered through its code address with the flags of the original's
 * `lsl r0, r0, #2` (N/Z from the table offset, C clear, V untouched). Handlers that leave flags
 * alone pass them back to our caller, so they must be set up right before the call. */
static void call_beast_out_step(u32 table_offset, u32 handler) {
    u32 overflow = OVERFLOW_FLAG() != 0;

    R0 = table_offset;
    R1 = handler;
    /* clear C while keeping V: 0x7FFFFFFF + 1 overflows without carry, 0 + 0 does neither */
    SET_FLAGS_ADD(overflow * 0x7FFFFFFF, overflow);
    SET_FLAGS_NZ(table_offset);
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the Beast Out transformation, chosen by the action object's Param1:
 *   0: transform animation (battle_beastOutTransformAction)
 *   1: update the navi's form (battle_updateNaviForm)
 *   2: arm effect and set navi stats (object_armEffectAndSetNaviStatsByte)
 *   3: clear the AI flag and end the action (ai_clearRelatedFlagAndEndAction) */
static void run_beast_out_transform_step(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 table_offset = object->Param1 * 4;
    u32 handler = LD32(A_off_80E95C8 + table_offset);

    call_beast_out_step(table_offset, handler);
}

/* battle_beastOutTransformRunAction(r5 = battle object) */
Next battle_beastOutTransformRunAction(void) {
    run_beast_out_transform_step(R5);
    RETURN_TO_CALLER();
}

/* ── ai_clearRelatedFlagAndEndAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_SetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: SetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_SetAIData_Unk_44_Flag_result call_SetAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIData_Unk_44_Flag);
    return (call_SetAIData_Unk_44_Flag_result){ R1, R3 };
}

/* AI data flag (field Unk_44) passed to SetAIData_Unk_44_Flag for the related object.
 * This is the word the original loads from byte_80E97E4. */
#define RELATED_OBJECT_AI_FLAG 0x20000000

/* Call SetAIData_Unk_44_Flag on the related object, then switch this battle object
 * to action 0xC, starting at its first phase. Returns 0, the value left in r0. */
static u32 clear_related_flag_and_end_action(BattleObject *obj) {
    BattleObject *related = G(BattleObject, obj->RelatedObject1Ptr);
    call_SetAIData_Unk_44_Flag(RELATED_OBJECT_AI_FLAG, (uintptr_t)related);

    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    /* clears both CurPhase and PhaseInitialized */
    obj->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

/* ai_clearRelatedFlagAndEndAction(r5 = battle object) -> r0 = 0, flags NZ; r5 preserved */
Next ai_clearRelatedFlagAndEndAction(void) {
    u32 obj = R5;
    R0 = clear_related_flag_and_end_action(G(BattleObject, obj));
    R5 = obj; /* the callee wrapper pointed r5 at the related object */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80E979C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E979C;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E979C call_object_spawnType4_sub_80E979C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E979C){ R4, R5, R6, R7 };
}

#define SPAWNED_OBJECT_INDEX_sub_80E979C 0x84

typedef struct {
    u32 object;   /* the new object, or 0 if none could be spawned */
    u32 r1;       /* what the original leaves in r1 */
    u32 panelY;
    u32 element;
    u32 parent;
} SpawnChildResult_sub_80E979C;

/* Spawn a type-4 object (0x84) on the given panel as a child of `parent`,
 * on the same side and facing the same way, carrying the given damage and chip ID.
 * r3 and r4 are only handed through to the spawner. */
static SpawnChildResult_sub_80E979C spawn_child_object_sub_80E979C(u32 panelX, u32 panelY, u32 element,
                                           u32 r3, u32 r4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E979C spawned =
        call_object_spawnType4_sub_80E979C(SPAWNED_OBJECT_INDEX_sub_80E979C, panelY, element, r3, r4);
    u32 object = spawned.r5;
    SpawnChildResult_sub_80E979C result = { object, panelX, panelY, element, parent_addr };

    if (object != 0) {
        u16 allianceAndFlip;

        G(BattleObject, object)->PanelX = panelX;
        G(BattleObject, object)->PanelY = panelY;
        G(BattleObject, object)->Element = element;
        G(BattleObject, object)->RelatedObject1Ptr = parent_addr;

        allianceAndFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, object)->AllianceAndDirectionFlip = allianceAndFlip;

        G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler = spawned.r6;
        ST32(object + oBattleObject_ChipID, spawned.r7);

        result.r1 = allianceAndFlip;
    }
    return result;
}

/* sub_80E979C(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object, flags from r0 */
Next sub_80E979C(void) {
    SpawnChildResult_sub_80E979C result = spawn_child_object_sub_80E979C(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.panelY;
    R3 = result.element;
    R5 = result.parent;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x88_80E9994 ── */
/* Call a state handler through its code address. The handler sees the state offset
 * in r0 and its own address in r1, as the original dispatcher leaves them. */
static void call_state_handler_t4_0x88_80E9994(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run this battle object's handler for its current state:
 * battle_wait40FramesInit, battle_objectUpdate or object_freeMemoryWrapper_8016C9C.
 * CurState is a byte offset into the table of handler pointers. */
static void run_object_state_t4_0x88_80E9994(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E99A8 + state);

    call_state_handler_t4_0x88_80E9994(state, handler);
}

/* t4_0x88_80E9994(r5 = battle object); registers and flags are left as the handler sets them */
Next t4_0x88_80E9994(void) {
    run_object_state_t4_0x88_80E9994(R5);
    RETURN_TO_CALLER();
}

/* ── battle_wait40FramesInit ── */
/* Start a 40-frame wait on a battle object: arm its timer and move it to the
 * update state (this also resets the action, phase and phase-initialized bytes).
 * Returns the state word that was written, which the original leaves in r0. */
static u32 start_40_frame_wait(BattleObject *object) {
    u32 state = CUR_STATE_UPDATE;

    object->Timer = BATTLE_OBJECT_TIMER_FORTY_FRAME_WAIT;
    object->CurStateActionPhaseAndPhaseInitialized = state;
    return state;
}

/* battle_wait40FramesInit(r5 = battle object) -> r0, nz */
Next battle_wait40FramesInit(void) {
    R0 = start_40_frame_wait(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result_battle_objectUpdate;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battle_objectUpdate call_battle_isBattleOver_battle_objectUpdate(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battle_objectUpdate){ R0, R1, R3 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battle_objectUpdate;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_objectUpdate call_battle_isTimeStop_battle_objectUpdate(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_objectUpdate){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8; bool z, n, c, v; } call_object_repeatActionTimerUpdate_result;
/* register form: generated wrapper: object_repeatActionTimerUpdate has no typed C interface yet */
static inline call_object_repeatActionTimerUpdate_result call_object_repeatActionTimerUpdate(u32 r5, u32 r8) {
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_repeatActionTimerUpdate);
    return (call_object_repeatActionTimerUpdate_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* r0 and a value carrying the N/Z flags that battle_objectUpdate leaves behind. */
typedef struct {
    u32 r0;
    u32 flagsValue;
} ObjectUpdateResult;

/* Build a value whose N and Z flags match the given pair. */
static u32 value_with_nz(bool n, bool z) {
    if (z)
        return 0;
    if (n)
        return 0x80000000;
    return 1;
}

/* Per-frame update of a battle object: destroy it once the battle is over,
 * otherwise advance its action timer unless time is stopped. */
static ObjectUpdateResult update_battle_object(u32 object_addr, u32 r8) {
    BattleObject *object = G(BattleObject, object_addr);
    ObjectUpdateResult result;

    if (call_battle_isBattleOver_battle_objectUpdate().r0 != 0) {
        /* Sets the state to "destroy" and clears action, phase and phase-initialized. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        result.r0 = CUR_STATE_DESTROY;
        result.flagsValue = CUR_STATE_DESTROY;
        return result;
    }

    call_battle_isTimeStop_result_battle_objectUpdate timeStop = call_battle_isTimeStop_battle_objectUpdate();
    if (!timeStop.z) {
        result.r0 = timeStop.r0;
        result.flagsValue = value_with_nz(timeStop.n, timeStop.z);
        return result;
    }

    call_object_repeatActionTimerUpdate_result timer = call_object_repeatActionTimerUpdate(object_addr, r8);
    result.r0 = timer.r0;
    result.flagsValue = value_with_nz(timer.n, timer.z);
    return result;
}

/* battle_objectUpdate(r5 = battle object, r8) */
Next battle_objectUpdate(void) {
    ObjectUpdateResult result = update_battle_object(R5, R8);
    R0 = result.r0;
    SET_FLAGS_NZ(result.flagsValue);
    RETURN_TO_CALLER();
}

/* ── sub_80E9A1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_object_spawnType4_result_sub_80E9A1C;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E9A1C call_object_spawnType4_sub_80E9A1C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E9A1C){ R5, R6, R7 };
}

/* Type-4 object ID spawned by this function */
#define SPAWNED_OBJECT_ID_sub_80E9A1C 0x88

typedef struct {
    u32 object;  /* the spawned object, or 0 if the spawn failed */
    u32 r1;      /* parent's alliance/flip if spawned, else the entry r0 */
    u32 r2;      /* the entry r1 */
    u32 r3;      /* the entry r2 */
    u32 parent;  /* the entry r5, restored */
} SpawnChildResult_sub_80E9A1C;

/* Spawn a type-4 object as a child of `parent`. The new object gets the given
 * element and damage word, and shares the parent's alliance and facing.
 * spawnArg1..4 are passed through to the spawner. */
static SpawnChildResult_sub_80E9A1C spawn_child_object_sub_80E9A1C(u32 spawnArg1, u32 spawnArg2, u32 element,
                                           u32 spawnArg3, u32 spawnArg4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_sub_80E9A1C spawned =
        call_object_spawnType4_sub_80E9A1C(SPAWNED_OBJECT_ID_sub_80E9A1C, spawnArg2, element, spawnArg3, spawnArg4);
    SpawnChildResult_sub_80E9A1C result;

    /* The original saves r0-r2 around the call and pops them one register higher. */
    result.object = spawned.r5;
    result.r1 = spawnArg1;
    result.r2 = spawnArg2;
    result.r3 = element;
    result.parent = parent_addr;

    if (result.object != 0) {
        ST8(result.object + oBattleObject_Element, element);
        ST32(result.object + oBattleObject_RelatedObject1Ptr, parent_addr);
        ST32(result.object + oBattleObject_DamageAndStaminaDamageCounterDisabler, spawned.r6);
        result.r1 = parent->AllianceAndDirectionFlip;
        ST16(result.object + oBattleObject_AllianceAndDirectionFlip, result.r1);
    }
    return result;
}

/* sub_80E9A1C(r0, r1, r2 = element, r3, r4, r5 = parent, r6 = damage word)
 * -> r0 = spawned object (flags from it), r1, r2, r3, r5 */
Next sub_80E9A1C(void) {
    SpawnChildResult_sub_80E9A1C result = spawn_child_object_sub_80E9A1C(R0, R1, R2, R3, R4, R5);
    R0 = result.object;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R5 = result.parent;
    SET_FLAGS_ADD(result.object, 0);
    RETURN_TO_CALLER();
}

/* ── t4_0x89_80E9AF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_battleObject_tickSpriteAnim_801BC24_result_t4_0x89_80E9AF0;
/* register form: generated wrapper: battleObject_tickSpriteAnim_801BC24 has no typed C interface yet */
static inline call_battleObject_tickSpriteAnim_801BC24_result_t4_0x89_80E9AF0 call_battleObject_tickSpriteAnim_801BC24_t4_0x89_80E9AF0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickSpriteAnim_801BC24);
    return (call_battleObject_tickSpriteAnim_801BC24_result_t4_0x89_80E9AF0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the handler for the object's current state. The handler gets the state
 * offset in r0 and its own address in r1, as the original dispatch leaves them. */
/* register form: call through the state jump table */
static void run_state_handler_t4_0x89_80E9AF0(u32 state, u32 handler) {
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of battle object type 4, index 0x89: run its current state
 * (setup, follow the related object's arm position, or free itself), then
 * advance its sprite animation. */
static void update_arm_attached_object(u32 object) {
    /* CurState is a byte offset into the table of handler pointers */
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E9B08 + state);

    run_state_handler_t4_0x89_80E9AF0(state, handler);
    call_battleObject_tickSpriteAnim_801BC24_t4_0x89_80E9AF0(object);
}

/* t4_0x89_80E9AF0(r5 = battle object); registers and flags are left as the
 * sprite animation tick returns them */
Next t4_0x89_80E9AF0(void) {
    update_arm_attached_object(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_object_spawnType4_result_battle_spawnLinkedType4;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_battle_spawnLinkedType4 call_object_spawnType4_battle_spawnLinkedType4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_battle_spawnLinkedType4){ R3, R4, R5, R6, R7 };
}

#define LINKED_TYPE4_OBJECT_INDEX 0x89

/* Spawn the type-4 battle object 0x89 and link it to `parent`: it takes the parent's
 * alliance and facing, remembers the parent and the caller's slot, and is stored in that slot.
 * r1-r4 are passed through to the spawner. Returns `parent`, which stays the current object. */
static u32 spawn_linked_type4(u32 r1, u32 r2, u32 r3, u32 r4, u32 parent_addr) {
    BattleObject *parent = G(BattleObject, parent_addr);
    call_object_spawnType4_result_battle_spawnLinkedType4 spawned =
        call_object_spawnType4_battle_spawnLinkedType4(LINKED_TYPE4_OBJECT_INDEX, r1, r2, r3, r4);
    u32 child = spawned.r5;
    u32 slot = spawned.r7;   /* the caller's r7, as the spawner leaves it */

    if (child != 0) {
        G(BattleObject, child)->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        G(BattleObject, child)->RelatedObject1Ptr = parent_addr;
        ST32(child + oBattleObject_ExtraVars, slot);
        ST32(slot, child);
        G(ObjectHeader, child)->Flags = G(ObjectHeader, child)->Flags | (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
    }

    return parent_addr;
}

/* battle_spawnLinkedType4(r1-r4 = spawn arguments, r5 = parent object, r7 = slot for the child) */
Next battle_spawnLinkedType4(void) {
    R5 = spawn_linked_type4(R1, R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x8b_80E9DF0 ── */
/* Call a time-freeze state handler through its table entry. The handlers get
 * the object in r5 (still in place), the state offset in r0 and their own
 * address in r1. */
static void call_state_handler_t4_0x8b_80E9DF0(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of this object's time-freeze sequence: begin, dispatch
 * the current action, or end. CurState is a byte offset into the handler table
 * (0, 4 or 8). */
static void run_timefreeze_state_t4_0x8b_80E9DF0(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80E9E04 + state);

    call_state_handler_t4_0x8b_80E9DF0(state, handler);
}

/* t4_0x8b_80E9DF0(r5 = battle object) */
Next t4_0x8b_80E9DF0(void) {
    run_timefreeze_state_t4_0x8b_80E9DF0(R5);
    RETURN_TO_CALLER();
}

/* ── object_dispatchCurAction ── */
/* Run an action handler through its code address. The handler works on the object
 * still held in r5; r0 and r1 hold the action offset and handler address, as in
 * the original. */
static u32 call_action_handler_object_dispatchCurAction(u32 actionOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = actionOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Dispatch to the handler for the battle object's current action.
 * CurAction is a byte offset into the handler table (0 = sub_80E9E2C,
 * 4 = battleObject_tickTimedDimEffectSpawn_80E9EA0). */
static void dispatch_cur_action_object_dispatchCurAction(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 actionOffset = object->CurAction;
    u32 handler = LD32(A_off_80E9E24 + actionOffset);

    call_action_handler_object_dispatchCurAction(actionOffset, handler);
}

/* object_dispatchCurAction(r5 = battle object) */
Next object_dispatchCurAction(void) {
    dispatch_cur_action_object_dispatchCurAction(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80E9EFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_object_spawnType4_result_sub_80E9EFA;
/* register form: generated wrapper: object_spawnType4 has no typed C interface yet */
static inline call_object_spawnType4_result_sub_80E9EFA call_object_spawnType4_sub_80E9EFA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType4);
    return (call_object_spawnType4_result_sub_80E9EFA){ R4, R5, R6, R7 };
}

/* Type-4 battle object spawned by this routine. */
enum { SPAWNED_OBJECT_INDEX_sub_80E9EFA = 0x8B };

/* Spawn battle object 0x8B at (x, y, z) as a child of `parent` and set it up.
 * The child takes the parent's alliance and facing.
 * Returns the new object, or 0 if none could be spawned. */
static u32 spawn_child_object_8b(u32 extraVar0, u32 x, u32 y, u32 z, u32 spawnParam,
                                 u32 parent_addr, u32 damage, u32 chipId) {
    BattleObject *parent = G(BattleObject, parent_addr);
    /* The caller's r0, r1 and r2 serve both as the child's settings and,
     * for r1 and r2 (with r3), as the spawn arguments. */
    u32 extraVar8 = x;
    u8 element = (u8)y;
    u32 child = call_object_spawnType4_sub_80E9EFA(SPAWNED_OBJECT_INDEX_sub_80E9EFA, x, y, z, spawnParam).r5;

    if (child == 0)
        return 0;

    ST32(child + oBattleObject_ExtraVars, extraVar0);
    ST32(child + (oBattleObject_ExtraVars + 8), extraVar8);
    G(BattleObject, child)->Element = element;
    G(BattleObject, child)->RelatedObject1Ptr = parent_addr;
    G(BattleObject, child)->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    G(BattleObject, child)->DamageAndStaminaDamageCounterDisabler = damage;
    ST32(child + oBattleObject_ChipID, chipId);
    return child;
}

/* sub_80E9EFA(r0 = extra var, r1-r3 = spawn x/y/z, r4 = spawn param, r5 = parent,
 *             r6 = damage, r7 = chip ID) -> r0 = new object or 0 */
Next sub_80E9EFA(void) {
    u32 parent = R5;
    R0 = spawn_child_object_8b(R0, R1, R2, R3, R4, parent, R6, R7);
    R5 = parent; /* the spawn call leaves the new object in r5; give the caller its own back */
    RETURN_TO_CALLER();
}

/* ── battle_spawnDimRegionFromParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5; } call_object_spawnDimmingCollisionRegion_result;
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
    return (call_object_spawnDimmingCollisionRegion_result){ R3, R5 };
}

/* Fixed settings word handed to the dimming collision region in r4. */
#define DIM_REGION_SETTINGS 0x0B05FF01

/* Spawn a dimming collision region for the battle object `obj`, taking its two
 * parameter bytes, element and damage from the object itself. */
static void spawn_dim_region_from_params(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 param1 = obj->Param1;
    u32 param2 = obj->Param2;
    u32 element = obj->Element;
    u32 damage = obj->Damage;

    call_object_spawnDimmingCollisionRegion(param1, param2, element, 0,
                                            DIM_REGION_SETTINGS, obj_addr, damage, 0);
}

/* battle_spawnDimRegionFromParams(r5 = battle object) */
Next battle_spawnDimRegionFromParams(void) {
    /* r4, r6 and r7 carry arguments to the callee but must come back unchanged. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_dim_region_from_params(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t4_0x8c_80EA010 ── */
/* Call a state handler through its code address. The object stays in r5; the handlers
 * also see the state offset in r0 and their own address in r1, as in the original. */
static void call_state_handler_t4_0x8c_80EA010(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run this battle object's handler for its current state. off_80EA020 holds:
 *   set up the update phase, dispatch the phase update, free the object.
 * CurState is a byte offset into that table. */
static void update_object_by_state_t4_0x8c_80EA010(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80EA020 + state);

    call_state_handler_t4_0x8c_80EA010(state, handler);
}

/* t4_0x8c_80EA010(r5 = battle object) */
Next t4_0x8c_80EA010(void) {
    update_object_by_state_t4_0x8c_80EA010(R5);
    RETURN_TO_CALLER();
}

/* ── battle_setStateUpdatePhase ── */
/* Runs the battle object's phase update (defined elsewhere). */
void dispatch_phase_update(u32 object_addr);

/* Switch the battle object to its update state, then run the phase update right away.
 * The word write sets CurState and also resets CurAction, CurPhase and PhaseInitialized.
 * Returns the object address, which the phase update leaves in place. */
static u32 set_state_update_phase(BattleObject *object, u32 object_addr) {
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    dispatch_phase_update(object_addr);
    return object_addr;
}

/* battle_setStateUpdatePhase(r5 = battle object) -> r5 */
Next battle_setStateUpdatePhase(void) {
    R5 = set_state_update_phase(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPhaseUpdate ── */
/* Call a phase handler through its code address. The object stays in r5;
 * r0 and r1 hold the table offset and handler address, as in the original. */
static void call_phase_handler_battle_dispatchPhaseUpdate(u32 phaseOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phaseOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run this frame's update for the object's current phase:
 *   0: spawn the attack and wait
 *   4: set up the targeted attack
 *   8: timed self-destruct
 * CurPhase is stored as a byte offset into the handler table. */
void dispatch_phase_update(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 phaseOffset = object->CurPhase;
    u32 handler = LD32(A_off_80EA050 + phaseOffset);

    call_phase_handler_battle_dispatchPhaseUpdate(phaseOffset, handler);
}

/* battle_dispatchPhaseUpdate(r5 = battle object) */
Next battle_dispatchPhaseUpdate(void) {
    dispatch_phase_update(R5);
    RETURN_TO_CALLER();
}

/* ── object_updateTimedSelfDestruct ── */
enum {
    SELF_DESTRUCT_FRAMES = 10,       /* lifetime of the object, in frames */
    SELF_DESTRUCT_INITIALIZED = 4    /* PhaseInitialized value once the timer is armed */
};

/* Arm the self-destruct timer on the first call, then count it down each frame.
 * When it runs out, switch the object to its destroy state. */
static void update_timed_self_destruct(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    if (obj->PhaseInitialized == 0) {
        obj->Timer = SELF_DESTRUCT_FRAMES;
        obj->PhaseInitialized = SELF_DESTRUCT_INITIALIZED;
    }

    /* signed result: a timer already at 0 also expires */
    s32 framesLeft = obj->Timer - 1;
    obj->Timer = framesLeft;

    if (framesLeft <= 0) {
        /* writes state, action, phase and phase-initialized in one word */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* object_updateTimedSelfDestruct(r5 = battle object) */
Next object_updateTimedSelfDestruct(void) {
    update_timed_self_destruct(R5);
    RETURN_TO_CALLER();
}

/* ── t4_0x90_80EA364 ── */
/* Call one state handler through its code address, with r0 = state offset and
 * r1 = handler address, as the original's jump-table dispatch leaves them. */
static void call_state_handler_t4_0x90_80EA364(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of battle object type 4, index 0x90: run the handler for its
 * current state (sub_80EA384, sub_80EA3A4, or object_freeMemory).
 * CurState is a byte offset into the table of handler pointers. */
static void update_t4_0x90(u32 object) {
    u32 state = LD8(object + oBattleObject_CurState);
    u32 handler = LD32(A_off_80EA378 + state);

    call_state_handler_t4_0x90_80EA364(state, handler);
}

/* t4_0x90_80EA364(r5 = battle object); registers and flags are left as the state handler sets them */
Next t4_0x90_80EA364(void) {
    update_t4_0x90(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80EA384 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r10; bool z, n, c, v; } call_sub_80EA3A4_result;
/* register form: generated wrapper: sub_80EA3A4 has no typed C interface yet */
static inline call_sub_80EA3A4_result call_sub_80EA3A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80EA3A4);
    return (call_sub_80EA3A4_result){ R0, R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit 1 of the object header flags: the object is drawn while it is set. */
#define SUB_80EA384_FLAG_VISIBLE 0x02

/* Object fields set up here for the update state. */
#define SUB_80EA384_FIELD_60 0x60 /* halfword, starts at 0x1F */
#define SUB_80EA384_FIELD_64 0x64 /* byte, starts at 4 */

/* Hide the battle object, initialise its fields, switch it to the update state
 * (action and phase reset to 0) and run sub_80EA3A4 on it right away. */
static void start_hidden_update_state(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    u8 flags = object->Flags;

    object->Flags = flags & ~SUB_80EA384_FLAG_VISIBLE;
    ST16(object_addr + SUB_80EA384_FIELD_60, 0x1F);
    object->SpriteData.AnimationIndex = 4;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    call_sub_80EA3A4(object_addr);
}

/* sub_80EA384(r5 = battle object); registers and flags are left as sub_80EA3A4 returns them */
Next sub_80EA384(void) {
    start_hidden_update_state(R5);
    RETURN_TO_CALLER();
}

/* ── playerObject_main_80EA460 ── */
/* Dispatch the player battle-object state machine.
 * Reads CurState byte, calls the matching handler, then the shared
 * post-state hook (battleObject_animationAndSpriteUpdate_801BCF4).
 *
 * Jump table (off_80EA478, word-indexed by state byte):
 *   state 0 → playerObject_init_80172F0
 *   state 4 → playerObject_update_80EA484
 *   state 8 → battleObject_destroy_8016C4E
 */

/* register form: calls playerObject_init_80172F0 outside this file, which has no typed C interface yet */
static void call_player_init(u32 state) {
    R0 = state;
    GUEST_CALL(playerObject_init_80172F0);
}

/* register form: calls playerObject_update_80EA484 outside this file, which has no typed C interface yet */
static void call_player_update(u32 state) {
    R0 = state;
    GUEST_CALL(playerObject_update_80EA484);
}

/* register form: calls battleObject_destroy_8016C4E outside this file, which has no typed C interface yet */
static void call_sub_8016C4E(u32 state) {
    R0 = state;
    GUEST_CALL(battleObject_destroy_8016C4E);
}

/* register form: calls battleObject_animationAndSpriteUpdate_801BCF4 outside this file, which has no typed C interface yet */
static void call_post_state_update(void) {
    GUEST_CALL(battleObject_animationAndSpriteUpdate_801BCF4);
}

static void player_state_dispatch(u32 battle_obj_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    u32 state = battle_obj->CurState;

    switch (state) {
        case 0: call_player_init(state);   break;
        case 4: call_player_update(state); break;
        case 8: call_sub_8016C4E(state);   break;
    }

    call_post_state_update();
}

/* playerObject_main_80EA460(r5 = player battle-object pointer) */
Next playerObject_main_80EA460(void) {
    player_state_dispatch(R5);
    RETURN_TO_CALLER();
}

/* ── playerObject_update_80EA484 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r8, r9, r10, r11, r12; } call_battleObject_playerAIUpdate_8012E74_result;
/* register form: generated wrapper: battleObject_playerAIUpdate_8012E74 has no typed C interface yet */
static inline call_battleObject_playerAIUpdate_8012E74_result call_battleObject_playerAIUpdate_8012E74(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_playerAIUpdate_8012E74);
    return (call_battleObject_playerAIUpdate_8012E74_result){ R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6; } call_battle_naviAI_tick_8013DA0_result;
/* register form: generated wrapper: battle_naviAI_tick_8013DA0 has no typed C interface yet */
static inline call_battle_naviAI_tick_8013DA0_result call_battle_naviAI_tick_8013DA0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_naviAI_tick_8013DA0);
    return (call_battle_naviAI_tick_8013DA0_result){ R4, R5, R6 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battleObject_processCollisionResultsForPlayer_801AC6C_result;
/* register form: generated wrapper: battleObject_processCollisionResultsForPlayer_801AC6C has no typed C interface yet */
static inline call_battleObject_processCollisionResultsForPlayer_801AC6C_result call_battleObject_processCollisionResultsForPlayer_801AC6C(u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battleObject_processCollisionResultsForPlayer_801AC6C);
    return (call_battleObject_processCollisionResultsForPlayer_801AC6C_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_ai_eventuallyRunsAIAttack_801AF44_result;
/* register form: generated wrapper: ai_eventuallyRunsAIAttack_801AF44 has no typed C interface yet */
static inline call_ai_eventuallyRunsAIAttack_801AF44_result call_ai_eventuallyRunsAIAttack_801AF44(u32 r0, u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_eventuallyRunsAIAttack_801AF44);
    return (call_ai_eventuallyRunsAIAttack_801AF44_result){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4; } call_battle_tickBattleObject_80107D4_result;
/* register form: generated wrapper: battle_tickBattleObject_80107D4 has no typed C interface yet */
static inline call_battle_tickBattleObject_80107D4_result call_battle_tickBattleObject_80107D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickBattleObject_80107D4);
    return (call_battle_tickBattleObject_80107D4_result){ R4 };
}

typedef struct { u32 r5; } call_battleObject_playerCounterSpawnPinkRingIfReady_80139C4_result;
/* register form: generated wrapper: battleObject_playerCounterSpawnPinkRingIfReady_80139C4 has no typed C interface yet */
static inline call_battleObject_playerCounterSpawnPinkRingIfReady_80139C4_result call_battleObject_playerCounterSpawnPinkRingIfReady_80139C4(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_playerCounterSpawnPinkRingIfReady_80139C4);
    return (call_battleObject_playerCounterSpawnPinkRingIfReady_80139C4_result){ R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_refreshNaviSpritePaletteFromForm_80100EC_result;
/* register form: generated wrapper: battle_refreshNaviSpritePaletteFromForm_80100EC has no typed C interface yet */
static inline call_battle_refreshNaviSpritePaletteFromForm_80100EC_result call_battle_refreshNaviSpritePaletteFromForm_80100EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_refreshNaviSpritePaletteFromForm_80100EC);
    return (call_battle_refreshNaviSpritePaletteFromForm_80100EC_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isPaused_result_playerObject_update_80EA484;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_playerObject_update_80EA484 call_battle_isPaused_playerObject_update_80EA484(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_playerObject_update_80EA484){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7, r8; bool z, n, c, v; } call_object_presentCollisionData_result;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result call_object_presentCollisionData(u32 r1, u32 r5, u32 r8) {
    R1 = r1;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result){ R0, R1, R2, R3, R5, R6, R7, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Call a player update handler through the jump table.
 * register form: the handler is reached through a code address and takes r5 (the player object)
 * in a register, with r4 still holding the jump table offset as in the original;
 * it may change r5, so read it back afterwards. */
static u32 call_player_update_handler(u32 handler, u32 tableOffset, u32 r5) {
    R4 = tableOffset;
    R5 = r5;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Per-frame update of the player's battle object:
 * run the AI, collision results and the state handler, tick the object, spawn the
 * counter's pink ring if ready, refresh the palette, and draw collision data unless paused. */
static void player_object_update(u32 r5) {
    call_battleObject_playerAIUpdate_8012E74_result ai = call_battleObject_playerAIUpdate_8012E74(r5);
    call_battle_naviAI_tick_8013DA0_result navi = call_battle_naviAI_tick_8013DA0(ai.r5);
    call_battleObject_processCollisionResultsForPlayer_801AC6C_result coll =
        call_battleObject_processCollisionResultsForPlayer_801AC6C(navi.r4, navi.r5, navi.r6,
                                                                   ai.r8, ai.r9, ai.r11, ai.r12);

    /* Index into the per-AI jump tables (4 bytes per entry). */
    u32 aiData = LD32(coll.r5 + oBattleObject_AIDataPtr);
    u32 tableOffset = (u32)G(AIData, aiData)->AIIndex << 2;

    u32 attackTable = LD32(A_PlayerObjectAIAttackJumptables + tableOffset);
    call_ai_eventuallyRunsAIAttack_801AF44_result atk =
        call_ai_eventuallyRunsAIAttack_801AF44(attackTable, tableOffset, coll.r5,
                                               coll.r8, coll.r9, coll.r11, coll.r12);

    /* Current state handler for this AI. */
    u32 handler = LD32(A_playerObjectUpdateJumptable_80EA93C + tableOffset);
    u32 obj = call_player_update_handler(handler, tableOffset, atk.r5);

    call_battle_tickBattleObject_80107D4_result tick = call_battle_tickBattleObject_80107D4(obj);
    call_battleObject_playerCounterSpawnPinkRingIfReady_80139C4_result ring =
        call_battleObject_playerCounterSpawnPinkRingIfReady_80139C4(tick.r4, obj);
    call_battle_refreshNaviSpritePaletteFromForm_80100EC_result pal =
        call_battle_refreshNaviSpritePaletteFromForm_80100EC(ring.r5);

    call_battle_isPaused_result_playerObject_update_80EA484 paused = call_battle_isPaused_playerObject_update_80EA484();
    if (paused.z) {
        call_object_presentCollisionData(paused.r1, pal.r5, atk.r8);
    }
}

/* playerObject_update_80EA484(r5 = player object); r4 is preserved */
Next playerObject_update_80EA484(void) {
    u32 savedR4 = R4;
    player_object_update(R5);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── playerAI_update_80EA734 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_battle_isBattleOver_result_playerAI_update_80EA734;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_playerAI_update_80EA734 call_battle_isBattleOver_playerAI_update_80EA734(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_playerAI_update_80EA734){ R0, R1 };
}

typedef struct { u32 r0, r3; } call_GetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result call_GetAIData_Unk_44_Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_ai_useChipAttack_result;
/* register form: generated wrapper: ai_useChipAttack has no typed C interface yet */
static inline call_ai_useChipAttack_result call_ai_useChipAttack(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_useChipAttack);
    return (call_ai_useChipAttack_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_setAttack0_result;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result call_object_setAttack0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 lookup_enemy_struct1(u32 enemy_index);
/* generated wrapper: enemy_getStruct1 calls its typed function lookup_enemy_struct1 directly (C values, no guest registers) */
static inline u32 call_enemy_getStruct1(u32 enemy_index) {
    return lookup_enemy_struct1(enemy_index);
}

typedef struct { u32 r3; } call_battleObject_clearPwrAtkState_8012EA8_result;
/* register form: generated wrapper: battleObject_clearPwrAtkState_8012EA8 has no typed C interface yet */
static inline call_battleObject_clearPwrAtkState_8012EA8_result call_battleObject_clearPwrAtkState_8012EA8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearPwrAtkState_8012EA8);
    return (call_battleObject_clearPwrAtkState_8012EA8_result){ R3 };
}

typedef struct { u32 r1, r2, r3; } call_battle_clearObjectStatusFlagsAndTimers_801A264_result;
/* register form: generated wrapper: battle_clearObjectStatusFlagsAndTimers_801A264 has no typed C interface yet */
static inline call_battle_clearObjectStatusFlagsAndTimers_801A264_result call_battle_clearObjectStatusFlagsAndTimers_801A264(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearObjectStatusFlagsAndTimers_801A264);
    return (call_battle_clearObjectStatusFlagsAndTimers_801A264_result){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r3, r6, r7; } call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A_result;
/* register form: generated wrapper: battle_isAllianceActiveAndAiFlag0x4000_802DD2A has no typed C interface yet */
static inline call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A_result call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_isAllianceActiveAndAiFlag0x4000_802DD2A);
    return (call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A_result){ R0, R1, R3, R6, R7 };
}

/* playerAI_update_80EA734: 080EA734-080EA7A0 THUMB, bn6f asm31.s:114977 */

#define AI_FLAGS_CHIP_ATTACK 0x8600u   /* GetAIData_Unk_44_Flag bits that select a chip attack */
#define AI_FLAG_ATTACK_SETUP 0x80000u  /* GetAIData_Unk_44_Flag bit that selects attack 0x49 */

/* Calls the action routine the jump table picks for this enemy type.
 * r0 = routine address, r1 = table offset (as the original's bx leaves them). */
static void call_ai_jump_table_entry(u32 entry, u32 table_offset) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(entry);
}

/* One AI update for a battle object. r4, r6, r8, r9, r11 and r12 are passed
 * through unchanged to ai_useChipAttack. */
static void playerAI_update(u32 r4, u32 battleObject_addr, u32 r6,
                            u32 r8, u32 r9, u32 r11, u32 r12) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    u32 flags;

    if (call_battle_isBattleOver_playerAI_update_80EA734().r0 != 0) {
        /* Battle is over: reset the object's power-attack and status state. */
        call_battleObject_clearPwrAtkState_8012EA8(battleObject_addr);
        call_battle_clearObjectStatusFlagsAndTimers_801A264(battleObject_addr);
        call_dispatch_801DACC_result dispatched = call_dispatch_801DACC(0x42);

        /* The calls above may change r5 and r7, so use the values they return. */
        call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A_result alliance =
            call_battle_isAllianceActiveAndAiFlag0x4000_802DD2A(dispatched.r5);

        if (alliance.r0 != 0) {
            /* Ally with the AI flag set: raise the difficulty tier and start attack 0x4D. */
            ST8(alliance.r7 + oAIAttackVars_AiDifficultyTier, 1);
            call_object_setAttack0(0x4D, dispatched.r5);
        } else {
            /* Otherwise clear the object's current animation. */
            ST8(dispatched.r5 + oBattleObject_CurAnim, 0);
        }
        return;
    }

    /* Battle is still running: pick the next action from the AI flags. */
    flags = call_GetAIData_Unk_44_Flag(battleObject_addr).r0;
    if (flags & AI_FLAGS_CHIP_ATTACK) {
        call_ai_useChipAttack(flags, 0, 0, r4, battleObject_addr, r6, r8, r9, r11, r12);
        return;
    }

    flags = call_GetAIData_Unk_44_Flag(battleObject_addr).r0;
    if (flags & AI_FLAG_ATTACK_SETUP) {
        call_object_setAttack0(0x49, battleObject_addr);
        return;
    }

    /* Default: run the enemy's own action routine from the jump table. */
    {
        u32 enemy_name = battleObject->NameID;
        u32 enemy = call_enemy_getStruct1(enemy_name);
        u32 table_offset = LD8(enemy + 4) << 2;
        u32 entry = LD32(A_JumpTable80EA7B0 + table_offset);
        call_ai_jump_table_entry(entry, table_offset);
    }
}

/* playerAI_update_80EA734: r4 r5 r6 r7 r8 r9 r10 r11 r12 lr -> r1 r3 r5 r8 r9 r10 r11 r12 */
Next playerAI_update_80EA734(void) {
    playerAI_update(R4, R5, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── nullsub_105 ── */
/* nullsub_105: an empty stub (part of the AI attack jumptable region; the real
 * handlers are the routines whose addresses follow it in the table).
 * It does nothing and returns immediately. */

/* No-op stub — nothing to do in the typed function. */
static void nullsub_105_body(void) {
}

Next nullsub_105(void) {
    nullsub_105_body();
    RETURN_TO_CALLER();
}

/* ── battle_runPwrAtkStep ── */
/* Offsets into the battle object (r7) used by the PowerAtk action. */
#define PWR_ATK_STEP_BYTE 0x1E /* current step number; also the byte offset into the handler table */
#define PWR_ATK_ARM_BYTE  0x22 /* set to 1 once the A button is pressed in time */
#define PWR_ATK_WAIT_BYTE 0x23 /* per-call countdown; the A button is only read while it is 0 */

/* register form: the PowerAtk step handler is reached through the jump table
 * at off_80EADD0 (mov lr, pc / bx r1) and is entered with the caller's whole
 * register state -- r0 = step byte, r1 = handler address, r3 = &step byte,
 * r7 = battle object, r2/r4-r6/r8-r12 passed through -- which no typed call
 * can express. The tail after the call also has to live here: it patches r1
 * and r7 in place, and r1/r5/r8-r12 are this function's outputs, so the
 * handler's exit values must survive untouched. */
static u32 call_pwr_atk_handler(u32 obj, u32 r2, u32 r4, u32 r5, u32 r6,
                                u32 r8, u32 r9, u32 r10, u32 r11, u32 r12)
{
    u32 step = LD8(obj + PWR_ATK_STEP_BYTE);
    u32 handler = LD32(A_off_80EADD0 + step);

    R0 = step;         /* the step byte's value, exactly as the original loads it */
    R1 = handler;      /* Thumb address from the jump table */
    R2 = r2;
    R3 = obj + PWR_ATK_STEP_BYTE; /* the handler gets a pointer to the step byte */
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = obj;
    R8 = r8;
    R9 = r9;
    R10 = r10;
    R11 = r11;
    R12 = r12;

    GUEST_CALL_ADDR(handler);

    /* pop {r7}: the original continues with r7 = obj + 0x1E, so its
     * [r7,#4]/[r7,#5] accesses are the object's +0x22/+0x23 bytes. */
    u32 wait = LD8(obj + PWR_ATK_WAIT_BYTE);
    if (wait != 0) {
        /* Still waiting: count one frame down and ignore input.
         * r1 keeps whatever the handler left in it. */
        ST8(obj + PWR_ATK_WAIT_BYTE, wait - 1);
    } else {
        R1 = 1; /* mov r1, #1 happens before the button test */
        if ((LD16(R4 + oAIData_JoypadPressed) & 1) != 0) /* bit 0 = A */
            ST8(obj + PWR_ATK_ARM_BYTE, 1);
    }

    /* pop {r7,pc}: the original returns with the caller's r7 restored. */
    R7 = obj;

    return R0;
}

/* One frame of the PowerAtk action: run the current step's handler, then
 * either tick the input-wait counter or arm the attack on an A press.
 * The registers the handler leaves in r1/r5/r8-r12 stay in place for this
 * function's callers, exactly as in the original. */
static void run_pwr_atk_step(u32 r2, u32 r4, u32 obj, u32 r5, u32 r6,
                             u32 r8, u32 r9, u32 r10, u32 r11, u32 r12)
{
    call_pwr_atk_handler(obj, r2, r4, r5, r6, r8, r9, r10, r11, r12);
}

/* battle_runPwrAtkStep(r2, r4 = AIData, r7 = battle object, r5, r6, r8-r12)
 * Outputs r1/r5/r8-r12 are whatever the step handler left there (r1 = 1 when
 * the wait counter had run out); r7 comes back restored. */
Next battle_runPwrAtkStep(void) {
    run_pwr_atk_step(R2, R4, R7, R5, R6, R8, R9, R10, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_commitPanelMove ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battle_commitPanelMove(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r3; } call_object_removePanelReserve_result;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result call_object_removePanelReserve(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battle_commitPanelMove(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_battle_commitPanelMove;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battle_commitPanelMove call_object_updateCollisionPanels_battle_commitPanelMove(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battle_commitPanelMove){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline void call_object_clearFlag2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result call_object_reservePanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result call_object_setFlag1_battle_commitPanelMove(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result){ R1, R2 };
}

/*
 * Commit a battle object's queued panel move: the panel the object was moving
 * to becomes its current panel, the reservation on the old panel is released,
 * position and collision data are refreshed, the new panel is reserved and
 * sliding is locked until the move animation has played. Also resets the
 * move-request struct pointed to by r3.
 *
 * Register notes carried over from the original:
 *  - r1 is left as object_setFlag1 leaves it and r4 as
 *    object_updateCollisionPanels leaves it; callers read both, and running
 *    the real callees reproduces them, so nothing is written here.
 *  - r6 is preserved (the original saves/restores it), but
 *    object_updateCollisionPanels clobbers it, so the adapter keeps a copy.
 */
static void battle_commitPanelMove_run(u32 moveState, u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Cancel the "panel move pending" flag (bit 22 of the object flags). */
    call_object_clearFlag_battle_commitPanelMove(1u << 22, obj_addr);

    /* The planned panel becomes the current panel. */
    u32 x = obj->FuturePanelX;
    obj->PanelX = x;
    u32 y = obj->FuturePanelY;
    obj->PanelY = y;

    /* Give up the old panel's reservation, then recompute the object's
     * pixel coordinates and collision panels from its new panel. */
    call_object_removePanelReserve(x, y, obj_addr);
    call_object_setCoordinatesFromPanels_battle_commitPanelMove(obj_addr);
    call_object_updateCollisionPanels_battle_commitPanelMove(obj_addr);

    /* Clear the step/slide bookkeeping flags (pool literal dword_80EB03C
     * = 0x1040) and the 0x10 flag. */
    call_object_clearFlag_battle_commitPanelMove(0x1040, obj_addr);
    call_object_clearFlag2(0x10, obj_addr);

    /* Reserve the panel we now stand on, keeping the planned coordinates
     * in step with the current ones. */
    x = obj->PanelX;
    y = obj->PanelY;
    obj->FuturePanelX = x;
    obj->FuturePanelY = y;
    call_object_reservePanel(x, y, obj_addr);

    /* Forbid further sliding until the move has finished. */
    call_object_setFlag1_battle_commitPanelMove(OBJECT_FLAGS_CANNOT_SLIDE, obj_addr);

    /* Reset the move request: step index 0, wait timer 12, state 4. */
    ST8(moveState + 4, 0);
    ST8(moveState + 5, 0xC);
    ST16(moveState, 4);
}

/* battle_commitPanelMove(r3 = move-request struct, r5 = battle object)
 * -> r1, r4 left behind by the callees; flags and r0/r2/r3 are clobbered. */
Next battle_commitPanelMove(void) {
    u32 savedR6 = R6;    /* preserved overall, but clobbered by a callee */
    battle_commitPanelMove_run(R3, R5);
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_slashBeastWaveUpdate_80EAE28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_battle_flagAiTarget_80E1654_result;
u32 flag_ai_target(u32 battleObject);
/* register form: generated wrapper: battle_flagAiTarget_80E1654 runs its typed function flag_ai_target directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_flagAiTarget_80E1654_result call_battle_flagAiTarget_80E1654(u32 r5) {
    R5 = r5;
    R1 = flag_ai_target(R5);
    return (call_battle_flagAiTarget_80E1654_result){ R1 };
}

typedef struct { u32 r0, r1, r3, r4; bool c, v; } call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battleObject_slashBeastWaveUpdate_80EAE28;
/* register form: generated wrapper: battle_aiAttack_checkMysteryDataUnk_80F02A2 has no typed C interface yet */
static inline call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battleObject_slashBeastWaveUpdate_80EAE28 call_battle_aiAttack_checkMysteryDataUnk_80F02A2_battleObject_slashBeastWaveUpdate_80EAE28(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiAttack_checkMysteryDataUnk_80F02A2);
    return (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battleObject_slashBeastWaveUpdate_80EAE28){ R0, R1, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_setAnimation_result_battleObject_slashBeastWaveUpdate_80EAE28;
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline call_object_setAnimation_result_battleObject_slashBeastWaveUpdate_80EAE28 call_object_setAnimation_battleObject_slashBeastWaveUpdate_80EAE28(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
    return (call_object_setAnimation_result_battleObject_slashBeastWaveUpdate_80EAE28){ R1 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_naviAi_changePanel_8013CC4_result_battleObject_slashBeastWaveUpdate_80EAE28;
/* register form: generated wrapper: naviAi_changePanel_8013CC4 has no typed C interface yet */
static inline call_naviAi_changePanel_8013CC4_result_battleObject_slashBeastWaveUpdate_80EAE28 call_naviAi_changePanel_8013CC4_battleObject_slashBeastWaveUpdate_80EAE28(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(naviAi_changePanel_8013CC4);
    return (call_naviAi_changePanel_8013CC4_result_battleObject_slashBeastWaveUpdate_80EAE28){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_slashBeastWaveUpdate_80EAE28;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_slashBeastWaveUpdate_80EAE28 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_slashBeastWaveUpdate_80EAE28(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_slashBeastWaveUpdate_80EAE28){ R0, R6 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

u32 get_action_result(u32 object);
/* register form: generated wrapper: battle_objectCheckGuardAction_80EAF1A runs its typed function get_action_result directly (the adapter's statements, no GUEST_CALL) */
static inline u32 call_battle_objectCheckGuardAction_80EAF1A(u32 r5) {
    R5 = r5;
    R0 = get_action_result(R5);
    return R0;
}

u32 get_lockon_type(u32 objectPtr, u32 aiVarsPtr);
/* register form: generated wrapper: getSlashBeastWaveAttackLockonTypeMaybe_80EAF26 runs its typed function get_lockon_type directly (the adapter's statements, no GUEST_CALL) */
static inline u32 call_getSlashBeastWaveAttackLockonTypeMaybe_80EAF26(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    R0 = get_lockon_type(R5, R7);
    return R0;
}

typedef struct { u32 r0; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0 };
}

typedef struct { u32 r0, r1; } call_ai_getTargetObjectPos_result;
/* register form: generated wrapper: ai_getTargetObjectPos has no typed C interface yet */
static inline call_ai_getTargetObjectPos_result call_ai_getTargetObjectPos(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_getTargetObjectPos);
    return (call_ai_getTargetObjectPos_result){ R0, R1 };
}

typedef struct { u32 r0, r1, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_beastJumpLockOn_8026554_result;
void run_lockon_check(u32 x, u32 y, u32 mode);
/* register form: generated wrapper: battle_beastJumpLockOn_8026554 runs its typed function run_lockon_check directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_beastJumpLockOn_8026554_result call_battle_beastJumpLockOn_8026554(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    run_lockon_check(R0, R1, R2);
    return (call_battle_beastJumpLockOn_8026554_result){ R0, R1, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_slashBeastWaveUpdate_80EAE28(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_object_updateCollisionPanels_result_battleObject_slashBeastWaveUpdate_80EAE28;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_slashBeastWaveUpdate_80EAE28 call_object_updateCollisionPanels_battleObject_slashBeastWaveUpdate_80EAE28(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_slashBeastWaveUpdate_80EAE28){ R1, R2, R3, R4, R6 };
}

u32 get_battle_panel_column_pattern(u32 toolkit);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern_battleObject_slashBeastWaveUpdate_80EAE28(void) {
    return get_battle_panel_column_pattern(A_eToolkit);
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_800F2FC_result_battleObject_slashBeastWaveUpdate_80EAE28;
void face_target(u32 targetObj, u32 obj);
/* register form: generated wrapper: battleObject_faceTargetObject_800F2FC runs its typed function face_target directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_800F2FC_result_battleObject_slashBeastWaveUpdate_80EAE28 call_sub_800F2FC_battleObject_slashBeastWaveUpdate_80EAE28(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    face_target(R0, R5);
    return (call_sub_800F2FC_result_battleObject_slashBeastWaveUpdate_80EAE28){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1; bool c, v; } call_object_getCoordinatesForPanels_result_battleObject_slashBeastWaveUpdate_80EAE28;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_slashBeastWaveUpdate_80EAE28 call_object_getCoordinatesForPanels_battleObject_slashBeastWaveUpdate_80EAE28(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_slashBeastWaveUpdate_80EAE28){ R0, R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r5, r6; } call_spawnBattleIllusion_result;
/* register form: generated wrapper: spawnBattleIllusion has no typed C interface yet */
static inline call_spawnBattleIllusion_result call_spawnBattleIllusion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(spawnBattleIllusion);
    return (call_spawnBattleIllusion_result){ R3, R5, R6 };
}

/* Slash Beast Wave update (battleObject_slashBeastWaveUpdate_80EAE28).
 * The wave keeps a small state block (r3) with a started flag, the panel the
 * beast came from, and a countdown. When the countdown ends, the beast jumps
 * to its target panel and leaves illusions along the way. */

#define SLASH_WAVE_PHASE         0    /* u16: phase word, set to 8 when the wave ends */
#define SLASH_WAVE_STARTED       1    /* u8: 0 until the first update runs */
#define SLASH_WAVE_PREV_X        2    /* u8: panel X before the jump */
#define SLASH_WAVE_PREV_Y        3    /* u8: panel Y before the jump */
#define SLASH_WAVE_TIMER         8    /* u16: frames left before the jump */
#define CHIP_LOCKON_TYPE_OFFSET  0x17 /* chip data: lock-on type byte */

/* Lock-on type for the jump: 0 if the object is flagged, otherwise a guard
 * action, a lock-on override, or the chip's own lock-on type. */
static u32 slash_wave_pick_lock_type(u32 obj, u32 attackVars_addr) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 naviStat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_slashBeastWaveUpdate_80EAE28(0x2C, obj).r0;
    if (naviStat != 0x17 && naviStat != 0x18 &&
        (call_object_getFlag(obj) & 0xA000) != 0)
        return 0;

    u32 guardAction = call_battle_objectCheckGuardAction_80EAF1A(obj);
    if (guardAction != 0)
        return guardAction;

    u32 lockOnOverride = call_getSlashBeastWaveAttackLockonTypeMaybe_80EAF26(obj, attackVars_addr);
    if (lockOnOverride != 0)
        return lockOnOverride;

    u32 chipId = attackVars->ChipID;
    u32 chip = call_getChip8021DA8(chipId).r0;
    return LD8(chip + CHIP_LOCKON_TYPE_OFFSET);
}

/* Draws two illusions: one at the old panel, one halfway to the new position. */
static void spawn_panel_illusions(u32 fromPanelX, u32 fromPanelY, u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    call_object_getCoordinatesForPanels_result_battleObject_slashBeastWaveUpdate_80EAE28 from =
        call_object_getCoordinatesForPanels_battleObject_slashBeastWaveUpdate_80EAE28(fromPanelX, fromPanelY);
    u32 startZ = LD32(obj_addr + oBattleObject_Z);
    call_spawnBattleIllusion(from.r0, from.r1, startZ, 8, obj_addr);

    u32 midX = (s32)(from.r0 + LD32(obj_addr + oBattleObject_X)) >> 1;
    u32 midY = (s32)(from.r1 + LD32(obj_addr + oBattleObject_Y)) >> 1;
    u32 midZ = (s32)(startZ + LD32(obj_addr + oBattleObject_Z)) >> 1;
    call_spawnBattleIllusion(midX, midY, midZ, 0, obj_addr);
}

static void slash_wave_update(u32 state, u32 obj_addr, u32 attackVars_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    /* First update: start the wave and arm the countdown */
    if (LD8(state + SLASH_WAVE_STARTED) == 0) {
        ST8(state + SLASH_WAVE_STARTED, 1);
        call_battle_flagAiTarget_80E1654(obj_addr);
        if (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_battleObject_slashBeastWaveUpdate_80EAE28(obj_addr, attackVars_addr).r0 != 0)
            call_object_setAnimation_battleObject_slashBeastWaveUpdate_80EAE28(4, obj_addr);
        ST16(state + SLASH_WAVE_TIMER, 3);
    }

    /* Count down; act only on the frame it reaches zero */
    u32 timer = LD16(state + SLASH_WAVE_TIMER) - 1;
    ST16(state + SLASH_WAVE_TIMER, timer);
    if (timer != 0)
        return;

    /* Move the beast to its target panel */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    call_naviAi_changePanel_8013CC4_battleObject_slashBeastWaveUpdate_80EAE28(panelX, panelY, obj_addr);

    u32 lockType = slash_wave_pick_lock_type(obj_addr, attackVars_addr);
    call_ai_getTargetObjectPos_result target = call_ai_getTargetObjectPos(obj_addr);
    call_battle_beastJumpLockOn_8026554_result jump =
        call_battle_beastJumpLockOn_8026554(target.r0, target.r1, lockType, lockType, obj_addr);

    u32 newX, newY;
    if (jump.r0 != 0) {
        newX = jump.r0;
        newY = jump.r1;
    } else {
        newX = obj->PanelX;
        newY = obj->PanelY;
    }

    /* Remember where the beast was, then move it */
    u32 oldX = obj->PanelX;
    u32 oldY = obj->PanelY;
    ST8(state + SLASH_WAVE_PREV_X, oldX);
    ST8(state + SLASH_WAVE_PREV_Y, oldY);
    obj->PanelX = newX;
    obj->PanelY = newY;

    call_object_setCoordinatesFromPanels_battleObject_slashBeastWaveUpdate_80EAE28(obj_addr);
    call_object_updateCollisionPanels_battleObject_slashBeastWaveUpdate_80EAE28(obj_addr);

    /* Certain panel patterns on a targeted object also trigger a follow-up */
    if (attackVars->TargetObjectPtr != 0) {
        u32 column = call_GetBattlePanelColumnPattern_battleObject_slashBeastWaveUpdate_80EAE28();
        if (column == 0x31 || column == 0x23 || column == 0x33)
            call_sub_800F2FC_battleObject_slashBeastWaveUpdate_80EAE28(attackVars->TargetObjectPtr, obj_addr);
    }

    /* If the beast actually moved, leave illusions along the path */
    u32 prevX = LD8(state + SLASH_WAVE_PREV_X);
    u32 prevY = LD8(state + SLASH_WAVE_PREV_Y);
    if (prevX != obj->PanelX || prevY != obj->PanelY)
        spawn_panel_illusions(prevX, prevY, obj_addr);

    /* Finish: return to the idle animation and set the phase word */
    call_object_setAnimation_battleObject_slashBeastWaveUpdate_80EAE28(0, obj_addr);
    ST16(state + SLASH_WAVE_PHASE, 8);
}

Next battleObject_slashBeastWaveUpdate_80EAE28(void) {
    /* register form: the callees return new values in r4, r6 and r7, but the
     * original keeps them as on entry (pop {r4,r6,...}), so save them and write them back */
    u32 keepR4 = R4, keepR6 = R6, keepR7 = R7;
    slash_wave_update(R3, R5, keepR7);
    R4 = keepR4;
    R6 = keepR6;
    R7 = keepR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectCheckGuardAction_80EAF1A ── */
/* Check the battle object's current action: return 0xC when the object is
 * performing action 0x52 (guard/shield-style action), otherwise 0. */
u32 get_action_result(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    if (object->CurAction == CUR_ACTION_GUARD)
        return 0xC;
    return 0;
}

/* battle_objectCheckGuardAction_80EAF1A(r5 = battle object) -> r0 */
Next battle_objectCheckGuardAction_80EAF1A(void) {
    R0 = get_action_result(R5);
    RETURN_TO_CALLER();
}

/* ── getSlashBeastWaveAttackLockonTypeMaybe_80EAF26 ── */
/* If the object's current action is "slash beast wave attack" (0x41), return the
 * lock-on type from a per-AI-difficulty lookup table; otherwise return 0. */
u32 get_lockon_type(u32 objectPtr_addr, u32 aiVarsPtr_addr) {
    BattleObject *objectPtr = G(BattleObject, objectPtr_addr);
    AIAttackVars *aiVarsPtr = G(AIAttackVars, aiVarsPtr_addr);
    if (objectPtr->CurAction != CUR_ACTION_BEAST_WAVE_ATTACK)
        return 0;
    return LD8(A_byte_80EB028 + aiVarsPtr->AiDifficultyTier);
}

/* getSlashBeastWaveAttackLockonTypeMaybe_80EAF26(r5 = battle object, r7 = AI attack vars, lr) -> r0 */
Next getSlashBeastWaveAttackLockonTypeMaybe_80EAF26(void) {
    R0 = get_lockon_type(R5, R7);
    RETURN_TO_CALLER();
}

/* ── object_endPwrAtkAction_80EAF36 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_ai_tryUseChipAttack_result;
/* register form: generated wrapper: ai_tryUseChipAttack has no typed C interface yet */
static inline call_ai_tryUseChipAttack_result call_ai_tryUseChipAttack(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_tryUseChipAttack);
    return (call_ai_tryUseChipAttack_result){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_battle_drawCardToHand_800FC7C_result;
/* register form: generated wrapper: battle_drawCardToHand_800FC7C has no typed C interface yet */
static inline call_battle_drawCardToHand_800FC7C_result call_battle_drawCardToHand_800FC7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawCardToHand_800FC7C);
    return (call_battle_drawCardToHand_800FC7C_result){ R2, R3 };
}

typedef struct { u32 r0, r1; bool z, n; } call_battleObject_clearAIDataUnknown_80E1662_result;
/* register form: generated wrapper: battleObject_clearAIDataUnknown_80E1662 has no typed C interface yet */
static inline call_battleObject_clearAIDataUnknown_80E1662_result call_battleObject_clearAIDataUnknown_80E1662(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearAIDataUnknown_80E1662);
    return (call_battleObject_clearAIDataUnknown_80E1662_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: ai_clearPwrAtkStateFromBattleObject_801011A has no typed C interface yet */
static inline void call_ai_clearPwrAtkStateFromBattleObject_801011A(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearPwrAtkStateFromBattleObject_801011A);
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_object_endPwrAtkAction_80EAF36;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_object_endPwrAtkAction_80EAF36 call_object_removePanelReserve_object_endPwrAtkAction_80EAF36(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_object_endPwrAtkAction_80EAF36){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_object_endPwrAtkAction_80EAF36(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_object_endPwrAtkAction_80EAF36;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_object_endPwrAtkAction_80EAF36 call_object_updateCollisionPanels_object_endPwrAtkAction_80EAF36(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_object_endPwrAtkAction_80EAF36){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_object_endPwrAtkAction_80EAF36(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_object_endPwrAtkAction_80EAF36;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_object_endPwrAtkAction_80EAF36 call_object_setFlag1_object_endPwrAtkAction_80EAF36(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_object_endPwrAtkAction_80EAF36){ R1, R2 };
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r0, r3, r4; } call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_object_endPwrAtkAction_80EAF36;
/* register form: generated wrapper: battle_aiAttack_checkMysteryDataUnk_80F02A2 has no typed C interface yet */
static inline call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_object_endPwrAtkAction_80EAF36 call_battle_aiAttack_checkMysteryDataUnk_80F02A2_object_endPwrAtkAction_80EAF36(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiAttack_checkMysteryDataUnk_80F02A2);
    return (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_object_endPwrAtkAction_80EAF36){ R0, R3, R4 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_object_endPwrAtkAction_80EAF36;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_object_endPwrAtkAction_80EAF36 call_object_exitAttackState_object_endPwrAtkAction_80EAF36(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_object_endPwrAtkAction_80EAF36){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_801171C_result_object_endPwrAtkAction_80EAF36;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result_object_endPwrAtkAction_80EAF36 call_object_exitAttackState_801171C_object_endPwrAtkAction_80EAF36(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result_object_endPwrAtkAction_80EAF36){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CUR_ACTION_JUMPTABLE_BASE 0x10  /* CurAction >= 0x10 runs a handler from AIAttackJumptable */
#define CUR_ACTION_CHIP_ATTACK    8     /* the only action that can fire a queued chip attack */
#define NO_CHIP_ATTACK            0xFFFF
#define PENDING_ATTACK_OFFSET     0x1E  /* pending chip-attack record inside the attack state */
#define PENDING_ATTACK_READY_OFF  4     /* byte in that record: nonzero = ready to fire */
#define PENDING_ATTACK_DONE       4     /* halfword status written once the attack has fired */
#define ATTACK_COUNTER_AFTER_FIRE 0x0C

/* Calls the AIAttackJumptable handler at handler_addr with the battle object in r5,
 * the AI state in r6 and the attack state in r7 (register form: mov lr, pc; bx r0). */
static void run_attack_handler(u32 handler_addr, u32 table_offset, u32 battle_object,
                               u32 ai_state, u32 attack_state) {
    R0 = handler_addr;
    R1 = table_offset;
    R5 = battle_object;
    R6 = ai_state;
    R7 = attack_state;
    GUEST_CALL_ADDR(handler_addr);
}

/* Ends a power-attack action. A ready chip attack can fire from the chip-attack action;
 * otherwise the object is moved onto its future panel and the attack state is exited. */
static void end_power_attack_action(u32 battle_object, u32 ai_state, u32 attack_state,
                                    u32 aux4, u32 aux8, u32 aux9, u32 aux11, u32 aux12) {
    u8 cur_action = G(BattleObject, battle_object)->CurAction;

    if (cur_action >= CUR_ACTION_JUMPTABLE_BASE) {
        u32 table_offset = (cur_action - CUR_ACTION_JUMPTABLE_BASE) << 2;
        run_attack_handler(LD32(A_AIAttackJumptable + table_offset), table_offset,
                           battle_object, ai_state, attack_state);

        /* Any action other than the chip attack is finished here. */
        if (G(BattleObject, battle_object)->CurAction != CUR_ACTION_CHIP_ATTACK)
            return;

        if (LD8(attack_state + PENDING_ATTACK_OFFSET + PENDING_ATTACK_READY_OFF) != 0) {
            call_ai_tryUseChipAttack_result fired =
                call_ai_tryUseChipAttack(aux4, battle_object, aux8, aux9, aux11, aux12);
            battle_object = fired.r5;
            ai_state = fired.r6;
            attack_state = fired.r7;

            if (fired.r0 != NO_CHIP_ATTACK) {
                call_battle_drawCardToHand_800FC7C(battle_object);
                ST16(attack_state + PENDING_ATTACK_OFFSET, PENDING_ATTACK_DONE);
                ST8(attack_state + PENDING_ATTACK_OFFSET + PENDING_ATTACK_READY_OFF, 0);
                G(AIState, ai_state)->AttackCounter = ATTACK_COUNTER_AFTER_FIRE;
                call_battleObject_clearAIDataUnknown_80E1662(battle_object);
                return;
            }
        }
    }

    /* Cleanup: drop the power-attack state and snap the object to its future panel. */
    call_ai_clearPwrAtkStateFromBattleObject_801011A(battle_object);

    u8 future_x = G(BattleObject, battle_object)->FuturePanelX;
    G(BattleObject, battle_object)->PanelX = future_x;
    u8 future_y = G(BattleObject, battle_object)->FuturePanelY;
    G(BattleObject, battle_object)->PanelY = future_y;

    call_object_removePanelReserve_object_endPwrAtkAction_80EAF36(future_x, future_y, battle_object);
    call_object_setCoordinatesFromPanels_object_endPwrAtkAction_80EAF36(battle_object);
    ai_state = call_object_updateCollisionPanels_object_endPwrAtkAction_80EAF36(battle_object).r6;

    call_object_clearFlag_object_endPwrAtkAction_80EAF36(0x40, battle_object);
    call_object_setFlag1_object_endPwrAtkAction_80EAF36(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_object);

    /* The original's compare branches to the next instruction either way, so only the call matters. */
    (void)call_GetBattleMode();

    if (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_object_endPwrAtkAction_80EAF36(battle_object, attack_state).r0 != 0)
        call_object_exitAttackState_object_endPwrAtkAction_80EAF36(battle_object, ai_state, attack_state);
    else
        call_object_exitAttackState_801171C_object_endPwrAtkAction_80EAF36(battle_object, ai_state, attack_state);
}

Next object_endPwrAtkAction_80EAF36(void) {
    end_power_attack_action(R5, R6, R7, R4, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── spawnBattleIllusion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getFlip_result;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result call_object_getFlip(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result){ R0 };
}

typedef struct { u32 r0, r2, r3, r5; } call_spawnIllusionObject_80E33FA_result;
/* register form: generated wrapper: spawnIllusionObject_80E33FA has no typed C interface yet */
static inline call_spawnIllusionObject_80E33FA_result call_spawnIllusionObject_80E33FA(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(spawnIllusionObject_80E33FA);
    return (call_spawnIllusionObject_80E33FA_result){ R0, R2, R3, R5 };
}

typedef struct { u32 r0; } call_GetBattleNaviStatsByte_result;
/* register form: generated wrapper: GetBattleNaviStatsByte has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_result call_GetBattleNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetBattleNaviStatsByte);
    return (call_GetBattleNaviStatsByte_result){ R0 };
}

void battle_object_set_extra_var_c(u32 object, u32 value);
/* generated wrapper: battle_objectSetExtraVar3_80E341E calls its typed function battle_object_set_extra_var_c directly (C values, no guest registers) */
static inline void call_sub_80E341E(u32 object, u32 value) {
    battle_object_set_extra_var_c(object, value);
}

/*
 * Spawn a holographic illusion copy of a battle object, then program its
 * flicker rate from the owning navi's stats.
 *
 * Register dance worth noting in the original: r0-r3 are stashed on the
 * stack around the object_getFlip call and popped back shifted one slot
 * (pop {r1-r3}; pop {r0}), so the spawner receives r1=old r0, r2=old r1,
 * r3=old r2, while the old r3 only offsets the OAM attr1 base. r4, r6 and
 * r7 are saved on entry and popped back before returning, so they must
 * reach the caller exactly as they arrived.
 */

#define ILLUSION_ATTR2       0x83E0u     /* dword_80EB01C: fixed attr2 word */
#define ILLUSION_ATTR1_BASE  0x1010014u  /* dword_80EB020: attr1 base, minus old r3 */
#define DEFAULT_PALETTE      0xFu        /* palette slot used by most name IDs */
#define NAME_ID_FIRST        0xA2        /* special name IDs 0x1A1..0x1AB */
#define NAME_ID_LAST         0xAC
#define STATS_INDEX          0x2C        /* navi stats byte queried for flicker */
#define STAT_MID_LO          0xB         /* fast flicker while stat is 0x0B..0x18 */
#define STAT_MID_HI          0x18
#define FLICKER_FAST         1u
#define FLICKER_SLOW         2u

/* OAM attr2 for the illusion: flip state in the top byte, palette slot 0xFF
 * in the low byte; the slot nibble is 0xF unless the object's name ID falls
 * in the special 0x1A1-0x1AB range, where it becomes 0. */
static u32 illusion_attr2(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 flip = call_object_getFlip(obj_addr).r0;
    u32 palette = DEFAULT_PALETTE;

    s32 name_id = (u32)obj->NameID - 0xFF;
    if (name_id >= NAME_ID_FIRST && name_id <= NAME_ID_LAST)
        palette = 0;

    return (((flip << 8) + palette) << 16) + 0xFF;
}

/* Exit state: r4/r6/r7 restored, r5 as the spawner leaves it. */
typedef struct { u32 r4, r6, r7; } SpawnBattleIllusionResult;

static SpawnBattleIllusionResult spawn_battle_illusion(u32 a0, u32 a1, u32 a2, u32 a3,
                                                       u32 obj, u32 r4_in, u32 r6_in,
                                                       u32 r7_in) {
    u32 attr2 = illusion_attr2(obj);
    u32 attr1 = ILLUSION_ATTR1_BASE - a3;

    /* r5 rides through the spawner unchanged and is read again below. */
    call_spawnIllusionObject_80E33FA_result spawned =
        call_spawnIllusionObject_80E33FA(a0, a1, a2, attr2, obj,
                                         ILLUSION_ATTR2, attr1);

    if (spawned.r0 != 0) {
        /* Pick the flicker rate from the navi stats of the alliance. */
        u32 illusion = spawned.r0;
        u32 alliance = LD8(spawned.r5 + oBattleObject_Alliance);
        s32 stat = call_GetBattleNaviStatsByte(alliance, STATS_INDEX).r0;

        u32 flicker;
        if (stat >= STAT_MID_LO && stat <= STAT_MID_HI)
            flicker = FLICKER_FAST;
        else
            flicker = FLICKER_SLOW;
        call_sub_80E341E(illusion, flicker);
    }

    SpawnBattleIllusionResult res;
    res.r4 = r4_in;   /* the original pops these back before returning */
    res.r6 = r6_in;
    res.r7 = r7_in;
    return res;
}

/* spawnBattleIllusion(r0-r3 = spawn arguments, r5 = battle object) -> r5 r6 */
Next spawnBattleIllusion(void) {
    SpawnBattleIllusionResult res =
        spawn_battle_illusion(R0, R1, R2, R3, R5, R4, R6, R7);
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepStateMachine_80EB04C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r6, r7; } call_playerObject_checkDirectionButtons_800FA54_result;
/* register form: generated wrapper: playerObject_checkDirectionButtons_800FA54 has no typed C interface yet */
static inline call_playerObject_checkDirectionButtons_800FA54_result call_playerObject_checkDirectionButtons_800FA54(u32 r5) {
    R5 = r5;
    GUEST_CALL(playerObject_checkDirectionButtons_800FA54);
    return (call_playerObject_checkDirectionButtons_800FA54_result){ R0, R2, R6, R7 };
}

/* Result registers of the step, plus the value that decides the final N/Z flags. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_value;
} AttackStepResult_aiAttack_stepStateMachine_80EB04C;

/* Run the current step handler through its code address.
 * Returns what the handler leaves in r1, which is this function's r1 if no compare follows. */
static u32 run_attack_step(u32 step_offset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = step_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R1;
}

/* register form: C and V come from this compare on one path but must survive from the step
 * handler on the other, so the adapter cannot set them without branching. */
static void set_compare_flags(u32 a, u32 b) {
    SET_FLAGS_CMP(a, b);
}

/* Run one step of the attack, then set ScratchVar once the player's direction input
 * differs from the one stored in AttackBoost2. */
static AttackStepResult_aiAttack_stepStateMachine_80EB04C step_attack_state_machine(u32 object, u32 attack_vars) {
    AttackStepResult_aiAttack_stepStateMachine_80EB04C result;

    /* The state byte is a byte offset into the table of step handlers. */
    u32 step_offset = LD8(attack_vars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80EB074 + step_offset);
    u32 handler_r1 = run_attack_step(step_offset, handler);

    u32 direction_changed = LD32(attack_vars + oAIAttackVars_ScratchVar);
    if (direction_changed != 0) {
        result.r0 = direction_changed;
        result.r1 = handler_r1;
        result.flag_value = direction_changed;
        return result;
    }

    u32 direction = call_playerObject_checkDirectionButtons_800FA54(object).r0;
    u32 stored_direction = LD8(attack_vars + oAIAttackVars_AttackBoost2);
    set_compare_flags(direction, stored_direction);
    result.r1 = stored_direction;

    if (direction == stored_direction) {
        result.r0 = direction;
        result.flag_value = 0;
    } else {
        ST32(attack_vars + oAIAttackVars_ScratchVar, 1);
        result.r0 = 1;
        result.flag_value = 1;
    }
    return result;
}

/* aiAttack_stepStateMachine_80EB04C(r5 = battle object, r7 = AI attack vars) -> r0, r1, flags */
Next aiAttack_stepStateMachine_80EB04C(void) {
    AttackStepResult_aiAttack_stepStateMachine_80EB04C result = step_attack_state_machine(R5, R7);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.flag_value);
    RETURN_TO_CALLER();
}

/* ── battleObject_aiAttackStepMoveTowardTarget_80EB088 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flags_word; } call_object_clearFlag_result;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result call_object_clearFlag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result){ R2 };
}

typedef struct { u32 move_state, aux_4; bool z, n, c, v; } call_object_canMove_result;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result call_object_canMove(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 panel_x, panel_y, aux_2, aux_3, aux_4, object, aux_6, aux_7; } call_battleObject_tryGetNextPanelInFacingDirection_800F964_result;
/* register form: generated wrapper: battleObject_tryGetNextPanelInFacingDirection_800F964 has no typed C interface yet */
static inline call_battleObject_tryGetNextPanelInFacingDirection_800F964_result call_battleObject_tryGetNextPanelInFacingDirection_800F964(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_tryGetNextPanelInFacingDirection_800F964);
    return (call_battleObject_tryGetNextPanelInFacingDirection_800F964_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 panel_x, panel_y, aux_2, aux_3, aux_4, object, aux_6, aux_7; } call_sub_800F998_result;
/* register form: generated wrapper: sub_800F998 has no typed C interface yet */
static inline call_sub_800F998_result call_sub_800F998(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_800F998);
    return (call_sub_800F998_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 panel_x, panel_y, aux_2, aux_3, aux_4, object, aux_6, aux_7; } call_battle_findPanelInAllianceDir_result;
/* register form: generated wrapper: battle_findPanelInAllianceDir has no typed C interface yet */
static inline call_battle_findPanelInAllianceDir_result call_battle_findPanelInAllianceDir(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_findPanelInAllianceDir);
    return (call_battle_findPanelInAllianceDir_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline void call_object_reservePanel_battleObject_aiAttackStepMoveTowardTarget_80EB088(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
}

/* register form: generated wrapper: calc8DirBitmaskTowardsPoint_801BE04 has no typed C interface yet */
static inline u32 call_calc8DirBitmaskTowardsPoint_801BE04(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(calc8DirBitmaskTowardsPoint_801BE04);
    return R0;
}

typedef struct { u32 ai_flags; } call_SetAIDataUnk0x48Flag_result;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result call_SetAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result){ R3 };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 sum; bool v; } call_tableAddSaturatedByte_800AB46_result;
/* register form: generated wrapper: tableAddSaturatedByte_800AB46 has no typed C interface yet */
static inline call_tableAddSaturatedByte_800AB46_result call_tableAddSaturatedByte_800AB46(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
    return (call_tableAddSaturatedByte_800AB46_result){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 mystery_check, aux_1, aux_3, aux_4; bool c, v; } call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battleObject_aiAttackStepMoveTowardTarget_80EB088;
/* register form: generated wrapper: battle_aiAttack_checkMysteryDataUnk_80F02A2 has no typed C interface yet */
static inline call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battleObject_aiAttackStepMoveTowardTarget_80EB088 call_battle_aiAttack_checkMysteryDataUnk_80F02A2_battleObject_aiAttackStepMoveTowardTarget_80EB088(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiAttack_checkMysteryDataUnk_80F02A2);
    return (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battleObject_aiAttackStepMoveTowardTarget_80EB088){ R0, R1, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 anim_result; } call_object_setAnimation_result;
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline call_object_setAnimation_result call_object_setAnimation(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
    return (call_object_setAnimation_result){ R1 };
}

typedef struct { u32 aux_0, aux_1, aux_2, aux_3, aux_6, aux_7; bool z, n, c, v; } call_object_exitAttackState_result_battleObject_aiAttackStepMoveTowardTarget_80EB088;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_battleObject_aiAttackStepMoveTowardTarget_80EB088 call_object_exitAttackState_battleObject_aiAttackStepMoveTowardTarget_80EB088(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_battleObject_aiAttackStepMoveTowardTarget_80EB088){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 aux_0, aux_1, aux_2, aux_3, aux_6, aux_7; bool z, n, c, v; } call_object_exitAttackState_801171C_result_battleObject_aiAttackStepMoveTowardTarget_80EB088;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result_battleObject_aiAttackStepMoveTowardTarget_80EB088 call_object_exitAttackState_801171C_battleObject_aiAttackStepMoveTowardTarget_80EB088(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result_battleObject_aiAttackStepMoveTowardTarget_80EB088){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel coordinates chosen as the step target. x == 0 means no usable target. */
typedef struct {
    u32 x;
    u32 y;
} PanelPos;

/* The chosen target, plus the object word the search routine left behind
 * (the object itself when the tier does not run a search). */
typedef struct {
    PanelPos pos;
    u32 object_after_search;
} MoveTarget;

/* Pick the step target by AI difficulty tier:
 *   0: next panel in the facing direction
 *   1: panel toward the target (sub_800F998)
 *   2: the stored target panel
 *   3: panel in the alliance direction
 * Any other tier yields no target.
 * object and vars are guest addresses, since the wrappers take them as u32. */
static MoveTarget choose_move_target(u32 object, u32 vars) {
    MoveTarget choice;
    u32 boost = G(AIAttackVars, vars)->AttackBoost2;
    u32 tier = G(AIAttackVars, vars)->AiDifficultyTier;

    choice.pos.x = 0;
    choice.pos.y = 0;
    choice.object_after_search = object;

    if (tier == 0) {
        call_battleObject_tryGetNextPanelInFacingDirection_800F964_result next =
            call_battleObject_tryGetNextPanelInFacingDirection_800F964(boost, object);
        choice.pos.x = next.panel_x;
        choice.pos.y = next.panel_y;
        choice.object_after_search = next.object;
    } else if (tier == 1) {
        u32 panel_x = G(BattleObject, object)->PanelX;
        u32 panel_y = G(BattleObject, object)->PanelY;
        call_sub_800F998_result toward =
            call_sub_800F998(panel_x, panel_y, boost, object);
        choice.pos.x = toward.panel_x;
        choice.pos.y = toward.panel_y;
        choice.object_after_search = toward.object;
    } else if (tier == 2) {
        choice.pos.x = G(AIAttackVars, vars)->TargetPanelX;
        choice.pos.y = G(AIAttackVars, vars)->TargetPanelY;
    } else if (tier == 3) {
        call_battle_findPanelInAllianceDir_result alliance =
            call_battle_findPanelInAllianceDir(boost, object);
        choice.pos.x = alliance.panel_x;
        choice.pos.y = alliance.panel_y;
        choice.object_after_search = alliance.object;
    }
    return choice;
}

/* Failure path: the step ends through one of the two exit routines.
 * The exit routine chosen depends on the mystery check. */
static void finish_failed_step(u32 object, u32 exit_context, u32 vars) {
    if (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_battleObject_aiAttackStepMoveTowardTarget_80EB088(object, vars).mystery_check)
        call_object_exitAttackState_battleObject_aiAttackStepMoveTowardTarget_80EB088(object, exit_context, vars);
    else
        call_object_exitAttackState_801171C_battleObject_aiAttackStepMoveTowardTarget_80EB088(object, exit_context, vars);
}

/* Step the object toward its AI target panel.
 * Returns the object word left by the last exposed callee (the search
 * routine on the tiers that run one, else the object itself); the adapter
 * writes it back. C and V end up as left by the last callee (the mystery
 * check or the exit routine), so the adapter sets no flags. */
static u32 ai_attack_step_move_toward_target(u32 object, u32 exit_context, u32 vars) {
    MoveTarget choice;
    PanelPos target;
    u32 direction;
    u32 object_after_search = object;

    /* Clear bit 22 of the object flags before checking movement. */
    call_object_clearFlag(1u << 22, object);

    if (call_object_canMove(object).z) {
        finish_failed_step(object, exit_context, vars);
        return object_after_search;
    }

    G(AIAttackVars, vars)->ScratchVar = 0;
    G(AIAttackVars, vars)->Unk_32 = 0;

    choice = choose_move_target(object, vars);
    target = choice.pos;
    object_after_search = choice.object_after_search;
    if (target.x == 0) {
        finish_failed_step(object, exit_context, vars);
        return object_after_search;
    }

    /* Store the target as both the attack's target and the object's future panel. */
    G(AIAttackVars, vars)->TargetPanelX = target.x;
    G(BattleObject, object)->FuturePanelX = target.x;
    G(AIAttackVars, vars)->TargetPanelY = target.y;
    G(BattleObject, object)->FuturePanelY = target.y;
    call_object_reservePanel_battleObject_aiAttackStepMoveTowardTarget_80EB088(target.x, target.y, object);

    /* Work out the direction from the current panel to the target. */
    direction = call_calc8DirBitmaskTowardsPoint_801BE04(
        G(AIAttackVars, vars)->TargetPanelX,
        G(AIAttackVars, vars)->TargetPanelY,
        G(BattleObject, object)->PanelX,
        G(BattleObject, object)->PanelY);
    call_SetAIDataUnk0x48Flag(direction, object);

    call_object_setFlag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    call_tableAddSaturatedByte_800AB46(G(BattleObject, object)->Alliance, 4, 1);

    /* If the mystery check passes, play animation 4. */
    if (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_battleObject_aiAttackStepMoveTowardTarget_80EB088(object, vars).mystery_check)
        call_object_setAnimation(4, object);

    G(AIAttackVars, vars)->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    /* The original stores a halfword at HitElement: HitElement = 4, AttackElement = 0. */
    G(AIAttackVars, vars)->HitElement = AI_ATTACK_STEP_START;
    G(AIAttackVars, vars)->AttackElement = 0;
    return object_after_search;
}

Next battleObject_aiAttackStepMoveTowardTarget_80EB088(void) {
    R5 = ai_attack_step_move_toward_target(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttack_applyPanelMove_80EB128 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 ai_flags; u32 ai_data; } call_ClearAIDataUnk0x48Flag_result;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result call_ClearAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result){ R1, R3 };
}

typedef struct {
    u32 panel_work_a;
    u32 object_out;
    u32 panel_work_b;
    u32 panel_work_c;
    u32 toolkit_out;
} call_naviAi_changePanel_8013CC4_result;
/* register form: generated wrapper: naviAi_changePanel_8013CC4 has no typed C interface yet */
static inline call_naviAi_changePanel_8013CC4_result call_naviAi_changePanel_8013CC4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(naviAi_changePanel_8013CC4);
    return (call_naviAi_changePanel_8013CC4_result){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 reserve_status; } call_object_removePanelReserve_result_battle_aiAttack_applyPanelMove_80EB128;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battle_aiAttack_applyPanelMove_80EB128 call_object_removePanelReserve_battle_aiAttack_applyPanelMove_80EB128(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battle_aiAttack_applyPanelMove_80EB128){ R3 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_aiAttack_applyPanelMove_80EB128(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct {
    u32 collision_a;
    u32 collision_b;
    u32 collision_c;
    u32 collision_d;
    u32 collision_e;
    bool carry;
    bool overflow;
} call_object_updateCollisionPanels_result;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result call_object_updateCollisionPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 get_battle_panel_column_pattern(u32 toolkit);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern(void) {
    return get_battle_panel_column_pattern(A_eToolkit);
}

typedef struct {
    u32 face_a;
    u32 face_b;
    u32 face_c;
    u32 face_d;
    u32 object_out;
    u32 face_e;
    u32 face_f;
} call_sub_800F2FC_result;
void face_target(u32 targetObj, u32 obj_addr);
/* generated wrapper: battleObject_faceTargetObject_800F2FC calls its typed function face_target directly (C values, no guest registers) */
static inline void call_sub_800F2FC(u32 targetObj, u32 obj_addr) {
    face_target(targetObj, obj_addr);
}

typedef struct {
    u32 mystery_absent;
    u32 mystery_a;
    u32 mystery_b;
    u32 mystery_c;
    bool carry;
    bool overflow;
} call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battle_aiAttack_applyPanelMove_80EB128;
/* register form: generated wrapper: battle_aiAttack_checkMysteryDataUnk_80F02A2 has no typed C interface yet */
static inline call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battle_aiAttack_applyPanelMove_80EB128 call_battle_aiAttack_checkMysteryDataUnk_80F02A2_battle_aiAttack_applyPanelMove_80EB128(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiAttack_checkMysteryDataUnk_80F02A2);
    return (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battle_aiAttack_applyPanelMove_80EB128){ R0, R1, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 anim_out; } call_object_setAnimation_result_battle_aiAttack_applyPanelMove_80EB128;
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline call_object_setAnimation_result_battle_aiAttack_applyPanelMove_80EB128 call_object_setAnimation_battle_aiAttack_applyPanelMove_80EB128(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
    return (call_object_setAnimation_result_battle_aiAttack_applyPanelMove_80EB128){ R1 };
}

/* Constants for the flag helper and the step below. */
static const u32 AI_FLAG_CLEAR_MASK_battle_aiAttack_applyPanelMove_80EB128 = 0xF;      /* AI flag bits cleared at the start of a step */
static const u32 S32_SIGN_BIT = 0x80000000u;    /* bit 31: makes a signed overflow in a subtraction */
static const u32 S32_MAX_VALUE = 0x7FFFFFFFu;   /* largest positive signed 32-bit value */
static const u32 U32_ALL_ONES = 0xFFFFFFFFu;    /* every bit set: -1 as a 32-bit value */

/* Panel column pattern IDs that trigger the reaction (no names in the game data yet). */
static const u32 COLUMN_PATTERN_REACTION_A = 0x31;
static const u32 COLUMN_PATTERN_REACTION_B = 0x23;
static const u32 COLUMN_PATTERN_REACTION_C = 0x33;

/* animation: panel-move follow-up (no name yet) */
static const u32 ANIM_PANEL_MOVE_FOLLOWUP = 3;

/* CMP operands whose C and V flags match the given values. Used when the
 * final flags come from a callee's result, so the adapter can set them with
 * SET_FLAGS_CMP. N and Z are clobbered, so their values don't matter. */
typedef struct {
    u32 lhs;
    u32 rhs;
} CmpOperands_battle_aiAttack_applyPanelMove_80EB128;

static CmpOperands_battle_aiAttack_applyPanelMove_80EB128 cmp_operands_for_cv(bool carry, bool overflow) {
    CmpOperands_battle_aiAttack_applyPanelMove_80EB128 ops;
    if (overflow) {
        if (carry) {                       /* C=1 V=1 */
            ops.lhs = S32_SIGN_BIT; ops.rhs = 1u;
        } else {                           /* C=0 V=1 */
            ops.lhs = S32_MAX_VALUE; ops.rhs = U32_ALL_ONES;
        }
    } else {
        if (carry) {                       /* C=1 V=0 */
            ops.lhs = 1u; ops.rhs = 0u;
        } else {                           /* C=0 V=0 */
            ops.lhs = 0u; ops.rhs = 1u;
        }
    }
    return ops;
}

/* What the step returns: the flags to reproduce, and the battle object the
 * caller sees in its object register. */
typedef struct {
    CmpOperands_battle_aiAttack_applyPanelMove_80EB128 flags;
    BattleObject *battle_object;
} ApplyPanelMoveResult;

/* Count down the AI attack step. When the step ends, move the battle object to its
 * future panel, refresh its collision and position, and set the next animation
 * and hit element. */
static ApplyPanelMoveResult battle_aiAttack_applyPanelMove(BattleObject *battle_object, AIAttackVars *attack_vars) {
    u32 object_addr = (u32)(uintptr_t)battle_object;
    u32 attack_addr = (u32)(uintptr_t)attack_vars;
    u16 step_timer;
    u32 target_object;
    u32 column;
    u8 panel_x, panel_y, future_x, future_y;
    call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_battle_aiAttack_applyPanelMove_80EB128 mystery;
    ApplyPanelMoveResult result;

    call_ClearAIDataUnk0x48Flag(AI_FLAG_CLEAR_MASK_battle_aiAttack_applyPanelMove_80EB128, object_addr);

    step_timer = attack_vars->StepTimer;
    attack_vars->StepTimer = step_timer - 1;
    if (step_timer != 1) {
        /* Step still running: the final C/V are those of step_timer - 1,
         * which match a CMP of step_timer against 1. */
        result.flags.lhs = step_timer;
        result.flags.rhs = 1u;
        result.battle_object = battle_object;
        return result;
    }

    /* Step finished: leave the current panel and land on the future one. */
    panel_x = battle_object->PanelX;
    panel_y = battle_object->PanelY;
    call_naviAi_changePanel_8013CC4(panel_x, panel_y, object_addr);

    future_x = battle_object->FuturePanelX;
    battle_object->PanelX = future_x;
    future_y = battle_object->FuturePanelY;
    battle_object->PanelY = future_y;

    call_object_removePanelReserve_battle_aiAttack_applyPanelMove_80EB128(future_x, future_y, object_addr);
    call_object_setCoordinatesFromPanels_battle_aiAttack_applyPanelMove_80EB128(object_addr);
    call_object_updateCollisionPanels(object_addr);

    /* If a target object is set and stands on a qualifying column, run the
     * target-side update. The target pointer is read again after the column
     * query, as the original does. */
    target_object = attack_vars->TargetObjectPtr;
    if (target_object != 0) {
        column = call_GetBattlePanelColumnPattern();
        if (column == COLUMN_PATTERN_REACTION_A ||
            column == COLUMN_PATTERN_REACTION_B ||
            column == COLUMN_PATTERN_REACTION_C) {
            call_sub_800F2FC(attack_vars->TargetObjectPtr, object_addr);
        }
    }

    /* The mystery-data check is the last call on every path. It leaves the
     * object as it was passed in, so that is the object the caller sees, and
     * its C/V are the final flags. */
    mystery = call_battle_aiAttack_checkMysteryDataUnk_80F02A2_battle_aiAttack_applyPanelMove_80EB128(object_addr, attack_addr);
    if (mystery.mystery_absent != 0) {
        call_object_setAnimation_battle_aiAttack_applyPanelMove_80EB128(ANIM_PANEL_MOVE_FOLLOWUP, object_addr);
    }

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
    /* The next-step value is written as one halfword: the low byte goes to
     * HitElement and the high byte to AttackElement. */
    attack_vars->HitElement = AI_ATTACK_STEP_NEXT_STEP;
    attack_vars->AttackElement = AI_ATTACK_STEP_NEXT_STEP >> 8;

    result.flags = cmp_operands_for_cv(mystery.carry, mystery.overflow);
    result.battle_object = battle_object;
    return result;
}

/* battle_aiAttack_applyPanelMove_80EB128(battle object, AI attack vars)
 * Outputs: the battle object register, and C and V, which the typed function
 * gives back as CMP operands. */
Next battle_aiAttack_applyPanelMove_80EB128(void) {
    ApplyPanelMoveResult result = battle_aiAttack_applyPanelMove(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = (u32)(uintptr_t)result.battle_object;
    SET_FLAGS_CMP(result.flags.lhs, result.flags.rhs);
    RETURN_TO_CALLER();
}

/* ── aiAttack_TimerTickEnd_80EB194 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_aiAttack_TimerTickEnd_80EB194(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_aiAttack_TimerTickEnd_80EB194;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_aiAttack_TimerTickEnd_80EB194 call_object_setFlag1_aiAttack_TimerTickEnd_80EB194(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_aiAttack_TimerTickEnd_80EB194){ R1, R2 };
}

typedef struct { u32 r0, r1, r3, r4; bool c, v; } call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_aiAttack_TimerTickEnd_80EB194;
/* register form: generated wrapper: battle_aiAttack_checkMysteryDataUnk_80F02A2 has no typed C interface yet */
static inline call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_aiAttack_TimerTickEnd_80EB194 call_battle_aiAttack_checkMysteryDataUnk_80F02A2_aiAttack_TimerTickEnd_80EB194(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiAttack_checkMysteryDataUnk_80F02A2);
    return (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_aiAttack_TimerTickEnd_80EB194){ R0, R1, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_setAnimation_result_aiAttack_TimerTickEnd_80EB194;
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline call_object_setAnimation_result_aiAttack_TimerTickEnd_80EB194 call_object_setAnimation_aiAttack_TimerTickEnd_80EB194(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
    return (call_object_setAnimation_result_aiAttack_TimerTickEnd_80EB194){ R1 };
}

/* aiAttack_TimerTickEnd_80EB194 (0x080EB194): counts the attack step timer down.
 * While the timer is still running, nothing else happens. When it expires, the
 * object's moving flag is cleared and set again, the timer reloads from the
 * attack duration, and the object plays its animation 0 if the mystery-data
 * check passes. Either way, the hit element is then set to 0xC.
 *
 * Flags: the original's last C/V setter decides them. Running timer: SUBS of the
 * old timer minus 1, equal to CMP(old, 1). Expired without animation: the
 * mystery check's C/V. Expired with animation: C/V left by object_setAnimation,
 * which this port does not reproduce (approximated below). */

typedef struct {
    u32 lhs; /* SET_FLAGS_CMP(lhs, rhs) reproduces the wanted C and V */
    u32 rhs;
} FlagOperands;

/* Operands for CMP(lhs, rhs) that leave the given carry (C) and overflow (V). */
static FlagOperands flags_for_carry_overflow(bool carry, bool overflow) {
    FlagOperands f;
    if (carry) {
        if (overflow) {            /* C=1 V=1 */
            f.lhs = 0x80000000u; f.rhs = 1u;
        } else {                   /* C=1 V=0 */
            f.lhs = 1u; f.rhs = 0u;
        }
    } else {
        if (overflow) {            /* C=0 V=1 */
            f.lhs = 0x7FFFFFFFu; f.rhs = 0xFFFFFFFFu;
        } else {                   /* C=0 V=0 */
            f.lhs = 0u; f.rhs = 1u;
        }
    }
    return f;
}

static FlagOperands ai_attack_timer_tick_end(u32 object, u32 attackVars) {
    u32 oldTimer = LD16(attackVars + oAIAttackVars_StepTimer);
    u32 newTimer = oldTimer - 1u;   /* 32-bit subtraction, as the original */
    ST16(attackVars + oAIAttackVars_StepTimer, newTimer);

    if (newTimer != 0) {
        /* Timer still running: flags are those of the subtraction. */
        FlagOperands running = { oldTimer, 1u };
        return running;
    }

    /* Timer expired: restart the movement flag and reload the timer. */
    call_object_clearFlag_aiAttack_TimerTickEnd_80EB194(0x40u, object);
    call_object_setFlag1_aiAttack_TimerTickEnd_80EB194(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    ST16(attackVars + oAIAttackVars_StepTimer,
         LD16(attackVars + oAIAttackVars_AttackDuration));

    call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result_aiAttack_TimerTickEnd_80EB194 check =
        call_battle_aiAttack_checkMysteryDataUnk_80F02A2_aiAttack_TimerTickEnd_80EB194(object, attackVars);

    bool animated = false;
    if (check.r0 != 0) {
        call_object_setAnimation_aiAttack_TimerTickEnd_80EB194(0u, object);
        animated = true;
    }

    /* Hit element is stored at its own offset (not at the base of the struct). */
    ST16(attackVars + oAIAttackVars_HitElement, 0xCu);

    if (animated) {
        /* Approximation: the original's C/V come from object_setAnimation's
         * internals, which the wrapper does not expose. */
        return flags_for_carry_overflow(false, false);
    }
    /* No animation: the mystery check's C/V are the last ones set. */
    return flags_for_carry_overflow(check.c, check.v);
}

/* aiAttack_TimerTickEnd_80EB194: r5 = object, r7 = attack vars (AI attack state) */
Next aiAttack_TimerTickEnd_80EB194(void) {
    FlagOperands flags = ai_attack_timer_tick_end(R5, R7);
    SET_FLAGS_CMP(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepRunDecrement_80EB1C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py)
 * The three routines below keep their generated wrappers. Each returns several values
 * that the decrement reads (and the exits return the flags it needs), and no typed
 * interface yet returns all of them. The battle object is passed in and returned
 * unchanged, because the wrappers do not report it as an output. */

typedef struct { u32 success, scratch_a, scratch_b, ai_data, exit_param, attack_vars; } call_battle_RollNaviStatChance_8013FAE_result;
/* register form: generated wrapper: battle_RollNaviStatChance_8013FAE has no typed C interface yet */
static inline call_battle_RollNaviStatChance_8013FAE_result call_battle_RollNaviStatChance_8013FAE(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_RollNaviStatChance_8013FAE);
    return (call_battle_RollNaviStatChance_8013FAE_result){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 check_result, scratch_a, scratch_b; } call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result;
/* register form: generated wrapper: battle_aiAttack_checkMysteryDataUnk_80F02A2 has no typed C interface yet */
static inline call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result call_battle_aiAttack_checkMysteryDataUnk_80F02A2(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_aiAttack_checkMysteryDataUnk_80F02A2);
    return (call_battle_aiAttack_checkMysteryDataUnk_80F02A2_result){ R0, R3, R4 };
}

typedef struct { u32 result, scratch_a, scratch_b, scratch_c, exit_param, attack_vars; bool z, n, c, v; } call_object_exitAttackState_result;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result call_object_exitAttackState(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 result, scratch_a, scratch_b, scratch_c, exit_param, attack_vars; bool z, n, c, v; } call_object_exitAttackState_801171C_result;
/* register form: generated wrapper: object_exitAttackState_801171C has no typed C interface yet */
static inline call_object_exitAttackState_801171C_result call_object_exitAttackState_801171C(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState_801171C);
    return (call_object_exitAttackState_801171C_result){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* A CMP operand pair: SET_FLAGS_CMP(cmp_a, cmp_b) leaves C and V as requested. */
typedef struct {
    u32 cmp_a;
    u32 cmp_b;
} CmpOperands;

/* Returns operands whose CMP sets C = carry and V = overflow. */
static CmpOperands cmp_operands_for_flags(bool carry, bool overflow) {
    CmpOperands ops;
    if (overflow) {
        if (carry) {
            ops.cmp_a = 0x80000000u; ops.cmp_b = 1u;            /* C=1 V=1 */
        } else {
            ops.cmp_a = 0x7FFFFFFFu; ops.cmp_b = 0xFFFFFFFFu;   /* C=0 V=1 */
        }
    } else {
        if (carry) {
            ops.cmp_a = 1u; ops.cmp_b = 0u;                     /* C=1 V=0 */
        } else {
            ops.cmp_a = 0u; ops.cmp_b = 1u;                     /* C=0 V=0 */
        }
    }
    return ops;
}

/* The flags to leave behind, plus the battle object (unchanged by the callees). */
typedef struct {
    CmpOperands flags;
    u32 battle_object;
} AttackStepResult;

/* Counts down the attack step timer. While it is still running, only the timer
 * changes. When it expires, the teardown scratch byte gets the attack boost (or 0),
 * then the attack state is exited. The callees can change the AI data, the exit
 * parameter and the attack vars, so the code keeps using the values they return.
 * Returns the flags the original leaves behind. */
static AttackStepResult ai_attack_step_run_decrement(u32 ai_data, u32 battle_object, u32 exit_param, u32 attack_vars) {
    AIAttackVars *vars = G(AIAttackVars, attack_vars);
    u16 timer_before = vars->StepTimer;
    s32 timer = timer_before - 1;
    vars->StepTimer = timer;

    CmpOperands flags;
    if (timer > 0) {
        /* Still counting down: only the timer changed. The decrement sets
         * C = (old timer != 0) and never sets V for a 16-bit value. */
        flags = cmp_operands_for_flags(timer_before != 0, false);
    } else {
        /* Expired: pick the boost for the teardown scratch (tier 1 skips the roll),
         * then leave the attack state through the exit routine the check selects. */
        u8 boost = 0;
        if (vars->AiDifficultyTier != 1) {
            call_battle_RollNaviStatChance_8013FAE_result roll =
                call_battle_RollNaviStatChance_8013FAE(battle_object);
            ai_data = roll.ai_data;
            exit_param = roll.exit_param;
            attack_vars = roll.attack_vars;
            vars = G(AIAttackVars, attack_vars);
            if (roll.success != 0)
                boost = vars->AttackBoost2;
        }
        G(AIData, ai_data)->AttackTeardownScratch = boost;

        if (call_battle_aiAttack_checkMysteryDataUnk_80F02A2(battle_object, attack_vars).check_result != 0) {
            call_object_exitAttackState_result exit_state =
                call_object_exitAttackState(battle_object, exit_param, attack_vars);
            flags = cmp_operands_for_flags(exit_state.c, exit_state.v);
        } else {
            call_object_exitAttackState_801171C_result exit_state_alt =
                call_object_exitAttackState_801171C(battle_object, exit_param, attack_vars);
            flags = cmp_operands_for_flags(exit_state_alt.c, exit_state_alt.v);
        }
    }

    return (AttackStepResult){ flags, battle_object };
}

/* ai_attackStepRunDecrement_80EB1C4: 080EB1C4-080EB1F8 THUMB
 *   inputs:  r4 r5 r6 r7 lr
 *   outputs: c v r1 r2 r3 r6 r7 lr
 *   clobbers (unused by callers): nz r0
 *   preserved: r4 */
Next ai_attackStepRunDecrement_80EB1C4(void) {
    AttackStepResult result = ai_attack_step_run_decrement(R4, R5, R6, R7);
    R5 = result.battle_object;
    SET_FLAGS_CMP(result.flags.cmp_a, result.flags.cmp_b);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackDispatch_80EB436 ── */
/* battle_aiAttackDispatch_80EB436: 080EB436-080EB450 THUMB, bn6f asm31.s:116288
 *
 * Looks up the attack handler for the current AI attack's hit element and calls it.
 * The original indexes the jump table with the raw element byte (no scaling), so the
 * lookup does the same. The handler returns to this routine, which then returns to
 * the original caller.
 */

/* Calls the handler at `handler` with r0 = hit element and r1 = handler address.
 * Equivalent to: mov lr, pc; bx r1 */
static void call_attack_handler(u32 hitElement, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = hitElement;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Reads the hit element from the attack vars at `attackVars` (r7) and calls the
 * matching handler from the jump table. */
static void ai_attack_dispatch(u32 attackVars) {
    u8 hitElement = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_jt_80EB448 + hitElement);
    call_attack_handler(hitElement, handler);
}

/* Entry point. The original's push {lr} / pop {pc} pair is replaced by the
 * return at the end. Note: the handler call overwrites LR, so the return
 * relies on the call helper restoring the caller's LR. Verify this against the
 * test harness. */
Next battle_aiAttackDispatch_80EB436(void) {
    ai_attack_dispatch(R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_busterFireStep_80EB450 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_sub_80EB450(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; bool v; } call_ai_clearAttackVar_result;
/* register form: generated wrapper: ai_clearAttackVar has no typed C interface yet */
static inline call_ai_clearAttackVar_result call_ai_clearAttackVar(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearAttackVar);
    return (call_ai_clearAttackVar_result){ R3, R4, R5, R6, R7, R8, R9, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_80EB450;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_80EB450 call_object_setFlag1_sub_80EB450(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_80EB450){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80EB450;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80EB450 call_PlaySoundEffect_sub_80EB450(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80EB450){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0; } call_object_getFrontDirection_result;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result call_object_getFrontDirection(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result){ R0 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_object_spawnLinkedType3_result;
/* register form: generated wrapper: object_spawnLinkedType3 has no typed C interface yet */
static inline call_object_spawnLinkedType3_result call_object_spawnLinkedType3(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnLinkedType3);
    return (call_object_spawnLinkedType3_result){ R0, R1, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_SpawnObjectOnFrontPanel_800FAAC_result;
/* register form: generated wrapper: battle_SpawnObjectOnFrontPanel_800FAAC has no typed C interface yet */
static inline call_battle_SpawnObjectOnFrontPanel_800FAAC_result call_battle_SpawnObjectOnFrontPanel_800FAAC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_SpawnObjectOnFrontPanel_800FAAC);
    return (call_battle_SpawnObjectOnFrontPanel_800FAAC_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80EB450;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80EB450 call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80EB450(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80EB450){ R1, R2, R3, R5 };
}

/* AI attack step.
 * obj = BattleObject (r5), vars = AIAttackVars (r7), arg2 = r2 (passed to the sound and spawn calls).
 * Frame 1 (AttackElement == 0) starts the attack: animation, attack-var reset, flag.
 * The frame where StepTimer == 1 plays the buster sound and spawns the attack objects.
 * Every call advances StepTimer; past step 4 the hit element is set. */
static void ai_attackStep(u32 arg2, u32 obj, u32 vars)
{
    /* First frame of the attack: start the animation and reset attack state. */
    if (G(AIAttackVars, vars)->AttackElement == 0) {
        call_object_setAnimation_sub_80EB450(0xE, obj);

        call_ai_clearAttackVar_result cleared = call_ai_clearAttackVar(obj);
        obj = cleared.r5;
        vars = cleared.r7;

        arg2 = call_object_setFlag1_sub_80EB450(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj).r2;

        G(AIAttackVars, vars)->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
        G(AIAttackVars, vars)->StepTimer = 0;
    }

    /* Second frame: play the buster sound and spawn the attack objects. */
    if (G(AIAttackVars, vars)->StepTimer == 1) {
        call_PlaySoundEffect_result_sub_80EB450 sfx = call_PlaySoundEffect_sub_80EB450(SOUND_BUSTER_6A, arg2);
        obj = sfx.r5;
        vars = sfx.r7;
        arg2 = sfx.r2;

        if (G(AIAttackVars, vars)->AiDifficultyTier == 2) {
            /* Hard tier: second sound, then a linked spawn in front of the panel. */
            sfx = call_PlaySoundEffect_sub_80EB450(0xFF, arg2);
            obj = sfx.r5;
            vars = sfx.r7;
            arg2 = sfx.r2;

            u32 damage = LD32(vars + oAIAttackVars_Damage);
            u32 scratch = LD32(vars + oAIAttackVars_ScratchVar);

            u32 frontDir = call_object_getFrontDirection(obj).r0;
            u32 column = frontDir + (u32)G(BattleObject, obj)->PanelX;
            u32 row = G(BattleObject, obj)->PanelY;
            call_object_getCoordinatesForPanels_result panel =
                call_object_getCoordinatesForPanels(column, row);

            call_object_spawnLinkedType3_result linked = call_object_spawnLinkedType3(
                panel.r0, panel.r1, 0xCu << 16, 6, obj, damage, scratch);

            /* Spawn the attack object at obj + 0x4C (r7 for the call). */
            call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80EB450(
                linked.r0, linked.r1, linked.r2, linked.r3, linked.r4, obj, obj + 0x4C);
        } else {
            /* Other tiers: one battle object spawn, and three on tier 1. */
            call_battle_SpawnObjectOnFrontPanel_800FAAC_result shot =
                call_battle_SpawnObjectOnFrontPanel_800FAAC(
                    G(AIAttackVars, vars)->AttackBoost2, LD32(vars + oAIAttackVars_Damage),
                    arg2, 0x18u << 16, obj);
            obj = shot.r5;
            vars = shot.r7;
            arg2 = shot.r2;
            G(AIAttackVars, vars)->ChargeCycles = shot.r0;

            u32 tier = G(AIAttackVars, vars)->AiDifficultyTier;
            if (tier == 1) {
                G(AIAttackVars, vars)->TimerOrCycles = 1;
                call_battle_SpawnObjectOnFrontPanel_800FAAC_result second =
                    call_battle_SpawnObjectOnFrontPanel_800FAAC(
                        LD16(vars + oAIAttackVars_AttackBoost2), LD32(vars + oAIAttackVars_Damage),
                        arg2, 0x18u << 16, obj);
                obj = second.r5;
                vars = second.r7;
                arg2 = second.r2;

                G(AIAttackVars, vars)->TimerOrCycles = 0xFF;
                call_battle_SpawnObjectOnFrontPanel_800FAAC_result third =
                    call_battle_SpawnObjectOnFrontPanel_800FAAC(
                        LD16(vars + oAIAttackVars_AttackBoost2), LD32(vars + oAIAttackVars_Damage),
                        arg2, 0x18u << 16, obj);
                obj = third.r5;
                vars = third.r7;
                arg2 = third.r2;

                /* r4 is 5 on this path (the battle calls preserve it). */
                call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80EB450(
                    third.r0, third.r1, third.r2, third.r3, 5, obj, obj + 0x4C);
            } else {
                /* r0 holds the tier byte here; r4 is 5. */
                call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80EB450(
                    tier, shot.r1, shot.r2, shot.r3, 5, obj, obj + 0x4C);
            }
        }
    }

    /* Advance the step timer. Past step 4, mark the element that hits. */
    u32 stepTimer = (u32)G(AIAttackVars, vars)->StepTimer + 1;
    G(AIAttackVars, vars)->StepTimer = stepTimer;
    if (stepTimer > 4)
        ST16(vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_START);
}

/* aiAttack_busterFireStep_80EB450: inputs r2 r5 r7. Outputs are left by the wrapper calls.
 * The original pushes and pops r4, r6 and r7, so the wrapper calls (which set
 * those registers as arguments) must be undone here: restore their entry values. */
Next aiAttack_busterFireStep_80EB450(void) {
    u32 entryR4 = R4;
    u32 entryR6 = R6;
    u32 entryR7 = R7;
    ai_attackStep(R2, R5, R7);
    R4 = entryR4;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── ai_clearAttackVar ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; bool v; } call_battle_spawnTempAttackFromActorState_result;
/* register form: generated wrapper: battle_spawnTempAttackFromActorState has no typed C interface yet */
static inline call_battle_spawnTempAttackFromActorState_result call_battle_spawnTempAttackFromActorState(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_spawnTempAttackFromActorState);
    return (call_battle_spawnTempAttackFromActorState_result){ R3, R4, R5, R6, R7, R8, R9, OVERFLOW_FLAG() };
}

/* ai_clearAttackVar: spawn a temp attack with the actor's AI attack-var block
 * (AIDataPtr + 0x68) as the first argument and 0 as the second.
 * The callee leaves r3-r9 and v set; this function returns nothing. */
#define AI_ATTACK_VAR_OFFSET 0x68

void clear_attack_var(u32 actor_addr) {
    BattleObject *actor = G(BattleObject, actor_addr);
    AIData *ai_data = G(AIData, actor->AIDataPtr);
    call_battle_spawnTempAttackFromActorState((uintptr_t)ai_data + AI_ATTACK_VAR_OFFSET, 0, actor_addr);
}

/* ai_clearAttackVar(r5 = actor) -> r3-r9, v (left by the callee) */
Next ai_clearAttackVar(void) {
    clear_attack_var(R5);
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchHitElement ── */
/* Calls the hit-element handler through its code address. The original loads the handler
 * address into r1 and the hit element into r0 before `bx r1`, so the handler sees both. */
static void call_hit_element_handler(u32 element, u32 handler) {
    /* register form: GUEST_CALL_ADDR is a call through a code address */
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Looks up the handler for this attack's hit element and runs it. The table is indexed
 * by the raw element byte, as the original's `ldr r1, [r1, r0]` does. */
static void dispatch_hit_element(u32 attackVars_addr) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 element = attackVars->HitElement;
    u32 handler = LD32(A_off_80EB63C + element);
    call_hit_element_handler(element, handler);
}

/* ai_attackDispatchHitElement: 080EB628-080EB644 THUMB
 * inputs: r3 r5 r6 r7 r10 lr; outputs: r1 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 */
Next ai_attackDispatchHitElement(void) {
    dispatch_hit_element(R7);
    RETURN_TO_CALLER();
}

/* ── aiAttackTimerTick_80EB758 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_aiAttackTimerTick_80EB758;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_aiAttackTimerTick_80EB758 call_object_exitAttackState_aiAttackTimerTick_80EB758(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_aiAttackTimerTick_80EB758){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* aiAttackTimerTick_80EB758: counts down the attack's step timer. A fresh attack
 * (AttackElement == 0) starts with a 5-step timer and AttackElement set to 4. When
 * the timer drops below zero, the object leaves its attack state. */
static void ai_attack_timer_tick(u32 r5, u32 r6, u32 attack_vars) {
    s32 step_timer;

    if (LD8(attack_vars + oAIAttackVars_AttackElement) == 0) {
        ST16(attack_vars + oAIAttackVars_StepTimer, 5);
        ST8(attack_vars + oAIAttackVars_AttackElement, 4);
    }

    /* Timer is a zero-extended halfword, so the signed result is negative only
     * when it was already 0 before the decrement. */
    step_timer = (s32)LD16(attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16(attack_vars + oAIAttackVars_StepTimer, (u16)step_timer);

    if (step_timer < 0)
        call_object_exitAttackState_aiAttackTimerTick_80EB758(r5, r6, attack_vars);
}

/* aiAttackTimerTick_80EB758: r5 r6 r7 -> (r1 r3 r6 r7 when the attack ends) */
Next aiAttackTimerTick_80EB758(void) {
    ai_attack_timer_tick(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_runAttackSpawnState ── */
/* Attack-spawn state handlers, looked up by the attack's hit element. The table
 * at A_off_80EB788 is indexed by the raw element byte (not scaled), as the original does. */

/* register form: calls the handler through its code address (mov lr, pc; bx r1).
 * The handler expects the hit element in r0 and its own address in r1, so both are
 * set here before the call. The callee's outputs in r1 and the other registers are
 * left as the callee leaves them, as in the original. */
static void call_attack_state_handler(u32 hit_element, u32 handler) {
    R0 = hit_element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Runs the spawn-state handler that matches this attack's hit element. */
static void run_attack_spawn_state(AIAttackVars *ai_vars) {
    u32 hit_element = ai_vars->HitElement;
    u32 handler = LD32(A_off_80EB788 + hit_element);
    call_attack_state_handler(hit_element, handler);
}

/* aiAttack_runAttackSpawnState: 080EB776-080EB79C THUMB, bn6f asm31.s:116729
 * Outputs are whatever the selected handler leaves behind; this adapter sets none itself. */
Next aiAttack_runAttackSpawnState(void) {
    run_attack_spawn_state(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_BeginAttackSequence_80EB84C ── */
/* Constants of the AI attack sequence setup. */
enum {
    AI_TIER_LONG_CHARGE = 0xB,   /* AI difficulty tier that gets the longer charge */
    CHARGE_CYCLES_LONG = 2,      /* charge length for that tier */
    CHARGE_CYCLES_SHORT = 1,     /* charge length for every other tier */
    HIT_ELEMENT_DEFAULT = 8      /* element id 8: default hit element of the sequence */
};

/* Begin an AI attack sequence: pick the charge length from the AI difficulty tier,
 * reset the scratch variable, and set the hit element to 8.
 * Returns the difficulty tier (the original leaves r1 holding the loaded byte). */
static u8 begin_attack_sequence(struct AIAttackVars *attack_vars) {
    u8 difficulty_tier = attack_vars->AiDifficultyTier;
    u16 charge_cycles = (difficulty_tier == AI_TIER_LONG_CHARGE) ? CHARGE_CYCLES_LONG : CHARGE_CYCLES_SHORT;

    attack_vars->ChargeCycles = charge_cycles;

    /* clears the 32-bit scratch pair at 0x30 (ScratchVar and the halfword after it) */
    attack_vars->ScratchVar = 0;
    attack_vars->Unk_32 = 0;

    /* sets the hit element byte and clears the attack element byte after it */
    attack_vars->HitElement = HIT_ELEMENT_DEFAULT;
    attack_vars->AttackElement = 0;

    return difficulty_tier;
}

/* aiAttack_BeginAttackSequence_80EB84C: r7 = attack vars -> r1 = difficulty tier */
Next aiAttack_BeginAttackSequence_80EB84C(void) {
    R1 = begin_attack_sequence(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleAi_spawnTempAttackObjectStep_80EB862 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_battleAi_spawnTempAttackObjectStep_80EB862(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 leftover, object, work6, attackVars, work8, work9, toolkit, work11, work12; } call_sub_8011450_result;
/* register form: generated wrapper: battle_RunObjectActorEndHandler_8011450 has no typed C interface yet */
static inline call_sub_8011450_result call_sub_8011450(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_RunObjectActorEndHandler_8011450);
    return (call_sub_8011450_result){ R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 soundArg, spawnArg; } call_object_setDefaultCounterTime_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result_battleAi_spawnTempAttackObjectStep_80EB862 call_object_setDefaultCounterTime_battleAi_spawnTempAttackObjectStep_80EB862(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result_battleAi_spawnTempAttackObjectStep_80EB862){ R2, R3 };
}

typedef struct { u32 work3, work4, object, work6, work7, toolkit; } call_PlaySoundEffect_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleAi_spawnTempAttackObjectStep_80EB862 call_PlaySoundEffect_battleAi_spawnTempAttackObjectStep_80EB862(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleAi_spawnTempAttackObjectStep_80EB862){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 slotId, spawnArg, work7; } call_battle_getSpecialActorSlotIfAiMatches_80EBB78_result;
/* register form: generated wrapper: battle_getSpecialActorSlotIfAiMatches_80EBB78 has no typed C interface yet */
static inline call_battle_getSpecialActorSlotIfAiMatches_80EBB78_result call_battle_getSpecialActorSlotIfAiMatches_80EBB78(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getSpecialActorSlotIfAiMatches_80EBB78);
    return (call_battle_getSpecialActorSlotIfAiMatches_80EBB78_result){ R0, R2, R7 };
}

typedef struct { u32 naviId, work4, work7; } call_battle_getNaviIdFromActor_result;
/* register form: generated wrapper: battle_getNaviIdFromActor has no typed C interface yet */
static inline call_battle_getNaviIdFromActor_result call_battle_getNaviIdFromActor(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getNaviIdFromActor);
    return (call_battle_getNaviIdFromActor_result){ R0, R4, R7 };
}

typedef struct { u32 attackValue, aiIndex, work4; } call_sub_80EBB34_result;
/* register form: generated wrapper: aiAttack_lookupTierAttackValue_80EBB34 has no typed C interface yet */
static inline call_sub_80EBB34_result call_sub_80EBB34(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(aiAttack_lookupTierAttackValue_80EBB34);
    return (call_sub_80EBB34_result){ R0, R1, R4 };
}

typedef struct { u32 work3, work4, object, work6; bool v; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* register form: generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 has no typed C interface yet */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battleAi_spawnTempAttackObjectStep_80EB862 call_spawn_t1_0x5_tempAttackObject_80B8E30_battleAi_spawnTempAttackObjectStep_80EB862(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawn_t1_0x5_tempAttackObject_80B8E30);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_battleAi_spawnTempAttackObjectStep_80EB862){ R3, R4, R5, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 work2; } call_object_setFlag1_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battleAi_spawnTempAttackObjectStep_80EB862 call_object_setFlag1_battleAi_spawnTempAttackObjectStep_80EB862(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battleAi_spawnTempAttackObjectStep_80EB862){ R2 };
}

typedef struct { u32 direction; } call_object_getFrontDirection_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleAi_spawnTempAttackObjectStep_80EB862 call_object_getFrontDirection_battleAi_spawnTempAttackObjectStep_80EB862(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleAi_spawnTempAttackObjectStep_80EB862){ R0 };
}

void nullsub_12_body(void);
/* generated wrapper: nullsub_12 calls its typed function nullsub_12_body directly (C values, no guest registers) */
static inline void call_nullsub_12(void) {
    nullsub_12_body();
}

typedef struct { u32 flip; } call_object_getFlip_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleAi_spawnTempAttackObjectStep_80EB862 call_object_getFlip_battleAi_spawnTempAttackObjectStep_80EB862(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleAi_spawnTempAttackObjectStep_80EB862){ R0 };
}

void run_name_id_hook(void);
/* generated wrapper: battleObject_runEmptyNameHook_800F2AA calls its typed function run_name_id_hook directly (C values, no guest registers) */
static inline void call_sub_800F2AA_battleAi_spawnTempAttackObjectStep_80EB862(u32 unused_r5) {
    run_name_id_hook();
}

typedef struct { u32 leftoverValue, work2, leftoverParam, object; bool c, v; } call_spawnIllusionObject_80E33FA_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* register form: generated wrapper: spawnIllusionObject_80E33FA has no typed C interface yet */
static inline call_spawnIllusionObject_80E33FA_result_battleAi_spawnTempAttackObjectStep_80EB862 call_spawnIllusionObject_80E33FA_battleAi_spawnTempAttackObjectStep_80EB862(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(spawnIllusionObject_80E33FA);
    return (call_spawnIllusionObject_80E33FA_result_battleAi_spawnTempAttackObjectStep_80EB862){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 posX, posY; } call_getSpawnTablePos_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* register form: generated wrapper: getSpawnTablePos has no typed C interface yet */
static inline call_getSpawnTablePos_result_battleAi_spawnTempAttackObjectStep_80EB862 call_getSpawnTablePos_battleAi_spawnTempAttackObjectStep_80EB862(u32 r0) {
    R0 = r0;
    GUEST_CALL(getSpawnTablePos);
    return (call_getSpawnTablePos_result_battleAi_spawnTempAttackObjectStep_80EB862){ R0, R1 };
}

typedef struct { u32 work4, object, work6; bool c, v; } call_object_spawnCollisionRegion_result;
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
    return (call_object_spawnCollisionRegion_result){ R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 x, y; } call_object_getCoordinatesForPanels_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleAi_spawnTempAttackObjectStep_80EB862 call_object_getCoordinatesForPanels_battleAi_spawnTempAttackObjectStep_80EB862(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleAi_spawnTempAttackObjectStep_80EB862){ R0, R1 };
}

typedef struct { u32 leftoverValue, work2, leftoverParam, object, work7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R1, R2, R3, R5, R7 };
}

/* Values this step leaves behind for its callers. */
typedef struct {
    u32 leftoverValue;
    u32 leftoverParam;
    u32 object;          /* object the step ends on */
} TempAttackStepResult;

#define TEMP_ATTACK_START_TIMER    0x15
#define TEMP_ATTACK_ILLUSION_TIME  0x10
#define TEMP_ATTACK_HIT_TIME       0x0C
#define TIER_EXTRA_COLLISION       0x0A

/* Per-tier 32-bit collision parameters (byte_80EBA18). */
static u32 tier_collision_params(u32 tier) {
    return G(u32, A_byte_80EBA18)[tier];
}

/* First frame of the attack: animation, sound, spawn the temp attack object,
 * start the step timer. */
static TempAttackStepResult start_temp_attack(u32 *obj, u32 *vars) {
    TempAttackStepResult result;

    call_object_setAnimation_battleAi_spawnTempAttackObjectStep_80EB862(5, *obj);
    call_sub_8011450_result reset = call_sub_8011450(*obj);
    *obj = reset.object;
    *vars = reset.attackVars;
    call_object_setDefaultCounterTime_result_battleAi_spawnTempAttackObjectStep_80EB862 counter = call_object_setDefaultCounterTime_battleAi_spawnTempAttackObjectStep_80EB862(*obj);

    /* Some difficulty tiers use a different launch sound. */
    u32 tier = G(AIAttackVars, *vars)->AiDifficultyTier;
    u32 sound = (tier == 5 || tier == 0xB || tier == 6) ? 0xCE : 0xB0;
    call_PlaySoundEffect_battleAi_spawnTempAttackObjectStep_80EB862(sound, counter.soundArg);

    /* Spawn parameter: (actorSlot << 16 | naviId) << 8 + tier attack value */
    call_battle_getSpecialActorSlotIfAiMatches_80EBB78_result slot =
        call_battle_getSpecialActorSlotIfAiMatches_80EBB78(*obj);
    u32 spawnParam = slot.slotId << 16;
    spawnParam += call_battle_getNaviIdFromActor(*obj).naviId;
    spawnParam <<= 8;
    call_sub_80EBB34_result tierAttack = call_sub_80EBB34(*obj, *vars);
    spawnParam += tierAttack.attackValue;
    /* last argument: address of the object's related-object slot */
    call_spawn_t1_0x5_tempAttackObject_80B8E30_battleAi_spawnTempAttackObjectStep_80EB862(
        tierAttack.attackValue, tierAttack.aiIndex, slot.spawnArg, counter.spawnArg,
        spawnParam, *obj, *obj + __builtin_offsetof(BattleObject, RelatedObject1Ptr));

    call_object_setFlag1_battleAi_spawnTempAttackObjectStep_80EB862(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, *obj);
    G(AIAttackVars, *vars)->StepTimer = TEMP_ATTACK_START_TIMER;

    /* Target panel computed for a (no-op) debug hook. */
    call_object_getFrontDirection_battleAi_spawnTempAttackObjectStep_80EB862(*obj);
    result.leftoverValue = G(BattleObject, *obj)->PanelY;
    result.leftoverParam = tier_collision_params(G(AIAttackVars, *vars)->AiDifficultyTier);
    call_nullsub_12();

    G(AIAttackVars, *vars)->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    result.object = *obj;
    return result;
}

/* Spawn the two illusion afterimages of the attacker. */
static TempAttackStepResult spawn_attack_illusions(u32 obj, u32 vars) {
    TempAttackStepResult result;
    BattleObject *attacker = G(BattleObject, obj);
    u32 flip = call_object_getFlip_battleAi_spawnTempAttackObjectStep_80EB862(obj).flip;
    call_sub_800F2AA_battleAi_spawnTempAttackObjectStep_80EB862(obj);
    u32 param = ((((flip << 8) + 5) << 16) + 0xFF);
    call_spawnIllusionObject_80E33FA_battleAi_spawnTempAttackObjectStep_80EB862(attacker->X, attacker->Y, attacker->Z,
                                     param, obj, 0xFFE0, 0x101001E);

    flip = call_object_getFlip_battleAi_spawnTempAttackObjectStep_80EB862(obj).flip;
    param = flip << 8;
    param += call_battle_getNaviIdFromActor(obj).naviId;
    param <<= 8;
    call_sub_80EBB34_result tierAttack = call_sub_80EBB34(obj, vars);
    call_getSpawnTablePos_result_battleAi_spawnTempAttackObjectStep_80EB862 pos = call_getSpawnTablePos_battleAi_spawnTempAttackObjectStep_80EB862(tierAttack.attackValue);
    param = ((param + pos.posY) << 8) + pos.posX;
    call_spawnIllusionObject_80E33FA_result_battleAi_spawnTempAttackObjectStep_80EB862 illusion =
        call_spawnIllusionObject_80E33FA_battleAi_spawnTempAttackObjectStep_80EB862(attacker->X, attacker->Y, attacker->Z,
                                         param, obj, 0xFFE0, 0x1E);
    result.leftoverValue = illusion.leftoverValue;
    result.leftoverParam = illusion.leftoverParam;
    result.object = obj;
    return result;
}

/* Hit frame: spawn the damage region(s) in front of the attacker and the hit effect. */
static TempAttackStepResult spawn_attack_hit(u32 obj, u32 vars) {
    TempAttackStepResult result;
    AIAttackVars *attackVars = G(AIAttackVars, vars);
    u32 tier = attackVars->AiDifficultyTier;
    u32 hitFlags = G(u32, *G(u32, A_off_80EBA00))[tier];

    u32 panelX = call_object_getFrontDirection_battleAi_spawnTempAttackObjectStep_80EB862(obj).direction + G(BattleObject, obj)->PanelX;
    u32 panelY = G(BattleObject, obj)->PanelY;
    u32 tierIdx = attackVars->AiDifficultyTier;
    u32 params = tier_collision_params(tierIdx);
    u32 initFlag = attackVars->InitFlag;
    /* the base damage is read as a full word, together with the halfword after it */
    u32 damage = *(u32 *)&attackVars->Damage + attackVars->AttackBoost;

    call_object_spawnCollisionRegion(panelX, panelY, initFlag, 0, params, obj, damage, hitFlags);

    /* One tier gets a second, differently shaped region. */
    if (attackVars->AiDifficultyTier == TIER_EXTRA_COLLISION) {
        call_object_spawnCollisionRegion(panelX, panelY, attackVars->InitFlag, 0,
                                         0x705FF01, obj, damage, hitFlags);
    }

    /* Hit effect: flip << 8 | effect id, plus a variant for tiers 0xC..0xF */
    u32 flip = call_object_getFlip_battleAi_spawnTempAttackObjectStep_80EB862(obj).flip;
    u32 effect = (flip << 8) + G(u8, A_byte_80EBAD8)[tierIdx];
    if (tierIdx >= 0xC && tierIdx <= 0xF)
        effect |= (tierIdx - 0xB) << 16;

    call_object_getCoordinatesForPanels_result_battleAi_spawnTempAttackObjectStep_80EB862 pos =
        call_object_getCoordinatesForPanels_battleAi_spawnTempAttackObjectStep_80EB862(panelX, panelY);
    call_spawn_t1_0x0_EffectObject_result hitEffect =
        call_spawn_t1_0x0_EffectObject(pos.x, pos.y, 0x10 << 16, effect);
    result.leftoverValue = hitEffect.leftoverValue;
    result.leftoverParam = hitEffect.leftoverParam;
    result.object = hitEffect.object;
    return result;
}

static TempAttackStepResult temp_attack_step(u32 obj, u32 vars, u32 prevValue, u32 prevParam) {
    TempAttackStepResult result = { prevValue, prevParam, obj };

    if (G(AIAttackVars, vars)->AttackElement == 0)
        result = start_temp_attack(&obj, &vars);

    if (G(AIAttackVars, vars)->StepTimer == TEMP_ATTACK_ILLUSION_TIME &&
        G(AIAttackVars, vars)->AttackBoost2 != 0)
        result = spawn_attack_illusions(obj, vars);

    if (G(AIAttackVars, vars)->StepTimer == TEMP_ATTACK_HIT_TIME)
        result = spawn_attack_hit(obj, vars);

    /* Count down the step timer; when it runs out, finish one charge cycle. */
    AIAttackVars *attackVars = G(AIAttackVars, vars);
    u32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if ((s32)timer >= 0)
        return result;

    u32 cycles = attackVars->ChargeCycles - 1;
    attackVars->ChargeCycles = cycles;
    if ((s32)cycles > 0) {
        /* More cycles left: drop the temp object and restart the attack. */
        G(BattleObject, obj)->RelatedObject1Ptr = 0;
        u32 aiData = G(BattleObject, obj)->AIDataPtr;
        G(AIData, aiData)->TempAttackObjectPtr = 0;
        attackVars->AttackElement = 0;
        result.leftoverValue = aiData;
    } else {
        u32 boost2 = attackVars->AttackBoost2;
        /* one halfword store: sets the hit element and clears the attack element */
        *(u16 *)&attackVars->HitElement = boost2 != 0 ? 0xC : 0x10;
        result.leftoverValue = boost2;
    }
    return result;
}

/* battleAi_spawnTempAttackObjectStep_80EB862(r5 = object, r7 = AI attack vars) -> r1, r3, r5
 * The original pushes/pops r4, r6, r7, so they are restored after the callees. */
Next battleAi_spawnTempAttackObjectStep_80EB862(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    TempAttackStepResult result = temp_attack_step(R5, R7, R1, R3);
    R1 = result.leftoverValue;
    R3 = result.leftoverParam;
    R5 = result.object;
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_getNaviIdFromActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result call_GetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result){ R0, R1, R6 };
}

/* Result of resolving a battle object's navi id. The adapter writes naviId to r0
 * and r1 to r1. The original restores r4 and r7 from the stack on exit, so the
 * adapter leaves them alone. */
typedef struct {
    u32 naviId;
    u32 r1;
} NaviIdResult;

/* Maps the alliance byte returned by the stats lookup to a navi id.
 * Alliances below 0x0B give no navi (0). */
static u32 navi_id_for_alliance(s32 alliance) {
    if (alliance < 0xB)
        return 0;
    if (alliance == 0xC)
        return 0xD;
    if (alliance == 0x17 || alliance <= 0x11)
        return 0xC;
    return 0xD;
}

/* Works out which navi a battle object should use, from its AI data.
 * Actor type 1 uses the AI index directly when it is below 13.
 * Actor type 2 uses the AI index (0x13 maps to 0xE), except index 0,
 * which is resolved through the battle navi stats lookup. Any other
 * actor type gives no navi. */
static NaviIdResult resolve_navi_id_from_actor(u32 battleObj_addr) {
    BattleObject *battleObj = G(BattleObject, battleObj_addr);
    NaviIdResult res;
    AIData *aiData = G(AIData, battleObj->AIDataPtr);
    u32 actorType = aiData->ActorType;
    u32 aiIndex = aiData->AIIndex;

    res.naviId = 0;
    res.r1 = aiIndex;

    if (actorType == 1) {
        if (aiIndex < 0xD)
            res.naviId = aiIndex;
        return res;
    }

    if (actorType != ACTOR_TYPE_PLAYER)
        return res;

    if (aiIndex == 0) {
        /* The lookup leaves its own r1 behind; that value is the exit r1. */
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result stats =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x2C, battleObj_addr);
        res.r1 = stats.r1;
        res.naviId = navi_id_for_alliance(stats.r0);
        return res;
    }

    if (aiIndex == 0x13)
        aiIndex = 0xE;
    res.r1 = aiIndex;
    res.naviId = aiIndex;
    return res;
}

/* battle_getNaviIdFromActor: 080EBAE8-080EBB34 THUMB, bn6f asm31.s:117088
 * inputs: r5 (battle object); outputs: r0 (navi id), r1; r4 and r7 are restored by the original. */
Next battle_getNaviIdFromActor(void) {
    NaviIdResult res = resolve_navi_id_from_actor(R5);
    R0 = res.naviId;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── aiAttack_lookupTierAttackValue_80EBB34 ── */
/* Result of ai_attack_tier: the attack value from the tier table (r0) and the
 * AI index read from the AI data (r1). */
typedef struct {
    u32 value;
    u32 ai_index;
} AttackTierResult;

/* Looks up the attack value for the AI's difficulty tier in the table at
 * byte_80EBB64. Every branch on the actor type and AI index in the original
 * ends at the same return, so those checks cannot change the result. Their
 * loads have no side effects and are dropped; only the AI index is still
 * read, because the caller receives it in r1. */
static AttackTierResult ai_attack_tier(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    AttackTierResult res;
    u8 tier = attack_vars->AiDifficultyTier;
    AIData *ai_data = G(AIData, battle_obj->AIDataPtr);

    res.ai_index = ai_data->AIIndex;
    res.value = LD8(A_byte_80EBB64 + tier);
    return res;
}

/* aiAttack_lookupTierAttackValue_80EBB34(r5 = battle object, r7 = AI attack vars) -> r0 = attack value, r1 = AI index.
 * r4 and r7 are restored by the original's pop, so they are not written here. */
Next aiAttack_lookupTierAttackValue_80EBB34(void) {
    AttackTierResult res = ai_attack_tier(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.value;
    R1 = res.ai_index;
    RETURN_TO_CALLER();
}

/* ── battle_getSpecialActorSlotIfAiMatches_80EBB78 ── */
/* Result of the AI check: the actor slot (0xC if the AI matches, else 0)
 * and the AI version byte the original leaves in r2. */
typedef struct {
    u32 slot;
    u32 version;
} AiMatchResult;

/* Returns slot 0xC when the object's AI is the special actor type (1),
 * AI index 0x12, version 4. Otherwise returns slot 0. */
static AiMatchResult battle_getSpecialActorSlotIfAiMatches(u32 object) {
    AiMatchResult result;
    u32 aiData = LD32(object + oBattleObject_AIDataPtr);
    u32 actorType = LD8(aiData + oAIData_ActorType);
    u32 aiIndex = LD8(aiData + oAIData_AIIndex);
    u32 version = LD8(aiData + oAIData_Version_16);

    result.version = version;
    result.slot = 0;
    if (actorType == 1 && aiIndex == 0x12 && version == 4)
        result.slot = 0xC;
    return result;
}

/* Thin adapter. The original's pop restores r4 and r7 on return,
 * so they are left untouched here. */
Next battle_getSpecialActorSlotIfAiMatches_80EBB78(void) {
    AiMatchResult match = battle_getSpecialActorSlotIfAiMatches(R5);
    R0 = match.slot;
    R2 = match.version;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStateHandler_80EBC0E ── */
/* aiAttack_dispatchStateHandler_80EBC0E: run the state handler for this attack's
 * hit element. The handler comes from a jump table indexed by the hit element
 * byte. The original loads it into r1, passes the hit element in r0, and calls
 * it with `mov lr, pc; bx r1`. */

/* register form: the handler is a guest code address from a jump table, so it
 * can only be reached through GUEST_CALL_ADDR. The original leaves r0 = hit
 * element and r1 = handler address before the `bx r1`, and the handler runs
 * with those values, so both are set here before the call. */
static void call_attack_state_handler_aiAttack_dispatchStateHandler_80EBC0E(u32 hitElement, u32 handler) {
    R0 = hitElement;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Look up the handler for this attack's hit element and run it. */
static void dispatch_attack_state(u32 attackVars) {
    u8 hitElement = LD8(attackVars + oAIAttackVars_HitElement);
    u32 handler = LD32(A_off_80EBC20 + hitElement);
    call_attack_state_handler_aiAttack_dispatchStateHandler_80EBC0E(hitElement, handler);
}

/* aiAttack_dispatchStateHandler_80EBC0E(r7 = attack vars) */
Next aiAttack_dispatchStateHandler_80EBC0E(void) {
    dispatch_attack_state(R7);
    RETURN_TO_CALLER();
}

/* ── battleAi_chargeThenFireAttackStep_80EBC28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_battleAi_chargeThenFireAttackStep_80EBC28(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

typedef struct { u32 leftover; } call_object_setDefaultCounterTime_result;
/* register form: generated wrapper: object_setDefaultCounterTime has no typed C interface yet */
static inline call_object_setDefaultCounterTime_result call_object_setDefaultCounterTime(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setDefaultCounterTime);
    return (call_object_setDefaultCounterTime_result){ R3 };
}

u32 get_ai_index_flag(u32 battle_object);
/* generated wrapper: battle_getAiIndexFlag_80EBD68 calls its typed function get_ai_index_flag directly (C values, no guest registers) */
static inline u32 call_battle_getAiIndexFlag_80EBD68(u32 battle_object) {
    return get_ai_index_flag(battle_object);
}

typedef struct { u32 leftoverA, leftoverB, parent, leftoverC; bool v; } call_spawn_t1_0x5_tempAttackObject_80B8E30_result;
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
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result){ R3, R4, R5, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 leftoverA, leftoverB; } call_object_setFlag1_result_battleAi_chargeThenFireAttackStep_80EBC28;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battleAi_chargeThenFireAttackStep_80EBC28 call_object_setFlag1_battleAi_chargeThenFireAttackStep_80EBC28(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battleAi_chargeThenFireAttackStep_80EBC28){ R1, R2 };
}

typedef struct { u32 flip; } call_object_getFlip_result_battleAi_chargeThenFireAttackStep_80EBC28;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleAi_chargeThenFireAttackStep_80EBC28 call_object_getFlip_battleAi_chargeThenFireAttackStep_80EBC28(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleAi_chargeThenFireAttackStep_80EBC28){ R0 };
}

typedef struct { u32 x, y; } call_getSpawnTablePos_result;
/* register form: generated wrapper: getSpawnTablePos has no typed C interface yet */
static inline call_getSpawnTablePos_result call_getSpawnTablePos(u32 r0) {
    R0 = r0;
    GUEST_CALL(getSpawnTablePos);
    return (call_getSpawnTablePos_result){ R0, R1 };
}

typedef struct { u32 x, y, leftoverA, leftoverB; } call_getBattleArmPositionMaybe_8018810_result;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result call_getBattleArmPositionMaybe_8018810(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result){ R0, R1, R4, R5 };
}

typedef struct { u32 leftoverA, sharedScratch, leftoverB, parent; bool c, v; } call_spawnIllusionObject_80E33FA_result_battleAi_chargeThenFireAttackStep_80EBC28;
/* register form: generated wrapper: spawnIllusionObject_80E33FA has no typed C interface yet */
static inline call_spawnIllusionObject_80E33FA_result_battleAi_chargeThenFireAttackStep_80EBC28 call_spawnIllusionObject_80E33FA_battleAi_chargeThenFireAttackStep_80EBC28(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(spawnIllusionObject_80E33FA);
    return (call_spawnIllusionObject_80E33FA_result_battleAi_chargeThenFireAttackStep_80EBC28){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void run_name_id_hook(void);
/* generated wrapper: battleObject_runEmptyNameHook_800F2AA calls its typed function run_name_id_hook directly (C values, no guest registers) */
static inline void call_sub_800F2AA(u32 unused_r5) {
    run_name_id_hook();
}

typedef struct { u32 first, second, third, fourth, fifth, sixth, toolkit; } call_PlaySoundEffect_result_battleAi_chargeThenFireAttackStep_80EBC28;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleAi_chargeThenFireAttackStep_80EBC28 call_PlaySoundEffect_battleAi_chargeThenFireAttackStep_80EBC28(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleAi_chargeThenFireAttackStep_80EBC28){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 direction; } call_object_getFrontDirection_result_battleAi_chargeThenFireAttackStep_80EBC28;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result_battleAi_chargeThenFireAttackStep_80EBC28 call_object_getFrontDirection_battleAi_chargeThenFireAttackStep_80EBC28(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result_battleAi_chargeThenFireAttackStep_80EBC28){ R0 };
}

typedef struct { u32 leftoverA, leftoverB, leftoverC, parent, leftoverD; } call_battle_SpawnAndInitObjectType3_80C4FFE_result;
/* register form: generated wrapper: battle_SpawnAndInitObjectType3_80C4FFE has no typed C interface yet */
static inline call_battle_SpawnAndInitObjectType3_80C4FFE_result call_battle_SpawnAndInitObjectType3_80C4FFE(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_SpawnAndInitObjectType3_80C4FFE);
    return (call_battle_SpawnAndInitObjectType3_80C4FFE_result){ R1, R2, R3, R5, R7 };
}

#define CHARGE_ANIMATION        8
#define PHASE_CHARGING          4
#define CHARGE_FLASH_TIME       8
#define FIRE_TIME               0xF
#define STEP_END_TIME           0x1D
#define CHARGE_FLASH_MIN_TIER   4
#define FIRE_SOUND              0xAE

#define FLASH_SPRITE            0x8318
#define FLASH_PARAMS_ARM        0x1E
#define FLASH_PARAMS_BODY       0x101001E

/* First tick: start the charge pose and spawn the temporary attack object. */
static void start_charge(u32 obj, AIAttackVars *vars) {
    call_object_setAnimation_battleAi_chargeThenFireAttackStep_80EBC28(CHARGE_ANIMATION, obj);
    u32 counterLeftover = call_object_setDefaultCounterTime(obj).leftover;
    vars->StepTimer = 0;

    u32 aiFlag = call_battle_getAiIndexFlag_80EBD68(obj) << 8;
    u32 tier = vars->AiDifficultyTier;
    u32 spawnParam = G(u8, A_byte_80EBD2C)[tier] + aiFlag;
    /* the spawned object's pointer is stored in the user's related-object slot */
    u32 relatedSlot = obj + __builtin_offsetof(BattleObject, RelatedObject1Ptr);
    call_spawn_t1_0x5_tempAttackObject_80B8E30(aiFlag, tier, A_byte_80EBD2C, counterLeftover,
                                               spawnParam, obj, relatedSlot);

    call_object_setFlag1_battleAi_chargeThenFireAttackStep_80EBC28(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
    vars->AttackElement = PHASE_CHARGING;
}

/* High-tier AIs show two flash effects while charging: one at the arm and one
 * on the body. Hands back the object, and returns the scratch value left by the
 * last spawn (the firing sound call receives it). */
static u32 spawn_charge_flashes(u32 obj, const AIAttackVars *vars, u32 *objOut) {
    /* arm flash: packed flip and spawn-table position */
    u32 flip = call_object_getFlip_battleAi_chargeThenFireAttackStep_80EBC28(obj).flip;
    u32 tier = vars->AiDifficultyTier;
    call_getSpawnTablePos_result tablePos =
        call_getSpawnTablePos(G(u8, A_byte_80EBD2C)[tier]);
    u32 armParam = (((flip << 16) + tablePos.y) << 8) + tablePos.x;

    call_getBattleArmPositionMaybe_8018810_result arm =
        call_getBattleArmPositionMaybe_8018810(G(BattleObject, obj)->NameID, 7,
                                               G(BattleObject, obj)->Alliance,
                                               G(BattleObject, obj)->DirectionFlip);
    u32 x = G(BattleObject, obj)->X + (arm.x << 16);
    u32 y = G(BattleObject, obj)->Y;
    u32 z = G(BattleObject, obj)->Z + (arm.y << 16);
    call_spawnIllusionObject_80E33FA_battleAi_chargeThenFireAttackStep_80EBC28(x, y, z, armParam, obj, FLASH_SPRITE, FLASH_PARAMS_ARM);

    /* body flash */
    flip = call_object_getFlip_battleAi_chargeThenFireAttackStep_80EBC28(obj).flip;
    call_sub_800F2AA(obj);
    *objOut = obj;
    u32 bodyParam = (((flip << 8) + 8) << 16) + 0xFF;
    return call_spawnIllusionObject_80E33FA_battleAi_chargeThenFireAttackStep_80EBC28(G(BattleObject, obj)->X,
                                            G(BattleObject, obj)->Y,
                                            G(BattleObject, obj)->Z,
                                            bodyParam, obj, FLASH_SPRITE,
                                            FLASH_PARAMS_BODY).sharedScratch;
}

/* Play the firing sound and spawn the attack on the panel in front of the user. */
static void fire_attack(u32 obj, const AIAttackVars *vars, u32 soundArg) {
    call_PlaySoundEffect_battleAi_chargeThenFireAttackStep_80EBC28(FIRE_SOUND, soundArg);

    u32 panelX = call_object_getFrontDirection_battleAi_chargeThenFireAttackStep_80EBC28(obj).direction
                 + G(BattleObject, obj)->PanelX;
    u32 panelY = G(BattleObject, obj)->PanelY;
    u32 tier = vars->AiDifficultyTier;
    u32 attackType = G(u8, A_byte_80EBD34)[tier];
    u32 boost = vars->AttackBoost;
    /* the damage word spans both the base and the extra damage halves */
    u32 damage = (vars->Damage | (vars->ExtraDamage << 16)) + boost;
    call_battle_SpawnAndInitObjectType3_80C4FFE(panelX, panelY, boost, 0x18 << 16,
                                                attackType, obj, damage);
}

/* One tick of the "charge, then fire" attack step. Returns the battle object. */
static u32 charge_then_fire_step(u32 obj, AIAttackVars *vars, u32 incomingSoundArg) {
    u32 user = obj;

    if (vars->AttackElement == 0) {
        start_charge(obj, vars);
        return user;
    }

    u32 soundArg = incomingSoundArg;
    if (vars->StepTimer == CHARGE_FLASH_TIME &&
        vars->AiDifficultyTier >= CHARGE_FLASH_MIN_TIER) {
        soundArg = spawn_charge_flashes(obj, vars, &user);
    }

    if (vars->StepTimer == FIRE_TIME)
        fire_attack(obj, vars, soundArg);

    u32 timer = vars->StepTimer + 1;
    vars->StepTimer = timer;
    if (timer == STEP_END_TIME) {
        /* move on to step 4 and clear the phase (one halfword in the original) */
        vars->HitElement = AI_ATTACK_STEP_START;
        vars->AttackElement = 0;
    }
    return user;
}

/* battleAi_chargeThenFireAttackStep_80EBC28(r5 = battle object, r7 = AI attack vars)
 * r4, r6 and r7 are preserved for the caller. */
Next battleAi_chargeThenFireAttackStep_80EBC28(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R5 = charge_then_fire_step(R5, G(AIAttackVars, R7), R2);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupTick_80EBD3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_object_setAnimation_result_aiAttack_windupTick_80EBD3C;
/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline call_object_setAnimation_result_aiAttack_windupTick_80EBD3C call_object_setAnimation_aiAttack_windupTick_80EBD3C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
    return (call_object_setAnimation_result_aiAttack_windupTick_80EBD3C){ R1 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_aiAttack_windupTick_80EBD3C;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_aiAttack_windupTick_80EBD3C call_object_exitAttackState_aiAttack_windupTick_80EBD3C(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_aiAttack_windupTick_80EBD3C){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* aiAttack_windupTick: one tick of an AI attack's windup.
 * On the first tick (AttackElement == 0), clear the temp attack object links,
 * play animation 7, and arm the windup timer (3 ticks, element 4).
 * Each tick then counts the timer down; when it goes negative, the attack
 * state is exited. r1 and r3 are returned unchanged unless a callee sets them. */
typedef struct {
    u32 r1;
    u32 r3;
} WindupTickResult;

#define WINDUP_ANIMATION        7
#define WINDUP_TIMER_START      3
#define ATTACK_ELEMENT_WINDUP   4

static WindupTickResult windup_tick(u32 r1, u32 r3, u32 battleObject, u32 r6, u32 attackVars) {
    WindupTickResult out = { r1, r3 };

    if (LD8(attackVars + oAIAttackVars_AttackElement) == 0) {
        /* First tick: clear the attack object links and start the animation. */
        ST32(battleObject + oBattleObject_RelatedObject1Ptr, 0);
        u32 aiData = LD32(battleObject + oBattleObject_AIDataPtr);
        ST32(aiData + oAIData_TempAttackObjectPtr, 0);
        out.r1 = call_object_setAnimation_aiAttack_windupTick_80EBD3C(WINDUP_ANIMATION, battleObject).r1;
        ST16(attackVars + oAIAttackVars_StepTimer, WINDUP_TIMER_START);
        ST8(attackVars + oAIAttackVars_AttackElement, ATTACK_ELEMENT_WINDUP);
    }

    /* Count the timer down. Exit when the result is negative (timer was 0). */
    s32 timer = (s32)LD16(attackVars + oAIAttackVars_StepTimer) - 1;
    ST16(attackVars + oAIAttackVars_StepTimer, (u16)timer);

    if (timer < 0) {
        call_object_exitAttackState_result_aiAttack_windupTick_80EBD3C exited =
            call_object_exitAttackState_aiAttack_windupTick_80EBD3C(battleObject, r6, attackVars);
        out.r1 = exited.r1;
        out.r3 = exited.r3;
    }
    return out;
}

/* aiAttack_windupTick_80EBD3C(r5 = battle object, r6, r7 = attack vars) -> r1 r3 */
Next aiAttack_windupTick_80EBD3C(void) {
    WindupTickResult res = windup_tick(R1, R3, R5, R6, R7);
    R1 = res.r1;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── battle_getAiIndexFlag_80EBD68 ── */
/* Returns the AI index flag for a battle object: 0 unless its AI data has
 * ActorType 2, in which case it is the byte from the flag table indexed by
 * the AI index. */
u32 get_ai_index_flag(u32 battle_object) {
    u32 ai_data = LD32(battle_object + oBattleObject_AIDataPtr);
    u8 actor_type = LD8(ai_data + oAIData_ActorType);

    if (actor_type != 2)
        return 0;

    u8 ai_index = LD8(ai_data + oAIData_AIIndex);
    return LD8(A_off_80EBD80 + ai_index);
}

/* battle_getAiIndexFlag_80EBD68(r5 = battle object) -> r0 */
Next battle_getAiIndexFlag_80EBD68(void) {
    R0 = get_ai_index_flag(R5);
    RETURN_TO_CALLER();
}

/* ── ai_runChipAttackState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool c, v; } call_byte_203CF00_getEntryPtr_800BF5C_result;
/* register form: generated wrapper: byte_203CF00_getEntryPtr_800BF5C has no typed C interface yet */
static inline call_byte_203CF00_getEntryPtr_800BF5C_result call_byte_203CF00_getEntryPtr_800BF5C(u32 r0) {
    R0 = r0;
    GUEST_CALL(byte_203CF00_getEntryPtr_800BF5C);
    return (call_byte_203CF00_getEntryPtr_800BF5C_result){ R0, R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_battle_queueEffectRequest_result;
/* register form: generated wrapper: battle_queueEffectRequest has no typed C interface yet */
static inline call_battle_queueEffectRequest_result call_battle_queueEffectRequest(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_queueEffectRequest);
    return (call_battle_queueEffectRequest_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_runChipAttackState;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_runChipAttackState call_object_exitAttackState_ai_runChipAttackState(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_runChipAttackState){ R0, R1, R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chip IDs from this one up queue the effect request with kind 1 instead of 0. */
#define FIRST_CHIP_ID_OF_EFFECT_KIND_1 0x170

/* What a chip's attack routine leaves behind that is used afterwards. */
typedef struct {
    u32 result; /* r0: passed on to the effect request */
    u32 r4;     /* r4 as the routine left it; the effect request takes it as an argument */
} ChipAttackResult;

/* Run a chip's attack routine through its code address. */
static ChipAttackResult call_chip_attack(u32 routine, u32 panelX, u32 panelY, u32 initFlag,
                                         u32 attackBoost2, u32 damage, u32 chipAndBoost) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = panelX;
    R1 = panelY;
    R2 = initFlag;
    R3 = routine;
    R4 = attackBoost2;
    R6 = damage;
    R7 = chipAndBoost;
    GUEST_CALL_ADDR(routine);
    return (ChipAttackResult){ R0, R4 };
}

/* AI chip attack state: on the first run, launch the chip's attack; on later runs,
 * leave the attack state. The AttackElement byte records that the attack was launched. */
static void run_chip_attack_state(u32 object_addr, u32 r6, u32 attackVars_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    if (attackVars->AttackElement != 0) {
        call_object_exitAttackState_ai_runChipAttackState(object_addr, r6, attackVars_addr);
        return;
    }

    u32 damage = LD32(attackVars_addr + oAIAttackVars_Damage);
    u32 attackBoost2 = LD32(attackVars_addr + oAIAttackVars_AttackBoost2);
    u32 tier = attackVars->AiDifficultyTier;
    u32 routine = LD32(A_off_802CCB4 + tier * 4);
    u32 initFlag = attackVars->InitFlag;
    u32 attackBoost = attackVars->AttackBoost;
    u32 chipAndBoost = attackVars->ChipID + (attackBoost << 16);
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;

    ChipAttackResult attack = call_chip_attack(routine, panelX, panelY, initFlag,
                                               attackBoost2, damage, chipAndBoost);

    /* Queue an effect request unless word 8 of this side's entry is already set. */
    u32 entry = call_byte_203CF00_getEntryPtr_800BF5C(object->Alliance).r0;
    if (LD32(entry + 8) == 0) {
        u32 chipId = attackVars->ChipID;
        u32 effectKind = chipId >= FIRST_CHIP_ID_OF_EFFECT_KIND_1 ? 1 : 0;

        call_battle_queueEffectRequest(object->Alliance, effectKind,
                                       attack.result, attack.r4, object_addr);
    }

    attackVars->AttackElement = 1;
}

/* ai_runChipAttackState(r5 = battle object, r6, r7 = AI attack vars)
 * r1 and r3 are left as the last callee set them; r4 and r6 are preserved. */
Next ai_runChipAttackState(void) {
    u32 savedR4 = R4, savedR6 = R6;
    run_chip_attack_state(R5, R6, R7);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}
