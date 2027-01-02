/*
 * battle/enemies/tuby_ai.c
 * The AI of the virus Tuby.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── object_setupOfffieldHpReciprocal ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    OFFFIELD_PANEL_X = 7, /* panel column past the field's right edge */
    HP_RECIPROCAL_NUMERATOR = 0x4000
};

/* Place a battle object off the field and store the reciprocal of its max HP.
 * Returns that reciprocal. */
static u32 setup_offfield_hp_reciprocal(BattleObject *object) {
    u32 reciprocal;

    clear_collision_region_object_clearCollisionRegion(object);
    object->PanelX = OFFFIELD_PANEL_X;
    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);

    reciprocal = bios_divide(HP_RECIPROCAL_NUMERATOR, object->MaxHP).quotient;
    /* only the low halfword of the extra word is written */
    *(u16 *)&object->ExtraWord80 = reciprocal;
    return reciprocal;
}

/* object_setupOfffieldHpReciprocal(r5 = battle object) -> r0 = 0x4000 / MaxHP */
Next object_setupOfffieldHpReciprocal(void) {
    R0 = setup_offfield_hp_reciprocal(G(BattleObject, R5));
    R1 = 0x80; /* the original leaves the store offset in r1 */
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── ai_clearFlagAndSetCurAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    return read_alliance_permission_flags();
}

enum {
    OBJECT_FLAG_BUSY = 2,             /* the object's "busy" bit in its header flags */
    BATTLE_STATE_START_ACTION_BIT = 1 /* bit index in the battle state word that asks for a new action */
};

/* Battle AI helper: clear the object's busy flag in its header, then consult
 * the battle state: if the start-action bit of the state word is set, start
 * action 1 and reset the phase counter/initialized flag pair. Returns the
 * busy-flag mask, which the caller finds left over in its scratch value. */
