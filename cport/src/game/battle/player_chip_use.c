/*
 * battle/player_chip_use.c
 * Uses the chip in hand, draws the next one, and holds the chip and form lookups of the player.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── playerAI_tryExecuteAttackChip_800FB54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_playerAI_tryExecuteAttackChip_800FB54(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct {
    u32 r0, r3;
} call_GetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result call_GetAIData_Unk_44_Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result){R0, R3};
}

typedef struct {
    u32 r0, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
} call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54;
/* register form: generated wrapper: getBattleObjectStateInfo_800EDD0 has no typed C interface yet */
static inline call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54
call_getBattleObjectStateInfo_800EDD0_playerAI_tryExecuteAttackChip_800FB54(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getBattleObjectStateInfo_800EDD0);
    return (call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54){
        R0, R3, R4, G(BattleObject, R5), R6, R7};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54_result *
call_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54(u32 which_chip) {
    return G(Rec_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54_result,
             chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct {
    u32 r0, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_dispatchBPwrAtkHandler_result;
/* register form: generated wrapper: battle_dispatchBPwrAtkHandler has no typed C interface yet */
static inline call_battle_dispatchBPwrAtkHandler_result call_battle_dispatchBPwrAtkHandler(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_dispatchBPwrAtkHandler);
    return (call_battle_dispatchBPwrAtkHandler_result){R0, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: object_setAttack2 has no typed C interface yet */
static inline void call_object_setAttack2_playerAI_tryExecuteAttackChip_800FB54(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack2);
}

typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerAI_tryExecuteAttackChip_800FB54;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerAI_tryExecuteAttackChip_800FB54
call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerAI_tryExecuteAttackChip_800FB54(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerAI_tryExecuteAttackChip_800FB54){R0, R6};
}

typedef struct {
    u32 r0, r4, r5, r6;
} call_battle_beastPwrAtkHitEnemies_result;
/* register form: generated wrapper: battle_beastPwrAtkHitEnemies has no typed C interface yet */
static inline call_battle_beastPwrAtkHitEnemies_result call_battle_beastPwrAtkHitEnemies(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_beastPwrAtkHitEnemies);
    return (call_battle_beastPwrAtkHitEnemies_result){R0, R4, R5, R6};
}

typedef struct {
    u32 r0, r3, r5, r6, r10;
} call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54;
/* register form: generated wrapper: useChipRelated_80127C0 has no typed C interface yet */
static inline call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54
call_useChipRelated_80127C0_playerAI_tryExecuteAttackChip_800FB54(u32 r0, u32 r4, BattleObject *r5, u32 r7, u32 r8,
                                                                  u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(useChipRelated_80127C0);
    return (call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54){R0, R3, R5, R6, R10};
}

/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline void call_ClearAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
}

/* Values the adapter writes back. r4 and r7 are restored from the caller's values, because the
 * original pops them from the stack on every path. */

/* Navi stat byte (offset 0x2C) of a battle object. */
static u32 navi_stat_of(BattleObject *obj) {
    return call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerAI_tryExecuteAttackChip_800FB54(0x2C, obj).r0;
}

/* Attack IDs that skip the power-attack dispatcher and run the chip routine with r0 = 1. */
static bool attack_id_routes_to_chip(u32 attack_id) {
    return attack_id == 0x0D || attack_id == 0x1F || attack_id == 0x20 || attack_id == 0x29 || attack_id == 0x2D ||
           attack_id == 0x05;
}

/* Runs the selected chip, or a power attack, while A is pressed or held. */
AttackChipResult try_execute_attack_chip(BattleObject *battle_obj, u32 caller_r2, u32 caller_r4, u32 caller_r7,
                                         u32 caller_r8, u32 caller_r9, u32 caller_r11, u32 caller_r12) {
    AttackChipResult out;
    BattleObject *obj = battle_obj;
    AIAttackVars *attack_vars = G(AIAttackVars, (uintptr_t)obj->AIDataPtr + oAIData_AttackVars);
    u32 input_bits;
    u32 chip_arg = 0; /* r0 handed to the chip routine */
    bool run_chip_routine = true;

    /* Defaults for the early outs; the normal exit overwrites them. */
    out.chip_id = 0xFFFF;
    out.damage = 0x1000;
    out.attack_boost = caller_r2;
    out.restored_r4 = caller_r4;
    out.restored_r7 = caller_r7;

    /* Flag 0x1000 set: nothing to do. */
    if (call_object_getFlag_playerAI_tryExecuteAttackChip_800FB54((u32)(uintptr_t)obj) & 0x1000) {
        return out;
    }

    /* 0x4 and 0x8 are set while A is pressed or held; 0x1000 is the gate checked above. */
    input_bits = call_GetAIData_Unk_44_Flag((u32)(uintptr_t)obj).r0 & 0x1000C;
    if (input_bits == 0) {
        out.damage = 0x1000C;
        return out;
    }

    if (input_bits & 0x8) {
        /* A is pressed: choose the attack from the object's state and the selected chip. */
        call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54 state =
            call_getBattleObjectStateInfo_800EDD0_playerAI_tryExecuteAttackChip_800FB54((u32)(uintptr_t)obj, 8);
        u32 chip_kind;
        u32 ai_data;
        u32 attack_id;

        input_bits = state.r4;
        obj = state.r5;
        chip_kind = call_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54(state.r0)->unk_06;

        ai_data = (uintptr_t)obj->AIDataPtr;
        if (chip_kind == 0xA) {
            /* Beast-out chip: clear its stored chip ID and use the beast-out power attack. */
            ST16(ai_data + 0xA0 + oAIAttackVars_ChipID, 0);
            chip_arg = 0;
            attack_id = G(AIData, ai_data)->BeastOutAPwrAtk;
        } else {
            chip_arg = chip_kind;
            attack_id = G(AIData, ai_data)->APwrAtk;
        }

        if (attack_id == 0x18) {
            /* Beast power attack: its results feed the chip routine. */
            call_battle_beastPwrAtkHitEnemies_result beast =
                call_battle_beastPwrAtkHitEnemies(input_bits, (u32)(uintptr_t)obj, (u32)(uintptr_t)attack_vars);
            chip_arg = beast.r0;
            input_bits = beast.r4;
            obj = G(BattleObject, beast.r5);
        } else if (attack_id == 0xFF) {
            /* No attack: run the chip routine with the current chip_arg. */
        } else if (attack_id_routes_to_chip(attack_id)) {
            chip_arg = 1;
        } else {
            /* Power attack: dispatch it, set the attack state, and skip the chip routine. */
            call_battle_dispatchBPwrAtkHandler_result dispatch;
            u32 dispatch_result;

            attack_vars->ChargeReadyFlag = 0;
            dispatch = call_battle_dispatchBPwrAtkHandler(attack_id, (u32)(uintptr_t)obj);
            obj = G(BattleObject, dispatch.r5);
            dispatch_result = dispatch.r0;
            call_object_setAttack2_playerAI_tryExecuteAttackChip_800FB54(dispatch_result, (u32)(uintptr_t)obj);

            /* 0x52 always counts; 0x41 counts only when the navi stat is 0x0F. */
            if (dispatch_result == 0x52 || (dispatch_result == 0x41 && navi_stat_of(obj) == 0xF)) {
                attack_vars->PwrAtkState = 1;
            }
            run_chip_routine = false;
        }
    }

    if (run_chip_routine) {
        call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54 chip =
            call_useChipRelated_80127C0_playerAI_tryExecuteAttackChip_800FB54(
                chip_arg, input_bits, obj, (u32)(uintptr_t)attack_vars, caller_r8, caller_r9, caller_r11, caller_r12);
        bool set_pwr_state;

        obj = G(BattleObject, chip.r5);
        call_object_setAttack2_playerAI_tryExecuteAttackChip_800FB54(chip.r0, (u32)(uintptr_t)obj);

        /* Set the power state when invincible, or when the navi stat is in [0x0B, 0x18]. */
        set_pwr_state = attack_vars->IsInvincible != 0;
        if (!set_pwr_state) {
            s32 navi_stat = navi_stat_of(obj);
            set_pwr_state = navi_stat >= 0xB && navi_stat <= 0x18;
        }
        if (set_pwr_state) {
            Rec_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54_result *chip_info =
                call_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54(attack_vars->ChipID);
            attack_vars->PwrAtkState = chip_info->unk_0F;
        }
    }

    /* Common exit: clear the flag bits and report the chosen attack's values. */
    call_ClearAIData_Unk_44_Flag(0x1000C, (u32)(uintptr_t)obj);
    out.chip_id = attack_vars->ChipID;
    out.damage = attack_vars->Damage;
    out.attack_boost = attack_vars->AttackBoost;
    return out;
}

