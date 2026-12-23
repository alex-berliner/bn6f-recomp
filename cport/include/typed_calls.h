/* typed_calls.h: result types of typed functions that other parts call directly.
 *
 * Written by tools/unwrap.py when a part's call_ wrapper starts to call a typed function that returns a struct: the
 * type moves here from the function's own part, so that every caller sees the same one. A part that defines such a
 * function keeps its signature (unwrap.keeps_exports) and does not define the type again. */
#ifndef TYPED_CALLS_H
#define TYPED_CALLS_H

/* sound_8000808: the operands of the addition its flags come from */
typedef struct {
    u32 lhs;
    u32 rhs;
} SoundQueueFlags;

/* event_flags.c: what looking at one event flag gives */
typedef struct {
    u32 value;       /* the flag's byte, after the change if there is one */
    u32 mask;        /* the flag's bit in it */
    u32 address;     /* the byte's address */
    u32 array;       /* the start of the flag array */
} EventFlagByte;

/* battle_helpers.c: a battler's version, actor type and AI index */
typedef struct {
    u32 actorType, aiIndex, version;
} BattlerIdentity;

/* battle_helpers.c: a panel check: whether the panel is on the grid, and what the last comparison was of */
typedef struct {
    u32 valid;
    u32 row;
    u32 compared, limit;
} PanelOnGrid;

/* sprite_api.c: the flip bits as written into the sprite */
typedef struct {
    u32 frame;       /* the byte the flip bits are mirrored into */
    u32 flip;        /* the flip bits */
    u32 sprite;      /* the sprite's address */
    u32 spriteOffset;
} SpriteFlip;

/* iCopyBackgroundTiles */
typedef struct {
    u32 row;       /* r1: row counter after the loop */
    u32 end_col;   /* r4: start_col + width */
    u32 end_row;   /* r5: start_row + height */
    u32 block;     /* r6: block base address */
    u32 offset;    /* r2: offset of the last cell visited */
    u32 tile_ptr;  /* r3: source pointer after the copy */
    u32 last;      /* r7: last value the original left in r7 */
} CopyTilesResult;

/* _sprite_update */
typedef struct {
    u32 r0;   /* sub-frame resource offset */
    u32 r1;   /* palette row index */
    u32 r2;   /* address of the palette record */
    u32 r3;   /* last r3 value left by the original */
    u32 carry_overflow;  /* x such that x + x gives the C and V it leaves (N and Z: r1) */
} SpriteUpdateResult;

/* CheckIfThunderObjectFindsOpponentByGoingLeft */
struct thunder_target_panel {
    u32 x;
    u32 y;
};

/* CheckIfThunderObjectFindsOpponentByGoingRight */
typedef struct {
    u32 targetMask;
    u32 panelX;
    u32 row;
} ThunderSearchResult;

/* CheckKeyItem */
typedef struct {
    u32 r0;
    u32 r1;
} CheckKeyItemResult;

/* ClearAIDataUnk0x48Flag */
typedef struct {
    u32 flags;
    AIData *ai_data;
} ClearAIFlagResult;

/* ClearAIData_Unk_44_Flag */
typedef struct {
    u32 ai_data;
    u32 flags;
} ClearAIFlagsResult;

/* GetAIDataUnk0x48Flag */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag {
    u32 flags;
    AIData *ai_data;
};

/* GetAIData_Unk_44_Flag */
typedef struct {
    AIData *ai_data;
    u32 flags;
} AIDataFlags;

/* GetBattleNaviStatsAddr */
typedef struct {
    u32 entry_address;  /* stats entry address (r0) */
    u32 entry_offset;   /* navi index * entry size */
    u32 table_base;     /* table base address (r1) */
} NaviStatsAddr;

/* GetCurPETNavi */
typedef struct {
    u8 navi;
    u32 game_state;
} CurPETNaviInfo;

/* GetCurPETNaviStatsByte */
typedef struct {
    u32 value;         /* the byte read from the entry */
    u32 entry;         /* address of the NaviStats entry */
    u32 table;         /* NaviStats table pointer (first operand of the flag-setting add) */
    u32 entry_offset;  /* index * size of one entry (second operand of the flag-setting add) */
} NaviStatsByteResult;

/* GetCurPETNaviStatsHword */
typedef struct {
    u32 value;
    u32 entry_addr;
} NaviStatHword;

/* GetGroundmanMinigameGridOffsetsForMap */
typedef struct {
    s32 first;
    s32 second;
} GroundmanGridOffsets;

/* GetMaxAndCurHPForCurPETNavi_80010D4 */
typedef struct {
    u32 cur_hp;
    u32 max_hp;
} NaviHp;

/* GetNaviStats203CCE0Addr */
typedef struct {
    u32 product;
    u32 addr;
} NaviStatsAddrResult;

/* GetNaviStatsByte */
typedef struct {
    NaviStats *record;
    u32 value;
} NaviStatsLookup;

/* GetPositiveSignedRNG */
typedef struct {
    u32 value;          /* new seed with the top bit cleared */
    u32 seed_shl1;      /* old seed << 1 */
    u32 seed_sign;      /* old seed >> 31 */
    u32 flag_lhs;       /* SET_FLAGS_ADD left operand (C/V source) */
    u32 flag_rhs;       /* SET_FLAGS_ADD right operand (C/V source) */
} PositiveRngResult;

/* GetRNG */
typedef struct {
    u32 result;   /* new seed */
    u32 shifted;  /* old seed << 1 */
    u32 signBit;  /* old seed >> 31 */
    u32 sum;      /* shifted + signBit, the input to the final flag-setting add */
} RngStep;

/* GetRNGSecondary */
typedef struct {
    u32 new_seed;
    u32 xor_constant;
    u32 old_sign_bit;
} RngStepResult;

/* GetSoulWeaponCursorCameraCoords */
typedef struct {
    u32 x;
    u32 y;
} CursorCameraPos;

/* GetTitleScreenIconCount */
typedef struct { u32 count; u32 bitmask; } TitleScreenIcons;

/* GetTotalChipCount */
typedef struct {
    u32 count;      /* sum of 4 chip-count bytes */
    u32 last_byte;  /* the final byte loaded (leftover in r1) */
} ChipSum;

/* GiveChips */
typedef struct {
    u32 chipsAdded;   /* returned value: chips added, 0 when nothing was given */
    u32 entryField;   /* code letter as passed, or the slot field after the update */
    u32 countField;   /* count as passed, or the second field after the update */
    u32 status;       /* pack call's status on the early path, else chips added */
} GiveChipsResult;

/* InitializeStructsOfObjectType */
typedef struct {
    u32 cursor;        /* r0: array pointer advanced past the last initialized object */
    u32 counter;       /* r1: loop counter as of the final comparison */
    u32 sprite_data;   /* r2: sprite-data byte written to every object */
    u32 object_count;  /* r3: number of objects for this type */
} InitStructsResult;

/* IsCurSubsystemInUse */
typedef struct {
    u32 is_in_use;
    u32 flags_word;
    u32 in_use_bit;
} CurSubsystemResult;

/* PauseBattle */
typedef struct {
    u32 r0;
    u32 r1;
} PauseBattleResult;

/* QueueWordAlignedGFXTransfer */
typedef struct {
    u32 r3;
    u32 flags_lhs;
    u32 flags_rhs;
} GfxQueueResult;

/* ReadMapScriptHalfword */
typedef struct {
    u32 halfword;   /* little-endian 16-bit value, zero-extended */
    u32 low_byte;   /* first byte of the operand */
} MapScriptHalfword;

/* ReadMapScriptWord */
typedef struct {
    u32 word;
    u32 first_byte;
} MapScriptWord;

/* ReadOWPlayerObjectCoords */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
    OWPlayerObject *object;
} OWPlayerCoords;

/* RemoveGivenAliveBattleActorFromList */
typedef struct {
    u32 end_ptr;
    u32 last_value;
} RemoveActorScan;

/* RunTextScriptNaviCustDialog */
typedef struct {
    u32 tile_base;
    u32 dialog_state;
    OverworldNPCObject *text_cursor;
    u32 transfer_size;
    u32 transfer_dest;
} NaviCustDialogResult;

/* SetAIDataUnk0x48Flag */
typedef struct {
    u32 flags;
    AIData *ai_data;
} AIDataFlagsResult;

/* SetAIData_Unk_44_Flag */
typedef struct {
    u32 flags;    /* AI flags after the OR (the original leaves this in r1) */
    u32 ai_data;  /* AIData pointer read from the battle object (left in r3) */
} AIFlagsResult;

/* SetCurPETNaviStatsByte */
typedef struct {
    u32 base;   /* Toolkit->NaviStatsPtr */
    u32 scaled; /* navi index * oNaviStats_Size */
    u8 *entry;  /* base + scaled: address of the navi's stats record */
} NaviStatsSlot;

/* SetCurPETNaviStatsHword */
typedef struct {
    u32 byte_offset;  /* navi stats slot * size of one entry */
    u32 stats_base;   /* Toolkit->NaviStatsPtr */
    u32 entry_addr;   /* stats_base + byte_offset */
} NaviStatsEntryAddr;

/* TakeChips */
struct TakeChipsResult {
    u32 count;   /* new owned count, or empty_value once it hit zero */
    u32 status;  /* TAKE_* code */
    u32 amount;  /* requested amount, handed back unchanged because the lookup
                    may overwrite it */
};

/* TerminateGFXAnim */
typedef struct { u32 r1, r2; } call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim;

/* Terminate_ePalette20097a0_Transform */
typedef struct {
    u32 size;
    Palette20097a0 *slotAddress;
} PaletteSlot;

/* TestPETMenuDataFlag */
typedef struct {
    u32 flagByte;
    u32 base;
    u32 result;
} PetMenuFlagTest;

/* UpdateBattleObjectLinkedList */
typedef struct {
    u32 object;
    BattleObjectsLinkedListSentinel *sentinel;
    BattleObject *prev;
} BattleObjectLink;

/* _object_getPanelDataOffset */
typedef struct {
    PanelData *panelData;       /* panel data address, or 0 when off the grid */
    u32 auxValue;        /* panelY when off the grid, ePanelData base when on it */
    u32 checkedIndex;    /* the zero-based index that was last range-checked */
    u32 flagLhs;         /* operands of the flag-setting ADDS */
    u32 flagRhs;
} PanelDataLookup;

/* addChipsToChipPackOffset_8021b5a */
typedef struct {
    u32 value;   /* new count */
    u32 status;  /* CHIP_ADD_* result */
} ChipPackAddResult;

/* aiAttack_advanceMoveAndCommitPanel_80F4384 */
typedef struct {
    u32 r0;           /* timer after the tick, or the value stored in HitElement; N/Z follow it */
    u32 r1;           /* updateCollisionPanels' r1, or ScratchVar once the move has ended */
    u32 r2;           /* updateCollisionPanels' r2, or the object's flags once the move has ended */
    u32 compareLeft;  /* operands of the last compare, which decides C and V */
    u32 compareRight;
} MoveStepResult_aiAttack_advanceMoveAndCommitPanel_80F4384;

/* aiAttack_checkFrontTargetPanel_8101190 */
typedef struct {
    u32 x;
    u32 y;
} FrontPanel;

