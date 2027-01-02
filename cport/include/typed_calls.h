/* typed_calls.h: result types of typed functions that other parts call directly.
 *
 * Written by tools/unwrap.py when a part's call_ wrapper starts to call a typed function that returns a struct: the
 * type moves here from the function's own part, so that every caller sees the same one. A part that defines such a
 * function keeps its signature (unwrap.keeps_exports) and does not define the type again. */
#ifndef TYPED_CALLS_H
#define TYPED_CALLS_H

/* A battle object's AI data with the two blocks that AI code takes pointers to. AIData (bn6f_structs.h) has them as raw bytes. */
typedef struct {
    u8 pad_00[0x80];
    AIState State;           /* 0x80 */
    AIAttackVars AttackVars; /* 0xA0 */
} AIDataBlocks;

/* The steps of a power attack keep their state in the attack variables from this offset on (battle_runPwrAtkStep). */
enum { PWR_ATK_MOVE_OFFSET = 0x1E };
typedef struct {
    u8 step; /* byte offset into off_80EADD0 */
    u8 started;
    u8 old_panel_x;
    u8 old_panel_y;
    u8 a_pressed;  /* A was pressed after the input lock: the next chip may follow */
    u8 input_lock; /* frames until A counts */
    u8 pad_06[2];
    u16 windup; /* frames until the jump */
} PwrAtkMove;

static inline PwrAtkMove *pwr_atk_move(AIAttackVars *attack_vars) {
    return (PwrAtkMove *)((u8 *)attack_vars + PWR_ATK_MOVE_OFFSET);
}

/* A world position followed, at +0xC, by the position it is compared against */
typedef struct {
    s32 WorldX;
    s32 WorldY;
    u8 pad_08[4];
    s32 CameraX;
    s32 CameraY;
} ShakeCoords;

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
    u32 sub_frame_offset;   /* sub-frame resource offset */
    u32 palette_row;   /* palette row index */
    u32 palette_record;   /* address of the palette record */
    u32 last_sub_frame;   /* index of the last sub-frame read */
    u32 carry_overflow;  /* x such that x + x gives the C and V it leaves (N and Z: r1) */
} SpriteUpdateResult;

/* What a state handler called by a dispatcher leaves for the dispatcher's caller. */
typedef struct {
    u32 second; /* r1 */
    u32 third;  /* r2 */
    u32 fourth; /* r3 */
    u32 done_mask; /* all ones once a handler has set the three */
} HandlerLeftovers;

/* ow_updateApproachObject, object_stepApproachTarget */
typedef struct {
    u32 step;                  /* what the object moved, in 16.16, or 1 at the target */
    SpriteUpdateResult sprite; /* what the sprite update left */
} ApproachStepResult;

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
    u32 item_count;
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
    u8 *entry_address;  /* stats entry address (r0) */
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
    u8 *addr;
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
    u32 count_address_or_queue_word;
    u32 flags_lhs;
    u32 flags_rhs;
} GfxQueueResult;

/* ReadMapScriptHalfword */
typedef struct {
    u32 halfword;   /* little-endian 16-bit value, zero-extended */
    u32 low_byte;   /* first byte of the operand */
} MapScriptHalfword;

/* ReadMapScriptWord: what the word is depends on the command it belongs to */
typedef struct {
    union {
        u32 word;
        const s16 *flag_list;                        /* event flag numbers, with an end mark */
        u32 *addresses;                              /* a list of addresses */
        const u8 *bytes;
        Rec_load_gfx_anim_script *gfx_anim_script;
        Rec_spawner_entry *spawner_list;
        u8 *byte_address;
        const u16 *halfword_address;
        const u32 *word_address;
    };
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
#define naviCustDialogScripts ((u16 *)(uintptr_t)A_TextScriptNaviCustDialog)   /* the NaviCust dialog's text script archive */
typedef struct {
    u32 copied_size;  /* bytes of the last palette copy */
    u32 carried_word; /* what that copy hands through */
} NaviCustDialogResult;
/* An object that counts frames before it opens a NaviCust dialog, as the three delay functions use it. */
typedef struct {
    u8 State;
    u8 pad_01[0xD];
    u16 DelayTicks;
} NaviCustDialogDelayRecord;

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
    BattleObjectsLinkedListSentinel *object;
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
    u32 r0;           /* timer after the tick, or the value stored in AttackStep; N/Z follow it */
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
    u32 step_value;
    u32 object_address;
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
    bool drawn;               /* false: scrolled off the screen, and nothing was done */
    u32 layer_or_table_index; /* the sprite layer; the sine table index when the affine transform was set */
    u32 scale_y;              /* the second scale of the affine transform, or 0 */
} ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08;

/* Hand on what drawing the button leaves: nothing changes while it was off the screen. */
static inline void store_button_draw(ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 tick,
                                     u32 *layer_or_table_index, u32 *scale_y) {
    if (tick.drawn) {
        *layer_or_table_index = tick.layer_or_table_index;
        *scale_y = tick.scale_y;
    }
}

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
    u32 write_address;
    u32 end_address;
} CompactResult;

/* battleObject_setCustomGaugeBarAnimate_801DC06 */
typedef struct {
    u32 panel_index_or_param_b;       /* value returned in r1 */
    u32 in_use;       /* value returned in r2 */
    u32 slots_left;       /* value returned in r3 */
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
    u32 sound_param; SubMenu *submenu; u32 toolkit_address;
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
    bool reached_frame_limit;
    u32 frame_limit;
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
    u32 table_entry;   /* looked-up value */
    u32 ai_data_address;   /* AI data pointer (unchanged) */
    u32 lookup_key;   /* version * 2, or difficulty tier for version 4 */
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
    u32 *relative_position;   /* block address (A_dword_200F3E0) */
} RelPosResult;

/* battle_checkPanelGroupAlliance */
typedef struct {
    u32 matched, last_compared, lookup_value, lookup_position;     /* output registers */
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
    u32 ai_index_or_stats_address;
} NaviIdResult;

/* battle_getObjectAllianceTeam_800F49E */
typedef struct {
    u32 team;       /* r0: entry indexed by the object's alliance */
    u32 *table_base; /* r1: base address of the alliance team table */
} AllianceTeamLookup;

/* battle_getParam2RecordPtr */
typedef struct {
    BattleObject *entry;   /* the input value, unchanged */
    Param2SlotList *record;  /* record address = entry + PARAM2_RECORD_BASE + Param2 * PARAM2_RECORD_SIZE */
} Param2RecordPtrs;

/* battle_getPlayerEmotionPriorityThunk_8015B5C */
typedef struct { u32 emotion, transformation, r2, beast_out_counter, r4, r5, r6; } call_sub_8015BA8_result;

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
    S2008450 *entry;  /* the initialized entry */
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

typedef struct {
    u32 value;         /* shader color for a color-cycling form, else the palette index that was set */
    u32 scratch_bits;  /* bits of the second value set by the color cycle or by the palette pick */
    u32 scratch_kept;  /* bits of the second value that stay as the stats lookup left them */
    u32 sprite_offset; /* offset of the sprite struct within the object */
} NaviPaletteRefresh;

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
    u32 element;
    u32 bias;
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
    u32 flags_or_list_head;
    u32 added_flags_or_slot_mask;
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
    BattleObject *object; u32 first_param, third_param;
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
    u32 flags_or_layer; /* an inactive slot's flags; 0, the layer, when the slot was drawn */
    u32 mask_or_bias;   /* the mask its flags were tested with; 0, the list bias, when it was drawn */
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
    u16 *text_table;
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
    union {
        u8 *r0;   /* address of the version record */
        u8 *version_record; /* the same word */
    };
    union {
        u32 r3;   /* record size, left in r3 by the original */
        u32 record_size; /* the same word */
    };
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
    u32 table_offset; /* table that the offsets come from; the second flip argument for an ID with a fixed offset */
} ArmPosition_getBattleArmPositionMaybe_8018810;

/* getBattleHandAddr_8010018 */
struct BattleHandAddr {
    BattleHand *entry_address;   /* address of the battle hand entry */
    u32 table_base;      /* start of the battle hand table */
};

/* getChip8021DA8 */
typedef struct {
    ChipRecord *addr;    /* r0: address of the chip entry */
    u32 base;    /* r1: start of the chip data array */
    u32 stride;  /* r2: bytes per chip entry */
    u32 offset;  /* first operand of the final add (sets C and V) */
} ChipDataPtr;

/* getCurChipInBattleHand_8010004 */
typedef struct {
    BattleHand *hand;     /* hand block address (r2) */
    u32 offset;   /* byte offset of the chip entry, 2 * count + 2 (r1) */
    u32 doubled;  /* 2 * count, the operand of the final add (sets flags) */
    u16 chip;     /* chip entry read from the hand (r0) */
} CurChipLookup;

/* getEntryPtr_2036120_1D0_802E070 */
typedef struct {
    u32 product;  /* index * ENTRY_STRIDE, the first ADD operand */
    BattleAllianceEntry *sum;      /* product + table base: the entry address */
} EntrySlotAddr;

/* getFlaggedSubId */
typedef struct { u32 sub_id; u32 object; } FlaggedSubIdResult;

/* getMysteryDataRewards */
typedef struct {
    u32 first;  /* index in the first list */
    u32 second; /* index in the second list */
} MysteryDataRewards;

/* getNextEntryAddress_800AAAE */
typedef struct {
    u8 *entry_address;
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
    BattleObject *address;    /* address of the entry */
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
    u32 index; /* which of the contents */
    Rec_extract_gold_output_entry_addr *list;
} GoldMysteryLookup;

/* groundmanMinigame_getEntryFlagPair_8143B5E */
typedef struct {
    u32 first;
    u32 second;
} EntryFlagPair;

/* highlightPanelIfSomeCondition_8109660 */
typedef struct {
    u32 panel_row;   /* row of the last panel highlighted, or the timer bit that skipped the step */
    u32 list_offset;   /* byte offset of the panel list in the table */
    u32 direction;   /* the side the offsets are mirrored for */
} PanelListRegs;

/* ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486 */
typedef struct {
    BattleObject *actor;   /* r0: battle actor whose collision is on the panel, or 0 */
    u32 last_checked_value; /* the last panel or collision data looked at, or the panel flag */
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
    u32 panel_flags;   /* the panel's flags */
    u32 panel_type_or_mask;   /* values the original leaves in r1 and r2 */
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
    union {
        u32 r1;             /* value the original leaves in r1 */
        u32 last_value;     /* the same word */
    };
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
#define PANEL_Y_ORIGIN 0xFFEC0000u /* screen Y of panel row 0: -20 px, 16.16 */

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
    u32 highlighted;   /* 1 when the panel was highlighted, else the row passed in */
    u32 nzSource;
} highlight_result;

/* object_isCurrentPanelValid */
typedef struct { u32 resultX, resultY; bool z, n, c, v; } call_object_isValidPanel_result_object_isCurrentPanelValid;

/* object_removePanelReserve */
typedef struct {
    u32 released;
    u32 panel_flags_or_owner;   /* the panel's flags once released, or the object that holds the reserve */
    u32 reserve_flag_or_lookup_address;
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

/* battle_queueScoreAndTiles_801E838: a word of the tile source list, whose last entry is a score graphic value */
typedef union {
    u32 tile_src;               /* address of the tile graphics, or the null-tile marker */
    u16 score_data;             /* score graphic value that follows the tiles */
} TileListEntry;

/* object_updateSprite */
struct updateSprite_out {
    u32 r0;
    u32 next_collision_accumulator;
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
    u32 cleared_mask;   /* r1 as left by ClearEventFlagFromImmediate */
    u32 slot_position;   /* final r3: destination halfword offset */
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
    BattleObject *object; u32 header_flags_or_slot_map, pause_flag_or_slot_mask, z_or_pool_end; BattleObject *parent;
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
    u32 shifted_position;
    u32 sound_frame_mask;
} HpGaugeQueueValues;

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
    u32 secondTargets;
    u32 firstTargets;   /* the first blend targets, without the effect mode bits */
    u32 blendControl;
    u32 blendBlock;     /* address of the toolkit's blend block */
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
    u32 start_direction_or_slot_map, pause_flag_or_slot_mask;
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
    SubMenu *objectAddr;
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
    u32 above_zero, r2, r3, r4, r5, r6, r7;
} CursorBlinkRegs;

/* timer_tickCountdownTable_8035738 */
typedef struct {
    u32 value;
    u32 flags_lhs;
    u32 flags_rhs;
} TickResult;

/* toolkit_getUnk2004190EntryPtr_813B9FC */
typedef struct {
    u8 *entry_ptr;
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
    u32 attack_address_or_hit_flag, element_mask_or_object_flags; /* first value if nothing was spawned */
    BattleObject *parent;      /* r5: the spawning object, restored */
    u32 flag_value;  /* value that N/Z reflect on return */
    u32 pos_y_or_alliance_and_flip; /* the parent's side and facing halfword if spawned, else the y position passed in */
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
    u32 pickedY;      /* y nibble of the picked entry; without one, the second result of the last panel check */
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
    StateCounterEntry *entry;  /* base + index * stride */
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
    u8 *first;   /* returned in r0 */
    u8 *second;  /* returned in r1 */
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
    u32 queued;           /* 1, or 0 from apply_hp_recovery without a request */
    u32 displaced_object; /* the object of the request this one replaces, 0 if none */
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
    u32 table_or_offset;    /* r2: the offset that was added, else the address of the offset table */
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
    u32 first_left;  /* r1 */
    u32 second_left; /* r2 */
    u32 third_left;  /* r3 */
    u32 object;      /* r5 */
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
    u32 index_or_descriptor_offset, x_or_bitfield_address, y_or_slot_mask, z_or_pool_end, object_address;  /* r5: the object, or 0; the others as the original leaves them */
    u32 cmp_a, cmp_b;        /* compare operands that give C and V */
} BattleObjectSpawn;

/* One chip of the redraw list. A chip ID of 0 ends the list. */
typedef struct {
    u16 ChipId;
    u8 Codes[4]; /* codes the chip can come with */
} RedrawRecord;

/* Step block of the cross-link battle start.
 * The started flag is the high byte of the step halfword. */
typedef struct {
    u8 pad_00[2];
    union {
        u16 Step;
        struct {
            u8 unk_02;
            u8 Started;
        };
    };
    u8 pad_04[4];
    u16 unk_08;
} CrossNetStartBlock;

/* battle_beastJumpLockOn_8026554: the panel a lock-on check found */
typedef struct {
    u32 first;  /* panel column */
    u32 second; /* panel row */
} LockOnResult;

/* object_spawnType1, 3, 4 */
typedef struct {
    u32 index_or_descriptor_offset;
    u32 list_head_or_slot_map;   /* head of the object list; with no free slot the address of the slot bit map */
    u32 neighbor_or_slot_mask;   /* the list node beside the new object; with no free slot the last slot's bit */
    u32 z_or_pool_end;           /* the Z coordinate; with no free slot the end of the object pool */
    BattleObject *object;   /* the new battle object, or NULL */
    u32 flag_a, flag_b;  /* operands of the addition that gives the flags */
} SpawnedBattleObject;
/* object_runAiAction */
#define unk_2009F00 ((u8 *)(uintptr_t)A_unk_2009F00)   /* 7 x 7 grid work buffer that run_object_ai_action fills */
/* ROM tables the typed functions take as arguments; element types as the reader named in each line loads them */
#define dword_810150C ((const u8 *)(uintptr_t)A_dword_810150C)   /* one attack duration per difficulty tier (ai_getColonelAttackDuration) */
#define dword_8101520 ((const u8 *)(uintptr_t)A_dword_8101520)   /* one value per difficulty tier (ai_lookupDifficultyTierByteB_8101510) */
#define dword_8101978 ((const u8 *)(uintptr_t)A_dword_8101978)   /* one panel choice value per tier (ai_setupAttack9PanelChoose) */
#define dword_810197C ((const u8 *)(uintptr_t)A_dword_810197C)   /* one panel choice value per tier (ai_setupAttack9PanelChoose) */
#define dword_81019C4 ((const u8 *)(uintptr_t)A_dword_81019C4)   /* one value per tier (ai_dispatchAttack9) */
#define dword_81019C8 ((const u8 *)(uintptr_t)A_dword_81019C8)   /* one value per tier (ai_dispatchAttack9) */
#define byte_81019CC ((const u16 *)(uintptr_t)A_byte_81019CC)   /* one damage per tier (ai_dispatchAttack9) */
#define byte_81019D4 ((const u16 *)(uintptr_t)A_byte_81019D4)   /* one value per tier (ai_dispatchAttack9) */
#define byte_80F5B34 ((const u16 *)(uintptr_t)A_byte_80F5B34)   /* entries of 4 halfwords, one per AI version (ai_getVersionedParamPair) */
#define byte_80F5B58 ((const u16 *)(uintptr_t)A_byte_80F5B58)   /* entries of 4 halfwords, one per AI version (ai_getVersionedParamPair) */
#define byte_80F3CD8 ((const u16 *)(uintptr_t)A_byte_80F3CD8)   /* entries of 4 halfwords, one per AI version (battle_aiGetIndexedParamPair) */
#define byte_80F3CFC ((const u16 *)(uintptr_t)A_byte_80F3CFC)   /* entries of 4 halfwords, one per AI version (battle_aiGetIndexedParamPair) */
#define byte_802D410 ((const u32 *)(uintptr_t)A_byte_802D410)   /* panel filter words (ai_pickTargetPanelAndStartAttack) */
#define unk_2030A00 ((u16 *)(uintptr_t)A_unk_2030A00)   /* background tile ids that battle_loadBackgroundTileBlockByIndex_803B674 builds */
#define byte_8135654 ((EmotionRecord *)(uintptr_t)A_byte_8135654)   /* spawn records (navicust_checkCellAndSpawnRecords_8136100) */
#define byte_8099E5C ((u16 *)(uintptr_t)A_byte_8099E5C)   /* tile ids of a 7 x 2 label (ow_bugfragTraderDrawScreen) */
#define bugFragTraderTilemap_86C54D4 ((u16 *)(uintptr_t)A_bugFragTraderTilemap_86C54D4)   /* tile ids of a 9 x 5 panel (ow_bugfragTraderDrawScreen) */
#define reqBBS_eTextScript ((u16 *)(uintptr_t)A_reqBBS_eTextScript)   /* the text archive of the request board */
#define SoulWeaponMapBasedCameraOffsets ((const s8 (*)[2])(uintptr_t)A_SoulWeaponMapBasedCameraOffsets)   /* X and Y per map (GetSoulWeaponCursorCameraOffsetForMap) */
#define byte_202AB00 ((u16 *)(uintptr_t)A_byte_202AB00)   /* the first converted name (convert_name_pair) */
#define byte_202AF00 ((u16 *)(uintptr_t)A_byte_202AF00)   /* the second converted name (convert_name_pair) */
#define off_800F36C ((u32 *)(uintptr_t)A_off_800F36C)   /* one setup handler per actor type (battle_dispatchActorHandlerByType_800F35C) */
#define off_800F388 ((u32 *)(uintptr_t)A_off_800F388)   /* one AI handler table per actor type (dispatch_actor_by_type_and_ai_index) */
#define off_800F3C0 ((u32 *)(uintptr_t)A_off_800F3C0)   /* one AI handler table per actor type (battleObject_dispatchAiHandler_800F3B0) */
#define battleAiDataTable_8020354 ((Rec_ai_init_from_table_row_row *)(uintptr_t)A_battleAiDataTable_8020354)   /* rows of battleObject_initAIData_800FEEC */
#define byte_8026753 ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_8026753)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_802675A ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_802675A)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_8026761 ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_8026761)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_802676E ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_802676E)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_8026781 ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_8026781)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_802678E ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_802678E)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_8026791 ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_8026791)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_8026794 ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_8026794)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_80267A6 ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_80267A6)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_80267AB ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_80267AB)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_80267AE ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_80267AE)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_80267B9 ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_80267B9)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_80267CC ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_80267CC)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define byte_80267D5 ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_80267D5)   /* panel offsets of a facing check (battle_checkFacingOffsets) */
#define battleSettingsList0 ((u8 *)(uintptr_t)A_battleSettingsList0)   /* battle settings records (battle_settings_list0_entry) */
#define eMapNameDisplayTileBuffer ((SpriteTileRow *)(uintptr_t)A_eMapNameDisplayTileBuffer)   /* rendered map name (sprite_repackAndQueueTiles_811F5DC) */
#define byte_200CF20 ((u32 *)(uintptr_t)A_byte_200CF20)   /* repacked map name tiles (sprite_repackAndQueueTiles_811F5DC) */
#define mapNamesTextWorkBuffer ((SpriteTileRow *)(uintptr_t)A_mapNamesTextWorkBuffer)   /* rendered map names (sprite_repackAndQueueTiles_811F5DC) */
#define eMapNamesScreenTilemap ((u32 *)(uintptr_t)A_eMapNamesScreenTilemap)   /* repacked map names tiles (sprite_repackAndQueueTiles_811F5DC) */
#define off_804C6AC ((PacketStream *)(uintptr_t)A_off_804C6AC)   /* packet streams (e_queuePacketEntry) */
#define off_804C804 ((PacketStream *)(uintptr_t)A_off_804C804)   /* packet streams (e_queuePacketEntry) */
#define off_804C7D8 ((PacketStream *)(uintptr_t)A_off_804C7D8)   /* packet streams (e_queuePacketEntry) */
#define off_804C67C ((PacketStream *)(uintptr_t)A_off_804C67C)   /* packet streams (e_queuePacketEntry) */
#define ow_RenderedMapNameGfx ((SpriteTileRow *)(uintptr_t)A_ow_RenderedMapNameGfx)   /* rendered map name of the HUD (sprite_repackAndQueueTiles_811F5DC) */
#define byte_803C46C ((u8 *)(uintptr_t)A_byte_803C46C)   /* placeholder name (lookup_slot_data_pointers) */
#define gaugeRedrawTransfers_801DF60 ((u32 *)(uintptr_t)A_off_801DF60)   /* transfer list that redraws the Custom gauge (battle_customGaugeResetForNewTurn) */
#define fullscreenBgTiles_804C58C ((const u32 *)(uintptr_t)A_off_804C58C)   /* tile graphics per background variant (sub_804C53C) */
#define fullscreenBgTileBytes_804C59C ((const u32 *)(uintptr_t)A_byte_804C59C)   /* their sizes */
#define fullscreenBgPalettes_804C5A8 ((const u32 *)(uintptr_t)A_off_804C5A8)   /* palette per background variant */
#define dpadDirections_809DAD8 ((const u8 *)(uintptr_t)A_byte_809DAD8)   /* movement direction plus one per D-pad state (owMapObject_handlePlayerInteract_809D9E0) */
#define dword_80351C4 ((const u32 *)(uintptr_t)A_dword_80351C4)   /* empty NPC script list (chatbox_80426A8) */
#define chatboxBcdParams_2000210 ((u8 *)(uintptr_t)A_byte_2000210)   /* BCD parameters of chatbox texts (chatbox_80426A8) */
#define beastOutTransfers_801E188 ((u32 *)(uintptr_t)A_off_801E188)   /* transfer list of the beast-out screen (battle_playBeastOutSequence_801E15C) */
#define battleSceneGfxTransferList ((u32 *)(uintptr_t)A_battleSceneGfxTransferList)   /* transfer list of the battle scene (battle_sceneFrameSetup_801DA24) */
#define byte_803C47C ((u8 *)(uintptr_t)A_byte_803C47C)   /* placeholder name (lookup_slot_data_pointers) */
#define eNaviStats203CCE0 ((u8 *)(uintptr_t)A_eNaviStats203CCE0)   /* the NaviStats records, in bytes (navi_stats_addr_of) */
#define time_display_tiles ((u16 *)(uintptr_t)A_unk_2017BA4)   /* background tiles of the battle time display (battle_refreshTimeDisplayBg) */
#define folder_name_window ((u8 *)(uintptr_t)(A_unk_2001850 + 0x40))   /* the wide folder name (folder_fillNameWindow_804A1D0) */
#define unk_2009750 ((u8 *)(uintptr_t)A_unk_2009750)   /* jack-in entries (table_entry_address_sub_81466E4) */
#define unk_20098B0 ((u8 *)(uintptr_t)A_unk_20098B0)   /* overworld entries (ow_entry_address) */
#define byte_8133154 ((EmotionRecord *)(uintptr_t)A_byte_8133154)   /* spawn records (battle_confirmSpawnPanel) */
#define byte_81331EC ((u16 *)(uintptr_t)A_byte_81331EC)   /* sprite table of the beast status effect (update_shield_effect) */
#define unk_2000BE0 ((u8 *)(uintptr_t)A_unk_2000BE0)   /* records that ai_data_record_ptr indexes */
#define chip_select_column_icons ((u32 *)(uintptr_t)0x06007800)   /* video memory of the chip icons (battle_redrawChipSelectScrollColumn) */
#define font_color_bases_rom ((const u32 *)(uintptr_t)IWRAM_ROM(A_dword_3006B84))   /* ROM copy of dword_3006B84: pixel colour base of each text palette (render_script_to_buffer) */
#define text_script_commands_rom ((const u32 *)(uintptr_t)IWRAM_ROM(A_off_3006B18))   /* ROM copy of off_3006B18: the script commands' handlers (render_script_to_buffer) */
#define byte_3006F84_rom ((const u8 *)(uintptr_t)IWRAM_ROM(A_byte_3006F84))   /* ROM copy of byte_3006F84: size of a script entry by its kind (lookup_tile_step) */
#define byte_3006C9C_rom ((const u8 *)(uintptr_t)IWRAM_ROM(0x03006C9Cu))   /* ROM copy of byte_3006C9C: size of a script entry by its kind (sub_3006C8E) */
#define byte_3006F58_rom ((const u8 *)(uintptr_t)IWRAM_ROM(A_byte_3006F58))   /* ROM copy of byte_3006F58: size of a script entry by its variant (variant_offset_ptr) */
#define byte_300670C_rom ((s8 *)(uintptr_t)IWRAM_ROM(A_byte_300670C))   /* ROM copy of byte_300670C: X origin correction of a flipped piece (sprite_transformPieceOffsets) */
#define byte_3006718_rom ((s8 *)(uintptr_t)IWRAM_ROM(A_byte_3006718))   /* ROM copy of byte_3006718: Y origin correction of a flipped piece (sprite_transformPieceOffsets) */
#define byte_30066F4_rom ((s8 *)(uintptr_t)IWRAM_ROM(A_byte_30066F4))   /* ROM copy of byte_30066F4: X center of a piece (sprite_transformPieceOffsets) */
#define byte_3006700_rom ((s8 *)(uintptr_t)IWRAM_ROM(A_byte_3006700))   /* ROM copy of byte_3006700: Y center of a piece (sprite_transformPieceOffsets) */
#define dialog_panel_tiles ((u16 *)(uintptr_t)A_byte_802C6C4)   /* tile ids of the 12-column dialog panel */
#define meter_tile_sets ((u16 *const *)(uintptr_t)A_off_802C888)   /* the two tile blocks of the blinking meter */
#define chip_select_row_tiles ((u16 *const *)(uintptr_t)A_off_802C82C)   /* tile block of each chip-select row */
#define split_scroll_upper_tiles ((u16 *)(uintptr_t)A_unk_202A204)   /* tile ids of the upper scrolling strip */
#define split_scroll_lower_tiles ((u16 *)(uintptr_t)A_word_202A604)   /* tile ids of the lower scrolling strip */
#define chip_text_top_row_tiles ((u16 *)(uintptr_t)A_byte_801D944)   /* tile ids of the chip name, upper row */
#define chip_text_bottom_row_tiles ((u16 *)(uintptr_t)A_byte_801D954)   /* tile ids of the chip name, lower row */
#define entry_colour_list ((u16 *)(uintptr_t)A_byte_30016A8)   /* palette colours of the drawn entries, one after the other */
#define sliding_hit_anims ((const u8 *)(uintptr_t)A_dword_80DBB08)   /* animation for each hit of a sliding attacker */
#define target_panel_amounts ((const u8 *)(uintptr_t)A_byte_80C7B50)   /* weighted panel amounts, two groups of eight */
#define selection_flag_table ((const u8 *)(uintptr_t)IWRAM_ROM(A_byte_30069A0))   /* selection flags of each menu entry */
#define collision_entries ((CollisionData *)(uintptr_t)A_eCollisionData)   /* the collision data pool */
#define status_overlay_frames ((u16 *)(uintptr_t)A_byte_8124A98)   /* frame durations of the fixed overlay */
#define sweep_attack_patterns ((Rec_sweep_attack_cells_pattern *const *const *)(uintptr_t)A_off_810DF98)   /* four-cell attack patterns, by row and column */
#define npc_lists_real_world ((const u32 *const *const *)(uintptr_t)A_NPCList_maps00)   /* NPC lists by map group and map number */
#define npc_lists_internet ((const u32 *const *const *)(uintptr_t)A_NPCList_maps80)   /* the same for the internet map groups */
#define ahead_panel_filters ((const u32 *)(uintptr_t)A_off_8109784)   /* panel filters by alliance, for the pick ahead of an object */
#define step_panel_filters ((const u32 *)(uintptr_t)A_byte_810DBF0)   /* the same for the step toward a target */
#define adjacent_panel_filters ((const u32 *)(uintptr_t)A_byte_8111740)   /* the same for the panels beside an object */
#define slash_panel_filters ((const u32 *)(uintptr_t)A_byte_80ECEAC)   /* the same for the walking slash */
#define forward_row_flag_tables ((const s8 *const *)(uintptr_t)A_off_8111624)   /* offset tables for the panel flag check of the forward rows */
#define enemy_panel_filters ((const u32 *)(uintptr_t)A_byte_81100A0)   /* panel filters by alliance, for the pick around the closest enemy */
#define battle_alliance_entries ((u8 *)(uintptr_t)A_unk_2036120)   /* the battle's work area, one entry per alliance */
#define scene_emotion_records ((EmotionRecord *)(uintptr_t)A_byte_8129150)   /* the map effect records of the library and folder scenes */
#define band_patch_tiles ((u16 *)(uintptr_t)A_byte_2016A00)   /* tile ids of the 14x6 patch on the background band */
#define variant_wait_anims ((const u8 *)(uintptr_t)A_byte_811D240)   /* animation of each object variant after its wait, 0xFF for none */
#define sound_info_block (*(Rec_sound_clear_all_channels_soundInfo **)(uintptr_t)A_byte_3007FF0)   /* the sound state that this word points to */
#define reveal_bitmap_words (*(u32 **)(uintptr_t)A_dword_200A240)   /* the row words of the bitmap being revealed (bitmapRevealStep_8046356) */
#define tile_source_bytes (*(const u8 **)(uintptr_t)A_dword_200A240)   /* the glyph bytes to unpack (sprite_buildTileBufferAndQueueGfx_8046290) */
#define tile_buffer_start (*(Rec_copy_tile_dest **)(uintptr_t)A_dword_200A244)   /* where the unpacked tiles go (sprite_buildTileBufferAndQueueGfx_8046290) */
#define panel_attack_entries ((const Rec_start_panel_attack_entry *)(uintptr_t)A_dword_80E75FC)   /* one entry per facing side (battle_runPhasePanelAttackIfFoeAdjacent) */
#define byte_802D420 ((const u32 *)(uintptr_t)A_byte_802D420)   /* panel filter words (ai_pickTargetPanelAndStartAttack) */
/* what a delayed panel change does; ExtraWord60 of its object points here (battleObject_tickDelayedPanelChange_80E292C) */
struct PanelChangeParams {
    u8 panelType;
    u8 unk_01;
    u8 blinkInBursts;
};

/* how an object hops; ExtraWord60 of the object points here (object_hopAcrossPanels) */
struct HopParams {
    u8 hopLimit;        /* 0 = unlimited */
    u8 resolvesLanding; /* 0: bounce at the field edges, else resolve the landing panel */
    u8 duration;        /* frames per hop */
};

/* a list of data to copy or unpack; a source of 0 ends it (decompAndCopyData) */
typedef struct {
    u32 header; /* bits 8-31: a byte count for the unpacked data */
    u8 data[];
} UnpackBuffer;

typedef struct {
    const u8 *source;     /* zero ends the list; may carry COPY_SOURCE_COMPRESSED */
    u8 *dest;
    UnpackBuffer *buffer; /* compressed entry: where to unpack; plain entry: holds the byte count */
} CopyListEntry;

/* Choice submenu work data, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Phase;
    u8 pad_02[2];
    u8 Choice;
    u8 unk_05;
    u8 PreviousChoice;
} ChoiceMenuRecord;

/* one element of the output list, layout as this function uses it */
typedef struct {
    u16 keyItemId;
    u16 surplusCount;
} KeyItemSurplus;

/* PET menu state, as the menu and its handlers use it. */
typedef struct {
    u8 unk_00;
    u8 SubState; /* 0x01 */
    u8 pad_02[2];
    u8 unk_04;
    u8 pad_05[1];
    u8 unk_06;
    u8 unk_07;
    u8 pad_08[8];
    s16 BackgroundColumn; /* 0x10 */
} PetMenuState;

/* an object of the table unk_20251A0; Busy is not 0 until it has finished (battleObject_releaseChipSlotsIfReady_812996C) */
typedef struct {
    u8 pad_00[7];
    u8 Busy;
} SlotObject;

/* the outline points of the tornado ring (weatherComp_isTornadoInRing_809022C) */
enum { TORNADO_RING_CAPACITY = 30 };
typedef struct {
    s16 x[TORNADO_RING_CAPACITY];
    s16 y[TORNADO_RING_CAPACITY];
} TornadoRing;

/* a panel must have the required flags and none of the forbidden ones (aiAttack_dashAcrossPanelsTick_80F1C78) */
typedef struct {
    u32 required;
    u32 forbidden;
} DashPanelFilter;

/* the first two bytes of the link buffer (link_resetHardwareAndClearLinkBuffers_81440D8) */
typedef struct {
    u8 unk_00;
    u8 unk_01;
} LinkBufferHeader;

#define battle_object_state_handlers ((u32 *)(uintptr_t)A_BATTLE_OBJECT_STATE_TABLE)   /* the handler of each object state (battle_objectFrameUpdate) */
#define TextScriptBattleRunDialog ((u16 *)(uintptr_t)A_TextScriptBattleRunDialog)   /* text archive of the run-from-battle dialog (battlePickTwoGridItems) */
#define TextScript8736D74 ((u16 *)(uintptr_t)A_TextScript8736D74)   /* text archive of the panel target cursor (battle_panelTargetCursorUpdate) */
#define eTextScript2030860 ((u16 *)(uintptr_t)A_eTextScript2030860)   /* text archive unpacked in RAM (battlePickTwoGridItems) */
#define map_name_tiles ((SpriteTileRow *)(uintptr_t)A_byte_200C620)   /* the drawn tiles of the map name (drawCurrentMapName_811F08C) */
#define map_name_text_buffer ((u32 *)(uintptr_t)A_eMapNameTextGfxBuffer)   /* the text renderer's buffer of the map name (drawCurrentMapName_811F08C) */
#define uni_send_block ((u8 *)(uintptr_t)A_byte_2010390)   /* the block for uni-directional sending: byte 0 counts the blocks (rfu_clearBufferAndCopyData_8147F00) */
#define shop_list_entries ((ShopListEntry *)(uintptr_t)A_byte_2019A00)   /* the list that the shop menu shows (shop_buildFilteredList_8047B88) */
#define byte_802679B ((PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(uintptr_t)A_byte_802679B)   /* the panels that the beast jump looks at, as offsets (battle_beastJumpLockOn_8026554) */
#define byte_8033F50 ((u16 *)(uintptr_t)A_byte_8033F50)   /* the tilemap of the map name window (RenderMapName_8033EE8) */
#define byte_80DACC0 ((s8 *)(uintptr_t)A_byte_80DACC0)   /* column and row offsets of the 3x3 panels, up to an end mark (battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C) */
#define dash_panel_filters ((DashPanelFilter *)(uintptr_t)A_byte_80F1D20)   /* which panels a dash may enter, one filter per alliance (aiAttack_dashAcrossPanelsTick_80F1C78) */
#define byte_8105768 ((u8 *)(uintptr_t)A_byte_8105768)   /* the attack list of this turn choice (ai_falzar_advanceTurnAndStartAttack_81054D8) */
#define t4_chip_pack ((ChipIconListEntry *)(uintptr_t)A_unk_2023FB0)   /* the chip pack of the folder screen (t4_refreshChipPackBuffer) */
#define t4_chip_pack_hits ((Rec_unk_20343E0 *)(uintptr_t)A_unk_2024370)   /* the tally of that chip pack's keys (t4_refreshChipPackBuffer) */
#define folder_chip_lists ((struct FolderChipEntry *const *)dword_8134E94)   /* the chip lists that a marked chip's list number names (folder_moveSelectedChip_8134ADC) */
#define npc_group_lists ((const u32 *const *)(uintptr_t)A_off_813866C)   /* the NPC list of each group (ow_scriptOpSpawnNpcGroup) */
#define event_scene_effects ((EmotionRecord *)(uintptr_t)A_byte_8128CB0)   /* the effects that the event scene starts with (init_eventSceneState) */
#define scene_effects_after_fade ((EmotionRecord *)(uintptr_t)A_byte_8129150)   /* the effects of the scene after the fade (battle_initSceneAfterFadeCheck_812FDC0) */
#define full_cutscene_effects ((EmotionRecord *)(uintptr_t)A_byte_8129158)   /* the effects of the full cutscene (battle_initFullCutscene_81292D8) */
#define navi_heal_effects ((EmotionRecord *)(uintptr_t)A_byte_813683C)   /* the effects of the navi heal cutscene (pet_naviHealCutsceneStep) */
#define dword_80DACB0 ((u32 *)(uintptr_t)A_dword_80DACB0)   /* panel filter words per team (battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C) */
#define off_800F414 ((u32 *)(uintptr_t)A_off_800F414)   /* one turn handler table per actor type (battleObject_initMoveStep_80178D4) */
#define camera_update_handlers ((u32 *)(uintptr_t)A_off_8030068)   /* the handler of each camera position mode (camera_init_802FF4C) */
#define event_gfx_anim_scripts ((u32 *)(uintptr_t)A_off_80353FC)   /* the graphics animations of the event objects (ow_loadEventGfxAnims) */
#define off_80D33F4 ((u32 *)(uintptr_t)A_off_80D33F4)   /* panel filter words per team (battle_findNearestPanelInColumns_80D3374) */
#define static_actor_handlers ((u32 *)(uintptr_t)A_off_80D7798)   /* the handler of each action of a static actor (battle_updateStaticActor) */
#define off_8109784 ((u32 *)(uintptr_t)A_off_8109784)   /* panel filter words per team (ai_checkPanelReachMask) */
#define start_screen_gfx_transfers ((u32 *)(uintptr_t)A_pt_802F5F0)   /* the graphics transfers of the start screen (startScreen_initGfx_802F574) */
#define link_receive_buffer_header ((LinkBufferHeader *)(uintptr_t)A_unk_200F44C)   /* the first bytes of the link buffer (link_resetHardwareAndClearLinkBuffers_81440D8) */
#define unk_200FE90 ((u8 *)(uintptr_t)A_unk_200FE90)   /* a slot buffer of the wireless link (rfu_initCommState) */
#define unk_200FFF0 ((u8 *)(uintptr_t)A_unk_200FFF0)   /* a slot buffer of the wireless link (rfu_initCommState) */
#define unk_2010350 ((Rec_fill_record_record *)(uintptr_t)A_unk_2010350)   /* the record that rfu_initLinkSession_8147F98 fills */
#define panel_count_rolls ((const u8 *)(uintptr_t)A_byte_80C7B50)   /* how many panels a roll of 0 to 7 gives: a row for the mode with fewer panels, a row for the other (object_pickRandomTargetPanels) */
#define byte_80129E4 ((const u8 *)(uintptr_t)A_byte_80129E4)   /* hit element flags of each chip parameter key (somethingWriteChipParams_80126E4) */
#define player_text_buffers ((const u32 *)(uintptr_t)A_off_811AA90)   /* the text tile buffer of each player slot (battle_renderPlayerStateText_811AA4C) */
#define player_text_vram ((const u32 *)(uintptr_t)A_byte_811AAA0)   /* the OBJ VRAM address of the text of each player slot (battle_renderPlayerStateText_811AA4C) */
#define attack_phase_handlers ((const u32 *)(uintptr_t)A_off_80C2868)   /* the handler of each phase (battleObject_dispatchAttackPhase_80C2854) */
#define element_pair_phase_handlers ((const u32 *)(uintptr_t)A_off_80E9368)   /* the handler of each phase (battle_objDispatchPhaseUpdate) */
#define link_packet_words ((u32 *)(uintptr_t)A_dword_203CBE0)   /* the words of the link packet (battle_exchangeLinkPackets_801FF18) */
#define panel_type_flags_rom ((const u32 *)(uintptr_t)IWRAM_ROM(A_word_3007924))   /* ROM copy of word_3007924: the panel flags of each panel type (_object_updatePanelParameters) */
#define anim_frame_sources_rom ((const u32 *)(uintptr_t)IWRAM_ROM(A_off_3006EEC))   /* ROM copy of off_3006EEC: the frame data address of each queued animation (sprite_queueAnimData) */
#define byte_813313C ((EmotionRecord *)(uintptr_t)A_byte_813313C) /* records the chip select screen spawns */
#define byte_8129150 ((EmotionRecord *)(uintptr_t)A_byte_8129150) /* records the link gate scene spawns */
#define eTextScript201C700 ((u16 *)(uintptr_t)A_eTextScript201C700) /* text script buffer */
#define eStructSpawnRecordsA_812F05C ((EmotionRecord *)(uintptr_t)A_eStructSpawnRecordsA_812F05C) /* walked by battle_spawnEStructRecordsFromTable_80465A0 */
#define eStructSpawnRecordsB_812F064 ((EmotionRecord *)(uintptr_t)A_eStructSpawnRecordsB_812F064) /* walked by battle_spawnEStructRecordsFromTable_80465A0 */
#define dword_80FD2E0 ((const u8 *)(uintptr_t)A_dword_80FD2E0) /* AI value by difficulty tier (battle_getAiTierByteWithFlagBonus_80FD2C0) */
#define tornado_ring (*(TornadoRing *const *)(uintptr_t)A_dword_808FDBC)   /* the ring that this ROM word points to (weatherComp_isTornadoInRing_809022C) */
#define ai_selection_table (*(const Rec_sel_entry_battleObject_selectAIDataHandler_81347A4_table_base *const *)(uintptr_t)A_off_81348D4)   /* the table that this ROM word points to (battleObject_selectAIDataHandler_81347A4) */
#define gui_sprite_records ((u8 *const *)(uintptr_t)A_guiSpritePtrs)   /* the sprite data of each GUI sprite; bit 31 marks an entry without its own (initGuiSprite_8002770) */
#define allianceDependentPanelFlags_8115330 ((u32 *)(uintptr_t)A_allianceDependentPanelFlags_8115330)   /* the panel filter words per team (ai_attackVars_runMoveStep_8115272) */
#define allianceDependentPanelFlags_81156D0 ((u32 *)(uintptr_t)A_allianceDependentPanelFlags_81156D0)   /* the panel filter words per team (ai_selectAttack) */
#define byte_81156C4 ((s8 *)(uintptr_t)A_byte_81156C4)   /* the panel offsets it tries (ai_selectAttack) */
#define panel_effect_filters ((u32 *)(uintptr_t)A_byte_80E8C34)   /* the panel filter words per team (battleObject_tickPanelEffectSpread_80E8B70) */
#define temp_attack_panel_filters ((u32 *)(uintptr_t)A_byte_80ED080)   /* the panel filter words per team (aiAttack_startTempObjectAttack_80ECF48) */
#define target_panel_filters_a ((u32 *)(uintptr_t)A_byte_810CFC0)   /* the panel filter words per team, first check (sub_810CEAE) */
#define target_panel_filters_b ((u32 *)(uintptr_t)A_byte_810CFAC)   /* the panel filter words per team, second check (sub_810CEAE) */
#define bg_band_tiles ((u16 *)(uintptr_t)A_byte_2016A00)   /* tile numbers of the background band (copyBgTileBand) */
#define cleared_selection_tiles ((u16 *)(uintptr_t)A_byte_8029D64)   /* tile numbers that clear the selection (battle_customScreen_clearSelection_80279C8) */
#define colonel_action_odds ((u8 *)(uintptr_t)A_dword_8101548)   /* the table decide_colonel_turn() reads by AI version (ai_colonelDecideTurnAction_81013AA) */
#define gauge_gfx_transfers ((u32 *)(uintptr_t)A_off_801DF60)   /* the graphics transfers of the custom gauge (battle_customGaugeResetForNewTurn) */
#define cornfiesta_handlers ((u32 *)(uintptr_t)A_off_80DABFC)   /* the handler table of cornfiesta_update() (object_updateCollisionByAction) */
#define circus_man_columns ((const u8 *)(uintptr_t)A_dword_80FF664)   /* the panel column of each team (ai_circusManPickRandomColumnPanel_80FF614) */
#define byte_811EA68 ((Rec_load_gfx_anim_script *)(uintptr_t)A_byte_811EA68)   /* of the Navi select screen (ho_811ED1C) */
#define byte_811EAB8 ((Rec_load_gfx_anim_script *)(uintptr_t)A_byte_811EAB8)   /* of the Navi select screen (ho_811ED1C) */
#define byte_811EAD4 ((Rec_load_gfx_anim_script *)(uintptr_t)A_byte_811EAD4)   /* of the Navi select screen (ho_811ED1C) */
#define byte_811EAEC ((Rec_load_gfx_anim_script *)(uintptr_t)A_byte_811EAEC)   /* of the Navi select screen (ho_811ED1C) */
#define byte_811EB04 ((Rec_load_gfx_anim_script *)(uintptr_t)A_byte_811EB04)   /* of the Navi select screen (ho_811ED1C) */
#define byte_811EB5C ((Rec_load_gfx_anim_script *)(uintptr_t)A_byte_811EB5C)   /* of the Navi select screen (ho_811ED1C) */
#define byte_811EBA4 ((EmotionRecord *)(uintptr_t)A_byte_811EBA4)   /* of the Navi select screen (ho_811ED1C) */
#define dword_811F1F0 ((CornerArrowOam *)(uintptr_t)A_dword_811F1F0)   /* of the Navi select screen (ho_811ED1C) */
#define dword_811F204 ((CornerArrowOam *)(uintptr_t)A_dword_811F204)   /* of the Navi select screen (ho_811ED1C) */
#define dword_811F278 ((SpriteReplayFrame *)(uintptr_t)A_dword_811F278)   /* of the Navi select screen (ho_811ED1C) */
#define byte_8049AD8 ((const CopyListEntry *)(uintptr_t)A_byte_8049AD8)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_8089268 ((const CopyListEntry *)(uintptr_t)A_byte_8089268)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_809A2EC ((const CopyListEntry *)(uintptr_t)A_byte_809A2EC)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_809A934 ((const CopyListEntry *)(uintptr_t)A_byte_809A934)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_8128F38 ((const CopyListEntry *)(uintptr_t)A_byte_8128F38)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_812B168 ((const CopyListEntry *)(uintptr_t)A_byte_812B168)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_812B1A0 ((const CopyListEntry *)(uintptr_t)A_byte_812B1A0)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_812B1C0 ((const CopyListEntry *)(uintptr_t)A_byte_812B1C0)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_8130124 ((const CopyListEntry *)(uintptr_t)A_byte_8130124)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_8131418 ((const CopyListEntry *)(uintptr_t)A_byte_8131418)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_813E6FC ((const CopyListEntry *)(uintptr_t)A_byte_813E6FC)   /* a list of data to copy or unpack (decompAndCopyData) */
#define byte_813FDCC ((const CopyListEntry *)(uintptr_t)A_byte_813FDCC)   /* a list of data to copy or unpack (decompAndCopyData) */
#define decompInitRefTable_812D32C ((const CopyListEntry *)(uintptr_t)A_decompInitRefTable_812D32C)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs803CC88 ((const CopyListEntry *)(uintptr_t)A_initRefs803CC88)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs803D2F0 ((const CopyListEntry *)(uintptr_t)A_initRefs803D2F0)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs803FCA4 ((const CopyListEntry *)(uintptr_t)A_initRefs803FCA4)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs_802B070 ((const CopyListEntry *)(uintptr_t)A_initRefs_802B070)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs_802FCD8 ((const CopyListEntry *)(uintptr_t)A_initRefs_802FCD8)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs_8034338 ((const CopyListEntry *)(uintptr_t)A_initRefs_8034338)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs_80386E4 ((const CopyListEntry *)(uintptr_t)A_initRefs_80386E4)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs_8038F40 ((const CopyListEntry *)(uintptr_t)A_initRefs_8038F40)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs_80946D4 ((const CopyListEntry *)(uintptr_t)A_initRefs_80946D4)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs_809A318 ((const CopyListEntry *)(uintptr_t)A_initRefs_809A318)   /* a list of data to copy or unpack (decompAndCopyData) */
#define initRefs_809A344 ((const CopyListEntry *)(uintptr_t)A_initRefs_809A344)   /* a list of data to copy or unpack (decompAndCopyData) */
#define off_8047494 ((const CopyListEntry *)(uintptr_t)A_off_8047494)   /* a list of data to copy or unpack (decompAndCopyData) */
#define off_812B08C ((const CopyListEntry *)(uintptr_t)A_off_812B08C)   /* a list of data to copy or unpack (decompAndCopyData) */
#define off_812B0E8 ((const CopyListEntry *)(uintptr_t)A_off_812B0E8)   /* a list of data to copy or unpack (decompAndCopyData) */
#define off_8136EC8 ((const CopyListEntry *)(uintptr_t)A_off_8136EC8)   /* a list of data to copy or unpack (decompAndCopyData) */
#define team_sprite_priorities ((const u8 *const *)(uintptr_t)A_off_8116EB8)   /* draw priority by variant, one table per team (battle_objectInit_8116E30) */
#define team_slot_values ((const u32 *const *)(uintptr_t)A_off_8116EC8)   /* slot value by variant, one table per team (battle_objectInit_8116E30) */
#define team_palette_banks ((const u8 *const *)(uintptr_t)A_off_8116EEC)   /* palette bank by variant, one table per team (battle_objectInit_8116E30) */
#define team_sub_record_values ((const u8 *const *)(uintptr_t)A_off_8116EFC)   /* sub-record field by variant, one table per team (battle_objectInit_8116E30) */
#define ai_step_tables ((u32 *const *)(uintptr_t)A_off_80F23AC)   /* the step table of each AI index (battleObject_runTableDrivenAiTick_80F2354) */
#define folder_screen_entries ((ChipFolderEntry *)(uintptr_t)A_unk_2023FB0)   /* the chip entries of the folder screen (battle_drawFolderScreen) */
#define iChipSelectFolderPanelTileIds ((u16 *)(uintptr_t)A_iChipSelectFolderPanelTileIds)   /* tile numbers of the folder screen (battle_drawFolderScreen) */
#define folder_chip_slots ((FolderChipSlot *)(uintptr_t)A_unk_20244C8)   /* the chip picture slots of the folder screen (battle_drawFolderScreen) */
#define folder_tile_pairs ((ChipTilePair *)(uintptr_t)A_unk_2024500)   /* the chip tile pairs of the folder screen (battle_drawFolderScreen) */
#define fixed_gui_slot_values ((const u32 *)(uintptr_t)A_byte_811DA68)   /* the slot value of each GUI sprite; its bytes are also read as palette banks (battle_fixedPosGuiSpriteInit_811DA00) */
#define bbs_board_copy_lists ((const CopyListEntry *const *)(uintptr_t)A_off_813E758)   /* the copy list of each board (reqBBS_vram_813E6D0) */
#define dword_8127D98 ((const CopyListEntry *)(uintptr_t)A_dword_8127D98)   /* a list of data to copy or unpack (decompAndCopyData) */
#define off_8127D78 ((const CopyListEntry *)(uintptr_t)A_off_8127D78)   /* a list of data to copy or unpack (decompAndCopyData) */
#define launch_alliance_masks ((const u32 *)(uintptr_t)A_byte_80F98B8)   /* the alliance mask of each side (aiAttack_launchAndMoveTick_80F97C0) */
#define intro_reveal_oam_entries ((u16 *)(uintptr_t)A_byte_8124A8C)   /* object entries of the intro reveal (battle_queueIntroRevealOamEntries_812674C) */
#define intro_reveal_anim_table ((u8 *)(uintptr_t)A_dword_8124A94)   /* animation table of the intro reveal (battle_queueIntroRevealOamEntries_812674C) */
#define thrown_projectile_steps ((const u32 *)(uintptr_t)A_off_80D9B20)   /* step table of the thrown projectile (battleObject_thrownProjectileHitHandler) */
#define marked_slot_objects ((SlotObject **)(uintptr_t)A_unk_20251A0)   /* the objects of the table unk_20251A0 while bit 31 marks them (battleObject_releaseChipSlotsIfReady_812996C) */
#define folder_chip_icon_vram ((u32 *)(uintptr_t)0x06006C00u)   /* VRAM tiles of the chip icons in the folder slots */
#define folder_screen_icon_vram ((u32 *)(uintptr_t)0x06007000u)   /* VRAM tiles of the icons the folder screen redraws */
#define packed_sprite_lists ((const u32 *const *const *)(uintptr_t)A_SpritePointersList)   /* the lists of SpritePointersList: bit 31 of an entry marks packed data */
#define cgb_sound_state (*(Rec_init_cgb_sound_state_ptr **)(uintptr_t)A_byte_3007FF0)   /* the sound state that this BIOS word points to (cgbSoundInit_814EB84) */
/* the same for tables in the code that runs from IWRAM, read at their ROM copy */
#define byte_8112254 ((const u8 *)(uintptr_t)A_byte_8112254)   /* per AI version, sub_811239A: damage */
#define byte_811225A ((const u8 *)(uintptr_t)A_byte_811225A)   /* ... and sub step index */
#define byte_8112266 ((const u8 *)(uintptr_t)A_byte_8112266)   /* ... and step timer */
#define byte_811226C ((const u8 *)(uintptr_t)A_byte_811226C)   /* ... and attack duration */
#define byte_8112272 ((const u8 *)(uintptr_t)A_byte_8112272)   /* ... and timer or cycles */
#define byte_8115980 ((const u32 *)(uintptr_t)A_byte_8115980)   /* per AI version, ai_initAttackTargetNearestEnemy: damage and extra damage */
#define byte_811599E ((const u8 *)(uintptr_t)A_byte_811599E)   /* ... and step timer */
#define byte_81159A4 ((const u8 *)(uintptr_t)A_byte_81159A4)   /* ... and charge cycles */
#define byte_81159AA ((const u8 *)(uintptr_t)A_byte_81159AA)   /* ... and attack duration */
#define byte_8113D8A ((const u8 *)(uintptr_t)A_byte_8113D8A)   /* 0x08113D8A attack numbers by navi version */
#define byte_8113DA8 ((const u8 *)(uintptr_t)A_byte_8113DA8)   /* 0x08113DA8 attack numbers by navi version */
#define byte_8113DB0 ((const u8 *)(uintptr_t)A_byte_8113DB0)   /* 0x08113DB0 attack numbers by navi version */
#define byte_3007444 ((const u8 *)(uintptr_t)IWRAM_ROM(A_byte_3007444))   /* 5 x 5 element multipliers (getPrimaryElementWeaknessMultipler_3007432) */
#define byte_3006F6C ((const u8 *)(uintptr_t)IWRAM_ROM(A_byte_3006F6C))   /* bytes per tile descriptor type (sprite_skipTileDescriptorByType_3006F5C) */
/* object_attachToEUnkBattleObjectLinkedList_8003400 */
typedef struct {
    u32 object_or_node;
    u32 value_or_list_head;
    u32 mask_or_next_node;
    u32 cmp_a;     /* operands for SET_FLAGS_CMP: sets C and V */
    u32 cmp_b;
    u32 nz_value;  /* value for SET_FLAGS_NZ: sets N and Z */
} AttachOutcome;

/* sprite_makeUnscalable */
typedef struct {
    u32 value;          /* first output: sprite flags (unscaled) or bit index (scaled) */
    u32 mask_or_addr;   /* second output: scale mask (unscaled) or flag word address (scaled) */
    u32 flag_word;      /* third output: flag word after the clear (scaled), else the one passed in */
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
    u32 count_address_or_queue_word;   /* address of the queue count when it is full, else the word queued */
    u32 flag_a, flag_b;   /* flag source for the adapter */
} GfxQueueResult_QueueEightWordAlignedGFXTransfer;

/* ReadNPCScriptWord */
struct NPCScriptWord {
    u16 *value;
    u32 byte0;
    u32 byte1;
    u32 byte2;
};

/* SetEventFlagRange */
typedef struct {
    u32 last_mask;  /* bit mask of the last flag set */
    u32 remaining;  /* loop counter after the final decrement */
    u8 *last_byte;  /* address of the byte holding the last flag */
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
    u32 x_or_tiles;   /* the cursor X, or the address of its frame tiles */
    u32 r1;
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
    ActiveChipEntry *entry;   /* address of the requested slot's entry */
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

/* the wireless link menu (asm03_1_1.c) and lobby (asm03_2.c) */
/* Chatbox scripts the link menu shows, named after the place that shows them. */
enum {
    LINK_SCRIPT_STARTED = 0x0A,
    LINK_SCRIPT_PLAYER_LIST = 0x0B,
    LINK_SCRIPT_SLOT_CONFIRMED = 0x0D,
    LINK_SCRIPT_NO_PLAYERS = 0x0E,
    LINK_SCRIPT_DISCONNECTED = 0x0F,
    LINK_SCRIPT_ENDED_FLAG_20 = 0x10,
    LINK_SCRIPT_ENDED = 0x11,
    LINK_SCRIPT_START_FAILED = 0x13
};

/* Values the link menu stores in JumpOffset01: offsets into its table of step functions. */
enum {
    LINK_MENU_CHECK_ADAPTER = 0x08,
    LINK_MENU_ADAPTER_READY = 0x0C,
    LINK_MENU_START_FAILED = 0x10,
    LINK_MENU_SESSION_STARTED = 0x18,
    LINK_MENU_WAIT_PLAYERS = 0x1C,
    LINK_MENU_PLAYER_LIST = 0x20,
    LINK_MENU_AFTER_CHATBOX_FLAG_80 = 0x24,
    LINK_MENU_SLOT_CONFIRMED = 0x2C,
    LINK_MENU_SLOT_GONE = 0x30,
    LINK_MENU_BACK_TO_LIST = 0x34,
    LINK_MENU_DISCONNECTED = 0x38,
    LINK_MENU_BATTLE_START = 0x3C,
    LINK_MENU_CANCELLED = 0x48,
    LINK_MENU_LINK_ENDED = 0x4C,
    LINK_MENU_REQUEST_1 = 0x50,
    LINK_MENU_REQUEST_2 = 0x58,
    LINK_MENU_FADE_5C = 0x5C,
    LINK_MENU_FADE_64 = 0x64,
    LINK_MENU_LEFT = 0x68
};

enum {
    LINK_FADE_FAILED = 8, /* screen fade when the link cannot start */
    LINK_FADE_WAIT_OVER = 12,
    LINK_FADE_BATTLE = 0x2C,
    LINK_FADE_TIMER = 16
};

/* Link status flags, named after what the link menu does when they are set. */
enum {
    LINK_STATUS_CONFIRMED = 0x04,
    LINK_STATUS_CANCELLED = 0x08,
    LINK_STATUS_BATTLE_READY = 0x10, /* the lobby: connected */
    LINK_STATUS_20 = 0x20,
    LINK_STATUS_WAIT = 0x40,
    LINK_STATUS_80 = 0x80,
    LINK_STATUS_SLOT_CONFIRMED = 0x100
};

/* Values the lobby menu stores in JumpOffset01: offsets into its table of step functions. */
enum {
    LOBBY_ADAPTER_READY = 0x0C,
    LOBBY_START_FAILED = 0x10,
    LOBBY_SESSION_STARTED = 0x18,
    LOBBY_WAIT_PLAYERS = 0x1C,
    LOBBY_AFTER_CHATBOX_FLAG_80 = 0x24,
    LOBBY_DISCONNECTED = 0x38,
    LOBBY_CANCELLED = 0x3C,
    LOBBY_CONNECTED = 0x44,
    LOBBY_REQUEST_1 = 0x4C,
    LOBBY_FADE_50 = 0x50,
    LOBBY_REQUEST_2 = 0x54,
    LOBBY_FADE_58 = 0x58,
    LOBBY_FADE_60 = 0x60,
    LOBBY_FADE_68 = 0x68
};

enum { LINK_REQUEST_1 = 1, LINK_REQUEST_2 = 2 }; /* what the link step reports when it is not busy */

enum {
    LINK_CHATBOX_FLAG_08 = 0x08, /* chatbox flags the link menus wait for */
    LINK_CHATBOX_FLAG_80 = 0x80,
    LINK_NO_PLAYERS_TIMEOUT = 0x1E
};

/* t3_runStateHandler */
typedef struct {
    bool new_step;   /* the link step reported a request and the menu moved on */
    u32 sound_param; /* the word the connection tick leaves for the next sound the caller queues */
} LinkRequestStep;

/* t3_timerElapsed */
typedef struct {
    u32 compared;
    u32 elapsed;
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

/* AddRandomVarianceToTwoCoords */
typedef struct {
    u32 x;
    u32 y;
    u32 kept_a;
    u32 kept_b;
    u32 kept_c;
    u32 kept_d;
} VarianceResult;

/* CheckIfOpposingAllianceInObjectRow */
typedef struct {
    u32 panelX;  /* 0 if no opposing panel was found */
    u32 panelY;  /* when not found: whatever the last panel check left in r1 */
} OpposingRowPanel;

/* ConvertGroundmanMinigameGridCoordsToMapCoords */
typedef struct {
    u32 x;
    u32 y;
} MapCoords;

/* CopyByEightWords */
typedef struct {
    u32 src;
    u32 dest;
    u32 size;
    u32 carried_word; /* handed through unchanged */
    u32 num_words;
    bool carry;
} CopyByEightWordsResult;

/* DecompressTextArchiveForCutscene */
typedef struct {
    u32 result;
    u32 aux_a;
    u32 aux_b;
    u32 aux_c;
} ArchiveDecompressResult;

/* FindOpponentPanelXYForThunderObject */
typedef struct {
    u32 panel_x;
    u32 panel_y;
    u32 caller_panel_flags;
    u32 caller_panel_x;
    u32 caller_panel_y;
} PanelXYResult;

/* GetGroundmanMinigameProgGridCoordsAndTextScriptIndex */
typedef struct {
    u32 text_script_index;
    u32 grid_coord;
} groundman_grid_lookup_result;

/* GiveZenny */
typedef struct {
    u32 status;     /* r0 */
    u32 new_balance;         /* new balance after a deposit */
    u32 game_state_address;         /* game state address after a deposit */
    u32 deposit_status;         /* copy of the status after a deposit */
} GiveZennyResult;

/* Initialize_eStruct200a6a0 */
typedef struct {
    u32 second_word;      /* the word stored at offset 8, left in r1 */
    u32 struct_word_0C;   /* the word stored at offset 0x0C of eStruct200a6a0 */
} InitEStructResult;

/* LoadBGAnimData */
typedef struct {
    u32 status, load_word, load_address, anim_result;
    u32 cv_lhs, cv_rhs;
    u32 nz_value;
} BGAnimLoadResult;

/* MapScriptSubCmd_free_all_spawned_ow_map_objects */
typedef struct {
    u32 end_offset;
    u32 script_pos;
} FreeMapObjectsResult;

/* MapScriptSubCmd_free_ow_map_object */
typedef struct {
    u32 r1, r4, r5, r7;
} FreeOwMapObjectResult;

/* MapScriptSubCmd_spawn_ow_map_object */
typedef struct {
    u32 word_param;
    u32 cutscene_state;
    u32 next_command;
} OwMapObjectSpawnResult;

/* MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc */
typedef struct {
    u32 x, y, z;      /* exit r1..r3: the position the object was spawned at */
    u32 arg_word;     /* exit r4: the script word handed to the spawner */
    u32 slot_addr;    /* exit r6: cutscene-state slot that now holds the object */
} SpawnRelativeResult;

/* PlayMusic */
typedef struct {
    u32 result;              /* song value returned to the caller */
    u32 preserved_1;         /* entry value of the first passthrough value */
    u32 preserved_2;         /* entry value of the second passthrough value */
    u32 preserved_3;         /* entry value of the third passthrough value */
    u32 flag_lhs, flag_rhs;  /* operands for SET_FLAGS_CMP that give the wanted C and V */
} play_music_result;

/* STWI_init */
typedef struct {
    u32 failed;   /* 1 if the request was refused */
    u32 callback_or_sio_control;   /* the ready callback or work address when refused, else the SIO control value */
    u32 sending_or_callback;   /* the library's sending flag, or the ready callback */
} StwiInitResult;

/* STWI_reset_ClockCounter */
typedef struct {
    u32 r1;
    u32 r3;
} ClockResetRegs;

/* STWI_restart_Command */
typedef struct {
    u32 r2, r3;        /* what the original leaves in r2/r3 */
    u32 flagA, flagB;  /* operands whose ADDS gives the final C and V flags */
} RestartResult;

/* STWI_send_DataRxREQ */
typedef struct {
    u32 r1;
    u32 cv_lhs, cv_rhs; /* a CMP of these gives the final C and V */
    u32 nz_value;       /* a value with the final N and Z */
} DataRxReqResult;

/* STWI_send_MS_ChangeREQ */
typedef struct {
    u32 r1;     /* value left in r1 */
    u32 cmp_a;  /* CMP operands that reproduce the flags */
    u32 cmp_b;
} StwiChangeReqResult;

/* STWI_set_timer */
typedef struct {
    u32 r1;         /* InterruptMasterEnableRegister address, left in r1 */
    u32 r2;         /* IRQ acknowledge register address, left in r2 */
    u32 r3;         /* timer selector, left in r3 */
    u32 flags_lhs;  /* CMP operands that reproduce the final N/Z/C/V */
    u32 flags_rhs;
} StwiTimerResult;

/* SetBGScrollCallbacks */
typedef struct {
    u32 previous_handler;   /* previous HBlank handler, or the HBlank argument when nothing is installed */
    u32 extra_a;            /* unchanged input, or the interrupt call's second result */
    u32 extra_b;            /* unchanged input, or the interrupt call's third result */
} BGScrollResult;

/* SetBeastOutCounterTo3 */
typedef struct {
    u32 first, second, third;
} BeastOutCounterResult;

/* SetScreenFade */
typedef struct {
    u32 fade_index;
    u32 timer;          /* the timer as stored (0xFF becomes 0x100) */
    u32 fade_params;          /* address of the fade parameters, 0 when no fade was started (index 0xFF) */
    u32 slot_offset;          /* offset of the fade slot */
    u32 cmpLhs;      /* operands giving the flags the original leaves behind */
    u32 cmpRhs;
    u32 done_mask;   /* all ones; 0 in FADE_NOT_CALLED, where r1 to r3 keep what they held */
} ScreenFadeResult;

/* For an adapter: what a register holds after a call that sets it on one path only. */
static inline u32 set_or_kept(bool set, u32 value, u32 before) {
    return set ? value : before;
}

#define SCREEN_FADE_NONE 0xFFu /* the fade index that starts no fade */
/* One entry of the fade parameter table. */
typedef struct {
    u32 FirstPalette;  /* address */
    u32 SecondPalette; /* address */
    u32 Unused_08;
    u8 Unk_0c;
    u8 Unk_0d;
    u8 Unk_0e;
    u8 Unk_0f;
} FadeParams;
/* The fade parameter table as words: fade indexes count words, four to an entry. */
#define fade_params_words ((const u32 *)(uintptr_t)A_off_8006040)

/* What a step returns that did not call SetScreenFade. */
#define FADE_NOT_CALLED ((ScreenFadeResult){ .done_mask = 0 })

/* Sio32IDMain */
typedef struct {
    u32 result;  /* partner ID (or 0 for the "busy/wait" paths) */
    u32 stage;   /* stage byte as it was on entry */
} Sio32Result;

/* StartBattle */
typedef struct {
    u32 r2;
    u32 r3;
    u32 r10;
} StartBattleResult;

/* TakeItem */
typedef struct {
    u32 result;     /* one of the TAKE_ITEM_* codes */
    u32 keyItems;   /* base address of the key item table, returned to the caller */
} TakeItemResult;

/* __umodsi3 */
typedef struct {
    u32 remainder;   /* r0 */
    u32 quotient;    /* r2: quotient bits of the last pass, masked to 0xE0000000 */
    u32 mark;        /* r12: bit weight of the last pass */
} UnsignedModResult;

/* _object_setPanelType */
typedef struct {
    u32 old_type_or_index; /* the panel's former type; the last index checked when no type was changed */
    u32 flag_value;        /* value whose sign and zero flags match the original's */
} SetPanelTypeResult;

/* aiAttackForwardToType5E_80FF7A4 */
typedef struct { u32 spawn_result, linked_object; } call_sub_80D036C_result;

/* aiAttackStep_panelSelect_8109820 */
typedef struct {
    u32 step_value;
    u32 step_extra;
    u32 object_address;
    u32 ai_address;
} AiAttackStepResult;

/* aiAttack_armTargetPanelAndTick_80FFE72 */
typedef struct { u32 battle_obj; u32 result; } AttackTickResult_aiAttack_armTargetPanelAndTick_80FFE72;

/* aiAttack_chargeWindupStepTick_81029AA */
typedef struct {
    u32 returnValue; /* the new step timer, or the hit element id once the delay has elapsed */
    u32 timer;       /* the new step timer, compared against the delay (C/V flags) */
    u32 nzResult;    /* result of the last flag-setting instruction (N/Z flags) */
} AttackStepResult_sub_81029AA;

/* aiAttack_clearInvulnerabilityAndExit_80EEB18 */
typedef struct {
    u32 r0;      /* value for r0 */
    u32 flag_a;  /* SET_FLAGS_ADD(flag_a, flag_b) gives the NZCV */
    u32 flag_b;
} AiClearResult;

/* aiAttack_countdownEffectAndEndAttack_80EF248 */
typedef struct {
    u32 result;                 /* first result value: timer or exit value */
    u32 arg_a, arg_b, arg_c;    /* further result values */
    u32 pass_through_d;         /* fourth input, returned unchanged */
    u32 exit_param;             /* exit parameter, returned as it came in */
    u32 vars_addr;              /* attack vars address */
    u32 cmp_a, cmp_b;           /* operands for SET_FLAGS_ADD (N/Z/C/V) */
} CountdownResult_aiAttack_countdownEffectAndEndAttack_80EF248;

/* aiAttack_countdownThenAdvanceHit_810298C */
typedef struct {
    u32 timerOrHitElement; /* timer left after this tick, or hit element 4 when it ran out */
    u16 timerBefore;       /* step timer before this tick, for the C/V flags */
} StepTimerTick_sub_810298C;

/* aiAttack_initVarsAndStart_80116AE */
typedef struct {
    u32 r4;
    u32 r7;
} SavedRegs_aiAttack_initVarsAndStart_80116AE;

/* aiAttack_landAndSpawnImpactEffect_80EE92C */
typedef struct {
    u32 timer_or_next_step;             /* remaining timer, or the value stored in AttackStep; N/Z follow it */
    u32 cmp_a, cmp_b;   /* a comparison that yields the final C and V flags */
} LandingResult_aiAttack_landAndSpawnImpactEffect_80EE92C;

/* aiAttack_launchAttackStep_80ED3B6 */
typedef struct {
    u32 r4;   /* entry r4, restored on exit (the original pops it) */
    u32 r7;   /* attack-vars pointer, restored on exit */
} AttackRestore;

/* aiAttack_pickRandomAlliancePanel_810E3A0 */
typedef struct {
    u32 panel_x;
    u32 panel_y;
    u32 quotient_or_forbidden;
} PanelPick_aiAttack_pickRandomAlliancePanel_810E3A0;

/* aiAttack_pickTargetsAndWarnPanelsTick_810831C */
typedef struct { u32 r1, r3, r5; } pick_targets_and_warn_panels_result;

/* aiAttack_playAnimThenExitTick_8102AF2 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 cmp_a;      /* SET_FLAGS_CMP operands: set C and V */
    u32 cmp_b;
    u32 zn_value;   /* SET_FLAGS_NZ value: sets N and Z */
} AttackTickResult_aiAttack_playAnimThenExitTick_8102AF2;

/* aiAttack_rollDifficultyWeightedValue_80FD376 */
typedef struct {
    u32 value;
    u32 extra;
} AiChoice;

/* aiAttack_runStepTwice_80FF680 */
typedef struct { u32 r1, r5; } call_sub_80D01C8_result;

/* aiAttack_setSubStepVelocityAndTimer_80FCF36 */
typedef struct {
    s32 dx;
    s32 dy;
} StepDirection;

/* aiAttack_spawnAttackObject_810F33C */
typedef struct {
    u32 step_value, r3, r4, r5, r6, r7;
} spawn_attack_result;

/* aiAttack_spawnChildAtTargetPanel_80D5EB0 */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
} SpawnChildResult_sub_80D5EB0;

/* aiAttack_spawnChildAttackAtPanel_80D63FC */
typedef struct {
    u32 r1;
    u32 r2;
    u32 parent;
} AttackSpawnRegs;

/* aiAttack_spawnObjectsThenCountdown_80FFEC0 */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} SpawnCountdownResult;

/* aiAttack_spawnPanelHitEffect_8113C84 */
typedef struct {
    u32 r1;
    u32 r2;
} PanelHitRegs;

/* aiAttack_spawnPatternStepHits_8102B84 */
typedef struct {
    u32 r3;
    BattleObject *r5;
    AIAttackVars *r7;
} PanelAttackState;

/* aiAttack_spawnTempObjectThenCountdown_80ED9CC */
typedef struct {
    u32 last_value;
    u32 kept_first;
    u32 attack_vars;
} spawn_countdown_result;

/* aiAttack_tickRecoverAndExitState_80EE7A0 */
typedef struct {
    u32 r0, r1;
    u32 nzValue;        /* value whose sign/zero give the final N and Z */
    u32 cmpLhs, cmpRhs; /* comparison that gives the final C and V */
} RecoverTickResult;

/* aiAttack_tickStepTimerAndExit_80ED998 */
typedef struct {
    u32 resultValue;
    u32 nzValue;
    u32 carryLhs;
    u32 carryRhs;
} StepTimerExit;

/* aiAttack_windupAndCollectTargetPanels_81023C0 */
typedef struct {
    u32 r1;
    u32 r3;
    u32 object;  /* address of the attacking object */
} AttackWindupResult_aiAttack_windupAndCollectTargetPanels_81023C0;

/* aiAttack_windupTick_80EBD3C */
typedef struct {
    u32 name_id;
    u32 ai_data_value;
} WindupTickResult;

/* aiStepPanelTowardTarget_810DB20 */
typedef struct { u32 x; u32 y; } PanelStepResult_aiStepPanelTowardTarget_810DB20;

/* ai_DealQueuedAttackDamage_8112F34 */
typedef struct {
    u32 object, status, extra, keep_a, flags, keep_b;
} AiDealDamageRegs;

/* ai_attackBlinkStep */
typedef struct { u32 collision_data, old_panel_y; } AttackBlinkStepResult;

/* ai_attackChargeLineStep */
typedef struct {
    u32 row;
    u32 direction;
} ChargeLineResult;

/* ai_attackChargeStep */
typedef struct {
    u32 r1;
    u32 r3;
} AttackChargeRegs;

/* ai_attackCycleElement */
typedef struct { u32 r1; u32 r3; } AttackCycleRegs;

/* ai_attackCycleTick */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} AttackCycleResult_ai_attackCycleTick;

/* ai_attackDelayedElementUpdate */
typedef struct {
    u32 r0;
    u32 flagsLhs;
} AttackDelayResult;

/* ai_attackDiagonalPanelSweep */
typedef struct {
    u32 panel_y;      /* panel row at exit */
    u32 object;  /* battle object at exit (r5) */
    u32 vars;    /* attack vars at exit (r7) */
} PanelSweepExit;

/* ai_attackEndTimerTick */
typedef struct {
    u32 value;       /* ticks left, or what object_exitAttackState returned */
    u32 carry_lhs;   /* operands of an addition that yields the final C and V */
    u32 carry_rhs;
    u32 nz_value;    /* a value that yields the final N and Z */
} AttackEndTickResult;

/* ai_attackFirstFrontPanel */
typedef struct {
    u32 panel_x;
} AttackFirstFrontPanelResult;

/* ai_attackFrontColumn */

/* ai_attackFrontStrikeStep */
typedef struct {
    u32 carried_value;   /* second result of the step; passed through on a quiet frame */
    u32 battle_obj;      /* the attacking battle object */
} FrontStrikeResult;

/* ai_attackHitClearState8 */
typedef struct {
    u32 state;
    u32 hitValue;
} AttackHitClearResult;

/* ai_attackHitFrontPanel */
typedef struct {
    u32 spawnedObject;
    u32 spawnedInfo;
    BattleObject *object;
} attack_hit_front_panel_result;

/* ai_attackObjectWaitAndCleanup */
typedef struct {
    u32 r0, r1, r2, r3, r6, r7;
    u32 flag_a, flag_b;   /* SET_FLAGS_ADD operands giving C and V */
    u32 flag_nz;          /* SET_FLAGS_NZ value giving N and Z */
} AttackCleanupResult;

/* ai_attackPeriodicSpawnStep */
typedef struct {
    u32 r1, r3, r5;
} AttackStepRegs_ai_attackPeriodicSpawnStep;

/* ai_attackRecoverWait */
typedef struct {
    u32 r0, r1, r2, r3, r6, r7;
    u32 flagA, flagB;   /* SET_FLAGS_ADD(flagA, flagB) reproduces C/V */
    u32 nzValue;        /* SET_FLAGS_NZ(nzValue) then reproduces N/Z */
} AttackRecoverResult;

/* ai_attackRecoveryStep */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 cvAddend1;
    u32 cvAddend2;
} AttackRecoveryResult_ai_attackRecoveryStep;

/* ai_attackReleasePhase */
typedef struct {
    u32 r0;
    u32 r1;
} AttackReleaseResult;

/* ai_attackSpawnFrontPanelTick */
typedef struct {
    u32 r4;        /* restored to its entry value (the original pops it) */
    u32 r6;        /* restored to its entry value */
    u32 r7;        /* restored to its entry value */
} FrontPanelTickResult;

/* ai_attackSpawnFrontPillarRegion */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flagAddA, flagAddB;   /* the final flags are those of flagAddA + flagAddB */
} FrontPillarResult;

/* ai_attackSpawnPanelLine */
typedef struct {
    u32 first, second, third, fourth;    /* result words, in register order */
    u32 entry_scratch_a, entry_scratch_b; /* entry values, restored on exit */
    u32 carry_lhs, carry_rhs;             /* ADDS operands whose carry and overflow give C and V */
    u32 sign_zero_source;                 /* value whose sign and zero give N and Z */
} AttackLineExit;

/* ai_attackSpawnThreeAhead */
struct AttackSpawnResult_ai_attackSpawnThreeAhead {
    u32 r1;
    u32 r2;
    u32 r4;
    BattleObject *r5;
    u32 r6;
    u32 r7;
};

/* ai_attackStateUpdate */
typedef struct {
    u32 r0;
    u32 nzValue;          /* N and Z are those of this value */
    u32 cmpLeft, cmpRight; /* C and V are those of cmpLeft - cmpRight */
} AttackStateResult;

/* ai_attackStepExitOnScratch */
typedef struct {
    u32 result;
    u32 cmp_a, cmp_b;
    u32 nz_value;
} AttackStepExit;

/* ai_attackStepOntoPanel */
typedef struct {
    u32 keepR1Mask;            /* all ones: r1 keeps the last callee's value */
    u32 r1Value;               /* used for r1 where keepR1Mask is 0 */
} AttackStepResult_ai_attackStepOntoPanel;

/* ai_attackStepPlayIntroAnim */
typedef struct {
    u32 panel_or_handler; /* panel coordinate the step worked on, or the address of its handler */
    u32 second_value; /* never set */
} IntroAnimResult;

/* ai_attackStepShoot */
typedef struct {
    u32 result;
    u32 timerBefore;  /* StepTimer before the decrement */
} ShootStepResult;

/* ai_attackStepSpawnColumnHit */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r6;
    u32 flags_lhs;
    u32 flags_rhs;
} ColumnHitStep;

/* ai_attackStepSpawnFrontHitbox */
typedef struct {
    u32 r4;
    u32 r6;
    u32 r7;
} FrontHitboxRegs;

/* ai_attackStepWaitForObject */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 carryAddA;
    u32 carryAddB;
} WaitStepResult_ai_attackStepWaitForObject;

/* ai_attackStrikeFrontPanel */
typedef struct {
    u32 cmpA, cmpB;
} StrikeStepResult;

/* ai_attackSweepFrontRow */
typedef struct {
    u32 out_r0;        /* returned in r0 */
    u32 out_r1;        /* returned in r1 */
    u32 saved_r4;      /* entry r4, restored by the original's pop */
    u32 saved_r6;      /* entry r6, restored by the original's pop */
    u32 flags_lhs;     /* operands for SET_FLAGS_CMP */
    u32 flags_rhs;
    u32 flags_result;  /* value for SET_FLAGS_NZ */
} SweepOutcome;

/* ai_attackTimeoutExit */
typedef struct {
    u32 r0;
} AttackTimeoutResult;

/* ai_attackTwoPatternPanels */
typedef struct {
    u32 r1, r2, r3, r4, r6;
} PatternAttackRegs;

/* ai_attackVarsTimerTick16 */
typedef struct {
    u32 effect_result;
    BattleObject *actor;
    u32 attack_vars;
    u32 effect_z;      /* Z value the effect spawn left, 0 when none was spawned */
} AttackVarsTickResult;

/* ai_attackVars_stepChargeAndShoot_810D808 */
typedef struct {
    u32 r1, r3, r5;
    u32 r4, r6, r7;
} ChargeStepRegs;

/* ai_attackWaitForObject */
typedef struct {
    u32 r0;
    u32 nz_operand;
    u32 cmp_a;
    u32 cmp_b;
} AttackWaitResult_ai_attackWaitForObject;

/* ai_barrageSpawnStep */
typedef struct {
    u32 last_value;
    u32 kept_first;
    u32 kept_second;
    u32 attack_vars;
} BarrageStepResult;

/* ai_beginAttack */
typedef struct {
    u32 attack_id;
    u32 target_clear_value; /* what clearing the power attack state leaves, see ClearPwrAtkResult */
    u32 last_read;          /* left by the same routine */
    bool z, n, c, v;
} call_object_setAttack0_result_ai_beginAttack;

/* ai_beginPanelSlideMove */
typedef struct {
    u32 sub_state;
    u32 row;
    u32 flag_a;   /* flag_a + flag_b reproduces the final C and V flags */
    u32 flag_b;
} PanelSlideResult;

/* ai_bossInitAttack0 */
typedef struct {
    u32 r0, r1, r2;
} BossAttack0Regs;

/* ai_bossInitAttackVarsSlot4_8100580 */
typedef struct {
    u32 r0, r1, r2;
} AiInitAttackResult;

/* ai_branchScriptOnActorsWithNonzeroParam */
typedef struct {
    u32 r1, r3, r5;
} ai_branch_regs;

/* ai_chargeShotSpawnObject_80D5D34 */
typedef struct {
    u32 firstValue, thirdValue, owner;
} SpawnResult80D5D34;

/* ai_chargeShotUpdate */
typedef struct {
    u32 last_value;
    u32 kept_first;
    u32 kept_second;
    u32 kept_third;
} ai_charge_result;

/* ai_chargeThenSpawnLinkedObject_80EE060 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;              /* value whose N/Z flags the function returns with */
    u32 addendA, addendB;     /* an addition that yields the returned C and V flags */
} ChargeSpawnResult_ai_chargeThenSpawnLinkedObject_80EE060;

/* ai_chargedAttackSpawnFollowup */
typedef struct {
    u32 r4;      /* entry value, restored (the original pops it) */
    u32 r5;      /* entry value, restored */
    u32 r7;      /* entry value, restored (the original pops it) */
    u32 cmp_a;
    u32 cmp_b;
} ChargedFollowupResult;

/* ai_checkNextPanelFlags */
typedef struct {
    u32 blocked;        /* 1 if the panel ahead is blocked, 0 otherwise */
    BattleObject *obj;            /* the battle object the check was made for */
    u32 saved_r6;       /* the caller's r6, unchanged */
} CheckNextPanelResult;

/* ai_checkUnk48FlagSet_802DD4A */
typedef struct {
    u32 flag;
    u32 copy;
} Unk48FlagResult;

/* ai_clearPwrAtkStateFromBattleObject_801011A */
typedef struct {
    u32 aiDataPtr;  /* left operand of the ADDS that produces C/V */
    u32 calleeNz;   /* a value with the same N/Z as the callee left */
} ClearPwrAtkFlags;

/* ai_commitBackwardStepPhase */
typedef struct {
    u32 r0;           /* last value computed */
    u32 timer_before; /* timer value before this frame's tick; source of the C/V flags */
} BackwardStepResult;

/* ai_cycleAttackPatterns */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_a;
    u32 flag_b;
} cycle_result;

/* ai_decideAttackPattern */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nz_source;
    u32 r4;
    u32 r6;
} AttackPatternResult;

/* ai_decidePowerAttack_8012BA2 */
typedef struct {
    bool usePowerAttack;
    u32 chipFlagMask;
} PowerAttackDecision;

/* ai_diveManWaveAttackSpawn */
typedef struct {
    u32 waveCount;
    u32 lastRow;
} DiveManWaveResult;

/* ai_falzar_advanceTurnAndStartAttack_81054D8 */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} AttackResult_sub_81054D8;

/* ai_findForwardMovePanel */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmpA, cmpB;
} ForwardMoveResult;

/* ai_findPanelInColumn */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmpA, cmpB;
} FindPanelResult_ai_findPanelInColumn;

/* ai_frontPanelSlashAttack */
typedef struct {
    u32 r1, r3, r4, r6, r7;
} SlashAttackRegs;

/* ai_getAttackInitTierPair_8106B58 */
typedef struct {
    u32 first;
    u32 second;
} PairResult;

/* ai_getAttackTargetPanel */
typedef struct {
    u32 attack_x;
    u32 target_y;
    u32 candidate_x;
    u32 panel_table_addr;
    u32 cmp_a, cmp_b;
} AttackPanelResult_ai_getAttackTargetPanel;

/* ai_getColonelPanelAttackParams */
typedef struct {
    u32 first;
    u32 second;
} ColonelPanelAttackParams;

/* ai_handleHitInterrupt */
typedef struct {
    u32 r0, r1;
    u32 addend_a, addend_b;   /* an addition that yields the required C and V flags */
} HitInterruptResult;

/* ai_highlightAttackAreaPanels */
typedef struct {
    u32 r1;
    u32 r3;
    BattleObject *r5;
    AIAttackVars *r7;
} HighlightAttackPanelsResult;

/* ai_initChargedAttackState */
typedef struct { u32 hit_element; u32 battle_object; } charged_attack_result;

/* ai_isPosInModeArea */
typedef struct {
    u32 result;   /* 1 if the position is inside the area, else 0 */
    u32 r2;       /* index + 1 when the original computes it, else the value passed in */
} PosInModeAreaResult;

/* ai_isTargetWithinTwoPanelsAhead */
typedef struct {
    u32 found;        /* r0: 1 if the target is within two panels ahead */
    u32 targetRow;    /* r1: the target's panel row */
    u32 scanColumn;   /* r2: last column tested (panel X if the rows differ) */
    u32 panelY;       /* r3: this object's panel row */
} TargetAheadResult;

/* ai_judgeManChargeAttack */

/* ai_judgeMan_pickNextAttack_80FF904 */
typedef struct {
    u32 r1;
    u32 r3;
} AiTurnResult_sub_80FF904;

/* ai_killrEyeStep */
struct KillrEyeStepResult {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 nz_value;   /* value the N/Z flags are set from */
};

/* ai_lungeTowardTargetPanel */
typedef struct {
    u32 r1;
    u32 r3;
} LungeResult_ai_lungeTowardTargetPanel;

/* ai_naviAttackStep */
typedef struct {
    u32 r0;            /* remaining step time, or NAVI_ATTACK_DONE once it ran out */
    u32 timerBefore;   /* step timer before this frame's decrement, for the flags */
} NaviAttackStepResult;

/* ai_negateExtraVars */
typedef struct { u32 r0, r1, r4; BattleObject *r5; u32 r6; } call_sub_811567E_result;

/* ai_pickAdjacentNeighborPanel */
typedef struct {
    u32 pickedPanelX;
    u32 pickedPanelY;
    u32 pickExtra;
} PanelPick_ai_pickAdjacentNeighborPanel;

/* GetRandomRelativePanelFiltered and the pickers built on it */
typedef struct {
    u32 panel_x;  /* the picked panel's column, 0 when no panel matched */
    u32 panel_y;  /* its row, or what the last panel check left when no panel matched */
    u32 check_word; /* what the draw left of the last panel check */
    u32 match_count; /* how many panels matched */
} RandomPanelPick;

/* One transfer request; layout as this function uses it. */
typedef struct {
    u32 source;          /* 0 ends the list; GFX_SOURCE_PACKED marks LZ77 data */
    u32 dest;            /* 0 with a packed source: unpack only */
    u32 *buffer_or_size; /* packed source: scratch buffer to unpack into;
                          * plain source: the word is the byte count to transfer */
} GfxTransferRequest;

/* object_setDefaultCounterTime */
typedef struct {
    u32 counter_time;          /* the default time, in frames */
    u32 actor_type_or_mask;    /* the actor type, or the counter effect mask for a player */
    u32 ai_data_address;
    u32 collision_address;     /* the collision data, or what the caller had there when no counter was set */
} DefaultCounterResult;

/* ai_pickForwardRowPanel */
typedef struct {
    u32 panel_x;  /* the picked panel's column, 0 when there is none */
    u32 panel_y;
} PanelPick_ai_pickForwardRowPanel;

/* ai_pickMoveTargetFromClosestEnemy */
typedef struct {
    u32 r0, r1, r2, r3; AIData *r4; BattleObject *r5; AIState *r6; AIAttackVars *r7;
} PickMoveTargetRegs;

/* ai_pickPanelByTeamFlag */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_panelFlagCheck_8015D80_result_ai_pickPanelByTeamFlag;

/* ai_pickRandomPanelEffectCheck */
typedef struct { u32 pickedX, pickedY; } call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck;

/* ai_pickRandomPanelNearEnemyPanel */
typedef struct {
    u32 row, column, panel_flags;
} PanelPick_ai_pickRandomPanelNearEnemyPanel;

/* ai_pickTargetObjectFromRow */
typedef struct {
    u32 r0, r1; AIData *r4; BattleObject *r5; AIState *r6; AIAttackVars *r7;
} PickTargetResult;

/* ai_protoManTickTurnAndChooseAttack_80FBA9A */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmp_lhs;
    u32 cmp_rhs;
    u32 flag_nz;
} AiTurnResult;

/* ai_readFalzarAttackTierParams3_81056A4 */
typedef struct {
    u32 tier0;
    u32 tier1;
    u32 tier2;
} Table3Values;

/* ai_releaseAttackObject */
typedef struct {
    u32 last_value;
    u32 last_address;
} ai_release_result;

/* ai_resetAttackTimerAheadPanel */
typedef struct {
    u32 x;
    u32 y;
} PanelPos_ai_resetAttackTimerAheadPanel;

/* ai_runAttackFromVars */
typedef struct { u32 r1, r5; } call_sub_80D04DA_result;

/* ai_rushGetApproachColumn */
typedef struct {
    u32 panel_x;
    u32 panel_y_or_direction_flip;
} RushApproachColumn;

/* ai_rushPickRandomTargetPanel */
typedef struct {
    u32 panel_x;
    u32 panel_y;
    u32 quotient_or_forbidden;
} PanelPickResult_ai_rushPickRandomTargetPanel;

/* ai_scanFrontPanelsForTargets */
typedef struct {
    u32 r1;       /* last row looked up, or what the last spawn left in r1 */
    u32 loop_end; /* loop counter at exit (always 3) */
} FrontPanelScanResult;

/* ai_scriptResetTimerTick */
typedef struct {
    u32 r0_value;     /* 0x6C while the timer runs, 0 once the script is reset */
    u32 timer;        /* timer after the increment (untruncated 32-bit sum) */
    u32 flag_source;  /* value whose sign and zero give the N/Z flags the original leaves */
} ScriptTimerTick;

/* ai_selectAdjacentPanel */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
} AdjacentPanelResult;

/* ai_selectTurnPhaseAttack */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r4;
    u32 r6;
    u32 cmp_lhs;         /* SET_FLAGS_CMP operands: give C and V */
    u32 cmp_rhs;
    u32 sign_zero_value; /* SET_FLAGS_NZ operand: gives N and Z */
} AttackPhaseResult_ai_selectTurnPhaseAttack;

/* ai_setRandomPanelTarget */
typedef struct {
    u32 x;   /* 0 if no panel was found */
    u32 y;
} TargetPanel_ai_setRandomPanelTarget;

/* ai_setupDash */
typedef struct {
    u32 remainder;  /* r1: remainder of the BIOS division */
    u32 scale;      /* r2: 0x28 << 16, left in r2 by the original */
} DashSetupResult;

/* ai_spawnColumnAttackObject */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
    Rec_spawn_column_attack_object_parent *r5;
} SpawnColumnResult;

/* ai_spawnDashEffect */
typedef struct {
    u32 attr;
    u32 param_a;
    AIAttackVars *param_b;
} DashEffectCallerValues;

/* ai_spawnEffectAtObjectPanel */
typedef struct {
    AIData *aiData;
    BattleObject *object;
    AIAttackVars *callerSavedValue;
} ai_spawn_regs;

/* ai_spawnFourChildObjectsByVersion_810FAA0 */
typedef struct {
    AIData *r4;
    BattleObject *r5;
} SpawnChildRegs_ai_spawnFourChildObjectsByVersion_810FAA0;

/* ai_spawnFrontPanelAttack */
typedef struct {
    u32 spawnResult;
    BattleObject *ownerAddr;
    AIAttackVars *aiVarsAddr;
    u32 callerSavedA;   /* the original pops this back unchanged */
    u32 callerSavedB;   /* the original pops this back unchanged */
} SpawnFrontPanelAttackResult;

/* ai_spawnLinkedGuardObject_80E7A88 */
typedef struct {
    u32 object_address;   /* spawned object, or 0 if the spawn failed */
    u32 r1;
    u32 r3;
    u32 owner;   /* owner, unchanged */
    AIAttackVars *attack_vars;
} LinkedSpawnResult_ai_spawnLinkedGuardObject_80E7A88;

/* ai_spawnLinkedObjectAtPanel_80DCEC6 */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} Sub80DCEC6Result;

/* ai_spawnObjectAtFrontPanel */
struct FrontPanelSpawnRegs {
    u32 r4;
    u32 r6;
};

/* ai_spawnPanelAttackEffect */
typedef struct {
    u32 object; /* spawned object, or 0 if the spawn failed */
    u32 r1;
    u32 r2;
    u32 r3;
} PanelAttackEffect;

/* ai_spawnPatternObjects */
typedef struct {
    u32 r1;
    u32 r3;
} PatternAttackResult_ai_spawnPatternObjects;

/* aiCircusMan_setupStepAttackVars_80FEB64 */
#define circusManTierTriples ((const u8 *)(uintptr_t)A_byte_80FEA68)   /* three bytes per difficulty tier: boost, timer, sub-step */

/* ai_spawnRandomPatternAttacks */
typedef struct {
    u32 first_column; /* first byte of the row, mirrored for the other side */
    u32 first_row;
    u32 mirror_base;  /* last column when mirrored, else 0 */
    u32 battle;       /* address of the battle object */
} PatternAttackResult;

/* ai_spawnSpreadStrikeObject_80D61A8 */
struct sub_80D61A8_regs {
    u32 r1, r2, r3;
};

/* ai_spawnStrikeAttackChild_80CCFAC */
typedef struct {
    u32 r1;      /* panel X if the spawn failed, else the flag bit that was set */
    u32 r3;      /* element if the spawn failed, else the parent's alliance/flip */
    u32 parent;  /* the spawning object, handed back unchanged */
} SpawnChildResult_sub_80CCFAC;

/* ai_spawnStrikeAttackObject */
typedef struct {
    u32 alliance_or_panel_x;       /* spawner's alliance/flip if spawned, else panelX */
    u32 element;
    u32 spawner;
} StrikeAttackSpawn;

/* ai_spawnType6aPanelStrike */
typedef struct {
    BattleObject *strike;
    u32 resultPanelX;
    u32 resultPanelY;
    u32 resultElement;
} PanelStrikeResult;

/* ai_spoutmanInitAttack */
typedef struct {
    u32 r1;
    u32 r5;
} SpoutmanInitResult;

/* ai_startChargeAttack */
typedef struct {
    u32 r1;
    u32 r3;
} ChargeAttackResult_ai_startChargeAttack;

/* ai_stepBurrowUndergroundAttack */
typedef struct {
    u32 r0;           /* value left in r0 */
    u32 flag_add_a;   /* ADD operands that give the wanted C and V */
    u32 flag_add_b;
} BurrowStepResult;

/* ai_stepDelayedAttackStrike */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 r4, r6, r7;
    u32 flagsA, flagsB;   /* SET_FLAGS_CMP(flagsA, flagsB) gives the flags the original leaves */
} StrikeStepResult_ai_stepDelayedAttackStrike;

/* ai_stepMoveAttackToTargetPanel */
typedef struct {
    u32 attackerObjAddr;
    u32 panelUpdateA;
    u32 panelUpdateC;
} AttackStepResult_ai_stepMoveAttackToTargetPanel;

/* ai_windupThenMultishotStep_80EC11C */
typedef struct {
    u32 r0;             /* result in r0 */
    u32 attack_vars_address;             /* attack block pointer, restored by the original's pop */
    u32 flag_cmp_a;     /* CMP operands that set the C and V flags */
    u32 flag_cmp_b;
    u32 flag_result;    /* value whose sign and zero set the N and Z flags last */
} MultishotStep;

/* ai_stepQuakeAttack */
typedef struct {
    u32 r0;       /* step timer, or QUAKE_HIT_STEP once the hit is armed */
    u32 r1;       /* the rumble interval mask, left in r1 on every path */
    u32 r2;       /* left by the last sound or shake call, else unchanged */
    u32 r3;       /* left by the spawn call, else unchanged */
    u32 timer;    /* advanced step timer, compared against QUAKE_HIT_STEP */
    u32 nzValue;  /* value that decides the final N/Z flags */
} QuakeStepResult_ai_stepQuakeAttack;

/* ai_strikeTwoFrontPanels */
typedef struct {
    u32 result;          /* new StepTimer, or 4 once the countdown has run out */
    u32 last_value;          /* r1 at exit */
    u32 step_timer;  /* StepTimer before this step's decrement (sets the carry flag) */
} StrikeStepResult_ai_strikeTwoFrontPanels;

/* ai_sweepTargetSelect */
typedef struct {
    u32 target_x, target_y;
    u32 last_read;     /* the offset of the target row field, or what the random pick left */
    u32 facing_result; /* result of turning toward the target */
} SweepResult_ai_sweepTargetSelect;
/* where setting up a link portrait ends (battleObject_initDmgNumberCounter_8117D4C) */
typedef struct {
    u32 rowOffset;   /* distance of the player's row below the first row */
    u32 spriteEntry; /* address of the sprite sub-entry that was positioned */
} LinkPortraitPlacement;

/* ai_swordyTryStepOrFlipDir */
typedef struct { u32 panel_x, panel_y; } PanelCheckResult_ai_swordyTryStepOrFlipDir;

/* ai_syncDivePanelTypeFromTable_810FC68 */
typedef struct {
    u32 result;
    u32 cmp_a;
    u32 cmp_b;
} PanelUpdate;

/* ai_syncPanelHighlight */
typedef struct {
    u32 r1;   /* result for the adapter's R1 */
    u32 r3;   /* result for the adapter's R3 */
    BattleObject *r5;   /* object pointer left for the adapter's R5 */
} PanelHighlightResult;

/* ai_tickAttackPattern */
typedef struct {
    u32 r0, r1, r5, r6;     /* results for the guest registers */
    u32 cmpLeft, cmpRight;  /* operands of the final compare, which sets N, Z, C and V */
    u32 nzValue;            /* the N/Z flags are taken from this value after the compare */
} TickAttackResult;

/* ai_tryActionElsePickAdjacentPanel_8110F8C */
typedef struct {
    u32 result;   /* result of the last subroutine that ran */
    u32 detail;   /* detail of the last subroutine that ran */
    u32 object;   /* the object pointer the caller passed in, unchanged */
    u32 kept_a, kept_b; AIAttackVars *kept_c;   /* caller's kept values, unchanged */
} PanelActionResult;

/* ai_tryEnterAttackFinishState */
typedef struct {
    u32 r0;
    u32 r1;
} FinishResult;

/* ai_tryStartPanelReserveAttack */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} PanelReserveOut;

/* ai_tryUseSelectedChip */
typedef struct {
    u32 used;   /* 1 if the selected chip was used, else 0 */
    u32 r1;     /* value the original leaves in r1 */
} try_use_chip_result_ai_tryUseSelectedChip;

/* ai_updateTargetInFrontFlag */
typedef struct {
    u32 targetHP;
    bool updated;
} FrontFlagResult;

/* ai_walkSlashAttackStep */
typedef struct {
    u32 last_value, last_address;
} WalkSlashRegs;

/* background_drawPresetTileBlock_801C9C8 */
typedef struct {
    u32 copy_end_ptr, caller_value_a; Struct2035280 *caller_value_b; u32 kept_value_a, kept_value_b;
} DrawPresetTileBlockResult;

/* bassChipObject_decrementUnkPanelCounts_80C3CD0 */
typedef struct {
    u32 last_decrement;  /* entry 0's old count minus 1 (0xFFFFFFFF if it was already 0) */
    u32 counts;          /* address of the panel counter array */
    u32 end_index;       /* loop index after running past entry 0 (-1) */
} PanelCountdown;

/* bassChipObject_somePanelLoop_80C3BC0 */
typedef struct {
    u32 x;
    u32 y;
    u32 scratch2;
    u32 scratch3;
} BassPanelPick;

/* battleAi_spawnTempAttackObjectStep_80EB862 */
typedef struct {
    u32 leftoverValue;
    u32 leftoverParam;
    u32 object;          /* object the step ends on */
} TempAttackStepResult;

/* battleBounceObject */
typedef struct {
    u32 r0, r1, r2, r3, r4, r6;
    u32 flags_a, flags_b;
} BounceResult_battleBounceObject;

/* battleObject_accumulateFinalDamageUpperBound_802CE10 */
struct DamageAccumulation {
    u32 damage;  /* r0 */
    u32 owner;   /* r2 */
};

/* battleObject_advanceActionOnLinkedState_80BD7D6 */
typedef struct {
    Rec_LinkedStateCheck_r0 *r0;     /* linked struct pointer, or 0 once the action has been switched */
    u32 state;  /* the linked struct's state byte */
} LinkedStateCheck;

/* battleObject_advanceChipAnimFrames_812B318 */
typedef struct { u32 success, null_slots, locked_slots; } Result_812B318;

/* battleObject_advanceChipAnimStep_8129C74 */
typedef struct {
    u32 r5;
    u32 r6;
} chip_anim_result;

/* battleObject_advanceEnemyTargetList_80D1F0E */
struct EnemyInfo {
    u32 target_column; /* byte at +0x12, or lower nibble of word at +0x78 */
    u32 target_row; /* byte at +0x13, or word >> 4 at +0x78 */
};

/* battleObject_advanceXAndDestroyOnBadPanel_80D995C */
typedef struct {
    u32 r2, r4;
} PanelAdvanceResult;

/* battleObject_alignRowOffsetCheckSN3_81353DC */
typedef struct {
    u32 check_result;
    u32 preserved_value;
    u32 check_context;
} align_row_offset_result;

/* battleObject_animateStepQueueOam */
typedef struct {
    u32 r1;            /* timer << 4, as left in r1 by the original's lsl */
    u32 r2;            /* offset of the animation byte */
    u32 r3;            /* always 0xF in the original */
    u32 flag_cmp_a;    /* CMP pair that reproduces the C and V flags */
    u32 flag_cmp_b;
} AnimStepOutcome;

/* battleObject_attachToParentPosition_80C10FE */
typedef struct {
    u32 z_out;            /* parent Z (follow branch) or Z16 - 1 (hold branch) */
    u32 y_out;            /* object Y (follow branch) or SAVED_Y16_OFFSET (hold branch) */
    u32 z_or_offset_out;  /* object Z (follow branch) or SAVED_Z16_OFFSET (hold branch) */
    u32 z16BeforeNudge;   /* operand of the final "z - 1", which sets the V flag */
} AttachResult;

/* battleObject_beastSpCountdownThenAdvance_80A7FAC */
typedef struct {
    u32 flagLhs;
    u32 flagRhs;
} CountdownResult_battleObject_beastSpCountdownThenAdvance_80A7FAC;

/* battleObject_beastSp_initSprite_80A8674 */
typedef struct {
    u32 object;
    u32 updateStatus;
    u32 toolkitPtr;
    u32 updateExtra;
} BeastSpSetupResult;

/* battleObject_beginAttackPhaseAndWait_80BEEA2 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 oldTimer;
} AttackPhaseResult_battleObject_beginAttackPhaseAndWait_80BEEA2;

/* battleObject_checkAIUnk0x48Flag0x80_801597C */
typedef struct {
    u32 primary;
    u32 secondary;
} ai_flag_check_result;

/* battleObject_checkFrameFlagEnterAction_80CBA34 */
typedef struct {
    u32 resultValue;       /* target direction when the action was entered, else the frame flag bit */
    u32 battleObjectAddr;  /* the battle object's address */
} sub_80CBA34_result;

/* battleObject_computeBButtonOffsets_8028894 */
typedef struct {
    u32 verticalOffset;    /* (slot << 4) + BBUTTON_VERTICAL_BASE */
    u32 horizontalOffset;  /* column base + BBUTTON_HORIZONTAL_BASE */
    u32 offsetTableAddr;   /* address of the B-button offset table */
} BButtonOffsets;

/* battleObject_computeMoveTargetPanel_80E16CC */
typedef struct {
    BattleObject *iterateResult; /* return value of battle_aiIterateOverBattleObjectsByRow_80E1704 */
    u32 pass_through;  /* the original pops this value back unchanged, so callers see their own copy */
} MoveTargetResult;

/* battleObject_computePanelOffsetFromCoords_808D034 */
typedef struct {
    u32 panelX;
    u32 panelY;
    u32 panelIndex;
} PanelOffsetResult_battleObject_computePanelOffsetFromCoords_808D034;

/* battleObject_countdownDeathDelay_80D6098 */
typedef struct {
    u32 r0;         /* value left in r0 */
    u32 phase_or_carried;         /* value left in r1 */
    u32 nz_result;  /* value the N/Z flags reflect */
} WaitResult_sub_80D6098;

/* battleObject_destroyIfExtraSlotSet_80CE034 */
typedef struct {
    u32 r0, r2, r3;
    u32 addA, addB;
    u32 nzValue;
} sub_80CE034_result;

/* battleObject_findPanelInFrontOfMatch_80CD26C */
typedef struct {
    u32 x;
    u32 y;
} Sub80CD26CPanel;

/* battleObject_findPanelTwoAhead_8015B00 */
typedef struct {
    u32 panel_x;    /* X of the checked panel, or 0 if it failed the check */
    u32 panel_y;
} PanelTwoAhead;

/* battleObject_initAndRunAI_8016B02 */
typedef struct {
    u32 returnValue;   /* value returned to the caller */
    u32 flagTest;      /* object flags & OBJECT_FLAG_GATE_BIT, source of the N/Z flags */
    BattleObject *objectAddr;    /* the object's address, still in place after the calls */
} AiInitResult;

/* battleObject_initBeastOut_8117130 */
struct BeastOutResult_battleObject_initBeastOut_8117130 {
    u32 r2;       /* animation slot index */
    u32 r3;       /* animation sub-frame */
    u32 sprite;   /* possibly updated sprite pointer */
};

/* battleObject_initFromPanelSpriteAndCollision_80CC4EC */
struct battle_object_init_result {
    u32 r1Value;     /* value the original leaves in r1 */
    u32 flagOperand; /* value the adapter feeds to SET_FLAGS_NZ */
    u32 bitmap_or_flag_word; /* the panel walk's collision bitmap, or the release call's flag word */
    u32 filter_or_offset;    /* the panel walk's side filter, or the release call's offset */
};

/* battleObject_initMoveStep_80178D4 */
typedef struct {
    BattleObject *battle_object;
    u32 r1;                 /* left over from the last callee that set it */
} InitMoveStepResult;

/* battleObject_initPanelSpriteAndCollision_80D0FB0 */
typedef struct {
    u32 r0, r1;          /* values left in r0/r1 */
    u32 flagsA, flagsB;  /* operands of an addition that produces the final C and V */
    u32 flagsNz;         /* value that produces the final N and Z */
} SpawnResult_sub_80D0FB0;

/* battleObject_initPlayerBeastOutShrine_80A57D0 */
typedef struct {
    u32 r2, r4, r5, r6, r10, r11;
} BeastOutInitResult;

/* battleObject_loadChipPanelGfx_80284E2 */
typedef struct {
    u32 r3, r4, r5, r6, r7;
} chip_panel_regs;

/* battleObject_mergeHitPoints_8009720 */
typedef struct {
    u32 total;     /* pooled HP word, written to both objects */
    u32 added;     /* second object's HP word */
    u32 flagLhs;
    u32 flagRhs;
} PooledHP;

/* battleObject_placeType51FromCaller_80CE7EE */
typedef struct {
    u32 panel_x_or_flip, panel_y, element, caller;
} PlaceObjectRegs;

/* battleObject_playActorTextScript_8128318 */
typedef struct {
    u32 r4; SubMenu *r5; u32 r6, r7;
} ActorScriptResult;

/* battleObject_playSoundThenWaitPhase_80C1630 */
typedef struct {
    u32 result;     /* phase number, or the timer left while waiting */
    u32 flag_word;  /* flag bits the object has set */
    u32 cmp_a;
    u32 cmp_b;
} sub_80C1630_result;

/* battleObject_queueAnimFrame */
typedef struct {
    u32 r4, r5, r6, r7;
} SavedRegs_battleObject_queueAnimFrame;

/* battleObject_registerCustomArm_801DB84 */
typedef struct {
    u32 r3;   /* value r3 holds when the original returns */
    u32 r4;   /* entry r4, restored by the original's pop */
} ArmRegisterResult;

/* battleObject_releaseSlotsWhenIdle_8129CB4 */
typedef struct { u32 r4, r5, r6; } SlotTableRegs;

/* battleObject_requestDespawnIfValid_80E78AE */
typedef struct {
    u32 outValue;
    u32 flagValue;
} SetWordResult;

/* battleObject_resolveEmotionPalette_801E6A8 */
typedef struct {
    u32 palette;
    u32 mood;
} EmotionPaletteResult;

/* battleObject_runArmChargePhase_80BFAF8 */
typedef struct {
    u32 timerBefore;    /* timer value before this frame's countdown */
    u32 r0;             /* counted-down timer, or 4 once the action has ended */
} ChargeShotResult;

/* battleObject_runAttackWindupPhase_80BE190 */
typedef struct {
    u32 cvLhs;
    u32 cvRhs;
} AttackWindupResult_battleObject_runAttackWindupPhase_80BE190;

/* battleObject_runFlashPhase_80BF4EC */
typedef struct {
    u32 returnValue;
    u32 cmpLeft;
    u32 cmpRight;
} FlashPhaseResult;

/* battleObject_runSnakeArmAttackPart_80EF550 */
typedef struct {
    u32 r1;
    u32 r4;
    u32 r6;
    u32 r7;
} SnakeArmResult;

/* battleObject_runTripleSoundDispatch_81176C0 */
typedef struct { u32 r2, r3, r5, r10, r11; } call_battle_playObjectTripleSound_81176D0_result;

/* battleObject_scanHitboxesAndSetFlags_80466D8 */
typedef struct {
    u32 flags;     /* r3: updated flags byte (written back to [obj+3]) */
    u32 r6;        /* r6: on-screen-subset mask, or original Y */
    u32 mirrorX;   /* r8: X-mirror active (0 or 1) */
    u32 mirrorY;   /* r9: Y-mirror active (0 or 1) */
    u32 r12;       /* r12: original Y coordinate */
} HitboxScanResult;

/* battleObject_scanPanelsAhead_80C832E */
typedef struct { u32 z_or_pool_end; BattleObject *object; } panel_sweep_result;

/* battleObject_segmentHitTestOffset_8030E14 */
typedef struct {
    u32 x, y;                          /* r0/r1: crossing offset from reference point 0 */
    u32 reg4, reg6, reg7, reg8, reg9;  /* the other listed output registers */
} SegmentHit;

/* battleObject_setCollisionFlag8000_800F884 */
typedef struct {
    u32 r1;
    u32 r2;
} SetCollisionFlagResult;

/* battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C */
typedef struct { u32 lhs, rhs; } WeaknessSetupFlags;

/* battleObject_spawnAllianceLinkedEffect_80E887C */
typedef struct {
    BattleObject *object;   /* the new type-4 object, or 0 if none could be spawned */
    u32 r1;       /* what is left in r1: the copied alliance/flip, or the spawner's r1 */
} SpawnChildResult_sub_80E887C;

/* battleObject_spawnAtPanelLinked_80DD03A */
typedef struct {
    u32 r1;
    u32 r3;
} SpawnChildResult_sub_80DD03A;

/* battleObject_spawnAttackAtPanel_80C5F2C */
typedef struct {
    BattleObject *object;   /* spawned object, or 0 if no slot was free */
    u32 panelX;
    u32 panelY;
    u32 r3;       /* parent's alliance/flip if spawned, else the element */
    BattleObject *parent;
} SpawnAttackResult_battleObject_spawnAttackAtPanel_80C5F2C;

/* battleObject_spawnAttackChildObject_80DAB9C */
typedef struct {
    u32 panel_y_or_header_flag;
    u32 r5;
} SpawnObjectAAResult;

/* battleObject_spawnBaseInitialized_80DD91A */
struct spawn_c2_result {
    BattleObject *object;        /* spawned object, or 0 if the spawn failed */
    u32 init_result;   /* initializer's result, or the first argument if nothing was spawned */
    u32 third_arg;     /* third argument, handed back to the caller */
    u32 caller_object; /* caller's object, restored after the spawn */
};

/* battleObject_spawnChildAttackEffect_80C9BA4 */
typedef struct {
    u32 allianceOrPanelX; /* parent's alliance/direction halfword, or panelX if nothing spawned */
    u32 element;          /* element, passed through */
} SpawnChildResult_sub_80C9BA4;

/* battleObject_spawnChildFromParent_80C47EC */
typedef struct {
    u32 header_flags_or_slot_map;
    u32 child_flags_or_slot_mask;
} ChildSpawnRegs;

/* battleObject_spawnChildOnPanel_80BD9A2 */
typedef struct {
    BattleObject *object;      /* r0: the new object, or 0 if none could be spawned */
    u32 r2, r3;
    u32 parent;      /* r5: the spawning object, restored after the spawn call */
} SpawnChildResult_sub_80BD9A2;

/* battleObject_spawnChildOnPanel_80BE3E8 */
typedef struct {
    BattleObject *object;     /* the new object, or 0 if none was free */
    u32 element;    /* left in r3 */
    u32 parent;     /* stays in r5 */
} SpawnType21Result;

/* battleObject_spawnChildOnPanel_80C8F74 */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
    u32 parent;
} SpawnChildRegs_battleObject_spawnChildOnPanel_80C8F74;

/* battleObject_spawnChildType43_80CC918 */
typedef struct {
    u32 r1, r2, r3;
} SpawnRegs_80CC918;

/* battleObject_spawnLinkedChildObject_80E7896 */
typedef struct {
    BattleObject *object;   /* the spawned object, or 0 if none could be spawned */
    u32 r1;       /* parent's alliance/flip halfword, or what the spawner left if it failed */
} SpawnChildResult_sub_80E7896;

/* battleObject_spawnPanelElementAttack_80D8F98 */
typedef struct {
    ObjectHeader *spawned;   /* r0: the new object, or 0 if the spawn failed */
    u32 r1Out;     /* r1: panelX on failure, the parent's flip halfword on success */
    u32 panelY;    /* r2 */
    u32 element;   /* r3 */
    u32 parent;    /* r5 */
} panel_attack_spawn_result;

/* battleObject_spawnPanelObjectAt_80E3CF2 */
typedef struct {
    u32 object_address;
    u32 panel_x_or_flags;
    u32 extra_vars;
    u32 source;
} SpawnPanelObjectResult;

/* battleObject_spawnProjectileAtPanel_80C81A6 */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6;

/* battleObject_spawnRelatedChildObject_80DFD74 */
typedef struct {
    BattleObject *object; /* the new object, or 0 if none could be spawned */
    u32 r1;     /* left in r1/r2: the spawner's values if the spawn failed */
    u32 r2;
} SpawnedChild_battleObject_spawnRelatedChildObject_80DFD74;

/* battleObject_spawnRelatedObject4d_80CE0EC */
typedef struct {
    u32 object;     /* spawned object, or 0 if no slot was free */
    u32 parent;     /* the spawner, restored to r5 */
} SpawnObject4DResult;

/* battleObject_spawnType3AndInit_80CA90E */
typedef struct {
    u32 x, z, parent;
} SpawnEffect34Result;

/* battleObject_spawnType3AndInit_80CC0B2 */
typedef struct {
    u32 r2;
    u32 element; /* the element passed in */
    u32 r4;
    u32 r5;
} SpawnType3InitResult_battleObject_spawnType3AndInit_80CC0B2;

/* battleObject_spawnType3Child_80C67D8 */
typedef struct {
    BattleObject *object;        /* new type-3 object, 0 if none was free */
    u32 init_result;
    u32 y;
    u32 z;
    u32 parent;
} SpawnedObject_battleObject_spawnType3Child_80C67D8;

/* battleObject_spawnType3Child_80CC73C */
typedef struct {
    u32 first_result; /* BasicBattleObjectInitialize's result, or the x argument if nothing spawned */
    u32 y;            /* passed through unchanged */
    u32 z;            /* passed through unchanged */
    u32 parent;       /* the parent object, restored */
} SpawnType3Object42Result;

/* battleObject_stealChipFromEnemyNavi_8010740 */
typedef struct {
    u32 r0, r1, r2, r3, r4; BattleObject *r5; u32 r6, r7;
} StealChipRegs;

/* battleObject_stepFallAndLandArc_80DBDBC */
typedef struct {
    u32 r4, r6;             /* saved registers, handed back unchanged (original pushes/pops them) */
    u32 flag_lhs, flag_rhs;
} FallStepResult;

/* battleObject_stepFrontLungeDash_80DAF98 */
typedef struct {
    u32 r0;
    u32 flag_a;
    u32 flag_b;
    u32 nz_value;
} LungeUpdateResult;

/* battleObject_stepSpriteIfAliveAndUnfrozen_80B881E */
typedef struct {
    u32 stepped;     /* 1 when the sprite was stepped, else 0 */
    u32 object;      /* object pointer after the call */
} SpriteStepResult;

/* battleObject_tickDimmingAttackPhase_80BEF48 */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 timerBeforeTick;   /* for the carry/overflow flags of the countdown */
} AttackUpdateResult_sub_80BEF48;

/* battleObject_tickFieldBreakWindup_80BB42E */
typedef struct {
    u32 result_value;
    u32 cmp_a;
    u32 cmp_b;
} FieldBreakWindupResult;

/* battleObject_tickPhaseTimerToPhase4_80CDAFC */
typedef struct {
    u32 timer_or_phase;     /* remaining timer, or the new phase once it runs out */
    u32 cmp_a, cmp_b;       /* operands of a compare that yields the final C and V flags */
} TimerTickResult_battleObject_tickPhaseTimerToPhase4_80CDAFC;

/* battleObject_tickPhaseTimerToPhaseC_80CDB50 */
typedef struct {
    u32 r0, r1;
    u32 cmp_a, cmp_b;   /* a CMP of these gives the final C and V flags */
} sub_80CDB50_result;

/* battleObject_tickReturnArcThenDestroy_80DBE4C */
typedef struct {
    u32 timerOrState;
    u32 zPosition;
    u32 flagTimer;
} ShortLivedObjectResult;

/* battleObject_tickTimer2AndSwitchAnim_80DA1C6 */
typedef struct {
    u32 value;
    u32 animTableAddr;
    u32 oldTimer;
} AnimSwitchResult;

/* battleObject_tickTimerAdvancePhase_80C3E2E */
typedef struct {
    u32 returned_value; /* value the adapter returns */
    u32 old_timer;      /* timer before the tick; C/V come from old_timer - 1 */
} TimerTick_battleObject_tickTimerAdvancePhase_80C3E2E;

/* battleObject_tickTimerAndAdvanceAction_80DD8D2 */
typedef struct {
    u32 value;        /* new timer value, or the next action ID once the timer has run out */
    u32 timer_before; /* timer before the decrement, for the carry/overflow flags */
} CountdownResult_battleObject_tickTimerAndAdvanceAction_80DD8D2;

/* battleObject_tickWaitTimerPickAction_80CDB80 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_lhs;
    u32 flag_rhs;
} WaitTimerResult_sub_80CDB80;

/* battleObject_tryBeastOutChipAttack_810C282 */
typedef struct { u32 started; Struct2035280 *actorObject; u32 r1Left; } BeastOutResult_battleObject_tryBeastOutChipAttack_810C282;

/* battleObject_tryGetNextPanelInFacingDirection_800F964 */
typedef struct {
    u32 panel_x;              /* 0 when the step is blocked */
    u32 y_or_blocked_word;    /* panel y, or the word left on a blocked step */
    u32 object_after;         /* object address after the call */
    u32 preserved_a;          /* caller's saved words, handed back unchanged */
    AIAttackVars *preserved_b;
} PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964;

/* battleObject_turnAroundPhaseTick_80BEC84 */
typedef struct {
    u32 r0;           /* timer after the tick, or the next phase value once it expires */
    u32 r1;           /* changed only by the setup step */
    u32 timerBefore;  /* timer before the tick, for the flags */
} PhaseTickResult;

/* battleObject_updatePanelBreakBounce_80CA61A */
typedef struct { u32 r5; u32 r8; } sub_80CA61A_result;

/* battleObject_updateSpriteAndMaybeReloadAnim_80A827C */
typedef struct { u32 update_a, update_b, saved, sprite_data; } battleObject_update_result;

/* battleObject_validateMovePanel_80D29BA */
typedef struct {
    u32 panel_x;    /* the object's column, or 0 if the panel was rejected */
    u32 panel_y;    /* the row that was tested */
} TargetPanel_sub_80D29BA;

/* battleObject_waitThenSpawnTempAttack_80C3100 */
typedef struct {
    u32 r0;               /* ticks left on the timer, or 0 once it has run out */
    u32 cmp_lhs, cmp_rhs; /* a comparison that reproduces the final carry and overflow */
} Sub80C3100Result;

/* battleObject_waitThenStartFollowupAction_80BECC6 */
typedef struct {
    u32 timer_before;
    u32 step;
} WaitResult_sub_80BECC6;

/* battleRefreshTrackedObjectArmPos_801DBD4 */
typedef struct {
    u32 arm_y;        /* the Y offset stored; the value passed in when the object is not tracked */
    u32 table_offset; /* table that the offsets come from; 0 when the object is not tracked */
} ArmRefreshResult;

/* battleTutorialCheckCustomScreen */
typedef struct {
    u32 r0;
    u32 r2;
} TutorialScreenResult;

/* battle_CheckSpawnLimit_8135500 */
typedef struct {
    u32 exceeded;
    u32 count;
    u32 bucket;
} TierResult;

/* battle_SpawnObjectOnFrontPanel_800FAAC */
typedef struct { u32 first, second, third, fourth; } call_scanFrontPanels_800FAF6_result_battle_SpawnObjectOnFrontPanel_800FAAC;

/* battle_aiActorKind_getBeastOutCostBase_800FD0A */
typedef struct {
    u32 cost;   /* r0: scaled beast-out cost */
    union {
        u32 r1;     /* r1 as the original leaves it */
        u32 cost_source; /* the same word: what the path that chose the cost looked up last */
    };
    u32 r2;     /* r2 as the original leaves it */
} BeastOutCost;

/* battle_aiAttack_checkMysteryDataUnk_80F02A2 */
typedef struct {
    u32 verdict;
    u32 test_mask;
} MysteryCheckResult;

/* battle_aiBusterShotSequence */
typedef struct {
    u32 timer_or_next_step;        /* final r0 */
    u32 last_value;        /* final r1 */
    u32 compared;  /* value of the last "subtract 1", for the C and V flags */
} BusterShotResult;

/* battle_aiClassifyChipCategory_8012A38 */
typedef struct {
    u32 flags;      /* r0: incoming flags word, with 0x8000 set if categorized */
    u32 category;   /* r1 */
    u32 r2;         /* r2: 2 if the chip is not classifiable, else what the last check left */
} ChipCategoryResult;

/* battle_aiGetAttack4Timing */
typedef struct {
    u32 duration;
    u32 boost;
} Attack4Timing;

/* battle_aiGetAttackTimings */
typedef struct {
    u32 duration;
    u32 boost;
    u32 cycles;
} AttackTimings;

/* battle_aiLoadVersionedAttackPair */
typedef struct {
    u32 highShifted;   /* second table entry << 16, left in r0 */
    u32 packedDamage;  /* first entry | (second entry << 16), stored to the attack vars */
    u32 aiDataPtr;     /* battle object's AI data pointer */
} AttackPairLoad;

/* battle_ai_setupAttackOnTargetPanel_810CF4A */
typedef struct {
    u32  result;
    u32 limit_value;   /* the state or HP limit that stopped the attack */
    bool r1_set;
} attack_target_setup;

/* battle_allocateActorIndex_802FE48 */
typedef struct {
    u32 slot;     /* claimed slot index, or ACTOR_SLOT_NONE if none was free */
    u32 bitmap;   /* bitmap after the claim (unchanged if none was free) */
    u32 bit;      /* bit mask of the last slot tested */
} ActorIndexResult;

/* battle_applyInvisibleClear_80106C0 */
typedef struct {
    u32 r0, r3, r4; BattleObject *r5; u32 r6, r7;
} InvisibleClearRegs;

/* battle_applySelfDamageFromBattleEffect_80142C2 */
typedef struct {
    u32 effectsOrDamage;
    u32 maskOrCollisionAddress;
    u32 flagResult;
} SelfDamageResult;

/* battle_beastOutStartSequence_81184EC */
typedef struct {
    u32 r5, r6, r10, r11;
} BeastOutResult_sub_81184EC;

/* battle_beastOutTransformAction */
typedef struct {
    u32 r4, r5, r6, r7;
} BeastOutTransformResult;

/* battle_beastSP_updateOrInit_80A86A0 */
typedef struct {
    u32 spriteWork;     /* final work value, returned in the second guest register */
    u32 initState;      /* state left by the init/update step */
} beastSP_update_result;

/* battle_blinkOutHandler */
typedef struct {
    u32 r0;           /* last value left in r0; N and Z follow it */
    u32 r1;
    u32 addendA;      /* addendA + addendB yields the final C and V flags */
    u32 addendB;
} BlinkOutResult_battle_blinkOutHandler;

/* battle_bombImpactStep */
typedef struct {
    u32 r0;       /* timer after counting down, or 0 once the impact has happened */
    u32 r1;       /* unchanged while waiting, 2 once the impact has happened */
    u32 flag_lhs; /* operands of an addition that yields the exit C and V flags */
    u32 flag_rhs;
} BombImpactResult;

/* battle_breakPanelExpireUpdate */
typedef struct {
    u32 returnValue;    /* final returned value; N and Z always reflect this value */
    u32 cmpLhs;         /* cmpLhs - cmpRhs yields the final C and V flags */
    u32 cmpRhs;
} BreakExpireResult;

/* battle_calcTargetApproach */
typedef struct {
    u32 zVelocity;   /* r0 */
    u32 frames;      /* r1 */
    u32 speed;       /* r4: halved when a horizontal speed was given */
    u32 currentY;    /* r7: only loaded when a horizontal speed was given */
} TargetApproach;

/* battle_canAllianceAct_800A772 */
typedef struct {
    u32 can_act;
    u32 checked_alliance;
} CanActResult;

/* battle_cardDrawAnimUpdate */
typedef struct {
    u32 value;  /* frame parameters, or the new phase once started */
    u32 detail; /* the trigger bit, or what setting the collision region returned */
    u32 flag_value;
    u32 object_address;
} CardDrawAnimResult;

/* battle_chargeAttackStep */
typedef struct {
    u32 timer_or_next_step; /* the swing timer, or the step after the last swing */
    u32 last_value;         /* last value the step computed */
} ChargeStepResult_battle_chargeAttackStep;

/* battle_checkAlliancePanelAtObjectPos */
typedef struct {
    u32 panel_x;   /* -> r0 */
    u32 panel_y;   /* -> r1 */
    u32 check_r0;  /* object_checkPanelParameters' result, feeds the NZ flags */
} PanelCheckResult_battle_checkAlliancePanelAtObjectPos;

/* battle_checkAlliancePanelPair */
typedef struct {
    u32 x;
    u32 y;
} AlliancePanel;

/* battle_checkAttackAnimEnd */
typedef struct {
    u32 status;
    u32 detail;
} CheckAttackAnimEndResult;

/* battle_checkFacingOffsets */
typedef struct {
    u32 found, offset;
} facing_offsets_result;

/* battle_checkFlowAdvanceFlags_800A046 */
typedef struct {
    u32 Value;     /* the flow advance result */
    u32 FlagBit;   /* flag bit reported to the caller */
    u32 WorkAddr;  /* battle work address left behind by the callee */
} FlowAdvanceResult;

/* battle_checkKeyComboBuffer */
typedef struct {
    u32 matched, r1, r2, r3;
} ComboResult;

/* battle_checkLockedEventTable_808CDC4 */
struct CheckLockedEventsResult {
    u32 index;  /* r1: ai_mode * 3 + matching entry index (0 when nothing matched) */
    u32 last_flag_address;     /* r3 exactly as the last TestEventFlag/TestEventFlagRange left it */
    u32 found;  /* 1 when a locked event matched, else 0 - drives the N/Z flags */
};

/* battle_checkNaviFreeze_800A1D0 */
struct FreezeResult {
    u32 active;   /* 1 = freeze/slowdown condition is in effect, 0 = not */
    u32 bit_mask; /* flag bit that was checked, or the last callee value on early exits */
};

/* battle_checkPanelAtObjectOffset */
typedef struct {
    u32 x;
    u32 y;
    u32 side_result_a;
    u32 side_result_b;
} check_panel_at_object_offset_result;

/* battle_checkPanelPlacement_813BB00 */
struct scan_result {
    u32 r0;
    u32 r8;
    u32 r9;
    u32 r11;
    u32 r12;
};

/* battle_checkPlayerActorStoryFlag_808CC10 */
typedef struct {
    bool flag_set;    /* true only on the turn where we set EVENT_9D8 */
} story_flag_check;

/* battle_checkRowShiftDestination */
typedef struct {
    u32 panel_x;     /* r0: column if valid, else 0 */
    u32 row;         /* r1: panel row plus shift */
    u32 param_ptr;   /* r3: left by the panel check */
} RowShiftResult;

/* battle_checkSpawnCellCost */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r4;
    u32 r5;
} SpawnCellCostResult;

/* battle_checkTargetAheadInRow */
typedef struct {
    bool inRange;
    u32 targetY;
    u32 attackerY;
} TargetAheadResult_battle_checkTargetAheadInRow;

/* battle_chipMatchesHpFullRestoreAiBranch_8012B4E */
typedef struct {
    u32 matches;
    u32 last_flag_mask;
    u32 r6;
} ChipFullRestoreAiResult;

/* battle_clampCameraToBounds_80300AC */
typedef struct {
    u32 r1, r2, r4, r6;   /* results left in r1, r2, r4, r6 */
    u32 flags_cmp_a;      /* CMP operands that set C and V as the original does */
    u32 flags_cmp_b;
} CameraClampResult;

/* battle_collectShuffledMatchingPanels */
typedef struct {
    u32 required_or_count;   /* the required panel flags, or the number of panels once shuffled */
    u32 forbidden_or_last_index;   /* the forbidden panel flags, or the last shuffled index */
    u32 flag_a, flag_b;
} CollectPanelsResult;

/* battle_colorShaderFadePhase */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_value;
} ColorShaderFadeResult;

/* battle_confirmSelectionEntry */
typedef struct {
    u32 flagValue;
    u32 r4, r5, r6, r7;
} ConfirmResult;

/* battle_countFlaggedActions_81284B4 */
typedef struct { u32 set_count; u32 reset_count; } TagCounts;

/* battle_countFolderChips_8027D58 */
typedef struct {
    u32 count;      /* chips found before the end marker */
    u32 entryAddr;  /* address of the slot where the scan stopped */
    u32 slotsLeft;  /* unscanned slots remaining (0 if none found) */
} FolderScan;

/* battle_countdownObjectTimer */
typedef struct {
    u32 offset_or_zero;       /* timer field offset while running, 0 on expiry */
    u32 timer_or_expire_flag; /* timer left while running, expire flag bit on expiry */
    u32 timer_left;           /* decremented timer (full width), which decides the flags */
} CountdownResult_battle_countdownObjectTimer;

/* battle_countdownThenSpawnEnemy */
typedef struct {
    u32 r0, r1;
    u32 nzValue;          /* value that N and Z reflect */
    u32 cmpLhs, cmpRhs;   /* a comparison that yields the final C and V */
} CountdownResult_battle_countdownThenSpawnEnemy;

/* battle_customScreenExitRotateChips_8027796 */
struct ExitRegs_battle_customScreenExitRotateChips_8027796 { u32 r4; u32 r6; };

/* battle_dadCybeastTutStep_8009552 */
typedef struct {
    u32 r2, r3, r4, r5, r6;
} DadTutStepResult;

/* battle_delayedElementSpawn */
typedef struct {
    u32 timer_or_next_phase;
    u32 cmpLeft;
    u32 cmpRight;
} DelayedSpawnResult;

/* battle_delayedKillLinkedObject */
typedef struct {
    u32 flagLhs;
    u32 flagRhs;
} DelayedKillResult;

/* battle_delayedSwapRelatedActor */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;          /* N and Z are those of this value */
    u32 addendA, addendB; /* adding these gives the final C and V */
} DelayedSwapResult;

/* battle_deleteObjectWithEffect */
typedef struct {
    u32 r0;
    u32 r4;
    u32 flagSource;
} DeleteObjectResult;

/* battle_destroyBattleObject */
typedef struct {
    u32 return_value;  /* value the destroy call returns */
    u32 nz_value;      /* value whose N/Z flags match what is left behind */
} DestroyBattleObjectResult;

/* battle_dimmingRegionAttackUpdate */
typedef struct {
    u32 r0;       /* value left in r0 */
    u32 timer;    /* advanced timer, compared with the last frame (sets C and V) */
    u32 nzValue;  /* value whose sign and zeroness give N and Z */
} DimmingAttackResult;

/* battle_doBothTrackedIdsMatch_800B46C */
typedef struct {
    u32 matched;    /* TRUE if both tracked IDs equal the argument */
    u32 link_id;    /* value of battleLinkTransferBuffer */
    u32 tracked_id; /* value of dword_203F5A0 */
    u32 cmp_lhs;    /* left operand of the last compare: link_id if it differed, else tracked_id */
} TrackedIdMatch;

/* battle_drawCardToHand_800FC7C */
typedef struct {
    u32 r1;        /* value for r1 */
    u32 r3;        /* hand address */
    u32 flag_a;    /* CMP operands that reproduce the C and V flags */
    u32 flag_b;
    u32 r2_value;  /* value for r2 when r2_mask is all ones */
    u32 r2_mask;   /* all ones if r2 is set by this function, else 0 */
} DrawCardResult;

/* battle_drawLabelTextStrips_81254FC */
typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_battle_drawLabelTextStrips_81254FC;

/* battle_endAttackWhenFrameFlagSet */
typedef struct {
    u32 r0, r1, r2, r3, r6, r7;
    u32 nz_source;   /* value whose N and Z match the flags the original leaves */
    u32 cv_a, cv_b;  /* addends whose sum gives the C and V flags the original leaves */
    bool c, v;
} EndAttackResult;

/* battle_endRelatedObjectAnims */
typedef struct {
    u32 r1, r2, r3, r4; BattleObject *r5;
} EndRelatedAnimsResult;

/* battle_enemyAiThink */
typedef struct {
    u32 r1, r3, r5;
} EnemyAiResult;

/* battle_enemyShootProjectilePhase */
typedef struct {
    u32 r0;           /* value left in r0; N/Z follow it */
    u32 lastCounter;  /* timer value before the last decrement; C/V follow it */
    u32 r1;
    u32 r2;
} ShootPhaseResult;

/* battle_findFarthestClearPanelColumn */
typedef struct {
    u32 column;
    u32 flagLhs;
    u32 flagRhs;
} ClearColumnSearch;

/* battle_findNearestFlaggedPanelAhead */
typedef struct {
    u32 column;         /* of the panel; 0xFF if none was found (a handler address if none was looked for) */
    u32 row_or_index;   /* row of the panel; with none, the index of the last panel checked */
} FlaggedPanelResult;

/* battle_findTargetablePanelInOffsets_8026450 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 keep_r1;
} FindPanelResult_battle_findTargetablePanelInOffsets_8026450;

/* battle_getAiAttackStats */
typedef struct {
    u32 duration;
    u32 boost;
    u32 cycle_timer;
} AiAttackStats;

/* battle_getAiDifficultyTier_800FE36 */
typedef struct {
    u32 tier;
    AIData *aiData;
    u32 difficulty;
    u32 flagLhs;
    u32 flagRhs;
} AiTierResult;

/* battle_getAttackTargetCountByNameRange */
struct AttackTargetCount {
    u32 count;
    u32 savedArrayCursor;
    u32 savedLoopState;
};

/* battle_getChipWordIfUsable */
typedef struct {
    u32 chipWord;
    u32 preservedValue;
} ChipWordResult;

/* battle_getEnemyIconFlags_80AA824 */
struct enemy_icon_walk_result {
    u32 r0;
    u32 r2;
};

/* battle_getFrontPanelParamChecked */
typedef struct {
    u32 panel_x, panel_y, unchanged_a; BattleObject *unchanged_b;
} FrontPanelCheckedResult;

/* battle_getNearestEnemyActorPos */
typedef struct {
    u32 panel_x, panel_y, nearest_address;
} NearestEnemyResult;

/* battle_getOpposingPlayerPos */
typedef struct {
    u32 x;
    u32 y;
} OpposingPanelPos;

/* battle_getPhaseMode_800A152 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
} PhaseModeResult;

/* battle_getPlayerEmotionPriority */
typedef struct {
    u32 priority;     /* r0 */
    u32 field_2c;     /* r1: byte at state+0x2C */
    u32 field_0e;     /* r2: byte at state+0x0E */
    u32 field_21;     /* r3: byte at state+0x21 */
    u32 saved_r4;     /* r4: entry value, restored by the original's pop */
    u32 saved_r5;     /* r5: entry value, restored by the original's pop */
    u32 saved_r6;     /* r6: entry value, restored by the original's pop */
} EmotionPriorityResult;

/* battle_getPrepStatus_80299B6 */
typedef struct {
    u8 status;
    u32 aux_out;
} PrepResult;

/* battle_getSelectedChipForUse_800ED90 */
typedef struct {
    u32 chip;
    u32 chip_stat;   /* the chip's use frames */
    u32 damage, chips_held;
} ChipSelection_battle_getSelectedChipForUse_800ED90;

/* battle_getSubstateFinishedFlag_801FE5E */
typedef struct {
    u32 struct_addr;   /* address of eStruct203F7D8 */
    u32 finished;      /* zero-extended byte at offset 0 of that struct */
} SubstateFinishedRead;

/* battle_highlightPanelList */
typedef struct {
    u32 r1;
    u32 r3;
} panel_list_result;

/* battle_hitNextTargetOnFrontPanel */
typedef struct {
    u32 column; /* target column, or 0 if the target panel is off the field */
    u32 row;
} HitPanel;

/* battle_hopBetweenPanelsUpdate */
typedef struct {
    u32 r0, r1;
    u32 cmpLhs, cmpRhs;
    u32 nzValue;
} HopResult_battle_hopBetweenPanelsUpdate;

/* battle_hoverBobObjectUpdate */
typedef struct {
    u32 collision_flags;
    u32 flagResult;      /* value that gives the final N/Z flags */
    u32 addA, addB;      /* an addition that gives the final C/V flags */
} HoverBobResult;

/* battle_initAIChipQueueSlot3 */
typedef struct { u32 queue_result; u32 kept_value; } init_ai_chip_queue_slot3_result;

/* battle_initBeastSpAIChipQueues */
typedef struct {
    u32 slot_result;
    u32 clear_result;
} BeastQueueResult;

/* battle_initObjAE */
typedef struct {
    BattleObject *object;       /* the new object, or 0 if none could be spawned */
    u32 initResult;   /* the initializer's result, or panelX if nothing was spawned */
    u32 initArg;
    u32 callerObject; /* the caller's object, passed through unchanged */
} InitObjAEResult;

/* battle_initObject3Passes_80D4674 */
typedef struct {
    u32 r4;
    u32 r6;
} PreservedRegs_battle_initObject3Passes_80D4674;

/* battle_initObjectCombatState */
struct BattleInitCombatResult {
    u32 self_damage;       /* low halfword of the damage/stamina counter disabler */
    u32 disabler_high;     /* high halfword of the same word */
    u32 collision_address;
    u32 carry;
};

/* battle_isChipSpecialDarkInvisQualifying_8012ABC */
typedef struct {
    u32 qualifies;  /* r0 result: 1 or 0 */
    u32 r2;         /* value for r2 on paths that set it */
    u32 r2_mask;    /* 0xFFFFFFFF when r2 is set, 0 when r2 keeps the callee's value */
} ChipQualifyResult;

/* battle_jumpLaunchTick */
typedef struct {
    u32 result, aux1, aux2, aux3;
    u32 untouched;
    u32 flagLhs, flagRhs;
} JumpTickResult;

/* battle_lobbedBombUpdate */
typedef struct {
    u32 r0, r1, r2;  /* values left in r0-r2 */
    u32 flagValue;   /* value whose sign and zero-ness the caller sees */
    u32 addA, addB;  /* operands of an addition that yields the final carry and overflow */
} LobbedBombResult;

/* battle_lookupAllianceTableEntry_8010368 */
typedef struct {
    u32 first;
    u32 second;
} Sub8010368Entry;

/* battle_lowHPTileTrigger_8010660 */
typedef struct {
    u32 r0;   /* 1 if an effect was queued, else 0 */
    u32 r1;   /* value r1 holds on this exit path */
    u32 r4;   /* preserved: the original pops it */
    BattleObject *r5;   /* battle object, or the r5 returned by sub_80E90FE */
    u32 r6;   /* preserved: the original pops it */
    u32 r7;   /* preserved: the original pops it */
} LowHPTileResult;

/* battle_midRowFlagUpdate */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flagValue;
    u32 cmpLhs;
    u32 cmpRhs;
} MidRowResult;

/* battle_mulTableLookup */
typedef struct {
    u32 product;
    u32 param1;
} MulTableResult;

/* battle_objPlaySfxDelay */
typedef struct {
    u32 timer_before;
    u32 timer_after;    /* ticked timer, or 0 once the delay has expired */
} SfxDelayResult;

/* battle_objectAdvanceTimer */
typedef struct {
    u32 duration;
    u32 elapsed;
} PhaseTimerResult_battle_objectAdvanceTimer;

/* battle_objectCheckPanelByAlliance_800E5AC */
typedef struct {
    u32 r3;
    u32 flag_a;   /* SET_FLAGS_ADD operands that carry the N, Z, V flags */
    u32 flag_b;
} PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC;

/* battle_objectCheckPanelSideAndMark_80E3D1A */
typedef struct {
    u32 r0;
    u32 r1;
    u32 alliance;
} PanelMarkResult;

/* battle_objectCleanup */
typedef struct {
    BattleState *stateOrObject; AIData *aiDataOrMask; u32 flagValue;          /* leftover register values callers can see */
    BattleObject *callerObject;                  /* the caller's r5, handed back unchanged */
    u32 flagAddA, flagAddB;  /* addends that reproduce the final C and V flags */
} CleanupResult;

/* battle_objectCountdownPhaseAdvance */
typedef struct {
    u32 counter;
    u32 trigger;
} CountdownResult_battle_objectCountdownPhaseAdvance;

/* battle_objectDelay4ThenDestroy */
typedef struct {
    u32 remaining_time;  /* remaining time, or CUR_STATE_DESTROY once it runs out */
    u32 timer_before;    /* timer value before this tick, for the carry/overflow flags */
} DelayResult;

/* battle_objectDieOnCollisionHit_801A6D6 */
typedef struct {
    u32 r2;
    u32 r4;
    CollisionData *r7;
} ObjectDieResult;

/* battle_objectDispatchPanelChange_80C6CFC */
struct PanelChangeResult {
    u32 value_a;
    u32 value_b;
};

/* battle_objectIsOffStoredPanel */
typedef struct {
    u32 is_off_panel;   /* 1 if the object is not on its stored panel */
    u32 panel_y;
    u32 stored_x;
    u32 stored_y;
} StoredPanelCheck;

/* battle_objectIsOffscreenLeft */
typedef struct {
    u32 isOffscreen;  /* r0: 1 if the object has left the screen, else 0 */
    u32 left_limit_x;           /* r1: the edge constant, or whatever the sound call left there */
} OffscreenLeftResult;

/* battle_objectPhaseSnapToTarget */
typedef struct {
    u32 timer_before;   /* timer value before this frame's countdown */
    u32 r0;             /* remaining time, or the next phase once it ran out */
} SnapTickResult;

/* battle_objectPhaseWait90 */
typedef struct {
    u32 newTimer; /* timer after this frame's tick, or 0 once the wait is over */
    u32 oldTimer; /* timer before this frame's tick */
} Wait90Result;

/* battle_objectPhaseWaitThenNextAction */
typedef struct {
    u32 remainingTicks;  /* ticks left, or 0 once the wait has ended */
    u32 scratchValue;    /* the tick multiplier on the first frame, else the incoming value */
    u32 oldTimer;        /* timer before this frame's tick (determines C and V) */
} PhaseWaitResult_battle_objectPhaseWaitThenNextAction;

/* battle_objectPlayAnimAndDelay */
typedef struct {
    u32 timerBefore;
    u32 framesRemaining;
} PlayAnimDelayResult;

/* battle_objectTimedSelfDestructPhase */
typedef struct {
    u32 r0;
    u32 cmpLhs, cmpRhs; /* a compare giving the final C and V */
    u32 nzValue;        /* a value giving the final N and Z */
} SelfDestructResult_battle_objectTimedSelfDestructPhase;

/* battle_objectWait30Frames */
typedef struct {
    u32 remainingFrames; /* timer after this frame's tick, or 0 once the wait has ended */
    u32 timerBefore;     /* timer before this frame's tick, for the carry/overflow flags */
} WaitResult_battle_objectWait30Frames;

/* battle_objectWaitTimerStep */
typedef struct {
    u32 value;          /* frames left, or battleObject_beginAttackPhaseAndWait_80BEEA2's result once the wait is over */
    u32 nzValue;        /* a value with the final N and Z flags */
    u32 addendA;        /* an addition with the final C and V flags */
    u32 addendB;
} WaitTimerResult_battle_objectWaitTimerStep;

/* battle_object_aiSnakeArmUpdate_80ED154 */
typedef struct {
    u32 last_value; /* last value the step read or computed */
    u32 step_value; /* what the spawn or the strike left, else the value that came in */
} SnakeArmRegs;

/* battle_object_onAction8EndClearExtraVars_8109FA2 */
typedef struct {
    u32 r0;
    u32 cmpLhs;
    u32 cmpRhs;
    u32 nzValue;
} ClearExtraVarsResult;

/* battle_object_stepLifetimeDestroyOnHit_80C532E */
typedef struct {
    u32 r5;
    u32 r8;
} LifetimeStepResult;

/* battle_object_tryUseChipWhenLowHP_81131D8 */
typedef struct {
    u32 used;     /* 1 if the chip was used, else 0 */
    u32 aux1;     /* value the original leaves in its second result register on the path taken */
    Struct2035280 *object;   /* battle object address the original leaves behind */
} LowHpChipResult;

/* battle_offsetPointByAngle */
typedef struct {
    u32 x;
    u32 y;
    u32 yOffset;     /* vertical displacement added to y (needed for the C/V flags) */
    u32 tableOffset; /* byte offset of the angle's entry in the trig tables */
} OffsetPoint;

/* battle_panelAuraPhase */
typedef struct {
    u32 r0;
    u16 timer_before; /* Timer2 before the decrement (decides the carry/overflow flags) */
} PanelAuraResult;

/* battle_panelEffectTickHandler */
typedef struct {
    u32 value;
    u32 flag_a, flag_b;
} PanelTickResult_battle_panelEffectTickHandler;

/* battle_petNaviDisplayDrawRowTiles_8127060 */
typedef struct { u32 r4; u32 r5; u32 r6; u32 r7; u32 r10; } PreservedRegs_battle_petNaviDisplayDrawRowTiles_8127060;

/* battle_petNaviGetOffsetPair_8119C94 */
typedef struct {
    u32 x;
    u32 y;
} navi_stats_pair;

/* battle_phaseAdvanceOnePanel */
typedef struct {
    u32 flag_a;
    u32 flag_b;
} PhaseAdvanceResult;

/* battle_phaseAttackPanelInFront */
typedef struct {
    u32 timer_or_next_phase;           /* timer while winding up, else the new phase value */
    u32 r1;
    u32 nzValue;      /* value that gives the final N and Z flags */
    u32 cmpLeft;      /* a compare of these two gives the final C and V flags */
    u32 cmpRight;
} AttackPanelResult_battle_phaseAttackPanelInFront;

/* battle_phaseInitPanelOffset */
typedef struct {
    u32 timerBefore;   /* timer value before this frame's countdown */
    u32 value;         /* r0 result: remaining frames, or NEXT_PHASE_battle_phaseInitPanelOffset once expired */
} PanelOffsetResult_battle_phaseInitPanelOffset;

/* battle_phaseIntroDelay */
typedef struct {
    u32 timerBefore; /* timer value before this frame's tick (sets the condition flags) */
    u32 result;      /* ticks left, or 0 once the delay has ended */
} IntroDelayTick;

/* battle_phasePeriodicSoundWait */
typedef struct {
    u32 flagValue;    /* value the negative/zero flags are taken from */
    u32 cvLhs, cvRhs; /* operands whose addition yields the final carry/overflow flags */
} PeriodicSoundWaitResult;

/* battle_phaseSpawnAttackAndEffect */
typedef struct {
    u32 r0;
    u32 flag_lhs, flag_rhs;   /* an addition that reproduces the final C and V flags */
} SpawnPhaseResult;

/* battle_pickAllianceParamPanel */
typedef struct { u32 chosen_panel, search_status; } call_panelFlagCheck_8015D80_result_battle_pickAllianceParamPanel;

/* battle_pickBattleStateInitPtr_808CC34 */
typedef struct {
    u32 init_ptr;   /* chosen battle state init table */
    u32 ai_mode;    /* extra value passed back in r1 */
} BattleStateInitPick;

/* battle_pickMoreFrontObject */
typedef struct {
    u32 object;
    u32 r2;
} FrontPick;

/* battle_pickPaletteIndexForNavi_801002C */
typedef struct {
    u32 palette;
    u32 table_mask;
    u32 bonus_mask;
} NaviPaletteChoice;

/* battle_pickPanelNearClosestEnemy */
typedef struct { u32 pickedPanelX, pickedPanelY; } call_panelFlagCheck_8015D80_result_battle_pickPanelNearClosestEnemy;

/* battle_pickRandomOtherPanel */
typedef struct { u32 r0, r1, r2, r3; } call_sub_8015C94_result_battle_pickRandomOtherPanel;

/* battle_pickRandomPanelByAllianceParam */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r5;
} PanelPickResult_battle_pickRandomPanelByAllianceParam;

/* battle_pickRandomPanelFacingAdjacent */
typedef struct {
    u32 picked_x;        /* picked panel X, from GetRandomRelativePanelFiltered */
    u32 picked_y;        /* picked panel Y, from GetRandomRelativePanelFiltered */
    u32 caller_saved_a;  /* the caller's value on entry, restored by the adapter */
    u32 caller_saved_b;  /* the caller's value on entry, restored by the adapter */
} PanelPick_battle_pickRandomPanelFacingAdjacent;

/* battle_pickRandomPanelFiltered */
typedef struct {
    u32 x;
    u32 y;
} PickedPanel_battle_pickRandomPanelFiltered;

/* battle_pickRandomPanelForObject_810EB86 */
typedef struct {
    u32 panel, picked_index, picked_arg, picked_extra;
} PanelPickResult_battle_pickRandomPanelForObject_810EB86;

/* battle_pickRandomPanelXInRow */

/* battle_placeObjectOnSourcePanel_80E192C */
typedef struct {
    u32 r0, r3, r4; BattleObject *r5; u32 r6, r10;
} PlaceResult;

/* battle_quakePanelChargeShotTick_80BF000 */
typedef struct {
    u32 r0;     /* value left in r0 */
    u32 r1;     /* lifetime of the last effect spawned, else r1 as it came in */
    u32 timer;  /* advanced timer, compared against ATTACK_END_FRAME for the flags */
} ChargeShotStep;

/* battle_quakePanelWaitTick_80BF0F8 */
typedef struct {
    u32 timer_before; /* timer value before this frame's tick (decides C and V) */
    u32 timer_after;  /* timer value after this frame's tick, or 0 once it has expired (decides N and Z) */
} WaitTick;

/* battle_queueEmotionRequestSetPending_8029344 */
typedef struct {
    u32 saved_a, saved_b, saved_c, saved_d, saved_e, actor, saved_g;
} Sub8029344Regs;

/* battle_queueFixedOverlayOam */
typedef struct {
    u32 status;               /* queue result, or 0 when nothing was queued */
    u32 aux_a, aux_b, aux_c;  /* values from the call, or the inputs when nothing was queued */
    u32 arg_d, arg_e, arg_f;  /* caller's values, restored after the call */
    u32 object_addr;          /* caller's object address, restored after the call */
    u32 nz_source;            /* SET_FLAGS_NZ(nz_source) gives the N and Z the original leaves */
} QueueFixedOverlayResult;

/* battle_queueGfxVariant */
typedef struct {
    u32 queue_entry_ptr;   /* was r3: transfer queue entry the copy was placed in */
    u32 queue_next;        /* was r4: queue position after the copy was added */
    u32 queue_flags;       /* was r5 */
    u32 queue_index;       /* was r6 */
    u32 queue_state;       /* was r7 */
    bool z, n, c, v;
} call_QueueEightWordAlignedGFXTransfer_result_battle_queueGfxVariant;

/* battle_queueIntroRevealOamEntries_812674C */
typedef struct {
    u32 tile_end_col; /* as battle_runTransition_8125444 takes it */
    u32 menu;
    u32 reveal_word;
    u32 last_object;  /* as battle_runTransition_8125444 takes it */
} OamQueueRegs;

/* battle_regenEnemyUpdate */
typedef struct {
    u32 next_collision_accumulator;
} regen_enemy_result;

/* battle_releaseRelatedObject2_801140E */
typedef struct {
    u32 related;
    u32 action_phase;
} release_link_result;

/* reset_battle_object_phase() stores this: the current phase has not been set up yet */
#define PHASE_NOT_INITIALIZED 8

/* battle_rosterIconUpdate_811DF94 */
typedef struct {
    u32 value2;        /* post-update value, wrapper order */
    u32 value3;        /* post-update value, wrapper order */
    u32 sprite;        /* sprite after the update */
    u32 roster_entry;  /* the roster entry, unchanged */
} roster_icon_update_result;

/* battle_runFirstTutorialChatboxStep */
typedef struct {
    u32 r2;
    u32 cmpLhs, cmpRhs;
} TutorialStepResult;

/* battle_runObjectSpawnEntry */
typedef struct {
    u32 r0;        /* decremented timer, or the next phase once it has expired */
    u32 oldTimer;
} SpawnEntryResult;

/* battle_runPwrAtkRelated_8012EA0 */
typedef struct {
    BattleObject *r5; u32 r8, r9, r10, r11, r12;
} PwrAtkRegs;

/* battle_runTextboxUpdateAndSetStateBit1_8030F04 */
typedef struct {
    u32 offset_x;
    u32 offset_y;
    u32 offset_x_or_edge_product;
    u32 direction_x;
    u32 direction_y;
    u32 offset_y_or_mode;
    u32 saved_offset_x;
} TextboxRayResult;

/* battle_scanFieldPanelsEffect */
typedef struct {
    u32 spawnCount;     /* number of panels that matched */
    u32 requiredFlags;  /* panel filter used for the scan, by the object's alliance */
    u32 forbiddenFlags;
} FieldPanelScan;

/* battle_scanForwardForFlaggedPanel */
typedef struct {
    u32 r0, r1, r2, r3, r4;
    bool found;
} FlaggedPanelScan;

/* battle_scanPanelColumnForMatch */
typedef struct {
    u32 column;
    u32 row;
} ColumnScanResult;

/* battle_scanRowForFlaggedPanels */
typedef struct {
    u32 param2;    /* r2 */
    u32 obj;       /* r5: the object pointer after the last callee call */
} scan_row_result;

/* battle_scrollHitTestLineVsWedge_8030F7C */
typedef struct {
    u32 r0, r1, r4, r6, r7, r8, r9;
} seg_result;

/* battle_selectOpposingAliveActor */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;  /* chosen actor, or 0 when none is alive; entry value on the callee path */
    u32 r5;
} OpposingActorPick;

/* battle_setAnimAndAdvancePhase */
typedef struct {
    u32 framesLeft;
    u32 animationCache;
    u32 oldTimer;
} AnimPhaseResult;

/* battle_setBeastGateFlagIfSet_802DCDE */
typedef struct {
    u32 r0;       /* the flag mask if it was set, else the null object pointer */
    u32 nz_value; /* a value with the same N/Z flags as the original leaves */
} BeastGateResult;

/* battle_setDropEntry */
typedef struct {
    u32 resultR1;   /* r1 after the call: the callee's r1, or the slot offset if the slot was empty */
    u32 resultR3;   /* old slot entry, left in r3 on both paths */
    u32 slot;       /* address of the drop slot, left in r4 */
    u32 flagLhs;    /* operands of the final ADDS (battleState + slotOffset) */
    u32 flagRhs;
} DropSetResult;

/* battle_setEntityField11FF */
typedef struct {
    u32 resultValue;
    u32 flagValue;
} SetField11Result;

/* battle_setObjectToArmAnchorPos_8110D18 */
typedef struct {
    u32 spawn_result;
    u32 caller_slot_c;
    u32 caller_slot_a;
    u32 caller_slot_b;
} ArmAnchorResult;

/* battle_setVelocityTowardTargetPanel */
typedef struct {
    u32 duration_or_remainder;
    u32 duration_offset_or_divisor;
    u32 target_row_or_speed;
} TowardPanelResult;

/* battle_setupAIAttackVars_8011AF2 */
typedef struct {
    u32 r0;     /* next battle state, always 0x1E */
    u32 r1;     /* timer value stored to TimerOrCycles */
    u32 cmp_a;
    u32 cmp_b;
} sub_8011AF2_ret;

/* battle_setupCrackPanelEffect */
typedef struct {
    u32 r1;       /* panelX, or the alliance/direction halfword after a successful copy */
    u32 r2;       /* panelY */
    u32 r3;       /* element */
    u32 r5;       /* source object */
} CrackPanelRegs;

/* battle_setupNoCustomPlusObjectCollision */
typedef struct { u32 r0, r1, r2, r3, r4, r6, r7; bool z, n, c, v; } call_object_updateCollisionData_result_battle_setupNoCustomPlusObjectCollision;

/* battle_slideXUpdate */
typedef struct {
    u32 r0;       /* timer after the tick, or CUR_STATE_DESTROY; N/Z follow it */
    u32 flag_a;   /* flag_a + flag_b produces the final C and V */
    u32 flag_b;
} SlideXResult;

/* battle_slowTickTimers */
typedef struct {
    u32 unchanged;         /* 1 when the master slow timer kept its previous value, else 0 */
    u32 collData;          /* the object's collision data pointer */
    u32 masterTimerOffset; /* offset of the master slow timer in the collision data (0x80) */
} SlowTickResult;

/* battle_spawnA3SetupObject */
typedef struct {
    u32 r1, r5;   /* values the original leaves in these registers */
} A3SetupResult;

/* battle_spawnA5SetDamageAlliance */
typedef struct {
    BattleObject *object;
    u32 r1;
} SpawnA5Result;

/* battle_spawnAdjacentPanelHits_80C92F4 */
typedef struct {
    u32 r2;
    u32 r4;
    u32 r6;
    u32 r7;
} panel_attack_result;

/* battle_spawnAndInitObject0x33_80CA686 */
typedef struct {
    u32 object;          /* spawned object, or 0 */
    u32 caller_value;    /* the caller's kept value, unchanged */
} SpawnInitResult_battle_spawnAndInitObject0x33_80CA686;

/* battle_spawnAndInitObject2F_80C9CDA */
typedef struct {
    u32 result_arg0;
    u32 result_arg1;
    u32 result_arg2;
    BattleObject *result_arg5;
} SpawnInitResult;

/* battle_spawnAndInitObject58 */
typedef struct {
    BattleObject *object;        /* spawned object, or 0 if there was no free slot */
    u32 init_result;   /* left by the initializer, or arg0 if nothing was spawned */
    u32 arg1;
    u32 spawn_arg2;
    u32 parent;        /* the parent object, handed back unchanged */
} SpawnObject58Result;

/* battle_spawnAndLinkTypeF_80E1620 */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r5;
    u32 flags_val;
} SpawnLinkResult;

/* battle_spawnAnimEffectFromSource_80CA4D8 */
typedef struct {
    u32 panel_x;          /* passed in, unchanged */
    u32 panel_y;          /* passed in, unchanged */
    u32 element_or_flip;  /* element if the spawn failed, else the copied alliance/direction flags */
} SpawnCopyOutputs;

/* battle_spawnArmHitEffect_801A4A6 */
typedef struct { u32 r4; BattleObject *r5; u32 r6, r7; } ArmHitEffectRegs;

/* battle_spawnB3FromParamSlot */
typedef struct {
    u32 r2, r4, r5, r6, r7;
} b3_spawn_regs;

/* battle_spawnBasicObjectKind0x16_80C6CE4 */
typedef struct {
    u32 panel_x_or_init_result;
    u32 spawn_y;
} SpawnKind16Result;

/* battle_spawnBlockerIfPanelAheadSolid */
typedef struct {
    u32 r1;
    u32 r4;
    u32 r6;
    u32 r7;
} BlockerResult;

/* battle_spawnCollisionRegionAtObjectPanel_810C14A */
typedef struct {
    BattleObject *object;   /* r5 out - object pointer as updated by the callee */
    u32 r4;       /* preserved: entry value */
    u32 r6;       /* preserved: entry value */
    AIAttackVars *r7;       /* r7 out - entry value (the 0x4600 constant lives only inside the call) */
} CollisionRegionSpawn;

/* battle_spawnColumnHitboxes */
typedef struct {
    u32 panel_y_or_lifetime;
    u32 element_or_table_address;
} ColumnHitboxLeftovers;

/* battle_spawnEStructGroupSlot0_812D52E */
typedef struct {
    SubMenu *r5;
    u32 r7;
} SpawnRegs_battle_spawnEStructGroupSlot0_812D52E;

/* battle_spawnEffectPattern */
typedef struct {
    u32 r3;  /* last spawned object's r3, or the entry r3 if nothing spawned */
    BattleObject *r5;  /* object handle carried through the spawn calls */
    u32 r4;  /* entry r4, restored on return (the original pushes and pops it) */
    u32 r6;  /* entry r6 (spawn parameter), restored on return */
    u32 r7;  /* entry r7 (unclamped pattern id), restored on return */
} EffectSpawnResult;

/* battle_spawnElementPanelObject */
typedef struct {
    u32 object;               /* the new panel object, or 0 if none could be spawned */
    u32 parentAddr;           /* the spawning object's address, handed back to the caller */
} ElementPanelSpawn;

/* battle_spawnElementalProjectileForward */
typedef struct {
    u32 r0, r1;
    u32 status_value;   /* value that determines the final negative/zero flags */
    u32 cmp_a, cmp_b;   /* comparison that yields the final carry/overflow flags */
} ElemProjResult;

/* battle_spawnEnemyAndDestroy */
typedef struct {
    u32 r0;             /* remaining frames, or CUR_STATE_DESTROY; N/Z follow it */
    u32 r1;
    u32 carryOperandA;  /* operands of an addition that yields the final C and V */
    u32 carryOperandB;
} SpawnEnemyResult;

/* battle_spawnEnemyDecompressSprite */
typedef struct {
    u32 object;       /* r0: result of battle_spawnEnemyObject */
    u32 sprite;       /* r1: sprite value, as battle_spawnEnemyObject hands it back in r7 */
} SpawnedEnemy;

/* battle_spawnFixedArgEffect_wrapper_81345E8 */
typedef struct {
    u32 second, third;
    u32 kept_a, kept_b, kept_c;
} spawn_fixed_arg_result;

/* battle_spawnHitObject */
typedef struct {
    u32 r1;
    u32 r5;
} hit_object_result;

/* battle_spawnHitOnFlaggedPanel_80E5068 */
typedef struct {
    u32 r0, r1, r4; BattleObject *r5; u32 r6, r7;
} HitEntryRegisters;

/* battle_spawnInitializedObject6c_80D1EB8 */
typedef struct { u32 out_r1, out_r2, out_r3, out_r5; } SpawnBattleObjectResult;

/* battle_spawnLinkedChild2E */
typedef struct {
    u32 child;   /* spawned object, or 0 if none could be spawned */
    u32 r1;      /* child's updated header flags, or the spawner's r1 on failure */
    u32 r2;      /* the flag bit that was set, or the y argument on failure */
    u32 parent;  /* the spawning object, unchanged */
    u32 nzValue; /* value that decides the final N/Z flags */
} LinkedChildSpawn;

/* battle_spawnLinkedChildObject */
typedef struct {
    u32 child;  /* r0: the spawned object, or 0 if no slot was free */
    u32 parent; /* r5: the caller's object */
} LinkedChildResult;

/* battle_spawnLinkedElementObject */
struct linked_spawn_leftovers {
    u32 r1;
    u32 r2;
    u32 r3;
};

/* battle_spawnLinkedObj3C */
typedef struct {
    u32 z_or_pool_end;      /* untouched leftover from object_spawnType4 */
    u32 parent;  /* r5: the parent object, unchanged */
    u32 r6;      /* untouched leftover from object_spawnType4 */
} linked_obj3c_result_t;

/* battle_spawnLinkedObjType2d */
typedef struct {
    u32 r2;
    u32 r5;
} LinkedSpawnResult_battle_spawnLinkedObjType2d;

/* battle_spawnLinkedObject4C */
typedef struct {
    u32 object;       /* r0: the spawned object, or 0 if the spawn failed */
    u32 r1;
    u32 r2;
    u32 flag_source;
} LinkedSpawnResult_battle_spawnLinkedObject4C;

/* battle_spawnLinkedObjectA0 */
typedef struct {
    u32 r2; /* new object's header flags, or panelY if nothing spawned */
    u32 r3; /* parent's alliance/direction halfword, or element if nothing spawned */
    BattleObject *r5; /* the parent object, handed back to the caller */
} LinkedSpawnResult_battle_spawnLinkedObjectA0;

/* battle_spawnLinkedObjectOnPanel_80C6EE0 */
typedef struct {
    u32 r0;         /* spawned object, or 0 if the spawn failed */
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;         /* always the source object (restored by the pop) */
    u32 flag_value; /* N and Z come from this value; C and V end up clear */
} LinkedSpawnResult_sub_80C6EE0;

/* battle_spawnLinkedPanelObject */
typedef struct {
    u32 r1;
    u32 r2;
    BattleObject *r5;
} LinkedPanelSpawn;

/* battle_spawnLinkedType1Obj3 */
typedef struct {
    BattleObject *obj;  /* r0: the spawned object, or 0 if the spawn failed */
    u32 r1;
    u32 r2;
    u32 r3;   /* returned unchanged: the original pushes and pops it */
    BattleObject *r5;   /* returned unchanged: the original pushes and pops it */
} LinkedSpawnResult_battle_spawnLinkedType1Obj3;

/* battle_spawnLinkedType3 */
typedef struct {
    u32 panel_x;
    u32 panel_y;
    u32 element_or_facing;
    u32 parent_address;
} LinkedSpawnRegs_battle_spawnLinkedType3;

/* battle_spawnLinkedType3Object */
typedef struct {
    u32 object;
    u32 r3;
} LinkedSpawn_battle_spawnLinkedType3Object;

/* battle_spawnLinkedType4Object */
typedef struct {
    u32 r2;
    u32 r5;
} LinkedSpawnRegs_battle_spawnLinkedType4Object;

/* battle_spawnLinkedType71Object_80D2B8E */
typedef struct {
    ObjectHeader *r0;
    BattleObject *r5;
} spawn_link_result;

/* battle_spawnObj1E */
typedef struct {
    u32 r2;
    u32 r3;
} SpawnObj1EResult;

/* battle_spawnObj27LinkedToR5 */
typedef struct {
    u32 object;     /* the new object, or 0 if none could be spawned */
    u32 r1;         /* new header flags, or whatever the spawner left if it failed */
    u32 r2;         /* the flag bit that was set, or the caller's r2 if the spawn failed */
    BattleObject *parent;     /* the caller's object, handed back in r5 */
    u32 flag_value; /* the last value tested: new header flags, or 0 on failure */
} SpawnLinkedResult_battle_spawnObj27LinkedToR5;

/* battle_spawnObject21 */
typedef struct {
    u32 panelXOrFlag;
    u32 panelYOrFlags;
    u32 elementOrAllianceAndFlip;
} SpawnObject21Result;

/* battle_spawnObject3COnPanel */
typedef struct {
    u32 panel_x;     /* panel X */
    u32 element_or_side;   /* the element, or the parent's alliance and flip once spawned */
    u32 parent; /* back in r5 */
} SpawnOnPanelResult;

/* battle_spawnObject42LinkedToSource */
typedef struct {
    u32 r1, r2, r3, r5;
} LinkedSpawnRegs_battle_spawnObject42LinkedToSource;

/* battle_spawnObject49 */
typedef struct {
    u32 object;          /* spawned object pointer (the original's r0 after mov r0, r5) */
    u32 r1, r2, r3;      /* caller's arguments, restored by the original's pop */
    BattleObject *r5;              /* caller's r5, restored by the original's pop */
} BattleSpawnObject49Result;

/* battle_spawnObject56LinkedToOwner_80C44A8 */
typedef struct {
    BattleObject *spawned;
    u32 header_flags;   /* header flags of the new object */
    u32 flag_mask;      /* the flag bits set in the header; with no new object what the spawn left */
    u32 nz_value;
} linked_spawn_result;

/* battle_spawnObject5FAtPanel_80D04DA */
typedef struct {
    u32 r1_out;
    u32 r3_out;
    u32 r5_out;
} sub_80D04DA_result;

/* battle_spawnObject66Linked */
typedef struct {
    u32 panel_x_or_flags;   /* flag byte | 0x10 on success, entry r0 on failure */
    u32 panel_y_or_link_flag;   /* 0x10 on success, entry r1 on failure */
    u32 element;   /* entry r2, unchanged */
    u32 owner;   /* entry r5 (owner object), unchanged */
} spawn_object66_result;

/* battle_spawnObject6dOnPanel */
typedef struct {
    u32 r1;       /* panel X if the spawn failed, else the header flag bit */
    u32 r3;       /* element if the spawn failed, else the parent's alliance/flip */
    u32 parent;   /* the spawning object, back in r5 */
} SpawnObject6dResult;

/* battle_spawnObject81LinkedToSource */
typedef struct {
    u32 panel_x;
    u32 panel_y;
    u32 element_or_facing;
    u32 source;
} LinkedSpawnResult_battle_spawnObject81LinkedToSource;

/* battle_spawnObject8dAtPanelWithDamage */
typedef struct {
    u32 r1, r2, r3;
    u32 owner;
} SpawnObject8dResult;

/* battle_spawnObjectB3 */
typedef struct {
    u32 r2;
    u32 r4;
    u32 r5;
} SpawnB3Result;

/* battle_spawnObjectB4AtPanel */
typedef struct {
    ObjectHeader *object;        /* the new object, or 0 if the spawn failed */
    u32 parent;
} SpawnB4Result;

/* battle_spawnObjectBA */
typedef struct {
    u32 z;      /* handed back in r3 */
    BattleObject *owner;  /* the caller's object, handed back in r5 */
} SpawnObjectBAResult;

/* battle_spawnObjectBBAndInit */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} SpawnObjectBBResult;

/* battle_spawnObjectBDFromTemplate */
typedef struct {
    u32 r1;   /* the header flag bit if spawned, else panelX unchanged */
    u32 r3;   /* the parent's alliance/flip halfword if spawned, else element unchanged */
} SpawnBDResult;

/* battle_spawnObjectC1 */
typedef struct {
    ObjectHeader *object;   /* the new type-3 object, or 0 if none could be spawned */
    u32 parent;
} SpawnObjectC1Result;

/* battle_spawnObjectType93 */
typedef struct {
    BattleObject *object;          /* the spawned object, or 0 if no slot was free */
    u32 parent;          /* the caller's object, handed back in r5 */
} SpawnType93Result;

/* battle_spawnPanelAttackObject */
typedef struct {
    u32 r1;
    u32 r3;
    u32 parent;
} PanelAttackSpawnResult;

/* battle_spawnPanelBreakEffect */
typedef struct {
    u32 panel_x_or_flag, panel_y_or_header_flags, element_or_alliance;  /* what the original leaves in r1-r3 */
    BattleObject *parent;      /* the caller's object, restored to r5 */
} PanelBreakEffectRegs;

/* battle_spawnPanelHitObject_80C82A8 */
typedef struct {
    u32 r2;
    u32 r3;
    u32 r5;
} PanelSpawnRegs_battle_spawnPanelHitObject_80C82A8;

/* battle_spawnPanelObjectFromSource_80CE6E6 */
typedef struct {
    u32 r1, r3, r5;
} PanelSpawnResult_sub_80CE6E6;

/* battle_spawnRelatedType4Object */
typedef struct {
    u32 object;   /* r0: spawned object pointer (0 on failure) */
    u32 r1;
    BattleObject *related;  /* r5: unchanged input */
} spawn_related_regs;

/* battle_spawnRowCollisionsByAlliance */
typedef struct {
    u32 r0;   /* r0 at loop exit */
    u32 r1;   /* r1 at loop exit */
    u32 r4;   /* entry value, restored */
    u32 r6;   /* entry value, restored */
    u32 r7;   /* entry value, restored */
} SpawnRowsResult;

/* battle_spawnSelfPanelCollisionRegion */
typedef struct {
    u32 caller_first;
    u32 caller_second;
    u32 caller_third;
    BattleObject *spawned_object;
} self_region_result;

/* battle_spawnTempAttackDelayPhase */
typedef struct {
    u32 r0;
    u32 oldTimer;
} DelayPhaseResult_battle_spawnTempAttackDelayPhase;

/* battle_spawnType195Object */
typedef struct {
    u32 panel_x_or_header_flag, panel_y_or_header_flags, element_or_facing;
} Type195Regs;

/* battle_spawnType1BStrike */
typedef struct {
    BattleObject *object;   /* new type-1 B-strike object, 0 if none could be spawned */
    u32 r1;       /* panelX if the spawn failed, else what the object initializer left */
    u32 element;  /* the element argument, handed back in r3 */
    u32 owner;    /* the caller's r5 object, restored */
} BStrikeSpawn;

/* battle_spawnType23ObjectWithProps */
typedef struct {
    BattleObject *object;    /* spawned object, or 0 if none could be spawned */
    u32 r1;        /* values the original leaves in r1-r3 */
    u32 r2;
    u32 r3;
    u32 parent;    /* the caller's object, restored to r5 */
} SpawnType23Result;

/* battle_spawnType37Object */
typedef struct {
    u32 panelXOrFlagBit;
    u32 panelYOrHeaderFlags;
    u32 elementOrAllianceFlip;
    BattleObject *parent;
} Type37SpawnResult;

/* battle_spawnType4Obj71 */
typedef struct {
    u32 spawned_object;   /* the object the spawn produced, returned to the caller */
    BattleObject *caller_value;     /* the caller's value, handed back unchanged */
} spawn_type4_result;

/* battle_spawnType4ObjectWithActiveFlag_80E06F8 */

/* battle_spawnType4WithExtraVars */
typedef struct {
    BattleObject *object;      /* r0: the new battle object, or 0 if none was free */
    u32 spawn_x_or_init_word;          /* r1: arg0, or what BasicBattleObjectInitialize left in r1 */
    u32 spawn_y;          /* r2: arg1 */
    u32 element;          /* r3: arg2 */
    BattleObject *savedR5;     /* r5: caller's r5, restored */
} SpawnType4Result;

/* battle_spawnType52 */
typedef struct {
    u32 object;   /* spawned object, or 0 if no slot was free */
    u32 flags_or_panel_x;       /* new object's flags byte, or param0 if the spawn failed */
    u32 element;       /* param2, handed back to the caller */
    u32 r5;       /* the caller's r5, handed back unchanged */
} SpawnType52Result;

/* battle_spawnType53Object */
typedef struct {
    u32 panelX;
    u32 panelY;
    u32 r3;      /* element if the spawn failed, else the copied alliance/flip */
    u32 parent;
} SpawnType53Result;

/* battle_spawnType58Object */
typedef struct {
    u32 panelX;    /* r1: the X panel that was passed in r0 */
    u32 panelY;    /* r2: the Y panel that was passed in r1 */
    u32 r3;        /* r3: the element, or the parent's alliance/flip if an object spawned */
    u32 parent;    /* r5: the spawning object, unchanged */
} Type58SpawnResult;

/* battle_spawnType6FAndInitObject_80D2580 */
typedef struct {
    u32 init_result;
    u32 spawn_aux;
    u32 unchanged_arg;
    u32 spawn_ctx;
} SpawnType3InitResult;

/* battle_spawnType70LinkedObject */
typedef struct {
    u32 panel_x_or_header_flag;
    u32 element_or_facing;
    u32 parent;
} LinkedObjectSpawn;

/* battle_spawnType7AWithAlliance */
typedef struct {
    u32 data_address, y_left, z_left, object_address;
} SpawnAllianceResult;

/* battle_spawnTypeB2Object */
typedef struct {
    u32 y_or_header_flags;
    u32 parent;
} SpawnB2Result;

/* battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84 */
typedef struct {
    u32 object;      /* r0: spawned object, 0 if the spawn failed */
    u32 panelX;      /* r1 */
    u32 panelY;      /* r2 */
    u32 r3;          /* r3 */
    u32 sourceObj;   /* r5: caller-supplied object, restored unchanged */
} SpawnTypeD3Result;

/* battle_spawnTypeFObjectInitState_80C6548 */
typedef struct {
    ObjectHeader *object;   /* r0: the spawned object pointer, or 0 if the spawn failed */
    u32 element;  /* r3: the element argument, left behind by the original's pop */
    BattleObject *source;   /* r5: the source object, restored unchanged */
} SpawnTypeFResult;

/* battle_spendAllianceBugfrags_800F4B2 */
typedef struct {
    u32 r3;
    u32 flag_a;
    u32 flag_b;
} SpendBugfragsResult;

/* battle_startOrRestartEffectsOverlay_801FE24 */
typedef struct { u32 camera_state, buffer_a, buffer_b; } SessionState;

/* battle_statePeriodicElementDamage */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
} DamageTickResult;

/* battle_statusListClaimSlot_801DC7C */
typedef struct {
    u32 added;   /* r0: 0 = slot claimed, 1 = already listed or list full */
    u32 r2;      /* duplicate/full: object field of the slot the scan stopped on;
                    claim: the SetRequestBits callee's leftover r2 */
    u32 slots_left_or_new_kind;      /* duplicate/full: slots left in the scan; claim: the new kind */
    u32 cmp_a;   /* the adapter runs SET_FLAGS_CMP(cmp_a, cmp_b) to restore c/v */
    u32 cmp_b;
} AddStatusResult;

/* battle_stepArcMotion */
typedef struct {
    u32 r0;           /* decremented timer, or CUR_STATE_DESTROY when the arc ends */
    u32 r1;           /* new Z velocity, or the cleared flag bit when the arc ends */
    u32 timerBefore;  /* step timer before the decrement, for the C/V flags */
} ArcStepResult;

/* battle_stepCycleCounter3 */
typedef struct {
    u32 wrapped;  /* 1 when the counter completed a cycle on this step */
    u32 count;    /* counter value after the step */
} CycleStep;

/* battle_stepSlideMovement */
typedef struct {
    u32 r0, r1;
    u32 nz_value;        /* a value whose N/Z match the final flags */
    u32 cv_lhs, cv_rhs;  /* an addition whose C/V match the final flags */
} SlideStepResult_battle_stepSlideMovement;

/* battle_submenuOpenTextWindows_812B4AC */
struct sub_812B4AC_kept {
    u32 first, second, third, fourth;
};

/* battle_sweepLinePanels */
typedef struct {
    u32 r2, r4;
} SweepResult_battle_sweepLinePanels;

/* battle_updateTimedObject_80D4D34 */
#define timedObjectHandlers ((u32 *)(uintptr_t)A_off_80D4D60)   /* the timed object's action handlers */

/* submenu_chipSelectTryJackIn: try_jack_in_sub_8133D64 */
#define jackInTurnActions ((const u32 *)(uintptr_t)A_byte_8133E34)   /* turn actions that the jack-in check looks up */

/* battle_timedHitCheckUpdate */
/* (no result: the object is changed in place) */

/* battle_timerExpireKillSelfAndRelated */
typedef struct {
    u32 r0;                       /* remaining time, or 0 once expired */
    u8 *r1;                       /* ExtraVars pointer once expired, else unchanged */
    u32 flagLhs, flagRhs;         /* an addition that yields the final carry/overflow */
} TimerExpireResult;

/* battle_timerToEndBattle */
typedef struct {
    u32 r0;             /* value left in r0 (timer - 1, or 1 after expiry) */
    u32 r1;             /* r1 (unchanged unless the expiry path calls the helper) */
    u32 timer_before;   /* timer value the decrement was applied to */
} TimerTickResult_battle_timerToEndBattle;

/* battle_tryEncounter_80AA4C0 */
typedef struct {
    Rec_get_battle_effects_from_settings_settings *result;   /* r0 */
    u32 out_r2;   /* r2 */
} EncounterResult;

/* battle_tryUpdateObjectSprite */
typedef struct {
    u32 updated;     /* 1 if the sprite was updated, else 0 */
    u32 r1;          /* leftover r1 on the path taken */
    BattleObject *related_obj; /* leftover r3 on the path taken */
} TryUpdateSpriteResult;

/* battle_tutFullSynchroTextStep */
typedef struct {
    u32 phaseIndex;
    u32 scratchWord;
} TutFullSynchroRegs;

/* battle_tutorialCheckEmotionMsg */
typedef struct { u32 message; u32 actorAddr; } TutorialEmotionCheck;

/* battle_updateChipPanelAttackObject */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 carryLhs;
    u32 carryRhs;
} ChipPanelAttackResult;

/* battle_updateLinkState_803DEB4 */
typedef struct {
    u32 status;
    u32 r1;
    u32 sound_param;
} LinkUpdateResult_battle_updateLinkState_803DEB4;

/* battle_updateNaviForm */
typedef struct {
    u32 r0;
    u32 flag_lhs;
    u32 flag_rhs;
} NaviFormResult;

/* battle_updatePanelEffectList */
typedef struct {
    u32 r1;
    u32 r5;
} panel_effect_result;

/* battle_updateRelatedObjectSprite */
typedef struct {
    u32 r1;         /* value the original leaves in r1 */
    u32 r3;         /* value the original leaves in r3 */
} RelatedSpriteUpdate;

/* battle_updateSlideMovement */
typedef struct {
    u32 r1;      /* value left in r1, which callers read */
    u32 object;  /* battle object pointer as handed back by the callees */
} SlideMovementResult;

/* battle_updateTimedDespawn */
typedef struct {
    u32 value;
    u32 nzValue;
    u32 addA;
    u32 addB;
} TimedDespawnResult;

/* battle_updateTimerObject */
typedef struct {
    u32 r0;
    u32 addA, addB;     /* an addition that produces the exit C and V flags */
    u32 nzValue;        /* a value that produces the exit N and Z flags */
} TimerObjectUpdate;

/* battle_useSelectedChip */
typedef struct {
    u32 result;   /* 1 if the selected chip was used, else 0 */
    u32 last_checked_value;       /* r1 as the original leaves it on the path taken */
    u32 r4;
    u32 r6;
} UseChipResult_battle_useSelectedChip;

/* battle_validateFacingPanelAlliance_80265FE */
typedef struct {
    u32 facing_panel;
    u32 second_value;
} PanelCheckResult_battle_validateFacingPanelAlliance_80265FE;

/* battle_wait30FramesThenSetAction8 */
typedef struct {
    u32 framesLeft;   /* timer after the tick, or 0 once the action has changed */
    u32 framesBefore; /* timer before the tick, for the carry/overflow flags */
} WaitResult_battle_wait30FramesThenSetAction8;

/* battle_waitFlaggedFrameThenPlayAnim4 */
typedef struct {
    u32 value;      /* returned value: phase, attribute or timer */
    u32 auxWord;    /* second output: frame flag when the frame was found, else the input word */
    u32 nzValue;
    u32 cmpLhs;
    u32 cmpRhs;
} WaitFrameResult;

/* battle_waitLinkResultSyncTick_8009BC8 */
typedef struct {
    u32 result;
    u32 cmpLeft;
    u32 cmpRight;
    u32 nzValue;
} WaitSyncResult;

/* battle_waitTimerThenPhase8 */
typedef struct {
    u32 timerOrPhase; /* decremented timer, or the new phase if the wait ended */
    u32 oldTimer;     /* timer before this tick (determines C and V) */
} WaitTimerResult_battle_waitTimerThenPhase8;

/* battle_walkStepPhaseUpdate */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flagValue;
} WalkStepResult;

/* battle_whiteFlashVanishHandler */
typedef struct {
    u32 r1;
    u32 r3;
} VanishRegs;

/* beastsp_feedBoardCodeInput */
typedef struct {
    u32 r5;   /* battle object pointer, returned after the secret-code check */
    u32 r10;  /* context pointer, passed through unchanged */
} FeedResult;

/* beastsp_updateMotion */
typedef struct {
    u32 sprite;
    u32 r10;
} beastsp_updateMotion_result;

/* bg_LoadFullScreenTilesAndSetup_812AFB0 */
typedef struct {
    u32 kept_first; SubMenu *menu; u32 kept_third;
} BgLoadSavedValues;

/* bg_ReloadBackgroundRegion_5_3_81281C0 */
typedef struct {
    u32 r4;
    SubMenu *r5;
} BgRegionRegs;

/* bg_redrawScrollingLayers_8133E88 */
typedef struct {
    u32 r4;
    SubMenu *r5;
    u32 r6;
    u32 r7;
} RestoredRegs_bg_redrawScrollingLayers_8133E88;

/* bg_writeTileIdRow_80018E0 */
typedef struct {
    u32 endColumn;   /* column just past the last tile written, wrapped to the row */
    u32 columnMask;  /* always 0x1F, the column mask used by the loop */
    u32 layerOffset; /* layer << 11, byte offset of the selected tile-id block */
    u32 srcEnd;      /* source pointer advanced past the copied halfwords */
    s32 remaining;   /* loop counter after the run; the adapter sets the flags from it */
} BgRowWrite;

/* bgmap_WriteTileIdAtBlock_800187C */
typedef struct {
    u32 offset;          /* byte offset of the block inside the tile-ID map */
    u16 *address;         /* guest address the tile ID was written to */
    u32 screen_offset;   /* screen << 11, returned as the screen offset */
    u32 map_base;        /* tile-ID block table pointer; used for the flags */
} TileIdWriteResult;

/* blindVisualHandledHere_8016934 */
typedef struct {
    BattleObject *obj;      /* r5 on return */
    union {
        u32 r1;       /* r1 on return */
        u32 alliance_or_tested_flags; /* the same word: the flags tested last, or the alliance */
    };
    Toolkit *toolkit;  /* r10 on return */
} blind_result;

/* boss_updateStateByStoryFlags_80A931C */
typedef struct {
    u32 r4; /* entry r4, to restore before returning */
    u32 r5; /* entry r5, to restore before returning */
    u32 r6; /* entry r6, to restore before returning */
    u32 r7; /* entry r7, to restore before returning */
} SavedRegs_sub_80A931C;

/* bugFrag_getStoredValue_802D15E */
typedef struct {
    u32 value;
    Rec_dword_2006740 *address;
} StoredValueResult;

/* buildChipAvailabilityTable_81258F8 */
typedef struct {
    s32 count;
    u32 r2_out;   /* leftover r2 from the loop's last iteration (output register) */
} ChipTableResult;

/* buildComChipFilter_8125C08 */
typedef struct {
    u32 count;
    u32 r2;
    u32 r3;
} FilterResult;

/* calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE */
typedef struct {
    u32 finalDamage;     /* 32-bit sum of PanelDamage1..5 (stored as 16 bits) */
    u32 panel6Damage;    /* halfword PanelDamage6, read after the store */
    u32 collisionData;   /* the battle object's collision data pointer */
} FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE;

/* camera_CopyScrollToRenderLayers_80302F8 */
typedef struct {
    Camera *camera;
    u32 mask;
} ScrollCopyResult;

/* camera_computeScrollDelta_8030E8C */
typedef struct {
    u32 delta_x, delta_y, r4, r6, r7, r8, r9;
} ScrollDelta;

/* camera_moveByDelta_80310B0 */
typedef struct {
    u32 moved;
    u32 r4;
    u32 camera_y;
    u32 flag_a;
    u32 flag_b;
} CameraDeltaResult;

/* camera_raiseYWithLimit */
typedef struct {
    u32 cameraPtr;      /* camera struct pointer, read from the toolkit */
    u32 previousLimitY; /* Y limit read before any update */
} CameraRaiseResult;

/* camera_syncBgScroll */
typedef struct {
    u32 r3;       /* render info pointer */
    u32 r4;       /* scroll mask */
    u32 r5;       /* camera pointer */
} BgScrollSyncResult;

/* camera_updateDerivedOffsets_803007C */
typedef struct {
    u32 scroll_x;      /* ScrollX, before truncation to 16 bits */
    u32 next_z;        /* nextZ, reloaded from the camera */
    u32 zero;          /* always 0 */
    u32 camera_y;      /* CameraYInt, negated */
    u32 neg_next_y;    /* nextY, negated */
    u32 neg_next_x;    /* nextX, negated */
    u32 y_int;         /* flags come from 0 - y_int */
} CameraOffsets;

/* chatbox_8041EB0 */
typedef struct {
    u32 r0;        /* result returned in R0 */
    u32 r4;        /* cursor after this step */
    u32 cmp_lhs;   /* operands that reproduce the C and V flags of the path */
    u32 cmp_rhs;
} ChatboxResult_chatbox_8041EB0;

/* chatbox_8041F10 */
typedef struct {
    u32 r1;
    u32 anim_request;
    u32 next_script;
} chatbox_advance_result_chatbox_8041F10;

/* chatbox_8041FB4 */
typedef struct {
    u32 status;     /* r0: always 1 */
    u32 command_bytes; /* r2: left at 4 by the original */
    u32 slot_ptr;      /* r4: slot the text was copied into */
    u32 table_offset;  /* r6: unchanged when no table offset is applied */
    u32 slot_address;  /* r7: chatbox + CHATBOX_SLOT_COUNTER */
} ChatboxOpenResult;

/* chatbox_8042418 */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7;
    u32 add_lhs;   /* r4 before the final ADDS r4, #3 (that add sets C and V) */
} ChatboxResult_chatbox_8042418;

/* chatbox_804244C */
typedef struct { u32 a; u32 b; } CmpOperands_chatbox_804244C;

/* chatbox_80425A0 */
typedef struct {
    u32 add_a;
    u32 add_b;
} ChatboxFlagOperands;

/* chatbox_8043008 */
typedef struct {
    u32 value;
    u32 next_record;
} ChatboxStep_chatbox_8043008;

/* chatbox_80430A0 */
typedef struct {
    u32 dest;            /* text slot the script was copied into; becomes r4 */
    u32 depthBytes;      /* (depth - 1) * 4, the value the original leaves in r0 */
    u32 depthSlotOffset; /* 0x140 + depthBytes, the value the original leaves in r1 */
} ChatboxPushResult_chatbox_80430A0;

/* chatbox_cmdPlayMusic_80422E8 */
typedef struct {
    u32 completed;        /* 1: the command is done */
    u32 next_script_addr; /* address of the following command */
} PlayMusicCommandResult;

/* chatbox_cmd_playerFixedAnim_8041EE8 */
typedef struct {
    u32 status;        /* command result: 0 */
    u32 saved_state;   /* player byte copied into the chatbox */
    u32 next_script;   /* script pointer past this 3-byte command */
} PlayerFixedAnimResult;

/* chatbox_countChipAcrossFolders */
typedef struct {
    u32 count;      /* r0: number of matching chips */
    u32 folderBase; /* r3: base of the last folder scanned */
} ChipCountResult_chatbox_countChipAcrossFolders;

/* chatbox_getWindowLayout_8028904 */
typedef struct {
    u32 box_x;
    u32 box_y;
    u32 entry_table;
} TextBoxSetup;

/* chatbox_initTextLineBuffer_8049CF8 */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
} ExitRegs_chatbox_initTextLineBuffer_8049CF8;

/* chatbox_loadNaviTextLine_80420BC */
typedef struct {
    u32 dest;
    u32 ptr_offset;
    u32 slot_addr;
} ChatboxResult;

/* chatbox_processPurchaseIfNotOwned */
typedef struct {
    u32 not_owned;
    u32 r0, r1, r4, r5, r6, r7, r8, r9;
} purchase_result;

/* chatbox_pushTextLevel_8042128 */
typedef struct {
    u32 result;        /* r0: always 1 */
    u32 historyOffset; /* r1: offset of the history slot that received cmd+4 */
    u32 textBank;      /* r4: chatboxTextSlots + slot*64, the per-slot text buffer */
} ChatboxPushResult;

/* chatbox_runScriptAndSetWhiteDot803FE74 */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c; } call_CopyByEightWords_result_chatbox_runScriptAndSetWhiteDot803FE74;

/* chatbox_scriptCmdSetFlags3e80_8042350 */
typedef struct {
    u32 cursor;
    u32 flagWord;
} chatbox_scriptCmdSetFlags3e80_result;

/* chatbox_scriptOpClearFlag40_80422FC */
typedef struct {
    u32 status;
    u32 next_cursor;
} ScriptOpResult;

/* chatbox_scriptWaitPlayerFrameStep_8041F1C */
typedef struct {
    u32 wait_done;          /* 1 when the wait is satisfied, else 0 */
    u32 next_script_ptr;    /* script pointer, advanced past the wait command when satisfied */
    u32 preserved_arg;      /* the argument passed in, returned unchanged */
} wait_player_step_result;

/* chatbox_setCutsceneStateByte_8042FF4 */
typedef struct {
    u32 r0;
    u32 r2;
    u32 r4;
} ChatboxSetByteResult;

/* chatbox_stackPop */
typedef struct {
    u32 popped; /* 0 if the stack had nothing to pop, else 1 */
    u32 end_byte;     /* END_E5 if the top entry was cut short, else unchanged */
} ChatboxStackPopResult;

/* chatbox_stateSetFlag40Advance_804230C */
typedef struct {
    u32 advanced;   /* always 1: the "advanced" result */
    u32 cursor;     /* caller's cursor, moved forward by one step */
} chatbox_advance_result;

/* checkAnyCounterReached360 */
typedef struct {
    u32 reached;      /* 1 if some counter is at the limit, else 0 */
    u32 last_address; /* address of the last counter examined (left in r1) */
} CounterScan;

/* checkCurrentMapEventFlag_80902DC */
typedef struct {
    u32 r4;        /* passthrough: the original pops r4-r7 untouched */
    u32 r5;
    bool flag_set; /* TestEventFlag result: Z clear when the flag is set */
} MapFlagResult;

/* checkOWObjectInteractions_80037f4 */
typedef struct { u32 r4; u32 r6; u32 r7; } OWPairResult;

/* chipCycle_rotateSChipSlotsAndReapply_8137790 */
typedef struct {
    u32 result;
    u32 r4;
    u32 r6;
    u32 r7;
} ChipCycleResult;

/* chipSelect_QueueEntryIconGfx_8028284 */
typedef struct {
    union {
        u32 r1;
        u32 next_dest; /* the same word: where the next icon goes */
    };
    u32 r3;
    u32 r4;
    u32 r7;
} ChipIconQueueRegs;

/* chip_renderListEntry */
typedef struct {
    u32 r4; Rec_render_list_entry_chip *r5; u32 r6, r7;
} RenderListEntryRegs;

/* clock_breakPlayTimeIntoHMSF_8000DE0 */
typedef struct {
    u32 hours;
    u32 minutes;
    u32 seconds;
    u32 frames;
} PlayTimeHMSF;

/* compactEntryWords_800AA64 */
typedef struct {
    u32 write_ptr;  /* first word after the compacted entries (ends in r1) */
    u32 end_ptr;    /* one past the end of the block (ends in r3, also the flag compare value) */
} CompactWords;

/* copyBgTileBand */
typedef struct {
    u32 r3;
    u32 r4;
    u32 r5;
} BgBandSavedRegs;

/* countSetEventFlags */
typedef struct {
    u32 count;
    u32 second_count;
    u32 last_flag_value;
    ObjectHeader *passthrough_a;
    u32 passthrough_b;
} CountSetEventFlagsResult;

/* custMenuUpdateWaitSelectionState_8026CCC */
typedef struct {
    u32 r2, r3, r4, r5, r6, r8, r9, r11, r12;
} CustMenuWaitRegs;

/* customMenu_getPairCoordParams_8028938 */
typedef struct {
    u32 value0;   /* returned in r0 */
    u32 value1;   /* returned in r1 */
    u32 data;     /* returned in r6: address of the byte table */
} Params8028938;

/* customScreen_redrawChipSlot_8029CD4 */
typedef struct {
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
} ChipSlotRedrawResult;

/* custom_resetSelectedChipState_80293F8 */
typedef struct {
    u32 tag_value;
} ChipWalkResult;

/* cutsceneObject_tickStepAndCountdown_808A084 */
typedef struct {
    u32 status;
    u32 timer_minus_one;
} update_result;

/* cutscene_addPhaseTableStepToXY_809B9EC */
typedef struct {
    u32 x;   /* r1: new X position, stored at obj+0 */
    u32 dy;  /* r2: scaled Y delta (the original leaves it in r2) */
    u32 y;   /* r3: new Y position, stored at obj+4 */
} StepResult_cutscene_addPhaseTableStepToXY_809B9EC;

/* decodePackedIdFields_802C54C */
typedef struct {
    u32 kind;
    u32 low;
    u32 high;
} PackedIdFields;

/* decompAndCopyData */
typedef struct {
    u32 flag_lhs;    /* operands of the last addition, which decides C and V */
    u32 flag_rhs;
} CopyListResult;

/* divsi3_814DA9C */
typedef struct {
    u32 quotient;       /* r0: signed quotient, 0 when dividing by zero */
    u32 divisor;        /* r1: divisor magnitude as the long division left it */
    u32 magnitude;      /* r2: unsigned quotient */
    u32 bit;            /* r3: quotient bit matching the final divisor position */
    u32 signs;          /* r12: numerator ^ denominator; top bit = negative result */
    u32 flag_lhs;
    u32 flag_rhs;
} DivideResult_divsi3_814DA9C;

/* e_copyBgTileBlock11x3 */
typedef struct {
    u32 r4, r5, r6, r7;
} CallerSavedRegs;

/* e_countSetEventFlags */
typedef struct {
    u32 set_count;
    u32 flag_total;
} FlagCount;

/* e_pickBre5TagBlock */
typedef struct {
    u32 r0;   /* chosen block address, or BRE5_NO_BLOCK */
    u32 r2;   /* r2 after the call */
} PickResult_e_pickBre5TagBlock;

/* e_scenarioEffectStateCountersAnySet */
typedef struct {
    u32 sum;
    u32 last_byte;
} EffectCounterTotals;

/* e_setEntryField14Signed */
typedef struct {
    u32 r0;
    u32 r1;
    u32 magnitude;
} SetEntryField14Result;

/* e_setEntryValue0C */
typedef struct { u32 r1, r2; bool z, n; } call_getStructFrom2008450_result_e_setEntryValue0C;

/* enemy_getArmPosition_800F26C */
typedef struct {
    u32 v0, v1, v2, v3; BattleObject *v4;
} ArmPosition;

/* event_mergeFlagRegions */
typedef struct {
    u32 r2, r3;             /* values left in r2/r3 */
} MergeFlagsResult;

/* folderHasFlaggedChip */
typedef struct {
    u32 found;  /* 1 if any chip in the list has the flag, else 0 */
    u32 chips;  /* address of the chip list that was searched */
} FlaggedChipSearch;

/* folder_CountChipsOfCodeOrSkipEntry_8117AA0 */
typedef struct {
    u32 state_a;
    u32 state_b;
    u32 row_position;
} ChipCountResult_folder_CountChipsOfCodeOrSkipEntry_8117AA0;

/* folder_checkChipAllowedByLimits_8135080 */
typedef struct {
    u32 limit_status; /* 0: the chip may be added; 2: its class is full */
    u32 message;      /* what folder_chipMoveError shows with the status */
    u32 mode;
    u32 index;
} ChipCheckResult;

/* freeMapObject_80A55CC */
typedef struct {
    u32 r2;
    u32 r5;
} FreeMapObjectResult;

/* genericAI_exitAttackStateAfterDelay_81097BA */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 addLhs, addRhs;
} ExitDelayResult;

/* getAreaTableEntry_808FFC0 */
typedef struct {
    u32 half0;   /* entry+0, halfword shifted left 16 */
    u32 half1;   /* entry+2, halfword shifted left 16 */
    u32 byte0;   /* entry+4 */
    u32 byte1;   /* entry+6 */
} MapEntryValues;

/* getBattleDropEntry */
typedef struct {
    u32 word0;
    u32 word8;
    Rec_DropEntry_entry_addr *entry_addr;
} DropEntry;

/* getBattleObjectStateInfo_800EDD0 */
typedef struct {
    u32 chip_id;
    u32 chip_stat;                /* Unk_0E of the hand entry; 0 for a held chip */
    u32 attack_total;             /* attack, element bonus and boost of the hand entry; 0 for a held chip */
    u32 bonus_kind_or_chips_held; /* kind of the element bonus; number of chips held for a held chip */
    u32 chip_word;                /* two bytes of the hand entry; unchanged for a held chip */
} BattleObjectStateInfo;

/* get_sqDistToPoint */
typedef struct {
    u32 sqDist;
    u32 dySq;
} SqDistResult;

/* What the value list handler reports; kept as it was when the list is not run. */
typedef struct {
    u32 last_row;
    u32 wrap;
} ValueListState;

typedef struct {
    bool carry, overflow, ran_script;
    ScreenFadeResult fade;
} NaviDisplayStepResult;

/* sprite_of_actor() (battle_initObjectFromRelatedObject): the sprite that shows an actor */
typedef struct {
    u32 category;
    u32 index;
} ActorSprite;

/* battle_dispatchSpawnHelperByKind_8010DF6: what the spawn helper leaves besides the object it stores in its owner */
typedef struct {
    u32 second; /* the spawner's second leftover value, or the spawn argument */
    u32 third;  /* the spawner's third leftover value, or the helper's address */
    bool carry;
} SpawnHelperRest;

/* getIndexed20ByteTableEntry_80355DE */
typedef struct {
    u32 entry_address;
    u32 table_base;
    u32 byte_offset;
} Indexed20ByteEntry;

/* getIndexedSignedBytePair_8018842 */
typedef struct {
    u32 first;   /* first signed byte, sign-extended */
    u32 second;   /* second signed byte, sign-extended */
    u32 table_offset;   /* r3 as left by getAnmSeqRowIndexTableEntry */
    u32 kept_value;   /* unchanged: the original pops the saved r4 */
} IndexedBytePair;

/* getKeyedTableEntry_811FB84 */
typedef struct {
    u32 value;      /* -> r0: slot pointer, or 0xFFFFFFFF if not found */
    u32 lastKey;    /* -> r2: key word the scan ended on */
    u32 slotList;   /* -> r3: slot-pointer list selected on a match */
    u32 r4, r5, r6, r7; /* pass-through: the original pops these back */
} KeyLookup;

/* getOWPlayerSpriteFrameParameters_809E434 */
typedef struct { u32 frameParam0, frameParam1, frameParam2, frameParam3; } call_sprite_getFrameParameters_result_getOWPlayerSpriteFrameParameters_809E434;

/* getRecordFlagBit3 */
typedef struct {
    u32 bit3_set;     /* 1 if flag bit 3 (value 8) is set, else 0 */
    u32 flags;        /* the halfword at entry + 4, zero-extended */
    Rec_RecordFlagRead_entry *entry;        /* address of the record entry */
    u32 entry_offset;
} RecordFlagRead;

/* getRemainingChipCount */
typedef struct {
    u32 remaining;  /* r0 */
    u32 count;      /* r2 */
} ChipCountResult_getRemainingChipCount;

/* getTimeTierFromSum */
struct TimeTierResult {
    u32 tier;        /* 0, 1 or 2 */
    u32 limit;       /* last threshold compared against */
    u32 lastSample;  /* last halfword read from the table */
    u32 sum;         /* sum of the samples */
};

/* get_countChipsWithByte7 */
typedef struct {
    u32 count;
    u32 wanted_byte;
} CountChipsResult;

/* gfx_QueueNextChunkedGfxTransfer_80281C4 */
typedef struct {
    u32 dest;
    u32 caller_word_a;
    u32 caller_word_b;
} chunked_gfx_result;

/* gfx_flushDataListAndContinue_802811C */
typedef struct {
    u32 r4, r5, r6;
} gfx_flush_outputs;

/* grid_stepPackedTileCoordsInDirection */
typedef struct {
    u32 packed;
    u32 dx_scaled;
} PackedStep;

/* groundmanMinigameFindActiveEntry */
typedef struct {
    u32 found;
    u32 entry_index;
} FindActiveEntryResult;

/* handleRenderBlindForSpecificObjectsMaybe_80169BE */
typedef struct {
    u32 action_type_or_flags;   /* the current action, the actor type or the state flags, whichever was tested last */
    u32 alliance_or_blind_flag;   /* the object's alliance, or the blind bit it was tested with */
    BattleObject *object;
    u32 cmpA;     /* CMP cmpA, cmpB gives the final C and V */
    u32 cmpB;
    u32 nzValue;  /* the final N and Z are those of this value */
} RenderBlindResult;

/* initBackgroundTilemap */

/* initChapterSlots_80478B8 */
typedef struct {
    u32 value0, value1, value2, value3;
} CalleeSavedRegs;

/* input_recordStateChangeForEntry_800A0D6 */
typedef struct {
    u32 released;   /* newly released bits, returned in r2 */
    u32 entry;      /* address of the entry, returned in r3 */
} InputStateChange;

/* internet_drawHpDigits_8033E0C */
typedef struct {
    u32 hud_object;       /* address of the HUD object that was drawn */
    u32 ease_direction;   /* HP_DIR_*: which way the shown HP moved */
    u32 last_digit_shift; /* final value of the digit shift counter */
    u32 digit_printed;    /* 1 once a non-zero digit was drawn */
} hp_draw_regs;

/* isFolderSlotInUse_81377EC */
typedef struct {
    u32 slotIndex;
    u32 lastNibble;
} FolderSlotScan;

/* isScreenFadeActive_80062FC */
typedef struct {
    u32 active_flag;
    u32 fade_offset;
} ScreenFadeCheck;

/* jackIn_attemptJackInCheck_808CFB8 */
typedef struct {
    u32 result;   /* r0 */
    u32 last_lookup_value;       /* r2 as the original leaves it */
} JackInCheck;

/* keyItems_ResetInventoryAndGrantScenarioItems_803CD74 */
typedef struct {
    u32 workPtr, workIndex, auxValue, auxPtr, toolkit, listPtr, listEnd;
} KeyItemsResetResult;

/* library_rebuildCollectedChipList_8125B3C */
typedef struct {
    u32 count;        /* -> r0: number of entries collected */
    u32 scratch_r2;   /* -> r2: value the original leaves behind in r2 */
} ChipListResult;

/* link_getSlotState_803F740 */
typedef struct { u32 state; u32 is_empty; u32 partner_slot_value; u8 entry; } ModeLookupResult;

/* link_resetOrStartWaitTimer_8130864 */
typedef struct {
    u32 r0, r4, r5;
} WaitTimerRegs;

/* link_resetOrWaitAndSwitchState_81318B0 */
typedef struct {
    u32 r4;
    SubMenu *r5;
} LinkResetResult;

/* loadConstArgsAndPairTable_80288D0 */
typedef struct {
    u32 first_arg;
    u32 second_arg;
    u32 pair_table;
} PairTableArgs;

/* loc_8039578 */
typedef struct {
    u32 r0;
    u32 r1;
} ResetStateResult;

/* m4aSoundMain */
typedef struct {
    u32 r0;
    u32 r3;
} SoundFrameResult;

/* map_triggerEnterMapOnWarp_8005C04 */
typedef struct {
    u32 target_map_id;
    u32 old_map_group;
    u32 old_last_map_group;
    u32 player_z;
} EnterMapOnWarpResult;

/* memory_bcdConvert */
typedef struct {
    u32 packed_digits;            /* first result: the packed BCD value */
    u32 limit_or_divisor;         /* second result: the limit, or the last divisor used */
    u32 digits_or_passthrough_a;  /* third result: the digits, or the first extra input */
    u32 counter_or_passthrough_b; /* fourth result: 0, or the second extra input */
    u32 flag_a, flag_b;           /* operands for SET_FLAGS_ADD in the adapter */
} BcdResult;

/* menu_drawChipDescription */
typedef struct {
    u32 r4;
    S2008450 *r5;
    u32 r6;
    u32 r7;
    u32 r10;
    u32 r11;
} ChipDescRegs;

/* menu_handleListInput_8129D00 */
typedef struct {
    u32 r4, r5, r6, r10;
} sub_8129D00_result;

/* menu_lookupStateTableByte_81322C8 */
typedef struct {
    u32 value;
    u32 table;
} TableLookup_menu_lookupStateTableByte_81322C8;

/* menu_lookupSubIndexTableByte_81322D8 */
typedef struct {
    u32 entry;
    u32 table_address;
} TableLookupResult;

/* menu_moveCursorUpDown_811FA22 */
typedef struct {
    u32 index; /* new cursor position */
    u32 item_count;   /* number of menu items */
    u32 wrap_or_sound;   /* the wrap option, or what the cursor sound request leaves */
    u32 last_loaded;   /* the last key mask or index loaded */
} CursorMove;

/* mysteryData_lookupForNavi_809FC96 */
typedef struct { u32 first_text_param, second_text_param, type_offset, reward_type; } MysteryDataResult_mysteryData_lookupForNavi_809FC96;

/* mysteryData_registerNpcVisit */
typedef struct {
    u32 result;     /* r0 */
    u32 entryByte1; /* r1 */
    MysteryDataSpawnPosition *dataPtr;    /* r2 */
} NpcVisitResult;

/* navicust_checkPartPlacement */
typedef struct {
    u32 r0;          /* value returned in r0 */
    u32 flag_value;  /* the original's last tst operand, for nz */
} PartPlacementResult_navicust_checkPartPlacement;

/* navicust_checkPieceOverlap */
typedef struct {
    u32 found;  /* 1 = overlap found, 0 = none */
    u32 occupant_or_board_x;  /* hit byte value, or leftover column counter */
    u32 board_y;  /* current row offset in grid-B coordinates */
} overlap_result;

/* navicust_getCellProgramId */
typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_sub_8135F34_result;

/* navicust_getPlacementGridOffset_8136318 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r4;
} GridMarginPos;

/* navicust_validatePartPlacement */
typedef struct {
    u32 verdict; /* 0 = the part may lie there */
    u32 detail;
} PartPlacementResult_navicust_validatePartPlacement;

/* npc_checkKeyItemTrampoline_803D138 */
typedef struct {
    u32 owned_flag;
    u32 aux_2;
} sub_803D138_out;

/* npc_freeAllObjectsThenSpawnObjectsFromList */
typedef struct {
    u32 cursor;
    u32 index;
    u32 script;
} NpcListResult;

/* npc_overworld_CheckStateFlags50000_809F638 */
typedef struct {
    u32 result;
    u32 mask;
} StateFlagCheck;

/* npc_renderEntryRows */
typedef struct {
    u32 r4; SubMenu *r5; u32 r6, r7;
} npc_entry_regs;

/* npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c */
typedef struct {
    u32 first_value;
    u32 which_script;
    u32 anim_script;
} npc_spawn_caller_values;

/* npc_talkIfFlagSet */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;    /* value whose N/Z flags the function ends with */
} TalkResult;

/* npc_updateDiagonalLeapMovement_809e9da */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    /* The original's last flag-setting instruction is an ADDS of flag_a + flag_b. */
    u32 flag_a;
    u32 flag_b;
} LeapUpdateResult;

/* npc_updateGuarded */
typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
} npc_guard_regs;

/* npc_updateLeapMovement_809e95e */
typedef struct {
    u32 r0;          /* new Z, or what the script enable left behind on landing */
    u32 previousZ;   /* Z before this step */
    u32 floorZ;      /* ground height under the NPC, 16.16 */
    u32 newZ;        /* Z after this step's hop delta */
    u32 nzValue;     /* value whose N/Z match the flags on return */
} NpcLeapResult;

/* npc_verifyCodePuzzleEntry */
typedef struct {
    u32 r0, r1, r2, r3;   /* results */
    u32 flag_cmp_a;       /* SET_FLAGS_CMP operands: set C and V */
    u32 flag_cmp_b;
    u32 flag_nz;          /* SET_FLAGS_NZ operand: set N and Z */
} VerifyResult;

/* obj_getSpriteFlag10AndRenderInfoHigh_8002F3E */
typedef struct {
    u32 mosaic_high;    /* high byte of the render info's mosaic size */
    u32 sprite_flag10;  /* sprite flag 0x10 of the object's sprite (0 or 0x10) */
} SpriteFlagMosaic;

/* object_actionSlideForward */
typedef struct {
    u32 timer_before;
    u32 last_value;
} SlideStep;

/* object_advanceToPhase4SpawnAttack */
typedef struct {
    u32 value;                  /* the timer while winding up, else what the spawn returned */
    u32 caller_spawn_params;    /* caller's value, unchanged */
    u32 caller_link_slot;       /* caller's value, unchanged */
    u32 carryAddA, carryAddB;   /* an addition that yields the final C and V flags */
    u32 nzValue;                /* a value that yields the final N and Z flags */
} AdvanceToPhase4Result;

/* object_advanceXAndCull */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzSource;
} AdvanceResult;

/* object_applySelfCollision_8019F44 */
typedef struct {
    u32 result;
    u32 flag_operand_a;   /* ADDS operands: N/Z/C of the original flags */
    u32 flag_operand_b;
} SelfCollisionResult;

/* object_bounceStep */
typedef struct {
    u32 value;
    u32 collision_data;
    u32 cmp_lhs;
    u32 cmp_rhs;
} BounceStepResult;

/* object_breakPanel_dup3 */
typedef struct {
    u32 changed;  /* 1 if the panel was broken or cracked, else 0 */
    u32 r1;       /* leftover r1 and r2, which callers can see */
    u32 r2;
    u32 flag_a;   /* flag_a + flag_b == changed, with the C and V the original leaves */
    u32 flag_b;
} BreakPanelResult;

/* object_calculateFinalDamage2 */
typedef struct {
    u32 lastValue; /* r2: last adjusted hit value */
    u16 *statsAddr; /* r3: collision data + 0x80 (address of the total) */
    u32 statsBase; /* collision data base, the ADDS operand that sets V */
} FinalDamageResult;

/* object_changeSolidPanelType */
typedef struct {
    u32 r3;
    u32 cmpLhs;
    u32 cmpRhs;
} ChangeSolidPanelResult;

/* object_checkBreakPanelAtPanel */
typedef struct {
    u32 panel_x, panel_y, spawn_arg2, spawn_arg3;
} BreakPanelArgs;

/* object_classifyPanelDeltaDirection_800E994 */
typedef struct { u32 code; u32 dy; u32 flag_src; } E994Result;

/* object_cornfiestaUpdate */
typedef struct {
    u32 r1;
    u32 flagValue;  /* value that determines the negative and zero flags */
    u32 cmpA, cmpB; /* comparison that determines carry and overflow */
} CornfiestaResult;

/* object_countAllyPanels_800C6F0 */
typedef struct {
    u32 mismatchCount;   /* r0: panels whose alliance differs from their status/variant */
    u32 unflaggedCount;  /* r1: mismatched panels with none of the blocking flags set */
    u32 mismatchSlots;   /* r2: bit n set when slot n counted in mismatchCount */
    u32 unflaggedSlots;  /* r3: bit n set when slot n counted in unflaggedCount */
    u32 keptR4;
    u32 keptR7;
} PanelScanResult_object_countAllyPanels_800C6F0;

/* object_decrementPhaseCountdown */
typedef struct {
    u32 phase, collision_data, flags; /* the last two as they came in while the countdown runs */
    u32 flagLhs, flagRhs;  /* SET_FLAGS_ADD operands that reproduce the NZCV result */
} PhaseCountdownResult;

/* object_delayedAppearPhaseStep */
typedef struct {
    u32 timerBefore;
    u32 remainingOrPhase;
    u32 objectAddress;
} DelayedAppearStep;

/* object_destroyProcState */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nz_value;
    u32 cmp_a;
    u32 cmp_b;
} DestroyProcResult;

/* object_executeQuakeStrikeAttack */
typedef struct {
    u32 object; /* r5 on return */
    u32 r8;     /* r8 on return (left by the panel-effect spawn) */
    u32 r4;     /* r4 on return: the entry value */
    u32 r6;     /* r6 on return: the entry value */
    u32 r7;     /* r7 on return: the entry value */
} QuakeStrikeResult;

/* object_exitAttackState_801171C */
typedef struct {
    u32 ai_or_collision_data;   /* address of the AI data, or of the collision data when the flags were cleared */
    u32 carry; /* C flag on return: 0 when the attack's flags were cleared */
    u32 keep_mask;    /* all ones when r2 and r3 keep what they held (the flags stay), else 0 */
    u32 object_flags; /* the object flags for r2, or 0 */
    u32 ai_data;      /* the AI data pointer for r3, or 0 */
    u32 goes_on;      /* all ones when a step did not leave the attack state (r1 keeps what it held), else 0 */
} ExitAttackResult;
/* the start value of a record that a step fills: the attack goes on, its flags stay */
#define ATTACK_FLAGS_KEPT ((ExitAttackResult){ .keep_mask = 0xFFFFFFFF })

/* What an attack step returns while its attack goes on: it did not call object_exitAttackState. */
#define ATTACK_GOES_ON ((ExitAttackResult){ .keep_mask = 0xFFFFFFFF, .goes_on = 0xFFFFFFFF })

/* object_fadeSpriteToWhiteStep */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_object_fadeSpriteToWhiteStep;

/* object_fallIntoHoleDestroy */
typedef struct {
    u32 state;       /* the state word written to the object */
    u32 clearedFlag; /* the value written to the related object's header flags */
} FallIntoHoleResult;

/* object_findPlacementPanelAhead */
typedef struct {
    u32 column;      /* Chosen panel, or (0, 0) if placement failed. */
    u32 row;
    u32 stopColumn;  /* Anchor panel, or (0, 0) if the scan left the field. */
    u32 stopRow;
} PlacementPanel;

/* object_getClosestPanelMatchingRowFiltered */
typedef struct {
    u32 position;
    u32 flagValue;   /* Z is clear when a panel was found */
    u32 filterArg1, filterArg2, filterArg3;
    u32 callerValueA; BattleObject *callerValueB;
} PanelSearchResult_object_getClosestPanelMatchingRowFiltered;

/* object_getPanelInFlipDirection */
typedef struct {
    u32 column;      /* panel X, or 0 if none was found */
    u32 row;         /* panel Y if a column was found, else whatever the failing search left in r1 */
    u32 flagValue;   /* value whose N/Z flags the function returns (0 = no usable panel) */
} FlipPanel;

/* object_getPanelRegion */
typedef struct {
    u32 count;    /* number of panels written to the output list */
    u32 r1_left;  /* value the original leaves in r1 */
} PanelRegion;

/* object_hidePanel */
typedef struct {
    PanelData *panel_data;  /* address of the panel's data, or 0 if there is no such panel */
    u32 r1;          /* 0 after hiding a panel, else whatever the lookup left in r1 */
} HidePanelResult;

/* object_highlightPanelRegion */
typedef struct {
    u32 row_or_lookup_address;
    u32 row_index_or_flip_mode;
    u32 highlighted; /* what the last panel highlight left, or the flip mode for an empty shape */
} HighlightRegionLeftovers;

/* object_hopResolveLanding */
typedef struct {
    u32 x, y;   /* world coordinates of the landing panel, or the starting panel if the hop is cancelled */
    u32 dx, dy; /* panel step after bouncing; dx is 0 if the hop is cancelled */
} HopLanding;

/* object_initSpriteState3_80AA2F8 */
typedef struct {
    u32 r2;
    u32 r10;
    u32 r11;
} ObjectInitResult;

/* object_isPanelStandable */
typedef struct {
    u32 row_or_panel_aux, r2, r3, r5;
    u32 nzValue;   /* value whose N and Z match the flags the original leaves */
    bool c, v;     /* carry and overflow from the last call (see note below) */
} PanelStandableResult;

/* object_landFlightOnTargetPanel */
typedef struct {
    u32 r0, r1, r2, r3;   /* result registers */
    u32 nz_value;         /* N and Z are those of this value */
    u32 cv_a, cv_b;       /* ADDS operands that give the original's C and V */
} LandResult;

/* object_moveByVelocityThenDestroy */
typedef struct {
    u32 ret;      /* r0: timer after decrement, or CUR_STATE_DESTROY when the object is destroyed */
    u32 pos_y;    /* r1 */
    u32 pos_z;    /* r2 */
    u32 vel_x;    /* r3 */
    u32 vel_y;    /* r4 */
    u32 vel_z;    /* r6 */
    u32 end_ptr;  /* r7: obj + 0x40 after the original's last ldm/stm */
    u32 flag_a;   /* flags = CMP(flag_a, flag_b) */
    u32 flag_b;
} VelocityStepResult;

/* object_moveStepTick */
typedef struct {
    u32 r0;      /* final r0 */
    u32 r1;      /* final r1 */
    u32 nz_val;  /* value the last N/Z-setting instruction saw */
    u32 cmp_a;   /* operands of a CMP that reproduces the final C and V flags */
    u32 cmp_b;
} MoveStepTickResult;

/* object_moveToPlayerPanel */
typedef struct {
    u32 r4;
    BattleObject *r5;
    u32 r6;
    u32 r7;
} MoveToPanelRegs;

/* object_mrWeatherProximityTrigger_80A95A8 */
typedef struct {
    OverworldMapObject *r5;
    u32 r10;
} MrWeatherTriggerResult;

/* object_phase100SpawnT3b6 */
typedef struct {
    u32 timerOrPhase; /* ticked timer, or the next phase value once the timer runs out */
    u32 timerBefore;  /* timer before this tick; the caller's C/V flags come from it */
} SpawnT3b6PhaseResult;

/* object_phaseHighlightPanelBlink */
typedef struct {
    u32 r0;
    u32 flag_a;
    u32 flag_b;
} BlinkResult_object_phaseHighlightPanelBlink;

/* object_phaseStealPanels */
typedef struct {
    u32 cmp_a;
    u32 cmp_b;
} steal_phase_result;

/* object_phaseTeleportBehindTarget */
typedef struct {
    u32 value;          /* value of the phase; N and Z follow it */
    u32 addend1;        /* addend1 + addend2 yields the final carry and overflow */
    u32 addend2;
    u32 battle_object;  /* the battle object address, written back to the caller */
} TeleportPhaseResult;

/* object_projectileAdvanceXTick */
typedef struct {
    u32 obj;   /* r5 as the callees left it */
    u32 r10;   /* r10 as the callees left it */
} ProjectileTickResult;

/* object_queueChoiceOam */
typedef struct {
    u32 r4, r5, r6, r7;
} choice_oam_regs;

/* object_repeatActionTimerUpdate */
typedef struct {
    u32 flags_or_timer;
    u32 r1;
    u32 r5;
} RepeatTimerResult;

/* object_selectFadeToState8 */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands_object_selectFadeToState8;

/* object_setCounterTime */
typedef struct {
    u32 actor_type_or_mask;
    AIData *ai_data;
    u32 collision_address;
    u32 flag_lhs;
    u32 flag_rhs;
} CounterResult;

/* Default counter time, in frames, given to an object when its counter is reset (object_setDefaultCounterTime). */
enum { DEFAULT_COUNTER_TIME_FRAMES = 0x10 };

/* The object flags that stop an object from moving, as object_canMove tests them (dword_800E5F8). */
enum { OBJECT_IMMOBILE_FLAGS = 0x5040 };

/* The second of the two name id ranges that battle_getAttackTargetCountByNameRange counts enemies in. */
enum { SECOND_NAME_RANGE_LOW = 0x3D, SECOND_NAME_RANGE_HIGH = 0x184 };

/* object_setPanelAlliance */
typedef struct {
    u32 lastValue;
    u32 preservedFirst;
    BattleObject *preservedSecond;
    u32 preservedThird;
    u32 context;
} PanelAllianceResult;

/* object_spawnAttackObject */
typedef struct {
    u32 r2;          /* header flags of the new object, or panelY if the spawn failed */
    u32 r3;          /* alliance/flip of the new object, or element if the spawn failed */
    u32 flagValue;   /* value the final N/Z flags come from (0 if the spawn failed) */
} AttackSpawnResult_object_spawnAttackObject;

/* object_spawnAttackProjectile */
typedef struct {
    u32 panelX;          /* handed back in the first output */
    u32 elementOrFlip;   /* element, or the owner's alliance/flip if the spawn succeeded */
} AttackProjectileResult;

/* object_updateCollisionPanels */
typedef struct {
    u32 direction; /* the direction code of the step (object_classifyPanelDeltaDirection_800E994) */
    u32 delta_y;   /* new panel Y - old panel Y (left in r1) */
    u32 old_x;     /* the panel the object came from (left in r2 and r3) */
    u32 old_y;
    u32 step_size; /* what the last test of the step compared with 2 (flags) */
    u32 done_mask; /* all ones; 0 in PANELS_NOT_UPDATED, where r1 to r3 keep what they held */
} CollisionPanelsResult;

/* What an attack step returns while its object stays on its panel: it did not call object_updateCollisionPanels. */
#define PANELS_NOT_UPDATED ((CollisionPanelsResult){ .done_mask = 0 })

/* object_spawnCollisionRegion */
typedef struct {
    BattleObject *object; u32 panel_x, panel_y, element; BattleObject *template_object;
    u32 flag_a, flag_b;   /* SET_FLAGS_ADD operands: sum 0, carry = C */
    u32 done_mask;        /* all ones; 0 in REGION_NOT_SPAWNED, where r1 to r3 keep what they held */
} CollisionRegionResult;

/* What a step returns that did not call object_spawnCollisionRegion. */
#define REGION_NOT_SPAWNED ((CollisionRegionResult){ .done_mask = 0 })

/* object_spawnDimmingRegionUpToBlockedPanel */
typedef struct {
    u32 region_or_column; /* address of the region, or the column past the field's edge where the walk ended */
    u32 flags_or_row;     /* value the spawn leaves, or the row */
} DimmingRegionResult_object_spawnDimmingRegionUpToBlockedPanel;

/* object_spawnElemWithParent */
typedef struct {
    u32 r1, r3, r5;
} ElemSpawnRegs;

/* object_spawnLinkedCopy */
typedef struct {
    u32 panel_x_or_header_flag;
    u32 element_or_facing;
    u32 parent;
} LinkedCopyResult;

/* object_spawnLinkedType3 */
typedef struct {
    u32 object;          /* address of the new object, or 0 if the spawn failed */
    u32 link_value;      /* the copied alliance and direction, or the spawn's list value if it failed */
    BattleObject *owner;
    u32 neighbor_or_slot_mask; /* these two as the spawn itself returned them */
    u32 z_or_pool_end;
} SpawnLinkedResult_object_spawnLinkedType3;

/* object_spawnLinkedType41Helper */
typedef struct {
    u32 r0;
    u32 r5;
} LinkedSpawnResult_object_spawnLinkedType41Helper;

/* object_spawnCollisionEffect: which of its checks ended it, or that the effect was spawned */
typedef enum {
    EFFECT_OUTCOME_NO_HIT,   /* no collision flag asks for an effect */
    EFFECT_OUTCOME_BLOCKED,  /* the hit was blocked */
    EFFECT_OUTCOME_NONE_SET, /* the hit has no effect of its own */
    EFFECT_OUTCOME_SPAWNED
} CollisionEffectOutcome;

/* object_spawnRelatedChildEffect_80E08C4 */
typedef struct {
    u32 r0;
    u32 r1;
    BattleObject *r5;
} SpawnRelatedResult_object_spawnRelatedChildEffect_80E08C4;

/* object_spawnType115 */
typedef struct {
    ObjectHeader *object;    /* r0: spawned object pointer, or 0 if the spawn failed */
    u32 r5;        /* r5: always the template object, unchanged */
} SpawnPanelResult_object_spawnType115;

/* object_spawnType28LinkedToParent */
typedef struct {
    BattleObject *child;   /* new BattleObject, or 0 if none could be spawned */
    u32 r1;      /* parent's alliance/flip, or the spawner's r1 if there is no child */
    BattleObject *parent;  /* the caller's object, handed back in r5 */
} LinkedSpawn_object_spawnType28LinkedToParent;

/* object_spawnType30WithSourceLink */
typedef struct {
    u32 r1, r4, r5, r6, r7;
} SpawnOutputs;

/* object_spawnType3PanelHit */
typedef struct {
    u32 panel_x_or_alliance;
    u32 object_address;
} PanelHitResult;

/* object_startFlinchState */
typedef struct {
    u32 next_collision_accumulator;
    u32 object;
} FlinchResult;

/* object_stepDiveDescent */
typedef struct {
    u32 r1, r2;
    u32 carryA, carryB;  /* operands of an add that yields the final C and V */
    u32 nzValue;         /* value that yields the final N and Z */
} DiveStepResult_object_stepDiveDescent;

/* object_stepMoveToTargetPanelThenDim */
typedef struct StepFlags_object_stepMoveToTargetPanelThenDim {
    u32 cmpLeft, cmpRight;
} StepFlags_object_stepMoveToTargetPanelThenDim;

/* object_stepMoveX */
typedef struct {
    u32 status;
    u32 objectAddr;
    u32 flagsLhs;
    u32 flagsRhs;
} StepMoveXResult;

/* object_timerWaitAdvancePhase8 */
typedef struct {
    u32 value;              /* frames left, or the new phase once the wait is over */
    u32 flagLhs, flagRhs;   /* a compare that yields the original's final C and V flags */
} TimerWaitResult;

/* object_updateCountedMovement */
typedef struct {
    u32 column_or_action, row_or_frames, leg_length;   /* values left in the registers */
    u32 nzResult;     /* a value giving the final N and Z flags */
} CountedMovementResult;

/* object_updatePosition */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 magnitude;
    u32 object_address;
} PositionUpdate;

/* object_updateWaitThenDestroy */
typedef struct {
    u32 value;
    u32 timerBefore;
} WaitResult_object_updateWaitThenDestroy;

/* object_wait30ThenGoToPhaseC */
typedef struct {
    u32 framesLeftOrNextPhase;  /* remaining frames, or NEXT_PHASE_object_wait30ThenGoToPhaseC once the wait is over */
    u32 timerBefore;            /* timer value before this frame's tick (for C and V) */
} WaitResult_object_wait30ThenGoToPhaseC;

/* object_wait60FramesThenDispatchEvent */
typedef struct {
    u32 r0;         /* frame count while waiting, the new phase once done */
    u32 nz_value;
    u32 cv_lhs;
    u32 cv_rhs;
} WaitResult_object_wait60FramesThenDispatchEvent;

/* object_waitEntriesIdleThenFade */
typedef struct {
    u32 r0, r1, r3;
    u32 nzValue;   /* value whose N/Z match the flags on return */
    u32 cvAddend;  /* x such that x + x gives the C/V flags on return */
} WaitEntriesResult;

/* object_waitFramesActionEnd */
typedef struct {
    u32 timer_before;   /* timer value that was counted down this frame */
    u32 new_timer;      /* new timer value, or 0 once the action has ended */
} WaitFramesResult;

/* object_waitThenEndAction */
typedef struct {
    u32 framesLeft;        /* wait length, remaining time, or 0 once the action has ended */
    u32 phaseOrIncoming;   /* phase value on the first frame, else the incoming value */
    u32 nzValue;           /* value that the final N/Z flags reflect */
} WaitResult_object_waitThenEndAction;

/* owMapObject_bbsObjectInit_80A5514 */
typedef struct {
    u32 r2;
    u32 r5;
    u32 r10;
    u32 r11;
} sub_80A5514_result;

/* owMapObject_countByChipOrSomething_8142B04 */
typedef struct {
    u32 count;
    u32 saved_first;
    u32 saved_second;
} MapObjectChipCount;

/* owPlayer_offsetS200ace0Coords_809e1fa */
typedef struct {
    u32 z_before;
    u32 z_after;
} PlayerZAdd;

/* ow_applyCutsceneDirOffset */
typedef struct {
    u32 x;    /* r1 */
    u32 y;    /* r2 */
    u32 z;    /* r3 */
    OverworldMapObject *actor; /* r5, unchanged */
} CutsceneDirOffsetResult;

/* ow_checkSecretCode */
typedef struct {
    u32 status;      /* SECRET_STATUS_* */
    u32 value_a;     /* table byte 0 of the matched entry */
    u32 value_b;     /* table byte 2 of the matched entry */
    u32 value_c;     /* table byte 1 of the matched entry */
    u32 event_flag;  /* secret-code event flag that was set */
} SecretCodeResult;

/* ow_copyTiles8x17ToBg */
typedef struct {
    u32 r4;
    u32 r5;
} OwBlockKeptRegs;

/* ow_countEntriesAdjacentToPlayer_8142ADA */
typedef struct {
    u32 count;   /* number of adjacent active entries */
    u32 last_tile_id;      /* last tile id read (the original leaves r1 at that value) */
    u32 r5;      /* unchanged from entry */
    u32 r7;      /* unchanged from entry */
} AdjacentScan;

/* ow_cybercrowRearmRandomCountdown_8143220 */
typedef struct {
    u32 r4;
    u32 r5;
    u32 r7;
} crow_saved_regs;

/* ow_findInteractableNPC_809E01C */
typedef struct {
    u32 status;
    u32 npcTableEnd;
} FindNpcResult;

/* ow_lookupScenarioTileData_809CA84 */
struct TileLookupResult {
    u32 value;   /* r0: byte from tile data + 1, or 0 if no tile data */
    u32 stride;  /* r2: 0x18 if tile data found, else unchanged */
};

/* ow_npcLoadSpriteAndInit_80A8814 */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_finishLoad_result;

/* ow_renderMapNameHudGfx */
struct mapname_hud_regs {
    u32 caller_a, caller_b, caller_c, caller_d;  /* restored to the caller's values */
    u32 passthrough_8, passthrough_9, passthrough_10, passthrough_11, passthrough_12;
};

/* ow_scrollBg2LeftWriteTiles */
typedef struct {
    u32 scrollX;    /* new BG2 scroll position */
    RenderInfo *renderInfo; /* address of the render info block */
} Bg2ScrollResult;

/* ow_spawnMapObject1b */
typedef struct {
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r6;
} SpawnMapObject1bResult;

/* ow_spawnObject1BAtPlayer */
typedef struct {
    u32 r4;
    u32 r6;
} spawn_at_player_result;

/* ow_stepAngleTowardTarget */
typedef struct {
    u32 angle; /* new heading (only the low 16 bits are stored) */
    u32 step;  /* signed change applied to the heading */
} AngleStep;

/* ow_wipeBg2Columns */
typedef struct {
    u32 scroll_x;
    RenderInfo *render_info;
} WipeBg2Result;

/* pet_randomEncounterRewardStep_808CD24 */
typedef struct { u32 r2, r5; Toolkit *r10; } RewardStepResult;

/* pet_updateDefaultNaviSceneStep */
typedef struct {
    u32 flag_a;
    u32 flag_b;
} NaviSceneStepResult;

/* pickBattleSettingsEntry_80AA5F4 */
typedef struct {
    BattleState *entry;   /* result in r0 */
    u32 r4;      /* entry values of r4-r7, restored on return */
    u32 r5;
    u32 r6;
    u32 r7;
} PickResult_pickBattleSettingsEntry_80AA5F4;

/* pickRandomPanelByAlliance_8109708 */
typedef struct {
    u32 preserved_a;
    AIState *preserved_b;
} panel_preserved_regs;

/* playerAI_stepTryAttackChipOnTarget */
typedef struct {
    u32 started;            /* r0: 1 if a chip attack was started, else 0 */
    u32 r1, r3;             /* values left in r1 and r3 */
} AttackStepResult_playerAI_stepTryAttackChipOnTarget;

/* playerAI_tryExecuteAttackChip_800FB54 */
typedef struct {
    u32 chip_id;        /* r0 */
    u32 damage;         /* r1 */
    u32 attack_boost;   /* r2 */
    u32 restored_r4;
    u32 restored_r7;
} AttackChipResult;

/* playerObject_checkDirectionButtons_800FA54 */
typedef struct {
    u32 direction;
    u32 flag_mask_or_held;
    u32 key_mask_or_table;
    u32 object_address;
} DirectionInput;

/* populateLookupEntriesFromStaging */
typedef struct {
    u32 index;
    u32 count;
} LookupCopyResult;

/* possiblyGetBattleEmotion_8015B64 */
typedef struct {
    u32 emotion;
    u32 transformation;
    u32 mood;
    u32 beastOutCounter;
} BattleEmotion;

/* recolorActiveChipIcons_80283C8 */
typedef struct {
    u32 lastAttrStored;
    u32 lastPalette;    /* r2: palette applied to the last slot, 0 if skipped */
} ChipIconPaletteResults;

/* releaseSlotByValue_801DC36 */
typedef struct {
    u32 status;
    u32 last_flag;
    u32 remaining;
} SlotReleaseResult;

/* renderInfo_SnapScrollToCamera_8030316 */
typedef struct {
    u32 mask;
    Camera *camera;
} SnapScrollResult;

/* renderInfo_advanceField14By10 */
typedef struct {
    u32 renderInfo;
    u32 oldField14;
} RenderInfoAdvance;

/* renderTextWindowToBg */
typedef struct {
    u32 r4, r5, r6, r7;
} SavedRegs_renderTextWindowToBg;

/* render_ClearScrollOffsets_8030336 */
typedef struct {
    Camera *camera;
    u32 mask;
} ScrollClearResult;

/* reqBBS_813EDE4 */
struct bbs_entry_regs {
    u32 r0, r1, r2, r3;
};

/* reqBBS_813FEB0 */
typedef struct {
    u32 kept_r4;
    ReqBBSGui *menu;
} RequestBbsDrawResult;

/* reqBBS_81403C0 */
typedef struct { u32 r10; u32 r11; } ReqBBSSelResult;

/* reqBBS_81405C0 */
typedef struct {
    u32 saved_a; ReqBBSGui *saved_b; u32 saved_c, saved_d;
    u32 result_e, result_f;
} reqbbs_regs;

/* reqBBS_8140600 */
struct ReqBBSResult {
    u32 request_number;
    ReqBBSGui *request_arg_a;
    u32 request_arg_b;
};

/* reqBBS_81407D8 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
} BbsRequestResult;

/* reqBBS_8140884 */
typedef struct {
    u32 rank_below_threshold;
    ReqBBSGui *kept_value;
} ReqBBSResult_reqBBS_8140884;

/* reqBBS_addRequest_813F9A0 */
typedef struct {
    u32 newCount;     /* r0: block fill count after the append */
    u32 counterAddr;  /* r1: address of reqBBS_numRequestsSent */
    u32 blockAddr;    /* r2: address of the block's first entry */
    u32 savedR3;      /* r3: entry value, restored by the original's pop */
    u8 *savedR7;      /* r7: entry value, restored by the original's pop */
} RequestAppend;

/* reqBBS_drawRequestBBS */
typedef struct {
    u32 r4;
    u32 r5;
} request_bbs_saved_regs;

/* reqBBS_static_813EC10 */
typedef struct {
    ReqBBSGui *r5;
    u32 r10;
    u32 r11;
} ReqBbsResult;

/* resolveEnemyAiRecord_80AED50 */
typedef struct {
    u16 *record;
    u32 aiOffset;
    u32 versionOffset;
} EnemyAiRecordResult;

/* rfu_NI_stopReceivingData */
typedef struct {
    u32 slot_address;   /* address of the receive slot */
} StopReceivingResult;

/* rfu_REQBN_softReset_and_checkID */
typedef struct {
    u32 status;   /* -1 if interrupts are disabled, else the result of the ID check */
    u32 r2;
    u32 r3;
} RfuResetResult;

/* rfu_REQBN_watchLink */
typedef struct {
    u32 r2;
    u32 r12;
} WatchLinkRegs;

/* rfu_REQ_endConnectParent */
typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_CP_EndREQ_result;

/* rfu_REQ_recvData */
typedef struct {
    u32 a;
    u32 b;
} AddOperands_rfu_REQ_recvData;

/* rfu_STC_setSendData_org */
typedef struct {
    u32 error;  /* r0: 0 on success */
    u32 link_status_or_slot;   /* the link status address, or the send slot once it is known */
    u32 uni_slot_address;    /* UNI slot pointer if one was set up, else unchanged */
} RfuSendResult;

/* rfu_UNI_readySendData */
typedef struct {
    u32 lhs;   /* left operand of the final CMP, for the N/Z/C/V flags */
    u32 rhs;   /* right operand of the final CMP */
} CompareOperands_rfu_UNI_readySendData;

/* rfu_advanceLinkState */
typedef struct {
    u32 lhs;
    u32 rhs;
} LinkStateComparison;

/* rfu_buildConnectedIdBitmap */
typedef struct {
    u32 bitmap;
    u32 r2;
    u32 r12;
} ConnectedIdScan;

/* rfu_changeSendTarget */
typedef struct {
    u32 targets_or_status;   /* the target mask, or the link status that refused the change */
    u32 table_address;      /* value written to r12 when r12Mask is all ones */
    u32 r12Mask;  /* all ones: r12 = r12; zero: r12 keeps what the register already holds */
} SendTargetExit;

/* rfu_checkStateChanged */
typedef struct {
    u32 current_state;  /* byte_2010280: live RFU state */
    u32 saved_state;    /* byte at [dword_2010CC0] + 2: saved copy */
} RfuStatePair;

/* rfu_clearConnState */
typedef struct {
    u32 last_entry_address;
    u32 table_address;
    u32 slot_count;
} ConnStateRegs;

/* rfu_handleDisconnectPacket */
typedef struct {
    u32 r1;
    u32 r2;
} DisconnectRegs;

/* rfu_initializeAPI */
typedef struct {
    u32 status;
    u32 size_or_state_address;   /* the size passed in, or the address of the RFU state pointer */
    u32 required_size;   /* bytes the library needs; 0xFFFF once started */
} RfuInitResult;

/* rfu_isNotConnected */
typedef struct {
    u32 notConnected;
    u32 state;
} RfuConnectionCheck;

/* rfu_maintainLink */
typedef struct {
    u32 lhs;
    u32 rhs;
} LinkComparison;

/* rfu_multiStartProbe */
typedef struct {
    u32 result;     /* returned in r0 */
    u32 lowest_id;  /* left in r12 */
} ProbeResult;

/* rfu_pollSlotDisconnect */
typedef struct {
    u32 r1, r2, r3;
} PollSlotResult;

/* rfu_processLinkClose */
typedef struct {
    u32 r1, r2;       /* values left in r1/r2 */
    u32 cmpA, cmpB;   /* CMP operands reproducing the final carry and overflow flags */
    u32 flagValue;    /* value reproducing the final negative and zero flags */
} LinkCloseResult;

/* rfu_requestSendData */
typedef struct {
    u32 r1_out;
    u32 r2_out;
    u32 flag_value;
} SendRequestOutcome;

/* rfu_setLinkCommand */
typedef struct {
    u32 r0;
    u32 previous_command;
} SetLinkCommandResult;

/* rfu_syncWirelessState */
typedef struct {
    u32 result;                 /* r0: 1 if a status packet was built or a send was started */
    u32 r2;
    u32 r3;                     /* popped from the stack: the caller's r8 */
    u32 r4, r5, r6, r7, r8;     /* popped back from the stack: the caller's values */
} WirelessSyncResult;

/* rfu_uniProcessRecvChunk */
struct RecvChunkResult {
    u32 r0;       /* 0 or 1 */
    u32 r3_mask;  /* 0xFFFFFFFF: adapter sets r3 = &unk_20103A0; 0: r3 left as the callee left it */
};

/* rfu_updateConnState */
typedef struct {
    u32 return_address;  /* r0: the saved LR the original pops and returns through */
    u32 r1;
    u32 r2;
    u32 r4;              /* restored by the original's pops: the values passed in */
    u32 r5;
    u32 nz_value;        /* N and Z come from this value (the last flag-setting result) */
    bool carry;
    bool overflow;
} conn_update_result;

/* rfu_waitREQComplete */
typedef struct {
    u32 status;        /* r0: request status halfword, zero-extended */
    u32 return_addr;   /* r1: caller's return address (entry lr) */
} RfuWaitResult;

/* riskyHoneyAttack_update_80EDDE0 */
typedef struct {
    u32 a, b;
} RiskyHoneyCarryOverflow;

/* riskyHoneyObject_update_0x0_sub_80D3342 */
typedef struct {
    u32 column;
    u32 row;
} HoneyTarget;

/* rng_pickRandomRecordSetA_8131CAC */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_8131EB0_result;

/* saveMenu_8132EF4 */
typedef struct {
    u32 r4;
    SubMenu *r5;
    u32 r6;
    u32 r7;
} PreservedRegs_saveMenu_8132EF4;

/* scenarioEffect_isEntryRegistered_81421E8 */
typedef struct {
    u32 found;
    u32 last;
} SlotSearch;

/* screenFade_StopAndFreePalettes_8006330 */
typedef struct {
    u32 r2;   /* r2 left by the second Terminate call */
    u32 r5;   /* the caller's r5, which the original restores from the stack */
} FadePaletteStopResult;

/* setRelatedObject1FromR5 */
typedef struct {
    BattleObject *object; /* spawned object, or 0 if none could be spawned */
    u32 r1;     /* the copied alliance/flip halfword, or what the spawner left in r1 */
} RelatedObjectSpawn;

/* shopBuyMenu_updateFrame_8047134 */
typedef struct {
    u32 r1;             /* value left in r1 */
    u32 cmp_a, cmp_b;   /* a comparison that gives the final C and V flags */
} ShopFrameEnd;

/* shop_addItemStockEntry */
typedef struct {
    u32 r1, remaining_bytes, stock_address;
    u32 cmpA, cmpB;
} StockAddResult;

/* shop_checkUniqueItemLocked_8048C24 */
typedef struct { u32 available; u32 entry_address; u32 active_flag; } ShopCheckResult;

/* snakearmAI_attack0xa_0x0_81144E8 */
typedef struct {
    u32 r1;      /* value left in r1 on return */
    u32 object;  /* battle object, returned in r5 */
} SnakearmAttackResult;

/* snakearmAI_attack0xa_0x8_8114612 */
typedef struct {
    u32 r1;
    u32 object_address;
} snakearm_attack_result;

/* snakearmAI_getPanelXYBasedOnEnemyActorPanelX_8114D8E */
typedef struct {
    u32 x;
    u32 y;
} SnakeArmPanel;

/* snakearmAI_panelTest_8114BB4 */
typedef struct { u32 pickedX, pickedY; } call_panelFlagCheck_8015D80_result_snakearmAI_panelTest_8114BB4;

/* snakearmRelated_action0x8_80DEC3C */
typedef struct {
    u32 r0, r1;
    u32 nz_value;       /* value that determines N and Z */
    u32 cmp_a, cmp_b;   /* a comparison that yields the final C and V */
} SnakearmAction8Result;

/* someChipHandValidationHappensHere_800B090 */
typedef struct { u32 r0, r1, r2; } CallerRegs_someChipHandValidationHappensHere_800B090;

/* somethingWriteChipParams_80126E4 */
typedef struct {
    u32 chipByteB;     /* chip data byte 0x0B: the function's return value */
    u32 initFlagKey;   /* chip data byte 0x06: left in r2 when no record is counted */
    u32 damageBase;    /* the two addends of the damage word, which decide C and V */
    u32 damageBonus;
} ChipParamsResult;

/* sound_814F104 */
typedef struct {
    u32 r1, r2, r7, r8;   /* r8 is also returned in r3 (the original pops it back) */
    u32 flag_a, flag_b;   /* flags are CMP(flag_a, flag_b) */
} SoundSetupResult;

/* sound_setM4AControl_814EE2C */
typedef struct {
    u32 state_or_control_value, passed_or_control_address;
    u32 flag_cmp_a, flag_cmp_b;   /* SET_FLAGS_CMP operands: set C and V (N and Z too) */
    u32 flag_nz;                  /* SET_FLAGS_NZ value: then set N and Z, keeping C and V */
} M4AControlResult;

/* spawnBattleIllusion */
typedef struct { u32 r4, r6, r7; } SpawnBattleIllusionResult;

/* spawnBattleObject_Type98_80D85F0 */
typedef struct {
    u32 object;     /* spawned object pointer in r0, or 0 if the spawn failed */
    u32 saved_r5;   /* caller's r5, restored unchanged */
} battle_spawn_result;

/* spawnChargeShotChargeObject_80E0F02 */
typedef struct {
    u32 r4;
    BattleObject *r5;
    AIAttackVars *r7;
} ChargeObjectRegs;

/* spawnDblHeroObject_80BD20A */
typedef struct {
    BattleObject *object;   /* spawned object, or 0 if the spawn failed */
    u32 panel_y_or_header_flags;
    u32 r3;
} DblHeroSpawn;

/* spawnDivemanWaveObject_80CB1E2 */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} DivemanSpawnRegs;

/* spawnGuardianObject */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flag_addend;    /* x + x reproduces the final C and V */
    u32 flag_result;    /* value reproducing the final N and Z */
} GuardianSpawn;

/* spawnObjectWithPanelElement */
struct PanelElementSpawnRegs {
    u32 r1;
    u32 r3;
    u32 r5;
};

/* spawnThunderObjectMaybe_80c954c */
typedef struct {
    u32 panelX;
    u32 panelY;
    u32 element_or_facing;      /* element, or the parent's alliance/flip if the spawn succeeded */
    u32 parent;
} ThunderSpawnResult;

/* spawnType5ELinkedToObject */
typedef struct {
    u32 r1;     /* 0x10 if spawned, else the requested panel X */
    u32 r3;     /* owner's alliance/flip if spawned, else the requested element */
    u32 owner;  /* the caller's object, handed back in r5 */
} LinkedSpawnResult_spawnType5ELinkedToObject;

/* spawn_battleObjectAttached */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} SpawnAttachedResult;

/* spawn_flippedIllusion */
typedef struct {
    u32 r2, r4, r5, r6, r7;
} FlippedIllusionRegs;

/* spawn_spawnObjectSwarm */
typedef struct {
    s32 last_index;
    s32 swarm_size;
} SwarmSpawnResult;

/* spawn_t1_0x47_probablyGeneric_80C468C */
typedef struct {
    BattleObject *object;     /* the new object, or 0 if none could be spawned */
    u32 flagsOrListHead;
    u32 flagBitOrFirstVar;         /* the flag bit, or the first extra var if nothing spawned */
    u32 extra_var1; /* second extra var, handed back unchanged */
    BattleObject *parent;     /* spawning object, handed back unchanged */
} ChildSpawn;

/* spawn_t3_0x12_80C6ADA */
typedef struct {
    u32 out_first;
    u32 out_second;
    u32 out_third;
    u32 out_init_arg;
} SpawnT3Result;

/* sprite_applyStateSpriteTransform */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 r4; S2008450 *r5; u32 r6, r7;   /* restored by the original's pop, so they match the entry values */
    u32 state;            /* N and Z come from this value */
    u32 cmpA, cmpB;       /* CMP operands whose carry and overflow give the final C and V */
} SpriteTransformResult;

/* sprite_clearMosaic */
typedef struct {
    u32 mosaic_bit;         /* always the mosaic bit value */
    u32 flags;              /* sprite flags after the mosaic bit is cleared */
    u32 sprite_address;     /* address of the sprite sub-object */
} ClearMosaicResult;

/* sprite_disableObjWindowMode */
typedef struct {
    u32 sprite;
    u32 flags;
} SpriteFlagsResult;

/* sprite_drawValuePairAndQueueOam */
typedef struct {
    u32 attr2;
    u32 layer;
    u32 order;
    u32 object_address;
    bool carry;
    bool overflow;
} call_sprite_queueOamEntryAt_result;

/* sprite_emitColumnEntry_80472E8 */
typedef struct {
    u16 entry;
    u32 next_column;
    u32 zero;
} ColumnStep;

/* sprite_getShadowOffsetForFrame_80030BA */
struct ShadowOffset { s32 x; s32 y; };

/* sprite_initFromObject */
typedef struct {
    u32 r0;
    u32 r5;
    u32 r6;
    u32 r10;
    u32 r11;
} SpriteInitResult_sprite_initFromObject;

/* sprite_queueBattleOamEntry */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flag_a, flag_b;   /* SUBS operands that reproduce this path's flags */
} BattleOamResult;

/* sprite_runFrameAlternatingLists */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands_sprite_runFrameAlternatingLists;

/* sprite_setEntityAnimation */
typedef struct {
    u32 flag_a;
    u32 flag_b;
} SetEntityAnimResult;

/* sprite_setField0x3Bit5 */
typedef struct {
    u32 flags;
    u32 mask;    /* r1: the bit mask used (0x20) */
    ObjectSprite *sprite;  /* r3: address of the sprite structure */
} SpriteFlagsResult_sprite_setField0x3Bit5;

/* sprite_setObjWindowMode */
typedef struct {
    u32 return_value;
    u32 sprite_flags;
    u32 sprite_addr;
} ObjWindowModeResult;

/* sprite_setPositionForIdRange3_8119854 */
typedef struct {
    u32 counter;         /* loop counter after the last iteration */
    u32 end;             /* exclusive end id */
    u32 preservedValue;  /* the caller's value, returned unchanged */
} IdRangeLoopEnd;

/* sprite_setShaderFromDirectionAngle */
typedef struct {
    u32 color;
    u32 level;
} DirectionAngleShader;

/* sprite_setupBeastOutFalzar */
typedef struct {
    u32 r2, r4, r5, r6;
} BeastOutFalzarResult;

/* sprite_startAnimNoShadow_811B314 */
typedef struct {
    u32 r2;
    u32 r4;
    u32 r5;
} SpriteSetupRegs_sprite_startAnimNoShadow_811B314;

/* sprite_testFrameParamsMaskC0_81190F8 */
typedef struct {
    u32 flag;
    u32 preserved_arg;
} frame_mask_result;

/* sprite_updateAnimPassthrough_811C22C */
typedef struct {
    u32 third;
    u32 fourth;
    u32 sixth;
} SpriteUpdatePassResult;

/* sprite_updateWrapper_8118F14 */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sub_8118F14;

/* stampRecordCounts */
typedef struct {
    u32 occupied;    /* number of records with a nonzero ID */
    u32 r2_left;     /* what the original leaves in r2 */
} RecordTally;

/* startMapTransition */
typedef struct {
    u32 fade_params, slot_offset, r5;
} MapTransitionRegs;

/* style_getChipOverrideCode_8120B54 */
typedef struct { u32 r0; u32 r3; } style_result_t;

/* sprite_popLastEntryIfBit31_8002ADE */
typedef struct {
    u32 entry_value;   /* the entry read from the queue, or the value passed in */
    u32 count_or_bank;   /* entries in the queue, or the entry's bank */
    u32 record_address;   /* values the original leaves in these registers */
} SpriteQueuePopResult;

/* sub_8007F14 */
typedef struct {
    u32 r0, r1, r2, r3, r5;
    u32 nzValue;
} FadeCheckResult;

/* sub_80086F8 */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
} TimerStepResult;

/* sub_8008F10 */
typedef struct {
    u32 r0;
    u32 cmp_a;   /* SET_FLAGS_CMP(cmp_a, cmp_b) reproduces the original's flags */
    u32 cmp_b;
} TimerStepResult_sub_8008F10;

/* sub_800A29A */
typedef struct {
    u32 bit;
    bool table_read;
} EntryBitResult;

/* sub_800F50C */
typedef struct {
    u32 r1;          /* value left in r1 */
    u32 flags_value; /* SET_FLAGS_NZ(flags_value) reproduces the original's N and Z */
} panel_check_result;

/* sub_80140EE */
typedef struct {
    BattleObject *r5; u32 r7, r8, r9, r11, r12;
} BattleObjectRegs;

/* sub_8017D64 */
typedef struct {
    u32 r0;
    u32 flags_value;   /* N/Z as an ALU result: 0 sets Z, bit 31 sets N */
} step_result;

/* sub_8017E0A */
typedef struct {
    u32 lhs;
    u32 rhs;
} PhaseCountdownResult_sub_8017E0A;

/* sub_8017F38 */
typedef struct {
    u32 r0, r1;
    u32 nzValue;      /* gives the final N/Z flags */
    u32 addA, addB;   /* addA + addB gives the final C/V flags */
} SlideStepResult_sub_8017F38;

/* sub_801EAEC */
typedef struct {
    s32 first;
    s32 second;
    s32 limit;
} CappedValues;

/* sub_801FFD6 */
typedef struct {
    u32 value;
    S203CBE0 *source;
    u32 slot;
    u32 flagValue;
    u32 compareLeft;
    u32 compareRight;
} BattleLinkUpdateResult;

/* sub_8028968 */
typedef struct {
    u32 x;
    u32 y;
    u32 corners; /* address of the cursor's corner records */
} Sub8028968Result;

/* sub_802A0C8 */
typedef struct {
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r6;
} EmotionStoreRegs;

/* sub_802D4F0 */
typedef struct {
    u32 used_chip;      /* r0: 1 if a chip attack was set up, 0 otherwise */
    u32 r1;
    u32 cmp_a, cmp_b;   /* a comparison that leaves the original's C and V flags */
} AiChipChoice;

/* sub_803A5DC */
typedef struct {
    u32 connection_ready;                 /* result: 1 if the test flag is set, else 0 */
    u32 r4, r5, r6, r7;     /* caller's values, returned unchanged */
} connection_check_result_t;

/* sub_803B9C0 */
typedef struct {
    u32 r5;
    u32 r6;
} SavedRegs_sub_803B9C0;

/* sub_803BFA0 */
typedef struct {
    u32 after;
    u32 before;
} EntryChange;

/* sub_803E018 */
typedef struct {
    u32 mode;
    u32 r1;
} SlotModeResult;

/* sub_803E198 */
typedef struct {
    u16 *source;
    u32 last_halfword;
} BlockCopy;

/* sub_803E428 */
typedef struct {
    u32 status;              /* LINK_CHECK_* */
    u32 r1, r2, r3;          /* leftover values the original returns */
} LinkCheckResult_sub_803E428;

/* sub_803F3D8 */
typedef struct {
    u32 state;  /* returned in r0 */
    u32 sequence_matches;     /* 1 if the oldest record's sequence matches the previous slot */
    u32 check_offset;     /* REC_CHECK_OFS once the record check has run */
} RingCheck;

/* sub_803F664 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
} StatusHalfwords;

/* sub_803F9E4 */
struct SaveVerifyResult {
    u32 result;
    u32 r1, r2, r3, r7;
    u32 r8, r9, r11, r12;
};

/* sub_8046696 */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
} sprite_scale_clear_result;

/* sub_804C348 */
typedef struct {
    u32 r0, r1, tile_offset, tile_address;   /* chatbox_redrawTextWindow results */
    u32 r4, r5, r6, r7;   /* caller's values, restored */
} FlashScreenRegs;

/* sub_80871F4 */
typedef struct {
    u32 srcOffset;   /* r1: source offset after the word copy */
    u32 dstOffset;   /* r2: destination offset after the word copy */
    u32 base;        /* r3: cutscene state base pointer */
    u32 wordCount;   /* r4: words copied */
} CutsceneCopyResult;

/* sub_809A284 */
typedef struct {
    u32 value;      /* r1: table value on a match, otherwise the key itself */
    u32 entry;      /* r2: address of the matching entry, or one past the table */
    u32 offset;     /* r4: byte offset of the matching entry, or 0x30 */
    u32 game_state; /* r3: the toolkit's game-state pointer (unchanged) */
} PetEffectLookup;

/* sub_809CA40 */
typedef struct {
    u32 found;
    u32 stride;
} MapEntryCheck;

/* sub_80A5448 */
typedef struct {
    u32 r2, r4, r5, r6;
} SpriteSetupResult;

/* sub_80A5D80 */
typedef struct {
    u32 changed;
    ObjectHeader *obj;
    u32 r11;
} AngleSyncResult;

/* sub_80A7FD4 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_a;   /* final NZCV are those of flag_a + flag_b */
    u32 flag_b;
} RepeatResult;

/* sub_80A9858 */
typedef struct {
    u32 r0;
    u32 flagLhs;
    u32 flagRhs;
} EmitterResult;

/* sub_80AAB04 */
typedef struct {
    u32 value;
    u32 add_operand;
} TaggedPick;

/* sub_80BEDCC */
typedef struct {
    u32 remaining;
    u32 timer_before;
} PhaseTimerResult_sub_80BEDCC;

/* battle_objectCheckRelatedDefeatThenRefresh_80C1094 */
typedef struct {
    u32 render_state;   /* the render check's action, actor type or flags */
    u32 nz_value;
} RelatedSpawnResult;

/* sub_80C18B0 */
struct target_result {
    u32 x, y;                /* aimed panel in r0/r1 (x = 0 when nothing was found) */
    u32 r2, r3;
    u32 add_left, add_right; /* operands of the last addition, for C and V */
};

/* sub_80C34B8 */
typedef struct {
    u32 object; /* spawned BattleObject, or 0 if the spawn failed */
    u32 list_head_or_object_flag;
    u32 slot_mask_or_header_flags;
    u32 flags;  /* value N/Z reflect on return (0 if the spawn failed) */
} SpawnLinkedResult_sub_80C34B8;

/* sub_80C3946 */
typedef struct {
    u32 object;   /* spawned object, or 0 if the spawn failed */
    u32 r1;
    u32 r2;
    u32 parent;
    u32 flagsValue; /* value the final N/Z flags come from (C and V are clear) */
} Spawn80C3946Result;

/* sub_80C51CC */
typedef struct {
    u32 r0;
    u32 variant;    /* r7: the caller's value, or the table entry if initialisation failed */
    u32 flagValue;  /* value whose N/Z flags match the original's on exit */
} AttackInitResult_sub_80C51CC;

/* sub_80C62F8 */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
    u32 zn_value;
} ObjTickResult;

/* sub_80C673A */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6; CollisionData *r7;
} PanelRegionRegs_sub_80C673A;

/* sub_80C8DE0 */
typedef struct {
    u32 panel_x_or_child_flag, panel_y_or_flags, element_or_flip; /* values left in r1-r3 */
    u32 parent;     /* the spawner, restored to r5 */
} SpawnType3ChildResult;

/* sub_80C9A58 */
typedef struct {
    u32 col;   /* r0 */
    u32 row;   /* r1 */
    u32 dcol;  /* r2 */
    u32 drow;  /* r3 */
} PanelMoveResult;

/* sub_80CF8B0 */
typedef struct {
    u32 r0;       /* new state, or what presenting the collision data left in r0 */
    u32 r2;       /* last value left in r2 */
    u32 nzValue;  /* a value whose N/Z flags match the original's final ones */
} CollisionUpdateResult_sub_80CF8B0;

/* battle_object_tickTimerToggleFlag2ThenDestroy_80D0044 */
typedef struct {
    u32 result;        /* new state (destroy) or new header flags */
    u32 aux;           /* timer bit mask, or the input passed through unchanged */
    u32 nz_result;     /* value the last N/Z-setting instruction produced */
    u32 timer_before;  /* timer before the decrement; C and V come from timer - 1 */
} TimerTickResult_sub_80D0044;

/* sub_80D16D6 */
typedef struct {
    u32 r1;
    u32 r3;
} SpawnAttackResult_sub_80D16D6;

/* sub_80D1BF4 */
typedef struct {
    u32 relatedObject; /* r1: the object the spawn is linked to */
    u32 param;         /* r2: the spawn's Param1 */
    u32 next_spawn_z;            /* parent's PanelXY, or the spawner's r3 if no slot was free */
    u32 parent;        /* r5: the spawning object */
} SpawnChildResult_sub_80D1BF4;

/* sub_80D2CBE */
typedef struct {
    u32 r0; /* panel X of the match, or 0xFF if no panel matched */
    u32 r1; /* panel Y of the match */
} PanelScanResult_sub_80D2CBE;

/* sub_80D398E */
typedef struct {
    u32 owner_alliance;   /* parent's alliance if spawned, else panelX unchanged */
    u32 panelY;
    u32 element;
} Spawn76Result;

/* sub_80DAABC */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 addendA, addendB;
} ProjectileUpdateResult;

/* sub_80DB666 */
typedef struct {
    u32 allianceOrListHead;      /* parent's alliance/flip halfword, or the spawner's r1 if nothing spawned */
    u32 element; /* the requested element, handed back in r3 */
    u32 parent;  /* the calling object, restored to r5 */
} SpawnChildResult_sub_80DB666;

/* sub_80DBC48 */
typedef struct {
    u32 r0;
    u32 cmpA;
    u32 cmpB;
    u32 nzValue;
} ObjectStepResult;

/* sub_80DC1A2 */
typedef struct {
    u32 r0;          /* frames left on the timer, or CUR_STATE_DESTROY once it runs out */
    u32 timerBefore;
} CollisionSweepResult;

/* sub_80DCA38 */
typedef struct {
    u32 x, y, facing, row_step;
} FacingPanelResult;

/* sub_80DDA08 */
struct timed_attack_result {
    u32 r0, r1;
    u32 cmpA, cmpB;
    u32 nzValue;
};

/* sub_80DDDCC */
typedef struct {
    u32 x_or_flip;   /* the panel X, or the direction flip once spawned */
    u32 element;
} PanelSpawnRegs_sub_80DDDCC;

/* sub_80DE112 */
typedef struct {
    u32 r1;
    u32 r2;
} spawn_child_regs;

/* sub_80DE1F4 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nz_value;    /* value the N and Z flags reflect */
    u32 cv_operand;  /* one of the CV_ values, giving the C and V flags */
} DelayTickResult;

/* sub_80DE544 */
typedef struct {
    u32 r0, r1, r4;
    u32 nz_value;          /* value whose N/Z the original leaves */
    u32 add_lhs, add_rhs;  /* an addition that produces the original's C and V */
} VerticalMoveResult;

/* sub_80E146C */
typedef struct { u32 r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DACC_result_sub_80E146C;

/* sub_80E2FE8 */
typedef struct {
    u32 count;    /* tiles found */
    u32 leftover; /* value the tile search leaves behind */
    u32 caller;   /* address of the calling object */
} PatternSpawnResult;

/* sub_80E37D2 */
typedef struct {
    u32 object;  /* r0: new object, or 0 */
    u32 element; /* r3: restored original r2 */
    BattleObject *related; /* r5: restored original r5 */
    u32 r6;      /* r6: left by the spawn call */
} SpawnRelatedResult_sub_80E37D2;

/* sub_80E4220 */
typedef struct {
    u32 r4;
    u32 r6;
} TimerStep;

/* sub_80E4C78 */
typedef struct {
    u32 r0;
    u32 r1;
} FindTargetResult;

/* sub_80E56D0 */
typedef struct {
    u32 r0;
    u32 r3;
    BattleObject *r5;
} SpawnPanelResult_sub_80E56D0;

/* sub_80E8396 */
typedef struct {
    u32 r2;             /* element on failure, else what the field registration left */
    u32 owner;          /* r5, restored after the spawn */
    u32 flagLhs;        /* flagLhs + flagRhs reproduces the final C and V flags */
    u32 flagRhs;
} SpawnResult80E8396;

/* sub_80E85A8 */
typedef struct {
    u32 status;
    u32 second_slot;
    u32 third_slot;
} ColumnUpdateResult;

/* sub_80E8894 */
typedef struct {
    u32 stateWord;   /* the state value written, or the caller's value if there is no object */
    u32 flagValue;   /* value the N/Z flags reflect */
} DestroyObjectResult_sub_80E8894;

/* sub_80E90FE */
typedef struct {
    BattleObject *object;
    BattleObject *owner;
} PanelSpawnResult_sub_80E90FE;

/* sub_80E996E */

/* sub_80E9A1C */
typedef struct {
    BattleObject *object;  /* the spawned object, or 0 if the spawn failed */
    u32 r1;      /* parent's alliance/flip if spawned, else the entry r0 */
    u32 r2;      /* the entry r1 */
    u32 r3;      /* the entry r2 */
    u32 parent;  /* the entry r5, restored */
} SpawnChildResult_sub_80E9A1C;

/* sub_80EA3A4 */
typedef struct {
    u32  cmp_a;
    u32  cmp_b;
} EffectTickResult;

/* sub_80EE996 */
typedef struct {
    u32 timer_or_next_step; /* new timer value, or HIT_ELEMENT_DEFAULT_sub_80EE996 when it ran out */
        u32 last_value;         /* what the launch left, or the flag mask when there was none */
    u32 spawn_kind;         /* the spawned object's kind argument, 0 when nothing was spawned */
    u32 spawn_damage;       /* its damage */
    u32 cmp_a;              /* CMP cmp_a, cmp_b reproduces the N/Z/C/V the original leaves */
    u32 cmp_b;
} AttackTickResult_sub_80EE996;

/* sub_80EEDDE */
typedef struct {
    u32 timer_or_end;        /* remaining step timer, or TIMER_EXPIRED_RESULT */
    u32 spawn_result_a;      /* spawn kind, unless the spawn ran */
    u32 spawn_result_b;
    u32 spawn_result_c;
    u32 spawn_damage_out;
    u32 flag_a, flag_b;
} AttackTickResult_sub_80EEDDE;

/* sub_80EF14A */
typedef struct {
    u32 r1_out;
    u32 r3_out;
    u32 r5_out;
} AttackStepRegs_sub_80EF14A;

/* sub_80F1B78 */
typedef struct {
    u32 r2;
    BattleObject *r5;
} SpawnCollisionRegionOut;

/* sub_80F1BC4 */
typedef struct {
    u32 result;   /* r0 */
    u32 flagLhs;  /* CMP operands that set C and V (and N/Z, which the adapter overrides) */
    u32 flagRhs;
} AttackStep_sub_80F1BC4;

/* sub_80F2C90 */
typedef struct {
    u32 low_half;        /* disabler & 0xFFFF, left in r0 by the original */
    u32 high_half;       /* disabler >> 16, left in r1 by the original */
    CollisionData *collision_data;  /* collision data pointer, left in r2 by the original */
} DisablerResult;

/* sub_80F49F8 */
typedef struct {
    u32 first_tier_byte;
    u32 second_tier_byte;
} two_table_results;

/* sub_80F5704 */
typedef struct {
    u32 arrived;
    u32 panel_coordinate;
    u32 steering_value;
    u32 cmp_a;
    u32 cmp_b;
} AttackStep;

/* sub_80F9B4C */
typedef struct {
    u32 x;
    u32 y;
    u32 index;
    u32 entry;
} BattlePositionResult;

/* sub_80FB81E */
typedef struct {
    u32 r3;
    u32 r5;
} spawn_collision_result;

/* sub_80FBBCA */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flagLhs;
    u32 flagRhs;
} AiStepResult_sub_80FBBCA;

/* sub_81004A4 */
typedef struct {
    u32 first;
    u32 second;
} EntryPair;

/* sub_810222C */
typedef struct {
    u32 found;   /* r0: 1 if a pair matched, else 0 */
    u32 r1;      /* r1 as the original leaves it */
    u32 r2;      /* r2 as the original leaves it */
} FrontMatchResult;

/* sub_8102428 */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} BattlesweepStepResult;

/* sub_8102A1C */
typedef struct {
    u32 timer_or_hit_element;          /* final r0: the step timer, or HIT_ELEMENT_CLEARED_sub_8102A1C */
    u32 last_step;          /* final r1: AiAttackParam + 5 */
    u32 timer;       /* incremented step timer, unmasked: left side of the final compare */
    u32 limit;       /* AiAttackParam + 5: right side of the final compare */
    u32 flagsValue;  /* value the last N/Z-setting instruction left behind */
} AttackStepResult_sub_8102A1C;

/* sub_8102A6E */
typedef struct {
    u32 step_value;        /* value left in r0 */
    u32 threshold;        /* threshold left in r1 */
    u32 shake_value;        /* value left in r2 by the camera shake or the sound call */
    u32 cmpLeft;   /* left operand of the final CMP (sets N, Z, C, V) */
    u32 nzValue;   /* value the final N/Z flags come from (see adapter) */
} PanelAttackTickResult;

/* sub_81066EA */
typedef struct { u32 r1, r3; BattleObject *r5; AIAttackVars *r7; } call_battleObject_spawnAtPanelLinked_80DD03A_result;

/* sub_8106B20 */
typedef struct {
    u32 first_tier;
    u32 second_tier;
} BytePair_sub_8106B20;

/* sub_810A0EE */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_a;   /* NZCV come from ADDS(flag_a, flag_b) */
    u32 flag_b;
} AttackTimerResult_sub_810A0EE;

/* sub_810A3DC */
typedef struct {
    u32 last_value; /* what the spawn or the animation test leaves */
    u32 actor;   /* r5: battle object, possibly reloaded from a callee */
} AttackStepResult_sub_810A3DC;

/* sub_810AC9A */
typedef struct {
    u32 r0;
    u32 r1;
} CounterStepResult;

/* sub_810CEAE */
typedef struct {
    u32 target_column;   /* column of the panel to attack, 0 when it is refused */
    u32 row_or_reject_flag;   /* its row, or the object flag that refuses it */
    u32 r3, object_address, r6, attack_vars_address;
} PanelCheckResult_sub_810CEAE;

/* sub_810DC4C */
typedef struct {
    u32 target_clear_value; /* as the attack start hands it back (ClearPwrAtkResult) */
    u32 timer_or_cycles;    /* the cycles set for the attack */
} AttackSetupResult;

/* sub_810DF2E */
typedef struct {
    u32 pattern;     /* r2: pattern row chosen by battle object bytes 0x78/0x79 */
    u32 cell_count;  /* r3: loop counter after the sweep */
    u32 battle_obj;  /* r5: battle object as updated by the last call */
    u32 ai_vars;     /* r7: AI attack vars as updated by the last call */
    u32 entry_r4;    /* r4 on entry, restored by the adapter */
    u32 entry_r6;    /* r6 on entry, restored by the adapter */
} AttackSweepResult;

/* sub_810FF9C */
typedef struct {
    u32 r0;
    u32 r4; BattleObject *r5; u32 r6, r7;   /* preserved registers, returned as passed in */
    u32 nz_value;         /* for SET_FLAGS_NZ: gives the original's N and Z */
} PanelPickResult_sub_810FF9C;

/* sub_8113BAC */
typedef struct {
    u32 r1, r2, r3;
} AdvancingAttackerResult;

/* sub_811A768 */
typedef struct {
    u32 result;   /* r0: 1 if still on screen, else 0 */
    u32 saved_r4; /* r4 as on entry (restored by the original's pop) */
    u32 saved_r5; /* r5 as on entry (restored by the original's pop) */
} offscreen_result;

/* sub_811A940 */
typedef struct {
    u32 cmpLhs;
    u32 cmpRhs;
    u32 nzValue;
} ExitFlags;

/* sub_811D66C */
typedef struct {
    u32 r0;
    u32 r1;
} ScaleStoreResult;

/* sub_811D6F4 */
typedef struct {
    bool early_exit;  /* true: the kind is disabled, so nothing was set up */
    u32 nz_result;    /* value whose N and Z flags match the original's final flags */
} GuiSpriteSetup;

/* sub_8120A38 */
typedef struct {
    u32 cat0_count, cat1_count, cat2_count, cat5_count;
} PackRebuildResult;

/* sub_81264F4 */
typedef struct {
    u32 entry_index;
    u32 element_buffer;
    u32 extra_arg;
} queue_fixed_oam_result;

/* sub_812B218 */
typedef struct {
    u32 entry_flags;
    u32 initialized;
} SlotInitResult;

/* sub_812B758 */
typedef struct {
    u8 low_byte;
    u32 upper_bits;
} PackedValueParts;

/* link_checkRecordIdsUpdateChipPack_812CA84 */
typedef struct {
    u32 value, field, expected, matchMask;
    u32 compareLeft, compareRight;
    u32 flagValue;
} ChipPackLinkResult;

/* sub_812CB74 */
typedef struct {
    u32 value;
    u32 actual;
    u32 expected;
    u32 progress;
    u32 compareLeft;
    u32 compareRight;
    u32 flagValue;
} LinkUpdateResult_sub_812CB74;

/* sub_812D934 */
typedef struct {
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r7;
} ExpandStringResult;

/* sub_812F014 */
typedef struct { u32 a; u32 b; } CmpOperands_sub_812F014;

/* submenu_linkFadeStep_812F2D0 */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flagLhs, flagRhs;
} Sub812F2D0Result;

/* sub_812F390 */
typedef struct {
    u32 value;
    u32 detail;
    u32 expected;
    u32 progress;
    u32 compareLeft;
    u32 compareRight;
    u32 testValue;
} LinkUpdateResult_sub_812F390;

/* sub_812F494 */
typedef struct {
    u32 r0, r1, r2, r3;   /* result registers */
    u32 cvA, cvB;         /* CMP operands that give C and V */
    u32 nzValue;          /* value whose sign and zero give N and Z */
} LinkExit;

/* sub_812FFA0 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmpLhs;
    u32 cmpRhs;
} SpriteSyncResult;

/* sub_8131458 */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 r4, r5, r6, r7;
    bool z, n, c, v;          /* flags left by the sprite routine */
} sprite_queue_result;

/* sub_81327A0 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nz_value;
} FadeMarkResult;

/* sub_81327B0 */
typedef struct {
    u32 cmp_lhs;
    u32 cmp_rhs;
} Sub81327B0Result;

/* sub_813281C */
typedef struct {
    u32 r4, r5, r6, r7;
} AnimSetupRegs;

/* sub_813633C */
typedef struct {
    u32 first;   /* returned in r0 */
    u32 second;  /* returned in r1 */
} GridBounds;

/* sub_8144EF8 */
typedef struct {
    u32 status;
    u32 r2;
} ConnStepResult_sub_8144EF8;

/* sub_8146888 */
typedef struct {
    u32 r0;
    u32 r2;
    u32 cmp;
} Sub8146888Result;

/* sub_8146C20 */
typedef struct {
    u32 lhs;
    u32 rhs;
} CmpOperands_sub_8146C20;

/* sub_814713C */
typedef struct {
    u32 r1, r3, r4, r6, r8, r9;
} rfu_scan_regs;

/* sub_8147DE0 */
typedef struct {
    u32 sequence_or_slot_table;   /* the sequence number, or the connection slot table once the slot is looked up */
    u32 slot_id;   /* the slot the step works on */
} LinkStepLeftovers;

/* sub_8148FC0 */
typedef struct {
    u32 return_address;  /* saved LR; the original pops it into r0 and returns through it */
    u32 r1;              /* r1 as the original leaves it on this path */
    u32 cmp_a, cmp_b;    /* CMP operands that reproduce the final N, Z, C, V */
} ConnStepResult;

/* submenu_compareCursorBytes_811A24C */
typedef struct {
    u32 paletteStep;
    u32 frameCounter;
} CursorCompare;

/* submenu_drawScreenElement */
typedef struct {
    u32 r4, r5, r6, r7;
} saved_regs;

/* submenu_getScrollStep */
typedef struct {
    u32 step;       /* returned in r0 */
    u32 abs_delta;  /* returned in r2 */
} ScrollStepResult_submenu_getScrollStep;

/* submenu_isStateChanged_81198B0 */
typedef struct {
    u32 palette_step;
    u32 frame_counter;
} SubmenuCheckResult;

/* submenu_loadSelectedEntryGfx */
typedef struct {
    u32 r1, r2, r3, r10;
} SelectedEntryGfxRegs;

/* submenu_moveGridCursor */
typedef struct {
    u32 result;        /* r0: 0xFF if the cursor or scroll moved, else 0 */
    u32 visible_last;  /* r9: (arg1 & ~0x80) - 1 */
    u32 wrap_flag;     /* r12: the entry r2, unchanged */
    SubMenu *base;          /* r5: the entry r5 (the original's pop restores it) */
} GridCursorMove;

/* submenu_moveListCursor */
typedef struct {
    SubMenu *base;          /* menu object base (the sound call may change it) */
    u32 cursor_sound;  /* 0xFF if the cursor sound played, else 0 */
    u32 index;         /* selected list index */
    u32 wrap_flag;     /* nonzero allows wrapping */
} SubmenuCursorMove;

/* submenu_refreshChipListLine */
typedef struct {
    u32 r4;
    BattleObject *r5;
} ChipLineSavedRegs;

/* submenu_renderEntryText */
typedef struct {
    u32 r4; S2008450 *r5; u32 r6, r7, r10, r11;
} SubmenuEntryTextRegs;

/* submenu_storeHalfwordListRecord */
typedef struct {
    u32 last_value;   /* r0 on exit: last halfword OR'd with the flag bits; always 0xFFFFFFFF */
    u32 list_end;     /* r3 on exit: source pointer past the last halfword read */
} HalfwordListResult;

/* t1_testFlagBit */
struct FlagTestResult_t1_testFlagBit {
    u32 flagWord;
    u32 flagBase;
    u32 masked;
};

/* t3_compareBytes */
typedef struct {
    u32 result;
    u32 len;
    u32 index;
} CompareBytesResult;

/* t3_decrementRenderInfo14 */
typedef struct {
    u32 result;        /* new 32-bit value of the counter arithmetic (r0) */
    u32 render_info;   /* render info block pointer (r3) */
    u32 before;        /* counter value before the decrement, for the flags */
} RenderInfoDecrementResult;

/* t3_renderTextByWindowId */
struct TextRenderResult {
    u32 r0;
    u32 r4;
    u32 r5;
};

/* t4_refreshChipPackBuffer */
typedef struct {
    u32 r5;
    Rec_set_cancel_flag_menu *r7;
} ChipPackRegs;

/* t4_restoreBgTilemapAfterBattle */
typedef struct {
    u32 r4, r5, r6, r7;
} RestoredRegs_t4_restoreBgTilemapAfterBattle;

/* t4_waitThenFadeScreen */
typedef struct {
    u32 cmp_a, cmp_b;
} WaitFadeResult;

/* tableAddSaturatedByte_800AB46 */
typedef struct {
    u32 row_base;
    u32 sum;
} TableAddResult;

/* text_renderListEntry */
typedef struct {
    u32 r4; S2008450 *r5; u32 r6, r7;
} text_entry_regs;

/* updateMapNameDisplay_811F014 */
typedef struct {
    u32 r4, r5, r6, r7;
} MapNameDisplayRegs;

/* warp_getCurrentWarpEntry_8005f32 */
typedef struct {
    u32 warpData;
    u32 warpIndex;
    u32 transitionType;
} WarpEntry;

/* weatherComp_findRingCapture_80901EC */
typedef struct {
    u32 found;            /* 1 if a ring-capture flag was set (drives the N/Z output) */
    u32 last_mask;        /* mask and address as the last TestEventFlag call left them */
    u32 last_address;
    u32 unchanged_input;  /* the input value the original saves and restores with push/pop */
} find_ring_capture_result;

/* IsNotSlipRunningAndNotInCutscene */
typedef struct {
    bool allowed;       /* neither slip-running nor in a cutscene */
    u32 sliprun_mask;   /* bit of the slip-run flag in its flag byte */
} SlipRunCutsceneCheck;

/* SetCustGauge */
typedef struct {
    u32 gauge;          /* the value stored in the gauge */
    u32 comparedValue;  /* operands of the comparison that leaves the same C and V flags */
    u32 comparedLimit;
} SetCustGaugeResult;

/* aiAttack_spawnChargeAfterimage_80FCFA8 */
typedef struct { u32 x; u32 y; u32 z; u32 parent; } call_spawnIllusionObject_80E33FA_result_aiAttack_spawnChargeAfterimage_80FCFA8;

/* aiAttack_windupCountdownTick_8100EC0 */
typedef struct {
    u32 actor_type_or_mask;
    u32 collision_address;
} AttackWindupTickResult_8100EC0;

/* ai_attackWindupStep */
typedef struct { u32 actor_type_or_mask; u32 collision_address; } AttackWindupResult_ai_attackWindupStep;

/* ai_beginWoodStrikeAttack */
typedef struct {
    u32 actor_type_or_mask;
    u32 collision_address;
} WoodStrikeCounterLeftovers;

/* ai_checkUnk48FlagSet_802DD4A */
typedef struct { u32 flag; u32 copy; u32 ai_data_address; } AIUnk48FlagCheck;

/* ai_clearPwrAtkStateFromBattleObject_801011A */
typedef struct {
    AIData *aiData;
    u32 targetClearValue; /* second value handed back by the AI-data clear */
} ClearPwrAtkResult;

/* ai_isPosInModeArea */
typedef struct {
    u32 inside;      /* 1 when the position is in the area, else 0 */
    u32 table_index; /* index of the upper bound once it was read, else the value passed in */
} ModeAreaCheck;

/* ai_tenguPickAnimationIndex_80F90BA */
typedef struct {
    u32 animation;
    u32 seed_sign;   /* left by the random roll; the entry value when no roll is made */
} TenguAnimationPick;

/* applyHeatOnGrassDamage_300766c */
typedef struct {
    u32 damage;       /* self-damage the attacker takes, 0 for none */
    u32 checkedIndex; /* left over from the panel lookup's range check */
} HeatOnGrassDamage;

/* battleObject_runFloatingAnim_811CAEC */
typedef struct {
    u32 done;  /* 1 when the animation ended this frame, else 0 */
    u32 obj;   /* the object pointer after this frame (r5) */
} FloatingAnimResult;

/* battleObject_runPanelLineAttack_80BB9F0 */
typedef struct {
    u32 r0;
    /* operands of an addition that produces the carry/overflow flags left on exit */
    u32 flag_a;
    u32 flag_b;
} PanelLineResult;

/* battleObject_tickTimerAndAdvanceAction_80DD8D2 */
typedef struct {
    CountdownResult_battleObject_tickTimerAndAdvanceAction_80DD8D2 countdown;
    u32 collision_value; /* 0 once the region is cleared, else the value passed in */
} ActionTickRecord_sub_80DD8D2;

/* battle_animEndSelectNextAnim */
typedef struct {
    u32 status;             /* FRAME_END_FLAG_battle_animEndSelectNextAnim if nothing was consumed, else QUEUE_CONSUMED_RESULT */
    ObjectSprite *sprite;   /* sprite reported by the frame parameter read */
} EndSelectNextAnimResult;

/* battle_checkCutShortChargeAnimSetGuard_81154B8 */
typedef struct {
    u32 test_value;     /* the cut-off bit, or the collision data address once the guard flag is set */
    u32 sprite_address; /* sprite data found by the frame lookup */
} CutShortResult;

/* battle_checkObjectAction6Flag_801BABE */
typedef struct {
    u32 state;
    u32 hitClearResult;
} CheckObjectAction6Result;

/* battle_findFilteredPanelCountAhead */
typedef struct {
    u32 column; /* first column ahead with a matching panel, else the far edge column */
    u32 found;  /* 1 if a matching panel was found, else 0 */
} PanelColumnSearch;

/* battle_getPhaseMode_800A152 */
typedef struct {
    u32 mode;
    u32 last_checked;
    u32 player_side;
} BattlePhaseModeInfo;

/* battle_getPlayerEmotionPriority */
typedef struct {
    u32 priority;
    u32 transformation;
    u32 mood;
    u32 beast_out_counter;
} PlayerEmotionPriority;

/* battle_initAIChipQueueSlots_8093212 */
typedef struct {
    u32 last_offset;
    u32 last_data;
} AiChipQueueSlotsSetup;

/* battle_loadBeastSpDmg_809BA14 */
typedef struct {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0C;
    u32 count;       /* capped at 16 (signed compare) */
} BeastSpDmg;

/* battle_pickTableDelay */
typedef struct {
    u32 delay;
    u32 seed_sign; /* top bit of the RNG seed before this step, which callers still receive */
} TableDelayPick;

/* battle_queueIndexedGfxChunk */
typedef struct {
    u32 next_dest;                                            /* destination just past the chunk */
    GfxQueueResult_QueueEightWordAlignedGFXTransfer transfer; /* what the transfer queueing left behind */
} IndexedGfxChunkResult;

/* battle_regenSpawnEffectObject */
typedef struct {
    u32 second;
    u32 fourth;
} RegenSpawnValues;

/* battle_scanForwardForFlaggedPanel */
typedef struct {
    u32 column;             /* column of the flagged panel, 0 if none */
    u32 row;                /* row of the flagged panel; if none, what the column check returned */
    u32 side_by_alliance;   /* alliance XOR not_right_of_object */
    u32 not_right_of_object; /* 1 if the panel's column is not greater than the object's */
    bool found;
} FlaggedPanelAhead;

/* battle_setDropEntry */
typedef struct {
    u32 offsetOrResetValue;     /* entry's offset in the battle state, or what the reset returned */
    BattleObject *oldObject;    /* object the entry held before */
    BattleObject **entry;       /* the entry that was written */
    u32 stateAddress;           /* the two terms of the entry's address sum */
    u32 entryOffset;
} SetDropEntryResult;

/* battle_setFieldsFromObj_81340FC */
typedef struct {
    SetFieldsResult setter;         /* what the three-entry setter returned */
    u32 entryIndex;                 /* the battle-table entry that was used */
} BattleFieldsResult;

/* battle_slideXMovePhase */
typedef struct {
    u32 r0;
    u32 flag_value;      /* value whose N/Z flags are left */
    u32 cmp_a, cmp_b;    /* a comparison that leaves the right C and V */
} SlideXMoveResult;

/* battle_spawnType4Obj71 */
typedef struct {
    SpawnedBattleObject spawned;
    BattleObject *parent;
} Type4Obj71Spawn;

/* battle_timerToEndBattle */
typedef struct {
    u32 value;                 /* frames left while counting, 1 once expired */
    u32 player_struct_address; /* from the player-struct helper; passed through while counting */
    u32 timer_before;          /* timer before this tick, for the flags */
} BattleEndTimerResult;

/* battle_updateNaviAIJoypad_8012DFC */
typedef struct {
    u32 lastValue;      /* 0, the navi stats address or the time-stop mask, by exit path */
    u32 previousHeld;   /* the held buttons before the last edge update, 0 on an early exit */
    u32 buttonsOrState; /* the new buttons, or the battle state address on an early exit */
    u32 alliance;
} JoypadResult;

/* chatbox_80411C8 */
typedef struct {
    u32 next_entry;   /* address of the entry after this one */
    u32 flag_mask;    /* the toggled flag's bit in its byte */
    u32 flag_address; /* address of the byte holding the toggled flag */
} ChatboxFlagStep;

/* chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC */
typedef struct {
    u32 next_entry;   /* address of the following chatbox entry */
    u32 flag_address; /* address of the byte that holds the cleared event flag */
} ChatboxEntryAdvance;

/* chatbox_setCutsceneStateByte_8042FF4 */
typedef struct {
    u32 status;                                                         /* always 1 */
    u8 *scriptVars;                                                     /* table the value was stored in */
    Rec_chatbox_set_cutscene_state_byte_script_ptr *nextCommand;        /* script position after this command */
} SetCutsceneScriptVarResult;

/* chatbox_setEventFlagAndAdvanceEventCursor_80411B0 */
typedef struct {
    u32 flagAddress; /* address of the byte holding the flag that was set */
    u32 eventCursor; /* the next event-script entry */
} SetEventFlagStep;

/* game_startBgScrollYFromScript_81384E0 */
typedef struct {
    u32 started;
    u32 step_result;
} StartBgScrollYResult;

/* getSetFlagCount */
typedef struct {
    u32 set_count;
    u32 last_flag_address; /* byte of the last flag tested; unchanged if the group is empty */
} FlagGroupTally;

/* handleDriveOutEvents_803522E */
typedef struct {
    u16 end_trigger;    /* the trigger that ended the scan */
    u32 flag_address;   /* address of the last flag byte set, else as passed in */
} DriveOutScan;

/* link_getSlotHalfwordByMode */
typedef struct {
    u32 value;
    u32 not_found;
} SlotHalfwordResult;

/* navicust_getPlacementGridOffset_8136318 */
typedef struct {
    u32 min_position;
    u32 max_position;
} PlacementBounds;

/* object_blinkOutUpdate */
typedef struct {
    u32 old_timer; /* timer value before the decrement; adapter sets flags from old_timer - 1 */
    u32 flag_bit;  /* the blinking flag bit the object is marked with */
} BlinkOutResult;

/* object_findNearestPanelAheadFiltered */
typedef struct {
    u32 x;
    u32 y;
} FoundPanel;

/* object_updateMoveStep */
struct move_step_result_object_updateMoveStep {
    u32 collision_flags;
    u32 object;
};

/* rand_pickTable2bit */
typedef struct {
    u32 value;          /* the picked 2-bit value */
    u32 rng_sign_bit;   /* top bit of the old RNG seed, left over from GetRNG */
} TablePick;

/* rfu_initConnState */
typedef struct {
    ConnStateRegs cleared; /* what clearing the connection state left behind */
    u32 hasFlagByte;       /* the record's byte at +0x10 */
} InitConnStateResult;

/* rfu_setLinkCommand */
typedef struct {
    u32 command_left;
    u32 previous_command;
} LinkCommandChange;

/* selectPlayerSide_801EA5A */
typedef struct {
    u32 ram_base;
    u32 vram_base;
} PlayerSideBases;

/* snakearmAI_rollRandomFlipBit_8114D44 */
typedef struct {
    u8 flip_bit;
    u32 rng_seed_sign; /* top bit of the RNG seed before this roll */
} SnakeArmFlipRoll;

/* sound_80006A2 */
typedef struct {
    u32 channel_arg;
    u32 request_word2;
    u32 request_function;
} PlayBgmResult;

/* sprite_setScaleParameters */
typedef struct {
    u32 result;
    u32 x_after;
    u32 y_after;
} ScaleParameters;

/* sub_8015C94 */
typedef struct {
    u32 panel_x;
    u32 panel_y;
    u32 seed_or_required;       /* random pick: old RNG seed << 1; otherwise the required mask */
    u32 quotient_or_forbidden;  /* random pick: RNG value / panel count; otherwise the forbidden mask */
    u32 flag_value;             /* value the final N and Z flags describe */
} PanelPick_sub_8015C94;

/* sub_803F664 */
typedef struct {
    u16 Slot0;
    u16 Slot1;
    u16 Slot2;
    u16 Slot3;
} LinkSlotWords;

/* sub_8086FA4 */
typedef struct {
    u32 is_set;        /* 1 if the slot's event flag is set, else 0 */
    u32 flag_mask;     /* the flag's bit in its byte */
    u32 flag_address;  /* the address of the flag's byte */
} SlotFlagTest;

/* sub_80E8D92 */
typedef struct {
    u32 column;
    u32 row;
} PanelPick_sub_80E8D92;

/* sub_810BDF4 */
typedef struct {
    u32 panelY;     /* panel row used for the pick */
    u32 rngSignBit; /* sign bit of the old RNG seed, as GetRNG reports it */
} PanelRefreshResult;

/* sub_810C4EE */
typedef struct {
    u32 triggerMask;       /* the frame flag that was tested */
    ObjectSprite *sprite;  /* sprite the frame parameters were read from */
} HitElementCheck;

/* sub_8115F74 */
typedef struct { u32 r1, r3, r5; AIState *r6; u32 r8, r9, r10, r11, r12; } call_ai_sweepAttackRunStep_result_sub_8115F74;

/* sub_8146888 */
typedef struct {
    u32 status;
    u8 request;
    u8 mode_index;
} RfuModeRequestResult;

/* t4_drawPlayerBox */
typedef struct {
    u32 r0;        /* value of r0 on return */
    u32 nz_value;  /* N and Z are set from this value */
} PlayerBoxResult;

/* customScreen_redrawChipSlot_8029CD4 */
typedef struct {
    u32 offset_or_flag;
    u32 data_addr;
} ChipSlotRedraw;

/* cutsceneCamera_focusCameraOnPlayerMaybe_8036faa */
typedef struct {
    u32 coords;     /* address of the overworld player's coordinates */
    Camera *camera; /* the camera that now follows them */
} CameraFocus;

/* snakearm_pickAdjacentPanel */
typedef struct { u32 result_bits; u32 picked_y; } SnakeArmPanelPick;

/* MapScriptSubCmd_free_all_spawned_ow_map_objects */
typedef struct {
    FreeMapObjectsResult loop;
    u32 mask_or_addr;
    u32 flag_word;
    u32 offset_or_mask;
} FreeMapObjectsLeftovers;

/* MapScriptSubCmd_free_ow_map_object */
typedef struct {
    u32 slot_offset;   /* byte offset of the chosen slot in the cutscene state */
    u32 script_pos;    /* script cursor after this sub-command */
    u32 free_mask;     /* second output of the free; the slot mask when the slot is empty */
    u32 free_pass;     /* third output of the free; unchanged when the slot is empty */
    u32 free_offset;   /* fourth output of the free; unchanged when the slot is empty */
} FreedMapObjectSlot;

/* ai_clearAllianceState */
typedef struct {
    u32 last_entry_offset; /* offset of the last state byte cleared */
    u32 ai_data;           /* AI data whose flags were cleared */
} ClearAllianceStateResult;

/* ai_syncPanelHighlight */
typedef struct {
    u32 row_or_collision_data; /* panel row if unmoved, else what the region update returned */
    u32 row_or_panel_update;   /* highlighted row if unmoved, else the dive panel update's result */
} PanelSyncResult;

/* ai_tryEnterAttackFinishState */
typedef struct {
    u32 entered;    /* which sub-state was entered, if any */
    u32 leftover;   /* second value the original leaves for its caller */
} AttackFinishResult;

/* battleObject_getPanelChipByIndexAtPlayerPos_8142B28 */
typedef struct {
    u32 chip;          /* panel chip, or 0 when nothing matched */
    u32 detail;        /* second result: depends on how far the lookup got */
    u32 playerZ;       /* player's Z, once the position was read */
    u32 playerObject;  /* address of the player object, once the position was read */
} PlayerPanelSearch;

/* battleObject_runTimedAppearAction_80D10B8 */
typedef struct {
    u32 flag_a, flag_b;
} sub_80D10B8_result;

/* battle_checkHPDigit4State_801A6E8 */
typedef struct {
    u32 active;            /* 1 when the digit-4 state applies, else 0 */
    u32 converter_value;   /* third value of the BCD conversion; the incoming one when HP is not converted */
} HpDigit4Check;

/* battle_moveOffscreenAndDestroy */
typedef struct {
    u32 r0, r1;
    u32 addA, addB;
    u32 nzValue;
} MoveOffscreenResult;

/* battle_spawnEffectWaitPanelCheck */
typedef struct {
    u32 cmp_a, cmp_b; /* a comparison that yields the final C/V flags */
} SpawnWaitResult_battle_spawnEffectWaitPanelCheck;

/* battle_sumBeastSpFlagGroups_81418F0 */
typedef struct {
    u32 second_count;
    u32 first_count;
    u32 partial;            /* third group + second group, before the last add */
    u32 last_flag_address;
} FlagSumResult;

/* battle_timerWaitStep */
typedef struct {
    u32 timerBefore; /* Timer before the decrement, for the C/V flags. */
    u32 timerAfter;  /* Returned countdown value, clamped to zero. */
} TimerWaitStep;

/* battle_updateRiseWhileTimerEndsAction */
typedef struct {
    u32 remaining_timer; /* timer after the countdown, or 0 once it has expired */
    u32 old_timer;       /* timer before the countdown (decides the carry flag) */
} RiseResult_battle_updateRiseWhileTimerEndsAction;

/* chatbox_80411E8 */
typedef struct {
    u32 next_command;             /* script address just past this command */
    SetFlagRangeResult flag_range; /* what setting the flag run left behind */
} ChatboxFlagRangeResult;

/* chatbox_8041FB4 */
typedef struct {
    ChatboxOpenResult open;
    u8 last_copied_byte;
} OpenScriptOutcome;

/* cutscene_setWarpTriggerFromEntry_8089F5E */
typedef struct {
    u32 status;        /* always 0 */
    u32 trigger_value; /* what set_warp_trigger returned */
    u32 z;             /* the entry's Z, as passed to set_warp_trigger */
    u32 index;         /* the entry's trigger index, as passed to set_warp_trigger */
} WarpTriggerFromEntryResult;

/* e_advanceScrollWrap */
typedef struct {
    u32 quotient;
    u32 mark;
} ScrollWrapResult;

/* enemy_getArmPosition_800F26C */
typedef struct {
    u32 x;
    u32 y;
    u32 unk_02;
    u32 unk_03;
    u32 unk_04;
} ArmPositionValues;

/* navicust_checkPartPlacement */
typedef struct {
    u32 value;                                                     /* part id, or the entry's address */
    PartPlacementResult_navicust_validatePartPlacement validation; /* validator's verdict and detail */
} PartCheck;


/* ow_wipeBg2Columns */
typedef struct {
    WipeBg2Result wipe;
    CopyTilesResult last_copy;  /* what the last column copy left behind */
} WipeBg2Frame;

/* stepBattleObjectWobble_8016BFC */
typedef struct {
    u32 x_or_damage;   /* jittered X while wobbling, else the pending damage */
    u32 z;             /* jittered Z while wobbling, else the value passed in */
} WobbleResult;

/* sub_810A0EE */
typedef struct {
    u32 value;          /* 0 after an immediate attack, else the frames left to wait */
    u32 roll_mask;      /* set when a roll is made, else as passed in */
    u32 rng_seed_shl1;  /* from the RNG when a roll is made, else as passed in */
    u32 rng_seed_sign;  /* from the RNG when a roll is made, else as passed in */
    u32 flag_lhs;       /* operands of the addition that gives the final flags */
    u32 flag_rhs;
} AttackDecisionResult;

/* sub_811A768 */
typedef struct {
    u32 on_screen;                        /* 1 while the sprite is in range, else 0 */
    Rec_SpriteCoords_base *coords_base;   /* position block of the sprite */
} SpriteStepLeftResult;

/* battleObject_runPanelRegionAttackTick_80B93C6 */
typedef struct {
    u32 r0;
    u32 nz_value;           /* gives N and Z */
    u32 carry_a, carry_b;   /* an addition that gives C and V */
} PanelAttackResult_battleObject_runPanelRegionAttackTick_80B93C6;

/* battle_onHit */
typedef struct { u32 r1, r3; } battle_hit_result;

/* e_bounceValue */
typedef struct {
    u32 velocity;
    u32 acceleration;
    u32 limit;           /* the top bound, or the incoming value if the position fell below zero */
    u32 flag_a, flag_b;  /* operands of the addition that gives the final carry and overflow */
} BounceResult;

/* sub_80B9376 */
typedef struct {
    u32 frames_left;
    u32 phase;
} WaitResult_sub_80B9376;

/* battle_deactivateObject */
typedef struct {
    u32 released;
    u32 slot;
    u32 remaining;
} StatusSlotRelease;

/* What the renderer hands back: the number of glyphs drawn, and what it leaves in r4 to r7. */
typedef struct {
    u32 glyph_count;
    u32 left_r4, left_r5, left_r6, left_r7;
} RenderedText;
/* aiAttack_startAndTickTimer_80FE240 */
typedef struct {
    u32 value;          /* the carried value, the ready mask, or the AI flags after clearing */
    u32 aiDataAddress;  /* the carried address, or that of the AI data once its flags were accessed */
} AiAttackStepResult_sub_80FE240;

/* aiAttack_startAttackStep_810F310 */
typedef struct {
    /* first call: the counter routine's actor type or mask; later calls: the frame flag mask */
    u32 type_or_mask;
    /* first call: the collision data address; later calls: the object's sprite data address */
    u32 data_address;
} AttackStepResult_aiAttack_startAttackStep_810F310;

/* ai_attackStepAnim3LoopAdvance4 */
typedef struct {
    u32 actor_type_or_mask;
    u32 collision_address;
} AttackStepResult_ai_attackStepAnim3LoopAdvance4;

/* ai_attackStepPlayIntroAnim */
typedef struct {
    IntroAnimResult result;
    u32 leftoverAddress;
} IntroAnimExit;

/* ai_checkAttackTargetPanelState */
typedef struct {
    u32 passed;  /* 1 if the target panel passed the check, else 0 */
    u32 targetX; /* attack target panel column with the attack offset applied */
} AttackTargetPanelCheck;

/* ai_rushInitCollisionData */
typedef struct { u32 collision_value, status_value; } RushCollisionData;

/* battleObject_clearHitFlags_801A29A */
typedef struct {
    FlagUpdate flags2_update; /* what clearing the second flag word produced */
    u32 collision_data;       /* address of the object's collision data */
} HitClearState;

/* battleObject_initPanelCursor_8118BC8 */
typedef struct { u32 palette_record, last_sub_frame, object, r10, r11; } call_battleObject_updateByType_8118C2C_result;

/* battleObject_recordDropAndAdvancePhase_80CD114 */
typedef struct {
    u32 phase;               /* the phase value written to the object */
    u32 drop_flag;           /* the flag the drop entry was recorded with */
    SetDropEntryResult drop; /* what recording the drop entry left */
} RecordDropResult;

/* battleStreamingGfxTransfer_802899C */
typedef struct {
    u32 record_addr;   /* first word of the pushed record, 0 when nothing is done */
    u32 record_word2;
    u32 record_word3;
} FrameTileUploadResult;

/* battle_RollNaviStatChance_8013FAE */
typedef struct {
    u32 success;
    u32 rng_shifted;
    u32 rng_sign_bit;
} NaviStatRoll;

/* battle_applyFormColorCyclingShader */
typedef struct {
    u32 color;         /* shader colour of the current step */
    u32 color_offset;  /* byte offset of that step in the colour table */
    u32 sprite_offset; /* what set_color_shader returns */
} FormColorCycleResult;

/* battle_clearCollisionData */
typedef struct {
    u32 clearedAddress;
    u32 clearedSize;
    u32 flags;
} CollisionClearResult;

/* battle_loadGfxChunkBySelector_8028320 */
typedef struct {
    u32 destination;
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued; /* what the queueing leaves behind for callers */
} BattleGfxChunkResult;

/* battle_object_onAction8EndClearExtraVars_8109FA2 */
typedef struct {
    u32 value;             /* the action if it is not the delay wait, else 0 */
    u32 listLastWord;      /* left by adding to the unique list */
    CompactResult removal; /* left by removing from the next list */
    u32 compared;          /* operands of the comparison that decides the flags */
    u32 comparedWith;
} ActionEndCleanup;

/* chatbox_8042418 */
typedef struct {
    GiveChipsResult chips;   /* what granting the chip left behind */
    u32 entryBytes;          /* size of the command's counted entries, plus one more entry */
} ChatboxGiveChipCommand;

/* chipCycle_rotateSChipSlotsAndReapply_8137790 */
typedef struct {
    u32 rotated;  /* 1 if the rotation ran, else 0 */
    u32 leftover; /* third argument value left after the last call, else the value passed in */
} ChipRotation;

/* comps1_swapStoryFlags8E8FUnlessKind4_806DC98 */
typedef struct {
    u32 flagMask;    /* bit of story flag 0x8F, or the parameter if nothing changed */
    u32 flagAddress; /* byte of story flag 0x8F, or the incoming value if nothing changed */
} StoryFlagSwapResult;

/* comps2_swapStoryFlags8E8FUnlessSaved_806FF94 */
typedef struct {
    u32 value;        /* the set flag's bit mask, or the game state address when skipped */
    u32 flag_address; /* the set flag's byte address, or unchanged when skipped */
} StoryFlagSwapResult_comps2_swapStoryFlags8E8FUnlessSaved_806FF94;

/* event_switchFlag8EToFlag8F_806DCB6 */
typedef struct {
    u32 flagMask;
    u32 flagByteAddress;
} FlagSwitchResult;

/* homePages_swapStoryFlags8E8F_806C514 */
typedef struct { u32 mask; u32 address; } StoryFlagSwapResult_homePages_swapStoryFlags8E8F_806C514;

/* menu_tickInput_81255F8 */
typedef struct {
    u32 index;       /* selected list index */
    u32 wrap_flag;   /* nonzero allows wrapping */
} MenuTickListState;

/* object_stepOnFadeEnd */
typedef struct {
    u32 palette;        /* 1 after the fade check, else the palette bits written */
    u32 sprite_address; /* 0 after the fade check, else the object's sprite data */
} FadeEndResult;

/* ow_countPanelChipsAtPlayerPos_8142A84 */
typedef struct {
    u32 count;
    u32 detail;       /* second result of the last lookup made */
    u32 playerZ;      /* player's Z, as the last panel search left it */
    u32 playerObject; /* address of the player object, as the last panel search left it */
} PanelChipCount;

/* ow_gatePendingTileInteraction_809DED4 */
typedef struct {
    u32 status;
    u32 lookupAddress;
} TileGateResult;

/* ow_swapStoryFlags */
typedef struct {
    u32 flag_mask;    /* the set flag's bit; the sub area if nothing was swapped */
    u32 flag_address; /* the set flag's byte; the incoming value if nothing was swapped */
} StoryFlagSwapResult_ow_swapStoryFlags;

/* queueBcdDigitTiles */
typedef struct {
    u32 rows;                   /* rows drawn */
    u32 last_dest;              /* VRAM address of the last tile queued */
    GfxQueueResult last_copy;   /* result of the last queued copy */
} BcdTilesResult;

/* reqBBS_81407D8 */
typedef struct {
    u32 advanced;     /* 1 if the point index was advanced, else 0 */
    u32 maskOrLimit;  /* last flag's bit mask, or the point limit once it has been read */
    u32 pointIndex;   /* point index once read (after any advance), else the value passed in */
    u32 flagAddress;  /* byte address of the last flag tested */
} BbsAdvance;

/* snakearmAI_8114CF2 */
typedef struct {
    u32 decision;     /* 1 or 0 from the version's routine, 0 when the AI is suspended */
    u32 detail;       /* second value left by the check or the routine */
    u32 rng_seed_sign; /* updated only by the random flip roll */
} SnakeArmAIResult;

/* snakearmAI_8115074 */
typedef struct {
    AddStatusResult claim; /* status list claim; holds the incoming scan value if nothing was pending */
    blind_result blind;    /* blind visual routine; holds a zero value if nothing was pending */
} SnakearmRestoreResult;

/* sprite_dispatchVariantUpdate_8116B9C */
typedef struct {
    SpriteUpdateResult update; /* what the common sprite update leaves */
    u32 object;                /* object address as the variant handler leaves it */
} VariantUpdateResult;

/* storyProgress_advance8Eto8F_806DC7A */
typedef struct {
    u32 flag_mask;
    u32 flag_address;
} StoryAdvanceResult_storyProgress_advance8Eto8F_806DC7A;

/* story_swapFlag8EFor8F_806FFBC */
typedef struct {
    u32 flagMask;    /* bit of the newly set flag, or the map number if nothing was swapped */
    u32 flagAddress; /* byte of the newly set flag, or the value passed in if nothing was swapped */
} FlagSwapResult;

/* sub_8093258 */
typedef struct { u32 y; u32 z; u32 setter_result; } OWPlayerShift;

/* sub_80D7A0E */
typedef struct {
    u32 release_status;
    u32 table_slot;
    u32 slots_remaining;
} DestroyObjectResult;

/* GetAllianceDependentPanelParamArgs2 */
typedef struct {
    u32 first;
    u32 second;
} PanelParamArgs;

/* ShuffleByteList_PrimaryRNG */
typedef struct {
    u32 modulus;      /* list length used for the draws, unchanged */
    u32 count;        /* swaps left: 0 after the final pass */
    u32 last_index;   /* first index of the final swap */
} ShuffleState;

/* SpawnOverworldMapObject */
typedef struct {
    u32 resultIndex;  /* 0 on success, else the index argument unchanged */
    Rec_eOverworldMapObjects *object;       /* spawned map object, or 0 if every slot is taken */
    u32 flagAddendA;
    u32 flagAddendB;
} MapObjectSpawn;

/* TestBattleFlag_0x40 */
typedef struct {
    u32 masked;   /* r0: flags & mask */
    u32 mask;     /* r1: the mask that was tested */
} FlagTestResult;

/* ai_calcPixelOffsetToPanel */
typedef struct {
    u32 offset_x;
    u32 offset_y;
    u32 scaled_step;
} PanelPixelOffset;

/* ai_getDifficultySpeed */
typedef struct {
    u32 product;   /* front direction * table speed */
    u32 quotient;  /* travel duration: TRAVEL_DURATION_NUMERATOR / table speed */
} DifficultySpeedResult;

/* battleCoordCalc_8114F6A */
typedef struct {
    s32 dx, dy, dz;
    s32 scale;
} BattleCoordStep;

/* battleObject_findClosestEnemyBattleObject_80103F8 */
typedef struct {
    BattleObject *object;  /* closest matching battle object, or 0 if there is none */
    u32 indexOrDistance;  /* AI index or squared distance the search looked at last */
} ClosestEnemy;

/* battleObject_segmentHitTestOffset_8030E14 */
typedef struct {
    u32 Ref0X;
    u32 Ref0Y;
    u8 pad_08[4];
    u32 Ref1X;
    u32 Ref1Y;
} SegmentRefPoints;

/* battleObject_updateBeastSpSlotMask_8118604 */
typedef struct {
    u32 r1, r5, r8, r9, r10, r11, r12;   /* left in registers by the dispatch wrapper */
    u32 r2;                                /* mask bit after shifting → always 0 */
    u32 r5_preserved;                      /* original r5, clobbered by dispatch wrapper */
} BeastSlotMaskResult;

/* battle_calcConstDivSpeedTimer */
typedef struct {
    u32 lhs;
    u32 rhs;
} SpeedSignCompare;

/* battle_calcPanelSlideStep */
struct PanelSlideStep {
    u32 step;       /* returned in r0 */
    u32 quotient;   /* returned in r1 */
};

/* battle_findNearestColumnInFront */
typedef struct {
    u32 column;             /* 1..6, or 0 if no column was found */
    u32 flagLhs, flagRhs;
} ColumnSearch;

/* battle_findNearestPanelInColumns_80D3374 */
typedef struct {
    u32 panelX;   /* 0 if no column had a matching panel */
    u32 panelY;
} NearestPanelResult;

/* battle_scanPanelsInFront_800D58C */
typedef struct {
    u32 column;
    u32 leftover_row;
} PanelScan;

/* battle_scrollHitTestLineVsWedge_8030F7C */
typedef struct {
    u32 Edge0X;
    u32 Edge0Y;
    u8 pad_08[4];
    u32 Edge1X;
    u32 Edge1Y;
} ScrollWedge;

/* battle_scrollHitTestLineVsWedge_8030F7C */
typedef struct {
    u32 offsetX;                 /* 0 on a miss_battle_scrollHitTestLineVsWedge_8030F7C */
    u32 offsetY;                 /* 0 on a miss_battle_scrollHitTestLineVsWedge_8030F7C */
    u32 lastProductOrOffsetX;
    u32 lineDyOrRemainder;
    u32 lineDxOrQuotient;
    u32 testModeOrOffsetY;
    u32 offsetXOrPrevious;
} LineWedgeHit;

/* battle_setPlayerNaviStatsField0E_8015BEC */
typedef struct {
    u32 lhs;
    u32 rhs;
} CmpOperands_battle_setPlayerNaviStatsField0E_8015BEC;

/* battle_setPlayerNaviStatsField0E_8015BEC */
typedef struct {
    u32 value;       /* r0 */
    u32 table_base;  /* r1 */
    u32 version;     /* r2 */
    CmpOperands_battle_setPlayerNaviStatsField0E_8015BEC flags;
} NaviFieldResult;

/* battle_slideXStart */
typedef struct {
    u32 frames;    /* duration of the slide, also stored in the object's timer */
    u32 distance;  /* length of the slide in 16.16 pixels */
} SlideXInfo;

/* calcAngle_800117C */
typedef struct {
    u32 angle;   /* r0: 8-bit angle */
    u32 first_hi; /* r2: sign-extended high halfword of the first argument */
} AngleResult;

/* camera_computeScrollDelta_8030E8C */
typedef struct { u32 xCoeff; u32 yCoeff; } CameraBoundaryEdge;

/* camera_computeScrollDelta_8030E8C */
typedef struct { CameraBoundaryEdge first; u8 pad_08[4]; CameraBoundaryEdge second; } CameraBounds;

/* checkSubEntryHiddenFlag_8002E04 */
typedef struct {
    u32 hidden;
    u32 entry_offset;
} SubEntryAttr;

/* chipTraderGetRewardFromRedraw_804BF94 */
typedef struct {
    u32 chip_id;
    u32 code;
} TraderReward;

/* chipTraderWeightedRandomMaybe_804BD7C */
typedef struct {
    u32 index;   /* chosen entry of the weight table */
    u32 weight;  /* that entry's weight */
} WeightedPick;

/* chipTrader_pickRandomGroupEntry_804BE88 */
typedef struct {
    u32 value;
    u32 param;
} PickedEntry;

/* clearMysteryDataEventFlags_809FB04 */
typedef struct {
    u8 Kind;
    u8 pad_01[1];
    u16 EventFlag;
    u32 Placements;
    u32 Contents;
} MysteryDataFlagEntry;

/* clearMysteryDataEventFlags_809FB04 */
typedef struct {
    u32 MapGroup;
    MysteryDataFlagEntry **MapNumberEntries;
} MysteryDataFlagGroup;

/* comm_checkCrossNetBattleReady_801E754 */
typedef struct {
    u32 status;
    /* operands of the comparison that leaves the caller-visible C and V flags */
    u32 cmp_lhs;
    u32 cmp_rhs;
} CrossNetCheck;

/* convertXYToPanelXY_800E258 */
typedef struct {
    u32 column;
    u32 row;
} PanelPosition_convertXYToPanelXY_800E258;

/* dispatch_801DACC */
typedef struct {
    u32 last_value;             /* r0 left by the last handler, or the input mask if none ran */
    u32 overflow_seed;  /* SET_FLAGS_ADD operand that reproduces the final V flag */
} DispatchResult_dispatch_801DACC;

/* drawCurrentMapName_811F08C */
typedef struct {
    u32 first, second, third, fourth;
} MapNameSavedRegs;

/* e_queuePacketEntry */
typedef struct {
    u32 lhs, rhs;
} FlagOperands_e_queuePacketEntry;

/* e_queuePacketEntry */
typedef struct {
    u32 r1, r2, r3;
    FlagOperands_e_queuePacketEntry flags;
} QueuePacketResult;

/* getRandomChipBonusOfKindFromTable */
typedef struct {
    u32 chipId;     /* r0 on return: the chip found, or CHIP_ID_LIMIT if none */
    u32 bonus;      /* r1 on return: chip data byte at the picked slot */
    u32 slot;       /* the slot index picked from the row; only used to set V */
} ChipBonus;

/* map_dispatchInternetGroupHook */
struct internet_hook_regs {
    u32 r1;
    u32 r2;
};

/* math_getThrowSpeeds */
typedef struct {
    u32 x, y, z;
    u32 rise_magnitude; /* z without its sign */
} ThrowSpeeds;

/* memory_bcd_8000D84 */
struct PackedBcd {
    u32 packed;
    u32 r2_out;   /* value the original leaves in r2 (minutes << 16) */
    u32 r3_out;   /* value the original leaves in r3 (seconds << 8)  */
};

/* mysteryData_rollPlacementAndContents_809FA68 */
typedef struct {
    u32 first;
    u32 second;
} WeightedPickPair;

/* npc_eventShowDialogState24 */
typedef struct {
    bool carry;
    bool overflow;
} DialogFlags;

/* object_getLerpedCoordinates */
typedef struct {
    u32 x;
    u32 y;
} LerpedPoint;

/* object_updateOccupiedPanel */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cv_cmp_a, cv_cmp_b;   /* CMP a, b reproduces the final C and V */
    u32 nz_value;             /* final N/Z come from this value */
} OccupiedPanelResult;

/* ow_testCameraInMapRegions_80A5690 */
struct sub_80A5690_result {
    u32 inside;     /* 1 = the position is inside a region */
    u32 half_width; /* of the last region tested, in fixed point */
};

/* pickWeightedIndex_8000E3A */
typedef struct {
    u32 index;        /* chosen entry -> r0 and r2 */
    u32 last_weight;  /* last table byte the walk loaded -> r3 */
} weighted_pick;

/* reqBBS_81409D0 */
typedef struct {
    u32 remainder;
    u32 abs_quotient;
} DivideResult_reqBBS_81409D0;

/* req_enqueueTask */
typedef struct {
    u32 param;      /* the upper halfword of the fourth argument, as stored */
    u32 carry;      /* the last bit shifted out of that argument */
    u32 pending;    /* the value written to the request's pending flag */
} EnqueuedTask;

/* rfu_STC_REQ_callback */
typedef struct {
    u32 r1;          /* status byte if not dispatched, else what the handler left */
    u32 flagsNZ;     /* value whose N/Z match the exit flags */
    bool carry;
    bool overflow;
} RfuReqCallbackResult;

/* rfu_clearSlot */
typedef struct {
    u32 status;
    u32 saved_ime;         /* previous IME value, or the entry r2 if nothing was done */
    bool carry;
    bool overflow;
} RfuClearSlotResult;

/* rfu_fireConnCallbackAndClearState */
typedef struct {
    u32 result, message;           /* left by the callback, or the masked result and 0 if there is none */
    bool carry, overflow;
} ConnCallbackResult;

/* rfu_initREQ */
typedef struct {
    u32 status;
    /* Operands of a compare that reproduces the final C and V flags. */
    u32 flag_lhs;
    u32 flag_rhs;
} RfuInitResult_rfu_initREQ;

/* snakearmRelated_setAnim2CurAction8IfCurActionNot8_80BC9BE */
typedef struct {
    u32 output_value;
    u32 flag_lhs;
    u32 flag_rhs;
} SnakeArmActionResult;

/* spawn_t1_0x5_tempAttackObject_80B8E30 */
typedef struct {
    BattleObject *object;    /* spawned pointer (0 on failure) */
    u32 active_flags_or_incoming_value;        /* final r1: 0x14 on success, caller's original r0 on failure */
    u32 header_flags_or_slot_mask;        /* final r2: header flags on success, callee leftover on failure */
    u32 nz_value;  /* value for the last flag-setting instruction */
    u32 c_flag;    /* C flag: 0 on both paths (original uses ADDS/MOVS that clears C) */
} SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30;

/* sprite_CopyObjTilesToVramSlot_80281D4 */
typedef struct { u32 r3, r4; S20364C0 *r5; u32 r6, r7; } call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4;

/* sprite_setFlip */
typedef struct {
    u32 frame;       /* new CurFrame value */
    u32 flip;        /* flip bits now set on the sprite */
    u32 sprite;      /* address of the object's sprite data */
    bool carry;      /* last bit shifted out when placing the flip mode */
    bool overflow;   /* signed overflow from locating the sprite data */
} SpriteFlipResult;

/* sub_803DD60 */
typedef struct {
    u32 is_set;
    u32 decided_by;
} ModeCheckResult;

/* text_encodeStringToTileIndexPairs_81202B4 */
struct EncodeResult {
    u32 count;    /* entries written from the string */
    u32 entries;  /* entries written in total, padding included */
};

/* unpackVerActorTyAndAIIdx_800F29C */
typedef struct {
    u32 actor_type;
    u32 ai_index;
    u32 version;
    bool overflow;   /* V flag as left by the record lookup */
} VerActorTyAndAIIdx;

/* sub_8007C50 */
typedef struct {
    u32 a, b;
} cmp_pair;

/* sub_8007C50 */
typedef struct {
    u32 r0;
    u32 r1;
    cmp_pair cmp;
    u32 zn_source;
} phase_check_result;

/* object_pickRandomTargetPanels */
typedef struct {
    u32 r1, r2, r3;
} PickTargetsResult;

/* FindBattleActorsWithNonzeroParam_ReturnCountAndSum */
typedef struct {
    u32 count; /* actors whose word is not zero */
    u32 sum;   /* of these words */
} NonzeroParamSum;

/* RandomizeExtraToolkitPointers */
typedef struct {
    u32 return_address; /* r0: the original pops its saved lr into r0 before bx r0 */
    u32 loop_index;     /* r1: loop counter left at the loop bound */
    u32 block_base;     /* r2: eGameState + stored offset */
    u32 offsets_table;  /* r3: &ToolkitExtraPtrsOffsets */
} ExtraToolkitPtrsExit;

/* STWI_send_DataTxAndChangeREQ */
typedef struct {
    u32 lhs;
    u32 rhs;
} FlagOperands_STWI_send_DataTxAndChangeREQ;

/* STWI_send_DataTxAndChangeREQ */
typedef struct {
    u32 return_address;   /* left in r1 */
    FlagOperands_STWI_send_DataTxAndChangeREQ flags;
} SendResult;

/* STWI_send_DataTxREQ */
typedef struct {
    u32 lhs, rhs;
} FlagOperands_STWI_send_DataTxREQ;

/* STWI_send_DataTxREQ */
typedef struct {
    FlagOperands_STWI_send_DataTxREQ flags;
    u32 returnAddress;      /* what the last callee leaves in r1 */
} SendResult_STWI_send_DataTxREQ;

/* SetCurNaviHPToFull */
typedef struct {
    u32 written_stat;
    u32 max_hp;
    u32 stats_entry_addr;
} NaviHealResult;

/* aiAttackStepDiveToPanel */
typedef struct {
    u32 value;             /* start frame: the no-shadow result flag; later frames: the Z velocity */
    ObjectSprite *sprite;  /* start frame: the object's sprite; later frames: unchanged */
} DiveStepResult;

/* aiAttack_advanceMoveAndCommitPanel_80F4384 */
typedef struct {
    u32 left;
    u32 right;
} SlideCompare;

/* aiAttack_bouncePanelTick_80ECF8E */
typedef struct {
    u32 last_value;   /* value the original leaves in r1 */
    u32 object_address;   /* attack object */
} AttackStepResult_aiAttack_bouncePanelTick_80ECF8E;

/* aiAttack_chargeAndArmStrike_80FCA4E */
typedef struct {
    u32 r0, r1, r2;
    u32 signZeroValue;      /* value that the N and Z flags reflect */
    u32 flagLhs, flagRhs;   /* an addition that yields the final C and V */
} ChargeStrikeResult;

/* aiAttack_chargeAndFireStep_80EC8A0 */
typedef struct {
    u32 last_value;
    u32 last_address;
} AIAttackRegs_aiAttack_chargeAndFireStep_80EC8A0;

/* aiAttack_checkTargetPanelFrontOrBack_8113B20 */
typedef struct {
    u32 panel_x_if_hit;
    u32 panel_y_or_flip;
    u32 target_hp;
    u32 flagsValue; /* value whose N/Z flags the adapter reproduces */
} FrontOrBackResult;

/* aiAttack_commitFuturePanelMoveTick_80FCC4C */
typedef struct {
    u32 cmp_a;
    u32 cmp_b;
} CompareOperands_aiAttack_commitFuturePanelMoveTick_80FCC4C;

/* aiAttack_commitFuturePanelMoveTick_80FCC4C */
typedef struct {
    u32 r0;                 /* value for R0 */
    u32 r1;                 /* value for R1 */
    u32 r2;                 /* value for R2 */
    CompareOperands_aiAttack_commitFuturePanelMoveTick_80FCC4C cmp;    /* sets C and V */
    u32 nz_value;           /* sets N and Z */
} PanelTickResult;

/* aiAttack_dashAcrossPanelsTick_80F1C78 */
typedef struct {
    u32 r0;
    u32 sign_zero;    /* a value with the final N and Z flags */
    u32 add_a, add_b; /* an addition that yields the final C and V flags */
} DashTickResult;

/* aiAttack_queueEffectAndPickHitStep_80FF378 */
typedef struct {
    u32 targetPanelY;
    u32 ownPanelY;
} AttackPanelCheck;

/* aiAttack_spawnEffectThenPickTargetPanel_80FC9F8 */
typedef struct {
    u32 a;
    u32 b;
    u32 result;
} FlagPair;

/* aiAttack_spawnEffectThenPickTargetPanel_80FC9F8 */
typedef struct {
    u32 timer_or_hit_element;
    FlagPair flags;
} AttackStepResult_sub_80FC9F8;

/* aiAttack_startTempObjectAttack_80ECF48 */
typedef struct {
    u32 r4, r6, r7;
} AttackSavedRegs;

/* aiAttack_strikeFrontPanelsTick_80F1A60 */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands_aiAttack_strikeFrontPanelsTick_80F1A60;

/* aiAttack_strikeFrontPanelsTick_80F1A60 */
typedef struct {
    u32 r0;
    CmpOperands_aiAttack_strikeFrontPanelsTick_80F1A60 flags;
} StrikeTickOutcome;

/* aiAttack_waitAttackDurationStep_80FCC02 */
typedef struct {
    u32 timerValue;   /* value the tick returns */
    u32 cmpLhs;       /* CMP cmpLhs, cmpRhs gives the final C and V */
    u32 cmpRhs;
    u32 nzValue;      /* value that gives the final N and Z */
} StepTimerResult;

/* aiWoodAttackState */
typedef struct {
    u32 stepValue;    /* frames left on the step timer, or the wood element once it expires */
    u32 elementBoost; /* the damage boost on the first frame, else the value passed in */
    u32 cmpLeft;      /* compared against 1: gives C and V of the original */
    u32 nzResult;     /* gives N and Z of the original */
} WoodAttackStep;

/* ai_attackBurrowStep */
typedef struct { u32 first; u32 second; } BurrowStepResult_ai_attackBurrowStep;

/* ai_attackChargeAtTargetPanel */
typedef struct {
    u32 r0;
    u32 nz_flags;   /* sign and zero-ness give the N/Z flags to leave (see nz_value_for_ai_attackChargeAtTargetPanel) */
    u32 r4;
    u32 r6;
    u32 r7;
} ChargeResult;

/* ai_attackCycleRepeatStep */
typedef struct {
    u32 r1;
    u32 r3;
    u32 object_address;
} AttackStepRegs_ai_attackCycleRepeatStep;

/* ai_attackDelayedElementInit */
typedef struct {
    u32 r0;
    u32 flagsLhs;
    u32 flagsRhs;
} DelayedInitResult;

/* ai_attackDespawnAndExit */
typedef struct {
    u32 r0;
    u32 addLhs;   /* operands of an ADD that yields the final N/Z/C/V */
    u32 addRhs;
} DespawnAndExitResult;

/* ai_attackFinishChargeStartDash */
typedef struct {
    u32 result;
    u32 flag_lhs;
    u32 flag_rhs;
} DashFinishResult;

/* ai_attackSetElement4AndWait60 */
typedef struct {
    u32 returnValue;
    u32 nzValue;          /* value whose N/Z match the final N/Z */
    u32 cmpLhs, cmpRhs;   /* a CMP of these yields the final C/V */
} SetElement4WaitResult;

/* ai_attackSpawnLinkedEffectStep_80F1F34 */
typedef struct {
    u32 value;
    bool carry;
    bool overflow;
    u32 x;
    u32 y;
    u32 z;
} LinkedEffectStepResult;

/* ai_attackStepActivateHitbox */
struct attack_step_hitbox_result {
    u32 value;            /* the hitbox frame bit, or the collision data once the hitbox is enabled */
    ObjectSprite *sprite; /* sprite of the current animation frame */
};

/* ai_attackStepDelayedHit */
typedef struct {
    u32 value;    /* boost, remaining time or hit element */
    u32 flag_nz;  /* value that decides the N/Z flags */
    bool carry;
    bool overflow;
} AttackStepResult_ai_attackStepDelayedHit;

/* ai_attackStepSpawnObject3C */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands_ai_attackStepSpawnObject3C;

/* ai_attackStepSpawnObject3C */
typedef struct {
    u32 r0;             /* value left in r0 */
    CmpOperands_ai_attackStepSpawnObject3C flags;  /* operands that give the flags the original leaves behind */
} AttackStepResult_ai_attackStepSpawnObject3C;

/* ai_attackStepUpdate */
typedef struct {
    u32 value;      /* left in r0 */
    u32 nzValue;    /* value whose N/Z flags the step leaves behind */
    bool carry;
    bool overflow;
} AttackStepResult_ai_attackStepUpdate;

/* ai_attackTeleportToPanelStep */
typedef struct {
    u32 panel_delta_y;
    u32 old_panel_y;
} AttackStepResult_ai_attackTeleportToPanelStep;

/* ai_attackTeleportToStrike */
typedef struct {
    u32 value;
    u32 collisionData;
    u32 objectFlags;
    u32 cmpA;
    u32 cmpB;
} StrikeStepResult_ai_attackTeleportToStrike;

/* ai_attackThunderStrikeStep_81070EC */
typedef struct {
    u32 result;
    u32 cmp_lhs;
    u32 cmp_rhs;
} AttackStepResult_sub_81070EC;

/* ai_attackTickDelayTimer_80EC90E */
typedef struct {
    u32 last_value;
    u32 last_address;
} AttackTickResult_ai_attackTickDelayTimer_80EC90E;

/* ai_attackTimedStep */
typedef struct {
    u32 lhs;
    u32 rhs;
} AddFlagOperands_ai_attackTimedStep;

/* ai_attackTimedStep */
typedef struct {
    u32 value;                                       /* value returned to the caller */
    AddFlagOperands_ai_attackTimedStep flags;        /* ADDS operands that reproduce N, Z, C, V */
} AttackStepResult_ai_attackTimedStep;

/* ai_attackWindupTick */
typedef struct {
    u32 value;
    bool carry;
    bool overflow;
} AttackWindupResult;

/* ai_computeDiveDuration */
typedef struct {
    u32 row_or_offset;     /* the panel row compared last, or the offset of the field that holds the duration */
    u32 sync_or_magnitude; /* what the panel sync left, or the size of the duration */
} DiveDurationRegs;

/* ai_damageFlaggedPanelsInFront */
typedef struct {
    u32 r4;   /* saved and restored by the original's push/pop */
    u32 r5;   /* battle object pointer */
    u32 r6;   /* saved and restored by the original's push/pop */
    AIAttackVars *r7;   /* AI attack vars pointer */
} FlaggedPanelRegs;

/* ai_dashAttackChargeTick */
typedef struct {
    u32 timer_or_next_step;
    u32 cmpA;   /* SET_FLAGS_CMP operands that give the C and V flags */
    u32 cmpB;
    bool finished;  /* the charge ended in this frame */
    u32 left_value; /* then what the sweep effect leaves for the caller */
} DashChargeTickResult;
/* battle_spawnSweepPanelEffect */
typedef struct {
    bool swept;
    u32 left_value; /* for the caller: what the sub-step or the effect's spawn leaves */
} SweepPanelResult;

/* ai_dashAttackStep */
typedef struct {
    u32 last_value;
    u32 last_address;
    u32 object;
} DashStepRegs;

/* ai_elementWoodWindupStep */
typedef struct {
    u32 ai_flags;
    u32 ai_data_address;
} ElementWoodWindupResult;

/* ai_freeBattleObjectExtraSlots */
typedef struct {
    bool carry;
    bool overflow;
} FreeExtraSlotsFlags;

/* ai_frontAttackStep */
typedef struct {
    u32 timer_or_next_step;      /* value left in r0 */
    u32 flagA;   /* ADDS operands that set C and V */
    u32 flagB;
} FrontAttackStepResult;

/* ai_pickPanelTwoTilesHorizontal */
typedef struct {
    u32 resultBits;
    u32 panel_y;
} PanelPickResult_ai_pickPanelTwoTilesHorizontal;

/* ai_setCurAnimAndHitElementOnFlag */
typedef struct {
    u32 frameFlagMask;
    ObjectSprite *sprite;
} SetAnimAndHitElementResult;

/* ai_spawnAttackPanelPair */
typedef struct {
    u32 next_spawn_x;
    u32 next_spawn_y;
    u32 r4;
    u32 object;
    u32 r6;
    u32 attack_vars;
} AttackPanelPairResult;

/* ai_stageWoodAttackHit */
typedef struct {
    u32 ai_flags;        /* the delay flag, or the flags left after clearing it; else as passed in */
    u32 ai_data_address; /* AI data of the object if its flags were read, else as passed in */
} StageWoodAttackHitResult;

/* ai_stepRepeatElementPanelAttack */
typedef struct {
    u32 timer_or_hit_element;
    u32 cmp_lhs;
    u32 cmp_rhs;
} AttackStepResult_ai_stepRepeatElementPanelAttack;

/* ai_tenguChooseTurnAction_80F9000 */
typedef struct {
    u32 r1, r3, r5, r8, r9, r10, r11, r12;
} TenguRegs;

/* audio_interpSample_814E7F4 */
typedef struct {
    u32 unk_00;
    u32 Amplitude;
} InterpSampleSound;

/* basicHandleBattleObjectDamage_801156A */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands_basicHandleBattleObjectDamage_801156A;

/* basicHandleBattleObjectDamage_801156A */
typedef struct {
    u32 result;
    u32 kind_or_palette_mask;
    CmpOperands_basicHandleBattleObjectDamage_801156A flags;
} DamageOutcome;

/* battleObjectFindPanelAndWait */
typedef struct {
    u32 return_value;
    u32 cmp_a;
    u32 cmp_b;
} FindPanelAndWaitResult;

/* battleObject_advancePanelXStep_80C6650 */
typedef struct {
    u32 secondary;       /* the panel check's second result, or the cleared header flag */
    u32 battle_object;   /* the object's address, returned as the caller's R5 */
} panel_step_result;

/* battleObject_initAppearOrEntryFromSide_80D2480 */
typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_80D24F0_result;

/* battleObject_initSnakeArmMover_80C9024 */
typedef struct {
    u32 obj;
    u32 r8;
} snake_arm_mover_result;

/* battleObject_initVisualsFromRelatedObject */
typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battleObject_syncVisualStateFromRelatedObject_80B863A_result;

/* battleObject_jumpLandStep_8017768 */
typedef struct {
    u32 flagLhs, flagRhs; /* operands of an addition that yields the final C and V */
} JumpLandResult;

/* battleObject_kind0x16SnakearmStep_80C6C6A */
typedef struct {
    u32 r1;
    u32 object;   /* the object pointer as the last callee left it */
    u32 r4;   /* entry value, restored after the spawn call */
    u32 r6;   /* entry value, restored after the spawn call */
} SnakearmStepResult;

/* battleObject_riseAndDestroyStep_80BA5F6 */
typedef struct {
    u32 r0;             /* also the value N and Z are set from */
    u32 r1;
    u32 cmpLeft;        /* a compare of these two yields the final C and V */
    u32 cmpRight;
} ExitRiseResult;

/* battleObject_runBeastSpFunction_8136DE0 */
typedef struct { u32 r8, r9; Rec_beastsp_dispatchHandler_81356D4_result_r10 *r10; u32 r11, r12; } call_beastsp_dispatchHandler_81356D4_result;

/* battleObject_runDimAttackStep_80C1CC4 */
typedef struct {
    u32 r0;
    u32 nz_value;
    u32 cmp_a;
    u32 cmp_b;
} DimAttackResult;

/* battleObject_setupBeastSprite */
typedef struct { u32 r2; } call_battleObject_updateSpriteAndMaybeReloadAnim_80A827C_result;

/* battleObject_snakeArmUpdate_80C552A */
typedef struct {
    u32 next_collision_accumulator;
    u32 object;
} snake_arm_result;

/* battleObject_spawnOnRelatedDefeat_80C1182 */
typedef struct {
    u32 lhs;
    u32 rhs;
} FlagCompare_sub_80C1182;

/* battleObject_spawnOnRelatedDefeat_80C1182 */
typedef struct {
    u32 related_hp;
    FlagCompare_sub_80C1182 flags;
} LinkedSpawnResult_sub_80C1182;

/* battleObject_spawnPanelEffects_801BD3C */
typedef struct {
    u32 panelY;
    u32 effectOrRequired;
    u32 specOrForbidden;
} PanelEffectsResult;

/* battleObject_stepAnimAndQueueOam_8131480 */
typedef struct { u32 a, b; } AddOperands_battleObject_stepAnimAndQueueOam_8131480;

/* battleObject_stepAnimAndQueueOam_8131480 */
typedef struct {
    AddOperands_battleObject_stepAnimAndQueueOam_8131480 cv;
} StepAnimResult;

/* battleObject_tickBeepCountdownStep_80E4BD4 */
typedef struct {
    u32 r0;
    u32 cmpLhs; /* CMP(cmpLhs, cmpRhs) sets the C and V flags the original leaves */
    u32 cmpRhs;
} BeepStepResult;

/* battleObject_updateSpriteGfxForAll_8046854 */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12;
} SavedRegs_battleObject_updateSpriteGfxForAll_8046854;

/* battleObject_validateScriptPointer_814E0B6 */
typedef struct {
    u32 script;       /* the script value, or 0 if rejected */
    u32 region;       /* address region; the Z and N flags reflect it */
    u32 cmpLhs;       /* compare operands that yield the final C and V flags */
    u32 cmpRhs;
} ScriptPointerCheck;

/* battleObject_waitFramesThenNextAction_80B989C */
typedef struct {
    u32 frames_left;  /* wait countdown value to report */
    u32 extra_out;    /* phase set on the first frame, otherwise the incoming value */
    u32 addLhs;       /* ADDS operands that reproduce the final C and V flags */
    u32 addRhs;
} WaitResult_sub_80B989C;

/* battleObject_waitFramesThenNextAction_80C1BC8 */
typedef struct {
    u32 value;
    u32 flag_lhs;
    u32 flag_rhs;
} WaitResult_sub_80C1BC8;

/* battle_EndObjectCurrentAnim_80C44D2 */
typedef struct {
    u32 nzValue;    /* a value whose N/Z flags match the original's */
    bool carry;
    bool overflow;
} EndAnimFlags;

/* battle_IsBattleEnding_800A97A */
typedef struct {
    u32 is_ending;               /* 1 when the battle is ending, else 0 */
    u32 flag_or_phase;           /* flag mask when not ending, battle phase when checked */
    u32 state_address;           /* battle state address when checked, else the caller's value */
} BattleEndingCheck;

/* battle_advanceInputSequenceMatch_8012792 */
typedef struct {
    u32 slot;
    u32 progress;           /* byte offset reached in the last sequence examined */
    const u8 *sequence;     /* the last sequence examined */
    u32 entry;              /* last entry read from that sequence */
} SequenceMatch;

/* battle_aiPickMovePanels_80CAC82 */
typedef struct { u32 first_column, first_row, second_column, second_row, r7; } Out5;

/* battle_aiRunMeleeAttack */
typedef struct {
    u32 last_value;        /* an address or the row past the last one struck */
    u32 height_or_element; /* height of the swing effect, or the element of the hit region */
} MeleeRegs;

/* battle_ai_dispatchQueuedAttacks_8017BC0 */
typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} DispatchRegs;

/* battle_applyAIVersionBarrier */
typedef struct {
    u32 cmp_a;
    u32 cmp_b;
} CmpOperands_battle_applyAIVersionBarrier;

/* battle_applyAIVersionBarrier */
typedef struct {
    u32 r4, r5, r6, r7;
    CmpOperands_battle_applyAIVersionBarrier flags;
} AIBarrierResult;

/* battle_breakFrontPanelsWaitPhase */
typedef struct {
    u32 resultValue;        /* value the action returns; N/Z follow it */
    u32 cmpLeft, cmpRight;  /* a CMP of these gives the final C and V flags */
} BreakPanelsWaitResult;

/* battle_calcCustGaugeRamp */
typedef struct {
    u32 value;
    u32 leftover;
    u32 flagLhs;
    u32 flagRhs;
} CustGaugeRampResult;

/* battle_checkSpawnCellCost */
typedef struct {
    u8 pad_00[0x18];
    u32 CostWord;
    u16 Flags;
    u8 pad_1E[2];
} SpawnCellRecord;

/* battle_checkSpawnCellCost */
typedef struct {
    u32 unsatisfied;    /* CHECK_* bits still set */
    u32 threshold;      /* the cell's cost, 0 for a disabled cell */
} SpawnCostCheck;

/* battle_collectUnassignedKeyPresses */
typedef struct {
    u32 r4, r5, r6, r7;
} CallerRegs_battle_collectUnassignedKeyPresses;

/* battle_colorShaderFadePhase */
typedef struct {
    u32 value;          /* the grey shader color, or the new phase once the fade is over */
    u32 detail;         /* shader intensity, or the flag set by the sound path, else the value passed in */
    u32 sprite_block;   /* address of the sprite block the shader callee worked on */
    u32 nz_value;       /* its sign and zeroness give the final N/Z */
    u32 sprite_offset;  /* C/V come from adding this... */
    u32 object_address; /* ...to this */
} ColorShaderFadeStep;

/* battle_countActorsWithParamAt0x68_810A534 */
typedef struct { u32 r0, r1, r3, r4; BattleObject *r5; u32 r6; AIAttackVars *r7; } call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result_battle_countActorsWithParamAt0x68_810A534;

/* battle_countdownPhaseHandler */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flagLeft;   /* operands of the CMP that sets the exit flags */
    u32 flagRight;
} CountdownResult_battle_countdownPhaseHandler;

/* battle_delayPhaseWait */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flagValue;   /* value the final negative/zero flags come from */
    u32 addLhs;      /* operands of an addition that yields the final carry/overflow flags */
    u32 addRhs;
} DelayPhaseResult;

/* battle_delayedElementSpawn */
typedef struct {
    u32 out1;
    u32 out2;
    u32 out3;
} SpawnLeftovers_battle_delayedElementSpawn;

/* battle_earthquakeAttackUpdate */
typedef struct {
    u32 carry_a;
    u32 carry_b;
} EarthquakeResult;

/* battle_enemyDashMoveUpdate */
typedef struct {
    u32 r0;
    u32 signZero;       /* value whose sign/zero bits are the final N/Z */
    u32 cmpLhs, cmpRhs; /* compare whose carry/overflow are the final C/V */
} DashMoveResult;

/* battle_fallingObjectLandSpawnRegion */
typedef struct {
    u32 r0, r1;
    u32 nz_value;
    u32 cmp_a, cmp_b;
} FallingObjectResult;

/* battle_findPanelInAllianceDir */
typedef struct {
    u32 column;
    u32 row;
    u32 requiredFlags;
    u32 forbiddenFlags;
    u32 step;
} PanelSearchResult_battle_findPanelInAllianceDir;

/* battle_getHalfMaxHPofTarget */
typedef struct {
    u32 r0, r1, r2;   /* values for R0..R2 */
    u32 r3;           /* value for R3 when r3_keep is 0 */
    u32 r3_keep;      /* all ones: R3 stays as battle_findPlayer left it */
    u32 nz_value;     /* N and Z are set from this value */
    u32 add_a, add_b; /* ADDS pair that sets C and V */
} HalfMaxHPResult;

/* battle_getHitSlideDelta */
typedef struct {
    u32 dx;          /* first table byte times the direction */
    u32 dy;          /* second table byte, sign-extended */
    u32 param;       /* third table byte */
    u32 direction;   /* +1 or -1, or 0 when there is no slide */
} HitSlide;

/* battle_getMissingHpCapped */
typedef struct {
    u32 missingHp;        /* at most the cap; 0 if there is no player object */
    bool carry;
    bool overflow;
} MissingHpResult;

/* battle_getNaviCustStyleStatBoostFromChip_800F09E */
typedef struct {
    u32 boost;      /* boost byte, or the query's r6 when no boost applies */
    u32 stat_slot;  /* 0xC..0x12 when a chip grants a slot, else 0 */
} NaviStatBoost;

/* battle_getPlayerHpMod100 */
typedef struct {
    u32 hpMod100;
    /* Addends that reproduce the carry and overflow flags. */
    u32 flagA, flagB;
} PlayerHpMod100;

/* battle_getRandomPanelNearEnemySafe */
typedef struct { u32 r0, r1, r2, r3; } call_battle_getRandomPanelNearEnemy_result;

/* battle_handleCollisionCrouchSlideReset_801A45C */
typedef struct {
    u32 saved_r4;
    u32 saved_r6;
} counter_hit_result_t;

/* battle_incrementAllianceStatOnCollisionHit_801A6B4 */
typedef struct {
    u32 r6;
    u32 r7;
} AllianceStatHitResult;

/* battle_initAIChipQueueList */
typedef struct {
    u8 Owner;
    u8 Index;
    u16 Data;
} AiChipQueueEntry;

/* battle_initShadowlessObject */
typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_80C6E50_result;

/* battle_initVariantJumpMotion */
typedef struct {
    u32 speed;     /* the variant's jump speed, left in r2 */
    bool noFrames; /* the jump takes zero whole frames */
} JumpMotion;

/* battle_loadPlayerEmotionStatusGfx_802A088 */
typedef struct {
    u32 r4, r5, r6;
} KeptRegs_sub_802A088;

/* battle_lookupRankedChipValue_8010AE4 */
typedef struct {
    u32 value;      /* table entry for the chip at its current rank */
    u32 threshold;  /* last rank threshold compared (left in r3) */
} RankedChipValue;

/* battle_mirrorTimerStateUpdate */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;
    u32 cmpLhs, cmpRhs;
} MirrorTimerResult;

/* battle_objMoveToPanelPhase */
typedef struct {
    u32 r0;           /* value left in r0; N and Z follow it */
    u32 addA, addB;   /* an addition that reproduces the final C and V flags */
} MovePhaseResult;

/* battle_objPhaseWait30FramesThenAction18 */
struct WaitResult_battle_objPhaseWait30FramesThenAction18 {
    u32 value;
    u32 cmpLeft;
    u32 cmpRight;
};

/* One entry of the scripts that spawn navi objects (battle_phaseFollowScriptedPanelPath, battle_stepObjectSpawnScript). */
enum { NAVI_SCRIPT_END = 0xFF /* Navi of the entry after the last */ };
typedef struct {
    u8 Navi;          /* navi number, Param1 of the object */
    u8 SecondParam;
    u8 ThirdParam;
    u8 Half;          /* which half of the field the navi goes to */
    u8 Element;
} NaviScriptEntry;

/* battleObject_spawnType3AndLink_8003374 */
typedef struct {
    BattleObject *object;   /* the new object, or NULL */
    u32 z_or_pool_end;      /* the Z coordinate; with no free slot the end of the object pool */
} AppendedBattleObject;

/* battle_allocChildObject_80C9184 */
typedef struct {
    u32 alliance_or_panel_x;   /* the source's side and direction; the panel X when nothing was spawned */
    u32 z_or_pool_end;
} ChildSpawnLeftovers;

/* spawnSandwormObject_80DEC84 */
typedef struct {
    u32 panel_x_or_zero;     /* panel X if no object was spawned, else 0 */
    u32 element_or_alliance; /* element if no object was spawned, else the parent's alliance/flip */
} SandwormSpawn;

/* The sprite of an effect object (battle_objectInitAction_80E0568). */
typedef struct {
    u8 Category;
    u8 Index;
    u8 Animation;
    u8 Palette;
} EffectSpriteEntry;

/* One entry of the timings of a repeating panel highlight (object_initWithParamTable). */
typedef struct {
    u8 StartDelay;
    u8 SecondParam;
    u8 ThirdParam;
    u8 FourthParam;
} PanelHighlightTiming;

/* object_findMatchingPanelRunEnd */
typedef struct {
    u32 column;     /* column where the run ends, or 0 if the first panel is blocked */
    u32 last_check; /* the last panel lookup's range-checked index, or the run flag of the last panel whose flag was
                     * compared */
} RunEndResult;

/* pick_random_side_panel() */
typedef struct {
    u32 column; /* 0: no panel fits */
    u32 row;
    u32 roll;   /* the random number divided by the number of panels to choose from */
} SidePanelPick;

/* battle_claimStatusSlotAndSetCollision_80FE958 */
typedef struct {
    u32 self_damage;   /* low halfword of the disabler */
    u32 disabler_high; /* high halfword of the disabler */
    CollisionData *collision;
} collision_setup_result_sub_80FE958;

/* object_initDefaults */
typedef struct {
    u32 self_damage;   /* low halfword of the damage/stamina counter disabler */
    u32 disabler_high; /* high halfword of the same word */
    CollisionData *collision;
} init_defaults_result;

/* ROM address that the collision update of init_object_combat_state() leaves behind */
enum { COLLISION_UPDATE_LEFTOVER_ADDRESS = 0x08019C7C };

/* battle_objectCheckRelatedDefeatThenRefresh_80C1094 */
typedef struct {
    RelatedSpawnResult status;   /* render state and the value giving its N/Z flags */
    u32 list_head_or_blind_flag; /* spawn's list head if nothing was refreshed, else the render's alliance or blind bit */
    u32 z_or_offset;             /* spawn's Z or pool end if nothing was refreshed, else the attach's Z or offset */
} RelatedRefresh;

/* The random panel pickers: a panel (column 0: none) and the value the original leaves beside it, which is the
 * quotient of the draw, the last panel index looked at, or the excluding flags */
typedef struct {
    u32 column;
    u32 row;
    u32 last_value;
} PickedPanelWithValue;
enum {
    PANEL_PICK_LIST_SIZE = 0x18, /* room for every panel of the field, one byte each */
    PANEL_PICK_COLUMNS = 6,
    PANEL_PICK_ROWS = 3
};

/* A panel, or the step to one */
typedef struct {
    s8 column;
    s8 row;
} PanelDelta;

/* Bytes of the attack parameter of ai_pickAttackPanelTargets; the first one is the target's own panel */
enum { ATTACK_TARGET_MIDDLE_ROW = 1, ATTACK_TARGET_OUTER_ROW = 2 };

/* object_getPanelsIgnoreRowFiltered */
typedef struct {
    u32 count;
    u32 row;
} PanelScanResult_object_getPanelsIgnoreRowFiltered;

/* battle_getRandomPanelNearEnemy */
typedef struct {
    u32 panel_x;              /* picked column, 0 when there is none */
    u32 panel_y;              /* picked row; other values when there is none */
    u32 list_end_or_quotient; /* search slot count, end of the enemy list, or |quotient| of the random draw */
} NearEnemyPanelPick;

/* Objects spawned with the address of their parent's state byte (battle_spawnLinkedObject4C and its twin) */
enum { LINKED_OBJECT_4C = 0x4C, LINKED_OBJECT_4D = 0x4D };
typedef struct {
    BattleObject *object; /* NULL: nothing was spawned */
    u32 slot_map_or_flag; /* what the original leaves beside it */
} StateByteChildSpawn;

/* Spawning attack steps: what they leave (battle_aiAttackHandlerDispatch_80EBF10) */
typedef struct {
    u32 firstLeftover;
    u32 secondLeftover;
} ChargedSpawnerResult;
typedef struct {
    u32 collisionAddress; /* collision data of the flagged object */
    u32 spawnZ;           /* Z value as the spawn leaves it */
} GenericSpawnResult;

/* The battle state's list of objects */
typedef struct {
    u8 pad_00[oBattleState_BattleObjectList];
    BattleObject *Objects[8];
} BattleObjectListState;

/* Room for the actors of one side in a search (object_getEnemyByNameRange) */
enum { ACTORS_SEARCHED_PER_SIDE = 4 };

/* Small results of the AI attack parts (asm31) */
typedef struct {
    u32 first;
    u32 second;
    u32 third;
} ThreeIndices;
typedef struct {
    u32 pair;    /* first table's value in the low half, second table's in the high half */
    u32 ai_data; /* AI data pointer as the second lookup returns it */
} AiParamPairResult;
typedef struct {
    u32 elementOrAlliance; /* element; the alliance and facing once set up */
    BattleObject *parent;  /* the parent object, unchanged */
} SpawnLinkedResult;
typedef struct {
    u8 duration[4];
    u8 boost[4];
    u8 cycle_timer[4];
} AiAttackStatTable;

/* An entry of the attack pattern table of ai_spawnAttackPanelPair */
typedef struct {
    u8 column;
    u8 row;
    u8 param;
} AttackPanelEntry;

/* Results of spawns in asm31 */
typedef struct {
    u32 second_value;              /* the setup's second value, or panel_x if the spawn failed */
    u32 third_value;               /* the setup's third value, or panel_y if the spawn failed */
    u32 fourth_value;              /* the setup's fourth value, or the spawn's last one if it failed */
    u32 flag_value;                /* decides N and Z */
    bool spawned;                  /* false also clears C and V */
    BattleObject *alliance_source; /* handed back unchanged */
} LaserObjectSpawnResult;
typedef struct {
    u32 panelXOrFlagBit;
    u32 panelYOrFlags;
    u32 elementOrAlliance;
} ChildSpawnValues80D5C00;

/* The panel on which each side's laser starts (ai_fireLaserAttackAtOpponent_80F8540) */
typedef struct {
    u8 column;
    u8 row;
} LaserStartPanel;

/* The flags that a target row's panel must have and must not have (aiAttack_spawnObjectsOnTargetRows_8100106) */
typedef struct {
    u32 set_flags;
    u32 clear_flags;
} TargetRowFilter;

/* What a custom object's spawner hands it (battle_initCustomObject_80CD91E) */
typedef struct {
    u8 animation;
    u8 pad_01;
    u16 hp;
    u8 pad_04[2];
    u8 self_collision;
    u8 target_collision;
} CustomObjectParams;

/* Where the original spawns an attack object before the object places itself */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} SpawnPosition;

/* What a chip attack's searched panel spawn is made with; params 0 if nothing was spawned
 * (aiAttack_spawnC2AtSearchedPanelAndWait_80EE996) */
typedef struct {
    u32 params;
    u32 damage;
} SearchedPanelSpawn;

/* tables of the attack parts (asm31) */
#define multishot_boosts byte_80EC1BC   /* boost by the number of shots left (ai_windupThenMultishotStep_80EC11C) */
#define custom_object_panel_filters ((const u32 *)(uintptr_t)A_byte_80CDAC8)   /* panel flags by alliance (battle_initCustomObject_80CD91E) */
#define target_row_filter ((const TargetRowFilter *)(uintptr_t)A_dword_810013C)   /* (aiAttack_spawnObjectsOnTargetRows_8100106) */
#define laser_start_panels ((const LaserStartPanel *)(uintptr_t)A_byte_80F8578)   /* by alliance (ai_fireLaserAttackAtOpponent_80F8540) */
#define attack_panel_pairs ((const AttackPanelEntry *)(uintptr_t)A_byte_80F7478)   /* two entries for each pattern (ai_spawnAttackPanelPair) */
#define falzar_attack_stats ((AiAttackStatTable *)(uintptr_t)A_byte_8105708)   /* attack stats by difficulty tier (battle_getAiAttackStats) */
#define dive_man_extra_damage ((u16 (*)[4])(uintptr_t)A_byte_80FE044)   /* the same for the extra damage */
#define dive_man_damage ((u16 (*)[4])(uintptr_t)A_byte_80FE020)   /* damage by attack and AI version (battle_setAIAttackDamage_80FDFE4) */
#define attack_cycle_attacks ((const u8 *)(uintptr_t)A_byte_810A6BA)   /* attack pattern (the same) */
#define attack_cycle_turns ((const u8 *)(uintptr_t)A_byte_810A6B8)   /* turn pattern (ai_actorStepTryAttackOrScript) */
#define key_item_trap_handlers ((const u32 *)(uintptr_t)A_off_8109DE4)   /* handlers by step (aiAttackDispatch_8109DD2) */
#define spawning_attack_handlers ((const u32 *)(uintptr_t)A_off_80EBF24)   /* handlers by kind (battle_aiAttackHandlerDispatch_80EBF10) */
#define shared_target_lists ((const s8 *const *)(uintptr_t)A_off_811259C)   /* candidate panel lists (ai_pickTargetObjectFromRow) */
#define row_target_lists ((const s8 *const *)(uintptr_t)A_off_8112584)   /* candidate panel lists (ai_pickTargetObjectFromRow) */
#define row_target_filters ((const u32 *)(uintptr_t)A_byte_81125E0)   /* panel flags by alliance (ai_pickTargetObjectFromRow) */
#define beside_target_panel_filters ((const u32 *)(uintptr_t)A_byte_80FE6B8)   /* panel flags by alliance (nav_pickAdjacentPanel_80FE5EE) */
#define aim_fixed_panels ((const PanelDelta *)(uintptr_t)A_byte_80CEE1C)   /* four panels that are always listed (ai_pickRandomPanelTarget) */
#define near_enemy_panel_filters ((const u32 *)(uintptr_t)A_byte_810AE08)   /* panel flags by alliance (battle_getRandomPanelNearEnemy) */
#define back_column_spawn_filter ((const PanelParamPair *)(uintptr_t)A_dword_8101188)   /* panel flags (sub_810112C) */
#define away_panel_filters ((const u32 *)(uintptr_t)A_byte_8102C90)   /* panel flags by alliance (object_pickRandomPanelByAttr) */
#define collect_panel_filters ((const u32 *)(uintptr_t)A_byte_8102E4C)   /* panel flags by alliance (object_collectFilteredPanels) */
#define home_panels ((const PanelDelta *)(uintptr_t)A_dword_80F82AC)   /* middle panel of each side (battle_pickPanel_80F8256) */
#define adjacent_panel_offsets ((const PanelDelta *)(uintptr_t)A_byte_80FE6AC)   /* the four panels next to one (the same) */
#define three_panel_attack_filters ((const u32 *)(uintptr_t)A_byte_8108DE0)   /* panel flags by alliance (ai_pickAttackPanelTargets) */
#define piranha_panel_filters ((const u32 *)(uintptr_t)A_byte_810A7D0)   /* panel flags by alliance (aiPiranha_pickRandomValidPanel_810A724) */
#define strike_other_panel_filters ((const u32 *)(uintptr_t)A_byte_8106580)   /* panel flags by alliance, for any other panel (the same) */
#define strike_target_panel_filters ((const u32 *)(uintptr_t)A_byte_810656C)   /* panel flags by alliance, for the target's panel (aiAttack_pickRandomTargetPanel_81064F4) */
#define strike_stop_filters ((const u32 *)(uintptr_t)A_byte_80F9B3C)   /* required and forbidden panel flags by alliance (ai_getStrikeColumnDepth) */
#define swordy_neighbour_offsets ((const s8 *)(uintptr_t)A_byte_810B6D4)   /* column and row steps to the panels around (ai_pickPanelByTeamFlag) */
#define panel_highlight_timings ((const PanelHighlightTiming *)(uintptr_t)A_byte_80E4334)   /* by Param1 (object_initWithParamTable) */
#define sandworm_panel_filters ((const u32 *)(uintptr_t)A_byte_80DEE44)   /* required and forbidden panel flags by alliance (sandwormAttack_80DEDE0) */
#define side_columns_front_to_back ((const u8 *)(uintptr_t)A_byte_80C7764)   /* three columns for each alliance (battle_spawnOnRandomPanelInRow_80C76B8; byte_80C78D4 is a copy) */
#define effect_sprites ((const EffectSpriteEntry *)(uintptr_t)A_byte_80E0398)   /* by Param1 (battle_objectInitAction_80E0568) */
#define panel_strike_region_params ((const u32 *)(uintptr_t)A_byte_80CDD30)   /* collision region parameters by alliance (battleObject_panelStrikeFlipAndImpact_80CDCBC) */
#define region_panel_flags ((const u32 *)(uintptr_t)A_byte_80B94AC)   /* required panel flags by variant and alliance (battle_applyElementToPanelRegion) */
#define navi_enter_phase_handlers ((const u32 *)(uintptr_t)A_off_80BEA64)   /* battleObject_dispatchCurPhaseHandler_80BEA50 */
#define navi_spawn_script_other_version ((const NaviScriptEntry *)(uintptr_t)A_byte_80BE9F3)   /* the same in the other game version */
#define navi_spawn_script ((const NaviScriptEntry *)(uintptr_t)A_byte_80BE9D8)   /* battle_stepObjectSpawnScript */
#define navi_path_script_other_version ((const NaviScriptEntry *)(uintptr_t)A_byte_80BE936)   /* the same in the other game version */
#define navi_path_script ((const NaviScriptEntry *)(uintptr_t)A_byte_80BE91C)   /* battle_phaseFollowScriptedPanelPath */
#define bass_target_panel_filters ((const PanelParamArgs *)(uintptr_t)A_alliancePanelParams_enemyPanel_allyPanel_80C3C90)   /* the flags of an opposing panel, by alliance (Bass chip) */
#define forward_column_filters ((const u32 *)(uintptr_t)A_byte_80B8494)   /* required and forbidden panel flags by alliance (battle_findPanelColumnForward) */
#define nearest_column_filters ((const PanelParamArgs *)(uintptr_t)A_byte_80BA228)   /* required and forbidden panel flags by alliance (battle_findNearestColumnInFront) */

/* battle_objTimedWaitHandler */
typedef struct {
    u32 r0;
    u32 r1;
} TimedWaitResult;

/* battle_objectCountdownThenDestroyState */
typedef struct {
    u32 value;        /* main result */
    bool carry;
    bool overflow;
} CountdownResult_battle_objectCountdownThenDestroyState;

/* battle_objectDelayActionStep */
typedef struct {
    u32 remainingFrames;
    u32 phaseResult;
    u32 cmpLhs;
    u32 cmpRhs;
    u32 nzValue;
} DelayStepResult;

/* battle_objectDelayStep */
typedef struct {
    u32 value;
    u32 cmpLhs;
    u32 cmpRhs;
} DelayStepResult_battle_objectDelayStep;

/* battle_objectDespawnTimerHandler */
typedef struct {
    u32 timerAfter;   /* timer value left by this call: the full wait when the despawn starts, else the count after the tick */
    u32 auxValue;     /* the despawn animation when the despawn starts, the collision data pointer when it expires, else the second argument */
    bool countedDown; /* true if the timer was ticked */
    u32 timerBefore;  /* timer value before the tick */
} DespawnResult;

/* battle_objectHandleDestroy */
typedef struct {
    u32 r0, r1, r7;     /* registers left for the caller */
    u32 cmp_a, cmp_b;   /* compare that yields the final C and V flags */
    u32 nz_value;       /* value that yields the final N and Z flags */
} DestroyResult_battle_objectHandleDestroy;

/* battle_objectPlayAnimAndWaitAction10 */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
} AnimWaitResult;

/* battle_objectWaitTimer */
typedef struct {
    u32 armed_phase;
    u32 cmpA;
    u32 cmpB;
} WaitTimerResult_battle_objectWaitTimer;

/* battle_phaseChargeSpawnAttack */
typedef struct {
    u32 r0;
    u32 nz_value;
    u32 cmp_a;
    u32 cmp_b;
} ChargeSpawnResult;

/* battle_phaseTimerCountdownHandler */
typedef struct {
    u32 nz_value;
    u32 add_a;
    u32 add_b;
} PhaseTimerFlags;

/* battle_phaseWait10framesThenSetPhase8 */
typedef struct {
    u32 lastValue;       /* last value handled; N and Z follow it */
    u32 flagAddLhs;      /* an addition of these two yields the final C and V */
    u32 flagAddRhs;
} PhaseWaitResult;

/* battle_phaseWaitFlagFrameThenSfx */
typedef struct {
    u32 returnValue;   /* value returned to the caller */
    u32 outFlags;      /* flag word passed back to the caller */
    u32 objectAddr;    /* the battle object, returned to the caller */
    u32 nzValue;
    u32 cmpLeft;
    u32 cmpRight;
} FlagFramePhaseResult;

/* battle_phaseWaitTimerHandler */
typedef struct {
    /* frames left on the wait timer, 0 once the wait has ended */
    u32 framesLeft;
    /* operands of an addition that leaves the wanted C and V flags */
    u32 flagLhs;
    u32 flagRhs;
} WaitTimerResult_battle_phaseWaitTimerHandler;

/* battle_pickRandomAllianceFilteredPanel_8015C48 */
typedef struct {
    u32 x;
    u32 y;
    /* operands of an addition that yields the original's final N, Z, C and V flags */
    u32 flagsLhs;
    u32 flagsRhs;
    u32 third_left; /* size of the random number's quotient, or the forbidden flags without a pick */
} PickedPanel_sub_8015C48;

/* battle_queueAnimatedOamEntry */
typedef struct {
    u32 queue_result;
    bool carry, overflow; /* C and V of the last step */
} AnimOamResult;

/* battle_queueEmotionSpriteRequestBit_802937A */
typedef struct {
    u32 first, second, third, fourth, fifth;
    S20364C0 *actor_addr;
} caller_values;

/* battle_randFilteredPanelXY */
typedef struct {
    u32 x, y;         /* the panel; x is 0 when there is none */
    u32 search_value; /* what the last search or the random pick leaves for the caller of a panel choice */
} RandFilteredPanelResult;

/* battle_recoverToPanelPhase */
typedef struct {
    u32 nzTest;
    bool v;
} RecoverResult;

/* battle_renderChipPackScreenTilemap */
typedef struct {
    u32 r4, r5, r6, r7;
} SavedRegs_battle_renderChipPackScreenTilemap;

/* battle_repeatSpawnPanelAhead_80BAD34 */
typedef struct {
    u32 value;
    u32 cmp_left;
    u32 cmp_right;
} StepPhaseResult;

/* battle_runObjectDestroy */
typedef struct {
    u32 nzValue;
    bool carry, overflow;
} DestroyFlags_battle_runObjectDestroy;

/* battle_setupBackgroundGfx */
typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result;

/* battle_slideToOwnPanelPhase */
typedef struct {
    u32 r0;
    u32 flag_value;
    u32 cmp_lhs;
    u32 cmp_rhs;
} SlidePhaseResult;

/* battle_slideToPanelAction */
typedef struct {
    u32 r0;
    u32 flagsValue;
    u32 addendA, addendB;
} SlideResult_battle_slideToPanelAction;

/* battle_slideXComputeVelocity_80D6424 */
typedef struct {
    u32 velocityX;  /* speed, signed towards the target column */
    u32 frames;     /* time needed to cover the distance at that speed */
} PanelMoveX;

/* battle_spawnAnimFrameEffect */
typedef struct {
    u32 result_value;   /* frame parameters word, or the new phase */
    u32 flag_value;     /* value the N/Z flags reflect on return */
    bool carry;
    bool overflow;
} FrameEffectResult;

/* battle_spawnDebrisBurst */
typedef struct { u32 x; u32 z; } DebrisVelocity;

/* battle_spawnHitEffectAtArm_801A42E */
typedef struct {
    u32 r4; BattleObject *r5; u32 r6, r7;
} HitEffectRegs;

/* battle_spawnSceneEStructRecords_812EDE4 */
typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnSceneEStructRecords_812EDE4;

/* battle_spawnSweepPanelEffect */
typedef struct {
    u32 a;
    u32 b;
} CmpPair_battle_spawnSweepPanelEffect;

/* battle_spawnSweepPanelEffect */
typedef struct {
    u32 r0;
    CmpPair_battle_spawnSweepPanelEffect flags;
} SweepResult;

/* battle_startEdgeDash */
typedef struct {
    u32 duration;        /* frames the dash lasts (BIOS Div quotient) */
    u32 travel_distance; /* distance to the edge; the original's flags come from this */
} EdgeDash;

/* battle_state4EventWaitHandler */
typedef struct {
    u32 value;       /* frames left, or the value the step stored last */
    u32 event_count; /* the events found pending, or the caller's value when they were not looked at */
    u32 timer;       /* the countdown before this frame, if it ticked */
    bool ticked;
} EventWaitResult;

/* battle_stepVerticalPanelAttackWindup */
typedef struct {
    u32 value;              /* left in the result register; N and Z also follow it */
    u32 callee_result;      /* the callee's first output, left in the result register */
    u32 addend_a, addend_b; /* an addition that produces the final C and V flags */
} WindupResult_battle_stepVerticalPanelAttackWindup;

/* battle_stepWaitAnimThenAdvance */
typedef struct {
    u32 timer_now;      /* the object's timer after this step */
    u32 phase_or_arg;   /* the phase on the first frame, else the caller's value unchanged */
    u32 cmp_a;
    u32 cmp_b;
    u32 nz_value;
} WaitAnimResult;

/* battle_submenuTickInput_8129B34 */
typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
} SubmenuRegs;

/* battle_syncEffectSlotBetweenBuffers_802C9EA */
typedef struct {
    u32 r1, r6, r7;
    u32 flags_a, flags_b;
} SyncResult;

/* battle_updateBombFallLanding */
typedef struct {
    u32 r0, r1;
    u32 cmp_a, cmp_b;
    u32 result_value;
} BombFallResult;

/* battle_waitMarkedFrameThenAdvance */
typedef struct {
    u32 value;              /* first output: attribute byte, or the countdown value */
    u32 secondary;          /* second output: the marked bit, or the value passed in */
    u32 flagValue;          /* value that decides the N and Z flags */
    u32 carryLhs, carryRhs; /* an addition that produces the final C and V flags */
} WaitFrameResult_battle_waitMarkedFrameThenAdvance;

/* bgTileIdBlit_8001890 */
typedef struct {
    u32 col_reset;   /* always 0 after the row loop */
    u32 src_end;     /* source pointer after the last copy */
} BgCopyResult;

/* bg_CopyTileBlock2At2_6_8x12_81245BC */
typedef struct {
    u32 r4;
    SubMenu *r5;
} CallerValues_bg_CopyTileBlock2At2_6_8x12_81245BC;

/* camera_init_802FF4C */
typedef struct {
    GameState *game_state; u32 r6, r7, r8, r9, r12;
} CameraSavedRegisters;

/* chatbox_8040DBC */
typedef struct {
    u32 saved_a, saved_b, saved_c, saved_d, saved_e; Chatbox *saved_f;
} ChatboxCallerRegs;

/* chatbox_804231C */
typedef struct {
    u32 cursor;      /* script cursor after this command */
    u32 tick_result; /* value handed back by the music state routine */
} ChatboxMusicOffResult;

/* chatbox_804252C */
struct HpCommandResult {
    u32 navi;           /* current PET navi */
    u32 hp_amount;      /* HP amount read from the command */
};

/* chatbox_centerTextX */
struct chatbox_center_text_result {
    u32 handled;
    u32 entry_step;
    u32 x;
    const Rec_chatbox_center_text_x_text_script_ptr *next_command;
};

/* chatbox_copyRecordPairAndAdvance_80428FC */
typedef struct {
    u32 result;
    u32 cursor;
} CopyStep;

/* chatbox_initFromScriptEntry_80428C0 */
typedef struct {
    u32 status;
    u32 columnOffset;
    u32 cursorColumn;
    u32 entrySize;
} ChatboxInitResult;

/* chatbox_placeCenteredTextRun_804293C */
typedef struct {
    u32 result;         /* always 1 (command consumed) */
    u32 nextDrawPos;    /* new draw position of the chatbox */
    u32 alignedOffset;  /* start offset scaled to a multiple of 8 */
    u32 nextCharX;      /* start X plus the current character index */
} ChatboxPlaceText;

/* chatbox_runScriptAndSetWhiteDot803FE74 */
typedef struct {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued;
    CopyByEightWordsResult copied;
    bool overflow;
} WhiteDotLoadResult;

/* chatbox_scriptWaitPlayerFrameStep_8041F1C */
typedef struct {
    u32 anim_index;
    ObjectSprite *sprite;
} PlayerFrameInfo;

/* chatbox_setChoiceCursorGeometry */
typedef struct {
    u32 continueScript;  /* always 1 */
    u32 height;          /* height16 read from the table entry */
    u32 entryOffset;     /* table entry byte offset (source * 8) */
    u32 commandLength;   /* bytes to advance the script by */
} ChoiceCursorResult;

/* checkCoordinateTrigger_8031a7a */
typedef struct {
    u32 id;      /* trigger that fired, or 0 if none (or its event flag is clear) */
    u32 result;  /* what the trigger's shape test returned */
    u32 type;    /* the trigger's shape type */
} CoordinateTrigger;

/* chipTraderRollReward */
typedef struct {
    u32 chip_id, chip_code; /* the reward, as left by the final reward routine */
} ChipTraderReward;

/* copyAdvanceAnimTileFrame */
typedef struct {
    u8 unk_00;
    u8 pad_01[0xB];
    u8 unk_0C;
} AnimTileSource;

/* cutscene_spinPlayerAroundCenterStep_8089F70 */
typedef struct {
    u32 z;              /* the player's new Z coordinate */
    u32 facing_value;   /* what setting the facing direction left behind */
} SpinStepResult;

/* decideBattleAction_8129AC8 */
typedef struct {
    u32 r5;
    u32 r6;
} BattleActionRegs;

/* doPETEffect_8033fc0 */
typedef struct { bool carry; bool overflow; } PetEffectFlags;

/* dollThunderAttack_exit_80EE162 */
typedef struct {
    u32 r0;
    u32 r1;
} DollThunderExitResult;

/* dollThunderAttack_update_80EE110 */
typedef struct {
    u32 value;
    u32 cmp_a;
    u32 cmp_b;
} DollThunderResult;

/* encryption_navicustMaybe_8006e50 */
typedef struct {
    u32 value;        /* returned value: the index on match, 1 on mismatch */
    u32 flag_result;  /* value whose N/Z the adapter sets: 0 on match, 1 on mismatch */
} NavicustByteCheck;

/* genericAI_exitAttackStateOnStepTimer */
typedef struct {
    u32 r0;
    u32 add_a;   /* ADDS add_a, add_b reproduces the flags of this path */
    u32 add_b;
} StepTimerResult_genericAI_exitAttackStateOnStepTimer;

/* getPetNaviStatus_80101F8 */
typedef struct {
    u32 navi;           /* the PET Navi status */
    u32 lookup_key;     /* the flag's mask or the event byte's address, from the last lookup made */
    u32 lookup_address; /* the game state or the event flag's byte address, from the last lookup made */
} PetNaviStatus;

/* m4aSoundVSyncOn_814EF94 */
typedef struct {
    u32 r1, r2, r3;
    u32 flag_value;       /* value N and Z are set from */
    bool carry, overflow;
} SoundVSyncOnResult;

/* objectHoverPhase */
typedef struct {
    bool carry;
    bool overflow;
} HoverResult;

/* object_advanceOnTimerExpired */
typedef struct {
    u32 lhs;
    u32 rhs;
} FlagOperands_object_advanceOnTimerExpired;

/* object_anim2ThenDestroy */
typedef struct {
    u32 value;
    u32 phase;
} Anim2DestroyResult;

/* object_animCycleTimerStep */
typedef struct {
    u32 r0;
    u32 cmp_lhs;
    u32 cmp_rhs;
} CycleStepResult;

/* object_applyDamage */
typedef struct {
    u32 a, b;
} CmpOperands_object_applyDamage;

/* object_applyDamage */
typedef struct {
    u32 check_result;                 /* result of the damage check, unchanged on every path */
    CmpOperands_object_applyDamage flags;      /* gives the C and V flags the original leaves */
} DamageResult;

/* object_calcMoveDelay */
typedef struct {
    u32 lhs;
    u32 rhs;
} MoveDelayCompare;

/* object_cycleAnimationTimer */
typedef struct {
    u32 palette_table;
    u32 sprite_block;
} CycleAnimationLeftovers;

/* object_getClosestPanelMatchingRowFiltered */
typedef struct {
    PanelSearchResult_object_getClosestPanelMatchingRowFiltered search;
    u32 compareLeft;
    u32 compareRight;
} PanelSearchWithCompare;

/* object_getPanelXStepDirAndQuot */
struct PanelXStep {
    u32 step;
    u32 quotient;
};

/* object_lerpPoint */
typedef struct {
    u32 x;
    u32 y;
} LerpPoint;

/* object_lerpPos */
typedef struct {
    u32 x, y;
    u32 offsetX, offsetY;
} LerpedPos;

/* object_panelRepeatActionTick */
typedef struct {
    u32 r0, r1;
    u32 cmpA, cmpB;
    u32 nzValue;
} PanelRepeatResult;

/* object_planOpenPanelAttack */
struct open_panel_plan {
    u32 r0;
    u32 flag_lhs;
    u32 flag_rhs;
};

/* object_runTimedLife */
typedef struct {
    u32 timerOrState;
    u32 tableOrCollisionAddress;
    u32 zeroSignValue;
    u32 carryAddend1;
    u32 carryAddend2;
} TimedLifeResult;

/* object_runVanishPhase */
typedef struct {
    u32 r0;   /* also the value the N/Z flags reflect on every path */
    u32 r1;
} VanishPhaseResult;

/* object_slideToTargetPanelY */
typedef struct {
    u32 r0;
    u32 flag_source;    /* value whose sign and zeroness the final N and Z reflect */
    u32 cmp_a, cmp_b;   /* a CMP of these gives the final C and V */
} SlideResult_object_slideToTargetPanelY;

/* object_spawnCollisionRegionAtPanel */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_spawnCollisionRegion_result_object_spawnCollisionRegionAtPanel;

/* object_spawnHiteffect */
typedef struct {
    u32 r1;
    bool carry;
    bool overflow;
} HitEffectResult;

/* object_stateDisappear */
typedef struct {
    u32 r0;           /* last value computed; N/Z follow it */
    u32 r1;
    u32 addA, addB;   /* operands of an ADDS that yields the final C and V */
} DisappearResult;

/* object_stepSlamAttackUpdate */
typedef struct {
    u32 r0, r1;
} SlamResult;

/* object_syncAppearanceFromRelated */
typedef struct {
    u32 r0;    /* last value the function left in r0 */
    u32 r1;    /* last value the function left in r1 */
} AppearanceSyncResult;

/* object_tickAnimSound */
typedef struct {
    u32 timer_or_next_action, shadow_result, sound_param;
    u32 carryOverflowA, carryOverflowB;  /* a + b yields the final C and V flags */
} AnimSoundResult;

/* object_timerWaitAdvancePhase8 */
typedef struct {
    u32 value;        /* frames left, or the new phase once the timer expired */
    u32 spriteAddr;   /* sprite that was updated on expiry, else as passed in */
    bool carry;
    bool overflow;
} WaitPhase8Step;

/* object_updatePanelHighlightWait */
typedef struct {
    u32 frames_left;
    u32 next_collision_accumulator;
} PanelHighlightWaitResult;

/* object_wait30FramesThenRestartPhase */
typedef struct {
    u32 value;                   /* returned value; N and Z follow it */
    u32 cmp_lhs;                 /* a comparison that yields the final C and V */
    u32 cmp_rhs;
} WaitResult_object_wait30FramesThenRestartPhase;

/* ow_bg2WipeTransitionStep */
typedef struct {
    u32 addA, addB;
} WipeTransitionResult;

/* ow_seatPlayerForBusRide */
typedef struct {
    u32 a;
    u32 b;
} cmp_operands_ow_seatPlayerForBusRide;

/* ow_seatPlayerForBusRide */
typedef struct {
    u32 palette_row, palette_record, last_sub_frame, r4, r5;
    cmp_operands_ow_seatPlayerForBusRide flags;
} seat_bus_result;

/* ow_spriteObjectUpdate */
typedef struct { u32 status, detail, passed_on, leftover; bool z, n, c, v; } call_sprite_update_result_ow_spriteObjectUpdate;

/* ow_stateFreeMapObject_80A9DB8 */
typedef struct { u32 r1, r2, r3;  } call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8;

/* petNaviIntro_812741C */
typedef struct {
    u32 r5;
    S200A220 *r6;   /* intro buffer pointer, as the renderer leaves it */
    u32 r7;
} ChatboxRegs_petNaviIntro_812741C;

/* reloadCurNaviBaseStats_8120df0 */
typedef struct {
    u32 r0, r1, reloaded_value;
    u32 cmp_a, cmp_b;   /* operands for the adapter's final SET_FLAGS_CMP */
} ReloadNaviResult;

/* renderTextPair */
typedef struct {
    u32 r4; S2008450 *r5; SubMenu *r6; u32 r7;
} TextPairRegs;

/* rfu_STC_NI_receive_Sender */
typedef struct {
    u32 r2Left;   /* what the original leaves in r2 */
    u32 slot;     /* send slot, left in r12 */
} NiSenderResult;

/* rfu_STC_clearLinkStatus */
typedef struct {
    u32 status_ptr_addr; /* address of the link status pointer */
    u32 zero;            /* the zero used to clear the slot bytes */
} ClearLinkStatusResult;

/* rfu_STC_readChildList */
typedef struct {
    u32 remaining_or_status_address;   /* slots still to poll, or the address of the link status pointer */
    u32 status_address;
} ChildListRegs;

/* rfu_STC_readParentCandidateList */
typedef struct {
    u32 cursor;
    u32 r3;
    u32 r12;
} ParentListScan;

/* rfu_STC_removeLinkData */
typedef struct {
    u32 r2;
    u32 r3;
    u32 work_address;
} RemoveLinkRegs;

/* rfu_checkStateChanged */
typedef struct {
    u8 pad_00[2];
    u8 State;
} RfuSavedRecord;

/* rfu_checkStateChanged */
typedef struct {
    u8 current_state;
    u8 saved_state;
} RfuStateBytes;

/* rfu_handleDisconnectMsg */
typedef struct {
    u32 slot_id;   /* the slot that disconnected */
    bool carry;
    bool overflow;
} DisconnectResult;

/* rfu_pollLinkLossState */
typedef struct {
    u32 r1;        /* r1 as the function leaves it */
    u32 nzValue;   /* value whose N/Z flags match the ones left behind */
    bool carry;
    bool overflow;
} LinkLossPoll;

/* rfu_pollLinkWatchdog */
typedef struct {
    u32 disconnected; /* 1 if any link was force-disconnected */
    u32 r2;           /* what the original leaves in r2 */
} LinkWatchdogResult;

/* rfu_resetRecvSlots */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} RfuResetRegs;

/* rfu_stepConnectionStateMachine_81453F0 */
typedef struct {
    u32 r6, r7, r8, r9, r11, r12;
} RfuCarried;

/* rfu_stepConnectionStateMachine_81453F0 */
typedef struct {
    u32 value;
    bool carry, overflow;
} RfuStepFlags;

/* rfu_updateSendRecvTargets */
typedef struct {
    bool keep;
    u32 r1;
    u32 r2;
} LastR1R2;

/* rfu_updateSendRecvTargets */
typedef struct {
    u32 cmp_lhs;
    u32 cmp_rhs;
    LastR1R2 regs;
} UpdateResult_rfu_updateSendRecvTargets;

/* rfu_vblankTrampoline_814692C */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_handleVBlank_81453D4_result;

/* scenario_initEffectState_8003962 */
typedef struct {
    bool carry;
    bool overflow;
} EffectInitFlags;

/* snakearm_pickRandomMatchingPanel_8114C90 */
typedef struct {
    u32 x;
    u32 y;
} SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90;

/* sprite_blitTileEntryToBitBuffer */
typedef struct {
    u32 remaining_bits; /* bits the entry reaches past the first buffer word */
    u32 last_dst;       /* destination of the last row written */
    u32 rows_left;      /* loop counter after the loop: 0xFFFFFFFF */
    u32 span;           /* advance * 4 + starting bit offset */
} BlitTileResult;

/* sprite_setupBeastOutSprite_80A786C */
typedef struct {
    u32 flags;                 /* object flags given to the sprite */
    SpriteUpdateResult update; /* what the final sprite update leaves */
} BeastOutSpriteSetup;

/* sprite_stage2SubmenuHandleInput */
typedef struct {
    u32 index;      /* selected list index */
    u32 wrap_flag;  /* nonzero allows wrapping */
} ListCursorReport;

/* sub_8001ED0 */
typedef struct {
    u32 lastRow;        /* last mirrored row written */
    u32 lastHighPixels; /* its odd-pixel half, before shifting into place */
    u32 lastLowPixels;  /* its even-pixel half, after shifting into place */
} RotateTileResult;

/* sub_800EF02 */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmpLeft, cmpRight;
    u32 nzValue;
} ActorChipInfo;

/* sub_800F998 */
typedef struct {
    u32 panel_x, panel_y_or_skip_flag, pattern_or_check_value, table_or_check_value;
} PanelSearchResult_sub_800F998;

/* sub_8010A90 */
typedef struct {
    u32 hp;              /* r0: the HP found, capped at HP_CAP */
    u32 highest_hp;
} OpposingHpResult;

/* sub_80293B0 */
typedef struct {
    u8 pad_00[5];
    u8 RequestCount;
} CursorRequestRecord;

/* sub_803A752 */
typedef struct {
    u32 r4;
    u32 r5;
} CallerRegs_sub_803A752;

/* sub_803AB94 */
typedef struct {
    u8 pad_00[0x10];
    u8 EntryCount;
    u8 pad_11[2];
    u8 unk_13;
} EntryListRecord;

/* sub_8042910 */
typedef struct {
    u32 rowCount;
    u32 bottom;
    Rec_place_chatbox_cursors_entry *nextEntry;
} ChatboxBounds;

/* sub_80429D8 */
typedef struct {
    u32 half_width;      /* half of the remaining width (also added to the char slot) */
    u32 accum_step;      /* byte offset added to the chatbox accumulator */
    u32 char_slot;       /* half width + current script char index */
    u32 consumed_bytes;  /* how far the script pointer moves */
} ChatboxStep;

/* sub_80AABA4 */
typedef struct {
    u32 chip_and_code;  /* chip id | code << 9 */
    u32 r1;
    union {
        u32 r2;
        u32 picker_word2; /* the same word */
    };
    union {
        u32 r3;
        u32 picker_word3; /* the same word */
    };
    bool none_found;
} RandomChipResult;

/* sub_80BC024 */
typedef struct {
    bool carry;
    bool overflow;
} Sub80BC024Result;

/* sub_80C1B2E */
typedef struct {
    u32 r0;
    u32 addA;
    u32 addB;
    u32 nzValue;
} AttackUpdateResult_sub_80C1B2E;

/* sub_80C23F0 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_value;
    u32 add_a, add_b;
} AttackStepResult_sub_80C23F0;

/* sub_80D0E9E */
typedef struct {
    u32 r0, next_collision_accumulator;
} sub_80D0E9E_result;

/* sub_80DB590 */
typedef struct {
    u32 object;
    u32 collision_data;
} ObjectInitResult_sub_80DB590;

/* sub_80DE1F4 */
typedef struct {
    u32 value;       /* the timer's field offset while waiting, 0 once the object has moved on */
    u32 flag_value;  /* value the zero and negative flags describe */
} DelayTickStatus;

/* sub_80E5AD6 */
typedef struct {
    u32 x;
    u32 y;
} PanelPos_sub_80E5AD6;

/* sub_80EED56 */
typedef struct {
    u32 value;      /* the handler's result */
    u32 nz_value;   /* N and Z are those of this value */
    bool carry;
    bool overflow;
} BurrowDispatchResult;

/* sub_80F1D6C */
typedef struct {
    u32 value;            /* last value the step worked with */
    u32 despawnValue;     /* passed through, or replaced by the despawn request */
    u32 flagsValue;       /* value whose negative/zero flags the function leaves */
    bool carry, overflow;
} AttackStepResult_sub_80F1D6C;

/* sub_80F2004 */
typedef struct {
    u32 ret_value;   /* value left in r0 */
    u32 cmp_a;       /* CMP operands giving the final C and V */
    u32 cmp_b;
    u32 zn_value;    /* SET_FLAGS_NZ operand giving the final N and Z */
} AttackStepResult_sub_80F2004;

/* sub_80F4728 */
typedef struct {
    u32 type;
    u32 carry;
    u32 r2;
} PickResult_sub_80F4728;

/* sub_80FCB64 */
typedef struct {
    u32 r0;        /* result in r0; N and Z are taken from it */
    u32 r1;        /* final r1 */
    u32 cmp_lhs;   /* operands of the last CMP/SUBS; C and V come from these */
    u32 cmp_rhs;
} AttackStepResult_sub_80FCB64;

/* sub_80FF4A0 */
typedef struct { u32 a; u32 b; } CmpOperands_sub_80FF4A0;

/* sub_80FF4A0 */
typedef struct { u32 r0; CmpOperands_sub_80FF4A0 flags; } AttackStepResult_sub_80FF4A0;

/* sub_810222C */
typedef struct { s8 x; s8 y; } PanelOffset_sub_810222C;

/* sub_810222C */
typedef struct { u32 found; u32 last_expected_y; u32 last_compared; } PanelListMatch;

/* sub_81025A8 */
typedef struct { u32 a; u32 b; } CmpOperands_sub_81025A8;

/* sub_81025A8 */
typedef struct {
    u32 r0;                 /* result returned in r0 */
    u32 r4;                 /* preserved: passed in, returned unchanged */
    u32 r7;                 /* preserved: passed in, returned unchanged */
    CmpOperands_sub_81025A8 flags_cmp;  /* CMP operands that set C and V */
} AttackTickResult_sub_81025A8;

/* sub_81027F4 */
typedef struct {
    u32 r0;        /* entry r8, which the original's push/pop round trip returns */
    u32 r1;        /* AttackBoost2 */
    u32 cmpLeft;   /* operands of the final CMP (step timer vs. boost) */
    u32 cmpRight;
    u32 nzValue;   /* value whose N/Z the last flag-setting instruction left */
} AttackTickResult_sub_81027F4;

/* sub_8102A1C */
typedef struct {
    u32 value;       /* step timer while running, else the end hit element */
    u32 timer;       /* advanced step timer, not truncated */
    u32 limit;       /* step count at which the attack ends */
    u32 flagsValue;  /* value that decides the final N and Z */
} AttackStepOutcome;

/* sub_810604A */
typedef struct {
    u32 r1;
    u32 r3;
    u32 object_address;
} AttackStepResult_sub_810604A;

/* sub_811A718 */
typedef struct {
    u32 renderOutput;
    u32 savedA;
    u32 savedB;
    u32 savedC;
    u32 savedD;
} TextBankRegs;

/* sub_8129BDC */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flagValue;          /* value that N and Z reflect */
    u32 addLhs, addRhs;     /* an addition that yields the final C and V */
} FadeStartResult;

/* sub_8132538 */
typedef struct {
    u32 pair_state;    /* the class of the two records' states, 0xFF if there is none */
    u32 counted_states;
} ScanResult;

/* sub_81327A0 */
typedef struct {
    u32 value;
    u32 operand;
    u32 fade_slot;
    u32 nz_value;
    bool carry;
    bool overflow;
} FadeMarkOutcome;

/* sub_81472F8 */
typedef struct {
    u32 a, b;
} FlagSum_sub_81472F8;

/* sub_81472F8 */
typedef struct {
    u32 r1;
    u32 r3;
    FlagSum_sub_81472F8 flags;
} LinkSendStep;

/* sub_814D8F0 */
typedef struct {
    u32 return_addr;
    u32 r4, r5, r6;
} DispatchResult_sub_814D8F0;

/* submenu_handleEntryScreenInput */
typedef struct {
    u32 selected_index;
    u32 wrap_flag;
} EntryScreenCursor;

/* submenu_loadSelectedEntryGfx */
typedef struct {
    CopyListResult loaded;    /* what the graphics loader left behind */
    u32 sound_param;          /* parameter the sound was queued with */
    SoundQueueFlags sound_flags;
} MenuEntryGfxResult;

/* zeroFill_8003AB2 */
typedef struct { bool carry, overflow; } InitStruct2001010Flags;

/* ai_attackDelayedElementInit */
typedef struct {
    u32 value;       /* remaining frames, or the next attack step once expired */
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn; /* what the spawn left, else the incoming x and y */
    u32 spawnParams; /* spawn parameters if spawned this frame, else the incoming value */
    u32 flagsLhs;    /* operands of the addition that yields the final condition flags */
    u32 flagsRhs;
} DelayedElementInitResult;

/* ai_stepQuakeAttack */
typedef struct {
    u32 stepValue;    /* advanced step timer, capped at QUAKE_HIT_STEP */
    u32 soundMask;
    u32 soundParam;
    u32 spawnParams;
    u32 timer;        /* advanced step timer, uncapped */
    u32 nzValue;      /* value that decides the N and Z flags */
} QuakeStepOutcome;

/* battleObject_turnAroundPhaseTick_80BEC84 */
typedef struct {
    u32 lastValue;   /* decremented timer, or the next phase once it has run out */
    u32 flagBits;    /* object flag set on the first frame, else the value passed in */
    u32 flipBits;    /* sprite flip bits set on the first frame, else the value passed in */
    u32 sprite;      /* sprite data flipped on the first frame, else the value passed in */
    u32 timerBefore; /* timer value before this frame's decrement */
} TurnAroundTickResult;

/* battle_objectPhaseWait10ThenAction8 */
typedef struct {
    u32 cmpLeft;
    u32 cmpRight;
} PhaseWaitResult_battle_objectPhaseWait10ThenAction8;

/* battle_phaseTimerDispatch */
typedef struct {
    u32 r0;
    u32 flagValue;
    u32 addA, addB;
} PhaseTimerResult_battle_phaseTimerDispatch;

/* battle_scrollChipPackScreen */
typedef struct {
    u32 bottom;         /* first row below the filled region */
    u32 tile;
    u32 fill_result;
} ChipPackScrollResult;

/* chatbox_waitStepQueueCursorOam */
typedef struct { u32 layer; u32 order; } CursorOamQueuePosition;

/* object_setPanelsFromCoordinates */
typedef struct {
    u32 z;                                          /* the object's Z position */
    PanelPosition_convertXYToPanelXY_800E258 panel; /* the panel it is over */
} ObjectPanelUpdate;

/* rfu_pollLinkLossState */
typedef struct {
    ConnCallbackResult callback; /* what the connection callback left, or the state record address */
    u32 flagValue;               /* value the final zero/negative flags describe */
} LinkLossCheck;

/* sprite_drawIfFlagSet_812B504 */
typedef struct { bool carry, overflow; } SpriteDrawFlags;

/* startScreen_queueFourCornerArrows_811F1B8 */
typedef struct {
    u32 attr01;
    u32 attr2;
} CornerArrowOam;

/* sub_812EE78 */
typedef struct {
    u32 bottom;      /* row just past the filled rectangle */
    u32 fill_result;
    u32 tile;
} TableRectFill;

/* sub_8132A50 */
typedef struct {
    u32 next_x;
    u32 last_attr2;
    u32 layer;
    u32 order;
} OamPairResult_sub_8132A50;

/* ai_pickMoveTargetFromClosestEnemy */
typedef struct {
    u32 panelX;
    u32 panelY;
    RemovePanelReserveResult release;
} PickedMoveTarget;

/* chatbox_ED_select_8040944 */
typedef struct {
    u32 attr2;
    u32 layer;
    u32 order;
} EdSelectOamArgs;

/* groundmanMinigameGridDirBetween */
typedef struct {
    u32 direction; /* 0..7 */
    u32 dx_hi;     /* sign-extended high halfword of the x offset, from the angle calculation */
} GroundmanGridDirection;

/* homePages_loadGfxAnimAndSetFlag16F1_806C4F8 */
typedef struct {
    u32 step_or_flag_mask;
    u32 carried_value;
    u32 spare_or_flag_address;
} HomePageLoadResult;

/* overworld_leaveArea_808CBD8 */
typedef struct {
    u32 status;                  /* always 0 */
    u32 map_group_or_sound_arg;  /* the map group, or the sound argument if it played */
    u32 spawn_y;                 /* Y position the departure object was spawned at */
    u32 lock_result_or_toolkit;  /* lock setter's result, or the toolkit address if the sound played */
} LeaveAreaResult;

/* rfu_pollLinkState */
typedef struct {
    u32 status;
    u32 link_flag_address;      /* left behind by the state-change check */
    u32 status_state;           /* left behind by the status flag test */
    bool carry;
    bool overflow;
} LinkPollResult;

/* sprite_queueOamEntryAt */
typedef struct { u32 attr2, layer, order; } QueuedIcon;

/* sub_80F71A8 */
typedef struct {
    PanelPair panels;
    u32 cmp_lhs;
    u32 cmp_rhs;
} ObjectPanelStatus;

/* submenu_drawCounterPanel_802C5E6 */
typedef struct {
    u32 blit_result;                /* what the tile block copy returned */
    u32 renderer_left_first;        /* values the number's text rendering left behind */
    u32 renderer_left_second;
} CounterPanelResult;

/* submenu_drawNumberPanel_802C646 */
typedef struct {
    RenderedText label_text;        /* result of the label render */
    u32 blit_result;                /* result of the tile block blit */
} NumberPanel;

/* aiAttack_slideTowardFuturePanelTick_80F3FB0 */
typedef struct {
    u32 value;
    u32 compareLeft;
    u32 compareRight;
} SlideTickResult;

/* battle_checkFrontPanelLine */
typedef struct {
    u32 column;     /* matching panel column, or 0 */
    u32 row;        /* panel row examined last */
} FrontPanelSearch_battle_checkFrontPanelLine;

/* battle_destroyBattleObject */
typedef struct {
    u32 return_value;               /* time-stop test result, or the destroy state */
    RemovePanelReserveResult panel; /* what the panel release left behind, or its stand-in during time stop */
    bool carry;
    bool overflow;
} BattleObjectTeardown;

/* ow_faceBbsEncounterStartBattle_8089EBC */
typedef struct {
    u32 started;
    u32 param1;   /* the last three battle parameters, also left for the caller */
    u32 param2;
    u32 param3;
} BbsEncounterResult;

/* ow_restorePlayerToNormal_808A0A6 */
typedef struct {
    BbsClearResult request;   /* from completing the BBS request */
    u32 facing_result;        /* from setting the facing direction */
} RestoreOverworldPlayerResult;

/* playerAI_stepTryAttackChipOnTarget */
typedef struct {
    u32 started;       /* 1 if the chip attack began */
    u32 detail;        /* blocking flag, chip hand offset or attack damage */
    u32 last;          /* actor search slot or the "no chip" marker */
    u32 heldTarget;    /* caller's value, handed back unchanged */
    u32 heldOther;     /* caller's value, handed back unchanged */
} ChipStepOutcome;

/* sub_80D4E64 */
typedef struct {
    u32 value;              /* 0 when nothing happened, else the new phase */
    u32 leftover_duration;  /* shake duration after an attack */
    u32 leftover_shake;     /* value returned by the camera shake setup */
    u32 leftover_spec;      /* spec value returned by the panel effect spawn */
    bool carry;
    bool overflow;
} ShakenRegionResult;

/* sub_8100144 */
typedef struct {
    u32 column;
    u32 row;
} FrontPanelPick;

/* battle_slideXUpdate */
typedef struct {
    u32 value;         /* remaining lifetime, or the destroy state */
    u32 second_value;  /* last collision value: 0, the collision data, or the panel row check */
    bool carry;
    bool overflow;
} SlideXStep;

/* aiAttack_armTargetPanelAndTick_80FFE72 */
typedef struct {
    u32 result_keep_mask;
    u32 address_keep_mask;
    u32 counter_actor_type;                 /* from starting the counter */
    u32 counter_collision_address;          /* from starting the counter, 0 if none */
    HighlightRegionLeftovers highlight;     /* from highlighting the target panel */
    ExitAttackResult exited;                /* from leaving the attack state */
} ArmTickResult;

/* aiAttack_playAnimThenExitTick_8102AF2 */
typedef struct {
    u32 timer_left;          /* counted-down step timer, or 0 once the attack has ended */
    u32 variant;             /* attack variant read on the first tick, else the value passed in */
    ExitAttackResult exit;   /* what ending the attack reported; keeps everything while it runs */
    u32 compared;            /* compared with 1 for the carry and overflow flags */
    u32 nz_value;            /* value for the negative and zero flags */
} PlayAnimThenExitTickResult;

/* ai_attackAnimUpdate */
typedef struct {
    u32 param_sum_or_ai_data; /* sum of the actors' parameters, or what leaving the attack state returned */
    u32 scratch;              /* left over from the actor scan or from leaving the attack state */
} AttackAnimLeftovers;

/* ai_attackDespawnAndExit */
typedef struct {
    u32 value;                  /* frames left while waiting, 0 once the attack state is left */
    ExitAttackResult leftovers; /* what leaving the attack state returns; while waiting, keeps everything as it was */
    u32 flagLhs;                /* addition operands that reproduce the final condition flags */
    u32 flagRhs;
} AttackDespawnStep;

/* ai_attackSetElement4AndWait60 */
typedef struct {
    SetElement4WaitResult wait;
    ExitAttackResult exit;      /* while waiting: keeps all of the caller's values */
} Element4WaitStep;

/* ai_timedAttackStepUpdate */
typedef struct {
    u32 value;              /* frames set or left on the timer, 0 once the attack state is left */
    bool carry;
    bool overflow;
    ExitAttackResult exit;  /* what leaving the attack state hands back to the caller */
} TimedAttackStep;

/* battleObject_attackVars_tickExitTimer_80F1888 */
typedef struct {
    u32 exit_value; /* AI data pointer or flag-clear leftover once the attack is exited */
    u32 ai_data;    /* AI data pointer once the attack is exited, unless the flags stay */
} ExitTimerResult;

/* battleObject_spawnTypeAndCopyAlliance_80E43F6 */
typedef struct { u32 second, third, fourth; BattleObject *object; } call_object_spawnType4_result_sub_80E43F6;

/* genericAI_exitAttackStateOnStepTimer */
typedef struct {
    u32 value;              /* the counted-down timer, or 0 after leaving the attack state */
    u32 add_a;              /* operands of the addition that gives the final condition flags */
    u32 add_b;
    ExitAttackResult exit;  /* leftovers of leaving the attack state; keeps everything while counting */
} AttackStepTimerTick_genericAI_exitAttackStateOnStepTimer;

/* object_updateCountedMovement */
typedef struct {
    u32 columnOrAction;     /* panel column while moving, the next action when the leg ends */
    u32 rowOrFrames;        /* panel row while moving, the cleared frame count when the leg ends */
    u32 zOrOrigin;          /* Z position while moving, the screen Y origin when the leg ends */
    u32 flagValue;          /* value the N and Z flags describe */
    u32 addend;             /* the C and V flags are those of addend + addedTo */
    u32 addedTo;
} CountedMovementStep;

/* DeterminePowerAttackChargeTime */
typedef struct {
    u32 chargeTime; /* -> r0: charge frames, or 0xFF when there is no entry */
    u32 table_offset;    /* -> r1: charge-table index, or 0xFF on the early return */
} PowerAttackChargeResult;

/* aiAttack_pickRandomTargetPanel_81064F4 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r7;
} PanelPickResult_sub_81064F4;

/* battle_RunObjectActorEndHandler_8011450 */
typedef struct {
    u32 ai_index;
    u32 ai_data_address;
} AiDispatchRegs;

/* battle_beastOutTick_80A5B70 */
typedef struct {
    u32 callerValue;
    u32 object;     /* address of the beast-out map object */
    u32 formParams; /* address of the form parameters */
} beast_out_regs;

/* battle_getValidChipIdAtR7_802E558 */
typedef struct {
    u32 chip_id;       /* the valid chip ID, or 0 */
    u32 byte_offset;   /* 0 with a valid chip, else 0x4C */
    u32 chip_id_limit; /* the limit of the chip ID check, or 0 when no check ran */
} EntryProbeResult;

/* object_sendHelperToRandomColumnPanel_80C776C */
typedef struct {
    u32 r0;        /* chosen panel X if a helper was sent there, else 0 */
    u32 r1;        /* chosen panel Y (or left over from the last column search) */
    u32 r2;        /* helper object that got the target, or 0 */
    u32 r3;        /* helper slot index */
    u32 flag_lhs;  /* compared against 1 to give the final C/V flags */
} SendHelperResult;

/* object_syncToRelatedArmPosition */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flags_value; /* value the original's last N/Z-setting instruction produced */
} ArmSyncResult;

/* ow_worldMapAnimTableAdvance_80343B0 */
typedef struct {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
} UpdateWorldResult;

/* object_updateCollisions */
typedef struct {
    u32 r0;        /* value left in r0 */
    u32 flagValue; /* value whose N/Z match the final flags */
} CollisionUpdateResult_object_updateCollisions;

/* object_updateDestroyOnHit */
typedef struct {
    u32 r0;
    u32 flag_value;   /* a value whose N/Z flags are the ones to leave behind */
} DestroyOnHitResult;

/* battle_chaseTowardEnemyPanelPhase */
typedef struct {
    u32 r0;          /* value left in r0; N and Z follow it */
    u32 flagLhs;     /* operands of a compare that yields the exit C and V */
    u32 flagRhs;
} ChaseResult;

/* battle_fallingImpactObjectUpdate */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flags_nz;   /* value whose N/Z flags the adapter must reproduce */
} FallingImpactResult;

/* battle_panelMarkerEffect */
typedef struct {
    u32 r0;
    u32 cmpLhs;  /* a compare of these two gives the final C and V flags */
    u32 cmpRhs;
} PanelMarkerResult;

/* battle_runPhasePanelAttackIfFoeAdjacent */
typedef struct {
    u32 r4, r6, r7;
} PanelPhaseResult;

/* battle_spawnGuardianAheadUpdate */
typedef struct {
    u32 r0;
    u32 old_timer;
} GuardianAheadResult;

/* object_applyFacingPanelEffectPhase */
typedef struct {
    u32 r0;       /* timer left after this frame (0 once the phase ends) */
    u32 r1;       /* r1 on exit */
    u32 flagLhs;  /* ADDS operands that reproduce the NZCV flags left by the original */
    u32 flagRhs;
} PanelEffectPhaseResult;

/* object_frontPanelWaitPhase */
typedef struct {
    u32 caller_saved_a;     /* caller's first saved value, restored on return */
    u32 caller_saved_b;     /* caller's second saved value, restored on return */
} FrontPanelWaitResult_object_frontPanelWaitPhase;

/* object_wait60ThenDestroy */
typedef struct {
    u32 framesLeftOrState; /* remaining frames, or CUR_STATE_DESTROY once time is up */
    u32 timerBefore;       /* timer value before this tick's decrement */
} Wait60Result;

/* EnterMap */
struct EnterMapExit {
    u32 r0;
    u32 r1;
    u32 nz_value;
};

/* aiAttack_elementChargeStepA_80F3E48 */
typedef struct {
    u32 result;   /* value left in r0; also the N/Z source */
    u32 cmp_a;    /* operands whose CMP gives the C/V the original leaves */
    u32 cmp_b;
} ChargeStepResult_aiAttack_elementChargeStepA_80F3E48;

/* aiAttack_holdAnim14ThenExit_80F3400 */
typedef struct {
    u32 value;                  /* the result value */
    ExitAttackResult leftovers; /* what leaving the attack state hands back, else as passed in */
    u32 nz_value;               /* a value whose N/Z are the final N/Z */
    u32 add_lhs, add_rhs;       /* an addition whose C/V are the final C/V */
} AttackHoldResult;

/* aiAttack_moveToTargetPanelAndCharge_80F31EE */
typedef struct {
    u32 value;            /* last value the step produced; N and Z follow it */
    bool countedDown;     /* the step timer ran, so its subtraction decides carry and overflow */
    bool timerNoBorrow;   /* carry of that subtraction; false when the timer did not run */
} attack_step_result_sub_80F31EE;

/* aiAttack_pickPanelInPreferredColumns_81065A8 */
typedef struct {
    u32 x;  /* chosen column, or 0 if there is no new panel */
    u32 y;
    u32 r3; /* value the original leaves in r3 */
} PanelPick_sub_81065A8;

/* aiAttack_quakeAdjacentPanelsStep_80F32BC */
typedef struct {
    u32 value;            /* value the original leaves in r0 */
    u32 cmp_a;            /* SET_FLAGS_CMP operands: set C and V */
    u32 cmp_b;
    u32 flag_nz_operand;  /* SET_FLAGS_NZ operand: set the final N and Z */
} QuakeStepResult;

/* aiAttack_setLinkedByteAndWait10Frames_80F3E7A */
typedef struct {
    u32 frames_left;   /* frames left in the step */
    bool counted_down;  /* the timer was decremented this call */
    u32 old_timer;      /* timer value before that decrement */
} AttackStepResult_sub_80F3E7A;

/* aiAttack_spawnChildThenWaitStep_80F18CC */
typedef struct {
    u32 value;            /* last value produced by the step: new timer or hit element */
    u32 spawn_result;     /* what the spawn call returned, else the value passed in */
    bool spawned;         /* true on the launch path: the spawn call's carry and overflow stand */
    bool timer_carry;     /* countdown path: the decrement did not borrow */
} AttackStepResult_sub_80F18CC;

/* aiAttack_stepAnimWaitForHitFrame_811389E */
typedef struct {
    u32 r1_mask;
    u32 r1_value;
} AttackStepR1;

/* aiAttack_stepStateMachine_80EB04C */
typedef struct {
    u32 status;       /* the latch word if already set, else the held direction or 1 once latched */
    u32 detail;       /* the step handler's leftover value, or the stored direction after a compare */
    u32 flag_value;
    u32 left_word;    /* what the step leaves of the last address that it used */
} AttackStepResult_aiAttack_stepStateMachine_80EB04C;

/* aiAttack_sweepFrontRowTick_80F1902 */
typedef struct {
    u32 timer;   /* frames left in the sweep, or its start or end value */
    u32 nzValue;     /* a value with the N and Z flags to leave behind */
    u32 cvOperand;   /* x such that adding x + x gives the C and V flags to leave behind */
} SweepTickResult;

/* aiSwordy_pickRandomFreePanel_810B65E */
typedef struct {
    u32 column;          /* 0: no panel was found */
    u32 row;
    u32 released_index;  /* index of the object's own panel, from the end of its reservation */
} PanelChoice_sub_810B65E;

/* ai_attackAnimCycle */
typedef struct {
    u32 r1;
    u32 flag_kind;   /* which flags the adapter sets: FLAGS_* */
    u32 flag_a;
    u32 flag_b;
} AttackCycleResult_ai_attackAnimCycle;

/* ai_attackFrontPanelStrikeStep_810B8EC */
typedef struct {
    u32 r1;
} AttackStepResult_sub_810B8EC;

/* ai_attackHitTarget */
typedef struct {
    u32 timer_or_panel; /* the effect timer, or the row of the checked panel */
    u32 target_hp;
} HitTargetResult;

/* ai_attackLiftIntoAir */
typedef struct {
    u32 r0;
    u32 flagA;
    u32 flagB;
} AttackLiftResult;

/* ai_attackOnFlagFrame */
typedef struct {
    u32 triggerFlagMask;
    ObjectSprite *sprite;
} AttackOnFlagFrameResult;

/* ai_attackRiseOffField */
typedef struct {
    u32 r0;             /* also the value N and Z are taken from */
    u32 flagAddendA;    /* A + B produces the final C and V flags */
    u32 flagAddendB;
} RiseResult;

/* ai_attackTickEndOnTimer */
typedef struct {
    u32 value;               /* timer value left for the caller */
    u32 flagValue;           /* value the N and Z flags describe */
    ExitAttackResult leave;  /* what leaving the attack hands back; until then, only the held value */
    bool carry;
    bool overflow;
} AttackTickResult_ai_attackTickEndOnTimer;

/* ai_beginWoodAttack */
typedef struct {
    u32 timer;
    u32 linked_state;   /* the state written to the linked object */
} WoodAttackResult;

/* ai_chargeAndStrikeStep */
typedef struct {
    u32 value;               /* timer value, or the next attack step after the strike */
    bool carry;
    bool overflow;
} ChargeStrikeResult_ai_chargeAndStrikeStep;

/* ai_lungeOntoTargetPanels */
typedef struct {
    u32 value;
    u32 collisionData;
    u32 objectFlags;
    u32 compareLeft;
    u32 compareRight;
} LungeResult;

/* ai_prepNoSlideAttack */
typedef struct {
    u32 value;          /* wind-up length, frames left, or the hit element just set */
    u32 leftover_word;  /* 0 after the collision region is cleared, else as passed in */
    u32 object_flags;   /* the user's flags after blocking slides, else as passed in */
    bool carry;
    bool overflow;
} NoSlideResult;

/* ai_selectNaviChip */
typedef struct {
    u32 last_value;       /* the value that the selection looked at last */
    u32 cmp_lhs, cmp_rhs; /* flags are those of cmp_lhs - cmp_rhs */
} ChipSelectExit;

/* ai_stepTargetPanelRepeatAttack */
typedef struct {
    u32 last_value;
    u32 last_address;
} TargetPanelRepeatResult;

/* ai_windupTimerTick */
typedef struct {
    u32 r1;
    u32 r3;
} WindupTickRegs;

/* battleObject_fireAttackAndWait_80B961A */
typedef struct {
    u32 cmp_a, cmp_b;
    u32 saved_r4, saved_r6;  /* the original pushes and pops r4 and r6 */
} FireAttackOutcome;

/* battleObject_initBeastOut_80C55E4 */
typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} BeastOutInitRegs_battleObject_initBeastOut_80C55E4;

/* battleObject_initBeastSP_811880C */
typedef struct { u32 r2, r3, r5, r10, r11; } call_battleObject_dispatchSpriteUpdate_8118874_result;

/* battleObject_runTimedEffectDestroyStep_80B971E */
typedef struct {
    bool carry;
    bool overflow;
} TimedEffectResult;

/* battleObject_selectAIDataHandler_81347A4 */
struct select_aid_result {
    u32 r8, r9; Toolkit *r10; u32 r11, r12;
    u32 nz_val; /* 1 = A pressed, 0 = not */
};

/* battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C */
typedef struct {
    u32 set_element_result;       /* what battle_object_set_element returned */
    bool has_secondary_stat;      /* the weakness came straight from the secondary stat */
} ElementWeaknessSetup;

/* battleObject_spawnEntry_80CE138 */
typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} SpawnEntryRegs;

/* battleObject_spawnLinkedThenWaitAction_80E5988 */
typedef struct {
    u32 r0; /* last value examined; N/Z follow it */
    u32 r1; /* 1 if the linked object was spawned, else as on entry */
} LinkedAttackResult;

/* battleObject_tickPhaseDispatch_8027A58 */
typedef struct {
    u32 fifo_head;
    u32 fifo_tail;
    u32 fifo_free_slots;
    u32 object;
    u32 transfer_state;
} Sub8027A58Result;

/* battleObject_updateDriftObject_80CC668 */
typedef struct {
    u32 r0;        /* value left in r0 */
    u32 nzSource;  /* value whose N/Z flags match the ones left on exit */
} CollisionHitObjectResult;

/* battle_aiAttackStepUpdate */
typedef struct {
    bool setsR1;   /* true when the original writes r1 itself on this path */
    u32 r1;        /* the value r1 takes on those paths */
} AiStepResult_battle_aiAttackStepUpdate;

/* battle_aiAttackWindupTick */
typedef struct {
    u32 panel_y;
    u32 windup_state;
} WindupRegs;

/* battle_aiWoodAttackStep */
typedef struct {
    u32 value;    /* result value; N and Z follow it */
    u32 cmp_lhs;  /* operands of a compare that yields the final C and V */
    u32 cmp_rhs;
} WoodStepResult_battle_aiWoodAttackStep;

/* battle_applyElementToPanelRegion */
typedef struct {
    u32 flagsLhs;
    u32 flagsRhs;
} panel_region_flags;

/* battle_beastSpInit */
typedef struct {
    u32 object;
    u32 stepValue;
    u32 toolkit;
    u32 stepResult;
} beast_sp_init_result;

/* battle_beginTurnForSide */
struct CmpOperands_battle_beginTurnForSide {
    u32 a;
    u32 b;
};

/* battle_beginTurnOpenProcess_80144C0 */
typedef struct {
    u32 caller_scratch; AIAttackVars *caller_flags;
} TurnOpenSavedRegs;

/* battle_checkPanelFlagsByState_8110FA2 */
typedef struct { u32 allowed, flag_check_value; } PanelFlagResult;

/* battle_computeBustingLevelScore_800AC20 */
typedef struct {
    u32 score;                   /* the busting level, 1 to 11 */
    u32 last_score_factor_value; /* the last number that the score looked at */
} BattleScoreResult;

/* battle_coneAttackPhaseUpdate */
typedef struct {
    bool carry;
    bool overflow;
} ConeAttackResult;

/* battle_dispatchKindEffect_801E792 */
typedef struct {
    u32 status;        /* 0 = effect started, 1 = not started */
    u32 effect_arg3;            /* value left in r3 */
    u32 cmpA, cmpB;    /* a compare that reproduces the final C and V flags */
    u32 effect_arg2;   /* the argument passed in if an effect was already running, else what the last callee leaves there */
} KindEffectResult;

/* battle_fieldLockDispatch_8120018 */
typedef struct {
    u32 sweepValue;
    u32 sweepOffset;
    u32 row;
} FieldLockResult;

/* battle_getLinkStateCode_803F560 */
typedef struct {
    u32 code;                  /* LINK_CODE_KEEP / LINK_CODE_OTHER_MODE / LINK_CODE_DROPPED */
    u32 sound_or_compare_mask; /* the link update's sound parameter, or the mask the partner's data was compared with */
} LinkStateCode;

/* battle_initFlyAwayState */
typedef struct {
    u32 object;
    u32 out_r8;
    u32 out_r9;
    u32 out_r10;
    u32 out_r11;
    u32 out_r12;
} FlyAwayOut;

/* battle_killObject */
typedef struct {
    u32 r0, r1;
} KillObjectResult;

/* battle_main_8007800 */
typedef struct {
    u32 pauseFlag;
    u32 nibbleLo;
    u32 nibbleHi;
    u32 effectsCount;
} BattleMainResult;

/* battle_moveLinearStepHandler */
typedef struct {
    u32 keep_mask;
    u32 value;
} LinearStepResult;

/* battle_objStateActiveTick */
typedef struct {
    u32 r0;
    u32 nz_value;
    u32 carry_lhs;
    u32 carry_rhs;
} ActiveTickResult;

/* battle_objectDelayThenDestroyState */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;   /* value whose sign/zero give the final N and Z */
    bool carry;
    bool overflow;
} DelayDestroyResult_battle_objectDelayThenDestroyState;

/* battle_objectPhase4WaitStep */
typedef struct {
    bool carry;
    bool overflow;
} WaitStepResult_battle_objectPhase4WaitStep;

/* battle_objectPlayAnimDelayPhaseHandler */
typedef struct {
    u32 resultValue;        /* value returned to the caller; N and Z follow it */
    u32 cmpLeft, cmpRight;  /* a comparison that yields the final C and V */
} AnimDelayResult;

/* How a contact moves a battle object: the panel offset, and whether (or with which flags) it slides */
typedef struct { u32 x, y, extra; } ContactOffset;


/* battle_pickChipAttr_80AA910 */
typedef struct {
    u32 value;
    u32 flag_a;
    u32 flag_b;
} ChipAttrResult;

/* battle_pickFrontTargetPanel */
typedef struct {
    u32 x;  /* r0: panel column in front of the object */
    u32 y;  /* r1: chosen panel row */
    u32 row_code;   /* which row was chosen: the row sum, or the code of the row above or below */
} TargetPanel_battle_pickFrontTargetPanel;

/* battle_pickRandomPanelFromOffsetList */
typedef struct {
    u32 x;      /* chosen panel X, or 0 if there was no candidate */
    u32 y;      /* chosen panel Y; with no candidate, whatever r1 was last left holding */
    u32 count;  /* number of candidate panels */
} PanelPick_battle_pickRandomPanelFromOffsetList;

/* battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C */
typedef struct {
    u32 panel_x;    /* r0: chosen panel's X, or 0 if no panel qualifies */
    u32 panel_y;    /* r1: chosen panel's Y */
} PickedPanel_sub_80DAC0C;

/* battle_pickRandomRowObjectFields_810971A */
typedef struct {
    u32 column_or_count;   /* column of the picked panel, 0 when no panel of the row passes */
    u32 row;               /* its row, when a panel was picked */
} RowPickRegs;

/* battle_pickRandomTargetPanel */
typedef struct {
    u32 x;
    u32 y;
} TargetPanel_battle_pickRandomTargetPanel;

/* battle_runColumnAttackPhase */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 carryA, carryB;
    u32 nzValue;
} ColumnAttackResult;

/* battle_runMoveSubState */
typedef struct {
    step_result handler_result; /* what the handler returned, and the value that gives N and Z */
    bool carry;
    bool overflow;
    bool keeps_carry_overflow;  /* carry and overflow stay as the handler left them */
} MoveSubStateResult;

/* battle_spawnAndConfigureNextObject_80CB080 */
struct SpawnConfigResult {
    u32 first_result;
    u32 second_result;
    u32 third_result;
};

/* battle_spawnObject9BHeader10 */
typedef struct {
    u32 field_address;
    u32 element_or_slot_value;
} SpawnInitResult_battle_spawnObject9BHeader10;

/* battle_spawnPanelObjectAheadAndWait_80E4678 */
typedef struct {
    u32 r4, r6, r7;        /* entry values, restored as the original's pop does */
} PanelTimerTick;

/* battle_tickIntroState_80174BE */
typedef struct {
    u32 value;
    u32 comparisonLeft;
    u32 comparisonRight;
} IntroResult;

/* battle_waitPhaseThenSetCurAction */
struct WaitResult_battle_waitPhaseThenSetCurAction {
    u32 remainingTimer;
    u32 phaseOut;
    u32 cmpLhs;
    u32 cmpRhs;
};

/* chatbox_80425A0 */
typedef struct {
    u32 first_leftover;
    MapTransitionRegs transition;
    bool already_started;
} ChatboxWarpResult;

/* custMenu_matchChipComboPattern */
typedef struct {
    u32 result;
    u32 chip;
    u32 combo_length;   /* number of chips in the matched pattern */
    u32 combo_pattern;             /* scratch registers as the original leaves them */
} ComboMatch;

/* e_linkDispatchSubStateTick_8131C04 */
typedef struct {
    u32 r4, r5, r6, r7;
} CallerRegs;

/* gamestate_runOverworldSceneStep_80055CE */
typedef struct {
    u32 r8, r9, r10, r11, r12;
} OverworldStepRegs;

/* indexByActorTypeAndAIIdxThenDispatch_800F420 */
typedef struct {
    u32 handlerResult;   /* r0 returned by the handler */
    u32 aiIndexOffset;   /* aiIndex << 2, the value of the last lsl */
} AiDispatchResult;

/* link_syncInputs */
typedef struct {
    u32 sequence;     /* r0: outgoing packet sequence number after the increment */
    u32 r2;           /* last unpacked halfword, or what the header handlers left */
    u32 firstEnd;     /* r3: end of the data written to the first player's buffer */
    u32 r5;           /* caller's r5, unchanged */
} LinkSyncResult;

/* mainState_runFrame_8005814 */
typedef struct {
    u32 r8, r9, r10, r11, r12;
} FrameRegs;

/* objectPerFrameUpdate */
typedef struct {
    u32 r0;
    u32 nz_value; /* a value whose N/Z flags match the ones the update leaves behind */
} PerFrameResult;

/* object_collectFilteredPanels */
typedef struct {
    u32 count;
    u32 destination;
    u32 lastValue;
} FilteredPanelResult;

/* object_runPhaseHandler */
typedef struct {
    u32 timer;           /* the object's new Timer value */
    u32 keptPanelBits;   /* all ones unless the destroy handler supplies the two values below */
    u32 tableSlot;
    u32 slotsRemaining;
    bool keepsFlags;     /* carry and overflow stay as they already are */
    bool carry;
    bool overflow;
} RunPhaseHandlerResult;

/* owMapObject_handlePlayerInteract_809D9E0 */
typedef struct {
    u32 movement;
    u32 buttonMask;
} PlayerInteractionResult;

/* rfu_REQ_sendData */
typedef struct {
    u32 r1, r2, r3;
    u32 flagA, flagB;
    u32 nzValue;
} SendDataResult;

/* rfu_tickLinkConnectionState_8146F90 */
typedef struct {
    u32 r1;       /* value the original leaves in r1 */
    u32 nzValue;  /* value with the final N/Z flags */
    u32 cvIndex;  /* final C (bit 0) and V (bit 1) flags */
} LinkUpdateResult_sub_8146F90;

/* scenario_finalizeFrameOrRestart_8005642 */
struct ScenarioRestartResult {
    u32 r0;
    u32 r1;
    u32 r5;
    u32 r7;
    u32 nz_operand; /* value whose N/Z the adapter publishes, like the original's last flag write */
};

/* snakearmRelated_80DEB1C */
typedef struct {
    u32 r0;
    u32 flagValue;
} SnakearmUpdateResult;

/* sprite_setMosaicSize */
typedef struct {
    u32 obj_size, mosaic, size_mask, render_info_address;
} MosaicRegs;

/* sub_810112C */
typedef struct { u32 r1, r3; } SpawnElementLeftovers;


/* sub_810E5B0 */
typedef struct {
    u32 r1;
} CommitPanelResult;

/* sub_810E63C */
typedef struct { u32 r1; } call_sub_810EB5C_result_sub_810E63C;

/* useChipRelated_80127C0 */
typedef struct {
    u32 result;   /* final r0: byte 0x0B of the chip record */
    u32 r6;       /* entry r6, restored by the original's pop */
    AIAttackVars *r7;       /* entry r7 (the attack-vars block), restored by the original's pop */
} UseChipResult;

/* battle_setupCrackPanelEffect */
typedef struct {
    u32 allianceOrPanelX; /* the copied alliance/direction flags, or the panel column if no object was spawned */
    u32 panelY;
    u32 element;
} SetupCrackPanelEffectResult;

/* battle_spawnLinkedObjectOnPanel_80C6EE0 */
typedef struct {
    u32 object;              /* the new object's address, or 0 */
    u32 x_or_link_flag;      /* panel x if nothing spawned, else the linked header flag */
    u32 y_or_header_flags;   /* panel y if nothing spawned, else the new header flags */
    u32 element_or_alliance; /* element if nothing spawned, else the copied alliance and direction */
    BattleObject *source;    /* the object that spawned it */
    u32 flag_value;          /* value that gives the N and Z flags */
} LinkedPanelSpawnOutcome;

/* battle_spawnLinkedType3Object */
typedef struct {
    u32 object;
    u32 element_or_flip;
} LinkedType3Spawn;

/* battle_spawnPanelHitObject_80C82A8 */
typedef struct {
    u32 header_flags;
    u32 alliance;
} PanelHitSpawnResult;

/* aiAttack_spawnChildAttackAtPanel_80D63FC */
typedef struct {
    u32 panel_x_or_flag_bit;
    u32 panel_y_or_flags;
} ChildAttackSpawnValues;

/* ai_spawnStrikeAttackChild_80CCFAC */
typedef struct {
    u32 panel_x_or_flag;   /* panel X, or the flag bit that was set on the new object */
    u32 element_or_facing; /* element, or the alliance and facing copied from the parent */
} StrikeChildSpawn;

/* battle_spawnObject42LinkedToSource */
typedef struct {
    u32 panelXOrFlags;    /* new object's header flags, or panelX if the spawn failed */
    u32 panelYOrFlagBit;  /* the cleared flag bit, or panelY if the spawn failed */
    u32 extraVar;
} Type42SourceLinkResult;

/* battle_spawnType1BStrike */
typedef struct {
    BattleObject *object;   /* the new strike, or NULL if it could not be spawned */
    u32 panelXOrInitValue;  /* the initializer's result, or panelX if nothing was spawned */
    u32 element;
} BStrikeOutcome;

/* TakeZenny */
typedef struct {
    u32 status;
    u32 zenny;
    u32 game_state_address;
    u32 status_copy;
} TakeZennyResult;

/* aiAttack_spawnEffectThenForEachObject_80EFCD8 */
typedef struct {
    u32 kept_bits;
    u32 new_bits;
    u32 spawn_z; /* what spawning the effect at the start of the attack leaves (SpawnedBattleObject.z_or_pool_end), else zero */
} AttackStepResult_aiAttack_spawnEffectThenForEachObject_80EFCD8;

/* ai_CheckSpecialFlagPair_802DCEC */
typedef struct {
    u32 has_flag;
    AIData *ai_data;
} SpecialFlagPairCheck;

/* ai_chargeAttackLaunch */
typedef struct {
    u32 panelXOrZero;        /* 0 after a launch, else the target panel X */
    u32 panelYOrFieldWord;   /* last copied word of the related object after a launch, else the target panel Y */
} ChargeLaunchResult;

/* ai_dispatchPanelArmAttackStep_81116D2 */
typedef struct {
    u32 panel_x;
    u32 panel_y;
    u32 quotient_or_forbidden; /* left by the random pick, otherwise the incoming value */
} PanelArmStepResult;

/* battleObject_checkAIUnk0x48Flag0x80_801597C */
typedef struct {
    u32 value;        /* 1 if the flag bit is set, else 0 (also 0 for a null object) */
    u32 flag_copy;    /* same as value; the entry value for a null object */
    AIData *ai_data;  /* the object's AI data; the entry value for a null object */
} AIUnk0x48FlagCheck;

/* battleObject_processCollisionResultsByMode_801AAC0 */
typedef struct {
    u32 r4;
    u32 r5;
} CollisionResultsRegs;

/* battleObject_runPerFrameUpdate_801AA48 */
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

/* battleObject_scanHitboxesAndSetFlags_80466D8 */
typedef struct {
    u32 flags;
    u32 laterMask;
    u32 mirrorX;
    u32 mirrorY;
    s32 originY;
} HitboxScan;

/* battle_findFarthestClearPanelColumn */
typedef struct { u32 column; bool left_field; } FarthestClearColumn;

/* battle_findPlayerByAlliance_800EB6C */
typedef struct {
    u32 result;  /* 0 if the opposing player is blinded, else 1 */
    bool carry;  /* carry flag the lookup ends with */
} BlindLookup;

/* battle_isObjectInSpecialAiState_80159A2 */
typedef struct {
    bool is_special;
    AIData *ai_data;   /* AI data of the last flag lookup */
} SpecialAiStateResult;

/* battle_selectOpposingAliveActor */
typedef struct {
    u32 panel_x;
    u32 panel_y;
    u32 target;
    u32 attacker;
} OpposingActorChoice;

/* battle_syncEffectSlotBetweenBuffers_802C9EA */
typedef struct {
    RandomChipResult picker;    /* the chip picker's result, or the values left when it does not run */
    bool carry, overflow;
} EffectSlotSync;

/* sprite_updateFlipFromDirection */
typedef struct {
    u32 flipMask;      /* flip bit mask, or 0 for a null object */
    u32 frame;         /* new CurFrame value of the sprite */
    u32 flip;          /* flip bits now set on the sprite */
    u32 sprite;        /* address of the object's sprite data */
    u32 flagsValue;    /* value the N/Z flags reflect */
    bool carry;
    bool overflow;
} UpdateFlipResult;

/* startScreen_runTriggerHandler_802FC9C */
typedef struct {
    u8 pad_00[0xA];
    u16 StateFlags;
} StartScreen_startScreen_runTriggerHandler_802FC9C;

/* subsystem_launchChipTrader */
typedef struct {
    u32 status;
    ScreenFadeResult fade;
} ChipTraderLaunchResult;

/* ai_attackElementChargeStep */
typedef struct {
    u32 value;          /* timer value, or the hit element once the timer has expired */
    u32 scratch_value;  /* passed through, or what the scratch word clear leaves */
    bool carry;
    bool overflow;
} ChargeStepResult_ai_attackElementChargeStep;

/* ai_getTableByteByDifficultyTier_800FE28 */
typedef struct { u32 value; AiTierResult lookup; } AiTierByte;

/* battle_spawnLinkedPanelObject */
typedef struct {
    u32 xOrFlagMask;
    u32 yOrHeaderFlags;
    SpawnedBattleObject spawned; /* the spawn's own result, some of which the caller receives */
} PanelChildSpawn;

/* countNaviFolderChipsWithElement_8120AE8 */
typedef struct {
    u32 count;        /* chips of the element in the folder */
    u32 chip_stride;  /* bytes per chip record, left by the last chip lookup */
    u32 stats_entry;  /* address of the current navi's NaviStats entry */
} NaviFolderElementCount;

/* getBattleObjectEntryField44 */
typedef struct {
    u32 value;      /* field 0x44 of the battle object's entry */
    u32 product;    /* offset of the entry within the table */
    u32 table_base; /* start of the entry table */
} BattleObjectEntryField;

/* link_syncInputs */
typedef struct {
    u32 sequence;        /* sequence number of the outgoing packet */
    u32 lastReceived;    /* last halfword unpacked for the second player */
    u16 *firstEnd;       /* end of the data unpacked for the first player */
} LinkSyncOutput;

/* returnBoolIfAIDataFlagsAreSet_8012F3E */
typedef struct { u32 is_set; AIData *ai_data; } AIDataFlagCheck;

/* ai_attackSpawnFrontPanelTick */
typedef struct {
    u32 callee_value;  /* name id, collision data or spawn result, whichever came last */
    u32 spawn_z;       /* z passed through the child spawn */
} SpawnFrontPanelTickValues;

/* ai_attackStepShoot */
typedef struct {
    u32 panelXOrCollision; /* projectile panel X after a shot, collision data address after the attack starts */
    u32 elementOrFlip;     /* projectile element or owner's alliance/flip after a shot */
} AttackStepShootOutputs;

/* ai_checkPanelForDirection */
typedef struct {
    u32 result;        /* nonzero if the panel meets the requirements; gives N and Z */
    u32 cmp_lhs;       /* compare operands that give the final C and V */
    u32 cmp_rhs;
    u32 row;           /* panel row as the last check passed it back */
} PanelDirectionCheck;

/* sound_previewPlayIfReady */
typedef struct {
    u32 background; /* the fill's result, or the background passed in if nothing was drawn */
    u32 right;      /* the rectangle's right edge, or the width passed in if nothing was drawn */
} PreviewFillResult;

/* aiAttack_tickWindupThenWaitAnim_810E5F4 */
typedef struct {
    u32 last_value;       /* last animation-related value the function worked with */
    u32 sprite_address;   /* sprite data address from the frame lookup, when one was made */
} AiAttack810E5F4Result;

/* battleObject_actionParalyze_80175B8 */
typedef struct {
    u32 flagWord;    /* the paralysis flag bit, or the collision data address after recovery */
    u32 timerWord;   /* the last timer position, addend or object flags produced */
    u32 dataAddress; /* the last table row or AI data address produced */
    bool carry;
    bool overflow;
} ParalysisResult;

/* battle_fadeOutAndDespawnSelfActor_801664E */
typedef struct {
    u32 r0, r1;
    u32 r4, r7;             /* restored to their entry values */
    u32 flag_value;         /* N and Z come from this value */
    u32 add_lhs, add_rhs;   /* ADDS operands that give C and V */
} FadeOutResult;

/* battle_objectStatePendingCommit */
typedef struct {
    u32 object_flags; /* object flags while held, 0 once committed */
    bool overflow;    /* overflow flag left by the sound request, else the one passed in */
} PendingCommitResult;

/* object_checkMovePanel_800F50C */
typedef struct {
    u32 result;          /* 0 if the panel is off the grid or fails the flag test */
    u32 row;             /* second result of the last check made */
    u32 compared, limit; /* operands of the last check's final compare */
    u32 routine;         /* left by the flag test, or the incoming value if it was not run */
    u32 leftover;        /* 0 after the flag test, or the incoming value if it was not run */
} MovePanelCheck;

/* playerObjectMovingToPanelValidityRelated_800E618 */
typedef struct {
    u32 verdict;    /* 1 if the object may move onto the panel, else 0 */
    u32 row;        /* second result of the last panel routine */
} PanelMoveCheck;

/* aiAttack_spawnPanelStrikeRowAhead_80F8E48 */
typedef struct {
    u32 panel_value;  /* row of the invalid panel, or the panel value the last strike handed back */
    u32 element;      /* element handed back by the last strike, else the value passed in */
} StrikeRowResult;

/* aiAttack_spawnTempAttackObjectThenWait_81025A8 */
typedef struct {
    u32 value;  /* attack flag, step value or remaining frames */
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn;  /* what the spawn left, including the carry */
    u32 caller_word;  /* the caller's value, handed back unchanged */
} SpawnThenWaitResult;

/* aiAttack_spawnType4AndWaitStep_81027F4 */
typedef struct {
    u32 boost;             /* step timer limit */
    u32 soundParam;        /* second value of the charge sound; replaced when the attack starts */
    u32 collisionAddress;  /* replaced by the counter-time setup when the attack starts */
    u32 cmpLeft;           /* last comparison: step timer */
    u32 cmpRight;          /* last comparison: limit */
    u32 nzValue;           /* value that decides the N/Z flags */
} SpawnAndWaitTickResult;

/* ai_attackUpdate */
typedef struct {
    u32 exit_keep_mask;          /* all ones while the attack goes on, 0 once it has exited */
    ExitAttackResult exit_state; /* what leaving the attack state produced, else all zero */
    u32 leftover;                /* sweep cell count or exit AI data, else the value passed in */
} AttackUpdateResult_ai_attackUpdate;

/* battleObject_stepPanelXUntilHit_80DAABC */
typedef struct {
    u32 panelRow; /* row from the panel check; 0 once the collision region is cleared */
    u32 damage;   /* damage handed to the burst; unchanged if there was no burst */
} StepPanelXResult;

/* battle_countdownThenSpawnEnemy */
typedef struct {
    u32 value;      /* timer, FuturePanelX or the new state: the last value tested or set */
    bool carry;     /* carry of the timer decrement; false once the teardown has run */
    bool toreDown;  /* the teardown ran, so its carry and overflow stand */
} DespawnCountdownResult;

/* battle_getNaviStatsByte_800A540 */
typedef struct {
    u32 statByte;   /* the navi stat that was read */
    u32 statsEntry; /* address of the PET NaviStats entry, when that source was read */
} NaviStatLookup;

/* battle_rollRewardAndBonus_80AA8E0 */
typedef struct {
    u32 chip_attr;
    u32 bonus;
    bool carry;
    bool overflow;
} RewardRollResult;

/* battle_spawnType4Object0x43OnPanel_80E56D0 */
typedef struct {
    u32 object; /* the new object, 0 if the spawn failed, or panelX when nothing was requested */
    BattleObject *relatedObject;
} SpawnOnPanelResult_80E56D0;

/* battle_tryUpdateObjectSprite */
typedef struct {
    u32 updated;
    u32 flags_or_palette_row;  /* what the last check looked at, or the palette row after the update */
    BattleObject *related_obj;
    u32 palette_record;        /* address of the sprite's palette record, if the update set it */
    u32 last_value;            /* last working value of the sprite update, else the related object's address */
} SpriteUpdateAttempt_battle_tryUpdateObjectSprite;

/* rfu_linkStepInitBlock_803C9DC */
typedef struct {
    u32 status_state;   /* second word reported by the status flag test */
    bool carry;
    bool overflow;
} SetupRfuTransferResult;

/* background_LoadAreaTiles_8047800 */
typedef struct {
    u8 pad_00[8];
    u8 RightColumn; /* tile column just past the right edge of the first tile map */
} AreaBackgroundState;

/* battleObject_chipSelectOverlayTick */
typedef struct {
    u32 r0;
    u32 r3;
    u32 carryA, carryB; /* operands of an ADD that gives the final C and V */
    u32 nzValue;        /* value that gives the final N and Z */
} OverlayResult;

/* battleObject_spawnChildOnPanel_80BD9A2 */
typedef struct {
    BattleObject *object;  /* the new child, or NULL */
    u32 flagsOrPanelY;     /* the child's header flags, or the panel Y if nothing was spawned */
    u32 element;
} PanelChildSpawn_80BD9A2;

/* battle_collectMatchingPatternTiles */
typedef struct {
    u32 count;    /* number of tiles written */
    u32 leftover; /* second value left for the caller */
} PatternTilesResult;

/* navicust_showDialogStore8 */
typedef struct {
    u8 State;
} NaviCustDialogRecord;

/* battleObject_beastSpDialogWaitChatIdle_813709C */
typedef struct {
    u8 State; /* 0x00: dialog step */
} BeastSpDialogRecord;

/* navicust_checkEquipDialogs */
typedef struct {
    u8 MenuState;
} NaviCustMenuRecord;

/* battle_beastSpWaitChatboxFreeStep_813749C */
typedef struct {
    u8 State;
} BeastSpState;


/* navicust_tryPlacePieceOnBoard_8137028 */
typedef struct {
    u8 Status;
    u8 pad_01[4];
    u8 PieceColumn;
    u8 PieceRow;
    u8 pad_07[7];
    u16 unk_0E;
} NaviCustPlacement;

/* _object_updatePanelParameters: what a panel refresh produces besides the writes to the panel. */
typedef struct {
    u32 entityFlags;      /* collision flags of the entities on the panel, 0 off the grid */
    u32 nextEntryOrRow;   /* collision entry after the last one examined, or the lookup's value off the grid */
    u32 remainingMask;    /* entity mask left over from the collision scan */
    u32 lastFlagsOrIndex; /* last collision flags read, or the last index checked off the grid */
    u32 panelFlags;       /* the flags stored in the panel, 0 off the grid */
} PanelFlagsRefresh;

/* battle_loadChipIconSlots_8120458 */
/* One chip pack entry: the seven sort words have a sort value in the high half over the entry's
 * (sort number, code) key in the low half (battle_buildChipPackFromFolderEntries_811FCB8). */
typedef struct {
    u32 BySortNumber;
    u32 ByUnk18;
    u32 ByCode;
    u32 ByCategory;
    u32 ByElement;
    u32 ByCount;
    u32 ByUnk08;
    union {
        u32 CodeBits;    /* OR of the packed chips put in this entry */
        u16 ChipAndCode; /* chip ID and chip code packed together */
    };
} ChipIconListEntry;

/* battle_setWindowStateIfInUse_811BC00 */
typedef struct {
    u32 value;               /* the state byte if the entry was written, else its in-use byte */
    BattleObject *entry;     /* address of the looked-up entry */
    u32 entryOffset;         /* byte offset of the entry from the array base */
    u32 inUseByte;           /* first byte of the entry */
} WindowStateUpdate;

/* battle_spawnObject49 */
typedef struct {
    u32 object;               /* address of the new battle object, 0 if none was created */
    u32 flag_value;           /* the panel column, or 1 once the caller's flag byte has been set */
    u32 panel_y;
    u32 alliance;
    BattleObject *owner;      /* the caller's own object, handed back unchanged */
} SpawnObject49Outcome;

/* battle_statusListClaimSlot_801DC7C */
typedef struct {
    AddStatusResult status;
    u32 request_base;       /* eStruct2035280 after a claim, else the second caller value */
} StatusSlotClaim;

/* countChipsInFolderById_8135184 */
typedef struct {
    u32 matches;
    u32 chip_data_stride; /* bytes per chip data entry, as left by the last chip lookup */
} ChipClassCount;

/* getFolderMegaChipCount */
typedef struct {
    u32 mega_count;
    u32 chip_record_stride; /* bytes per chip record, as the last chip lookup reported it */
} FolderMegaChipCount;

/* replaySpriteFrames_811F24C */
typedef struct {
    u8 pad_00[0xC];
    u8 RevealedFrameCount; /* number of sprite frames to draw */
} SpriteReplayState;

/* replaySpriteFrames_811F24C */
typedef struct {
    u32 Attr01;
    u32 Attr2;
} SpriteReplayFrame;

/* shopBuyMenu_queueScrollArrowOam_804722C */
typedef struct {
    u8 pad_00[5];
    u8 HideScrollArrow; /* nonzero while the scroll arrows are not drawn */
} ShopMenuState;

/* sprite_renderGlyphStack7 */
typedef struct {
    u8 present;     /* nonzero: the line is drawn */
    u8 glyph_index;
} GlyphStackEntry;

/* GetBattleNaviStatsByte */
typedef struct {
    u32 value;          /* the stats byte */
    u32 entry_offset;   /* offset of the Navi's entry in the stats table */
    u32 table_base;     /* address of the stats table */
} NaviStatsByte;

/* battle_clearObjectStatusFlagsAndTimers_801A264 */
typedef struct {
    u32 collision;        /* the object's collision data */
    u32 flags2_collision; /* collision data as reported by the second flag clear */
    u32 flags2;           /* second flag word after clearing */
} StatusClearResult;

/* battle_collectKeyItemCounts */
typedef struct {
    u16 Id;
    u16 Count;
} KeyItemCountRecord;

/* battle_getGatedIndexMask_800A244 */
typedef struct {
    u32 flags;                /* the gated index bits */
    u32 tested_flags;         /* test mask left behind by the per-entry check */
    BattleState *battle_state; /* state pointer left behind by the battle-over check */
} GatedFlagsResult;

/* battle_highlightRowPanels3 */
typedef struct {
    u32 baseColumn;
    highlight_result lastPanel;
} RowHighlight;

/* battle_initVariantSpriteObject */
typedef struct {
    u32 state;
    u32 *variant_table;
} VariantSpriteInit;

/* battle_resetAndInitScene */
typedef struct {
    u32 status;
    u32 init_value;
} SceneStartResult;

/* battle_spawnLinkedObject31 */
typedef struct {
    SpawnedBattleObject spawned;
    BattleObject *parent;
} LinkedObject31Spawn;

/* battle_tryJackIn_8133D64 */
typedef struct {
    u32 reason;     /* JACK_IN_OK or the refusal code */
    u32 soundParam; /* sound parameter in effect when the sound was played */
} JackInResult;

/* chatbox_pushTextLevel_8042128 */
typedef struct {
    u8 pad_00[2];
    u8 FormatFlags; /* how the number is formatted */
    u8 TextSlot;    /* text slot to use; 0 means show the zenny amount */
} TextLevelCommand;

/* submenu_loadSelectedEntry */
typedef struct {
    u32 windowResult;
    u32 slot;
} LoadedEntry;

/* battleObject_queueOamFromTableRow_811FAF4 */
typedef struct {
    u32 next_row;
    u32 attr2_left;    /* attribute 2 if drawn, else the layer or the blink mask */
    u32 layer_left;    /* layer if drawn, else the row as given */
    u32 order_left;    /* list position if drawn, else the table address */
} RowDrawResult;

/* battle_chipEffectDispatcher_80109A4 */
typedef struct {
    u32 value;    /* the chip's value */
    u32 leftover; /* scratch value some handlers leave behind; otherwise the one passed in */
} ChipEffectResult;

/* battle_spawnEStructRecordsFromTable_80465A0 */
typedef struct {
    u32 terminator;   /* address of the ending entry */
    u32 entry_offset; /* table offset of the last entry initialised */
    u32 value;        /* parameter of the last entry initialised */
} EmotionWalkResult;

/* list_loadTwoListsAndCounts_803BA28 */
typedef struct {
    u32 last_list_offset;
    u32 bytes_left;
    u32 end_marker_address;
} ListRefreshResult;

/* object_selectFadeToState8 */
typedef struct {
    u8 pad_00[2];
    u8 State;
} SelectFadeObject;

/* object_selectFadeToState8 */
typedef struct {
    ScreenFadeResult fade;   /* all zero if the fade was not called */
    SoundQueueFlags flags;
} SelectFadeResult;

/* rfu_handleDisconnectMsg */
typedef struct {
    u8 State;
    u8 pad_01[1];
    u8 SubState;
} RfuStatusBlock;

/* rfu_handleDisconnectMsg */
typedef struct {
    RfuClearSlotResult slotResult; /* result of the slot clear, or the slot id and compare flags */
    u32 leftover;                  /* leftover value the caller sees afterwards */
} DisconnectOutcome;

/* rfu_pollSlotDisconnect */
typedef struct {
    u32 addressOrFlags;
    u32 recordOrFlags;
    u32 slotOrSaved;
} DisconnectPollResult;

/* battleObject_spawnOnRelatedDefeat_80C1182 */
typedef struct {
    u32 related_hp;            /* HP of the related object, 0 once it is defeated */
    u32 spawned;               /* 1 if the spawn was requested, else 0 */
    BattleObject *object;      /* the battle object that was checked */
    SpawnedBattleObject spawn; /* what the spawn left; holds the unchanged position if nothing was spawned */
} RelatedDefeatSpawn;

/* GetBattleNaviStatsHword_AllianceFromBattleObject */
typedef struct {
    u32 value;        /* the 16-bit stat */
    u32 table_base;   /* navi stats table base address */
    u32 entry_offset; /* navi index * entry size */
} AllianceStatHword;

/* battleObject_spawnLinkedChildObject_80E7896 */
typedef struct {
    SpawnedBattleObject spawned;
    BattleObject *parent;
} LinkedChildSpawn_80E7896;

/* battle_endAttackWhenFrameFlagSet */
typedef struct {
    u32 status;            /* the frame attributes, or 0 once the attack was exited */
    u32 anim_index;
    u32 sprite_address;
    ExitAttackResult exit; /* what leaving the attack state reports */
} EndAttackOutcome;

/* battle_spawnType4Object6E_80E8396 */
typedef struct {
    u32 slot_address;        /* field list slot, or what the failed spawn left */
    u32 element_or_displaced; /* object pushed out of the slot; the element if nothing spawned */
    u32 spare_value;         /* extra value of the registration, or what the failed spawn left */
    BattleObject *owner;
    u32 flag_lhs, flag_rhs;  /* operands of the addition that gives the carry/overflow flags */
} OwnedObjectSpawn;

/* boss_updateStateByStoryFlags_80A931C */
typedef struct {
    SavedRegs_sub_80A931C saved; /* caller's values, kept across the update */
    SpriteUpdateResult sprite;   /* what the closing sprite update produced */
} BossUpdateResult;

/* object_spawnRelatedChildEffect_80E08C4 */
typedef struct {
    SpawnedBattleObject child;
    BattleObject *parent;
} ChildEffectLinkRecord_80E08C4;

/* setRelatedObject1FromR5 */
typedef struct {
    SpawnedBattleObject spawned;
    BattleObject *parent;
} LinkedSpawn;

/* STWI_send_MS_ChangeREQ */
typedef struct {
    u32 handoff;         /* the refusal status, or the address STWI_start_Command returned to */
    StwiInitResult left; /* the words the last callee leaves for the caller */
    u32 status;          /* nonzero if the request was refused */
    bool carry;
} ChangeRequestResult;

/* petNaviTryGiveElementFolder_8120D10 */
typedef struct {
    u32 code;                 /* one of the ELEMENT_FOLDER_ result codes */
    u32 slot_or_chip_stride;  /* element folder slot, or the chip record size if no folder was needed */
    u32 stats_entry;          /* address of the current navi's NaviStats entry */
} ElementFolderOutcome;

/* rfu_STC_NI_receive_Sender */
typedef struct {
    u8 pad_00[2];
    u8 state;
    u8 pad_03[1];
    u8 phase;
    u8 n;
} LlsfHeader;

/* battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4 */
typedef struct {
    u32 flags;
    u32 ai_data_address;
} NonstandardBoardFlagResult;

/* chatbox_8041EB0 */
typedef struct {
    u32 finished;           /* 1 once the script has moved past this command */
    u32 cursor;             /* script position after this step */
    bool keeps_lock_flags;  /* carry and overflow stay as the player lock left them */
    bool carry;             /* carry to report otherwise */
    bool overflow;          /* overflow to report otherwise */
} ChatboxLockStepResult;

/* chatbox_cmd_playerFixedAnim_8041EE8 */
typedef struct {
    PlayerFixedAnimResult command;
    u32 anim_request;          /* value handed through the animation request */
    OWPlayerObject *player;   /* overworld player the command acted on */
} PlayerFixedAnimRun;

/* cutscene_stepPlayerSpinUntilTarget_8089F40 */
typedef struct {
    u32 step_count;                 /* frames of the spin counted so far */
    u32 z;                          /* the player's new Z coordinate */
    u32 facing_value;               /* what setting the facing direction left behind */
} PlayerSpinProgress;

/* ow_countEntriesAdjacentToPlayer_8142ADA */
typedef struct {
    u32 count;      /* active entries on or next to the player's tile */
    u32 lastTile;   /* tile of the last active entry */
    u32 distance;   /* Manhattan distance to the last active entry */
    u32 rowDelta;   /* |dy| to the last active entry */
} OwAdjacentScan;

/* battleObject_spawnRelatedChildObject_80DFD74 */
typedef struct {
    BattleObject *object; /* the new object, or NULL if the spawn failed */
    u32 header_flag;      /* the flag set on the child; the address of the slot bit map if there is no child */
    u32 header_flags;     /* the child's header flags; the last slot's bit if there is no child */
    u32 z_or_pool_end;    /* the Z coordinate; without a child the end of the object pool */
} RelatedChildSpawn;

/* battleObject_stealChipFromEnemyNavi_8010740 */
typedef struct {
    u32 stolen;
    bool carry;
    bool overflow;
} ChipStealOutcome;

/* battle_findTargetablePanelInOffsets_8026450 */
typedef struct { s8 dx; s8 dy; } PanelOffset_battle_findTargetablePanelInOffsets_8026450;

/* battle_findTargetablePanelInOffsets_8026450 */
typedef struct { u32 column; u32 row; } TargetablePanel;

/* battle_pickFilteredPanelNearEnemy_811606A */
typedef struct {
    u32 resultBits; /* result bits of the picked search pattern entry, or 0 */
    u32 row;        /* picked entry's y value, or the enemy's row if the picker leaves it */
} PickedPanel_battle_pickFilteredPanelNearEnemy_811606A;

/* battle_pickPanelNearClosestEnemy */
typedef struct {
    u32 x;
    u32 y;
} PickedPanelNearEnemy;

/* cutscene_startCameraScript */
typedef struct {
    u32 matrix_value;
    u32 camera_setup_value;
} CameraScriptStartResult;

/* object_endLinkStateAndPlaySfx_803C28A */
typedef struct {
    u32 rfuFlags;
    SoundQueueFlags sound;
} EndLinkSfxResult;

/* object_highlightPanel */
typedef struct {
    highlight_result highlight;
    u32 lookupRoutine;
    u32 checkedIndex;
} PanelHighlight;

/* object_spawnType28LinkedToParent */
typedef struct {
    SpawnedBattleObject outcome;
    BattleObject *parent;
} Type28ChildSpawn;

/* panelFlagCheck_8015D80 */
typedef struct {
    PanelFlagResult_panelFlagCheck_8015D80 panel;
    u32 second_value;              /* picked y, or the last panel check's second result */
    u32 second_mask;               /* all ones when second_value is to be written */
    u32 seed_shl1;                 /* left by the RNG step; only meaningful after a draw */
    bool overflow;                 /* final V flag */
} PanelDraw;

/* sprite_setPositionForIdRange3_8119854 */
typedef struct {
    IdRangeLoopEnd loop;
    u32 xOrFlagByte;     /* x if the last id was moved, else its in-use byte */
    u32 yOrEntryAddress; /* y if the last id was moved, else its entry address */
    u32 entryOffset;     /* table offset of the last id's entry */
    u32 spriteBlock;     /* sprite sub-block of the last entry moved */
} IdRangePlacement;

/* aiAttack_chargeAndArmStrike_80FCA4E */
/* What the charge step hands back to its caller. */
typedef struct {
    u32 value;                          /* frames left, or the hit element once armed; decides N and Z */
    bool carry;
    bool overflow;
} ChargeArmResult;

/* battle_aiPickRandomRowObject */
/* Status of this AI step, plus the three further values the picker leaves behind
 * (the incoming ones when the picker is not called). */
typedef struct {
    u32 status;
    u32 attribute;
    u32 leftover_a;
    u32 leftover_b;
} AiRowPickResult;

/* aiAttack_clearInvulnerabilityAndExit_80EEB18 */
typedef struct {
    u32 value;            /* the counted-down timer, or 0 after leaving the attack */
    u32 pointer_or_flags; /* left by the invulnerability clear or the attack exit */
    u32 object_flags;     /* left by the invulnerability clear or the attack exit */
    u32 ai_data;          /* left by the AI flag clear or the attack exit */
    u32 flag_a, flag_b;   /* operands of the addition that gives the final condition flags */
} AttackExitResult;

/* aiAttack_releaseDollThunderStrike_8110416 */
typedef struct {
    u32 hit_element;
    u32 extra_flag_result; /* 1 if the helper object was flagged, else the address of its stored pointer */
} DollThunderRelease;

/* ai_attackLand */
typedef struct {
    u32 exitDataKeepMask;
    u32 exitDataBits;
    u32 aiDataKeepMask;
    u32 aiDataBits;
} AttackLandResult;

/* ai_attackObjectTimerUpdate */
typedef struct {
    u32 value;   /* entry value, the hit frame bit, the new hit count, or what leaving the attack left */
    u32 address; /* entry value, the sprite's address, or what leaving the attack left */
} AttackTimerResult_ai_attackObjectTimerUpdate;

/* ai_attackRecoveryStep */
typedef struct {
    u32 dataPtr;      /* collision data or AI data pointer last used */
    u32 objectFlags;  /* object flags last written */
    u32 aiData;       /* AI data pointer last used */
} AttackRecoveryValues;

/* ai_attackRecoveryStep */
typedef struct {
    u32 timeLeft;                 /* also decides the N and Z flags */
    ExitAttackResult leave;       /* what leaving the attack state keeps or replaces, and the C flag */
    AttackRecoveryValues values;  /* the working values from before leaving */
} AttackRecoveryOutcome;

/* ai_attackStepTimer */
typedef struct {
    u32 value;        /* timer value of this frame, 0 once the attack is left */
    u32 ai_data;      /* what leaving the attack hands back, else the incoming value */
    u32 keep_mask;    /* all ones when the two values below stay as they were */
    u32 object_flags;
    u32 ai_data_copy;
    bool carry;
    bool overflow;
} AttackStepResult_ai_attackStepTimer;

/* ai_attackWaitForObjectTimer */
typedef struct {
    u32 value;                 /* frames left while waiting, 0 once the attack has ended */
    ExitAttackResult leftover; /* what leaving the attack hands back; while waiting, it keeps the earlier values */
    u32 flag_addend_a;         /* the two addends whose sum gives the final condition flags */
    u32 flag_addend_b;
} WaitForObjectResult;

/* ai_chargeThenSpawnLinkedObject_80EE060 */
typedef struct {
    u32 word;
    u32 extra;
    u32 extraKeptBits;
} ChargeSpawnOutcome;

/* battleObject_spawnChildFromParent_80C47EC */
typedef struct {
    ChildSpawnRegs values;
    u32 after_z;
} Type1ChildOutcome;

/* battleObject_spawnType3C7LinkedToR7_80DE112 */
typedef struct {
    u32 x_or_flag_bit;
    u32 y_or_flags;
    u32 z;
} SpawnType3C7Outcome;

/* battleObject_updateSpriteAnimIfChanged_801BCD0 */
typedef struct {
    AnimUpdateResult update;  /* the two values and the N/Z source */
    u32 paletteRecord;        /* address of the palette record from the sprite update */
    u32 lastUpdateValue;      /* last value the sprite update leaves */
    u32 carryAddend;          /* x such that x + x gives the final C and V */
} SpriteAnimRefresh;

/* battle_collectShuffledMatchingPanels */
typedef struct {
    u32 count_or_required_flags;
    u32 last_index_or_forbidden_flags;
} ShuffledPanels;

/* battle_spawnAndLinkTypeF_80E1620 */
typedef struct {
    u32 x_left;         /* the spawner's leftover, or the new object's header flags once linked */
    u32 y_left;         /* the spawner's leftover, or the header flag that was set once linked */
    u32 z_left;         /* the spawner's leftover */
    u32 flags_value;    /* value the condition flags are taken from */
} LinkedSpawnResult;

/* battle_spawnExtraVarsObject */
typedef struct {
    spawn_extra_regs pair;
    u32 third;
} SpawnExtraOutcome;

/* fade_tick_80064BE */
typedef struct {
    u32 handler_value;     /* what the step or teardown handler returned */
    u32 slot_kept_mask;    /* all ones when the handler's own slot result stands */
    u32 slot_value;        /* otherwise: what the second palette fill returned */
} FadeTickResult;

/* menu_handleStartAndDpad_8125594 */
typedef struct {
    u32 obj_off;       /* the value the handler was entered with */
    SubMenu *menu;     /* the menu object the handler was entered with */
    u32 list_index;    /* selected list index, if the cursor routine ran */
    u32 wrap_flag;     /* wrap setting, if the cursor routine ran */
} MenuInputResult;

/* object_spawnType4Obj7Linked_80E0D98 */
typedef struct {
    SpawnChildResult_sub_80E0D98 child;
    SpawnedBattleObject spawned;
} LinkedSpawn_sub_80E0D98;

/* object_updateSpriteTimestop */
typedef struct {
    TimestopResult timestop;
    u32 palette_record;
    u32 last_value;
    bool carry;
    bool overflow;
} SpriteTimestopOutcome;

/* aiAttack_strikeFrontPanelsTick_80F1A60 */
typedef struct {
    StrikeTickOutcome outcome;
    u32 effectHeight;   /* height of the spawned effect; countdown ticks hand it on unchanged */
} StrikeTickReport_80F1A60;

/* ai_attackFireAndWaitState */
typedef struct {
    u32 secondValue; /* left by the spawn or the attack exit, else unchanged */
    u32 spawnParam;  /* left by the spawn or the attack exit, else unchanged */
} FireAndWaitResult;

/* ai_getVersionedParamPair */
typedef struct { u32 params; u32 ai_data; } VersionedParamPair;

/* dollThunderAttack_update_80EE110 */
typedef struct {
    u32 spawn_x;
    u32 spawned;
    u32 boost_timers;
    u32 damage;
} DollThunderSpawn;

/* dollThunderAttack_update_80EE110 */
typedef struct {
    DollThunderResult status;
    DollThunderSpawn spawn;
} DollThunderOutcome;

/* aiAttack_pickTargetPanel_810EEDE */
typedef struct {
    u32 panel_x;
    u32 panel_y;
} PanelPick_aiAttack_pickTargetPanel_810EEDE;

/* battleObject_destroy_80170E4 */
typedef struct {
    u32 spriteFrame;        /* current frame reported by the sprite flip */
    u32 flipOrMemberCount;  /* sprite flip bits, replaced by the battle-over check's count when it runs */
    u32 sprite;             /* address of the object's sprite data */
} BattleObjectDestroyLeftovers;

/* crow_decrementCounter */
typedef struct {
    u32 remaining;
    u32 previous;
} CrowCounterStep;

/* submenu_clearSelectedFieldElements */
typedef struct {
    SetFieldsResult set_result;
    u32 id_low;
    u32 row;
} ClearSelectedEntryResult;

/* aiAttack_moveToFuturePanelStep_8100BC6 */
typedef struct {
    u32 value;          /* frames left, 0 once the attack has ended; also decides N and Z */
    u32 data;           /* data pointer left by the flag or exit routines */
    u32 flags;          /* object flags left by the flag or exit routines */
    u32 keep_mask;      /* how much of the fourth scratch value survives */
    u32 ai_data;        /* bits put into the fourth scratch value */
    bool carry;
    bool keeps_overflow; /* overflow stays as the callees left it, else it is cleared */
} MoveStepResult_aiAttack_moveToFuturePanelStep_8100BC6;

/* aiAttack_tickDurationThenExit_80F4274 */
typedef struct {
    ExitAttackResult leaving; /* what leaving the attack state handed back; its first member starts as the incoming value */
    bool carry;
    bool overflow;
} AttackTickResult_aiAttack_tickDurationThenExit_80F4274;

/* ai_attackLeapToTargetPanel */
typedef struct {
    u32 r1;
    u32 r3;
} LeapResult;

/* ai_attackStepMovement */
typedef struct {
    u32 value;     /* remaining step time, or the hit element on landing */
    u32 flag_lhs;  /* operands for the flags the adapter sets (CMP lhs, rhs) */
    u32 flag_rhs;
} attack_step_result_ai_attackStepMovement;

/* ai_stepAttackWindup */
typedef struct {
    u32 timer_value;
    bool carry;
    bool overflow;
} WindupResult_ai_stepAttackWindup;

/* ai_sweepAdvanceStep */
typedef struct {
    u32 value;            /* time left while counting down, else the hit element just set */
    bool timer_running;   /* true if the step timer has not run out yet */
} SweepStepResult;

/* ai_twoPhaseAttackUpdate */
typedef struct {
    u32 value;                  /* timer count, new phase, or 0 after leaving the attack; gives N and Z */
    ExitAttackResult leftovers; /* object data, C flag and flag words, in the form leaving the attack reports them */
} TwoPhaseAttackResult;

/* battle_objectRunState */
typedef struct {
    bool carry;
    bool from_handler;
} RunStateCarry;

/* battle_setHitElementFromScratchTile */
typedef struct {
    u32 element;
    bool carry;
    bool overflow;
} ScratchHitElement;

/* Screen rectangle of a sprite object, with the world-space offsets added to
 * its top-left corner; layout as this function uses it. */
typedef struct {
    u32 left;            /* 0x00 */
    u32 top;             /* 0x04 */
    u8 pad_08[4];
    u32 right;           /* 0x0C */
    u32 bottom;          /* 0x10 */
    u8 pad_14[4];
    u32 worldOffsetX;    /* 0x18 */
    u32 worldOffsetY;    /* 0x1C */
} SpriteScreenBox;

/* Owner of the view a sprite is drawn in; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x10];
    Rec_sprite_worldToScreenPos_view *view;    /* 0x10 */
} SpriteViewOwner;

/* initFlyToPlayer */
typedef struct {
    u32 state;      /* r0: CUR_STATE_UPDATE, which sets N and Z */
    u32 flagMask;   /* r1: 2, the bit OR-ed into the object's header flags */
    u32 zTarget;    /* operands of the last flag-setting SUBS (zTarget - zValue); C and V come from it */
    u32 zValue;
} FlyInitResult;

/* The panel that an AI attack's panel chooser picked (choose_ai_target_panel) */
typedef struct {
    u32 x;    /* 0: no panel fits */
    u32 y;
} AiPanelPosition;

/* aiAttack_chargeWithBlinkingFrontHighlight_8108B82 */
typedef struct {
    u32 value;                          /* 0 on the first call, else the timer or the expiry signal */
    bool carry;
    bool overflow;
} PanelWarningResult;

/* aiAttack_commitMoveToTargetPanel_80F5F98 */
typedef struct {
    u32 value;     /* the function's return value; N and Z are set from it */
    bool waiting;  /* the step timer is still running */
} CommitResult;

/* aiAttack_countdownThenSetHitElement_80F5FD4 */
typedef struct {
    u32 value;
    u32 cmpLhs;
    u32 cmpRhs;
} ElementTimerResult;

/* aiAttack_holdDurationThenExitTick_8108BEC */
typedef struct {
    u32 value;          /* attack duration, remaining time, or 0 after leaving the attack */
    u32 flag_value;     /* value whose negative/zero flags the tick leaves behind */
    u32 leftover;       /* passed through while holding; on exit, what leaving the attack state left */
    u32 keep_mask;      /* all ones while the two values below are to be kept as they were */
    u32 object_flags;   /* object flags reported on exit, else 0 */
    u32 ai_data;        /* AI data pointer reported on exit, else 0 */
    bool carry;
    bool overflow;
} HoldTickResult;

/* aiAttack_illusionCommitPanelMove_80F5CF0 */
typedef struct {
    u32 value;          /* remaining step time, or the new hit element after the move */
    bool countingDown;  /* true while the step timer has not run out */
} CommitPanelMoveResult;

/* aiAttack_issueFrontPanelAttackTick_8108BC2 */
typedef struct {
    u32 value;     /* timer value or state that the tick ends on */
    bool carry;
    bool overflow;
} FrontPanelTickResult_aiAttack_issueFrontPanelAttackTick_8108BC2;

/* aiAttack_moveToFuturePanelStep_8108B38 */
typedef struct {
    u32 value;          /* remaining frames while counting down, else the next step */
    bool countingDown;  /* the step timer has not run out yet */
} AttackStepResult_sub_8108B38;

/* aiAttack_stayOnPanelAndWait_8106238 */
typedef struct {
    bool carry;
    bool overflow;
} AttackWaitResult_aiAttack_stayOnPanelAndWait_8106238;

/* aiAttack_tickStepTimerAndExpire_80F5FC0 */
typedef struct {
    u32 previousTimer;
    u32 value;
} StepTimerTick;

/* aiAttack_tickWindupTimer_80F602E */
typedef struct {
    u32 value;           /* the function's result, which the N/Z flags follow */
    u32 cmpLhs;          /* operands of a compare that yields the final C and V flags */
    u32 cmpRhs;
} WindupResult;

/* aiAttack_waitThenMoveToFuturePanel_80F5E70 */
typedef struct {
    u32 value;          /* ticks left while waiting, else the next step offset */
    bool timer_running; /* the step is still waiting */
} StepTimerResult_sub_80F5E70;

/* aiAttack_windupSoundAndTimerTick_8106208 */
typedef struct {
    bool carry;
    bool overflow;
} WindupOutcome;

/* aiAttack_woodElementStep */
typedef struct {
    u32 value;
    u32 cmp_lhs;
    u32 cmp_rhs;
} WoodStepResult;

/* ai_attackCommitStep */
typedef struct {
    u32 value;           /* timer left while waiting, else the next step value */
    bool timerRunning;   /* true while the step timer has not expired */
} AttackStepResult_ai_attackCommitStep;

/* ai_attackSlideUpdate */
typedef struct {
    u32 r0;
    u32 nzValue;          /* value whose N/Z flags match the original's */
    u32 addLhs, addRhs;   /* an addition that reproduces the original's C/V flags */
} SlideResult_ai_attackSlideUpdate;

/* ai_attackSpawnEffectStep */
typedef struct {
    u32 value;
    u32 nzValue;      /* a value with the wanted N and Z flags */
    u32 addA, addB;   /* an addition with the wanted C and V flags */
} SpawnEffectStepResult;

/* ai_attackStepArrive */
typedef struct {
    u32 value;    /* timer left while waiting, else the next-step hit element */
    bool waiting; /* the step is still in progress */
} AttackStepArriveResult;

/* ai_attackStepMoveIntoPanel */
typedef struct {
    /* the step timer, or the charged hit element once the timer has run out */
    u32 value;
    /* what setting the moving flag returns, or the incoming values if no move was made */
    u32 collision_data;
    u32 collision_flags;
    /* carry of the countdown; clear after a move */
    bool carry;
    /* a move leaves the overflow flag as its calls left it; the countdown clears it */
    bool moved;
} MoveIntoPanelResult;

/* ai_attackStepVanishAndStrike */
typedef struct {
    bool carry;
    bool overflow;
} VanishStepResult;

/* object_playSfxAndWait */
typedef struct {
    u32 frames_left;
    u32 old_timer;
} SfxWaitResult;

/* t3_0x9e_updateCollisionObject_80D9024 */
typedef struct {
    u32 r0;
    u32 r1;
    u32 collision;   /* r7 */
    u32 nzValue;     /* value that reproduces the final N and Z flags */
} CollisionObjectUpdate;

/* copyParallelArrayEntry_8010940, battle_shiftHandSlotsDown_801092C */
enum {
    HAND_SLOT_COUNT = 6    /* entries in each array: the gap from one array to the next */
};

/* Seven parallel arrays with one entry per hand slot, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 unk_02[HAND_SLOT_COUNT];
    u16 unk_0E[HAND_SLOT_COUNT];
    u16 unk_1A[HAND_SLOT_COUNT];
    u16 unk_26[HAND_SLOT_COUNT];
    u16 unk_32[HAND_SLOT_COUNT];
    u8 unk_3E[HAND_SLOT_COUNT];
    u8 unk_44[HAND_SLOT_COUNT];
} HandSlotArrays;

/* aiAttack_startOrTickStepPhase_80F7DBA */
typedef struct {
    u32 spawn_link;
    u32 spawn_element;
} attack_step_out;

/* aiAttack_advanceMoveAndArrive_80F3DC0 */
typedef struct {
    bool carry;
    bool overflow;
} MoveStepResult;

/* What BattleObject.ExtraWord60 points to: parameters in ROM, one layout for each kind of object. */
/* battle_objectRunDestroyStep_80CFB2C */
struct DestroyBurstParams {
    u8 pad_00[3];
    u8 BurstKind;       /* 0x03: kind of each explosion effect */
    u16 DestroySound;   /* 0x04: sound effect of the last explosion */
};

/* battle_stateCheckPanelDestroy */
struct PanelDestroyParams {
    u8 unk_00;
    u8 Anim;            /* 0x01 */
    u8 pad_02[2];
    u8 Flags;           /* 0x04 */
};

/* battleObject_runDestroySequence_80CDBE8 */
struct DestroySequenceParams {
    u8 pad_00[4];
    u8 DeathFlags;      /* 0x04 */
};

/* off_814230C: soulWeapons_apply_8142510 */
typedef struct {
    u16 unk_00;
    u8 unk_02;
    u8 unk_03;
} SoulWeaponTargetEntry;

/* The request list of a board: its event flags and script position (battle_stepEventScript). */
typedef struct {
    u8 pad_00[0x28];
    u32 useCounter;      /* 0x28 */
    const u32 *cursor;   /* 0x2C: next word of the event script */
} EventScriptObject;

/* chipSelect_tryApplyListEntryOp_803AE2A, battle_tryConfirmAction */
typedef struct {
    u8 pad_00[0x13];
    u8 State;            /* 0x13 */
} ChipSelectMenu;

/* battle_clearActiveChipIfMegaGiga_8027F6A */
typedef struct {
    u8 unk_00;
    u8 ActiveChipSlot;   /* 0x01 */
} ActiveChipSelection;

/* checkScrambledCounter_8047366, storeObfuscatedRandomToken_804733C */
typedef struct {
    u8 pad_00[0x30];
    u32 ScrambledCounter;   /* 0x30: stored inverted, with its check value */
} ScrambledCounterRecord;

/* chatbox_initTextWindowGfx_804C348 */
typedef struct {
    u8 pad_00[16];
    u8 unk_10;
    u8 pad_11[2];
    u8 unk_13;
} FlashScreenRecord;

/* chipTrader_gatherFlaggedChips_804BDB4 */
typedef struct {
    u16 chipId;
    u8 pad_02[4];
} ChipTraderListEntry;
typedef union {
    u32 words[2];
    u8 counts[8];        /* one counter per rarity */
} ChipTraderRarityCounts;

/* e_queuePacketEntry: a table of streams, each a run of two-byte packet payloads */
typedef struct {
    u8 first;
    u8 second;
} PacketStreamRecord;
typedef const PacketStreamRecord *PacketStream;

/* sub_803BF70 */
typedef struct {
    u8 pad_00[8];
    u8 EntryIndex;       /* 0x08 */
    u8 pad_09[9];
    u8 TableIndex;       /* 0x12 */
} MenuScriptState;

/* The scene context of a board cutscene: battleObject_updateFromCurAction_80A7354, step_board_cutscene_anim */
typedef struct {
    u8 pad_00[7];
    u8 unk_07;
    u8 pad_08[1];
    u8 unk_09;           /* 0x09: 1 while the current action runs */
    u8 pad_0A[0x72];
    s32 TargetX;
    s32 TargetY;
    s32 TargetZ;
} BoardCutsceneContext;

/* initMapTilesState_803037c: one map's entry in a callback table */
typedef struct {
    u32 PutTile;
    u32 MapLoad;
    u32 RedrawWindow;
} MapCallbacks;

/* eventScene_fill3x3TileGrid_8129104 */
typedef struct {
    u16 Cells[3];
    u8 pad_06[0x18];
} EventSceneGridRow;
typedef struct {
    u8 pad_000[0x1D8];
    EventSceneGridRow Grid[3];
} EventSceneGridObject;

/* sprite_repackAndQueueTiles_811F5DC: each source row holds two adjacent tiles */
typedef struct {
    u32 tiles[2][8];
} SpriteTileRow;

/* rfu_STC_NI_initSlot_asRecvDataEntity */
typedef struct {
    u16 Command;
    u8 pad_02[2];
    u32 EntryBuffer[4];  /* guest addresses; the first is the buffer base */
    u32 RequestCopy;
    u16 Config;
    u8 pad_1A[7];
    u8 FrameFlags[4];
    u8 pad_25[8];
    u8 Mode;
    u16 EntrySize;       /* bytes per sub-buffer */
    u32 RequestSize;
} RecvDataEntity;

/* gfx_writeHalfwordPairTwice_8117B5C */
typedef struct {
    u16 first;
    u16 second;
} GraphicsEntryPair;

/* STWI_send_DataRxREQ */
typedef struct {
    u32 errorOrReturnAddress;  /* the refusal code, or the return address of the started command */
    u32 sioControlOrCallback;  /* the ready callback or work address when refused, else the SIO control value */
    u32 callbackOrOldIme;      /* what STWI_init left when refused, else the previous interrupt master enable */
    u32 flagValue;             /* value the N and Z flags describe */
    bool carry;
} StwiDataRxResult;

/* aiAttack_fireAtPanelAndSetTimer_80EE66E */
typedef struct {
    u32 boostLevel;     /* 0 if the difficulty tier is 0, else the boost2 byte */
    u32 initFlag;       /* the init flag the spawn was given */
    u32 totalDamage;    /* the damage the spawn was given */
} FireAtPanelResult;

/* aiAttack_landAndSpawnImpactEffect_80EE92C */
typedef struct {
    u32 value_keep_mask;  /* dropped on the landing frame, which leaves zero */
    u32 list_head_or_slot_map; /* what spawning the effect leaves (SpawnedBattleObject), else zero */
    u32 height_keep_mask;   /* dropped when the effect is spawned */
    u32 spawn_height;       /* height of the spawned effect, else zero */
} LandingChanges;

/* aiAttack_launchAndMoveTick_80F97C0 */
typedef struct {
    u32 r0;
    u32 r4;
    u32 cmp_lhs;       /* SET_FLAGS_CMP(cmp_lhs, cmp_rhs): sets C and V */
    u32 cmp_rhs;
    u32 result_flags;  /* SET_FLAGS_NZ(result_flags): sets N and Z last */
} AttackTickResult_aiAttack_launchAndMoveTick_80F97C0;

/* aiAttack_moveToTargetPanelAndFlashPattern_80F975A */
typedef struct {
    u32 value;
    u32 flag_value;                      /* decides the negative and zero flags */
    bool carry;                          /* the step never leaves a signed overflow */
    HighlightRegionLeftovers leftovers;
} AttackStep_sub_80F975A;

/* aiAttack_reserveAdjacentPanelAndStartMove_80F42F6 */
typedef struct {
    u32 value;       /* 8 if the slide started, 0 if the attack ended; sets N and Z */
    u32 dataPointer; /* collision data after a slide start, else what ending the attack left */
    bool carry;
    bool overflow;
} StartMoveResult;

/* aiAttack_slideTowardTargetColumnTick_80F441C */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmp_a, cmp_b;
} SlideResult_aiAttack_slideTowardTargetColumnTick_80F441C;

/* ai_attackPanelStrikes */
typedef struct {
    u32 anim_name_or_flip;  /* the animation's name ID, or what the last strike spawn handed back for its X */
    u32 slot_or_element;    /* the panel shuffle's result, or the last strike spawn's element */
} AttackPanelStrikesResult;

/* ai_attackStepFire */
typedef struct {
    u32 targetColumn;
    u32 spawnResult;
    u32 spawnParams;
    u32 damage;
} AttackStepShot;

/* ai_attackTwoPanelsAheadOfTarget */
typedef struct {
    u32 panelRow;
    u32 panel_y_or_header_flags;
    u32 element_or_alliance;
} TwoPanelsAheadResult;

/* ai_chargeShotSpawnObject_80D5D34 */
typedef struct {
    u32 panelXOrInitResult;
    u32 element;
} ChargeShotSpawnResult;

/* ai_fire3RandomOffsetShots */
typedef struct {
    u32 value;          /* frames until the next shot, shots left, or 0 when done */
    u32 spawnOutFirst;  /* first value handed back by the shot spawn */
    u32 spawnOutThird;  /* third value handed back by the shot spawn */
} Fire3ShotsResult;

/* ai_getOpposingPlayerPanelCode_8101584 */
typedef struct {
    u32 code;     /* matched table code, or 0 */
    u32 panel_y;  /* the found player's panel Y */
} PanelLookup_sub_8101584;

/* ai_scanFrontPanelsForTargets */
typedef struct {
    u32 rowOrFlagBit;
    u32 panelYOrHeaderFlags;
    u32 elementOrAllianceFlip;
    u32 loopEnd;
} FrontPanelTargetScanResult;

/* ai_setHitElementForAttack */
typedef struct {
    u32 r0, r1, r2, r6, r7;
} HitElementResult;

/* battleObject_applyEmotionShaderIfCounterReady_8016CA4 */
typedef struct {
    u32 mood;     /* the player's mood if it was queried, else the value passed in */
    u32 leftover; /* last working value of the check that ended the function */
} EmotionShaderResult;

/* battleObject_glideThenLandOnFuturePanel_80180EC */
typedef struct {
    u32 timer; /* frames left, 0 when the object has landed */
    u32 y, z, step_x; /* while it moves; then what spawning the hit left */
    u32 timer_before;
} MovementResult;

/* battleObject_spawnDimmingRegionThenDestroy_80DC588 */
typedef struct {
    u32 result_value;   /* the value the update returns; N and Z follow it */
    u32 cmp_a, cmp_b;   /* a compare of these gives the carry and overflow flags to leave */
    u32 spawn_aux1;     /* first extra value of the region spawn, else as passed in */
    u32 spawn_aux2;     /* second extra value of the region spawn, else as passed in */
} ObjectUpdateResult_sub_80DC588;

/* battleObject_stepFuturePanel_80C2EC4 */
typedef struct {
    u32 row_or_aux;          /* off field: the row; else the panel check's second result */
    u32 check_result;        /* gives N and Z */
    u32 compare_lhs;         /* compare that gives C and V */
    u32 compare_rhs;
} PanelStepOutcome_battleObject_stepFuturePanel_80C2EC4;

/* battle_dispatchAIActionByAction_80A7E4C */
struct AIActionOut {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
};

/* battle_objectDelayThenDestroyUpdate */
typedef struct {
    u32 value;     /* frames left on the countdown, or the new state once it has run out */
    u32 phase;     /* phase to report back to the caller */
    bool carry;    /* carry of the countdown subtraction, else as passed in */
    bool overflow; /* signed overflow of the countdown subtraction, else as passed in */
} DelayDestroyResult;

/* battle_objectRunActionHandler */
typedef struct {
    u32 value;                /* main result of the path taken */
    u32 detail;               /* secondary result of the path taken */
    BattleState *battleState; /* left over from the battle-over check */
    u32 flagValue;            /* value that decides the N and Z flags */
    bool carry;
    bool overflow;
} BattleActionResult;

/* battle_objectWaitPhaseHandler */
typedef struct {
    u32 value;      /* last value the handler produced */
    u32 phase;      /* the phase set on the first frame, otherwise the caller's value */
    bool carry;
    bool overflow;
} WaitPhaseResult_battle_objectWaitPhaseHandler;

/* battle_runTransition_8125444 */
typedef struct {
    u32 entity;       /* address of the battle submenu */
    u32 tile_end_col; /* end column of the tile redraw, if one ran */
    u32 last_object;  /* address of the redrawn object, if a redraw ran */
} BattleTransitionResult;

/* battle_scanChipSeq_80295C8 */
typedef struct {
    u32 result_chip; /* resulting chip on success, 0 on failure */
    u32 scan_value;  /* on success: start offset; on failure: last value checked against */
} SeqScanResult;

/* battle_setupObjectSpriteFromEntry */
typedef struct {
    SpriteSetupResult_battle_setupObjectSpriteFromEntry setup;
    u32 palette_table;
    u32 sprite_block;
} EntrySpriteOutcome;

/* battle_spawnLinkedChild2E */
typedef struct {
    BattleObject *child;      /* the new battle object, or NULL */
    u32 z_or_pool_end;        /* left by the spawn: the Z coordinate, or the end of the pool when it is full */
} LinkedChild2ESpawn;

/* battle_spawnObject56LinkedToOwner_80C44A8 */
typedef struct {
    linked_spawn_result linked;
    u32 z_or_pool_end; /* from the spawn: the Z coordinate, or the end of the pool if it is full */
    BattleObject *owner;
} Object56Spawn;

/* battle_spawnType4Obj24WithPanelList_80E2FE8 */
typedef struct {
    PatternSpawnResult values;
    u32 scratch_keep;
    u32 scratch_value;
} PatternSpawnOutcome;

/* battle_stepPreActionWait */
typedef struct {
    u32 actor_type_or_mask;
    u32 collision_address;
} PreActionWaitResult;

/* battle_updateWaitTimerPhase */
typedef struct {
    u32 timerValue;   /* delay just loaded, or the timer after this frame's countdown (0 on expiry) */
    u32 phaseValue;   /* new phase on the first call, otherwise the caller's value */
    bool carry;
    bool overflow;
} WaitTimerResult_battle_updateWaitTimerPhase;

/* battle_waitPhaseHandler */
typedef struct {
    u32 last_value;   /* last value the handler worked with */
    u32 phase_value;  /* new phase on the first frame; otherwise the incoming value, left alone */
} WaitPhaseResult_battle_waitPhaseHandler;

/* chatbox_804247C */
typedef struct {
    u32 status;
    u32 fade_params;
    u32 fade_slot_offset;
} StartBattleCommandResult;

/* chatbox_processPurchaseIfNotOwned */
typedef struct {
    bool not_owned;
    u32 item_id;
    u32 code;
} ChatboxProcessPurchaseCheck;

/* chatbox_scriptStepSyncPlayerTextState_8041F44 */
typedef struct {
    u32 nextScript;            /* script position after this command */
    u32 anim_request;  /* value handed back by the animation request */
    u32 playerObject;          /* address of the overworld player if it was updated, else the value passed in */
} SyncPlayerTextStateResult;

/* groundmanMinigame_finishAfterMove_809316C */
typedef struct {
    u32 still_running;
    u32 z;
} GroundmanFinishStep;

/* groundmanMinigame_handleABInput_8092F76 */
typedef struct {
    u32 handled;
    u32 velocity;       /* from the bounce step or the entry clearing, else the incoming value */
    u32 acceleration;   /* from the bounce step or the entry clearing, else the incoming value */
    u32 limit;          /* from the bounce step or the entry clearing, else the incoming value */
} ConfirmCancelResult;

/* groundmanMinigame_setupVelocityOnTimerExpiry_8092FD2 */
typedef struct {
    u32 keep_going;
    u32 r4, r5, r6, r7;
} GroundmanRoutineResult;

/* groundmanMinigame_updateTileMove_80930A4 */
typedef struct {
    u32 keep_mask;
    u32 value;
} Leftover;

/* groundmanMinigame_updateTileMove_80930A4 */
typedef struct {
    u32 keep_going;
    Leftover last_value;
    Leftover last_param;
    Leftover last_address;
} GroundmanMoveResult;

/* matchHalfwordPatternEntry_802961A */
typedef struct {
    u32 value;   /* the record's value on a full match, else 0 */
    u32 detail;  /* the run's offset on a full match, else the record halfword that differed */
} HalfwordMatchResult;

/* minigame_groundmanStartMotionToPlayerCell_809319C */
typedef struct {
    u32 value;
    bool carry;
    bool overflow;
} GroundmanCountdownResult;

/* object_applySelfCollision_8019F44 */
typedef struct {
    u32 value;          /* damage, 1 after paralysis, or the bug setter's result */
    u32 bug_packed;     /* packed bug parameter, else the incoming high parameter */
    u32 collision_addr; /* collision data the bug was written to, else the incoming value */
    u32 flag_value;     /* value that gives the final N and Z */
    bool carry;
    bool overflow;
} SelfDamageOutcome;

/* object_blinkThenSetState8_811CD60 */
typedef struct {
    u32 value;  /* frames left, or the value the step stored last */
    u32 flags;  /* the object's flags after the flicker */
    u32 toggle; /* the flag bits that it flipped */
    u32 timer;  /* the timer before this frame, if it ticked */
    bool ticked;
} BlinkResult;

/* object_checkPanelParameters */
typedef struct {
    PanelCheckResult_object_checkPanelParameters check;
    bool carry;              /* C of the wanted-set compare, clear if it did not run */
    bool overflow;           /* V of the wanted-set compare, clear if it did not run */
    bool keeps_lookup_flags; /* no compare ran: the lookup's C and V stand */
} PanelTest;

/* object_createAIData */
typedef struct {
    Rec_eAIData *block;        /* the newly claimed AIData block, or NULL if all slots are taken */
    u32 passThrough;  /* caller's value, handed back unchanged */
} AIDataAlloc;

/* object_flyOffFieldInitVelocities */
typedef struct {
    u32 xVelocity;
    u32 speed;       /* horizontal speed selected by Param1 */
    bool v;          /* V flag as left by the last object_getFrontDirection */
} FlyOffResult;

/* object_orHighCollisionFlagsForMaskedEntities */
typedef struct {
    u32 combinedFlags;
    CollisionData *nextEntry;
    u32 remainingMask;
    u32 lastFlags;
} CollisionFlagsResult;

/* object_runSubStateHandler_811CD94 */
typedef struct {
    u32 sound_param;
    u32 sound_param_mask;
    u32 sprite_block;
    u32 sprite_block_mask;
} SubStateLeftovers;

/* object_spawnHiteffect */
typedef struct {
    HitEffectResult result;
    u32 sound_param;    /* replaced by the spawner's leftover when a spark is spawned */
    u32 pool_value;     /* likewise */
} HitEffectOutcome;

/* object_updateSprite */
typedef struct {
    struct updateSprite_out result;
    u32 palette_record;
    u32 frame_data;
    u32 carry_overflow;
} ObjectSpriteUpdate;

/* ow_player_shiftUntilCountdownExpires_80931CA */
typedef struct {
    u32 stillShifting;      /* 1 while the countdown is running, 0 once it has expired */
    u32 shiftedZ;
} OWPlayerShiftStep;

/* rfu_updateSendRecvTargets */
typedef struct {
    u32 last_value;     /* last slot table offset, send-target result or receive slot address */
    u32 table_address;  /* link table address reported by the send-target changes */
} LinkUpdateExit;

/* spawnGuardianObject */
typedef struct {
    BattleObject *object; /* NULL when no object slot was free */
    u32 slot_or_panel_x;
    u32 displaced_or_panel_y;
    u32 spare_or_spawn_arg;
    bool carry;
    bool overflow;
} GuardianObjectSpawn;

/* submenu_handleCursorAndABInput_812ECAC */
typedef struct {
    u32 last_row;   /* index of the bottom visible row */
    u32 wrap;       /* cursor wrap mode */
} SubmenuCursorInfo;

/* aiAttack_arriveAtFuturePanelStep_80F531C */
typedef struct {
    u32 value;          /* timer or next action; the N and Z flags follow it */
    u32 collision_data;
    u32 object_flags;
    bool just_landed;   /* the overflow flag is then the one the collision update left */
    bool carry;
} HopLandingResult;

/* aiAttack_beginMoveToChosenPanelStep_80F52A8 */
typedef struct {
    u32 result;   /* r0 */
    u32 cmp_lhs;
    u32 cmp_rhs;
    u32 zn_value;
} AttackStepOut;

/* aiAttack_moveToFuturePanelThenExit_80FC792 */
typedef struct {
    u32 collisionOrAiData;
    u32 panelYOrAiData;
} MoveToFuturePanelLeftovers;

/* aiAttack_moveToTargetPanelTick_810721C */
typedef struct {
    u32 value;          /* the remaining step time, or the hit element just armed */
    bool stillCounting; /* the step timer has not run out yet */
} StepResult_aiAttack_moveToTargetPanelTick_810721C;

/* ai_attackChargeStrike */
typedef struct {
    u32 value;                          /* 0 on setup, else time left or the expiry value */
    bool carry;
    bool overflow;
} ChargeStrikeResult_ai_attackChargeStrike;

/* ai_attackElementStep */
typedef struct {
    bool carry;
    bool overflow;
} AttackElementStep;

/* ai_attackPanelStrikeStep */
typedef struct {
    u32 value;         /* positive and nonzero, or 0 on the hit tick */
    u32 calleeMask;    /* all ones on the hit tick, else 0 */
    bool carry;
} StrikeStepResult_ai_attackPanelStrikeStep;

/* ai_attackStepElementCharge */
typedef struct {
    bool fired;
    bool carry;
} ChargeStepResult_ai_attackStepElementCharge;

/* ai_hitElementAttackTwoPanelsStep_80F5366 */
typedef struct {
    u32 value;
    u32 timer;
    u32 delta;
} TwoPanelsStepResult;

/* ai_tickChargedAttack */
typedef struct {
    u32 returnValue;
    u32 nzValue;
    u32 cmpLeft;
    u32 cmpRight;
} ChargeTickResult;

/* ai_updateFrontStrikeAttack */
typedef struct {
    u32 value;
    bool carry;
    bool overflow;
} FrontStrikeResult_ai_updateFrontStrikeAttack;

/* ai_updateStepAttack */
typedef struct {
    u32 timer;              /* step timer after this frame, 0 after leaving the attack */
    u32 data_pointer;       /* collision data, AI data, or the value held before */
    u32 flags_keep_mask;    /* which bits of the previous object flags value survive */
    u32 object_flags;       /* object flags to merge in */
    u32 ai_data_keep_mask;  /* which bits of the previous AI data value survive */
    u32 ai_data;            /* AI data address to merge in */
    u32 exit_mask;          /* all ones when the attack state was left */
    bool carry;
    bool keeps_overflow;    /* the overflow flag stays as the callees left it */
} StepAttackOutcome;

/* battle_aiAttack_stepGlide_80FE1B4 */
typedef struct {
    u32 r0;
    u32 add_a;
    u32 add_b;
} MotionStepResult;

/* aiAttack_chargeBlinkFrontPanelsStep_80F4ECC */
typedef struct {
    u32 value;                          /* main result of the frame */
    u32 panel_row;                      /* row passed to the highlight, else unchanged */
    HighlightRegionLeftovers region;    /* what the highlight left, else unchanged */
    u32 alliance;                       /* side of the highlighting object, else unchanged */
    u32 flag_value;                     /* value the N and Z flags describe */
    bool carry;
    bool overflow;
} AttackStepResult_sub_80F4ECC;

/* aiAttack_moveToFuturePanelThenExit_80F4FA8 */
typedef struct {
    u32 framesLeft;            /* step timer value; 0 after leaving the attack. N and Z follow it */
    u32 collisionData;
    u32 objectFlags;
    u32 aiDataKeepMask;        /* all ones: the AI data value stays as the calls left it */
    u32 aiData;
    u32 collisionUpdatedMask;  /* all ones when the collision panels were updated */
    bool carry;
    bool keepOverflow;         /* overflow stays as the collision update left it */
} MoveExitResult;

/* aiAttack_waitDurationThenArmHitTick_80F4F88 */
typedef struct {
    u32 value;
    u32 nzValue;      /* value that the N/Z flags describe on return */
    u32 addendA;      /* an addition of these two yields the C/V flags on return */
    u32 addendB;
} AttackTimerResult;

/* ai_attackCommitPanelStep */
struct CommitStepResult {
    u32 value;            /* timer left while counting, else the hit element set */
    bool still_counting;  /* the timer has not run out yet */
    u32 held_ai_data;     /* caller's values, handed back unchanged */
    u32 held_ai_state;
};

/* ai_attackFrontSwingStep */
typedef struct {
    u32 value;          /* spawned effect object, or the timer / hit element */
    u32 effect_height;  /* effect height on the first frame, else as passed in */
    bool carry;
} SwingStepResult;

/* ai_attackTeleportToTargetStep */
typedef struct {
    u32 value;              /* value the step hands back to its caller; also decides N and Z */
    bool keepsCalleeFlags;  /* carry and overflow stay as the collision panel update left them */
    bool countdownCarry;    /* carry of the timer countdown; false when the callee's flags are kept */
} TeleportStepResult_ai_attackTeleportToTargetStep;

/* ai_chargeHighlightPanels */
typedef struct {
    u32 value;
    HighlightRegionLeftovers leftovers;
    u32 cmpLhs, cmpRhs;   /* compare operands that give the carry and overflow flags */
    u32 nzValue;          /* value that gives the N and Z flags */
} ChargeStepResult_ai_chargeHighlightPanels;

/* battleObject_updateSlidingHit_80D62E8 */
typedef struct {
    u32 r0;
    u32 nzValue;   /* value whose N/Z flags match the ones the original leaves */
} UpdateResult_sub_80D62E8;

/* battle_scanPanelRunEnd */
typedef struct {
    u32 r4;
    u32 r6;
    u32 r7;
} scan_panel_run_end_saved;

/* startFadeShakeTransition_802774C */
typedef struct {
    u32 sound_param;       /* value from the camera shake setup, handed on to each sound call */
    ScreenFadeResult fade; /* what starting the screen fade reported */
} FadeTransitionResult;

/* t3_showFullScreenBackground */
typedef struct {
    u32 left_value; /* value left in r0 */
    u32 nz_value;   /* value the N/Z flags reflect on exit */
} FullScreenBgResult;

/* chatbox_takePendingValueOrPadRows_3006C3C */
typedef struct {
    u32 value;
    u32 *dstRow;
    u32 clearedWord;
    u32 cursor;
    s32 row;
    u32 lastPixelWord;
    u32 rowCount;
} TakeOrPadResult;

/* sprite_lookupTileStepOffset_3006F74 */
typedef struct {
    u32 next; /* address of the record advanced by the step for its kind */
    u32 kind; /* byte 1 of the record; handed back to the caller */
} TileStep;

/* chatbox_skipRows */
typedef struct {
    u32 scriptCursor;
    u32 dstAdvance; /* bytes the output pointer moves forward */
    u32 rowIndex;
    u32 rowCounter;
    u32 lastRowValue; /* result for the last skipped row */
    u32 rowCount;
} ChatboxSkipResult;

/* chatbox_printNumber */
typedef struct {
    u32 nextScript, dst, cursor, slot, count_or_last_word, digits, printed;
} ScriptNumberResult;

/* get_variantOffsetPtr */
typedef struct {
    u32 data;    /* entry address advanced by the variant's offset */
    u32 variant; /* variant number read from the entry's second byte */
} VariantPtr;

/* sprite_skipTileDescriptorByType_3006F5C */
typedef struct {
    u32 next_address; /* descriptor address advanced past this entry */
    u32 type_index;   /* descriptor type, byte 1 of the descriptor */
} TileDescriptorSkip;

/* chatbox_dispatchByEntryByte1_3006DA4 */
/* A command in the glyph stream: its kind picks what is drawn. */
typedef struct {
    u8 Opcode;
    u8 Kind;
} GlyphCommand;

/* chatbox_dispatchByEntryByte1_3006DA4 */
/* What the command stream goes on with. */
typedef struct {
    u32 next;
    u32 glyphs_drawn;
    u32 glyph_number;
} GlyphCommandResult;

/* sub_3006CA8 */
typedef struct {
    const u8 *next_entry; /* the entry after this one */
    u32 old_counter;      /* counter 1C before the update, else the incoming value */
} EntryAdvance;

/* getOffsetTableEntryOrInlinePtr_3006F24 */
typedef struct {
    u32 address;
    u32 lhs;
    u32 rhs;
} EntryAddress;

/* getMapCellTileIds_80305E4 */
typedef struct {
    u32 first;              /* first layer's tile id */
    u32 second;             /* second layer's tile id */
    TilemapHeader *tilemap; /* tilemap the ids were read from */
    u32 row_offset;         /* byte offset of the cell's row within a layer */
    u32 row_bytes;          /* size of one row of a layer */
} CellTileIds;

/* setBGTileIdsBlocks1And2_8030628 */
typedef struct {
    u32 endBlock;  /* block index after the last one written */
    u32 rowOffset; /* byte offset of the written row within a block */
} SetBGTileIdsResult;

/* bg_fillTilemapRect_3005EBA */
typedef struct {
    u32 y;     /* final row counter */
    u32 cell;  /* last cell byte offset; OFF_MAP_BITS if the last cell was off-map */
    u32 x_end; /* x0 + width */
    u32 y_end; /* y0 + height */
} FillRectResult;

/* _GetRandomRelativePanelFiltered */
/* What the picker leaves for its caller. The match count also sets the flags:
 * the original's last flag-setting instruction is a move of the count. */
typedef struct {
    u32 panel_x; /* picked panel x, or the count (zero) if nothing matched */
    u32 panel_y; /* picked panel y, or what the last panel check left */
    u32 match_count;
    u32 last_check_mask; /* all ones if nothing matched: the last panel check's leftover stays */
    u32 abs_quotient;    /* |RNG / count|, or zero if nothing matched */
} RelativePanelResult;

/* battle_pickRandomOpposingPanel_8016004 */
typedef struct {
    u32 x;       /* panel column, or 0 if there was no panel to pick */
    u32 y;       /* panel row */
    u32 side;    /* the object's alliance, flipped when the panel is not past the object */
    u32 notPast; /* 1 if the object's column is at or past the chosen column */
} RandomPanel;

/* ow_updateMarkerProj */
typedef struct {
    u32 finished;   /* 1 once the travel counter reaches the end */
    u32 travel;     /* travel counter that was compared against the end */
    u32 size_vel;   /* size velocity after acceleration (16.16) */
    u32 size_accel; /* size acceleration */
    u32 size_limit; /* upper bound of the size (16.16) */
} MarkerProjResult;

/* aiAttack_moveToFuturePanelThenArmHit_80F4CB4 */
typedef struct {
    u32 value;             /* timer value, or the step just armed */
    u32 collision_data;    /* address of the object's collision data after a move */
    u32 flags;             /* flags word after a move */
    bool carry;
    bool keeps_overflow;   /* false: overflow is cleared */
} AttackStepResult_aiAttack_moveToFuturePanelThenArmHit_80F4CB4;

/* aiAttack_spawnMarkerAndWaitTick_80F4008 */
typedef struct {
    u32 value;               /* step timer, or the hit element once the wait is over */
    u32 actorTypeOrMask;     /* left by the counter time setup, else as at entry */
    u32 aiDataAddress;       /* left by the counter time setup, else as at entry */
    u32 collisionAddress;    /* left by the counter time setup, else as at entry */
    u32 compareLhs;          /* the compare that leaves the carry and overflow flags */
    u32 compareRhs;
} AttackTickResult_aiAttack_spawnMarkerAndWaitTick_80F4008;

/* aiAttack_windupAndStrikeFrontPanel_80FC51C */
typedef struct {
    u32 value;
    u32 keep_mask;
    u32 actor_type_or_mask;
    u32 ai_data_address;
    u32 collision_address;
    u32 cmp_left;
    u32 cmp_right;
} WindupStrikeResult;

/* ai_attackChargeFrontPanel */
typedef struct {
    u32 value;                            /* scratch object address, timer left or next state */
    bool carry;
    bool overflow;
} ChargeFrontPanelResult;

/* ai_attackChargeThenHit */
typedef struct {
    u32 value;     /* loaded duration, remaining frames, or the hit value */
    bool carry;
    bool overflow;
} ChargeThenHitResult;

/* ai_attackWaitDurationThenExitStep_80F4CFA */
typedef struct {
    bool carry;
    bool overflow;
} AttackWaitResult_ai_attackWaitDurationThenExitStep_80F4CFA;

/* ai_chargeAttackStep */
typedef struct {
    u32 status;
    u32 detail;
    u32 first_coord;
    u32 second_coord;
    bool carry;
    bool overflow;
} ChargeStepResult_ai_chargeAttackStep;

/* ai_woodAttackChargeTick */
typedef struct {
    u32 value;          /* timer left, next attack step, or the object to destroy */
    u32 detail;         /* linked phase, timer table address or destroy state */
    u32 element;
    u32 spawn_arg;
    u32 last_result;    /* decides N and Z */
    bool carry;
    bool overflow;
} ChargeTickResult_ai_woodAttackChargeTick;

/* startscreen_renderTrigger_802F624 */
/* Start screen state bytes, layout as this function uses it. */
typedef struct {
    u8 State;    /* 0x00: selects the start screen state handler */
    u8 Substate; /* 0x01: step within that state */
} StartScreenStateRecord;

/* ai_attackNextStep_80F8A9C */

/* ow_releaseMapObject */
typedef struct { u32 status, detail1, detail2, detail3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_releaseMapObject;

/* addMail_802f238 */
typedef struct {
    u32 shift_index; /* shift source index after the loop, or the mail id base if nothing moved */
    u32 last_value;  /* last entry moved, or the companion flag's byte address if nothing moved */
} AddMailResult;

/* aiAttack_initColonelVarsAndTarget_810168C */
typedef struct {
    u32 actionResult;         /* what entering the attack action returns */
    AIAttackVars *paramsSlot; /* what loading the attack parameters returns */
} ColonelAttackSetup;

/* aiAttack_stepMoveToTargetPanel_810CB78 */
typedef struct {
    u32 step_value;
    u32 panel_y;
} TargetPanelStepValues;

/* aiAttack_tickAnimAndExitState_8112EC4 */
typedef struct {
    ExitAttackResult exit_state; /* its first member carries the animation status when the attack goes on */
    u32 anim_attributes;
} AttackTickResult_aiAttack_tickAnimAndExitState_8112EC4;

/* ai_aimRowTargetStartAttack */
typedef struct {
    u32 r1, r3;
} AimRowTargetResult;

/* ai_attackStepChooseFrontPanel */
typedef struct {
    u32 step_value;
    u32 object_address;
} ai_panel_result;

/* ai_attackStepOntoPanel */
typedef struct {
    AttackStepResult_ai_attackStepOntoPanel step;
    u32 keepSpriteMask;
    ObjectSprite *frameSprite;
} AttackStepOutcome_ai_attackStepOntoPanel;

/* ai_bossInitAttack0 */
typedef struct {
    u32 attackSlotValue; /* attack slot value left by starting attack 0 (cleared) */
    u32 attackVarsAddr;  /* address of the attack vars in the boss's AI data */
} BossInitAttack0Result;

/* ai_bossInitAttackVarsSlot4_8100580 */
typedef struct {
    u32 attackSlotValue;   /* slot value used when the attack action was set */
    u32 attackVarsAddress; /* address of the object's attack vars */
} BossSlot4AttackInit;

/* ai_chargeShotAttackStep */
typedef struct {
    u32 r1;
    u32 r4;
} charge_step_result;

/* ai_checkActorNearbyOrTimeoutScript */
typedef struct {
    u32 value; /* the search's sum, the timeout count, or 0 after moving on */
} ScriptCheckResult;

/* ai_dashAttackInit */
typedef struct {
    u32 last_value;
    u32 last_address;
} DashAttackInitResult;

/* ai_decideAttackPattern */
typedef struct {
    u32 savedValue;
    u32 stateAddress;
} BossAttackChoice;

/* ai_initAttackVarsAndSetAttack0B_80F4AFE */
typedef struct {
    u32 setAttackResult;      /* what starting the attack returned */
    AIAttackVars *damageVars; /* attack vars the damage was loaded into */
} InitAiAttackResult;

/* ai_initBeastOutAttack */
typedef struct {
    BattleObject *actor; /* acting object after the chip attempt */
    u32 keptMask;        /* bits of the second result left as the last call made them */
    u32 chipLeftover;    /* second result of the chip attempt, when it started an attack */
} BeastOutSetup;

/* ai_initColonelAttack */
typedef struct {
    u32 set_attack_value;        /* what starting the action returned */
    AIAttackVars *loaded_params; /* what loading the attack parameters returned */
} ColonelAttackInitResult;

/* ai_initColonelPanelAttack */
typedef struct {
    u32 attack_result_ai_initColonelPanelAttack; /* what starting the attack action returns */
    AIAttackVars *attack_params;                 /* what loading the attack parameters returns */
} ColonelPanelInitResult;

/* ai_killrEyeStep */
typedef struct {
    u32 detail;
    u32 flag_lhs;
} KillrEyeStepOutcome;

/* ai_pickAttackChip */
typedef struct {
    u32 result;
    u32 last_value;
    u32 r2_mask;   /* all ones: r2 = CHIP_ID_READY_CHK; zero: r2 keeps the callee's value */
    u32 flags_lhs; /* N, Z, C, V are those of CMP(flags_lhs, flags_rhs) */
    u32 flags_rhs;
} PickResult;

/* ai_pickRandomMatchingPanels */
typedef struct {
    u32 object;
    AIAttackVars *ai_vars;
} PanelPickResult_ai_pickRandomMatchingPanels;

/* ai_pickRandomPanelTarget */
typedef struct {
    u32 x;
    u32 y;
} PanelTarget_ai_pickRandomPanelTarget;

/* ai_prepareTargetedAttack */
struct ai_attack_prep_result {
    u32 r1, r5, r8, r9, r10, r11, r12;
};

/* ai_stepPanelAttack */
typedef struct {
    u32 last_value, object_address;
    u32 kept_first, kept_second, kept_third;
} PanelAttackResult;

/* ai_tryUseSelectedChip */
typedef struct {
    u32 used;                    /* 1 if the selected chip was used, else 0 */
    u32 chip_stat_or_min_frames; /* the chosen chip's stat, or the frame threshold if too early */
    u32 has_chip;                /* 0 when no chip is selected */
} ChipUseResult;

/* battleObject_initElement_80C96C8 */
typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} sub_80C96C8_result;

/* battleObject_initMovingAttackOnPanel_80D9870 */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
} MovingAttackInitResult;

/* battleObject_initSpawnAndLaunch_80CF3DC */
typedef struct {
    u32 r0;
    u32 r7;
    u32 nzValue; /* a value whose N/Z flags match the ones the original leaves */
} SpawnInitResult_sub_80CF3DC;

/* battleObject_initSpriteAndCollision_8011504 */
typedef struct {
    u32 created;              /* 1 if the object got its collision data, else 0 */
    CollisionAlloc collision; /* the allocation, with the value the last step leaves behind for the caller */
} SpriteCollisionInit;

/* battleObject_pickRandomOtherPanel_80CF332 */
typedef struct {
    u32 x; /* panel column, or 0 if no panel qualified */
    u32 y; /* panel row, or 0 if no panel qualified */
} PickedPanel_sub_80CF332;

/* battleObject_pickRandomPanelTarget_80E8C44 */
typedef struct {
    u32 column;
    u32 row;
    u32 packedPanel;
    u32 quotientOrExcluded;
} PanelPickRegs;

/* battleObject_releaseChipSlotsIfReady_812996C */
typedef struct {
    u32 r4, r5, r6;
} TableWalkResult;

/* battleObject_runCollisionGatedAction_80D0868 */
typedef struct {
    u32 r0;
    u32 r2;
    u32 nzValue;
    u32 addA;
    u32 addB;
} UpdateResult;

/* battleObject_runSubmenuInputHandler_81337E8 */
typedef struct {
    u32 menu, ai_arg, list_last_row, list_wrap;
} submenu_tick_result;

/* battleObject_spawnChildInheritingPanel_80E07E0 */
typedef struct {
    u32 object;  /* spawned object, or 0 if none was made */
    u32 element; /* element given to the spawn */
} SpawnResult;

/* battleObject_spawnLinkedPanelChild_80E5F78 */
typedef struct {
    u32 object;  /* the spawned object, or 0 if the spawn failed */
    u32 element; /* the child's element, handed back to the caller */
} SpawnChildResult_sub_80E5F78;

/* battleObject_tryStartChipAttack_8112600 */
typedef struct {
    u32 started;                 /* 1 = attack started, 0 = not started */
    u32 chip_stat_or_min_frames; /* the chosen chip's stat, or the frame gate when it is too early */
    u32 hasChip;                 /* 0 = no chip selected for use */
} ChipAttackResult_battleObject_tryStartChipAttack_8112600;

/* battleObject_updateCollisionPerFrame_80C8100 */
typedef struct {
    u32 object; /* r5 */
    u32 arg8;   /* r8 */
} CollisionStepResult;

/* battle_ai_pickWeakestEnemy_810A1B4 */
typedef struct {
    BattleObject *best; /* chosen enemy, or NULL if none is weak enough */
    u32 threshold;      /* HP of the chosen enemy, or the starting value if none was chosen */
} EnemyPick;

/* battle_ai_setupAttackOnTargetPanel_810CF4A */
typedef struct {
    u32 result;   /* 1 if the chip was set up against the target panel, else 0 */
    u32 detail;   /* the limit that refused the chip, else what the lookup left */
    u32 has_chip; /* the lookup's selected-chip indicator */
} TargetPanelAttackSetup;

/* battle_attackChooseAndReservePanel_810D280 */
typedef struct {
    u32 last_value;
    u32 last_address;
} attack_result;

/* battle_customScreenChipUseAnimStep */
typedef struct {
    S20364C0 *screen; /* custom screen object the step ended with */
    u32 record_word2; /* words of the queued graphics record */
    u32 record_word3;
    u32 keep_words; /* all ones when no graphics record was queued */
} ChipUseAnimResult;

/* battle_getObjectPanelXY */
typedef struct {
    u8 x;
    u8 y;
} PanelXY;

/* battle_initBeastOutAttack_8112E34 */
typedef struct {
    u32 kept_first;
    u32 actor;
} BeastOutAttackRegs;

/* battle_initFadeToBattleResult_80094DA */
typedef struct {
    u32 data_address; /* fade parameters or object memory entry; else the incoming value */
    u32 slot;         /* fade slot offset or active object bitfield entry */
} FadeToResultLeftovers;

/* battle_initFlyToPanelAttack */
typedef struct {
    u32 r0;
    u32 flag_value;
} FlyToPanelInitResult;

/* battle_objectDispatchByType_802BEB4 */
typedef struct {
    u32 menuAddress;
    u32 animState;
} MenuDispatchResult;

/* battle_objectStepCollision */
typedef struct {
    u32 r0;      /* r0 on return */
    u32 r7;      /* r7 on return */
    u32 nzValue; /* value whose N/Z flags match the ones left on return */
} CollisionStepResult_battle_objectStepCollision;

/* battle_pickRandomPanelIgnoringColumn */
typedef struct {
    u32 column;
    u32 row;
} PanelPick_battle_pickRandomPanelIgnoringColumn;

/* battle_pickRandomRegionPanel */
typedef struct {
    u32 panel_x, panel_y;
} PickedPanel_battle_pickRandomRegionPanel;

/* battle_runBattleIntroSpawnStep_80091F0 */
typedef struct {
    u32 r4;
    u32 r6;
    u32 r7;
} IntroPreservedRegs;

/* battle_runFadeFrame */
typedef struct {
    u8 unk_00;
    u8 State;
} BattleFadeState;

/* battle_scanObjectPanelPattern */
typedef struct {
    u32 column;
    u32 row;
} ScanPanelResult;

/* battle_slideToOwnPanelSetup */
typedef struct {
    u32 division_remainder;
    u32 panel_width;
    u32 division_magnitude;
} SlideSetup;

/* battle_spawnChipAttackObjectKind5D */
typedef struct {
    u32 object; /* spawned object, or 0 */
    u32 element;
} SpawnChipResult;

/* battle_spawnKindEffect40AtObjectPos */
typedef struct {
    u8 unk_00;
    u8 State;
    u16 Counter;
    u8 pad_04[4];
    u16 PosX;
    u16 PosY;
} KindEffectSpawner;

/* battle_spawnKindEffect40AtObjectPos */
typedef struct {
    u32 extraCoord; /* extra argument: the Y position when swapped, else 0 */
    KindEffectResult dispatch;
} SpawnedKindEffect;

/* battle_spawnObj5bWithChipFields */
typedef struct {
    u32 object; /* spawned object, 0 if none was free */
    u32 element;
    BattleObject *owner; /* the spawned object's related object */
} SpawnObj5bResult;

/* battle_spawnObject59 */
typedef struct {
    u32 object; /* the spawned object, or 0 if none could be spawned */
    u32 element;
    u32 parent;
} SpawnObject59Result;

/* battle_spawnType4LinkedCopy_80E7008 */
typedef struct {
    u32 object; /* new object, or 0 if none could be spawned */
    u32 element;
    u32 parent; /* the caller's object, restored after the spawn */
} LinkedCopySpawn;

/* battle_spawnType4Object27WithParent_80E3242 */
typedef struct {
    BattleObject *object; /* the spawned object, or NULL if none could be spawned */
    u32 element;
    BattleObject *parent;
} SpawnedChild;

/* battle_startAiAttackA */
typedef struct {
    u32 set_attack_result;     /* result of entering the attack action */
    AIAttackVars *damage_vars; /* attack vars returned by the damage load */
} StartAiAttackResult;

/* battle_startFadeWhenChatFlag80Clear_8007F14 */
typedef struct {
    bool carry;
    bool overflow;
} ChatFadeConditions;

/* battle_startSlideToChosenPanel_810C544 */
typedef struct {
    bool has_dx; /* true: the original leaves r1 = dx on this path */
    u32 dx;
} AttackStepResult_battle_startSlideToChosenPanel_810C544;

/* battle_stateDispatchKind0ThenWaitCrossNet_8009DC8 */
typedef struct {
    KindEffectResult effect; /* what the kind-effect dispatch leaves behind */
    u32 carriedValue;        /* takes the dispatch's last argument when the dispatch runs */
} SubPhaseStepResult;

/* battle_state_tick_811EE98 */
typedef struct {
    const Rec_sub_811F0C8_impl_table *table;
} CursorTablePointer;

/* battle_tickStepTimerAndExitAttack_810D466 */
typedef struct {
    u32 exit_value; /* left by ending the attack (the AI data pointer or a flag-clearing leftover) */
    u32 ai_data;    /* the AI data pointer, when ending the attack provides it */
} AttackTimerExitOutputs;

/* battle_tryStartChipAttack_810BDC4 */
typedef struct {
    u32 started;
    u32 chip_stat_or_min_frames;
} chip_attack_result;

/* battle_type23ObjectInit_80BE7BC */
typedef struct {
    u32 r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7, r8, r9, r11, r12;
} ActionRegs;

/* battle_type23ObjectInit_80BE7BC */
typedef struct {
    u32 r4, r6, r7;
} SavedRegs_sub_80BE7BC;

/* battle_useSelectedChipIfReady_810A6F4 */
typedef struct {
    u32 used;           /* 1 if the chip was used, else 0 */
    u32 selection_info; /* second value of the chip selection, or the frame threshold if too early */
    u32 has_chip;       /* the selection's "a chip is selected" value */
} UseChipResultView;

/* bg_call3005EbaFixedArgs_8029D80 */
typedef struct {
    u32 tile_offset;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
} probe_result;

/* chatbox_8040D5C */
typedef struct {
    u32 tile; /* Digit plus one, or zero for a blank. */
    u32 remainder;
    u32 started;
} ChatDigitStep;

/* chatbox_80423DC */
typedef struct {
    u8 pad_00[2];
    u8 amount_index;
    Rec_chatbox_give_zenny_amount_addr amounts[];
} GiveZennyScript;

/* chatbox_80423DC */
typedef struct {
    u32 next_script;         /* script position just past the awarded amount */
    GiveZennyResult deposit; /* what adding the Zenny left behind */
} ChatboxGiveZennyResult;

/* chatbox_8042F10 */
typedef struct {
    u32 found;   /* r0: 0 when the id is in the table, 1 otherwise */
    u32 last;    /* r1: last table word read (0 at the terminator, the id on a match) */
    u32 text_id; /* r3: id computed from the chatbox's first text parameter */
} ChatboxTableLookup;

/* chatbox_stepContextScript_8047028 */
typedef struct {
    u8 textSpeed; /* 0x00 */
    u8 pad_01[0x11];
    u16 repeatFlag; /* 0x12: nonzero selects the repeat dialogue */
    u8 pad_14[0x10];
    u16 *textArchive; /* 0x24 */
} ShopMenuRecord;

/* chipSelect_selectedSlotChipHasAttr20_802A394 */
typedef struct {
    u32 hasAttr20;
    u32 chipTableStride; /* left by the chip data lookup, else the value passed in */
} SelectedChipAttrCheck;

/* e_dispatchStateHandler */
typedef struct {
    u32 value; /* what the dispatcher returns */
    u32 state; /* state offset after the handler ran */
} DispatchResult_e_dispatchStateHandler;

/* folderEdit_step_813388C */
typedef struct {
    SubMenu *menu;     /* the submenu object, as the B-press handler leaves it */
    u32 list_last_row; /* bottom visible row from the list cursor handler */
    u32 list_wrap;     /* wrap mode from the list cursor handler */
} FolderEditStepResult;

/* initPetSelectScreen_811EF28 */
typedef struct {
    u8 State;
    u8 pad_01[0xF];
    u16 BgColumn; /* tile column the PET background is drawn at */
} PetSelectScreen;

/* link_checkRecordStage4_803E34C */
typedef struct {
    u32 status;
    u32 columns_left;
    u32 row_step_or_mask; /* row distance, or the flag mask when the flag row fails */
} RecordCheck;

/* link_checkTwoRecordsForState8_812DF00 */
typedef struct {
    u32 r0, r1, r2, r3, r4;
    u32 flagLeft, flagRight;
} LinkWaitResult_sub_812DF00;

/* link_runModeHandlerAndFadeStep_812DD2C */
typedef struct {
    u32 r2;
    u32 r4;
    u32 r5;
    u32 r6;
} FadeExit;

/* link_stateMachineRunStep_8144250 */
typedef struct {
    u32 status; /* packed link status word */
    u32 r3;     /* status bit 8, left in r3 */
    u32 r12;    /* status bit 20, left in r12 */
} LinkStepResult_link_stateMachineRunStep_8144250;

/* link_stepCheckTwoRecords812C708 */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmpLhs, cmpRhs;
    u32 nzValue;
} LinkStepResult_link_stepCheckTwoRecords812C708;

/* m4a_plyNote_applyPitchAndVolume_814F2F0 */
typedef struct {
    u32 pitch_or_flags;
    u32 flags;
    u32 carry; /* 0 or 1; the adapter sets C from it with CMP(carry, 1) */
} NoteUpdate;

/* navicust_checkPiecePlacement */
typedef struct {
    u32 r6;
    u32 r7;
} PlacementRegs;

/* network_advanceScriptAfterFade */
typedef struct {
    u8 unk_00;
    u8 State;
    u8 pad_02[0x12];
    u8 unk_14;
} NetworkScriptState;

/* npc_eventShowDialogState24 */
typedef struct {
    DialogFlags flags;          /* C and V from the fade handling; clear if the script ran */
    ScreenFadeResult fade_left; /* what the fade handling leaves behind */
    u32 script_mask;            /* all ones if the script ran (its leftovers stand), else 0 */
} DialogStateResult;

/* object_computeAndQueueOamEntry_811FA98 */
typedef struct {
    u32 attr01;
    u32 layer;
    u32 order;
} ScaledOamEntry;

/* object_findNearestFrontPanelTarget */
typedef struct {
    u32 x;
    u32 y;
} FrontTargetPanel;

/* object_netScriptTriggerStep */
typedef struct {
    u8 unk_00;
    u8 State;
} NetScriptTriggerObject;

/* object_spawnBattleChip */
typedef struct {
    u32 object; /* spawned chip object, 0 if no slot was free */
    u32 element;
} SpawnedBattleChip;

/* object_startFrontLunge */
typedef struct {
    u32 distance; /* lunge distance in 16.16 pixels */
    u32 frames;   /* distance / speed */
} FrontLunge;

/* object_updateCollisionPanels_300777C */
typedef struct {
    u32 object;             /* r0 and r8 on exit: the collision data pointer */
    u32 r4, r5, r6, r7;     /* restored to their entry values (pop on exit) */
    u32 flag_lhs, flag_rhs; /* operands of the final compare */
} CollisionUpdateExit;

/* object_waitForExtrasClearThenClearPtrAndDestroy */
typedef struct {
    u32 value; /* last value computed */
    bool carry;
    bool overflow;
} ExtrasClearResult;

/* ow_syncJackInPairTableIfByteIs7_803CB78 */
typedef struct {
    bool carry;
    bool overflow;
} JackInSyncFlags;

/* pet_updateNaviSelectScreen_811EDB4 */
typedef struct {
    u8 State;
    u8 unk_01;
    u8 pad_02[1];
    u8 SavedCursor; /* entry to return to from the bottom entry */
    u8 Cursor;
    u8 pad_05[1];
    u8 unk_06;
    u8 unk_07;
    u8 pad_08[1];
    u8 InputDelay; /* frames left before input is read again */
    u8 pad_0A[3];
    u8 Leaving;
} PetNaviSelectState;

/* rfu_confirmLinkPlayerChoice_8049360 */
typedef struct {
    u32 r2, r3, r4;
    Rec_NetRegs_r5 *r5;
    u32 r6;
    Rec_read_u16_le_at_offset_0B_base *r7;
    u32 r8, r9, r11, r12;
} NetRegs;

/* rfu_idMatchAdvanceState */
typedef struct {
    u32 r4, r5, r6, r7;
} SavedRegs_rfu_idMatchAdvanceState;

/* rfu_initLinkSessionAndStartFade_804918A */
typedef struct {
    u8 unk_00;
    u8 State;
    u8 pad_02[0xEE];
    u8 PeerString[8]; /* source of the peer string */
    u8 pad_F8[8];
    u8 PeerValues[11]; /* source bytes stored together with the halfword */
} LinkSessionRecord;

/* rfu_initLinkSessionStep_804952C */
typedef struct {
    u32 r2, r3, r4;
    Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C_r5 *r5;
    u32 r6;
    Rec_read_u16_le_at_offset_0B_base *r7;
    u32 r8, r9, r11, r12;
} LinkRegs;

/* rfu_linkStateMachineTick_8148884 */
typedef struct {
    u32 r0, r1, r2;
    u32 nzValue; /* value whose N/Z match the final flags */
    bool carry, overflow;
} LinkTickResult;

/* rfu_wirelessConnectStep */
typedef struct {
    u32 r4, r5, r6, r7;
} ConnectSavedRegs;

/* scanFrontPanels_800FAF6 */
typedef struct {
    u32 table_byte;  /* battlePanelScanTable_80209CC[index] */
    u32 index;       /* column * FRONT_SCAN_COLUMN_STRIDE + steps */
    u32 index_add_a; /* the two operands of that sum, so the adapter */
    u32 index_add_b; /* can set the flags from it */
} front_scan_result;

/* screen_setupDisplayAndStartFade_80398B0 */
typedef struct {
    u8 unk_00;
    u8 State;
    u8 SubState;
    u8 pad_03[1];
    u8 ScriptIndex;
} DisplaySetupRecord;

/* startScreen_naviSelectTick_811ED58 */
typedef struct {
    u8 Phase; /* 0x00 */
    u8 pad_01[8];
    u8 unk_09; /* 0x09 */
    u8 pad_0A[3];
    u8 SubPhase; /* 0x0D */
    u8 unk_0E;   /* 0x0E */
    u8 pad_0F[1];
    s16 Timer; /* 0x10 */
} NaviSelectScreen;

/* storeHalfwordPairAndSetState_812FFA0 */
typedef struct {
    u32 value;
    u32 extra;
    u32 slotPass;
    u32 slotOffset;
    u32 cmpLhs;
    u32 cmpRhs;
} SpriteOffsetSyncResult;

/* sub_8089234 */
typedef struct {
    u32 status;
    u32 camera_value;
    bool carry;
    bool overflow;
} TargetPlayerPetEffectResult;

/* sub_810C604 */
typedef struct {
    u32 timing_keep_mask;
    u32 timing_value; /* charge cycle count */
    u32 data_keep_mask;
    u32 data_value;        /* collision data address, or AI data address after the attack ends */
    ExitAttackResult exit; /* what ending the attack returned; all zero while the move goes on */
} SlideStepResult_sub_810C604;

/* sub_810CC54 */
typedef struct {
    u32 step_value;
    u32 object_address;
} PanelMoveStepResult;

/* submenu_handleChoiceInput_8039734 */
typedef struct {
    u32 lhs;
    u32 rhs;
} CmpOperands_sub_8039734;

/* submenu_processConfirmCancelInput */
typedef struct {
    u32 lastRow;
    u32 wrap;
} ConfirmCancelListState;

/* submenu_subchip_8124308 */
typedef struct {
    u32 fadeParams;
    bool carry;
    bool overflow;
} SubchipExit;

/* t1_waitObjectsDoneThenChatbox */
typedef struct {
    u32 r4, r6;
} WaitResult;

/* battleObject_aiSetupCombatInit_81122A0 */
typedef struct {
    u32 value;
    u32 keep_mask;
} CombatInitResult;

/* rfu_findMatchingPeerSlot */
typedef struct {
    u32 slot;
    u32 compare_length; /* left by the last compare, or by the peer list scan if nothing was compared */
    u32 compare_index;  /* likewise */
} PeerSearchResult;

/* shopBuyMenu_confirmPurchase */
typedef struct {
    u8 State; /* 0x00: current menu state */
    u8 pad_01[3];
    u8 ShopIndex; /* 0x04 */
    u8 pad_05[8];
    u8 unk_0D; /* 0x0D: set to 0xFF after a purchase */
    u8 pad_0E[4];
    u16 ItemCount; /* 0x12: entries in the filtered item list */
    u8 pad_14[0xC];
    Rec_confirm_shop_purchase_item *SelectedItem; /* 0x20: highlighted shop entry (tag, item id, chip code) */
    u16 *TextArchive;                             /* 0x24: shopkeeper's text scripts */
    u32 MoneyBackup;                              /* 0x28: scrambled value from before the purchase */
    u32 Money;                                    /* 0x2C: scrambled counter paid from */
} ShopPurchaseMenu;

/* shopBuyMenu_handleDialogChoice */
typedef struct {
    u8 State;
    u8 NextState;
    u8 pad_02[4];
    u8 ScriptIndex;
    u8 pad_07[6];
    u8 unk_0D;
    u8 pad_0E[0x16];
    u16 *DescriptionArchive;
} ShopDialogMenu;

/* GetChipCountOfCode */
typedef struct {
    u8 count;
    u32 chip_id;
    u32 code_index;
} ChipCodeCount;

/* GiveBugfrags */
typedef struct {
    u32 outcome;            /* one of the BUGFRAGS_ results */
    u32 game_state_address; /* game state holding the counter, if it was updated */
    u32 grant_status;       /* how the addition went, if the counter was updated */
} BugfragGrant;

/* SpawnObjectsFromList */
typedef struct {
    u32 count;              /* number of objects spawned */
    u32 last_y_or_neighbor; /* left by the last spawner: Y position, or list neighbor / slot mask */
    u32 last_z_or_pool_end; /* left by the last spawner: Z position, or end of the object pool */
} SpawnListResult;

/* aiAttack_elementTimerTickThenExit_80ECDD6 */
typedef struct {
    u32 ai_or_collision_data;
    u32 ai_data;
} ElementTimerTickResult;

/* aiAttack_spawnFourPanelObjects_810DF2E */
typedef struct {
    const Rec_sweep_attack_cells_pattern *pattern; /* the panel offsets that were used */
    u32 last_spawn_value;                          /* returned by the last spawn */
} FourPanelSpawn;

/* ai_beginTempAttack */
typedef struct {
    CollisionData *collisionData; /* the object's collision data, from setting its flag */
    u32 spawnZOrPoolEnd;          /* the value the spawn leaves for its Z / pool end */
    u32 spawnParams;              /* the parameters the temp attack object was spawned with */
} TempAttackStart;

/* battleObject_setCoordsAndUpdateSprite_811E1D4 */
typedef struct {
    u32 unit;           /* the object the sprite calls used */
    u32 palette_record; /* address of the palette record of the updated sprite */
    u32 last_sub_frame; /* index of the last sub-frame the update read */
} HomeSpriteRefresh;

/* battleObject_tickTimerThenSwitchAnim_811D080 */
typedef struct {
    u32 paletteTable; /* palette table pointer left by the animation load */
    u32 spriteBlock;  /* address of the sprite block whose shadow was turned off */
} AnimSwitchTimerResult;

/* battle_advanceUnk40IfFlagSet_800A6A6 */
typedef struct {
    ChipUseAdvanceResult advance;
    u32 battle_state_address; /* set once the battle-over check has run */
} ChipUseFrameStep;

/* battle_checkEmotionAllowsAction_802A57E */
typedef struct {
    u32 allowed;         /* 1 if the action is allowed, else 0 */
    u32 beastOutCounter; /* as fetched along with the emotion */
} EmotionCheck;

/* battle_findPlayer */
typedef struct {
    FindPlayerResult found;
    u32 side_bytes_or_ai_index; /* one side's list size, or the AI index of the last unpacked actor */
    u32 version;                /* version of the last unpacked actor, else the value passed in */
} PlayerSearch;

/* battle_getEmotionAdjustedBaseValue_801E660 */
typedef struct {
    u32 value;
    u32 beastOutCounter;
} EmotionAdjustedValue;

/* battle_isCustGaugeFull_800A21C */
typedef struct {
    cust_gauge_check check;
    u32 battleStateAddress; /* left by the battle-over check, else the value passed in */
} CustGaugeReport;

/* battle_splitScrollDrawAndQueueOam_803A410 */
typedef struct {
    SubMenu *submenu;                               /* submenu as the background scroll step returns it */
    call_sprite_queueOamEntryAt_result valueSprite; /* what queueing the value sprites left behind */
} SplitScreenFrame;

/* chatbox_screenWipeStep */
typedef struct {
    u32 keptMask; /* all ones while waiting: keep what the wait step left */
    u32 layerOffset;
    u32 srcEnd;
    bool keptFlags; /* set while waiting: keep the wait step's carry and overflow */
    bool carry;
    bool overflow;
} ScreenWipeStepResult;

/* computeBeastDamageCap_801265A */
typedef struct {
    u32 damage_cap;
    u32 beast_out_counter;
} BeastDamageCap;

/* convertXYToPanelXY_800E258 */
typedef struct {
    PanelPosition_convertXYToPanelXY_800E258 panel;
    u32 row_magnitude;
} PanelConversion;

/* event_80A4A08 */
typedef struct {
    u32 phase;   /* phase the object ends in */
    u32 palette; /* palette picked, or the value passed in if the record was not applied */
} ObjectEventResult;

/* groundmanMinigameGetPlayerGridIndex */
typedef struct {
    u32 grid_index;
    u32 player_z;
} GroundmanPlayerCell;

/* object_delayThenInitGuiSprite_811D0EC */
typedef struct {
    u32 priorityMask;
    u32 subRecordAddress;
} SpriteCountdownResult;

/* object_getPanelParameters */
typedef struct {
    PanelLookup_object_getPanelParameters lookup;
    u32 checkedIndex; /* the zero-based index that was last range-checked */
    u32 flagLhs;      /* operands of the addition that sets carry and overflow */
    u32 flagRhs;
} PanelQuery;

/* object_removePanelReserve */
typedef struct {
    RemovePanelReserveResult result;
    u32 checkedIndex; /* index the panel lookup last range-checked */
} RemovePanelReserveOutcome;

/* object_reservePanel */
typedef struct {
    reserve_panel_result reservation;
    u32 checkedIndex; /* the zero-based index the lookup last range-checked */
    u32 flagLhs;      /* operands of the lookup's flag-setting addition */
    u32 flagRhs;
} ReservePanelAttempt;

/* object_setCoordinatesFromPanels */
typedef struct {
    u32 screenY;       /* 16.16 fixed-point pixel Y */
    u32 screenYOrigin; /* 16.16 pixel Y that the scaled panel row is added to */
} PanelPlacement;

/* object_spawnDimmingCollisionRegion */
typedef struct {
    DimmingRegionResult region_result;
    u32 element;
} DimmingRegionSpawn;

/* object_syncSpritePosition */
typedef struct {
    u32 x;
    u32 y;
} SyncedSpritePosition;

/* object_timerTransition */
typedef struct {
    u32 status;      /* always 0 */
    u32 layerOffset; /* from the split-strip scroll: byte offset of the tile-id block */
    u32 srcEnd;      /* from the split-strip scroll: end of the copied source tiles */
} TimerTransitionStep;

/* object_updateCollisionData */
typedef struct {
    u32 target_arg_or_self_flags;  /* target-side table argument, or the marked self flags in time stop */
    SelfDamageOutcome self_damage; /* result of applying the record's self collision */
} CollisionRefresh;

/* ow_checkCoordInteractionAllowed_80357AE */
typedef struct {
    u32 allowed;
    u32 stride; /* map record stride left by the event flag test, else the value passed in */
} CoordInteractionCheck;

/* ow_groundmanMinigameGetFacingGridCell_8143DEA */
typedef struct {
    u32 tile;
    u32 scaledOffset;
} FacingTile;

/* ow_placeObjectNextToPlayer_8084214 */
typedef struct {
    u32 offset;   /* distance from the player that was applied */
    u32 player_z; /* the player's Z position, as read */
} OWPlacement;

/* ow_scrollBg2LeftWriteTiles */
typedef struct {
    Bg2ScrollResult scroll;
    u32 screenOffset;
    u32 lastTileId;
} Bg2ScrollStep;

/* ow_spawnFiveMapObjectSet_80841F0 */
typedef struct {
    u32 y;
    u32 z;
} MapObjectSetPosition;

/* pet_clampNaviStatToCap_80010EC */
typedef struct {
    u32 stored_value; /* the requested value after the cap */
    u32 entry_addr;   /* navi stats entry that was written */
} CappedStatStore;

/* pet_copyNaviStatsToCurrent_8120BE4 */
typedef struct {
    u8 last_value;  /* the final byte copied */
    u8 *last_entry; /* NaviStats record that received it */
} CopiedNaviStats;

/* reqBBS_81409D0 */
typedef struct {
    DivideResult_reqBBS_81409D0 division;
    u32 shifted_seed;
} RandomChoiceRecord;

/* battle_initBurrowedPhase */
typedef struct {
    u32 effect_flags; /* flags of the spawned burrow effect */
    u32 spawn_z;      /* height the effect was spawned at */
} BurrowResult;

/* battle_tickAnimFrameQueueOam_812B2C4 */
typedef struct {
    u32 layer_left;
    u32 order_left;
} AnimStepLeftovers;

/* ai_attackMeleeInitOrTick */
typedef struct {
    u32 collisionData;
    u32 oldPanelY;
} MeleeAttackResult;

/* battle_repickFrontObjectForEntry_802EF74 */
typedef struct {
    u32 value;           /* the chosen object, the entry's mismatching value, or 0 */
    u32 secondary;       /* tested flag mask, entry table address, or stored object */
    FrontPick last_pick; /* what the last front comparison left (the caller's value if none ran) */
    u32 nz_value;        /* value the N and Z flags describe */
    bool carry;
    bool overflow;
} FrontSearchResult;

/* chip_getScript_8027D34 */
typedef struct {
    u16 *script; /* text archive */
    u32 index;
} ChipScriptLookup;

/* style_getChipOverrideCode_8120B54 */
typedef struct {
    u32 code;       /* style-override code */
    u32 chip_value; /* value looked up: as passed in, or as left by the slot lookup */
    u32 column;     /* position of the chip in its range; unchanged if no scan ran */
} ChipOverride;

/* battle_resetAllianceEntry */
typedef struct {
    Rec_reset_alliance_entry_entry fields;
    u8 pad_2A[0x1D0 - sizeof(Rec_reset_alliance_entry_entry)]; /* 0x1D0 bytes per alliance */
} AllianceEntrySlot;

/* ai_attackStepExitOnScratch */
typedef struct {
    AttackStepExit exit;
    IntroAnimResult handed_on;
} AttackExitCheck;

/* ai_sweepAttackFireAndRecover_811128C */
typedef struct {
    u32 step_value;       /* the frame event mask, or what clearing the object flag returned */
    ObjectSprite *sprite; /* sprite whose frame was read */
} SweepAttackStepResult;

/* battle_exchangeLinkPackets_801FF18 */
typedef struct {
    u32 slot_extra;  /* from the slot state lookup */
    u32 state_entry; /* address of the last input state entry recorded */
} LinkExchangeResult;

/* genericAI_exitAttackStateAfterDelay_81097BA */
typedef struct {
    ExitDelayResult delay;
    u32 exitData; /* AI or collision data address after an exit, else the incoming value */
    u32 aiData;   /* AI data address after an exit that reports it, else the incoming value */
} ExitDelayOutcome;

/* submenu_queueSlotIcons */
typedef struct {
    u32 maskOrNextX;     /* slot bit, jack-in value or the sprite pair's next x */
    u32 flagWordOrAttr;  /* slot flag word or the sprite pair's last attribute */
    u32 flagBaseOrLayer; /* slot flag base or the sprite pair's layer */
    u32 order;           /* sprite pair's order; unchanged by a skipped slot */
} SlotIconValues;

/* ai_prepareTargetedAttack */
typedef struct {
    u32 value;      /* picked row, or what the first attack step hands back */
    u32 value_mask; /* all-ones: value is valid; zero: keep what the last call left */
    u32 object;     /* address of the battle object after the turn */
} TargetedAttackResult;

/* battle_allocActorAndStartAffine_8026A50 */
typedef struct {
    u32 status;      /* always 0 */
    u32 table_index; /* left over from the affine setup */
    u32 scale_y;     /* second scale of the affine setup */
} AffineActorInit;

/* custMenuMainMaybe_8026A88 */
typedef struct CustMenuStepResult {
    u32 result;    /* value for r0: always 0 */
    u32 caller_r5; /* value for r5: the original pushes/pops r5 around the dispatch */
} CustMenuStepResult;

/* object_runFrameUpdate_8026A6C */
typedef struct {
    u8 state;           /* the object's byte at 0x04 */
    u32 dispatch_value; /* what the pending-event dispatch hands back */
} FrameUpdateResult;

/* rfu_waitREQComplete */
typedef struct {
    RfuWaitResult wait;
    CommandEndPoll poll;
} RfuWaitOutcome;

/* init_objBg2DisplayMode: the object it sets up, as far as it is used */
typedef struct {
    u8 pad_00[2];
    u8 State;
    u8 pad_03[0x14];
    u8 unk_17;
    u8 pad_18[0x14];
    u32 Data; /* address of the object's ROM data */
} ObjBg2Object;

/* STWI_send_GameConfigREQ: the serial number, then 13 bytes of the game's name and the checksum */
typedef struct {
    u16 SerialNumber;
    u8 GameName[14];
} GameNameBlock;

/* battleObject_initPanelSpriteAndCollision_80D0FB0 */
typedef struct {
    u32 status;      /* the update state, or the first value of the memory release */
    u32 tableOrMask; /* the HP table address, or the second value of the memory release */
} PanelObjectInit;

/* copyTwoDigitNumberTiles_8117B94 */
typedef struct {
    u32 dest;           /* just past the two digit slots */
    u32 last_copy_size; /* size as the ones tile copy hands it back */
} DigitTilesCopy;

/* submenu_chatboxInputHandler */
typedef struct {
    u32 lastVisibleRow;
    u32 wrapMode;
} ChatboxCursorRows;

/* submenu_handleConfirmOrExitInput */
typedef struct {
    u32 lastRow; /* index of the bottom visible row */
    u32 wrap;    /* list mode without the mute bit */
} SubmenuListRows;

/* aiAttack_highlightFrontPanelsWhileCharging_80F6A5C */
typedef struct {
    u32 sound_param; /* left by the highlight, else as passed in */
    bool carry;
    bool overflow;
} ChargeFrontPanelsResult;

/* ai_attackStateVanish */
typedef struct {
    bool carry;
    bool overflow;
} VanishResult;

/* ai_attackStepWindupFire */
typedef struct {
    u32 value;             /* what the step last computed: the timer, or 0 after the attack */
    u32 selfDamage;        /* left over from the self-damage setup; kept while winding up */
    u32 hitModifier;       /* likewise */
    ExitAttackResult exit; /* what leaving the attack state hands back */
    bool carry;
    bool overflow;
} WindupFireResult;

/* link_checkRecordsAndOpenFolderScreen_812F920 */
typedef struct {
    u32 value;
    u32 field;
    u32 expected;
    u32 remaining;
    u32 compareLeft;
    u32 compareRight;
    u32 flagValue;
} LinkSceneResult;

/* link_checkRecordsOnFolderScreen_812FA0C */
typedef struct {
    u32 r0, r1, r2, r3;
} LinkChoiceResult;

/* battle_beastOutInit_80A5AF8 */
typedef struct {
    u32 callerValue;
    u32 object;
    u32 formParams;
} BeastOutInitRegs;

/* battle_render_startBlurEffect_804C43C */
typedef struct {
    u32 r2, r8, r9;
} call_battle_render_setBlurAndAnimUpdate_804C478_result;

/* initPostBattleScene */
typedef struct {
    u8 unk_00;
    u8 State; /* 0x01 */
    u8 pad_02[0x16];
    u8 unk_18; /* 0x18 */
    u8 pad_19[0x17];
    u8 unk_30; /* 0x30: first code-list conversion */
    u8 pad_31[0x5F];
    u8 unk_90; /* 0x90: second code-list conversion */
    u8 pad_91[0x5F];
    u8 unk_F0; /* 0xF0: first code-list conversion */
    u8 pad_F1[0x0F];
    u8 unk_100; /* 0x100: second code-list conversion */
} PostBattleSceneRecord;

/* initPostBattleScene */
typedef struct {
    u32 state_clear_result;
    u32 conversion_result;
} PostBattleSceneResult;

/* link_handleAbPress_812BD60 */
typedef struct {
    ScreenFadeResult fade; /* all zero unless has_fade */
    bool has_fade;         /* the fade's leftover values are handed to the caller */
    u32 menu_addr;
    u32 nz_value_link_handleAbPress_812BD60;
    bool keep_nz;
    bool carry;
    bool overflow;
    bool keep_carry_overflow;
} LinkAbPressResult;

/* link_dispatchModeHandler_803EAE4 */
typedef struct {
    u32 status;      /* what the callers compare with 1, 2 and 4 */
    u32 sound_param; /* what the original leaves in r2; submenu_waitCancelButton queues it with its sound */
} LinkFrameResult;

/* LinkFrameResult.status: the first two as a whole value, the others as bits */
enum LinkFrameStatus {
    LINK_FRAME_WAITING = 1,       /* the callers do nothing in this frame */
    LINK_FRAME_FAILED = 4,        /* the callers leave the link step for an error text */
    LINK_FRAME_SKIP_CHECK = 0x08, /* the callers do not look at the received records */
    LINK_FRAME_SKIP_SEND = 0x10   /* the callers do not fill in the record to send */
};

/* LinkSyncRecord.unk_0A: the values the link menus' steps send and wait for */
enum LinkSyncValue {
    LINK_VALUE_FED8 = 0xFED8,
    LINK_VALUE_FED9 = 0xFED9,
    LINK_VALUE_FEDB = 0xFEDB,
    LINK_VALUE_FEDC = 0xFEDC
};

/* compare_link_states (e_compareLinkStates): how the two players' states rank */
enum LinkPairRank {
    LINK_RANK_PRIORITY_TOP = 1,
    LINK_RANK_OTHER_TOP = 2,
    LINK_RANK_OTHER_PAIRED = 3,
    LINK_RANK_BOTH_PAIRED = 4,
    LINK_NO_RESULT = 0xFF
};

/* loc_812AC2A (link_stepCommState): the new state or what the wait gave, and what the original leaves in registers. */
typedef struct {
    u32 waiting_or_next_state; /* what the wait gave while it is not over, else the new state */
    u32 sound_param;           /* left in r2 */
    u32 address;               /* left in r1 where address_mask is all ones */
    u32 address_mask;
    u32 reset_mask;            /* all ones when the step has reset the cable hardware */
    u32 carry;                 /* the carry flag where carry_mask is 1 */
    u32 carry_mask;
} CommStepLeft;

/* battle_dispatchBeastOutEvent_80148CC */
/* The Beast Out actor, as its header and as each stage's handler sees it. */
typedef union {
    ObjectHeader header;
    Rec_update_battle_screen_fade_battle screen_fade;
    Rec_activate_cross_happens_here_ctrl activate_cross;
    Rec_run_battle_intro_obj intro;
} BeastOutActor;

/* battle_handleChipUseSubmenuInput_81235A4 */
typedef struct {
    u32 menu;         /* the menu object after the frame's battle-object updates */
    u32 visible_last; /* last visible grid row, as the grid cursor move reports it */
    u32 wrap_flag;    /* grid wrap setting, as the grid cursor move reports it */
} ChipUseInputResult;

/* chatbox_804244C */
typedef struct {
    u32 fade_params; /* address of the fade parameters */
    u32 slot_offset; /* offset of the fade slot */
} ChatboxBattleFade;

/* ai_attackWaitForObject */
typedef struct {
    u32 value; /* remaining timer while waiting, 0 after leaving the attack */
    bool carry;
    u32 ai_or_collision_data; /* address of the last AI or collision data a step worked on */
    u32 ai_data;              /* AI data address reported by leaving the attack state */
} AttackWaitStep;

/* STWI_send_DataTxAndChangeREQ */
typedef struct {
    u32 return_address;
    u32 sio_control_or_callback; /* SIO control value once sent, else what the refused init left */
    u32 old_ime_or_sending;      /* interrupt master enable from the start, else what the refused init left */
    u32 flag_value;              /* value the N and Z flags describe */
    bool carry;
} StwiSendChangeResult;

/* battle_launchObjectAtPanel */
typedef struct {
    u32 flight_frames; /* frames needed to reach the target */
    u32 remainder;     /* remainder of the last division, which the original also hands back */
} LaunchResult_battle_launchObjectAtPanel;

/* battle_tickRecordListShuffle_802E790 */
typedef struct {
    u32 flag_word;     /* last player side or flag word obtained, else the value passed in */
    u32 shuffle_value; /* last battle state address, frame quotient or rebuild result */
} ShuffleTickResult;

/* battle_tickTwoSlotStateMachine_802D6C4 */
typedef struct {
    u32 state;
    u32 ai_flag_copy;
    u32 ai_data_address;
} TwoSlotTick;

/* chatbox_copyScriptExpandEndMarkers */
typedef struct {
    u32 lastExpanded; /* address of the last marker expanded, or of the copy if there was none */
    u8 copyResult;    /* what the byte copy returned */
} ExpandMarkersResult;

/* battleObject_initDmgNumberCounter_8117D4C */
typedef struct {
    u32 r2, r3, r5, r10, r11;
} call_sub_8117DC8_result;

/* battleObject_queueOamPanelGrid_8134610 */
typedef struct {
    u32 row_or_mask; /* grid row if nothing was drawn, the frame mask after drawing */
    bool carry;
    bool overflow;
} PanelGridResult;

/* battle_initSceneAfterFade_812CEA4 */
typedef struct {
    u32 status;      /* fade flag if postponed, else the record spawner's result */
    u32 entity_addr; /* entity pointer after the menu sub-state update */
} BattleSceneSetupResult;

/* battle_updatePhaseState */
typedef struct {
    u32 pending;
    u32 outcome;
} PhaseUpdateResult;

/* chatbox_80424E0 */
typedef struct {
    u8 pad_00[2];
    u8 TraderType;     /* 0x02 */
    u8 FallbackScript; /* 0x03 */
} ChipTraderCommand;

/* clearStruct200BC30AndFadeOnFlag8_812E61C */
typedef struct {
    ScreenFadeResult fade;
    bool carry;
    bool overflow;
} FadeOnFlag8Result;

/* dispatch_803C620 */
typedef struct {
    u32 request; /* what the state's handler reports, 0 for nothing */
    u32 busy;
} LinkStateResult;

/* eStruct200BC30_clearAndFadeIfFlag8_812CDF4 */
typedef struct {
    u32 fade_params;
    u32 nz_source;
    bool carry;
    bool overflow;
} ScreenFadeOutcome;

/* eStruct200BC30_resetKeepBytesAndFadeIfFlag8_812FD10 */
typedef struct {
    u32 fade_params;
    u32 fade_slot;
    bool carry;
    bool overflow;
} LinkResetFadeResult;

/* eStruct200BC30_stopRfuOrResetAndFade_812FD6C */
typedef struct {
    ScreenFadeResult fade;
    u32 flags_value;
    bool carry;
    bool overflow;
} LinkStepResult;

/* e_checkCountersSetFlags */
typedef struct {
    u32 status; /* state byte written to the object; also the NZCV compare operand */
    u32 r0;     /* the state, or enterLoc803F7A2WithR4Zero_803F798's r0 when it ran */
    u32 r1;     /* loop leftover, or enterLoc803F7A2WithR4Zero_803F798's r1 */
    u32 r2;     /* loop leftover, or enterLoc803F7A2WithR4Zero_803F798's r2 */
    u32 r3;     /* loop end value, or enterLoc803F7A2WithR4Zero_803F798's r3 */
    u32 r4;     /* entry value, restored */
    u32 r5;     /* the object, restored */
    u32 r6;     /* entry value, restored */
    u32 r7;     /* entry value, restored */
} CounterCheckResult;

/* npc_talkIfFlagSet */
typedef struct {
    TalkResult talk;
    bool blocked;
} NpcTalkOutcome;

/* owPlayer_jumpTableDispatchWithAdvanceClear_809D8F4 */
typedef struct {
    u8 unk_00;
    u8 unk_01;
} AdvanceClearRecord;

/* rfu_menuHandleCancelBtn */
typedef struct {
    bool carry;
    bool overflow;
    bool keepCalleeFlags;
} CancelButtonResult;

/* rfu_setSlotRecvBuffers_8146D40 */
typedef struct {
    u32 failed;
    u32 recvBufferWord; /* buffer word handed back by the last buffer setup */
    u32 recvSizeWord;   /* size word handed back by the last buffer setup */
} ArmRecvBuffersResult;

/* rfu_stopAdapterOrResetAndFadeState_812E678 */
typedef struct {
    u32 nzValue;
    bool carry;
    bool overflow;
} LinkHandlerFlags;

/* t4_updateChoiceOamAndPlayerBox */
typedef struct {
    PlayerBoxResult box;
    bool carry;
    bool overflow;
} ChoiceBoxUpdate;

/* battle_EndObjectCurrentAnim_80C44D2 */
typedef struct {
    u32 firstValue;
    u32 secondValue;
    u32 paletteRecord;
    u32 lastUpdateValue;
    EndAnimFlags flags;
} EndAnimResult;

/* battle_pickRandomOccupiedRow_80F4728 */
typedef struct {
    PickResult_sub_80F4728 pick;
    u32 remainder;
    u32 quotient_magnitude;
} RowPick;

/* rfu_buildConnectedIdBitmap */
typedef struct {
    u8 bitmap;         /* one bit per connected slot */
    u32 last_id;       /* last value read from the connected-ID list */
    u32 slots_scanned; /* number of slots walked */
} ConnectedSlotScan;

/* activateCrossHappensHere_8014944 */
typedef struct {
    u32 flag_copy;       /* last flag check result, or the entry value */
    u32 ai_data_address; /* AI data of the last object handled, or the entry value */
} AIFlagCheckValues;

/* ai_attackHoldTimeoutUpdate */
typedef struct {
    u32 handler_or_ai_data; /* passed through while holding; else what leaving the attack state yields */
    u32 ai_data;            /* passed through while holding or if the attack's flags stay; else the AI data or 0 */
} AttackHoldTimeoutResult;

/* ai_attackTimeoutExit */
typedef struct {
    u32 timer;             /* the new countdown value, or 0 after leaving the attack state */
    u32 aiOrCollisionData; /* data address reported by leaving the attack state */
    u32 aiData;            /* AI data address reported by leaving the attack state */
} AttackTimeoutTick;

/* ai_updateChargeAttack */
typedef struct {
    u32 panel_x;
    u32 element_or_flip;
    u32 spawn_params;
    u32 damage;
} ChargeSpawnValues;

/* battle_rollRandomItemDrops_80AA88C */
typedef struct {
    u32 slots_checked;
    u32 seed_or_ai_offset;      /* left by the RNG step, or by the last table lookup */
    u32 sign_or_version_offset; /* likewise */
} HeldChipRollResult;

/* riskyHoneyAttack_exit_80EDDFC */
typedef struct {
    u32 data;    /* replaced by the honey spawn or by leaving the attack state */
    u32 ai_data; /* replaced likewise */
} HoneyExitValues;

/* sprite_advanceAnimFrame */
typedef struct {
    u32 status;      /* always 0 */
    u32 stripResult; /* what the tileset strip copy returned */
} AdvanceAnimFrameResult;

/* sprite_dispatchObjectUpdate_811BDCC */
typedef struct {
    u32 object_address;
    u32 data_address;        /* status table, or the palette record after a sprite update */
    u32 offset_or_sub_frame; /* state handler's result, or the last sub-frame index after a sprite update */
} ObjectUpdateResult;

/* sprite_initGuiVariantFromTables_811D6F4 */
typedef struct {
    bool early_exit;     /* the kind has no sprite */
    u32 last_value;      /* color shader, or the disabled marker */
    u32 y_or_flags;      /* adjusted Y position, or the initial flags */
    u32 table_or_offset; /* Y adjustment or its table, or the sprite id table */
    u32 sprite_block;    /* sprite block the shader was written to */
    u32 nz_value;        /* value the N and Z flags reflect */
    bool carry;
    bool overflow;
} GuiSpriteRegisters;

/* battle_checkKeyComboBuffer */
typedef struct {
    u32 matched;       /* 1 when the combo was completed this frame */
    u32 keys;          /* the key value, or the combo buttons found in the history */
    u32 latch_or_slot; /* state or ring index that the original also leaves behind */
} KeyComboResult;

/* battle_sortPanelCoords */
typedef union {
    u32 all;
    u8 packed[4];
} PanelCoordList;

/* setupNaviDisplay_802C34E */
typedef struct NaviDisplay {
    u8 pad_00[4];
    u8 NaviType; /* selects the tile sheet and the portrait */
    u8 pad_05[1];
    u8 State;
    u8 pad_07[1];
    u8 unk_08;
    u8 pad_09[4];
    u8 unk_0D;
    u8 pad_0E[6];
    union {
        u32 Reward;
        u16 RewardHalves[2];
    }; /* at 0x14 */
    u8 pad_18[4];
    u32 unk_1C;
} NaviDisplay;

/* sub_800D668 */
typedef struct {
    u32 found;
    u32 detail;
    u32 alliance;
    u32 lookup_position;
    u32 compareLeft, compareRight;
} RowScan_sub_800D668;

/* battle_customScreenReloadFromChipEntries_8028250 */
typedef struct {
    u32 last_offset; /* tile offset from the redraw, or the last icon palette */
    u32 last_word;   /* source pointer from the redraw, or the last graphics queue word */
} ChipReloadResult;

/* battle_pickPaletteIndexForNavi_801002C */
typedef struct {
    NaviPaletteChoice choice;
    u32 last_operand;
} NaviPaletteLookup;

/* ai_pickPanelThreeAheadOfClosestEnemy */
typedef struct {
    u32 panel;        /* chosen panel, or 0 */
    u32 second_value; /* second value left by the last search */
    u32 check_word;   /* what the last pick left, if there was one */
    bool searched;    /* an enemy was found, and a panel was looked for */
} AheadPanelPick;

/* battle_spawnEnemyObject */
typedef struct {
    u32 object;               /* the new object, or what the failing step produced */
    u32 record_size_or_entry; /* secondary value left by the last step that produced one */
} EnemyObjectSpawnOutcome;

/* battle_useSelectedChip */
typedef struct {
    u32 used;                /* 1 if a chip was used, else 0 */
    u32 targetClearOrFrames; /* the selected chip's use frames, or the frame limit if it is too early to use one */
} SelectedChipUse;

/* ai_chargeShotUpdate */
typedef struct {
    u32 spawn_y;
    u32 spawn_z;
} ChargeShotUpdateResult;

/* sprite_loadPalettes */
typedef struct {
    u32 colorCount; /* count used by the last fill */
    u32 fillResult; /* what the last fill returned */
} PaletteLoadResult;

/* battle_stepSlotsAndCheckBeastGate_801486C */
typedef struct {
    u8 Type;
    u8 pad_01[3];
    u8 Action;
    u8 pad_05[3];
    BattleObject *Object;
} BattleSlotRecord;

/* GetBattleNaviStatsByte_AllianceFromBattleObject */
typedef struct {
    u8 value;        /* the stat byte read */
    u32 stats_table; /* base address of the navi stats table it was read from */
} AllianceNaviStat;

/* aiAttack_launchAttackStep_80ED3B6 */
typedef struct {
    AttackRestore restore;
    u32 actor_type_or_mask;
    u32 collision_address;
    u32 total_damage;
} LaunchStep;

/* battleObject_beastSpDispatchAction_8117F78 */
typedef struct {
    u32 palette_record; /* address of the sprite's palette record */
    u32 last_sub_frame; /* index of the last sprite sub-frame read */
    S2008450 *object;   /* the object that was updated */
} BeastSpDispatchResult_battleObject_beastSpDispatchAction_8117F78;

/* battleObject_isCurrentTurnBattleObject_800AA06 */
typedef struct {
    u32 is_current;
    u32 table_base;
} CurrentTurnCheck;

/* battle_startEdgeDash */
typedef struct {
    EdgeDash dash;
    u32 distance_remainder;
} EdgeDashDivision;

/* object_runTypeUpdateThenSpriteUpdate_811A0A4 */
typedef struct {
    u32 palette_record;   /* from the sprite update */
    u32 last_sub_frame;   /* from the sprite update */
    ObjectHeader *object; /* the object whose sprite was updated */
} ObjectTypeUpdateResult;

/* object_spawnAnimFlashStep_8016520 */
typedef struct {
    u32 value;          /* the object's new flags byte, or its new phase */
    u32 flag_bits;      /* last flag bits handled during the step */
    u32 sprite_address; /* sprite block whose color shader was written */
} SpawnAnimStepResult;

/* ow_spawnMapObject1b */
typedef struct {
    SpawnMapObject1bResult restored;
    u32 positionY;
} MapObject1bSpawn;

/* spawn_initGuiSpriteEntry */
typedef struct {
    u32 palette_record; /* address of the palette record left by the first update */
    u32 last_sub_frame; /* index of the last sub-frame read by the first update */
    S2008450 *sprite;   /* the sprite that was set up */
} GuiSpriteEntryResult;

/* battle_spawnEnemyDecompressSprite */
typedef struct {
    SpawnedEnemy spawned;
    u32 record_size_or_entry; /* secondary value of the object spawn */
    u32 bubble_source;        /* 0: the enemy does not come from a bubble */
} DecompressedEnemySpawn;

/* rfu_stepLinkSetupState_803C888 */
typedef struct {
    u32 status;   /* link poll status */
    u32 zeroWord; /* always zero after the poll */
    u32 link_flag_address;
    u32 status_state;
} LinkSetupStepResult;

/* ai_circusManReadDifficultyTriple_80FEA3C */
typedef struct {
    u32 values[3];
} TierTriple;

/* ai_readFalzarAttackTierParams_810565C */
struct Quad {
    u32 params[4];
};

/* battle_drawCardToHand_800FC7C */
/* Battle hand, layout as this function uses it: a drawn-card count, then the card slots. */
typedef struct {
    u8 Count;
    u8 pad_01[1];
    u16 Slots[5];
} BattleHandRecord_battle_drawCardToHand_800FC7C;

/* battle_drawCardToHand_800FC7C */
typedef struct {
    u32 empty_marker; /* the empty-slot value, or unchanged when the hand is full */
    BattleHandRecord_battle_drawCardToHand_800FC7C *hand;
    u32 compare_left; /* operands of the last comparison, for the flags */
    u32 compare_right;
} CardDrawResult;

/* battle_emitArmEffectFromTimer */
typedef struct {
    u32 r0, r1;
    u32 cmp_lhs, cmp_rhs; /* operands that reproduce the final C and V flags */
    u32 flag_result;      /* value that reproduces the final N and Z flags */
} ArmEffectExit;

/* chipTraderGatherUnownedChips */
typedef struct {
    u16 chip;
    u8 pad_02[4];
} GatherUnownedChipsListEntry;

/* chipTraderGatherUnownedChips */
typedef union {
    u32 words[2];
    u8 by_group[8];
} GatherUnownedChipsGroupCounts;

/* gfx_copyTwoTilesFlippedVertically_800218C */
typedef struct {
    u32 rows[2][8];
} FlipTilePair;

/* link_checkRecordStage0_803E288 */
/* layout as this function uses it: rows of one halfword per player */
typedef struct {
    u16 Command[4];
    u16 Handshake[4];
    u16 GameIdLow[4];
    u16 GameIdHigh[4];
} LinkHandshakePackets;

/* link_checkRecordStage0_803E288 */
typedef struct {
    u32 status;
    u32 remaining;
    u32 maskOrStride;
} LinkHandshakeResult;

/* link_checkSlotDataAndAdvance_803E428 */
typedef struct {
    u16 rows[8][4];
} LinkReceiveBuffer;

/* rfu_initializeAPI */
/* Caller's work buffer, layout as this function carves it up (the STWI driver's buffer follows). */
typedef struct {
    u8 linkStatus[0xB4];
    u8 staticState[0x28];
    u8 fixedState[0xE0];
    Rec_set_recv_buffer_conn slotStatus[4];
    Rec_rfu_initialize_niData niData[4];
} RfuWorkArea;

/* sio_processMultiPayloads */
/* The caller's words that follow the received halfwords */
typedef struct {
    u32 words[7];
} SioSavedWords;

/* sprite_startAnimationNoShadow_811A940 */
/* One entry of the array at 0x2008450; layout as this function uses it: it starts with an object header. */
typedef struct {
    ObjectHeader header;
    u8 pad_after_header[0x58 - sizeof(ObjectHeader)];
} Struct2008450Entry_sprite_startAnimationNoShadow_811A940;

/* battleObject_applyFullscreenShakeAndCameraBump_8031388 */
typedef struct {
    u32 cameraMoved;
    u32 shakeFlags;
} CameraShakeBump;

/* battleObject_checkInAttackRange_08031BE2 */
/* Result of the check: the blink state, and the extent value the lookup left behind. */
typedef struct {
    u32 blinkState;
    u32 extent;
} CheckInRangeResult;

/* battle_advanceCinematicCameraByTextboxCharCount_8031264 */
/* Battle cinematic: nudges the camera by the textbox's character progress, then
 * sets the status bits of the status word (which the caller reads).
 * The character count, the two saved arguments, the camera context and the
 * status word are returned unchanged, apart from the status bits. */
typedef struct {
    u32 char_count;
    u32 saved_arg1;
    u32 saved_arg2;
    u32 camera_pos_a;
    u32 camera_context;
    u32 status_word;
} CinematicCameraResult;

/* battle_aiStorySub3_8031C94 */
/* battle_aiStorySub3_8031C94: runs the relative-position calculation, advances the
 * textbox cursor blink with fixed parameters (mode 0, step 0x10, rate 2, count 2),
 * then reads the chatbox cursor blink state. The result is the chatbox's state and flag. */
typedef struct {
    u32 blink_state;
    u32 blink_flag;
} StoryBlinkResult;

/* battle_aiUpdate_8031BFA */
/* Result of battle_aiUpdate_8031BFA: the chatbox cursor blink state and the
 * second value the blink read leaves behind. */
typedef struct {
    u32 blinkState;
    u32 blinkAux;
} AiUpdateResult;

/* battle_camScrollTwoPass_8031478 */
typedef struct {
    u32 last_move;
    u32 scroll_bits;
} cam_scroll_result_t;

/* battle_runTextboxUpdateAndSetStateBit1_80313D4 */
typedef struct {
    u32 cameraMoved;
    u32 stateFlags;
} TextboxUpdateResult;

/* battle_scrollAdvanceByPanelStep_8031520 */
/* What the panel-step scroll reports to its caller. */
typedef struct {
    u32 lastMoveFlag; /* flag of the last camera move made */
    u32 hitMask;      /* the caller's mask with the move flags added */
} ScrollStepResult;

/* battle_scrollStep_80314CC */
/* Everything battle_scrollStep_80314CC leaves in registers. */
typedef struct {
    u32 r3, r4, r6, r7, r8, r9, scroll_bits;
} StepResult_battle_scrollStep_80314CC;

/* battle_scrollTickStepOrStop_80313FC */
/* battle_scrollTickStepOrStop_80313FC (080313FC): advance the scroll step, hit-test
 * the scroll wedge, move the camera, and set the arrived flag in the status flags. */
typedef struct {
    CameraDeltaResult camera;
    u32 statusFlags;
} battle_scrollTickResult;

/* battle_setupMessageWindow_80313B0 */
/* Values the message window setup computes for the caller. */
typedef struct {
    u32 camera_move_value, request_flags;
} MessageWindowOutputs;

/* battle_spawnType14Object */
typedef struct {
    BattleObject *object; /* new battle object, NULL if none could be spawned */
    u32 panelY;
    u32 element;
    BattleObject *parent;
} Type14Spawn;

/* camera_edgeScrollTwoPass_8031420 */
/* Everything the routine leaves behind: r0/r1/r2/r5 unchanged from entry,
 * r3 = status of the last camera move, r12 = accumulated status bits. */
typedef struct {
    u32 last_moved; /* whether the last pass moved the camera */
    u32 status;     /* bit 0 = the first pass moved it, bit 1 = the second */
} EdgeScrollResult;

/* camera_initAndActivate_803123E */
/* Result values of the camera init. The entry values setupArg, entryArg1,
 * entryArg2 and cameraArg are handed back as they came in. */
typedef struct {
    u32 setupArg, entryArg1, entryArg2, moveResult, cameraArg, statusWord;
} CameraInitResult;

/* camera_panOnScrollLineTest_803128E */
typedef struct {
    u32 worldPos;
    u32 passThroughA;
    u32 passThroughB;
    u32 cameraMoveValue;
    u32 viewOwner;
    u32 cameraState;
} ScrollCheckResult;

/* camera_recenterAndSetCtrlBits_803135E */
typedef struct {
    CameraDeltaResult move; /* what the camera move leaves for the caller */
    u32 ctrl;               /* control word with the recenter bits set */
} RecenterResult;

/* chatbox_80426C4 */
/* Outcome of the chatbox fade script step. */
typedef struct {
    ScreenFadeResult fade; /* what starting the screen fade left behind */
    u32 cursor;            /* script position after this step */
    u32 succeeded;
} ChatboxFadeStep;

/* chatbox_80426D4 */
/* Outcome of the program-granting script step. */
typedef struct {
    u32 next_cursor; /* script position after the skipped word */
    u32 status;
} ChatboxStep_chatbox_80426D4;

/* chatbox_80426F4 */
/* What the script branch leaves behind for its caller. */
typedef struct {
    u32 script_offset;       /* which script ID of the entry was chosen */
    NaviStats *stats_record; /* navi-stats record the choice was read from */
    u32 next_cursor;         /* from the chatbox setup, or the position after a skipped entry */
    bool started;            /* a script was started: the setup's carry and overflow stand */
    bool skip_carry;         /* carry of the cursor step over an empty entry */
    bool skip_overflow;      /* overflow of the cursor step over an empty entry */
} ChatboxScriptState;

/* chatbox_804271C */
typedef struct {
    u32 result;        /* always 1 */
    u32 table_address; /* always the address of off_804275C */
    u32 queue_offset;  /* offset in the chat box of the last queue field addressed */
    u32 tile_offset;   /* tile buffer offset stored in the slot, if one was claimed */
    u32 next_command;  /* script position after this command */
} ChatboxQueueResult_chatbox_804271C;

/* chatbox_80427B4 */
typedef struct {
    u32 keep_going;
    u32 points_field_offset;
    u32 old_points;
    u32 next_script;
} ChatboxAdvanceResult;

/* chatbox_80427E4 */
typedef struct {
    u32 success;       /* 1 when the step completed */
    u32 store_offset;  /* offset of the stored value inside the chatbox */
    u32 next_text_pos; /* text cursor after the step */
} ChatboxStepResult;

/* chatbox_8042804 */
typedef struct {
    u32 eventFlag; /* what marking the request handed back */
    u32 cursor;    /* text cursor after the step */
} Chatbox8042804Result;

/* chatbox_processScriptEntry_8042678 */
typedef struct {
    u32 processed;
    u32 scriptCursor;
} ScriptEntryResult;

/* chatbox_setTextParamsFromBcdByte_809FE5E */
/* layout as this function uses it */
typedef struct {
    u8 pad_00[4];
    u8 NumberBcd;  /* two-digit BCD number */
    u8 TextParam2; /* passed to the chatbox as is */
} ChatboxBcdParamRecord;

/* chatbox_setTextParamsFromBcdByte_809FE5E */
/* the text parameters handed to the chatbox besides the number */
typedef struct {
    u32 text_param2;
    u32 param_c;
    u32 text_param4;
} ChatboxExtraParams;

/* chatbox_sprite_8042770 */
typedef struct {
    u32 scratch_a, scratch_b, scratch_c;
} call_sprite_update_result_chatbox_sprite_8042770;

/* chatbox_sprite_8042770 */
/* Result of the chatbox sprite setup: the values left by the sprite update and
 * the position just past the consumed entry. */
typedef struct {
    call_sprite_update_result_chatbox_sprite_8042770 update;
    Rec_init_chatbox_sprite_entry_ptr *next_entry;
} ChatboxSpriteResult;

/* chatbox_stepUpdateAndContinue_8042820 */
typedef struct {
    u32 scriptCursor; /* text script cursor past this command */
    u32 lookupStride; /* stride left by the tile lookup */
} ChatboxTileStepResult;

/* checkZCoordModifiers_8031612 */
typedef struct {
    s32 height; /* the height the map gives the object */
    u32 step;   /* the scaled step of the handlers that have one, else 0 */
    u32 detail; /* the height entry's second byte, or its address when it has no handler */
} ZModifier;

/* The results of the height modifier handlers that checkZCoordModifiers_8031612 runs. */
/* Sum of the two header bytes, its operands, and what the header read leaves for the caller. */
typedef struct {
    u32 sum;                                    /* first + second */
    u32 first;                                  /* header byte 0, sign-extended */
    u32 second;                                 /* header byte 2, or 0 when not requested */
    Rec_EntryHeaderRegs_header_ptr *header_ptr; /* current entry header */
    u32 byte1;                                  /* header byte 1 */
} EntryOffsetResult;

/* The two header bytes that are added together, plus the rest of the header
 * lookup that is left for the caller. */
typedef struct {
    u32 base;                                   /* header byte 0, sign-extended */
    u32 offset;                                 /* header byte 2, or 0 when it is not requested */
    Rec_EntryHeaderRegs_header_ptr *header_ptr; /* current entry header */
    u32 byte1;                                  /* header byte 1 */
} EntryModifier;

/* Sum of two bytes of the current table entry header, with the operands of the
 * addition and the other header values that are left for the caller. */
typedef struct {
    u32 sum;
    u32 lhs;
    u32 rhs;
    Rec_EntryHeaderRegs_header_ptr *header_ptr;
    u32 header_byte1;
} EntrySumResult;

/* The column count together with the header it was computed from. */
typedef struct {
    u32 column_count;
    EntryHeaderRegs header;
} EntryColumnCount;

typedef struct {
    u32 z_modifier;
    u32 shifted_base;     /* 2 >> n */
    u32 shifted_position; /* first relative position word >> n */
    u32 header_byte1;     /* the shift amount as read from the header */
    bool carry;
    bool overflow;
} ZModifierResult;

typedef struct {
    u32 distance;
    u32 step;          /* STEP_BASE >> shift */
    u32 scaled_offset; /* the relative position value >> shift */
    u32 header_byte1;  /* the entry header's shift byte, as read */
} PanelDistanceResult;

typedef struct {
    u32 distance;      /* half the difference */
    u32 step;          /* unscaled step >> shift */
    u32 scaled_offset; /* relative position word arithmetically shifted by shift */
    u32 header_shift;  /* byte 1 of the entry header, as read */
    bool carry;        /* carry of the last shift */
    bool overflow;     /* signed overflow of the subtraction */
} DistPanelResult;

typedef struct {
    u32 midpoint;     /* halved (extent + position field) */
    u32 scale;        /* SCALE_BASE shifted down by the entry's shift amount */
    u32 scaled_field; /* field from the position record, shifted */
    u32 shift_raw;    /* the entry header's shift byte, unmasked */
    bool carry;       /* carry flag left for the caller */
    bool overflow;    /* overflow flag left for the caller */
} ScaledMidpoint;

/* findFirstEntryWithId_8030B1E */
/* Table header and its entries, sorted by id; layout as this function uses it. */
typedef struct {
    u16 id;
    u16 offset;
} IdEntry;

/* findFirstEntryWithId_8030B1E */
typedef struct {
    IdEntry *entries;
    u16 count;
} IdTable;

/* findFirstEntryWithId_8030B1E */
typedef struct {
    IdEntry *first;  /* first entry with the id, or NULL if absent */
    u32 upper_bound; /* where the binary search's upper bound ended up */
} EntrySearch;

/* getOWObjectGridCellIndex_80316F8 */
/* An overworld object's position, layout as this function uses it: the pixel coordinates. */
typedef struct {
    u8 pad_00[oOWObjectCoords_X];
    s16 x;
    u8 pad_after_x[oOWObjectCoords_Y - oOWObjectCoords_X - sizeof(s16)];
    s16 y;
} OWObjectGridCoords;

/* getOWObjectGridCellIndex_80316F8 */
typedef struct {
    u32 cellIndex;
    u32 tileMask; /* the original also hands the tile mask back to the caller */
} GridCellResult;

/* object_spawnType4Obj8CAtPanel_80EA11C */
/* Spawn object type 0x8C and copy the panel, element and alliance data from
 * the source object into it. Spawning can fail (null pointer), in which case
 * nothing is written. If the new object's Param1 is non-zero, the caller's
 * address is stored in the object and the byte there is set, if it is RAM.
 * FIXED BUG (docs/ORIGINAL_BUGS.md, 8): the original also writes when the address is a jump table in ROM. */
typedef struct {
    u32 panel_x_or_param_set; /* panel X if the spawn failed, else whether Param1 was set (0 or 1) */
    u32 element;
    BattleObject *source;
} SpawnedPanelObjectResult;

/* pet_writeNaviStatPair10And2_813CDC0 */
typedef struct {
    u32 stat_value;    /* the second stat value that was written */
    u32 caller_a;      /* caller's first saved value, restored by the pop */
    u32 caller_b;      /* caller's second saved value, restored by the pop */
} Sub813CDC0Result;

/* reqBBS_addRangeRequests */
typedef struct {
    u32 requestCount;  /* requests queued for the last base id */
    u32 baseTableAddr; /* address of the base id table */
} RangeResult;

/* sub_80311F4 */
typedef struct {
    CameraDeltaResult camera; /* left by the camera move, all zero when nothing was hit */
    u32 flags;
} CameraNudgeResult_sub_80311F4;

/* sub_80312D0 */
/* Values produced by the nudge: the moved camera position and the updated state word. */
typedef struct {
    u32 moved_pos;
    u32 state_word;
} CameraNudgeResult;

/* text_setupTextboxAndStartPrint_8031BB2 */
/* Result of the two-value return: the final blink state and the auxiliary value
 * the original leaves in the second return register. */
typedef struct {
    u32 blink_state;
    u32 cursor_aux;
} TextboxSetupResult;

/* textbox_StepAndRefreshWindow_8031BCA */
/* textbox_StepAndRefreshWindow_8031BCA: 08031BCA-08031BE2 THUMB, bn6f asm03_0.s:26471
 * Steps the textbox cursor: derive the battle target's relative position, advance the
 * cursor blink with fixed parameters, then read back the blink state.
 * Returns the blink state and the extra value the original leaves in r0 and r5. */
typedef struct {
    u32 blinkState;
    u32 blinkExtra;
} CursorRefreshResult;

/* MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player */
typedef struct {
    u32 spawn_param; /* the command's spawn parameter word */
    u32 next_script; /* script pointer past this command */
} NearPlayerSpawn;

/* aiAttack_handleMoveDirectionTimerAndStartNewAttack_80EB502 */
/* What the movement window hands back to the attack dispatcher. */
typedef struct {
    u32 stepDetail;    /* value left by the last step that ran */
    u32 objectAddress; /* address of the battle object */
} MoveWindowResult;

/* ai_attackStrikeFrontPanel */
/* The frame's compare result, plus the other values the attack hands back to its dispatcher. */
typedef struct {
    StrikeStepResult step;
    u32 collisionDataOrAlliance;
    u32 spawnZOrElement;
    u32 spawnParam;
    u32 damage;
} FrontPanelStrikeFrame;

/* ai_chipAttackWaitStep */
typedef struct {
    u32 attack_data; /* temp attack object's counted-down animation, or what leaving the attack state reports */
    u32 ai_data;     /* AI data address after leaving the attack state, else as passed in */
} ChipAttackWaitResult;

/* battleObject_chipSelectAnimTick_8029C08 */
/* The two affine setup values the tick leaves behind for its caller. */
typedef struct {
    u32 tableIndex;
    u32 scaleY;
} ChipSelectAffineValues;

/* battle_deleteObjectWithEffect */
/* What the deletion last looked up: the end of the alive-actor list and its size,
 * or, during a time stop, the tested battle flag and the count passed in. */
typedef struct {
    u32 list_end;
    u32 slot_count;
} DeleteObjectScan;

/* battle_destroyObjectWithEffect */
typedef struct {
    u32 stateOrTimeStop;    /* the new object state, or the time-stop flag while waiting */
    u32 timeStopMaskOrZero; /* the time-stop flag mask while waiting, else 0 */
} DestroyOutcome;

/* battle_spawnEnemyForSlotTick_802AC10 */
/* What the spawn step hands on to its callers */
typedef struct {
    u32 slotOffsetOrFlags; /* offset of the slot's sprite byte, or the sprite's updated flags2 */
    u32 recordSizeOrEntry; /* secondary value of the object spawn */
    u32 bubbleSource;      /* 0 after a spawn: the enemy does not come from a bubble */
} SpawnEnemyStepResult;

/* battle_stateIntroEffectWait */
/* Values the state handler hands back to its caller. */
typedef struct {
    u32 effectArg2;
    u32 effectArg3;
    u32 savedEffectArg; /* the effect dispatch keeps the third effect argument here */
    u32 stateAddress;   /* the battle state the handler worked on */
} IntroEffectWaitResult;

/* check_playerCanAdvanceForward_8034C36 */
/* The gate's verdict, with the values left by the last checks that produce them. */
typedef struct {
    bool allowed;
    u32 check_detail;      /* the running-fade value, the tested flag's bit or the game state's address */
    u32 flag_byte_address; /* byte of the last event flag tested, 0 if the fade stopped the gate first */
} AdvanceGate;


/* ow_updateObjectSprite */
typedef struct {
    u32 z;              /* the object's Z coordinate */
    u32 last_sub_frame; /* index of the last sub-frame read by the first animation frame */
} OwObjectSpriteRefresh;

/* rfu_REQ_recvData */
typedef struct {
    AddOperands_rfu_REQ_recvData flags;
    u32 errorOrReturnAddress;
    u32 sioControlOrCallback;
    u32 callbackOrOldIme;
    u32 hookArgB;
} RequestRecvDataResult;

/* rfu_updateLinkManager */
typedef struct {
    u32 status;
    u32 cleared_value;     /* always zero after the poll */
    u32 link_flag_address; /* left behind by the poll's state-change check */
    u32 status_state;      /* left behind by the poll's status flag test */
} LinkManagerTick;

/* riskyHoneyAttack_init_80EDDA0 */
typedef struct {
    u32 vars_address;       /* address of the attack variables */
    u32 ai_data_flags;      /* AI data flag word after the attack starts */
    u32 spawn_z_or_ai_data; /* spawn height, or the AI data address once the attack starts */
} RiskyHoneyStepResult;

/* sprite_dispatchObjectUpdate_811BDCC */
/* What one object update hands back to its callers. */
typedef struct {
    u32 object;              /* address of the updated object */
    u32 table_address;       /* status flag table, or the palette record if the sprite advanced */
    u32 offset_or_sub_frame; /* offset adjustment result, or the last sub-frame index if the sprite advanced */
} ObjectUpdateDispatchResult;

/* STWI_send_DataTxREQ */
/* What the caller finds after a data send request. */
typedef struct {
    u32 returnAddress;
    u32 callbackOrSioControl;
    u32 sendingOrOldIme;
    u32 flagLhs, flagRhs; /* operands of an addition that gives the final condition flags */
} DataTxRequest;

/* battle_pickRandomPanelInHalf */
typedef struct {
    u32 column;          /* 0 if there was nothing to pick */
    u32 row;             /* if nothing was picked, the value reported by the last panel search or test */
    u32 requiredOrSeed;  /* required filter flags, panel test handler address, or shifted RNG seed */
    u32 excludedOrIndex; /* excluded filter flags, tested panel index, or size of the RNG quotient */
} PickedPanel_battle_pickRandomPanelInHalf;

/* camera_moveByHalfScrollDelta_8031302 */
typedef struct {
    u32 stepFlags;
    u32 moved;
} FollowStepResult;

/* _object_removeCollisionData: what the walk over the panels leaves behind */
typedef struct {
    u32 value;       /* the last value the walk looked at; the end mark of a panel offset list */
    u32 detail;      /* the last row, or what the last panel update read second */
    u32 mask;        /* the collision index bit, or what the last panel update read third */
    u32 table_value; /* the last table address or index used */
    u32 compared, limit; /* operands of the walk's final compare */
} CollisionRemoval;

/* object_updateCollisionPanels_300777C */
/* Operands of the walk's final compare. */
typedef struct {
    u32 compared;
    u32 limit;
} CollisionWalkCompare;

/* What battle_time_stop_flag() returns during time stop: the bit of the battle flags */
enum { BATTLE_FLAG_TIME_STOP = 4 };

/* rfu_updateConnState */
typedef struct {
    u32 message; /* message code, or what the called routine left in its place */
    bool carry, overflow;
} ConnUpdateOutcome;

/* aiAttack_startTempObjectAttack_80ECF48 */
typedef struct {
    AttackSavedRegs saved;   /* values the attack hands back unchanged, plus the attack vars */
    u32 collision_data;      /* address of the object's collision data, from setting its flag */
    u32 spawn_z_or_pool_end; /* last value the spawner left for the Z position / object pool end */
} TempObjectAttackOutcome;

/* ai_attackPeriodicTick */
/* The x and z values handed to the hit object spawn, as the tick leaves them. */
typedef struct {
    u32 x;
    u32 z;
} AttackTickCoords;

/* battleObject_setupCustomChipCursorState_803C59C */
typedef struct {
    CustomCursorRegs cursor;
    u32 transfer_size; /* bytes of the tile upload */
    u32 queue_word;    /* what the tile upload's queueing left behind */
} CustomCursorDraw;

/* link_state16TwoChoiceInput_812E08C */
/* Exit values of the menu step: r0-r3, the value that determines N/Z,
 * and an addition operand pair that reproduces carry and overflow. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flagResult;
    u32 addA, addB;
} LinkMenuExit;

/* submenu_handleLinkResult_812E898 */
/* Register results of one update, plus the values that recreate the final condition flags. */
typedef struct {
    u32 r0, r1, r4;
    u32 add_lhs, add_rhs; /* an addition that yields the final C and V flags */
    u32 nz_value;         /* a value that yields the final N and Z flags */
} LinkMenuResult_sub_812E898;

/* battle_scanColumnsBackwardForPanel_80D2CBE */
typedef struct {
    u32 column;               /* NO_PANEL_FOUND if nothing matched */
    u32 row;                  /* without a match: the extra value of the last panel test */
    FlaggedPanelResult ahead; /* what the last panel search or test left behind */
} BackwardPanelScan;

/* npc_spawnOverworldNPCObjectsForMap */
typedef struct {
    u32 script;         /* where the NPC list switch stopped in its scripts */
    u32 bitfield_entry; /* the tested flag's address if nothing was spawned, else as the list switch left it */
} MapNpcSpawn;

/* somethingWriteChipParams_80126E4 */
typedef struct {
    ChipParamsResult params;
    ChipEffectResult effect; /* what the chip effect handler returned */
    u32 countedChipId;       /* chip ID added to the record counter, 0 if the use was not counted */
} ChipParamsLoad;

/* battle_findStopColumnInRow2_8103038 */
typedef struct {
    u32 column; /* 0 if the panel check failed */
    u32 row;
} PanelSearchResult;

/* Lists of panels, as steps from the enemy's own panel towards the player. */
#define PANELS_ONE_COLUMN_AHEAD           ((const PanelOffset_sub_810222C *)(uintptr_t)A_byte_8101DBC)
#define PANELS_TWO_OR_THREE_COLUMNS_AHEAD ((const PanelOffset_sub_810222C *)(uintptr_t)A_byte_8101DC3)
#define PANELS_THREE_COLUMNS_AHEAD        ((const PanelOffset_sub_810222C *)(uintptr_t)A_byte_8101DD0)

/* AIState.ScriptId: a byte offset into off_8101A84, the scripts that ai_battleObjectStateDispatch runs. */
enum AiScript {
    AI_SCRIPT_OBJECT_PANEL = 0x04,         /* ai_attack9Step */
    AI_SCRIPT_FILTERED_FRONT_PANEL = 0x08, /* ai_dispatchAttack9 */
    AI_SCRIPT_CHECKED_FRONT_PANEL = 0x0C,  /* aiAttack_frontPanelCheckTick_8101E70 */
    AI_SCRIPT_FIRST_FRONT_PANEL = 0x10,    /* ai_attack9PanelChooseState */
    AI_SCRIPT_STOP_COLUMN = 0x14,          /* aiAttack_alternateSetupOrResetTick_8101EBC */
    AI_SCRIPT_STOP_COLUMN_STRONGER = 0x18, /* aiAttack_choosePanelOrResetState_8101EE2 */
};

enum {
    TURNS_BEFORE_ACTION = 3,
    SECOND_TURN_STEP_BIT = 1 << 5, /* bit of the roll that counts the turn twice */
    SECOND_COUNT_BIT = 1 << 3,     /* bit of the roll that counts an attack or a step twice */
};

/* AIAttackVars.AttackStep as the step of a navi change: a byte offset into off_802D72C and off_802D944. */
enum {
    NAVI_CHANGE_STEP_LEAVE = 0,
    NAVI_CHANGE_STEP_LOAD = 4,
    NAVI_CHANGE_STEP_WAIT = 8,
};

/* CurAction during the time freeze: a byte offset into off_80E7294. */
enum {
    FREEZE_ACTION_DIM_SCREEN = 0,
    FREEZE_ACTION_DRAW_CHIP_NAME = 4,
    FREEZE_ACTION_SYNC_HP = 8,
    FREEZE_ACTION_UNDIM_SCREEN = 0xC,
};

/* CurPhase while the action runs: a byte offset into off_80E72B8. */
enum {
    HP_SYNC_PHASE_FIND_TARGET = 0,
    HP_SYNC_PHASE_WAIT = 4,
    HP_SYNC_PHASE_SHOW_GAUGES = 8,
    HP_SYNC_PHASE_END = 0xC,
};

/* battle_targetActorTwoColumnsAhead_80E72C8: how many opponents it can track */
enum { TRACKED_OPPONENTS = 4 };

/* CounterAdd: what adding to a counter of word_200DCF0 leaves */
typedef struct {
    u32 old_value;
    u32 sum;
} CounterAdd;

/* CounterAddResult: what adding to a counter of word_200DCF0 leaves */
typedef struct {
    u32 old_value;
    u32 sum;
} CounterAddResult;

/* CounterAdd_sub_81231A4: what adding to a counter of word_200DCF0 leaves */
typedef struct {
    u32 old_value;
    u32 sum;
} CounterAdd_sub_81231A4;

/* CounterAdd_sub_81231BC: what adding to a counter of word_200DCF0 leaves */
typedef struct {
    u32 old_value;
    u32 sum;
} CounterAdd_sub_81231BC;

/* TimerSum: what adding to a counter of word_200DCF0 leaves */
typedef struct {
    u32 old;
    u32 sum;
} TimerSum;

/* Which edge of the BG window a camera move brings into view (bg_scroll.c). */
typedef enum { SCROLL_EDGE_LEFT, SCROLL_EDGE_RIGHT, SCROLL_EDGE_TOP, SCROLL_EDGE_BOTTOM } ScrollEdge;

/* chatbox_80434E0, chatbox_80436E8: one selectable slot of a number entry */
typedef struct {
    u8 pad_00[4];
    u16 CursorTargets; /* one nibble per direction: the slot to move to */
    u8 pad_06[2];
    u32 TileBufferOffset;
    u8 pad_0C[4];
} ChoiceSlot;

/* one number drawn in the box */
typedef struct {
    u8 ValueIndex;
    u8 pad_01[3];
    u32 unk_04; /* position of its graphics */
    u8 pad_08[4];
} ChoiceLine;

/* chatbox_applyRowOffsets */
typedef struct {
    u32 remainder;  /* what is left of the number after the last digit */
    u32 row_number; /* advanced once per digit */
    u32 rows_drawn; /* digit rows copied to the destination */
} RowOffsetsResult;

/* battle_initDisplayTables_8007628 */
typedef struct {
    S200F3A0 *base_ptr; /* second destination region */
    u32 table_end;      /* address of the terminator in table 2 */
    u16 value;          /* last value written to the second region */
} InitTablesResult;

/* _object_updatePanelParameters */
/* What a panel refresh produces besides the writes to the panel. */
typedef struct {
    u32 entityFlags;      /* collision flags of the entities on the panel, 0 off the grid */
    u32 nextEntryOrRow;   /* collision entry after the last one examined, or the lookup's value off the grid */
    u32 remainingMask;    /* entity mask left over from the collision scan */
    u32 lastFlagsOrIndex; /* last collision flags read, or the last index checked off the grid */
    u32 panelFlags;       /* the flags stored in the panel, 0 off the grid */
} PanelRefresh;

/* e_stepColorCycle */
typedef struct {
    u32 slot_result; /* what filling the second palette slot returned */
    u32 mosaic_high; /* top nibble part of the mosaic size */
} ColorCycleResult;
/* The text drawer (asm03_2.c): draws one string of a text archive into a bitmap of 4 bits per pixel and rearranges that
 * bitmap into tiles */
typedef struct {
    const u16 *archive;                /* halfword offsets of the strings, from the archive's start */
    u32 entry;                         /* low half: the string's number; high half: byte offset of its colour in dword_3006B84 */
    u8 *bitmap;
    u32 vram_dest;
    u32 columns;                       /* width and height in blocks of 2x2 tiles */
    u32 rows;
    const Rec_byte_86ACD60 *glyphs;
    Rec_copy_tile_dest *tiles;         /* where the tiles are built */
} TextDrawing;

/* The glyph width tables (off_8046284) */
enum { TEXT_WIDTHS_DEFAULT, TEXT_WIDTHS_ARCHIVE, TEXT_WIDTHS_NARROW };

/* What drawing a string leaves */
typedef struct {
    u32 pixel_width;
    u32 tile_bytes;
    u32 queue_word; /* the word the transfer queue leaves behind, 1 when nothing was queued */
} TextDrawn;

TextDrawn draw_text_entry(const TextDrawing *text, u32 width_table, bool build_only);
TextDrawn draw_text_commands(const TextDrawing *text, const u8 *command);

/* The commands of a string. Each takes the address of its command and returns the address of the next one. */
const u8 *text_skip_command(const u8 *command);
const u8 *text_skip_two_byte_command(const u8 *command);
const u8 *text_skip_three_byte_command(const u8 *command);
const u8 *text_skip_four_byte_command(const u8 *command);
const u8 *text_skip_box_command(const u8 *command);
const u8 *text_skip_select_command(const u8 *command);
const u8 *text_skip_variant_command(const u8 *command);
const u8 *text_skip_typed_command(const u8 *command);
const u8 *text_advance_pen(const u8 *command, u32 *position_before);
const u8 *text_jump(const u8 *command);
const u8 *text_insert(const u8 *command);

/* Pixel values added to a glyph's pixels: the text colours (dword_3006B84, read from its copy in the ROM) */
#define text_pixel_colors ((const u32 *)(uintptr_t)IWRAM_ROM(A_dword_3006B84))

void draw_default_text(const TextDrawing *text);      /* sprite_runDefaultAnimation */
TextDrawn draw_archive_text(const TextDrawing *text); /* sub_8045FC6 */
TextDrawn build_archive_text(const TextDrawing *text); /* sprite_runAnimationScript */
TextDrawn draw_narrow_text(const TextDrawing *text);  /* loc_8045FE4 */

/* sprite_buildTileBufferAndQueueGfx_8046290 */
typedef struct {
    u32 size; /* bytes written to the buffer */
    u32 vramDest;
    u32 queueWord; /* skip flag, or the word the queue routine leaves behind */
    u32 lastRead;  /* source address of the end of the last half-block read */
    u32 columns;   /* blocks per row */
} TileBuildResult;
TileBuildResult build_and_queue_tiles(u32 vramDest, u32 lastRead);

/* printNumberCmd */
typedef struct {
    const u8 *next_cmd;  /* the next command */
    u32 bcd;             /* the printed value in BCD */
    BlitTileResult blit; /* what the last tile blit left */
} TextNumberResult;
TextNumberResult print_number_cmd(const Rec_print_number_cmd_cmd *cmd);

/* entity_runStateHandler_8046450: a text command that inserts another text */
typedef struct {
    u8 opcode;
    u8 kind;
    u8 table_index;
} TextInsertCommand;

/* callees of the text drawer */
void fill_by_eight_words(u32 dest, u32 size, u32 value);
void zero_fill_by_eight_words(u32 dest, u32 size);
BlitTileResult blit_tile_entry(u32 entry_index);
struct bitmap_reveal_result bitmap_reveal_step(u32 incoming_value);
u32 copy_table_block(Rec_copy_table_block_request *request);
TextDrawn run_script_entry(u32 index, u32 param_0, u32 param_1, u32 param_2, u32 param_3);

/* The camera's Mode as camera_dispatchUpdate_8030054 reads it: byte offsets into its handler table */
enum {
    CAMERA_SCROLL_PLAIN = 0x0,
    CAMERA_SCROLL_PLAIN_TOO = 0x4,
    CAMERA_SCROLL_CLAMPED = 0x8,
    CAMERA_SCROLL_NEXT_POSITION = 0xC,
    CAMERA_SCROLL_PLAIN_LAST = 0x10
};
void dispatch_camera_update(Camera *camera);
u32 camera_init(u32 x, u32 y, u32 z, u32 map_group, u32 map_number); /* camera_init_802FF4C */
void decompress_coord_event(u32 map_group, u32 map_number);          /* decompressCoordEventData_8030aa4 */

/* battle_clampCameraToBounds_80300AC */
typedef struct {
    u32 scrollX;    /* integer part of the clamped X */
    u32 depth;      /* clamped Z, 16.16 */
    u32 cameraYInt; /* integer part of (clamped Y - clamped Z) */
} CameraBoundsResult;

/* Where the sections of a map's coordinate events are read into (decompressCoordEventData_8030aa4) */
#define coord_text_operand ((u16 *)(uintptr_t)A_word_2011A24)
#define coord_text_cursor ((u32 *)(uintptr_t)A_dword_2011A20)
#define coord_text_markers ((u8 *)(uintptr_t)A_byte_2011A26)     /* two bytes */
#define coord_chatbox_scroll ((u8 *)(uintptr_t)A_byte_2013947)
#define coord_stream_value ((u16 *)(uintptr_t)A_word_2013924)
#define coord_stream_markers ((u8 *)(uintptr_t)A_byte_2013926)   /* two bytes */

/* battle_aiPickWeightedPanelTarget: a panel, column 0 when there is none */
typedef struct {
    u32 column;
    u32 row;
} ListedPanel;

/* An entry of a panel list: row << 4 | column */
enum { LISTED_PANEL_COLUMN = 7, LISTED_PANEL_ROW_SHIFT = 4 };

ListedPanel ai_pick_weighted_panel_target(u32 required_flags, u32 forbidden_flags, BattleObject *object);
void run_for_object_slot(u32 panelX, u32 panelY, u32 slot, u32 spawnZ, BattleObject *parent);

/* The chatbox with the bytes at 0x1F0 that animate the mugshot's mouth; each pair is one value for two pictures. Their exact
 * meanings are not known. */
typedef struct {
    u8 bytes_0[2];
    u8 bytes_2[2]; /* the current frame */
    u8 bytes_4[2];
} ChatboxMouthState;

typedef struct {
    u8 chatbox_start[0x1F0];
    ChatboxMouthState Mouth; /* 0x1F0 */
} ChatboxWithMouth;

void chatbox_runScript_impl(u16 *archive, u32 script_idx); /* chatbox_runScript */

/* callees of chatbox_runScript */
void zero_fill_by_word(u32 dest, u32 size);
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
void chatbox_or_eFlags2009F38(u32 bits);
void chatbox_clear_buffers(Chatbox *chatbox);
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

u32 run_chatbox_script_and_load_graphics(u16 *archive, u32 script_idx, u32 palette_flag); /* chatbox_runScript_803FDA4 */
void battleObject_updateSpriteGfxForAll(void);
u32 upload_changed_frame_tiles(Rec_load_anim_frame_tiles_obj *obj, u32 queue_word);
u32 load_sprite_palette(ObjectSprite *sprite);

/* The per-frame handlers of the scenario effects (jt_80038E8) and of the overworld's battle objects (off_80039F8) */
void battleObject_perFrameUpdate(void);
void runCyberWorldFrame(void);
void performBeastOutBattleAiTick(void);
void update_crow_lesson_state(void);
void run_multi_enemy_ai_tick(void);

/* battleObject_updateSpriteGfxForAll_8046854: one of the five sprite objects at byte_2011860, as it uses them */
typedef struct {
    u8 Flags;
    u8 pad_01[0x1F];
    u8 Sprite[0x38]; /* 0x20 */
} SpriteObject2011860;

/* The chip select (Custom screen) in battle */
u32 update_chip_select_screen(void);                     /* battle_initChipSelect_802BD60 */
u32 run_chip_select_battle_phase(BattleState *battle);   /* battle_updateChipSelectInit_80094B6 */
void setup_navi_display(const Rec_setup_navi_display_entry *records, NaviDisplay *display, const Rec_off_802C3FC *portraits);
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* battle_getStateTableEntryPtr_802C8EA */
typedef struct {
    u32 entry;       /* dword_2036820 + side_offset */
    u32 side_offset; /* PlayerSide * entry size */
} StateTableLookup;

/* The panel changes of object.c: each returns whether the panel changed */
bool crack_panel_at(u32 panel_x, u32 panel_y);  /* object_crackPanelDup1 */
bool break_panel_at(u32 panel_x, u32 panel_y);  /* object_breakPanel_dup3 */
bool poison_panel_at(u32 panel_x, u32 panel_y); /* object_panel_setPoison */

/* The Cybercrow of the overworld (asm29.c) */
void trigger_npc_cutscene(OverworldMapObject *npc); /* npc_triggerCutscene */

/* The chip select of a battle (asm03_0_80299B6.c): byte offsets into its tables of steps */
enum { /* CustMenuState, off_802BDDC */
    CHIP_SELECT_OPEN = 0x00,
    CHIP_SELECT_MENU = 0x04,
    CHIP_SELECT_WAIT_BUTTON = 0x08,
    CHIP_SELECT_VIRUS_DATA_NOTICE = 0x0C,
    CHIP_SELECT_FADE = 0x10
};
enum { PREVIEW_STEP_LOAD = 0, PREVIEW_STEP_TILES = 4, PREVIEW_STEP_NAME = 8 }; /* CustMenuStep while a picked chip is shown, off_802BF60 */
enum { /* StateHandled */
    STATE_DISPATCH_BY_TYPE = 0x0,
    STATE_DISPATCH_BEHAVIOR = 0x4,
    STATE_HEAL_EFFECT = 0x8,
    STATE_RUN_OBJECT_HANDLER = 0xC
};

/* battle_fixedPosGuiSpriteInit_811DA00 */
typedef struct {
    u32 x_or_sprite_id;    /* screen x, or the zero sprite id when there is no sprite */
    u32 y_or_table_offset; /* screen y, or the variant's table offset when there is no sprite */
    u32 priority_mask;
    u32 sprite_block;
} GuiSpriteInitResult;

/* chatbox_8043164 */
/* Values the frame leaves behind for its caller. */
typedef struct {
    u32 slotsDrawn;
    u32 shiftOrDigit;
    u32 scriptPos;
    u32 keyBits;
    u32 rowTilesOffset;
} ChoiceFrame;

/* chatbox_80436E8 */
/* The command in the text script: 0xFE, its kind, then the scripts to go on with. */
typedef struct {
    u8 Command;
    u8 Kind;
    u8 AcceptScript;
    u8 RefuseScript;
    u8 CancelScript;
} NumberEntryCommand;

/* chatbox_80436E8 */
/* Where the text script goes on. */
typedef struct {
    u32 new_script; /* 1 if another script starts */
    const u8 *script;
} NumberEntryResult;

/* chatbox_queueEntryToTable_804312C */
typedef struct {
    u32 status;      /* always 1 when an entry is queued */
    u32 cursor;      /* chatbox offset of the last word written */
    u32 record_next; /* source pointer advanced past this record */
} ChatboxQueueResult;

/* chatbox_stateStep_804A024 */
/* Chatbox script state; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Step;
} ChatboxScript;

/* e_condInitSceneListSetup */
/* The scene-list object, layout as this function uses it. Entries are 2 bytes each. */
typedef struct {
    u8 unk_00;
    u8 State;
    u8 pad_02[14];
    u8 EntryCount;
    u8 pad_11[2];
    u8 unk_13;
    u8 pad_14[28];
    u8 Entries[];
} SceneListObject;

/* gfx_renderAnimTileSheet_8001C94 */
/* One frame of a tile sheet animation, layout as this function uses it. */
typedef struct {
    const u16 *tiles; /* tile descriptors of the frame */
} AnimTileSheetFrame;

/* gui_initIndexedSprite */
/* What the function hands back. The first three values depend on whether the index has a sprite. */
typedef struct {
    u32 xOrNoneMark;           /* x position, or 1 when there is no sprite */
    u32 yOrActiveMark;         /* y position, or 1 when there is no sprite */
    u32 positionOffsetOrTable; /* offset into the position table, or the sprite ID table's address */
    u32 spriteBlock;           /* sprite block found while placing it, else the value passed in */
    bool carry;
    bool overflow;
} IndexedSpriteResult;

/* initObjectGuiSpriteVariant */
/* Object that carries a GUI sprite, layout as this function uses it. */
typedef struct {
    u8 Flags;
    u8 pad_01[4];
    u8 Variant; /* 0x05: picks the sprite's look, 0 to 4 */
    u8 pad_06[6];
    u8 unk_0C;
    u8 pad_0D[3];
    u8 Animation; /* 0x10 */
    u8 pad_11[9];
    u16 X; /* 0x1A */
    u8 pad_1C[2];
    u16 Y; /* 0x1E */
} GuiSpriteObject;

/* initObjectGuiSpriteVariant */
typedef struct {
    u32 value;               /* the byte stored at the end */
    u32 y;                   /* start y coordinate */
    u32 priorityMask;        /* left by the priority setter */
    SpriteBlock coordinates; /* sprite sub-entry that received the coordinates */
} GuiSpriteVariantResult;

/* initSpriteVariant */
typedef struct {
    u32 object_addr;   /* address of the object that was set up */
    u32 color_shader;  /* shader applied to the sprite */
    u32 kind;          /* the object's variant kind byte */
    u32 nudge_scratch; /* left over from the Y position adjustment */
    u32 sprite_offset; /* offset of the sprite block that received the shader */
} SpriteVariantResult;

/* link_chooseOfTwoAndSync_812F628 */
/* Final r0-r3 and flags. C/V are expressed as the operands of an ADDS, N/Z as a result value. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 addLhs, addRhs;
    u32 flagValue;
} LinkMenuResult;

/* link_waitBothRecordsThenAdvancePuzzle_812F858 */
/* r0-r3 as the routine leaves them, plus its final flags expressed as the
 * two addends of an ADDS that produces exactly those flags. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flag_lhs, flag_rhs;
} PuzzleStepResult;

/* object_initIndexedVariantSprite_811D530 */
typedef struct {
    u32 x; /* screen position given to the sprite */
    u32 y;
    u32 coordinate_offset;    /* byte offset of the variant's position table entry */
    SpriteBlock sprite_block; /* sprite sub-entry that received the position */
    u32 object_addr;          /* address of the object that was set up */
} VariantSpriteResult_object_initIndexedVariantSprite_811D530;

/* object_setupGuiSpriteVariantA_811DAF0 */
/* A GUI object that shows one of several variants of this sprite. */
typedef struct {
    u8 state; /* 0x00 */
    u8 pad_01[4];
    u8 variant; /* 0x05: byte offset into the table of positions, and index of the time */
    u8 pad_06[6];
    u16 time; /* 0x0C */
} GuiSpriteVariant;

/* object_setupVariantSprite */
typedef struct {
    u32 flipMask; /* flip bits mask; 1 for a variant without a sprite */
    u32 frame;    /* new current frame; 1 for a variant without a sprite */
    u32 flipBits; /* flip bits now set; the sprite table's address for a variant without a sprite */
    u32 sprite;   /* address of the sprite data; unchanged for a variant without a sprite */
} VariantSpriteResult;

/* sceneUpdate_804A078 */
/* Scene state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x22];
    u16 ChipId; /* chip whose data is queued when the scene is torn down */
} SceneUpdateRecord;

/* screenFadeUpdateTick_8049F32 */
/* layout as this function uses it: the work struct that controls the screen fade sequence */
typedef struct {
    u8 unk_00;
    u8 Step;
} ScreenFadeWork;

/* sprite_initGuiSprite1E_811DB7C */
typedef struct {
    u32 screenX;
    u32 screenY;
    u32 priorityMask;
    u32 spriteBlock;
} GuiSpriteSetup_sub_811DB7C;

/* sprite_initGuiSprite8E_811D410 */
typedef struct {
    u32 scale;         /* the value stored in the object's Scale byte */
    NudgeResult nudge; /* what the per-state vertical offset lookup produced */
    u32 spriteBlock;   /* sprite sub-entry that received the coordinates */
} GuiSpriteInitResult_sprite_initGuiSprite8E_811D410;

/* sprite_spawnEffect */
/* What the spawner leaves for its caller: the screen position, the sprite priority
 * mask, the sprite block that was positioned, and the block offset and record address
 * whose sum sets the final flags. */
typedef struct {
    u32 x, y;
    u32 priorityMask;
    u32 block;
    u32 recordAddress;
} SpawnEffectResult;

/* sub_8001C52 */
/* One tile to change: where in the layer (in bytes), and its new tile and flip bits. */
typedef struct {
    u32 offset;
    u32 tile;
} MapTileChange;

/* sub_8049F8A */
/* The object this chatbox step works on: layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 State;
} ChatboxStepRecord;

/* t4_dispatchAndUpdateChoiceOam */
/* What the sub-state handler leaves for the rest of the frame. */
typedef struct {
    SubMenu *menu;
    u32 jump_offset;
    u32 restart_flag;
} ChoiceDispatchResult;

/* battle_preInitSetupState */
/* layout as this function uses it, for the bytes that Joypad has no member for */
typedef struct {
    u8 unk_00;
    u8 State;
    u8 pad_02[0x2E];
    u8 Entries[]; /* two bytes per entry, closed by an end marker */
} BattlePreInitState;

/* battle_setupBegin */
/* layout as this function uses it: the state block of the battle-start handler */
typedef struct {
    Joypad joypad;
    u8 pad_14[0x7C];
    u8 List[]; /* 2-byte entries */
} BattleSetupState;

/* battle_waitChatboxThenInit */
/* layout as this function uses it: the battle module's state block */
typedef struct {
    u8 unk_00;
    u8 State;
} BattleWaitModuleState;

/* reloadCurNaviBaseStats_8120df0 */
/* The result other files see, and the address of the last record looked up. */
typedef struct {
    ReloadNaviResult result;
    u32 lookup_address;
} ReloadOutcome;

/* aiAttack_tickChargeAndFireShot_80EE748 */
/* What the step hands back; each value changes only when the shot is spawned. */
typedef struct {
    u32 shotDamage; /* damage plus attack boost */
    u32 spawnPanelX;
    u32 spawnElement;
    u32 spawnParams;
} ChargeShotValues;

/* battleObject_chipSelectAnimTick_8029C08 */
/* Values of the affine setup that this function hands back to its caller. */
typedef struct {
    u32 tableIndex;
    u32 scaleY;
} ChipSelectTransform;

/* battle_waitLinkResultSyncTick_8009BC8 */
/* Everything one tick of the wait produces. */
typedef struct {
    WaitSyncResult sync;
    RandomChipResult restored_pick; /* filled only when the partner's records were restored */
    u32 count_or_tracked_id;        /* filled by the setup tick and the waiting ticks */
    u32 buffer_or_sync_id;          /* filled by the setup tick and the waiting ticks */
    u32 source_address;
    u32 dest_address;
} LinkSyncTick_battle_waitLinkResultSyncTick_8009BC8;

/* check_playerCanAdvanceForward_8034C36 */
/* The gate's verdict, plus what its last lookups worked with. */
typedef struct {
    bool allowed;
    u32 compared_with; /* fade state compared against, event flag bit, or game state address */
    u32 flag_address;  /* address of the last tested event flag's byte, 0 if no flag was tested */
} PlayerAdvanceCheck;

/* sprite_dispatchObjectUpdate_811BDCC */
typedef struct {
    u32 object;         /* address of the updated object */
    u32 record_address; /* status table, or the palette record if the sprite advanced */
    u32 last_index;     /* handler's result, or the last sub-frame read if the sprite advanced */
} SpriteDispatchResult;

/* decompSprites_80029A8: one entry of a list of sprites to unpack */
typedef struct {
    u8 type;
    u8 pad_01;
    u8 indexLow;
    u8 indexHigh;
} SpriteListEntry;

/* guest stack frame of owMapObject_handlePlayerInteract_809D9E0 that holds the trigger coordinates */
enum { INTERACTION_FRAME_BYTES = 16 };

/* One search-table entry (buildChipSearchTable_811FE7C): each word is (value << 16) | key. */
typedef struct {
    u32 by_number;
    u32 by_unk_18;
    u32 by_code;
    u32 by_category;
    u32 by_element;
    u32 by_quantity;
    u32 by_mb;
    u32 by_pack_value;
} ChipSearchEntry;

/* Result of the confirm/cancel handler. */
typedef struct {
    u32 status;   /* selected step after a confirm, or the cursor routine's "moved" mark */
    u32 lastRow;  /* bottom visible row, from the cursor routine */
    u32 wrap;     /* wrap mode, from the cursor routine */
} PromptInputOutcome;

typedef struct {
    u8 *slot;
    u8 lastCopiedByte;
} BufferedStringCall;

/* text_convertTwoCodeListsToIndices_803C1A8 */
/* The length limits of a record's two character code lists; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x24];
    u16 First;
    u16 Second;
} CodeListLengths;

/* object_timerBeepTick */
typedef struct {
    u32 remaining;      /* frames left; at 0 the object beeps */
    u32 sprite_address; /* what clearing the shader left, if it beeped */
} BeepTick;

/* TakeBugfrags */
typedef struct {
    u32 status;
    bool intact;          /* the count passed its check */
    u32 left;             /* bugfrags left, if it did */
    GameState *gameState; /* where they are kept, if it did */
} BugfragTaking;

/* battleObject_spawnOwnedObjectOnce_810DCCE */
typedef struct {
    u32 owned_object;       /* address of the helper object */
    bool spawned_now;       /* it was spawned by this call */
    SpawnOwnedResult spawn; /* what the spawn left */
} SpawnOnceResult;

typedef struct {
    BattleObject *child;
    BattleObject *parent;
    u32 z_or_pool_end;
} LinkedChild;

/* battle_incrementNaviStatsCounter */
typedef struct {
    u32 count;  /* the counter plus 1 */
    u32 result; /* the same if it is over its cap, else the address of the stored byte */
} NaviCounterIncrement;

/* battle_assignActorSlotToSprite */
typedef struct {
    u32 assigned;    /* 1 if a slot was given to the sprite, else 0 */
    u32 second_left; /* r1 */
    u32 third_left;  /* r2: the sprite's new flags, if it was assigned */
} ActorSlotResult;

/* Results of spawn_child_dispatch. */
typedef struct {
    u32 anim_byte;     /* the rewritten animation byte */
    u32 shifted_ticks; /* the tick count moved into the high nibble */
    u32 anim_offset;   /* offset of the animation byte in the menu */
    u32 frame_mask;
    bool carry;
    bool overflow;
} SpawnChildResult;

/* battle_dispatchNextCmd_81272C4 */
typedef struct {
    SpawnChildResult spawned; /* what the last spawn left */
    bool compared;            /* a compare of the object's state ended the routine */
    u32 value, expected;      /* that compare */
    u32 extra_attr;           /* OAM attribute bits of the last sprite */
} NextCmdResult;

/* object_breakPanel_dup2 */
typedef struct {
    u32 changed;     /* 1 if the panel was broken or cracked */
    u32 flags;       /* the panel's flags word, or what the lookup left without a panel */
    u32 type_or_mask; /* the new panel type, or the flag that was missing, or what the lookup left */
} PanelChange;

/* chatbox_E6_end */
typedef struct {
    bool resumed;         /* a calling script goes on */
    u32 script;           /* its address */
    u32 stack_offset;     /* where the chatbox keeps that address */
    u32 stack_index_bytes;
} ScriptEnd;

typedef struct {
    u32 cursor;      /* cursor moved on to the next entry */
    u32 message_log; /* this board's entries in the message log */
} ChatboxBbsResult;

typedef struct {
    RequestAppend append; /* what registering the BBS request produced */
    u32 nextCursor;       /* the caller's cursor after this request */
} ChatboxRequestResult;

typedef struct {
    u32 second, third, fourth;
    BattleObject *object;
} call_object_spawnType3_result_sub_80C59F6;

/* Result of aiAttack_pickRandomStepOffset_810EF40: the object's X and Y plus a random attack step. */
typedef struct {
    u32 x;         /* object X + (signed step x * facing) << 16 */
    u32 y;         /* object Y, passed through unchanged */
    u32 dyShifted; /* signed step y << 16 */
} AttackStepOffset;

/* Mr. Weather component, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x0B];
    u8 RingScriptMark; /* 0x0B: set once the last ring script has been picked */
    u8 pad_0C[2];
    u8 State; /* 0x0E */
    u8 pad_0F[7];
    u8 TornadoTimer; /* 0x16: counts down while the tornado-hit flag is set */
    u8 pad_17[5];
    u8 PaletteIndex; /* 0x1C: navi palette chosen from the timer */
} WeatherComponent;

/* object_updateCollisionAndResolveCleared_8014606 */
typedef struct {
    u32 linked; /* the linked object that was there, or the flag value of the spawn */
    u32 z_left; /* the address of the collision data, or what the spawn left */
} LinkedUpdate;

/* The number of chips, and what the last tests looked at. */
typedef struct {
    u32 count;
    u32 chip_flag;    /* 0 if no chip was looked at */
    u32 flag_address; /* of the last event flag */
} ChipTally;

/* genericAI_movementRelated_8109952, ai_sweepAttackRunStep */
typedef struct {
    u32 value;
    u32 panelIndexOrAiData;
} MoveToPanelResult;

/* object_syncAppearanceFromRelatedAndDispatchAction */
/* What following the parent and reading the battle state produce. */
typedef struct {
    AttachResult attach; /* positions left by following the parent */
    u32 upperStateBits;  /* the battle state bits above the signal */
    bool signalled;
    bool overflow; /* signed overflow of the parent follow's last subtraction */
} AttachAndSignalState;

/* battle_objectRunCurPhaseHandler */
typedef struct {
    u32 frame_flags_or_phase;
    u32 trigger_mask_or_spawn_info;
    u32 sprite_or_effect_z;
    u32 direction_or_x_step;
    u32 owner_flag_address;
} AttackFrameResult;

/* object_syncAppearanceFromRelatedAndDispatchAction */
/* Final values the callers can observe from the countdown. */
typedef struct {
    u32 timer_before;
    u32 last_value;
    u32 palette_row;    /* palette row from the sprite update, or the spawner notification's value on expiry */
    u32 last_sub_frame; /* index of the last sub-frame read by the sprite update */
} CountdownResult_object_syncAppearanceFromRelatedAndDispatchAction;

/* battle_objectRunCurPhaseHandler */
typedef struct {
    u32 value;        /* height while still falling, else the new phase */
    u32 descentSpeed; /* the same on both paths */
    bool carry;
    bool overflow;
} DescendResult;

/* battle_objectRunCurPhaseHandler */
typedef struct {
    u32 attributesOrPhase;
    ObjectSprite *sprite;
    u32 flagValue;
    bool carry;
} FrameEndCheckResult;

/* battleObject_tickPhaseAndStateUpdate_80BD89C */
/* Values the update leaves behind for its caller. */
typedef struct {
    u32 collision_damage;
    u32 extra_vars;
} PanelAttackLeftovers;

/* battle_dispatchActionPhase */
/* Operand pairs for an addition that leaves a given carry (C) and overflow (V):
 *   C=0 V=0: 0 + 0                    C=1 V=0: 0xFFFFFFFF + 1
 *   C=0 V=1: 0x7FFFFFFF + 1           C=1 V=1: 0x80000000 + 0x80000000 */
typedef struct {
    u32 value;   /* final result, which also gives N and Z */
    u32 carry_a; /* carry_a + carry_b reproduces the final C and V */
    u32 carry_b;
} PhaseWaitResult_battle_phasePlaySoundAndWait;

/* battleObject_tickPhaseAndStateUpdate_80BD89C */
typedef struct {
    u32 value;    /* the value the phase hands back to the caller */
    u32 addend_a; /* addend_a + addend_b yields the C and V flags left on return */
    u32 addend_b;
} PhaseWaitResult_battle_waitPhaseTimerThenEndPhase;

/* object_syncAppearanceFromRelatedAndDispatchAction */
/* What the signal check leaves for its caller. */
typedef struct {
    u32 value;           /* the battle state bits above the signal, or the spawn's result */
    u32 nzValue;         /* value the N and Z flags describe */
    u32 z_or_blind_flag; /* the Z left by following the parent, or the spawn's alliance or blind bit */
    u32 z_or_offset;
} SignalActionResult;

/* battleObject_runPhaseAndDrawMarkers_80BB4CE */
typedef struct {
    u32 result_value;
    u32 result_position;
    u32 nz_value;
    bool carry;
    bool overflow;
} StepResult_battleObject_runPhaseAndDrawMarkers_80BB4CE;

/* battleObject_runCurActionAndTickSprite_80C2AF8 */
typedef struct {
    u32 shader_color;
    u32 level;
} TimerShade;

/* battleObject_beastOutUpdate_80C5654 */
/* Which bits of the value handed back to the caller this update sets, and their contents. */
typedef struct {
    u32 written_mask;
    u32 value;
} TossUpdateReport;

/* battle_dispatchActionPhase */
typedef struct {
    bool carry;
    bool overflow;
} WaitPhaseResult;

/* t3_0xb9_80DC4FC */
typedef struct {
    u32 state;     /* the state the object was moved to */
    u32 flipFrame; /* CurFrame value left by the sprite flip */
    u32 sprite;    /* address of the object's sprite data */
} BattleSpawnResult;

/* t3_0xb9_80DC4FC */
typedef struct {
    u32 value; /* new state, or what the action handler returned */
    u32 extra; /* last byte of the battle check, or the handler's first spawn value */
} BattleSpawnStepResult;

/* battleObject_tickAttachedToParent_80C7980 */
/* What the update leaves behind: the two result values, the object address the
 * helpers leave behind, and the two addends that reproduce its final flags. */
typedef struct {
    u32 status;
    u32 objectAddr;
} PanelVolleyResult;

/* aiAttack_stepStateMachine_80EB04C */
/* aiAttack_arriveAtFuturePanelOnTimer_80EB1F8: one step of the AI attack timer.
 * While StepTimer is above 1 the step keeps waiting. Otherwise the step
 * finishes: it moves the object to its future panel, updates collision,
 * optionally starts the arrival animation, and sets the timer for the next step. */
typedef struct {
    u32 mask_or_name_id; /* left by the mystery-data check, or by starting the animation */
    u32 ai_data_address; /* left by the mystery-data check */
    bool carry;
    bool overflow;
} ArrivalStepResult_80EB1F8;

/* aiAttack_stepStateMachine_80EB04C */
/* What the step leaves behind: the exit routine's result (or its stand-in while the timer runs)
 * and the sign_or_ai_data  values that the exit routine may keep. */
typedef struct {
    ExitAttackResult exit;
    u32 sign_or_ai_data; /* the roll's sign bit, or the AI data address after the mystery data check read it */
} AttackStepResultLeft_aiAttack_stepStateMachine_80EB04C;

/* aiAttack_stepStateMachine_80EB04C */
/* Words this step hands back to its caller, as left by the last routines it ran. */
typedef struct {
    u32 mask_word;
    u32 data_word;
} MoveStepOutcome;

/* aiAttack_stepStateMachine_80EB04C */
typedef struct {
    u32 testMaskOrNameId; /* left by the mystery-data check or the animation start */
    u32 aiDataAddress;    /* left by the mystery-data check */
    bool carry;
    bool overflow;
} TimerTickResult;

/* ai_attackDispatchStepByHitElement_81073F6 */
/* aiAttack_moveToTargetPanelStep_81075E8
 *
 * Counts down the attack's step timer. When the timer is still running, returns
 * with the new timer value and the flags of the subtraction. Once it runs
 * out, snaps the battle object onto the target panel, updates its collision
 * panels, and restarts the timer with the attack step set to the panel-move step.
 */
typedef struct {
    u32 value;         /* new timer value, or the attack step once the timer has run out */
    bool timerRunning; /* true while the step timer is still above zero */
} AiStepResult_aiAttack_moveToTargetPanelStep_81075E8;

/* aiAttack_dispatchHandlerByStateByte_80F6DE4 */
/* What the caller can observe after the hit has been applied. */
typedef struct {
    u32 hitElement;           /* the value written to the attack's hit element */
    u32 extraDamage;          /* high halfword of the attack's damage word */
    CollisionData *collision; /* collision data that received the damage */
    u32 carry;                /* bit 15 of the damage word */
} AttackHitResult;

/* aiAttack_dispatchStepByHitElement_80F4FFE */
/* Result of one panel step: the step's value, the two words left over from
 * setting the moving flag, and the two operands of an addition that reproduce
 * the condition flags the game's code leaves behind. */
typedef struct {
    u32 value;
    u32 collisionData;
    u32 objectFlags;
    u32 flag_a;
    u32 flag_b;
} AttackPanelStepResult;

/* genericAI_movementRelated_8109952 */
/* The value the step leaves for its caller, the carry of its last operation,
 * and the two values that setting the object flag hands back. */
typedef struct {
    bool carry;
    u32 collision_data;
} AttackStepResult_ai_attackStepExpired;

/* ai_attackDispatchStepByHitElement_81073F6 */
/* What the step hands back to its caller, including the condition flags.
 * A keep mask of all ones leaves the caller's previous value in place. */
typedef struct {
    u32 value;
    u32 data;
    u32 flagsKeepMask;
    u32 objectFlags;
    u32 aiDataKeepMask;
    u32 aiData;
    u32 nzSource;
    bool carry;
    bool overflow;
} AttackStepResult_ai_attackStepToTargetPanel;

/* aiAttack_dispatchHitElementHandler_80F3428 */
typedef struct {
    u32 highlight_value; /* what the last highlight call returned, else the value passed in */
    u32 zero_test;       /* zero when the tick ends with the Z flag set */
} AttackTickResult_sub_80F3546;

/* aiAttack_dispatchHandlerByStateByte_80F6DE4 */
typedef struct {
    u32 value;                  /* timer value or exit result; N and Z follow it */
    ExitAttackResult exitState; /* what leaving the attack state hands back */
    bool carry;
    bool overflow;
} AttackTimeoutResult_battle_attackTimeoutToHiddenHitbox;

/* aiAttack_dispatchHitElementHandler_80F3428 */
typedef struct {
    u32 value;          /* new step timer, or the attack step when the step commits */
    bool stillCounting; /* true while the step timer has not expired */
} CommitStepResult_ai_attackCommitStepMove;

/* ai_attackDispatchStepByHitElement_81073F6 */
typedef struct {
    u32 returnValue; /* value handed back to the caller */
    u32 addLhs;
    u32 addRhs;
} CountdownResult;

/* aiAttack_dispatchStepByHitElement_80F4FFE */
typedef struct {
    bool carry, overflow;
} DashAttackResult;

/* ai_attackDispatchStepByHitElement_81073F6 */
/* What the step hands back to its caller besides the AttackStep value. */
typedef struct {
    u32 hitElement;
    u32 detailValue; /* immobile mask, destination row or collision data address */
    u32 flagsValue;  /* object flags or required panel flags */
    u32 maskValue;   /* forbidden panel flags or reserved row */
    u32 cmpLhs;      /* CMP operands that give the final C and V */
    u32 cmpRhs;
} MoveBehindTargetResult;

/* aiAttack_dispatchStepByHitElement_80F4FFE */
/* What one movement step hands back to its caller, including the values left over from its last calls. */
typedef struct {
    u32 status;         /* stop marker, current panel coordinate, or 1 when the panel changed */
    u32 leftoverFirst;  /* old X, path step's panel coordinate, Y delta or collision data */
    u32 leftoverSecond; /* new Y, path step's steering value or old collision X */
    u32 leftoverThird;  /* old Y, range check result or old collision Y */
    u32 nzValue;        /* value that decides N and Z */
    u32 cmpA, cmpB;     /* the comparison that produces the final C and V */
} MoveStepResult_sub_80F5168;

/* ai_attackDispatchStepByHitElement_81073F6 */
typedef struct {
    u32 value;           /* the attack step after teleporting, else the decremented step timer */
    bool still_counting; /* the step timer has not run out yet */
} TeleportStepResult_ai_attackTeleportToTarget;

/* aiAttack_dispatchStepByHitElement_80F4FFE */
typedef struct {
    u32 value; /* timer value, or the attack step once armed */
    u32 collision_data;
    u32 flags;
    bool carry;              /* carry of the timer countdown */
    bool keeps_callee_flags; /* carry and overflow stay as the fire calls left them */
} WoodStepResult_ai_woodAttackStep;

/* ai_attackDispatchStepByHitElement_81073F6 */
/* What the charge state leaves behind for its caller. */
typedef struct {
    bool carry, overflow;
} ChargeResult_ai_attackDispatchStepByHitElement_81073F6;

/* ai_dispatchAttackStep */
/* What the commit leaves behind for its caller. The second scratch value is described
 * as an update: the bits of the current value to keep, and the bits to set. */
typedef struct {
    u32 step_value;
    u32 scratch_keep_mask;
    u32 scratch_bits;
} AiCommitResult;

/* aiStateDispatch_810DA24 */
typedef struct {
    u32 step_value;     /* the picked row, or what preparing the attack left */
    u32 object_address; /* the acting object, as preparing the attack hands it back */
} TargetOrApproachResult;

#define difficulty_attack_sounds ((const u16 *)(uintptr_t)A_aiDifficultySfxIdTable_810D3DE) /* one sound per difficulty (battle_attackRunTierHandlerWithSfx_810D378) */

/* The steps of the link menus (dat33 to dat35) */
#define chip_pack_choice_effects ((EmotionRecord *)(uintptr_t)A_battleEStructSpawnTableA_812C278) /* link_updateChoiceInput_812C884 */
#define chip_pack_window_effects ((EmotionRecord *)(uintptr_t)A_battleEStructRecordTableB_812C280) /* link_initState10FromTwoHalfwords_812D204 */
#define link_window_effects ((EmotionRecord *)(uintptr_t)A_byte_812DADC) /* link_storeValuePairAndShowWindow_812E910 */

LinkSyncRecord *copy_link_state_to_end(void);

/* Does a player's record carry the word and the mode id of our own link state? */
static inline bool link_record_matches(const LinkSyncRecord *record, const LinkState *link) {
    return record->unk_04 == link->Unk_1c && record->LinkModeId == link->LinkModeId;
}

/* Do both players' records? */
static inline bool link_records_match(const LinkSyncRecord *records, const LinkState *link) {
    return link_record_matches(&records[0], link) && link_record_matches(&records[1], link);
}

/* Put the menu's choice and value into the record that goes to the other player. */
static inline void send_menu_position(const SubMenu *menu) {
    LinkSyncRecord *outgoing = copy_link_state_to_end();
    outgoing->State = menu->CursorBPrev;
    outgoing->unk_0A = menu->ListRow;
}

/* What the two connection steps (link_checkRecordsThenSetState1C_812E718, t4_linkCheckEntriesAndTypes_812FE10) leave in
 * registers that their callers keep. */
typedef struct {
    u32 status_or_records;   /* the link frame status, later the address of the records */
    u32 link_address;        /* address of our link state */
    u32 last_record_address; /* address of the second record */
} LinkConnectionRest;

/* battle_tryUseSelectedChip: whether the chip was used, and the selected chip's use frames */
typedef struct {
    u32 used;
    u32 chip_stat;
} ChipUseOutcome;
/* aiAttack_startMoveToChosenPanel_80F3D44: the speed of the move for each attack variant */
#define chosen_panel_move_speeds ((const u32 *)(uintptr_t)A_byte_80F3DB0)
/* battle_findApproachPanelTowardEnemy, battle_pickRandomPanelNearRow_810C2B2: the panel flags that they look for */
#define approach_panel_flags ((const u32 *)(uintptr_t)A_byte_810A290)
#define near_row_panel_flags ((const u32 *)(uintptr_t)A_byte_810C310)

/* aiAttack_spawnHitsOnPanelsAhead_80F08BA */
typedef struct {
    u32 lhs; /* operands of the last compare the original makes */
    u32 rhs;
    u32 rowOrChildFlag; /* from the last panel checked or the last hit spawned */
    u32 lookupOrFlags;
    u32 indexOrFlip;
} SpawnHitsResult;

/* The panel row of a search that started no attack; only the bits in panel_y_mask are valid.
 * An empty mask keeps what the attack setup calls left behind. */
typedef struct {
    u32 panel_y;
    u32 panel_y_mask;
} SwordyStartAttackResult;

/* battle_findApproachPanelTowardEnemy: a panel, or x = 0 for none */
typedef struct {
    u32 x;
    u32 y;
} ApproachPanel;

/* The step tables of four attacks: code addresses */
#define slash_attack_steps ((const u32 *)(uintptr_t)A_off_80EEC84)
#define guard_attack_steps ((const u32 *)(uintptr_t)A_off_8109E8C)
#define launch_attack_steps ((const u32 *)(uintptr_t)A_off_80ED388)
#define thunder_attack_steps ((const u32 *)(uintptr_t)A_off_80EC7B8)

/* What an attack step leaves for the caller */
typedef struct {
    u32 value;
    u32 detail; /* a height, an address or a slot number */
    u32 boost;  /* the last two are arguments of the last spawn */
    u32 damage;
} AttackStepRest;

/* used_chip is 1 if the enemy used a chip, else 0.
 * last_value is the selected chip's use frames, or the frame counter threshold
 * when the counter has not reached it yet. */
typedef struct {
    u32 used_chip;
    u32 last_value;
} EnemyAiPrecheckResult;

/* sub_810D9C4 */
typedef struct {
    u32 tested_flag;
    u32 object_address;
} PickPanelTickResult;

/* ai_setClosestEnemyPanelTarget */
typedef struct {
    u32 success;  /* 1 if a target was set, else 0 */
    u32 packed_y; /* the shifted y on success, else what the panel check passed back */
} ai_target_result;

/* ai_countEnemyFilteredPanels */
typedef struct {
    u32 count;
    u32 columnResult;
} EnemyPanelCountResult;

/* What the function leaves for its caller besides the spawned object's fields. */
typedef struct {
    u32 list_head_or_slot_map; /* the element if an object appeared, else what the spawner left */
    u32 neighbor_or_slot_mask;
} SpawnType5Result;

/* Panel flags by alliance: of ai_attackSpawnVariant, ai_pickFilteredPanelOrRandom, ai_pickPanelInFrontOfEnemies and
 * ai_pickRandomPanelExcludingSelf */
#define landing_panel_filters ((const u32 *)(uintptr_t)A_off_8111D70)
#define landing_region_filters ((const u32 *)(uintptr_t)A_byte_8111D80)
#define row_search_filters ((const u32 *)(uintptr_t)A_byte_81125F0)
#define front_panel_filters ((const u32 *)(uintptr_t)A_byte_8115BA0)
#define other_panel_filters ((const u32 *)(uintptr_t)A_byte_8112B60)

/* dispatchStateHandler_81179AE: the palette that the detail window writes to */
#define detail_palette_entries ((Rec_init_entry_pair_entries *)(uintptr_t)A_byte_30016A8)

/* AI data block, layout as this function uses it: the script state inside it. */
typedef struct {
    u8 pad_00[0x80];
    AIState State;
} AIDataStateRecord;

/* Where the sprites of spriteDispatchState stand, by their kind (byte_811A810, byte_811A813) */
#define slot_sprite_columns ((const u8 *)(uintptr_t)A_byte_811A810)
#define slot_sprite_rows ((const u8 *)(uintptr_t)A_byte_811A813)
#define status_screen_tile_table ((u8 *)(uintptr_t)A_dword_81268F8)   /* tile attributes that MegaMan's status screen starts with (pet_navi_scene_init) */
#define status_screen_sprite_records ((EmotionRecord *)(uintptr_t)A_byte_8126B1C)   /* the sprites of MegaMan's status screen (pet_navi_scene_init) */
#define status_screen_tile_map ((u16 *)(uintptr_t)A_unk_201D720)   /* where the status screen draws the navi's HP (update_pet_navi_display) */
#define folder_slots_taken (eToolkit.S2001c04_Ptr->pad_05[0])   /* 0x02001C09: how many folder slots are in use (subMenu_fillFolderSlot26_812FC50) */
#define anchored_attack_panels ((const u32 *)(uintptr_t)A_byte_8111740)   /* panel conditions, one pair per side (ai_beginAnchoredAttack) */
#define highest_hp_panel_params ((const u32 *)(uintptr_t)A_byte_81125E0)   /* panel conditions, one pair per side (battle_getHighestHpPanelCoordsOnParamPanel) */
#define enemy_name_ids ((u16 *)(uintptr_t)(A_eStruct2035280 + oStruct2035280_VirusNameIdxU16Arr))   /* name of each of the four enemies, 0xFF = none (RetrieveAndRenderEnemyVirusNamesInBattle_801E574) */
#define off_802CD5C ((const u32 *)(uintptr_t)A_off_802CD5C)   /* spawn routine of each time-freeze chip, 29 entries (timefreezeObjectRunFunction_80E1880) */
#define actor_ai_tables ((u32 *)(uintptr_t)A_off_800F3DC)   /* handlers by actor type, then by AI index (battle_dispatchActorAIHandlers) */
#define actor_turn_tables ((u32 *)(uintptr_t)A_off_800F414)   /* handlers by actor type, then by AI index (battle_dispatchActorTurnByTypeAndAIIdx_800F404) */
#define dword_8123A7C ((const u8 *)(uintptr_t)A_dword_8123A7C)   /* where the menu keeps the position of each of the three folder lists (queue_folder_scroll_marker) */
/* The background tiles of the frame of the bar in battleObject_beastSpAdvanceAndDrawTiles_8119A48 */
#define bar_frame_tiles ((u16 *)(uintptr_t)A_hword_8119904)
/* The text archives with the descriptions of the chips, 0x100 chips each */
#define chip_descriptions_first ((u16 *)(uintptr_t)A_TextScriptChipDescriptions0)
#define chip_descriptions_second ((u16 *)(uintptr_t)A_TextScriptChipDesc1)

/* copyBgTilesFromTable: 08119AA0-08119ACC THUMB, bn6f asm32.s:24929
 * Calls CopyBackgroundTiles once per row of a 10-row tile-ID table, starting at
 * column j and stepping the table pointer by 4 bytes per row. Runs `count` calls
 * (at least one), stopping early after 10 rows.
 * Returns the final count and table pointer. */
typedef struct {
    u32 remainingCount;
    u32 tablePtr;
} CopyBgTilesResult;

/* object_scaleGrowStep */
typedef struct {
    u32 value;              /* the scale read back, or what the finishing step produced */
    u32 x_or_second;        /* second word left by the last sprite call */
    u32 y_or_palette;       /* third word left by the last sprite call */
    u32 transform_or_block; /* fourth word left by the last sprite call */
    u32 nz_value;
    bool carry, overflow;
} ScaleStepResult;

/* An object that flickers out; layout as this function uses it. */
typedef struct {
    u8 Flags;
    u8 pad_01[7];
    u8 State;
    u8 Action;
    u8 pad_0A[2];
    u8 Duration; /* requested blink length in frames; 0 = none yet */
    u8 pad_0D[5];
    u8 Timer;
} BlinkOutObject;

/* A sprite that fills a bar while it is shown */
typedef struct {
    u8 pad_00[4];
    u8 BarHidden; /* 0x04 */
    u8 pad_05[0x0B];
    s32 Filled; /* 0x10: in quarters of a tile */
    s32 Tiles;  /* 0x14: how many tiles get filled */
    u32 Ticks;  /* 0x18 */
} BarSprite;

/* The chip of a panel and the one that it shows: another view of S2008450 */
typedef struct {
    u8 pad_00[9];
    u8 Action; /* 0x09 */
    u8 pad_0A[2];
    u8 Code;       /* 0x0C */
    u8 ShownCode;  /* 0x0D */
    u16 Chip;      /* 0x0E */
    u16 ShownChip; /* 0x10 */
    u8 pad_12[6];
    u16 Value;      /* 0x18 */
    u16 ShownValue; /* 0x1A */
} PanelChipState;

/* Results of the effect starters that aiAttack_runTierHandlerStep_80EC39C calls. */
typedef struct {
    PanelOnGrid last_check;
    SpawnType3InitResult_battleObject_spawnType3AndInit_80CC0B2 last_spawn;
    u32 spawn_mask;
} SweepExit;

typedef struct {
    u32 panel_y;
    u32 spawn_param;
} BackColumnSpawnResult;

typedef struct {
    u32 panelXOrSpawnedFlag;   /* panel X if the spawn failed, else the flag bit that was set */
    u32 elementOrAllianceFlip; /* element if the spawn failed, else the copied alliance/flip */
} SpawnTypeEResult;

typedef struct {
    u32 value;                 /* cleared header flags, or what the spawn left when it failed */
    SpawnedBattleObject spawn; /* everything the spawn returned */
} SpawnType46Result;

typedef struct {
    BattleObject *object; /* the new object, or NULL if none could be spawned */
    u32 element;
    BattleObject *parent;
} SpawnChildResult_sub_80E979C;

/* One 0x1D0-byte record of the table at unk_2036120; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x0B];
    u8 unk_0B;
    u8 pad_0C[0x22];
    u16 Timer;
    u8 pad_30[0x1A0];
} BattleEntrySlot;

/* Link screens: words handed on to the screen drawing routines, which keep them while they draw. */
typedef struct {
    u32 progress;              /* the link status, then the address of the record in use */
    u32 link_address;          /* our link state, once it has been looked up */
    u32 second_record_address; /* the second player's record, once the records exist */
} DrawContext;

/* The three words that the link menu's handler leaves for its caller. */
typedef struct {
    u32 progress;    /* the link frame status, then the address of the record pair */
    u32 link_state;  /* address of our link state once the records are checked */
    u32 last_record; /* address of the second player's record */
} LinkMenuWords;

enum { HIGHEST_HP_ENEMIES = 4, HIGHEST_HP_PANELS = 12 };

/* Work area of the search for the enemies with the highest HP. */
typedef struct {
    BattleObject *enemies[HIGHEST_HP_ENEMIES];
    u8 panels[HIGHEST_HP_PANELS]; /* packed (y << 4 | x) of the winning panels */
    s32 highestHp;
    u32 panelCount;
} HighestHpPanelWork;

typedef struct {
    u32 count;
    u32 lastCandidateOrY;
    u32 listEnd;
} HighestHpPanelResult;

#endif

/* The Beast Out exit transition (the steps of off_8038BB0) */
typedef struct ExitTransition {
    u8 idx_00;    /* 0x00 */
    u8 Phase;     /* 0x01: which of the two dispatchers of off_8038B78 runs */
    u8 Step;      /* 0x02: byte offset into off_8038BB0 */
    u8 pad_03[1];
    u16 Timer;    /* 0x04: frames left in the step */
    u8 Round;     /* 0x06: how many scrolls have run */
    u8 pad_07[1];
    u32 Position; /* 0x08: scroll position of the three objects */
} ExitTransition;

/* The player AI's custom screen state (at AIData + 0xF0) */
typedef struct AiCustomState {
    union {
        u8 Step;  /* 0x00: byte offset of the step's handler */
        u16 Unk_00; /* 0x00 */
    };
    u8 pad_02[2];
    u16 Unk_04; /* 0x04 */
    u16 Unk_06; /* 0x06 */
    u8 Started; /* 0x08: set once the first step has been chosen */
} AiCustomState;
/* What the step that picks a target panel reports to the player AI's turn. */
enum { AI_STEP_PICKED_PANEL = 3 };

/* Values the fade-out leaves behind for its caller. They come from whichever
 * step ran last. */
typedef struct {
    u32 data_addr; /* fade parameters, or the object memory table entry */
    u32 table_pos; /* fade slot offset, or the active-object bitfield table entry */
} FadeOutLeftovers;

typedef struct {
    u32 leftoverMask;
    u32 phaseIndex;
} BattleOutcomeResult;

typedef struct {
    u32 sideOrRequestBase;  /* player side, or the claim's request base once a slot is claimed */
    u32 slotsLeftOrNewKind; /* from the status slot claim */
} IntroSetupResult;

typedef struct {
    u32 slideRow;              /* row of the latest slide attempt, else the value passed in */
    u32 rowDeltaOrObjectFlags; /* row change of the collision update, or the flags from the new reservation */
    /* What the last panel check handed back. When no new reservation is made,
     * its first member holds the previous row of the collision update instead. */
    PanelCheckResult_battle_objectCheckPanelByAlliance_800E5AC panelCheck;
} LandingResult;

typedef struct {
    u32 status;
    RowPickRegs pick;
} RowPickAttempt;

/* layout as this function uses it */
typedef struct {
    union {
        u32 NextState;
        struct {
            u8 pad_00[3];
            u8 Step; /* 0 until the effect is started */
        };
    };
    u8 Phase;
    u8 pad_05[3];
    u16 Timer; /* countdown in frames */
} EffectWaitRecord;

/* The two effect arguments, as the latest step leaves them. */
typedef struct {
    u32 effect_arg2;
    u32 effect_arg3;
} EffectWaitArgs;

/* The Beast Out controller at dword_20367F0, with the two battle slots that it watches */
typedef struct BeastOutController {
    union {
        u8 Step;      /* byte offset of the step's handler in off_8014860 */
        u32 StepWord; /* the same, as the first step writes it */
    };
    u8 Result; /* what the step reports */
    u8 pad_05[3];
    BattleSlotRecord SlotA;
    u8 pad_14[4];
    BattleSlotRecord SlotB;
} BeastOutController;

typedef struct {
    u32 map_state, leftover_first, leftover_second, toolkit, leftover_third, leftover_fourth;
} call_sub_80343B0_result;

/* Jack In animation screen state, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Step;
    u8 pad_02[2];
    u16 Timer;
    u8 pad_06[2];
    u32 unk_08;
} JackInScreenState;

/* layout as this function uses it: the state machine bytes at the start of the screen's object */
typedef struct {
    u8 State;
    u8 SubState;
} ScreenStateRecord;

/* layout as this function uses it: the start of the record shared by the step handlers */
typedef struct {
    u8 unk_00;
    u8 Substate; /* current step, as a byte offset into the handler table */
} ChatboxSequenceRecord;

typedef struct {
    u32 still_locked;  /* 1 while the chip lockout check holds, else 0 */
    u32 entry_address; /* soul weapon map data entry that was set */
    u32 entry_offset;  /* that entry's byte offset in the map data */
} ChipLockoutResult_sub_8089C78;

typedef struct {
    u32 value;
    bool lockout_waiting; /* the step stopped at the chip lockout check */
} CutsceneTurnResult;

/* The return value, the values the fade leaves behind, and the carry/overflow of the last compare. */
typedef struct {
    u32 value;
    ScreenFadeResult fade;
    bool carry;
    bool overflow;
} ChipLockoutResult;

typedef struct {
    u32 value;             /* always 1 */
    ScreenFadeResult fade; /* what the last fade routine called leaves behind */
} FinishScreenFadeResult;

/* How the step ended. When the camera script was not started, carry and overflow
 * are those of comparing the scenario effect state with the alive count.
 * When it was started, both are false here and the callee's flags stand. */
typedef struct {
    bool scriptStarted;
    bool carry;
    bool overflow;
} CameraStepResult;

typedef struct {
    u32 handled;
    u32 cameraScriptResult;
} BeastOutResult;

typedef struct {
    u32 handled;         /* always 1 */
    bool still_counting; /* the lockout tick did not pass, so no script was run */
} ChipLockoutCheckResult;

typedef struct {
    u32 value;
    bool carry;
    bool overflow;
} WaitChipLockoutResult;

typedef struct {
    u32 value; /* always 1 */
    bool carry;
    bool overflow;
} Event745InitResult;

/* Result of the counter check: whether the threshold is reached, and the
 * counter value that was compared. */
typedef struct {
    u32 result; /* 1 if the counter has reached the threshold, else 0 */
    u32 count;  /* the counter halfword */
} CounterCheck;

typedef struct {
    u32 succeeded;
    u32 rng_seed_shl1; /* shifted old seed left behind by the RNG step */
} LuckyRollResult;

typedef struct {
    u32 is_set;      /* 1 if the flag is set, else 0 */
    u32 passthrough; /* passed through unchanged (the original only borrows this register) */
} EventFlag216Result;

/* The chip preview scene's work area (word_2036660): a state machine, and the steps of the preview in its second state. */
typedef struct ChipPreviewWork {
    u8 State;       /* 0x00: byte offset of the state's handler */
    u8 Step;        /* 0x01: byte offset of the preview step's handler */
    u16 Timer;      /* 0x02 */
    u16 Unk_04;     /* 0x04 */
    u8 TopCell;     /* 0x06 */
    u8 RowCount;    /* 0x07 */
    u8 pad_08[4];
    u32 FrameCount; /* 0x0C */
    s32 SoundDelay; /* 0x10 */
} ChipPreviewWork;

/* The object the blur effect belongs to; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x10];
    u8 State;
} BlurEffectObject;

/* The two words that the intro step hands on: the spawned enemies' random values on the first frame, later the
 * request word and the event flag's address. */
typedef struct {
    u32 value_word;
    u32 address_word;
} BattleIntroResult;

typedef struct {
    u32 r2;
    u32 saved_r4; /* r4 as on entry (callees overwrite it) */
} ResultPhaseRegs;

/* Addresses and offsets that the step's last callee leaves for the caller */
typedef struct {
    u32 lookupAddress;
    u32 lookupCursor;
} BattleFadeOutResult;

/* layout as this function uses it */
typedef struct {
    u8 X;
    u8 AttrLow;
    u8 Flags;
} BatchEntry;

/* layout as this function uses it: one byte, then the entries back to back */
typedef struct {
    u8 unk_00;
    BatchEntry Entries[];
} BatchScript;

/* Sub-effect work block, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 State;
    union {
        u8 Step;         /* 0 = fade not started yet */
        u16 StepAndNext; /* cleared together when leaving the state */
    };
    u8 pad_04[3];
    u8 KindFlag; /* picks which kind effect follows the fade */
    u8 pad_08[8];
    u32 Timer;
} SubEffectFadeWork;

/* layout as this function uses it: the object of one chip preview step */
typedef struct {
    u8 unk_00;
    u8 State;
    u16 Substate;
    u8 pad_04[2];
    u8 TopCell;
    u8 RowCount;
    u8 pad_08[8];
    s32 Timer;
} ChipPreviewStepObject;

/* Values left behind for the caller: the preview's Y edge, background and tile */
typedef struct {
    u32 background;
    u32 tile;
} PreviewWaitResult;

typedef struct {
    u32 second_sound_arg;
    u32 fade_offset;
} FadeSequenceStep;

typedef struct {
    u32 last_sound_value; /* table value sent with the second sound request */
    u32 fade_offset;      /* from the second screen fade check */
} FadeSoundStepResult;

/* Layout of the battle step object as this function uses it. */
typedef struct {
    u8 pad_00[2];
    union {
        u16 StepAndPhase; /* writing a step here also clears the phase */
        struct {
            u8 Step;
            u8 Phase; /* 0 until the step's first visit has run */
        };
    };
    u8 pad_04[4];
    u16 Timer;
} CrossNetWaitObject;

/* Values the intro hands on to its caller, as its callees left them */
typedef struct {
    u32 heldButtons; /* second player's previous buttons, or what the effect start left */
    u32 newButtons;  /* second player's new buttons, or what the effect start left */
    u32 alliance;    /* alliance of the last joypad update */
} BattleIntroResult_battle_startIntro;

/* The two values handed to the defeat effect, as they stand after the step. */
typedef struct {
    u32 effect_data;
    u32 effect_param;
} LoseStepResult;

/* Battle-end step record, layout as this function uses it. */
typedef struct {
    union {
        u32 NextState; /* 0x00, written as a whole word */
        struct {
            u8 pad_00[3];
            u8 FadeStarted; /* 0x03 */
        };
    };
    u8 SubState; /* 0x04 */
    u8 pad_05[3];
    u16 FadeTimer; /* 0x08 */
} BattleEndStepRecord;

typedef struct {
    u32 previousHeld;   /* replaced by the effect dispatcher's value during setup */
    u32 buttonsOrState; /* replaced by the effect dispatcher's value during setup */
    u32 alliance;
} CrossNetStartResult;

/* Battle control block, layout as this function uses it. */
typedef struct {
    union {
        u32 State; /* overall battle state */
        struct {
            u8 pad_00[3];
            u8 SetupStep; /* 0 until the one-time setup has run */
        };
    };
    u8 SubStep;
    u8 pad_05[3];
    u16 Timer;
} CrossNetBattleControl;

/* Battle sequence state, layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 Step;  /* 0 until the one-time setup has run */
    u8 State; /* battle sequence state */
    u8 pad_05[3];
    union {
        u16 Timer; /* frame countdown */
        s16 SignedTimer;
    };
} LoseSequenceState;

/* The scratch value the last handlers leave for the caller: either what the
 * handlers' own calls left in place (keep_mask keeps all bits, new_value 0), or
 * a value a handler handed back (keep_mask 0). */
typedef struct {
    u32 keep_mask;
    u32 new_value;
} SequenceScratch;

typedef struct {
    u32 step_result; /* the byte at unk_08, or what the strip fill returned */
    u32 strip_tile;  /* changes only when the strip is filled */
} BgScrollYStepResult;

/* The frame of the link menus (battle_runCustomScreenFrame, link_runCommMenuFrame_812B80C and others). */
enum {
    LINK_STATE_MENU = 8,            /* state of the link while its menu is open */
    FRAME_ANIM_TABLE = 0x12,        /* the frame update's animation table */
    PARTNER_CHECK_STEP = 0x14,      /* menu step that compares the two players' records */
    PARTNER_CHECK_LAST_SUBSTEP = 4,
    CURSOR_CHIP = 0xDA,
    CURSOR_MODE = 2
};

typedef struct {
    u32 value;     /* the counted-down timer, or the incoming value when the countdown ended */
    u32 nz_source; /* value whose sign and zeroness give the N and Z flags */
    bool carry;
    bool overflow;
    u32 emotion_flags; /* changed only when the emotion entry is set up */
} ExitCountdownResult;

/* Values that loading a GFX anim script leaves behind for the caller;
 * the first one is also handed on to the sound effect request. */
typedef struct {
    u32 sound_param;
    u32 unk_value;
} LoadLeftovers;

typedef struct {
    u32 slot_table;
    u32 scan_offset; /* byte offset of the slot where the scan ended */
} ClearedStageSlots;

typedef struct {
    u32 r0, r1, r2, r3;
    u32 saved4, saved5, saved6, saved7;
    u32 compareLeft, compareRight, testResult;
} RecvQueueResult;

/* The values this function hands on to its caller besides memory. */
typedef struct {
    u32 status_or_records;   /* the link frame status, later the address of the records */
    u32 link_address;        /* address of our link state */
    u32 last_record_address; /* address of the second record */
} LinkCheckResult;

typedef struct {
    u32 records;      /* address of the packet or of the collected record pair */
    u32 link_address; /* address of our link state, once it was looked up */
    u32 status;
    u32 compared; /* the two values of the deciding comparison */
    u32 limit;
    u32 flag_value; /* the last value that was tested or set */
} LinkMatchResult;

/* A beast transformation's place in its script, and its position. */
typedef struct {
    u8 ScriptOffset; /* 0x00 */
    u8 pad_01[7];
    u32 X; /* 0x08 */
    u32 Y; /* 0x0C */
    u32 Z; /* 0x10 */
} BeastSpScriptState;

/* Pan record, layout as this function uses it. */
typedef struct {
    u8 State; /* 0x00: advanced by one when the pan finishes */
    u8 pad_01[5];
    u16 TimeLeft; /* 0x06: counts down to 0 */
    u8 pad_08[0xC];
    s32 StartX;   /* 0x14 */
    s32 StartY;   /* 0x18 */
    s32 TargetX;  /* 0x1C */
    s32 TargetY;  /* 0x20 */
    s32 TimeStep; /* 0x24: subtracted from TimeLeft each tick */
} CameraPanRecord;

/* Beast-SP countdown state, layout as this function uses it. */
typedef struct {
    u8 Step; /* 0x00: advanced when the countdown expires */
    u8 pad_01[2];
    u8 Phase;  /* 0x03: idle or running */
    u16 Timer; /* 0x04: frames left in the countdown */
} BeastspCountdownState;

/* State of the script that sets up the sprite, layout as this function uses it. */
typedef struct {
    u8 ScriptOffset;
    u8 pad_01[1];
    u8 Animation;
} EnemySpriteScriptState;

/* Enemy sprite record in a script, layout as this function uses it. The halfwords are unaligned. */
typedef struct {
    u8 unk_00;
    u8 X[2];
    u8 Y[2];
    u8 Animation[2];
} EnemySpriteRecord;

/* What the reload leaves behind. */
typedef struct {
    u32 hp_or_bug_value; /* the HP last stored; what applying the programs handed back if none was */
    u32 address;         /* the last navi stats entry or event flag byte looked at */
} NaviReloadLeftovers;

/* Result of scanning a terminated list of u16 entries. */
typedef struct {
    u32 offset;         /* byte offset of the match, or just past the terminator */
    u32 hit_terminator; /* 1 if the end marker was reached, 0 on a match */
} SearchResult;

/* Result of an entry check: the selectable value (1 = selectable, 0 = not, or the raw
 * required alliance byte on mismatch), the byte-table pointer, and the value compared
 * against the result to set the flags. */
typedef struct {
    u32 result;
    u32 table_ptr;
    u32 compare_value;
} EntryCheckResult;

/* chipFolder_init_812349C, chipFolder_screenInit_812345C: where the chip list is drawn, the flag of its records, and where the folder's entry count is. */
enum { CHIP_LIST_X = 0x9D, CHIP_LIST_Y = 0x48, CHIP_LIST_FLAG = 4, FOLDER_ENTRY_COUNT_OFFSET = 5 };

/* How the step leaves the condition flags: either its own, or (keep_current) the ones already there. */
typedef struct {
    u32 nz_value;
    bool carry;
    bool overflow;
    bool keep_current;
} BackgroundStepFlags;

typedef struct {
    RenderInfo *info_ptr;
    u32 flags;
} RenderInfoClearResult;

/* layout as this function uses it: one sound track */
typedef struct {
    u8 flags;
    u8 pad_01[10];
    u8 keyShift; /* 0x0B */
    u8 pad_0C[1];
    u8 finePitch; /* 0x0D */
    u8 pad_0E[66];
} PitchTrack;

/* layout as this function uses it: a music player */
typedef struct {
    u8 pad_00[8];
    u8 trackCount; /* 0x08 */
    u8 pad_09[35];
    PitchTrack *tracks; /* 0x2C */
    u8 pad_30[4];
    u32 ident; /* 0x34 */
} PitchMusicPlayer;

enum { SOUND_QUEUE_CAPACITY = 0x20 };

/* one request of the sound queue at dword_200A490 */
typedef struct {
    u32 Word0;
    u32 Word1;
    u32 Word2;
    u32 Word3; /* code address of the sound driver's function that gets the other words */
} SoundRequest;

/* the sound queue at dword_200A490 */
typedef struct {
    u32 Count;
    u8 DrainCount; /* 0 to 25, one step per drain that had requests */
    u8 pad_05[3];
    SoundRequest *Deferred; /* a request that waits for the song that plays: it goes back into the queue */
    SoundRequest Entries[SOUND_QUEUE_CAPACITY];
} SoundQueue;
#define eSoundQueue (*(SoundQueue *)(uintptr_t)A_dword_200A490)   /* 0x0200A490: requests to the sound driver of this frame */

/* A frame of a graphics animation that is built from blocks: the list of its entries. */
typedef struct {
    const u16 *entries;
} AnimFrameData;

typedef struct {
    u32 cleared_mask; /* the render-info bit that was cleared */
    u32 flag_address; /* address of the cleared event flag's byte */
} ClearedRenderFlag;

/* Code addresses that scripts and tables hold (bn6f_syms.h has only the labels that lifted code uses). */
#define A_battle_dispatchJumpByActorSlotAndAction_804C404 0x0804C404u
#define A_ow_loadCurrentMap 0x0804CAE0u
#define A_render_clearLcdControlBit800_804C52C 0x0804C52Cu
#define A_clearRenderFlags 0x0804C42Cu
#define A_BGScrollCB_BG3UpScroll 0x080019FEu
#define A_battle_dispatchStepHandler_804C700 0x0804C700u
#define A_BGScrollCB_BG3Diagonal3to2Scroll 0x080019D0u
#define A_battleObject_dispatchBeastOutAction_804CBA4 0x0804CBA4u
#define A_renderInfoClearFlag11 0x0804C71Cu
#define A_chatbox_dispatchByStateByte_804C30C 0x0804C30Cu
#define A_BGScrollCB_BG3SlowRightScroll 0x08001A46u
#define A_sub_804C328_clearRenderBit800SetByte8_804C328 0x0804C328u
#define A_BGScrollCB_BG1Diagonal3to2Scroll 0x080019B4u
#define A_bgEffect_tickFullScreenBackground_804CA90 0x0804CA90u
#define A_battleObject_runCurAnimHandler_804CD20 0x0804CD20u
#define A_clear_renderBlendEffect 0x0804CBC0u
#define A_render_hideBg3AndSetUnk2009740State8_804CD3C 0x0804CD3Cu
#define A_cutscene_dispatchFullscreenBackgroundStep_804C510 0x0804C510u
#define A_BGScrollCB_BG3FastLeftScroll 0x08001A6Au

/* Battle intro controller, layout as this function uses it: a state word whose upper bytes are step markers. */
typedef union {
    u32 State;
    struct {
        u8 pad_00[2];
        u8 TimerStep;
        u8 SetupStep;
    };
} BattleIntroController;

typedef struct {
    KindEffectResult effect; /* the dispatch's result; holds the second navi's buttons if none ran */
    u32 alliance;
} StoryStepResult;

/* The record of one side for a battle, at 0x203CBE0 (S203CBE0 is an older view of it): battle_initBattleStateBuffer_800B144
 * fills it, and a link battle sends it to the other side. */
enum { RECORD_TIMES = 20, RECORD_ROLLS = 2, RECORD_EVENT_FLAG_BYTES = 0x28 };
typedef struct {
    u32 Marker;                     /* 0x00 */
    u32 Seed;                       /* 0x04 */
    BattleSettingsRecord *Settings; /* 0x08 */
    NaviStats Stats;                /* 0x0C */
    u16 Times[RECORD_TIMES];        /* 0x70: from unk_20018C0 */
    u16 BestTimes[RECORD_TIMES];    /* 0x98: from battleBestTimes */
    u32 StatDelta;                  /* 0xC0 */
    u32 Bugfrags;                   /* 0xC4 */
    struct {
        u8 Element;
        u8 Bias;
    } Rolls[RECORD_ROLLS];                 /* 0xC8 */
    u8 EventFlags[RECORD_EVENT_FLAG_BYTES]; /* 0xCC */
    u32 Unk_F4;                     /* 0xF4 */
} BattleSideRecord;
_Static_assert(sizeof(BattleSideRecord) == 0xF8, "BattleSideRecord");

/* layout as this function uses it: one collected-chip list entry, empty when the word is 0 */
typedef union {
    u32 word;
    struct {
        u16 ChipId;
        u8 Source;
        u8 pad_03[1];
    };
} CollectedChipEntry;

/* The object a sprite is initialized from; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x8];
    u8 SpriteParam3; /* 0x08 */
    u8 pad_09[0x7F];
    s32 SpriteX; /* 0x88 */
    s32 SpriteY; /* 0x8C */
    s32 SpriteZ; /* 0x90 */
} SpriteInitSource;

/* Title menu state, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Substate; /* 0x01: offset into the substate jump table */
} TitleMenuState;

/* The emotion window; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xD];
    u8 LastMood;
    u8 Mood;
    u8 pad_0F;
    u8 Emotion;
    u8 LastEmotion;
    u8 pad_12;
    u8 BlinkTimer;
    u8 NoBlink;
    u8 pad_15;
    u8 Unk_16;
    u8 Unk_17;
    u8 pad_18[0x34];
    u8 ForcedEmotion;
} EmotionWindow;

/* The record the emotion palette is resolved for; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x48];
    BattleObject *Object;
} EmotionPaletteRecord;

/* layout as this function uses it */
typedef struct {
    u8 State;
    u8 Substate;
    u8 pad_02[0x20];
    u16 unk_22;
} SceneRecord;

/* The state of the counter; layout as this function uses it. */
typedef struct {
    u8 State;
    u8 pad_01[9];
    u16 Count; /* packed decimal digits */
    u16 Limit;
    u8 Cleared;
} BgCounter;

/* The tiles as eBgCounterDrawStep finds them on its stack. */
typedef struct {
    u16 Top[4];
    u16 Bottom[4];
} HexTileIds;

typedef struct {
    u32 value;   /* the drop returned to the caller */
    u32 cmp_lhs; /* CMP operands that leave the original's C and V flags */
    u32 cmp_rhs;
} ChipDropResult;

typedef struct {
    u32 x; /* Chosen column, or zero if no panel qualified. */
    u32 y; /* Chosen row, or the scan's final value on failure. */
} PickedPanel;

typedef struct {
    u32 offset; /* NaviStats byte that was written */
    u32 stat;   /* value written to it */
    u8 *entry;  /* stats record of the last write */
} KeyItemStatUpdate;

typedef struct {
    u32 paletteValue;
    u32 spriteAddress;
} DespawnFadeStep;

enum {
    NAVI_STATS_SIZE = 0x64,
    NO_LEFT_ABILITY = 0xFF,
    DEFAULT_REG_MEMORY = 4,
    DEFAULT_CUSTOM_LEVEL = 5,
    DEFAULT_MEGA_CHIP_LIMIT = 5,
    DEFAULT_MOOD = 0x99,
    DEFAULT_UNK_12 = 0xFF,
    DEFAULT_UNK_27 = 0x1F,
    DEFAULT_BEAST_OUT_COUNTER = 3,
    DEFAULT_HP = 100,
    NO_FOLDER_CHIP = 0xFF,
    FOLDER_REG_BYTES = 3,
    FOLDER_TAG_BYTES = 6
};

enum {
    PREVIEW_FRAMES_PER_CHIP = 8,
    PREVIEW_NAME_TILES = 9,
    PREVIEW_NAME_VRAM = 0x06009560,
    PREVIEW_CODE_VRAM = 0x06009760,
    PREVIEW_ROW_VRAM_BYTES = 0x240, /* two rows of the 9 name tiles */
    PREVIEW_ROW_TILES = 0x12,
    PREVIEW_ROW_TILE = 0xD0AB, /* first tile of a row, with its palette */
    PREVIEW_ROW_TILE_MARKED = 0xA0AB,
    PREVIEW_CHIP_ID_MASK = 0x1FF,
    PREVIEW_CHIP_CODE_SHIFT = 9,
    PREVIEW_CODELESS_CHIPS = 0x160, /* from this chip number on: no code */
    PREVIEW_STEP_SHOWN = 0xC,
    SOUND_PREVIEW_MARKED = 0x91
};

enum {
    TITLE_STEP_INIT = 0,
    TITLE_STEP_FADE = 4,
    TITLE_STEP_COUNTDOWN = 8,
    TITLE_STEP_MENU = 0xC,
    TITLE_STEP_LEAVE = 0x10
};

enum {
    MAP_GROUP_LIST_SKIP = 0, /* a group of maps without mystery data */
    MAP_GROUP_LIST_END_mysteryData_processMapGroups_809F9DC = 1,
    KIND_RANDOM = 5,
    USED_PLACES_MAX = 16,
    NO_PLACE = 0xFF
};

enum {
    NAVI_STATS_MODE_OFFSET = 2, /* byte of the navi stats block that both entry points write */
    NAVI_STATS_MODE_FIRST = 1,  /* written by pet_setNaviStatByte2To1_81316EC */
    NAVI_STATS_MODE_SECOND = 2, /* written by loc_81316F2 */
};

enum { NAVI_STATS_SETTING_OFFSET = 1, NAVI_STATS_SETTING_PRIMARY = 1, NAVI_STATS_SETTING_ALTERNATE = 2 };

enum {
    /* offsets of the HP fields in the navi stats block */
    STATS_CUR_HP = 0x40,
    STATS_MAX_HP = 0x42,

    /* HP values chosen by the three entry points */
    PET_HP_ENTRY_A = 800,
    PET_HP_ENTRY_B = 1000,
    PET_HP_ENTRY_C = 1200
};

/* Start of a combo pattern record (layout as this function uses it). */
typedef struct {
    u8 length;  /* number of chips the pattern needs */
    u8 matcher; /* MATCH_SEQUENCE or MATCH_HALFWORDS */
} ComboPattern;

/* One entry of a pattern table; a null entry ends the table. */
typedef const ComboPattern *ComboPatternRef;

/* Bytes of the Navi stats block that NaviStats leaves unnamed; layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u8 unk_08;
    u8 pad_09[4];
    u8 unk_0D;
    u8 pad_0E[4];
    u8 unk_12;
    u8 pad_13[5];
    u8 unk_18;
    u8 pad_19[7];
    u8 unk_20;
    u8 pad_21[5];
    u8 unk_26;
    u8 unk_27;
    u8 unk_28;
    u8 pad_29[4];
    u8 unk_2D;
} NaviStatsUnnamed;

/* One mystery data of a map; a kind of 0 ends the map's list. */
typedef struct {
    u8 Kind;
    u8 Variant;
    u16 Id;
    u32 Places; /* address of its MysteryDataPlace list */
    u32 Contents;
} MapMysteryData;

/* One map group of the table of the internet maps; a null pointer ends its maps. */
typedef struct {
    u32 Group;
    const MapMysteryData *const *Maps;
} MysteryDataMapGroup;

/* A chip list entry, layout as this function uses it. */
typedef struct FolderChipEntry {
    u16 Id;
    u8 pad_02[18];
    union {
        u32 CountWord; /* copy count in the upper half-word */
        struct {
            u16 OccupiedId; /* zero when the slot is empty */
            u16 Copies;
        };
    };
    u8 pad_18[4];
    u16 PackedChip;
    u8 pad_1E[2];
} FolderChipEntry;
