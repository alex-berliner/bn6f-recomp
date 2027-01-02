/*
 * battle/object_basics.c
 * Panel and pixel coordinates, directions, HP changes, movement checks, status timers and counter timing of
 * battle objects.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── convertBattleObjectXYToPanelXY_800E24C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_convertXYToPanelXY_800E258_result;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result call_convertXYToPanelXY_800E258(u32 r0, u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result){result.column, result.row};
}

/* Panel (column, row) coordinates on the battle field. */

/* Converts a battle object's pixel X/Y position to panel X/Y.
 * The header declares X and Y as 16-bit members, but this function reads the full
 * 32-bit word starting at each one, so the member addresses are read as words.
 * Plain member reads would drop the upper halves. The header's X/Y types are worth
 * reviewing. */
PanelXY_convertBattleObjectXYToPanelXY_800E24C convert_battle_object_to_panel_xy(const BattleObject *obj) {
    u32 x = *(const u32 *)&obj->X;
    u32 y = *(const u32 *)&obj->YFraction;
    call_convertXYToPanelXY_800E258_result converted = call_convertXYToPanelXY_800E258(x, y);
    PanelXY_convertBattleObjectXYToPanelXY_800E24C panel = {converted.panel_x, converted.panel_y};
    return panel;
}

/* convertBattleObjectXYToPanelXY_800E24C: r5 = battle object -> r0 = panel X, r1 = panel Y.
 * r5 is preserved. */
Next convertBattleObjectXYToPanelXY_800E24C(void) {
    PanelXY_convertBattleObjectXYToPanelXY_800E24C panel = convert_battle_object_to_panel_xy(G(BattleObject, R5));
    R0 = panel.panel_x;
    R1 = panel.panel_y;
    RETURN_TO_CALLER();
}

/* ── convertXYToPanelXY_800E258 ── */
#define PANEL_WIDTH  0x28
#define PANEL_HEIGHT 0x18
#define PANEL_BIAS_X 0xA0 /* shifts world X so that it divides into panel columns */
#define PANEL_BIAS_Y 0x20 /* shifts world Y so that it divides into panel rows */

/* A panel position, plus the unsigned size of the row quotient that the BIOS division also yields. */

/* Convert a 16.16 fixed-point field position into battle panel coordinates. */
PanelConversion convert_position(s32 x, s32 y) {
    PanelConversion result;

    result.panel.column = bios_divide((x >> 16) + PANEL_BIAS_X, PANEL_WIDTH).quotient;

    BiosDivision row_division = bios_divide((y >> 16) + PANEL_BIAS_Y, PANEL_HEIGHT);
    result.panel.row = row_division.quotient;
    result.row_magnitude = row_division.magnitude;
    return result;
}

/* The panel column and row under a 16.16 fixed-point field position. */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y) {
    return convert_position(x, y).panel;
}

/* convertXYToPanelXY_800E258(r0 = X, r1 = Y) -> r0 = panel column, r1 = panel row, r3 = row magnitude */
Next convertXYToPanelXY_800E258(void) {
    PanelConversion result = convert_position((s32)R0, (s32)R1);
    R0 = result.panel.column;
    R1 = result.panel.row;
    R3 = result.row_magnitude;
    SET_FLAGS_ADD(R1, 0);
    RETURN_TO_CALLER();
}

/* ── object_getCoordinatesForPanels ── */
/* Panel-to-screen coordinate conversion.
 * A panel column is scaled by 40 px and a row by 24 px. Each result is a
 * 16.16 fixed-point position offset by the screen origin (X -140 px, Y -20 px). */
#define PANEL_STRIDE_X 0x28
#define PANEL_STRIDE_Y 0x18
#define PANEL_X_ORIGIN 0xFF740000u /* -140 px, 16.16 */

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row) {
    /* The original sign-extends the low byte of each argument. */
    s32 col = (s8)column;
    s32 rowIndex = (s8)row;
    PanelPos_object_getCoordinatesForPanels pos;

    pos.x = ((col * PANEL_STRIDE_X) << 16) + PANEL_X_ORIGIN;
    pos.yOffset = (rowIndex * PANEL_STRIDE_Y) << 16;
    pos.y = pos.yOffset + PANEL_Y_ORIGIN;
    return pos;
}

/* object_getCoordinatesForPanels(r0 = column, r1 = row) -> r0 = x, r1 = y, r2 = Y origin */
Next object_getCoordinatesForPanels(void) {
    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(R0, R1);
    R0 = pos.x;
    R1 = pos.y;
    R2 = PANEL_Y_ORIGIN;
    SET_FLAGS_ADD(pos.yOffset, PANEL_Y_ORIGIN); /* the final ADDS sets nz, c, v */
    RETURN_TO_CALLER();
}

/* ── object_setCoordinatesFromPanels ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);

/* Put the object at the centre of the panel it is on. */
void set_coordinates_from_panels(BattleObject *battleObject) {
    PanelPos_object_getCoordinatesForPanels position =
        panel_to_screen_coords(battleObject->PanelX, battleObject->PanelY);
    battleObject->XCoord = position.x;
    battleObject->YCoord = position.y;
}

/* object_setCoordinatesFromPanels(r5 = battle object) -> r0, r1 = the new coordinates, r2 */
Next object_setCoordinatesFromPanels(void) {
    BattleObject *object = G(BattleObject, R5);
    set_coordinates_from_panels(object);
    R0 = object->XCoord;
    R1 = object->YCoord;
    R2 = PANEL_Y_ORIGIN;
    RETURN_TO_CALLER();
}

/* ── object_setPanelsFromCoordinates ── */
PanelConversion convert_position(s32 x, s32 y);

/* object_setPanelsFromCoordinates: 0800E2AC-0800E2C0 THUMB.
 * Reads the object's position, converts X and Y to panel coordinates and stores
 * them in PanelX/PanelY. Also reports the Z position it read and the panel.
 * row_magnitude is set from the last position_to_panel call. */
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude) {
    ObjectPanelUpdate update;
    s32 x = obj->XCoord;
    s32 y = obj->YCoord;

    /* Z is read but takes no part in the conversion. */
    update.z = obj->ZCoord;
    PanelConversion panel_conversion = convert_position(x, y);
    *row_magnitude = panel_conversion.row_magnitude;
    update.panel = panel_conversion.panel;

    obj->PanelX = update.panel.column;
    obj->PanelY = update.panel.row;

    return update;
}

/* The same for callers that do not need row_magnitude. */
ObjectPanelUpdate update_object_panels(BattleObject *obj) {
    u32 row_magnitude = 0;
    return update_object_panels_with_row_magnitude(obj, &row_magnitude);
}

/* Recompute the object's PanelX/PanelY; returns the object's Z position. */
u32 set_panels_from_object(BattleObject *obj) {
    u32 row_magnitude = 0;
    return update_object_panels_with_row_magnitude(obj, &row_magnitude).z;
}

/* object_setPanelsFromCoordinates: r5 = object -> panel X/Y stored, r0/r1 = panel column/row,
 * r2 = object's Z, flags as the panel conversion leaves them, returns to caller */
Next object_setPanelsFromCoordinates(void) {
    ObjectPanelUpdate update = update_object_panels_with_row_magnitude(G(BattleObject, R5), &R3);
    R0 = update.panel.column;
    R1 = update.panel.row;
    R2 = update.z;
    SET_FLAGS_ADD(R1, 0);
    RETURN_TO_CALLER();
}

/* ── object_getEnemyDirection ── */
/* object_getEnemyDirection (0800E2C0): returns +1 for the player side and -1 for the enemy side.
 * Computes 1 - 2*alliance. The original's final NEG is an RSBS from 0, so N/Z/C/V come from
 * 0 - operand, where operand = 2*alliance - 1 and the result is its negation. */

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 operand = (alliance << 1) - 1;
    DirectionResult result;
    result.direction = 0 - operand;
    result.operand = operand;
    return result;
}

/* object_getEnemyDirection(r5 = object) -> r0 = direction; sets C and V as the final NEG does */
Next object_getEnemyDirection(void) {
    DirectionResult d = get_alliance_direction_object_getEnemyDirection(G(BattleObject, R5));
    R0 = d.direction;
    SET_FLAGS_CMP((u32)0, d.operand);
    RETURN_TO_CALLER();
}

/* ── object_getAllianceDirection ── */
/* Returns 2*alliance - 1. The original negates this value to get the direction. */
u32 alliance_direction_offset(u32 alliance) {
    return (alliance << 1) - 1;
}

/* object_getAllianceDirection(r0 = alliance) -> r0 = -(2*alliance - 1).
 * Flags come from the final NEG, which is the same as CMP 0, offset. */
Next object_getAllianceDirection(void) {
    u32 offset = alliance_direction_offset(R0);
    R0 = 0u - offset;
    SET_FLAGS_CMP(0u, offset);
    RETURN_TO_CALLER();
}

/* ── object_getFrontDirection ── */
/* object_getFrontDirection: 0800E2CA-0800E2CE THUMB, bn6f object.s:4966
 * Reads the alliance and direction-flip bytes of the battle object, then
 * computes the flip value that object_getFlipDirection returns (the logic is
 * inlined here since it is pure arithmetic on the two bytes).
 *
 * The facing multiplier is +1 or -1, the direction flip byte is returned as
 * loaded, and the flags come from the final negation (0 - pre_negation). */

FrontDirection front_direction_of(BattleObject *obj) {
    FrontDirection out;
    u32 alliance = obj->Alliance;
    u32 dir_flip = obj->DirectionFlip;

    /* Differing flags give a nonzero XOR; the shift and -1 map it to
     * the value that the original negates. */
    u32 shifted = (alliance ^ dir_flip) << 1;
    s32 pre_neg = shifted - 1;

    out.facing_multiplier = -pre_neg;
    out.direction_flip = dir_flip;
    out.pre_negation = pre_neg;
    return out;
}

/* object_getFrontDirection(object) -> facing multiplier, direction flip;
 * flags as RSBS 0, pre_negation */
Next object_getFrontDirection(void) {
    FrontDirection res = front_direction_of(G(BattleObject, R5));
    R0 = res.facing_multiplier;
    R1 = res.direction_flip;
    SET_FLAGS_CMP(0, res.pre_negation);
    RETURN_TO_CALLER();
}

/* ── object_getFlipDirection ── */
/* object_getFlipDirection: returns 1 - 2 * (a ^ b) in 32-bit arithmetic.
 * This is +1 when the two flip values agree and -1 when they differ,
 * for values that are 0 or 1 (the only inputs the callers use). */
u32 flip_direction(u32 a, u32 b) {
    u32 differs = a ^ b;
    u32 doubled = differs << 1;  /* 2 * (a ^ b)   */
    u32 minus_one = doubled - 1; /* 2 * (a ^ b) - 1 */
    return 0u - minus_one;       /* negate: 1 - 2 * (a ^ b) */
}

/* object_getFlipDirection(r0 = a, r1 = b) -> r0; flags as set by the final NEG (0 - x). */
Next object_getFlipDirection(void) {
    R0 = flip_direction(R0, R1);
    /* NEG sets flags from 0 - x, where x = 0 - R0 is the pre-negation value. */
    SET_FLAGS_CMP(0, 0u - R0);
    RETURN_TO_CALLER();
}

/* ── object_subtractHP ── */
/* Result of subtracting damage from an object's HP.
 * old_hp: HP before the hit, zero-extended (the flags come from old_hp - damage).
 * new_hp: HP after the hit, clamped at zero. */

/* Subtract damage from an object's HP, clamping at zero.
 * The subtraction is done in 32 bits, and the clamp applies when the
 * signed result would be negative. */
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage) {
    HPSubtractResult res;
    u32 difference;
    bool still_alive;

    res.old_hp = object->HP;
    difference = res.old_hp - damage;
    still_alive = (s32)res.old_hp >= (s32)damage;

    /* Clamp HP at zero instead of going negative */
    res.new_hp = still_alive ? difference : 0;
    object->HP = res.new_hp;
    return res;
}

/* object_subtractHP(r0 = damage, r5 = object) -> r1 = new HP; flags from old HP - damage */
Next object_subtractHP(void) {
    HPSubtractResult res = subtract_object_hp(G(BattleObject, R5), R0);
    SET_FLAGS_CMP(res.old_hp, R0);
    R1 = res.new_hp;
    RETURN_TO_CALLER();
}