/* aiAttack_lookupTargetPanelByMode_8106718 */
typedef struct {
    u32 r0;   /* first lookup */
    u32 r1;   /* second lookup, the value the original returns in r1 */
} ai_lookup_result;

/* aiAttack_lookupTierAttackValue_80EBB34 */
typedef struct {
    u32 value;
    u32 ai_index;
} AttackTierResult;

/* aiAttack_slideTowardFuturePanelTick_80F3FB0 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmpA;
    u32 cmpB;
} object_step_result;

/* aiTrySelectChipFromHand_801336C */
typedef struct {
    u32 ctx4, battleObject, ctx6, ctx7;
    u32 flags_word;
} ChipSelectResult;

/* ai_checkFrontPanelSide */
typedef struct {
    u32 result;     /* 0 = own side, 1 = other side */
    u32 panel_attr; /* panel parameters & PANEL_SIDE_BIT */
    u32 side_bit;   /* compared with own_bit, for the adapter's flag setting */
    u32 own_bit;
    u32 side_mask;  /* PANEL_SIDE_BIT, left in the mask operand */
} FrontPanelCheck;

/* ai_circusmanGetAttackParams */
typedef struct {
    u32 first;
    u32 second;
} CircusmanAttackParams;

/* ai_getAIModeForChipForMapGroup_808D060 */
typedef struct {
    s32 mode_a;   /* returned in r0 */
    s32 mode_b;   /* returned in r1 */
} AIModeChipPair;

/* ai_getAttackBoostAndCycleDefaults */
typedef struct {
    u32 attack_boost_default;
    u32 cycles_default;
} attack_defaults_t;

/* ai_getAttackTimingForDifficulty */
typedef struct {
    u32 first;
    u32 second;
} AttackTiming;

/* ai_getAttackVariant */
typedef struct {
    u32 variant;
    u32 table;
} AttackVariantResult;

/* ai_getCircusManAttackParams */
typedef struct {
    u32 first;
    u32 second;
} CircusManAttackParams;

/* ai_getGridMargins */
typedef struct {
    u32 left;
    u32 right;
    u32 top;
    u32 bottom;
} AiGridMargins;

/* ai_getSpoutManAttackParams */
typedef struct {
    u32 first;
    u32 second;
} SpoutManAttackParams;

/* ai_hopStepUpdate */
typedef struct {
    u32 r1;
    u32 r5;
} hopStepUpdate_result;

/* ai_judgeMan_lookupTierValueWithBonus_80FFAA0 */
typedef struct { u32 value; u32 object; } TierLookupResult;

/* ai_pickRandomOffRowPanelForIndex_8111750 */
typedef struct { u32 r0, r1; } call_ai_pickRandomOffRowPanelFromOffsets_result;

/* battleGetPanelChooseDuration */
typedef struct { u32 duration; u32 object; } ChooseDurationResult;

/* battleObject_advanceAnimTableBy0xFF_8120CC8 */
typedef struct {
    u32 byte;   /* byte read from the table */
    u32 index;  /* index after wrapping */
    u32 tested; /* first byte read; the operand of the original's compare with the end marker */
} anim_table_read_result;

/* battleObject_chipSelectAnimTick_8029C08 */
typedef struct {
    u32 r0, r1;             /* values, used where the matching keep mask is 0 */
    u32 keep_r0, keep_r1;   /* all ones: keep the value the last callee left in the register */
    u32 flag_lhs, flag_rhs; /* operands of the CMP that sets N/Z/C/V on this path */
} ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08;

/* battleObject_collisionProjectRay_8031048 */
typedef struct {
    s32 remainder;  /* returned in r6 */
    s32 quotient;   /* returned in r7 */
} ProjectRayResult;

/* battleObject_computeAIStepForwardDeltaX_8018856 */
typedef struct {
    u32 delta;
    u32 pairSecond;
} AIStepDeltaX;

/* battleObject_findFrontEdgePanel_80BD278 */
typedef struct {
    u32 panelX;
    u32 tableValue;
} FrontEdgeResult;

/* battleObject_findTargetPanelAhead_80B84A4 */
typedef struct {
    u32 x;
    u32 y;
} TargetPanel_battleObject_findTargetPanelAhead_80B84A4;

/* battleObject_getPanelChipByIndexAtPlayerPos_8142B28 */
typedef struct {
    u32 chip;   /* panel chip index (0 when none) */
    u32 r1;     /* value for r1 on return */
} PanelChipLookup;

/* battleObject_initAIChipQueueSlot_80468C6 */
typedef struct {
    Rec_AiChipQueueSlot_entry *entry;   /* address of the initialized slot (returned in r0) */
    u32 offset;  /* index * entry size (returned in r1) */
} AiChipQueueSlot;

/* battleObject_isHitByPanelRectangle_8031570 */
typedef struct {
    u32 hit;        /* r0: 1 if the object is hit, else 0 */
    u32 cross;      /* r2: yb*xa - ya*xb */
    u32 edgeSum;    /* r3: edgeA + edgeB */
    u32 edgeB;      /* r4: stored extent B times dy */
    u32 total;      /* r5: cross + edgeSum */
    u32 dx;         /* r6: xb - xa */
    u32 dy;         /* r7: ya - yb */
} PanelHitRegs_battleObject_isHitByPanelRectangle_8031570;

/* battleObject_performMovementStep_8111A8C */
typedef struct {
    u32 result;   /* collision / flag-update result left for the caller */
    u32 object;   /* the object address as the callees leave it */
} MovementStepResult;

/* battleObject_removeFromNextList_800AA40 */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r4;
} CompactResult;

/* battleObject_setCustomGaugeBarAnimate_801DC06 */
typedef struct {
    u32 r1;       /* value returned in r1 */
    u32 r2;       /* value returned in r2 */
    u32 r3;       /* value returned in r3 */
    u32 flags_a;  /* operands of the subtraction that sets C and V */
    u32 flags_b;
} GaugeAnimResult;

/* battleObject_spawnSibling_80C5590 */
typedef struct {
    u32 r0;
    u32 r1;
    BattleObject *r5;
} spawn_linked_result;

/* battleObject_submenuHandleBPress_8133BB4 */
struct b_submenu_out {
    u32 nz_val; /* pass to SET_FLAGS_NZ */
    u32 r2; SubMenu *r5; u32 r10;
};

/* battleObject_updateShieldOrStatusEffect_813468C */
typedef struct {
    u32 state;              /* new animation state byte (r0) */
    u32 shifted_timer;      /* new timer, shifted into the high nibble (r1) */
    u32 state_offset;       /* offset of the state byte in the object (r2) */
    u32 sprite_table;       /* caller's r4, preserved across the sprite queue call */
    u32 flag_a, flag_b;     /* addends that reproduce the final C and V flags */
} ShieldEffectUpdate;

/* battleObject_updateSpriteAnimIfChanged_801BCD0 */
typedef struct {
    u32 firstValue;   /* first value returned to the caller */
    u32 secondValue;  /* second value returned to the caller */
    u32 flagResult;   /* result whose N and Z match the flags left by the last flag-setting instruction */
} AnimUpdateResult;

/* battle_GetObjectByteAt14_800A9E2 */
typedef struct {
    u32 value;
    BattleState *state_ptr;
} BattleByteResult;

/* battle_SpawnAndInitObjectType3_80C4FFE */
typedef struct {
    u32 init_result;   /* init result, or the caller's first argument when initialization is skipped */
    u32 spawned;       /* the spawned object, or 0 when nothing was spawned */
} SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE;

/* battle_advanceUnk40IfFlagSet_800A6A6 */
typedef struct {
    bool writes_r2;
    u32 r2;
} ChipUseAdvanceResult;

/* battle_aiAttackInit */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} AiAttackInitResult;

/* battle_aiAttackLoadTierParams_80FAF44 */
typedef struct {
    u32 first;
    u32 second;
    u32 third;
} query_results;

/* battle_aiCheckPanelRangeAndDoAttack_8134930 */
typedef struct {
    u32 r2;
    u32 r5;
} AiPanelResult;

/* battle_aiData_resetVersionAndChargeFlags_814E7A4 */
typedef struct {
    u32 r2;
    u32 r3;
    u32 chargeState;
} AiFlagsResult;

/* battle_aiGetVersionedTableEntry_800FE12 */
typedef struct {
    u32 r0;   /* looked-up value */
    u32 r1;   /* AI data pointer (unchanged) */
    u32 r2;   /* version * 2, or difficulty tier for version 4 */
} TableEntryResult;

/* battle_ai_getActorInfo_801595E */
typedef struct {
    u32 actor_type;
    u32 version_variant;
} ActorInfoBytes;

/* battle_alignToRelatedObjectFront */
typedef struct {
    u32 offsetX;   /* signed step toward the object's front */
    u32 panelX;    /* X coordinate of the panel, before the step */
    u32 newX;
} FrontAlignment;

/* battle_attackUpdateOnHitFrame_8111A72 */
typedef struct {
    u32 stepValue;      /* movement step result (the attack-frame mask when no attack ran) */
    u32 objectAddr;     /* the battle object, as returned by the movement step */
    u32 attackVarsAddr; /* the AI attack vars, left unchanged */
} AttackStepResult_battle_attackUpdateOnHitFrame_8111A72;

/* battle_beastOut_uploadSprites_813660C */
typedef struct { u8 *attr0; u32 attr1, attr2; } call_sprite_writeBeastOutOamAttr0_result;

/* battle_beastPwrAtk_addScaledBase_8012642 */
typedef struct {
    u32 base;    /* running damage total before the addition */
    u32 addend;  /* scale * capped multiplier */
    u32 capped;  /* min(damage multiplier, BEAST_OUT_MULTI_MAX) */
    u32 total;   /* base + addend */
} BeastScaledPower;

/* battle_calcRelPosToTarget_803172E */
typedef struct {
    u32 *r0;   /* block address (A_dword_200F3E0) */
    u32 r6;   /* source object pointer, passed through unchanged */
    u32 r7;   /* last value written (next y relative to target) */
} RelPosResult;

/* battle_checkPanelGroupAlliance */
typedef struct {
    u32 r0, r1, r2, r3;     /* output registers */
    u32 cmp_lhs, cmp_rhs;   /* SUBS operands that set C and V on exit */
    u32 nz_result;          /* value whose N and Z are set on exit */
} PanelGroupCheck;

/* battle_chipSelectClampRowSpan_802C490 */
typedef struct {
    u32 start;    /* first column of the span */
    u32 length;   /* end column minus start column, if the span was clamped */
    u32 drawable; /* 1 if there is something to draw, else 0 */
} RowSpan;

/* battle_collisionSetPackedParam */
typedef struct {
    CollisionData *collisionData;  /* the object's collision data */
    u32 highBits;       /* high parameter, shifted into place */
    u32 packed;         /* highBits + low parameter */
} PackedParamResult;

/* battle_comparePhaseToCustCharge */
typedef struct {
    u32 result;     /* r0: 1, -1, 2 or 0 */
    u32 cust_charge;/* r1: CustGaugeChargeLevel as loaded */
    u32 event_count;/* r2: State4EventCount as loaded */
    u32 cmp_lhs;    /* operands of the compare that last set the flags */
    u32 cmp_rhs;
} CustChargeCompare;

