/*
 * battle/navi_status.c
 * Start state of a navi, and its status effects: invulnerability, poison, anger and counter hits.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_applyNaviStartupState_8013892 ── */
u32 get_battle_effects_GetBattleEffects(void);
NaviStatsAddr navi_stats_addr(u32 navi_index);
u32 get_constant_0x80(void);
InstalledBarrier install_barrier(u32 barrier_type, BattleObject *battle_object);
LinkedSpawn_sub_80E0D98 spawn_and_link_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *owner_slot);
u32 ai_clear_counter_hit_chain_flag(BattleObject *battle_object);
void begin_turn_reset_object(BattleObject *object, u32 *collision_addr);

enum {
    STARTUP_STAMINA_COUNTER = 10,
    STARTUP_EFFECTS_NEW_MOOD = 0x10008, /* a network battle, or the effect 0x10000 */
    MOOD_NOT_SET = 0xFF
};

/* Prepare the object of a Navi for the battle: its mood, the barrier that it starts with, and what every turn starts
 * with. The place of the barrier's picture is made of leftovers. */
void init_navi_battle_state(BattleObject *object, u32 leftover_y, u32 *collision_addr) {
    NaviStats *stats = (NaviStats *)navi_stats_addr(object->Alliance).entry_address;

    object->StaminaDamageCounterDisabler = STARTUP_STAMINA_COUNTER;
    if ((get_battle_effects_GetBattleEffects() & STARTUP_EFFECTS_NEW_MOOD) || stats->Mood != MOOD_NOT_SET) {
        leftover_y = get_constant_0x80();
        stats->Mood = leftover_y;
    }
    if (stats->FstBarr != 0) {
        InstalledBarrier barrier = install_barrier(stats->FstBarr, object);
        spawn_and_link_child(barrier.counter, leftover_y, barrier.collision_data, stats->FstBarr, object,
                             (u32 *)&object->AIDataPtr->SubordinateObjectPtr);
    }
    if (stats->BeastOutCounter == 0) {
        ai_clear_counter_hit_chain_flag(object);
    }
    begin_turn_reset_object(object, collision_addr);
}