/* playerAI_tryExecuteAttackChip_800FB54: 0800FB54-0800FC30 THUMB */
Next playerAI_tryExecuteAttackChip_800FB54(void) {
    AttackChipResult res = try_execute_attack_chip(G(BattleObject, R5), R2, R4, R7, R8, R9, R11, R12);
    R0 = res.chip_id;
    R4 = res.restored_r4;
    R7 = res.restored_r7;
    RETURN_TO_CALLER();
}

/* ── ai_tryUseChipAttack ── */
BattleObjectStateInfo battle_object_state_info(BattleObject *object, u32 style_arg, u32 unchanged_chip_word);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
u32 use_chip_related(u32 chipArg, u32 chipWord, BattleObject *battleIn, AIAttackVars *attackVars);
void start_attack2(u32 action, BattleObject *object);

enum {
    NO_ATTACK_CHIP = 0xFFFF,
    ATTACK_CHIP_52 = 0x52, /* these two cannot follow another attack */
    ATTACK_CHIP_53 = 0x53,
    CHIP_CANNOT_FOLLOW = 1 /* bit of byte 9 of the chip's record */
};

/* Use the current chip of the object right after another attack, if the chip allows it. Returns its number, or
 * NO_ATTACK_CHIP. */
u32 try_use_chip_attack(BattleObject *object) {
    BattleObjectStateInfo hand = battle_object_state_info(object, 0, 0);
    if (hand.chip_id == NO_ATTACK_CHIP || hand.chip_id == ATTACK_CHIP_52 || hand.chip_id == ATTACK_CHIP_53) {
        return NO_ATTACK_CHIP;
    }
    const ChipRecord *chip = chip_data_ptr_getChip8021DA8(hand.chip_id).addr;
    if (chip->Flags & CHIP_CANNOT_FOLLOW) {
        return NO_ATTACK_CHIP;
    }
    AIAttackVars *attack_vars = &((AIDataBlocks *)object->AIDataPtr)->AttackVars;
    start_attack2(use_chip_related(0, hand.chip_word, object, attack_vars), object);
    attack_vars->PwrAtkState = 1;
    return attack_vars->ChipID;
}

Next ai_tryUseChipAttack(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = try_use_chip_attack(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawCardToHand_800FC7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);

/* battle_drawCardToHand_800FC7C: 0800FC7C-0800FC9E THUMB, bn6f asm00_2.s:2352
 * Draws the next card into the object's alliance's battle hand, if the hand
 * has room and the next slot is not empty. */

enum { BATTLE_HAND_CAPACITY = 5, BATTLE_HAND_EMPTY_SLOT = 0xFFFF };

CardDrawResult draw_card_to_hand(BattleObject *object, u32 empty_marker) {
    CardDrawResult result;
    struct BattleHandAddr found = get_battle_hand_addr_getBattleHandAddr_8010018(object->Alliance);
    BattleHandRecord_battle_drawCardToHand_800FC7C *hand =
        (BattleHandRecord_battle_drawCardToHand_800FC7C *)found.entry_address;
    u32 count = hand->Count;

    result.hand = hand;

    /* Full hand: nothing is drawn. */
    if (count >= BATTLE_HAND_CAPACITY) {
        result.empty_marker = empty_marker;
        result.compare_left = count;
        result.compare_right = BATTLE_HAND_CAPACITY;
        return result;
    }

    u32 card = hand->Slots[count];
    result.empty_marker = BATTLE_HAND_EMPTY_SLOT;

    /* Empty slot: nothing to draw. */
    if (card == BATTLE_HAND_EMPTY_SLOT) {
        result.compare_left = card;
        result.compare_right = BATTLE_HAND_EMPTY_SLOT;
        return result;
    }

    /* Draw: one more card in the hand. */
    hand->Count = count + 1;
    result.compare_left = count;
    result.compare_right = BATTLE_HAND_CAPACITY;
    return result;
}

/* Thin adapter. */
Next battle_drawCardToHand_800FC7C(void) {
    CardDrawResult result = draw_card_to_hand(G(BattleObject, R5), R2);
    R2 = result.empty_marker;
    R3 = (u32)(uintptr_t)result.hand;
    SET_FLAGS_CMP(result.compare_left, result.compare_right);
    RETURN_TO_CALLER();
}

/* ── chip_class_lookup_800FC9E ── */
enum { CHIP_CLASS_TABLE_FLAG = 8 };

static const u8 *const chip_code_table = (const u8 *)(uintptr_t)A_byte_800FCBC;
static const u8 *const chip_class_table = (const u8 *)(uintptr_t)A_byte_800FCD5;

/* Class zero uses the chip code. Other classes index the second ROM table
 * directly, with no bounds check on reads beyond the table. */
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out) {
    if (class == 0) {
        *flag_out = 0;
        return chip_code_table[code];
    } else {
        *flag_out = CHIP_CLASS_TABLE_FLAG;
        return chip_class_table[class];
    }
}

/* chip_class_lookup_800FC9E(r0 = class, r1 = code) -> r1 = table flag, r2 = class byte */
Next chip_class_lookup_800FC9E(void) {
    u32 flag;
    R2 = chip_class_lookup(R0, R1, &flag);
    R1 = flag;
    RETURN_TO_CALLER();
}

/* ── battle_getChipClassFromBattleObject ── */
/*
 * battle_getChipClassFromBattleObject: Reads two stats bytes from a battle object and returns the chip's class
 * via the two-table chip class lookup.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800FCE4-0800FCFC THUMB, bn6f asm00_2.s:2450). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_getChipClassFromBattleObject_typed) */
static Next L_battle_getChipClassFromBattleObject(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800FCE4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800FCE6: mov r1, #0x2c */
    r1 = 0x2C;
    /* 0800FCE8: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        LR = (u32)0x800FCEC | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x800FCEC);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FCEC);
    }
    /* 0800FCEC: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0800FCEE: mov r1, #0x29 */
    r1 = 0x29;
    /* 0800FCF0: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        LR = (u32)0x800FCF4 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x800FCF4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FCF4);
    }
    /* 0800FCF4: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 0800FCF6: bl chip_class_lookup_800FC9E */
    {
        R1 = r1;
        LR = (u32)0x800FCFA | 1u;
        CALL_LEAF(chip_class_lookup_800FC9E, 0x800FCFA);
        lr = LR;
        RET_ASSERT(0x800FCFA);
    }
    /* 0800FCFA: pop {pc} */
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_getChipClassFromBattleObject_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_getChipClassFromBattleObject);
    LR = return_address;
}

/*
 * battle_getChipClassFromBattleObject(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_getChipClassFromBattleObject(void) {
    battle_getChipClassFromBattleObject_typed(R5);
    return DONE;
}

/* ── battle_mulTableLookup ── */

/* Look up a base value by index and scale it by the multiplier for the
 * battle object's Param1. Also hands back Param1, which callers read. */
MulTableResult mul_table_lookup(u32 index, BattleObject *object) {
    MulTableResult result;
    u32 base = byte_80212BB[index];

    result.param1 = object->Param1;
    result.product = base * byte_800FD5C[result.param1];
    return result;
}

/* battle_mulTableLookup(r0 = table index, r5 = battle object) -> r0 = product, r2 = Param1 */
Next battle_mulTableLookup(void) {
    MulTableResult result = mul_table_lookup(R0, G(BattleObject, R5));
    R0 = result.product;
    R2 = result.param1;
    RETURN_TO_CALLER();
}

/* ── battle_aiActorKind_getBeastOutCostBase_800FD0A ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
BattleEmotion forward_battle_emotion(u32 alliance);
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);

/* battle_aiActorKind_getBeastOutCostBase_800FD0A: 0800FD0A-0800FD44 THUMB, bn6f asm00_2.s:2437 Returns
 * the beast-out cost base for a battle object: 4 if the emotion check reports beast-out, else 1 for a
 * flagged actor of type 2, else a per-version table value. The result is scaled by a per-navi stat
 * byte. */