/* battle_copyRelatedObjectField34 */
typedef struct {
    u32 word0;
    u32 word1;
    u32 word2;
} Field34;

/* battle_countAdjacentPanelsOfOtherAlliance_800D5F0 */
typedef struct {
    u32 count;
    u32 last_r1; /* value the original leaves in r1 after the last row */
} OtherAlliancePanels;

/* battle_dispatchDestroyEvents_802EF5C */
typedef struct {
    u32 result;
    u32 cmp_lhs;   /* SET_FLAGS_CMP operands for the final flags */
    u32 cmp_rhs;
} DispatchDestroyResult;

/* battle_dpadHoldCountdownTick */
typedef struct { u32 lhs; u32 rhs; } CompareOperands_battle_dpadHoldCountdownTick;

/* battle_findForwardUsableAttackPanel */
typedef struct {
    u32 panel_x;   /* output r0 (0 = success) */
    u32 panel_y;   /* output r1 */
    u32 extra_r2;  /* output r2 – own panel X or callee data */
    BattleObject *self;      /* output r5 – passed through unchanged */
    u32 extra_r3;  /* output r3 - own panel Y or callee data */
} ForwardPanelResult;

/* battle_findMatchingPanelForward */
typedef struct {
    u32 x;
    u32 y;
} PanelPos_battle_findMatchingPanelForward;

/* battle_findPlayer */
typedef struct {
    BattleObject *actor;
    u32 flags_lhs;
    u32 flags_rhs;
} FindPlayerResult;

/* battle_findStateEntryByTagBytes_800AE54 */
typedef struct {
    BattleObject *found;      /* matching battle object address, or 0 */
    u32 remaining;  /* slots left to scan */
    u32 cursor;     /* address of the slot being examined */
} BattleEntryScan;

/* battle_getAIDataVersionFields_81418E4 */
typedef struct {
    u8 field16;
    u8 field15;
    u8 field14;
} AIDataVersionFields;

/* battle_getChargeAttackDuration */
typedef struct { u32 duration; u32 object; } ChargeAttackDuration;

/* battle_getFrontPanelFlagsByAlliance_81124D4 */
typedef struct {
    u32 value;
    u32 mask;
} PanelSideMask;

/* battle_getNaviIdFromActor */
typedef struct {
    u32 naviId;
    u32 r1;
} NaviIdResult;

/* battle_getObjectAllianceTeam_800F49E */
typedef struct {
    u32 team;       /* r0: entry indexed by the object's alliance */
    u32 *table_base; /* r1: base address of the alliance team table */
} AllianceTeamLookup;

/* battle_getParam2RecordPtr */
typedef struct {
    BattleObject *entry;   /* the input value, unchanged */
    u32 record;  /* record address = entry + PARAM2_RECORD_BASE + Param2 * PARAM2_RECORD_SIZE */
} Param2RecordPtrs;

/* battle_getPlayerEmotionPriorityThunk_8015B5C */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_sub_8015BA8_result;

/* battle_getSpecialActorSlotIfAiMatches_80EBB78 */
typedef struct {
    u32 slot;
    u32 version;
} AiMatchResult;

/* battle_getTimerEnableFlag */
typedef struct {
    u32 flag_value;
    u32 table_address;
} TimerEnableRead;

/* battle_initEmotionTableEntry_8046670 */
typedef struct {
    u32 entry_addr;  /* guest address of the initialized entry */
    u32 offset;      /* byte offset of the entry from the table base (original r1 after mul) */
} EmotionEntryResult;

/* battle_installBarrier */
typedef struct {
    u32 counter;        /* the barrier's initial counter value */
    u32 collision_data; /* the object's collision data */
} InstalledBarrier;

/* battle_isAllianceActiveAndAiFlag0x4000_802DD2A */
typedef struct {
    u32 activeAndFlagged;
    u32 selectorOrMask;
} AllianceAiResult;

/* battle_isBattleOver */
typedef struct {
    u32 result;       /* r0: 1 while the battle is running, 0 when it is over */
    u32 lastByte;     /* r1: the last byte the original loaded and tested */
    BattleState *battleState;  /* r3: battle state pointer from the toolkit */
} BattleOverResult;

/* battle_isCustGaugeFull_800A21C */
typedef struct {
    u32 isFull;
    u32 gaugeValue;
} cust_gauge_check;

/* battle_isPaused */
typedef struct {
    u32 paused;             /* BattlePaused byte of the game state: nonzero while paused */
    GameState *game_state;  /* current game state, handed back to the caller */
} BattlePauseQuery;

/* battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 */
typedef struct {
    u32 blocked;
    u32 secondary;
} PauseFlagCheckResult;

/* battle_killObjectWithDependents */
typedef struct {
    u32 script_offset;   /* final r0: the AI script offset */
    u32 r3;              /* final r3 */
    u32 cmp_lhs;         /* SET_FLAGS_CMP(cmp_lhs, cmp_rhs) gives the final C and V */
    u32 cmp_rhs;
    u32 flag_source;     /* SET_FLAGS_NZ(flag_source) gives the final N and Z */
} KillResult;

/* battle_networkInvert */
typedef struct {
    u32 result;       /* r0: value ^ player side */
    BattleState *battle_state; /* r1: pointer to the battle state */
    u32 player_side;  /* r2: player side byte, zero-extended */
} InvertResult;

/* battle_objectDestroyBlinkStep */
typedef struct {
    u32 state;  /* one of the BLINK_* values */
    u32 mask;   /* flag mask that the caller gets back alongside the state */
} BlinkResult_battle_objectDestroyBlinkStep;

/* battle_orderPairByAllianceFlip */
typedef struct {
    u32 first;
    u32 second;
} OrderedPair;

/* battle_pickElementAndBias_81209DC */
typedef struct {
    u32 r0;
    u32 r1;
} RollResult;

/* battle_preUpdateAndGetPlayerObject_80103EC */
typedef struct {
    BattleObject *object; u32 aux_2, kept_1, kept_2, kept_3;
} PlayerLookupResult;

/* battle_randTierFromParam1Table_81167D2 */
typedef struct { u32 value; u32 r7; } Sub_81167D2_Result;

/* battle_scanForwardColumnTargets */
typedef struct {
    u32 count;    /* number of panel positions written to the list */
    u32 leftover; /* value the original leaves in r1 */
} ColumnScanResult_battle_scanForwardColumnTargets;

/* battle_setFlags */
typedef struct {
    BattleState *battleState;
    u32 flags;
} BattleFlagsResult;

/* battle_setObjectFlag10Param24 */
typedef struct {
    u32 out_first;
    u32 out_second;
} SpawnFlag10Result_battle_setObjectFlag10Param24;

/* battle_setOwnedSlotValues_801DCCC */
typedef struct {
    u32 notFound;   /* 0 if the owner's slot was updated, 1 if it has none */
    u32 activeMask; /* the flag bit tested, left behind in r1 */
    u32 slot;       /* matching slot, or the end of the table */
    u32 slotsLeft;  /* slots from the match to the end, 0 if none matched */
} SetSlotResult;

/* battle_snapToRelatedObjectPanel */
typedef struct {
    u32 offsetX; /* X shift applied to the object */
    u32 baseX;   /* X of the panel position, before the shift */
    u32 x;       /* final X */
} SnapResult;

/* battle_spawnExtraVarsObject */
typedef struct {
    u32 r1;
    u32 r2;
} spawn_extra_regs;

/* battle_spawnLinkedType14 */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} SpawnLinkedType14Result;

/* battle_spawnObject9F */
typedef struct {
    u32 object;   /* spawned object, or 0 if there was no free slot */
    u32 out1;     /* values left in r1-r3: they differ if the spawn failed */
    u32 out2;
    u32 out3;
    u32 parent;   /* the spawner, which the allocation call overwrites in r5 */
} SpawnObject9FResult;

/* battle_spawnObjectWithAlliance */
typedef struct {
    u32 r1, r2, r3;
    BattleObject *parent;
} SpawnWithAllianceResult;

/* battle_spawnOwnedObject54 */
typedef struct {
    BattleObject *r0; u32 r1, r2, r3; BattleObject *r5;
} SpawnOwnedResult;

/* battle_spawnType13LinkedCopy */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} LinkedCopyRegs;

/* battle_syncFromRelatedAndAdvanceYZ */
typedef struct {
    u32 newZ;      /* incremented Z16, before truncation to 16 bits */
    u32 relatedY;  /* Y word copied from the related object */
    u32 relatedZ;  /* Z word copied from the related object */
} SyncResult_battle_syncFromRelatedAndAdvanceYZ;

/* battle_updateEStructSprites_80465F8 */
typedef struct {
    u32 r0, r1;
} EStructLastValues;

/* battle_updateTimedCollisionSpawner */
typedef struct {
    u32 value;
    u32 cmp_lhs;   /* C and V come from cmp_lhs - cmp_rhs */
    u32 cmp_rhs;
    u32 nz_value;  /* N and Z come from this value */
} SpawnerResult;

/* bitmapRevealStep_8046356 */
struct bitmap_reveal_result {
    u32 incoming_plus_one;   /* incoming value + 1, handed back to the caller */
    u32 packed_position;     /* new packed bit position */
    u32 state_base;          /* address of the reveal state block */
    u32 one;                 /* constant 1 (sets N and Z clear) */
    u32 step_counter;        /* counter after this step */
    u32 bit_offset;          /* bit offset within the first word */
    u32 column_factor;       /* constant 14 */
};

/* busterBugChargeShotDamageCalcHappensHere_8011A7E */
typedef struct {
    u32 result;
    /* operands of the last compare on the path taken; callers see its C and V */
    u32 cmp_lhs;
    u32 cmp_rhs;
} ChargeShotSetup;

/* cameraProjectObject_8003694 */
typedef struct {
    u32 screen_x;
    u32 screen_y;
    u32 visible;       /* 1 if inside viewport, 0 otherwise */
    u32 depth_raw;     /* before +DRAW_Z_OFFSET, for flag setting */
    u32 depth_final;   /* depth_raw + DRAW_Z_OFFSET */
} ProjectionResult;

/* camera_shouldApplyBgScrollToBothLayerPairs_80269E2 */
typedef struct {
    u32 allowed;
    u8 cmp_lhs;
    u8 cmp_rhs;
} ChipSelectCheck;

/* chatbox_getCursorBlinkState_8031B7C */
typedef struct {
    u32 blink_state;   /* r0 */
    u32 state_base;    /* r5 */
} ChatboxBlinkResult;

/* chatbox_reclaimFreeListTail_803C0BE */
typedef struct {
    u32 last_cell;
    u32 list_address;
} ChatboxTailResult;

/* chatbox_selectCompTextByMap_8040730 */
typedef struct {
    u32 text;      /* r0: the selected LZ77-compressed text script pointer */
    u32 slotTable; /* r3 before the final index is added, kept for the flags */
    u32 slotOffset;/* r2 as the original leaves it: 4 * oGameState_ChatboxMessageSlot */
    u32 *slotPtr;   /* r3 as the original leaves it: &table[Unk_08] */
} CompTextLookup;

/* chatbox_selectCompTextByMap_8040794 */
typedef struct {
    u32 comp_text;
    u32 game_progress;
    u32 slot_addr;
} CompTextLookup_chatbox_selectCompTextByMap_8040794;

