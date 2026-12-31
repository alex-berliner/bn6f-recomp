/*
 * battle_object_enums.h: the shared values of BattleObject's fields, one named enum per field (plan step 12).
 *
 * tools/shared_enums.py reads this file: the `fields:` line above an enum says which fields its values belong to, `apply` puts
 * the names into cport/src/game and `check` refuses a local name for them. A name goes in only when the value means the same
 * for every object type. CurAction, CurPhase, CurPhaseAndPhaseInitialized and CurAnim have no enum here: their values
 * are offsets into one object's own handler table, or animation numbers of one object's own sprite.
 */
#pragma once

/* bn6f's assembler constants and older generated headers define some of these names as macros. */
#undef CUR_STATE_INITIALIZE
#undef CUR_STATE_UPDATE
#undef CUR_STATE_DESTROY
#undef BATTLE_OBJ_ANIM_NONE

/* The step of an object's life. Offsets into the object's handler table: 395 of the 397 tables that the original indexes with
 * CurState have exactly these 3 handlers (`python3 tools/shared_enums.py evidence`).
 * fields: BattleObject.CurState BattleObject.CurState_CurAction BattleObject.CurStateActionPhaseAndPhaseInitialized */
enum BattleObjectState {
    CUR_STATE_INITIALIZE = 0, /* bn6f/include/structs/BattleObject.inc; the first handler sets the object up */
    CUR_STATE_UPDATE = 4,     /* same file; every store of 4 into CurState in bn6f/asm uses this name */
    CUR_STATE_DESTROY = 8,    /* same file; the third handler removes the object (most call object_freeMemory) */
};

/* Whether the current phase has done its first-frame setup (bool8 in bn6f/include/structs/BattleObject.inc).
 * fields: BattleObject.PhaseInitialized */
enum BattleObjectPhaseInitialized {
    BATTLE_OBJECT_PHASE_INITIALIZED = 4, /* stored right after `PhaseInitialized == 0` was tested, with the phase's setup */
};

/* The animation number the sprite was last given; a value other than CurAnim makes the object start CurAnim again.
 * fields: BattleObject.CurAnimCopy */
enum BattleObjectAnimCopy {
    BATTLE_OBJ_ANIM_NONE = 0xFF, /* equals no CurAnim, so the next `CurAnim != CurAnimCopy` test starts the animation */
};
