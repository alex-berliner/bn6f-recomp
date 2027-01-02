/*
 * battle/collision.c
 * Collision data of battle objects: create, set up, hit results, status effects and barriers.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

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

/* the first collision slot gets the top bit, each following slot the next lower one */
#define FIRST_SLOT_INDEX_BIT 0x80000000u

/* Clear the hit data of every collision slot: clear the active-collision
 * bitfield, zero each slot's memory block and tag it with its index bit (top
 * bit first, down to bit 0), then clear the collision scratch buffer. */
void collision_reset_all_hit_data(void) {
    u32 slot_index_bit = FIRST_SLOT_INDEX_BIT;
    CollisionData *slot;

    eActiveCollisionDataBitfield = 0;
    slot = eToolkit.CollisionDataPtr;

    while (slot_index_bit != 0) {
        call_ZeroFillByWord_collision_resetAllHitData_801986C((uintptr_t)slot, sizeof(CollisionData));
        slot->CollisionIndexBit = slot_index_bit;
        slot++;
        slot_index_bit >>= 1;
    }

    call_clearScratchBuffer_2034F60_8019FA4();
}

/* collision_resetAllHitData_801986C: entry point. */
Next collision_resetAllHitData_801986C(void) {
    collision_reset_all_hit_data();
    RETURN_TO_CALLER();
}

/* ── object_createCollisionData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_object_createCollisionData(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

#define COLLISION_FIRST_SLOT_BIT 0x80000000u
#define COLLISION_HEAD_SIZE      0x44
#define COLLISION_TAIL_SIZE      0x60

/* Claim the first free collision slot and attach it to the battle object. */
CollisionAlloc create_collision_data(BattleObject *object) {
    CollisionData *data = eToolkit.CollisionDataPtr;
    u32 active = eActiveCollisionDataBitfield;
    u32 slot_bit = COLLISION_FIRST_SLOT_BIT;

    /* Slots are tracked from the highest bit down. */
    while (active & slot_bit) {
        data++;
        slot_bit >>= 1;
        if (slot_bit == 0) {
            CollisionAlloc full = {NULL, 0, active, A_eActiveCollisionDataBitfield, 0, 0};
            return full;
        }
    }

    active |= slot_bit;
    eActiveCollisionDataBitfield = active;

    /* Clear both regions, preserving the word between them. */
    call_ZeroFillByWord_object_createCollisionData((uintptr_t)data, COLLISION_HEAD_SIZE);
    call_ZeroFillByWord_object_createCollisionData((uintptr_t)&data->StatusEffectObjectPtr, COLLISION_TAIL_SIZE);

    /* Mark the slot active. */
    *(u8 *)data = 1;
    object->CollisionDataPtr = data;

    CollisionAlloc created = {data, 1, active, A_eActiveCollisionDataBitfield, 0, 1};
    return created;
}

/* object_createCollisionData(r5 = battle object, r10 = toolkit) -> r0 = collision data or 0 */
Next object_createCollisionData(void) {
    CollisionAlloc result = create_collision_data(G(BattleObject, R5));
    R0 = (u32)(uintptr_t)result.data;
    R1 = result.r1;
    R2 = result.active;
    RETURN_TO_CALLER();
}

/* ── object_freeCollisionData ── */
/* Disable the collision data and release its slot in the active pool. */
void free_collision_data(CollisionData *collisionData) {
    if (collisionData == 0) {
        return;
    }

    collisionData->Enabled = 0;

    u32 slotBit = collisionData->CollisionIndexBit;
    u32 activeSlots = eActiveCollisionDataBitfield;
    eActiveCollisionDataBitfield = activeSlots & ~slotBit;
}

Next object_freeCollisionData(void) {
    free_collision_data(G(CollisionData, R0));
    RETURN_TO_CALLER();
}

/* ── object_applySelfCollision_8019F44 ── */
PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high);

/* object_applySelfCollision_8019F44: 08019F44-08019F86 THUMB, bn6f asm00_2.s:22996
 *
 * Applies the packed bits of the object's SelfDamage halfword:
 *   bits 0-10: damage, kept in the field
 *   bit 15:    double the damage
 *   bit 14:    set StatusEffectBase to paralysis and HitModifierBase to 1
 *   bit 13:    set the bug to inflict (SELF_DAMAGE_BIT13_BUG) and stop
 *   bit 12:    set the bug to inflict (SELF_DAMAGE_BIT12_BUG)
 *
 * The overflow flag ends clear unless the bug setter's addition overflows. */
enum {
    SELF_DAMAGE_MASK = 0x7FF,
    SELF_DAMAGE_DOUBLE_BIT = 0x8000,
    SELF_DAMAGE_PARALYZE_BIT = 0x4000,
    SELF_DAMAGE_BIT13_BUG_BIT = 0x2000,
    SELF_DAMAGE_BIT12_BUG_BIT = 0x1000,
    SELF_DAMAGE_BIT13_BUG = 0xF8,
    SELF_DAMAGE_BIT12_BUG = 0xF7,
    DAMAGE_PARALYZE_STATUS_EFFECT = 0x10,
    BUG_PARAM_SET_RESULT = 0x12 /* what set_collision_packed_param's caller gets back */
};
#define ADDS_ALL_ONES 0xFFFFFFFFu

/* Everything the self-damage resolution leaves for its caller. */

/* Set the bug a hit inflicts and record what the setter leaves behind. */
static void set_self_damage_bug(SelfDamageOutcome *outcome, u32 bug, u32 param_high, BattleObject *battle_object) {
    PackedParamResult packed = set_collision_packed_param(battle_object, bug, param_high);

    outcome->value = BUG_PARAM_SET_RESULT;
    outcome->bug_packed = packed.packed;
    outcome->collision_addr = (uintptr_t)packed.collisionData;
    /* Carry and overflow of the setter's addition of the two parameters. */
    outcome->carry = packed.packed < packed.highBits;
    outcome->overflow = ((~(packed.highBits ^ bug) & (packed.highBits ^ packed.packed)) >> 31) != 0;
}

SelfDamageOutcome resolve_self_damage(CollisionData *collision, u32 param_high, BattleObject *battle_object,
                                      u32 collision_addr) {
    u32 word = collision->SelfDamage;
    u32 damage = word & SELF_DAMAGE_MASK;
    SelfDamageOutcome outcome;

    outcome.value = damage;
    outcome.bug_packed = param_high;
    outcome.collision_addr = collision_addr;
    outcome.overflow = false;

    /* Keep only the damage bits. */
    collision->SelfDamage = damage;

    /* Double the damage. */
    if (word & SELF_DAMAGE_DOUBLE_BIT) {
        outcome.value = collision->SelfDamage;
        outcome.value += outcome.value;
        collision->SelfDamage = outcome.value;
    }

    /* Status effect and hit modifier. */
    if (word & SELF_DAMAGE_PARALYZE_BIT) {
        collision->StatusEffectBase = DAMAGE_PARALYZE_STATUS_EFFECT;
        collision->HitModifierBase = 1;
        outcome.value = 1;
    }

    /* This bug ends the function with the setter's flags (nonzero, positive). */
    if (word & SELF_DAMAGE_BIT13_BUG_BIT) {
        set_self_damage_bug(&outcome, SELF_DAMAGE_BIT13_BUG, param_high, battle_object);
        outcome.flag_value = 1;
        return outcome;
    }

    if (word & SELF_DAMAGE_BIT12_BUG_BIT) {
        set_self_damage_bug(&outcome, SELF_DAMAGE_BIT12_BUG, param_high, battle_object);
    }

    /* The last bit test leaves the word shifted left by 21, with bit 11 as carry. */
    outcome.flag_value = word << 21;
    outcome.carry = (word >> 11) & 1;
    return outcome;
}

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

SelfCollisionResult apply_self_collision(CollisionData *object, u32 param_high, BattleObject *battle_object_addr) {
    SelfDamageOutcome outcome = resolve_self_damage(object, param_high, battle_object_addr, 0);
    return self_collision_result(outcome.value, outcome.flag_value, outcome.carry);
}