/* chatbox_selectCompTextByMap_80407C8 */
typedef struct {
    u32 text;        /* *const LZ77Compressed<TextScriptArchive> for this map */
    u32 slotAddress; /* guest address of the table slot holding the pointer */
} CompTextSelection;

/* chatbox_stepIfGatesOpen_804C11C */
typedef struct { u32 lastValue; u32 naviState; } ChatboxGateResult;

/* chipTrader_gatherFlaggedChips_804BDB4 */
typedef struct {
    u32 found;       /* entries written to the buffer */
    u32 listLength;  /* records in the source list, excluding the 0 terminator */
} CollectChipsResult;

/* chip_SelectNameTextTable_8027D10 */
typedef struct {
    u32 text_table;
    u32 index;
} NameTextTableSelection;

/* convertBattleObjectXYToPanelXY_800E24C */
typedef struct {
    u32 panel_x;
    u32 panel_y;
} PanelXY_convertBattleObjectXYToPanelXY_800E24C;

/* countMatchingRun_800C84A */
typedef struct {
    u32 count;
    u32 shared_byte;
} MatchRun;

/* dirOffsetFromAlliance_800F9DE */
typedef struct { u32 dy; u32 dx; } DirOffset;

/* eStruct200A008_getBattleResult */
typedef struct {
    u32 result;
    u32 objectEndAddr;
} BattleResultRead;

/* eStruct200BC30_getJumpOffset00 */
typedef struct {
    u32 offset_byte;
    u32 table_base;
} JumpOffsetResult;

/* eStruct2035280_SetRequestBits_801BECC */
typedef struct {
    u32 base;   /* r1: address of eStruct2035280 */
    u32 bits;   /* r2: request word after the OR */
} SetRequestBitsResult;

/* encryption_80070e6 */
typedef struct {
    u32 r0;
    u32 flags;
} Encryption80070eResult;

/* encryption_bugfrags_8006fd0 */
typedef struct {
    u32 decoded_frags;   /* decoded protected bugfrags (final compare, left side) */
    u32 expected_frags;  /* expected value from the toolkit (final compare, right side) */
    u32 mismatch;        /* 1 if they differ, else 0 */
} BugfragCheck;

/* encryption_testPack_8006e84 */
typedef struct {
    u32 return_value;  /* value returned to the caller after the call */
    u32 flag_result;   /* value whose N/Z flags the adapter sets: 0 = match, 1 = mismatch */
} PackByteCheck;

/* enemy_getStruct2 */
typedef struct {
    u32 r0;   /* address of the version record */
    u32 r3;   /* record size, left in r3 by the original */
} Struct2Lookup;

/* flags_clearBits_eStruct2035280_801BED6 */
typedef struct {
    u32 struct_addr;
    u32 new_flags;
} FlagsClearResult;

/* gameState_getProtectedBugfrags_803D0F4 */
typedef struct {
    u32 bugfrags;   /* protected bugfrags count, or 0 if encryption is active */
    u32 state_ptr;  /* game-state pointer (unchanged on the 0 path) */
} BugfragsCheck;

/* getBattleArmPositionMaybe_8018810 */
typedef struct {
    u32 x;         /* horizontal offset, mirrored to match the facing direction */
    u32 y;         /* vertical offset */
    u32 direction; /* flip direction applied to x */
} ArmPosition_getBattleArmPositionMaybe_8018810;

/* getBattleHandAddr_8010018 */
struct BattleHandAddr {
    u32 entry_address;   /* address of the battle hand entry */
    u32 table_base;      /* start of the battle hand table */
};

/* getChip8021DA8 */
typedef struct {
    u32 addr;    /* r0: address of the chip entry */
    u32 base;    /* r1: start of the chip data array */
    u32 stride;  /* r2: bytes per chip entry */
    u32 offset;  /* first operand of the final add (sets C and V) */
} ChipDataPtr;

/* getCurChipInBattleHand_8010004 */
typedef struct {
    u32 hand;     /* hand block address (r2) */
    u32 offset;   /* byte offset of the chip entry, 2 * count + 2 (r1) */
    u32 doubled;  /* 2 * count, the operand of the final add (sets flags) */
    u16 chip;     /* chip entry read from the hand (r0) */
} CurChipLookup;

/* getEntryPtr_2036120_1D0_802E070 */
typedef struct {
    u32 product;  /* index * ENTRY_STRIDE, the first ADD operand */
    u32 sum;      /* product + table base: the entry address */
} EntrySlotAddr;

/* getFlaggedSubId */
typedef struct { u32 sub_id; u32 object; } FlaggedSubIdResult;

/* getMysteryDataRewards */
typedef struct {
    u32 r0;
    u32 r1;
} MysteryDataRewards;

/* getNextEntryAddress_800AAAE */
typedef struct {
    u32 entry_address;
    u32 table_base;
} NextEntryAddress;

/* getOffsetToQuantityOfChipCodeMaybe_8021c7c */
typedef struct {
    u8 *entry_address;
    u32 chip_id;
    u32 code_index;
} ChipCodeLookup;

/* getSpawnTablePos */
typedef struct {
    u32 x;
    u32 y;
} SpawnPos;

/* getStructFrom2008450 */
typedef struct {
    u32 flagByte;   /* first byte of the entry */
    u32 address;    /* address of the entry */
    u32 offset;     /* byte offset of the entry from the array base */
} StructEntryLookup;

/* getTable2036720EntryFields_802CE78 */
typedef struct {
    u32 hw_00;    /* halfword at +0x00 */
    u32 word_04;  /* word at +0x04 */
    u32 hw_02;    /* halfword at +0x02 */
    u32 word_08;  /* word at +0x08 */
} TableEntryFields;

/* get_groundmanMinigameMapId */
typedef struct {
    u32 map_id;     /* map group/number of the current minigame stage */
    u16 *map_table;  /* address of the map ID table (the original leaves it in r1) */
    u32 index;      /* stage index, needed for the flags of the original's index * 2 */
} GroundmanMapLookup;

/* goldMysteryData_GetEntryDataIfIdMatches_809FE44 */
typedef struct {
    u32 r3;
    Rec_extract_gold_output_entry_addr *r4;
} GoldMysteryLookup;

/* groundmanMinigame_getEntryFlagPair_8143B5E */
typedef struct {
    u32 first;
    u32 second;
} EntryFlagPair;

/* highlightPanelIfSomeCondition_8109660 */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} PanelListRegs;

/* ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486 */
typedef struct {
    BattleObject *actor;   /* r0: battle actor whose collision is on the panel, or 0 */
    u32 r1;      /* r1 as the original leaves it */
    u32 slot;    /* r3: list slot reached, or r3 as left by object_getPanelParameters
                  * when the panel flag test fails */
} PanelActorSearch;

/* initMinigameEffect_8003a64 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 add_lhs;
    u32 add_rhs;
} MinigameEffectResult;

/* initWorkArea5_80468BA */
typedef struct {
    u32 first, second, third, fourth;
    bool n, z, c, v;
} work_area_init_result;

/* internet_tickAlertSoundTimer */
typedef struct {
    u32 r2;
    S2011E30 *r5;
} TimerTickResult_internet_tickAlertSoundTimer;

/* list_tryAddUniqueEntry_800AA1A */
typedef struct {
    u32 stored;
    u32 lastWord;
} UniqueAddResult;

/* lookupMapEntryPair_80A54A4 */
typedef struct {
    Rec_setup_sprite_from_map_table *first_entry;
    Rec_setup_sprite_from_map_entry *second_entry;
} MapEntryPair;

/* markBattleObjCurDone_803ABDC */
typedef struct {
    u32 doneState;
    u32 flagOperandA;
    u32 flagOperandB;
} CurDoneResult;

/* math_getPolarVector */
typedef struct {
    u32 cosOut;        /* (cos * scale) >> 8 */
    u32 negSinOut;     /* (-sin * scale) >> 8 */
    u32 negSinProduct; /* -sin * scale, unshifted */
    u32 cosProduct;    /* cos * scale, unshifted */
} PolarVector;

/* math_pointCrossHalfPlaneTest_8031594 */
struct HalfPlaneTest {
    u32 inside;      /* 1 if the signed sum is negative, else 0 */
    u32 cross;       /* line_q*line_r - line_p*line_s */
    u32 dot;         /* x*(line_s - line_r) + y*(line_p - line_q) */
    u32 y_term;      /* y*(line_p - line_q) */
    u32 span_s_r;    /* line_s - line_r */
    u32 span_p_q;    /* line_p - line_q */
};

/* math_pointLeftOfLineTest_80315DC */
typedef struct {
    u32 leftOfLine;  /* 1 if the point lies left of the line, else 0 */
    u32 cross;       /* y1*x1 - y2*x2 */
    u32 dotTerm;     /* px*dx + py*dy */
    u32 pyDy;        /* py*dy, the last product computed */
    u32 dx;          /* x2 - x1 */
    u32 dy;          /* y2 - y1 */
} PointLineTest;

/* menuClearElementSelection */
typedef struct {
    u32 selection;      /* r0 on return: always MENU_ELEMENT_NONE */
    u32 nzValue;        /* value whose N/Z flags the function leaves behind */
    u32 carryOverflow;  /* x such that x + x produces the C/V flags left behind */
} ClearSelectionResult;

/* menu_adjustCursorOrValue_811F7F8 */
typedef struct {
    u32 moved;      /* 0xFF if the cursor or the scroll position changed, else 0 */
    u32 paged;      /* 1 if L or R was used to page */
    u32 cursor;
    u32 scroll;
    u32 lastRow;    /* index of the bottom visible row */
    u32 wrap;       /* mode argument without the mute bit */
} MenuCursorResult;

/* menu_getTableEntryForStateIndex_811A268 */
typedef struct {
    u16 first_half;   /* -> r0 */
    u8 second_byte;   /* -> r1 */
    u8 third_byte;    /* -> r2 */
} MenuTableEntry;

/* npc_clearAllBusyFlags_809F68C */
typedef struct {
    u32 r1;   /* constant 1 mask used by the BIC */
    u32 r2;   /* one-past-the-end pointer of the NPC object array */
    u32 r3;   /* cursor value when the loop exited */
} Sub809F68C_Result;

/* npc_clearOverworldNpcStateWord_8004702 */
typedef struct {
    u32 count;            /* number of slots visited */
    u32 lastSlotBaseAddr; /* address of the last slot's base (slot + 0xA0) */
    u32 storedValue;      /* value written into each active word */
    u32 tableEnd;         /* address just past the last slot */
} NpcResetResult;

/* object_breakPanel */
typedef struct {
    u32 r0;   /* value of R0 on return */
    u32 r2;   /* value of R2 on return (differs by path) */
} PanelBreakResult;

/* object_checkPanelParameters */
typedef struct {
    u32 result;      /* value returned to the caller */
    u32 cmp_lhs;     /* CMP operands that give the final C and V */
    u32 cmp_rhs;
    u32 panel_aux;   /* the callee's second result, passed back unchanged */
} PanelCheckResult_object_checkPanelParameters;

/* object_clearFlag */
typedef struct {
    u32 collision_data;
    u32 flags;
} ObjectFlagsResult;