/* ── object_addHP ── */
/* Adds amount to a battle object's HP and clamps the result to its max HP.
 * The original compares as signed values (ble), so the comparison is signed too. */
void object_add_hp(BattleObject *object, s32 amount) {
    u32 hp = object->HP;
    s32 new_hp = hp + amount;
    s32 max_hp = object->MaxHP;

    if (new_hp > max_hp) {
        new_hp = max_hp;
    }
    object->HP = new_hp;
}

/* object_addHP(r0 = amount, r5 = battle object). No results or flags. */
Next object_addHP(void) {
    object_add_hp(G(BattleObject, R5), (s32)R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_applyHPAndHandleSpecial_800E2FC ── */
typedef struct {
    u32 tookSpecialPath;
    u32 effectHeight; /* height of the last effect spawned; callers find it after the call */
} HpChangeOutcome;

TableEntryFields read_table_entry(u32 index);
void object_add_hp(BattleObject *object, s32 amount);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnRelatedResult_sub_80E37D2 spawn_related_object_sub_80E37D2(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                                u32 spawn_params, BattleObject *related, u32 damage,
                                                                u32 chip_id_word);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
SpawnedBattleObject spawn_panel_effect_report(u32 panelX, u32 panelY);
u32 clear_impact_slot(u32 slotIndex, u32 unlinked);

enum {
    HP_TO_EFFECT_ENTRY_ID = 0xBD, /* opponent's table entry that turns an HP change into an effect */
    HIT_SPARK_PARAMS = 6
};

/* added to the HP amount when it is handed to the special effect object */
#define SPECIAL_EFFECT_DAMAGE_BITS (0x1E << 16)

/* Damage/heal a battle object. If special handling is requested and the opposing
 * side's table entry is HP_TO_EFFECT_ENTRY_ID, the HP change is turned into a
 * special effect request instead of being applied: the effect object is spawned
 * on the object's panel, the effect is queued, the panel is processed, and the
 * opponent's impact slot is cleared. Otherwise the HP is applied with a hit spark
 * and sound. */
static HpChangeOutcome resolve_hp_change(u32 hp, u32 checkSpecial, u32 spawnParams, BattleObject *obj) {
    if (checkSpecial != 0) {
        TableEntryFields entry = read_table_entry(obj->Alliance ^ 1);

        if (entry.hw_00 == HP_TO_EFFECT_ENTRY_ID) {
            SpawnRelatedResult_sub_80E37D2 special =
                spawn_related_object_sub_80E37D2(obj->PanelX, obj->PanelY, 0, entry.word_08, spawnParams, obj,
                                                 hp + SPECIAL_EFFECT_DAMAGE_BITS, entry.hw_00);

            queue_effect_with_head(obj->Alliance, 1, special.object, (uintptr_t)special.related);
            SpawnedBattleObject panel_effect = spawn_panel_effect_report(obj->PanelX, obj->PanelY);
            clear_impact_slot(obj->Alliance ^ 1, 0);
            return (HpChangeOutcome){1, panel_effect.z_or_pool_end};
        }
    }

    /* Normal path: apply the HP change, spawn a hit effect at the object's
     * position, and play the hit sound. */
    object_add_hp(obj, hp);

    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;
    SpawnedBattleObject spark = spawn_effect_object_0_report(x, y, z, HIT_SPARK_PARAMS);
    play_sound_effect(SOUND_UNK_8A, y);
    return (HpChangeOutcome){0, spark.z_or_pool_end};
}

/* Returns 1 if the special path was taken, 0 if HP was applied normally. */
u32 apply_hp_and_handle_special(u32 hp, u32 checkSpecial, u32 savedR4, BattleObject *obj) {
    return resolve_hp_change(hp, checkSpecial, savedR4, obj).tookSpecialPath;
}

/* battleObject_applyHPAndHandleSpecial_800E2FC(r0 = hp delta, r1 = check special,
 *   r5 = battle object) -> r0 = 1 if special effect path taken, else 0.
 * The original keeps r4-r7, so they are restored after the callees. */
Next battleObject_applyHPAndHandleSpecial_800E2FC(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    HpChangeOutcome outcome = resolve_hp_change(R0, R1, savedR4, G(BattleObject, R5));
    R0 = outcome.tookSpecialPath;
    R3 = outcome.effectHeight;
    R4 = savedR4, R5 = object, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_applyHPRecovery ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void object_add_hp(BattleObject *object, s32 amount);

void spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(u32 panelX, u32 panelY);
/* generated wrapper: battle_spawnPanelEffectWithSound_800ABC6 calls its typed function spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6 directly (C values, no guest registers) */
static inline void call_sub_800ABC6_battle_applyHPRecovery(u32 panelX, u32 panelY) {
    spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(panelX, panelY);
}

u32 clear_impact_slot(u32 slotIndex, u32 r2);
/* generated wrapper: battle_clearImpactSlot calls its typed function clear_impact_slot directly (C values, no guest registers) */
static inline void call_battle_clearImpactSlot_battle_applyHPRecovery(u32 slotIndex) {
    clear_impact_slot(slotIndex, 0);
}

TableEntryFields read_table_entry(u32 index);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SpawnRelatedResult_sub_80E37D2 spawn_related_object_sub_80E37D2(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                                u32 spawn_params, BattleObject *related, u32 damage,
                                                                u32 chip_id_word);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);

#define ANTI_RECOVERY_ID    0xBD     /* opponent's entry that turns healing into damage */
#define ANTI_RECOVERY_FLAGS 0x1E0000 /* added to the amount when it is dealt as damage */
#define RECOVERY_EFFECT_ID  6

/* Heal the battle object `object` by `amount`, with a recovery effect. If `can_be_countered` and the
 * opposing side has AntiRecovery set, the heal is turned into an attack on the healer instead.
 * `attack_params` is handed on to that attack.
 * The second word of the returned pair is what the caller gets back: the one left by the effect
 * request on the counter path, else the object's height. */
QueueResult apply_hp_recovery(u32 amount, u32 can_be_countered, u32 attack_params, BattleObject *object) {
    if (can_be_countered != 0) {
        u32 opponent = object->Alliance ^ 1;
        TableEntryFields trap = read_table_entry(opponent);

        if (trap.hw_00 == ANTI_RECOVERY_ID) {
            /* spawn the counter-attack on the healer's panel */
            SpawnRelatedResult_sub_80E37D2 attack =
                spawn_related_object_sub_80E37D2(object->PanelX, object->PanelY, 0, trap.word_08, attack_params, object,
                                                 amount + ANTI_RECOVERY_FLAGS, trap.hw_00);

            QueueResult queued = queue_effect_with_head(object->Alliance, 1, attack.object, (uintptr_t)object);
            call_sub_800ABC6_battle_applyHPRecovery(object->PanelX, object->PanelY);
            call_battle_clearImpactSlot_battle_applyHPRecovery(object->Alliance ^ 1);
            return queued;
        }
    }

    /* normal recovery: add the HP and show the effect at the object's position */
    object_add_hp(object, amount);

    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;
    spawn_effect_object_0(x, y, z, RECOVERY_EFFECT_ID);
    return (QueueResult){0, z};
}

Next battle_applyHPRecovery(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    apply_hp_recovery(R0, R1, R4, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE ── */
/* Final damage is the sum of the five PanelDamage1..5 halfwords of the
 * battle object's collision data. The sum is stored as FinalDamage, and the
 * PanelDamage6 halfword is returned alongside it. */

FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE
calc_final_damage_from_panel_damage(BattleObject *battleObject) {
    FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE res;
    CollisionData *collisionData = battleObject->CollisionDataPtr;

    /* Sum the five panel damage values, in the same order as the game reads them. */
    u32 sum = collisionData->PanelDamage1 + collisionData->PanelDamage2 + collisionData->PanelDamage3 +
              collisionData->PanelDamage4 + collisionData->PanelDamage5;

    /* Store the total as FinalDamage, then read PanelDamage6. */
    collisionData->FinalDamage = sum;
    res.finalDamage = sum;
    res.panel6Damage = collisionData->PanelDamage6;
    res.collisionData = (uintptr_t)collisionData;
    return res;
}

/* calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE
 * (battle object from the object register) -> final damage, PanelDamage6, and the
 * collision data pointer. */
Next calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE(void) {
    FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE res =
        calc_final_damage_from_panel_damage(G(BattleObject, R5));
    R0 = res.finalDamage;
    R1 = res.panel6Damage;
    R3 = res.collisionData;
    RETURN_TO_CALLER();
}

/* ── object_calculateFinalDamage1 ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
struct DamageAccumulation accumulate_final_damage_upper_bound(u32 damage, BattleObject *battle_object);

enum { HOLY_PANEL_TYPE = 5, HOLY_PANEL_DIVISOR = 2, PANEL_DAMAGE_COUNT = 5 };

/* Sum the object's five panel-damage entries into its final damage.
 * On holy panels each entry is halved, rounding up; on other panels the entries are
 * summed as they are. The total goes through the damage caps before it is stored.
 * Returns the owner that the capping step leaves. */
u32 total_panel_damage(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    const PanelData *panel = panel_data_lookup(object->PanelX, object->PanelY).panelData;
    u16 *entries = &collision->PanelDamage1;
    u32 total = 0;

    for (u32 i = 0; i < PANEL_DAMAGE_COUNT; i++) {
        if (panel->Type == HOLY_PANEL_TYPE) {
            entries[i] = (entries[i] + 1) / HOLY_PANEL_DIVISOR;
        }
        total += entries[i];
    }

    struct DamageAccumulation capped = accumulate_final_damage_upper_bound(total, object);
    collision->FinalDamage = capped.damage;
    return capped.owner;
}

/* object_calculateFinalDamage1(r5 = object) -> r2, flags of the final damage's address */
Next object_calculateFinalDamage1(void) {
    R2 = total_panel_damage(G(BattleObject, R5));
    SET_FLAGS_ADD((uintptr_t)G(BattleObject, R5)->CollisionDataPtr, oCollisionData_FinalDamage);
    RETURN_TO_CALLER();
}

/* ── object_calculateFinalDamage2 ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

enum {
    DAMAGE_HALVING_PANEL_TYPE = 5, /* holy panel */
    DAMAGE_ENTRY_COUNT = 5,
};

/* Damage part of the collision data, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    u16 FinalDamage;
    u16 DamageEntries[DAMAGE_ENTRY_COUNT];
} CollisionDamageBlock;

/* Final damage calculation for a battle object.
 * Looks up the panel under the object. On a holy panel each of the pending
 * damage entries is halved, rounding up; otherwise each is left as is.
 * The sum of the entries is stored as the final damage in the object's
 * collision data. */
FinalDamageResult calc_final_damage(BattleObject *battleObject) {
    FinalDamageResult res;
    PanelData *panel = panel_data_lookup(battleObject->PanelX, battleObject->PanelY).panelData;

    /* Adding 1 before shifting right by 1 halves with round up; 0 changes nothing. */
    u32 halving = (panel->Type == DAMAGE_HALVING_PANEL_TYPE) ? 1 : 0;

    CollisionDamageBlock *damage = (CollisionDamageBlock *)battleObject->CollisionDataPtr;
    u32 total = 0;
    u32 value = 0;

    for (int i = 0; i < DAMAGE_ENTRY_COUNT; i++) {
        value = damage->DamageEntries[i] + halving;
        value >>= halving;
        damage->DamageEntries[i] = value;
        total += value;
    }

    damage = (CollisionDamageBlock *)battleObject->CollisionDataPtr;
    res.lastValue = value;
    res.statsBase = (uintptr_t)damage;
    res.statsAddr = &damage->FinalDamage;
    *res.statsAddr = total;
    return res;
}

Next object_calculateFinalDamage2(void) {
    FinalDamageResult res = calc_final_damage(G(BattleObject, R5));
    R2 = res.lastValue;
    SET_FLAGS_ADD(res.statsBase, 0x80);
    RETURN_TO_CALLER();
}

/* ── object_getFlip ── */
/* Flip state of a battle object: the alliance byte XOR the direction-flip byte. */

ObjectFlip read_object_flip(BattleObject *obj) {
    ObjectFlip result;
    u32 alliance = obj->Alliance;
    u32 direction = obj->DirectionFlip;
    result.flipped = alliance ^ direction;
    result.direction = direction;
    return result;
}

Next object_getFlip(void) {
    ObjectFlip flip = read_object_flip(G(BattleObject, R5));
    R0 = flip.flipped;
    RETURN_TO_CALLER();
}

/* ── battle_resolveContactOffsetWithArg1_800E45E ── */
ContactOffset get_contact_offset(BattleObject *object);

/* battle_resolveContactOffsetWithArg1_800E45E(r5 = battle object) -> r0, r1, r2 = contact offset. The original also loads 1 into
 * r0, which the offset replaces. */
Next battle_resolveContactOffsetWithArg1_800E45E(void) {
    ContactOffset offset = get_contact_offset(G(BattleObject, R5));
    R0 = offset.x, R1 = offset.y, R2 = offset.extra;
    RETURN_TO_CALLER();
}

/* ── battle_objectResolveContactOffset_800E468 ── */
PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check_panel_by_alliance(u32 panel_x, u32 panel_y,
                                                                                   u32 checked_index_in,
                                                                                   BattleObject *object);
ContactOffset dispatch_object_contact(u32 contactType, BattleObject *object);

/* How the current contact moves OBJECT. It stays where it is when the panel that it would reach is not one for its alliance. */
ContactOffset get_contact_offset(BattleObject *object) {
    ContactOffset offset = dispatch_object_contact(object->ContactState, object);
    PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check =
        check_panel_by_alliance(offset.x + object->PanelX, offset.y + object->PanelY, object->PanelY, object);
    /* the sum is the panel test's result: 0 for a panel that OBJECT cannot stand on */
    if (check.flag_a + check.flag_b == 0) {
        return (ContactOffset){0, 0, 0};
    }
    return offset;
}

/* battle_objectResolveContactOffset_800E468(r5 = battle object) -> r0, r1, r2 = contact offset */
Next battle_objectResolveContactOffset_800E468(void) {
    ContactOffset offset = get_contact_offset(G(BattleObject, R5));
    R0 = offset.x, R1 = offset.y, R2 = offset.extra;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectContactHandler_800E498 ── */
ContactOffset clear_result_registers(void);
ContactOffset compute_hit_offsets(BattleObject *object_ptr);
ContactOffset get_dir_delta(u32 entry_index, BattleObject *object);
ContactOffset get_panel_slide_delta(BattleObject *object);

/* Selectors of off_800E4B0 (an index; the ROM words, in order: 0x0800e4c1, 0x0800e549, 0x0800e4c9, 0x0800e501). */
enum {
    RUN_BATTLE_CONTACT_HANDLER_RETURN_ZEROS = 0,
    RUN_BATTLE_GET_HIT_MODIFIER_OFFSETS = 1,
    RUN_OBJECT_GET_DIR_DELTA = 2,
    RUN_BATTLE_GET_PANEL_SLIDE_DELTA = 3,
};

/* How a contact of the kind CONTACTTYPE moves OBJECT: not at all, by the hit that it took, by the direction of the hit,
 * or by the slide panel that it stands on. */
ContactOffset dispatch_object_contact(u32 contactType, BattleObject *object) {
    switch (contactType) {
    case RUN_BATTLE_CONTACT_HANDLER_RETURN_ZEROS:
        return clear_result_registers();
    case RUN_BATTLE_GET_HIT_MODIFIER_OFFSETS:
        return compute_hit_offsets(object);
    case RUN_OBJECT_GET_DIR_DELTA:
        return get_dir_delta(object->CollisionDataPtr->Direction, object);
    case RUN_BATTLE_GET_PANEL_SLIDE_DELTA:
        return get_panel_slide_delta(object);
    default: /* past the handler table */
        return (ContactOffset){0, 0, 0};
    }
}

/* battle_dispatchObjectContactHandler_800E498(r0 = contact type, r5 = battle object) -> r0, r1, r2 = offset () */
Next battle_dispatchObjectContactHandler_800E498(void) {
    ContactOffset offset = dispatch_object_contact(R0, G(BattleObject, R5));
    R0 = offset.x, R1 = offset.y, R2 = offset.extra;
    RETURN_TO_CALLER();
}

/* ── battle_contactHandlerReturnZeros_800E4C0 ── */
/* Returns zero in r0, r1 and r2. The caller's Z flag is set from r0 (zero). */
ContactOffset clear_result_registers(void) {
    return (ContactOffset){0, 0, 0};
}

/* battle_contactHandlerReturnZeros_800E4C0: outputs r0 = 0, r1 = 0, r2 = 0, flags from r0 */
Next battle_contactHandlerReturnZeros_800E4C0(void) {
    ContactOffset offset = clear_result_registers();
    R0 = offset.x, R1 = offset.y, R2 = offset.extra;
    RETURN_TO_CALLER();
}

/* ── object_getDirDelta ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

ContactOffset get_dir_delta(u32 entry_index, BattleObject *object) {
    ContactOffset out;

    /* The enemy's facing direction is computed first, as in the original. */
    u32 dir = call_object_getEnemyDirection(object);

    const Rec_byte_800E4E8 *entry = &byte_800E4E8[entry_index];
    s32 delta_x = entry->unk_00;
    s32 delta_y = entry->unk_01;

    out.x = dir * delta_x;
    out.y = delta_y;
    out.extra = entry->unk_02;
    return out;
}

Next object_getDirDelta(void) {
    ContactOffset res = get_dir_delta(R0, G(BattleObject, R5));
    R0 = res.x;
    R1 = res.y;
    R2 = res.extra;
    RETURN_TO_CALLER();
}

/* ── battle_getPanelSlideDelta ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
    u32 scratch;
    bool c, v;
} call_object_getPanelDataOffset_result_battle_getPanelSlideDelta;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_battle_getPanelSlideDelta
call_object_getPanelDataOffset_battle_getPanelSlideDelta(u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_battle_getPanelSlideDelta){
        G(PanelData, ((u32)(uintptr_t)result.panelData)), result.checkedIndex,
        ((u32)result.flagLhs + (u32)result.flagRhs < (u32)result.flagLhs),
        (((~((u32)result.flagLhs ^ (u32)result.flagRhs) &
           ((u32)result.flagLhs ^ ((u32)result.flagLhs + (u32)result.flagRhs))) >>
          31) != 0)};
}

/* Panel types 9..12 are the road panels that push whatever stands on them. */
enum { FIRST_SLIDE_PANEL_TYPE = 9, LAST_SLIDE_PANEL_TYPE = 0xC };

/* How the panel under the battle object pushes it; all zero if it is not a slide panel. */
ContactOffset get_panel_slide_delta(BattleObject *object) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    PanelData *panel = call_object_getPanelDataOffset_battle_getPanelSlideDelta(panelX, panelY).panel;

    ContactOffset none = {0, 0, 0};

    if (panel == NULL) {
        return none;
    }

    u32 type = panel->Type;
    if (type < FIRST_SLIDE_PANEL_TYPE || type > LAST_SLIDE_PANEL_TYPE) {
        return none;
    }

    /* one table entry per slide panel type: up, down, left, right */
    const Rec_byte_800E538 *entry = &byte_800E538[type - FIRST_SLIDE_PANEL_TYPE];
    return (ContactOffset){entry->unk_00, entry->unk_01, entry->unk_02};
}

/* battle_getPanelSlideDelta(r5 = battle object) -> r0 = X delta, r1 = Y delta, r2 = slides */
Next battle_getPanelSlideDelta(void) {
    ContactOffset slide = get_panel_slide_delta(G(BattleObject, R5));
    R0 = slide.x, R1 = slide.y, R2 = slide.extra;
    RETURN_TO_CALLER();
}

/* ── battle_getHitModifierOffsets_800E548 ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_get_enemy_direction(BattleObject *object_ptr) {
    return get_alliance_direction_object_getEnemyDirection(object_ptr).direction;
}

enum {
    HIT_MODIFIER_FINAL_VARIANT = 0x80, /* top bit of the hit-modifier byte: "final" hit variant */
    FINAL_VARIANT_FIRST_ENTRY = 5,     /* the final variants' entries follow the normal ones */
    HIT_CLASS_MAX = 4                  /* class used when none of the lower class bits is set */
};

/* Compute knockback from the enemy direction and the object's hit modifier.
 * Each table entry is: direction multiplier (signed), X offset (signed), Y offset (unsigned). */
ContactOffset compute_hit_offsets(BattleObject *object_ptr) {
    u32 direction = call_get_enemy_direction(object_ptr);

    CollisionData *collision_ptr = object_ptr->CollisionDataPtr;
    u8 modifier = collision_ptr->HitModifierFinal;

    u32 first_entry = 0;
    if (modifier & HIT_MODIFIER_FINAL_VARIANT) {
        modifier &= ~HIT_MODIFIER_FINAL_VARIANT;
        first_entry = FINAL_VARIANT_FIRST_ENTRY;
    }

    /* The hit class is the position of the lowest set bit above the bottom two bits, capped. */
    u32 class_bits = modifier >> 2;
    u32 hit_class = 0;
    while (true) {
        bool found = (class_bits & 1) != 0;
        class_bits >>= 1;
        if (found) {
            break;
        }
        hit_class++;
        if (hit_class >= HIT_CLASS_MAX) {
            break;
        }
    }

    const Rec_byte_800E58C *entry = &(&byte_800E58C)[hit_class + first_entry];

    s8 multiplier = entry->unk_00;
    s8 offset_x = entry->unk_01;
    u8 offset_y = entry->unk_02;

    return (ContactOffset){direction * multiplier, offset_x, offset_y};
}

Next battle_getHitModifierOffsets_800E548(void) {
    ContactOffset offset = compute_hit_offsets(G(BattleObject, R5));
    R0 = offset.x, R1 = offset.y, R2 = offset.extra;
    RETURN_TO_CALLER();
}

/* ── battle_objectCheckPanelByAlliance_800E5AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 row;
    bool z;
    bool v;
} call_object_isValidPanel_result_battle_objectCheckPanelByAlliance_800E5AC;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_battle_objectCheckPanelByAlliance_800E5AC
call_object_isValidPanel_battle_objectCheckPanelByAlliance_800E5AC(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_battle_objectCheckPanelByAlliance_800E5AC){
        result.row, result.valid == 0,
        ((((u32)result.compared ^ (u32)result.limit) &
          ((u32)result.compared ^ ((u32)result.compared - (u32)result.limit))) >>
         31) != 0};
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_objectCheckPanelByAlliance_800E5AC(BattleObject *object) {
    return object_read_flags(object);
}

PanelTest test_panel(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

enum {
    OBJECT_FLAG_ALTERNATE_PANEL_RULES = 0x10, /* object flag that selects the second pair of table entries */
    ALTERNATE_PANEL_RULES_FIRST_ENTRY = 2     /* one entry per alliance comes before them */
};