enum {
    BEAST_OUT_STAT_INDEX = 0x29, /* stat byte queried for the navi */
    EMOTION_BEAST_OUT = 2,       /* emotion result that forces the base cost */
    BEAST_OUT_BASE_COST = 4,     /* base cost while the emotion is beast-out */
    ACTOR_TYPE_FLAG_CHECKED = 2, /* actor type whose AI data flag is consulted */
    AI_UNK48_FLAG_BIT = 0x200    /* flag bit in the AI data unk 0x48 word */
};

BeastOutCost beast_out_cost_base(BattleObject *battleObj) {
    AIData *aiData = battleObj->AIDataPtr;

    u32 statValue = get_alliance_navi_stats_byte(battleObj, BEAST_OUT_STAT_INDEX);
    u32 costScale = byte_80212BB[statValue];

    BattleEmotion emotion = forward_battle_emotion(battleObj->Alliance);

    u32 baseCost;
    u32 costSource; /* handed back with the cost: what the deciding path last looked up */

    if (emotion.emotion == EMOTION_BEAST_OUT) {
        baseCost = BEAST_OUT_BASE_COST;
        costSource = emotion.transformation;
    } else if (aiData->ActorType == ACTOR_TYPE_FLAG_CHECKED &&
               (read_ai_data_flags_GetAIDataUnk0x48Flag(battleObj).flags & AI_UNK48_FLAG_BIT) != 0) {
        baseCost = 1;
        costSource = AI_UNK48_FLAG_BIT;
    } else {
        baseCost = byte_800FD5C[aiData->Version_16];
        costSource = A_byte_800FD5C;
    }

    return (BeastOutCost){.cost = baseCost * costScale, costSource};
}

Next battle_aiActorKind_getBeastOutCostBase_800FD0A(void) {
    BeastOutCost res = beast_out_cost_base(G(BattleObject, R5));
    R0 = res.cost;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── battle_getNaviStat29TableValue_800FD44 ── */
/*
 * battle_getNaviStat29TableValue_800FD44: Proposed name: battle_getSideMappedNaviStat_800FD44. Reads a NaviStats byte for the battle
 * object's own side and maps it through a small lookup table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800FD44-0800FD64 THUMB, bn6f asm00_2.s:2517). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800FD44_typed) */
static Next L_battle_getNaviStat29TableValue_800FD44(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800FD44: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800FD46: mov r1, #0x29 */
    r1 = 0x29;
    /* 0800FD48: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        LR = (u32)0x800FD4C | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x800FD4C);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FD4C);
    }
    /* 0800FD4C: ldr r1, off_800FEE8 // =byte_80212BB */
    r1 = A_byte_80212BB;
    /* 0800FD4E: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 0800FD50: mov r1, #1 */
    r1 = 1;
    /* 0800FD52: mul r0, r1 */
    r0 = r0 * r1;
    /* 0800FD54: pop {pc} */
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_800FD44_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_getNaviStat29TableValue_800FD44);
    LR = return_address;
}

/*
 * battle_getNaviStat29TableValue_800FD44(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getNaviStat29TableValue_800FD44(void) {
    sub_800FD44_typed(R5);
    return DONE;
}

/* ── battle_getSignedPairByNaviStat29_800FD64 ── */
/*
 * battle_getSignedPairByNaviStat29_800FD64: Proposed name: battle_loadSideSignedOffsetPair_800FD64. Looks up a pair of signed offset values
 * from a table, indexed by a NaviStats value for the side in the current battle state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800FD64-0800FDA0 THUMB, bn6f asm00_2.s:2538). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800FD64_typed) */
static Next L_battle_getSignedPairByNaviStat29_800FD64(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r10 = R10, lr = LR;
    /* 0800FD64: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800FD66: mov r0, r10 */
    r0 = r10;
    /* 0800FD68: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800FD6A: ldrb r0, [r0,#0xd] */
    r0 = LD8(r0 + 0xD);
    /* 0800FD6C: mov r1, #0x29 */
    r1 = 0x29;
    /* 0800FD6E: bl GetBattleNaviStatsByte */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R10) LR = (u32)0x800FD72 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte, 0x800FD72);
        SYNC_CHECK(0x800FD72, R2, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FD72);
    }
    /* 0800FD72: add r0, r0, r0 */
    r0 = r0 + r0;
    /* 0800FD74: ldr r2, off_800FD84 // =byte_800FD88 */
    r2 = A_byte_800FD88;
    /* 0800FD76: add r2, r2, r0 */
    r2 = r2 + r0;
    /* 0800FD78: mov r0, #0 */
    r0 = 0;
    /* 0800FD7A: ldrsb r0, [r2,r0] */
    r0 = LDS8(r2 + r0);
    /* 0800FD7C: mov r1, #1 */
    r1 = 1;
    /* 0800FD7E: ldrsb r1, [r2,r1] */
    r1 = LDS8(r2 + r1);
    /* 0800FD80: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_800FD64_typed(void) {
    u32 return_address = LR;
    run(L_battle_getSignedPairByNaviStat29_800FD64);
    LR = return_address;
}

/*
 * battle_getSignedPairByNaviStat29_800FD64() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getSignedPairByNaviStat29_800FD64(void) {
    sub_800FD64_typed();
    return DONE;
}

/* ── dead_800FDA0 ── */
/*
 * dead_800FDA0: Finds the player actor and, if one exists, sets flag bit 4 in that actor's AI data.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800FDA0-0800FDB6
 * THUMB, bn6f asm00_2.s:2566). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_800FDA0_typed) */
static Next L_dead_800FDA0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800FDA0: push {r5, lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 0800FDA2: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 0800FDA4: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        SYNC_SNAP(R5) LR = (u32)0x800FDA8 | 1u;
        CALL_LEAF(battle_findPlayer, 0x800FDA8);
        SYNC_CHECK(0x800FDA8, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FDA8);
    }
    /* 0800FDA8: add r5, r0, #0 */
    r5 = ADDS(r0, 0);
    nz = r5;
    /* 0800FDAA: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 0800FDAC: beq loc_800FDB4 */
    if (COND_EQ) {
        goto L_0800FDB4;
    }
    /* 0800FDAE: mov r0, #4 */
    r0 = 4;
    /* 0800FDB0: bl SetAIData_Unk_44_Flag */
    {
        R0 = r0;
        R5 = r5;
        LR = (u32)0x800FDB4 | 1u;
        CALL_LEAF(SetAIData_Unk_44_Flag, 0x800FDB4);
        lr = LR;
        RET_ASSERT(0x800FDB4);
    }
L_0800FDB4:;
    /* 0800FDB4: pop {r5, pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void dead_800FDA0_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_dead_800FDA0);
    LR = return_address;
}

/*
 * dead_800FDA0(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_800FDA0(void) {
    dead_800FDA0_typed(R0, R1);
    return DONE;
}

/* ── object_setDefaultCounterTime ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

/* Sets the object's counter timer to the default time. The previous collision data address is
 * handed on so that it can be reported back when the callee does not replace it. */
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address) {
    return set_counter_time(DEFAULT_COUNTER_TIME_FRAMES, object, previous_collision_address);
}

/* object_setDefaultCounterTime: sets an object's counter to the default time, for callers that
 * have no previous collision data address to hand on. */
DefaultCounterResult set_object_default_counter_time(BattleObject *object) {
    CounterResult set = reset_counter_time(object, 0);
    return (DefaultCounterResult){DEFAULT_COUNTER_TIME_FRAMES, set.actor_type_or_mask, (uintptr_t)set.ai_data,
                                  set.collision_address};
}

/* object_setDefaultCounterTime(r5 = object, r3 = previous collision data address)
 * -> r0 = counter time, r1..r3 as left by object_setCounterTime */
Next object_setDefaultCounterTime(void) {
    CounterResult set = reset_counter_time(G(BattleObject, R5), R3);
    R0 = DEFAULT_COUNTER_TIME_FRAMES;
    R1 = set.actor_type_or_mask;
    R2 = (uintptr_t)set.ai_data;
    R3 = set.collision_address;
    RETURN_TO_CALLER();
}

/* ── setChipsForPlayerObjects_800FDC0 ── */
void set_chips_for_player_object(BattleObject *object);

enum {
    ALIVE_PLAYER_ACTOR_SLOTS = 8,
    ACTOR_TYPE_WITH_CHIPS = 2,
};

