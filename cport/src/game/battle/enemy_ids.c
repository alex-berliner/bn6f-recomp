/*
 * battle/enemy_ids.c
 * The table from enemy number to type and AI, and the arm positions of each sprite.
 * Finds the AI record of an enemy.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── GetVerActorTyAndAIIdx_80182B4 ── */
/* Size in bytes of one enemy entry: game version, actor type and AI index. */
#define ENEMY_VER_ACTOR_TY_AI_IDX_ENTRY_SIZE 3u

/* Each enemy entry holds its version, actor type and AI index. */
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset) {
    *offset = enemy_idx * ENEMY_VER_ACTOR_TY_AI_IDX_ENTRY_SIZE;
    return &EnemyVerActorTyAndAIIdxTable[enemy_idx];
}

Next GetVerActorTyAndAIIdx_80182B4(void) {
    u32 offset;
    R0 = (u32)(uintptr_t)get_enemy_info_GetVerActorTyAndAIIdx_80182B4(R0, &offset);
    SET_FLAGS_ADD(A_EnemyVerActorTyAndAIIdxTable, offset);
    RETURN_TO_CALLER();
}

/* ── getBattleArmPositionMaybe_8018810 ── */
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
IndexedBytePair get_indexed_signed_byte_pair(u32 tableOffset, u32 rowIndex, u32 index, u32 preservedValue);
u32 flip_direction(u32 a, u32 b);

/* IDs in this range skip the lookup and get a fixed arm offset. */
enum { FIXED_ARM_ID_FIRST = 0xCD, FIXED_ARM_ID_LAST = 0xFF, FIXED_ARM_X = 0, FIXED_ARM_Y = 7 };

/* Find where a battle character's arm is for the given pose.
 * facing_a and facing_b are passed to object_getFlipDirection.
 * For the fixed-offset IDs, direction is facing_a unchanged (the original leaves
 * the direction argument alone). */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b) {
    if (id >= FIXED_ARM_ID_FIRST && id <= FIXED_ARM_ID_LAST) {
        return (ArmPosition_getBattleArmPositionMaybe_8018810){FIXED_ARM_X, FIXED_ARM_Y, facing_a, facing_b};
    }

    ArmPositionValues arm = lookup_arm_position(id, pose);
    IndexedBytePair offset = get_indexed_signed_byte_pair(arm.x, arm.y, arm.unk_04, 0);
    u32 direction = flip_direction(facing_a, facing_b);
    return (ArmPosition_getBattleArmPositionMaybe_8018810){offset.first * direction, offset.second, direction,
                                                           offset.table_offset};
}

/* getBattleArmPositionMaybe_8018810(r0 = id, r1 = pose, r2, r3 = flip arguments)
 * -> r0 = x, r1 = y, r2 = flip direction, r3 */
Next getBattleArmPositionMaybe_8018810(void) {
    ArmPosition_getBattleArmPositionMaybe_8018810 position = get_battle_arm_position((s32)R0, R1, R2, R3);
    R0 = position.x;
    R1 = position.y;
    R2 = position.direction;
    R3 = position.table_offset;
    RETURN_TO_CALLER();
}

/* ── getIndexedSignedBytePair_8018842 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_anm_seq_row(u32 tableOffset, u32 rowIndex);
typedef struct {
    Rec_get_indexed_signed_byte_pair_addr *row;
    u32 tableOffset;
} call_getAnmSeqRowIndexTableEntry_8018886_result;

/* generated wrapper: getAnmSeqRowIndexTableEntry_8018886 calls its typed function get_anm_seq_row directly (C values, no guest registers) */
static inline call_getAnmSeqRowIndexTableEntry_8018886_result call_getAnmSeqRowIndexTableEntry_8018886(u32 tableOffset,
                                                                                                       u32 rowIndex) {
    u32 result = get_anm_seq_row(tableOffset, rowIndex);
    return (call_getAnmSeqRowIndexTableEntry_8018886_result){G(Rec_get_indexed_signed_byte_pair_addr, result), 0x44};
}

/* Read a pair of signed bytes from the selected animation sequence row. */
IndexedBytePair get_indexed_signed_byte_pair(u32 tableOffset, u32 rowIndex, u32 index, u32 preservedValue) {
    call_getAnmSeqRowIndexTableEntry_8018886_result lookup =
        call_getAnmSeqRowIndexTableEntry_8018886(tableOffset, rowIndex);

    s8 first = lookup.row[index].unk_00;
    s8 second = lookup.row[index].unk_01;

    return (IndexedBytePair){first, second, lookup.tableOffset, preservedValue};
}

Next getIndexedSignedBytePair_8018842(void) {
    IndexedBytePair result = get_indexed_signed_byte_pair(R0, R1, R2, R4);
    R0 = result.first;
    R1 = result.second;
    R3 = result.table_offset;
    R4 = result.kept_value;
    RETURN_TO_CALLER();
}

/* ── battleObject_computeAIStepForwardDeltaX_8018856 ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
IndexedBytePair get_indexed_signed_byte_pair(u32 r0, u32 r1, u32 index, u32 saved_r4);

u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
typedef struct {
    u32 tableFlag;
    u32 chipClass;
} call_chip_class_lookup_800FC9E_result;
/* generated wrapper: chip_class_lookup_800FC9E calls its typed function chip_class_lookup directly (C values, no guest registers) */
static inline call_chip_class_lookup_800FC9E_result call_chip_class_lookup_800FC9E(u32 class, u32 code) {
    u32 flag;
    u32 result = chip_class_lookup(class, code, &flag);
    return (call_chip_class_lookup_800FC9E_result){flag, result};
}

