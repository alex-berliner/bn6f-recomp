/*
 * battle/emotion.c
 * The emotion and mood of the player navi, and the checks that depend on it.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_isObjectInSpecialAiState_80159A2 ── */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
AIDataFlags read_ai_data_flags(BattleObject *battle_object);

#define AI_FLAG_48_SPECIAL 0x100
#define AI_FLAG_44_SPECIAL 0x40

/* Tells whether the battle object's AI data has either "special state" flag set.
 * A null object is never in a special state and leaves the AI data pointer as it was. */
SpecialAiStateResult is_object_in_special_ai_state(BattleObject *object, AIData *ai_data) {
    struct AIDataFlagsResult_GetAIDataUnk0x48Flag flags_48;
    AIDataFlags flags_44;

    if (object == NULL) {
        return (SpecialAiStateResult){false, ai_data};
    }

    flags_48 = read_ai_data_flags_GetAIDataUnk0x48Flag(object);
    if (flags_48.flags & AI_FLAG_48_SPECIAL) {
        return (SpecialAiStateResult){true, flags_48.ai_data};
    }

    flags_44 = read_ai_data_flags(object);
    if (flags_44.flags & AI_FLAG_44_SPECIAL) {
        return (SpecialAiStateResult){true, flags_44.ai_data};
    }

    return (SpecialAiStateResult){false, flags_44.ai_data};
}

/* battle_isObjectInSpecialAiState_80159A2(r0 = battle object or null) -> r0, r3 = AI data */
Next battle_isObjectInSpecialAiState_80159A2(void) {
    SpecialAiStateResult result = is_object_in_special_ai_state(G(BattleObject, R0), G(AIData, R3));
    R0 = result.is_special;
    R3 = (u32)(uintptr_t)result.ai_data;
    RETURN_TO_CALLER();
}

/* ── canBattleObjectBeastOut_80159C6 ── */
u32 get_battle_mode(void);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 ai_clear_counter_hit_chain_flag(BattleObject *battle_object);

enum {
    BEAST_OUT_LOCKOUT_TIME = 2,
    /* range of Transformation values that allow Beast Out */
    BEAST_OUT_FIRST_TRANSFORMATION = 0x0B,
    BEAST_OUT_LAST_TRANSFORMATION = 0x18
};

/* Returns 1 if the battle object may Beast Out now, else 0.
 * Outside crossover battles, passing the lockout check restarts the BeastOut
 * lockout timer, and passing the counter check clears the counter-hit chain
 * flag; only then is cleared_chain_value written. */
static u32 check_beast_out(BattleObject *battle_object, u32 *cleared_chain_value) {
    if (battle_object == NULL) {
        return 0;
    }

    /* Outside crossover battles, consume the lockout and check the counter. */
    if (get_battle_mode() != BATTLE_MODE_CROSSOVER) {
        AIData *ai_data = battle_object->AIDataPtr;

        if (ai_data->BeastOutLockoutTimer != 0) {
            return 0;
        }
        ai_data->BeastOutLockoutTimer = BEAST_OUT_LOCKOUT_TIME;

        if (get_alliance_navi_stats_byte(battle_object, offsetof(NaviStats, BeastOutCounter)) != 0) {
            return 0;
        }

        *cleared_chain_value = ai_clear_counter_hit_chain_flag(battle_object);
    }

    u8 transformation = get_alliance_navi_stats_byte(battle_object, offsetof(NaviStats, Transformation));
    if (transformation < BEAST_OUT_FIRST_TRANSFORMATION || transformation > BEAST_OUT_LAST_TRANSFORMATION) {
        return 0;
    }

    /* Crossover battles always allow it; otherwise the counter must be zero. */
    if (get_battle_mode() == BATTLE_MODE_CROSSOVER) {
        return 1;
    }
    if (get_alliance_navi_stats_byte(battle_object, offsetof(NaviStats, BeastOutCounter)) != 0) {
        return 0;
    }
    return 1;
}

/* Returns 1 if the battle object may Beast Out now, else 0. */
u32 can_battle_object_beast_out(BattleObject *battle_object) {
    u32 cleared_chain_value = 0;
    return check_beast_out(battle_object, &cleared_chain_value);
}