/* Set up the chips of every alive player actor whose AI data marks it as actor type 2. */
static void set_chips_for_player_objects(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    /* The slots are object pointers, one word each, starting at AlivePlayerActors. */
    BattleObject **actors = (BattleObject **)battle_state->AlivePlayerActors;

    for (s32 i = 0; i < ALIVE_PLAYER_ACTOR_SLOTS; i++) {
        BattleObject *object = actors[i];
        if (object == NULL) {
            continue;
        }

        AIData *ai_data = object->AIDataPtr;
        if (ai_data == NULL) {
            continue;
        }

        if (ai_data->ActorType == ACTOR_TYPE_WITH_CHIPS) {
            set_chips_for_player_object(object);
        }
    }
}

/* setChipsForPlayerObjects_800FDC0(r10 = toolkit); r4, r5, r6 are preserved */
Next setChipsForPlayerObjects_800FDC0(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    set_chips_for_player_objects();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── setChipsForPlayerObject_800FDEA ── */
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);

enum { CHIP_LIST_END = 0xFFFF };

/* One battle hand slot, layout as this function uses it: the position of the
 * first remaining chip, then the chip IDs ending in CHIP_LIST_END. */
typedef struct {
    u8 FirstIndex;
    u8 pad_01[1];
    u16 Chips[];
} BattleHandSlot;

/* Record the remaining chip count and first chip in the player's hand. */
void set_chips_for_player_object(BattleObject *object) {
    BattleHandSlot *handAddress =
        ((BattleHandSlot *)get_battle_hand_addr_getBattleHandAddr_8010018(object->Alliance).entry_address);

    /* The hand lookup returns its address only as a number. */
    const BattleHandSlot *hand = handAddress;
    const u16 *remaining = &hand->Chips[hand->FirstIndex];
    u16 firstChip = remaining[0];

    u32 chipCount = 0;
    while (remaining[chipCount] != CHIP_LIST_END) {
        chipCount++;
    }

    object->ChipsHeld = chipCount;
    object->Chip = firstChip;
}

Next setChipsForPlayerObject_800FDEA(void) {
    set_chips_for_player_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetVersionedTableEntry_800FE12 ── */
/* Versioned AI table lookup.
 * Reads the AI data block from the battle object. Version 4 uses the
 * difficulty tier to scale the table's entry 4. Other versions index the
 * table by the version itself. */

enum {
    AI_VERSION_TIER_SCALED = 4, /* AI version whose value grows with the difficulty tier */
    TIER_SCALED_ENTRY = 4       /* table entry that the tier multiplies */
};

TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 version = ai_data->Version_16;
    const u16 *entries = table;
    u32 value;
    u32 lookup_key; /* byte offset of the entry, or the difficulty tier that scaled it */

    if (version != AI_VERSION_TIER_SCALED) {
        value = entries[version];
        lookup_key = version * sizeof(u16);
    } else {
        u32 tier = ai_data->AiDifficultyTier;
        value = entries[TIER_SCALED_ENTRY] * tier;
        lookup_key = tier;
    }

    /* the value, the AI data block's address, then the lookup key */
    return (TableEntryResult){value, (uintptr_t)ai_data, lookup_key};
}

Next battle_aiGetVersionedTableEntry_800FE12(void) {
    TableEntryResult res = lookup_versioned_table_entry(G(u16, R0), G(BattleObject, R5));
    R0 = res.table_entry;
    R1 = res.ai_data_address;
    RETURN_TO_CALLER();
}

/* ── ai_getTableByteByDifficultyTier_800FE28 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);

/* The table byte for the tier, plus everything the tier lookup reported. */

/* Picks the entry of a per-tier byte table that matches the enemy AI's difficulty tier. */
AiTierByte look_up_ai_tier_byte(const u8 *valuesByTier, BattleObject *enemy, u32 incomingDifficulty) {
    AiTierByte result;
    result.lookup = get_ai_difficulty_tier(enemy, incomingDifficulty);
    result.value = valuesByTier[result.lookup.tier];
    return result;
}

/* The same lookup for callers that only want the byte; the lookup's difficulty value is not used. */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source) {
    /* the callers hand over the enemy object as its address */
    return look_up_ai_tier_byte(valuesByTier, tier_source, 0).value;
}

/* ai_getTableByteByDifficultyTier_800FE28(r0 = per-tier byte table, r5 = enemy object) -> r0 = table
 * byte, r1 = table. */
Next ai_getTableByteByDifficultyTier_800FE28(void) {
    u32 table = R0;
    AiTierByte result = look_up_ai_tier_byte(G(u8, table), G(BattleObject, R5), R2);
    R0 = result.value;
    R1 = table;
    RETURN_TO_CALLER();
}

/* ── battle_getAiDifficultyTier_800FE36 ── */
/* Keep the final comparison operands so the adapter can restore the flags. */

#define AI_DATA_VERSION_REQUIRED 4
#define AI_TIER_LOW_MAX          3
#define AI_TIER_MID_MAX          6
#define AI_TIER_HIGH             2

/* Only version 4 uses difficulty tiers. Other versions return the version
 * byte and leave the incoming difficulty value unchanged. */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty) {
    AiTierResult res;
    AIData *aiData = battleObject->AIDataPtr;
    u32 version = aiData->Version_16;

    res.aiData = aiData;

    if (version != AI_DATA_VERSION_REQUIRED) {
        res.tier = version;
        res.difficulty = incomingDifficulty;
        res.flagLhs = version;
        res.flagRhs = AI_DATA_VERSION_REQUIRED;
        return res;
    }

    u32 difficulty = aiData->AiDifficultyTier;
    res.difficulty = difficulty;
    res.flagLhs = difficulty;

    if (difficulty <= AI_TIER_LOW_MAX) {
        res.tier = 0;
        res.flagRhs = AI_TIER_LOW_MAX;
    } else {
        res.flagRhs = AI_TIER_MID_MAX;
        res.tier = difficulty <= AI_TIER_MID_MAX ? 1 : AI_TIER_HIGH;
    }

    return res;
}

/* battle_getAiDifficultyTier_800FE36(r5 = battle object, lr) -> r0, r1, r2 */
Next battle_getAiDifficultyTier_800FE36(void) {
    AiTierResult res = get_ai_difficulty_tier(G(BattleObject, R5), R2);
    R0 = res.tier;
    R1 = (uintptr_t)res.aiData;
    R2 = res.difficulty;
    RETURN_TO_CALLER();
}

/* ── countActiveNaviBonuses_800FE52 ── */
/* NaviStats offsets checked for a bonus, numbered in the order they are checked. */
enum {
    NAVI_BONUS_1_STAT = 0x31, /* counts only when equal to 1 */
    NAVI_BONUS_2_STAT = 0x13,
    NAVI_BONUS_3_STAT = 0x14,
    NAVI_BONUS_4_STAT = 0x16,
    NAVI_BONUS_5_STAT = 0x54, /* halfword stat */
    NAVI_BONUS_6_STAT = 0x24,
    NAVI_BONUS_7_STAT = 0x18,
    NAVI_BONUS_8_STAT = 0x19,
    NAVI_BONUS_9_STAT = 0x1A,
    NAVI_BONUS_10_STAT = 0x63
};

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
/* generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function get_alliance_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_battle_navi_stats_byte(BattleObject *r5_arg, u32 offset) {
    return get_alliance_navi_stats_byte(r5_arg, offset);
}

u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);
/* generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject calls its typed function navi_stats_hword_for_object directly (C values, no guest registers) */
static inline u32 call_battle_navi_stats_hword(BattleObject *r5_arg, u32 offset) {
    return navi_stats_hword_for_object(r5_arg, offset);
}

/* Counts how many Navi bonus stats are active for the battle object's alliance.
 * The first stat counts only when equal to 1; the rest count when non-zero. */
u32 count_active_navi_bonuses(BattleObject *battle_object) {
    u32 count = 0;

    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_1_STAT) == 1) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_2_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_3_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_4_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_hword(battle_object, NAVI_BONUS_5_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_6_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_7_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_8_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_9_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_10_STAT) != 0) {
        count++;
    }

    return count;
}