typedef struct {
    u32 pairFirst;
    u32 pairSecond;
} call_getIndexedSignedBytePair_8018842_result;
/* generated wrapper: getIndexedSignedBytePair_8018842 calls its typed function get_indexed_signed_byte_pair directly (C values, no guest registers) */
static inline call_getIndexedSignedBytePair_8018842_result call_getIndexedSignedBytePair_8018842(u32 tableFlag,
                                                                                                 u32 chipClass,
                                                                                                 u32 pairIndex) {
    /* The last argument is only handed back by the lookup and is not used here. */
    IndexedBytePair pair = get_indexed_signed_byte_pair(tableFlag, chipClass, pairIndex, 0);
    return (call_getIndexedSignedBytePair_8018842_result){pair.first, pair.second};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Navi stat keys used to look up the two chip-class inputs. */
enum {
    NAVI_STAT_CLASS_KEY_FIRST = 0x2C,
    NAVI_STAT_CLASS_KEY_SECOND = 0x29,
};

/* Result of the AI forward-step X computation: the scaled delta, and the
 * second value of the pair lookup, which is passed through unchanged. */

/* Looks up the battle navi's alliance-based stats for two keys, maps them to a
 * chip class, reads a signed byte pair at pairIndex, and scales its first
 * value by the object's front direction. */
AIStepDeltaX computeAIStepForwardDeltaX(u32 pairIndex, BattleObject *object) {
    u32 firstKeyStat = get_alliance_navi_stats_byte(object, NAVI_STAT_CLASS_KEY_FIRST);
    u32 secondKeyStat = get_alliance_navi_stats_byte(object, NAVI_STAT_CLASS_KEY_SECOND);

    /* The second key's stat is passed first, the first key's stat second. */
    call_chip_class_lookup_800FC9E_result chip = call_chip_class_lookup_800FC9E(secondKeyStat, firstKeyStat);

    call_getIndexedSignedBytePair_8018842_result pair =
        call_getIndexedSignedBytePair_8018842(chip.tableFlag, chip.chipClass, pairIndex);

    u32 frontDirection = call_object_getFrontDirection(object);

    AIStepDeltaX result;
    result.delta = pair.pairFirst * frontDirection;
    result.pairSecond = pair.pairSecond;
    return result;
}

/* battleObject_computeAIStepForwardDeltaX_8018856: 08018856-08018886 THUMB, bn6f asm00_2.s:22240
 * inputs: r0 r5 lr; outputs: r0 r1 r4 r6; preserved: r4 r6 */
Next battleObject_computeAIStepForwardDeltaX_8018856(void) {
    AIStepDeltaX result = computeAIStepForwardDeltaX(R0, G(BattleObject, R5));
    R0 = result.delta;
    R1 = result.pairSecond;
    RETURN_TO_CALLER();
}

/* ── getAnmSeqRowIndexTableEntry_8018886 ── */
enum { ANM_SEQ_ROW_SIZE = 0x44 };

/* tableOffset is the byte offset of a word entry in the animation table list. */
u32 get_anm_seq_row(u32 tableOffset, u32 rowIndex) {
    /* The first animation table maps several indices to shared rows. */
    if (tableOffset == 0) {
        rowIndex = byte_80188B0[rowIndex];
    }

    u32 table = off_80188A0[tableOffset / sizeof(u32)];
    return table + rowIndex * ANM_SEQ_ROW_SIZE;
}

Next getAnmSeqRowIndexTableEntry_8018886(void) {
    R0 = get_anm_seq_row(R0, R1);
    R3 = ANM_SEQ_ROW_SIZE;
    RETURN_TO_CALLER();
}

/* ── resolveEnemyAiRecord_80AED50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_resolve_enemy_ai_record_info *call_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx) {
    u32 offset;
    Rec_resolve_enemy_ai_record_info *result =
        G(Rec_resolve_enemy_ai_record_info, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

enum {
    AI_VERSION_RECORD_SIZE = 0x20 /* bytes of chip data for each version of an enemy */
};

/* Look up the enemy's chip record by actor type, AI index, and version. */
EnemyAiRecordResult resolve_enemy_ai_record(u32 enemyIndex) {
    Rec_resolve_enemy_ai_record_info *info = call_GetVerActorTyAndAIIdx_80182B4(enemyIndex);
    u8 actorType = info->unk_01;
    u8 aiIndex = info->unk_02;
    u8 version = info->unk_00;

    EnemyVersionRecords *aiTable = off_80AED74[actorType];
    u32 aiOffset = aiIndex * sizeof(u32);
    u16 *versionRecords = aiTable[aiIndex].versions;
    u32 versionOffset = version * AI_VERSION_RECORD_SIZE;

    return (EnemyAiRecordResult){
        .record = (u16 *)((u8 *)versionRecords + versionOffset),
        .aiOffset = aiOffset,
        .versionOffset = versionOffset,
    };
}

Next resolveEnemyAiRecord_80AED50(void) {
    EnemyAiRecordResult result = resolve_enemy_ai_record(R0);
    R0 = (u32)(uintptr_t)result.record;
    R2 = result.aiOffset;
    R3 = result.versionOffset;
    RETURN_TO_CALLER();
}
