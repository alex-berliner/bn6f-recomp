/*
 * battle/enemies/chargeman_ai.c
 * The AI of ChargeMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_aiDispatchTurnHandler ── */
/* Offsets inside a battle object's AI data block. */
enum {
    AI_DATA_STATE = 0x80 /* AI script state (oAIState_*) */
};

/* AI turn handlers, as byte offsets into the handler table. */
enum { SCRIPT_RUN_TURN = 0, SCRIPT_SET_ATTACK_AND_CLEAR = 4 };

/* The AI data block's script state, layout as this function uses it. */
typedef struct {
    u8 pad_00[AI_DATA_STATE];
    AIState state;
} AiDataStateView;

u32 ai_turn_handler(AIState *state, BattleObject *battle_object, AIAttackVars *attack_vars);
u32 set_attack_and_clear_script(BattleObject *object, AIState *ai_state);

/* Dispatch the battle object's AI turn according to its current script id:
 * the normal turn handler, or the one that sets attack 0x0D and clears the
 * script state. */
static void dispatch_ai_turn(BattleObject *object) {
    AIData *ai_data = object->AIDataPtr;
    AIState *ai_state = &((AiDataStateView *)ai_data)->state;
    AIAttackVars *attack_vars = (AIAttackVars *)ai_data->AttackVars;

    switch (ai_state->ScriptId) {
    case SCRIPT_RUN_TURN:
        ai_turn_handler(ai_state, object, attack_vars);
        break;
    case SCRIPT_SET_ATTACK_AND_CLEAR:
        set_attack_and_clear_script(object, ai_state);
        break;
    default: /* past the handler table: never happens */
        break;
    }
}

Next battle_aiDispatchTurnHandler(void) {
    dispatch_ai_turn(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiTurnHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_ai_attack_vars_battle_initAiAttackVars(BattleObject *battleObject, AIAttackVars *attackVars);
/* generated wrapper: battle_initAiAttackVars calls its typed function init_ai_attack_vars_battle_initAiAttackVars directly (C values, no guest registers) */
static inline void call_battle_initAiAttackVars(BattleObject *battleObject, AIAttackVars *attackVars) {
    init_ai_attack_vars_battle_initAiAttackVars(battleObject, attackVars);
}

void init_ai_attack2(BattleObject *battle_object, AIAttackVars *attack_vars);
/* generated wrapper: battle_aiAttack2Init calls its typed function init_ai_attack2 directly (C values, no guest registers) */
static inline void call_battle_aiAttack2Init(BattleObject *battle_object, AIAttackVars *attack_vars) {
    init_ai_attack2(battle_object, attack_vars);
}

void init_ai_attack_turn_vars_and_target(BattleObject *battleObj, AIAttackVars *attackVars);
/* generated wrapper: aiAttack_initTurnVarsAndTarget_80F65EE calls its typed function init_ai_attack_turn_vars_and_target directly (C values, no guest registers) */
static inline void call_aiAttack_initTurnVarsAndTarget_80F65EE(BattleObject *battleObj, AIAttackVars *attackVars) {
    init_ai_attack_turn_vars_and_target(battleObj, attackVars);
}

#define AI_SCRIPT_ID_TURN_END    4
#define AI_TURNS_BEFORE_RETARGET 5

/* Alternate attack phases for five turns, then reset the turn count and target. */
u32 ai_turn_handler(AIState *state, BattleObject *battle_object, AIAttackVars *attack_vars) {
    u8 turn = state->TurnCounter;

    if (turn >= AI_TURNS_BEFORE_RETARGET) {
        state->TurnCounter = 0;
        call_aiAttack_initTurnVarsAndTarget_80F65EE(battle_object, attack_vars);
    } else {
        state->TurnCounter = turn + 1;

        /* Select this turn's attack using the phase before the toggle. */
        u8 attack_phase = state->AttackCounter;
        state->AttackCounter = attack_phase ^ 1;

        if (attack_phase == 0) {
            call_battle_initAiAttackVars(battle_object, attack_vars);
        } else {
            call_battle_aiAttack2Init(battle_object, attack_vars);
        }
    }

    state->ScriptId = AI_SCRIPT_ID_TURN_END;
    return AI_SCRIPT_ID_TURN_END;
}

Next battle_aiTurnHandler(void) {
    ai_turn_handler(G(AIState, R6), G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── object_setAttack0DAndClearScriptState ── */
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    CLEAR_SCRIPT_ACTION = 0x0D /* action state the object is put into by this routine */
};

/* Put the object into action state 0x0D and reset its AI script ID to 0. */
u32 set_attack_and_clear_script(BattleObject *object, AIState *ai_state) {
    u32 result;

    set_attack_zero(CLEAR_SCRIPT_ACTION, object);
    result = 0;
    ai_state->ScriptId = result;
    return result;
}

/* object_setAttack0DAndClearScriptState(r5 = object, r6 = AI state) */
Next object_setAttack0DAndClearScriptState(void) {
    u32 result = set_attack_and_clear_script(G(BattleObject, R5), G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── object_savePanelPosAndRefreshCollision ── */
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);

/* Fixed arguments of the collision refresh made after saving the panel. */
enum { REFRESH_HIT_MODIFIER_BASE = 3, REFRESH_SELF_TABLE_ARG = 0x35, REFRESH_TARGET_TABLE_ARG = 2 };

/* Remember which panel the object is on (as two words in its ExtraVars), then refresh its collision
 * data.
 * Returns collision_addr, from refresh_collision_data(). */
static u32 save_panel_pos_and_refresh_collision(BattleObject *object) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    object->ExtraWord60 = panel_x;
    object->ExtraWord64 = panel_y;

    return refresh_collision_data(object, REFRESH_HIT_MODIFIER_BASE, REFRESH_SELF_TABLE_ARG, REFRESH_TARGET_TABLE_ARG)
        .self_damage.collision_addr;
}

/* object_savePanelPosAndRefreshCollision(r5 = battle object) */
Next object_savePanelPosAndRefreshCollision(void) {
    R3 = save_panel_pos_and_refresh_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setFuturePanelAndFreeze_80F650A ── */
/* Frames written to the AI's collision freeze timer. */
#define COLLISION_FREEZE_FRAMES 1

/* Set the object's future panel to the panel held in its first two extra variables, and set the AI's
 * collision freeze timer. */
void reserve_saved_panel_and_freeze_collision(BattleObject *obj) {
    u32 panelX = obj->ExtraWord60;
    u32 panelY = obj->ExtraWord64;
    AIData *aiData;

    obj->FuturePanelX = panelX;
    obj->FuturePanelY = panelY;

    aiData = obj->AIDataPtr;
    aiData->CollisionFreezeTimer = COLLISION_FREEZE_FRAMES;
}

Next battleObject_setFuturePanelAndFreeze_80F650A(void) {
    reserve_saved_panel_and_freeze_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_gateFlagsByAiDifficulty_80F651C ── */
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 clear_object_flag_0x301FE(BattleObject *object);
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);

enum {
    FLAG2_CLEARED_ON_DAMAGE = 0x100, /* ObjectFlags2 bit dropped whenever there is damage */
    FLAG2_SET_AT_THRESHOLD = 4       /* ObjectFlags2 bit raised when damage reaches the threshold */
};

/* If the object took damage, compare it with the threshold of the AI difficulty
 * tier: below it, clear a group of ObjectFlags2 bits; otherwise set one.
 * Returns the collision data address when there is no damage, the result of the
 * clearing call below the threshold, else the bit that was set. */
u32 check_ai_tier(BattleObject *object, u32 incomingDifficulty) {
    CollisionData *collision = object->CollisionDataPtr;
    u16 damage = collision->FinalDamage;

    if (damage == 0) {
        return (uintptr_t)collision;
    }

    clear_object_flags2(FLAG2_CLEARED_ON_DAMAGE, object);
    u32 tier = get_ai_difficulty_tier(object, incomingDifficulty).tier;
    s32 threshold = off_80F6550[tier];

    if (damage < threshold) {
        return clear_object_flag_0x301FE(object);
    }

    object_setFlag2_update(FLAG2_SET_AT_THRESHOLD, object);
    return FLAG2_SET_AT_THRESHOLD;
}

Next battleObject_gateFlagsByAiDifficulty_80F651C(void) {
    check_ai_tier(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_initCollisionAndStatusSlot_80F6560 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    INIT_CLEARED_OBJECT_FLAGS = 0x40, /* object flag cleared before the collision setup */
    INIT_HIT_MODIFIER_BASE = 3,
    INIT_SELF_COLLISION_TYPE = 0x35, /* picks the object's own collision type table entry */
    INIT_TARGET_COLLISION_TYPE = 2,  /* picks the target collision type table entry */
    INIT_COLLISION_REGION = 1
};

typedef struct {
    u32 upper_half; /* high halfword of the counter disabler field */
    bool carry;     /* top bit of the low halfword */
} CollisionInitResult;

/* Set up a new battle object: clear a flag, claim a status list slot, refresh its collision
 * record, set the collision region and copy the counter disabler into the record.
 * collision_addr is set from the last update_collision_data call. */
static CollisionInitResult init_collision_and_status_slot(BattleObject *battle_object, u32 *collision_addr) {
    CollisionInitResult result;
    u32 counter_disabler;
    CollisionData *collision;

    clear_object_flags(INIT_CLEARED_OBJECT_FLAGS, battle_object);
    status_list_add(0, 0, battle_object);
    *collision_addr = refresh_collision_data(battle_object, INIT_HIT_MODIFIER_BASE, INIT_SELF_COLLISION_TYPE,
                                             INIT_TARGET_COLLISION_TYPE)
                          .self_damage.collision_addr;
    set_collision_region_object_setCollisionRegion(battle_object, INIT_COLLISION_REGION);

    /* 16-bit self damage, and its low byte as the stamina damage counter disabler */
    counter_disabler = battle_object->DamageAndStaminaDamageCounterDisabler;
    collision = battle_object->CollisionDataPtr;
    collision->SelfDamage = counter_disabler;
    collision->StaminaDamageCounterDisabler = counter_disabler;

    result.upper_half = counter_disabler >> 16;
    result.carry = (counter_disabler >> 15) & 1;
    return result;
}

Next battleObject_initCollisionAndStatusSlot_80F6560(void) {
    CollisionInitResult res = init_collision_and_status_slot(G(BattleObject, R5), &R3);
    R1 = res.upper_half;
    cpu.c = res.carry;
    RETURN_TO_CALLER();
}

/* ── battle_getAiAttackDuration ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source);
/* generated wrapper: ai_getTableByteByDifficultyTier_800FE28 calls its typed function read_ai_tier_byte directly (C values, no guest registers) */
static inline u32 call_sub_800FE28_battle_getAiAttackDuration(u8 *valuesByTier, BattleObject *tier_source) {
    return read_ai_tier_byte(valuesByTier, tier_source);
}

/* How long (in frames) the AI-controlled object's attack lasts. ai_getTableByteByDifficultyTier_800FE28 picks the entry
 * for this object from a 4-byte table; every entry here is 0x3C (60 frames). */
u32 get_ai_attack_duration(BattleObject *battle_object) {
    return call_sub_800FE28_battle_getAiAttackDuration(dword_80F65A0, battle_object);
}

/* battle_getAiAttackDuration(r5 = battle object) -> r0 = duration */
Next battle_getAiAttackDuration(void) {
    R0 = get_ai_attack_duration(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_startDifficultyAttack9 ── */
/*
 * ai_startDifficultyAttack9: AI script handler that reads the enemy AI difficulty tier, sets up an attack-9
 * state with handler and target, and launches attack id 9 on the opposing player.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080F65A4-080F65C4
 * THUMB, bn6f asm31.s:145181). Contract: inputs r5 r7 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_startDifficultyAttack9_typed) */
static Next L_ai_startDifficultyAttack9(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR;
    /* 080F65A4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F65A6: bl battle_getAiDifficultyTier_800FE36 */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80F65AA | 1u;
        CALL_LEAF(battle_getAiDifficultyTier_800FE36, 0x80F65AA);
        SYNC_CHECK(0x80F65AA, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F65AA);
    }
    /* 080F65AA: strb r0, [r7,#3] */
    ST8(r7 + 3, r0);
    /* 080F65AC: ldr r0, off_80F66DC // =battle_aiGetAllianceOffsetAndTier_80F6FD0+1 */
    r0 = (A_battle_aiGetAllianceOffsetAndTier_80F6FD0 + 1);
    /* 080F65AE: str r0, [r7,#0x28] */
    ST32(r7 + 0x28, r0);
    /* 080F65B0: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 080F65B2: mov r1, #1 */
    r1 = 1;
    /* 080F65B4: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 080F65B6: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F65BA | 1u;
        CALL_LEAF(battle_findPlayer, 0x80F65BA);
        SYNC_CHECK(0x80F65BA, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F65BA);
    }
    /* 080F65BA: str r0, [r7,#0x2c] */
    ST32(r7 + 0x2C, r0);
    /* 080F65BC: mov r0, #9 */
    r0 = 9;
    /* 080F65BE: bl object_setAttack4 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F65C2 | 1u;
        CALL_DIRECT(object_setAttack4);
        SYNC_CHECK(0x80F65C2, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F65C2);
    }
    /* 080F65C2: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * and LR is kept as GUEST_CALL keeps it
 */
static void ai_startDifficultyAttack9_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_startDifficultyAttack9);
    LR = return_address;
}

/*
 * ai_startDifficultyAttack9(r5 = a5, r7 = a7) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next ai_startDifficultyAttack9(void) {
    ai_startDifficultyAttack9_typed(R5, R7);
    return DONE;
}

/* ── battle_initAiAttackVars ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 store_ai_attack_damage(BattleObject *battleObject, u32 attackIndex);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    AI_INITIAL_ACTION = 0xB /* action state the object starts its AI attack in */
};

/* Set up the AI attack state for one battle object: read the AI difficulty tier, flag the vars as
 * initialized, load the attack parameters, install the panel choose callback, aim at the opposing
 * side's player object and start the initial action. */
static void setup_ai_attack_vars(BattleObject *battleObject, AIAttackVars *attackVars, u32 incomingDifficulty) {
    attackVars->AttackVariant = get_ai_difficulty_tier(battleObject, incomingDifficulty).tier;
    attackVars->HitElementFlags = 1;

    store_ai_attack_damage(battleObject, 1);

    /* Thumb-bit callback address, as stored in the literal pool. */
    attackVars->PanelChooseCallback = A_battle_aiGetAllianceOffsetAndTier_80F6FD0 + 1;

    /* Target the player on the opposite side (alliance flipped). */
    FindPlayerResult opponent = find_player_actor(battleObject->Alliance ^ 1);
    attackVars->TargetObjectPtr = opponent.actor;

    set_attack_zero(AI_INITIAL_ACTION, battleObject);
}

void init_ai_attack_vars_battle_initAiAttackVars(BattleObject *battleObject, AIAttackVars *attackVars) {
    setup_ai_attack_vars(battleObject, attackVars, 0);
}

Next battle_initAiAttackVars(void) {
    setup_ai_attack_vars(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initTurnVarsAndTarget_80F65EE ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 store_ai_attack_damage(BattleObject *battleObject, u32 attackIndex);
u32 get_ai_attack_duration(BattleObject *battle_object);
FindPlayerResult find_player_actor(u32 alliance);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    AI_TURN_ATTACK_ACTION = 0xA /* action state the attacker is put into for its AI attack */
};

/* Clears the AI attack turn state, loads the attack parameters, picks the target (the first player
 * object on the opposite side from the attacker) and starts the attack action. */
static void prepare_ai_attack_turn(BattleObject *battleObj, AIAttackVars *attackVars) {
    /* Store the AI difficulty tier, then reset the hit element flags.
     * The incoming difficulty does not affect the tier. */
    attackVars->AttackVariant = get_ai_difficulty_tier(battleObj, 0).tier;
    attackVars->HitElementFlags = 0;

    /* Load the attack parameters for this attacker, then store its duration. */
    store_ai_attack_damage(battleObj, 0);
    attackVars->AttackDuration = get_ai_attack_duration(battleObj);

    /* Panel-choose callback: ai_pickPanelMatchingFlagsNearObject, Thumb bit set. */
    attackVars->PanelChooseCallback = A_ai_pickPanelMatchingFlagsNearObject + 1;

    /* Target: the player on the opposite side (alliance XOR 1). */
    attackVars->TargetObjectPtr = find_player_actor(battleObj->Alliance ^ 1).actor;

    set_attack_zero(AI_TURN_ATTACK_ACTION, battleObj);
}

/* Sets up the AI attack variables of the attacker for a new turn. */
void init_ai_attack_turn_vars_and_target(BattleObject *battleObj, AIAttackVars *attackVars) {
    prepare_ai_attack_turn(battleObj, attackVars);
}

Next aiAttack_initTurnVarsAndTarget_80F65EE(void) {
    prepare_ai_attack_turn(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttack2Init ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_battle_aiAttack2Init(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);
u32 store_ai_attack_damage(BattleObject *battleObject, u32 attackIndex);

enum {
    AI_ATTACK2_PARAMS_INDEX = 2,
    AI_ATTACK2_ATTACK_ID = 0xC,
};

/* What the attack setup hands back: the stored attack parameters and the
 * two values last compared by the difficulty lookup. */

/* Set up AI attack 2: record the difficulty tier, load the attack's parameters,
 * install its panel-choosing callback and start the object's attack. */
static void setup_ai_attack2(BattleObject *battle_object, AIAttackVars *attack_vars) {
    /* The lookup only hands the incoming difficulty back, and nothing here uses it. */
    AiTierResult lookup = get_ai_difficulty_tier(battle_object, 0);

    attack_vars->AttackVariant = lookup.tier;
    attack_vars->HitElementFlags = 0;

    store_ai_attack_damage(battle_object, AI_ATTACK2_PARAMS_INDEX);
    attack_vars->PanelChooseCallback = A_battle_aiAttackCalcFacingOffset_80F70A0 + 1;

    call_object_setAttack0_battle_aiAttack2Init(AI_ATTACK2_ATTACK_ID, battle_object);
}

/* Entry used by the AI turn handler, which holds the battle object as a number and
 * uses none of the setup's results. */
void init_ai_attack2(BattleObject *battle_object, AIAttackVars *attack_vars) {
    setup_ai_attack2(battle_object, attack_vars);
}

/* battle_aiAttack2Init(r5 = battle object, r7 = AI attack vars) */
Next battle_aiAttack2Init(void) {
    setup_ai_attack2(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_loadAiAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object);
/* generated wrapper: battle_aiGetVersionedTableEntry_800FE12 calls its typed function lookup_versioned_table_entry directly (C values, no guest registers) */
static inline u32 call_battle_aiGetVersionedTableEntry_800FE12_battle_loadAiAttackParams(u32 table,
                                                                                         BattleObject *battle_object) {
    return lookup_versioned_table_entry(G(u16, table), battle_object).table_entry;
}

/* battle_loadAiAttackParams: 080F663C-080F66EC THUMB, bn6f asm31.s:143537
 * Looks up two AI attack table entries for an attack index
 * and packs them into one damage word: the first entry in the low halfword,
 * the second in the high halfword. Stores the word in the battle object's AI
 * attack variables and returns the address of those variables. */

enum { ATTACK_TABLE_BYTES_PER_INDEX = 8 };

/* The object's AI data, layout as this function uses it: the attack variables inside it. */
typedef struct {
    u8 pad_00[0xA0];
    AIAttackVars AttackVars;
} AiAttackRecord;

/* Address of one attack index's entry in a table that starts at tableBase. */
static u32 ai_attack_table_entry_address(u32 attackIndex, u32 tableBase) {
    return attackIndex * ATTACK_TABLE_BYTES_PER_INDEX + tableBase;
}

u32 store_ai_attack_damage(BattleObject *battleObject, u32 attackIndex) {
    /* The original loads these table bases from literal pool words that hold
     * the addresses of byte_80F669C and byte_80F66C0, so use the addresses directly. */
    u32 lowEntry = call_battle_aiGetVersionedTableEntry_800FE12_battle_loadAiAttackParams(
        ai_attack_table_entry_address(attackIndex, A_byte_80F669C), battleObject);

    u32 highEntry = call_battle_aiGetVersionedTableEntry_800FE12_battle_loadAiAttackParams(
        ai_attack_table_entry_address(attackIndex, A_byte_80F66C0), battleObject);

    u32 damageWord = lowEntry | (highEntry << 16);

    AiAttackRecord *aiData = (AiAttackRecord *)battleObject->AIDataPtr;
    AIAttackVars *attackVars = &aiData->AttackVars;
    attackVars->DamageAndExtraDamage = damageWord;
    return (uintptr_t)attackVars;
}

Next battle_loadAiAttackParams(void) {
    store_ai_attack_damage(G(BattleObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementHandler_80F66EC ── */
/* the handlers of off_80F6700 (typed functions, called directly) */
Element4WaitStep step_set_element4_and_wait(BattleObject *attacker, AIAttackVars *attackVars, u32 heldExitValue,
                                            bool carry, bool overflow);
/* Selectors of off_80F6700 (a byte offset; the ROM words, in order: 0x080f6705). */
enum {
    RUN_AI_ATTACK_SET_ELEMENT4_AND_WAIT60 = 0,
};

/* Run the attack step selected by the attack's attack step.
 * The element byte is used directly as a byte offset into the handler table. */
static void run_attack_step_handler_sub_80F66EC(const AIAttackVars *attack_vars, BattleObject *attacker,
                                                AIAttackVars *attackVars) {
    u32 element = attack_vars->AttackStep;

    switch (element) {
    case RUN_AI_ATTACK_SET_ELEMENT4_AND_WAIT60:
        step_set_element4_and_wait(attacker, attackVars, 0, false, false);
        break;
    default: /* out of domain: byte offset 4 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* aiAttack_runHitElementHandler_80F66EC(r7 = AI attack vars) -> whatever the handler leaves; r7 is kept */
Next aiAttack_runHitElementHandler_80F66EC(void) {
    u32 attack_vars = R7;
    run_attack_step_handler_sub_80F66EC(G(AIAttackVars, attack_vars), G(BattleObject, R5), G(AIAttackVars, R7));
    R7 = attack_vars; /* the original restores r7 after the handler */
    RETURN_TO_CALLER();
}

/* ── ai_attackSetElement4AndWait60 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    ATTACK_WAIT_FRAMES_ai_attackSetElement4AndWait60 = 60, /* frames the attack waits before it ends */
    SIGN_BIT_VALUE = 0x80000000u,                          /* most negative 32-bit value */
    MAX_SIGNED_VALUE = 0x7FFFFFFFu,                        /* most positive 32-bit value */
    ALL_BITS_VALUE = 0xFFFFFFFFu                           /* -1 as an unsigned 32-bit value */
};

void set_carry_overflow(SetElement4WaitResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmpLhs = carry ? SIGN_BIT_VALUE : MAX_SIGNED_VALUE;
        result->cmpRhs = carry ? 1 : ALL_BITS_VALUE;
    } else {
        result->cmpLhs = 0;
        result->cmpRhs = carry ? 0 : 1;
    }
}

/* One frame of the step, plus what ending the attack reports to the caller. */

/* AI attack step: on the first frame, take element 4 and start a 60-frame timer;
 * afterwards count the timer down and leave the attack state once it runs out. */
Element4WaitStep step_set_element4_and_wait(BattleObject *attacker, AIAttackVars *attackVars, u32 heldExitValue,
                                            bool carry, bool overflow) {
    Element4WaitStep step;

    /* held value, no carry, keep everything, no object flags, no AI data */
    step.exit = (ExitAttackResult){heldExitValue, 0, ALL_BITS_VALUE, 0, 0};

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
        step.wait.returnValue = ATTACK_WAIT_FRAMES_ai_attackSetElement4AndWait60;
        step.wait.nzValue = ATTACK_WAIT_FRAMES_ai_attackSetElement4AndWait60;
        set_carry_overflow(&step.wait, carry, overflow); /* C/V untouched */
        return step;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    if (remaining >= 0) {
        step.wait.returnValue = remaining;
        step.wait.nzValue = remaining;
        set_carry_overflow(&step.wait, true, false); /* timer - 1 did not borrow */
        return step;
    }

    step.exit = exit_attack_state_object_exitAttackState(attacker);
    step.wait.returnValue = 0;
    step.wait.nzValue = 0;
    set_carry_overflow(&step.wait, step.exit.carry != 0, false);
    return step;
}

Next ai_attackSetElement4AndWait60(void) {
    Element4WaitStep step =
        step_set_element4_and_wait(G(BattleObject, R5), G(AIAttackVars, R7), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchMoveStep_80F6724 ── */
/*
 * ai_attackDispatchMoveStep_80F6724: Proposed name: ai_attackDispatchMoveStep_80F6724. Runs the current
 * movement step of an AI attack by dispatching to one of four step handlers, chosen by the attack's hit element
 * value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F6724-080F6748 THUMB, bn6f asm31.s:145390). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackDispatchMoveStep_80F6724_typed) */
static Next L_ai_attackDispatchMoveStep_80F6724(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R7 = r7;                                                                                                       \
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
L_080F6724:;
    /* 080F6724: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 080F6726: ldr r1, off_80F6734 // =off_80F6738 */
    r1 = A_off_80F6738;
    /* 080F6728: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080F672A: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080F672C: mov lr, pc */
    lr = 0x80F6730;
    /* 080F672E: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80F6730, 0)) {
            RET_MISMATCH(0x80F6730);
        }
    }
    /* 080F6730: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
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
static u32 ai_attackDispatchMoveStep_80F6724_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9,
                                                   u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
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
    run(L_ai_attackDispatchMoveStep_80F6724);
    LR = return_address;
    return R0;
}

/*
 * ai_attackDispatchMoveStep_80F6724(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11
 * = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackDispatchMoveStep_80F6724(void) {
    R0 = ai_attackDispatchMoveStep_80F6724_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── ai_startMoveToTargetPanel ── */
/*
 * ai_startMoveToTargetPanel: AI attack-state step: pick a target panel via callback and set the object up to
 * dash/charge onto it, or bail out of the attack.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F6748-080F678E THUMB, bn6f asm31.s:145413). Contract: inputs r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr;
 * outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_startMoveToTargetPanel_typed) */
static Next L_ai_startMoveToTargetPanel(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080F6748:;
    /* 080F6748: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F674A: bl object_canMove */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80F674E | 1u;
        CALL_LEAF(object_canMove, 0x80F674E);
        SYNC_CHECK(0x80F674E, R5, R7);
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80F674E);
    }
    /* 080F674E: beq loc_80F6784 */
    if (COND_EQ) {
        goto L_080F6784;
    }
    /* 080F6750: ldr r0, [r7,#oAIAttackVars_TargetObjectPtr] */
    r0 = LD32(r7 + oAIAttackVars_TargetObjectPtr);
    /* 080F6752: ldr r1, [r7,#oAIAttackVars_PanelChooseCallback] */
    r1 = LD32(r7 + oAIAttackVars_PanelChooseCallback);
    /* 080F6754: mov lr, pc */
    lr = 0x80F6758;
    /* 080F6756: bx r1 */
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
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80F6758, 0)) {
            RET_MISMATCH(0x80F6758);
        }
    }
    /* 080F6758: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080F6784;
    }
    /* 080F675A: beq loc_80F6784 */
    /* 080F675C: strb r0, [r7,#oAIAttackVars_TargetPanelX] */
    ST8(r7 + oAIAttackVars_TargetPanelX, r0);
    /* 080F675E: strb r1, [r7,#oAIAttackVars_TargetPanelY] */
    ST8(r7 + oAIAttackVars_TargetPanelY, r1);
    /* 080F6760: mov r0, #OBJECT_FLAGS_CANNOT_SLIDE */
    r0 = OBJECT_FLAGS_CANNOT_SLIDE;
    /* 080F6762: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F6766 | 1u;
        CALL_LEAF(object_setFlag1, 0x80F6766);
        SYNC_CHECK(0x80F6766, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F6766);
    }
    /* 080F6766: mov r0, #1 */
    r0 = 1;
    /* 080F6768: lsl r0, r0, #OBJECT_FLAGS_UNK_BIT_22_BIT */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080F676A: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F676E | 1u;
        CALL_LEAF(object_setFlag1, 0x80F676E);
        SYNC_CHECK(0x80F676E, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80F676E);
    }
    /* 080F676E: mov r0, #4 */
    r0 = 4;
    /* 080F6770: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080F6772: mov r0, #0 */
    r0 = 0;
    /* 080F6774: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 080F6776: mov r0, #1 */
    r0 = 1;
    /* 080F6778: strb r0, [r7,#oAIAttackVars_AttackSucceeded] */
    ST8(r7 + oAIAttackVars_AttackSucceeded, r0);
    /* 080F677A: mov r0, #3 */
    r0 = 3;
    /* 080F677C: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F677E: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080F6780: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 080F6782: b locret_80F678C */
    goto L_080F678C;
L_080F6784:;
    /* 080F6784: mov r0, #0 */
    r0 = 0;
    /* 080F6786: strb r0, [r7,#oAIAttackVars_AttackSucceeded] */
    ST8(r7 + oAIAttackVars_AttackSucceeded, r0);
    /* 080F6788: bl object_exitAttackState */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        SYNC_SNAP(R5) LR = (u32)0x80F678C | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80F678C, R5);
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80F678C, 0)) {
            RET_MISMATCH(0x80F678C);
        }
    }
L_080F678C:;
    /* 080F678C: pop {pc} */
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
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_startMoveToTargetPanel_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11,
                                           u32 a12) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_ai_startMoveToTargetPanel);
    LR = return_address;
    return R0;
}

/*
 * ai_startMoveToTargetPanel(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11,
 * r12 = a12) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next ai_startMoveToTargetPanel(void) {
    R0 = ai_startMoveToTargetPanel_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── ai_attackArriveAtTargetPanel ── */
/*
 * ai_attackArriveAtTargetPanel: Delayed AI-attack step: when the step timer runs out, teleports the object to
 * the target panel and arms a hit element.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F678E-080F67B6 THUMB, bn6f asm31.s:145453). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackArriveAtTargetPanel_typed) */
static Next L_ai_attackArriveAtTargetPanel(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080F678E:;
    /* 080F678E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F6790: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F6792: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080F6794: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F6796: bgt locret_80F67B4 */
    if (COND_GT) {
        goto L_080F67B4;
    }
    /* 080F6798: mov r0, #0 */
    r0 = 0;
    /* 080F679A: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080F679C: ldrb r0, [r7,#oAIAttackVars_TargetPanelX] */
    r0 = LD8(r7 + oAIAttackVars_TargetPanelX);
    /* 080F679E: ldrb r1, [r7,#oAIAttackVars_TargetPanelY] */
    r1 = LD8(r7 + oAIAttackVars_TargetPanelY);
    /* 080F67A0: strb r0, [r5,#oBattleObject_PanelX] */
    ST8(r5 + oBattleObject_PanelX, r0);
    /* 080F67A2: strb r1, [r5,#oBattleObject_PanelY] */
    ST8(r5 + oBattleObject_PanelY, r1);
    /* 080F67A4: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80F67A8 | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80F67A8);
        SYNC_CHECK(0x80F67A8, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F67A8);
    }
    /* 080F67A8: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80F67AC | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80F67AC);
        SYNC_CHECK(0x80F67AC, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F67AC);
    }
    /* 080F67AC: bl battle_initGroundedCollider */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80F67B0 | 1u;
        CALL_LEAF(battle_initGroundedCollider, 0x80F67B0);
        SYNC_CHECK(0x80F67B0, R5, R7);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80F67B0);
    }
    /* 080F67B0: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080F67B2: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080F67B4:;
    /* 080F67B4: pop {pc} */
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
static u32 ai_attackArriveAtTargetPanel_typed(u32 battle_object, u32 ai_attack_vars) {
    R5 = battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_attackArriveAtTargetPanel);
    LR = return_address;
    return R0;
}

