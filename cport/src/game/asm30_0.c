/*
 * asm30_0.c: readable functions of bn6f asm30_0.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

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