/* object_clearFlag2 */
typedef struct {
    u32 collisionData;
    u32 flags;
} FlagUpdate;

/* object_collectOpenPanelOffsets */
typedef struct {
    u32 count; /* number of panels listed */
    u32 r1;    /* value the original leaves in r1 */
} OpenPanelList;

/* object_crackPanel */
typedef struct {
    u32 changed;  /* 1 if the panel was cracked or broken */
    u32 r1, r2;   /* values the original leaves in r1 and r2 */
} CrackPanelResult;

/* object_crackPanelDup1 */
typedef struct {
    u32 changed;
    u32 r1;
    u32 r2;
} CrackPanelResult_object_crackPanelDup1;

/* object_createCollisionData */
typedef struct {
    CollisionData *data;               /* new collision data, or 0 if every slot is taken */
    u32 r1;                 /* value the original leaves in r1 */
    u32 active;             /* active-slot bitfield, left in r2 */
    u32 bitfield_addr;      /* address of that bitfield, left in r3 */
    u32 cmp_lhs, cmp_rhs;   /* comparison giving the final C and V flags */
} CollisionAlloc;

/* object_getCoordinatesForPanels */
typedef struct {
    u32 x;        /* final X in 16.16 fixed point (r0) */
    u32 y;        /* final Y in 16.16 fixed point (r1) */
    u32 yOffset;  /* scaled row before the origin is added; the flags come from its ADD */
} PanelPos_object_getCoordinatesForPanels;

/* object_getEnemyDirection */
typedef struct {
    u32 direction;  /* facing step: +1 or -1 (as u32) */
    u32 operand;    /* value the flags are computed from (0 - operand) */
} DirectionResult;

/* object_getEnemyPlayerPanels */
typedef struct {
    u32 panelX;   /* r0 */
    u32 panelY;   /* r1 */
    u32 r5;       /* battle object pointer after the call */
} EnemyPanelResult;

/* object_getFirstPanelInDirectionFiltered */
typedef struct {
    u32 panelX;          /* column of the first matching panel, or 0 if none */
    u32 panelY;          /* row searched, handed back unchanged */
    u32 requiredFlags;   /* panel filter, handed back unchanged */
    u32 forbiddenFlags;  /* panel filter, handed back unchanged */
    u32 flagValue;       /* value the N/Z flags reflect: the last panel check, or 0 */
} PanelSearch_object_getFirstPanelInDirectionFiltered;

/* object_getFlip */
typedef struct {
    u32 flipped;   /* alliance ^ direction flip */
    u32 direction; /* raw DirectionFlip byte */
} ObjectFlip;

/* object_getFrontDirection */
typedef struct {
    u32 facing_multiplier; /* -(side_flip_bits * 2 - 1): +1 or -1 */
    u32 direction_flip;    /* DirectionFlip byte as loaded */
    u32 pre_negation;      /* value that was negated; N/Z/C/V come from 0 - pre_negation */
} FrontDirection;

/* object_getPanelParameters */
typedef struct {
    u32 flags;
    u32 extra;
} PanelLookup_object_getPanelParameters;

/* object_getPanelsInColumnFiltered */
typedef struct {
    u32 count;
    u32 last_row_value;
} PanelColumnScan;

/* object_getTableEntry_801A0BA */
typedef struct {
    u32 entry;
    u32 offset;
    u32 table;
} TableEntryLookup;

/* object_highlightPanel */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzSource;
} highlight_result;

/* object_isCurrentPanelValid */
typedef struct { u32 resultX, resultY; bool z, n, c, v; } call_object_isValidPanel_result_object_isCurrentPanelValid;

/* object_removePanelReserve */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 cmp_a;   /* CMP operands whose C and V flags match the original's */
    u32 cmp_b;
} RemovePanelReserveResult;

/* object_reservePanel */
typedef struct {
    u32 result;
    u32 object_flags;
    u32 panel_flags_or_reserver;
} reserve_panel_result;

/* object_resolveTableEntryByIndex_8134538 */
typedef struct {
    u32 value_a; SubMenu *value_b; u32 value_c, value_d;
} object_resolve_regs;

/* object_setAnimation */
typedef struct {
    u32 animCopyMarker;
    u32 nameId;
} SetAnimationResult;

/* object_setFlag1 */
typedef struct {
    CollisionData *collisionData;
    u32 flags;
} SetFlagResult;

/* object_setFlag2 */
typedef struct {
    CollisionData *collisionData;
    u32 flags2;
} ObjectFlags2Update;

/* object_setupCollisionData */
typedef struct {
    u32 status;        /* object_applySelfCollision_8019F44 exit value */
    u32 status_arg;    /* object_applySelfCollision_8019F44 exit value */
    u64 damage_state;  /* object_applySelfCollision_8019F44 exit value */
} CollisionSetupResult;

/* object_spawnDimmingCollisionRegion */
typedef struct {
    ObjectHeader *region;  /* region object, or NULL if the spawn failed */
    u32 aux1;              /* new flags byte if flagged, else the callee's aux1 */
    u32 aux2;              /* OBJECT_FLAG_UPDATE_DURING_TIMESTOP if flagged, else the callee's aux2 */
    u32 cmp;               /* value the original's last flag-setting compare or orr saw:
                              0 when no region, otherwise the new flags byte */
} DimmingRegionResult;

/* object_spawnEffect0AndFreeSelf */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_object_spawnEffect0AndFreeSelf;

/* object_subtractHP */
typedef struct {
    u32 old_hp;
    u32 new_hp;
} HPSubtractResult;

/* object_thundercloudNextPanelStep */
typedef struct {
    u32 panel_x;
    u32 panel_y;
} PanelPos_object_thundercloudNextPanelStep;

/* object_updatePoisonPanelStatus_801A186 */
typedef struct {
    bool set_r2;   /* true: adapter writes r2 = r2_value */
    u32 r2_value;
} PoisonPanelResult;

/* object_updateSprite */
struct updateSprite_out {
    u32 r0;
    u32 r1;
    u32 zn_operand;
};

/* object_updateSpriteTimestop */
typedef struct {
    u32 status;
    u32 detail;
    u32 nz_source;
} TimestopResult;

/* object_waitTimerThenFree */
typedef struct {
    u32 return_value;
    u32 cv_lhs;
    u32 cv_rhs;
    u32 nz_value;
} WaitTimerResult_object_waitTimerThenFree;

/* overworldObject_withinBoxCheck_signed_80011D6 */
typedef struct {
    u32 inside;   /* 1 if the object lies in the box, else 0 */
    u32 extent;   /* size << 1 (the original leaves this in r2) */
} BoxCheckResult;

/* owMap_getHotspotBoundaryForMapGroup_80A5724 */
typedef struct {
    u32 first;
    u32 second;
} HotspotBoundary;

/* owPlayer_isBusyOrCutsceneActive_809E462 */
typedef struct {
    GameState *game_state;
    u8 busy;
} OwBusyQuery;

/* owPlayer_isMoving_809DFA0 */
typedef struct {
    bool moving;
    u32 lastCur;
    u32 lastNext;
} MovingCheck;

/* ow_checkPlayerPosChanged_8090308 */
typedef struct {
    u32 differs;            /* 1 if the player's coords differ from the stored pair */
    u32 storedX, storedY;   /* the pair kept in the player object (NextX, NextY) */
} PlayerCoordsCheck;

/* ow_computeAdjacentPointForObject_8084258 */
typedef struct {
    u32 x;
    u32 y;
} OffsetPoint_ow_computeAdjacentPointForObject_8084258;

/* ow_getPlayerPosition */
typedef struct { u32 x, y, z; } PlayerPos;

/* pack_addAllFolderChipsToPack */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 last_count;
} pack_all_folder_result;

/* pack_addChipByIdSetLibraryFlag_8021B2A */
typedef struct {
    u32 result;   /* number of chips added (0 when nothing was requested) */
    u32 outcome;  /* outcome reported by the pack-add call, or the search item */
    u32 count;    /* chips requested */
    u32 status;   /* status left by the last call made */
} PackAddResult;

/* pet_getCurNaviStatusPair_800A506 */
struct navi_status_pair {
    u32 low;          /* first stat byte */
    u32 high;         /* second stat byte */
    u32 battle_mode;  /* GetBattleMode result, used for the C/V flags */
};

/* playCertainMapMusicBasedOnEventByte_8036e44 */
typedef struct {
    u32 mapGroup;
    u32 mapNumber;
} MapIds;

/* projectObjectToScreen_800362C */
typedef struct {
    u32 x;       /* r0: screen x, or the 0xA0 fallback when clipped */
    u32 y;       /* r1: screen y, or the 0x50 fallback when clipped */
    u32 visible; /* r2: 1 if the point is on screen, 0 if clipped */
    u32 camera;  /* r3: camera pointer, which the original leaves behind */
} ScreenProjection;

/* reqBBS_addBBSMessage_813e5dc */
typedef struct {
    u32 writeIndex; /* r0: the board's write index after the append */
    u32 indexTable; /* r1: base of the per-board write indexes */
    u32 messageLog; /* r2: this board's 64 entries in the message log */
} BbsAddResult;

/* reqBBS_clearFlag_8140A0C */
typedef struct {
    u32 r1;   /* r1 as left by ClearEventFlagFromImmediate */
    u32 r3;   /* final r3: destination halfword offset */
} BbsClearResult;

/* reqBBS_getRequestBBSRank */
struct ReqBBSRankResult {
    u32 rank;            /* the rank byte */
    u32 rankFieldOffset; /* where the rank byte sits in the GUI work area */
};

/* selectChipTraderRewardList_804BFF0 */
typedef struct {
    u32 first;
    u32 second;
} ChipTraderRewardLists;

/* selectVirusOrNaviNamesAndWhich_800EC56 */
typedef struct {
    u32 textScript;
    u32 chipIndex;
} ChipNameSelection;

/* setFieldBattleObject_800F614 */
struct BattleSlotResult {
    u32 address;          /* slot base pointer */
    u32 displaced_object; /* object pushed out of the slot, or 0 */
    u32 spare_value;      /* main slot: old second entry; sub slot: slot offset */
    u32 pre_add;          /* value before the final address add (for C/V flags) */
};

/* setFieldsInThreeTableEntries_811980C */
typedef struct {
    u32 r0;
    u32 cmp_lhs;
    u32 cmp_rhs;
} SetFieldsResult;

/* setUnkFieldOfChipCodeInChipPack_81376b8 */
typedef struct {
    u32 doubled_index;
    u32 counter_addr;
} ChipPackUpdate;

/* snakearm_getPanelParamAndNext */
typedef struct { u32 column; u32 row; } call_sub_8114C90_result;

/* soundStartChannel_814F44C */
struct SoundChanResult {
    u32 trigger_addr; /* address of the last byte written (the trigger/consecutive register) */
    u32 add_a;        /* SET_FLAGS_ADD operands that reproduce the original exit flags        */
    u32 add_b;
};

/* spawnIllusionObject_80E33FA */
typedef struct {
    u32 r0, r1, r2, r3; BattleObject *r5;
} illusion_spawn_result;

/* spawnThunderboltObject_80C7D50 */
typedef struct {
    u32 object_address;
    u32 flag_mask;
    u32 header_flags;
    u32 alliance;
    BattleObject *source_address;
    u32 condition_value;
} thunderbolt_spawn_result;

