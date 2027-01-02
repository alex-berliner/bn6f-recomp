/*
 * battle/ai/navi_actor_steps.c
 * Sets up a navi object from its stats and runs its shared attack end and landing steps.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_initNaviFromStats ── */
void battle_getObjectNameID(BattleObject *battleObject);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
u32 get_navi_stats_2034a60_byte(u32 record_index, u32 offset);
void detach_related_object_dispatch(u32 type_index, BattleObject *object);
u32 mark_used_action(BattleObject *battleObject);
void set_navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset, u16 value);
NaviStatsAddr navi_stats_addr(u32 navi_index);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
u8 get_loaded_navi_id(u32 slotIndex);
void init_navi_for_alliance(u32 alliance, u32 navi_index);
void navi_stats_setup(BattleObject *object, u32 *collision_addr);
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
NaviPaletteChoice pick_palette_index_for_navi(BattleObject *battle_obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 dispatch_popup_for_object(u32 object_addr, BattleObject *battle_object, u32 routine_arg);
void dispatch_mode_dispatchMode_8011268(u32 mode, u32 spawn_z, BattleObject *object);
void dispatch_actor_by_type_and_ai_index(u32 *actorTypeTable, BattleObject *actor, u32 handlerValue, u32 handlerData,
                                         u32 handlerExtra);
StatusClearResult reset_object_status(BattleObject *object);
AllianceStatHword look_up_navi_stat_hword(BattleObject *battle_object, u32 stat_offset);
u32 lookup_row_entry(u32 row, u32 column);
void set_struct2035280_byte_1c(u8 value);
ArmRefreshResult refresh_tracked_arm_pos(BattleObject *object, u32 r1_in);
CollisionClearResult clear_collision_data(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ElementWeaknessSetup apply_navi_element_weakness(BattleObject *battle_object);
void begin_turn_for_side(BattleObject *battleObj, u32 scratch);
ObjectFlagsResult end_invulnerability(BattleObject *object);

#define ACTOR_TYPE_TABLE ((u32 *)(uintptr_t)A_off_800F388)

enum {
    CHANGED_NAVI_STATS_SIZE = 0x64,
    CHANGED_NAVI_STAT_AI_INDEX = 0x29,
    CHANGED_NAVI_STAT_FORM = 0x2C,
    CHANGED_NAVI_STAT_HP = 0x40,
    CHANGED_NAVI_STAT_MAX_HP = 0x42,
    CHANGED_NAVI_NAME_ID_BASE = 0x1A0,
    CHANGED_NAVI_SPRITE_FLAGS = 0x80,
    CHANGED_NAVI_START_ANIM = 3,
    CHANGED_NAVI_HUD_VALUE = 1,
    CHANGED_NAVI_CLEARED_FLAG = 0x08000000,
};

/* The side's stats as they were loaded for the battle. */
static u32 loaded_navi_stats(const BattleObject *object) {
    return (uintptr_t)(&eBattleNaviStats2034A60 + object->Alliance);
}

/* Leave the old navi. When the side's stats are the loaded navi's, keep its HP by storing the stats. */
static void put_away_old_navi(BattleObject *object) {
    detach_related_object_dispatch(get_alliance_navi_stats_byte(object, CHANGED_NAVI_STAT_FORM), object);
    battle_getObjectNameID(object);
    mark_used_action(object);

    u32 loaded_navi = get_navi_stats_2034a60_byte(object->Alliance, CHANGED_NAVI_STAT_AI_INDEX);
    if (get_alliance_navi_stats_byte(object, CHANGED_NAVI_STAT_AI_INDEX) == loaded_navi) {
        set_navi_stats_hword_for_object(object, CHANGED_NAVI_STAT_HP, object->HP);
        copy_words_CopyWords((uintptr_t)navi_stats_addr(object->Alliance).entry_address, loaded_navi_stats(object),
                             CHANGED_NAVI_STATS_SIZE);
    }
}

/* Get the stats of the navi to change to: the stored ones when it is the loaded navi, else new ones. */
static void load_new_navi_stats(BattleObject *object) {
    u32 loaded_navi = get_navi_stats_2034a60_byte(object->Alliance, CHANGED_NAVI_STAT_AI_INDEX);
    u32 new_navi = get_loaded_navi_id(object->Alliance);
    u32 collision_address = 0;

    if (new_navi == loaded_navi) {
        copy_words_CopyWords(loaded_navi_stats(object), (uintptr_t)navi_stats_addr(object->Alliance).entry_address,
                             CHANGED_NAVI_STATS_SIZE);
    } else {
        init_navi_for_alliance(object->Alliance, new_navi);
    }
    navi_stats_setup(object, &collision_address);
}

/* Load the sprite of the new navi and its form, standing. */
static void load_new_navi_sprite(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    u32 form = get_alliance_navi_stats_byte(object, CHANGED_NAVI_STAT_FORM);
    u32 navi = get_alliance_navi_stats_byte(object, CHANGED_NAVI_STAT_AI_INDEX);
    u32 category;
    u32 sprite = chip_class_lookup(navi, form, &category);

    load_object_sprite_sprite_load(CHANGED_NAVI_SPRITE_FLAGS, category, sprite, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    object->CurAnim = CHANGED_NAVI_START_ANIM;
    set_sprite_animation_sprite_setAnimation(header, CHANGED_NAVI_START_ANIM);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(pick_palette_index_for_navi(object).palette, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
}

/* MegaMan's HP comes from his stats, that of another navi from a table. */
static void set_new_navi_hp(BattleObject *object) {
    u32 navi = get_alliance_navi_stats_byte(object, CHANGED_NAVI_STAT_AI_INDEX);

    if (navi == 0) {
        object->MaxHP = look_up_navi_stat_hword(object, CHANGED_NAVI_STAT_MAX_HP).value;
        object->HP = look_up_navi_stat_hword(object, CHANGED_NAVI_STAT_HP).value;
    } else {
        u32 hp = lookup_row_entry(navi, object->Alliance);
        object->HP = hp;
        object->MaxHP = hp;
    }
}

/* Turn the object into the navi chosen for its side. */
void change_navi_from_stats(BattleObject *object, AIAttackVars *attack_vars) {
    AIData *ai_data = object->AIDataPtr;

    put_away_old_navi(object);
    load_new_navi_stats(object);

    u32 navi = get_navi_stats_byte_GetBattleNaviStatsByte(object->Alliance, CHANGED_NAVI_STAT_AI_INDEX);
    ai_data->AIIndex = navi;
    object->NameID = navi + CHANGED_NAVI_NAME_ID_BASE;
    load_new_navi_sprite(object);

    if (get_alliance_navi_stats_byte(object, CHANGED_NAVI_STAT_AI_INDEX) == 0) {
        dispatch_mode_dispatchMode_8011268(get_alliance_navi_stats_byte(object, CHANGED_NAVI_STAT_FORM), 0, object);
    } else {
        dispatch_popup_for_object((uintptr_t)object, object, 0);
    }
    dispatch_actor_by_type_and_ai_index(ACTOR_TYPE_TABLE, object, (uintptr_t)ai_data, (uintptr_t)attack_vars, 0);
    reset_object_status(object);
    mark_used_action(object);
    set_new_navi_hp(object);

    set_struct2035280_byte_1c(CHANGED_NAVI_HUD_VALUE);
    refresh_tracked_arm_pos(object, 0);
    clear_collision_data(object);
    clear_object_flags(CHANGED_NAVI_CLEARED_FLAG, object);
    apply_navi_element_weakness(object);
    begin_turn_for_side(object, (uintptr_t)ai_data);
    end_invulnerability(object);
    attack_vars->StepAndInitFlag = NAVI_CHANGE_STEP_WAIT;
}

/* battle_initNaviFromStats(r5 = battle object, r7 = attack vars) */
Next battle_initNaviFromStats(void) {
    u32 caller_r4 = R4, object = R5, attack_vars = R7, caller_r8 = R8;
    change_navi_from_stats(G(BattleObject, object), G(AIAttackVars, attack_vars));
    R4 = caller_r4, R5 = object, R7 = attack_vars, R8 = caller_r8;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitThenExitAttackState_802D8F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_struct2035280_byte_1c(u8 value);
/* generated wrapper: battle_setByte203529C_801E0D0 calls its typed function set_struct2035280_byte_1c directly (C values, no guest registers) */
static inline void call_sub_801E0D0_sub_802D8F0(u32 value) {
    set_struct2035280_byte_1c((u8)value);
}

AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);
/* generated wrapper: SetAIDataUnk0x48Flag calls its typed function set_ai_data_flag_bits directly (C values, no guest registers) */
static inline void call_SetAIDataUnk0x48Flag(u32 flag_bits, BattleObject *battle_object) {
    set_ai_data_flag_bits(flag_bits, battle_object);
}

ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
/* generated wrapper: ClearAIDataUnk0x48Flag calls its typed function clear_ai_data_flags_ClearAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline void call_ClearAIDataUnk0x48Flag_sub_802D8F0(u32 clear_mask, BattleObject *battle_object) {
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(clear_mask, battle_object);
}

ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
/* generated wrapper: ClearAIData_Unk_44_Flag calls its typed function clear_ai_data_flags_ClearAIData_Unk_44_Flag directly (C values, no guest registers) */
static inline void call_ClearAIData_Unk_44_Flag_sub_802D8F0(u32 mask, BattleObject *battle_object) {
    clear_ai_data_flags_ClearAIData_Unk_44_Flag(mask, battle_object);
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
typedef struct {
    bool c;
    bool v;
} call_object_exitAttackState_result_sub_802D8F0;
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline call_object_exitAttackState_result_sub_802D8F0 call_object_exitAttackState_sub_802D8F0(
    BattleObject *battle_object) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState(battle_object);
    return (call_object_exitAttackState_result_sub_802D8F0){
        (u32)(0u - result.carry) + (u32)result.carry < (u32)(0u - result.carry),
        ((~((u32)(0u - result.carry) ^ (u32)result.carry) &
          ((u32)(0u - result.carry) ^ ((u32)(0u - result.carry) + (u32)result.carry))) >>
         31) != 0};
}

enum {
    /* AI data flag bits changed when the timed attack ends */
    ATTACK_END_SET_FLAGS_48 = 0x4000,   /* set in the flags word at 0x48 */
    ATTACK_END_CLEAR_FLAGS_48 = 0x1800, /* cleared in the flags word at 0x48 */
    ATTACK_END_CLEAR_FLAGS_44 = 0x8600  /* cleared in the flags word at 0x44 */
};

/* Counts down the attack's step timer. A new attack starts with the default
 * timeout and attack element. When the timer runs out, the attack ends. */
void step_attack_timer(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    if (attack_vars->StepTimer-- != 0) {
        return;
    }

    /* Timer expired: clear the attack state and exit the attack. */
    call_sub_801E0D0_sub_802D8F0(0);
    call_SetAIDataUnk0x48Flag(ATTACK_END_SET_FLAGS_48, object);
    call_ClearAIDataUnk0x48Flag_sub_802D8F0(ATTACK_END_CLEAR_FLAGS_48, object);
    call_ClearAIData_Unk_44_Flag_sub_802D8F0(ATTACK_END_CLEAR_FLAGS_44, object);
    /* The last two arguments are unused by the exit. */
    call_object_exitAttackState_sub_802D8F0(object);
}

/* aiAttack_waitThenExitAttackState_802D8F0: 0802D8F0-0802D926 THUMB, bn6f asm03_0.s:16922
 * inputs: r5 r6 r7 lr; outputs: lr (the flags are clobbered) */
Next aiAttack_waitThenExitAttackState_802D8F0(void) {
    step_attack_timer(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchByHitElement_802D926 ── */
SpriteAnimRefresh refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(
    BattleObject *obj, ObjectHeader *objAddr, u32 paletteRecord, u32 lastUpdateValue, bool carry, bool overflow);
void returnToFuturePanelTick(BattleObject *object, AIAttackVars *attackVars);
u32 init_navi_object_from_stats(BattleObject *obj, u32 combat_flags, AIAttackVars *attack_vars);
u32 countdown_and_exit_attack(BattleObject *battle_object, AIAttackVars *attack_vars);

/* Run one step of the attack action that changes the navi back; its plain variant keeps the sprite up to date. */
void step_navi_change_back(BattleObject *object, AIAttackVars *attack_vars) {
    switch (attack_vars->AttackStep) {
    case NAVI_CHANGE_STEP_LEAVE:
        returnToFuturePanelTick(object, attack_vars);
        break;
    case NAVI_CHANGE_STEP_LOAD:
        init_navi_object_from_stats(object, 0, attack_vars);
        break;
    case NAVI_CHANGE_STEP_WAIT:
        countdown_and_exit_attack(object, attack_vars);
        break;
    default:
        /* the game has no handler for any other step */
        break;
    }
    if (attack_vars->AttackVariant == 0) {
        refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(object, (ObjectHeader *)object, 0, 0,
                                                                                false, false);
    }
}

/* aiAttack_dispatchByHitElement_802D926(r5 = battle object, r7 = attack vars) */
Next aiAttack_dispatchByHitElement_802D926(void) {
    u32 caller_r4 = R4, object = R5, caller_r6 = R6, attack_vars = R7;
    step_navi_change_back(G(BattleObject, object), G(AIAttackVars, attack_vars));
    R4 = caller_r4, R5 = object, R6 = caller_r6, R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_returnToFuturePanelTick_802D950 ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 check_emerge_direction_flip(BattleObject *battleObject);
void refresh_sprite_and_arm(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);

enum {
    RETURN_CLEARED_FLAGS = 0x1C41, /* ObjectFlags1 bits dropped on return */
    RETURN_CLEARED_FLAGS2 = 0x10,  /* ObjectFlags2 bit dropped on return */
    RETURN_ANIMATION = 4,          /* animation started on the future panel */
    RETURN_WAIT_TICKS = 4          /* length of the pause after returning */
};

/* On the first tick the object is snapped to its future panel, its panel reservation and collision are
 * refreshed, and its animation and AI links are reset. Every tick then counts the step timer down, and
 * when it runs out the attack goes back to its starting step. */
void returnToFuturePanelTick(BattleObject *object, AIAttackVars *attackVars) {
    /* StepInitialized is zero until the return has been set up. */
    if (attackVars->StepInitialized == 0) {
        u8 futurePanelX = object->FuturePanelX;
        object->PanelX = futurePanelX;
        u8 futurePanelY = object->FuturePanelY;
        object->PanelY = futurePanelY;

        remove_panel_reserve(futurePanelX, futurePanelY, (uintptr_t)object);
        set_coordinates_from_panels(object);
        *(u32 *)&object->Z = 0; /* the whole word at Z is cleared */
        update_collision_panels_object_updateCollisionPanels(object);
        object->DirectionFlip = check_emerge_direction_flip(object);
        refresh_sprite_and_arm(object);
        clear_object_flags(RETURN_CLEARED_FLAGS, object);
        clear_object_flags2(RETURN_CLEARED_FLAGS2, object);
        set_object_animation_object_setAnimation(object, RETURN_ANIMATION);

        object->RelatedObject1Ptr = NULL;
        object->AIDataPtr->TempAttackObjectPtr = NULL;
        object->AIDataPtr->AIScriptOffset = 0;

        attackVars->StepTimer = RETURN_WAIT_TICKS;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the step timer down. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer <= 0) {
        /* Halfword write: sets the step and clears the set-up byte after it. */
        *(u16 *)&attackVars->AttackStep = AI_ATTACK_STEP_START;
    }
}

Next aiAttack_returnToFuturePanelTick_802D950(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    returnToFuturePanelTick(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_initNaviObjectFromStats ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsAddr(u32 navi_index) {
    return (u32)(uintptr_t)navi_stats_addr(navi_index).entry_address;
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_battle_initNaviObjectFromStats(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_battle_initNaviObjectFromStats(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
typedef struct {
    u32 value;
    u32 result;
} call_chip_class_lookup_800FC9E_result;
/* generated wrapper: chip_class_lookup_800FC9E calls its typed function chip_class_lookup directly (C values, no guest registers) */
static inline call_chip_class_lookup_800FC9E_result call_chip_class_lookup_800FC9E(u32 class, u32 code) {
    u32 flag;
    u32 result = chip_class_lookup(class, code, &flag);
    return (call_chip_class_lookup_800FC9E_result){flag, result};
}

void set_struct2035280_byte_1c(u8 value);
/* generated wrapper: battle_setByte203529C_801E0D0 calls its typed function set_struct2035280_byte_1c directly (C values, no guest registers) */
static inline void call_sub_801E0D0(u32 value) {
    set_struct2035280_byte_1c((u8)value);
}

void battle_getObjectNameID(BattleObject *battleObject);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
NaviPaletteChoice pick_palette_index_for_navi(BattleObject *battle_obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 dispatch_popup_for_object(u32 object_addr, BattleObject *battle_object, u32 routine_arg);
void dispatch_mode_dispatchMode_8011268(u32 mode, u32 spawn_z, BattleObject *object);
StatusClearResult reset_object_status(BattleObject *object);
u32 open_battle_turn(BattleObject *object, u32 init_arg, u32 reset_arg);
void reset_ai_state(BattleObject *battleObject);
AllianceStatHword look_up_navi_stat_hword(BattleObject *battle_object, u32 stat_offset);
ArmRefreshResult refresh_tracked_arm_pos(BattleObject *object, u32 r1_in);
void process_chip_range_in_hand(u32 slot);
CollisionClearResult clear_collision_data(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ElementWeaknessSetup apply_navi_element_weakness(BattleObject *battle_object);
void begin_turn_for_side(BattleObject *battleObj, u32 scratch);
ObjectFlagsResult end_invulnerability(BattleObject *object);

enum {
    NAVI_STATS_BLOCK_SIZE = 0x64,
    /* byte and halfword offsets of stats inside a navi stats block */
    NAVI_STAT_AI_INDEX = 0x29,
    NAVI_STAT_FORM = 0x2C,
    NAVI_STAT_CUR_HP = 0x40,
    NAVI_STAT_MAX_HP = 0x42,
    /* a navi's name ID is its AI index past this base */
    NAVI_NAME_ID_BASE = 0x1A0,
    NAVI_SPRITE_LOAD_FLAGS = 0x80,
    /* animation the navi starts in (an animation index, not a wait state) */
    NAVI_START_ANIM = 3,
    CHIP_HAND_HUD_VALUE = 1,
    NAVI_INIT_CLEARED_OBJECT_FLAG = 0x08000000,
    /* stored in the AI attack vars after init */
    NAVI_INIT_ATTACK_STEP = 8
};

/* Initialize a navi battle object from its side's stats block.
 * Returns the attack step stored in the AI attack vars. */
u32 init_navi_object_from_stats(BattleObject *obj, u32 combat_flags, AIAttackVars *attack_vars) {
    /* Refresh the object's name lookup first (its result is not needed here). */
    battle_getObjectNameID(obj);

    /* Copy this alliance's navi stats block into the working slot. */
    u32 stats_dest = call_GetBattleNaviStatsAddr(obj->Alliance);
    u32 stats_src = (uintptr_t)(&eBattleNaviStats2034A60 + obj->Alliance);
    call_CopyWords_battle_initNaviObjectFromStats(stats_src, stats_dest, NAVI_STATS_BLOCK_SIZE);

    /* AI index comes from the stats and also gives the navi's name ID. */
    AIData *ai_data = obj->AIDataPtr;
    u32 ai_index = call_GetBattleNaviStatsByte_battle_initNaviObjectFromStats(obj->Alliance, NAVI_STAT_AI_INDEX);
    ai_data->AIIndex = ai_index;
    obj->NameID = ai_index + NAVI_NAME_ID_BASE;

    /* The sprite is chosen by the navi's form and AI index. */
    u32 sprite_form = get_alliance_navi_stats_byte(obj, NAVI_STAT_FORM);
    u32 sprite_navi = get_alliance_navi_stats_byte(obj, NAVI_STAT_AI_INDEX);
    call_chip_class_lookup_800FC9E_result sprite_id = call_chip_class_lookup_800FC9E(sprite_navi, sprite_form);
    load_object_sprite_sprite_load(NAVI_SPRITE_LOAD_FLAGS, sprite_id.value, sprite_id.result, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);
    obj->CurAnim = NAVI_START_ANIM;
    obj->CurAnim = NAVI_START_ANIM;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, NAVI_START_ANIM);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    /* Palette and flip. */
    NaviPaletteChoice palette_choice = pick_palette_index_for_navi(obj);
    set_sprite_palette(palette_choice.palette, (ObjectHeader *)obj);
    u32 flipped = read_object_flip(obj).flipped;
    u32 sprite_data = set_sprite_flip_sprite_setFlip(flipped, (uintptr_t)obj).sprite;
    dispatch_popup_for_object((uintptr_t)obj, obj, sprite_data);

    /* Form-specific setup, then the turn-open processing. */
    u32 form_mode = get_alliance_navi_stats_byte(obj, NAVI_STAT_FORM);
    dispatch_mode_dispatchMode_8011268(form_mode, sprite_data, obj);
    reset_object_status(obj);
    open_battle_turn(obj, (uintptr_t)ai_data, combat_flags);
    reset_ai_state(obj);

    /* HP and max HP, both from the stats halfwords. */
    obj->HP = look_up_navi_stat_hword(obj, NAVI_STAT_CUR_HP).value;
    obj->MaxHP = look_up_navi_stat_hword(obj, NAVI_STAT_MAX_HP).value;

    /* Arm position, chip range, collision and weakness setup. */
    call_sub_801E0D0(CHIP_HAND_HUD_VALUE);
    /* the second argument only feeds a result that is not used here */
    refresh_tracked_arm_pos(obj, 0);
    process_chip_range_in_hand(obj->Alliance);
    clear_collision_data(obj);
    clear_object_flags(NAVI_INIT_CLEARED_OBJECT_FLAG, obj);
    apply_navi_element_weakness(obj);

    /* Begin the side's turn. */
    begin_turn_for_side(obj, (uintptr_t)ai_data);
    end_invulnerability(obj);

    attack_vars->StepAndInitFlag = NAVI_INIT_ATTACK_STEP;
    return NAVI_INIT_ATTACK_STEP;
}

/* battle_initNaviObjectFromStats(r5 = battle object) -> r0 = 8; r4, r5 and r7 kept */
Next battle_initNaviObjectFromStats(void) {
    u32 saved_r4 = R4, object = R5, attack_vars = R7;
    R0 = init_navi_object_from_stats(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object;
    R7 = attack_vars;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_countdownAndExitState_802DA78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_struct2035280_byte_1c(u8 value);
/* generated wrapper: battle_setByte203529C_801E0D0 calls its typed function set_struct2035280_byte_1c directly (C values, no guest registers) */
static inline void call_sub_801E0D0_aiAttack_countdownAndExitState_802DA78(u32 value) {
    set_struct2035280_byte_1c((u8)value);
}

ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
/* generated wrapper: ClearAIDataUnk0x48Flag calls its typed function clear_ai_data_flags_ClearAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline void call_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object) {
    clear_ai_data_flags_ClearAIDataUnk0x48Flag(clear_mask, battle_object);
}

ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
/* generated wrapper: ClearAIData_Unk_44_Flag calls its typed function clear_ai_data_flags_ClearAIData_Unk_44_Flag directly (C values, no guest registers) */
static inline void call_ClearAIData_Unk_44_Flag_aiAttack_countdownAndExitState_802DA78(u32 mask,
                                                                                       BattleObject *battle_object) {
    clear_ai_data_flags_ClearAIData_Unk_44_Flag(mask, battle_object);
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline u32 call_object_exitAttackState(BattleObject *battle_object, u32 r7) {
    exit_attack_state_object_exitAttackState(battle_object);
    return r7;
}

enum {
    /* AI flag bits dropped when this attack ends */
    EXIT_CLEARED_AI_DATA_48_FLAGS = 0x6800,
    EXIT_CLEARED_AI_DATA_44_FLAGS = 0x4008600
};

/* Counts down the attack's step timer. When the timer runs out, it clears the
 * attack's flags and leaves the attack state. Returns the address of the attack
 * variables, as handed back by the exit routine once it has run. */
u32 countdown_and_exit_attack(BattleObject *battle_object, AIAttackVars *attack_vars) {
    u32 attack_vars_address = (uintptr_t)attack_vars;
    s32 timer;

    /* First frame of the attack: start the wait and mark the attack as counting down. */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Keep waiting while the decremented step timer is still non-negative. */
    timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer >= 0) {
        return attack_vars_address;
    }

    /* Timer expired: reset the byte at eStruct2035280+0x1C, clear the AI flags, and exit the attack. */
    call_sub_801E0D0_aiAttack_countdownAndExitState_802DA78(0);
    call_ClearAIDataUnk0x48Flag(EXIT_CLEARED_AI_DATA_48_FLAGS, battle_object);
    call_ClearAIData_Unk_44_Flag_aiAttack_countdownAndExitState_802DA78(EXIT_CLEARED_AI_DATA_44_FLAGS, battle_object);
    return call_object_exitAttackState(battle_object, attack_vars_address);
}

Next aiAttack_countdownAndExitState_802DA78(void) {
    R7 = countdown_and_exit_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseHandler_802DAA8 ── */
/*
 * battleObject_dispatchPhaseHandler_802DAA8: Proposed name: battleObject_dispatchPhaseHandler_802DAA8.
 * Dispatches the battle object to the handler for its current state by reading the state byte and calling the
 * matching entry in a four-entry handler table: emerge, flash, init and attack-end.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802DAA8-0802DACC
 * THUMB, bn6f asm03_0.s:17105). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_dispatchPhaseHandler_802DAA8_typed) */
static Next L_battleObject_dispatchPhaseHandler_802DAA8(void) {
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR;
    /* 0802DAA8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802DAAA: ldr r1, off_802DAB8 // =off_802DABC */
    r1 = A_off_802DABC;
    /* 0802DAAC: ldrb r0, [r7] */
    r0 = LD8(r7);
    /* 0802DAAE: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0802DAB0: mov lr, pc */
    lr = 0x802DAB4;
    /* 0802DAB2: bx r1 */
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
        r7 = R7;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x802DAB4, 0)) {
            RET_MISMATCH(0x802DAB4);
        }
    }
    /* 0802DAB4: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_dispatchPhaseHandler_802DAA8_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                                                            u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c,
                                                            u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battleObject_dispatchPhaseHandler_802DAA8);
    LR = return_address;
}

/*
 * battleObject_dispatchPhaseHandler_802DAA8(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> nothing. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchPhaseHandler_802DAA8(void) {
    battleObject_dispatchPhaseHandler_802DAA8_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_objectPanelEmergeStep ── */
/*
 * battle_objectPanelEmergeStep: Per-frame state step that plays an object's one-shot emerge-from-panel setup
 * (white flash, panel reserve, flip, effects, sound) and then counts down a 10-frame timer before advancing the
 * state machine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802DACC-0802DB58 THUMB, bn6f asm03_0.s:17128). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectPanelEmergeStep_typed) */
static Next L_battle_objectPanelEmergeStep(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0802DACC:;
    /* 0802DACC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802DACE: bl sprite_forceWhitePalette */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DAD2 | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x802DAD2);
        SYNC_CHECK(0x802DAD2, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DAD2);
    }
    /* 0802DAD2: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 0802DAD4: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0802DB4A;
    }
    /* 0802DAD6: bne loc_802DB4A */
    /* 0802DAD8: mov r0, #4 */
    r0 = 4;
    /* 0802DADA: bl battle_setFlags */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x802DADE | 1u;
        CALL_LEAF(battle_setFlags, 0x802DADE);
        SYNC_CHECK(0x802DADE, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DADE);
    }
    /* 0802DADE: ldrb r0, [r5,#0x14] */
    r0 = LD8(r5 + 0x14);
    /* 0802DAE0: strb r0, [r5,#0x12] */
    ST8(r5 + 0x12, r0);
    /* 0802DAE2: ldrb r1, [r5,#0x15] */
    r1 = LD8(r5 + 0x15);
    /* 0802DAE4: strb r1, [r5,#0x13] */
    ST8(r5 + 0x13, r1);
    /* 0802DAE6: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DAEA | 1u;
        CALL_LEAF(object_removePanelReserve, 0x802DAEA);
        SYNC_CHECK(0x802DAEA, R4, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x802DAEA);
    }
    /* 0802DAEA: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x802DAEE | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x802DAEE);
        SYNC_CHECK(0x802DAEE, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DAEE);
    }
    /* 0802DAEE: mov r0, #0 */
    r0 = 0;
    /* 0802DAF0: str r0, [r5,#0x3c] */
    ST32(r5 + 0x3C, r0);
    /* 0802DAF2: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DAF6 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x802DAF6);
        SYNC_CHECK(0x802DAF6, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x802DAF6);
    }
    /* 0802DAF6: bl battle_checkEmergeDirectionFlip */
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R7) LR = (u32)0x802DAFA | 1u;
        CALL_LEAF(battle_checkEmergeDirectionFlip, 0x802DAFA);
        SYNC_CHECK(0x802DAFA, R1, R2, R3, R4, R5, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DAFA);
    }
    /* 0802DAFA: strb r0, [r5,#0x17] */
    ST8(r5 + 0x17, r0);
    /* 0802DAFC: bl battleObject_refreshSpriteAndArm_800F2C6 */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DB00 | 1u;
        CALL_LEAF(battleObject_refreshSpriteAndArm_800F2C6, 0x802DB00);
        SYNC_CHECK(0x802DB00, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB00);
    }
    /* 0802DB00: ldrb r0, [r5,#0x14] */
    r0 = LD8(r5 + 0x14);
    /* 0802DB02: ldrb r1, [r5,#0x15] */
    r1 = LD8(r5 + 0x15);
    /* 0802DB04: bl object_reservePanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DB08 | 1u;
        CALL_LEAF(object_reservePanel, 0x802DB08);
        SYNC_CHECK(0x802DB08, R4, R5, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DB08);
    }
    /* 0802DB08: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x802DB0C | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x802DB0C);
        SYNC_CHECK(0x802DB0C, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB0C);
    }
    /* 0802DB0C: ldr r0, dword_802DCB4 // =0x1c41 */
    r0 = 0x1C41;
    /* 0802DB0E: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x802DB12 | 1u;
        CALL_LEAF(object_clearFlag, 0x802DB12);
        SYNC_CHECK(0x802DB12, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB12);
    }
    /* 0802DB12: mov r1, #0x10 */
    r1 = 0x10;
    /* 0802DB14: bl object_clearFlag2 */
    {
        SYNC_SNAP(R0, R3, R4, R5, R7) LR = (u32)0x802DB18 | 1u;
        CALL_LEAF(object_clearFlag2, 0x802DB18);
        SYNC_CHECK(0x802DB18, R0, R3, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DB18);
    }
    /* 0802DB18: mov r0, #2 */
    r0 = 2;
    /* 0802DB1A: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x802DB1E | 1u;
        CALL_LEAF(object_setAnimation, 0x802DB1E);
        SYNC_CHECK(0x802DB1E, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB1E);
    }
    /* 0802DB1E: mov r0, #0x34 */
    r0 = 0x34;
    /* 0802DB20: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 0802DB22: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 0802DB24: mov r4, #3 */
    r4 = 3;
    /* 0802DB26: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x802DB2A | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x802DB2A);
        SYNC_CHECK(0x802DB2A, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x802DB2A);
    }
    /* 0802DB2A: bl spawn_t1_0x0_EffectObject */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DB2E | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x802DB2E);
        SYNC_CHECK(0x802DB2E, R4, R5, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x802DB2E);
    }
    /* 0802DB2E: mov r0, #0 */
    r0 = 0;
    /* 0802DB30: str r0, [r5,#0x4c] */
    ST32(r5 + 0x4C, r0);
    /* 0802DB32: ldr r1, [r5,#0x58] */
    r1 = LD32(r5 + 0x58);
    /* 0802DB34: str r0, [r1,#0x68] */
    ST32(r1 + 0x68, r0);
    /* 0802DB36: ldr r1, [r5,#0x58] */
    r1 = LD32(r5 + 0x58);
    /* 0802DB38: mov r0, #0 */
    r0 = 0;
    /* 0802DB3A: str r0, [r1,#0x5c] */
    ST32(r1 + 0x5C, r0);
    /* 0802DB3C: mov r0, #0x6c */
    r0 = 0x6C;
    /* 0802DB3E: bl PlaySoundEffect */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x802DB42 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x802DB42);
        SYNC_CHECK(0x802DB42, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB42);
    }
    /* 0802DB42: mov r0, #0xa */
    r0 = 0xA;
    /* 0802DB44: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DB46: mov r0, #4 */
    r0 = 4;
    /* 0802DB48: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
L_0802DB4A:;
    /* 0802DB4A: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 0802DB4C: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 0802DB4E: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DB50: bgt locret_802DB56 */
    if (COND_GT) {
        goto L_0802DB56;
    }
    /* 0802DB52: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 0802DB54: strh r0, [r7] */
    ST16(r7, r0);
L_0802DB56:;
    /* 0802DB56: pop {pc} */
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
static u32 battle_objectPanelEmergeStep_typed(u32 battle_object, u32 state_work_struct) {
    R5 = battle_object;
    R7 = state_work_struct;
    u32 return_address = LR;
    run(L_battle_objectPanelEmergeStep);
    LR = return_address;
    return R0;
}

/*
 * battle_objectPanelEmergeStep(r5 = battle_object, r7 = state_work_struct) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_objectPanelEmergeStep(void) {
    R0 = battle_objectPanelEmergeStep_typed(R5, R7);
    return DONE;
}

/* ── object_flashWhiteDelay ── */
/*
 * object_flashWhiteDelay: One-shot state handler: flashes the battle object white, plays animation 4 for 4
 * frames, then advances the object to state 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802DB58-0802DB80 THUMB, bn6f asm03_0.s:17193). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_flashWhiteDelay_typed) */
static Next L_object_flashWhiteDelay(void) {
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
L_0802DB58:;
    /* 0802DB58: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0802DB5A: bl sprite_forceWhitePalette */
    {
        SYNC_SNAP(R7) LR = (u32)0x802DB5E | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x802DB5E);
        SYNC_CHECK(0x802DB5E, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DB5E);
    }
    /* 0802DB5E: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 0802DB60: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0802DB72;
    }
    /* 0802DB62: bne loc_802DB72 */
    /* 0802DB64: mov r0, #4 */
    r0 = 4;
    /* 0802DB66: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x802DB6A | 1u;
        CALL_LEAF(object_setAnimation, 0x802DB6A);
        SYNC_CHECK(0x802DB6A, R7);
        lr = LR;
        RET_ASSERT(0x802DB6A);
    }
    /* 0802DB6A: mov r0, #4 */
    r0 = 4;
    /* 0802DB6C: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DB6E: mov r0, #4 */
    r0 = 4;
    /* 0802DB70: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
L_0802DB72:;
    /* 0802DB72: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 0802DB74: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 0802DB76: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 0802DB78: bgt locret_802DB7E */
    if (COND_GT) {
        goto L_0802DB7E;
    }
    /* 0802DB7A: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 0802DB7C: strh r0, [r7] */
    ST16(r7, r0);
L_0802DB7E:;
    /* 0802DB7E: pop {pc} */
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
static u32 object_flashWhiteDelay_typed(u32 a5, u32 battle_object_struct) {
    R5 = a5;
    R7 = battle_object_struct;
    u32 return_address = LR;
    run(L_object_flashWhiteDelay);
    LR = return_address;
    return R0;
}

/*
 * object_flashWhiteDelay(r5 = a5, r7 = battle_object_struct) -> r0. The other results its contract lists (nz c
 * v r1 r2 r3 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next object_flashWhiteDelay(void) {
    R0 = object_flashWhiteDelay_typed(R5, R7);
    return DONE;
}

/* ── battleObject_initNaviFromStats_802DB80 ── */
/*
 * battleObject_initNaviFromStats_802DB80: Proposed name: battleObject_initNaviFromStats_802DB80. Initializes a
 * navi battle object from its navi stats: copies the stats block into a per-navi table, loads the sprite and
 * palette, sets position and element data, clears status and timers, and sets the object's state byte to 12.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802DB80-0802DC66 THUMB, bn6f asm03_0.s:17219). Contract: inputs r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c
 * v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_initNaviFromStats_802DB80_typed) */
static Next L_battleObject_initNaviFromStats_802DB80(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0802DB80:;
    /* 0802DB80: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0802DB82: bl battle_getObjectNameID_8011020 */
    {
        LR = (u32)0x802DB86 | 1u;
        CALL_LEAF(battle_getObjectNameID_8011020, 0x802DB86);
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        RET_ASSERT(0x802DB86);
    }
    /* 0802DB86: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DB88: bl GetBattleNaviStatsAddr // (alliance: bool) -> * NaviStats */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DB8C | 1u;
        CALL_LEAF(GetBattleNaviStatsAddr, 0x802DB8C);
        SYNC_CHECK(0x802DB8C, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DB8C);
    }
    /* 0802DB8C: mov r1, r0 */
    r1 = r0;
    /* 0802DB8E: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DB90: mov r2, #0x64 */
    r2 = 0x64;
    /* 0802DB92: mul r2, r0 */
    r2 = r2 * r0;
    /* 0802DB94: ldr r0, off_802DCC4 // =eBattleNaviStats2034A60 */
    r0 = A_eBattleNaviStats2034A60;
    /* 0802DB96: add r0, r0, r2 */
    r0 = ADDS(r0, r2);
    /* 0802DB98: mov r2, #0x64 */
    r2 = 0x64;
    /* 0802DB9A: bl CopyWords // (src: *const u32, mut_dest: *mut u32, size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DB9E | 1u;
        CALL_LEAF(CopyWords, 0x802DB9E);
        SYNC_CHECK(0x802DB9E, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DB9E);
    }
    /* 0802DB9E: ldr r4, [r5,#0x58] */
    r4 = LD32(r5 + 0x58);
    /* 0802DBA0: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DBA2: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802DBA4: bl GetBattleNaviStatsByte */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBA8 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte, 0x802DBA8);
        SYNC_CHECK(0x802DBA8, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DBA8);
    }
    /* 0802DBA8: strb r0, [r4,#1] */
    ST8(r4 + 1, r0);
    /* 0802DBAA: add r0, #0xff */
    r0 = r0 + 0xFF;
    /* 0802DBAC: add r0, #0xa1 */
    r0 = r0 + 0xA1;
    /* 0802DBAE: strh r0, [r5,#0x28] */
    ST16(r5 + 0x28, r0);
    /* 0802DBB0: mov r1, #0x2c */
    r1 = 0x2C;
    /* 0802DBB2: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBB6 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802DBB6);
        SYNC_CHECK(0x802DBB6, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DBB6);
    }
    /* 0802DBB6: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0802DBB8: mov r1, #0x29 */
    r1 = 0x29;
    /* 0802DBBA: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBBE | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802DBBE);
        SYNC_CHECK(0x802DBBE, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DBBE);
    }
    /* 0802DBBE: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 0802DBC0: bl chip_class_lookup_800FC9E */
    {
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBC4 | 1u;
        CALL_LEAF(chip_class_lookup_800FC9E, 0x802DBC4);
        SYNC_CHECK(0x802DBC4, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBC4);
    }
    /* 0802DBC4: mov r0, #0x80 */
    r0 = 0x80;
    /* 0802DBC6: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x802DBCA | 1u;
        CALL_LEAF(sprite_load, 0x802DBCA);
        SYNC_CHECK(0x802DBCA, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DBCA);
    }
    /* 0802DBCA: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBCE | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x802DBCE);
        SYNC_CHECK(0x802DBCE, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBCE);
    }
    /* 0802DBCE: bl sprite_hasShadow */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBD2 | 1u;
        CALL_LEAF(sprite_hasShadow, 0x802DBD2);
        SYNC_CHECK(0x802DBD2, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DBD2);
    }
    /* 0802DBD2: mov r0, #3 */
    r0 = 3;
    /* 0802DBD4: strb r0, [r5,#0x10] */
    ST8(r5 + 0x10, r0);
    /* 0802DBD6: strb r0, [r5,#0x10] */
    ST8(r5 + 0x10, r0);
    /* 0802DBD8: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x802DBDC | 1u;
        CALL_LEAF(sprite_setAnimation, 0x802DBDC);
        SYNC_CHECK(0x802DBDC, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DBDC);
    }
    /* 0802DBDC: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBE0 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x802DBE0);
        SYNC_CHECK(0x802DBE0, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBE0);
    }
    /* 0802DBE0: bl battle_pickPaletteIndexForNavi_801002C */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBE4 | 1u;
        CALL_LEAF(battle_pickPaletteIndexForNavi_801002C, 0x802DBE4);
        SYNC_CHECK(0x802DBE4, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBE4);
    }
    /* 0802DBE4: bl sprite_setPalette // (int pallete) -> void */
    {
        SYNC_SNAP(R0, R1, R2, R4, R5, R7) LR = (u32)0x802DBE8 | 1u;
        CALL_LEAF(sprite_setPalette, 0x802DBE8);
        SYNC_CHECK(0x802DBE8, R0, R1, R2, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DBE8);
    }
    /* 0802DBE8: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBEC | 1u;
        CALL_LEAF(object_getFlip, 0x802DBEC);
        SYNC_CHECK(0x802DBEC, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DBEC);
    }
    /* 0802DBEC: bl sprite_setFlip */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DBF0 | 1u;
        CALL_LEAF(sprite_setFlip, 0x802DBF0);
        SYNC_CHECK(0x802DBF0, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DBF0);
    }
    /* 0802DBF0: bl battle_objectNameIdToPopupHandler_8010DD0 */
    {
        LR = (u32)0x802DBF4 | 1u;
        CALL_LEAF(battle_objectNameIdToPopupHandler_8010DD0, 0x802DBF4);
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        RET_ASSERT(0x802DBF4);
    }
    /* 0802DBF4: mov r1, #0x2c */
    r1 = 0x2C;
    /* 0802DBF6: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DBFA | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x802DBFA);
        SYNC_CHECK(0x802DBFA, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x802DBFA);
    }
    /* 0802DBFA: mov r2, #0 */
    r2 = 0;
    /* 0802DBFC: bl dispatchMode_8011268 */
    {
        LR = (u32)0x802DC00 | 1u;
        CALL_LEAF(dispatchMode_8011268, 0x802DC00);
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC00);
    }
    /* 0802DC00: bl battle_clearObjectStatusFlagsAndTimers_801A264 */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC04 | 1u;
        CALL_LEAF(battle_clearObjectStatusFlagsAndTimers_801A264, 0x802DC04);
        SYNC_CHECK(0x802DC04, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC04);
    }
    /* 0802DC04: bl battle_beginTurnOpenProcess_80144C0 */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        LR = (u32)0x802DC08 | 1u;
        CALL_DIRECT(battle_beginTurnOpenProcess_80144C0);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x802DC08, 0)) {
            RET_MISMATCH(0x802DC08);
        }
    }
    /* 0802DC08: bl ai_resetAIState */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC0C | 1u;
        CALL_LEAF(ai_resetAIState, 0x802DC0C);
        SYNC_CHECK(0x802DC0C, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC0C);
    }
    /* 0802DC0C: mov r1, #0x40 */
    r1 = 0x40;
    /* 0802DC0E: bl GetBattleNaviStatsHword_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DC12 | 1u;
        CALL_LEAF(GetBattleNaviStatsHword_AllianceFromBattleObject, 0x802DC12);
        SYNC_CHECK(0x802DC12, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x802DC12);
    }
    /* 0802DC12: strh r0, [r5,#0x24] */
    ST16(r5 + 0x24, r0);
    /* 0802DC14: mov r1, #0x42 */
    r1 = 0x42;
    /* 0802DC16: bl GetBattleNaviStatsHword_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x802DC1A | 1u;
        CALL_LEAF(GetBattleNaviStatsHword_AllianceFromBattleObject, 0x802DC1A);
        SYNC_CHECK(0x802DC1A, R2, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC1A);
    }
    /* 0802DC1A: strh r0, [r5,#0x26] */
    ST16(r5 + 0x26, r0);
    /* 0802DC1C: mov r0, #1 */
    r0 = 1;
    /* 0802DC1E: bl battle_setByte203529C_801E0D0 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x802DC22 | 1u;
        CALL_LEAF(battle_setByte203529C_801E0D0, 0x802DC22);
        SYNC_CHECK(0x802DC22, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DC22);
    }
    /* 0802DC22: bl battleRefreshTrackedObjectArmPos_801DBD4 */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC26 | 1u;
        CALL_LEAF(battleRefreshTrackedObjectArmPos_801DBD4, 0x802DC26);
        SYNC_CHECK(0x802DC26, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC26);
    }
    /* 0802DC26: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DC28: bl battle_processChipRangeInHand */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC2C | 1u;
        CALL_LEAF(battle_processChipRangeInHand, 0x802DC2C);
        SYNC_CHECK(0x802DC2C, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC2C);
    }
    /* 0802DC2C: bl battle_clearCollisionData */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC30 | 1u;
        CALL_LEAF(battle_clearCollisionData, 0x802DC30);
        SYNC_CHECK(0x802DC30, R4, R5, R7);
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x802DC30);
    }
    /* 0802DC30: bl battle_setObjectInvisible */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC34 | 1u;
        CALL_LEAF(battle_setObjectInvisible, 0x802DC34);
        SYNC_CHECK(0x802DC34, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DC34);
    }
    /* 0802DC34: ldrb r0, [r5,#0x14] */
    r0 = LD8(r5 + 0x14);
    /* 0802DC36: ldrb r1, [r5,#0x15] */
    r1 = LD8(r5 + 0x15);
    /* 0802DC38: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC3C | 1u;
        CALL_LEAF(object_removePanelReserve, 0x802DC3C);
        SYNC_CHECK(0x802DC3C, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC3C);
    }
    /* 0802DC3C: ldr r0, off_802DCA4 // =0x8000000 */
    r0 = 0x8000000;
    /* 0802DC3E: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC42 | 1u;
        CALL_LEAF(object_clearFlag, 0x802DC42);
        SYNC_CHECK(0x802DC42, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC42);
    }
    /* 0802DC42: bl battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC46 | 1u;
        CALL_LEAF(battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C, 0x802DC46);
        SYNC_CHECK(0x802DC46, R4, R5, R7);
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC46);
    }
    /* 0802DC46: bl battle_beginTurnForSide */
    {
        LR = (u32)0x802DC4A | 1u;
        CALL_LEAF(battle_beginTurnForSide, 0x802DC4A);
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC4A);
    }
    /* 0802DC4A: bl object_clearInvulnerableTime */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC4E | 1u;
        CALL_LEAF(object_clearInvulnerableTime, 0x802DC4E);
        SYNC_CHECK(0x802DC4E, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x802DC4E);
    }
    /* 0802DC4E: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0802DC50: bl battle_networkInvert */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC54 | 1u;
        CALL_LEAF(battle_networkInvert, 0x802DC54);
        SYNC_CHECK(0x802DC54, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x802DC54);
    }
    /* 0802DC54: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0802DC60;
    }
    /* 0802DC56: beq loc_802DC60 */
    /* 0802DC58: mov r0, #0 */
    r0 = 0;
    /* 0802DC5A: mov r1, #0 */
    r1 = 0;
    /* 0802DC5C: bl battle_statusListClaimSlot_801DC7C */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x802DC60 | 1u;
        CALL_LEAF(battle_statusListClaimSlot_801DC7C, 0x802DC60);
        SYNC_CHECK(0x802DC60, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x802DC60);
    }
L_0802DC60:;
    /* 0802DC60: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 0802DC62: strh r0, [r7] */
    ST16(r7, r0);
    /* 0802DC64: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_initNaviFromStats_802DB80_typed(u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battleObject_initNaviFromStats_802DB80);
    LR = return_address;
    return R0;
}

/*
 * battleObject_initNaviFromStats_802DB80(r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) ->
 * r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_initNaviFromStats_802DB80(void) {
    R0 = battleObject_initNaviFromStats_802DB80_typed(R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}