/* r0 = battle object; returns 0 or 1 in r0 with NZ set from it.
 * r3 is left as ai_clearCounterHitChainFlag leaves it, or unchanged if that
 * is not reached. */
Next canBattleObjectBeastOut_80159C6(void) {
    u32 cleared_chain_value = R3;
    R0 = check_beast_out(G(BattleObject, R0), &cleared_chain_value);
    R3 = cleared_chain_value;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_TickAIDataTimer0f_8015A16 ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

enum {
    NAVI_STAT_LOCKOUT_TIMER_HOLD = 0x29, /* NaviStats byte: nonzero stops the countdown */
    LOCKOUT_TIMER_PERMANENT = 0xFF       /* timer value that never counts down */
};

/* Ticks down a battle object's beast-out lockout timer. Does nothing if the object is
 * null, if the side's NaviStats hold byte is nonzero, or if the timer is permanent or
 * already 0. Returns the timer value when it was read, otherwise unread_value unchanged. */
u32 tick_beast_out_lockout(BattleObject *battle_object, u32 unread_value) {
    if (battle_object == NULL) {
        return unread_value;
    }

    if (get_alliance_navi_stats_byte(battle_object, NAVI_STAT_LOCKOUT_TIMER_HOLD) != 0) {
        return unread_value;
    }

    AIData *ai_data = battle_object->AIDataPtr;
    u32 timer = ai_data->BeastOutLockoutTimer;
    if (timer == LOCKOUT_TIMER_PERMANENT || timer == 0) {
        return timer;
    }

    timer--;
    ai_data->BeastOutLockoutTimer = timer;
    return timer;
}

/* battle_TickAIDataTimer0f_8015A16(r0 = battle object, r2 = r2 on entry) -> r2, r5 preserved */
Next battle_TickAIDataTimer0f_8015A16(void) {
    u32 caller_r5 = R5;
    R2 = tick_beast_out_lockout(G(BattleObject, R0), R2);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battle_tickNaviCountdownTimer_8015A38 ── */
/* Navi stat-byte indices and the values that control the countdown. */
enum {
    NAVI_STAT_STATE = 0x17,       /* navi state: the two pausing states stop the countdown */
    NAVI_STAT_COUNTDOWN = 0x21,   /* the countdown timer itself */
    NAVI_STAT_PAUSE_GATE = 0x29,  /* must be clear for the countdown to run */
    NAVI_STAT_STATUS_KIND = 0x2C, /* status kind: must be in the ticking range */

    NAVI_STATE_PAUSING_FIRST = 0x0B,
    NAVI_STATE_PAUSING_SECOND = 0x0C,

    STATUS_KIND_TICKING_FIRST = 0x0B,
    STATUS_KIND_TICKING_LAST = 0x18,
};

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);

/* Tick the navi's countdown stat down by one, but only while it may run: the gate stat is
 * clear, the navi state is not one of the pausing ones, and the status kind is in the ticking
 * range.  A NULL battle object, or an already-empty timer, does nothing.
 * Returns the new timer value if one was stored, else `untouched_value` as it was passed in. */
u32 tick_navi_countdown_timer(BattleObject *battle_object, u32 untouched_value) {
    if (battle_object == NULL) {
        return untouched_value;
    }

    if (get_alliance_navi_stats_byte(battle_object, NAVI_STAT_PAUSE_GATE) != 0) {
        return untouched_value;
    }

    u32 state = get_alliance_navi_stats_byte(battle_object, NAVI_STAT_STATE);
    if (state == NAVI_STATE_PAUSING_FIRST || state == NAVI_STATE_PAUSING_SECOND) {
        return untouched_value;
    }

    u32 kind = get_alliance_navi_stats_byte(battle_object, NAVI_STAT_STATUS_KIND);
    if (kind < STATUS_KIND_TICKING_FIRST || kind > STATUS_KIND_TICKING_LAST) {
        return untouched_value;
    }

    u32 timer = get_alliance_navi_stats_byte(battle_object, NAVI_STAT_COUNTDOWN);
    if (timer == 0) {
        return untouched_value;
    }

    timer--;
    set_navi_stats_byte_for_object(battle_object, NAVI_STAT_COUNTDOWN, timer);
    return timer;
}

/* r2 holds the new timer value if it was stored; r5/r6/r7 are preserved. */
Next battle_tickNaviCountdownTimer_8015A38(void) {
    R2 = tick_navi_countdown_timer(G(BattleObject, R0), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_bumpNaviStatCounter_8015A80 ── */
/*
 * battleObject_bumpNaviStatCounter_8015A80: Proposed name: battleObject_bumpNaviStatCounter_8015A80. Increments
 * the navi stat byte at offset 0x21 of the battle object's navi stats, capped so it stops at 3, unless the byte
 * at offset 0x2c is between 11 and 24 inclusive, in which case nothing changes.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08015A80-08015AA6
 * THUMB, bn6f asm00_2.s:16840). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_bumpNaviStatCounter_8015A80_typed) */
static Next L_battleObject_bumpNaviStatCounter_8015A80(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR;
    /* 08015A80: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 08015A82: mov r5, r0 */
    r5 = r0;
    /* 08015A84: mov r1, #0x2c */
    r1 = 0x2C;
    /* 08015A86: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        R5 = r5;
        SYNC_SNAP(R2) LR = (u32)0x8015A8A | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8015A8A);
        SYNC_CHECK(0x8015A8A, R2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8015A8A);
    }
    /* 08015A8A: cmp r0, #0xb */
    if ((s32)r0 < (s32)0xB) {
        goto L_08015A92;
    }
    /* 08015A8C: blt loc_8015A92 */
    /* 08015A8E: cmp r0, #0x18 */
    if ((s32)r0 <= (s32)0x18) {
        goto L_08015AA4;
    }
    /* 08015A90: ble locret_8015AA4 */
L_08015A92:;
    /* 08015A92: mov r1, #0x21 */
    r1 = 0x21;
    /* 08015A94: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R5) LR = (u32)0x8015A98 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8015A98);
        SYNC_CHECK(0x8015A98, R2, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8015A98);
    }
    /* 08015A98: cmp r0, #3 */
    if ((s32)r0 >= (s32)3) {
        goto L_08015AA4;
    }
    /* 08015A9A: bge locret_8015AA4 */
    /* 08015A9C: add r2, r0, #1 */
    r2 = r0 + 1;
    /* 08015A9E: mov r1, #0x21 */
    r1 = 0x21;
    /* 08015AA0: bl SetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5) LR = (u32)0x8015AA4 | 1u;
        CALL_LEAF(SetBattleNaviStatsByte_AllianceFromBattleObject, 0x8015AA4);
        SYNC_CHECK(0x8015AA4, R5);
        lr = LR;
        RET_ASSERT(0x8015AA4);
    }
L_08015AA4:;
    /* 08015AA4: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battleObject_bumpNaviStatCounter_8015A80_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battleObject_bumpNaviStatCounter_8015A80);
    LR = return_address;
}

/*
 * battleObject_bumpNaviStatCounter_8015A80(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battleObject_bumpNaviStatCounter_8015A80(void) {
    battleObject_bumpNaviStatCounter_8015A80_typed(R0);
    return DONE;
}

/* ── battle_spawnType3OnMatchingPanelsAhead_8015AA6 ── */
FrontDirection front_direction_of(BattleObject *obj);

PanelOnGrid panel_on_grid(u32 column, u32 row);

PanelQuery query_panel(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_sub_8015AA6(u32 object, u32 extra, u32 *checked_index) {
    PanelQuery panel_query = query_panel(object, extra);
    *checked_index = panel_query.checkedIndex;
    return panel_query.lookup.flags;
}

SpawnType3InitResult_battleObject_spawnType3AndInit_80CC0B2 spawnType3_and_init(u32 panelX, u32 panelY, u32 element,
                                                                                u32 spawnZ, u32 spawnParams,
                                                                                BattleObject *relatedObject,
                                                                                u32 damageCounterDisabler);

/* How the sweep ended: the panel check that stopped it, and what a spawn on the
 * last panel of the line left behind. spawn_mask is all ones if that panel got a
 * spawn, and 0 if it did not (or no panel was on the field). */
/* Walk a line of panels from (column, row), stepping the column in the object's
 * front direction. Each panel whose parameters match the object's alliance mask
 * gets a type-3 battle object spawned on it. Stops at the first panel off the field.
 * checked_index is set by the last of these calls: spawnType3_and_init, find_panel_parameters; it stays as it is when there is none. */
SweepExit sweep_panels_for_alliance(u32 column, u32 row, u32 spawn_params, BattleObject *obj, u32 *checked_index) {
    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 alliance_mask = off_8015AF8[obj->Alliance];
    SweepExit exit = {0};

    for (;;) {
        exit.last_check = panel_on_grid(column, row);
        if (!exit.last_check.valid) {
            return exit;
        }

        u32 panel_params = call_object_getPanelParameters_sub_8015AA6(column, row, checked_index);
        exit.spawn_mask = 0;
        if (panel_params & alliance_mask) {
            SpawnType3InitResult_battleObject_spawnType3AndInit_80CC0B2 init_result =
                spawnType3_and_init(column, row, 0, 0, spawn_params, obj, 0);
            *checked_index = init_result.element;
            exit.last_spawn = init_result;
            exit.spawn_mask = ~0u;
        }

        column += direction;
    }
}

Next battle_spawnType3OnMatchingPanelsAhead_8015AA6(void) {
    SweepExit exit = sweep_panels_for_alliance(R0, R1, R4, G(BattleObject, R5), &R3);
    R1 = exit.last_check.row;
    R3 = (R3 & ~exit.spawn_mask) | (exit.last_spawn.element & exit.spawn_mask);
    RETURN_TO_CALLER();
}

/* ── battleObject_findPanelTwoAhead_8015B00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* Panel flag masks passed to the panel check */
#define TWO_AHEAD_REQUIRED_PANEL_FLAGS  0x10000
#define TWO_AHEAD_FORBIDDEN_PANEL_FLAGS 0x0F800000

/* Check the panel two columns in front of the object, in its own row,
 * against the required/forbidden panel flags.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
PanelTwoAhead find_panel_two_ahead(BattleObject *object, u32 *checked_index) {
    u32 front_direction = call_object_getFrontDirection(object);
    u32 x = front_direction + front_direction + object->PanelX;
    u32 y = object->PanelY;

    bool panel_ok = test_panel_with_checked_index(x, y, TWO_AHEAD_REQUIRED_PANEL_FLAGS, TWO_AHEAD_FORBIDDEN_PANEL_FLAGS,
                                                  checked_index)
                        .check.result != 0;

    PanelTwoAhead result;
    result.panel_x = panel_ok ? x : 0;
    result.panel_y = y;
    return result;
}

/* battleObject_findPanelTwoAhead_8015B00(battle object) -> panel X (0 if rejected), panel Y.
 * The forbidden-flags mask of the panel check is also left behind for the caller. */
Next battleObject_findPanelTwoAhead_8015B00(void) {
    R3 = TWO_AHEAD_FORBIDDEN_PANEL_FLAGS;
    PanelTwoAhead panel = find_panel_two_ahead(G(BattleObject, R5), &R3);
    R0 = panel.panel_x;
    R1 = panel.panel_y;
    RETURN_TO_CALLER();
}

/* ── battle_setObjectTextId_8015B22 ── */
/* Object name ids are text ids plus 0x1AB. Text id 0 selects the default name 0x1A0. */
#define DEFAULT_NAME_ID     0x1A0
#define TEXT_ID_NAME_OFFSET 0x1AB

/* Stores the name id for a battle object's text id (the original's r0 = text id, r5 = object). */
void set_object_text_id(BattleObject *battleObject, u32 textId) {
    u16 nameId;
    if (textId == 0) {
        nameId = DEFAULT_NAME_ID;
    } else {
        nameId = textId + TEXT_ID_NAME_OFFSET;
    }
    battleObject->NameID = nameId;
}

/* battle_setObjectTextId_8015B22(r0 = text id, r5 = battle object); no results, r1 is clobbered. */
Next battle_setObjectTextId_8015B22(void) {
    set_object_text_id(G(BattleObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── callPossiblyGetBattleEmotion_8015B54 ── */
BattleEmotion read_battle_emotion(u32 alliance);

/* The battle emotion, transformation, mood and Beast Out counter of the player
 * on the given alliance, as possiblyGetBattleEmotion_8015B64 finds them. */
BattleEmotion forward_battle_emotion(u32 alliance) {
    return read_battle_emotion(alliance);
}

/* callPossiblyGetBattleEmotion_8015B54(r0 = alliance) -> r0 emotion, r1 transformation, r2 mood, r3 Beast Out counter */
Next callPossiblyGetBattleEmotion_8015B54(void) {
    BattleEmotion res = forward_battle_emotion(R0);
    R0 = res.emotion;
    R1 = res.transformation;
    R2 = res.mood;
    R3 = res.beastOutCounter;
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerEmotionPriorityThunk_8015B5C ── */
PlayerEmotionPriority player_emotion_priority(u32 alliance);

/* battle_getPlayerEmotionPriorityThunk_8015B5C only forwards to battle_getPlayerEmotionPriority:
 * the player's emotion priority, transformation, mood and Beast Out counter are passed through. */

/* Look up the emotion state of the player on the given alliance. */
call_sub_8015BA8_result sub_8015B5C_forward(u32 arg) {
    PlayerEmotionPriority emotion = player_emotion_priority(arg);

    return (call_sub_8015BA8_result){
        emotion.priority,
        emotion.transformation,
        emotion.mood,
        emotion.beast_out_counter,
    };
}

/* battle_getPlayerEmotionPriorityThunk_8015B5C(r0 = alliance) -> r0-r3 from battle_getPlayerEmotionPriority */
Next battle_getPlayerEmotionPriorityThunk_8015B5C(void) {
    call_sub_8015BA8_result res = sub_8015B5C_forward(R0);

    R0 = res.emotion;
    R1 = res.transformation;
    R2 = res.r2;
    R3 = res.beast_out_counter;
    RETURN_TO_CALLER();
}

/* ── possiblyGetBattleEmotion_8015B64 ── */
enum {
    EMOTION_NORMAL = 0,
    EMOTION_FULL_SYNCHRO = 1,
    EMOTION_MAX_MOOD = 2,
    EMOTION_ANGRY = 3,
    EMOTION_DISTRESSED = 5,
    MOOD_MAX = 0xFF
};

NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline NaviStats *call_get_battle_navi_stats_addr(u32 alliance) {
    return G(NaviStats, navi_stats_addr(alliance).entry_address);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_find_player(u32 alliance) {
    return find_player_actor(alliance).actor;
}

/* Decide the player's battle emotion and return it with the transformation,
 * mood and Beast Out counter from the NaviStats entry. Poison damage or a mood
 * of 0 means distressed; otherwise anger, then a counter-hit chain, then a
 * maxed mood override the normal emotion. */
BattleEmotion read_battle_emotion(u32 alliance) {
    NaviStats *stats = call_get_battle_navi_stats_addr(alliance);
    BattleObject *player = call_battle_find_player(alliance);
    AIData *ai = player->AIDataPtr;

    u32 transformation = stats->Transformation;
    u32 mood = stats->Mood;

    u32 emotion;
    u32 poison_damage = ai->PoisonDamagePerTick;
    if (poison_damage != 0) {
        emotion = EMOTION_DISTRESSED;
    } else if (mood == 0) {
        emotion = EMOTION_DISTRESSED;
    } else if (ai->AngerTimer != 0) {
        emotion = EMOTION_ANGRY;
    } else if (ai->FullSynchroFlag != 0) {
        emotion = EMOTION_FULL_SYNCHRO;
    } else if (mood == MOOD_MAX) {
        emotion = EMOTION_MAX_MOOD;
    } else {
        emotion = EMOTION_NORMAL;
    }

    BattleEmotion res;
    res.emotion = emotion;
    res.transformation = transformation;
    res.mood = mood;
    res.beastOutCounter = stats->BeastOutCounter;
    return res;
}

Next possiblyGetBattleEmotion_8015B64(void) {
    BattleEmotion res = read_battle_emotion(R0);
    R0 = res.emotion;
    R1 = res.transformation;
    R2 = res.mood;
    R3 = res.beastOutCounter;
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerEmotionPriority ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_navi_stats_addr(u32 index);
/* generated wrapper: GetBattleNaviStats2034A60Addr calls its typed function battle_navi_stats_addr directly (C values, no guest registers) */
static inline NaviStats *call_GetBattleNaviStats2034A60Addr(u32 index) {
    return G(NaviStats, battle_navi_stats_addr(index));
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_getPlayerEmotionPriority(u32 alliance) {
    return find_player_actor(alliance).actor;
}

/* battle_getPlayerEmotionPriority (0x08015BA8): emotion priority for the player
 * on the given alliance. Returns 5 by default, then 3, 1, 2 or 0 depending on
 * the player's AI data and mood. The navi stats bytes for transformation, mood
 * and Beast Out counter are returned along with it. */

enum {
    EMOTION_PRIORITY_BEAST_CHAIN_NONE = 0,
    EMOTION_PRIORITY_ANGRY_NONE = 1,
    EMOTION_PRIORITY_COUNTER_CHAIN = 2,
    EMOTION_PRIORITY_POISONED = 3,
    EMOTION_PRIORITY_DEFAULT = 5,
    MOOD_KEEPS_CHAIN_PRIORITY = 0xFF
};

PlayerEmotionPriority player_emotion_priority(u32 alliance) {
    PlayerEmotionPriority result;

    NaviStats *stats = call_GetBattleNaviStats2034A60Addr(alliance);
    BattleObject *player = call_battle_findPlayer_battle_getPlayerEmotionPriority(alliance);
    AIData *ai_data = player->AIDataPtr;

    result.transformation = stats->Transformation;
    result.mood = stats->Mood;
    result.beast_out_counter = stats->BeastOutCounter;

    /* Default priority, changed by the AI data flags. */
    result.priority = EMOTION_PRIORITY_DEFAULT;
    if (ai_data->PoisonDamagePerTick != 0 && result.mood != 0) {
        result.priority = EMOTION_PRIORITY_POISONED;
        if (ai_data->AngerTimer == 0) {
            result.priority = EMOTION_PRIORITY_ANGRY_NONE;
            if (ai_data->FullSynchroFlag != 0) {
                result.priority = EMOTION_PRIORITY_COUNTER_CHAIN;
                if (result.mood != MOOD_KEEPS_CHAIN_PRIORITY) {
                    result.priority = EMOTION_PRIORITY_BEAST_CHAIN_NONE;
                }
            }
        }
    }
    return result;
}

/* battle_getPlayerEmotionPriority: r0 = alliance
 * -> r0 priority, r1 transformation, r2 mood, r3 Beast Out counter; r4..r6 unchanged */
Next battle_getPlayerEmotionPriority(void) {
    PlayerEmotionPriority res = player_emotion_priority(R0);
    R0 = res.priority;
    R1 = res.transformation;
    R2 = res.mood;
    R3 = res.beast_out_counter;
    RETURN_TO_CALLER();
}

/* ── battle_setPlayerNaviStatsField0E_8015BEC ── */
u32 counter_hit_chain_flag(BattleObject *battle_object);
u32 get_poison_damage_per_tick(BattleObject *battle_object);
PlayerSearch search_player_actor(u32 alliance, u32 version);
NaviStatsAddr navi_stats_addr(u32 navi_index);

/* Sets the mood byte in the navi stats of the given side's player, but only if that player exists
 * and neither AI data check is non-zero.
 * The result is built in order: value left by the last step, player search index, actor version,
 * and the operands of that value's comparison with zero. */
NaviFieldResult set_mood_of_free_player(u32 alliance, u32 value, u32 version) {
    PlayerSearch search = search_player_actor(alliance, version);
    BattleObject *player = search.found.actor;
    u32 side_bytes_or_ai_index = search.side_bytes_or_ai_index;

    if (player == NULL) {
        return (NaviFieldResult){0, side_bytes_or_ai_index, search.version, {0, 0}};
    }

    u32 chain_flag = counter_hit_chain_flag(player);
    if (chain_flag != 0) {
        return (NaviFieldResult){chain_flag, side_bytes_or_ai_index, search.version, {chain_flag, 0}};
    }

    u32 poison_damage = get_poison_damage_per_tick(player);
    if (poison_damage != 0) {
        return (NaviFieldResult){poison_damage, side_bytes_or_ai_index, search.version, {poison_damage, 0}};
    }

    NaviStatsAddr navi = navi_stats_addr(alliance);
    NaviStats *stats = (NaviStats *)navi.entry_address;
    stats->Mood = value;

    u32 stats_address = (uintptr_t)stats;
    return (NaviFieldResult){stats_address, navi.table_base, search.version, {stats_address, 0}};
}

/* Entry for the other typed callers, which have no actor version to hand to the player search. */
NaviFieldResult set_player_navi_field_0e(u32 alliance, u32 value) {
    return set_mood_of_free_player(alliance, value, 0);
}

/* battle_setPlayerNaviStatsField0E_8015BEC(r0 = alliance, r1 = value) -> r1, r2 */
Next battle_setPlayerNaviStatsField0E_8015BEC(void) {
    u32 saved_r5 = R5;
    NaviFieldResult res = set_mood_of_free_player(R0, R1, R2);
    R1 = res.table_base;
    R2 = res.version;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── navi_DecreaseMood_8015C12 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline NaviStats *call_GetBattleNaviStatsAddr_navi_DecreaseMood_8015C12(u32 navi_index) {
    return G(NaviStats, navi_stats_addr(navi_index).entry_address);
}

/* Leave zero mood unchanged and clamp active mood to a minimum of 1. */
void decrease_navi_mood(u32 alliance, u32 amount) {
    NaviStats *stats = call_GetBattleNaviStatsAddr_navi_DecreaseMood_8015C12(alliance);
    u8 mood = stats->Mood;

    if (mood == 0) {
        return;
    }

    /* Compare the full signed difference before storing the mood byte. */
    s32 new_mood = mood - amount;
    if (new_mood < 1) {
        new_mood = 1;
    }

    stats->Mood = new_mood;
}

/* navi_DecreaseMood_8015C12(r0 = alliance, r1 = amount) -> no results */
Next navi_DecreaseMood_8015C12(void) {
    decrease_navi_mood(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_getConstant0x80_8015C2C ── */
/* Value the stub returns. Its meaning in the game is not known yet; the symbols database
 * only records that the routine always returns 128. */
#define STUB_RETURN_VALUE 0x80

/* battle_getConstant0x80_8015C2C: returns a fixed value to its caller.
 * The original's push {lr} / pop {pc} is only the return mechanism, so it is not reproduced. */
u32 get_constant_0x80(void) {
    return STUB_RETURN_VALUE;
}

/* battle_getConstant0x80_8015C2C(-> r0 = 0x80) */
Next battle_getConstant0x80_8015C2C(void) {
    R0 = get_constant_0x80();
    RETURN_TO_CALLER();
}

/* ── ZeroAllNaviStatsMood ── */
/* Number of NAVI stat entries (NAVI indices 0..6). */
#define NAVI_STATS_COUNT 7
/* Mood value stored in every entry. */
#define CLEARED_MOOD 0

u32 set_navi_stats_byte(u32 flag, u32 field, u8 value);

/* Clear the Mood byte of all seven NAVI stat entries (indices 0..6).
 * Returns what the last store call returned. */
u32 zero_all_navi_mood_stats(void) {
    u32 store_result = 0;

    for (u32 navi = 0; navi < NAVI_STATS_COUNT; navi++) {
        store_result = set_navi_stats_byte(navi, offsetof(NaviStats, Mood), CLEARED_MOOD);
    }

    return store_result;
}

Next ZeroAllNaviStatsMood(void) {
    zero_all_navi_mood_stats();
    R2 = CLEARED_MOOD;
    RETURN_TO_CALLER();
}