/* split9BitsFromBitfield_8021AE0 */
typedef struct {
    u32 low;
    u32 high;
} Bitfield9Split;

/* sprite_clearFinalPalette */
typedef struct {
    u8 masked;   /* low-nibble result  (-> N, Z) */
    u8 shifted;  /* type nibble << 4   (-> C, V) */
} SpritePaletteInfo;

/* sprite_disableAlpha */
typedef struct {
    u32 offset;   /* high nibble of the type/offset byte, scaled to bytes (16-byte steps) */
    u32 sprite;   /* object base + offset: address of the sprite block */
    u32 flags;    /* sprite flags with the alpha bits cleared */
} SpriteAlphaResult;

/* sprite_forceWhitePalette */
typedef struct {
    u32 attr;        /* new OamAttributes byte value (r0) */
    u32 palette;     /* palette bits written into the attribute (r1) */
    u32 mask;        /* palette field cleared before the write (r2) */
    ObjectSprite *sprite;      /* address of the object's sprite data (r3) */
    u32 sprite_base; /* left operand of the ADDS that formed sprite (C/V come from it) */
} FinalPaletteResult;

/* sprite_getCoordinates */
typedef struct {
    Rec_SpriteCoords_base *base; /* r3 */
    s32 x;    /* r0 */
    s32 y;    /* r1 */
} SpriteCoords;

/* sprite_getFrameParameters */
struct sprite_frame_params_sprite_getFrameParameters {
    u32 attr_flags;
    u32 anim_frame_duration;
    u32 anim_index;
    ObjectSprite *sprite;
};

/* sprite_getMosaicScalingParameters */
typedef struct {
    u32 scalingParam;
    u32 spriteFlags;
} MosaicScalingResult;

/* sprite_getUnk0x2c */
typedef struct {
    u32 scriptParam;   /* script parameter of the object's sprite */
    u32 spriteOffset;  /* sprite offset: operand of the address add, for the carry flag */
} SpriteScriptParam;

/* sprite_hasShadow */
typedef struct {
    u32 flags;   /* new SpriteFlags2 value, the result of the final bit operation */
    u32 mask;    /* last mask used, the no-shadow bit */
    u32 sprite;  /* address of the sprite struct */
    u32 offset;  /* masked sprite offset that was added to the object address */
} ShadowFlagResult;

/* sprite_noShadow */
typedef struct {
    u32 flags;                 /* new SpriteFlags2 value, returned in R0 */
    ObjectSprite *sprite;      /* sprite block, returned in R3 */
    u32 spriteBlockOffset;     /* SpriteOffset high nibble * 16: the ADDS addend and its flags */
    u32 resultFlag;            /* value returned in R1 (always 1) */
} SpriteNoShadowResult;

/* sprite_queueHpGaugeEntry */
typedef struct {
    u32 r2;
    u32 r3;
} HpGaugeLeftovers;

/* sprite_removeShadow */
typedef struct {
    ObjectSprite *sprite;  /* the sprite block */
    u32 offset;            /* masked sprite offset, added to the object address */
    u32 flags;             /* new SpriteFlags2 value */
    u32 last_mask;         /* last shadow mask applied */
} ShadowClearResult;

/* sprite_setAffineTransform_802FE7A */
typedef struct {
    u32 entry;        /* address of entry `index` (-> r0) */
    u32 table_index;  /* tag << 1 (-> r2) */
    u32 scale_y;      /* second scale, raw_y >> 2 (-> r3) */
    u32 result;       /* final product >> 4 (sets N and Z) */
    bool carry;       /* C of that LSR #4: bit 3 of the final product */
} AffineSetup;

/* sprite_setAlpha */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 alphaMinus16;   /* alpha - 0x10: the operand the original's NEG set C and V from */
} SpriteAlphaResult_sprite_setAlpha;

/* sprite_setCoordinates */
typedef struct {
    u32 block;   /* sprite base + aligned sub-block offset (the new r3) */
    u32 offset;  /* aligned sub-block offset before the base is added */
} SpriteBlock;

/* sprite_setStructHalfwordPairOnThree_8117084 */
typedef struct {
    u32 r0;
    u32 cmp_lhs;
    u32 cmp_rhs;
} SetHalfwordsResult;

/* sprite_setSubEntryPaletteBank_800304A */
typedef struct {
    u32 offset_mask;
    u32 flag_a;
    u32 flag_b;
    u32 sub_entry_addr;
} PaletteBankResult;

/* sprite_setUnk0x2c */
typedef struct {
    u32 sprite_addr;
    u32 sprite_offset;
} SpriteSlot;

/* sprite_zeroColorShader */
typedef struct {
    u32 sum;   /* sprite block address */
    u32 lhs;   /* sprite offset, first addend for C/V */
    u32 rhs;   /* object address, second addend for C/V */
} ShaderSlot;

/* streamReadNextByte_814E7C0 */
typedef struct {
    u8 *cursor;
    u32 byte;
} StreamByte;

/* sub_3006428 */
typedef struct {
    u32 at_or_above;   /* 1 if value >= threshold (signed), else 0 */
    u32 threshold;     /* the byte read from memory */
} ThresholdCompare;

/* sub_8000E28 */
typedef struct {
    u32 value;      /* word at +0x18 of the struct */
    S2001c04 *structPtr;  /* address of the S2001c04 struct */
} S2001c04Read;

/* sub_800A8D4 */
typedef struct {
    u32 r0;   /* table entry: the value returned to the caller */
    u32 r1;   /* table base address (the original leaves it in r1) */
} navi_table_result;

/* sub_800D668 */
typedef struct {
    u32 result;
    u32 r3;
    u32 flag_a;
    u32 flag_b;
} PanelScanResult_sub_800D668;

/* sub_801092C */
typedef struct { u32 r4, r5; } call_sub_8010940_result;

/* sub_801632C */
typedef struct {
    u32 count;      /* number of positions written to the output buffer */
    u32 slotsSeen;  /* loop index at exit (left in r1) */
    u32 lastPanelY; /* left in r2: Y of the last object found, else the table address */
} PanelList;

/* sub_80E0D98 */
typedef struct {
    u32 object;     /* new type-4 object, or 0 if none could be spawned */
    u32 r1, r2;
    u32 flag_value; /* last value that set N/Z; C and V end up clear */
} SpawnChildResult_sub_80E0D98;

/* sub_80E2ACA */
typedef struct {
    BattleObject *object;        /* spawned object, 0 if the spawn failed */
    u32 r1;            /* panel X, or the copied alliance/flip halfword on success */
    u32 panelY;
    u32 relatedObject;
    BattleObject *parent;
} SpawnAtPanelResult;

/* sub_80F71E0 */
typedef struct {
    u32 picked;
    u32 battle_object;
    AIAttackVars *ai_vars;
} attack_pick_result;

/* sub_80F9E6C */
typedef struct { u32 value; u32 object; } flag_adjusted_value_sub_80F9E6C;

/* sub_80FB886 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
} PanelPickResult_sub_80FB886;

/* sub_8100420 */
typedef struct {
    u32 adjusted_value;
    u32 object;
} lookup_result_sub_8100420;

/* sub_8103B20 */
typedef struct {
    u32 r0;
    u32 r1;
    BattleObject *r5;
} PanelPick_sub_8103B20;

/* sub_8107F5C */
typedef struct {
    u32 first;
    u32 second;
} BattleValuePair;

/* sub_811B984 */
typedef struct {
    u32 offset;
    Rec_copy_record_position_record *sum;
} NibbleAddress;

/* sub_811F184 */
typedef struct {
    u32 r0;
    u32 r1;
} EntryResult;

/* sub_81324A8 */
typedef struct {
    u32 result;   /* r0 on return */
    u32 r1;       /* r1 on return */
    u32 count;    /* r3 on return: number of slots with type > 2 */
} SlotScan;

/* sub_81325F4 */
typedef struct {
    u32 value;
    u8 *table;
} TableLookup_sub_81325F4;

/* sub_8132614 */
typedef struct {
    u32 value;
    u32 objectAddr;
    u32 cmpLhs;
    u32 cmpRhs;
} SubStateResult;

/* sub_8144010 */
typedef struct {
    u32 level;
    u32 index;
    u32 threshold;
} LevelLookup;

/* test0x200bc50_0x5_813D60C */
typedef struct {
    u32 value;
    u32 block;
} FlagByteRead;

/* textScript_loadAndRunEmbeddedArchive_812AF84 */
typedef struct {
    u32 grid_first;
    u32 init_second;
    u32 init_third;
    u32 grid_second;
} TextScriptLoadResult;

/* textbox_computeCursorBlinkAdvance_80315B8 */
typedef struct {
    u32 r0, r2, r3, r4, r5, r6, r7;
} CursorBlinkRegs;

/* timer_tickCountdownTable_8035738 */
typedef struct {
    u32 value;
    u32 flags_lhs;
    u32 flags_rhs;
} TickResult;

/* toolkit_getUnk2004190EntryPtr_813B9FC */
typedef struct {
    u32 entry_ptr;
    u32 entry_stride;
} Unk2004190Lookup;

/* camera_readLinkConnectionType */
typedef struct {
    u32 first;   /* -> r0 */
    u32 second;  /* -> r1 */
    u32 cursor;  /* -> r2 */
} LinkConnectionTypes;

/* petNaviCheckElementChipLimits */
typedef struct {
    u32 over_limit;
    u32 count;
    u32 limit;
} ChipLimitCheck;

/* sub_80F71A8 */
typedef struct {
    u32 panel_x;
    u32 panel_y;
} PanelPair;

/* sub_81011B2 */
typedef struct {
    u32 column;
    u32 row;
} PanelCell;

/* STWI_poll_CommandEnd */
typedef struct {
    u32 state_value;   /* last command-state byte read; the final compare uses it */
    u32 state_addr;    /* address of the command-state byte */
    u32 result;        /* command result halfword */
} CommandEndPoll;

/* STWI_start_Command */
typedef struct {
    u32 carry;     /* carry out of the IRQ-bit shift: 1 or 0 */
    u32 old_ime;   /* InterruptMasterEnable before it was cleared (zero-extended) */
} StwiStartResult;

/* aiAttack_spawnLinkedHitObject_80D4C0A */
typedef struct {
    u32 object;      /* r0: the spawned object, or 0 if no slot was free */
    u32 r1, r2, r3;  /* leftover register values, which differ per path */
    BattleObject *parent;      /* r5: the spawning object, restored */
    u32 flag_value;  /* value that N/Z reflect on return */
} SpawnResult_sub_80D4C0A;

/* ai_getChargeThroughPanelX */
typedef struct {
    u32 x;
    u32 y;
} PanelPos_ai_getChargeThroughPanelX;

/* battle_addBarrierHitAdjust_800F1DC */
typedef struct {
    u32 r0;       /* damage, adjusted or unchanged */
    u32 r2;       /* hit ID or barrier byte, as the original leaves it */
    u32 r3;       /* exempt-ID constant or collision data pointer, as the original leaves it */
    u32 cmpLhs;   /* the last compare the original made: flags are those of cmpLhs - cmpRhs */
    u32 cmpRhs;
} BarrierHitAdjustResult;