/* battle_applyNaviStartupState_8013892(r5 = object; r2 = a leftover) -> r3 */
Next battle_applyNaviStartupState_8013892(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_navi_battle_state(G(BattleObject, R5), R2, &R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_beginTurnResetObject ── */
NaviStatsAddr navi_stats_addr(u32 navi_index);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ObjectFlagsResult end_invulnerability(BattleObject *object);
u32 reset_entity_fields(BattleObject *entity);
void apply_navi_flags(BattleObject *object, Rec_apply_navi_flags_navi *navi, u32 *collision_addr);

#define TURN_OBJECT_FLAGS 0x08000001u /* object flags that a turn starts without */

/* Prepare the object for a turn: take two abilities from its Navi's stats, clear flags and
 * invulnerability, reset the object that belongs to it, and apply the flags of the stats.
 * *collision_addr receives the address of the last collision data used. */
static void reset_object_from_stats(BattleObject *object, Rec_apply_navi_flags_navi *stats,
                                    Rec_reset_object_from_stats_aiData *ai_data, u32 *collision_addr) {
    ai_data->BPwrAtk = stats->unk_05;
    ai_data->BLeftAbility = stats->unk_07;
    clear_object_flags(TURN_OBJECT_FLAGS, object);
    end_invulnerability(object);

    BattleObject *subordinate = (BattleObject *)(uintptr_t)ai_data->SubordinateObjectUnk;
    if (subordinate != NULL) {
        reset_entity_fields(subordinate);
        ai_data->SubordinateObjectUnk = 0;
    }
    apply_navi_flags(object, stats, collision_addr);
}

void begin_turn_reset_object(BattleObject *object, u32 *collision_addr) {
    Rec_apply_navi_flags_navi *stats = (Rec_apply_navi_flags_navi *)navi_stats_addr(object->Alliance).entry_address;
    reset_object_from_stats(object, stats, (Rec_reset_object_from_stats_aiData *)object->AIDataPtr, collision_addr);
}

/* battle_beginTurnResetObject(r5 = battle object) -> r3 */
Next battle_beginTurnResetObject(void) {
    begin_turn_reset_object(G(BattleObject, R5), &R3);
    RETURN_TO_CALLER();
}

/* Entry inside the function (r5 = object, r6 = Navi stats, r7 = AI data);
 * the jumping function has already pushed {r6,r7,lr}. */
Next loc_8013918(void) {
    reset_object_from_stats(G(BattleObject, R5), G(Rec_apply_navi_flags_navi, R6),
                            G(Rec_reset_object_from_stats_aiData, R7), &R3);
    RETURN_POP_FRAME(1u << 6 | 1u << 7);
}

/* ── battle_applyNaviStatsToObject_801393A ── */
/* ObjectFlags1 bits and collision type arguments chosen by the NaviStats bytes. */
enum {
    OBJECT_FLAG_NAVI_STAT_1B = 0x20,
    OBJECT_FLAG_NAVI_STAT_1C = 0x10,
    OBJECT_FLAG_NAVI_STAT_1D = 1u << 18,
    OBJECT_FLAG_NAVI_STAT_23 = 1u << 17,
    SELF_TYPE_WITH_STAT_1B = 0x10,
    SELF_TYPE_WITHOUT_STAT_1B = 1,
    TARGET_TYPE_ARG = 2
};

NaviStatsAddr navi_stats_addr(u32 navi_index);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 no_custom_plus_status(void);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

/* Battle-object flags driven by the NaviStats bytes. Shared tail of battle_applyNaviStatsToObject_801393A,
 * entered directly at loc_8013956. */
void apply_navi_flags(BattleObject *object, Rec_apply_navi_flags_navi *navi, u32 *collision_addr) {
    /* Byte 0x1B: its object flag and the collision update. */
    if (navi->unk_1B != 0) {
        object_set_flag1(OBJECT_FLAG_NAVI_STAT_1B, object);
        u32 noCustomPlus = no_custom_plus_status();
        *collision_addr = refresh_collision_data(object, noCustomPlus, SELF_TYPE_WITH_STAT_1B, TARGET_TYPE_ARG)
                              .self_damage.collision_addr;
    } else {
        clear_object_flags(OBJECT_FLAG_NAVI_STAT_1B, object);
        u32 noCustomPlus = no_custom_plus_status();
        *collision_addr = refresh_collision_data(object, noCustomPlus, SELF_TYPE_WITHOUT_STAT_1B, TARGET_TYPE_ARG)
                              .self_damage.collision_addr;
    }

    /* Byte 0x1C. */
    if (navi->unk_1C != 0) {
        object_set_flag1(OBJECT_FLAG_NAVI_STAT_1C, object);
    } else {
        clear_object_flags(OBJECT_FLAG_NAVI_STAT_1C, object);
    }

    /* The timer flag is always set. */
    object_set_flag1(A_timer_2000000, object);

    /* Byte 0x1D. */
    if (navi->unk_1D != 0) {
        object_set_flag1(OBJECT_FLAG_NAVI_STAT_1D, object);
    } else {
        clear_object_flags(OBJECT_FLAG_NAVI_STAT_1D, object);
    }

    /* Byte 0x23. */
    if (navi->unk_23 != 0) {
        object_set_flag1(OBJECT_FLAG_NAVI_STAT_23, object);
    } else {
        clear_object_flags(OBJECT_FLAG_NAVI_STAT_23, object);
    }
}

/* Head of battle_applyNaviStatsToObject_801393A: copy the AI's attack and ability from NaviStats when the
 * NaviStats transformation is zero, then apply the flags.
 * collision_addr is set from the last update_collision_data call. */
void navi_stats_setup(BattleObject *object, u32 *collision_addr) {
    NaviStats *navi = (NaviStats *)navi_stats_addr(object->Alliance).entry_address;
    AIData *aiData = object->AIDataPtr;

    if (navi->Transformation == 0) {
        aiData->BPwrAtk = navi->BPwrAtk;
        aiData->BLeftAbility = navi->BLeftAbility;
    }
    apply_navi_flags(object, (Rec_apply_navi_flags_navi *)navi, collision_addr);
}

/* battle_applyNaviStatsToObject_801393A: full routine from the top. */
Next battle_applyNaviStatsToObject_801393A(void) {
    navi_stats_setup(G(BattleObject, R5), &R3);
    RETURN_TO_CALLER();
}

/* loc_8013956: entered with r5 = battle object and r6 = NaviStats already set.
 * The caller pushed {r6,r7,lr}, so the adapter pops them. */
Next loc_8013956(void) {
    apply_navi_flags(G(BattleObject, R5), G(Rec_apply_navi_flags_navi, R6), &R3);
    RETURN_POP_FRAME(1u << 6 | 1u << 7);
}

/* ── battleObject_playerCounterSpawnPinkRingIfReady_80139C4 ── */
BattleEmotion forward_battle_emotion(u32 alliance);
BattleObject *spawn_counter_pink_ring(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 *slot_addr_addr);

enum {
    MAX_PINK_RING_AI_INDEX = 0xB, /* highest AI index that can get the ring */
    EMOTION_PINK_RING = 2,        /* battle emotion that calls for the ring */
    PINK_RING_X = 4,
    PINK_RING_Z = 0x10
};

/* If the player's battle object is alive, is a player-type actor with a low AI index,
 * its side's battle emotion calls for the ring and no ring is recorded yet in its AI data,
 * spawn the counter pink ring and let it record itself there.
 * Returns the spawned ring, or obj unchanged if nothing spawns. */
BattleObject *player_counter_spawn_pink_ring_if_ready(u32 ringParams, BattleObject *obj) {
    AIData *aiData = obj->AIDataPtr;

    if (obj->HP == 0) {
        return obj;
    }
    if (aiData->ActorType != ACTOR_TYPE_PLAYER) {
        return obj;
    }
    if (aiData->AIIndex > MAX_PINK_RING_AI_INDEX) {
        return obj;
    }

    BattleEmotion battleEmotion = forward_battle_emotion(obj->Alliance);
    if (battleEmotion.emotion != EMOTION_PINK_RING) {
        return obj;
    }

    u32 *ringSlot = (u32 *)&aiData->AIScriptOffset;
    if (*ringSlot != 0) {
        return obj;
    }

    /* the mood is passed on as the ring's y argument, as the original does */
    return spawn_counter_pink_ring(PINK_RING_X, battleEmotion.mood, PINK_RING_Z, ringParams, obj, ringSlot);
}

/* r4 = ring params, r5 = battle object; r5 and r7 are handed back as they came in */
Next battleObject_playerCounterSpawnPinkRingIfReady_80139C4(void) {
    u32 object = R5;
    u32 savedR7 = R7;
    player_counter_spawn_pink_ring_if_ready(R4, G(BattleObject, object));
    R5 = object;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyStatusEffectOnTurnEnd_80139F6 ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
void reset_navi_battle_state(BattleObject *battleObject);
void finish_battle_object(BattleObject *object);
ChildEffectLinkRecord_80E08C4 spawn_linked_child_effect_80E08C4(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void navi_stats_setup(BattleObject *object, u32 *collision_addr);
void run_transformation_handler(BattleObject *battle_object);
void refresh_ai_data(BattleObject *battle_object);

/* Status IDs read from the collision data at turn end. */
enum {
    STATUS_NONE = 0x00,
    STATUS_STAT_ADD_CAPPED_A = 0x18, /* add to a byte stat, capped */
    STATUS_STAT_ADD_CAPPED_B = 0x19,
    STATUS_STAT_ADD_HWORD = 0x54,  /* add to a halfword stat */
    STATUS_FIRST_UNAPPLIED = 0x64, /* stat IDs >= this are not written back */
    STATUS_SET_STAT_14 = 0xFF,
    STATUS_SET_12_4_13_4 = 0xFE,
    STATUS_RESET_NAVI = 0xFB,
    STATUS_SET_12_4_13_2 = 0xFA,
    STATUS_SET_12_4_13_1 = 0xF9,
    STATUS_SPAWN_EFFECT = 0xF8,
    STATUS_SET_12_3_13_1 = 0xF5
};

enum {
    /* byte positions of the pending status in the collision data's InflictedBugs word */
    PENDING_STATUS_ID = 0,
    PENDING_STATUS_AMOUNT = 1,

    /* navi stats written by the fixed-value statuses */
    NAVI_STAT_PAIR_FIRST = 0x12,
    NAVI_STAT_PAIR_SECOND = 0x13,
    NAVI_STAT_FIXED = 0x14,

    PAIR_FIRST_HIGH = 4,
    PAIR_FIRST_LOW = 3,
    PAIR_SECOND_HIGH = 4,
    PAIR_SECOND_MID = 2,
    PAIR_SECOND_LOW = 1,

    FIXED_STAT_VALUE = 4,
    CAPPED_STAT_MAX = 7,

    STATUS_CHILD_EFFECT_ID = 0xE,
    STATUS_CHILD_EFFECT_HEIGHT = 0x100000, /* added to the object's Z */
    STATUS_EFFECT_SOUND = 0x8E
};

/* Sets the pair of navi stats of the object's side. */
static void set_navi_stat_pair(BattleObject *obj, u8 first, u8 second) {
    set_navi_stats_byte_for_object(obj, NAVI_STAT_PAIR_FIRST, first);
    set_navi_stats_byte_for_object(obj, NAVI_STAT_PAIR_SECOND, second);
}

/* At turn end, apply the pending status effect stored in the object's collision
 * data to the navi stats of its side, then refresh the navi's AI data.
 */
void apply_status_effect_on_turn_end(BattleObject *obj) {
    CollisionData *collision = obj->CollisionDataPtr;
    const u8 *pending = (const u8 *)&collision->InflictedBugs;
    u32 status = pending[PENDING_STATUS_ID];

    if (status != STATUS_NONE) {
        u32 amount = pending[PENDING_STATUS_AMOUNT];
        u32 stat = status; /* stat written back at the end */
        u32 new_value = amount;
        bool write_stat = true;

        if (status == STATUS_STAT_ADD_CAPPED_A || status == STATUS_STAT_ADD_CAPPED_B) {
            new_value = amount + get_alliance_navi_stats_byte(obj, status);
            if (new_value > CAPPED_STAT_MAX) {
                new_value = CAPPED_STAT_MAX;
            }
        } else if (status == STATUS_STAT_ADD_HWORD) {
            new_value = amount + navi_stats_hword_for_object(obj, status);
        } else if (status == STATUS_SET_STAT_14) {
            stat = NAVI_STAT_FIXED;
            new_value = get_alliance_navi_stats_byte(obj, NAVI_STAT_FIXED) + FIXED_STAT_VALUE;
            /* the sum is kept only if it is not positive */
            if (new_value != 0) {
                new_value = FIXED_STAT_VALUE;
            }
        } else if (status == STATUS_SET_12_4_13_4) {
            set_navi_stat_pair(obj, PAIR_FIRST_HIGH, PAIR_SECOND_HIGH);
            write_stat = false;
        } else if (status == STATUS_RESET_NAVI) {
            reset_navi_battle_state(obj);
            write_stat = false;
        } else if (status == STATUS_SET_12_4_13_2) {
            set_navi_stat_pair(obj, PAIR_FIRST_HIGH, PAIR_SECOND_MID);
            write_stat = false;
        } else if (status == STATUS_SET_12_4_13_1) {
            set_navi_stat_pair(obj, PAIR_FIRST_HIGH, PAIR_SECOND_LOW);
            write_stat = false;
        } else if (status == STATUS_SPAWN_EFFECT) {
            finish_battle_object(obj);

            u32 x = obj->XCoord;
            u32 y = obj->YCoord;
            u32 z = obj->ZCoord + STATUS_CHILD_EFFECT_HEIGHT;
            spawn_linked_child_effect_80E08C4(x, y, z, STATUS_CHILD_EFFECT_ID, obj);
            play_sound_effect(STATUS_EFFECT_SOUND, y);
            write_stat = false;
        } else if (status == STATUS_SET_12_3_13_1) {
            set_navi_stat_pair(obj, PAIR_FIRST_LOW, PAIR_SECOND_LOW);
            write_stat = false;
        }

        if (write_stat && stat < STATUS_FIRST_UNAPPLIED) {
            set_navi_stats_byte_for_object(obj, stat, new_value);
            u32 collision_address;
            navi_stats_setup(obj, &collision_address);
            run_transformation_handler(obj);
        }
    }

    refresh_ai_data(obj);
}

/* battleObject_applyStatusEffectOnTurnEnd_80139F6(r5 = battle object) */
Next battleObject_applyStatusEffectOnTurnEnd_80139F6(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    apply_status_effect_on_turn_end(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── applyChipAllianceEffect_8013AE4 ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);

/* Collision data bytes read by the chip alliance effect (layout as this function uses it). */
typedef struct {
    u8 pad_00[0xA4];
    u8 EffectKind;   /* 0 = no effect, otherwise the navi stat the chip raises */
    u8 EffectAmount; /* amount to add to that stat */
} ChipAllianceCollision;

enum { FIRST_ALLIANCE_CHIP_STAT = 0x18, SECOND_ALLIANCE_CHIP_STAT = 0x19, ALLIANCE_STAT_MAX = 7 };

/* Adds the collision amount to the alliance stat of the battle object's side, capped at ALLIANCE_STAT_MAX.
 * Only the two alliance chip effects apply. */
void apply_chip_alliance_effect(BattleObject *battle_object) {
    ChipAllianceCollision *collision = (ChipAllianceCollision *)battle_object->CollisionDataPtr;
    u8 effect_kind = collision->EffectKind;

    if (effect_kind == 0) {
        return;
    }
    if (effect_kind != FIRST_ALLIANCE_CHIP_STAT && effect_kind != SECOND_ALLIANCE_CHIP_STAT) {
        return;
    }

    /* Read the amount before the call, as the original does. */
    u8 amount = collision->EffectAmount;
    s32 new_value = amount + get_alliance_navi_stats_byte(battle_object, effect_kind);
    if (new_value > ALLIANCE_STAT_MAX) {
        new_value = ALLIANCE_STAT_MAX;
    }

    /* Both accepted kinds pass the original's upper bound check, so the store is unconditional here. */
    set_navi_stats_byte_for_object(battle_object, effect_kind, new_value);
}

/* applyChipAllianceEffect_8013AE4(r5 = battle object) */
Next applyChipAllianceEffect_8013AE4(void) {
    apply_chip_alliance_effect(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiAddCounterFromCollision_8013B20 ── */
/* Part of the collision data that drives the counter-hit chain (layout as this function uses it). */
typedef struct {
    u8 pad_00[0xA4];
    u8 EventKind;
    u8 CounterHitAmount;
} CollisionCounterRecord;

enum { COLLISION_EVENT_COUNTER_HIT = 0x18, COUNTER_HIT_CHAIN_MAX = 7 };

/* If the object's collision reports a counter hit, add the collision's amount
 * to the AI's counter-hit chain, capped at the maximum. */
void add_counter_from_collision(BattleObject *battle_obj) {
    CollisionCounterRecord *collision = (CollisionCounterRecord *)battle_obj->CollisionDataPtr;
    AIData *ai_data = battle_obj->AIDataPtr;

    if (collision->EventKind != COLLISION_EVENT_COUNTER_HIT) {
        return;
    }

    u32 amount = collision->CounterHitAmount;
    u32 chain = ai_data->HPDrainLevel + amount;

    if (chain > COUNTER_HIT_CHAIN_MAX) {
        chain = COUNTER_HIT_CHAIN_MAX;
    }

    ai_data->HPDrainLevel = chain;
}

/* battle_aiAddCounterFromCollision_8013B20(r5 = battle object) -> r4 unchanged */
Next battle_aiAddCounterFromCollision_8013B20(void) {
    add_counter_from_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── init_8013B4E ── */
void load_navi_stats_from_table(NaviStats *stats, u32 navi_index);

/* Load a navi's stats into the block of one battle side. Any nonzero side selects the second block. */
void init_navi_by_side(u32 side, u32 navi_index) {
    load_navi_stats_from_table(&eToolkit.NaviStatsPtr[side != 0 ? 1 : 0], navi_index);
}

/* init_8013B4E(r0 = side, r1 = navi index) */
Next init_8013B4E(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_navi_by_side(R0, R1);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── init_8013B64 ── */
NaviStatsAddr navi_stats_addr(u32 navi_index);
void init_navi_stats(NaviStats *stats);

enum {
    HP_PER_TABLE_UNIT = 2 /* the table stores max HP halved */
};

/* NaviStats bytes the header struct leaves unnamed: layout as this function uses it */
typedef struct {
    u8 unk_00;
    u8 pad_01[0x38];
    u8 unk_39;
    u8 pad_3A[0x0C];
    u16 unk_46;
    u16 unk_48;
    u16 unk_4A;
} NaviStatsUnnamedFields;

/* Reset a NaviStats block, then fill it with the values of the given navi
 * from the battle mystery-data table. */
void load_navi_stats_from_table(NaviStats *stats, u32 navi_index) {
    init_navi_stats(stats);

    const Rec_battleMysteryDataTable_80210DD *entry = &battleMysteryDataTable_80210DD[navi_index];

    stats->NaviIndex = navi_index;

    /* all three HP fields start at the navi's full HP */
    u32 hp = entry->unk_00 * HP_PER_TABLE_UNIT;
    stats->CurHP = hp;
    stats->MaxHP = hp;
    stats->MaxBaseHP = hp;

    stats->SuperArmor = entry->unk_01;
    stats->FloatShoes = entry->unk_02;
    stats->AirShoes = entry->unk_03;
    stats->UnderShirt = entry->unk_04;
    stats->FstBarr = entry->unk_05;
    stats->MegaChipLimit = entry->unk_06;
    stats->GigaLevel = entry->unk_07;
    stats->BButton = entry->unk_08;
    stats->BPwrAtk = entry->unk_09;
    stats->BLeftAbility = entry->unk_0A;

    NaviStatsUnnamedFields *unnamed = (NaviStatsUnnamedFields *)stats;
    unnamed->unk_46 = entry->unk_0B;
    unnamed->unk_4A = entry->unk_0C;
    unnamed->unk_48 = entry->unk_0D;
    unnamed->unk_00 = entry->unk_0E;
    unnamed->unk_39 = entry->unk_0F;
}

/* Look up the alliance's NaviStats block, then fill it for the given navi. */
void init_navi_for_alliance(u32 alliance, u32 navi_index) {
    NaviStats *stats = (NaviStats *)navi_stats_addr(alliance).entry_address;
    load_navi_stats_from_table(stats, navi_index);
}

/* init_8013B64(r0 = alliance, r1 = navi index). R4 is kept for the caller. */
Next init_8013B64(void) {
    u32 callerR4 = R4;
    init_navi_for_alliance(R0, R1);
    R4 = callerR4;
    RETURN_TO_CALLER();
}

/* loc_8013B6E(r4 = navi index, r7 = NaviStats block). The entry's pushed
 * {r4, r6, r7, lr} frame is popped here. */
Next loc_8013B6E(void) {
    load_navi_stats_from_table(G(NaviStats, R7), R4);
    RETURN_POP_FRAME(1u << 4 | 1u << 6 | 1u << 7);
}

/* ── initNaviStatsFromNaviId ── */
/*
 * initNaviStatsFromNaviId: Initializes a 0x64-byte Navi stats structure for a given Navi ID, resetting it to
 * defaults and copying that Navi's per-Navi base values from lookup tables.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08013BDA-08013C4E
 * THUMB, bn6f asm00_2.s:12370). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is initNaviStatsFromNaviId_typed) */
static Next L_initNaviStatsFromNaviId(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r6 = R6, r7 = R7, lr = LR;
    /* 08013BDA: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 08013BDC: mov r7, r0 */
    r7 = r0;
    /* 08013BDE: mov r4, r1 */
    r4 = r1;
    /* 08013BE0: mov r0, r7 */
    r0 = r7;
    /* 08013BE2: bl initNaviStats_WithDefaultStatsMaybe_8013438 // (void *struct) -> void */
    {
        R0 = r0;
        R4 = r4;
        SYNC_SNAP(R6, R7) LR = (u32)0x8013BE6 | 1u;
        CALL_LEAF(initNaviStats_WithDefaultStatsMaybe_8013438, 0x8013BE6);
        SYNC_CHECK(0x8013BE6, R6, R7);
        lr = LR;
        RET_ASSERT(0x8013BE6);
    }
    /* 08013BE6: mov r0, #0x10 */
    r0 = 0x10;
    /* 08013BE8: mul r0, r4 */
    r0 = r0 * r4;
    /* 08013BEA: ldr r6, off_8013CB8 // =battleMysteryDataTable_80210DD */
    r6 = A_battleMysteryDataTable_80210DD;
    /* 08013BEC: add r6, r6, r0 */
    r6 = r6 + r0;
    /* 08013BEE: mov r1, #0x29 */
    r1 = 0x29;
    /* 08013BF0: strb r4, [r7,r1] */
    ST8(r7 + r1, r4);
    /* 08013BF2: add r0, r4, r4 */
    r0 = r4 + r4;
    /* 08013BF4: ldr r1, off_8013CBC // =dword_802F0A8 */
    r1 = A_dword_802F0A8;
    /* 08013BF6: ldrh r0, [r0,r1] */
    r0 = LD16(r0 + r1);
    /* 08013BF8: mov r1, #0x40 */
    r1 = 0x40;
    /* 08013BFA: strh r0, [r7,r1] */
    ST16(r7 + r1, r0);
    /* 08013BFC: mov r1, #0x42 */
    r1 = 0x42;
    /* 08013BFE: strh r0, [r7,r1] */
    ST16(r7 + r1, r0);
    /* 08013C00: mov r1, #0x3e */
    r1 = 0x3E;
    /* 08013C02: strh r0, [r7,r1] */
    ST16(r7 + r1, r0);
    /* 08013C04: ldrb r0, [r6,#1] */
    r0 = LD8(r6 + 1);
    /* 08013C06: mov r1, #0x23 */
    r1 = 0x23;
    /* 08013C08: strb r0, [r7,r1] */
    ST8(r7 + r1, r0);
    /* 08013C0A: ldrb r0, [r6,#2] */
    r0 = LD8(r6 + 2);
    /* 08013C0C: strb r0, [r7,#0x1b] */
    ST8(r7 + 0x1B, r0);
    /* 08013C0E: ldrb r0, [r6,#3] */
    r0 = LD8(r6 + 3);
    /* 08013C10: strb r0, [r7,#0x1c] */
    ST8(r7 + 0x1C, r0);
    /* 08013C12: ldrb r0, [r6,#4] */
    r0 = LD8(r6 + 4);
    /* 08013C14: mov r1, #0x1d */
    r1 = 0x1D;
    /* 08013C16: strb r0, [r7,r1] */
    ST8(r7 + r1, r0);
    /* 08013C18: ldrb r0, [r6,#5] */
    r0 = LD8(r6 + 5);
    /* 08013C1A: strb r0, [r7,#6] */
    ST8(r7 + 6, r0);
    /* 08013C1C: ldrb r0, [r6,#6] */
    r0 = LD8(r6 + 6);
    /* 08013C1E: strb r0, [r7,#0xb] */
    ST8(r7 + 0xB, r0);
    /* 08013C20: ldrb r0, [r6,#7] */
    r0 = LD8(r6 + 7);
    /* 08013C22: strb r0, [r7,#0xc] */
    ST8(r7 + 0xC, r0);
    /* 08013C24: ldrb r0, [r6,#8] */
    r0 = LD8(r6 + 8);
    /* 08013C26: strb r0, [r7,#4] */
    ST8(r7 + 4, r0);
    /* 08013C28: ldrb r0, [r6,#9] */
    r0 = LD8(r6 + 9);
    /* 08013C2A: strb r0, [r7,#5] */
    ST8(r7 + 5, r0);
    /* 08013C2C: ldrb r0, [r6,#0xa] */
    r0 = LD8(r6 + 0xA);
    /* 08013C2E: strb r0, [r7,#7] */
    ST8(r7 + 7, r0);
    /* 08013C30: ldrb r0, [r6,#0xb] */
    r0 = LD8(r6 + 0xB);
    /* 08013C32: mov r1, #0x46 */
    r1 = 0x46;
    /* 08013C34: strh r0, [r7,r1] */
    ST16(r7 + r1, r0);
    /* 08013C36: ldrb r0, [r6,#0xc] */
    r0 = LD8(r6 + 0xC);
    /* 08013C38: mov r1, #0x4a */
    r1 = 0x4A;
    /* 08013C3A: strh r0, [r7,r1] */
    ST16(r7 + r1, r0);
    /* 08013C3C: ldrb r0, [r6,#0xd] */
    r0 = LD8(r6 + 0xD);
    /* 08013C3E: mov r1, #0x48 */
    r1 = 0x48;
    /* 08013C40: strh r0, [r7,r1] */
    ST16(r7 + r1, r0);
    /* 08013C42: ldrb r0, [r6,#0xe] */
    r0 = LD8(r6 + 0xE);
    /* 08013C44: strb r0, [r7] */
    ST8(r7, r0);
    /* 08013C46: ldrb r0, [r6,#0xf] */
    r0 = LD8(r6 + 0xF);
    /* 08013C48: mov r1, #0x39 */
    r1 = 0x39;
    /* 08013C4A: strb r0, [r7,r1] */
    ST8(r7 + r1, r0);
    /* 08013C4C: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void initNaviStatsFromNaviId_typed(u32 stats_struct_x64, u32 navi_id) {
    R0 = stats_struct_x64;
    R1 = navi_id;
    u32 return_address = LR;
    run(L_initNaviStatsFromNaviId);
    LR = return_address;
}

/*
 * initNaviStatsFromNaviId(r0 = stats_struct_x64, r1 = navi_id) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next initNaviStatsFromNaviId(void) {
    initNaviStatsFromNaviId_typed(R0, R1);
    return DONE;
}

/* ── battle_runAllianceHook ── */
/*
 * battle_runAllianceHook: Clears ObjectFlags1 bit 0x20000 on the battle object, then bx-calls a function
 * pointer from a 13-entry ARM table at off_8013C70 indexed by the object's alliance byte, returning the
 * handler's result.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08013C4E-08013CA4
 * THUMB, bn6f asm00_2.s:12434). Contract: inputs r3 r4 r5 r7 r8 r9 r10 r11 r12 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_runAllianceHook_typed) */
static Next L_battle_runAllianceHook(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08013C4E: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 08013C50: ldr r0, dword_8013CC0 // =0x20000 */
    r0 = 0x20000;
    /* 08013C52: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x8013C56 | 1u;
        CALL_LEAF(object_clearFlag, 0x8013C56);
        SYNC_CHECK(0x8013C56, R4, R6);
        lr = LR;
        RET_ASSERT(0x8013C56);
    }
    /* 08013C56: mov r1, #0x29 */
    r1 = 0x29;
    /* 08013C58: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R4, R6) LR = (u32)0x8013C5C | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8013C5C);
        SYNC_CHECK(0x8013C5C, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8013C5C);
    }
    /* 08013C5C: mov r6, r0 */
    r6 = ADDS(r0, 0);
    /* 08013C5E: lsl r6, r6, #2 */
    {
        u32 t = (r6 << 2);
        c = ((r6 >> 30) & 1);
        r6 = t;
    }
    nz = r6;
    /* 08013C60: ldr r1, off_8013C6C // =off_8013C70 */
    r1 = A_off_8013C70;
    /* 08013C62: ldr r1, [r6,r1] */
    r1 = LD32(r6 + r1);
    /* 08013C64: mov lr, pc */
    lr = 0x8013C68;
    /* 08013C66: bx r1 */
    {
        u32 x_ = r1;
        R1 = r1;
        R6 = r6;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r4 = R4;
        r6 = R6;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x8013C68, 0)) {
            RET_MISMATCH(0x8013C68);
        }
    }
    /* 08013C68: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r3, r4,
 * r5, r7, r8, r9, r11, r12, and LR is kept as GUEST_CALL keeps it
 */
static void battle_runAllianceHook_typed(u32 a3, u32 a4, u32 a5, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battle_runAllianceHook);
    LR = return_address;
}

/*
 * battle_runAllianceHook(r3 = a3, r4 = a4, r5 = a5, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) ->
 * nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_runAllianceHook(void) {
    battle_runAllianceHook_typed(R3, R4, R5, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── nullsub_28 ── */
/*
 * nullsub_28: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08013CA4-08013CC4 THUMB, bn6f asm00_2.s:12469). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_28_typed) */
static Next L_nullsub_28(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_08013CA4:;
    /* 08013CA4: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_28_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_28);
    LR = return_address;
}

/*
 * nullsub_28() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_28(void) {
    nullsub_28_typed();
    return DONE;
}

/* ── naviAi_changePanel_8013CC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_naviAi_changePanel_8013CC4(void) {
    return step_positive_rng().value;
}

PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

PanelChange break_panel_object_breakPanel_dup2(u32 panel_x, u32 panel_y);
/* generated wrapper: object_breakPanel_dup2 calls its typed function break_panel_object_breakPanel_dup2 directly (C values, no guest registers) */
static inline void call_object_breakPanel_dup2(u32 panel_x, u32 panel_y) {
    break_panel_object_breakPanel_dup2(panel_x, panel_y);
}

CrackPanelResult_object_crackPanelDup1 crack_panel_object_crackPanelDup1(u32 x, u32 y);
/* generated wrapper: object_crackPanelDup1 calls its typed function crack_panel_object_crackPanelDup1 directly (C values, no guest registers) */
static inline void call_object_crackPanelDup1(u32 x, u32 y) {
    crack_panel_object_crackPanelDup1(x, y);
}

u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_naviAi_changePanel_8013CC4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    NAVI_STAT_PANEL_CHANGE_TYPE = 0x12,   /* panel type the Navi turns panels into */
    NAVI_STAT_PANEL_CHANGE_CHANCE = 0x13, /* chance of doing so, in eighths */
    PANEL_CHANGE_ROLL_MASK = 7,           /* random roll from 0 to 7 */
    NEW_PANEL_BROKEN = 1,
    NEW_PANEL_CRACKED = 3
};

/* A player's Navi may alter the panel at (x, y), depending on its stats and a random roll. */
void try_change_navi_panel(u32 x, u32 y, BattleObject *battleObject) {
    AIData *aiData = battleObject->AIDataPtr;
    if (aiData->ActorType != ACTOR_TYPE_PLAYER) {
        return;
    }

    /* The Navi's panel change chance is measured in eighths. */
    u32 chance = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_PANEL_CHANGE_CHANCE);
    if (chance == 0) {
        return;
    }

    u32 roll = call_GetPositiveSignedRNG_naviAi_changePanel_8013CC4() & PANEL_CHANGE_ROLL_MASK;
    if (roll >= chance) {
        return;
    }

    u32 newType = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_PANEL_CHANGE_TYPE);
    PanelData *panel = panel_data_lookup(x, y).panelData;
    u32 oldType = panel->Type;

    /* Skip missing and broken panels. */
    if (oldType == 0 || oldType == 1) {
        return;
    }

    switch (newType) {
    case NEW_PANEL_BROKEN:
        call_object_breakPanel_dup2(x, y);
        return;
    case NEW_PANEL_CRACKED:
        call_object_crackPanelDup1(x, y);
        return;
    }

    set_panel_type_object_setPanelType(x, y, newType);

    /* Play the new panel's sound only when its type changes. */
    if (newType != oldType) {
        u32 sound = byte_8013D44[newType];
        if (sound != 0) {
            call_PlaySoundEffect_naviAi_changePanel_8013CC4(sound, newType);
        }
    }
}

Next naviAi_changePanel_8013CC4(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R7 = R1; /* the panel row, read by a handler reached while the panel type changes */
    try_change_navi_panel(R0, R1, G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_rollChargeShotOutcome_8013D5E ── */
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
RngStep advance_rng_GetRNG(void);

enum {
    OUTCOME_SLOTS = 16,
    OUTCOME_COUNT = 3,
    OUTCOME_1_CHANCES_STAT = 0x14, /* offset of outcome 1's chances in the navi stats; outcome 2's follow */
};

/* Roll 0, 1 or 2 for a battle object's navi: two navi stats give the chances in 16 of the
 * outcomes 1 and 2, and the rest is 0. (Chances above 16 in all overflowed the original's
 * table: docs/ORIGINAL_BUGS.md.) */
u32 roll_navi_stat_pick(BattleObject *battle_object) {
    u8 outcomes[OUTCOME_SLOTS] = {0};
    u32 filled = 0;

    for (u32 outcome = 1; outcome < OUTCOME_COUNT; outcome++) {
        u32 chances = read_alliance_navi_stat(battle_object, OUTCOME_1_CHANCES_STAT + outcome - 1).value;
        for (; chances != 0 && filled < OUTCOME_SLOTS; chances--) {
            outcomes[filled++] = outcome;
        }
    }
    return outcomes[advance_rng_GetRNG().result % OUTCOME_SLOTS];
}

/* battle_rollChargeShotOutcome_8013D5E(r5 = battle object) -> r0 = 0, 1 or 2 */
Next battle_rollChargeShotOutcome_8013D5E(void) {
    R0 = roll_navi_stat_pick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_naviAI_tick_8013DA0 ── */
BattlePauseQuery query_battle_paused(void);
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
u32 mark_used_action(BattleObject *battleObject);
u32 clear_counter_hit_chain(BattleObject *battle_object);
PositiveRngResult step_positive_rng(void);
NaviFieldResult set_mood_of_free_player(u32 alliance, u32 value, u32 version);
void navi_ai_set_default_flag2(BattleObject *object);
u32 ai_clear_counter_hit_chain_flag(BattleObject *battle_object);

/* Offsets in the Navi stats. */
enum { MOOD_BUG_LEVEL_STAT = 0x21, MOOD_BUG_STAT = 0x24, MOOD_FORM_STAT = 0x2C };

enum { MOOD_REROLL_FRAMES = 60, MOOD_CHANCES = 16, MOOD_NORMAL = 0, MOOD_FULL_SYNCHRO_OFF = 1, MOOD_DEFAULT_FLAG = 2 };

/* Pick a mood by chance that differs from the current one; from the normal mood it can also
 * become the first of the others. */
static u32 pick_next_mood(u32 current) {
    u32 mood = byte_8013E44[bios_divide(step_positive_rng().value, MOOD_CHANCES).remainder];
    return mood != current ? mood : current == MOOD_NORMAL;
}

/* One frame of the Navi whose mood changes by itself: once a second it gets a new mood. */
void update_navi_ai(BattleObject *object) {
    if (query_battle_paused().paused != 0) {
        return;
    }
    if (read_alliance_navi_stat(object, MOOD_BUG_STAT).value == 0 ||
        read_alliance_navi_stat(object, MOOD_BUG_LEVEL_STAT).value == 0) {
        return;
    }
    if (read_alliance_navi_stat(object, MOOD_FORM_STAT).value != 0) { /* a transformed Navi has no mood */
        mark_used_action(object);
        clear_counter_hit_chain(object);
        return;
    }

    AIData *ai_data = object->AIDataPtr;
    if (++ai_data->ActionRerollFrameCounter < MOOD_REROLL_FRAMES) {
        return;
    }
    ai_data->ActionRerollFrameCounter = 0;
    mark_used_action(object);
    clear_counter_hit_chain(object);

    u32 mood = pick_next_mood(ai_data->AiActionState);
    ai_data->AiActionState = mood;
    if (mood == MOOD_DEFAULT_FLAG) {
        navi_ai_set_default_flag2(object);
    } else if (mood == MOOD_FULL_SYNCHRO_OFF) {
        ai_clear_counter_hit_chain_flag(object);
    } else {
        set_mood_of_free_player(object->Alliance, dword_8013E54[mood], 0);
    }
}

/* battle_naviAI_tick_8013DA0(r5 = battle object) */
Next battle_naviAI_tick_8013DA0(void) {
    update_navi_ai(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchNaviBattleEffectHandler_8013E58 ── */
/* Battle-effect dispatcher (battle_dispatchNaviBattleEffectHandler_8013E58).
 * Reads the battle-effect byte from the NAVI stats of the object's alliance and
 * runs the matching effect handler on the object. */

u32 get_battle_effects_GetBattleEffects(void);
u32 get_battle_mode(void);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
RngStep advance_rng_GetRNG(void);
void nullsub_45_body(void);
void start_invisible_object_12c(BattleObject *object);
void give_invulnerability_5sec(BattleObject *battle_object);
void apply_blind_status(BattleObject *object);
void set_status_effect_timer(BattleObject *object);
CollisionData *spawn_invisible_object_600(BattleObject *owner);
u32 grant_long_invulnerability(BattleObject *r5);
CollisionData *apply_blind(BattleObject *object);
u32 init_status_effect_timer(BattleObject *battleObject);

enum {
    SKIP_MODE_CHECK_EFFECT = 0x8,   /* battle-effects bit */
    NAVI_STAT_BATTLE_EFFECT = 0x1A, /* NaviStats byte that selects the effect */

    /* effect indices, in handler table order */
    EFFECT_NONE = 0,
    EFFECT_INVISIBLE = 1,
    EFFECT_INVULNERABLE = 2,
    EFFECT_BLIND = 3,
    EFFECT_STATUS_TIMER = 4,
    EFFECT_INVISIBLE_LONG = 5,
    EFFECT_INVULNERABLE_LONG = 6,
    EFFECT_BLIND_LONG = 7,
    EFFECT_STATUS_TIMER_LONG = 8,

    /* stat values that pick one effect of a group at random */
    EFFECT_RANDOM_SHORT = 9,
    EFFECT_RANDOM_LONG = 10,
    RANDOM_EFFECT_MASK = 3 /* each group holds four effects */
};

/* Effect index for the stat value. The two "random" values choose within the
 * short or the long group; any other value is the index itself. */
static u32 pick_handler_index(u32 effect) {
    if (effect == EFFECT_RANDOM_SHORT) {
        return (advance_rng_GetRNG().result & RANDOM_EFFECT_MASK) + EFFECT_INVISIBLE;
    }
    if (effect == EFFECT_RANDOM_LONG) {
        return (advance_rng_GetRNG().result & RANDOM_EFFECT_MASK) + EFFECT_INVISIBLE_LONG;
    }
    return effect;
}

/* Runs the handler of one battle effect on the object. */
static void apply_battle_effect(u32 index, BattleObject *battle_object) {
    switch (index) {
    case EFFECT_NONE:
        nullsub_45_body();
        break;
    case EFFECT_INVISIBLE:
        start_invisible_object_12c(battle_object);
        break;
    case EFFECT_INVULNERABLE:
        give_invulnerability_5sec(battle_object);
        break;
    case EFFECT_BLIND:
        apply_blind_status(battle_object);
        break;
    case EFFECT_STATUS_TIMER:
        set_status_effect_timer(battle_object);
        break;
    case EFFECT_INVISIBLE_LONG:
        spawn_invisible_object_600(battle_object);
        break;
    case EFFECT_INVULNERABLE_LONG:
        grant_long_invulnerability(battle_object);
        break;
    case EFFECT_BLIND_LONG:
        apply_blind(battle_object);
        break;
    case EFFECT_STATUS_TIMER_LONG:
        init_status_effect_timer(battle_object);
        break;
    default: /* past the handler table: not a valid effect */
        break;
    }
}

void run_battle_effect_handler(BattleObject *battle_object) {
    u32 effects = get_battle_effects_GetBattleEffects();
    /* The mode is only queried without this effect bit; its value changes nothing. */
    if ((effects & SKIP_MODE_CHECK_EFFECT) == 0) {
        get_battle_mode();
    }

    u32 effect = get_alliance_navi_stats_byte(battle_object, NAVI_STAT_BATTLE_EFFECT);
    apply_battle_effect(pick_handler_index(effect), battle_object);
}

/* battle_dispatchNaviBattleEffectHandler_8013E58(r5 = battle object) -> handler's results (no results of its own) */
Next battle_dispatchNaviBattleEffectHandler_8013E58(void) {
    u32 saved_r4 = R4;
    run_battle_effect_handler(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── nullsub_45 ── */
/* nullsub_45 (08013EC0): empty routine. Does nothing and returns to the caller.
 * Original: mov pc, lr. No registers are read, written, or preserved. */
void nullsub_45_body(void) {
    /* Intentionally empty. */
}

/* nullsub_45(lr = return address) -> no results */
Next nullsub_45(void) {
    nullsub_45_body();
    RETURN_TO_CALLER();
}

/* ── battle_applyNaviInvisibilityEffect_8013EC2 ── */
void start_object_invisible(u32 timer, BattleObject *object);

/* How long the navi effect keeps the object invisible. */
enum { NAVI_INVISIBILITY_FRAMES = 0x12C };

/* Turn the given battle object invisible for the navi effect's fixed length of time. */
void start_invisible_object_12c(BattleObject *object) {
    start_object_invisible(NAVI_INVISIBILITY_FRAMES, object);
}

/* Makes the current battle object invisible for a fixed length of time (navi battle effect). */
Next battle_applyNaviInvisibilityEffect_8013EC2(void) {
    start_invisible_object_12c(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_giveInvulnerability5sec ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);
/* generated wrapper: object_setInvulnerableTime calls its typed function set_invulnerable_time_object_setInvulnerableTime directly (C values, no guest registers) */
static inline void call_object_setInvulnerableTime(u32 frames, BattleObject *obj) {
    set_invulnerable_time_object_setInvulnerableTime(obj, (u16)frames);
}

/* 300 frames: five seconds at 60 frames per second. */
#define INVULNERABLE_5_SEC_FRAMES 300

/* Make the battle object (r5) invulnerable for five seconds. */
void give_invulnerability_5sec(BattleObject *battle_object) {
    call_object_setInvulnerableTime(INVULNERABLE_5_SEC_FRAMES, battle_object);
}

/* object_giveInvulnerability5sec(r5 = battle object) */
Next object_giveInvulnerability5sec(void) {
    give_invulnerability_5sec(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyBlindStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2_battle_applyBlindStatus(u32 flagsToSet, BattleObject *battleObject) {
    object_setFlag2_update(flagsToSet, battleObject);
}

#define BLIND_DURATION_FRAMES 300 /* 5 seconds at 60 fps */
#define BLIND_STATUS_FLAG     0x20

/* Blind a battle object: start its blind timer, then raise the matching status flag. */
void apply_blind_status(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;

    collision->BlindTimer = BLIND_DURATION_FRAMES;
    call_object_setFlag2_battle_applyBlindStatus(BLIND_STATUS_FLAG, object);
}

/* battle_applyBlindStatus(r5 = battle object) */
Next battle_applyBlindStatus(void) {
    apply_blind_status(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setStatusEffectTimer_8013EE6 ── */
#define STATUS_EFFECT_DURATION 0x12C /* 300 frames */

/* Set the timer for the object's current status effect to 300 frames. */
void set_status_effect_timer(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    collision->StatusEffectTimer = STATUS_EFFECT_DURATION;
}

/* battle_setStatusEffectTimer_8013EE6(r5 = battle object) */
Next battle_setStatusEffectTimer_8013EE6(void) {
    set_status_effect_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnInvisibleObjectForOwner_8013EF0 ── */
CollisionData *make_object_invisible(u32 timer, BattleObject *object);

enum {
    OWNER_INVISIBLE_FRAMES = 600 /* invisibility countdown given to the owner */
};

/* Start an invisible battle object on behalf of `owner`: it turns invisible for the countdown.
 * Returns the collision data that make_object_invisible hands back. */
CollisionData *spawn_invisible_object_600(BattleObject *owner) {
    return make_object_invisible(OWNER_INVISIBLE_FRAMES, owner);
}

/* battle_spawnInvisibleObjectForOwner_8013EF0(owner object) -> collision data; the saved spawn parameter is preserved */
Next battle_spawnInvisibleObjectForOwner_8013EF0(void) {
    u32 saved_r4 = R4;
    R1 = (u32)(uintptr_t)spawn_invisible_object_600(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_grantLongInvulnerability_8013EFA ── */
void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);

enum { LONG_INVULNERABILITY_FRAMES = 0x258 };

/* Grant the long invulnerability window to the battle object.
 * The callers discard the result. */
u32 grant_long_invulnerability(BattleObject *battle_object) {
    set_invulnerable_time_object_setInvulnerableTime(battle_object, LONG_INVULNERABILITY_FRAMES);
    return 0;
}

Next battle_grantLongInvulnerability_8013EFA(void) {
    grant_long_invulnerability(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setBlind ── */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);

enum {
    BLIND_TIMER_FRAMES = 600, /* how long the blindness lasts */
    BLIND_FLAG = 0x20         /* "blind" bit in the object's flags 2 word */
};

/* Blind this battle object: start its blind timer, then set its blind flag.
 * Returns the collision data that the flag update worked on. */
CollisionData *apply_blind(BattleObject *object) {
    object->CollisionDataPtr->BlindTimer = BLIND_TIMER_FRAMES;
    return object_setFlag2_update(BLIND_FLAG, object).collisionData;
}

Next battle_setBlind(void) {
    CollisionData *collision = apply_blind(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setStatusEffectTimer600_8013F14 ── */
/* Set the status effect timer of a battle object's collision data to 0x258. */
#define STATUS_EFFECT_TIMER_INIT 0x258

u32 init_status_effect_timer(BattleObject *battleObject) {
    CollisionData *collisionData = battleObject->CollisionDataPtr;
    collisionData->StatusEffectTimer = STATUS_EFFECT_TIMER_INIT;
    return (uintptr_t)collisionData;
}

Next battle_setStatusEffectTimer600_8013F14(void) {
    init_status_effect_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── handlePanelDamage_8013F1E ── */
u32 get_object_flags2(BattleObject *object);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void apply_status_effect_50(BattleObject *object);
void apply_collision_status_effect_22(BattleObject *object);
NaviCounterIncrement increment_navi_stats_counter(BattleObject *battle_object);

enum {
    /* ObjectFlags2 bits: the object reacts to dealing panel damage if either is set */
    PANEL_DAMAGE_REACTION_FLAGS = 0x104,
    /* NaviStats byte that selects the panel-damage handler */
    NAVI_STAT_PANEL_DAMAGE_HANDLER = 0x16,
};

/* Panel-damage handlers, in jump table order. */
enum {
    DAMAGE_HANDLER_NONE = 0,
    DAMAGE_HANDLER_STATUS_EFFECT_50 = 1,
    DAMAGE_HANDLER_STATUS_EFFECT_22 = 2,
    DAMAGE_HANDLER_NAVI_STATS_COUNTER = 3,
};

/* Run the damage handler selected by the alliance's NaviStats byte. */
static void dispatch_damage_handler(BattleObject *obj, u32 handler_index) {
    switch (handler_index) {
    case DAMAGE_HANDLER_NONE:
        break;
    case DAMAGE_HANDLER_STATUS_EFFECT_50:
        apply_status_effect_50(obj);
        break;
    case DAMAGE_HANDLER_STATUS_EFFECT_22:
        apply_collision_status_effect_22(obj);
        break;
    case DAMAGE_HANDLER_NAVI_STATS_COUNTER:
        increment_navi_stats_counter(obj);
        break;
    default: /* outside the table */
        break;
    }
}

/* If this navi dealt panel damage this hit, run its per-team damage handler
 * (and stamp the AI "did damage" latch). Called once per successful hit. */
void handle_panel_damage(BattleObject *obj) {
    if (!(get_object_flags2(obj) & PANEL_DAMAGE_REACTION_FLAGS)) {
        return;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->FlagsFromCollision == 0) {
        return;
    }

    /* Sum the three panel-damage slots (each holds two targets' damage).
     * The words start at the first halfword slot, so they are not word-aligned. */
    Rec_handle_panel_damage_dmg_base *damage = (Rec_handle_panel_damage_dmg_base *)&collision->PanelDamage1;
    u32 total = damage->unk_00 + damage->unk_04 + damage->unk_08;
    if (total == 0) {
        return;
    }

    AIData *ai = obj->AIDataPtr;

    /* Update the AI's "we hit something" latch:
     *   normal path  -> reset to 0
     *   anim-locked  -> set to 1, unless it's already set (then bail) */
    if (obj->PreventAnim == 0) {
        ai->PanelDamageReactionFlag = 0;
    } else {
        if (ai->PanelDamageReactionFlag != 0) {
            return;
        }
        ai->PanelDamageReactionFlag = 1;
    }

    dispatch_damage_handler(obj, get_alliance_navi_stats_byte(obj, NAVI_STAT_PANEL_DAMAGE_HANDLER));
}

Next handlePanelDamage_8013F1E(void) {
    handle_panel_damage(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── nullsub_46 ── */
/* nullsub_46: 08013F80-08013F82 THUMB, bn6f asm00_2.s:12495
 * Empty stub. Callers use it as a no-op hook; it does nothing and returns to its caller. */
static void nullsub_46_body(void) {
}

/* nullsub_46(void): returns to the caller. Inputs: lr. Outputs: none. */
Next nullsub_46(void) {
    nullsub_46_body();
    RETURN_TO_CALLER();
}

/* ── object_applyStatusEffect50 ── */
void set_collision_status_effect_final(BattleObject *object, u8 statusEffect);

enum {
    APPLIED_STATUS_EFFECT = 0x32, /* the status effect (50) this function applies */
};

/* object_applyStatusEffect50: apply status effect 50 to the object by storing it
 * as the final status effect in the object's collision data. */
void apply_status_effect_50(BattleObject *object) {
    set_collision_status_effect_final(object, APPLIED_STATUS_EFFECT);
}

/* object_applyStatusEffect50(r5 = object) */
Next object_applyStatusEffect50(void) {
    apply_status_effect_50(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setCollisionStatusEffect22 ── */
void set_collision_status_effect_final(BattleObject *object, u8 statusEffect);

enum {
    HELPER_STATUS_EFFECT = 0x22 /* the collision status effect this helper applies */
};

/* Apply this helper's fixed status effect to the object's collision data. */
void apply_collision_status_effect_22(BattleObject *object) {
    set_collision_status_effect_final(object, HELPER_STATUS_EFFECT);
}

/* battle_setCollisionStatusEffect22: 08013F8C-08013F96 THUMB, bn6f asm00_2.s:12927
 * inputs: r5 lr   outputs: lr */
Next battle_setCollisionStatusEffect22(void) {
    apply_collision_status_effect_22(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_incrementNaviStatsCounter ── */
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
NaviStatsAddr write_navi_stats_byte(BattleObject *battle_object, u32 offset, u8 value);

/* Navi stats byte that this routine counts up, and the highest value it may reach. */
#define NAVI_STAT_COUNTER_OFFSET 0x18
#define NAVI_STAT_COUNTER_MAX    7

/* Add 1 to the counter in the battle navi stats of the object's alliance, capped at
 * NAVI_STAT_COUNTER_MAX. */
NaviCounterIncrement increment_navi_stats_counter(BattleObject *battle_object) {
    u32 count = read_alliance_navi_stat(battle_object, NAVI_STAT_COUNTER_OFFSET).value + 1;

    if (count > NAVI_STAT_COUNTER_MAX) {
        return (NaviCounterIncrement){count, count};
    }
    NaviStatsAddr stored = write_navi_stats_byte(battle_object, NAVI_STAT_COUNTER_OFFSET, count);
    return (NaviCounterIncrement){count, (uintptr_t)stored.entry_address};
}

/* battle_incrementNaviStatsCounter(r5 = battle object) -> r0, flags of the cap compare */
Next battle_incrementNaviStatsCounter(void) {
    NaviCounterIncrement step = increment_navi_stats_counter(G(BattleObject, R5));
    R0 = step.result;
    SET_FLAGS_CMP(step.count, NAVI_STAT_COUNTER_MAX);
    RETURN_TO_CALLER();
}

/* ── battle_RollNaviStatChance_8013FAE ── */
/* Navi stat chance: the NaviStats byte read for the roll (chance), and the
 * mask that turns the GetRNG value into a d8 roll (0..7). */
enum {
    NAVI_STAT_CHANCE_BYTE = 0x11, /* NaviStats byte: chance stat */
    NAVI_STAT_ROLL_MASK = 7,      /* d8: roll 0..7 */
};

/* Result of the chance roll, plus the two RNG working values the function
 * leaves behind (unchanged from entry when no roll is made). */

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
RngStep advance_rng_GetRNG(void);

/* battle_RollNaviStatChance_8013FAE: 08013FAE-08013FD0 THUMB, bn6f asm00_2.s:12545
 *
 * Looks up the chance stat of the battle object's side. A stat of 0 gives no
 * chance (result 0). Otherwise roll 0..7 and succeed (result 1) when the roll
 * is at most stat - 1, compared as signed values. */
NaviStatRoll navi_stat_chance_roll(BattleObject *battle_object, u32 rng_shifted, u32 rng_sign_bit) {
    u8 chance = get_alliance_navi_stats_byte(battle_object, NAVI_STAT_CHANCE_BYTE);

    /* No chance stat: the roll never succeeds and the RNG is not advanced. */
    if (chance == 0) {
        return (NaviStatRoll){0, rng_shifted, rng_sign_bit};
    }

    RngStep step = advance_rng_GetRNG();
    s32 roll = step.result & NAVI_STAT_ROLL_MASK;

    return (NaviStatRoll){roll <= chance - 1, step.shifted, step.signBit};
}

/* 08013FAE: push {r4,lr} ... pop {r4,pc}
 * Input: the battle object. Output: the result and the RNG working values. */
Next battle_RollNaviStatChance_8013FAE(void) {
    NaviStatRoll roll = navi_stat_chance_roll(G(BattleObject, R5), R2, R3);
    R0 = roll.success;
    R3 = roll.rng_sign_bit;
    RETURN_TO_CALLER();
}

/* ── battle_damagePlayerLeave1HP_8013FD0 ── */
PlayerSearch search_player_actor(u32 alliance, u32 version);
u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    NAVI_STAT_HIT_DAMAGE_OFFSET = 0x54, /* byte offset of the damage amount in the navi stats */
    HIT_SOUND_PARAM = 0                 /* second argument of the hit sound request */
};

/* Damage the alliance's player by its navi stat amount, leaving at least 1 HP, and play the hit sound.
 * version is set from the last find_player_actor call; it stays as it is when there is none. */
void damage_player_leave_1hp_with_version(u32 alliance, u32 *version) {
    PlayerSearch player_search = search_player_actor(alliance, *version);
    *version = player_search.version;
    BattleObject *player = player_search.found.actor;
    if (player == NULL) {
        return;
    }

    u32 damage = navi_stats_hword_for_object(player, NAVI_STAT_HIT_DAMAGE_OFFSET);
    if (damage == 0) {
        return;
    }

    u32 current_hp = player->HP;
    if (current_hp <= damage) {
        damage = current_hp - 1;
    }

    subtract_object_hp(player, damage);
    play_sound_effect(SOUND_HIT_6B, HIT_SOUND_PARAM);
}

/* The same for callers that do not need version. */
void damage_player_leave_1hp(u32 alliance) {
    u32 version = 0;
    damage_player_leave_1hp_with_version(alliance, &version);
}

Next battle_damagePlayerLeave1HP_8013FD0(void) {
    u32 saved_r5 = R5;
    damage_player_leave_1hp_with_version(R0, &R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_applyNaviStatDamageTick_8013FF8 ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);

enum { NAVI_STAT_DAMAGE_TICK = 0x3D };

/* Apply the damage tick configured for the object's alliance, never taking HP below 1. */
void navi_stat_damage_tick(BattleObject *object, BattleObject *object_addr) {
    u32 tickDamage = get_alliance_navi_stats_byte(object_addr, NAVI_STAT_DAMAGE_TICK);
    if (tickDamage == 0) {
        return;
    }

    s32 hp = object->HP;
    if (hp == 1) {
        return;
    }

    /* The full tick applies only if HP stays above zero; otherwise leave 1 HP. */
    s32 damageThreshold = tickDamage - 1;
    u32 damage;
    if (hp > damageThreshold) {
        damage = tickDamage;
    } else {
        damage = hp - 1;
    }

    subtract_object_hp(object_addr, damage);
}

Next battle_applyNaviStatDamageTick_8013FF8(void) {
    navi_stat_damage_tick(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsIndexGivenCurPETNavi ── */
/* Index into CurPETNaviToNaviStatsIndexTable for the given PET navi.
 * Megaman maps to stats index 0; every other navi maps to index 1. */
u32 get_navi_stats_index(u32 pet_navi) {
    /* ROM byte table indexed by PET navi (bn6f declares no typed array for it) */
    return CurPETNaviToNaviStatsIndexTable[pet_navi];
}

/* GetNaviStatsIndexGivenCurPETNavi(r0 = pet navi) -> r0 = stats index */
Next GetNaviStatsIndexGivenCurPETNavi(void) {
    R0 = get_navi_stats_index(R0);
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsAddrGivenCurPETNavi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi_GetNaviStatsAddrGivenCurPETNavi(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* Each CurPET Navi's stats entry is 100 bytes, indexed through the NaviStatsIndex lookup. */
#define NAVI_STATS_ENTRY_SIZE 100u

/* Returns the address of the stats entry for the current PET Navi. The index lookup runs
 * first, then the stats table pointer is read from the Toolkit. */
u32 navi_stats_addr_for_cur_pet_navi(u32 cur_pet_navi) {
    u32 stats_index = call_GetNaviStatsIndexGivenCurPETNavi_GetNaviStatsAddrGivenCurPETNavi(cur_pet_navi);
    u32 stats_table_base = (u32)eToolkit.NaviStatsPtr;
    return stats_table_base + stats_index * NAVI_STATS_ENTRY_SIZE;
}

/* GetNaviStatsAddrGivenCurPETNavi(r0 = cur PET Navi) -> r0 */
Next GetNaviStatsAddrGivenCurPETNavi(void) {
    R0 = navi_stats_addr_for_cur_pet_navi(R0);
    RETURN_TO_CALLER();
}

/* ── battle_playerHPRegenTick_8014040 ── */
FindPlayerResult find_player_actor(u32 alliance);
u32 get_battle_effects_GetBattleEffects(void);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);
void object_add_hp(BattleObject *object, s32 amount);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Battle-side constants used by the HP regeneration tick. */
enum {
    BATTLE_EFFECT_NO_HP_REGEN = 0x8,       /* effect bit: regeneration is blocked */
    NAVI_STAT_REGEN_ENABLED_OFFSET = 0x36, /* navi stat byte: regeneration enabled flag */
    NAVI_STAT_HP_OFFSET = 0x3E,            /* navi stat halfword: HP */
    HP_REGEN_ENABLED = 1,                  /* enabled-flag value that allows regeneration */
    HP_REGEN_DIVISOR = 10,                 /* heal is ceil(HP / 10) */
    HEAL_EFFECT_SPAWN_PARAM = 6,           /* spawn parameter for the heal effect */
};

/* One regeneration tick for the player: unless the battle forbids it or the navi has no regeneration, the
 * player gains a tenth of the navi's HP stat, rounded up, with the heal effect and its sound. Returns the heal effect's Z
 * position if the player healed, else unchangedValue. */
u32 regenerate_player_hp(BattleObject *player, u32 unchangedValue) {
    if ((get_battle_effects_GetBattleEffects() & BATTLE_EFFECT_NO_HP_REGEN) != 0 ||
        get_alliance_navi_stats_byte(player, NAVI_STAT_REGEN_ENABLED_OFFSET) != HP_REGEN_ENABLED) {
        return unchangedValue;
    }

    u32 naviHp = navi_stats_hword_for_object(player, NAVI_STAT_HP_OFFSET);
    object_add_hp(player, (s32)(naviHp + HP_REGEN_DIVISOR - 1) / HP_REGEN_DIVISOR);

    u32 effectY = player->YCoord;
    u32 effectZ = player->ZCoord;
    spawn_effect_object_0(player->XCoord, effectY, effectZ, HEAL_EFFECT_SPAWN_PARAM);
    play_sound_effect(SOUND_UNK_8A, effectY);
    return effectZ;
}

/* battle_playerHPRegenTick_8014040(r0 = alliance) -> r3 */
Next battle_playerHPRegenTick_8014040(void) {
    u32 savedR4 = R4, savedR5 = R5;
    BattleObject *player = find_player_actor(R0).actor;
    R5 = (uintptr_t)player; /* the effect spawner finds the player in r5, as in the original */
    R3 = regenerate_player_hp(player, R3);
    R4 = savedR4, R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_resetNaviBattleState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battle_resetNaviBattleState(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
/* generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function set_navi_stats_byte_for_object directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_resetNaviBattleState(
    u32 offset, u32 value, BattleObject *battle_object) {
    set_navi_stats_byte_for_object(battle_object, offset, (u8)value);
}

u32 no_custom_plus_status(void);
/* generated wrapper: battle_IsNoCustomPlusActive_80107C0 calls its typed function no_custom_plus_status directly (C values, no guest registers) */
static inline u32 call_battle_IsNoCustomPlusActive_80107C0_battle_resetNaviBattleState(void) {
    return no_custom_plus_status();
}

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
/* generated wrapper: object_updateCollisionData calls its typed function update_collision_data directly (C values, no guest registers) */
static inline void call_object_updateCollisionData_battle_resetNaviBattleState(u32 self_table_arg, u32 target_table_arg,
                                                                               u32 hit_modifier_base,
                                                                               BattleObject *obj) {
    update_collision_data(obj, hit_modifier_base, self_table_arg, target_table_arg);
}

enum {
    /* NaviStats byte offsets */
    STAT_SKIP_BATTLE_RESET = 0x29, /* nonzero: leave the navi's state alone */
    STAT_KEEP_LEFT_ABILITY = 0x2C, /* nonzero: leave the AI data's B+Left ability alone */
    STAT_CLEARED_WITH_FLAG_BIT17 = 0x23,
    STAT_CLEARED_AFTER_COLLISION = 0x1B,
    STAT_CLEARED_WITH_FLAG_BIT18 = 0x1D,
    STAT_CLEARED_WITH_FLAG_BIT4 = 0x1C,
    STAT_SET_TO_NONE = 0x07,

    STAT_NONE = 0xFF,
    ABILITY_UNSET = 0xFF,

    /* collision type table arguments for the refresh */
    SELF_COLLISION_ARG = 1,
    TARGET_COLLISION_ARG = 2
};

/* battle_resetNaviBattleState: clears the navi's battle-start state on the battle object.
 * Does nothing if the skip-reset stat is nonzero; skips the AI-data write if the keep-ability stat is nonzero. */
void reset_navi_battle_state(BattleObject *battleObject) {
    if (get_alliance_navi_stats_byte(battleObject, STAT_SKIP_BATTLE_RESET) != 0) {
        return;
    }

    call_object_clearFlag_battle_resetNaviBattleState(1u << 17, battleObject);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_resetNaviBattleState(STAT_CLEARED_WITH_FLAG_BIT17, 0,
                                                                                     battleObject);
    call_object_clearFlag_battle_resetNaviBattleState(1u << 5, battleObject);

    /* The collision update takes the result of the custom-plus check as its hit modifier base. */
    u32 customPlusStatus = call_battle_IsNoCustomPlusActive_80107C0_battle_resetNaviBattleState();
    call_object_updateCollisionData_battle_resetNaviBattleState(SELF_COLLISION_ARG, TARGET_COLLISION_ARG,
                                                                customPlusStatus, battleObject);

    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_resetNaviBattleState(STAT_CLEARED_AFTER_COLLISION, 0,
                                                                                     battleObject);
    call_object_clearFlag_battle_resetNaviBattleState(1u << 18, battleObject);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_resetNaviBattleState(STAT_CLEARED_WITH_FLAG_BIT18, 0,
                                                                                     battleObject);
    call_object_clearFlag_battle_resetNaviBattleState(1u << 4, battleObject);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_resetNaviBattleState(STAT_CLEARED_WITH_FLAG_BIT4, 0,
                                                                                     battleObject);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_resetNaviBattleState(STAT_SET_TO_NONE, STAT_NONE,
                                                                                     battleObject);

    if (get_alliance_navi_stats_byte(battleObject, STAT_KEEP_LEFT_ABILITY) != 0) {
        return;
    }

    /* Mark the AI data's left ability as unset. */
    AIData *aiData = battleObject->AIDataPtr;
    aiData->BLeftAbility = ABILITY_UNSET;
}

Next battle_resetNaviBattleState(void) {
    reset_navi_battle_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearNaviFlagsAndStats_80140EE ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
u32 no_custom_plus_status(void);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
void run_transformation_handler(BattleObject *battle_object);

enum {
    /* navi stats read and written here, by their place in NaviStats */
    NAVI_STAT_B_LEFT_ABILITY = 0x07,
    NAVI_STAT_FLOAT_SHOES = 0x1B,
    NAVI_STAT_AIR_SHOES = 0x1C,
    NAVI_STAT_SUPER_ARMOR = 0x23,
    NAVI_STAT_NAVI_INDEX = 0x29,
    NAVI_STAT_TRANSFORMATION_battle_clearNaviFlagsAndStats_80140EE = 0x2C,

    /* object flags that go with those abilities */
    OBJ_FLAG_AIR_SHOES = 0x10,
    OBJ_FLAG_FLOAT_SHOES = 0x20,
    OBJ_FLAG_SUPER_ARMOR = 0x20000,

    CLEARED_SELF_COLLISION = 1, /* entries of the collision tables the object gets */
    CLEARED_TARGET_COLLISION = 2,
    NO_LEFT_ABILITY_battle_clearNaviFlagsAndStats_80140EE = 0xFF
};

/* For a side that plays MegaMan (navi index 0): take away the object's super armor, float shoes, air
 * shoes and left ability, in its flags, its collision data and the navi stats, then run the
 * transformation handler. Another navi keeps everything. */
void finish_battle_object(BattleObject *object) {
    if (get_alliance_navi_stats_byte(object, NAVI_STAT_NAVI_INDEX) != 0) {
        return;
    }

    clear_object_flags(OBJ_FLAG_SUPER_ARMOR, object);
    set_navi_stats_byte_for_object(object, NAVI_STAT_SUPER_ARMOR, 0);

    clear_object_flags(OBJ_FLAG_FLOAT_SHOES, object);
    refresh_collision_data(object, no_custom_plus_status(), CLEARED_SELF_COLLISION, CLEARED_TARGET_COLLISION);
    set_navi_stats_byte_for_object(object, NAVI_STAT_FLOAT_SHOES, 0);

    clear_object_flags(OBJ_FLAG_AIR_SHOES, object);
    set_navi_stats_byte_for_object(object, NAVI_STAT_AIR_SHOES, 0);

    set_navi_stats_byte_for_object(object, NAVI_STAT_B_LEFT_ABILITY,
                                   NO_LEFT_ABILITY_battle_clearNaviFlagsAndStats_80140EE);
    if (get_alliance_navi_stats_byte(object, NAVI_STAT_TRANSFORMATION_battle_clearNaviFlagsAndStats_80140EE) == 0) {
        object->AIDataPtr->BLeftAbility = NO_LEFT_ABILITY_battle_clearNaviFlagsAndStats_80140EE;
    }

    run_transformation_handler(object);
}

/* battle_clearNaviFlagsAndStats_80140EE(r5 = battle object) */
Next battle_clearNaviFlagsAndStats_80140EE(void) {
    u32 saved_r5 = R5, saved_r6 = R6;
    finish_battle_object(G(BattleObject, R5));
    R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── getCurNaviStatTier_8014150 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_getCurNaviStatTier_8014150(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

/* Stat IDs passed to GetCurPETNaviStatsByte. */
#define NAVI_STAT_TIER_HIGH 0x38
#define NAVI_STAT_TIER_MID  0x37

enum {
    NAVI_TIER_BASE = 0,
    NAVI_TIER_MID = 1,
    NAVI_TIER_HIGH = 2,
};

/* Return the highest unlocked stat tier for the current PET Navi. */
u32 current_navi_stat_tier(void) {
    u32 navi = call_GetCurPETNavi_getCurNaviStatTier_8014150();
    if (call_GetCurPETNaviStatsByte(navi, NAVI_STAT_TIER_HIGH) != 0) {
        return NAVI_TIER_HIGH;
    }

    navi = call_GetCurPETNavi_getCurNaviStatTier_8014150();
    if (call_GetCurPETNaviStatsByte(navi, NAVI_STAT_TIER_MID) != 0) {
        return NAVI_TIER_MID;
    }

    return NAVI_TIER_BASE;
}

Next getCurNaviStatTier_8014150(void) {
    R0 = current_navi_stat_tier();
    RETURN_TO_CALLER();
}

/* ── battle_applyNaviStatTableEntry_8014178 ── */
/* Typed function of GetBattleNaviStatsByte: returns the stat byte. */
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);

/* generated wrapper of the game function it calls (tools/abi/gen.py) */
void battle_setEnemyCount(u16 enemyCount);
/* generated wrapper: battle_setEnemyCountFromNaviStats_801DF8C calls its typed function battle_setEnemyCount directly (C values, no guest registers) */
static inline void call_battle_setEnemyCountFromNaviStats_801DF8C(u32 enemyCount) {
    battle_setEnemyCount((u16)enemyCount);
}

enum {
    NAVI_STAT_SLOT_KIND = 8,      /* NaviStats offset read for both stat slots */
    ENEMY_COUNT_TABLE_COLUMNS = 3 /* row width of the enemy count table */
};

/* Looks up the enemy count for the current Navi stat pair in a 3-column table
 * and passes it to battle_setEnemyCountFromNaviStats_801DF8C.
 * Index = row_stat * 3 + column_stat, where column_stat is the stat byte of
 * side 0 and row_stat the stat byte of side 1. */
void apply_navi_stat_table_entry(void) {
    u32 column_stat = get_navi_stats_byte_GetBattleNaviStatsByte(0, NAVI_STAT_SLOT_KIND);
    u32 row_stat = get_navi_stats_byte_GetBattleNaviStatsByte(1, NAVI_STAT_SLOT_KIND);
    u32 table_index = row_stat * ENEMY_COUNT_TABLE_COLUMNS + column_stat;
    /* ROM table of enemy counts (0x10/0x20/0x40), bn6f has no typed array for it */
    u32 enemy_count = byte_80141A0[table_index];
    call_battle_setEnemyCountFromNaviStats_801DF8C(enemy_count);
}

Next battle_applyNaviStatTableEntry_8014178(void) {
    apply_navi_stat_table_entry();
    RETURN_TO_CALLER();
}

/* ── SetBeastOutCounterTo3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
typedef struct {
    u32 first;
    u32 second;
    u32 third;
} call_SetCurPETNaviStatsByte_result;
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline call_SetCurPETNaviStatsByte_result call_SetCurPETNaviStatsByte(u32 navi_arg, u32 offset, u32 value) {
    NaviStatsSlot result = store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
    return (call_SetCurPETNaviStatsByte_result){offset, value, (u32)(uintptr_t)result.entry};
}

/* Beast Out turn limit: the counter is re-armed to this many turns. */
enum { BEAST_OUT_TURN_LIMIT = 3 };

/* SetBeastOutCounterTo3 (080141AC): set the current PET navi's beast-out counter to 3.
 * Returns the results of SetCurPETNaviStatsByte: first, second, third. */

BeastOutCounterResult set_beast_out_counter_to_3_SetBeastOutCounterTo3(void) {
    /* offsetof names the BeastOutCounter member of the NaviStats record */
    u32 current_navi = call_GetCurPETNavi();
    call_SetCurPETNaviStatsByte_result stored =
        call_SetCurPETNaviStatsByte(current_navi, offsetof(NaviStats, BeastOutCounter), BEAST_OUT_TURN_LIMIT);
    BeastOutCounterResult result = {stored.first, stored.second, stored.third};
    return result;
}

/* SetBeastOutCounterTo3: r10 = current context; lr is preserved. */
Next SetBeastOutCounterTo3(void) {
    BeastOutCounterResult result = set_beast_out_counter_to_3_SetBeastOutCounterTo3();
    R2 = result.second;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPlayerMaxHPFromStats_80141C8 ── */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battleObject_initPlayerMaxHPFromStats_80141C8(void) {
    return get_battle_effects_GetBattleEffects();
}

void sync_hud_shown_hp(void);
/* generated wrapper: battle_syncHudShownHp calls its typed function sync_hud_shown_hp directly (C values, no guest registers) */
static inline void call_battle_syncHudShownHp(void) {
    sync_hud_shown_hp();
}

u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);
InvertResult battle_network_invert(u32 value);

/* Byte offsets of the HP stats in a navi's stats block. */
enum { NAVI_STAT_CUR_HP = 0x40, NAVI_STAT_MAX_HP = 0x42 };

/* When this battle effect bit is set, HP stays at the max HP value
 * instead of being replaced by the navi's stored current HP. */
#define BATTLE_EFFECT_START_AT_MAX_HP 4

/* Set a player battle object's HP and max HP from its navi stats, then sync
 * the HUD's shown HP if the object's alliance matches the player's side.
 * Returns the player side read for that comparison. */
u32 init_player_hp_from_stats(BattleObject *object) {
    u32 max_hp = navi_stats_hword_for_object(object, NAVI_STAT_MAX_HP);
    object->HP = max_hp;
    object->MaxHP = max_hp;

    if (!(call_GetBattleEffects_battleObject_initPlayerMaxHPFromStats_80141C8() & BATTLE_EFFECT_START_AT_MAX_HP)) {
        object->HP = navi_stats_hword_for_object(object, NAVI_STAT_CUR_HP);
    }

    InvertResult side_check = battle_network_invert(object->Alliance);
    if (side_check.result == 0) {
        call_battle_syncHudShownHp();
    }

    return side_check.player_side;
}

/* battleObject_initPlayerMaxHPFromStats_80141C8(r5 = battle object) -> r2 = player side */
Next battleObject_initPlayerMaxHPFromStats_80141C8(void) {
    R2 = init_player_hp_from_stats(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_panel_column_pattern(void);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern(void) {
    return get_battle_panel_column_pattern();
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(void) {
    return get_battle_mode();
}

AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);

/* Panel patterns that leave the AI flag alone (the default, disadvantaged and advantaged boards). */
#define PANEL_PATTERN_DEFAULT       0x38
#define PANEL_PATTERN_DISADVANTAGED 0x30
#define PANEL_PATTERN_ADVANTAGED    0x3C

/* Bit set in the AI data word at offset 0x48 on boards that need the nonstandard AI behaviour. */
#define AI_DATA_FLAG_UNK_0X48 0x400

/* What the function hands back: the flag word and AI data address from setting the flag,
 * or the values the caller already had when the flag is left alone. */

/* Enable the AI's 0x48 flag unless the panel pattern is standard or the battle is a Dustman mini-game. */
NonstandardBoardFlagResult enable_ai_flag_for_nonstandard_board(BattleObject *battle_object, u32 previous_flags,
                                                                u32 previous_ai_data_address) {
    NonstandardBoardFlagResult result = {previous_flags, previous_ai_data_address};
    u32 pattern = call_GetBattlePanelColumnPattern();
    if (pattern == PANEL_PATTERN_DEFAULT || pattern == PANEL_PATTERN_DISADVANTAGED ||
        pattern == PANEL_PATTERN_ADVANTAGED) {
        return result;
    }
    if (call_GetBattleMode_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4() == BATTLE_MODE_DUSTMAN_MINI_GAME) {
        return result;
    }

    AIDataFlagsResult updated = set_ai_data_flag_bits(AI_DATA_FLAG_UNK_0X48, battle_object);
    result.flags = updated.flags;
    result.ai_data_address = (uintptr_t)updated.ai_data;
    return result;
}

/* battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(r5 = battle object) -> r1, r3 */
Next battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(void) {
    NonstandardBoardFlagResult result = enable_ai_flag_for_nonstandard_board(G(BattleObject, R5), R1, R3);
    R1 = result.flags;
    R3 = result.ai_data_address;
    RETURN_TO_CALLER();
}

/* ── battle_beginTurnForSide ── */
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
void zero_fill_halfwords(u32 dest, u32 size);
u32 get_battle_effects_GetBattleEffects(void);
InvertResult battle_network_invert(u32 value);
FindPlayerResult find_player_actor(u32 alliance);
SlotReleaseResult release_slot_by_value(u32 value);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 battle_beginTurnOpen(BattleObject *battle_object, u32 init_arg, u32 ai_data, u32 handler_value);
void nullsub_47_body(void);

/* battle_beginTurnForSide: 08014216-0801429C THUMB, bn6f asm00_2.s:13326.
 * Start-of-turn setup for one side's battle object: clears one of its AI flags, zero-fills
 * part of the side's hand data, applies the network-invert release rule when that battle
 * effect is active, then runs the begin-turn handler chosen by the side's navi stats. */

enum {
    TURN_START_AI_FLAG = 0x20,  /* AI data flag cleared as the turn begins */
    HAND_CLEARED_OFFSET = 0x26, /* start of the cleared part of a battle hand */
    HAND_CLEARED_SIZE = 0xC,    /* size given to the zero fill */
    BATTLE_EFFECT_NETWORK_INVERT = 0x08,
    OPPOSING_SIDE_TOGGLE = 1, /* XOR with an alliance gives the other side */
    NAVI_STAT_TURN_HANDLER_INDEX = 0x29,
    TURN_HANDLER_OPEN_TURN = 0 /* every other handler in the table is empty */
};

void begin_turn_for_side(BattleObject *battleObj, u32 scratch) {
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(TURN_START_AI_FLAG, battleObj);

    BattleHand *hand = get_battle_hand_addr_getBattleHandAddr_8010018(battleObj->Alliance).entry_address;
    zero_fill_halfwords((uintptr_t)hand + HAND_CLEARED_OFFSET, HAND_CLEARED_SIZE);

    /* With network invert active, release the opposing player's slot unless the
     * invert check passes. */
    if ((get_battle_effects_GetBattleEffects() & BATTLE_EFFECT_NETWORK_INVERT) != 0) {
        if (battle_network_invert(battleObj->Alliance).result == 0) {
            BattleObject *opponent = find_player_actor(battleObj->Alliance ^ OPPOSING_SIDE_TOGGLE).actor;
            if (opponent != NULL) {
                release_slot_by_value((uintptr_t)opponent);
            }
        }
    }

    u8 handlerIndex = get_alliance_navi_stats_byte(battleObj, NAVI_STAT_TURN_HANDLER_INDEX);
    switch (handlerIndex) {
    case TURN_HANDLER_OPEN_TURN:
        battle_beginTurnOpen(battleObj, scratch, (uintptr_t)battleObj->AIDataPtr, (uintptr_t)battleObj->AIDataPtr);
        break;
    default:
        /* the rest of the table is empty routines; an index past it is out of domain */
        nullsub_47_body();
        break;
    }
}

Next battle_beginTurnForSide(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    begin_turn_for_side(G(BattleObject, R5), saved_r4);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_beginTurnOpenEntry ── */
u32 run_turn_open_setup(BattleObject *object, u32 init_arg, u32 ai_data, u32 handler_value, bool skip_ai_init);

/* Battle init: open a turn by running the begin-turn-open setup with the AI
 * data left as it is. */
u32 battle_beginTurnOpen(BattleObject *battle_object, u32 init_arg, u32 ai_data, u32 handler_value) {
    return run_turn_open_setup(battle_object, init_arg, ai_data, handler_value, true);
}

Next battle_beginTurnOpenEntry(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    R3 = battle_beginTurnOpen(G(BattleObject, object), saved_r4, saved_r6, R3);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_setAiDataFlag20_80142A4 ── */
/*
 * battle_setAiDataFlag20_80142A4: Proposed name: ai_setDataFlagBit20_80142A4. Sets bit 0x20 in the AI data flag word of a battle
 * object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080142A4-080142AE
 * THUMB, bn6f asm00_2.s:13393). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80142A4_typed) */
static Next L_battle_setAiDataFlag20_80142A4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 080142A4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080142A6: mov r0, #0x20 */
    r0 = 0x20;
    /* 080142A8: bl SetAIDataUnk0x48Flag */
    {
        R0 = r0;
        LR = (u32)0x80142AC | 1u;
        CALL_LEAF(SetAIDataUnk0x48Flag, 0x80142AC);
        lr = LR;
        RET_ASSERT(0x80142AC);
    }
    /* 080142AC: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80142A4_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_setAiDataFlag20_80142A4);
    LR = return_address;
}

/*
 * battle_setAiDataFlag20_80142A4(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setAiDataFlag20_80142A4(void) {
    sub_80142A4_typed(R5);
    return DONE;
}

/* ── nullsub_47 ── */
/* nullsub_47 (0x080142AE): an empty routine that only returns to its caller. */
void nullsub_47_body(void) {
    /* Intentionally empty: the game calls this as a no-op hook. */
}

/* nullsub_47(): nothing to do, return straight to the caller (mov pc, lr). */
Next nullsub_47(void) {
    nullsub_47_body();
    RETURN_TO_CALLER();
}

/* ── battle_applyStatusTickDamage_80142B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_applyStatusTickDamage_80142B0(void) {
    return get_battle_effects_GetBattleEffects();
}

/* Battle effects bit set while a damage-over-time status is active. */
#define BATTLE_EFFECT_DAMAGE_OVER_TIME (1u << 3)

/* Pending damage a damage-over-time status tick deals. This is its own name:
 * AI_ATTACK_DAMAGE_BASE belongs to AIAttackVars.Damage, not to status ticks. */
enum { STATUS_TICK_DAMAGE = 10 };

/* Status tick: when the battle effects word has the damage-over-time bit set,
 * the battle object takes a pending damage of STATUS_TICK_DAMAGE. */
void apply_status_tick_damage(BattleObject *battleObject) {
    u32 battleEffects = call_GetBattleEffects_battle_applyStatusTickDamage_80142B0();
    if (battleEffects & BATTLE_EFFECT_DAMAGE_OVER_TIME) {
        battleObject->Damage = STATUS_TICK_DAMAGE;
    }
}

/* battle_applyStatusTickDamage_80142B0: r5 = battle object. No outputs. */
Next battle_applyStatusTickDamage_80142B0(void) {
    apply_status_tick_damage(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applySelfDamageFromBattleEffect_80142C2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_applySelfDamageFromBattleEffect_80142C2(void) {
    return get_battle_effects_GetBattleEffects();
}

#define BATTLE_EFFECT_SELF_DAMAGE_MASK 0x8u
#define SELF_DAMAGE_AMOUNT             10u

/* Set the object's collision self-damage when the battle effect is active. */
SelfDamageResult apply_self_damage_from_battle_effect(BattleObject *battleObject) {
    u32 effects = call_GetBattleEffects_battle_applySelfDamageFromBattleEffect_80142C2();
    u32 selfDamageEffect = effects & BATTLE_EFFECT_SELF_DAMAGE_MASK;

    if (selfDamageEffect == 0) {
        return (SelfDamageResult){.effectsOrDamage = effects,
                                  .maskOrCollisionAddress = BATTLE_EFFECT_SELF_DAMAGE_MASK,
                                  .flagResult = selfDamageEffect};
    }

    CollisionData *collisionData = battleObject->CollisionDataPtr;
    collisionData->SelfDamage = SELF_DAMAGE_AMOUNT;

    return (SelfDamageResult){.effectsOrDamage = SELF_DAMAGE_AMOUNT,
                              .maskOrCollisionAddress = (uintptr_t)collisionData,
                              .flagResult = SELF_DAMAGE_AMOUNT};
}

/* battle_applySelfDamageFromBattleEffect_80142C2(r5 = battle object) -> r0, r1 */
Next battle_applySelfDamageFromBattleEffect_80142C2(void) {
    SelfDamageResult result = apply_self_damage_from_battle_effect(G(BattleObject, R5));
    R0 = result.effectsOrDamage;
    R1 = result.maskOrCollisionAddress;
    RETURN_TO_CALLER();
}

/* ── battleObject_checkAngerTrigger_80142DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battleObject_checkAngerTrigger_80142DC(void) {
    return get_battle_mode();
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_checkAngerTrigger_80142DC(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

u32 get_ai_script_counter(BattleObject *battleObject_addr);
/* generated wrapper: battleObject_aiGetUnk4cPtr_801442C calls its typed function get_ai_script_counter directly (C values, no guest registers) */
static inline u32 call_battleObject_aiGetUnk4cPtr_801442C(BattleObject *battleObject_addr) {
    return get_ai_script_counter(battleObject_addr);
}

ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline u32 call_object_setFlag2(u32 flagsToSet, BattleObject *battleObject) {
    return object_setFlag2_update(flagsToSet, battleObject).flags2;
}

/* battleObject_checkAngerTrigger_80142DC: 080142DC-08014326 THUMB, bn6f asm00_2.s:13027
 *
 * Sets the anger flag (0x200 in the object's second flag word) when its AI counter
 * is high enough, or when the final damage in its collision data is large enough,
 * unless the battle mode, its side's NaviStats or its object flags rule it out. */

#define ANGER_SKIP_BATTLE_MODE    1          /* battle mode that skips the check */
#define NAVI_STATS_FIRST_BLOCKER  0x29       /* NaviStats byte that must be 0 */
#define NAVI_STATS_SECOND_BLOCKER 0x2C       /* NaviStats byte that must be 0 */
#define ANGER_BLOCK_FLAG          (1u << 21) /* object flag that blocks the trigger */
#define ANGER_AI_THRESHOLD        0x78       /* AI counter at or above which anger triggers */
#define ANGER_DAMAGE_THRESHOLD    0x96       /* halved final damage at or above which it triggers */
#define ANGER_SET_FLAG            (1u << 9)  /* flag set when anger triggers */

/* Returns the updated second flag word if the anger flag was set,
 * otherwise passthrough unchanged. */
u32 check_anger_trigger(BattleObject *battle_object, u32 passthrough) {
    if (call_GetBattleMode_battleObject_checkAngerTrigger_80142DC() == ANGER_SKIP_BATTLE_MODE) {
        return passthrough;
    }

    /* Both NaviStats bytes of the object's side must read zero to continue. */
    BattleObject *object_addr = battle_object;
    if (get_alliance_navi_stats_byte(object_addr, NAVI_STATS_FIRST_BLOCKER) != 0) {
        return passthrough;
    }
    if (get_alliance_navi_stats_byte(object_addr, NAVI_STATS_SECOND_BLOCKER) != 0) {
        return passthrough;
    }

    if (call_object_getFlag_battleObject_checkAngerTrigger_80142DC(battle_object) & ANGER_BLOCK_FLAG) {
        return passthrough;
    }

    /* A high AI counter triggers directly; otherwise check the final damage. */
    s32 ai_counter = call_battleObject_aiGetUnk4cPtr_801442C(battle_object);
    bool trigger = ai_counter >= ANGER_AI_THRESHOLD;
    if (!trigger) {
        CollisionData *collision_data = battle_object->CollisionDataPtr;
        u16 final_damage = collision_data->FinalDamage;
        trigger = (final_damage >> 1) >= ANGER_DAMAGE_THRESHOLD;
    }

    if (!trigger) {
        return passthrough;
    }
    return call_object_setFlag2(ANGER_SET_FLAG, battle_object);
}

/* battleObject_checkAngerTrigger_80142DC(r5 = battle object, r2 = passed through) -> r2 */
Next battleObject_checkAngerTrigger_80142DC(void) {
    R2 = check_anger_trigger(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_updatePlayerAngerState_8014326 ── */
BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
u32 object_read_flags(BattleObject *object);
u32 get_object_flags2(BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
NaviFieldResult set_player_navi_field_0e(u32 alliance, u32 value);
void battleObject_markUsedAction(BattleObject *battleObject);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

typedef struct {
    u32 emotion;
    u32 mood;
    u32 beast_out_counter;
} call_callPossiblyGetBattleEmotion_8015B54_result_battle_updatePlayerAngerState_8014326;
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_battle_updatePlayerAngerState_8014326
call_callPossiblyGetBattleEmotion_8015B54_battle_updatePlayerAngerState_8014326(u32 r0) {
    BattleEmotion res = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_battle_updatePlayerAngerState_8014326){
        res.emotion, res.mood, res.beastOutCounter};
}

enum {
    ANGER_ACTOR_TYPE_PLAYER = 2,
    EMOTION_OVERRIDES_ANGER_FIRST = 5,
    EMOTION_OVERRIDES_ANGER_SECOND = 1,
    ANGER_TRIGGER_FLAG2 = 0x200,   /* ObjectFlags2: anger is pending */
    ANGER_ACTIVE_FLAG1 = 0x200000, /* ObjectFlags1: the object is angry */
    ANGER_DURATION_FRAMES = 600,
    ANGER_MOOD = 0x80
};

/* Anger bookkeeping for a player-side battle object (bn6f 08014326).
 * Only acts on player actors. Some battle emotions supersede anger and clear
 * its flags. Otherwise, if the anger flag is set, anger counts down and marks
 * the used action when it runs out. If not, a pending trigger starts anger. */
void update_player_anger_state(BattleObject *battle_obj) {
    u32 actor_type = unpack_ver_actor_type_and_ai_index(battle_obj->NameID).actor_type;
    if (actor_type != ANGER_ACTOR_TYPE_PLAYER) {
        return;
    }

    AIData *ai_data = battle_obj->AIDataPtr;
    u32 emotion =
        call_callPossiblyGetBattleEmotion_8015B54_battle_updatePlayerAngerState_8014326(battle_obj->Alliance).emotion;
    if (emotion == EMOTION_OVERRIDES_ANGER_FIRST || emotion == EMOTION_OVERRIDES_ANGER_SECOND) {
        clear_object_flags2(ANGER_TRIGGER_FLAG2, battle_obj);
        clear_object_flags(ANGER_ACTIVE_FLAG1, battle_obj);
        return;
    }

    if (object_read_flags(battle_obj) & ANGER_ACTIVE_FLAG1) {
        /* Angry: drain the timer; mark the action used when it hits zero. */
        clear_object_flags2(ANGER_TRIGGER_FLAG2, battle_obj);
        u32 frames_left = ai_data->AngerTimer;
        if (frames_left != 0) {
            frames_left -= 1;
            ai_data->AngerTimer = frames_left;
            if (frames_left != 0) {
                return;
            }
        }
        battleObject_markUsedAction(battle_obj);
        return;
    }

    /* Not angry: only start anger if the trigger is pending. */
    if ((get_object_flags2(battle_obj) & ANGER_TRIGGER_FLAG2) == 0) {
        return;
    }
    clear_object_flags2(ANGER_TRIGGER_FLAG2, battle_obj);
    object_set_flag1(ANGER_ACTIVE_FLAG1, battle_obj);
    ai_data->AngerTimer = ANGER_DURATION_FRAMES;
    set_player_navi_field_0e(battle_obj->Alliance, ANGER_MOOD);
}

/* r5 = battle object; r10 is passed through unchanged by the wrappers.
 * No results are computed here, so r4/r5 are left as the callees leave them. */
Next battle_updatePlayerAngerState_8014326(void) {
    update_player_anger_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_markUsedAction_80143A6 ── */
NaviStatsAddr navi_stats_addr(u32 navi_index);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);

enum {
    MOOD_AFTER_ACTION = 0x80,            /* navi stats mood byte once the action is used */
    ACTION_DONE_CLEAR_FLAGS1 = 0x200000, /* object flags 1: using action */
    ACTION_DONE_CLEAR_FLAGS2 = 0x200     /* object flags 2: flinching */
};

/* Mark the battle object's navi stats as having used its action. */
static void markNaviActionUsed(BattleObject *battleObject) {
    NaviStatsAddr navi = navi_stats_addr(battleObject->Alliance);
    NaviStats *stats = (NaviStats *)navi.entry_address;
    stats->Mood = MOOD_AFTER_ACTION;
}

/* End-of-AI-step cleanup: clear the transient action flags, then zero the
 * AI anger and AI script counter. Returns the object's flags 2 after clearing. */
static u32 resetAIState(BattleObject *battleObject) {
    clear_object_flags(ACTION_DONE_CLEAR_FLAGS1, battleObject);
    FlagUpdate update = clear_object_flags2(ACTION_DONE_CLEAR_FLAGS2, battleObject);
    AIData *aiData = battleObject->AIDataPtr;
    aiData->AngerTimer = 0;
    aiData->AIScriptCounter = 0;
    return update.flags;
}

/* Finish a used action: mark the navi stats, then reset the AI state. */
u32 mark_used_action(BattleObject *battleObject) {
    markNaviActionUsed(battleObject);
    return resetAIState(battleObject);
}

void battleObject_markUsedAction(BattleObject *battleObject) {
    mark_used_action(battleObject);
}

/* Thin adapter. */
Next battleObject_markUsedAction_80143A6(void) {
    R2 = mark_used_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_resetAIState ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);

/* Collision object flag bits that an AI reset clears. */
enum { AI_RESET_CLEARED_FLAGS1 = 1 << 21, AI_RESET_CLEARED_FLAGS2 = 1 << 9 };

/* ai_resetAIState (0x080143B4): clear two flags on a battle object, then reset
 * its anger and AI script counter. Entered at its head (after pushing lr) or at
 * loc_80143B6 from a caller that already pushed lr. */
void reset_ai_state(BattleObject *battleObject) {
    clear_object_flags(AI_RESET_CLEARED_FLAGS1, battleObject);
    clear_object_flags2(AI_RESET_CLEARED_FLAGS2, battleObject);

    /* Zero the anger and the AI script counter in the object's AI data */
    AIData *aiData = battleObject->AIDataPtr;
    aiData->AngerTimer = 0;
    aiData->AIScriptCounter = 0;
}

/* Entry at ai_resetAIState: the caller's lr is returned to as usual. */
Next ai_resetAIState(void) {
    reset_ai_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* Entry at loc_80143B6: 4 bytes of the caller's lr are on the guest stack,
 * so pop them and return to that saved lr. */
Next loc_80143B6(void) {
    reset_ai_state(G(BattleObject, R5));
    RETURN_POP_FRAME(0);
}

/* ── battle_naviAISetFlag2Default ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 counter_hit_chain_flag(BattleObject *battle_object);
/* generated wrapper: battle_aiAIDataUnk32IsZero_801445C calls its typed function counter_hit_chain_flag directly (C values, no guest registers) */
static inline bool call_battle_aiAIDataUnk32IsZero_801445C_battle_naviAISetFlag2Default(BattleObject *battle_object) {
    u32 result = counter_hit_chain_flag(battle_object);
    return result == 0;
}

u32 get_poison_damage_per_tick(BattleObject *battle_object);
/* generated wrapper: battle_checkAIDataUnk36IsNonZero_8014490 calls its typed function get_poison_damage_per_tick directly (C values, no guest registers) */
static inline bool call_battle_checkAIDataUnk36IsNonZero_8014490_battle_naviAISetFlag2Default(
    BattleObject *battle_object) {
    u32 result = get_poison_damage_per_tick(battle_object);
    return result == 0;
}

ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2_battle_naviAISetFlag2Default(u32 flagsToSet, BattleObject *battleObject) {
    object_setFlag2_update(flagsToSet, battleObject);
}

/* Object flag set on a navi whose AI data fields are both clear */
#define NAVI_AI_DEFAULT_FLAG2 0x200

/* Sets the default flag2 bit on the battle object, but only while its AI data
 * reports Unk32 as zero and Unk36 is not non-zero. */
void navi_ai_set_default_flag2(BattleObject *object) {
    if (!call_battle_aiAIDataUnk32IsZero_801445C_battle_naviAISetFlag2Default(object)) {
        return;
    }
    if (!call_battle_checkAIDataUnk36IsNonZero_8014490_battle_naviAISetFlag2Default(object)) {
        return;
    }
    call_object_setFlag2_battle_naviAISetFlag2Default(NAVI_AI_DEFAULT_FLAG2, object);
}

/* battle_naviAISetFlag2Default(r5 = battle object) */
Next battle_naviAISetFlag2Default(void) {
    navi_ai_set_default_flag2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateAngerTint_80143E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_battle_updateAngerTint_80143E4(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* Tint a battle object's sprite with the anger shader when its anger meter is nonzero.
 * Shader index 0xF is the anger tint. Does nothing when anger is 0. */
#define ANGER_TINT_SHADER 0xF

void update_anger_tint(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u16 anger = ai_data->AngerTimer;

    if (anger != 0) {
        call_sprite_setColorShader_battle_updateAngerTint_80143E4(ANGER_TINT_SHADER, (ObjectHeader *)battle_object);
    }
}

/* battle_updateAngerTint_80143E4: r5 = battle object. No results. */
Next battle_updateAngerTint_80143E4(void) {
    update_anger_tint(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runObjectAI_80143FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_runObjectAI_80143FC(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battle_runObjectAI_80143FC(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_runObjectAI_80143FC(BattleObject *object) {
    return object_read_flags(object);
}

void increment_ai_script_counter(BattleObject *battle_object_addr);
/* generated wrapper: battle_incrementAIDataUnk4c_8014432 calls its typed function increment_ai_script_counter directly (C values, no guest registers) */
static inline void call_battle_incrementAIDataUnk4c_8014432(BattleObject *battle_object_addr) {
    increment_ai_script_counter(battle_object_addr);
}

void clear_ai_script_counter(BattleObject *battle_object_addr);
/* generated wrapper: battle_clearAIDataField4c_8014424 calls its typed function clear_ai_script_counter directly (C values, no guest registers) */
static inline void call_battle_clearAIDataField4c_8014424(BattleObject *battle_object_addr) {
    clear_ai_script_counter(battle_object_addr);
}

/* battle_runObjectAI_80143FC (080143FC): per-object AI tick.
 * Does nothing while time is stopped or the battle is paused. Otherwise it
 * increments the AI counter if the object's flags have either bit 0xC00 set,
 * or clears the AI data field if they don't. Returns the object, which is
 * the value the object pointer register holds after the tick. */
#define AI_FLAG_MASK 0xC00

static u32 tick_object_ai(BattleObject *object) {
    /* Z clear means time is stopped (same convention as TestEventFlag). */
    if (!call_battle_isTimeStop_battle_runObjectAI_80143FC()) {
        return (uintptr_t)object;
    }
    if (!call_battle_isPaused_battle_runObjectAI_80143FC()) {
        return (uintptr_t)object;
    }

    u32 flags = call_object_getFlag_battle_runObjectAI_80143FC(object);
    if (flags & AI_FLAG_MASK) {
        call_battle_incrementAIDataUnk4c_8014432(object);
    } else {
        call_battle_clearAIDataField4c_8014424(object);
    }
    return (uintptr_t)object;
}

void run_object_ai(BattleObject *object) {
    tick_object_ai(object);
}

/* battle_runObjectAI_80143FC: object AI tick, object pointer in r5. */
Next battle_runObjectAI_80143FC(void) {
    R5 = tick_object_ai(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearAIDataField4c_8014424 ── */
/* Reset a battle object's AI script counter to 0 (the script restarts from the top).
 * battle_object: pointer to the battle object whose AI data is cleared. */
void clear_ai_script_counter(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    ai_data->AIScriptCounter = 0;
}

/* battle_clearAIDataField4c_8014424(r5 = battle object) */
Next battle_clearAIDataField4c_8014424(void) {
    clear_ai_script_counter(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_aiGetUnk4cPtr_801442C ── */
/* Get the battle object's current AI script counter. */
u32 get_ai_script_counter(BattleObject *battleObject) {
    AIData *aiData = battleObject->AIDataPtr;
    return aiData->AIScriptCounter;
}

Next battleObject_aiGetUnk4cPtr_801442C(void) {
    R0 = get_ai_script_counter(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_incrementAIDataUnk4c_8014432 ── */
/* Advance the AI script counter of a battle object's AI data block. */
void increment_ai_script_counter(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 script_counter = ai_data->AIScriptCounter;
    ai_data->AIScriptCounter = script_counter + 1;
}

/* battle_incrementAIDataUnk4c_8014432: r5 = battle object. Clobbers r0, r1 and flags. */
Next battle_incrementAIDataUnk4c_8014432(void) {
    increment_ai_script_counter(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_clearCounterHitChainFlag ── */
enum { COUNTER_HIT_CHAIN_CLEARED = 0xFFFF };

/* Clear the battle object's counter-hit chain and return its AI data address. */
u32 ai_clear_counter_hit_chain_flag(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    ai_data->FullSynchroFlag = COUNTER_HIT_CHAIN_CLEARED;
    return (uintptr_t)ai_data;
}

/* ai_clearCounterHitChainFlag(r5 = battle object) -> r3 = AIData pointer */
Next ai_clearCounterHitChainFlag(void) {
    R3 = ai_clear_counter_hit_chain_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_clearCounterHitChain ── */
/* Reset the object's counter-hit chain flag in its AI data. */
u32 clear_counter_hit_chain(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;

    ai_data->FullSynchroFlag = 0;
    return (uintptr_t)ai_data;
}

Next ai_clearCounterHitChain(void) {
    clear_counter_hit_chain(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearPlayerHalfword32_801444E ── */
/*
 * battle_clearPlayerHalfword32_801444E: Proposed name: battle_clearPlayerCounter32_801444E. Finds the player actor on the given side and
 * zeroes a halfword counter at offset 0x32 of its linked data block.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801444E-0801445C
 * THUMB, bn6f asm00_2.s:13707). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801444E_typed) */
static Next L_battle_clearPlayerHalfword32_801444E(void) {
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
    /* 0801444E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08014450: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        SYNC_SNAP(R3) LR = (u32)0x8014454 | 1u;
        CALL_LEAF(battle_findPlayer, 0x8014454);
        SYNC_CHECK(0x8014454, R3);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8014454);
    }
    /* 08014454: ldr r3, [r0,#0x58] */
    r3 = LD32(r0 + 0x58);
    /* 08014456: mov r0, #0 */
    r0 = 0;
    /* 08014458: strh r0, [r3,#0x32] */
    ST16(r3 + 0x32, r0);
    /* 0801445A: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_801444E_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_clearPlayerHalfword32_801444E);
    LR = return_address;
}

/*
 * battle_clearPlayerHalfword32_801444E(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_clearPlayerHalfword32_801444E(void) {
    sub_801444E_typed(R0);
    return DONE;
}

/* ── battle_aiAIDataUnk32IsZero_801445C ── */
/* Reads the counter-hit chain flag from the AI data of a battle object.
 * Returns the halfword zero-extended to 32 bits. */
u32 counter_hit_chain_flag(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    return ai_data->FullSynchroFlag;
}

/* battle_aiAIDataUnk32IsZero_801445C(r5 = battle object) -> r0 = flag; flags from CMP r0, #0 */
Next battle_aiAIDataUnk32IsZero_801445C(void) {
    R0 = counter_hit_chain_flag(G(BattleObject, R5));
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── nullsub_6 ── */
/* nullsub_6: 08014464-08014466 THUMB, bn6f asm00_2.s:13306
 * A do-nothing routine: it just returns to its caller. */
void nullsub_6_body(void) {
    /* Intentionally empty. */
}

/* inputs: lr; outputs: none */
Next nullsub_6(void) {
    nullsub_6_body();
    RETURN_TO_CALLER();
}

/* ── battle_setPoisonDamagePerTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviFieldResult set_player_navi_field_0e(u32 alliance, u32 value);
/* generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC calls its typed function set_player_navi_field_0e directly (C values, no guest registers) */
static inline void call_battle_setPlayerNaviStatsField0E_8015BEC_battle_setPoisonDamagePerTick(u32 alliance,
                                                                                               u32 value) {
    set_player_navi_field_0e(alliance, value);
}

/* Value stored as the battle object's poison damage per tick (0x3C0 = 960). */
#define POISON_DAMAGE_PER_TICK 0x3C0

/* Set the object's poison damage per tick, then clear field 0x0E of the
 * navi stats for the object's side. */
void set_poison_damage_per_tick(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;

    ai_data->PoisonDamagePerTick = POISON_DAMAGE_PER_TICK;

    /* r4-r6 are left as the callee returns them */
    call_battle_setPlayerNaviStatsField0E_8015BEC_battle_setPoisonDamagePerTick(battle_object->Alliance, 0);
}

/* battle_setPoisonDamagePerTick(r5 = battle object) */
Next battle_setPoisonDamagePerTick(void) {
    set_poison_damage_per_tick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearHalfword36_8014478 ── */
/*
 * battle_clearHalfword36_8014478: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08014478-08014482
 * THUMB, bn6f asm00_2.s:13754). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8014478_typed) */
static Next L_battle_clearHalfword36_8014478(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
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
    /* 08014478: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801447A: ldr r3, [r5,#0x58] */
    r3 = LD32(r5 + 0x58);
    /* 0801447C: mov r0, #0 */
    r0 = 0;
    /* 0801447E: strh r0, [r3,#0x36] */
    ST16(r3 + 0x36, r0);
    /* 08014480: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8014478_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_clearHalfword36_8014478);
    LR = return_address;
}

/*
 * battle_clearHalfword36_8014478(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_clearHalfword36_8014478(void) {
    sub_8014478_typed(R5);
    return DONE;
}

/* ── battle_clearPlayerHalfword36_8014482 ── */
/*
 * battle_clearPlayerHalfword36_8014482: Proposed name: battle_clearPlayerStateField_8014482. Finds the player actor on the given side
 * and clears a halfword in its sub-struct.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08014482-08014490
 * THUMB, bn6f asm00_2.s:13765). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8014482_typed) */
static Next L_battle_clearPlayerHalfword36_8014482(void) {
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
    /* 08014482: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08014484: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        SYNC_SNAP(R3) LR = (u32)0x8014488 | 1u;
        CALL_LEAF(battle_findPlayer, 0x8014488);
        SYNC_CHECK(0x8014488, R3);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8014488);
    }
    /* 08014488: ldr r3, [r0,#0x58] */
    r3 = LD32(r0 + 0x58);
    /* 0801448A: mov r0, #0 */
    r0 = 0;
    /* 0801448C: strh r0, [r3,#0x36] */
    ST16(r3 + 0x36, r0);
    /* 0801448E: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8014482_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_clearPlayerHalfword36_8014482);
    LR = return_address;
}

/*
 * battle_clearPlayerHalfword36_8014482(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_clearPlayerHalfword36_8014482(void) {
    sub_8014482_typed(R0);
    return DONE;
}

/* ── battle_checkAIDataUnk36IsNonZero_8014490 ── */
/* Returns the poison damage-per-tick value (zero-extended halfword) from a
 * battle object's AI data. */
u32 get_poison_damage_per_tick(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    return ai_data->PoisonDamagePerTick;
}

/* battle_checkAIDataUnk36IsNonZero_8014490(r5 = battle object) -> r0 = value,
 * flags as from CMP r0, #0. */
Next battle_checkAIDataUnk36IsNonZero_8014490(void) {
    R0 = get_poison_damage_per_tick(G(BattleObject, R5));
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_tickPoisonHpLoss_8014498 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver(void) {
    return check_battle_over().result;
}

/* Poison damage: each battle tick, a poisoned object loses 1 HP.
 * Nothing happens once the battle is over, when the AI data sets no
 * poison damage, or when HP is already 1 (poison never kills). */
void tick_poison_hp_loss(BattleObject *object) {
    if (call_battle_isBattleOver() != 0) {
        return;
    }

    AIData *aiData = object->AIDataPtr;
    u32 poisonDamage = aiData->PoisonDamagePerTick;
    if (poisonDamage == 0) {
        return;
    }

    u32 hp = object->HP;
    if (hp == 1) {
        return;
    }

    object->HP = hp - 1;
}

/* battle_tickPoisonHpLoss_8014498: r5 = battle object. No results. */
Next battle_tickPoisonHpLoss_8014498(void) {
    tick_poison_hp_loss(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beginTurnOpenProcess_80144C0 ── */
/* Turn-open constants: the chip-hand bytes cleared at turn open, the AI data flag
 * it clears, the battle effect bit that inverts control and the collision region set. */
enum {
    CHIP_HAND_CLEAR_START = 0x26,
    CHIP_HAND_CLEAR_SIZE = 0xC,
    AI_DATA_FLAG_UNK48 = 0x20,
    BATTLE_EFFECT_INVERT_CONTROL_BIT = 8,
    TURN_OPEN_COLLISION_REGION = 1,
};

void begin_turn_reset_object(BattleObject *object, u32 *collision_addr);
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
void zero_fill_halfwords(u32 dest, u32 size);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
u32 get_battle_effects_GetBattleEffects(void);
InvertResult battle_network_invert(u32 value);
FindPlayerResult find_player_actor(u32 alliance);
SlotReleaseResult release_slot_by_value(u32 value);
u32 no_custom_plus_status(void);
void set_object_hit_modifier_battle_SetObjectHitModifier_8019F86(u32 hit_modifier, BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 clear_pwr_atk_state_and_flags(BattleObject *battle_object);
u32 battleObject_initAIData(BattleObject *battleObject, u32 entryR4);
void run_object_ai_handler(BattleObject *object, u32 spawn_params, u32 handler_value);
ElementWeaknessSetup apply_navi_element_weakness(BattleObject *battle_object);
SelfDamageResult apply_self_damage_from_battle_effect(BattleObject *battleObject);

/* The battle effect bits of the current battle. */
u32 get_battle_effects(void) {
    return get_battle_effects_GetBattleEffects();
}

/* The alliance as seen from this side of the link. */
u32 network_invert(u32 alliance) {
    return battle_network_invert(alliance).result;
}

/* Per-turn setup of a battle object.
 * A nonzero skip_ai_init leaves the AI data as it is. ai_data and handler_value go on to the
 * handler.
 * Returns what clearing the power attack state returned. */
u32 run_turn_open_setup(BattleObject *object, u32 init_arg, u32 ai_data, u32 handler_value, bool skip_ai_init) {
    BattleHand *hand = get_battle_hand_addr_getBattleHandAddr_8010018(object->Alliance).entry_address;
    zero_fill_halfwords((uintptr_t)hand + CHIP_HAND_CLEAR_START, CHIP_HAND_CLEAR_SIZE);
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(AI_DATA_FLAG_UNK48, object);

    /* Under the control-invert battle effect, release the opposing player's slot */
    if (get_battle_effects() & BATTLE_EFFECT_INVERT_CONTROL_BIT) {
        if (network_invert(object->Alliance) == 0) {
            BattleObject *opponent = find_player_actor(object->Alliance ^ 1).actor;
            if (opponent != NULL) {
                release_slot_by_value((uintptr_t)opponent);
            }
        }
    }

    set_object_hit_modifier_battle_SetObjectHitModifier_8019F86(no_custom_plus_status(), object);
    set_collision_region_object_setCollisionRegion(object, TURN_OPEN_COLLISION_REGION);
    u32 clear_result = clear_pwr_atk_state_and_flags(object);
    if (skip_ai_init) {
        handler_value = clear_result;
    } else {
        init_arg = battleObject_initAIData(object, init_arg);
    }
    run_object_ai_handler(object, init_arg, handler_value);
    apply_navi_element_weakness(object);
    apply_self_damage_from_battle_effect(object);
    return clear_result;
}

/* Reset the battle object for a new turn, then run the turn-open setup,
 * including the AI data init. */
u32 open_battle_turn(BattleObject *object, u32 init_arg, u32 reset_arg) {
    bool skip_ai_init = false;
    u32 collision_addr;
    begin_turn_reset_object(object, &collision_addr);
    return run_turn_open_setup(object, init_arg, reset_arg, collision_addr, skip_ai_init);
}

/* battle_beginTurnOpenProcess_80144C0(the battle object) */
Next battle_beginTurnOpenProcess_80144C0(void) {
    u32 object_addr = R5, scratch = R4, combat_flags = R6, attack_vars = R7, return_address = LR;
    R3 = open_battle_turn(G(BattleObject, R5), R4, R6);
    R4 = scratch;
    R5 = object_addr;
    R6 = combat_flags;
    R7 = attack_vars;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_beginTurnOpenSetup ── */
u32 run_turn_open_setup(BattleObject *object, u32 init_arg, u32 ai_data, u32 handler_value, bool skip_ai_init);

/* What battle_beginTurnOpenProcess_80144C0 does without the reset of the object, and with the AI data left as it is. */
Next battle_beginTurnOpenSetup(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    R3 = run_turn_open_setup(G(BattleObject, object), R4, R6, R3, true);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* Mid-function entry: the caller already pushed {r4,r7,lr}; the return takes them off. */
Next loc_80144CE(void) {
    u32 object = R5, saved_r6 = R6;
    R3 = run_turn_open_setup(G(BattleObject, object), R4, saved_r6, R3, R7 != 0);
    R5 = object, R6 = saved_r6;
    RETURN_POP_FRAME(1u << 4 | 1u << 7);
}