#define ADD_OPERAND_SIGN_BIT      0x80000000u
#define ADD_OPERAND_QUARTER_RANGE 0x40000000u
#define ADD_OPERAND_ALL_ONES      0xFFFFFFFFu

/* Operands for SET_FLAGS_ADD(a, b) that leave Z = z, N = n, V = v. */
static void nzv_as_add_operands(bool z, bool n, bool v, u32 *a, u32 *b) {
    if (z) {
        /* 0 + 0 sets Z only; sign bit + sign bit also overflows (V). */
        *a = v ? ADD_OPERAND_SIGN_BIT : 0;
        *b = *a;
    } else if (n) {
        if (v) {
            *a = ADD_OPERAND_QUARTER_RANGE;
            *b = ADD_OPERAND_QUARTER_RANGE;
        } /* N and V */
        else {
            *a = ADD_OPERAND_ALL_ONES;
            *b = 0;
        } /* N only */
    } else {
        if (v) {
            *a = ADD_OPERAND_SIGN_BIT;
            *b = ADD_OPERAND_SIGN_BIT + 1;
        } /* V only */
        else {
            *a = 1;
            *b = 0;
        } /* no flags */
    }
}

/* Check the panel at (panel_x, panel_y) for the battle object. The table entry
 * depends on the object's alliance and on one of its object flags.
 * Returns the panel lookup's last checked index (the incoming value if the
 * panel is off the grid), plus operands that reproduce the result flags. */
PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC check_panel_by_alliance(u32 panel_x, u32 panel_y,
                                                                                   u32 checked_index_in,
                                                                                   BattleObject *object) {
    u32 flag_a;
    u32 flag_b;
    call_object_isValidPanel_result_battle_objectCheckPanelByAlliance_800E5AC valid =
        call_object_isValidPanel_battle_objectCheckPanelByAlliance_800E5AC(panel_x, panel_y);

    if (valid.z) {
        /* Not a valid panel: the result is 0, so Z is set and N is clear.
         * V keeps the value left by the validity check. */
        nzv_as_add_operands(true, false, valid.v, &flag_a, &flag_b);
        return (PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC){checked_index_in, flag_a, flag_b};
    }

    u32 flags = call_object_getFlag_battle_objectCheckPanelByAlliance_800E5AC(object);
    u32 first_entry = 0;
    if (flags & OBJECT_FLAG_ALTERNATE_PANEL_RULES) {
        first_entry = ALTERNATE_PANEL_RULES_FIRST_ENTRY;
    }

    const Rec_check_panel_by_alliance_entry *table = (const Rec_check_panel_by_alliance_entry *)byte_800E660;
    const Rec_check_panel_by_alliance_entry *entry = &table[first_entry + object->Alliance];
    u32 wanted_set = entry->unk_00;
    u32 wanted_clear = entry->unk_04;

    PanelTest test = test_panel(panel_x, panel_y, wanted_set, wanted_clear);
    nzv_as_add_operands(test.check.result == 0, (s32)test.check.result < 0, test.overflow, &flag_a, &flag_b);

    /* The panel lookup checks the column, then the row: on the grid, the
     * 0-based row is the last index it checked. */
    u32 checked_row = panel_y - 1;
    return (PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC){checked_row, flag_a, flag_b};
}