static u32 ai_clearFlagAndSetCurAction_body(BattleObject *obj) {
    obj->Flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;

    u32 state = call_battle_getStateUnk5c_800139A();

    if ((state >> BATTLE_STATE_START_ACTION_BIT) & 1u) {
        obj->CurAction = 1;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return OBJECT_FLAG_BUSY;
}

Next ai_clearFlagAndSetCurAction(void) {
    R1 = ai_clearFlagAndSetCurAction_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_deleteBattleObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 remove_actor_from_battle(BattleObject *battle_object_addr);
RemoveActorScan remove_alive_actor(u32 actor_id);

/* Delete a battle object: run the battle-over bookkeeping, unlink the object
 * from the alive-actor list, then mark its state as "destroyed".
 * Returns where the scan of the alive-actor list ended. */
static u32 delete_battle_object(BattleObject *object) {
    remove_actor_from_battle(object);
    RemoveActorScan scan = remove_alive_actor((uintptr_t)object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return scan.end_ptr;
}

Next battle_deleteBattleObject(void) {
    R1 = delete_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateCustGauge_8116720 ── */
void start_action_30_frame_wait(BattleObject *battleObject, AIState *aiState);
SetCustGaugeResult set_cust_gauge(u32 requested);

enum { SCRIPT_WAIT_30_FRAMES = 0 }; /* the only entry of off_8116754 (ai_startAction30FrameWait) */

/* One frame of an enemy that has no body of its own: run its script, keep it hidden, and show the HP that it has lost on
 * the custom gauge. Returns the lost HP. */
static u32 update_cust_gauge_from_damage(BattleObject *object) {
    AIState *ai_state = &((AIDataStateRecord *)object->AIDataPtr)->State;
    if (ai_state->ScriptId == SCRIPT_WAIT_30_FRAMES) { /* the table has no other script */
        start_action_30_frame_wait(object, ai_state);
    }
    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    u32 gauge_per_hp = (u16)object->ExtraWord80;
    u32 lost_hp = object->MaxHP - object->HP;
    set_cust_gauge(lost_hp * gauge_per_hp);
    return lost_hp;
}

Next battle_updateCustGauge_8116720(void) {
    R1 = update_cust_gauge_from_damage(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_startAction30FrameWait ── */
void battle_slot_spawn_obj79(BattleObject *object);

enum {
    SUBSTATE_ENTER = 0,
    SUBSTATE_WAITING = 1,
    /* AIState timer, not a BattleObject timer: half a second, counting the entry frame. */
    NAVPIC_WAIT_FRAMES = 30
};

void start_action_30_frame_wait(BattleObject *battleObject, AIState *aiState) {
    if (aiState->SubState == SUBSTATE_ENTER) {
        aiState->SubState = SUBSTATE_WAITING;
        aiState->Timer = NAVPIC_WAIT_FRAMES;
        battle_slot_spawn_obj79(battleObject);
    }

    /* Count the first frame as part of the wait. */
    if (--aiState->Timer == 0) {
        aiState->SubState = SUBSTATE_ENTER;
    }
}

Next ai_startAction30FrameWait(void) {
    start_action_30_frame_wait(G(BattleObject, R5), G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── battle_slot_spawnNavPic_811677A ── */
Sub_81167D2_Result sub_81167D2_impl(BattleObject *object);
PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);
void spawnObj79FromSource(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, u32 damage, u32 extraWord,
                          BattleObject *sourceObj);

#define NAV_PIC_PANEL_REQUIRED  0x00010000u /* panel flags */
#define NAV_PIC_PANEL_FORBIDDEN 0x0F880080u

enum { NAV_PIC_SLOTS = 8 };

/* Put a navigator picture on a random free panel, if one of the object's eight slots for them is
 * free. The new object gets the address of its slot. */
void battle_slot_spawn_obj79(BattleObject *object) {
    u32 *slots = &object->ExtraWord60;
    u32 slot = 0;
    while (slots[slot] != 0) {
        if (++slot == NAV_PIC_SLOTS) {
            return;
        }
    }

    const u8 *variants = (const u8 *)(uintptr_t)A_byte_81167C8; /* both by kind */
    const u8 *damages = (const u8 *)(uintptr_t)A_byte_81167CD;
    u32 kind = sub_81167D2_impl(object).value;
    PanelPick_sub_8015C94 panel =
        pick_random_other_panel_sub_8015C94(NAV_PIC_PANEL_REQUIRED, NAV_PIC_PANEL_FORBIDDEN, object);
    if (panel.panel_x != 0) {
        spawnObj79FromSource(panel.panel_x, panel.panel_y, 0, 0, (variants[kind] << 8) | kind, damages[kind],
                             (uintptr_t)&slots[slot], object);
    }
}

/* battle_slot_spawnNavPic_811677A(r5 = battle object) */
Next battle_slot_spawnNavPic_811677A(void) {
    battle_slot_spawn_obj79(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_randTierFromParam1Table_81167D2 ── */
u32 battle_conditional_rng_roll(BattleObject *base);
PositiveRngResult step_positive_rng(void);

enum {
    EVENT_ROLL_SUCCEEDED = 4, /* the conditional 1-in-8 event roll came up */
    TIER_COLUMN_MASK = 0xF    /* random column within a 16-entry row */
};

/* Pick an effect strength tier for a battle object from the 4x16 table byte_81167F4.
 * If the conditional event roll succeeds, its result is returned as the tier and no
 * further random number is drawn. Otherwise the object's Param1 picks the row and a
 * random roll picks the column. Callers use only the value of the result. */
Sub_81167D2_Result sub_81167D2_impl(BattleObject *object) {
    u32 event_roll = battle_conditional_rng_roll(object);
    if (event_roll == EVENT_ROLL_SUCCEEDED) {
        return (Sub_81167D2_Result){.value = event_roll};
    }

    PositiveRngResult rng = step_positive_rng();

    u32 row_start = object->Param1 << 4;
    u32 column = rng.value & TIER_COLUMN_MASK;

    return (Sub_81167D2_Result){.value = byte_81167F4[column + row_start]};
}

/* battle_randTierFromParam1Table_81167D2(r5 = battle object) -> r0 = tier; r7 is left as it was */
Next battle_randTierFromParam1Table_81167D2(void) {
    u32 kept_r7 = R7;
    R7 = 0; /* as battle_conditionalRngRoll's own entry point does */
    R0 = sub_81167D2_impl(G(BattleObject, R5)).value;
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── battle_conditionalRngRoll ── */
PositiveRngResult step_positive_rng(void);

enum {
    OBJECT_SLOT_COUNT = 8,    /* object pointers listed in the owner's extra vars */
    MIN_PRESENT_OBJECTS = 5,  /* the field counts as crowded from here */
    MIN_ELIGIBLE_OBJECTS = 3, /* objects with a nonzero third parameter needed to roll */
    BLOCKING_OBJECT_TYPE = 4, /* first parameter of an object that cancels the check */
    EVENT_ROLL_MASK = 7,      /* one chance in eight */
    EVENT_ROLL_WIN = 4        /* winning roll, also the success result */
};

/* Scan the eight object slots in the owner's extra vars. Count the slots holding
 * an object, and among those the ones with a nonzero third parameter. A blocking
 * object aborts the whole check. If enough objects are present and eligible, roll
 * the RNG. Returns EVENT_ROLL_WIN if the roll wins, else 0. */
u32 battle_conditional_rng_roll(BattleObject *base) {
    BattleObject *owner = base;
    BattleObject **slots = &owner->ExtraObject60;
    s32 present = 0;
    s32 eligible = 0;

    for (int i = 0; i < OBJECT_SLOT_COUNT; i++) {
        BattleObject *object = slots[i];
        if (object == NULL) {
            continue;
        }
        present++;
        if (object->Param1 == BLOCKING_OBJECT_TYPE) {
            return 0;
        }
        if (object->Param3 != 0) {
            eligible++;
        }
    }

    if (present < MIN_PRESENT_OBJECTS || eligible < MIN_ELIGIBLE_OBJECTS) {
        return 0;
    }

    PositiveRngResult rng = step_positive_rng();
    if ((rng.value & EVENT_ROLL_MASK) != EVENT_ROLL_WIN) {
        return 0;
    }
    return EVENT_ROLL_WIN;
}

/* battle_conditionalRngRoll(r5 = object owning the slot list) -> r0; r7 is left as it was. */
Next battle_conditionalRngRoll(void) {
    R0 = battle_conditional_rng_roll(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_decrementHp ── */
/* Decrement a battle object's HP by one, unless it is already zero (or the
 * 16-bit value reads as negative, which the original also leaves alone).
 * Returns the new HP. */
u32 battle_decrementHp_typed(BattleObject *object) {
    u32 hp = object->HP;
    if ((s32)hp <= 0) {
        return hp;
    }
    hp -= 1;
    object->HP = hp;
    return hp;
}

/* battle_decrementHp(r0 = battle object) -> r1 = new HP */
Next battle_decrementHp(void) {
    R1 = battle_decrementHp_typed(G(BattleObject, R0));
    RETURN_TO_CALLER();
}
