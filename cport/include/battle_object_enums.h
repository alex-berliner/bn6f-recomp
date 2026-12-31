/*
 * battle_object_enums.h: the shared values of the fields of battle objects, their AI and the battle state, one named enum per
 * field (plan step 12).
 *
 * tools/shared_enums.py reads this file: the `fields:` line above an enum says which fields its values belong to, `apply` puts
 * the names into cport/src/game and `check` refuses a local name for them. A name goes in only when the value means the same
 * for every object type. CurAction, CurPhase, CurPhaseAndPhaseInitialized and CurAnim have no enum here: their values
 * are offsets into one object's own handler table, or animation numbers of one object's own sprite. The same goes for
 * AIAttackVars.AttackStep, an offset into the step table of one attack.
 */
#pragma once

/* bn6f's assembler constants and older generated headers define some of these names as macros. */
#undef CUR_STATE_INITIALIZE
#undef CUR_STATE_UPDATE
#undef CUR_STATE_DESTROY
#undef BATTLE_OBJ_ANIM_NONE
#undef OBJECT_FLAG_ACTIVE
#undef OBJECT_FLAG_VISIBLE
#undef OBJECT_FLAG_PAUSE_UPDATE
#undef OBJECT_FLAG_STOP_SPRITE_UPDATE
#undef OBJECT_FLAG_UPDATE_DURING_TIMESTOP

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

/* The bits of an object's first byte; the names are those of bn6f/include/structs/ObjectHeader.inc. The code that goes through
 * all objects of a kind reads the bits, so they mean the same for every type. Bit 0x20 (set by object_reservePanel, read by
 * RemoveBattleObjectPanelReserves) is OBJECT_FLAG_UNK_20 in bn6f and is not here; nothing is known of 0x40 and 0x80.
 * fields: BattleObject.Flags ObjectHeader.Flags */
enum ObjectFlags {
    OBJECT_FLAG_ACTIVE = 1,             /* UpdateBattleObjectSprite and the overworld update loops skip an object without it */
    OBJECT_FLAG_VISIBLE = 2,            /* battleObject_projectAndQueueSprites_8003E18 draws only objects that have it */
    OBJECT_FLAG_PAUSE_UPDATE = 4,       /* RunBattleObjectLogic runs the object also while the game is paused */
    OBJECT_FLAG_STOP_SPRITE_UPDATE = 8, /* UpdateBattleObjectSprite leaves the sprite as it is */
    OBJECT_FLAG_UPDATE_DURING_TIMESTOP = 0x10, /* RunBattleObjectLogic runs the object also while time is stopped */
};

/* Whether the current step of an attack has done its first-frame setup. A new step is stored as a halfword at AttackStep, which
 * clears this byte. bn6f calls it AttackElement, but nothing reads it as an element: the original tests it for zero in 679 of
 * 687 loads and stores 4 after the setup (`python3 tools/shared_enums.py evidence`). Some attacks store 1 or 8 for the same, and
 * a few count parts of the step in it (ai_attackObjectTimerUpdate: 1, 2): those values keep their own names.
 * fields: AIAttackVars.StepInitialized */
enum AIAttackStepInitialized {
    AI_STEP_INITIALIZED = 4, /* stored in the frame that found 0, with the step's setup */
};

/* Whether the current sub-phase of the battle has done its first-frame setup (symbols/db/oBattleState_SubPhaseInitFlag.yaml).
 * The original tests it for zero at every load and stores 4, but 1 in battle_endSequenceTickAndAdvance_8009338 and
 * battle_stateWaitFinishPhase (`python3 tools/shared_enums.py evidence`).
 * fields: BattleState.SubPhaseInitFlag */
enum BattleSubPhaseInitialized {
    BATTLE_SUBPHASE_INITIALIZED = 4, /* stored in the frame that found 0, with the sub-phase's setup */
};
