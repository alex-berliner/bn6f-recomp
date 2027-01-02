/*
 * battle/enemies/heatman_ai.c
 * The AI of HeatMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchAttackScriptStep_80F2B48 ── */
/* Attack script ids are byte offsets into the handler table. */
enum { SCRIPT_SELECT_TURN_PHASE_ATTACK = 0, SCRIPT_INIT_ATTACK_SELECTION = 4 };

/* AI data layout as this function uses it: the attack selection state inside it. */
typedef struct {
    u8 pad_00[0x80];
    AIState State;
} AttackScriptAIData;

AIState *choose_turn_phase_attack(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars,
                                  u32 incoming_difficulty);
AIAttackVars *init_attack_selection_typed(BattleObject *battle_object, AIState *ai_state, AIAttackVars *attack_vars);

/* Runs the attack script step for the battle object's current script id. */
static void dispatch_attack_script_step(BattleObject *battleObject, u32 difficulty) {
    AIData *aiData = battleObject->AIDataPtr;
    AIState *aiState = &((AttackScriptAIData *)aiData)->State;
    AIAttackVars *attackVars = (AIAttackVars *)aiData->AttackVars;

    switch (aiState->ScriptId) {
    case SCRIPT_SELECT_TURN_PHASE_ATTACK:
        choose_turn_phase_attack(battleObject, aiState, attackVars, difficulty);
        break;
    case SCRIPT_INIT_ATTACK_SELECTION:
        init_attack_selection_typed(battleObject, aiState, attackVars);
        break;
    default:
        break; /* past the end of the two-entry table: out of domain */
    }
}

/* ai_dispatchAttackScriptStep_80F2B48(r5 = battle object, r2 = difficulty for the turn phase script) */
Next ai_dispatchAttackScriptStep_80F2B48(void) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    u32 savedLr = LR;
    dispatch_attack_script_step(G(BattleObject, R5), R2);
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLr;
    RETURN_TO_CALLER();
}

