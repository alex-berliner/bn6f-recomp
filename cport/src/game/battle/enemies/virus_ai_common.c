/*
 * battle/enemies/virus_ai_common.c
 * The frame, moves and attack steps that all viruses share, and the dummy virus 0.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battleObject_dispatch_8108F50 ── */
u32 destroy_battle_object_battleObject_destroy_8016C4E(BattleObject *obj);
void init_navi_object(u32 r4, BattleObject *obj, u32 r7, u32 r8);
void update_battle_object_sprite_battleObject_updateSprite_8016E64(BattleObject *obj);
void virus_update(BattleObject *obj, u32 removalContext);

/* Per-frame update of a virus: run the handler of its state, then update its sprite (without that, the attack
 * animations of enemies stop). */
void run_virus_object(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_navi_object(ai_data, object, attack_vars, collision_data);
        break;
    case CUR_STATE_UPDATE:
        virus_update(object, ai_data);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_battleObject_destroy_8016C4E(object);
        break;
    default: /* past the end of the handler table */
        break;
    }
    update_battle_object_sprite_battleObject_updateSprite_8016E64(object);
}

/* battleObject_dispatch_8108F50(r4 = AI data, r5 = battle object, r7 = attack vars, r8 = collision data) */
Next battleObject_dispatch_8108F50(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_virus_object(G(BattleObject, R5), R4, R7, R8);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_8108F74 ── */
void apply_version_change(BattleObject *battle_obj);
BattleObject *process_enemy_collision_results(BattleObject *obj, u32 removal_context, u32 entry_r4);
StatusClearResult reset_object_status(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_queue(BattleObject *object);
SlowTickResult battle_slowTickTimers_typed(BattleObject *battleObject);
void set_extra_var_24(BattleObject *battleObject);
u32 apply_hp_and_handle_special(u32 hp, u32 checkSpecial, u32 savedR4, BattleObject *obj);
void battle_recoverFromHit_impl(BattleObject *object);
void set_battle_object_extra_flag(Rec_set_battle_object_extra_flag_battle_object *battle_object);
void clear_battle_object_byte67(BattleObject *obj);
u32 settle_collision_counters(BattleObject *object);
void set_battle_flag_67(BattleObject *battle_obj);
void update_virus_object(u32 *action_handlers, BattleObject *object, u32 spawn_params);
u32 present_collision_data(BattleObject *battle_object);
void nullsub_13_body(void);
u32 barrier_latch_play_anim(BattleObject *battle_obj, u32 passed_value);
u32 set_hit_flag_64_or_65(BattleObject *battle_obj, u32 incoming_value);
regen_enemy_result regen_enemy_update(BattleObject *enemy);
u32 battleObject_markCrackedOrElementHit(BattleObject *battleObject);
u32 set_field_hit_flag(BattleObject *obj, u32 unchanged_result);
FlinchResult start_flinch_state(u32 r1, u32 r3, u32 r4, BattleObject *obj);
u32 battle_checkAnyHitFlag_impl(BattleObject *self, u32 passThroughValue);
void noop_8115098(void);
u32 tick_color_shader_timer(BattleObject *obj);
u32 empty_routine(u32 value);
u16 kill_when_counter_elapsed(BattleObject *object);

enum {
    /* virus NameID ranges with their own collision reactions */
    BYTE67_VIRUS_FIRST = 0x43,
    BYTE67_VIRUS_LAST = 0x48,
    HP_REFILL_VIRUS_FIRST = 0x61,
    HP_REFILL_VIRUS_LAST = 0x66,
    INSTANT_KO_VIRUS_FIRST = 0xA3,
    INSTANT_KO_VIRUS_LAST = 0xA8,

    /* bit of FlagsFromCollision that knocks out those viruses */
    INSTANT_KO_COLLISION_FLAG = 2,

    /* sound effects played by the collision reactions */
    SOUND_BLOCK_STATUS_CLEARED = 0x6E,
    SOUND_VIRUS_TIMERS_EXPIRED = 0x1CB,

    /* action during which the saved height is left alone */
    ACTION_SKIP_HEIGHT_SAVE = 7,

    /* byte offsets (AI index * 4) of the families with a real collision hook */
    HOOK_BARRIER_LATCH = 0x0C,
    HOOK_HIT_FLAG_64_OR_65 = 0x30,
    HOOK_REGEN = 0x34,
    HOOK_CRACKED_OR_ELEMENT_HIT = 0x38,
    HOOK_FIELD_HIT_FLAG = 0x40,
    HOOK_FLINCH = 0x4C,
    HOOK_ANY_HIT_FLAG = 0x58,
    HOOK_NOOP_8115098 = 0x68,
    HOOK_COLOR_SHADER = 0x70,
    HOOK_NOOP_81162AA = 0x74,
    HOOK_KILL_WHEN_COUNTER_ELAPSED = 0x78
};

/* Per-virus reactions to this frame's collision results, chosen by the virus's NameID.
 * The HP-refill call also receives the removal context. */
static void apply_virus_collision_reactions(BattleObject *obj, u32 removalContext) {
    u32 name = obj->NameID;

    if (name == BATTLE_OBJECT_NAME_ID_BLOCK_FIRST) {
        CollisionData *coll = obj->CollisionDataPtr;
        if (coll->PanelDamage2 != 0) {
            return;
        }
        if (coll->FinalDamage != 0) {
            StatusClearResult status = reset_object_status(obj);
            play_sound_effect(SOUND_BLOCK_STATUS_CLEARED, status.flags2);
        }
        clear_collision_queue(obj);
        return;
    }

    /* Value checked against the HP-refill range: the NameID, or the
     * slow-tick result when the instant-KO branch falls through. */
    u32 kind = name;

    if (name >= INSTANT_KO_VIRUS_FIRST && name <= INSTANT_KO_VIRUS_LAST) {
        CollisionData *coll = obj->CollisionDataPtr;
        if (coll->FlagsFromCollision & INSTANT_KO_COLLISION_FLAG) {
            obj->HP = 0;
        }
        if (coll->FinalDamage <= 1) {
            return;
        }
        SlowTickResult tick = battle_slowTickTimers_typed(obj);
        if (tick.unchanged == 0) {
            set_extra_var_24(obj);
            play_sound_effect(SOUND_VIRUS_TIMERS_EXPIRED, tick.collData);
            return;
        }
        kind = tick.unchanged;
    }

    if (kind >= HP_REFILL_VIRUS_FIRST && kind <= HP_REFILL_VIRUS_LAST) {
        CollisionData *coll = obj->CollisionDataPtr;
        if (coll->PanelDamage4 == 0) {
            return;
        }
        /* Refill HP to max and recover from the hit. */
        apply_hp_and_handle_special(obj->MaxHP, 0, removalContext, obj);
        battle_recoverFromHit_impl(obj);
        set_battle_object_extra_flag((Rec_set_battle_object_extra_flag_battle_object *)obj);
        return;
    }

    name = obj->NameID;
    if (name >= BYTE67_VIRUS_FIRST && name <= BYTE67_VIRUS_LAST) {
        clear_battle_object_byte67(obj);
        CollisionData *coll = obj->CollisionDataPtr;
        if (coll->PanelDamage2 != 0) {
            settle_collision_counters(obj);
            set_battle_flag_67(obj);
        }
    }
}

/* Run the virus family's collision hook (most families have an empty one). */
static void run_virus_collision_hook(u32 hookOffset, BattleObject *obj) {
    switch (hookOffset) {
    case HOOK_BARRIER_LATCH:
        barrier_latch_play_anim(obj, 0);
        break;
    case HOOK_HIT_FLAG_64_OR_65:
        set_hit_flag_64_or_65(obj, 0);
        break;
    case HOOK_REGEN:
        regen_enemy_update(obj);
        break;
    case HOOK_CRACKED_OR_ELEMENT_HIT:
        battleObject_markCrackedOrElementHit(obj);
        break;
    case HOOK_FIELD_HIT_FLAG:
        set_field_hit_flag(obj, 0);
        break;
    case HOOK_FLINCH:
        start_flinch_state(0, 0, hookOffset, obj);
        break;
    case HOOK_ANY_HIT_FLAG:
        battle_checkAnyHitFlag_impl(obj, 0);
        break;
    case HOOK_NOOP_8115098:
        noop_8115098();
        break;
    case HOOK_COLOR_SHADER:
        tick_color_shader_timer(obj);
        break;
    case HOOK_NOOP_81162AA:
        empty_routine((uintptr_t)obj);
        break;
    case HOOK_KILL_WHEN_COUNTER_ELAPSED:
        kill_when_counter_elapsed(obj);
        break;
    default:
        nullsub_13_body(); /* every other family's slot is empty */
        break;
    }
}

/* Main per-frame update of a virus enemy: version change, collision handling,
 * the AI action table and hook for its AI index, then collision presentation. */
void virus_update(BattleObject *obj, u32 removalContext) {
    apply_version_change(obj);
    obj = process_enemy_collision_results(obj, removalContext, removalContext);

    apply_virus_collision_reactions(obj, removalContext);

    /* Run the AI with this virus family's action table. */
    u32 aiIndex = obj->AIDataPtr->AIIndex;
    update_virus_object(off_8109050[aiIndex], obj, aiIndex << 2);

    run_virus_collision_hook(aiIndex << 2, obj);

    present_collision_data(obj);

    /* Remember the height unless the action says otherwise. */
    if (obj->CurAction != ACTION_SKIP_HEIGHT_SAVE) {
        obj->AIDataPtr->SavedZ16 = obj->Z16;
    }
}

/* battle_8108F74(r5 = virus battle object); r4 is preserved (the original pushes/pops it). */
Next battle_8108F74(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_lr = LR;
    virus_update(G(BattleObject, R5), R4);
    R4 = saved_r4;
    R5 = saved_r5;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── enemy_applyVersionChange_81095D0 ── */
/* layout as this function uses it: one enemy version's data record */
typedef struct {
    u16 HPAndElement; /* bits 0-11: HP, bits 12-15: element */
    u8 pad_02[2];
    u16 Damage;
} EnemyVersionRecord;

enum {
    VERSION_CHANGE_PUFF_PARAMS = 0x26, /* spawn parameters of the transition puff */
    RECORD_HP_MASK = 0x0FFF,
    RECORD_ELEMENT_SHIFT = 12
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_enemy_applyVersionChange_81095D0(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

Struct2Lookup lookup_enemy_struct2(u32 enemy_idx);
/* generated wrapper: enemy_getStruct2 calls its typed function lookup_enemy_struct2 directly (C values, no guest registers) */
static inline u8 *call_enemy_getStruct2(u32 enemy_idx) {
    return lookup_enemy_struct2(enemy_idx).r0;
}

/* Apply a version change to an enemy battle object: update palette,
 * spawn a transition effect, shift the name ID, and reload stats. */
void apply_version_change(BattleObject *battle_obj) {
    AIData *ai_data = battle_obj->AIDataPtr;
    u32 version = ai_data->Version_16;
    u32 applied_version = ai_data->AppliedVersion;

    /* Nothing to do when the tracked version already matches. */
    if (version == applied_version) {
        return;
    }

    /* Record the new version. */
    ai_data->AppliedVersion = version;

    /* Recolour the sprite: palette index = version * per-AI stride. */
    u32 palette = version * ai_data->PaletteVersionStride;
    call_sprite_setPalette_enemy_applyVersionChange_81095D0(palette, (ObjectHeader *)battle_obj);

    /* Spawn a transition puff at the enemy's position. */
    BattleObject *puff =
        spawn_effect_object_0(battle_obj->XCoord, battle_obj->YCoord, battle_obj->ZCoord, VERSION_CHANGE_PUFF_PARAMS);
    puff->Flags |= OBJECT_FLAG_PAUSE_UPDATE;

    /* Shift the name ID by the version difference to pick the new model. */
    u32 new_name_id = battle_obj->NameID + (version - applied_version);
    battle_obj->NameID = new_name_id;

    /* Fetch the data record for the new name and copy its stats. */
    const EnemyVersionRecord *record = (const EnemyVersionRecord *)call_enemy_getStruct2(new_name_id);
    CollisionData *collision = battle_obj->CollisionDataPtr;

    u32 damage = record->Damage;
    battle_obj->Damage = damage;
    collision->SelfDamage = damage;

    u32 hp_and_element = record->HPAndElement;
    u32 hp = hp_and_element & RECORD_HP_MASK;
    u32 element = hp_and_element >> RECORD_ELEMENT_SHIFT;

    battle_obj->HP = hp;
    battle_obj->MaxHP = hp;
    battle_obj->Element = element;
    collision->PrimaryElement = element;
}

/* enemy_applyVersionChange_81095D0(r5 = battle object ptr)
 * Preserves r4, r5, r6, r7: the callees may change them, so the adapter restores them. */
Next enemy_applyVersionChange_81095D0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    apply_version_change(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_13 ── */
/* nullsub_13 (0810962A): a no-op stub. The original is just `mov pc, lr`,
 * so it changes no registers or flags and returns straight to the caller. */
void nullsub_13_body(void) {
}

/* nullsub_13(lr) -> (none) */
Next nullsub_13(void) {
    nullsub_13_body();
    RETURN_TO_CALLER();
}

/* ── FindBattleActorsWithNonzeroParam_ReturnCountAndSum ── */
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);

/* Look at the word at byte OFFSET of every actor of the object's own side with a name ID in the given range. Returns
 * how many of these words are not zero, and their sum. Without any actor, the sum is MIN_NAME_ID. */
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object) {
    BattleObject *actors[ACTORS_SEARCHED_PER_SIDE];
    s32 actor_count = collect_enemies_in_name_range(actors, min_name_id, max_name_id, object->Alliance);
    NonzeroParamSum result = {0, actor_count > 0 ? 0 : min_name_id};
    for (s32 i = 0; i < actor_count; i++) {
        u32 value = *(const u32 *)((const u8 *)actors[i] + offset);
        if (value != 0) {
            result.count++;
            result.sum += value;
        }
    }
    return result;
}

/* FindBattleActorsWithNonzeroParam_ReturnCountAndSum(r0 = byte offset, r1, r2 = name ID range, r5 = battle object)
 * -> r0 = count, r1 = sum, r3 */
Next FindBattleActorsWithNonzeroParam_ReturnCountAndSum(void) {
    NonzeroParamSum result = find_nonzero_params(R0, R1, R2, G(BattleObject, R5));
    R0 = result.count;
    R1 = result.sum;
    R3 = ACTORS_SEARCHED_PER_SIDE;
    RETURN_TO_CALLER();
}

/* ── highlightPanelIfSomeCondition_8109660 ── */
PanelHighlight highlight_panel_with_lookup(u32 column, u32 row, u32 lookupRoutine, u32 checkedIndex);

enum {
    PANEL_OFFSET_LIST_END = 0x7F,
    GRID_FIRST_COLUMN = 1,
    GRID_LAST_COLUMN = 6,
    GRID_FIRST_ROW = 1,
    GRID_LAST_ROW = 3
};

/* One entry of a panel offset list, layout as this function uses it. */
typedef struct {
    s8 dx;
    s8 dy;
} PanelOffset;

/* Panel offset list: pairs of signed bytes (dx, dy), ended by PANEL_OFFSET_LIST_END. Each pair
 * names a panel at (baseCol + dx * columnScale, baseRow + dy), where columnScale is +1 for
 * direction 0 and -1 for direction 1. Only cells on the 6x3 grid (cols 1..6, rows 1..3) are
 * highlighted. Returns the final row, list offset and direction values the original leaves
 * behind, which may come from the last highlight call. */

PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction) {
    PanelListRegs regs;
    u32 columnScale = 1u - (direction << 1); /* +1 or -1, as in the original (1 - 2*direction) */
    const PanelOffset *offset = (const PanelOffset *)PanelOffsetListsPointerTable[listIndex];

    /* Values left behind if no list entry changes them. */
    regs.panel_row = baseRow;
    regs.list_offset = listIndex << 2;
    regs.direction = direction;

    for (;;) {
        s32 dx = offset->dx;
        if (dx == PANEL_OFFSET_LIST_END) {
            break;
        }

        u32 col = dx * columnScale + baseCol;
        s32 dy = offset->dy;
        u32 row = dy + baseRow;
        regs.panel_row = row;

        /* Highlight only panels that lie on the 6x3 grid. */
        if (col >= GRID_FIRST_COLUMN && col <= GRID_LAST_COLUMN && row >= GRID_FIRST_ROW && row <= GRID_LAST_ROW) {
            PanelHighlight result = highlight_panel_with_lookup(col, row, regs.list_offset, regs.direction);
            regs.panel_row = result.highlight.highlighted;
            regs.list_offset = result.lookupRoutine;
            regs.direction = result.checkedIndex;
        }
        offset++;
    }
    return regs;
}

Next highlightPanelIfSomeCondition_8109660(void) {
    PanelListRegs regs = highlight_panels_in_list(R0, R1, R2, R3);
    R1 = regs.panel_row;
    R2 = regs.list_offset;
    R3 = regs.direction;
    RETURN_TO_CALLER();
}

/* ── object_spawnCollisionRegionForObject ── */
/*
 * object_spawnCollisionRegionForObject: Thin wrapper that spawns a collision region using position/size fields
 * read from the object struct in r5.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (081096A4-081096BA
 * THUMB, bn6f asm31.s:187676). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_spawnCollisionRegionForObject_typed) */
static Next L_object_spawnCollisionRegionForObject(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 081096A4: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 081096A6: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 081096A8: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 081096AA: ldrb r2, [r5,#0xe] */
    r2 = LD8(r5 + 0xE);
    /* 081096AC: mov r3, #0 */
    r3 = 0;
    /* 081096AE: ldr r4, dword_81097AC // =0x405ff01 */
    r4 = 0x405FF01;
    /* 081096B0: ldr r6, [r5,#0x2c] */
    r6 = LD32(r5 + 0x2C);
    /* 081096B2: mov r7, #3 */
    r7 = 3;
    /* 081096B4: bl object_spawnCollisionRegion */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x81096B8 | 1u;
        CALL_LEAF(object_spawnCollisionRegion, 0x81096B8);
        SYNC_CHECK(0x81096B8, R5);
        lr = LR;
        RET_ASSERT(0x81096B8);
    }
    /* 081096B8: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void object_spawnCollisionRegionForObject_typed(u32 object_struct_ptr) {
    R5 = object_struct_ptr;
    u32 return_address = LR;
    run(L_object_spawnCollisionRegionForObject);
    LR = return_address;
}

/*
 * object_spawnCollisionRegionForObject(r5 = object_struct_ptr) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_spawnCollisionRegionForObject(void) {
    object_spawnCollisionRegionForObject_typed(R5);
    return DONE;
}

/* ── ai_stepRefreshSprite ── */
ArmRefreshResult refresh_flip_and_arm(BattleObject *object);

/* Refresh the battle object's sprite and arm for this AI step. */
ArmRefreshResult refresh_ai_sprite(BattleObject *battleObject) {
    return refresh_flip_and_arm(battleObject);
}

/* ai_stepRefreshSprite(r5 = battle object) -> r1, r3 */
Next ai_stepRefreshSprite(void) {
    ArmRefreshResult arm = refresh_ai_sprite(G(BattleObject, R5));
    R1 = arm.arm_y;
    R3 = arm.table_offset;
    RETURN_TO_CALLER();
}

/* ── GetAllianceDependentPanelParamArgs ── */
/* Two words of a panel-parameter table, picked by the owning object's alliance.
 * Each alliance has an 8-byte entry: the param word and the args pointer. */

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object) {
    const u32 *words = &table[object->Alliance * 2];
    PanelParamPair pair;
    pair.param = words[0];
    pair.args = words[1];
    return pair;
}

/* GetAllianceDependentPanelParamArgs(r3 = table base, r5 = battle object) -> r2, r3 */
Next GetAllianceDependentPanelParamArgs(void) {
    PanelParamPair pair = get_alliance_dependent_panel_param_args(G(u32, R3), G(BattleObject, R5));
    R2 = pair.param;
    R3 = pair.args;
    RETURN_TO_CALLER();
}

/* ── pickRandomPanelByAlliance_8109708 ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
RandomPanelPick pick_random_panel_from_offset_list(u32 panel_x, u32 panel_y, u32 required_flags, u32 forbidden_flags,
                                                   u32 list_index, u32 direction);

/* Looks up the panel filter flags for the battle object's alliance, then picks a random
 * panel from the chosen offset list, relative to the given panel and facing by alliance. */
RandomPanelPick pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(u32 panel_x, u32 panel_y, u32 list_index,
                                                                               const u32 *param_table,
                                                                               BattleObject *object) {
    u32 alliance = object->Alliance;
    PanelParamPair filter = get_alliance_dependent_panel_param_args(param_table, object);

    return pick_random_panel_from_offset_list(panel_x, panel_y, filter.param, filter.args, list_index, alliance);
}

/* pickRandomPanelByAlliance_8109708: picks a random panel relative to a battle object's
 * position, with filters that depend on its alliance. */
Next pickRandomPanelByAlliance_8109708(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    RandomPanelPick pick = pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(
        R0, R1, R2, G(u32, A_off_8109784), G(BattleObject, R5));
    R0 = pick.panel_x, R1 = pick.panel_y, R2 = pick.match_count, R3 = pick.check_word;
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomRowObjectFields_810971A ── */
u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out, u32 *second_result);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
/* Pick a random panel of ROW that passes the flags of the object's side. Column 0: none does. */
RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    PanelParamPair flags = get_alliance_dependent_panel_param_args(ahead_panel_filters, object);
    RowPickRegs choice;
    choice.column_or_count = get_panels_in_row_filtered(row, flags.param, flags.args, panels, &choice.row);
    if (choice.column_or_count != 0) {
        PickedPanelWithValue pick = pick_listed_panel(panels, choice.column_or_count);
        choice = (RowPickRegs){pick.column, pick.row};
    }
    return choice;
}

/* battle_pickRandomRowObjectFields_810971A(r0 = row, r5 = battle object) -> r0 = column, r1 = row, Z */
Next battle_pickRandomRowObjectFields_810971A(void) {
    RowPickRegs picked = pick_random_row_object_field(R0, G(BattleObject, R5));
    R0 = picked.column_or_count;
    R1 = picked.row;
    SET_FLAGS_NZ(picked.column_or_count);
    RETURN_TO_CALLER();
}

/* ── CheckIfOpposingAllianceInObjectRow ── */
enum {
    FIELD_RIGHT_EDGE_COLUMN = 7, /* first column past the right side of the field */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_CheckIfOpposingAllianceInObjectRow(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_CheckIfOpposingAllianceInObjectRow;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_CheckIfOpposingAllianceInObjectRow
call_GetAllianceDependentPanelParamArgs_CheckIfOpposingAllianceInObjectRow(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_CheckIfOpposingAllianceInObjectRow){result.param,
                                                                                               result.args};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
typedef struct {
    u32 result;
    u32 panel_aux;
} call_object_checkPanelParameters_result_CheckIfOpposingAllianceInObjectRow;
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline call_object_checkPanelParameters_result_CheckIfOpposingAllianceInObjectRow
call_object_checkPanelParameters_CheckIfOpposingAllianceInObjectRow(u32 object, u32 aux, u32 wanted_set,
                                                                    u32 wanted_clear) {
    PanelCheckResult_object_checkPanelParameters result = check_panel_flags(object, aux, wanted_set, wanted_clear);
    return (call_object_checkPanelParameters_result_CheckIfOpposingAllianceInObjectRow){result.result,
                                                                                        result.panel_aux};
}

/* Panel coordinates of the match found by the row scan. */

/* Scan the object's row, panel by panel in the direction it faces, for the first panel
 * that matches the alliance-dependent parameters (an opposing-alliance occupant).
 * The scan stops at the field edge (column 0 or 7). */
OpposingRowPanel find_opposing_panel_in_row(BattleObject *object) {
    OpposingRowPanel found;
    u32 step = call_object_getFrontDirection_CheckIfOpposingAllianceInObjectRow(object);
    u32 panelX = object->PanelX + step;
    u32 lastPanelAux;

    do {
        u32 panelY = object->PanelY;
        call_GetAllianceDependentPanelParamArgs_result_CheckIfOpposingAllianceInObjectRow params =
            call_GetAllianceDependentPanelParamArgs_CheckIfOpposingAllianceInObjectRow(A_off_8109784, object);
        call_object_checkPanelParameters_result_CheckIfOpposingAllianceInObjectRow check =
            call_object_checkPanelParameters_CheckIfOpposingAllianceInObjectRow(panelX, panelY, params.param,
                                                                                params.args);

        if (check.result != 0) {
            found.panelX = panelX;
            found.panelY = object->PanelY;
            return found;
        }

        lastPanelAux = check.panel_aux;
        panelX += step;
    } while (panelX != 0 && panelX != FIELD_RIGHT_EDGE_COLUMN);

    /* No match: X is 0 and Y carries the last panel check's second value. */
    found.panelX = 0;
    found.panelY = lastPanelAux;
    return found;
}

/* CheckIfOpposingAllianceInObjectRow(r5 = battle object) -> r0 = panel X (0 if none), r1 = panel Y */
Next CheckIfOpposingAllianceInObjectRow(void) {
    OpposingRowPanel found = find_opposing_panel_in_row(G(BattleObject, R5));
    R0 = found.panelX;
    R1 = found.panelY;
    RETURN_TO_CALLER();
}

/* ── object_crackPanelIfAllowed_8109794 ── */
u32 get_panel_parameters(u32 object, u32 extra);
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);

/* Bit in the panel parameters that marks the panel as not crackable. */
#define PANEL_PARAM_NO_CRACK 0x40

/* Thumb address of the RAM routine behind the panel parameter lookup; the lookup
 * leaves it behind, and it is still there when the panel is skipped. */
#define PANEL_PARAMS_ROUTINE_ADDRESS 0x3007959

/* Crack the panel at (panel_x, panel_y) unless its status flags carry the no-crack bit.
 * A skipped panel reports no change, hands back panel_y and leaves the lookup routine's address;
 * otherwise the result is the one from cracking the panel. */
CrackPanelResult try_crack_panel(u32 panel_x, u32 panel_y) {
    u32 status_flags = get_panel_parameters(panel_x, panel_y);
    if (status_flags & PANEL_PARAM_NO_CRACK) {
        CrackPanelResult skipped = {0, panel_y, PANEL_PARAMS_ROUTINE_ADDRESS};
        return skipped;
    }
    return crack_panel_object_crackPanel(panel_x, panel_y);
}

/* Crack the panel unless it is marked as not crackable.
 * Returns panel_y unchanged when the panel is skipped, else the value left by cracking it. */
u32 crack_panel_unless_flagged(u32 panel, u32 arg) {
    CrackPanelResult result = try_crack_panel(panel, arg);
    return result.panel_flags;
}

/* object_crackPanelIfAllowed_8109794(r0 = panel x, r1 = panel y) -> r1, r2 (r4-r7, r10 kept) */
Next object_crackPanelIfAllowed_8109794(void) {
    CrackPanelResult result = try_crack_panel(R0, R1);
    R1 = result.panel_flags;
    R2 = result.panel_type_or_mask;
    RETURN_TO_CALLER();
}

/* ── genericAI_exitAttackStateAffterDelay_81097B4 ── */
ExitDelayOutcome count_down_then_exit_attack(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                             u32 incomingExitData, u32 incomingAiData);

/* Count the step timer down, then leave the attack state, with or without a change of the animation. */
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object) {
    count_down_then_exit_attack(object, keep_animation, attack, 0, 0);
}

/* genericAI_exitAttackStateAffterDelay_81097B4(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next genericAI_exitAttackStateAffterDelay_81097B4(void) {
    ExitDelayOutcome outcome = count_down_then_exit_attack(G(BattleObject, R5), true, G(AIAttackVars, R7), R1, R3);
    R1 = outcome.exitData;
    R3 = outcome.aiData;
    RETURN_TO_CALLER();
}

/* ── genericAI_exitAttackStateAfterDelay_81097BA ── */
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* What counting down the step timer leaves for the caller. */

/* Pack the delay result: the value, the zero test, and the add operands that
 * reproduce the carry flag with no overflow. */
static ExitDelayResult exit_delay_result(u32 value, bool isZero, u32 carry) {
    ExitDelayResult result = {value, !isZero, 0u - carry, carry};

    return result;
}

/* Count down the AI step timer; once it runs out, leave the attack state.
 * A nonzero useAltExit selects the object_exitAttackState_801171C variant. */
ExitDelayOutcome count_down_then_exit_attack(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                             u32 incomingExitData, u32 incomingAiData) {
    u32 timer = attackVars->StepTimer - 1;
    ExitDelayOutcome outcome;
    ExitAttackResult exit;

    attackVars->StepTimer = timer;

    /* still waiting: the subtraction did not borrow */
    if ((s32)timer >= 0) {
        outcome.delay = exit_delay_result(timer, timer == 0, 1);
        outcome.exitData = incomingExitData;
        outcome.aiData = incomingAiData;
        return outcome;
    }

    if (useAltExit != 0) {
        exit = exit_attack_state_object_exitAttackState_801171C(object);
    } else {
        exit = exit_attack_state_object_exitAttackState(object);
    }

    outcome.delay = exit_delay_result(0, true, exit.carry);
    outcome.exitData = exit.ai_or_collision_data;
    outcome.aiData = (incomingAiData & exit.keep_mask) | exit.ai_data;
    return outcome;
}

/* The delay alone, for callers that do not use the data addresses the exit leaves. */
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *object_addr,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars) {
    /* this interface takes the battle object as a number, so it is converted here */
    return count_down_then_exit_attack(object_addr, useAltExit, attackVars, 0, 0).delay;
}

/* genericAI_exitAttackStateAfterDelay_81097BA(r5 = object, r7 = attack vars) */
Next genericAI_exitAttackStateAfterDelay_81097BA(void) {
    ExitDelayOutcome outcome = count_down_then_exit_attack(G(BattleObject, R5), 0, G(AIAttackVars, R7), R1, R3);
    R1 = outcome.exitData;
    R3 = outcome.aiData;
    RETURN_TO_CALLER();
}

/* loc_81097BE(r5 = object, r6 = exit variant, r7 = attack vars); {r6,lr} already pushed */
Next loc_81097BE(void) {
    ExitDelayOutcome outcome = count_down_then_exit_attack(G(BattleObject, R5), R6, G(AIAttackVars, R7), R1, R3);
    R0 = outcome.delay.r0;
    R1 = outcome.exitData;
    R3 = outcome.aiData;
    SET_FLAGS_ADD(outcome.delay.addLhs, outcome.delay.addRhs);
    SET_FLAGS_NZ(outcome.delay.nzValue);
    RETURN_POP_FRAME(1u << 6);
}

/* ── aiAttack_enterLoc81097E0Mode1_81097D6 ── */
ExitAttackResult tick_panel_choose_and_exit(BattleObject *object, AIAttackVars *vars, u32 keep_animation);

/* aiAttack_enterLoc81097E0Mode1_81097D6(r5 = battle object, r7 = attack vars): the step of
 * aiAttack_tickAiAttackVarsTimer_81097DC, which here keeps the object's animation when the attack ends. */
Next aiAttack_enterLoc81097E0Mode1_81097D6(void) {
    tick_panel_choose_and_exit(G(BattleObject, R5), G(AIAttackVars, R7), 1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickAiAttackVarsTimer_81097DC ── */
AiPanelPosition choose_ai_target_panel_with(u32 argument, u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                            BattleObject *object, AIAttackVars *vars);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Each tick, ask the attack's panel chooser for a panel. The attack goes on while there is none and StepTimer has not run
 * out. Then it ends, with the animation reset when KEEP_ANIMATION is 0. */
ExitAttackResult tick_panel_choose_and_exit(BattleObject *object, AIAttackVars *vars, u32 keep_animation) {
    AiPanelPosition panel = choose_ai_target_panel_with(keep_animation, (uintptr_t)vars->TargetObjectPtr,
                                                        vars->PanelChooseCallback, 0, 0, object, vars);
    if (panel.x == 0 && vars->StepTimer-- != 0) {
        return ATTACK_GOES_ON;
    }
    if (keep_animation == 0) {
        return exit_attack_state_object_exitAttackState(object);
    }
    return exit_attack_state_object_exitAttackState_801171C(object);
}

/* aiAttack_tickAiAttackVarsTimer_81097DC(r5 = object, r7 = attack vars) -> r1 */
Next aiAttack_tickAiAttackVarsTimer_81097DC(void) {
    ExitAttackResult exit = tick_panel_choose_and_exit(G(BattleObject, R5), G(AIAttackVars, R7), 0);
    R1 = (R1 & exit.goes_on) | exit.ai_or_collision_data;
    RETURN_TO_CALLER();
}

/* Entry at loc_81097E0: the jumping function already pushed {r6,lr}. */
Next loc_81097E0(void) {
    ExitAttackResult exit = tick_panel_choose_and_exit(G(BattleObject, R5), G(AIAttackVars, R7), R6);
    R1 = (R1 & exit.goes_on) | exit.ai_or_collision_data;
    RETURN_POP_FRAME(1u << 6);
}

/* ── aiAttack_dispatchAttackHandler_8109804 ── */
/*
 * AI-attack step dispatcher (0x08109804).
 *
 * Reads the step selector from the AI attack-vars block and runs the matching
 * step handler: choosing the destination panel, or moving the attacker.
 */
AiAttackStepResult ai_attack_step_sub_8109820_with_checked_index(BattleObject *object, u32 ai, AIAttackVars *attack,
                                                                 u32 *checked_index);
u32 advance_ai_step_move_with_checked_index(BattleObject *object, u32 ai, AIAttackVars *attack, u32 *checked_index);

/* Selector values are byte offsets into the two-entry handler table. */
enum { STEP_PANEL_SELECT = 0, STEP_ADVANCE_MOVE = 4 };

/* Run the current step and return its result. The panel-select step produces
 * all of it. The movement step produces only the step value: the object and AI
 * data stay as they were, and the extra value is read after the move is done. */
AiAttackStepResult dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(BattleObject *object, u32 ai,
                                                                               AIAttackVars *attack_vars,
                                                                               u32 *step_extra, u32 entry_object,
                                                                               u32 entry_ai) {
    u32 step_value = 0;

    switch (attack_vars->AttackStep) {
    case STEP_PANEL_SELECT:
        return ai_attack_step_sub_8109820_with_checked_index(object, ai, attack_vars, step_extra);
    case STEP_ADVANCE_MOVE:
        step_value = advance_ai_step_move_with_checked_index(object, ai, attack_vars, step_extra);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return (AiAttackStepResult){step_value, *step_extra, entry_object, entry_ai};
}

/* inputs: r5 r6 r7 lr; outputs: r1 r3 r5 r6 r8 r9 r10 r11 r12 */
Next aiAttack_dispatchAttackHandler_8109804(void) {
    u32 saved_r7 = R7;
    AiAttackStepResult step = dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(
        G(BattleObject, R5), R6, G(AIAttackVars, R7), &R3, R5, R6);
    R1 = step.step_value;
    R3 = step.step_extra;
    R5 = step.object_address;
    R6 = step.ai_address;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttackStep_panelSelect_8109820 ── */
bool object_can_move(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
u32 advance_ai_step_move_with_checked_index(BattleObject *object, u32 ai, AIAttackVars *attack, u32 *checked_index);
u32 aim_at_target_panel_aiAttack_slideToTargetPanel_81098C4(BattleObject *battleObject, AIAttackVars *attackVars,
                                                            u32 magnitude);
u32 start_slide_to_target(BattleObject *object, AIAttackVars *attack, u32 divide_magnitude);

/* Reserve the attack's target panel and start to slide to it. Returns false if the object cannot move or the panel does
 * not pass the attack's flags. CHECKED_INDEX is updated by the panel lookups and the slide setup. */
static bool start_slide_attack(BattleObject *object, AIAttackVars *attack, u32 *checked_index) {
    if (!object_can_move(object)) {
        return false;
    }
    *checked_index = attack->PanelParamFlags2;
    if (test_panel_with_checked_index(attack->TargetPanelX, attack->TargetPanelY, attack->AiAttackParamWord,
                                      attack->PanelParamFlags2, checked_index)
            .check.result == 0) {
        return false;
    }
    object->FuturePanelX = attack->TargetPanelX;
    object->FuturePanelY = attack->TargetPanelY;
    *checked_index =
        reserve_panel_with_lookup(attack->TargetPanelX, attack->TargetPanelY, (ObjectHeader *)object).checkedIndex;
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    *checked_index = attack->AttackVariant != 0
                         ? aim_at_target_panel_aiAttack_slideToTargetPanel_81098C4(object, attack, *checked_index)
                         : start_slide_to_target(object, attack, *checked_index);
    return true;
}

/* First step of an attack that slides to a panel: start the slide and make its first move, or else leave the attack
 * state. */
AiAttackStepResult ai_attack_step_sub_8109820_with_checked_index(BattleObject *object, u32 ai, AIAttackVars *attack,
                                                                 u32 *checked_index) {
    AiAttackStepResult result = {.object_address = (uintptr_t)object, .ai_address = ai};
    if (start_slide_attack(object, attack, checked_index)) {
        result.step_value = advance_ai_step_move_with_checked_index(object, ai, attack, checked_index);
    } else {
        attack->AttackSucceeded = 0;
        ExitAttackResult exit = exit_attack_state_object_exitAttackState_801171C(object);
        *checked_index = (*checked_index & exit.keep_mask) | exit.ai_data;
        result.step_value = exit.ai_or_collision_data;
    }
    result.step_extra = *checked_index;
    return result;
}

/* aiAttackStep_panelSelect_8109820(r5 = battle object, r6 = AI state, r7 = attack vars) -> r1, r3 */
Next aiAttackStep_panelSelect_8109820(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = ai_attack_step_sub_8109820_with_checked_index(G(BattleObject, R5), R6, G(AIAttackVars, R7), &R3).step_value;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceAIStepMove_810986E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battleObject_advanceAIStepMove_810986E(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battleObject_advanceAIStepMove_810986E(u32 gridX, u32 gridY,
                                                                                         u32 reserver,
                                                                                         u32 *checked_index) {
    *checked_index = release_panel_reservation(gridX, gridY, reserver).checkedIndex;
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_advanceAIStepMove_810986E(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 set_collision_panels_to_current(BattleObject *object_addr);
/* generated wrapper: object_setCollisionPanelsToCurrent calls its typed function set_collision_panels_to_current directly (C values, no guest registers) */
static inline void call_object_setCollisionPanelsToCurrent_battleObject_advanceAIStepMove_810986E(
    BattleObject *object_addr) {
    set_collision_panels_to_current(object_addr);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battleObject_advanceAIStepMove_810986E(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battleObject_advanceAIStepMove_810986E(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

enum {
    STEP_MOVE_END_CLEARED_FLAG = 0x40 /* object flag dropped when the step move ends */
};

/* Advance one frame of the AI's step move.
 * checked_index is updated by the panel re-sync, the reservation release and the attack exit;
 * it stays as it is on a frame that does none of these. */
u32 advance_ai_step_move_with_checked_index(BattleObject *object, u32 ai, AIAttackVars *attack, u32 *checked_index) {
    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;

    /* Update panel occupancy at the designated point in the step. */
    u32 timer = attack->StepTimer;
    u32 result = attack->ChargeCycles;
    if (timer == result) {
        call_object_setPanelsFromCoordinates_battleObject_advanceAIStepMove_810986E(object);
        CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(object);
        result = collision.delta_y;
        *checked_index = collision.old_y;
    }

    /* Finish the move when the timer counts down past zero. */
    if (attack->StepTimer-- != 0) {
        return result;
    }

    /* Snap to the destination panel and release its reservation. */
    u32 panelX = object->FuturePanelX;
    object->PanelX = panelX;
    u32 panelY = object->FuturePanelY;
    object->PanelY = panelY;

    call_object_removePanelReserve_battleObject_advanceAIStepMove_810986E(panelX, panelY, (uintptr_t)object,
                                                                          checked_index);
    call_object_setCoordinatesFromPanels_battleObject_advanceAIStepMove_810986E(object);
    call_object_setCollisionPanelsToCurrent_battleObject_advanceAIStepMove_810986E(object);

    call_object_clearFlag_battleObject_advanceAIStepMove_810986E(STEP_MOVE_END_CLEARED_FLAG, object);
    call_object_setFlag1_battleObject_advanceAIStepMove_810986E(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attack->AttackSucceeded = 1;

    ExitAttackResult exit_state = exit_attack_state_object_exitAttackState_801171C(object);
    *checked_index = (*checked_index & exit_state.keep_mask) | exit_state.ai_data;
    return exit_state.ai_or_collision_data;
}

/* The same for callers that do not need checked_index. */
u32 advance_ai_step_move(BattleObject *object, u32 ai, AIAttackVars *attack) {
    u32 checked_index = 0;
    return advance_ai_step_move_with_checked_index(object, ai, attack, &checked_index);
}

Next battleObject_advanceAIStepMove_810986E(void) {
    R1 = advance_ai_step_move_with_checked_index(G(BattleObject, R5), R6, G(AIAttackVars, R7), &R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_slideToTargetPanel_81098C4 ── */
enum {
    /* Panel dimensions in pixels, 16.16 fixed point: divided by the speed to get the travel time. */
    PANEL_HEIGHT = 0x18 << 16,
    PANEL_WIDTH_aiAttack_slideToTargetPanel_81098C4 = 0x28 << 16
};

/* One step of the attack's approach: aim the battle object toward the target panel
 * at the given speed, then set the step timer and charge cycles from the travel time.
 * Vertical movement is preferred; horizontal is used when already on the target row.
 * Returns the magnitude of the travel time division, or the value passed in when
 * the object is already on the target panel and nothing is divided. */
u32 aim_at_target_panel_aiAttack_slideToTargetPanel_81098C4(BattleObject *battleObject, AIAttackVars *attackVars,
                                                            u32 magnitude) {
    u32 speed = attackVars->ScratchVarWord;
    u32 rowDelta = attackVars->TargetPanelY - battleObject->PanelY;
    u32 yVelocity = speed * rowDelta;
    BiosDivision travel;
    u32 travelTime;

    if (yVelocity != 0) {
        /* Not on the target row: move vertically. */
        battleObject->YVelocity = yVelocity;
        battleObject->XVelocity = 0;
        travel = bios_divide(PANEL_HEIGHT, speed);
    } else {
        /* On the target row: move horizontally, or stop if already on the target panel. */
        u32 columnDelta = attackVars->TargetPanelX - battleObject->PanelX;
        u32 xVelocity = speed * columnDelta;

        if (xVelocity == 0) {
            /* Already on the target panel: stop and reset the timers to 1. */
            battleObject->XVelocity = 0;
            battleObject->YVelocity = 0;
            attackVars->StepTimer = 1;
            attackVars->ChargeCycles = 1;
            return magnitude;
        }

        battleObject->XVelocity = xVelocity;
        battleObject->YVelocity = 0;
        travel = bios_divide(PANEL_WIDTH_aiAttack_slideToTargetPanel_81098C4, speed);
    }

    /* The step timer is the travel time; charge cycles are half of it. */
    travelTime = travel.quotient;
    attackVars->StepTimer = travelTime;
    attackVars->ChargeCycles = travelTime >> 1;
    return travel.magnitude;
}

void step_toward_target_aiAttack_slideToTargetPanel_81098C4(BattleObject *battleObject, AIAttackVars *attackVars) {
    aim_at_target_panel_aiAttack_slideToTargetPanel_81098C4(battleObject, attackVars, 0);
}

/* aiAttack_slideToTargetPanel_81098C4(r5 = battle object, r7 = AI attack vars) -> r3 */
Next aiAttack_slideToTargetPanel_81098C4(void) {
    R3 = aim_at_target_panel_aiAttack_slideToTargetPanel_81098C4(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_setSlideVelocityToTarget_810990E ── */
/* Size of one battle panel in pixels. */
enum {
    PANEL_WIDTH_aiAttack_setSlideVelocityToTarget_810990E = 40,
    PANEL_HEIGHT_aiAttack_setSlideVelocityToTarget_810990E = 24
};

/* Sets the velocities that carry the object to the target panel in ScratchVarWord frames.
 * Returns the magnitude of the last BIOS division, or the value passed in if none was made. */
u32 start_slide_to_target(BattleObject *object, AIAttackVars *attack, u32 divide_magnitude) {
    object->XVelocity = 0;
    object->YVelocity = 0;

    u32 duration = attack->ScratchVarWord;
    attack->StepTimer = duration;
    attack->ChargeCycles = duration >> 1;

    if (duration == 0) {
        return divide_magnitude;
    }

    /* Divide one panel's size in 16.16 fixed point before scaling by
     * the number of panels to preserve the original rounding. */
    s32 dy = attack->TargetPanelY - object->PanelY;
    if (dy != 0) {
        BiosDivision division = bios_divide(PANEL_HEIGHT_aiAttack_setSlideVelocityToTarget_810990E << 16, duration);
        u32 speed = division.quotient;
        divide_magnitude = division.magnitude;
        object->YVelocity = speed * dy;
    }

    s32 dx = attack->TargetPanelX - object->PanelX;
    if (dx != 0) {
        duration = attack->ScratchVarWord;
        BiosDivision division = bios_divide(PANEL_WIDTH_aiAttack_setSlideVelocityToTarget_810990E << 16, duration);
        u32 speed = division.quotient;
        divide_magnitude = division.magnitude;
        object->XVelocity = speed * dx;
    }

    return divide_magnitude;
}

void set_slide_velocity_to_target(BattleObject *object, AIAttackVars *attack) {
    start_slide_to_target(object, attack, 0);
}

Next aiAttack_setSlideVelocityToTarget_810990E(void) {
    R3 = start_slide_to_target(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── genericAI_movementRelated_8109952 ── */
/* What the step leaves behind */
MoveToPanelResult move_to_target_panel(BattleObject *object, AIAttackVars *vars);
void finish_move_to_panel(BattleObject *object, AIAttackVars *attack, u32 *leftover, u32 *effectZ);
AttackStepResult_ai_attackStepExpired attack_step_tick_ai_attackStepExpired(AIAttackVars *attack_vars,
                                                                            BattleObject *object, u32 collision_data);
ExitDelayOutcome count_down_then_exit_attack(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                             u32 incomingExitData, u32 incomingAiData);

/* AttackStep values (byte offsets into the handler table) */
enum { MOVE_ATTACK_START = 0, MOVE_ATTACK_FINISH = 4, MOVE_ATTACK_EXPIRE = 8, MOVE_ATTACK_EXIT = 0xC };

/* Runs the current step of an attack that moves to a panel. use_alt_exit selects how the last step leaves the
 * attack. Returns what the step leaves, which some callers hand on. */
MoveToPanelResult run_move_attack_step(BattleObject *object, AIAttackVars *vars, bool use_alt_exit, u32 left_word) {
    MoveToPanelResult left = {off_8109964[vars->AttackStep / sizeof(*off_8109964)], left_word};

    switch (vars->AttackStep) {
    case MOVE_ATTACK_START:
        return move_to_target_panel(object, vars);
    case MOVE_ATTACK_FINISH:
        finish_move_to_panel(object, vars, &left.value, &left.panelIndexOrAiData);
        return left;
    case MOVE_ATTACK_EXPIRE:
        left.value = attack_step_tick_ai_attackStepExpired(vars, object, left.value).collision_data;
        return left;
    case MOVE_ATTACK_EXIT: {
        ExitDelayOutcome outcome =
            count_down_then_exit_attack(object, use_alt_exit, vars, left.value, left.panelIndexOrAiData);
        return (MoveToPanelResult){outcome.exitData, outcome.aiData};
    }
    default: /* past the handler table */
        return left;
    }
}

/* One frame of the attack, left with the plain exit. */
MoveToPanelResult genericAI_movementRelated(BattleObject *object, AIAttackVars *vars) {
    return run_move_attack_step(object, vars, false, 0);
}

/* genericAI_movementRelated_8109952(r5 = battle object, r7 = AI attack vars, r3) -> r1, r3 */
Next genericAI_movementRelated_8109952(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    MoveToPanelResult left = run_move_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), false, R3);
    R1 = left.value, R3 = left.panelIndexOrAiData;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_sweepAttackRunStep ── */
MoveToPanelResult run_move_attack_step(BattleObject *object, AIAttackVars *vars, bool use_alt_exit, u32 left_word);

/* One frame of a sweep attack: the same steps as the other moving attacks, left with the alternative exit. */
MoveToPanelResult sweep_attack_run_step(BattleObject *object, AIAttackVars *vars) {
    return run_move_attack_step(object, vars, true, 0);
}

/* ai_sweepAttackRunStep(r5 = battle object, r7 = AI attack vars, r3) -> r1, r3 */
Next ai_sweepAttackRunStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    MoveToPanelResult left = run_move_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), true, R3);
    R1 = left.value, R3 = left.panelIndexOrAiData;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepMoveToTargetPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Attack step: let the attack's chooser pick a panel, reserve it and start the move to it. Without a panel, or when the
 * object cannot move, the attack ends as not succeeded. */
MoveToPanelResult move_to_target_panel(BattleObject *object, AIAttackVars *vars) {
    if (object_can_move(object)) {
        AiPanelPosition panel =
            choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback, 0, 0, object, vars);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            u32 panelIndex = reserve_panel_with_lookup(panel.x, panel.y, (ObjectHeader *)object).checkedIndex;
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

            /* Odd variants show a movement animation. */
            if (vars->AttackVariant & 1) {
                object->CurAnim = vars->SubStepIndex;
            }
            vars->StepTimer = vars->ScratchVarWord;
            vars->StepAndInitFlag = AI_ATTACK_STEP_START;
            return (MoveToPanelResult){1, panelIndex};
        }
    }

    vars->AttackSucceeded = 0;
    ExitAttackResult exit = exit_attack_state_object_exitAttackState(object);
    return (MoveToPanelResult){exit.ai_or_collision_data, exit.ai_data};
}

/* ai_attackStepMoveToTargetPanel(r5 = object, r7 = attack vars) -> r1, r3 as the last callees leave them */
Next ai_attackStepMoveToTargetPanel(void) {
    MoveToPanelResult result = move_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.value;
    R3 = result.panelIndexOrAiData;
    RETURN_TO_CALLER();
}

/* ── ai_stepFinishMoveToPanel ── */
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ArmRefreshResult refresh_ai_sprite(BattleObject *battleObject);

enum {
    VARIANT_SETS_ARRIVAL_ANIM = 1, /* AttackVariant bit: change animation on arrival */
    VARIANT_SPAWNS_EFFECTS = 2,    /* AttackVariant bit: departure and destination effects */
    MOVE_EFFECT_HEIGHT = 16 << 16  /* 16 pixels, 16.16 fixed point */
};

/* Count down the move; on the last tick put the object on its reserved future panel.
 * leftover and effectZ are values the original hands back to its caller. They are
 * stored before an effect is spawned, so that the spawn may replace them. */
void finish_move_to_panel(BattleObject *object, AIAttackVars *attack, u32 *leftover, u32 *effectZ) {
    /* Show the destination effect three ticks before arrival. */
    if (attack->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        *leftover = VARIANT_SPAWNS_EFFECTS;
        if (attack->AttackVariant & VARIANT_SPAWNS_EFFECTS) {
            PanelPos_object_getCoordinatesForPanels destination =
                panel_to_screen_coords(object->FuturePanelX, object->FuturePanelY);

            *effectZ = MOVE_EFFECT_HEIGHT;
            *leftover =
                spawn_effect_object_0_report(destination.x, destination.y, MOVE_EFFECT_HEIGHT, attack->TimerOrCycles)
                    .list_head_or_slot_map;
        }
    }

    if (--attack->StepTimer != 0) {
        return;
    }

    /* Play the departure effect at the object's current position. */
    if (attack->AttackVariant & VARIANT_SPAWNS_EFFECTS) {
        /* X, Y and Z words of the object, starting at its X coordinate */
        const Rec_finish_move_to_panel_position *position = (const Rec_finish_move_to_panel_position *)&object->XCoord;
        u32 x = position->unk_00;
        u32 y = position->unk_04;
        u32 z = position->unk_08 + MOVE_EFFECT_HEIGHT;

        *leftover = x;
        *effectZ = z;
        spawn_effect_object_0(x, y, z, attack->AttackBoost2);
    }

    /* Occupy the reserved panel and synchronize the object's position. */
    u32 panelX = object->FuturePanelX;
    object->PanelX = panelX;
    u32 panelY = object->FuturePanelY;
    object->PanelY = panelY;

    remove_panel_reserve(panelX, panelY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
    *effectZ = refresh_ai_sprite(object).table_offset;

    if (attack->AttackVariant & VARIANT_SETS_ARRIVAL_ANIM) {
        object->CurAnim = attack->AttackStepIndex;
    }

    attack->StepTimer = attack->AiAttackParamWord;
    attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    *leftover = VARIANT_SETS_ARRIVAL_ANIM;
}

Next ai_stepFinishMoveToPanel(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    finish_move_to_panel(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepExpired ── */
/* ai_attackStepExpired (0x08109A50, THUMB): counts down the attack step timer.
 * When it reaches zero, clears the object's flag 0x40, sets the currently-moving
 * flag, reloads the step timer from AttackDuration, marks the object as moved,
 * and sets AttackStep to 0xC. */

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    ATTACK_STEP_CLEARED_FLAGS_ai_attackStepExpired = 0x40, /* ObjectFlags1 bits dropped when the step ends */
    ATTACK_STEP_END_ATTACK_STEP = 0x0C                     /* AttackStep written when the step ends */
};

/* collision_data and object_flags come back unchanged while the timer is still running. */
AttackStepResult_ai_attackStepExpired attack_step_tick_ai_attackStepExpired(AIAttackVars *attack_vars,
                                                                            BattleObject *object, u32 collision_data) {
    AttackStepResult_ai_attackStepExpired result;
    u32 timer = attack_vars->StepTimer;
    /* 32-bit subtract: a timer of zero wraps and keeps counting */
    u32 remaining = timer - 1;
    SetFlagResult moving;

    attack_vars->StepTimer = remaining;

    if (remaining != 0) {
        result.carry = timer != 0; /* no borrow */
        result.collision_data = collision_data;
        return result;
    }

    /* Timer expired */
    clear_object_flags(ATTACK_STEP_CLEARED_FLAGS_ai_attackStepExpired, object);
    moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->AttackSucceeded = 1;
    attack_vars->StepAndInitFlag = ATTACK_STEP_END_ATTACK_STEP;

    result.carry = false;
    result.collision_data = (uintptr_t)moving.collisionData;
    return result;
}

Next ai_attackStepExpired(void) {
    AttackStepResult_ai_attackStepExpired res =
        attack_step_tick_ai_attackStepExpired(G(AIAttackVars, R7), G(BattleObject, R5), R1);
    R1 = res.collision_data;
    cpu.c = res.carry;
    cpu.v = 0; /* neither path can overflow */
    RETURN_TO_CALLER();
}

/* ── object_countdownAttackStepTimer ── */
/*
 * object_countdownAttackStepTimer: Per-object AI state handler that ticks down the attack step timer and leaves
 * the attack state when it expires.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08109B64-08109B9C THUMB, bn6f asm31.s:188336). Contract: inputs r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_countdownAttackStepTimer_typed) */
static Next L_object_countdownAttackStepTimer(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08109B64:;
    /* 08109B64: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08109B66: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 08109B68: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08109B6A: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08109B6C: bge locret_8109B72 */
    if (COND_GE) {
        goto L_08109B72;
    }
    /* 08109B6E: bl object_exitAttackState */
    {
        R0 = r0;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        LR = (u32)0x8109B72 | 1u;
        CALL_DIRECT(object_exitAttackState);
        r0 = R0;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x8109B72, 0)) {
            RET_MISMATCH(0x8109B72);
        }
    }
L_08109B72:;
    /* 08109B72: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_countdownAttackStepTimer_typed(u32 a5, u32 a6, u32 object_record) {
    R5 = a5;
    R6 = a6;
    R7 = object_record;
    u32 return_address = LR;
    run(L_object_countdownAttackStepTimer);
    LR = return_address;
    return R0;
}

/*
 * object_countdownAttackStepTimer(r5 = a5, r6 = a6, r7 = object_record) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next object_countdownAttackStepTimer(void) {
    R0 = object_countdownAttackStepTimer_typed(R5, R6, R7);
    return DONE;
}

/* ── ai_dispatchStateHandler ── */
/*
 * ai_dispatchStateHandler: Dispatches one of two AI state handlers for the object in r6, selected by its
 * oAIState_ScriptId field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08109B9C-08109BB8 THUMB, bn6f asm31.s:188364). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_dispatchStateHandler_typed) */
static Next L_ai_dispatchStateHandler(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r6 = R6, lr = LR;
L_08109B9C:;
    /* 08109B9C: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 08109B9E: ldr r1, off_8109BAC // =off_8109BB0 */
    r1 = A_off_8109BB0;
    /* 08109BA0: ldrb r0, [r6,#oAIState_ScriptId] */
    r0 = LD8(r6);
    /* 08109BA2: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 08109BA4: mov lr, pc */
    lr = 0x8109BA8;
    /* 08109BA6: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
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
        if (__builtin_expect(cpu.ret != (u32)0x8109BA8, 0)) {
            RET_MISMATCH(0x8109BA8);
        }
    }
    /* 08109BA8: pop {r4,r6,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 ai_dispatchStateHandler_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 ai_object, u32 a7, u32 a8, u32 a9, u32 a11,
                                         u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = ai_object;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_ai_dispatchStateHandler);
    LR = return_address;
    return R0;
}

/*
 * ai_dispatchStateHandler(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = ai_object, r7 = a7, r8 = a8, r9 = a9, r11 =
 * a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_dispatchStateHandler(void) {
    R0 = ai_dispatchStateHandler_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_aiSetScriptId4_8109BB8 ── */
/*
 * battle_aiSetScriptId4_8109BB8: Proposed name: aiState_switchToScript4_8109BB8. Switches the AI object to script state 4 by
 * writing 4 into its script id field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08109BB8-08109BC0 THUMB, bn6f asm31.s:188383). Contract: inputs r6 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8109BB8_typed) */
static Next L_battle_aiSetScriptId4_8109BB8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r6 = R6, lr = LR, nz = cpu.nz;
L_08109BB8:;
    /* 08109BB8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08109BBA: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 08109BBC: strb r0, [r6,#oAIState_ScriptId] */
    ST8(r6, r0);
    /* 08109BBE: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8109BB8_typed(u32 a6) {
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_aiSetScriptId4_8109BB8);
    LR = return_address;
    return R0;
}

/*
 * battle_aiSetScriptId4_8109BB8(r6 = a6) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_aiSetScriptId4_8109BB8(void) {
    R0 = sub_8109BB8_typed(R6);
    return DONE;
}

/* ── aiAttack_startAttack9WithWaitTimer_8109BC0 ── */
/*
 * aiAttack_startAttack9WithWaitTimer_8109BC0: Proposed name: aiAttack_startAttack9WithWaitTimer_8109BC0. Sets
 * the object's step timer to 0xF0 (240) and then calls object_setAttack0 with state 9, so it starts attack
 * state 9 with a 240 count wait.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08109BC0-08109CBC THUMB, bn6f asm31.s:188393). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_startAttack9WithWaitTimer_8109BC0_typed) */
static Next L_aiAttack_startAttack9WithWaitTimer_8109BC0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR;
L_08109BC0:;
    /* 08109BC0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08109BC2: mov r0, #0xf0 */
    r0 = 0xF0;
    /* 08109BC4: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08109BC6: mov r0, #9 */
    r0 = 9;
    /* 08109BC8: bl object_setAttack0 */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x8109BCC | 1u;
        CALL_DIRECT(object_setAttack0);
        SYNC_CHECK(0x8109BCC, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8109BCC);
    }
    /* 08109BCC: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_startAttack9WithWaitTimer_8109BC0_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_startAttack9WithWaitTimer_8109BC0);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_startAttack9WithWaitTimer_8109BC0(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz
 * c v r1 r2 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next aiAttack_startAttack9WithWaitTimer_8109BC0(void) {
    R0 = aiAttack_startAttack9WithWaitTimer_8109BC0_typed(R5, R7);
    return DONE;
}