Next countActiveNaviBonuses_800FE52(void) {
    R0 = count_active_navi_bonuses(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initAIData_800FEEC ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battleObject_initAIData_800FEEC(void) {
    return get_battle_mode();
}

void set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(u32 new_pwr, AIData *ai);
/* generated wrapper: ai_setBeastOutPwrAtk_800FFAA calls its typed function set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA directly (C values, no guest registers) */
static inline void call_ai_setBeastOutPwrAtk_800FFAA(u32 new_pwr, AIData *ai) {
    set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(new_pwr, ai);
}

enum {
    /* NaviStats byte offsets */
    NAVI_STAT_TABLE_SELECT = 0x2C, /* non-zero: AI data comes from that table row */
    NAVI_STAT_BONUS_MODE = 0x44,   /* navi bonus index, read only in the bonus battle mode */
    NAVI_STAT_B_BUTTON = 0x04,
    NAVI_STAT_BEAST_ARG = 0x05, /* held power-attack id */
    NAVI_STAT_A_POWER_ATTACK = 0x39,
    NAVI_STAT_B_LEFT_ABILITY = 0x07,

    BATTLE_MODE_BONUS = 9,
    AI_UNSET = 0xFF
};

/* Fill the AI data from the live navi stats of the object's side. */
static void ai_init_from_navi_stats(BattleObject *battleObject, AIData *aiData) {
    u8 naviBonusIndex = AI_UNSET;
    if (call_GetBattleMode_battleObject_initAIData_800FEEC() == BATTLE_MODE_BONUS) {
        naviBonusIndex = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_BONUS_MODE);
    }
    aiData->NaviBonusIndex = naviBonusIndex;

    aiData->BButton = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_B_BUTTON);

    call_ai_setBeastOutPwrAtk_800FFAA(get_alliance_navi_stats_byte(battleObject, NAVI_STAT_BEAST_ARG), aiData);

    aiData->APwrAtk = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_A_POWER_ATTACK);
    aiData->BLeftAbility = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_B_LEFT_ABILITY);
    aiData->BeastOutAPwrAtk = AI_UNSET;
}

/* Fill the AI data from one row of the ROM template table. */
static void ai_init_from_table_row(Rec_ai_init_from_table_row_row *row, AIData *aiData) {
    aiData->NaviBonusIndex = row->unk_00;
    aiData->APwrAtk = row->unk_01;
    aiData->BButton = row->unk_02;
    call_ai_setBeastOutPwrAtk_800FFAA(row->unk_03, aiData);
    aiData->BLeftAbility = row->unk_04;
    aiData->BeastOutAPwrAtk = row->unk_05;
}

/* Initialise the AI data block of one battle object.
 * entryR4 is the caller's value, which the original saves and restores, so it is returned unchanged. */
u32 battleObject_initAIData(BattleObject *battleObject, u32 entryR4) {
    AIData *aiData = battleObject->AIDataPtr;
    u32 tableIndex = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_TABLE_SELECT);

    if (tableIndex != 0) {
        ai_init_from_table_row(&battleAiDataTable_8020354[tableIndex], aiData);
    } else {
        ai_init_from_navi_stats(battleObject, aiData);
    }

    return entryR4;
}

