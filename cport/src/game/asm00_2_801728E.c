/*
 * asm00_2_801728E.c: readable functions of bn6f asm00_2.s, 0x0801728E-0x0801B9E6, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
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

EntrySlotAddr entry_slot_address(u32 index, u32 table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline Rec_battle_applyDimmerShader_entry *call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return G(Rec_battle_applyDimmerShader_entry, entry_slot_address(index, A_unk_2036120).sum);
}

u32 battle_get_chip_use_frame_counter(Toolkit *toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter(&eToolkit);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_setColorShader(u32 color_shader, u32 header) {
    u32 result = set_color_shader(color_shader, G(ObjectHeader, header));
    return header + result;
}

/* Dimmer shader for one battle object: if its test flag is set, the object is
 * mid-action, and its entry's dimmer byte is nonzero, apply the color shader
 * picked from the state table.
 * r3 is passed in and returned unchanged on the early-exit paths, because the
 * original leaves it alone there. */
#define ENTRY_DIMMER_FLAG_OFFSET 0x50

static u32 battle_applyDimmerShader(u32 r3_on_entry, BattleObject *object) {
    Rec_battle_applyDimmerShader_entry *entry;
    u32 state_index;
    u32 table_value;
    u32 shader_arg;

    if (call_battle_testFlag0x40_800A8F8() == 0)
        return r3_on_entry;

    if (object->CurAction == 0)
        return r3_on_entry;

    entry = call_getEntryPtr_2036120_1D0_802E070(object->Alliance);
    if (entry->unk_50 == 0)
        return r3_on_entry;

    /* Low 5 bits of the battle state index into the shader table; the shader
     * argument is that value times 33 (value + value << 5). */
    state_index = call_battle_getStateUnk40_800A704() & 0x1F;
    table_value = byte_80172C8[state_index];
    shader_arg = table_value + (table_value << 5);

    return call_sprite_setColorShader(shader_arg, (uintptr_t)object);
}

/* battle_applyDimmerShaderTo_801728E(r5 = battle object, r3 = passed-through value) -> r3 */
Next battle_applyDimmerShaderTo_801728E(void) {
    R3 = battle_applyDimmerShader(R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── playerObject_init_80172F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; AIAttackVars *r7; u32 r8, r9, r10, r11, r12; } call_battle_dispatchActorHandlerByType_800F35C_result;
/* register form: generated wrapper: battle_dispatchActorHandlerByType_800F35C has no typed C interface yet */
static inline call_battle_dispatchActorHandlerByType_800F35C_result call_battle_dispatchActorHandlerByType_800F35C(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_dispatchActorHandlerByType_800F35C);
    return (call_battle_dispatchActorHandlerByType_800F35C_result){ R5, R6, G(AIAttackVars, R7), R8, R9, R10, R11, R12 };
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_playerObject_init_80172F0(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

typedef struct { u32 r6; AIAttackVars *r7; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_playerObject_init_80172F0;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_playerObject_init_80172F0 call_SetBattleNaviStatsByte_AllianceFromBattleObject_playerObject_init_80172F0(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_playerObject_init_80172F0){ R6, G(AIAttackVars, R7) };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerObject_init_80172F0;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerObject_init_80172F0 call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerObject_init_80172F0(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerObject_init_80172F0){ R0, R6 };
}

u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
typedef struct { u32 value; u32 result; } call_chip_class_lookup_800FC9E_result_playerObject_init_80172F0;
/* generated wrapper: chip_class_lookup_800FC9E calls its typed function chip_class_lookup directly (C values, no guest registers) */
static inline call_chip_class_lookup_800FC9E_result_playerObject_init_80172F0 call_chip_class_lookup_800FC9E_playerObject_init_80172F0(u32 class, u32 code) {
    u32 flag;
    u32 result = chip_class_lookup(class, code, &flag);
    return (call_chip_class_lookup_800FC9E_result_playerObject_init_80172F0){ flag, result };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_playerObject_init_80172F0;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_playerObject_init_80172F0 call_sprite_load_playerObject_init_80172F0(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_playerObject_init_80172F0){ R4, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5; } call_sprite_loadAnimationData_result_playerObject_init_80172F0;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_playerObject_init_80172F0 call_sprite_loadAnimationData_playerObject_init_80172F0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_playerObject_init_80172F0){ R1, R2, R3, R4, R5 };
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_playerObject_init_80172F0(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_playerObject_init_80172F0(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r0, r1, r2, r4, r5, r6; AIAttackVars *r7; } call_battle_pickPaletteIndexForNavi_801002C_result_playerObject_init_80172F0;
/* register form: generated wrapper: battle_pickPaletteIndexForNavi_801002C has no typed C interface yet */
static inline call_battle_pickPaletteIndexForNavi_801002C_result_playerObject_init_80172F0 call_battle_pickPaletteIndexForNavi_801002C_playerObject_init_80172F0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickPaletteIndexForNavi_801002C);
    return (call_battle_pickPaletteIndexForNavi_801002C_result_playerObject_init_80172F0){ R0, R1, R2, R4, R5, R6, G(AIAttackVars, R7) };
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_playerObject_init_80172F0(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_playerObject_init_80172F0(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

typedef struct { u32 r2, r3; bool c, v; } call_sprite_setFlip_result_playerObject_init_80172F0;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_playerObject_init_80172F0 call_sprite_setFlip_playerObject_init_80172F0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_playerObject_init_80172F0){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void apply_status_tick_damage(BattleObject *battleObject);
/* generated wrapper: battle_applyStatusTickDamage_80142B0 calls its typed function apply_status_tick_damage directly (C values, no guest registers) */
static inline void call_battle_applyStatusTickDamage_80142B0(BattleObject *battleObject) {
    apply_status_tick_damage(battleObject);
}

typedef struct { u32 r0, r2, r3, r4; bool c, v; } call_object_createCollisionData_result_playerObject_init_80172F0;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result_playerObject_init_80172F0 call_object_createCollisionData(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result_playerObject_init_80172F0){ R0, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result call_object_freeMemory(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 no_custom_plus_status(void);
/* generated wrapper: battle_IsNoCustomPlusActive_80107C0 calls its typed function no_custom_plus_status directly (C values, no guest registers) */
static inline u32 call_battle_IsNoCustomPlusActive_80107C0(void) {
    return no_custom_plus_status();
}

typedef struct { u32 r2, r4, r6; AIAttackVars *r7; } call_object_setupCollisionData_result_playerObject_init_80172F0;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result_playerObject_init_80172F0 call_object_setupCollisionData(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result_playerObject_init_80172F0){ R2, R4, R6, G(AIAttackVars, R7) };
}

typedef struct { u32 r2, r6; } call_battleObject_initPlayerMaxHPFromStats_80141C8_result;
/* register form: generated wrapper: battleObject_initPlayerMaxHPFromStats_80141C8 has no typed C interface yet */
static inline call_battleObject_initPlayerMaxHPFromStats_80141C8_result call_battleObject_initPlayerMaxHPFromStats_80141C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_initPlayerMaxHPFromStats_80141C8);
    return (call_battleObject_initPlayerMaxHPFromStats_80141C8_result){ R2, R6 };
}

typedef struct { u32 r3, r4, r5, r6; AIAttackVars *r7; } call_battle_applyNaviStartupState_8013892_result;
/* register form: generated wrapper: battle_applyNaviStartupState_8013892 has no typed C interface yet */
static inline call_battle_applyNaviStartupState_8013892_result call_battle_applyNaviStartupState_8013892(u32 r2, BattleObject *r5, u32 r6, u32 r7) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_applyNaviStartupState_8013892);
    return (call_battle_applyNaviStartupState_8013892_result){ R3, R4, R5, R6, G(AIAttackVars, R7) };
}

typedef struct { u32 r2, r4, r6; } call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C_result_playerObject_init_80172F0;
/* register form: generated wrapper: battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C has no typed C interface yet */
static inline call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C_result_playerObject_init_80172F0 call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C_playerObject_init_80172F0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C);
    return (call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C_result_playerObject_init_80172F0){ R2, R4, R6 };
}

void set_object_text_id(BattleObject *battleObject, u32 textId);
/* generated wrapper: battle_setObjectTextId_8015B22 calls its typed function set_object_text_id directly (C values, no guest registers) */
static inline void call_battle_setObjectTextId_8015B22(u32 textId, BattleObject *battleObject) {
    set_object_text_id(battleObject, textId);
}

typedef struct { u32 r4, r5, r6; AIAttackVars *r7; u32 r8, r9, r10, r11, r12; } call_dispatchMode_8011268_result_playerObject_init_80172F0;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_dispatchMode_8011268_result_playerObject_init_80172F0 call_dispatchMode_8011268_playerObject_init_80172F0(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_dispatchMode_8011268_result_playerObject_init_80172F0){ R4, R5, R6, G(AIAttackVars, R7), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6; AIAttackVars *r7; u32 r8, r9, r10, r11, r12; } call_battle_beginTurnOpenProcess_80144C0_result_playerObject_init_80172F0;
/* register form: generated wrapper: battle_beginTurnOpenProcess_80144C0 has no typed C interface yet */
static inline call_battle_beginTurnOpenProcess_80144C0_result_playerObject_init_80172F0 call_battle_beginTurnOpenProcess_80144C0_playerObject_init_80172F0(u32 r4, u32 r5, u32 r6, AIAttackVars *r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_beginTurnOpenProcess_80144C0);
    return (call_battle_beginTurnOpenProcess_80144C0_result_playerObject_init_80172F0){ R3, R4, R5, R6, G(AIAttackVars, R7), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_battle_dispatchNaviBattleEffectHandler_8013E58_result;
/* register form: generated wrapper: battle_dispatchNaviBattleEffectHandler_8013E58 has no typed C interface yet */
static inline call_battle_dispatchNaviBattleEffectHandler_8013E58_result call_battle_dispatchNaviBattleEffectHandler_8013E58(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_dispatchNaviBattleEffectHandler_8013E58);
    return (call_battle_dispatchNaviBattleEffectHandler_8013E58_result){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r7; } call_battleObject_registerCustomArm_801DB84_result;
/* register form: generated wrapper: battleObject_registerCustomArm_801DB84 has no typed C interface yet */
static inline call_battleObject_registerCustomArm_801DB84_result call_battleObject_registerCustomArm_801DB84(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_registerCustomArm_801DB84);
    return (call_battleObject_registerCustomArm_801DB84_result){ R3, R4, R5, R7 };
}

AIStepDeltaX computeAIStepForwardDeltaX(u32 pairIndex, BattleObject *object);
typedef struct { u32 delta; u32 pairSecond; } call_battleObject_computeAIStepForwardDeltaX_8018856_result;
/* generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 calls its typed function computeAIStepForwardDeltaX directly (C values, no guest registers) */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result call_battleObject_computeAIStepForwardDeltaX_8018856(u32 pairIndex, BattleObject *object) {
    AIStepDeltaX result = computeAIStepForwardDeltaX(pairIndex, object);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result){ result.delta, result.pairSecond };
}

typedef struct { u32 r2, r3, r4, r6, r7; bool c, v; } call_battleObject_setCustomGaugeBarAnimate_801DC06_result;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result call_battleObject_setCustomGaugeBarAnimate_801DC06(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result){ R2, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_playerObject_init_80172F0(void) {
    return get_battle_effects_GetBattleEffects(G(Toolkit, A_eToolkit));
}

InvertResult battle_network_invert(u32 value, Toolkit *toolkit);
typedef struct { u32 result; u32 battle_state; u32 player_side; } call_battle_networkInvert_result;
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 value) {
    InvertResult result = battle_network_invert(value, &eToolkit);
    return (call_battle_networkInvert_result){ result.result, (u32)(uintptr_t)result.battle_state, result.player_side };
}

typedef struct { u32 r2, r3, r4, r6, r7; } call_releaseSlotByValue_801DC36_result_playerObject_init_80172F0;
/* register form: generated wrapper: releaseSlotByValue_801DC36 has no typed C interface yet */
static inline call_releaseSlotByValue_801DC36_result_playerObject_init_80172F0 call_releaseSlotByValue_801DC36_playerObject_init_80172F0(u32 r5) {
    R5 = r5;
    GUEST_CALL(releaseSlotByValue_801DC36);
    return (call_releaseSlotByValue_801DC36_result_playerObject_init_80172F0){ R2, R3, R4, R6, R7 };
}

typedef struct { u32 r1, r3; } call_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4_result;
/* register form: generated wrapper: battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4 has no typed C interface yet */
static inline call_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4_result call_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4);
    return (call_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4_result){ R1, R3 };
}

typedef struct { u32 r4; BattleObject *r5; AIAttackVars *r7; } call_spawnChargeShotChargeObject_80E0F02_result;
/* register form: generated wrapper: spawnChargeShotChargeObject_80E0F02 has no typed C interface yet */
static inline call_spawnChargeShotChargeObject_80E0F02_result call_spawnChargeShotChargeObject_80E0F02(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(spawnChargeShotChargeObject_80E0F02);
    return (call_spawnChargeShotChargeObject_80E0F02_result){ R4, G(BattleObject, R5), G(AIAttackVars, R7) };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchActorByTypeAndAIIdx_800F378_result;
/* register form: generated wrapper: battle_dispatchActorByTypeAndAIIdx_800F378 has no typed C interface yet */
static inline call_battle_dispatchActorByTypeAndAIIdx_800F378_result call_battle_dispatchActorByTypeAndAIIdx_800F378(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_dispatchActorByTypeAndAIIdx_800F378);
    return (call_battle_dispatchActorByTypeAndAIIdx_800F378_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_objectNameIdToPopupHandler_8010DD0_result_playerObject_init_80172F0;
/* register form: generated wrapper: battle_objectNameIdToPopupHandler_8010DD0 has no typed C interface yet */
static inline call_battle_objectNameIdToPopupHandler_8010DD0_result_playerObject_init_80172F0 call_battle_objectNameIdToPopupHandler_8010DD0_playerObject_init_80172F0(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_objectNameIdToPopupHandler_8010DD0);
    return (call_battle_objectNameIdToPopupHandler_8010DD0_result_playerObject_init_80172F0){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void setup_alliance_entry_kind3(BattleObject *battle);
/* generated wrapper: battle_setupAllianceEntryKind3_802DFC8 calls its typed function setup_alliance_entry_kind3 directly (C values, no guest registers) */
static inline void call_battle_setupAllianceEntryKind3_802DFC8(BattleObject *battle) {
    setup_alliance_entry_kind3(battle);
}

void navi_stat_damage_tick(BattleObject *object, BattleObject *object_addr);
/* generated wrapper: battle_applyNaviStatDamageTick_8013FF8 calls its typed function navi_stat_damage_tick directly (C values, no guest registers) */
static inline void call_battle_applyNaviStatDamageTick_8013FF8(BattleObject *r5) {
    navi_stat_damage_tick(r5, r5);
}

#define NAVI_STAT_17             0x17
#define NAVI_STAT_29             0x29
#define NAVI_STAT_2C             0x2c
#define PLAYER_SPRITE_LOAD_FLAGS 0x80
#define BATTLE_EFFECT_BIT_8      8
#define AI_DATA_CHARGE_OBJECT    0x58

/* register form: the callee can leave r1 unchanged and its r1 is then handed to the charge
 * object spawn, but the generated wrapper has no parameter to supply the incoming r1. */
static call_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4_result
enable_nonstandard_board_flag(u32 incoming_r1, u32 obj) {
    R1 = incoming_r1;
    return call_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(obj);
}

/* First-frame setup of a player battle object: loads the navi's sprite and palette,
 * creates its collision data, applies its navi stats and startup effects, then moves
 * the object to the update state. If no collision data is available, frees the object.
 *
 * r4, r6, r7 and r8 follow the values the callees leave behind, because later callees
 * take them as arguments. Returns the final object pointer. */
static u32 init_player_object(u32 r4, BattleObject *obj, AIAttackVars *r7, u32 r8) {
    call_battle_dispatchActorHandlerByType_800F35C_result handler =
        call_battle_dispatchActorHandlerByType_800F35C(r4, (u32)(uintptr_t)obj, (u32)(uintptr_t)r7, r8);
    obj = G(BattleObject, handler.r5);
    r7 = handler.r7;
    r8 = handler.r8;

    /* Copy navi stat 0x17 into stat 0x2c. */
    u32 alliance = obj->Alliance;
    u32 stat17 = call_GetBattleNaviStatsByte_playerObject_init_80172F0(alliance, NAVI_STAT_17);
    r7 = call_SetBattleNaviStatsByte_AllianceFromBattleObject_playerObject_init_80172F0(NAVI_STAT_2C, stat17, (u32)(uintptr_t)obj).r7;

    r4 = (u32)(uintptr_t)obj->AIDataPtr;

    /* Load the sprite chosen by stats 0x29 and 0x2c. */
    u32 stat2c = call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerObject_init_80172F0(NAVI_STAT_2C, obj).r0;
    u32 stat29 = call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerObject_init_80172F0(NAVI_STAT_29, obj).r0;
    call_chip_class_lookup_800FC9E_result_playerObject_init_80172F0 sprite_id = call_chip_class_lookup_800FC9E_playerObject_init_80172F0(stat29, stat2c);

    call_sprite_load_result_playerObject_init_80172F0 loaded =
        call_sprite_load_playerObject_init_80172F0(PLAYER_SPRITE_LOAD_FLAGS, sprite_id.value, sprite_id.result, (u32)(uintptr_t)obj);
    r4 = loaded.r4;
    obj = G(BattleObject, loaded.r5);

    call_sprite_loadAnimationData_result_playerObject_init_80172F0 anim = call_sprite_loadAnimationData_playerObject_init_80172F0((u32)(uintptr_t)obj);
    r4 = anim.r4;
    obj = G(BattleObject, anim.r5);
    call_sprite_hasShadow_playerObject_init_80172F0(((ObjectHeader *)obj));
    obj->CurAnim = 0;
    obj->CurAnim = 0;
    call_sprite_setAnimation_playerObject_init_80172F0(0, ((ObjectHeader *)obj));
    anim = call_sprite_loadAnimationData_playerObject_init_80172F0((u32)(uintptr_t)obj);
    r4 = anim.r4;
    obj = G(BattleObject, anim.r5);

    call_battle_pickPaletteIndexForNavi_801002C_result_playerObject_init_80172F0 palette =
        call_battle_pickPaletteIndexForNavi_801002C_playerObject_init_80172F0((u32)(uintptr_t)obj);
    r4 = palette.r4;
    obj = G(BattleObject, palette.r5);
    r7 = palette.r7;
    call_sprite_setPalette_playerObject_init_80172F0(palette.r0, ((ObjectHeader *)obj));
    u32 flip = call_object_getFlip_playerObject_init_80172F0(obj);
    call_sprite_setFlip_playerObject_init_80172F0(flip, (u32)(uintptr_t)obj);

    call_battle_applyStatusTickDamage_80142B0(obj);

    call_object_createCollisionData_result_playerObject_init_80172F0 collision = call_object_createCollisionData((u32)(uintptr_t)obj);
    r4 = collision.r4;
    if (collision.r0 == 0)
        return call_object_freeMemory((u32)(uintptr_t)obj).r5;

    u32 custom_plus = call_battle_IsNoCustomPlusActive_80107C0();
    call_object_setupCollisionData_result_playerObject_init_80172F0 setup =
        call_object_setupCollisionData(collision.r0, 1, 2, custom_plus, (u32)(uintptr_t)obj);
    r4 = setup.r4;
    r7 = setup.r7;

    call_battleObject_initPlayerMaxHPFromStats_80141C8_result max_hp =
        call_battleObject_initPlayerMaxHPFromStats_80141C8((u32)(uintptr_t)obj);

    call_battle_applyNaviStartupState_8013892_result startup =
        call_battle_applyNaviStartupState_8013892(max_hp.r2, obj, max_hp.r6, (u32)(uintptr_t)r7);
    r4 = startup.r4;
    obj = G(BattleObject, startup.r5);
    r7 = startup.r7;

    r4 = call_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C_playerObject_init_80172F0((u32)(uintptr_t)obj).r4;

    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerObject_init_80172F0(NAVI_STAT_29, obj).r0 == 0) {
        u32 text_id = call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerObject_init_80172F0(NAVI_STAT_2C, obj).r0;
        call_battle_setObjectTextId_8015B22(text_id, obj);
    }

    alliance = obj->Alliance;
    u32 mode = call_GetBattleNaviStatsByte_playerObject_init_80172F0(alliance, NAVI_STAT_2C);
    call_dispatchMode_8011268_result_playerObject_init_80172F0 dispatched =
        call_dispatchMode_8011268_playerObject_init_80172F0(mode, startup.r3, (u32)(uintptr_t)obj);
    r4 = dispatched.r4;
    obj = G(BattleObject, dispatched.r5);
    r7 = dispatched.r7;

    call_battle_beginTurnOpenProcess_80144C0_result_playerObject_init_80172F0 turn =
        call_battle_beginTurnOpenProcess_80144C0_playerObject_init_80172F0(r4, (u32)(uintptr_t)obj, dispatched.r6, r7);
    r4 = turn.r4;
    obj = G(BattleObject, turn.r5);
    r7 = turn.r7;
    r8 = turn.r8;

    call_battle_dispatchNaviBattleEffectHandler_8013E58_result effect =
        call_battle_dispatchNaviBattleEffectHandler_8013E58(obj);
    r4 = effect.r4;
    obj = G(BattleObject, effect.r5);
    r8 = effect.r8;

    call_battleObject_registerCustomArm_801DB84_result arm =
        call_battleObject_registerCustomArm_801DB84((u32)(uintptr_t)obj);
    r4 = arm.r4;
    obj = G(BattleObject, arm.r5);

    call_battleObject_computeAIStepForwardDeltaX_8018856_result step =
        call_battleObject_computeAIStepForwardDeltaX_8018856(3, obj);
    call_battleObject_setCustomGaugeBarAnimate_801DC06_result gauge =
        call_battleObject_setCustomGaugeBarAnimate_801DC06(step.delta, 0 - step.pairSecond, (u32)(uintptr_t)obj);
    r4 = gauge.r4;

    /* r1 and r2 end up as parameters of the charge object spawned below. */
    u32 r1 = BATTLE_EFFECT_BIT_8;
    u32 r2 = gauge.r2;
    if (call_GetBattleEffects_playerObject_init_80172F0() & BATTLE_EFFECT_BIT_8) {
        call_battle_networkInvert_result inverted =
            call_battle_networkInvert(obj->Alliance);
        r1 = inverted.battle_state;
        r2 = inverted.player_side;
        if (inverted.result != 0) {
            call_releaseSlotByValue_801DC36_result_playerObject_init_80172F0 released = call_releaseSlotByValue_801DC36_playerObject_init_80172F0((u32)(uintptr_t)obj);
            r2 = released.r2;
            r4 = released.r4;
        }
    }

    call_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4_result board =
        enable_nonstandard_board_flag(r1, (u32)(uintptr_t)obj);

    call_spawnChargeShotChargeObject_80E0F02_result charge =
        call_spawnChargeShotChargeObject_80E0F02(board.r1, r2, board.r3, r4, (u32)(uintptr_t)obj,
                                                 r4 + AI_DATA_CHARGE_OBJECT);
    r4 = charge.r4;
    obj = charge.r5;
    r7 = charge.r7;

    call_battle_dispatchActorByTypeAndAIIdx_800F378_result actor =
        call_battle_dispatchActorByTypeAndAIIdx_800F378(r4, (u32)(uintptr_t)obj, (u32)(uintptr_t)r7, r8);
    obj = G(BattleObject, actor.r5);

    alliance = obj->Alliance;
    if (call_GetBattleNaviStatsByte_playerObject_init_80172F0(alliance, NAVI_STAT_2C) == 0)
        obj = G(BattleObject, call_battle_objectNameIdToPopupHandler_8010DD0_playerObject_init_80172F0(actor.r3, (u32)(uintptr_t)obj).r5);

    call_battle_setupAllianceEntryKind3_802DFC8(obj);
    call_battle_applyNaviStatDamageTick_8013FF8(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (u32)(uintptr_t)obj;
}

/* playerObject_init_80172F0(r4, r5 = battle object, r7, r8) -> r5; r4 and r7 preserved */
Next playerObject_init_80172F0(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    R5 = init_player_object(R4, G(BattleObject, R5), G(AIAttackVars, R7), R8);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_flashWhiteAndDispatchPhase_80173F4 ── */
/* Phase handler addresses in off_801740C, including the Thumb bit. */
#define PHASE_HANDLER_00 0x0801741Du /* battle_destroyBattleObject_801741C + 1 */
#define PHASE_HANDLER_04 0x0801746Fu /* battleObject_beginDestructionSequence_801746E + 1 */
#define PHASE_HANDLER_08 0x080174ABu /* battle_objectTickTimerAndSetPhaseC_80174AA + 1 */
#define PHASE_HANDLER_0C 0x080174BFu /* battle_tickIntroState_80174BE + 1 */

enum {
    PHASE_00 = 0x0,
    PHASE_04 = 0x4,
    PHASE_08 = 0x8,
    PHASE_0C = 0xC,
};

/* register form: calls sprite_forceWhitePalette outside this file, which has no typed C interface yet */
static void force_white_palette(void) {
    GUEST_CALL(sprite_forceWhitePalette);
}

/* register form: calls battle_destroyBattleObject_801741C outside this file, which has no typed C interface yet.
 * The original loads the chosen handler's address into r1 before jumping to it, and a
 * handler may leave r1 untouched, so r1 must carry that address into the call. */
static void run_phase_00(u32 phase) {
    R0 = phase;
    R1 = PHASE_HANDLER_00;
    GUEST_CALL(battle_destroyBattleObject_801741C);
}

/* register form: calls battleObject_beginDestructionSequence_801746E outside this file, which has no typed C interface yet.
 * The original loads the chosen handler's address into r1 before jumping to it, and a
 * handler may leave r1 untouched, so r1 must carry that address into the call. */
static void run_phase_04(u32 phase) {
    R0 = phase;
    R1 = PHASE_HANDLER_04;
    GUEST_CALL(battleObject_beginDestructionSequence_801746E);
}

/* register form: calls battle_objectTickTimerAndSetPhaseC_80174AA outside this file, which has no typed C interface yet.
 * The original loads the chosen handler's address into r1 before jumping to it, and a
 * handler may leave r1 untouched, so r1 must carry that address into the call. */
static void run_phase_08(u32 phase) {
    R0 = phase;
    R1 = PHASE_HANDLER_08;
    GUEST_CALL(battle_objectTickTimerAndSetPhaseC_80174AA);
}

/* register form: calls battle_tickIntroState_80174BE outside this file, which has no typed C interface yet.
 * The original loads the chosen handler's address into r1 before jumping to it, and a
 * handler may leave r1 untouched, so r1 must carry that address into the call. */
static void run_phase_0C(u32 phase) {
    R0 = phase;
    R1 = PHASE_HANDLER_0C;
    GUEST_CALL(battle_tickIntroState_80174BE);
}

/* Flash the battle object white, then run its current phase handler. */
static void flash_white_then_run_phase(BattleObject *obj) {
    force_white_palette();

    /* CurPhase is a byte offset into the phase handler table. */
    u8 phase = obj->CurPhase;
    switch (phase) {
    case PHASE_00:
        run_phase_00(phase);
        break;
    case PHASE_04:
        run_phase_04(phase);
        break;
    case PHASE_08:
        run_phase_08(phase);
        break;
    case PHASE_0C:
        run_phase_0C(phase);
        break;
    }
}

Next battleObject_flashWhiteAndDispatchPhase_80173F4(void) {
    flash_white_then_run_phase(G(BattleObject, R5));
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
static inline void call_battle_resetCollisionState_80101C4_battle_destroyBattleObject_801741C(BattleObject *battleObject_addr) {
    battle_resetCollisionState(battleObject_addr);
}

void clear_pwr_atk_state(BattleObject *battle_object);
/* generated wrapper: battleObject_clearPwrAtkState_8012EA8 calls its typed function clear_pwr_atk_state directly (C values, no guest registers) */
static inline void call_battleObject_clearPwrAtkState_8012EA8_battle_destroyBattleObject_801741C(BattleObject *battle_object) {
    clear_pwr_atk_state(battle_object);
}

typedef struct { u32 r2, r3, r4, r6, r7; } call_releaseSlotByValue_801DC36_result;
/* register form: generated wrapper: releaseSlotByValue_801DC36 has no typed C interface yet */
static inline call_releaseSlotByValue_801DC36_result call_releaseSlotByValue_801DC36(u32 r5) {
    R5 = r5;
    GUEST_CALL(releaseSlotByValue_801DC36);
    return (call_releaseSlotByValue_801DC36_result){ R2, R3, R4, R6, R7 };
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_destroyBattleObject_801741C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_battle_destroyBattleObject_801741C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battle_destroyBattleObject_801741C(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void clear_AI_data_and_barrier(BattleObject *battleObject_addr);
/* generated wrapper: battle_clearAIDataAndBarrier_801A7F4 calls its typed function clear_AI_data_and_barrier directly (C values, no guest registers) */
static inline void call_battle_clearAIDataAndBarrier_801A7F4(BattleObject *battleObject_addr) {
    clear_AI_data_and_barrier(battleObject_addr);
}

u32 remove_actor_from_battle(BattleObject *battle_object_addr, Toolkit *toolkit_addr);
/* generated wrapper: relatedToIsBattleOver_800A11C calls its typed function remove_actor_from_battle directly (C values, no guest registers) */
static inline void call_relatedToIsBattleOver_800A11C(BattleObject *battle_object_addr) {
    remove_actor_from_battle(battle_object_addr, &eToolkit);
}

DispatchDestroyResult dispatch_destroy_events(u32 dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C(u32 dispatch_state) {
    dispatch_destroy_events(dispatch_state);
}

/* Tear down a battle object: clear its collision and attack state, release its
 * panel reservation and AI link, then fire its destroy events. */
static void destroy_battle_object(BattleObject *object) {
    call_object_clearCollisionRegion(object);
    call_battle_ClearObjectCollisionResult_801A5E2(object);
    call_battle_resetCollisionState_80101C4_battle_destroyBattleObject_801741C(object);
    call_battleObject_clearPwrAtkState_8012EA8_battle_destroyBattleObject_801741C(object);
    call_releaseSlotByValue_801DC36((u32)(uintptr_t)object);

    /* No chips held, and no chip selected (-1 stored as a halfword). */
    object->ChipsHeld = 0;
    object->Chip = 0xFFFF;

    /* Apply the object's flip to its sprite, then release its future panel reservation. */
    u32 flip = call_object_getFlip_battle_destroyBattleObject_801741C(object);
    call_sprite_setFlip_battle_destroyBattleObject_801741C(flip, (u32)(uintptr_t)object);
    u32 panel_x = object->FuturePanelX;
    u32 panel_y = object->FuturePanelY;
    call_object_removePanelReserve_battle_destroyBattleObject_801741C(panel_x, panel_y, (u32)(uintptr_t)object);
    call_battle_clearAIDataAndBarrier_801A7F4(object);

    /* Unlink the subordinate AI object, if one is set. */
    AIData *ai_data = object->AIDataPtr;
    if (ai_data->SubordinateAIObjectPtr != 0)
        ai_data->SubordinateAIObjectPtr = NULL;

    /* Param2 is 0: also run the battle-over check. */
    if (object->Param2 < 1)
        call_relatedToIsBattleOver_800A11C(object);

    call_battle_dispatchDestroyEvents_802EF5C((u32)(uintptr_t)object);
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* battle_destroyBattleObject_801741C: r5 = object; no results written here. */
Next battle_destroyBattleObject_801741C(void) {
    destroy_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beginDestructionSequence_801746E ── */
/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet */
static bool battle_time_stopped(void) {
    GUEST_CALL(battle_isTimeStop);
    return !ZERO_FLAG();          /* the original skips the whole sequence when the result is nonzero */
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet.
 * The AI data pointer is still in r1 at this call in the original, so it is passed along. */
static void play_sound_effect_sub_801746E(u32 id, u32 ai) {
    R0 = id;
    R1 = ai;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls spawn_t1_0x0_EffectObject outside this file, which has no typed C interface yet.
 * The original calls it twice back to back; the second call reuses whatever register state the
 * first one left behind, so both calls sit side by side here. */
static void spawn_effect_object_pair(u32 source, u32 x, u32 y, u32 z) {
    R0 = source;
    R1 = x;
    R2 = y;
    R3 = z;
    R4 = 3;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    GUEST_CALL(spawn_t1_0x0_EffectObject);
}

/* Start the object's destruction sequence: switch it to animation 2 and let the animator run
 * again, unlink its paired object, clear the AI scratch fields, play sound 0x6C, spawn the
 * effect-object pair at its position and arm the 21-frame countdown into phase 8.
 * Nothing happens while time stop is active. */
static void begin_destruction_sequence(BattleObject *obj) {
    if (battle_time_stopped())
        return;

    obj->CurAnim = CUR_ANIM_SETTLE;
    obj->RelatedObject1Ptr = NULL;
    obj->PreventAnim = 0;

    AIData *ai = obj->AIDataPtr;
    ai->AIScriptOffset = 0;
    ai->TempAttackObjectPtr = NULL;

    play_sound_effect_sub_801746E(0x6C, (uintptr_t)ai);

    /* the spawner takes the object's position words at +0x34 plus a pointer just past them */
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;
    spawn_effect_object_pair((u32)(uintptr_t)obj + 0x40, x, y, z);

    obj->Timer = 0x15;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
}

/* battleObject_beginDestructionSequence_801746E(r5 = battle object) -> r1 (left as the last callee returned it), r5/r10 unchanged */
Next battleObject_beginDestructionSequence_801746E(void) {
    begin_destruction_sequence(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectTickTimerAndSetPhaseC_80174AA ── */
/* Battle object phase that a timer expiry moves the object into. The phase's
 * game meaning is not named yet, so the name only says what the code does. */
enum { BATTLE_PHASE_ON_TIMER_EXPIRY = 0xC };

/* Count down an object's timer by one. When it reaches zero, clear the timer
 * and move the object to the timer-expiry phase. */
static void tick_object_timer_and_set_phase_c(BattleObject *obj) {
    u16 remaining_frames = --obj->Timer;
    if (remaining_frames != 0)
        return;
    obj->Timer = 0;
    obj->CurPhaseAndPhaseInitialized = BATTLE_PHASE_ON_TIMER_EXPIRY;
}

/* battle_objectTickTimerAndSetPhaseC_80174AA: r5 = object pointer */
Next battle_objectTickTimerAndSetPhaseC_80174AA(void) {
    tick_object_timer_and_set_phase_c(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickIntroState_80174BE ── */
/* register form: calls sprite_setMosaicSize outside this file, which has no typed C interface yet
 * (original sets both r0 and r1 to the halved timer before the call) */
static void call_sprite_setMosaicSize(u32 half) {
    R0 = half;
    R1 = half;
    GUEST_CALL(sprite_setMosaicSize);
}

/* register form: calls sprite_setAlpha_8002c7a outside this file, which has no typed C interface yet */
u32 call_sprite_setAlpha(u32 alpha) {
    R0 = alpha;
    GUEST_CALL(sprite_setAlpha_8002c7a);
    return R0;
}

/* register form: calls sprite_clearMosaic outside this file, which has no typed C interface yet */
static void call_sprite_clearMosaic(void) {
    GUEST_CALL(sprite_clearMosaic);
}

/* register form: calls sprite_disableAlpha outside this file, which has no typed C interface yet */
void call_sprite_disableAlpha(void) {
    GUEST_CALL(sprite_disableAlpha);
}

/* register form: calls battle_ClearAllianceTargetSlotIfSelf_802CDD0 outside this file, which has no typed C interface yet */
static void call_battle_ClearAllianceTargetSlotIfSelf(void) {
    GUEST_CALL(battle_ClearAllianceTargetSlotIfSelf_802CDD0);
}

/* register form: calls battle_getObjectNameID_8011020 outside this file, which has no typed C interface yet */
static void call_battle_getObjectNameID(void) {
    GUEST_CALL(battle_getObjectNameID_8011020);
}

enum {
    INTRO_DURATION_FRAMES = 0x20,
    INTRO_INITIAL_ALPHA = 0x10,
    INTRO_ALIVE_FLAG = 2,
    INTRO_PHASE_INITIALIZED = 8
};

typedef struct {
    u32 value;
    u32 comparisonLeft;
    u32 comparisonRight;
} IntroResult;

/* Advance the sprite's intro effects until the battle object is ready. */
static IntroResult tick_intro(BattleObject *object) {
    u32 timer = object->Timer + 1;
    object->Timer = timer;

    if (timer == INTRO_DURATION_FRAMES) {
        call_sprite_clearMosaic();
        call_sprite_disableAlpha();
        call_battle_ClearAllianceTargetSlotIfSelf();
        object->Flags &= ~INTRO_ALIVE_FLAG;

        call_battle_getObjectNameID();
        object->CurStateActionPhaseAndPhaseInitialized = INTRO_PHASE_INITIALIZED;

        return (IntroResult){
            INTRO_PHASE_INITIALIZED,
            timer,
            INTRO_DURATION_FRAMES
        };
    }

    /* Increase the mosaic size and reduce alpha every other frame. */
    u32 mosaicSize = timer >> 1;
    call_sprite_setMosaicSize(mosaicSize);
    u32 blendResult = call_sprite_setAlpha(INTRO_INITIAL_ALPHA - mosaicSize);

    return (IntroResult){
        blendResult,
        0,
        mosaicSize - INTRO_INITIAL_ALPHA
    };
}

Next battle_tickIntroState_80174BE(void) {
    IntroResult result = tick_intro(G(BattleObject, R5));
    R0 = result.value;
    SET_FLAGS_CMP(result.comparisonLeft, result.comparisonRight);
    RETURN_TO_CALLER();
}

/* ── battleObject_actionFlinch_80174FE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_ai_dispatchByTypeAndIndex_800F3E8_result;
/* register form: generated wrapper: ai_dispatchByTypeAndIndex_800F3E8 has no typed C interface yet */
static inline call_ai_dispatchByTypeAndIndex_800F3E8_result call_ai_dispatchByTypeAndIndex_800F3E8(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(ai_dispatchByTypeAndIndex_800F3E8);
    return (call_ai_dispatchByTypeAndIndex_800F3E8_result){ R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_battleObject_actionFlinch_80174FE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r3; } call_battle_object_clearFlagsAndCollisionCounter_801A284_result;
/* register form: generated wrapper: battle_object_clearFlagsAndCollisionCounter_801A284 has no typed C interface yet */
static inline call_battle_object_clearFlagsAndCollisionCounter_801A284_result call_battle_object_clearFlagsAndCollisionCounter_801A284(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_object_clearFlagsAndCollisionCounter_801A284);
    return (call_battle_object_clearFlagsAndCollisionCounter_801A284_result){ R3 };
}

typedef struct { u32 r3; } call_battleObject_clearHitFlags_801A29A_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: battleObject_clearHitFlags_801A29A has no typed C interface yet */
static inline call_battleObject_clearHitFlags_801A29A_result_battleObject_actionFlinch_80174FE call_battleObject_clearHitFlags_801A29A_battleObject_actionFlinch_80174FE(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearHitFlags_801A29A);
    return (call_battleObject_clearHitFlags_801A29A_result_battleObject_actionFlinch_80174FE){ R3 };
}

/* register form: generated wrapper: battleObject_resetCollisionState_801A2B0 has no typed C interface yet */
static inline void call_battleObject_resetCollisionState_801A2B0_battleObject_actionFlinch_80174FE(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_resetCollisionState_801A2B0);
}

typedef struct { u32 r2; } call_battle_resetCollisionState_80101C4_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: battle_resetCollisionState_80101C4 has no typed C interface yet */
static inline call_battle_resetCollisionState_80101C4_result_battleObject_actionFlinch_80174FE call_battle_resetCollisionState_80101C4_battleObject_actionFlinch_80174FE(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetCollisionState_80101C4);
    return (call_battle_resetCollisionState_80101C4_result_battleObject_actionFlinch_80174FE){ R2 };
}

typedef struct { u32 r3; } call_ClearAIDataUnk0x48Flag_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_battleObject_actionFlinch_80174FE call_ClearAIDataUnk0x48Flag_battleObject_actionFlinch_80174FE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_battleObject_actionFlinch_80174FE){ R3 };
}

typedef struct { u32 r2; } call_object_clearFlag_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_battleObject_actionFlinch_80174FE call_object_clearFlag_battleObject_actionFlinch_80174FE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_battleObject_actionFlinch_80174FE){ R2 };
}

typedef struct { u32 r3; } call_battleObject_clearPwrAtkState_8012EA8_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: battleObject_clearPwrAtkState_8012EA8 has no typed C interface yet */
static inline call_battleObject_clearPwrAtkState_8012EA8_result_battleObject_actionFlinch_80174FE call_battleObject_clearPwrAtkState_8012EA8_battleObject_actionFlinch_80174FE(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearPwrAtkState_8012EA8);
    return (call_battleObject_clearPwrAtkState_8012EA8_result_battleObject_actionFlinch_80174FE){ R3 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_actionFlinch_80174FE(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battleObject_actionFlinch_80174FE call_object_removePanelReserve_battleObject_actionFlinch_80174FE(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battleObject_actionFlinch_80174FE){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_actionFlinch_80174FE(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r3, r4, r6; } call_object_updateCollisionPanels_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_actionFlinch_80174FE call_object_updateCollisionPanels_battleObject_actionFlinch_80174FE(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_actionFlinch_80174FE){ R3, R4, R6 };
}

typedef struct { u32 r2, r3; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battle_RunObjectActorEndHandler_8011450_result;
/* register form: generated wrapper: battle_RunObjectActorEndHandler_8011450 has no typed C interface yet */
static inline call_battle_RunObjectActorEndHandler_8011450_result call_battle_RunObjectActorEndHandler_8011450(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_RunObjectActorEndHandler_8011450);
    return (call_battle_RunObjectActorEndHandler_8011450_result){ R2, R3, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_actionFlinch_80174FE call_object_getFlip_battleObject_actionFlinch_80174FE(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_actionFlinch_80174FE){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_battleObject_actionFlinch_80174FE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r3; } call_tableAddSaturatedByte_800AB46_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: tableAddSaturatedByte_800AB46 has no typed C interface yet */
static inline call_tableAddSaturatedByte_800AB46_result_battleObject_actionFlinch_80174FE call_tableAddSaturatedByte_800AB46_battleObject_actionFlinch_80174FE(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
    return (call_tableAddSaturatedByte_800AB46_result_battleObject_actionFlinch_80174FE){ R3 };
}

typedef struct { u32 r1, r3; } call_ClearAIData_Unk_44_Flag_result_battleObject_actionFlinch_80174FE;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_battleObject_actionFlinch_80174FE call_ClearAIData_Unk_44_Flag_battleObject_actionFlinch_80174FE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_battleObject_actionFlinch_80174FE){ R1, R3 };
}

enum {
    FLINCH_FLAGS = 0x400400,
    FLINCH_KEEP_POSITION = 0x1000,
    FLINCH_TIMER_START = 23
};

/* Interrupt the current attack and start the flinch animation. */
static BattleObject *begin_flinch(u32 aiContext, BattleObject *object, u32 actor, u32 actorData) {
    object = call_ai_dispatchByTypeAndIndex_800F3E8(aiContext, (u32)(uintptr_t)object, actor, actorData).r5;

    call_object_setFlag1_battleObject_actionFlinch_80174FE(FLINCH_FLAGS, (u32)(uintptr_t)object);
    call_battle_object_clearFlagsAndCollisionCounter_801A284((u32)(uintptr_t)object);
    call_battleObject_clearHitFlags_801A29A_battleObject_actionFlinch_80174FE((u32)(uintptr_t)object);
    call_battleObject_resetCollisionState_801A2B0_battleObject_actionFlinch_80174FE((u32)(uintptr_t)object);
    call_battle_resetCollisionState_80101C4_battleObject_actionFlinch_80174FE((u32)(uintptr_t)object);
    call_ClearAIDataUnk0x48Flag_battleObject_actionFlinch_80174FE(0x20005F, (u32)(uintptr_t)object);
    call_object_clearFlag_battleObject_actionFlinch_80174FE(0x100041, (u32)(uintptr_t)object);
    call_battleObject_clearPwrAtkState_8012EA8_battleObject_actionFlinch_80174FE((u32)(uintptr_t)object);

    /* Snap to the destination panel and release its reservation. */
    if (!(call_object_getFlag_battleObject_actionFlinch_80174FE((u32)(uintptr_t)object) & FLINCH_KEEP_POSITION)) {
        u8 panelX = object->FuturePanelX;
        object->PanelX = panelX;
        u8 panelY = object->FuturePanelY;
        object->PanelY = panelY;

        call_object_removePanelReserve_battleObject_actionFlinch_80174FE(panelX, panelY, (u32)(uintptr_t)object);
        call_object_setCoordinatesFromPanels_battleObject_actionFlinch_80174FE((u32)(uintptr_t)object);
        call_object_updateCollisionPanels_battleObject_actionFlinch_80174FE((u32)(uintptr_t)object);
        object->ZCoord = 0;
    }

    object->CurAnim = 1;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    object = call_battle_RunObjectActorEndHandler_8011450((u32)(uintptr_t)object).r5;
    call_sprite_setFlip_battleObject_actionFlinch_80174FE(call_object_getFlip_battleObject_actionFlinch_80174FE((u32)(uintptr_t)object).r0, (u32)(uintptr_t)object);

    /* Detach the interrupted attack's objects. */
    object->RelatedObject1Ptr = NULL;
    AIData *aiData = G(AIData, G(BattleObject, object)->AIDataPtr);
    aiData->TempAttackObjectPtr = NULL;

    call_tableAddSaturatedByte_800AB46_battleObject_actionFlinch_80174FE(object->Alliance, 3, 1);
    object->Timer = FLINCH_TIMER_START;
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    return object;
}

/* Return the timer before decrement so the caller can reproduce the subtraction flags. */
static u32 update_flinch(u32 aiContext, BattleObject *object, u32 actor, u32 actorData) {
    if (!object->PhaseInitialized)
        object = begin_flinch(aiContext, object, actor, actorData);

    /* Count the initialization frame and finish when the timer underflows. */
    u32 timer = object->Timer;
    object->Timer = timer - 1;

    if (timer == 0) {
        call_object_clearFlag_battleObject_actionFlinch_80174FE(FLINCH_FLAGS, (uintptr_t)object);
        call_ClearAIData_Unk_44_Flag_battleObject_actionFlinch_80174FE(0x1000043F, (uintptr_t)object);
        object->CurAnim = 0;
        object->CurAction = CUR_ACTION_DELAY_WAIT;
        object->CurPhaseAndPhaseInitialized = 0;
    }

    return timer;
}

Next battleObject_actionFlinch_80174FE(void) {
    u32 timer = update_flinch(R4, G(BattleObject, R5), R7, R8);
    SET_FLAGS_CMP(timer, 1);
    RETURN_TO_CALLER();
}

/* ── battleObject_actionParalyze_80175B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchActorAIByTypeAndAIIdx_800F394_result;
/* register form: generated wrapper: battle_dispatchActorAIByTypeAndAIIdx_800F394 has no typed C interface yet */
static inline call_battle_dispatchActorAIByTypeAndAIIdx_800F394_result call_battle_dispatchActorAIByTypeAndAIIdx_800F394(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_dispatchActorAIByTypeAndAIIdx_800F394);
    return (call_battle_dispatchActorAIByTypeAndAIIdx_800F394_result){ R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_battleObject_actionParalyze_80175B8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r1, r2; } call_object_clearFlag_result_battleObject_actionParalyze_80175B8;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_battleObject_actionParalyze_80175B8 call_object_clearFlag_battleObject_actionParalyze_80175B8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_battleObject_actionParalyze_80175B8){ R1, R2 };
}

typedef struct { u32 r2; } call_battle_resetCollisionState_80101C4_result_battleObject_actionParalyze_80175B8;
/* register form: generated wrapper: battle_resetCollisionState_80101C4 has no typed C interface yet */
static inline call_battle_resetCollisionState_80101C4_result_battleObject_actionParalyze_80175B8 call_battle_resetCollisionState_80101C4_battleObject_actionParalyze_80175B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetCollisionState_80101C4);
    return (call_battle_resetCollisionState_80101C4_result_battleObject_actionParalyze_80175B8){ R2 };
}

/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline void call_ClearAIDataUnk0x48Flag_battleObject_actionParalyze_80175B8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
}

typedef struct { u32 r3; } call_battleObject_clearPwrAtkState_8012EA8_result;
/* register form: generated wrapper: battleObject_clearPwrAtkState_8012EA8 has no typed C interface yet */
static inline call_battleObject_clearPwrAtkState_8012EA8_result call_battleObject_clearPwrAtkState_8012EA8_battleObject_actionParalyze_80175B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearPwrAtkState_8012EA8);
    return (call_battleObject_clearPwrAtkState_8012EA8_result){ R3 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_actionParalyze_80175B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_battleObject_actionParalyze_80175B8;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battleObject_actionParalyze_80175B8 call_object_removePanelReserve_battleObject_actionParalyze_80175B8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battleObject_actionParalyze_80175B8){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_actionParalyze_80175B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_battleObject_actionParalyze_80175B8;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_actionParalyze_80175B8 call_object_updateCollisionPanels_battleObject_actionParalyze_80175B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_actionParalyze_80175B8){ R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_actionParalyze_80175B8;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_actionParalyze_80175B8 call_object_getFlip_battleObject_actionParalyze_80175B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_actionParalyze_80175B8){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_battleObject_actionParalyze_80175B8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r3; bool v; } call_tableAddSaturatedByte_800AB46_result_battleObject_actionParalyze_80175B8;
/* register form: generated wrapper: tableAddSaturatedByte_800AB46 has no typed C interface yet */
static inline call_tableAddSaturatedByte_800AB46_result_battleObject_actionParalyze_80175B8 call_tableAddSaturatedByte_800AB46_battleObject_actionParalyze_80175B8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
    return (call_tableAddSaturatedByte_800AB46_result_battleObject_actionParalyze_80175B8){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_ClearAIData_Unk_44_Flag_result_battleObject_actionParalyze_80175B8;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_battleObject_actionParalyze_80175B8 call_ClearAIData_Unk_44_Flag_battleObject_actionParalyze_80175B8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_battleObject_actionParalyze_80175B8){ R3 };
}

enum {
    PARALYZE_FLAG = 0x800,
    PARALYZE_ACTION_FLAG = 0x400000,
    PARALYZE_TIMER_OFFSET = 0x1C
};

static BattleObject *begin_paralysis(u32 actorContext, BattleObject *object, u32 aiContext, u32 battleContext) {
    object = call_battle_dispatchActorAIByTypeAndAIIdx_800F394(
        actorContext, (u32)(uintptr_t)object, aiContext, battleContext).r5;

    call_object_setFlag1_battleObject_actionParalyze_80175B8(PARALYZE_ACTION_FLAG, (u32)(uintptr_t)object);
    call_object_clearFlag_battleObject_actionParalyze_80175B8(0x100441, (u32)(uintptr_t)object);
    call_battle_resetCollisionState_80101C4_battleObject_actionParalyze_80175B8((u32)(uintptr_t)object);
    call_ClearAIDataUnk0x48Flag_battleObject_actionParalyze_80175B8(0x20005F, (u32)(uintptr_t)object);
    call_battleObject_clearPwrAtkState_8012EA8_battleObject_actionParalyze_80175B8((u32)(uintptr_t)object);

    /* Finish the interrupted movement on the reserved panel. */
    if (!(call_object_getFlag_battleObject_actionParalyze_80175B8((u32)(uintptr_t)object) & 0x1000)) {
        u32 panelX = object->FuturePanelX;
        object->PanelX = panelX;
        u32 panelY = object->FuturePanelY;
        object->PanelY = panelY;

        call_object_removePanelReserve_battleObject_actionParalyze_80175B8(panelX, panelY, (u32)(uintptr_t)object);
        call_object_setCoordinatesFromPanels_battleObject_actionParalyze_80175B8((u32)(uintptr_t)object);
        call_object_updateCollisionPanels_battleObject_actionParalyze_80175B8((u32)(uintptr_t)object);
        object->ZCoord = 0;
    }

    /* Start the paralysis animation and release attack references. */
    object->CurAnim = CUR_ANIM_SETTLE;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    call_sprite_setFlip_battleObject_actionParalyze_80175B8(call_object_getFlip_battleObject_actionParalyze_80175B8((u32)(uintptr_t)object).r0, (u32)(uintptr_t)object);
    object->RelatedObject1Ptr = NULL;

    AIData *aiData = G(AIData, G(BattleObject, object)->AIDataPtr);
    aiData->TempAttackObjectPtr = NULL;

    call_tableAddSaturatedByte_800AB46_battleObject_actionParalyze_80175B8(object->Alliance, 3, 1);
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    return object;
}

static bool update_paralysis(u32 actorContext, BattleObject *object, u32 aiContext,
                             u32 battleContext, u32 *flagMask, u32 *timerOffset) {
    if (!object->PhaseInitialized)
        object = begin_paralysis(actorContext, object, aiContext, battleContext);

    /* A fresh button press shortens paralysis by one tick. */
    AIData *aiData = object->AIDataPtr;
    bool pressed = aiData->JoypadPressed != 0;
    if (pressed) {
        CollisionData *collision = object->CollisionDataPtr;
        *timerOffset = PARALYZE_TIMER_OFFSET;
        s32 remaining = (u32)(s16)collision->StatusEffectTimer1 - 1;
        collision->StatusEffectTimer1 = remaining;

        if (remaining <= 0) {
            collision->StatusEffectTimer1 = 0;
            call_object_clearFlag_battleObject_actionParalyze_80175B8(PARALYZE_FLAG, (uintptr_t)object);
        }
    }

    u32 flags = call_object_getFlag_battleObject_actionParalyze_80175B8((uintptr_t)object);
    *flagMask = PARALYZE_FLAG;
    if (!(flags & PARALYZE_FLAG)) {
        /* Resume the normal action once paralysis wears off. */
        call_ClearAIData_Unk_44_Flag_battleObject_actionParalyze_80175B8(0x1000003F, (uintptr_t)object);
        call_object_clearFlag_battleObject_actionParalyze_80175B8(PARALYZE_ACTION_FLAG, (uintptr_t)object);
        object->CurAnim = 0;
        object->CurAction = CUR_ACTION_DELAY_WAIT;
        object->CurPhaseAndPhaseInitialized = 0;
    }

    return pressed;
}

Next battleObject_actionParalyze_80175B8(void) {
    bool pressed = update_paralysis(R4, G(BattleObject, R5), R7, R8, &R1, &R2);
    /* The final shift clears carry. Only the timer decrement clears overflow. */
    u32 overflowOperand = (u32)(!pressed && OVERFLOW_FLAG()) << 30;
    SET_FLAGS_ADD(0x40000000u, overflowOperand);
    RETURN_TO_CALLER();
}

/* ── battle_recoverToPanelPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_dispatchAiHandler_800F3B0_result;
/* register form: generated wrapper: battleObject_dispatchAiHandler_800F3B0 has no typed C interface yet */
static inline call_battleObject_dispatchAiHandler_800F3B0_result call_battleObject_dispatchAiHandler_800F3B0(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObject_dispatchAiHandler_800F3B0);
    return (call_battleObject_dispatchAiHandler_800F3B0_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_battle_recoverToPanelPhase(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r1, r2; } call_object_clearFlag_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_battle_recoverToPanelPhase call_object_clearFlag_battle_recoverToPanelPhase(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_battle_recoverToPanelPhase){ R1, R2 };
}

typedef struct { u32 r3; } call_battle_resetFlashingInvisTimer_801A67E_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: battle_resetFlashingInvisTimer_801A67E has no typed C interface yet */
static inline call_battle_resetFlashingInvisTimer_801A67E_result_battle_recoverToPanelPhase call_battle_resetFlashingInvisTimer_801A67E_battle_recoverToPanelPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetFlashingInvisTimer_801A67E);
    return (call_battle_resetFlashingInvisTimer_801A67E_result_battle_recoverToPanelPhase){ R3 };
}

/* register form: generated wrapper: battle_resetCollisionState_80101C4 has no typed C interface yet */
static inline void call_battle_resetCollisionState_80101C4_battle_recoverToPanelPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetCollisionState_80101C4);
}

typedef struct { u32 r1, r2; } call_object_clearInvulnerableTime_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: object_clearInvulnerableTime has no typed C interface yet */
static inline call_object_clearInvulnerableTime_result_battle_recoverToPanelPhase call_object_clearInvulnerableTime_battle_recoverToPanelPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearInvulnerableTime);
    return (call_object_clearInvulnerableTime_result_battle_recoverToPanelPhase){ R1, R2 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_recoverToPanelPhase call_PlaySoundEffect_battle_recoverToPanelPhase(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_recoverToPanelPhase){ R2, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline void call_ClearAIDataUnk0x48Flag_battle_recoverToPanelPhase(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
}

typedef struct { u32 r3; } call_battleObject_clearPwrAtkState_8012EA8_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: battleObject_clearPwrAtkState_8012EA8 has no typed C interface yet */
static inline call_battleObject_clearPwrAtkState_8012EA8_result_battle_recoverToPanelPhase call_battleObject_clearPwrAtkState_8012EA8_battle_recoverToPanelPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearPwrAtkState_8012EA8);
    return (call_battleObject_clearPwrAtkState_8012EA8_result_battle_recoverToPanelPhase){ R3 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_recoverToPanelPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battle_recoverToPanelPhase call_object_removePanelReserve_battle_recoverToPanelPhase(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battle_recoverToPanelPhase){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battle_recoverToPanelPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battle_recoverToPanelPhase call_object_updateCollisionPanels_battle_recoverToPanelPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battle_recoverToPanelPhase){ R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_recoverToPanelPhase call_object_getFlip_battle_recoverToPanelPhase(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_recoverToPanelPhase){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_battle_recoverToPanelPhase(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r3; bool v; } call_tableAddSaturatedByte_800AB46_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: tableAddSaturatedByte_800AB46 has no typed C interface yet */
static inline call_tableAddSaturatedByte_800AB46_result_battle_recoverToPanelPhase call_tableAddSaturatedByte_800AB46_battle_recoverToPanelPhase(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
    return (call_tableAddSaturatedByte_800AB46_result_battle_recoverToPanelPhase){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_ClearAIData_Unk_44_Flag_result_battle_recoverToPanelPhase;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_battle_recoverToPanelPhase call_ClearAIData_Unk_44_Flag_battle_recoverToPanelPhase(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_battle_recoverToPanelPhase){ R3 };
}

/* battle_recoverToPanelPhase: 08017688-08017768 THUMB, bn6f asm00_2.s:20646
 *
 * Recovers an object to the panel phase. On first entry it resets the object,
 * moves it to its future panel (unless a panel reservation is pending), and marks
 * the phase initialized. Every call then counts down the collision timer while a
 * joypad button is held, and finishes the recovery once the panel-reserve bit is clear.
 */

/* Values the adapter writes back. nzTest is the value the original's last TST/MOV
 * tested, so SET_FLAGS_NZ(nzTest) sets N and Z as the original does. v is the
 * V flag the original leaves behind. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 nzTest;
    bool v;
} RecoverResult;

static RecoverResult recover_to_panel_phase(u32 aiArg4, BattleObject *obj, u32 aiArg7, u32 aiArg8, u32 r2, bool v) {
    RecoverResult out;
    out.r2 = r2;
    out.v = v;

    if (obj->PhaseInitialized == 0) {
        /* First entry into the phase: reset the object's state. */
        call_battleObject_dispatchAiHandler_800F3B0(aiArg4, (u32)(uintptr_t)obj, aiArg7, aiArg8);
        call_object_setFlag1_battle_recoverToPanelPhase(0x400000, (u32)(uintptr_t)obj);
        call_object_clearFlag_battle_recoverToPanelPhase(0x100441, (u32)(uintptr_t)obj);
        call_battle_resetFlashingInvisTimer_801A67E_battle_recoverToPanelPhase((u32)(uintptr_t)obj);
        call_battle_resetCollisionState_80101C4_battle_recoverToPanelPhase((u32)(uintptr_t)obj);

        /* The sound effect uses the r2 left by object_clearInvulnerableTime. */
        call_PlaySoundEffect_battle_recoverToPanelPhase(0x118, call_object_clearInvulnerableTime_battle_recoverToPanelPhase((u32)(uintptr_t)obj).r2);

        call_ClearAIDataUnk0x48Flag_battle_recoverToPanelPhase(0x20005F, (u32)(uintptr_t)obj);
        call_battleObject_clearPwrAtkState_8012EA8_battle_recoverToPanelPhase((u32)(uintptr_t)obj);

        /* Move to the future panel unless a panel reservation is pending (flag 0x1000). */
        if ((call_object_getFlag_battle_recoverToPanelPhase((u32)(uintptr_t)obj) & 0x1000) == 0) {
            u32 futureX = obj->FuturePanelX;
            obj->PanelX = futureX;
            u32 futureY = obj->FuturePanelY;
            obj->PanelY = futureY;

            call_object_removePanelReserve_battle_recoverToPanelPhase(futureX, futureY, (u32)(uintptr_t)obj);
            call_object_setCoordinatesFromPanels_battle_recoverToPanelPhase((u32)(uintptr_t)obj);
            call_object_updateCollisionPanels_battle_recoverToPanelPhase((u32)(uintptr_t)obj);
            obj->ZCoord = 0;
        }

        obj->CurAnim = 2;
        obj->CurAnimCopy = 0xFF;
        call_sprite_setFlip_battle_recoverToPanelPhase(call_object_getFlip_battle_recoverToPanelPhase((u32)(uintptr_t)obj).r0, (u32)(uintptr_t)obj);

        ST32((u32)(uintptr_t)obj + oBattleObject_RelatedObject1Ptr, 0);
        ST32((u32)(uintptr_t)obj->AIDataPtr + oAIData_TempAttackObjectPtr, 0);

        out.v = call_tableAddSaturatedByte_800AB46_battle_recoverToPanelPhase(obj->Alliance, 3, 1).v;
        out.r2 = 1;
        obj->PhaseInitialized = 4;
    }

    /* Every call: while a joypad button is held, count down the collision timer.
     * When it runs out, clear flag 0x10000. */
    {
        AIData *aiData = obj->AIDataPtr;
        if (aiData->JoypadPressed != 0) {
            CollisionData *collision = obj->CollisionDataPtr;
            s32 timer = (u32)(s16)collision->HitInvulTimer - 1;
            out.r2 = 0x2A;
            out.v = false;  /* subtracting 1 from a halfword cannot overflow */
            collision->HitInvulTimer = timer;
            if (timer <= 0) {
                collision->HitInvulTimer = 0;
                out.r2 = call_object_clearFlag_battle_recoverToPanelPhase(0x10000, (u32)(uintptr_t)obj).r2;
            }
        }
    }

    /* Finish the recovery unless the object is still waiting (flag 0x10000). */
    {
        u32 flags = call_object_getFlag_battle_recoverToPanelPhase((u32)(uintptr_t)obj);
        if ((flags & 0x10000) != 0) {
            out.r0 = flags;
            out.r1 = 0x10000;
            out.nzTest = flags & 0x10000;
            return out;
        }
    }

    call_ClearAIData_Unk_44_Flag_battle_recoverToPanelPhase(0x1000003F, (u32)(uintptr_t)obj);
    call_object_clearFlag_result_battle_recoverToPanelPhase cleared =
        call_object_clearFlag_battle_recoverToPanelPhase(0x400000, (u32)(uintptr_t)obj);
    out.r1 = cleared.r1;
    out.r2 = cleared.r2;
    obj->CurAnim = 0;
    obj->CurAction = 8;
    obj->CurPhaseAndPhaseInitialized = 0;
    out.r0 = 0;
    out.nzTest = 0;
    return out;
}

/* C is always clear on return (from the LSL before the last TST). The ADD below
 * sets C = 0 and V = res.v; SET_FLAGS_NZ then sets N and Z. */
Next battle_recoverToPanelPhase(void) {
    RecoverResult res = recover_to_panel_phase(R4, G(BattleObject, R5), R7, R8, R2, OVERFLOW_FLAG());
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_ADD((u32)res.v * 0x7FFFFFFFu, (u32)res.v);
    SET_FLAGS_NZ(res.nzTest);
    RETURN_TO_CALLER();
}

/* ── battleObject_jumpLandStep_8017768 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchActorAIHandlers_result;
/* register form: generated wrapper: battle_dispatchActorAIHandlers has no typed C interface yet */
static inline call_battle_dispatchActorAIHandlers_result call_battle_dispatchActorAIHandlers(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_dispatchActorAIHandlers);
    return (call_battle_dispatchActorAIHandlers_result){ R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_battleObject_jumpLandStep_8017768(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r1, r2; } call_object_clearFlag_result_battleObject_jumpLandStep_8017768;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_battleObject_jumpLandStep_8017768 call_object_clearFlag_battleObject_jumpLandStep_8017768(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_battleObject_jumpLandStep_8017768){ R1, R2 };
}

/* register form: generated wrapper: battle_resetCollisionState_80101C4 has no typed C interface yet */
static inline void call_battle_resetCollisionState_80101C4_battleObject_jumpLandStep_8017768(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetCollisionState_80101C4);
}

typedef struct { u32 r1, r2; } call_object_clearInvulnerableTime_result;
/* register form: generated wrapper: object_clearInvulnerableTime has no typed C interface yet */
static inline call_object_clearInvulnerableTime_result call_object_clearInvulnerableTime(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearInvulnerableTime);
    return (call_object_clearInvulnerableTime_result){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battleObject_jumpLandStep_8017768;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_jumpLandStep_8017768 call_PlaySoundEffect_battleObject_jumpLandStep_8017768(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_jumpLandStep_8017768){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline void call_ClearAIDataUnk0x48Flag_battleObject_jumpLandStep_8017768(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
}

typedef struct { u32 r3; } call_battleObject_clearPwrAtkState_8012EA8_result_battleObject_jumpLandStep_8017768;
/* register form: generated wrapper: battleObject_clearPwrAtkState_8012EA8 has no typed C interface yet */
static inline call_battleObject_clearPwrAtkState_8012EA8_result_battleObject_jumpLandStep_8017768 call_battleObject_clearPwrAtkState_8012EA8_battleObject_jumpLandStep_8017768(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearPwrAtkState_8012EA8);
    return (call_battleObject_clearPwrAtkState_8012EA8_result_battleObject_jumpLandStep_8017768){ R3 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_jumpLandStep_8017768(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r3; } call_object_removePanelReserve_result;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result call_object_removePanelReserve(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result call_object_updateCollisionPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result){ R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getFlip_result;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result call_object_getFlip(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r3; bool v; } call_tableAddSaturatedByte_800AB46_result_battleObject_jumpLandStep_8017768;
/* register form: generated wrapper: tableAddSaturatedByte_800AB46 has no typed C interface yet */
static inline call_tableAddSaturatedByte_800AB46_result_battleObject_jumpLandStep_8017768 call_tableAddSaturatedByte_800AB46_battleObject_jumpLandStep_8017768(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
    return (call_tableAddSaturatedByte_800AB46_result_battleObject_jumpLandStep_8017768){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_ClearAIData_Unk_44_Flag_result;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result call_ClearAIData_Unk_44_Flag_battleObject_jumpLandStep_8017768(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result){ R3 };
}

/* Collision data: signed halfword counting down how long the object stays held in the air */
#define COLLISION_AIR_TIMER 0x2C

/* Object flag that keeps the object floating while it is set */
#define FLAG_FLOATING 0x80000000u

typedef struct {
    u32 r1, r2;
    u32 flagLhs, flagRhs; /* operands of an addition that yields the final C and V */
} JumpLandResult;

/* Pack the final registers, choosing addends whose sum produces exactly carry and overflow. */
static JumpLandResult jump_land_result(u32 r1, u32 r2, bool carry, bool overflow) {
    JumpLandResult result;
    result.r1 = r1;
    result.r2 = r2;
    if (carry) {
        result.flagLhs = overflow ? 0x80000000u : 0xFFFFFFFFu;
        result.flagRhs = overflow ? 0x80000000u : 1u;
    } else {
        result.flagLhs = overflow ? 0x7FFFFFFFu : 0u;
        result.flagRhs = overflow ? 1u : 0u;
    }
    return result;
}

/* First frame: cancel the current action, drop onto the reserved panel and start the floating pose.
 * Returns the overflow flag left by the final table update. */
static bool jump_land_init(BattleObject *object) {
    call_object_setFlag1_battleObject_jumpLandStep_8017768(0x400000, (u32)(uintptr_t)object);
    call_object_clearFlag_battleObject_jumpLandStep_8017768(0x100441, (u32)(uintptr_t)object);
    call_battle_resetCollisionState_80101C4_battleObject_jumpLandStep_8017768((u32)(uintptr_t)object);
    u32 soundR2 = call_object_clearInvulnerableTime((u32)(uintptr_t)object).r2;
    call_PlaySoundEffect_battleObject_jumpLandStep_8017768(0x12D, soundR2);
    call_ClearAIDataUnk0x48Flag_battleObject_jumpLandStep_8017768(0x20005F, (u32)(uintptr_t)object);
    call_battleObject_clearPwrAtkState_8012EA8_battleObject_jumpLandStep_8017768((u32)(uintptr_t)object);

    if (!(call_object_getFlag_battleObject_jumpLandStep_8017768((u32)(uintptr_t)object) & 0x1000)) {
        /* move to the future panel and stand on the ground */
        u32 panelX = object->FuturePanelX;
        object->PanelX = panelX;
        u32 panelY = object->FuturePanelY;
        object->PanelY = panelY;
        call_object_removePanelReserve(panelX, panelY, (u32)(uintptr_t)object);
        call_object_setCoordinatesFromPanels((u32)(uintptr_t)object);
        call_object_updateCollisionPanels((u32)(uintptr_t)object);
        object->ZCoord = 0;
    }

    object->CurAnim = CUR_ANIM_SETTLE;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    call_sprite_setFlip(call_object_getFlip((u32)(uintptr_t)object).r0, (u32)(uintptr_t)object);

    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    u32 alliance = object->Alliance;
    bool overflow = call_tableAddSaturatedByte_800AB46_battleObject_jumpLandStep_8017768(alliance, 3, 1).v;

    object->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    return overflow;
}

/* Per-frame step: bob the object while it floats, let button presses shorten the float,
 * and once the floating flag is gone, land and switch to action 8. */
static JumpLandResult jump_land_step(u32 r4, BattleObject *object, u32 r7, u32 r8, bool overflow) {
    if (object->PhaseInitialized == 0) {
        object = call_battle_dispatchActorAIHandlers(r4, (u32)(uintptr_t)object, r7, r8).r5;
        overflow = jump_land_init(object);
    }

    AIData *aiData = G(AIData, G(BattleObject, object)->AIDataPtr);
    if (aiData->JoypadPressed != 0) {
        CollisionData *collision = object->CollisionDataPtr;
        s32 timer = (u32)(s16)collision->HitStunTimer - 1;
        collision->HitStunTimer = timer;
        overflow = false; /* decrementing a halfword cannot overflow */
        if (timer <= 0) {
            collision->HitStunTimer = 0;
            call_object_clearFlag_battleObject_jumpLandStep_8017768(FLAG_FLOATING, (u32)(uintptr_t)object);
        }
    }

    /* height follows a 32-entry wave, advancing every 4 timer ticks */
    CollisionData *collision = object->CollisionDataPtr;
    u32 waveIndex = ((u32)(s16)collision->HitStunTimer >> 2) & 0x1F;
    u32 height = byte_8017868[waveIndex];
    object->ZCoord = height << 16;

    if (call_object_getFlag_battleObject_jumpLandStep_8017768((u32)(uintptr_t)object) & FLAG_FLOATING)
        return jump_land_result(FLAG_FLOATING, COLLISION_AIR_TIMER, false, overflow);

    /* land */
    call_ClearAIData_Unk_44_Flag_battleObject_jumpLandStep_8017768(0x1000003F, (u32)(uintptr_t)object);
    u32 soundR2 = call_object_clearFlag_battleObject_jumpLandStep_8017768(0x400000, (u32)(uintptr_t)object).r2;
    object->ZCoord = 0;
    call_PlaySoundEffect_result_battleObject_jumpLandStep_8017768 sound = call_PlaySoundEffect_battleObject_jumpLandStep_8017768(0x124, soundR2);
    object->CurAnim = 0;
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
    return jump_land_result(sound.r1, sound.r2, sound.c, sound.v);
}

/* battleObject_jumpLandStep_8017768(r5 = battle object; r4, r7, r8 forwarded to the AI handlers) */
Next battleObject_jumpLandStep_8017768(void) {
    JumpLandResult result = jump_land_step(R4, G(BattleObject, R5), R7, R8, OVERFLOW_FLAG());
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_ADD(result.flagLhs, result.flagRhs);
    RETURN_TO_CALLER();
}

/* ── battle_endTurnMarkActed_8017888 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n, c, v; } call_battle_testFlag0x40_800A8F8_result_battle_endTurnMarkActed_8017888;
/* register form: generated wrapper: battle_testFlag0x40_800A8F8 has no typed C interface yet */
static inline call_battle_testFlag0x40_800A8F8_result_battle_endTurnMarkActed_8017888 call_battle_testFlag0x40_800A8F8_battle_endTurnMarkActed_8017888(void) {
    GUEST_CALL(battle_testFlag0x40_800A8F8);
    return (call_battle_testFlag0x40_800A8F8_result_battle_endTurnMarkActed_8017888){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_battle_endTurn_markActed_actor_info *call_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx) {
    u32 offset;
    Rec_battle_endTurn_markActed_actor_info *result = G(Rec_battle_endTurn_markActed_actor_info, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

typedef struct { u32 r1, r2, r3, r5, r6; bool c, v; } call_battle_spawnAndLinkTypeF_80E1620_result;
/* register form: generated wrapper: battle_spawnAndLinkTypeF_80E1620 has no typed C interface yet */
static inline call_battle_spawnAndLinkTypeF_80E1620_result call_battle_spawnAndLinkTypeF_80E1620(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 *r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_spawnAndLinkTypeF_80E1620);
    return (call_battle_spawnAndLinkTypeF_80E1620_result){ R1, R2, R3, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_endTurnMarkActed_8017888: 08017888-080178B6 THUMB, bn6f asm00_2.s:20328
 * If the flag test passes and the enemy is actor type 2 with no AI data set yet,
 * spawn its linked actor. Then mark the object's turn as done. */

/* Registers the function returns to the adapter (r1, r3, r5). */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} EndTurnRegs;

static EndTurnRegs battle_endTurn_markActed(u32 r2, u32 r3, BattleObject *battle_obj) {
    call_battle_testFlag0x40_800A8F8_result_battle_endTurnMarkActed_8017888 flag;
    call_battle_spawnAndLinkTypeF_80E1620_result spawn;
    EndTurnRegs regs;
    Rec_battle_endTurn_markActed_actor_info *actor_info;
    u8 actor_type;
    u32 *ai_slot;

    flag = call_battle_testFlag0x40_800A8F8_battle_endTurnMarkActed_8017888();
    regs.r1 = flag.r1;
    regs.r3 = r3;
    regs.r5 = (uintptr_t)battle_obj;

    /* Only continue when the flag test sets Z clear (flag set). */
    if (!flag.z) {
        actor_info = call_GetVerActorTyAndAIIdx_80182B4(battle_obj->NameID);
        actor_type = actor_info->unk_01;
        regs.r1 = actor_type;

        /* Only actor type 2 with an empty AI slot spawns a linked actor. */
        if (actor_type == 2) {
            ai_slot = (u32 *)&battle_obj->AIDataPtr->TargetObjectPtr;
            if (*ai_slot == 0) {
                spawn = call_battle_spawnAndLinkTypeF_80E1620(actor_type, r2, r3,
                                                              flag.r4, (uintptr_t)battle_obj, ai_slot);
                regs.r1 = spawn.r1;
                regs.r3 = spawn.r3;
                regs.r5 = spawn.r5;
            }
        }
    }

    /* Mark the turn as done: CurAction = 8, CurPhaseAndPhaseInitialized = 0. */
    battle_obj->CurAction = CUR_ACTION_DELAY_WAIT;
    battle_obj->CurPhaseAndPhaseInitialized = 0;
    return regs;
}

/* Adapter: r2 r3 r5 in, r1 r3 r5 out. */
Next battle_endTurnMarkActed_8017888(void) {
    /* register form: the original pushes r4 and r7 on entry and pops them on return,
     * but the callee wrappers overwrite both, so the entry values are saved here and
     * written back after the call. */
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    EndTurnRegs regs = battle_endTurn_markActed(R2, R3, G(BattleObject, R5));
    R1 = regs.r1;
    R3 = regs.r3;
    R5 = regs.r5;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchMoveSubState_80178B6 ── */
/* Table of move-substate handlers, indexed by oBattleObject_MoveSubState.
 * Each entry is a Thumb code address (bit 0 set). */

/* Enters one handler through its code address, as the original does with
 * r1 = handler, r0 = substate and r5 = battle object before bx r1. The handler
 * can leave any register behind, so the caller's outputs come from the handler. */
static void call_move_substate_handler(u32 handler, u32 substate, u32 battle_object) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = substate;
    R1 = handler;
    R5 = battle_object;
    GUEST_CALL_ADDR(handler);
}

/* Runs the handler for this battle object's current move substate.
 * The object is passed both as a typed pointer and as its guest address,
 * because the handler is entered with the address. */
static void dispatch_move_substate(BattleObject *battle_object, u32 battle_object_addr) {
    u32 substate = battle_object->MoveSubState;
    /* Move substate handler table */
    u32 handler = off_80178C8[substate / sizeof(*off_80178C8)];
    call_move_substate_handler(handler, substate, battle_object_addr);
}

/* battleObject_dispatchMoveSubState_80178B6: r5 = battle object. Returns to the caller after the handler runs. */
Next battleObject_dispatchMoveSubState_80178B6(void) {
    dispatch_move_substate(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initMoveStep_80178D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; BattleObject *r5; u32 r8, r9, r10, r11, r12; } call_battle_dispatchActorTurnByTypeAndAIIdx_800F404_result;
/* register form: generated wrapper: battle_dispatchActorTurnByTypeAndAIIdx_800F404 has no typed C interface yet */
static inline call_battle_dispatchActorTurnByTypeAndAIIdx_800F404_result call_battle_dispatchActorTurnByTypeAndAIIdx_800F404(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_dispatchActorTurnByTypeAndAIIdx_800F404);
    return (call_battle_dispatchActorTurnByTypeAndAIIdx_800F404_result){ R4, G(BattleObject, R5), R8, R9, R10, R11, R12 };
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battleObject_initMoveStep_80178D4(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_initMoveStep_80178D4(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 r2; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battle_RunObjectActorEndHandler_8011450_result_battleObject_initMoveStep_80178D4;
/* register form: generated wrapper: battle_RunObjectActorEndHandler_8011450 has no typed C interface yet */
static inline call_battle_RunObjectActorEndHandler_8011450_result_battleObject_initMoveStep_80178D4 call_battle_RunObjectActorEndHandler_8011450_battleObject_initMoveStep_80178D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_RunObjectActorEndHandler_8011450);
    return (call_battle_RunObjectActorEndHandler_8011450_result_battleObject_initMoveStep_80178D4){ R2, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

void clear_pwr_atk_state(BattleObject *battle_object);
/* generated wrapper: battleObject_clearPwrAtkState_8012EA8 calls its typed function clear_pwr_atk_state directly (C values, no guest registers) */
static inline void call_battleObject_clearPwrAtkState_8012EA8(BattleObject *battle_object) {
    clear_pwr_atk_state(battle_object);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_initMoveStep_80178D4(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

typedef struct { u32 r3; } call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip_battleObject_initMoveStep_80178D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){ R3 };
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initMoveStep_80178D4(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_battleObject_initMoveStep_80178D4(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battleObject_initMoveStep_80178D4(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

void battle_resetCollisionState(BattleObject *battleObject);
/* generated wrapper: battle_resetCollisionState_80101C4 calls its typed function battle_resetCollisionState directly (C values, no guest registers) */
static inline void call_battle_resetCollisionState_80101C4(BattleObject *battleObject) {
    battle_resetCollisionState(battleObject);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battleObject_initMoveStep_80178D4(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

typedef struct { u32 r3; bool v; } call_tableAddSaturatedByte_800AB46_result;
/* register form: generated wrapper: tableAddSaturatedByte_800AB46 has no typed C interface yet */
static inline call_tableAddSaturatedByte_800AB46_result call_tableAddSaturatedByte_800AB46(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
    return (call_tableAddSaturatedByte_800AB46_result){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4; BattleObject *r5; u32 r8, r9, r10, r11, r12; } call_sub_800E45E_result;
/* register form: generated wrapper: sub_800E45E has no typed C interface yet */
static inline call_sub_800E45E_result call_sub_800E45E(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_800E45E);
    return (call_sub_800E45E_result){ R0, R1, R2, R3, R4, G(BattleObject, R5), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r3; BattleObject *r5; u32 r6, r7; bool z, n, v; } call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_initMoveStep_80178D4;
/* register form: generated wrapper: battle_objectCheckPanelByAlliance_800E5AC has no typed C interface yet */
static inline call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_initMoveStep_80178D4 call_battle_objectCheckPanelByAlliance_800E5AC_battleObject_initMoveStep_80178D4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_objectCheckPanelByAlliance_800E5AC);
    return (call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_initMoveStep_80178D4){ R1, R3, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline u32 call_object_reservePanel_battleObject_initMoveStep_80178D4(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    return reserve_panel(panel_x, panel_y, object).object_flags;
}

/* battleObject_initMoveStep_80178D4: end-of-turn setup for a battle object.
 *
 * Dispatches the actor's AI/turn logic, resets per-turn state (flags,
 * animation, sprite flip, panel coordinates, collision), then either
 * commits a one-panel step (setting velocity and reserving the target
 * panel) or falls through to a short idle wait. */

#define FLAG_ACTED       0x500000u
#define FLAG_ANIM_MASK   0x800u       /* 1 << 11 */
#define FLAG_ANIM_IDLE   0x20000u
#define FLAG_CLEAR_MOVE  0x1441u
#define VEL_X_SCALE      0x000A0000u
#define VEL_Y_SCALE      0x00060000u

typedef struct {
    BattleObject *battle_object;
    u32 r1;                 /* left over from the last callee that set it */
} InitMoveStepResult;

/* Picks the idle animation from the object's flags and stores it. */
static void select_idle_animation(BattleObject *object) {
    u32 flags = call_object_getFlag_battleObject_initMoveStep_80178D4(object);
    s32 anim = 2;
    if (!(flags & FLAG_ANIM_MASK)) {
        anim = 1;
        if (flags & FLAG_ANIM_IDLE)
            anim = 0;
    }
    object->CurAnim = anim;
}

/* Sets up a one-panel step: velocity from the contact offsets, then
 * queue and reserve the target panel and enter the moving sub-state.
 * Returns the r1 left by the panel reservation. */
static u32 commit_panel_step(BattleObject *battle_object, u32 target_x, u32 target_y) {
    BattleObject *object = battle_object;
    s32 vel_x = VEL_X_SCALE * (s8)battle_object->ContactPanelOffsetX;
    s32 vel_y = VEL_Y_SCALE * (s8)battle_object->ContactOffsetY;
    battle_object->XVelocity = vel_x;
    battle_object->YVelocity = vel_y;

    battle_object->FuturePanelX = target_x;
    battle_object->FuturePanelY = target_y;
    u32 reserved = call_object_reservePanel_battleObject_initMoveStep_80178D4(target_x, target_y, ((ObjectHeader *)object));
    battle_object->MoveSubState = 4;
    return reserved;
}

/* Idle fallback: wait 0x18 ticks in sub-state 8. */
static void enter_idle_wait(BattleObject *battle_object) {
    battle_object->Timer = 0x18;
    battle_object->MoveSubState = 8;
}

/* Returns the battle object (unchanged except where the callees return a new value),
 * plus the r1 the last callee left behind. */
static InitMoveStepResult init_move_step(u32 actor_type, BattleObject *battle_object, u32 r7, u32 ai_index) {
    /* Run the actor's turn/AI dispatch. */
    call_battle_dispatchActorTurnByTypeAndAIIdx_800F404_result dispatch =
        call_battle_dispatchActorTurnByTypeAndAIIdx_800F404(actor_type, (u32)(uintptr_t)battle_object, r7, ai_index);
    battle_object = dispatch.r5;

    /* Set the "acted this turn" flag and clear scratch pointers. */
    call_object_setFlag1_battleObject_initMoveStep_80178D4(FLAG_ACTED, battle_object);

    battle_object->RelatedObject1Ptr = NULL;
    {
        AIData *ai_data = G(BattleObject, battle_object)->AIDataPtr;
        ai_data->TempAttackObjectPtr = NULL;
    }

    select_idle_animation(battle_object);
    battle_object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    /* Update secondary state; the callee returns the object. */
    call_battle_RunObjectActorEndHandler_8011450_result_battleObject_initMoveStep_80178D4 secondary =
        call_battle_RunObjectActorEndHandler_8011450_battleObject_initMoveStep_80178D4((u32)(uintptr_t)battle_object);
    battle_object = secondary.r5;

    call_battleObject_clearPwrAtkState_8012EA8(battle_object);

    /* Mirror the sprite to match the object's facing. */
    u32 flip = call_object_getFlip_battleObject_initMoveStep_80178D4(battle_object);
    call_sprite_setFlip_battleObject_initMoveStep_80178D4(flip, (u32)(uintptr_t)battle_object);

    /* Commit queued panel position and recompute world coordinates. */
    {
        u16 future_xy = battle_object->FuturePanelXY;
        battle_object->PanelXY = future_xy;
    }
    call_object_setCoordinatesFromPanels_battleObject_initMoveStep_80178D4(battle_object);
    call_object_updateCollisionPanels_battleObject_initMoveStep_80178D4(battle_object);

    /* Reset z (low halfword only) and clear move-related flags. */
    ST16((u32)(uintptr_t)battle_object + oBattleObject_Z_3c, 0);
    call_object_clearFlag_battleObject_initMoveStep_80178D4(FLAG_CLEAR_MOVE, battle_object);
    call_battle_resetCollisionState_80101C4(battle_object);

    /* Release the reservation on the previously-queued future panel. */
    {
        u32 future_panel_x = battle_object->FuturePanelX;
        u32 future_panel_y = battle_object->FuturePanelY;
        call_object_removePanelReserve_battleObject_initMoveStep_80178D4(future_panel_x, future_panel_y, (u32)(uintptr_t)battle_object);
    }

    /* Increment alliance turn counter (saturated to 3). */
    {
        u32 alliance = battle_object->Alliance;
        call_tableAddSaturatedByte_800AB46(alliance, 3, 1);
    }

    /* Ask the AI helper for a contact offset (dx, dy) and a step timer. */
    call_sub_800E45E_result contact = call_sub_800E45E(1, (u32)(uintptr_t)battle_object);
    battle_object = contact.r5;
    battle_object->ContactPanelOffsetX = contact.r0;
    battle_object->ContactOffsetY = contact.r1;
    battle_object->Timer2 = contact.r2;

    InitMoveStepResult result = { battle_object, contact.r1 };

    if (contact.r2 != 0) {
        /* Step toward target panel: check alliance occupancy first. */
        u32 target_x = contact.r0 + battle_object->PanelX;
        u32 target_y = contact.r1 + battle_object->PanelY;

        call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_initMoveStep_80178D4 check =
            call_battle_objectCheckPanelByAlliance_800E5AC_battleObject_initMoveStep_80178D4(target_x, target_y, (u32)(uintptr_t)battle_object);
        result.battle_object = check.r5;
        result.r1 = check.r1;

        if (!check.z) {
            result.r1 = commit_panel_step(result.battle_object, target_x, target_y);
            return result;
        }
    }

    enter_idle_wait(result.battle_object);
    return result;
}

Next battleObject_initMoveStep_80178D4(void) {
    InitMoveStepResult result = init_move_step(R4, G(BattleObject, R5), R7, R8);
    R1 = result.r1;
    R5 = (u32)(uintptr_t)result.battle_object;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyVerticalMovement_8017992 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct { u32 x; u32 y; } call_object_getCoordinatesForPanels_result;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result){ result.x, result.y };
}

typedef struct { u32 r0, r3; } call_IsR2BetweenR0AndR1_result;
/* register form: generated wrapper: IsR2BetweenR0AndR1 has no typed C interface yet */
static inline call_IsR2BetweenR0AndR1_result call_IsR2BetweenR0AndR1(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(IsR2BetweenR0AndR1);
    return (call_IsR2BetweenR0AndR1_result){ R0, R3 };
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battleObject_applyVerticalMovement_8017992(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

typedef struct { PanelData *r0; u32 r3; } call_object_getPanelDataOffset_result_battleObject_applyVerticalMovement_8017992;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_battleObject_applyVerticalMovement_8017992 call_object_getPanelDataOffset_battleObject_applyVerticalMovement_8017992(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_battleObject_applyVerticalMovement_8017992){ G(PanelData, R0), R3 };
}

typedef struct { u32 r3, r5, r6, r7; bool z, n; } call_battle_objectCheckPanelByAlliance_800E5AC_result;
/* register form: generated wrapper: battle_objectCheckPanelByAlliance_800E5AC has no typed C interface yet */
static inline call_battle_objectCheckPanelByAlliance_800E5AC_result call_battle_objectCheckPanelByAlliance_800E5AC(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_objectCheckPanelByAlliance_800E5AC);
    return (call_battle_objectCheckPanelByAlliance_800E5AC_result){ R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_applyVerticalMovement_8017992(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

typedef struct { u32 r0, r1, r2, r3, r6; bool z, n, c, v; } call_object_updateCollisionPanels_result_battleObject_applyVerticalMovement_8017992;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_applyVerticalMovement_8017992 call_object_updateCollisionPanels_battleObject_applyVerticalMovement_8017992(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_applyVerticalMovement_8017992){ R0, R1, R2, R3, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates(BattleObject *obj) {
    set_panels_from_object(obj);
}

static void apply_vertical_movement(BattleObject *object) {
    call_object_getCoordinatesForPanels_result target =
        call_object_getCoordinatesForPanels(
            object->FuturePanelX,
            object->FuturePanelY);

    /* Reaching the target on either axis completes this step. */
    u32 oldX = object->XCoord;
    u32 newX = oldX + object->XVelocity;
    object->XCoord = newX;

    if (!call_IsR2BetweenR0AndR1(newX, oldX, target.x).r0) {
        u32 oldY = object->YCoord;
        u32 newY = oldY + object->YVelocity;
        object->YCoord = newY;

        if (!call_IsR2BetweenR0AndR1(newY, oldY, target.y).r0) {
            call_object_setPanelsFromCoordinates(object);
            call_object_updateCollisionPanels_battleObject_applyVerticalMovement_8017992((u32)(uintptr_t)object);
            return;
        }
    }

    call_object_removePanelReserve_battleObject_applyVerticalMovement_8017992(
        object->FuturePanelX,
        object->FuturePanelY, (u32)(uintptr_t)object);

    PanelData *panel = call_object_getPanelDataOffset_battleObject_applyVerticalMovement_8017992(
        object->FuturePanelX,
        object->FuturePanelY).r0;

    /* Ice extends movement by one panel for non-Aqua objects. */
    if (panel->Type == 7) {
        CollisionData *collision = object->CollisionDataPtr;
        if (collision->PrimaryElement != 2) {
            u32 steps = object->Timer2;
            object->Timer2 = steps + 1;
        }
    }

    s32 stepsLeft = object->Timer2 - 1;
    object->Timer2 = stepsLeft;

    if (stepsLeft > 0) {
        u32 nextX = object->FuturePanelX + (s8)object->ContactPanelOffsetX;
        u32 nextY = object->FuturePanelY + (s8)object->ContactOffsetY;

        if (!call_battle_objectCheckPanelByAlliance_800E5AC(nextX, nextY, (u32)(uintptr_t)object).z) {
            object->FuturePanelX = nextX;
            object->FuturePanelY = nextY;
            call_object_reservePanel(nextX, nextY, (ObjectHeader *)object);
            return;
        }
    }

    /* Stop at the reached panel when movement ends or the next panel is blocked. */
    object->PanelXY = object->FuturePanelXY;
    call_object_setCoordinatesFromPanels_battleObject_applyVerticalMovement_8017992(object);
    call_object_updateCollisionPanels_battleObject_applyVerticalMovement_8017992((u32)(uintptr_t)object);
    object->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
    object->MoveSubState = 8;
}

Next battleObject_applyVerticalMovement_8017992(void) {
    apply_vertical_movement(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimer_8017A38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_8017A38(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r1, r2; } call_object_clearFlag_result;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result call_object_clearFlag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result){ R1, R2 };
}

/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline void call_ClearAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
}

typedef struct { u32 r3; } call_ClearAIDataUnk0x48Flag_result;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result call_ClearAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result){ R3 };
}

/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline void call_object_clearFlag2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
}

typedef struct { u32 r1, r2, r3; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_sub_8011450_result_sub_8017A38;
/* register form: generated wrapper: battle_RunObjectActorEndHandler_8011450 has no typed C interface yet */
static inline call_sub_8011450_result_sub_8017A38 call_sub_8011450_sub_8017A38(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_RunObjectActorEndHandler_8011450);
    return (call_sub_8011450_result_sub_8017A38){ R1, R2, R3, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

/* battleObject_tickTimer_8017A38: count down the object's action timer. When it runs out, pick the
 * next action: if flag bit 11 was set, go to action 4 and clear the flag; otherwise
 * clear the AI state, reset the animation, run battle_RunObjectActorEndHandler_8011450, and go to action 8. */
static void battle_object_tick_timer(BattleObject *obj) {
    s32 timer = (u32)obj->Timer - 1;
    obj->Timer = timer;
    if (timer >= 0)
        return;

    u32 flags = call_object_getFlag_sub_8017A38((u32)(uintptr_t)obj);
    if (flags & (1u << 11)) {
        call_object_clearFlag(OBJ_CLEAR_FLAG_TIMER_EXPIRE, (u32)(uintptr_t)obj);
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    call_object_clearFlag(0x501800, (u32)(uintptr_t)obj);
    call_ClearAIData_Unk_44_Flag(0x1000043F, (u32)(uintptr_t)obj);
    call_ClearAIDataUnk0x48Flag(0x200000, (u32)(uintptr_t)obj);
    call_object_clearFlag2(0x10, (u32)(uintptr_t)obj);
    obj->AIType = 0;
    obj->CurAnim = 0;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    /* battle_RunObjectActorEndHandler_8011450 may hand back a different object pointer in r5. */
    obj = call_sub_8011450_sub_8017A38((u32)(uintptr_t)obj).r5;
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_tickTimer_8017A38(r5 = object) */
Next battleObject_tickTimer_8017A38(void) {
    battle_object_tick_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiPlayerUseChipAction_8017AB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result call_unpackVerActorTyAndAIIdx_800F29C(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result){ R0, R2 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0, r3; } call_GetAIData_Unk_44_Flag_result_battle_aiPlayerUseChipAction_8017AB4;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_battle_aiPlayerUseChipAction_8017AB4 call_GetAIData_Unk_44_Flag_battle_aiPlayerUseChipAction_8017AB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_battle_aiPlayerUseChipAction_8017AB4){ R0, R3 };
}

/* register form: generated wrapper: battle_checkAllianceSlotReady has no typed C interface yet */
static inline u32 call_battle_checkAllianceSlotReady(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkAllianceSlotReady);
    return R0;
}

typedef struct { u32 r0, r2; } call_getCurChipInBattleHand_8010004_result;
/* register form: generated wrapper: getCurChipInBattleHand_8010004 has no typed C interface yet */
static inline call_getCurChipInBattleHand_8010004_result call_getCurChipInBattleHand_8010004(u32 r5) {
    R5 = r5;
    GUEST_CALL(getCurChipInBattleHand_8010004);
    return (call_getCurChipInBattleHand_8010004_result){ R0, R2 };
}

typedef struct { u32 r0, r2; bool c, v; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_useChipRelated_80127C0_result;
/* register form: generated wrapper: useChipRelated_80127C0 has no typed C interface yet */
static inline call_useChipRelated_80127C0_result call_useChipRelated_80127C0(u32 r0, u32 r4, BattleObject *r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(useChipRelated_80127C0);
    return (call_useChipRelated_80127C0_result){ R0, R2, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3, r4; BattleObject *r5; u32 r6, r10; } call_battle_placeObjectOnSourcePanel_80E192C_result;
/* register form: generated wrapper: battle_placeObjectOnSourcePanel_80E192C has no typed C interface yet */
static inline call_battle_placeObjectOnSourcePanel_80E192C_result call_battle_placeObjectOnSourcePanel_80E192C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_placeObjectOnSourcePanel_80E192C);
    return (call_battle_placeObjectOnSourcePanel_80E192C_result){ R0, R3, R4, G(BattleObject, R5), R6, R10 };
}

typedef struct { BattleObject *r5; u32 r10; } call_sub_800B8EE_result;
/* register form: generated wrapper: sub_800B8EE has no typed C interface yet */
static inline call_sub_800B8EE_result call_sub_800B8EE(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_800B8EE);
    return (call_sub_800B8EE_result){ G(BattleObject, R5), R10 };
}

typedef struct { u32 r2; bool c, v; } call_battle_drawCardToHand_800FC7C_result;
/* register form: generated wrapper: battle_drawCardToHand_800FC7C has no typed C interface yet */
static inline call_battle_drawCardToHand_800FC7C_result call_battle_drawCardToHand_800FC7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawCardToHand_800FC7C);
    return (call_battle_drawCardToHand_800FC7C_result){ R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_ClearAIData_Unk_44_Flag_result_battle_aiPlayerUseChipAction_8017AB4;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_battle_aiPlayerUseChipAction_8017AB4 call_ClearAIData_Unk_44_Flag_battle_aiPlayerUseChipAction_8017AB4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_battle_aiPlayerUseChipAction_8017AB4){ R3 };
}

typedef struct { u32 r1, r2, r3; } call_AddRandomVarianceToTwoCoords_result_battle_aiPlayerUseChipAction_8017AB4;
/* register form: generated wrapper: AddRandomVarianceToTwoCoords has no typed C interface yet */
static inline call_AddRandomVarianceToTwoCoords_result_battle_aiPlayerUseChipAction_8017AB4 call_AddRandomVarianceToTwoCoords_battle_aiPlayerUseChipAction_8017AB4(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(AddRandomVarianceToTwoCoords);
    return (call_AddRandomVarianceToTwoCoords_result_battle_aiPlayerUseChipAction_8017AB4){ R1, R2, R3 };
}

/* register form: The chip handler is selected from a table of guest code addresses. */
static u32 call_ai_chip_handler(u32 handler, u32 x, u32 y, u32 type,
                                u32 param, u32 player, u32 data, u32 packed) {
    R0 = x;
    R1 = y;
    R2 = type;
    R3 = handler;
    R4 = param;
    R5 = player;
    R6 = data;
    R7 = packed;
    SET_FLAGS_ADD(packed & 0xFFFFu, packed & 0xFFFF0000u);
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* register form: loc_800BF30 has no generated wrapper. */
static void record_ai_chip_object(u32 alliance, u32 object) {
    R0 = alliance;
    R1 = 0;
    R2 = object;
    GUEST_CALL_ADDR(0x0800BF31u);
}

static bool ai_can_use_current_chip(u32 player) {
    if (!call_battle_checkAllianceSlotReady(player))
        return false;

    u32 chip = call_getCurChipInBattleHand_8010004(player).r0;
    if ((u16)chip == 0xFFFF)
        return false;

    u32 chipData = call_getChip8021DA8(chip).r0;
    return (LD8(chipData + 9) & 1) != 0;
}

/* register form: Chip preparation fills a guest stack buffer. The handlers
 * reuse the saved registers and can change the active battle object. */
static BattleObject *try_ai_chip_action(u32 context, BattleObject *player, u32 arg8, u32 arg9,
                              u32 arg11, u32 arg12) {
    if (!ai_can_use_current_chip((u32)(uintptr_t)player))
        return player;

    u32 saved6 = R6;
    u32 saved7 = R7;
    SP -= 0x60;
    AIAttackVars *chipParams = G(AIAttackVars, SP);

    call_useChipRelated_80127C0_result action =
        call_useChipRelated_80127C0(0, context, player, (u32)(uintptr_t)chipParams,
                                    arg8, arg9, arg11, arg12);
    player = action.r5;

    if (action.r0 == 0x15 || action.r0 == 0x1B) {
        SP -= 4;
        ST32(SP, (u32)(uintptr_t)chipParams);

        u32 type = LD8((u32)(uintptr_t)chipParams + 2);
        u32 index = LD8((u32)(uintptr_t)chipParams + 3);
        u32 data = LD32((u32)(uintptr_t)chipParams + 8);
        u32 param = LD32((u32)(uintptr_t)chipParams + 0xC);
        u32 packed = ((u32)LD16((u32)(uintptr_t)chipParams + 6) << 16)
                   | LD16((u32)(uintptr_t)chipParams + 0x14);
        u32 x = LD8((u32)(uintptr_t)player + oBattleObject_PanelX);
        u32 y = LD8((u32)(uintptr_t)player + oBattleObject_PanelY);
        u32 object;

        if (action.r0 == 0x15) {
            u32 handler = LD32(A_off_802CCB4 + index * 4);
            object = call_ai_chip_handler(handler, x, y, type, param,
                                          (u32)(uintptr_t)player, data, packed);
            player = G(BattleObject, R5);
        } else {
            call_battle_placeObjectOnSourcePanel_80E192C_result placed =
                call_battle_placeObjectOnSourcePanel_80E192C(
                    x, y, type, index, param, (u32)(uintptr_t)player, data, packed);
            object = placed.r0;
            player = placed.r5;
        }

        R7 = LD32(SP);
        SP += 4;

        record_ai_chip_object(LD8((u32)(uintptr_t)player + oBattleObject_Alliance), object);
        player = call_sub_800B8EE(LD8((u32)(uintptr_t)player + oBattleObject_Alliance)).r5;
        call_battle_drawCardToHand_800FC7C((u32)(uintptr_t)player);
    }

    SP += 0x60;
    R4 = context;
    R6 = saved6;
    R7 = saved7;
    return player;
}

static void update_ai_chip_wobble(BattleObject *player) {
    /* This action uses the chip ID field to save the original X position. */
    if (!player->PreventAnim) {
        player->ChipID = player->X16;
        player->Z16Save = player->Z16;
        player->WobbleOrEffectTimer = 0;
        player->PreventAnim = 4;
    }

    CollisionData *collision = player->CollisionDataPtr;
    if (collision->FinalDamage) {
        player->WobbleOrEffectTimer = 30;
    }

    u32 timer = player->WobbleOrEffectTimer;
    if (timer) {
        player->WobbleOrEffectTimer = timer - 1;

        u32 x = player->ChipID << 16;
        u32 y = player->YCoord;
        u32 z = player->Z16Save << 16;
        call_AddRandomVarianceToTwoCoords_result_battle_aiPlayerUseChipAction_8017AB4 position =
            call_AddRandomVarianceToTwoCoords_battle_aiPlayerUseChipAction_8017AB4(3, x, z);

        player->XCoord = position.r1;
        player->YCoord = y;
        player->ZCoord = position.r3;
    } else {
        player->X16 = player->ChipID;
        player->Z16 = player->Z16Save;
    }
}

static u32 ai_player_use_chip_action(u32 context, BattleObject *player,
                                     u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    u32 nameId = player->NameID;
    if (call_unpackVerActorTyAndAIIdx_800F29C(nameId).r0 == 2
        && (call_GetBattleEffects() & 8)
        && (call_GetAIData_Unk_44_Flag_battle_aiPlayerUseChipAction_8017AB4((uintptr_t)player).r0 & 0x800)) {
        player = try_ai_chip_action(context, player, arg8, arg9, arg11, arg12);

        /* Consume the request even if the chip could not be used. */
        call_ClearAIData_Unk_44_Flag_battle_aiPlayerUseChipAction_8017AB4(0x80C, (uintptr_t)player);
    }

    update_ai_chip_wobble(player);
    return (uintptr_t)player;
}

Next battle_aiPlayerUseChipAction_8017AB4(void) {
    R5 = ai_player_use_chip_action(R4, G(BattleObject, R5), R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_ai_dispatchQueuedAttacks_8017BC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
typedef struct { u32 flags; u32 ai_data; } call_GetAIDataUnk0x48Flag_result;
/* generated wrapper: GetAIDataUnk0x48Flag calls its typed function read_ai_data_flags_GetAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline call_GetAIDataUnk0x48Flag_result call_GetAIDataUnk0x48Flag(BattleObject *battle_object) {
    struct AIDataFlagsResult_GetAIDataUnk0x48Flag result = read_ai_data_flags_GetAIDataUnk0x48Flag(battle_object);
    return (call_GetAIDataUnk0x48Flag_result){ result.flags, (u32)(uintptr_t)result.ai_data };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_runBeastTransformationAction_8014A38_result;
/* register form: generated wrapper: battle_runBeastTransformationAction_8014A38 has no typed C interface yet */
static inline call_battle_runBeastTransformationAction_8014A38_result call_battle_runBeastTransformationAction_8014A38(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runBeastTransformationAction_8014A38);
    return (call_battle_runBeastTransformationAction_8014A38_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_ai_dispatchHitElementHandler_result;
/* register form: generated wrapper: ai_dispatchHitElementHandler has no typed C interface yet */
static inline call_ai_dispatchHitElementHandler_result call_ai_dispatchHitElementHandler(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ai_dispatchHitElementHandler);
    return (call_ai_dispatchHitElementHandler_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_applyHitElementEffect_result;
/* register form: generated wrapper: battle_applyHitElementEffect has no typed C interface yet */
static inline call_battle_applyHitElementEffect_result call_battle_applyHitElementEffect(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_applyHitElementEffect);
    return (call_battle_applyHitElementEffect_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_802D926_result;
/* register form: generated wrapper: sub_802D926 has no typed C interface yet */
static inline call_sub_802D926_result call_sub_802D926(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_802D926);
    return (call_sub_802D926_result){ R5, R8, R9, R10, R11, R12 };
}

AIDataFlags read_ai_data_flags(BattleObject *battle_object);
/* generated wrapper: GetAIData_Unk_44_Flag calls its typed function read_ai_data_flags directly (C values, no guest registers) */
static inline u32 call_GetAIData_Unk_44_Flag(BattleObject *battle_object) {
    return read_ai_data_flags(battle_object).flags;
}

ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
/* generated wrapper: ClearAIData_Unk_44_Flag calls its typed function clear_ai_data_flags_ClearAIData_Unk_44_Flag directly (C values, no guest registers) */
static inline void call_ClearAIData_Unk_44_Flag_battle_ai_dispatchQueuedAttacks_8017BC0(u32 mask, BattleObject *battle_object) {
    clear_ai_data_flags_ClearAIData_Unk_44_Flag(mask, battle_object);
}

AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);
/* generated wrapper: SetAIDataUnk0x48Flag calls its typed function set_ai_data_flag_bits directly (C values, no guest registers) */
static inline void call_SetAIDataUnk0x48Flag(u32 flag_bits, BattleObject *battle_object) {
    set_ai_data_flag_bits(flag_bits, battle_object);
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_object_setAttack0_result;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result call_object_setAttack0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_ai_dispatchQueuedAttacks_8017BC0: 08017BC0-08017CC0 THUMB, bn6f asm00_2.s:20753.
 * Runs the first pending AI request (word 0x48), or else turns the first queued bit
 * (word 0x44) into a 0x48 request and starts attack 0x1C. Returns r5 and r8-r12. */

/* Results of this dispatch: r5 and r8-r12 as the original leaves them. */
typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} DispatchRegs;

/* Offset of the attack-variable block (the original's r7) inside the AI data block. */
#define AI_ATTACK_VARS_OFFSET 0xA0

/* Request bits in AI data word 0x48, checked in this order. */
#define AI_REQ48_BEAST_TRANSFORM 0x80
#define AI_REQ48_HIT_DISPATCH    0x100
#define AI_REQ48_HIT_EFFECT      0x1000
#define AI_REQ48_ATTACK_RESET    0x2000

/* Queued bits in AI data word 0x44, checked in this order. Each one becomes a 0x48 request.
 * The last two masks are literal-pool values in the original (LCDControl and ROM start),
 * used as bit masks there too. */
#define AI_QUEUE44_BEAST_TRANSFORM 0x4000
#define AI_QUEUE44_HIT_DISPATCH    0x40
#define AI_QUEUE44_HIT_EFFECT      A_LCDControl
#define AI_QUEUE44_ATTACK_RESET    A__text

/* Consume one queued bit, post the matching 0x48 request, then start attack 0x1C. */
static void queue_request_and_set_attack(BattleObject *battleObj, u32 queueBit, u32 requestBit) {
    call_ClearAIData_Unk_44_Flag_battle_ai_dispatchQueuedAttacks_8017BC0(queueBit, battleObj);
    call_SetAIDataUnk0x48Flag(requestBit, battleObj);
    call_object_setAttack0(0x1C, (u32)(uintptr_t)battleObj);
}

static DispatchRegs battle_ai_dispatchQueuedAttacks(BattleObject *battleObj, u32 r2, u32 r4,
                                                    u32 r8, u32 r9, u32 r10, u32 r11, u32 r12) {
    /* Returned unchanged by paths where no callee changes these registers. */
    DispatchRegs unchanged = {(u32)(uintptr_t)battleObj, r8, r9, r10, r11, r12};
    AIData *aiData = battleObj->AIDataPtr;
    AIAttackVars *attackVars = G(AIAttackVars, (uintptr_t)aiData + AI_ATTACK_VARS_OFFSET);
    call_GetAIDataUnk0x48Flag_result req;
    u32 queued;

    /* Pending 0x48 requests, in priority order. r3 from the last GetAIDataUnk0x48Flag
     * call is an input to two of the callees below. */
    req = call_GetAIDataUnk0x48Flag(battleObj);
    if (req.flags & AI_REQ48_BEAST_TRANSFORM) {
        call_battle_runBeastTransformationAction_8014A38_result res =
            call_battle_runBeastTransformationAction_8014A38(r2, r4, (u32)(uintptr_t)battleObj, (uintptr_t)aiData, (uintptr_t)attackVars,
                                                             r8, r9, r11, r12);
        return (DispatchRegs){res.r5, res.r8, res.r9, res.r10, res.r11, res.r12};
    }

    req = call_GetAIDataUnk0x48Flag(battleObj);
    if (req.flags & AI_REQ48_HIT_DISPATCH) {
        call_ai_dispatchHitElementHandler_result res =
            call_ai_dispatchHitElementHandler((u32)(uintptr_t)battleObj, (uintptr_t)aiData, (uintptr_t)attackVars);
        return (DispatchRegs){res.r5, res.r8, res.r9, res.r10, res.r11, res.r12};
    }

    req = call_GetAIDataUnk0x48Flag(battleObj);
    if (req.flags & AI_REQ48_HIT_EFFECT) {
        call_battle_applyHitElementEffect_result res =
            call_battle_applyHitElementEffect(r2, req.ai_data, r4, (u32)(uintptr_t)battleObj, (uintptr_t)aiData, (uintptr_t)attackVars,
                                              r8, r9, r11, r12);
        return (DispatchRegs){res.r5, res.r8, res.r9, res.r10, res.r11, res.r12};
    }

    req = call_GetAIDataUnk0x48Flag(battleObj);
    if (req.flags & AI_REQ48_ATTACK_RESET) {
        attackVars->AiDifficultyTier = 0;
        call_sub_802D926_result res =
            call_sub_802D926(r2, req.ai_data, r4, (u32)(uintptr_t)battleObj, (uintptr_t)aiData, (uintptr_t)attackVars, r8, r9, r11, r12);
        return (DispatchRegs){res.r5, res.r8, res.r9, res.r10, res.r11, res.r12};
    }

    /* No pending request: look for a queued bit in word 0x44. */
    queued = call_GetAIData_Unk_44_Flag(battleObj);
    if (queued & AI_QUEUE44_BEAST_TRANSFORM) {
        queue_request_and_set_attack(battleObj, AI_QUEUE44_BEAST_TRANSFORM,
                                     AI_REQ48_BEAST_TRANSFORM);
        return unchanged;
    }

    queued = call_GetAIData_Unk_44_Flag(battleObj);
    if (queued & AI_QUEUE44_HIT_DISPATCH) {
        call_ClearAIData_Unk_44_Flag_battle_ai_dispatchQueuedAttacks_8017BC0(AI_QUEUE44_HIT_DISPATCH, battleObj);
        call_SetAIDataUnk0x48Flag(AI_REQ48_HIT_DISPATCH, battleObj);
        /* Clear the pending state action; if it reads back empty, take the current one. */
        battleObj->PendingStateAction = 0;
        if (battleObj->PendingStateAction == 0) {
            battleObj->PendingStateAction = battleObj->CurStateActionPhaseAndPhaseInitialized;
        }
        call_object_setAttack0(0x1C, (u32)(uintptr_t)battleObj);
        return unchanged;
    }

    queued = call_GetAIData_Unk_44_Flag(battleObj);
    if (queued & AI_QUEUE44_HIT_EFFECT) {
        queue_request_and_set_attack(battleObj, AI_QUEUE44_HIT_EFFECT, AI_REQ48_HIT_EFFECT);
        return unchanged;
    }

    queued = call_GetAIData_Unk_44_Flag(battleObj);
    if (queued & AI_QUEUE44_ATTACK_RESET) {
        queue_request_and_set_attack(battleObj, AI_QUEUE44_ATTACK_RESET, AI_REQ48_ATTACK_RESET);
        return unchanged;
    }

    return unchanged;
}

/* Thin adapter: r2, r4, r5, r8-r12 in; r5, r8-r12 out. r6/r7 are restored to their entry
 * values, as the original's push/pop does. */
Next battle_ai_dispatchQueuedAttacks_8017BC0(void) {
    /* register form: the callees need r6/r7 set to the AI data and attack-variable pointers,
     * and the original restores the entry values of r6/r7 on every exit (push/pop), so the
     * entry values are kept here and written back after the call. */
    u32 entryR6 = R6, entryR7 = R7;
    DispatchRegs regs = battle_ai_dispatchQueuedAttacks(G(BattleObject, R5), R2, R4, R8, R9, R10, R11, R12);
    /* Output registers r5 and r8-r12. */
    R5 = regs.r5, R8 = regs.r8, R9 = regs.r9, R10 = regs.r10, R11 = regs.r11, R12 = regs.r12;
    R6 = entryR6, R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── battle_runMoveSubState ── */
/* battle_runMoveSubState: 08017CC0. Runs the handler for the battle object's current move sub-state.
 * The table at A_off_8017CD4 holds three handler addresses (thumb bit set), and the sub-state byte
 * is used directly as a byte offset into it (entries at +0, +4, +8). */

/* Calls a move sub-state handler through its code address. The handler takes the sub-state index
 * in r0, the handler address in r1, and the battle object in r5, so those registers are set here
 * and the handler's results are left in registers for the caller. */
/* register form: the handler reads the battle object from r5, which C parameters cannot express */
static void call_move_substate_handler_battle_runMoveSubState(u32 handler, u32 substate_index, u32 object) {
    R0 = substate_index;
    R1 = handler;
    R5 = object;
    GUEST_CALL_ADDR(handler);
}

/* Looks up the handler for the object's move sub-state and runs it. */
static void run_move_substate(Rec_run_move_substate_object *object) {
    u32 substate_index = object->MoveSubState;
    u32 handler = off_8017CD4[substate_index / sizeof(*off_8017CD4)];
    call_move_substate_handler_battle_runMoveSubState(handler, substate_index, (u32)(uintptr_t)object);
}

/* battle_runMoveSubState(r5 = battle object). Results come from the handler, so no outputs are set here. */
Next battle_runMoveSubState(void) {
    run_move_substate(G(Rec_run_move_substate_object, R5));
    RETURN_TO_CALLER();
}

/* ── object_continuePanelMoveStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_object_continuePanelMoveStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_object_continuePanelMoveStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_object_continuePanelMoveStep;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_object_continuePanelMoveStep call_object_updateCollisionPanels_object_continuePanelMoveStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_object_continuePanelMoveStep){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_object_continuePanelMoveStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { bool c, v; } call_object_removePanelReserve_result_object_continuePanelMoveStep;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_object_continuePanelMoveStep call_object_removePanelReserve_object_continuePanelMoveStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_object_continuePanelMoveStep){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4; bool c, v; } call_battle_getHitSlideDelta_result_object_continuePanelMoveStep;
/* register form: generated wrapper: battle_getHitSlideDelta has no typed C interface yet */
static inline call_battle_getHitSlideDelta_result_object_continuePanelMoveStep call_battle_getHitSlideDelta_object_continuePanelMoveStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getHitSlideDelta);
    return (call_battle_getHitSlideDelta_result_object_continuePanelMoveStep){ R0, R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_800F50C_result;
/* register form: generated wrapper: sub_800F50C has no typed C interface yet */
static inline call_sub_800F50C_result call_sub_800F50C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_800F50C);
    return (call_sub_800F50C_result){ R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_reservePanel_result_object_continuePanelMoveStep;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_object_continuePanelMoveStep call_object_reservePanel_object_continuePanelMoveStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_object_continuePanelMoveStep){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object-level constants used by the panel move step. */
#define PANEL_FLAG_SET_MOVING    0x00100000u  /* 1 << 20, passed to object_setFlag1 */
#define PANEL_FLAG_CLEAR_MOVING  0x00001040u  /* passed to object_clearFlag */
#define PHASE_BLOCKED            0x18u        /* CurPhase once the move is blocked */
#define MOVE_SUBSTATE_BLOCKED    8u           /* also the r0 result when blocked */
#define MOVE_SUBSTATE_MOVING     4u           /* also the r0 result when moving on */
#define X_VELOCITY_PER_DIR       0x000A0000u
#define Y_VELOCITY_PER_DIR       0x00060000u

/* Blocked: the target panel cannot be entered. Record the blocked phase and
 * sub-state, and return the value the original leaves in r0 (8). */
static u32 enter_blocked_move_state(BattleObject *obj) {
    obj->CurPhase = PHASE_BLOCKED;
    obj->MoveSubState = MOVE_SUBSTATE_BLOCKED;
    return MOVE_SUBSTATE_BLOCKED;
}

/* Finish the panel hop: snap the object onto its future panel, release the old
 * reservation, then either start moving toward the next panel (returns 4) or
 * enter the blocked state (returns 8). */
static u32 continue_panel_move_step(BattleObject *obj) {
    call_object_setFlag1_object_continuePanelMoveStep(PANEL_FLAG_SET_MOVING, (u32)(uintptr_t)obj);
    ST32((u32)(uintptr_t)obj + oBattleObject_RelatedObject1Ptr, 0);
    obj->PanelXY = obj->FuturePanelXY;
    call_object_setCoordinatesFromPanels_object_continuePanelMoveStep((u32)(uintptr_t)obj);
    call_object_updateCollisionPanels_object_continuePanelMoveStep((u32)(uintptr_t)obj);
    call_object_clearFlag_object_continuePanelMoveStep(PANEL_FLAG_CLEAR_MOVING, (u32)(uintptr_t)obj);

    u32 future_x = obj->FuturePanelX;
    u32 future_y = obj->FuturePanelY;
    call_object_removePanelReserve_object_continuePanelMoveStep(future_x, future_y, (u32)(uintptr_t)obj);

    /* Slide delta toward the contact panel, plus the phase-initialized flag. */
    call_battle_getHitSlideDelta_result_object_continuePanelMoveStep hit = call_battle_getHitSlideDelta_object_continuePanelMoveStep((u32)(uintptr_t)obj);
    obj->ContactPanelOffsetX = hit.r0;
    obj->ContactOffsetY = hit.r1;
    obj->PhaseInitialized = hit.r2;
    if (hit.r2 == 0)
        return enter_blocked_move_state(obj);

    /* Target panel = current panel + slide delta. */
    u32 target_x = hit.r0 + (u32)obj->PanelX;
    u32 target_y = hit.r1 + (u32)obj->PanelY;
    if (call_sub_800F50C(target_x, target_y).z)
        return enter_blocked_move_state(obj);

    /* Target is free: set velocity from the signed direction bytes at +0x1C/+0x1D. */
    s32 dir_x = (s8)obj->ContactPanelOffsetX;
    s32 dir_y = (s8)obj->ContactOffsetY;
    obj->XVelocity = (u32)dir_x * X_VELOCITY_PER_DIR;
    obj->YVelocity = (u32)dir_y * Y_VELOCITY_PER_DIR;

    obj->FuturePanelX = target_x;
    obj->FuturePanelY = target_y;
    call_object_reservePanel_object_continuePanelMoveStep(target_x, target_y, (u32)(uintptr_t)obj);

    obj->MoveSubState = MOVE_SUBSTATE_MOVING;
    return MOVE_SUBSTATE_MOVING;
}

/* object_continuePanelMoveStep: r5 = object. Returns r0 = 4 (moving) or 8 (blocked).
 * N and Z follow the returned value (as MOVS does); C and V are left as the last
 * callee set them. */
Next object_continuePanelMoveStep(void) {
    R0 = continue_panel_move_step(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8017D64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_sub_8017D64;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_sub_8017D64 call_object_getCoordinatesForPanels_sub_8017D64(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_sub_8017D64){ R0, R1 };
}

typedef struct { u32 r0, r3; } call_IsR2BetweenR0AndR1_result_sub_8017D64;
/* register form: generated wrapper: IsR2BetweenR0AndR1 has no typed C interface yet */
static inline call_IsR2BetweenR0AndR1_result_sub_8017D64 call_IsR2BetweenR0AndR1_sub_8017D64(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(IsR2BetweenR0AndR1);
    return (call_IsR2BetweenR0AndR1_result_sub_8017D64){ R0, R3 };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_8017D64;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_8017D64 call_object_removePanelReserve_sub_8017D64(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_8017D64){ R3 };
}

typedef struct { PanelData *r0; u32 r3; } call_object_getPanelDataOffset_result_sub_8017D64;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_sub_8017D64 call_object_getPanelDataOffset_sub_8017D64(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_sub_8017D64){ G(PanelData, R0), R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7; bool z, n; } call_sub_800F50C_result_sub_8017D64;
/* register form: generated wrapper: sub_800F50C has no typed C interface yet */
static inline call_sub_800F50C_result_sub_8017D64 call_sub_800F50C_sub_8017D64(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_800F50C);
    return (call_sub_800F50C_result_sub_8017D64){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_reservePanel_result_sub_8017D64;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_8017D64 call_object_reservePanel_sub_8017D64(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_8017D64){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_8017D64(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r0, r1, r2, r3, r6; bool z, n, c, v; } call_object_updateCollisionPanels_result_sub_8017D64;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_8017D64 call_object_updateCollisionPanels_sub_8017D64(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_8017D64){ R0, R1, R2, R3, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_sub_8017D64;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_sub_8017D64 call_object_setPanelsFromCoordinates_sub_8017D64(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_sub_8017D64){ R5, R6 };
}

/* sub_8017D64 (bn6f 0x08017D64): moves a battle object one step toward its
 * future panel and resolves the panel it lands on.
 * The adapter writes r0 and sets N/Z from the value returned here, matching
 * the original's last flag-setting instruction. */

typedef struct {
    u32 r0;
    u32 flags_value;   /* N/Z as an ALU result: 0 sets Z, bit 31 sets N */
} step_result;

/* N/Z as an ALU result would set them: zero gives Z, negative gives N. */
static u32 flags_value_from(bool zero, bool negative) {
    if (zero)
        return 0;
    return negative ? 0x80000000u : 1u;
}

/* register form: the original holds the probed panel in r6/r7 (and the Y offset
 * in r2) across the probe call, and r6/r7 are left that way for the caller */
static void keep_probe_registers(u32 probe_x, u32 probe_y, u32 offset_y) {
    R2 = offset_y;
    R6 = probe_x;
    R7 = probe_y;
}

/* The object reached its target: adopt the future panel, refresh collision
 * state and switch to the next move phase. Ends with r0 = 8 (MOVS #8). */
static step_result finish_move(BattleObject *obj) {
    step_result out;
    obj->PanelXY = obj->FuturePanelXY;
    call_object_setCoordinatesFromPanels_sub_8017D64((u32)(uintptr_t)obj);
    call_object_updateCollisionPanels_sub_8017D64((u32)(uintptr_t)obj);
    obj->CurPhase = 0x14;
    obj->MoveSubState = 8;
    out.r0 = 8;
    out.flags_value = 8;
    return out;
}

/* The object has entered a new panel: release its old reservation and handle
 * the panel it is entering. */
static void leave_old_panel(BattleObject *obj) {
    call_object_removePanelReserve_sub_8017D64(obj->FuturePanelX,
                                   obj->FuturePanelY,
                                   (u32)(uintptr_t)obj);

    /* Primary element 2 panels need no special handling. */
    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->PrimaryElement == 2)
        return;

    call_object_getPanelDataOffset_result_sub_8017D64 panel =
        call_object_getPanelDataOffset_sub_8017D64(obj->FuturePanelX,
                                       obj->FuturePanelY);

    /* Panel type 7 bumps the phase counter. */
    if (panel.r0->Type == 7)
        obj->PhaseInitialized = (u32)obj->PhaseInitialized + 1;
}

static step_result move_battle_object(BattleObject *obj) {
    step_result out;

    /* Pixel coordinates of the future panel. */
    call_object_getCoordinatesForPanels_result_sub_8017D64 target =
        call_object_getCoordinatesForPanels_sub_8017D64(obj->FuturePanelX,
                                            obj->FuturePanelY);
    u32 target_x = target.r0;
    u32 target_y = target.r1;

    /* Advance X and check whether it has reached the target column. */
    u32 old_x = obj->XCoord;
    u32 new_x = old_x + obj->XVelocity;
    obj->XCoord = new_x;
    bool arrived = call_IsR2BetweenR0AndR1_sub_8017D64(new_x, old_x, target_x).r0 != 0;

    /* Otherwise advance Y and check the target row. */
    if (!arrived) {
        u32 old_y = obj->YCoord;
        u32 new_y = old_y + obj->YVelocity;
        obj->YCoord = new_y;
        arrived = call_IsR2BetweenR0AndR1_sub_8017D64(new_y, old_y, target_y).r0 != 0;
    }

    /* Still in transit: keep panels in sync with the coordinates. */
    if (!arrived) {
        call_object_setPanelsFromCoordinates_result_sub_8017D64 synced =
            call_object_setPanelsFromCoordinates_sub_8017D64((u32)(uintptr_t)obj);
        call_object_updateCollisionPanels_result_sub_8017D64 panels =
            call_object_updateCollisionPanels_sub_8017D64(synced.r5);
        out.r0 = panels.r0;
        out.flags_value = flags_value_from(panels.z, panels.n);
        return out;
    }

    /* Entered a new panel. */
    leave_old_panel(obj);

    /* Count down the phase counter; at zero or below, the move is finished. */
    s32 phase_left = (s32)obj->PhaseInitialized - 1;
    obj->PhaseInitialized = (u32)phase_left;
    if (phase_left <= 0)
        return finish_move(obj);

    /* Probe the panel one signed offset beyond the future panel (offsets 0x1C/0x1D). */
    u32 probe_x = (u32)obj->FuturePanelX + (u32)(s8)obj->ContactPanelOffsetX;
    u32 offset_y = (u32)(s8)obj->ContactOffsetY;
    u32 probe_y = (u32)obj->FuturePanelY + offset_y;
    keep_probe_registers(probe_x, probe_y, offset_y);
    call_sub_800F50C_result_sub_8017D64 probe = call_sub_800F50C_sub_8017D64(probe_x, probe_y);
    if (probe.z)
        return finish_move(obj);

    /* Probe succeeded: move the future panel there and reserve it. */
    obj->FuturePanelX = probe_x;
    obj->FuturePanelY = probe_y;
    call_object_reservePanel_result_sub_8017D64 reserved =
        call_object_reservePanel_sub_8017D64(probe_x, probe_y, (u32)(uintptr_t)obj);
    out.r0 = reserved.r0;
    out.flags_value = flags_value_from(reserved.z, reserved.n);
    return out;
}

/* sub_8017D64: r5 = battle object. r4 is restored; N/Z and r0 come from the typed result. */
Next sub_8017D64(void) {
    u32 entry_r4 = R4;
    step_result res = move_battle_object(G(BattleObject, R5));
    R0 = res.r0;
    R4 = entry_r4;
    SET_FLAGS_NZ(res.flags_value);
    RETURN_TO_CALLER();
}

/* ── sub_8017E0A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_clearFlag_result_sub_8017E0A;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_sub_8017E0A call_object_clearFlag_sub_8017E0A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_sub_8017E0A){ R1, R2 };
}

/* The two operands of an ADDS that yields the final r0 and N/Z/C/V. */
typedef struct {
    u32 lhs;
    u32 rhs;
} PhaseCountdownResult_sub_8017E0A;

#define PHASE_END_OBJECT_FLAG (1u << 20)

/* Tick down the battle object's phase counter. When it was already zero, clear
 * object flag bit 20 and switch to the pending state/action. */
static PhaseCountdownResult_sub_8017E0A count_down_phase_then_apply_pending(BattleObject *object) {
    u32 phase = object->CurPhase;

    object->CurPhase = phase - 1;
    if (phase != 0) {
        /* still counting: r0 = phase - 1, flags as for the subtraction */
        PhaseCountdownResult_sub_8017E0A counting = { phase, 0xFFFFFFFFu };
        return counting;
    }

    call_object_clearFlag_sub_8017E0A(PHASE_END_OBJECT_FLAG, (u32)(uintptr_t)object);

    u32 pendingStateAction = object->PendingStateAction;
    object->CurStateActionPhaseAndPhaseInitialized = pendingStateAction;
    object->PendingStateAction = 0;

    /* r0 = 0, Z set, C and V clear */
    PhaseCountdownResult_sub_8017E0A finished = { 0, 0 };
    return finished;
}

/* sub_8017E0A(r5 = battle object) -> r0, nz, c, v (r1, r2 as object_clearFlag leaves them) */
Next sub_8017E0A(void) {
    PhaseCountdownResult_sub_8017E0A result = count_down_phase_then_apply_pending(G(BattleObject, R5));
    R0 = result.lhs + result.rhs;
    SET_FLAGS_ADD(result.lhs, result.rhs);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchMoveSubState ── */
/* Move sub-state handler table: A_off_8017E38 holds one handler address per sub-state.
 * The original indexes it with the raw MoveSubState byte (no scaling), so the same
 * offset is used here. */

/* Register form: the handler is entered with r0 = MoveSubState and r1 = handler address,
 * and returns through lr (mov lr, pc; bx r1), which plain C cannot express. */
static void call_move_substate_handler_ai_dispatchMoveSubState(u32 sub_state, u32 handler) {
    GUEST_CALL_ADDR(handler);
}

/* Look up and run the move handler for the battle object's current MoveSubState. */
static void dispatch_move_substate_ai_dispatchMoveSubState(Rec_dispatch_move_substate_ai_dispatchMoveSubState_object *object) {
    u32 sub_state = object->MoveSubState;
    u32 handler = off_8017E38[sub_state / sizeof(*off_8017E38)];
    call_move_substate_handler_ai_dispatchMoveSubState(sub_state, handler);
}

/* ai_dispatchMoveSubState: r5 = battle object. Runs the handler selected by its sub-state. */
Next ai_dispatchMoveSubState(void) {
    dispatch_move_substate_ai_dispatchMoveSubState(G(Rec_dispatch_move_substate_ai_dispatchMoveSubState_object, R5));
    RETURN_TO_CALLER();
}

/* ── ai_beginPanelSlideMove ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_ai_beginPanelSlideMove(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_ai_beginPanelSlideMove(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_ai_beginPanelSlideMove;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_beginPanelSlideMove call_object_updateCollisionPanels_ai_beginPanelSlideMove(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_beginPanelSlideMove){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_ai_beginPanelSlideMove(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { bool c, v; } call_object_removePanelReserve_result_ai_beginPanelSlideMove;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_beginPanelSlideMove call_object_removePanelReserve_ai_beginPanelSlideMove(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_beginPanelSlideMove){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; bool c, v; } call_battle_getHitSlideDelta_result;
/* register form: generated wrapper: battle_getHitSlideDelta has no typed C interface yet */
static inline call_battle_getHitSlideDelta_result call_battle_getHitSlideDelta(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getHitSlideDelta);
    return (call_battle_getHitSlideDelta_result){ R0, R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_object_getPanelParameters_result;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result call_object_getPanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result){ R0 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_ai_checkPanelForDirection_result;
/* register form: generated wrapper: ai_checkPanelForDirection has no typed C interface yet */
static inline call_ai_checkPanelForDirection_result call_ai_checkPanelForDirection(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(ai_checkPanelForDirection);
    return (call_ai_checkPanelForDirection_result){ R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_object_isPanelStandable_result;
/* register form: generated wrapper: object_isPanelStandable has no typed C interface yet */
static inline call_object_isPanelStandable_result call_object_isPanelStandable(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isPanelStandable);
    return (call_object_isPanelStandable_result){ R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object flags cleared once the slide is set up, and the flag set while it runs. */
enum {
    SLIDE_SET_FLAG1     = 1 << 20,
    SLIDE_CLEAR_FLAGS   = 0x1040,
    SLIDE_PANEL_FLAG    = 0x20,     /* panel parameter bit that picks the table's odd entries */
    SLIDE_X_VELOCITY    = 0xA0000,  /* per panel of horizontal movement */
    SLIDE_Y_VELOCITY    = 0x60000,  /* per panel of vertical movement */
    SLIDE_STEP_X        = 0x1C,     /* signed panel step of the slide */
    SLIDE_STEP_Y        = 0x1D
};

typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_a;   /* flag_a + flag_b reproduces the final C and V flags */
    u32 flag_b;
} PanelSlideResult;

/* register form: the panel checks take only x, y and the object as arguments, but they
 * hand r2 and r3 back according to what those held on entry, and both are outputs of
 * ai_beginPanelSlideMove. No wrapper parameter can set them. */
static void set_panel_check_leftovers(u32 direction, u32 panel_y) {
    R2 = direction;
    R3 = panel_y;
}

/* The slide is blocked: end the current phase. C and V stay as the panel check left them. */
static PanelSlideResult stop_panel_slide(BattleObject *obj, u32 check_r1, bool c, bool v) {
    PanelSlideResult result;

    obj->CurPhase = 0x18;
    obj->MoveSubState = 8;

    result.r0 = 8;
    result.r1 = check_r1;
    if (c && v) {
        result.flag_a = 0x80000000u;
        result.flag_b = 0x80000000u;
    } else if (c) {
        result.flag_a = 0xFFFFFFFFu;
        result.flag_b = 1;
    } else if (v) {
        result.flag_a = 0x7FFFFFFFu;
        result.flag_b = 1;
    } else {
        result.flag_a = 0;
        result.flag_b = 0;
    }
    return result;
}

/* Finish the current panel move, then try to start a slide to the next panel
 * in the direction given by the hit. */
static PanelSlideResult begin_panel_slide_move(BattleObject *obj) {
    call_object_setFlag1_ai_beginPanelSlideMove(SLIDE_SET_FLAG1, (u32)(uintptr_t)obj);
    ST32((u32)(uintptr_t)obj + oBattleObject_RelatedObject1Ptr, 0);

    /* snap onto the panel that was being moved to */
    obj->PanelXY = obj->FuturePanelXY;
    call_object_setCoordinatesFromPanels_ai_beginPanelSlideMove((u32)(uintptr_t)obj);
    call_object_updateCollisionPanels_ai_beginPanelSlideMove((u32)(uintptr_t)obj);
    call_object_clearFlag_ai_beginPanelSlideMove(SLIDE_CLEAR_FLAGS, (u32)(uintptr_t)obj);
    {
        u32 future_x = obj->FuturePanelX;
        u32 future_y = obj->FuturePanelY;
        call_object_removePanelReserve_ai_beginPanelSlideMove(future_x, future_y, (u32)(uintptr_t)obj);
    }

    call_battle_getHitSlideDelta_result delta = call_battle_getHitSlideDelta((u32)(uintptr_t)obj);
    obj->ContactPanelOffsetX = delta.r0;
    obj->ContactOffsetY = delta.r1;
    obj->DirectionAngle = delta.r3;
    obj->PhaseInitialized = 6;

    /* pick the table entry from the direction, the X offset and the current panel */
    u32 index = 0;
    u32 direction = obj->DirectionAngle;
    if (direction != 1)
        index += 4;
    if (obj->ContactPanelOffsetX != direction)
        index += 2;
    {
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        if (call_object_getPanelParameters(panel_x, panel_y).r0 & SLIDE_PANEL_FLAG)
            index += 1;
    }

    u32 new_direction = byte_8017F24[index];
    obj->DirectionAngle = new_direction;

    u32 panel_y = obj->PanelY;
    u32 target_x = (u32)(s8)obj->ContactPanelOffsetX + (u32)obj->PanelX;
    u32 target_y = (u32)(s8)obj->ContactOffsetY + panel_y;

    set_panel_check_leftovers(direction, panel_y);
    if (new_direction != 0) {
        call_ai_checkPanelForDirection_result check =
            call_ai_checkPanelForDirection(target_x, target_y, (u32)(uintptr_t)obj);
        if (check.z)
            return stop_panel_slide(obj, check.r1, check.c, check.v);
    } else {
        call_object_isPanelStandable_result check =
            call_object_isPanelStandable(target_x, target_y);
        if (check.z)
            return stop_panel_slide(obj, check.r1, check.c, check.v);
    }

    /* slide toward the target panel */
    obj->XVelocity = (u32)SLIDE_X_VELOCITY * (u32)(s8)obj->ContactPanelOffsetX;
    obj->YVelocity = (u32)SLIDE_Y_VELOCITY * (u32)(s8)obj->ContactOffsetY;
    obj->FuturePanelX = target_x;
    obj->FuturePanelY = target_y;
    obj->MoveSubState = 4;

    PanelSlideResult result;
    result.r0 = 4;
    result.r1 = target_y;
    result.flag_a = 0;   /* C and V clear */
    result.flag_b = 0;
    return result;
}

/* ai_beginPanelSlideMove(r5 = battle object) -> r0, r1, nz, c, v */
Next ai_beginPanelSlideMove(void) {
    PanelSlideResult result = begin_panel_slide_move(G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.flag_a, result.flag_b);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── sub_8017F38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_sub_8017F38;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_sub_8017F38 call_object_getCoordinatesForPanels_sub_8017F38(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_sub_8017F38){ R0, R1 };
}

typedef struct { u32 r0, r3; } call_IsR2BetweenR0AndR1_result_sub_8017F38;
/* register form: generated wrapper: IsR2BetweenR0AndR1 has no typed C interface yet */
static inline call_IsR2BetweenR0AndR1_result_sub_8017F38 call_IsR2BetweenR0AndR1_sub_8017F38(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(IsR2BetweenR0AndR1);
    return (call_IsR2BetweenR0AndR1_result_sub_8017F38){ R0, R3 };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_8017F38;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_8017F38 call_object_removePanelReserve_sub_8017F38(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_8017F38){ R3 };
}

typedef struct { PanelData *r0; u32 r3; } call_object_getPanelDataOffset_result_sub_8017F38;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_sub_8017F38 call_object_getPanelDataOffset_sub_8017F38(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_sub_8017F38){ G(PanelData, R0), R3 };
}

typedef struct { u32 r2, r3, r5, r6, r7; bool z, n; } call_object_isPanelStandable_result_sub_8017F38;
/* register form: generated wrapper: object_isPanelStandable has no typed C interface yet */
static inline call_object_isPanelStandable_result_sub_8017F38 call_object_isPanelStandable_sub_8017F38(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isPanelStandable);
    return (call_object_isPanelStandable_result_sub_8017F38){ R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r5, r6, r7; bool z, n; } call_ai_checkPanelForDirection_result_sub_8017F38;
/* register form: generated wrapper: ai_checkPanelForDirection has no typed C interface yet */
static inline call_ai_checkPanelForDirection_result_sub_8017F38 call_ai_checkPanelForDirection_sub_8017F38(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(ai_checkPanelForDirection);
    return (call_ai_checkPanelForDirection_result_sub_8017F38){ R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_8017F38(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r0, r1, r2, r3, r6; bool z, n, c, v; } call_object_updateCollisionPanels_result_sub_8017F38;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_8017F38 call_object_updateCollisionPanels_sub_8017F38(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_8017F38){ R0, R1, R2, R3, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_sub_8017F38;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_sub_8017F38 call_object_setPanelsFromCoordinates_sub_8017F38(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_sub_8017F38){ R5, R6 };
}

/* Signed per-step panel offsets of the slide (bytes at +0x1C / +0x1D of the battle object). */
#define SLIDE_PANEL_STEP_X 0x1C
#define SLIDE_PANEL_STEP_Y 0x1D

typedef struct {
    u32 r0, r1;
    u32 nzValue;      /* gives the final N/Z flags */
    u32 addA, addB;   /* addA + addB gives the final C/V flags */
} SlideStepResult;

/* register form: the original holds the next panel in r6/r7 across the panel check and returns
 * them to its caller (also through the slide-ending calls); no wrapper takes r6/r7 as arguments. */
static void hold_next_panel(u32 panelX, u32 panelY) {
    R6 = panelX;
    R7 = panelY;
}

/* Build the result, encoding the wanted C and V flags as the operands of an addition. */
static SlideStepResult slide_result(u32 r0, u32 r1, u32 nzValue, bool carry, bool overflow) {
    SlideStepResult result;

    result.r0 = r0;
    result.r1 = r1;
    result.nzValue = nzValue;
    if (carry && overflow) {
        result.addA = 0x80000000;
        result.addB = 0x80000000;
    } else if (carry) {
        result.addA = 1;
        result.addB = 0xFFFFFFFF;
    } else if (overflow) {
        result.addA = 0x7FFFFFFF;
        result.addB = 1;
    } else {
        result.addA = 0;
        result.addB = 0;
    }
    return result;
}

/* Advance one velocity axis; true once the new position has reached or passed the target. */
static bool advance_axis(u32 *positionAddr, u32 *velocityAddr, u32 target) {
    u32 oldPosition = *positionAddr;
    u32 newPosition = *velocityAddr + oldPosition;

    *positionAddr = newPosition;
    return call_IsR2BetweenR0AndR1_sub_8017F38(newPosition, oldPosition, target).r0 != 0;
}

/* Stop the slide on the current future panel and switch the object to its next phase. */
static SlideStepResult finish_slide(BattleObject *obj) {
    obj->PanelXY = obj->FuturePanelXY;
    call_object_setCoordinatesFromPanels_sub_8017F38((u32)(uintptr_t)obj);
    call_object_updateCollisionPanels_result_sub_8017F38 collision = call_object_updateCollisionPanels_sub_8017F38((u32)(uintptr_t)obj);

    obj->CurPhase = 0x14;
    obj->MoveSubState = 8;
    return slide_result(8, collision.r1, 8, collision.c, collision.v);
}

/* One frame of a panel-to-panel slide: move toward the future panel, and on arrival
 * either aim at the next panel or end the slide. */
static SlideStepResult slide_step(BattleObject *obj) {
    call_object_getCoordinatesForPanels_result_sub_8017F38 target = call_object_getCoordinatesForPanels_sub_8017F38(
        obj->FuturePanelX, obj->FuturePanelY);

    /* Y only moves if X has not arrived yet. */
    bool arrived = advance_axis(&obj->XCoord, &obj->XVelocity, target.r0)
        || advance_axis(&obj->YCoord, &obj->YVelocity, target.r1);

    if (!arrived) {
        /* Still between panels: keep the occupied panels in sync with the position. */
        call_object_setPanelsFromCoordinates_sub_8017F38((u32)(uintptr_t)obj);
        call_object_updateCollisionPanels_result_sub_8017F38 collision = call_object_updateCollisionPanels_sub_8017F38((u32)(uintptr_t)obj);
        u32 nzValue = collision.z ? 0 : collision.n ? 0x80000000 : 1;
        return slide_result(collision.r0, collision.r1, nzValue, collision.c, collision.v);
    }

    call_object_removePanelReserve_sub_8017F38(obj->FuturePanelX,
                                   obj->FuturePanelY, (u32)(uintptr_t)obj);

    /* Panel type 7 grants an extra step, unless the object's primary element is 2. */
    if (obj->CollisionDataPtr->PrimaryElement != 2) {
        PanelData *panelData = call_object_getPanelDataOffset_sub_8017F38(
            obj->FuturePanelX, obj->FuturePanelY).r0;
        if (panelData->Type == 7)
            obj->PhaseInitialized = (u32)obj->PhaseInitialized + 1;
    }

    /* PhaseInitialized counts the remaining slide steps here. */
    s32 stepsLeft = (s32)obj->PhaseInitialized - 1;
    obj->PhaseInitialized = stepsLeft;
    if (stepsLeft <= 0)
        return finish_slide(obj);

    u32 nextX = (u32)obj->FuturePanelX + (u32)(s8)obj->ContactPanelOffsetX;
    u32 nextY = (u32)obj->FuturePanelY + (u32)(s8)obj->ContactOffsetY;
    bool blocked;

    hold_next_panel(nextX, nextY);
    if (obj->DirectionAngle == 0) {
        call_object_isPanelStandable_result_sub_8017F38 check = call_object_isPanelStandable_sub_8017F38(nextX, nextY);
        blocked = check.z;
        nextX = check.r6;
        nextY = check.r7;
    } else {
        call_ai_checkPanelForDirection_result_sub_8017F38 check = call_ai_checkPanelForDirection_sub_8017F38(nextX, nextY, (u32)(uintptr_t)obj);
        blocked = check.z;
        nextX = check.r6;
        nextY = check.r7;
    }

    if (blocked)
        return finish_slide(obj);

    /* Aim at the next panel; C and V end up clear. */
    obj->FuturePanelX = nextX;
    obj->FuturePanelY = nextY;
    return slide_result(nextX, nextY, nextY, false, false);
}

/* sub_8017F38(r5 = battle object) -> r0, r1, flags; other registers are left by the calls
 * (r6/r7 hold the next panel once one has been checked) */
Next sub_8017F38(void) {
    SlideStepResult result = slide_step(G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.addA, result.addB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── object_decrementPhaseCountdown ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_clearFlag_result_object_decrementPhaseCountdown;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_object_decrementPhaseCountdown call_object_clearFlag_object_decrementPhaseCountdown(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_object_decrementPhaseCountdown){ R1, R2 };
}

/* object_decrementPhaseCountdown: 08017FE6-08018002 THUMB, bn6f asm00_2.s:21838.
 *
 * Counts the object's current phase down by one. While the count is still at least 1
 * after the decrement, nothing else happens. When it runs out, the object clears flag
 * bit 20 and moves its pending state action into the current slot.
 *
 * Flags, as the original leaves them:
 *   - Still counting: SUBS of the phase byte minus 1 gives the flags of CMP(phase, 1):
 *     N=0, Z=(phase==1), C=1 (no borrow), V=0. ADDS(0xFFFFFFFF, phase) yields the same
 *     four flags: the sum is phase-1 plus 2^32, so it carries and does not overflow.
 *   - Finished: the phase was 0, so the subtraction borrowed (C=0, V=0). The callee's
 *     wrapper does not expose its flags, so this assumes it leaves C and V alone. The
 *     final MOVS #0 then gives N=0, Z=1. ADDS(0, 0) yields exactly that.
 * One flag-setting form (ADDS) serves both paths, so the adapter does not branch.
 */
typedef struct {
    u32 r0, r1, r2;        /* output registers */
    u32 flagLhs, flagRhs;  /* SET_FLAGS_ADD operands that reproduce the NZCV result */
} PhaseCountdownResult;

static PhaseCountdownResult decrement_phase_countdown(BattleObject *battleObject, u32 r1, u32 r2) {
    PhaseCountdownResult res;
    u32 phase = battleObject->CurPhase;

    /* Store the decremented count (wraps 0 -> 0xFF, as strb does). */
    battleObject->CurPhase = (u8)(phase - 1);

    if (phase != 0) {
        /* Still counting down: r1 and r2 pass through unchanged. */
        res.r0 = phase - 1;
        res.r1 = r1;
        res.r2 = r2;
        res.flagLhs = 0xFFFFFFFFu;
        res.flagRhs = phase;
        return res;
    }

    /* Countdown finished: clear the flag and promote the pending state action. */
    call_object_clearFlag_result_object_decrementPhaseCountdown cleared = call_object_clearFlag_object_decrementPhaseCountdown(1u << 20, (u32)(uintptr_t)battleObject);

    u32 pendingAction = battleObject->PendingStateAction;
    battleObject->CurStateActionPhaseAndPhaseInitialized = pendingAction;
    battleObject->PendingStateAction = 0;

    res.r0 = 0;
    res.r1 = cleared.r1;
    res.r2 = cleared.r2;
    res.flagLhs = 0;
    res.flagRhs = 0;
    return res;
}

/* Thin adapter: r5 = battle object. Writes r0-r2 and NZCV as the original does. */
Next object_decrementPhaseCountdown(void) {
    PhaseCountdownResult res = decrement_phase_countdown(G(BattleObject, R5), R1, R2);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_ADD(res.flagLhs, res.flagRhs);
    RETURN_TO_CALLER();
}

/* ── battle_runAnimHandler ── */
static void call_anim_handler(u32 address, u8 offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = offset;
    R1 = address;
    GUEST_CALL_ADDR(address);
}

static void run_anim_handler_battle_runAnimHandler(BattleObject *battleObject) {
    /* PreventAnim holds a byte offset into the animation handler table. */
    u8 offset = battleObject->PreventAnim;
    u32 handler = off_8018014[offset / sizeof(*off_8018014)];
    call_anim_handler(handler, offset);
}

Next battle_runAnimHandler(void) {
    run_anim_handler_battle_runAnimHandler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_801802C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_sub_801802C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline void call_object_clearFlag2_sub_801802C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
}

typedef struct { u32 r2; } call_object_setFlag1_result_sub_801802C;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_801802C call_object_setFlag1_sub_801802C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_801802C){ R2 };
}

typedef struct { u32 r1, r2, r3; } call_object_removePanelReserve_result_sub_801802C;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_801802C call_object_removePanelReserve_sub_801802C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_801802C){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_801802C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_801802C call_PlaySoundEffect_sub_801802C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_801802C){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result_sub_801802C;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_sub_801802C call_object_clearCollisionRegion_sub_801802C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_sub_801802C){ R1 };
}

static s32 bios_divide_signed(s32 dividend, s32 divisor) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = (u32)dividend;
    R1 = (u32)divisor;
    swi_call(6);
    return (s32)R0;
}

static void begin_object_rise(BattleObject *object) {
    enum {
        TARGET_HEIGHT = 0x40 << 16,
        RISE_DURATION = 0x20,
        RISE_SOUND = 0x12A
    };

    /* Set the alliance from the pending alliance flags, then clear them. */
    u32 flags = call_object_getFlag2_sub_801802C((u32)(uintptr_t)object);
    object->Alliance = (flags & 0x400) == 0;
    call_object_clearFlag2_sub_801802C(0xC00, (u32)(uintptr_t)object);
    call_object_setFlag1_sub_801802C(A_LCDControl, (u32)(uintptr_t)object);

    /* Rise to the target height over 32 frames. */
    u32 height = object->ZCoord;
    s32 velocity = bios_divide_signed((s32)(TARGET_HEIGHT - height), RISE_DURATION);
    object->ZVelocity = (u32)velocity;

    /* Release the destination panel and disable collision during the rise. */
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    call_object_removePanelReserve_result_sub_801802C reserve =
        call_object_removePanelReserve_sub_801802C(panelX, panelY, (u32)(uintptr_t)object);

    object->WobbleOrEffectTimer = RISE_DURATION;
    call_PlaySoundEffect_sub_801802C(RISE_SOUND, reserve.r2);
    call_object_clearCollisionRegion_sub_801802C((u32)(uintptr_t)object);
    object->PreventAnim = 4;
}

Next sub_801802C(void) {
    begin_object_rise(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8018076 ── */
/* Advance the object's height and reset it when the effect timer expires. */
static u32 update_effect_height(Rec_update_effect_height_object *object) {
    u32 height = object->Z;
    u32 velocity = object->ZVelocity;
    object->Z = height + velocity;

    u8 timer = (u32)object->WobbleOrEffectTimer - 1;
    object->WobbleOrEffectTimer = timer;

    if (timer == 0) {
        object->Z = 0x40u << 16;
        object->PreventAnim = 8;
    }

    return velocity;
}

/* sub_8018076(r5 = battle object) -> r1 = Z velocity */
Next sub_8018076(void) {
    R1 = update_effect_height(G(Rec_update_effect_height_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initChipPoseState ── */
/* Save the chip pose state and prevent animation for 12 frames. */
static void init_chip_pose_state(Rec_init_chip_pose_state_battleObject *battleObject) {
    u8 effectTimer = (u8)battleObject->Unk_1e_Unk_1f;
    battleObject->WobbleOrEffectTimer = effectTimer;

    u16 chipID = battleObject->X16;
    battleObject->ChipID = chipID;

    u16 z = battleObject->Z16;
    battleObject->Z16Save = z;

    battleObject->PreventAnim = 12;
}

Next battle_initChipPoseState(void) {
    init_chip_pose_state(G(Rec_init_chip_pose_state_battleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_wobbleThenLaunchAtPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r6; } call_AddRandomVarianceToTwoCoords_result_battle_wobbleThenLaunchAtPanel;
/* register form: generated wrapper: AddRandomVarianceToTwoCoords has no typed C interface yet */
static inline call_AddRandomVarianceToTwoCoords_result_battle_wobbleThenLaunchAtPanel call_AddRandomVarianceToTwoCoords_battle_wobbleThenLaunchAtPanel(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(AddRandomVarianceToTwoCoords);
    return (call_AddRandomVarianceToTwoCoords_result_battle_wobbleThenLaunchAtPanel){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; } call_battle_launchObjectAtPanel_result;
/* register form: generated wrapper: battle_launchObjectAtPanel has no typed C interface yet */
static inline call_battle_launchObjectAtPanel_result call_battle_launchObjectAtPanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_launchObjectAtPanel);
    return (call_battle_launchObjectAtPanel_result){ R0, R1, R2, R3, R4, R5 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_battle_wobbleThenLaunchAtPanel(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

/* Wobble around the saved X and Z coordinates until the launch timer expires. */
static u32 wobble_then_launch_at_panel(Rec_launch_object_at_panel_object *object) {
    u32 savedX = (u32)object->ChipID << 16;
    u32 y = object->Y;
    u32 savedZ = (u32)object->Z16Save << 16;

    call_AddRandomVarianceToTwoCoords_result_battle_wobbleThenLaunchAtPanel wobble =
        call_AddRandomVarianceToTwoCoords_battle_wobbleThenLaunchAtPanel(3, savedX, savedZ);
    object->unk_34 = wobble.r1;
    object->Y = y;
    object->unk_3C = wobble.r3;

    u32 timer = (u32)object->WobbleOrEffectTimer - 1u;
    object->WobbleOrEffectTimer = timer;
    if (timer != 0)
        return y;

    /* Restore the original position before launching toward the contact panel. */
    object->X16 = object->ChipID;
    object->Z16 = object->Z16Save;

    u8 panelX = object->ContactPanelOffsetX;
    u8 panelY = object->ContactOffsetY;
    object->FuturePanelX = panelX;
    object->FuturePanelY = panelY;

    call_battle_launchObjectAtPanel_result launch =
        call_battle_launchObjectAtPanel(panelX, panelY, (u32)(uintptr_t)object);
    object->WobbleOrEffectTimer = launch.r0;

    u32 sound = call_PlaySoundEffect_battle_wobbleThenLaunchAtPanel(0x10C, launch.r2);
    object->PreventAnim = 0x10;
    return sound;
}

Next battle_wobbleThenLaunchAtPanel(void) {
    R2 = wobble_then_launch_at_panel(G(Rec_launch_object_at_panel_object, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80180EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80180EC(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_object_spawnDimmingCollisionRegion_result_sub_80180EC;
/* register form: generated wrapper: object_spawnDimmingCollisionRegion has no typed C interface yet */
static inline call_object_spawnDimmingCollisionRegion_result_sub_80180EC call_object_spawnDimmingCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnDimmingCollisionRegion);
    return (call_object_spawnDimmingCollisionRegion_result_sub_80180EC){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 timer;
    u32 y;
    u32 z;
    u32 stepX;
    u32 compareLeft;
    u32 compareRight;
} MovementResult;

/* Advance toward the target panel and create the collision region on arrival. */
static MovementResult update_panel_movement(BattleObject *object) {
    Rec_update_panel_movement_position *position = G(Rec_update_panel_movement_position, (u32)(uintptr_t)object + 0x34);
    u32 x = LD32((u32)(uintptr_t)position);
    u32 y = LD32((u32)(uintptr_t)position + 4);
    u32 z = LD32((u32)(uintptr_t)position + 8);
    u32 stepX = LD32((u32)(uintptr_t)position + 12);
    u32 stepY = LD32((u32)(uintptr_t)position + 16);
    u32 stepZ = LD32((u32)(uintptr_t)position + 20);

    x += stepX;
    y += stepY;
    z -= stepZ;
    ST32((u32)(uintptr_t)position, x);
    ST32((u32)(uintptr_t)position + 4, y);
    ST32((u32)(uintptr_t)position + 8, z);

    u32 timer = LD8((u32)(uintptr_t)object + oBattleObject_WobbleOrEffectTimer);
    u32 remaining = timer - 1;
    ST8((u32)(uintptr_t)object + oBattleObject_WobbleOrEffectTimer, remaining);
    if (remaining != 0)
        return (MovementResult){remaining, y, z, stepX, timer, 1};

    /* Snap to the destination panel before resolving the hit. */
    u32 panelX = LD8((u32)(uintptr_t)object + oBattleObject_FuturePanelX);
    u32 panelY = LD8((u32)(uintptr_t)object + oBattleObject_FuturePanelY);
    ST8((u32)(uintptr_t)object + oBattleObject_PanelX, panelX);
    ST8((u32)(uintptr_t)object + oBattleObject_PanelY, panelY);
    call_object_setCoordinatesFromPanels_sub_80180EC(object);

    panelX = LD8((u32)(uintptr_t)object + oBattleObject_PanelX);
    panelY = LD8((u32)(uintptr_t)object + oBattleObject_PanelY);
    u32 element = LD8((u32)(uintptr_t)object + oBattleObject_Element);
    u32 damage = LD32((u32)(uintptr_t)object + oBattleObject_DamageAndStaminaDamageCounterDisabler);

    /* register form: The collision wrapper overwrites three argument
     * registers that this function must restore for its caller. */
    u32 saved4 = R4;
    u32 saved6 = R6;
    u32 saved7 = R7;
    call_object_spawnDimmingCollisionRegion_result_sub_80180EC hit =
        call_object_spawnDimmingCollisionRegion(
            panelX, panelY, element, 0, 0x06050001, (u32)(uintptr_t)object, damage, 3);
    R4 = saved4;
    R6 = saved6;
    R7 = saved7;

    ST16((u32)(uintptr_t)object + oBattleObject_HP, 0);
    ST8((u32)(uintptr_t)object + oBattleObject_CurAction, 2);
    ST16((u32)(uintptr_t)object + oBattleObject_CurPhaseAndPhaseInitialized, 0);

    /* Reproduce the collision call's carry and overflow. The final MOV
     * sets N and Z separately, leaving both of those flags intact. */
    u32 left = hit.v ? (hit.c ? 0x80000000u : 0x7FFFFFFFu) : 0;
    u32 right = hit.v ? (hit.c ? 1u : 0xFFFFFFFFu) : (hit.c ? 0u : 1u);
    return (MovementResult){0, hit.r1, hit.r2, hit.r3, left, right};
}

Next sub_80180EC(void) {
    MovementResult result = update_panel_movement(G(BattleObject, R5));
    R0 = result.timer;
    R1 = result.y;
    R2 = result.z;
    R3 = result.stepX;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── nullsub_57 ── */
static void do_nothing(void) {
}

Next nullsub_57(void) {
    do_nothing();
    RETURN_TO_CALLER();
}

/* ── object_stepAnim ── */
static void call_erase_handler(u32 handler, u8 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

static void step_object_animation(BattleObject *object) {
    /* The erase state is a byte offset into the handler table. */
    u8 state = object->PreventAnim;
    u32 handler = off_801814C[state / sizeof(*off_801814C)];
    call_erase_handler(handler, state);
}

Next object_stepAnim(void) {
    step_object_animation(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_startErase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_object_startErase(BattleObject *object) {
    return get_object_flags2(object);
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_object_startErase(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline void call_object_clearFlag2_object_startErase(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
}

typedef struct { u32 r2, r3; bool c, v; } call_object_removePanelReserve_result_object_startErase;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_object_startErase call_object_removePanelReserve_object_startErase(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_object_startErase){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result_object_startErase;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result_object_startErase call_object_clearCollisionRegion_object_startErase(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result_object_startErase){ R1 };
}

static void start_object_erase(BattleObject *object) {
    u32 flags = call_object_getFlag2_object_startErase(object);
    u32 eraseFlag = (flags & 0x1000) ? 0x10000000 : 0x20000000;

    /* Start the selected erase effect for 60 frames. */
    call_object_setFlag1_object_startErase(eraseFlag, (u32)(uintptr_t)object);
    call_object_clearFlag2_object_startErase(0x3000, (u32)(uintptr_t)object);
    object->WobbleOrEffectTimer = 60;

    /* Release the reserved panel and disable collision and animation. */
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    call_object_removePanelReserve_object_startErase(panelX, panelY, (u32)(uintptr_t)object);
    call_object_clearCollisionRegion_object_startErase((u32)(uintptr_t)object);
    object->PreventAnim = 4;
}

Next object_startErase(void) {
    start_object_erase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_stepEraseAndSpawnPanelReplacement_8018186 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battleObject_stepEraseAndSpawnPanelReplacement_8018186;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_stepEraseAndSpawnPanelReplacement_8018186 call_spawn_t1_0x0_EffectObject_battleObject_stepEraseAndSpawnPanelReplacement_8018186(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_stepEraseAndSpawnPanelReplacement_8018186){ R1, R2, R3, R5, R6, R7 };
}

u32 battle_object_slot_code(u32 object);
/* generated wrapper: sub_800F806 calls its typed function battle_object_slot_code directly (C values, no guest registers) */
static inline u32 call_sub_800F806(u32 object) {
    return battle_object_slot_code(object);
}

/* register form: generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 has no typed C interface yet */
static inline void call_clearEntryOfBattleStateBattleObjectList_800F656(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearEntryOfBattleStateBattleObjectList_800F656);
}

typedef struct { u32 r3; } call_battle_clearDropEntryById_result;
/* register form: generated wrapper: battle_clearDropEntryById has no typed C interface yet */
static inline call_battle_clearDropEntryById_result call_battle_clearDropEntryById(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearDropEntryById);
    return (call_battle_clearDropEntryById_result){ R3 };
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_stepEraseAndSpawnPanelReplacement_8018186(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; bool c, v; } call_battle_spawnFieldPanelObject_result;
/* register form: generated wrapper: battle_spawnFieldPanelObject has no typed C interface yet */
static inline call_battle_spawnFieldPanelObject_result call_battle_spawnFieldPanelObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_spawnFieldPanelObject);
    return (call_battle_spawnFieldPanelObject_result){ R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7; bool c, v; } call_battle_spawnA3SetupObject_result;
/* register form: generated wrapper: battle_spawnA3SetupObject has no typed C interface yet */
static inline call_battle_spawnA3SetupObject_result call_battle_spawnA3SetupObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnA3SetupObject);
    return (call_battle_spawnA3SetupObject_result){ R1, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Flash the object and play its erase effect until the timer expires. */
static u32 step_erase_and_spawn_panel_replacement(BattleObject *object) {
    u8 *flagsAddr = &object->Flags;
    u8 *timerAddr = &object->WobbleOrEffectTimer;
    u32 result = 2;

    *flagsAddr = *flagsAddr | 2;
    if ((*timerAddr & 2) == 0) {
        *flagsAddr = *flagsAddr & ~2u;

        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;
        result = call_spawn_t1_0x0_EffectObject_battleObject_stepEraseAndSpawnPanelReplacement_8018186(x, y, z, 0x42).r1;
    }

    u32 remaining = (u32)*timerAddr - 1u;
    *timerAddr = remaining;
    if (remaining != 0)
        return result;

    /* Remove the old object from the battle and drop lists. */
    u32 panelParams = (0x100u + call_sub_800F806((u32)(uintptr_t)object)) << 8;
    call_clearEntryOfBattleStateBattleObjectList_800F656((u32)(uintptr_t)object);
    u32 dropResult = call_battle_clearDropEntryById((u32)(uintptr_t)object).r3;
    u32 objectFlags = call_object_getFlag_battleObject_stepEraseAndSpawnPanelReplacement_8018186(object);

    /* Spawn the replacement on the same panel and alliance. */
    u8 panelX = object->PanelX;
    u8 panelY = object->PanelY;
    u8 alliance = object->Alliance;
    u32 damageData = object->DamageAndStaminaDamageCounterDisabler;

    if (objectFlags & 0x10000000u) {
        result = call_battle_spawnFieldPanelObject(
            panelX, panelY, alliance, dropResult, panelParams + 3, damageData).r1;
    } else {
        result = call_battle_spawnA3SetupObject(
            panelX, panelY, alliance, dropResult, 1, (u32)(uintptr_t)object, damageData).r1;
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return result;
}

Next battleObject_stepEraseAndSpawnPanelReplacement_8018186(void) {
    u32 savedR4 = R4;
    u32 savedLR = LR;
    R1 = step_erase_and_spawn_panel_replacement(G(BattleObject, R5));
    R4 = savedR4;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── hideSummonsWhenBlind_80181F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_battle_isTimeStop_result_hideSummonsWhenBlind_80181F6;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_hideSummonsWhenBlind_80181F6 call_battle_isTimeStop_hideSummonsWhenBlind_80181F6(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_hideSummonsWhenBlind_80181F6){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { BattleObject *r0; u32 r2, r4, r5, r6; bool c, v; } call_battle_findPlayer_result;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result call_battle_findPlayer(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result){ G(BattleObject, R0), R2, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_hideSummonsWhenBlind_80181F6(BattleObject *object) {
    return object_read_flags(object);
}

#define OBJ_FLAG_HIDDEN   0x02    /* bit 1 of oObjectHeader_Flags: summon is hidden */
#define OBJ_FLAG_BLINDED  0x2000  /* object_getFlag bit set while the owner is blinded */

/* Hide an enemy-side summon during time stop. Unhide it again unless the
 * player-side owner is blinded. Returns obj unchanged, so the caller's r5 is
 * restored (the callees clobber it). The callees also leave r2/r4/r6 and the
 * flags behind, which is what the original does too. */
BattleObject *hide_summons_when_blind(BattleObject *obj, Toolkit *toolkit) {
    BattleState *battleState;
    u8 playerSide;
    u8 alliance;
    BattleObject *player;

    /* Time stop hides the summon. */
    if (call_battle_isTimeStop_hideSummonsWhenBlind_80181F6().z)
        obj->Flags = obj->Flags | OBJ_FLAG_HIDDEN;

    /* Only summons on the enemy side are considered further. */
    battleState = toolkit->BattleStatePtr;
    playerSide = battleState->PlayerSide;
    alliance = obj->Alliance;
    if (playerSide == alliance)
        return obj;

    /* Find the player-side owner (the opposite alliance) and check its blind flag. */
    player = call_battle_findPlayer(alliance ^ 1).r0;
    if (player == 0)
        return obj;
    if ((call_object_getFlag_hideSummonsWhenBlind_80181F6(player) & OBJ_FLAG_BLINDED) == 0)
        return obj;

    /* Owner is blinded: the summon becomes visible again. */
    obj->Flags = obj->Flags & ~OBJ_FLAG_HIDDEN;
    return obj;
}

Next hideSummonsWhenBlind_80181F6(void) {
    R5 = (u32)(uintptr_t)hide_summons_when_blind(G(BattleObject, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_shakeRenderCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *hide_summons_when_blind(BattleObject *obj, Toolkit *toolkit);
/* generated wrapper: hideSummonsWhenBlind_80181F6 calls its typed function hide_summons_when_blind directly (C values, no guest registers) */
static inline void call_hideSummonsWhenBlind_80181F6_battle_shakeRenderCoords(BattleObject *obj) {
    hide_summons_when_blind(obj, G(Toolkit, A_eToolkit));
}

typedef struct { u32 r1, r2, r3, r4; } call_AddRandomVarianceToTwoCoords_result;
/* register form: generated wrapper: AddRandomVarianceToTwoCoords has no typed C interface yet */
static inline call_AddRandomVarianceToTwoCoords_result call_AddRandomVarianceToTwoCoords(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(AddRandomVarianceToTwoCoords);
    return (call_AddRandomVarianceToTwoCoords_result){ R1, R2, R3, R4 };
}

/* Halfword in the collision data that, while nonzero, keeps restarting the shake. */
#define COLLISION_SHAKE_TRIGGER 0x80

enum {
    SHAKE_DURATION = 30,        /* frames the shake lasts after the last trigger */
    SHAKE_VARIANCE = 3,         /* strength of the random offset */
    SHAKE_PREVENT_ANIM = 4      /* PreventAnim value set when the position is saved */
};

/* Shake a battle object's render position for a short time after it is triggered.
 * The object's resting X/Z are saved first (X in the ChipID field), jittered
 * while the timer runs, and restored once it reaches zero.
 * Returns what the original leaves in r1: the jittered X coordinate while
 * shaking, otherwise the collision data's trigger value. */
static u32 shake_render_coords(BattleObject *obj) {
    call_hideSummonsWhenBlind_80181F6_battle_shakeRenderCoords(obj);

    if (obj->PreventAnim == 0) {
        /* remember the resting position */
        obj->ChipID = obj->X16;
        obj->Z16Save = obj->Z16;
        obj->WobbleOrEffectTimer = 0;
        obj->PreventAnim = SHAKE_PREVENT_ANIM;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    u32 trigger = collision->FinalDamage;
    if (trigger != 0)
        obj->WobbleOrEffectTimer = SHAKE_DURATION;

    u32 timer = obj->WobbleOrEffectTimer;
    if (timer == 0) {
        /* done: put the object back where it was */
        obj->X16 = obj->ChipID;
        obj->Z16 = obj->Z16Save;
        return trigger;
    }

    obj->WobbleOrEffectTimer = timer - 1;

    /* jitter around the saved X/Z (16.16 fixed point); Y is left as it is */
    u32 saved_x = (u32)obj->ChipID << 16;
    u32 y = obj->YCoord;
    u32 saved_z = (u32)obj->Z16Save << 16;
    call_AddRandomVarianceToTwoCoords_result jittered =
        call_AddRandomVarianceToTwoCoords(SHAKE_VARIANCE, saved_x, saved_z);

    obj->XCoord = jittered.r1;
    obj->YCoord = y;
    obj->ZCoord = jittered.r3;
    return jittered.r1;
}

/* battle_shakeRenderCoords(r5 = battle object) -> r1 (r4, r5 as left by the callees) */
Next battle_shakeRenderCoords(void) {
    R1 = shake_render_coords(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── GetVerActorTyAndAIIdx_80182B4 ── */
/* Size in bytes of one enemy entry: game version, actor type and AI index. */
#define ENEMY_VER_ACTOR_TY_AI_IDX_ENTRY_SIZE 3u

/* Each enemy entry holds its version, actor type and AI index. */
u32 get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset) {
    *offset = enemy_idx * ENEMY_VER_ACTOR_TY_AI_IDX_ENTRY_SIZE;
    return A_EnemyVerActorTyAndAIIdxTable + *offset;
}

Next GetVerActorTyAndAIIdx_80182B4(void) {
    u32 offset;
    R0 = get_enemy_info_GetVerActorTyAndAIIdx_80182B4(R0, &offset);
    SET_FLAGS_ADD(A_EnemyVerActorTyAndAIIdxTable, offset);
    RETURN_TO_CALLER();
}

/* ── getBattleArmPositionMaybe_8018810 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 record_a, record_b, lookup_index; } call_enemy_getArmPosition_800F26C_result;
/* register form: generated wrapper: enemy_getArmPosition_800F26C has no typed C interface yet */
static inline call_enemy_getArmPosition_800F26C_result call_enemy_getArmPosition_800F26C(u32 arm_id) {
    R0 = arm_id;
    GUEST_CALL(enemy_getArmPosition_800F26C);
    return (call_enemy_getArmPosition_800F26C_result){ R0, R1, R4 };
}

typedef struct { u32 x, y, aux_a, aux_b; } call_getIndexedSignedBytePair_8018842_result_getBattleArmPositionMaybe_8018810;
/* register form: generated wrapper: getIndexedSignedBytePair_8018842 has no typed C interface yet */
static inline call_getIndexedSignedBytePair_8018842_result_getBattleArmPositionMaybe_8018810 call_getIndexedSignedBytePair_8018842_getBattleArmPositionMaybe_8018810(u32 lookup_a, u32 lookup_b, u32 lookup_index) {
    R0 = lookup_a;
    R1 = lookup_b;
    R2 = lookup_index;
    GUEST_CALL(getIndexedSignedBytePair_8018842);
    return (call_getIndexedSignedBytePair_8018842_result_getBattleArmPositionMaybe_8018810){ R0, R1, R3, R4 };
}

u32 flip_direction(u32 a, u32 b);
/* generated wrapper: object_getFlipDirection calls its typed function flip_direction directly (C values, no guest registers) */
static inline u32 call_object_getFlipDirection(u32 a, u32 b) {
    return flip_direction(a, b);
}

/* IDs in this range skip the lookup and get a fixed arm offset. */
#define FIXED_ARM_ID_FIRST 0xCD
#define FIXED_ARM_ID_LAST  0xFF
#define FIXED_ARM_X 0
#define FIXED_ARM_Y 7


/* register form: enemy_getArmPosition_800F26C takes the pose through in r4 (its wrapper
 * has no parameter for it) and hands r4 on as the index of the offset lookup.
 * r4 is restored afterwards. */
static call_getIndexedSignedBytePair_8018842_result_getBattleArmPositionMaybe_8018810 look_up_arm_offset(u32 id, u32 pose) {
    u32 saved_r4 = R4;
    R4 = pose;
    call_enemy_getArmPosition_800F26C_result table = call_enemy_getArmPosition_800F26C(id);
    call_getIndexedSignedBytePair_8018842_result_getBattleArmPositionMaybe_8018810 offset =
        call_getIndexedSignedBytePair_8018842_getBattleArmPositionMaybe_8018810(table.record_a, table.record_b, table.lookup_index);
    R4 = saved_r4;
    return offset;
}

/* Find where a battle character's arm is for the given pose.
 * facing_a and facing_b are passed to object_getFlipDirection.
 * For the fixed-offset IDs, direction is facing_a unchanged (the original leaves
 * the direction argument alone). */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b) {
    ArmPosition_getBattleArmPositionMaybe_8018810 position;

    if (id >= FIXED_ARM_ID_FIRST && id <= FIXED_ARM_ID_LAST) {
        position.x = FIXED_ARM_X;
        position.y = FIXED_ARM_Y;
        position.direction = facing_a;
        return position;
    }

    call_getIndexedSignedBytePair_8018842_result_getBattleArmPositionMaybe_8018810 offset = look_up_arm_offset(id, pose);

    position.direction = call_object_getFlipDirection(facing_a, facing_b);
    position.x = offset.x * position.direction;
    position.y = offset.y;
    return position;
}

/* getBattleArmPositionMaybe_8018810(r0 = id, r1 = pose, r2, r3 = flip arguments)
 * -> r0 = x, r1 = y, r2 = flip direction */
Next getBattleArmPositionMaybe_8018810(void) {
    ArmPosition_getBattleArmPositionMaybe_8018810 position = get_battle_arm_position((s32)R0, R1, R2, R3);
    R0 = position.x;
    R1 = position.y;
    R2 = position.direction;
    RETURN_TO_CALLER();
}

/* ── getIndexedSignedBytePair_8018842 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_getAnmSeqRowIndexTableEntry_8018886_result;
/* register form: generated wrapper: getAnmSeqRowIndexTableEntry_8018886 has no typed C interface yet */
static inline call_getAnmSeqRowIndexTableEntry_8018886_result call_getAnmSeqRowIndexTableEntry_8018886(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getAnmSeqRowIndexTableEntry_8018886);
    return (call_getAnmSeqRowIndexTableEntry_8018886_result){ R0, R3 };
}

/* getIndexedSignedBytePair_8018842(r0, r1, r2 = index, r4 preserved) -> r0, r1, r3, r4
 * Looks up a row offset with getAnmSeqRowIndexTableEntry, then reads two signed bytes
 * at (index * 2 + row offset). r3 is whatever the lookup left behind; r4 is restored. */
typedef struct {
    u32 r0;   /* first signed byte, sign-extended */
    u32 r1;   /* second signed byte, sign-extended */
    u32 r3;   /* r3 as left by getAnmSeqRowIndexTableEntry */
    u32 r4;   /* unchanged: the original pops the saved r4 */
} IndexedBytePair;

static IndexedBytePair get_indexed_signed_byte_pair(u32 r0, u32 r1, u32 index, u32 saved_r4) {
    call_getAnmSeqRowIndexTableEntry_8018886_result lookup =
        call_getAnmSeqRowIndexTableEntry_8018886(r0, r1);

    Rec_get_indexed_signed_byte_pair_addr *addr = G(Rec_get_indexed_signed_byte_pair_addr, index + index + lookup.r0);

    IndexedBytePair out;
    out.r0 = addr->unk_00;
    out.r1 = addr->unk_01;
    out.r3 = lookup.r3;
    out.r4 = saved_r4;
    return out;
}

Next getIndexedSignedBytePair_8018842(void) {
    IndexedBytePair result = get_indexed_signed_byte_pair(R0, R1, R2, R4);
    R0 = result.r0;
    R1 = result.r1;
    R3 = result.r3;
    R4 = result.r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_computeAIStepForwardDeltaX_8018856 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 stat; u32 sideIndex; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_computeAIStepForwardDeltaX_8018856;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_computeAIStepForwardDeltaX_8018856 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_computeAIStepForwardDeltaX_8018856(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_computeAIStepForwardDeltaX_8018856){ R0, R6 };
}

u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
typedef struct { u32 chipClass; u32 tableFlag; } call_chip_class_lookup_800FC9E_result;
/* generated wrapper: chip_class_lookup_800FC9E calls its typed function chip_class_lookup directly (C values, no guest registers) */
static inline call_chip_class_lookup_800FC9E_result call_chip_class_lookup_800FC9E(u32 class, u32 code) {
    u32 flag;
    u32 result = chip_class_lookup(class, code, &flag);
    return (call_chip_class_lookup_800FC9E_result){ flag, result };
}

typedef struct { u32 pairFirst; u32 pairSecond; u32 spareA; u32 spareB; } call_getIndexedSignedBytePair_8018842_result;
/* register form: generated wrapper: getIndexedSignedBytePair_8018842 has no typed C interface yet */
static inline call_getIndexedSignedBytePair_8018842_result call_getIndexedSignedBytePair_8018842(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(getIndexedSignedBytePair_8018842);
    return (call_getIndexedSignedBytePair_8018842_result){ R0, R1, R3, R4 };
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Navi stat keys used to look up the two chip-class inputs. */
enum {
    NAVI_STAT_CLASS_KEY_FIRST  = 0x2C,
    NAVI_STAT_CLASS_KEY_SECOND = 0x29,
};

/* Result of the AI forward-step X computation: the scaled delta, and the
 * second value of the pair lookup, which is passed through unchanged. */

/* Looks up the battle navi's alliance-based stats for two keys, maps them to a
 * chip class, reads a signed byte pair at pairIndex, and scales its first
 * value by the object's front direction. */
AIStepDeltaX computeAIStepForwardDeltaX(u32 pairIndex, BattleObject *object) {
    u32 statA = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_computeAIStepForwardDeltaX_8018856(NAVI_STAT_CLASS_KEY_FIRST, object).stat;
    u32 statB = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_computeAIStepForwardDeltaX_8018856(NAVI_STAT_CLASS_KEY_SECOND, object).stat;

    /* statB is passed first, statA second. */
    call_chip_class_lookup_800FC9E_result chip = call_chip_class_lookup_800FC9E(statB, statA);

    call_getIndexedSignedBytePair_8018842_result pair =
        call_getIndexedSignedBytePair_8018842(chip.chipClass, chip.tableFlag, pairIndex);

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

u32 get_anm_seq_row(u32 tableOffset, u32 rowIndex) {
    /* The first animation table maps several indices to shared rows. */
    if (tableOffset == 0)
        rowIndex = byte_80188B0[rowIndex];

    u32 table = LD32(A_off_80188A0 + tableOffset);
    return table + rowIndex * ANM_SEQ_ROW_SIZE;
}

Next getAnmSeqRowIndexTableEntry_8018886(void) {
    R0 = get_anm_seq_row(R0, R1);
    R3 = ANM_SEQ_ROW_SIZE;
    RETURN_TO_CALLER();
}

/* ── collision_resetAllHitData_801986C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_collision_resetAllHitData_801986C(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void clear_scratch_buffer(void);
/* generated wrapper: clearScratchBuffer_2034F60_8019FA4 calls its typed function clear_scratch_buffer directly (C values, no guest registers) */
static inline void call_clearScratchBuffer_2034F60_8019FA4(void) {
    clear_scratch_buffer();
}

/* Clear the hit data of every collision slot: zero each slot's memory block and
 * tag it with its index bit (top bit first, down to bit 0), then clear the
 * active-collision bitfield and the scratch buffer. */
static void collision_reset_all_hit_data(Toolkit *toolkit) {
    u32 slot_index_bit = 0x80000000u;
    u32 slot = 0;

    eActiveCollisionDataBitfield = 0;
    slot = (uintptr_t)toolkit->CollisionDataPtr;

    while (slot_index_bit != 0) {
        call_ZeroFillByWord_collision_resetAllHitData_801986C(slot, sizeof(CollisionData));
        G(CollisionData, slot)->CollisionIndexBit = slot_index_bit;
        slot += sizeof(CollisionData);
        slot_index_bit >>= 1;
    }

    call_clearScratchBuffer_2034F60_8019FA4();
}

/* collision_resetAllHitData_801986C: entry point. r10 holds the toolkit pointer.
 * r4 and r5 are restored by the original's pop, so the adapter leaves r5 as it found it. */
Next collision_resetAllHitData_801986C(void) {
    collision_reset_all_hit_data(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── object_createCollisionData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_object_createCollisionData(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

#define COLLISION_DATA_SIZE        0xA8
#define COLLISION_FIRST_SLOT_BIT   0x80000000u  /* slot 0 is the top bit of the bitfield */
#define COLLISION_HEAD_SIZE        0x44
#define COLLISION_TAIL_OFFSET      0x48
#define COLLISION_TAIL_SIZE        0x60


/* Claim a free collision data slot, clear it, mark it active and attach it
 * to the battle object. */
CollisionAlloc create_collision_data(BattleObject *object, Toolkit *toolkit) {
    u32 data = (uintptr_t)toolkit->CollisionDataPtr;
    u32 active = eActiveCollisionDataBitfield;
    u32 slot_bit = COLLISION_FIRST_SLOT_BIT;

    while (active & slot_bit) {
        data += COLLISION_DATA_SIZE;
        slot_bit >>= 1;
        if (slot_bit == 0) {
            /* All 32 slots are in use: ends with C set and V clear */
            CollisionAlloc full = { 0, 0, active, A_eActiveCollisionDataBitfield, 0, 0 };
            return full;
        }
    }

    active |= slot_bit;
    eActiveCollisionDataBitfield = active;

    /* Clear the slot, leaving the word at 0x44 untouched */
    call_ZeroFillByWord_object_createCollisionData(data, COLLISION_HEAD_SIZE);
    call_ZeroFillByWord_object_createCollisionData(data + COLLISION_TAIL_OFFSET, COLLISION_TAIL_SIZE);

    ST8(data, 1);
    object->CollisionDataPtr = G(CollisionData, data);

    /* Success ends with C and V both clear */
    CollisionAlloc created = { G(CollisionData, data), 1, active, A_eActiveCollisionDataBitfield, 0, 1 };
    return created;
}

/* object_createCollisionData(r5 = battle object, r10 = toolkit) -> r0 = collision data or 0 */
Next object_createCollisionData(void) {
    CollisionAlloc result = create_collision_data(G(BattleObject, R5), G(Toolkit, R10));
    R0 = (u32)(uintptr_t)result.data;
    R1 = result.r1;
    R2 = result.active;
    R3 = result.bitfield_addr;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── object_freeCollisionData ── */
/* Disable the collision data and release its slot in the active pool. */
void free_collision_data(Rec_free_collision_data_collisionData *collisionData) {
    if (collisionData == 0)
        return;

    collisionData->Enabled = 0;

    u32 slotBit = collisionData->CollisionIndexBit;
    u32 activeSlots = eActiveCollisionDataBitfield;
    eActiveCollisionDataBitfield = activeSlots & ~slotBit;
}

Next object_freeCollisionData(void) {
    free_collision_data(G(Rec_free_collision_data_collisionData, R0));
    RETURN_TO_CALLER();
}

/* ── object_applySelfCollision_8019F44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, param_high, scratch; bool z, n, c, v; } call_battle_collisionSetPackedParam_result;
/* register form: generated wrapper: battle_collisionSetPackedParam has no typed C interface yet */
static inline call_battle_collisionSetPackedParam_result call_battle_collisionSetPackedParam(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_collisionSetPackedParam);
    return (call_battle_collisionSetPackedParam_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_applySelfCollision_8019F44: 08019F44-08019F86 THUMB, bn6f asm00_2.s:22996
 *
 * Applies the packed bits of the object's SelfDamage halfword:
 *   bits 0-10: damage, kept in the field
 *   bit 15:    double the damage
 *   bit 14:    set StatusEffectBase = DAMAGE_PARALYZE_STATUS_EFFECT and HitModifierBase = 1
 *   bit 13:    call battle_collisionSetPackedParam(SELF_DAMAGE_PARAM_BIT13_TAG) and return its result
 *   bit 12:    call battle_collisionSetPackedParam(SELF_DAMAGE_PARAM_BIT12_TAG)
 *
 * Flags: N, Z and C are reproduced exactly. V is not modeled: the original
 * leaves it as it was on entry on some paths, and SET_FLAGS_ADD cannot keep it,
 * so it is cleared here. */
#define SELF_DAMAGE_MASK 0x7FF
#define SELF_DAMAGE_DOUBLE_BIT 0x8000
#define SELF_DAMAGE_STATUS_BIT 0x4000
#define SELF_DAMAGE_PARAM_BIT13_TAG 0xF8
#define SELF_DAMAGE_PARAM_BIT12_TAG 0xF7
#define SELF_DAMAGE_PARAM_F8_BIT 0x2000
#define SELF_DAMAGE_PARAM_F7_BIT 0x1000
#define DAMAGE_PARALYZE_STATUS_EFFECT 0x10
#define ADDS_ALL_ONES 0xFFFFFFFFu
#define ADDS_SIGN_BIT 0x80000000u

typedef struct {
    u32 result;
    u32 flag_operand_a;   /* ADDS operands: N/Z/C of the original flags */
    u32 flag_operand_b;
} SelfCollisionResult;

/* Operands for ADDS a, b that give `sum` with carry-out `carry`.
 * N and Z come from sum, C from carry. */
static SelfCollisionResult self_collision_result(u32 result, u32 sum, bool carry) {
    SelfCollisionResult out;
    out.result = result;
    if (carry) {
        /* -1 + (sum + 1) = sum with carry out (sum is never 0xFFFFFFFF here) */
        out.flag_operand_a = ADDS_ALL_ONES;
        out.flag_operand_b = sum + 1;
    } else {
        out.flag_operand_a = sum;
        out.flag_operand_b = 0;
    }
    return out;
}

static SelfCollisionResult apply_self_collision(CollisionData *object, u32 param_high, u32 battle_object_addr) {
    u32 word = object->SelfDamage;
    u32 damage = word & SELF_DAMAGE_MASK;
    u32 result = damage;

    /* Keep only the damage bits. */
    object->SelfDamage = damage;

    /* Double the damage. */
    if (word & SELF_DAMAGE_DOUBLE_BIT) {
        result = damage + damage;
        object->SelfDamage = result;
    }

    /* Status effect and hit modifier. */
    if (word & SELF_DAMAGE_STATUS_BIT) {
        object->StatusEffectBase = DAMAGE_PARALYZE_STATUS_EFFECT;
        object->HitModifierBase = 1;
        result = 1;
    }

    /* The callee's result and flags are returned as they are. */
    if (word & SELF_DAMAGE_PARAM_F8_BIT) {
        call_battle_collisionSetPackedParam_result call =
            call_battle_collisionSetPackedParam(SELF_DAMAGE_PARAM_BIT13_TAG, param_high, battle_object_addr);
        u32 sum = call.z ? 0 : (call.n ? ADDS_SIGN_BIT : 1u);
        return self_collision_result(call.result, sum, call.c);
    }

    /* The callee's result is kept, then the shift sets the flags below. */
    if (word & SELF_DAMAGE_PARAM_F7_BIT) {
        call_battle_collisionSetPackedParam_result call =
            call_battle_collisionSetPackedParam(SELF_DAMAGE_PARAM_BIT12_TAG, param_high, battle_object_addr);
        result = call.result;
    }

    /* The final LSL #1 leaves the original word shifted left by 21 as the
     * flag value, with C = bit 11 of the word. */
    return self_collision_result(result, word << 21, (word >> 11) & 1);
}

/* Thin adapter: the object is the first argument, the other two are passed through. */
Next object_applySelfCollision_8019F44(void) {
    SelfCollisionResult out = apply_self_collision(G(CollisionData, R0), R1, R5);
    R0 = out.result;
    SET_FLAGS_ADD(out.flag_operand_a, out.flag_operand_b);
    RETURN_TO_CALLER();
}

/* ── battle_SetObjectHitModifier_8019F86 ── */
/* Store the low byte of hit_modifier into the collision data of a battle object. */
static void set_object_hit_modifier(u32 hit_modifier, BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->HitModifierBase = hit_modifier;
}

/* battle_SetObjectHitModifier_8019F86(r0 = hit modifier, r5 = battle object) -> nothing
 * r1 is scratch (used only to hold the collision data pointer). */
Next battle_SetObjectHitModifier_8019F86(void) {
    set_object_hit_modifier(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setElement_8019F8C ── */
/* Store an element byte on a battle object and split it into its two nibbles
 * on the object's collision data: low nibble = primary, high nibble = secondary.
 * Returns 0xF0, the high-nibble mask the original leaves in r2. */
u32 battle_object_set_element(BattleObject *object, u32 element) {
    u32 highMask = 0xF0;
    CollisionData *collision = object->CollisionDataPtr;

    object->Element = element;
    collision->PrimaryElement = element & 0x0F;
    collision->SecondaryElement = element & highMask;
    return highMask;
}

/* battleObject_setElement_8019F8C(r0 = element, r5 = battle object) -> r2 (always 0xF0) */
Next battleObject_setElement_8019F8C(void) {
    R2 = battle_object_set_element(G(BattleObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_SetSecondaryElementWeakness_8019F9E ── */
/* Store the secondary element weakness into the battle object's collision data.
 * Reads the collision data pointer from the battle object, then writes one byte. */
void set_secondary_element_weakness(BattleObject *battle_object, u8 weakness) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->SecondaryElementWeakness = weakness;
}

/* battleObject_SetSecondaryElementWeakness_8019F9E(r0 = weakness, r5 = battle object) */
Next battleObject_SetSecondaryElementWeakness_8019F9E(void) {
    set_secondary_element_weakness(G(BattleObject, R5), (u8)R0);
    RETURN_TO_CALLER();
}

/* ── clearScratchBuffer_2034F60_8019FA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Size of the scratch buffer at unk_2034F60, in bytes. */
#define SCRATCH_BUFFER_BYTES 0xA0

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Zero-fill the scratch buffer at unk_2034F60 (ZeroFillByWord, word-granular).
 * No values are returned. */
void clear_scratch_buffer(void) {
    call_ZeroFillByWord(A_unk_2034F60, SCRATCH_BUFFER_BYTES);
}

/* clearScratchBuffer_2034F60_8019FA4 -> (no outputs) */
Next clearScratchBuffer_2034F60_8019FA4(void) {
    clear_scratch_buffer();
    RETURN_TO_CALLER();
}

/* ── object_setupCollisionData ── */
/* Element byte: low nibble is the primary element, high nibble the secondary one */
#define ELEMENT_PRIMARY_MASK   0x0F
#define ELEMENT_SECONDARY_MASK 0xF0

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryLookup lookup_table_entry_object_getTableEntry_801A0BA(u32 index, u32 sub_index);
typedef struct { u32 flags; u32 value; } call_object_getTableEntry_801A0BA_result;
/* generated wrapper: object_getTableEntry_801A0BA calls its typed function lookup_table_entry_object_getTableEntry_801A0BA directly (C values, no guest registers) */
static inline call_object_getTableEntry_801A0BA_result call_object_getTableEntry_801A0BA(u32 index, u32 sub_index) {
    TableEntryLookup result = lookup_table_entry_object_getTableEntry_801A0BA(index, sub_index);
    return (call_object_getTableEntry_801A0BA_result){ result.entry, result.offset };
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline u32 call_battle_isTimeStop(void) {
    return battle_time_stop_flag();
}

typedef struct {
    u32 status;        /* object_applySelfCollision_8019F44 exit value (r0) */
    u32 status_arg;    /* object_applySelfCollision_8019F44 exit value (r1) */
    u32 scratch;       /* object_applySelfCollision_8019F44 exit scratch (r3) */
    u32 damage_state;  /* object_applySelfCollision_8019F44 exit value (r6) */
    bool zero, negative, carry, overflow;
} call_sub_8019F44_result;
/* register form: generated wrapper: object_applySelfCollision_8019F44 has no typed C interface yet */
static inline call_sub_8019F44_result call_sub_8019F44(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_applySelfCollision_8019F44);
    return (call_sub_8019F44_result){ R0, R1, R3, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fill the collision-data struct for a battle object, resolve self/target collision
 * type flags from the table, and finalize via object_applySelfCollision_8019F44.
 * *r2_value is left alone unless time is stopped, when it receives the frozen
 * self collision-type flags (the original leaves them in r2). */
static CollisionSetupResult setup_collision_data_with_r2(u32 out_addr, CollisionData *out_ptr,
                                                 BattleObject *parent_addr, BattleObject *parent_ptr,
                                                 u32 table_self, u32 table_target,
                                                 u32 hit_modifier, u32 *r2_value) {
    /* Copy parent object pointer */
    out_ptr->ParentObjectPtr = parent_addr;

    /* Store hit modifier base */
    out_ptr->HitModifierBase = hit_modifier;

    /* Split element byte into primary (low nibble) and secondary (high nibble) */
    u32 element = parent_ptr->Element;
    out_ptr->PrimaryElement = element & ELEMENT_PRIMARY_MASK;
    out_ptr->SecondaryElement = element & ELEMENT_SECONDARY_MASK;

    /* Copy alliance/direction-flip field */
    out_ptr->AllianceAndDirectionFlip = parent_ptr->AllianceAndDirectionFlip;

    /* Copy panel X/Y */
    out_ptr->PanelXY = parent_ptr->PanelXY;

    /* Region is always 1 */
    out_ptr->Region = 1;

    /* Stamina damage counter / disabler (low byte of 16-bit field) */
    out_ptr->StaminaDamageCounterDisabler = parent_ptr->StaminaDamageCounterDisabler;

    /* Self damage */
    out_ptr->SelfDamage = parent_ptr->Damage;

    /* Self collision-type flags: lookup by alliance + table_self */
    u8 alliance = parent_ptr->Alliance;
    call_object_getTableEntry_801A0BA_result self_lookup =
        call_object_getTableEntry_801A0BA(alliance, table_self);
    out_ptr->SelfCollisionTypeFlags = self_lookup.flags;

    /* If time stop is active, set the frozen bit (bit 16) */
    u32 time_stop = call_battle_isTimeStop();
    if (time_stop != 0) {
        out_ptr->SelfCollisionTypeFlags |= (1u << 16);
        *r2_value = out_ptr->SelfCollisionTypeFlags;
    }

    /* Target collision-type flags: lookup by alliance + table_target */
    call_object_getTableEntry_801A0BA_result target_lookup =
        call_object_getTableEntry_801A0BA(alliance, table_target);
    out_ptr->TargetCollisionTypeFlags = target_lookup.flags;

    /* Finalize: apply the collision flags to the object, using the second
     * value from the target lookup and the parent object */
    call_sub_8019F44_result fin =
        call_sub_8019F44(out_addr, target_lookup.value, (u32)(uintptr_t)parent_addr);

    CollisionSetupResult result;
    result.status = fin.status;
    result.status_arg = fin.status_arg;
    result.damage_state = fin.damage_state;
    return result;
}

CollisionSetupResult setup_collision_data(u32 out_addr, CollisionData *out_ptr,
                                                 BattleObject *parent_addr, BattleObject *parent_ptr,
                                                 u32 table_self, u32 table_target,
                                                 u32 hit_modifier) {
    u32 unused_r2 = table_target;
    return setup_collision_data_with_r2(out_addr, out_ptr, parent_addr, parent_ptr,
                                        table_self, table_target, hit_modifier, &unused_r2);
}

Next object_setupCollisionData(void) {
    u32 r2_value = R2;
    CollisionSetupResult res = setup_collision_data_with_r2(
        R0, G(CollisionData, R0),    /* out_ptr: collision data struct to fill */
        G(BattleObject, R5), G(BattleObject, R5),     /* parent_ptr: source battle object */
        R1,                          /* table_self: self collision-type table index */
        R2,                          /* table_target: target collision-type table index */
        R3,                          /* hit_modifier: stored as 8-bit */
        &r2_value);                  /* r2 on exit */

    R0 = res.status;
    R1 = res.status_arg;
    R2 = r2_value;
    R6 = (u32)res.damage_state;
    RETURN_TO_CALLER();
}

/* ── object_removeCollisionData ── */
/* object_removeCollisionData: 0801A00E-0801A018 THUMB.
 * Hands off to the collision-data removal routine through its code address.
 * The callee does all the work and returns straight to our caller, so there
 * is nothing to do afterwards: the original pop restores the saved frame and
 * returns, and the callee's results and flags pass through unchanged. */

/* Calls the removal routine through its thumb entry address. */
static void call_removeCollisionData_routine(void) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(A__object_removeCollisionData + 1);
}

/* Removes the collision data for the current object. */
static void remove_collision_data(void) {
    call_removeCollisionData_routine();
}

/* Thin adapter: the removal routine's results and flags are left as the callee sets them. */
Next object_removeCollisionData(void) {
    remove_collision_data();
    RETURN_TO_CALLER();
}

/* ── object_presentCollisionData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battle_isTimeStop_result_object_presentCollisionData;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_object_presentCollisionData call_battle_isTimeStop_object_presentCollisionData(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_object_presentCollisionData){ R0 };
}

/* register form: generated wrapper: ZeroFillByHalfword has no typed C interface yet */
static inline void call_ZeroFillByHalfword(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByHalfword);
}

/* object_presentCollisionData: 0801A018-0801A04C THUMB, bn6f asm00_2.s:23162.
 * Stores this hit's collision flags, clears the per-hit results unless time is
 * stopped, clears the status-effect byte, zero-fills the result block, then
 * refreshes the collision panels. */

/* object_updateCollisionPanels lives in IWRAM and is reached through a code
 * address (mov lr, pc; bx r3), so no generated wrapper exists. The +1 sets the
 * Thumb bit, as the original's literal pool does. */
static u32 call_object_updateCollisionPanels_by_address(u32 collision_data) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = collision_data;
    GUEST_CALL_ADDR(A_object_updateCollisionPanels_300777C + 1);
    return R0;
}

/* Returns the r0 that object_updateCollisionPanels leaves. */
static u32 present_collision_data(u32 collision_flags, BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;

    /* The original ORs the old accumulator with FlagsFromCollision, but that
     * value in r0 is overwritten by battle_isTimeStop's result. It is dropped. */
    collision_data->CollisionFlagsAccumulator = collision_flags;

    /* Without time stop, clear this hit's final results and accumulator. */
    if (call_battle_isTimeStop_object_presentCollisionData().r0 == 0) {
        collision_data->HitModifierFinal = 0;
        collision_data->HitFlagMask = 0;
        collision_data->CollisionFlagsAccumulator = 0;
    }

    collision_data->StatusEffectFinal = 0;

    /* Zero 0x40 halfwords (0x80 bytes) starting at offset 0x68. */
    call_ZeroFillByHalfword((uintptr_t)collision_data + 0x68, 0x40);

    /* The original re-reads the collision-data pointer before the panel update. */
    return call_object_updateCollisionPanels_by_address(
        (uintptr_t)battle_object->CollisionDataPtr);
}

/* Entry point. r1 = collision flags, r5 = battle object. Returns r0 from the
 * panel update. The original's pop restores r4 and lr, so they are saved here
 * and restored before returning. */
Next object_presentCollisionData(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    R0 = present_collision_data(R1, G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n, c, v; } call_object_classifyPanelDeltaDirection_800E994_result;
/* register form: generated wrapper: object_classifyPanelDeltaDirection_800E994 has no typed C interface yet */
static inline call_object_classifyPanelDeltaDirection_800E994_result call_object_classifyPanelDeltaDirection_800E994(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_classifyPanelDeltaDirection_800E994);
    return (call_object_classifyPanelDeltaDirection_800E994_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_updateCollisionPanels: 0801A04C-0801A066 THUMB, bn6f asm00_2.s:23194
 *
 * Records the object's current panel in its collision data, asks object_classifyPanelDeltaDirection_800E994
 * for the facing direction (passing the old and new panel and the alliance),
 * and stores the result as the collision direction.
 * Returns the direction. */
u32 update_collision_panels_object_updateCollisionPanels(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;

    u32 old_x = collision->PanelX;
    u32 old_y = collision->PanelY;

    u32 new_x = object->PanelX;
    collision->PanelX = new_x;

    u32 new_y = object->PanelY;
    collision->PanelY = new_y;

    u32 alliance = object->Alliance;

    u32 direction = call_object_classifyPanelDeltaDirection_800E994(new_x, new_y, old_x, old_y, alliance).r0;
    collision->Direction = direction;
    return direction;
}

/* object_updateCollisionPanels(r5 = object, lr = return address) -> r0 = direction
 * The original's push/pop restores r4, r6 and lr, so they are put back here. */
Next object_updateCollisionPanels(void) {
    u32 return_addr = LR;
    AIData *caller_r4 = G(AIData, R4);
    AIState *caller_r6 = G(AIState, R6);

    R0 = update_collision_panels_object_updateCollisionPanels(G(BattleObject, R5));

    R4 = (u32)(uintptr_t)caller_r4;
    R6 = (u32)(uintptr_t)caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_setCollisionPanelsToCurrent ── */
/* Copy the object's current panel position into its collision data.
 * Returns the panel Y value, which the original leaves in r1. */
u32 set_collision_panels_to_current(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u8 panel_x = object->PanelX;
    collision->PanelX = panel_x;
    u8 panel_y = object->PanelY;
    collision->PanelY = panel_y;
    return panel_y;
}

/* object_setCollisionPanelsToCurrent(r5 = object) -> r1 = panel Y.
 * r4 is preserved by the original, so the adapter never writes it. */
Next object_setCollisionPanelsToCurrent(void) {
    R1 = set_collision_panels_to_current(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_clearCollisionRegion ── */
/* Clear the collision region of a battle object.
 * Returns the object's collision data pointer in r0 and 0 in r1.
 * The original sets N/Z from r1 (= 0), so Z ends up set. */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->Region = 0;
    return (uintptr_t)collision_data;
}

/* object_clearCollisionRegion(r5 = battle object) -> r0 = collision data, r1 = 0, flags nz */
Next object_clearCollisionRegion(void) {
    R0 = clear_collision_region_object_clearCollisionRegion(G(BattleObject, R5));
    R1 = 0;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── object_setCollisionRegion ── */
/* Store a collision region into the object's collision data.
 * Returns the collision data pointer, which the original leaves in r1. */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region) {
    CollisionData *collision_data = object->CollisionDataPtr;
    collision_data->Region = region;
    return (uintptr_t)collision_data;
}

/* object_setCollisionRegion(r0 = region, r5 = battle object) -> r1 = collision data */
Next object_setCollisionRegion(void) {
    R1 = set_collision_region_object_setCollisionRegion(G(BattleObject, R5), (u8)R0);
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_object_getTableEntry_801A0BA_result_object_updateCollisionData;
/* register form: generated wrapper: object_getTableEntry_801A0BA has no typed C interface yet */
static inline call_object_getTableEntry_801A0BA_result_object_updateCollisionData call_object_getTableEntry_801A0BA_object_updateCollisionData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getTableEntry_801A0BA);
    return (call_object_getTableEntry_801A0BA_result_object_updateCollisionData){ R0, R3 };
}

typedef struct { u32 r0, r1; } call_battle_isTimeStop_result_object_updateCollisionData;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_object_updateCollisionData call_battle_isTimeStop_object_updateCollisionData(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_object_updateCollisionData){ R0, R1 };
}

typedef struct { u32 r0, r1, r3, r6; bool z, n, c, v; } call_object_applySelfCollision_8019F44_result;
/* register form: generated wrapper: object_applySelfCollision_8019F44 has no typed C interface yet */
static inline call_object_applySelfCollision_8019F44_result call_object_applySelfCollision_8019F44(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_applySelfCollision_8019F44);
    return (call_object_applySelfCollision_8019F44_result){ R0, R1, R3, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit OR'd into a self collision entry while time is stopped. */
#define COLLISION_TIME_STOP_BIT 0x10000u

/* Writes the hit data for one battle object into its collision block and
 * returns the target-side table argument, which the original leaves in r2
 * unless time is stopped. The self-side lookup uses the caller's r1 as its
 * second argument, as the original does. */
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base,
                                 u32 self_table_arg, u32 target_table_arg) {
    CollisionData *collision = obj->CollisionDataPtr;
    u32 result_r2 = target_table_arg;
    u32 apply_arg_r1;

    collision->HitModifierBase = hit_modifier_base;
    collision->SelfDamage = obj->Damage;

    /* Collision type flags for this object's alliance, self side then target side. */
    u32 self_flags = call_object_getTableEntry_801A0BA_object_updateCollisionData(
        obj->Alliance, self_table_arg).r0;
    collision->SelfCollisionTypeFlags = self_flags;

    u32 target_flags = call_object_getTableEntry_801A0BA_object_updateCollisionData(
        obj->Alliance, target_table_arg).r0;
    collision->TargetCollisionTypeFlags = target_flags;

    /* While time is stopped, mark the self collision entry with the stop bit. */
    call_battle_isTimeStop_result_object_updateCollisionData time_stop = call_battle_isTimeStop_object_updateCollisionData();
    apply_arg_r1 = time_stop.r1;
    if (time_stop.r0 != 0) {
        apply_arg_r1 = COLLISION_TIME_STOP_BIT;
        result_r2 = collision->SelfCollisionTypeFlags
                    | COLLISION_TIME_STOP_BIT;
        collision->SelfCollisionTypeFlags = result_r2;
    }

    /* Its outputs (r0, r1, r3, r6 and the flags) are left in place for the caller. */
    call_object_applySelfCollision_8019F44((uintptr_t)collision, apply_arg_r1, (u32)(uintptr_t)obj);
    return result_r2;
}

/* object_updateCollisionData: 0801A082-0801A0BA THUMB */
Next object_updateCollisionData(void) {
    R2 = update_collision_data(G(BattleObject, R5), R3, R1, R2);
    RETURN_TO_CALLER();
}

/* ── object_getTableEntry_801A0BA ── */
/* Result of a table lookup: the loaded word, plus the byte offset and table base
 * the original leaves in r1 and r3. */

/* Reads the 32-bit word at table[(index << 2) + (sub_index << 3)]. */
TableEntryLookup lookup_table_entry_object_getTableEntry_801A0BA(u32 index, u32 sub_index) {
    TableEntryLookup found;
    u32 table = A_byte_8019C7C;
    u32 offset = (index << 2) + (sub_index << 3);

    found.entry = LD32(table + offset);
    found.offset = offset;
    found.table = table;
    return found;
}

/* object_getTableEntry_801A0BA(r0 = index, r1 = sub_index) -> r0 = entry, r1 = offset, r3 = table */
Next object_getTableEntry_801A0BA(void) {
    TableEntryLookup found = lookup_table_entry_object_getTableEntry_801A0BA(R0, R1);
    R0 = found.entry;
    R1 = found.offset;
    R3 = found.table;
    RETURN_TO_CALLER();
}

/* ── object_spawnCollisionEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r6, r7; } call_AddRandomVarianceToTwoCoords_result_object_spawnCollisionEffect;
/* register form: generated wrapper: AddRandomVarianceToTwoCoords has no typed C interface yet */
static inline call_AddRandomVarianceToTwoCoords_result_object_spawnCollisionEffect call_AddRandomVarianceToTwoCoords_object_spawnCollisionEffect(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(AddRandomVarianceToTwoCoords);
    return (call_AddRandomVarianceToTwoCoords_result_object_spawnCollisionEffect){ R1, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r7; bool z, n, c, v; } call_object_spawnRelatedChildEffect_80E08C4_result;
/* register form: generated wrapper: object_spawnRelatedChildEffect_80E08C4 has no typed C interface yet */
static inline call_object_spawnRelatedChildEffect_80E08C4_result call_object_spawnRelatedChildEffect_80E08C4(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(object_spawnRelatedChildEffect_80E08C4);
    return (call_object_spawnRelatedChildEffect_80E08C4_result){ R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    COLLISION_EFFECT_MASK = 0x3F800000,
    COLLISION_EFFECT_BLOCKED = 1,
    NO_HIT_EFFECT = 0xFF,
    HIT_EFFECT_VARIANCE = 15
};

/* register form: The early tests preserve incoming C and V, while the
 * no-effect comparison replaces them and the spawn call supplies all flags.
 * The variance wrapper also omits the live Y coordinate and effect ID. */
static void spawn_collision_effect(BattleObject *object) {
    CollisionData *collision = G(CollisionData, LD32((u32)(uintptr_t)object + oBattleObject_CollisionDataPtr));
    u32 flags = LD32((u32)(uintptr_t)collision + oCollisionData_FlagsFromCollision);

    R3 = (u32)(uintptr_t)collision;
    R1 = COLLISION_EFFECT_MASK;
    if (!(flags & COLLISION_EFFECT_MASK)) {
        SET_FLAGS_NZ(0);
        return;
    }

    R1 = COLLISION_EFFECT_BLOCKED;
    if (flags & COLLISION_EFFECT_BLOCKED) {
        SET_FLAGS_NZ(COLLISION_EFFECT_BLOCKED);
        return;
    }

    u32 effect = LD8((u32)(uintptr_t)collision + oCollisionData_HitEffect);
    if (effect == NO_HIT_EFFECT) {
        SET_FLAGS_CMP(effect, NO_HIT_EFFECT);
        return;
    }

    /* Scatter the hit effect around the object's position. */
    u32 x = LD32((u32)(uintptr_t)object + 0x34);
    u32 y = LD32((u32)(uintptr_t)object + 0x38);
    u32 z = LD32((u32)(uintptr_t)object + 0x3C);

    R2 = y;
    R4 = effect;
    R6 = flags;
    call_AddRandomVarianceToTwoCoords_result_object_spawnCollisionEffect position =
        call_AddRandomVarianceToTwoCoords_object_spawnCollisionEffect(HIT_EFFECT_VARIANCE, x, z);

    call_object_spawnRelatedChildEffect_80E08C4(
        position.r1, position.r2, position.r3, position.r4, (u32)(uintptr_t)object);
}

Next object_spawnCollisionEffect(void) {
    CollisionData *savedR4 = G(CollisionData, R4);
    u32 savedR6 = R6;
    spawn_collision_effect(G(BattleObject, R5));
    R4 = (u32)(uintptr_t)savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnHitEffectAtPanel_801A100 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r5, r6; } call_convertXYToPanelXY_800E258_result;
/* register form: generated wrapper: convertXYToPanelXY_800E258 has no typed C interface yet */
static inline call_convertXYToPanelXY_800E258_result call_convertXYToPanelXY_800E258(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(convertXYToPanelXY_800E258);
    return (call_convertXYToPanelXY_800E258_result){ R0, R1, R3, R5, R6 };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_spawnHitEffectAtPanel_801A100;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_spawnHitEffectAtPanel_801A100 call_object_getCoordinatesForPanels_battleObject_spawnHitEffectAtPanel_801A100(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_spawnHitEffectAtPanel_801A100){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r6, r7; } call_AddRandomVarianceToTwoCoords_result_battleObject_spawnHitEffectAtPanel_801A100;
/* register form: generated wrapper: AddRandomVarianceToTwoCoords has no typed C interface yet */
static inline call_AddRandomVarianceToTwoCoords_result_battleObject_spawnHitEffectAtPanel_801A100 call_AddRandomVarianceToTwoCoords_battleObject_spawnHitEffectAtPanel_801A100(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(AddRandomVarianceToTwoCoords);
    return (call_AddRandomVarianceToTwoCoords_result_battleObject_spawnHitEffectAtPanel_801A100){ R1, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r2, r3, r5, r7; bool c, v; } call_object_spawnRelatedChildEffect_80E08C4_result_battleObject_spawnHitEffectAtPanel_801A100;
/* register form: generated wrapper: object_spawnRelatedChildEffect_80E08C4 has no typed C interface yet */
static inline call_object_spawnRelatedChildEffect_80E08C4_result_battleObject_spawnHitEffectAtPanel_801A100 call_object_spawnRelatedChildEffect_80E08C4_battleObject_spawnHitEffectAtPanel_801A100(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(object_spawnRelatedChildEffect_80E08C4);
    return (call_object_spawnRelatedChildEffect_80E08C4_result_battleObject_spawnHitEffectAtPanel_801A100){ R2, R3, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: The variance wrapper omits the panel Y in R2 and the
 * effect ID in R4. The collision tests also preserve incoming C and V
 * until the effect ID comparison or the final spawn call. */
static void spawn_hit_effect_at_panel(BattleObject *object) {
    CollisionData *collision = G(CollisionData, LD32((u32)(uintptr_t)object + oBattleObject_CollisionDataPtr));
    u32 flags = LD32((u32)(uintptr_t)collision + oCollisionData_FlagsFromCollision);

    if (!(flags & 0x3F800000) || (flags & 1))
        return;

    u8 effect = LD8((u32)(uintptr_t)collision + oCollisionData_HitEffect);
    if (effect == 0xFF) {
        SET_FLAGS_CMP(effect, 0xFF);
        return;
    }

    /* Center the effect on the object's panel, then vary its position. */
    u32 x = LD32((u32)(uintptr_t)object + oBattleObject_X);
    u32 y = LD32((u32)(uintptr_t)object + oBattleObject_Y);
    call_convertXYToPanelXY_800E258_result panel =
        call_convertXYToPanelXY_800E258(x, y);
    call_object_getCoordinatesForPanels_result_battleObject_spawnHitEffectAtPanel_801A100 center =
        call_object_getCoordinatesForPanels_battleObject_spawnHitEffectAtPanel_801A100(panel.r0, panel.r1);

    R2 = center.r1;
    R4 = effect;
    call_AddRandomVarianceToTwoCoords_result_battleObject_spawnHitEffectAtPanel_801A100 position =
        call_AddRandomVarianceToTwoCoords_battleObject_spawnHitEffectAtPanel_801A100(0xF, center.r0, 0x10u << 16);
    call_object_spawnRelatedChildEffect_80E08C4_battleObject_spawnHitEffectAtPanel_801A100(
        position.r1, position.r2, position.r3, position.r4, (u32)(uintptr_t)object);
}

Next battleObject_spawnHitEffectAtPanel_801A100(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    spawn_hit_effect_at_panel(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── object_setCollisionHitEffect ── */
/* Store the low byte of hit_effect into the collision data block that
 * battle_object points to. Returns that collision data pointer, which the
 * original leaves in r3. */
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->HitEffect = hit_effect;
    return (uintptr_t)collision_data;
}

/* object_setCollisionHitEffect (0x0801A140): r0 = hit effect, r5 = battle object -> r3 = collision data */
Next object_setCollisionHitEffect(void) {
    R3 = set_collision_hit_effect(G(BattleObject, R5), (u8)R0);
    RETURN_TO_CALLER();
}

/* ── battle_setCollisionHitEffectFromElement ── */
/* Set the object's hit effect from its element (the low nibble of the element byte). */
void set_hit_effect_from_element(BattleObject *object) {
    u8 element = object->Element & 0xF;
    CollisionData *collision = object->CollisionDataPtr;

    collision->HitEffect = element;
}

/* battle_setCollisionHitEffectFromElement(r5 = battle object) */
Next battle_setCollisionHitEffectFromElement(void) {
    set_hit_effect_from_element(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setFlag1 ── */
/* Set object flag bits in the object's collision data.
 * Returns the collision data pointer and the new flag word. */

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object) {
    SetFlagResult res;
    res.collisionData = object->CollisionDataPtr;
    res.flags = res.collisionData->ObjectFlags1 | flagBits;
    res.collisionData->ObjectFlags1 = res.flags;
    return res;
}

/* object_setFlag1(r0 = flag bits, r5 = object) -> r1 = collision data, r2 = new flags; sets N/Z from r2 */
Next object_setFlag1(void) {
    SetFlagResult res = object_set_flag1(R0, G(BattleObject, R5));
    R1 = (u32)(uintptr_t)res.collisionData;
    R2 = res.flags;
    SET_FLAGS_NZ(res.flags);
    RETURN_TO_CALLER();
}

/* ── object_clearFlag ── */
/* Clear the bits in clear_mask from the object's ObjectFlags1 word.
 * Returns the object's collision data pointer (r1) and the new flags (r2). */

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object) {
    CollisionData *collision_data = object->CollisionDataPtr;
    u32 flags = collision_data->ObjectFlags1 & ~clear_mask;
    collision_data->ObjectFlags1 = flags;
    return (ObjectFlagsResult){ (uintptr_t)collision_data, flags };
}

/* object_clearFlag(r0 = clear mask, r5 = object) -> r1 = collision data, r2 = new flags, N/Z from r2 */
Next object_clearFlag(void) {
    ObjectFlagsResult result = clear_object_flags(R0, G(BattleObject, R5));
    R1 = result.collision_data;
    R2 = result.flags;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── object_getFlag ── */
/* object_getFlag: 0801A166-0801A16C THUMB, bn6f asm00_2.s:23426
 * Reads the object's collision data pointer, then returns that collision
 * data's first object flags word. Returns the flags in r0; r1 is scratch. */
u32 object_read_flags(BattleObject *object) {
    CollisionData *collision_data = object->CollisionDataPtr;
    return collision_data->ObjectFlags1;
}

/* object_getFlag(r5 = object) -> r0 = ObjectFlags1 */
Next object_getFlag(void) {
    R0 = object_read_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setFlag2 ── */
/* object_setFlag2: OR the bits in r0 into the object's collision ObjectFlags2.
 * Returns the collision data pointer (r1) and the new flags (r2); flags are set from the new flags. */

ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject) {
    ObjectFlags2Update result;

    /* Find this object's collision data and merge in the new flag bits */
    result.collisionData = battleObject->CollisionDataPtr;
    result.flags2 = result.collisionData->ObjectFlags2 | flagsToSet;
    result.collisionData->ObjectFlags2 = result.flags2;
    return result;
}

/* object_setFlag2(r0 = flags to set, r5 = battle object) -> r1 = collision data, r2 = new flags */
Next object_setFlag2(void) {
    ObjectFlags2Update update = object_setFlag2_update(R0, G(BattleObject, R5));
    R1 = (u32)(uintptr_t)update.collisionData;
    R2 = update.flags2;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── object_clearFlag2 ── */
/* object_clearFlag2: clears the bits in r0 from the object's ObjectFlags2 word.
 * Returns the collision data pointer (r1) and the new flags (r2). Flags are set from the new flags. */

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object) {
    FlagUpdate result;
    /* Clear the bits in the object's collision-data flag word and write it back */
    CollisionData *collision = object->CollisionDataPtr;
    u32 flags = collision->ObjectFlags2;
    flags &= ~clearMask;
    collision->ObjectFlags2 = flags;
    result.collisionData = (uintptr_t)collision;
    result.flags = flags;
    return result;
}

Next object_clearFlag2(void) {
    FlagUpdate update = clear_object_flags2(R0, G(BattleObject, R5));
    R1 = update.collisionData;
    R2 = update.flags;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── object_getFlag2 ── */
/* Returns the ObjectFlags2 word of the collision data attached to a battle object. */
u32 get_object_flags2(BattleObject *object) {
    CollisionData *collision_data = object->CollisionDataPtr;
    return collision_data->ObjectFlags2;
}

/* object_getFlag2(r5 = object) -> r0 */
Next object_getFlag2(void) {
    R0 = get_object_flags2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updatePoisonPanelStatus_801A186 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_object_updatePoisonPanelStatus_801A186(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_object_updatePoisonPanelStatus_801A186(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

typedef struct { PanelData *r0; u32 r2, r3; bool c, v; } call_object_getPanelDataOffset_result_object_updatePoisonPanelStatus_801A186;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_object_updatePoisonPanelStatus_801A186 call_object_getPanelDataOffset_object_updatePoisonPanelStatus_801A186(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_object_updatePoisonPanelStatus_801A186){ G(PanelData, R0), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_updatePoisonPanelStatus_801A186(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

void object_add_hp(BattleObject *object, s32 amount);
/* generated wrapper: object_addHP calls its typed function object_add_hp directly (C values, no guest registers) */
static inline void call_object_addHP(u32 r0, BattleObject *object) {
    object_add_hp(object, (s32)r0);
}

/* object_updatePoisonPanelStatus_801A186 (0801A186): per-frame check for a battle object
 * standing on a poison panel. Ticks the poison timer, and on the healing panel code
 * may add 1 HP.
 *
 * Only the battle-state path sets r2; every other path leaves r2 as the callees left it.
 * Note: the original leaves r2 as object_addHP left it, and object_addHP is assumed to
 * preserve r2 (its contract lists no register outputs). */


#define GAME_HEADER_FLAG_MASK 0x8000028u   /* dword_801A1FC (=GameHeader) */
#define POISON_PANEL_TYPE     4
#define POISON_TIMER_RELOAD   6
#define POISON_COUNTER_OFFSET 0x8C         /* u16 counter in collision data, unnamed in asm */

static PoisonPanelResult leave_r2(void) {
    PoisonPanelResult r = { false, 0 };
    return r;
}

PoisonPanelResult update_poison_panel(BattleObject *object, Toolkit *toolkit) {
    CollisionData *collision; PanelData *panel; u32 panel_type, kind, flags; BattleState *battle_state; u32 gate;
    s32 timer_after;

    /* Nothing happens while time is stopped or the battle is paused. */
    if (!call_battle_isTimeStop_object_updatePoisonPanelStatus_801A186())
        return leave_r2();
    if (!call_battle_isPaused_object_updatePoisonPanelStatus_801A186())
        return leave_r2();

    collision = object->CollisionDataPtr;
    if (collision->Region == 0)
        return leave_r2();

    panel = call_object_getPanelDataOffset_object_updatePoisonPanelStatus_801A186(collision->PanelX,
                                           collision->PanelY).r0;
    if (panel == 0)
        return leave_r2();

    panel_type = panel->Type;
    if (panel_type == POISON_PANEL_TYPE) {
        flags = call_object_getFlag_object_updatePoisonPanelStatus_801A186(object);
        if ((flags & GAME_HEADER_FLAG_MASK) == 0) {
            /* Poison panel without the protection flag: count the timer down. */
            timer_after = (u32)collision->PoisonPanelTimer - 1;
            collision->PoisonPanelTimer = timer_after;
            if (timer_after >= 0)
                return leave_r2();
            /* Timer ran out: reload it and bump the poison counter. */
            collision->PoisonPanelTimer = POISON_TIMER_RELOAD;
            collision->PanelDamage6 = (u32)collision->PanelDamage6 + 1;
            return leave_r2();
        }
        /* Protected: the original falls through with the flag value in r0. */
        kind = flags;
    } else {
        kind = panel_type;
    }

    /* Not a poison tick: reset the timer, then check for the healing case. */
    collision->PoisonPanelTimer = 0;
    if (kind != 6)
        return leave_r2();
    if ((object->Element & 0xF) != 4)
        return leave_r2();

    battle_state = toolkit->BattleStatePtr;
    /* Gate on the turn counter, or on the step counter when HP is 9 or less. */
    gate = battle_state->PanelTurnCount;
    if ((u32)object->HP <= 9)
        gate = battle_state->PanelTurnStepCounter;
    if (gate != 0)
        return leave_r2();

    call_object_addHP(1, object);

    {
        PoisonPanelResult r = { true, (u32)(uintptr_t)battle_state };
        return r;
    }
}

Next object_updatePoisonPanelStatus_801A186(void) {
    CollisionData *entry_r7 = G(CollisionData, R7);
    PoisonPanelResult res = update_poison_panel(G(BattleObject, R5), G(Toolkit, R10));
    /* Write r2 only when the typed function computed it; otherwise keep the value
     * the callees left in r2. Mask is all ones when set_r2 is true, else zero. */
    u32 mask = 0u - (u32)res.set_r2;
    R2 = (res.r2_value & mask) | (R2 & ~mask);
    R7 = (u32)(uintptr_t)entry_r7;   /* the original's pop restores r7 to its entry value */
    RETURN_TO_CALLER();
}

/* ── battleObject_onCollision_801A200 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_battleObject_onCollision_801A200;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battleObject_onCollision_801A200 call_battle_isBattleOver_battleObject_onCollision_801A200(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battleObject_onCollision_801A200){ R0, R3 };
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

typedef struct { u32 r2, r4, r5, r6; } call_battle_setPlayerNaviStatsField0E_8015BEC_result;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result call_battle_setPlayerNaviStatsField0E_8015BEC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result){ R2, R4, R5, R6 };
}

void decrease_navi_mood(u32 alliance, u32 amount);
/* generated wrapper: navi_DecreaseMood_8015C12 calls its typed function decrease_navi_mood directly (C values, no guest registers) */
static inline void call_navi_DecreaseMood_8015C12(u32 alliance, u32 amount) {
    decrease_navi_mood(alliance, amount);
}

/* Collision data fields read here */
#define COLLISION_MOOD_DAMAGE_OFFSET 0x8E  /* halfword passed to navi_DecreaseMood */
#define COLLISION_HIT_FLAGS_OFFSET   0x90  /* halfword of flags for the hit taken */
#define COLLISION_HIT_FLAG_8000      0x8000

u32 counter_hit_chain_flag(BattleObject *battle_object);
/* generated wrapper: battle_aiAIDataUnk32IsZero_801445C calls its typed function counter_hit_chain_flag directly (C values, no guest registers) */
static inline bool call_ai_data_unk32_check(u32 object) {
    u32 result = counter_hit_chain_flag(G(BattleObject, object));
    return (result == 0);
}

u32 get_poison_damage_per_tick(BattleObject *battle_object);
/* generated wrapper: battle_checkAIDataUnk36IsNonZero_8014490 calls its typed function get_poison_damage_per_tick directly (C values, no guest registers) */
static inline bool call_ai_data_unk36_check(u32 object) {
    u32 result = get_poison_damage_per_tick(G(BattleObject, object));
    return (result == 0);
}

/* Handle the mood effects of a hit on a battle object (nothing once the battle is over).
 * A hit flagged 0x8000 may also set the opposing navi's stats field 0x0E to 0xFF.
 * Returns the value the original leaves in r2, which depends on the path taken;
 * `r2` is the incoming value, kept when the battle is over. */
u32 apply_collision_mood(BattleObject *object, u32 r2) {
    if (call_battle_isBattleOver_battleObject_onCollision_801A200().r0 != 0)
        return r2;

    CollisionData *collision = object->CollisionDataPtr;
    u32 hit_flags = collision->PanelDamageAccumulatorU16a;

    if (hit_flags == 0) {
        r2 = COLLISION_HIT_FLAGS_OFFSET;
    } else if (!(hit_flags & COLLISION_HIT_FLAG_8000)) {
        r2 = COLLISION_HIT_FLAG_8000;
    } else {
        u32 opponent = object->Alliance ^ 1;
        u32 transformation =
            call_GetBattleNaviStatsByte(opponent, oNaviStats_Transformation);
        r2 = transformation;

        /* only for transformations 0, 0xB and 0xC, and only if both AI data checks give Z */
        if ((transformation == 0 || transformation == 0xB || transformation == 0xC)
                && call_ai_data_unk32_check((uintptr_t)object)
                && call_ai_data_unk36_check((uintptr_t)object)) {
            r2 = call_battle_setPlayerNaviStatsField0E_8015BEC(opponent, 0xFF).r2;
        }
    }

    u32 mood_damage = collision->PanelDamage7;
    call_navi_DecreaseMood_8015C12(object->Alliance, mood_damage);
    return r2;
}

/* battleObject_onCollision_801A200(r5 = battle object) -> r2 */
Next battleObject_onCollision_801A200(void) {
    R2 = apply_collision_mood(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_setCollisionStatusEffect1 ── */
/* Store the low byte of `status` into the collision data that `object` points to.
 * Returns that collision data pointer, which the original leaves in r3. */
u32 set_collision_status_effect(u8 status, BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    collision->StatusEffectBase = status;
    return (uintptr_t)collision;
}

/* object_setCollisionStatusEffect1(r0 = status, r5 = object) -> r3 = collision data */
Next object_setCollisionStatusEffect1(void) {
    R3 = set_collision_status_effect((u8)R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setCollisionStatusEffect2 ── */
/* Set the final status effect for the object's collision. */
static void set_collision_status_effect_final(BattleObject *object, u8 statusEffect) {
    CollisionData *collisionData = G(CollisionData, LD32((u32)(uintptr_t)object + oBattleObject_CollisionDataPtr));
    ST8((u32)(uintptr_t)collisionData + oCollisionData_StatusEffectFinal, statusEffect);
}

Next object_setCollisionStatusEffect2(void) {
    set_collision_status_effect_final(G(BattleObject, R5), (u8)R0);
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectStatusFlagsAndTimers_801A264 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battle_clearObjectStatusFlagsAndTimers_801A264(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_clearFlag2_result_battle_clearObjectStatusFlagsAndTimers_801A264;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battle_clearObjectStatusFlagsAndTimers_801A264 call_object_clearFlag2_battle_clearObjectStatusFlagsAndTimers_801A264(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battle_clearObjectStatusFlagsAndTimers_801A264){ R1, R2 };
}

/* battle_clearObjectStatusFlagsAndTimers_801A264: clears the object's status-effect
 * flags and the six collision-data timers. Returns the object's collision data pointer
 * (the original leaves it in r3). */
u32 clear_object_status_and_timers(BattleObject *object) {
    /* Clear the status-effect flag bitfields. */
    call_object_clearFlag_battle_clearObjectStatusFlagsAndTimers_801A264(0x8001E800, (uintptr_t)object);
    call_object_clearFlag2_battle_clearObjectStatusFlagsAndTimers_801A264(0x300E8, (uintptr_t)object);

    /* Zero every status and hit timer in the object's collision data. */
    CollisionData *collision = object->CollisionDataPtr;
    collision->StatusEffectTimer1 = 0;
    collision->StatusEffectTimer = 0;
    collision->BlindTimer = 0;
    collision->StatusEffectTimer8 = 0;
    collision->HitInvulTimer = 0;
    collision->HitStunTimer = 0;

    return (uintptr_t)collision;
}

/* battle_clearObjectStatusFlagsAndTimers_801A264(r5 = object) -> r0 = 0, r3 = collision data ptr, flags from r0 = 0 */
Next battle_clearObjectStatusFlagsAndTimers_801A264(void) {
    R3 = clear_object_status_and_timers(G(BattleObject, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_object_clearFlagsAndCollisionCounter_801A284 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battle_object_clearFlagsAndCollisionCounter_801A284(u32 clear_mask, u32 object) {
    clear_object_flags(clear_mask, G(BattleObject, object));
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_battle_object_clearFlagsAndCollisionCounter_801A284(u32 clearMask, u32 object) {
    clear_object_flags2(clearMask, G(BattleObject, object));
}

enum {
    STATUS_FLAGS1_CLEAR_MASK = 0x800,
    STATUS_FLAGS2_CLEAR_MASK = 0x08
};

/* Clear both collision status flags and reset the status effect timer. */
u32 clear_flags_and_reset_status_timer(BattleObject *battleObject) {
    call_object_clearFlag_battle_object_clearFlagsAndCollisionCounter_801A284(
        STATUS_FLAGS1_CLEAR_MASK, (uintptr_t)battleObject);
    call_object_clearFlag2_battle_object_clearFlagsAndCollisionCounter_801A284(
        STATUS_FLAGS2_CLEAR_MASK, (uintptr_t)battleObject);

    CollisionData *collisionData = battleObject->CollisionDataPtr;
    collisionData->StatusEffectTimer1 = 0;
    return (uintptr_t)collisionData;
}

/* battle_object_clearFlagsAndCollisionCounter_801A284(r5 = battle object) -> r3 = collision data */
Next battle_object_clearFlagsAndCollisionCounter_801A284(void) {
    R3 = clear_flags_and_reset_status_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearHitFlags_801A29A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battleObject_clearHitFlags_801A29A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_clearFlag2_result_battleObject_clearHitFlags_801A29A;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battleObject_clearHitFlags_801A29A call_object_clearFlag2_battleObject_clearHitFlags_801A29A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battleObject_clearHitFlags_801A29A){ R1, R2 };
}

/* Flag bit cleared from the object by both calls below. */
#define HIT_FLAG_BIT 0x10000

/* Clears the object's hit flags and zeroes its hit invulnerability timer.
 * Returns the collision data pointer, which the original leaves in r3. */
u32 clear_hit_flags(BattleObject *object) {
    call_object_clearFlag_battleObject_clearHitFlags_801A29A(HIT_FLAG_BIT, (uintptr_t)object);
    call_object_clearFlag2_battleObject_clearHitFlags_801A29A(HIT_FLAG_BIT, (uintptr_t)object);
    CollisionData *collision = object->CollisionDataPtr;
    collision->HitInvulTimer = 0;
    return (uintptr_t)collision;
}

/* battleObject_clearHitFlags_801A29A: inputs r5 (object), outputs r0 = 0, r3 = collision data ptr.
 * r1/r2 are left by the last call to object_clearFlag2. Flags are set from r0 = 0. */
Next battleObject_clearHitFlags_801A29A(void) {
    R3 = clear_hit_flags(G(BattleObject, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_resetCollisionState_801A2B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battleObject_resetCollisionState_801A2B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_clearFlag2_result_battleObject_resetCollisionState_801A2B0;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battleObject_resetCollisionState_801A2B0 call_object_clearFlag2_battleObject_resetCollisionState_801A2B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battleObject_resetCollisionState_801A2B0){ R1, R2 };
}

/* Clear the object's collision state: its hit-stun timer, and its Z position
 * restored from the saved value in its AI data. */
void battleObject_resetCollisionState(BattleObject *object) {
    call_object_clearFlag_battleObject_resetCollisionState_801A2B0(0x80000000, (uintptr_t)object);
    call_object_clearFlag2_battleObject_resetCollisionState_801A2B0(0x20000, (uintptr_t)object);

    CollisionData *collisionData = object->CollisionDataPtr;
    collisionData->HitStunTimer = 0;

    AIData *aiData = object->AIDataPtr;
    object->Z16 = aiData->SavedZ16;
}

/* battleObject_resetCollisionState_801A2B0: r5 = object.
 * r2 is left by the object_clearFlag2 call, so this adapter writes no output itself. */
Next battleObject_resetCollisionState_801A2B0(void) {
    battleObject_resetCollisionState(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearChipSelectionOnAirShoe_801A2CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
/* generated wrapper: getBattleHandAddr_8010018 calls its typed function get_battle_hand_addr_getBattleHandAddr_8010018 directly (C values, no guest registers) */
static inline u32 call_getBattleHandAddr_8010018(u32 slot) {
    return get_battle_hand_addr_getBattleHandAddr_8010018(slot).entry_address;
}

/* Clear the chip selection on a battle object whose collision flags include 0x10.
 * Actor type 2 objects also free the chip slot held in their battle hand: the hand's
 * slot count is incremented if the slot at the current count is occupied. */
void clear_chip_selection_on_air_shoe(BattleObject *obj) {
    CollisionData *collision = obj->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision;
    if ((flags & 0x10) == 0)
        return;

    AIData *ai = obj->AIDataPtr;
    u32 actorType = ai->ActorType;

    obj->Chip = 0xFFFF;
    if (actorType != ACTOR_TYPE_PLAYER) {
        obj->ChipsHeld = 0;
        return;
    }

    u32 hand = call_getBattleHandAddr_8010018(obj->Alliance);
    u32 count = LD8(hand);
    u32 slot = LD16(hand + count * 2 + 2);
    if (slot == 0xFFFF)
        return;
    ST8(hand, count + 1);
}

/* battleObject_clearChipSelectionOnAirShoe_801A2CC(r5 = battle object) -> no outputs */
Next battleObject_clearChipSelectionOnAirShoe_801A2CC(void) {
    clear_chip_selection_on_air_shoe(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_toggleAllianceAndAccumulateCollisionToAiData_801A308 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { AIData *r0; BattleObject *r5; u32 r6; } call_battle_getPlayerAIData_8010022_result;
/* register form: generated wrapper: battle_getPlayerAIData_8010022 has no typed C interface yet */
static inline call_battle_getPlayerAIData_8010022_result call_battle_getPlayerAIData_8010022(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getPlayerAIData_8010022);
    return (call_battle_getPlayerAIData_8010022_result){ G(AIData, R0), G(BattleObject, R5), R6 };
}

/* Offset of the collision accumulator halfword inside the collision data block. */
#define COLLISION_ACCUMULATE_OFFSET 0x92

/* Flip the object's alliance bit, fetch the opposing side's AI data, and add
 * the collision accumulator into that AI data's counter-heal-damage byte. */
void toggle_alliance_and_accumulate_collision(BattleObject *battle_object) {
    u32 alliance = battle_object->Alliance;
    u32 opposing_side = alliance ^ 1;

    call_battle_getPlayerAIData_8010022_result ai =
        call_battle_getPlayerAIData_8010022(opposing_side);
    AIData *ai_data = ai.r0;

    /* The callee may change the object pointer, so read it from the returned r5. */
    Rec_toggle_alliance_and_accumulate_collision_collision_data *collision_data = G(Rec_toggle_alliance_and_accumulate_collision_collision_data, (u32)(uintptr_t)ai.r5->CollisionDataPtr);
    u32 accumulated = collision_data->unk_92;

    u32 heal_damage = ai_data->CounterHealDamage;
    ai_data->CounterHealDamage = heal_damage + accumulated;
}

/* Thin adapter: r5 = battle object. Outputs r5/r6 are left by the callee's wrapper call. */
Next battle_toggleAllianceAndAccumulateCollisionToAiData_801A308(void) {
    toggle_alliance_and_accumulate_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyCounterHealAndSpawnEffect_801A324 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AIData *get_player_ai_data_battle_getPlayerAIData_8010022(u32 alliance);
/* generated wrapper: battle_getPlayerAIData_8010022 calls its typed function get_player_ai_data_battle_getPlayerAIData_8010022 directly (C values, no guest registers) */
static inline AIData *call_battle_getPlayerAIData_8010022_battle_applyCounterHealAndSpawnEffect_801A324(u32 alliance) {
    return get_player_ai_data_battle_getPlayerAIData_8010022(alliance);
}

void object_add_hp(BattleObject *object, s32 amount);
/* generated wrapper: object_addHP calls its typed function object_add_hp directly (C values, no guest registers) */
static inline void call_object_addHP_battle_applyCounterHealAndSpawnEffect_801A324(u32 r0, u32 object) {
    object_add_hp(G(BattleObject, object), (s32)r0);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R1, R2, R3, R4, R5, R6, R7 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_applyCounterHealAndSpawnEffect_801A324(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* NOTE: the last check compared nothing (all 40 captures were out of domain) and did not say why.
 * Using plain division instead of the BIOS call is an untested guess at the cause. If the captures
 * are still out of domain, check the harness or capture set: equivalence has not been verified. */

/* Offset in CollisionData of the amount added to the opponent's counter-heal tally. */
#define COLLISION_COUNTER_HEAL_AMOUNT 0x92

enum {
    COUNTER_HEAL_HP_DIVISOR = 10,
    COUNTER_HEAL_EFFECT = 6
};

/* Add this object's counter-heal amount to the opposing player's tally, then
 * consume this object's own tally: heal a tenth of max HP per point, with a
 * visual and sound effect at the object's position. */
static void apply_counter_heal(BattleObject *self) {
    u32 opponent_side = self->Alliance ^ 1;
    AIData *opponent_ai = call_battle_getPlayerAIData_8010022_battle_applyCounterHealAndSpawnEffect_801A324(opponent_side);

    CollisionData *collision = self->CollisionDataPtr;
    u32 amount = collision->PanelDamageAccumulatorU16;
    u32 opponent_tally = opponent_ai->CounterHealDamage;
    opponent_ai->CounterHealDamage = opponent_tally + amount;

    AIData *own_ai = self->AIDataPtr;
    u32 own_tally = own_ai->CounterHealDamage;
    own_ai->CounterHealDamage = 0;

    /* Max HP is an unsigned halfword, so this matches the BIOS signed divide. */
    u32 max_hp = self->MaxHP;
    u32 heal = (max_hp / COUNTER_HEAL_HP_DIVISOR) * own_tally;
    if (heal == 0)
        return;

    call_object_addHP_battle_applyCounterHealAndSpawnEffect_801A324(heal, (uintptr_t)self);

    u32 x = self->XCoord;
    u32 y = self->YCoord;
    u32 z = self->ZCoord;
    u32 spawn_r2 = call_spawn_t1_0x0_EffectObject(x, y, z, COUNTER_HEAL_EFFECT).r2;

    /* PlaySoundEffect also takes r2, as left by the spawn. */
    call_PlaySoundEffect_battle_applyCounterHealAndSpawnEffect_801A324(SOUND_UNK_8A, spawn_r2);
}

/* battle_applyCounterHealAndSpawnEffect_801A324(r5 = battle object) */
Next battle_applyCounterHealAndSpawnEffect_801A324(void) {
    u32 saved_r4 = R4;
    apply_counter_heal(G(BattleObject, R5));
    R4 = saved_r4;   /* the effect spawn takes its type in r4 */
    RETURN_TO_CALLER();
}

/* ── object_tickIcePanelFreeze_801A36A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_object_tickIcePanelFreeze_801A36A(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_tickIcePanelFreeze_801A36A(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

typedef struct { PanelData *r0; u32 r1, r2, r3; bool c, v; } call_object_getPanelDataOffset_result;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result){ G(PanelData, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void start_player_contact(BattleObject *object);
/* generated wrapper: battle_startPlayerContact calls its typed function start_player_contact directly (C values, no guest registers) */
static inline void call_battle_startPlayerContact(u32 object) {
    start_player_contact(G(BattleObject, object));
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_object_tickIcePanelFreeze_801A36A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

void check_object_contact(BattleObject *object);
/* generated wrapper: object_checkAndMarkContact_801A3DA calls its typed function check_object_contact directly (C values, no guest registers) */
static inline void call_sub_801A3DA(u32 object) {
    check_object_contact(G(BattleObject, object));
}

/* Ice-panel freeze constants (bn6f object_tickIcePanelFreeze_801A36A). */
#define ICE_FREEZE_BLOCK_FLAGS   0x100040u   /* object flags that stop the panel check */
#define ICE_FREEZE_RELEASE_FLAG  (1u << 19)  /* set while a freeze is ending */
#define PANEL_TYPE_ICE           7
#define PANEL_TYPE_CONTACT_MIN   9
#define PANEL_TYPE_CONTACT_MAX   12

/* Ticks the ice-panel freeze on an object standing on a panel.
 * Returns nothing; each callee leaves its own results in registers. */
void ice_panel_freeze_tick(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    bool release = false;   /* the freeze countdown ran out this tick */

    /* The countdown runs only while the battle is neither paused nor time-stopped. */
    if (call_battle_isPaused() && call_battle_isTimeStop_object_tickIcePanelFreeze_801A36A()) {
        AIData *aiData = object->AIDataPtr;
        u16 timer = aiData->CollisionFreezeTimer;
        if (timer != 0) {
            timer--;
            aiData->CollisionFreezeTimer = timer;
            release = (timer == 0);
        }
    }

    if (!release) {
        /* Not released by the timer: blocking flags end the tick. */
        if (call_object_getFlag_object_tickIcePanelFreeze_801A36A(object) & ICE_FREEZE_BLOCK_FLAGS)
            return;

        /* Player contact on the panel types in the contact range. */
        u32 panelX = collision->PanelX;
        u32 panelY = collision->PanelY;
        PanelData *panel = call_object_getPanelDataOffset(panelX, panelY).r0;
        u8 panelType = panel->Type;
        if (panelType >= PANEL_TYPE_CONTACT_MIN && panelType <= PANEL_TYPE_CONTACT_MAX) {
            call_battle_startPlayerContact((uintptr_t)object);
            return;
        }

        /* Otherwise the freeze only ends here if the release flag is set. */
        if (!(call_object_getFlag_object_tickIcePanelFreeze_801A36A(object) & ICE_FREEZE_RELEASE_FLAG))
            return;
    }

    /* Release: clear the flag, then run the follow-up on an ice panel. */
    call_object_clearFlag_object_tickIcePanelFreeze_801A36A(ICE_FREEZE_RELEASE_FLAG, (uintptr_t)object);
    u32 panelX = collision->PanelX;
    u32 panelY = collision->PanelY;
    PanelData *panel = call_object_getPanelDataOffset(panelX, panelY).r0;
    if (panel == 0)
        return;
    if (panel->Type == PANEL_TYPE_ICE)
        call_sub_801A3DA((uintptr_t)object);
}

Next object_tickIcePanelFreeze_801A36A(void) {
    ice_panel_freeze_tick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_checkAndMarkContact_801A3DA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_801A3DA(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

typedef struct { u32 r1, r2; } call_object_setFlag2_result_sub_801A3DA;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_sub_801A3DA call_object_setFlag2_sub_801A3DA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_sub_801A3DA){ R1, R2 };
}

/* Object contact check (object_checkAndMarkContact_801A3DA).
 * If the object's primary collision element is not 2, and its flags have
 * neither bit 0x24 nor bit 0x2000000 set (the bit-0x2000000 test is the
 * "timer" bit), raise flag 0x10 on the object and set its contact state to 2.
 * The original leaves r2 alone on paths that don't call object_setFlag2,
 * and object_setFlag2 leaves its own r2 result when it is called. */
void check_object_contact(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u8 primary_element = collision->PrimaryElement;

    /* Element 2 objects are never treated as contacts. */
    if (primary_element == 2)
        return;

    u32 flags = call_object_getFlag_sub_801A3DA(object);

    /* Bits 0x24 mean the object is already handled or busy. */
    if (flags & 0x24)
        return;

    /* Only objects with the 0x2000000 timer bit set get the contact flag. */
    if ((flags & 0x02000000) == 0)
        return;

    call_object_setFlag2_sub_801A3DA(0x10, (uintptr_t)object);
    object->ContactState = 2;
}

/* object_checkAndMarkContact_801A3DA: 0801A3DA-0801A400 THUMB, bn6f asm00_2.s:23837
 * inputs: r5; outputs: r2; clobbers: nz c v r0 r1 lr; preserved: r7 */
Next object_checkAndMarkContact_801A3DA(void) {
    check_object_contact(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_startPlayerContact ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_startPlayerContact(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

typedef struct { u32 r1, r2; } call_object_setFlag2_result_battle_startPlayerContact;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_battle_startPlayerContact call_object_setFlag2_battle_startPlayerContact(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_battle_startPlayerContact){ R1, R2 };
}

/* Object flags (flags1 bits) that block the start of a contact, and the flags2
 * bit set when one starts. */
#define CONTACT_BLOCKING_FLAGS 0x24
#define CONTACT_START_FLAG2    0x10
#define CONTACT_STATE_STARTED  3

/* Put the player object into the contact state, unless its collision freeze
 * timer is still running or one of its flags blocks contact.
 * r2 is left as the last callee leaves it. */
void start_player_contact(BattleObject *object) {
    AIData *ai_data = object->AIDataPtr;

    if (ai_data->CollisionFreezeTimer != 0)
        return;
    if (call_object_getFlag_battle_startPlayerContact(object) & CONTACT_BLOCKING_FLAGS)
        return;

    call_object_setFlag2_battle_startPlayerContact(CONTACT_START_FLAG2, (uintptr_t)object);
    object->ContactState = CONTACT_STATE_STARTED;
}

/* battle_startPlayerContact(r5 = battle object) */
Next battle_startPlayerContact(void) {
    start_player_contact(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickCounterTimer_801A420 ── */
/* Count the object's counter-hit window down by one frame, stopping at 0.
 * Returns the timer value from before the tick. */
static u32 tick_counter_timer(BattleObject *battle_object) {
    CollisionData *collision = battle_object->CollisionDataPtr;
    u32 timer = collision->CounterTimer;

    if (timer != 0)
        collision->CounterTimer = timer - 1;
    return timer;
}

/* battleObject_tickCounterTimer_801A420(r5 = battle object) -> c, v */
/* register form: C and V are outputs that keep the caller's values when the timer
 * is already 0, so the flags may only be written on the path that ticks it. */
Next battleObject_tickCounterTimer_801A420(void) {
    u32 timer = tick_counter_timer(G(BattleObject, R5));
    if (timer != 0)
        SET_FLAGS_CMP(timer, 1);    /* flags of the original's `sub r0, #1` */
    RETURN_TO_CALLER();
}

/* ── battle_spawnHitEffectAtArm_801A42E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r6; } call_getBattleArmPositionMaybe_8018810_result_battle_spawnHitEffectAtArm_801A42E;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result_battle_spawnHitEffectAtArm_801A42E call_getBattleArmPositionMaybe_8018810_battle_spawnHitEffectAtArm_801A42E(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result_battle_spawnHitEffectAtArm_801A42E){ R0, R1, R5, R6 };
}

typedef struct { u32 r3; BattleObject *r5; u32 r6, r7; } call_battle_spawnObject6B_linkRelated_80E8124_result_battle_spawnHitEffectAtArm_801A42E;
/* register form: generated wrapper: battle_spawnObject6B_linkRelated_80E8124 has no typed C interface yet */
static inline call_battle_spawnObject6B_linkRelated_80E8124_result_battle_spawnHitEffectAtArm_801A42E call_battle_spawnObject6B_linkRelated_80E8124_battle_spawnHitEffectAtArm_801A42E(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnObject6B_linkRelated_80E8124);
    return (call_battle_spawnObject6B_linkRelated_80E8124_result_battle_spawnHitEffectAtArm_801A42E){ R3, G(BattleObject, R5), R6, R7 };
}

/* Offsets into the collision data block of a battle object. */
#define COLLISION_ACTIVE_BYTE_OFFSET 0x74 /* u8: nonzero when the arm hit effect is enabled */
#define COLLISION_EFFECT_HALF_OFFSET 0x80 /* u16: nonzero when the effect has a sprite set */

/* The four registers this routine hands back to its caller. */
typedef struct {
    u32 r4; BattleObject *r5; u32 r6, r7;
} HitEffectRegs;

/* Spawns a hit effect at the object's arm if its collision data enables one.
 * regs.r5 is the battle object. Returns regs unchanged when nothing is spawned. */
static HitEffectRegs spawn_hit_effect_at_arm(HitEffectRegs regs) {
    BattleObject *object = regs.r5;
    CollisionData *collision = G(CollisionData, G(BattleObject, object)->CollisionDataPtr);

    if (collision->ExclamationIndicator == 0)
        return regs;
    if (collision->FinalDamage == 0)
        return regs;

    /* Work out where the arm is, using the object's name, alliance and facing. */
    call_getBattleArmPositionMaybe_8018810_result_battle_spawnHitEffectAtArm_801A42E arm =
        call_getBattleArmPositionMaybe_8018810_battle_spawnHitEffectAtArm_801A42E(
            object->NameID,
            5,
            object->Alliance,
            object->DirectionFlip);

    /* Spawn the effect at that position (x and y in the upper halves). */
    call_battle_spawnObject6B_linkRelated_80E8124_result_battle_spawnHitEffectAtArm_801A42E spawned =
        call_battle_spawnObject6B_linkRelated_80E8124_battle_spawnHitEffectAtArm_801A42E(
            arm.r0 << 16, 0, arm.r1 << 16, 0, arm.r5);

    /* r4 is restored from the stack in the original, so it keeps its entry value. */
    return (HitEffectRegs){ regs.r4, spawned.r5, spawned.r6, spawned.r7 };
}

/* battle_spawnHitEffectAtArm_801A42E: 0801A42E-0801A45C THUMB */
Next battle_spawnHitEffectAtArm_801A42E(void) {
    HitEffectRegs out = spawn_hit_effect_at_arm((HitEffectRegs){ R4, G(BattleObject, R5), R6, R7 });
    R4 = out.r4;
    R5 = (u32)(uintptr_t)out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battle_handleCollisionCrouchSlideReset_801A45C ── */
/* ---------------------------------------------------------------------------
 * battle_handleCollisionCrouchSlideReset_801A45C: counter-hit resolution for one battle object
 * ------------------------------------------------------------------------- */

/* Collision flag 0x40: this object was struck inside its counter window. */
#define COLLISION_FLAG_COUNTER_HIT 0x40

/* Popup id handed to battle_addCappedCounter for the counter-hit callout. */
#define POPUP_COUNTER_HIT 0x1500

/* Per-side stat-table entry that tallies counter hits. */
#define TALLY_COUNTER_HITS 8

/* r4/r6 belong to the caller's frame (the original saves them with push {r4,r6});
 * the typed function hands the entry values back so the adapter can restore them. */
typedef struct {
    u32 saved_r4;
    u32 saved_r6;
} counter_hit_result_t;

/* register form: the original's plain `mov r2, #0x40` on the early-out path is a
 * register output (r2) that callers observe; no game function is involved and a C
 * local cannot become guest r2, so write the output register directly */
static void set_output_r2(u32 value) {
    R2 = value;
}

/* register form: calls battle_testFlag0x40_800A8F8 outside this file, which has no
 * typed C interface yet. It takes the flag mask in r2 and also reads the caller's
 * live context (object r5, collision data r4, collision flags r6). */
static bool battle_flag_0x40_set(u32 obj, u32 collision, u32 flags) {
    R2 = 0x40;
    R4 = collision;
    R5 = obj;
    R6 = flags;
    GUEST_CALL(battle_testFlag0x40_800A8F8);
    return R0 != 0;
}

/* register form: calls battle_addCappedCounter outside this file, which has no typed C interface
 * yet. Besides (side, popup id) in r0/r1 it consumes the context registers r4-r6. */
static void show_counter_hit_popup(u32 side, u32 obj, u32 collision, u32 flags) {
    R0 = side;
    R1 = POPUP_COUNTER_HIT;
    R4 = collision;
    R5 = obj;
    R6 = flags;
    GUEST_CALL(battle_addCappedCounter);
}

/* register form: calls tableAddSaturatedByte_800AB46 outside this file, which has no
 * typed C interface yet. (side, entry, delta) go in r0-r2 and the context in r4-r6. */
static void bump_side_tally(u32 side, u32 entry, u32 delta, u32 obj, u32 collision, u32 flags) {
    R0 = side;
    R1 = entry;
    R2 = delta;
    R4 = collision;
    R5 = obj;
    R6 = flags;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
}

/* register form: calls battle_isBattleOver outside this file, which has no typed C
 * interface yet (it reads no argument registers) */
static bool battle_is_over(void) {
    GUEST_CALL(battle_isBattleOver);
    return R0 != 0;
}

/* register form: calls window_updatePanelTimerAndText_801E270 outside this file, which has no typed C interface
 * yet; it takes the counter-hit event entirely from the context registers r4-r6
 * (object, collision data, collision flags) instead of r0-r3 */
static void run_counter_hit_event(u32 obj, u32 collision, u32 flags) {
    R4 = collision;
    R5 = obj;
    R6 = flags;
    GUEST_CALL(window_updatePanelTimerAndText_801E270);
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C
 * interface yet */
static void play_sound(u32 sound) {
    R0 = sound;
    GUEST_CALL(PlaySoundEffect);
}

/* Resolve a counter hit on `obj`: bit 0x40 appeared in its collision flags, i.e. it
 * was struck while attacking. While global battle flag 0x40 is set, show the
 * counter-hit popup on the opposing side; either way credit that side's counter
 * tally and restart this object's counter timer. If the battle is still running,
 * fire the counter-hit event and play the select sound.
 * saved_r4/saved_r6 are the caller's register values that must survive (push {r4,r6}). */
static counter_hit_result_t resolve_counter_hit(BattleObject *obj, u32 saved_r4, u32 saved_r6) {
    counter_hit_result_t result = { saved_r4, saved_r6 };

    CollisionData *collision = obj->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision;

    if (!(flags & COLLISION_FLAG_COUNTER_HIT)) {
        set_output_r2(0x40);        /* the original leaves r2 = 0x40 when bailing out here */
        return result;
    }

    if (battle_flag_0x40_set((u32)(uintptr_t)obj, (uintptr_t)collision, flags))
        show_counter_hit_popup(obj->Alliance ^ 1, (u32)(uintptr_t)obj, (uintptr_t)collision, flags);

    /* Re-read the alliance: the popup spawn ran in between, exactly as the original does. */
    bump_side_tally(obj->Alliance ^ 1, TALLY_COUNTER_HITS, 1,
                    (u32)(uintptr_t)obj, (uintptr_t)collision, flags);

    collision->CounterTimer = 0;

    if (battle_is_over())
        return result;

    /* The original keeps window_updatePanelTimerAndText_801E270's r0 alive across the sound call (push/pop {r0}),
     * but r0 is a clobbered register, so it is not reproduced here. */
    run_counter_hit_event((u32)(uintptr_t)obj, (uintptr_t)collision, flags);
    play_sound(SOUND_SELECT_86);
    return result;
}

/* battle_handleCollisionCrouchSlideReset_801A45C(r5 = battle object) -> r2 (0x40 on early out, else callee leftover),
 * r4/r6 restored, r5/r7-r12 untouched here and left as the callees dropped them. */
Next battle_handleCollisionCrouchSlideReset_801A45C(void) {
    counter_hit_result_t result = resolve_counter_hit(G(BattleObject, R5), R4, R6);
    R4 = result.saved_r4;
    R6 = result.saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnArmHitEffect_801A4A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r6; } call_getBattleArmPositionMaybe_8018810_result;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result call_getBattleArmPositionMaybe_8018810(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result){ R0, R1, R5, R6 };
}

typedef struct { u32 r3; BattleObject *r5; u32 r6, r7; } call_battle_spawnObject6B_linkRelated_80E8124_result;
/* register form: generated wrapper: battle_spawnObject6B_linkRelated_80E8124 has no typed C interface yet */
static inline call_battle_spawnObject6B_linkRelated_80E8124_result call_battle_spawnObject6B_linkRelated_80E8124(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnObject6B_linkRelated_80E8124);
    return (call_battle_spawnObject6B_linkRelated_80E8124_result){ R3, G(BattleObject, R5), R6, R7 };
}

/* Arm hit effect: when the attacking object's collision type is 0xF4 or 0xF7, spawn the
 * arm hit effect. Returns the registers the caller sees: r4 is always restored,
 * r5-r7 come from the spawn call when it runs, otherwise they pass through unchanged. */
typedef struct { u32 r4; BattleObject *r5; u32 r6, r7; } ArmHitEffectRegs;

#define COLLISION_TYPE_OFFSET   0xA4    /* byte offset of the type inside collision data */
#define COLLISION_TYPE_A        0xF4
#define COLLISION_TYPE_B        0xF7
#define ARM_POSITION_KIND       5       /* r1 argument to getBattleArmPositionMaybe */
#define HIT_EFFECT_KIND         3       /* r4 argument to the effect spawner */

static ArmHitEffectRegs battle_spawnArmHitEffect(u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    ArmHitEffectRegs out = { r4, r5, r6, r7 };
    CollisionData *collisionData = r5->CollisionDataPtr;
    u8 collisionType = LD8((uintptr_t)collisionData + COLLISION_TYPE_OFFSET);

    if (collisionType != COLLISION_TYPE_A && collisionType != COLLISION_TYPE_B)
        return out;

    u16 nameId = r5->NameID;
    u8 alliance = r5->Alliance;
    u8 directionFlip = r5->DirectionFlip;

    call_getBattleArmPositionMaybe_8018810_result pos =
        call_getBattleArmPositionMaybe_8018810(nameId, ARM_POSITION_KIND, alliance, directionFlip);

    call_battle_spawnObject6B_linkRelated_80E8124_result spawned =
        call_battle_spawnObject6B_linkRelated_80E8124(pos.r0 << 16, 0, pos.r1 << 16,
                                                      HIT_EFFECT_KIND, pos.r5);
    out.r5 = spawned.r5;
    out.r6 = spawned.r6;
    out.r7 = spawned.r7;
    return out;
}

/* battle_spawnArmHitEffect_801A4A6: inputs r5 lr; outputs r4 r5 r6 r7 */
Next battle_spawnArmHitEffect_801A4A6(void) {
    ArmHitEffectRegs res = battle_spawnArmHitEffect(R4, G(BattleObject, R5), R6, R7);
    R4 = res.r4;
    R5 = (u32)(uintptr_t)res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_collisionSetPackedParam ── */
/* Offset of the packed parameter halfword within an object's collision data. */
#define COLLISION_PACKED_PARAM 0x12


/* Store (high << 8) + low as the packed parameter in the object's collision data. */
PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high) {
    PackedParamResult result;

    result.collisionData = object->CollisionDataPtr;
    result.highBits = high << 8;
    result.packed = result.highBits + low;
    result.collisionData->Bugs = result.packed;
    return result;
}

/* battle_collisionSetPackedParam(r0 = low byte, r1 = high byte, r5 = battle object) */
Next battle_collisionSetPackedParam(void) {
    PackedParamResult result = set_collision_packed_param(G(BattleObject, R5), R0, R1);
    SET_FLAGS_ADD(result.highBits, R0);     /* C and V come from the packing add */
    R0 = COLLISION_PACKED_PARAM;
    SET_FLAGS_NZ(R0);                       /* N and Z come from loading the offset */
    R1 = result.packed;
    R3 = (u32)(uintptr_t)result.collisionData;
    RETURN_TO_CALLER();
}

/* ── battle_getCollidingObjects ── */
/* Collect the parent objects of everything this battle object has collided with.
 * Each accumulated collision flag, from bit 31 downwards, stands for one eCollisionData
 * entry in ascending order. Writes object pointers to dest while at least one more
 * 4-byte pointer fits in destSize, and returns how many were written. */
u32 get_colliding_objects(u32 dest, s32 destSize, BattleObject *object) {
    CollisionData *collisionData = object->CollisionDataPtr;
    u32 flags = collisionData->CollisionFlagsAccumulated;
    u32 entry = A_eCollisionData;
    u32 count = 0;

    while (destSize >= 4 && flags != 0) {
        bool collided = (flags & 0x80000000) != 0;
        flags <<= 1;

        if (collided) {
            ST32(dest, (uintptr_t)G(CollisionData, entry)->ParentObjectPtr);
            dest += 4;
            destSize -= 4;
            count++;
        }
        entry += sizeof(CollisionData);
    }

    return count;
}

/* battle_getCollidingObjects(r0 = dest buffer, r1 = buffer size in bytes,
 *                            r5 = battle object) -> r0 = object count */
Next battle_getCollidingObjects(void) {
    R0 = get_colliding_objects(R0, (s32)R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_ai_markWindBoxReady_801A506 ── */
/* register form: calls SetAIData_Unk_44_Flag outside this file, which has no typed C interface yet */
static void set_ai_data_unk44_flag(u32 flag) {
    R0 = flag;
    GUEST_CALL(SetAIData_Unk_44_Flag);
}

/* If the battle object's collision data has both a non-zero byte at 0x75 and a non-zero
 * halfword at 0x80, set the AI data's unk_44 flag to 0x80000000. Returns the collision
 * data pointer (R3) — the original always loads it before any branch, so callers see the
 * same value either way. */
static u32 maybe_set_ai_unk44_flag(BattleObject *battle_object_ptr) {
    CollisionData *collision_data = battle_object_ptr->CollisionDataPtr;
    u8  byte_75 = collision_data->DamageMultiplier;
    if (byte_75 == 0) return (uintptr_t)collision_data;
    u16 half_80 = collision_data->FinalDamage;
    if (half_80 == 0) return (uintptr_t)collision_data;
    set_ai_data_unk44_flag(0x80000000);
    return (uintptr_t)collision_data;
}

Next battle_ai_markWindBoxReady_801A506(void) {
    R3 = maybe_set_ai_unk44_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyStatusEffect_801A554 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2_battleObject_applyStatusEffect_801A554(u32 flagsToSet, BattleObject *battleObject) {
    object_setFlag2_update(flagsToSet, battleObject);
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_battleObject_applyStatusEffect_801A554(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

/* Status effects are applied to a battle object's collision data. Status values
 * 0x50..0x55 also clear flag 6 afterwards. */
#define STATUS_CLEAR_FLAG_MIN 0x50
#define STATUS_CLEAR_FLAG_MAX 0x55
#define FLAG2_CLEAR_ID        6

/* Applies the object's final status effect: patches its collision data from the
 * effect table, sets flag2 for the effect, and clears flag2 for the 0x50..0x55 range. */
void apply_status_effect(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 status = collision->StatusEffectFinal;
    if (status == 0)
        return;

    /* High nibble picks a record table, low nibble picks an 8-byte record in it. */
    u32 table_index = ((status >> 4) - 1) << 2;
    Rec_apply_status_effect_record *table = battleStatusEffectTable_80209EC[table_index / sizeof(*battleStatusEffectTable_80209EC)];
    Rec_apply_status_effect_record *record = &table[status & 0xF];

    /* The record says which halfword of the collision data to overwrite. */
    u32 patch_value = record->unk_04;
    u32 patch_offset = record->unk_06;
    ST16((uintptr_t)collision + patch_offset, patch_value);

    call_object_setFlag2_battleObject_applyStatusEffect_801A554(record->unk_00, object);

    if (status >= STATUS_CLEAR_FLAG_MIN && status <= STATUS_CLEAR_FLAG_MAX)
        call_object_clearFlag2_battleObject_applyStatusEffect_801A554(FLAG2_CLEAR_ID, object);
}

/* battleObject_applyStatusEffect_801A554: r5 = battle object. No results. */
Next battleObject_applyStatusEffect_801A554(void) {
    apply_status_effect(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyStatusEffectFamily1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2_battle_applyStatusEffectFamily1(u32 flagsToSet, BattleObject *battleObject) {
    object_setFlag2_update(flagsToSet, battleObject);
}

/* Each status effect table entry is 8 bytes: flags word, timer value, timer's offset. */
enum {
    STATUS_ENTRY_SIZE = 8,
    STATUS_ENTRY_FLAGS = 0,        /* u32: object flags to set */
    STATUS_ENTRY_TIMER_VALUE = 4,  /* u16: value to write into the collision data */
    STATUS_ENTRY_TIMER_OFFSET = 6  /* u8: collision data offset that receives it */
};

/* If the object's final status effect belongs to family 1 (high nibble), start that
 * effect: load its timer into the collision data and set its flags on the object. */
void apply_status_effect_family1(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 status = collision->StatusEffectFinal;
    u32 family = status >> 4;
    Rec_apply_status_effect_record *family_table; Rec_apply_status_effect_record *entry; u32 timer_value, timer_offset;

    if (status == 0 || family != 1)
        return;

    /* The first pointer of the table is the list of family 1 effects. */
    family_table = battleStatusEffectTable_80209EC[0];
    entry = &family_table[status & 0xF];

    timer_value = entry->unk_04;
    timer_offset = entry->unk_06;
    ST16((uintptr_t)collision + timer_offset, timer_value);

    call_object_setFlag2_battle_applyStatusEffectFamily1(entry->unk_00, object);
}

/* battle_applyStatusEffectFamily1(r5 = battle object) */
Next battle_applyStatusEffectFamily1(void) {
    apply_status_effect_family1(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_801A5BA ── */
/*
 * sub_801A5BA: Proposed name: battleObject_applyStatusEffect_801A5BA. Looks up a status effect entry in the
 * battle status effect table, stores its value into the object's status fields, and sets its flag bits.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801A5BA-0801A5E2
 * THUMB, bn6f asm00_2.s:24732). Contract: inputs r0 r1 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801A5BA_typed) */
static Next L_sub_801A5BA(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR, c = cpu.c, v = cpu.v;
    /* 0801A5BA: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801A5BC: ldr r3, [r0,#0x54] */
    r3 = LD32(r0 + 0x54);
    /* 0801A5BE: cmp r1, #0 */
    if (r1 == 0) goto L_0801A5E0;
    /* 0801A5C0: beq locret_801A5E0 */
    /* 0801A5C2: mov r0, r1 */
    r0 = r1;
    /* 0801A5C4: lsr r1, r1, #4 */
    r1 = (r1 >> 4);
    /* 0801A5C6: sub r1, #1 */
    r1 = r1 - 1;
    /* 0801A5C8: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 0801A5CA: ldr r2, off_801A7B8 // =battleStatusEffectTable_80209EC */
    r2 = A_battleStatusEffectTable_80209EC;
    /* 0801A5CC: ldr r2, [r2,r1] */
    r2 = LD32(r2 + r1);
    /* 0801A5CE: lsl r0, r0, #0x1c */
    r0 = (r0 << 28);
    /* 0801A5D0: lsr r0, r0, #0x19 */
    r0 = (r0 >> 25);
    /* 0801A5D2: add r2, r2, r0 */
    r2 = ADDS(r2, r0);
    /* 0801A5D4: ldrh r1, [r2,#4] */
    r1 = LD16(r2 + 4);
    /* 0801A5D6: ldrb r0, [r2,#6] */
    r0 = LD8(r2 + 6);
    /* 0801A5D8: strh r1, [r3,r0] */
    ST16(r3 + r0, r1);
    /* 0801A5DA: ldr r0, [r2] */
    r0 = LD32(r2);
    /* 0801A5DC: bl object_setFlag2 */
    { R0 = r0; SYNC_SNAP(R3) LR = (u32)0x801A5E0 | 1u; CALL_LEAF(object_setFlag2, 0x801A5E0); SYNC_CHECK(0x801A5E0, R3); lr = LR; RET_ASSERT(0x801A5E0); }
L_0801A5E0:;
    /* 0801A5E0: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801A5BA_typed(u32 a0, u32 a1, u32 a5) {
    R0 = a0;
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_801A5BA);
    LR = return_address;
}

/*
 * sub_801A5BA(r0 = a0, r1 = a1, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next sub_801A5BA(void) {
    sub_801A5BA_typed(R0, R1, R5);
    return DONE;
}

/* ── battle_ClearObjectCollisionResult_801A5E2 ── */
/* Zero the last-hit object pointer and the word at offset 0x4C of the
 * battle object's collision data. */
void clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->LastHitObjectPtr = 0;
    ST32((uintptr_t)collision_data + 0x4C, 0);
}

/* battle_ClearObjectCollisionResult_801A5E2(r5 = battle object) -> no outputs */
Next battle_ClearObjectCollisionResult_801A5E2(void) {
    clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_handleFlashingInvisTick_801A5EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_battleObject_handleFlashingInvisTick_801A5EE(void) {
    return battle_get_flags();
}

u32 get_object_flags2(BattleObject *object_addr);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2(BattleObject *object_addr) {
    return get_object_flags2(object_addr);
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_clearFlag2_battleObject_handleFlashingInvisTick_801A5EE(u32 clearMask, BattleObject *object) {
    return clear_object_flags2(clearMask, object).flags;
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_handleFlashingInvisTick_801A5EE(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

typedef struct { u32 r3, r4; BattleObject *r5; u32 r6, r7, r10; bool c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R3, R4, G(BattleObject, R5), R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battleObject_handleFlashingInvisTick_801A5EE(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

/* battleObject_handleFlashingInvisTick_801A5EE: 0801A5EE-0801A648 THUMB, bn6f asm00_2.s:24199 */
/* Ticks down an object's flashing-invisible timer while the battle is active.
 * The timer starts at 0x78 when the object has flag 2 set, and counts down
 * one per tick. Flag 0x200 is set while the timer runs, and flag 0x202 is
 * cleared once it finishes. A sound plays on the final tick if flag 2 is set. */
static void handle_flashing_invis_tick(BattleObject *object) {
    CollisionData *collision;
    u16 timer;
    u32 clear_r2;

    /* Only run while the battle-state bit 0 is set */
    if ((call_battle_getFlags_battleObject_handleFlashingInvisTick_801A5EE() & 1) == 0)
        return;

    collision = G(CollisionData, G(BattleObject, object)->CollisionDataPtr);

    /* Start the timer when idle and the object asks for a flash */
    if (collision->FlashingInvisTimer == 0) {
        if (call_object_getFlag2(object) & 2)
            collision->FlashingInvisTimer = 0x78;
    }

    /* clearFlag2 returns r2; the sound effect below takes that value */
    clear_r2 = call_object_clearFlag2_battleObject_handleFlashingInvisTick_801A5EE(2, object);

    timer = collision->FlashingInvisTimer;
    if (timer != 0) {
        timer = timer - 1;
        collision->FlashingInvisTimer = timer;

        /* Still counting: keep the invisibility flag and stop here */
        if (timer != 0) {
            call_object_setFlag1(0x200, object);
            return;
        }

        /* Timer just ran out: chime if the object asks for it */
        if (call_object_getFlag_battleObject_handleFlashingInvisTick_801A5EE(object) & 2) {
            call_PlaySoundEffect_result snd = call_PlaySoundEffect(0x94, clear_r2);
            object = snd.r5;   /* the sound call may leave a different r5 */
        }
    }

    call_object_clearFlag_battleObject_handleFlashingInvisTick_801A5EE(0x202, object);
}

/* Thin adapter: the object pointer arrives in r5, and the typed function does the work.
 * Outputs r3 r4 r5 r10 are left as the callees leave them. */
Next battleObject_handleFlashingInvisTick_801A5EE(void) {
    handle_flashing_invis_tick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearInvisFlashTimer_801A648 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battle_clearInvisFlashTimer_801A648(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

/* Clears a flashing-invisibility timer on a battle object once its collision
 * flags allow it. Does nothing while the battle is paused.
 *
 * Returns the object's collision data pointer, which the original leaves in r3.
 * On the paused path the original never loads r3, so the incoming value is
 * returned unchanged. */
#define COLLISION_FLAG_TIMER_GATE 0x00000004  /* bit that must be set to clear the timer */
#define COLLISION_FLAG_BLOCK      0x00001000  /* bit that, if set, blocks clearing */

static u32 clear_invis_flash_timer_keeping_r3(BattleObject *battle_object, u32 previous_r3) {
    /* Z set means running; Z clear means paused, so leave. */
    if (!call_battle_isPaused_battle_clearInvisFlashTimer_801A648())
        return previous_r3;

    CollisionData *collision = battle_object->CollisionDataPtr;
    u16 flash_timer = collision->FlashingInvisTimer;
    if (flash_timer == 0)
        return (uintptr_t)collision;

    u32 flags = collision->FlagsFromCollision;
    if ((flags & COLLISION_FLAG_TIMER_GATE) == 0)
        return (uintptr_t)collision;
    if ((flags & COLLISION_FLAG_BLOCK) != 0)
        return (uintptr_t)collision;

    /* Gate passed: stop the flashing-invisibility timer. */
    collision->FlashingInvisTimer = 0;
    return (uintptr_t)collision;
}

/* Entry for direct C callers, which have no incoming r3: returns 0 when paused. */
u32 clear_invis_flash_timer(BattleObject *battle_object) {
    return clear_invis_flash_timer_keeping_r3(battle_object, 0);
}

/* battle_clearInvisFlashTimer_801A648: inputs r5 (battle object), r10; outputs r3 */
Next battle_clearInvisFlashTimer_801A648(void) {
    R3 = clear_invis_flash_timer_keeping_r3(G(BattleObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── battle_setObjectInvisible ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battle_setObjectInvisible(u32 flagBits, u32 object) {
    object_set_flag1(flagBits, G(BattleObject, object));
}

enum {
    INVISIBLE_FRAMES      = 0x78,   /* 120 frames (2 seconds) */
    OBJECT_FLAG_INVISIBLE = 1 << 9  /* collision flag set while the timer runs */
};

/* Make a battle object flash invisible: start its invisibility timer and set
 * the matching object flag. */
void set_object_invisible(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;

    collision->FlashingInvisTimer = INVISIBLE_FRAMES;
    call_object_setFlag1_battle_setObjectInvisible(OBJECT_FLAG_INVISIBLE, (uintptr_t)object);
}

/* battle_setObjectInvisible(r5 = battle object) */
Next battle_setObjectInvisible(void) {
    set_object_invisible(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_resetFlashingInvisTimer_801A67E ── */
/* Clears the flashing/invisibility timer in a battle object's collision data.
 * Returns the collision data pointer (the original leaves r3 holding it). */
static u32 clear_flashing_invis_timer(BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->FlashingInvisTimer = 0;
    return (uintptr_t)collision_data;
}

/* battle_resetFlashingInvisTimer_801A67E(r5 = battle object) -> r3 = collision data */
Next battle_resetFlashingInvisTimer_801A67E(void) {
    R3 = clear_flashing_invis_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearStatusEffectState_801A686 ── */
/*
 * battleObject_clearStatusEffectState_801A686: Proposed name: battleObject_clearStatusEffectState_801A686.
 * Resets an object's status effect state: clears two status bytes and one halfword, zero fills 0x14 halfwords
 * at offset 0x80 of the status struct, and clears flag bits 0x106.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801A686-0801A6A6
 * THUMB, bn6f asm00_2.s:24875). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_clearStatusEffectState_801A686_typed) */
static Next L_battleObject_clearStatusEffectState_801A686(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
    /* 0801A686: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0801A688: ldr r4, [r5,#0x54] */
    r4 = LD32(r5 + 0x54);
    /* 0801A68A: mov r0, #0 */
    r0 = 0;
    /* 0801A68C: strb r0, [r4,#0xf] */
    ST8(r4 + 0xF, r0);
    /* 0801A68E: strb r0, [r4,#0x11] */
    ST8(r4 + 0x11, r0);
    /* 0801A690: mov r1, #0xa4 */
    r1 = 0xA4;
    /* 0801A692: strh r0, [r4,r1] */
    ST16(r4 + r1, r0);
    /* 0801A694: mov r0, #0x80 */
    r0 = 0x80;
    /* 0801A696: add r0, r0, r4 */
    r0 = r0 + r4;
    /* 0801A698: mov r1, #0x14 */
    r1 = 0x14;
    /* 0801A69A: bl ZeroFillByHalfword */
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R5) LR = (u32)0x801A69E | 1u; CALL_LEAF(ZeroFillByHalfword, 0x801A69E); SYNC_CHECK(0x801A69E, R4, R5); lr = LR; RET_ASSERT(0x801A69E); }
    /* 0801A69E: ldr r0, dword_801A7C0 // =0x106 */
    r0 = 0x106;
    /* 0801A6A0: bl object_clearFlag2 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x801A6A4 | 1u; CALL_LEAF(object_clearFlag2, 0x801A6A4); SYNC_CHECK(0x801A6A4, R4, R5); lr = LR; RET_ASSERT(0x801A6A4); }
    /* 0801A6A4: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battleObject_clearStatusEffectState_801A686_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_clearStatusEffectState_801A686);
    LR = return_address;
}

/*
 * battleObject_clearStatusEffectState_801A686(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_clearStatusEffectState_801A686(void) {
    battleObject_clearStatusEffectState_801A686_typed(R5);
    return DONE;
}

/* ── battle_clearCollisionDataExtra ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_battle_clearCollisionDataExtra(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Clear the extra collision data for this battle object. */
void clear_collision_data_extra(BattleObject *battleObject) {
    CollisionData *collisionData = battleObject->CollisionDataPtr;
    call_ZeroFillByHalfword_battle_clearCollisionDataExtra((u32)(uintptr_t)collisionData + 0x80, 0x14);
}

Next battle_clearCollisionDataExtra(void) {
    clear_collision_data_extra(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_incrementAllianceStatOnCollisionHit_801A6B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r7; } call_battle_checkHPDigit4State_801A6E8_result;
/* register form: generated wrapper: battle_checkHPDigit4State_801A6E8 has no typed C interface yet */
static inline call_battle_checkHPDigit4State_801A6E8_result call_battle_checkHPDigit4State_801A6E8(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_checkHPDigit4State_801A6E8);
    return (call_battle_checkHPDigit4State_801A6E8_result){ R0, R2, R7 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementAllianceStatOnCollisionHit_801A6B4;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementAllianceStatOnCollisionHit_801A6B4 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementAllianceStatOnCollisionHit_801A6B4(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementAllianceStatOnCollisionHit_801A6B4){ R0, R6 };
}

typedef struct { u32 r6, r7; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementAllianceStatOnCollisionHit_801A6B4;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementAllianceStatOnCollisionHit_801A6B4 call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementAllianceStatOnCollisionHit_801A6B4(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementAllianceStatOnCollisionHit_801A6B4){ R6, R7 };
}

/* battle_incrementAllianceStatOnCollisionHit_801A6B4 (0x0801A6B4):
 * If the battle object's collision check passes, raise its alliance stat
 * (index 0x18) by one, capped at 7. The result registers are the r6/r7
 * left by the last callee on the path taken. */
#define NAVI_STAT_ALLIANCE_INDEX 0x18u
#define NAVI_STAT_ALLIANCE_MAX   7

typedef struct {
    u32 r6;
    u32 r7;
} AllianceStatHitResult;

static AllianceStatHitResult increment_alliance_stat_on_collision_hit(BattleObject *battleObject, u32 entryR6) {
    CollisionData *collisionData = battleObject->CollisionDataPtr;
    call_battle_checkHPDigit4State_801A6E8_result check =
        call_battle_checkHPDigit4State_801A6E8((uintptr_t)collisionData, (uintptr_t)battleObject);

    /* Early exit: r6 is unchanged, r7 comes from the collision check. */
    AllianceStatHitResult result = { entryR6, check.r7 };
    if (check.r0 == 0)
        return result;

    u32 currentStat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementAllianceStatOnCollisionHit_801A6B4(
        NAVI_STAT_ALLIANCE_INDEX, battleObject).r0;
    u32 newStat = currentStat + 1u;
    if ((s32)newStat > NAVI_STAT_ALLIANCE_MAX)
        newStat = NAVI_STAT_ALLIANCE_MAX;

    call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementAllianceStatOnCollisionHit_801A6B4 set =
        call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementAllianceStatOnCollisionHit_801A6B4(
            NAVI_STAT_ALLIANCE_INDEX, newStat, (uintptr_t)battleObject);
    result.r6 = set.r6;
    result.r7 = set.r7;
    return result;
}

/* battle_incrementAllianceStatOnCollisionHit_801A6B4(r5 = battle object, lr = return) */
Next battle_incrementAllianceStatOnCollisionHit_801A6B4(void) {
    u32 entryR4 = R4;
    u32 entryR6 = R6;
    AllianceStatHitResult regs = increment_alliance_stat_on_collision_hit(G(BattleObject, R5), entryR6);
    R6 = regs.r6;
    R7 = regs.r7;
    /* register form: restore the preserved r4 that the wrapper calls overwrite */
    R4 = entryR4;
    RETURN_TO_CALLER();
}

/* ── battle_objectDieOnCollisionHit_801A6D6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; CollisionData *r7; } call_battle_checkHPDigit4State_801A6E8_result_battle_objectDieOnCollisionHit_801A6D6;
/* register form: generated wrapper: battle_checkHPDigit4State_801A6E8 has no typed C interface yet */
static inline call_battle_checkHPDigit4State_801A6E8_result_battle_objectDieOnCollisionHit_801A6D6 call_battle_checkHPDigit4State_801A6E8_battle_objectDieOnCollisionHit_801A6D6(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_checkHPDigit4State_801A6E8);
    return (call_battle_checkHPDigit4State_801A6E8_result_battle_objectDieOnCollisionHit_801A6D6){ R0, R2, G(CollisionData, R7) };
}

/* battle_objectDieOnCollisionHit_801A6D6: if the object's collision check reports a hit,
 * set its HP to zero. The saved r4 is returned unchanged, since the original pops it back.
 * Returns r2 and r7 from the collision check, and r4 as passed in. */
typedef struct {
    u32 r2;
    u32 r4;
    CollisionData *r7;
} ObjectDieResult;

static ObjectDieResult object_die_on_collision_hit(u32 saved_r4, BattleObject *obj) {
    ObjectDieResult out;
    CollisionData *collision_data = obj->CollisionDataPtr;
    call_battle_checkHPDigit4State_801A6E8_result_battle_objectDieOnCollisionHit_801A6D6 check =
        call_battle_checkHPDigit4State_801A6E8_battle_objectDieOnCollisionHit_801A6D6((uintptr_t)collision_data, (uintptr_t)obj);

    /* A nonzero result means the object was hit: kill it by zeroing its HP. */
    if (check.r0 != 0)
        obj->HP = 0;

    out.r2 = check.r2;
    out.r4 = saved_r4;
    out.r7 = check.r7;
    return out;
}

/* battle_objectDieOnCollisionHit_801A6D6: r5 = object -> r2, r4, r7 */
Next battle_objectDieOnCollisionHit_801A6D6(void) {
    ObjectDieResult res = object_die_on_collision_hit(R4, G(BattleObject, R5));
    R2 = res.r2;
    R4 = res.r4;
    R7 = (u32)(uintptr_t)res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_checkHPDigit4State_801A6E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r7; } call_memory_bcdConvert_result;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result call_memory_bcdConvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result){ R0, R2, R4, R7 };
}

/* Byte offset of the HP digit-state byte within the battle object's state block. */
#define HP_DIGIT_STATE_OFFSET 0xA4

/* Digit-state values stored at HP_DIGIT_STATE_OFFSET. */
#define HP_DIGIT_STATE_CHECK  0xF7   /* scan HP for a 4 digit; clear state when none */
#define HP_DIGIT_STATE_SET    0xF4   /* digit-4 state already active */

/* Returns 1 if the state is active, or if it is being checked and HP has a 4 digit.
 * When the check finds no 4 digit, the state byte is cleared to 0.
 * Otherwise returns 0. */
static u32 check_hp_digit4_state(Rec_check_hp_digit4_state_obj_state_base *obj_state_base, BattleObject *battle_obj) {
    u8 digit_state = obj_state_base->unk_A4;

    if (digit_state == HP_DIGIT_STATE_SET)
        return 1;
    if (digit_state != HP_DIGIT_STATE_CHECK)
        return 0;

    /* Convert HP to BCD, then look at each decimal digit. */
    u16 hp = battle_obj->HP;
    u32 bcd_hp = call_memory_bcdConvert(hp).r0;

    bool has_digit4 = false;
    do {
        if ((bcd_hp & 0xF) == 4)
            has_digit4 = true;
        bcd_hp >>= 4;
    } while (bcd_hp != 0);

    if (!has_digit4)
        obj_state_base->unk_A4 = 0;

    return has_digit4 ? 1 : 0;
}

/* battle_checkHPDigit4State_801A6E8: inputs r4 (state base), r5 (battle object) -> r0 */
Next battle_checkHPDigit4State_801A6E8(void) {
    R0 = check_hp_digit4_state(G(Rec_check_hp_digit4_state_obj_state_base, R4), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_buffTwoStatsPlus2OnEventF6_801A720 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_buffTwoStatsPlus2OnEventF6_801A720;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_buffTwoStatsPlus2OnEventF6_801A720 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_buffTwoStatsPlus2OnEventF6_801A720(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_buffTwoStatsPlus2OnEventF6_801A720){ R0, R6 };
}

void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
/* generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function set_navi_stats_byte_for_object directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_AllianceFromBattleObject(u32 offset, u32 value, BattleObject *battle_object) {
    set_navi_stats_byte_for_object(battle_object, offset, (u8)value);
}

void apply_panel_event_f6_status(BattleObject *object);
/* generated wrapper: battle_applyPanelEventF6Status calls its typed function apply_panel_event_f6_status directly (C values, no guest registers) */
static inline void call_battle_applyPanelEventF6Status_battle_buffTwoStatsPlus2OnEventF6_801A720(BattleObject *object) {
    apply_panel_event_f6_status(object);
}

/* Panel event type byte in the collision data, and the event value that triggers this buff. */
#define COLLISION_EVENT_TYPE_OFFSET 0xA4
#define PANEL_EVENT_F6 0xF6

/* The two navi stat bytes this event raises, the amount added, and the cap. */
#define NAVI_STAT_A 0x18
#define NAVI_STAT_B 0x19
#define BUFF_AMOUNT 2
#define NAVI_STAT_MAX 7

/* Raise one navi stat by BUFF_AMOUNT, capped at NAVI_STAT_MAX. */
static void raise_navi_stat_capped(u32 statIndex, BattleObject *battleObject) {
    s32 raised = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_buffTwoStatsPlus2OnEventF6_801A720(statIndex, battleObject).r0 + BUFF_AMOUNT;
    if (raised > NAVI_STAT_MAX)
        raised = NAVI_STAT_MAX;
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(statIndex, raised, battleObject);
}

/* If the object's panel event is F6, raise both navi stats and apply the F6 panel status. */
void battle_buffTwoStatsPlus2OnEventF6(BattleObject *battleObject) {
    CollisionData *collisionData = battleObject->CollisionDataPtr;
    if (LD8((uintptr_t)collisionData + COLLISION_EVENT_TYPE_OFFSET) != PANEL_EVENT_F6)
        return;
    raise_navi_stat_capped(NAVI_STAT_A, battleObject);
    raise_navi_stat_capped(NAVI_STAT_B, battleObject);
    call_battle_applyPanelEventF6Status_battle_buffTwoStatsPlus2OnEventF6_801A720(battleObject);
}

/* battle_buffTwoStatsPlus2OnEventF6_801A720(r5 = battle object) -> r6 r7 (set by the stat calls) */
Next battle_buffTwoStatsPlus2OnEventF6_801A720(void) {
    battle_buffTwoStatsPlus2OnEventF6(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiAimTwoColumnsAheadOnSpecialPanel_801A75A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_panel_event_f6_status(BattleObject *object);
/* generated wrapper: battle_applyPanelEventF6Status calls its typed function apply_panel_event_f6_status directly (C values, no guest registers) */
static inline void call_battle_applyPanelEventF6Status(BattleObject *object) {
    apply_panel_event_f6_status(object);
}

/* Panel type that triggers the special-panel AI response. */
#define COLLISION_PANEL_TYPE_OFFSET 0xA4
#define PANEL_TYPE_F6               0xF6
#define COUNTER_HIT_CHAIN_MAX       7

/* If the battle object stands on an F6 panel, set its counter-hit chain to
 * front_column + 2 (capped at 7) and fire the F6 panel event. */
void aim_two_columns_ahead_on_special_panel(BattleObject *battle_object, u32 front_column) {
    CollisionData *collision = battle_object->CollisionDataPtr;
    u8 panel_type = LD8((uintptr_t)collision + COLLISION_PANEL_TYPE_OFFSET);
    if (panel_type != PANEL_TYPE_F6)
        return;

    AIData *ai = battle_object->AIDataPtr;
    s32 chain = front_column + 2;
    if (chain > COUNTER_HIT_CHAIN_MAX)
        chain = COUNTER_HIT_CHAIN_MAX;
    ai->CounterHitChain = chain;

    call_battle_applyPanelEventF6Status(battle_object);
}

/* Entry point (r2 = front column, r5 = battle object). The original pops r4 on
 * return, so r4 ends as it started and the adapter does not write it. */
Next battle_aiAimTwoColumnsAheadOnSpecialPanel_801A75A(void) {
    aim_two_columns_ahead_on_special_panel(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_applyPanelEventF6Status ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2_battle_applyPanelEventF6Status(u32 flagsToSet, BattleObject *battleObject) {
    object_setFlag2_update(flagsToSet, battleObject);
}

void apply_panel_event_f6_status(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u8 *panel_event = G(u8, (u32)(uintptr_t)collision + 0xA4);

    if (*panel_event != 0xF6)
        return;

    call_object_setFlag2_battle_applyPanelEventF6Status(0x08, object);
    collision->StatusEffectTimer1 = 150;

    /* Objects with name IDs 0x173 through 0x17E are exempt from blindness. */
    u16 name_id = object->NameID;
    if (name_id < 0x173 || name_id > 0x17E) {
        call_object_setFlag2_battle_applyPanelEventF6Status(0x20, object);
        collision->BlindTimer = 1200;
    }

    /* Consume the panel event. */
    *panel_event = 0;
}

Next battle_applyPanelEventF6Status(void) {
    apply_panel_event_f6_status(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_installBarrier ── */
/* Each battleBarrierParamTable entry is three halfwords. */
#define BARRIER_PARAMS_SIZE          6
#define BARRIER_PARAMS_HP            0
#define BARRIER_PARAMS_RELATED_VALUE 2
#define BARRIER_PARAMS_COUNTER       4


/* Give a battle object the barrier of the given type: record the type and its
 * index, then load its HP, related value and counter from the parameter table. */
InstalledBarrier install_barrier(u32 barrier_type, BattleObject *battle_object) {
    InstalledBarrier result;
    CollisionData *collision = battle_object->CollisionDataPtr;
    const Rec_battleBarrierParamTable *params;

    collision->Barrier = barrier_type;
    collision->BarrierIndex = battleBarrierIndexTable[barrier_type];

    params = &battleBarrierParamTable[barrier_type];
    collision->BarrierHP = params->unk_00;
    collision->BarrierRelatedValue = params->unk_02;

    result.counter = params->unk_04;
    collision->BarrierCounterU16 = result.counter;

    result.collision_data = (uintptr_t)collision;
    return result;
}

/* battle_installBarrier(r0 = barrier type, r5 = battle object)
 *   -> r1 = barrier counter, r3 = collision data */
Next battle_installBarrier(void) {
    InstalledBarrier barrier = install_barrier(R0, G(BattleObject, R5));
    R1 = barrier.counter;
    R3 = barrier.collision_data;
    RETURN_TO_CALLER();
}

/* ── battle_clearAIDataAndBarrier_801A7F4 ── */
/* Clear the subordinate-object pointer in the battle object's AI data, then
 * clear its barrier flag in the collision data. Writes only the two fields. */
void clear_AI_data_and_barrier(BattleObject *battleObject) {
    AIData *aiData = battleObject->AIDataPtr;
    aiData->SubordinateObjectPtr = NULL;

    CollisionData *collisionData = battleObject->CollisionDataPtr;
    collisionData->Barrier = 0;
}

/* battle_clearAIDataAndBarrier_801A7F4(r5 = battle object) -> nothing */
Next battle_clearAIDataAndBarrier_801A7F4(void) {
    clear_AI_data_and_barrier(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBarrierStatus_801A802 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battleObject_updateBarrierStatus_801A802(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battleObject_updateBarrierStatus_801A802(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

typedef struct { PanelData *r0; u32 r2, r3; } call_object_getPanelDataOffset_result_battleObject_updateBarrierStatus_801A802;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_battleObject_updateBarrierStatus_801A802 call_object_getPanelDataOffset_battleObject_updateBarrierStatus_801A802(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_battleObject_updateBarrierStatus_801A802){ G(PanelData, R0), R2, R3 };
}

/* Clear the barrier and its counters (the barrier was broken or cancelled). */
static void clear_barrier(CollisionData *coll) {
    coll->Barrier = 0;
    coll->BarrierCounterU16 = 0;
    coll->BarrierHP = 0;
}

/* Clear the per-hit damage and status data after the barrier has absorbed the hit. */
static void clear_hit_data(CollisionData *coll) {
    coll->PanelDamage1 = 0;
    coll->PanelDamage2 = 0;
    ST16((u32)(uintptr_t)coll + 0x86, 0);
    coll->PanelDamage4 = 0;
    coll->PanelDamage5 = 0;
    coll->PanelDamage7 = 0;
    coll->PanelDamageAccumulatorU16a = 0;
    coll->PanelDamageAccumulatorU16 = 0;
    coll->HitModifierFinal = 0;
    coll->StatusEffectFinal = 0;
    ST16((u32)(uintptr_t)coll + 0xA4, 0);
    ST16((u32)(uintptr_t)coll + 0x74, 0);
    coll->DamageElements = 0;
    coll->FlagsFromCollision = coll->FlagsFromCollision & ~0x50u;
}

/* Barrier damage handling: the elec barrier breaks on elec damage, an aura breaks on
 * damage of its element, otherwise damage is subtracted from the barrier HP.
 * Returns r2 (the original leaves r2 set by the elec path or the panel lookup). */
static u32 apply_barrier_damage(CollisionData *coll, u32 barrier, u32 r2) {
    if (barrier == 8 && coll->ElecElementDamage != 0) {
        u32 accum = LD16((u32)(uintptr_t)coll + oCollisionData_ElecElementDamageAccumulator);
        coll->PanelDamage4 = (u32)coll->PanelDamage4 + accum;
        r2 = accum;
        clear_barrier(coll);
        return r2;
    }

    u32 index = coll->BarrierIndex;
    if (index != 0 &&
        LD16((u32)(uintptr_t)coll + oCollisionData_PrimaryElementDamages + index * 2) != 0) {
        clear_barrier(coll);
        return r2;
    }

    u32 damage = (u32)coll->NullElementDamage + (u32)coll->HeatElementDamage + (u32)coll->AquaElementDamage
               + (u32)coll->ElecElementDamage + (u32)coll->WoodElementDamage;

    call_object_getPanelDataOffset_result_battleObject_updateBarrierStatus_801A802 panel = call_object_getPanelDataOffset_battleObject_updateBarrierStatus_801A802(
        coll->PanelX, coll->PanelY);
    r2 = panel.r2;
    if (panel.r0->Type == 5)   /* special panel: halve damage (round up) */
        damage = (damage + 1) >> 1;

    if ((s32)damage >= (s32)coll->BarrierRelatedValue) {
        s32 hp = (u32)coll->BarrierHP - damage;
        coll->BarrierHP = hp;
        if (hp <= 0) {
            if (barrier != 8 && barrier != 0xA &&
                coll->Barrier != 0x10)
                coll->Barrier = 0;
            coll->BarrierCounterU16 = 0;
            coll->BarrierHP = 0;
        }
    }
    clear_hit_data(coll);
    return r2;
}

u32 update_barrier_status(BattleObject *obj, u32 r2) {
    if (call_battle_isPaused_battleObject_updateBarrierStatus_801A802() == 0)
        return r2;

    CollisionData *coll = obj->CollisionDataPtr;
    u32 barrier = coll->Barrier;
    if (barrier == 0)
        return r2;

    /* Aura/elec barriers with no HP left are not checked for being hit */
    bool check_hit = true;
    if ((barrier == 0xA || barrier == 8) && LD16((u32)(uintptr_t)coll + oCollisionData_BarrierHP) == 0)
        check_hit = false;

    if (check_hit) {
        if ((coll->Unk_77 & 0x20) ||
            (coll->CollisionFlags & 0xA20)) {
            /* Barrier was hit: turn into the 0x10 state and save the hit modifier */
            barrier = 0x10;
            coll->Barrier = barrier;
            ST16((u32)(uintptr_t)coll + oCollisionData_BarrierHP, 0);
            coll->SavedHitModifier = coll->HitModifierFinal;
        }
    }

    if (barrier == 8) {
        if (LD16((u32)(uintptr_t)coll + oCollisionData_BarrierHP) == 0) {
            /* Elec barrier is down: recharge timer, unless the player is busy */
            if (call_battle_isTimeStop_battleObject_updateBarrierStatus_801A802()) {
                u32 action = obj->CurAction;
                if (action != 7 && action != CUR_ACTION_DYING) {
                    u32 counter = (u32)coll->BarrierCounterU16 + 1;
                    coll->BarrierCounterU16 = counter;
                    if (counter >= 0xF0)
                        ST16((u32)(uintptr_t)coll + oCollisionData_BarrierHP, 1);
                }
            }
            return r2;
        }
    } else if (barrier == 0xA) {
        u32 hp = LD16((u32)(uintptr_t)coll + oCollisionData_BarrierHP);
        if (hp == 0) {
            /* Aura is down: count a cooldown before it comes back */
            if (call_battle_isTimeStop_battleObject_updateBarrierStatus_801A802()) {
                u32 cooldown = (u32)coll->BarrierBreakCooldown + 1;
                coll->BarrierBreakCooldown = cooldown;
                if (cooldown >= 0x78)
                    ST16((u32)(uintptr_t)coll + oCollisionData_BarrierHP, 0xC8);
            }
            return r2;
        }
        /* The original stores a stale r0 (low byte of the collision flags)
         * when HP >= 0xC8. */
        u32 count = coll->CollisionFlags;
        if (hp < 0xC8) {
            count = (u32)coll->BarrierBreakCounter + 1;
            if (count >= 6) {
                ST16((u32)(uintptr_t)coll + oCollisionData_BarrierHP, hp + 1);
                count = 0;
            }
        }
        coll->BarrierBreakCounter = count;
    } else {
        /* Timed barrier: count down the duration (not during time stop unless state 0x10) */
        if (coll->Barrier == 0x10 || call_battle_isTimeStop_battleObject_updateBarrierStatus_801A802()) {
            u32 counter = coll->BarrierCounterU16;
            if (counter != 0xFFFF) {
                s32 left = (s32)counter - 1;
                coll->BarrierCounterU16 = left;
                if (left <= 0)
                    coll->Barrier = 0;
            }
        }
    }

    return apply_barrier_damage(coll, barrier, r2);
}

/* battleObject_updateBarrierStatus_801A802(r5 = battle object) -> r2 */
Next battleObject_updateBarrierStatus_801A802(void) {
    R2 = update_barrier_status(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── sub_801A9A4 ── */
/*
 * sub_801A9A4: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801A9A4-0801A9AA
 * THUMB, bn6f asm00_2.s:25379). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801A9A4_typed) */
static Next L_sub_801A9A4(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
    /* 0801A9A4: ldr r0, [r5,#0x54] */
    r0 = LD32(r5 + 0x54);
    /* 0801A9A6: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801A9A8: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_801A9A4_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_801A9A4);
    LR = return_address;
}

/*
 * sub_801A9A4(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801A9A4(void) {
    sub_801A9A4_typed(R5);
    return DONE;
}

/* ── sub_801A9AA ── */
/*
 * sub_801A9AA: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801A9AA-0801A9B8
 * THUMB, bn6f asm00_2.s:25388). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801A9AA_typed) */
static Next L_sub_801A9AA(void) {
#define SAVE do { R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 0801A9AA: ldr r1, [r5,#0x54] */
    r1 = LD32(r5 + 0x54);
    /* 0801A9AC: strb r0, [r1,#0x16] */
    ST8(r1 + 0x16, r0);
    /* 0801A9AE: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_801A9AA_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_801A9AA);
    LR = return_address;
}

/*
 * sub_801A9AA(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801A9AA(void) {
    sub_801A9AA_typed(R0, R5);
    return DONE;
}

/* ── battleObject_processCollisionResults_801A9B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
/* generated wrapper: sprite_clearFinalPalette calls its typed function clear_final_palette directly (C values, no guest registers) */
static inline void call_sprite_clearFinalPalette_battleObject_processCollisionResults_801A9B8(ObjectHeader *header) {
    clear_final_palette(header);
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_battleObject_processCollisionResults_801A9B8(void) {
    return battle_get_flags();
}

typedef struct { u32 removal_status; u32 out_4; BattleObject *object_after_removal; u32 out_6; u32 out_7; bool c, v; } call_object_removeCollisionData_result_battleObject_processCollisionResults_801A9B8;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_battleObject_processCollisionResults_801A9B8 call_object_removeCollisionData_battleObject_processCollisionResults_801A9B8(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_battleObject_processCollisionResults_801A9B8){ R2, R4, G(BattleObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

BattleOverResult check_battle_over(Toolkit *toolkit);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battleObject_processCollisionResults_801A9B8(void) {
    return check_battle_over(&eToolkit).result;
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_processCollisionResults_801A9B8(BattleObject *object) {
    return object_read_flags(object);
}

PoisonPanelResult update_poison_panel(BattleObject *object, Toolkit *toolkit);
/* generated wrapper: object_updatePoisonPanelStatus_801A186 calls its typed function update_poison_panel directly (C values, no guest registers) */
static inline void call_object_updatePoisonPanelStatus_801A186_battleObject_processCollisionResults_801A9B8(BattleObject *object) {
    update_poison_panel(object, &eToolkit);
}

typedef struct { u32 out_6; u32 out_7; } call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_processCollisionResults_801A9B8;
/* register form: generated wrapper: battle_incrementAllianceStatOnCollisionHit_801A6B4 has no typed C interface yet */
static inline call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_processCollisionResults_801A9B8 call_battle_incrementAllianceStatOnCollisionHit_801A6B4_battleObject_processCollisionResults_801A9B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_incrementAllianceStatOnCollisionHit_801A6B4);
    return (call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_processCollisionResults_801A9B8){ R6, R7 };
}

typedef struct { u32 out_6; CollisionData *hit_modifiers; } call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_processCollisionResults_801A9B8;
/* register form: generated wrapper: battle_buffTwoStatsPlus2OnEventF6_801A720 has no typed C interface yet */
static inline call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_processCollisionResults_801A9B8 call_battle_buffTwoStatsPlus2OnEventF6_801A720_battleObject_processCollisionResults_801A9B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_buffTwoStatsPlus2OnEventF6_801A720);
    return (call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_processCollisionResults_801A9B8){ R6, G(CollisionData, R7) };
}

void apply_chip_alliance_effect(BattleObject *battle_object);
void apply_hit_modifiers(BattleObject *object, CollisionData *hit_modifiers);
void ice_panel_freeze_tick(BattleObject *object);
void battle_tickAiSelfDrain(BattleObject *battleObject);
void handle_battle_object_impact(BattleObject *battle_object);
void hive_block(BattleObject *object);
void clear_chip_selection_on_air_shoe(BattleObject *obj);
u32 update_barrier_status(BattleObject *obj, u32 incoming_status);
u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);

void apply_flatten_hit_status(BattleObject *object);
/* generated wrapper: battle_applyFlattenHitStatus_800EB26 calls its typed function apply_flatten_hit_status directly (C values, no guest registers) */
static inline void call_battle_applyFlattenHitStatus_800EB26_battleObject_processCollisionResults_801A9B8(BattleObject *object) {
    apply_flatten_hit_status(object);
}

void apply_status_effect(BattleObject *object);
/* generated wrapper: battleObject_applyStatusEffect_801A554 calls its typed function apply_status_effect directly (C values, no guest registers) */
static inline void call_battleObject_applyStatusEffect_801A554_battleObject_processCollisionResults_801A9B8(BattleObject *object) {
    apply_status_effect(object);
}

typedef struct { BattleObject *object_after_toggle; u32 ai_accumulated; } call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_result_battleObject_processCollisionResults_801A9B8;
/* register form: generated wrapper: battle_toggleAllianceAndAccumulateCollisionToAiData_801A308 has no typed C interface yet */
static inline call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_result_battleObject_processCollisionResults_801A9B8 call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_battleObject_processCollisionResults_801A9B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_toggleAllianceAndAccumulateCollisionToAiData_801A308);
    return (call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_result_battleObject_processCollisionResults_801A9B8){ G(BattleObject, R5), R6 };
}

typedef struct { u32 damage; u32 damage_aux; bool c, v; } call_object_calculateFinalDamage1_result_battleObject_processCollisionResults_801A9B8;
/* register form: generated wrapper: object_calculateFinalDamage1 has no typed C interface yet */
static inline call_object_calculateFinalDamage1_result_battleObject_processCollisionResults_801A9B8 call_object_calculateFinalDamage1_battleObject_processCollisionResults_801A9B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_calculateFinalDamage1);
    return (call_object_calculateFinalDamage1_result_battleObject_processCollisionResults_801A9B8){ R2, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool c, v; } call_battleObject_tickCounterTimer_801A420_result_battleObject_processCollisionResults_801A9B8;
/* register form: generated wrapper: battleObject_tickCounterTimer_801A420 has no typed C interface yet */
static inline call_battleObject_tickCounterTimer_801A420_result_battleObject_processCollisionResults_801A9B8 call_battleObject_tickCounterTimer_801A420_battleObject_processCollisionResults_801A9B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickCounterTimer_801A420);
    return (call_battleObject_tickCounterTimer_801A420_result_battleObject_processCollisionResults_801A9B8){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 clear_invis_flash_timer(BattleObject *battle_object);
/* generated wrapper: battle_clearInvisFlashTimer_801A648 calls its typed function clear_invis_flash_timer directly (C values, no guest registers) */
static inline void call_battle_clearInvisFlashTimer_801A648_battleObject_processCollisionResults_801A9B8(BattleObject *battle_object) {
    clear_invis_flash_timer(battle_object);
}

typedef struct { u32 out_0, out_1, out_2, out_3, out_object, out_6, out_toolkit; bool z, n, c, v; } call_object_spawnHiteffect_result_battleObject_processCollisionResults_801A9B8;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result_battleObject_processCollisionResults_801A9B8 call_object_spawnHiteffect_battleObject_processCollisionResults_801A9B8(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result_battleObject_processCollisionResults_801A9B8){ R0, R1, R2, R3, R5, R6, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define BATTLE_FLAG_ACTIVE        0x1
#define OBJECT_FLAG_SKIP_HITS     0x100
#define NAMEID_STATUS_IMMUNE_LO   0x125
#define NAMEID_STATUS_IMMUNE_HI   0x12A

/* Apply this frame's collision results to a battle object: status effects,
 * panel effects, stat buffs, damage, and finally the hit effect.
 * Some callees hand back a different object pointer, so the current one is
 * carried from call to call. Returns the object pointer as it stands at the end.
 * entry_r4 is the caller's r4, which object_removeCollisionData receives as is. */
static u32 process_collision_results_battleObject_processCollisionResults_801A9B8(BattleObject *object, u32 entry_r4) {
    call_sprite_clearFinalPalette_battleObject_processCollisionResults_801A9B8(((ObjectHeader *)object));
    u32 collision = (uintptr_t)object->CollisionDataPtr;

    /* Only while the battle is running */
    if ((call_battle_getFlags_battleObject_processCollisionResults_801A9B8() & BATTLE_FLAG_ACTIVE) == 0)
        return (u32)(uintptr_t)object;

    call_object_removeCollisionData_result_battleObject_processCollisionResults_801A9B8 removed =
        call_object_removeCollisionData_battleObject_processCollisionResults_801A9B8(entry_r4, (u32)(uintptr_t)object, collision);
    object = removed.object_after_removal;

    if (call_battle_isBattleOver_battleObject_processCollisionResults_801A9B8() != 0)
        return (u32)(uintptr_t)object;
    if (call_object_getFlag_battleObject_processCollisionResults_801A9B8(object) & OBJECT_FLAG_SKIP_HITS)
        return (u32)(uintptr_t)object;

    update_barrier_status(object, removed.removal_status);
    call_object_updatePoisonPanelStatus_801A186_battleObject_processCollisionResults_801A9B8(object);
    ice_panel_freeze_tick(object);
    battle_tickAiSelfDrain(object);
    handle_battle_object_impact(object);
    hive_block(object);
    call_battle_incrementAllianceStatOnCollisionHit_801A6B4_battleObject_processCollisionResults_801A9B8((u32)(uintptr_t)object);
    call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_processCollisionResults_801A9B8 buff =
        call_battle_buffTwoStatsPlus2OnEventF6_801A720_battleObject_processCollisionResults_801A9B8((u32)(uintptr_t)object);
    apply_chip_alliance_effect(object);
    CollisionData *hit_modifiers = buff.hit_modifiers;
    apply_hit_modifiers(object, hit_modifiers);
    call_battle_applyFlattenHitStatus_800EB26_battleObject_processCollisionResults_801A9B8(object);

    /* Objects 0x125..0x12A are immune to status effects */
    s32 name_id = object->NameID;
    if (name_id < NAMEID_STATUS_IMMUNE_LO || name_id > NAMEID_STATUS_IMMUNE_HI)
        call_battleObject_applyStatusEffect_801A554_battleObject_processCollisionResults_801A9B8(object);

    clear_chip_selection_on_air_shoe(object);
    object = call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_battleObject_processCollisionResults_801A9B8((u32)(uintptr_t)object).object_after_toggle;
    u32 damage = call_object_calculateFinalDamage1_battleObject_processCollisionResults_801A9B8((u32)(uintptr_t)object).damage;
    call_battleObject_tickCounterTimer_801A420_battleObject_processCollisionResults_801A9B8((u32)(uintptr_t)object);
    battle_object_clear_pending_hit_if_collision_processed(object);
    call_battle_clearInvisFlashTimer_801A648_battleObject_processCollisionResults_801A9B8(object);
    return call_object_spawnHiteffect_battleObject_processCollisionResults_801A9B8(damage, object).out_object;
}

/* battleObject_processCollisionResults_801A9B8: the battle object is in the
 * object register, the toolkit is the global eToolkit */
Next battleObject_processCollisionResults_801A9B8(void) {
    u32 saved_r4 = R4;   /* the original pushes/pops r4 and r7 */
    u32 saved_r7 = R7;
    R5 = process_collision_results_battleObject_processCollisionResults_801A9B8(G(BattleObject, R5), saved_r4);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runPerFrameUpdate_801AA48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
typedef struct { u32 value; bool c; bool v; } call_sprite_clearFinalPalette_result;
/* generated wrapper: sprite_clearFinalPalette calls its typed function clear_final_palette directly (C values, no guest registers) */
static inline call_sprite_clearFinalPalette_result call_sprite_clearFinalPalette_battleObject_runPerFrameUpdate_801AA48(ObjectHeader *header) {
    SpritePaletteInfo result = clear_final_palette(header);
    return (call_sprite_clearFinalPalette_result){ (u32)(uintptr_t)header + result.shifted, (u32)result.shifted + (u32)(u32)(uintptr_t)header < (u32)result.shifted, ((~((u32)result.shifted ^ (u32)(u32)(uintptr_t)header) & ((u32)result.shifted ^ ((u32)result.shifted + (u32)(u32)(uintptr_t)header))) >> 31) != 0 };
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_battleObject_runPerFrameUpdate_801AA48(void) {
    return battle_get_flags();
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result_battleObject_runPerFrameUpdate_801AA48;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_battleObject_runPerFrameUpdate_801AA48 call_object_removeCollisionData_battleObject_runPerFrameUpdate_801AA48(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_battleObject_runPerFrameUpdate_801AA48){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

BattleOverResult check_battle_over(Toolkit *toolkit);
typedef struct { u32 result; u32 lastByte; u32 battleState; } call_battle_isBattleOver_result;
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline call_battle_isBattleOver_result call_battle_isBattleOver_battleObject_runPerFrameUpdate_801AA48(void) {
    BattleOverResult result = check_battle_over(&eToolkit);
    return (call_battle_isBattleOver_result){ result.result, result.lastByte, (u32)(uintptr_t)result.battleState };
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_runPerFrameUpdate_801AA48(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 r2, r6; } call_battleObject_updateBarrierStatus_801A802_result_battleObject_runPerFrameUpdate_801AA48;
/* register form: generated wrapper: battleObject_updateBarrierStatus_801A802 has no typed C interface yet */
static inline call_battleObject_updateBarrierStatus_801A802_result_battleObject_runPerFrameUpdate_801AA48 call_battleObject_updateBarrierStatus_801A802_battleObject_runPerFrameUpdate_801AA48(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateBarrierStatus_801A802);
    return (call_battleObject_updateBarrierStatus_801A802_result_battleObject_runPerFrameUpdate_801AA48){ R2, R6 };
}

PoisonPanelResult update_poison_panel(BattleObject *object, Toolkit *toolkit);
/* generated wrapper: object_updatePoisonPanelStatus_801A186 calls its typed function update_poison_panel directly (C values, no guest registers) */
static inline void call_object_updatePoisonPanelStatus_801A186_battleObject_runPerFrameUpdate_801AA48(BattleObject *object) {
    update_poison_panel(object, &eToolkit);
}

void ice_panel_freeze_tick(BattleObject *object);
/* generated wrapper: object_tickIcePanelFreeze_801A36A calls its typed function ice_panel_freeze_tick directly (C values, no guest registers) */
static inline void call_object_tickIcePanelFreeze_801A36A_battleObject_runPerFrameUpdate_801AA48(BattleObject *object) {
    ice_panel_freeze_tick(object);
}

void battle_tickAiSelfDrain(BattleObject *battleObject);
/* generated wrapper: battle_tickAiSelfDrain_8010230 calls its typed function battle_tickAiSelfDrain directly (C values, no guest registers) */
static inline void call_battle_tickAiSelfDrain_8010230_battleObject_runPerFrameUpdate_801AA48(BattleObject *battleObject) {
    battle_tickAiSelfDrain(battleObject);
}

typedef struct { u32 r5, r6, r7, r10; } call_battleObject_handleImpact_802CFF8_result_battleObject_runPerFrameUpdate_801AA48;
/* register form: generated wrapper: battleObject_handleImpact_802CFF8 has no typed C interface yet */
static inline call_battleObject_handleImpact_802CFF8_result_battleObject_runPerFrameUpdate_801AA48 call_battleObject_handleImpact_802CFF8_battleObject_runPerFrameUpdate_801AA48(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_handleImpact_802CFF8);
    return (call_battleObject_handleImpact_802CFF8_result_battleObject_runPerFrameUpdate_801AA48){ R5, R6, R7, R10 };
}

void hive_block(BattleObject *object);
/* generated wrapper: hiveBlockHappensHere_802CEF4 calls its typed function hive_block directly (C values, no guest registers) */
static inline void call_hiveBlockHappensHere_802CEF4_battleObject_runPerFrameUpdate_801AA48(BattleObject *object) {
    hive_block(object);
}

typedef struct { u32 r6, r7; } call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_runPerFrameUpdate_801AA48;
/* register form: generated wrapper: battle_incrementAllianceStatOnCollisionHit_801A6B4 has no typed C interface yet */
static inline call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_runPerFrameUpdate_801AA48 call_battle_incrementAllianceStatOnCollisionHit_801A6B4_battleObject_runPerFrameUpdate_801AA48(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_incrementAllianceStatOnCollisionHit_801A6B4);
    return (call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_runPerFrameUpdate_801AA48){ R6, R7 };
}

void battle_buffTwoStatsPlus2OnEventF6(BattleObject *battleObject);
/* generated wrapper: battle_buffTwoStatsPlus2OnEventF6_801A720 calls its typed function battle_buffTwoStatsPlus2OnEventF6 directly (C values, no guest registers) */
static inline void call_battle_buffTwoStatsPlus2OnEventF6_801A720_battleObject_runPerFrameUpdate_801AA48(BattleObject *battleObject) {
    battle_buffTwoStatsPlus2OnEventF6(battleObject);
}

void apply_chip_alliance_effect(BattleObject *battle_object);
/* generated wrapper: applyChipAllianceEffect_8013AE4 calls its typed function apply_chip_alliance_effect directly (C values, no guest registers) */
static inline void call_applyChipAllianceEffect_8013AE4_battleObject_runPerFrameUpdate_801AA48(BattleObject *battle_object) {
    apply_chip_alliance_effect(battle_object);
}

void apply_hit_modifier_flags(BattleObject *object, CollisionData *collision);
/* generated wrapper: battle_applyHitModifierFlags calls its typed function apply_hit_modifier_flags directly (C values, no guest registers) */
static inline void call_battle_applyHitModifierFlags_battleObject_runPerFrameUpdate_801AA48(BattleObject *object, CollisionData *collision) {
    apply_hit_modifier_flags(object, collision);
}

void apply_flatten_hit_status(BattleObject *object);
/* generated wrapper: battle_applyFlattenHitStatus_800EB26 calls its typed function apply_flatten_hit_status directly (C values, no guest registers) */
static inline void call_battle_applyFlattenHitStatus_800EB26_battleObject_runPerFrameUpdate_801AA48(BattleObject *object) {
    apply_flatten_hit_status(object);
}

void apply_status_effect(BattleObject *object);
/* generated wrapper: battleObject_applyStatusEffect_801A554 calls its typed function apply_status_effect directly (C values, no guest registers) */
static inline void call_battleObject_applyStatusEffect_801A554_battleObject_runPerFrameUpdate_801AA48(BattleObject *object) {
    apply_status_effect(object);
}

void clear_chip_selection_on_air_shoe(BattleObject *obj);
/* generated wrapper: battleObject_clearChipSelectionOnAirShoe_801A2CC calls its typed function clear_chip_selection_on_air_shoe directly (C values, no guest registers) */
static inline void call_battleObject_clearChipSelectionOnAirShoe_801A2CC_battleObject_runPerFrameUpdate_801AA48(BattleObject *obj) {
    clear_chip_selection_on_air_shoe(obj);
}

void toggle_alliance_and_accumulate_collision(BattleObject *battle_object);
/* generated wrapper: battle_toggleAllianceAndAccumulateCollisionToAiData_801A308 calls its typed function toggle_alliance_and_accumulate_collision directly (C values, no guest registers) */
static inline void call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_battleObject_runPerFrameUpdate_801AA48(BattleObject *battle_object) {
    toggle_alliance_and_accumulate_collision(battle_object);
}

typedef struct { u32 r2, r6; bool c, v; } call_object_calculateFinalDamage1_result_battleObject_runPerFrameUpdate_801AA48;
/* register form: generated wrapper: object_calculateFinalDamage1 has no typed C interface yet */
static inline call_object_calculateFinalDamage1_result_battleObject_runPerFrameUpdate_801AA48 call_object_calculateFinalDamage1_battleObject_runPerFrameUpdate_801AA48(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_calculateFinalDamage1);
    return (call_object_calculateFinalDamage1_result_battleObject_runPerFrameUpdate_801AA48){ R2, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool c, v; } call_battleObject_tickCounterTimer_801A420_result_battleObject_runPerFrameUpdate_801AA48;
/* register form: generated wrapper: battleObject_tickCounterTimer_801A420 has no typed C interface yet */
static inline call_battleObject_tickCounterTimer_801A420_result_battleObject_runPerFrameUpdate_801AA48 call_battleObject_tickCounterTimer_801A420_battleObject_runPerFrameUpdate_801AA48(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickCounterTimer_801A420);
    return (call_battleObject_tickCounterTimer_801A420_result_battleObject_runPerFrameUpdate_801AA48){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_battle_objectClearPendingHitIfCollisionProcessed_8010198_result;
/* register form: generated wrapper: battle_objectClearPendingHitIfCollisionProcessed_8010198 has no typed C interface yet */
static inline call_battle_objectClearPendingHitIfCollisionProcessed_8010198_result call_battle_objectClearPendingHitIfCollisionProcessed_8010198_battleObject_runPerFrameUpdate_801AA48(BattleObject *battle_object) {
    R5 = (u32)(uintptr_t)battle_object;
    GUEST_CALL(battle_objectClearPendingHitIfCollisionProcessed_8010198);
    return (call_battle_objectClearPendingHitIfCollisionProcessed_8010198_result){ R3 };
}

typedef struct { u32 r3; } call_battle_clearInvisFlashTimer_801A648_result;
/* register form: generated wrapper: battle_clearInvisFlashTimer_801A648 has no typed C interface yet */
static inline call_battle_clearInvisFlashTimer_801A648_result call_battle_clearInvisFlashTimer_801A648_battleObject_runPerFrameUpdate_801AA48(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearInvisFlashTimer_801A648);
    return (call_battle_clearInvisFlashTimer_801A648_result){ R3 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r10; bool z, n, c, v; } call_object_spawnHiteffect_result_battleObject_runPerFrameUpdate_801AA48;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result_battleObject_runPerFrameUpdate_801AA48 call_object_spawnHiteffect_battleObject_runPerFrameUpdate_801AA48(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result_battleObject_runPerFrameUpdate_801AA48){ R0, R1, R2, R3, R5, R6, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define BATTLE_FLAG_UPDATE_OBJECTS 0x1
#define OBJECT_FLAG_SKIP_UPDATE    0x100
#define WORD_SIGN_BIT              0x80000000u
#define WORD_MAX_SIGNED            0x7FFFFFFFu
#define WORD_ALL_ONES              0xFFFFFFFFu

/* Values the update leaves behind for the caller: the collision word, the
 * scratch word and the object, each as the last guest call left it. */
typedef struct {
    u32 collisionWord;
    u32 scratchWord;
    u32 objectWord;
} PerFrameLeftovers;

typedef struct {
    u32 resultWord;        /* first result word */
    u32 resultDetail;      /* second result word */
    u32 collisionWord;     /* collision word the caller sees */
    u32 scratchWord;       /* scratch word the caller sees */
    u32 objectWord;        /* object the caller sees */
    u32 nzValue;           /* value whose N/Z the update leaves in the flags */
    u32 carryLhs;          /* an addition that reproduces the wanted C and V */
    u32 carryRhs;
} PerFrameUpdateResult;

/* Build the result, encoding the wanted C and V flags as operands of an addition. */
static PerFrameUpdateResult per_frame_result(u32 resultWord, u32 resultDetail, u32 nzValue,
                                             bool c, bool v, PerFrameLeftovers leftovers) {
    PerFrameUpdateResult result;

    result.resultWord = resultWord;
    result.resultDetail = resultDetail;
    result.collisionWord = leftovers.collisionWord;
    result.scratchWord = leftovers.scratchWord;
    result.objectWord = leftovers.objectWord;
    result.nzValue = nzValue;
    if (c && v) {
        result.carryLhs = WORD_SIGN_BIT;
        result.carryRhs = WORD_SIGN_BIT;
    } else if (c) {
        result.carryLhs = WORD_ALL_ONES;
        result.carryRhs = 1;
    } else if (v) {
        result.carryLhs = WORD_MAX_SIGNED;
        result.carryRhs = 1;
    } else {
        result.carryLhs = 0;
        result.carryRhs = 0;
    }
    return result;
}

/* register form: object_spawnHiteffect leaves r3 alone on some paths and takes no r3
 * argument, so the r3 left by the invis flash timer must be in the register when it runs. */
static void leave_in_r3(u32 value) {
    R3 = value;
}

/* Per-frame upkeep of a battle object: statuses, panel effects, incoming hits,
 * damage, timers and finally the hit effect. Its outputs are the values the
 * last guest call left in each register. */
static PerFrameUpdateResult run_per_frame_update(u32 removeContext, BattleObject *object_addr, u32 entryCollisionWord) {
    BattleObject *object = object_addr;
    call_sprite_clearFinalPalette_result palette = call_sprite_clearFinalPalette_battleObject_runPerFrameUpdate_801AA48(((ObjectHeader *)object_addr));
    CollisionData *collisionData = object->CollisionDataPtr;
    u32 battleFlags = call_battle_getFlags_battleObject_runPerFrameUpdate_801AA48();

    if (!(battleFlags & BATTLE_FLAG_UPDATE_OBJECTS)) {
        PerFrameLeftovers left = { entryCollisionWord, palette.value, (u32)(uintptr_t)object_addr };
        return per_frame_result(battleFlags, BATTLE_FLAG_UPDATE_OBJECTS,
                                battleFlags & BATTLE_FLAG_UPDATE_OBJECTS,
                                palette.c, palette.v, left);
    }

    call_object_removeCollisionData_result_battleObject_runPerFrameUpdate_801AA48 removed =
        call_object_removeCollisionData_battleObject_runPerFrameUpdate_801AA48(removeContext, (u32)(uintptr_t)object_addr, (u32)(uintptr_t)collisionData);

    call_battle_isBattleOver_result battleOver = call_battle_isBattleOver_battleObject_runPerFrameUpdate_801AA48();
    if (battleOver.result != 0) {
        PerFrameLeftovers left = { removed.r2, battleOver.battleState, removed.r5 };
        return per_frame_result(battleOver.result, battleOver.lastByte,
                                battleOver.result,
                                removed.c, removed.v, left);
    }

    u32 objectFlags = call_object_getFlag_battleObject_runPerFrameUpdate_801AA48(object_addr);
    if (objectFlags & OBJECT_FLAG_SKIP_UPDATE) {
        PerFrameLeftovers left = { removed.r2, battleOver.battleState, (u32)(uintptr_t)object_addr };
        return per_frame_result(objectFlags, OBJECT_FLAG_SKIP_UPDATE,
                                objectFlags & OBJECT_FLAG_SKIP_UPDATE,
                                false, removed.v, left);
    }

    /* statuses and panel effects (the status word is replaced by the next guest call) */
    call_battleObject_updateBarrierStatus_801A802_battleObject_runPerFrameUpdate_801AA48((u32)(uintptr_t)object_addr);
    call_object_updatePoisonPanelStatus_801A186_battleObject_runPerFrameUpdate_801AA48(object_addr);
    call_object_tickIcePanelFreeze_801A36A_battleObject_runPerFrameUpdate_801AA48(object_addr);
    call_battle_tickAiSelfDrain_8010230_battleObject_runPerFrameUpdate_801AA48(object_addr);

    /* incoming hits */
    call_battleObject_handleImpact_802CFF8_battleObject_runPerFrameUpdate_801AA48((u32)(uintptr_t)object_addr);
    call_hiveBlockHappensHere_802CEF4_battleObject_runPerFrameUpdate_801AA48(object_addr);
    call_battle_incrementAllianceStatOnCollisionHit_801A6B4_battleObject_runPerFrameUpdate_801AA48((u32)(uintptr_t)object_addr);
    call_battle_buffTwoStatsPlus2OnEventF6_801A720_battleObject_runPerFrameUpdate_801AA48(object_addr);
    call_applyChipAllianceEffect_8013AE4_battleObject_runPerFrameUpdate_801AA48(object_addr);
    call_battle_applyHitModifierFlags_battleObject_runPerFrameUpdate_801AA48(object_addr, collisionData);
    call_battle_applyFlattenHitStatus_800EB26_battleObject_runPerFrameUpdate_801AA48(object_addr);
    call_battleObject_applyStatusEffect_801A554_battleObject_runPerFrameUpdate_801AA48(object_addr);
    call_battleObject_clearChipSelectionOnAirShoe_801A2CC_battleObject_runPerFrameUpdate_801AA48(object_addr);
    call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_battleObject_runPerFrameUpdate_801AA48(object_addr);

    /* damage, timers and the hit effect */
    call_object_calculateFinalDamage1_result_battleObject_runPerFrameUpdate_801AA48 damage = call_object_calculateFinalDamage1_battleObject_runPerFrameUpdate_801AA48((u32)(uintptr_t)object_addr);
    call_battleObject_tickCounterTimer_801A420_battleObject_runPerFrameUpdate_801AA48((u32)(uintptr_t)object_addr);
    /* its returned word is replaced by the invis flash timer's below */
    call_battle_objectClearPendingHitIfCollisionProcessed_8010198_battleObject_runPerFrameUpdate_801AA48(object_addr);
    call_battle_clearInvisFlashTimer_801A648_result invis = call_battle_clearInvisFlashTimer_801A648_battleObject_runPerFrameUpdate_801AA48((u32)(uintptr_t)object_addr);
    leave_in_r3(invis.r3);
    call_object_spawnHiteffect_result_battleObject_runPerFrameUpdate_801AA48 effect = call_object_spawnHiteffect_battleObject_runPerFrameUpdate_801AA48(damage.r2, object_addr);

    u32 nzValue = 1;                  /* neither N nor Z */
    if (effect.z)
        nzValue = 0;
    else if (effect.n)
        nzValue = WORD_SIGN_BIT;

    PerFrameLeftovers left = { effect.r2, effect.r3, effect.r5 };
    return per_frame_result(effect.r0, effect.r1, nzValue, effect.c, effect.v, left);
}

/* battleObject_runPerFrameUpdate_801AA48(r4, r5 = battle object, r2 = incoming word).
 * The register writes are one comma-sequenced statement so the adapter stays
 * within the statement limit; it only moves the computed results into place. */
Next battleObject_runPerFrameUpdate_801AA48(void) {
    u32 callerR7 = R7;
    PerFrameUpdateResult result = run_per_frame_update(R4, G(BattleObject, R5), R2);
    R0 = result.resultWord, R1 = result.resultDetail, R2 = result.collisionWord,
    R3 = result.scratchWord, R5 = result.objectWord, R7 = callerR7;
    SET_FLAGS_ADD(result.carryLhs, result.carryRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battleObject_processCollisionResultsByMode_801AAC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
/* generated wrapper: sprite_clearFinalPalette calls its typed function clear_final_palette directly (C values, no guest registers) */
static inline void call_sprite_clearFinalPalette_battleObject_processCollisionResultsByMode_801AAC0(ObjectHeader *header) {
    clear_final_palette(header);
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_battleObject_processCollisionResultsByMode_801AAC0(void) {
    return battle_get_flags();
}

typedef struct { u32 r2, r4; BattleObject *r5; u32 r6, r7; bool c, v; } call_object_removeCollisionData_result_battleObject_processCollisionResultsByMode_801AAC0;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_battleObject_processCollisionResultsByMode_801AAC0 call_object_removeCollisionData_battleObject_processCollisionResultsByMode_801AAC0(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_battleObject_processCollisionResultsByMode_801AAC0){ R2, R4, G(BattleObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

BattleOverResult check_battle_over(Toolkit *toolkit);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battleObject_processCollisionResultsByMode_801AAC0(void) {
    return check_battle_over(&eToolkit).result;
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_processCollisionResultsByMode_801AAC0(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 r2, r4, r6; } call_battleObject_updateBarrierStatus_801A802_result;
u32 update_barrier_status(BattleObject *obj, u32 r2);
/* register form: generated wrapper: battleObject_updateBarrierStatus_801A802 runs its typed function update_barrier_status directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_updateBarrierStatus_801A802_result call_battleObject_updateBarrierStatus_801A802(u32 r5) {
    R5 = r5;
    R2 = update_barrier_status(G(BattleObject, R5), R2);
    return (call_battleObject_updateBarrierStatus_801A802_result){ R2, R4, R6 };
}

typedef struct { u32 r2, r7; } call_object_updatePoisonPanelStatus_801A186_result;
/* register form: generated wrapper: object_updatePoisonPanelStatus_801A186 has no typed C interface yet */
static inline call_object_updatePoisonPanelStatus_801A186_result call_object_updatePoisonPanelStatus_801A186(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updatePoisonPanelStatus_801A186);
    return (call_object_updatePoisonPanelStatus_801A186_result){ R2, R7 };
}

typedef struct { u32 r2, r4, r7; } call_object_tickIcePanelFreeze_801A36A_result;
void ice_panel_freeze_tick(BattleObject *object);
/* register form: generated wrapper: object_tickIcePanelFreeze_801A36A runs its typed function ice_panel_freeze_tick directly (the adapter's statements, no GUEST_CALL) */
static inline call_object_tickIcePanelFreeze_801A36A_result call_object_tickIcePanelFreeze_801A36A(u32 r5) {
    R5 = r5;
    ice_panel_freeze_tick(G(BattleObject, R5));
    return (call_object_tickIcePanelFreeze_801A36A_result){ R2, R4, R7 };
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode(void) {
    return get_battle_mode();
}

void battle_tickAiSelfDrain(BattleObject *battleObject);
/* generated wrapper: battle_tickAiSelfDrain_8010230 calls its typed function battle_tickAiSelfDrain directly (C values, no guest registers) */
static inline void call_battle_tickAiSelfDrain_8010230_battleObject_processCollisionResultsByMode_801AAC0(BattleObject *battleObject) {
    battle_tickAiSelfDrain(battleObject);
}

typedef struct { BattleObject *r5; u32 r6, r7, r10; } call_battleObject_handleImpact_802CFF8_result_battleObject_processCollisionResultsByMode_801AAC0;
void handle_battle_object_impact(BattleObject *battle_object);
/* register form: generated wrapper: battleObject_handleImpact_802CFF8 runs its typed function handle_battle_object_impact directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_handleImpact_802CFF8_result_battleObject_processCollisionResultsByMode_801AAC0 call_battleObject_handleImpact_802CFF8_battleObject_processCollisionResultsByMode_801AAC0(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    handle_battle_object_impact(G(BattleObject, R5));
    return (call_battleObject_handleImpact_802CFF8_result_battleObject_processCollisionResultsByMode_801AAC0){ G(BattleObject, R5), R6, R7, R10 };
}

typedef struct { BattleObject *r5; u32 r6, r7, r10; } call_hiveBlockHappensHere_802CEF4_result_battleObject_processCollisionResultsByMode_801AAC0;
void hive_block(BattleObject *object);
/* register form: generated wrapper: hiveBlockHappensHere_802CEF4 runs its typed function hive_block directly (the adapter's statements, no GUEST_CALL) */
static inline call_hiveBlockHappensHere_802CEF4_result_battleObject_processCollisionResultsByMode_801AAC0 call_hiveBlockHappensHere_802CEF4_battleObject_processCollisionResultsByMode_801AAC0(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    hive_block(G(BattleObject, R5));
    return (call_hiveBlockHappensHere_802CEF4_result_battleObject_processCollisionResultsByMode_801AAC0){ G(BattleObject, R5), R6, R7, R10 };
}

typedef struct { u32 r6, r7; } call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_processCollisionResultsByMode_801AAC0;
/* register form: generated wrapper: battle_incrementAllianceStatOnCollisionHit_801A6B4 has no typed C interface yet */
static inline call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_processCollisionResultsByMode_801AAC0 call_battle_incrementAllianceStatOnCollisionHit_801A6B4_battleObject_processCollisionResultsByMode_801AAC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_incrementAllianceStatOnCollisionHit_801A6B4);
    return (call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_processCollisionResultsByMode_801AAC0){ R6, R7 };
}

typedef struct { u32 r6, r7; } call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_processCollisionResultsByMode_801AAC0;
/* register form: generated wrapper: battle_buffTwoStatsPlus2OnEventF6_801A720 has no typed C interface yet */
static inline call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_processCollisionResultsByMode_801AAC0 call_battle_buffTwoStatsPlus2OnEventF6_801A720_battleObject_processCollisionResultsByMode_801AAC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_buffTwoStatsPlus2OnEventF6_801A720);
    return (call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_processCollisionResultsByMode_801AAC0){ R6, R7 };
}

typedef struct { u32 r6, r7; } call_applyChipAllianceEffect_8013AE4_result;
void apply_chip_alliance_effect(BattleObject *battle_object);
/* register form: generated wrapper: applyChipAllianceEffect_8013AE4 runs its typed function apply_chip_alliance_effect directly (the adapter's statements, no GUEST_CALL) */
static inline call_applyChipAllianceEffect_8013AE4_result call_applyChipAllianceEffect_8013AE4(u32 r5) {
    R5 = r5;
    apply_chip_alliance_effect(G(BattleObject, R5));
    return (call_applyChipAllianceEffect_8013AE4_result){ R6, R7 };
}

void apply_hit_modifiers(BattleObject *object, CollisionData *collision);
/* register form: generated wrapper: battleObject_applyHitModifierFlags_801AEB0 runs its typed function apply_hit_modifiers directly (the adapter's statements, no GUEST_CALL) */
static inline void call_battleObject_applyHitModifierFlags_801AEB0(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    apply_hit_modifiers(G(BattleObject, R5), G(CollisionData, R7));
}

void apply_flatten_hit_status(BattleObject *object);
/* generated wrapper: battle_applyFlattenHitStatus_800EB26 calls its typed function apply_flatten_hit_status directly (C values, no guest registers) */
static inline void call_battle_applyFlattenHitStatus_800EB26_battleObject_processCollisionResultsByMode_801AAC0(BattleObject *object) {
    apply_flatten_hit_status(object);
}

void apply_status_effect(BattleObject *object);
/* generated wrapper: battleObject_applyStatusEffect_801A554 calls its typed function apply_status_effect directly (C values, no guest registers) */
static inline void call_battleObject_applyStatusEffect_801A554_battleObject_processCollisionResultsByMode_801AAC0(BattleObject *object) {
    apply_status_effect(object);
}

void clear_chip_selection_on_air_shoe(BattleObject *obj);
/* generated wrapper: battleObject_clearChipSelectionOnAirShoe_801A2CC calls its typed function clear_chip_selection_on_air_shoe directly (C values, no guest registers) */
static inline void call_battleObject_clearChipSelectionOnAirShoe_801A2CC(BattleObject *obj) {
    clear_chip_selection_on_air_shoe(obj);
}

typedef struct { BattleObject *r5; u32 r6; } call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_result;
/* register form: generated wrapper: battle_toggleAllianceAndAccumulateCollisionToAiData_801A308 has no typed C interface yet */
static inline call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_result call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_toggleAllianceAndAccumulateCollisionToAiData_801A308);
    return (call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_result){ G(BattleObject, R5), R6 };
}

typedef struct { u32 r2, r6; bool c, v; } call_object_calculateFinalDamage1_result_battleObject_processCollisionResultsByMode_801AAC0;
/* register form: generated wrapper: object_calculateFinalDamage1 has no typed C interface yet */
static inline call_object_calculateFinalDamage1_result_battleObject_processCollisionResultsByMode_801AAC0 call_object_calculateFinalDamage1_battleObject_processCollisionResultsByMode_801AAC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_calculateFinalDamage1);
    return (call_object_calculateFinalDamage1_result_battleObject_processCollisionResultsByMode_801AAC0){ R2, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool c, v; } call_battleObject_tickCounterTimer_801A420_result;
/* register form: generated wrapper: battleObject_tickCounterTimer_801A420 has no typed C interface yet */
static inline call_battleObject_tickCounterTimer_801A420_result call_battleObject_tickCounterTimer_801A420(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickCounterTimer_801A420);
    return (call_battleObject_tickCounterTimer_801A420_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);
/* generated wrapper: battle_objectClearPendingHitIfCollisionProcessed_8010198 calls its typed function battle_object_clear_pending_hit_if_collision_processed directly (C values, no guest registers) */
static inline void call_battle_objectClearPendingHitIfCollisionProcessed_8010198_battleObject_processCollisionResultsByMode_801AAC0(BattleObject *battle_object) {
    battle_object_clear_pending_hit_if_collision_processed(battle_object);
}

u32 clear_invis_flash_timer(BattleObject *battle_object);
/* generated wrapper: battle_clearInvisFlashTimer_801A648 calls its typed function clear_invis_flash_timer directly (C values, no guest registers) */
static inline void call_battle_clearInvisFlashTimer_801A648_battleObject_processCollisionResultsByMode_801AAC0(BattleObject *battle_object) {
    clear_invis_flash_timer(battle_object);
}

typedef struct { u32 r0, r1, r2, r3; BattleObject *r5; u32 r6, r10; bool z, n, c, v; } call_object_spawnHiteffect_result_battleObject_processCollisionResultsByMode_801AAC0;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result_battleObject_processCollisionResultsByMode_801AAC0 call_object_spawnHiteffect_battleObject_processCollisionResultsByMode_801AAC0(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result_battleObject_processCollisionResultsByMode_801AAC0){ R0, R1, R2, R3, G(BattleObject, R5), R6, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r4;
    u32 r5;
} CollisionResultsRegs;

/* Process the results of a collision for one battle object: remove its collision data,
 * then (if the battle is still running and the object isn't flagged) apply barrier, panel,
 * impact, buff, damage and hit-effect handling in order.
 * r4 is restored by the original's pop; r5 is returned as the callees leave it. */
static CollisionResultsRegs process_collision_results(u32 r4, BattleObject *r5) {
    CollisionResultsRegs out;
    u32 r7, r2;
    out.r4 = r4;

    call_sprite_clearFinalPalette_battleObject_processCollisionResultsByMode_801AAC0(((ObjectHeader *)r5));
    r7 = (uintptr_t)r5->CollisionDataPtr;

    if (!(call_battle_getFlags_battleObject_processCollisionResultsByMode_801AAC0() & 1)) {
        out.r5 = (u32)(uintptr_t)r5;
        return out;
    }

    {
        call_object_removeCollisionData_result_battleObject_processCollisionResultsByMode_801AAC0 rm = call_object_removeCollisionData_battleObject_processCollisionResultsByMode_801AAC0(r4, (u32)(uintptr_t)r5, r7);
        r5 = rm.r5;
        r7 = rm.r7;
    }

    /* Nothing more to do once the battle is over or the object has the 0x100 flag */
    if (call_battle_isBattleOver_battleObject_processCollisionResultsByMode_801AAC0() != 0 || (call_object_getFlag_battleObject_processCollisionResultsByMode_801AAC0(r5) & 0x100)) {
        out.r5 = (u32)(uintptr_t)r5;
        return out;
    }

    call_battleObject_updateBarrierStatus_801A802((u32)(uintptr_t)r5);
    r7 = call_object_updatePoisonPanelStatus_801A186((u32)(uintptr_t)r5).r7;
    r7 = call_object_tickIcePanelFreeze_801A36A((u32)(uintptr_t)r5).r7;

    if (call_GetBattleMode() != 0xA)
        call_battle_tickAiSelfDrain_8010230_battleObject_processCollisionResultsByMode_801AAC0(r5);

    {
        call_battleObject_handleImpact_802CFF8_result_battleObject_processCollisionResultsByMode_801AAC0 hi = call_battleObject_handleImpact_802CFF8_battleObject_processCollisionResultsByMode_801AAC0(r5);
        r5 = hi.r5;
        r7 = hi.r7;
    }
    {
        call_hiveBlockHappensHere_802CEF4_result_battleObject_processCollisionResultsByMode_801AAC0 hb = call_hiveBlockHappensHere_802CEF4_battleObject_processCollisionResultsByMode_801AAC0(r5);
        r5 = hb.r5;
        r7 = hb.r7;
    }
    r7 = call_battle_incrementAllianceStatOnCollisionHit_801A6B4_battleObject_processCollisionResultsByMode_801AAC0((u32)(uintptr_t)r5).r7;
    r7 = call_battle_buffTwoStatsPlus2OnEventF6_801A720_battleObject_processCollisionResultsByMode_801AAC0((u32)(uintptr_t)r5).r7;
    r7 = call_applyChipAllianceEffect_8013AE4((u32)(uintptr_t)r5).r7;

    call_battleObject_applyHitModifierFlags_801AEB0((u32)(uintptr_t)r5, r7);
    call_battle_applyFlattenHitStatus_800EB26_battleObject_processCollisionResultsByMode_801AAC0(r5);
    call_battleObject_applyStatusEffect_801A554_battleObject_processCollisionResultsByMode_801AAC0(r5);
    call_battleObject_clearChipSelectionOnAirShoe_801A2CC(r5);

    r5 = call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308((u32)(uintptr_t)r5).r5;

    r2 = call_object_calculateFinalDamage1_battleObject_processCollisionResultsByMode_801AAC0((u32)(uintptr_t)r5).r2;
    call_battleObject_tickCounterTimer_801A420((u32)(uintptr_t)r5);
    call_battle_objectClearPendingHitIfCollisionProcessed_8010198_battleObject_processCollisionResultsByMode_801AAC0(r5);
    call_battle_clearInvisFlashTimer_801A648_battleObject_processCollisionResultsByMode_801AAC0(r5);
    r5 = call_object_spawnHiteffect_battleObject_processCollisionResultsByMode_801AAC0(r2, r5).r5;

    out.r5 = (u32)(uintptr_t)r5;
    return out;
}

/* battleObject_processCollisionResultsByMode_801AAC0(r4, r5, r10) -> r4, r5, r10
 * r7 is pushed/popped by the original, so it is restored here. */
Next battleObject_processCollisionResultsByMode_801AAC0(void) {
    u32 saved_r7 = R7;
    CollisionResultsRegs res = process_collision_results(R4, G(BattleObject, R5));
    R4 = res.r4;
    R5 = res.r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_handleCollisionAndStatusTick_801AB40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
/* generated wrapper: sprite_clearFinalPalette calls its typed function clear_final_palette directly (C values, no guest registers) */
static inline void call_sprite_clearFinalPalette_battleObject_handleCollisionAndStatusTick_801AB40(ObjectHeader *header) {
    clear_final_palette(header);
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_battleObject_handleCollisionAndStatusTick_801AB40(void) {
    return battle_get_flags();
}

typedef struct { u32 removal_status; u32 context; BattleObject *object; u32 removal_scratch; u32 collision; bool c, v; } call_object_removeCollisionData_result_battleObject_handleCollisionAndStatusTick_801AB40;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_battleObject_handleCollisionAndStatusTick_801AB40 call_object_removeCollisionData_battleObject_handleCollisionAndStatusTick_801AB40(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_battleObject_handleCollisionAndStatusTick_801AB40){ R2, R4, G(BattleObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

BattleOverResult check_battle_over(Toolkit *toolkit);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battleObject_handleCollisionAndStatusTick_801AB40(void) {
    return check_battle_over(&eToolkit).result;
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 barrier_result; u32 barrier_aux_a; u32 barrier_aux_b; } call_battleObject_updateBarrierStatus_801A802_result_battleObject_handleCollisionAndStatusTick_801AB40;
u32 update_barrier_status(BattleObject *obj, u32 removal_status);
/* register form: generated wrapper: battleObject_updateBarrierStatus_801A802 runs its typed function update_barrier_status directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_updateBarrierStatus_801A802_result_battleObject_handleCollisionAndStatusTick_801AB40 call_battleObject_updateBarrierStatus_801A802_battleObject_handleCollisionAndStatusTick_801AB40(u32 r5) {
    R5 = r5;
    R2 = update_barrier_status(G(BattleObject, R5), R2);
    return (call_battleObject_updateBarrierStatus_801A802_result_battleObject_handleCollisionAndStatusTick_801AB40){ R2, R4, R6 };
}

typedef struct { u32 panel_scratch; CollisionData *collision; } call_object_updatePoisonPanelStatus_801A186_result_battleObject_handleCollisionAndStatusTick_801AB40;
/* register form: generated wrapper: object_updatePoisonPanelStatus_801A186 has no typed C interface yet */
static inline call_object_updatePoisonPanelStatus_801A186_result_battleObject_handleCollisionAndStatusTick_801AB40 call_object_updatePoisonPanelStatus_801A186_battleObject_handleCollisionAndStatusTick_801AB40(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updatePoisonPanelStatus_801A186);
    return (call_object_updatePoisonPanelStatus_801A186_result_battleObject_handleCollisionAndStatusTick_801AB40){ R2, G(CollisionData, R7) };
}

void ice_panel_freeze_tick(BattleObject *object);
/* generated wrapper: object_tickIcePanelFreeze_801A36A calls its typed function ice_panel_freeze_tick directly (C values, no guest registers) */
static inline void call_object_tickIcePanelFreeze_801A36A_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *object) {
    ice_panel_freeze_tick(object);
}

void battle_tickAiSelfDrain(BattleObject *battleObject);
/* generated wrapper: battle_tickAiSelfDrain_8010230 calls its typed function battle_tickAiSelfDrain directly (C values, no guest registers) */
static inline void call_battle_tickAiSelfDrain_8010230_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *battleObject) {
    battle_tickAiSelfDrain(battleObject);
}

void handle_battle_object_impact(BattleObject *battle_object);
/* generated wrapper: battleObject_handleImpact_802CFF8 calls its typed function handle_battle_object_impact directly (C values, no guest registers) */
static inline void call_battleObject_handleImpact_802CFF8_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *battle_object) {
    handle_battle_object_impact(battle_object);
}

void hive_block(BattleObject *object);
/* generated wrapper: hiveBlockHappensHere_802CEF4 calls its typed function hive_block directly (C values, no guest registers) */
static inline void call_hiveBlockHappensHere_802CEF4_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *object) {
    hive_block(object);
}

typedef struct { u32 alliance_scratch; u32 collision; } call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_handleCollisionAndStatusTick_801AB40;
/* register form: generated wrapper: battle_incrementAllianceStatOnCollisionHit_801A6B4 has no typed C interface yet */
static inline call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_handleCollisionAndStatusTick_801AB40 call_battle_incrementAllianceStatOnCollisionHit_801A6B4_battleObject_handleCollisionAndStatusTick_801AB40(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_incrementAllianceStatOnCollisionHit_801A6B4);
    return (call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result_battleObject_handleCollisionAndStatusTick_801AB40){ R6, R7 };
}

typedef struct { u32 buff_scratch; u32 collision; } call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_handleCollisionAndStatusTick_801AB40;
/* register form: generated wrapper: battle_buffTwoStatsPlus2OnEventF6_801A720 has no typed C interface yet */
static inline call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_handleCollisionAndStatusTick_801AB40 call_battle_buffTwoStatsPlus2OnEventF6_801A720_battleObject_handleCollisionAndStatusTick_801AB40(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_buffTwoStatsPlus2OnEventF6_801A720);
    return (call_battle_buffTwoStatsPlus2OnEventF6_801A720_result_battleObject_handleCollisionAndStatusTick_801AB40){ R6, R7 };
}

void apply_chip_alliance_effect(BattleObject *battle_object);
/* generated wrapper: applyChipAllianceEffect_8013AE4 calls its typed function apply_chip_alliance_effect directly (C values, no guest registers) */
static inline void call_applyChipAllianceEffect_8013AE4_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *battle_object) {
    apply_chip_alliance_effect(battle_object);
}

void apply_hit_modifier_flags(BattleObject *object, CollisionData *collision);
/* generated wrapper: battle_applyHitModifierFlags calls its typed function apply_hit_modifier_flags directly (C values, no guest registers) */
static inline void call_battle_applyHitModifierFlags(BattleObject *object, CollisionData *collision) {
    apply_hit_modifier_flags(object, collision);
}

void apply_flatten_hit_status(BattleObject *object);
/* generated wrapper: battle_applyFlattenHitStatus_800EB26 calls its typed function apply_flatten_hit_status directly (C values, no guest registers) */
static inline void call_battle_applyFlattenHitStatus_800EB26_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *object) {
    apply_flatten_hit_status(object);
}

void apply_status_effect_family1(BattleObject *object);
/* generated wrapper: battle_applyStatusEffectFamily1 calls its typed function apply_status_effect_family1 directly (C values, no guest registers) */
static inline void call_battle_applyStatusEffectFamily1(BattleObject *object) {
    apply_status_effect_family1(object);
}

void clear_chip_selection_on_air_shoe(BattleObject *obj);
/* generated wrapper: battleObject_clearChipSelectionOnAirShoe_801A2CC calls its typed function clear_chip_selection_on_air_shoe directly (C values, no guest registers) */
static inline void call_battleObject_clearChipSelectionOnAirShoe_801A2CC_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *obj) {
    clear_chip_selection_on_air_shoe(obj);
}

typedef struct { BattleObject *object; u32 toggle_scratch; } call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_result_battleObject_handleCollisionAndStatusTick_801AB40;
/* register form: generated wrapper: battle_toggleAllianceAndAccumulateCollisionToAiData_801A308 has no typed C interface yet */
static inline call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_result_battleObject_handleCollisionAndStatusTick_801AB40 call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_battleObject_handleCollisionAndStatusTick_801AB40(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_toggleAllianceAndAccumulateCollisionToAiData_801A308);
    return (call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_result_battleObject_handleCollisionAndStatusTick_801AB40){ G(BattleObject, R5), R6 };
}

typedef struct { u32 final_damage; u32 damage_scratch; bool c, v; } call_object_calculateFinalDamage1_result_battleObject_handleCollisionAndStatusTick_801AB40;
/* register form: generated wrapper: object_calculateFinalDamage1 has no typed C interface yet */
static inline call_object_calculateFinalDamage1_result_battleObject_handleCollisionAndStatusTick_801AB40 call_object_calculateFinalDamage1_battleObject_handleCollisionAndStatusTick_801AB40(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_calculateFinalDamage1);
    return (call_object_calculateFinalDamage1_result_battleObject_handleCollisionAndStatusTick_801AB40){ R2, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool c, v; } call_battleObject_tickCounterTimer_801A420_result_battleObject_handleCollisionAndStatusTick_801AB40;
/* register form: generated wrapper: battleObject_tickCounterTimer_801A420 has no typed C interface yet */
static inline call_battleObject_tickCounterTimer_801A420_result_battleObject_handleCollisionAndStatusTick_801AB40 call_battleObject_tickCounterTimer_801A420_battleObject_handleCollisionAndStatusTick_801AB40(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickCounterTimer_801A420);
    return (call_battleObject_tickCounterTimer_801A420_result_battleObject_handleCollisionAndStatusTick_801AB40){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);
/* generated wrapper: battle_objectClearPendingHitIfCollisionProcessed_8010198 calls its typed function battle_object_clear_pending_hit_if_collision_processed directly (C values, no guest registers) */
static inline void call_battle_objectClearPendingHitIfCollisionProcessed_8010198_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *battle_object) {
    battle_object_clear_pending_hit_if_collision_processed(battle_object);
}

u32 clear_invis_flash_timer(BattleObject *battle_object);
/* generated wrapper: battle_clearInvisFlashTimer_801A648 calls its typed function clear_invis_flash_timer directly (C values, no guest registers) */
static inline void call_battle_clearInvisFlashTimer_801A648_battleObject_handleCollisionAndStatusTick_801AB40(BattleObject *battle_object) {
    clear_invis_flash_timer(battle_object);
}

typedef struct { u32 out0, out1, out2, out3; BattleObject *object; u32 out6, out10; bool z, n, c, v; } call_object_spawnHiteffect_result_battleObject_handleCollisionAndStatusTick_801AB40;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result_battleObject_handleCollisionAndStatusTick_801AB40 call_object_spawnHiteffect_battleObject_handleCollisionAndStatusTick_801AB40(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result_battleObject_handleCollisionAndStatusTick_801AB40){ R0, R1, R2, R3, G(BattleObject, R5), R6, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define BATTLE_FLAG_COLLISION_ACTIVE 0x1     /* battle_getFlags: collision/status processing runs */
#define OBJECT_FLAG_SKIP_TICK        0x100   /* object_getFlag: object skips this tick */

/* Per-frame collision and status processing for one battle object: drops its old
 * collision data, ticks barrier/panel/timer statuses, applies whatever hit it took
 * this frame and finally spawns the hit effect. Returns the battle object. */
static u32 handle_collision_and_status_tick(u32 removal_context, BattleObject *object) {
    CollisionData *collision;

    call_sprite_clearFinalPalette_battleObject_handleCollisionAndStatusTick_801AB40(((ObjectHeader *)object));
    collision = object->CollisionDataPtr;

    if (!(call_battle_getFlags_battleObject_handleCollisionAndStatusTick_801AB40() & BATTLE_FLAG_COLLISION_ACTIVE))
        return (u32)(uintptr_t)object;

    call_object_removeCollisionData_result_battleObject_handleCollisionAndStatusTick_801AB40 removed =
        call_object_removeCollisionData_battleObject_handleCollisionAndStatusTick_801AB40(removal_context, (u32)(uintptr_t)object, (u32)(uintptr_t)collision);
    object = removed.object;
    collision = G(CollisionData, removed.collision);

    if (call_battle_isBattleOver_battleObject_handleCollisionAndStatusTick_801AB40() != 0)
        return (u32)(uintptr_t)object;
    if (call_object_getFlag_battleObject_handleCollisionAndStatusTick_801AB40(object) & OBJECT_FLAG_SKIP_TICK)
        return (u32)(uintptr_t)object;

    /* ongoing statuses */
    update_barrier_status(object, removed.removal_status);
    collision = call_object_updatePoisonPanelStatus_801A186_battleObject_handleCollisionAndStatusTick_801AB40((u32)(uintptr_t)object).collision;
    ice_panel_freeze_tick(object);
    battle_tickAiSelfDrain(object);

    /* reactions to this frame's impact */
    handle_battle_object_impact(object);
    hive_block(object);
    collision = G(CollisionData, call_battle_incrementAllianceStatOnCollisionHit_801A6B4_battleObject_handleCollisionAndStatusTick_801AB40((u32)(uintptr_t)object).collision);
    collision = G(CollisionData, call_battle_buffTwoStatsPlus2OnEventF6_801A720_battleObject_handleCollisionAndStatusTick_801AB40((u32)(uintptr_t)object).collision);
    apply_chip_alliance_effect(object);

    /* hit modifiers and the statuses they inflict */
    call_battle_applyHitModifierFlags(object, collision);
    call_battle_applyFlattenHitStatus_800EB26_battleObject_handleCollisionAndStatusTick_801AB40(object);
    apply_status_effect_family1(object);
    clear_chip_selection_on_air_shoe(object);
    object = call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_battleObject_handleCollisionAndStatusTick_801AB40((u32)(uintptr_t)object).object;

    /* damage, timers and the hit effect (the effect takes the final damage as its first argument) */
    call_object_calculateFinalDamage1_result_battleObject_handleCollisionAndStatusTick_801AB40 damage =
        call_object_calculateFinalDamage1_battleObject_handleCollisionAndStatusTick_801AB40((u32)(uintptr_t)object);
    call_battleObject_tickCounterTimer_801A420_battleObject_handleCollisionAndStatusTick_801AB40((u32)(uintptr_t)object);
    battle_object_clear_pending_hit_if_collision_processed(object);
    call_battle_clearInvisFlashTimer_801A648_battleObject_handleCollisionAndStatusTick_801AB40(object);
    object = call_object_spawnHiteffect_battleObject_handleCollisionAndStatusTick_801AB40(damage.final_damage, object).object;
    return (u32)(uintptr_t)object;
}

/* Entry point: takes the battle object from the object register and hands it back
 * there; the removal context and collision registers are restored afterwards. */
Next battleObject_handleCollisionAndStatusTick_801AB40(void) {
    u32 saved_context = R4;
    u32 saved_collision = R7;
    R5 = handle_collision_and_status_tick(R4, G(BattleObject, R5));
    R4 = saved_context;
    R7 = saved_collision;
    RETURN_TO_CALLER();
}

/* ── battleObject_processCollisionResultsForEnemy_801ABB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Flag bits and modifier masks used by the collision handling below */
enum {
    BATTLE_FLAG_ACTIVE_battleObject_processCollisionResultsForEnemy_801ABB8 = 0x1,           /* battle flags: collisions are processed */
    OBJ_FLAG_LOCKED = 0x100,            /* object flag: collision results are skipped */
    OBJ_FLAG_HIT_SEEN_battleObject_processCollisionResultsForEnemy_801ABB8 = 0x40,           /* object flag: this hit was already recorded */
    OBJ_FLAG_BLOCK_MASK = 0x100040,     /* object flags that block a new pending hit */
    OBJ_FLAG2_PENDING_HIT = 0x10,       /* flag2 bit: a hit is pending */
    OBJ_FLAG2_HIT_CLEAR = 0x4,          /* flag2 bit cleared after a locking hit */
    HIT_MODIFIER_STATUS_MASK = 0x3C,    /* hit modifier bits that change the object */
    HIT_MODIFIER_ALT_BIT = 0x40,        /* hit modifier bit that selects the locking path */
};

typedef struct { u32 result; bool carry, overflow; } call_sprite_clearFinalPalette_result_battleObject_processCollisionResultsForEnemy_801ABB8;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result_battleObject_processCollisionResultsForEnemy_801ABB8 call_sprite_clearFinalPalette_battleObject_processCollisionResultsForEnemy_801ABB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result_battleObject_processCollisionResultsForEnemy_801ABB8){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_battleObject_processCollisionResultsForEnemy_801ABB8(void) {
    return battle_get_flags();
}

typedef struct { u32 result; u32 aux1, aux2, aux3, aux4; bool carry, overflow; } call_object_removeCollisionData_result_battleObject_processCollisionResultsForEnemy_801ABB8;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_battleObject_processCollisionResultsForEnemy_801ABB8 call_object_removeCollisionData_battleObject_processCollisionResultsForEnemy_801ABB8(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_battleObject_processCollisionResultsForEnemy_801ABB8){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 still_running; u32 aux; } call_battle_isBattleOver_result_battleObject_processCollisionResultsForEnemy_801ABB8;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battleObject_processCollisionResultsForEnemy_801ABB8 call_battle_isBattleOver_battleObject_processCollisionResultsForEnemy_801ABB8(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battleObject_processCollisionResultsForEnemy_801ABB8){ R0, R3 };
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline u32 call_battle_isPaused_battleObject_processCollisionResultsForEnemy_801ABB8(void) {
    return query_battle_paused().paused;
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_processCollisionResultsForEnemy_801ABB8(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 barrier_result, aux1, aux2; } call_battleObject_updateBarrierStatus_801A802_result_battleObject_processCollisionResultsForEnemy_801ABB8;
u32 update_barrier_status(BattleObject *obj, u32 barrier_arg);
/* register form: generated wrapper: battleObject_updateBarrierStatus_801A802 runs its typed function update_barrier_status directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_updateBarrierStatus_801A802_result_battleObject_processCollisionResultsForEnemy_801ABB8 call_battleObject_updateBarrierStatus_801A802_battleObject_processCollisionResultsForEnemy_801ABB8(u32 r5) {
    R5 = r5;
    R2 = update_barrier_status(G(BattleObject, R5), R2);
    return (call_battleObject_updateBarrierStatus_801A802_result_battleObject_processCollisionResultsForEnemy_801ABB8){ R2, R4, R6 };
}

PoisonPanelResult update_poison_panel(BattleObject *object, Toolkit *toolkit);
/* generated wrapper: object_updatePoisonPanelStatus_801A186 calls its typed function update_poison_panel directly (C values, no guest registers) */
static inline void call_object_updatePoisonPanelStatus_801A186_battleObject_processCollisionResultsForEnemy_801ABB8(u32 object) {
    update_poison_panel(G(BattleObject, object), &eToolkit);
}

void ice_panel_freeze_tick(BattleObject *object);
/* generated wrapper: object_tickIcePanelFreeze_801A36A calls its typed function ice_panel_freeze_tick directly (C values, no guest registers) */
static inline void call_object_tickIcePanelFreeze_801A36A_battleObject_processCollisionResultsForEnemy_801ABB8(BattleObject *object) {
    ice_panel_freeze_tick(object);
}

typedef struct { u32 hit_arg, aux; CollisionData *collision_data; } call_battle_objectDieOnCollisionHit_801A6D6_result;
/* register form: generated wrapper: battle_objectDieOnCollisionHit_801A6D6 has no typed C interface yet */
static inline call_battle_objectDieOnCollisionHit_801A6D6_result call_battle_objectDieOnCollisionHit_801A6D6(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_objectDieOnCollisionHit_801A6D6);
    return (call_battle_objectDieOnCollisionHit_801A6D6_result){ R2, R4, G(CollisionData, R7) };
}

void aim_two_columns_ahead_on_special_panel(BattleObject *battle_object, u32 front_column);
/* generated wrapper: battle_aiAimTwoColumnsAheadOnSpecialPanel_801A75A calls its typed function aim_two_columns_ahead_on_special_panel directly (C values, no guest registers) */
static inline void call_battle_aiAimTwoColumnsAheadOnSpecialPanel_801A75A(u32 front_column, BattleObject *battle_object) {
    aim_two_columns_ahead_on_special_panel(battle_object, front_column);
}

typedef struct { u32 poison_arg; } call_battle_aiAddCounterFromCollision_8013B20_result;
void add_counter_from_collision(BattleObject *battle_obj);
/* register form: generated wrapper: battle_aiAddCounterFromCollision_8013B20 runs its typed function add_counter_from_collision directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_aiAddCounterFromCollision_8013B20_result call_battle_aiAddCounterFromCollision_8013B20(u32 r5) {
    R5 = r5;
    add_counter_from_collision(G(BattleObject, R5));
    return (call_battle_aiAddCounterFromCollision_8013B20_result){ R4 };
}

void process_poison_tick(BattleObject *object);
/* generated wrapper: battleObject_processPoisonTick_801026A calls its typed function process_poison_tick directly (C values, no guest registers) */
static inline void call_battleObject_processPoisonTick_801026A(u32 unused_r4, u32 object) {
    process_poison_tick(G(BattleObject, object));
}

ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2(u32 flagsToSet, u32 battleObject) {
    object_setFlag2_update(flagsToSet, G(BattleObject, battleObject));
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_battleObject_processCollisionResultsForEnemy_801ABB8(u32 clearMask, u32 object) {
    clear_object_flags2(clearMask, G(BattleObject, object));
}

void apply_flatten_hit_status(BattleObject *object);
/* generated wrapper: battle_applyFlattenHitStatus_800EB26 calls its typed function apply_flatten_hit_status directly (C values, no guest registers) */
static inline void call_battle_applyFlattenHitStatus_800EB26_battleObject_processCollisionResultsForEnemy_801ABB8(BattleObject *object) {
    apply_flatten_hit_status(object);
}

void apply_status_effect(BattleObject *object);
/* generated wrapper: battleObject_applyStatusEffect_801A554 calls its typed function apply_status_effect directly (C values, no guest registers) */
static inline void call_battleObject_applyStatusEffect_801A554_battleObject_processCollisionResultsForEnemy_801ABB8(BattleObject *object) {
    apply_status_effect(object);
}

void clear_chip_selection_on_air_shoe(BattleObject *obj);
/* generated wrapper: battleObject_clearChipSelectionOnAirShoe_801A2CC calls its typed function clear_chip_selection_on_air_shoe directly (C values, no guest registers) */
static inline void call_battleObject_clearChipSelectionOnAirShoe_801A2CC_battleObject_processCollisionResultsForEnemy_801ABB8(BattleObject *obj) {
    clear_chip_selection_on_air_shoe(obj);
}

void toggle_alliance_and_accumulate_collision(BattleObject *battle_object);
/* generated wrapper: battle_toggleAllianceAndAccumulateCollisionToAiData_801A308 calls its typed function toggle_alliance_and_accumulate_collision directly (C values, no guest registers) */
static inline void call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_battleObject_processCollisionResultsForEnemy_801ABB8(BattleObject *battle_object) {
    toggle_alliance_and_accumulate_collision(battle_object);
}

typedef struct { u32 hit_effect_arg, damage; bool carry, overflow; } call_object_calculateFinalDamage1_result_battleObject_processCollisionResultsForEnemy_801ABB8;
/* register form: generated wrapper: object_calculateFinalDamage1 has no typed C interface yet */
static inline call_object_calculateFinalDamage1_result_battleObject_processCollisionResultsForEnemy_801ABB8 call_object_calculateFinalDamage1_battleObject_processCollisionResultsForEnemy_801ABB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_calculateFinalDamage1);
    return (call_object_calculateFinalDamage1_result_battleObject_processCollisionResultsForEnemy_801ABB8){ R2, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool carry, overflow; } call_battleObject_tickCounterTimer_801A420_result_battleObject_processCollisionResultsForEnemy_801ABB8;
/* register form: generated wrapper: battleObject_tickCounterTimer_801A420 has no typed C interface yet */
static inline call_battleObject_tickCounterTimer_801A420_result_battleObject_processCollisionResultsForEnemy_801ABB8 call_battleObject_tickCounterTimer_801A420_battleObject_processCollisionResultsForEnemy_801ABB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickCounterTimer_801A420);
    return (call_battleObject_tickCounterTimer_801A420_result_battleObject_processCollisionResultsForEnemy_801ABB8){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 result; } call_battle_objectClearPendingHitIfCollisionProcessed_8010198_result_battleObject_processCollisionResultsForEnemy_801ABB8;
u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);
/* register form: generated wrapper: battle_objectClearPendingHitIfCollisionProcessed_8010198 runs its typed function battle_object_clear_pending_hit_if_collision_processed directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_objectClearPendingHitIfCollisionProcessed_8010198_result_battleObject_processCollisionResultsForEnemy_801ABB8 call_battle_objectClearPendingHitIfCollisionProcessed_8010198_battleObject_processCollisionResultsForEnemy_801ABB8(u32 r5) {
    R5 = r5;
    R3 = battle_object_clear_pending_hit_if_collision_processed(G(BattleObject, R5));
    return (call_battle_objectClearPendingHitIfCollisionProcessed_8010198_result_battleObject_processCollisionResultsForEnemy_801ABB8){ R3 };
}

typedef struct { u32 result; } call_battle_clearInvisFlashTimer_801A648_result_battleObject_processCollisionResultsForEnemy_801ABB8;
/* register form: generated wrapper: battle_clearInvisFlashTimer_801A648 has no typed C interface yet */
static inline call_battle_clearInvisFlashTimer_801A648_result_battleObject_processCollisionResultsForEnemy_801ABB8 call_battle_clearInvisFlashTimer_801A648_battleObject_processCollisionResultsForEnemy_801ABB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearInvisFlashTimer_801A648);
    return (call_battle_clearInvisFlashTimer_801A648_result_battleObject_processCollisionResultsForEnemy_801ABB8){ R3 };
}

typedef struct { u32 aux1, aux2, aux3, aux4, aux5; } call_object_spawnHiteffect_result_battleObject_processCollisionResultsForEnemy_801ABB8;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result_battleObject_processCollisionResultsForEnemy_801ABB8 call_object_spawnHiteffect_battleObject_processCollisionResultsForEnemy_801ABB8(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result_battleObject_processCollisionResultsForEnemy_801ABB8){ R2, R3, R5, R6, R10 };
}

/* Applies the status of a hit modifier that changes the object: a locking hit
 * records the hit and clears the pending flag, any other status sets the
 * pending hit unless the object is already blocked. */
static void apply_hit_modifier_status(BattleObject *obj, u8 hit_modifier) {
    if (hit_modifier & HIT_MODIFIER_ALT_BIT) {
        if ((call_object_getFlag_battleObject_processCollisionResultsForEnemy_801ABB8(obj) & OBJ_FLAG_HIT_SEEN_battleObject_processCollisionResultsForEnemy_801ABB8) == 0) {
            call_object_setFlag2(OBJ_FLAG_LOCKED, (uintptr_t)obj);
            call_object_clearFlag2_battleObject_processCollisionResultsForEnemy_801ABB8(OBJ_FLAG2_HIT_CLEAR, (uintptr_t)obj);
            obj->ContactState = 1;
        }
    } else if ((call_object_getFlag_battleObject_processCollisionResultsForEnemy_801ABB8(obj) & OBJ_FLAG_BLOCK_MASK) == 0) {
        call_object_setFlag2(OBJ_FLAG2_PENDING_HIT, (uintptr_t)obj);
        obj->ContactState = 1;
    }
}

/* Per-frame collision handling for an enemy battle object: once the battle is
 * running and not paused, apply everything the last hit did to it (barrier,
 * panel effects, death, AI reactions, statuses, damage, hit effect).
 * Returns the object pointer unchanged. */
static BattleObject *process_enemy_collision_results(BattleObject *obj, u32 removal_context) {
    call_sprite_clearFinalPalette_battleObject_processCollisionResultsForEnemy_801ABB8((uintptr_t)obj);
    u32 collision_data = (uintptr_t)obj->CollisionDataPtr;

    if ((call_battle_getFlags_battleObject_processCollisionResultsForEnemy_801ABB8() & BATTLE_FLAG_ACTIVE_battleObject_processCollisionResultsForEnemy_801ABB8) == 0)
        return obj;

    call_object_removeCollisionData_result_battleObject_processCollisionResultsForEnemy_801ABB8 removed =
        call_object_removeCollisionData_battleObject_processCollisionResultsForEnemy_801ABB8(removal_context, (uintptr_t)obj, collision_data);

    if (call_battle_isBattleOver_battleObject_processCollisionResultsForEnemy_801ABB8().still_running)
        return obj;
    if (call_battle_isPaused_battleObject_processCollisionResultsForEnemy_801ABB8())
        return obj;
    if (call_object_getFlag_battleObject_processCollisionResultsForEnemy_801ABB8(obj) & OBJ_FLAG_LOCKED)
        return obj;

    /* The second argument is the value the removal call left behind */
    update_barrier_status(obj, removed.result);
    call_object_updatePoisonPanelStatus_801A186_battleObject_processCollisionResultsForEnemy_801ABB8((uintptr_t)obj);
    ice_panel_freeze_tick(obj);
    call_battle_objectDieOnCollisionHit_801A6D6_result death =
        call_battle_objectDieOnCollisionHit_801A6D6((uintptr_t)obj);
    call_battle_aiAimTwoColumnsAheadOnSpecialPanel_801A75A(death.hit_arg, obj);
    call_battle_aiAddCounterFromCollision_8013B20_result counter =
        call_battle_aiAddCounterFromCollision_8013B20((uintptr_t)obj);
    call_battleObject_processPoisonTick_801026A(counter.poison_arg, (uintptr_t)obj);

    /* The collision data pointer as left by the callees above */
    u8 hit_modifier = death.collision_data->HitModifierFinal;
    if (hit_modifier & HIT_MODIFIER_STATUS_MASK)
        apply_hit_modifier_status(obj, hit_modifier);

    call_battle_applyFlattenHitStatus_800EB26_battleObject_processCollisionResultsForEnemy_801ABB8(obj);
    call_battleObject_applyStatusEffect_801A554_battleObject_processCollisionResultsForEnemy_801ABB8(obj);
    clear_chip_selection_on_air_shoe(obj);
    call_battle_toggleAllianceAndAccumulateCollisionToAiData_801A308_battleObject_processCollisionResultsForEnemy_801ABB8(obj);
    call_object_calculateFinalDamage1_result_battleObject_processCollisionResultsForEnemy_801ABB8 damage =
        call_object_calculateFinalDamage1_battleObject_processCollisionResultsForEnemy_801ABB8((uintptr_t)obj);
    call_battleObject_tickCounterTimer_801A420_battleObject_processCollisionResultsForEnemy_801ABB8((uintptr_t)obj);
    battle_object_clear_pending_hit_if_collision_processed(obj);
    call_battle_clearInvisFlashTimer_801A648_battleObject_processCollisionResultsForEnemy_801ABB8((uintptr_t)obj);
    call_object_spawnHiteffect_battleObject_processCollisionResultsForEnemy_801ABB8(damage.hit_effect_arg, obj);
    return obj;
}

/* battleObject_processCollisionResultsForEnemy_801ABB8(object = battle object);
 * the context and the collision pointer are saved and restored by the original's push/pop. */
Next battleObject_processCollisionResultsForEnemy_801ABB8(void) {
    AIData *saved_context = G(AIData, R4);
    u32 saved_collision = R7;
    /* The object pointer is returned unchanged, so the output holds it again.
     * The pending-hit result is not passed on: the spawn call that runs after it
     * sets the same output last, so that output is left as that call set it. */
    R5 = (u32)(uintptr_t)process_enemy_collision_results(G(BattleObject, R5), (u32)(uintptr_t)saved_context);
    R4 = (u32)(uintptr_t)saved_context;
    R7 = saved_collision;
    RETURN_TO_CALLER();
}

/* ── battleObject_processCollisionResultsForPlayer_801AC6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
/* generated wrapper: sprite_clearFinalPalette calls its typed function clear_final_palette directly (C values, no guest registers) */
static inline void call_sprite_clearFinalPalette(u32 header) {
    clear_final_palette(G(ObjectHeader, header));
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags(void) {
    return battle_get_flags();
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result call_object_removeCollisionData(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

BattleOverResult check_battle_over(Toolkit *toolkit);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver(void) {
    return check_battle_over(&eToolkit).result;
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 r2, r4, r6; } call_sub_801A802_result;
u32 update_barrier_status(BattleObject *obj, u32 r2);
/* register form: generated wrapper: battleObject_updateBarrierStatus_801A802 runs its typed function update_barrier_status directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_801A802_result call_sub_801A802(u32 r5) {
    R5 = r5;
    R2 = update_barrier_status(G(BattleObject, R5), R2);
    return (call_sub_801A802_result){ R2, R4, R6 };
}

typedef struct { u32 r2, r7; } call_sub_801A186_result;
/* register form: generated wrapper: object_updatePoisonPanelStatus_801A186 has no typed C interface yet */
static inline call_sub_801A186_result call_sub_801A186(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updatePoisonPanelStatus_801A186);
    return (call_sub_801A186_result){ R2, R7 };
}

typedef struct { u32 r2, r4, r7; } call_sub_801A36A_result;
void ice_panel_freeze_tick(BattleObject *object);
/* register form: generated wrapper: object_tickIcePanelFreeze_801A36A runs its typed function ice_panel_freeze_tick directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_801A36A_result call_sub_801A36A(u32 r5) {
    R5 = r5;
    ice_panel_freeze_tick(G(BattleObject, R5));
    return (call_sub_801A36A_result){ R2, R4, R7 };
}

typedef struct { u32 r6; } call_battle_tickAiSelfDrain_8010230_result;
void battle_tickAiSelfDrain(BattleObject *battleObject);
/* register form: generated wrapper: battle_tickAiSelfDrain_8010230 runs its typed function battle_tickAiSelfDrain directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_tickAiSelfDrain_8010230_result call_battle_tickAiSelfDrain_8010230(u32 r5) {
    R5 = r5;
    battle_tickAiSelfDrain(G(BattleObject, R5));
    return (call_battle_tickAiSelfDrain_8010230_result){ R6 };
}

typedef struct { BattleObject *r5; u32 r6, r7, r10; } call_battleObject_handleImpact_802CFF8_result;
void handle_battle_object_impact(BattleObject *battle_object);
/* register form: generated wrapper: battleObject_handleImpact_802CFF8 runs its typed function handle_battle_object_impact directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_handleImpact_802CFF8_result call_battleObject_handleImpact_802CFF8(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    handle_battle_object_impact(G(BattleObject, R5));
    return (call_battleObject_handleImpact_802CFF8_result){ G(BattleObject, R5), R6, R7, R10 };
}

typedef struct { BattleObject *r5; u32 r6, r7, r10; } call_hiveBlockHappensHere_802CEF4_result;
void hive_block(BattleObject *object);
/* register form: generated wrapper: hiveBlockHappensHere_802CEF4 runs its typed function hive_block directly (the adapter's statements, no GUEST_CALL) */
static inline call_hiveBlockHappensHere_802CEF4_result call_hiveBlockHappensHere_802CEF4(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    hive_block(G(BattleObject, R5));
    return (call_hiveBlockHappensHere_802CEF4_result){ G(BattleObject, R5), R6, R7, R10 };
}

typedef struct { u32 r6, r7; } call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result;
/* register form: generated wrapper: battle_incrementAllianceStatOnCollisionHit_801A6B4 has no typed C interface yet */
static inline call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result call_battle_incrementAllianceStatOnCollisionHit_801A6B4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_incrementAllianceStatOnCollisionHit_801A6B4);
    return (call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result){ R6, R7 };
}

typedef struct { u32 r6, r7; } call_battle_buffTwoStatsPlus2OnEventF6_801A720_result;
/* register form: generated wrapper: battle_buffTwoStatsPlus2OnEventF6_801A720 has no typed C interface yet */
static inline call_battle_buffTwoStatsPlus2OnEventF6_801A720_result call_battle_buffTwoStatsPlus2OnEventF6_801A720(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_buffTwoStatsPlus2OnEventF6_801A720);
    return (call_battle_buffTwoStatsPlus2OnEventF6_801A720_result){ R6, R7 };
}

typedef struct { u32 r5, r7, r8, r9, r10, r11, r12; } call_sub_80139F6_result;
/* register form: generated wrapper: battleObject_applyStatusEffectOnTurnEnd_80139F6 has no typed C interface yet */
static inline call_sub_80139F6_result call_sub_80139F6(BattleObject *r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battleObject_applyStatusEffectOnTurnEnd_80139F6);
    return (call_sub_80139F6_result){ R5, R7, R8, R9, R10, R11, R12 };
}

void apply_hit_modifiers(BattleObject *object, CollisionData *collision);
/* register form: generated wrapper: battleObject_applyHitModifierFlags_801AEB0 runs its typed function apply_hit_modifiers directly (the adapter's statements, no GUEST_CALL) */
static inline void call_sub_801AEB0(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    apply_hit_modifiers(G(BattleObject, R5), G(CollisionData, R7));
}

void apply_flatten_hit_status(BattleObject *object);
/* generated wrapper: battle_applyFlattenHitStatus_800EB26 calls its typed function apply_flatten_hit_status directly (C values, no guest registers) */
static inline void call_battle_applyFlattenHitStatus_800EB26(BattleObject *object) {
    apply_flatten_hit_status(object);
}

typedef struct { BattleObject *r5; u32 r8, r9, r10, r11, r12; } call_handlePanelDamage_8013F1E_result;
void handle_panel_damage(BattleObject *obj);
/* register form: generated wrapper: handlePanelDamage_8013F1E runs its typed function handle_panel_damage directly (the adapter's statements, no GUEST_CALL) */
static inline call_handlePanelDamage_8013F1E_result call_handlePanelDamage_8013F1E(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    handle_panel_damage(G(BattleObject, R5));
    return (call_handlePanelDamage_8013F1E_result){ G(BattleObject, R5), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result call_GetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result){ R0, R6 };
}

void apply_status_effect(BattleObject *object);
/* generated wrapper: battleObject_applyStatusEffect_801A554 calls its typed function apply_status_effect directly (C values, no guest registers) */
static inline void call_battleObject_applyStatusEffect_801A554(BattleObject *object) {
    apply_status_effect(object);
}

void clear_chip_selection_on_air_shoe(BattleObject *obj);
/* generated wrapper: battleObject_clearChipSelectionOnAirShoe_801A2CC calls its typed function clear_chip_selection_on_air_shoe directly (C values, no guest registers) */
static inline void call_sub_801A2CC(BattleObject *obj) {
    clear_chip_selection_on_air_shoe(obj);
}

typedef struct { u32 r5, r10; } call_sub_801A324_result;
/* register form: generated wrapper: battle_applyCounterHealAndSpawnEffect_801A324 has no typed C interface yet */
static inline call_sub_801A324_result call_sub_801A324(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_applyCounterHealAndSpawnEffect_801A324);
    return (call_sub_801A324_result){ R5, R10 };
}

typedef struct { u32 r2, r6; bool c, v; } call_object_calculateFinalDamage1_result;
/* register form: generated wrapper: object_calculateFinalDamage1 has no typed C interface yet */
static inline call_object_calculateFinalDamage1_result call_object_calculateFinalDamage1(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_calculateFinalDamage1);
    return (call_object_calculateFinalDamage1_result){ R2, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool c, v; } call_sub_801A420_result;
/* register form: generated wrapper: battleObject_tickCounterTimer_801A420 has no typed C interface yet */
static inline call_sub_801A420_result call_sub_801A420(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_tickCounterTimer_801A420);
    return (call_sub_801A420_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

void run_object_ai(BattleObject *object);
/* generated wrapper: battle_runObjectAI_80143FC calls its typed function run_object_ai directly (C values, no guest registers) */
static inline void call_battle_runObjectAI_80143FC(BattleObject *object) {
    run_object_ai(object);
}

typedef struct { u32 r2; } call_sub_80142DC_result;
u32 check_anger_trigger(BattleObject *battle_object, u32 r2_in);
/* register form: generated wrapper: battleObject_checkAngerTrigger_80142DC runs its typed function check_anger_trigger directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_80142DC_result call_sub_80142DC(u32 r5) {
    R5 = r5;
    R2 = check_anger_trigger(G(BattleObject, R5), R2);
    return (call_sub_80142DC_result){ R2 };
}

u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);
/* generated wrapper: battle_objectClearPendingHitIfCollisionProcessed_8010198 calls its typed function battle_object_clear_pending_hit_if_collision_processed directly (C values, no guest registers) */
static inline void call_battle_objectClearPendingHitIfCollisionProcessed_8010198(BattleObject *battle_object) {
    battle_object_clear_pending_hit_if_collision_processed(battle_object);
}

u32 clear_invis_flash_timer(BattleObject *battle_object);
/* generated wrapper: battle_clearInvisFlashTimer_801A648 calls its typed function clear_invis_flash_timer directly (C values, no guest registers) */
static inline void call_battle_clearInvisFlashTimer_801A648(BattleObject *battle_object) {
    clear_invis_flash_timer(battle_object);
}

typedef struct { u32 r2, r3; BattleObject *r5; u32 r6, r10; bool v; } call_object_spawnHiteffect_result;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result call_object_spawnHiteffect(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result){ R2, R3, G(BattleObject, R5), R6, R10, OVERFLOW_FLAG() };
}

/* battleObject_processCollisionResultsForPlayer_801AC6C: per-frame collision resolution for the active battle object.
 *
 * Runs the full hit-response pipeline: clears the sprite palette, loads the
 * collision-data pointer, gates on battle flags / battle-over / object-ignore-
 * collision flag, then applies impact handlers, stat buffs, panel damage, a
 * status-effect guard, final damage, AI tick, and hit-effect spawn.
 *
 * r4 and r7 are internal scratch (pushed/popped in the original) – callers
 * see them unchanged, so the adapter saves and restores them.
 */

typedef struct {
    BattleObject *r5; u32 r8, r9, r10, r11, r12;
} CollisionOutputs;

static CollisionOutputs handle_collision(u32 r4, BattleObject *r5, u32 r6,
                                         u32 r8, u32 r9, u32 r10,
                                         u32 r11, u32 r12) {
    CollisionOutputs out = { r5, r8, r9, r10, r11, r12 };

    /* Refresh the sprite's palette cache. */
    call_sprite_clearFinalPalette((uintptr_t)r5);

    /* Grab the collision-data pointer (local scratch in r7). */
    u32 r7 = (uintptr_t)r5->CollisionDataPtr;

    /* Gate 1: bit 0 of the global battle flags must be set. */
    u32 flags = call_battle_getFlags();
    if (!(flags & 1u))
        return out;

    /* Remove the collision record (updates r5; r6/r7 are scratch). */
    call_object_removeCollisionData_result rm =
        call_object_removeCollisionData(r4, (uintptr_t)r5, r7);
    out.r5 = G(BattleObject, rm.r5);
    r6 = rm.r6;
    r7 = rm.r7;

    /* Gate 2: bail if the battle just ended. */
    u32 over = call_battle_isBattleOver();
    if (over != 0)
        return out;

    /* Gate 3: skip if the object's ignore-collision flag (bit 8) is set. */
    u32 obj_flag = call_object_getFlag(out.r5);
    if (obj_flag & (1u << 8))
        return out;

    /* --- Impact / buff / stat pipeline (r7 is local scratch throughout) --- */

    call_sub_801A802_result h1 = call_sub_801A802((u32)(uintptr_t)out.r5);
    r6 = h1.r6;

    call_sub_801A186_result h2 = call_sub_801A186((u32)(uintptr_t)out.r5);
    r7 = h2.r7;

    call_sub_801A36A_result h3 = call_sub_801A36A((u32)(uintptr_t)out.r5);
    r7 = h3.r7;

    call_battle_tickAiSelfDrain_8010230_result h4 =
        call_battle_tickAiSelfDrain_8010230((u32)(uintptr_t)out.r5);
    r6 = h4.r6;

    /* Impact and hive-block handlers (r5, r10 change). */
    call_battleObject_handleImpact_802CFF8_result h5 =
        call_battleObject_handleImpact_802CFF8(out.r5);
    out.r5 = h5.r5; r6 = h5.r6; r7 = h5.r7; out.r10 = h5.r10;

    call_hiveBlockHappensHere_802CEF4_result h6 =
        call_hiveBlockHappensHere_802CEF4(out.r5);
    out.r5 = h6.r5; r6 = h6.r6; r7 = h6.r7; out.r10 = h6.r10;

    /* Alliance-stat increment and +2 buff on event F6. */
    call_battle_incrementAllianceStatOnCollisionHit_801A6B4_result h7 =
        call_battle_incrementAllianceStatOnCollisionHit_801A6B4((u32)(uintptr_t)out.r5);
    r6 = h7.r6; r7 = h7.r7;

    call_battle_buffTwoStatsPlus2OnEventF6_801A720_result h8 =
        call_battle_buffTwoStatsPlus2OnEventF6_801A720((u32)(uintptr_t)out.r5);
    r6 = h8.r6; r7 = h8.r7;

    /* Sub-screen collision / stat-update. */
    call_sub_80139F6_result h9 = call_sub_80139F6(
        out.r5, r6, r7, out.r8, out.r9, out.r11, out.r12);
    out.r5 = G(BattleObject, h9.r5); r7 = h9.r7;
    out.r8 = h9.r8; out.r9 = h9.r9; out.r10 = h9.r10;
    out.r11 = h9.r11; out.r12 = h9.r12;

    call_sub_801AEB0((u32)(uintptr_t)out.r5, r7);
    call_battle_applyFlattenHitStatus_800EB26(out.r5);

    /* Panel-damage handler (r7 becomes dead after this point). */
    call_handlePanelDamage_8013F1E_result h10 =
        call_handlePanelDamage_8013F1E(out.r5);
    out.r5 = h10.r5; out.r8 = h10.r8; out.r9 = h10.r9;
    out.r10 = h10.r10; out.r11 = h10.r11; out.r12 = h10.r12;

    /* --- Status-effect guard: check three Navi-stat bytes to decide
     *     whether the object is immune / not status-vulnerable. --- */
    bool apply_status = true;

    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result s1 =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x29u, out.r5);
    if (s1.r0 == 7u) {
        apply_status = false;
    } else {
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result s2 =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x2Cu, out.r5);
        if (s2.r0 == 7u || s2.r0 == 0x13u) {
            apply_status = false;
        } else {
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_result s3 =
                call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x52u, out.r5);
            if (s3.r0 != 0u)
                apply_status = false;
        }
    }
    if (apply_status)
        call_battleObject_applyStatusEffect_801A554(out.r5);

    /* --- Final damage / AI / hit-effect tail --- */
    call_sub_801A2CC(out.r5);

    call_sub_801A324_result h11 = call_sub_801A324((u32)(uintptr_t)out.r5);
    out.r5 = G(BattleObject, h11.r5); out.r10 = h11.r10;

    call_object_calculateFinalDamage1_result dmg =
        call_object_calculateFinalDamage1((u32)(uintptr_t)out.r5);
    u32 r2 = dmg.r2;

    call_sub_801A420((u32)(uintptr_t)out.r5);
    call_battle_runObjectAI_80143FC(out.r5);

    call_sub_80142DC_result h12 = call_sub_80142DC((u32)(uintptr_t)out.r5);
    r2 = h12.r2;

    call_battle_objectClearPendingHitIfCollisionProcessed_8010198(out.r5);
    call_battle_clearInvisFlashTimer_801A648(out.r5);

    /* Spawn the hit-effect sprite; r5 and r10 are our outputs. */
    call_object_spawnHiteffect_result hit =
        call_object_spawnHiteffect(r2, out.r5);
    out.r5 = hit.r5; out.r10 = hit.r10;

    return out;
}

Next battleObject_processCollisionResultsForPlayer_801AC6C(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    CollisionOutputs res = handle_collision(
        saved_r4, G(BattleObject, R5), R6, R8, R9, R10, R11, R12);
    R5 = (u32)(uintptr_t)res.r5, R8 = res.r8, R9 = res.r9;
    R10 = res.r10, R11 = res.r11, R12 = res.r12;
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_finishCollisionHitReaction_801AD12 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_sprite_clearFinalPalette_result_object_finishCollisionHitReaction_801AD12;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result_object_finishCollisionHitReaction_801AD12 call_sprite_clearFinalPalette_object_finishCollisionHitReaction_801AD12(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result_object_finishCollisionHitReaction_801AD12){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_object_finishCollisionHitReaction_801AD12(void) {
    return battle_get_flags();
}

typedef struct { u32 r2, r4, r5, r6; CollisionData *r7; bool c, v; } call_object_removeCollisionData_result_object_finishCollisionHitReaction_801AD12;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_object_finishCollisionHitReaction_801AD12 call_object_removeCollisionData_object_finishCollisionHitReaction_801AD12(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_object_finishCollisionHitReaction_801AD12){ R2, R4, R5, R6, G(CollisionData, R7), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_object_finishCollisionHitReaction_801AD12;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_object_finishCollisionHitReaction_801AD12 call_battle_isBattleOver_object_finishCollisionHitReaction_801AD12(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_object_finishCollisionHitReaction_801AD12){ R0, R3 };
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_finishCollisionHitReaction_801AD12(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline void call_object_setFlag2_object_finishCollisionHitReaction_801AD12(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
}

/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline void call_object_clearFlag2_object_finishCollisionHitReaction_801AD12(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
}

typedef struct { u32 r2, r3; bool v; } call_object_calculateFinalDamage2_result_object_finishCollisionHitReaction_801AD12;
/* register form: generated wrapper: object_calculateFinalDamage2 has no typed C interface yet */
static inline call_object_calculateFinalDamage2_result_object_finishCollisionHitReaction_801AD12 call_object_calculateFinalDamage2_object_finishCollisionHitReaction_801AD12(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_calculateFinalDamage2);
    return (call_object_calculateFinalDamage2_result_object_finishCollisionHitReaction_801AD12){ R2, R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r6, r10; bool c, v; } call_object_spawnHiteffect_result_object_finishCollisionHitReaction_801AD12;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result_object_finishCollisionHitReaction_801AD12 call_object_spawnHiteffect_object_finishCollisionHitReaction_801AD12(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result_object_finishCollisionHitReaction_801AD12){ R2, R3, R5, R6, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle flag that must be set for a hit to be finished off. */
#define BATTLE_FLAG_FINISH_HITS 0x1
/* Object flags (object_getFlag / object_setFlag2). */
#define HIT_REACTION_BLOCKED_FLAG 0x100
#define HIT_REACTION_ARMOR_FLAG   0x40
#define HIT_REACTION_SET_FLAG2    0x100
#define HIT_REACTION_CLEAR_FLAG2  0x4
/* Hit modifier bit that triggers the flag changes. */
#define HIT_MODIFIER_REACT        0x40

/* Finish a battle object's reaction to a collision hit: clear its hit palette,
 * remove its collision data, apply the final damage and spawn the hit effect. */
static void finish_collision_hit_reaction(u32 entry_r4, BattleObject *object) {
    call_sprite_clearFinalPalette_object_finishCollisionHitReaction_801AD12((u32)(uintptr_t)object);

    CollisionData *collision = object->CollisionDataPtr;
    if (!(call_battle_getFlags_object_finishCollisionHitReaction_801AD12() & BATTLE_FLAG_FINISH_HITS))
        return;

    call_object_removeCollisionData_result_object_finishCollisionHitReaction_801AD12 removed =
        call_object_removeCollisionData_object_finishCollisionHitReaction_801AD12(entry_r4, (u32)(uintptr_t)object, (uintptr_t)collision);
    if (call_battle_isBattleOver_object_finishCollisionHitReaction_801AD12().r0 != 0)
        return;
    if (call_object_getFlag_object_finishCollisionHitReaction_801AD12(object) & HIT_REACTION_BLOCKED_FLAG)
        return;

    u8 hit_modifier = removed.r7->HitModifierFinal;
    if (!(call_object_getFlag_object_finishCollisionHitReaction_801AD12(object) & HIT_REACTION_ARMOR_FLAG)
            && (hit_modifier & HIT_MODIFIER_REACT)) {
        call_object_setFlag2_object_finishCollisionHitReaction_801AD12(HIT_REACTION_SET_FLAG2, (u32)(uintptr_t)object);
        call_object_clearFlag2_object_finishCollisionHitReaction_801AD12(HIT_REACTION_CLEAR_FLAG2, (u32)(uintptr_t)object);
        object->ContactState = 1;
    }

    call_object_calculateFinalDamage2_result_object_finishCollisionHitReaction_801AD12 damage =
        call_object_calculateFinalDamage2_object_finishCollisionHitReaction_801AD12((u32)(uintptr_t)object);
    call_object_spawnHiteffect_object_finishCollisionHitReaction_801AD12(damage.r2, object);
}

/* object_finishCollisionHitReaction_801AD12(r5 = battle object) */
Next object_finishCollisionHitReaction_801AD12(void) {
    u32 saved_r4 = R4;   /* r4 and r7 are saved across the whole function */
    u32 saved_r7 = R7;
    finish_collision_hit_reaction(R4, G(BattleObject, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_resolveCollisionHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_sprite_clearFinalPalette_result_object_resolveCollisionHit;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result_object_resolveCollisionHit call_sprite_clearFinalPalette_object_resolveCollisionHit(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result_object_resolveCollisionHit){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_object_resolveCollisionHit(void) {
    return battle_get_flags();
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result_object_resolveCollisionHit;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_object_resolveCollisionHit call_object_removeCollisionData_object_resolveCollisionHit(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_object_resolveCollisionHit){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_object_resolveCollisionHit;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_object_resolveCollisionHit call_battle_isBattleOver_object_resolveCollisionHit(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_object_resolveCollisionHit){ R0, R3 };
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_resolveCollisionHit(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

typedef struct { u32 r2, r3; bool v; } call_object_calculateFinalDamage2_result_object_resolveCollisionHit;
/* register form: generated wrapper: object_calculateFinalDamage2 has no typed C interface yet */
static inline call_object_calculateFinalDamage2_result_object_resolveCollisionHit call_object_calculateFinalDamage2_object_resolveCollisionHit(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_calculateFinalDamage2);
    return (call_object_calculateFinalDamage2_result_object_resolveCollisionHit){ R2, R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r5, r6, r10; bool c, v; } call_object_spawnHiteffect_result_object_resolveCollisionHit;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result_object_resolveCollisionHit call_object_spawnHiteffect_object_resolveCollisionHit(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result_object_resolveCollisionHit){ R2, R5, R6, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define BATTLE_FLAG_RESOLVE_HITS 0x1    /* battle flag bit that enables hit resolution */
#define OBJECT_FLAG_NO_HIT_EFFECT 0x100 /* object flag bit that skips damage and hit effect */

/* Resolve a hit on a battle object: clear its final palette, then (if the battle
 * flags allow it) remove its collision data and, while the battle is still going,
 * work out the final damage and spawn the hit effect. */
static void resolve_collision_hit(u32 r4, BattleObject *object) {
    call_sprite_clearFinalPalette_object_resolveCollisionHit((u32)(uintptr_t)object);
    CollisionData *collision_data = object->CollisionDataPtr;

    if (!(call_battle_getFlags_object_resolveCollisionHit() & BATTLE_FLAG_RESOLVE_HITS))
        return;

    call_object_removeCollisionData_object_resolveCollisionHit(r4, (u32)(uintptr_t)object, (uintptr_t)collision_data);

    if (call_battle_isBattleOver_object_resolveCollisionHit().r0 != 0)
        return;
    if (call_object_getFlag_object_resolveCollisionHit(object) & OBJECT_FLAG_NO_HIT_EFFECT)
        return;

    call_object_calculateFinalDamage2_result_object_resolveCollisionHit damage = call_object_calculateFinalDamage2_object_resolveCollisionHit((u32)(uintptr_t)object);
    call_object_spawnHiteffect_object_resolveCollisionHit(damage.r2, object);
}

/* object_resolveCollisionHit(r5 = battle object); r4 and r7 are preserved */
Next object_resolveCollisionHit(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    resolve_collision_hit(R4, G(BattleObject, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_applyCollisionHit_801AD9E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_sprite_clearFinalPalette_result_object_applyCollisionHit_801AD9E;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result_object_applyCollisionHit_801AD9E call_sprite_clearFinalPalette_object_applyCollisionHit_801AD9E(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result_object_applyCollisionHit_801AD9E){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_object_applyCollisionHit_801AD9E(void) {
    return battle_get_flags();
}

typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_object_removeCollisionData_result_object_applyCollisionHit_801AD9E;
/* register form: generated wrapper: object_removeCollisionData has no typed C interface yet */
static inline call_object_removeCollisionData_result_object_applyCollisionHit_801AD9E call_object_removeCollisionData_object_applyCollisionHit_801AD9E(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_removeCollisionData);
    return (call_object_removeCollisionData_result_object_applyCollisionHit_801AD9E){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_object_applyCollisionHit_801AD9E;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_object_applyCollisionHit_801AD9E call_battle_isBattleOver_object_applyCollisionHit_801AD9E(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_object_applyCollisionHit_801AD9E){ R0, R3 };
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_applyCollisionHit_801AD9E(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline void call_object_setFlag2_object_applyCollisionHit_801AD9E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
}

typedef struct { u32 r2; } call_object_clearFlag2_result_object_applyCollisionHit_801AD9E;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_object_applyCollisionHit_801AD9E call_object_clearFlag2_object_applyCollisionHit_801AD9E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_object_applyCollisionHit_801AD9E){ R2 };
}

void clear_collision_data_extra(BattleObject *battleObject);
/* generated wrapper: battle_clearCollisionDataExtra calls its typed function clear_collision_data_extra directly (C values, no guest registers) */
static inline void call_battle_clearCollisionDataExtra(BattleObject *battleObject) {
    clear_collision_data_extra(battleObject);
}

typedef struct { u32 r2, r3; bool v; } call_object_calculateFinalDamage2_result;
/* register form: generated wrapper: object_calculateFinalDamage2 has no typed C interface yet */
static inline call_object_calculateFinalDamage2_result call_object_calculateFinalDamage2(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_calculateFinalDamage2);
    return (call_object_calculateFinalDamage2_result){ R2, R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r6, r10; bool c, v; } call_object_spawnHiteffect_result_object_applyCollisionHit_801AD9E;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result_object_applyCollisionHit_801AD9E call_object_spawnHiteffect_object_applyCollisionHit_801AD9E(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result_object_applyCollisionHit_801AD9E){ R2, R3, R5, R6, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Apply a collision hit to the object at `obj` (r5).
 * Does nothing further unless the battle flags have bit 0 set, the battle is not over,
 * and the object's flag 0x100 is clear. If the hit modifier has bit 0x40 and the object
 * doesn't yet have flag 0x40, the object is put into the "contact" state. Then the final
 * damage is calculated and the hit effect is spawned. */
#define OBJ_FLAG_HIT_LOCK      0x100
#define OBJ_FLAG_HIT_SEEN      0x40
#define HIT_MODIFIER_CONTACT   0x40

static void object_applyCollisionHit(u32 savedR4, BattleObject *obj) {
    CollisionData *collisionData;
    u32 hitModifier;

    call_sprite_clearFinalPalette_object_applyCollisionHit_801AD9E((u32)(uintptr_t)obj);
    collisionData = obj->CollisionDataPtr;

    if ((call_battle_getFlags_object_applyCollisionHit_801AD9E() & 1) == 0)
        return;

    call_object_removeCollisionData_object_applyCollisionHit_801AD9E(savedR4, (u32)(uintptr_t)obj, (uintptr_t)collisionData);

    if (call_battle_isBattleOver_object_applyCollisionHit_801AD9E().r0 != 0)
        return;

    if (call_object_getFlag_object_applyCollisionHit_801AD9E(obj) & OBJ_FLAG_HIT_LOCK)
        return;

    hitModifier = collisionData->HitModifierFinal;

    if (!(call_object_getFlag_object_applyCollisionHit_801AD9E(obj) & OBJ_FLAG_HIT_SEEN)
        && (hitModifier & HIT_MODIFIER_CONTACT)) {
        call_object_setFlag2_object_applyCollisionHit_801AD9E(OBJ_FLAG_HIT_LOCK, (u32)(uintptr_t)obj);
        call_object_clearFlag2_object_applyCollisionHit_801AD9E(4, (u32)(uintptr_t)obj);
        call_battle_clearCollisionDataExtra(obj);
        obj->ContactState = 1;
    }

    {
        call_object_calculateFinalDamage2_result damage = call_object_calculateFinalDamage2((u32)(uintptr_t)obj);
        call_object_spawnHiteffect_object_applyCollisionHit_801AD9E(damage.r2, obj);
    }
}

/* object_applyCollisionHit_801AD9E(r4, r5 = object); r4 and r7 are restored like the original's push/pop */
Next object_applyCollisionHit_801AD9E(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    object_applyCollisionHit(savedR4, G(BattleObject, R5));
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_resolveCollisionHits ── */
/*
 * object_resolveCollisionHits: Per-object battle step that resets the sprite's final palette, tears down this
 * object's collision data if the battle is live, updates ObjectFlags2/ContactState based on hit flags,
 * recomputes pending damage, and spawns the hit effect.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801ADFA-0801AE56 THUMB, bn6f asm00_2.s:25853). Contract: inputs r4 r5 r10 lr; outputs v r2 r3 r4 r5 r6 r7
 * r10.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_resolveCollisionHits_typed) */
static Next L_object_resolveCollisionHits(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R7 = r7; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; r7 = R7; lr = LR; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r7 = R7, lr = LR, c = cpu.c;
    /* 0801ADFA: push {r4,r7,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r7);
      ST32(a + 8, lr);
    }
    /* 0801ADFC: bl sprite_clearFinalPalette */
    {  SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE00 | 1u; CALL_LEAF(sprite_clearFinalPalette, 0x801AE00); SYNC_CHECK(0x801AE00, R4, R5, R7); lr = LR; c = cpu.c; RET_ASSERT(0x801AE00); }
    /* 0801AE00: ldr r7, [r5,#oBattleObject_CollisionDataPtr] */
    r7 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 0801AE02: bl battle_getFlags */
    {  SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE06 | 1u; CALL_LEAF(battle_getFlags, 0x801AE06); SYNC_CHECK(0x801AE06, R4, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x801AE06); }
    /* 0801AE06: mov r1, #1 */
    r1 = 1;
    /* 0801AE08: tst r0, r1 */
    if ((r0 & r1) == 0) goto L_0801AE54;
    /* 0801AE0A: beq locret_801AE54 */
    /* 0801AE0C: bl object_removeCollisionData */
    { R7 = r7; SYNC_SNAP(R4, R5) LR = (u32)0x801AE10 | 1u; CALL_LEAF(object_removeCollisionData, 0x801AE10); SYNC_CHECK(0x801AE10, R4, R5); lr = LR; c = cpu.c; RET_ASSERT(0x801AE10); }
    /* 0801AE10: bl battle_isBattleOver */
    {  SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE14 | 1u; CALL_LEAF(battle_isBattleOver, 0x801AE14); SYNC_CHECK(0x801AE14, R4, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x801AE14); }
    /* 0801AE14: tst r0, r0 */
    if ((r0 & r0) != 0) goto L_0801AE54;
    /* 0801AE16: bne locret_801AE54 */
    /* 0801AE18: bl object_getFlag // () -> int */
    {  SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE1C | 1u; CALL_LEAF(object_getFlag, 0x801AE1C); SYNC_CHECK(0x801AE1C, R4, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x801AE1C); }
    /* 0801AE1C: mov r1, #1 */
    r1 = 1;
    /* 0801AE1E: lsl r1, r1, #8 */
    { u32 t = (r1 << 8); c = ((r1 >> 24) & 1); r1 = t; }
    /* 0801AE20: tst r0, r1 */
    if ((r0 & r1) != 0) goto L_0801AE54;
    /* 0801AE22: bne locret_801AE54 */
    /* 0801AE24: bl sub_801AE56 */
    { cpu.c = c; SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE28 | 1u; CALL_LEAF(sub_801AE56, 0x801AE28); SYNC_CHECK(0x801AE28, R4, R5, R7); lr = LR; c = cpu.c; RET_ASSERT(0x801AE28); }
    /* 0801AE28: ldrb r4, [r7,#oCollisionData_HitModifierFinal] */
    r4 = LD8(r7 + oCollisionData_HitModifierFinal);
    /* 0801AE2A: bl object_getFlag // () -> int */
    {  SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE2E | 1u; CALL_LEAF(object_getFlag, 0x801AE2E); SYNC_CHECK(0x801AE2E, R4, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x801AE2E); }
    /* 0801AE2E: mov r1, #0x40 */
    r1 = 0x40;
    /* 0801AE30: tst r0, r1 */
    if ((r0 & r1) != 0) goto L_0801AE4C;
    /* 0801AE32: bne loc_801AE4C */
    /* 0801AE34: mov r1, #0x40 */
    r1 = 0x40;
    /* 0801AE36: tst r4, r1 */
    if ((r4 & r1) == 0) goto L_0801AE4C;
    /* 0801AE38: beq loc_801AE4C */
    /* 0801AE3A: mov r0, #1 */
    r0 = 1;
    /* 0801AE3C: lsl r0, r0, #8 */
    { u32 t = (r0 << 8); c = ((r0 >> 24) & 1); r0 = t; }
    /* 0801AE3E: bl object_setFlag2 */
    { R0 = r0; SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE42 | 1u; CALL_LEAF(object_setFlag2, 0x801AE42); SYNC_CHECK(0x801AE42, R4, R5, R7); lr = LR; RET_ASSERT(0x801AE42); }
    /* 0801AE42: mov r0, #4 */
    r0 = 4;
    /* 0801AE44: bl object_clearFlag2 */
    { R0 = r0; SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE48 | 1u; CALL_LEAF(object_clearFlag2, 0x801AE48); SYNC_CHECK(0x801AE48, R4, R5, R7); lr = LR; RET_ASSERT(0x801AE48); }
    /* 0801AE48: mov r0, #1 */
    r0 = 1;
    /* 0801AE4A: strb r0, [r5,#oBattleObject_ContactState] */
    ST8(r5 + oBattleObject_ContactState, r0);
L_0801AE4C:;
    /* 0801AE4C: bl object_calculateFinalDamage2 */
    { R4 = r4; SYNC_SNAP(R5, R7) LR = (u32)0x801AE50 | 1u; CALL_LEAF(object_calculateFinalDamage2, 0x801AE50); SYNC_CHECK(0x801AE50, R5, R7); lr = LR; c = cpu.c; RET_ASSERT(0x801AE50); }
    /* 0801AE50: bl object_spawnHiteffect */
    {  SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE54 | 1u; CALL_LEAF(object_spawnHiteffect, 0x801AE54); SYNC_CHECK(0x801AE54, R4, R5, R7); lr = LR; c = cpu.c; RET_ASSERT(0x801AE54); }
L_0801AE54:;
    /* 0801AE54: pop {r4,r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void object_resolveCollisionHits_typed(u32 a4, u32 battle_object) {
    R4 = a4;
    R5 = battle_object;
    u32 return_address = LR;
    run(L_object_resolveCollisionHits);
    LR = return_address;
}

/*
 * object_resolveCollisionHits(r4 = a4, r5 = battle_object) -> nothing. The other results its contract lists (v
 * r2 r3 r4 r5 r6 r7 r10) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next object_resolveCollisionHits(void) {
    object_resolveCollisionHits_typed(R4, R5);
    return DONE;
}

/* ── sub_801AE56 ── */
/*
 * sub_801AE56: Proposed name: battleObject_markCollisionHitSlot_801AE56. Looks up a hit-related slot from the
 * collision flags and sets marker bits on the object and its collision data.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801AE56-0801AEB0 THUMB, bn6f asm00_2.s:25896). Contract: inputs r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801AE56_typed) */
static Next L_sub_801AE56(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0801AE56: ldr r0, [r7,#oCollisionData_FlagsFromCollision] */
    r0 = LD32(r7 + oCollisionData_FlagsFromCollision);
    /* 0801AE58: ldr r1, off_801AF3C // =0x1000 */
    r1 = 0x1000;
    /* 0801AE5A: tst r0, r1 */
    if ((r0 & r1) != 0) goto L_0801AE90;
    /* 0801AE5C: bne locret_801AE90 */
    /* 0801AE5E: ldrb r0, [r7,#oCollisionData_HitModifierFinal] */
    r0 = LD8(r7 + oCollisionData_HitModifierFinal);
    /* 0801AE60: mov r1, #0x40 */
    r1 = 0x40;
    /* 0801AE62: tst r0, r1 */
    if ((r0 & r1) != 0) goto L_0801AE90;
    /* 0801AE64: bne locret_801AE90 */
    /* 0801AE66: mov r1, #0 */
    r1 = 0;
    /* 0801AE68: ldr r0, [r7,#oCollisionData_FlagsFromCollision] */
    r0 = LD32(r7 + oCollisionData_FlagsFromCollision);
    /* 0801AE6A: ldr r3, dword_801AE98 // =0xa2000000 */
    r3 = 0xA2000000;
    /* 0801AE6C: tst r3, r0 */
    if ((r3 & r0) == 0) goto L_0801AE72;
    /* 0801AE6E: beq loc_801AE72 */
    /* 0801AE70: add r1, #1 */
    r1 = r1 + 1;
L_0801AE72:;
    /* 0801AE72: ldr r3, dword_801AE9C // =0x51000000 */
    r3 = 0x51000000;
    /* 0801AE74: tst r3, r0 */
    if ((r3 & r0) == 0) goto L_0801AE7A;
    /* 0801AE76: beq loc_801AE7A */
    /* 0801AE78: add r1, #2 */
    r1 = r1 + 2;
L_0801AE7A:;
    /* 0801AE7A: ldr r2, off_801AE94 // =byte_801AEA0 */
    r2 = A_byte_801AEA0;
    /* 0801AE7C: ldrb r1, [r2,r1] */
    r1 = LD8(r2 + r1);
    /* 0801AE7E: cmp r1, #0xff */
    nz = SUBS(r1, 0xFF);
    /* 0801AE80: beq locret_801AE90 */
    if (COND_EQ) goto L_0801AE90;
    /* 0801AE82: mov r2, #0x61 */
    r2 = 0x61;
    /* 0801AE84: ldrb r3, [r7,r1] */
    r3 = LD8(r7 + r1);
    /* 0801AE86: orr r3, r2 */
    r3 = r3 | r2;
    /* 0801AE88: strb r3, [r7,r1] */
    ST8(r7 + r1, r3);
    /* 0801AE8A: ldrb r1, [r7,#oCollisionData_HitModifierFinal] */
    r1 = LD8(r7 + oCollisionData_HitModifierFinal);
    /* 0801AE8C: orr r1, r2 */
    r1 = r1 | r2;
    /* 0801AE8E: strb r1, [r7,#oCollisionData_HitModifierFinal] */
    ST8(r7 + oCollisionData_HitModifierFinal, r1);
L_0801AE90:;
    /* 0801AE90: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_801AE56_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_801AE56);
    LR = return_address;
}

/*
 * sub_801AE56(r7 = a7) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801AE56(void) {
    sub_801AE56_typed(R7);
    return DONE;
}

/* ── battleObject_applyHitModifierFlags_801AEB0 ── */
/* ------------------------------------------------------------------ */
/* Object status flags used by object_getFlag / object_setFlag2 etc.   */
#define OBJ_FLAG2_STATUS_2     0x000002u
#define OBJ_FLAG2_FLINCH       0x000004u  /* hit-stun flag */
#define OBJ_FLAG2_STATUS_0x10  0x000010u
#define OBJ_FLAG2_STATUS_0x100 0x000100u

/* Target states that ignore parts of a hit. */
#define OBJ_FLAGS_SUPERARMOR_OR_ANGER 0x220000u /* per the original's comment */
#define OBJ_FLAGS_0x100040            0x100040u

/* Bits of CollisionData.hitModifierFinal: what each set bit does to the hit object. */
#define HITMOD_FLINCH       0x01u /* object flinches unless it has superarmor/anger */
#define HITMOD_STATUS_2     0x02u /* sets object status flag 2 */
#define HITMOD_REACTION     0x3Cu /* any of these bits starts a status reaction */
#define HITMOD_ALT_REACTION 0x40u /* picks the flag-0x100 reaction instead of 0x10 */

/* register form: calls object_getFlag outside this file, which has no typed C interface yet */
static u32 object_flags(void) {
    GUEST_CALL(object_getFlag);
    return R0;
}

/* register form: calls object_setFlag2 outside this file, which has no typed C interface yet */
static void object_set_flag2(u32 flag) {
    R0 = flag;
    GUEST_CALL(object_setFlag2);
}

/* register form: calls object_clearFlag2 outside this file, which has no typed C interface yet */
static void object_clear_flag2(u32 flag) {
    R0 = flag;
    GUEST_CALL(object_clearFlag2);
}

/* Apply a collision's final hit modifier to the object that was hit.
 *
 * Each set bit of the hit modifier puts the target into the matching state via
 * its status flags; the "reaction" bits additionally mark the object at
 * oBattleObject_ContactState so the rest of the battle code knows the reaction fired.
 */
void apply_hit_modifiers(BattleObject *object, CollisionData *collision) {
    u32 hitModifier = collision->HitModifierFinal;
    u32 flags = object_flags();

    /* Flinching is ignored while the target has superarmor or anger. */
    if (!(flags & OBJ_FLAGS_SUPERARMOR_OR_ANGER) && (hitModifier & HITMOD_FLINCH))
        object_set_flag2(OBJ_FLAG2_FLINCH);

    if (hitModifier & HITMOD_STATUS_2)
        object_set_flag2(OBJ_FLAG2_STATUS_2);

    /* No reaction bits set: nothing further to do. */
    if (!(hitModifier & HITMOD_REACTION))
        return;

    if (hitModifier & HITMOD_ALT_REACTION) {
        /* Alternate reaction: take flag 0x100 and drop the flinch flag again. */
        object_set_flag2(OBJ_FLAG2_STATUS_0x100);
        object_clear_flag2(OBJ_FLAG2_FLINCH);
        object->ContactState = 1; /* original stores this twice */
    } else if (!(object_flags() & OBJ_FLAGS_0x100040)) {
        /* Weaker reaction, skipped if the target is already in a 0x100040 state. */
        object_set_flag2(OBJ_FLAG2_STATUS_0x10);
        object->ContactState = 1;
    }
}

/* battleObject_applyHitModifierFlags_801AEB0(r5 = hit battle object, r7 = collision data) -> no outputs */
Next battleObject_applyHitModifierFlags_801AEB0(void) {
    apply_hit_modifiers(G(BattleObject, R5), G(CollisionData, R7));
    RETURN_TO_CALLER();
}

/* ── battle_applyHitModifierFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_applyHitModifierFlags(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2_battle_applyHitModifierFlags(u32 flagsToSet, u32 battleObject) {
    object_setFlag2_update(flagsToSet, G(BattleObject, battleObject));
}

/* Hit modifier bits (collision data) and the object flags they lead to */
#define HIT_MODIFIER_BIT_0        0x1
#define HIT_MODIFIER_BIT_1        0x2
#define OBJECT_FLAGS_BLOCK_BIT_0  0x220000   /* object flags that suppress modifier bit 0 */
#define OBJECT_FLAG2_FROM_BIT_0   0x4
#define OBJECT_FLAG2_FROM_BIT_1   0x2

/* Turn the final hit modifiers of the last collision into secondary flags on the battle object. */
void apply_hit_modifier_flags(BattleObject *object, CollisionData *collision) {
    u8 modifiers = collision->HitModifierFinal;
    u32 object_flags_battle_applyHitModifierFlags = call_object_getFlag_battle_applyHitModifierFlags(object);

    /* bit 0 only applies if the object has none of the blocking flags */
    if (!(object_flags_battle_applyHitModifierFlags & OBJECT_FLAGS_BLOCK_BIT_0) && (modifiers & HIT_MODIFIER_BIT_0))
        call_object_setFlag2_battle_applyHitModifierFlags(OBJECT_FLAG2_FROM_BIT_0, (uintptr_t)object);

    if (modifiers & HIT_MODIFIER_BIT_1)
        call_object_setFlag2_battle_applyHitModifierFlags(OBJECT_FLAG2_FROM_BIT_1, (uintptr_t)object);
}

/* battle_applyHitModifierFlags(r5 = battle object, r7 = collision data) */
Next battle_applyHitModifierFlags(void) {
    apply_hit_modifier_flags(G(BattleObject, R5), G(CollisionData, R7));
    RETURN_TO_CALLER();
}

/* ── ai_eventuallyRunsAIAttack_801AF44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
typedef struct { u32 paused; bool z; } call_battle_isPaused_result;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result call_battle_isPaused_ai_eventuallyRunsAIAttack_801AF44(void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result){ result.paused, result.paused == 0 };
}

typedef struct { u32 r4; BattleObject *r5; u32 r6, r7; } call_battle_spawnHitEffectAtArm_801A42E_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battle_spawnHitEffectAtArm_801A42E has no typed C interface yet */
static inline call_battle_spawnHitEffectAtArm_801A42E_result_ai_eventuallyRunsAIAttack_801AF44 call_battle_spawnHitEffectAtArm_801A42E_ai_eventuallyRunsAIAttack_801AF44(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnHitEffectAtArm_801A42E);
    return (call_battle_spawnHitEffectAtArm_801A42E_result_ai_eventuallyRunsAIAttack_801AF44){ R4, G(BattleObject, R5), R6, R7 };
}

typedef struct { u32 r4; BattleObject *r5; u32 r6, r7; } call_battle_spawnArmHitEffect_801A4A6_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battle_spawnArmHitEffect_801A4A6 has no typed C interface yet */
static inline call_battle_spawnArmHitEffect_801A4A6_result_ai_eventuallyRunsAIAttack_801AF44 call_battle_spawnArmHitEffect_801A4A6_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_spawnArmHitEffect_801A4A6);
    return (call_battle_spawnArmHitEffect_801A4A6_result_ai_eventuallyRunsAIAttack_801AF44){ R4, G(BattleObject, R5), R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_handleCollisionCrouchSlideReset_801A45C_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battle_handleCollisionCrouchSlideReset_801A45C has no typed C interface yet */
static inline call_battle_handleCollisionCrouchSlideReset_801A45C_result_ai_eventuallyRunsAIAttack_801AF44 call_battle_handleCollisionCrouchSlideReset_801A45C_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_handleCollisionCrouchSlideReset_801A45C);
    return (call_battle_handleCollisionCrouchSlideReset_801A45C_result_ai_eventuallyRunsAIAttack_801AF44){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: battle_ai_markWindBoxReady_801A506 has no typed C interface yet */
static inline void call_battle_ai_markWindBoxReady_801A506(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ai_markWindBoxReady_801A506);
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_applyDamageToPlayer_801ba12_result;
/* register form: generated wrapper: applyDamageToPlayer_801ba12 has no typed C interface yet */
static inline call_applyDamageToPlayer_801ba12_result call_applyDamageToPlayer_801ba12(u32 r5, CollisionData *r6) {
    R5 = r5;
    R6 = (u32)(uintptr_t)r6;
    GUEST_CALL(applyDamageToPlayer_801ba12);
    return (call_applyDamageToPlayer_801ba12_result){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4; } call_battleObject_clearCollisionIfHitAction_801BADE_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battleObject_clearCollisionIfHitAction_801BADE has no typed C interface yet */
static inline call_battleObject_clearCollisionIfHitAction_801BADE_result_ai_eventuallyRunsAIAttack_801AF44 call_battleObject_clearCollisionIfHitAction_801BADE_ai_eventuallyRunsAIAttack_801AF44(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_clearCollisionIfHitAction_801BADE);
    return (call_battleObject_clearCollisionIfHitAction_801BADE_result_ai_eventuallyRunsAIAttack_801AF44){ R2, R4 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct { u32 r1, r2; bool z, n; } call_object_clearFlag2_result;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result call_object_clearFlag2_ai_eventuallyRunsAIAttack_801AF44(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_ai_eventuallyRunsAIAttack_801AF44(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r1, r2; bool v; } call_object_setAttack0_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_ai_eventuallyRunsAIAttack_801AF44 call_object_setAttack0_ai_eventuallyRunsAIAttack_801AF44(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_ai_eventuallyRunsAIAttack_801AF44){ R1, R2, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_GetAIDataUnk0x48Flag_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result_ai_eventuallyRunsAIAttack_801AF44 call_GetAIDataUnk0x48Flag_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result_ai_eventuallyRunsAIAttack_801AF44){ R0, R3 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_ai_attackRushForward_result;
/* register form: generated wrapper: ai_attackRushForward has no typed C interface yet */
static inline call_ai_attackRushForward_result call_ai_attackRushForward(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_attackRushForward);
    return (call_ai_attackRushForward_result){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_ai_eventuallyRunsAIAttack_801AF44(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

typedef struct { u32 r0, r3; } call_GetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result call_GetAIData_Unk_44_Flag_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result){ R0, R3 };
}

typedef struct { u32 r3; } call_ClearAIData_Unk_44_Flag_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_ai_eventuallyRunsAIAttack_801AF44 call_ClearAIData_Unk_44_Flag_ai_eventuallyRunsAIAttack_801AF44(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_ai_eventuallyRunsAIAttack_801AF44){ R3 };
}

typedef struct { u32 r3; } call_SetAIDataUnk0x48Flag_result;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result call_SetAIDataUnk0x48Flag_ai_eventuallyRunsAIAttack_801AF44(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result){ R3 };
}

typedef struct { u32 r6, r7; } call_object_exitAttackState_result;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result call_object_exitAttackState(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result){ R6, R7 };
}

typedef struct { u32 r1; bool c, v; } call_ai_clearPwrAtkStateFromBattleObject_801011A_result;
/* register form: generated wrapper: ai_clearPwrAtkStateFromBattleObject_801011A has no typed C interface yet */
static inline call_ai_clearPwrAtkStateFromBattleObject_801011A_result call_ai_clearPwrAtkStateFromBattleObject_801011A(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearPwrAtkStateFromBattleObject_801011A);
    return (call_ai_clearPwrAtkStateFromBattleObject_801011A_result){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_battleObject_clearHitFlags_801A29A_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battleObject_clearHitFlags_801A29A has no typed C interface yet */
static inline call_battleObject_clearHitFlags_801A29A_result_ai_eventuallyRunsAIAttack_801AF44 call_battleObject_clearHitFlags_801A29A_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearHitFlags_801A29A);
    return (call_battleObject_clearHitFlags_801A29A_result_ai_eventuallyRunsAIAttack_801AF44){ R3 };
}

typedef struct { u32 r2; } call_battleObject_resetCollisionState_801A2B0_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battleObject_resetCollisionState_801A2B0 has no typed C interface yet */
static inline call_battleObject_resetCollisionState_801A2B0_result_ai_eventuallyRunsAIAttack_801AF44 call_battleObject_resetCollisionState_801A2B0_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_resetCollisionState_801A2B0);
    return (call_battleObject_resetCollisionState_801A2B0_result_ai_eventuallyRunsAIAttack_801AF44){ R2 };
}

typedef struct { u32 r3; } call_battle_object_clearFlagsAndCollisionCounter_801A284_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battle_object_clearFlagsAndCollisionCounter_801A284 has no typed C interface yet */
static inline call_battle_object_clearFlagsAndCollisionCounter_801A284_result_ai_eventuallyRunsAIAttack_801AF44 call_battle_object_clearFlagsAndCollisionCounter_801A284_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_object_clearFlagsAndCollisionCounter_801A284);
    return (call_battle_object_clearFlagsAndCollisionCounter_801A284_result_ai_eventuallyRunsAIAttack_801AF44){ R3 };
}

typedef struct { u32 r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_dispatchAIDispatchByType_80166B6_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battle_dispatchAIDispatchByType_80166B6 has no typed C interface yet */
static inline call_battle_dispatchAIDispatchByType_80166B6_result_ai_eventuallyRunsAIAttack_801AF44 call_battle_dispatchAIDispatchByType_80166B6_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchAIDispatchByType_80166B6);
    return (call_battle_dispatchAIDispatchByType_80166B6_result_ai_eventuallyRunsAIAttack_801AF44){ R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3, r4; } call_battle_object_postAction4CheckClearFlags_801BA92_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battle_object_postAction4CheckClearFlags_801BA92 has no typed C interface yet */
static inline call_battle_object_postAction4CheckClearFlags_801BA92_result_ai_eventuallyRunsAIAttack_801AF44 call_battle_object_postAction4CheckClearFlags_801BA92_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_object_postAction4CheckClearFlags_801BA92);
    return (call_battle_object_postAction4CheckClearFlags_801BA92_result_ai_eventuallyRunsAIAttack_801AF44){ R0, R3, R4 };
}

typedef struct { u32 r0, r3, r4; } call_battle_checkObjectAction6Flag_801BABE_result;
/* register form: generated wrapper: battle_checkObjectAction6Flag_801BABE has no typed C interface yet */
static inline call_battle_checkObjectAction6Flag_801BABE_result call_battle_checkObjectAction6Flag_801BABE(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkObjectAction6Flag_801BABE);
    return (call_battle_checkObjectAction6Flag_801BABE_result){ R0, R3, R4 };
}

typedef struct { u32 r3, r4, r5, r10; } call_battleObject_handleFlashingInvisTick_801A5EE_result;
/* register form: generated wrapper: battleObject_handleFlashingInvisTick_801A5EE has no typed C interface yet */
static inline call_battleObject_handleFlashingInvisTick_801A5EE_result call_battleObject_handleFlashingInvisTick_801A5EE(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_handleFlashingInvisTick_801A5EE);
    return (call_battleObject_handleFlashingInvisTick_801A5EE_result){ R3, R4, R5, R10 };
}

typedef struct { u32 r4, r5; } call_object_tickStatusEffectTimers_800E730_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: object_tickStatusEffectTimers_800E730 has no typed C interface yet */
static inline call_object_tickStatusEffectTimers_800E730_result_ai_eventuallyRunsAIAttack_801AF44 call_object_tickStatusEffectTimers_800E730_ai_eventuallyRunsAIAttack_801AF44(u32 r3, u32 r4, u32 r5) {
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(object_tickStatusEffectTimers_800E730);
    return (call_object_tickStatusEffectTimers_800E730_result_ai_eventuallyRunsAIAttack_801AF44){ R4, R5 };
}

typedef struct { u32 r4; BattleObject *r5; u32 r10; } call_battle_tickCollisionTimer_8010162_result;
/* register form: generated wrapper: battle_tickCollisionTimer_8010162 has no typed C interface yet */
static inline call_battle_tickCollisionTimer_8010162_result call_battle_tickCollisionTimer_8010162(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_tickCollisionTimer_8010162);
    return (call_battle_tickCollisionTimer_8010162_result){ R4, G(BattleObject, R5), R10 };
}

typedef struct { u32 r4, r5; } call_battle_updatePlayerAngerState_8014326_result;
/* register form: generated wrapper: battle_updatePlayerAngerState_8014326 has no typed C interface yet */
static inline call_battle_updatePlayerAngerState_8014326_result call_battle_updatePlayerAngerState_8014326(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_updatePlayerAngerState_8014326);
    return (call_battle_updatePlayerAngerState_8014326_result){ R4, R5 };
}

void nullsub_6_body(void);
/* generated wrapper: nullsub_6 calls its typed function nullsub_6_body directly (C values, no guest registers) */
static inline void call_nullsub_6(void) {
    nullsub_6_body();
}

/* register form: generated wrapper: battle_tickPoisonHpLoss_8014498 has no typed C interface yet */
static inline void call_battle_tickPoisonHpLoss_8014498(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickPoisonHpLoss_8014498);
}

/* register form: generated wrapper: battle_DecrementAllianceTimer_802E1D8 has no typed C interface yet */
static inline void call_battle_DecrementAllianceTimer_802E1D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_DecrementAllianceTimer_802E1D8);
}

typedef struct { u32 r3; bool v; } call_sprite_zeroColorShader_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_ai_eventuallyRunsAIAttack_801AF44 call_sprite_zeroColorShader_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_ai_eventuallyRunsAIAttack_801AF44){ R3, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_updateAngerTint_80143E4 has no typed C interface yet */
static inline void call_battle_updateAngerTint_80143E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_updateAngerTint_80143E4);
}

/* register form: generated wrapper: battle_applyStateSpriteColorShader_801690A has no typed C interface yet */
static inline void call_battle_applyStateSpriteColorShader_801690A_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_applyStateSpriteColorShader_801690A);
}

typedef struct { u32 r4; } call_battleObject_updateColorShader_8016860_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battleObject_updateColorShader_8016860 has no typed C interface yet */
static inline call_battleObject_updateColorShader_8016860_result_ai_eventuallyRunsAIAttack_801AF44 call_battleObject_updateColorShader_8016860_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateColorShader_8016860);
    return (call_battleObject_updateColorShader_8016860_result_ai_eventuallyRunsAIAttack_801AF44){ R4 };
}

/* register form: generated wrapper: battle_applyStatusSpriteTint_80168C8 has no typed C interface yet */
static inline void call_battle_applyStatusSpriteTint_80168C8_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_applyStatusSpriteTint_80168C8);
}

/* register form: generated wrapper: object_applyTintIfFlag16_80168F0 has no typed C interface yet */
static inline void call_object_applyTintIfFlag16_80168F0_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_applyTintIfFlag16_80168F0);
}

typedef struct { u32 r2, r4, r5, r7, r8, r9, r10, r11, r12; } call_blindVisualHandledHere_8016934_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: blindVisualHandledHere_8016934 has no typed C interface yet */
static inline call_blindVisualHandledHere_8016934_result_ai_eventuallyRunsAIAttack_801AF44 call_blindVisualHandledHere_8016934_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(blindVisualHandledHere_8016934);
    return (call_blindVisualHandledHere_8016934_result_ai_eventuallyRunsAIAttack_801AF44){ R2, R4, R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5; } call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: battleObject_applyEmotionShaderIfCounterReady_8016CA4 has no typed C interface yet */
static inline call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_result_ai_eventuallyRunsAIAttack_801AF44 call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_ai_eventuallyRunsAIAttack_801AF44(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_applyEmotionShaderIfCounterReady_8016CA4);
    return (call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_result_ai_eventuallyRunsAIAttack_801AF44){ R2, R3, R4, R5 };
}

typedef struct { u32 r3, r4; } call_battle_applyDimmerShaderTo_801728E_result;
/* register form: generated wrapper: battle_applyDimmerShaderTo_801728E has no typed C interface yet */
static inline call_battle_applyDimmerShaderTo_801728E_result call_battle_applyDimmerShaderTo_801728E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_applyDimmerShaderTo_801728E);
    return (call_battle_applyDimmerShaderTo_801728E_result){ R3, R4 };
}

typedef struct { u32 r1, r3, r5, r8, r9, r10, r11, r12; } call_RunAIAttack_result_ai_eventuallyRunsAIAttack_801AF44;
/* register form: generated wrapper: RunAIAttack has no typed C interface yet */
static inline call_RunAIAttack_result_ai_eventuallyRunsAIAttack_801AF44 call_RunAIAttack_ai_eventuallyRunsAIAttack_801AF44(u32 *r0, u32 r2, u32 r3, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = (u32)(uintptr_t)r0;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(RunAIAttack);
    return (call_RunAIAttack_result_ai_eventuallyRunsAIAttack_801AF44){ R1, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_aiPlayerUseChipAction_8017AB4_result;
/* register form: generated wrapper: battle_aiPlayerUseChipAction_8017AB4 has no typed C interface yet */
static inline call_battle_aiPlayerUseChipAction_8017AB4_result call_battle_aiPlayerUseChipAction_8017AB4(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_aiPlayerUseChipAction_8017AB4);
    return (call_battle_aiPlayerUseChipAction_8017AB4_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_ai_dispatchQueuedAttacks_8017BC0_result;
/* register form: generated wrapper: battle_ai_dispatchQueuedAttacks_8017BC0 has no typed C interface yet */
static inline call_battle_ai_dispatchQueuedAttacks_8017BC0_result call_battle_ai_dispatchQueuedAttacks_8017BC0(u32 r2, u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_ai_dispatchQueuedAttacks_8017BC0);
    return (call_battle_ai_dispatchQueuedAttacks_8017BC0_result){ R5, R8, R9, R10, R11, R12 };
}

/* Where the frame goes after the hit/status processing. */
enum {
    NEXT_DONE,          /* an attack was already handled */
    NEXT_UPDATE_SPRITE, /* refresh the sprite tints, then act */
    NEXT_RUN_AI_ATTACK  /* go straight to the AI attack */
};

/* Object pointer plus the leftover register values that later callees take. */
struct AttackContext {
    BattleObject *obj;
    u32 r2, r3, r4;
    u32 r8, r9, r11, r12;
};

/* Apply pending hits, AI requests and status effects to the object. */
static u32 process_object_state(struct AttackContext *ctx) {
    CollisionData *collision = ctx->obj->CollisionDataPtr;
    AIData *aiData = ctx->obj->AIDataPtr;

    /* while paused, only objects still in action 0 keep processing */
    if (call_battle_isPaused_ai_eventuallyRunsAIAttack_801AF44().paused != 0 && ctx->obj->CurAction != 0)
        return NEXT_UPDATE_SPRITE;

    ctx->obj = call_battle_spawnHitEffectAtArm_801A42E_ai_eventuallyRunsAIAttack_801AF44(ctx->obj).r5;
    ctx->obj = call_battle_spawnArmHitEffect_801A4A6_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj).r5;
    call_battle_handleCollisionCrouchSlideReset_801A45C_result_ai_eventuallyRunsAIAttack_801AF44 slide =
        call_battle_handleCollisionCrouchSlideReset_801A45C_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    ctx->obj = G(BattleObject, slide.r5);
    ctx->r8 = slide.r8;
    ctx->r9 = slide.r9;
    ctx->r11 = slide.r11;
    ctx->r12 = slide.r12;
    call_battle_ai_markWindBoxReady_801A506((u32)(uintptr_t)ctx->obj);
    ctx->obj = G(BattleObject, call_applyDamageToPlayer_801ba12((u32)(uintptr_t)ctx->obj, collision).r5);
    ctx->r2 = call_battleObject_clearCollisionIfHitAction_801BADE_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj, (u32)(uintptr_t)collision).r2;

    if (call_object_getFlag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj) & 0x100)
        return NEXT_UPDATE_SPRITE;

    if (call_object_getFlag2_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj) & 1) {
        call_object_clearFlag2_ai_eventuallyRunsAIAttack_801AF44(1, (u32)(uintptr_t)ctx->obj);
        call_object_setFlag1_ai_eventuallyRunsAIAttack_801AF44(1 << OBJECT_FLAGS_INVULNERABLE, (u32)(uintptr_t)ctx->obj);
        call_object_setAttack0_ai_eventuallyRunsAIAttack_801AF44(2, (u32)(uintptr_t)ctx->obj);
        return NEXT_UPDATE_SPRITE;
    }

    /* an AI attack already in progress keeps running */
    call_GetAIDataUnk0x48Flag_result_ai_eventuallyRunsAIAttack_801AF44 running = call_GetAIDataUnk0x48Flag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    ctx->r3 = running.r3;
    if (running.r0 & 0x2000)
        return NEXT_RUN_AI_ATTACK;
    running = call_GetAIDataUnk0x48Flag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    ctx->r3 = running.r3;
    if (running.r0 & 0x10000)
        return NEXT_RUN_AI_ATTACK;
    running = call_GetAIDataUnk0x48Flag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    ctx->r3 = running.r3;
    if (running.r0 & 0x20000)
        return NEXT_RUN_AI_ATTACK;
    running = call_GetAIDataUnk0x48Flag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    ctx->r3 = running.r3;
    if (running.r0 & 0x40000) {
        call_ai_attackRushForward_result rush = call_ai_attackRushForward((u32)(uintptr_t)ctx->obj);
        ctx->obj = G(BattleObject, rush.r5);
        ctx->r8 = rush.r8;
        ctx->r9 = rush.r9;
        ctx->r11 = rush.r11;
        ctx->r12 = rush.r12;
        if (rush.r0 != 0)
            return NEXT_DONE;
    }

    if (!call_battle_isTimeStop_ai_eventuallyRunsAIAttack_801AF44())
        return NEXT_UPDATE_SPRITE;

    ctx->obj->PreventAnim = 0;

    /* start a newly requested attack */
    call_GetAIData_Unk_44_Flag_result request = call_GetAIData_Unk_44_Flag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    ctx->r3 = request.r3;
    if (request.r0 & 0x8000000) {
        call_ClearAIData_Unk_44_Flag_ai_eventuallyRunsAIAttack_801AF44(0x8000000, (u32)(uintptr_t)ctx->obj);
        ctx->r3 = call_SetAIDataUnk0x48Flag_ai_eventuallyRunsAIAttack_801AF44(0x2000, (u32)(uintptr_t)ctx->obj).r3;
        ctx->r2 = call_object_setAttack0_ai_eventuallyRunsAIAttack_801AF44(0x4C, (u32)(uintptr_t)ctx->obj).r2;
        return NEXT_RUN_AI_ATTACK;
    }
    request = call_GetAIData_Unk_44_Flag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    ctx->r3 = request.r3;
    if (request.r0 & 0x40000000) {
        call_ClearAIData_Unk_44_Flag_ai_eventuallyRunsAIAttack_801AF44(0x40000000, (u32)(uintptr_t)ctx->obj);
        ctx->r3 = call_SetAIDataUnk0x48Flag_ai_eventuallyRunsAIAttack_801AF44(0x10000, (u32)(uintptr_t)ctx->obj).r3;
        ctx->r2 = call_object_setAttack0_ai_eventuallyRunsAIAttack_801AF44(0x30, (u32)(uintptr_t)ctx->obj).r2;
        return NEXT_RUN_AI_ATTACK;
    }
    request = call_GetAIData_Unk_44_Flag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    ctx->r3 = request.r3;
    if (request.r0 & 0x80000000) {
        ctx->r3 = call_ClearAIData_Unk_44_Flag_ai_eventuallyRunsAIAttack_801AF44(0x80000000, (u32)(uintptr_t)ctx->obj).r3;
        u32 nameId = ctx->obj->NameID;
        if (nameId >= 0x1AC && nameId <= 0x1C1) {
            call_SetAIDataUnk0x48Flag_ai_eventuallyRunsAIAttack_801AF44(0x40000, (u32)(uintptr_t)ctx->obj);
            call_object_exitAttackState((u32)(uintptr_t)ctx->obj, (u32)(uintptr_t)collision, (u32)(uintptr_t)aiData);
            call_ai_attackRushForward((u32)(uintptr_t)ctx->obj);
            return NEXT_DONE;
        }
    }

    /* interrupt into action 5 */
    if (call_object_getFlag2_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj) & 0x100) {
        call_object_clearFlag2_ai_eventuallyRunsAIAttack_801AF44(0x100, (u32)(uintptr_t)ctx->obj);
        if (ctx->obj->PendingStateAction == 0)
            ctx->obj->PendingStateAction = ctx->obj->CurStateActionPhaseAndPhaseInitialized;
        call_ai_clearPwrAtkStateFromBattleObject_801011A((u32)(uintptr_t)ctx->obj);
        call_battleObject_clearHitFlags_801A29A_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
        call_battleObject_resetCollisionState_801A2B0_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);

        u32 flags2 = call_object_getFlag2_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
        if (!(flags2 & 0x4000)) {
            if ((flags2 & 2) || ctx->obj->CurAction != CUR_ACTION_WAIT_ANIM)
                call_battle_object_clearFlagsAndCollisionCounter_801A284_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
        }
        call_object_clearFlag2_ai_eventuallyRunsAIAttack_801AF44(0x4000, (u32)(uintptr_t)ctx->obj);
        ctx->obj->CurAction = CUR_ACTION_HIT_REACTION;
        ctx->obj->CurPhase = 0;
        ctx->obj->MoveSubState = 0;
        return NEXT_UPDATE_SPRITE;
    }

    if (call_object_getFlag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj) & 0x100000) {
        ctx->obj->CurAction = CUR_ACTION_HIT_REACTION;
        return NEXT_UPDATE_SPRITE;
    }

    ctx->obj->MoveSubState = 0;
    bool dispatch = false;
    if (call_object_getFlag2_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj) & 0x10) {
        call_object_clearFlag2_ai_eventuallyRunsAIAttack_801AF44(0x10, (u32)(uintptr_t)ctx->obj);
        dispatch = true;
    } else if (call_object_getFlag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj) & 0x1000) {
        dispatch = true;
    }
    if (dispatch) {
        call_battle_dispatchAIDispatchByType_80166B6_result_ai_eventuallyRunsAIAttack_801AF44 byType =
            call_battle_dispatchAIDispatchByType_80166B6_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
        ctx->obj = G(BattleObject, byType.r5);
        ctx->r3 = byType.r3;
    } else {
        ctx->obj->AIType = 0;
    }

    if (call_object_getFlag2_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj) & 4) {
        call_object_clearFlag2_ai_eventuallyRunsAIAttack_801AF44(4, (u32)(uintptr_t)ctx->obj);
        call_ai_clearPwrAtkStateFromBattleObject_801011A((u32)(uintptr_t)ctx->obj);
        u32 postAction4 = call_battle_object_postAction4CheckClearFlags_801BA92_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj).r0;
        call_battle_checkObjectAction6Flag_801BABE_result action6 =
            call_battle_checkObjectAction6Flag_801BABE((u32)(uintptr_t)ctx->obj);
        ctx->r3 = action6.r3;
        u32 result = action6.r0 | postAction4;
        if (result == 0 || (result & 2))
            call_object_setAttack0_ai_eventuallyRunsAIAttack_801AF44(3, (u32)(uintptr_t)ctx->obj);
        call_object_clearFlag2_ai_eventuallyRunsAIAttack_801AF44(0x4000, (u32)(uintptr_t)ctx->obj);
    }

    /* per-frame status timers */
    call_battleObject_handleFlashingInvisTick_801A5EE_result flashing =
        call_battleObject_handleFlashingInvisTick_801A5EE(ctx->obj);
    ctx->obj = G(BattleObject, call_object_tickStatusEffectTimers_800E730_ai_eventuallyRunsAIAttack_801AF44(ctx->r3, flashing.r4, flashing.r5).r5);
    ctx->obj = call_battle_tickCollisionTimer_8010162(ctx->obj).r5;
    ctx->obj = G(BattleObject, call_battle_updatePlayerAngerState_8014326((u32)(uintptr_t)ctx->obj).r5);
    call_nullsub_6();
    call_battle_tickPoisonHpLoss_8014498((u32)(uintptr_t)ctx->obj);
    call_battle_DecrementAllianceTimer_802E1D8((u32)(uintptr_t)ctx->obj);
    return NEXT_UPDATE_SPRITE;
}

/* Rebuild the object's color shader from its current states. */
static void update_sprite_shaders(struct AttackContext *ctx) {
    call_sprite_zeroColorShader_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    call_object_clearFlag2_ai_eventuallyRunsAIAttack_801AF44(0x4000, (u32)(uintptr_t)ctx->obj);
    call_battle_updateAngerTint_80143E4((u32)(uintptr_t)ctx->obj);
    call_battle_applyStateSpriteColorShader_801690A_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    call_battleObject_updateColorShader_8016860_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    call_battle_applyStatusSpriteTint_80168C8_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    call_object_applyTintIfFlag16_80168F0_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);

    call_blindVisualHandledHere_8016934_result_ai_eventuallyRunsAIAttack_801AF44 blind =
        call_blindVisualHandledHere_8016934_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx->obj);
    ctx->r8 = blind.r8;
    ctx->r9 = blind.r9;
    ctx->r11 = blind.r11;
    ctx->r12 = blind.r12;

    call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_result_ai_eventuallyRunsAIAttack_801AF44 emotion =
        call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_ai_eventuallyRunsAIAttack_801AF44(blind.r5);
    ctx->obj = G(BattleObject, emotion.r5);
    ctx->r2 = emotion.r2;

    call_battle_applyDimmerShaderTo_801728E_result dimmer =
        call_battle_applyDimmerShaderTo_801728E((u32)(uintptr_t)ctx->obj);
    ctx->r3 = dimmer.r3;
    ctx->r4 = dimmer.r4;
}

/* One frame of an AI-controlled battle object, usually ending in its AI attack. */
static void update_ai_object(u32 *extraAttackTable, BattleObject *obj) {
    struct AttackContext ctx;
    ctx.obj = obj;

    u32 next = process_object_state(&ctx);
    if (next == NEXT_DONE)
        return;

    if (next == NEXT_UPDATE_SPRITE) {
        update_sprite_shaders(&ctx);

        if (!(call_object_getFlag_ai_eventuallyRunsAIAttack_801AF44((u32)(uintptr_t)ctx.obj) & 0x100)) {
            if (!call_battle_isPaused_ai_eventuallyRunsAIAttack_801AF44().z && ctx.obj->CurAction != 0) {
                call_battle_ai_dispatchQueuedAttacks_8017BC0(
                    ctx.r2, ctx.r4, (u32)(uintptr_t)ctx.obj, ctx.r8, ctx.r9, ctx.r11, ctx.r12);
                return;
            }
            if (!call_battle_isTimeStop_ai_eventuallyRunsAIAttack_801AF44()) {
                call_battle_aiPlayerUseChipAction_8017AB4(
                    ctx.r4, (u32)(uintptr_t)ctx.obj, ctx.r8, ctx.r9, ctx.r11, ctx.r12);
                return;
            }
        }
    }

    call_RunAIAttack_ai_eventuallyRunsAIAttack_801AF44(extraAttackTable, ctx.r2, ctx.r3, (u32)(uintptr_t)ctx.obj,
                     ctx.r8, ctx.r9, ctx.r11, ctx.r12);
}

/* ai_eventuallyRunsAIAttack_801AF44(r0 = extra AI attack jumptable, r5 = battle object) */
Next ai_eventuallyRunsAIAttack_801AF44(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    update_ai_object(G(u32, R0), G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_801B1C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline u32 call_battle_isPaused_battle_801B1C4(void) {
    return query_battle_paused().paused;
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_battle_801B1C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_battle_801B1C4;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battle_801B1C4 call_object_updateCollisionPanels_battle_801B1C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battle_801B1C4){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; bool z, n; } call_object_clearFlag2_result_battle_801B1C4;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battle_801B1C4 call_object_clearFlag2_battle_801B1C4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battle_801B1C4){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_801B1C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_battle_801B1C4;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battle_801B1C4 call_object_setFlag1_battle_801B1C4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battle_801B1C4){ R1, R2 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnHitEffectAtArm_801A42E_result;
/* register form: generated wrapper: battle_spawnHitEffectAtArm_801A42E has no typed C interface yet */
static inline call_battle_spawnHitEffectAtArm_801A42E_result call_battle_spawnHitEffectAtArm_801A42E(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnHitEffectAtArm_801A42E);
    return (call_battle_spawnHitEffectAtArm_801A42E_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnArmHitEffect_801A4A6_result;
/* register form: generated wrapper: battle_spawnArmHitEffect_801A4A6 has no typed C interface yet */
static inline call_battle_spawnArmHitEffect_801A4A6_result call_battle_spawnArmHitEffect_801A4A6(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_spawnArmHitEffect_801A4A6);
    return (call_battle_spawnArmHitEffect_801A4A6_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_handleCollisionCrouchSlideReset_801A45C_result;
/* register form: generated wrapper: battle_handleCollisionCrouchSlideReset_801A45C has no typed C interface yet */
static inline call_battle_handleCollisionCrouchSlideReset_801A45C_result call_battle_handleCollisionCrouchSlideReset_801A45C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_handleCollisionCrouchSlideReset_801A45C);
    return (call_battle_handleCollisionCrouchSlideReset_801A45C_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4; } call_battleObject_clearCollisionIfHitAction_801BADE_result;
/* register form: generated wrapper: battleObject_clearCollisionIfHitAction_801BADE has no typed C interface yet */
static inline call_battleObject_clearCollisionIfHitAction_801BADE_result call_battleObject_clearCollisionIfHitAction_801BADE(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_clearCollisionIfHitAction_801BADE);
    return (call_battleObject_clearCollisionIfHitAction_801BADE_result){ R2, R4 };
}

typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result call_sprite_forceWhitePalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result){ R1, R2, R3 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_801B1C4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r3; } call_battle_resetFlashingInvisTimer_801A67E_result;
/* register form: generated wrapper: battle_resetFlashingInvisTimer_801A67E has no typed C interface yet */
static inline call_battle_resetFlashingInvisTimer_801A67E_result call_battle_resetFlashingInvisTimer_801A67E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetFlashingInvisTimer_801A67E);
    return (call_battle_resetFlashingInvisTimer_801A67E_result){ R3 };
}

typedef struct { u32 r1, r4; bool c, v; } call_object_subtractHP_result;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result call_object_subtractHP(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result){ R1, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5; } call_battleObject_killIfBubbleFlag_801B9BC_result;
/* register form: generated wrapper: battleObject_killIfBubbleFlag_801B9BC has no typed C interface yet */
static inline call_battleObject_killIfBubbleFlag_801B9BC_result call_battleObject_killIfBubbleFlag_801B9BC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_killIfBubbleFlag_801B9BC);
    return (call_battleObject_killIfBubbleFlag_801B9BC_result){ R5 };
}

typedef struct { u32 r2; } call_object_setFlag2_result_battle_801B1C4;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_battle_801B1C4 call_object_setFlag2_battle_801B1C4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_battle_801B1C4){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6; } call_battleObject_onCollision_801A200_result;
/* register form: generated wrapper: battleObject_onCollision_801A200 has no typed C interface yet */
static inline call_battleObject_onCollision_801A200_result call_battleObject_onCollision_801A200(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_onCollision_801A200);
    return (call_battleObject_onCollision_801A200_result){ R2, R3, R4, R5, R6 };
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_801B1C4(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

typedef struct { u32 r3; } call_battleObject_clearHitFlags_801A29A_result;
/* register form: generated wrapper: battleObject_clearHitFlags_801A29A has no typed C interface yet */
static inline call_battleObject_clearHitFlags_801A29A_result call_battleObject_clearHitFlags_801A29A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearHitFlags_801A29A);
    return (call_battleObject_clearHitFlags_801A29A_result){ R3 };
}

typedef struct { u32 r2; } call_battleObject_resetCollisionState_801A2B0_result;
/* register form: generated wrapper: battleObject_resetCollisionState_801A2B0 has no typed C interface yet */
static inline call_battleObject_resetCollisionState_801A2B0_result call_battleObject_resetCollisionState_801A2B0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_resetCollisionState_801A2B0);
    return (call_battleObject_resetCollisionState_801A2B0_result){ R2 };
}

typedef struct { u32 r4; } call_battle_object_postAction4CheckClearFlags_801BA92_result;
/* register form: generated wrapper: battle_object_postAction4CheckClearFlags_801BA92 has no typed C interface yet */
static inline call_battle_object_postAction4CheckClearFlags_801BA92_result call_battle_object_postAction4CheckClearFlags_801BA92(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_object_postAction4CheckClearFlags_801BA92);
    return (call_battle_object_postAction4CheckClearFlags_801BA92_result){ R4 };
}

typedef struct { u32 r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_dispatchAIDispatchByType_80166B6_result;
/* register form: generated wrapper: battle_dispatchAIDispatchByType_80166B6 has no typed C interface yet */
static inline call_battle_dispatchAIDispatchByType_80166B6_result call_battle_dispatchAIDispatchByType_80166B6(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchAIDispatchByType_80166B6);
    return (call_battle_dispatchAIDispatchByType_80166B6_result){ R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_object_clearFlag_result_battle_801B1C4;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_battle_801B1C4 call_object_clearFlag_battle_801B1C4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_battle_801B1C4){ R2 };
}

typedef struct { u32 r4, r5; } call_object_tickStatusEffectTimers_800E730_result;
/* register form: generated wrapper: object_tickStatusEffectTimers_800E730 has no typed C interface yet */
static inline call_object_tickStatusEffectTimers_800E730_result call_object_tickStatusEffectTimers_800E730(u32 r3, u32 r4, u32 r5) {
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(object_tickStatusEffectTimers_800E730);
    return (call_object_tickStatusEffectTimers_800E730_result){ R4, R5 };
}

typedef struct { u32 r3; bool v; } call_sprite_zeroColorShader_result;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result call_sprite_zeroColorShader(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result){ R3, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_applyStateSpriteColorShader_801690A has no typed C interface yet */
static inline void call_battle_applyStateSpriteColorShader_801690A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_applyStateSpriteColorShader_801690A);
}

typedef struct { u32 r4; } call_battleObject_updateColorShader_8016860_result;
/* register form: generated wrapper: battleObject_updateColorShader_8016860 has no typed C interface yet */
static inline call_battleObject_updateColorShader_8016860_result call_battleObject_updateColorShader_8016860(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateColorShader_8016860);
    return (call_battleObject_updateColorShader_8016860_result){ R4 };
}

/* register form: generated wrapper: battle_applyStatusSpriteTint_80168C8 has no typed C interface yet */
static inline void call_battle_applyStatusSpriteTint_80168C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_applyStatusSpriteTint_80168C8);
}

/* register form: generated wrapper: object_applyTintIfFlag16_80168F0 has no typed C interface yet */
static inline void call_object_applyTintIfFlag16_80168F0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_applyTintIfFlag16_80168F0);
}

typedef struct { u32 r2, r4, r5, r7, r8, r9, r10, r11, r12; } call_blindVisualHandledHere_8016934_result;
/* register form: generated wrapper: blindVisualHandledHere_8016934 has no typed C interface yet */
static inline call_blindVisualHandledHere_8016934_result call_blindVisualHandledHere_8016934(u32 r5) {
    R5 = r5;
    GUEST_CALL(blindVisualHandledHere_8016934);
    return (call_blindVisualHandledHere_8016934_result){ R2, R4, R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5; } call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_result;
/* register form: generated wrapper: battleObject_applyEmotionShaderIfCounterReady_8016CA4 has no typed C interface yet */
static inline call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_result call_battleObject_applyEmotionShaderIfCounterReady_8016CA4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_applyEmotionShaderIfCounterReady_8016CA4);
    return (call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_result){ R2, R3, R4, R5 };
}

typedef struct { u32 r1, r3, r4, r5, r8, r9, r10, r11, r12; } call_RunAIAttack_result;
/* register form: generated wrapper: RunAIAttack has no typed C interface yet */
static inline call_RunAIAttack_result call_RunAIAttack(u32 *r0, u32 r2, u32 r3, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = (u32)(uintptr_t)r0;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(RunAIAttack);
    return (call_RunAIAttack_result){ R1, R3, R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r3, r4; } call_stepBattleObjectWobble_8016BFC_result;
/* register form: generated wrapper: stepBattleObjectWobble_8016BFC has no typed C interface yet */
static inline call_stepBattleObjectWobble_8016BFC_result call_stepBattleObjectWobble_8016BFC(u32 r5) {
    R5 = r5;
    GUEST_CALL(stepBattleObjectWobble_8016BFC);
    return (call_stepBattleObjectWobble_8016BFC_result){ R1, R3, R4 };
}

#define FLAGS2_UNK_BIT_00   OBJECT_FLAGS_2_UNK_BIT_00
#define FLAGS2_UNK_BIT_04   OBJECT_FLAGS_2_UNK_BIT_04
#define FLAGS2_UNK_BIT_08   (1u << 8)
#define FLAGS2_UNK_BIT_14   (1u << 14)
#define FLAG_DEAD_BIT       (1u << 8)
#define FLAG_FLASHING_BIT   (1u << 9)
#define FLAG_SLIDING_BIT    (1u << 12)
#define FLAG_IMMOBILIZED_BIT (1u << 0x14)

/* Put the object into action 2 (hit/stun) with phase reset. */
static void enter_action2(BattleObject *obj) {
    obj->CurAction = CUR_ACTION_ENTER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Apply collision results: damage, death check, state transitions, AI dispatch and
 * status timers. Always continues into the common visual tail afterwards. */
static void process_collision(BattleObject *obj, CollisionData *coll_addr) {
    CollisionData *coll = coll_addr;
    u32 r3, r4;
    bool dies = false;

    call_battle_spawnHitEffectAtArm_801A42E(obj);
    call_battle_spawnArmHitEffect_801A4A6((u32)(uintptr_t)obj);
    call_battle_handleCollisionCrouchSlideReset_801A45C((u32)(uintptr_t)obj);
    call_battleObject_clearCollisionIfHitAction_801BADE((u32)(uintptr_t)obj, (u32)(uintptr_t)coll_addr);

    u32 finalDamage = coll->FinalDamage;
    if (finalDamage != 0) {
        call_sprite_forceWhitePalette_result w = call_sprite_forceWhitePalette((u32)(uintptr_t)obj);
        call_PlaySoundEffect_battle_801B1C4(SOUND_HIT_6D, w.r2);
        call_battle_resetFlashingInvisTimer_801A67E((u32)(uintptr_t)obj);
        if (call_object_subtractHP(finalDamage, (u32)(uintptr_t)obj).r1 == 0)
            dies = true;
    }
    if (!dies) {
        call_object_subtractHP(coll->PanelDamage6, (u32)(uintptr_t)obj);
        call_battleObject_killIfBubbleFlag_801B9BC((u32)(uintptr_t)obj);
        if (obj->HP == 0)
            dies = true;
    }
    if (dies)
        call_object_setFlag2_battle_801B1C4(1, (u32)(uintptr_t)obj);

    call_battleObject_onCollision_801A200_result oc = call_battleObject_onCollision_801A200((u32)(uintptr_t)obj);
    r3 = oc.r3;
    r4 = oc.r4;

    if (call_object_getFlag_battle_801B1C4((u32)(uintptr_t)obj) & FLAG_DEAD_BIT)
        return;

    if (call_object_getFlag2_battle_801B1C4((u32)(uintptr_t)obj) & FLAGS2_UNK_BIT_00) {
        call_object_clearFlag2_battle_801B1C4(FLAGS2_UNK_BIT_00, (u32)(uintptr_t)obj);
        call_object_setFlag1_battle_801B1C4(1u << OBJECT_FLAGS_INVULNERABLE, (u32)(uintptr_t)obj);
        enter_action2(obj);
        return;
    }

    if (!call_battle_isTimeStop_battle_801B1C4())
        return;

    obj->PreventAnim = 0;

    if (call_object_getFlag2_battle_801B1C4((u32)(uintptr_t)obj) & FLAGS2_UNK_BIT_08) {
        call_object_clearFlag2_battle_801B1C4(FLAGS2_UNK_BIT_08, (u32)(uintptr_t)obj);
        call_battleObject_clearHitFlags_801A29A((u32)(uintptr_t)obj);
        call_battleObject_resetCollisionState_801A2B0((u32)(uintptr_t)obj);
        call_battle_object_postAction4CheckClearFlags_801BA92((u32)(uintptr_t)obj);
        if (obj->PendingStateAction == 0)
            obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
        obj->CurAction = CUR_ACTION_HIT_REACTION;
        obj->CurPhase = 0;
        obj->MoveSubState = 0;
        return;
    }

    if (call_object_getFlag_battle_801B1C4((u32)(uintptr_t)obj) & FLAG_IMMOBILIZED_BIT) {
        obj->CurAction = CUR_ACTION_HIT_REACTION;
        return;
    }

    obj->MoveSubState = 0;

    if (call_object_getFlag2_battle_801B1C4((u32)(uintptr_t)obj) & FLAGS2_UNK_BIT_04) {
        call_object_clearFlag2_battle_801B1C4(FLAGS2_UNK_BIT_04, (u32)(uintptr_t)obj);
        call_battle_dispatchAIDispatchByType_80166B6_result d = call_battle_dispatchAIDispatchByType_80166B6((u32)(uintptr_t)obj);
        r3 = d.r3;
        r4 = d.r4;
    } else if (call_object_getFlag_battle_801B1C4((u32)(uintptr_t)obj) & FLAG_SLIDING_BIT) {
        call_battle_dispatchAIDispatchByType_80166B6_result d = call_battle_dispatchAIDispatchByType_80166B6((u32)(uintptr_t)obj);
        r3 = d.r3;
        r4 = d.r4;
    } else {
        obj->AIType = 0;
    }

    /* Flashing/invisibility countdown */
    u32 timer = coll->FlashingInvisTimer;
    bool keepFlashing = false;
    if (timer != 0) {
        timer -= 1;
        coll->FlashingInvisTimer = timer;
        keepFlashing = (timer != 0);
    }
    if (keepFlashing)
        call_object_setFlag1_battle_801B1C4(FLAG_FLASHING_BIT, (u32)(uintptr_t)obj);
    else
        call_object_clearFlag_battle_801B1C4(OBJECT_FLAGS_FLASHING | OBJECT_FLAGS_INVIS, (u32)(uintptr_t)obj);

    call_object_tickStatusEffectTimers_800E730(r3, r4, (u32)(uintptr_t)obj);
}

/* Per-frame update of a battle object: collision handling, then color/tint
 * effects and the object's AI attack (or wobble during time stop).
 * Returns the value the original leaves in r1. */
static u32 battle_object_update_r1(u32 *aiAttackTable, BattleObject *obj) {
    CollisionData *coll = obj->CollisionDataPtr;
    bool collide = false;

    if (call_battle_isPaused_battle_801B1C4() != 0) {
        if (call_object_getFlag2_battle_801B1C4((u32)(uintptr_t)obj) & OBJECT_FLAGS_2_DO_UPDATE_COLLISION_PANELS) {
            call_object_updateCollisionPanels_battle_801B1C4((u32)(uintptr_t)obj);
            call_object_clearFlag2_battle_801B1C4(OBJECT_FLAGS_2_DO_UPDATE_COLLISION_PANELS, (u32)(uintptr_t)obj);
        }
        if (obj->CurAction == 0) {
            collide = true;
        } else if (call_object_getFlag_battle_801B1C4((u32)(uintptr_t)obj) & (OBJECT_FLAGS_UNK_30 | OBJECT_FLAGS_DEAD)) {
            /* skip straight to visuals */
        } else if (call_object_getFlag2_battle_801B1C4((u32)(uintptr_t)obj) & OBJECT_FLAGS_2_UNK_BIT_15) {
            call_object_clearFlag2_battle_801B1C4(OBJECT_FLAGS_2_UNK_BIT_15, (u32)(uintptr_t)obj);
            call_object_setFlag1_battle_801B1C4(OBJECT_FLAGS_UNK_30 | OBJECT_FLAGS_DEAD, (u32)(uintptr_t)obj);
            enter_action2(obj);
        } else {
            return OBJECT_FLAGS_2_UNK_BIT_15; /* r1 still holds the tested bit */
        }
    } else {
        collide = true;
    }

    if (collide)
        process_collision(obj, coll);

    /* Common visual tail */
    call_sprite_zeroColorShader((u32)(uintptr_t)obj);
    call_object_clearFlag2_battle_801B1C4(FLAGS2_UNK_BIT_14, (u32)(uintptr_t)obj);
    call_battle_applyStateSpriteColorShader_801690A((u32)(uintptr_t)obj);
    call_battleObject_updateColorShader_8016860((u32)(uintptr_t)obj);
    call_battle_applyStatusSpriteTint_80168C8((u32)(uintptr_t)obj);
    call_object_applyTintIfFlag16_80168F0((u32)(uintptr_t)obj);
    call_blindVisualHandledHere_8016934_result bv = call_blindVisualHandledHere_8016934((u32)(uintptr_t)obj);
    call_battleObject_applyEmotionShaderIfCounterReady_8016CA4_result em =
        call_battleObject_applyEmotionShaderIfCounterReady_8016CA4((u32)(uintptr_t)obj);

    if ((call_object_getFlag_battle_801B1C4((u32)(uintptr_t)obj) & FLAG_DEAD_BIT) || call_battle_isTimeStop_battle_801B1C4()) {
        return call_RunAIAttack(aiAttackTable, em.r2, em.r3, em.r5,
                                bv.r8, bv.r9, bv.r11, bv.r12).r1;
    } else {
        return call_stepBattleObjectWobble_8016BFC((u32)(uintptr_t)obj).r1;
    }
}

/* Entry used by other files that call the update directly. */
static void battle_object_update(u32 *aiAttackTable, BattleObject *obj) {
    battle_object_update_r1(aiAttackTable, obj);
}

/* battle_801B1C4(r0 = AI attack jump table, r5 = battle object) -> r1
 * r6 and r7 are pushed/popped by the original, so restore them. */
Next battle_801B1C4(void) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    R1 = battle_object_update_r1(G(u32, R0), G(BattleObject, R5));
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchActionHandler_801B394 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battleObject_dispatchActionHandler_801B394 call_sprite_forceWhitePalette_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battleObject_dispatchActionHandler_801B394){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_dispatchActionHandler_801B394 call_PlaySoundEffect_battleObject_dispatchActionHandler_801B394(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_dispatchActionHandler_801B394){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r4; bool c, v; } call_object_subtractHP_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_battleObject_dispatchActionHandler_801B394 call_object_subtractHP_battleObject_dispatchActionHandler_801B394(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_battleObject_dispatchActionHandler_801B394){ R1, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct { u32 r2; } call_object_setFlag2_result;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result call_object_setFlag2_battleObject_dispatchActionHandler_801B394(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result){ R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r1, r2; } call_object_clearFlag2_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battleObject_dispatchActionHandler_801B394 call_object_clearFlag2_battleObject_dispatchActionHandler_801B394(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battleObject_dispatchActionHandler_801B394){ R1, R2 };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result call_object_setFlag1_battleObject_dispatchActionHandler_801B394(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result){ R1, R2 };
}

typedef struct { u32 r1, r4, r5, r8, r9, r10, r11, r12; } call_battle_runAnimHandler_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline call_battle_runAnimHandler_result_battleObject_dispatchActionHandler_801B394 call_battle_runAnimHandler_battleObject_dispatchActionHandler_801B394(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runAnimHandler);
    return (call_battle_runAnimHandler_result_battleObject_dispatchActionHandler_801B394){ R1, R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r4, r5, r8, r9, r10, r11, r12; } call_object_stepAnim_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline call_object_stepAnim_result_battleObject_dispatchActionHandler_801B394 call_object_stepAnim_battleObject_dispatchActionHandler_801B394(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
    return (call_object_stepAnim_result_battleObject_dispatchActionHandler_801B394){ R1, R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop_battleObject_dispatchActionHandler_801B394(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r4, r5; } call_battle_shakeRenderCoords_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline call_battle_shakeRenderCoords_result_battleObject_dispatchActionHandler_801B394 call_battle_shakeRenderCoords_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
    return (call_battle_shakeRenderCoords_result_battleObject_dispatchActionHandler_801B394){ R1, R4, R5 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_zeroColorShader_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_battleObject_dispatchActionHandler_801B394 call_sprite_zeroColorShader_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_battleObject_dispatchActionHandler_801B394){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4; BattleObject *r5; u32 r6; bool v; } call_hideSummonsWhenBlind_80181F6_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline call_hideSummonsWhenBlind_80181F6_result_battleObject_dispatchActionHandler_801B394 call_hideSummonsWhenBlind_80181F6_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
    return (call_hideSummonsWhenBlind_80181F6_result_battleObject_dispatchActionHandler_801B394){ R2, R4, G(BattleObject, R5), R6, OVERFLOW_FLAG() };
}

/* register form: Action handlers receive the collision and AI pointers in
 * callee-saved registers, which the dispatcher's caller expects restored. */
static void call_battle_action(u32 handler, u32 table, u32 offset,
                               u32 collision, u32 ai) {
    R0 = handler;
    R1 = table;
    R6 = collision;
    R7 = ai;
    SET_FLAGS_NZ(offset);
    GUEST_CALL_ADDR(handler);
}

/* register form: the game functions called below inherit the collision and AI
 * pointers in r6/r7 without taking them as arguments, and may leave r6 as it is
 * for the action handler to read. */
static void hold_battle_pointers(u32 collision, u32 ai) {
    R6 = collision;
    R7 = ai;
}

static void dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4,
                                   BattleObject *object, u32 arg8, u32 arg9,
                                   u32 arg11, u32 arg12) {
    const u32 invulnerable = 1u << OBJECT_FLAGS_INVULNERABLE;
    CollisionData *collision = object->CollisionDataPtr;
    AIData *ai = object->AIDataPtr;
    hold_battle_pointers((uintptr_t)collision, (uintptr_t)ai);
    u16 damage = collision->FinalDamage;
    bool defeated = false;

    /* Flash white and apply pending collision damage. */
    if (damage != 0) {
        call_sprite_forceWhitePalette_result_battleObject_dispatchActionHandler_801B394 flash =
            call_sprite_forceWhitePalette_battleObject_dispatchActionHandler_801B394((uintptr_t)object);
        call_PlaySoundEffect_result_battleObject_dispatchActionHandler_801B394 sound =
            call_PlaySoundEffect_battleObject_dispatchActionHandler_801B394(SOUND_UNK_85, flash.r2);
        call_object_subtractHP_result_battleObject_dispatchActionHandler_801B394 hp =
            call_object_subtractHP_battleObject_dispatchActionHandler_801B394(damage, (uintptr_t)object);

        arg2 = sound.r2;
        arg3 = flash.r3;
        arg4 = hp.r4;
        defeated = hp.r1 == 0;
    }

    if (!defeated) {
        if (collision->FlagsFromCollision & 0x0C800002) {
            object->HP = 0;
            defeated = true;
        } else {
            defeated = (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0x8000) != 0 ||
                       object->HP == 0;
        }
    }

    if (defeated)
        arg2 = call_object_setFlag2_battleObject_dispatchActionHandler_801B394(1, (uintptr_t)object).r2;

    if (!(call_object_getFlag_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & invulnerable)) {
        if (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 1) {
            /* Begin the defeat action at its first phase. */
            call_object_clearFlag2_battleObject_dispatchActionHandler_801B394(1, (uintptr_t)object);
            call_object_setFlag1_battleObject_dispatchActionHandler_801B394(invulnerable, (uintptr_t)object);
            object->CurAction = CUR_ACTION_ENTER;
            object->CurPhaseAndPhaseInitialized = 0;
        } else {
            /* Some status effects replace normal action processing. */
            bool runHandler = (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0xC00) != 0;
            if (runHandler)
                object->PreventAnim = 0;

            if (runHandler || (call_object_getFlag_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & A_LCDControl)) {
                call_battle_runAnimHandler_battleObject_dispatchActionHandler_801B394(arg2, arg3, arg4, (uintptr_t)object,
                                           (uintptr_t)collision, (uintptr_t)ai, arg8, arg9,
                                           arg11, arg12);
                return;
            }

            bool stepAnim = (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0x3000) != 0;
            if (stepAnim)
                object->PreventAnim = 0;

            if (stepAnim || (call_object_getFlag_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0x30000000)) {
                call_object_stepAnim_battleObject_dispatchActionHandler_801B394(arg2, arg3, arg4, (uintptr_t)object,
                                     (uintptr_t)collision, (uintptr_t)ai, arg8, arg9,
                                     arg11, arg12);
                return;
            }

            if (!call_battle_isTimeStop_battleObject_dispatchActionHandler_801B394().z) {
                if (object->CurAction != 0) {
                    call_battle_shakeRenderCoords_battleObject_dispatchActionHandler_801B394((uintptr_t)object);
                    return;
                }
            } else {
                object->PreventAnim = 0;

                if (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0x100) {
                    call_object_clearFlag2_battleObject_dispatchActionHandler_801B394(0x100, (uintptr_t)object);

                    /* Save the interrupted action unless one is already pending. */
                    if (object->PendingStateAction == 0) {
                        u32 state = object->CurStateActionPhaseAndPhaseInitialized;
                        object->PendingStateAction = state;
                    }

                    object->CurAction = CUR_ACTION_HIT_REACTION;
                    object->CurPhase = 0;
                    object->MoveSubState = 0;
                } else if (call_object_getFlag_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & (1u << 20)) {
                    object->CurAction = CUR_ACTION_HIT_REACTION;
                } else {
                    object->MoveSubState = 0;
                }
            }
        }
    }

    call_sprite_zeroColorShader_battleObject_dispatchActionHandler_801B394((uintptr_t)object);
    call_hideSummonsWhenBlind_80181F6_result_battleObject_dispatchActionHandler_801B394 visibility =
        call_hideSummonsWhenBlind_80181F6_battleObject_dispatchActionHandler_801B394((uintptr_t)object);

    u32 offset = (u32)visibility.r5->CurAction * 4u;
    u32 handler = LD32(table + offset);
    call_battle_action(handler, table, offset, visibility.r6, (uintptr_t)ai);
}

Next battleObject_dispatchActionHandler_801B394(void) {
    u32 savedCollision = R6;
    u32 savedAI = R7;
    dispatch_battle_action(R0, R2, R3, R4, G(BattleObject, R5), R8, R9, R11, R12);
    R6 = savedCollision;
    R7 = savedAI;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickStateAndDispatchAction_801B4D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_sub_801B4D4;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_sub_801B4D4 call_sprite_forceWhitePalette_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_sub_801B4D4){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_801B4D4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_801B4D4 call_PlaySoundEffect_sub_801B4D4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_801B4D4){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r4; bool c, v; } call_object_subtractHP_result_sub_801B4D4;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_sub_801B4D4 call_object_subtractHP_sub_801B4D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_sub_801B4D4){ R1, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct { u32 r2; } call_object_setFlag2_result_sub_801B4D4;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_sub_801B4D4 call_object_setFlag2_sub_801B4D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_sub_801B4D4){ R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r1, r2; } call_object_clearFlag2_result_sub_801B4D4;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_sub_801B4D4 call_object_clearFlag2_sub_801B4D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_sub_801B4D4){ R1, R2 };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_801B4D4;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_801B4D4 call_object_setFlag1_sub_801B4D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_801B4D4){ R1, R2 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_battle_runAnimHandler_result_sub_801B4D4;
/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline call_battle_runAnimHandler_result_sub_801B4D4 call_battle_runAnimHandler_sub_801B4D4(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runAnimHandler);
    return (call_battle_runAnimHandler_result_sub_801B4D4){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_object_stepAnim_result_sub_801B4D4;
/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline call_object_stepAnim_result_sub_801B4D4 call_object_stepAnim_sub_801B4D4(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
    return (call_object_stepAnim_result_sub_801B4D4){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result_sub_801B4D4;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_sub_801B4D4 call_battle_isTimeStop_sub_801B4D4(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_sub_801B4D4){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5; } call_battle_shakeRenderCoords_result_sub_801B4D4;
/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline call_battle_shakeRenderCoords_result_sub_801B4D4 call_battle_shakeRenderCoords_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
    return (call_battle_shakeRenderCoords_result_sub_801B4D4){ R4, R5 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_zeroColorShader_result_sub_801B4D4;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_sub_801B4D4 call_sprite_zeroColorShader_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_sub_801B4D4){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4; BattleObject *r5; u32 r6; bool v; } call_hideSummonsWhenBlind_80181F6_result_sub_801B4D4;
/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline call_hideSummonsWhenBlind_80181F6_result_sub_801B4D4 call_hideSummonsWhenBlind_80181F6_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
    return (call_hideSummonsWhenBlind_80181F6_result_sub_801B4D4){ R2, R4, G(BattleObject, R5), R6, OVERFLOW_FLAG() };
}

#define COLLISION_PENDING_DAMAGE   0x80        /* halfword in the collision data */
#define COLLISION_HIT_MASK         0x0C800002  /* collision results that raise flag2 bit 0 */

#define FLAG2_DELETION_PENDING     0x1
#define FLAG2_REACTION             0x100
#define FLAG2_NO_DELETION          0x8000
#define FLAG2_ANIM_HANDLER_MASK    0xC00
#define FLAG2_STEP_ANIM_MASK       0x3000

#define FLAG_SKIP_REACTIONS        0x100
#define FLAG_FORCE_ACTION_5_sub_801B4D4        0x100000
#define FLAG_STEP_ANIM_MASK        0x30000000

/* register form: the state handler is reached through a jump table and expects
 * the collision data in r6 and the AI data in r7. */
static void call_state_handler(u32 handler, u32 table, u32 collision, u32 aiData) {
    R0 = handler;
    R1 = table;
    R6 = collision;
    R7 = aiData;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of a battle object: apply pending damage, mark it for deletion,
 * handle reactions, then either only animate it or run the handler of its current
 * action from stateTable.
 * r2, r3, r4, r8, r9, r11 and r12 are carried along for the animation routines. */
static void update_object_state(u32 *stateTable, BattleObject *object, u32 r2, u32 r3, u32 r4,
                                u32 r8, u32 r9, u32 r11, u32 r12) {
    CollisionData *collision = G(CollisionData, G(BattleObject, object)->CollisionDataPtr);
    AIData *aiData = G(AIData, G(BattleObject, object)->AIDataPtr);
    u32 damage = collision->FinalDamage;
    bool checkDeletion = true;
    bool markForDeletion = false;

    if (damage != 0) {
        /* flash white, play the hit sound and take the damage */
        call_sprite_forceWhitePalette_result_sub_801B4D4 flash = call_sprite_forceWhitePalette_sub_801B4D4((u32)(uintptr_t)object);
        call_PlaySoundEffect_result_sub_801B4D4 sound = call_PlaySoundEffect_sub_801B4D4(SOUND_UNK_85, flash.r2);
        r2 = sound.r2;
        r3 = sound.r3;
        r4 = sound.r4;

        call_object_subtractHP_result_sub_801B4D4 hp = call_object_subtractHP_sub_801B4D4(damage, (u32)(uintptr_t)object);
        r4 = hp.r4;
        if (hp.r1 == 0) {
            markForDeletion = true;
            checkDeletion = false;
        }
    }

    if (checkDeletion) {
        if (collision->FlagsFromCollision & COLLISION_HIT_MASK)
            markForDeletion = true;
        else if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_NO_DELETION)
            markForDeletion = true;
        else if (object->HP == 0)
            markForDeletion = true;
    }

    if (markForDeletion)
        r2 = call_object_setFlag2_sub_801B4D4(FLAG2_DELETION_PENDING, (u32)(uintptr_t)object).r2;

    if (!(call_object_getFlag_sub_801B4D4((u32)(uintptr_t)object) & FLAG_SKIP_REACTIONS)) {
        if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_DELETION_PENDING) {
            /* switch to action 2 and become invulnerable */
            call_object_clearFlag2_sub_801B4D4(FLAG2_DELETION_PENDING, (u32)(uintptr_t)object);
            call_object_setFlag1_sub_801B4D4(1 << OBJECT_FLAGS_INVULNERABLE, (u32)(uintptr_t)object);
            object->CurAction = CUR_ACTION_ENTER;
            object->CurPhaseAndPhaseInitialized = 0;
        } else {
            /* some flags only let the animation play this frame */
            bool runAnimHandler = false;
            bool stepAnim = false;

            if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_ANIM_HANDLER_MASK) {
                object->PreventAnim = 0;
                runAnimHandler = true;
            } else if (call_object_getFlag_sub_801B4D4((u32)(uintptr_t)object) & A_LCDControl) { /* address used as a bit mask */
                runAnimHandler = true;
            }
            if (runAnimHandler) {
                call_battle_runAnimHandler_sub_801B4D4(r2, r3, r4, (u32)(uintptr_t)object, (uintptr_t)collision, (uintptr_t)aiData, r8, r9, r11, r12);
                return;
            }

            if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_STEP_ANIM_MASK) {
                object->PreventAnim = 0;
                stepAnim = true;
            } else if (call_object_getFlag_sub_801B4D4((u32)(uintptr_t)object) & FLAG_STEP_ANIM_MASK) {
                stepAnim = true;
            }
            if (stepAnim) {
                call_object_stepAnim_sub_801B4D4(r2, r3, r4, (u32)(uintptr_t)object, (uintptr_t)collision, (uintptr_t)aiData, r8, r9, r11, r12);
                return;
            }

            if (!call_battle_isTimeStop_sub_801B4D4().z) {
                /* time is stopped: objects past action 0 only shake */
                if (object->CurAction != 0) {
                    call_battle_shakeRenderCoords_sub_801B4D4((u32)(uintptr_t)object);
                    return;
                }
            } else {
                object->PreventAnim = 0;
                if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_REACTION) {
                    /* switch to action 5, remembering the interrupted state */
                    call_object_clearFlag2_sub_801B4D4(FLAG2_REACTION, (u32)(uintptr_t)object);
                    if (object->PendingStateAction == 0) {
                        object->PendingStateAction = object->CurStateActionPhaseAndPhaseInitialized;
                    }
                    object->CurAction = CUR_ACTION_HIT_REACTION;
                    object->CurPhase = 0;
                    object->MoveSubState = 0;
                } else if (call_object_getFlag_sub_801B4D4((u32)(uintptr_t)object) & FLAG_FORCE_ACTION_5_sub_801B4D4) {
                    object->CurAction = CUR_ACTION_HIT_REACTION;
                } else {
                    object->MoveSubState = 0;
                }
            }
        }
    }

    /* run the handler for the current action */
    call_sprite_zeroColorShader_sub_801B4D4((u32)(uintptr_t)object);
    object = call_hideSummonsWhenBlind_80181F6_sub_801B4D4((u32)(uintptr_t)object).r5;
    u32 action = object->CurAction;
    call_state_handler(stateTable[action], (u32)(uintptr_t)stateTable, (uintptr_t)collision, (uintptr_t)aiData);
}

/* battleObject_tickStateAndDispatchAction_801B4D4(r0 = action handler table, r5 = battle object) */
Next battleObject_tickStateAndDispatchAction_801B4D4(void) {
    u32 savedR6 = R6, savedR7 = R7;
    update_object_state(G(u32, R0), G(BattleObject, R5), R2, R3, R4, R8, R9, R11, R12);
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_updateAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_object_updateAction;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_object_updateAction call_sprite_forceWhitePalette_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_object_updateAction){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_updateAction;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_updateAction call_PlaySoundEffect_object_updateAction(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_updateAction){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r4; bool c, v; } call_object_subtractHP_result_object_updateAction;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_object_updateAction call_object_subtractHP_object_updateAction(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_object_updateAction){ R1, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct { u32 r2; } call_object_setFlag2_result_object_updateAction;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_object_updateAction call_object_setFlag2_object_updateAction(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_object_updateAction){ R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r1, r2; } call_object_clearFlag2_result_object_updateAction;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_object_updateAction call_object_clearFlag2_object_updateAction(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_object_updateAction){ R1, R2 };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_object_updateAction;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_object_updateAction call_object_setFlag1_object_updateAction(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_object_updateAction){ R1, R2 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_runAnimHandler_result_object_updateAction;
/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline call_battle_runAnimHandler_result_object_updateAction call_battle_runAnimHandler_object_updateAction(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runAnimHandler);
    return (call_battle_runAnimHandler_result_object_updateAction){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_object_stepAnim_result_object_updateAction;
/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline call_object_stepAnim_result_object_updateAction call_object_stepAnim_object_updateAction(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
    return (call_object_stepAnim_result_object_updateAction){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result_object_updateAction;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_object_updateAction call_battle_isTimeStop_object_updateAction(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_object_updateAction){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5; } call_battle_shakeRenderCoords_result_object_updateAction;
/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline call_battle_shakeRenderCoords_result_object_updateAction call_battle_shakeRenderCoords_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
    return (call_battle_shakeRenderCoords_result_object_updateAction){ R5 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_zeroColorShader_result_object_updateAction;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_object_updateAction call_sprite_zeroColorShader_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_object_updateAction){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6; bool v; } call_hideSummonsWhenBlind_80181F6_result_object_updateAction;
/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline call_hideSummonsWhenBlind_80181F6_result_object_updateAction call_hideSummonsWhenBlind_80181F6_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
    return (call_hideSummonsWhenBlind_80181F6_result_object_updateAction){ R2, R4, R5, R6, OVERFLOW_FLAG() };
}

#define oCollisionData_DamageTaken 0x80   /* halfword: damage dealt to the object this frame */

#define COLLISION_FLAGS_INSTANT_DELETE 0x800002
#define FLAG2_DELETE_NOW               0x8000   /* object is deleted whatever its HP */
#define FLAG2_DELETED                  0x1
#define FLAG2_ANIM_HANDLER             0xC00
#define FLAG2_STEP_ANIM_object_updateAction                0x3000
#define FLAG2_PENDING_STATE            0x100
#define FLAG_SKIP_UPDATE               0x100
#define FLAG_STEP_ANIM_object_updateAction                 0x30000000
#define FLAG_FORCE_ACTION_5_object_updateAction            (1 << 20)

/* Registers the animation routines take that this function only passes along. */
typedef struct {
    u32 r2, r3, r4, r8, r9, r11, r12;
} AnimRegs;

/* Call the object's handler for its current action (collision data in r6, AI data in r7). */
static void run_action_handler(u32 handler, u32 table, u32 collision, u32 aiData) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    R6 = collision;
    R7 = aiData;
    GUEST_CALL_ADDR(handler);
}

/* Apply this frame's damage and mark the object as deleted if that finished it off. */
static void apply_damage(BattleObject *obj, CollisionData *collision, AnimRegs *regs) {
    u32 damage = collision->FinalDamage;
    bool deleted = false;

    if (damage != 0) {
        call_sprite_forceWhitePalette_result_object_updateAction palette = call_sprite_forceWhitePalette_object_updateAction((uintptr_t)obj);
        call_PlaySoundEffect_result_object_updateAction sound = call_PlaySoundEffect_object_updateAction(SOUND_UNK_85, palette.r2);
        regs->r2 = sound.r2;
        regs->r3 = sound.r3;
        if (call_object_subtractHP_object_updateAction(damage, (uintptr_t)obj).r1 == 0)
            deleted = true;
    }

    if (!deleted) {
        if (collision->FlagsFromCollision & COLLISION_FLAGS_INSTANT_DELETE) {
            obj->HP = 0;
            deleted = true;
        } else if ((call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_DELETE_NOW)
                   || obj->HP == 0) {
            deleted = true;
        }
    }

    if (deleted)
        regs->r2 = call_object_setFlag2_object_updateAction(FLAG2_DELETED, (uintptr_t)obj).r2;
}

static void run_anim_handler(u32 obj, u32 collision, u32 aiData, const AnimRegs *regs) {
    call_battle_runAnimHandler_object_updateAction(regs->r2, regs->r3, regs->r4, obj, collision, aiData,
                               regs->r8, regs->r9, regs->r11, regs->r12);
}

static void step_anim(u32 obj, u32 collision, u32 aiData, const AnimRegs *regs) {
    call_object_stepAnim_object_updateAction(regs->r2, regs->r3, regs->r4, obj, collision, aiData,
                         regs->r8, regs->r9, regs->r11, regs->r12);
}

/* Handle status effects for a live object.
 * Returns false if the action handler must not run this frame. */
static bool update_state(BattleObject *obj, u32 collision, u32 aiData, const AnimRegs *regs) {
    /* Some statuses only animate the object. */
    if (call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_ANIM_HANDLER) {
        obj->PreventAnim = 0;
        run_anim_handler((uintptr_t)obj, collision, aiData, (AnimRegs *)regs);
        return false;
    }
    if (call_object_getFlag_object_updateAction((uintptr_t)obj) & A_LCDControl) {
        run_anim_handler((uintptr_t)obj, collision, aiData, (AnimRegs *)regs);
        return false;
    }
    if (call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_STEP_ANIM_object_updateAction) {
        obj->PreventAnim = 0;
        step_anim((uintptr_t)obj, collision, aiData, (AnimRegs *)regs);
        return false;
    }
    if (call_object_getFlag_object_updateAction((uintptr_t)obj) & FLAG_STEP_ANIM_object_updateAction) {
        step_anim((uintptr_t)obj, collision, aiData, (AnimRegs *)regs);
        return false;
    }

    /* During time stop, objects in action 0 still run; others just shake. */
    if (!call_battle_isTimeStop_object_updateAction().z) {
        if (obj->CurAction == 0)
            return true;
        call_battle_shakeRenderCoords_object_updateAction((uintptr_t)obj);
        return false;
    }

    obj->PreventAnim = 0;
    if (call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_PENDING_STATE) {
        call_object_clearFlag2_object_updateAction(FLAG2_PENDING_STATE, (uintptr_t)obj);
        /* Remember the interrupted state unless one is already pending. */
        if (obj->PendingStateAction == 0)
            obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
        obj->CurAction = CUR_ACTION_HIT_REACTION;
        obj->CurPhase = 0;
        obj->MoveSubState = 0;
    } else if (call_object_getFlag_object_updateAction((uintptr_t)obj) & FLAG_FORCE_ACTION_5_object_updateAction) {
        obj->CurAction = CUR_ACTION_HIT_REACTION;
    } else {
        obj->MoveSubState = 0;
    }
    return true;
}

/* Per-frame update of a battle object: damage, deletion, status effects,
 * then the handler for its current action from actionTable. */
static void update_action(u32 *actionTable, BattleObject *obj, AnimRegs regs) {
    CollisionData *collision = obj->CollisionDataPtr;
    AIData *aiData = obj->AIDataPtr;

    apply_damage(obj, collision, &regs);

    if (!(call_object_getFlag_object_updateAction((uintptr_t)obj) & FLAG_SKIP_UPDATE)) {
        if (call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_DELETED) {
            /* Switch to action 2, invulnerable from now on. */
            call_object_clearFlag2_object_updateAction(FLAG2_DELETED, (uintptr_t)obj);
            call_object_setFlag1_object_updateAction(1 << OBJECT_FLAGS_INVULNERABLE, (uintptr_t)obj);
            obj->CurAction = CUR_ACTION_ENTER;
            obj->CurPhaseAndPhaseInitialized = 0;
        } else if (!update_state(obj, (uintptr_t)collision, (uintptr_t)aiData, &regs)) {
            return;
        }
    }

    call_sprite_zeroColorShader_object_updateAction((uintptr_t)obj);
    call_hideSummonsWhenBlind_80181F6_object_updateAction((uintptr_t)obj);

    u32 action = obj->CurAction;
    run_action_handler(actionTable[action], (u32)(uintptr_t)actionTable, (uintptr_t)collision, (uintptr_t)aiData);
}

/* object_updateAction(r0 = action handler table, r5 = battle object) */
Next object_updateAction(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    update_action(G(u32, R0), G(BattleObject, R5), (AnimRegs){ R2, R3, R4, R8, R9, R11, R12 });
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_801B750 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_sub_801B750;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_sub_801B750 call_sprite_forceWhitePalette_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_sub_801B750){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4; BattleObject *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_sub_801B750;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_801B750 call_PlaySoundEffect_sub_801B750(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_801B750){ R2, R3, R4, G(BattleObject, R5), R6, R7, R10 };
}

typedef struct { u32 r1, r4; bool c, v; } call_object_subtractHP_result_sub_801B750;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_sub_801B750 call_object_subtractHP_sub_801B750(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_sub_801B750){ R1, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct { u32 r2; } call_object_setFlag2_result_sub_801B750;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_sub_801B750 call_object_setFlag2_sub_801B750(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_sub_801B750){ R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r1, r2; } call_object_clearFlag2_result_sub_801B750;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_sub_801B750 call_object_clearFlag2_sub_801B750(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_sub_801B750){ R1, R2 };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_801B750;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_801B750 call_object_setFlag1_sub_801B750(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_801B750){ R1, R2 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_runAnimHandler_result_sub_801B750;
/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline call_battle_runAnimHandler_result_sub_801B750 call_battle_runAnimHandler_sub_801B750(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runAnimHandler);
    return (call_battle_runAnimHandler_result_sub_801B750){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_object_stepAnim_result_sub_801B750;
/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline call_object_stepAnim_result_sub_801B750 call_object_stepAnim_sub_801B750(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
    return (call_object_stepAnim_result_sub_801B750){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { bool z, n; } call_battle_isTimeStop_result_sub_801B750;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_sub_801B750 call_battle_isTimeStop_sub_801B750(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_sub_801B750){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5; } call_battle_shakeRenderCoords_result_sub_801B750;
/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline call_battle_shakeRenderCoords_result_sub_801B750 call_battle_shakeRenderCoords_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
    return (call_battle_shakeRenderCoords_result_sub_801B750){ R5 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_zeroColorShader_result_sub_801B750;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_sub_801B750 call_sprite_zeroColorShader_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_sub_801B750){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4; BattleObject *r5; u32 r6; bool v; } call_hideSummonsWhenBlind_80181F6_result_sub_801B750;
/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline call_hideSummonsWhenBlind_80181F6_result_sub_801B750 call_hideSummonsWhenBlind_80181F6_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
    return (call_hideSummonsWhenBlind_80181F6_result_sub_801B750){ R2, R4, G(BattleObject, R5), R6, OVERFLOW_FLAG() };
}

/* sub_801B750: per-frame update of one battle object's state machine.
 * Local names follow the guest registers they mirror (obj = r5, coll = r6,
 * ai = r7, r2..r4) so that every wrapper call sees the value the original
 * has in that register at that point. The adapter restores r4, r6 and r7,
 * which the original pops at exit. */

/* Hit check (801B778..801B794): true when flags2 should get bit 0 set.
 * Zeroes HP when the collision flags report a hit. */
static bool object_damage_check(BattleObject *obj, CollisionData *coll) {
    if ((coll->FlagsFromCollision & 0xC800002u) != 0) {
        obj->HP = 0;
        return true;
    }
    if ((call_object_getFlag2_sub_801B750((uintptr_t)obj) & 0x8000u) != 0)
        return true;
    return obj->HP == 0;
}

/* Calls the action handler at code address `handler` with r1 = the table it came from. */
static void call_action_handler_sub_801B750(u32 handler, u32 table_base) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_base;
    GUEST_CALL_ADDR(handler);
}

/* Final branch (801B858): zero the color shader, hide summons when blind,
 * then run the handler for CurAction. hideSummons returns r5, which the
 * original uses for the CurAction load. */
static void run_current_action(u32 *table_base, u32 obj) {
    call_sprite_zeroColorShader_sub_801B750(obj);
    call_hideSummonsWhenBlind_80181F6_result_sub_801B750 hide = call_hideSummonsWhenBlind_80181F6_sub_801B750(obj);
    u32 action = hide.r5->CurAction;
    call_action_handler_sub_801B750(table_base[action], (u32)(uintptr_t)table_base);
}

static void update_battle_object(u32 *table_base, BattleObject *obj, u32 r2, u32 r3, u32 r4,
                                 u32 r8, u32 r9, u32 r11, u32 r12) {
    CollisionData *coll = G(CollisionData, G(BattleObject, obj)->CollisionDataPtr);
    u32 ai = (uintptr_t)obj->AIDataPtr;
    u32 damage = coll->FinalDamage;
    bool set_flag2;
    u32 flags1, flags2;

    /* Damage taken this frame: flash white, play the sound, subtract HP.
     * The callees return the registers they leave behind, which the
     * rest of the function uses. */
    if (damage != 0) {
        call_sprite_forceWhitePalette_result_sub_801B750 white = call_sprite_forceWhitePalette_sub_801B750((u32)(uintptr_t)obj);
        call_PlaySoundEffect_result_sub_801B750 snd = call_PlaySoundEffect_sub_801B750(SOUND_UNK_85, white.r2);
        r2 = snd.r2;
        r3 = snd.r3;
        r4 = snd.r4;
        obj = snd.r5;
        ai = snd.r7;

        call_object_subtractHP_result_sub_801B750 sub = call_object_subtractHP_sub_801B750(damage, (u32)(uintptr_t)obj);
        r4 = sub.r4;
        set_flag2 = (sub.r1 == 0) || object_damage_check(obj, coll);
    } else {
        set_flag2 = object_damage_check(obj, coll);
    }

    if (set_flag2)
        r2 = call_object_setFlag2_sub_801B750(1, (u32)(uintptr_t)obj).r2;

    /* Flag bit 8 set: run the current action directly. */
    flags1 = call_object_getFlag_sub_801B750((u32)(uintptr_t)obj);
    if ((flags1 & 0x100) != 0) {
        run_current_action(table_base, (u32)(uintptr_t)obj);
        return;
    }

    /* Flag bit 0 set: enter the invulnerable action (action 2). */
    flags2 = call_object_getFlag2_sub_801B750((u32)(uintptr_t)obj);
    if ((flags2 & 1) != 0) {
        call_object_clearFlag2_sub_801B750(1, (u32)(uintptr_t)obj);
        call_object_setFlag1_sub_801B750(1u << OBJECT_FLAGS_INVULNERABLE, (u32)(uintptr_t)obj);
        obj->CurAction = CUR_ACTION_ENTER;
        obj->CurPhaseAndPhaseInitialized = 0;
        run_current_action(table_base, (u32)(uintptr_t)obj);
        return;
    }

    /* Animation selection. */
    if ((flags2 & 0xC00) != 0) {
        obj->PreventAnim = 0;
        call_battle_runAnimHandler_sub_801B750(r2, r3, r4, (u32)(uintptr_t)obj, (u32)(uintptr_t)coll, ai, r8, r9, r11, r12);
        return;
    }
    if ((flags1 & A_LCDControl) != 0) {
        call_battle_runAnimHandler_sub_801B750(r2, r3, r4, (u32)(uintptr_t)obj, (u32)(uintptr_t)coll, ai, r8, r9, r11, r12);
        return;
    }
    if ((flags2 & 0x3000) != 0) {
        obj->PreventAnim = 0;
        call_object_stepAnim_sub_801B750(r2, r3, r4, (u32)(uintptr_t)obj, (u32)(uintptr_t)coll, ai, r8, r9, r11, r12);
        return;
    }
    if ((flags1 & 0x30000000) != 0) {
        call_object_stepAnim_sub_801B750(r2, r3, r4, (u32)(uintptr_t)obj, (u32)(uintptr_t)coll, ai, r8, r9, r11, r12);
        return;
    }

    /* Time running: shake the render coords instead of idling. */
    if (!call_battle_isTimeStop_sub_801B750().z) {
        call_battle_shakeRenderCoords_sub_801B750((u32)(uintptr_t)obj);
        return;
    }

    /* Idle path: clear PreventAnim and settle the object's action state. */
    obj->PreventAnim = 0;
    flags2 = call_object_getFlag2_sub_801B750((u32)(uintptr_t)obj);
    if ((flags2 & 0x100) != 0) {
        call_object_clearFlag2_sub_801B750(0x100, (u32)(uintptr_t)obj);
        if (obj->PendingStateAction == 0)
            obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
        obj->CurAction = CUR_ACTION_HIT_REACTION;
        obj->CurPhase = 0;
        obj->MoveSubState = 0;
    } else if ((call_object_getFlag_sub_801B750((u32)(uintptr_t)obj) & (1u << 20)) != 0) {
        obj->CurAction = CUR_ACTION_HIT_REACTION;
    } else {
        obj->MoveSubState = 0;
    }
    run_current_action(table_base, (u32)(uintptr_t)obj);
}

Next sub_801B750(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    update_battle_object(G(u32, R0), G(BattleObject, R5), R2, R3, R4, R8, R9, R11, R12);
    /* The original pops r4, r6 and r7 at exit. */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurActionState_801B878 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battleObject_runCurActionState_801B878 call_sprite_forceWhitePalette_battleObject_runCurActionState_801B878(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battleObject_runCurActionState_801B878){ R1, R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_runCurActionState_801B878 call_PlaySoundEffect_battleObject_runCurActionState_801B878(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_runCurActionState_801B878){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r4; bool c, v; } call_object_subtractHP_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_battleObject_runCurActionState_801B878 call_object_subtractHP_battleObject_runCurActionState_801B878(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_battleObject_runCurActionState_801B878){ R1, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_battleObject_runCurActionState_801B878(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct { u32 r2; } call_object_setFlag2_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_battleObject_runCurActionState_801B878 call_object_setFlag2_battleObject_runCurActionState_801B878(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_battleObject_runCurActionState_801B878){ R2 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_runCurActionState_801B878(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r1, r2; } call_object_clearFlag2_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battleObject_runCurActionState_801B878 call_object_clearFlag2_battleObject_runCurActionState_801B878(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battleObject_runCurActionState_801B878){ R1, R2 };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battleObject_runCurActionState_801B878 call_object_setFlag1_battleObject_runCurActionState_801B878(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battleObject_runCurActionState_801B878){ R1, R2 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_battle_runAnimHandler_result;
/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline call_battle_runAnimHandler_result call_battle_runAnimHandler(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runAnimHandler);
    return (call_battle_runAnimHandler_result){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_object_stepAnim_result;
/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline call_object_stepAnim_result call_object_stepAnim(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
    return (call_object_stepAnim_result){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_runCurActionState_801B878 call_battle_isTimeStop_battleObject_runCurActionState_801B878(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_runCurActionState_801B878){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5; } call_battle_shakeRenderCoords_result;
/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline call_battle_shakeRenderCoords_result call_battle_shakeRenderCoords(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
    return (call_battle_shakeRenderCoords_result){ R4, R5 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_zeroColorShader_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_battleObject_runCurActionState_801B878 call_sprite_zeroColorShader_battleObject_runCurActionState_801B878(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_battleObject_runCurActionState_801B878){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6; bool v; } call_hideSummonsWhenBlind_80181F6_result;
/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline call_hideSummonsWhenBlind_80181F6_result call_hideSummonsWhenBlind_80181F6(u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
    return (call_hideSummonsWhenBlind_80181F6_result){ R2, R4, R5, R6, OVERFLOW_FLAG() };
}

#define OFF_COLLISION_PENDING_DAMAGE 0x80        /* halfword: damage waiting to be applied */
#define COLLISION_FLAGS_DELETE_MASK  0x0C800002  /* hit types that delete the object outright */
#define FLAG2_FORCE_DELETE           0x8000
#define FLAG2_START_ACTION_2         0x1
#define FLAG2_RUN_ANIM_HANDLER       0x0C00
#define FLAG2_STEP_ANIM              0x3000
#define FLAG2_START_ACTION_5         0x100
#define FLAG_SKIP_STATUS_CHECKS      0x100
#define FLAG_STEP_ANIM               0x30000000
#define FLAG_FORCE_ACTION_5          0x100000

/* Call the object's handler for its current action, through the action jump table. */
static void call_action_handler(u32 handler, u32 table, u32 collision, u32 ai) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    R6 = collision;
    R7 = ai;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of a battle object: apply pending damage, mark it for deletion if it died,
 * handle status flags, then run either an animation-only update or the current action's handler.
 * r2, r3, r4, r8, r9, r11, r12 are only carried along to the callees that take them. */
static void run_cur_action_state(u32 *actionTable, u32 r2, u32 r3, u32 r4, BattleObject *obj,
                                 u32 r8, u32 r9, u32 r11, u32 r12) {
    CollisionData *collision = obj->CollisionDataPtr;
    AIData *ai = obj->AIDataPtr;
    bool diedFromDamage = false;
    bool deleted;

    /* Apply damage taken this frame: flash white, play the hit sound, subtract HP. */
    u32 damage = collision->FinalDamage;
    if (damage != 0) {
        call_sprite_forceWhitePalette_result_battleObject_runCurActionState_801B878 palette = call_sprite_forceWhitePalette_battleObject_runCurActionState_801B878((uintptr_t)obj);
        call_PlaySoundEffect_result_battleObject_runCurActionState_801B878 sound = call_PlaySoundEffect_battleObject_runCurActionState_801B878(SOUND_UNK_85, palette.r2);
        call_object_subtractHP_result_battleObject_runCurActionState_801B878 hp = call_object_subtractHP_battleObject_runCurActionState_801B878(damage, (uintptr_t)obj);
        r2 = sound.r2;
        r3 = sound.r3;
        r4 = hp.r4;
        diedFromDamage = hp.r1 == 0;
    }

    /* Decide whether the object is to be deleted. */
    if (diedFromDamage) {
        deleted = true;
    } else if ((collision->FlagsFromCollision & COLLISION_FLAGS_DELETE_MASK) != 0
               && obj->ExtraWord64 == 0) {
        obj->HP = 0;
        deleted = true;
    } else {
        deleted = (call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG2_FORCE_DELETE) != 0
                  || obj->HP == 0;
    }
    if (deleted)
        r2 = call_object_setFlag2_battleObject_runCurActionState_801B878(1, (uintptr_t)obj).r2;

    if ((call_object_getFlag_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG_SKIP_STATUS_CHECKS) == 0) {
        if ((call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG2_START_ACTION_2) != 0) {
            /* switch to action 2, invulnerable */
            call_object_clearFlag2_battleObject_runCurActionState_801B878(FLAG2_START_ACTION_2, (uintptr_t)obj);
            r2 = call_object_setFlag1_battleObject_runCurActionState_801B878(1 << OBJECT_FLAGS_INVULNERABLE, (uintptr_t)obj).r2;
            obj->CurAction = CUR_ACTION_ENTER;
            obj->CurPhaseAndPhaseInitialized = 0;
        } else {
            /* statuses that only run the animation handler */
            bool runAnimHandler = false;
            if ((call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG2_RUN_ANIM_HANDLER) != 0) {
                obj->PreventAnim = 0;
                runAnimHandler = true;
            } else if ((call_object_getFlag_battleObject_runCurActionState_801B878((uintptr_t)obj) & A_LCDControl) != 0) { /* flag 0x04000000 */
                runAnimHandler = true;
            }
            if (runAnimHandler) {
                call_battle_runAnimHandler(r2, r3, r4, (uintptr_t)obj, (uintptr_t)collision, (uintptr_t)ai, r8, r9, r11, r12);
                return;
            }

            /* statuses that only step the animation */
            bool stepAnim = false;
            if ((call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG2_STEP_ANIM) != 0) {
                obj->PreventAnim = 0;
                stepAnim = true;
            } else if ((call_object_getFlag_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG_STEP_ANIM) != 0) {
                stepAnim = true;
            }
            if (stepAnim) {
                call_object_stepAnim(r2, r3, r4, (uintptr_t)obj, (uintptr_t)collision, (uintptr_t)ai, r8, r9, r11, r12);
                return;
            }

            if (!call_battle_isTimeStop_battleObject_runCurActionState_801B878().z) {
                /* time is stopped: only objects in action 0 keep running their handler */
                if (obj->CurAction != 0) {
                    call_battle_shakeRenderCoords((uintptr_t)obj);
                    return;
                }
            } else {
                obj->PreventAnim = 0;
                if ((call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG2_START_ACTION_5) != 0) {
                    /* switch to action 5, remembering what to resume */
                    r2 = call_object_clearFlag2_battleObject_runCurActionState_801B878(FLAG2_START_ACTION_5, (uintptr_t)obj).r2;
                    if (obj->PendingStateAction == 0)
                        obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
                    obj->CurAction = CUR_ACTION_HIT_REACTION;
                    obj->CurPhase = 0;
                    obj->MoveSubState = 0;
                } else if ((call_object_getFlag_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG_FORCE_ACTION_5) != 0) {
                    obj->CurAction = CUR_ACTION_HIT_REACTION;
                } else {
                    obj->MoveSubState = 0;
                }
            }
        }
    }

    /* Run the handler for the current action. */
    call_sprite_zeroColorShader_battleObject_runCurActionState_801B878((uintptr_t)obj);
    call_hideSummonsWhenBlind_80181F6((uintptr_t)obj);
    u32 action = obj->CurAction;
    call_action_handler(actionTable[action], (u32)(uintptr_t)actionTable, (uintptr_t)collision, (uintptr_t)ai);
}

/* battleObject_runCurActionState_801B878(r0 = action jump table, r5 = battle object) */
Next battleObject_runCurActionState_801B878(void) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    run_cur_action_state(G(u32, R0), R2, R3, R4, G(BattleObject, R5), R8, R9, R11, R12);
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_killIfBubbleFlag_801B9BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_killIfBubbleFlag_801B9BC(BattleObject *object) {
    return object_read_flags(object);
}

/* Kills the object (HP = 0) when its bubble source has flag 0x100 set,
 * but only while its AI data has DisableCounterDecrement == 1.
 * Returns the object pointer unchanged. */
u32 battleObject_killIfBubbleFlag(BattleObject *object) {
    AIData *aiData = object->AIDataPtr;
    if (aiData == 0)
        return (uintptr_t)object;
    if (aiData->DisableCounterDecrement != 1)
        return (uintptr_t)object;
    BattleObject *bubbleSource = G(BattleObject, aiData->BubbleSourceObjectPtr);
    if (bubbleSource == 0)
        return (uintptr_t)object;
    u32 flags = call_object_getFlag_battleObject_killIfBubbleFlag_801B9BC(bubbleSource);
    if ((flags & 0x100) == 0)
        return (uintptr_t)object;
    object->HP = 0;
    return (uintptr_t)object;
}

/* battleObject_killIfBubbleFlag_801B9BC(r5 = object) -> r5 */
Next battleObject_killIfBubbleFlag_801B9BC(void) {
    R5 = battleObject_killIfBubbleFlag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
