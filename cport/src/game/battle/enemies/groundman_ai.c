/*
 * battle/enemies/groundman_ai.c
 * The AI of GroundMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_80F9D74 ── */
AttackCycleResult_ai_attackCycleTick ai_attack_cycle(AIState *ai_state, u32 r3, BattleObject *r5, AIAttackVars *r7);

/* The object's AI data, layout as this function uses it: the script state, then the handler's variables. */
typedef struct {
    u8 pad_00[0x80];
    union {
        AIState State;
        u8 pad_80[0x20];
    } script;
    u8 Vars[];
} AIScriptRecord;

/* ScriptId is a byte offset into the script handler table */
enum { SCRIPT_ATTACK_CYCLE = 0 };

/* Run one tick of the battle object's current AI script.
 * Returns what the script handler leaves for the caller. */
static AttackCycleResult_ai_attackCycleTick run_ai_script_sub_80F9D74(BattleObject *object, u32 incomingValue) {
    AIScriptRecord *record = (AIScriptRecord *)object->AIDataPtr;
    AttackCycleResult_ai_attackCycleTick result = {0, incomingValue, (uintptr_t)object};

    switch (record->script.State.ScriptId) {
    case SCRIPT_ATTACK_CYCLE:
        result = ai_attack_cycle(&record->script.State, incomingValue, object, (AIAttackVars *)record->Vars);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
    return result;
}

/* sub_80F9D74(r5 = battle object) */
Next sub_80F9D74(void) {
    u32 callerValue = R7;
    AttackCycleResult_ai_attackCycleTick result = run_ai_script_sub_80F9D74(G(BattleObject, R5), R3);
    R5 = result.r5;
    R7 = callerValue;
    RETURN_TO_CALLER();
}

/* ── ai_attackCycleTick ── */
void init_panel_attack_turn(AIAttackVars *attackVars, BattleObject *object, u32 incomingDifficulty);
u32 setup_ai_attack_vars_sub_80F9F44(BattleObject *battleObj, AIAttackVars *aiVars, u32 incomingDifficulty);
u32 init_ai_attack_vars_sub_80F9FA6(AIAttackVars *aiVars, BattleObject *battleObj, u32 incomingDifficulty);
void setup_attack_with_panel_choice(BattleObject *obj, AIAttackVars *attack_vars);

/* ai_attackCycleTick (0x080F9D94): advances the AI attack cycle counters in the AI state block,
 * then runs the matching step. */

enum {
    SETUP_TURNS_PER_ATTACK = 2,  /* panel-choice turns before each attack step */
    ATTACKS_PER_PATTERN_STEP = 2 /* attack steps before the pattern step toggles */
};

static void advance_attack_cycle(AIState *ai_state, BattleObject *object, AIAttackVars *attack_vars, u32 difficulty) {
    u8 turn = ai_state->TurnCounter;

    if (turn < SETUP_TURNS_PER_ATTACK) {
        /* Early in the cycle: count the turn and set up the panel choice. */
        ai_state->TurnCounter = turn + 1;
        setup_attack_with_panel_choice(object, attack_vars);
        return;
    }

    /* Turns finished: reset them and move to the attack counter. */
    ai_state->TurnCounter = 0;
    u8 attack = ai_state->AttackCounter;

    if (attack < ATTACKS_PER_PATTERN_STEP) {
        /* Count the attack and target the opposing player. */
        ai_state->AttackCounter = attack + 1;
        setup_ai_attack_vars_sub_80F9F44(object, attack_vars, difficulty);
        return;
    }

    /* Attacks finished: reset them and flip the step bit. */
    ai_state->AttackCounter = 0;
    u8 step = ai_state->StepCounter;
    ai_state->StepCounter = 1 ^ step;

    if (step != 0) {
        init_ai_attack_vars_sub_80F9FA6(attack_vars, object, difficulty); /* attack pattern 2 */
    } else {
        init_panel_attack_turn(attack_vars, object, difficulty); /* attack pattern 1 */
    }
}

/* Runs one tick. The result carries the script word and the object, both unchanged. */
static AttackCycleResult_ai_attackCycleTick tick_attack_cycle(AIState *ai_state, u32 script_word, BattleObject *object,
                                                              AIAttackVars *attack_vars, u32 difficulty) {
    advance_attack_cycle(ai_state, object, attack_vars, difficulty);
    return (AttackCycleResult_ai_attackCycleTick){0, script_word, (uintptr_t)object};
}

/* Entry for callers that supply no difficulty value of their own. */
AttackCycleResult_ai_attackCycleTick ai_attack_cycle(AIState *ai_state, u32 script_word, BattleObject *object,
                                                     AIAttackVars *attack_vars) {
    return tick_attack_cycle(ai_state, script_word, object, attack_vars, 0);
}

Next ai_attackCycleTick(void) {
    AttackCycleResult_ai_attackCycleTick result =
        tick_attack_cycle(G(AIState, R6), R3, G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_endRelatedObject2Anim_80F9DE4 ── */
EndAnimResult end_anim_and_refresh(BattleObject *object, u32 secondValue, u32 paletteRecord, u32 lastUpdateValue,
                                   bool carry, bool overflow);
init_defaults_result init_object_defaults_body(BattleObject *obj, u32 *collision_addr);

/* End the animation of the second related object, then reset this object to its defaults.
 * COLLISION_ADDRESS gets what the collision refresh leaves behind. */
static init_defaults_result end_anim_and_init_defaults(BattleObject *object, u32 *collision_address) {
    BattleObject *related = object->RelatedObject2Ptr;
    if (related != NULL) {
        end_anim_and_refresh(related, 0, 0, 0, false, false);
    }
    return init_object_defaults_body(object, collision_address);
}

/* battleObject_endRelatedObject2Anim_80F9DE4(r5 = battle object) -> r1, r3 */
Next battleObject_endRelatedObject2Anim_80F9DE4(void) {
    R1 = end_anim_and_init_defaults(G(BattleObject, R5), &R3).disabler_high;
    RETURN_TO_CALLER();
}

/* ── object_initDefaults ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    RESET_OBJECT_FLAG_LOW = 0x40,     /* first ObjectFlags1 bit cleared on reset */
    RESET_OBJECT_FLAG_HIGH = 1 << 22, /* second ObjectFlags1 bit cleared on reset */
    DEFAULT_SELF_COLLISION_TYPE_ARG = 1,
    DEFAULT_TARGET_COLLISION_TYPE_ARG = 2,
    DEFAULT_HIT_MODIFIER_BASE = 3,
    DEFAULT_COLLISION_REGION = 1
};

/* Shared body of object_initDefaults and loc_80F9DF4: resets a battle object to its default state. The
 * head of object_initDefaults does no work of its own, so both entries use this function. */
/* collision_addr is set from the last update_collision_data call. */
init_defaults_result init_object_defaults_body(BattleObject *obj, u32 *collision_addr) {
    clear_object_flags(RESET_OBJECT_FLAG_LOW, obj);
    clear_object_flags(RESET_OBJECT_FLAG_HIGH, obj);
    claim_status_slot(0, 0, obj); /* status UI slot with name 0 and HP 0 */
    set_sprite_shadow_flags((ObjectHeader *)obj);

    obj->Z16 = 0;
    *collision_addr = refresh_collision_data(obj, DEFAULT_HIT_MODIFIER_BASE, DEFAULT_SELF_COLLISION_TYPE_ARG,
                                             DEFAULT_TARGET_COLLISION_TYPE_ARG)
                          .self_damage.collision_addr;
    set_collision_region_object_setCollisionRegion(obj, DEFAULT_COLLISION_REGION);

    /* Copy the damage/stamina counter disabler into the collision data:
     * low halfword -> SelfDamage, low byte -> StaminaDamageCounterDisabler. */
    u32 disabler = obj->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collision = obj->CollisionDataPtr;
    u32 low_half = disabler & 0xFFFF;
    collision->SelfDamage = low_half;
    collision->StaminaDamageCounterDisabler = low_half;

    init_defaults_result result;
    result.self_damage = low_half;
    result.disabler_high = disabler >> 16;
    result.collision = collision;
    return result;
}

/* object_initDefaults: the head pushes lr and falls into the shared body, which pops it
 * again, so this adapter returns to the caller normally. */
Next object_initDefaults(void) {
    R3 = DEFAULT_HIT_MODIFIER_BASE; /* left behind by the collision refresh */
    init_defaults_result res = init_object_defaults_body(G(BattleObject, R5), &R3);
    R1 = res.disabler_high;
    RETURN_TO_CALLER();
}

/* loc_80F9DF4: the caller already pushed lr (4 bytes on the guest stack), so the adapter
 * pops that frame instead of restoring registers. */
Next loc_80F9DF4(void) {
    R3 = DEFAULT_HIT_MODIFIER_BASE; /* left behind by the collision refresh */
    init_defaults_result res = init_object_defaults_body(G(BattleObject, R5), &R3);
    R0 = res.self_damage;
    R1 = res.disabler_high;
    R2 = (uintptr_t)res.collision;
    SET_FLAGS_NZ(R1);
    RETURN_POP_FRAME(0);
}

/* ── sub_80F9E34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F9E34(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80F9E34(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Object flags that earn the 0x3C bonus (either bit is enough). */
#define BONUS_OBJECT_FLAGS_sub_80F9E34 0xA000
#define FLAG_BONUS                     0x3C

/* Pick this object's value from the 4-byte table at dword_80F9E54
 * (ai_getTableByteByDifficultyTier_800FE28 does the selection), adding 0x3C if the object has either
 * of the bonus flags set. */
u32 get_flag_adjusted_value_sub_80F9E34(BattleObject *object) {
    u32 value = call_sub_800FE28_sub_80F9E34(dword_80F9E54, object);

    if (call_object_getFlag_sub_80F9E34(object) & BONUS_OBJECT_FLAGS_sub_80F9E34) {
        value += FLAG_BONUS;
    }

    return value;
}

/* sub_80F9E34(r5 = battle object) -> r0 */
Next sub_80F9E34(void) {
    R0 = get_flag_adjusted_value_sub_80F9E34(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80F9E58 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);

/* The ROM table dword_80F9E68 has one byte for each enemy AI difficulty tier, lowest first:
 * 24, 20, 18, 16. An AI version above the last tier reads the bytes after it. */

/* Return the timing value for the AI difficulty tier of this object. */
u32 select_from_table_80F9E68(BattleObject *object) {
    return read_ai_tier_byte(dword_80F9E68, object);
}

/* sub_80F9E58(r5 = object) -> r0 */
Next sub_80F9E58(void) {
    R0 = select_from_table_80F9E68(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80F9E6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_80F9E6C(BattleObject *object) {
    return object_read_flags(object);
}

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F9E6C(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

/* Bits of the object flags that lengthen the looked-up value (either one is enough). */
#define BONUS_OBJECT_FLAGS_sub_80F9E6C 0xA000
#define FLAGGED_BONUS_sub_80F9E6C      0x3C

/* Result of the lookup: the table value, and the object the caller gets back in its object register. */

/* Pick the object's entry from the table at dword_80F9E8C (bytes 30, 25, 20, 15),
 * plus 60 if the object has either of the 0xA000 flags. */
flag_adjusted_value_sub_80F9E6C get_flag_adjusted_table_value(BattleObject *object) {
    u32 value = call_sub_800FE28_sub_80F9E6C(A_dword_80F9E8C, object);
    u32 flags = call_object_getFlag_sub_80F9E6C(object);

    if (flags & BONUS_OBJECT_FLAGS_sub_80F9E6C) {
        value += FLAGGED_BONUS_sub_80F9E6C;
    }

    return (flag_adjusted_value_sub_80F9E6C){value, (uintptr_t)object};
}

/* sub_80F9E6C(r5 = battle object) -> r0; the object is left in the object register */
Next sub_80F9E6C(void) {
    flag_adjusted_value_sub_80F9E6C result = get_flag_adjusted_table_value(G(BattleObject, R5));
    R0 = result.value;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── ai_getPanelAttackTurnBoost ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getPanelAttackTurnBoost(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Panel attack turn boost for the battle object at `obj`: ai_getTableByteByDifficultyTier_800FE28 picks the
 * value using this attack's 4-byte boost table (bytes 0x18, 0x14, 0x12, 0x10). */
u32 get_panel_attack_turn_boost(BattleObject *obj) {
    return call_sub_800FE28_ai_getPanelAttackTurnBoost(dword_80F9EA0, obj);
}

/* ai_getPanelAttackTurnBoost(r5 = battle object) -> r0 */
Next ai_getPanelAttackTurnBoost(void) {
    R0 = get_panel_attack_turn_boost(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getPanelAttackTurnDuration ── */
/* Extra turn frames when the battle object's flag word has either extension flag set. */
#define PANEL_ATTACK_EXTEND_FLAGS  0xA000
#define PANEL_ATTACK_EXTEND_FRAMES 60

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getPanelAttackTurnDuration(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_getPanelAttackTurnDuration(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

u32 get_panel_attack_turn_duration(BattleObject *object) {
    u32 turn_duration = call_sub_800FE28_ai_getPanelAttackTurnDuration(dword_80F9EC4, object);

    /* Extend the attack turn if either extension flag is set. */
    if (call_object_getFlag_ai_getPanelAttackTurnDuration(object) & PANEL_ATTACK_EXTEND_FLAGS) {
        turn_duration += PANEL_ATTACK_EXTEND_FRAMES;
    }

    return turn_duration;
}

Next ai_getPanelAttackTurnDuration(void) {
    R0 = get_panel_attack_turn_duration(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getTierByte_80F9EC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_sub_80F9EC8(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* Run ai_getTableByteByDifficultyTier_800FE28 on the table at A_dword_80F9ED8 for the given object, using this
 * function's own 4-byte table (bytes 0x1E, 0x1A, 0x16, 0x16), and return the tier
 * value it gives back. */
u32 lookup_object_table_value_sub_80F9EC8(BattleObject *object) {
    return call_sub_800FE28_sub_80F9EC8(dword_80F9ED8, object);
}

/* ai_getTierByte_80F9EC8(r5 = object) -> r0 */
Next ai_getTierByte_80F9EC8(void) {
    R0 = lookup_object_table_value_sub_80F9EC8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getAttackTimingForDifficulty ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_ai_getAttackTimingForDifficulty(u32 valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(G(u8, valuesByTier), tier_source);
}

/* byte_80F9EF8 holds two 4-entry timing tables, back to back. */
#define ATTACK_TIMING_TABLE_SIZE 4

/* Look up the AI's two attack timing values for the object's difficulty.
 * ai_getTableByteByDifficultyTier_800FE28 selects the entry of the given table that applies to the object. */
AttackTiming get_attack_timing_for_difficulty(BattleObject *object) {
    AttackTiming timing;

    timing.first = call_sub_800FE28_ai_getAttackTimingForDifficulty(A_byte_80F9EF8, object);
    timing.second = call_sub_800FE28_ai_getAttackTimingForDifficulty(A_byte_80F9EF8 + ATTACK_TIMING_TABLE_SIZE, object);
    return timing;
}

/* ai_getAttackTimingForDifficulty(battle object) -> first timing, second timing */
Next ai_getAttackTimingForDifficulty(void) {
    AttackTiming timing = get_attack_timing_for_difficulty(G(BattleObject, R5));
    R0 = timing.first;
    R1 = timing.second;
    RETURN_TO_CALLER();
}

/* ── ai_getTierValueWithFlagBonus_80F9F00 ── */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
u32 object_read_flags(BattleObject *object_addr);

enum {
    /* object flag bits that earn the extra amount (their individual meanings
     * aren't evident from this function) */
    BONUS_OBJECT_FLAGS_ai_getTierValueWithFlagBonus_80F9F00 = 0xA000,
    FLAG_BONUS_ai_getTierValueWithFlagBonus_80F9F00 = 60
};

/* Pick this object's value from the ROM byte table {60, 50, 40, 30} by its AI
 * difficulty tier, adding the bonus if the object has either of the bonus flags.
 * The tier is not limited to the four entries here, so the table is read in place
 * in ROM, where an index past its end reads the bytes that follow it. */
u32 select_value_with_flag_bonus(BattleObject *object) {
    u32 tierValue = read_ai_tier_byte(dword_80F9F20, object);

    if (object_read_flags(object) & BONUS_OBJECT_FLAGS_ai_getTierValueWithFlagBonus_80F9F00) {
        tierValue += FLAG_BONUS_ai_getTierValueWithFlagBonus_80F9F00;
    }

    return tierValue;
}

/* ai_getTierValueWithFlagBonus_80F9F00(r5 = battle object) -> r0 */
Next ai_getTierValueWithFlagBonus_80F9F00(void) {
    R0 = select_value_with_flag_bonus(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_setupAttackWithPanelChoice ── */
u32 get_flag_adjusted_value_sub_80F9E34(BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
void start_attack4(u32 action, u32 object);

enum {
    PANEL_CHOICE_ATTACK_ACTION = 9 /* attack action started once the target is set */
};

/* Set up an AI attack that picks its panel with ai_pickRandomAdjacentPanel:
 * store the panel-choice callback, the attack duration and the opposing player
 * as target, then switch the object to the panel-choice attack. */
void setup_attack_with_panel_choice(BattleObject *obj, AIAttackVars *attack_vars) {
    attack_vars->PanelChooseCallback = A_ai_pickRandomAdjacentPanel + 1;
    attack_vars->AttackDuration = get_flag_adjusted_value_sub_80F9E34(obj);

    u32 opposing_alliance = obj->Alliance ^ 1;
    FindPlayerResult target = find_player_actor(opposing_alliance);
    attack_vars->TargetObjectPtr = target.actor;

    start_attack4(PANEL_CHOICE_ATTACK_ACTION, (uintptr_t)obj);
}

/* ai_setupAttackWithPanelChoice(r5 = battle object, r7 = AI attack vars) */
Next ai_setupAttackWithPanelChoice(void) {
    setup_attack_with_panel_choice(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_80F9F44 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 set_ai_attack_damage(u32 attackIndex, BattleObject *battleObject);
flag_adjusted_value_sub_80F9E6C get_flag_adjusted_table_value(BattleObject *object);
u32 select_from_table_80F9E68(BattleObject *object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    AI_CYCLE_START_ACTION = 0xA /* action state the object is put into with attack slot 0 */
};

/* sub_80F9F44: set up the AI attack variables of an enemy at the start of an attack cycle
 * and target the opposing player. Returns the damage value loaded for attack pattern 0. */
u32 setup_ai_attack_vars_sub_80F9F44(BattleObject *battleObj, AIAttackVars *aiVars, u32 incomingDifficulty) {
    /* Cache the AI difficulty tier and clear the hit element flags. */
    aiVars->AttackVariant = get_ai_difficulty_tier(battleObj, incomingDifficulty).tier;
    aiVars->HitElementFlags = 0;

    /* Load the damage of the first attack pattern, then cache the attack duration and boost. */
    u32 damage = set_ai_attack_damage(0, battleObj);
    aiVars->AttackDuration = get_flag_adjusted_table_value(battleObj).value;
    aiVars->AttackBoost2 = select_from_table_80F9E68(battleObj);

    /* Target the player object of the opposite alliance. */
    aiVars->TargetObjectPtr = find_player_actor(battleObj->Alliance ^ 1).actor;

    set_attack_zero(AI_CYCLE_START_ACTION, battleObj);
    return damage;
}

Next sub_80F9F44(void) {
    setup_ai_attack_vars_sub_80F9F44(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── ai_initPanelAttackTurn ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);

u32 set_ai_attack_damage(u32 attackIndex, BattleObject *battleObject);

u32 get_panel_attack_turn_duration(BattleObject *object);
/* generated wrapper: ai_getPanelAttackTurnDuration calls its typed function get_panel_attack_turn_duration directly (C values, no guest registers) */
static inline u32 call_ai_getPanelAttackTurnDuration(BattleObject *object) {
    return get_panel_attack_turn_duration(object);
}

u32 get_panel_attack_turn_boost(BattleObject *obj);
/* generated wrapper: ai_getPanelAttackTurnBoost calls its typed function get_panel_attack_turn_boost directly (C values, no guest registers) */
static inline u32 call_ai_getPanelAttackTurnBoost(BattleObject *obj) {
    return get_panel_attack_turn_boost(obj);
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_ai_initPanelAttackTurn(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

enum {
    PANEL_ATTACK_DAMAGE_PATTERN = 1, /* enemy attack pattern whose damage this turn uses */
    PANEL_ATTACK_TURN_ACTION = 0x0B  /* action state the object enters for the turn */
};

/* Sets up the AI attack state for an enemy's panel attack turn: difficulty tier, damage, duration,
 * boost and panel-choose callback, then starts the action. */
void init_panel_attack_turn(AIAttackVars *attackVars, BattleObject *object, u32 incomingDifficulty) {
    AiTierResult difficulty = get_ai_difficulty_tier(object, incomingDifficulty);
    attackVars->AttackVariant = difficulty.tier;

    attackVars->HitElementFlags = 0;

    set_ai_attack_damage(PANEL_ATTACK_DAMAGE_PATTERN, object);

    u32 attackDuration = call_ai_getPanelAttackTurnDuration(object);
    attackVars->AttackDuration = attackDuration;

    u32 attackBoost = call_ai_getPanelAttackTurnBoost(object);
    attackVars->AttackBoost2 = attackBoost;

    attackVars->PanelChooseCallback = A_object_checkIndexedPanelState + 1;

    /* the scratch variable points at the object's extra variables */
    attackVars->ScratchVarWord = (uintptr_t)object->ExtraVars;

    call_object_setAttack0_ai_initPanelAttackTurn(PANEL_ATTACK_TURN_ACTION, object);
}

Next ai_initPanelAttackTurn(void) {
    init_panel_attack_turn(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── ai_initAttackVarsAndSetAttack0xC_80F9FA6 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 set_ai_attack_damage(u32 attackIndex, BattleObject *battleObject);
u32 set_attack_zero(u32 attack, BattleObject *object);

u32 select_value_with_flag_bonus(BattleObject *object);
/* generated wrapper: ai_getTierValueWithFlagBonus_80F9F00 calls its typed function select_value_with_flag_bonus directly (C values, no guest registers) */
static inline u32 call_ai_getTierValueWithFlagBonus_80F9F00(BattleObject *object) {
    return select_value_with_flag_bonus(object);
}

u32 lookup_object_table_value_sub_80F9EC8(BattleObject *object);
/* generated wrapper: ai_getTierByte_80F9EC8 calls its typed function lookup_object_table_value_sub_80F9EC8 directly (C values, no guest registers) */
static inline u32 call_sub_80F9EC8(BattleObject *object) {
    return lookup_object_table_value_sub_80F9EC8(object);
}

AttackTiming get_attack_timing_for_difficulty(BattleObject *object);
typedef struct {
    u32 first;
    u32 second;
} call_ai_getAttackTimingForDifficulty_result;
/* generated wrapper: ai_getAttackTimingForDifficulty calls its typed function get_attack_timing_for_difficulty directly (C values, no guest registers) */
static inline call_ai_getAttackTimingForDifficulty_result call_ai_getAttackTimingForDifficulty(BattleObject *object) {
    AttackTiming result = get_attack_timing_for_difficulty(object);
    return (call_ai_getAttackTimingForDifficulty_result){result.first, result.second};
}

u32 get_versioned_ai_params(u32 row, BattleObject *battleObject);
/* generated wrapper: aiAttack_getVersionedParamPair_80FA01A calls its typed function get_versioned_ai_params directly (C values, no guest registers) */
static inline u32 call_sub_80FA01A(u32 row, BattleObject *battleObject) {
    return get_versioned_ai_params(row, battleObject);
}

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_sub_80F9FA6(u32 alliance) {
    return find_player_actor(alliance).actor;
}

enum {
    DAMAGE_ATTACK_PATTERN = 2,         /* enemy attack pattern whose damage value is loaded */
    SCRATCH_PARAM_ROW = 3,             /* AI parameter row kept in the scratch variable */
    AI_ATTACK_ACTION_sub_80F9FA6 = 0xC /* action state the object is put into to attack */
};

/* ai_initAttackVarsAndSetAttack0xC_80F9FA6 (080F9FA6): fill in the AI attack variables for one battle object
 * and put it into its attack action.
 * Returns the value that loading the attack pattern's damage hands back. */
u32 init_ai_attack_vars_sub_80F9FA6(AIAttackVars *aiVars, BattleObject *battleObj, u32 incomingDifficulty) {
    u32 patternDamage;

    /* Difficulty tier, then clear the hit element flags. */
    aiVars->AttackVariant = get_ai_difficulty_tier(battleObj, incomingDifficulty).tier;
    aiVars->HitElementFlags = 0;

    patternDamage = set_ai_attack_damage(DAMAGE_ATTACK_PATTERN, battleObj);

    aiVars->AttackDuration = call_ai_getTierValueWithFlagBonus_80F9F00(battleObj);
    aiVars->AttackBoost2 = call_sub_80F9EC8(battleObj);

    /* Timing returns two bytes: the timer/cycle count and the sub-step index. */
    {
        call_ai_getAttackTimingForDifficulty_result timing = call_ai_getAttackTimingForDifficulty(battleObj);
        aiVars->TimerOrCycles = timing.first;
        aiVars->SubStepIndex = timing.second;
    }

    aiVars->ScratchVarWord = call_sub_80FA01A(SCRATCH_PARAM_ROW, battleObj);

    /* Panel-choose callback: entry point of object_pickFilteredPanelFacingOrRandom, Thumb bit set. */
    aiVars->PanelChooseCallback = A_object_pickFilteredPanelFacingOrRandom + 1;

    /* Target is the player on the opposite alliance (alliance XOR 1). */
    {
        u32 oppositeAlliance = battleObj->Alliance ^ 1;
        aiVars->TargetObjectPtr = call_battle_findPlayer_sub_80F9FA6(oppositeAlliance);
    }

    set_attack_zero(AI_ATTACK_ACTION_sub_80F9FA6, battleObj);

    return patternDamage;
}

Next ai_initAttackVarsAndSetAttack0xC_80F9FA6(void) {
    init_ai_attack_vars_sub_80F9FA6(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── sub_80F9FEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_80F9FEC(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { DAMAGE_TABLE_BYTES_PER_PATTERN = 8 };

/* Load and pack the version-specific damage and extra damage for this attack pattern. */
u32 set_ai_attack_damage(u32 attackIndex, BattleObject *battleObject) {
    u32 offset = attackIndex * DAMAGE_TABLE_BYTES_PER_PATTERN;
    u32 damage = call_battle_aiGetVersionedTableEntry_800FE12_sub_80F9FEC(A_byte_80FA050 + offset, battleObject);
    u32 extraDamage = call_battle_aiGetVersionedTableEntry_800FE12_sub_80F9FEC(A_byte_80FA080 + offset, battleObject);

    AIAttackVars *attackVars = (AIAttackVars *)battleObject->AIDataPtr->AttackVars;
    attackVars->DamageAndExtraDamage = damage | (extraDamage << 16);
    return (uintptr_t)attackVars;
}

Next sub_80F9FEC(void) {
    set_ai_attack_damage(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_getVersionedParamPair_80FA01A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_sub_80FA01A(u32 table, BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

enum { AI_PARAM_ROW_BYTES = 8 };

/* Pack the two version-specific AI parameters for the selected row. */
u32 get_versioned_ai_params(u32 row, BattleObject *battleObject) {
    u32 offset = row * AI_PARAM_ROW_BYTES;
    u32 low = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FA01A(A_byte_80FA050 + offset, battleObject);
    u32 high = call_battle_aiGetVersionedTableEntry_800FE12_sub_80FA01A(A_byte_80FA080 + offset, battleObject);

    return low | (high << 16);
}

Next aiAttack_getVersionedParamPair_80FA01A(void) {
    R0 = get_versioned_ai_params(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80FA0B0 ── */
/* the handlers of off_80FA0C4 (typed functions, called directly) */
void lunge_attack_step(BattleObject *object, AIAttackVars *attack);
u32 advance_attack_step_ai_attackStepAdvance(BattleObject *object, AIAttackVars *attackVars, u32 leftoverWord,
                                             CollisionPanelsResult *panels);
ExitAttackResult wait_attack_duration(BattleObject *obj, AIAttackVars *attack_vars, ExitAttackResult held);
/* Selectors of off_80FA0C4 (a byte offset; the ROM words, in order: 0x080fa0d1, 0x080fa145, 0x080fa18b). */
enum {
    RUN_AI_LUNGE_ATTACK_STEP = 0,
    RUN_AI_ATTACK_STEP_ADVANCE = 4,
    RUN_AI_WAIT_ATTACK_DURATION = 8,
};

/* Dispatch the current step of the lunge attack:
 * lunge -> advance step -> wait out the attack duration.
 * The byte at AttackStep is used here as the byte offset of the
 * current step in the handler table. */
static void run_lunge_attack_step(AIAttackVars *attackVars, BattleObject *object) {
    u32 stepOffset = attackVars->AttackStep;

    switch (stepOffset) {
    case RUN_AI_LUNGE_ATTACK_STEP:
        lunge_attack_step(object, attackVars);
        break;
    case RUN_AI_ATTACK_STEP_ADVANCE: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        advance_attack_step_ai_attackStepAdvance(object, attackVars, 0, &panels);
        break;
    }
    case RUN_AI_WAIT_ATTACK_DURATION:
        wait_attack_duration(object, attackVars, (ExitAttackResult){.ai_or_collision_data = 0, .ai_data = 0});
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* sub_80FA0B0(r7 = AI attack vars); r5 and r6 pass through to the step handler.
 * r7 is preserved across the handler call. */
Next sub_80FA0B0(void) {
    u32 attackVars = R7;
    run_lunge_attack_step(G(AIAttackVars, attackVars), G(BattleObject, R5));
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_lungeAttackStep ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* AI lunge: pick and reserve a panel near the target, then count down to the next attack step. */
void lunge_attack_step(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        /* Advance to the next attack step when the lunge timer expires. */
        s32 remaining = attack->StepTimer - 1;
        attack->StepTimer = remaining;
        if (remaining <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_START;
        }
        return;
    }

    attack->StepInitialized = AI_STEP_INITIALIZED;

    if (object_can_move(object)) {
        /* Choose a destination using the alliance-specific panel masks. */
        const Rec_byte_80FA134 *masks = &byte_80FA134[object->Alliance];
        u32 requiredFlags = masks->unk_00;
        u32 excludedFlags = masks->unk_04;
        BattleObject *target = attack->TargetObjectPtr;
        u32 chooser = attack->PanelChooseCallback;
        AiPanelPosition panel =
            choose_ai_target_panel((uintptr_t)target, chooser, requiredFlags, excludedFlags, object, attack);

        if (panel.x != 0) {
            /* Reserve the destination and start the lunge. */
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->AttackSucceeded = 1;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
            return;
        }
    }

    /* Cancel the attack if movement is blocked or no panel was found. */
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

Next ai_lungeAttackStep(void) {
    lunge_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepAdvance ── */
void set_coordinates_from_panels(BattleObject *battleObject);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    LUNGE_CLEARED_OBJECT_FLAGS_ai_attackStepAdvance = 0x40, /* ObjectFlags1 bit dropped when the lunge starts */
    LUNGE_STEP_FRAMES = 9                                   /* frames to wait before the next attack step */
};

/* Start the lunge onto the reserved panel, then count down until the next attack step.
 * Returns the collision data address when the lunge starts, else leftoverWord unchanged. */
u32 advance_attack_step_ai_attackStepAdvance(BattleObject *object, AIAttackVars *attackVars, u32 leftoverWord,
                                             CollisionPanelsResult *panels) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;

        /* Move to the reserved panel and update collision coverage. */
        u8 panelX = object->FuturePanelX;
        u8 panelY = object->FuturePanelY;
        object->PanelX = panelX;
        object->PanelY = panelY;

        remove_panel_reserve(panelX, panelY, (uintptr_t)object);
        set_coordinates_from_panels(object);
        *panels = update_collision_panels_object_updateCollisionPanels(object);
        clear_object_flags(LUNGE_CLEARED_OBJECT_FLAGS_ai_attackStepAdvance, object);
        SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

        attackVars->StepTimer = LUNGE_STEP_FRAMES;
        return (uintptr_t)moving.collisionData;
    } else {
        /* Advance to the next attack phase when the step timer expires. */
        s32 remaining = attackVars->StepTimer - 1;
        attackVars->StepTimer = remaining;
        if (remaining <= 0) {
            attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
        return leftoverWord;
    }
}

Next ai_attackStepAdvance(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = advance_attack_step_ai_attackStepAdvance(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_waitAttackDuration ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Hold the object in its attack state for AttackDuration frames, then exit it.
 *   obj         - the attacking battle object
 *   attack_vars - the object's AI attack variables
 *   held        - the values the caller gets back while the wait is still running
 * On the exit frame the result is what leaving the attack state reports, with
 * the AI data pointer merged with the held one as the exit's keep mask says. */
ExitAttackResult wait_attack_duration(BattleObject *obj, AIAttackVars *attack_vars, ExitAttackResult held) {
    if (attack_vars->StepInitialized == 0) {
        /* First frame: switch to animation 0 and start the countdown. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return held;
    }

    s32 frames_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = frames_left;
    if (frames_left <= 0) {
        ExitAttackResult exited = exit_attack_state_object_exitAttackState(obj);
        exited.ai_data |= held.ai_data & exited.keep_mask;
        return exited;
    }
    return held;
}

Next ai_waitAttackDuration(void) {
    ExitAttackResult held = {.ai_or_collision_data = R1, .ai_data = R3};
    ExitAttackResult result = wait_attack_duration(G(BattleObject, R5), G(AIAttackVars, R7), held);
    RETURN_TO_CALLER();
}

/* ── ai_attackPhaseDispatchStep_80FA1AE ── */
void update_attack_disappearance(BattleObject *object, AIAttackVars *attack);
u32 charge_panel_attack_step(BattleObject *attacker, AIAttackVars *attack, u32 previousResult);
u32 update_lunge_break_panels(BattleObject *object, AIAttackVars *attack, u32 soundArg);
u32 attack_fly_off_step(BattleObject *object, AIAttackVars *attackVars, u32 previousR1);
void update_attack_landing(BattleObject *object, AIAttackVars *attack);
void wait_attack_duration_sub_80FA3FA(BattleObject *object, AIAttackVars *attack_vars);

/* Byte offsets into the attack phase handler table. */
enum {
    PHASE_SUBMERGE = 0x0,
    PHASE_CHARGE_PANEL = 0x4,
    PHASE_LUNGE_BREAK_PANELS = 0x8,
    PHASE_FLY_OFF = 0xC,
    PHASE_SURFACE = 0x10,
    PHASE_WAIT_DURATION = 0x14
};

/* Run the step handler of the current attack phase. The dispatch result starts as the
 * handler's table entry and is set before the step runs, because a step without a result
 * of its own may still replace it while running. */
static void dispatch_attack_phase_ai_attackPhaseDispatchStep_80FA1AE(BattleObject *attacker, BattleObject *object,
                                                                     AIAttackVars *attackVars, u32 soundArg,
                                                                     u32 *dispatchResult) {
    /* The attack phase is stored as a byte offset into the handler table. */
    u32 phaseOffset = attackVars->AttackStep;
    u32 handlerEntry = off_80FA1C0[phaseOffset / sizeof(*off_80FA1C0)];

    *dispatchResult = handlerEntry;

    switch (phaseOffset) {
    case PHASE_SUBMERGE:
        update_attack_disappearance(object, attackVars);
        break;
    case PHASE_CHARGE_PANEL:
        *dispatchResult = charge_panel_attack_step(attacker, attackVars, handlerEntry);
        break;
    case PHASE_LUNGE_BREAK_PANELS:
        *dispatchResult = update_lunge_break_panels(object, attackVars, soundArg);
        break;
    case PHASE_FLY_OFF:
        *dispatchResult = attack_fly_off_step(object, attackVars, handlerEntry);
        break;
    case PHASE_SURFACE:
        update_attack_landing(object, attackVars);
        break;
    case PHASE_WAIT_DURATION:
        wait_attack_duration_sub_80FA3FA(object, attackVars);
        break;
    default: /* past the handler table: not a valid phase */
        break;
    }
}

Next ai_attackPhaseDispatchStep_80FA1AE(void) {
    u32 attackVars = R7;
    dispatch_attack_phase_ai_attackPhaseDispatchStep_80FA1AE(G(BattleObject, R5), G(BattleObject, R5),
                                                             G(AIAttackVars, R7), R2, &R1);
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── sub_80FA1D8 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

/* What the disappearance step hands back to its caller besides its memory writes. */

static void run_attack_disappearance(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        /* Play the disappearance animation for four frames. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_DESPAWN;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
        return;
    }

    s32 framesLeft = attack->StepTimer - 1;
    attack->StepTimer = framesLeft;
    if (framesLeft > 0) {
        return;
    }

    /* Prevent sliding and reserve the object's current panel. */
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

    u8 panelX = object->PanelX;
    u8 panelY = object->PanelY;
    object->FuturePanelX = panelX;
    object->FuturePanelY = panelY;
    reserve_panel(panelX, panelY, (ObjectHeader *)object);

    /* Remove collision, release the status slot and hide the shadow. */
    clear_collision_region_object_clearCollisionRegion(object);
    u32 releasedSlot, slotsRemaining;
    release_matching_slot((uintptr_t)object, &releasedSlot, &slotsRemaining);
    set_sprite_no_shadow((ObjectHeader *)object);

    object->Z16 = BATTLE_OBJ_Z16_INACTIVE;
    attack->TimerOrCycles = 1;
    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
}

void update_attack_disappearance(BattleObject *object, AIAttackVars *attack) {
    run_attack_disappearance(object, attack);
}

Next sub_80FA1D8(void) {
    run_attack_disappearance(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargePanelAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_ai_chargePanelAttackStep(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_ai_chargePanelAttackStep(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

void spawn_attack_collision_region(u32 x, u32 y, BattleObject *battle_object, AIAttackVars *attack_vars);

enum {
    HIGHLIGHT_OFF_CYCLE_BIT = 4 /* the panel is not highlighted while this bit of the cycle count is set */
};

/* Lock the target's panel, flash it while charging, then release the attack on it. */
u32 charge_panel_attack_step(BattleObject *attacker, AIAttackVars *attack, u32 previousResult) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;

        /* Lock onto the target's current panel. */
        BattleObject *target = attack->TargetObjectPtr;
        u8 x = target->PanelX;
        u8 y = target->PanelY;

        if (!call_object_isValidPanel_ai_chargePanelAttackStep(x, y)) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
            return y;
        }

        attack->TargetPanelX = x;
        attack->TargetPanelY = y;
        attack->StepTimer = attack->AttackBoost2;
        attack->ChargeCycles = 0;
        return y;
    }

    /* Flash the target panel for four frames out of every eight. */
    u32 cycles = attack->ChargeCycles + 1;
    attack->ChargeCycles = cycles;

    if ((cycles & HIGHLIGHT_OFF_CYCLE_BIT) == 0) {
        previousResult =
            call_object_highlightPanel_ai_chargePanelAttackStep(attack->TargetPanelX, attack->TargetPanelY);
    }

    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining > 0) {
        return previousResult;
    }

    /* Release the attack on the locked panel. */
    spawn_attack_collision_region(attack->TargetPanelX, attack->TargetPanelY, attacker, attack);
    attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    return 0; /* the result after a release is zero */
}

Next ai_chargePanelAttackStep(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    charge_panel_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackLungeBreakPanels ── */
enum {
    LUNGE_SOUND = 0x1BF, /* sound effect played as the lunge starts */
    LUNGE_HIT_MODIFIER_BASE_ai_attackLungeBreakPanels = 3,
    LUNGE_SELF_COLLISION_ARG = 0x3A, /* collision type table argument for the attacker */
    LUNGE_TARGET_COLLISION_ARG = 2,  /* collision type table argument for the target */
    LUNGE_COUNTER_FRAMES = 12,       /* length of the counter window */
    LUNGE_RECOVERY_TIMER = 16        /* step timer value at which the recovery animation starts */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_attackLungeBreakPanels(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackLungeBreakPanels(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_ai_attackLungeBreakPanels(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);

PanelChange break_panel_object_breakPanel_dup2(u32 panel_x, u32 panel_y);
/* generated wrapper: object_breakPanel_dup2 calls its typed function break_panel_object_breakPanel_dup2 directly (C values, no guest registers) */
static inline void call_object_breakPanel_dup2(u32 panel_x, u32 panel_y) {
    break_panel_object_breakPanel_dup2(panel_x, panel_y);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_ai_attackLungeBreakPanels(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

static u32 step_lunge_break_panels(BattleObject *object, AIAttackVars *attack, u32 soundArg) {
    if (attack->StepInitialized == 0) {
        /* Start the lunge and configure its damage. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_DASH;
        call_PlaySoundEffect_ai_attackLungeBreakPanels(LUNGE_SOUND, soundArg);
        update_collision_data(object, LUNGE_HIT_MODIFIER_BASE_ai_attackLungeBreakPanels, LUNGE_SELF_COLLISION_ARG,
                              LUNGE_TARGET_COLLISION_ARG);

        u32 damage = attack->DamageAndExtraDamage;
        CollisionData *collision = object->CollisionDataPtr;
        collision->SelfDamage = damage;
        collision->StaminaDamageCounterDisabler = damage >> 16;

        /* Move to the target panel and activate the hitbox. */
        u8 targetX = attack->TargetPanelX;
        u8 targetY = attack->TargetPanelY;
        object->PanelX = targetX;
        object->PanelY = targetY;
        call_object_setCoordinatesFromPanels_ai_attackLungeBreakPanels(object);
        update_collision_panels_object_updateCollisionPanels(object);
        call_object_setCollisionRegion_ai_attackLungeBreakPanels(1, object);
        status_list_add(0, 0, object);

        /* Break the landing panel and open the counter window. */
        u8 panelX = object->PanelX;
        u8 panelY = object->PanelY;
        call_object_breakPanel_dup2(panelX, panelY);
        ShadowFlagResult shadow = set_sprite_shadow_flags((ObjectHeader *)object);
        object->Z16 = 0;
        CounterResult counter = set_counter_time(LUNGE_COUNTER_FRAMES, object, shadow.sprite);
        attack->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return counter.actor_type_or_mask;
    }

    /* Disable the hitbox when the alliance-specific collision mask matches. */
    CollisionData *collision = object->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision;
    u8 alliance = object->Alliance;
    u32 maskValue = A_byte_80FA374;
    if (flags & byte_80FA374[alliance]) {
        maskValue = call_object_clearCollisionRegion_ai_attackLungeBreakPanels(object);
    }

    /* Switch to the recovery animation, then advance the attack step. */
    s32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer == LUNGE_RECOVERY_TIMER) {
        object->CurAnim = CUR_ANIM_PANEL_WAIT;
    } else if (timer <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }

    return maskValue;
}

u32 update_lunge_break_panels(BattleObject *object, AIAttackVars *attack, u32 soundArg) {
    return step_lunge_break_panels(object, attack, soundArg);
}

Next ai_attackLungeBreakPanels(void) {
    u32 result = step_lunge_break_panels(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── ai_attackFlyOffStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_ai_attackFlyOffStep(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

enum {
    FLY_OFF_NEXT_STEP_REPEAT = 4,   /* step written while attack cycles remain */
    FLY_OFF_NEXT_STEP_FINISH = 0x10 /* step written after the last cycle */
};

/* Fly-off step: wait out the delay, then take the object off the field.
 * The sprite block address is updated only on the call that removes the object. */
static u32 fly_off_and_report_sprite(BattleObject *object, AIAttackVars *attackVars, u32 previousResult,
                                     u32 *spriteBlockAddress) {
    /* Start the 20-frame fly-off delay. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        return previousResult;
    }

    /* Disable collision early for hits matching this alliance's mask. */
    CollisionData *collisionData = object->CollisionDataPtr;
    u32 collisionFlags = collisionData->FlagsFromCollision;
    u32 alliance = object->Alliance;
    u32 result = A_byte_80FA374;

    if (collisionFlags & byte_80FA374[alliance]) {
        result = call_object_clearCollisionRegion_ai_attackFlyOffStep(object);
    }

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return result;
    }

    /* Leave the battlefield and hide the object's shadow. */
    call_object_clearCollisionRegion_ai_attackFlyOffStep(object);
    u32 releasedSlot, remainingSlots;
    release_matching_slot((uintptr_t)object, &releasedSlot, &remainingSlots);
    SpriteNoShadowResult noShadow = set_sprite_no_shadow((ObjectHeader *)object);
    *spriteBlockAddress = (uintptr_t)noShadow.sprite;
    object->Z16 = BATTLE_OBJ_Z16_INACTIVE;

    /* Repeat the attack if any cycles remain. */
    s32 cycles = attackVars->TimerOrCycles - 1;
    attackVars->TimerOrCycles = cycles;
    attackVars->StepAndInitFlag = cycles > 0 ? FLY_OFF_NEXT_STEP_REPEAT : FLY_OFF_NEXT_STEP_FINISH;

    return noShadow.resultFlag;
}

/* Fly-off step for callers that do not need the sprite block address. */
u32 attack_fly_off_step(BattleObject *object, AIAttackVars *attackVars, u32 previousResult) {
    u32 unusedSpriteBlockAddress = 0;
    return fly_off_and_report_sprite(object, attackVars, previousResult, &unusedSpriteBlockAddress);
}

Next ai_attackFlyOffStep(void) {
    u32 spriteBlockAddress = R3;
    fly_off_and_report_sprite(G(BattleObject, R5), G(AIAttackVars, R7), R1, &spriteBlockAddress);
    RETURN_TO_CALLER();
}

/* ── sub_80FA37C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_80FA37C(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_80FA37C(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80FA37C(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80FA37C(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_80FA37C(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);

enum {
    SURFACING_CLEARED_FLAG = 0x40, /* object flag dropped as the object comes back up */
    LANDED_HIT_MODIFIER_BASE = 3,
    LANDED_SELF_COLLISION_ARG = 1,
    LANDED_TARGET_COLLISION_ARG = 2,
    LANDED_COLLISION_REGION = 1,
    LANDED_DELAY_FRAMES = 9
};

/* Values left by turning the shadow on; unchanged while only the delay is counting down. */

/* First tick: surface onto the reserved panel. Later ticks: count down the delay. */
static void surface_onto_future_panel(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        s32 remaining = attack->StepTimer - 1;
        attack->StepTimer = remaining;
        if (remaining <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        }
        return;
    }

    attack->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    call_object_clearFlag_sub_80FA37C(SURFACING_CLEARED_FLAG, object);
    call_object_setFlag1_sub_80FA37C(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    call_object_clearFlag_sub_80FA37C(1u << 22, object);

    /* Move onto the reserved panel and refresh collision data. */
    u32 panelX = object->FuturePanelX;
    u32 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;
    call_object_removePanelReserve_sub_80FA37C(panelX, panelY, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_sub_80FA37C(object);
    update_collision_panels_object_updateCollisionPanels(object);
    update_collision_data(object, LANDED_HIT_MODIFIER_BASE, LANDED_SELF_COLLISION_ARG, LANDED_TARGET_COLLISION_ARG);

    /* Both collision fields use the low bits of the damage value. */
    u16 damage = object->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collision = object->CollisionDataPtr;
    collision->SelfDamage = damage;
    collision->StaminaDamageCounterDisabler = damage;
    call_object_setCollisionRegion_sub_80FA37C(LANDED_COLLISION_REGION, object);
    status_list_add(0, 0, object);
    set_sprite_shadow_flags((ObjectHeader *)object);

    /* Land at ground level and start the delay. */
    object->Z16 = 0;
    attack->StepTimer = LANDED_DELAY_FRAMES;
}

void update_attack_landing(BattleObject *object, AIAttackVars *attack) {
    surface_onto_future_panel(object, attack);
}

Next sub_80FA37C(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    surface_onto_future_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_waitAttackDurationTick_80FA3FA ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* keep mask of an exit result that leaves the caller's values as they are */
#define KEEP_ALL_BITS_ai_waitAttackDurationTick_80FA3FA 0xFFFFFFFFu

/* Timed wait step of an attack. The first frame marks the step as started, sets animation 0
 * and loads the step timer from the attack duration. Later frames count the timer down and
 * leave the attack state once it runs out.
 * The StepInitialized byte of the attack variables serves as this step's "started" marker.
 * Returns what leaving the attack state hands back; while the step is still waiting, the
 * result carries held_value and tells the caller to keep everything else. */
static ExitAttackResult step_attack_wait_ai_waitAttackDurationTick_80FA3FA(BattleObject *object,
                                                                           AIAttackVars *attack_vars, u32 held_value) {
    /* held value, carry, keep mask, object flags, AI data */
    ExitAttackResult waiting = {held_value, 0, KEEP_ALL_BITS_ai_waitAttackDurationTick_80FA3FA, 0, 0};

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attack_vars->StepTimer = attack_vars->AttackDuration;
        return waiting;
    }

    s32 time_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = time_left;
    if (time_left <= 0) {
        return exit_attack_state_object_exitAttackState(object);
    }

    return waiting;
}

/* The wait step for callers that need nothing back from it. */
void wait_attack_duration_sub_80FA3FA(BattleObject *object, AIAttackVars *attack_vars) {
    step_attack_wait_ai_waitAttackDurationTick_80FA3FA(object, attack_vars, 0);
}

/* ai_waitAttackDurationTick_80FA3FA(battle object, attack variables); the outputs are left as
 * object_exitAttackState sets them, or unchanged if it is not called */
Next ai_waitAttackDurationTick_80FA3FA(void) {
    ExitAttackResult result =
        step_attack_wait_ai_waitAttackDurationTick_80FA3FA(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementStepHandler_80FA41E ── */
void update_attack_move(BattleObject *object, AIAttackVars *attack);
MeleeAttackResult init_or_tick_melee_attack(BattleObject *object, AIAttackVars *attack, MeleeAttackResult result);
void update_random_pattern_attack(BattleObject *attacker, AIAttackVars *attackVars, u32 *actor_type_or_mask,
                                  u32 *collision_address);
void step_attack_lunge(BattleObject *object, AIAttackVars *attack);
void slide_across_panels_step(BattleObject *object, AIAttackVars *attack, u32 pos_y, u32 pos_z);
void update_attack_landing_sub_80FA644(BattleObject *object, AIAttackVars *attack);
ExitAttackResult attack_wait_tick(BattleObject *obj, AIAttackVars *attackVars, ExitAttackResult untouched);

/* Byte offsets into the attack step table. */
enum {
    STEP_RESERVE_MOVE_PANEL = 0,
    STEP_MELEE = 0x4,
    STEP_RANDOM_PATTERN = 0x8,
    STEP_LUNGE_aiAttack_runHitElementStepHandler_80FA41E = 0xC,
    STEP_SLIDE_ACROSS_PANELS = 0x10,
    STEP_LAND_ON_PANEL = 0x14,
    STEP_WAIT = 0x18
};

/* Mask for the wait step's result: every value it was given is kept. */
#define WAIT_KEEP_ALL_REGISTERS 0xFFFFFFFF

/* Run this frame's step of the AI attack, chosen by the attack step offset. */
static void run_attack_step_aiAttack_runHitElementStepHandler_80FA41E(BattleObject *object, AIAttackVars *attack,
                                                                      u32 slidePosY, u32 slidePosZ) {
    u8 attackStep = attack->AttackStep;
    u32 handlerAddress = off_80FA430[attackStep / sizeof(*off_80FA430)];

    switch (attackStep) {
    case STEP_RESERVE_MOVE_PANEL:
        update_attack_move(object, attack);
        break;
    case STEP_MELEE:
        init_or_tick_melee_attack(object, attack, (MeleeAttackResult){handlerAddress, slidePosZ});
        break;
    case STEP_RANDOM_PATTERN: {
        u32 actorTypeOrMask = handlerAddress;
        u32 collisionAddress = slidePosZ;

        update_random_pattern_attack(object, attack, &actorTypeOrMask, &collisionAddress);
        break;
    }
    case STEP_LUNGE_aiAttack_runHitElementStepHandler_80FA41E:
        step_attack_lunge(object, attack);
        break;
    case STEP_SLIDE_ACROSS_PANELS:
        slide_across_panels_step(object, attack, slidePosY, slidePosZ);
        break;
    case STEP_LAND_ON_PANEL:
        update_attack_landing_sub_80FA644(object, attack);
        break;
    case STEP_WAIT: {
        ExitAttackResult untouched = {.ai_or_collision_data = handlerAddress, .keep_mask = WAIT_KEEP_ALL_REGISTERS};

        attack_wait_tick(object, attack, untouched);
        break;
    }
    default:
        break; /* past the end of the step table: out of domain */
    }
}

Next aiAttack_runHitElementStepHandler_80FA41E(void) {
    u32 object = R5;
    u32 attack = R7;
    run_attack_step_aiAttack_runHitElementStepHandler_80FA41E(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    R5 = object;
    R7 = attack;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepPickAndReserveMovePanel_80FA44C ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* First step of a moving attack. The first call lets the panel chooser pick a panel and reserves it; the next calls wait
 * for the step timer. */
void update_attack_move(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        s32 framesLeft = attack->StepTimer - 1;
        attack->StepTimer = framesLeft;
        if (framesLeft <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_START;
        }
        return;
    }
    attack->StepInitialized = AI_STEP_INITIALIZED;

    if (object_can_move(object)) {
        const Rec_byte_80FA4AC *panelFlags = &byte_80FA4AC[object->Alliance];
        AiPanelPosition panel = choose_ai_target_panel(0, attack->PanelChooseCallback, panelFlags->unk_00,
                                                       panelFlags->unk_04, object, attack);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->AttackSucceeded = 1;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
            return;
        }
    }
    /* The object cannot move or no panel fits: leave the attack state. */
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

Next aiAttack_stepPickAndReserveMovePanel_80FA44C(void) {
    update_attack_move(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackMeleeInitOrTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackMeleeInitOrTick(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackMeleeInitOrTick(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_attackMeleeInitOrTick(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum { MELEE_INIT_CLEAR_MASK = 0x40, MELEE_STEP_FRAMES = 9 };

MeleeAttackResult init_or_tick_melee_attack(BattleObject *object, AIAttackVars *attack, MeleeAttackResult result) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;

        /* Move to the target panel and update collision coverage. */
        u8 panelX = object->FuturePanelX;
        u8 panelY = object->FuturePanelY;
        object->PanelX = panelX;
        object->PanelY = panelY;
        call_object_setCoordinatesFromPanels_ai_attackMeleeInitOrTick(object);
        result.oldPanelY = update_collision_panels_object_updateCollisionPanels(object).old_y;

        call_object_clearFlag_ai_attackMeleeInitOrTick(MELEE_INIT_CLEAR_MASK, object);
        result.collisionData =
            call_object_setFlag1_ai_attackMeleeInitOrTick(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
        attack->StepTimer = MELEE_STEP_FRAMES;
        return result;
    }

    /* Advance the attack when the step timer expires. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
    return result;
}

Next ai_attackMeleeInitOrTick(void) {
    MeleeAttackResult result =
        init_or_tick_melee_attack(G(BattleObject, R5), G(AIAttackVars, R7), (MeleeAttackResult){R1, R3});
    R1 = result.collisionData;
    R3 = result.oldPanelY;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windUpThenSpawnRandomPattern_80FA4FE ── */
/* generated wrapper: ai_spawnRandomPatternAttacks calls its typed function directly (C values, no guest registers) */
typedef struct {
    u32 panel_x, panel_y, sound_param;
} call_ai_spawnRandomPatternAttacks_result;
PatternAttackResult spawn_random_pattern_attacks(BattleObject *battle);
static inline call_ai_spawnRandomPatternAttacks_result call_ai_spawnRandomPatternAttacks(BattleObject *attacker) {
    PatternAttackResult result = spawn_random_pattern_attacks(attacker);
    return (call_ai_spawnRandomPatternAttacks_result){result.first_column, result.first_row, result.mirror_base};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80FA4FE(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void spawn_attack_collision_region(u32 x, u32 y, BattleObject *battle_object, AIAttackVars *attack_vars);

enum { COUNTER_WINDOW_FRAMES_aiAttack_windUpThenSpawnRandomPattern_80FA4FE = 18, PATTERN_ATTACK_SOUND = 0x14C };

/* Wind up with a counter window, then spawn a random panel pattern of attacks.
 * actor_type_or_mask and collision_address take what setting the counter time or spawning leaves behind;
 * they keep their values while the wind-up is still counting down. */
void update_random_pattern_attack(BattleObject *attacker, AIAttackVars *attackVars, u32 *actor_type_or_mask,
                                  u32 *collision_address) {
    if (attackVars->StepInitialized == 0) {
        /* Open the counter window and start the attack windup. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        CounterResult counter = set_counter_time(COUNTER_WINDOW_FRAMES_aiAttack_windUpThenSpawnRandomPattern_80FA4FE,
                                                 attacker, *collision_address);
        *actor_type_or_mask = counter.actor_type_or_mask;
        *collision_address = counter.collision_address;
        attackVars->AiAttackParamWord = 0;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return;
    }

    s32 framesLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = framesLeft;
    if (framesLeft > 0) {
        return;
    }

    /* Save the attacker's HP and spawn the random attack pattern. */
    attackVars->PanelParamFlags2 = attacker->HP;

    call_ai_spawnRandomPatternAttacks_result target = call_ai_spawnRandomPatternAttacks(attacker);
    attackVars->TargetPanelX = target.panel_x;
    attackVars->TargetPanelY = target.panel_y;

    call_PlaySoundEffect_sub_80FA4FE(PATTERN_ATTACK_SOUND, target.sound_param);
    *actor_type_or_mask = target.panel_y;
    /* The collision region's first argument is the sound ID, still left over from playing it. */
    spawn_attack_collision_region(PATTERN_ATTACK_SOUND, target.panel_y, attacker, attackVars);
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
}

Next aiAttack_windUpThenSpawnRandomPattern_80FA4FE(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_random_pattern_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_stepAttackLunge ── */
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
FrontDirection front_direction_of(BattleObject *obj);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    LUNGE_HIT_MODIFIER_BASE = 3,
    LUNGE_SELF_COLLISION_TYPE = 0x35,
    LUNGE_TARGET_COLLISION_TYPE = 2,
    LUNGE_SPEED_ai_stepAttackLunge = 0x49000 /* horizontal velocity, applied in the facing direction */
};

/* Enemy lunge attack step: the first call places the enemy on the target panel and launches it
 * forward; later calls count the lunge down. */
void step_attack_lunge(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        /* Advance to the next attack step when the lunge ends. */
        s32 remaining = attack->StepTimer - 1;
        attack->StepTimer = remaining;
        if (remaining <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
        }
        return;
    }

    /* Start the lunge from the target panel. */
    attack->StepInitialized = AI_STEP_INITIALIZED;
    u8 targetX = attack->TargetPanelX;
    u8 targetY = attack->TargetPanelY;
    object->PanelX = targetX;
    object->PanelY = targetY;
    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);

    object->CurAnim = CUR_ANIM_COLUMN_ATTACK;
    object->Z16 = BATTLE_OBJ_Z16_SPAWN_INIT;
    update_collision_data(object, LUNGE_HIT_MODIFIER_BASE, LUNGE_SELF_COLLISION_TYPE, LUNGE_TARGET_COLLISION_TYPE);

    /* Unpack the attack's damage and stamina settings. */
    u32 damage = attack->DamageAndExtraDamage;
    CollisionData *collision = object->CollisionDataPtr;
    collision->SelfDamage = damage;
    collision->StaminaDamageCounterDisabler = damage >> 16;

    /* Move forward without sliding. */
    u32 direction = front_direction_of(object).facing_multiplier;
    object->XVelocity = direction * LUNGE_SPEED_ai_stepAttackLunge;
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

    attack->StepTimer = attack->AttackBoost2;
}

Next ai_stepAttackLunge(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    step_attack_lunge(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_slideAcrossPanelsStep_80FA5B4 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnResult_sub_80D4C0A spawn_attack_child(AIAttackVars *attack_vars, u32 element_mask, u32 pos_y, u32 pos_z,
                                           u32 spawn_params, BattleObject *parent);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 set_scratch_objects_flag_on(AIAttackVars *attack_vars);

enum {
    SLIDE_ATTACK_ANIMATION_aiAttack_slideAcrossPanelsStep_80FA5B4 = 0x16,
    SLIDE_ATTACK_SOUND = 0xF0,
    SLIDE_ATTACK_STEP_MASK = 0xFF,
    SLIDE_PANEL_WIDTH = 0x28 << 16, /* one panel in 16.16 world units */
    SLIDE_PANEL_COUNT = 6,
    SLIDE_DISTANCE_PER_FRAME = 0x49000, /* 16.16 world units */
};

/* One tick of an attack that slides the object across the panels.
 * The first tick starts the animation, sound and linked hit object and sets the timer;
 * later ticks move the object and keep its panel and collision data up to date. */
void slide_across_panels_step(BattleObject *object, AIAttackVars *attack, u32 pos_y, u32 pos_z) {
    if (attack->StepInitialized == 0) {
        /* Start the slide and time it for six panels of travel. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = SLIDE_ATTACK_ANIMATION_aiAttack_slideAcrossPanelsStep_80FA5B4;
        play_sound_effect(SLIDE_ATTACK_SOUND, pos_y);
        spawn_attack_child(attack, SLIDE_ATTACK_STEP_MASK, pos_y, pos_z, 1, object);

        attack->StepTimer = bios_divide(SLIDE_PANEL_WIDTH * SLIDE_PANEL_COUNT, SLIDE_DISTANCE_PER_FRAME).quotient;
        return;
    }

    u8 previousPanel = object->PanelX;
    u32 velocity = object->XVelocity;
    u32 x = object->XCoord;
    object->XCoord = x + velocity;

    /* Clear the collision region for hits matching this alliance's mask. */
    CollisionData *collision = object->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision;
    u8 alliance = object->Alliance;
    u32 mask = byte_80FA63C[alliance];
    if (flags & mask) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    update_object_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
    if (object->PanelX != previousPanel) {
        set_collision_region_object_setCollisionRegion(object, 1);
    }

    /* A nonzero attack parameter ends the slide immediately. */
    if (attack->AiAttackParamWord == 0) {
        s32 remaining = attack->StepTimer - 1;
        attack->StepTimer = remaining;
        if (remaining > 0) {
            return;
        }
    }

    set_scratch_objects_flag_on(attack);
    attack->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
}

Next aiAttack_slideAcrossPanelsStep_80FA5B4(void) {
    slide_across_panels_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepLandOnFuturePanel_80FA644 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80FA644(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80FA644(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_80FA644(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_80FA644(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);

enum {
    LANDING_CLEARED_FLAGS = 0x40, /* object flag cleared on landing */
    LANDED_SELF_TABLE_ARG = 1,
    LANDED_TARGET_TABLE_ARG = 2,
    LANDED_HIT_MODIFIER_BASE_sub_80FA644 = 3,
    LANDED_TIMER_FRAMES = 9
};

/* Attack step: the first call lands the object on its future panel, later calls count down to the hit
 * step. */
void update_attack_landing_sub_80FA644(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        s32 timer = attack->StepTimer - 1;
        attack->StepTimer = timer;
        if (timer <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_HIT;
        }
        return;
    }

    attack->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_COUNTDOWN;

    /* Land on the reserved panel and release its reservation. */
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;
    call_object_removePanelReserve_sub_80FA644(panelX, panelY, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_sub_80FA644(object);
    update_collision_panels_object_updateCollisionPanels(object);
    object->Z16 = 0;

    call_object_clearFlag_sub_80FA644(LANDING_CLEARED_FLAGS, object);
    call_object_setFlag1_sub_80FA644(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    call_object_clearFlag_sub_80FA644(1u << 0x16, object);
    update_collision_data(object, LANDED_HIT_MODIFIER_BASE_sub_80FA644, LANDED_SELF_TABLE_ARG, LANDED_TARGET_TABLE_ARG);

    /* Both collision fields use the low half of the packed damage value. */
    u32 packedDamage = object->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collision = object->CollisionDataPtr;
    collision->SelfDamage = packedDamage;
    collision->StaminaDamageCounterDisabler = packedDamage;

    attack->StepTimer = LANDED_TIMER_FRAMES;
}

Next aiAttack_stepLandOnFuturePanel_80FA644(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    update_attack_landing_sub_80FA644(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitTick ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Attack step that idles for AttackDuration frames, then leaves the attack state.
 * StepInitialized doubles as the "timer already started" flag during this step.
 * Returns what leaving the attack state produced, or `untouched` while still waiting. */
ExitAttackResult attack_wait_tick(BattleObject *obj, AIAttackVars *attackVars, ExitAttackResult untouched) {
    if (attackVars->StepInitialized == 0) {
        /* First tick: switch to animation 0 and start the countdown. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = 0;
        attackVars->StepTimer = attackVars->AttackDuration;
        return untouched;
    }

    s32 framesLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = framesLeft;
    if (framesLeft <= 0) {
        return exit_attack_state_object_exitAttackState(obj);
    }
    return untouched;
}

Next ai_attackWaitTick(void) {
    ExitAttackResult untouched = {.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF};
    ExitAttackResult result = attack_wait_tick(G(BattleObject, R5), G(AIAttackVars, R7), untouched);
    RETURN_TO_CALLER();
}

/* ── ai_attackCallElementHandler ── */
/* the handlers of off_80FA6E8 (typed functions, called directly) */
void attack_lunge_step(BattleObject *object, AIAttackVars *attack);
void move_to_future_panel_then_hit(BattleObject *object, AIAttackVars *attack, u32 collisionDataAddr,
                                   CollisionPanelsResult *panels);
void play_sound_and_wait_step(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 collision_address);
void play_attack_cue_and_wait(u32 soundParam, BattleObject *battleObject, AIAttackVars *attackVars);
void update_dash_attack(BattleObject *object, AIAttackVars *attack, u32 soundArg);
void attack_step_generic(BattleObject *object, AIAttackVars *attack);
void update_attack_panel_move(BattleObject *object, AIAttackVars *attack);
ExitAttackResult tick_attack_windup(BattleObject *object, AIAttackVars *attackVars);
/* Selectors of off_80FA6E8 (a byte offset; the ROM words, in order: 0x080fa709, 0x080fa781, 0x080fa7c3, 0x080fa7f3, 0x080fa81f, 0x080fa8f1, 0x080fa969, 0x080fa9e1). */
enum {
    RUN_AI_ATTACK_LUNGE_STEP = 0,
    RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_THEN_HIT_80FA780 = 4,
    RUN_AI_ATTACK_PLAY_SOUND_AND_WAIT_STEP_80FA7C2 = 8,
    RUN_AI_ATTACK_PLAY_CUE_AND_WAIT_STEP_80FA7F2 = 12,
    RUN_BATTLE_AI_ATTACK_DASH_FORWARD_STEP_80FA81E = 16,
    RUN_AI_ATTACK_STEP_GENERIC = 20,
    RUN_BATTLE_AI_ATTACK_MOVE_TO_FUTURE_PANEL_STEP_80FA968 = 24,
    RUN_OBJECT_AI_ATTACK_WINDUP_TICK = 28,
};

static void run_attack_element(AIAttackVars *attackVars, BattleObject *object) {
    /* AttackStep is a byte offset into the attackVars handler table. */
    u8 element = attackVars->AttackStep;
    switch (element) {
    case RUN_AI_ATTACK_LUNGE_STEP:
        attack_lunge_step(object, attackVars);
        break;
    case RUN_AI_ATTACK_MOVE_TO_FUTURE_PANEL_THEN_HIT_80FA780: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        move_to_future_panel_then_hit(object, attackVars, 0, &panels);
        break;
    }
    case RUN_AI_ATTACK_PLAY_SOUND_AND_WAIT_STEP_80FA7C2:
        play_sound_and_wait_step(object, attackVars, 0, 0);
        break;
    case RUN_AI_ATTACK_PLAY_CUE_AND_WAIT_STEP_80FA7F2:
        play_attack_cue_and_wait(0, object, attackVars);
        break;
    case RUN_BATTLE_AI_ATTACK_DASH_FORWARD_STEP_80FA81E:
        update_dash_attack(object, attackVars, 0);
        break;
    case RUN_AI_ATTACK_STEP_GENERIC:
        attack_step_generic(object, attackVars);
        break;
    case RUN_BATTLE_AI_ATTACK_MOVE_TO_FUTURE_PANEL_STEP_80FA968:
        update_attack_panel_move(object, attackVars);
        break;
    case RUN_OBJECT_AI_ATTACK_WINDUP_TICK:
        tick_attack_windup(object, attackVars);
        break;
    default: /* out of domain: byte offset 32 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

Next ai_attackCallElementHandler(void) {
    u32 attackVars = R7;
    run_attack_element(G(AIAttackVars, attackVars), G(BattleObject, R5));
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_attackLungeStep ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

typedef struct {
    u32 x, y;
} LungePanel;

/* Run the attack's panel selection callback to get the column and row to lunge to. */
static LungePanel choose_lunge_panel(u32 callback, u32 target, u32 requiredFlags, u32 forbiddenFlags,
                                     BattleObject *object, AIAttackVars *vars) {
    AiPanelPosition panel = choose_ai_target_panel(target, callback, requiredFlags, forbiddenFlags, object, vars);
    return (LungePanel){panel.x, panel.y};
}

void attack_lunge_step(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        /* Advance to the next step when the lunge timer expires. */
        s32 remaining = attack->StepTimer - 1;
        attack->StepTimer = remaining;
        if (remaining <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_START;
        }
        return;
    }

    attack->StepInitialized = AI_STEP_INITIALIZED;

    if (object_can_move(object)) {
        /* Choose a destination using the alliance-specific panel masks. */
        u32 alliance = object->Alliance;
        const Rec_byte_80FA770 *masks = &byte_80FA770[alliance];
        u32 requiredFlags = masks->unk_00;
        u32 forbiddenFlags = masks->unk_04;
        BattleObject *target = attack->TargetObjectPtr;
        u32 callback = attack->PanelChooseCallback;
        LungePanel panel =
            choose_lunge_panel(callback, (uintptr_t)target, requiredFlags, forbiddenFlags, object, attack);

        if (panel.x != 0) {
            /* Reserve the destination and start the four-frame lunge. */
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->AiAttackParamWord = 0;
            attack->AttackSucceeded = 1;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
            return;
        }
    }

    /* Cancel the attack if movement is blocked or no panel was found. */
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

Next ai_attackLungeStep(void) {
    attack_lunge_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToFuturePanelThenHit_80FA780 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_moveToFuturePanelThenHit_80FA780(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_aiAttack_moveToFuturePanelThenHit_80FA780(u32 clear_mask,
                                                                                   BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_aiAttack_moveToFuturePanelThenHit_80FA780(u32 flagBits, BattleObject *object) {
    SetFlagResult result = object_set_flag1(flagBits, object);
    return (u32)(uintptr_t)result.collisionData;
}

enum { MOVE_START_CLEAR_MASK = 0x40, MOVE_TO_HIT_DELAY_FRAMES = 9 };

/* Move to the planned panel, then wait for the hit phase. */
void move_to_future_panel_then_hit(BattleObject *object, AIAttackVars *attack, u32 collisionDataAddr,
                                   CollisionPanelsResult *panels) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;

        u8 panelX = object->FuturePanelX;
        u8 panelY = object->FuturePanelY;
        object->PanelX = panelX;
        object->PanelY = panelY;

        /* Refresh the object's position and mark it as moving. */
        call_object_setCoordinatesFromPanels_aiAttack_moveToFuturePanelThenHit_80FA780(object);
        *panels = update_collision_panels_object_updateCollisionPanels(object);
        call_object_clearFlag_aiAttack_moveToFuturePanelThenHit_80FA780(MOVE_START_CLEAR_MASK, object);
        collisionDataAddr = call_object_setFlag1_aiAttack_moveToFuturePanelThenHit_80FA780(
            1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

        attack->StepTimer = MOVE_TO_HIT_DELAY_FRAMES;
    } else {
        /* Advance to the hit phase when the delay expires. */
        s32 timer = attack->StepTimer - 1;
        attack->StepTimer = timer;
        if (timer <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
    }
}

Next aiAttack_moveToFuturePanelThenHit_80FA780(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    move_to_future_panel_then_hit(G(BattleObject, R5), G(AIAttackVars, R7), R1, &panels);
    RETURN_TO_CALLER();
}

/* ── aiAttack_playSoundAndWaitStep_80FA7C2 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum { STEP_BACK_SOUND_EFFECT = 0xE6, STEP_BACK_COUNTER_FRAMES = 12 };

/* What the counter-time setup leaves for the caller; both values pass through unchanged while waiting. */

void play_sound_and_wait_step(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 collision_address) {
    if (attack->StepInitialized == 0) {
        /* Start the step-back animation and open the counter window. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_STEP_BACK;
        play_sound_effect(STEP_BACK_SOUND_EFFECT, sound_param);
        set_counter_time(STEP_BACK_COUNTER_FRAMES, object, collision_address);
        attack->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        return;
    }

    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining <= 0) {
        /* Advance AttackStep and clear StepInitialized in one halfword store. */
        const u16 nextStep = AI_ATTACK_STEP_INTRO;
        __builtin_memcpy(attack, &nextStep, sizeof(nextStep));
    }
}

Next aiAttack_playSoundAndWaitStep_80FA7C2(void) {
    play_sound_and_wait_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_playCueAndWaitStep_80FA7F2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_aiAttack_playCueAndWaitStep_80FA7F2(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    ATTACK_CUE_SOUND_aiAttack_playCueAndWaitStep_80FA7F2 = 0x1C0 /* sound effect played as the attack starts */
};

void play_attack_cue_and_wait(u32 soundParam, BattleObject *battleObject, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* Start the attack animation and play its cue once. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = CUR_ANIM_PANEL_MOVE;
        call_PlaySoundEffect_aiAttack_playCueAndWaitStep_80FA7F2(ATTACK_CUE_SOUND_aiAttack_playCueAndWaitStep_80FA7F2,
                                                                 soundParam);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
        return;
    }

    /* Advance the attack when the wait expires. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }
}

Next aiAttack_playCueAndWaitStep_80FA7F2(void) {
    play_attack_cue_and_wait(R2, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackDashForwardStep_80FA81E ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
FrontDirection front_direction_of(BattleObject *obj);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SpawnResult_sub_80D4C0A spawn_attack_child(AIAttackVars *attack_vars, u32 element_mask, u32 pos_y, u32 pos_z,
                                           u32 spawn_params, BattleObject *parent);
LinkedChildSpawn_80E7896 spawn_linked_child_80E7896(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    DASH_START_SOUND_battle_aiAttackDashForwardStep_80FA81E = 0x1C1,
    DASH_END_SOUND_battle_aiAttackDashForwardStep_80FA81E = 0xE5,
    DASH_HIT_MODIFIER_BASE = 3,
    DASH_SELF_COLLISION_TYPE_battle_aiAttackDashForwardStep_80FA81E = 0x35,
    DASH_TARGET_COLLISION_TYPE_battle_aiAttackDashForwardStep_80FA81E = 2,
    DASH_SPEED = 0x120000,
    DASH_PANEL_WIDTH_battle_aiAttackDashForwardStep_80FA81E = 0x280000,
    DASH_LEFTMOST_COLUMN = 1,
    DASH_RIGHTMOST_COLUMN = 6,
    DASH_ELEMENT_MASK = 0xFF,
    DASH_HIT_OBJECT_PARAMS = 1,
    DASH_CHILD_Z_battle_aiAttackDashForwardStep_80FA81E = 0xC00,
    DASH_CHILD_PARAMS_battle_aiAttackDashForwardStep_80FA81E = 0xC00,
    DASH_COLLISION_REGION = 1
};

void update_dash_attack(BattleObject *object, AIAttackVars *attack, u32 soundArg) {
    if (attack->StepInitialized == 0) {
        /* Set up the dash and its contact damage. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        play_sound_effect(DASH_START_SOUND_battle_aiAttackDashForwardStep_80FA81E, soundArg);
        CollisionRefresh collisionSetup = refresh_collision_data(
            object, DASH_HIT_MODIFIER_BASE, DASH_SELF_COLLISION_TYPE_battle_aiAttackDashForwardStep_80FA81E,
            DASH_TARGET_COLLISION_TYPE_battle_aiAttackDashForwardStep_80FA81E);

        u32 damage = attack->DamageAndExtraDamage;
        CollisionData *collision = object->CollisionDataPtr;
        collision->SelfDamage = damage;
        collision->StaminaDamageCounterDisabler = damage >> 16;

        u32 direction = front_direction_of(object).facing_multiplier;
        object->XVelocity = direction * DASH_SPEED;
        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
        u32 objectFlags = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object).flags;

        /* Spawn the hit object and the linked child that accompanies the dash. */
        SpawnResult_sub_80D4C0A hitObject =
            spawn_attack_child(attack, DASH_ELEMENT_MASK, objectFlags, collisionSetup.self_damage.collision_addr,
                               DASH_HIT_OBJECT_PARAMS, object);
        LinkedChildSpawn_80E7896 child =
            spawn_linked_child_80E7896(hitObject.attack_address_or_hit_flag, hitObject.element_mask_or_object_flags,
                                       DASH_CHILD_Z_battle_aiAttackDashForwardStep_80FA81E,
                                       DASH_CHILD_PARAMS_battle_aiAttackDashForwardStep_80FA81E, object);
        attack->AiAttackParamWord = (uintptr_t)child.spawned.object;

        /* Dash toward the far edge of the opposing side. */
        u32 panelX = object->PanelX;
        u32 panels = object->Alliance ? panelX - DASH_LEFTMOST_COLUMN : DASH_RIGHTMOST_COLUMN - panelX;
        attack->StepTimer =
            bios_divide(panels * DASH_PANEL_WIDTH_battle_aiAttackDashForwardStep_80FA81E, DASH_SPEED).quotient;
        return;
    }

    u32 previousPanelX = object->PanelX;
    u32 velocity = object->XVelocity;
    object->XCoord += velocity;

    CollisionData *collision = object->CollisionDataPtr;
    u32 hitFlags = collision->FlagsFromCollision;
    u32 alliance = object->Alliance;
    u32 hitMask = byte_80FA960[alliance];
    if (hitFlags & hitMask) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    /* Reactivate the collision region upon entering a new panel. */
    u32 rowMagnitude;
    update_object_panels_with_row_magnitude(object, &rowMagnitude);
    CollisionPanelsResult panels = update_collision_panels_object_updateCollisionPanels(object);
    if (object->PanelX != previousPanelX) {
        set_collision_region_object_setCollisionRegion(object, DASH_COLLISION_REGION);
    }

    s32 framesLeft = attack->StepTimer - 1;
    attack->StepTimer = framesLeft;
    if (framesLeft <= 0) {
        play_sound_effect(DASH_END_SOUND_battle_aiAttackDashForwardStep_80FA81E, panels.old_x);
        attack->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    }
}

Next battle_aiAttackDashForwardStep_80FA81E(void) {
    u32 savedR4 = R4;
    update_dash_attack(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepGeneric ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void spawn_attack_on_shuffled_panels(BattleObject *self, AIAttackVars *attack);

enum {
    STEP_BASE_FRAMES = 20, /* added to AttackBoost2 to get the length of one wave */
    SHAKE_MAGNITUDE_ai_attackStepGeneric = 1,
    SHAKE_FRAMES = 10,
    SHAKE_RENEW_FRAMES = 10 /* frames between two camera shake restarts */
};

void attack_step_generic(BattleObject *object, AIAttackVars *attack) {
    /* Start a new wave of attacks on shuffled panels. */
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        spawn_attack_on_shuffled_panels(object, attack);

        attack->StepTimer = attack->AttackBoost2 + STEP_BASE_FRAMES;
        camera_initShakeEffect(SHAKE_MAGNITUDE_ai_attackStepGeneric, SHAKE_FRAMES);
        attack->ChargeCycles = SHAKE_RENEW_FRAMES;
    }

    /* Renew the camera shake periodically. */
    s32 shakeTimer = attack->ChargeCycles - 1;
    attack->ChargeCycles = shakeTimer;
    if (shakeTimer <= 0) {
        camera_initShakeEffect(SHAKE_MAGNITUDE_ai_attackStepGeneric, SHAKE_FRAMES);
        attack->ChargeCycles = SHAKE_RENEW_FRAMES;
    }

    /* Clear the collision region on a matching hit for this alliance. */
    CollisionData *collision = object->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision;
    u32 alliance = object->Alliance;
    /* The result is the mask table's address, or 0 once the region has been cleared. */
    if (byte_80FA960[alliance] & flags) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    s32 stepTimer = attack->StepTimer - 1;
    attack->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return;
    }

    /* Prepare the next wave or advance to the final attack step. */
    s32 wavesLeft = attack->TimerOrCycles - 1;
    attack->TimerOrCycles = wavesLeft;
    if (wavesLeft > 0) {
        attack->StepInitialized = 0;
    } else {
        attack->StepAndInitFlag = AI_ATTACK_STEP_HIT;
    }
}

Next ai_attackStepGeneric(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    AIAttackVars *attack = G(AIAttackVars, R7);
    attack_step_generic(G(BattleObject, R5), attack);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = (u32)(uintptr_t)attack;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackMoveToFuturePanelStep_80FA968 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80FA968(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80FA968(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_80FA968(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_80FA968(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_80FA968(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

SetWordResult request_object_despawn(BattleObject *object, u32 previousValue);

enum {
    FLAG_CLEARED_ON_MOVE = 0x40,    /* object flag dropped before the move starts */
    MOVE_SELF_COLLISION_TYPE = 1,   /* collision type table argument for the object itself */
    MOVE_TARGET_COLLISION_TYPE = 2, /* collision type table argument for its targets */
    MOVE_HIT_MODIFIER_BASE = 3,
    PANEL_MOVE_WAIT_FRAMES_battle_aiAttackMoveToFuturePanelStep_80FA968 = 9,
};

/* AI attack step: move onto the reserved panel on the first tick, then wait before the next step. */
void update_attack_panel_move(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        s32 remaining = attack->StepTimer - 1;
        attack->StepTimer = remaining;
        if (remaining <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
        }
        return;
    }

    attack->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    /* Move onto the reserved panel and refresh collision positions. */
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;
    call_object_removePanelReserve_sub_80FA968(panelX, panelY, (uintptr_t)object);
    call_object_setCoordinatesFromPanels_sub_80FA968(object);
    update_collision_panels_object_updateCollisionPanels(object);

    call_object_clearFlag_sub_80FA968(FLAG_CLEARED_ON_MOVE, object);
    call_object_setFlag1_sub_80FA968(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    call_object_clearFlag_sub_80FA968(1u << 22, object);
    update_collision_data(object, MOVE_HIT_MODIFIER_BASE, MOVE_SELF_COLLISION_TYPE, MOVE_TARGET_COLLISION_TYPE);
    call_object_setCollisionRegion_sub_80FA968(1, object);

    u32 packedDamage = object->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collision = object->CollisionDataPtr;
    u16 damage = packedDamage;
    collision->SelfDamage = damage;
    /* The original also uses the low byte of damage for this field. */
    collision->StaminaDamageCounterDisabler = damage;

    attack->StepTimer = PANEL_MOVE_WAIT_FRAMES_battle_aiAttackMoveToFuturePanelStep_80FA968;
    u32 damageHighHalf = packedDamage >> 16;
    if (attack->AiAttackParamWord != 0) {
        BattleObject *target = attack->AiAttackParamObject;
        damageHighHalf = request_object_despawn(target, damageHighHalf).outValue;
    }
}

Next battle_aiAttackMoveToFuturePanelStep_80FA968(void) {
    update_attack_panel_move(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── object_aiAttackWindupTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Per-frame windup tick. On the first frame it arms the attack and loads the
 * step timer from the attack duration. Afterwards it counts the timer down and
 * leaves the attack state once it runs out. */
ExitAttackResult tick_attack_windup(BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* Start the windup and load its full duration. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attackVars->StepTimer = attackVars->AttackDuration;
        return ATTACK_GOES_ON;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining <= 0) {
        return exit_attack_state_object_exitAttackState(object);
    }

    return ATTACK_GOES_ON;
}

Next object_aiAttackWindupTick(void) {
    ExitAttackResult result = tick_attack_windup(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomAdjacentPanel ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PositiveRngResult step_positive_rng(void);

enum {
    NEIGHBOR_COUNT_ai_pickRandomAdjacentPanel = 8,
    PACKED_PANEL_X_MASK_ai_pickRandomAdjacentPanel = 7,
};

typedef struct {
    u32 x;
    u32 y;
    u32 quotientOrPanelIndex; /* RNG division quotient if a panel was picked, else the last panel check's index */
} PickedPanel_ai_pickRandomAdjacentPanel;

/* Pick one entry of a non-empty list of packed panels (x | y << 4) at random. */
static PickedPanel_ai_pickRandomAdjacentPanel pick_from_list(const u8 *panels, u32 count) {
    u32 random = step_positive_rng().value;
    BiosDivision division = bios_divide(random, count);
    u8 packed = panels[division.remainder];
    PickedPanel_ai_pickRandomAdjacentPanel picked;

    picked.x = packed & PACKED_PANEL_X_MASK_ai_pickRandomAdjacentPanel;
    picked.y = packed >> 4;
    picked.quotientOrPanelIndex = division.magnitude;
    return picked;
}

/* Choose a random panel among the 8 around `object` that passes the panel check.
 * Panels outside the row of `avoidObject` are preferred; that row is used only
 * if nothing else qualifies. Returns x = 0 if no neighbor qualifies (y is then
 * the row of the last neighbor tried). */
static PickedPanel_ai_pickRandomAdjacentPanel pick_random_adjacent_panel_ai_pickRandomAdjacentPanel(
    Rec_pick_random_adjacent_panel_ai_pickRandomAdjacentPanel_avoidObject *avoidObject, u32 requiredFlags,
    u32 forbiddenFlags, Rec_pick_random_adjacent_panel_ai_pickRandomAdjacentPanel_object *object) {
    u32 avoidRow = avoidObject->unk_13;
    u8 preferred[NEIGHBOR_COUNT_ai_pickRandomAdjacentPanel];
    u8 fallback[NEIGHBOR_COUNT_ai_pickRandomAdjacentPanel];
    u32 preferredCount = 0;
    u32 fallbackCount = 0;
    u32 y = 0;
    u32 checkedIndex = forbiddenFlags;
    PickedPanel_ai_pickRandomAdjacentPanel none;

    for (u32 i = 0; i < NEIGHBOR_COUNT_ai_pickRandomAdjacentPanel; i++) {
        /* table of signed (dx, dy) pairs */
        const Rec_byte_80FAA9C *offset = &byte_80FAA9C[i];
        s32 dx = offset->unk_00;
        s32 dy = offset->unk_01;
        u32 x = dx + object->unk_12;
        y = dy + object->unk_13;

        checkedIndex = forbiddenFlags;
        PanelTest test = test_panel_with_checked_index(x, y, requiredFlags, forbiddenFlags, &checkedIndex);
        if (test.check.result == 0) {
            continue;
        }

        u8 packed = x | (y << 4);
        if (y != avoidRow) {
            preferred[preferredCount++] = packed;
        } else {
            fallback[fallbackCount++] = packed;
        }
    }

    if (preferredCount != 0) {
        return pick_from_list(preferred, preferredCount);
    }
    if (fallbackCount != 0) {
        return pick_from_list(fallback, fallbackCount);
    }

    none.x = 0;
    none.y = y;
    none.quotientOrPanelIndex = checkedIndex;
    return none;
}

/* ai_pickRandomAdjacentPanel(r0 = object whose row to avoid, r2, r3 = panel check
 * parameters, r5 = self) -> r0 = panel x (0 if none), r1 = panel y */
Next ai_pickRandomAdjacentPanel(void) {
    u32 savedR7 = R7;
    PickedPanel_ai_pickRandomAdjacentPanel picked = pick_random_adjacent_panel_ai_pickRandomAdjacentPanel(
        G(Rec_pick_random_adjacent_panel_ai_pickRandomAdjacentPanel_avoidObject, R0), R2, R3,
        G(Rec_pick_random_adjacent_panel_ai_pickRandomAdjacentPanel_object, R5));
    R0 = picked.x;
    R1 = picked.y;
    R3 = picked.quotientOrPanelIndex;
    R7 = savedR7; /* the caller's value is kept */
    RETURN_TO_CALLER();
}

/* ── object_checkIndexedPanelState ── */
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

typedef struct {
    u32 matched_x; /* the table's panel X if the panel passes the flag check, else 0 */
    u32 panel_y;   /* the table's panel Y, whatever the check says */
} IndexedPanelResult;

/* Pick the panel coordinates for the object's alliance from byte_80FAAD0 and test
 * that panel's flags: all of wanted_set must be set and none of wanted_clear.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static IndexedPanelResult check_indexed_panel_state(BattleObject *panel_obj, u32 wanted_set, u32 wanted_clear,
                                                    u32 *checked_index) {
    const Rec_byte_80FAAD0 *entry = &byte_80FAAD0[panel_obj->Alliance];
    u32 panel_x = entry->unk_00;
    u32 panel_y = entry->unk_01;
    IndexedPanelResult out;

    out.panel_y = panel_y;
    if (test_panel_with_checked_index(panel_x, panel_y, wanted_set, wanted_clear, checked_index).check.result != 0) {
        out.matched_x = panel_x;
    } else {
        out.matched_x = 0;
    }
    return out;
}

/* object_checkIndexedPanelState(r2, r3, r5 = panel object) -> r0, r1 */
Next object_checkIndexedPanelState(void) {
    IndexedPanelResult result = check_indexed_panel_state(G(BattleObject, R5), R2, R3, &R3);
    R0 = result.matched_x;
    R1 = result.panel_y;
    RETURN_TO_CALLER();
}

/* ── object_pickFilteredPanelFacingOrRandom ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);

/* object_pickFilteredPanelFacingOrRandom: 080FAAD4-080FAB2C (THUMB).
 * Takes the first filtered panel straight ahead of the facing object. If there is none,
 * picks a random candidate from the other filtered panels. */

enum {
    LEFT_EDGE_COLUMN_object_pickFilteredPanelFacingOrRandom = 1,       /* row search start for alliance 0 */
    RIGHT_EDGE_COLUMN_object_pickFilteredPanelFacingOrRandom = 6,      /* row search start for the other alliance */
    PANEL_LIST_CAPACITY_object_pickFilteredPanelFacingOrRandom = 0x18, /* room for the candidate panels */
    PACKED_PANEL_X_MASK_object_pickFilteredPanelFacingOrRandom =
        7 /* a list entry holds x in the low bits, y in the high nibble */
};

typedef struct {
    u32 panelX;           /* column of the picked panel, or 0 if none */
    u32 panelY;           /* row of the picked panel */
    u32 filterOrQuotient; /* forbidden filter, or the division quotient after a random pick */
} PanelPick_object_pickFilteredPanelFacingOrRandom;

static PanelPick_object_pickFilteredPanelFacingOrRandom pick_panel_facing_or_random(BattleObject *srcObj,
                                                                                    u32 requiredFlags,
                                                                                    u32 forbiddenFlags,
                                                                                    BattleObject *facingObj) {
    u32 row = srcObj->PanelY;

    /* Search from the edge column that matches the facing object's alliance. */
    u32 startColumn = LEFT_EDGE_COLUMN_object_pickFilteredPanelFacingOrRandom;
    if (facingObj->Alliance != 0) {
        startColumn = RIGHT_EDGE_COLUMN_object_pickFilteredPanelFacingOrRandom;
    }

    /* First panel straight ahead of the facing object. */
    u32 columnStep = front_direction_of(facingObj).facing_multiplier;
    PanelSearch_object_getFirstPanelInDirectionFiltered ahead =
        find_first_panel_in_direction(startColumn, row, requiredFlags, forbiddenFlags, columnStep);
    if (ahead.panelX != 0) {
        PanelPick_object_pickFilteredPanelFacingOrRandom found = {ahead.panelX, ahead.panelY, ahead.forbiddenFlags};
        return found;
    }

    /* No panel ahead: collect the other filtered candidates. */
    u8 candidates[PANEL_LIST_CAPACITY_object_pickFilteredPanelFacingOrRandom];
    s32 candidateCount = get_other_panels_filtered(requiredFlags, forbiddenFlags, facingObj, candidates);
    if (candidateCount == 0) {
        PanelPick_object_pickFilteredPanelFacingOrRandom none = {0, 0, forbiddenFlags};
        return none;
    }

    /* Random candidate: index is the remainder of the RNG value by the count. */
    s32 rng = step_positive_rng().value;
    s32 quotient = rng / candidateCount;
    s32 index = rng % candidateCount;
    u32 entry = candidates[index];
    u32 absQuotient = quotient < 0 ? -quotient : quotient;

    PanelPick_object_pickFilteredPanelFacingOrRandom picked = {
        entry & PACKED_PANEL_X_MASK_object_pickFilteredPanelFacingOrRandom, entry >> 4, absQuotient};
    return picked;
}

Next object_pickFilteredPanelFacingOrRandom(void) {
    /* Hold the entry values of r4 and r7 across the callees. */
    u32 savedR4 = R4, savedR7 = R7;
    PanelPick_object_pickFilteredPanelFacingOrRandom picked =
        pick_panel_facing_or_random(G(BattleObject, R0), R2, R3, G(BattleObject, R5));
    R0 = picked.panelX;
    R1 = picked.panelY;
    R3 = picked.filterOrQuotient;
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackSpawnCollisionRegion_80FAB2C ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* Fixed arguments this attack gives object_spawnCollisionRegion */
#define ATTACK_REGION_PARAMS 0x0605FF01

/* Spawn the attack's collision region at the given panel for the attacking
 * object. The attack's hit element flags are the region's element; it has no
 * spawn height, damage or region colors of its own. */
static CollisionRegionResult spawn_attack_region(u32 panel_x, u32 panel_y, BattleObject *attacker,
                                                 AIAttackVars *attack_vars) {
    return spawn_collision_region_impl(panel_x, panel_y, attack_vars->HitElementFlags, 0, ATTACK_REGION_PARAMS,
                                       attacker, 0, 0);
}

void spawn_attack_collision_region(u32 x, u32 y, BattleObject *battle_object, AIAttackVars *attack_vars) {
    spawn_attack_region(x, y, battle_object, attack_vars);
}

Next battle_aiAttackSpawnCollisionRegion_80FAB2C(void) {
    CollisionRegionResult region = spawn_attack_region(R0, R1, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_spawnRandomPatternAttacks ── */
PositiveRngResult step_positive_rng(void);
void spawn_type3_from_source(u32 panelX, u32 panelY, u32 element, u32 extraParam, u32 spawnParams, BattleObject *source,
                             u32 damage, u32 *ownerSlot);
BattleObject *spawn_child_object_80D50FC(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                         BattleObject *parent, u32 damage, BattleObject **ownerSlot);

enum {
    PATTERN_INDEX_MASK = 3,                                    /* four patterns */
    LAST_PANEL_COLUMN_ai_spawnRandomPatternAttacks = 7,        /* column mirroring is 7 - column */
    PATTERN_SPAWN_ELEMENT = 0x10,                              /* element given to the two column-pair attacks */
    AI_ATTACK_VARS_OFFSET_ai_spawnRandomPatternAttacks = 0xA0, /* attack variables inside the AI data */
    SPAWN_EXTRA_OFFSET = 0x34, /* sub-block of the attack variables handed to the spawns */
    FIRST_ATTACK_SLOT = 0,
    SECOND_ATTACK_SLOT = 1,
    CHILD_ENTITY_SLOT = 2
};

/* AI data, layout as this function uses it: only the attack variables. */
typedef struct {
    u8 pad_00[AI_ATTACK_VARS_OFFSET_ai_spawnRandomPatternAttacks];
    AIAttackVars attack_vars;
} PatternAttackerAIData;

/* Attack variables, layout as this function uses it: only the sub-block whose address the spawns get. */
typedef struct {
    u8 pad_00[SPAWN_EXTRA_OFFSET];
    u8 unk_34;
} PatternAttackVarsBlock;

/* Mirrors a panel column for objects with a non-zero Alliance, which face the other way. */
static u32 mirror_column_if_needed(u32 column, u32 alliance) {
    return (alliance != 0) ? LAST_PANEL_COLUMN_ai_spawnRandomPatternAttacks - column : column;
}

/* Picks one of four 6-byte pattern rows at random, spawns two type-3 attacks from
 * the row's column pairs, then spawns a pattern entity at the object's panel. */
static PatternAttackResult spawn_pattern_attacks_from_vars(BattleObject *battle, AIAttackVars *attack_vars) {
    PatternAttackResult result;
    PositiveRngResult rng = step_positive_rng();
    const Rec_byte_80FABD4 *row = &byte_80FABD4[(rng.value & PATTERN_INDEX_MASK)];
    u32 column;
    u32 alliance;
    u32 spawn_params;
    u32 spawn_extra;
    u32 *owner_slots;

    /* First spawn: first column pair of the row. */
    column = mirror_column_if_needed(row->unk_02, battle->Alliance);
    spawn_extra = (uintptr_t)&((PatternAttackVarsBlock *)attack_vars)->unk_34;
    spawn_params = attack_vars->AttackVariant | (attack_vars->AttackBoost2 << 8);
    owner_slots = (u32 *)(uintptr_t)attack_vars->ScratchVarWord;
    spawn_type3_from_source(column, row->unk_03, PATTERN_SPAWN_ELEMENT, spawn_extra, spawn_params, battle,
                            attack_vars->DamageAndExtraDamage, &owner_slots[FIRST_ATTACK_SLOT]);

    /* Second spawn: second column pair, with the boost byte ORed into the first spawn's parameters again. */
    column = mirror_column_if_needed(row->unk_04, battle->Alliance);
    spawn_params |= attack_vars->AttackBoost2 << 8;
    owner_slots = (u32 *)(uintptr_t)attack_vars->ScratchVarWord;
    spawn_type3_from_source(column, row->unk_05, PATTERN_SPAWN_ELEMENT, spawn_extra, spawn_params, battle,
                            attack_vars->DamageAndExtraDamage, &owner_slots[SECOND_ATTACK_SLOT]);

    /* Pattern entity at the object's panel, with the same extra value and parameters. */
    owner_slots = (u32 *)(uintptr_t)attack_vars->ScratchVarWord;
    spawn_child_object_80D50FC(battle->PanelX, battle->PanelY, attack_vars->HitElementFlags, spawn_extra, spawn_params,
                               battle, attack_vars->DamageAndExtraDamage,
                               (BattleObject **)&owner_slots[CHILD_ENTITY_SLOT]);

    /* Results: the row's first two bytes (the first mirrored for non-zero Alliance),
     * and the mirroring base (0 when not mirrored). */
    alliance = battle->Alliance;
    result.first_column = mirror_column_if_needed(row->unk_00, alliance);
    result.first_row = row->unk_01;
    result.mirror_base = (alliance != 0) ? LAST_PANEL_COLUMN_ai_spawnRandomPatternAttacks : 0;
    result.battle = (uintptr_t)battle;
    return result;
}

/* Spawns the random pattern using the attack variables of the object's own AI data. */
PatternAttackResult spawn_random_pattern_attacks(BattleObject *battle) {
    PatternAttackerAIData *ai = (PatternAttackerAIData *)battle->AIDataPtr;
    return spawn_pattern_attacks_from_vars(battle, &ai->attack_vars);
}

Next ai_spawnRandomPatternAttacks(void) {
    /* The object and the other saved registers keep their entry values. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    PatternAttackResult result = spawn_pattern_attacks_from_vars(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.first_column, R1 = result.first_row, R2 = result.mirror_base;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_setScratchObjectsFlagOn_80FABEC ── */
enum { SCRATCH_OBJECT_COUNT = 3 };

/* Activate each non-null scratch object and return the last slot's pointer. */
u32 set_scratch_objects_flag_on(AIAttackVars *attack_vars) {
    Rec_set_scratch_objects_flag_on_object *object = NULL;

    for (u32 slot = 0; slot < SCRATCH_OBJECT_COUNT; ++slot) {
        /* Re-read the scratch table pointer for each slot. */
        Rec_set_scratch_objects_flag_on_object **objects =
            (Rec_set_scratch_objects_flag_on_object **)(uintptr_t)attack_vars->ScratchVarWord;

        object = objects[slot];
        if (object != NULL) {
            object->unk_0B = 1;
        }
    }
    return (uintptr_t)object;
}

Next ai_setScratchObjectsFlagOn_80FABEC(void) {
    set_scratch_objects_flag_on(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackOnShuffledPanels_80FAC34 ── */
PanelRegion get_panel_region(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape, u32 alliance,
                             u8 *out_list);
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
void spawn_attack_from_vars(u32 panelX, u32 panelY, BattleObject *parent, AIAttackVars *vars);

enum {
    SHUFFLED_PANEL_FLAGS = 0x10000, /* panel flags that a listed panel must have */
    SHUFFLED_REGION_SHAPE = 0x10,
    SHUFFLED_PANEL_LIST_SIZE = 0x18
};

/* Spawn the AI's attack on the target's panel, then on further panels picked at random from the region, for up to
 * SubStepIndex attacks in all. */
void spawn_attack_on_shuffled_panels(BattleObject *self, AIAttackVars *attack) {
    u8 panels[SHUFFLED_PANEL_LIST_SIZE];
    const BattleObject *target = attack->TargetObjectPtr;
    spawn_attack_from_vars(target->PanelX, target->PanelY, self, attack);
    u32 count = get_panel_region(target->PanelX, target->PanelY, SHUFFLED_PANEL_FLAGS, 0, SHUFFLED_REGION_SHAPE,
                                 self->Alliance, panels)
                    .count;
    if (count == 0) {
        return;
    }
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(panels, count, count);
    /* The original skips entry 0 without a look at the count: with one panel it attacks a panel that it reads past the
     * end of the list. Here there is no second attack then (docs/ORIGINAL_BUGS.md 42). */
    for (u32 i = 1; i < count; i++) {
        u32 panel = panels[i];
        spawn_attack_from_vars(panel & LISTED_PANEL_COLUMN, panel >> LISTED_PANEL_ROW_SHIFT, self, attack);
        if (i + 1 >= attack->SubStepIndex) {
            break;
        }
    }
}

/* ai_spawnAttackOnShuffledPanels_80FAC34(r5 = battle object, r7 = attack vars) */
Next ai_spawnAttackOnShuffledPanels_80FAC34(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    spawn_attack_on_shuffled_panels(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackFromVars ── */
AttackSpawnResult_object_spawnAttackObject spawn_attack_object_object_spawnAttackObject(u32 panelX, u32 panelY,
                                                                                        u32 element, u32 arg3, u32 arg4,
                                                                                        BattleObject *parent,
                                                                                        u32 damage);

/* Spawn the AI's attack object on the given panel for `parent`, with the hit
 * element and second attack boost taken from its attack-vars block. */
void spawn_attack_from_vars(u32 panelX, u32 panelY, BattleObject *parent, AIAttackVars *vars) {
    u32 element = vars->HitElementFlags;
    u32 attack_boost = vars->AttackBoost2;
    spawn_attack_object_object_spawnAttackObject(panelX, panelY, element, 0, attack_boost, parent,
                                                 vars->ScratchVarWord);
}

/* ai_spawnAttackFromVars: the scratch word of the attack vars is in r6 for the
 * duration of the spawn; r4, r5 and r6 end with their entry values. */
Next ai_spawnAttackFromVars(void) {
    u32 saved_r4 = R4, parent = R5, saved_r6 = R6;
    AIAttackVars *vars = G(AIAttackVars, R7);
    R6 = vars->ScratchVarWord;
    spawn_attack_from_vars(R0, R1, G(BattleObject, parent), vars);
    R4 = saved_r4;
    R5 = parent;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
