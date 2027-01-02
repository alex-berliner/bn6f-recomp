/*
 * battle/collision_damage.c
 * The collision pass in internal RAM: hit tests between battle objects, element weaknesses and damage sums.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_processCollisionHit ── */
void convert_panel_on_collision(CollisionData *collision, CollisionData *object);
u32 primary_element_weakness(u32 row_element, u32 column_element);
u32 secondary_element_weakness_multiplier(u32 element, u32 mask, CollisionData *collision_data);
u32 end_hit_state_and_clear_parent(CollisionData *obj, CollisionData *other);
u32 elecOnBubbleMultiplier(CollisionData *objData, CollisionData *attackData);
HeatOnGrassDamage heat_on_grass_self_damage(CollisionData *collision, CollisionData *attack);
u32 battle_time_stop_flag(void);

enum {
    /* Object state flags that limit what can touch an object during time stop or evasion */
    STATE_ACTS_IN_TIME_STOP = 0x1000000,
    STATE_EVADE_A = 0x202,
    STATE_EVADE_B = 0x4,
    STATE_EVADE_C = 0x800000,
    STATE_EVADE_D = 0x20,
    STATE_GUARDING = 0x1,
    STATE_ALREADY_HIT = 0x8,

    /* Collision type flags that get through those states */
    TYPE_HITS_IN_TIME_STOP = 0x10000,
    TYPE_HITS_EVADE_A = 0x4,
    TYPE_HITS_EVADE_B = 0x1008,
    TYPE_HITS_EVADE_C = 0xC003000,  /* accepted when the target is evading */
    TYPE_HITS_OWN_EVADE_C = 0x3000, /* accepted when the hit object is evading */
    TYPE_HITS_EVADE_D = 0x80,

    /* Guard breaking */
    TYPE_STRONG_ATTACK = 0x4000,
    TYPE_BREAKS_GUARD = 0x2,
    TYPE_STRONG_BREAKS_GUARD = 0x1002,

    /* Recording a guarded hit */
    TYPE_NOT_KEPT_ON_GUARD = 0x10,
    TYPES_WITHOUT_FLIP_MARK = 0xC005000,
    COLLISION_FLIP_MARKED = 0x20000,
    SHIFT_LIMIT = 32, /* a shift this large leaves no bit */

    /* These two types never hit each other */
    TYPE_EXCLUSIVE_FIRST = 0x100000,
    TYPE_EXCLUSIVE_SECOND = 0x8000,

    TYPE_COUNTS_HEAL_HIT = 0x100,

    /* Packed stamina damage / counter disable byte */
    STAMINA_DAMAGE_MASK = 0x7F,
    STAMINA_COUNTER_DISABLED = 0x80,
    COLLISION_COUNTER_HIT = 0x40,
    MOOD_COUNTER_HIT = 0x8000,

    /* Value left behind after a fully applied hit */
    FULL_HIT_LEFTOVER = oCollisionData_ExtraElementDamageAccumulator
};

/* State flag that no attack gets through */
#define STATE_UNHITTABLE A__text

/* Collision data, layout as this function uses it: the bug inflicted by the last hit. */
typedef struct {
    u8 pad_00[0xA4];
    u16 InflictedBug;
} CollisionBugRecord;

/* Records a hit stopped by the guard. Always ends the hit.
 * Returns the collision flags it added, which the original leaves behind. */
static u32 mark_hit_result(CollisionData *self, CollisionData *other, u32 other_type) {
    u32 flags = other_type & ~TYPE_NOT_KEPT_ON_GUARD;

    other->FlagsFromCollision |= 1;

    if (!(flags & TYPES_WITHOUT_FLIP_MARK)) {
        /* Set this hit's bit in the hit-flip mask, indexed by the other's flip value */
        u32 shift = other->Flip;
        u32 bit = (shift < SHIFT_LIMIT) ? (1u << shift) : 0;
        self->HitFlipMask |= bit;
        flags |= COLLISION_FLIP_MARKED;
    }

    self->FlagsFromCollision |= flags;
    return flags;
}

/* Applies one collision hit from `other` to `self`.
 * Returns the leftover value that callers read. */
u32 process_collision_hit_battle_processCollisionHit(CollisionData *self, CollisionData *other) {
    u32 self_state = self->ObjectFlags1;
    u32 self_type = self->SelfCollisionTypeFlags;
    u32 other_state, other_type, exit_flags, mult;

    /* During time stop, a hit is ignored unless one of the two objects may act in it */
    if (battle_time_stop_flag() != 0 && !(self_state & STATE_ACTS_IN_TIME_STOP) &&
        !(other->SelfCollisionTypeFlags & TYPE_HITS_IN_TIME_STOP)) {
        return self_type;
    }

    /* Filters on the other object's state flags, checked against our type flags */
    other_state = other->ObjectFlags1;
    if ((other_state & STATE_EVADE_A) && !(self_type & TYPE_HITS_EVADE_A)) {
        return self_type;
    }
    if ((other_state & STATE_EVADE_B) && !(self_type & TYPE_HITS_EVADE_B)) {
        return self_type;
    }
    if ((other_state & STATE_EVADE_C) && !(self_type & TYPE_HITS_EVADE_C)) {
        return self_type;
    }
    if (other_state & STATE_UNHITTABLE) {
        return self_type;
    }
    if ((other_state & STATE_EVADE_D) && !(self_type & TYPE_HITS_EVADE_D)) {
        return self_type;
    }

    /* Filters on our state flags, checked against the other object's type flags.
     * A failed check returns the other's type flags; passing checks keep exit_flags. */
    other_type = other->SelfCollisionTypeFlags;
    exit_flags = self_type;

    if (self_state & STATE_EVADE_A) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_EVADE_A)) {
            return exit_flags;
        }
    }
    if (self_state & STATE_EVADE_B) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_EVADE_B)) {
            return exit_flags;
        }
    }
    if (self_state & STATE_EVADE_C) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_OWN_EVADE_C)) {
            return exit_flags;
        }
    }
    if (self_state & STATE_UNHITTABLE) {
        return exit_flags;
    }
    if (self_state & STATE_EVADE_D) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_EVADE_D)) {
            return exit_flags;
        }
    }

    /* Guarding: record the guarded hit unless the attack breaks the guard */
    if (self_state & STATE_GUARDING) {
        u32 breaking_types = (other_type & TYPE_STRONG_ATTACK) ? TYPE_STRONG_BREAKS_GUARD : TYPE_BREAKS_GUARD;
        if (!(other_type & breaking_types)) {
            return mark_hit_result(self, other, other_type);
        }
    }

    /* Type pairs that never hit each other */
    if (self_type & TYPE_EXCLUSIVE_FIRST) {
        exit_flags = other_type;
        if (other_type & TYPE_EXCLUSIVE_SECOND) {
            return exit_flags;
        }
    }
    exit_flags = self_type;
    if (self_type & TYPE_EXCLUSIVE_SECOND) {
        exit_flags = other_type;
        if (other_type & TYPE_EXCLUSIVE_FIRST) {
            return exit_flags;
        }
    }

    /* Already flagged as hit: nothing more to do */
    if (self_state & STATE_ALREADY_HIT) {
        return exit_flags;
    }

    /* Accumulate the other's flags into ours */
    self->HitByMask |= other->CollisionIndexBit;
    self->FlagsFromCollision |= other_type;
    self->HitSecondaryElements |= other->SecondaryElement;

    if (other->StatusEffectBase != 0) {
        self->StatusEffectFinal = other->StatusEffectBase;
    }

    convert_panel_on_collision(self, other);

    /* Counter-timer and mood bookkeeping */
    {
        u32 stamina = other->StaminaDamageCounterDisabler;
        u32 stamina_damage = stamina & STAMINA_DAMAGE_MASK;
        u32 mood_damage = stamina_damage;

        if (self->CounterTimer != 0 && stamina_damage != 0 && !(stamina & STAMINA_COUNTER_DISABLED)) {
            self->FlagsFromCollision |= COLLISION_COUNTER_HIT;
        }

        if (!(stamina & STAMINA_COUNTER_DISABLED) && stamina_damage != 0) {
            if (self->CounterTimer != 0) {
                self->MoodHitAccumulator = MOOD_COUNTER_HIT;
                mood_damage = 0; /* a counter hit adds no ordinary mood damage */
            } else {
                self->MoodHitAccumulator += stamina_damage;
            }
        }

        self->MoodDamage += mood_damage;
    }

    if (other_type & TYPE_COUNTS_HEAL_HIT) {
        self->CounterHealHits++;
    }

    self->HitModifierFinal |= other->HitModifierBase;

    {
        u32 bug = other->BugToInflict;
        if (bug & 0xFF) {
            ((CollisionBugRecord *)self)->InflictedBug = bug;
        }
    }

    /* Damage multiplier from element weaknesses, the bubble and the hit-state reset */
    mult = 1;
    mult += primary_element_weakness(self->PrimaryElement, other->PrimaryElement);
    mult += secondary_element_weakness_multiplier(self->SecondaryElementWeakness, other->SecondaryElement, other);
    self->WeaknessBonus = mult - 1;

    mult += end_hit_state_and_clear_parent(self, other);
    mult += elecOnBubbleMultiplier(self, other);
    self->ExclamationIndicator = mult - 1;

    /* Panel damage: self damage times the multiplier, indexed by element */
    {
        u32 self_damage = other->SelfDamage;
        u32 element = other->PrimaryElement;

        /* only the low halfword of the electric accumulator is updated */
        if (element == ELEM_ELEC) {
            *(u16 *)&self->ElecElementDamageAccumulator += self_damage;
        }

        (&self->PanelDamage1)[element] += self_damage * mult;
    }

    self->PanelDamage1 += heat_on_grass_self_damage(self, other).damage;

    self->ExtraElementDamageAccumulator += other->ExtraElementDamage;

    return FULL_HIT_LEFTOVER;
}