/*
 * ai_attackArriveAtTargetPanel(r5 = battle_object, r7 = ai_attack_vars) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackArriveAtTargetPanel(void) {
    R0 = ai_attackArriveAtTargetPanel_typed(R5, R7);
    return DONE;
}

/* ── ai_attackObjectSlideAndExpire ── */
/*
 * ai_attackObjectSlideAndExpire: AI attack handler that on first entry initializes element/animation and picks
 * a difficulty-scaled X velocity and step count, then each tick slides the object by its X velocity,
 * re-panels/regions it (or stamps AttackStep=0xC) until the step timer expires, at which point it runs
 * object_deleteIfNotNull, deactivates the battle object, clears flag 0x40, sets CURRENTLY_MOVING bit 1, clears bit 0x16,
 * and exits the attack state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F67B6-080F6880 THUMB, bn6f asm31.s:145478). Contract: inputs r1 r2 r5 r6 r7 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackObjectSlideAndExpire_typed) */
static Next L_ai_attackObjectSlideAndExpire(void) {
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
L_080F67B6:;
    /* 080F67B6: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080F67B8: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080F67BA: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080F67E4;
    }
    /* 080F67BC: bne loc_80F67E4 */
    /* 080F67BE: mov r0, #4 */
    r0 = 4;
    /* 080F67C0: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080F67C2: mov r0, #0xf */
    r0 = 0xF;
    /* 080F67C4: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080F67C6: mov r0, #9 */
    r0 = 9;
    /* 080F67C8: bl object_spawnType4Id0x64WithHighHalfParam_80F7500 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80F67CC | 1u;
        CALL_LEAF(object_spawnType4Id0x64WithHighHalfParam_80F7500, 0x80F67CC);
        SYNC_CHECK(0x80F67CC, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F67CC);
    }
    /* 080F67CC: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 080F67CE: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080F67D0: ldr r1, off_80F686C // =dword_80F6870 */
    r1 = A_dword_80F6870;
    /* 080F67D2: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 080F67D4: ldrb r1, [r7,#oAIAttackVars_AttackVariant] */
    r1 = LD8(r7 + oAIAttackVars_AttackVariant);
    /* 080F67D6: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 080F67D8: ldr r2, off_80F6858 // =byte_80F685C */
    r2 = A_byte_80F685C;
    /* 080F67DA: ldr r1, [r2,r1] */
    r1 = LD32(r2 + r1);
    /* 080F67DC: bl battle_calcPanelSlideStep */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80F67E0 | 1u;
        CALL_LEAF(battle_calcPanelSlideStep, 0x80F67E0);
        SYNC_CHECK(0x80F67E0, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80F67E0);
    }
    /* 080F67E0: str r0, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r0);
    /* 080F67E2: strh r1, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r1);
L_080F67E4:;
    /* 080F67E4: ldr r1, [r5,#oBattleObject_XVelocity] */
    r1 = LD32(r5 + oBattleObject_XVelocity);
    /* 080F67E6: ldr r0, [r5,#oBattleObject_X] */
    r0 = LD32(r5 + oBattleObject_X);
    /* 080F67E8: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080F67EA: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080F67EC: bl battle_checkPanelUnderObject_80F716E */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80F67F0 | 1u;
        CALL_LEAF(battle_checkPanelUnderObject_80F716E, 0x80F67F0);
        SYNC_CHECK(0x80F67F0, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80F67F0);
    }
    /* 080F67F0: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080F684C;
    }
    /* 080F67F2: beq loc_80F684C */
    /* 080F67F4: ldrb r4, [r5,#oBattleObject_PanelX] */
    r4 = LD8(r5 + oBattleObject_PanelX);
    /* 080F67F6: ldr r2, [r5,#oBattleObject_CollisionDataPtr] */
    r2 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080F67F8: ldr r2, [r2,#oCollisionData_FlagsFromCollision] */
    r2 = LD32(r2 + oCollisionData_FlagsFromCollision);
    /* 080F67FA: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080F67FC: lsl r0, r0, #2 */
    {
        u32 t = (r0 << 2);
        c = ((r0 >> 30) & 1);
        r0 = t;
    }
    /* 080F67FE: ldr r1, off_80F6874 // =byte_80F6878 */
    r1 = A_byte_80F6878;
    /* 080F6800: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 080F6802: tst r0, r2 */
    if ((r0 & r2) == 0) {
        goto L_080F680A;
    }
    /* 080F6804: beq loc_80F680A */
    /* 080F6806: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80F680A | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80F680A);
        SYNC_CHECK(0x80F680A, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F680A);
    }
L_080F680A:;
    /* 080F680A: bl object_setPanelsFromCoordinates */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80F680E | 1u;
        CALL_LEAF(object_setPanelsFromCoordinates, 0x80F680E);
        SYNC_CHECK(0x80F680E, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F680E);
    }
    /* 080F680E: bl object_updateCollisionPanels */
    {
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F6812 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80F6812);
        SYNC_CHECK(0x80F6812, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80F6812);
    }
    /* 080F6812: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080F6814: cmp r0, r4 */
    nz = SUBS(r0, r4);
    /* 080F6816: beq loc_80F681E */
    if (COND_EQ) {
        goto L_080F681E;
    }
    /* 080F6818: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 080F681A: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80F681E | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80F681E);
        SYNC_CHECK(0x80F681E, R2, R4, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80F681E);
    }
L_080F681E:;
    /* 080F681E: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F6820: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080F6822: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F6824: bge locret_80F6854 */
    if (COND_GE) {
        goto L_080F6854;
    }
    /* 080F6826: ldr r0, [r7,#oAIAttackVars_ScratchVar] */
    r0 = LD32(r7 + oAIAttackVars_ScratchVar);
    /* 080F6828: bl object_deleteIfNotNull */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80F682C | 1u;
        CALL_LEAF(object_deleteIfNotNull, 0x80F682C);
        SYNC_CHECK(0x80F682C, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F682C);
    }
    /* 080F682C: bl battle_deactivateObject */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80F6830 | 1u;
        CALL_LEAF(battle_deactivateObject, 0x80F6830);
        SYNC_CHECK(0x80F6830, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80F6830);
    }
    /* 080F6830: mov r0, #0x40 */
    r0 = 0x40;
    /* 080F6832: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80F6836 | 1u;
        CALL_LEAF(object_clearFlag, 0x80F6836);
        SYNC_CHECK(0x80F6836, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F6836);
    }
    /* 080F6836: mov r0, #1 */
    r0 = 1;
    /* 080F6838: lsl r0, r0, #OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT */
    {
        u32 t = (r0 << 19);
        c = ((r0 >> 13) & 1);
        r0 = t;
    }
    /* 080F683A: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80F683E | 1u;
        CALL_LEAF(object_setFlag1, 0x80F683E);
        SYNC_CHECK(0x80F683E, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F683E);
    }
    /* 080F683E: mov r0, #1 */
    r0 = 1;
    /* 080F6840: lsl r0, r0, #0x16 */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080F6842: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80F6846 | 1u;
        CALL_LEAF(object_clearFlag, 0x80F6846);
        SYNC_CHECK(0x80F6846, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80F6846);
    }
    /* 080F6846: bl object_exitAttackState */
    {
        R1 = r1;
        cpu.nz = nz;
        cpu.c = c;
        SYNC_SNAP(R4, R5) LR = (u32)0x80F684A | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80F684A, R4, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80F684A, 0)) {
            R4 = r4;
            RET_MISMATCH(0x80F684A);
        }
    }
    /* 080F684A: b locret_80F6854 */
    goto L_080F6854;
