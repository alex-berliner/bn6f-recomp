/*
 * battle/objects/chip_starts_panels.c
 * Time-freeze starts of chips that change gauges or panels: SloGauge, Geddon, PnlRetrn, GrabBnsh and others.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x1c_80E23A4 ── */
/* Time-freeze attack object: run the handler for its current state
 * (time-freeze begin, the attack itself, time-freeze end). */

void object_timefreeze_begin(BattleObject *obj);
u32 run_dim_screen_action(BattleObject *obj, const Rec_queue_haze_gfx_table *first_haze_transfer,
                          const Rec_queue_haze_gfx_table *second_haze_transfer);
u32 end_time_freeze(BattleObject *obj);

/* Returns the object pointer value that the state's handler leaves for the
 * caller; beginning the freeze keeps the one passed in. */
static u32 update_time_freeze_object(BattleObject *object, u32 object_address,
                                     const Rec_queue_haze_gfx_table *first_haze_transfer,
                                     const Rec_queue_haze_gfx_table *second_haze_transfer) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE: /* state time freeze begin */
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        return run_dim_screen_action(object, first_haze_transfer, second_haze_transfer);
    case CUR_STATE_DESTROY:
        return end_time_freeze(object);
    default: /* no other state has a handler */
        break;
    }
    return object_address;
}