/* ── ai_selectTurnPhaseAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_flag_adjusted_duration(BattleObject *object);
/* generated wrapper: ai_getAttackDurationFrames_80F2CE4 calls its typed function get_flag_adjusted_duration directly (C values, no guest registers) */
static inline u32 call_ai_getAttackDurationFrames_80F2CE4(BattleObject *object) {
    return get_flag_adjusted_duration(object);
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_ai_selectTurnPhaseAttack(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

u32 get_attack_duration_battle_getAttackDuration(BattleObject *object, u32 *object_after);
/* generated wrapper: battle_getAttackDuration calls its typed function get_attack_duration_battle_getAttackDuration directly (C values, no guest registers) */
static inline u32 call_battle_getAttackDuration(BattleObject *object) {
    u32 object_after;
    u32 result = get_attack_duration_battle_getAttackDuration(object, &object_after);
    return result;
}

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_attack_damage_sub_80F2DDC(u32 level, BattleObject *battle_object);
PositiveRngResult step_positive_rng(void);
FindPlayerResult find_player_actor(u32 alliance);
void start_attack4(u32 action, u32 object);

enum {
    TURNS_BEFORE_CHARGED_ATTACK = 3,
    TURN_ROLL_MASK = 0xF,
    TURN_ADVANCE_ROLL_LIMIT = 12, /* rolls below this advance the turn counter */
    BASIC_ATTACK_ACTION = 9,
    CHARGED_ATTACK_ACTION = 0xA,
    CHARGED_ATTACK_DAMAGE_LEVEL = 0,
};

/* ai_selectTurnPhaseAttack (080F2B6C-080F2BEE): chooses this turn phase's attack.
 * Turn counter < 3: maybe advance the turn counter, then aim at the player.
 * Turn counter >= 3: set up the charged attack, then flip the attack counter. */

/* What a phase leaves for the caller; the flags are those of comparing cmp_lhs with cmp_rhs. */

/* Turn counter >= 3: record the attack counter and difficulty, set up the attack,
 * then flip the attack counter. Tier 0, or a non-zero flipped counter, goes to the wait script. */
static AIState *phase_set_up_attack(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars,
                                    u32 incoming_difficulty) {
    AIState *result;
    AiTierResult tier;
    u32 flipped;

    attack_vars->AttackBoost2 = ai_state->AttackCounter;
    tier = get_ai_difficulty_tier(battle_obj, incoming_difficulty);
    attack_vars->AttackVariant = tier.tier;
    attack_vars->HitElementFlags = 1;

    store_attack_damage_sub_80F2DDC(CHARGED_ATTACK_DAMAGE_LEVEL, battle_obj);
    attack_vars->AttackDuration = call_ai_getAttackDurationFrames_80F2CE4(battle_obj);
    attack_vars->PanelChooseCallback = A_object_checkTargetColumnPanels + 1;
    attack_vars->ScratchVarWord = (uintptr_t)battle_obj->ExtraVars;
    call_object_setAttack0_ai_selectTurnPhaseAttack(CHARGED_ATTACK_ACTION, battle_obj);

    /* starting the charged attack leaves a zero attack slot value as the incoming difficulty */
    tier = get_ai_difficulty_tier(battle_obj, 0);
    result = ai_state;

    if (tier.tier == 0) {
        ai_state->ScriptId = AI_SCRIPT_WAIT;
        return result;
    }

    flipped = ai_state->AttackCounter ^ 1;
    ai_state->AttackCounter = flipped;
    if (flipped == 0) {
        /* Counter flipped to zero: reset the turn counter and end the phase */
        ai_state->TurnCounter = 0;
        return result;
    }

    ai_state->ScriptId = AI_SCRIPT_WAIT;
    return result;
}

/* Turn counter < 3: roll the turn counter forward sometimes, then aim at the player. */
static AIState *phase_roll_and_aim(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars) {
    AIState *result;
    PositiveRngResult rng;
    FindPlayerResult player;

    rng = step_positive_rng();
    if ((rng.value & TURN_ROLL_MASK) < TURN_ADVANCE_ROLL_LIMIT) {
        ai_state->TurnCounter++;
    }

    attack_vars->PanelChooseCallback = A_battle_pickRandomPanelPreferOtherRows_80F36A2 + 1;
    attack_vars->AttackDuration = call_battle_getAttackDuration(battle_obj);

    player = find_player_actor(battle_obj->Alliance ^ 1);
    attack_vars->TargetObjectPtr = player.actor;

    start_attack4(BASIC_ATTACK_ACTION, (uintptr_t)battle_obj);

    result = ai_state;
    return result;
}

AIState *choose_turn_phase_attack(BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars,
                                  u32 incoming_difficulty) {
    if (ai_state->TurnCounter < TURNS_BEFORE_CHARGED_ATTACK) {
        return phase_roll_and_aim(battle_obj, ai_state, attack_vars);
    }
    return phase_set_up_attack(battle_obj, ai_state, attack_vars, incoming_difficulty);
}

Next ai_selectTurnPhaseAttack(void) {
    AIState *res = choose_turn_phase_attack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R2);
    R6 = (uintptr_t)res;
    RETURN_TO_CALLER();
}

/* ── ai_initAttackSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_hp_sprite_variant(u32 variant, BattleObject *object_addr);
/* generated wrapper: battle_getHpSpriteVariant calls its typed function get_hp_sprite_variant directly (C values, no guest registers) */
static inline u32 call_battle_getHpSpriteVariant(u32 variant, BattleObject *object_addr) {
    return get_hp_sprite_variant(variant, object_addr);
}

u32 lookup_object_table_value(BattleObject *object);
/* generated wrapper: ai_readAltDifficultyTierByte_80F2D50 calls its typed function lookup_object_table_value directly (C values, no guest registers) */
static inline u32 call_ai_readAltDifficultyTierByte_80F2D50(BattleObject *object) {
    return lookup_object_table_value(object);
}

u32 get_flag_adjusted_value(BattleObject *battle_object);
/* generated wrapper: ai_getDifficultyValueWithBonus_80F2D08 calls its typed function get_flag_adjusted_value directly (C values, no guest registers) */
static inline u32 call_ai_getDifficultyValueWithBonus_80F2D08(BattleObject *battle_object) {
    return get_flag_adjusted_value(battle_object);
}

u32 lookup_value_by_hp(u32 index, BattleObject *object_addr);
/* generated wrapper: ai_lookupByteByLowHp_80F2D88 calls its typed function lookup_value_by_hp directly (C values, no guest registers) */
static inline u32 call_sub_80F2D88(u32 index, BattleObject *object_addr) {
    return lookup_value_by_hp(index, object_addr);
}

u32 lookup_object_table_value_sub_80F2DAC(BattleObject *object);
/* generated wrapper: ai_getDifficultyTierByte30_80F2DAC calls its typed function lookup_object_table_value_sub_80F2DAC directly (C values, no guest registers) */
static inline u32 call_sub_80F2DAC(BattleObject *object) {
    return lookup_object_table_value_sub_80F2DAC(object);
}

u32 get_object_duration(BattleObject *object);
/* generated wrapper: ai_lookupTierCycleWithFlagBonus_80F2D2C calls its typed function get_object_duration directly (C values, no guest registers) */
static inline u32 call_sub_80F2D2C(BattleObject *object) {
    return get_object_duration(object);
}

PositiveRngResult step_positive_rng(void);
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
AIAttackVars *store_attack_damage_sub_80F2DDC(u32 level, BattleObject *battle_object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    ATTACK_ROLL_MASK_ai_initAttackSelection = 0xF, /* the roll is one of 16 values */
    FIRST_ATTACK_ROLL_LIMIT = 6,                   /* rolls below this pick the first attack */
    FIRST_ATTACK = 0xB,
    PANEL_ATTACK = 0xC,            /* the attack that chooses a panel */
    FIRST_ATTACK_DAMAGE_LEVEL = 1, /* row of the damage tables for each attack */
    PANEL_ATTACK_DAMAGE_LEVEL = 2
};

/* Finds the opponent for an AI object: the player actor on the other alliance. */
static BattleObject *find_opponent(BattleObject *battle_object) {
    return find_player_actor(battle_object->Alliance ^ 1).actor;
}

/* Sets up the AI's attack selection for this turn.
 * The RNG roll picks one of two attack setups; the second also gets a panel-choose callback.
 * Returns what the damage table load returned. */
AIAttackVars *init_attack_selection_typed(BattleObject *battle_object, AIState *ai_state, AIAttackVars *attack_vars) {
    PositiveRngResult rng = step_positive_rng();
    u32 roll = rng.value & ATTACK_ROLL_MASK_ai_initAttackSelection;
    AIAttackVars *damage_vars;

    if (roll < FIRST_ATTACK_ROLL_LIMIT) {
        /* The tier lookup is given the shifted old seed that the RNG step leaves behind. */
        u32 tier = get_ai_difficulty_tier(battle_object, rng.seed_shl1).tier;
        attack_vars->AttackVariant = tier;
        attack_vars->AttackBoost2 = call_battle_getHpSpriteVariant(tier, battle_object);
        attack_vars->TimerOrCycles = call_ai_readAltDifficultyTierByte_80F2D50(battle_object);
        attack_vars->HitElementFlags = 1;
        damage_vars = store_attack_damage_sub_80F2DDC(FIRST_ATTACK_DAMAGE_LEVEL, battle_object);
        attack_vars->AttackDuration = call_ai_getDifficultyValueWithBonus_80F2D08(battle_object);

        attack_vars->TargetObjectPtr = find_opponent(battle_object);
        set_attack_zero(FIRST_ATTACK, battle_object);
    } else {
        u32 tier = get_ai_difficulty_tier(battle_object, rng.seed_shl1).tier;
        attack_vars->AttackVariant = tier;
        attack_vars->AttackBoost2 = call_sub_80F2D88(tier, battle_object);
        attack_vars->TimerOrCycles = call_sub_80F2DAC(battle_object);
        attack_vars->HitElementFlags = 1;
        damage_vars = store_attack_damage_sub_80F2DDC(PANEL_ATTACK_DAMAGE_LEVEL, battle_object);
        attack_vars->AttackDuration = call_sub_80F2D2C(battle_object);
        attack_vars->PanelChooseCallback = A_object_pickFilteredPanel + 1;

        attack_vars->TargetObjectPtr = find_opponent(battle_object);
        /* The scratch variable holds the address of the object's extra word. */
        attack_vars->ScratchVarWord = (uintptr_t)&battle_object->ExtraWord6c;
        set_attack_zero(PANEL_ATTACK, battle_object);
    }

    /* Both paths finish by resetting the AI state. */
    ai_state->TurnCounter = 0;
    ai_state->ScriptId = 0;
    return damage_vars;
}

/* ai_initAttackSelection: 080F2BEE-080F2C82 THUMB inputs: r5 r6 r7 r10 lr. c and v come from the last
 * callee. */
Next ai_initAttackSelection(void) {
    AIAttackVars *damage_vars = init_attack_selection_typed(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_endRelatedObject2Anim_80F2C82 ── */
EndAnimFlags end_object_current_anim(BattleObject *object, bool carry, bool overflow);
DisablerResult reset_collision_and_copy_disabler_with_collision_addr(BattleObject *battle_object, u32 *collision_addr);

/* Cleanup for an attack object: end the current animation of its second related
 * object, if it has one, then run the shared collision and status cleanup.
 *
 * The original branches into the body of battleObject_initCollisionAndStatusSlot_80F2C90,
 * just past its opening push, so calling that function's work is equivalent.
 * collision_addr is set from the last reset_collision_and_copy_disabler call; it stays as it is when there is none. */
static DisablerResult end_related_anim_and_clean_up(BattleObject *object, bool carry, bool overflow,
                                                    u32 *collision_addr) {
    BattleObject *related = object->RelatedObject2Ptr;

    if (related != NULL) {
        end_object_current_anim(related, carry, overflow);
    }
    return reset_collision_and_copy_disabler_with_collision_addr(object, collision_addr);
}

/* battleObject_endRelatedObject2Anim_80F2C82(r5 = battle object) */
Next battleObject_endRelatedObject2Anim_80F2C82(void) {
    u32 saved_r5 = R5;
    DisablerResult result = end_related_anim_and_clean_up(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG(), &R3);
    R5 = saved_r5;
    R1 = result.high_half;
    RETURN_TO_CALLER();
}

/* ── battleObject_initCollisionAndStatusSlot_80F2C90 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    INIT_CLEARED_OBJECT_FLAG = 0x40, /* ObjectFlags1 bit dropped on setup */
    INIT_SELF_TABLE_ARG = 0x10,      /* picks the object's own collision type entry */
    INIT_TARGET_TABLE_ARG = 2,       /* picks the target collision type entry */
    INIT_HIT_MODIFIER_BASE_battleObject_initCollisionAndStatusSlot_80F2C90 = 3
};

/* Shared body of battleObject_initCollisionAndStatusSlot_80F2C90 / loc_80F2C92: clear an object flag, claim the
 * status slot, refresh the collision data, set the collision region, then copy the object's damage/stamina
 * disabler into its collision data. */

/* collision_addr is set from the last update_collision_data call. */
DisablerResult reset_collision_and_copy_disabler_with_collision_addr(BattleObject *battle_object, u32 *collision_addr) {
    DisablerResult result;
    u32 disabler;

    clear_object_flags(INIT_CLEARED_OBJECT_FLAG, battle_object);
    claim_status_slot(0, 0, battle_object);
    *collision_addr =
        refresh_collision_data(battle_object, INIT_HIT_MODIFIER_BASE_battleObject_initCollisionAndStatusSlot_80F2C90,
                               INIT_SELF_TABLE_ARG, INIT_TARGET_TABLE_ARG)
            .self_damage.collision_addr;
    set_collision_region_object_setCollisionRegion(battle_object, 1); /* collision region 1 */

    disabler = battle_object->DamageAndStaminaDamageCounterDisabler;
    result.collision_data = battle_object->CollisionDataPtr;

    /* Self damage gets the low halfword, the stamina damage counter disabler its low byte. */
    result.collision_data->SelfDamage = disabler & 0xFFFF;
    result.collision_data->StaminaDamageCounterDisabler = disabler & 0xFF;

    result.low_half = disabler & 0xFFFF;
    result.high_half = disabler >> 16;
    return result;
}

/* The same for callers that do not need collision_addr. */
DisablerResult reset_collision_and_copy_disabler(BattleObject *battle_object) {
    u32 collision_addr = 0;
    return reset_collision_and_copy_disabler_with_collision_addr(battle_object, &collision_addr);
}

/* Entry at battleObject_initCollisionAndStatusSlot_80F2C90: the original's push {lr} / pop {pc} pair
 * is not reproduced, so the return goes through LR. */
Next battleObject_initCollisionAndStatusSlot_80F2C90(void) {
    DisablerResult result = reset_collision_and_copy_disabler_with_collision_addr(G(BattleObject, R5), &R3);
    R1 = result.high_half;
    /* C (bit 15 of the disabler) and V (left by the collision-data call) have no
     * adapter macro here, so they are not set by this adapter. */
    RETURN_TO_CALLER();
}

/* Entry at loc_80F2C92: the caller already pushed lr, so this adapter pops that frame. */
Next loc_80F2C92(void) {
    DisablerResult result = reset_collision_and_copy_disabler_with_collision_addr(G(BattleObject, R5), &R3);
    R0 = result.low_half;
    R1 = result.high_half;
    R2 = (u32)(uintptr_t)result.collision_data;
    /* Same flag note as battleObject_initCollisionAndStatusSlot_80F2C90 above. */
    SET_FLAGS_NZ(result.high_half);
    RETURN_POP_FRAME(0);
}

/* ── battle_getAttackDuration ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
u32 object_read_flags(BattleObject *object);

enum {
    /* Object flags that lengthen the attack. */
    ATTACK_EXTENDING_FLAGS = 0xA000,
    /* Extra duration added when one of those flags is set. */
    ATTACK_EXTENSION = 60
};

/* The ROM table dword_80F2CE0 has one byte for each enemy AI difficulty tier, lowest first:
 * 40, 30, 24, 20. An AI version above the last tier reads the bytes after it. */

/* How long the attack of the object lasts: a base value for the enemy AI
 * difficulty tier, plus an extension if the object has one of the extending
 * flags. The object is passed back unchanged through object_after. */
u32 get_attack_duration_battle_getAttackDuration(BattleObject *object, u32 *object_after) {
    u32 duration = read_ai_tier_byte(dword_80F2CE0, object);

    if (object_read_flags(object) & ATTACK_EXTENDING_FLAGS) {
        duration += ATTACK_EXTENSION;
    }

    *object_after = (uintptr_t)object;
    return duration;
}

/* battle_getAttackDuration(r5 = battle object) -> r0 = duration */
Next battle_getAttackDuration(void) {
    u32 object_after;
    R0 = get_attack_duration_battle_getAttackDuration(G(BattleObject, R5), &object_after);
    R5 = object_after;
    RETURN_TO_CALLER();
}

/* ── ai_getAttackDurationFrames_80F2CE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F2CE4(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80F2CE4(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Object flag bits that lengthen the duration (either one is enough) */
#define EXTEND_DURATION_FLAGS 0xA000

/* Extra frames granted when one of those flags is set (one second) */
#define EXTRA_DURATION_FRAMES 0x3C

/* Duration in frames for the object: the value the difficulty tier lookup
 * selects from the 4-byte table at dword_80F2D04, plus one second for flagged objects. */
u32 get_flag_adjusted_duration(BattleObject *object) {
    u32 duration = call_sub_800FE28_sub_80F2CE4(dword_80F2D04, object);

    if (call_object_getFlag_sub_80F2CE4(object) & EXTEND_DURATION_FLAGS) {
        duration += EXTRA_DURATION_FRAMES;
    }

    return duration;
}

/* ai_getAttackDurationFrames_80F2CE4(r5 = battle object) -> r0 = duration in frames */
Next ai_getAttackDurationFrames_80F2CE4(void) {
    R0 = get_flag_adjusted_duration(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getDifficultyValueWithBonus_80F2D08 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80F2D08(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Object flag bits (mask 0xA000) that lengthen the value below. */
#define SUB_80F2D08_BONUS_FLAGS 0xA000
#define SUB_80F2D08_BONUS       0x3C

/* The ROM table dword_80F2D28 has one byte for each enemy AI difficulty tier, lowest first:
 * 40, 30, 24, 20. An AI version above the last tier reads the bytes after it. */

/* Pick this object's value for its AI difficulty tier, adding 60 if the
 * object has either of the bonus flags set. */
u32 get_flag_adjusted_value(BattleObject *battle_object) {
    u32 difficulty_value = read_ai_tier_byte(dword_80F2D28, battle_object);

    if (call_object_getFlag_sub_80F2D08(battle_object) & SUB_80F2D08_BONUS_FLAGS) {
        difficulty_value += SUB_80F2D08_BONUS;
    }

    return difficulty_value;
}

/* ai_getDifficultyValueWithBonus_80F2D08(r5 = battle object) -> r0 */
Next ai_getDifficultyValueWithBonus_80F2D08(void) {
    R0 = get_flag_adjusted_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_lookupTierCycleWithFlagBonus_80F2D2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* tier_value: the table byte ai_getTableByteByDifficultyTier_800FE28 looked up; scratch: the second result, clobbered by the callee and unused here */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F2D2C(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_read_object_flags_raw(BattleObject *object) {
    return object_read_flags(object);
}

/* Object flag bits that lengthen the duration (either one is enough). */
#define EXTENDED_DURATION_FLAGS 0xA000
#define EXTENDED_DURATION_BONUS 0x3C

/* Pick this object's base value from the 4-byte AI difficulty tier table
 * {40, 30, 24, 20} (via ai_getTableByteByDifficultyTier_800FE28), and add 60 if the object has either of
 * the 0xA000 flags. The values are durations in frames. */
u32 get_object_duration(BattleObject *object) {
    u32 duration = call_sub_800FE28_sub_80F2D2C(dword_80F2D4C, object);

    if (call_read_object_flags_raw(object) & EXTENDED_DURATION_FLAGS) {
        duration += EXTENDED_DURATION_BONUS;
    }

    return duration;
}

/* ai_lookupTierCycleWithFlagBonus_80F2D2C(battle object) -> duration; the object is handed back in R5 unchanged */
Next ai_lookupTierCycleWithFlagBonus_80F2D2C(void) {
    u32 object = R5;
    R0 = get_object_duration(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_readAltDifficultyTierByte_80F2D50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F2D50(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Run ai_getTableByteByDifficultyTier_800FE28 for this object with the 4-byte table at dword_80F2D60
 * (bytes 0x30, 0x24, 0x18, 0x18) and return the tier byte it reads.
 * object is the guest address of the current object. */
u32 lookup_object_table_value(BattleObject *object) {
    return call_sub_800FE28_sub_80F2D50(dword_80F2D60, object);
}

/* ai_readAltDifficultyTierByte_80F2D50(object) -> r0 */
Next ai_readAltDifficultyTierByte_80F2D50(void) {
    R0 = lookup_object_table_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getHpSpriteVariant ── */
/* Added to the variant index to pick the low-HP half of the table. */
#define HP_SPRITE_LOW_HP_OFFSET 4

/* Look up the HP display sprite variant for a battle object.
 * The table has two rows of four: the second row is used when the
 * object's HP is below half of its max HP. */
u32 get_hp_sprite_variant(u32 variant, BattleObject *object) {
    u32 half_max_hp = object->MaxHP >> 1;
    u32 hp = object->HP;

    if (half_max_hp > hp) {
        variant += HP_SPRITE_LOW_HP_OFFSET;
    }

    return byte_80F2D80[variant];
}

/* battle_getHpSpriteVariant(r0 = variant index, r5 = battle object) -> r0 */
Next battle_getHpSpriteVariant(void) {
    R0 = get_hp_sprite_variant(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_lookupByteByLowHp_80F2D88 ── */
/* byte_80F2DA4 holds two rows of four values: normal HP, then low HP */
#define LOW_HP_ROW_OFFSET 4

/* Look up the value for `index`, using the second table row when the battle
 * object's HP has dropped below half of its max HP. */
u32 lookup_value_by_hp(u32 index, BattleObject *object) {
    u32 half_max_hp = object->MaxHP >> 1;
    u32 hp = object->HP;

    if (half_max_hp > hp) {
        index += LOW_HP_ROW_OFFSET;
    }

    return byte_80F2DA4[index];
}

/* ai_lookupByteByLowHp_80F2D88(r0 = table index, r5 = battle object) -> r0 */
Next ai_lookupByteByLowHp_80F2D88(void) {
    R0 = lookup_value_by_hp(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getDifficultyTierByte30_80F2DAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F2DAC(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Look up this object's entry in a 4-byte table through ai_getTableByteByDifficultyTier_800FE28.
 * All four entries of the table are 0x1E. */
u32 lookup_object_table_value_sub_80F2DAC(BattleObject *object) {
    return call_sub_800FE28_sub_80F2DAC(byte_80F2DBC, object);
}

/* ai_getDifficultyTierByte30_80F2DAC(r5 = object) -> r0 */
Next ai_getDifficultyTierByte30_80F2DAC(void) {
    R0 = lookup_object_table_value_sub_80F2DAC(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── checkAllEntriesZero ── */
/*
 * checkAllEntriesZero: returns 1 if all three dwords of a 3-entry array at r0 are zero, else 0
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080F2DC0-080F2DDC
 * THUMB, bn6f asm31.s:137536). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is checkAllEntriesZero_typed) */
static Next L_checkAllEntriesZero(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 080F2DC0: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080F2DC2: mov r4, r0 */
    r4 = r0;
    /* 080F2DC4: mov r0, #0 */
    r0 = 0;
    /* 080F2DC6: mov r3, #0 */
    r3 = 0;
L_080F2DC8:;
    /* 080F2DC8: mov r2, r3 */
    r2 = r3;
    /* 080F2DCA: lsl r2, r2, #2 */
    r2 = (r2 << 2);
    /* 080F2DCC: ldr r1, [r4,r2] */
    r1 = LD32(r4 + r2);
    /* 080F2DCE: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_080F2DDA;
    }
    /* 080F2DD0: bne locret_80F2DDA */
    /* 080F2DD2: add r3, #1 */
    r3 = r3 + 1;
    /* 080F2DD4: cmp r3, #3 */
    if ((s32)r3 < (s32)3) {
        goto L_080F2DC8;
    }
    /* 080F2DD6: blt loc_80F2DC8 */
    /* 080F2DD8: mov r0, #1 */
    r0 = 1;
L_080F2DDA:;
    /* 080F2DDA: pop {r4,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void checkAllEntriesZero_typed(u32 pointer) {
    R0 = pointer;
    u32 return_address = LR;
    run(L_checkAllEntriesZero);
    LR = return_address;
}

/*
 * checkAllEntriesZero(r0 = pointer) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next checkAllEntriesZero(void) {
    checkAllEntriesZero_typed(R0);
    return DONE;
}

/* ── ai_loadAttackDamageFromTables_80F2DDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_80F2DDC(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { DAMAGE_TABLE_BYTES_PER_LEVEL = 8 };

/* Load the attack's base and extra damage for this level and AI version. */
AIAttackVars *store_attack_damage_sub_80F2DDC(u32 level, BattleObject *battle_object) {
    u32 level_offset = level * DAMAGE_TABLE_BYTES_PER_LEVEL;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_sub_80F2DDC(A_byte_80F2E18 + level_offset, battle_object);
    u32 extra_damage =
        call_battle_aiGetVersionedTableEntry_800FE12_sub_80F2DDC(A_byte_80F2E3C + level_offset, battle_object);

    AIAttackVars *attack_vars = (AIAttackVars *)battle_object->AIDataPtr->AttackVars;
    attack_vars->DamageAndExtraDamage = damage | (extra_damage << 16);
    return attack_vars;
}

/* ai_loadAttackDamageFromTables_80F2DDC(r0 = level, r5 = battle object) -> r3 = attack vars */
Next ai_loadAttackDamageFromTables_80F2DDC(void) {
    R3 = (uintptr_t)store_attack_damage_sub_80F2DDC(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetParamPair ── */
/*
 * battle_aiGetParamPair: Packs two halfword AI parameter-table entries, selected by index and the battle
 * object's AI version, into one return word.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F2E54-080F2ED4 THUMB, bn6f asm31.s:137607). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_aiGetParamPair_typed) */
static Next L_battle_aiGetParamPair(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, lr = LR;
    /* 080F2E54: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080F2E56: mov r4, r0 */
    r4 = r0;
    /* 080F2E58: ldr r1, off_80F2E7C // =byte_80F2E88 */
    r1 = A_byte_80F2E88;
    /* 080F2E5A: mov r2, #8 */
    r2 = 8;
    /* 080F2E5C: mul r0, r2 */
    r0 = r0 * r2;
    /* 080F2E5E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080F2E60: bl battle_aiGetVersionedTableEntry_800FE12 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x80F2E64 | 1u;
        CALL_LEAF(battle_aiGetVersionedTableEntry_800FE12, 0x80F2E64);
        SYNC_CHECK(0x80F2E64, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F2E64);
    }
    /* 080F2E64: mov r6, r0 */
    r6 = r0;
    /* 080F2E66: mov r0, r4 */
    r0 = r4;
    /* 080F2E68: ldr r1, off_80F2EA0 // =byte_80F2EAC */
    r1 = A_byte_80F2EAC;
    /* 080F2E6A: mov r2, #8 */
    r2 = 8;
    /* 080F2E6C: mul r0, r2 */
    r0 = r0 * r2;
    /* 080F2E6E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080F2E70: bl battle_aiGetVersionedTableEntry_800FE12 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x80F2E74 | 1u;
        CALL_LEAF(battle_aiGetVersionedTableEntry_800FE12, 0x80F2E74);
        SYNC_CHECK(0x80F2E74, R4, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F2E74);
    }
    /* 080F2E74: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 080F2E76: orr r0, r6 */
    r0 = r0 | r6;
    /* 080F2E78: pop {r4,r6,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_aiGetParamPair_typed(u32 parameter_index, u32 a5) {
    R0 = parameter_index;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_aiGetParamPair);
    LR = return_address;
}

/*
 * battle_aiGetParamPair(r0 = parameter_index, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_aiGetParamPair(void) {
    battle_aiGetParamPair_typed(R0, R5);
    return DONE;
}

/* ── ai_dispatchHitElementUpdate_80F2ED4 ── */
/* the handlers of off_80F2EE8 (typed functions, called directly) */
void start_panel_attack_sub_80F2EF4(BattleObject *obj, AIAttackVars *vars);
SweepStepResult sweep_advance_step(BattleObject *object, AIAttackVars *attack_vars, CollisionPanelsResult *panels);
TwoPhaseAttackResult two_phase_attack_update(BattleObject *object, AIAttackVars *ai_vars, u32 kept_data,
                                             u32 kept_ai_data);
/* Selectors of off_80F2EE8 (a byte offset; the ROM words, in order: 0x080f2ef5, 0x080f2f55, 0x080f2f81). */
enum {
    RUN_AI_ATTACK_RESERVE_PANEL_FROM_TARGET_CHOOSER_80F2EF4 = 0,
    RUN_AI_SWEEP_ADVANCE_STEP = 4,
    RUN_AI_TWO_PHASE_ATTACK_UPDATE = 8,
};

/* Run the current step of the attack. The step byte is a byte offset (0, 4, 8)
 * into the handler table: aiAttack_reservePanelFromTargetChooser_80F2EF4, ai_sweepAdvanceStep or
 * ai_twoPhaseAttackUpdate. */
static void run_attack_step_sub_80F2ED4(AIAttackVars *attackVars, BattleObject *obj, AIAttackVars *vars) {
    u32 stepOffset = attackVars->AttackStep;

    switch (stepOffset) {
    case RUN_AI_ATTACK_RESERVE_PANEL_FROM_TARGET_CHOOSER_80F2EF4:
        start_panel_attack_sub_80F2EF4(obj, vars);
        break;
    case RUN_AI_SWEEP_ADVANCE_STEP: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        sweep_advance_step(obj, vars, &panels);
        break;
    }
    case RUN_AI_TWO_PHASE_ATTACK_UPDATE:
        two_phase_attack_update(obj, vars, 0, 0);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf71bb500) */
        break;
    }
}

/* ai_dispatchHitElementUpdate_80F2ED4(r7 = AI attack vars); results are those of the step handler,
 * except that r7 still points at the attack vars on return */
Next ai_dispatchHitElementUpdate_80F2ED4(void) {
    u32 attackVars = R7;
    run_attack_step_sub_80F2ED4(G(AIAttackVars, attackVars), G(BattleObject, R5), G(AIAttackVars, R7));
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_reservePanelFromTargetChooser_80F2EF4 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { PANEL_ATTACK_FAILED_DURATION = 0x1E };

/* No panel could be picked: set the retry timers and move on to the next attack step. */
static void fail_panel_attack(AIAttackVars *vars) {
    vars->AttackDuration = PANEL_ATTACK_FAILED_DURATION;
    vars->StepTimer = 1;
    vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

/* Start a panel-targeted attack for this object. */
void start_panel_attack_sub_80F2EF4(BattleObject *obj, AIAttackVars *vars) {
    const Rec_byte_80F2F44 *entry;
    u32 required_flags;
    u32 excluded_flags;
    u32 target;
    u32 chooser;
    AiPanelPosition panel;

    /* Object cannot move: give up. */
    if (!object_can_move(obj)) {
        fail_panel_attack(vars);
        return;
    }

    /* Per-alliance panel filter: flags a panel needs and flags that rule it out. */
    entry = &byte_80F2F44[obj->Alliance];
    required_flags = entry->unk_00;
    excluded_flags = entry->unk_04;

    target = (uintptr_t)vars->TargetObjectPtr;
    chooser = vars->PanelChooseCallback;
    panel = choose_ai_target_panel(target, chooser, required_flags, excluded_flags, obj, vars);

    /* The chooser returned no panel (zero X): give up. */
    if (panel.x == 0) {
        fail_panel_attack(vars);
        return;
    }

    /* Remember the chosen panel, reserve it, and lock sliding. */
    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* Enter the attack animation with a short step timer. */
    obj->CurAnim = CUR_ANIM_DESPAWN;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next aiAttack_reservePanelFromTargetChooser_80F2EF4(void) {
    start_panel_attack_sub_80F2EF4(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_sweepAdvanceStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_sweepAdvanceStep(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_sweepAdvanceStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* ai_sweepAdvanceStep: 080F2F54-080F2F80 (THUMB, bn6f asm31.s:136062)
 * Counts down the step timer. When it runs out, snaps the object onto its
 * queued panel, runs the panel sweep, and re-arms the timer and attack step. */

SweepStepResult sweep_advance_step(BattleObject *object, AIAttackVars *attack_vars, CollisionPanelsResult *panels) {
    /* Count the step timer down. Signed, so a timer already at zero goes negative. */
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;

    if (remaining > 0) {
        return (SweepStepResult){remaining, true};
    }

    /* Timer expired: move onto the queued panel and run the sweep. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 future_x = object->FuturePanelX;
    u8 future_y = object->FuturePanelY;
    object->PanelX = future_x;
    object->PanelY = future_y;

    call_object_removePanelReserve_ai_sweepAdvanceStep(future_x, future_y, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_ai_sweepAdvanceStep(object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);

    /* Re-arm the timer and set the attack step, clearing the attack element
     * that follows it. */
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
    attack_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attack_vars->StepInitialized = 0;

    return (SweepStepResult){AI_ATTACK_STEP_NEXT_STEP, false};
}

/* Adapter. While the timer runs, the countdown leaves carry set and overflow
 * clear; once it expires, both stay as the collision panel update left them. */
Next ai_sweepAdvanceStep(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4, caller_r6 = R6, return_addr = LR;
    SweepStepResult result = sweep_advance_step(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R4 = caller_r4, R6 = caller_r6, LR = return_addr, R0 = result.value;
    SET_FLAGS_NZ(R0);
    cpu.c = result.timer_running | (panels.step_size >= 2);
    cpu.v = !result.timer_running & OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── ai_twoPhaseAttackUpdate ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES_ai_twoPhaseAttackUpdate 0xFFFFFFFF /* a word with every bit set */

/* Constants of the two-phase attack update */
enum {
    PHASE_WIND_UP = 0,
    PHASE_ATTACK = 4,
    WIND_UP_CLEAR_FLAGS = 0x40 /* object flags cleared when the wind-up ends */
};

/* What the update leaves for its caller */

/* ai_twoPhaseAttackUpdate (080F2F80): per-frame update of a two-phase attack.
 * Both phases count StepTimer down by one. When it runs out:
 *   - the wind-up phase clears the current animation, flags the object as moving,
 *     reloads StepTimer from AttackDuration and enters the attack phase.
 *   - any other phase leaves the attack state.
 */
TwoPhaseAttackResult two_phase_attack_update(BattleObject *object, AIAttackVars *ai_vars, u32 kept_data,
                                             u32 kept_ai_data) {
    bool in_wind_up = ai_vars->StepInitialized == PHASE_WIND_UP;

    /* The signed result of (timer - 1) is tested, so an old value of 0 counts as expired. */
    u16 old_timer = ai_vars->StepTimer;
    s32 new_timer = old_timer - 1;
    ai_vars->StepTimer = new_timer;

    TwoPhaseAttackResult result;
    result.value = new_timer;
    /* In order: object data, carry, keep mask (all ones: flag words stay), object flags, AI data. */
    result.leftovers = (ExitAttackResult){kept_data, old_timer != 0, WORD_ALL_ONES_ai_twoPhaseAttackUpdate, 0, 0};

    if (new_timer > 0) {
        return result; /* still counting down */
    }

    if (in_wind_up) {
        object->CurAnim = 0;
        clear_object_flags(WIND_UP_CLEAR_FLAGS, object);
        SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
        ai_vars->StepTimer = ai_vars->AttackDuration;
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;

        result.value = PHASE_ATTACK;
        result.leftovers = (ExitAttackResult){(uintptr_t)moving.collisionData, 0, 0, moving.flags, kept_ai_data};
    } else {
        result.leftovers = exit_attack_state_object_exitAttackState(object);
        result.value = 0;
    }
    return result;
}

Next ai_twoPhaseAttackUpdate(void) {
    TwoPhaseAttackResult result = two_phase_attack_update(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementStep_80F2FBA ── */
/* the handlers of off_80F2FCC (typed functions, called directly) */
void run_panel_choose_attack(BattleObject *object, AIAttackVars *attack_vars);
struct CommitStepResult commit_panel_step_ai_attackCommitPanelStep(BattleObject *obj, AIAttackVars *attack,
                                                                   u32 held_ai_data, u32 held_ai_state,
                                                                   CollisionPanelsResult *panels);
void battlesweep_tick(BattleObject *object, AIAttackVars *attackVars);
void charge_attack_step(BattleObject *battleObj, AIAttackVars *attackVars);
u32 windup_and_scan_front_panels(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 entry_r6);
void attack_wait_timer_step(BattleObject *object, AIAttackVars *attack);
/* Selectors of off_80F2FCC (a byte offset; the ROM words, in order: 0x080f2fe5, 0x080f3041, 0x080f306d, 0x080f308f, 0x080f30b3, 0x080f3105). */
enum {
    RUN_AI_ATTACK_RESERVE_PANEL_OR_EXIT_80F2FE4 = 0,
    RUN_AI_ATTACK_COMMIT_PANEL_STEP = 4,
    RUN_AI_BATTLESWEEP_TICK = 8,
    RUN_BATTLE_AI_CHARGE_ATTACK_UPDATE = 12,
    RUN_AI_ATTACK_WINDUP_AND_SCAN_FRONT_PANELS_80F30B2 = 16,
    RUN_AI_ATTACK_WAIT_TIMER_STEP = 20,
};

/* Run the attack step handler for the attack's current attack step. The attack step
 * byte is used directly as a byte offset into the handler table (not scaled by 4),
 * as the original does. The handler also receives the guest address of the attack vars. */
static void dispatch_attack_step_aiAttack_dispatchHitElementStep_80F2FBA(AIAttackVars *attack, u32 attack_vars_address,
                                                                         BattleObject *object) {
    u32 hit_element = attack->AttackStep;
    switch (hit_element) {
    case RUN_AI_ATTACK_RESERVE_PANEL_OR_EXIT_80F2FE4:
        run_panel_choose_attack(object, attack);
        break;
    case RUN_AI_ATTACK_COMMIT_PANEL_STEP: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        commit_panel_step_ai_attackCommitPanelStep(object, attack, 0, 0, &panels);
        break;
    }
    case RUN_AI_BATTLESWEEP_TICK:
        battlesweep_tick(object, attack);
        break;
    case RUN_BATTLE_AI_CHARGE_ATTACK_UPDATE:
        charge_attack_step(object, attack);
        break;
    case RUN_AI_ATTACK_WINDUP_AND_SCAN_FRONT_PANELS_80F30B2:
        windup_and_scan_front_panels(object, attack, 0);
        break;
    case RUN_AI_ATTACK_WAIT_TIMER_STEP:
        attack_wait_timer_step(object, attack);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf71bb500) */
        break;
    }
}

Next aiAttack_dispatchHitElementStep_80F2FBA(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    dispatch_attack_step_aiAttack_dispatchHitElementStep_80F2FBA(G(AIAttackVars, R7), R7, G(BattleObject, R5));
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_reservePanelOrExit_80F2FE4 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* The attack did not start: record the failure and leave the attack state. */
static void abort_attack_aiAttack_reservePanelOrExit_80F2FE4(BattleObject *object, AIAttackVars *attack_vars) {
    attack_vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

/* Store and reserve the chosen panel, then begin the first step of the move. */
static void start_panel_move(BattleObject *object, AIAttackVars *attack_vars, u32 panel_x, u32 panel_y) {
    object->FuturePanelX = panel_x;
    object->FuturePanelY = panel_y;
    reserve_panel(panel_x, panel_y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
    attack_vars->AttackSucceeded = 1;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* AI attack step: if the object can move and the attack's panel chooser finds a panel,
 * start moving there; otherwise give up the attack. */
void run_panel_choose_attack(BattleObject *object, AIAttackVars *attack_vars) {
    const Rec_byte_80F3030 *alliance_entry;
    AiPanelPosition panel;

    if (!object_can_move(object)) {
        abort_attack_aiAttack_reservePanelOrExit_80F2FE4(object, attack_vars);
        return;
    }

    /* The panel flag requirements and exclusions depend on the alliance. */
    alliance_entry = &byte_80F3030[object->Alliance];
    panel = choose_ai_target_panel(0, attack_vars->PanelChooseCallback, alliance_entry->unk_00, alliance_entry->unk_04,
                                   object, attack_vars);
    if (panel.x == 0) {
        abort_attack_aiAttack_reservePanelOrExit_80F2FE4(object, attack_vars);
        return;
    }
    start_panel_move(object, attack_vars, panel.x, panel.y);
}

/* aiAttack_reservePanelOrExit_80F2FE4(r5 = object, r7 = attack vars) */
Next aiAttack_reservePanelOrExit_80F2FE4(void) {
    run_panel_choose_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackCommitPanelStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackCommitPanelStep(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackCommitPanelStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* ai_attackCommitPanelStep: count down the attack's step timer.
 * While the timer is still positive, store the new value and return.
 * When it runs out, commit the future panel (remove its reservation, update
 * the object's coordinates and collision panels), then reset the timer
 * and set the attack step. */

enum { ANIM_COMMIT_PANEL = 3, STEP_TIMER_AFTER_COMMIT = 5, ATTACK_STEP_ATTACK = 8 };

struct CommitStepResult commit_panel_step_ai_attackCommitPanelStep(BattleObject *obj, AIAttackVars *attack,
                                                                   u32 held_ai_data, u32 held_ai_state,
                                                                   CollisionPanelsResult *panels) {
    struct CommitStepResult result;
    u32 timer = attack->StepTimer;
    u32 remaining = timer - 1;

    result.held_ai_data = held_ai_data;
    result.held_ai_state = held_ai_state;

    attack->StepTimer = remaining;

    /* Still counting down: the timer is positive after the decrement. */
    if ((s32)remaining > 0) {
        result.value = remaining;
        result.still_counting = true;
        return result;
    }

    /* Time's up: move the object onto its future panel. */
    obj->CurAnim = ANIM_COMMIT_PANEL;
    u8 future_x = obj->FuturePanelX;
    u8 future_y = obj->FuturePanelY;
    obj->PanelX = future_x;
    obj->PanelY = future_y;

    call_object_removePanelReserve_ai_attackCommitPanelStep(future_x, future_y, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels_ai_attackCommitPanelStep(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);

    attack->StepTimer = STEP_TIMER_AFTER_COMMIT;
    /* The original stores the attack step as a 16-bit value, which also
     * clears the byte after AttackStep (StepInitialized). */
    attack->AttackStep = ATTACK_STEP_ATTACK;
    attack->StepInitialized = 0;

    result.value = ATTACK_STEP_ATTACK;
    result.still_counting = false;
    return result;
}

/* Thin adapter: r5 = object, r7 = attack vars. Returns r0 and sets the flags:
 * those of the timer decrement while counting, else C and V as the commit's
 * callees left them. */
Next ai_attackCommitPanelStep(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    struct CommitStepResult result =
        commit_panel_step_ai_attackCommitPanelStep(G(BattleObject, R5), G(AIAttackVars, R7), R4, R6, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = result.value, R4 = result.held_ai_data;
    R6 = result.held_ai_state;
    SET_FLAGS_NZ(result.value);
    cpu.c = result.still_counting || (panels.step_size >= 2);
    cpu.v = !result.still_counting && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── ai_battlesweepTick ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    /* Object flag cleared when a sweep step ends. */
    BATTLE_SWEEP_CLEARED_OBJECT_FLAG = 0x40,
    /* Attack step the attack is tagged with when the step timer runs out; also the tick's result then. */
    BATTLE_SWEEP_ATTACK_STEP = 0xC
};

/* Count down the BattleSweep step timer. When it runs out, switch the object back to
 * animation 0, clear the sweep object flag, mark it as currently moving and tag the
 * attack's attack step. */
void battlesweep_tick(BattleObject *object, AIAttackVars *attackVars) {
    s32 remaining = attackVars->StepTimer - 1;

    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    object->CurAnim = 0;
    clear_object_flags(BATTLE_SWEEP_CLEARED_OBJECT_FLAG, object);
    object_set_flag1(1 << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    /* One halfword store covering AttackStep and the attack step byte after it. */
    *(u16 *)&attackVars->AttackStep = BATTLE_SWEEP_ATTACK_STEP;
}

Next ai_battlesweepTick(void) {
    battlesweep_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiChargeAttackUpdate ── */
/* battle_aiChargeAttackUpdate (080F308E): one frame of the charge-attack AI. Element 0 means the
 * charge has not started: set element 4, play anim 0xF, and arm a 30-frame timer. Otherwise count the
 * timer down, and when it has run out (<= 0 as signed) set the attack step to 0x10. That matches the
 * failing snapshot (incoming C was 0) but is not exact when the caller's C or V is 1. */

/* AttackStep value the charge sets when it expires. AI_ATTACK_STEP_MOVE has the
 * same value, but it names the move phase of the step, not a attack step. */
#define CHARGE_ATTACK_STEP_battle_aiChargeAttackUpdate 0x10

void charge_attack_step(BattleObject *battleObj, AIAttackVars *attackVars) {
    u16 stepTimer;
    s32 nextStepTimer;

    if (attackVars->StepInitialized == 0) {
        /* Start the charge: element 4, anim 0xF, 30-frame timer. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_WAIT_TIMER;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;

        /* C = 0, V = 0 (see caveat above). */
        return;
    }

    /* Count the timer down. */
    stepTimer = attackVars->StepTimer;
    nextStepTimer = stepTimer - 1;
    attackVars->StepTimer = nextStepTimer;

    /* After the decrement and the MOV 0x10 on the expired path, N = 0, Z = 0, V = 0, and C = (timer !=
     * 0). */

    if (nextStepTimer > 0) {
        /* Timer still running. */
    } else {
        /* Timer expired: set the attack step. The original stores 16 bits at
         * offset 0, which covers AttackStep and StepInitialized (the struct has no
         * u16 there), so this writes AttackStep and clears StepInitialized. */
        attackVars->AttackStep = CHARGE_ATTACK_STEP_battle_aiChargeAttackUpdate;
        attackVars->StepInitialized = 0;
    }
}

/* Thin adapter for the original entry point. */
Next battle_aiChargeAttackUpdate(void) {
    charge_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupAndScanFrontPanels_80F30B2 ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
FrontPanelTargetScanResult scan_front_panels_for_targets(u32 *targets, u32 table_a, u32 table_b, u32 boost,
                                                         BattleObject *attacker, u32 damage, AIAttackVars *attack_vars);

enum {
    WINDUP_COUNTER_TIME_aiAttack_windupAndScanFrontPanels_80F30B2 = 0x12, /* counter time set when the wind-up starts */
};

/* Attack wind-up, then a scan of the panels in front.
 * First call: mark the step as started, show the attack animation, set the counter time and start the
 * wind-up timer.
 * Later calls: tick the timer down. When it runs out, change the animation, scan the front panels for
 * targets and move on to the countdown step.
 * The value passed in by the dispatcher is returned unchanged on every path. */
u32 windup_and_scan_front_panels(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 dispatch_value) {
    if (ai_vars->StepInitialized == 0) {
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_obj->CurAnim = CUR_ANIM_COLUMN_ATTACK;
        set_counter_time(WINDUP_COUNTER_TIME_aiAttack_windupAndScanFrontPanels_80F30B2, battle_obj, 0);
        ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_PHASE_CHANGE;
        return dispatch_value;
    }

    s32 remaining = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = remaining;
    if (remaining > 0) {
        return dispatch_value; /* still winding up */
    }

    battle_obj->CurAnim = CUR_ANIM_COUNTDOWN;
    u32 *targets = ai_vars->ScratchWords; /* pointer field ScratchVarWord is still u32 */
    u8 variant = ai_vars->AttackVariant;
    u32 table_a = off_80F30F8[variant];
    u32 table_b = off_80F3100[variant];
    u32 boost = ai_vars->AttackBoost2;
    u32 damage = ai_vars->DamageAndExtraDamage;
    scan_front_panels_for_targets(targets, table_a, table_b, boost, battle_obj, damage, ai_vars);
    ai_vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    return dispatch_value;
}

/* aiAttack_windupAndScanFrontPanels_80F30B2(r5 = battle object, r7 = AI vars, r6 = saved) */
Next aiAttack_windupAndScanFrontPanels_80F30B2(void) {
    u32 saved_attack = R4, saved_object = R5, saved_vars = R7;
    R6 = windup_and_scan_front_panels(G(BattleObject, R5), G(AIAttackVars, R7), R6);
    R4 = saved_attack, R5 = saved_object, R7 = saved_vars;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitTimerStep ── */
/* Last step of an attack: the object keeps its animation and waits for the duration of the attack. Then it leaves the attack state. */
void attack_wait_timer_step(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attack->StepTimer = attack->AttackDuration;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        exit_attack_state_object_exitAttackState(object);
    }
}

/* ai_attackWaitTimerStep(r5 = battle object, r7 = attack vars) */
Next ai_attackWaitTimerStep(void) {
    attack_wait_timer_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementStep_80F3124 ── */
/* the handlers of off_80F3138 (typed functions, called directly) */
WoodStepResult_battle_aiWoodAttackStep wood_attack_step(BattleObject *object, AIAttackVars *attack_vars, bool carry,
                                                        bool overflow);
RiseResult attack_rise_off_field(BattleObject *object, AIAttackVars *attackVars);
attack_step_result_sub_80F31EE ai_attack_step_sub_80F31EE(BattleObject *object, AIAttackVars *attackVars,
                                                          CollisionPanelsResult *panels);
ChargeStrikeResult_ai_chargeAndStrikeStep charge_and_strike_step(BattleObject *obj, AIAttackVars *vars,
                                                                 u32 *type_or_mask, u32 *ai_data_address,
                                                                 u32 *collision_address, bool carry, bool overflow);
QuakeStepResult quake_adjacent_panels_step(AIAttackVars *attackVars, BattleObject *objectPtr);
AttackLiftResult attack_lift_into_air(BattleObject *object, AIAttackVars *vars, u32 *flagWord);
NoSlideResult prep_no_slide_attack(AIAttackVars *attack_vars, BattleObject *battle_object, u32 leftover_word,
                                   u32 object_flags, bool carry, bool overflow);
LungeResult lunge_onto_target_panels(BattleObject *object, AIAttackVars *attackVars, u32 collisionData,
                                     u32 objectFlags);
AttackHoldResult update_attack_hold(BattleObject *object, AIAttackVars *attack_vars, u32 exit_info, u32 object_flags,
                                    u32 ai_data, bool carry, bool overflow);
/* Selectors of off_80F3138 (a byte offset; the ROM words, in order: 0x080f315d, 0x080f3181, 0x080f31ef, 0x080f3231, 0x080f32bd, 0x080f3313, 0x080f336d, 0x080f3397, 0x080f3401). */
enum {
    RUN_BATTLE_AI_WOOD_ATTACK_STEP = 0,
    RUN_AI_ATTACK_RISE_OFF_FIELD = 4,
    RUN_AI_ATTACK_MOVE_TO_TARGET_PANEL_AND_CHARGE_80F31EE = 8,
    RUN_AI_CHARGE_AND_STRIKE_STEP = 12,
    RUN_AI_ATTACK_QUAKE_ADJACENT_PANELS_STEP_80F32BC = 16,
    RUN_AI_ATTACK_LIFT_INTO_AIR = 20,
    RUN_AI_PREP_NO_SLIDE_ATTACK = 24,
    RUN_AI_LUNGE_ONTO_TARGET_PANELS = 28,
    RUN_AI_ATTACK_HOLD_ANIM14_THEN_EXIT_80F3400 = 32,
};

/* Look up the step routine for this attack's attack step and run it.
 * The table is indexed by the raw AttackStep byte (a byte offset, not a scaled index). */
static void dispatch_attack_step_aiAttack_dispatchHitElementStep_80F3124(AIAttackVars *attack_vars,
                                                                         BattleObject *object,
                                                                         AIAttackVars *attack_vars_2,
                                                                         BattleObject *objectPtr) {
    u32 hit_element = attack_vars->AttackStep;
    switch (hit_element) {
    case RUN_BATTLE_AI_WOOD_ATTACK_STEP:
        wood_attack_step(object, attack_vars_2, false, false);
        break;
    case RUN_AI_ATTACK_RISE_OFF_FIELD:
        attack_rise_off_field(object, attack_vars_2);
        break;
    case RUN_AI_ATTACK_MOVE_TO_TARGET_PANEL_AND_CHARGE_80F31EE: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        ai_attack_step_sub_80F31EE(object, attack_vars_2, &panels);
        break;
    }
    case RUN_AI_CHARGE_AND_STRIKE_STEP: {
        u32 type_or_mask = 0;
        u32 ai_data_address = 0;
        u32 collision_address = 0;
        charge_and_strike_step(object, attack_vars_2, &type_or_mask, &ai_data_address, &collision_address, false,
                               false);
        break;
    }
    case RUN_AI_ATTACK_QUAKE_ADJACENT_PANELS_STEP_80F32BC:
        quake_adjacent_panels_step(attack_vars_2, objectPtr);
        break;
    case RUN_AI_ATTACK_LIFT_INTO_AIR: {
        u32 flag_word = 0;
        attack_lift_into_air(object, attack_vars_2, &flag_word);
        break;
    }
    case RUN_AI_PREP_NO_SLIDE_ATTACK:
        prep_no_slide_attack(attack_vars_2, object, 0, 0, false, false);
        break;
    case RUN_AI_LUNGE_ONTO_TARGET_PANELS:
        lunge_onto_target_panels(object, attack_vars_2, 0, 0);
        break;
    case RUN_AI_ATTACK_HOLD_ANIM14_THEN_EXIT_80F3400:
        update_attack_hold(object, attack_vars_2, 0, 0, 0, false, false);
        break;
    default: /* out of domain: byte offset 36 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* aiAttack_dispatchHitElementStep_80F3124 (080F3124): runs one step of the attack.
 * The step routine may change the attack-vars pointer and the return address, so both are restored before returning. */
Next aiAttack_dispatchHitElementStep_80F3124(void) {
    u32 attack_vars = R7;
    u32 return_address = LR;
    dispatch_attack_step_aiAttack_dispatchHitElementStep_80F3124(G(AIAttackVars, attack_vars), G(BattleObject, R5),
                                                                 G(AIAttackVars, R7), G(BattleObject, R5));
    R7 = attack_vars;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_aiWoodAttackStep ── */
/* The StepInitialized byte doubles as this step's "started" marker. */
#define WOOD_STEP_ANIM   0x11
#define WOOD_STEP_FRAMES 0xF
/* Value written to AttackStep once the step timer runs out. */
#define WOOD_STEP_EXPIRED_VALUE 4
/* Operands for a compare that sets V: the 32-bit signed limits and -1. */
#define INT32_MIN_BITS        0x80000000u
#define INT32_MAX_BITS        0x7FFFFFFFu
#define UINT32_MINUS_ONE_BITS 0xFFFFFFFFu

/* First call: start the attack animation and arm the step timer. Later calls: count the timer down and
 * write AttackStep once it expires. */
WoodStepResult_battle_aiWoodAttackStep wood_attack_step(BattleObject *object, AIAttackVars *attack_vars, bool carry,
                                                        bool overflow) {
    WoodStepResult_battle_aiWoodAttackStep result;

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = WOOD_STEP_ANIM;
        attack_vars->StepTimer = WOOD_STEP_FRAMES;
        result.value = WOOD_STEP_FRAMES;

        if (overflow) {
            result.cmp_lhs = carry ? INT32_MIN_BITS : INT32_MAX_BITS;
            result.cmp_rhs = carry ? 1u : UINT32_MINUS_ONE_BITS;
        } else {
            result.cmp_lhs = carry ? 1u : 0u;
            result.cmp_rhs = carry ? 0u : 1u;
        }
        return result;
    }

    u32 timer = attack_vars->StepTimer;
    u32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;

    result.cmp_lhs = timer;
    result.cmp_rhs = 1;
    result.value = remaining;

    if ((s32)remaining <= 0) {
        /* The original wrote AttackStep as one 16-bit store, which also cleared
         * the byte after it (StepInitialized). Write both bytes in the same order. */
        attack_vars->AttackStep = WOOD_STEP_EXPIRED_VALUE;
        attack_vars->StepInitialized = 0;
        result.value = WOOD_STEP_EXPIRED_VALUE;
    }
    return result;
}

Next battle_aiWoodAttackStep(void) {
    WoodStepResult_battle_aiWoodAttackStep result =
        wood_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── ai_attackRiseOffField ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool object_can_move(BattleObject *object);
typedef struct {
    u32 value;
    bool z;
    bool c;
    bool v;
} call_object_canMove_result_ai_attackRiseOffField;
/* generated wrapper: object_canMove calls its typed function object_can_move directly (C values, no guest registers) */
static inline call_object_canMove_result_ai_attackRiseOffField call_object_canMove_ai_attackRiseOffField(
    BattleObject *object) {
    bool result = object_can_move(object);
    return (call_object_canMove_result_ai_attackRiseOffField){0x5040, result == 0, false, false};
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 valid;
    bool c;
    bool v;
} call_object_isValidPanel_result_ai_attackRiseOffField;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_ai_attackRiseOffField call_object_isValidPanel_ai_attackRiseOffField(
    u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_ai_attackRiseOffField){
        result.valid, (u32)result.compared >= (u32)result.limit,
        ((((u32)result.compared ^ (u32)result.limit) &
          ((u32)result.compared ^ ((u32)result.compared - (u32)result.limit))) >>
         31) != 0};
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackRiseOffField(u32 flagBits, BattleObject *object) {
    return object_set_flag1(flagBits, object).flags;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_ai_attackRiseOffField(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

#define RISE_SPEED_Z 0x100000 /* height gained per frame */
#define RISE_FRAMES  0xA
#define RISE_DONE    8    /* written to AttackStep when the rise ends */
#define RISE_FAILED  0x20 /* written to AttackStep when the rise cannot start */

/* bits of the index into the flag addend tables */
enum { CARRY_INDEX_BIT = 1, OVERFLOW_INDEX_BIT = 2 };

/* Pack the step's three result values with a pair of addends whose sum yields the wanted carry and overflow. */
static RiseResult rise_result(u32 value, bool carry, bool overflow) {
    /* addend pairs for (C,V) = (0,0), (1,0), (0,1), (1,1) */
    static const u32 addendA[4] = {0, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000000};
    static const u32 addendB[4] = {0, 1, 1, 0x80000000};
    u32 index = (carry ? CARRY_INDEX_BIT : 0) | (overflow ? OVERFLOW_INDEX_BIT : 0);
    RiseResult result = {value, addendA[index], addendB[index]};

    return result;
}

/* Attack step: the object lifts off the field.
 * The first call starts the rise (needs a movable object and a valid target panel);
 * later calls raise it until the step timer runs out. */
RiseResult attack_rise_off_field(BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized != 0) {
        u32 height = object->ZCoord + RISE_SPEED_Z;
        object->ZCoord = height;

        u32 timer = attackVars->StepTimer;
        u32 remaining = timer - 1;
        bool noBorrow = timer >= 1;
        attackVars->StepTimer = remaining;

        if ((s32)remaining > 0) {
            return rise_result(remaining, noBorrow, false);
        }

        attackVars->StepAndInitFlag = RISE_DONE;
        return rise_result(RISE_DONE, noBorrow, false);
    }

    attackVars->StepInitialized = AI_STEP_INITIALIZED;

    call_object_canMove_result_ai_attackRiseOffField canMove = call_object_canMove_ai_attackRiseOffField(object);
    if (canMove.z) {
        attackVars->StepAndInitFlag = RISE_FAILED;
        return rise_result(RISE_FAILED, canMove.c, canMove.v);
    }

    BattleObject *target = attackVars->TargetObjectPtr;
    if (target == 0) {
        attackVars->StepAndInitFlag = RISE_FAILED;
        return rise_result(RISE_FAILED, canMove.c, canMove.v);
    }

    u32 targetX = target->PanelX;
    u32 targetY = target->PanelY;
    call_object_isValidPanel_result_ai_attackRiseOffField valid =
        call_object_isValidPanel_ai_attackRiseOffField(targetX, targetY);
    if (valid.valid == 0) {
        attackVars->StepAndInitFlag = RISE_FAILED;
        return rise_result(RISE_FAILED, valid.c, valid.v);
    }

    attackVars->TargetPanelX = targetX;
    attackVars->TargetPanelY = targetY;

    /* hold the panel the object is leaving */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    object->FuturePanelX = panelX;
    object->FuturePanelY = panelY;
    reserve_panel(panelX, panelY, (ObjectHeader *)object);

    call_object_setFlag1_ai_attackRiseOffField(OBJECT_FLAGS_CANNOT_SLIDE, object);
    u32 flagged = call_object_setFlag1_ai_attackRiseOffField(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
    u32 cleared = call_object_clearCollisionRegion_ai_attackRiseOffField(object);

    attackVars->StepTimer = RISE_FRAMES;

    /* carry is clear from the shift that built the bit 22 flag; overflow is that of the panel checks */
    return rise_result(RISE_FRAMES, false, valid.v);
}

Next ai_attackRiseOffField(void) {
    RiseResult result = attack_rise_off_field(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToTargetPanelAndCharge_80F31EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80F31EE(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

void highlight_panel_under_object(BattleObject *object);
/* generated wrapper: ai_highlightPanelUnderObject calls its typed function highlight_panel_under_object directly (C values, no guest registers) */
static inline void call_ai_highlightPanelUnderObject_sub_80F31EE(BattleObject *object) {
    highlight_panel_under_object(object);
}

/* aiAttack_moveToTargetPanelAndCharge_80F31EE: AI attack step. Runs the first-frame setup when the attack
 * element is clear, otherwise advances the charge and step timer. */

enum {
    CHARGE_HIGHLIGHT_OFF_BIT = 4 /* the panel is highlighted while this bit of the charge count is clear */
};

attack_step_result_sub_80F31EE ai_attack_step_sub_80F31EE(BattleObject *object, AIAttackVars *attackVars,
                                                          CollisionPanelsResult *panels) {
    attack_step_result_sub_80F31EE result;

    if (attackVars->StepInitialized == 0) {
        /* First frame: start the attack and move the object onto the target panel. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->PanelX = attackVars->TargetPanelX;
        object->PanelY = attackVars->TargetPanelY;
        call_object_setCoordinatesFromPanels_sub_80F31EE(object);
        *panels = update_collision_panels_object_updateCollisionPanels(object);

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        attackVars->ChargeCycles = 0;

        result.value = 0;
        result.countedDown = false;
        result.timerNoBorrow = false;
    } else {
        /* Charging: count a cycle and highlight the target on some cycles. */
        u32 charge = attackVars->ChargeCycles + 1;
        attackVars->ChargeCycles = charge;
        if ((charge & CHARGE_HIGHLIGHT_OFF_BIT) == 0) {
            call_ai_highlightPanelUnderObject_sub_80F31EE(object);
        }

        /* Count down the step timer. */
        u32 timer = attackVars->StepTimer;
        u32 remaining = timer - 1;
        attackVars->StepTimer = remaining;
        result.value = remaining;
        result.countedDown = true;
        result.timerNoBorrow = timer != 0;

        /* Timer has run out. */
        if ((s32)remaining <= 0) {
            result.value = AI_ATTACK_STEP_INTRO;
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        }
    }
    return result;
}

Next aiAttack_moveToTargetPanelAndCharge_80F31EE(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4, caller_r6 = R6, return_addr = LR;
    attack_step_result_sub_80F31EE step = ai_attack_step_sub_80F31EE(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = step.value;
    SET_FLAGS_NZ(step.value);
    cpu.c = step.timerNoBorrow | (!step.countedDown & (panels.step_size >= 2)),
    cpu.v = !step.countedDown & OVERFLOW_FLAG(); /* the timer subtraction never overflows */
    R4 = caller_r4, R6 = caller_r6, LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_chargeAndStrikeStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 crack_panel_unless_flagged(u32 panel, u32 arg);
/* generated wrapper: object_crackPanelIfAllowed_8109794 calls its typed function crack_panel_unless_flagged directly (C values, no guest registers) */
static inline void call_object_crackPanelIfAllowed_8109794(u32 panel, u32 arg) {
    crack_panel_unless_flagged(panel, arg);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_chargeAndStrikeStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void highlight_panel_under_object(BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    WINDUP_FRAMES_ai_chargeAndStrikeStep = 10,
    RISE_PER_FRAME = 0x100000, /* 16.0 in 16.16 fixed point */
    HIGHLIGHT_OFF_BIT = 4,     /* panel highlight blinks: 4 frames on, 4 off */
    STRIKE_HIT_MODIFIER_BASE = 3,
    STRIKE_SELF_COLLISION_TYPE = 0x39,
    STRIKE_TARGET_COLLISION_TYPE = 2,
    STRIKE_CLEARED_OBJECT_FLAG = 0x40, /* object flag dropped when the strike lands */
    STRIKE_COUNTER_FRAMES = 0x12,
    STRIKE_SOUND_ai_chargeAndStrikeStep = 0xC0
};

/* The step's main result and the carry/overflow state it ends with. */

/* First frame: mark the wind-up as started and arm the step timer. */
static void begin_windup(AIAttackVars *vars) {
    vars->StepInitialized = AI_STEP_INITIALIZED;
    vars->StepTimer = WINDUP_FRAMES_ai_chargeAndStrikeStep;
}

/* Lift the attacker and blink the highlight on the panel under it.
 * step_value receives the rise step on frames without a highlight only. */
static void rise_and_blink_panel(BattleObject *obj, AIAttackVars *vars, u32 *step_value) {
    obj->ZCoord = obj->ZCoord - RISE_PER_FRAME;

    u32 cycles = vars->ChargeCycles + 1;
    vars->ChargeCycles = cycles;

    if (cycles & HIGHLIGHT_OFF_BIT) {
        *step_value = RISE_PER_FRAME;
    } else {
        highlight_panel_under_object(obj);
    }
}

/* Count the step timer down by one; returns its value before the decrement. */
static u32 tick_step_timer_ai_chargeAndStrikeStep(AIAttackVars *vars) {
    u32 timer = vars->StepTimer;
    vars->StepTimer = timer - 1;
    return timer;
}

/* Slam down: crack the panel, arm the attack's collision, switch to the
 * strike animation with a counter window, and play the sound. */
static CounterResult land_and_strike(BattleObject *obj, AIAttackVars *vars, u32 *type_or_mask, u32 *ai_data_address,
                                     u32 *collision_address) {
    obj->ZCoord = 0;
    call_object_crackPanelIfAllowed_8109794(obj->PanelX, obj->PanelY);
    *collision_address = STRIKE_HIT_MODIFIER_BASE;
    update_collision_data(obj, STRIKE_HIT_MODIFIER_BASE, STRIKE_SELF_COLLISION_TYPE, STRIKE_TARGET_COLLISION_TYPE);

    /* low half of Damage is self damage, high half the stamina/counter disabler */
    u32 damage = vars->DamageAndExtraDamage;
    CollisionData *collision = obj->CollisionDataPtr;
    collision->SelfDamage = damage & 0xFFFF;
    collision->StaminaDamageCounterDisabler = damage >> 16;

    set_collision_region_object_setCollisionRegion(obj, 1);
    clear_object_flags(STRIKE_CLEARED_OBJECT_FLAG, obj);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    obj->CurAnim = CUR_ANIM_DASH;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* force the animation to restart */

    /* the previous collision address is kept if the counter time is skipped */
    CounterResult counter = set_counter_time(STRIKE_COUNTER_FRAMES, obj, *collision_address);
    *type_or_mask = counter.actor_type_or_mask;
    *ai_data_address = (uintptr_t)counter.ai_data;
    *collision_address = counter.collision_address;
    call_PlaySoundEffect_ai_chargeAndStrikeStep(STRIKE_SOUND_ai_chargeAndStrikeStep, *ai_data_address);

    vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    return counter;
}

/* One frame of the charge: wind up, then rise until the timer runs out and strike.
 * The three out-values are written only on the paths that produce them. */
ChargeStrikeResult_ai_chargeAndStrikeStep charge_and_strike_step(BattleObject *obj, AIAttackVars *vars,
                                                                 u32 *type_or_mask, u32 *ai_data_address,
                                                                 u32 *collision_address, bool carry, bool overflow) {
    ChargeStrikeResult_ai_chargeAndStrikeStep result = {WINDUP_FRAMES_ai_chargeAndStrikeStep, carry, overflow};

    if (vars->StepInitialized == 0) {
        begin_windup(vars);
        return result;
    }

    rise_and_blink_panel(obj, vars, type_or_mask);

    u32 timer = tick_step_timer_ai_chargeAndStrikeStep(vars);
    result.value = timer - 1;
    result.carry = timer >= 1;
    result.overflow = false;

    if (timer <= 1) {
        CounterResult counter = land_and_strike(obj, vars, type_or_mask, ai_data_address, collision_address);
        result.value = AI_ATTACK_STEP_MOVE;
        result.carry = counter.flag_lhs >= counter.flag_rhs;
        result.overflow =
            (((counter.flag_lhs ^ counter.flag_rhs) & (counter.flag_lhs ^ (counter.flag_lhs - counter.flag_rhs))) >>
             31) != 0;
    }
    return result;
}

/* ai_chargeAndStrikeStep(r5 = attacker object, r7 = AI attack vars) */
Next ai_chargeAndStrikeStep(void) {
    ChargeStrikeResult_ai_chargeAndStrikeStep r =
        charge_and_strike_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R2, &R3, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_quakeAdjacentPanelsStep_80F32BC ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_aiAttack_quakeAdjacentPanelsStep_80F32BC(u32 magnitude,
                                                                                                u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

u32 check_current_panel_solid(BattleObject *obj);
void scan_adjacent_panels(BattleObject *object, u32 arg2, u32 arg4, u32 arg6);

/* aiAttack_quakeAdjacentPanelsStep_80F32BC: one frame of the quake attack's AI step. */

#define QUAKE_SHAKE_MODE         2    /* camera shake style */
#define QUAKE_SHAKE_FRAMES       0x14 /* camera shake length */
#define QUAKE_HIT_ELEMENT_ACTIVE 0x14 /* AttackStep while the boost counter is still running */
#define QUAKE_HIT_ELEMENT_ENDED  0x18 /* AttackStep once the quake has ended */

/* Quake already running: count StepTimer down. When it runs out, count AttackBoost2
 * down and pick the hit element from whether the boost counter just ran out. */
static QuakeStepResult quake_countdown(AIAttackVars *attackVars) {
    QuakeStepResult res;
    u32 timerBefore = attackVars->StepTimer;
    s32 timer = timerBefore - 1;

    attackVars->StepTimer = timer;
    res.value = timer;

    if (timer > 0) {
        res.cmp_a = timerBefore;
        res.cmp_b = 1;
        res.flag_nz_operand = timer;
        return res;
    }

    {
        u32 boostBefore = attackVars->AttackBoost2;
        s32 boostLeft = boostBefore - 1;
        u32 hit;

        attackVars->AttackBoost2 = boostLeft;
        if (boostLeft == 0) {
            hit = QUAKE_HIT_ELEMENT_ENDED;
        } else {
            hit = QUAKE_HIT_ELEMENT_ACTIVE;
        }

        attackVars->StepAndInitFlag = hit;

        res.value = hit;
        res.cmp_a = boostBefore;
        res.cmp_b = 1;
        res.flag_nz_operand = hit;
        return res;
    }
}

QuakeStepResult quake_adjacent_panels_step(AIAttackVars *attackVars, BattleObject *objectPtr) {
    QuakeStepResult res;
    BattleObject *object;

    if (attackVars->StepInitialized != 0) {
        return quake_countdown(attackVars);
    }

    attackVars->StepInitialized = AI_STEP_INITIALIZED;
    /* objectPtr is still u32 because of the caller in another file */
    object = objectPtr;

    if (check_current_panel_solid(object) == 0) {
        /* No solid panel under the object: the quake ends at once. */
        attackVars->StepAndInitFlag = QUAKE_HIT_ELEMENT_ENDED;
        res.value = QUAKE_HIT_ELEMENT_ENDED;
        res.cmp_a = 0;
        res.cmp_b = 1;
        res.flag_nz_operand = QUAKE_HIT_ELEMENT_ENDED;
        return res;
    }

    call_camera_initShakeEffect_80302a8_aiAttack_quakeAdjacentPanelsStep_80F32BC(QUAKE_SHAKE_MODE, QUAKE_SHAKE_FRAMES);

    {
        u32 hitElementFlags = attackVars->HitElementFlags;
        u32 cycles = attackVars->TimerOrCycles;
        u32 variant = attackVars->AttackVariant;
        u32 packed = variant | (cycles << 8);
        u32 damage = attackVars->DamageAndExtraDamage;
        u32 stepFrames;

        scan_adjacent_panels(object, hitElementFlags, packed, damage);

        /* Arm the countdown for the following frames. */
        stepFrames = attackVars->TimerOrCycles;
        attackVars->StepTimer = stepFrames;

        res.value = stepFrames;
        res.cmp_a = 0;
        res.cmp_b = 1;
        res.flag_nz_operand = stepFrames;
        return res;
    }
}

/* aiAttack_quakeAdjacentPanelsStep_80F32BC: inputs r5 (object), r7 (attack vars). */
Next aiAttack_quakeAdjacentPanelsStep_80F32BC(void) {
    u32 savedR4 = R4, savedR6 = R6;
    QuakeStepResult step = quake_adjacent_panels_step(G(AIAttackVars, R7), G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_attackLiftIntoAir ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool object_can_move(BattleObject *object);
typedef struct {
    u32 value;
    bool z;
    bool c;
    bool v;
} call_object_canMove_result;
/* generated wrapper: object_canMove calls its typed function object_can_move directly (C values, no guest registers) */
static inline call_object_canMove_result call_object_canMove_ai_attackLiftIntoAir(BattleObject *object) {
    bool result = object_can_move(object);
    return (call_object_canMove_result){0x5040, result == 0, false, false};
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 valid;
    bool c;
    bool v;
} call_object_isValidPanel_result_ai_attackLiftIntoAir;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_ai_attackLiftIntoAir call_object_isValidPanel_ai_attackLiftIntoAir(
    u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_ai_attackLiftIntoAir){
        result.valid, (u32)result.compared >= (u32)result.limit,
        ((((u32)result.compared ^ (u32)result.limit) &
          ((u32)result.compared ^ ((u32)result.compared - (u32)result.limit))) >>
         31) != 0};
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackLiftIntoAir(u32 flagBits, BattleObject *object) {
    return object_set_flag1(flagBits, object).flags;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_ai_attackLiftIntoAir(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

enum {
    /* How long the rise lasts; this is the lift itself, not an intro wait. */
    LIFT_FRAMES = 10,
    ATTACK_STEP_STRIKE = 8,                       /* next attack step once the lift is over */
    ATTACK_STEP_ABORT_ai_attackLiftIntoAir = 0x18 /* attack step when the lift cannot start */
};

/* Height gained per frame while lifting. */
#define AI_LIFT_Z_STEP (0x10u << 16)

/* Operands of an addition that produces a wanted carry/overflow pair. */
#define ADDEND_SIGN_BIT_ai_attackLiftIntoAir 0x80000000u
#define ADDEND_SIGN_BIT_PLUS_ONE             0x80000001u
#define ADDEND_MAX_POSITIVE                  0x7FFFFFFFu
#define ADDEND_ALL_ONES_ai_attackLiftIntoAir 0xFFFFFFFFu
#define ADDEND_WRAP_PAST_ZERO                2u

/* Build a result: the value and leftover word the step ends with, plus two
 * addends whose sum has the given carry and overflow. */
static AttackLiftResult attack_result_ai_attackLiftIntoAir(u32 value, bool carry, bool overflow) {
    u32 addendA;
    u32 addendB;

    if (carry) {
        addendA = overflow ? ADDEND_SIGN_BIT_ai_attackLiftIntoAir : ADDEND_ALL_ONES_ai_attackLiftIntoAir;
        addendB = overflow ? ADDEND_SIGN_BIT_PLUS_ONE : ADDEND_WRAP_PAST_ZERO;
    } else {
        addendA = overflow ? ADDEND_MAX_POSITIVE : 1u;
        addendB = 1u;
    }
    return (AttackLiftResult){value, addendA, addendB};
}

/* Lift phase: rise one step and count StepTimer down; when it runs out,
 * move on to the strike step. Carry is set unless the timer was already 0. */
static AttackLiftResult attack_lift_step(BattleObject *object, AIAttackVars *vars) {
    u32 timerBefore = vars->StepTimer;
    u32 timer = timerBefore - 1;
    bool carry = (timerBefore != 0);

    object->ZCoord = object->ZCoord + AI_LIFT_Z_STEP;
    vars->StepTimer = timer;

    if (timerBefore > 1) {
        return attack_result_ai_attackLiftIntoAir(timer, carry, false);
    }

    vars->StepAndInitFlag = ATTACK_STEP_STRIKE;
    return attack_result_ai_attackLiftIntoAir(ATTACK_STEP_STRIKE, carry, false);
}

/* The attack cannot start: switch to the abort step. */
static AttackLiftResult attack_fail(AIAttackVars *vars, bool carry, bool overflow) {
    vars->StepAndInitFlag = ATTACK_STEP_ABORT_ai_attackLiftIntoAir;
    return attack_result_ai_attackLiftIntoAir(ATTACK_STEP_ABORT_ai_attackLiftIntoAir, carry, overflow);
}

/* Start phase when StepInitialized is 0: lift the object if it can move and
 * the target panel is valid, otherwise fail. *flagWord is replaced by what
 * object_setFlag1 leaves behind; other paths leave it unchanged. */
AttackLiftResult attack_lift_into_air(BattleObject *object, AIAttackVars *vars, u32 *flagWord) {
    call_object_canMove_result can;
    call_object_isValidPanel_result_ai_attackLiftIntoAir valid;
    u32 cleared;
    BattleObject *target;
    u32 panelX;
    u32 panelY;

    if (vars->StepInitialized != 0) {
        return attack_lift_step(object, vars);
    }

    vars->StepInitialized = AI_STEP_INITIALIZED;

    can = call_object_canMove_ai_attackLiftIntoAir(object);
    if (can.z) {
        return attack_fail(vars, can.c, can.v);
    }

    /* The target test leaves carry and overflow as canMove set them. */
    target = vars->TargetObjectPtr;
    if (target == NULL) {
        return attack_fail(vars, can.c, can.v);
    }

    panelX = target->PanelX;
    panelY = target->PanelY;
    valid = call_object_isValidPanel_ai_attackLiftIntoAir(panelX, panelY);
    if (valid.valid == 0) {
        return attack_fail(vars, valid.c, valid.v);
    }

    vars->TargetPanelX = panelX;
    vars->TargetPanelY = panelY;
    *flagWord = call_object_setFlag1_ai_attackLiftIntoAir(OBJECT_FLAGS_CANNOT_SLIDE, object);
    cleared = call_object_clearCollisionRegion_ai_attackLiftIntoAir(object);

    vars->StepTimer = LIFT_FRAMES;
    /* Carry and overflow are those left by isValidPanel: the flag
     * setters and the clear that follow it do not change them. */
    return attack_result_ai_attackLiftIntoAir(LIFT_FRAMES, valid.c, valid.v);
}

/* ai_attackLiftIntoAir / ai_attackLiftIntoAir: r5 = object, r7 = AI attack vars. */
Next ai_attackLiftIntoAir(void) {
    u32 r2 = R2;
    AttackLiftResult res = attack_lift_into_air(G(BattleObject, R5), G(AIAttackVars, R7), &r2);
    RETURN_TO_CALLER();
}

/* ── ai_prepNoSlideAttack ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum { NO_SLIDE_WINDUP_FRAMES = 3, NO_SLIDE_ATTACK_STEP = 0x1C };

/* Prepare an attack during which the user cannot be slid.
 * First frame: block sliding, clear the collision region and start the wind-up.
 * Later frames: count the wind-up down, then set the attack step.
 * Carry and overflow change only on the countdown frames. */
NoSlideResult prep_no_slide_attack(AIAttackVars *attack_vars, BattleObject *battle_object, u32 leftover_word,
                                   u32 object_flags, bool carry, bool overflow) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        SetFlagResult flagged = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battle_object);
        clear_collision_region_object_clearCollisionRegion(battle_object);
        attack_vars->StepTimer = NO_SLIDE_WINDUP_FRAMES;
        return (NoSlideResult){NO_SLIDE_WINDUP_FRAMES, 0, flagged.flags, carry, overflow};
    }

    u32 timer = attack_vars->StepTimer;
    u32 frames_left = timer - 1;
    bool no_borrow = timer >= 1;
    bool signed_overflow = (((timer ^ 1) & (timer ^ frames_left)) >> 31) != 0;
    attack_vars->StepTimer = frames_left;
    if ((s32)frames_left > 0) {
        return (NoSlideResult){frames_left, leftover_word, object_flags, no_borrow, signed_overflow};
    }

    /* The original stores 16 bits at AttackStep: the low byte is the attack step
     * and the high byte, which is StepInitialized, ends up 0. */
    attack_vars->AttackStep = NO_SLIDE_ATTACK_STEP;
    attack_vars->StepInitialized = 0;
    return (NoSlideResult){NO_SLIDE_ATTACK_STEP, leftover_word, object_flags, no_borrow, signed_overflow};
}

Next ai_prepNoSlideAttack(void) {
    NoSlideResult res =
        prep_no_slide_attack(G(AIAttackVars, R7), G(BattleObject, R5), R1, R2, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_lungeOntoTargetPanels ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    LUNGE_HIT_MODIFIER_BASE_ai_lungeOntoTargetPanels = 3,
    LUNGE_SELF_COLLISION_TYPE_ai_lungeOntoTargetPanels = 0x10,
    LUNGE_TARGET_COLLISION_TYPE_ai_lungeOntoTargetPanels = 2,
    LUNGE_COLLISION_REGION = 1,
    LUNGE_CLEARED_OBJECT_FLAG = 0x40,
    LUNGE_EXPIRED_ATTACK_STEP = 0x20
};

/* ai_lungeOntoTargetPanels: 080F3396-080F33FE, bn6f.
 *
 * StepInitialized == 0 (first step): start the lunge. Move the object onto its future panels,
 * refresh the collision data, and set the step timer.
 * Otherwise: count the step timer down. When it runs out, set the attack step.
 *
 * Returns the step value the original ends on, the operands of a compare that yields the
 * original's flags for that value, and the collision data and object flags it leaves behind.
 * The last two are unchanged while counting down. */

LungeResult lunge_onto_target_panels(BattleObject *object, AIAttackVars *attackVars, u32 collisionData,
                                     u32 objectFlags) {
    LungeResult res;
    bool carry;

    res.collisionData = collisionData;
    res.objectFlags = objectFlags;

    if (attackVars->StepInitialized == 0) {
        /* First step: start the lunge. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;

        /* Snap the object onto its future panels. */
        u8 futureX = object->FuturePanelX;
        u8 futureY = object->FuturePanelY;
        object->PanelX = futureX;
        object->PanelY = futureY;

        remove_panel_reserve(futureX, futureY, (uintptr_t)object);
        set_coordinates_from_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);
        update_collision_data(object, LUNGE_HIT_MODIFIER_BASE_ai_lungeOntoTargetPanels,
                              LUNGE_SELF_COLLISION_TYPE_ai_lungeOntoTargetPanels,
                              LUNGE_TARGET_COLLISION_TYPE_ai_lungeOntoTargetPanels);

        /* Copy the damage/stamina disabler into the collision data (low halfword and low byte). */
        u32 disabler = object->DamageAndStaminaDamageCounterDisabler;
        CollisionData *collision = object->CollisionDataPtr;
        collision->SelfDamage = disabler;
        collision->StaminaDamageCounterDisabler = disabler;

        set_collision_region_object_setCollisionRegion(object, LUNGE_COLLISION_REGION);
        clear_object_flags(LUNGE_CLEARED_OBJECT_FLAG, object);
        object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
        ObjectFlagsResult cleared = clear_object_flags(1u << 22, object);

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;

        res.value = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
        res.collisionData = cleared.collision_data;
        res.objectFlags = cleared.flags;
        carry = false;
    } else {
        /* Lunge in progress: count the step timer down. */
        u32 oldTimer = attackVars->StepTimer;
        s32 stepTimer = oldTimer - 1;
        attackVars->StepTimer = stepTimer;
        carry = oldTimer != 0;

        if (stepTimer > 0) {
            res.value = stepTimer;
        } else {
            /* Timer expired: flag the attack step. */
            attackVars->StepAndInitFlag = LUNGE_EXPIRED_ATTACK_STEP;
            res.value = LUNGE_EXPIRED_ATTACK_STEP;
        }
    }

    /* Both compares give the step value without overflow; only the first sets carry. */
    res.compareLeft = carry ? res.value : 0;
    res.compareRight = carry ? 0 : 0u - res.value;
    return res;
}

/* Thin adapter: r5 = battle object, r7 = AI attack vars. */
Next ai_lungeOntoTargetPanels(void) {
    u32 return_addr = LR, saved_r4 = R4, saved_r6 = R6;
    LungeResult res = lunge_onto_target_panels(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2);
    R0 = res.value;
    R1 = res.collisionData, R2 = res.objectFlags;
    R4 = saved_r4, R6 = saved_r6;
    LR = return_addr;
    SET_FLAGS_CMP(res.compareLeft, res.compareRight);
    RETURN_TO_CALLER();
}

/* ── aiAttack_holdAnim14ThenExit_80F3400 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Animation played while this attack is held, and the value that marks it as started. */
#define ATTACK_HOLD_ANIM 0x14
/* Bit 31 of a 32-bit value: its sign bit when read as s32. */
#define S32_SIGN_BIT 0x80000000u
/* Largest positive s32 value. */
#define S32_MAX_VALUE_sub_80F3400 0x7FFFFFFFu
/* All 32 bits set: the u32 value -1. */
#define U32_ALL_BITS 0xFFFFFFFFu

/* Package the results and the final flags so the adapter can set them the same way on every path. */
static AttackHoldResult attack_hold_result(u32 value, ExitAttackResult leftovers, u32 nz_value, bool carry,
                                           bool overflow) {
    AttackHoldResult result;
    result.value = value;
    result.leftovers = leftovers;
    result.nz_value = nz_value;
    if (carry) {
        result.add_lhs = overflow ? S32_SIGN_BIT : U32_ALL_BITS;
        result.add_rhs = overflow ? S32_SIGN_BIT : 1;
    } else {
        result.add_lhs = overflow ? S32_MAX_VALUE_sub_80F3400 : 0;
        result.add_rhs = overflow ? 1 : 0;
    }
    return result;
}

/* Hold the attack pose for AttackDuration frames, then leave the attack state.
 * StepInitialized is used here as the "pose already started" marker. */
AttackHoldResult update_attack_hold(BattleObject *object, AIAttackVars *attack_vars, u32 exit_info, u32 object_flags,
                                    u32 ai_data, bool carry, bool overflow) {
    /* The values passed in, in the field order of the exit result (carry and keep mask unused). */
    ExitAttackResult unchanged = {exit_info, 0, 0, object_flags, ai_data};

    if (attack_vars->StepInitialized == 0) {
        /* First frame: start the animation and the countdown. C/V are left as on entry. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = ATTACK_HOLD_ANIM;
        u32 duration = attack_vars->AttackDuration;
        attack_vars->StepTimer = duration;
        return attack_hold_result(duration, unchanged, ATTACK_HOLD_ANIM, carry, overflow);
    }

    u32 timer = attack_vars->StepTimer;
    u32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;
    if ((s32)remaining > 0) {
        /* Still holding: flags are those of the countdown subtraction. */
        return attack_hold_result(remaining, unchanged, remaining, timer >= 1, false);
    }

    /* Time is up: reset the animation and exit. */
    object->CurAnim = 0;
    ExitAttackResult exit_state = exit_attack_state_object_exitAttackState(object);
    bool exit_carry = exit_state.carry != 0;
    exit_state.object_flags |= object_flags & exit_state.keep_mask;
    exit_state.ai_data |= ai_data & exit_state.keep_mask;
    return attack_hold_result(0, exit_state, 0, exit_carry, false);
}

/* Adapter for aiAttack_holdAnim14ThenExit_80F3400: battle object and attack vars in; result values and flags out.
 * The entry values are passed on because some paths leave them unchanged. */
Next aiAttack_holdAnim14ThenExit_80F3400(void) {
    AttackHoldResult result =
        update_attack_hold(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_80F3428 ── */
void init_attack_vars_aiAttack_resetAttackVars_80F3460(AIAttackVars *attackVars);
void ai_attack_step_target_panel(BattleObject *object, AIAttackVars *attack);
CommitStepResult_ai_attackCommitStepMove commit_step_move(BattleObject *battleObj, AIAttackVars *attackVars,
                                                          CollisionPanelsResult *panels);
u32 attack_step_substep_hit_branch(BattleObject *battle_object, AIAttackVars *attack_vars);
AttackTickResult_sub_80F3546 charge_attack_tick(BattleObject *object, AIAttackVars *vars, u32 highlight_value,
                                                u32 *shifted_cycles);
void row_sweep_step(BattleObject *battleObj, AIAttackVars *attackVars);
void update_row_attack(BattleObject *object, AIAttackVars *attackVars, u32 *blinkPeriods);
void attack_cycle_strikes(AIAttackVars *attack);
void tick_duration_or_exit(BattleObject *object, AIAttackVars *attack);

/* AttackStep values (byte offsets into the handler table) */
enum {
    ROW_ATTACK_RESET = 0,
    ROW_ATTACK_TARGET = 4,
    ROW_ATTACK_MOVE = 8,
    ROW_ATTACK_BRANCH = 0xC,
    ROW_ATTACK_CHARGE = 0x10,
    ROW_ATTACK_SWEEP = 0x14,
    ROW_ATTACK_WIND_UP = 0x18,
    ROW_ATTACK_CYCLE = 0x1C,
    ROW_ATTACK_DURATION = 0x20
};

/* Runs the current step of an attack that moves to a panel and sweeps the rows. */
static void dispatch_row_sweep_attack_step(BattleObject *object, AIAttackVars *vars) {
    switch (vars->AttackStep) {
    case ROW_ATTACK_RESET:
        init_attack_vars_aiAttack_resetAttackVars_80F3460(vars);
        break;
    case ROW_ATTACK_TARGET:
        ai_attack_step_target_panel(object, vars);
        break;
    case ROW_ATTACK_MOVE: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        commit_step_move(object, vars, &panels);
        break;
    }
    case ROW_ATTACK_BRANCH:
        attack_step_substep_hit_branch(object, vars);
        break;
    case ROW_ATTACK_CHARGE: {
        u32 blink_cycles;
        charge_attack_tick(object, vars, 0, &blink_cycles);
        break;
    }
    case ROW_ATTACK_SWEEP:
        row_sweep_step(object, vars);
        break;
    case ROW_ATTACK_WIND_UP: {
        u32 blink_periods;
        update_row_attack(object, vars, &blink_periods);
        break;
    }
    case ROW_ATTACK_CYCLE:
        attack_cycle_strikes(vars);
        break;
    case ROW_ATTACK_DURATION:
        tick_duration_or_exit(object, vars);
        break;
    default: /* past the handler table */
        break;
    }
}

/* aiAttack_dispatchHitElementHandler_80F3428(r5 = battle object), r7 = AI attack vars */
Next aiAttack_dispatchHitElementHandler_80F3428(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    dispatch_row_sweep_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_resetAttackVars_80F3460 ── */
/* Reset an AI attack's working variables before the attack starts: restart at the first sub-step,
 * clear the target panel and set the attack step field to 4. */
void init_attack_vars_aiAttack_resetAttackVars_80F3460(AIAttackVars *attackVars) {
    const u32 hitElement = 4;

    attackVars->SubStepIndex = 0;
    attackVars->TargetPanelX = 0;
    attackVars->TargetPanelY = 0;
    attackVars->StepAndInitFlag = hitElement;
}

Next aiAttack_resetAttackVars_80F3460(void) {
    init_attack_vars_aiAttack_resetAttackVars_80F3460(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTargetPanel ── */
AiPanelPosition choose_ai_target_panel_with(u32 argument, u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                            BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Next step of an attack that repeats: let the panel chooser pick the next panel, reserve it and, from the second time on, show
 * it with the object that ScratchObjects points to. Without a panel, the attack goes to its hit step. */
void ai_attack_step_target_panel(BattleObject *object, AIAttackVars *attack) {
    attack->SubStepIndex++;
    if (object_can_move(object)) {
        const Rec_byte_80F34DC *panelFlags = &byte_80F34DC[object->Alliance];
        AiPanelPosition panel = choose_ai_target_panel_with(attack->SubStepIndex, (uintptr_t)attack->TargetObjectPtr,
                                                            attack->PanelChooseCallback, panelFlags->unk_00,
                                                            panelFlags->unk_04, object, attack);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
            attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
            if (attack->SubStepIndex > 1) {
                BattleObject *panelMarker = *attack->ScratchObjects;
                if (panelMarker != NULL) {
                    panelMarker->PhaseInitialized = 1;
                    panelMarker->Param3 = object->FuturePanelX;
                    panelMarker->Param4 = object->FuturePanelY;
                }
            }
            return;
        }
    }
    attack->StepAndInitFlag = AI_ATTACK_STEP_HIT;
}

Next ai_attackStepTargetPanel(void) {
    ai_attack_step_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackCommitStepMove ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackCommitStepMove(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackCommitStepMove(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Attack step armed when the attack commits its move. AI_ATTACK_STEP_INTRO has the same
 * value but names an intro phase, not a attack step, so it does not apply here. */
enum { AI_ATTACK_STEP_AFTER_MOVE = 0xC };

/* ai_attackCommitStepMove (080F34EC): count down the attack's step timer. While it is
 * still running (timer > 1 before the decrement) nothing else happens. When it expires,
 * snap the attacker onto its target panel, commit the panel reservation, and arm the
 * next step and attack step. */
CommitStepResult_ai_attackCommitStepMove commit_step_move(BattleObject *battleObj, AIAttackVars *attackVars,
                                                          CollisionPanelsResult *panels) {
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer > 0) {
        return (CommitStepResult_ai_attackCommitStepMove){timer, true};
    }

    /* Timer expired: move the attacker onto its target panel and commit it. */
    battleObj->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 futureX = battleObj->FuturePanelX;
    u8 futureY = battleObj->FuturePanelY;
    battleObj->PanelX = futureX;
    battleObj->PanelY = futureY;

    call_object_removePanelReserve_ai_attackCommitStepMove(futureX, futureY, (uintptr_t)battleObj);
    call_object_setCoordinatesFromPanels_ai_attackCommitStepMove(battleObj);
    *panels = update_collision_panels_object_updateCollisionPanels(battleObj);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
    /* The original stores 16 bits at AttackStep, so the next byte (StepInitialized) is cleared too. */
    attackVars->AttackStep = AI_ATTACK_STEP_AFTER_MOVE;
    attackVars->StepInitialized = 0;

    return (CommitStepResult_ai_attackCommitStepMove){AI_ATTACK_STEP_AFTER_MOVE, false};
}

/* ai_attackCommitStepMove(r5 = battle object, r7 = attack vars) -> r0, nz, c, v
 * While counting down, the decrement leaves C set and V clear; after a commit both stay
 * as the callees left them. */
Next ai_attackCommitStepMove(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 entry_r4 = R4, entry_r6 = R6;
    CommitStepResult_ai_attackCommitStepMove res = commit_step_move(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = res.value;
    SET_FLAGS_NZ(R0);
    cpu.c = res.stillCounting | (panels.step_size >= 2), cpu.v = !res.stillCounting & OVERFLOW_FLAG();
    R4 = entry_r4, R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepSubstepHitBranch ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    /* ObjectFlags1 bit cleared when the hit step starts (bit 6). */
    OBJECT_FLAG_CLEARED_AT_HIT = 1 << 6,
    /* Attack step written to the attack vars for each substep range. */
    ATTACK_STEP_FIRST_SUBSTEPS = 0x10,
    ATTACK_STEP_LATER_SUBSTEPS = 0x18,
};

/* Result of one tick of the hit-branch step. value: the step's result value. collision_data, flags:
 * what setting the moving flag returned, or the incoming values while the timer is still running. */

/* Ticks the step timer. When it runs out, stops the animation, starts the
 * moving flag, and picks the attack step from the substep index. */
u32 attack_step_substep_hit_branch(BattleObject *battle_object, AIAttackVars *attack_vars) {
    u16 timer_before = attack_vars->StepTimer;
    u32 result;

    attack_vars->StepTimer = timer_before - 1;

    if (timer_before > 1) {
        /* Timer still running: the flags come from the decrement. */
        result = timer_before - 1;
        return result;
    }

    battle_object->CurAnim = 0;
    clear_object_flags(OBJECT_FLAG_CLEARED_AT_HIT, battle_object);

    {
        object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_object);
    }

    {
        u32 sub_step = attack_vars->SubStepIndex;

        if (sub_step <= 1) {
            result = ATTACK_STEP_FIRST_SUBSTEPS;
        } else {
            result = ATTACK_STEP_LATER_SUBSTEPS;
        }

        /* The original stores a halfword: the low byte is AttackStep and the
         * high byte, StepInitialized, is written as 0. */
        attack_vars->AttackStep = result;
        attack_vars->StepInitialized = 0;
    }
    return result;
}

Next ai_attackStepSubstepHitBranch(void) {
    u32 result = attack_step_substep_hit_branch(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeRowHighlightStep_80F3546 ── */
u32 highlight_row_panels(BattleObject *battleObject);

/* aiAttack_chargeRowHighlightStep_80F3546: one tick of a charge-up attack. */

enum {
    CHARGE_DONE_ATTACK_STEP_sub_80F3546 = 0x14, /* attack step set when the step timer runs out */
};

/* shifted_cycles receives the charge counter divided by 8 on ticks without a highlight;
 * on highlight ticks it is left as the highlight call leaves it. */
AttackTickResult_sub_80F3546 charge_attack_tick(BattleObject *object, AIAttackVars *vars, u32 highlight_value,
                                                u32 *shifted_cycles) {
    if (vars->StepInitialized == 0) {
        /* First tick: start the charge animation and timers. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_WAIT_TIMER;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        vars->ChargeCycles = 0;
    } else {
        /* Count the step timer down; when it runs out, set the attack step
         * and clear the step-initialized flag (the next byte). */
        s32 timer = vars->StepTimer - 1;
        vars->StepTimer = timer;
        if (timer <= 0) {
            vars->AttackStep = CHARGE_DONE_ATTACK_STEP_sub_80F3546;
            vars->StepInitialized = 0;
        }
    }

    /* Every tick advances the charge counter. */
    u32 cycles = vars->ChargeCycles + 1;
    vars->ChargeCycles = cycles;

    /* The row panels are highlighted while bit 2 of the counter is clear. */
    if ((cycles >> 2) & 1) {
        u32 shifted = cycles >> 3;
        *shifted_cycles = shifted;
        return (AttackTickResult_sub_80F3546){highlight_value, shifted};
    }
    return (AttackTickResult_sub_80F3546){highlight_row_panels(object), 0};
}

Next aiAttack_chargeRowHighlightStep_80F3546(void) {
    AttackTickResult_sub_80F3546 result = charge_attack_tick(G(BattleObject, R5), G(AIAttackVars, R7), R6, &R0);
    R6 = result.highlight_value;
    SET_FLAGS_CMP(result.zero_test, 0);
    RETURN_TO_CALLER();
}

/* ── ai_stepRowAttackSweep ── */
/* ai_stepRowAttackSweep (0x080F357C): one frame of the row attack sweep. */

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
SpawnChildRegs_battleObject_spawnChildOnPanel_80C8F74 spawn_child_object_sub_80C8F74(u32 panelX, u32 panelY,
                                                                                     u32 element, u32 spawnArg3,
                                                                                     u32 spawnArg4,
                                                                                     BattleObject *parent, u32 damage,
                                                                                     u32 *ownerSlot);
RowHighlight highlight_row_from_side(BattleObject *battleObject);

enum {
    SWEEP_COUNTER_TIME = 0x1E,      /* counter time set when the sweep starts */
    SWEEP_START_TIMER = 0x12,       /* step timer at the start of the sweep */
    SWEEP_FIRE_TIMER = 10,          /* step timer value at which the attack object spawns */
    SWEEP_COLUMN_ALLIANCE_0 = 6,    /* spawn column for alliance 0 */
    SWEEP_COLUMN_OTHER_ALLIANCE = 1 /* spawn column for the other alliance */
};

void row_sweep_step(BattleObject *battleObj, AIAttackVars *attackVars) {
    u32 chargeCycles;

    if (attackVars->StepInitialized == 0) {
        /* First frame: start the sweep and switch to the sweep animation. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_COLUMN_ATTACK;
        set_counter_time(SWEEP_COUNTER_TIME, battleObj, 0);
        attackVars->StepTimer = SWEEP_START_TIMER;
    } else {
        /* Count the step timer down. */
        s32 stepTimer = attackVars->StepTimer - 1;
        attackVars->StepTimer = stepTimer;

        if (stepTimer == SWEEP_FIRE_TIMER) {
            /* Spawn the sweep attack object on the object's row. */
            u32 spawnColumn = (battleObj->Alliance == 0) ? SWEEP_COLUMN_ALLIANCE_0 : SWEEP_COLUMN_OTHER_ALLIANCE;
            u32 panelY = battleObj->PanelY;
            u32 element = attackVars->HitElementFlags;
            u32 timerShifted = attackVars->TimerOrCycles << 8;
            u32 variantAndTimer = attackVars->AttackVariant | timerShifted;
            u32 damage = attackVars->DamageAndExtraDamage;
            u32 *ownerSlot = attackVars->ScratchWords;

            spawn_child_object_sub_80C8F74(spawnColumn, panelY, element, timerShifted, variantAndTimer, battleObj,
                                           damage, ownerSlot);
            battleObj->CurAnim = CUR_ANIM_COUNTDOWN;
        } else if (stepTimer <= 0) {
            /* Timer ran out: move on to the next attack step. */
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
        }
    }

    /* Advance the charge counter. */
    chargeCycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = chargeCycles;

    /* Highlight the row panels while bit 2 of the counter is clear, so the warning flashes. */
    if (((chargeCycles >> 2) & 1) == 0) {
        highlight_row_from_side(battleObj);
    }
}

/* ai_stepRowAttackSweep(r5 = battle object, r7 = attack vars, r6 = entry r6) */
Next ai_stepRowAttackSweep(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR7 = R7;
    row_sweep_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = entryR4, R5 = entryR5, R7 = entryR7; /* preserved registers */
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupRowHighlightStep_80F35E4 ── */
u32 highlight_row_panels(BattleObject *battleObject);

enum {
    SETUP_FRAMES = 0x26,
    MID_ANIM_TIME_LEFT = 8,
    ANIM_WINDUP = 0xF,
    ANIM_MIDDLE = 0x15,
    ANIM_FINISH = 0x10,
    FINISH_ATTACK_STEP = 0x1C,
    BLINK_OFF_BIT = 4
};

/* One frame of an attack: set up on the first frame, then count down the step
 * timer and switch animations, flashing the row panels 4 frames out of every 8.
 * blinkPeriods receives the number of whole 8-frame blink periods so far; the
 * row highlight may overwrite it. */
void update_row_attack(BattleObject *object, AIAttackVars *attackVars, u32 *blinkPeriods) {
    /* StepInitialized doubles as the "already set up" marker. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = ANIM_WINDUP;
        attackVars->StepTimer = SETUP_FRAMES;
    } else {
        s32 timeLeft = attackVars->StepTimer - 1;
        attackVars->StepTimer = timeLeft;

        if (timeLeft == MID_ANIM_TIME_LEFT) {
            object->CurAnim = ANIM_MIDDLE;
        } else if (timeLeft <= 0) {
            object->CurAnim = ANIM_FINISH;
            attackVars->StepAndInitFlag = FINISH_ATTACK_STEP;
        }
    }

    u32 cycles = attackVars->ChargeCycles + 1;
    attackVars->ChargeCycles = cycles;

    u32 periods = cycles >> 3;
    *blinkPeriods = periods;

    if (!(cycles & BLINK_OFF_BIT)) {
        /* On half of the blink: highlight the row this frame. */
        highlight_row_panels(object);
    }
}

Next aiAttack_windupRowHighlightStep_80F35E4(void) {
    update_row_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R0);
    RETURN_TO_CALLER();
}

/* ── ai_attackCycleStrikes ── */
enum {
    STRIKE_CYCLE_NEXT_STEP = 4, /* step while strikes remain */
    STRIKE_CYCLE_DONE = 0x20,   /* step once none remain */
    STRIKE_OBJECT_ARMED = 2,    /* the strike object's PhaseInitialized, when armed */
    STRIKE_OBJECT_LATE = 3      /* and when the timer runs out */
};

/* Count down the strike timer; when it runs out, tell the strike object and use up one strike. */
static void tick_strike_timer(AIAttackVars *attack) {
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left > 0) {
        return;
    }
    BattleObject *strike = *attack->ScratchObjects;
    if (strike != NULL) {
        strike->PhaseInitialized = STRIKE_OBJECT_LATE;
    }
    attack->StepAndInitFlag = --attack->AttackBoost2 != 0 ? STRIKE_CYCLE_NEXT_STEP : STRIKE_CYCLE_DONE;
}

/* One strike cycle step: wait until the strike object is idle, arm it and start the strike timer. The object is the
 * one in the slot that the scratch variable points at; without one, the cycle is over. */
void attack_cycle_strikes(AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        tick_strike_timer(attack);
        return;
    }
    BattleObject *strike = *attack->ScratchObjects;
    if (strike == NULL) {
        attack->StepAndInitFlag = STRIKE_CYCLE_DONE;
        return;
    }
    if (strike->CurAction != 0) {
        return;
    }
    attack->StepTimer = attack->TimerOrCycles;
    strike->PhaseInitialized = STRIKE_OBJECT_ARMED;
    attack->StepInitialized = AI_STEP_INITIALIZED;
}

/* ai_attackCycleStrikes(r7 = attack vars) */
Next ai_attackCycleStrikes(void) {
    attack_cycle_strikes(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickDurationOrExit_80F367E ── */
/* Last step of an attack: the object goes back to its idle animation and waits for the duration of the attack. Then it leaves the attack state. */
void tick_duration_or_exit(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attack->StepTimer = attack->AttackDuration;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        exit_attack_state_object_exitAttackState(object);
    }
}

/* aiAttack_tickDurationOrExit_80F367E(r5 = battle object, r7 = attack vars) */
Next aiAttack_tickDurationOrExit_80F367E(void) {
    tick_duration_or_exit(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelPreferOtherRows_80F36A2 ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
s32 scan_panels_filtered(u32 ignore_row, u32 wanted_set, u32 wanted_clear, u8 *panel_list);
u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out, u32 *second_result);
PositiveRngResult step_positive_rng(void);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

/* A panel list entry is (column | row << 4). */
enum {
    PANEL_ENTRY_COLUMN_MASK_battle_pickRandomPanelPreferOtherRows_80F36A2 = 7,
    PANEL_ENTRY_ROW_SHIFT = 4,
    RESERVED_PICK_LIST_SIZE = 0x24
};

/* The picked panel, and the panel index the released reservation was looked up at. */
typedef struct {
    u32 column; /* 0 if no panel was found */
    u32 row;    /* not meaningful if no panel was found */
    u32 checked_index;
} PanelPick_battle_pickRandomPanelPreferOtherRows_80F36A2;

/* Pick a random filtered panel outside the row of search_obj, or in that row if
 * there is none outside it. A reservation of the owner's panel is attempted
 * first and released afterwards. */
static PanelPick_battle_pickRandomPanelPreferOtherRows_80F36A2 pick_panel_preferring_other_rows(
    BattleObject *search_obj, u32 wanted_set, u32 wanted_clear, BattleObject *owner) {
    u8 panel_list[RESERVED_PICK_LIST_SIZE];
    PanelPick_battle_pickRandomPanelPreferOtherRows_80F36A2 picked;
    u32 row_search_second = 0;
    u32 count;

    /* Reserve the owner's panel first. */
    reserve_panel(owner->PanelX, owner->PanelY, (ObjectHeader *)owner);

    /* Search the other rows first, then the object's own row if that gave nothing. */
    count = scan_panels_filtered(search_obj->PanelY, wanted_set, wanted_clear, panel_list);
    if (count == 0) {
        count =
            get_panels_in_row_filtered(search_obj->PanelY, wanted_set, wanted_clear, panel_list, &row_search_second);
    }

    if (count == 0) {
        /* Nothing found: the row is the row search's leftover, which the
         * caller reads after later calls. */
        picked.column = 0;
        picked.row = row_search_second;
    } else {
        /* Pick a random entry from the list and split its bits. The RNG value
         * is non-negative, so % matches the BIOS Div remainder. */
        u32 slot = step_positive_rng().value % count;
        u32 entry = panel_list[slot];
        picked.column = entry & PANEL_ENTRY_COLUMN_MASK_battle_pickRandomPanelPreferOtherRows_80F36A2;
        picked.row = entry >> PANEL_ENTRY_ROW_SHIFT;
    }

    /* Release the owner's reservation. */
    RemovePanelReserveOutcome reserve_outcome =
        release_panel_reservation(owner->PanelX, owner->PanelY, (uintptr_t)owner);
    picked.checked_index = reserve_outcome.checkedIndex;
    return picked;
}

/* battle_pickRandomPanelPreferOtherRows_80F36A2(r0 = search obj, r2 = wanted set, r3 = wanted clear, r5 = owner) -> r0, r1, r3 */
Next battle_pickRandomPanelPreferOtherRows_80F36A2(void) {
    PanelPick_battle_pickRandomPanelPreferOtherRows_80F36A2 picked =
        pick_panel_preferring_other_rows(G(BattleObject, R0), R2, R3, G(BattleObject, R5));
    R0 = picked.column;
    R1 = picked.row;
    R3 = picked.checked_index;
    RETURN_TO_CALLER();
}

/* ── object_checkTargetColumnPanels ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
FrontDirection front_direction_of(BattleObject *obj);

/* object_checkTargetColumnPanels (0x080F3704): checks the panels that a target
 * column needs. The column and row come from the table entry for the object's
 * alliance. The check runs on the target panel, the panels above and below it,
 * and the panel one column toward the object's front. Gives column 0 if no
 * check matches, otherwise the (column, row) of the first matching panel. */

enum {
    TARGET_ENTRY_SIZE = 2 /* bytes per table entry: column, row */
};

typedef struct {
    u32 column;    /* column of the matching panel, or 0 if none matched */
    u32 row;       /* row of the last panel checked */
    bool carry;    /* carry of the last panel check */
    bool overflow; /* overflow of the last panel check */
} TargetColumnResult;

/* Builds the outcome, taking carry and overflow from the compare that ended the last panel check. */
static TargetColumnResult target_column_outcome(u32 column, u32 row,
                                                PanelCheckResult_object_checkPanelParameters check) {
    u32 lhs = check.cmp_lhs;
    u32 rhs = check.cmp_rhs;
    TargetColumnResult outcome = {
        column,
        row,
        lhs >= rhs,
        (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0,
    };
    return outcome;
}

/* checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static TargetColumnResult check_target_column_panels(u32 wanted_set, u32 wanted_clear, BattleObject *object,
                                                     u32 *checked_index) {
    /* Table entry (column, row) for this object's alliance. */
    u32 offset = object->Alliance * TARGET_ENTRY_SIZE;
    u32 column = dword_80F3780[offset];
    u32 row = dword_80F3780[offset + 1];
    PanelCheckResult_object_checkPanelParameters check;

    /* Target panel. */
    check = test_panel_with_checked_index(column, row, wanted_set, wanted_clear, checked_index).check;
    if (check.result != 0) {
        return target_column_outcome(column, row, check);
    }

    /* Panel above. */
    check = test_panel_with_checked_index(column, row - 1, wanted_set, wanted_clear, checked_index).check;
    if (check.result != 0) {
        return target_column_outcome(column, row - 1, check);
    }

    /* Panel below. */
    check = test_panel_with_checked_index(column, row + 1, wanted_set, wanted_clear, checked_index).check;
    if (check.result != 0) {
        return target_column_outcome(column, row + 1, check);
    }

    /* Panel in front of the target, in the object's facing direction. */
    u32 front_column = front_direction_of(object).facing_multiplier + column;
    check = test_panel_with_checked_index(front_column, row, wanted_set, wanted_clear, checked_index).check;
    if (check.result != 0) {
        return target_column_outcome(front_column, row, check);
    }

    /* All clear. */
    return target_column_outcome(0, row, check);
}

Next object_checkTargetColumnPanels(void) {
    TargetColumnResult result = check_target_column_panels(R2, R3, G(BattleObject, R5), &R3);
    R0 = result.column;
    R1 = result.row;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_pickFilteredPanel ── */
#define KEEP_ALL_BITS_object_pickFilteredPanel 0xFFFFFFFF

/* object_pickFilteredPanel: pick one panel of the object's row that passes the filter.
 * With mode 0 a random filtered panel of the row is picked; otherwise the panel column of the
 * second object, in the row of the first, is checked against the panel flag filter. */

u32 get_panels_in_row_filtered_with_checked_index(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out,
                                                  u32 *second_result, u32 *checked_index);
PositiveRngResult step_positive_rng(void);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

enum {
    PANEL_LIST_SIZE_object_pickFilteredPanel = 24, /* bytes reserved for the list of filtered panels */
    PANEL_X_MASK = 7,                              /* a listed panel holds x in its low bits ... */
    PANEL_Y_SHIFT = 4                              /* ... and y in its high nibble */
};

typedef struct {
    u32 x; /* column of the picked panel, 0 if none */
    u32 y;
    u32 callee_keep_mask; /* all ones: the two values below are zero and the callee's leftovers stay */
    u32 quotient_size;    /* size of the draw's quotient after a random draw */
    bool carry;
    bool overflow;
} PickResult_object_pickFilteredPanel;

/* Mode 0: pick at random among the filtered panels of the row. */
static PickResult_object_pickFilteredPanel pick_random_filtered_panel(BattleObject *row_owner, u32 required_flags,
                                                                      u32 forbidden_flags, u32 *checked_index) {
    PickResult_object_pickFilteredPanel out;
    u8 panels[PANEL_LIST_SIZE_object_pickFilteredPanel];
    u32 second_result;
    u32 found = get_panels_in_row_filtered_with_checked_index(row_owner->PanelY, required_flags, forbidden_flags,
                                                              panels, &second_result, checked_index);

    out.y = second_result;
    out.callee_keep_mask = KEEP_ALL_BITS_object_pickFilteredPanel;
    out.quotient_size = 0;
    out.carry = false;
    out.overflow = false;
    if (found == 0) {
        out.x = 0; /* no filtered panel */
        return out;
    }

    PositiveRngResult rng = step_positive_rng();
    *checked_index = rng.seed_sign;
    s32 draw = rng.value;
    s32 count = found;
    s32 quotient = draw / count; /* truncating, as the BIOS division */
    s32 remainder = draw % count;

    u32 panel = panels[remainder];
    out.x = panel & PANEL_X_MASK;
    out.y = panel >> PANEL_Y_SHIFT;
    out.callee_keep_mask = 0;
    out.quotient_size = quotient < 0 ? -quotient : quotient;
    /* signed overflow of the RNG step's addition is still set */
    out.overflow = ((~(rng.flag_lhs ^ rng.flag_rhs) & (rng.flag_lhs ^ (rng.flag_lhs + rng.flag_rhs))) >> 31) != 0;
    return out;
}

/* Other modes: check the given panel position against the filter. */
static PickResult_object_pickFilteredPanel check_given_panel(BattleObject *panel_owner, BattleObject *row_owner,
                                                             u32 required_flags, u32 forbidden_flags,
                                                             u32 *checked_index) {
    PickResult_object_pickFilteredPanel out;
    u32 panel_x = panel_owner->PanelX;
    u32 row = row_owner->PanelY;
    PanelCheckResult_object_checkPanelParameters check =
        test_panel_with_checked_index(panel_x, row, required_flags, forbidden_flags, checked_index).check;

    if (check.result != 0) {
        out.x = panel_x; /* accepted */
    } else {
        out.x = 0; /* rejected */
    }
    out.y = row;
    out.callee_keep_mask = KEEP_ALL_BITS_object_pickFilteredPanel;
    out.quotient_size = 0;
    out.carry = check.cmp_lhs >= check.cmp_rhs;
    out.overflow = (((check.cmp_lhs ^ check.cmp_rhs) & (check.cmp_lhs ^ (check.cmp_lhs - check.cmp_rhs))) >> 31) != 0;
    return out;
}

/* checked_index is set by the last of these calls: step_positive_rng, check_panel_flags; it stays as it is when there is none. */
static PickResult_object_pickFilteredPanel pick_filtered_panel(BattleObject *row_owner, u32 required_flags,
                                                               u32 forbidden_flags, u32 mode, BattleObject *panel_owner,
                                                               u32 *checked_index) {
    if (mode == 0) {
        return pick_random_filtered_panel(row_owner, required_flags, forbidden_flags, checked_index);
    }
    return check_given_panel(panel_owner, row_owner, required_flags, forbidden_flags, checked_index);
}

/* Thin adapter: one typed call, register and flag writes, return. */
Next object_pickFilteredPanel(void) {
    PickResult_object_pickFilteredPanel res =
        pick_filtered_panel(G(BattleObject, R0), R2, R3, R4, G(BattleObject, R5), &R3);
    R0 = res.x, R1 = res.y;
    R3 = (R3 & res.callee_keep_mask) | res.quotient_size;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_scanAdjacentPanels ── */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
SpawnType3ChildResult spawn_type3_child(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                        BattleObject *parent, u32 damage);

enum {
    ADJACENT_PANEL_COUNT = 4,                      /* left, right, up, down */
    OFFSET_PAIR_SIZE = 2,                          /* each neighbour is a (column, row) offset pair */
    FIRST_PANEL_ROW_battle_scanAdjacentPanels = 1, /* panel rows are counted from 1 */
    PANEL_PARAM_ALLOWS_SPAWN = 0x10                /* panel parameter bit that lets the object spawn there */
};

/* Scan the four orthogonal neighbours of an object's panel (left, right, up, down).
 * On each neighbour whose panel parameters allow it, spawn a type 3 object on that panel.
 * The (column, row) offsets are signed byte pairs at byte_80F3824. */
void scan_adjacent_panels(BattleObject *object, u32 element, u32 spawn_params, u32 damage) {
    for (u32 dir = 0; dir < ADJACENT_PANEL_COUNT; dir++) {
        s32 column_offset = byte_80F3824[dir * OFFSET_PAIR_SIZE];
        s32 row_offset = byte_80F3824[dir * OFFSET_PAIR_SIZE + 1];

        /* Re-read the panel position each pass: the spawn may move the object. */
        u32 x = column_offset + object->PanelX;
        u32 y = row_offset + object->PanelY;

        PanelLookup_object_getPanelParameters panel = find_panel_parameters(x, y);
        if ((panel.flags & PANEL_PARAM_ALLOWS_SPAWN) != 0) {
            /* The spawn height is what the original's panel lookup leaves over: the row counted from 0. */
            u32 spawn_z = y - FIRST_PANEL_ROW_battle_scanAdjacentPanels;
            spawn_type3_child(x, y, element, spawn_z, spawn_params, object, damage);
        }
    }
}

/* battle_scanAdjacentPanels(element, spawn parameters, object, damage) */
Next battle_scanAdjacentPanels(void) {
    scan_adjacent_panels(G(BattleObject, R5), R2, R4, R6);
    RETURN_TO_CALLER();
}

/* ── ai_scanFrontPanelsForTargets ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
Type37SpawnResult spawn_type37_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                      BattleObject *parent, u32 damage);

enum { FRONT_PANEL_SCAN_COUNT = 3, PANEL_FLAG_TARGETABLE = 0x10 };

/* Check the three rows directly in front of the attacker and give each
 * targetable panel its own entry in the attack's scratch array. */
FrontPanelTargetScanResult scan_front_panels_for_targets(u32 *targets, u32 table_a, u32 table_b, u32 boost,
                                                         BattleObject *attacker, u32 damage,
                                                         AIAttackVars *attack_vars) {
    u32 row_or_flag_bit = 0;
    u32 panel_y_or_header_flags = table_b;
    u32 element_or_alliance_flip = boost;
    u32 i;

    for (i = 0; i < FRONT_PANEL_SCAN_COUNT; ++i) {
        u32 direction = front_direction_of(attacker).facing_multiplier;
        u32 column = direction + attacker->PanelX;
        u32 row = attacker->PanelY + (i - 1);

        row_or_flag_bit = row;
        if (find_panel_parameters(column, row).flags & PANEL_FLAG_TARGETABLE) {
            u32 element = attack_vars->HitElementFlags;
            /* Pack the boost and both attack table values into one word. */
            u32 packed = boost | (table_a << 8) | (table_b << 16);
            Type37SpawnResult spawned =
                spawn_type37_object(column, row, element, (u32)&targets[i], packed, attacker, damage);

            row_or_flag_bit = spawned.panelXOrFlagBit;
            panel_y_or_header_flags = spawned.panelYOrHeaderFlags;
            element_or_alliance_flip = spawned.elementOrAllianceFlip;
            attacker = spawned.parent;
        }
    }

    return (FrontPanelTargetScanResult){row_or_flag_bit, panel_y_or_header_flags, element_or_alliance_flip, i};
}

/* Preserve the attack context and reproduce the final loop comparison. */
Next ai_scanFrontPanelsForTargets(void) {
    u32 saved_attack = R4, saved_attacker = R5, saved_damage = R6, saved_vars = R7;
    FrontPanelTargetScanResult scan =
        scan_front_panels_for_targets(G(u32, R0), R1, R2, R3, G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R4 = saved_attack, R5 = saved_attacker, R6 = saved_damage, R7 = saved_vars;
    RETURN_TO_CALLER();
}

/* ── sub_80F388E ── */
/*
 * sub_80F388E: Proposed name: battle_hasEmptyTripleSlot_80F388E. Checks a three-word table and returns 1 if any
 * entry is zero (empty), otherwise 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080F388E-080F38AA
 * THUMB, bn6f asm31.s:139124). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80F388E_typed) */
static Next L_sub_80F388E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 080F388E: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080F3890: mov r4, r0 */
    r4 = r0;
    /* 080F3892: mov r0, #0 */
    r0 = 0;
    /* 080F3894: mov r3, #0 */
    r3 = 0;
L_080F3896:;
    /* 080F3896: mov r2, r3 */
    r2 = r3;
    /* 080F3898: lsl r2, r2, #2 */
    r2 = (r2 << 2);
    /* 080F389A: ldr r1, [r4,r2] */
    r1 = LD32(r4 + r2);
    /* 080F389C: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_080F38A8;
    }
    /* 080F389E: bne locret_80F38A8 */
    /* 080F38A0: add r3, #1 */
    r3 = r3 + 1;
    /* 080F38A2: cmp r3, #3 */
    if ((s32)r3 < (s32)3) {
        goto L_080F3896;
    }
    /* 080F38A4: blt loc_80F3896 */
    /* 080F38A6: mov r0, #1 */
    r0 = 1;
L_080F38A8:;
    /* 080F38A8: pop {r4,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80F388E_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_80F388E);
    LR = return_address;
}

/*
 * sub_80F388E(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80F388E(void) {
    sub_80F388E_typed(R0);
    return DONE;
}

/* ── battle_highlightRowPanels3 ── */
/* Start columns and row count for the highlighted row. */
enum {
    START_COLUMN_ALLIANCE_0 = 6,
    START_COLUMN_OTHER_ALLIANCE = 1,
    PANEL_ROW_COUNT = 3,
};

FrontDirection front_direction_of(BattleObject *obj);
highlight_result highlight_panel(u32 panel, u32 arg1);

/* The starting column and what highlighting the last panel produced. */

/* Highlights three panels in the object's row, starting at the column on its
 * side of the field (column 6 for alliance 0, column 1 otherwise) and stepping
 * against the object's front direction. */
RowHighlight highlight_row_from_side(BattleObject *battleObject) {
    RowHighlight result = {START_COLUMN_ALLIANCE_0};
    if (battleObject->Alliance != 0) {
        result.baseColumn = START_COLUMN_OTHER_ALLIANCE;
    }

    for (u32 step = 0; step < PANEL_ROW_COUNT; step++) {
        u32 facing = front_direction_of(battleObject).facing_multiplier;
        u32 column = result.baseColumn - facing * step;
        result.lastPanel = highlight_panel(column, battleObject->PanelY);
    }
    return result;
}

/* Highlights the object's three-panel row and returns the base column. */
u32 highlight_row_panels(BattleObject *battleObject) {
    return highlight_row_from_side(battleObject).baseColumn;
}

/* battle_highlightRowPanels3: the battle object -> the base column, plus the
 * last panel highlight's results. The loop ends with a compare of the row count
 * with itself, which gives the final flags. */
Next battle_highlightRowPanels3(void) {
    RowHighlight result = highlight_row_from_side(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_highlightPanelUnderObject ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    UNDER_OBJECT_HIGHLIGHT_SHAPE = 9 /* panel offset list highlighted around the object */
};

/* Highlight the region around the panel a battle object stands on, mirrored
 * according to the object's alliance and direction-flip flags. */
static HighlightRegionLeftovers highlight_object_panel(BattleObject *object) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 allianceAndFlip = object->AllianceAndDirectionFlip;

    return highlight_panel_region(panelX, panelY, UNDER_OBJECT_HIGHLIGHT_SHAPE, allianceAndFlip);
}

/* Highlight the panel under a battle object, for callers that need no result. */
void highlight_panel_under_object(BattleObject *object) {
    highlight_object_panel(object);
}

/* ai_highlightPanelUnderObject(r5 = battle object); the second register stays as the region highlight left it */
Next ai_highlightPanelUnderObject(void) {
    HighlightRegionLeftovers leftovers = highlight_object_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