L_080F684C:;
    /* 080F684C: bl battle_spawnBlockerIfPanelAheadSolid */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80F6850 | 1u;
        CALL_LEAF(battle_spawnBlockerIfPanelAheadSolid, 0x80F6850);
        SYNC_CHECK(0x80F6850, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80F6850);
    }
    /* 080F6850: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 080F6852: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080F6854:;
    /* 080F6854: pop {r4,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r5, r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackObjectSlideAndExpire_typed(u32 a1, u32 a2, u32 battle_object, u32 a6, u32 aiattackvars) {
    R1 = a1;
    R2 = a2;
    R5 = battle_object;
    R6 = a6;
    R7 = aiattackvars;
    u32 return_address = LR;
    run(L_ai_attackObjectSlideAndExpire);
    LR = return_address;
    return R0;
}

/*
 * ai_attackObjectSlideAndExpire(r1 = a1, r2 = a2, r5 = battle_object, r6 = a6, r7 = aiattackvars) -> r0. The
 * other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackObjectSlideAndExpire(void) {
    R0 = ai_attackObjectSlideAndExpire_typed(R1, R2, R5, R6, R7);
    return DONE;
}

/* ── ai_attackFinishDeactivate ── */
/*
 * ai_attackFinishDeactivate: Tail of an AI attack: after a 3-frame wind-up (anim 4, element 4), calls
 * object_deleteIfNotNull then deactivates the battle object, adjusts ObjectFlags1 (clears 0x40, sets CURRENTLY_MOVING_1,
 * clears 0x16), and exits the attack state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F6880-080F68C4 THUMB, bn6f asm31.s:145571). Contract: inputs r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackFinishDeactivate_typed) */
static Next L_ai_attackFinishDeactivate(void) {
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
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080F6880:;
    /* 080F6880: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F6882: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080F6884: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080F6896;
    }
    /* 080F6886: bne loc_80F6896 */
    /* 080F6888: mov r0, #4 */
    r0 = 4;
    /* 080F688A: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080F688C: mov r0, #4 */
    r0 = 4;
    /* 080F688E: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080F6890: mov r0, #3 */
    r0 = 3;
    nz = r0;
    /* 080F6892: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F6894: b locret_80F68C2 */
    goto L_080F68C2;
L_080F6896:;
    /* 080F6896: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F6898: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080F689A: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F689C: bgt locret_80F68C2 */
    if (COND_GT) {
        goto L_080F68C2;
    }
    /* 080F689E: ldr r0, [r7,#oAIAttackVars_ScratchVar] */
    r0 = LD32(r7 + oAIAttackVars_ScratchVar);
    /* 080F68A0: bl object_deleteIfNotNull */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F68A4 | 1u;
        CALL_LEAF(object_deleteIfNotNull, 0x80F68A4);
        SYNC_CHECK(0x80F68A4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F68A4);
    }
    /* 080F68A4: bl battle_deactivateObject */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80F68A8 | 1u;
        CALL_LEAF(battle_deactivateObject, 0x80F68A8);
        SYNC_CHECK(0x80F68A8, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80F68A8);
    }
    /* 080F68A8: mov r0, #0x40 */
    r0 = 0x40;
    /* 080F68AA: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F68AE | 1u;
        CALL_LEAF(object_clearFlag, 0x80F68AE);
        SYNC_CHECK(0x80F68AE, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F68AE);
    }
    /* 080F68AE: mov r0, #1 */
    r0 = 1;
    /* 080F68B0: lsl r0, r0, #OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT */
    {
        u32 t = (r0 << 19);
        c = ((r0 >> 13) & 1);
        r0 = t;
    }
    /* 080F68B2: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F68B6 | 1u;
        CALL_LEAF(object_setFlag1, 0x80F68B6);
        SYNC_CHECK(0x80F68B6, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F68B6);
    }
    /* 080F68B6: mov r0, #1 */
    r0 = 1;
    /* 080F68B8: lsl r0, r0, #0x16 */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080F68BA: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F68BE | 1u;
        CALL_LEAF(object_clearFlag, 0x80F68BE);
        SYNC_CHECK(0x80F68BE, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F68BE);
    }
    /* 080F68BE: bl object_exitAttackState */
    {
        cpu.nz = nz;
        cpu.c = c;
        SYNC_SNAP(R5) LR = (u32)0x80F68C2 | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80F68C2, R5);
        r0 = R0;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80F68C2, 0)) {
            RET_MISMATCH(0x80F68C2);
        }
    }
L_080F68C2:;
    /* 080F68C2: pop {pc} */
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
static u32 ai_attackFinishDeactivate_typed(u32 a5, u32 a6, u32 a7) {
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_attackFinishDeactivate);
    LR = return_address;
    return R0;
}

/*
 * ai_attackFinishDeactivate(r5 = a5, r6 = a6, r7 = a7) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next ai_attackFinishDeactivate(void) {
    R0 = ai_attackFinishDeactivate_typed(R5, R6, R7);
    return DONE;
}

/* ── ai_attackDispatchStateUpdate_80F68C4 ── */
/* the handlers of off_80F68D8 (typed functions, called directly) */
void init_noop_attack_vars(AIAttackVars *attackVars);
void hold_target_step(BattleObject *object, AIAttackVars *attack);
void attack_landOnTargetStep(BattleObject *attacker, AIAttackVars *attackVars);
void slide_attack_update(u32 spawn_first_arg, u32 spawn_second_arg, BattleObject *battle_object, AIAttackVars *ai_vars);
ChargeFrontPanelsResult charge_front_panels(BattleObject *obj, AIAttackVars *ai, u32 sound_param);
void dash_attack_update(u32 sound_param, BattleObject *obj, AIAttackVars *vars, u32 *extra_second, u32 *extra_third);
WindupFireResult attack_step_windup_fire(BattleObject *object, AIAttackVars *attackVars, WindupFireResult result);
VanishResult ai_attack_vanish(BattleObject *obj, AIAttackVars *attack, u32 *ai_data, u32 *object_flags,
                              u32 *collision_data, bool carry, bool overflow);
/* ai_attackDispatchStateUpdate_80F68C4: 080F68C4-080F68F8 THUMB
 * Calls the handler for the attack's current state. The handler address comes
 * from the table at A_off_80F68D8, indexed by the raw AttackStep byte (no
 * scaling). The handler receives the attack step in r0 and its own address in
 * r1, and whatever registers it leaves are the function's results. */

/* Selectors of off_80F68D8 (a byte offset; the ROM words, in order: 0x080f68f9, 0x080f6909, 0x080f695d, 0x080f6995, 0x080f6a5d, 0x080f6abd, 0x080f6b95, 0x080f6bb9). */
enum {
    RUN_AI_ATTACK_NOOP = 0,
    RUN_BATTLE_AI_HOLD_TARGET_STEP = 4,
    RUN_AI_ATTACK_LAND_ON_TARGET_STEP = 8,
    RUN_AI_SLIDE_ATTACK_UPDATE = 12,
    RUN_AI_ATTACK_HIGHLIGHT_FRONT_PANELS_WHILE_CHARGING_80F6A5C = 16,
    RUN_AI_DASH_ATTACK_UPDATE = 20,
    RUN_AI_ATTACK_STEP_WINDUP_FIRE = 24,
    RUN_AI_ATTACK_STATE_VANISH = 28,
};

static void dispatch_attack_state_ai_attackDispatchStateUpdate_80F68C4(AIAttackVars *attack_vars, BattleObject *object,
                                                                       u32 spawn_second_arg) {
    u32 hit_element = attack_vars->AttackStep;
    switch (hit_element) {
    case RUN_AI_ATTACK_NOOP:
        init_noop_attack_vars(attack_vars);
        break;
    case RUN_BATTLE_AI_HOLD_TARGET_STEP:
        hold_target_step(object, attack_vars);
        break;
    case RUN_AI_ATTACK_LAND_ON_TARGET_STEP:
        attack_landOnTargetStep(object, attack_vars);
        break;
    case RUN_AI_SLIDE_ATTACK_UPDATE:
        /* slide_attack_update takes the handler's address, which the original leaves in its register */
        slide_attack_update(off_80F68D8[RUN_AI_SLIDE_ATTACK_UPDATE / sizeof(*off_80F68D8)], spawn_second_arg, object,
                            attack_vars);
        break;
    case RUN_AI_ATTACK_HIGHLIGHT_FRONT_PANELS_WHILE_CHARGING_80F6A5C:
        charge_front_panels(object, attack_vars, spawn_second_arg);
        break;
    case RUN_AI_DASH_ATTACK_UPDATE: {
        u32 extra_second = spawn_second_arg;
        u32 extra_third = 0;
        dash_attack_update(spawn_second_arg, object, attack_vars, &extra_second, &extra_third);
        break;
    }
    case RUN_AI_ATTACK_STEP_WINDUP_FIRE:
        attack_step_windup_fire(
            object, attack_vars,
            (WindupFireResult){
                .selfDamage = spawn_second_arg, .hitModifier = 0, .exit = {0}, .carry = false, .overflow = false});
        break;
    case RUN_AI_ATTACK_STATE_VANISH: {
        u32 ai_data = 0;
        u32 object_flags = spawn_second_arg;
        u32 collision_data = 0;
        ai_attack_vanish(object, attack_vars, &ai_data, &object_flags, &collision_data, false, false);
        break;
    }
    default: /* out of domain: byte offset 32 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2000b500) */
        break;
    }
}

