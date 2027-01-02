/*
 * battle/objects/time_freeze_runner.c
 * The objects that replace an actor during time freeze, that carry the SnakeArm, and that run the time-freeze
 * steps.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0xc_80E11FC ── */
void navicopy_init(BattleObject *object);
void update_battle_object_phase_sub_80E12BA(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Runs the handler for the object's current state: set it up, tick it, or free it. */
static void run_current_state_handler_t4_0xc_80E11FC(BattleObject *battle_object) {
    switch (battle_object->CurState) {
    case CUR_STATE_INITIALIZE:
        navicopy_init(battle_object);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_phase_sub_80E12BA(battle_object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(battle_object);
        break;
    default:
        break; /* past the handler table: does not occur */
    }
}

/* t4_0xc_80E11FC: 080E11FC-080E121C THUMB
 * State dispatcher for battle object type 4, subtype 12. */
Next t4_0xc_80E11FC(void) {
    run_current_state_handler_t4_0xc_80E11FC(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_type4Obj0CInit_80E121C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline u32 call_unpackVerActorTyAndAIIdx_800F29C_sub_80E121C(u32 enemy_index) {
    return unpack_ver_actor_type_and_ai_index(enemy_index).actor_type;
}

u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
typedef struct {
    u32 category;
    u32 index;
} call_chip_class_lookup_800FC9E_result;
/* generated wrapper: chip_class_lookup_800FC9E calls its typed function chip_class_lookup directly (C values, no guest registers) */
static inline call_chip_class_lookup_800FC9E_result call_chip_class_lookup_800FC9E(u32 class, u32 code) {
    u32 flag;
    u32 result = chip_class_lookup(class, code, &flag);
    return (call_chip_class_lookup_800FC9E_result){flag, result};
}

AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
NaviPaletteLookup look_up_navi_palette(BattleObject *battle_obj, u32 last_operand);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 dispatch_mode_or_spawn_helper(u32 selector, u32 mode_value, u32 helper_arg, u32 spawn_z, BattleObject *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void update_battle_object_phase_sub_80E12BA(BattleObject *object);

enum {
    NAVICOPY_ACTOR_TYPE = 2,      /* actor type of a navi, from unpackVerActorTyAndAIIdx */
    NAVI_STAT_SPRITE_CODE = 0x2C, /* navi stats bytes that select the sprite */
    NAVI_STAT_SPRITE_CLASS = 0x29,
    NAVICOPY_SPRITE_LOAD_MODE = 0x80,
    NAVICOPY_SPAWN_HELPER_ARG = 1,
    NAVICOPY_BASE_ANIM = 3,
};

static bool navicopy_is_navi(BattleObject *object) {
    return call_unpackVerActorTyAndAIIdx_800F29C_sub_80E121C(object->NameID) == NAVICOPY_ACTOR_TYPE;
}

/* Give this object a copy of its related navi's sprite: same position, palette,
 * facing and form, with the animation picked by Param4. */
static void navicopy_load_sprite(BattleObject *object, BattleObject *navi) {
    BattleObject *source = object->RelatedObject1Ptr;
    u32 sprite_code = read_alliance_navi_stat(source, NAVI_STAT_SPRITE_CODE).value;
    u32 sprite_class = read_alliance_navi_stat(source, NAVI_STAT_SPRITE_CLASS).value;
    call_chip_class_lookup_800FC9E_result sprite = call_chip_class_lookup_800FC9E(sprite_class, sprite_code);

    load_object_sprite_sprite_load(NAVICOPY_SPRITE_LOAD_MODE, sprite.category, sprite.index, (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_shadow_flags((ObjectHeader *)object);
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* snap to the related object's position */
    BattleObject *anchor = object->RelatedObject1Ptr;
    u32 x = anchor->XCoord;
    u32 y = anchor->YCoord;
    u32 z = anchor->ZCoord;
    object->XCoord = x;
    object->YCoord = y;
    object->ZCoord = z;

    u32 palette = look_up_navi_palette(navi, x).choice.palette;
    u32 sprite_offset = set_sprite_palette(palette, (ObjectHeader *)object);
    u32 sprite_address = sprite_offset + (uintptr_t)object;

    if (navicopy_is_navi(navi)) {
        source = object->RelatedObject1Ptr;
        sprite_code = read_alliance_navi_stat(source, NAVI_STAT_SPRITE_CODE).value;
        sprite_class = read_alliance_navi_stat(source, NAVI_STAT_SPRITE_CLASS).value;
        /* The sprite address from setting the palette is passed on as the spawn height.
         * The dispatched mode or helper is taken to leave the current object in place. */
        dispatch_mode_or_spawn_helper(sprite_class, sprite_code, NAVICOPY_SPAWN_HELPER_ARG, sprite_address, object);
    }

    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    object->CurAnim = NAVICOPY_BASE_ANIM + object->Param4;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* differs from CurAnim, so the animation restarts */
}

/* Init state: set up the sprite if the related object is a navi, then switch
 * to the update state and run its first update. Returns the current object. */
static BattleObject *navicopy_run_init(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;

    if (navicopy_is_navi(related)) {
        navicopy_load_sprite(object, related);
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_battle_object_phase_sub_80E12BA(object);
    return object;
}

void navicopy_init(BattleObject *object) {
    navicopy_run_init(object);
}

/* battle_type4Obj0CInit_80E121C(r5 = battle object) -> r5 = battle object */
Next battle_type4Obj0CInit_80E121C(void) {
    u32 saved_r4 = R4;
    BattleObject *object = navicopy_run_init(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)object;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickRelatedTeardownOnFrameBit80_80E12BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80E12BA;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80E12BA
call_unpackVerActorTyAndAIIdx_800F29C_sub_80E12BA(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80E12BA){result.actor_type, result.ai_index};
}

CleanupResult cleanup_battle_object(BattleObject *object_addr, u32 skipMask, BattleObject *callerR5);

call_dispatch_801DACC_result_sub_80E146C detach_battle_object(BattleObject *battleObject);

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

void teardown_run(u32 kind, u32 slot, u32 entry_r5);

KillResult kill_object_with_dependents(BattleObject *obj);
/* generated wrapper: battle_killObjectWithDependents calls its typed function kill_object_with_dependents directly (C values, no guest registers) */
static inline void call_battle_killObjectWithDependents(BattleObject *obj) {
    kill_object_with_dependents(obj);
}

void flag_self_and_related_for_removal(BattleObject *object);
/* generated wrapper: battle_flagSelfAndRelatedForRemoval calls its typed function flag_self_and_related_for_removal directly (C values, no guest registers) */
static inline void call_battle_flagSelfAndRelatedForRemoval(BattleObject *object) {
    flag_self_and_related_for_removal(object);
}

TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

enum {
    ACTOR_TYPE_FULL_TEARDOWN = 2,      /* related actor type that is cleaned up or killed outright */
    CLEANUP_SKIP_NOTHING = 0,          /* cleanup mask: run every cleanup step */
    SPRITE_FRAME_ANIMATION_END = 0x80, /* frame attribute bit: the animation has finished */
};

/* Actor type group of a related object's name ID. */
static u32 related_actor_type(const BattleObject *related) {
    return call_unpackVerActorTyAndAIIdx_800F29C_sub_80E12BA(related->NameID).actor_type;
}

/* Per-frame phase update of a battle object. */
void update_battle_object_phase_sub_80E12BA(BattleObject *object) {
    /* First frame: release the related object if this object asks for it,
     * then mark the setup as done. */
    if (object->PhaseInitialized == 0) {
        if (object->Param4 != 0) {
            BattleObject *related = object->RelatedObject1Ptr;
            if (related_actor_type(related) == ACTOR_TYPE_FULL_TEARDOWN) {
                cleanup_battle_object(related, CLEANUP_SKIP_NOTHING, object);
            } else {
                detach_battle_object(related);
            }
        }
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Once the animation has finished, hide the object and tear it down. */
    if ((read_sprite_frame_params((ObjectHeader *)object).attr_flags & SPRITE_FRAME_ANIMATION_END) != 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE; /* header flag cleared when the object is torn down */

        {
            BattleObject *related = object->RelatedObject1Ptr;
            call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80E12BA name =
                call_unpackVerActorTyAndAIIdx_800F29C_sub_80E12BA(related->NameID);
            teardown_run(name.actor_type, name.ai_index, (uintptr_t)object);
        }

        /* Without Param4, kill the related object (and its dependents) or just flag it. */
        if (object->Param4 == 0) {
            BattleObject *related = object->RelatedObject1Ptr;
            if (related_actor_type(related) == ACTOR_TYPE_FULL_TEARDOWN) {
                call_battle_killObjectWithDependents(related);
            } else {
                call_battle_flagSelfAndRelatedForRemoval(related);
            }
        }

        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (const ObjectHeader *)object, object);
}

/* battleObject_tickRelatedTeardownOnFrameBit80_80E12BA: 080E12BA-080E1332 THUMB
 * inputs: r5 (object); preserved: r4 */
Next battleObject_tickRelatedTeardownOnFrameBit80_80E12BA(void) {
    u32 object = R5;
    u32 saved_r4 = R4;
    update_battle_object_phase_sub_80E12BA(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sub_80E1332 ── */
/* battle_spawnLinkedObjType2d, declared as its own part defines it. */
LinkedSpawnResult_battle_spawnLinkedObjType2d spawn_linked_obj_type2d(BattleObject *parent, u32 param, u32 y, u32 z,
                                                                      u32 params, u32 callerR5);

/* Spawn battle object type 0x2D attached to a parent object.
 * The parent stays a u32 address because other files call this function with that type.
 * The callee's last argument only feeds its returned copy of the current object,
 * which this function does not use, so 0 is passed. */
void spawn_linked_object_type2d(BattleObject *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    spawn_linked_obj_type2d(arg0, arg1, arg2, arg3, arg4, 0);
}

Next sub_80E1332(void) {
    spawn_linked_object_type2d(G(BattleObject, R0), R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battle_objectCleanup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);
typedef struct {
    u32 flags;
    u32 value;
} call_SetAIDataUnk0x48Flag_result_battle_objectCleanup;
/* generated wrapper: SetAIDataUnk0x48Flag calls its typed function set_ai_data_flag_bits directly (C values, no guest registers) */
static inline call_SetAIDataUnk0x48Flag_result_battle_objectCleanup call_SetAIDataUnk0x48Flag_battle_objectCleanup(
    u32 flag_bits, BattleObject *battle_object) {
    AIDataFlagsResult result = set_ai_data_flag_bits(flag_bits, battle_object);
    return (call_SetAIDataUnk0x48Flag_result_battle_objectCleanup){result.flags, (u32)(uintptr_t)result.ai_data};
}

u32 clear_subordinate_field_0c(BattleObject *object_addr);
/* generated wrapper: battle_clearSubordinateObjectField0C calls its typed function clear_subordinate_field_0c directly (C values, no guest registers) */
static inline u32 call_battle_clearSubordinateObjectField0C(BattleObject *object_addr) {
    return clear_subordinate_field_0c(object_addr);
}

typedef struct {
    u32 r0;
    BattleState *r1;
    u32 r2;
} call_battle_networkInvert_result_battle_objectCleanup;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_battle_objectCleanup call_battle_networkInvert_battle_objectCleanup(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_battle_objectCleanup){R0, G(BattleState, R1), R2};
}

typedef struct {
    u32 r1, r2, r3;
    bool v;
} DispatchResult;
/* register form: dispatch_801DACC can hand r3 back unchanged, so r3 must hold its current value at the call */
static DispatchResult dispatch_801DACC_with_r3(u32 flags, u32 r3) {
    R0 = flags;
    R3 = r3;
    GUEST_CALL(dispatch_801DACC);
    return (DispatchResult){R1, R2, R3, OVERFLOW_FLAG()};
}

u32 clear_object_field_64(BattleState *obj_addr);
/* generated wrapper: clearField64_80E0F22 calls its typed function clear_object_field_64 directly (C values, no guest registers) */
static inline u32 call_sub_80E0F22(BattleState *obj_addr) {
    return clear_object_field_64(obj_addr);
}

u32 clear_current_ai_script(BattleObject *object);
/* generated wrapper: battle_aIScriptClearCurrent calls its typed function clear_current_ai_script directly (C values, no guest registers) */
static inline u32 call_battle_aIScriptClearCurrent(BattleObject *object) {
    return clear_current_ai_script(object);
}

/* Each bit set in skipMask leaves out one step of the cleanup. */
enum {
    CLEANUP_SKIP_SUBORDINATE_OBJECT = 1 << 0,
    CLEANUP_SKIP_LAST_HIT_OBJECT = 1 << 1,
    CLEANUP_SKIP_COLLISION_OBJ_4C = 1 << 2,
    CLEANUP_SKIP_DISPATCH_801DACC = 1 << 3,
    CLEANUP_SKIP_SUBORDINATE_AI = 1 << 4,
    CLEANUP_SKIP_AI_SCRIPT = 1 << 5
};

#define OBJECT_FLAG_BIT_1     2
#define AI_UNK48_CLEANUP_FLAG 0x100000
#define COLLISION_OBJECT_4C   0x4C

/* Clear bit 1 of an object's header flags; returns the new flags byte. */
static u32 clear_object_flag_bit1(ObjectHeader *object) {
    u32 flags = object->Flags & ~OBJECT_FLAG_VISIBLE;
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
CleanupResult cleanup_battle_object(BattleObject *object_addr, u32 skipMask, BattleObject *callerR5) {
    BattleObject *object = object_addr;
    CleanupResult result;
    bool overflow = false;
    CollisionData *collision = object->CollisionDataPtr;

    /* SetAIDataUnk0x48Flag takes the object in r5, so r5 must be restored on return */
    result.callerObject = callerR5;

    result.aiDataOrMask = G(AIData, clear_object_flag_bit1(((ObjectHeader *)object_addr)));

    call_SetAIDataUnk0x48Flag_result_battle_objectCleanup aiFlag =
        call_SetAIDataUnk0x48Flag_battle_objectCleanup(AI_UNK48_CLEANUP_FLAG, object_addr);
    result.stateOrObject = G(BattleState, aiFlag.flags);
    result.flagValue = aiFlag.value;

    if (!(skipMask & CLEANUP_SKIP_SUBORDINATE_OBJECT)) {
        result.aiDataOrMask = object->AIDataPtr;
        result.stateOrObject = G(BattleState, (u32)(uintptr_t)result.aiDataOrMask->SubordinateObjectPtr);
        if (result.stateOrObject != 0) {
            result.stateOrObject =
                G(BattleState, call_battle_clearSubordinateObjectField0C(G(BattleObject, result.stateOrObject)));
        }
    }

    if (!(skipMask & CLEANUP_SKIP_LAST_HIT_OBJECT)) {
        result.stateOrObject = G(BattleState, collision->StatusEffectObjectPtr);
        if (result.stateOrObject != 0) {
            result.aiDataOrMask = G(AIData, clear_object_flag_bit1(G(ObjectHeader, result.stateOrObject)));
            result.flagValue = OBJECT_FLAG_BIT_1;
        }
    }

    if (!(skipMask & CLEANUP_SKIP_COLLISION_OBJ_4C)) {
        result.aiDataOrMask = G(AIData, COLLISION_OBJECT_4C);
        result.stateOrObject = G(BattleState, LD32((u32)(uintptr_t)collision + COLLISION_OBJECT_4C));
        if (result.stateOrObject != 0) {
            result.aiDataOrMask = G(AIData, clear_object_flag_bit1(G(ObjectHeader, result.stateOrObject)));
            result.flagValue = OBJECT_FLAG_BIT_1;
        }
    }

    if (!(skipMask & CLEANUP_SKIP_DISPATCH_801DACC)) {
        call_battle_networkInvert_result_battle_objectCleanup side =
            call_battle_networkInvert_battle_objectCleanup(object->Alliance);
        result.stateOrObject = side.r1;
        result.aiDataOrMask = G(AIData, side.r2);
        if (side.r0 != 1) {
            DispatchResult dispatched = dispatch_801DACC_with_r3(2, result.flagValue);
            result.stateOrObject = G(BattleState, dispatched.r1);
            result.aiDataOrMask = G(AIData, dispatched.r2);
            result.flagValue = dispatched.r3;
            overflow = dispatched.v;
        }
    }

    if (!(skipMask & CLEANUP_SKIP_SUBORDINATE_AI)) {
        AIData *aiData = object->AIDataPtr;
        BattleObject *subordinate = G(AIData, aiData)->SubordinateAIObjectPtr;
        if (subordinate != 0) {
            result.stateOrObject = G(BattleState, call_sub_80E0F22((BattleState *)subordinate));
        }
    }

    if (!(skipMask & CLEANUP_SKIP_AI_SCRIPT)) {
        AIData *aiData = object->AIDataPtr;
        u32 script = (u32)(uintptr_t)aiData->AIScriptOffset;
        if (script != 0) {
            result.stateOrObject = G(BattleState, call_battle_aIScriptClearCurrent(G(BattleObject, script)));
        }
    }

    /* carry ends up as the last skip bit tested */
    encode_carry_overflow(&result, (skipMask & CLEANUP_SKIP_AI_SCRIPT) != 0, overflow);
    return result;
}

/* battle_objectCleanup(r0 = battle object, r1 = skip mask) -> r1, r2, r3, c, v */
Next battle_objectCleanup(void) {
    CleanupResult result = cleanup_battle_object(G(BattleObject, R0), R1, G(BattleObject, R5));
    R1 = (u32)(uintptr_t)result.stateOrObject;
    R2 = (u32)(uintptr_t)result.aiDataOrMask;
    R3 = result.flagValue;
    R5 = (u32)(uintptr_t)result.callerObject;
    SET_FLAGS_ADD(result.flagAddA, result.flagAddB);
    RETURN_TO_CALLER();
}

/* ── battle_killObjectWithDependents ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_killObjectWithDependents(BattleObject *object) {
    return object_read_flags(object);
}

void set_object_flag_0c(BattleObject *object);
/* generated wrapper: object_setByte0CTo1_80E0DD0 calls its typed function set_object_flag_0c directly (C values, no guest registers) */
static inline void call_sub_80E0DD0(BattleObject *object) {
    set_object_flag_0c(object);
}

BlindLookup look_up_blinded_player(u32 alliance, bool carry, u32 *player_side);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
InvertResult battle_network_invert(u32 value);
void run_selected_routines(u32 mask);
u32 set_npc_layer_priority_override(OverworldNPCObject *npc);
u32 mark_object_deleted(Rec_mark_object_deleted_object *object);

/* battle_killObjectWithDependents: 080E13DC-080E146C THUMB Kills an object and its dependents: marks
 * the owner and linked collision objects as hit, clears the AI flag, and tears down subordinate
 * objects. */

#define AI_FLAG_CLEAR_MASK   0x100000u /* literal pool word at 0x080E1518 */
#define OBJECT_FLAG_SKIP_BIT 0x4u      /* object_getFlag bit: skip the owner-hit check */
#define OBJECT_FLAG_HIT      0x2u      /* bit set on objects that were hit */

enum {
    KILL_SCENE_ROUTINE_MASK = 2 /* battle scene setup routines run on a kill */
};

/* Collision data, layout as this function uses it: the flags byte of a second linked object. */
typedef struct {
    u8 pad_00[0x4C];
    u8 *LinkedObjectFlags;
} CollisionLinkRecord_battle_killObjectWithDependents;

/* Sets the "hit" bit on an object flags byte. */
static void set_hit_flag(u8 *flags) {
    *flags |= OBJECT_FLAG_HIT;
}

KillResult kill_object_with_dependents(BattleObject *obj) {
    KillResult out = {0};
    CollisionData *collision = obj->CollisionDataPtr;
    u32 player_side = 0;
    BattleObject *subordinate;
    u8 *last_hit;
    u8 *linked;
    BattleObject *sub_ai;
    Rec_mark_object_deleted_object *script;
    InvertResult inverted;

    /* Unless the skip bit is set, mark the object as hit when the player lookup
     * for its alliance succeeds. */
    if ((call_object_getFlag_battle_killObjectWithDependents(obj) & OBJECT_FLAG_SKIP_BIT) == 0) {
        BlindLookup lookup = look_up_blinded_player(obj->Alliance, false, &player_side);
        if (lookup.result != 0) {
            set_hit_flag(&obj->Flags);
        }
    }

    /* Clear the AI flag and tear down the subordinate object, if any. */
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(AI_FLAG_CLEAR_MASK, obj);

    subordinate = obj->AIDataPtr->SubordinateObjectPtr;
    if (subordinate != NULL) {
        call_sub_80E0DD0(subordinate);
    }

    /* Mark the linked collision objects as hit. */
    last_hit = (u8 *)collision->StatusEffectObjectPtr;
    if (last_hit != NULL) {
        set_hit_flag(last_hit);
    }
    linked = ((CollisionLinkRecord_battle_killObjectWithDependents *)collision)->LinkedObjectFlags;
    if (linked != NULL) {
        set_hit_flag(linked);
    }

    inverted = battle_network_invert(obj->Alliance);
    out.cmp_lhs = inverted.result;
    out.cmp_rhs = 1;
    if (inverted.result != 1) {
        run_selected_routines(KILL_SCENE_ROUTINE_MASK);
        out.cmp_lhs = 0;
    }

    /* Tear down the subordinate AI object, if any. */
    sub_ai = obj->AIDataPtr->SubordinateAIObjectPtr;
    if (sub_ai != NULL) {
        set_npc_layer_priority_override((OverworldNPCObject *)sub_ai);
    }

    /* Delete the object when it has an AI script. A zero offset leaves Z set and N clear. */
    script = (Rec_mark_object_deleted_object *)obj->AIDataPtr->AIScriptOffset;
    out.script_offset = (uintptr_t)script;
    out.flag_source = 0;
    if (script != NULL) {
        out.flag_source = mark_object_deleted(script);
    }
    return out;
}

Next battle_killObjectWithDependents(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r7 = R7; /* the original pops these before returning */
    KillResult k = kill_object_with_dependents(G(BattleObject, R0));
    R4 = entry_r4, R5 = entry_r5, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearFlag2OnSelfAndHitLinks_80E146C ── */
u32 clear_subordinate_field_0c(BattleObject *object);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

enum {
    DETACH_SCREEN_UPDATES = 1 /* update handler bits requested after a detach */
};

/* Collision data, layout as this function uses it: one more linked object past the header's fields. */
typedef struct {
    u8 pad_00[0x4C];
    ObjectHeader *LinkedObject;
} CollisionLinkRecord_battleObject_clearFlag2OnSelfAndHitLinks_80E146C;

/* Clear the visible flag in an object's header. */
static void clear_header_flag_0x2(ObjectHeader *header) {
    header->Flags &= ~OBJECT_FLAG_VISIBLE;
}

/* Detach a battle object: clear its own header flag, release its subordinate object,
 * clear the flag on the last object that hit it and on the collision data's extra
 * linked object, then run the screen update handlers.
 * No caller reads the returned struct, so it is left zeroed. */
call_dispatch_801DACC_result_sub_80E146C detach_battle_object(BattleObject *battleObject) {
    CollisionData *collision = battleObject->CollisionDataPtr;

    clear_header_flag_0x2((ObjectHeader *)battleObject);

    BattleObject *subordinate = battleObject->AIDataPtr->SubordinateObjectPtr;
    if (subordinate != NULL) {
        clear_subordinate_field_0c(subordinate);
    }

    ObjectHeader *lastHitObject = collision->StatusEffectObjectPtr;
    if (lastHitObject != NULL) {
        clear_header_flag_0x2(lastHitObject);
    }

    ObjectHeader *linkedObject =
        ((CollisionLinkRecord_battleObject_clearFlag2OnSelfAndHitLinks_80E146C *)collision)->LinkedObject;
    if (linkedObject != NULL) {
        clear_header_flag_0x2(linkedObject);
    }

    /* the handlers' overflow input only feeds a flag result, which is unused here */
    run_update_handlers_dispatch_801DACC(DETACH_SCREEN_UPDATES, false);

    return (call_dispatch_801DACC_result_sub_80E146C){0};
}

/* battleObject_clearFlag2OnSelfAndHitLinks_80E146C: r0 = battle object. r4 is kept across the
 * update handlers; what they leave in r5-r12 stays in place for the caller. */
Next battleObject_clearFlag2OnSelfAndHitLinks_80E146C(void) {
    u32 savedR4 = R4;
    detach_battle_object(G(BattleObject, R0));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_flagSelfAndRelatedForRemoval ── */
void set_object_flag_0c(BattleObject *object);
void run_selected_routines(u32 mask);

/* Header flag bit that marks an object for removal. */

/* Collision data, layout as this function uses it: another object tied to this one. */
typedef struct {
    u8 pad_00[0x4C];
    ObjectHeader *LinkedObject;
} CollisionLinkRecord;

static void mark_object_for_removal(ObjectHeader *object) {
    object->Flags |= OBJECT_FLAG_VISIBLE;
}

/* Flag a battle object for removal, along with the objects attached to it. */
void flag_self_and_related_for_removal(BattleObject *object) {
    BattleObject *self = object; /* callers pass the object as u32 */
    CollisionData *collision = self->CollisionDataPtr;
    BattleObject *subordinate;
    ObjectHeader *status_effect_object;
    ObjectHeader *linked;

    mark_object_for_removal((ObjectHeader *)self);

    subordinate = self->AIDataPtr->SubordinateObjectPtr;
    if (subordinate != NULL) {
        set_object_flag_0c(subordinate);
    }

    status_effect_object = collision->StatusEffectObjectPtr;
    if (status_effect_object != 0) {
        mark_object_for_removal(status_effect_object);
    }

    linked = ((CollisionLinkRecord *)collision)->LinkedObject;
    if (linked != NULL) {
        mark_object_for_removal(linked);
    }

    /* run the first battle scene setup routine (mask bit 0) */
    run_selected_routines(1);
}

/* battle_flagSelfAndRelatedForRemoval(r0 = battle object) */
Next battle_flagSelfAndRelatedForRemoval(void) {
    u32 saved_r4 = R4;
    flag_self_and_related_for_removal(G(BattleObject, R0));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_objectCleanupByState ── */
/*
 * battle_objectCleanupByState: Dispatches a battle object's teardown to one of two cleanup routines based on
 * the value of its +0x58 state byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E14EC-080E1502
 * THUMB, bn6f asm31.s:96594). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectCleanupByState_typed) */
static Next L_battle_objectCleanupByState(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r2 = R2, r3 = R3, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E14EC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E14EE: ldr r2, [r0,#0x58] */
    r2 = LD32(r0 + 0x58);
    /* 080E14F0: ldrb r3, [r2] */
    r3 = LD8(r2);
    /* 080E14F2: cmp r3, #2 */
    nz = SUBS(r3, 2);
    /* 080E14F4: bne loc_80E14FC */
    if (COND_NE) {
        goto L_080E14FC;
    }
    /* 080E14F6: bl battle_objectCleanup */
    {
        LR = (u32)0x80E14FA | 1u;
        CALL_LEAF(battle_objectCleanup, 0x80E14FA);
        lr = LR;
        RET_ASSERT(0x80E14FA);
    }
    /* 080E14FA: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080E14FC:;
    /* 080E14FC: bl battleObject_clearFlag2OnSelfAndHitLinks_80E146C */
    {
        cpu.v = v;
        LR = (u32)0x80E1500 | 1u;
        CALL_LEAF(battleObject_clearFlag2OnSelfAndHitLinks_80E146C, 0x80E1500);
        lr = LR;
        RET_ASSERT(0x80E1500);
    }
    /* 080E1500: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_objectCleanupByState_typed(u32 battleobjectptr, u32 a1) {
    R0 = battleobjectptr;
    R1 = a1;
    u32 return_address = LR;
    run(L_battle_objectCleanupByState);
    LR = return_address;
}

/*
 * battle_objectCleanupByState(r0 = battleobjectptr, r1 = a1) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next battle_objectCleanupByState(void) {
    battle_objectCleanupByState_typed(R0, R1);
    return DONE;
}

/* ── battleObject_destroyOrFlagForRemoval_80E1502 ── */
/*
 * battleObject_destroyOrFlagForRemoval_80E1502: Proposed name: battleObject_destroyOrFlagForRemoval_80E1502.
 * Reads the object's state byte through the pointer at offset 0x58. If the byte is 2, it fully kills the object
 * with its dependents. Otherwise it only flags the object and related objects for removal.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1502-080E1520 THUMB, bn6f asm31.s:96610). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_destroyOrFlagForRemoval_80E1502_typed) */
static Next L_battleObject_destroyOrFlagForRemoval_80E1502(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r2 = R2, r3 = R3, lr = LR;
    /* 080E1502: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E1504: ldr r2, [r0,#0x58] */
    r2 = LD32(r0 + 0x58);
    /* 080E1506: ldrb r3, [r2] */
    r3 = LD8(r2);
    /* 080E1508: cmp r3, #2 */
    if (r3 != 2) {
        goto L_080E1512;
    }
    /* 080E150A: bne loc_80E1512 */
    /* 080E150C: bl battle_killObjectWithDependents */
    {
        LR = (u32)0x80E1510 | 1u;
        CALL_LEAF(battle_killObjectWithDependents, 0x80E1510);
        lr = LR;
        RET_ASSERT(0x80E1510);
    }
    /* 080E1510: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080E1512:;
    /* 080E1512: bl battle_flagSelfAndRelatedForRemoval */
    {
        LR = (u32)0x80E1516 | 1u;
        CALL_LEAF(battle_flagSelfAndRelatedForRemoval, 0x80E1516);
        lr = LR;
        RET_ASSERT(0x80E1516);
    }
    /* 080E1516: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_destroyOrFlagForRemoval_80E1502_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battleObject_destroyOrFlagForRemoval_80E1502);
    LR = return_address;
}

/*
 * battleObject_destroyOrFlagForRemoval_80E1502(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_destroyOrFlagForRemoval_80E1502(void) {
    battleObject_destroyOrFlagForRemoval_80E1502_typed(R0);
    return DONE;
}

/* ── t4_0xf_80E1520 ── */
/*
 * t4_0xf_80E1520 -- snake-arm battle object state dispatcher.
 *
 * Reads the battle object's current state and runs the matching handler
 * (the entries of the table at off_80E1534):
 *   0: snakearm_initObject               (set-up on the first tick)
 *   1: battleObject_snakeArmTick_80E1566 (per-frame behaviour)
 *   2: object_freeMemoryWrapper_8016C9C  (shared cleanup stub)
 */

BattleObject *snakearm_init_object(BattleObject *obj);
void snake_arm_tick_battleObject_snakeArmTick_80E1566(BattleObject *arm);
void free_battle_object_object_freeMemoryWrapper_8016C9C(BattleObject *object);

/* Run the handler for the object's current state. The two tick state values are
 * handed on to the set-up and per-frame handlers. */
static void run_snake_arm_state(BattleObject *obj, BattleObject *object_address) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE: /* snake arm state init */
        snakearm_init_object(obj);
        break;
    case CUR_STATE_UPDATE:
        snake_arm_tick_battleObject_snakeArmTick_80E1566(obj);
        break;
    case CUR_STATE_DESTROY: /* snake arm state free */
        free_battle_object_object_freeMemoryWrapper_8016C9C(object_address);
        break;
    default:
        break; /* no such state: outside the handler table */
    }
}

/* t4_0xf_80E1520(r5 = battle object) */
Next t4_0xf_80E1520(void) {
    u32 saved_r5 = R5;
    run_snake_arm_state(G(BattleObject, R5), G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── snakearm_initObject ── */
/* sprite_load arguments for the snake arm's graphics */
enum {
    SNAKEARM_SPRITE_LOAD_FLAGS = 0x80,
    SNAKEARM_SPRITE_CATEGORY = 0xC,
    SNAKEARM_SPRITE_INDEX = 9,
};

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void snake_arm_tick_battleObject_snakeArmTick_80E1566(BattleObject *arm);

/* Initialise a SnakeArm battle object (runs once when the object spawns):
 * load its sprite resources, mark the header as sprite-initialised, switch
 * the object to the generic UPDATE state handler, and run one tick of its
 * state machine.  Returns the object. */
BattleObject *snakearm_init_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    load_object_sprite_sprite_load(SNAKEARM_SPRITE_LOAD_FLAGS, SNAKEARM_SPRITE_CATEGORY, SNAKEARM_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header); /* snake arms cast no shadow */

    /* Set the "sprite initialised" bit in the object header flags. */
    header->Flags |= OBJECT_FLAG_VISIBLE;

    /* Hand the object over to the UPDATE state handler. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* Run one tick of the snake arm state machine. */
    snake_arm_tick_battleObject_snakeArmTick_80E1566(obj);
    return obj;
}

/* snakearm_initObject(object) -> object */
Next snakearm_initObject(void) {
    R5 = (u32)snakearm_init_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_snakeArmTick_80E1566 ── */
u32 battle_time_stop_flag(void);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);
BattleOverResult check_battle_over(void);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
BattleObject *find_enemy_targets(BattleObject *battle_obj);
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
ObjectPanelUpdate update_object_panels(BattleObject *obj);

enum {
    ARM_LIFT = 8 << 16, /* 8 pixels, 16.16 fixed point */
    ARM_POSE = 0x11,
    ANIM_WITHOUT_ARM_OFFSET = 0x4F,
    NAVI_STAT_HIDES_ARM = 0x29,
    NAVI_STAT_ARM_FORM = 0x2C,
    ARM_FORM_MIN = 0xB,
    ARM_FORM_MAX = 0x18
};

/* Whether the arm is drawn: only for the player's side, in the navi forms that have one. */
static bool arm_is_shown(BattleObject *arm) {
    if (read_alliance_navi_stat(arm, NAVI_STAT_HIDES_ARM).value != 0) {
        return false;
    }
    u32 form = read_alliance_navi_stat(arm, NAVI_STAT_ARM_FORM).value;
    return form >= ARM_FORM_MIN && form <= ARM_FORM_MAX && battle_network_invert(arm->Alliance).result == 0;
}

/* Move the snake arm to the arm position of the enemy it targets. */
static void snake_arm_follow_target(BattleObject *arm) {
    BattleObject *target = find_enemy_targets(arm);
    u32 name_id = target->NameID;
    u32 offset_x = 0;
    u32 offset_z = 0;
    if (name_id < BATTLE_OBJECT_NAME_ID_SNAKE_ARM_RANGE_FIRST || name_id > BATTLE_OBJECT_NAME_ID_SNAKE_ARM_RANGE_LAST ||
        target->CurAnim != ANIM_WITHOUT_ARM_OFFSET) {
        ArmPosition_getBattleArmPositionMaybe_8018810 position =
            get_battle_arm_position(name_id, ARM_POSE, target->Alliance, target->DirectionFlip);
        offset_x = position.x;
        offset_z = position.y;
    }
    arm->XCoord = target->XCoord + (offset_x << 16);
    arm->YCoord = target->YCoord + ARM_LIFT;
    arm->ZCoord = target->ZCoord + (offset_z << 16) + ARM_LIFT;
}

/* Per-frame update of the snake arm. The first extra word points to the variable that keeps the arm alive;
 * the arm follows its target while the second one is zero. */
void snake_arm_tick_battleObject_snakeArmTick_80E1566(BattleObject *arm) {
    arm->Flags &= ~OBJECT_FLAG_VISIBLE;
    if (arm_is_shown(arm)) {
        arm->Flags |= OBJECT_FLAG_VISIBLE;
    }
    if (battle_time_stop_flag() != 0) {
        return;
    }

    u32 *keep_alive = (u32 *)(uintptr_t)arm->ExtraWord60;
    if (check_battle_over().result == 0) {
        if (arm->ExtraWord64 == 0) {
            snake_arm_follow_target(arm);
        }
        update_object_panels(arm);
        if (check_current_panel(arm).resultX == 0) {
            arm->Flags &= ~OBJECT_FLAG_VISIBLE;
        }
        if (*keep_alive != 0) {
            advance_sprite_timestop((ObjectHeader *)arm, (ObjectHeader *)arm, arm, 0, 0, false, false);
            return;
        }
    }
    *keep_alive = 0;
    release_battle_object_memory(arm);
}

/* battleObject_snakeArmTick_80E1566(r5 = arm object) */
Next battleObject_snakeArmTick_80E1566(void) {
    snake_arm_tick_battleObject_snakeArmTick_80E1566(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndLinkTypeF_80E1620 ── */
enum {
    LINKED_OBJECT_SPAWN_INDEX_battle_spawnAndLinkTypeF_80E1620 = 0xF, /* which object the spawner creates */
    LINKED_OBJECT_HEADER_FLAG = 0x04                                  /* header flag set on the linked object */
};

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type-0xF object and link it to the owner object: the new object points back at the owner
 * and at the owner's link slot, the slot receives the new object, and the new object takes the
 * owner's alliance and facing. Nothing is linked if the spawn fails. */
LinkedSpawnResult spawn_linked_type_f(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 *link_slot) {
    SpawnedBattleObject spawn =
        spawn_type4(LINKED_OBJECT_SPAWN_INDEX_battle_spawnAndLinkTypeF_80E1620, x, y, z, params);
    LinkedSpawnResult result = {spawn.list_head_or_slot_map, spawn.neighbor_or_slot_mask, spawn.z_or_pool_end, 0};

    if (spawn.object == 0) {
        return result;
    }

    /* the spawner's result type holds the object address as u32 */
    BattleObject *linked = spawn.object;

    linked->RelatedObject1Ptr = owner;
    linked->ExtraWord60 = (uintptr_t)link_slot;
    *link_slot = (uintptr_t)linked;

    linked->AllianceAndDirectionFlip = owner->AllianceAndDirectionFlip;

    u8 header_flags = linked->Flags | OBJECT_FLAG_PAUSE_UPDATE;
    linked->Flags = header_flags;

    result.x_left = header_flags;
    result.y_left = LINKED_OBJECT_HEADER_FLAG;
    result.flags_value = header_flags;
    return result;
}

Next battle_spawnAndLinkTypeF_80E1620(void) {
    u32 owner = R5;
    LinkedSpawnResult res = spawn_linked_type_f(R1, R2, R3, R4, G(BattleObject, R5), G(u32, R7));
    R3 = res.z_left;
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── setWordAt8To8_80E1644 ── */
/*
 * setWordAt8To8_80E1644: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E1644-080E164A
 * THUMB, bn6f asm31.s:96799). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E1644_typed) */
static Next L_setWordAt8To8_80E1644(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080E1644: mov r1, #8 */
    r1 = 8;
    /* 080E1646: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
    /* 080E1648: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80E1644_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setWordAt8To8_80E1644);
    LR = return_address;
}

/*
 * setWordAt8To8_80E1644(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setWordAt8To8_80E1644(void) {
    sub_80E1644_typed(R0);
    return DONE;
}

/* ── ai_getTargetObjectPos ── */
/* ai_getTargetObjectPos: read the target object's x/y position bytes through
 * the battle object's AI data block. r5 = battle object -> returns r0 = byte
 * 0x12, r1 = byte 0x13 of its target object. */

/* r5 = battle object; returns target position as (x, y) */
void get_target_object_pos(BattleObject *battleObject, u32 *outX, u32 *outY) {
    AIData *aiData = battleObject->AIDataPtr;
    BattleObject *target = aiData->TargetObjectPtr;
    *outX = target->PanelX;
    *outY = target->PanelY;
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
u32 flag_ai_target(BattleObject *battleObject) {
    AIData *aiData = battleObject->AIDataPtr;
    BattleObject *target = aiData->TargetObjectPtr;

    target->ExtraWord64 = 1;
    target->CurAnim = 1;
    return (uintptr_t)target;
}

/* battle_flagAiTarget_80E1654(r5 = battle object) -> r1 = target object pointer */
Next battle_flagAiTarget_80E1654(void) {
    R1 = flag_ai_target(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearAIDataUnknown_80E1662 ── */
/* Clears two fields of the AI target object of a battle object.
 * Returns the target object pointer (the original leaves it in r1). */
u32 clear_ai_target_fields(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    BattleObject *target = ai_data->TargetObjectPtr;
    target->ExtraWord64 = 0;
    target->CurAnim = 0;
    return (uintptr_t)target;
}

/* battleObject_clearAIDataUnknown_80E1662(r5 = battle object) -> r0 = 0, r1 = target object */
Next battleObject_clearAIDataUnknown_80E1662(void) {
    R1 = clear_ai_target_fields(G(BattleObject, R5));
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── battle_ai_findEnemyTargets_80E1670 ── */
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);
MoveTargetResult compute_move_target_panel(u32 mode, BattleObject *object, BattleObject *object_addr,
                                           BattleObject **arg2, u32 passthrough_in);

enum {
    ENEMY_LIST_SIZE = 13,      /* room for the enemies and the null at the end */
    ENEMY_NAME_ID_MAX = 0x1C3, /* upper end of the name ID range that is collected */
    MOVE_TARGET_MODE_COUNT = 3 /* panel choices tried: own, one ahead, one behind */
};

/* Collect the opposing side's enemies, then try the panel choices until one of them has an enemy on it.
 * Returns that enemy, or NULL. */
BattleObject *find_enemy_targets(BattleObject *battle_obj) {
    BattleObject *enemies[ENEMY_LIST_SIZE];
    u32 enemy_count = collect_enemies_in_name_range(enemies, 0, ENEMY_NAME_ID_MAX, battle_obj->Alliance ^ 1);
    enemies[enemy_count] = NULL;

    for (u32 mode = 0; mode < MOVE_TARGET_MODE_COUNT; mode++) {
        BattleObject *related = battle_obj->RelatedObject1Ptr;
        BattleObject *target = compute_move_target_panel(mode, related, related, enemies, 0).iterateResult;
        if (target != NULL) {
            return target;
        }
    }
    return NULL;
}

/* battle_ai_findEnemyTargets_80E1670(r5 = battle object) -> r0 = the enemy, or 0 */
Next battle_ai_findEnemyTargets_80E1670(void) {
    R0 = (u32)(uintptr_t)find_enemy_targets(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_computeMoveTargetPanel_80E16CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *battle_aiIterateOverBattleObjectsByRow(u32 row_bits, BattleObject *object_addr, BattleObject **list_ptr);
/* generated wrapper: battle_aiIterateOverBattleObjectsByRow_80E1704 calls its typed function battle_aiIterateOverBattleObjectsByRow directly (C values, no guest registers) */
static inline BattleObject *call_battle_aiIterateOverBattleObjectsByRow_80E1704(u32 row_bits, BattleObject *object_addr,
                                                                                BattleObject **list_ptr) {
    return battle_aiIterateOverBattleObjectsByRow(row_bits, object_addr, list_ptr);
}

/* Requested side value meaning "stay on the object's own panel". */
enum { REQUEST_STAY_ON_OWN_PANEL = 2, ROW_SELECTOR_AHEAD = 6, ROW_SELECTOR_BEHIND = 1 };

/* Packed panel specifier built by the helper below and handed to the row
 * iterator: low byte / high byte encode the two halves of the move
 * target depending on the direction being computed. */

/* Work out which panel an object should move to and start the iteration over
 * the battle objects on that row.
 *   mode          : requested side; REQUEST_STAY_ON_OWN_PANEL means "stay on the object's own panel"
 *   object        : battle object whose panel/side fields are read
 *   object_addr   : guest address of the same object, passed on to the iterator
 *   arg2          : passed straight through to the iterator as its third argument
 *   passthrough_in: incoming value, returned untouched (the original saves and
 *                   pops it around the computation) */
MoveTargetResult compute_move_target_panel(u32 mode, BattleObject *object, BattleObject *object_addr,
                                           BattleObject **arg2, u32 passthrough_in) {
    u32 target;

    if (mode == REQUEST_STAY_ON_OWN_PANEL) {
        /* Stay on the object's panel: pack panel X into both bytes. */
        u32 panelX = object->PanelX;
        target = panelX | (panelX << 8);
    } else {
        /* Compare the requested side against the object's alliance, XORed
         * with its direction flip (a mirrored sprite fights for the other
         * side). */
        u32 side = object->Alliance ^ object->DirectionFlip;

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
    MoveTargetResult res =
        compute_move_target_panel(R0, G(BattleObject, R1), G(BattleObject, R1), G(BattleObject *, R2), R4);
    R0 = (u32)(uintptr_t)res.iterateResult;
    R4 = res.pass_through;
    R6 = r6In;
    R7 = r7In;
    RETURN_TO_CALLER();
}

/* ── battle_aiIterateOverBattleObjectsByRow_80E1704 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *pick_closest_panel_object(BattleObject *objA, BattleObject *objB_addr, BattleObject *ref_addr);
/* generated wrapper: battle_pickClosestPanelObject_80E1730 calls its typed function pick_closest_panel_object directly (C values, no guest registers) */
static inline BattleObject *call_battle_pickClosestPanelObject_80E1730(BattleObject *objA, BattleObject *objB_addr,
                                                                       BattleObject *ref_addr) {
    return pick_closest_panel_object(objA, objB_addr, ref_addr);
}

/* Find the battle object in a row whose PanelX is closest to the reference object.
 * row_bits encodes the range: byte 0 = lower PanelX bound, bits 8+ = upper PanelX bound.
 * list_ptr points to a NULL-terminated array of battle object pointers.
 * Returns the best object pointer, or NULL if no object in the list falls in range. */
BattleObject *battle_aiIterateOverBattleObjectsByRow(u32 row_bits, BattleObject *ref_obj, BattleObject **list_ptr) {
    BattleObject **entry = list_ptr;
    BattleObject *best = NULL;
    BattleObject *obj;

    s32 min_panel_x = row_bits & 0xFF;
    s32 max_panel_x = row_bits >> 8;

    while ((obj = *entry) != NULL) {
        if (obj->PanelX >= min_panel_x && obj->PanelX <= max_panel_x) {
            if (best == NULL) {
                best = obj;
            } else {
                best = call_battle_pickClosestPanelObject_80E1730(best, obj, ref_obj);
            }
        }
        entry++;
    }

    return best;
}

/* battle_aiIterateOverBattleObjectsByRow_80E1704(r4 = row_bits, r6, r7 = list_ptr) -> r0 */
Next battle_aiIterateOverBattleObjectsByRow_80E1704(void) {
    R0 = (u32)(uintptr_t)battle_aiIterateOverBattleObjectsByRow(R4, G(BattleObject, R6), G(BattleObject *, R7));
    RETURN_TO_CALLER();
}

/* ── battle_pickClosestPanelObject_80E1730 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *closer_object_to_ref(BattleObject *object_a, BattleObject *object_b, BattleObject *reference_addr);
/* generated wrapper: battle_pickCloserColumnObject_80E175C calls its typed function closer_object_to_ref directly (C values, no guest registers) */
static inline BattleObject *call_sub_80E175C(BattleObject *object_a, BattleObject *object_b,
                                             BattleObject *reference_addr) {
    return closer_object_to_ref(object_a, object_b, reference_addr);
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
BattleObject *pick_closest_panel_object(BattleObject *objA, BattleObject *objB, BattleObject *ref) {
    u32 refY = ref->PanelY;
    u32 aY = objA->PanelY; /* same PanelY field as above */
    u32 bY = objB->PanelY;

    if (refY == aY) {
        if (refY == bY) { /* row matches both: tie-break */
            return call_sub_80E175C(objB, objA, ref);
        }
        return objA; /* row matches only candidate A */
    }
    if (refY == bY) {
        return objB; /* row matches only candidate B */
    }

    return call_sub_80E175C(objB, objA, ref); /* matches neither */
}

/* battle_pickClosestPanelObject_80E1730(r0 = candidate A, r3 = candidate B,
 * r6 = reference object) -> r0 = chosen object; r4/r6/r7 preserved. */
Next battle_pickClosestPanelObject_80E1730(void) {
    R0 = (u32)(uintptr_t)pick_closest_panel_object(G(BattleObject, R0), G(BattleObject, R3), G(BattleObject, R6));
    RETURN_TO_CALLER();
}

/* ── battle_pickCloserColumnObject_80E175C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *pick_closer_row_object(BattleObject *objA_addr, BattleObject *objB_addr, BattleObject *reference_addr);
/* generated wrapper: battle_pickCloserRowObject calls its typed function pick_closer_row_object directly (C values, no guest registers) */
static inline BattleObject *call_battle_pickCloserRowObject(BattleObject *objA_addr, BattleObject *objB_addr,
                                                            BattleObject *reference_addr) {
    return pick_closer_row_object(objA_addr, objB_addr, reference_addr);
}

/* call_battle_pickCloserRowObject(a, b, reference) is generated by the tool
 * from battle_pickCloserRowObject, so it is not defined here. */

/* Panel column of a battle object (its PanelX byte). */
static s32 object_panel_x(BattleObject *object) {
    return object->PanelX;
}

static s32 abs_s32_battle_pickCloserColumnObject_80E175C(s32 value) {
    if (value < 0) {
        return -value;
    }
    return value;
}

/* Of two battle objects, returns the one whose panel column is closer to the
 * reference object. If both are equally close, the reference's facing decides
 * which one wins. If both share a column, the row picker decides. */
BattleObject *closer_object_to_ref(BattleObject *object_a, BattleObject *object_b, BattleObject *reference) {
    s32 reference_x = object_panel_x(reference);
    s32 a_x = object_panel_x(object_a);
    s32 b_x = object_panel_x(object_b);

    s32 dist_a = abs_s32_battle_pickCloserColumnObject_80E175C(a_x - reference_x);
    s32 dist_b = abs_s32_battle_pickCloserColumnObject_80E175C(b_x - reference_x);

    if (dist_a < dist_b) {
        return object_a;
    }
    if (dist_a > dist_b) {
        return object_b;
    }

    /* Equal distance and same column: let the row picker decide. */
    if (a_x == b_x) {
        return call_battle_pickCloserRowObject(object_a, object_b, reference);
    }

    /* Equal distance, different columns: the reference's Alliance and
     * DirectionFlip, XORed together, flip which side wins. */
    bool a_is_right = a_x > b_x;
    bool reference_flipped = (reference->Alliance ^ reference->DirectionFlip) != 0;
    if (reference_flipped) {
        return a_is_right ? object_b : object_a;
    }
    return a_is_right ? object_a : object_b;
}

/* battle_pickCloserColumnObject_80E175C(a, b, reference) -> the closer object.
 * The original's pop restores the saved registers, so only the result is written. */
Next battle_pickCloserColumnObject_80E175C(void) {
    R0 = (u32)(uintptr_t)closer_object_to_ref(G(BattleObject, R0), G(BattleObject, R1), G(BattleObject, R2));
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
BattleObject *pick_closer_row_object(BattleObject *objA, BattleObject *objB, BattleObject *reference) {
    s32 refRow = reference->PanelY;
    s32 aRow = objA->PanelY;
    s32 bRow = objB->PanelY;

    s32 distA = abs_s32(aRow - refRow);
    s32 distB = abs_s32(bRow - refRow);

    if (distA < distB) {
        return objA;
    }
    if (distA > distB) {
        return objB;
    }

    /* Tie: prefer objB only when the reference is above objA's row. */
    if (refRow < aRow) {
        return objB;
    }
    return objA;
}

/* battle_pickCloserRowObject(r0 = objA, r1 = objB, r2 = reference) -> r0 */
Next battle_pickCloserRowObject(void) {
    R0 = (u32)(uintptr_t)pick_closer_row_object(G(BattleObject, R0), G(BattleObject, R1), G(BattleObject, R2));
    RETURN_TO_CALLER();
}

/* ── t4_0x10_80E17E8 ── */
/* the handlers of off_80E17FC (typed functions, called directly) */
void object_timefreeze_begin(BattleObject *obj);
void dispatch_object_action(BattleObject *object, u32 spawn_arg2, u32 spawn_arg3, u32 shared_arg, u32 phase_value_b,
                            u32 phase_value_c, u32 *object_after);
u32 end_time_freeze(BattleObject *obj);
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

static u32 update_t4_0x10_80E17E8(BattleObject *objectPtr, u32 spawn_arg2, u32 spawn_arg3, u32 shared_arg,
                                  u32 phase_value_b, u32 phase_value_c) {
    u32 state = objectPtr->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(objectPtr);
        return (uintptr_t)objectPtr;
    case CUR_STATE_UPDATE: {
        u32 object_after = (uintptr_t)objectPtr;
        dispatch_object_action(objectPtr, spawn_arg2, spawn_arg3, shared_arg, phase_value_b, phase_value_c,
                               &object_after);
        return object_after;
    }
    case CUR_STATE_DESTROY:
        return end_time_freeze(objectPtr);
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4903b500) */
        return (uintptr_t)objectPtr;
    }
}

Next t4_0x10_80E17E8(void) {
    R5 = update_t4_0x10_80E17E8(G(BattleObject, R5), R2, R3, R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAction_80E1808 ── */
/* Battle-object action dispatch: the object's CurAction picks one of five
 * handlers (dim screen, per-phase dispatch, snake arm step, the dim-battle
 * phase handler, undim screen). */

void update_dim_screen(BattleObject *obj);
void dispatch_object_phase_battleObject_dispatchPhaseHandler_800BDB2(BattleObject *object, u32 caller_value_a,
                                                                     u32 caller_value_b, u32 caller_value_c);
void snake_arm_step(BattleObject *obj);
void run_object_phase_handler_battleObject_runPhaseHandler_80E1830(BattleObject *object, u32 spawn_arg2, u32 spawn_arg3,
                                                                   u32 spawn_arg4);
u32 undim_battle_object(BattleObject *object);

/* CurAction is a byte offset into the handler table. */
enum {
    ACTION_DIM_SCREEN = 0,
    ACTION_DISPATCH_PHASE = 4,
    ACTION_SNAKE_ARM = 8,
    ACTION_DIM_BATTLE = 12,
    ACTION_UNDIM_SCREEN = 16
};

/* Run the handler for the object's current action. The values after the object
 * are handed through to the phase handlers. Only the undim handler gives back
 * an object address, which is stored in *object_after. */
void dispatch_object_action(BattleObject *object, u32 spawn_arg2, u32 spawn_arg3, u32 shared_arg, u32 phase_value_b,
                            u32 phase_value_c, u32 *object_after) {
    switch (object->CurAction) {
    case ACTION_DIM_SCREEN:
        update_dim_screen(object);
        break;
    case ACTION_DISPATCH_PHASE:
        dispatch_object_phase_battleObject_dispatchPhaseHandler_800BDB2(object, shared_arg, phase_value_b,
                                                                        phase_value_c);
        break;
    case ACTION_SNAKE_ARM:
        snake_arm_step(object);
        break;
    case ACTION_DIM_BATTLE:
        run_object_phase_handler_battleObject_runPhaseHandler_80E1830(object, spawn_arg2, spawn_arg3, shared_arg);
        break;
    case ACTION_UNDIM_SCREEN:
        *object_after = undim_battle_object(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

Next battleObject_dispatchAction_80E1808(void) {
    dispatch_object_action(G(BattleObject, R5), R2, R3, R4, R6, R7, &R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runPhaseHandler_80E1830 ── */
/* Battle-object phase dispatcher.
 *
 * The object's CurPhase byte is a byte offset into a table of four per-phase
 * handlers. The selected handler runs and returns straight back to the
 * dispatcher's caller. */

void tick_battle_object_phase_battleObject_waitThirtyFramesToPhase4_80E1854(BattleObject *obj, u32 spawn_arg2,
                                                                            u32 spawn_arg3, u32 spawn_arg4);
void timefreeze_run_phase(BattleObject *obj);
void battle_object_tick_phase_timer(BattleObject *obj);
void tick_battle_object_phase_sub_80E18F8(BattleObject *obj, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4);

/* CurPhase values, one per handler */
enum {
    PHASE_WAIT_THEN_PHASE_4 = 0,
    PHASE_TIMEFREEZE = 4,
    PHASE_WAIT_THEN_PHASE_C = 8,
    PHASE_COUNTDOWN_battleObject_runPhaseHandler_80E1830 = 0xC
};

/* Run the phase handler selected by the object's CurPhase byte. The spawn
 * arguments are handed on to the handlers that take them. */
void run_object_phase_handler_battleObject_runPhaseHandler_80E1830(BattleObject *object, u32 spawn_arg2, u32 spawn_arg3,
                                                                   u32 spawn_arg4) {
    switch (object->CurPhase) {
    case PHASE_WAIT_THEN_PHASE_4:
        tick_battle_object_phase_battleObject_waitThirtyFramesToPhase4_80E1854(object, spawn_arg2, spawn_arg3,
                                                                               spawn_arg4);
        break;
    case PHASE_TIMEFREEZE:
        timefreeze_run_phase(object);
        break;
    case PHASE_WAIT_THEN_PHASE_C:
        battle_object_tick_phase_timer(object);
        break;
    case PHASE_COUNTDOWN_battleObject_runPhaseHandler_80E1830:
        tick_battle_object_phase_sub_80E18F8(object, spawn_arg2, spawn_arg3, spawn_arg4);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

Next battleObject_runPhaseHandler_80E1830(void) {
    run_object_phase_handler_battleObject_runPhaseHandler_80E1830(G(BattleObject, R5), R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battleObject_waitThirtyFramesToPhase4_80E1854 ── */
void spawn_linked_object_type2d(BattleObject *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

enum {
    EFFECT_TIMER_NO_SPAWN = 0x17 /* WobbleOrEffectTimer value for which no linked object is spawned */
};

/* Battle object phase tick. On the first frame of a phase (PhaseInitialized == 0),
 * set the phase timer to 30 and mark the phase initialized. Unless the wobble/effect
 * timer holds the no-spawn value, also spawn a linked object for the related object.
 * Then count the timer down; when it runs out, move the phase to 4. */
void tick_battle_object_phase_battleObject_waitThirtyFramesToPhase4_80E1854(BattleObject *obj, u32 spawn_arg2,
                                                                            u32 spawn_arg3, u32 spawn_arg4) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        if (obj->WobbleOrEffectTimer != EFFECT_TIMER_NO_SPAWN) {
            spawn_linked_object_type2d(obj->RelatedObject1Ptr, 1, spawn_arg2, spawn_arg3, spawn_arg4);
        }
    }

    if (obj->Timer-- == 0) { /* the countdown went below zero: the phase is over */
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    }
}

/* battleObject_waitThirtyFramesToPhase4_80E1854: r5 = object (unchanged); r2, r3, r4 are forwarded to the spawn call. */
Next battleObject_waitThirtyFramesToPhase4_80E1854(void) {
    tick_battle_object_phase_battleObject_waitThirtyFramesToPhase4_80E1854(G(BattleObject, R5), R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── timefreezeObjectRunFunction_80E1880 ── */
void spawn_and_link_object_sub_80C0DD8(u32 panel_x, u32 panel_y, u32 y, u32 z, u32 params, BattleObject *source,
                                       u32 damage, u8 *active_flag);
u32 spawn_child_on_panel(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage,
                         u8 *spawnedFlag);
BattleObject *spawn_type7_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                 u32 damage, CollisionData *collision);
BattleObject *spawn_kind8_attached(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent,
                                   u32 damage, CollisionData *collision);
BattleObject *spawn_child_object_sub_80BA1B0(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                             BattleObject *parent, u32 damage, CollisionData *collision);
BattleObject *spawn_child_object_15(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent,
                                    u32 damage, CollisionData *collision);
BattleObject *spawn_child_hitbox(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                 u32 damage, CollisionData *collisionData);
BattleObject *spawn_type9_with_props(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                     BattleObject *parent, u32 damage, CollisionData *collision);
BattleObject *spawn_type10_linked(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                  u32 damage, CollisionData *collisionData);
BattleObject *spawn_panel_object_sub_80B9F0E(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                             BattleObject *parent, u32 damage, u8 *extraVars);
BattleObject *setup_spawned_type17_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *owner,
                                          u32 damage, CollisionData *collision);
BattleObject *spawn_child_object_sub_80BC0DA(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *parent, u32 damage, CollisionData *collisionData);
BattleObject *spawn_type6_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 params, BattleObject *parent,
                                 u32 damage, CollisionData *collision);
void spawn_attached_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage,
                           CollisionData *spawnedFlagPtr);
Type14Spawn spawn_type14_object(u32 panelX, u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 damage,
                                u8 *collisionData);
BattleObject *spawn_object_f(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage,
                             CollisionData *collision);
BattleObject *spawn_child_object_sub_80BAE16(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params,
                                             BattleObject *parent, u32 damage, CollisionData *collision);
BattleObject *spawn_linked_object_sub_80B84EC(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                              BattleObject *parent, u32 damage, u8 *spawnedFlag);
PanelChildSpawn_80BD9A2 spawn_child_on_panel_80BD9A2(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                                     BattleObject *parent, u32 damage, u8 *linkedFlag);
SpawnType21Result spawn_type1_object_21(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                        u32 damage, u8 *spawnedFlag);
SpawnType23Result spawn_type23_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                      u32 damage, u8 *extraVars);
SpawnedPanelObjectResult spawn_and_init_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                               BattleObject *source, u32 damage_word, u8 *caller_table);
ChildSpawnResult_battle_spawnChildObjectAtPanel spawn_child_object_at_panel(u32 panelX, u32 panelY, u32 element, u32 z,
                                                                            u32 params, BattleObject *parent,
                                                                            u32 damage, u8 *spawnedFlagPtr);
BattleObject *spawn_type1_object_24(u32 panelX, u32 panelY, u32 element, u32 z, u32 spawnParams, BattleObject *parent,
                                    u32 damage, u8 *extraVars);
BattleObject *spawn_bass_chip_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, const BattleObject *parent,
                                     u32 damage, u8 *activeFlag);
BattleObject *spawn_type1_object_50(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage, u8 *spawnedFlag);
BattleObject *spawn_child_object_sub_80C2F96(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                             BattleObject *parent, u32 damage, u8 *spawnedFlag);

enum {
    TIMEFREEZE_STATE_OFFSET = 0x18, /* the block of the time-freeze object that its routine fills */
    TIMEFREEZE_NEXT_PHASE = 8,
    FIRST_REPEATABLE_CHIP = 0xDD, /* chips 0xDD to 0x118 are kept for a later copy */
    LAST_REPEATABLE_CHIP = 0x118
};

/* Indexes into off_802CD5C (the ROM words, in order: sub_80C0DD8, battleObject_spawnChildOnPanel_80C2A4C, spawnType7BattleObject, object_spawnKind8Attached, battleObject_spawnChildOnPanel_80BA1B0, battleObject_spawnChildObject15OnPanel_80BB7F6, battleObject_spawnChildHitbox_80BBAC6, object_spawnType9WithProps, object_spawnType10Linked, sub_80B9F0E, battle_setupSpawnedType17Object, battleObject_spawnChildOnPanel_80BC0DA, battle_spawnType6Object, battleObject_spawnAttachedObject_80B9B6E, battle_spawnType14Object, spawn_battleObjectF, battleObject_spawnChildOnPanel_80BAE16, battleObject_spawnLinkedType1Child_80B84EC, none, none, battleObject_spawnChildOnPanel_80BD9A2, battleObject_spawnChildOnPanel_80BE3E8, battle_spawnType23ObjectWithProps, object_spawnType4Obj8CAtPanel_80EA11C, battle_spawnChildObjectAtPanel, spawnType1Object_0x24_80BF6AE, spawnBassChipObject_80C3B30, battleObject_spawnType1Child50_80C3E98, battleObject_spawnType1Obj3DOnPanel_80C2F96) */
enum {
    TIMEFREEZE_ROUTINE_80C0DD8 = 0x0,
    TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL = 0x1,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE7_BATTLE_OBJECT = 0x2,
    TIMEFREEZE_ROUTINE_SPAWN_KIND8_ATTACHED = 0x3,
    TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BA1B0 = 0x4,
    TIMEFREEZE_ROUTINE_SPAWN_CHILD_OBJECT15_ON_PANEL = 0x5,
    TIMEFREEZE_ROUTINE_SPAWN_CHILD_HITBOX = 0x6,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE9_WITH_PROPS = 0x7,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE10_LINKED = 0x8,
    TIMEFREEZE_ROUTINE_80B9F0E = 0x9,
    TIMEFREEZE_ROUTINE_SETUP_SPAWNED_TYPE17_OBJECT = 0xA,
    TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BC0DA = 0xB,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE6_OBJECT = 0xC,
    TIMEFREEZE_ROUTINE_SPAWN_ATTACHED_OBJECT = 0xD,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE14_OBJECT = 0xE,
    TIMEFREEZE_ROUTINE_SPAWN_BATTLE_OBJECT_F = 0xF,
    TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BAE16 = 0x10,
    TIMEFREEZE_ROUTINE_SPAWN_LINKED_TYPE1_CHILD = 0x11,
    TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BD9A2 = 0x14,
    TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BE3E8 = 0x15,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE23_OBJECT_WITH_PROPS = 0x16,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE4_OBJ8_C_AT_PANEL = 0x17,
    TIMEFREEZE_ROUTINE_SPAWN_CHILD_OBJECT_AT_PANEL = 0x18,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE1_OBJECT_0X24 = 0x19,
    TIMEFREEZE_ROUTINE_SPAWN_BASS_CHIP_OBJECT = 0x1A,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE1_CHILD50 = 0x1B,
    TIMEFREEZE_ROUTINE_SPAWN_TYPE1_OBJ3_D_ON_PANEL = 0x1C
};

/* Spawn the object of a time-freeze chip for the object that used it, by the chip's routine number (off_802CD5C). */
static void spawn_timefreeze_object(BattleObject *object) {
    u32 routine = object->WobbleOrEffectTimer;
    BattleObject *source = object->RelatedObject1Ptr;
    u32 x = object->PanelX;
    u32 y = object->PanelY;
    u32 element = object->Element;
    u32 z = off_802CD5C[routine]; /* the original leaves the routine's address as the height */
    u32 params = object->Params;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler + object->Z16Save;
    u8 *state = (u8 *)object + TIMEFREEZE_STATE_OFFSET;
    switch (routine) {
    case TIMEFREEZE_ROUTINE_80C0DD8:
        spawn_and_link_object_sub_80C0DD8(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL:
        spawn_child_on_panel(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE7_BATTLE_OBJECT:
        spawn_type7_object(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_KIND8_ATTACHED:
        spawn_kind8_attached(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BA1B0:
        spawn_child_object_sub_80BA1B0(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_CHILD_OBJECT15_ON_PANEL:
        spawn_child_object_15(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_CHILD_HITBOX:
        spawn_child_hitbox(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE9_WITH_PROPS:
        spawn_type9_with_props(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE10_LINKED:
        spawn_type10_linked(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_80B9F0E:
        spawn_panel_object_sub_80B9F0E(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SETUP_SPAWNED_TYPE17_OBJECT:
        setup_spawned_type17_object(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BC0DA:
        spawn_child_object_sub_80BC0DA(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE6_OBJECT:
        spawn_type6_object(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_ATTACHED_OBJECT:
        spawn_attached_object(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE14_OBJECT:
        spawn_type14_object(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_BATTLE_OBJECT_F:
        spawn_object_f(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BAE16:
        spawn_child_object_sub_80BAE16(x, y, element, z, params, source, damage, (CollisionData *)state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_LINKED_TYPE1_CHILD:
        spawn_linked_object_sub_80B84EC(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BD9A2:
        spawn_child_on_panel_80BD9A2(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_CHILD_ON_PANEL_80BE3E8:
        spawn_type1_object_21(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE23_OBJECT_WITH_PROPS:
        spawn_type23_object(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE4_OBJ8_C_AT_PANEL:
        spawn_and_init_object(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_CHILD_OBJECT_AT_PANEL:
        spawn_child_object_at_panel(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE1_OBJECT_0X24:
        spawn_type1_object_24(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_BASS_CHIP_OBJECT:
        spawn_bass_chip_object(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE1_CHILD50:
        spawn_type1_object_50(x, y, element, z, params, source, damage, state);
        break;
    case TIMEFREEZE_ROUTINE_SPAWN_TYPE1_OBJ3_D_ON_PANEL:
        spawn_child_object_sub_80C2F96(x, y, element, z, params, source, damage, state);
        break;
    default:
        break; /* no routine */
    }
}

/* Keep what a repeatable chip was used with. */
static void keep_timefreeze_chip(const BattleObject *object) {
    byte_203C960 = object->WobbleOrEffectTimer;
    byte_203C961 = object->Element;
    word_203C962 = object->Z16Save;
    dword_203C964 = object->DamageAndStaminaDamageCounterDisabler;
    byte_203C968 = object->Params;
}

/* The phase of a time-freeze object that runs its chip: spawn the chip's object once, then wait until it is done. */
void timefreeze_run_phase(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        spawn_timefreeze_object(object);
        if (object->ChipID >= FIRST_REPEATABLE_CHIP && object->ChipID <= LAST_REPEATABLE_CHIP) {
            keep_timefreeze_chip(object);
        }
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }
    if (object->PreventAnim == 0) {
        object->CurPhaseAndPhaseInitialized = TIMEFREEZE_NEXT_PHASE;
    }
}

Next timefreezeObjectRunFunction_80E1880(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    timefreeze_run_phase(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80E18DA ── */
/* sub_80E18DA: 080E18DA-080E18F8 THUMB, bn6f asm31.s:94149
 *
 * Per-object phase timer. On the first tick of a phase, set the timer to 30
 * frames and mark the phase as initialized (4). Each tick counts the timer
 * down; when it goes below zero, advance the object to phase 0xC.
 */
void battle_object_tick_phase_timer(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* The timer is a 16-bit value; the countdown is signed, so it can go negative. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining < 0) {
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
    }
}

/* sub_80E18DA(r5 = battle object) -> nothing; flags and r0 are clobbered */
Next sub_80E18DA(void) {
    battle_object_tick_phase_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── runBattleObjectPhaseTimer_80E18F8 ── */
void spawn_linked_object_type2d(BattleObject *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

enum {
    EFFECT_TIMER_NO_PHASE = 0x17, /* wobble/effect timer value that skips the phase */
    PHASE_TIMER_FRAMES = 0x1E,
    ACTION_PHASE_END = 0x10
};

/* Ends the object's current action and resets its phase state. */
static void end_object_phase(BattleObject *obj) {
    obj->CurAction = ACTION_PHASE_END;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Battle object phase tick. Starts a phase on first entry, counts the timer
 * down, and ends the phase when it runs out. The spawn arguments are passed
 * through unchanged to the linked object spawn. */
void tick_battle_object_phase_sub_80E18F8(BattleObject *obj, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4) {
    /* First tick: start the phase unless the wobble/effect timer rules it out. */
    if (obj->PhaseInitialized == 0) {
        u32 effectTimer = obj->WobbleOrEffectTimer;
        if (effectTimer == 0 || effectTimer == EFFECT_TIMER_NO_PHASE) {
            end_object_phase(obj);
            return;
        }

        spawn_linked_object_type2d(obj->RelatedObject1Ptr, 0, spawnArg2, spawnArg3, spawnArg4);
        obj->Timer = PHASE_TIMER_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count the timer down; end the phase once it goes below zero. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining < 0) {
        end_object_phase(obj);
    }
}

/* runBattleObjectPhaseTimer_80E18F8(r2, r3, r4, r5 = object) -> r5 = object, unchanged */
Next runBattleObjectPhaseTimer_80E18F8(void) {
    tick_battle_object_phase_sub_80E18F8(G(BattleObject, R5), R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battle_placeObjectOnSourcePanel_80E192C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryFields read_table_entry(u32 index);
/* generated wrapper: getTable2036720EntryFields_802CE78 calls its typed function read_table_entry directly (C values, no guest registers) */
static inline u32 call_getTable2036720EntryFields_802CE78(u32 index) {
    return read_table_entry(index).hw_00;
}

u32 clear_impact_slot(u32 slotIndex, u32 r2);
/* generated wrapper: battle_clearImpactSlot calls its typed function clear_impact_slot directly (C values, no guest registers) */
static inline void call_battle_clearImpactSlot(u32 slotIndex) {
    clear_impact_slot(slotIndex, 0);
}

u32 record_offset_from_slot(u32 raw_slot);
/* generated wrapper: battle_baitSlotToByteOffset_80E199A calls its typed function record_offset_from_slot directly (C values, no guest registers) */
static inline u32 call_sub_80E199A(u32 raw_slot) {
    return record_offset_from_slot(raw_slot);
}

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
void spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(u32 panelX, u32 panelY);
SpawnRelatedResult_sub_80E37D2 spawn_related_object_sub_80E37D2(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                                u32 spawn_params, BattleObject *related, u32 damage,
                                                                u32 chip_id_word);

/* Battle object placement (battle_placeObjectOnSourcePanel_80E192C).
 * If the spawn Z is 0 and the opposing side's table entry is special, the panel-impact path runs.
 * Otherwise a new object is spawned and takes its panel, element and alliance state
 * from the arguments and the source object. */
#define TABLE_SPECIAL_PANEL 0xBD
#define IMPACT_CHIP_ID      0xBD
#define PLACED_OBJECT_TYPE  0x10
#define IMPACT_DAMAGE_BASE  0x001E0000u
#define PANEL_EFFECT_Z      0x00200000u /* height left over from the panel effect, reused by the impact object */

static u32 opposite_alliance(BattleObject *obj) {
    return obj->Alliance ^ 1;
}

/* Panel-impact path: show the effect on the source's panel, clear the opposing impact slot,
 * then spawn the impact object linked to the source at the panel effect's height. */
static SpawnRelatedResult_sub_80E37D2 impact_panel(u32 panelX, u32 panelY, u32 spawnParams, BattleObject *source,
                                                   u32 baitSlot) {
    spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(source->PanelX, source->PanelY);

    call_battle_clearImpactSlot(opposite_alliance(source));

    u32 impactDamage = call_sub_80E199A(baitSlot) + IMPACT_DAMAGE_BASE;
    return spawn_related_object_sub_80E37D2(panelX, panelY, 0, PANEL_EFFECT_Z, spawnParams, source, impactDamage,
                                            IMPACT_CHIP_ID);
}

/* Spawn path: the new object takes the panel position, element, damage and chip of the
 * arguments and the alliance of the source object. A failed spawn (null object) sets up nothing. */
static SpawnRelatedResult_sub_80E37D2 spawn_placed_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                          u32 spawnParams, BattleObject *source, u32 damage,
                                                          u32 chipIdWord) {
    SpawnedBattleObject spawned = spawn_type4(PLACED_OBJECT_TYPE, panelY, element, spawnZ, spawnParams);
    BattleObject *obj = spawned.object;

    if (obj != NULL) {
        obj->PanelX = panelX;
        obj->PanelY = panelY;
        obj->Element = element;
        obj->WobbleOrEffectTimer = obj->ZCoord;
        obj->RelatedObject1Ptr = source;
        obj->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
        obj->DamageAndStaminaDamageCounterDisabler = damage;
        obj->ChipIDAndZ16Save = chipIdWord;
    }

    SpawnRelatedResult_sub_80E37D2 out = {(uintptr_t)obj, element, source, damage};
    return out;
}

SpawnRelatedResult_sub_80E37D2 place_panel_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                  BattleObject *source, u32 damage, u32 chipIdWord) {
    if (spawnZ == 0) {
        u32 entry = call_getTable2036720EntryFields_802CE78(opposite_alliance(source));
        if (entry == TABLE_SPECIAL_PANEL) {
            return impact_panel(panelX, panelY, spawnParams, source, damage);
        }
    }
    return spawn_placed_object(panelX, panelY, element, spawnZ, spawnParams, source, damage, chipIdWord);
}

/* battle_placeObjectOnSourcePanel_80E192C(r0..r3, r4, r5, r6, r7) -> r0 r3 r5 r6 */
Next battle_placeObjectOnSourcePanel_80E192C(void) {
    u32 savedR4 = R4, sourceObject = R5;
    SpawnRelatedResult_sub_80E37D2 res = place_panel_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = res.object;
    R3 = res.element;
    R4 = savedR4;
    R5 = sourceObject;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── battle_baitSlotToByteOffset_80E199A ── */
enum {
    BAIT_SLOT_INDEX_MASK = 0x7FF,   /* low 11 bits: entry index */
    BAIT_SLOT_SECOND_HALF = 0x8000, /* bit 15: second half of the index range */
    BAIT_RECORD_SIZE = 3            /* bytes per record in the bait table */
};

/* Scales the low 11 bits of the raw bait slot value into a 3-byte record offset.
 * Bit 15 selects the second half of the index range, which doubles the index.
 * Returns entry_index * 3. */
u32 record_offset_from_slot(u32 raw_slot) {
    u32 entry_index = raw_slot & BAIT_SLOT_INDEX_MASK;
    if (raw_slot & BAIT_SLOT_SECOND_HALF) {
        entry_index <<= 1;
    }
    return entry_index * BAIT_RECORD_SIZE;
}

/* battle_baitSlotToByteOffset_80E199A(r0 = raw bait slot) -> r0. Clobbers nz, c, r1. */
Next battle_baitSlotToByteOffset_80E199A(void) {
    R0 = record_offset_from_slot(R0);
    RETURN_TO_CALLER();
}