/* Thin adapter: collision data, bug high parameter and battle object. */
Next object_applySelfCollision_8019F44(void) {
    SelfDamageOutcome outcome = resolve_self_damage(G(CollisionData, R0), R1, G(BattleObject, R5), R3);
    R0 = outcome.value;
    R1 = outcome.bug_packed;
    R3 = outcome.collision_addr;
    cpu.c = outcome.carry;
    cpu.v = outcome.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_SetObjectHitModifier_8019F86 ── */
/* Store the low byte of hit_modifier into the collision data of a battle object. */
void set_object_hit_modifier_battle_SetObjectHitModifier_8019F86(u32 hit_modifier, BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->HitModifierBase = hit_modifier;
}

/* battle_SetObjectHitModifier_8019F86(r0 = hit modifier, r5 = battle object) -> nothing
 * r1 is scratch (used only to hold the collision data pointer). */
Next battle_SetObjectHitModifier_8019F86(void) {
    set_object_hit_modifier_battle_SetObjectHitModifier_8019F86(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setElement_8019F8C ── */
enum { PRIMARY_ELEMENT_MASK = 0x0F, SECONDARY_ELEMENT_MASK = 0xF0 };

/* Store the packed element byte and split it into primary and secondary
 * elements on the object's collision data. Keep both nibbles in place.
 * Returns the secondary element mask. */
u32 battle_object_set_element(BattleObject *object, u32 element) {
    CollisionData *collision = object->CollisionDataPtr;

    object->Element = element;
    collision->PrimaryElement = element & PRIMARY_ELEMENT_MASK;
    collision->SecondaryElement = element & SECONDARY_ELEMENT_MASK;
    return SECONDARY_ELEMENT_MASK;
}

Next battleObject_setElement_8019F8C(void) {
    battle_object_set_element(G(BattleObject, R5), R0);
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

/* Self collision-type flag set while time is stopped */
#define SELF_COLLISION_TIME_STOP_FLAG (1u << 16)

SelfCollisionResult apply_self_collision(CollisionData *object, u32 param_high, BattleObject *battle_object_addr);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableEntryLookup lookup_table_entry_object_getTableEntry_801A0BA(u32 index, u32 sub_index);
typedef struct {
    u32 flags;
    u32 offset;
} call_object_getTableEntry_801A0BA_result;
/* generated wrapper: object_getTableEntry_801A0BA calls its typed function lookup_table_entry_object_getTableEntry_801A0BA directly (C values, no guest registers) */
static inline call_object_getTableEntry_801A0BA_result call_object_getTableEntry_801A0BA(u32 index, u32 sub_index) {
    TableEntryLookup result = lookup_table_entry_object_getTableEntry_801A0BA(index, sub_index);
    return (call_object_getTableEntry_801A0BA_result){result.entry, result.offset};
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline u32 call_battle_isTimeStop(void) {
    return battle_time_stop_flag();
}

/* Fill the collision-data struct for a battle object, resolve self/target collision
 * type flags from the table, and finalize by applying the self collision.
 * *frozen_self_flags is left alone unless time is stopped, when it receives the
 * frozen self collision-type flags. */
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags) {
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
    call_object_getTableEntry_801A0BA_result self_lookup = call_object_getTableEntry_801A0BA(alliance, table_self);
    out_ptr->SelfCollisionTypeFlags = self_lookup.flags;

    /* If time stop is active, set the frozen bit */
    if (call_battle_isTimeStop() != 0) {
        out_ptr->SelfCollisionTypeFlags |= SELF_COLLISION_TIME_STOP_FLAG;
        *frozen_self_flags = out_ptr->SelfCollisionTypeFlags;
    }

    /* Target collision-type flags: lookup by alliance + table_target */
    call_object_getTableEntry_801A0BA_result target_lookup = call_object_getTableEntry_801A0BA(alliance, table_target);
    out_ptr->TargetCollisionTypeFlags = target_lookup.flags;

    /* Finalize: apply the collision flags to the object, passing on the table
     * offset from the target lookup and the parent object */
    SelfCollisionResult applied = apply_self_collision(out_ptr, target_lookup.offset, parent_addr);

    CollisionSetupResult result;
    result.status = applied.result;
    result.status_arg = target_lookup.offset;
    result.damage_state = 0; /* this setup produces no damage state */
    return result;
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier) {
    u32 unused_frozen_flags = table_target;
    return setup_collision_data_reporting_frozen_flags(out_ptr, parent_addr, parent_ptr, table_self, table_target,
                                                       hit_modifier, &unused_frozen_flags);
}

Next object_setupCollisionData(void) {
    u32 frozen_self_flags = R2;
    CollisionSetupResult res = setup_collision_data_reporting_frozen_flags(
        G(CollisionData, R0),                     /* out_ptr: collision data struct to fill */
        G(BattleObject, R5), G(BattleObject, R5), /* parent_ptr: source battle object */
        R1,                                       /* table_self: self collision-type table index */
        R2,                                       /* table_target: target collision-type table index */
        R3,                                       /* hit_modifier: stored as 8-bit */
        &frozen_self_flags);

    R0 = res.status;
    R1 = res.status_arg;
    R2 = frozen_self_flags;
    RETURN_TO_CALLER();
}

/* ── object_removeCollisionData ── */
CollisionRemoval take_collision_off_panels(CollisionData *collision, u32 entry_table_value);

/* Take the collision data of OBJECT off the panels it covers. */
void remove_collision_data_object_removeCollisionData(BattleObject *object) {
    take_collision_off_panels(object->CollisionDataPtr, 0);
}

/* object_removeCollisionData(r5 = object) -> r1, r2, c, v */
Next object_removeCollisionData(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    CollisionRemoval removal = take_collision_off_panels(G(BattleObject, R5)->CollisionDataPtr, R3);
    R1 = removal.detail;
    R2 = removal.mask;
    SET_FLAGS_CMP(removal.compared, removal.limit);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_presentCollisionData ── */
u32 battle_time_stop_flag(void);
void zero_fill_halfwords(u32 dest, u32 size);
CollisionWalkCompare update_collision_panels_object_updateCollisionPanels_300777C(CollisionData *object, u32 *row_out,
                                                                                  u32 *bitmap_out, u32 *filter_out);

/* Add the flags of this frame's collisions to the collected ones, clear the results of the last hit and put the object on the panels its
 * collision region covers. Time stop keeps the hit modifier, the flip mask and the collision flags.
 * The out values are what the walk over the panels leaves behind. */
CollisionWalkCompare store_hit_and_cover_panels(BattleObject *battle_object, u32 *row_out, u32 *bitmap_out,
                                                u32 *filter_out) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;

    collision_data->CollisionFlagsAccumulator |= collision_data->FlagsFromCollision;
    if (battle_time_stop_flag() == 0) {
        collision_data->HitModifierFinal = 0;
        collision_data->HitFlipMask = 0;
        collision_data->CollisionFlagsAccumulator = 0;
    }
    collision_data->StatusEffectFinal = 0;

    /* everything from the linked collisions to the end of the collision data */
    zero_fill_halfwords((uintptr_t)&collision_data->LinkedCollisionIndices,
                        sizeof(*collision_data) - offsetof(CollisionData, LinkedCollisionIndices));

    return update_collision_panels_object_updateCollisionPanels_300777C(battle_object->CollisionDataPtr, row_out,
                                                                        bitmap_out, filter_out);
}

/* store_hit_and_cover_panels() for C callers. Returns the address of the collision data. */
u32 present_collision_data(BattleObject *battle_object) {
    u32 row, bitmap, filter;
    store_hit_and_cover_panels(battle_object, &row, &bitmap, &filter);
    return (uintptr_t)battle_object->CollisionDataPtr;
}

/* object_presentCollisionData(r5 = battle object) -> r0 to r3, flags */
Next object_presentCollisionData(void) {
    BattleObject *battle_object = G(BattleObject, R5);
    CollisionWalkCompare walk = store_hit_and_cover_panels(battle_object, &R1, &R2, &R3);
    R0 = (u32)(uintptr_t)battle_object->CollisionDataPtr;
    SET_FLAGS_CMP(walk.compared, walk.limit);
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
E994Result classify_direction(u32 ax, u32 ay, u32 bx, u32 by, u32 alliance);

static const u32 COLLISION_PANELS_DONE_MASK = 0xFFFFFFFF;
enum { PANEL_STEP_RANGE_LIMIT = 2 };

/* Sync the object's collision panel and update its facing direction. */
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 old_x = collision->PanelX;
    u32 old_y = collision->PanelY;

    u32 new_x = object->PanelX;
    collision->PanelX = new_x;

    u32 new_y = object->PanelY;
    collision->PanelY = new_y;

    u32 alliance = object->Alliance;
    E994Result step = classify_direction(new_x, new_y, old_x, old_y, alliance);
    collision->Direction = step.code;

    return (CollisionPanelsResult){.direction = step.code,
                                   .delta_y = step.dy,
                                   .old_x = old_x,
                                   .old_y = old_y,
                                   .step_size = step.flag_src,
                                   .done_mask = COLLISION_PANELS_DONE_MASK};
}

Next object_updateCollisionPanels(void) {
    CollisionPanelsResult result = update_collision_panels_object_updateCollisionPanels(G(BattleObject, R5));
    R1 = result.delta_y;
    R2 = result.old_x;
    R3 = result.old_y;
    SET_FLAGS_CMP(result.step_size, PANEL_STEP_RANGE_LIMIT);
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
/* Clear the collision region of a battle object. Returns the object's collision data pointer in r0 and
 * 0 in r1. */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->Region = 0;
    return (uintptr_t)collision_data;
}

/* object_clearCollisionRegion(r5 = battle object) -> r0 = collision data, r1 = 0 */
Next object_clearCollisionRegion(void) {
    R0 = clear_collision_region_object_clearCollisionRegion(G(BattleObject, R5));
    R1 = 0;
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
TableEntryLookup lookup_table_entry_object_getTableEntry_801A0BA(u32 index, u32 sub_index);
u32 battle_time_stop_flag(void);
SelfDamageOutcome resolve_self_damage(CollisionData *collision, u32 param_high, BattleObject *battle_object,
                                      u32 collision_addr);

/* Bit OR'd into a self collision entry while time is stopped. */
#define COLLISION_TIME_STOP_BIT 0x10000u

/* Battle flag mask that the time-stop query leaves behind; the self damage
 * step receives it as its high parameter while time is running. */
#define TIME_STOP_BATTLE_FLAG 4u

/* What a collision refresh produces besides its memory writes. */

/* Writes the hit data for one battle object into its collision block and
 * applies the block's self collision. */
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg) {
    CollisionData *collision = obj->CollisionDataPtr;
    CollisionRefresh refresh;

    collision->HitModifierBase = hit_modifier_base;
    collision->SelfDamage = obj->Damage;

    /* Collision type flags for this object's alliance, self side then target side. */
    TableEntryLookup self_type = lookup_table_entry_object_getTableEntry_801A0BA(obj->Alliance, self_table_arg);
    collision->SelfCollisionTypeFlags = self_type.entry;

    TableEntryLookup target_type = lookup_table_entry_object_getTableEntry_801A0BA(obj->Alliance, target_table_arg);
    collision->TargetCollisionTypeFlags = target_type.entry;

    /* While time is stopped, mark the self collision entry with the stop bit. */
    u32 damage_param_high = TIME_STOP_BATTLE_FLAG;
    refresh.target_arg_or_self_flags = target_table_arg;
    if (battle_time_stop_flag() != 0) {
        damage_param_high = COLLISION_TIME_STOP_BIT;
        refresh.target_arg_or_self_flags = collision->SelfCollisionTypeFlags | COLLISION_TIME_STOP_BIT;
        collision->SelfCollisionTypeFlags = refresh.target_arg_or_self_flags;
    }

    /* The lookup table address is what the self damage step keeps if it writes no bug. */
    refresh.self_damage = resolve_self_damage(collision, damage_param_high, obj, target_type.table);
    return refresh;
}

/* Refreshes one battle object's collision block and returns the target-side
 * table argument, or the self collision flags if time is stopped. */
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg) {
    return refresh_collision_data(obj, hit_modifier_base, self_table_arg, target_table_arg).target_arg_or_self_flags;
}

/* object_updateCollisionData: 0801A082-0801A0BA THUMB */
Next object_updateCollisionData(void) {
    CollisionRefresh refresh = refresh_collision_data(G(BattleObject, R5), R3, R1, R2);
    R0 = refresh.self_damage.value;
    R1 = refresh.self_damage.bug_packed;
    R2 = refresh.target_arg_or_self_flags;
    R3 = refresh.self_damage.collision_addr;
    cpu.c = refresh.self_damage.carry;
    cpu.v = refresh.self_damage.overflow;
    RETURN_TO_CALLER();
}

/* ── object_getTableEntry_801A0BA ── */
/* Result of a table lookup: the loaded word, plus the byte offset and table base
 * the original leaves in r1 and r3. */

/* Reads the 32-bit word at table[(index << 2) + (sub_index << 3)]. */
TableEntryLookup lookup_table_entry_object_getTableEntry_801A0BA(u32 index, u32 sub_index) {
    TableEntryLookup found;
    u32 offset = (index << 2) + (sub_index << 3);

    /* the byte offset is always a multiple of the word size */
    found.entry = byte_8019C7C[offset >> 2];
    found.offset = offset;
    found.table = A_byte_8019C7C;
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
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
ChildEffectLinkRecord_80E08C4 spawn_linked_child_effect_80E08C4(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

enum {
    COLLISION_EFFECT_MASK = 0x3F800000, /* collision flags that ask for an effect */
    COLLISION_EFFECT_BLOCKED = 1,       /* collision flag of a blocked hit */
    NO_HIT_EFFECT = 0xFF,
    HIT_EFFECT_VARIANCE = 15
};

/* Spawn the hit's effect near the object, unless the collision flags or the hit itself rule it out.
 * The out values are the last mask tested, or what the spawn leaves behind. */
CollisionEffectOutcome try_spawn_collision_effect(BattleObject *object, u32 *mask_or_list_out, u32 *slot_mask_out,
                                                  u32 *data_or_z_out) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision;
    *data_or_z_out = (uintptr_t)collision;

    *mask_or_list_out = COLLISION_EFFECT_MASK;
    if (!(flags & COLLISION_EFFECT_MASK)) {
        return EFFECT_OUTCOME_NO_HIT;
    }

    *mask_or_list_out = COLLISION_EFFECT_BLOCKED;
    if (flags & COLLISION_EFFECT_BLOCKED) {
        return EFFECT_OUTCOME_BLOCKED;
    }

    u32 effect = collision->HitEffect;
    if (effect == NO_HIT_EFFECT) {
        return EFFECT_OUTCOME_NONE_SET;
    }

    /* Scatter the hit effect around the object's position; y stays as it is. */
    VarianceResult position =
        add_random_variance_to_two_coords(object->XCoord, object->ZCoord, HIT_EFFECT_VARIANCE, object->YCoord, 0, 0, 0);
    SpawnedBattleObject spawn =
        spawn_linked_child_effect_80E08C4(position.x, position.kept_a, position.y, effect, object).child;
    *mask_or_list_out = spawn.list_head_or_slot_map;
    *slot_mask_out = spawn.neighbor_or_slot_mask;
    *data_or_z_out = spawn.z_or_pool_end;
    return EFFECT_OUTCOME_SPAWNED;
}

/* try_spawn_collision_effect() for C callers. */
void spawn_collision_effect(BattleObject *object) {
    u32 mask_or_list, slot_mask, data_or_z;
    try_spawn_collision_effect(object, &mask_or_list, &slot_mask, &data_or_z);
}

/* object_spawnCollisionEffect(r5 = object) -> r1, r2, r3; c, v unless one of the two flag tests ended it */
Next object_spawnCollisionEffect(void) {
    CollisionEffectOutcome outcome = try_spawn_collision_effect(G(BattleObject, R5), &R1, &R2, &R3);
    cpu.c = set_or_kept(outcome >= EFFECT_OUTCOME_NONE_SET, outcome == EFFECT_OUTCOME_NONE_SET, CARRY_FLAG());
    cpu.v = set_or_kept(outcome >= EFFECT_OUTCOME_NONE_SET, false, OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnHitEffectAtPanel_801A100 ── */
PanelConversion convert_position(s32 x, s32 y);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
ChildEffectLinkRecord_80E08C4 spawn_linked_child_effect_80E08C4(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

enum {
    HIT_WITH_EFFECT_FLAGS = 0x3F800000, /* collision flags of the hits that show an effect */
    HIT_WITHOUT_EFFECT_FLAG = 1,
    NO_PANEL_HIT_EFFECT = 0xFF,
    HIT_EFFECT_SPREAD = 0xF, /* random offset of the effect, in pixels */
    HIT_EFFECT_HEIGHT = 0x10 << 16
};

/* Show the effect of the hit that the object took: near the centre of its panel, at a random offset in x and height. */
void spawn_hit_effect_at_panel(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision;
    u32 effect = collision->HitEffect;
    if ((flags & HIT_WITH_EFFECT_FLAGS) == 0 || (flags & HIT_WITHOUT_EFFECT_FLAG) != 0 ||
        effect == NO_PANEL_HIT_EFFECT) {
        return;
    }
    PanelConversion target = convert_position(object->XCoord, object->YCoord);
    PanelPos_object_getCoordinatesForPanels center = panel_to_screen_coords(target.panel.column, target.panel.row);
    VarianceResult position =
        add_random_variance_to_two_coords(center.x, HIT_EFFECT_HEIGHT, HIT_EFFECT_SPREAD, center.y, effect, 0, 0);
    spawn_linked_child_effect_80E08C4(position.x, center.y, position.y, effect, object);
}

/* battleObject_spawnHitEffectAtPanel_801A100(r5 = battle object) */
Next battleObject_spawnHitEffectAtPanel_801A100(void) {
    u32 saved_r5 = R5;
    spawn_hit_effect_at_panel(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_setCollisionHitEffect ── */
/* Store the low byte of hit_effect into the collision data block that battle_object points to. */
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->HitEffect = hit_effect;
    return (uintptr_t)collision_data;
}

Next object_setCollisionHitEffect(void) {
    set_collision_hit_effect(G(BattleObject, R5), (u8)R0);
    RETURN_TO_CALLER();
}

/* ── battle_setCollisionHitEffectFromElement ── */
enum { HIT_EFFECT_ELEMENT_MASK = 0xF };

/* Set the object's hit effect from its element (the low nibble of the element byte). */
void set_hit_effect_from_element(BattleObject *object) {
    u8 element = object->Element & HIT_EFFECT_ELEMENT_MASK;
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

/* object_setFlag1(r0 = flag bits, r5 = object) -> r1 = collision data, r2 = new flags */
Next object_setFlag1(void) {
    SetFlagResult res = object_set_flag1(R0, G(BattleObject, R5));
    R1 = (u32)(uintptr_t)res.collisionData;
    R2 = res.flags;
    RETURN_TO_CALLER();
}

/* ── object_clearFlag ── */
/* Clear the bits in clear_mask from the object's ObjectFlags1 word.
 * Returns the object's collision data pointer (r1) and the new flags (r2). */

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object) {
    CollisionData *collision_data = object->CollisionDataPtr;
    u32 flags = collision_data->ObjectFlags1 & ~clear_mask;
    collision_data->ObjectFlags1 = flags;
    return (ObjectFlagsResult){(uintptr_t)collision_data, flags};
}

Next object_clearFlag(void) {
    ObjectFlagsResult result = clear_object_flags(R0, G(BattleObject, R5));
    R1 = result.collision_data;
    R2 = result.flags;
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

PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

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

/* object_updatePoisonPanelStatus_801A186 (0801A186): per-frame panel effects for a battle object.
 * On a poison panel it ticks the poison timer and, when it runs out, counts one point of
 * poison damage. A wood-element object on a grass panel may heal 1 HP. */

#define GAME_HEADER_FLAG_MASK 0x8000028u /* dword_801A1FC (=GameHeader): flags that block poison */

enum {
    POISON_PANEL_TYPE = 4,
    GRASS_PANEL_TYPE = 6,
    ELEMENT_MASK = 0xF,
    WOOD_ELEMENT = 4,
    LOW_HP_LIMIT = 9, /* at or below this HP, healing follows the step counter */
    POISON_TIMER_RELOAD = 6
};

/* Nothing for the caller to take over: the panel was never looked up. */
static PoisonPanelResult no_leftover_value(void) {
    PoisonPanelResult result = {false, 0};
    return result;
}

/* The value the original leaves behind for its caller once it has gone past the panel lookup. */
static PoisonPanelResult leftover_value_object_updatePoisonPanelStatus_801A186(u32 value) {
    PoisonPanelResult result = {true, value};
    return result;
}

PoisonPanelResult update_poison_panel(BattleObject *object) {
    CollisionData *collision;
    PanelData *panel;
    u32 panel_type, kind, flags;
    BattleState *battle_state;
    u32 gate;
    s32 timer_after;
    /* The panel lookup leaves the address of its implementation (Thumb bit set). */
    const u32 lookup_leftover = A__object_getPanelDataOffset + 1;

    /* Nothing happens while time is stopped or the battle is paused. */
    if (!call_battle_isTimeStop_object_updatePoisonPanelStatus_801A186()) {
        return no_leftover_value();
    }
    if (!call_battle_isPaused_object_updatePoisonPanelStatus_801A186()) {
        return no_leftover_value();
    }

    collision = object->CollisionDataPtr;
    if (collision->Region == 0) {
        return no_leftover_value();
    }

    panel = panel_data_lookup(collision->PanelX, collision->PanelY).panelData;
    if (panel == NULL) {
        return leftover_value_object_updatePoisonPanelStatus_801A186(lookup_leftover);
    }

    panel_type = panel->Type;
    if (panel_type == POISON_PANEL_TYPE) {
        flags = call_object_getFlag_object_updatePoisonPanelStatus_801A186(object);
        if ((flags & GAME_HEADER_FLAG_MASK) == 0) {
            /* Unprotected on poison: count the timer down. */
            timer_after = collision->PoisonPanelTimer - 1;
            collision->PoisonPanelTimer = timer_after;
            if (timer_after >= 0) {
                return leftover_value_object_updatePoisonPanelStatus_801A186(lookup_leftover);
            }
            /* Timer ran out: reload it and add the poison damage. */
            collision->PoisonPanelTimer = POISON_TIMER_RELOAD;
            collision->PanelDamage6++;
            return leftover_value_object_updatePoisonPanelStatus_801A186(lookup_leftover);
        }
        /* Protected: the original goes on to the grass check with the flag word. */
        kind = flags;
    } else {
        kind = panel_type;
    }

    /* Not a poison tick: reset the timer, then check for the healing case. */
    collision->PoisonPanelTimer = 0;
    if (kind != GRASS_PANEL_TYPE) {
        return leftover_value_object_updatePoisonPanelStatus_801A186(lookup_leftover);
    }
    if ((object->Element & ELEMENT_MASK) != WOOD_ELEMENT) {
        return leftover_value_object_updatePoisonPanelStatus_801A186(lookup_leftover);
    }

    battle_state = eToolkit.BattleStatePtr;
    /* Gate on the panel effect timer, or on the turn step counter at low HP. */
    gate = battle_state->PanelEffectTimer;
    if (object->HP <= LOW_HP_LIMIT) {
        gate = battle_state->PanelTurnStepCounter;
    }
    if (gate != 0) {
        return leftover_value_object_updatePoisonPanelStatus_801A186((uintptr_t)battle_state);
    }

    call_object_addHP(1, object);

    return leftover_value_object_updatePoisonPanelStatus_801A186((uintptr_t)battle_state);
}

Next object_updatePoisonPanelStatus_801A186(void) {
    u32 held_value = R7;
    PoisonPanelResult res = update_poison_panel(G(BattleObject, R5));
    /* Write the leftover only when the typed function produced one. Mask is all ones
     * when it did, else zero. */
    u32 mask = 0u - (u32)res.set_r2;
    R2 = (res.r2_value & mask) | (R2 & ~mask);
    R7 = held_value;
    RETURN_TO_CALLER();
}

/* ── battleObject_onCollision_801A200 ── */
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

NaviFieldResult set_player_navi_field_0e(u32 alliance, u32 value);
/* generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC calls its typed function set_player_navi_field_0e directly */
static inline u32 call_battle_setPlayerNaviStatsField0E_8015BEC(u32 alliance, u32 value) {
    return set_player_navi_field_0e(alliance, value).version;
}

void decrease_navi_mood(u32 alliance, u32 amount);
/* generated wrapper: navi_DecreaseMood_8015C12 calls its typed function decrease_navi_mood directly (C values, no guest registers) */
static inline void call_navi_DecreaseMood_8015C12(u32 alliance, u32 amount) {
    decrease_navi_mood(alliance, amount);
}

BattleOverResult check_battle_over(void);
u32 counter_hit_chain_flag(BattleObject *battle_object);
u32 get_poison_damage_per_tick(BattleObject *battle_object);

/* stands for "setting the navi stats field gave no leftover value of its own" */
#define NO_FIELD_LEFTOVER 0xFFFFFFFF

enum {
    HIT_FLAG_MARK_OPPONENT = 0x8000, /* hit flag: may mark the opposing navi's stats */
    TRANSFORMATION_NONE = 0,
    TRANSFORMATION_GREGAR_BEAST = 0xB,
    TRANSFORMATION_FALZAR_BEAST = 0xC,
    OPPONENT_STATS_MARK = 0xFF /* written to the opposing navi's stats field 0x0E */
};

/* Handle the mood effects of a hit on a battle object (only when check_battle_over gives 0).
 * A hit flagged HIT_FLAG_MARK_OPPONENT may also mark the opposing navi's stats.
 * Returns a leftover value that callers receive and that depends on the path taken;
 * `leftover` is the incoming one, kept when nothing is done. */
u32 apply_collision_mood(BattleObject *object, u32 leftover) {
    if (check_battle_over().result != 0) {
        return leftover;
    }

    CollisionData *collision = object->CollisionDataPtr;
    u32 hit_flags = collision->MoodHitAccumulator;

    if (hit_flags == 0) {
        leftover = offsetof(CollisionData, MoodHitAccumulator);
    } else if (!(hit_flags & HIT_FLAG_MARK_OPPONENT)) {
        leftover = HIT_FLAG_MARK_OPPONENT;
    } else {
        u32 opponent = object->Alliance ^ 1;
        u32 transformation = call_GetBattleNaviStatsByte(opponent, offsetof(NaviStats, Transformation));
        leftover = transformation;

        /* only unchanged or Beast Out navis, and only if both AI data values are zero */
        if ((transformation == TRANSFORMATION_NONE || transformation == TRANSFORMATION_GREGAR_BEAST ||
             transformation == TRANSFORMATION_FALZAR_BEAST) &&
            counter_hit_chain_flag(object) == 0 && get_poison_damage_per_tick(object) == 0) {
            u32 field_leftover = call_battle_setPlayerNaviStatsField0E_8015BEC(opponent, OPPONENT_STATS_MARK);
            if (field_leftover != NO_FIELD_LEFTOVER) {
                leftover = field_leftover;
            }
        }
    }

    call_navi_DecreaseMood_8015C12(object->Alliance, collision->MoodDamage);
    return leftover;
}

/* battleObject_onCollision_801A200(r5 = battle object) -> r2, r3 */
Next battleObject_onCollision_801A200(void) {
    u32 incoming = R2;
    /* the battle state pointer that the battle-over check leaves behind */
    R3 = (u32)(uintptr_t)eToolkit.BattleStatePtr;
    /* set_player_navi_field_0e hands this back if it has no value of its own */
    R2 = NO_FIELD_LEFTOVER;
    R2 = apply_collision_mood(G(BattleObject, R5), incoming);
    RETURN_TO_CALLER();
}

/* ── object_setCollisionStatusEffect1 ── */
/* Store the low byte of `status` into the collision data that `object` points to. */
u32 set_collision_status_effect(u8 status, BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    collision->StatusEffectBase = status;
    return (uintptr_t)collision;
}

Next object_setCollisionStatusEffect1(void) {
    set_collision_status_effect((u8)R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setCollisionStatusEffect2 ── */
/* Set the final status effect for the object's collision. */
void set_collision_status_effect_final(BattleObject *object, u8 statusEffect) {
    object->CollisionDataPtr->StatusEffectFinal = statusEffect;
}

Next object_setCollisionStatusEffect2(void) {
    set_collision_status_effect_final(G(BattleObject, R5), (u8)R0);
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectStatusFlagsAndTimers_801A264 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);

/* Status-effect bits cleared from the two object flag words. */
#define STATUS_EFFECT_FLAGS1 0x8001E800
#define STATUS_EFFECT_FLAGS2 0x300E8

/* Clears the object's status-effect flags and the six collision-data timers. */
StatusClearResult reset_object_status(BattleObject *object) {
    /* Clear the status-effect flag bitfields. */
    clear_object_flags(STATUS_EFFECT_FLAGS1, object);
    FlagUpdate update = clear_object_flags2(STATUS_EFFECT_FLAGS2, object);

    /* Zero every status and hit timer in the object's collision data. */
    CollisionData *collision = object->CollisionDataPtr;
    collision->ParalyzeTimer = 0;
    collision->StatusEffectTimer = 0;
    collision->BlindTimer = 0;
    collision->StatusEffectTimer8 = 0;
    collision->HitInvulTimer = 0;
    collision->HitStunTimer = 0;

    return (StatusClearResult){(uintptr_t)collision, update.collisionData, update.flags};
}

/* battle_clearObjectStatusFlagsAndTimers_801A264: resets the object's status effects.
 * Returns the object's collision data pointer. */
u32 clear_object_status_and_timers(BattleObject *object) {
    return reset_object_status(object).collision;
}

Next battle_clearObjectStatusFlagsAndTimers_801A264(void) {
    StatusClearResult result = reset_object_status(G(BattleObject, R5));
    R2 = result.flags2;
    R3 = result.collision;
    RETURN_TO_CALLER();
}

/* ── battle_object_clearFlagsAndCollisionCounter_801A284 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battle_object_clearFlagsAndCollisionCounter_801A284(u32 clear_mask,
                                                                                             BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2_battle_object_clearFlagsAndCollisionCounter_801A284(u32 clearMask,
                                                                                              BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

enum { STATUS_FLAGS1_CLEAR_MASK = 0x800, STATUS_FLAGS2_CLEAR_MASK = 0x08 };

/* Clear both collision status flags and reset the status effect timer. */
u32 clear_flags_and_reset_status_timer(BattleObject *battleObject) {
    call_object_clearFlag_battle_object_clearFlagsAndCollisionCounter_801A284(STATUS_FLAGS1_CLEAR_MASK, battleObject);
    call_object_clearFlag2_battle_object_clearFlagsAndCollisionCounter_801A284(STATUS_FLAGS2_CLEAR_MASK, battleObject);

    CollisionData *collisionData = battleObject->CollisionDataPtr;
    collisionData->ParalyzeTimer = 0;
    return (uintptr_t)collisionData;
}

/* battle_object_clearFlagsAndCollisionCounter_801A284(r5 = battle object) -> r3 = collision data */
Next battle_object_clearFlagsAndCollisionCounter_801A284(void) {
    R3 = clear_flags_and_reset_status_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearHitFlags_801A29A ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);

/* Flag bit cleared from the object by both calls below. */
#define HIT_FLAG_BIT 0x10000

/* Clears the object's hit flags in both flag words and zeroes its hit invulnerability timer. */
HitClearState clear_hit_state(BattleObject *object) {
    HitClearState state;
    clear_object_flags(HIT_FLAG_BIT, object);
    state.flags2_update = clear_object_flags2(HIT_FLAG_BIT, object);
    CollisionData *collision = object->CollisionDataPtr;
    collision->HitInvulTimer = 0;
    state.collision_data = (uintptr_t)collision;
    return state;
}

/* Ends the object's current hit state; returns the address of its collision data. */
u32 clear_hit_flags(BattleObject *object) {
    return clear_hit_state(object).collision_data;
}

Next battleObject_clearHitFlags_801A29A(void) {
    HitClearState state = clear_hit_state(G(BattleObject, R5));
    R3 = state.collision_data;
    RETURN_TO_CALLER();
}

/* ── battleObject_resetCollisionState_801A2B0 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);

enum {
    COLLISION_RESET_FLAGS1 = 0x80000000, /* ObjectFlags1 bits dropped by a collision reset */
    COLLISION_RESET_FLAGS2 = 0x20000     /* ObjectFlags2 bits dropped by a collision reset */
};

/* Clear the object's collision state: its flags and hit-stun timer, and its Z position
 * restored from the saved value in its AI data. Returns the flags value left by the
 * second flag clear. */
u32 reset_collision_state_battleObject_resetCollisionState_801A2B0(BattleObject *object) {
    clear_object_flags(COLLISION_RESET_FLAGS1, object);
    FlagUpdate update = clear_object_flags2(COLLISION_RESET_FLAGS2, object);

    CollisionData *collisionData = object->CollisionDataPtr;
    collisionData->HitStunTimer = 0;

    AIData *aiData = object->AIDataPtr;
    object->Z16 = aiData->SavedZ16;

    return update.flags;
}

void battleObject_resetCollisionState(BattleObject *object) {
    reset_collision_state_battleObject_resetCollisionState_801A2B0(object);
}

/* battleObject_resetCollisionState_801A2B0: r5 = object -> r2 = flags left by the flag clear */
Next battleObject_resetCollisionState_801A2B0(void) {
    R2 = reset_collision_state_battleObject_resetCollisionState_801A2B0(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearChipSelectionOnAirShoe_801A2CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);

enum {
    COLLISION_CLEARS_CHIP_SELECTION = 0x10, /* bit of FlagsFromCollision */
    HAND_NO_CHIP = 0xFFFF                   /* chip halfword that holds no chip */
};

/* layout as this function uses it: a battle hand's count byte, then its chip halfwords */
typedef struct {
    u8 Count;
    u8 pad_01[1];
    u16 Chips[];
} ClearChipHandRecord;

/* Clear the chip selection on a battle object whose collision flags ask for it.
 * A player actor also has its battle hand's count incremented if the chip at the
 * current count is occupied; any other actor just loses its held chips. */
void clear_chip_selection_on_air_shoe(BattleObject *obj) {
    CollisionData *collision = obj->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision;
    if ((flags & COLLISION_CLEARS_CHIP_SELECTION) == 0) {
        return;
    }

    AIData *ai = obj->AIDataPtr;
    u32 actorType = ai->ActorType;

    obj->Chip = HAND_NO_CHIP;
    if (actorType != ACTOR_TYPE_PLAYER) {
        obj->ChipsHeld = 0;
        return;
    }

    ClearChipHandRecord *hand =
        (ClearChipHandRecord *)get_battle_hand_addr_getBattleHandAddr_8010018(obj->Alliance).entry_address;
    u32 count = hand->Count;
    if (hand->Chips[count] == HAND_NO_CHIP) {
        return;
    }
    hand->Count = count + 1;
}

/* battleObject_clearChipSelectionOnAirShoe_801A2CC(r5 = battle object) -> no outputs */
Next battleObject_clearChipSelectionOnAirShoe_801A2CC(void) {
    clear_chip_selection_on_air_shoe(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_toggleAllianceAndAccumulateCollisionToAiData_801A308 ── */
AIData *get_player_ai_data_battle_getPlayerAIData_8010022(u32 alliance);

/* Look up the AI data of the side opposing this object, and add the object's
 * panel damage accumulator into that AI data's counter-heal-damage byte. */
void toggle_alliance_and_accumulate_collision(BattleObject *battle_object) {
    AIData *opposing_ai_data = get_player_ai_data_battle_getPlayerAIData_8010022(battle_object->Alliance ^ 1);

    opposing_ai_data->PendingHealUnits += battle_object->CollisionDataPtr->CounterHealHits;
}

/* Thin adapter: r5 = battle object. */
Next battle_toggleAllianceAndAccumulateCollisionToAiData_801A308(void) {
    toggle_alliance_and_accumulate_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyCounterHealAndSpawnEffect_801A324 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AIData *get_player_ai_data_battle_getPlayerAIData_8010022(u32 alliance);

void object_add_hp(BattleObject *object, s32 amount);

typedef struct {
    u32 sound_param;
} call_spawn_t1_0x0_EffectObject_result;
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    SpawnedBattleObject result = spawn_type4(0, r1, r2, r3, r4);
    return (call_spawn_t1_0x0_EffectObject_result){result.neighbor_or_slot_mask};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    COUNTER_HEAL_HP_DIVISOR = 10, /* each pending unit heals a tenth of max HP */
    COUNTER_HEAL_EFFECT = 6       /* effect parameters of the heal visual */
};

/* Add this object's counter-heal hits to the opposing player's tally, then
 * consume this object's own tally: heal a tenth of max HP per unit, with a
 * visual and sound effect at the object's position. */
void apply_counter_heal(BattleObject *self) {
    AIData *opponent_ai = get_player_ai_data_battle_getPlayerAIData_8010022(self->Alliance ^ 1);
    opponent_ai->PendingHealUnits += self->CollisionDataPtr->CounterHealHits;

    AIData *own_ai = self->AIDataPtr;
    u32 own_tally = own_ai->PendingHealUnits;
    own_ai->PendingHealUnits = 0;

    u32 heal = (self->MaxHP / COUNTER_HEAL_HP_DIVISOR) * own_tally;
    if (heal == 0) {
        return;
    }

    object_add_hp(self, heal);

    u32 x = self->XCoord;
    u32 y = self->YCoord;
    u32 z = self->ZCoord;
    u32 sound_param = call_spawn_t1_0x0_EffectObject(x, y, z, COUNTER_HEAL_EFFECT).sound_param;

    /* The sound's second parameter is what the effect spawn left behind. */
    play_sound_effect(SOUND_UNK_8A, sound_param);
}

/* battle_applyCounterHealAndSpawnEffect_801A324(r5 = battle object) */
Next battle_applyCounterHealAndSpawnEffect_801A324(void) {
    u32 saved_r4 = R4;
    apply_counter_heal(G(BattleObject, R5));
    R4 = saved_r4; /* the effect spawn takes its parameters in r4 */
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

PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
u32 enter_contact_if_unblocked(BattleObject *object, u32 untouched_value);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
u32 mark_object_contact(BattleObject *object, u32 flags2);

/* Ice-panel freeze constants (bn6f object_tickIcePanelFreeze_801A36A). */
#define ICE_FREEZE_BLOCK_FLAGS  0x100040u  /* object flags that stop the panel check */
#define ICE_FREEZE_RELEASE_FLAG (1u << 19) /* set while a freeze is ending */
#define PANEL_TYPE_ICE          7
#define PANEL_TYPE_CONTACT_MIN  9
#define PANEL_TYPE_CONTACT_MAX  12

/* Ticks the ice-panel freeze on an object standing on a panel: counts the freeze
 * timer down, handles player contact, and releases the freeze when it ends.
 * Returns what the original leaves behind for its caller: the object's new flags2
 * word if a contact started, else the address of the panel lookup routine if a
 * lookup ran, else the value passed in. */
static u32 tick_ice_panel_freeze(BattleObject *object, u32 lookupAddress) {
    CollisionData *collision = object->CollisionDataPtr;
    bool release = false; /* the freeze countdown ran out this tick */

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
        if (call_object_getFlag_object_tickIcePanelFreeze_801A36A(object) & ICE_FREEZE_BLOCK_FLAGS) {
            return lookupAddress;
        }

        /* Player contact on the panel types in the contact range. */
        u32 panelX = collision->PanelX;
        u32 panelY = collision->PanelY;
        PanelData *panel = panel_data_lookup(panelX, panelY).panelData;
        lookupAddress = A__object_getPanelDataOffset + 1;
        u8 panelType = panel->Type;
        if (panelType >= PANEL_TYPE_CONTACT_MIN && panelType <= PANEL_TYPE_CONTACT_MAX) {
            return enter_contact_if_unblocked(object, lookupAddress);
        }

        /* Otherwise the freeze only ends here if the release flag is set. */
        if (!(call_object_getFlag_object_tickIcePanelFreeze_801A36A(object) & ICE_FREEZE_RELEASE_FLAG)) {
            return lookupAddress;
        }
    }

    /* Release: clear the flag, then run the follow-up on an ice panel. */
    clear_object_flags(ICE_FREEZE_RELEASE_FLAG, object);
    u32 panelX = collision->PanelX;
    u32 panelY = collision->PanelY;
    PanelData *panel = panel_data_lookup(panelX, panelY).panelData;
    lookupAddress = A__object_getPanelDataOffset + 1;
    if (panel != NULL && panel->Type == PANEL_TYPE_ICE) {
        return mark_object_contact(object, lookupAddress);
    }
    return lookupAddress;
}

/* Ticks the ice-panel freeze for callers that need no result. */
void ice_panel_freeze_tick(BattleObject *object) {
    tick_ice_panel_freeze(object, 0);
}

Next object_tickIcePanelFreeze_801A36A(void) {
    R2 = tick_ice_panel_freeze(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_checkAndMarkContact_801A3DA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_801A3DA(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);

enum {
    CONTACT_IMMUNE_ELEMENT = 2,                                       /* primary element that is never marked */
    CONTACT_BLOCKING_FLAGS_object_checkAndMarkContact_801A3DA = 0x24, /* object flags that rule out the mark */
    CONTACT_REQUIRED_FLAG = 0x02000000, /* object flag needed for the mark (timer_2000000) */
    CONTACT_MARK_FLAG2 = 0x10,          /* "flags 2" bit raised on a marked object */
    CONTACT_STATE_MARKED = 2
};

/* Object contact check (object_checkAndMarkContact_801A3DA).
 * If the object's primary collision element is not the immune one, none of the
 * blocking flags are set and the required timer flag is set, raise the contact
 * bit in the object's "flags 2" word and set its contact state.
 * Returns the new "flags 2" word when the object is marked, else flags2
 * unchanged. */
u32 mark_object_contact(BattleObject *object, u32 flags2) {
    CollisionData *collision = object->CollisionDataPtr;
    u8 primary_element = collision->PrimaryElement;

    if (primary_element == CONTACT_IMMUNE_ELEMENT) {
        return flags2;
    }

    u32 flags = call_object_getFlag_sub_801A3DA(object);

    /* The object is already handled or busy. */
    if (flags & CONTACT_BLOCKING_FLAGS_object_checkAndMarkContact_801A3DA) {
        return flags2;
    }

    /* Only objects with the timer flag set get the contact mark. */
    if ((flags & CONTACT_REQUIRED_FLAG) == 0) {
        return flags2;
    }

    ObjectFlags2Update update = object_setFlag2_update(CONTACT_MARK_FLAG2, object);
    object->ContactState = CONTACT_STATE_MARKED;
    return update.flags2;
}

/* The contact check for callers that do not use the "flags 2" word. */
void check_object_contact(BattleObject *object) {
    mark_object_contact(object, 0);
}

/* object_checkAndMarkContact_801A3DA: 0801A3DA-0801A400 THUMB, bn6f asm00_2.s:23837
 * inputs: r5; outputs: r2; clobbers: nz c v r0 r1 lr; preserved: r7 */
Next object_checkAndMarkContact_801A3DA(void) {
    R2 = mark_object_contact(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_startPlayerContact ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_startPlayerContact(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);

/* Object flags (flags1 bits) that block the start of a contact, and the flags2
 * bit set when one starts. */
#define CONTACT_BLOCKING_FLAGS 0x24
#define CONTACT_START_FLAG2    0x10
#define CONTACT_STATE_STARTED  3

/* Put the player object into the contact state, unless its collision freeze
 * timer is still running or one of its flags blocks contact.
 * Returns the object's updated flags2 word if contact started, else
 * untouched_value. */
u32 enter_contact_if_unblocked(BattleObject *object, u32 untouched_value) {
    AIData *ai_data = object->AIDataPtr;

    if (ai_data->CollisionFreezeTimer != 0) {
        return untouched_value;
    }
    if (call_object_getFlag_battle_startPlayerContact(object) & CONTACT_BLOCKING_FLAGS) {
        return untouched_value;
    }

    ObjectFlags2Update update = object_setFlag2_update(CONTACT_START_FLAG2, object);
    object->ContactState = CONTACT_STATE_STARTED;
    return update.flags2;
}

void start_player_contact(BattleObject *object) {
    enter_contact_if_unblocked(object, 0);
}

/* battle_startPlayerContact(r5 = battle object) -> r2 */
Next battle_startPlayerContact(void) {
    R2 = enter_contact_if_unblocked(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickCounterTimer_801A420 ── */
/* Count the object's counter-hit window down by one frame, stopping at 0. */
void tick_counter_timer(BattleObject *battle_object) {

    CollisionData *collision = battle_object->CollisionDataPtr;
    u8 timer = collision->CounterTimer;

    if (timer != 0) {
        collision->CounterTimer = timer - 1;
    }
}

/* battleObject_tickCounterTimer_801A420(r5 = battle object) */
Next battleObject_tickCounterTimer_801A420(void) {
    tick_counter_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnHitEffectAtArm_801A42E ── */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
SpawnedBattleObject spawn_and_link_battle_spawnObject6B_linkRelated_80E8124(u32 x, u32 y, u32 z, u32 params,
                                                                            BattleObject *related);

enum {
    HIT_EFFECT_ARM_POSE = 5 /* arm attachment slot where the hit effect appears */
};

/* Spawns a hit effect at the object's arm if its collision data enables one
 * and there is damage to show. */
void spawn_hit_effect_at_arm(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;

    if (collision->ExclamationIndicator == 0) {
        return;
    }
    if (collision->FinalDamage == 0) {
        return;
    }

    /* Work out where the arm is, using the object's name, alliance and facing. */
    ArmPosition_getBattleArmPositionMaybe_8018810 arm =
        get_battle_arm_position(object->NameID, HIT_EFFECT_ARM_POSE, object->Alliance, object->DirectionFlip);

    /* Spawn the effect at that position (the offsets go in the upper halves), linked to the object. */
    spawn_and_link_battle_spawnObject6B_linkRelated_80E8124(arm.x << 16, 0, arm.y << 16, 0, object);
}

/* battle_spawnHitEffectAtArm_801A42E: 0801A42E-0801A45C THUMB */
Next battle_spawnHitEffectAtArm_801A42E(void) {
    u32 saved = R4;
    u32 object = R5;
    spawn_hit_effect_at_arm(G(BattleObject, object));
    R4 = saved;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_handleCollisionCrouchSlideReset_801A45C ── */
/* ---------------------------------------------------------------------------
 * battle_handleCollisionCrouchSlideReset_801A45C: counter-hit resolution for one battle object
 * ------------------------------------------------------------------------- */

u32 is_battle_flag_0x40_set(void);
u32 add_capped_counter(u32 entryIndex, u32 amount);
TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend);
BattleOverResult check_battle_over(void);
u32 handle_window_panel(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    COLLISION_FLAG_COUNTER_HIT = 0x40, /* the object was struck inside its counter window */
    POPUP_COUNTER_HIT = 0x1500,        /* amount/id passed to the capped counter for a counter hit */
    TALLY_COUNTER_HITS = 8             /* per-side stat-table column that tallies counter hits */
};

/* Resolve a counter hit on `obj`: the counter-hit bit appeared in its collision flags, i.e. it
 * was struck while attacking. While global battle flag 0x40 is set, add to the opposing side's
 * capped counter; either way credit that side's counter tally and restart this object's counter
 * timer. If the battle is still running, refresh the window panel and play the select sound.
 *
 * `sound_param` is a shared scratch value that callers can observe. It is also what the sound
 * call receives as its second argument, as the window panel update leaves it. */
void resolve_counter_hit(BattleObject *obj, u32 *sound_param) {
    CollisionData *collision = obj->CollisionDataPtr;

    if (!(collision->FlagsFromCollision & COLLISION_FLAG_COUNTER_HIT)) {
        *sound_param = COLLISION_FLAG_COUNTER_HIT; /* the tested mask is left behind */
        return;
    }

    if (is_battle_flag_0x40_set()) {
        add_capped_counter(obj->Alliance ^ 1, POPUP_COUNTER_HIT);
    }

    /* The side is read again after the counter call. */
    add_saturated_table_byte(obj->Alliance ^ 1, TALLY_COUNTER_HITS, 1);
    *sound_param = 1; /* the tally's addend is left behind */

    collision->CounterTimer = 0;

    if (check_battle_over().result) {
        return;
    }

    handle_window_panel();
    play_sound_effect(SOUND_SELECT_86, *sound_param);
}

/* battle_handleCollisionCrouchSlideReset_801A45C(r5 = battle object) -> r2; r4-r7 are kept. */
Next battle_handleCollisionCrouchSlideReset_801A45C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    resolve_counter_hit(G(BattleObject, R5), &R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnArmHitEffect_801A4A6 ── */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
BattleObject *spawn_object_and_link_related(u32 a1, u32 a2, u32 a3, u32 a4, BattleObject *related);

/* collision data, layout as this function uses it */
typedef struct {
    u8 pad_00[0xA4];
    u8 HitType;
} ArmHitCollisionData;

enum {
    ARM_HIT_TYPE_FIRST = 0xF4, /* the two hit types that get an arm hit effect */
    ARM_HIT_TYPE_SECOND = 0xF7,
    ARM_ATTACHMENT_POSE = 5, /* arm slot whose position is looked up */
    ARM_HIT_EFFECT_KIND = 3  /* kind of effect object to spawn */
};

/* Arm hit effect: when the object's hit type is one of the two arm hit types, spawn the
 * effect where the arm connects, linked to the object. All the values handed in are
 * handed back unchanged. */
ArmHitEffectRegs battle_spawnArmHitEffect(u32 caller_value, BattleObject *obj, u32 passthrough_a, u32 passthrough_b) {
    ArmHitEffectRegs unchanged = {caller_value, obj, passthrough_a, passthrough_b};
    ArmHitCollisionData *collision = (ArmHitCollisionData *)obj->CollisionDataPtr;
    u8 hit_type = collision->HitType;

    if (hit_type != ARM_HIT_TYPE_FIRST && hit_type != ARM_HIT_TYPE_SECOND) {
        return unchanged;
    }

    ArmPosition_getBattleArmPositionMaybe_8018810 position =
        get_battle_arm_position(obj->NameID, ARM_ATTACHMENT_POSE, obj->Alliance, obj->DirectionFlip);

    /* the offsets go to the spawner in the upper halfword */
    spawn_object_and_link_related(position.x << 16, 0, position.y << 16, ARM_HIT_EFFECT_KIND, obj);

    return unchanged;
}

/* battle_spawnArmHitEffect_801A4A6: inputs r5 lr; outputs r4 r5 r6 r7 */
Next battle_spawnArmHitEffect_801A4A6(void) {
    u32 object = R5;
    ArmHitEffectRegs res = battle_spawnArmHitEffect(R4, G(BattleObject, object), R6, R7);
    R4 = res.r4;
    R5 = object;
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
    result.collisionData->BugToInflict = result.packed;
    return result;
}

/* battle_collisionSetPackedParam(r0 = low byte, r1 = high byte, r5 = battle object) */
Next battle_collisionSetPackedParam(void) {
    PackedParamResult result = set_collision_packed_param(G(BattleObject, R5), R0, R1);
    SET_FLAGS_ADD(result.highBits, R0);
    R0 = COLLISION_PACKED_PARAM;
    R1 = result.packed;
    R3 = (u32)(uintptr_t)result.collisionData;
    RETURN_TO_CALLER();
}

/* ── battle_getCollidingObjects ── */
enum {
    OBJECT_POINTER_SIZE = 4 /* bytes one collected object pointer takes in dest */
};

/* The accumulated collision flag that stands for the eCollisionData entry being looked at */
#define CURRENT_ENTRY_FLAG 0x80000000u

/* Collect the parent objects of everything this battle object has collided with.
 * Each accumulated collision flag, from bit 31 downwards, stands for one eCollisionData
 * entry in ascending order. Writes object pointers to dest while at least one more
 * pointer fits in destSize, and returns how many were written.
 * dest is a u32 guest address because the callers in other files pass it as one.
 * The headers declare no typed global for eCollisionData, so the table is reached by
 * its label address. */
u32 get_colliding_objects(BattleObject **dest, s32 destSize, BattleObject *object) {
    u32 hitFlags = object->CollisionDataPtr->HitByMask;
    CollisionData *entry = collision_entries;
    u32 count = 0;

    while (destSize >= OBJECT_POINTER_SIZE && hitFlags != 0) {
        bool collided = (hitFlags & CURRENT_ENTRY_FLAG) != 0;
        hitFlags <<= 1;

        if (collided) {
            *dest++ = entry->ParentObjectPtr;
            destSize -= OBJECT_POINTER_SIZE;
            count++;
        }
        entry++;
    }

    return count;
}

/* battle_getCollidingObjects(r0 = dest buffer, r1 = buffer size in bytes,
 *                            r5 = battle object) -> r0 = object count */
Next battle_getCollidingObjects(void) {
    R0 = get_colliding_objects(G(BattleObject *, R0), (s32)R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_ai_markWindBoxReady_801A506 ── */
AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);

#define AI_FLAG_WIND_BOX_READY 0x80000000u

/* Battle AI: if the object's collision data has both a non-zero damage multiplier
 * and a non-zero final damage, set the wind box ready flag in its AI data. */
void mark_wind_box_ready(BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;

    if (collision_data->WeaknessBonus == 0) {
        return;
    }
    if (collision_data->FinalDamage == 0) {
        return;
    }
    set_ai_data_flags(AI_FLAG_WIND_BOX_READY, battle_object);
}

Next battle_ai_markWindBoxReady_801A506(void) {
    mark_wind_box_ready(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyStatusEffect_801A554 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline void call_object_setFlag2_battleObject_applyStatusEffect_801A554(u32 flagsToSet,
                                                                               BattleObject *battleObject) {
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
/* low nibble of a status value: the record within its table */
#define STATUS_RECORD_MASK 0xF

/* Applies the object's final status effect: patches its collision data from the
 * effect table, sets flag2 for the effect, and clears flag2 for the 0x50..0x55 range. */
void apply_status_effect(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 status = collision->StatusEffectFinal;
    if (status == 0) {
        return;
    }

    /* High nibble picks a record table, low nibble picks an 8-byte record in it. */
    u32 table_index = ((status >> 4) - 1) << 2;
    Rec_apply_status_effect_record *table =
        battleStatusEffectTable_80209EC[table_index / sizeof(*battleStatusEffectTable_80209EC)];
    Rec_apply_status_effect_record *record = &table[status & STATUS_RECORD_MASK];

    /* The record says which halfword of the collision data to overwrite (as a byte offset). */
    u32 patch_value = record->unk_04;
    u32 patch_offset = record->unk_06;
    u16 *collision_halfwords = (u16 *)collision;
    collision_halfwords[patch_offset / sizeof(u16)] = patch_value;

    call_object_setFlag2_battleObject_applyStatusEffect_801A554(record->unk_00, object);

    if (status >= STATUS_CLEAR_FLAG_MIN && status <= STATUS_CLEAR_FLAG_MAX) {
        call_object_clearFlag2_battleObject_applyStatusEffect_801A554(FLAG2_CLEAR_ID, object);
    }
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

/* A status effect ID holds its family in the high nibble and its index in the family in the low one. */
enum { STATUS_FAMILY_SHIFT = 4, STATUS_INDEX_MASK = 0xF };

/* If the object's final status effect belongs to family 1 (high nibble), start that
 * effect: load its timer into the collision data and set its flags on the object. */
void apply_status_effect_family1(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 status = collision->StatusEffectFinal;
    u32 family = status >> STATUS_FAMILY_SHIFT;
    Rec_apply_status_effect_record *family_table;
    Rec_apply_status_effect_record *entry;
    u32 timer_value, timer_offset;
    u16 *collision_halfwords;

    if (status == 0 || family != 1) {
        return;
    }

    /* The first pointer of the table is the list of family 1 effects. */
    family_table = battleStatusEffectTable_80209EC[0];
    entry = &family_table[status & STATUS_INDEX_MASK];

    timer_value = entry->unk_04;
    timer_offset = entry->unk_06;
    /* The entry gives the byte offset of this effect's halfword timer in the collision data. */
    collision_halfwords = (u16 *)collision;
    collision_halfwords[timer_offset / sizeof(u16)] = timer_value;

    call_object_setFlag2_battle_applyStatusEffectFamily1(entry->unk_00, object);
}

/* battle_applyStatusEffectFamily1(r5 = battle object) */
Next battle_applyStatusEffectFamily1(void) {
    apply_status_effect_family1(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyStatusEffectById_801A5BA ── */
/*
 * battle_applyStatusEffectById_801A5BA: Proposed name: battleObject_applyStatusEffect_801A5BA. Looks up a status effect entry in the
 * battle status effect table, stores its value into the object's status fields, and sets its flag bits.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801A5BA-0801A5E2
 * THUMB, bn6f asm00_2.s:24732). Contract: inputs r0 r1 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801A5BA_typed) */
static Next L_battle_applyStatusEffectById_801A5BA(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR, c = cpu.c, v = cpu.v;
    /* 0801A5BA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801A5BC: ldr r3, [r0,#0x54] */
    r3 = LD32(r0 + 0x54);
    /* 0801A5BE: cmp r1, #0 */
    if (r1 == 0) {
        goto L_0801A5E0;
    }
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
    {
        R0 = r0;
        SYNC_SNAP(R3) LR = (u32)0x801A5E0 | 1u;
        CALL_LEAF(object_setFlag2, 0x801A5E0);
        SYNC_CHECK(0x801A5E0, R3);
        lr = LR;
        RET_ASSERT(0x801A5E0);
    }
L_0801A5E0:;
    /* 0801A5E0: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801A5BA_typed(u32 a0, u32 a1, u32 a5) {
    R0 = a0;
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_applyStatusEffectById_801A5BA);
    LR = return_address;
}

/*
 * battle_applyStatusEffectById_801A5BA(r0 = a0, r1 = a1, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_applyStatusEffectById_801A5BA(void) {
    sub_801A5BA_typed(R0, R1, R5);
    return DONE;
}

/* ── battle_ClearObjectCollisionResult_801A5E2 ── */
/* CollisionData as this function uses it: one more result word at 0x4C. */
typedef struct {
    u8 pad_00[0x4C];
    u32 unk_4C;
} CollisionResultRecord;

/* Zero the last-hit object pointer and the word at offset 0x4C of the
 * battle object's collision data. */
void clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->StatusEffectObjectPtr = 0;
    ((CollisionResultRecord *)collision_data)->unk_4C = 0;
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
static inline u32 call_object_clearFlag2_battleObject_handleFlashingInvisTick_801A5EE(u32 clearMask,
                                                                                      BattleObject *object) {
    return clear_object_flags2(clearMask, object).flags;
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_handleFlashingInvisTick_801A5EE(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battleObject_handleFlashingInvisTick_801A5EE(u32 clear_mask,
                                                                                      BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

enum {
    FLASH_FLAG2_REQUEST = 0x2,    /* ObjectFlags2: the object asks for a flash */
    FLASH_FLAG1_INVIS = 0x2,      /* ObjectFlags1: chime when the timer runs out */
    FLASH_FLAG1_FLASHING = 0x200, /* ObjectFlags1: set while the timer runs */
    FLASH_DURATION_FRAMES = 120,
    FLASH_END_SOUND = 0x94
};

/* battleObject_handleFlashingInvisTick_801A5EE: 0801A5EE-0801A648 THUMB, bn6f asm00_2.s:24199 */
/* Ticks down an object's flashing-invisible timer while the battle is active.
 * A requested flash starts the timer if it is idle, and it counts down one
 * per tick. The flashing flag is set while the timer runs; the flashing and
 * invisibility flags are cleared once it finishes. A sound plays on the final
 * tick if the invisibility flag is set. */
void handle_flashing_invis_tick(BattleObject *object) {
    CollisionData *collision;
    u16 timer;
    u32 sound_param;

    /* Only run while the battle-state bit 0 is set */
    if ((call_battle_getFlags_battleObject_handleFlashingInvisTick_801A5EE() & 1) == 0) {
        return;
    }

    collision = object->CollisionDataPtr;

    /* Start the timer when idle and the object asks for a flash */
    if (collision->FlashingInvisTimer == 0) {
        if (call_object_getFlag2(object) & FLASH_FLAG2_REQUEST) {
            collision->FlashingInvisTimer = FLASH_DURATION_FRAMES;
        }
    }

    /* Consume the request; the value left by the clear is handed to the sound effect below */
    sound_param = call_object_clearFlag2_battleObject_handleFlashingInvisTick_801A5EE(FLASH_FLAG2_REQUEST, object);

    timer = collision->FlashingInvisTimer;
    if (timer != 0) {
        timer = timer - 1;
        collision->FlashingInvisTimer = timer;

        /* Still counting: keep the flashing flag and stop here */
        if (timer != 0) {
            call_object_setFlag1(FLASH_FLAG1_FLASHING, object);
            return;
        }

        /* Timer just ran out: chime if the object is invisible */
        if (call_object_getFlag_battleObject_handleFlashingInvisTick_801A5EE(object) & FLASH_FLAG1_INVIS) {
            play_sound_effect(FLASH_END_SOUND, sound_param);
        }
    }

    call_object_clearFlag_battleObject_handleFlashingInvisTick_801A5EE(FLASH_FLAG1_FLASHING | FLASH_FLAG1_INVIS,
                                                                       object);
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
#define COLLISION_FLAG_TIMER_GATE 0x00000004 /* bit that must be set to clear the timer */
#define COLLISION_FLAG_BLOCK      0x00001000 /* bit that, if set, blocks clearing */

u32 clear_invis_flash_timer_or_keep(BattleObject *battle_object, u32 previous_r3) {
    /* Z set means running; Z clear means paused, so leave. */
    if (!call_battle_isPaused_battle_clearInvisFlashTimer_801A648()) {
        return previous_r3;
    }

    CollisionData *collision = battle_object->CollisionDataPtr;
    u16 flash_timer = collision->FlashingInvisTimer;
    if (flash_timer == 0) {
        return (uintptr_t)collision;
    }

    u32 flags = collision->FlagsFromCollision;
    if ((flags & COLLISION_FLAG_TIMER_GATE) == 0) {
        return (uintptr_t)collision;
    }
    if ((flags & COLLISION_FLAG_BLOCK) != 0) {
        return (uintptr_t)collision;
    }

    /* Gate passed: stop the flashing-invisibility timer. */
    collision->FlashingInvisTimer = 0;
    return (uintptr_t)collision;
}

/* Entry for direct C callers, which have no incoming r3: returns 0 when paused. */
u32 clear_invis_flash_timer(BattleObject *battle_object) {
    return clear_invis_flash_timer_or_keep(battle_object, 0);
}

/* battle_clearInvisFlashTimer_801A648: inputs r5 (battle object), r10; outputs r3 */
Next battle_clearInvisFlashTimer_801A648(void) {
    R3 = clear_invis_flash_timer_or_keep(G(BattleObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── battle_setObjectInvisible ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battle_setObjectInvisible(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

enum {
    INVISIBLE_FRAMES = 0x78,       /* 120 frames (2 seconds) */
    OBJECT_FLAG_INVISIBLE = 1 << 9 /* collision flag set while the timer runs */
};

/* Make a battle object flash invisible: start its invisibility timer and set
 * the matching object flag. */
void set_object_invisible(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;

    collision->FlashingInvisTimer = INVISIBLE_FRAMES;
    call_object_setFlag1_battle_setObjectInvisible(OBJECT_FLAG_INVISIBLE, object);
}

/* battle_setObjectInvisible(r5 = battle object) */
Next battle_setObjectInvisible(void) {
    set_object_invisible(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_resetFlashingInvisTimer_801A67E ── */
/* Clears the flashing/invisibility timer in a battle object's collision data. */
u32 clear_flashing_invis_timer(BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->FlashingInvisTimer = 0;
    return (uintptr_t)collision_data;
}

Next battle_resetFlashingInvisTimer_801A67E(void) {
    clear_flashing_invis_timer(G(BattleObject, R5));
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
    /* 0801A686: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5) LR = (u32)0x801A69E | 1u;
        CALL_LEAF(ZeroFillByHalfword, 0x801A69E);
        SYNC_CHECK(0x801A69E, R4, R5);
        lr = LR;
        RET_ASSERT(0x801A69E);
    }
    /* 0801A69E: ldr r0, dword_801A7C0 // =0x106 */
    r0 = 0x106;
    /* 0801A6A0: bl object_clearFlag2 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x801A6A4 | 1u;
        CALL_LEAF(object_clearFlag2, 0x801A6A4);
        SYNC_CHECK(0x801A6A4, R4, R5);
        lr = LR;
        RET_ASSERT(0x801A6A4);
    }
    /* 0801A6A4: pop {r4,pc} */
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

enum { COLLISION_EXTRA_SIZE = 0x14 };

/* The collision data block's extra region, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    u8 Extra[COLLISION_EXTRA_SIZE];
} CollisionDataExtraLayout;

/* Clear the extra collision data for this battle object. */
void clear_collision_data_extra(BattleObject *battleObject) {
    CollisionDataExtraLayout *collisionData = (CollisionDataExtraLayout *)battleObject->CollisionDataPtr;
    call_ZeroFillByHalfword_battle_clearCollisionDataExtra((uintptr_t)collisionData->Extra,
                                                           sizeof(collisionData->Extra));
}

Next battle_clearCollisionDataExtra(void) {
    clear_collision_data_extra(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_incrementAllianceStatOnCollisionHit_801A6B4 ── */
/* battle_incrementAllianceStatOnCollisionHit_801A6B4 (0x0801A6B4):
 * If the battle object's HP digit-4 check passes, raise the NaviStats byte
 * of its side (index 0x18) by one, capped at 7. */
enum { NAVI_STAT_ALLIANCE_INDEX = 0x18, NAVI_STAT_ALLIANCE_MAX = 7 };

HpDigit4Check check_hp_digit4_state(Rec_check_hp_digit4_state_obj_state_base *obj_state_base, BattleObject *battle_obj,
                                    u32 passthrough_a);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
NaviStatsAddr write_navi_stats_byte(BattleObject *battle_object, u32 offset, u8 value);

AllianceStatHitResult increment_alliance_stat_on_collision_hit(BattleObject *battleObject, u32 carriedValue) {
    /* The carried value is handed back as it came in; callers do not use the second word. */
    AllianceStatHitResult result = {carriedValue, 0};

    /* The converted HP value that the check also returns is not used here. */
    HpDigit4Check check = check_hp_digit4_state(
        (Rec_check_hp_digit4_state_obj_state_base *)battleObject->CollisionDataPtr, battleObject, 0);
    if (!check.active) {
        return result;
    }

    s32 newStat = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_ALLIANCE_INDEX) + 1;
    if (newStat > NAVI_STAT_ALLIANCE_MAX) {
        newStat = NAVI_STAT_ALLIANCE_MAX;
    }

    write_navi_stats_byte(battleObject, NAVI_STAT_ALLIANCE_INDEX, newStat);
    return result;
}

/* battle_incrementAllianceStatOnCollisionHit_801A6B4(r5 = battle object, lr = return) */
Next battle_incrementAllianceStatOnCollisionHit_801A6B4(void) {
    u32 entryR4 = R4;
    u32 entryR6 = R6;
    u32 entryR7 = R7;
    AllianceStatHitResult regs = increment_alliance_stat_on_collision_hit(G(BattleObject, R5), entryR6);
    R6 = regs.r6;
    /* the callees may run register code inside: put back the preserved registers */
    R7 = entryR7;
    R4 = entryR4;
    RETURN_TO_CALLER();
}

/* ── battle_objectDieOnCollisionHit_801A6D6 ── */
HpDigit4Check check_hp_digit4_state(Rec_check_hp_digit4_state_obj_state_base *obj_state_base, BattleObject *battle_obj,
                                    u32 passthrough_a);

/* battle_objectDieOnCollisionHit_801A6D6: if the object's HP digit-4 check, run on its
 * collision data, reports active, set the object's HP to zero.
 * Returns the converter value the check hands back. */
u32 die_on_collision_hit(BattleObject *obj, u32 passthrough_a) {
    HpDigit4Check check =
        check_hp_digit4_state((Rec_check_hp_digit4_state_obj_state_base *)obj->CollisionDataPtr, obj, passthrough_a);

    if (check.active != 0) {
        obj->HP = 0;
    }

    return check.converter_value;
}

/* battle_objectDieOnCollisionHit_801A6D6: r5 = object, r2 = value passed to the check -> r2 */
Next battle_objectDieOnCollisionHit_801A6D6(void) {
    R2 = die_on_collision_hit(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_checkHPDigit4State_801A6E8 ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);

enum {
    HP_DIGIT_STATE_CHECK = 0xF7, /* scan HP for a 4 digit; clear state when none */
    HP_DIGIT_STATE_SET = 0xF4,   /* digit-4 state already active */
    BCD_DIGIT_MASK = 0xF,        /* lowest decimal digit of a packed BCD value */
    BCD_DIGIT_BITS = 4,          /* width of one packed BCD digit */
    TRIGGER_DIGIT = 4            /* HP digit that keeps the state active */
};

/* Active if the state is already set, or if it is being checked and HP has a 4 digit.
 * When the check finds no 4 digit, the state byte is cleared to 0.
 * Otherwise inactive. */
HpDigit4Check check_hp_digit4_state(Rec_check_hp_digit4_state_obj_state_base *obj_state_base, BattleObject *battle_obj,
                                    u32 passthrough_a) {
    HpDigit4Check check = {0, passthrough_a};
    u8 digit_state = obj_state_base->unk_A4;

    if (digit_state == HP_DIGIT_STATE_SET) {
        check.active = 1;
        return check;
    }
    if (digit_state != HP_DIGIT_STATE_CHECK) {
        return check;
    }

    /* Convert HP to BCD, then look at each decimal digit. The converter's last input
     * only comes back for values far above any HP, so the still-clear flag serves there. */
    u32 has_digit4 = 0;
    BcdResult bcd = bcd_convert_memory_bcdConvert(battle_obj->HP, passthrough_a, has_digit4);
    check.converter_value = bcd.digits_or_passthrough_a;

    u32 remaining_digits = bcd.packed_digits;
    do {
        if ((remaining_digits & BCD_DIGIT_MASK) == TRIGGER_DIGIT) {
            has_digit4 = 1;
        }
        remaining_digits >>= BCD_DIGIT_BITS;
    } while (remaining_digits != 0);

    if (!has_digit4) {
        obj_state_base->unk_A4 = 0;
    }

    check.active = has_digit4;
    return check;
}

/* battle_checkHPDigit4State_801A6E8: inputs r4 (state base), r5 (battle object) -> r0, r2 */
Next battle_checkHPDigit4State_801A6E8(void) {
    HpDigit4Check check =
        check_hp_digit4_state(G(Rec_check_hp_digit4_state_obj_state_base, R4), G(BattleObject, R5), R2);
    R0 = check.active;
    R2 = check.converter_value;
    RETURN_TO_CALLER();
}

/* ── battle_buffTwoStatsPlus2OnEventF6_801A720 ── */
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
/* generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function set_navi_stats_byte_for_object directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_AllianceFromBattleObject(u32 offset, u32 value,
                                                                        BattleObject *battle_object) {
    set_navi_stats_byte_for_object(battle_object, offset, (u8)value);
}

void apply_panel_event_f6_status(BattleObject *object);
/* generated wrapper: battle_applyPanelEventF6Status calls its typed function apply_panel_event_f6_status directly (C values, no guest registers) */
static inline void call_battle_applyPanelEventF6Status_battle_buffTwoStatsPlus2OnEventF6_801A720(BattleObject *object) {
    apply_panel_event_f6_status(object);
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

enum {
    PANEL_EVENT_F6 = 0xF6,    /* collision event that triggers this buff */
    FIRST_BUFFED_STAT = 0x18, /* offsets of the two navi stat bytes this event raises */
    SECOND_BUFFED_STAT = 0x19,
    BUFF_AMOUNT = 2,
    BUFFED_STAT_MAX = 7
};

/* Collision data, layout as this function uses it: the panel event byte. */
typedef struct {
    u8 pad_00[0xA4];
    u8 PanelEvent;
} PanelEventCollision;

/* Raise one navi stat by BUFF_AMOUNT, capped at BUFFED_STAT_MAX. */
static void raise_navi_stat_capped(u32 statOffset, BattleObject *battleObject) {
    s32 raised = get_alliance_navi_stats_byte(battleObject, statOffset) + BUFF_AMOUNT;
    if (raised > BUFFED_STAT_MAX) {
        raised = BUFFED_STAT_MAX;
    }
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(statOffset, raised, battleObject);
}

/* If the object's panel event is F6, raise both navi stats and apply the F6 panel status. */
void battle_buffTwoStatsPlus2OnEventF6(BattleObject *battleObject) {
    const PanelEventCollision *collision = (const PanelEventCollision *)battleObject->CollisionDataPtr;
    if (collision->PanelEvent != PANEL_EVENT_F6) {
        return;
    }
    raise_navi_stat_capped(FIRST_BUFFED_STAT, battleObject);
    raise_navi_stat_capped(SECOND_BUFFED_STAT, battleObject);
    call_battle_applyPanelEventF6Status_battle_buffTwoStatsPlus2OnEventF6_801A720(battleObject);
}

/* battle_buffTwoStatsPlus2OnEventF6_801A720(r5 = battle object) */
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

enum {
    PANEL_TYPE_F6 = 0xF6,     /* panel type that triggers the special-panel AI response */
    TARGET_COLUMNS_AHEAD = 2, /* how far past the front column the AI aims */
    TARGET_COLUMN_MAX = 7     /* the aim is capped at this column */
};

/* Collision data, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xA4];
    u8 PanelType;
} SpecialPanelCollisionData;

/* If the battle object stands on an F6 panel, aim the AI two columns ahead of
 * the front column (capped at column 7) and fire the F6 panel event. */
void aim_two_columns_ahead_on_special_panel(BattleObject *battle_object, u32 front_column) {
    SpecialPanelCollisionData *collision = (SpecialPanelCollisionData *)battle_object->CollisionDataPtr;
    if (collision->PanelType != PANEL_TYPE_F6) {
        return;
    }

    AIData *ai = battle_object->AIDataPtr;
    s32 target_column = front_column + TARGET_COLUMNS_AHEAD;
    if (target_column > TARGET_COLUMN_MAX) {
        target_column = TARGET_COLUMN_MAX;
    }
    ai->HPDrainLevel = target_column;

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

enum {
    PANEL_EVENT_STATUS_AND_BLIND = 0xF6, /* panel event handled here */
    PANEL_EVENT_STATUS_FLAG = 0x08,      /* flags 2 bit of the timed status */
    PANEL_EVENT_BLIND_FLAG = 0x20,       /* flags 2 bit of blindness */
    PANEL_EVENT_STATUS_FRAMES = 150,
    PANEL_EVENT_BLIND_FRAMES = 1200,
    FIRST_BLIND_EXEMPT_NAME_ID = 0x173,
    LAST_BLIND_EXEMPT_NAME_ID = 0x17E
};

/* The object's collision data, layout as this function uses it: the pending panel event. */
typedef struct {
    u8 pad_00[0xA4];
    u8 PanelEvent;
} PanelEventRecord;

void apply_panel_event_f6_status(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    PanelEventRecord *record = (PanelEventRecord *)collision;

    if (record->PanelEvent != PANEL_EVENT_STATUS_AND_BLIND) {
        return;
    }

    call_object_setFlag2_battle_applyPanelEventF6Status(PANEL_EVENT_STATUS_FLAG, object);
    collision->ParalyzeTimer = PANEL_EVENT_STATUS_FRAMES;

    /* Objects with name IDs in the exempt range are not blinded. */
    u16 name_id = object->NameID;
    if (name_id < FIRST_BLIND_EXEMPT_NAME_ID || name_id > LAST_BLIND_EXEMPT_NAME_ID) {
        call_object_setFlag2_battle_applyPanelEventF6Status(PANEL_EVENT_BLIND_FLAG, object);
        collision->BlindTimer = PANEL_EVENT_BLIND_FRAMES;
    }

    /* Consume the panel event. */
    record->PanelEvent = 0;
}

Next battle_applyPanelEventF6Status(void) {
    apply_panel_event_f6_status(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_installBarrier ── */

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
    collision->BarrierDamageThreshold = params->unk_02;

    result.counter = params->unk_04;
    collision->BarrierTimer = result.counter;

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

PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

enum {
    BARRIER_ELEC = 8,
    BARRIER_AURA = 0xA,
    BARRIER_BLOWN_AWAY = 0x10,

    BLOW_AWAY_SECONDARY_ELEMENT = 0x20,
    BLOW_AWAY_HIT_TYPES = 0xA20,

    ACTION_PAUSING_RECHARGE = 7,

    ELEC_RECHARGE_FRAMES = 0xF0,
    ELEC_RECHARGED_HP = 1,
    AURA_COOLDOWN_FRAMES = 0x78,
    AURA_FULL_HP = 0xC8,
    AURA_REGEN_FRAMES = 6,
    BARRIER_TIMER_ENDLESS = 0xFFFF,

    DAMAGE_HALVING_PANEL_TYPE = 5,

    CLEARED_COLLISION_FLAGS = 0x50
};

/* Halfwords of the collision data cleared after a hit; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u16 ExclamationIndicator;
    u8 pad_76[0x2E];
    u16 unk_A4;
} BarrierHitHalfwords;

/* The barrier HP is read and written together with the byte after it. */
static u16 *barrier_hp_halfword(CollisionData *coll) {
    return (u16 *)&coll->BarrierHP;
}

/* Clear the barrier and its counters (the barrier was broken or cancelled). */
static void clear_barrier(CollisionData *coll) {
    coll->Barrier = 0;
    coll->BarrierTimer = 0;
    coll->BarrierHP = 0;
}

/* Clear the per-hit damage and status data after the barrier has absorbed the hit. */
static void clear_hit_data(CollisionData *coll) {
    BarrierHitHalfwords *halfwords = (BarrierHitHalfwords *)coll;

    coll->PanelDamage1 = 0;
    coll->PanelDamage2 = 0;
    coll->PanelDamage3 = 0;
    coll->PanelDamage4 = 0;
    coll->PanelDamage5 = 0;
    coll->MoodDamage = 0;
    coll->MoodHitAccumulator = 0;
    coll->CounterHealHits = 0;
    coll->HitModifierFinal = 0;
    coll->StatusEffectFinal = 0;
    halfwords->unk_A4 = 0;
    halfwords->ExclamationIndicator = 0;
    coll->HitSecondaryElements = 0;
    coll->FlagsFromCollision &= ~CLEARED_COLLISION_FLAGS;
}

/* Barrier damage handling: the elec barrier breaks on elec damage, an aura breaks on
 * damage of its element, otherwise damage is subtracted from the barrier HP.
 * Returns the effect argument: the elec damage accumulator when elec breaks the barrier,
 * the panel lookup's code address after a lookup, else the value passed in. */
static u32 apply_barrier_damage(CollisionData *coll, u32 barrier, u32 effect_arg) {
    if (barrier == BARRIER_ELEC && coll->ElecElementDamage != 0) {
        u32 accumulated = *(u16 *)&coll->ElecElementDamageAccumulator;
        coll->PanelDamage4 += accumulated;
        clear_barrier(coll);
        return accumulated;
    }

    u32 index = coll->BarrierIndex;
    if (index != 0 && (&coll->PrimaryElementDamages)[index] != 0) {
        clear_barrier(coll);
        return effect_arg;
    }

    u32 damage = coll->NullElementDamage + coll->HeatElementDamage + coll->AquaElementDamage + coll->ElecElementDamage +
                 coll->WoodElementDamage;

    PanelDataLookup lookup = panel_data_lookup(coll->PanelX, coll->PanelY);
    effect_arg = A__object_getPanelDataOffset + 1;
    if (lookup.panelData->Type == DAMAGE_HALVING_PANEL_TYPE) { /* halve damage (round up) */
        damage = (damage + 1) >> 1;
    }

    if ((s32)damage >= coll->BarrierDamageThreshold) {
        s32 hp = coll->BarrierHP - damage;
        coll->BarrierHP = hp;
        if (hp <= 0) {
            if (barrier != BARRIER_ELEC && barrier != BARRIER_AURA && coll->Barrier != BARRIER_BLOWN_AWAY) {
                coll->Barrier = 0;
            }
            coll->BarrierTimer = 0;
            coll->BarrierHP = 0;
        }
    }
    clear_hit_data(coll);
    return effect_arg;
}

u32 update_barrier_status(BattleObject *obj, u32 effect_arg) {
    if (call_battle_isPaused_battleObject_updateBarrierStatus_801A802() == 0) {
        return effect_arg;
    }

    CollisionData *coll = obj->CollisionDataPtr;
    u32 barrier = coll->Barrier;
    if (barrier == 0) {
        return effect_arg;
    }

    /* Aura/elec barriers with no HP left are not checked for being hit */
    bool check_hit = true;
    if ((barrier == BARRIER_AURA || barrier == BARRIER_ELEC) && *barrier_hp_halfword(coll) == 0) {
        check_hit = false;
    }

    if (check_hit) {
        if ((coll->CollisionSecondaryElements & BLOW_AWAY_SECONDARY_ELEMENT) ||
            (coll->HitByTypeFlags & BLOW_AWAY_HIT_TYPES)) {
            /* Barrier was hit: turn into the blown-away state and save the hit modifier */
            barrier = BARRIER_BLOWN_AWAY;
            coll->Barrier = barrier;
            *barrier_hp_halfword(coll) = 0;
            coll->SavedHitModifier = coll->HitModifierFinal;
        }
    }

    if (barrier == BARRIER_ELEC) {
        if (*barrier_hp_halfword(coll) == 0) {
            /* Elec barrier is down: recharge timer, unless the player is busy */
            if (call_battle_isTimeStop_battleObject_updateBarrierStatus_801A802()) {
                u32 action = obj->CurAction;
                if (action != ACTION_PAUSING_RECHARGE && action != CUR_ACTION_DYING) {
                    u32 counter = coll->BarrierTimer + 1;
                    coll->BarrierTimer = counter;
                    if (counter >= ELEC_RECHARGE_FRAMES) {
                        *barrier_hp_halfword(coll) = ELEC_RECHARGED_HP;
                    }
                }
            }
            return effect_arg;
        }
    } else if (barrier == BARRIER_AURA) {
        u32 hp = *barrier_hp_halfword(coll);
        if (hp == 0) {
            /* Aura is down: count a cooldown before it comes back */
            if (call_battle_isTimeStop_battleObject_updateBarrierStatus_801A802()) {
                u32 cooldown = coll->BarrierBreakCooldown + 1;
                coll->BarrierBreakCooldown = cooldown;
                if (cooldown >= AURA_COOLDOWN_FRAMES) {
                    *barrier_hp_halfword(coll) = AURA_FULL_HP;
                }
            }
            return effect_arg;
        }
        /* At full HP or more, the original stores the low byte of the hit-type flags
         * in the regeneration counter. */
        u32 count = coll->HitByTypeFlags;
        if (hp < AURA_FULL_HP) {
            count = coll->BarrierBreakCounter + 1;
            if (count >= AURA_REGEN_FRAMES) {
                *barrier_hp_halfword(coll) = hp + 1;
                count = 0;
            }
        }
        coll->BarrierBreakCounter = count;
    } else {
        /* Timed barrier: count down the duration (not during time stop unless blown away) */
        if (coll->Barrier == BARRIER_BLOWN_AWAY || call_battle_isTimeStop_battleObject_updateBarrierStatus_801A802()) {
            u32 counter = coll->BarrierTimer;
            if (counter != BARRIER_TIMER_ENDLESS) {
                s32 left = counter - 1;
                coll->BarrierTimer = left;
                if (left <= 0) {
                    coll->Barrier = 0;
                }
            }
        }
    }

    return apply_barrier_damage(coll, barrier, effect_arg);
}

/* battleObject_updateBarrierStatus_801A802(r5 = battle object) -> r2 */
Next battleObject_updateBarrierStatus_801A802(void) {
    R2 = update_barrier_status(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_getByte16OfBlock54_801A9A4 ── */
/*
 * battleObject_getByte16OfBlock54_801A9A4: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801A9A4-0801A9AA
 * THUMB, bn6f asm00_2.s:25379). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801A9A4_typed) */
static Next L_battleObject_getByte16OfBlock54_801A9A4(void) {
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
    run(L_battleObject_getByte16OfBlock54_801A9A4);
    LR = return_address;
}

/*
 * battleObject_getByte16OfBlock54_801A9A4(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_getByte16OfBlock54_801A9A4(void) {
    sub_801A9A4_typed(R5);
    return DONE;
}

/* ── object_setPtr54Byte16_801A9AA ── */
/*
 * object_setPtr54Byte16_801A9AA: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801A9AA-0801A9B8
 * THUMB, bn6f asm00_2.s:25388). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801A9AA_typed) */
static Next L_object_setPtr54Byte16_801A9AA(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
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
    run(L_object_setPtr54Byte16_801A9AA);
    LR = return_address;
}

/*
 * object_setPtr54Byte16_801A9AA(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_setPtr54Byte16_801A9AA(void) {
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

void remove_collision_data_object_removeCollisionData(BattleObject *object);

BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battleObject_processCollisionResults_801A9B8(void) {
    return check_battle_over().result;
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_processCollisionResults_801A9B8(BattleObject *object) {
    return object_read_flags(object);
}

PoisonPanelResult update_poison_panel(BattleObject *object);
/* generated wrapper: object_updatePoisonPanelStatus_801A186 calls its typed function update_poison_panel directly (C values, no guest registers) */
static inline void call_object_updatePoisonPanelStatus_801A186_battleObject_processCollisionResults_801A9B8(
    BattleObject *object) {
    update_poison_panel(object);
}

AllianceStatHitResult increment_alliance_stat_on_collision_hit(BattleObject *battleObject, u32 entryR6);
void battle_buffTwoStatsPlus2OnEventF6(BattleObject *battleObject);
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
static inline void call_battle_applyFlattenHitStatus_800EB26_battleObject_processCollisionResults_801A9B8(
    BattleObject *object) {
    apply_flatten_hit_status(object);
}

void apply_status_effect(BattleObject *object);
/* generated wrapper: battleObject_applyStatusEffect_801A554 calls its typed function apply_status_effect directly (C values, no guest registers) */
static inline void call_battleObject_applyStatusEffect_801A554_battleObject_processCollisionResults_801A9B8(
    BattleObject *object) {
    apply_status_effect(object);
}

void toggle_alliance_and_accumulate_collision(BattleObject *battle_object);
u32 total_panel_damage(BattleObject *object_ptr);
void tick_counter_timer(BattleObject *battle_object);

u32 clear_invis_flash_timer(BattleObject *battle_object);
/* generated wrapper: battle_clearInvisFlashTimer_801A648 calls its typed function clear_invis_flash_timer directly (C values, no guest registers) */
static inline void call_battle_clearInvisFlashTimer_801A648_battleObject_processCollisionResults_801A9B8(
    BattleObject *battle_object) {
    clear_invis_flash_timer(battle_object);
}

HitEffectResult spawn_hit_effect(BattleObject *object, u32 soundArg, bool carry, bool overflow);

#define BATTLE_FLAG_ACTIVE      0x1
#define OBJECT_FLAG_SKIP_HITS   0x100
#define NAMEID_STATUS_IMMUNE_LO 0x125
#define NAMEID_STATUS_IMMUNE_HI 0x12A

/* Apply this frame's collision results to a battle object: status effects,
 * panel effects, stat buffs, damage, and finally the hit effect.
 * incoming_value is handed on to the barrier update and the hit effect.
 * carried_value is handed on to the alliance stat update. */
void process_collision_results_battleObject_processCollisionResults_801A9B8(BattleObject *object, u32 incoming_value,
                                                                            u32 carried_value) {
    call_sprite_clearFinalPalette_battleObject_processCollisionResults_801A9B8((ObjectHeader *)object);
    CollisionData *collision = object->CollisionDataPtr;

    /* Only while the battle is running */
    if ((call_battle_getFlags_battleObject_processCollisionResults_801A9B8() & BATTLE_FLAG_ACTIVE) == 0) {
        return;
    }

    remove_collision_data_object_removeCollisionData(object);

    if (call_battle_isBattleOver_battleObject_processCollisionResults_801A9B8() != 0) {
        return;
    }
    if (call_object_getFlag_battleObject_processCollisionResults_801A9B8(object) & OBJECT_FLAG_SKIP_HITS) {
        return;
    }

    update_barrier_status(object, incoming_value);
    call_object_updatePoisonPanelStatus_801A186_battleObject_processCollisionResults_801A9B8(object);
    ice_panel_freeze_tick(object);
    battle_tickAiSelfDrain(object);
    handle_battle_object_impact(object);
    hive_block(object);
    increment_alliance_stat_on_collision_hit(object, carried_value);
    battle_buffTwoStatsPlus2OnEventF6(object);
    apply_chip_alliance_effect(object);
    apply_hit_modifiers(object, collision);
    call_battle_applyFlattenHitStatus_800EB26_battleObject_processCollisionResults_801A9B8(object);

    /* Objects 0x125..0x12A are immune to status effects */
    s32 name_id = object->NameID;
    if (name_id < NAMEID_STATUS_IMMUNE_LO || name_id > NAMEID_STATUS_IMMUNE_HI) {
        call_battleObject_applyStatusEffect_801A554_battleObject_processCollisionResults_801A9B8(object);
    }

    clear_chip_selection_on_air_shoe(object);
    toggle_alliance_and_accumulate_collision(object);
    total_panel_damage(object);
    tick_counter_timer(object);
    battle_object_clear_pending_hit_if_collision_processed(object);
    call_battle_clearInvisFlashTimer_801A648_battleObject_processCollisionResults_801A9B8(object);
    spawn_hit_effect(object, incoming_value, false, false);
}

/* battleObject_processCollisionResults_801A9B8: the battle object is in the
 * object register, the toolkit is the global eToolkit */
Next battleObject_processCollisionResults_801A9B8(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* kept across the callees */
    u32 object = R5;
    R7 = (u32)(uintptr_t)G(BattleObject, object)->CollisionDataPtr; /* read by the collision removal routine */
    process_collision_results_battleObject_processCollisionResults_801A9B8(G(BattleObject, object), R2, saved_r6);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runPerFrameUpdate_801AA48 ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
u32 battle_get_flags(void);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 object_read_flags(BattleObject *object);
u32 update_barrier_status(BattleObject *obj, u32 r2);
PoisonPanelResult update_poison_panel(BattleObject *object);
void ice_panel_freeze_tick(BattleObject *object);
void battle_tickAiSelfDrain(BattleObject *battleObject);
void handle_battle_object_impact(BattleObject *battle_object);
void hive_block(BattleObject *object);
AllianceStatHitResult increment_alliance_stat_on_collision_hit(BattleObject *battleObject, u32 entryR6);
void battle_buffTwoStatsPlus2OnEventF6(BattleObject *battleObject);
void apply_chip_alliance_effect(BattleObject *battle_object);
void apply_hit_modifier_flags(BattleObject *object, CollisionData *collision);
void apply_flatten_hit_status(BattleObject *object);
void apply_status_effect(BattleObject *object);
void clear_chip_selection_on_air_shoe(BattleObject *obj);
void toggle_alliance_and_accumulate_collision(BattleObject *battle_object);
u32 total_panel_damage(BattleObject *object_ptr);
void tick_counter_timer(BattleObject *battle_object);
u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);
u32 clear_invis_flash_timer_or_keep(BattleObject *battle_object, u32 previous_r3);
HitEffectResult spawn_hit_effect(BattleObject *object, u32 soundArg, bool carry, bool overflow);

#define BATTLE_FLAG_UPDATE_OBJECTS 0x1
#define OBJECT_FLAG_SKIP_UPDATE    0x100

/* Pack what the update hands back to its caller: the returned word and the object. */
static PerFrameUpdateResult per_frame_result(BattleObject *object) {
    PerFrameUpdateResult result = {0};

    result.objectWord = (uintptr_t)object;
    return result;
}

/* Per-frame upkeep of a battle object: statuses, panel effects, incoming hits,
 * damage, timers and finally the hit effect. Stops early while objects are not
 * being updated, once the battle is over, or if the object is flagged to be skipped.
 * The incoming word goes to the barrier update, whose result the hit effect takes. */
PerFrameUpdateResult run_per_frame_update(BattleObject *object, u32 incoming_word) {
    clear_final_palette((ObjectHeader *)object);
    CollisionData *collision = object->CollisionDataPtr;

    u32 battle_flags = battle_get_flags();
    if (!(battle_flags & BATTLE_FLAG_UPDATE_OBJECTS)) {
        return per_frame_result(object);
    }

    remove_collision_data_object_removeCollisionData(object);

    BattleOverResult battle_over = check_battle_over();
    if (battle_over.result != 0) {
        return per_frame_result(object);
    }

    u32 object_flags = object_read_flags(object);
    if (object_flags & OBJECT_FLAG_SKIP_UPDATE) {
        return per_frame_result(object);
    }

    /* statuses and panel effects */
    u32 barrier_word = update_barrier_status(object, incoming_word);
    update_poison_panel(object);
    ice_panel_freeze_tick(object);
    battle_tickAiSelfDrain(object);

    /* incoming hits */
    handle_battle_object_impact(object);
    hive_block(object);
    increment_alliance_stat_on_collision_hit(object, 0); /* its handed-back words are not needed */
    battle_buffTwoStatsPlus2OnEventF6(object);
    apply_chip_alliance_effect(object);
    apply_hit_modifier_flags(object, collision);
    apply_flatten_hit_status(object);
    apply_status_effect(object);
    clear_chip_selection_on_air_shoe(object);
    toggle_alliance_and_accumulate_collision(object);

    /* damage, timers and the hit effect */
    total_panel_damage(object);
    tick_counter_timer(object);
    battle_object_clear_pending_hit_if_collision_processed(object);
    clear_invis_flash_timer_or_keep(object, 0); /* the kept word is not needed */

    /* carry and overflow are only passed through, and no caller reads them */
    spawn_hit_effect(object, barrier_word, false, false);

    return per_frame_result(object);
}

/* battleObject_runPerFrameUpdate_801AA48(r4, r5 = battle object, r2 = incoming word).
 * r4, r6 and r7 are held across the call, since callees may disturb them. */
Next battleObject_runPerFrameUpdate_801AA48(void) {
    u32 held_r4 = R4, held_r6 = R6, held_r7 = R7;
    /* the collision-data removal routine reads the object's collision data from r7 */
    R7 = (u32)(uintptr_t)G(BattleObject, R5)->CollisionDataPtr;
    PerFrameUpdateResult result = run_per_frame_update(G(BattleObject, R5), R2);
    R5 = result.objectWord;
    R4 = held_r4, R6 = held_r6, R7 = held_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_processCollisionResultsByMode_801AAC0 ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
u32 battle_get_flags(void);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 object_read_flags(BattleObject *object);
u32 update_barrier_status(BattleObject *obj, u32 passthrough);
PoisonPanelResult update_poison_panel(BattleObject *object);
void ice_panel_freeze_tick(BattleObject *object);
u32 get_battle_mode(void);
void battle_tickAiSelfDrain(BattleObject *battleObject);
void handle_battle_object_impact(BattleObject *battle_object);
void hive_block(BattleObject *object);
AllianceStatHitResult increment_alliance_stat_on_collision_hit(BattleObject *battleObject, u32 entryR6);
void battle_buffTwoStatsPlus2OnEventF6(BattleObject *battleObject);
void apply_chip_alliance_effect(BattleObject *battle_object);
void apply_hit_modifiers(BattleObject *object, CollisionData *collision);
void apply_flatten_hit_status(BattleObject *object);
void apply_status_effect(BattleObject *object);
void clear_chip_selection_on_air_shoe(BattleObject *obj);
void toggle_alliance_and_accumulate_collision(BattleObject *battle_object);
u32 total_panel_damage(BattleObject *object_ptr);
void tick_counter_timer(BattleObject *battle_object);
u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);
u32 clear_invis_flash_timer(BattleObject *battle_object);
HitEffectResult spawn_hit_effect(BattleObject *object, u32 soundArg, bool carry, bool overflow);

enum {
    BATTLE_FLAG_PROCESS_COLLISIONS = 1,
    OBJECT_FLAG_SKIP_COLLISION_RESULTS = 0x100,
    BATTLE_MODE_WITHOUT_AI_SELF_DRAIN = 0xA
};

/* Process the results of a collision for one battle object: remove its collision data,
 * then (if the battle is still running and the object isn't flagged) apply barrier, panel,
 * impact, buff, damage and hit-effect handling in order.
 * Both arguments are handed back unchanged. */
CollisionResultsRegs process_collision_results(u32 preserved_value, BattleObject *object) {
    CollisionData *collision;
    PoisonPanelResult poison;
    u32 hit_effect_arg;

    clear_final_palette((ObjectHeader *)object);
    collision = object->CollisionDataPtr;

    if (!(battle_get_flags() & BATTLE_FLAG_PROCESS_COLLISIONS)) {
        return (CollisionResultsRegs){preserved_value, (uintptr_t)object};
    }

    remove_collision_data_object_removeCollisionData(object);

    /* Nothing more to do once the battle is over or the object is flagged to be skipped */
    if (check_battle_over().result != 0 || (object_read_flags(object) & OBJECT_FLAG_SKIP_COLLISION_RESULTS)) {
        return (CollisionResultsRegs){preserved_value, (uintptr_t)object};
    }

    /* The hit effect is given whatever the barrier and poison panel updates leave behind */
    hit_effect_arg = update_barrier_status(object, 0);
    poison = update_poison_panel(object);
    if (poison.set_r2) {
        hit_effect_arg = poison.r2_value;
    }
    ice_panel_freeze_tick(object);

    if (get_battle_mode() != BATTLE_MODE_WITHOUT_AI_SELF_DRAIN) {
        battle_tickAiSelfDrain(object);
    }

    handle_battle_object_impact(object);
    hive_block(object);
    /* The second argument is only handed back in the result, which is not needed here */
    increment_alliance_stat_on_collision_hit(object, 0);
    battle_buffTwoStatsPlus2OnEventF6(object);
    apply_chip_alliance_effect(object);

    apply_hit_modifiers(object, collision);
    apply_flatten_hit_status(object);
    apply_status_effect(object);
    clear_chip_selection_on_air_shoe(object);

    toggle_alliance_and_accumulate_collision(object);

    total_panel_damage(object);
    tick_counter_timer(object);
    battle_object_clear_pending_hit_if_collision_processed(object);
    clear_invis_flash_timer(object);
    spawn_hit_effect(object, hit_effect_arg, false, false);

    return (CollisionResultsRegs){preserved_value, (uintptr_t)object};
}

/* battleObject_processCollisionResultsByMode_801AAC0(r4, r5, r10) -> r4, r5
 * r7 holds the object's collision data while the callees run (the collision removal
 * handler reads it). The original pushes/pops r7, so it is restored here. */
Next battleObject_processCollisionResultsByMode_801AAC0(void) {
    u32 saved_r7 = R7;
    R7 = (u32)(uintptr_t)G(BattleObject, R5)->CollisionDataPtr;
    CollisionResultsRegs res = process_collision_results(R4, G(BattleObject, R5));
    R4 = res.r4;
    R5 = res.r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_handleCollisionAndStatusTick_801AB40 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
u32 battle_get_flags(void);
BattleOverResult check_battle_over(void);
u32 object_read_flags(BattleObject *object);
u32 update_barrier_status(BattleObject *obj, u32 removal_status);
PoisonPanelResult update_poison_panel(BattleObject *object);
void ice_panel_freeze_tick(BattleObject *object);
void battle_tickAiSelfDrain(BattleObject *battleObject);
void handle_battle_object_impact(BattleObject *battle_object);
void hive_block(BattleObject *object);
AllianceStatHitResult increment_alliance_stat_on_collision_hit(BattleObject *battleObject, u32 entryR6);
void battle_buffTwoStatsPlus2OnEventF6(BattleObject *battleObject);
void apply_chip_alliance_effect(BattleObject *battle_object);
void apply_hit_modifier_flags(BattleObject *object, CollisionData *collision);
void apply_flatten_hit_status(BattleObject *object);
void apply_status_effect_family1(BattleObject *object);
void clear_chip_selection_on_air_shoe(BattleObject *obj);
void toggle_alliance_and_accumulate_collision(BattleObject *battle_object);
u32 total_panel_damage(BattleObject *object_ptr);
void tick_counter_timer(BattleObject *battle_object);
u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);
u32 clear_invis_flash_timer(BattleObject *battle_object);
HitEffectResult spawn_hit_effect(BattleObject *object, u32 soundArg, bool carry, bool overflow);

#define BATTLE_FLAG_COLLISION_ACTIVE 0x1   /* battle_getFlags: collision/status processing runs */
#define OBJECT_FLAG_SKIP_TICK        0x100 /* object_getFlag: object skips this tick */

/* Per-frame collision and status processing for one battle object: drops its old
 * collision data, ticks barrier/panel/timer statuses, applies whatever hit it took
 * this frame and finally spawns the hit effect.
 * effect_arg is handed on through the barrier and poison panel updates to the hit effect;
 * alliance_stat_value is handed to the alliance stat update. */
void handle_collision_and_status_tick(BattleObject *object, u32 effect_arg, u32 alliance_stat_value) {
    clear_final_palette((ObjectHeader *)object);
    CollisionData *collision = object->CollisionDataPtr;

    if (!(battle_get_flags() & BATTLE_FLAG_COLLISION_ACTIVE)) {
        return;
    }

    remove_collision_data_object_removeCollisionData(object);

    if (check_battle_over().result != 0) {
        return;
    }
    if (object_read_flags(object) & OBJECT_FLAG_SKIP_TICK) {
        return;
    }

    /* ongoing statuses */
    effect_arg = update_barrier_status(object, effect_arg);
    PoisonPanelResult poison = update_poison_panel(object);
    if (poison.set_r2) {
        effect_arg = poison.r2_value;
    }
    ice_panel_freeze_tick(object);
    battle_tickAiSelfDrain(object);

    /* reactions to this frame's impact */
    handle_battle_object_impact(object);
    hive_block(object);
    increment_alliance_stat_on_collision_hit(object, alliance_stat_value);
    battle_buffTwoStatsPlus2OnEventF6(object);
    apply_chip_alliance_effect(object);

    /* hit modifiers and the statuses they inflict */
    apply_hit_modifier_flags(object, collision);
    apply_flatten_hit_status(object);
    apply_status_effect_family1(object);
    clear_chip_selection_on_air_shoe(object);
    toggle_alliance_and_accumulate_collision(object);

    /* damage, timers and the hit effect */
    total_panel_damage(object);
    tick_counter_timer(object);
    battle_object_clear_pending_hit_if_collision_processed(object);
    clear_invis_flash_timer(object);
    /* carry and overflow are clear after the damage total */
    spawn_hit_effect(object, effect_arg, false, false);
}

/* Entry point: processes the battle object in the object register; the removal
 * context and collision registers are restored afterwards. */
Next battleObject_handleCollisionAndStatusTick_801AB40(void) {
    u32 saved_context = R4;
    u32 saved_collision = R7;
    /* the collision removal helper takes the object's collision data from this register */
    R7 = (u32)(uintptr_t)G(BattleObject, R5)->CollisionDataPtr;
    handle_collision_and_status_tick(G(BattleObject, R5), R2, R6);
    R4 = saved_context;
    R7 = saved_collision;
    RETURN_TO_CALLER();
}

/* ── battleObject_processCollisionResultsForEnemy_801ABB8 ── */
/* Flag bits and modifier masks used by the collision handling below */
enum {
    BATTLE_FLAG_ACTIVE_battleObject_processCollisionResultsForEnemy_801ABB8 =
        0x1,                 /* battle flags: collisions are processed */
    OBJ_FLAG_LOCKED = 0x100, /* object flag: collision results are skipped */
    OBJ_FLAG_HIT_SEEN_battleObject_processCollisionResultsForEnemy_801ABB8 =
        0x40,                        /* object flag: this hit was already recorded */
    OBJ_FLAG_BLOCK_MASK = 0x100040,  /* object flags that block a new pending hit */
    OBJ_FLAG2_PENDING_HIT = 0x10,    /* flag2 bit: a hit is pending */
    OBJ_FLAG2_HIT_CLEAR = 0x4,       /* flag2 bit cleared after a locking hit */
    HIT_MODIFIER_STATUS_MASK = 0x3C, /* hit modifier bits that change the object */
    HIT_MODIFIER_ALT_BIT = 0x40,     /* hit modifier bit that selects the locking path */
};

SpritePaletteInfo clear_final_palette(ObjectHeader *header);
u32 battle_get_flags(void);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
BattleOverResult check_battle_over(void);
BattlePauseQuery query_battle_paused(void);
u32 object_read_flags(BattleObject *object);
u32 update_barrier_status(BattleObject *obj, u32 barrier_arg);
PoisonPanelResult update_poison_panel(BattleObject *object);
void ice_panel_freeze_tick(BattleObject *object);
u32 die_on_collision_hit(BattleObject *obj, u32 front_column);
void aim_two_columns_ahead_on_special_panel(BattleObject *battle_object, u32 front_column);
void add_counter_from_collision(BattleObject *battle_obj);
void process_poison_tick(BattleObject *object);
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
void apply_flatten_hit_status(BattleObject *object);
void apply_status_effect(BattleObject *object);
void clear_chip_selection_on_air_shoe(BattleObject *obj);
void toggle_alliance_and_accumulate_collision(BattleObject *battle_object);
u32 total_panel_damage(BattleObject *object_ptr);
void tick_counter_timer(BattleObject *battle_object);
u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);
u32 clear_invis_flash_timer_or_keep(BattleObject *battle_object, u32 pool_value);
HitEffectOutcome spawn_hit_effect_outcome(BattleObject *target, u32 sound_param, u32 pool_value, bool carry,
                                          bool overflow);

/* Applies the status of a hit modifier that changes the object: a locking hit
 * records the hit and clears the pending flag, any other status sets the
 * pending hit unless the object is already blocked. */
static void apply_hit_modifier_status(BattleObject *obj, u8 hit_modifier) {
    if (hit_modifier & HIT_MODIFIER_ALT_BIT) {
        if ((object_read_flags(obj) & OBJ_FLAG_HIT_SEEN_battleObject_processCollisionResultsForEnemy_801ABB8) == 0) {
            object_setFlag2_update(OBJ_FLAG_LOCKED, obj);
            clear_object_flags2(OBJ_FLAG2_HIT_CLEAR, obj);
            obj->ContactState = 1;
        }
    } else if ((object_read_flags(obj) & OBJ_FLAG_BLOCK_MASK) == 0) {
        object_setFlag2_update(OBJ_FLAG2_PENDING_HIT, obj);
        obj->ContactState = 1;
    }
}

/* Per-frame collision handling for an enemy battle object: once the battle is
 * running and not paused, apply everything the last hit did to it (barrier,
 * panel effects, death, AI reactions, statuses, damage, hit effect).
 * Returns the last value looked up along the way, which depends on how far the
 * handling got. */
static u32 run_enemy_collision_pipeline(BattleObject *obj) {
    SpritePaletteInfo palette = clear_final_palette((ObjectHeader *)obj);
    u32 palette_address = (uintptr_t)obj + palette.shifted;
    CollisionData *collision_data = obj->CollisionDataPtr;

    if ((battle_get_flags() & BATTLE_FLAG_ACTIVE_battleObject_processCollisionResultsForEnemy_801ABB8) == 0) {
        return palette_address;
    }

    remove_collision_data_object_removeCollisionData(obj);

    BattleOverResult battle = check_battle_over();
    u32 battle_state_address = (uintptr_t)battle.battleState;
    if (battle.result) {
        return battle_state_address;
    }
    if (query_battle_paused().paused) {
        return battle_state_address;
    }
    if (object_read_flags(obj) & OBJ_FLAG_LOCKED) {
        return battle_state_address;
    }

    update_barrier_status(obj, 0);
    update_poison_panel(obj);
    ice_panel_freeze_tick(obj);
    u32 death_check_value = die_on_collision_hit(obj, 0);
    aim_two_columns_ahead_on_special_panel(obj, death_check_value);
    add_counter_from_collision(obj);
    process_poison_tick(obj);

    u8 hit_modifier = collision_data->HitModifierFinal;
    if (hit_modifier & HIT_MODIFIER_STATUS_MASK) {
        apply_hit_modifier_status(obj, hit_modifier);
    }

    apply_flatten_hit_status(obj);
    apply_status_effect(obj);
    clear_chip_selection_on_air_shoe(obj);
    toggle_alliance_and_accumulate_collision(obj);
    total_panel_damage(obj);
    tick_counter_timer(obj);
    u32 pending_hit_value = battle_object_clear_pending_hit_if_collision_processed(obj);
    u32 flash_timer_value = clear_invis_flash_timer_or_keep(obj, pending_hit_value);
    HitEffectOutcome effect = spawn_hit_effect_outcome(obj, death_check_value, flash_timer_value, false, false);
    return effect.pool_value;
}

/* Runs the enemy collision handling and hands the object back. */
BattleObject *process_enemy_collision_results(BattleObject *obj, u32 removal_context, u32 ai_data_address) {
    run_enemy_collision_pipeline(obj);
    return obj;
}

/* battleObject_processCollisionResultsForEnemy_801ABB8(object = battle object);
 * the caller's other saved values are put back after the call. */
Next battleObject_processCollisionResultsForEnemy_801ABB8(void) {
    u32 ai_data = R4, object = R5;
    u32 damage = R6, collision = R7;
    u32 lookup_value = run_enemy_collision_pipeline(G(BattleObject, R5));
    R3 = lookup_value;
    R4 = ai_data, R5 = object;
    R6 = damage, R7 = collision;
    RETURN_TO_CALLER();
}

/* ── battleObject_processCollisionResultsForPlayer_801AC6C ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
u32 battle_get_flags(void);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 object_read_flags(BattleObject *object);
u32 update_barrier_status(BattleObject *obj, u32 r2);
PoisonPanelResult update_poison_panel(BattleObject *object);
void ice_panel_freeze_tick(BattleObject *object);
void battle_tickAiSelfDrain(BattleObject *battleObject);
void handle_battle_object_impact(BattleObject *battle_object);
void hive_block(BattleObject *object);
AllianceStatHitResult increment_alliance_stat_on_collision_hit(BattleObject *battleObject, u32 entryR6);
void battle_buffTwoStatsPlus2OnEventF6(BattleObject *battleObject);
void apply_status_effect_on_turn_end(BattleObject *obj);
void apply_hit_modifiers(BattleObject *object, CollisionData *collision);
void apply_flatten_hit_status(BattleObject *object);
void handle_panel_damage(BattleObject *obj);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void apply_status_effect(BattleObject *object);
void clear_chip_selection_on_air_shoe(BattleObject *obj);
void apply_counter_heal(BattleObject *self);
u32 total_panel_damage(BattleObject *object_ptr);
void tick_counter_timer(BattleObject *battle_object);
void run_object_ai(BattleObject *object);
u32 check_anger_trigger(BattleObject *battle_object, u32 r2_in);
u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object);
u32 clear_invis_flash_timer(BattleObject *battle_object);
HitEffectResult spawn_hit_effect(BattleObject *object, u32 soundArg, bool carry, bool overflow);

/* Navi stats that exempt the navi from the pending status effect. */
enum {
    STATUS_GUARD_FIRST_STAT = 0x29,
    STATUS_GUARD_FIRST_VALUE = 7,
    STATUS_GUARD_SECOND_STAT = 0x2C,
    STATUS_GUARD_SECOND_VALUE_A = 7,
    STATUS_GUARD_SECOND_VALUE_B = 0x13,
    STATUS_GUARD_THIRD_STAT = 0x52,
    IGNORE_COLLISION_FLAG_SHIFT = 8
};

/* True unless one of the side's navi stats blocks the status effect. */
static bool is_status_vulnerable(BattleObject *obj) {
    u32 value = get_alliance_navi_stats_byte(obj, STATUS_GUARD_FIRST_STAT);
    if (value == STATUS_GUARD_FIRST_VALUE) {
        return false;
    }

    value = get_alliance_navi_stats_byte(obj, STATUS_GUARD_SECOND_STAT);
    if (value == STATUS_GUARD_SECOND_VALUE_A || value == STATUS_GUARD_SECOND_VALUE_B) {
        return false;
    }

    return get_alliance_navi_stats_byte(obj, STATUS_GUARD_THIRD_STAT) == 0;
}

/* battleObject_processCollisionResultsForPlayer_801AC6C: per-frame collision resolution for the active battle object.
 *
 * Runs the full hit-response pipeline: clears the sprite palette, gates on battle
 * flags / battle-over / object-ignore-collision flag, then applies impact handlers,
 * stat buffs, panel damage, a status-effect guard, final damage, AI tick, and
 * hit-effect spawn.
 */
void process_player_collision(BattleObject *obj, u32 hit_sound_arg, u32 alliance_stat_carry) {
    /* Refresh the sprite's palette cache. */
    clear_final_palette((ObjectHeader *)obj);

    CollisionData *collision = obj->CollisionDataPtr;

    /* Gate 1: bit 0 of the global battle flags must be set. */
    if (!(battle_get_flags() & 1)) {
        return;
    }

    remove_collision_data_object_removeCollisionData(obj);

    /* Gate 2: bail if the battle just ended. */
    if (check_battle_over().result != 0) {
        return;
    }

    /* Gate 3: skip if the object's ignore-collision flag is set. */
    if (object_read_flags(obj) & (1 << IGNORE_COLLISION_FLAG_SHIFT)) {
        return;
    }

    /* --- Impact / buff / stat pipeline --- */
    hit_sound_arg = update_barrier_status(obj, hit_sound_arg);

    PoisonPanelResult poison = update_poison_panel(obj);
    if (poison.set_r2) {
        hit_sound_arg = poison.r2_value;
    }

    ice_panel_freeze_tick(obj);
    battle_tickAiSelfDrain(obj);
    handle_battle_object_impact(obj);
    hive_block(obj);

    /* Alliance-stat increment and +2 buff on event F6. */
    increment_alliance_stat_on_collision_hit(obj, alliance_stat_carry);
    battle_buffTwoStatsPlus2OnEventF6(obj);

    apply_status_effect_on_turn_end(obj);
    apply_hit_modifiers(obj, collision);
    apply_flatten_hit_status(obj);
    handle_panel_damage(obj);

    if (is_status_vulnerable(obj)) {
        apply_status_effect(obj);
    }

    /* --- Final damage / AI / hit-effect tail --- */
    clear_chip_selection_on_air_shoe(obj);
    apply_counter_heal(obj);
    total_panel_damage(obj);
    tick_counter_timer(obj);
    run_object_ai(obj);
    hit_sound_arg = check_anger_trigger(obj, hit_sound_arg);
    battle_object_clear_pending_hit_if_collision_processed(obj);
    clear_invis_flash_timer(obj);

    /* Spawn the hit-effect sprite. */
    spawn_hit_effect(obj, hit_sound_arg, false, false);
}

Next battleObject_processCollisionResultsForPlayer_801AC6C(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    /* The collision-data removal routine takes the object's collision data in r7. */
    R7 = (u32)(uintptr_t)G(BattleObject, R5)->CollisionDataPtr;
    process_player_collision(G(BattleObject, R5), R2, R6);
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_finishCollisionHitReaction_801AD12 ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
u32 battle_get_flags(void);
CollisionRemoval take_collision_off_panels(CollisionData *collision, u32 entry_table_value);
BattleOverResult check_battle_over(void);
u32 object_read_flags(BattleObject *object_addr);
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
FinalDamageResult calc_final_damage(BattleObject *battleObject);
HitEffectOutcome spawn_hit_effect_outcome(BattleObject *target, u32 sound_param, u32 pool_value, bool carry,
                                          bool overflow);

/* Battle flag that must be set for a hit to be finished off. */
#define BATTLE_FLAG_FINISH_HITS 0x1
/* Object flags (object_getFlag / object_setFlag2). */
#define HIT_REACTION_BLOCKED_FLAG 0x100
#define HIT_REACTION_ARMOR_FLAG   0x40
#define HIT_REACTION_SET_FLAG2    0x100
#define HIT_REACTION_CLEAR_FLAG2  0x4
/* Hit modifier bit that triggers the flag changes. */
#define HIT_MODIFIER_REACT 0x40

/* Finish a battle object's reaction to a collision hit: clear its hit palette,
 * remove its collision data, apply the final damage and spawn the hit effect.
 * *hit_sound_param is the hit effect's sound parameter if the reaction gets that far; else what taking the
 * collision off the panels left there. */
void finish_hit_reaction(u32 *hit_sound_param, BattleObject *object) {
    clear_final_palette((ObjectHeader *)object);

    CollisionData *collision = object->CollisionDataPtr;
    if (!(battle_get_flags() & BATTLE_FLAG_FINISH_HITS)) {
        return;
    }

    *hit_sound_param = take_collision_off_panels(collision, 0).mask;
    if (check_battle_over().result != 0) {
        return;
    }
    if (object_read_flags(object) & HIT_REACTION_BLOCKED_FLAG) {
        return;
    }

    u8 hit_modifier = collision->HitModifierFinal;
    if (!(object_read_flags(object) & HIT_REACTION_ARMOR_FLAG) && (hit_modifier & HIT_MODIFIER_REACT)) {
        object_setFlag2_update(HIT_REACTION_SET_FLAG2, object);
        clear_object_flags2(HIT_REACTION_CLEAR_FLAG2, object);
        object->ContactState = 1;
    }

    FinalDamageResult damage = calc_final_damage(object);
    /* the address of the damage total lies in RAM: computing it neither carries nor overflows */
    HitEffectOutcome effect =
        spawn_hit_effect_outcome(object, damage.lastValue, (uintptr_t)damage.statsAddr, false, false);
    *hit_sound_param = effect.sound_param;
}

void finish_collision_hit_reaction(u32 update_param, BattleObject *object) {
    (void)update_param;
    u32 hit_sound_param = 0;
    finish_hit_reaction(&hit_sound_param, object);
}

/* object_finishCollisionHitReaction_801AD12(r5 = battle object) */
Next object_finishCollisionHitReaction_801AD12(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* the original keeps all three */
    finish_hit_reaction(&R2, G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_resolveCollisionHit ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
u32 battle_get_flags(void);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 object_read_flags(BattleObject *object_addr);
FinalDamageResult calc_final_damage(BattleObject *battleObject);
HitEffectResult spawn_hit_effect(BattleObject *object, u32 soundArg, bool carry, bool overflow);

enum { BATTLE_FLAG_RESOLVE_HITS = 0x1, OBJECT_FLAG_NO_HIT_EFFECT = 0x100, COLLISION_DAMAGE_TOTAL_OFFSET = 0x80 };

/* Clear the sprite's final palette and remove the queued collision data
 * when hit resolution is enabled. Apply panel adjustments before the hit effect. */
void resolve_collision_hit_object_resolveCollisionHit(BattleObject *object, u32 *collision_context,
                                                      u32 *last_hit_value) {
    clear_final_palette((ObjectHeader *)object);

    /* The collision removal handler uses the object's current collision data. */
    CollisionData *collision_data = object->CollisionDataPtr;
    *collision_context = (uintptr_t)collision_data;

    if (!(battle_get_flags() & BATTLE_FLAG_RESOLVE_HITS)) {
        return;
    }

    remove_collision_data_object_removeCollisionData(object);

    if (check_battle_over().result != 0) {
        return;
    }
    if (object_read_flags(object) & OBJECT_FLAG_NO_HIT_EFFECT) {
        return;
    }

    FinalDamageResult damage = calc_final_damage(object);
    u32 total_address = damage.statsBase + COLLISION_DAMAGE_TOTAL_OFFSET;
    bool carry = total_address < damage.statsBase;
    bool overflow =
        ((~(damage.statsBase ^ COLLISION_DAMAGE_TOTAL_OFFSET) & (damage.statsBase ^ total_address)) >> 31) != 0;

    *last_hit_value = damage.lastValue;
    spawn_hit_effect(object, damage.lastValue, carry, overflow);
}

Next object_resolveCollisionHit(void) {
    u32 saved_context = R4;
    u32 saved_collision_data = R7;
    u32 saved_effect_context = R6;
    resolve_collision_hit_object_resolveCollisionHit(G(BattleObject, R5), &R7, &R2);
    R4 = saved_context;
    R7 = saved_collision_data;
    R6 = saved_effect_context;
    RETURN_TO_CALLER();
}

/* ── object_applyCollisionHit_801AD9E ── */
enum {
    OBJ_FLAG_HIT_LOCK = 0x100, /* object is locked into a hit */
    OBJ_FLAG_HIT_SEEN = 0x40,
    OBJ_FLAG2_CLEARED_ON_CONTACT = 0x4,
    HIT_MODIFIER_CONTACT = 0x40
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
/* generated wrapper: sprite_clearFinalPalette calls its typed function clear_final_palette directly (C values, no guest registers) */
static inline void call_sprite_clearFinalPalette_object_applyCollisionHit_801AD9E(ObjectHeader *header) {
    clear_final_palette(header);
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_object_applyCollisionHit_801AD9E(void) {
    return battle_get_flags();
}

CollisionRemoval take_collision_off_panels(CollisionData *collision, u32 entry_table_value);

BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_object_applyCollisionHit_801AD9E(void) {
    return check_battle_over().result;
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_applyCollisionHit_801AD9E(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);

void clear_collision_data_extra(BattleObject *battleObject);
/* generated wrapper: battle_clearCollisionDataExtra calls its typed function clear_collision_data_extra directly (C values, no guest registers) */
static inline void call_battle_clearCollisionDataExtra(BattleObject *battleObject) {
    clear_collision_data_extra(battleObject);
}

FinalDamageResult calc_final_damage(BattleObject *battleObject);

HitEffectOutcome spawn_hit_effect_outcome(BattleObject *target, u32 sound_param, u32 pool_value, bool carry,
                                          bool overflow);

/* Apply a collision hit to a battle object.
 * Does nothing further unless the battle flags have bit 0 set, the battle is not over,
 * and the object is not locked into a hit. If the hit modifier has the contact bit and the
 * object hasn't seen a hit yet, it is put into the "contact" state. Then the final damage
 * is calculated and the hit effect is spawned.
 * *hitSound is the hit effect's sound parameter if the hit was applied; else what taking the collision off the
 * panels left there. */
static void apply_collision_hit(BattleObject *obj, u32 *hitSound) {
    CollisionData *collisionData;
    u32 hitModifier;

    call_sprite_clearFinalPalette_object_applyCollisionHit_801AD9E((ObjectHeader *)obj);
    collisionData = obj->CollisionDataPtr;

    if ((call_battle_getFlags_object_applyCollisionHit_801AD9E() & 1) == 0) {
        return;
    }

    *hitSound = take_collision_off_panels(collisionData, 0).mask;

    if (call_battle_isBattleOver_object_applyCollisionHit_801AD9E() != 0) {
        return;
    }

    if (call_object_getFlag_object_applyCollisionHit_801AD9E(obj) & OBJ_FLAG_HIT_LOCK) {
        return;
    }

    hitModifier = collisionData->HitModifierFinal;

    if (!(call_object_getFlag_object_applyCollisionHit_801AD9E(obj) & OBJ_FLAG_HIT_SEEN) &&
        (hitModifier & HIT_MODIFIER_CONTACT)) {
        object_setFlag2_update(OBJ_FLAG_HIT_LOCK, obj);
        clear_object_flags2(OBJ_FLAG2_CLEARED_ON_CONTACT, obj);
        call_battle_clearCollisionDataExtra(obj);
        obj->ContactState = 1;
    }

    {
        FinalDamageResult damage = calc_final_damage(obj);
        /* adding the damage total's offset to a RAM address neither carries nor overflows */
        HitEffectOutcome effect =
            spawn_hit_effect_outcome(obj, damage.lastValue, (uintptr_t)damage.statsAddr, false, false);
        *hitSound = effect.sound_param;
    }
}

void object_applyCollisionHit(u32 hitParam, BattleObject *obj) {
    u32 hitSound = 0;

    (void)hitParam;
    apply_collision_hit(obj, &hitSound);
}

/* object_applyCollisionHit_801AD9E(r5 = object); r2 receives the hit sound parameter when the hit is applied;
 * r4, r6 and r7 end as they were on entry */
Next object_applyCollisionHit_801AD9E(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    apply_collision_hit(G(BattleObject, R5), &R2);
    R4 = savedR4;
    R6 = savedR6;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r7 = R7, lr = LR, c = cpu.c;
    /* 0801ADFA: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0801ADFC: bl sprite_clearFinalPalette */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE00 | 1u;
        CALL_LEAF(sprite_clearFinalPalette, 0x801AE00);
        SYNC_CHECK(0x801AE00, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        RET_ASSERT(0x801AE00);
    }
    /* 0801AE00: ldr r7, [r5,#oBattleObject_CollisionDataPtr] */
    r7 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 0801AE02: bl battle_getFlags */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE06 | 1u;
        CALL_LEAF(battle_getFlags, 0x801AE06);
        SYNC_CHECK(0x801AE06, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801AE06);
    }
    /* 0801AE06: mov r1, #1 */
    r1 = 1;
    /* 0801AE08: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0801AE54;
    }
    /* 0801AE0A: beq locret_801AE54 */
    /* 0801AE0C: bl object_removeCollisionData */
    {
        R7 = r7;
        SYNC_SNAP(R4, R5) LR = (u32)0x801AE10 | 1u;
        CALL_LEAF(object_removeCollisionData, 0x801AE10);
        SYNC_CHECK(0x801AE10, R4, R5);
        lr = LR;
        c = cpu.c;
        RET_ASSERT(0x801AE10);
    }
    /* 0801AE10: bl battle_isBattleOver */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE14 | 1u;
        CALL_LEAF(battle_isBattleOver, 0x801AE14);
        SYNC_CHECK(0x801AE14, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801AE14);
    }
    /* 0801AE14: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0801AE54;
    }
    /* 0801AE16: bne locret_801AE54 */
    /* 0801AE18: bl object_getFlag // () -> int */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE1C | 1u;
        CALL_LEAF(object_getFlag, 0x801AE1C);
        SYNC_CHECK(0x801AE1C, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801AE1C);
    }
    /* 0801AE1C: mov r1, #1 */
    r1 = 1;
    /* 0801AE1E: lsl r1, r1, #8 */
    {
        u32 t = (r1 << 8);
        c = ((r1 >> 24) & 1);
        r1 = t;
    }
    /* 0801AE20: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_0801AE54;
    }
    /* 0801AE22: bne locret_801AE54 */
    /* 0801AE24: bl battle_orHitBitsOnSingleFlagGroup_801AE56 */
    {
        cpu.c = c;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE28 | 1u;
        CALL_LEAF(battle_orHitBitsOnSingleFlagGroup_801AE56, 0x801AE28);
        SYNC_CHECK(0x801AE28, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        RET_ASSERT(0x801AE28);
    }
    /* 0801AE28: ldrb r4, [r7,#oCollisionData_HitModifierFinal] */
    r4 = LD8(r7 + oCollisionData_HitModifierFinal);
    /* 0801AE2A: bl object_getFlag // () -> int */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE2E | 1u;
        CALL_LEAF(object_getFlag, 0x801AE2E);
        SYNC_CHECK(0x801AE2E, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801AE2E);
    }
    /* 0801AE2E: mov r1, #0x40 */
    r1 = 0x40;
    /* 0801AE30: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_0801AE4C;
    }
    /* 0801AE32: bne loc_801AE4C */
    /* 0801AE34: mov r1, #0x40 */
    r1 = 0x40;
    /* 0801AE36: tst r4, r1 */
    if ((r4 & r1) == 0) {
        goto L_0801AE4C;
    }
    /* 0801AE38: beq loc_801AE4C */
    /* 0801AE3A: mov r0, #1 */
    r0 = 1;
    /* 0801AE3C: lsl r0, r0, #8 */
    {
        u32 t = (r0 << 8);
        c = ((r0 >> 24) & 1);
        r0 = t;
    }
    /* 0801AE3E: bl object_setFlag2 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE42 | 1u;
        CALL_LEAF(object_setFlag2, 0x801AE42);
        SYNC_CHECK(0x801AE42, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x801AE42);
    }
    /* 0801AE42: mov r0, #4 */
    r0 = 4;
    /* 0801AE44: bl object_clearFlag2 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE48 | 1u;
        CALL_LEAF(object_clearFlag2, 0x801AE48);
        SYNC_CHECK(0x801AE48, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x801AE48);
    }
    /* 0801AE48: mov r0, #1 */
    r0 = 1;
    /* 0801AE4A: strb r0, [r5,#oBattleObject_ContactState] */
    ST8(r5 + oBattleObject_ContactState, r0);
L_0801AE4C:;
    /* 0801AE4C: bl object_calculateFinalDamage2 */
    {
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x801AE50 | 1u;
        CALL_LEAF(object_calculateFinalDamage2, 0x801AE50);
        SYNC_CHECK(0x801AE50, R5, R7);
        lr = LR;
        c = cpu.c;
        RET_ASSERT(0x801AE50);
    }
    /* 0801AE50: bl object_spawnHiteffect */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801AE54 | 1u;
        CALL_LEAF(object_spawnHiteffect, 0x801AE54);
        SYNC_CHECK(0x801AE54, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        RET_ASSERT(0x801AE54);
    }
L_0801AE54:;
    /* 0801AE54: pop {r4,r7,pc} */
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

/* ── battle_orHitBitsOnSingleFlagGroup_801AE56 ── */
/*
 * battle_orHitBitsOnSingleFlagGroup_801AE56: Proposed name: battleObject_markCollisionHitSlot_801AE56. Looks up a hit-related slot from the
 * collision flags and sets marker bits on the object and its collision data.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801AE56-0801AEB0 THUMB, bn6f asm00_2.s:25896). Contract: inputs r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801AE56_typed) */
static Next L_battle_orHitBitsOnSingleFlagGroup_801AE56(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0801AE56: ldr r0, [r7,#oCollisionData_FlagsFromCollision] */
    r0 = LD32(r7 + oCollisionData_FlagsFromCollision);
    /* 0801AE58: ldr r1, off_801AF3C // =0x1000 */
    r1 = 0x1000;
    /* 0801AE5A: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_0801AE90;
    }
    /* 0801AE5C: bne locret_801AE90 */
    /* 0801AE5E: ldrb r0, [r7,#oCollisionData_HitModifierFinal] */
    r0 = LD8(r7 + oCollisionData_HitModifierFinal);
    /* 0801AE60: mov r1, #0x40 */
    r1 = 0x40;
    /* 0801AE62: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_0801AE90;
    }
    /* 0801AE64: bne locret_801AE90 */
    /* 0801AE66: mov r1, #0 */
    r1 = 0;
    /* 0801AE68: ldr r0, [r7,#oCollisionData_FlagsFromCollision] */
    r0 = LD32(r7 + oCollisionData_FlagsFromCollision);
    /* 0801AE6A: ldr r3, dword_801AE98 // =0xa2000000 */
    r3 = 0xA2000000;
    /* 0801AE6C: tst r3, r0 */
    if ((r3 & r0) == 0) {
        goto L_0801AE72;
    }
    /* 0801AE6E: beq loc_801AE72 */
    /* 0801AE70: add r1, #1 */
    r1 = r1 + 1;
L_0801AE72:;
    /* 0801AE72: ldr r3, dword_801AE9C // =0x51000000 */
    r3 = 0x51000000;
    /* 0801AE74: tst r3, r0 */
    if ((r3 & r0) == 0) {
        goto L_0801AE7A;
    }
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
    if (COND_EQ) {
        goto L_0801AE90;
    }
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
    run(L_battle_orHitBitsOnSingleFlagGroup_801AE56);
    LR = return_address;
}

/*
 * battle_orHitBitsOnSingleFlagGroup_801AE56(r7 = a7) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_orHitBitsOnSingleFlagGroup_801AE56(void) {
    sub_801AE56_typed(R7);
    return DONE;
}

/* ── battleObject_applyHitModifierFlags_801AEB0 ── */
u32 object_read_flags(BattleObject *object);
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);

/* ------------------------------------------------------------------ */
/* Object status flags set and cleared by a hit.                       */
#define OBJ_FLAG2_SECOND_EFFECT 0x000002u
#define OBJ_FLAG2_FLINCH        0x000004u /* hit-stun flag */
#define OBJ_FLAG2_WEAK_REACTION 0x000010u
#define OBJ_FLAG2_ALT_REACTION  0x000100u

/* Target states that ignore parts of a hit. */
#define OBJ_FLAGS_SUPERARMOR_OR_ANGER 0x220000u
#define OBJ_FLAGS_BLOCK_WEAK_REACTION 0x100040u

/* Bits of CollisionData.HitModifierFinal: what each set bit does to the hit object. */
#define HITMOD_FLINCH        0x01u /* object flinches unless it has superarmor/anger */
#define HITMOD_SECOND_EFFECT 0x02u /* sets the second-effect status flag */
#define HITMOD_REACTION      0x3Cu /* any of these bits starts a status reaction */
#define HITMOD_ALT_REACTION  0x40u /* picks the alternate reaction instead of the weak one */

/* Apply a collision's final hit modifier to the object that was hit.
 *
 * Each set bit of the hit modifier puts the target into the matching state via
 * its status flags; the "reaction" bits additionally mark the object's
 * ContactState so the rest of the battle code knows the reaction fired.
 */
void apply_hit_modifiers(BattleObject *object, CollisionData *collision) {
    u32 hitModifier = collision->HitModifierFinal;
    u32 flags = object_read_flags(object);

    /* Flinching is ignored while the target has superarmor or anger. */
    if (!(flags & OBJ_FLAGS_SUPERARMOR_OR_ANGER) && (hitModifier & HITMOD_FLINCH)) {
        object_setFlag2_update(OBJ_FLAG2_FLINCH, object);
    }

    if (hitModifier & HITMOD_SECOND_EFFECT) {
        object_setFlag2_update(OBJ_FLAG2_SECOND_EFFECT, object);
    }

    /* No reaction bits set: nothing further to do. */
    if (!(hitModifier & HITMOD_REACTION)) {
        return;
    }

    if (hitModifier & HITMOD_ALT_REACTION) {
        /* Alternate reaction: set its flag and drop the flinch flag again. */
        object_setFlag2_update(OBJ_FLAG2_ALT_REACTION, object);
        clear_object_flags2(OBJ_FLAG2_FLINCH, object);
        object->ContactState = 1;
        object->ContactState = 1; /* the game stores this twice */
    } else if (!(object_read_flags(object) & OBJ_FLAGS_BLOCK_WEAK_REACTION)) {
        /* Weak reaction, skipped if the target is already in a blocking state. */
        object_setFlag2_update(OBJ_FLAG2_WEAK_REACTION, object);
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
static inline void call_object_setFlag2_battle_applyHitModifierFlags(u32 flagsToSet, BattleObject *battleObject) {
    object_setFlag2_update(flagsToSet, battleObject);
}

/* Hit modifier bits (collision data) and the object flags they lead to */
#define HIT_MODIFIER_BIT_0       0x1
#define HIT_MODIFIER_BIT_1       0x2
#define OBJECT_FLAGS_BLOCK_BIT_0 0x220000 /* object flags that suppress modifier bit 0 */
#define OBJECT_FLAG2_FROM_BIT_0  0x4
#define OBJECT_FLAG2_FROM_BIT_1  0x2

/* Turn the final hit modifiers of the last collision into secondary flags on the battle object. */
void apply_hit_modifier_flags(BattleObject *object, CollisionData *collision) {
    u8 modifiers = collision->HitModifierFinal;
    u32 object_flags_battle_applyHitModifierFlags = call_object_getFlag_battle_applyHitModifierFlags(object);

    /* bit 0 only applies if the object has none of the blocking flags */
    if (!(object_flags_battle_applyHitModifierFlags & OBJECT_FLAGS_BLOCK_BIT_0) && (modifiers & HIT_MODIFIER_BIT_0)) {
        call_object_setFlag2_battle_applyHitModifierFlags(OBJECT_FLAG2_FROM_BIT_0, object);
    }

    if (modifiers & HIT_MODIFIER_BIT_1) {
        call_object_setFlag2_battle_applyHitModifierFlags(OBJECT_FLAG2_FROM_BIT_1, object);
    }
}

/* battle_applyHitModifierFlags(r5 = battle object, r7 = collision data) */
Next battle_applyHitModifierFlags(void) {
    apply_hit_modifier_flags(G(BattleObject, R5), G(CollisionData, R7));
    RETURN_TO_CALLER();
}
