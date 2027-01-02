/*
 * battle/player_states.c
 * The states of the player object: intro, hit, paralysis, pushed moves, and deletion.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_applyDimmerShaderTo_801728E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8(void) {
    return is_battle_flag_0x40_set();
}

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter();
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_setColorShader(u32 color_shader, ObjectHeader *header) {
    u32 result = set_color_shader(color_shader, header);
    return (u32)(uintptr_t)header + result;
}

/* One entry of the per-alliance array at unk_2036120; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x50];
    u8 DimmerEnabled;
    u8 pad_51[0x17F];
} DimmerEntry;

enum {
    PULSE_CYCLE_MASK = 0x1F /* the shader pulse repeats every 32 counter steps */
};

/* Dimmer shader for one battle object: if the battle test flag is set, the object
 * has a current action, and its alliance's entry enables the dimmer, apply the
 * color shader picked from the pulse table.
 * The passed-through value is returned unchanged on the early-exit paths. */
u32 battle_applyDimmerShader(u32 passed_through, BattleObject *object) {
    const DimmerEntry *entries;
    u32 pulse_step;
    u32 shade_level;
    u32 color_shader;

    if (call_battle_testFlag0x40_800A8F8() == 0) {
        return passed_through;
    }

    if (object->CurAction == 0) {
        return passed_through;
    }

    call_getEntryPtr_2036120_1D0_802E070(object->Alliance);
    entries = (const DimmerEntry *)&unk_2036120;
    if (entries[object->Alliance].DimmerEnabled == 0) {
        return passed_through;
    }

    /* The chip use frame counter drives the pulse; the shader puts the same
     * level in both of its two low 5-bit color channels. */
    pulse_step = call_battle_getStateUnk40_800A704() & PULSE_CYCLE_MASK;
    shade_level = byte_80172C8[pulse_step];
    color_shader = shade_level + (shade_level << 5);

    return call_sprite_setColorShader(color_shader, (ObjectHeader *)object);
}