/* battle_setupObjectSpriteFromEntry */
typedef struct {
    u32 r0, r1;
    u32 flag_lhs, flag_rhs;   /* an addition that yields the exit flags */
} SpriteSetupResult_battle_setupObjectSpriteFromEntry;

/* get_isAdjacentPos */
typedef struct {
    u32 adjacent;   /* 1 when the Manhattan distance is at most 1, else 0 */
    u32 distance;   /* |dx| + |dy| */
    u32 absDy;      /* |dy| */
} AdjacencyResult;

/* logoScreen_init_803D1A8 */
typedef struct {
    u32 r0;
    u32 r1;
} LogoInitResult;

/* object_consumeUseCounter_803BB80 */
typedef struct {
    u32 result;   /* 0 = counter decremented, 1 = already exhausted */
    u32 old;      /* counter value before the attempted decrement */
} DecResult;

/* object_testAndClearCollisionIndexBit */
typedef struct {
    u32 oldWord;   /* word before the clear (r0) */
    u32 newWord;   /* word after the clear (r1) */
    u32 bitMask;   /* collision index bit read from the collision data (r2) */
    u32 wordAddr;  /* address of the table word (r3) */
} CollisionBitClear;

/* owPlayer_copyPositionOffset */
typedef struct {
    u32 a;
    u32 b;
    u32 c;
} OffsetTriple;

/* panelFlagCheck_8015D80 */
typedef struct {
    u32 resultBits;   /* result: low 3 bits of the picked entry, or 0 */
    u32 pickedY;      /* y nibble of the picked entry */
    u32 quotient;     /* |quotient| of random value / count */
    u32 keepMask;     /* all-ones: write pickedY/quotient from this struct; zero: keep callee leftovers */
    u32 flagA;        /* SET_FLAGS_ADD operands that reproduce the original N/Z/C/V */
    u32 flagB;
} PanelFlagResult_panelFlagCheck_8015D80;

/* screenFade_resetSecondSlot_80062EC */
typedef struct {
    u32 reset_status;
    u32 slot;
} sub_80062EC_result;

/* sub_81323B0 */
typedef struct {
    u32 result;     /* matched slot address, or SLOT_NOT_FOUND */
    u32 r2;         /* always set by the original */
    u32 r3;         /* counter value, used only when r3_mask is all ones */
    u32 r3_mask;    /* 0xFFFFFFFF: r3 becomes the counter; 0: r3 keeps the callee's value */
} SlotScanResult_sub_81323B0;

/* battle_beastOutGetMapEntry */
typedef struct {
    Rec_beastOutInit_mapEntry *entry;        /* address of the 8-byte map entry */
    u32 table_offset; /* byte offset of the row in the pointer table (row * 4) */
} BeastOutMapEntry;

/* battle_foreachAdjacentPanel */
typedef struct {
    u32 r1, r2, r3;
} AdjacentPanelLeftovers;

/* battle_scanPanelOffsetPattern */
typedef struct {
    u32 x;
    u32 y;
} PanelScanResult_battle_scanPanelOffsetPattern;

/* battle_spawnFieldPanelObject */
typedef struct {
    u32 r1, r2, r3;
} FieldPanelSpawnResult;

/* e_countdownExpired */
typedef struct {
    u32 result;  /* 1 if the countdown had already run out, else 0 */
    u32 before;  /* halfword read before the tick */
} CountdownStep_e_countdownExpired;

/* freeOverworldMapObject_trampoline_80A93D0 */
typedef struct { u32 r0, r1, r2, r3; OverworldMapObject *r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_sub_80A93D0;

/* getTableEntryPtr32_802D064 */
typedef struct {
    u32 entry;  /* base + index * stride */
    u32 lhs;    /* index * stride */
    u32 rhs;    /* table base address */
} Table32Entry;

/* get_clampedCounterPair999 */
typedef struct {
    u16 first;
    u16 second;
} CounterPair;

/* get_tableEntryIndexByKey */
typedef struct {
    u32 index;
    u32 lastValue;
} TableLookupResult_get_tableEntryIndexByKey;

/* link_compareStateBytes */
typedef struct {
    u32 base;  /* eLinkState address, left in r2 */
    u32 a;     /* byte at eLinkState + 4 (pad_54) */
    u32 b;     /* byte at eLinkState + 3 (unk_53) */
} LinkStateByteCompare;

/* ow_spawnLogoutObject */
typedef struct {
    u32 r4;
    Rec_spawn_logout_object_r5 *r5;
    u32 r6;
    u32 r10;
} LogoutSpawnResult;

/* rfu_lookupSlotDataPointers_803C440 */
typedef struct {
    u32 first;   /* returned in r0 */
    u32 second;  /* returned in r1 */
} SlotDataPointers;

/* rfu_queueMarkedBlockToRing_803ECFC */
typedef struct { u32 r2, r4, r5, r6, r7; } call_copyIntoRingSlot_result;

/* rfu_refreshPeerBuffers */
typedef struct {
    u32 slot;
    u32 count;
} PeerRefreshEnd;

/* rfu_setRecvBuffer */
typedef struct {
    u32 status;  /* r0 */
    u32 r2_out;  /* r2 as the original leaves it */
    u32 r3_out;  /* r3 as the original leaves it */
} RfuRecvResult;

/* sprite_setAnimPtrFromId */
struct AnimPtrResult {
    u32 *table;       /* returned to the caller as the table address */
    u32 flag_probe;  /* 0x7FFFFFFF if V should be set, else 0 */
};

/* sub_803C458 */
typedef struct {
    u32 first_table;
    u32 second_table;
} TablePair;

/* sub_803F17C */
typedef struct {
    u32 r0;
    u32 r2;
} ScanResult_sub_803F17C;

/* table_GetByte16Row_203EAE0_800AB3A */
typedef struct {
    u32 byte_value;
    u8 *row_address;
} ByteRowLookup;

/* table_GetCurrentEntryHeader_8031760 */
typedef struct {
    s32 signed_byte0;   /* r0: header byte 0, sign-extended */
    u32 byte2;          /* r1: header byte 2 when selector == 1, else 0 */
    Rec_EntryHeaderRegs_header_ptr *header_ptr;     /* r2: current entry header address */
    u32 byte1;          /* r3: header byte 1 */
    u32 table_base;     /* r5: table base, dword_2011A20 */
} EntryHeaderRegs;

/* _sprite_loadAnimationData */
typedef struct {
    u32 palette_offset; /* r0: palette offset from the sub-frame header (+0xC) */
    u32 palette_row;    /* r1: high nibble of the palette byte */
    u32 sum;            /* r2: palette table pointer after the add */
    u32 subframe;       /* r3: current sub-frame header pointer */
    u32 flag_a;         /* ADDS operands: sum = palette_row, C = bit 3, V = overflow */
    u32 flag_b;
} AnimLoadResult;

/* ai_pickRandomPanelFromTableB_8114AA4 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r5;
} panel_pick_result_ai_pickRandomPanelFromTableB_8114AA4;

/* battle_queueEffectRequest */
typedef struct {
    u32 r1;
    u32 r3;
} QueueResult;

/* ow_getEventFlagIds */
typedef struct {
    u32 first_flag_id;
    u32 second_flag_id;
} event_flag_ids_result;

/* snakearm_pickAllianceRandomPanel */
typedef struct {
    u32 r0;
    u32 r1;
} PanelPick_snakearm_pickAllianceRandomPanel;

/* sub_80A5EC8 */
typedef struct {
    u32 r5;
    u32 r6;
} BeastOutRegs;

/* battle_smashFx_SetParams_814E87C */
typedef struct {
    u32 value;
    u32 object;
    u32 tag;
} SmashFxSetParamsResult;

/* e_setField13FromChipAtIndex */
typedef struct { u32 r5, r6; } call_e_setField13_result_e_setField13FromChipAtIndex;

/* getWorkBufTriplePtrs */
typedef struct {
    u32 buf_a;
    u32 buf_b;
    u32 buf_c;
} WorkBufTriplePtrs;

/* screenFade_80062C8 */
typedef struct {
    u32 fade_mode;
    u32 active_flag;
} ScreenFadeBytes;

/* sub_811DC00 */
typedef struct {
    u32 position;   /* r1 */
    u32 scratch;    /* r2 */
} NudgeResult;

/* sub_812D310 */
typedef struct { u32 r4, r5, r6, r7; } call_decompAndCopyData_result_sub_812D310;

/* sub_81380E0 */
typedef struct {
    u32 r4, r5, r6, r7;
} SummonRegs;

/* CopyWords */
typedef struct {
    u32 control;  /* CpuSet control word, which sets N and Z */
    bool carry;   /* last bit shifted out of the byte count */
} CopyWordsFlags;

/* owMapObject_checkPlayerFacingFreeze_809DF36 */
typedef struct {
    u32 r0;
    u8 *r7;
} FacingFreezeResult;

/* sub_803BA64 */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
} sub_803BA64_result;

/* battle_spawnType86WithAlliance */
typedef struct {
    ObjectHeader *object; /* spawned object, 0 if no slot was free */
    u32 r1;     /* alliance/flip halfword if spawned, else panelX */
} SpawnType86Result;

/* rfu_countPlayersByStatus */
typedef struct {
    u32 count_status1;
    u32 count_status2;
} PlayerStatusCounts;

/* rfu_forceDisconnect */
typedef struct {
    u32 r3;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r11;
    u32 r12;
} ForceDisconnectResult;

/* createOWObjectInteractionArea_80037ac */
typedef struct {
    u32 zRadiusReach; /* rounded z in the low half, radius/reach bytes in the high half */
    u32 radiusReach;  /* radius/reach bytes moved to the high half */
} InteractionAreaPacked;

/* rfu_getConnectParentStatus */
typedef struct {
    u32 status;      /* 0 if the parent link state is valid, 0x10 otherwise */
    u32 state_ptr;   /* pointer to the link-state record */
} ConnectParentResult;

/* SpawnBattleObjectCommon */
typedef struct {
    u32 r0, r1, r2, r3, r5;  /* r5: the object, or 0; the others as the original leaves them */
    u32 cmp_a, cmp_b;        /* compare operands that give C and V */
} BattleObjectSpawn;

/* object_spawnType1, 3, 4 */
typedef struct {
    u32 r0, r1, r2, r3;  /* what the last callee left: the attach, or the spawn when no slot was free */
    u32 object;          /* the new battle object, or 0 */
    u32 flag_a, flag_b;  /* operands of the addition that gives the flags */
} SpawnedBattleObject;
/* object_attachToEUnkBattleObjectLinkedList_8003400 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 cmp_a;     /* operands for SET_FLAGS_CMP: sets C and V */
    u32 cmp_b;
    u32 nz_value;  /* value for SET_FLAGS_NZ: sets N and Z */
} AttachOutcome;

/* sprite_makeUnscalable */
typedef struct {
    u32 value;          /* first output: sprite flags (unscaled) or bit index (scaled) */
    u32 mask_or_addr;   /* second output: scale mask (unscaled) or flag word address (scaled) */
    u32 pass_or_after;  /* third output: pass-through value (unscaled) or flag word after the clear */
    u32 offset_or_mask; /* fourth output: sprite offset (unscaled) or flag bit mask (scaled) */
    u32 flags_a, flags_b;  /* ADDS operands that give the N/Z/C/V the original leaves */
} UnscalableResult;