/* battle_processCollisionHit: r0 = self collision data, r1 = other's collision data.
 * Returns r3 as the original leaves it. The original keeps r4 to r7 on every
 * return path, so they are put back after the calls. */
Next battle_processCollisionHit(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    u32 entry_r6 = R6, entry_r7 = R7;
    R3 = process_collision_hit_battle_processCollisionHit(G(CollisionData, R0), G(CollisionData, R1));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── getPrimaryElementWeaknessMultipler_3007432 ── */
#define ELEMENT_COUNT 5

/* Look up the primary element weakness multiplier in the 5x5 table
 * (rows and columns are primary elements; 1 marks a weakness, 0 otherwise).
 * The indices are not range-checked, so the table base must be the one the
 * original's literal pool holds. The headers declare no typed global for this
 * table, so its base is still formed from the guest address. */
u32 primary_element_weakness(u32 row_element, u32 column_element) {
    const u8 *table = byte_3007444;
    u32 index = row_element * ELEMENT_COUNT + column_element;
    return table[index];
}

/* getPrimaryElementWeaknessMultipler_3007432(r0 = row element, r1 = column element) -> r0 */
Next getPrimaryElementWeaknessMultipler_3007432(void) {
    R0 = primary_element_weakness(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_collisionElement2ConvertType7Panel_3007460 ── */
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);
SetPanelTypeResult set_panel_type__object_setPanelType(u32 x, u32 y, u32 type, u32 r7);

enum {
    FREEZING_HIT_ELEMENT = 2,             /* primary element: aqua */
    FREEZE_TARGET_TYPE_FLAGS = 0xC000000, /* collision types that stand to be frozen */
    FROZEN_FROM_PANEL_TYPE = 7,           /* panel type: ice */
    FROZEN_TO_PANEL_TYPE = 2,             /* panel type: normal */
    PANEL_FREEZE_STATUS_EFFECT = 0x50
};

/* When an aqua hit reaches an object standing on an ice panel, and nothing
 * blocks it, turn the panel back to normal and give the object the freeze
 * status effect. */
void convert_panel_on_collision(CollisionData *collision, CollisionData *object) {
    if (collision->PrimaryElement != FREEZING_HIT_ELEMENT) {
        return;
    }
    if ((object->SelfCollisionTypeFlags & FREEZE_TARGET_TYPE_FLAGS) == 0) {
        return;
    }
    if ((collision->SelfCollisionTypeFlags & FREEZE_TARGET_TYPE_FLAGS) != 0) {
        return;
    }
    if (object->InvulnerabilityTimer != 0) {
        return;
    }
    if (collision->FlagsFromCollision & 1) {
        return;
    }

    /* Look up the panel under the object. */
    PanelData *panel = lookup_panel_data(object->PanelX, object->PanelY).panelData;
    if (panel->Type != FROZEN_FROM_PANEL_TYPE) {
        return;
    }

    /* Change the panel, then mark the object. */
    set_panel_type__object_setPanelType(object->PanelX, object->PanelY, FROZEN_TO_PANEL_TYPE, (uintptr_t)object);
    object->StatusEffectFinal = PANEL_FREEZE_STATUS_EFFECT;
}

/* battle_collisionElement2ConvertType7Panel_3007460(r6 = collision, r7 = object) */
Next battle_collisionElement2ConvertType7Panel_3007460(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    convert_panel_on_collision(G(CollisionData, R6), G(CollisionData, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── applyElecOnBubbleMultipler_30074a2 ── */
/* applyElecOnBubbleMultipler_30074a2: 030074A2-030074BA THUMB, bn6f asm38.s:3798
 *
 * Returns 1 when the object's ObjectFlags1 has bit 31 set and its primary element
 * is Elec, otherwise 0. The original restores r4 from the stack on return, so this
 * port leaves r4 untouched. */

/* Bit 31 of ObjectFlags1: the target carries the flag that the Elec multiplier applies to. */
static const u32 ELEC_MULTIPLIER_TARGET_FLAG = 0x80000000u;

u32 elecOnBubbleMultiplier(CollisionData *objData, CollisionData *attackData) {
    if ((objData->ObjectFlags1 & ELEC_MULTIPLIER_TARGET_FLAG) == 0) {
        return 0;
    }
    if (attackData->PrimaryElement != ELEM_ELEC) {
        return 0;
    }
    return 1;
}

/* applyElecOnBubbleMultipler_30074a2(r6 = object data, r7 = attack data) -> r0 */
Next applyElecOnBubbleMultipler_30074a2(void) {
    R0 = elecOnBubbleMultiplier(G(CollisionData, R6), G(CollisionData, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_endHitStateAndClearParent ── */
/* Hit-state flag bits (values from the literal pool and tst masks). */
#define COLLISION_FLAG_HIT_STATE 0x10000u /* ObjectFlags1: hit state is active */
#define COLLISION_FLAG_COLLIDED  0x2u     /* FlagsFromCollision: collision landed this frame */
#define OTHER_OBJECT_STATE_HIT   0x10u

u32 clear_hit_flags(BattleObject *object);
/* generated wrapper: battleObject_clearHitFlags_801A29A calls its typed function clear_hit_flags directly (C values, no guest registers) */
static inline void call_clearHitFlags_801A29A(BattleObject *parent) {
    clear_hit_flags(parent);
}

/* End the hit state of collision object `obj` against `other`. If the hit state is active
 * and either the collision registered a hit or the other object is in its hit state,
 * clear the hit flags on the parent object. Returns 1 if the hit state was ended, else 0. */
u32 end_hit_state_and_clear_parent(CollisionData *obj, CollisionData *other) {
    if ((obj->ObjectFlags1 & COLLISION_FLAG_HIT_STATE) == 0) {
        return 0;
    }

    bool collided = (obj->FlagsFromCollision & COLLISION_FLAG_COLLIDED) != 0;
    /* Only look at the other object when the collision did not register a hit, as the original does. */
    if (!collided && other->SecondaryElement != OTHER_OBJECT_STATE_HIT) {
        return 0;
    }

    BattleObject *parent = obj->ParentObjectPtr;
    call_clearHitFlags_801A29A(parent);
    return 1;
}

/* battleObject_endHitStateAndClearParent: 030074BA-030074E2 THUMB
 * inputs: r6 (collision object), r7 (other object); outputs: r0 (1 if ended, else 0)
 * r4 and r5 are restored to their entry values, as the original's pop {r4,r5,pc} does. */
Next battleObject_endHitStateAndClearParent(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    R0 = end_hit_state_and_clear_parent(G(CollisionData, R6), G(CollisionData, R7));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── getSecondaryElementWeaknessMultipler_30074e2 ── */
/* Element bit that gives the secondary-element weakness special handling. */
#define SECONDARY_WEAKNESS_ELEMENT 0x80

/* Collision type flag that marks a self-collision object. */
#define SELF_COLLISION_TYPE_FLAG 0x2000

/* Secondary-element weakness multiplier. Returns 1 when the secondary-element
 * weakness applies, else 0.
 *   element | mask != 0 path: any shared element bit means the weakness applies.
 *   otherwise: only the secondary-weakness element counts, and only when the
 *   collision object has the self-collision type flag set. */
u32 secondary_element_weakness_multiplier(u32 element, u32 mask, CollisionData *collision_data) {
    if ((element & mask) != 0) {
        return 1;
    }

    if (element != SECONDARY_WEAKNESS_ELEMENT) {
        return 0;
    }

    u32 collision_type_flags = collision_data->SelfCollisionTypeFlags;
    return (collision_type_flags & SELF_COLLISION_TYPE_FLAG) != 0;
}

/* getSecondaryElementWeaknessMultipler_30074e2(r0 = element, r1 = mask, r7 = collision data) -> r0 */
Next getSecondaryElementWeaknessMultipler_30074e2(void) {
    R0 = secondary_element_weakness_multiplier(R0, R1, G(CollisionData, R7));
    RETURN_TO_CALLER();
}

/* ── _object_removeCollisionData ── */
u32 flip_direction(u32 a, u32 b);
PanelOnGrid panel_on_grid(u32 column, u32 row);
CollisionBitClear test_and_clear_collision_index_bit(u32 column, u32 row, CollisionData *collisionData);
PanelFlagsRefresh refresh_panel_flags(u32 panelX, u32 panelY, u32 previousMask);
u32 link_panel_collisions(u32 panel_x, u32 panel_y, CollisionData *collision, u32 paused_value);
void object_applyElementPanelRules(u32 x, u32 y, CollisionData *collision, u32 *outValue, u32 *outDetail,
                                   u32 *outTypeFlags, SetPanelTypeResult *outChange, u32 *old_type_out);

/* One entry of a region's panel offset list. */
typedef struct {
    s8 dx;
    s8 dy;
} RemovalPanelOffset;

enum {
    REMOVAL_REGION_WHOLE_FIELD = 0x80, /* region bit: every panel of the field instead of an offset list */
    REMOVAL_OFFSET_LIST_END = 0x7F,    /* dx value that ends a panel offset list */
    REMOVAL_LAST_COLUMN = 6,
    REMOVAL_LAST_ROW = 3
};

/* After the collision index bit was cleared on a panel: refresh the panel's flags, link the collisions on it and
 * apply the element rules. */
static void update_released_panel(u32 panel_x, u32 panel_y, CollisionData *collision, CollisionRemoval *removal) {
    PanelFlagsRefresh refresh = refresh_panel_flags(panel_x, panel_y, removal->mask);
    removal->table_value = link_panel_collisions(panel_x, panel_y, collision, refresh.lastFlagsOrIndex);

    removal->value = panel_x;
    removal->detail = panel_y;
    removal->mask = (uintptr_t)collision;
    SetPanelTypeResult change = {removal->table_value, 0};
    object_applyElementPanelRules(panel_x, panel_y, collision, &removal->value, &removal->detail, &removal->mask,
                                  &change, &removal->table_value);
    removal->table_value = change.old_type_or_index;
}

/* Clear the collision index bit on a panel. Returns whether it was set. */
static bool clear_panel_bit(u32 panel_x, u32 panel_y, CollisionData *collision, CollisionRemoval *removal) {
    CollisionBitClear cleared = test_and_clear_collision_index_bit(panel_x, panel_y, collision);
    removal->value = cleared.oldWord;
    removal->detail = cleared.newWord;
    removal->mask = cleared.bitMask;
    removal->table_value = cleared.wordAddr;
    return (cleared.oldWord & cleared.bitMask) != 0;
}

/* Take the collision off every panel of the field. */
static CollisionRemoval clear_field_panels(CollisionData *collision) {
    CollisionRemoval removal = {0};
    u32 row;
    for (row = 1; row <= REMOVAL_LAST_ROW; row++) {
        for (u32 column = 1; column <= REMOVAL_LAST_COLUMN; column++) {
            /* Only panels whose collision bit was actually cleared get refreshed. */
            if (clear_panel_bit(column, row, collision, &removal)) {
                update_released_panel(column, row, collision, &removal);
            }
        }
    }
    removal.compared = row;
    removal.limit = REMOVAL_LAST_ROW;
    return removal;
}

/* Take the collision off the panels of its region's offset list: panels relative to the one the object
 * occupies, mirrored by its facing direction. */
static CollisionRemoval clear_listed_panels(CollisionData *collision, u32 entry_table_value) {
    const RemovalPanelOffset *offset = (const RemovalPanelOffset *)PanelOffsetListsPointerTable[collision->Region];
    u32 direction = flip_direction(collision->Alliance, collision->Flip);
    CollisionRemoval removal = {
        .detail = collision->Flip, .mask = A_object_getFlipDirection + 1, .table_value = entry_table_value};

    for (; offset->dx != REMOVAL_OFFSET_LIST_END; offset++) {
        u32 panel_x = offset->dx * direction + collision->PanelX;
        u32 panel_y = offset->dy + collision->PanelY;
        PanelOnGrid on_grid = panel_on_grid(panel_x, panel_y);
        if (on_grid.valid) {
            clear_panel_bit(panel_x, panel_y, collision, &removal);
            update_released_panel(panel_x, panel_y, collision, &removal);
        } else {
            removal.detail = on_grid.row;
            removal.mask = (uintptr_t)collision;
            removal.table_value = A_object_isValidPanel + 1;
        }
    }
    removal.value = removal.compared = removal.limit = REMOVAL_OFFSET_LIST_END;
    return removal;
}

/* Take the collision off every panel its region covers. entry_table_value is handed back if the region covers none. */
CollisionRemoval take_collision_off_panels(CollisionData *collision, u32 entry_table_value) {
    if (collision->Region & REMOVAL_REGION_WHOLE_FIELD) {
        return clear_field_panels(collision);
    }
    return clear_listed_panels(collision, entry_table_value);
}

/* _object_removeCollisionData(r5 = battle object) -> r0 to r3, flags; r4 to r7 are restored on return. */
Next _object_removeCollisionData(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    CollisionRemoval removal = take_collision_off_panels(G(BattleObject, R5)->CollisionDataPtr, R3);
    R0 = removal.value, R1 = removal.detail, R2 = removal.mask, R3 = removal.table_value;
    SET_FLAGS_CMP(removal.compared, removal.limit);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_linkCollisionData ── */
#define PANEL_ROW_SHIFT  3           /* the panel mask table has 8 words per row */
#define FIRST_OBJECT_BIT 0x80000000u /* panel mask bit of the current collision array entry */

u32 check_collision_and_link_pair(CollisionData *collision, CollisionData *otherCollision);

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_is_running(void) {
    BattlePauseQuery result = query_battle_paused();
    return (result.paused == 0);
}

/* Link a collision object with every object on panel (panel_x, panel_y) that it has not
 * been linked with yet. Returns the last pair check's value, the panel table address if
 * no pair was checked, or the passed-in value while paused. */
u32 link_panel_collisions(u32 panel_x, u32 panel_y, CollisionData *collision, u32 paused_value) {
    if (!call_battle_is_running()) {
        return paused_value;
    }

    u32 pair_value = A_unk_2034F60;

    /* One bit per collision object on this panel; bit 31 is the first array entry. */
    u32 panel_mask = unk_2034F60[panel_x + (panel_y << PANEL_ROW_SHIFT)];
    CollisionData *other = eToolkit.CollisionDataPtr;

    while (panel_mask != 0) {
        if (panel_mask & FIRST_OBJECT_BIT) {
            u32 linked = collision->LinkedCollisionIndices;
            u32 other_bit = other->CollisionIndexBit;

            if (!(linked & other_bit)) {
                /* Record the link on both objects. */
                collision->LinkedCollisionIndices = linked | other_bit;
                other->LinkedCollisionIndices |= collision->CollisionIndexBit;

                /* Check the pair from each side. */
                check_collision_and_link_pair(collision, other);
                pair_value = check_collision_and_link_pair(other, collision);
            }
        }
        panel_mask <<= 1;
        other++;
    }
    return pair_value;
}

/* object_linkCollisionData(r0 = panel x, r1 = panel y, r2 = collision data) -> r3 */
Next object_linkCollisionData(void) {
    u32 kept_r5 = R5, entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    R3 = link_panel_collisions(R0, R1, G(CollisionData, R2), R3);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── object_checkCollisionFlagsAndLinkPair ── */
u32 process_collision_hit_battle_processCollisionHit(CollisionData *self, CollisionData *other);
u32 collide_heat_on_grass(CollisionData *self, CollisionData *other);

/* If the attacker's target-type flags overlap the other object's self-type flags,
 * process the hit and then link the two collision structs as a pair.
 * Returns the other object's self-type flags when they don't collide, else the
 * result of the pair-linking routine. */
u32 check_collision_and_link_pair(CollisionData *collision, CollisionData *otherCollision) {
    u32 targetFlags = collision->TargetCollisionTypeFlags;
    u32 otherSelfFlags = otherCollision->SelfCollisionTypeFlags;

    if ((targetFlags & otherSelfFlags) == 0) {
        return otherSelfFlags;
    }

    process_collision_hit_battle_processCollisionHit(collision, otherCollision);
    return collide_heat_on_grass(collision, otherCollision);
}

/* object_checkCollisionFlagsAndLinkPair(r0 = collision data, r1 = other collision data) -> r3 */
Next object_checkCollisionFlagsAndLinkPair(void) {
    u32 kept_r5 = R5, entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    R3 = check_collision_and_link_pair(G(CollisionData, R0), G(CollisionData, R1));
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── applyHeatOnGrassDamage_300766c ── */
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);

enum {
    SELF_DAMAGE_PANEL_GRASS = 6, /* panel type on which a heat hit costs the attacker */
};

/* Heat hitting grass deals its self-damage to the attacker; any other hit deals none.
 * collision: the object's collision data (panel X/Y), attack: the attack's collision data
 * (primary element, self-damage). */
HeatOnGrassDamage heat_on_grass_self_damage(CollisionData *collision, CollisionData *attack) {
    u32 panel_x = collision->PanelX;
    u32 panel_y = collision->PanelY;
    PanelDataLookup lookup = lookup_panel_data(panel_x, panel_y);

    u32 panel_type = lookup.panelData->Type;
    u32 element = attack->PrimaryElement;

    HeatOnGrassDamage result = {0, lookup.checkedIndex};
    if (element == ELEM_HEAT && panel_type == SELF_DAMAGE_PANEL_GRASS) {
        result.damage = attack->SelfDamage;
    }
    return result;
}

/* applyHeatOnGrassDamage_300766c(r0 = collision, r1 = attack) -> r0, r3 */
Next applyHeatOnGrassDamage_300766c(void) {
    HeatOnGrassDamage result = heat_on_grass_self_damage(G(CollisionData, R0), G(CollisionData, R1));
    R0 = result.damage;
    R3 = result.checkedIndex;
    RETURN_TO_CALLER();
}

/* ── battle_applyCollisionHitDamage_3007692 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
HeatOnGrassDamage heat_on_grass_self_damage(CollisionData *collision, CollisionData *attack);
typedef struct {
    u32 damage;
    u32 checkedIndex;
} call_applyHeatOnGrassDamage_300766c_result;
/* generated wrapper: applyHeatOnGrassDamage_300766c calls its typed function heat_on_grass_self_damage directly (C values, no guest registers) */
static inline call_applyHeatOnGrassDamage_300766c_result call_applyHeatOnGrassDamage_300766c(CollisionData *collision,
                                                                                             CollisionData *attack) {
    HeatOnGrassDamage result = heat_on_grass_self_damage(collision, attack);
    return (call_applyHeatOnGrassDamage_300766c_result){result.damage, result.checkedIndex};
}

u32 battle_time_stop_flag(void);

enum {
    /* a hit still lands during time stop if either of these is set */
    TIME_STOP_HIT_OBJECT_FLAG = 0x1000000, /* in the defender's object flags */
    TIME_STOP_HIT_TYPE_FLAG = 0x10000,     /* in the attacker's collision type flags */
    /* an object with the guard flag is only hit by a collision type that pierces it */
    GUARD_OBJECT_FLAG = 0x20,
    PIERCE_GUARD_TYPE_FLAG = 0x80
};

/* Record a hit of `other` on `self`, including the heat-on-grass bonus damage.
 * Hits are skipped while time is stopped unless one of the time-stop flags allows them,
 * and in that case `skippedResult` is returned. A guarded pair returns self's collision
 * type flags; a recorded hit returns the index checked by the heat-on-grass test. */
static u32 apply_collision_hit(CollisionData *self, CollisionData *other, u32 skippedResult) {
    bool timeStopped = battle_time_stop_flag() != 0;
    u32 selfObjectFlags = self->ObjectFlags1;

    if (timeStopped && (selfObjectFlags & TIME_STOP_HIT_OBJECT_FLAG) == 0 &&
        (other->SelfCollisionTypeFlags & TIME_STOP_HIT_TYPE_FLAG) == 0) {
        return skippedResult;
    }

    u32 selfTypeFlags = self->SelfCollisionTypeFlags;

    /* The other side is guarded and self does not pierce. */
    if ((other->ObjectFlags1 & GUARD_OBJECT_FLAG) != 0 && (selfTypeFlags & PIERCE_GUARD_TYPE_FLAG) == 0) {
        return selfTypeFlags;
    }

    /* Self is guarded and the other side does not pierce. */
    if ((selfObjectFlags & GUARD_OBJECT_FLAG) != 0 && (other->SelfCollisionTypeFlags & PIERCE_GUARD_TYPE_FLAG) == 0) {
        return selfTypeFlags;
    }

    /* Merge the collision type flags and the secondary element into self. */
    self->HitByTypeFlags |= other->SelfCollisionTypeFlags;
    self->CollisionSecondaryElements |= other->SecondaryElement;

    /* Add the other side's damage to the slot of its primary element. */
    (&self->PrimaryElementDamages)[other->PrimaryElement] += other->SelfDamage;

    /* The heat-on-grass bonus goes to the first damage slot. */
    call_applyHeatOnGrassDamage_300766c_result heat = call_applyHeatOnGrassDamage_300766c(self, other);
    self->PrimaryElementDamages += heat.damage;
    return heat.checkedIndex;
}

/* Heat-on-grass collision between two collision records.
 * A hit skipped because of time stop reports 0. */
u32 collide_heat_on_grass(CollisionData *self, CollisionData *other) {
    return apply_collision_hit(self, other, 0);
}

/* battle_applyCollisionHitDamage_3007692(r0 = self, r1 = other) -> r3 */
Next battle_applyCollisionHitDamage_3007692(void) {
    R3 = apply_collision_hit(G(CollisionData, R0), G(CollisionData, R1), R3);
    RETURN_TO_CALLER();
}

/* ── object_applyElementPanelRules_3007708 ── */
BattlePauseQuery query_battle_paused(void);
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);
u32 change_panel_type(u32 x, u32 y, u32 type, u32 *panel_address_out, u32 *lookup_value_out, u32 *mask_out,
                      u32 *old_type_out);

enum {
    /* collision type flags that exempt the object from the panel rules */
    PANEL_RULE_EXEMPT_TYPE_FLAGS = 0xC000000,
    /* panel type that every rule turns the panel into */
    PANEL_RULE_RESULT_TYPE = 2,
    /* panel types that have a rule, by the element that triggers it */
    PANEL_RULE_HEAT_TARGET = 6,
    PANEL_RULE_AQUA_TARGET = 8,
    PANEL_RULE_WOOD_TARGET_FIRST = 9,
    PANEL_RULE_WOOD_TARGET_LAST = 12,
    /* primary elements other than Heat that trigger a rule */
    PANEL_RULE_ELEMENT_AQUA = 2,
    PANEL_RULE_ELEMENT_WOOD = 4
};

/* Converts the panel at (x, y) and passes on what the panel type change hands back. */
static void convert_panel(u32 x, u32 y, u32 *outValue, u32 *outDetail, u32 *outTypeFlags, SetPanelTypeResult *outChange,
                          u32 *old_type_out) {
    *outTypeFlags = PANEL_RULE_RESULT_TYPE;

    u32 change_panel_type_result =
        change_panel_type(x, y, PANEL_RULE_RESULT_TYPE, outValue, outDetail, outTypeFlags, old_type_out);
    *outChange = (SetPanelTypeResult){(*old_type_out), change_panel_type_result};
}

/* Applies the element rules to the panel under (x, y) for the given collision data.
 * Nothing happens while the battle is paused, when there is no panel, or when the
 * collision has the exempting type flags set.
 * old_type_out is set by the last of these calls: lookup_panel_data, set_panel_type__object_setPanelType; it stays as it is when there is none. */
void object_applyElementPanelRules(u32 x, u32 y, CollisionData *collision, u32 *outValue, u32 *outDetail,
                                   u32 *outTypeFlags, SetPanelTypeResult *outChange, u32 *old_type_out) {
    if (query_battle_paused().paused) {
        return;
    }

    PanelDataLookup panel = lookup_panel_data(x, y);
    *old_type_out = panel.checkedIndex;
    /* without a panel change, the checked index of the lookup is what remains */
    *outChange = (SetPanelTypeResult){panel.checkedIndex, 0};
    if (panel.panelData == NULL) {
        *outValue = 0;
        *outDetail = panel.auxValue;
        return;
    }

    u32 typeFlags = collision->SelfCollisionTypeFlags;
    *outDetail = PANEL_RULE_EXEMPT_TYPE_FLAGS;
    *outTypeFlags = typeFlags;
    if (typeFlags & PANEL_RULE_EXEMPT_TYPE_FLAGS) {
        *outValue = (uintptr_t)panel.panelData;
        return;
    }

    u32 panelType = panel.panelData->Type;
    u32 triggerElement;

    if (panelType == PANEL_RULE_HEAT_TARGET) {
        triggerElement = ELEM_HEAT;
    } else if (panelType == PANEL_RULE_AQUA_TARGET) {
        triggerElement = PANEL_RULE_ELEMENT_AQUA;
    } else if (panelType >= PANEL_RULE_WOOD_TARGET_FIRST && panelType <= PANEL_RULE_WOOD_TARGET_LAST) {
        triggerElement = PANEL_RULE_ELEMENT_WOOD;
    } else {
        /* no rule for this panel type */
        *outValue = panelType;
        return;
    }

    u32 element = collision->PrimaryElement;
    if (element != triggerElement) {
        *outValue = element;
        return;
    }
    convert_panel(x, y, outValue, outDetail, outTypeFlags, outChange, old_type_out);
}

/* object_applyElementPanelRules_3007708(r0 = x, r1 = y, r2 = collision) -> r0, r1, r2, r3 */
Next object_applyElementPanelRules_3007708(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    SetPanelTypeResult panelChange = {R3, 0};
    object_applyElementPanelRules(R0, R1, G(CollisionData, R2), &R0, &R1, &R2, &panelChange, &R3);
    R3 = panelChange.old_type_or_index;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionPanels_300777C ── */
/* Region byte of a collision object: bit 7 picks the fixed panel block, the rest indexes a table. */
enum {
    REGION_FIXED_BLOCK = 0x80,
    REGION_INDEX_MASK = 0x7F,
    OFFSET_LIST_END = 0x7F, /* dx value that ends a panel offset list */
    FIRST_PANEL_COLUMN_object_updateCollisionPanels_300777C = 1,
    FIRST_PANEL_ROW_object_updateCollisionPanels_300777C = 1,
    LAST_PANEL_COLUMN_object_updateCollisionPanels_300777C = 6,
    LAST_PANEL_ROW_object_updateCollisionPanels_300777C = 3
};

/* One entry of a region's panel offset list (layout as this function uses it). */
typedef struct {
    s8 dx;
    s8 dy;
} PanelOffset;

u32 set_panel_collision_bit(u32 panelIndex, u32 column, CollisionData *collisionData);
PanelFlagsRefresh refresh_panel_flags(u32 panelX, u32 panelY, u32 previousMask);
u32 flip_direction(u32 a, u32 b);
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* Region bit 7 clear: walk this region's panel offset list. Each entry is a signed
 * (dx, dy) pair relative to the object's panel; dx is mirrored by the facing direction.
 * The three out values are the walk's working values; the panel parameter update
 * leaves its own behind, so nothing is stored after it. */
static CollisionWalkCompare update_offset_list_panels(CollisionData *object, u32 region, u32 *row_out, u32 *bitmap_out,
                                                      u32 *filter_out) {
    const PanelOffset *offset = (const PanelOffset *)PanelOffsetListsPointerTable[region];
    u32 direction = flip_direction(object->Alliance, object->Flip);
    CollisionWalkCompare out;

    /* values left if the list is empty */
    *row_out = object->Flip;
    *bitmap_out = A_object_getFlipDirection + 1;
    *filter_out = 0;

    for (;;) {
        s32 dx = offset->dx;
        if (dx == OFFSET_LIST_END) {
            break;
        }

        s32 dy = offset->dy;
        u32 panel_y_origin = object->PanelY;
        u32 panel_x = dx * direction + object->PanelX;
        u32 panel_y = dy + panel_y_origin;
        PanelOnGrid on_grid = panel_on_grid(panel_x, panel_y);

        *row_out = on_grid.row;
        *bitmap_out = panel_y_origin;
        *filter_out = A_object_isValidPanel + 1;
        if (on_grid.valid != 0) {
            *row_out = panel_y;
            *bitmap_out = set_panel_collision_bit(panel_x, panel_y, object);
            PanelFlagsRefresh refresh = refresh_panel_flags(panel_x, panel_y, *bitmap_out);
            *row_out = refresh.nextEntryOrRow;
            *bitmap_out = refresh.remainingMask;
            *filter_out = refresh.lastFlagsOrIndex;
        }
        offset++;
    }

    out.compared = OFFSET_LIST_END;
    out.limit = OFFSET_LIST_END;
    return out;
}

/* Region bit 7 set: scan the whole grid (columns 1..6, rows 1..3). Each panel that
 * passes the region's flag filter gets its collision bit set. */
static CollisionWalkCompare update_fixed_block_panels(CollisionData *object, u32 region, u32 *row_out, u32 *bitmap_out,
                                                      u32 *filter_out) {
    const Rec_byte_8019C34 *filter = &byte_8019C34[region & REGION_INDEX_MASK];
    u32 wanted_set = filter->unk_00;
    u32 wanted_clear = filter->unk_04;
    CollisionWalkCompare out;
    s32 column;
    s32 row;

    for (row = FIRST_PANEL_ROW_object_updateCollisionPanels_300777C;
         row <= LAST_PANEL_ROW_object_updateCollisionPanels_300777C; row++) {
        for (column = FIRST_PANEL_COLUMN_object_updateCollisionPanels_300777C;
             column <= LAST_PANEL_COLUMN_object_updateCollisionPanels_300777C; column++) {
            *filter_out = wanted_clear;
            PanelTest test = test_panel_with_checked_index(column, row, wanted_set, wanted_clear, filter_out);

            *row_out = test.check.panel_aux;
            if (test.check.result != 0) {
                *row_out = row;
                *bitmap_out = set_panel_collision_bit(column, row, object);
                PanelFlagsRefresh refresh = refresh_panel_flags(column, row, *bitmap_out);
                *row_out = refresh.nextEntryOrRow;
                *bitmap_out = refresh.remainingMask;
            }
        }
    }

    *bitmap_out = wanted_set;
    *filter_out = wanted_clear;
    out.compared = row;
    out.limit = LAST_PANEL_ROW_object_updateCollisionPanels_300777C;
    return out;
}

/* Set the collision bits of the panels covered by this object's collision region. */
CollisionWalkCompare update_collision_panels_object_updateCollisionPanels_300777C(CollisionData *object, u32 *row_out,
                                                                                  u32 *bitmap_out, u32 *filter_out) {
    u32 region = object->Region;

    if (region & REGION_FIXED_BLOCK) {
        return update_fixed_block_panels(object, region, row_out, bitmap_out, filter_out);
    }
    return update_offset_list_panels(object, region, row_out, bitmap_out, filter_out);
}

Next object_updateCollisionPanels_300777C(void) {
    u32 object = R0;
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    CollisionWalkCompare out =
        update_collision_panels_object_updateCollisionPanels_300777C(G(CollisionData, object), &R1, &R2, &R3);
    R0 = object;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(out.compared, out.limit);
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectCollisionArea ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CollisionBitClear test_and_clear_collision_index_bit(u32 column, u32 row, CollisionData *collisionData);
/* generated wrapper: object_testAndClearCollisionIndexBit calls its typed function test_and_clear_collision_index_bit directly (C values, no guest registers) */
static inline void call_object_testAndClearCollisionIndexBit_battle_clearObjectCollisionArea(
    u32 column, u32 row, CollisionData *collisionData) {
    test_and_clear_collision_index_bit(column, row, collisionData);
}

/* One entry of a panel offset list, layout as this function uses it: a covered panel relative to the object. */
typedef struct {
    s8 dx;
    s8 dy;
} CollisionPanelOffset;

/* Entry-list terminator in each PanelOffsetLists table. */
#define PANEL_LIST_END_battle_clearObjectCollisionArea 0x7F

u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_get_alliance_direction(u32 field4) {
    u32 result = alliance_direction_offset(field4);
    return (0u - result);
}

/* Clear the collision bit of every panel the object covers.
 * The offset list for the object's shape holds (dx, dy) pairs ending with 0x7F.
 * dx is mirrored by the object's alliance direction (+1 or -1). */
static void clear_object_collision_area(CollisionData *object) {
    const CollisionPanelOffset *entry = (const CollisionPanelOffset *)PanelOffsetListsPointerTable[object->Region];
    u32 direction = call_get_alliance_direction(object->Alliance);

    for (;;) {
        s32 dx = entry->dx;
        if (dx == PANEL_LIST_END_battle_clearObjectCollisionArea) {
            break;
        }
        s32 dy = entry->dy;

        u32 column = dx * direction + object->PanelX;
        u32 row = dy + object->PanelY;
        call_object_testAndClearCollisionIndexBit_battle_clearObjectCollisionArea(column, row, object);

        entry++;
    }
}

/* battle_clearObjectCollisionArea: frees the collision bits of the panels the object occupies. */
Next battle_clearObjectCollisionArea(void) {
    clear_object_collision_area(G(CollisionData, R0));
    RETURN_TO_CALLER();
}

/* ── object_setPanelCollisionBit ── */
/* Set the collision bit of one panel in the panel collision table.
 * The table has one u32 per cell, indexed by panelIndex + column * 8.
 * Returns the collision index bit that was ORed in (the original leaves it in r2). */
u32 set_panel_collision_bit(u32 panelIndex, u32 column, CollisionData *collisionData) {
    u32 cellIndex = panelIndex + (column << 3);
    u32 *cellAddr = &unk_2034F60[cellIndex];
    u32 cellBits = *cellAddr;
    u32 bit = collisionData->CollisionIndexBit;
    *cellAddr = cellBits | bit;
    return bit;
}

/* object_setPanelCollisionBit(r0 = panel index, r1 = column, r2 = collision data) -> r2 */
Next object_setPanelCollisionBit(void) {
    R2 = set_panel_collision_bit(R0, R1, G(CollisionData, R2));
    RETURN_TO_CALLER();
}

/* ── object_testAndClearCollisionIndexBit ── */
/* Collision index table: 8 words per row, indexed as row * 8 + column (layout inferred from the asm). */

/* Results of clearing one collision index bit, mirroring the registers the original leaves behind. */

/* Clear the collision index bit for the given table cell and report the old state.
 * The flags come from (oldWord & bitMask), i.e. whether the bit was set before. */
CollisionBitClear test_and_clear_collision_index_bit(u32 column, u32 row, CollisionData *collisionData) {
    CollisionBitClear result;
    u32 *wordAddr = &unk_2034F60[(column + (row << 3))];
    u32 oldWord = *wordAddr;
    u32 bitMask = collisionData->CollisionIndexBit;
    u32 newWord = oldWord & ~bitMask;

    *wordAddr = newWord;

    result.oldWord = oldWord;
    result.newWord = newWord;
    result.bitMask = bitMask;
    result.wordAddr = (uintptr_t)wordAddr;
    return result;
}

/* object_testAndClearCollisionIndexBit(r0 = column, r1 = row, r2 = collision data) -> r0..r3, nz */
Next object_testAndClearCollisionIndexBit(void) {
    CollisionBitClear r = test_and_clear_collision_index_bit(R0, R1, G(CollisionData, R2));
    R0 = r.oldWord;
    R1 = r.newWord;
    R2 = r.bitMask;
    R3 = r.wordAddr;
    SET_FLAGS_NZ(r.oldWord & r.bitMask);
    RETURN_TO_CALLER();
}

/* ── object_updateAllPanelParameters ── */
u32 update_panel_parameters__object_updatePanelParameters(u32 panelX, u32 panelY);

enum { FIRST_PANEL_COLUMN = 1, FIRST_PANEL_ROW = 1, LAST_PANEL_COLUMN = 7, LAST_PANEL_ROW = 4 };

/* Recompute the parameters of every battle panel, from the last row and column down to the first. */
void update_all_panel_parameters(void) {
    for (u32 row = LAST_PANEL_ROW; row >= FIRST_PANEL_ROW; row--) {
        for (u32 column = LAST_PANEL_COLUMN; column >= FIRST_PANEL_COLUMN; column--) {
            update_panel_parameters__object_updatePanelParameters(column, row);
        }
    }
}

/* object_updateAllPanelParameters(r10) -> no result of its own; what the last panel update leaves stays.
 * Flags come from the final "sub r5, #1" (row 1 - 1 = 0): Z=1, C=1, N=0, V=0. */
Next object_updateAllPanelParameters(void) {
    update_all_panel_parameters();
    RETURN_TO_CALLER();
}

/* ── _object_updatePanelParameters ── */
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);
CollisionFlagsResult or_high_collision_flags_for_masked_entities(u32 maskIndex, u32 slot, u32 previousFlags);

enum {
    PANEL_FLAG_RESERVED = 0x80, /* a reserver object is attached to the panel */
    PANEL_ALLIANCE_SHIFT = 5    /* position of the alliance in the panel flags */
};

/* Add the "reserved" bit and the flags of the entities on the panel, then store the panel's flags. */
static PanelFlagsRefresh finish_panel_flags(PanelData *panel, u32 flags, bool reserved, u32 panelX, u32 panelY,
                                            u32 previousFlags) {
    if (reserved) {
        flags |= PANEL_FLAG_RESERVED;
    }

    CollisionFlagsResult entities = or_high_collision_flags_for_masked_entities(panelX, panelY, previousFlags);
    flags |= entities.combinedFlags;
    panel->Flags = flags;

    PanelFlagsRefresh refresh = {entities.combinedFlags, (uintptr_t)entities.nextEntry, entities.remainingMask,
                                 entities.lastFlags, flags};
    return refresh;
}

/* Rebuild a panel's flag word from its type, alliance, reservation and occupants.
 * Nothing is written if there is no panel at (panelX, panelY). */
PanelFlagsRefresh refresh_panel_flags(u32 panelX, u32 panelY, u32 previousMask) {
    PanelDataLookup lookup = lookup_panel_data(panelX, panelY);
    PanelData *panel = lookup.panelData;
    if (panel == NULL) {
        PanelFlagsRefresh offGrid = {0, lookup.auxValue, previousMask, lookup.checkedIndex, 0};
        return offGrid;
    }

    u32 type = panel->Type;
    panel->CachedType = type;
    /* one word of flags per panel type */
    u32 typeFlags = panel_type_flags_rom[type];

    u32 alliance = panel->Alliance;
    panel->DisplayAlliance = alliance;

    u32 flags = type | typeFlags | (alliance << PANEL_ALLIANCE_SHIFT);
    bool reserved = panel->ReserverObjectPtr != 0;
    return finish_panel_flags(panel, flags, reserved, panelX, panelY, typeFlags);
}

/* Refresh the panel's flags. Returns the collision flags of the entities on it, or 0 off the grid. */
u32 update_panel_parameters__object_updatePanelParameters(u32 panelX, u32 panelY) {
    return refresh_panel_flags(panelX, panelY, 0).entityFlags;
}

/* _object_updatePanelParameters(r0 = panel x, r1 = panel y) */
Next _object_updatePanelParameters(void) {
    PanelFlagsRefresh refresh = refresh_panel_flags(R0, R1, R2);
    R0 = refresh.entityFlags;
    R1 = refresh.nextEntryOrRow;
    R2 = refresh.remainingMask;
    R3 = refresh.lastFlagsOrIndex;
    SET_FLAGS_NZ(refresh.panelFlags);
    RETURN_TO_CALLER();
}

/* Mid-function entry: r0 = panel data, r1 = flags so far, r2 = reserver object, r4/r5 = panel x/y */
Next call_3007904(void) {
    PanelFlagsRefresh refresh = finish_panel_flags(G(PanelData, R0), R1, R2 != 0, R4, R5, R3);
    R0 = refresh.entityFlags;
    R1 = refresh.nextEntryOrRow;
    R2 = refresh.remainingMask;
    R3 = refresh.lastFlagsOrIndex;
    SET_FLAGS_NZ(refresh.panelFlags);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── _object_getPanelDataOffset ── */
/* _object_getPanelDataOffset: 03007958-03007978 THUMB, bn6f asm38.s:4509. Returns the ePanelData
 * address of the panel at (panelX, panelY), where panelX is in [1,6] and panelY is in [1,3]. Outside
 * that range the result is 0. */
enum {
    PANEL_GRID_COLUMNS = 6, /* valid panelX is 1..6 */
    PANEL_GRID_ROWS = 3     /* valid panelY is 1..3 */
};

PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY) {
    PanelDataLookup out;
    u32 columnIndex = panelX - 1;
    u32 rowIndex = panelY - 1;

    /* Panel x must be in [1,6]: columnIndex < PANEL_GRID_COLUMNS */
    if (columnIndex >= PANEL_GRID_COLUMNS) {
        out.panelData = NULL;
        out.auxValue = panelY; /* unchanged */
        out.checkedIndex = columnIndex;
        out.flagLhs = columnIndex; /* compare against the column limit */
        out.flagRhs = 0u - PANEL_GRID_COLUMNS;
        return out;
    }

    /* Panel y must be in [1,3]: rowIndex < PANEL_GRID_ROWS */
    if (rowIndex >= PANEL_GRID_ROWS) {
        out.panelData = NULL;
        out.auxValue = panelY; /* unchanged */
        out.checkedIndex = rowIndex;
        out.flagLhs = rowIndex; /* compare against the row limit */
        out.flagRhs = 0u - PANEL_GRID_ROWS;
        return out;
    }

    /* the panel table has 8 entries per row, including the off-grid border */
    u32 panelIndex = (panelY << 3) + panelX;

    out.panelData = (PanelData *)ePanelData + panelIndex;
    out.auxValue = A_ePanelData; /* the table base */
    out.checkedIndex = rowIndex;
    out.flagLhs = panelIndex << 5; /* the final add: byte offset of the entry */
    out.flagRhs = A_ePanelData;    /* plus the table base */
    return out;
}

/* _object_getPanelDataOffset(panelX, panelY) -> panel data address or 0;
 * the second result and the checked index are left as the original leaves them;
 * sets N, Z, C, V. */
Next _object_getPanelDataOffset(void) {
    PanelDataLookup lookup = lookup_panel_data(R0, R1);
    R0 = (u32)(uintptr_t)lookup.panelData;
    R1 = lookup.auxValue;
    R3 = lookup.checkedIndex;
    SET_FLAGS_ADD(lookup.flagLhs, lookup.flagRhs);
    /* Z and N come from the result (zero on the failure paths, the final add on success). */
    RETURN_TO_CALLER();
}

/* ── object_orHighCollisionFlagsForMaskedEntities ── */

#define COLLISION_ENTRY_SIZE      0xA8
#define FIRST_ENTITY_BIT          0x80000000u
#define HIGH_COLLISION_FLAGS_MASK 0xFFFF0000u

/* Detect signed overflow in a 32-bit addition. */
bool add_overflows_s32(u32 a, u32 b) {
    u32 sum = a + b;
    return (((a ^ sum) & (b ^ sum)) >> 31) != 0;
}

CollisionFlagsResult or_high_collision_flags_for_masked_entities(u32 maskIndex, u32 slot, u32 previousFlags) {
    u32 slotOffset = slot << 3;
    u32 mask = unk_2034F60[maskIndex + slotOffset];
    CollisionData *entry = eToolkit.CollisionDataPtr;
    u32 combinedFlags = 0;
    u32 lastFlags = previousFlags;
    add_overflows_s32(maskIndex, slotOffset);

    /* The highest mask bit selects the first collision entry. */
    while (mask != 0) {
        bool selected = (mask & FIRST_ENTITY_BIT) != 0;
        mask <<= 1;

        if (selected) {
            lastFlags = entry->SelfCollisionTypeFlags & HIGH_COLLISION_FLAGS_MASK;
            combinedFlags |= lastFlags;
        }

        add_overflows_s32((uintptr_t)entry, COLLISION_ENTRY_SIZE);
        ++entry;
    }

    return (CollisionFlagsResult){
        .combinedFlags = combinedFlags, .nextEntry = entry, .remainingMask = mask, .lastFlags = lastFlags};
}

Next object_orHighCollisionFlagsForMaskedEntities(void) {
    CollisionFlagsResult result = or_high_collision_flags_for_masked_entities(R0, R1, R3);
    R0 = result.combinedFlags;
    R1 = (uintptr_t)result.nextEntry;
    R2 = result.remainingMask;
    R3 = result.lastFlags;
    /* Reproduce signed overflow with carry clear. */
    RETURN_TO_CALLER();
}

/* ── _object_setPanelType ── */
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);
PanelFlagsRefresh refresh_panel_flags(u32 panelX, u32 panelY, u32 previousMask);

enum {
    /* Panel types FIRST..LAST (inclusive) restart the panel's type timer. */
    PANEL_TYPE_TIMED_FIRST = 9,
    PANEL_TYPE_TIMED_LAST = 0xC,
    PANEL_TYPE_TIMER_FRAMES = 0x708
};

/* Change the type of the panel at (x, y), unless its current type is 0,
 * then recompute the panel's flags and return them (0 when nothing changed).
  * *mask_out gets the entity mask the refresh leaves and stays as it is when nothing changes.
 * The other three out-values are the panel data address, the lookup's second value and the old type
 * when nothing changes, else the values of the panel refresh. */
u32 change_panel_type(u32 x, u32 y, u32 type, u32 *panel_address_out, u32 *lookup_value_out, u32 *mask_out,
                      u32 *old_type_out) {
    PanelDataLookup lookup = lookup_panel_data(x, y);
    PanelData *panel = lookup.panelData;
    u32 old_type = panel->Type;

    if (old_type == 0) {
        *panel_address_out = (uintptr_t)panel;
        *lookup_value_out = lookup.auxValue;
        *old_type_out = old_type;
        return old_type;
    }

    panel->Type = type;
    if (type >= PANEL_TYPE_TIMED_FIRST && type <= PANEL_TYPE_TIMED_LAST) {
        panel->TypeTimer = PANEL_TYPE_TIMER_FRAMES;
    }

    PanelFlagsRefresh refresh = refresh_panel_flags(x, y, *mask_out);
    *mask_out = refresh.remainingMask;
    *panel_address_out = refresh.entityFlags;
    *lookup_value_out = refresh.nextEntryOrRow;
    *old_type_out = refresh.lastFlagsOrIndex;
    return refresh.entityFlags;
}

/* Entry point for other C code; the object the caller passes along is not needed. */
SetPanelTypeResult set_panel_type__object_setPanelType(u32 x, u32 y, u32 type, u32 object) {
    u32 panel_address = 0;
    u32 lookup_value = 0;
    u32 entity_mask = 0;
    u32 old_type = 0;
    u32 flags = change_panel_type(x, y, type, &panel_address, &lookup_value, &entity_mask, &old_type);
    return (SetPanelTypeResult){old_type, flags};
}

Next _object_setPanelType(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    change_panel_type(R0, R1, R2, &R0, &R1, &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