/* t4_0x1c_80E23A4(r5 = battle object) */
Next t4_0x1c_80E23A4(void) {
    R5 = update_time_freeze_object(G(BattleObject, R5), R5, G(Rec_queue_haze_gfx_table, A_off_80E24A0),
                                   G(Rec_queue_haze_gfx_table, A_off_80E24AC));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezeState_80E23C4 ── */
/* the handlers of off_80E23D8 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void update_haze_cover(BattleObject *obj, const Rec_queue_haze_gfx_table *first_transfer,
                       const Rec_queue_haze_gfx_table *second_transfer);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E23D8 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e23e9, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E23C4 = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E23C4 = 4,
    RUN_OBJECT_SET_HAZE_COVER_GFX = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E23C4 = 12,
};

/* Run the current step of the screen-dimming sequence for a battle object:
 * dim the screen, draw the chip name, set the haze cover graphics, or undim.
 * CurAction is a byte offset into the handler table (a multiple of 4).
 * The two transfer tables are the ROM data the haze cover step queues. */
u32 run_dim_screen_action(BattleObject *obj, const Rec_queue_haze_gfx_table *first_haze_transfer,
                          const Rec_queue_haze_gfx_table *second_haze_transfer) {
    switch (obj->CurAction) {
    case RUN_OBJECT_DIM_SCREEN_80E23C4:
        update_dim_screen(obj);
        break;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E23C4:
        chip_name_dispatch(obj);
        break;
    case RUN_OBJECT_SET_HAZE_COVER_GFX:
        update_haze_cover(obj, first_haze_transfer, second_haze_transfer);
        break;
    case RUN_OBJECT_UNDIM_SCREEN_80E23C4:
        return undim_battle_object(obj);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
    return (uintptr_t)obj;
}

/* battleObject_dispatchTimeFreezeState_80E23C4(r5 = battle object) */
Next battleObject_dispatchTimeFreezeState_80E23C4(void) {
    R5 = run_dim_screen_action(G(BattleObject, R5), G(Rec_queue_haze_gfx_table, A_off_80E24A0),
                               G(Rec_queue_haze_gfx_table, A_off_80E24AC));
    RETURN_TO_CALLER();
}

/* ── object_setHazeCoverGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battle_setEnemyCount(u16 enemyCount);
/* generated wrapper: battle_setEnemyCountFromNaviStats_801DF8C calls its typed function battle_setEnemyCount directly (C values, no guest registers) */
static inline void call_battle_setEnemyCountFromNaviStats_801DF8C(u32 enemyCount) {
    battle_setEnemyCount((u16)enemyCount);
}

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline Rec_set_haze_entry_entry *call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return G(Rec_set_haze_entry_entry, entry_slot_address(index, (u8 *)&unk_2036120).sum);
}

u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8(void) {
    return is_battle_flag_0x40_set();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

InvertResult battle_network_invert(u32 value);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_object_setHazeCoverGfx(u32 value) {
    return battle_network_invert(value).result;
}

HpGaugeQueueValues queue_hp_gauge(u32 x, u32 y);
/* generated wrapper: sprite_queueHpGaugeEntry calls its typed function queue_hp_gauge directly (C values, no guest registers) */
static inline void call_sprite_queueHpGaugeEntry(u32 x, u32 y) {
    queue_hp_gauge(x, y);
}

enum {
    ENEMY_COUNT_PARAM1_SET = 0x40,
    ENEMY_COUNT_PARAM1_CLEAR = 0x10,
    HAZE_OWN_SIDE_VALUE = 0x1E0,
    HAZE_OTHER_SIDE_VALUE = 0x438,
    HAZE_DURATION = 0x46,
    HAZE_NEXT_ACTION = 0xC,
    HAZE_EFFECT_FLAG = 8, /* bit of GetBattleEffects */
    HP_GAUGE_X = 0x78,
    HP_GAUGE_Y = 0xC
};

/* Store the value in one of the entry's two halfwords (chosen by Param1) and clear the other. */
static void set_haze_entry(Rec_set_haze_entry_entry *entry, u32 value, u32 param1) {
    if (param1 == 0) {
        entry->unk_3C = value;
        entry->unk_3A = 0;
    } else {
        entry->unk_3A = value;
        entry->unk_3C = 0;
    }
}

/* Queue the graphics transfer described by a {source, destination, size} table. */
static void queue_haze_gfx(const Rec_queue_haze_gfx_table *table) {
    u32 source = table->unk_00;
    u32 dest = table->unk_04;
    u32 size = table->unk_08;

    call_QueueEightWordAlignedGFXTransfer(source, dest, size);
}

/* First frame: set up the side entries, load the haze graphics and start the timer. */
static void start_haze_cover(BattleObject *obj, const Rec_queue_haze_gfx_table *first_transfer,
                             const Rec_queue_haze_gfx_table *second_transfer) {
    u32 enemy_count_arg = obj->Param1 != 0 ? ENEMY_COUNT_PARAM1_SET : ENEMY_COUNT_PARAM1_CLEAR;
    Rec_set_haze_entry_entry *entry;

    call_battle_setEnemyCountFromNaviStats_801DF8C(enemy_count_arg);

    entry = call_getEntryPtr_2036120_1D0_802E070(obj->Alliance);
    set_haze_entry(entry, HAZE_OWN_SIDE_VALUE, obj->Param1);

    /* The opposing side's entry is set too when flag 0x40 is on without the haze effect bit. */
    if (call_battle_testFlag0x40_800A8F8() != 0 && !(call_GetBattleEffects() & HAZE_EFFECT_FLAG)) {
        u32 other_side = obj->Alliance ^ 1;

        entry = call_getEntryPtr_2036120_1D0_802E070(other_side);
        set_haze_entry(entry, HAZE_OTHER_SIDE_VALUE, obj->Param1);
    }

    queue_haze_gfx(first_transfer);
    queue_haze_gfx(second_transfer);

    obj->Timer = HAZE_DURATION;
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* The HP gauge is hidden only when flag 0x40 and the effect bit are set
 * and battle_networkInvert is nonzero for the object's side. */
static bool haze_hides_hp_gauge(BattleObject *obj) {
    if (call_battle_testFlag0x40_800A8F8() == 0) {
        return false;
    }
    if (!(call_GetBattleEffects() & HAZE_EFFECT_FLAG)) {
        return false;
    }
    return call_battle_networkInvert_object_setHazeCoverGfx(obj->Alliance) != 0;
}

/* Per-frame update of the haze cover object; moves to the next action once the timer runs out.
 * The two transfer tables describe the haze graphics loaded on the first frame. */
void update_haze_cover(BattleObject *obj, const Rec_queue_haze_gfx_table *first_transfer,
                       const Rec_queue_haze_gfx_table *second_transfer) {
    if (obj->PhaseInitialized == 0) {
        start_haze_cover(obj, first_transfer, second_transfer);
    }

    if (!haze_hides_hp_gauge(obj)) {
        call_sprite_queueHpGaugeEntry(HP_GAUGE_X, HP_GAUGE_Y);
    }

    if (obj->Timer-- == 0) {
        obj->CurAction = HAZE_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* object_setHazeCoverGfx(r5 = battle object); also supplies the two ROM transfer tables */
Next object_setHazeCoverGfx(void) {
    update_haze_cover(G(BattleObject, R5), G(Rec_queue_haze_gfx_table, A_off_80E24A0),
                      G(Rec_queue_haze_gfx_table, A_off_80E24AC));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Object1COnPanel_80E24B8 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

#define EFFECT_80E24B8_ID 0x1C

/* Spawn type-4 object 0x1C on a panel with a given element, owned by `parent`
 * (inherits its alliance) and carrying the given damage and chip ID.
 * spawnX, spawnY, spawnZ and spawnParams are handed on to the spawner.
 * Returns the new object, or 0 if none could be spawned. */
BattleObject *spawn_attached_object_battle_spawnType4Object1COnPanel_80E24B8(u32 panelX, u32 panelY, u32 element,
                                                                             BattleObject *parent, u32 damage,
                                                                             u32 chipId, u32 spawnX, u32 spawnY,
                                                                             u32 spawnZ, u32 spawnParams) {
    SpawnedBattleObject spawned = spawn_type4(EFFECT_80E24B8_ID, spawnX, spawnY, spawnZ, spawnParams);

    if (spawned.object != NULL) {

        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->Alliance = parent->Alliance;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return spawned.object;
}

/* battle_spawnType4Object1COnPanel_80E24B8(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object or 0, r3 = element */
Next battle_spawnType4Object1COnPanel_80E24B8(void) {
    u32 element = R2, parent = R5;
    R0 = (u32)(uintptr_t)spawn_attached_object_battle_spawnType4Object1COnPanel_80E24B8(
        R0, R1, element, G(BattleObject, parent), R6, R7, R1, element, R3, R4);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x1d_80E24E4 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 run_dim_screen_step(BattleObject *obj);
u32 end_time_freeze(BattleObject *obj);

/* Time-freeze attack object update: run the handler for the object's current state
 * (time-freeze begin, the attack itself, time-freeze end).
 * Returns the object value the caller continues with: the one passed in, unless
 * the attack or end handler gives back another. */
static u32 update_timefreeze_object(BattleObject *object, u32 object_value) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        object_value = run_dim_screen_step(object);
        break;
    case CUR_STATE_DESTROY:
        object_value = end_time_freeze(object);
        break;
    default:
        break; /* no such state in the handler table */
    }
    return object_value;
}

/* t4_0x1d_80E24E4(r5 = battle object) -> r5 */
Next t4_0x1d_80E24E4(void) {
    R5 = update_timefreeze_object(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchDimScreenAction_80E2504 ── */
/* the handlers of off_80E2518 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void hold_panel_until_released(BattleObject *object);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E2518 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e2529, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E2504 = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E2504 = 4,
    RUN_BATTLE_OBJECT_RESERVE_AND_RELEASE_PANEL_80E2528 = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E2504 = 12,
};

/* Run the current step of the screen-dimming chip name sequence.
 * CurAction is a byte offset into the handler table:
 *   0x0 object_dimScreen, 0x4 object_drawChipName,
 *   0x8 battleObject_reserveAndReleasePanel_80E2528,      0xC object_undimScreen */
u32 run_dim_screen_step(BattleObject *obj) {
    u32 action = obj->CurAction;

    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_80E2504:
        update_dim_screen(obj);
        return (uintptr_t)obj;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E2504:
        chip_name_dispatch(obj);
        return (uintptr_t)obj;
    case RUN_BATTLE_OBJECT_RESERVE_AND_RELEASE_PANEL_80E2528:
        hold_panel_until_released(obj);
        return (uintptr_t)obj;
    case RUN_OBJECT_UNDIM_SCREEN_80E2504:
        return undim_battle_object(obj);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b510) */
        return (uintptr_t)obj;
    }
}

/* battleObject_dispatchDimScreenAction_80E2504(r5 = battle object); results are whatever the step handler leaves */
Next battleObject_dispatchDimScreenAction_80E2504(void) {
    R5 = run_dim_screen_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_reserveAndReleasePanel_80E2528 ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
BattleObject *spawn_linked_object_battle_spawnType30Linked(u32 r1, u32 r2, BattleObject *related, u32 r4,
                                                           BattleObject *parent);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

/* Reserve the related object's panel and spawn a linked type 30 object on it (first call only). Once
 * the byte at Param2 is zero, drop the reservation and move the object to action 0xC. */
void hold_panel_until_released(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        BattleObject *target = object->RelatedObject1Ptr;
        reserve_panel_result reserved = reserve_panel(target->PanelX, target->PanelY, (ObjectHeader *)object);

        /* Param2 is the "still holding the panel" flag; the spawned object gets its address. */
        u8 *holdFlag = &object->Param2;
        *holdFlag = 1;
        spawn_linked_object_battle_spawnType30Linked(reserved.object_flags, reserved.panel_flags_or_reserver,
                                                     (BattleObject *)holdFlag, object->Param1, object);

        /* PhaseInitialized once the panel is reserved and the object spawned */
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (object->Param2 != 0) {
        return;
    }

    BattleObject *target = object->RelatedObject1Ptr;
    remove_panel_reserve(target->PanelX, target->PanelY, (uintptr_t)object);

    object->CurAction = CUR_ACTION_WAIT_TIMER;
    object->CurPhaseAndPhaseInitialized = 0;
}

Next battleObject_reserveAndReleasePanel_80E2528(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    hold_panel_until_released(G(BattleObject, object));
    R4 = savedR4; /* the spawn code can leave these two changed */
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType4Id1DOnPanel_80E2566 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_TYPE4_INDEX_battleObject_spawnType4Id1DOnPanel_80E2566 = 0x1D, /* which type-4 object is spawned */
};

/* Spawn type-4 object #0x1D on a panel, as a child of `parent`, inheriting its alliance.
 * Returns the new object, or NULL if no slot was free. */
BattleObject *spawn_child_effect_80E2566(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                         BattleObject *parent, u32 damage, u32 chipId) {
    BattleObject *object = spawn_type4(CHILD_OBJECT_TYPE4_INDEX_battleObject_spawnType4Id1DOnPanel_80E2566, panelY,
                                       element, spawnZ, spawnParams)
                               .object;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->Alliance = parent->Alliance;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return object;
}

/* battleObject_spawnType4Id1DOnPanel_80E2566(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 *             r5 = parent object, r6 = damage, r7 = chip ID) -> r0 = new object (0 if none),
 *             r3 = element, r5 = parent object */
Next battleObject_spawnType4Id1DOnPanel_80E2566(void) {
    u32 element = R2;
    u32 parent = R5;
    R0 = (uintptr_t)spawn_child_effect_80E2566(R0, R1, element, R3, R4, G(BattleObject, parent), R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x1e_80E25D0 ── */
/* the handlers of off_80E25E4 (typed functions, called directly) */
void init_panel_trail(BattleObject *object);
void panel_trail_step_update(BattleObject *trail);
void free_with_related_object(BattleObject *object);
/* Per-frame update of object type 4 #0x1E: run the handler for its current
 * state. CurState is a byte offset into the table (0, 4 or 8):
 *   0: battleObject_initPanelTrail_80E25F0, 4: battle_panelTrailStepUpdate, 8: battleObject_clearRelatedFlagsAndFree_80E268C */
static void update_by_state(BattleObject *obj) {
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_panel_trail(obj);
        break;
    case CUR_STATE_UPDATE:
        panel_trail_step_update(obj);
        break;
    case CUR_STATE_DESTROY:
        free_with_related_object(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7928b500) */
        break;
    }
}

/* t4_0x1e_80E25D0(r5 = battle object) */
Next t4_0x1e_80E25D0(void) {
    update_by_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelTrail_80E25F0 ── */
void panel_trail_step_update(BattleObject *trail);
ShuffledPanels collect_shuffled_matching_panels(BattleObject *object);
void pick_random_panel_x_in_row(BattleObject *object);

enum {
    /* byte offsets into off_80E2620, the panel collector table */
    COLLECT_SHUFFLED_MATCHING_PANELS = 0,
    COLLECT_RANDOM_PANEL_X_IN_ROW = 4,

    PANEL_TRAIL_STEP_FRAMES = 8
};

/* Initialise a panel trail object: select its trail variant, gather the target panels,
 * switch to the update state and run the first step right away. */
void init_panel_trail(BattleObject *object) {
    const Rec_byte_80E2588 *trailData = &byte_80E2588[object->Param1];
    object->ExtraWord60 = (uintptr_t)trailData;

    switch (trailData->unk_01) {
    case COLLECT_SHUFFLED_MATCHING_PANELS:
        collect_shuffled_matching_panels(object);
        break;
    case COLLECT_RANDOM_PANEL_X_IN_ROW:
        pick_random_panel_x_in_row(object);
        break;
    default: /* outside the collector table: no trail variant uses it */
        break;
    }

    object->Timer = PANEL_TRAIL_STEP_FRAMES;
    object->CurState = CUR_STATE_UPDATE;

    panel_trail_step_update(object);
}

/* battleObject_initPanelTrail_80E25F0(r5 = battle object) */
Next battleObject_initPanelTrail_80E25F0(void) {
    init_panel_trail(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_panelTrailStepUpdate ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* The entries of byte_80E2588, chosen by Param1 of the trail: what it does to its panels */
enum { PANEL_TRAIL_CRACK = 0, PANEL_TRAIL_BREAK = 1, PANEL_TRAIL_POISON = 2 };

enum {
    PANEL_TRAIL_NEXT_FRAMES = 8,
    PANEL_BURST_OBJECT = 0,
    PANEL_BURST_PARAMS = 2,
    POISON_EFFECT_PARAMS = 1,
    SOUND_PANEL_BURST = 0x97,
    SOUND_PANEL_POISON = 0x90
};

/* Change one panel as the trail's kind says. Returns whether the panel changed. */
static bool change_trail_panel(u32 kind, u32 column, u32 row) {
    switch (kind) {
    case PANEL_TRAIL_CRACK:
        return crack_panel_at(column, row);
    case PANEL_TRAIL_BREAK:
        return break_panel_at(column, row);
    case PANEL_TRAIL_POISON:
        return poison_panel_at(column, row);
    default:
        return false; /* no such trail: out of domain */
    }
}

/* Every 8 frames, step to the next panel of the trail (counting down through the list), change it and show an effect
 * and play a sound there if it changed. The object is destroyed once the list is used up. */
void panel_trail_step_update(BattleObject *trail) {
    trail->Timer--;
    if (trail->Timer != 0) {
        return;
    }
    trail->Timer = PANEL_TRAIL_NEXT_FRAMES;

    s32 remaining = trail->ExtraWord64 - 1;
    trail->ExtraWord64 = remaining;
    if (remaining < 0) {
        trail->CurState = CUR_STATE_DESTROY;
        return;
    }

    u32 panel = (&trail->ExtraByte68)[remaining];
    u32 column = panel & LISTED_PANEL_COLUMN;
    u32 row = panel >> LISTED_PANEL_ROW_SHIFT;
    u32 kind = (const Rec_byte_80E2588 *)trail->PanelTrail - byte_80E2588;
    if (!change_trail_panel(kind, column, row)) {
        return;
    }

    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(column, row);
    if (trail->Param1 == PANEL_TRAIL_POISON) {
        spawn_type4_object(pos.x, pos.y, 0, POISON_EFFECT_PARAMS);
        play_sound_effect(SOUND_PANEL_POISON, 0);
    } else {
        spawn_type4(PANEL_BURST_OBJECT, pos.x, pos.y, 0, PANEL_BURST_PARAMS);
        play_sound_effect(SOUND_PANEL_BURST, 0);
    }
}

/* battle_panelTrailStepUpdate(r5 = effect object) */
Next battle_panelTrailStepUpdate(void) {
    panel_trail_step_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedFlagsAndFree_80E268C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80E268C(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Deactivate the object's first related object, then free the object itself. */
void free_with_related_object(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;

    related->Flags = 0;
    /* The result registers and flags are the ones object_freeMemory leaves behind. */
    call_object_freeMemory_sub_80E268C(object);
}

/* battleObject_clearRelatedFlagsAndFree_80E268C(r5 = battle object) */
Next battleObject_clearRelatedFlagsAndFree_80E268C(void) {
    free_with_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_collectShuffledMatchingPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_battle_collectShuffledMatchingPanels(u32 object, u32 aux,
                                                                                        u32 wanted_set,
                                                                                        u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
typedef struct {
    u32 count;
    u32 last_index;
    bool z;
    bool n;
    bool c;
    bool v;
} call_ShuffleByteList_PrimaryRNG_result_battle_collectShuffledMatchingPanels;
/* generated wrapper: ShuffleByteList_PrimaryRNG calls its typed function shuffle_byte_list_ShuffleByteList_PrimaryRNG directly (C values, no guest registers) */
static inline call_ShuffleByteList_PrimaryRNG_result_battle_collectShuffledMatchingPanels
call_ShuffleByteList_PrimaryRNG_battle_collectShuffledMatchingPanels(u8 *list, u32 modulus, u32 count) {
    ShuffleState result = shuffle_byte_list_ShuffleByteList_PrimaryRNG(list, modulus, count);
    return (call_ShuffleByteList_PrimaryRNG_result_battle_collectShuffledMatchingPanels){
        result.count, result.last_index, true, false, true, false};
}

enum { PANEL_COLUMNS = 6, PANEL_ROWS = 3 };

/* The two values the panel collection leaves behind: the shuffle's final count and last index,
 * or the panel filter masks when no panel matched and nothing was shuffled. */

/* List every panel of the 6x3 field that passes the object's panel filter (each entry is
 * row << 4 | column), store the number found, then shuffle the list into a random order. */
ShuffledPanels collect_shuffled_matching_panels(BattleObject *object) {
    PanelTrailParams *extra_vars = object->PanelTrail;
    u32 required_flags = extra_vars->WantedSetFlags;
    u32 forbidden_flags = extra_vars->WantedClearFlags;
    u8 *panel_list = &object->ExtraByte68;
    u32 count = 0;

    for (u32 row = PANEL_ROWS; row != 0; row--) {
        for (u32 column = PANEL_COLUMNS; column != 0; column--) {
            if (call_object_checkPanelParameters_battle_collectShuffledMatchingPanels(column, row, required_flags,
                                                                                      forbidden_flags) != 0) {
                panel_list[count] = (row << 4) | column;
                count++;
            }
        }
    }
    object->ExtraWord64 = count;

    if (count == 0) {
        return (ShuffledPanels){required_flags, forbidden_flags};
    }

    call_ShuffleByteList_PrimaryRNG_result_battle_collectShuffledMatchingPanels shuffled =
        call_ShuffleByteList_PrimaryRNG_battle_collectShuffledMatchingPanels(panel_list, count, count);
    return (ShuffledPanels){shuffled.count, shuffled.last_index};
}

/* battle_collectShuffledMatchingPanels(r5 = battle object) */
Next battle_collectShuffledMatchingPanels(void) {
    ShuffledPanels result = collect_shuffled_matching_panels(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelXInRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
/* generated wrapper: ShuffleByteList_PrimaryRNG calls its typed function shuffle_byte_list_ShuffleByteList_PrimaryRNG directly (C values, no guest registers) */
static inline void call_ShuffleByteList_PrimaryRNG_battle_pickRandomPanelXInRow(u8 *list, u32 modulus, u32 count) {
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(list, modulus, count);
}

#define PANEL_COLUMNS_battle_pickRandomPanelXInRow 6

/* List the panels in the object's row that pass its panel parameters (as packed
 * y:x bytes), store how many there are, and shuffle the list so the first entry is
 * a random pick. */
void pick_random_panel_x_in_row(BattleObject *object) {
    u32 panel_y = object->PanelY;
    PanelTrailParams *params = object->PanelTrail;
    u32 wanted_set = params->WantedSetFlags;
    u32 wanted_clear = params->WantedClearFlags;
    u8 *panel_list = &object->ExtraByte68;
    u32 count = 0;

    for (u32 panel_x = PANEL_COLUMNS_battle_pickRandomPanelXInRow; panel_x != 0; panel_x--) {
        /* The masks are not reloaded between columns: after the first check, the next one
         * gets the panel lookup routine's address as the set mask and the index the check
         * reported as the clear mask. */
        PanelTest test = test_panel_with_checked_index(panel_x, panel_y, wanted_set, wanted_clear, &wanted_clear);
        wanted_set = A__object_getPanelDataOffset + 1;
        if (test.check.result != 0) {
            panel_list[count] = (panel_y << 4) | panel_x;
            count++;
        }
    }

    object->ExtraWord64 = count;

    if (count != 0) {
        call_ShuffleByteList_PrimaryRNG_battle_pickRandomPanelXInRow(panel_list, count, count);
    }
}

/* battle_pickRandomPanelXInRow(r5 = battle object) */
Next battle_pickRandomPanelXInRow(void) {
    pick_random_panel_x_in_row(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType30Linked ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object ID passed to spawn_type4 */
#define LINKED_TYPE4_OBJECT_ID 0x1E

/* Spawn a type-4 object belonging to `parent`: it takes the parent's alliance
 * and keeps `related` as its first related object. */
BattleObject *spawn_linked_object_battle_spawnType30Linked(u32 x, u32 y, BattleObject *related, u32 params,
                                                           BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type4(LINKED_TYPE4_OBJECT_ID, x, y, (uintptr_t)related, params);
    /* the new object's address is still typed as a number in the spawn result */
    BattleObject *spawn = spawned.object;

    if (spawn != NULL) {
        spawn->Alliance = parent->Alliance;
        /* the related object's address arrives as a number from the callers */
        spawn->RelatedObject1Ptr = related;
    }
    return spawn;
}

/* battle_spawnType30Linked(r1 = x, r2 = y, r3 = related object, r4 = params, r5 = parent object) */
Next battle_spawnType30Linked(void) {
    u32 related = R3;
    u32 parent = R5;
    spawn_linked_object_battle_spawnType30Linked(R1, R2, G(BattleObject, related), R4, G(BattleObject, parent));
    R3 = related; /* r3 and r5 are saved across the spawn call */
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x1f_80E28A8 ── */
void init_variant_object_sub_80E28C8(BattleObject *obj, u32 r2);
void update_panel_change(BattleObject *obj, u32 soundR2);
void free_object_with_related(BattleObject *object);

/* Run the delayed panel change object's step for its current state.
 * handlerArg is passed through to the init and countdown steps. */
static void update_by_state_t4_0x1f_80E28A8(BattleObject *obj, u32 handlerArg) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_variant_object_sub_80E28C8(obj, handlerArg);
        break;
    case CUR_STATE_UPDATE:
        update_panel_change(obj, handlerArg);
        break;
    case CUR_STATE_DESTROY:
        free_object_with_related(obj);
        break;
    default:
        /* not a state of this object: outside the table */
        break;
    }
}

/* t4_0x1f_80E28A8(r5 = object, r2 = value passed on to the step) */
Next t4_0x1f_80E28A8(void) {
    update_by_state_t4_0x1f_80E28A8(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_initDelayedPanelChange_80E28C8 ── */
void update_panel_change(BattleObject *obj, u32 soundR2);
u32 collect_matching_panels(BattleObject *obj);
scan_row_result scan_row_for_flagged_panels(BattleObject *battle_object);
void check_panel_in_front(BattleObject *object);
void queue_panel_entry(BattleObject *object);

enum {
    /* The two variants that trade places for objects on the non-zero alliance side. */
    VARIANT_MIRRORED_A = 0x11,
    VARIANT_MIRRORED_B = 0x12,

    /* Byte offsets into the panel routine table off_80E291C. */
    SETUP_COLLECT_MATCHING_PANELS = 0,
    SETUP_SCAN_ROW = 4,
    SETUP_CHECK_PANEL_IN_FRONT = 8,
    SETUP_RECORD_OWN_PANEL = 12
};

/* First-frame initialization of a delayed panel change object: pick its variant data,
 * run the variant's panel routine, start the timer, switch to the update state and run
 * the first update. */
void init_variant_object_sub_80E28C8(BattleObject *obj, u32 soundArg) {
    /* Objects on the non-zero alliance side swap the two mirrored variants. */
    if (obj->Alliance != 0) {
        u32 param = obj->Param1;
        if (param == VARIANT_MIRRORED_A) {
            obj->Param1 = VARIANT_MIRRORED_B;
        } else if (param == VARIANT_MIRRORED_B) {
            obj->Param1 = VARIANT_MIRRORED_A;
        }
    }

    const Rec_byte_80E272C *variant = &byte_80E272C[obj->Param1];
    obj->ExtraWord60 = (uintptr_t)variant;

    /* Gather the panels to change; some routines also replace the value handed to the update. */
    switch (variant->unk_01) {
    case SETUP_COLLECT_MATCHING_PANELS:
        soundArg = collect_matching_panels(obj);
        break;
    case SETUP_SCAN_ROW:
        soundArg = scan_row_for_flagged_panels(obj).param2;
        break;
    case SETUP_CHECK_PANEL_IN_FRONT:
        check_panel_in_front(obj);
        break;
    case SETUP_RECORD_OWN_PANEL:
        queue_panel_entry(obj);
        break;
    default:
        break; /* past the routine table: out of domain */
    }

    obj->Timer = variant->unk_03;
    obj->CurState = CUR_STATE_UPDATE;

    update_panel_change(obj, soundArg);
}

/* battleObject_initDelayedPanelChange_80E28C8(r5 = battle object, r2 = passed on to the first update) */
Next battleObject_initDelayedPanelChange_80E28C8(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    init_variant_object_sub_80E28C8(G(BattleObject, R5), R2);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickDelayedPanelChange_80E292C ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
void set_panel_type_blink(u32 panelX, u32 panelY, u8 blinkParam, u8 secondaryPanelType);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

enum {
    /* a queued panel is one byte: column in the low bits, row in the high nibble */
    PANEL_COLUMN_MASK_battleObject_tickDelayedPanelChange_80E292C = 7,
    PANEL_ROW_SHIFT_battleObject_tickDelayedPanelChange_80E292C = 4,

    WARNING_SOUND_PERIOD_MASK = 3, /* warning sound every 4th frame */
    BLINK_BURST_PHASE_BIT = 4,     /* burst blinking: 4 of every 8 frames */

    WARNING_SOUND_battleObject_tickDelayedPanelChange_80E292C = 0xA3,
    END_SOUND = 0xA4,
    ALTERNATE_END_SOUND = 0x90,

    /* Param1 variants, by how they change the sounds */
    VARIANT_ALTERNATE_END_A = 6,
    VARIANT_MUTE_A = 7,
    VARIANT_MUTE_B = 8,
    VARIANT_ALTERNATE_END_B = 0xB,
    VARIANT_NO_WARNING = 0xC
};

/* Blink every listed panel toward panelType. If apply is set, change the panel's
 * type for real first. */
static void update_listed_panels(BattleObject *obj, u32 panelType, bool apply) {
    u8 *list = &obj->ExtraByte68;
    u32 count = obj->ExtraWord64;

    for (u32 i = count - 1; (s32)i >= 0; i--) {
        u32 entry = list[i];
        u32 x = entry & PANEL_COLUMN_MASK_battleObject_tickDelayedPanelChange_80E292C;
        u32 y = entry >> PANEL_ROW_SHIFT_battleObject_tickDelayedPanelChange_80E292C;
        PanelData *panelData = panel_data_lookup(x, y).panelData;
        u32 alliance = panelData->Alliance;

        if (apply) {
            set_panel_type_object_setPanelType(x, y, panelType);
        }
        set_panel_type_blink(x, y, panelType, alliance);
    }
}

/* Delayed panel-change object: warn by blinking the panels while the timer runs,
 * then change them and destroy the object.
 * soundParam is only passed through to the warning sound call. */
void update_panel_change(BattleObject *obj, u32 soundParam) {
    u32 timer = obj->Timer - 1;
    obj->Timer = timer;

    PanelChangeParams *params;

    if (timer != 0) {
        /* periodic warning sound, except for some variants */
        if ((timer & WARNING_SOUND_PERIOD_MASK) == 0) {
            u32 variant = obj->Param1;
            if (variant != VARIANT_MUTE_B && variant != VARIANT_MUTE_A && variant != VARIANT_NO_WARNING) {
                play_sound_effect(WARNING_SOUND_battleObject_tickDelayedPanelChange_80E292C, soundParam);
            }
        }

        params = obj->PanelChange;
        /* with this option set, only blink in bursts */
        if (params->blinkInBursts != 0 && (timer & BLINK_BURST_PHASE_BIT) == 0) {
            return;
        }

        update_listed_panels(obj, params->panelType, false);
        return;
    }

    params = obj->PanelChange;
    u32 panelType = params->panelType;
    update_listed_panels(obj, panelType, true);

    u32 variant = obj->Param1;
    if (variant != VARIANT_MUTE_B && variant != VARIANT_MUTE_A) {
        u32 sound = (variant == VARIANT_ALTERNATE_END_A || variant == VARIANT_ALTERNATE_END_B) ? ALTERNATE_END_SOUND
                                                                                               : END_SOUND;
        play_sound_effect(sound, panelType);
    }
    obj->CurState = CUR_STATE_DESTROY;
}

/* battleObject_tickDelayedPanelChange_80E292C(r2, r5 = battle object) */
Next battleObject_tickDelayedPanelChange_80E292C(void) {
    /* register form: r4, r6 and r7 are changed around the panel calls but are callee-saved here */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    update_panel_change(G(BattleObject, R5), R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_zeroRelatedHeaderAndFree_80E29E6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80E29E6(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* layout as this function uses it: the whole object header written as one word */
typedef u32 __attribute__((may_alias)) ObjectHeaderWord;

/* Free a battle object, first zeroing the header of its related object (if it
 * has one) so that object is released along with it. */
void free_object_with_related(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;

    if (related != NULL) {
        /* the console's word store ignores the low address bits */
        u8 *header = &related->ObjectHeader;

        header -= (uintptr_t)header & (sizeof(ObjectHeaderWord) - 1);
        *(ObjectHeaderWord *)header = 0;
    }

    call_object_freeMemory_sub_80E29E6(object);
}

/* battleObject_zeroRelatedHeaderAndFree_80E29E6(r5 = battle object) */
Next battleObject_zeroRelatedHeaderAndFree_80E29E6(void) {
    free_object_with_related(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_collectMatchingPanelList_80E29F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_sub_80E29F8(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum { PANEL_COLUMNS_sub_80E29F8 = 6, PANEL_ROWS_sub_80E29F8 = 3 };

/* The panel flags a panel must have and must not have to be listed (layout as this function uses it). */
typedef struct {
    u32 required_flags;
    u32 banned_flags;
} PanelFilter;

/* One panel filter per alliance, after a first word this function does not read. */
typedef struct {
    u32 unk_00;
    PanelFilter alliance_filters[];
} PanelFilterTable;

/* The object's extra vars (layout as this function uses it). */
typedef struct {
    PanelFilterTable *filter_table;
    u32 panel_count;
    u8 panel_list[];
} PanelListVars;

/* List every panel of the 6x3 field that passes the object's panel filter for its alliance.
 * Each entry is one byte, (row << 4) | column, scanned from the last row and column down.
 * The list and its length are kept in the object's extra vars.
 * Returns the required panel flags of the filter. */
u32 collect_matching_panels(BattleObject *obj) {
    PanelListVars *vars = (PanelListVars *)obj->ExtraVars;
    PanelFilter *filter = &vars->filter_table->alliance_filters[obj->Alliance];
    u32 required_flags = filter->required_flags;
    u32 banned_flags = filter->banned_flags;
    u32 count = 0;

    for (u32 row = PANEL_ROWS_sub_80E29F8; row != 0; row--) {
        for (u32 column = PANEL_COLUMNS_sub_80E29F8; column != 0; column--) {
            if (call_object_checkPanelParameters_sub_80E29F8(column, row, required_flags, banned_flags) != 0) {
                vars->panel_list[count] = (row << 4) | column;
                count++;
            }
        }
    }

    vars->panel_count = count;
    return required_flags;
}

/* battleObject_collectMatchingPanelList_80E29F8(r5 = battle object) -> r2 */
Next battleObject_collectMatchingPanelList_80E29F8(void) {
    R2 = collect_matching_panels(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_scanRowForFlaggedPanels ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

enum { ALLIANCE_COUNT_battle_scanRowForFlaggedPanels = 2, PANEL_COLUMN_COUNT = 6 };

/* Panel flag masks for one alliance: bits a panel must have set and bits it must have clear. */
typedef struct {
    u32 RequiredFlags;
    u32 ForbiddenFlags;
} RowScanMasks;

/* layout as this function uses it: one mask pair per alliance after an unused word */
typedef struct {
    u8 pad_00[4];
    RowScanMasks ByAlliance[ALLIANCE_COUNT_battle_scanRowForFlaggedPanels];
} RowScanMaskTable;

/* battle_scanRowForFlaggedPanels: 080E2A30-080E2A64 THUMB, bn6f asm31.s:98507
 *
 * Checks the six panels of the object's current row against its alliance's
 * masks. For each matching panel, appends a packed byte
 * ((panel row << 4) | column) to the object's panel list, then stores the
 * number of matching panels in the object.
 */
scan_row_result scan_row_for_flagged_panels(BattleObject *battle_object) {
    u32 panel_y = battle_object->PanelY;
    u32 alliance = battle_object->Alliance;

    RowScanMaskTable *mask_table = (RowScanMaskTable *)battle_object->ExtraBytes60;

    u32 required_flags = mask_table->ByAlliance[alliance].RequiredFlags;
    u32 forbidden_flags = mask_table->ByAlliance[alliance].ForbiddenFlags;

    u8 *flagged_list = &battle_object->ExtraByte68;
    u32 flagged_count = 0;
    u32 column = PANEL_COLUMN_COUNT;

    do {
        if (check_panel_flags(column, panel_y, required_flags, forbidden_flags).result != 0) {
            /* Pack row and column into one byte and append it to the list. */
            flagged_list[flagged_count] = (panel_y << 4) | column;
            flagged_count++;
        }
        column--;
    } while (column != 0);

    battle_object->ExtraWord64 = flagged_count;

    scan_row_result result = {required_flags, (uintptr_t)battle_object};
    return result;
}

/* Thin adapter. */
Next battle_scanRowForFlaggedPanels(void) {
    scan_row_result res = scan_row_for_flagged_panels(G(BattleObject, R5));
    R2 = res.param2;
    R5 = res.obj;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelInFront ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_checkPanelInFront(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Panel in front of an object (battle_checkPanelInFront).
 * Takes the panel one step ahead of the object. If that panel passes the
 * alliance's panel check, it is written to the object's panel list and the
 * list count is set to 1, otherwise to 0. */

/* Panel flags one alliance requires: all of wanted_set, none of wanted_clear. */
typedef struct {
    u32 wanted_set;
    u32 wanted_clear;
} PanelFlagMasks;

/* layout as this function uses it: one pair of masks per alliance after the first word */
typedef struct {
    u32 unk_00;
    PanelFlagMasks alliance[];
} PanelCheckTable;

void check_panel_in_front(BattleObject *object) {
    u32 front_x = call_object_getFrontDirection_battle_checkPanelInFront(object) + object->PanelX;
    u32 panel_y = object->PanelY;

    PanelCheckTable *table = (PanelCheckTable *)object->ExtraBytes60;
    PanelFlagMasks *masks = &table->alliance[object->Alliance];

    PanelCheckResult_object_checkPanelParameters check =
        check_panel_flags(front_x, panel_y, masks->wanted_set, masks->wanted_clear);

    if (check.result != 0) {
        /* First list entry: panel Y in the high nibble, panel X in the low one. */
        object->ExtraByte68 = (panel_y << 4) | front_x;
        object->ExtraWord64 = 1;
    } else {
        object->ExtraWord64 = 0;
    }
}

Next battle_checkPanelInFront(void) {
    check_panel_in_front(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_recordOwnPanelIfMatch_80E2A9A ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

enum {
    ALLIANCE_COUNT_battleObject_recordOwnPanelIfMatch_80E2A9A = 2,
    /* Thumb address of a routine in IWRAM. The original panel check leaves it behind for this
     * function's caller, and the typed check does not reproduce it (inferred to be the routine
     * that the check calls to look up the panel). */
    PANEL_CHECK_RAM_ROUTINE = 0x3007959
};

/* Panel flag masks for each alliance; layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    struct {
        u32 wantedSet;
        u32 wantedClear;
    } alliance[ALLIANCE_COUNT_battleObject_recordOwnPanelIfMatch_80E2A9A];
} PanelMaskTable;

/* If the object's own panel matches the flag masks of its alliance, record it in the object's panel
 * list and set the count to 1, else to 0. The list starts empty, so the entry goes in the first slot. */
void queue_panel_entry(BattleObject *object) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    PanelMaskTable *masks = (PanelMaskTable *)object->ExtraBytes60;
    u32 alliance = object->Alliance;
    u32 wantedSet = masks->alliance[alliance].wantedSet;
    u32 wantedClear = masks->alliance[alliance].wantedClear;
    u8 *panelList = &object->ExtraByte68;
    u32 count = 0;

    PanelCheckResult_object_checkPanelParameters check = check_panel_flags(panelX, panelY, wantedSet, wantedClear);

    if (check.result != 0) {
        /* Packed entry: Y in the high nibble, X in the low nibble. */
        panelList[count] = (panelY << 4) | panelX;
        count++;
    }
    object->ExtraWord64 = count;
}

/* battleObject_recordOwnPanelIfMatch_80E2A9A: 080E2A9A-080E2ACA THUMB, bn6f asm31.s:99822 Queue the battle object's panel if it is
 * valid. */
Next battleObject_recordOwnPanelIfMatch_80E2A9A(void) {
    queue_panel_entry(G(BattleObject, R5));
    R2 = PANEL_CHECK_RAM_ROUTINE;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType4Obj1FOnPanel_80E2ACA ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_OBJECT_SPAWN_INDEX_battleObject_spawnType4Obj1FOnPanel_80E2ACA = 0x1F /* type-4 object spawned on the panel */
};

/* Spawn type-4 object 0x1F on a panel, with the parent's alliance and facing, linked to a related
 * object. */
SpawnAtPanelResult spawn_type4_at_panel(u32 panelX, u32 panelY, u32 spawnArg2, u32 relatedObject, u32 spawnArg4,
                                        BattleObject *parent) {
    BattleObject *object = spawn_type4(PANEL_OBJECT_SPAWN_INDEX_battleObject_spawnType4Obj1FOnPanel_80E2ACA, panelY,
                                       spawnArg2, relatedObject, spawnArg4)
                               .object;
    /* The second word of the result: the panel column, or the copied alliance once spawned. */
    u32 columnOrAlliance = panelX;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        columnOrAlliance = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = columnOrAlliance;
        /* The related object arrives as an address word: store it into the link as it is. */
        *(u32 *)&object->RelatedObject1Ptr = relatedObject;
    }
    return (SpawnAtPanelResult){object, columnOrAlliance, panelY, relatedObject, parent};
}

/* battleObject_spawnType4Obj1FOnPanel_80E2ACA(r0 = panel X, r1 = panel Y, r2, r3 = related object, r4, r5 = parent) */
Next battleObject_spawnType4Obj1FOnPanel_80E2ACA(void) {
    SpawnAtPanelResult result = spawn_type4_at_panel(R0, R1, R2, R3, R4, G(BattleObject, R5));
    R3 = result.relatedObject;
    R5 = (u32)(uintptr_t)result.parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x20_80E2AE8 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 dispatch_freeze_action(BattleObject *battleObject, u32 spawn_arg);
u32 end_time_freeze(BattleObject *obj);

/* Run one frame of the time-freeze object according to its current state:
 * begin the freeze, run the current freeze action, or end the freeze.
 * Returns the object value the handler leaves behind; beginning the freeze
 * keeps the one passed in. */
static u32 update_timefreeze_object_t4_0x20_80E2AE8(BattleObject *object, u32 object_address, u32 spawn_arg) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        return dispatch_freeze_action(object, spawn_arg);
    case CUR_STATE_DESTROY:
        return end_time_freeze(object);
    default: /* no handler: outside the state table */
        break;
    }
    return object_address;
}

/* t4_0x20_80E2AE8(r2 = spawn argument, r5 = battle object) -> r5 */
Next t4_0x20_80E2AE8(void) {
    R5 = update_timefreeze_object_t4_0x20_80E2AE8(G(BattleObject, R5), R5, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchFreezeAction_80E2B08 ── */
/* the handlers of off_80E2B1C (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void battle_object_phase_step(u32 spawn_arg, BattleObject *object);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E2B1C (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e2b2d, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E2B08 = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E2B08 = 4,
    RUN_BATTLE_OBJECT_SPAWN_ON_PANEL_AND_WAIT_PARAM2_80E2B2C = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E2B08 = 12,
};

/* Pick the handler for the object's current action (dimScreen, drawChipName,
 * the battleObject_spawnOnPanelAndWaitParam2_80E2B2C step, undimScreen) and run it. */
u32 dispatch_freeze_action(BattleObject *battleObject, u32 spawn_arg) {
    u8 action = battleObject->CurAction;
    /* The table holds one code pointer per action; the index is the raw byte, not scaled. */
    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_80E2B08:
        update_dim_screen(battleObject);
        return (uintptr_t)battleObject;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E2B08:
        chip_name_dispatch(battleObject);
        return (uintptr_t)battleObject;
    case RUN_BATTLE_OBJECT_SPAWN_ON_PANEL_AND_WAIT_PARAM2_80E2B2C:
        battle_object_phase_step(spawn_arg, battleObject);
        return (uintptr_t)battleObject;
    case RUN_OBJECT_UNDIM_SCREEN_80E2B08:
        return undim_battle_object(battleObject);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b510) */
        return (uintptr_t)battleObject;
    }
}

/* battleObject_dispatchFreezeAction_80E2B08: the object in R5, the return address in LR */
Next battleObject_dispatchFreezeAction_80E2B08(void) {
    R5 = dispatch_freeze_action(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOnPanelAndWaitParam2_80E2B2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnAtPanelResult spawn_type4_at_panel(u32 panelX, u32 panelY, u32 spawnArg2, u32 relatedObject, u32 spawnArg4,
                                        BattleObject *parent);
/* generated wrapper: battleObject_spawnType4Obj1FOnPanel_80E2ACA calls its typed function spawn_type4_at_panel directly (C values, no guest registers) */
static inline BattleObject *call_sub_80E2ACA(u32 panelX, u32 panelY, u32 spawnArg2, u32 relatedObject, u32 spawnArg4,
                                             BattleObject *parent) {
    return spawn_type4_at_panel(panelX, panelY, spawnArg2, relatedObject, spawnArg4, parent).parent;
}

/* Phase setup for a battle object. On the first tick (PhaseInitialized == 0), set Param2,
 * spawn a type-4 object on the object's panel (handing it the address of Param2) and mark
 * the phase as initialized. Once Param2 is clear, move the object to the wait-timer action
 * and reset its phase. */
void battle_object_phase_step(u32 spawn_arg, BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        u32 panel_x = object->PanelX;
        u32 panel_y = object->PanelY;
        object->Param2 = 1; /* set before the call */
        u32 param1 = object->Param1;
        object = call_sub_80E2ACA(panel_x, panel_y, spawn_arg, (uintptr_t)&object->Param2, param1, object);
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }
    if (object->Param2 == 0) {
        object->CurAction = CUR_ACTION_WAIT_TIMER;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObject_spawnOnPanelAndWaitParam2_80E2B2C(r2 = spawn argument, r5 = battle object) -> r5 (unchanged) */
Next battleObject_spawnOnPanelAndWaitParam2_80E2B2C(void) {
    u32 saved_r4 = R4; /* the original pushes and pops both */
    u32 saved_r5 = R5;
    battle_object_phase_step(R2, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnChipAttackObjectKind20 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

#define CHIP_ATTACK_OBJECT_KIND 0x20

/* Spawn the type-4 object (kind 0x20) for a chip attack and set it up from its
 * parent: panel position, element, alliance/facing, damage and chip ID.
 * spawnZ and spawnParams are only forwarded to the spawner, which also gets
 * panelY and element as its x and y.
 * Returns the new object, or 0 if none could be spawned. */
BattleObject *spawn_chip_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                       BattleObject *parent, u32 damage, u32 chipId) {
    SpawnedBattleObject spawned = spawn_type4(CHIP_ATTACK_OBJECT_KIND, panelY, element, spawnZ, spawnParams);

    if (spawned.object != NULL) {

        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return spawned.object;
}

/* battle_spawnChipAttackObjectKind20(r0 = panel X, r1 = panel Y, r2 = element,
 * r3, r4 = spawner arguments, r5 = parent object, r6 = damage word, r7 = chip ID)
 * -> r0 = new object or 0, r3 = element, r5 = parent */
Next battle_spawnChipAttackObjectKind20(void) {
    u32 element = R2;
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_chip_attack_object(R0, R1, element, R3, R4, G(BattleObject, parent), R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x21_80E2B7C ── */
/*
 * t4_0x21_80E2B7C: State dispatcher for a time-freeze object that also shows a chip name. It starts the freeze,
 * updates the chip name display, and ends the freeze.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E2B7C-080E2B9C THUMB, bn6f asm31.s:99973). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x21_80E2B7C_typed) */
static Next L_t4_0x21_80E2B7C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E2B7C:;
    /* 080E2B7C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E2B7E: ldr r1, off_80E2B8C // =off_80E2B90 */
    r1 = A_off_80E2B90;
    /* 080E2B80: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E2B82: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E2B84: mov lr, pc */
    lr = 0x80E2B88;
    /* 080E2B86: bx r1 */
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
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E2B88, 0)) {
            RET_MISMATCH(0x80E2B88);
        }
    }
    /* 080E2B88: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t4_0x21_80E2B7C_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t4_0x21_80E2B7C);
    LR = return_address;
    return R0;
}

/*
 * t4_0x21_80E2B7C(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x21_80E2B7C(void) {
    R0 = t4_0x21_80E2B7C_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_updateChipNameDisplay ── */
/*
 * object_updateChipNameDisplay: State-handler dispatch for a battle UI object that dims the screen, draws the
 * selected chip's name, and undims it, selected by the object's CurAction.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E2B9C-080E2BC0 THUMB, bn6f asm31.s:99995). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_updateChipNameDisplay_typed) */
static Next L_object_updateChipNameDisplay(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E2B9C:;
    /* 080E2B9C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E2B9E: ldr r1, off_80E2BAC // =off_80E2BB0 */
    r1 = A_off_80E2BB0;
    /* 080E2BA0: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E2BA2: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E2BA4: mov lr, pc */
    lr = 0x80E2BA8;
    /* 080E2BA6: bx r1 */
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
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E2BA8, 0)) {
            RET_MISMATCH(0x80E2BA8);
        }
    }
    /* 080E2BA8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 object_updateChipNameDisplay_typed(u32 a2, u32 a3, u32 a4, u32 battle_object_ptr, u32 a6, u32 a7, u32 a8,
                                              u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = battle_object_ptr;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_object_updateChipNameDisplay);
    LR = return_address;
    return R0;
}

/*
 * object_updateChipNameDisplay(r2 = a2, r3 = a3, r4 = a4, r5 = battle_object_ptr, r6 = a6, r7 = a7, r8 = a8, r9
 * = a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_updateChipNameDisplay(void) {
    R0 = object_updateChipNameDisplay_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_dispatchShuffleAttackPhase_80E2BC0 ── */
/*
 * battleObject_dispatchShuffleAttackPhase_80E2BC0: Proposed name: battleObject_dispatchCurPhaseStep_80E2BC0. Runs the handler for the object's
 * current phase, choosing between the shuffle setup, the timed panel step, and the end check by index.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E2BC0-080E2BE0 THUMB, bn6f asm31.s:100016). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E2BC0_typed) */
static Next L_battleObject_dispatchShuffleAttackPhase_80E2BC0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E2BC0:;
    /* 080E2BC0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E2BC2: ldr r1, off_80E2BD0 // =off_80E2BD4 */
    r1 = A_off_80E2BD4;
    /* 080E2BC4: ldrb r0, [r5,#oBattleObject_CurPhase] */
    r0 = LD8(r5 + oBattleObject_CurPhase);
    /* 080E2BC6: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E2BC8: mov lr, pc */
    lr = 0x80E2BCC;
    /* 080E2BCA: bx r1 */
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
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E2BCC, 0)) {
            RET_MISMATCH(0x80E2BCC);
        }
    }
    /* 080E2BCC: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 sub_80E2BC0_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battleObject_dispatchShuffleAttackPhase_80E2BC0);
    LR = return_address;
    return R0;
}

/*
 * battleObject_dispatchShuffleAttackPhase_80E2BC0(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchShuffleAttackPhase_80E2BC0(void) {
    R0 = sub_80E2BC0_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_initShuffleQuad ── */
/*
 * battle_initShuffleQuad: Initializes a battle object: stores substate 3, packed packed value 0x030201, and 0;
 * shuffles 4 bytes at offset 0x64 via ShuffleByteList_PrimaryRNG with 3 swaps; sets timer=12 and enters phase
 * 4.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E2BE0-080E2C08 THUMB, bn6f asm31.s:100037). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initShuffleQuad_typed) */
static Next L_battle_initShuffleQuad(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz;
L_080E2BE0:;
    /* 080E2BE0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E2BE2: mov r0, #3 */
    r0 = 3;
    /* 080E2BE4: str r0, [r5,#oBattleObject_ExtraVars] */
    ST32(r5 + oBattleObject_ExtraVars, r0);
    /* 080E2BE6: mov r0, #0 */
    r0 = 0;
    /* 080E2BE8: str r0, [r5,#oBattleObject_ExtraVars+8] */
    ST32(r5 + (oBattleObject_ExtraVars + 8), r0);
    /* 080E2BEA: ldr r0, dword_80E2C04 // =0x30201 */
    r0 = 0x30201;
    /* 080E2BEC: str r0, [r5,#oBattleObject_ExtraVars+4] */
    ST32(r5 + (oBattleObject_ExtraVars + 4), r0);
    /* 080E2BEE: mov r0, r5 */
    r0 = r5;
    /* 080E2BF0: add r0, #0x64 */
    r0 = r0 + 0x64;
    /* 080E2BF2: mov r1, #3 */
    r1 = 3;
    /* 080E2BF4: mov r2, #4 */
    r2 = 4;
    /* 080E2BF6: bl ShuffleByteList_PrimaryRNG */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5) LR = (u32)0x80E2BFA | 1u;
        CALL_LEAF(ShuffleByteList_PrimaryRNG, 0x80E2BFA);
        SYNC_CHECK(0x80E2BFA, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E2BFA);
    }
    /* 080E2BFA: mov r0, #0xc */
    r0 = 0xC;
    /* 080E2BFC: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E2BFE: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080E2C00: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080E2C02: pop {pc} */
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
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_initShuffleQuad_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_initShuffleQuad);
    LR = return_address;
    return R0;
}

/*
 * battle_initShuffleQuad(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_initShuffleQuad(void) {
    R0 = battle_initShuffleQuad_typed(R5);
    return DONE;
}

/* ── battle_spawnAtListedPanelsOnTimer_80E2C08 ── */
/*
 * battle_spawnAtListedPanelsOnTimer_80E2C08: Proposed name: battleObject_tickPanelAttackSequence_80E2C08. Counts down a timer and, on each
 * expiry, spawns a child attack on the next panel in the flip direction, then ends the phase when the panel
 * count runs out.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E2C08-080E2C70 THUMB, bn6f asm31.s:100063). Contract: inputs r3 r4 r5 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E2C08_typed) */
static Next L_battle_spawnAtListedPanelsOnTimer_80E2C08(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E2C08:;
    /* 080E2C08: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E2C0A: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E2C0C: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E2C0E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E2C10: bge locret_80E2C58 */
    if (COND_GE) {
        goto L_080E2C58;
    }
    /* 080E2C12: ldr r1, [r5,#oBattleObject_ExtraVars] */
    r1 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080E2C14: sub r1, #1 */
    r1 = SUBS(r1, 1);
    nz = r1;
    /* 080E2C16: str r1, [r5,#oBattleObject_ExtraVars] */
    ST32(r5 + oBattleObject_ExtraVars, r1);
    /* 080E2C18: blt loc_80E2C54 */
    if (COND_LT) {
        goto L_080E2C54;
    }
    /* 080E2C1A: ldr r7, [r5,#oBattleObject_ExtraVars] */
    r7 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080E2C1C: mov r2, #0x64 */
    r2 = 0x64;
    /* 080E2C1E: add r2, r2, r5 */
    r2 = r2 + r5;
    /* 080E2C20: ldrb r2, [r2,r7] */
    r2 = LD8(r2 + r7);
    /* 080E2C22: add r7, #0x68 */
    r7 = r7 + 0x68;
    /* 080E2C24: add r7, r7, r5 */
    r7 = r7 + r5;
    /* 080E2C26: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080E2C28: ldrb r1, [r5,#oBattleObject_DirectionFlip] */
    r1 = LD8(r5 + oBattleObject_DirectionFlip);
    /* 080E2C2A: bl object_getPanelInFlipDirection */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E2C2E | 1u;
        CALL_LEAF(object_getPanelInFlipDirection, 0x80E2C2E);
        SYNC_CHECK(0x80E2C2E, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E2C2E);
    }
    /* 080E2C2E: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E2C4E;
    }
    /* 080E2C30: beq loc_80E2C4E */
    /* 080E2C32: ldr r6, [r5,#oBattleObject_DamageAndStaminaDamageCounterDisabler] */
    r6 = LD32(r5 + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    /* 080E2C34: ldrh r2, [r5,#oBattleObject_Z16Save] */
    r2 = LD16(r5 + oBattleObject_Z16Save);
    /* 080E2C36: add r6, r6, r2 */
    r6 = r6 + r2;
    /* 080E2C38: ldrb r2, [r5,#oBattleObject_Element] */
    r2 = LD8(r5 + oBattleObject_Element);
    /* 080E2C3A: push {r0-r2} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
    }
    /* 080E2C3C: bl battle_spawnType3Obj45AtPanel_80CCC26 */
    {
        R2 = r2;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4, R5) LR = (u32)0x80E2C40 | 1u;
        CALL_LEAF(battle_spawnType3Obj45AtPanel_80CCC26, 0x80E2C40);
        SYNC_CHECK(0x80E2C40, R4, R5);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E2C40);
    }
    /* 080E2C40: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E2C4C;
    }
    /* 080E2C42: beq loc_80E2C4C */
    /* 080E2C44: ldrb r1, [r0,#oObjectHeader_Flags] */
    r1 = LD8(r0);
    /* 080E2C46: mov r2, #0x10 */
    r2 = 0x10;
    /* 080E2C48: orr r1, r2 */
    r1 = r1 | r2;
    /* 080E2C4A: strb r1, [r0,#oObjectHeader_Flags] */
    ST8(r0, r1);
L_080E2C4C:;
    /* 080E2C4C: pop {r0-r2} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        SP = a + 12;
    }
L_080E2C4E:;
    /* 080E2C4E: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 080E2C50: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E2C52: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
L_080E2C54:;
    /* 080E2C54: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080E2C56: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E2C58:;
    /* 080E2C58: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r3,
 * r4, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E2C08_typed(u32 a3, u32 a4, u32 a5) {
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_spawnAtListedPanelsOnTimer_80E2C08);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnAtListedPanelsOnTimer_80E2C08(r3 = a3, r4 = a4, r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6
 * r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_spawnAtListedPanelsOnTimer_80E2C08(void) {
    R0 = sub_80E2C08_typed(R3, R4, R5);
    return DONE;
}

/* ── sub_80E2C70 ── */
/*
 * sub_80E2C70: Proposed name: battleObject_resetActionWhenIdle_80E2C70. When a counter in the object's extra
 * vars reaches zero, switches the object to action 0x0C and resets its phase to the start.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E2C70-080E2C80 THUMB, bn6f asm31.s:100117). Contract: inputs r5 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E2C70_typed) */
static Next L_sub_80E2C70(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E2C70:;
    /* 080E2C70: ldr r0, [r5,#oBattleObject_ExtraVars+8] */
    r0 = LD32(r5 + (oBattleObject_ExtraVars + 8));
    /* 080E2C72: tst r0, r0 */
    nz = r0 & r0;
    /* 080E2C74: bne locret_80E2C7E */
    if (COND_NE) {
        goto L_080E2C7E;
    }
    /* 080E2C76: mov r0, #0xc */
    r0 = 0xC;
    /* 080E2C78: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E2C7A: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E2C7C: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E2C7E:;
    /* 080E2C7E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E2C70_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_80E2C70);
    LR = return_address;
    return R0;
}

/*
 * sub_80E2C70(r5 = a5) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80E2C70(void) {
    R0 = sub_80E2C70_typed(R5);
    return DONE;
}

/* ── battle_spawnObj21Init ── */
/*
 * battle_spawnObj21Init: Spawns battle object 0x21 via object_spawnType4 and, on success, initializes several
 * of its fields from the caller's registers and a source object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E2C80-080E2CA4
 * THUMB, bn6f asm31.s:100135). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnObj21Init_typed) */
static Next L_battle_spawnObj21Init(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E2C80: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E2C82: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080E2C84: mov r0, #0x21 */
    r0 = 0x21;
    /* 080E2C86: bl object_spawnType4 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x80E2C8A | 1u;
        CALL_LEAF(object_spawnType4, 0x80E2C8A);
        SYNC_CHECK(0x80E2C8A, R6, R7);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E2C8A);
    }
    /* 080E2C8A: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E2C8C: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080E2C8E: beq locret_80E2CA0 */
    if (COND_EQ) {
        goto L_080E2CA0;
    }
    /* 080E2C90: strb r1, [r0,#0x12] */
    ST8(r0 + 0x12, r1);
    /* 080E2C92: strb r2, [r0,#0x13] */
    ST8(r0 + 0x13, r2);
    /* 080E2C94: strb r3, [r0,#0xe] */
    ST8(r0 + 0xE, r3);
    /* 080E2C96: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080E2C98: ldrh r1, [r5,#0x16] */
    r1 = LD16(r5 + 0x16);
    /* 080E2C9A: strh r1, [r0,#0x16] */
    ST16(r0 + 0x16, r1);
    /* 080E2C9C: str r6, [r0,#0x2c] */
    ST32(r0 + 0x2C, r6);
    /* 080E2C9E: str r7, [r0,#0x30] */
    ST32(r0 + 0x30, r7);
L_080E2CA0:;
    /* 080E2CA0: pop {pc} */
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
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void battle_spawnObj21Init_typed(u32 stack_arg_word, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = stack_arg_word;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_spawnObj21Init);
    LR = return_address;
}

/*
 * battle_spawnObj21Init(r0 = stack_arg_word, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) ->
 * nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnObj21Init(void) {
    battle_spawnObj21Init_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── t4_0x22_80E2CA4 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 update_time_freeze_object_sub_80E2CC4(BattleObject *object);
u32 end_time_freeze(BattleObject *obj);

/* Run the handler for the object's current state: time-freeze begin, update or end.
 * Returns the object address as the handler leaves it. */
static u32 run_timefreeze_state(BattleObject *obj, u32 object_address) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE: /* time freeze state begin */
        object_timefreeze_begin(obj);
        break;
    case CUR_STATE_UPDATE:
        return update_time_freeze_object_sub_80E2CC4(obj);
    case CUR_STATE_DESTROY:
        return end_time_freeze(obj);
    default:
        break; /* no handler: the table has only these three states */
    }
    return object_address;
}

/* t4_0x22_80E2CA4(r5 = battle object) -> r5 as the state handler leaves it */
Next t4_0x22_80E2CA4(void) {
    u32 object_address = R5;
    R5 = run_timefreeze_state(G(BattleObject, object_address), object_address);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezeAction_80E2CC4 ── */
/* the handlers of off_80E2CD8 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void run_object_phase_battleObject_dispatchTimeFreezePhase_80E2CE8(BattleObject *object);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E2CD8 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e2ce9, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E2CC4 = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E2CC4 = 4,
    RUN_BATTLE_OBJECT_DISPATCH_TIME_FREEZE_PHASE_80E2CE8 = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E2CC4 = 12,
};

/* Run the current phase of a time-freeze battle object: dim the screen, draw the
 * chip name, run the freeze effect, then undim the screen.
 * CurAction is a byte offset into the handler table (0, 4, 8, 12). */
u32 update_time_freeze_object_sub_80E2CC4(BattleObject *object) {
    u8 action = object->CurAction;

    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_80E2CC4:
        update_dim_screen(object);
        return (uintptr_t)object;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E2CC4:
        chip_name_dispatch(object);
        return (uintptr_t)object;
    case RUN_BATTLE_OBJECT_DISPATCH_TIME_FREEZE_PHASE_80E2CE8:
        run_object_phase_battleObject_dispatchTimeFreezePhase_80E2CE8(object);
        return (uintptr_t)object;
    case RUN_OBJECT_UNDIM_SCREEN_80E2CC4:
        return undim_battle_object(object);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4903b500) */
        return (uintptr_t)object;
    }
}

/* battleObject_dispatchTimeFreezeAction_80E2CC4(r5 = battle object); registers and flags come back from the phase handler */
Next battleObject_dispatchTimeFreezeAction_80E2CC4(void) {
    R5 = update_time_freeze_object_sub_80E2CC4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezePhase_80E2CE8 ── */
void update_panel_mark_timer(BattleObject *obj);
void tick_panel_effect(BattleObject *object);
u32 wait_60_frames(BattleObject *object);

/* CurPhase is a byte offset into the phase handler table, hence the steps of four. */
enum { PHASE_MARK_PANELS = 0, PHASE_PANEL_EFFECT_TICK = 4, PHASE_WAIT_60_FRAMES = 8 };

/* Per-frame update of a battle object: run the handler for its current phase. */
void run_object_phase_battleObject_dispatchTimeFreezePhase_80E2CE8(BattleObject *object) {
    switch (object->CurPhase) {
    case PHASE_MARK_PANELS:
        update_panel_mark_timer(object);
        break;
    case PHASE_PANEL_EFFECT_TICK:
        tick_panel_effect(object);
        break;
    case PHASE_WAIT_60_FRAMES:
        wait_60_frames(object);
        break;
    default:
        break; /* past the three-entry table: not a phase of this object */
    }
}

/* battleObject_dispatchTimeFreezePhase_80E2CE8(r5 = battle object) */
Next battleObject_dispatchTimeFreezePhase_80E2CE8(void) {
    u32 saved_r4 = R4;
    run_object_phase_battleObject_dispatchTimeFreezePhase_80E2CE8(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_markPanelsOrLeaveAction_80E2D08 ── */
u32 mark_matching_panels_with_timer(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    /* The next phase once panels are marked (not the teardown phase). */
    PHASE_AFTER_PANEL_MARK = 4,
    /* Sound effect played when panels are marked. */
    PANELS_MARKED_SOUND = 0x91,
    /* Only queued: the queued m4a_SongNumStart never reads it. */
    PANELS_MARKED_SOUND_PARAM = 0,
};

/* Mark matching panels for this battle object and advance its state. */
void update_panel_mark_timer(BattleObject *obj) {
    if (mark_matching_panels_with_timer(obj) != 0) {
        /* Panels were marked: play the sound and move to the next phase. */
        play_sound_effect(PANELS_MARKED_SOUND, PANELS_MARKED_SOUND_PARAM);
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_PANEL_MARK;
        return;
    }

    /* Nothing matched: reset the timer, switch to the wait action, clear the phase. */
    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_markPanelsOrLeaveAction_80E2D08(battle object) */
Next battleObject_markPanelsOrLeaveAction_80E2D08(void) {
    u32 saved_r4 = R4;
    update_panel_mark_timer(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_panelEffectTickHandler ── */
FieldPanelScan scan_field_panels(BattleObject *obj);

enum {
    PANEL_EFFECT_PERIOD = 0x1E, /* frames between panel scans */
    PANEL_EFFECT_END_PHASE = 8  /* stored with PhaseInitialized = 0 */
};

/* Every PANEL_EFFECT_PERIOD frames, spawn a child on the field panels. The effect ends when there was no panel for a
 * child, or when the number of scans in the first extra word runs out. */
void tick_panel_effect(BattleObject *object) {
    object->Timer--;
    if ((s16)object->Timer >= 0) {
        return;
    }
    object->Timer = PANEL_EFFECT_PERIOD;
    if (scan_field_panels(object).spawnCount != 0) {
        object->ExtraWord60--;
        if (object->ExtraWord60 != 0) {
            return;
        }
    }
    object->CurPhaseAndPhaseInitialized = PANEL_EFFECT_END_PHASE;
}

/* battle_panelEffectTickHandler(r5 = battle object) */
Next battle_panelEffectTickHandler(void) {
    tick_panel_effect(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWait60Frames ── */
enum { WAIT_FRAMES_battle_objectPhaseWait60Frames = 60, ACTION_AFTER_WAIT_battle_objectPhaseWait60Frames = 0xC };

/* Battle object phase: wait 60 frames, then switch to the next action
 * and reset the phase state. */
u32 wait_60_frames(BattleObject *object) {
    u32 result;
    u32 remaining;

    if (object->PhaseInitialized == 0) {
        object->Timer = WAIT_FRAMES_battle_objectPhaseWait60Frames;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result = object->Timer;
    remaining = result - 1;
    object->Timer = remaining;

    /* The timer has run out once it drops below zero. */
    if ((s32)remaining < 0) {
        object->CurAction = ACTION_AFTER_WAIT_battle_objectPhaseWait60Frames;
        object->CurPhaseAndPhaseInitialized = 0;
        remaining = 0;
    }

    return result;
}

Next battle_objectPhaseWait60Frames(void) {
    u32 result = wait_60_frames(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnChipObject ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

#define CHIP_OBJECT_TYPE4_INDEX 0x22

/* Spawn a chip's type-4 battle object on a panel, owned by `parent` and on the same side.
 * Returns the new chip object, or 0 if none could be spawned. */
BattleObject *spawn_chip_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                                u32 damage, u32 chipId) {
    SpawnedBattleObject spawned = spawn_type4(CHIP_OBJECT_TYPE4_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->Alliance = parent->Alliance;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return spawned.object;
}

/* object_spawnChipObject(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn arguments,
 * r5 = parent object, r6 = damage, r7 = chip ID) -> r0 = new object or 0, r3 = element */
Next object_spawnChipObject(void) {
    u32 element = R2;
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_chip_object(R0, R1, element, R3, R4, G(BattleObject, parent), R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_markMatchingPanelsWithTimer_80E2D98 ── */
PanelTypeCheck check_panel_type_matches_value(u32 panelX, u32 panelY, u32 wantedType);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 set_panel_alliance_timer_short(u32 alliance);

enum {
    FIRST_PANEL_COLUMN = 1,
    LAST_PANEL_COLUMN = 6,
    FIRST_PANEL_ROW = 1,
    LAST_PANEL_ROW = 3,
    PANEL_MARK_EFFECT = 0x3B, /* parameters of the effect spawned on each marked panel */
};

/* For every panel of the 6x3 field that passes the panel check for this object's
 * alliance: spawn an effect on it and start its short alliance timer. The number
 * of panels marked is stored in the object's extra vars and returned.
 * last_panel_value receives what the last panel's final step leaves for the caller:
 * the alliance from its check, or the timer value if that panel was marked. */
static u32 mark_panels(BattleObject *object, u32 *last_panel_value) {
    u32 marked_count = 0;

    for (u32 column = FIRST_PANEL_COLUMN; column <= LAST_PANEL_COLUMN; column++) {
        for (u32 row = FIRST_PANEL_ROW; row <= LAST_PANEL_ROW; row++) {
            PanelTypeCheck check = check_panel_type_matches_value(column, row, object->Alliance);
            *last_panel_value = check.alliance;
            if (check.matches == 0) {
                continue;
            }

            PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(column, row);
            spawn_effect_object_0(position.x, position.y, 0, PANEL_MARK_EFFECT);
            set_panel_alliance_timer_short(column);
            *last_panel_value = 1; /* the short timer value */
            marked_count++;
        }
    }

    object->ExtraWord60 = marked_count;
    return marked_count;
}

u32 mark_matching_panels_with_timer(BattleObject *object) {
    u32 last_panel_value;
    return mark_panels(object, &last_panel_value);
}

/* battleObject_markMatchingPanelsWithTimer_80E2D98(r5 = battle object) -> r0 = panels marked */
Next battleObject_markMatchingPanelsWithTimer_80E2D98(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5; /* the effect spawn's code may change these; the caller's values are kept */
    u32 last_panel_value;
    R0 = mark_panels(G(BattleObject, R5), &last_panel_value);
    R2 = last_panel_value;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_scanFieldPanelsEffect ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
u32 spawn_owned_type3_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg3, u32 spawn_arg4, BattleObject *owner,
                             u32 damage);

/* Panels are scanned from the last column/row down to 1. */
enum {
    FIELD_COLUMNS = 6,
    FIELD_ROWS = 3,
};

/* The damage word handed to each spawned child. */
static u32 child_damage_word(const BattleObject *obj) {
    return obj->DamageAndStaminaDamageCounterDisabler + obj->Z16Save;
}

/* Spawn a child (type 0x46) on every field panel that passes the panel filter
 * of the object's alliance. Each child is told how many were spawned before it. */
FieldPanelScan scan_field_panels(BattleObject *obj) {
    const Rec_byte_80E2E24 *filter = &byte_80E2E24[obj->Alliance];
    FieldPanelScan scan;

    scan.requiredFlags = filter->unk_00;
    scan.forbiddenFlags = filter->unk_04;
    scan.spawnCount = 0;

    for (u32 panelX = FIELD_COLUMNS; panelX != 0; panelX--) {
        for (u32 panelY = FIELD_ROWS; panelY != 0; panelY--) {
            if (check_panel_flags(panelX, panelY, scan.requiredFlags, scan.forbiddenFlags).result == 0) {
                continue;
            }

            u32 element = obj->Element;
            u32 height = obj->Z16Save;
            spawn_owned_type3_object(panelX, panelY, element, height, scan.spawnCount, obj, child_damage_word(obj));
            scan.spawnCount++;
        }
    }
    return scan;
}

/* battle_scanFieldPanelsEffect(r5 = battle object) -> r0 = number of children spawned */
Next battle_scanFieldPanelsEffect(void) {
    u32 entryR4 = R4, owner = R5, entryR6 = R6;
    R6 = child_damage_word(G(BattleObject, R5)); /* the spawn routine takes the damage word here */
    FieldPanelScan scan = scan_field_panels(G(BattleObject, R5));
    R0 = scan.spawnCount, R1 = 0; /* r1: row counter after the scan */
    R2 = scan.requiredFlags, R3 = scan.forbiddenFlags;
    R4 = entryR4, R5 = owner, R6 = entryR6; /* the owner stays in place */
    SET_FLAGS_ADD(scan.spawnCount, 0);
    RETURN_TO_CALLER();
}
