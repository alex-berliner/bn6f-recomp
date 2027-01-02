/*
 * battle/objects/mystery_data_object.c
 * Mystery data on the battle field.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xa9_80DA80C ── */
/* the handlers of off_80DA828 (typed functions, called directly) */
void init_battle_object_battle_initObject_80DA834(u32 removal_arg, BattleObject *obj, u32 removal_extra_arg);
void battle_objectDestructOnHitPhase(u32 remove_r4, BattleObject *object, u32 remove_r7, u32 present_r8);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
u32 battle_time_stop_flag(void);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Run the current state's handler (init, hit-destruct or destroy) for one
 * battle object. Then, unless time stop is active, update the object's sprite. */
static void update_battle_object_state_t3_0xa9_80DA80C(BattleObject *obj, u32 removal_arg, u32 removal_extra_arg,
                                                       u32 present_arg) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_battle_initObject_80DA834(removal_arg, obj, removal_extra_arg);
        break;
    case CUR_STATE_UPDATE:
        battle_objectDestructOnHitPhase(removal_arg, obj, removal_extra_arg, present_arg);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    /* While time stop is active, skip the sprite update. */
    if (battle_time_stop_flag() != 0) {
        return;
    }

    /* The palette record, frame data and carry/overflow values only matter to
     * results that no caller of this function uses. */
    update_object_sprite_frame(obj, 0, 0, 0);
}

/* t3_0xa9_80DA80C: 080DA80C-080DA834 THUMB, bn6f asm31.s:78317
 * inputs:  r4 r5 r6 r7 r8 r10 lr
 * outputs: r5 r8 r9 r10 r11 r12
 * clobbers: nz c v r0 r1 r2 r3 r4 r6 r7 lr
 * preserved: - */