Next ai_attackDispatchStateUpdate_80F68C4(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    dispatch_attack_state_ai_attackDispatchStateUpdate_80F68C4(G(AIAttackVars, R7), G(BattleObject, R5), R2);
    R7 = saved_r7;
    LR = saved_lr;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackNoop ── */

/* Reset the attack variables for the "do nothing" attack. */
void init_noop_attack_vars(AIAttackVars *attackVars) {
    attackVars->TimerOrCycles = 0;
    /* The original stored a 32-bit zero over ScratchVar and Unk_32 (two u16 fields). */
    attackVars->ScratchVar = 0;
    attackVars->Unk_32 = 0;
    /* The original stored AI_ATTACK_STEP_START as a 16-bit value over AttackStep and StepInitialized. */
    attackVars->AttackStep = AI_ATTACK_STEP_START & 0xFF;
    attackVars->StepInitialized = (AI_ATTACK_STEP_START >> 8) & 0xFF;
}

Next ai_attackNoop(void) {
    init_noop_attack_vars(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiHoldTargetStep ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Let the panel chooser pick the panel to attack and start the wind-up; without one, the attack ends. */
void hold_target_step(BattleObject *object, AIAttackVars *attack) {
    if (object_can_move(object)) {
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                                       dword_80F6954, dword_80F6958, object, attack);
        if (panel.y != 0) {
            attack->TargetPanelX = panel.x;
            attack->TargetPanelY = panel.y;
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
            attack->AttackSucceeded = 1;
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
            return;
        }
    }
    /* The object cannot move or no panel fits: leave the attack state. */
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

Next battle_aiHoldTargetStep(void) {
    hold_target_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackLandOnTargetStep ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
AddStatusResult reset_grounded_collider(BattleObject *object, BattleObject *object_addr);
u32 queue_spread_strikes(u32 extraArg, BattleObject *parent, AIAttackVars *attackVars);

/* Steps the attack state machine continues from after landing. */
enum { STEP_AFTER_SPREAD_STRIKES = 0x0C, STEP_WITHOUT_SPREAD_STRIKES = 0x14 };

/* Countdown step of the landing attack. While the timer runs, only the timer
 * changes. When it expires, snap the attacker onto the target panel, rebuild
 * its collision, and either queue the spread strikes or skip them. */
void attack_landOnTargetStep(BattleObject *attacker, AIAttackVars *attackVars) {
    u32 timer = attackVars->StepTimer;

    attackVars->StepTimer = timer - 1;
    if (timer > 1) {
        return;
    }

    /* Timer expired: land on the target panel. */
    attacker->CurAnim = 0;
    attacker->PanelX = attackVars->TargetPanelX;
    attacker->PanelY = attackVars->TargetPanelY;
    set_coordinates_from_panels(attacker);
    update_collision_panels_object_updateCollisionPanels(attacker);
    AddStatusResult collider = reset_grounded_collider(attacker, attacker);

    if (attackVars->TimerOrCycles == 0) {
        /* The strikes take what the collider reset left behind as their X offset. */
        queue_spread_strikes(collider.slots_left_or_new_kind, attacker, attackVars);

        /* 16-bit step store as two bytes: low byte first, then the zero high byte. */
        attackVars->AttackStep = STEP_AFTER_SPREAD_STRIKES;
        attackVars->StepInitialized = 0;
    } else {
        /* 16-bit step store as two bytes: low byte first, then the zero high byte. */
        attackVars->AttackStep = STEP_WITHOUT_SPREAD_STRIKES;
        attackVars->StepInitialized = 0;
    }
}

Next ai_attackLandOnTargetStep(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    attack_landOnTargetStep(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_slideAttackUpdate ── */
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);

u32 spawn_with_high_param(u32 param, u32 first_arg, u32 second_arg, BattleObject *parent);
SpawnResult_sub_80D4C0A spawn_attack_child(AIAttackVars *attack_vars, u32 element_mask, u32 pos_y, u32 pos_z,
                                           u32 spawn_params, BattleObject *parent);

struct PanelSlideStep calc_panel_slide_step(u32 target_x, u32 speed, BattleObject *battle_obj);
typedef struct {
    u32 step;
    u32 quotient;
} call_battle_calcPanelSlideStep_result_ai_slideAttackUpdate;
/* generated wrapper: battle_calcPanelSlideStep calls its typed function calc_panel_slide_step directly (C values, no guest registers) */
static inline call_battle_calcPanelSlideStep_result_ai_slideAttackUpdate
call_battle_calcPanelSlideStep_ai_slideAttackUpdate(u32 target_x, u32 speed, BattleObject *battle_obj) {
    struct PanelSlideStep result = calc_panel_slide_step(target_x, speed, battle_obj);
    return (call_battle_calcPanelSlideStep_result_ai_slideAttackUpdate){result.step, result.quotient};
}

ObjectPanelStatus check_object_panel_sub_80F71A8(BattleObject *object);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_ai_slideAttackUpdate(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    SLIDE_SPAWN_PARAM = 0xA, /* parameter of the type 4 object spawned on the first frame */
    SLIDE_HIT_MODIFIER_BASE = 3,
    SLIDE_SELF_COLLISION_ARG = 0x51, /* collision type table argument for the attacker */
    SLIDE_TARGET_COLLISION_ARG = 2,  /* collision type table argument for the target */
    SLIDE_ATTACK_STEP_MASK_ai_slideAttackUpdate = 0xFF,
    SLIDE_HIT_SPAWN_PARAMS = 1,
    SLIDE_COLLISION_REGION = 1 /* region set on entering a new panel */
};

/* ai_slideAttackUpdate (080F6994): slide an attack object across panels.
 * On the first frame, set up the attack and start the slide. Every frame, move
 * the object and keep its panel registration in sync. */
void slide_attack_update(u32 spawn_first_arg, u32 spawn_second_arg, BattleObject *battle_object,
                         AIAttackVars *ai_vars) {
    /* First frame of the attack: set the element and start the slide. */
    if (ai_vars->StepInitialized == 0) {
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;

        ai_vars->ScratchVarWord =
            spawn_with_high_param(SLIDE_SPAWN_PARAM, spawn_first_arg, spawn_second_arg, battle_object);

        CollisionRefresh collision_setup = refresh_collision_data(battle_object, SLIDE_HIT_MODIFIER_BASE,
                                                                  SLIDE_SELF_COLLISION_ARG, SLIDE_TARGET_COLLISION_ARG);

        /* Copy the attack damage into the collision data (low 16 bits, then bits 16..23). */
        u32 damage = ai_vars->DamageAndExtraDamage;
        CollisionData *collision = battle_object->CollisionDataPtr;
        collision->SelfDamage = damage;
        collision->StaminaDamageCounterDisabler = damage >> 16;

        /* Spawn the linked hit object; its attack vars start at the parent's current action. */
        spawn_attack_child((AIAttackVars *)&battle_object->CurAction, SLIDE_ATTACK_STEP_MASK_ai_slideAttackUpdate,
                           (uintptr_t)collision, collision_setup.self_damage.collision_addr, SLIDE_HIT_SPAWN_PARAMS,
                           battle_object);

        /* Look up the slide velocity and step timer for this alliance and AI difficulty tier. */
        u32 alliance = battle_object->Alliance;
        u32 tier = ai_vars->AttackVariant;
        call_battle_calcPanelSlideStep_result_ai_slideAttackUpdate step =
            call_battle_calcPanelSlideStep_ai_slideAttackUpdate(dword_80F6A4C[alliance], byte_80F6A38[tier],
                                                                battle_object);
        battle_object->XVelocity = step.step;
        ai_vars->StepTimer = step.quotient;
    }

    /* Every frame: move the object by its current X velocity. */
    battle_object->XCoord += battle_object->XVelocity;

    if (check_object_panel_sub_80F71A8(battle_object).panels.panel_x == 0) {
        /* Slide blocked: report it in the attack step and stop. */
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
        return;
    }

    /* Slide still in progress: keep the panel registration in sync with the object. */
    u32 old_panel_x = battle_object->PanelX;
    CollisionData *collision = battle_object->CollisionDataPtr;
    u32 collision_flags = collision->FlagsFromCollision;
    u32 alliance_mask = byte_80F6A54[battle_object->Alliance];
    if ((alliance_mask & collision_flags) != 0) {
        call_object_clearCollisionRegion_ai_slideAttackUpdate(battle_object);
    }

    update_object_panels(battle_object);
    update_collision_panels_object_updateCollisionPanels(battle_object);
    if (battle_object->PanelX != old_panel_x) {
        set_collision_region_object_setCollisionRegion(battle_object, SLIDE_COLLISION_REGION);
    }

    /* Count the step timer down. When it was already zero, flag it in the attack step. */
    if (ai_vars->StepTimer-- == 0) {
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    }
}

Next ai_slideAttackUpdate(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    slide_attack_update(R1, R2, G(BattleObject, object), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_highlightFrontPanelsWhileCharging_80F6A5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C
call_PlaySoundEffect_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

/* aiAttack_highlightFrontPanelsWhileCharging_80F6A5C
 *
 * Runs one frame of the charge attack. On the first frame it starts the charge.
 * Afterwards it lights up the panels in front of the attacker, counts down the
 * charge sound and step timers, and sets the attack step when the step timer runs out.
 */

enum {
    CHARGE_SOUND_EFFECT_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C = 0xE3,
    CHARGE_SOUND_INTERVAL_FRAMES = 0x20,
    CHARGE_HIGHLIGHT_OFF_BIT_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C =
        4, /* panels are lit while this bit of the cycle counter is clear */
    FRONT_PANELS_SHAPE = 7
};

ChargeFrontPanelsResult charge_front_panels(BattleObject *obj, AIAttackVars *ai, u32 sound_param) {
    ChargeFrontPanelsResult res;
    res.sound_param = sound_param;

    if (ai->StepInitialized == 0) {
        /* First frame: start the charge. */
        ai->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_COUNTDOWN;
        call_PlaySoundEffect_result_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C sfx =
            call_PlaySoundEffect_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C(
                CHARGE_SOUND_EFFECT_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C, sound_param);
        ai->StepTimer = ai->AttackDuration;
        ai->ChargeCycles = 0;
        ai->AiAttackParamWord = CHARGE_SOUND_INTERVAL_FRAMES;

        /* Carry and overflow are those of the sound call. */
        res.carry = sfx.c;
        res.overflow = sfx.v;
        return res;
    }

    /* Later frames: advance the charge counter. */
    u32 charge = ai->ChargeCycles + 1;
    ai->ChargeCycles = charge;

    /* For four cycles out of every eight, light the panel region in front of the attacker. */
    if ((charge & CHARGE_HIGHLIGHT_OFF_BIT_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C) == 0) {
        u32 front_dir = front_direction_of(obj).facing_multiplier;
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        u32 flip = obj->AllianceAndDirectionFlip;
        HighlightRegionLeftovers leftovers =
            highlight_panel_region(front_dir + panel_x, panel_y, FRONT_PANELS_SHAPE, flip);
        res.sound_param = leftovers.row_or_lookup_address;
    }

    /* Count down to the next charge sound; play it and restart the interval when
     * the countdown drops to zero or below. */
    s32 sound_countdown = ai->AiAttackParamWord;
    ai->AiAttackParamWord = sound_countdown - 1u;
    if (sound_countdown <= 1) {
        call_PlaySoundEffect_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C(
            CHARGE_SOUND_EFFECT_aiAttack_highlightFrontPanelsWhileCharging_80F6A5C, res.sound_param);
        ai->AiAttackParamWord = CHARGE_SOUND_INTERVAL_FRAMES;
    }

    /* Count down the step timer. Carry and overflow are those of the subtraction. */
    u32 step_timer = ai->StepTimer;
    u32 next_step = step_timer - 1;
    ai->StepTimer = next_step;
    res.carry = step_timer >= 1;
    res.overflow = false; /* a halfword minus one cannot overflow */

    if (step_timer >= 1) {
    } else {
        /* Timer expired: set the attack step. */
        ai->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    }
    return res;
}

/* Adapter: takes the attacker, its attack variables and the two values a highlight may replace. */
Next aiAttack_highlightFrontPanelsWhileCharging_80F6A5C(void) {
    ChargeFrontPanelsResult res = charge_front_panels(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_dashAttackUpdate ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
struct PanelSlideStep calc_panel_slide_step(u32 target_x, u32 speed, BattleObject *battle_obj);
ObjectPanelStatus check_object_panel_sub_80F71A8(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
StatusSlotRelease deactivate_and_release_slot(BattleObject *object, BattleObject *object_addr);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 delete_object_if_not_null(BattleObject *object);

/* ai_dashAttackUpdate (080F6ABC-080F6B94, bn6f): one frame of the dash attack. First frame: start the
 * dash and set its speed. Every frame: move by the x velocity, refresh the collision panels, and count
 * the step timer down. When it runs out, count dash cycles and either dash again or finish. The values
 * besides the main one are left as the last callee (or load) that produced them left them. Carry and
 * overflow come from the timer countdown or from the last step that set them. */

enum {
    DASH_ANIM = 0x11,
    DASH_SOUND_EFFECT = 0xE4,
    DASH_HIT_WAIT = 0x1C, /* AttackStep while the slide is blocked */
    DASH_HIT_CYCLE = 4,   /* AttackStep when starting another dash cycle */
    DASH_HIT_END = 0x18,  /* AttackStep when the attack finishes */
    DASH_MAX_CYCLES = 5,
    DASH_ATTACK_OBJECT_FLAG = 0x40,     /* object flag dropped before dashing again */
    DASH_SLIDE_OBJECT_FLAG = 1u << 0x16 /* second object flag dropped before dashing again */
};

/* The value the attack leaves behind, the first leftover value of its last step,
 * and the operands of a compare giving the carry and overflow it ends with. */

/* extra_second and extra_third are left untouched while the slide is blocked:
 * they then keep what the panel check left there. */
void dash_attack_update(u32 sound_param, BattleObject *obj, AIAttackVars *vars, u32 *extra_second, u32 *extra_third) {
    u32 step_first, step_second, step_third;

    /* First frame: start the dash and pick its speed. */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = DASH_ANIM;
        play_sound_effect(DASH_SOUND_EFFECT, sound_param);

        {
            /* Speed kind comes from the alliance table, the parameter from the tier table. */
            u32 alliance = obj->Alliance;
            u32 tier = vars->AttackVariant;
            u32 speedKind = dword_80F6B84[alliance];
            u32 speedParam = byte_80F6B70[tier];
            struct PanelSlideStep step = calc_panel_slide_step(speedKind, speedParam, obj);
            obj->XVelocity = step.step;
            vars->StepTimer = step.quotient;
        }
    }

    /* Move by the current x velocity. */
    obj->XCoord = obj->XCoord + obj->XVelocity;

    /* Blocked: stop here and wait. */
    {
        ObjectPanelStatus status = check_object_panel_sub_80F71A8(obj);

        if (status.panels.panel_x == 0) {
            vars->StepAndInitFlag = DASH_HIT_WAIT;
            return;
        }
    }

    /* Refresh the collision panels around the new position. */
    {
        u32 alliance = obj->Alliance;
        u32 panelXBefore = obj->PanelX;
        u32 collisionFlags = obj->CollisionDataPtr->FlagsFromCollision;
        u32 clearMask = byte_80F6B8C[alliance];
        CollisionPanelsResult panels;

        if ((clearMask & collisionFlags) != 0) {
            clear_collision_region_object_clearCollisionRegion(obj);
        }
        set_panels_from_object(obj);
        panels = update_collision_panels_object_updateCollisionPanels(obj);
        step_first = panels.delta_y;
        step_second = panels.old_x;
        step_third = panels.old_y;
        if (obj->PanelX != panelXBefore) {
            step_first = set_collision_region_object_setCollisionRegion(obj, 1);
        }
    }

    /* Count the step timer down. Flags come from the decrement. */
    {
        u32 timerBefore = vars->StepTimer;
        u32 timerAfter = timerBefore - 1;
        u32 cycles;

        vars->StepTimer = timerAfter;

        /* The timer had not run out: nothing more to do this frame. */
        if (timerBefore != 0) {
            *extra_second = step_second;
            *extra_third = step_third;
            return;
        }

        /* Timer expired: count a dash cycle. */
        cycles = vars->TimerOrCycles + 1;
        vars->TimerOrCycles = cycles;

        if (cycles < DASH_MAX_CYCLES) {
            /* More cycles to go: deactivate, set flags, and restart the dash. */
            StatusSlotRelease off = deactivate_and_release_slot(obj, obj);
            ObjectFlagsResult cleared;

            clear_object_flags(DASH_ATTACK_OBJECT_FLAG, obj);
            object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
            cleared = clear_object_flags(DASH_SLIDE_OBJECT_FLAG, obj);
            vars->StepAndInitFlag = DASH_HIT_CYCLE;
            *extra_second = cleared.flags;
            *extra_third = off.remaining;
            /* Carry and overflow both end clear (compare 0 with 1). */
            return;
        }

        /* Out of cycles: clean up and finish the attack. */
        {
            StatusSlotRelease off;

            delete_object_if_not_null(vars->ScratchObject);
            off = deactivate_and_release_slot(obj, obj);
            vars->StepAndInitFlag = DASH_HIT_END;
            *extra_second = off.slot;
            *extra_third = off.remaining;
            /* The deactivation leaves 1 as its value, carry set and overflow clear (compare 0 with 0). */
            return;
        }
    }
}

/* Thin adapter. */
Next ai_dashAttackUpdate(void) {
    dash_attack_update(R2, G(BattleObject, R5), G(AIAttackVars, R7), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWindupFire ── */
/* object_setupSelfDamageCollision and object_exitAttackState, called directly */
u32 setup_self_damage_collision(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    WINDUP_FRAMES_ai_attackStepWindupFire = 30,
    /* hit modifier base that the self-damage collision setup leaves behind */
    SELF_DAMAGE_HIT_MODIFIER_ai_attackStepWindupFire = 3
};

/* Attack step: start a 30-frame windup and count it down. When it runs out,
 * set up the self-damage collision and leave the attack state.
 * The result starts from the values on entry; starting the windup leaves the flags
 * carry/overflow and the leftovers alone. */
WindupFireResult attack_step_windup_fire(BattleObject *object, AIAttackVars *attackVars, WindupFireResult result) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED; /* StepInitialized doubles as the "windup started" marker */
        attackVars->StepTimer = WINDUP_FRAMES_ai_attackStepWindupFire;
        result.value = WINDUP_FRAMES_ai_attackStepWindupFire;
        return result;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    if (remaining > 0) {
        /* still winding up: flags of the decrement (no borrow, no overflow) */
        result.value = remaining;
        result.carry = true;
        result.overflow = false;
        return result;
    }

    u32 selfDamage = setup_self_damage_collision(object);
    result.exit = exit_attack_state_object_exitAttackState(object);

    /* leaving the attack state either keeps the collision setup's leftovers or replaces them */
    result.selfDamage = (selfDamage & result.exit.keep_mask) | result.exit.object_flags;
    result.hitModifier =
        (SELF_DAMAGE_HIT_MODIFIER_ai_attackStepWindupFire & result.exit.keep_mask) | result.exit.ai_data;

    /* it ends with a zero result, and carry set unless the attack's flags were cleared */
    result.value = 0;
    result.carry = result.exit.carry != 0;
    result.overflow = false;
    return result;
}

/* ai_attackStepWindupFire(r5 = object, r7 = attack vars) -> r0, r1, r2, r3, nz, c, v */
Next ai_attackStepWindupFire(void) {
    WindupFireResult r = attack_step_windup_fire(
        G(BattleObject, R5), G(AIAttackVars, R7),
        (WindupFireResult){
            .selfDamage = R2, .hitModifier = R3, .exit = {R1}, .carry = CARRY_FLAG(), .overflow = OVERFLOW_FLAG()});
    R1 = r.exit.ai_or_collision_data;
    R2 = r.selfDamage;
    R3 = r.hitModifier;
    SET_FLAGS_NZ(R0 = r.value);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackStateVanish ── */
u32 delete_object_if_not_null(BattleObject *object);
StatusSlotRelease deactivate_and_release_slot(BattleObject *object, BattleObject *object_addr);
u32 setup_self_damage_collision(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum { VANISH_ANIM_ID = 4, VANISH_STEP_COUNT = 3 };

VanishResult ai_attack_vanish(BattleObject *obj, AIAttackVars *attack, u32 *ai_data, u32 *object_flags,
                              u32 *collision_data, bool carry, bool overflow) {
    if (attack->StepInitialized == 0) {
        /* Start the vanish animation and arm the timer. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = VANISH_ANIM_ID;
        attack->StepTimer = VANISH_STEP_COUNT;
        return (VanishResult){carry, overflow};
    }

    /* Count down, testing the full result even when the timer underflows. */
    u32 remaining = attack->StepTimer - 1u;
    attack->StepTimer = remaining;
    if ((s32)remaining > 0) {
        return (VanishResult){true, false};
    }

    /* The scratch object pointer spans ScratchVar and Unk_32. */
    BattleObject *scratch_object = *(BattleObject **)&attack->ScratchVar;
    delete_object_if_not_null(scratch_object);

    /* Remove the enemy from battle and prepare its self-damage hit. */
    deactivate_and_release_slot(obj, obj);
    u32 damage = setup_self_damage_collision(obj);
    ExitAttackResult exit = exit_attack_state_object_exitAttackState(obj);

    *ai_data = exit.ai_or_collision_data;
    *object_flags = (damage & exit.keep_mask) | exit.object_flags;
    /* The self-damage hit modifier constant is absent from the supplied
     * declarations, so its value cannot be reconstructed on the keep path. */
    *collision_data = (*collision_data & exit.keep_mask) | exit.ai_data;

    return (VanishResult){exit.carry, false};
}

/* ai_attackStateVanish(battle object, attack vars) */
Next ai_attackStateVanish(void) {
    VanishResult result =
        ai_attack_vanish(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R2, &R3, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchPhaseHandler_80F6BEA ── */
/* the handlers of off_80F6BFC (typed functions, called directly) */
void init_attack_attack_step(AIAttackVars *attack_vars);
void step_to_target(BattleObject *object, AIAttackVars *attack);
void teleport_to_target_panel(BattleObject *battle_obj, AIAttackVars *attack);
void update_dash(BattleObject *self, AIAttackVars *vars);
void update_attack_wind_down_sub_80F6DA0(BattleObject *object, AIAttackVars *attack);
/* aiAttack_dispatchPhaseHandler_80F6BEA: 080F6BEA-080F6C10 (THUMB)
 * Calls the phase handler selected by the attack's AttackStep byte. The handler
 * table is indexed by that byte used directly as a byte offset (entries are 4
 * bytes apart). The handler receives r0 = the element and r1 = its address, as
 * in the original's bx r1. The original returns with pop {r7,pc}, so r7 and the
 * caller's return address are restored after the call. */

/* Selectors of off_80F6BFC (a byte offset; the ROM words, in order: 0x080f6c11, 0x080f6c1d, 0x080f6c77, 0x080f6c97, 0x080f6da1). */
enum {
    RUN_AI_ATTACK_INIT_SUB_STEP_AND_ELEMENT_80F6C10 = 0,
    RUN_AI_ATTACK_STEP_TO_TARGET = 4,
    RUN_AI_ATTACK_TELEPORT_TO_TARGET_PANEL = 8,
    RUN_AI_ATTACK_SLIDE_XPHASE_80F6C96 = 12,
    RUN_AI_ATTACK_WIND_DOWN_AND_EXIT_PHASE_80F6DA0 = 16,
};

/* vars: the AI attack variables block (the original's r7). */
static void dispatch_phase_handler(AIAttackVars *vars, BattleObject *object) {
    u32 hit_element = vars->AttackStep;
    switch (hit_element) {
    case RUN_AI_ATTACK_INIT_SUB_STEP_AND_ELEMENT_80F6C10:
        init_attack_attack_step(vars);
        break;
    case RUN_AI_ATTACK_STEP_TO_TARGET:
        step_to_target(object, vars);
        break;
    case RUN_AI_ATTACK_TELEPORT_TO_TARGET_PANEL:
        teleport_to_target_panel(object, vars);
        break;
    case RUN_AI_ATTACK_SLIDE_XPHASE_80F6C96:
        update_dash(object, vars);
        break;
    case RUN_AI_ATTACK_WIND_DOWN_AND_EXIT_PHASE_80F6DA0:
        update_attack_wind_down_sub_80F6DA0(object, vars);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2000b500) */
        break;
    }
}

Next aiAttack_dispatchPhaseHandler_80F6BEA(void) {
    u32 saved_r5 = R5;
    u32 vars = R7;           /* saved by push {r7,lr} */
    u32 return_address = LR; /* saved by push {r7,lr} */
    dispatch_phase_handler(G(AIAttackVars, vars), G(BattleObject, R5));
    R7 = vars;           /* pop {r7,pc}: restore r7 */
    LR = return_address; /* pop {r7,pc}: return to the saved lr */
    R5 = saved_r5;       /* a handler may work on another object; the caller goes on with its own */
    RETURN_TO_CALLER();
}

/* ── aiAttack_initSubStepAndElement_80F6C10 ── */
/* Prepare the attack's variables: restart the sub-step counter and set the attack step to 4. */
void init_attack_attack_step(AIAttackVars *attack_vars) {
    const u32 hit_element = 4;

    attack_vars->SubStepIndex = 0;
    /* The original stores a halfword here, so the byte after AttackStep
     * (StepInitialized) is written as well. */
    attack_vars->AttackStep = hit_element;
    attack_vars->StepInitialized = 0;
}

Next aiAttack_initSubStepAndElement_80F6C10(void) {
    init_attack_attack_step(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepToTarget ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* First step of an attack on a panel. The first call lets the panel chooser pick the panel; the next calls wait for the step
 * timer. Without a panel, the attack ends. */
void step_to_target(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        s32 framesLeft = attack->StepTimer - 1;
        attack->StepTimer = framesLeft;
        if (framesLeft <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
        return;
    }
    attack->StepInitialized = AI_STEP_INITIALIZED;

    if (object_can_move(object)) {
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback,
                                                       0, 0, object, attack);
        if (panel.y != 0) {
            attack->TargetPanelX = panel.x;
            attack->TargetPanelY = panel.y;
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
            attack->AttackSucceeded = 1;
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->TimerOrCycles = 0;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            return;
        }
    }
    /* The object cannot move or no panel fits: leave the attack state. */
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

Next ai_attackStepToTarget(void) {
    step_to_target(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackTeleportToTargetPanel ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void init_grounded_collider(BattleObject *object, BattleObject *object_addr);

enum {
    TELEPORT_ATTACK_STEP_ai_attackTeleportToTargetPanel = 0x0C /* attack step recorded for the teleport attack */
};

/* Move the attacker onto its attack's target panel: reset to animation 0, snap its coordinates and
 * collision panels there, and set up a grounded collider. */
void teleport_to_target_panel(BattleObject *battle_obj, AIAttackVars *attack) {
    u32 hit_element = TELEPORT_ATTACK_STEP_ai_attackTeleportToTargetPanel;

    battle_obj->CurAnim = 0;

    u8 panel_x = attack->TargetPanelX;
    u8 panel_y = attack->TargetPanelY;
    battle_obj->PanelX = panel_x;
    battle_obj->PanelY = panel_y;

    set_coordinates_from_panels(battle_obj);
    update_collision_panels_object_updateCollisionPanels(battle_obj);
    init_grounded_collider(battle_obj, battle_obj);

    /* 16-bit store of the attack step: low byte to AttackStep, high byte to StepInitialized */
    attack->AttackStep = hit_element;
    attack->StepInitialized = hit_element >> 8;
}

/* ai_attackTeleportToTargetPanel(object, attack vars) -> attack step, NZ */
Next ai_attackTeleportToTargetPanel(void) {
    u32 object = R5;
    teleport_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_slideXPhase_80F6C96 ── */
struct PanelSlideStep calc_panel_slide_step(u32 target_x, u32 speed, BattleObject *battle_obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 check_object_panel(BattleObject *object);
bool is_value_in_range_inclusive(s32 boundA, s32 boundB, s32 value);
attack_pick_result try_pick_panel(BattleObject *battle_object, AIAttackVars *ai_vars);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 spawn_child_object_sub_80E7BD8(BattleObject *parent, u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
StatusSlotRelease deactivate_and_release_slot(BattleObject *object, BattleObject *object_addr);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
BlockerResult spawnBlockerIfPanelAheadSolid(BattleObject *object, u32 saved_params, u32 saved_damage, u32 saved_colors,
                                            CollisionRegionResult *region);

enum {
    DASH_ANIM_sub_80F6C96 = 0xF,
    DASH_MAX_STEPS = 5,
    DASH_STATE_NEXT_STEP = 4,
    DASH_STATE_FINISHED = 0x10,
    DASH_COUNTER_TIME_sub_80F6C96 = 0xC,
    DASH_PASS_SOUND = 0x146,
    DASH_PASS_EFFECT_PARAM = 0xB0000,
    DASH_PASS_EFFECT_FLAGS = 0xB0100,
    DASH_STEP_OBJECT_FLAG = 0x40 /* object flag cleared first when a step ends */
};

/* The dash is over: put a blocker ahead if that panel is solid.
 * The last two arguments are values the blocker routine only saves and hands back. */
static void finish_dash(BattleObject *self, AIAttackVars *vars, u32 saved_params, u32 saved_damage) {
    CollisionRegionResult region = {0};

    spawnBlockerIfPanelAheadSolid(self, saved_params, saved_damage, (uintptr_t)vars, &region);
    vars->StepAndInitFlag = DASH_STATE_FINISHED;
}

/* Counter window and effect for the frame where the dash crosses its panel's coordinate. */
static void try_dash_pass_effect(BattleObject *self, AIAttackVars *vars, u32 new_x, u32 old_x, u32 target_x) {
    CounterResult counter;

    if (target_x == old_x) {
        return;
    }
    if (!is_value_in_range_inclusive(new_x, old_x, target_x)) {
        return;
    }
    if (try_pick_panel(self, vars).picked == 0) {
        return;
    }

    /* The previous collision address only feeds a result that is not used here. */
    counter = set_counter_time(DASH_COUNTER_TIME_sub_80F6C96, self, 0);
    play_sound_effect(DASH_PASS_SOUND, (uintptr_t)counter.ai_data);
    /* The effect's X and Y are whatever the counter time routine left behind. */
    spawn_child_object_sub_80E7BD8(self, counter.actor_type_or_mask, (uintptr_t)counter.ai_data, DASH_PASS_EFFECT_PARAM,
                                   DASH_PASS_EFFECT_FLAGS);
}

/* Run one frame of the dash attack. */
void update_dash(BattleObject *self, AIAttackVars *vars) {
    u32 target_x, old_x, new_x, old_panel_x;
    u32 collision_flags, collision_mask, step_count;

    /* First frame of a step: set the animation and the slide speed and duration. */
    if (vars->StepInitialized == 0) {
        u32 target_column, speed;
        struct PanelSlideStep slide;

        vars->StepInitialized = AI_STEP_INITIALIZED;
        self->CurAnim = DASH_ANIM_sub_80F6C96;
        target_column = dword_80F6D90[self->Alliance];
        speed = byte_80F6D7C[vars->AttackVariant];
        slide = calc_panel_slide_step(target_column, speed, self);
        self->XVelocity = slide.step;
        vars->StepTimer = slide.quotient;
    }

    target_x = panel_to_screen_coords(self->PanelX, self->PanelY).x;
    old_x = self->XCoord;
    new_x = self->XVelocity + old_x;
    self->XCoord = new_x;

    if (check_object_panel(self) == 0) {
        /* There is no old panel column yet on this exit. */
        finish_dash(self, vars, 0, target_x);
        return;
    }

    try_dash_pass_effect(self, vars, new_x, old_x, target_x);

    /* Move the object's panel and collision along with it. */
    old_panel_x = self->PanelX;
    collision_flags = self->CollisionDataPtr->FlagsFromCollision;
    collision_mask = byte_80F6D98[self->Alliance];
    if (collision_mask & collision_flags) {
        clear_collision_region_object_clearCollisionRegion(self);
    }
    set_panels_from_object(self);
    update_collision_panels_object_updateCollisionPanels(self);
    if (self->PanelX != old_panel_x) {
        set_collision_region_object_setCollisionRegion(self, 1);
    }

    /* Keep sliding until the step timer runs out. */
    if (vars->StepTimer-- != 0) {
        return;
    }

    /* Step complete. */
    deactivate_and_release_slot(self, self);
    clear_object_flags(DASH_STEP_OBJECT_FLAG, self);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, self);
    clear_object_flags(1u << 0x16, self);

    step_count = vars->SubStepIndex + 1;
    vars->SubStepIndex = step_count;
    if (step_count >= DASH_MAX_STEPS) {
        finish_dash(self, vars, old_panel_x, target_x);
        return;
    }

    vars->StepAndInitFlag = DASH_STATE_NEXT_STEP;
}

/* aiAttack_slideXPhase_80F6C96(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_slideXPhase_80F6C96(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_dash(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windDownAndExitPhase_80F6DA0 ── */
StatusSlotRelease deactivate_and_release_slot(BattleObject *object, BattleObject *object_addr);
u32 delete_object_if_not_null(BattleObject *object);
enum {
    WIND_DOWN_ANIMATION = 4,
    WIND_DOWN_FRAMES = 3,
    OBJECT_FLAG_WIND_DOWN_LOW = 0x40,
    OBJECT_FLAG_WIND_DOWN_HIGH = 1 << 0x16
};

/* Last step of an attack: play a short animation, remove the object the attack made, free the status slot, and leave the
 * attack state as a moving object. */
void update_attack_wind_down_sub_80F6DA0(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = WIND_DOWN_ANIMATION;
        attack->StepTimer = WIND_DOWN_FRAMES;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        delete_object_if_not_null(attack->ScratchObject);
        deactivate_and_release_slot(object, object);
        clear_object_flags(OBJECT_FLAG_WIND_DOWN_LOW, object);
        object_set_flag1(1 << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
        clear_object_flags(OBJECT_FLAG_WIND_DOWN_HIGH, object);
        exit_attack_state_object_exitAttackState(object);
    }
}

/* aiAttack_windDownAndExitPhase_80F6DA0(r5 = battle object, r7 = attack vars) */
Next aiAttack_windDownAndExitPhase_80F6DA0(void) {
    update_attack_wind_down_sub_80F6DA0(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHandlerByStateByte_80F6DE4 ── */
void init_attack_vars_sub_80F6E0C(AIAttackVars *attackVars);
void stage_target_panel(BattleObject *object, AIAttackVars *attack);
AttackHitResult apply_attack_hit_to_target(BattleObject *battleObject, AIAttackVars *aiVars);
void cycler_step(BattleObject *object, AIAttackVars *vars, u32 sound_param);
AttackTimeoutResult_battle_attackTimeoutToHiddenHitbox attack_timeout_to_hidden_hitbox(BattleObject *battleObj,
                                                                                       AIAttackVars *attackVars,
                                                                                       ExitAttackResult unchangedExit,
                                                                                       bool entryCarry,
                                                                                       bool entryOverflow);

/* AttackStep values (byte offsets into the handler table) */
enum {
    CYCLE_ATTACK_RESET = 0,
    CYCLE_ATTACK_TARGET = 4,
    CYCLE_ATTACK_HIT = 8,
    CYCLE_ATTACK_CYCLE = 0xC,
    CYCLE_ATTACK_TIMEOUT = 0x10
};

/* Runs the current step of an attack that cycles through the elements. */
static void dispatch_element_cycle_attack_step(BattleObject *object, AIAttackVars *vars, u32 sound_param) {
    switch (vars->AttackStep) {
    case CYCLE_ATTACK_RESET:
        init_attack_vars_sub_80F6E0C(vars);
        break;
    case CYCLE_ATTACK_TARGET:
        stage_target_panel(object, vars);
        break;
    case CYCLE_ATTACK_HIT:
        apply_attack_hit_to_target(object, vars);
        break;
    case CYCLE_ATTACK_CYCLE:
        cycler_step(object, vars, sound_param);
        break;
    case CYCLE_ATTACK_TIMEOUT:
        attack_timeout_to_hidden_hitbox(object, vars, (ExitAttackResult){0}, false, false);
        break;
    default: /* past the handler table */
        break;
    }
}

/* aiAttack_dispatchHandlerByStateByte_80F6DE4(r5 = battle object), r7 = AI attack vars */
Next aiAttack_dispatchHandlerByStateByte_80F6DE4(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    dispatch_element_cycle_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_resetAttackVars_80F6E0C ── */
/* Attack step to set when an AI attack resets for its next stage. */
enum { AI_ATTACK_STEP_NEXT_STAGE = 4 };

/* Reset an AI attack's working variables before the attack starts: clear the secondary attack boost,
 * the timer/cycle count and the scratch word, and set the attack step field. The original stores the
 * attack step as one 16-bit value that covers AttackStep and the byte after it (StepInitialized), so
 * that byte is cleared as well. */
void init_attack_vars_sub_80F6E0C(AIAttackVars *attackVars) {
    u8 hitElement = AI_ATTACK_STEP_NEXT_STAGE;

    attackVars->AttackBoost2 = 0;
    attackVars->TimerOrCycles = 0;
    /* 32-bit clear of the scratch word covers ScratchVar and the halfword after it */
    attackVars->ScratchVar = 0;
    attackVars->Unk_32 = 0;
    attackVars->AttackStep = hitElement;
    attackVars->StepInitialized = 0;
}

Next aiAttack_resetAttackVars_80F6E0C(void) {
    init_attack_vars_sub_80F6E0C(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStageTargetPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* First step of an attack on a panel. The first call lets the panel chooser pick the panel (it gets AttackBoost2 in place of a
 * target); the next calls wait for the step timer. Without a panel, the attack ends. */
void stage_target_panel(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        s32 framesLeft = attack->StepTimer - 1;
        attack->StepTimer = framesLeft;
        if (framesLeft <= 0) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        }
        return;
    }
    attack->StepInitialized = AI_STEP_INITIALIZED;

    if (object_can_move(object)) {
        AiPanelPosition panel =
            choose_ai_target_panel(attack->AttackBoost2, attack->PanelChooseCallback, 0, 0, object, attack);
        if (panel.y != 0) {
            attack->TargetPanelX = panel.x;
            attack->TargetPanelY = panel.y;
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
            attack->AttackSucceeded = 1;
            object->CurAnim = CUR_ANIM_DESPAWN;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
            return;
        }
    }
    /* The object cannot move or no panel fits: leave the attack state. */
    attack->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

Next ai_attackStageTargetPanel(void) {
    stage_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_applyAttackHitToTarget ── */
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
void init_grounded_collider(BattleObject *object, BattleObject *object_addr);

enum {
    HIT_ELEMENT_AFTER_APPLY = 0xC /* value left in the attack's hit element once the hit is applied */
};

/* Place the object on the AI's target panel, refresh its collision state, then copy the
 * attack's damage into the collision data. The hit element is reset. */
AttackHitResult apply_attack_hit_to_target(BattleObject *battleObject, AIAttackVars *aiVars) {
    AttackHitResult result;
    u32 damage;
    CollisionData *collision;

    /* Stop any running animation and move to the target panel. */
    battleObject->CurAnim = 0;
    battleObject->PanelX = aiVars->TargetPanelX;
    battleObject->PanelY = aiVars->TargetPanelY;

    /* Recompute world position, collision panels and the grounded collider. */
    set_coordinates_from_panels(battleObject);
    update_collision_panels_object_updateCollisionPanels(battleObject);
    init_grounded_collider(battleObject, battleObject);

    /* Self damage is the low halfword, the stamina-disabler byte comes from the high halfword. */
    damage = aiVars->DamageAndExtraDamage;
    collision = battleObject->CollisionDataPtr;
    collision->SelfDamage = damage & 0xFFFF;
    collision->StaminaDamageCounterDisabler = damage >> 16;

    aiVars->StepAndInitFlag = HIT_ELEMENT_AFTER_APPLY;

    result.hitElement = HIT_ELEMENT_AFTER_APPLY;
    result.extraDamage = damage >> 16;
    result.collision = collision;
    result.carry = (damage >> 15) & 1;
    return result;
}

/* ai_applyAttackHitToTarget: inputs r5 (object), r7 (AI attack vars); outputs r0 r1 r2 and flags.
 * The compare sets C from the carry; the NZ move then fixes N and Z and leaves C alone. */
Next ai_applyAttackHitToTarget(void) {
    u32 caller_r4 = R4, caller_r6 = R6, return_addr = LR;
    AttackHitResult res = apply_attack_hit_to_target(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.hitElement, R1 = res.extraDamage, R2 = (u32)(uintptr_t)res.collision;
    R4 = caller_r4, R6 = caller_r6, LR = return_addr;
    SET_FLAGS_CMP(res.carry, 1); /* C = carry (carry >= 1) */
    SET_FLAGS_NZ(R0);            /* N and Z from the hit element; C and V unchanged */
    RETURN_TO_CALLER();
}

/* ── battle_aiRandomElementCycler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_aiRandomElementCycler(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ChildAttackSpawnValues spawn_attack_panel_pair(BattleObject *object, AIAttackVars *attack);

u32 spawn_with_high_param(u32 param, u32 first_arg, u32 second_arg, BattleObject *parent);
/* generated wrapper: object_spawnType4Id0x64WithHighHalfParam_80F7500 calls its typed function spawn_with_high_param directly (C values, no guest registers) */
static inline u32 call_sub_80F7500_battle_aiRandomElementCycler(u32 param, u32 first_arg, u32 second_arg,
                                                                BattleObject *parent) {
    return spawn_with_high_param(param, first_arg, second_arg, parent);
}

DifficultySpeedResult difficulty_speed(BattleObject *object, AIAttackVars *attack_vars);
typedef struct {
    u32 product;
    u32 quotient;
} call_ai_getDifficultySpeed_result;
/* generated wrapper: ai_getDifficultySpeed calls its typed function difficulty_speed directly (C values, no guest registers) */
static inline call_ai_getDifficultySpeed_result call_ai_getDifficultySpeed(BattleObject *object,
                                                                           AIAttackVars *attack_vars) {
    DifficultySpeedResult result = difficulty_speed(object, attack_vars);
    return (call_ai_getDifficultySpeed_result){result.product, result.quotient};
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline void call_object_getCoordinatesForPanels_battle_aiRandomElementCycler(u32 column, u32 row) {
    panel_to_screen_coords(column, row);
}

u32 check_object_panel(BattleObject *object);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_aiRandomElementCycler(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_aiRandomElementCycler(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
typedef struct {
    u32 delta_y;
    u32 old_x;
    u32 old_y;
} call_object_updateCollisionPanels_result_battle_aiRandomElementCycler;
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline call_object_updateCollisionPanels_result_battle_aiRandomElementCycler
call_object_updateCollisionPanels_battle_aiRandomElementCycler(BattleObject *object) {
    CollisionPanelsResult result = update_collision_panels_object_updateCollisionPanels(object);
    return (call_object_updateCollisionPanels_result_battle_aiRandomElementCycler){result.delta_y, result.old_x,
                                                                                   result.old_y};
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_battle_aiRandomElementCycler(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 delete_object_if_not_null(BattleObject *object);
/* generated wrapper: object_deleteIfNotNull calls its typed function delete_object_if_not_null directly (C values, no guest registers) */
static inline void call_object_deleteIfNotNull_battle_aiRandomElementCycler(BattleObject *object) {
    delete_object_if_not_null(object);
}

void deactivate_battle_object(BattleObject *object, BattleObject *object_addr);
/* generated wrapper: battle_deactivateObject calls its typed function deactivate_battle_object directly (C values, no guest registers) */
static inline void call_battle_deactivateObject_battle_aiRandomElementCycler(BattleObject *r5) {
    deactivate_battle_object(r5, r5);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battle_aiRandomElementCycler(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battle_aiRandomElementCycler(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

PositiveRngResult step_positive_rng(void);
typedef struct {
    u32 value;
    u32 seed_shl1;
    u32 seed_sign;
} call_GetPositiveSignedRNG_result_battle_aiRandomElementCycler;
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline call_GetPositiveSignedRNG_result_battle_aiRandomElementCycler
call_GetPositiveSignedRNG_battle_aiRandomElementCycler(void) {
    PositiveRngResult result = step_positive_rng();
    return (call_GetPositiveSignedRNG_result_battle_aiRandomElementCycler){result.value, result.seed_shl1,
                                                                           result.seed_sign};
}

BlockerResult spawnBlockerIfPanelAheadSolid(BattleObject *object, u32 saved_params, u32 saved_damage, u32 saved_colors,
                                            CollisionRegionResult *region);

/* battle_aiRandomElementCycler (0x080F6EA6). */
enum {
    SWEEP_START_SOUND = 0xE3,
    SWEEP_SPAWN_PARAM = 0xC,
    SWEEP_END_CLEAR_FLAGS = 0x40,
    SWEEP_END_CLEAR_FLAG_BIT = 0x16,
    SWEEP_PASS_COUNT = 5,
    RANDOM_ELEMENT_MASK = 7
};

/* End the sweep: block a solid panel ahead and set AttackStep to the final step. */
static void exit_with_blocker(BattleObject *object, AIAttackVars *vars) {
    CollisionRegionResult region = {0};
    /* The saved parameter and damage values are only handed back, and unused here. */
    spawnBlockerIfPanelAheadSolid(object, 0, 0, (uintptr_t)vars, &region);
    vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
}

void cycler_step(BattleObject *object, AIAttackVars *vars, u32 sound_param) {
    /* First pass of the attack: pick the element and start the cycle. */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_WAIT_TIMER;
        call_PlaySoundEffect_battle_aiRandomElementCycler(SWEEP_START_SOUND, sound_param);

        ChildAttackSpawnValues pair = spawn_attack_panel_pair(object, vars);

        vars->ScratchVarWord = call_sub_80F7500_battle_aiRandomElementCycler(
            SWEEP_SPAWN_PARAM, pair.panel_x_or_flag_bit, pair.panel_y_or_flags, object);

        call_ai_getDifficultySpeed_result speed = call_ai_getDifficultySpeed(object, vars);
        object->XVelocity = speed.product;
        vars->StepTimer = speed.quotient;
    }

    /* Move by the velocity, then update the panels under the object. */
    call_object_getCoordinatesForPanels_battle_aiRandomElementCycler(object->PanelX, object->PanelY);
    object->XCoord = object->XVelocity + object->XCoord;

    if (check_object_panel(object) == 0) {
        exit_with_blocker(object, vars);
        return;
    }

    u32 old_panel_x = object->PanelX;
    u32 collision_flags = object->CollisionDataPtr->FlagsFromCollision;
    u32 alliance_mask = byte_80F6F74[object->Alliance];
    if ((alliance_mask & collision_flags) != 0) {
        call_object_clearCollisionRegion_battle_aiRandomElementCycler(object);
    }
    call_object_setPanelsFromCoordinates_battle_aiRandomElementCycler(object);
    call_object_updateCollisionPanels_battle_aiRandomElementCycler(object);

    if (object->PanelX != old_panel_x) {
        call_object_setCollisionRegion_battle_aiRandomElementCycler(1, object);
    }

    /* Step timer: while it is still counting down, nothing else happens. */
    if (vars->StepTimer-- != 0) {
        return;
    }

    /* Timer expired: release the attack's objects and flags. */
    call_object_deleteIfNotNull_battle_aiRandomElementCycler(vars->ScratchObject);
    call_battle_deactivateObject_battle_aiRandomElementCycler(object);
    call_object_clearFlag_battle_aiRandomElementCycler(SWEEP_END_CLEAR_FLAGS, object);
    call_object_setFlag1_battle_aiRandomElementCycler(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    call_object_clearFlag_battle_aiRandomElementCycler(1u << SWEEP_END_CLEAR_FLAG_BIT, object);

    u32 cycles = vars->TimerOrCycles + 1;
    vars->TimerOrCycles = cycles;
    if (cycles >= SWEEP_PASS_COUNT) {
        exit_with_blocker(object, vars);
        return;
    }

    /* Next element: a random one, never the same as the last boost. */
    u32 element = call_GetPositiveSignedRNG_battle_aiRandomElementCycler().value & RANDOM_ELEMENT_MASK;
    if (element == vars->AttackBoost2) {
        element = (element + 1) & RANDOM_ELEMENT_MASK;
    }
    vars->AttackBoost2 = element;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next battle_aiRandomElementCycler(void) {
    u32 caller_saved_low = R4;
    u32 caller_saved_high = R6;
    cycler_step(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R4 = caller_saved_low;
    R6 = caller_saved_high;
    RETURN_TO_CALLER();
}

/* ── battle_attackTimeoutToHiddenHitbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 delete_object_if_not_null(BattleObject *object);
void deactivate_battle_object(BattleObject *object, BattleObject *object_addr);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* battle_attackTimeoutToHiddenHitbox (080F6F7C): attack timer. The first call starts the
 * hidden-hitbox phase with a short step timer. Later calls count the timer down and, when it
 * runs out, turn the attack object into a hidden, still-moving hitbox and leave the attack state. */

enum {
    HIDDEN_HITBOX_CLEARED_FLAG = 0x40,  /* object flag dropped when the object is hidden */
    HIDDEN_HITBOX_CLEARED_HIGH_BIT = 22 /* second object flag dropped, after movement is set */
};

AttackTimeoutResult_battle_attackTimeoutToHiddenHitbox attack_timeout_to_hidden_hitbox(BattleObject *battleObj,
                                                                                       AIAttackVars *attackVars,
                                                                                       ExitAttackResult unchangedExit,
                                                                                       bool entryCarry,
                                                                                       bool entryOverflow) {
    AttackTimeoutResult_battle_attackTimeoutToHiddenHitbox result;
    result.exitState = unchangedExit;

    if (attackVars->StepInitialized == 0) {
        /* First call: start the hidden-hitbox phase. Carry and overflow stay as they were. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = CUR_ANIM_DESPAWN;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
        result.value = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
        result.carry = entryCarry;
        result.overflow = entryOverflow;
        return result;
    }

    /* Count the step timer down; carry and overflow are those of timer - 1. */
    u32 timer = attackVars->StepTimer;
    u32 newTimer = timer - 1;
    attackVars->StepTimer = newTimer;
    if ((s32)newTimer > 0) {
        result.value = newTimer;
        result.carry = timer >= 1;
        result.overflow = false; /* a 16-bit timer cannot overflow here */
        return result;
    }

    /* Timer expired: finish the attack. */
    delete_object_if_not_null(attackVars->ScratchObject);
    deactivate_battle_object(battleObj, battleObj);
    clear_object_flags(HIDDEN_HITBOX_CLEARED_FLAG, battleObj);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battleObj);
    clear_object_flags(1u << HIDDEN_HITBOX_CLEARED_HIGH_BIT, battleObj);

    /* Copy the damage and stamina-damage disablers into the collision data. */
    u32 disabler = battleObj->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collision = battleObj->CollisionDataPtr;
    collision->SelfDamage = disabler & 0xFFFF;
    collision->StaminaDamageCounterDisabler = disabler & 0xFF;

    /* Leaving the attack state decides the final value and flags. */
    result.exitState = exit_attack_state_object_exitAttackState(battleObj);
    result.value = 0;
    result.carry = result.exitState.carry;
    result.overflow = false;
    return result;
}

Next battle_attackTimeoutToHiddenHitbox(void) {
    AttackTimeoutResult_battle_attackTimeoutToHiddenHitbox res =
        attack_timeout_to_hidden_hitbox(G(BattleObject, R5), G(AIAttackVars, R7),
                                        (ExitAttackResult){R1, 0, 0xFFFFFFFF, 0, 0, 0}, CARRY_FLAG(), OVERFLOW_FLAG());
    SET_FLAGS_NZ(R0 = res.value);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_aiGetAllianceOffsetAndTier_80F6FD0 ── */
/* Lowest and highest value of the attack tier byte that is accepted. */
#define KIND_MIN 1
#define KIND_MAX 3

/* Tier index offset used when the object is on the non-zero alliance side. */
enum { OPPOSING_SIDE_TIER_OFFSET = 7 };

typedef struct {
    u32 allianceOffset; /* 0 for alliance 0, OPPOSING_SIDE_TIER_OFFSET for the other side */
    u32 kind;           /* the tier byte if it is KIND_MIN..KIND_MAX, else 0 */
} AllianceKind;

/* Look up the object's side offset and the AI data's tier (limited to 1..3). */
static AllianceKind get_alliance_offset_and_kind(AIData *aiData, BattleObject *object) {
    AllianceKind result;
    u32 kind;

    result.allianceOffset = object->Alliance != 0 ? OPPOSING_SIDE_TIER_OFFSET : 0;

    kind = aiData->BurstShotTimer;

    if (kind < KIND_MIN || kind > KIND_MAX) {
        result.kind = 0;
    } else {
        result.kind = kind;
    }
    return result;
}

/* battle_aiGetAllianceOffsetAndTier_80F6FD0(AI data, battle object) -> side offset, kind, AI data */
Next battle_aiGetAllianceOffsetAndTier_80F6FD0(void) {
    AllianceKind result = get_alliance_offset_and_kind(G(AIData, R0), G(BattleObject, R5));
    R0 = result.allianceOffset;
    R1 = result.kind;
    RETURN_TO_CALLER();
}

/* ── ai_pickPanelMatchingFlagsNearObject ── */
u32 object_read_flags(BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PanelColumnScan scan_panel_column_with_object_get_panel_data_offset_address(u32 object, u8 *panel_id_list,
                                                                            u32 wanted_set, u32 wanted_clear,
                                                                            u32 *object_get_panel_data_offset_address,
                                                                            u32 *checked_index_value);
PositiveRngResult step_positive_rng(void);
FrontDirection front_direction_of(BattleObject *obj);

enum {
    /* Actors with any of these object flags skip the row-by-row search. */
    FLAGS_SKIP_ROW_SEARCH = 0xA000,
    /* The column at the back of each alliance's side of the field. */
    BACK_COLUMN_ALLIANCE_0 = 1,
    BACK_COLUMN_ALLIANCE_1 = 6,
    /* Distance from the row above the anchor to the row below it. */
    NEIGHBOUR_ROW_STRIDE = 2,
    /* A listed panel holds x in the low bits and y in the high nibble. */
    PANEL_ID_X_MASK_ai_pickPanelMatchingFlagsNearObject = 7,
    PANEL_LIST_SIZE_ai_pickPanelMatchingFlagsNearObject = 4
};

typedef struct {
    u32 x;                   /* chosen column, shifted against the actor's facing */
    u32 y;                   /* chosen row */
    u32 quotient;            /* the division's quotient after a random pick, else 0 */
    bool keeps_search_value; /* no division ran: what the panel search left behind stands */
} PanelPick_ai_pickPanelMatchingFlagsNearObject;

/* The column at the back of the actor's side of the field. */
static u32 back_column_of(const BattleObject *actor) {
    if (actor->Alliance != 0) {
        return BACK_COLUMN_ALLIANCE_1;
    }
    return BACK_COLUMN_ALLIANCE_0;
}

/* Step the chosen column one panel against the actor's facing. */
static PanelPick_ai_pickPanelMatchingFlagsNearObject step_behind(u32 x, u32 y, BattleObject *actor) {
    u32 back_step = 0 - front_direction_of(actor).facing_multiplier;
    PanelPick_ai_pickPanelMatchingFlagsNearObject pick = {x + back_step, y, 0, true};
    return pick;
}

/* Choose one of the collected panels at random. */
static PanelPick_ai_pickPanelMatchingFlagsNearObject pick_random_panel_ai_pickPanelMatchingFlagsNearObject(
    const u8 *panels, u32 count, BattleObject *actor, u32 *seed_sign) {
    PositiveRngResult rng_result = step_positive_rng();
    *seed_sign = rng_result.seed_sign;
    u32 rng = rng_result.value;
    BiosDivision division = bios_divide(rng, count);

    u32 panel = panels[division.remainder];
    PanelPick_ai_pickPanelMatchingFlagsNearObject pick =
        step_behind(panel & PANEL_ID_X_MASK_ai_pickPanelMatchingFlagsNearObject, panel >> 4, actor);
    pick.quotient = division.magnitude;
    pick.keeps_search_value = false;
    return pick;
}

/* Find a panel in the actor's back column that passes the flag filters,
 * preferring the anchor's row, then its neighbours, then anywhere in the column.
 * seed_sign is set by the last of these calls: test_panel, step_positive_rng; it stays as it is when there is none. */
static PanelPick_ai_pickPanelMatchingFlagsNearObject pick_panel_near_object(const BattleObject *anchor,
                                                                            u32 required_flags, u32 forbidden_flags,
                                                                            BattleObject *actor, u32 *seed_sign) {
    u8 panels[PANEL_LIST_SIZE_ai_pickPanelMatchingFlagsNearObject];
    u32 anchor_row = anchor->PanelY;
    u32 count = 0;

    if ((object_read_flags(actor) & FLAGS_SKIP_ROW_SEARCH) == 0) {
        u32 x = back_column_of(actor);
        if (test_panel_with_checked_index(x, anchor_row, required_flags, forbidden_flags, seed_sign).check.result !=
            0) {
            return step_behind(x, anchor_row, actor);
        }

        /* Collect whichever of the rows above and below qualify. */
        for (s32 offset = -1; offset <= 1; offset += NEIGHBOUR_ROW_STRIDE) {
            u32 y = anchor_row + offset;
            x = back_column_of(actor);
            if (test_panel_with_checked_index(x, y, required_flags, forbidden_flags, seed_sign).check.result != 0) {
                panels[count] = x | (y << 4);
                count++;
            }
        }
    }

    if (count == 0) {
        /* Nothing nearby: search the whole column. */
        u32 object_get_panel_data_offset_address = 0;
        PanelColumnScan found = scan_panel_column_with_object_get_panel_data_offset_address(
            back_column_of(actor), panels, required_flags, forbidden_flags, &object_get_panel_data_offset_address,
            seed_sign);
        if (found.count == 0) {
            PanelPick_ai_pickPanelMatchingFlagsNearObject none = {0, 0, 0, true};
            return none;
        }
        count = found.count;
    }

    return pick_random_panel_ai_pickPanelMatchingFlagsNearObject(panels, count, actor, seed_sign);
}

/* ai_pickPanelMatchingFlagsNearObject(r0 = anchor object, r2 = required panel flags,
 * r3 = forbidden panel flags, r5 = actor) -> r0 = panel x, r1 = panel y */
Next ai_pickPanelMatchingFlagsNearObject(void) {
    u32 saved_r7 = R7;
    PanelPick_ai_pickPanelMatchingFlagsNearObject pick =
        pick_panel_near_object(G(BattleObject, R0), R2, R3, G(BattleObject, R5), &R3);
    R0 = pick.x;
    R1 = pick.y;
    R3 = pick.quotient | (pick.keeps_search_value * R3);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackCalcFacingOffset_80F70A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_aiAttackCalcFacingOffset_80F70A0(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum { ALLIANCE_MIRROR_SUM = 7, FACING_OFFSET_DISTANCE = 3 };

typedef struct {
    u32 offset;
    u32 second;
} FacingOffset;

/* Mirror the attack position for the opposing alliance, then shift it
 * three units opposite the object's facing direction. */
static FacingOffset facing_offset_compute(u32 index, BattleObject *object) {
    const Rec_byte_80F70D0 *pair = &byte_80F70D0[index];
    u32 base_offset = pair->unk_00;
    u32 second = pair->unk_01;

    if (object->Alliance != 0) {
        base_offset = ALLIANCE_MIRROR_SUM - base_offset;
    }

    u32 direction = call_object_getFrontDirection_battle_aiAttackCalcFacingOffset_80F70A0(object);
    u32 facing_adjustment = -direction * FACING_OFFSET_DISTANCE;

    return (FacingOffset){.offset = base_offset + facing_adjustment, .second = second};
}

/* battle_aiAttackCalcFacingOffset_80F70A0(r0 = index, r5 = object) -> r0 */
Next battle_aiAttackCalcFacingOffset_80F70A0(void) {
    FacingOffset result = facing_offset_compute(R0, G(BattleObject, R5));
    R0 = result.offset;
    R1 = result.second;
    R3 = FACING_OFFSET_DISTANCE;
    RETURN_TO_CALLER();
}

/* ── battle_calcPanelSlideStep ── */
/* battle_calcPanelSlideStep: 080F70E0-080F710A THUMB, bn6f asm31.s:144992
 *
 * Computes the per-frame slide step for a battle object moving toward a target
 * panel column. dx = object's panel column - target column. The step is the
 * speed, negated when the object is at or right of the target. Returns the
 * step and the BIOS Div of (|dx| * 0x280000) by speed.
 */

#define PANEL_SLIDE_FIXED_ONE 0x280000u /* 0x28 << 16 */

/* BIOS Div (SWI 6): quotient of number / denom, both signed. */
static u32 bios_div_battle_calcPanelSlideStep(u32 number, u32 denom) {
    return bios_divide(number, denom).quotient;
}

struct PanelSlideStep calc_panel_slide_step(u32 target_x, u32 speed, BattleObject *battle_obj) {
    struct PanelSlideStep out;
    u32 panel_x = battle_obj->PanelX;
    s32 dx = panel_x - target_x;
    u32 step = speed;
    u32 distance;
    u32 product;

    /* Negate the step when the object is at or right of the target. */
    if (dx >= 0) {
        step = 0 - speed;
    }

    /* Absolute column distance. */
    if (dx < 0) {
        distance = 0 - (u32)dx;
    } else {
        distance = dx;
    }

    product = PANEL_SLIDE_FIXED_ONE * distance;

    out.step = step;
    out.quotient = bios_div_battle_calcPanelSlideStep(product, speed);
    return out;
}

/* battle_calcPanelSlideStep adapter: target column, speed and battle object in;
 * step and quotient out. */
Next battle_calcPanelSlideStep(void) {
    struct PanelSlideStep result = calc_panel_slide_step(R0, R1, G(BattleObject, R5));
    R0 = result.step;
    R1 = result.quotient;
    RETURN_TO_CALLER();
}

/* ── ai_getDifficultySpeed ── */
/* Travel duration numerator: nine lengths of 0x28 units (360 units) in 16.16 fixed point. */
enum { TRAVEL_LENGTH_COUNT = 9, TRAVEL_LENGTH_UNITS = 0x28 };

static const u32 TRAVEL_DURATION_NUMERATOR = TRAVEL_LENGTH_COUNT * ((u32)TRAVEL_LENGTH_UNITS << 16);

/* Speed table entries are selected by AI difficulty tier. */

FrontDirection front_direction_of(BattleObject *obj);

/* Scales the object's facing direction by the difficulty speed. The tier and table
 * are read after the facing-direction call, as the original does. */
DifficultySpeedResult difficulty_speed(BattleObject *object, AIAttackVars *attack_vars) {
    DifficultySpeedResult result;
    /* The object parameter is the battle object's address held as a number. */
    u32 facing_direction = front_direction_of(object).facing_multiplier;
    u32 tier = attack_vars->AttackVariant;
    s32 speed = byte_80F7130[tier];

    result.product = facing_direction * speed;
    result.quotient = bios_divide(TRAVEL_DURATION_NUMERATOR, speed).quotient;
    return result;
}

/* ai_getDifficultySpeed(object, attack vars) -> scaled facing direction, travel duration quotient */
Next ai_getDifficultySpeed(void) {
    DifficultySpeedResult result = difficulty_speed(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.product;
    R1 = result.quotient;
    RETURN_TO_CALLER();
}

/* ── battle_deactivateObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);

/* What releasing the object's status list slot leaves for the caller. */

/* Deactivate a battle object: write 0xFF to its Z halfword, then drop its
 * sprite shadow and collision region and release its status list slot. */
StatusSlotRelease deactivate_and_release_slot(BattleObject *object, BattleObject *object_addr) {
    StatusSlotRelease result;

    object->Z16 = BATTLE_OBJ_Z16_INACTIVE;

    set_sprite_no_shadow((ObjectHeader *)object_addr);
    call_object_clearCollisionRegion(object_addr);
    result.released = release_matching_slot((uintptr_t)object_addr, &result.slot, &result.remaining);
    return result;
}

/* Deactivate a battle object, for callers that need nothing back. */
void deactivate_battle_object(BattleObject *object, BattleObject *object_addr) {
    deactivate_and_release_slot(object, object_addr);
}

/* battle_deactivateObject(r5 = battle object) */
Next battle_deactivateObject(void) {
    StatusSlotRelease release = deactivate_and_release_slot(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initGroundedCollider ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_initGroundedCollider(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);

/* Set up the collision data of a battle object that stands on the ground:
 * zero its height, turn on its sprite's shadow, set collision region 1
 * and claim a blank slot for it in the battle status list. */
AddStatusResult reset_grounded_collider(BattleObject *object, BattleObject *object_addr) {
    object->Z16 = 0;

    set_sprite_shadow_flags((ObjectHeader *)object_addr);
    call_object_setCollisionRegion_battle_initGroundedCollider(1, object_addr);

    return status_list_add(0, 0, object_addr);
}

void init_grounded_collider(BattleObject *object, BattleObject *object_addr) {
    reset_grounded_collider(object, object_addr);
}

/* battle_initGroundedCollider(battle object at the guest address in R5) */
Next battle_initGroundedCollider(void) {
    AddStatusResult status = reset_grounded_collider(G(BattleObject, R5), G(BattleObject, R5));
    R3 = status.slots_left_or_new_kind;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelUnderObject_80F716E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_convertXYToPanelXY_800E258_result_sub_80F716E;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result_sub_80F716E call_convertXYToPanelXY_800E258_sub_80F716E(u32 r0,
                                                                                                             u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result_sub_80F716E){result.column, result.row};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_sub_80F716E(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80F716E(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

/* Look up the panel under the object and classify it.
 * Returns the panel column when the panel flag test reports a match;
 * otherwise 0 when the panel is on the battle grid and 1 when it is not. */
u32 check_object_panel(BattleObject *object) {
    /* The position is read as whole 32-bit words, wider than the 16-bit members
     * that start at the same places, so the full width is kept here. */
    u32 x = *(u32 *)&object->X;
    u32 y = *(u32 *)&object->YFraction;
    call_convertXYToPanelXY_800E258_result_sub_80F716E panel = call_convertXYToPanelXY_800E258_sub_80F716E(x, y);

    /* Panel flag masks stored in ROM */
    u32 required_flags = dword_80F71A0.unk_00;
    u32 forbidden_flags = dword_80F71A0.unk_04;

    if (call_object_checkPanelParameters_sub_80F716E(panel.panel_x, panel.panel_y, required_flags, forbidden_flags) !=
        0) {
        return panel.panel_x;
    }
    if (call_object_isValidPanel_sub_80F716E(panel.panel_x, panel.panel_y) != 0) {
        return 0;
    }
    return 1;
}

/* battle_checkPanelUnderObject_80F716E(r5 = object) -> r0 */
Next battle_checkPanelUnderObject_80F716E(void) {
    R0 = check_object_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_checkCurPanelFlags0x10010OrOffGrid_80F71A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 valid;
    u32 row;
} call_object_isValidPanel_result_sub_80F71A8;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_sub_80F71A8 call_object_isValidPanel_sub_80F71A8(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_sub_80F71A8){result.valid, result.row};
}

/* Panel coordinates and the last comparison of the panel flag test. */

/* Converts a battle object's position to a panel and tests the panel's flags.
 * On a match, panel_x/panel_y are the panel's column and row.
 * Otherwise panel_x is 1 when the panel is off the grid, 0 when it is on it,
 * and panel_y comes from the grid check. */
ObjectPanelStatus check_object_panel_sub_80F71A8(BattleObject *object) {
    ObjectPanelStatus status;
    PanelPosition_convertXYToPanelXY_800E258 position = position_to_panel(object->XCoord, object->YCoord);

    PanelCheckResult_object_checkPanelParameters check =
        check_panel_flags(position.column, position.row, dword_80F71D8, dword_80F71DC);
    status.cmp_lhs = check.cmp_lhs;
    status.cmp_rhs = check.cmp_rhs;

    if (check.result != 0) {
        /* The panel has the wanted flags: return its coordinates. */
        status.panels.panel_x = position.column;
        status.panels.panel_y = position.row;
        return status;
    }

    /* No match: report whether the panel is off the grid. */
    call_object_isValidPanel_result_sub_80F71A8 grid =
        call_object_isValidPanel_sub_80F71A8(position.column, position.row);
    status.panels.panel_x = (grid.valid == 0) ? 1 : 0;
    status.panels.panel_y = grid.row;
    return status;
}

Next object_checkCurPanelFlags0x10010OrOffGrid_80F71A8(void) {
    ObjectPanelStatus status = check_object_panel_sub_80F71A8(G(BattleObject, R5));
    R0 = status.panels.panel_x;
    RETURN_TO_CALLER();
}

/* ── ai_tryPickPanelsAtColumnStep_80F71E0 ── */
PanelPickResult_ai_pickRandomMatchingPanels pick_random_matching_panels(s32 max_effects, u32 spawn_arg,
                                                                        BattleObject *object, AIAttackVars *ai_vars);

enum {
    ATTACK_STEP_COUNT_ai_tryPickPanelsAtColumnStep_80F71E0 =
        3,           /* strike steps of the attack, and the stride of both step tables */
    NO_SPAWN_ARG = 0 /* spawn argument for the panel pick when the caller supplies none */
};

/* If the object has reached the column set for the current attack step, pick
 * panels for the attack and advance the step counter. spawn_arg is handed on to
 * the panel pick. */
static attack_pick_result try_pick_panel_with_spawn_arg(BattleObject *battle_object, AIAttackVars *ai_vars,
                                                        u32 spawn_arg) {
    attack_pick_result res = {0, (uintptr_t)battle_object, ai_vars};

    u32 step = ai_vars->TimerOrCycles;
    if (step >= ATTACK_STEP_COUNT_ai_tryPickPanelsAtColumnStep_80F71E0) {
        return res;
    }

    /* The strike column depends on the step and the object's alliance. */
    u32 strike_column =
        byte_80F7220[step + battle_object->Alliance * ATTACK_STEP_COUNT_ai_tryPickPanelsAtColumnStep_80F71E0];
    if (strike_column != battle_object->PanelX) {
        return res;
    }

    /* The number of panels to affect depends on the attack variant and the step. */
    u32 variant = ai_vars->AttackVariant;
    u32 max_panels =
        byte_80F722C[variant * ATTACK_STEP_COUNT_ai_tryPickPanelsAtColumnStep_80F71E0 + ai_vars->TimerOrCycles];

    PanelPickResult_ai_pickRandomMatchingPanels pick =
        pick_random_matching_panels(max_panels, spawn_arg, battle_object, ai_vars);
    res.battle_object = pick.object;
    res.ai_vars = pick.ai_vars;

    res.ai_vars->TimerOrCycles++;

    res.picked = 1;
    return res;
}

/* Entry for C callers, which pass no spawn argument on to the panel pick. */
attack_pick_result try_pick_panel(BattleObject *battle_object, AIAttackVars *ai_vars) {
    return try_pick_panel_with_spawn_arg(battle_object, ai_vars, NO_SPAWN_ARG);
}

/* ai_tryPickPanelsAtColumnStep_80F71E0(r5 = battle object, r7 = AI attack vars) -> r0 = picked flag, r5, r7 */
Next ai_tryPickPanelsAtColumnStep_80F71E0(void) {
    u32 object = R5;
    u32 vars = R7;
    attack_pick_result res = try_pick_panel_with_spawn_arg(G(BattleObject, object), G(AIAttackVars, vars), R3);
    R0 = res.picked;
    R5 = object;
    R7 = vars;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomMatchingPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_ai_pickRandomMatchingPanels(u32 object, u32 aux, u32 wanted_set,
                                                                               u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_ai_pickRandomMatchingPanels(u32 panel_x, u32 panel_y,
                                                                        ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
/* generated wrapper: object_getPanelsExceptCurrentFiltered calls its typed function get_other_panels_filtered directly (C values, no guest registers) */
static inline u32 call_object_getPanelsExceptCurrentFiltered_ai_pickRandomMatchingPanels(u32 required, u32 forbidden,
                                                                                         BattleObject *object,
                                                                                         u8 *panel_list) {
    return get_other_panels_filtered(required, forbidden, object, panel_list);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
SpawnChildResult_sub_80D5EB0 perform_panel_effect(u32 panel_x, u32 panel_y, u32 spawn_arg, BattleObject *parent,
                                                  AIAttackVars *attack_vars);
/* ai_performPanelEffect calls its typed function perform_panel_effect directly and returns the
 * spawn argument that the effect hands on. */
static inline u32 call_ai_performPanelEffect(u32 panel_x, u32 panel_y, u32 spawn_arg, BattleObject *parent,
                                             AIAttackVars *attack_vars) {
    return perform_panel_effect(panel_x, panel_y, spawn_arg, parent, attack_vars).r3;
}

/* ai_pickRandomMatchingPanels (080F7238): gathers the panels around the AI target that
 * match the object's alliance, reserves them, shuffles the groups and performs the
 * panel effects on a list kept in this function's stack frame. */

enum {
    PANEL_LIST_SIZE_ai_pickRandomMatchingPanels = 0x18, /* bytes the original keeps on the stack for it */
    NEIGHBOUR_PANELS = 8,                               /* panels surrounding the target */
    AREA_PANELS = 9,                                    /* the surrounding panels and the centre */
    OFFSET_ENTRY_SIZE = 2,                              /* bytes per (dx, dy) pair in the offset table */
    OFFSET_DX = 0,
    OFFSET_DY = 1,
    PACKED_PANEL_X_MASK_ai_pickRandomMatchingPanels = 7 /* x bits of a packed panel byte */
};

/* Offset of neighbour n: the eight surrounding panels, then the centre. */
static u32 neighbour_dx(u32 n) {
    return byte_80F7380[n * OFFSET_ENTRY_SIZE + OFFSET_DX];
}
static u32 neighbour_dy(u32 n) {
    return byte_80F7380[n * OFFSET_ENTRY_SIZE + OFFSET_DY];
}

/* One list byte per panel: x in the low nibble, y in the high nibble. */
static u32 pack_panel_ai_pickRandomMatchingPanels(u32 x, u32 y) {
    return (y << 4) | x;
}

/* object_checkPanelParameters using the table entry for the object's alliance. */
static bool panel_is_targetable(BattleObject *object, u32 x, u32 y) {
    const Rec_byte_80F7398 *entry = &byte_80F7398[object->Alliance];
    return call_object_checkPanelParameters_ai_pickRandomMatchingPanels(x, y, entry->unk_00, entry->unk_04) != 0;
}

/* Writes the panels that pass the filter to out and returns how many there are. */
static s32 collect_filtered_panels(BattleObject *object, u8 *out) {
    const Rec_byte_80F73AC *entry = &byte_80F73AC[object->Alliance];
    return call_object_getPanelsExceptCurrentFiltered_ai_pickRandomMatchingPanels(entry->unk_00, entry->unk_04, object,
                                                                                  out);
}

/* spawn_arg is handed to the first panel effect unless a shuffle replaces it; each effect
 * hands its own value on to the next one. */
PanelPickResult_ai_pickRandomMatchingPanels pick_random_matching_panels(s32 max_effects, u32 spawn_arg,
                                                                        BattleObject *object, AIAttackVars *ai_vars) {
    _Alignas(u32) u8 list[PANEL_LIST_SIZE_ai_pickRandomMatchingPanels];
    BattleObject *target = ai_vars->TargetObjectPtr;
    u32 target_x = target->PanelX;
    u32 target_y = target->PanelY;
    s32 self_count = 0;      /* entries for the target panel itself (0 or 1) */
    s32 neighbour_count = 0; /* entries for the surrounding panels */
    s32 filtered_count;      /* entries returned by the filter */
    s32 total;

    /* Stage 1: the target panel itself, if it matches. */
    if (panel_is_targetable(object, target_x, target_y)) {
        *list = pack_panel_ai_pickRandomMatchingPanels(target_x, target_y);
        self_count = 1;
    }

    /* Stage 2: the matching surrounding panels, appended after the first entry. */
    for (u32 n = 0; n < NEIGHBOUR_PANELS; n++) {
        u32 x = target_x + neighbour_dx(n);
        u32 y = target_y + neighbour_dy(n);
        if (panel_is_targetable(object, x, y)) {
            list[self_count + neighbour_count] = pack_panel_ai_pickRandomMatchingPanels(x, y);
            neighbour_count++;
        }
    }

    /* Stage 3: reserve the centre and all eight surrounding panels. */
    for (u32 n = 0; n < AREA_PANELS; n++) {
        call_object_reservePanel_ai_pickRandomMatchingPanels(target_x + neighbour_dx(n), target_y + neighbour_dy(n),
                                                             (ObjectHeader *)object);
    }

    /* Stage 4: append the panels the filter lets through, after the matching ones. */
    filtered_count = collect_filtered_panels(object, list + self_count + neighbour_count);

    /* Stage 5: release the reservations again. */
    for (u32 n = 0; n < AREA_PANELS; n++) {
        remove_panel_reserve(target_x + neighbour_dx(n), target_y + neighbour_dy(n), (uintptr_t)object);
    }

    /* Stage 6: shuffle the surrounding group, then the filtered group, when each has
     * more than one entry. */
    if (neighbour_count > 1) {
        spawn_arg = shuffle_byte_list_ShuffleByteList_PrimaryRNG(list + self_count, neighbour_count, neighbour_count)
                        .last_index;
    }
    if (filtered_count > 1) {
        spawn_arg = shuffle_byte_list_ShuffleByteList_PrimaryRNG(list + self_count + neighbour_count, filtered_count,
                                                                 filtered_count)
                        .last_index;
    }

    /* Stage 7: perform the effect of each listed panel, up to max_effects of them. */
    total = filtered_count + self_count + neighbour_count;
    for (s32 k = 0; k < total; k++) {
        u32 packed = list[k];
        spawn_arg = call_ai_performPanelEffect(packed & PACKED_PANEL_X_MASK_ai_pickRandomMatchingPanels, packed >> 4,
                                               spawn_arg, object, ai_vars);
        if (k + 1 >= max_effects) {
            break;
        }
    }

    {
        PanelPickResult_ai_pickRandomMatchingPanels result = {(uintptr_t)object, ai_vars};
        return result;
    }
}

/* Thin adapter. */
Next ai_pickRandomMatchingPanels(void) {
    PanelPickResult_ai_pickRandomMatchingPanels result;
    result = pick_random_matching_panels((s32)R0, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = result.object;
    R7 = (u32)(uintptr_t)result.ai_vars;
    RETURN_TO_CALLER();
}

/* ── ai_performPanelEffect ── */
SpawnChildResult_sub_80D5EB0 spawn_object_86(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                             BattleObject *parent, u32 damage);

/* The attack's 32-bit damage value: Damage is the low half, ExtraDamage the high half. */
static u32 attack_damage(AIAttackVars *attack_vars) {
    return attack_vars->Damage | (attack_vars->ExtraDamage << 16);
}

/* Run the attack's panel effect: spawn the child attack object aimed at the target panel,
 * using the init flag (as its element) and the difficulty tier from the AI's attack variables.
 * The panel coordinates and the extra spawn argument are passed through. */
SpawnChildResult_sub_80D5EB0 perform_panel_effect(u32 panel_x, u32 panel_y, u32 spawn_arg, BattleObject *parent,
                                                  AIAttackVars *attack_vars) {
    u8 init_flag = attack_vars->HitElementFlags;
    u8 difficulty_tier = attack_vars->AttackVariant;

    return spawn_object_86(panel_x, panel_y, init_flag, spawn_arg, difficulty_tier, parent, attack_damage(attack_vars));
}

/* ai_performPanelEffect(r0 = panel x, r1 = panel y, r3 = spawn argument, r5 = object, r7 = attack vars) -> r3 */
Next ai_performPanelEffect(void) {
    R3 = perform_panel_effect(R0, R1, R3, G(BattleObject, R5), G(AIAttackVars, R7)).r3;
    RETURN_TO_CALLER();
}

/* ── ai_attackQueueSpreadStrikes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackQueueSpreadStrikes(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct {
    u32 panelY;
    u32 initFlag;
    u32 extraArg;
    BattleObject *parent;
} call_ai_spawnSpreadStrikeObject_80D61A8_result;
struct sub_80D61A8_regs spawn_child_object_87(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                              BattleObject *parent, u32 damage, u32 extraVar);
/* generated wrapper: ai_spawnSpreadStrikeObject_80D61A8 calls its typed function spawn_child_object_87 directly (C values, no guest registers) */
static inline call_ai_spawnSpreadStrikeObject_80D61A8_result call_ai_spawnSpreadStrikeObject_80D61A8(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    struct sub_80D61A8_regs result = spawn_child_object_87(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_ai_spawnSpreadStrikeObject_80D61A8_result){result.r1, result.r2, result.r3,
                                                            G(BattleObject, ((u32)(uintptr_t)r5))};
}

#define SPREAD_STRIKE_COUNT 3

/* Queue successive strikes one panel farther opposite the parent's facing direction. */
u32 queue_spread_strikes(u32 extraArg, BattleObject *parent, AIAttackVars *attackVars) {
    u32 strike;

    for (strike = 1; strike <= SPREAD_STRIKE_COUNT; ++strike) {
        u32 direction = call_object_getFrontDirection_ai_attackQueueSpreadStrikes(parent);
        u32 panelX = parent->PanelX - direction * strike;
        u32 panelY = parent->PanelY;
        u32 initFlag = attackVars->HitElementFlags;
        u32 tierAndIndex = attackVars->AttackVariant | ((strike - 1) << 8);

        /* Damage and ExtraDamage form one packed damage word. */
        u32 damage;
        __builtin_memcpy(&damage, &attackVars->Damage, sizeof(damage));
        u32 duration = attackVars->AttackDuration;

        call_ai_spawnSpreadStrikeObject_80D61A8_result spawned = call_ai_spawnSpreadStrikeObject_80D61A8(
            panelX, panelY, initFlag, extraArg, tierAndIndex, parent, damage, duration);

        extraArg = spawned.extraArg;
        parent = (BattleObject *)(uintptr_t)spawned.parent;
    }

    return strike;
}

Next ai_attackQueueSpreadStrikes(void) {
    u32 savedTier = R4, savedDamage = R6, savedAttackVars = R7;
    u32 strike = queue_spread_strikes(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedTier;
    R6 = savedDamage;
    R7 = savedAttackVars;
    RETURN_TO_CALLER();
}

/* ── object_setupSelfDamageCollision ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);

enum {
    SELF_DAMAGE_FIRST_CLEARED_FLAG = 0x40,      /* object flag cleared before the object is marked as moving */
    SELF_DAMAGE_SECOND_CLEARED_FLAG_BIT = 0x16, /* object flag bit cleared after the object is marked as moving */
    SELF_DAMAGE_HIT_MODIFIER_BASE_object_setupSelfDamageCollision = 3,
    SELF_DAMAGE_SELF_TABLE_ARG_object_setupSelfDamageCollision = 0x35,
    SELF_DAMAGE_TARGET_TABLE_ARG_object_setupSelfDamageCollision = 2
};

/* object_setupSelfDamageCollision: clear and set the object's movement and collision
 * flags, reset the collision data, then copy the object's damage counter disabler
 * into the collision data.
 * Returns the address of the collision data. */
u32 setup_self_damage_collision(BattleObject *object) {
    clear_object_flags(SELF_DAMAGE_FIRST_CLEARED_FLAG, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    clear_object_flags(1u << SELF_DAMAGE_SECOND_CLEARED_FLAG_BIT, object);
    update_collision_data(object, SELF_DAMAGE_HIT_MODIFIER_BASE_object_setupSelfDamageCollision,
                          SELF_DAMAGE_SELF_TABLE_ARG_object_setupSelfDamageCollision,
                          SELF_DAMAGE_TARGET_TABLE_ARG_object_setupSelfDamageCollision);

    u32 counterDisabler = object->DamageAndStaminaDamageCounterDisabler;
    CollisionData *collisionData = object->CollisionDataPtr;

    /* Self damage takes the low halfword; the stamina counter takes its low byte. */
    collisionData->SelfDamage = counterDisabler;
    collisionData->StaminaDamageCounterDisabler = counterDisabler;
    return (uintptr_t)collisionData;
}

Next object_setupSelfDamageCollision(void) {
    setup_self_damage_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackPanelPair ── */
ChildAttackSpawnValues spawn_tier_scaled_attack(u32 panelX, u32 panelY, u32 pairSlot, u32 extraParam,
                                                BattleObject *parent, AIAttackVars *vars);

enum { ATTACK_PAIR_SIZE = 2, ATTACK_PAIR_COLUMN_SUM = 7, ATTACK_PAIR_DISTANCE = 3 };

/* Spawn two attacks behind the object, on the panels that the attack's pattern lists; they are mirrored for the right
 * side. Returns what the second spawn leaves. */
ChildAttackSpawnValues spawn_attack_panel_pair(BattleObject *object, AIAttackVars *attack) {
    ChildAttackSpawnValues last = {0, 0};
    for (u32 i = 0; i < ATTACK_PAIR_SIZE; i++) {
        const AttackPanelEntry *entry = &attack_panel_pairs[attack->AttackBoost2 * ATTACK_PAIR_SIZE + i];
        u32 column = object->Alliance != 0 ? ATTACK_PAIR_COLUMN_SUM - entry->column : entry->column;
        column -= front_direction_of(object).facing_multiplier * ATTACK_PAIR_DISTANCE;
        last = spawn_tier_scaled_attack(column, entry->row, i, entry->param, object, attack);
    }
    return last;
}

/* ai_spawnAttackPanelPair(r5 = battle object, r7 = attack vars) -> r1, r2 */
Next ai_spawnAttackPanelPair(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    ChildAttackSpawnValues last = spawn_attack_panel_pair(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = last.panel_x_or_flag_bit;
    R2 = last.panel_y_or_flags;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_spawnTierScaledAttack ── */
ChildAttackSpawnValues spawn_child_attack_at_panel_80D63FC(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                           u32 spawn_params, u32 damage, BattleObject *parent);

/* ai_spawnTierScaledAttack: 080F74A8-080F7500 THUMB.
 * Spawns a child attack at a panel. The packed spawn parameters and the table
 * entry both depend on the AI difficulty tier. The panel coordinates are passed
 * through to the spawner unchanged, and its results are returned. */
ChildAttackSpawnValues spawn_tier_scaled_attack(u32 panelX, u32 panelY, u32 pairSlot, u32 extraParam,
                                                BattleObject *parent, AIAttackVars *vars) {
    u32 tier = vars->AttackVariant;
    u32 element = vars->HitElementFlags;

    /* Spawn parameters: tier in bits 0-7, pair slot in bits 8-15, extra parameter from bit 16 up. */
    u32 spawnParams = tier | (pairSlot << 8) | (extraParam << 16);

    /* Table position in bytes: 4 per tier step, 16 per pair slot. The spawner also gets it as the spawn height. */
    u32 tableOffset = (tier << 2) + (pairSlot << 4);
    u32 damage = byte_80F74D0[tableOffset / sizeof(*byte_80F74D0)];

    return spawn_child_attack_at_panel_80D63FC(panelX, panelY, element, tableOffset, spawnParams, damage, parent);
}

Next ai_spawnTierScaledAttack(void) {
    ChildAttackSpawnValues out = spawn_tier_scaled_attack(R0, R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = out.panel_x_or_flag_bit;
    R2 = out.panel_y_or_flags;
    RETURN_TO_CALLER();
}

/* ── object_spawnType4Id0x64WithHighHalfParam_80F7500 ── */
u32 spawn_child_object_sub_80E7BD8(BattleObject *parent, u32 r1, u32 r2, u32 r3, u32 r4);

/* Spawns a type 4, id 0x64 child of `parent` with the low halfword of `param` moved into the upper
 * half of the spawner's last argument; the lower half and the third argument are zero.
 * Returns the spawner's result. */
u32 spawn_with_high_param(u32 param, u32 first_arg, u32 second_arg, BattleObject *parent) {
    u32 packed_param = param << 16;

    return spawn_child_object_sub_80E7BD8(parent, first_arg, second_arg, 0, packed_param);
}

/* object_spawnType4Id0x64WithHighHalfParam_80F7500(r0 = param, r1, r2, r5) -> r0, r5 */
Next object_spawnType4Id0x64WithHighHalfParam_80F7500(void) {
    u32 saved_r4 = R4; /* the spawner's register code can change these; our caller keeps them */
    u32 object = R5;
    R0 = spawn_with_high_param(R0, R1, R2, G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_deleteIfNotNull ── */
void delete_object(BattleObject *object);
/* generated wrapper: object_delete calls its typed function delete_object directly (C values, no guest registers) */
static inline u32 call_object_delete(BattleObject *object) {
    delete_object(object);
    return (u32)(uintptr_t)object;
}

/* Delete a battle object, unless the pointer is null.
 * Returns the object pointer unchanged when it is null; otherwise returns
 * the value that object_delete leaves in the result register. */
u32 delete_object_if_not_null(BattleObject *object) {
    if (object == 0) {
        return (uintptr_t)object;
    }
    return call_object_delete(object);
}

/* object_deleteIfNotNull(object pointer or 0) -> result register */
Next object_deleteIfNotNull(void) {
    R0 = delete_object_if_not_null(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battle_spawnBlockerIfPanelAheadSolid ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_battle_spawnBlockerIfPanelAheadSolid(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

u32 object_panelSolidBits(u32 object, u32 position);
/* generated wrapper: object_isPanelSolid calls its typed function object_panelSolidBits directly (C values, no guest registers) */
static inline u32 call_object_isPanelSolid(u32 object, u32 position) {
    return object_panelSolidBits(object, position);
}

typedef struct {
    u32 panel_y, element, spawn_params, region_object;
    bool c, v;
} call_object_spawnCollisionRegion_result_battle_spawnBlockerIfPanelAheadSolid;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnBlockerIfPanelAheadSolid
call_object_spawnCollisionRegion_battle_spawnBlockerIfPanelAheadSolid(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                      BattleObject *r5, u32 r6, u32 r7,
                                                                      CollisionRegionResult *region) {
    *region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnBlockerIfPanelAheadSolid){
        region->panel_x,     region->panel_y,
        region->element,     (u32)(uintptr_t)region->template_object,
        region->flag_b != 0, false};
}

/* Collision region settings for a movement blocker. */
#define BLOCKER_REGION_PARAMS 0x4050601u
#define BLOCKER_REGION_KIND   3u

/* Block the panel directly ahead of the object if it is solid. */
BlockerResult spawnBlockerIfPanelAheadSolid(BattleObject *object, u32 saved_params, u32 saved_damage, u32 saved_colors,
                                            CollisionRegionResult *region) {
    u32 direction = call_object_getEnemyDirection_battle_spawnBlockerIfPanelAheadSolid(object);
    u32 target_x = direction + object->PanelX;
    u32 panel_y = object->PanelY;

    if (call_object_isPanelSolid(target_x, panel_y) != 0) {
        panel_y = call_object_spawnCollisionRegion_battle_spawnBlockerIfPanelAheadSolid(
                      target_x, panel_y, 0, 0, BLOCKER_REGION_PARAMS, object,
                      object->DamageAndStaminaDamageCounterDisabler, BLOCKER_REGION_KIND, region)
                      .panel_y;
    }

    return (BlockerResult){panel_y, saved_params, saved_damage, saved_colors};
}

Next battle_spawnBlockerIfPanelAheadSolid(void) {
    CollisionRegionResult region = REGION_NOT_SPAWNED;
    BlockerResult res = spawnBlockerIfPanelAheadSolid(G(BattleObject, R5), R4, R6, R7, &region);
    R2 = (R2 & ~region.done_mask) | region.panel_y, R3 = (R3 & ~region.done_mask) | region.element;
    R1 = res.r1;
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}