/* battle_objectCheckPanelByAlliance_800E5AC(r0 = panel_x, r1 = panel_y, r3, r5 = object) -> r3, flags */
Next battle_objectCheckPanelByAlliance_800E5AC(void) {
    PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC res =
        check_panel_by_alliance(R0, R1, R3, G(BattleObject, R5));
    R3 = res.r3;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── object_canMove ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_canMove(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* True if none of the object's status flags prevent it from moving. */
bool object_can_move(BattleObject *object) {
    u32 flags = call_object_getFlag_object_canMove(object);
    return (flags & OBJECT_IMMOBILE_FLAGS) == 0;
}

/* object_canMove(r5 = object) -> r0 = 1 if it can move, else 0; r1 = the mask tested */
Next object_canMove(void) {
    R0 = object_can_move(G(BattleObject, R5));
    R1 = OBJECT_IMMOBILE_FLAGS;
    SET_FLAGS_ADD(R0, 0); /* N/Z follow the result; C and V end up clear */
    RETURN_TO_CALLER();
}

/* ── object_isFlagMask1040Clear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_isFlagMask1040Clear(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

#define FLAG_MASK_1040 0x1040

/* True if the battle object (r5) has neither of the 0x1040 object flags set. */
bool is_flag_mask_1040_clear(BattleObject *obj) {
    return (call_object_getFlag_object_isFlagMask1040Clear(obj) & FLAG_MASK_1040) == 0;
}

/* object_isFlagMask1040Clear(r5 = battle object) -> r0 = 1 if clear, else 0. */
Next object_isFlagMask1040Clear(void) {
    R0 = is_flag_mask_1040_clear(G(BattleObject, R5));
    R1 = FLAG_MASK_1040;
    RETURN_TO_CALLER();
}

/* ── playerObjectMovingToPanelValidityRelated_800E618 ── */
/*
 * Player-object "may move onto this panel?" pre-check.
 *
 * (column, row) is the panel being moved onto. The verdict comes from
 * check_panel_flags; this function only picks which pair of "must be set" /
 * "must be clear" panel flag masks to pass it. The pair is selected by the
 * object's alliance, from the alternate pairs when the object carries the
 * object flag tested here or is not standing on a solid panel.
 */

PanelOnGrid panel_on_grid(u32 column, u32 row);
u32 object_read_flags(BattleObject *object);
u32 object_panelSolidBits(u32 object, u32 position);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

enum {
    OBJECT_FLAG_USES_ALTERNATE_PANEL_MASKS = 0x10,
    FIRST_DEFAULT_MASK_PAIR = 0,
    FIRST_ALTERNATE_MASK_PAIR = 2 /* one pair per alliance comes before it */
};

/* checked_index is the panel index of the final flag check; it stays as it is when the panel is off the field. */
PanelMoveCheck player_object_moving_to_panel_check_with_checked_index(u32 column, u32 row, BattleObject *obj,
                                                                      u32 *checked_index) {
    PanelOnGrid at = panel_on_grid(column, row);
    if (!at.valid) {
        return (PanelMoveCheck){0, at.row};
    }

    u32 first_pair = FIRST_ALTERNATE_MASK_PAIR;
    if ((object_read_flags(obj) & OBJECT_FLAG_USES_ALTERNATE_PANEL_MASKS) == 0 &&
        object_panelSolidBits(obj->PanelX, obj->PanelY) != 0) {
        first_pair = FIRST_DEFAULT_MASK_PAIR;
    }

    /* ROM table of mask pairs; it has no typed declaration */
    const Rec_player_object_moving_to_panel_check_entry *mask_pairs = byte_800E660;
    const Rec_player_object_moving_to_panel_check_entry *masks = &mask_pairs[first_pair + obj->Alliance];

    PanelCheckResult_object_checkPanelParameters check =
        test_panel_with_checked_index(column, row, masks->unk_00, masks->unk_04, checked_index).check;
    return (PanelMoveCheck){check.result, check.panel_aux};
}

/* The same for callers that do not need checked_index. */
PanelMoveCheck player_object_moving_to_panel_check(u32 column, u32 row, BattleObject *obj) {
    u32 checked_index = 0;
    return player_object_moving_to_panel_check_with_checked_index(column, row, obj, &checked_index);
}

Next playerObjectMovingToPanelValidityRelated_800E618(void) {
    PanelMoveCheck check = player_object_moving_to_panel_check_with_checked_index(R0, R1, G(BattleObject, R5), &R3);
    R1 = check.row;
    SET_FLAGS_NZ(check.verdict);
    RETURN_TO_CALLER();
}

/* ── object_checkEnemyOrAllyPanel_800E680 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline bool call_object_isValidPanel(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return result.valid == 0;
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

u32 object_panelSolidBits(u32 object, u32 position);
/* generated wrapper: object_isPanelSolid calls its typed function object_panelSolidBits directly (C values, no guest registers) */
static inline bool call_object_isPanelSolid(u32 object, u32 position) {
    u32 result = object_panelSolidBits(object, position);
    return result == 0;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    /* object flag that lets the object use the panel rule without the solid requirement */
    OBJECT_FLAG_IGNORES_PANEL_SOLIDITY = 0x10,
    /* byte offset of the second group of mask pairs (one pair per alliance) in the table */
    ANY_PANEL_MASKS_OFFSET = 0x10
};

/* object_checkEnemyOrAllyPanel_800E680
 *
 * Decides which panel-parameter pair applies to an object and hands it, along
 * with the position the caller supplied, to object_checkPanelParameters.
 * If the position is not a valid panel, returns 0 right away.
 *
 * The pair comes from a table grouped by rule, then by alliance. Objects with
 * the ignore-solidity flag, or standing on a non-solid panel, use the second
 * group; all others use the first. */
u32 check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(u32 x, u32 y, BattleObject *obj) {
    /* the wrapper is true when the position is not a valid panel */
    if (call_object_isValidPanel(x, y)) {
        return 0;
    }

    u32 group_offset;
    if ((call_object_getFlag(obj) & OBJECT_FLAG_IGNORES_PANEL_SOLIDITY) != 0) {
        group_offset = ANY_PANEL_MASKS_OFFSET;
    } else if (call_object_isPanelSolid(obj->PanelX, obj->PanelY)) {
        /* the object's own panel is not solid */
        group_offset = ANY_PANEL_MASKS_OFFSET;
    } else {
        group_offset = 0;
    }

    /* the mask table is ROM data that has no typed symbol, so it is reached by its address */
    Rec_check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680_entry *entry =
        (Rec_check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680_entry *)((const u8 *)byte_800E6C8 +
                                                                                     group_offset +
                                                                                     (obj->Alliance << 3));
    u32 wanted_set = entry->unk_00;
    u32 wanted_clear = entry->unk_04;

    return call_object_checkPanelParameters(x, y, wanted_set, wanted_clear);
}

/* Check the panel at (column, row) against the object's enemy/ally panel rule. */
Next object_checkEnemyOrAllyPanel_800E680(void) {
    R0 = check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(R0, R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── IsR2BetweenR0AndR1 ── */
/* IsR2BetweenR0AndR1: returns 1 when value lies in (lower, upper], where the two
 * bounds may be given in either order; returns 0 otherwise. */
u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b) {
    s32 lower = bound_a;
    s32 upper = bound_b;
    if (bound_a > bound_b) {
        lower = bound_b;
        upper = bound_a;
    }
    return (value > lower && value <= upper) ? 1 : 0;
}

Next IsR2BetweenR0AndR1(void) {
    R0 = is_value_in_range((s32)R2, (s32)R0, (s32)R1);
    RETURN_TO_CALLER();
}

/* ── e_isValueInRangeInclusive ── */
/* True if value lies between boundA and boundB, endpoints included.
 * The bounds may be given in either order (signed comparison). */
bool is_value_in_range_inclusive(s32 boundA, s32 boundB, s32 value) {
    if (value == boundA || value == boundB) {
        return true;
    }

    if (boundA <= boundB) {
        return value > boundA && value <= boundB;
    }

    return value >= boundB && value <= boundA;
}

Next e_isValueInRangeInclusive(void) {
    R0 = is_value_in_range_inclusive((s32)R0, (s32)R1, (s32)R2);
    RETURN_TO_CALLER();
}

/* ── object_tickStatusEffectTimers_800E730 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object_addr);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2(BattleObject *object_addr) {
    return get_object_flags2(object_addr);
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_object_tickStatusEffectTimers_800E730(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
typedef struct {
    u32 collision_data;
    u32 flags;
} call_object_clearFlag_result;
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline call_object_clearFlag_result call_object_clearFlag(u32 clear_mask, BattleObject *object) {
    ObjectFlagsResult result = clear_object_flags(clear_mask, object);
    return (call_object_clearFlag_result){result.collision_data, result.flags};
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_tickStatusEffectTimers_800E730(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
typedef struct {
    u32 collisionData;
    u32 flags;
} call_object_setFlag1_result;
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline call_object_setFlag1_result call_object_setFlag1(u32 flagBits, BattleObject *object) {
    SetFlagResult result = object_set_flag1(flagBits, object);
    return (call_object_setFlag1_result){(u32)(uintptr_t)result.collisionData, result.flags};
}

SpawnedBattleObject spawn_linked_type4(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *slot);
SpawnedBattleObject spawn_linked_obj3c(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *extraVars);
SpawnedBattleObject spawn_parent_linked_obj6(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *slot);

/* ObjectFlags1 bits that show which status effect is active. */
#define STATUS_FLAG_INVUL_TIMED   0x8u
#define STATUS_FLAG_PARALYZED     0x800u
#define STATUS_FLAG_BLIND         0x2000u
#define STATUS_FLAG_TIMER8_EFFECT 0x4000u
#define STATUS_FLAG_BUBBLED       0x8000u
#define STATUS_FLAG_HIT_INVUL     0x10000u
#define STATUS_FLAG_HIT_STUN      0x80000000u

/* ObjectFlags2 bits that request a new status effect. */
#define STATUS_REQUEST_PARALYZE  0x8u
#define STATUS_REQUEST_BLIND     0x20u
#define STATUS_REQUEST_TIMER8    0x40u
#define STATUS_REQUEST_BUBBLE    0x80u
#define STATUS_REQUEST_HIT_INVUL 0x10000u
#define STATUS_REQUEST_HIT_STUN  0x20000u

enum {
    ACTION_PARALYZED = 4,
    ACTION_HIT_INVUL = 6,
    ACTION_HIT_STUN = 7,

    /* which effect object the parent-linked type-4 spawn makes */
    EFFECT_KIND_BUBBLE = 0,
    EFFECT_KIND_BLIND = 1
};

/* CollisionData's slot for the blindness effect object (layout as this function uses it). */
typedef struct {
    u8 pad_00[0x4C];
    u32 BlindEffectObject;
} BlindEffectSlot;

/* Count a 16-bit timer down by one. Returns true while it is still running
 * (the decremented value is > 0); the caller handles the expired case. */
static bool count_down_timer(u16 *timer) {
    s32 remaining = *timer - 1;
    *timer = remaining;
    return remaining > 0;
}

/* Interrupt the object's current state with the given action: remember the
 * current state as pending (unless one is already pending), switch action, reset phase. */
static void enter_status_action(BattleObject *obj, u8 action) {
    if (obj->PendingStateAction == 0) {
        obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
    }
    obj->CurAction = action;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Tick every status-effect timer of a battle object once per frame, applying
 * newly requested effects (flags2) and clearing expired ones.
 * spawn_z and spawn_params are handed on to the effect-object spawns.
 * Returns spawn_params as it was on entry. */
u32 tick_status_effect_timers(u32 spawn_z, u32 spawn_params, BattleObject *obj) {
    u32 requested = call_object_getFlag2(obj);
    CollisionData *coll = obj->CollisionDataPtr;

    if (!call_battle_isPaused_object_tickStatusEffectTimers_800E730()) {
        return spawn_params;
    }

    /* --- Paralysis --- */
    if (!count_down_timer(&coll->ParalyzeTimer)) {
        call_object_clearFlag(STATUS_FLAG_PARALYZED, obj);
        call_object_clearFlag2(STATUS_REQUEST_PARALYZE, obj);
        coll->ParalyzeTimer = 0;
    } else {
        if (requested & STATUS_REQUEST_PARALYZE) {
            call_object_clearFlag2(STATUS_REQUEST_BUBBLE | STATUS_REQUEST_PARALYZE, obj);
            enter_status_action(obj, ACTION_PARALYZED);
            coll->StatusEffectTimer = 0;
            coll->HitInvulTimer = 0;
            coll->HitStunTimer = 0;
        }
        call_object_clearFlag(STATUS_FLAG_HIT_STUN | STATUS_FLAG_HIT_INVUL | STATUS_FLAG_BUBBLED, obj);
        if (!(call_object_getFlag_object_tickStatusEffectTimers_800E730(obj) & STATUS_FLAG_PARALYZED)) {
            call_object_setFlag1(STATUS_FLAG_PARALYZED, obj);
            enter_status_action(obj, ACTION_PARALYZED);
        }
    }

    /* --- Hit invulnerability --- */
    bool skip_hitstun_tick = false;
    if (!count_down_timer(&coll->HitInvulTimer)) {
        call_object_clearFlag(STATUS_FLAG_HIT_INVUL, obj);
        coll->HitInvulTimer = 0;
    } else {
        if (requested & STATUS_REQUEST_HIT_INVUL) {
            call_object_clearFlag2(STATUS_REQUEST_HIT_STUN | STATUS_REQUEST_HIT_INVUL | STATUS_REQUEST_BUBBLE, obj);
            enter_status_action(obj, ACTION_HIT_INVUL);
            coll->StatusEffectTimer = 0;
            coll->ParalyzeTimer = 0;
            coll->HitStunTimer = 0;
        }
        call_object_clearFlag(STATUS_FLAG_HIT_STUN | STATUS_FLAG_BUBBLED, obj);
        if (!(call_object_getFlag_object_tickStatusEffectTimers_800E730(obj) & STATUS_FLAG_HIT_INVUL)) {
            call_object_setFlag1_result set = call_object_setFlag1(STATUS_FLAG_HIT_INVUL, obj);
            enter_status_action(obj, ACTION_HIT_INVUL);
            if (coll->StatusEffectPtr != 0) {
                /* effect object already exists: skip the hit-stun countdown */
                skip_hitstun_tick = true;
            } else {
                SpawnedBattleObject spawned = spawn_linked_type4(set.collisionData, set.flags, spawn_z, spawn_params,
                                                                 obj, &coll->StatusEffectPtr);
                spawn_z = spawned.z_or_pool_end;
            }
        }
    }

    /* --- Hit stun --- */
    bool skip_status_tick = false;
    if (!skip_hitstun_tick && !count_down_timer(&coll->HitStunTimer)) {
        call_object_clearFlag(STATUS_FLAG_HIT_STUN, obj);
        coll->HitStunTimer = 0;
        coll->StunEffectObjectPtr = 0;
    } else {
        if (requested & STATUS_REQUEST_HIT_STUN) {
            call_object_clearFlag2(STATUS_REQUEST_HIT_STUN | STATUS_REQUEST_BUBBLE, obj);
            enter_status_action(obj, ACTION_HIT_STUN);
            coll->StatusEffectTimer = 0;
            coll->ParalyzeTimer = 0;
            coll->HitInvulTimer = 0;
        }
        call_object_clearFlag(STATUS_FLAG_BUBBLED, obj);
        if (!(call_object_getFlag_object_tickStatusEffectTimers_800E730(obj) & STATUS_FLAG_HIT_STUN)) {
            call_object_setFlag1_result set = call_object_setFlag1(STATUS_FLAG_HIT_STUN, obj);
            enter_status_action(obj, ACTION_HIT_STUN);
            if (coll->StunEffectObjectPtr != 0) {
                skip_status_tick = true;
            } else {
                SpawnedBattleObject spawned = spawn_linked_obj3c(set.collisionData, set.flags, spawn_z, spawn_params,
                                                                 obj, &coll->StunEffectObjectPtr);
                spawn_z = spawned.z_or_pool_end;
            }
        }
    }

    /* --- Bubble --- */
    if (!skip_status_tick && !count_down_timer(&coll->StatusEffectTimer)) {
        call_object_clearFlag(STATUS_FLAG_BUBBLED, obj);
        call_object_clearFlag2(STATUS_REQUEST_BUBBLE, obj);
        coll->StatusEffectTimer = 0;
        coll->StatusEffectObjectPtr = 0;
    } else {
        if (requested & STATUS_REQUEST_BUBBLE) {
            call_object_clearFlag2(STATUS_REQUEST_HIT_STUN | STATUS_REQUEST_HIT_INVUL | STATUS_REQUEST_BUBBLE |
                                       STATUS_REQUEST_PARALYZE,
                                   obj);
            coll->ParalyzeTimer = 0;
            coll->HitInvulTimer = 0;
            coll->HitStunTimer = 0;
        }
        call_object_setFlag1(STATUS_FLAG_BUBBLED, obj);
        call_object_clearFlag_result cleared =
            call_object_clearFlag(STATUS_FLAG_HIT_STUN | STATUS_FLAG_HIT_INVUL | STATUS_FLAG_PARALYZED, obj);
        if (coll->StatusEffectObjectPtr == 0) {
            SpawnedBattleObject spawned =
                spawn_parent_linked_obj6(cleared.collision_data, cleared.flags, spawn_z, EFFECT_KIND_BUBBLE, obj,
                                         (u32 *)&coll->StatusEffectObjectPtr);
            spawn_z = spawned.z_or_pool_end;
        }
    }

    /* --- Effect timed by StatusEffectTimer8 --- */
    if (!count_down_timer(&coll->StatusEffectTimer8)) {
        call_object_clearFlag(STATUS_FLAG_TIMER8_EFFECT, obj);
        coll->StatusEffectTimer8 = 0;
    } else if (requested & STATUS_REQUEST_TIMER8) {
        call_object_clearFlag2(STATUS_REQUEST_TIMER8, obj);
        call_object_setFlag1(STATUS_FLAG_TIMER8_EFFECT, obj);
    }

    /* --- Blindness --- */
    BlindEffectSlot *blind = (BlindEffectSlot *)coll;
    if (!count_down_timer(&coll->BlindTimer)) {
        call_object_clearFlag(STATUS_FLAG_BLIND, obj);
        coll->BlindTimer = 0;
        blind->BlindEffectObject = 0;
    } else if (requested & STATUS_REQUEST_BLIND) {
        call_object_clearFlag2(STATUS_REQUEST_BLIND, obj);
        call_object_setFlag1_result set = call_object_setFlag1(STATUS_FLAG_BLIND, obj);
        if (blind->BlindEffectObject == 0) {
            spawn_parent_linked_obj6(set.collisionData, set.flags, spawn_z, EFFECT_KIND_BLIND, obj,
                                     &blind->BlindEffectObject);
        }
    }

    /* --- Invulnerability --- */
    if (!count_down_timer(&coll->InvulnerabilityTimer)) {
        call_object_clearFlag(STATUS_FLAG_INVUL_TIMED, obj);
        coll->InvulnerabilityTimer = 0;
    } else {
        call_object_setFlag1(OBJECT_FLAGS_INVULNERABLE, obj);
    }

    return spawn_params;
}

/* object_tickStatusEffectTimers_800E730(r3, r4, r5 = object) -> r4, r5 unchanged */
Next object_tickStatusEffectTimers_800E730(void) {
    /* hold r6/r7 across the callees, as the original restores them by pop */
    u32 saved_r6 = R6, saved_r7 = R7;
    R4 = tick_status_effect_timers(R3, R4, G(BattleObject, R5));
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_classifyPanelDeltaDirection_800E994 ── */
/* Classify the panel delta from (bx, by) to (ax, ay) into a direction code. A delta of two or more
 * panels in the positive direction is out of range, as is any diagonal step. Forward and backward are
 * relative to the alliance's facing, so the other side has them swapped. The adapter sets them from
 * flag_src. */

enum {
    DIRECTION_NONE = 0, /* same panel */
    DIRECTION_UP = 1,   /* dy < 0 */
    DIRECTION_DOWN = 2, /* dy > 0 */
    DIRECTION_BACKWARD = 3,
    DIRECTION_FORWARD = 4,
    DIRECTION_OUT_OF_RANGE = 5,
    PANEL_DELTA_TOO_FAR = 2
};

E994Result classify_direction(u32 ax, u32 ay, u32 bx, u32 by, u32 alliance) {
    s32 dx = ax - bx;
    s32 dy = ay - by;
    u32 dy_u = ay - by;

    if (dx >= PANEL_DELTA_TOO_FAR) {
        return (E994Result){DIRECTION_OUT_OF_RANGE, dy_u, dx};
    }
    if (dy >= PANEL_DELTA_TOO_FAR) {
        return (E994Result){DIRECTION_OUT_OF_RANGE, dy_u, dy_u};
    }

    if (dx > 0) {
        if (dy != 0) {
            return (E994Result){DIRECTION_OUT_OF_RANGE, dy_u, dy_u};
        }
        return (E994Result){alliance ? DIRECTION_BACKWARD : DIRECTION_FORWARD, dy_u, dy_u};
    }
    if (dx < 0) {
        if (dy != 0) {
            return (E994Result){DIRECTION_OUT_OF_RANGE, dy_u, dy_u};
        }
        return (E994Result){alliance ? DIRECTION_FORWARD : DIRECTION_BACKWARD, dy_u, dy_u};
    }
    /* dx == 0 */
    if (dy > 0) {
        return (E994Result){DIRECTION_DOWN, dy_u, dy_u};
    }
    if (dy < 0) {
        return (E994Result){DIRECTION_UP, dy_u, dy_u};
    }
    return (E994Result){DIRECTION_NONE, dy_u, dy_u};
}

/* object_classifyPanelDeltaDirection_800E994: inputs ax, ay, bx, by, alliance; outputs direction code, dy, flags */
Next object_classifyPanelDeltaDirection_800E994(void) {
    E994Result res = classify_direction(R0, R1, R2, R3, R4);
    R0 = res.code;
    R1 = res.dy;
    SET_FLAGS_CMP(res.flag_src, PANEL_DELTA_TOO_FAR);
    RETURN_TO_CALLER();
}

/* ── object_setCounterTime ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

enum { PLAYER_COUNTER_EFFECT_MASK = 1 << 3 };

/* Set the counter timer. Players require the corresponding battle effect. */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address) {
    AIData *ai_data = obj->AIDataPtr;
    u32 actor_type = ai_data->ActorType;
    CounterResult out;

    out.actor_type_or_mask = actor_type;
    out.ai_data = ai_data;
    out.collision_address = previous_collision_address;
    out.flag_lhs = actor_type;
    out.flag_rhs = ACTOR_TYPE_PLAYER;

    if (actor_type == ACTOR_TYPE_PLAYER) {
        u32 effects = call_GetBattleEffects();
        u32 counter_effect = effects & PLAYER_COUNTER_EFFECT_MASK;

        out.actor_type_or_mask = PLAYER_COUNTER_EFFECT_MASK;
        out.flag_lhs = counter_effect;
        out.flag_rhs = 0;
        if (counter_effect == 0) {
            return out;
        }
    }

    CollisionData *collision = obj->CollisionDataPtr;
    collision->CounterTimer = value;
    out.collision_address = (uintptr_t)collision;
    return out;
}

Next object_setCounterTime(void) {
    u32 value = R0;
    CounterResult res = set_counter_time(value, G(BattleObject, R5), R3);
    R0 = value;
    R1 = res.actor_type_or_mask;
    R2 = (uintptr_t)res.ai_data;
    R3 = res.collision_address;
    RETURN_TO_CALLER();
}

/* ── object_clearCollisionFlags2AndHalfwords80_800E9FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_sub_800E9FA(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

#define COLLISION_FLAGS2_TO_CLEAR 0x301FE
#define COLLISION_CLEAR_OFFSET    0x80
#define COLLISION_CLEAR_SIZE      0xE

/* Reset part of a battle object's collision state: clear a set of its flag2 bits,
 * then zero the 0xE bytes at offset 0x80 of its collision data. */
void reset_collision_state_sub_800E9FA(BattleObject *obj) {
    call_object_clearFlag2_sub_800E9FA(COLLISION_FLAGS2_TO_CLEAR, obj);

    CollisionData *collision_data = obj->CollisionDataPtr;
    call_ZeroFillByHalfword((uintptr_t)collision_data + COLLISION_CLEAR_OFFSET, COLLISION_CLEAR_SIZE);
}

/* object_clearCollisionFlags2AndHalfwords80_800E9FA(r5 = battle object); r3 is left as ZeroFillByHalfword leaves it */
Next object_clearCollisionFlags2AndHalfwords80_800E9FA(void) {
    reset_collision_state_sub_800E9FA(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearCollisionData ── */
/* battle_clearCollisionData: clear the object's collision flags, then zero the
 * collision-hit record area of its collision data. */
enum { COLLISION_FLAGS2_RESET_MASK = 0x301FE, HIT_RECORD_OFFSET = 0x80, HIT_RECORD_SIZE = 0xE };

/* layout as this function uses it: the hit record area of an object's collision data */
typedef struct {
    u8 pad_00[HIT_RECORD_OFFSET];
    u8 hitRecord[HIT_RECORD_SIZE];
} CollisionHitArea;

/* what the clear leaves for the caller: the zeroed block and the flag update's result */

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
void zero_fill_halfwords(u32 dest, u32 size);

CollisionClearResult clear_collision_data(BattleObject *object) {
    FlagUpdate update = clear_object_flags2(COLLISION_FLAGS2_RESET_MASK, object);
    CollisionHitArea *collisionData = (CollisionHitArea *)object->CollisionDataPtr;
    u32 hitRecordAddress = (uintptr_t)collisionData->hitRecord;
    zero_fill_halfwords(hitRecordAddress, HIT_RECORD_SIZE);
    return (CollisionClearResult){hitRecordAddress, HIT_RECORD_SIZE, update.flags};
}

/* battle_clearCollisionData(r5 = object) */
Next battle_clearCollisionData(void) {
    CollisionClearResult result = clear_collision_data(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearCollisionQueue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_battle_clearCollisionQueue(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

/* ObjectFlags2 bits cleared from the object (no name yet) */
#define COLLISION_FLAGS_TO_CLEAR 0x300EE

/* Queued damage amounts: u16 slots from PanelDamage1 up to, not including, PanelDamage6 */
#define COLLISION_QUEUE_SLOTS 5

/* Disable the object's collision and empty its queue, removing each queued
 * amount from the running total.
 * Returns the offset of the total (FinalDamage), which the original leaves in r3. */
u32 clear_collision_queue(BattleObject *object) {
    CollisionData *collision;
    u16 *queue;
    u32 total;
    u32 slot;

    call_object_clearFlag2_battle_clearCollisionQueue(COLLISION_FLAGS_TO_CLEAR, object);

    collision = object->CollisionDataPtr;
    collision->Enabled = 0;

    total = collision->FinalDamage;
    /* The queue slots are consecutive u16 fields starting at PanelDamage1 */
    queue = &collision->PanelDamage1;
    for (slot = 0; slot < COLLISION_QUEUE_SLOTS; slot++) {
        total -= queue[slot];
        queue[slot] = 0;
    }
    /* Clears the 32-bit queue end at PanelDamage6 */
    collision->PanelDamage6 = 0;
    collision->MoodDamage = 0;
    collision->FinalDamage = total;

    return offsetof(CollisionData, FinalDamage);
}

/* battle_clearCollisionQueue(r5 = battle object) -> r3 */
Next battle_clearCollisionQueue(void) {
    R3 = clear_collision_queue(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_subtractBlockHalfwordsFromHalfword80_800EA4E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_sub_800EA4E(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

enum {
    CLEARED_COLLISION_FLAGS2 = 0x301FE, /* ObjectFlags2 bits dropped with the collision state */
    SUBTRACTED_DAMAGE_SLOTS = 5         /* panel damage halfwords taken off the final damage */
};

/* Clears the object's collision damage state. The panel damage slots are
 * subtracted from the final damage and zeroed. A positive remainder becomes the
 * new final damage; otherwise the final damage and the first slot are set to 1. */
static void clear_object_state(BattleObject *object) {
    call_object_clearFlag2_sub_800EA4E(CLEARED_COLLISION_FLAGS2, object);

    CollisionData *collision = object->CollisionDataPtr;
    collision->Enabled = 0;

    s32 remaining = collision->FinalDamage;
    u16 *panel_damage = &collision->PanelDamage1;
    for (s32 slot = 0; slot < SUBTRACTED_DAMAGE_SLOTS; slot++) {
        remaining -= panel_damage[slot];
        panel_damage[slot] = 0;
    }
    collision->MoodDamage = 0;

    if (remaining > 0) {
        collision->FinalDamage = remaining;
        return;
    }

    /* Nothing left: reload the collision data pointer (as the original does) and mark it with 1. */
    collision = object->CollisionDataPtr;
    collision->FinalDamage = 1;
    collision->PanelDamage1 = 1;
}

/* object_subtractBlockHalfwordsFromHalfword80_800EA4E: clears the collision damage state of a battle object. No outputs. */
Next object_subtractBlockHalfwordsFromHalfword80_800EA4E(void) {
    clear_object_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_slowTickTimers ── */
/* Slow-tick the battle timers: halve each per-hit collision timer in the
 * object's collision data (rounding up), and take what is left in each off the
 * master slow timer.
 * Reports whether the master slow timer kept its previous value (nothing was
 * taken off it this tick), and returns the collision data pointer along with
 * the master timer offset. */

enum {
    MASTER_SLOW_TIMER_POSITION = 0x80, /* where the master slow timer sits in the collision data */
    HIT_TIMER_COUNT = 5
};

/* Timer part of the collision data, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    u16 MasterSlowTimer;
    u16 HitTimers[HIT_TIMER_COUNT];
} SlowTickTimers;

SlowTickResult battle_slowTickTimers_typed(BattleObject *battleObject) {
    SlowTickResult out;
    SlowTickTimers *timers = (SlowTickTimers *)battleObject->CollisionDataPtr;

    u32 masterTotal = timers->MasterSlowTimer;
    u32 oldMasterTotal = masterTotal;

    for (u32 hit = 0; hit < HIT_TIMER_COUNT; hit++) {
        u32 halfTicks = (timers->HitTimers[hit] + 1) >> 1; /* halve, rounding up */
        masterTotal -= halfTicks;
        timers->HitTimers[hit] = halfTicks;
    }

    timers->MasterSlowTimer = masterTotal;

    out.unchanged = (masterTotal == oldMasterTotal);
    out.collData = (uintptr_t)timers;
    out.masterTimerOffset = MASTER_SLOW_TIMER_POSITION;
    return out;
}

/* Entry point: takes the battle object; hands back the "unchanged" flag, the
 * collision data pointer and the master timer offset. */
Next battle_slowTickTimers(void) {
    SlowTickResult res = battle_slowTickTimers_typed(G(BattleObject, R5));
    R0 = res.unchanged;
    R2 = res.collData;
    R3 = res.masterTimerOffset;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearFlag2Bits301FE_800EABA ── */
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);

enum {
    /* ObjectFlags2 bits 1-8, 16 and 17 */
    CLEARED_OBJECT_FLAGS2 = 0x301FE
};

/* Clear a fixed set of the battle object's ObjectFlags2 bits.
 * Returns the mask of cleared bits. */
u32 clear_object_flag_0x301FE(BattleObject *object) {
    clear_object_flags2(CLEARED_OBJECT_FLAGS2, object);
    return CLEARED_OBJECT_FLAGS2;
}

Next battleObject_clearFlag2Bits301FE_800EABA(void) {
    clear_object_flag_0x301FE(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_settleCollisionCounters ── */
/* battle_settleCollisionCounters (0800EAC4): the collision data holds a pending
 * hit count and a running counter. Clear the pending count and subtract it from
 * the running counter. Returns the running counter's offset in the collision
 * data (the original leaves it behind as a result). */
#define COLLISION_COUNTER_OFS 0x80

u32 settle_collision_counters(BattleObject *object) {
    Rec_settle_collision_counters_collision *collision =
        (Rec_settle_collision_counters_collision *)object->CollisionDataPtr;

    u16 pendingHits = collision->unk_84;
    collision->unk_84 = 0;

    collision->unk_80 -= pendingHits;

    return COLLISION_COUNTER_OFS;
}

Next battle_settleCollisionCounters(void) {
    R3 = settle_collision_counters(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_recoverFromHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_battle_recoverFromHit(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_battle_recoverFromHit(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

enum {
    HIT_RECOVERY_CLEARED_FLAGS2 = 0x301FE, /* ObjectFlags2 bits dropped when a hit ends */
    HIT_STATUS_HALFWORDS = 7
};

/* Collision data, layout as this function uses it: only the hit status block is described. */
typedef struct {
    u8 pad_00[0x80];
    u16 HitStatus[HIT_STATUS_HALFWORDS];
} CollisionHitStatus;

/* battle_recoverFromHit: ends a battle object's hit state. Clears its hit-related collision
 * flags, zero-fills the hit status block of its collision data, then zeroes the hit-stun timer
 * and the first status-effect timer. */
void battle_recoverFromHit_impl(BattleObject *object) {
    call_object_clearFlag2_battle_recoverFromHit(HIT_RECOVERY_CLEARED_FLAGS2, object);

    /* The collision data pointer is read again after the first call, as the original does. */
    CollisionHitStatus *status = (CollisionHitStatus *)object->CollisionDataPtr;
    call_ZeroFillByHalfword_battle_recoverFromHit((uintptr_t)status->HitStatus, sizeof(status->HitStatus));

    CollisionData *collision = object->CollisionDataPtr;
    collision->HitStunTimer = 0;
    collision->ParalyzeTimer = 0;
}

/* battle_recoverFromHit: takes the battle object; it has no outputs of its own. */
Next battle_recoverFromHit(void) {
    battle_recoverFromHit_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── nullsub_800EAF6 ── */
/* nullsub_800EAF6: push {r4,r6,r7,lr} / pop {r4,r6,r7,pc}.
 * The pushed values are popped back unchanged, so r4, r6, r7 and SP end
 * as they started, and control returns to the caller through LR.
 * The stack slots written by the push are scratch below SP and are not
 * reproduced here. */
static void return_to_caller_unchanged_sub_800EAF6(void) {
    /* Nothing to do: the register save and restore cancel out. */
}

/* nullsub_800EAF6 (THUMB, 0800EAF6): inputs lr, outputs none, preserved r4 r6 r7. */
Next nullsub_800EAF6(void) {
    return_to_caller_unchanged_sub_800EAF6();
    RETURN_TO_CALLER();
}

/* ── object_setInvulnerableTime ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Start the object's invulnerability timer and raise the matching object flag.
 * Returns what setting the flag produced. */
SetFlagResult start_invulnerability(BattleObject *obj, u16 frames) {
    obj->CollisionDataPtr->InvulnerabilityTimer = frames;
    return object_set_flag1(OBJECT_FLAGS_INVULNERABLE, obj);
}

/* Make a battle object invulnerable for `frames` frames. */
void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames) {
    start_invulnerability(obj, frames);
}

/* object_setInvulnerableTime(r0 = frames, r5 = battle object) -> r1 = its collision data */
Next object_setInvulnerableTime(void) {
    SetFlagResult result = start_invulnerability(G(BattleObject, R5), (u16)R0);
    R1 = (u32)(uintptr_t)result.collisionData;
    RETURN_TO_CALLER();
}

/* ── object_clearInvulnerableTime ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

enum {
    CLEAR_MASK_INVULNERABLE = 8 /* ObjectFlags1 bit of post-hit invulnerability */
};

/* Zero the invulnerability timer in the object's collision data, then clear the
 * invulnerable flag. Returns what the flag clear reports. */
ObjectFlagsResult end_invulnerability(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    collision->InvulnerabilityTimer = 0;
    return clear_object_flags(CLEAR_MASK_INVULNERABLE, object);
}

/* object_clearInvulnerableTime: end a battle object's post-hit invulnerability. */
void clear_invulnerable_time(BattleObject *object) {
    end_invulnerability(object);
}

/* object_clearInvulnerableTime(r5 = object) -> r1 = collision data, r2 = flags */
Next object_clearInvulnerableTime(void) {
    ObjectFlagsResult result = end_invulnerability(G(BattleObject, R5));
    R1 = result.collision_data;
    R2 = result.flags;
    RETURN_TO_CALLER();
}

/* ── object_setHalf22AndFlag4000_800EB18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_800EB18(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

/* object_setHalf22AndFlag4000_800EB18: stores the low halfword of its argument into the sub-struct
 * pointed to by object+0x54, then sets flag 0x4000 on the object. */
#define OBJECT_FLAG_SET_4000 0x4000

static void store_value_and_set_flag(u32 value, BattleObject *object) {
    CollisionData *substruct = object->CollisionDataPtr;
    substruct->StatusEffectTimer8 = value;
    call_object_setFlag1_sub_800EB18(OBJECT_FLAG_SET_4000, object);
}

/* object_setHalf22AndFlag4000_800EB18(r0 = value, r5 = object) -> - */
Next object_setHalf22AndFlag4000_800EB18(void) {
    store_value_and_set_flag(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyFlattenHitStatus_800EB26 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2(u32 flagsToSet, BattleObject *battleObject) {
    object_setFlag2_update(flagsToSet, battleObject);
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_battle_applyFlattenHitStatus_800EB26(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

/* battle_applyFlattenHitStatus_800EB26: 0800EB26-0800EB4E THUMB, bn6f object.s:6276 */
/*   inputs:  r5 (object) lr
 *   outputs: -
 *   clobbers (unused by callers): nz c v r0 r1 r2 r3 lr
 *   preserved: - */

#define COLLISION_FLAG_HIT    0x40u /* set in FlagsFromCollision when this object was hit */
#define STATUS_EFFECT_FLATTEN 0x12u /* status written when the hit is applied */
#define STATUS_EXEMPT_MIN     0x60u /* statuses 0x60..0x65 are not overwritten */
#define STATUS_EXEMPT_MAX     0x65u
#define OBJECT_FLAG2_BIT_4000 0x4000u /* flag bit passed to object_setFlag2 */
#define OBJECT_FLAG2_CLEAR_ID 6u      /* flag id passed to object_clearFlag2 */

/* If the object was hit and its final status is not in the exempt range,
 * set the flatten status and update the object's flag2 bits. */
void apply_flatten_hit_status(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;

    if ((collision->FlagsFromCollision & COLLISION_FLAG_HIT) == 0) {
        return;
    }

    u8 status = collision->StatusEffectFinal;
    if (status >= STATUS_EXEMPT_MIN && status <= STATUS_EXEMPT_MAX) {
        return;
    }

    collision->StatusEffectFinal = STATUS_EFFECT_FLATTEN;
    call_object_setFlag2(OBJECT_FLAG2_BIT_4000, object);
    call_object_clearFlag2_battle_applyFlattenHitStatus_800EB26(OBJECT_FLAG2_CLEAR_ID, object);
}

/* Thin adapter: no results or flags to return. */
Next battle_applyFlattenHitStatus_800EB26(void) {
    apply_flatten_hit_status(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateFlags2IfWord70Bit40_800EB4E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2_sub_800EB4E(u32 flagsToSet, BattleObject *battleObject) {
    object_setFlag2_update(flagsToSet, battleObject);
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_sub_800EB4E(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

enum {
    TRIGGER_COLLISION_FLAG = 0x40,  /* collision flag that gates the update */
    TRIGGERED_STATUS_EFFECT = 0x12, /* final status effect written when triggered */
    TRIGGERED_SET_FLAGS2 = 0x4000,  /* object flags 2 bits set when triggered */
    TRIGGERED_CLEAR_FLAGS2 = 6      /* object flags 2 bits cleared when triggered */
};

/* When the object's collision flags have the trigger bit, set its final status
 * effect and update its flags 2 word. */
static void update_object_when_flagged(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    if ((collision->FlagsFromCollision & TRIGGER_COLLISION_FLAG) == 0) {
        return;
    }
    collision->StatusEffectFinal = TRIGGERED_STATUS_EFFECT;
    call_object_setFlag2_sub_800EB4E(TRIGGERED_SET_FLAGS2, object);
    call_object_clearFlag2_sub_800EB4E(TRIGGERED_CLEAR_FLAGS2, object);
}

/* battle_updateFlags2IfWord70Bit40_800EB4E(r5 = object) -> no outputs */
Next battle_updateFlags2IfWord70Bit40_800EB4E(void) {
    update_object_when_flagged(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_findPlayerByAlliance_800EB6C ── */
InvertResult battle_network_invert(u32 value);
PlayerSearch search_player_actor(u32 alliance, u32 version);
u32 object_read_flags(BattleObject *object);

/* Looks for a blinded player opposing this alliance. The result is 0 if that
 * player object is found and has OBJECT_FLAGS_BLIND set, and 1 otherwise,
 * including when there is no such player object. The lookup is skipped when the
 * network-inverted alliance is 0, which also leaves the carry flag as it was.
 * The player side read by the network invert is stored through player_side
 * before the player search runs.
 * The original also loads the toolkit's battle state pointer here, but nothing
 * reads that value, so the load is dropped. */
BlindLookup look_up_blinded_player(u32 alliance, bool carry, u32 *player_side) {
    BlindLookup lookup = {1, carry};

    InvertResult inverted = battle_network_invert(alliance);
    *player_side = inverted.player_side;
    if (inverted.result == 0) {
        return lookup;
    }

    PlayerSearch player_search = search_player_actor(alliance ^ 1, *player_side);
    *player_side = player_search.version;
    BattleObject *player = player_search.found.actor;
    lookup.carry = false;
    if (player == NULL) {
        return lookup;
    }

    if (object_read_flags(player) & OBJECT_FLAGS_BLIND) {
        lookup.result = 0;
    }
    return lookup;
}

/* Returns 0 if the player opposing this alliance is blinded, else 1. */
u32 find_player_by_alliance(u32 alliance) {
    u32 player_side;
    return look_up_blinded_player(alliance, false, &player_side).result;
}

/* battle_findPlayerByAlliance_800EB6C(alliance) -> result, carry
 * The original restores its saved callee registers on exit, so their entry values
 * are put back here after the callees have run. nz and V are clobbered. */
Next battle_findPlayerByAlliance_800EB6C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    BlindLookup lookup = look_up_blinded_player(R0, CARRY_FLAG(), &R2);
    R0 = lookup.result;
    cpu.c = lookup.carry;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_spawnHiteffect ── */
BattlePauseQuery query_battle_paused(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
ChildEffectLinkRecord_80E08C4 spawn_linked_child_effect_80E08C4(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

enum { SOUND_OBJECT_HIT = 0x6E, HIT_EFFECT_TYPE = 8, HIT_EFFECT_JITTER = 15 };

#define COLLISION_FLAG_SPAWN_HIT_EFFECT 0x20000u
#define HIT_EFFECT_Z_LIFT               (0x10u << 16) /* 16.0 in 16.16 fixed point */

/* The battle object's position, starting at its X member (layout as this function uses it). */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} HitEffectCoords;

/* The result of the hit effect, plus the two further values it leaves behind. */

/* When a collision lands on this battle object, play the hit sound and spawn a
 * hit spark over it. Does nothing while the battle is paused, or if the
 * collision flags don't ask for a hit effect. */
HitEffectOutcome spawn_hit_effect_outcome(BattleObject *target, u32 sound_param, u32 pool_value, bool carry,
                                          bool overflow) {
    BattlePauseQuery pause = query_battle_paused();
    if (pause.paused != 0) {
        return (HitEffectOutcome){{(uintptr_t)pause.game_state, carry, overflow}, sound_param, pool_value};
    }

    CollisionData *collision = target->CollisionDataPtr;
    if ((collision->FlagsFromCollision & COLLISION_FLAG_SPAWN_HIT_EFFECT) == 0) {
        return (HitEffectOutcome){{COLLISION_FLAG_SPAWN_HIT_EFFECT, carry, overflow}, sound_param, pool_value};
    }

    play_sound_effect(SOUND_OBJECT_HIT, sound_param);

    /* Lift the spark above the object, then jitter its coordinates. */
    const HitEffectCoords *coords = (const HitEffectCoords *)&target->X;
    u32 x = coords->x;
    u32 y = coords->y;
    u32 z = coords->z + HIT_EFFECT_Z_LIFT;
    /* the jitter only hands the kept values back; y is not changed */
    VarianceResult jittered = add_random_variance_to_two_coords(x, z, HIT_EFFECT_JITTER, y, 0, 0, 0);

    ChildEffectLinkRecord_80E08C4 effect =
        spawn_linked_child_effect_80E08C4(jittered.x, y, jittered.y, HIT_EFFECT_TYPE, target);

    /* the spawner always finishes with carry and overflow clear */
    return (HitEffectOutcome){{effect.child.list_head_or_slot_map, false, false},
                              effect.child.neighbor_or_slot_mask,
                              effect.child.z_or_pool_end};
}

HitEffectResult spawn_hit_effect(BattleObject *object, u32 soundArg, bool carry, bool overflow) {
    return spawn_hit_effect_outcome(object, soundArg, 0, carry, overflow).result;
}

/* object_spawnHiteffect(r2 = passed to the sound call, r5 = battle object) */
Next object_spawnHiteffect(void) {
    u32 savedR4 = R4, savedR6 = R6; /* the original keeps these */
    HitEffectOutcome outcome = spawn_hit_effect_outcome(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = outcome.result.r1;
    R2 = outcome.sound_param, R3 = outcome.pool_value;
    R4 = savedR4, R6 = savedR6;
    cpu.c = outcome.result.carry;
    cpu.v = outcome.result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_getEnemyByNameRange ── */
/* object_getEnemyByNameRange (0800EBD4): scan the four actor slots of one battle-state
 * actor set and append every living object whose NameID lies in [minNameId, maxNameId]
 * to outList. Returns how many were appended.
 * The original's push/pop restores r4-r7, so the adapter leaves them alone. */
enum { ENEMY_SLOT_COUNT = 4 };

u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex) {
    /* The player and opponent actor sets lie back to back, ENEMY_SLOT_COUNT object pointers each. */
    BattleObject **actorSet =
        (BattleObject **)eToolkit.BattleStatePtr->AlivePlayerActors + actorSetIndex * ENEMY_SLOT_COUNT;
    u32 found = 0;

    for (u32 slot = 0; slot < ENEMY_SLOT_COUNT; slot++) {
        BattleObject *actor = actorSet[slot];
        if (actor == NULL) {
            continue;
        }

        s32 nameId = actor->NameID;
        if (nameId < minNameId || nameId > maxNameId) {
            continue;
        }

        *outList++ = actor;
        found++;
    }
    return found;
}

/* object_getEnemyByNameRange(r0 = out list, r1 = min NameID, r2 = max NameID, r3 = actor set) -> r0 = count
 * The loop always leaves r3 at ENEMY_SLOT_COUNT. */
Next object_getEnemyByNameRange(void) {
    R0 = collect_enemies_in_name_range(G(BattleObject *, R0), (s32)R1, (s32)R2, R3);
    R3 = ENEMY_SLOT_COUNT;
    RETURN_TO_CALLER();
}

/* ── battle_collectSlotPtrsByHalf28Range_800EC08 ── */
enum { SLOTS_PER_GROUP = 4 };

/* Battle state block, layout as this function uses it: groups of object slots. */
typedef struct {
    u8 pad_00[0xD0];
    Rec_collect_matching_objects_object *SlotGroups[][SLOTS_PER_GROUP];
} CollectBattleSlots;

/* Collect the battle objects in one slot group whose halfword at unk_28
 * lies in [minValue, maxValue]. Each match pointer is written to outList in turn.
 * Returns the number of matches. */
static u32 collect_matching_objects(Rec_collect_matching_objects_object **outList, s32 minValue, s32 maxValue,
                                    u32 slotGroup) {
    CollectBattleSlots *battleSlots = (CollectBattleSlots *)eToolkit.BattleStatePtr;
    Rec_collect_matching_objects_object **groupSlots = battleSlots->SlotGroups[slotGroup];
    u32 matchCount = 0;

    for (u32 i = 0; i < SLOTS_PER_GROUP; i++) {
        Rec_collect_matching_objects_object *object = groupSlots[i];
        if (object == NULL) {
            continue;
        }

        s32 value = object->unk_28;
        if (value < minValue || value > maxValue) {
            continue;
        }

        outList[matchCount] = object;
        matchCount++;
    }
    return matchCount;
}

/* battle_collectSlotPtrsByHalf28Range_800EC08(r0 = out list, r1 = min, r2 = max, r3 = slot group) -> r0 = match count */
Next battle_collectSlotPtrsByHalf28Range_800EC08(void) {
    R0 = collect_matching_objects(G(Rec_collect_matching_objects_object *, R0), (s32)R1, (s32)R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_objectSetFlag2Bit8000_800EC3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline u32 call_object_setFlag2_sub_800EC3C(u32 flagsToSet, BattleObject *battleObject) {
    return object_setFlag2_update(flagsToSet, battleObject).flags2;
}

enum {
    /* the "flags 2" bit that this function sets on a battle object */
    OBJECT_FLAG2_MARKED_BY_THIS_CALL = 0x8000
};

/* Sets one "flags 2" bit in the battle object's collision data.
 * Returns the flags 2 value that object_setFlag2 hands back. */
u32 set_object_flag2_8000(BattleObject *object) {
    return call_object_setFlag2_sub_800EC3C(OBJECT_FLAG2_MARKED_BY_THIS_CALL, object);
}

/* battle_objectSetFlag2Bit8000_800EC3C(r0 = object) -> r2. The original restores r5 from the stack
 * on return, so the adapter puts the caller's r5 back after the call. */
Next battle_objectSetFlag2Bit8000_800EC3C(void) {
    u32 saved_r5 = R5;
    R2 = set_object_flag2_8000(G(BattleObject, R0));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── GetAllianceDependentPanelParamArgs2 ── */
/* A pair of panel parameters, picked by which side an object is on. */

/* Look up the object's alliance row in a table of panel parameter pairs. */
PanelParamArgs get_alliance_panel_params(const PanelParamArgs *table, BattleObject *object) {
    const PanelParamArgs *row = &table[object->Alliance];
    PanelParamArgs args;

    args.first = row->first;
    args.second = row->second;
    return args;
}

/* GetAllianceDependentPanelParamArgs2(table, battle object) -> first and second panel parameter words */
Next GetAllianceDependentPanelParamArgs2(void) {
    PanelParamArgs args = get_alliance_panel_params(G(PanelParamArgs, R3), G(BattleObject, R5));
    R2 = args.first;
    R3 = args.second;
    RETURN_TO_CALLER();
}

/* ── selectVirusOrNaviNamesAndWhich_800EC56 ── */
/* Largest battle chip ID that belongs to the Virus chip-name table. Navi chip IDs are above it. */
enum { MAX_VIRUS_CHIP_ID = 0xFF };

/* Result of selecting a chip-name table: the table's text script address and
 * the chip index (low byte of the selector) that the caller uses within it. */

/* Signed selector <= MAX_VIRUS_CHIP_ID uses the Virus chip-name table, larger values use
 * the Navi chip-name table. The chip index is always the low byte. */
ChipNameSelection select_chip_name_table(u32 selector) {
    ChipNameSelection result;
    if ((s32)selector <= MAX_VIRUS_CHIP_ID) {
        result.textScript = A_TextScriptVirusChipNames;
    } else {
        result.textScript = A_TextScriptNaviChipNames;
    }
    result.chipIndex = selector & 0xFF;
    return result;
}

/* selectVirusOrNaviNamesAndWhich_800EC56(r0 = selector) -> r0 = text script, r1 = chip index */
Next selectVirusOrNaviNamesAndWhich_800EC56(void) {
    ChipNameSelection selection = select_chip_name_table(R0);
    R0 = selection.textScript;
    R1 = selection.chipIndex;
    RETURN_TO_CALLER();
}

/* ── battle_findZeroWordAt94Or98_800EC66 ── */
/* The two words at battle state +0x94 and +0x98, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x94];
    u32 unk_94;
    u32 unk_98;
} BattleStateWordPairRecord;

/* Checks whether both words of the battle state's pair are non-zero; the second
 * is only read when the first is set. The adapter discards the answer. */
static bool battle_state_slot_pair_set(void) {
    BattleStateWordPairRecord *pair = (BattleStateWordPairRecord *)eToolkit.BattleStatePtr;
    if (pair->unk_94 == 0) {
        return false;
    }
    return pair->unk_98 != 0;
}

/* battle_findZeroWordAt94Or98_800EC66(r10 = toolkit, lr = return) -> no outputs */
Next battle_findZeroWordAt94Or98_800EC66(void) {
    (void)battle_state_slot_pair_set();
    RETURN_TO_CALLER();
}

/* ── battle_computeEnemyEncounterRarity_800EC80 ── */
enum {
    VERSION_CAP_BASE = 5, /* the tier bonus of a type-0 enemy is at most this minus its version */
};

u32 stub_return_zero_stub_returnZero_8000E30(void);
/* generated wrapper: stub_returnZero_8000E30 calls its typed function stub_return_zero_stub_returnZero_8000E30 directly (C values, no guest registers) */
static inline s32 call_stub_returnZero(void) {
    u32 result = stub_return_zero_stub_returnZero_8000E30();
    return (s32)result;
}

u32 current_navi_stat_tier(void);
/* generated wrapper: getCurNaviStatTier_8014150 calls its typed function current_navi_stat_tier directly (C values, no guest registers) */
static inline s32 call_cur_navi_stat_tier(void) {
    u32 result = current_navi_stat_tier();
    return (s32)result;
}

EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_adjust_enemy_index_info *call_enemy_version_and_actor_type(u32 enemy_idx) {
    u32 offset;
    Rec_adjust_enemy_index_info *result =
        G(Rec_adjust_enemy_index_info, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

/* Raise an enemy index by twice the current navi stat tier, capped by the
 * enemy's version, for enemies whose actor type is 0. Other actor types pass
 * the index through unchanged. (The original binary also contains a dead
 * actor-type-1 branch capping with 2 - version; it is unreachable and omitted.) */
u32 adjust_enemy_index(u32 enemy_idx) {
    s32 bonus = call_stub_returnZero(); /* floor value; the stub always yields 0 */
    s32 tier = call_cur_navi_stat_tier();
    if (tier > bonus) {
        bonus = tier;
    }

    Rec_adjust_enemy_index_info *info = call_enemy_version_and_actor_type(enemy_idx);
    u32 actor_type = info->unk_01;
    if (actor_type != 0) {
        return enemy_idx;
    }

    s32 version_cap = VERSION_CAP_BASE - info->unk_00; /* higher version -> smaller cap */
    if (version_cap <= 0) {
        return enemy_idx;
    }

    s32 doubled = bonus + bonus;
    if (doubled > version_cap) {
        doubled = version_cap;
    }
    return enemy_idx + doubled;
}

/* battle_computeEnemyEncounterRarity_800EC80(r0 = enemy_idx) -> r0 (r4/r5/r6/r7 preserved) */
Next battle_computeEnemyEncounterRarity_800EC80(void) {
    R0 = adjust_enemy_index(R0);
    RETURN_TO_CALLER();
}

/* ── ai_resetAIDataSlots_800ED00 ── */
#define AI_DATA_SLOT_COUNT_ai_resetAIDataSlots_800ED00  8
#define AI_DATA_SLOT_STRIDE_ai_resetAIDataSlots_800ED00 0x100
#define AI_DATA_FIRST_OWNER_MASK                        0x80000000u

/* Assign each AI slot a unique owner bit, highest bit first, then free all slots. */
u32 reset_ai_data_slots(void) {
    u32 owner_mask = AI_DATA_FIRST_OWNER_MASK;
    u32 i;

    for (i = 0; i < AI_DATA_SLOT_COUNT_ai_resetAIDataSlots_800ED00; i++) {
        eAIData[i].unk_7C = owner_mask;
        owner_mask >>= 1;
    }

    eUsedAIDataBitfield = 0;

    u32 result;
    result = AI_DATA_SLOT_STRIDE_ai_resetAIDataSlots_800ED00;
    return result;
}

Next ai_resetAIDataSlots_800ED00(void) {
    u32 result = reset_ai_data_slots();
    RETURN_TO_CALLER();
}

/* ── object_createAIData ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_object_createAIData(u32 addr, u32 num_bytes) {
    zero_fill_by_word(addr, num_bytes);
}

#define AI_DATA_FIRST_SLOT_BIT 0x80000000u /* slot 0 is the top bit of the used bitfield */

/* Size of each part of a slot, and how many bytes of it are cleared. */
enum {
    AI_DATA_SLOT_COUNT = 8,
    AI_DATA_BYTES = 0x80,
    AI_DATA_CLEAR_BYTES = 0x7C,
    AI_STATE_BYTES = 0x20,
    AI_STATE_CLEAR_BYTES = 0x20,
    AI_ATTACK_VARS_BYTES = 0x60,
    AI_ATTACK_VARS_CLEAR_BYTES = 0x50
};

/* One eAIData slot: AIData, AIState and AIAttackVars, layout as this function uses it. */
typedef struct {
    u8 aiData[AI_DATA_BYTES];
    u8 aiState[AI_STATE_BYTES];
    u8 attackVars[AI_ATTACK_VARS_BYTES];
} AIDataSlot;

/* What the original leaves behind for its callers. */

/* Allocate the first free AI data slot for a battle object. The 8 slots are
 * tracked in the top byte of eUsedAIDataBitfield, bit 31 = slot 0, and live
 * back to back starting at eAIData. On success the slot's bit is set and its
 * AIData/AIState/AIAttackVars fields are cleared. */
AIDataAlloc create_ai_data(u32 passThrough) {
    u32 *usedBitsAddr = &eUsedAIDataBitfield;
    u32 usedBits = *usedBitsAddr;
    u32 slotBit = AI_DATA_FIRST_SLOT_BIT;

    for (u32 slot = 0; slot < AI_DATA_SLOT_COUNT; slot++) {
        if ((usedBits & slotBit) == 0) {
            usedBits |= slotBit; /* mark the slot as used */
            *usedBitsAddr = usedBits;

            Rec_eAIData *block = &eAIData[slot];
            AIDataSlot *parts = (AIDataSlot *)block;
            call_zero_fill_by_word_object_createAIData((uintptr_t)parts->aiData, AI_DATA_CLEAR_BYTES);
            call_zero_fill_by_word_object_createAIData((uintptr_t)parts->aiState, AI_STATE_CLEAR_BYTES);
            call_zero_fill_by_word_object_createAIData((uintptr_t)parts->attackVars, AI_ATTACK_VARS_CLEAR_BYTES);

            AIDataAlloc ok = {block, passThrough};
            return ok;
        }
        slotBit >>= 1;
    }

    /* No free slot: return NULL, bitfield left untouched. */
    AIDataAlloc full = {NULL, passThrough};
    return full;
}

/* object_createAIData: () -> Nullable<* AIData> */
Next object_createAIData(void) {
    AIDataAlloc res = create_ai_data(R5);
    R0 = (u32)(uintptr_t)res.block;
    R5 = res.passThrough;
    RETURN_TO_CALLER();
}