/* ClearEventFlagRange */
typedef struct {
    u32 byte;       /* last flag byte written */
    u32 mask;       /* bit mask of the last flag cleared */
    u32 remaining;  /* loop counter after the final decrement */
    u32 address;    /* address of the last flag byte */
} ClearedFlags;

/* GetAllianceDependentPanelParamArgs */
typedef struct {
    u32 param;
    u32 args;
} PanelParamPair;

/* QueueEightWordAlignedGFXTransfer */
typedef struct {
    u32 r3;               /* r3 on return */
    u32 flag_a, flag_b;   /* flag source for the adapter */
} GfxQueueResult_QueueEightWordAlignedGFXTransfer;

/* ReadNPCScriptWord */
struct NPCScriptWord {
    u32 value;
    u32 byte0;
    u32 byte1;
    u32 byte2;
};

/* SetEventFlagRange */
typedef struct {
    u32 last_mask;  /* bit mask of the last flag set */
    u32 remaining;  /* loop counter after the final decrement */
    u32 last_byte;  /* address of the byte holding the last flag */
} SetFlagRangeResult;

/* TestEventFlagRange */
typedef struct {
    u32 allSet;    /* 1 if the number of set flags equals the requested count */
    u32 lastMask;  /* bit mask of the last flag tested */
    u32 remaining; /* loop counter after the last test (0 or below) */
    u32 lastByte;  /* address of the byte holding the last flag tested */
} EventFlagRange;

/* battleObject_initHorizontalTravel_80DBCBA */
typedef struct {
    s32 frames;
    u32 abs_frames;
} TravelTiming;

/* battleObject_pickPatternTargetPanel_80C1EF4 */
typedef struct {
    u32 x;        /* r0: chosen panel column, or 0 if nothing was found */
    u32 y;        /* r1: chosen panel row */
    u32 tag;      /* r2: tag byte of the chosen pattern entry */
    u32 scratch;  /* r3: value the original leaves behind */
} PanelPick_battleObject_pickPatternTargetPanel_80C1EF4;

/* battleObject_setupCustomChipCursorState_803C59C */
typedef struct {
    u32 r0, r1;
} CustomCursorRegs;

/* battle_chipElementWeaknessBonus_800EF34 */
typedef struct {
    u32 damage;   /* extra damage */
    u32 kind;     /* which bonus applied (0 = none) */
} ChipBonus_battle_chipElementWeaknessBonus_800EF34;

/* battle_findAllianceEdgeColumn */
typedef struct {
    u32 column;
    u32 r1;
    u32 r2;
    u32 cmpLeft;
    u32 cmpRight;
} AllianceEdge;

/* battle_getStateByteNibbles_800A832 */
typedef struct {
    u32 low;    /* low nibble of the battle result byte */
    u32 high;   /* high nibble of the battle result byte */
    u32 mask;   /* nibble mask, which callers also receive */
    bool carry; /* bit 3 of the byte: the last bit shifted out to get the high nibble */
} BattleResultNibbles;

/* battle_isTimeStopMirrorActive */
typedef struct {
    u32 active;     /* 1 if the mirror bit is set, else 0 */
    u32 held;       /* the raw TimeStopMirrorHeld halfword */
    u32 mask;       /* the bit that was tested */
} TimeStopMirrorState;

/* battle_objectIsOnStoredPanel */
typedef struct {
    u32 on_panel;       /* 1 if the object stands on the stored panel, else 0 */
    u32 stored_panel_x;
    u32 stored_panel_y;
} StoredPanelCheck_battle_objectIsOnStoredPanel;

/* battle_pickAttackPanel */
typedef struct {
    u32 x;       /* r0: panel to attack, 0 if none was found */
    u32 y;       /* r1 */
    u32 kind;    /* r2: first byte of the pattern step used (0 for the fallback) */
    u32 r3;      /* r3: leftover the original returns */
} AttackPick;

/* battle_pickRandomMoveTargetPanel_81160B0 */
typedef struct {
    u32 r0;
    u32 r1;
} PanelTargetResult;

/* battle_setDirectionFlipFromClosestObject */
typedef struct {
    u32 x;
    u32 y;
    u32 object;
} DirectionFlipResult;

/* battle_spawnChildObjectAtPanel */
typedef struct {
    u32 object;     /* the new BattleObject, or 0 if none could be spawned */
    u32 r1;         /* value the original leaves in r1 */
    u32 r2;         /* value the original leaves in r2 */
    u32 element;    /* handed back in r3 */
    u32 parent;     /* handed back in r5 */
    u32 flagValue;  /* value the N/Z flags reflect on return (C and V are clear) */
} ChildSpawnResult_battle_spawnChildObjectAtPanel;

/* checkOWObjectInteractionAreasOverlap_8003894 */
typedef struct {
    u32 overlap;  /* 1 if the two interaction areas touch, else 0 */
    u32 scratch;  /* what the original leaves in r2; differs per exit path */
} AreaOverlap;

/* e_linkFillThreeRandomRows_8131E70 */
typedef struct {
    u32 last_row_src;    /* source pointer of the last row copied */
    u32 last_halfword;   /* last halfword copied */
    u32 inner_end;       /* ROW_BYTES, end of the inner copy loop */
    u32 bytes_written;   /* FILL_BYTES */
} FillRowsResult;

/* flags_clearFlagWordBit_802FE6A */
typedef struct {
    u32 flags;  /* flag word after the clear */
    u32 mask;   /* bit that was cleared (0 if the index is out of range) */
    bool carry; /* last bit shifted out while building the mask */
} ClearFlagBitResult;

/* getLocOfActiveChips_8027E1C */
typedef struct {
    u32 entry;   /* address of the requested slot's entry */
    u32 entries; /* base address of the active-chip list */
} ActiveChipLoc;

/* init_queueBeastSpGfx */
typedef struct { u32 queue_slot, queue_entry, queue_tag, queue_tracking; } call_QueueEightWordAlignedGFXTransfer_result_init_queueBeastSpGfx;

/* object_checkPanelTypeMatchesValue_800D618 */
typedef struct {
    u32 matches;
    u32 statusOrVariant;
    u32 alliance;
    u32 compareLeft, compareRight;
} PanelTypeCheck;

/* sprite_setBlinkPalette */
typedef struct {
    u32 blinkMask;  /* timer bit that drives the blink */
    u32 palette;    /* palette applied this frame */
} BlinkState;

/* sprite_setFlashPalette */
typedef struct {
    u32 blinkMask;  /* timer bit that controls the blinking (left in r1) */
    u32 palette;    /* palette applied this frame (left in r2) */
} FlashPaletteState;

/* sprite_setPriority_8002E14 */
typedef struct {
    u32 attributes;   /* r1: the new OAM attributes value */
    u32 priorityMask; /* r2: the bits that hold the priority */
    u32 sprite;       /* r3: address of the object's sprite data */
} SpritePriorityResult;

/* sub_80D0996 */
struct sub_80D0996_result {
    u32 object;      /* the new object, or 0 if none was free */
    u32 r1;
    u32 r2;
    u32 r3;
    u32 owner;       /* the caller's object, unchanged */
    u32 flagSource;  /* value that N and Z reflect */
};

/* sub_8131EB0 */
typedef struct {
    u32 last_row_ptr;     /* r0: pointer of the last row read */
    u32 last_halfword;    /* r1: last halfword copied */
    u32 last_column_off;  /* r2: column offset after the inner loop (0x14) */
    u32 bytes_written;    /* r3: destination offset after the copy (0x3C) */
} GatherResult;

/* t3_timerElapsed */
typedef struct {
    u32 compared;
    u32 r0;
} TimerTickResult_t3_timerElapsed;

/* battleObject_fadeOutSpritePhase_80BFC44 */
typedef struct {
    u32 r0;           /* value left in r0 */
    u32 flag_value;   /* value whose sign and zeroness match the flags left on return */
} FadeOutResult_sub_80BFC44;

/* battleObject_initTimedCollisionSprite_80D17C8 */
typedef struct {
    u32 r0;        /* value left in r0 */
    u32 nz_value;  /* value whose N/Z flags match the ones the original leaves */
} InitResult;

/* battleObject_tickRepeatingPanelEffect_80BF340 */
typedef struct {
    u32 r0;
    u32 lastCount;
} PanelEffectTick;

/* battle_objTimedWait */
typedef struct {
    u32 framesRemaining;  /* frames left while waiting, 0 once the wait is over */
    u32 timerBefore;      /* timer value before this frame's tick (decides C and V) */
} TimedWaitResult_battle_objTimedWait;

/* battle_objectUpdate */
typedef struct {
    u32 resultValue;
    u32 flagsValue;
} ObjectUpdateResult_battle_objectUpdate;

/* battle_waitForResultScreenSync */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 cmpA;
    u32 cmpB;
} SyncWaitResult;

/* battle_waitLinkResultsSyncPhase */
typedef struct {
    u32 r0;
    u32 cmpLhs;
    u32 cmpRhs;
    u32 nzValue;
} LinkSyncOutcome;

/* battle_waitTimerThenSetPhase4 */
typedef struct {
    u32 timerBefore; /* timer value before this tick (drives C and V) */
    u32 timerAfter;  /* decremented timer, or the new phase value PHASE_TIMER_EXPIRED_battle_waitTimerThenSetPhase4 */
} WaitTimerResult_battle_waitTimerThenSetPhase4;

/* objectWait30FramesThenDestroy */
typedef struct {
    u32 remaining_frames;  /* frames left, or CUR_STATE_DESTROY once time is up */
    u32 timer_before;      /* timer value before this frame's tick (determines C and V) */
} WaitTickResult;

/* object_countdownFinishVariantAnim */
typedef struct {
    u32 r0;
    u32 cmp_lhs;
    u32 cmp_rhs;
} CountdownExit;

/* sub_80A8BBC */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 r4, r5, r6, r7;
} CybercrowStepResult;

/* sub_80D1860 */
typedef struct {
    u32 r0;
    u32 lhs, rhs;
    u32 nzValue;
} CollisionStepResult_sub_80D1860;

/* sub_80E5CA0 */
typedef struct {
    u32 r0_result;
    u32 r1_result;
    u32 flag_value;   /* SET_FLAGS_NZ(flag_value) gives the N and Z flags the original leaves */
    u32 saved_r4;     /* r4 and r6 are pushed and popped by the original */
    u32 saved_r6;
} ObjectUpdate;

/* sub_80E8B70 */
typedef struct {
    u32 phase;
    u32 timerBefore;
} PanelTimerStep;

/* sub_811D15C */
typedef struct {
    u32 r0;        /* value left in r0 */
    u32 cmp_lhs;   /* flags are those of CMP cmp_lhs, cmp_rhs */
    u32 cmp_rhs;
} SpriteTimerTick;

/* sub_811D19C */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmp_a;   /* operands of a CMP that reproduces the flags the original leaves */
    u32 cmp_b;
} TimerTickResult_sub_811D19C;

/* initSaveStateBlock_8048F9C */
typedef struct {
    u32 r0;
    u32 r1;
} InitSaveStateResult;

#endif
