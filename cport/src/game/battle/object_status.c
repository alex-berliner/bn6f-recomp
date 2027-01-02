/*
 * battle/object_status.c
 * Poison, HP drains, hand bugs, closest enemy and other per-frame status of battle actors.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_resetCollisionState_80101C4 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

/* Clear a battle object's collision hit countdown, then clear its flag 4.
 * Returns the object's flags as clear_object_flags reports them. */
u32 reset_collision_and_get_flags(BattleObject *battleObject) {
    CollisionData *collisionData = battleObject->CollisionDataPtr;
    collisionData->HitCountdown = 0;
    return clear_object_flags(OBJ_CLEAR_FLAG_COLLISION_RESET, battleObject).flags;
}

void battle_resetCollisionState(BattleObject *battleObject) {
    reset_collision_and_get_flags(battleObject);
}

/* battle_resetCollisionState_80101C4(r5 = battle object) -> r2 (the object's flags) */
Next battle_resetCollisionState_80101C4(void) {
    R2 = reset_collision_and_get_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_object_setRelated2AnimByNaviStat2C_80101D4 ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

enum {
    NAVI_STAT_ANIM_FORM = 0x2C, /* NaviStats byte that decides whether the animation is set */
    ANIM_FORM_SINGLE = 0x0C,    /* matching form code outside the range */
    ANIM_FORM_RANGE_FIRST = 0x12,
    ANIM_FORM_RANGE_LAST = 0x16,
    ANIM_FORM_AFTER_RANGE = 0x18,        /* matching form code above the range */
    BATTLE_NAVI_STATS_TABLE = 0x0203CE00 /* address of the battle NaviStats, left over from the stat lookup */
};

/* Form codes that count as a match for this animation update. */
static bool form_matches_anim_group(s32 form) {
    if (form == ANIM_FORM_SINGLE) {
        return true;
    }
    if (form < ANIM_FORM_RANGE_FIRST) {
        return false;
    }
    if (form <= ANIM_FORM_RANGE_LAST) {
        return true;
    }
    return form == ANIM_FORM_AFTER_RANGE;
}

/* Set the current animation of the battle object's second related object to `anim` (and
 * its copy to "none") when the form stat of the object's side matches. Returns
 * BATTLE_OBJ_ANIM_NONE when the animation was set, otherwise the battle NaviStats
 * address that the stat lookup leaves behind. */
u32 set_anim_if_alliance_matches(u32 anim, BattleObject *battleObject) {
    s32 form = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_ANIM_FORM);

    if (!form_matches_anim_group(form)) {
        return BATTLE_NAVI_STATS_TABLE;
    }

    BattleObject *relatedObject = battleObject->RelatedObject2Ptr;
    relatedObject->CurAnim = anim;
    relatedObject->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    return BATTLE_OBJ_ANIM_NONE;
}