/* battleObject_initAIData_800FEEC(r5 = battle object, r4 = caller's r4) -> r4 */
Next battleObject_initAIData_800FEEC(void) {
    R4 = battleObject_initAIData(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── ai_refreshNaviAiDataFromStats_800FF5E ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 get_battle_mode(void);
void set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(u32 new_pwr, AIData *ai);

enum {
    /* offsets of the stats read from the alliance's navi stats */
    STAT_B_BUTTON = 0x04,
    STAT_POWER_ATTACK = 0x05,
    STAT_B_LEFT_ABILITY = 0x07,
    STAT_SELF_MANAGED_AI = 0x2C,
    STAT_A_POWER_ATTACK = 0x39,
    STAT_NAVI_BONUS_INDEX = 0x44,

    BATTLE_MODE_WITH_NAVI_BONUS = 9,
    NO_NAVI_BONUS = 0xFF,
    NO_BEAST_OUT_A_POWER_ATTACK = 0xFF
};

/* (Re)fill the AI data block of the navi that owns battle_object from its alliance's navi
 * stats table: navi bonus index, the B-button ability, the attack powers and the BeastOut
 * attack.  A set self-managed stat means the navi manages its own AI data and is left untouched. */
void refresh_ai_data(BattleObject *battle_object) {
    AIData *ai = battle_object->AIDataPtr;

    if (get_alliance_navi_stats_byte(battle_object, STAT_SELF_MANAGED_AI) != 0) {
        return; /* this navi manages its AI data itself, leave it alone */
    }

    u8 bonus_index;
    if (get_battle_mode() == BATTLE_MODE_WITH_NAVI_BONUS) {
        bonus_index = get_alliance_navi_stats_byte(battle_object, STAT_NAVI_BONUS_INDEX);
    } else {
        bonus_index = NO_NAVI_BONUS;
    }
    ai->NaviBonusIndex = bonus_index;

    ai->BButton = get_alliance_navi_stats_byte(battle_object, STAT_B_BUTTON);

    set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(get_alliance_navi_stats_byte(battle_object, STAT_POWER_ATTACK),
                                                       ai);

    ai->APwrAtk = get_alliance_navi_stats_byte(battle_object, STAT_A_POWER_ATTACK);
    ai->BLeftAbility = get_alliance_navi_stats_byte(battle_object, STAT_B_LEFT_ABILITY);
    ai->BeastOutAPwrAtk = NO_BEAST_OUT_A_POWER_ATTACK;
}

/* ai_refreshNaviAiDataFromStats_800FF5E(r5 = battle object): refresh the owner navi's AI data; no outputs. */
Next ai_refreshNaviAiDataFromStats_800FF5E(void) {
    refresh_ai_data(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_setBeastOutPwrAtk_800FFAA ── */
/* Beast out power attack IDs are 0x21..0x26 (inclusive). */
#define BEAST_OUT_PWR_MIN 0x21
#define BEAST_OUT_PWR_MAX 0x26
#define BUTTON_NONE       0x00
#define BUTTON_BEAST_OUT  0x2B
#define BUTTON_ALT_A      0x03
#define BUTTON_ALT_B      0x04
#define BUTTON_ALT_C      0x2C

static bool is_beast_out_pwr(u32 pwr_id) {
    return pwr_id >= BEAST_OUT_PWR_MIN && pwr_id <= BEAST_OUT_PWR_MAX;
}

/* Store the new power attack unless it is invalid and the held one is valid.
 * Then, if the held power attack is valid, normalize the B button value.
 * ai is the AI data block address; it stays u32 because other files call this function. */
void set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(u32 new_pwr, AIData *ai) {
    AIData *ai_data = ai;

    if (is_beast_out_pwr(new_pwr) || !is_beast_out_pwr(ai_data->BPwrAtk)) {
        ai_data->BPwrAtk = new_pwr;
    }

    if (!is_beast_out_pwr(ai_data->BPwrAtk)) {
        return;
    }

    {
        u8 button = ai_data->BButton;
        if (button == BUTTON_ALT_A || button == BUTTON_ALT_B) {
            ai_data->BButton = BUTTON_NONE;
        } else if (button == BUTTON_ALT_C) {
            ai_data->BButton = BUTTON_BEAST_OUT;
        }
    }
}

/* ai_setBeastOutPwrAtk_800FFAA(r0 = new power attack, r4 = AI data) */
Next ai_setBeastOutPwrAtk_800FFAA(void) {
    set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(R0, G(AIData, R4));
    RETURN_TO_CALLER();
}

/* ── SetAIData_Unk_44_Flag ── */
/* Result of OR-ing flag bits into a battle object's AI flags. */

/* Sets flag_bits in the AI flags of the battle object's AIData.
 * Returns the new flags and the AIData pointer. */
AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 flags = ai_data->AIFlags | flag_bits;
    ai_data->AIFlags = flags;
    return (AIFlagsResult){.flags = flags, .ai_data = (uintptr_t)ai_data};
}

Next SetAIData_Unk_44_Flag(void) {
    AIFlagsResult result = set_ai_data_flags(R0, G(BattleObject, R5));
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── ClearAIData_Unk_44_Flag ── */
/* ClearAIData_Unk_44_Flag: clears the bits in `mask` from the AI flags of a battle
 * object's AI data. Returns the AI data pointer and the new flag value, since the
 * original leaves both in r3 and r1. */

ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 flags = ai_data->AIFlags & ~mask;
    ai_data->AIFlags = flags;
    return (ClearAIFlagsResult){(uintptr_t)ai_data, flags};
}

/* ClearAIData_Unk_44_Flag(r0 = mask, r5 = battle object) -> r1 = new flags, r3 = AI data */
Next ClearAIData_Unk_44_Flag(void) {
    ClearAIFlagsResult result = clear_ai_data_flags_ClearAIData_Unk_44_Flag(R0, G(BattleObject, R5));
    R1 = result.flags;
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── getWord44ViaR5Ptr58_800FFF8 ── */
/*
 * getWord44ViaR5Ptr58_800FFF8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800FFF8-0800FFFE
 * THUMB, bn6f asm00_2.s:2962). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800FFF8_typed) */
static Next L_getWord44ViaR5Ptr58_800FFF8(void) {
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
    /* 0800FFF8: ldr r3, [r5,#0x58] */
    r3 = LD32(r5 + 0x58);
    /* 0800FFFA: ldr r0, [r3,#0x44] */
    r0 = LD32(r3 + 0x44);
    /* 0800FFFC: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_800FFF8_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_getWord44ViaR5Ptr58_800FFF8);
    LR = return_address;
}

/*
 * getWord44ViaR5Ptr58_800FFF8(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next getWord44ViaR5Ptr58_800FFF8(void) {
    sub_800FFF8_typed(R5);
    return DONE;
}

/* ── GetAIData_Unk_44_Flag ── */
/* Result of GetAIData_Unk_44_Flag: the object's AI data pointer and that data's flags. */

/* Follow a battle object's AI data pointer and read the flags word from it. */
AIDataFlags read_ai_data_flags(BattleObject *battle_object) {
    AIDataFlags result;
    result.ai_data = battle_object->AIDataPtr;
    result.flags = result.ai_data->AIFlags;
    return result;
}

/* GetAIData_Unk_44_Flag(r5 = battle object) -> r0 = AI flags, r3 = AI data pointer */
Next GetAIData_Unk_44_Flag(void) {
    AIDataFlags info = read_ai_data_flags(G(BattleObject, R5));
    R0 = info.flags;
    R3 = (u32)(uintptr_t)info.ai_data;
    RETURN_TO_CALLER();
}

/* ── getCurChipInBattleHand_8010004 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);

enum { CHIP_ID_SIZE = sizeof(u16), HAND_CHIP_IDS_OFFSET = 2 };

/* layout as this function uses it: the current position in the hand, then the chip ID halfwords */
typedef struct {
    u8 Position;
    u8 pad_01[1];
    u16 ChipIds[];
} BattleHandChips;

/* Returns the current chip in the battle hand of this object's alliance, along with the hand
 * and the byte offset of the chip within it. */
CurChipLookup lookup_current_chip(BattleObject *battle_object) {
    CurChipLookup out;

    out.hand = get_battle_hand_addr_getBattleHandAddr_8010018(battle_object->Alliance).entry_address;

    const BattleHandChips *chips = (const BattleHandChips *)out.hand;
    u8 position = chips->Position;

    out.doubled = position * CHIP_ID_SIZE;
    out.offset = out.doubled + HAND_CHIP_IDS_OFFSET;
    out.chip = chips->ChipIds[position];
    return out;
}

Next getCurChipInBattleHand_8010004(void) {
    CurChipLookup lookup = lookup_current_chip(G(BattleObject, R5));
    R0 = lookup.chip;
    SET_FLAGS_ADD(lookup.doubled, HAND_CHIP_IDS_OFFSET);
    RETURN_TO_CALLER();
}

/* ── getBattleHandAddr_8010018 ── */
/* getBattleHandAddr_8010018: 08010018-08010022 THUMB, bn6f asm00_2.s:2937
 * Each battle hand entry is 0x50 bytes; the table starts at byte_20349C0.
 * Returns the address of entry `slot` and the table base. */
enum { BATTLE_HAND_ENTRY_SIZE = 0x50 }; /* bytes per battle hand entry */

struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot) {
    struct BattleHandAddr result;
    u32 table_base = A_byte_20349C0;
    result.entry_address = (BattleHand *)((u8 *)byte_20349C0 + slot * BATTLE_HAND_ENTRY_SIZE);
    result.table_base = table_base;
    return result;
}

/* Slot in, entry address and table base out. */
Next getBattleHandAddr_8010018(void) {
    struct BattleHandAddr result = get_battle_hand_addr_getBattleHandAddr_8010018(R0);
    R0 = (u32)(uintptr_t)result.entry_address;
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerAIData_8010022 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PlayerSearch search_player_actor(u32 alliance, u32 version);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer(u32 alliance, u32 *version) {
    PlayerSearch player_search = search_player_actor(alliance, *version);
    *version = player_search.version;
    return player_search.found.actor;
}

/* Returns the AI data pointer of the player-side BattleObject for the given
 * alliance. The original performs this lookup via battle_findPlayer and
 * reads the AI data pointer from the object it returns.
 * version is set from the last find_player_actor call; it stays as it is when there is none. */
AIData *get_player_ai_data_battle_getPlayerAIData_8010022_with_version(u32 alliance, u32 *version) {
    BattleObject *found = call_battle_findPlayer(alliance, version);
    return found->AIDataPtr;
}

/* The same for callers that do not need version. */
AIData *get_player_ai_data_battle_getPlayerAIData_8010022(u32 alliance) {
    u32 version = 0;
    return get_player_ai_data_battle_getPlayerAIData_8010022_with_version(alliance, &version);
}

/* battle_getPlayerAIData_8010022(r0 = alliance) -> r0 = AI data pointer */
Next battle_getPlayerAIData_8010022(void) {
    R0 = (u32)(uintptr_t)get_player_ai_data_battle_getPlayerAIData_8010022_with_version(R0, &R2);
    RETURN_TO_CALLER();
}

/* ── battle_pickPaletteIndexForNavi_801002C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
/* generated wrapper: GetAIDataUnk0x48Flag calls its typed function read_ai_data_flags_GetAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline u32 call_GetAIDataUnk0x48Flag_battle_pickPaletteIndexForNavi_801002C(BattleObject *battle_object) {
    return read_ai_data_flags_GetAIDataUnk0x48Flag(battle_object).flags;
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
BeastOutCost beast_out_cost_base(BattleObject *battleObj);

/* Base of the per-side battle navi stats: the address a stats read hands back
 * alongside the byte it read. */
#define BATTLE_NAVI_STATS_ADDRESS_battle_pickPaletteIndexForNavi_801002C 0x0203CE00

enum {
    /* offsets into the side's navi stats */
    STAT_SPECIAL_SELECTOR = 0x0E,
    STAT_BONUS_LEVEL = 0x10,
    STAT_BEAST_OUT_INDEX = 0x29,
    STAT_FORM = 0x2C,

    /* form values that do not use the palette table */
    FORM_BASE = 0,
    FORM_BEAST_OUT_GREGAR = 0x0B,
    FORM_BEAST_OUT_FALZAR = 0x0C,

    SPECIAL_SELECTOR_UNSET = 0xFF,
    AI_FLAG_ALTERNATE_PALETTE = 0x200,

    PALETTE_DEFAULT = 0,
    PALETTE_ALTERNATE = 1,
    PALETTE_SELECTOR_UNSET = 4,
    PALETTES_PER_BONUS_LEVEL = 5,
    PALETTE_BONUS_BASE = 0x12
};

/* The palette choice, plus the second value the lookup hands back to its caller:
 * the stats base, table address or multiplier it used last. */

/* Palette index for a navi battle object. last_operand is handed back
 * unchanged when the object is not a navi. */
NaviPaletteLookup look_up_navi_palette(BattleObject *battle_obj, u32 last_operand) {
    NaviPaletteLookup lookup = {{0, 0, 0}, 0};
    AIData *ai_data;
    u32 palette;
    u32 form;
    u32 bonus_level;

    lookup.last_operand = last_operand;

    ai_data = battle_obj->AIDataPtr;
    if (ai_data->ActorType != ACTOR_TYPE_PLAYER) {
        return lookup; /* not a navi: palette 0 */
    }

    /* A non-zero beast-out index means this is a beast-out object. */
    if (get_alliance_navi_stats_byte(battle_obj, STAT_BEAST_OUT_INDEX) != 0) {
        BeastOutCost beast_out = beast_out_cost_base(battle_obj);
        lookup.choice.palette = beast_out.cost;
        lookup.last_operand = beast_out.cost_source;
        return lookup;
    }

    if (call_GetAIDataUnk0x48Flag_battle_pickPaletteIndexForNavi_801002C(battle_obj) & AI_FLAG_ALTERNATE_PALETTE) {
        palette = PALETTE_ALTERNATE;
    } else {
        form = get_alliance_navi_stats_byte(battle_obj, STAT_FORM);
        if (form != FORM_BASE && form != FORM_BEAST_OUT_GREGAR && form != FORM_BEAST_OUT_FALZAR) {
            lookup.choice.palette = naviPaletteIndexTable_80203EA[form];
            lookup.choice.table_mask = ~0u;
            lookup.last_operand = A_naviPaletteIndexTable_80203EA;
            return lookup;
        }

        if (get_alliance_navi_stats_byte(battle_obj, STAT_SPECIAL_SELECTOR) == SPECIAL_SELECTOR_UNSET) {
            palette = PALETTE_SELECTOR_UNSET;
        } else {
            palette = PALETTE_DEFAULT;
        }

        /* The form is read again; any form but the base one takes no bonus. */
        if (get_alliance_navi_stats_byte(battle_obj, STAT_FORM) != FORM_BASE) {
            lookup.choice.palette = palette;
            lookup.last_operand = BATTLE_NAVI_STATS_ADDRESS_battle_pickPaletteIndexForNavi_801002C;
            return lookup;
        }
    }

    /* Add a bonus for a non-zero bonus level. */
    bonus_level = get_alliance_navi_stats_byte(battle_obj, STAT_BONUS_LEVEL);
    lookup.last_operand = BATTLE_NAVI_STATS_ADDRESS_battle_pickPaletteIndexForNavi_801002C;
    if (bonus_level != 0) {
        palette += bonus_level * PALETTES_PER_BONUS_LEVEL + PALETTE_BONUS_BASE;
        lookup.choice.bonus_mask = ~0u;
        lookup.last_operand = PALETTES_PER_BONUS_LEVEL;
    }

    lookup.choice.palette = palette;
    return lookup;
}

/* Palette index for a navi battle object, used to recolor its sprite. */
NaviPaletteChoice pick_palette_index_for_navi(BattleObject *battle_obj) {
    return look_up_navi_palette(battle_obj, 0).choice;
}

/* battle_pickPaletteIndexForNavi_801002C: r5 = battle object -> r0 = palette index */
Next battle_pickPaletteIndexForNavi_801002C(void) {
    NaviPaletteLookup lookup = look_up_navi_palette(G(BattleObject, R5), R1);
    R0 = lookup.choice.palette;
    R1 = lookup.last_operand;
    RETURN_TO_CALLER();
}

/* ── battle_refreshNaviSpritePaletteFromForm_80100EC ── */
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
FormColorCycleResult apply_form_color_cycle(u32 form, ObjectHeader *header);
NaviPaletteLookup look_up_navi_palette(BattleObject *battle_obj, u32 last_operand);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

/* battle_refreshNaviSpritePaletteFromForm_80100EC: 080100EC-0801010C THUMB, bn6f asm00_2.s:3038
 *
 * Looks up the navi's form in the NaviStats of the object's side. For form 0x17 or 0x18
 * it applies the form color-cycling shader. Otherwise it picks a palette index and sets
 * the sprite palette to it. */

enum {
    NAVI_STATS_FORM_OFFSET = 0x2C, /* NaviStats byte holding the navi's form */
    FORM_COLOR_CYCLE_FIRST = 0x17, /* first form drawn with the color-cycling shader */
    FORM_COLOR_CYCLE_LAST = 0x18,  /* last form drawn with the color-cycling shader */
    PICK_BONUS_SCRATCH = 5         /* scratch value the palette pick leaves on its bonus path */
};

/* last_operand is set by the last of these calls: apply_form_color_cycle, pick_palette_index_for_navi; it stays as it is when there is none. */
NaviPaletteRefresh refresh_navi_sprite_palette(BattleObject *object_address, BattleObject *battle_object,
                                               u32 *last_operand) {
    AllianceNaviStat navi_stat = read_alliance_navi_stat(object_address, NAVI_STATS_FORM_OFFSET);
    *last_operand = navi_stat.stats_table;
    u8 form = navi_stat.value;
    NaviPaletteRefresh refresh;

    if (form >= FORM_COLOR_CYCLE_FIRST && form <= FORM_COLOR_CYCLE_LAST) {
        FormColorCycleResult cycle = apply_form_color_cycle(form, (ObjectHeader *)battle_object);
        *last_operand = cycle.color_offset;

        refresh.value = cycle.color;
        refresh.scratch_bits = cycle.color_offset;
        refresh.scratch_kept = 0;
        refresh.sprite_offset = cycle.sprite_offset;
        return refresh;
    }

    NaviPaletteLookup palette_lookup = look_up_navi_palette(battle_object, *last_operand);
    *last_operand = palette_lookup.last_operand;
    NaviPaletteChoice choice = palette_lookup.choice;

    refresh.value = choice.palette;
    refresh.scratch_bits =
        (A_naviPaletteIndexTable_80203EA & choice.table_mask) | (PICK_BONUS_SCRATCH & choice.bonus_mask);
    refresh.scratch_kept = ~(choice.table_mask | choice.bonus_mask);
    refresh.sprite_offset = set_sprite_palette(choice.palette, (ObjectHeader *)battle_object);
    return refresh;
}

/* Thin adapter: the battle object comes in as an argument register; the results go out. */
Next battle_refreshNaviSpritePaletteFromForm_80100EC(void) {
    NaviPaletteRefresh refresh = refresh_navi_sprite_palette(G(BattleObject, R5), G(BattleObject, R5), &R1);
    R0 = refresh.value;
    R1 = refresh.scratch_bits | (R1 & refresh.scratch_kept);
    R3 = R5 + refresh.sprite_offset;
    RETURN_TO_CALLER();
}

/* ── battle_object_copyPlayerField58_801010C ── */
/*
 * battle_object_copyPlayerField58_801010C: Proposed name: battleObject_linkToPlayerByAlliance_801010C. Finds the player actor on this
 * object's alliance side and stores that player's 0x58 link in this object's own 0x58 field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801010C-0801011A
 * THUMB, bn6f asm00_2.s:3121). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801010C_typed) */
static Next L_battle_object_copyPlayerField58_801010C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
    /* 0801010C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801010E: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 08010110: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x8010114 | 1u;
        CALL_LEAF(battle_findPlayer, 0x8010114);
        SYNC_CHECK(0x8010114, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8010114);
    }
    /* 08010114: ldr r0, [r0,#0x58] */
    r0 = LD32(r0 + 0x58);
    /* 08010116: str r0, [r5,#0x58] */
    ST32(r5 + 0x58, r0);
    /* 08010118: pop {pc} */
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
static void sub_801010C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_object_copyPlayerField58_801010C);
    LR = return_address;
}

/*
 * battle_object_copyPlayerField58_801010C(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_object_copyPlayerField58_801010C(void) {
    sub_801010C_typed(R5);
    return DONE;
}

/* ── ai_clearPwrAtkStateFromBattleObject_801011A ── */
u32 clear_ai_target_fields(BattleObject *battle_object);

/* ai_clearPwrAtkStateFromBattleObject_801011A: 0801011A-0801012C THUMB, bn6f asm00_2.s:3121. Clears
 * the power-attack state and the unknown halfword in a battle object's AI attack variables, then runs
 * the generic AI-data clear. Carry and overflow come from forming the address of the attack variables
 * inside the AI data, which the clear leaves alone. */

enum {
    AI_ATTACK_VARS_OFFSET_ai_clearPwrAtkStateFromBattleObject_801011A = 0xA0, /* attack variables within the AI data */
};

ClearPwrAtkResult clear_pwr_atk_fields(BattleObject *battleObj) {
    AIData *aiData = battleObj->AIDataPtr;
    /* the header holds the attack variables as raw bytes */
    AIAttackVars *attackVars = (AIAttackVars *)aiData->AttackVars;

    attackVars->PwrAtkState = 0;
    attackVars->Unk_1e_Unk_1f = 0;

    u32 targetClearValue = clear_ai_target_fields(battleObj);

    return (ClearPwrAtkResult){aiData, targetClearValue};
}

ClearPwrAtkFlags clear_pwr_atk_state_with_flags(BattleObject *battleObj) {
    ClearPwrAtkResult cleared = clear_pwr_atk_fields(battleObj);

    return (ClearPwrAtkFlags){(uintptr_t)cleared.aiData, 0};
}

/* Entry for direct C callers, which do not use the flags. */
static void clear_pwr_atk_state(BattleObject *battleObj) {
    clear_pwr_atk_state_with_flags(battleObj);
}

/* ai_clearPwrAtkStateFromBattleObject_801011A(r5 = battle object) -> r0, r1, nz, c, v */
Next ai_clearPwrAtkStateFromBattleObject_801011A(void) {
    ClearPwrAtkResult cleared = clear_pwr_atk_fields(G(BattleObject, R5));
    R0 = 0;
    R1 = cleared.targetClearValue;
    SET_FLAGS_ADD((u32)(uintptr_t)cleared.aiData, AI_ATTACK_VARS_OFFSET_ai_clearPwrAtkStateFromBattleObject_801011A);
    RETURN_TO_CALLER();
}

/* ── battleObject_syncChildEntityToFlag_801012C ── */
/*
 * battleObject_syncChildEntityToFlag_801012C: Proposed name: battleObject_syncChildEntityToFlag_801012C. Tests
 * bit 0x4 of the object flag word. When the bit is set it clears bit 0x2 of the object byte and spawns a child
 * entity if none is stored at [entity+0x50]. When the bit is clear and a child exists, it resets the child
 * state and clears the pointer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801012C-08010162
 * THUMB, bn6f asm00_2.s:3149). Contract: inputs r2 r3 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_syncChildEntityToFlag_801012C_typed) */
static Next L_battleObject_syncChildEntityToFlag_801012C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 0801012C: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0801012E: mov r7, #0x50 */
    r7 = 0x50;
    /* 08010130: ldr r4, [r5,#0x54] */
    r4 = LD32(r5 + 0x54);
    /* 08010132: bl object_getFlag // () -> int */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8010136 | 1u;
        CALL_LEAF(object_getFlag, 0x8010136);
        SYNC_CHECK(0x8010136, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8010136);
    }
    /* 08010136: mov r1, #4 */
    r1 = 4;
    /* 08010138: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_08010152;
    }
    /* 0801013A: beq loc_8010152 */
    /* 0801013C: ldrb r0, [r5] */
    r0 = LD8(r5);
    /* 0801013E: mov r1, #2 */
    r1 = 2;
    /* 08010140: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 08010142: strb r0, [r5] */
    ST8(r5, r0);
    /* 08010144: ldr r0, [r4,r7] */
    r0 = LD32(r4 + r7);
    /* 08010146: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_08010160;
    }
    /* 08010148: bne locret_8010160 */
    /* 0801014A: bl object_spawnChildOfEntity */
    {
        R1 = r1;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x801014E | 1u;
        CALL_LEAF(object_spawnChildOfEntity, 0x801014E);
        SYNC_CHECK(0x801014E, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801014E);
    }
    /* 0801014E: str r0, [r4,r7] */
    ST32(r4 + r7, r0);
    /* 08010150: b locret_8010160 */
    goto L_08010160;
L_08010152:;
    /* 08010152: ldr r0, [r4,r7] */
    r0 = LD32(r4 + r7);
    /* 08010154: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08010160;
    }
    /* 08010156: beq locret_8010160 */
    /* 08010158: bl object_resetChildEntityState */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801015C | 1u;
        CALL_LEAF(object_resetChildEntityState, 0x801015C);
        SYNC_CHECK(0x801015C, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x801015C);
    }
    /* 0801015C: mov r0, #0 */
    r0 = 0;
    /* 0801015E: str r0, [r4,r7] */
    ST32(r4 + r7, r0);
L_08010160:;
    /* 08010160: pop {r4,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_syncChildEntityToFlag_801012C_typed(u32 a2, u32 a3, u32 a5) {
    R2 = a2;
    R3 = a3;
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_syncChildEntityToFlag_801012C);
    LR = return_address;
}

/*
 * battleObject_syncChildEntityToFlag_801012C(r2 = a2, r3 = a3, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleObject_syncChildEntityToFlag_801012C(void) {
    battleObject_syncChildEntityToFlag_801012C_typed(R2, R3, R5);
    return DONE;
}

/* ── battle_tickCollisionTimer_8010162 ── */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag(BattleObject *object) {
    return object_read_flags(object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battle_tickCollisionTimer_8010162(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* battle_tickCollisionTimer_8010162: 08010162-08010198 THUMB, bn6f asm00_2.s:3117 */

/* HitCountdown ticks down once per call. 0xFFFF means no timer is running. */
enum {
    COLLISION_TIMER_IDLE = 0xFFFF,
    COLLISION_TIMER_END_SOUND = 0x94, /* sound effect played when the countdown reaches 0 */
    COLLISION_ACTIVE_BIT = 0x400000
};

/* Ticks the object's collision hit timer and updates its collision flag.
 * Returns the object. */
BattleObject *tick_collision_timer(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 countdown = collision->HitCountdown;

    if (countdown == 0) {
        /* Timer already expired: clear the flag and stop. */
        call_object_clearFlag_battle_tickCollisionTimer_8010162(OBJECT_FLAGS_UNK_4, object);
        return object;
    }

    if (countdown != COLLISION_TIMER_IDLE) {
        collision->HitCountdown = --countdown;
        if (countdown == 0) {
            /* The sound parameter is the idle value the original still holds from its check. */
            play_sound_effect(COLLISION_TIMER_END_SOUND, COLLISION_TIMER_IDLE);
        }
    }

    /* Flag is set while the active bit is clear; otherwise clear it. */
    if (call_object_getFlag(object) & COLLISION_ACTIVE_BIT) {
        call_object_clearFlag_battle_tickCollisionTimer_8010162(OBJECT_FLAGS_UNK_4, object);
    } else {
        call_object_setFlag1(OBJECT_FLAGS_UNK_4, object);
    }
    return object;
}

Next battle_tickCollisionTimer_8010162(void) {
    u32 entry_r4 = R4; /* the original pops r4 back to its entry value */
    R5 = (u32)(uintptr_t)tick_collision_timer(G(BattleObject, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── battle_objectClearPendingHitIfCollisionProcessed_8010198 ── */
/* Clears a pending hit countdown on a battle object's collision data, but only
 * once the collision has actually been processed (non-zero flags).
 * Returns the collision data pointer, which the original leaves in r3. */
u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object) {
    CollisionData *collision = battle_object->CollisionDataPtr;
    u16 hit_countdown = collision->HitCountdown;

    if (hit_countdown != 0) {
        u32 flags_from_collision = collision->FlagsFromCollision;
        if (flags_from_collision != 0) {
            collision->HitCountdown = 0;
        }
    }
    return (uintptr_t)collision;
}

/* battle_objectClearPendingHitIfCollisionProcessed_8010198(r5 = battle object) -> r3 = collision data */
Next battle_objectClearPendingHitIfCollisionProcessed_8010198(void) {
    R3 = battle_object_clear_pending_hit_if_collision_processed(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_startHitCountdown ── */
/*
 * battle_startHitCountdown: Stores the given halfword as the object's hit countdown timer, sets
 * OBJECT_FLAGS_UNK_4 in CollisionData ObjectFlags1, and clears bit 1 of the object header Flags byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080101AE-080101C4 THUMB, bn6f asm00_2.s:3238). Contract: inputs r0 r5 lr; outputs r2.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_startHitCountdown_typed) */
static Next L_battle_startHitCountdown(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 080101AE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080101B0: ldr r1, [r5,#oBattleObject_CollisionDataPtr] */
    r1 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080101B2: strh r0, [r1,#oCollisionData_HitCountdown] */
    ST16(r1 + oCollisionData_HitCountdown, r0);
    /* 080101B4: mov r0, #OBJECT_FLAGS_UNK_4 */
    r0 = OBJECT_FLAGS_UNK_4;
    /* 080101B6: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80101BA | 1u;
        CALL_LEAF(object_setFlag1, 0x80101BA);
        SYNC_CHECK(0x80101BA, R5);
        lr = LR;
        RET_ASSERT(0x80101BA);
    }
    /* 080101BA: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080101BC: mov r1, #2 */
    r1 = 2;
    /* 080101BE: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080101C0: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080101C2: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_startHitCountdown_typed(u32 battle_object_uses, u32 a5) {
    R0 = battle_object_uses;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_startHitCountdown);
    LR = return_address;
}

/*
 * battle_startHitCountdown(r0 = battle_object_uses, r5 = a5) -> nothing. The other results its contract lists
 * (r2) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_startHitCountdown(void) {
    battle_startHitCountdown_typed(R0, R5);
    return DONE;
}