/* battle_applyDimmerShaderTo_801728E(r5 = battle object, r3 = passed-through value) -> r3 */
Next battle_applyDimmerShaderTo_801728E(void) {
    R3 = battle_applyDimmerShader(R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── playerObject_init_80172F0 ── */
void dispatch_actor_handler(u32 *actor_type_tables, u32 ai_data, BattleObject *object, u32 caller_data,
                            u32 caller_value);
NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset);
NaviStatsAddr write_navi_stats_byte(BattleObject *battle_object, u32 offset, u8 value);
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
NaviPaletteLookup look_up_navi_palette(BattleObject *battle_obj, u32 last_operand);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void apply_status_tick_damage(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 no_custom_plus_status(void);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 init_player_hp_from_stats(BattleObject *object);
void init_navi_battle_state(BattleObject *object, u32 leftover_y, u32 *collision_addr);
ElementWeaknessSetup apply_navi_element_weakness(BattleObject *battle_object);
void set_object_text_id(BattleObject *battleObject, u32 textId);
void dispatch_mode_dispatchMode_8011268(u32 mode, u32 spawn_z, BattleObject *object);
u32 open_battle_turn(BattleObject *object, u32 init_arg, u32 reset_arg);
void run_battle_effect_handler(BattleObject *battle_object);
void register_custom_arm(BattleObject *battleObject, u32 *searchResult);
AIStepDeltaX computeAIStepForwardDeltaX(u32 pairIndex, BattleObject *object);
GaugeAnimResult set_gauge_anim_for_key(u32 param_a, u32 param_b, u32 key);
u32 get_battle_effects_GetBattleEffects(void);
InvertResult battle_network_invert(u32 value);
SlotReleaseResult release_slot_by_value(u32 value);
NonstandardBoardFlagResult enable_ai_flag_for_nonstandard_board(BattleObject *battle_object, u32 previous_flags,
                                                                u32 previous_ai_data_address);
void spawn_charge_shot_charge(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, BattleObject **slot);
void dispatch_actor_by_type_and_ai_index(u32 *actorTypeTable, BattleObject *actor, u32 handlerValue, u32 handlerData,
                                         u32 handlerExtra);
u32 dispatch_popup_for_object(u32 object_addr, BattleObject *battle_object, u32 routine_arg);
void setup_alliance_entry_kind3(BattleObject *battle);
void navi_stat_damage_tick(BattleObject *object, BattleObject *object_addr);

enum {
    PLAYER_STAT_START_TRANSFORMATION = 0x17, /* offset in NaviStats */
    PLAYER_SPRITE_FLAGS = 0x80,
    PLAYER_COLLISION_SELF = 1, /* rows of the collision type tables */
    PLAYER_COLLISION_TARGET = 2,
    PLAYER_GAUGE_POINT = 3, /* the pair of offsets where the gauge bar goes */
    PLAYER_EFFECT_CONTROL_INVERT = 8
};

/* The sprite of the navi and of the transformation that the battle starts with. */
static void load_player_sprite(BattleObject *object) {
    ObjectHeader *sprite = (ObjectHeader *)object;
    u32 transformation = read_alliance_navi_stat(object, offsetof(NaviStats, Transformation)).value;
    u32 navi = read_alliance_navi_stat(object, offsetof(NaviStats, NaviIndex)).value;
    u32 category;
    u32 index = chip_class_lookup(navi, transformation, &category);
    load_object_sprite_sprite_load(PLAYER_SPRITE_FLAGS, category, index, sprite);
    load_sprite_animation_data_sprite_loadAnimationData(sprite);
    set_sprite_shadow_flags(sprite);
    object->CurAnim = 0;
    set_sprite_animation_sprite_setAnimation(sprite, 0);
    load_sprite_animation_data_sprite_loadAnimationData(sprite);
    set_sprite_palette(look_up_navi_palette(object, 0).choice.palette, sprite);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
}

/* Where the charge object of a player starts. The original sets no position: these are the values that the calls before the
 * spawn leave. */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} ChargeObjectStart;

/* The gauge bar over the player. While the controls are inverted only the other side keeps its bar. */
static ChargeObjectStart set_up_player_gauge(BattleObject *object) {
    u32 unused_slot = 0;
    register_custom_arm(object, &unused_slot);
    AIStepDeltaX place = computeAIStepForwardDeltaX(PLAYER_GAUGE_POINT, object);
    GaugeAnimResult gauge = set_gauge_anim_for_key(place.delta, 0 - place.pairSecond, (uintptr_t)object);
    ChargeObjectStart start = {PLAYER_EFFECT_CONTROL_INVERT, gauge.in_use, gauge.slots_left};
    if (get_battle_effects_GetBattleEffects() & PLAYER_EFFECT_CONTROL_INVERT) {
        InvertResult inverted = battle_network_invert(object->Alliance);
        start.x = (uintptr_t)inverted.battle_state;
        start.y = inverted.player_side;
        if (inverted.result != 0) {
            SlotReleaseResult released = release_slot_by_value((uintptr_t)object);
            start.y = released.last_flag;
            start.z = released.remaining;
        }
    }
    return start;
}

/* First frame of a player's object: sprite, collision, HP, the effects of the folder and the board, gauge bar and charge
 * object. Without memory for the collision data the object is taken out again. The parameters after the object are for
 * the handlers of its kind. */
void init_player_object(BattleObject *object, u32 ai_data, u32 reset_value, u32 attack_vars, u32 collision_data) {
    dispatch_actor_handler(off_800F36C, ai_data, object, attack_vars, collision_data);
    write_navi_stats_byte(object, offsetof(NaviStats, Transformation),
                          read_navi_stats_byte(object->Alliance, PLAYER_STAT_START_TRANSFORMATION).value);
    load_player_sprite(object);
    apply_status_tick_damage(object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }
    u32 frozen_flags = 0;
    setup_collision_data_reporting_frozen_flags(collision, object, object, PLAYER_COLLISION_SELF,
                                                PLAYER_COLLISION_TARGET, no_custom_plus_status(), &frozen_flags);
    u32 max_hp = init_player_hp_from_stats(object);
    u32 unused_collision_addr = 0;
    init_navi_battle_state(object, max_hp, &unused_collision_addr);
    apply_navi_element_weakness(object);

    u32 transformation = read_alliance_navi_stat(object, offsetof(NaviStats, Transformation)).value;
    if (read_alliance_navi_stat(object, offsetof(NaviStats, NaviIndex)).value == 0) {
        set_object_text_id(object, transformation);
    }
    /* the original gives no height: this is what the collision setup leaves */
    dispatch_mode_dispatchMode_8011268(transformation, A_byte_8019C7C, object);
    open_battle_turn(object, (uintptr_t)object->AIDataPtr, reset_value);
    run_battle_effect_handler(object);
    ChargeObjectStart start = set_up_player_gauge(object);
    AIData *ai = object->AIDataPtr;
    NonstandardBoardFlagResult board = enable_ai_flag_for_nonstandard_board(object, start.x, start.z);
    spawn_charge_shot_charge(board.flags, start.y, board.ai_data_address, (uintptr_t)ai, object,
                             &ai->SubordinateAIObjectPtr);
    dispatch_actor_by_type_and_ai_index(off_800F388, object, (uintptr_t)ai, (uintptr_t)&ai->SubordinateAIObjectPtr,
                                        collision_data);
    if (read_navi_stats_byte(object->Alliance, offsetof(NaviStats, Transformation)).value == 0) {
        dispatch_popup_for_object((uintptr_t)object, object, 0);
    }
    setup_alliance_entry_kind3(object);
    navi_stat_damage_tick(object, object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next playerObject_init_80172F0(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    init_player_object(G(BattleObject, object), R4, R6, R7, R8);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_flashWhiteAndDispatchPhase_80173F4 ── */
/* Phase handler addresses in off_801740C, including the Thumb bit. */
#define PHASE_HANDLER_00 0x0801741Du /* battle_destroyBattleObject_801741C + 1 */
#define PHASE_HANDLER_04 0x0801746Fu /* battleObject_beginDestructionSequence_801746E + 1 */
#define PHASE_HANDLER_08 0x080174ABu /* battle_objectTickTimerAndSetPhaseC_80174AA + 1 */
#define PHASE_HANDLER_0C 0x080174BFu /* battle_tickIntroState_80174BE + 1 */

/* CurPhase is a byte offset into the phase handler table. */
enum {
    PHASE_DESTROY = 0x0,
    PHASE_BEGIN_DESTRUCTION = 0x4,
    PHASE_TICK_TIMER = 0x8,
    PHASE_TICK_INTRO = 0xC,
};

FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);
void destroy_battle_object_battle_destroyBattleObject_801741C(BattleObject *object);
void begin_destruction_sequence(BattleObject *obj, u32 entry_r2);
void tick_object_timer_and_set_phase_c(BattleObject *obj);
IntroResult tick_intro(BattleObject *object);

/* Flash the battle object white, then run its current phase handler.
 * The handler's address and the sprite's address are handed back to the caller,
 * and are stored before the handler runs so that the handler may replace them. */
static void flash_white_then_run_phase(BattleObject *obj, u32 *handler_address, u32 *sprite_address) {
    FinalPaletteResult palette = force_white_palette_sprite_forceWhitePalette((ObjectHeader *)obj);

    switch (obj->CurPhase) {
    case PHASE_DESTROY:
        *handler_address = PHASE_HANDLER_00;
        *sprite_address = (uintptr_t)palette.sprite;
        destroy_battle_object_battle_destroyBattleObject_801741C(obj);
        break;
    case PHASE_BEGIN_DESTRUCTION:
        *handler_address = PHASE_HANDLER_04;
        *sprite_address = (uintptr_t)palette.sprite;
        begin_destruction_sequence(obj, palette.mask);
        break;
    case PHASE_TICK_TIMER:
        *handler_address = PHASE_HANDLER_08;
        *sprite_address = (uintptr_t)palette.sprite;
        tick_object_timer_and_set_phase_c(obj);
        break;
    case PHASE_TICK_INTRO:
        *handler_address = PHASE_HANDLER_0C;
        *sprite_address = (uintptr_t)palette.sprite;
        tick_intro(obj);
        break;
    default:
        /* not a phase in the handler table */
        break;
    }
}

Next battleObject_flashWhiteAndDispatchPhase_80173F4(void) {
    flash_white_then_run_phase(G(BattleObject, R5), &R1, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_destroyBattleObject_801741C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

void clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(BattleObject *battle_object);
/* generated wrapper: battle_ClearObjectCollisionResult_801A5E2 calls its typed function clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2 directly (C values, no guest registers) */
static inline void call_battle_ClearObjectCollisionResult_801A5E2(BattleObject *battle_object) {
    clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(battle_object);
}

void battle_resetCollisionState(BattleObject *battleObject_addr);
/* generated wrapper: battle_resetCollisionState_80101C4 calls its typed function battle_resetCollisionState directly (C values, no guest registers) */
static inline void call_battle_resetCollisionState_80101C4_battle_destroyBattleObject_801741C(
    BattleObject *battleObject_addr) {
    battle_resetCollisionState(battleObject_addr);
}

void clear_pwr_atk_state(BattleObject *battle_object);
/* generated wrapper: battleObject_clearPwrAtkState_8012EA8 calls its typed function clear_pwr_atk_state directly (C values, no guest registers) */
static inline void call_battleObject_clearPwrAtkState_8012EA8_battle_destroyBattleObject_801741C(
    BattleObject *battle_object) {
    clear_pwr_atk_state(battle_object);
}

SlotReleaseResult release_slot_by_value(u32 value);
/* generated wrapper: releaseSlotByValue_801DC36 calls its typed function release_slot_by_value directly (C values, no guest registers) */
static inline void call_releaseSlotByValue_801DC36(u32 value) {
    release_slot_by_value(value);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_destroyBattleObject_801741C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_destroyBattleObject_801741C(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battle_destroyBattleObject_801741C(u32 gridX, u32 gridY,
                                                                                     u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void clear_AI_data_and_barrier(BattleObject *battleObject_addr);
/* generated wrapper: battle_clearAIDataAndBarrier_801A7F4 calls its typed function clear_AI_data_and_barrier directly (C values, no guest registers) */
static inline void call_battle_clearAIDataAndBarrier_801A7F4(BattleObject *battleObject_addr) {
    clear_AI_data_and_barrier(battleObject_addr);
}

u32 remove_actor_from_battle(BattleObject *battle_object_addr);
/* generated wrapper: relatedToIsBattleOver_800A11C calls its typed function remove_actor_from_battle directly (C values, no guest registers) */
static inline void call_relatedToIsBattleOver_800A11C(BattleObject *battle_object_addr) {
    remove_actor_from_battle(battle_object_addr);
}

DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C(u32 dispatch_state) {
    dispatch_destroy_events(G(BattleObject, dispatch_state));
}

enum {
    DESTROYED_OBJECT_NO_CHIP = 0xFFFF /* halfword -1: no chip selected */
};

/* Tear down a battle object: clear its collision and attack state, release its
 * panel reservation and AI link, then fire its destroy events. */
void destroy_battle_object_battle_destroyBattleObject_801741C(BattleObject *object) {
    call_object_clearCollisionRegion(object);
    call_battle_ClearObjectCollisionResult_801A5E2(object);
    call_battle_resetCollisionState_80101C4_battle_destroyBattleObject_801741C(object);
    call_battleObject_clearPwrAtkState_8012EA8_battle_destroyBattleObject_801741C(object);
    call_releaseSlotByValue_801DC36((uintptr_t)object);

    /* No chips held, and no chip selected. */
    object->ChipsHeld = 0;
    object->Chip = DESTROYED_OBJECT_NO_CHIP;

    /* Apply the object's flip to its sprite, then release its future panel reservation. */
    u32 flip = call_object_getFlip_battle_destroyBattleObject_801741C(object);
    call_sprite_setFlip_battle_destroyBattleObject_801741C(flip, (uintptr_t)object);
    u32 panel_x = object->FuturePanelX;
    u32 panel_y = object->FuturePanelY;
    call_object_removePanelReserve_battle_destroyBattleObject_801741C(panel_x, panel_y, (uintptr_t)object);
    call_battle_clearAIDataAndBarrier_801A7F4(object);

    /* Unlink the subordinate AI object, if one is set. */
    AIData *ai_data = object->AIDataPtr;
    if (ai_data->SubordinateAIObjectPtr != 0) {
        ai_data->SubordinateAIObjectPtr = NULL;
    }

    /* Param2 is 0: also run the battle-over check. */
    if (object->Param2 < 1) {
        call_relatedToIsBattleOver_800A11C(object);
    }

    call_battle_dispatchDestroyEvents_802EF5C((uintptr_t)object);
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* battle_destroyBattleObject_801741C: r5 = object; no results written here. */
Next battle_destroyBattleObject_801741C(void) {
    u32 saved_r5 = R5;
    destroy_battle_object_battle_destroyBattleObject_801741C(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_beginDestructionSequence_801746E ── */
u32 battle_time_stop_flag(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum { DESTRUCTION_SOUND = 0x6C, DESTRUCTION_EFFECTS = 2, DESTRUCTION_EFFECT_PARAMS = 3, DESTRUCTION_FRAMES = 0x15 };

/* Start the object's destruction, unless time is stopped: switch it to animation 2 and let the animator run
 * again, unlink its paired object, clear the AI scratch fields, play the sound, spawn two effects and wait
 * DESTRUCTION_FRAMES frames. */
void begin_destruction_sequence(BattleObject *obj, u32 sound_param) {
    if (battle_time_stop_flag() != 0) {
        return;
    }

    obj->CurAnim = CUR_ANIM_SETTLE;
    obj->RelatedObject1Ptr = NULL;
    obj->PreventAnim = 0;

    AIData *ai = obj->AIDataPtr;
    ai->AIScriptOffset = 0;
    ai->TempAttackObjectPtr = NULL;

    play_sound_effect(DESTRUCTION_SOUND, sound_param);

    for (int effects = 0; effects < DESTRUCTION_EFFECTS; effects++) {
        spawn_effect_object_0_report(obj->XCoord, obj->YCoord, obj->ZCoord, DESTRUCTION_EFFECT_PARAMS);
    }

    obj->Timer = DESTRUCTION_FRAMES;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
}

/* battleObject_beginDestructionSequence_801746E(r5 = battle object, r2 = passed to the sound) */
Next battleObject_beginDestructionSequence_801746E(void) {
    u32 saved_r5 = R5;
    begin_destruction_sequence(G(BattleObject, R5), R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_objectTickTimerAndSetPhaseC_80174AA ── */
/* Battle object phase that a timer expiry moves the object into. The phase's
 * game meaning is not named yet, so the name only says what the code does. */
enum { BATTLE_PHASE_ON_TIMER_EXPIRY = 0xC };

/* Count down an object's timer by one. When it reaches zero, clear the timer
 * and move the object to the timer-expiry phase. */
void tick_object_timer_and_set_phase_c(BattleObject *obj) {
    u16 remaining_frames = --obj->Timer;
    if (remaining_frames != 0) {
        return;
    }
    obj->Timer = 0;
    obj->CurPhaseAndPhaseInitialized = BATTLE_PHASE_ON_TIMER_EXPIRY;
}

/* battle_objectTickTimerAndSetPhaseC_80174AA: r5 = object pointer */
Next battle_objectTickTimerAndSetPhaseC_80174AA(void) {
    tick_object_timer_and_set_phase_c(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickIntroState_80174BE ── */
MosaicRegs set_mosaic_size(u32 sizeX, u32 sizeY, ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha blend_sprite_alpha(u32 alpha_level, ObjectHeader *object);
ClearMosaicResult clear_sprite_mosaic(ObjectHeader *header, u32 object_address);
SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
void clear_alliance_target_slot_if_self(BattleObject *battle_object);
void battle_getObjectNameID(BattleObject *battleObject);

enum { INTRO_DURATION_FRAMES = 0x20, INTRO_INITIAL_ALPHA = 0x10 };

/* Advance the sprite's intro effects until the battle object is ready. */
IntroResult tick_intro(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    u32 timer = object->Timer + 1;
    object->Timer = timer;

    if (timer == INTRO_DURATION_FRAMES) {
        clear_sprite_mosaic(header, (uintptr_t)object);
        disable_sprite_alpha(header, (uintptr_t)object);
        clear_alliance_target_slot_if_self(object);
        object->Flags &= ~OBJECT_FLAG_VISIBLE;

        battle_getObjectNameID(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

        return (IntroResult){CUR_STATE_DESTROY, timer, INTRO_DURATION_FRAMES};
    }

    /* Increase the mosaic size and reduce alpha every other frame. */
    u32 mosaic_size = timer >> 1;
    u32 alpha = INTRO_INITIAL_ALPHA - mosaic_size;
    set_mosaic_size(mosaic_size, mosaic_size, header);
    blend_sprite_alpha(alpha, header);

    return (IntroResult){alpha, 0, 0u - alpha};
}

/* battle_tickIntroState_80174BE(r5 = battle object) -> r0, flags */
Next battle_tickIntroState_80174BE(void) {
    IntroResult result = tick_intro(G(BattleObject, R5));
    R0 = result.value;
    SET_FLAGS_CMP(result.comparisonLeft, result.comparisonRight);
    RETURN_TO_CALLER();
}

/* ── battleObject_actionFlinch_80174FE ── */
void dispatch_by_type_and_index(u32 ai_data, BattleObject *object, u32 attack_vars, u32 collision_data);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 clear_flags_and_reset_status_timer(BattleObject *battleObject);
HitClearState clear_hit_state(BattleObject *object);
void battleObject_resetCollisionState(BattleObject *object);
void battle_resetCollisionState(BattleObject *battleObject);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
u32 clear_pwr_atk_state_and_flags(BattleObject *battle_object);
u32 object_read_flags(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
AiDispatchRegs run_ai_handler_battle_RunObjectActorEndHandler_8011450(BattleObject *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);

enum {
    FLINCH_FLAGS = 0x400400,
    FLINCH_KEEP_POSITION = 0x1000,
    FLINCH_TIMER_START = 23,
    FLINCH_START_CLEARED_AI_FLAGS = 0x20005F,
    FLINCH_START_CLEARED_OBJECT_FLAGS = 0x100041,
    FLINCH_END_CLEARED_AI_FLAGS = 0x1000043F,
    FLINCH_COUNT_COLUMN = 3, /* column of the per-alliance byte table that counts flinches */
    FLINCH_COUNT_STEP = 1
};

/* Values the flinch step hands back to its caller besides the timer; what they hold depends on the path taken. */
typedef struct {
    u32 columnOrAIFlags;
    u32 stepOrObjectFlags;
    u32 tableRowOrAIData;
} FlinchLeftovers;

/* Interrupt the current attack and start the flinch animation. */
static FlinchLeftovers begin_flinch(u32 aiContext, BattleObject *object, u32 actor, u32 actorData) {
    dispatch_by_type_and_index(aiContext, object, actor, actorData);

    object_set_flag1(FLINCH_FLAGS, object);
    clear_flags_and_reset_status_timer(object);
    clear_hit_state(object);
    battleObject_resetCollisionState(object);
    battle_resetCollisionState(object);
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(FLINCH_START_CLEARED_AI_FLAGS, object);
    clear_object_flags(FLINCH_START_CLEARED_OBJECT_FLAGS, object);
    clear_pwr_atk_state_and_flags(object);

    /* Snap to the destination panel and release its reservation. */
    if (!(object_read_flags(object) & FLINCH_KEEP_POSITION)) {
        u8 panelX = object->FuturePanelX;
        object->PanelX = panelX;
        u8 panelY = object->FuturePanelY;
        object->PanelY = panelY;

        remove_panel_reserve(panelX, panelY, (uintptr_t)object);
        set_coordinates_from_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);
        object->ZCoord = 0;
    }

    object->CurAnim = 1;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    run_ai_handler_battle_RunObjectActorEndHandler_8011450(object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    /* Detach the interrupted attack's objects. */
    object->RelatedObject1Ptr = NULL;
    object->AIDataPtr->TempAttackObjectPtr = NULL;

    TableAddResult flinchCount = add_saturated_table_byte(object->Alliance, FLINCH_COUNT_COLUMN, FLINCH_COUNT_STEP);
    object->Timer = FLINCH_TIMER_START;
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    return (FlinchLeftovers){FLINCH_COUNT_COLUMN, FLINCH_COUNT_STEP, flinchCount.row_base};
}

/* One frame of the flinch. The timer before decrement is returned for the subtraction flags. */
static u32 run_flinch(u32 aiContext, BattleObject *object, u32 actor, u32 actorData, FlinchLeftovers leftovers) {
    if (!object->PhaseInitialized) {
        leftovers = begin_flinch(aiContext, object, actor, actorData);
    }

    /* Count the initialization frame and finish when the timer underflows. */
    u32 timer = object->Timer;
    object->Timer = timer - 1;

    if (timer == 0) {
        ObjectFlagsResult objectClear = clear_object_flags(FLINCH_FLAGS, object);
        ClearAIFlagsResult aiClear = clear_ai_data_flags_ClearAIData_Unk_44_Flag(FLINCH_END_CLEARED_AI_FLAGS, object);
        object->CurAnim = 0;
        object->CurAction = CUR_ACTION_DELAY_WAIT;
        object->CurPhaseAndPhaseInitialized = 0;
        leftovers = (FlinchLeftovers){aiClear.flags, objectClear.flags, aiClear.ai_data};
    }

    return timer;
}

u32 update_flinch(u32 aiContext, BattleObject *object, u32 actor, u32 actorData) {
    return run_flinch(aiContext, object, actor, actorData, (FlinchLeftovers){0, 0, 0});
}

Next battleObject_actionFlinch_80174FE(void) {
    u32 object = R5;
    u32 step = run_flinch(R4, G(BattleObject, object), R7, R8, (FlinchLeftovers){R1, R2, R3});
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_actionParalyze_80175B8 ── */
void dispatch_actor_ai_by_type_and_ai_idx(u32 actor_r4, BattleObject *actor_r5, u32 actor_r7, u32 actor_r8);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
void battle_resetCollisionState(BattleObject *battleObject);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
u32 clear_pwr_atk_state_and_flags(BattleObject *battle_object);
u32 object_read_flags(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);

enum {
    PARALYZE_FLAG = 0x800,
    PARALYZE_ACTION_FLAG = 0x400000,
    /* object flags dropped when paralysis interrupts the current action */
    INTERRUPTED_OBJECT_FLAGS = 0x100441,
    /* AI flags (word 0x48) dropped when paralysis starts */
    INTERRUPTED_AI_FLAGS = 0x20005F,
    /* AI flags (word 0x44) dropped when paralysis ends */
    RECOVERY_AI_FLAGS = 0x1000003F,
    /* object flag: leave the object where it is instead of finishing its step */
    NO_PANEL_SNAP_FLAG = 0x1000,
    /* byte of the per-alliance table row that counts paralyses */
    PARALYZE_COUNT_COLUMN = 3,
    PARALYZE_COUNT_INCREMENT = 1
};

static TableAddResult begin_paralysis(u32 actorContext, BattleObject *object, u32 aiContext, u32 battleContext) {
    dispatch_actor_ai_by_type_and_ai_idx(actorContext, object, aiContext, battleContext);

    object_set_flag1(PARALYZE_ACTION_FLAG, object);
    clear_object_flags(INTERRUPTED_OBJECT_FLAGS, object);
    battle_resetCollisionState(object);
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(INTERRUPTED_AI_FLAGS, object);
    clear_pwr_atk_state_and_flags(object);

    /* Finish the interrupted movement on the reserved panel. */
    if (!(object_read_flags(object) & NO_PANEL_SNAP_FLAG)) {
        u32 panelX = object->FuturePanelX;
        object->PanelX = panelX;
        u32 panelY = object->FuturePanelY;
        object->PanelY = panelY;

        remove_panel_reserve(panelX, panelY, (uintptr_t)object);
        set_coordinates_from_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);
        object->ZCoord = 0;
    }

    /* Start the paralysis animation and release attack references. */
    object->CurAnim = CUR_ANIM_SETTLE;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
    object->RelatedObject1Ptr = NULL;

    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    TableAddResult count = add_saturated_table_byte(object->Alliance, PARALYZE_COUNT_COLUMN, PARALYZE_COUNT_INCREMENT);
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    return count;
}

ParalysisResult update_paralysis(u32 actorContext, BattleObject *object, u32 aiContext, u32 battleContext,
                                 u32 timerWord, u32 dataAddress, bool overflow) {
    ParalysisResult result;
    result.timerWord = timerWord;
    result.dataAddress = dataAddress;
    result.carry = false;
    result.overflow = overflow;

    if (!object->PhaseInitialized) {
        TableAddResult count = begin_paralysis(actorContext, object, aiContext, battleContext);
        result.timerWord = PARALYZE_COUNT_INCREMENT;
        result.dataAddress = count.row_base;
        result.overflow = false;
    }

    /* A fresh button press shortens paralysis by one tick. */
    AIData *aiData = object->AIDataPtr;
    if (aiData->JoypadPressed != 0) {
        CollisionData *collision = object->CollisionDataPtr;
        /* the original hands back where the timer sits in the collision data */
        result.timerWord = offsetof(CollisionData, ParalyzeTimer);
        result.overflow = false;
        s32 remaining = (s16)collision->ParalyzeTimer - 1;
        collision->ParalyzeTimer = remaining;

        if (remaining <= 0) {
            collision->ParalyzeTimer = 0;
            result.timerWord = clear_object_flags(PARALYZE_FLAG, object).flags;
        }
    }

    u32 flags = object_read_flags(object);
    result.flagWord = PARALYZE_FLAG;
    if (!(flags & PARALYZE_FLAG)) {
        /* Resume the normal action once paralysis wears off. */
        result.dataAddress = clear_ai_data_flags_ClearAIData_Unk_44_Flag(RECOVERY_AI_FLAGS, object).ai_data;
        ObjectFlagsResult cleared = clear_object_flags(PARALYZE_ACTION_FLAG, object);
        result.flagWord = cleared.collision_data;
        result.timerWord = cleared.flags;
        object->CurAnim = 0;
        object->CurAction = CUR_ACTION_DELAY_WAIT;
        object->CurPhaseAndPhaseInitialized = 0;
    }

    return result;
}

Next battleObject_actionParalyze_80175B8(void) {
    ParalysisResult result = update_paralysis(R4, G(BattleObject, R5), R7, R8, R2, R3, OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_recoverToPanelPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_recoverToPanelPhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend);
/* generated wrapper: tableAddSaturatedByte_800AB46 calls its typed function add_saturated_table_byte directly (C values, no guest registers) */
static inline bool call_tableAddSaturatedByte_800AB46_battle_recoverToPanelPhase(u32 row, u32 column, u32 addend) {
    TableAddResult result = add_saturated_table_byte(row, column, addend);
    return ((((u32)result.sum ^ (u32)0xFF) & ((u32)result.sum ^ ((u32)result.sum - (u32)0xFF))) >> 31) != 0;
}

void dispatch_actor_ai_handler(u32 r4Arg, BattleObject *battleObject, u32 r7Arg, u32 r8Arg);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
u32 clear_flashing_invis_timer(BattleObject *battle_object);
u32 reset_collision_and_get_flags(BattleObject *battleObject);
ObjectFlagsResult end_invulnerability(BattleObject *object);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
u32 clear_pwr_atk_state_and_flags(BattleObject *battle_object);
u32 object_read_flags(BattleObject *object);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);

enum {
    RECOVERING_OBJECT_FLAG = 0x400000, /* set for as long as the recovery lasts */
    RECOVERY_CLEARED_OBJECT_FLAGS = 0x100441,
    PANEL_RESERVE_PENDING_FLAG = 0x1000, /* the object must not be moved to its future panel */
    RECOVERY_WAIT_FLAG = 0x10000,        /* the recovery cannot finish while this is set */
    RECOVERY_SOUND_EFFECT = 0x118,
    RECOVERY_START_CLEARED_AI_FLAGS = 0x20005F,
    RECOVERY_END_CLEARED_AI_FLAGS = 0x1000003F,
    RECOVERY_TABLE_COLUMN = 3, /* column of the per-alliance table that counts this */
    RECOVERY_TABLE_ADDEND = 1
};

/* battle_recoverToPanelPhase: 08017688-08017768 THUMB, bn6f asm00_2.s:20646
 *
 * Recovers an object to the panel phase. On first entry it resets the object,
 * moves it to its future panel (unless a panel reservation is pending), and marks
 * the phase initialized. Every call then counts down the collision timer while a
 * joypad button is held, and finishes the recovery once the wait flag is clear.
 */
RecoverResult recover_to_panel_phase(u32 aiArg4, BattleObject *obj, u32 aiArg7, u32 aiArg8, bool v) {
    RecoverResult out;
    out.v = v;

    if (obj->PhaseInitialized == 0) {
        /* First entry into the phase: reset the object's state. */
        dispatch_actor_ai_handler(aiArg4, obj, aiArg7, aiArg8);
        object_set_flag1(RECOVERING_OBJECT_FLAG, obj);
        clear_object_flags(RECOVERY_CLEARED_OBJECT_FLAGS, obj);
        clear_flashing_invis_timer(obj);
        reset_collision_and_get_flags(obj);

        /* The sound effect's parameter is the object's flags after invulnerability ends. */
        u32 objectFlags = end_invulnerability(obj).flags;
        call_PlaySoundEffect_battle_recoverToPanelPhase(RECOVERY_SOUND_EFFECT, objectFlags);

        clear_ai_data_flags_ClearAIDataUnk0x48Flag(RECOVERY_START_CLEARED_AI_FLAGS, obj);
        clear_pwr_atk_state_and_flags(obj);

        /* Move to the future panel unless a panel reservation is pending. */
        if ((object_read_flags(obj) & PANEL_RESERVE_PENDING_FLAG) == 0) {
            u32 futureX = obj->FuturePanelX;
            obj->PanelX = futureX;
            u32 futureY = obj->FuturePanelY;
            obj->PanelY = futureY;

            release_panel_reservation(futureX, futureY, (uintptr_t)obj);
            set_coordinates_from_panels(obj);
            update_collision_panels_object_updateCollisionPanels(obj);
            obj->ZCoord = 0;
        }

        obj->CurAnim = CUR_ANIM_SETTLE;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

        obj->RelatedObject1Ptr = NULL;
        obj->AIDataPtr->TempAttackObjectPtr = NULL;

        out.v = call_tableAddSaturatedByte_800AB46_battle_recoverToPanelPhase(obj->Alliance, RECOVERY_TABLE_COLUMN,
                                                                              RECOVERY_TABLE_ADDEND);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Every call: while a joypad button is held, count down the collision timer.
     * When it runs out, clear the wait flag. */
    AIData *aiData = obj->AIDataPtr;
    if (aiData->JoypadPressed != 0) {
        CollisionData *collision = obj->CollisionDataPtr;
        s32 timer = (s16)collision->HitInvulTimer - 1;
        out.v = false; /* subtracting 1 from a halfword cannot overflow */
        collision->HitInvulTimer = timer;
        if (timer <= 0) {
            collision->HitInvulTimer = 0;
            clear_object_flags(RECOVERY_WAIT_FLAG, obj);
        }
    }

    /* Finish the recovery unless the object is still waiting. */
    u32 waiting = object_read_flags(obj) & RECOVERY_WAIT_FLAG;
    if (waiting != 0) {
        out.nzTest = waiting;
        return out;
    }

    clear_ai_data_flags_ClearAIData_Unk_44_Flag(RECOVERY_END_CLEARED_AI_FLAGS, obj);
    clear_object_flags(RECOVERING_OBJECT_FLAG, obj);
    obj->CurAnim = 0;
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
    out.nzTest = 0;
    return out;
}

/* The object stays the same for the caller across the whole phase. */
Next battle_recoverToPanelPhase(void) {
    u32 object = R5;
    recover_to_panel_phase(R4, G(BattleObject, object), R7, R8, OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_jumpLandStep_8017768 ── */
void dispatch_actor_ai_handlers(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
u32 reset_collision_and_get_flags(BattleObject *battleObject);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
u32 clear_pwr_atk_state_and_flags(BattleObject *battle_object);
u32 object_read_flags(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);

ObjectFlagsResult end_invulnerability(BattleObject *object);

/* Object flag that keeps the object floating while it is set */
#define FLAG_FLOATING 0x80000000u
/* Object flag set for the length of the jump/landing sequence */
#define FLAG_JUMP_SEQUENCE 0x400000
/* Object flag that keeps the object on its current panel and height when the sequence starts */
#define FLAG_NO_PANEL_MOVE 0x1000
/* Object flags cancelled when the sequence starts */
#define JUMP_START_CLEARED_OBJECT_FLAGS 0x100441
/* AI data flags (word 0x48) cancelled when the sequence starts */
#define JUMP_START_CLEARED_AI_FLAGS 0x20005F
/* AI data flags (word 0x44) released on landing */
#define LANDING_CLEARED_AI_FLAGS 0x1000003F

/* Operands of an addition that produce a signed overflow */
#define SIGN_BIT         0x80000000u
#define LARGEST_POSITIVE 0x7FFFFFFFu

enum {
    SOUND_JUMP_SEQUENCE_START = 0x12D,
    SOUND_JUMP_LANDED = 0x124,
    ALLIANCE_TALLY_COLUMN = 3, /* column of the per-side byte table counted up here */
    WAVE_TICKS_SHIFT = 2,      /* the wave advances every 4 timer ticks */
    WAVE_INDEX_MASK = 0x1F     /* the wave has 32 entries */
};

/* Choose addends whose sum produces exactly this carry and overflow. */
static JumpLandResult jump_land_result(bool carry, bool overflow) {
    JumpLandResult result;
    if (carry) {
        result.flagLhs = overflow ? SIGN_BIT : -1;
        result.flagRhs = overflow ? SIGN_BIT : 1u;
    } else {
        result.flagLhs = overflow ? LARGEST_POSITIVE : 0u;
        result.flagRhs = overflow ? 1u : 0u;
    }
    return result;
}

/* First frame: cancel the current action, drop onto the reserved panel and start the floating pose. */
static bool jump_land_init(BattleObject *object) {
    object_set_flag1(FLAG_JUMP_SEQUENCE, object);
    clear_object_flags(JUMP_START_CLEARED_OBJECT_FLAGS, object);
    reset_collision_and_get_flags(object);
    u32 objectFlags = end_invulnerability(object).flags;
    play_sound_effect(SOUND_JUMP_SEQUENCE_START, objectFlags);
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(JUMP_START_CLEARED_AI_FLAGS, object);
    clear_pwr_atk_state_and_flags(object);

    if (!(object_read_flags(object) & FLAG_NO_PANEL_MOVE)) {
        /* move to the future panel and stand on the ground */
        u32 panelX = object->FuturePanelX;
        object->PanelX = panelX;
        u32 panelY = object->FuturePanelY;
        object->PanelY = panelY;
        remove_panel_reserve(panelX, panelY, (uintptr_t)object);
        set_coordinates_from_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);
        object->ZCoord = 0;
    }

    object->CurAnim = CUR_ANIM_SETTLE;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    u32 flipMode = read_object_flip(object).flipped;
    bool overflow = set_sprite_flip_sprite_setFlip(flipMode, (uintptr_t)object).overflow;

    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    add_saturated_table_byte(object->Alliance, ALLIANCE_TALLY_COLUMN, 1);

    object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    return overflow;
}

/* Per-frame step: bob the object while it floats, let button presses shorten the float,
 * and once the floating flag is gone, land and switch to action 8. */
JumpLandResult jump_land_step(u32 actorAiData, BattleObject *object, u32 jumpData, u32 collisionData, bool overflow) {
    if (object->PhaseInitialized == 0) {
        dispatch_actor_ai_handlers(object, actorAiData, jumpData, collisionData);
        overflow = jump_land_init(object);
    }

    AIData *aiData = object->AIDataPtr;
    if (aiData->JoypadPressed != 0) {
        CollisionData *collision = object->CollisionDataPtr;
        s32 timer = (s16)collision->HitStunTimer - 1;
        collision->HitStunTimer = timer;
        overflow = false; /* decrementing a halfword cannot overflow */
        if (timer <= 0) {
            collision->HitStunTimer = 0;
            clear_object_flags(FLAG_FLOATING, object);
        }
    }

    /* height follows a wave driven by the float timer */
    CollisionData *collision = object->CollisionDataPtr;
    u32 waveIndex = (collision->HitStunTimer >> WAVE_TICKS_SHIFT) & WAVE_INDEX_MASK;
    u32 height = byte_8017868[waveIndex];
    object->ZCoord = height << 16;

    if (object_read_flags(object) & FLAG_FLOATING) {
        return jump_land_result(false, overflow);
    }

    /* land */
    clear_ai_data_flags_ClearAIData_Unk_44_Flag(LANDING_CLEARED_AI_FLAGS, object);
    u32 objectFlags = clear_object_flags(FLAG_JUMP_SEQUENCE, object).flags;
    object->ZCoord = 0;
    SoundQueueFlags sound = play_sound_effect(SOUND_JUMP_LANDED, objectFlags);
    object->CurAnim = 0;
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;

    /* the carry and overflow of the sound request's last addition are passed on */
    u32 sum = sound.lhs + sound.rhs;
    bool soundCarry = sum < sound.lhs;
    bool soundOverflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
    return jump_land_result(soundCarry, soundOverflow);
}

/* battleObject_jumpLandStep_8017768(r5 = battle object; r4, r7, r8 forwarded to the AI handlers) */
Next battleObject_jumpLandStep_8017768(void) {
    jump_land_step(R4, G(BattleObject, R5), R7, R8, OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_endTurnMarkActed_8017888 ── */
u32 is_battle_flag_0x40_set(void);
LinkedSpawnResult spawn_linked_type_f(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 *link_slot);

EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_battle_endTurn_markActed_actor_info *call_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx) {
    u32 offset;
    Rec_battle_endTurn_markActed_actor_info *result =
        G(Rec_battle_endTurn_markActed_actor_info, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

/* battle_endTurnMarkActed_8017888: 08017888-080178B6 THUMB, bn6f asm00_2.s:20328
 * If the flag test passes and the enemy is actor type 2 with no AI data set yet,
 * spawn its linked actor. Then mark the object's turn as done. */

enum {
    ACTOR_TYPE_WITH_LINKED_OBJECT = 2 /* the only actor type that gets a linked object here */
};

static void battle_endTurn_markActed(u32 spawn_y, u32 spawn_z, u32 spawn_params, BattleObject *battle_obj) {
    if (is_battle_flag_0x40_set()) {
        Rec_battle_endTurn_markActed_actor_info *actor_info = call_GetVerActorTyAndAIIdx_80182B4(battle_obj->NameID);
        u8 actor_type = actor_info->unk_01;

        /* Only spawn when the AI data has no linked object yet. */
        if (actor_type == ACTOR_TYPE_WITH_LINKED_OBJECT) {
            u32 *link_slot = (u32 *)&battle_obj->AIDataPtr->TargetObjectPtr;
            if (*link_slot == 0) {
                spawn_linked_type_f(actor_type, spawn_y, spawn_z, spawn_params, battle_obj, link_slot);
            }
        }
    }

    /* Mark the turn as done. */
    battle_obj->CurAction = CUR_ACTION_DELAY_WAIT;
    battle_obj->CurPhaseAndPhaseInitialized = 0;
}

/* Adapter: r2 r3 r4 r5 in; r5 is left as it came in. */
Next battle_endTurnMarkActed_8017888(void) {
    /* The callees may run register code, so the entry values the original keeps are put back. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r7 = R7;
    battle_endTurn_markActed(R2, R3, R4, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchMoveSubState_80178B6 ── */
/* Move substates, as byte offsets into the handler table off_80178C8. */
enum {
    MOVE_SUBSTATE_INIT_STEP = 0,
    MOVE_SUBSTATE_APPLY_MOVEMENT = 4,
    MOVE_SUBSTATE_TICK_TIMER = 8,
};

void init_move_step(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data);
void apply_vertical_movement(BattleObject *object);
void battle_object_tick_timer(BattleObject *obj);

/* Run the handler of the object's move substate. The last three parameters are for the first one. */
static void dispatch_move_substate(BattleObject *battle_object, u32 ai_data, u32 attack_vars, u32 collision_data) {
    switch (battle_object->MoveSubState) {
    case MOVE_SUBSTATE_INIT_STEP:
        init_move_step(battle_object, ai_data, attack_vars, collision_data);
        break;
    case MOVE_SUBSTATE_APPLY_MOVEMENT:
        apply_vertical_movement(battle_object);
        break;
    case MOVE_SUBSTATE_TICK_TIMER:
        battle_object_tick_timer(battle_object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

Next battleObject_dispatchMoveSubState_80178B6(void) {
    u32 object = R5;
    dispatch_move_substate(G(BattleObject, object), R4, R7, R8);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initMoveStep_80178D4 ── */
void dispatch_actor_turn_by_type_and_ai_idx(u32 *actorTable, BattleObject *actor, u32 aiData, u32 attackVars,
                                            u32 collisionData);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 object_read_flags(BattleObject *object);
AiDispatchRegs run_ai_handler_battle_RunObjectActorEndHandler_8011450(BattleObject *object);
void clear_pwr_atk_state(BattleObject *battle_object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
void battle_resetCollisionState(BattleObject *battleObject);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend);
ContactOffset get_contact_offset(BattleObject *object);
PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check_panel_by_alliance(u32 panel_x, u32 panel_y,
                                                                                   u32 checked_index_in,
                                                                                   BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);

enum {
    PUSHED_OBJECT_FLAGS = 0x500000, /* set while the object is pushed over the panels */
    PUSH_CLEARED_OBJECT_FLAGS = 0x1441,
    PUSH_OBJECT_FLAG_ANIM_2 = 0x800, /* object flags that choose the animation */
    PUSH_OBJECT_FLAG_ANIM_0 = 0x20000,
    PUSH_COUNTER_COLUMN = 3, /* column of the per-side counters that counts the pushes */
    PUSH_SPEED_X = 0xA0000,  /* 10 pixels a frame */
    PUSH_SPEED_Y = 0x60000,  /* 6 pixels a frame */
    PUSH_STEP_MOVE = 4,
    PUSH_STEP_WAIT = 8,
    PUSH_WAIT_FRAMES = 24,
    PUSH_ANIMATION_OF_FLAG_2 = 2
};

/* The animation of a pushed object. */
static u32 pushed_object_animation(BattleObject *object) {
    u32 flags = object_read_flags(object);
    if (flags & PUSH_OBJECT_FLAG_ANIM_2) {
        return PUSH_ANIMATION_OF_FLAG_2;
    }
    return flags & PUSH_OBJECT_FLAG_ANIM_0 ? 0 : 1;
}

/* Begin the push of an object that was hit: end what it was doing, then send it to the next panel if that one is free
 * for it, or let it wait where it is. The last three parameters are for the handler of the object's kind. */
void init_move_step(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data) {
    dispatch_actor_turn_by_type_and_ai_idx(actor_turn_tables, object, ai_data, attack_vars, collision_data);
    object_set_flag1(PUSHED_OBJECT_FLAGS, object);
    object->RelatedObject1Ptr = NULL;
    object->AIDataPtr->TempAttackObjectPtr = NULL;
    object->CurAnim = pushed_object_animation(object);
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    run_ai_handler_battle_RunObjectActorEndHandler_8011450(object);
    clear_pwr_atk_state(object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
    object->PanelXY = object->FuturePanelXY;
    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
    object->Z = 0; /* the fraction */
    clear_object_flags(PUSH_CLEARED_OBJECT_FLAGS, object);
    battle_resetCollisionState(object);
    remove_panel_reserve(object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);
    add_saturated_table_byte(object->Alliance, PUSH_COUNTER_COLUMN, 1);

    ContactOffset push = get_contact_offset(object);
    object->ContactPanelOffsetX = push.x;
    object->ContactOffsetY = push.y;
    object->Timer2 = push.extra;
    if (push.extra != 0) {
        u32 next_x = push.x + object->PanelX, next_y = push.y + object->PanelY;
        PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check =
            check_panel_by_alliance(next_x, next_y, 0, object);
        if (check.flag_a + check.flag_b != 0) {
            object->XVelocity = PUSH_SPEED_X * (s8)object->ContactPanelOffsetX;
            object->YVelocity = PUSH_SPEED_Y * (s8)object->ContactOffsetY;
            object->FuturePanelX = next_x;
            object->FuturePanelY = next_y;
            reserve_panel(next_x, next_y, (ObjectHeader *)object);
            object->MoveSubState = PUSH_STEP_MOVE;
            return;
        }
    }
    object->Timer = PUSH_WAIT_FRAMES;
    object->MoveSubState = PUSH_STEP_WAIT;
}

Next battleObject_initMoveStep_80178D4(void) {
    u32 object = R5, saved_r6 = R6, saved_r7 = R7;
    init_move_step(G(BattleObject, object), R4, R7, R8);
    R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyVerticalMovement_8017992 ── */
enum { ICE_PANEL_TYPE = 7, AQUA_PRIMARY_ELEMENT = 2, MOVE_SUB_STATE_ARRIVED = 8 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result){result.x, result.y};
}

u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b);
/* generated wrapper: IsR2BetweenR0AndR1 calls its typed function is_value_in_range directly (C values, no guest registers) */
static inline u32 call_IsR2BetweenR0AndR1(u32 r0, u32 r1, u32 r2) {
    return is_value_in_range((s32)r2, (s32)r0, (s32)r1);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battleObject_applyVerticalMovement_8017992(u32 gridX, u32 gridY,
                                                                                             u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check_panel_by_alliance(u32 panel_x, u32 panel_y, u32 r3_in,
                                                                                   BattleObject *object);

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_applyVerticalMovement_8017992(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates(BattleObject *obj) {
    set_panels_from_object(obj);
}

void apply_vertical_movement(BattleObject *object) {
    call_object_getCoordinatesForPanels_result target =
        call_object_getCoordinatesForPanels(object->FuturePanelX, object->FuturePanelY);

    /* Reaching the target on either axis completes this step. */
    u32 oldX = object->XCoord;
    u32 newX = oldX + object->XVelocity;
    object->XCoord = newX;

    if (!call_IsR2BetweenR0AndR1(newX, oldX, target.x)) {
        u32 oldY = object->YCoord;
        u32 newY = oldY + object->YVelocity;
        object->YCoord = newY;

        if (!call_IsR2BetweenR0AndR1(newY, oldY, target.y)) {
            call_object_setPanelsFromCoordinates(object);
            update_collision_panels_object_updateCollisionPanels(object);
            return;
        }
    }

    call_object_removePanelReserve_battleObject_applyVerticalMovement_8017992(object->FuturePanelX,
                                                                              object->FuturePanelY, (uintptr_t)object);

    PanelDataLookup lookup = panel_data_lookup(object->FuturePanelX, object->FuturePanelY);

    /* Ice extends movement by one panel for non-Aqua objects. */
    if (lookup.panelData->Type == ICE_PANEL_TYPE) {
        CollisionData *collision = object->CollisionDataPtr;
        if (collision->PrimaryElement != AQUA_PRIMARY_ELEMENT) {
            object->Timer2++;
        }
    }

    s32 stepsLeft = object->Timer2 - 1;
    object->Timer2 = stepsLeft;

    if (stepsLeft > 0) {
        u32 nextX = object->FuturePanelX + (s8)object->ContactPanelOffsetX;
        u32 nextY = object->FuturePanelY + (s8)object->ContactOffsetY;

        PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check =
            check_panel_by_alliance(nextX, nextY, lookup.checkedIndex, object);

        if (check.flag_a + check.flag_b != 0) {
            object->FuturePanelX = nextX;
            object->FuturePanelY = nextY;
            call_object_reservePanel(nextX, nextY, (ObjectHeader *)object);
            return;
        }
    }

    /* Stop at the reached panel when movement ends or the next panel is blocked. */
    object->PanelXY = object->FuturePanelXY;
    call_object_setCoordinatesFromPanels_battleObject_applyVerticalMovement_8017992(object);
    update_collision_panels_object_updateCollisionPanels(object);
    object->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
    object->MoveSubState = MOVE_SUB_STATE_ARRIVED;
}

Next battleObject_applyVerticalMovement_8017992(void) {
    apply_vertical_movement(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimer_8017A38 ── */
u32 object_read_flags(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
AiDispatchRegs run_ai_handler_battle_RunObjectActorEndHandler_8011450(BattleObject *object);

enum {
    TIMER_WAIT_ANIM_FLAG = 1u << 11,   /* object flag: only wait for the animation on expiry */
    RECOVERY_OBJECT_FLAGS = 0x501800,  /* object flags released on recovery */
    RECOVERY_AI_FLAGS_44 = 0x1000043F, /* AI data Unk_44 flags released on recovery */
    RECOVERY_AI_FLAGS_48 = 0x200000,   /* AI data Unk_48 flags released on recovery */
    RECOVERY_OBJECT_FLAGS2 = 0x10      /* second object flag word bits released on recovery */
};

/* Values the timer tick leaves behind for its caller. */
typedef struct {
    AiDispatchRegs end_handler;
    u32 data;
} TickTimerLeftovers;

/* Count down the object's action timer. When it runs out, pick the next action: if the
 * wait-for-animation flag is set, go to that action and clear the timer-expire flag; otherwise
 * clear the flags and AI state, reset the animation, run the actor end handler, and wait out
 * the delay action. The incoming leftover values come back unchanged while the timer runs. */
static TickTimerLeftovers tick_action_timer(BattleObject *obj, u32 value, u32 data) {
    TickTimerLeftovers leftovers = {.end_handler.ai_index = value, .data = data};

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer >= 0) {
        return leftovers;
    }

    if (object_read_flags(obj) & TIMER_WAIT_ANIM_FLAG) {
        leftovers.end_handler.ai_index = clear_object_flags(OBJ_CLEAR_FLAG_TIMER_EXPIRE, obj).collision_data;
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
        return leftovers;
    }

    clear_object_flags(RECOVERY_OBJECT_FLAGS, obj);
    clear_ai_data_flags_ClearAIData_Unk_44_Flag(RECOVERY_AI_FLAGS_44, obj);
    ClearAIFlagResult ai_clear = clear_ai_data_flags_ClearAIDataUnk0x48Flag(RECOVERY_AI_FLAGS_48, obj);
    leftovers.data = (uintptr_t)ai_clear.ai_data;
    clear_object_flags2(RECOVERY_OBJECT_FLAGS2, obj);
    obj->AIType = 0;
    obj->CurAnim = 0;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    leftovers.end_handler = run_ai_handler_battle_RunObjectActorEndHandler_8011450(obj);
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
    return leftovers;
}

void battle_object_tick_timer(BattleObject *obj) {
    /* these callers use none of the leftover values */
    tick_action_timer(obj, 0, 0);
}

/* battleObject_tickTimer_8017A38(r5 = object) */
Next battleObject_tickTimer_8017A38(void) {
    TickTimerLeftovers leftovers = tick_action_timer(G(BattleObject, R5), R1, R3);
    R1 = leftovers.end_handler.ai_index;
    R3 = leftovers.data;
    RETURN_TO_CALLER();
}

/* ── battle_aiPlayerUseChipAction_8017AB4 ── */
enum {
    CHIP_ACTION_ACTOR_TYPE_AI_PLAYER = 2,
    CHIP_ACTION_BATTLE_EFFECT_AI_CHIPS = 8,
    CHIP_ACTION_AI_FLAG_REQUEST = 0x800,
    CHIP_ACTION_AI_FLAGS_TO_CLEAR = 0x80C,
    CHIP_ACTION_NO_CHIP = 0xFFFF,
    CHIP_ACTION_CHIP_FLAG_USABLE = 1,
    CHIP_ACTION_USE_SPAWN_FROM_TABLE = 0x15,
    CHIP_ACTION_USE_PLACE_ON_PANEL = 0x1B,
    CHIP_ACTION_EFFECT_KIND = 0,
    WOBBLE_HOLD_ANIM = 4,
    WOBBLE_FRAMES = 30,
    WOBBLE_OFFSET_MASK = 3
};

/* chip attack handlers, in the order of the spawn table */
enum {
    SPAWN_CHILD_INHERITING_PANEL,
    SPAWN_ATTACK_KIND_5D,
    SPAWN_OBJECT_23,
    SPAWN_OBJECT_1D,
    SPAWN_OBJECT_2F_LINKED,
    SPAWN_ATTACK_KIND_20,
    SPAWN_OBJECT_37,
    SPAWN_PANEL_LINKED_EFFECT,
    SPAWN_CHIP_EFFECT,
    SPAWN_OBJECT_74,
    SPAWN_OBJECT_27,
    SPAWN_OBJECT_29,
    SPAWN_OBJECT_45,
    SPAWN_OBJECT_4B,
    SPAWN_OBJECT_52,
    SPAWN_OBJECT_22,
    SPAWN_OBJECT_34,
    SPAWN_OBJECT_33,
    SPAWN_OBJECT_5F,
    SPAWN_CHILD_ATTACK,
    SPAWN_BATTLE_TRAP,
    SPAWN_LINKED_COPY,
    SPAWN_OBJECT_69,
    SPAWN_OBJECT_59,
    SPAWN_OBJECT_5B,
    SPAWN_OBJECT_1C,
    SPAWN_OBJECT_3B,
    SPAWN_OBJECT_50,
    SPAWN_OBJECT_65,
    SPAWN_BATTLE_CHIP,
    SPAWN_DOUBLE_HERO_SETUP,
    SPAWN_OBJECT_6C,
    SPAWN_OBJECT_76,
    SPAWN_SUN_MOON
};

/* chip record, layout as this function uses it */
typedef struct {
    u8 pad_00[9];
    u8 Flags;
} ChipUseFlagsRecord;

VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
u32 get_battle_effects_GetBattleEffects(void);
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
u32 alliance_slot_ready(BattleObject *battle_obj);
CurChipLookup lookup_current_chip(BattleObject *battle_object);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
u32 use_chip_related(u32 chipArg, u32 chipWord, BattleObject *battleIn, AIAttackVars *attackVars);
SpawnRelatedResult_sub_80E37D2 place_panel_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                  BattleObject *source, u32 damage, u32 chipIdWord);
void play_panel_hit_effect(u32 panel_index);
CardDrawResult draw_card_to_hand(BattleObject *object, u32 empty_marker);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
QueueResult queue_effect_body(u32 effect_id, u32 kind, u32 payload, u32 aux);
SpawnResult spawn_battle_object_sub_80E07E0(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                            BattleObject *related, u32 damage, u32 chip_data);
SpawnChipResult spawn_chip_attack_object_battle_spawnChipAttackObjectKind5D(u32 panelX, u32 panelY, u32 element,
                                                                            u32 spawnZ, u32 spawnParams,
                                                                            BattleObject *relatedObj,
                                                                            u32 damageAndCounterDisabler,
                                                                            u32 chipIdAndZ16Save);
u32 sub_80E2F24_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
BattleObject *spawn_child_effect_80E2566(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                         BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_linked_object_sub_80E3B50(BattleObject *parent, u32 element, u32 x, u32 z, u32 params, u32 damage,
                                              u32 chip_id);
BattleObject *spawn_chip_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                       BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_panel_object_sub_80E46B6(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *related, u32 damage, u32 chipId);
BattleObject *spawn_panel_linked_effect(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                        BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_chip_object_battle_spawnChipObject(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                       BattleObject *relatedObj, u32 damageAndDisabler, u32 chipIdAndZ);
BattleObject *spawn_obj74_from_related(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                       BattleObject *related, u32 damage, u32 chipId);
SpawnedChild spawn_child_object_battle_spawnType4Object27WithParent_80E3242(u32 panelX, u32 panelY, u32 element,
                                                                            u32 spawnArg3, u32 spawnArg4,
                                                                            BattleObject *parent, u32 damage,
                                                                            u32 chipId);
BattleObject *spawn_child_object_sub_80E349E(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                             BattleObject *parent, u32 damage, u32 chip_id);
BattleObject *spawn_child_object_sub_80E59C6(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *parent, u32 damage, u32 chipId);
SpawnChildResult_sub_80E5F78 spawn_child_object_sub_80E5F78(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *parent, u32 damage,
                                                            u32 chipId);
BattleObject *spawn_linked_panel_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                        BattleObject *related, u32 damageWord, u32 chipIdWord);
BattleObject *spawn_chip_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                                u32 damage, u32 chipId);
BattleObject *spawn_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                  BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_child_object_33(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_type5f_object(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *related,
                                  u32 damage_and_disabler, u32 chip_id_and_z_save);
BattleObject *spawn_child_attack_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                        u32 damage, u32 chipId);
BattleObject *spawn_battle_trap(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                                u32 damage, u32 chipId);
LinkedCopySpawn spawn_linked_copy_battle_spawnType4LinkedCopy_80E7008(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                                      u32 spawnParams, BattleObject *parent, u32 damage,
                                                                      u32 chipId);
BattleObject *spawn_type4_for_parent(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                     u32 damage, u32 chipId);
SpawnObject59Result spawn_object59(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                   BattleObject *parent, u32 damage, u32 chipId);
SpawnObj5bResult spawn_obj5b_with_chip_fields(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                              BattleObject *owner, u32 damage, u32 chipId);
BattleObject *spawn_attached_object_battle_spawnType4Object1COnPanel_80E24B8(u32 panelX, u32 panelY, u32 element,
                                                                             BattleObject *parent, u32 damage,
                                                                             u32 chipId, u32 spawnX, u32 spawnY,
                                                                             u32 spawnZ, u32 spawnParams);
BattleObject *spawn_attached_object_sub_80E49A2(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                BattleObject *parent, u32 damage, u32 chipId);
BattleObject *init_type50_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                 BattleObject *related_obj, u32 damage_word, u32 chip_id_word);
BattleObject *spawn_panel_linked_child_battleObject_spawnPanelLinkedChild_80E7CA8(u32 panelX, u32 panelY, u32 element,
                                                                                  u32 spawnZ, u32 spawnParams,
                                                                                  BattleObject *parent, u32 damage,
                                                                                  u32 chipId);
SpawnedBattleChip spawn_battle_chip(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                    u32 damage, u32 chipId);
BattleObject *spawn_dbl_hero_setup(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                   BattleObject *related, u32 damage_counter_disabler, u32 chip_id_and_z_save);
u32 sub_80E81B4_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
BattleObject *spawn_type76_with_fields(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                       BattleObject *parent, u32 damage, u32 chipId);
u32 spawnSunMoonObject_80E8ADC_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

/* The chip use leaves its spawn data in the attack variables: the handler's index in AttackVariant, the spawn
 * parameters in BoostTimerAndStepIndexes and the chip word in AttackBoost (high half) and ChipID. */

/* Run the table's spawn handler for the chip on the user's panel; returns the spawned object. */
static u32 spawn_chip_attack_from_table(const AIAttackVars *attack, BattleObject *player) {
    u32 params = attack->BoostTimerAndStepIndexes;
    u32 damage = attack->DamageAndExtraDamage;
    u32 index = attack->AttackVariant;
    /* the handlers receive their own table entry as the spawn height */
    u32 z = off_802CCB4[index];
    u32 element = attack->HitElementFlags;
    u32 high = attack->AttackBoost;
    u32 chipWord = (high << 16) + attack->ChipID;
    u32 x = player->PanelX;
    u32 y = player->PanelY;
    u32 object = 0;

    switch (index) {
    case SPAWN_CHILD_INHERITING_PANEL:
        object = spawn_battle_object_sub_80E07E0(x, y, element, z, params, player, damage, chipWord).object;
        break;
    case SPAWN_ATTACK_KIND_5D:
        object = spawn_chip_attack_object_battle_spawnChipAttackObjectKind5D(x, y, element, z, params, player, damage,
                                                                             chipWord)
                     .object;
        break;
    case SPAWN_OBJECT_23:
        object = sub_80E2F24_typed(x, y, element, z, params, (uintptr_t)player, damage, chipWord);
        break;
    case SPAWN_OBJECT_1D:
        object = (uintptr_t)spawn_child_effect_80E2566(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_2F_LINKED:
        object = (uintptr_t)spawn_linked_object_sub_80E3B50(player, element, y, z, params, damage, chipWord);
        break;
    case SPAWN_ATTACK_KIND_20:
        object = (uintptr_t)spawn_chip_attack_object(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_37:
        object = (uintptr_t)spawn_panel_object_sub_80E46B6(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_PANEL_LINKED_EFFECT:
        object = (uintptr_t)spawn_panel_linked_effect(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_CHIP_EFFECT:
        object =
            (uintptr_t)spawn_chip_object_battle_spawnChipObject(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_74:
        object = (uintptr_t)spawn_obj74_from_related(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_27:
        object = (uintptr_t)spawn_child_object_battle_spawnType4Object27WithParent_80E3242(x, y, element, z, params,
                                                                                           player, damage, chipWord)
                     .object;
        break;
    case SPAWN_OBJECT_29:
        object = (uintptr_t)spawn_child_object_sub_80E349E(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_45:
        object = (uintptr_t)spawn_child_object_sub_80E59C6(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_4B:
        object = spawn_child_object_sub_80E5F78(x, y, element, z, params, player, damage, chipWord).object;
        break;
    case SPAWN_OBJECT_52:
        object = (uintptr_t)spawn_linked_panel_object(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_22:
        object = (uintptr_t)spawn_chip_object(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_34:
        object = (uintptr_t)spawn_attack_object(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_33:
        object = (uintptr_t)spawn_child_object_33(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_5F:
        object = (uintptr_t)spawn_type5f_object(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_CHILD_ATTACK:
        object = (uintptr_t)spawn_child_attack_object(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_BATTLE_TRAP:
        object = (uintptr_t)spawn_battle_trap(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_LINKED_COPY:
        object =
            spawn_linked_copy_battle_spawnType4LinkedCopy_80E7008(x, y, element, z, params, player, damage, chipWord)
                .object;
        break;
    case SPAWN_OBJECT_69:
        object = (uintptr_t)spawn_type4_for_parent(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_59:
        object = spawn_object59(x, y, element, z, params, player, damage, chipWord).object;
        break;
    case SPAWN_OBJECT_5B:
        object = spawn_obj5b_with_chip_fields(x, y, element, z, params, player, damage, chipWord).object;
        break;
    case SPAWN_OBJECT_1C:
        object = (uintptr_t)spawn_attached_object_battle_spawnType4Object1COnPanel_80E24B8(
            x, y, element, player, damage, chipWord, y, element, z, params);
        break;
    case SPAWN_OBJECT_3B:
        object = (uintptr_t)spawn_attached_object_sub_80E49A2(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_50:
        object = (uintptr_t)init_type50_object(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_65:
        object = (uintptr_t)spawn_panel_linked_child_battleObject_spawnPanelLinkedChild_80E7CA8(
            x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_BATTLE_CHIP:
        object = spawn_battle_chip(x, y, element, z, params, player, damage, chipWord).object;
        break;
    case SPAWN_DOUBLE_HERO_SETUP:
        object = (uintptr_t)spawn_dbl_hero_setup(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_OBJECT_6C:
        object = sub_80E81B4_typed(x, y, element, z, params, (uintptr_t)player, damage, chipWord);
        break;
    case SPAWN_OBJECT_76:
        object = (uintptr_t)spawn_type76_with_fields(x, y, element, z, params, player, damage, chipWord);
        break;
    case SPAWN_SUN_MOON:
        object = spawnSunMoonObject_80E8ADC_typed(x, y, element, z, params, (uintptr_t)player, damage, chipWord);
        break;
    default:
        break; /* past the end of the table: never happens */
    }
    return object;
}

/* Place the chip's object on the user's panel; returns the new object. */
static u32 place_chip_attack_on_panel(const AIAttackVars *attack, BattleObject *player) {
    u32 element = attack->HitElementFlags;
    u32 index = attack->AttackVariant;
    u32 params = attack->BoostTimerAndStepIndexes;
    u32 damage = attack->DamageAndExtraDamage;
    u32 high = attack->AttackBoost;
    u32 chipWord = (high << 16) + attack->ChipID;
    u32 x = player->PanelX;
    u32 y = player->PanelY;
    return place_panel_object(x, y, element, index, params, player, damage, chipWord).object;
}

static bool ai_can_use_current_chip(BattleObject *player) {
    if (!alliance_slot_ready(player)) {
        return false;
    }

    u32 chip = lookup_current_chip(player).chip;
    if (chip == CHIP_ACTION_NO_CHIP) {
        return false;
    }

    const ChipUseFlagsRecord *record = (const ChipUseFlagsRecord *)chip_data_ptr_getChip8021DA8(chip).addr;
    return (record->Flags & CHIP_ACTION_CHIP_FLAG_USABLE) != 0;
}

/* Use the current chip: set up its attack, launch it and draw a replacement. */
static void try_ai_chip_action(u32 context, BattleObject *player, AIAttackVars *attackVars) {
    if (!ai_can_use_current_chip(player)) {
        return;
    }

    u32 use = use_chip_related(0, context, player, attackVars);
    u32 object;

    if (use == CHIP_ACTION_USE_SPAWN_FROM_TABLE) {
        object = spawn_chip_attack_from_table(attackVars, player);
    } else if (use == CHIP_ACTION_USE_PLACE_ON_PANEL) {
        object = place_chip_attack_on_panel(attackVars, player);
    } else {
        return;
    }

    /* the queued entry records the new object and the chip's user */
    queue_effect_body(player->Alliance, CHIP_ACTION_EFFECT_KIND, object, (uintptr_t)player);
    play_panel_hit_effect(player->Alliance);
    draw_card_to_hand(player, 0);
}

/* Jitter the object around its saved position for a while after it takes damage. */
static void update_ai_chip_wobble(BattleObject *player) {
    /* This action uses the chip ID field to save the original X position. */
    if (!player->PreventAnim) {
        player->ChipID = player->X16;
        player->Z16Save = player->Z16;
        player->WobbleOrEffectTimer = 0;
        player->PreventAnim = WOBBLE_HOLD_ANIM;
    }

    CollisionData *collision = player->CollisionDataPtr;
    if (collision->FinalDamage) {
        player->WobbleOrEffectTimer = WOBBLE_FRAMES;
    }

    u32 timer = player->WobbleOrEffectTimer;
    if (timer) {
        player->WobbleOrEffectTimer = timer - 1;

        u32 x = player->ChipID << 16;
        u32 y = player->YCoord;
        u32 z = player->Z16Save << 16;
        VarianceResult jittered = add_random_variance_to_two_coords(x, z, WOBBLE_OFFSET_MASK, y, 0, 0, 0);

        player->XCoord = jittered.x;
        player->YCoord = y;
        player->ZCoord = jittered.y;
    } else {
        player->X16 = player->ChipID;
        player->Z16 = player->Z16Save;
    }
}

/* One frame of an object while time stands still: a player that the computer plays may use its chip; every object shakes
 * after damage. */
void ai_player_use_chip_action(u32 context, BattleObject *player) {
    if (unpack_ver_actor_type_and_ai_index(player->NameID).actor_type == CHIP_ACTION_ACTOR_TYPE_AI_PLAYER &&
        (get_battle_effects_GetBattleEffects() & CHIP_ACTION_BATTLE_EFFECT_AI_CHIPS) &&
        (read_ai_data_flags(player).flags & CHIP_ACTION_AI_FLAG_REQUEST)) {
        AIAttackVars attackVars;
        try_ai_chip_action(context, player, &attackVars);

        /* Consume the request even if the chip could not be used. */
        clear_ai_data_flags_ClearAIData_Unk_44_Flag(CHIP_ACTION_AI_FLAGS_TO_CLEAR, player);
    }

    update_ai_chip_wobble(player);
}

Next battle_aiPlayerUseChipAction_8017AB4(void) {
    u32 context = R4, object = R5, saved6 = R6, saved7 = R7;
    ai_player_use_chip_action(context, G(BattleObject, object));
    R4 = context;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_ai_dispatchQueuedAttacks_8017BC0 ── */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);
u32 set_attack_zero(u32 attack, BattleObject *object);
void beast_transformation_ai_step(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 entry_r2, u32 entry_r4,
                                  u32 entry_r6);
u32 step_emerge_attack(AIAttackVars *attack_vars, BattleObject *self);
void step_navi_change(BattleObject *object, AIAttackVars *attack_vars);
void step_navi_change_back(BattleObject *object, AIAttackVars *attack_vars);

enum {
    /* AI flags (word 0x48) of a change that is running */
    CHANGE_RUNNING_BEAST = 0x80,
    CHANGE_RUNNING_EMERGE = 0x100,
    CHANGE_RUNNING_NAVI = 0x1000,
    CHANGE_RUNNING_NAVI_BACK = 0x2000,
    /* AI flags (word 0x44) that ask for one */
    CHANGE_ASKED_BEAST = 0x4000,
    CHANGE_ASKED_EMERGE = 0x40,
    CHANGE_ASKED_NAVI = 0x4000000,
    CHANGE_ASKED_NAVI_BACK = 0x8000000,
    CHANGE_ACTION = 0x1C /* the action during a change */
};

/* A change that was asked for is running from now on. */
static void begin_queued_change(BattleObject *object, u32 asked_flag, u32 running_flag) {
    clear_ai_data_flags_ClearAIData_Unk_44_Flag(asked_flag, object);
    set_ai_data_flag_bits(running_flag, object);
    if (running_flag == CHANGE_RUNNING_EMERGE) {
        object->PendingStateAction = object->CurStateActionPhaseAndPhaseInitialized;
    }
    set_attack_zero(CHANGE_ACTION, object);
}

/* What a player's object does while the battle stands still: one frame of its transformation or navi change, or the
 * start of one that was asked for. The last two parameters are for the steps of the beast transformation. */
void battle_ai_dispatchQueuedAttacks(BattleObject *object, u32 sound_param, u32 caller_value) {
    AIAttackVars *attack_vars = &((AIDataBlocks *)object->AIDataPtr)->AttackVars;

    u32 running = read_ai_data_flags_GetAIDataUnk0x48Flag(object).flags;
    if (running & CHANGE_RUNNING_BEAST) {
        beast_transformation_ai_step(object, attack_vars, sound_param, caller_value, (uintptr_t)object->AIDataPtr);
        return;
    }
    if (running & CHANGE_RUNNING_EMERGE) {
        step_emerge_attack(attack_vars, object);
        return;
    }
    if (running & CHANGE_RUNNING_NAVI) {
        step_navi_change(object, attack_vars);
        return;
    }
    if (running & CHANGE_RUNNING_NAVI_BACK) {
        attack_vars->AttackVariant = 0;
        step_navi_change_back(object, attack_vars);
        return;
    }

    u32 asked = read_ai_data_flags(object).flags;
    if (asked & CHANGE_ASKED_BEAST) {
        begin_queued_change(object, CHANGE_ASKED_BEAST, CHANGE_RUNNING_BEAST);
    } else if (asked & CHANGE_ASKED_EMERGE) {
        begin_queued_change(object, CHANGE_ASKED_EMERGE, CHANGE_RUNNING_EMERGE);
    } else if (asked & CHANGE_ASKED_NAVI) {
        begin_queued_change(object, CHANGE_ASKED_NAVI, CHANGE_RUNNING_NAVI);
    } else if (asked & CHANGE_ASKED_NAVI_BACK) {
        begin_queued_change(object, CHANGE_ASKED_NAVI_BACK, CHANGE_RUNNING_NAVI_BACK);
    }
}

Next battle_ai_dispatchQueuedAttacks_8017BC0(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    battle_ai_dispatchQueuedAttacks(G(BattleObject, object), R2, R4);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runMoveSubState ── */
/* battle_runMoveSubState: 08017CC0. Runs the handler for the battle object's current move sub-state.
 * The sub-state byte is a byte offset into the handler table at off_8017CD4 (entries at +0, +4, +8). */

u32 continue_panel_move_step(BattleObject *obj);
step_result move_battle_object(BattleObject *obj);
PhaseCountdownResult_sub_8017E0A count_down_phase(BattleObject *object, ObjectFlagsResult *cleared);

enum { MOVE_SUBSTATE_CONTINUE_PANEL_MOVE = 0, MOVE_SUBSTATE_STEP_BY_VELOCITY = 4, MOVE_SUBSTATE_PHASE_COUNTDOWN = 8 };

/* Runs the handler for the object's move sub-state. Only the phase countdown hands back
 * collision_data and object_flags_battle_runMoveSubState; the other handlers leave both alone. */
MoveSubStateResult run_move_substate(BattleObject *obj, u32 *collision_data, u32 *object_flags_battle_runMoveSubState) {
    u32 substate_offset = obj->MoveSubState;
    u32 handler = off_8017CD4[substate_offset / sizeof(*off_8017CD4)];
    MoveSubStateResult result = {{substate_offset, substate_offset}, false, false, true};

    switch (substate_offset) {
    case MOVE_SUBSTATE_CONTINUE_PANEL_MOVE: {
        u32 value = continue_panel_move_step(obj);
        step_result continued = {value, value};
        result.handler_result = continued;
        break;
    }
    case MOVE_SUBSTATE_STEP_BY_VELOCITY:
        result.handler_result = move_battle_object(obj);
        break;
    case MOVE_SUBSTATE_PHASE_COUNTDOWN: {
        /* the countdown starts from the handler address and the incoming object flags */
        ObjectFlagsResult cleared = {handler, *object_flags_battle_runMoveSubState};
        PhaseCountdownResult_sub_8017E0A countdown = count_down_phase(obj, &cleared);
        u32 sum = countdown.lhs + countdown.rhs;
        step_result counted = {sum, sum};
        *collision_data = cleared.collision_data;
        *object_flags_battle_runMoveSubState = cleared.flags;
        result.handler_result = counted;
        result.carry = sum < countdown.lhs;
        result.overflow = ((~(countdown.lhs ^ countdown.rhs) & (countdown.lhs ^ sum)) >> 31) != 0;
        result.keeps_carry_overflow = false;
        break;
    }
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
    return result;
}

/* battle_runMoveSubState(r5 = battle object) -> the handler's results */
Next battle_runMoveSubState(void) {
    u32 entry_r4 = R4, saved_r5 = R5;
    MoveSubStateResult result = run_move_substate(G(BattleObject, R5), &R1, &R2);
    cpu.c = result.carry | (CARRY_FLAG() & result.keeps_carry_overflow);
    cpu.v = result.overflow | (OVERFLOW_FLAG() & result.keeps_carry_overflow);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_continuePanelMoveStep ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
HitSlide get_hit_slide_delta(BattleObject *object);
MovePanelCheck check_move_panel(u32 column, u32 row, u32 routine, u32 leftover);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);

enum {
    OBJECT_FLAG_PANEL_SLIDE = 0x100000,
    OBJECT_FLAGS_SLIDE_DONE = 0x1040,
    SLIDE_PHASE_STOPPED = 0x18,
    SLIDE_SUBSTATE_MOVE = 4, /* byte offsets into the handler table of the slide */
    SLIDE_SUBSTATE_STOP = 8,
    PANEL_MOVE_X_VELOCITY = 0xA0000, /* 16.16: 10 and 6 pixels a frame */
    PANEL_MOVE_Y_VELOCITY = 0x60000
};

/* The object slid onto a panel: settle it there, then slide on to the next one, or stop if that one is not free. Returns
 * the new step of the slide. */
u32 continue_panel_move_step(BattleObject *obj) {
    object_set_flag1(OBJECT_FLAG_PANEL_SLIDE, obj);
    obj->RelatedObject1Ptr = 0;
    obj->PanelXY = obj->FuturePanelXY;
    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    clear_object_flags(OBJECT_FLAGS_SLIDE_DONE, obj);
    release_panel_reservation(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);

    HitSlide slide = get_hit_slide_delta(obj);
    u32 panel_x = slide.dx + obj->PanelX;
    u32 panel_y = slide.dy + obj->PanelY;
    obj->ContactPanelOffsetX = slide.dx;
    obj->ContactOffsetY = slide.dy;
    obj->PhaseInitialized = slide.param;
    if (slide.param == 0 || check_move_panel(panel_x, panel_y, 0, 0).result == 0) {
        obj->CurPhase = SLIDE_PHASE_STOPPED;
        obj->MoveSubState = SLIDE_SUBSTATE_STOP;
        return SLIDE_SUBSTATE_STOP;
    }

    obj->XVelocity = (s8)obj->ContactPanelOffsetX * PANEL_MOVE_X_VELOCITY;
    obj->YVelocity = (s8)obj->ContactOffsetY * PANEL_MOVE_Y_VELOCITY;
    obj->FuturePanelX = panel_x;
    obj->FuturePanelY = panel_y;
    reserve_panel_with_lookup(panel_x, panel_y, (ObjectHeader *)obj);
    obj->MoveSubState = SLIDE_SUBSTATE_MOVE;
    return SLIDE_SUBSTATE_MOVE;
}

/* object_continuePanelMoveStep(r5 = object) -> r0 = new step */
Next object_continuePanelMoveStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = continue_panel_move_step(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_stepPanelMoveByVelocity_8017D64 ── */
enum {
    MOVE_ICE_IMMUNE_ELEMENT = 2, /* aqua objects do not slide on ice */
    MOVE_ICE_PANEL_TYPE = 7,     /* entering this panel adds one more panel to the move */
    MOVE_PHASE_ARRIVED = 0x14,   /* CurPhase once the object has reached its last panel */
    MOVE_SUBSTATE_ARRIVED = 8,   /* MoveSubState once the object has reached its last panel */
    MOVE_STEP_COMPARE_LIMIT = 2, /* what the collision update compares its step size with */
};

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
MovePanelCheck check_move_panel(u32 column, u32 row, u32 routine, u32 leftover);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);

/* The step's result, plus the second value left by the last panel routine it ran. */
typedef struct {
    step_result step;
    u32 panel_detail; /* row change of the collision update, or the object flags after a reservation */
} PanelStepOutcome;

/* The object reached its target: adopt the future panel, refresh collision
 * state and switch to the arrived move phase. */
static PanelStepOutcome finish_move(BattleObject *obj) {
    obj->PanelXY = obj->FuturePanelXY;
    set_coordinates_from_panels(obj);
    CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(obj);
    obj->CurPhase = MOVE_PHASE_ARRIVED;
    obj->MoveSubState = MOVE_SUBSTATE_ARRIVED;
    return (PanelStepOutcome){{MOVE_SUBSTATE_ARRIVED, MOVE_SUBSTATE_ARRIVED}, collision.delta_y};
}

/* The object has entered a new panel: release its old reservation and handle
 * the panel it is entering. */
static void leave_old_panel(BattleObject *obj) {
    remove_panel_reserve(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);

    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->PrimaryElement == MOVE_ICE_IMMUNE_ELEMENT) {
        return;
    }

    PanelDataLookup lookup = panel_data_lookup(obj->FuturePanelX, obj->FuturePanelY);

    /* Ice: the move goes on for one more panel. */
    if (lookup.panelData->Type == MOVE_ICE_PANEL_TYPE) {
        obj->PhaseInitialized++;
    }
}

/* object_stepPanelMoveByVelocity_8017D64 (bn6f 0x08017D64): moves a battle object one step toward its
 * future panel and resolves the panel it lands on. */
static PanelStepOutcome step_panel_move(BattleObject *obj) {
    /* Pixel coordinates of the future panel. */
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(obj->FuturePanelX, obj->FuturePanelY);

    /* Advance X and check whether it has reached the target column. */
    u32 old_x = obj->XCoord;
    u32 new_x = old_x + obj->XVelocity;
    obj->XCoord = new_x;
    bool arrived = is_value_in_range(target.x, new_x, old_x) != 0;

    /* Otherwise advance Y and check the target row. */
    if (!arrived) {
        u32 old_y = obj->YCoord;
        u32 new_y = old_y + obj->YVelocity;
        obj->YCoord = new_y;
        arrived = is_value_in_range(target.y, new_y, old_y) != 0;
    }

    /* Still in transit: keep panels in sync with the coordinates. */
    if (!arrived) {
        update_object_panels(obj);
        CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(obj);
        return (PanelStepOutcome){{collision.direction, collision.step_size - MOVE_STEP_COMPARE_LIMIT},
                                  collision.delta_y};
    }

    /* Entered a new panel. */
    leave_old_panel(obj);

    /* Count down the panels left to move; at zero or below, the move is finished. */
    s32 panels_left = obj->PhaseInitialized - 1;
    obj->PhaseInitialized = panels_left;
    if (panels_left <= 0) {
        return finish_move(obj);
    }

    /* Check the next panel, one signed step beyond the future panel. */
    u32 next_x = obj->FuturePanelX + (s8)obj->ContactPanelOffsetX;
    u32 step_y = (s8)obj->ContactOffsetY;
    u32 next_y = obj->FuturePanelY + step_y;
    /* The last two arguments are only handed back in the check's result, which is not used for them. */
    MovePanelCheck check = check_move_panel(next_x, next_y, step_y, 0);
    if (check.result == 0) {
        return finish_move(obj);
    }

    /* The object can move on: make that the future panel and reserve it. */
    obj->FuturePanelX = next_x;
    obj->FuturePanelY = next_y;
    reserve_panel_result reservation = reserve_panel(next_x, next_y, (ObjectHeader *)obj);
    return (PanelStepOutcome){{reservation.result, reservation.result}, reservation.object_flags};
}

step_result move_battle_object(BattleObject *obj) {
    return step_panel_move(obj).step;
}

/* object_stepPanelMoveByVelocity_8017D64: r5 = battle object. r4 is restored. */
Next object_stepPanelMoveByVelocity_8017D64(void) {
    u32 entry_r4 = R4;
    PanelStepOutcome outcome = step_panel_move(G(BattleObject, R5));
    R1 = outcome.panel_detail;
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── object_waitThenApplyPendingAction_8017E0A ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

#define PHASE_END_OBJECT_FLAG (1u << 20)

/* Tick down the battle object's phase counter. When it was already zero, clear object flag bit 20 and
 * switch to the pending state/action. The result holds the two operands of the addition that gives the
 * final value and condition flags. */
PhaseCountdownResult_sub_8017E0A count_down_phase(BattleObject *object, ObjectFlagsResult *cleared) {
    u32 phase = object->CurPhase;

    object->CurPhase = phase - 1;
    if (phase != 0) {
        /* still counting: the value is phase - 1, flags as for the subtraction */
        PhaseCountdownResult_sub_8017E0A counting = {phase, -1};
        return counting;
    }

    *cleared = clear_object_flags(PHASE_END_OBJECT_FLAG, object);

    u32 pendingStateAction = object->PendingStateAction;
    object->CurStateActionPhaseAndPhaseInitialized = pendingStateAction;
    object->PendingStateAction = 0;

    PhaseCountdownResult_sub_8017E0A finished = {0, 0};
    return finished;
}

Next object_waitThenApplyPendingAction_8017E0A(void) {
    ObjectFlagsResult cleared = {R1, R2};
    PhaseCountdownResult_sub_8017E0A result = count_down_phase(G(BattleObject, R5), &cleared);
    R1 = cleared.collision_data;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchMoveSubState ── */
/* the handlers of off_8017E38 (typed functions, called directly) */
PanelSlideResult begin_panel_slide_move(BattleObject *obj);
u32 move_toward_future_panel(BattleObject *obj);
PhaseCountdownResult decrement_phase_countdown(BattleObject *battleObject, u32 passthroughData, u32 passthroughFlags);
/* Move sub-state handler table: A_off_8017E38 holds one handler address per sub-state.
 * The original indexes it with the raw MoveSubState byte (no scaling), so the same
 * offset is used here. */

/* Selectors of off_8017E38 (a byte offset; the ROM words, in order: 0x08017e45, 0x08017f39, 0x08017fe7). */
enum {
    RUN_AI_BEGIN_PANEL_SLIDE_MOVE = 0,
    RUN_OBJECT_MOVE_TOWARD_FUTURE_PANEL_8017F38 = 4,
    RUN_OBJECT_DECREMENT_PHASE_COUNTDOWN = 8,
};

/* Look up and run the move handler for the battle object's current MoveSubState. */
static u32 dispatch_move_substate_ai_dispatchMoveSubState(
    Rec_dispatch_move_substate_ai_dispatchMoveSubState_object *object, u32 passthroughData) {
    u32 sub_state = object->MoveSubState;
    switch (sub_state) {
    case RUN_AI_BEGIN_PANEL_SLIDE_MOVE:
        return begin_panel_slide_move((BattleObject *)object).row;
    case RUN_OBJECT_MOVE_TOWARD_FUTURE_PANEL_8017F38:
        return move_toward_future_panel((BattleObject *)object);
    case RUN_OBJECT_DECREMENT_PHASE_COUNTDOWN:
        return decrement_phase_countdown((BattleObject *)object, passthroughData, 0).collision_data;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2001b5d0) */
        return passthroughData;
    }
}

/* ai_dispatchMoveSubState: r5 = battle object. Runs the handler selected by its sub-state. */
Next ai_dispatchMoveSubState(void) {
    R1 = dispatch_move_substate_ai_dispatchMoveSubState(
        G(Rec_dispatch_move_substate_ai_dispatchMoveSubState_object, R5), R1);
    RETURN_TO_CALLER();
}

/* ── ai_beginPanelSlideMove ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
HitSlide get_hit_slide_delta(BattleObject *object);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
PanelDirectionCheck check_panel_for_direction(u32 column, u32 row, BattleObject *object);
PanelStandableResult object_is_panel_standable(u32 column, u32 row, u32 entry_wanted_set, u32 entry_wanted_clear,
                                               u32 caller_value);

enum {
    SLIDE_SET_FLAG1 = 1 << 20,  /* object flag set while the slide runs */
    SLIDE_CLEAR_FLAGS = 0x1040, /* object flags cleared once the object is snapped */
    SLIDE_PANEL_FLAG = 0x20,    /* panel parameter bit that picks the table's odd entries */
    SLIDE_X_VELOCITY = 0xA0000, /* per panel of horizontal movement */
    SLIDE_Y_VELOCITY = 0x60000, /* per panel of vertical movement */
    SLIDE_PHASE_STARTED = 6,    /* PhaseInitialized value once the slide is chosen */
    SLIDE_BLOCKED_PHASE = 0x18, /* phase entered when the target panel is refused */
    SLIDE_SUB_STATE_MOVING = 4,
    SLIDE_SUB_STATE_BLOCKED = 8,
    SLIDE_TABLE_DIRECTION = 4, /* table offset when the hit direction is not 1 */
    SLIDE_TABLE_OFFSET = 2     /* table offset when the X step differs from the direction */
};

/* Operand pairs (first, second) whose addition leaves a given carry and overflow. */
#define ADD_CARRY_AND_OVERFLOW_OPERAND 0x80000000u /* added to itself */
#define ADD_CARRY_ONLY_OPERAND         0xFFFFFFFFu /* plus 1 */
#define ADD_OVERFLOW_ONLY_OPERAND      0x7FFFFFFFu /* plus 1 */

/* The slide is blocked: end the current phase. Carry and overflow stay as the panel check left them. */
static PanelSlideResult stop_panel_slide(BattleObject *obj, u32 passed_row, bool carry, bool overflow) {
    u32 flag_a = 0;
    u32 flag_b = 0;

    obj->CurPhase = SLIDE_BLOCKED_PHASE;
    obj->MoveSubState = SLIDE_SUB_STATE_BLOCKED;

    if (carry && overflow) {
        flag_a = ADD_CARRY_AND_OVERFLOW_OPERAND;
        flag_b = ADD_CARRY_AND_OVERFLOW_OPERAND;
    } else if (carry) {
        flag_a = ADD_CARRY_ONLY_OPERAND;
        flag_b = 1;
    } else if (overflow) {
        flag_a = ADD_OVERFLOW_ONLY_OPERAND;
        flag_b = 1;
    }
    return (PanelSlideResult){SLIDE_SUB_STATE_BLOCKED, passed_row, flag_a, flag_b};
}

/* Finish the current panel move, then try to start a slide to the next panel
 * in the direction given by the hit. */
PanelSlideResult begin_panel_slide_move(BattleObject *obj) {
    object_set_flag1(SLIDE_SET_FLAG1, obj);
    obj->RelatedObject1Ptr = NULL;

    /* snap onto the panel that was being moved to */
    obj->PanelXY = obj->FuturePanelXY;
    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    clear_object_flags(SLIDE_CLEAR_FLAGS, obj);
    {
        u32 future_x = obj->FuturePanelX;
        u32 future_y = obj->FuturePanelY;
        remove_panel_reserve(future_x, future_y, (uintptr_t)obj);
    }

    HitSlide delta = get_hit_slide_delta(obj);
    obj->ContactPanelOffsetX = delta.dx;
    obj->ContactOffsetY = delta.dy;
    obj->DirectionAngle = delta.direction;
    obj->PhaseInitialized = SLIDE_PHASE_STARTED;

    /* pick the table entry from the direction, the X offset and the current panel */
    u32 index = 0;
    u32 direction = obj->DirectionAngle;
    if (direction != 1) {
        index += SLIDE_TABLE_DIRECTION;
    }
    if (obj->ContactPanelOffsetX != direction) {
        index += SLIDE_TABLE_OFFSET;
    }
    {
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        if (find_panel_parameters(panel_x, panel_y).flags & SLIDE_PANEL_FLAG) {
            index += 1;
        }
    }

    u32 new_direction = byte_8017F24[index];
    obj->DirectionAngle = new_direction;

    u32 panel_y = obj->PanelY;
    u32 target_x = (s8)obj->ContactPanelOffsetX + obj->PanelX;
    u32 target_y = (s8)obj->ContactOffsetY + panel_y;

    if (new_direction != 0) {
        PanelDirectionCheck check = check_panel_for_direction(target_x, target_y, obj);
        if (check.result == 0) {
            u32 lhs = check.cmp_lhs;
            u32 rhs = check.cmp_rhs;
            bool carry = lhs >= rhs;
            bool overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
            return stop_panel_slide(obj, check.row, carry, overflow);
        }
    } else {
        PanelStandableResult check = object_is_panel_standable(target_x, target_y, direction, panel_y, (uintptr_t)obj);
        if (check.nzValue == 0) {
            return stop_panel_slide(obj, check.row_or_panel_aux, check.c, check.v);
        }
    }

    /* slide toward the target panel */
    obj->XVelocity = SLIDE_X_VELOCITY * (s8)obj->ContactPanelOffsetX;
    obj->YVelocity = SLIDE_Y_VELOCITY * (s8)obj->ContactOffsetY;
    obj->FuturePanelX = target_x;
    obj->FuturePanelY = target_y;
    obj->MoveSubState = SLIDE_SUB_STATE_MOVING;

    /* carry and overflow end up clear */
    return (PanelSlideResult){SLIDE_SUB_STATE_MOVING, target_y, 0, 0};
}

/* ai_beginPanelSlideMove(r5 = battle object) -> r0, r1, nz, c, v */
Next ai_beginPanelSlideMove(void) {
    PanelSlideResult result = begin_panel_slide_move(G(BattleObject, R5));
    R0 = result.sub_state;
    R1 = result.row;
    SET_FLAGS_ADD(result.flag_a, result.flag_b);
    SET_FLAGS_NZ(result.sub_state);
    RETURN_TO_CALLER();
}

/* ── object_moveTowardFuturePanel_8017F38 ── */
u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
PanelStandableResult object_is_panel_standable(u32 column, u32 row, u32 entry_wanted_set, u32 entry_wanted_clear,
                                               u32 caller_value);
PanelDirectionCheck check_panel_for_direction(u32 column, u32 row, BattleObject *object);

enum {
    SLIDE_IMMUNE_ELEMENT = 2,    /* aqua: ice panels do not extend its slide */
    SLIDE_ICE_PANEL_TYPE = 7,    /* panel type that adds one more slide step */
    SLIDE_END_PHASE = 0x14,      /* phase of the object once the slide is over */
    SLIDE_END_MOVE_SUBSTATE = 8, /* movement sub-state once the slide is over */
};

/* Advance one velocity axis; true once the new position has reached or passed the target. */
static bool advance_axis(u32 *position, u32 *velocity, u32 target) {
    u32 oldPosition = *position;
    u32 newPosition = *velocity + oldPosition;

    *position = newPosition;
    return is_value_in_range(target, newPosition, oldPosition) != 0;
}

/* Stop the slide on the current future panel and switch the object to its next phase.
 * Returns the Y delta of the collision panel update. */
static u32 finish_slide(BattleObject *obj) {
    obj->PanelXY = obj->FuturePanelXY;
    set_coordinates_from_panels(obj);
    CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(obj);

    obj->CurPhase = SLIDE_END_PHASE;
    obj->MoveSubState = SLIDE_END_MOVE_SUBSTATE;
    return collision.delta_y;
}

/* One frame of a panel-to-panel slide: move toward the future panel, and on arrival
 * either aim at the next panel or end the slide.
 * Returns the next panel row if the slide goes on to another panel, else the Y delta of the
 * collision panel update. */
u32 move_toward_future_panel(BattleObject *obj) {
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(obj->FuturePanelX, obj->FuturePanelY);

    /* Y only moves if X has not arrived yet. */
    bool arrived =
        advance_axis(&obj->XCoord, &obj->XVelocity, target.x) || advance_axis(&obj->YCoord, &obj->YVelocity, target.y);

    if (!arrived) {
        /* Still between panels: keep the occupied panels in sync with the position. */
        update_object_panels(obj);
        return update_collision_panels_object_updateCollisionPanels(obj).delta_y;
    }

    remove_panel_reserve(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);

    /* An ice panel grants an extra step, unless the object is immune to it. */
    if (obj->CollisionDataPtr->PrimaryElement != SLIDE_IMMUNE_ELEMENT) {
        PanelData *panelData = panel_data_lookup(obj->FuturePanelX, obj->FuturePanelY).panelData;
        if (panelData->Type == SLIDE_ICE_PANEL_TYPE) {
            obj->PhaseInitialized++;
        }
    }

    /* PhaseInitialized counts the remaining slide steps here. */
    s32 stepsLeft = obj->PhaseInitialized - 1;
    obj->PhaseInitialized = stepsLeft;
    if (stepsLeft <= 0) {
        return finish_slide(obj);
    }

    u32 nextX = obj->FuturePanelX + (s8)obj->ContactPanelOffsetX;
    u32 nextY = obj->FuturePanelY + (s8)obj->ContactOffsetY;
    bool blocked;

    if (obj->DirectionAngle == 0) {
        /* The panel check sets its own flag masks, so none are handed in. */
        blocked = object_is_panel_standable(nextX, nextY, 0, 0, (uintptr_t)obj).nzValue == 0;
    } else {
        blocked = check_panel_for_direction(nextX, nextY, obj).result == 0;
    }

    if (blocked) {
        return finish_slide(obj);
    }

    /* Aim at the next panel. */
    obj->FuturePanelX = nextX;
    obj->FuturePanelY = nextY;
    return nextY;
}

/* object_moveTowardFuturePanel_8017F38(r5 = battle object) -> r1 */
Next object_moveTowardFuturePanel_8017F38(void) {
    R1 = move_toward_future_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_decrementPhaseCountdown ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
typedef struct {
    u32 collision_data;
    u32 flags;
} call_object_clearFlag_result_object_decrementPhaseCountdown;
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline call_object_clearFlag_result_object_decrementPhaseCountdown
call_object_clearFlag_object_decrementPhaseCountdown(u32 clear_mask, BattleObject *object) {
    ObjectFlagsResult result = clear_object_flags(clear_mask, object);
    return (call_object_clearFlag_result_object_decrementPhaseCountdown){result.collision_data, result.flags};
}

enum {
    PHASE_COUNTDOWN_FLAG = 1u << 20 /* object flag cleared when the countdown runs out */
};

/* object_decrementPhaseCountdown: 08017FE6-08018002 THUMB, bn6f asm00_2.s:21838. Counts the object's
 * current phase down by one. While the phase was not 0 before the decrement, nothing else happens.
 * When it was already 0, the object clears the phase-countdown flag and moves its pending state action
 * into the current slot. - Finished: 0 + 0 gives Z set and N, C, V clear. One addition serves both
 * paths, so the adapter does not branch. */

PhaseCountdownResult decrement_phase_countdown(BattleObject *battleObject, u32 passthroughData, u32 passthroughFlags) {
    u32 phase = battleObject->CurPhase;

    /* Store the decremented count (wraps 0 -> 0xFF in the byte field). */
    battleObject->CurPhase = phase - 1;

    if (phase != 0) {
        /* Still counting down. */
        return (PhaseCountdownResult){phase - 1, passthroughData, passthroughFlags, -1, phase};
    }

    /* Countdown finished: clear the flag and promote the pending state action. */
    call_object_clearFlag_result_object_decrementPhaseCountdown cleared =
        call_object_clearFlag_object_decrementPhaseCountdown(PHASE_COUNTDOWN_FLAG, battleObject);

    u32 pendingAction = battleObject->PendingStateAction;
    battleObject->CurStateActionPhaseAndPhaseInitialized = pendingAction;
    battleObject->PendingStateAction = 0;

    return (PhaseCountdownResult){0, cleared.collision_data, cleared.flags, 0, 0};
}

/* Thin adapter: r5 = battle object. */
Next object_decrementPhaseCountdown(void) {
    PhaseCountdownResult res = decrement_phase_countdown(G(BattleObject, R5), R1, R2);
    R1 = res.collision_data;
    RETURN_TO_CALLER();
}

/* ── battle_runAnimHandler ── */
u32 begin_object_rise(BattleObject *object);
u32 update_effect_height(BattleObject *object);
void init_chip_pose_state(BattleObject *battleObject);
void wobble_then_launch_at_panel(Rec_launch_object_at_panel_object *object, u32 *scratch_out);
MovementResult update_panel_movement(BattleObject *object);
void do_nothing_nullsub_57(void);

/* Steps of the prevented animation: the values of PreventAnim, byte offsets into off_8018014. */
enum {
    PREVENT_ANIM_BEGIN_RISE = 0,
    PREVENT_ANIM_RISE = 4,
    PREVENT_ANIM_INIT_POSE = 8,
    PREVENT_ANIM_WOBBLE = 12,
    PREVENT_ANIM_GLIDE = 16,
    PREVENT_ANIM_NOTHING = 20
};

/* Run the step of the prevented animation that the object is in. Returns the step's leftover value, which is the
 * address of the step for those that have none. */
u32 run_anim_handler_battle_runAnimHandler(BattleObject *battleObject) {
    u32 step = battleObject->PreventAnim;
    u32 leftover = off_8018014[step / sizeof(*off_8018014)];

    switch (step) {
    case PREVENT_ANIM_BEGIN_RISE:
        return begin_object_rise(battleObject);
    case PREVENT_ANIM_RISE:
        return update_effect_height(battleObject);
    case PREVENT_ANIM_INIT_POSE:
        init_chip_pose_state(battleObject);
        return leftover;
    case PREVENT_ANIM_WOBBLE:
        wobble_then_launch_at_panel((Rec_launch_object_at_panel_object *)battleObject, &leftover);
        return leftover;
    case PREVENT_ANIM_GLIDE:
        return update_panel_movement(battleObject).y;
    case PREVENT_ANIM_NOTHING:
        do_nothing_nullsub_57();
        return leftover;
    default:
        return leftover;
    }
}

/* battle_runAnimHandler(r5 = battle object) -> r1 */
Next battle_runAnimHandler(void) {
    u32 object = R5;
    R1 = run_anim_handler_battle_runAnimHandler(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_startTimedZMoveAndSetAlliance_801802C ── */
u32 get_object_flags2(BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Start a timed rise: pick the alliance, head for the target height and take the object
 * off its reserved panel and collision region. Returns 0, the value the collision region
 * clear leaves for the caller. */
u32 begin_object_rise(BattleObject *object) {
    enum {
        PENDING_ALLIANCE_FLAG2 = 0x400,
        PENDING_ALLIANCE_FLAGS2_MASK = 0xC00,
        RISING_OBJECT_FLAG1 = 0x4000000,
        TARGET_HEIGHT = 0x40 << 16,
        RISE_DURATION_FRAMES = 0x20,
        RISE_SOUND = 0x12A,
        RISE_PREVENT_ANIM = 4
    };

    /* Set the alliance from the pending alliance flag, then clear the pending flags. */
    u32 flags = get_object_flags2(object);
    object->Alliance = (flags & PENDING_ALLIANCE_FLAG2) == 0;
    clear_object_flags2(PENDING_ALLIANCE_FLAGS2_MASK, object);
    object_set_flag1(RISING_OBJECT_FLAG1, object);

    /* Rise to the target height over the duration. */
    s32 distance = TARGET_HEIGHT - object->ZCoord;
    object->ZVelocity = bios_divide(distance, RISE_DURATION_FRAMES).quotient;

    /* Release the destination panel and disable collision during the rise. */
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    RemovePanelReserveOutcome release = release_panel_reservation(panelX, panelY, (uintptr_t)object);

    object->WobbleOrEffectTimer = RISE_DURATION_FRAMES;
    play_sound_effect(RISE_SOUND, release.result.reserve_flag_or_lookup_address);
    clear_collision_region_object_clearCollisionRegion(object);
    object->PreventAnim = RISE_PREVENT_ANIM;

    return 0;
}

Next object_startTimedZMoveAndSetAlliance_801802C(void) {
    R1 = begin_object_rise(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectStepZWithTimer_8018076 ── */
enum {
    EFFECT_EXPIRED_Z = 0x40 << 16,   /* height the object is put at when the effect timer runs out */
    EFFECT_EXPIRED_PREVENT_ANIM = 8, /* PreventAnim value set when the effect timer runs out */
};

/* Advance the object's height and reset it when the effect timer expires. */
u32 update_effect_height(BattleObject *object) {
    u32 height = object->ZCoord;
    u32 velocity = object->ZVelocity;
    object->ZCoord = height + velocity;

    if (--object->WobbleOrEffectTimer == 0) {
        object->ZCoord = EFFECT_EXPIRED_Z;
        object->PreventAnim = EFFECT_EXPIRED_PREVENT_ANIM;
    }

    return velocity;
}

/* battle_objectStepZWithTimer_8018076(r5 = battle object) -> r1 = Z velocity */
Next battle_objectStepZWithTimer_8018076(void) {
    R1 = update_effect_height(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initChipPoseState ── */
enum { PREVENT_ANIM_FRAMES = 12 };

/* Save the chip pose state and prevent animation for PREVENT_ANIM_FRAMES frames. */
void init_chip_pose_state(BattleObject *battleObject) {
    u8 effectTimer = battleObject->Unk_1e_Unk_1f;
    battleObject->WobbleOrEffectTimer = effectTimer;

    u16 chipID = battleObject->X16;
    battleObject->ChipID = chipID;

    u16 z = battleObject->Z16;
    battleObject->Z16Save = z;

    battleObject->PreventAnim = PREVENT_ANIM_FRAMES;
}

Next battle_initChipPoseState(void) {
    init_chip_pose_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_wobbleThenLaunchAtPanel ── */
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
LaunchResult_battle_launchObjectAtPanel aim_launch_at_panel(u32 panel_a, u32 panel_b,
                                                            Rec_launch_object_at_panel_object *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    WOBBLE_VARIANCE_MASK = 3,  /* range of the per-frame random jitter */
    LAUNCH_SOUND = 0x10C,      /* sound effect played when the object is lobbed */
    LAUNCH_PREVENT_ANIM = 0x10 /* PreventAnim value set on launch */
};

/* Wobble around the saved X and Z coordinates until the hold timer expires, then lob the object
 * at its contact panel. The scratch output gets the jittered X while still wobbling; on launch it
 * gets the target panel Y before the launch, which the launch itself may then replace. */
void wobble_then_launch_at_panel(Rec_launch_object_at_panel_object *object, u32 *scratch_out) {
    u32 savedX = object->ChipID << 16;
    u32 y = object->Y;
    u32 savedZ = object->Z16Save << 16;

    /* Only X and Z are jittered; Y is carried through unchanged. */
    VarianceResult wobble = add_random_variance_to_two_coords(savedX, savedZ, WOBBLE_VARIANCE_MASK, y, 0, 0, 0);
    object->unk_34 = wobble.x;
    object->Y = wobble.kept_a;
    object->unk_3C = wobble.y;
    *scratch_out = wobble.x;

    if (--object->WobbleOrEffectTimer != 0) {
        return;
    }

    /* Restore the original position before launching toward the contact panel. */
    object->X16 = object->ChipID;
    object->Z16 = object->Z16Save;

    u8 panelX = object->ContactPanelOffsetX;
    u8 panelY = object->ContactOffsetY;
    object->FuturePanelX = panelX;
    object->FuturePanelY = panelY;

    *scratch_out = panelY;
    LaunchResult_battle_launchObjectAtPanel at_panel = aim_launch_at_panel(panelX, panelY, object);
    *scratch_out = at_panel.remainder;
    object->WobbleOrEffectTimer = at_panel.flight_frames;

    play_sound_effect(LAUNCH_SOUND, 0);
    object->PreventAnim = LAUNCH_PREVENT_ANIM;
}

Next battle_wobbleThenLaunchAtPanel(void) {
    wobble_then_launch_at_panel(G(Rec_launch_object_at_panel_object, R5), &R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_glideThenLandOnFuturePanel_80180EC ── */
void set_coordinates_from_panels(BattleObject *battleObject);
DimmingRegionSpawn spawn_and_flag_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_object, u32 damage, u32 hit_params);

#define LANDING_REGION_PARAMS 0x06050001u

enum { LANDING_HIT_PARAMS = 3, GLIDE_LANDED_ACTION = 2 };

/* Glide one frame towards the future panel. On arrival the object hits that panel, loses its HP
 * and goes to its next action. */
MovementResult update_panel_movement(BattleObject *object) {
    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;
    object->ZCoord -= object->ZVelocity;

    u32 timer = object->WobbleOrEffectTimer;
    object->WobbleOrEffectTimer = timer - 1;
    if (timer != 1) {
        return (MovementResult){timer - 1, object->YCoord, object->ZCoord, object->XVelocity, timer};
    }

    object->PanelX = object->FuturePanelX;
    object->PanelY = object->FuturePanelY;
    set_coordinates_from_panels(object);
    DimmingRegionSpawn hit =
        spawn_and_flag_region(object->PanelX, object->PanelY, object->Element, 0, LANDING_REGION_PARAMS, object,
                              object->DamageAndStaminaDamageCounterDisabler, LANDING_HIT_PARAMS);
    object->HP = 0;
    object->CurAction = GLIDE_LANDED_ACTION;
    object->CurPhaseAndPhaseInitialized = 0;
    return (MovementResult){0, hit.region_result.aux1, hit.region_result.aux2, hit.element, timer};
}

/* battleObject_glideThenLandOnFuturePanel_80180EC(r5 = object) -> r0 to r3, flags */
Next battleObject_glideThenLandOnFuturePanel_80180EC(void) {
    MovementResult result = update_panel_movement(G(BattleObject, R5));
    R0 = result.timer, R1 = result.y;
    R2 = result.z, R3 = result.step_x;
    SET_FLAGS_CMP(result.timer_before, 1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── nullsub_57 ── */
void do_nothing_nullsub_57(void) {
}

Next nullsub_57(void) {
    do_nothing_nullsub_57();
    RETURN_TO_CALLER();
}

/* ── object_stepAnim ── */
void start_object_erase(BattleObject *object);
u32 step_erase_and_spawn_panel_replacement(BattleObject *object);

/* Byte offsets into the handler table off_801814C, kept in PreventAnim. */
enum { ERASE_STATE_START = 0, ERASE_STATE_VANISHING = 4 };

/* Run this frame's erase step for a battle object: start the erase, or advance the
 * vanish that is already running. step_value receives the handler's table entry
 * before the handler runs; the vanish step then replaces it with its own result. */
static void step_object_animation(BattleObject *object, u32 *step_value) {
    u8 state = object->PreventAnim;
    *step_value = off_801814C[state / sizeof(*off_801814C)];

    switch (state) {
    case ERASE_STATE_START:
        start_object_erase(object);
        *step_value = 0;
        break;
    case ERASE_STATE_VANISHING:
        *step_value = step_erase_and_spawn_panel_replacement(object);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

Next object_stepAnim(void) {
    u32 saved_r4 = R4;
    step_object_animation(G(BattleObject, R5), &R1);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_startErase ── */
/* typed functions of the game functions it calls */
u32 get_object_flags2(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    ERASE_FLAGS2_SELECTOR = 0x1000,        /* ObjectFlags2 bit that picks the erase effect */
    ERASE_FLAGS1_IF_SELECTED = 0x10000000, /* ObjectFlags1 erase bit when the selector is set */
    ERASE_FLAGS1_DEFAULT = 0x20000000,     /* ObjectFlags1 erase bit otherwise */
    ERASE_CLEARED_FLAGS2 = 0x3000,         /* ObjectFlags2 bits dropped on erase */
    ERASE_VANISH_FRAMES = 60,
    ERASE_PREVENT_ANIM = 4
};

void start_object_erase(BattleObject *object) {
    u32 flags = get_object_flags2(object);
    u32 eraseFlag = (flags & ERASE_FLAGS2_SELECTOR) ? ERASE_FLAGS1_IF_SELECTED : ERASE_FLAGS1_DEFAULT;

    /* Start the selected erase effect and the vanish timer. */
    object_set_flag1(eraseFlag, object);
    clear_object_flags2(ERASE_CLEARED_FLAGS2, object);
    object->WobbleOrEffectTimer = ERASE_VANISH_FRAMES;

    /* Release the reserved panel and disable collision and animation. */
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    release_panel_reservation(panelX, panelY, (uintptr_t)object);
    clear_collision_region_object_clearCollisionRegion(object);
    object->PreventAnim = ERASE_PREVENT_ANIM;
}

Next object_startErase(void) {
    start_object_erase(G(BattleObject, R5));
    R1 = 0; /* as left by clearing the collision region */
    RETURN_TO_CALLER();
}

/* ── battleObject_stepEraseAndSpawnPanelReplacement_8018186 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_object_slot_code(u32 object);
/* generated wrapper: battle_getObjectListSlotCode_800F806 calls its typed function battle_object_slot_code directly (C values, no guest registers) */
static inline u32 call_sub_800F806(u32 object) {
    return battle_object_slot_code(object);
}

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
/* generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 calls its typed function clear_battle_object_list directly (C values, no guest registers) */
static inline void call_clearEntryOfBattleStateBattleObjectList_800F656(u32 object) {
    u32 count;
    u32 lastEntry;
    clear_battle_object_list(object, &count, &lastEntry);
}

u32 clear_drop_entry_by_id(u32 dropId);
/* generated wrapper: battle_clearDropEntryById calls its typed function clear_drop_entry_by_id directly (C values, no guest registers) */
static inline u32 call_battle_clearDropEntryById(u32 dropId) {
    return clear_drop_entry_by_id(dropId);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_stepEraseAndSpawnPanelReplacement_8018186(BattleObject *object) {
    return object_read_flags(object);
}

FieldPanelSpawnResult spawn_field_panel_object(u32 panelX, u32 panelY, u32 alliance, u32 spawnZ, u32 spawnParams,
                                               u32 damage);
/* generated wrapper: battle_spawnFieldPanelObject calls its typed function spawn_field_panel_object directly (C values, no guest registers) */
static inline u32 call_battle_spawnFieldPanelObject(u32 panelX, u32 panelY, u32 alliance, u32 spawnZ, u32 spawnParams,
                                                    u32 damage) {
    return spawn_field_panel_object(panelX, panelY, alliance, spawnZ, spawnParams, damage).r1;
}

u32 setup_a3_object(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams, u32 damageWord,
                    BattleObject *parent);
/* generated wrapper: battle_spawnA3SetupObject calls its typed function setup_a3_object directly (C values, no guest registers) */
static inline u32 call_battle_spawnA3SetupObject(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                                 BattleObject *parent, u32 damageWord) {
    return setup_a3_object(panelX, panelY, spawnY, spawnZ, spawnParams, damageWord, parent);
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    ERASE_FLASH_VISIBLE_FLAG = 2,              /* header flag toggled to make the object flash */
    ERASE_FLASH_TIMER_BIT = 2,                 /* timer bit that selects the flash phase */
    ERASE_EFFECT_PARAMS = 0x42,                /* parameters of the erase effect object */
    OBJECT_LIST_NODE_SIZE = 0x10,              /* list node in front of each battle object */
    REPLACEMENT_PARAMS_BASE = 0x100,           /* added to the object's list slot code */
    FIELD_PANEL_PARAMS_VARIANT = 3,            /* added to the parameters for a field panel object */
    REPLACE_WITH_FIELD_PANEL_FLAG = 0x10000000 /* object flag choosing a field panel replacement */
};

/* Flash the object and play its erase effect until the timer expires. */
u32 step_erase_and_spawn_panel_replacement(BattleObject *object) {
    u32 result = ERASE_FLASH_VISIBLE_FLAG;

    object->Flags |= OBJECT_FLAG_VISIBLE;
    if ((object->WobbleOrEffectTimer & ERASE_FLASH_TIMER_BIT) == 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;

        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;
        spawn_effect_object_0(x, y, z, ERASE_EFFECT_PARAMS);
        /* spawning leaves the address of this object's list node as the result */
        result = (uintptr_t)object - OBJECT_LIST_NODE_SIZE;
    }

    if (--object->WobbleOrEffectTimer != 0) {
        return result;
    }

    /* Remove the old object from the battle and drop lists. */
    u32 panelParams = (REPLACEMENT_PARAMS_BASE + call_sub_800F806((uintptr_t)object)) << 8;
    call_clearEntryOfBattleStateBattleObjectList_800F656((uintptr_t)object);
    u32 dropResult = call_battle_clearDropEntryById((uintptr_t)object);
    u32 objectFlags = call_object_getFlag_battleObject_stepEraseAndSpawnPanelReplacement_8018186(object);

    /* Spawn the replacement on the same panel and alliance. */
    u8 panelX = object->PanelX;
    u8 panelY = object->PanelY;
    u8 alliance = object->Alliance;
    u32 damageData = object->DamageAndStaminaDamageCounterDisabler;

    if (objectFlags & REPLACE_WITH_FIELD_PANEL_FLAG) {
        result = call_battle_spawnFieldPanelObject(panelX, panelY, alliance, dropResult,
                                                   panelParams + FIELD_PANEL_PARAMS_VARIANT, damageData);
    } else {
        result = call_battle_spawnA3SetupObject(panelX, panelY, alliance, dropResult, 1, object, damageData);
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return result;
}

Next battleObject_stepEraseAndSpawnPanelReplacement_8018186(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedLR = LR;
    R1 = step_erase_and_spawn_panel_replacement(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── hideSummonsWhenBlind_80181F6 ── */
u32 battle_time_stop_flag(void);
PlayerSearch search_player_actor(u32 alliance, u32 version);
u32 object_read_flags(BattleObject *object);

#define OBJ_FLAG_BLINDED 0x2000 /* object flag set while the player is blinded */

/* Show a summon while time is not stopped, then hide it again if it is on the
 * other side from the local player and that player is blinded. Returns obj.
 * overflow is updated only when the player lookup runs: it then holds the
 * signed overflow of the lookup's last comparison.
 * version is set from the last find_player_actor call; it stays as it is when there is none. */
static BattleObject *update_summon_visibility(BattleObject *obj, bool *overflow, u32 *version) {
    BattleState *battleState;
    u8 playerSide;
    u8 alliance;
    FindPlayerResult found;

    if (battle_time_stop_flag() == 0) {
        obj->Flags |= OBJECT_FLAG_VISIBLE;
    }

    /* Summons on the local player's own side stay as they are. */
    battleState = eToolkit.BattleStatePtr;
    playerSide = battleState->PlayerSide;
    alliance = obj->Alliance;
    if (playerSide == alliance) {
        return obj;
    }

    /* Find the player opposing the summon and check for blindness. */
    PlayerSearch player_search = search_player_actor(obj->Alliance ^ 1, *version);
    *version = player_search.version;
    found = player_search.found;
    *overflow =
        (((found.flags_lhs ^ found.flags_rhs) & (found.flags_lhs ^ (found.flags_lhs - found.flags_rhs))) >> 31) != 0;
    if (found.actor == NULL) {
        return obj;
    }
    if ((object_read_flags(found.actor) & OBJ_FLAG_BLINDED) == 0) {
        return obj;
    }

    /* The player is blinded: the summon is not drawn. */
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    return obj;
}

/* Entry for typed callers, which do not use the overflow result. */
BattleObject *hide_summons_when_blind(BattleObject *obj) {
    u32 version = 0;
    bool overflow = false;

    return update_summon_visibility(obj, &overflow, &version);
}

Next hideSummonsWhenBlind_80181F6(void) {
    bool overflow = OVERFLOW_FLAG();
    R5 = (u32)(uintptr_t)update_summon_visibility(G(BattleObject, R5), &overflow, &R2);
    cpu.v = overflow;
    RETURN_TO_CALLER();
}

/* ── battle_shakeRenderCoords ── */
BattleObject *hide_summons_when_blind(BattleObject *obj);
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);

enum {
    SHAKE_DURATION = 30,    /* frames the shake lasts after the last trigger */
    SHAKE_VARIANCE = 3,     /* strength of the random offset */
    SHAKE_PREVENT_ANIM = 4, /* PreventAnim value set when the position is saved */
    FIXED_POINT_SHIFT = 16  /* coordinates are 16.16 fixed point */
};

/* Shake a battle object's render position for a short time after it is triggered.
 * The object's resting X/Z are saved first (X in the ChipID field), jittered
 * while the timer runs, and restored once it reaches zero.
 * Returns the jittered X coordinate while shaking, otherwise the collision
 * data's trigger value.
 * The kept values are only handed through the random variance routine. */
static u32 shake_render_coords(BattleObject *obj, u32 kept_b, u32 kept_c, u32 kept_d) {
    hide_summons_when_blind(obj);

    if (obj->PreventAnim == 0) {
        /* remember the resting position */
        obj->ChipID = obj->X16;
        obj->Z16Save = obj->Z16;
        obj->WobbleOrEffectTimer = 0;
        obj->PreventAnim = SHAKE_PREVENT_ANIM;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    u32 trigger = collision->FinalDamage;
    if (trigger != 0) {
        obj->WobbleOrEffectTimer = SHAKE_DURATION;
    }

    u32 timer = obj->WobbleOrEffectTimer;
    if (timer == 0) {
        /* done: put the object back where it was */
        obj->X16 = obj->ChipID;
        obj->Z16 = obj->Z16Save;
        return trigger;
    }

    obj->WobbleOrEffectTimer = timer - 1;

    /* jitter around the saved X/Z; Y is left as it is */
    u32 saved_x = obj->ChipID << FIXED_POINT_SHIFT;
    u32 y_coord = obj->YCoord;
    u32 saved_z = obj->Z16Save << FIXED_POINT_SHIFT;
    VarianceResult jittered =
        add_random_variance_to_two_coords(saved_x, saved_z, SHAKE_VARIANCE, y_coord, kept_b, kept_c, kept_d);

    obj->XCoord = jittered.x;
    obj->YCoord = y_coord;
    obj->ZCoord = jittered.y; /* the second jittered coordinate is Z */
    return jittered.x;
}

/* battle_shakeRenderCoords(r5 = battle object) -> r1 (r4, r5 are left unchanged) */
Next battle_shakeRenderCoords(void) {
    u32 object = R5;
    R1 = shake_render_coords(G(BattleObject, object), R4, R6, R7);
    R5 = object;
    RETURN_TO_CALLER();
}