Next t3_0xa9_80DA80C(void) {
    u32 object = R5;
    update_battle_object_state_t3_0xa9_80DA80C(G(BattleObject, R5), R4, R7, R8);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initObject_80DA834 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
u32 battle_get_flags(void);
void battle_objectDestructOnHitPhase(u32 remove_r4, BattleObject *object, u32 remove_r7, u32 present_r8);

enum {
    INIT_PACKED_ANIMATION = 0x100100C,
    INIT_PACKED_COLLISION = 0xE0F0300,
    INIT_HIT_EFFECT = 0xFF, /* hit-effect type stored in the collision data */
    INIT_SPRITE_SCRIPT_PARAM = 0xFF80000,
    ACTION_ALTERNATE_START = 4 /* first action when battle flag bit 0 is set */
};

/* Initialise a battle object from its spawn data.
 * Sets position, Z=0, sprite and collision, visible flag, HP=1, hit effect,
 * sprite parameter and state=UPDATE, picks the first action from battle flag
 * bit 0, then runs the first per-frame update. */
void init_battle_object_battle_initObject_80DA834(u32 removal_arg, BattleObject *obj, u32 removal_extra_arg) {
    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;
    battle_object_init_body(INIT_PACKED_ANIMATION, INIT_PACKED_COLLISION, obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->HP = 1;
    obj->MaxHP = 1;

    set_collision_hit_effect(obj, INIT_HIT_EFFECT);
    present_collision_data(obj);
    /* the per-frame update is handed the collision data that was just presented */
    u32 presented_collision = (uintptr_t)obj->CollisionDataPtr;
    store_script_param((ObjectHeader *)obj, INIT_SPRITE_SCRIPT_PARAM);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    u8 action = 0;
    if (battle_get_flags() & 1) {
        obj->Flags &= ~OBJECT_FLAG_PAUSE_UPDATE;
        action = ACTION_ALTERNATE_START;
    }
    obj->CurAction = action;

    battle_objectDestructOnHitPhase(removal_arg, obj, removal_extra_arg, presented_collision);
}

/* battle_initObject_80DA834(r5 = battle object); the closing per-frame update leaves the outputs */
Next battle_initObject_80DA834(void) {
    init_battle_object_battle_initObject_80DA834(R4, G(BattleObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battle_objectDestructOnHitPhase_80DA886 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
DamageOutcome apply_collision_damage(u32 kind, u32 spawnArg2, BattleObject *object, bool carry, bool overflow,
                                     u32 *lastDataAddress);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 force_action4_if_state_bit(BattleObject *obj, u32 prev_result);
u32 destroy_or_dazzle_object(BattleObject *obj, u32 incoming_side);
u32 spawn_destroy_effect_and_die(BattleObject *object);
u32 lingering_phase(BattleObject *obj, u32 passthrough);

/* Object-state flags that send a hit object straight to destruction instead of its action. */
#define COLLISION_DESTROY_FLAGS 0x3F800000u

enum {
    /* Offsets into the per-action handler table, as CurAction holds them */
    ACTION_CHECK_STATE_BIT = 0x0,
    ACTION_DESTROY_OR_DAZZLE = 0x4,
    ACTION_DESTROY_WITH_EFFECT = 0x8,
    ACTION_LINGER_THEN_DESTROY = 0xC,

    /* Collision presentation argument while time is stopped: the time-stop battle flag bit */
};

/* Plays the destroy effect, clears the collision region and marks the object destroyed. */
static void destroy_object_on_hit(BattleObject *object) {
    spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord, 0);
    play_sound_effect(SOUND_UNK_85, 0);
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Handles an object that hit something: clear its collision, spawn the hit effect,
 * apply damage, then either destroy it or run its action and present its collision.
 * Returns the object. */
static BattleObject *destruct_on_hit_phase(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    u32 last_data_address;
    DamageOutcome damage = apply_collision_damage(0, 0, object, false, false, &last_data_address);

    /* Lethal hit: the signed "less than" test of the damage result, using the overflow of the damage compare */
    bool result_negative = (s32)damage.result < 0;
    u32 lhs = damage.flags.a;
    u32 rhs = damage.flags.b;
    bool compare_overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
    if (result_negative != compare_overflow) {
        destroy_object_on_hit(object);
        return object;
    }

    /* Destroy instead of acting if any destroy flag is set on the collision data */
    if ((object->CollisionDataPtr->FlagsFromCollision & COLLISION_DESTROY_FLAGS) != 0) {
        destroy_object_on_hit(object);
        return object;
    }

    /* The action is skipped during time stop; the collision is presented either way */
    if (battle_time_stop_flag() == 0) {
        u32 action = object->CurAction;
        u32 handler_address = off_80DA8DC[action / sizeof(*off_80DA8DC)];
        switch (action) {
        case ACTION_CHECK_STATE_BIT:
            force_action4_if_state_bit(object, handler_address);
            break;
        case ACTION_DESTROY_OR_DAZZLE:
            destroy_or_dazzle_object(object, damage.kind_or_palette_mask);
            break;
        case ACTION_DESTROY_WITH_EFFECT:
            spawn_destroy_effect_and_die(object);
            break;
        case ACTION_LINGER_THEN_DESTROY:
            lingering_phase(object, handler_address);
            break;
        default:
            break; /* no handler past the end of the table */
        }
    }

    present_collision_data(object);
    return object;
}

/* Entry used by other typed code; only the object is needed, the callees read the rest from it. */
void battle_objectDestructOnHitPhase(u32 init_value, BattleObject *object, u32 navi_stats_address,
                                     u32 collision_data_address) {
    destruct_on_hit_phase(object);
}

Next battle_objectDestructOnHitPhase_80DA886(void) {
    R5 = (u32)(uintptr_t)destruct_on_hit_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectForceAction4OnStateBit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    return read_alliance_permission_flags();
}

enum {
    BATTLE_STATE_FORCE_ACTION_BIT = 0x02, /* bit of the battle state's Unk_5c value that forces the action */
};

/* If the battle state bit is set, clear the object's force-action flag, set its
 * current action to wait-for-animation, and reset its phase and
 * phase-initialized halfword.
 *
 * Returns the action value written when the action is forced, otherwise
 * prev_result unchanged. */
u32 force_action4_if_state_bit(BattleObject *obj, u32 prev_result) {
    if ((call_battle_getStateUnk5c_800139A() & BATTLE_STATE_FORCE_ACTION_BIT) == 0) {
        return prev_result;
    }

    obj->Flags &= ~OBJECT_FLAG_PAUSE_UPDATE; /* object flag cleared when the action is forced */
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return CUR_ACTION_WAIT_ANIM;
}

/* battle_objectForceAction4OnStateBit(object) -> r1 */
Next battle_objectForceAction4OnStateBit(void) {
    R1 = force_action4_if_state_bit(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyOrDazzle_PHASE_80DA908 ── */
BattleOverResult check_battle_over(void);
BattlePhaseModeInfo get_battle_phase_mode(u32 incoming_side);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    PHASE_MODE_NONE = 0,
    PHASE_MODE_SKIP_DESTROY_ANIMATION = 2,
};

/* Drop the object's collision region and switch it to action 8. Phase is reset to 0.
 * Returns 0, the value the collision region clear leaves as this function's second result. */
static u32 finish_object_teardown(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

/* Other phase modes: switch to animation 1, hide the shadow, then move to action 0xC.
 * Phase is reset to 0. Returns the flag that hiding the shadow reports. */
static u32 start_destroy_animation(BattleObject *obj) {
    obj->CurAnim = 1;
    SpriteNoShadowResult shadow = set_sprite_no_shadow((ObjectHeader *)obj);
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
    return shadow.resultFlag;
}

/* Advance a battle object that is being destroyed or dazzled. Does nothing while the
 * battle-over check returns 0 or the phase mode is 0. (The unreachable timer block
 * after the first unconditional branch in the original is dead code and is omitted.)
 * Returns the second result left by the last step that ran. */
u32 destroy_or_dazzle_object(BattleObject *obj, u32 incoming_side) {
    BattleOverResult check = check_battle_over();
    if (check.result == 0) {
        return check.lastByte;
    }

    BattlePhaseModeInfo phase = get_battle_phase_mode(incoming_side);
    if (phase.mode == PHASE_MODE_NONE) {
        return phase.last_checked;
    }

    if (phase.mode == PHASE_MODE_SKIP_DESTROY_ANIMATION) {
        return finish_object_teardown(obj);
    }
    return start_destroy_animation(obj);
}

/* battleObject_destroyOrDazzle_PHASE_80DA908: r5 = battle object -> r1 */
Next battleObject_destroyOrDazzle_PHASE_80DA908(void) {
    R1 = destroy_or_dazzle_object(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_spawnDestroyEffectAndDie ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    DESTROY_EFFECT_Z_OFFSET_object_spawnDestroyEffectAndDie = 10 << 16, /* added to the object's Z for the effect */
    DESTROY_EFFECT_PARAMS = 0x14,                                       /* spawn parameters of the destroy effect */
};

/* Spawns the destroy effect at the object's position (raised by the Z offset), clears its
 * collision region, and marks the object as destroyed.
 * Returns 0, the value that clearing the collision region leaves for the caller. */
u32 spawn_destroy_effect_and_die(BattleObject *object) {
    /* the X, Y and Z words of the object, starting at XCoord */
    const Rec_spawn_destroy_effect_and_die_effectParamsAddr *position =
        (const Rec_spawn_destroy_effect_and_die_effectParamsAddr *)&object->XCoord;
    u32 x = position->unk_00;
    u32 y = position->unk_04;
    u32 z = position->unk_08 + DESTROY_EFFECT_Z_OFFSET_object_spawnDestroyEffectAndDie;

    spawn_effect_object_0(x, y, z, DESTROY_EFFECT_PARAMS);
    clear_collision_region_object_clearCollisionRegion(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

Next object_spawnDestroyEffectAndDie(void) {
    u32 object = R5;
    R1 = spawn_destroy_effect_and_die(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectLingerThenDestroyPhase_80DA974 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Lingering phase of a battle object that is about to be destroyed.
 * First frame of the phase: copy the object's parameter halfword into the battle
 * state's Reward2Bonus, switch to animation 1, arm the destroy delay timer,
 * clear the object's collision region, and mark the phase as initialized.
 * Every frame: count the timer down; once it reaches zero, switch the object
 * to the destroy state.
 * Returns the function's second output: 0 on the first frame (what clearing the
 * collision region leaves there), otherwise the value passed in. */
u32 lingering_phase(BattleObject *obj, u32 passthrough) {
    u32 result = passthrough;

    if (obj->PhaseInitialized == 0) {
        BattleState *battle_state = eToolkit.BattleStatePtr;
        /* a halfword read starting at Param1 */
        battle_state->Reward2Bonus = *(u16 *)&obj->Param1;
        obj->CurAnim = 1;
        obj->Timer = BATTLE_OBJECT_TIMER_TIMED_DESTROY_DELAY;
        clear_collision_region_object_clearCollisionRegion(obj);
        result = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count down in 32-bit signed arithmetic, as the original's flags do:
     * a timer of 0 becomes -1 and ends the phase. */
    {
        s32 timer = obj->Timer - 1;
        obj->Timer = timer;
        if (timer <= 0) {
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        }
    }

    return result;
}

/* Thin adapter. The second output is passed in as well so later frames return it unchanged. */
Next battle_objectLingerThenDestroyPhase_80DA974(void) {
    R1 = lingering_phase(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── sprite_storePlayTimeTableValue ── */
/*
 * sprite_storePlayTimeTableValue: Breaks the global play-time counter down via the clock helper and stores a
 * table-selected 32-bit value (indexed by one breakdown component) into a sprite struct's field 0x2c.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080DA9A2-080DA9DC
 * THUMB, bn6f asm31.s:81124). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_storePlayTimeTableValue_typed) */
static Next L_sprite_storePlayTimeTableValue(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r3 = R3, lr = LR;
    /* 080DA9A2: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080DA9A4: bl clock_breakPlayTimeIntoHMSF_8000DE0 */
    {
        LR = (u32)0x80DA9A8 | 1u;
        CALL_LEAF(clock_breakPlayTimeIntoHMSF_8000DE0, 0x80DA9A8);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80DA9A8);
    }
    /* 080DA9A8: lsl r3, r3, #2 */
    r3 = (r3 << 2);
    /* 080DA9AA: ldr r0, off_80DA9B4 // =byte_80DA9B8 */
    r0 = A_byte_80DA9B8;
    /* 080DA9AC: ldr r0, [r0,r3] */
    r0 = LD32(r0 + r3);
    /* 080DA9AE: bl sprite_setUnk0x2c */
    {
        R0 = r0;
        LR = (u32)0x80DA9B2 | 1u;
        CALL_LEAF(sprite_setUnk0x2c, 0x80DA9B2);
        lr = LR;
        RET_ASSERT(0x80DA9B2);
    }
    /* 080DA9B2: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sprite_storePlayTimeTableValue_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_storePlayTimeTableValue);
    LR = return_address;
}

/*
 * sprite_storePlayTimeTableValue(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sprite_storePlayTimeTableValue(void) {
    sprite_storePlayTimeTableValue_typed(R0, R5);
    return DONE;
}

/* ── battle_spawnTypeA9ObjectAtPanel_80DA9DC ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    MYSTERY_DATA_OBJECT_INDEX = 0xA9, /* type-3 object spawned by this function */
};

/* Spawn a type-0xA9 object and, if the spawn succeeded, record its panel position and element
 * and make it pause its update, but keep updating during time stop. */
void spawn_type_a9_object_at_panel(u32 panel_x, u32 panel_y, u32 element, u32 params) {
    /* The spawn's x and y arguments receive the panel row and the element, as in the original. */
    SpawnedBattleObject spawn = spawn_type3(MYSTERY_DATA_OBJECT_INDEX, panel_y, element, 0, params);
    BattleObject *object = spawn.object;

    if (object == NULL) {
        return;
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->Flags |= OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

Next battle_spawnTypeA9ObjectAtPanel_80DA9DC(void) {
    /* The original restores r5 after the spawn. */
    u32 saved_r5 = R5;
    spawn_type_a9_object_at_panel(R0, R1, R2, R4);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── rng_pickRandomHalfwordFromTableEntry_80DA9FE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_rng_pickRandomHalfwordFromTableEntry_80DA9FE(void) {
    return step_positive_rng().value;
}

enum {
    RNG_SLOT_MASK = 0xE, /* low roll bits: even byte offset 0..14 inside an entry */
    ENTRY_HALFWORDS = 8, /* one table entry is 16 bytes, i.e. 8 halfwords */
};

/* rng_pickRandomHalfwordFromTableEntry_80DA9FE: 080DA9FE-080DAA28 THUMB
 * Picks one halfword at random from a 16-byte entry of byte_80211A0:
 *   the entry is selected by table_index,
 *   the halfword within it by the RNG roll masked to 0-7 (8 halfwords per entry). */
u32 pick_random_halfword_from_table_entry(u32 table_index) {
    u32 roll = call_GetPositiveSignedRNG_rng_pickRandomHalfwordFromTableEntry_80DA9FE();
    u32 slot_halfword = (roll & RNG_SLOT_MASK) >> 1; /* halfword slot 0..7 */
    return byte_80211A0[table_index * ENTRY_HALFWORDS + slot_halfword];
}

Next rng_pickRandomHalfwordFromTableEntry_80DA9FE(void) {
    R0 = pick_random_halfword_from_table_entry(R0);
    RETURN_TO_CALLER();
}