/* battle_object_setRelated2AnimByNaviStat2C_80101D4(r0 = anim, r5 = battle object) -> r1 */
Next battle_object_setRelated2AnimByNaviStat2C_80101D4(void) {
    R1 = set_anim_if_alliance_matches(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── getPetNaviStatus_80101F8 ── */
/* getPetNaviStatus_80101F8: the PET Navi id used for battle status.
 * A non-zero Navi id is returned as it is. With no Navi id, the result is 0 if event flag 0x163 is set.
 * Otherwise it is 0xD when the event byte at 0x200AD04 is non-zero, and 0 when it is not. */

enum {
    PET_NAVI_EVENT_HIGH = 1, /* event flag 0x163, passed as two bytes */
    PET_NAVI_EVENT_LOW = 0x63,
    PET_NAVI_FALLBACK = 0xD
};

CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 read_event_byte_200AD04(void);

/* lookup_key is returned unchanged when the PET already has a Navi selected. */
PetNaviStatus look_up_pet_navi_status(u32 lookup_key) {
    CurPETNaviInfo current = read_cur_pet_navi();
    PetNaviStatus status = {current.navi, lookup_key, current.game_state};
    if (status.navi != 0) {
        return status;
    }

    EventFlagByte flag = story_flag_test_from_immediate(PET_NAVI_EVENT_HIGH, PET_NAVI_EVENT_LOW);
    status.lookup_key = flag.mask;
    status.lookup_address = flag.address;
    if ((flag.value & flag.mask) != 0) {
        return status;
    }

    u32 event_byte = read_event_byte_200AD04();
    status.lookup_key = A_word_200AD04;
    if (event_byte != 0) {
        status.navi = PET_NAVI_FALLBACK;
    }
    return status;
}

Next getPetNaviStatus_80101F8(void) {
    PetNaviStatus status = look_up_pet_navi_status(R1);
    R0 = status.navi;
    RETURN_TO_CALLER();
}

/* ── battle_tickAiSelfDrain_8010230 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);

enum {
    NAVI_STATS_SELF_DRAIN_INTERVAL = 0x18, /* NaviStats byte that selects the self-drain interval */
    SELF_DRAIN_DAMAGE = 1
};

/* Per-tick self-drain for an AI-controlled object. Skipped during time stop or pause,
 * and once HP is 1 or less. Each alliance has a threshold (0 = no self-drain). The
 * counter ticks up each frame. Once it reaches the threshold, the object takes 1 damage
 * and the counter resets. With no threshold the counter is just cleared. */
void battle_tickAiSelfDrain(BattleObject *battleObject) {
    if (!call_battle_isTimeStop()) {
        return;
    }
    if (!call_battle_isPaused()) {
        return;
    }

    AIData *aiData = battleObject->AIDataPtr;
    s32 hp = battleObject->HP;
    if (hp <= 1) {
        return;
    }

    /* Per-alliance threshold, looked up in the byte table with the side's navi stat. */
    u8 intervalIndex = get_alliance_navi_stats_byte(battleObject, NAVI_STATS_SELF_DRAIN_INTERVAL);
    u8 threshold = byte_80102A4[intervalIndex];

    if (threshold != 0) {
        s32 ticks = aiData->PoisonTickCounter + 1;
        aiData->PoisonTickCounter = ticks;
        if (ticks < threshold) {
            return;
        }

        /* Threshold reached: drain HP. */
        subtract_object_hp(battleObject, SELF_DRAIN_DAMAGE);
    }

    aiData->PoisonTickCounter = 0;
}

/* battle_tickAiSelfDrain_8010230: drain HP from the given battle object when its interval is up. */
Next battle_tickAiSelfDrain_8010230(void) {
    battle_tickAiSelfDrain(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_processPoisonTick_801026A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battleObject_processPoisonTick_801026A(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battleObject_processPoisonTick_801026A(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);
/* generated wrapper: object_subtractHP calls its typed function subtract_object_hp directly (C values, no guest registers) */
static inline void call_object_subtractHP_battleObject_processPoisonTick_801026A(u32 damage, BattleObject *object) {
    subtract_object_hp(object, damage);
}

/* Poison damage for one battle object: every N frames it loses 1 HP, where N comes from
 * byte_80102A4 (indexed by AIData.CounterHitChain; 0 means no poison).
 * Nothing happens during time stop or pause, or once HP is down to 1. */
void process_poison_tick(BattleObject *object) {
    AIData *ai;
    u32 interval, ticks;

    if (!call_battle_isTimeStop_battleObject_processPoisonTick_801026A()) {
        return;
    }
    if (!call_battle_isPaused_battleObject_processPoisonTick_801026A()) {
        return;
    }

    ai = object->AIDataPtr;
    if (object->HP <= 1) {
        return; /* poison never deletes the object */
    }

    interval = byte_80102A4[ai->HPDrainLevel];
    if (interval != 0) {
        /* The stored counter is a byte; the comparison uses the unwrapped sum. */
        ticks = ai->PoisonTickCounter + 1;
        ai->PoisonTickCounter = ticks;
        if (ticks < interval) {
            return;
        }
        call_object_subtractHP_battleObject_processPoisonTick_801026A(1, object);
    }

    /* Restart the count after a damage tick, or while not poisoned. */
    ai->PoisonTickCounter = 0;
}

/* battleObject_processPoisonTick_801026A(r5 = battle object) */
Next battleObject_processPoisonTick_801026A(void) {
    process_poison_tick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── handleCustHPBug_80102AC ── */
BattleByteResult get_battle_byte_at_14(u32 index);
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
FindPlayerResult find_player_actor(u32 alliance);
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);

enum {
    BATTLE_BYTE_BASE = 0x14,       /* battle state offset of the per-side bytes */
    CUST_HP_BUG_STATE_MASK = 5,    /* bits of that byte under which the bug is active */
    PLAYER_SEARCH_LEFTOVER = 0x10, /* second value of the player search, before it runs */
    HP_DRAIN = 1,                  /* HP lost each time the interval is reached */
    MIN_DRAINABLE_HP = 1           /* the drain only happens above this HP */
};

typedef struct {
    u32 value;          /* last value examined: state byte, bug level, HP or 0 */
    u32 state_or_turns; /* battle state byte address, or the new turn count */
    bool carry;
    bool overflow;
    bool keep_flags; /* carry and overflow stay as the last call left them */
} CustHPBugResult;

/* Custom HP Bug: every N turns (N from the bug level, 0 = no bug) the navi
 * loses 1 HP, as long as it has more than 1 HP left.
 * detail receives the second value left for the caller: mask, table address,
 * player search leftover or HP after the drain. */
static CustHPBugResult handle_cust_hp_bug(u32 alliance, u32 *detail) {
    CustHPBugResult res = {0};

    BattleByteResult state_byte = get_battle_byte_at_14(alliance);
    res.state_or_turns = (uintptr_t)state_byte.state_ptr;

    if ((state_byte.value & CUST_HP_BUG_STATE_MASK) == 0) {
        u32 byte_offset = alliance + BATTLE_BYTE_BASE;
        res.value = state_byte.value;
        *detail = CUST_HP_BUG_STATE_MASK;
        /* carry and overflow of the byte's offset addition */
        res.carry = byte_offset < alliance;
        res.overflow = ((~(alliance ^ BATTLE_BYTE_BASE) & (alliance ^ byte_offset)) >> 31) != 0;
        return res;
    }

    u32 bug_level = get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offsetof(NaviStats, CustHPBug));
    u32 turn_interval = byte_80102F8[bug_level];
    if (turn_interval == 0) {
        res.value = bug_level;
        *detail = A_byte_80102F8;
        res.keep_flags = true;
        return res;
    }

    /* The search may replace this with a value of its own. */
    *detail = PLAYER_SEARCH_LEFTOVER;
    BattleObject *player = find_player_actor(alliance).actor;
    if (player == NULL) {
        return res;
    }

    AIData *ai_data = player->AIDataPtr;
    u32 hp = player->HP;
    if (hp <= MIN_DRAINABLE_HP) {
        res.value = hp;
        res.carry = hp >= MIN_DRAINABLE_HP;
        return res;
    }

    u32 turns = ai_data->SelfDestructTurnCounter + 1;
    ai_data->SelfDestructTurnCounter = turns;
    res.state_or_turns = turns;
    if (turns < turn_interval) {
        res.value = hp;
        res.carry = turns >= turn_interval;
        res.overflow = (((turns ^ turn_interval) & (turns ^ (turns - turn_interval))) >> 31) != 0;
        return res;
    }

    /* Interval reached: drain 1 HP and restart the turn count. */
    HPSubtractResult drained = subtract_object_hp(player, HP_DRAIN);
    ai_data->SelfDestructTurnCounter = 0;
    u32 old_hp = drained.old_hp;
    *detail = drained.new_hp;
    res.carry = old_hp >= HP_DRAIN;
    res.overflow = (((old_hp ^ HP_DRAIN) & (old_hp ^ (old_hp - HP_DRAIN))) >> 31) != 0;
    return res;
}

/* handleCustHPBug_80102AC(r0 = alliance) -> r0, r1, r3, flags; r4-r6 preserved */
Next handleCustHPBug_80102AC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    CustHPBugResult res = handle_cust_hp_bug(R0, &R1);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    R0 = res.value, R3 = res.state_or_turns;
    cpu.c = res.carry | (res.keep_flags & CARRY_FLAG());
    cpu.v = res.overflow | (res.keep_flags & OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_testActorAiFlags ── */
/*
 * battle_testActorAiFlags: ANDs a mask with the AI flags of the battle actor at the given index of the
 * alive-actors list, returning the masked flags.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08010300-08010312 THUMB, bn6f asm00_2.s:3448). Contract: inputs r0 r1 r10 lr; outputs c v r0 r1 r2.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_testActorAiFlags_typed) */
static Next L_battle_testActorAiFlags(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r10 = R10, lr = LR, c = cpu.c, v = cpu.v;
    /* 08010300: mov r2, r10 */
    r2 = r10;
    /* 08010302: ldr r2, [r2,#oToolkit_BattleStatePtr] */
    r2 = LD32(r2 + oToolkit_BattleStatePtr);
    /* 08010304: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 08010306: add r1, #oBattleState_AliveBattleActors */
    r1 = ADDS(r1, oBattleState_AliveBattleActors);
    /* 08010308: ldr r1, [r2,r1] */
    r1 = LD32(r2 + r1);
    /* 0801030A: ldr r1, [r1,#oBattleObject_AIDataPtr] */
    r1 = LD32(r1 + oBattleObject_AIDataPtr);
    /* 0801030C: ldr r1, [r1,#oAIData_Flags] */
    r1 = LD32(r1 + oAIData_Flags);
    /* 0801030E: and r0, r1 */
    r0 = r0 & r1;
    /* 08010310: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_testActorAiFlags_typed(u32 flag_mask, u32 index) {
    R0 = flag_mask;
    R1 = index;
    u32 return_address = LR;
    run(L_battle_testActorAiFlags);
    LR = return_address;
    return R0;
}

/*
 * battle_testActorAiFlags(r0 = flag_mask, r1 = index) -> r0. The other results its contract lists (c v r1 r2)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_testActorAiFlags(void) {
    R0 = battle_testActorAiFlags_typed(R0, R1);
    return DONE;
}

/* ── SetAIDataUnk0x48Flag ── */
/* SetAIDataUnk0x48Flag: ORs r0 into the flags word of the battle object's AI data.
 * Returns the updated flags (r1) and the AI data pointer (r3). */

AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object) {
    AIDataFlagsResult result;
    result.ai_data = battle_object->AIDataPtr;
    result.flags = result.ai_data->Flags | flag_bits;
    result.ai_data->Flags = result.flags;
    return result;
}

/* SetAIDataUnk0x48Flag(r0 = flag bits, r5 = battle object) -> r1 = new flags, r3 = AI data */
Next SetAIDataUnk0x48Flag(void) {
    AIDataFlagsResult result = set_ai_data_flag_bits(R0, G(BattleObject, R5));
    R1 = result.flags;
    R3 = (u32)(uintptr_t)result.ai_data;
    RETURN_TO_CALLER();
}

/* ── ClearAIDataUnk0x48Flag ── */
/* Clear the given bits in the AI data flags of a battle object's AI data.
 * Returns the new flags word (r1) and the AI data pointer (r3). */

ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object) {
    ClearAIFlagResult result;
    result.ai_data = battle_object->AIDataPtr;
    result.flags = result.ai_data->Flags & ~clear_mask;
    result.ai_data->Flags = result.flags;
    return result;
}

/* ClearAIDataUnk0x48Flag(r0 = clear mask, r5 = battle object) -> r1 = new flags, r3 = AI data */
Next ClearAIDataUnk0x48Flag(void) {
    ClearAIFlagResult result = clear_ai_data_flags_ClearAIDataUnk0x48Flag(R0, G(BattleObject, R5));
    R1 = result.flags;
    R3 = (u32)(uintptr_t)result.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_object_setPtr58Word48_8010326 ── */
/*
 * battle_object_setPtr58Word48_8010326: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08010326-0801032C
 * THUMB, bn6f asm00_2.s:3487). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8010326_typed) */
static Next L_battle_object_setPtr58Word48_8010326(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r3 = R3, r5 = R5, lr = LR;
    /* 08010326: ldr r3, [r5,#0x58] */
    r3 = LD32(r5 + 0x58);
    /* 08010328: str r0, [r3,#0x48] */
    ST32(r3 + 0x48, r0);
    /* 0801032A: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_8010326_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_object_setPtr58Word48_8010326);
    LR = return_address;
}

/*
 * battle_object_setPtr58Word48_8010326(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_object_setPtr58Word48_8010326(void) {
    sub_8010326_typed(R0, R5);
    return DONE;
}

/* ── GetAIDataUnk0x48Flag ── */
/* GetAIDataUnk0x48Flag: returns the AI data flags of a battle object.
 * Also returns the AI data pointer, which the original leaves in r3. */

struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object) {
    struct AIDataFlagsResult_GetAIDataUnk0x48Flag result;
    result.ai_data = battle_object->AIDataPtr;
    result.flags = result.ai_data->Flags;
    return result;
}

/* GetAIDataUnk0x48Flag(r5 = battle object) -> r0 = flags, r3 = AI data pointer */
Next GetAIDataUnk0x48Flag(void) {
    struct AIDataFlagsResult_GetAIDataUnk0x48Flag result = read_ai_data_flags_GetAIDataUnk0x48Flag(G(BattleObject, R5));
    R0 = result.flags;
    R3 = (u32)(uintptr_t)result.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_getCrossNaviTableByte_8010332 ── */
/* Named values for the battle mode, the fallbacks, the NaviStats selectors and the table layout. */
#define CROSS_NAVI_ROW_BYTES 11
enum {
    BATTLE_MODE_SPECIAL = 9,
    CROSS_NAVI_BYTE_SPECIAL_MODE = 1,
    CROSS_NAVI_BYTE_NO_NAVI = 4,
    NAVI_STAT_ROW_KEY = 0x29,    /* NaviStats selector for the row key */
    NAVI_STAT_COLUMN_KEY = 0x2B, /* NaviStats selector for the column key */
};

u32 get_battle_mode(void);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

/* Battle mode special returns CROSS_NAVI_BYTE_SPECIAL_MODE.
 * Otherwise the byte comes from the cross-Navi table, indexed by two alliance
 * lookups on the battle object. A row key of 0 means no navi, which
 * returns CROSS_NAVI_BYTE_NO_NAVI. */
u32 cross_navi_table_byte(BattleObject *object) {
    if (get_battle_mode() == BATTLE_MODE_SPECIAL) {
        return CROSS_NAVI_BYTE_SPECIAL_MODE;
    }

    u32 row = get_alliance_navi_stats_byte(object, NAVI_STAT_ROW_KEY);
    if (row == 0) {
        return CROSS_NAVI_BYTE_NO_NAVI;
    }

    /* Table row is 11 bytes per row key, column is the column key lookup. */
    u32 column = get_alliance_navi_stats_byte(object, NAVI_STAT_COLUMN_KEY);
    return crossNaviByteTable_8020FE0[CROSS_NAVI_ROW_BYTES * row + column];
}

/* battle_getCrossNaviTableByte_8010332: battle object -> table byte */
Next battle_getCrossNaviTableByte_8010332(void) {
    R0 = cross_navi_table_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_lookupAllianceTableEntry_8010368 ── */
/* generated wrapper of object_getFlag removed: the typed function calls object_read_flags directly */
u32 object_read_flags(BattleObject *object_addr);

enum {
    SUB_8010368_OBJECT_FLAG = 0x10, /* object flag that selects the second set of entries */
    SUB_8010368_SET_SIZE = 0x10,    /* bytes per set: one entry for each alliance */
    SUB_8010368_ENTRY_SIZE = 8,     /* bytes per entry: two words */
    SUB_8010368_ENTRIES_PER_SET = SUB_8010368_SET_SIZE / SUB_8010368_ENTRY_SIZE
};

/* Look up the object's pair of words in byte_8010388, chosen by its alliance
 * and by whether it has object flag 0x10. The second set starts after the
 * first set's entries, so the record index is alliance, plus one set's worth
 * of entries when the flag is set. */
Sub8010368Entry lookup_alliance_entry(BattleObject *object) {
    u32 flags = object_read_flags(object);
    u32 record_index = object->Alliance;
    Sub8010368Entry entry;

    if (flags & SUB_8010368_OBJECT_FLAG) {
        record_index += SUB_8010368_ENTRIES_PER_SET;
    }

    entry.first = byte_8010388[record_index].unk_00;
    entry.second = byte_8010388[record_index].unk_04;
    return entry;
}

/* battle_lookupAllianceTableEntry_8010368(r5 = battle object) -> r2, r3 = the object's table entry, r5 = the object */
Next battle_lookupAllianceTableEntry_8010368(void) {
    u32 object_addr = R5;
    Sub8010368Entry entry = lookup_alliance_entry(G(BattleObject, object_addr));
    R2 = entry.first;
    R3 = entry.second;
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── battle_GetAllianceFactionFromBattleObject_80103A8 ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

/* Stat index of the alliance byte in NaviStats. */
#define NAVI_STAT_ALLIANCE_BYTE 0x31

/* Faction value for a battle object that has an alliance set. */
#define FACTION_ALLIANCE_SET 3

/* Maps a battle object's alliance byte to a faction: 0 if the byte is zero, FACTION_ALLIANCE_SET otherwise. */
u32 alliance_faction_from_battle_object(BattleObject *battleObject) {
    u8 allianceByte = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_ALLIANCE_BYTE);
    if (allianceByte == 0) {
        return 0;
    }
    return FACTION_ALLIANCE_SET;
}

/* battle_GetAllianceFactionFromBattleObject_80103A8(battle object in R5) -> faction in R0. */
Next battle_GetAllianceFactionFromBattleObject_80103A8(void) {
    R0 = alliance_faction_from_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_findPlayer ── */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);

enum {
    PLAYER_ACTOR_TYPE = 2,       /* unpacked actor type of a player */
    SIDE_ACTOR_LIST_BYTES = 0x10 /* size of one side's part of the actor list */
};

/* The battle state's actor lists, one per side; layout as this function uses it. */
typedef struct {
    u8 pad_00[oBattleState_BattleActors];
    BattleObject *Sides[][SIDE_ACTOR_LIST_BYTES / sizeof(BattleObject *)];
} BattleActorLists;

/* The search result plus the other values the search leaves behind. */

/* Scans the side's actor list for BATTLE_ACTORS_PER_SIDE passes and returns the
 * first actor whose unpacked actor type is player. The original never advances
 * the slot pointer, so every pass re-tests the same first slot. That quirk is
 * kept so the unpack routine is called the same way as in the original.
 *
 * The flags the original leaves behind depend on the exit path, so the result
 * also carries the two operands of the compare that reproduces C and V:
 *   found:     the move of the actor into the result leaves C=0, V=0 (compare 0, 1)
 *   not found: the final compare of the pass count with its limit leaves C=1, V=0 */
PlayerSearch search_player_actor(u32 alliance, u32 version) {
    PlayerSearch search;
    BattleActorLists *lists = (BattleActorLists *)eToolkit.BattleStatePtr;
    BattleObject **slot = lists->Sides[alliance];
    u32 pass;

    search.side_bytes_or_ai_index = SIDE_ACTOR_LIST_BYTES;
    search.version = version;

    for (pass = 0; pass < BATTLE_ACTORS_PER_SIDE; pass++) {
        BattleObject *actor = *slot;
        if (actor != NULL) {
            VerActorTyAndAIIdx info = unpack_ver_actor_type_and_ai_index(actor->NameID);
            search.side_bytes_or_ai_index = info.ai_index;
            search.version = info.version;
            if (info.actor_type == PLAYER_ACTOR_TYPE) {
                search.found.actor = actor;
                search.found.flags_lhs = 0;
                search.found.flags_rhs = 1;
                return search;
            }
        }
    }

    search.found.actor = NULL;
    search.found.flags_lhs = BATTLE_ACTORS_PER_SIDE;
    search.found.flags_rhs = BATTLE_ACTORS_PER_SIDE;
    return search;
}

/* battle_findPlayer(alliance) -> the side's player object, or NULL. */
FindPlayerResult find_player_actor(u32 alliance) {
    return search_player_actor(alliance, 0).found;
}

/* battle_findPlayer(r0 = alliance, r10 = toolkit) -> r0 = actor or NULL.
 * Sets C and V as the original does on each exit path. */
Next battle_findPlayer(void) {
    PlayerSearch search = search_player_actor(R0, R2);
    R0 = (u32)(uintptr_t)search.found.actor;
    R1 = search.side_bytes_or_ai_index;
    R2 = search.version;
    SET_FLAGS_CMP(search.found.flags_lhs, search.found.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── battle_preUpdateAndGetPlayerObject_80103EC ── */
u32 battle_player_side(void);
PlayerSearch search_player_actor(u32 alliance, u32 version);

/* Look up the player's BattleObject on the side named by the battle state byte.
 * The object is NULL if that side has no player actor. It is the only result of
 * the lookup; the other members of PlayerLookupResult are left zero.
 * version is set from the last find_player_actor call; it stays as it is when there is none. */
PlayerLookupResult find_player_object_with_version(u32 *version) {
    u32 alliance = battle_player_side();
    PlayerSearch player_search = search_player_actor(alliance, *version);
    *version = player_search.version;
    FindPlayerResult found = player_search.found;
    PlayerLookupResult result = {found.actor};
    return result;
}

/* The same for callers that do not need version. */
PlayerLookupResult find_player_object(void) {
    u32 version = 0;
    return find_player_object_with_version(&version);
}

/* battle_preUpdateAndGetPlayerObject_80103EC: 080103EC-080103F8 THUMB, bn6f asm00_2.s:3537
 *   inputs:  r10 lr
 *   outputs: r0 r2 r4 r5 r6
 *   clobbers (unused by callers): nz c v r1 lr
 *   preserved: r4 r5 r6 */
Next battle_preUpdateAndGetPlayerObject_80103EC(void) {
    R0 = (u32)(uintptr_t)find_player_object_with_version(&R2).object;
    RETURN_TO_CALLER();
}

/* ── battleObject_findClosestEnemyBattleObject_80103F8 ── */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
SqDistResult sq_dist_to_point(u32 x, u32 y, const u32 *point);

enum {
    ACTORS_PER_ALLIANCE = 4,
    LAST_TARGETABLE_ACTOR_TYPE = 2, /* only actors of type 0, 1 and 2 can be targeted */
    FIND_CLOSEST_ORIGIN_DEPTH = 28  /* the original keeps the origin point this far down its stack */
};

/* Search one alliance's actor list for the object whose panel is closest to
 * self's panel (squared distance). Ties keep the earlier list entry. */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self) {
    const u32 origin[] = {self->PanelX, self->PanelY};
    /* the opponents' list follows the players' list */
    BattleObject *const *actors =
        (BattleObject *const *)eToolkit.BattleStatePtr->PlayerActors + alliance * ACTORS_PER_ALLIANCE;
    ClosestEnemy result = {NULL, sizeof(eToolkit.BattleStatePtr->PlayerActors)};

    for (s32 i = 0; i < ACTORS_PER_ALLIANCE; i++) {
        BattleObject *object = actors[i];
        if (object == NULL || object->CurState == CUR_STATE_DESTROY) {
            continue;
        }

        VerActorTyAndAIIdx name = unpack_ver_actor_type_and_ai_index(object->NameID);
        result.indexOrDistance = name.ai_index;
        if (name.actor_type > LAST_TARGETABLE_ACTOR_TYPE) {
            continue;
        }

        SqDistResult candidate = sq_dist_to_point(object->PanelX, object->PanelY, origin);
        if (result.object == NULL) {
            result.indexOrDistance = candidate.dySq;
            result.object = object;
            continue;
        }

        SqDistResult best = sq_dist_to_point(result.object->PanelX, result.object->PanelY, origin);
        result.indexOrDistance = candidate.sqDist;
        if ((s32)best.sqDist > (s32)candidate.sqDist) {
            result.object = object;
        }
    }
    return result;
}

/* battleObject_findClosestEnemyBattleObject_80103F8(r0 = alliance, r5 = self)
 * -> r0 = closest object or 0, r1; r3 = where the original kept the origin point, if it measured a distance */
Next battleObject_findClosestEnemyBattleObject_80103F8(void) {
    ClosestEnemy result = find_closest_enemy(R0, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)result.object;
    R1 = result.indexOrDistance;
    R3 = set_or_kept(result.object != NULL, SP - FIND_CLOSEST_ORIGIN_DEPTH, R3);
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── get_sqDistToPoint ── */
/* Compute the squared distance to a point stored as an (x, y) pair. */
SqDistResult sq_dist_to_point(u32 x, u32 y, const u32 *point) {
    u32 dx = point[0] - x;
    u32 dy = point[1] - y;
    u32 dySq = dy * dy;

    return (SqDistResult){
        .sqDist = dx * dx + dySq,
        .dySq = dySq,
    };
}

Next get_sqDistToPoint(void) {
    SqDistResult d = sq_dist_to_point(R0, R1, G(u32, R3));
    R0 = d.sqDist;
    R1 = d.dySq;
    RETURN_TO_CALLER();
}

/* ── battle_startObjectInvisible ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_startObjectInvisible(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { SOUND_BATTLE_INVISIBLE = 0x93 };

/* Start the object's flashing-invisibility timer, set its invisible flag and
 * play the sound effect. Returns the object's collision data. */
CollisionData *make_object_invisible(u32 timer, BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    collision->FlashingInvisTimer = timer;

    SetFlagResult invis = object_set_flag1(OBJECT_FLAGS_INVIS, object);

    /* the sound's parameter is the updated object flags word */
    call_PlaySoundEffect_battle_startObjectInvisible(SOUND_BATTLE_INVISIBLE, invis.flags);

    return invis.collisionData;
}

/* Make a battle object invisible. */
void start_object_invisible(u32 timer, BattleObject *object) {
    make_object_invisible(timer, object);
}

/* battle_startObjectInvisible(r4 = invisibility timer, r5 = battle object) -> r1 = its collision data */
Next battle_startObjectInvisible(void) {
    R1 = (u32)(uintptr_t)make_object_invisible(R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_onHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum {
    HIT_RECORD_SIZE = 0x1D0,
    HIT_TALLY_OFFSET = 0x36,
    INVINCIBLE_HIT_SOUND = 0x157,
    HIT_IMPACT_SOUND = 0x90,
    HIT_EFFECT_HEIGHT = 48 << 16, /* 48 pixels in 16.16 fixed point */
};

/* One of the fixed-stride records at unk_2036120, layout as this function uses it: halfword damage tallies. */
typedef struct {
    u8 pad_00[HIT_TALLY_OFFSET];
    u16 DamageTally[(HIT_RECORD_SIZE - HIT_TALLY_OFFSET) / sizeof(u16)];
} HitTallyRecord;

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_onHit(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_onHit;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_onHit call_object_getCoordinatesForPanels_battle_onHit(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_onHit){result.x, result.y};
}

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_battle_onHit(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);
typedef struct {
    u32 value;
    u32 value2;
    u32 value3;
} call_sub_80E1D7A_result_battle_onHit;
/* generated wrapper: battle_spawnType4Object14_80E1D7A calls its typed function spawn_type4_object directly (C values, no guest registers) */
static inline call_sub_80E1D7A_result_battle_onHit call_sub_80E1D7A_battle_onHit(u32 x, u32 y, u32 z, u32 params) {
    SpawnedBattleObject result = spawn_type4_object(x, y, z, params);
    return (call_sub_80E1D7A_result_battle_onHit){result.list_head_or_slot_map, result.neighbor_or_slot_mask,
                                                  result.z_or_pool_end};
}

/* A battle object was hit: tally the damage if it is invincible, else show the impact effect. */
battle_hit_result handle_battle_hit(BattleObject *object) {
    AIAttackVars *attack = (AIAttackVars *)object->AIDataPtr->AttackVars;

    if (attack->IsInvincible) {
        /* Accumulate the hit damage in the alliance's selected damage tally. */
        u32 alliance = object->Alliance;
        u32 entry = call_getEntryPtr_2036120_1D0_802E070(alliance);
        HitTallyRecord *records = (HitTallyRecord *)&unk_2036120;
        HitTallyRecord *record = &records[(entry - A_unk_2036120) / HIT_RECORD_SIZE];
        u32 tallyOffset = HIT_TALLY_OFFSET + sizeof(record->DamageTally[0]) * attack->AttackBoost2;
        u16 *tally = &record->DamageTally[attack->AttackBoost2];
        /* The sub-step index is read as a halfword here. */
        u32 damage = attack->Damage + *(u16 *)&attack->SubStepIndex;
        u32 total = *tally + damage;

        *tally = total;
        call_PlaySoundEffect_battle_onHit(INVINCIBLE_HIT_SOUND, damage);
        /* The results are the tally's offset in its record and the new total. */
        return (battle_hit_result){tallyOffset, total};
    }

    /* Place the hit effect four pixels toward the enemy, 48 pixels above the panel. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    call_object_getCoordinatesForPanels_result_battle_onHit position =
        call_object_getCoordinatesForPanels_battle_onHit(panelX, panelY);
    u32 direction = call_object_getEnemyDirection_battle_onHit(object);
    u32 hitX = position.x + (direction << 18);
    call_sub_80E1D7A_result_battle_onHit effect = call_sub_80E1D7A_battle_onHit(hitX, position.y, HIT_EFFECT_HEIGHT, 0);

    call_PlaySoundEffect_battle_onHit(HIT_IMPACT_SOUND, effect.value2);
    /* The results are the first and third values left by the effect spawn. */
    return (battle_hit_result){effect.value, effect.value3};
}

Next battle_onHit(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    battle_hit_result result = handle_battle_hit(G(BattleObject, R5));
    R1 = result.r1;
    R3 = result.r3;
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_stepObjectForward ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);

#define STEP_EFFECT_HEIGHT (0x30 << 16)
#define STEP_SOUND         0x90 /* sound effect: forward step */

/* Spawn the step effect slightly ahead of the object (toward the enemy side)
 * and play its sound. */
SpawnedBattleObject spawn_step_forward_effect(BattleObject *obj) {
    PanelPos_object_getCoordinatesForPanels panel_pos = panel_to_screen_coords(obj->PanelX, obj->PanelY);
    u32 enemy_direction = get_alliance_direction_object_getEnemyDirection(obj).direction;
    /* the shift turns the direction (+1/-1) into 4 pixels in 16.16 */
    u32 effect_x = panel_pos.x + (enemy_direction << 18);

    SpawnedBattleObject spawned = spawn_type4_object(effect_x, panel_pos.y, STEP_EFFECT_HEIGHT, 0);

    /* the sound parameter is the second of the values the spawn routine leaves behind */
    play_sound_effect(STEP_SOUND, spawned.neighbor_or_slot_mask);
    return spawned;
}

/* battle_stepObjectForward(r5 = battle object) */
Next battle_stepObjectForward(void) {
    /* the calls may overwrite r4 and r7, which the caller expects to keep */
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    SpawnedBattleObject spawned = spawn_step_forward_effect(G(BattleObject, R5));
    R1 = spawned.list_head_or_slot_map;
    R3 = spawned.z_or_pool_end;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_allianceTickAndSpawnEffects_801050C ── */
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SLOTS_PER_ALLIANCE = 3,
    ALLIANCE_STRIDE_BYTES = 0xC, /* size of one alliance's row of object slots */
    RECOVER_EFFECT_PARAMS = 6
};

/* Battle state's object slots, one row per alliance; layout as this function uses it. */
typedef struct {
    u8 pad_00[oBattleState_BattleObjectList];
    BattleObject *slots[][SLOTS_PER_ALLIANCE];
} BattleStateObjectList_battle_allianceTickAndSpawnEffects_801050C;

/* For each object in the caller's alliance with nonzero HP: set its HP to the maximum, spawn an
 * effect at its position and play a sound.
 * The three pointed-to values are working values shared with the spawn routine, which may change
 * them: they are stored before the spawn and must not be rewritten after it.
 * scratch ends as the row size, an idle object's HP, or what the last spawn left;
 * sound_param is what the spawn hands on to the sound call;
 * depth is changed only when something spawns. */
void tick_and_spawn_alliance_effects(const BattleObject *object, u32 *scratch, u32 *sound_param, u32 *depth) {
    u32 alliance = object->Alliance;
    BattleObject **row =
        ((BattleStateObjectList_battle_allianceTickAndSpawnEffects_801050C *)eToolkit.BattleStatePtr)->slots[alliance];

    *scratch = ALLIANCE_STRIDE_BYTES;

    for (u32 i = 0; i < SLOTS_PER_ALLIANCE; i++) {
        BattleObject *target = row[i];
        if (target == NULL) {
            continue;
        }

        u32 hp = target->HP;
        *scratch = hp;
        if (hp == 0) {
            continue;
        }

        target->HP = target->MaxHP;

        u32 x = target->XCoord;
        u32 y = target->YCoord;
        u32 z = target->ZCoord;
        SpawnedBattleObject spawn = spawn_effect_object_0_report(x, y, z, RECOVER_EFFECT_PARAMS);
        *scratch = spawn.list_head_or_slot_map;
        *sound_param = spawn.neighbor_or_slot_mask;
        *depth = spawn.z_or_pool_end;
        play_sound_effect(SOUND_UNK_8A, *sound_param);
    }
}

/* battle_allianceTickAndSpawnEffects_801050C: 0801050C-08010548 THUMB. Input r5 (battle object). The
 * original pops r4 back from the stack, so it is restored here; r5 is kept across the spawns. */
Next battle_allianceTickAndSpawnEffects_801050C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    tick_and_spawn_alliance_effects(G(BattleObject, R5), &R1, &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiAddTotalDamageTaken_8010548 ── */
enum { MAX_TOTAL_DAMAGE_TAKEN = 0xFFFF };

/* Add damage to the AI's running total, capped at the 16-bit maximum. */
void add_total_damage_taken(BattleObject *battleObject, u32 damage) {
    AIData *aiData = battleObject->AIDataPtr;
    u32 total = aiData->TotalDamageTaken + damage;

    if ((s32)total > MAX_TOTAL_DAMAGE_TAKEN) {
        total = MAX_TOTAL_DAMAGE_TAKEN;
    }

    aiData->TotalDamageTaken = total;
}

/* battle_aiAddTotalDamageTaken_8010548(r0 = damage, r5 = battle object) -> r4 preserved. */
Next battle_aiAddTotalDamageTaken_8010548(void) {
    add_total_damage_taken(G(BattleObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerTotalDamageTaken ── */
FindPlayerResult find_player_actor(u32 alliance);

/* Total damage the player on the given side has taken in this battle, read from the
 * player's AI data. The original does not check for a missing player object. */
u32 get_player_total_damage_taken(u32 alliance) {
    BattleObject *player = find_player_actor(alliance).actor;
    return player->AIDataPtr->TotalDamageTaken;
}

/* battle_getPlayerTotalDamageTaken(r0 = alliance) -> r0 = total damage taken */
Next battle_getPlayerTotalDamageTaken(void) {
    R0 = get_player_total_damage_taken(R0);
    RETURN_TO_CALLER();
}

/* ── ai_useChipAttack ── */
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
void reset_collision_state_sub_800E9FA(BattleObject *obj);
TableEntryFields read_table_entry(u32 index);
InvertResult battle_network_invert(u32 value);
u32 refresh_chip_list_line(u32 chip_id, u32 value, u32 second_value);
u32 set_attack_zero(u32 attack, BattleObject *object);
void dispatch_chip_attack_step(BattleObject *object, AIAttackVars *attackVars, u32 stepParam, u32 *stepData,
                               u32 *aiData, u32 *spawnKind, u32 *spawnDamage);
void dispatch_chip_attack_by_element(AIAttackVars *attack_vars, u32 sound_param, BattleObject *object, u32 *last_value,
                                     u32 *last_address);
BurrowDispatchResult run_burrow_attack_step(BattleObject *object, AIAttackVars *attack_vars, u32 caller_arg_a,
                                            u32 spawn_arg_a, u32 spawn_arg_b, u32 caller_arg_b,
                                            u32 *handler_or_spawn_kind, u32 *spawn_value_a, u32 *spawn_value_b,
                                            u32 *spawn_damage);

enum {
    CHIP_ATTACK_CLEARED_AI_FLAGS = 0x810,
    CHIP_ATTACK_ENDED_ROUTINES = 0x40, /* the interface routine that a chip attack switches off */
    CHIP_ATTACK_FLAG_LANDING = 0x200,  /* AI flags that choose the attack */
    CHIP_ATTACK_FLAG_CHARGED = 0x400,
    CHIP_ATTACK_LANDING = 0x47, /* attack numbers */
    CHIP_ATTACK_CHARGED = 0x48,
    CHIP_ATTACK_BURROW = 0x4B
};

/* Start one of the three attacks of a transformed player, with the chip that the side has ready, and run its first step.
 * Returns the address used last. */
u32 use_chip_attack(u32 chip_flags, u32 use_delay, u32 difficulty_tier, BattleObject *battle) {
    AIAttackVars *attack = &((AIDataBlocks *)battle->AIDataPtr)->AttackVars;
    battle->RelatedObject1Ptr = NULL;
    battle->AIDataPtr->TempAttackObjectPtr = NULL;
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(CHIP_ATTACK_CLEARED_AI_FLAGS, battle);
    run_update_handlers_dispatch_801DACC(CHIP_ATTACK_ENDED_ROUTINES, false);
    reset_collision_state_sub_800E9FA(battle);

    TableEntryFields chip = read_table_entry(battle->Alliance);
    attack->DamageAndExtraDamage = chip.word_04;
    attack->AttackBoost = chip.hw_02;
    attack->ChipID = chip.hw_00;
    attack->HitElementFlags = 0;
    attack->ChipUseDelay = use_delay;
    attack->AttackVariant = difficulty_tier;

    u32 last_address = chip.word_08;
    if (battle_network_invert(battle->Alliance).result != 0 && attack->ChipID != 0) {
        last_address = refresh_chip_list_line(attack->ChipID, attack->Damage, attack->AttackBoost);
    }

    u32 last_value = 0, spawn_value = 0, spawn_kind = 0, spawn_damage = 0; /* not read after the first step */
    if (chip_flags & CHIP_ATTACK_FLAG_LANDING) {
        set_attack_zero(CHIP_ATTACK_LANDING, battle);
        dispatch_chip_attack_step(battle, attack, 0, &last_value, &last_address, &spawn_kind, &spawn_damage);
    } else if (chip_flags & CHIP_ATTACK_FLAG_CHARGED) {
        set_attack_zero(CHIP_ATTACK_CHARGED, battle);
        dispatch_chip_attack_by_element(attack, 0, battle, &last_value, &last_address);
    } else {
        set_attack_zero(CHIP_ATTACK_BURROW, battle);
        run_burrow_attack_step(battle, attack, 0, 0, 0, 0, &last_value, &spawn_value, &last_address, &spawn_damage);
    }
    return last_address;
}

Next ai_useChipAttack(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    R3 = use_chip_attack(R0, R1, R2, G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_beginAttack ── */
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
void reset_collision_state_sub_800E9FA(BattleObject *obj);
InvertResult battle_network_invert(u32 value);
u32 refresh_chip_list_line(u32 chip_id, u32 value, u32 second_value);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    BEGIN_ATTACK_CLEARED_AI_FLAGS = 0x810,
    BEGIN_ATTACK_ENDED_ROUTINES = 0x40, /* the interface routine that an attack switches off */
    BEGIN_ATTACK_FLAG_LANDING = 0x200,  /* AI flag that chooses the attack */
    BEGIN_ATTACK_LANDING = 0x47,        /* attack numbers */
    BEGIN_ATTACK_CHARGED = 0x48
};

/* Start one of two attacks without a chip; damage holds the damage and the extra damage in one word. */
void begin_ai_attack(u32 attack_flags, u32 chip_use_delay, u32 difficulty_tier, u32 damage, BattleObject *object) {
    AIAttackVars *attack = &((AIDataBlocks *)object->AIDataPtr)->AttackVars;
    object->RelatedObject1Ptr = NULL;
    object->AIDataPtr->TempAttackObjectPtr = NULL;
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(BEGIN_ATTACK_CLEARED_AI_FLAGS, object);
    run_update_handlers_dispatch_801DACC(BEGIN_ATTACK_ENDED_ROUTINES, false);
    reset_collision_state_sub_800E9FA(object);

    attack->DamageAndExtraDamage = damage;
    attack->AttackBoost = 0;
    attack->ChipID = 0;
    attack->HitElementFlags = 0;
    attack->ChipUseDelay = chip_use_delay;
    attack->AttackVariant = difficulty_tier;
    if (battle_network_invert(object->Alliance).result != 0 && attack->ChipID != 0) {
        refresh_chip_list_line(attack->ChipID, attack->Damage, attack->AttackBoost);
    }
    set_attack_zero(attack_flags & BEGIN_ATTACK_FLAG_LANDING ? BEGIN_ATTACK_LANDING : BEGIN_ATTACK_CHARGED, object);
}

Next ai_beginAttack(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    begin_ai_attack(R0, R1, R2, R3, G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_lowHPTileTrigger_8010660 ── */
u32 get_battle_effects_GetBattleEffects(void);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
PanelSpawnResult_sub_80E90FE spawn_panel_object_sub_80E90FE(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *owner,
                                                            u32 damageCounterDisabler, u32 chipId);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);

/* battle_lowHPTileTrigger_8010660 (08010660): if the battle enables the trigger and the
 * navi's object is at low HP, disarm the navi's trigger flag, spawn the tile object at
 * its panel and queue the effect request. The result is 1 if it fired, else 0. */

enum {
    EFFECT_LOW_HP_TILES = 0x08,      /* battle-effects bit that enables the trigger */
    NAVI_STAT_TRIGGER_OFFSET = 0x0D, /* navi stat byte read and written by this trigger */
    NAVI_STAT_TRIGGER_FLAG = 0x04,   /* set while the trigger is armed; cleared when it fires */
    NAVI_STAT_NO_VALUE = 0xFF,       /* navi stat lookup returned nothing */
    TILE_OBJECT_ELEMENT = 0,
    TILE_OBJECT_SPAWN_Z = 0,
    TILE_OBJECT_SPAWN_PARAMS = 2,
    TILE_OBJECT_COUNTER_DISABLER = 0,
    TILE_OBJECT_CHIP_ID = 0x17B, /* chip id given to the spawned object */
    TILE_EFFECT_REQUEST_KIND = 1
};

/* The three kept values belong to the caller and are handed back unchanged. */
LowHPTileResult trigger_low_hp_tile(BattleObject *battleObj, u32 keptFirst, u32 keptSecond, u32 keptThird) {
    /* Exit taken whenever the trigger does not fire. */
    LowHPTileResult notFired = {0, 0, keptFirst, battleObj, keptSecond, keptThird};

    /* The battle must enable the trigger. */
    if ((get_battle_effects_GetBattleEffects() & EFFECT_LOW_HP_TILES) == 0) {
        return notFired;
    }

    /* The navi stat must exist and have its trigger flag armed. */
    u8 triggerStat = get_alliance_navi_stats_byte(battleObj, NAVI_STAT_TRIGGER_OFFSET);
    if (triggerStat == NAVI_STAT_NO_VALUE || (triggerStat & NAVI_STAT_TRIGGER_FLAG) == 0) {
        return notFired;
    }

    /* Only fire when HP is at or below a quarter of max HP. */
    u32 quarterMaxHP = battleObj->MaxHP >> 2;
    u32 hp = battleObj->HP;
    if (quarterMaxHP < hp) {
        return notFired;
    }

    /* Disarm the trigger flag so it fires only once. */
    u8 disarmedStat = get_alliance_navi_stats_byte(battleObj, NAVI_STAT_TRIGGER_OFFSET) & ~NAVI_STAT_TRIGGER_FLAG;
    set_navi_stats_byte_for_object(battleObj, NAVI_STAT_TRIGGER_OFFSET, disarmedStat);

    /* Spawn the tile object at the navi's panel. */
    u32 panelX = battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    PanelSpawnResult_sub_80E90FE spawned = spawn_panel_object_sub_80E90FE(
        panelX, panelY, TILE_OBJECT_ELEMENT, TILE_OBJECT_SPAWN_Z, TILE_OBJECT_SPAWN_PARAMS, battleObj,
        TILE_OBJECT_COUNTER_DISABLER, TILE_OBJECT_CHIP_ID);

    /* Queue the effect request for the owner's side, carrying the spawned object. */
    u32 alliance = spawned.owner->Alliance;
    queue_effect_with_head(alliance, TILE_EFFECT_REQUEST_KIND, (uintptr_t)spawned.object, (uintptr_t)spawned.owner);

    return (LowHPTileResult){1, 0, keptFirst, spawned.owner, keptSecond, keptThird};
}

Next battle_lowHPTileTrigger_8010660(void) {
    u32 object = R5;
    LowHPTileResult res = trigger_low_hp_tile(G(BattleObject, R5), R4, R6, R7);
    R0 = res.r0;
    R4 = res.r4;
    R5 = object;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_applyInvisibleClear_80106C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_applyInvisibleClear_80106C0(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_apply_invisible_clear_chip *call_getChip8021DA8_battle_applyInvisibleClear_80106C0(u32 which_chip) {
    return G(Rec_apply_invisible_clear_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

void store_navi_stats_byte(u32 alliance, u32 offset, u32 value);
/* generated wrapper: SetBattleNaviStatsByte calls its typed function store_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_battle_applyInvisibleClear_80106C0(u32 alliance, u32 offset, u32 value) {
    store_navi_stats_byte(alliance, offset, value);
}

FindPlayerResult find_player_actor(u32 alliance);
PanelSpawnResult_sub_80E90FE spawn_panel_object_sub_80E90FE(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *owner,
                                                            u32 damageCounterDisabler, u32 chipId);

QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
/* generated wrapper: battle_queueEffectRequest calls its typed function queue_effect_with_head directly (C values, no guest registers) */
static inline u32 call_battle_queueEffectRequest_battle_applyInvisibleClear_80106C0(u32 effect_id, u32 kind,
                                                                                    u32 payload, u32 unused_r4,
                                                                                    u32 aux) {
    return queue_effect_with_head(effect_id, kind, payload, aux).displaced_object;
}

enum { INVISIBLE_CLEAR_CHIP_ID = 0x17A }; /* chip ID the clear effect carries */

/* Effect-flag bit checked by GetBattleEffects. */
#define EFFECT_INVISIBLE_CLEAR_BIT 0x8
/* Navi stat byte index holding the invisibility flag. */
#define NAVI_STAT_INVISIBLE_INDEX 0xD
/* Bit of that stat byte that marks the navi as invisible; cleared to uncloak. */
#define NAVI_STAT_INVISIBLE_BIT 0x2
/* Stat getter result when no navi is present. */
#define NAVI_STAT_NONE_battle_applyInvisibleClear_80106C0 0xFF
/* Chip types (ChipData byte 7) that are allowed to clear invisibility. */
#define CHIP_TYPE_A 1
#define CHIP_TYPE_B 2

/* Clears the invisible bit on the opposing navi when the chip allows it, then
 * spawns the clear effect at that navi's panel and queues its request.
 * The result is 1 when the bit was cleared, else 0. The queue value is returned
 * as passed in on the early-out paths, and the caller's held values always
 * come back as passed in. */
InvisibleClearRegs apply_invisible_clear(u32 chip_index, u32 queue_value, u32 held_first, BattleObject *battle,
                                         u32 held_second, u32 held_third) {
    InvisibleClearRegs not_cleared = {0, queue_value, held_first, battle, held_second, held_third};

    u32 effects = call_GetBattleEffects_battle_applyInvisibleClear_80106C0();
    if ((effects & EFFECT_INVISIBLE_CLEAR_BIT) == 0) {
        return not_cleared;
    }

    /* Check the opposing navi's invisibility flag. */
    u32 opposing = battle->Alliance ^ 1u;
    u32 first = call_GetBattleNaviStatsByte(opposing, NAVI_STAT_INVISIBLE_INDEX);
    if (first == NAVI_STAT_NONE_battle_applyInvisibleClear_80106C0 || (first & NAVI_STAT_INVISIBLE_BIT) == 0) {
        return not_cleared;
    }

    /* The chip must be one that can clear invisibility. */
    Rec_apply_invisible_clear_chip *chip = call_getChip8021DA8_battle_applyInvisibleClear_80106C0(chip_index);
    u32 chip_type = chip->unk_07;
    if (chip_type != CHIP_TYPE_A && chip_type != CHIP_TYPE_B) {
        return not_cleared;
    }

    /* Clear the invisible bit and write the stat back. */
    u32 stat = call_GetBattleNaviStatsByte(opposing, NAVI_STAT_INVISIBLE_INDEX);
    u32 new_stat = stat & ~NAVI_STAT_INVISIBLE_BIT;
    call_SetBattleNaviStatsByte_battle_applyInvisibleClear_80106C0(opposing, NAVI_STAT_INVISIBLE_INDEX, new_stat);

    /* Find the opposing player's object and spawn the clear effect at its panel. */
    BattleObject *player = find_player_actor(opposing).actor;
    u32 panel_x = player->PanelX;
    u32 panel_y = player->PanelY;
    PanelSpawnResult_sub_80E90FE spawned =
        spawn_panel_object_sub_80E90FE(panel_x, panel_y, 0, 0, 1, player, 0, INVISIBLE_CLEAR_CHIP_ID);
    u32 queued = call_battle_queueEffectRequest_battle_applyInvisibleClear_80106C0(
        spawned.owner->Alliance, 1, (uintptr_t)spawned.object, 1, (uintptr_t)spawned.owner);

    return (InvisibleClearRegs){1, queued, held_first, battle, held_second, held_third};
}

/* battle_applyInvisibleClear_80106C0(r0 = chip index, r5 = battle object) -> r0 */
Next battle_applyInvisibleClear_80106C0(void) {
    InvisibleClearRegs out = apply_invisible_clear(R0, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = out.r0;
    R4 = out.r4;
    R5 = (u32)(uintptr_t)out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_stealChipFromEnemyNavi_8010740 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battleObject_stealChipFromEnemyNavi_8010740(void) {
    return get_battle_effects_GetBattleEffects();
}

void store_navi_stats_byte(u32 alliance, u32 offset, u32 value);
/* generated wrapper: SetBattleNaviStatsByte calls its typed function store_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte(u32 alliance, u32 offset, u32 value) {
    store_navi_stats_byte(alliance, offset, value);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
FindPlayerResult find_player_actor(u32 alliance);
PanelSpawnResult_sub_80E90FE spawn_panel_object_sub_80E90FE(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *owner,
                                                            u32 damageCounterDisabler, u32 chipId);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);

enum {
    STEAL_EFFECT_CHIP_ID = 0x179,    /* chip ID the steal effect carries */
    BATTLE_EFFECT_CHIP_STEAL = 0x08, /* GetBattleEffects bit: chip stealing enabled */
    NAVI_STAT_STEAL_INDEX = 0x0D,    /* navi stats byte holding the steal flags */
    NAVI_STAT_NONE = 0xFF,           /* byte value meaning no navi data */
    NAVI_STAT_STEAL_BIT = 0x01,      /* set while a steal is pending; cleared when it is taken */
    CHIP_FLAG_STEALABLE = 0x02,      /* chip may be stolen */
    STEAL_REQUEST_KIND = 1           /* type of the queued effect request */
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x16];
    u8 Flags;
} StealableChipRecord;

/* Outcome of a steal attempt: whether a chip was taken, and the carry and overflow flags. */

/* Steal a chip from the opposing navi: needs the steal effect enabled, a pending
 * steal bit on the opponent's navi, and a stealable chip. Clears the steal bit
 * and queues the steal effect on the target's panel. */
ChipStealOutcome try_steal_chip_from_enemy_navi(u32 chip_index, BattleObject *self_obj, bool carry, bool overflow) {
    ChipStealOutcome outcome = {0, carry, overflow};

    u32 effects = call_GetBattleEffects_battleObject_stealChipFromEnemyNavi_8010740();
    if ((effects & BATTLE_EFFECT_CHIP_STEAL) == 0) {
        return outcome;
    }

    /* The opponent is the other alliance. */
    u32 opponent = self_obj->Alliance ^ 1;
    u32 steal_flags = get_navi_stats_byte_GetBattleNaviStatsByte(opponent, NAVI_STAT_STEAL_INDEX);
    /* Flags of the comparison with the "no navi data" value. */
    outcome.carry = steal_flags >= NAVI_STAT_NONE;
    outcome.overflow = false;
    if (steal_flags == NAVI_STAT_NONE) {
        return outcome;
    }
    if ((steal_flags & NAVI_STAT_STEAL_BIT) == 0) {
        return outcome;
    }

    /* The chip being stolen must allow it. */
    ChipDataPtr chip = chip_data_ptr_getChip8021DA8(chip_index);
    u32 chip_flags = ((const StealableChipRecord *)chip.addr)->Flags;
    u32 record_address = chip.offset + chip.base;
    /* Flags of the chip record address addition. */
    outcome.carry = record_address < chip.base;
    outcome.overflow = ((~(chip.offset ^ chip.base) & (chip.offset ^ record_address)) >> 31) != 0;
    if ((chip_flags & CHIP_FLAG_STEALABLE) == 0) {
        return outcome;
    }

    /* Clear the pending steal bit. */
    u32 pending_flags = get_navi_stats_byte_GetBattleNaviStatsByte(opponent, NAVI_STAT_STEAL_INDEX);
    call_SetBattleNaviStatsByte(opponent, NAVI_STAT_STEAL_INDEX, pending_flags & ~NAVI_STAT_STEAL_BIT);

    /* Spawn the steal effect on the target's panel and queue its request. */
    BattleObject *target = find_player_actor(opponent).actor;
    u32 panel_x = target->PanelX;
    u32 panel_y = target->PanelY;
    u32 chip_param = chip_index << 16;
    PanelSpawnResult_sub_80E90FE effect =
        spawn_panel_object_sub_80E90FE(panel_x, panel_y, 0, 0, chip_param, target, 0, STEAL_EFFECT_CHIP_ID);

    u32 target_alliance = effect.owner->Alliance;
    queue_effect_with_head(target_alliance, STEAL_REQUEST_KIND, (uintptr_t)effect.object, chip_param);
    /* Queuing the request leaves carry and overflow clear. */
    outcome.carry = false;
    outcome.overflow = false;
    outcome.stolen = 1;
    return outcome;
}

/* battleObject_stealChipFromEnemyNavi_8010740(r0 = chip index, r5 = self object)
 * -> r0 = 1 if a chip was stolen, else 0 */
Next battleObject_stealChipFromEnemyNavi_8010740(void) {
    ChipStealOutcome outcome = try_steal_chip_from_enemy_navi(R0, G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = outcome.stolen;
    cpu.c = outcome.carry;
    cpu.v = outcome.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_IsNoCustomPlusActive_80107C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

/* Battle effect bit that disables the custom-plus setup (tst against 8). */
#define BATTLE_EFFECT_NO_CUSTOM_PLUS 0x8u

/* Status returned when the custom-plus setup is disabled. */
#define CUSTOM_PLUS_STATUS_DISABLED 3u

/* Returns CUSTOM_PLUS_STATUS_DISABLED if the no-custom-plus effect bit is set in the battle effects, else 0. */
u32 no_custom_plus_status(void) {
    u32 effects = call_GetBattleEffects();
    if (effects & BATTLE_EFFECT_NO_CUSTOM_PLUS) {
        return CUSTOM_PLUS_STATUS_DISABLED;
    }
    return 0;
}

/* battle_IsNoCustomPlusActive_80107C0(r10, lr) -> r3 (0 or 3) */
Next battle_IsNoCustomPlusActive_80107C0(void) {
    R3 = no_custom_plus_status();
    RETURN_TO_CALLER();
}

/* ── battle_tickBattleObject_80107D4 ── */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_is_time_stopped(void) {
    u32 result = battle_time_stop_flag();
    return !(result == 0);
}

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_get_alliance_entry(u8 alliance) {
    return (u32)(uintptr_t)entry_slot_address(alliance, (u8 *)&unk_2036120).sum;
}

/* One 0x1D0-byte per-alliance record of the array at unk_2036120; layout as this function uses it. */
typedef struct {
    u8 unk_00; /* the counters only tick while this is nonzero */
    u8 pad_01[0x2D];
    u16 unk_2E;
    u8 pad_30[0x0A];
    u16 unk_3A;
    u16 unk_3C;
    u8 pad_3E[0x192];
} AllianceEntry;

/* Decrement an 8-bit counter in place if it is currently nonzero. */
static void tick_down_u8(u8 *counter) {
    u8 v = *counter;
    if (v != 0) {
        *counter = v - 1;
    }
}

/* Decrement a 16-bit counter in place if it is currently nonzero. */
static void tick_down_u16(u16 *counter) {
    u16 v = *counter;
    if (v != 0) {
        *counter = v - 1;
    }
}

/* Per-frame battle-object housekeeping.
 *
 * If battle time is stopped, do nothing. Otherwise tick down the AI's chip
 * lockout and alternate chip-use delay timers, then tick down the alliance
 * entry's three counters if the entry's first byte is nonzero.
 * The caller's value is returned unchanged on every path. */
u32 per_frame_ai_update(u32 preserved_value, BattleObject *battle_object_ptr) {
    if (call_battle_is_time_stopped()) {
        return preserved_value;
    }

    AIData *ai_data_ptr = battle_object_ptr->AIDataPtr;
    tick_down_u8(&ai_data_ptr->ChipLockoutTimer);
    tick_down_u8(&ai_data_ptr->BLeftCooldownTimer);

    u8 alliance = battle_object_ptr->Alliance;
    /* The original looks up the entry's address here; the same entry is indexed from the typed array below. */
    call_get_alliance_entry(alliance);
    AllianceEntry *entries = (AllianceEntry *)&unk_2036120;
    AllianceEntry *entry = &entries[alliance];

    if (entry->unk_00 == 0) {
        return preserved_value;
    }

    tick_down_u16(&entry->unk_2E);
    tick_down_u16(&entry->unk_3A);
    tick_down_u16(&entry->unk_3C);

    return preserved_value;
}

Next battle_tickBattleObject_80107D4(void) {
    R4 = per_frame_ai_update(R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_addNaviStatByteAndSpawnArmEffect ── */
NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset);
void store_navi_stats_byte(u32 alliance, u32 offset, u32 value);
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    NAVI_STATS_ATTACK_OFFSET = 1,
    ATTACK_STAT_OVERFLOW = 10, /* totals from here on are capped */
    ATTACK_STAT_MAX = 9,
    ARM_ATTACHMENT_POSE = 0x20,
    ATTACK_BOOST_EFFECT = 0x31,
    ATTACK_BOOST_SOUND = 0x119
};

/* Adds `addend` (low byte) to the Attack stat of the battle object's side, capped at 9.
 * Then spawns the arm effect at the object's arm position and plays the arm sound.
 * Returns the Z coordinate the effect was spawned at. */
SpawnedBattleObject add_navi_stat_and_spawn_arm_effect(
    u32 addend, Rec_add_navi_stat_and_spawn_arm_effect_battleObject *battleObject) {
    u32 currentAttack = read_navi_stats_byte(battleObject->Alliance, NAVI_STATS_ATTACK_OFFSET).value;
    s32 newAttack = currentAttack + (addend & 0xFF);
    if (newAttack >= ATTACK_STAT_OVERFLOW) {
        newAttack = ATTACK_STAT_MAX;
    }
    store_navi_stats_byte(battleObject->Alliance, NAVI_STATS_ATTACK_OFFSET, newAttack);

    /* The object's three coordinate words are read before the arm lookup. */
    u32 objectX = battleObject->unk_34;
    u32 objectY = battleObject->unk_38;
    u32 objectZ = battleObject->unk_3C;

    ArmPosition_getBattleArmPositionMaybe_8018810 armOffset = get_battle_arm_position(
        battleObject->NameID, ARM_ATTACHMENT_POSE, battleObject->Alliance, battleObject->DirectionFlip);

    /* The arm offsets go into the high halfword of the coordinates; the vertical one raises Z. */
    u32 effectX = objectX + (armOffset.x << 16);
    u32 effectZ = objectZ + (armOffset.y << 16);
    SpawnedBattleObject spawn = spawn_effect_object_0_report(effectX, objectY, effectZ, ATTACK_BOOST_EFFECT);

    /* The effect's Y coordinate is also what the sound call receives as its parameter. */
    play_sound_effect(ATTACK_BOOST_SOUND, objectY);
    return spawn;
}

/* battle_addNaviStatByteAndSpawnArmEffect: r4 = addend, r5 = battle object -> r3 = effect Z.
 * r1 stays as the calls leave it; r4 and r5 are kept for the caller. */
Next battle_addNaviStatByteAndSpawnArmEffect(void) {
    u32 savedAddend = R4;
    u32 object = R5;
    SpawnedBattleObject spawn =
        add_navi_stat_and_spawn_arm_effect(R4, G(Rec_add_navi_stat_and_spawn_arm_effect_battleObject, R5));
    R1 = spawn.list_head_or_slot_map;
    R3 = spawn.z_or_pool_end;
    R4 = savedAddend;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C ── */
void set_secondary_element_weakness(BattleObject *battle_object, u8 weakness);
/* generated wrapper: battleObject_SetSecondaryElementWeakness_8019F9E calls its typed function set_secondary_element_weakness directly (C values, no guest registers) */
static inline void call_battleObject_SetSecondaryElementWeakness_8019F9E(u32 weakness, BattleObject *battle_object) {
    set_secondary_element_weakness(battle_object, (u8)weakness);
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 battle_object_set_element(BattleObject *object, u32 element);

/* battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C: 0801086C-080108FC THUMB, bn6f asm00_2.s:4206
 * Looks up the primary and secondary element of a battle object's navi stats, applies
 * the element, then applies the secondary weakness from the stat tables. */

/* Navi stat byte offsets read by get_alliance_navi_stats_byte. */
#define NAVI_STAT_PRIMARY_ELEMENT   0x29
#define NAVI_STAT_SECONDARY_ELEMENT 0x2C
#define NAVI_STAT_FALLBACK_ELEMENT  0x10

ElementWeaknessSetup apply_navi_element_weakness(BattleObject *battle_object) {
    BattleObject *object_address = battle_object;
    u32 element;
    u32 weakness_index;
    ElementWeaknessSetup setup;

    /* Element: the primary stat indexes the element table; if it is zero, try the
     * secondary stat; if that is also zero, use the fallback stat as the element. */
    u32 primary_index = get_alliance_navi_stats_byte(object_address, NAVI_STAT_PRIMARY_ELEMENT);
    if (primary_index != 0) {
        element = byte_80108B8[primary_index];
    } else {
        u32 secondary_index = get_alliance_navi_stats_byte(object_address, NAVI_STAT_SECONDARY_ELEMENT);
        if (secondary_index != 0) {
            element = byte_80108B8[secondary_index];
        } else {
            element = get_alliance_navi_stats_byte(object_address, NAVI_STAT_FALLBACK_ELEMENT);
        }
    }
    setup.set_element_result = battle_object_set_element(battle_object, element);

    /* Secondary weakness: the secondary stat indexes the weakness table; if it is
     * zero, fall back to the primary stat. */
    weakness_index = get_alliance_navi_stats_byte(object_address, NAVI_STAT_SECONDARY_ELEMENT);
    setup.has_secondary_stat = weakness_index != 0;
    if (!setup.has_secondary_stat) {
        weakness_index = get_alliance_navi_stats_byte(object_address, NAVI_STAT_PRIMARY_ELEMENT);
    }
    call_battleObject_SetSecondaryElementWeakness_8019F9E(byte_80108D1[weakness_index], battle_object);
    return setup;
}

/* Thin adapter: r5 = battle object. C and V are those of comparing a non-zero secondary
 * stat with zero, else what the fallback stat lookup left. */
Next battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(void) {
    ElementWeaknessSetup setup = apply_navi_element_weakness(G(BattleObject, R5));
    cpu.c = setup.has_secondary_stat || CARRY_FLAG();
    cpu.v = !setup.has_secondary_stat && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── battle_processChipRangeInHand ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);

call_sub_8010940_result sweep_slots(u32 start, AIAttackVars *r7);

/* A battle hand's chip list, layout as this function uses it. */
typedef struct {
    u8 StartIndex;
    u8 pad_01;
    u16 ChipIds[];
} BattleHandChipList;

enum {
    CHIP_LIST_END_battle_processChipRangeInHand = 0xFFFF,
    REMOVED_CHIP_ID_FIRST = 0x190,
    REMOVED_CHIP_ID_LAST = 0x19A
};

/* Walk a battle hand's chip list from its start index up to the end marker. A chip in the
 * removed ID range is taken out by shifting the later hand entries down, so the same index
 * is read again. Any other chip advances the index. */
void process_chip_range_in_hand(u32 slot) {
    BattleHandChipList *hand = (BattleHandChipList *)get_battle_hand_addr_getBattleHandAddr_8010018(slot).entry_address;
    u32 index = hand->StartIndex;

    for (;;) {
        u16 chip_id = hand->ChipIds[index];
        if (chip_id == CHIP_LIST_END_battle_processChipRangeInHand) {
            return;
        }

        if (chip_id >= REMOVED_CHIP_ID_FIRST && chip_id <= REMOVED_CHIP_ID_LAST) {
            sweep_slots(index, (AIAttackVars *)hand);
            continue;
        }
        index++;
    }
}

/* battle_processChipRangeInHand (0x080108FC): no results in registers. The original
 * restores r4, r6 and r7 from its stack before returning, so the adapter saves them
 * on entry and puts them back after the typed call. */
Next battle_processChipRangeInHand(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    process_chip_range_in_hand(R0);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_shiftHandSlotsDown_801092C ── */
void copy_slot_fields(HandSlotArrays *hand, u32 dst, u32 src);

enum {
    HAND_SHIFT_END = 5 /* destination slots below this one are filled from the slot after them */
};

/* Shifts the battle hand down one place: copies slot i+1 over slot i, beginning at `start`,
 * while i stays below HAND_SHIFT_END. At least one slot is always copied.
 * The returned struct is only a placeholder: the shift computes no result. */
call_sub_8010940_result sweep_slots(u32 start, AIAttackVars *attack_vars) {
    HandSlotArrays *hand = (HandSlotArrays *)attack_vars;
    call_sub_8010940_result no_result = {0};
    u32 slot = start;

    do {
        copy_slot_fields(hand, slot, slot + 1);
        slot++;
    } while ((s32)slot < HAND_SHIFT_END);

    return no_result;
}

/* battle_shiftHandSlotsDown_801092C(r0 = start index, r7 = context); r4 and r5 stay as they were */
Next battle_shiftHandSlotsDown_801092C(void) {
    sweep_slots(R0, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── copyParallelArrayEntry_8010940 ── */
/* Copies one hand slot over another: its entry in each of the five 16-bit arrays
 * and the two 8-bit arrays. */
void copy_slot_fields(HandSlotArrays *hand, u32 dst, u32 src) {
    /* 16-bit fields */
    hand->unk_02[dst] = hand->unk_02[src];
    hand->unk_0E[dst] = hand->unk_0E[src];
    hand->unk_1A[dst] = hand->unk_1A[src];
    hand->unk_26[dst] = hand->unk_26[src];
    hand->unk_32[dst] = hand->unk_32[src];

    /* 8-bit fields */
    hand->unk_3E[dst] = hand->unk_3E[src];
    hand->unk_44[dst] = hand->unk_44[src];
}

/* copyParallelArrayEntry_8010940: copies the slot state; r4, r5, r6 and LR are restored by the original. */
Next copyParallelArrayEntry_8010940(void) {
    copy_slot_fields(G(HandSlotArrays, R7), R0, R1);
    RETURN_TO_CALLER();
}
