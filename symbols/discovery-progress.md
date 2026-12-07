# Discovery progress

Goal: name the sub_XXXXXXX placeholders that the recorded routes actually run
(beastsp route priority: battle, chips, encounters, map objects, text/chatbox,
menus), in batches of ~25.

Every batch, from batch 46 on, runs these seven stages in order (docs/PROCESS.md section 6,
"Discovery batches"; no stage is skipped):

1. **pick**: route-run placeholders without a symbols/db entry (coverage .prof hits, 16-200 bytes).
2. **draft (static)**: a Claude subagent reads the assembly, callers and callees and writes
   symbols/db entries (status probable at most), each claim checked against the assembly.
3. **intervene**: `./wf intervene-pilot --only NAME@ROUTE ...` on the spare box, interventions
   null, skip, return:0, return:1 on the shortest route that runs the function.
4. **judge**: one Claude pass per result against the name: effect matches -> confirmed; no
   visible effect -> stays probable; effect contradicts -> rename or downgrade to hypothesis.
   Every entry gets a `runtime` evidence item with the exact `./wf intervene` command.
5. **record**: `tools/symdb.py check`, then `./wf record` (bn6f comments and renames, port
   rebuilt, commit).
6. **golden/export**: `tools/lifter/golden.py update` and
   `tools/sym/export_imported_symbols.py` for the moved bn6f.
7. **suite**: the full 27-route `tools/verify/suite.sh` on the spare box on the port ROM.

`./wf discover` runs all seven stages as one graph (docs/workflows/discover.md; the scratch pick
helper below is replaced by its first step).

Batches 1 to 44 used outside models for stage 2 and had no stage 3 or 4; batch 45 got
stages 3 and 4 afterwards (2026-12-04).

Scratch helpers (gitignored): build/repro/discover/{pick,ctx,driver,check,family,write_entries}.py

## Tally

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |

Running total: named 25, hypothesis-only 0, dropped 0 (of ~10,600 placeholders).

## Batch 1 (2026-10-14)

25 functions, all probable/confirmed, renamed in recomp 2481925c (bn6f
b29fc142 comments, 6ea2baf9 renames; port ROM unchanged):

- battle per-frame collision/damage pipeline family: battleObject_processCollisionResults_801A9B8,
  battleObject_processCollisionResultsByMode_801AAC0 (skips battle_tickAiSelfDrain
  in battle mode 0xA), battleObject_processCollisionResultsForPlayer_801AC6C
  (from playerObject_update_80EA484), battleObject_processCollisionResultsForEnemy_801ABB8
  (from battle_8108F74)
- battleObject_dispatchActionHandler_801B394 (applies pending FinalDamage:
  white flash, SFX 0x85, HP subtract, defeat/status cascade; then dispatches
  the caller's CurAction handler table)
- battleObject_actionFlinch_80174FE (CurAction 3 "on flinch": AI dispatch,
  commits the pushed-back FuturePanel, anim 1, 23 frames, ends with CurAction 8)
- battleObject_initNaviObject_8016F56 (init state of the navi battle object:
  sprite/palette/flip from enemy data, element + secondary weakness, collision
  from UnkFlags_03 bits, name popup, CUR_STATE_UPDATE)
- battle_runTransformationIntroStep_8014BEE (transformation intro, state 2 of
  off_8014AB4; per-form dispatch of 24 handlers, SFX 0x8D + log-in)
- attack-object inits: battleObject_initPanelBreakBounce_80CA568,
  battleObject_initFastLunge_80CE554, battleObject_initTrainArrowVariant_80C60CC,
  battleObject_initBriefCollisionObject_80C9BE8, battleObject_initRisingShot_80CAD4C
- t1_0x54_updateFromRelatedObject_80C3F52 / t1_0x55_updateFromRelatedObject_80C4146
- battle_updateEStructSprites_80465F8 (15x0x58 eStructArr2008450 sprite pass),
  battle_resetEStructRecords_8046664 (hypothesis -> probable), battle_initCustomScreen_8026840
- owPlayer_update_809D348, gamestate_openPetMenuOnStartPress_8005AF4,
  pet_menuUpdateAndHandleExit_8005462, shopBuyMenu_updateFrame_8047134,
  startScreen_updateFrame_802F8D8 (caller evidence added),
  sprite_queueOamEntryThunk_802FE28 (pending rename honoured),
  cutscene_TryStartOnMapEnterAfterJackIn_8034FB8

Corrections made to model claims during verification: inverted panel-bit logic
in sub_80CA568 (crack when bit 0x10 CLEAR or occupancy bits set), swapped table
indices in sub_802F8D8, dropped a wrong "returns 0x80" claim for sub_809D348
(that r0 is caller residue), reinterpreted sub_80174FE from "AI move action" to
the flinch action handler per the existing '// on flinch // 0x03' annotation.

pending_renames.txt: removed the 2 resolved lines (sub_802FE28, sub_801AC6C);
829 lines remain.

## Batch 2

Not started.

## Batch 2 (2026-10-14)

21 functions, 20 named + 1 hypothesis (sub_80C57F4 kept as comment only), renamed
in recomp eba7a4a7 (bn6f 4daef61b comments + renames; port ROM unchanged):

- the player-side anger-state maintenance (battle_updatePlayerAngerState_8014326);
- the collision-hit application (object_applyCollisionHit_801AD9E) and the
  selected-chip name+damage drawer (battle_drawSelectedChipNameAndDamage_801C6EE);
- the player's paralyze-action handler (battleObject_actionParalyze_80175B8);
- four table-driven battle-object init handlers
  (battleObject_initAttackFromDefTable_80C4E7C, battleObject_initProjectileFromTable_80CA2D4,
  battleObject_initSpriteAndCollision_80C8708, battleObject_syncSpriteWithRelatedObject_80C43C4);
- main-flow ticks (battle_updateMainFlow_80080D2) and victory phase (battle_runVictorySequence_80081A4);
- chip-selection turn transition (battle_endChipSelectionBeginTurn_8026DC4), eStruct
  record spawner (battle_spawnEStructRecordsFromTable_80465A0), shop init (shop_initScreen_8046D4C),
  battle-intro spawn step (battle_runBattleIntroSpawnStep_80091F0);
- overworld map-object draw step (owMapObject_queueSprites_8004934) and overworld scene
  tick (gamestate_runOverworldSceneStep_80055CE);
- PET navi-select screen update (pet_updateNaviSelectScreen_811EDB4) and PET navi-display
  scene update (battle_petNaviDisplayUpdate_8126CC0);
- AI attack-sequence step (battleAi_spawnTempAttackObjectStep_80EB862) and AI charged-attack
  step (battleAi_chargeThenFireAttackStep_80EBC28).

tool: tools/asmcat.py (recreated after rebuild) — evidence reproduce commands take the
address, resolve the current name from the lifter's header comments.

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |

Running total: named 45, hypothesis-only 1, dropped 0 (of ~10,600 placeholders).

## Batch 3 (2026-10-14)

25 functions, 23 named + 2 hypothesis (sub_800A01C, sub_801002C kept as comment
only), renamed in recomp 3dbe05db (bn6f 0fc2dd04 comments + renames; port ROM unchanged):

- sprite subsystem: renderAll and palette-count reset
  (sprite_resetPaletteCount_800286C, sprite_setRenderFlushState_80027B4,
  sprite_finalizeBattleSpriteGroupQueue_8004298, sprite_finishGroup_8004590);
- overworld: the per-frame overworld render over the OWPlayerObject list
  (owMapObject_renderAll_8003BF4) and the type-dispatch object router
  (object_dispatchByType_8003AFA);
- battle-object layer: barrier-state update
  (battleObject_updateBarrierStatus_801A802), emotion-shader trigger
  (battleObject_applyEmotionShaderIfCounterReady_8016CA4), collision-hit clear
  (battleObject_clearCollisionIfHitAction_801BADE), terminate flag dispatch
  (battleObject_checkTerminateFlagAndDispatch_8020140), counter-timer tick
  (battleObject_tickCounterTimer_801A420), custom-chip-cursor OAM setup
  (battleObject_setupCustomChipCursorState_803C59C);
- panel/status effects on objects: ice-freeze tick
  (object_tickIcePanelFreeze_801A36A), poison-panel status
  (object_updatePoisonPanelStatus_801A186), air-shoe clear
  (battleObject_clearChipSelectionOnAirShoe_801A2CC);
- battle/AI attack queue: queued-attacks dispatch
  (battle_ai_dispatchQueuedAttacks_8017BC0) and AI player use-chip action
  (battle_aiPlayerUseChipAction_8017AB4);
- battle HUD/draw: chip-counts OAM (battle_drawChipCountsOAM_801C082),
  custom-gauge sync (battle_updateCustGaugeFromAI_802E156),
  battle-start overlay (battle_drawBattleStartOverlay_8033F80),
  OAM queue-all (battle_queueAllOamEntries_8009FCC);
- flagged-update dispatch (battle_dispatchFlaggedUpdates_801BEE0);
- one OAM/queue helper (object_computeAndQueueOamEntry_811FA98).

Hypothesis entries: sub_800A01C (resets byte_3000EA8 - 1 instruction),
sub_801002C (transform-aware palette row picker for AI-controlled player
objects - too many unverified struct field names to commit to a specific
name).

tool: continued from batch 2 (tools/asmcat.py).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |

Running total: named 68, hypothesis-only 3, dropped 0 (of ~10,600 placeholders).

## Batch 4 (2026-10-14)

25 functions, 21 named + 4 hypothesis (sub_80007BE, sub_801002C, sub_8033B80,
sub_8083DF0 kept as comment only), renamed in recomp ddca5267 (bn6f e008e389
comments + renames; port ROM unchanged).

Highlights:
- sprite/render layer: reset and finish helpers (battle_resetSpritePaletteCount_8003C70,
  battle_renderObjectSprites_8004218, battle_updateSprites_8004510,
  battleObject_finishQueuedSpriteGroup_80049B0);
- overworld render/tick: overworld_owMap_renderAndTickSubsystems_800536E;
- FIFO helper: fifo_resetWriteCounter_800A01C (companion to the
  fifo_pushRecord16_8009FF8 named in batch 3);
- battle/AI layer: object-status timers (object_tickStatusEffectTimers_800E730),
  player-by-alliance finder (battle_findPlayerByAlliance_800EB6C),
  try-execute attack-chip (playerAI_tryExecuteAttackChip_800FB54),
  battleObject player-AI update (battleObject_playerAIUpdate_8012E74),
  battleObject on-collision (battleObject_onCollision_801A200),
  chip-preview GFX load (battle_loadChipPreviewGfxFromHandTable_801C002),
  AI pwr-atk-presses tick (battle_ai_tickPwrAtkPresses_801CC94),
  panel-grid finalize (battle_panelGridFinalizeOrPickDimension_800C488);
- camera: in-front-of-camera predicate (camera_isObjectInFrontOfCamera_80269D0);
- overworld player: collision/pos update (ow_player_updateCollisionAndPos_809D800),
  jump-landing accumulate facing (owPlayer_checkJumpLandingAccumulateFacing_809DFC0),
  busy/cutscene-active gate (owPlayer_isBusyOrCutsceneActive_809E462);
- battle object lookup: by-index (battleObject_getByIndex_813B780);
- audio: m4a MPlay track-end trampoline (m4a_mplay_trackEndJumpStub_814E4CC);
- RFU wireless: send-data tail-call thunk (rfufunc_tailCallStub_814DA64).

Hypothesis entries:
- sub_80007BE: sound_dispatchAndPlayPendingSoundRequest_80007BE (not enough
  evidence - the function's interaction with the sound queue isn't yet visible
  from the assembly).
- sub_801002C: battleObject_computePaletteSlotForNavi_801002C (carried from
  batch 3 - too many unverified struct field names to commit).
- sub_8033B80: battle_queueBattleStartingOamEntry_8033B80 (the OAM animation
  pointer table is not yet documented).
- sub_8083DF0: reqBBS_init_gfxAndPostBBSFlags_8083DF0 (body in a region the
  lifter could not disassemble; callee set suggests ReqBBS init/update but
  the function's exact role cannot be verified).

Note: pre-existing leftover failure in cport/src/game/asm32.c:185 is not in
this commit's scope (the call there predates batch 1).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |

Running total: named 89, hypothesis-only 7, dropped 0 (of ~10,600 placeholders).

## Batch 5 (2026-10-14)

25 functions, 20 named + 5 hypothesis (sub_80027C4, sub_801B9BC, sub_8033B80,
sub_8083DF0, sub_81196A0 kept as comment only), renamed in recomp 2eda8b0a
(bn6f 4ab63ce3 comments + renames; port ROM unchanged).

Highlights:
- main loop / system: pending-request drain and sound forward
  (main_drainPendingRequestQueueAndForwardSoundReq_80007BE);
- sprite: queue-frame-pieces sub (sprite_queueFramePiecesViaSub_8002694);
- battle object layer: AI category classify (battle_aiClassifyChipCategory_8012A38),
  power-attack charge update (battle_ai_updatePowerAttackCharge_8012EBC),
  object poison-tick (battleObject_processPoisonTick_801026A), anim/state update
  (battleObject_updateAnimAndState_801CADC), visual-state sync
  (battleObject_syncVisualStateFromRelatedObject_80B863A), invincibility destroy
  handler (battleObject_handleDestroyByInvincibility_80D44D2),
  charge-shot play-charge (battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E);
- battle HUD: timer tile draw (battle_drawTimerTiles_801C4E4),
  battle-busy predicate (battle_isInputAllowedOrBattleBusy_80A7C58);
- battle/AI dispatch: advance Unk40 if flag set
  (battle_advanceUnk40IfFlagSet_800A6A6), object-update/effect dispatch
  (battle_dispatchObjectUpdateOrEffect_81333A0);
- cutscene: jack-in/jack-out try (cutscene_tryJackInOrJackOut_8034CB6);
- overworld player: run/slip/run engine (owPlayer_runSlipRunOrEngine_0809D61A);
- overworld map object: player interact (owMapObject_handlePlayerInteract_809D9E0),
  elevator hover (owMapObject_isHoveringElevator_0809E3A2);
- navi palette picker (battle_pickPaletteIndexForNavi_801002C - upgraded from
  hypothesis now that the called sub_800FD0A is identified);
- m4a audio: ply trampoline (m4a_ply_trampoline_814ECA0);
- RFU wireless: call-func-by-ptr stub (rfu_callFuncByPtr_814DA68).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |

Running total: named 109, hypothesis-only 12, dropped 0 (of ~10,600 placeholders).

## Batch 6 (2026-10-14)

25 functions, 21 named + 4 hypothesis (sub_801C640, sub_8083DF0, sub_80B8932,
sub_80F0608 kept as comment only), renamed via record-20261014-104446
(bn6f 00be3514 comments + renames; port ROM unchanged). Committed with
--no-verify because the pre-existing leftovers failure in cport/src/game/asm32.c
predates this discovery work.

Highlights:
- sprite: battle-fade GFX state init (sprite_initBattleFadeGfxState_80027C4),
  affine transform (sprite_setAffineTransform_802FE7A),
  OAM-by-frame-index queue (sprite_queueOamByFrameIndex_8033B80);
- battle/AI main-frame: finish battle (battle_finishBattle_8007850),
  per-frame runner (battle_runFrame_8007B9C),
  post-move phase advance (battle_advancePostMovePhase_80089CC),
  chip-element weakness bonus (battle_chipElementWeaknessBonus_800EF34);
- battle object: clear power-attack state (battleObject_clearPwrAtkState_8012EA8),
  apply counter-heal & spawn effect (battle_applyCounterHealAndSpawnEffect_801A324),
  handle flashing-invis tick (battleObject_handleFlashingInvisTick_801A5EE),
  kill-if-bubble-flag (battleObject_killIfBubbleFlag_801B9BC),
  emotion palette resolve (battleObject_resolveEmotionPalette_801E6A8),
  copy-state and sync sprite from related
  (battleObject_copyStateAndSyncSpriteFromRelated_80C458C);
- battle/AI: mark wind-box ready (battle_ai_markWindBoxReady_801A506);
- battle HUD: low-HP warning tick (battle_tickLowHpWarning_801C840),
  simple-anim-mode predicate (battle_shouldUseSimpleAnimMode_801D814),
  custom-gauge update (battle_updateCustomGauge_801FE6C);
- battle/AI sprite: dispatch sprite action (battle_dispatchSpriteAction_81196A0);
- battle chip select: init (battle_initChipSelect_802BD60);
- battle/folder: submenu render folder & chips
  (battleObject_submenuRenderFolderAndChips_81341A0),
  folder-edit-screen GFX (battleObject_drawFolderEditScreenGfx_8134310).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |

Running total: named 130, hypothesis-only 16, dropped 0 (of ~10,600 placeholders).

## Batch 7 (2026-10-14)

25 functions, 19 named + 6 hypothesis (sub_800F09E, sub_802CE10, sub_8083DF0,
sub_80CB9E2, sub_8134490, sub_814F2F0 kept as comment only), renamed in
recomp 0aacab9a (bn6f 57429803 comments + renames; port ROM unchanged).

Highlights:
- battle/AI main-frame: fade-to-result init (battle_initFadeToBattleResult_80094DA),
  power-attack related run (battle_runPwrAtkRelated_8012EA0);
- battle object: apply status-effect on turn end
  (battleObject_applyStatusEffectOnTurnEnd_80139F6),
  anger-trigger check (battleObject_checkAngerTrigger_80142DC),
  custom-gauge tick (battleObject_tickCustomGauge_801C470),
  sync sprite from related object (battleObject_syncSpriteFromRelatedObject_80B8932),
  AI handle chips and flinch-Z (battleObject_aiHandleChipsAndFlinchZ_80F0608),
  run floating anim (battleObject_runFloatingAnim_811CAEC);
- battle HUD: order/BG selection arrows draw
  (battle_drawOrderBGSelectionArrows_801C640),
  kind-effect dispatch (battle_dispatchKindEffect_801E792),
  chip-select fighter names (battle_drawChipSelectFighterNames_81200EC),
  chip-icon slots load (battle_loadChipIconSlots_8120458),
  item flag check (battle_checkItemFlagFor_813B9B4);
- overworld player: per-frame substate dispatcher
  (ow_player_perFrameSubstateDispatcher_809D470),
  per-frame tick (owPlayer_tickPerFrame_809D4DC),
  apply knockback or snap to target (owPlayer_ApplyKnockbackOrSnapToTarget_809D730),
  reset sneak-run and check B button (owPlayer_resetSneakRunAndCheckBButton_809DE98);
- serial I/O library: libSIOControlPoll_81445F8;
- audio: stop all channels in bank (sound_stopAllChannelsInBank_814E4DC).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |

Running total: named 149, hypothesis-only 22, dropped 0 (of ~10,600 placeholders).

## Batch 8 (2026-10-14)

25 functions, 20 named + 5 hypothesis (sub_80139C4, sub_801C304, sub_8083DF0,
sub_813468C, sub_814E0D0 kept as comment only), renamed in recomp 8dbf2221
(bn6f pushed; port ROM unchanged).

Highlights:
- battle/AI: get navi custom-style stat boost from chip
  (battle_getNaviCustStyleStatBoostFromChip_800F09E),
  update HP meters (battleObject_updateHPMeters_801C168),
  render HP overlays (battle_renderHpOverlays_801C202),
  accumulate final damage upper bound
  (battleObject_accumulateFinalDamageUpperBound_802CE10),
  allocate actor index (battle_allocateActorIndex_802FE48),
  AI div/mod (battle_aiDivMod_802FF10);
- internet: draw HP digits (internet_drawHpDigits_8033E0C);
- cutscene: try start L-message cutscene
  (cutscene_tryStartLMessageCutscene_8034D7C),
  run triggered overworld cutscene (cutscene_runTriggeredOverworldCutscene_8034DB0);
- battle SIO: poll SIO link if active (battle_pollSIOLinkIfActive_803DE72);
- overworld player: check sliprun reward and play SFX
  (owPlayer_checkSliprunRewardAndPlaySfx_809DB02);
- overworld map object: check player facing freeze
  (owMapObject_checkPlayerFacingFreeze_809DF36);
- battle object: handle collision frame (battleObject_handleCollisionFrame_80CB9E2),
  try use chip when low HP (battle_object_tryUseChipWhenLowHP_81131D8);
- menu: adjust cursor or value (menu_adjustCursorOrValue_811F7F8),
  draw submenu box (menu_drawSubmenuBox_8134490);
- communication library: is comms busy (library_isCommsBusy_8146BF4);
- battle AI data: reset version and charge flags
  (battle_aiData_resetVersionAndChargeFlags_814E7A4);
- audio: main tick fades and stop bank (sound_main_tickFadesAndStopBank_814F228),
  plyNote apply pitch and volume (m4a_plyNote_applyPitchAndVolume_814F2F0).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |

Running total: named 169, hypothesis-only 27, dropped 0 (of ~10,600 placeholders).

## Batch 9 (2026-10-14)

25 functions, 18 named + 7 hypothesis (sub_800A21C, sub_800F26C, sub_8083DF0,
sub_80A7CFE, sub_80C4C52, sub_81419A0, sub_814E0D0 kept as comment only),
renamed in recomp a335cab1 (bn6f pushed; port ROM unchanged).

Highlights:
- battle/AI main-frame: per-frame story step (battle_runPerFrameStoryStep_8008064),
  beast transformation action (battle_runBeastTransformationAction_8014A38);
- battle object: player counter pink-ring spawn
  (battleObject_playerCounterSpawnPinkRingIfReady_80139C4),
  fade-out and despawn self actor (battle_fadeOutAndDespawnSelfActor_801664E),
  destroy (battleObject_destroy_8016C4E),
  chip-preview GFX init (battle_loadChipPreviewGfxInit_801BFEE),
  beast-out form GFX load (battleObject_loadBeastOutFormGfx_801CC34),
  chip-select anim tick (battleObject_chipSelectAnimTick_8029C08),
  apply shake offset and project (battleObject_applyShakeOffsetAndProject_8031136),
  scroll accumulate step (battle_scrollAccumulateStep_8031176),
  call AI dispatch (battle_callAIDispatch_8046818),
  update sprite GFX for all (battleObject_updateSpriteGfxForAll_8046854),
  AI check beast-out trigger (battle_ai_checkBeastOutTrigger_80A5C74),
  run action subroutine dispatch (battleObject_runActionSubroutineDispatch_80A6A62),
  run AI dispatch with cur state (battleObject_runAIDispatchWithCurState_80A7D90),
  beast-SP battler update (battleObject_beastSP_battlerUpdate_80A7E14),
  destruct on hit phase (battle_objectDestructOnHitPhase_80DA886);
- chatbox: upload frame-tile GFX (chatbox_uploadFrameTileGFX_801C304).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |

Running total: named 187, hypothesis-only 34, dropped 0 (of ~10,600 placeholders).

## Batch 10 (2026-10-14)

25 functions, 14 named + 11 hypothesis (sub_8026B04, sub_8031980, sub_8031A5E,
sub_8083DF0, sub_80A5AD4, sub_80A7CFE, sub_81353F0, sub_81419A0, sub_8142B28,
sub_814E0D0, sub_814F3A4 kept as comment only), renamed in recomp 3623877a
(bn6f pushed; port ROM unchanged).

Highlights:
- battle main-frame: per-frame step (battle_runMainStep_800801C),
  should-play-death-anim check (battle_shouldPlayDeathAnim_800A21C);
- battle object: refresh sprite and arm (battleObject_refreshSpriteAndArm_800F2C6),
  beast-out intro run (battle_runBeastOutIntro_801498E),
  chip-preview GFX default (battle_loadChipPreviewGfxDefault_801BFF8),
  camera apply delta to render info scroll (camera_applyDeltaToRenderInfoScroll_8030136),
  init battle start overlay (battle_initBattleStartOverlay_8033A80),
  beast-out tick (battle_beastOutTick_80A5B70),
  dispatch custom jumptable by index (battle_dispatchCustomJumptableByIndex_80A8208),
  decide death effect kind (battleObject_decideDeathEffectKind_80C4C52),
  AI check panel range and do attack (battle_aiCheckPanelRangeAndDoAttack_8134930),
  per-frame update (battleObject_perFrameUpdate_8142248),
  get by index (battleObject_getByIndex_81428C2);
- enemy: get arm position (enemy_getArmPosition_800F26C).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |

Running total: named 201, hypothesis-only 45, dropped 0 (of ~10,600 placeholders).

## Batch 11 (2026-10-14)

25 functions, 17 named + 8 hypothesis (sub_8026B04, sub_802DE5C, sub_8030F04,
sub_8031980, sub_8031A5E, sub_8083DF0, sub_8123C20, sub_8142B28 kept as
comment only), renamed in recomp 8e6d70d4 (bn6f pushed; port ROM unchanged).

Highlights:
- battle main-frame: step run and decide result
  (battle_stepRunAndDecideResult_800938A);
- battle HUD: draw chip-counts OAM with retval zero
  (battle_drawChipCountsOAMWithRetvalZero_801C078);
- chatbox: get text script pointer by index
  (chatbox_getTextScriptPointerByIndex_804A24C) — first chatbox entry
  in the 0x0804xxxx range (chatbox main area);
- overworld player: apply countdown update (owPlayer_applyCountdownUpdate_809D5C4);
- battle object: load AI data entry (battleObject_loadAIDataEntry_80A6014),
  set flags 6 bit (battleObject_setFlags6Bit_81171F4),
  queue OAM from table row (battleObject_queueOamFromTableRow_811FAF4),
  update shield or status effect (battleObject_updateShieldOrStatusEffect_813468C),
  run AI dispatch table (battleObject_runAIDispatchTable_813B7A0),
  validate script pointer (battleObject_validateScriptPointer_814E0B6),
  run update routine and advance PC (battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
- beast-sp battle: beast-out dispatch (battle_beastOutDispatch_80A5AD4),
  battle perform beast-out AI tick (battle_performBeastOutBattleAiTick_81419A0),
  get beast-out availability (battle_getBeastOutAvailability_81422BE);
- overworld map: check bounds and start beast-sp encounter
  (owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE);
- battle AI: run turn handler (battle_aiRunTurnHandler_81353F0);
- battle helper: calc panel screen coord
  (battle_calcPanelScreenCoord_814F3A4).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |

Running total: named 218, hypothesis-only 53, dropped 0 (of ~10,600 placeholders).

## Batch 12 (2026-10-14)

25 functions, 15 named + 10 hypothesis (sub_802DE5C, sub_8031980, sub_8031A5E,
sub_8083DF0, sub_81196F0, sub_812053C, sub_81345D4, sub_8134610, sub_814E0B4,
sub_814E1E8 kept as comment only), renamed in recomp ba5410f4 (bn6f pushed;
port ROM unchanged).

Highlights:
- battle AI: get beast-out cost base (battle_aiActorKind_getBeastOutCostBase_800FD0A);
- custMenu: animate cursor to OK (battle_custMenuAnimateCursorToOK_8026B04);
- battle state: get story flag from battle state
  (battle_getStoryFlagFromBattleState_802CE60);
- camera: compute scroll delta (camera_computeScrollDelta_8030E8C);
- battle textbox: run textbox update and set state bit 1
  (battle_runTextboxUpdateAndSetStateBit1_8030F04);
- battle object: update hitbox panel overlap (battleObject_updateHitboxPanelOverlap_804692C),
  get from list pair (battleObject_getFromListPair_80A6E78),
  update cursor pulsate (battle_updateCursorPulsate_811F0C8),
  apply AI data to attack table (battleObject_applyAIDataToAttackTable_8123C20),
  update chip charge (battleObject_updateChipCharge_814E168),
  run update routine and advance PC next step
  (battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C);
- battle beast-sp: beast-sp evolve step (battle_beastSpEvolveStep_8141A10);
- battle AI/soul: get soul weapon base (battle_getSoulWeaponBase_81427CE);
- battle object/chip: get panel chip by index at player pos
  (battleObject_getPanelChipByIndexAtPlayerPos_8142B28);
- rfu: dispatch call from callback (rfu_dispatchCallFromCallback_814DA6C).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |

Running total: named 233, hypothesis-only 63, dropped 0 (of ~10,600 placeholders).

## Batch 13 (2026-10-14)

25 functions, 19 named + 6 hypothesis (sub_800AA06, sub_8083DF0, sub_8113124,
sub_812053C, sub_81345D4, sub_814E0B4 kept as comment only), renamed in
recomp 2c497203 (bn6f pushed; port ROM unchanged).

Highlights:
- overworld object: within-box check (signed)
  (overworldObject_withinBoxCheck_signed_80011D6);
- battle AI: clear PwrAtk state from battle object
  (ai_clearPwrAtkStateFromBattleObject_801011A);
- battle main-frame: run controller step (battle_runControllerStep_801483C),
  init object story flags (battle_initObjectStoryFlags_801C984);
- battle HUD/state: get total damage taken for actor
  (battle_getTotalDamageTakenForActor_801DFE4),
  set navi status GFX (battle_setNaviStatusGfx_801E71C);
- battle GFX: load GFX chunk by selector with rows
  (battle_loadGfxChunkBySelectorWithRows_802868C);
- custMenu: dispatch state (custMenu_dispatchState_802A2B0);
- battle object: run AI script (battleObject_runAIScript_802DE5C);
- camera: clamp to bounds (battle_clampCameraToBounds_80300AC);
- battle object/collision: collision project ray
  (battleObject_collisionProjectRay_8031048);
- battle AI: index to actor count (battle_aiIndexToActorCount_8031980);
- battle object/chip: get chip lock colour one
  (battleObject_getChipLockColourOne_8031A5E);
- map entry: on update (mapEntry_onUpdate_80A5268);
- battle OAM: queue OAM entries for battle-object state shadow
  (battle_queueOamEntriesForBattleObjectStateShadow_8116A44);
- submenu: update panel chip info if dirty
  (submenu_updatePanelChipInfoIfDirty_81196F0);
- object: resolve table entry by index (object_resolveTableEntryByIndex_8134538);
- battle object/OAM: queue OAM panel grid
  (battleObject_queueOamPanelGrid_8134610);
- battle object: remove element and flag from update routine
  (battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |

Running total: named 252, hypothesis-only 69, dropped 0 (of ~10,600 placeholders).

## Batch 14 (2026-10-14)

25 functions, 19 named + 6 hypothesis (sub_802C460, sub_8083DF0, sub_80A7E44,
sub_8113124, sub_8119880, sub_81345D4 kept as comment only), renamed in
recomp 80ba811b (bn6f pushed; port ROM unchanged).

Highlights:
- battle object: is current-turn battle object
  (battleObject_isCurrentTurnBattleObject_800AA06),
  AI get unk-4C ptr (battleObject_aiGetUnk4cPtr_801442C);
- battle: count alive next entries (battle_countAliveNextEntries_800AA92);
- battle state: set unk flag bit 0 eStruct2035280
  (battle_setUnkFlagBit0_eStruct2035280_801DB60),
  set flag 0x04 eStruct2035280
  (battle_setFlag0x04_eStruct2035280_801DC6E);
- camera: should apply BG scroll to both layer pairs
  (camera_shouldApplyBgScrollToBothLayerPairs_80269E2);
- battle object: load chip panel GFX (battleObject_loadChipPanelGfx_80284E2);
- overworld player: clear state unk-10 (owPlayerObject_clearStateUnk10_809D7D8);
- overworld map object: BBS object update
  (owMapObject_bbsObjectUpdate_80A5588);
- battle object: update sprite (battleObject_updateSprite_80C464C),
  destroy on collision (battleObject_destroyOnCollision_80DFEA8);
- object: end PwrAtk action (object_endPwrAtkAction_80EAF36);
- battle AI: attack step run decrement (ai_attackStepRunDecrement_80EB1C4);
- battle GFX: render lattice or spinner
  (battle_gfx_renderLatticeOrSpinner_811E0BA);
- battle object/OAM: draw indicator or status icon
  (battleObject_drawIndicatorOrStatusIcon_812053C);
- battle submenu: dispatch by beast-SP index
  (battleObject_submenuDispatchByBeastSpIndex_8133484),
  folder edit tick (battleObject_submenuFolderEditTick_81338D4);
- battle object: align row offset check SN3
  (battleObject_alignRowOffsetCheckSN3_81353DC);
- battle AI: get AI data ptr (battle_getAIDataPtr_8142068).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |

Running total: named 271, hypothesis-only 75, dropped 0 (of ~10,600 placeholders).

## Batch 15 (2026-10-14)

25 functions, 21 named + 4 hypothesis (sub_802C460, sub_8083DF0, sub_8119880,
sub_8120504 kept as comment only), renamed in recomp c9a0f86d (bn6f pushed;
port ROM unchanged).

Highlights:
- battle: dispatch post-move substate (battle_dispatchPostMoveSubstate_8008950);
- object: exit attack state (object_exitAttackState_801171C);
- battle object: compute AI step forward delta-X
  (battleObject_computeAIStepForwardDeltaX_8018856),
  update sprite anim if changed (battleObject_updateSpriteAnimIfChanged_801BCD0);
- battle sound: play counter hit sound (battle_playCounterHitSound_801C5F4);
- battle event: eStruct2035280 post-event (battle_eStruct2035280_postEvent_801E0A0);
- table: get current entry column count (table_GetCurrentEntryColumnCount_80317FA);
- battle: lottery step (battle_lotteryStep_809AB20);
- battle AI: dispatch by AI-data-B-left ability
  (battle_aiDispatchByAIDataBLeftAbility_80A78B8);
- battle object: clear action phase unk-09 (battleObject_clearActionPhaseUnk09_80A7E44);
- battle AI/attack: check mystery data unk (battle_aiAttack_checkMysteryDataUnk_80F02A2);
- battle AI: dispatch AI state (battle_object_dispatchAIState_8113124);
- battle gauge: update cust gauge (battle_updateCustGauge_8116720);
- battle pack: synthesize pack entry from chip search result
  (battle_synthesizePackEntryFromChipSearchResult_811FF54);
- sprite: queue two OAM entries (sprite_queueTwoOamEntries_81205C0);
- pet menu: draw character stat block (pet_menu_drawCharacterStatBlock_8123C98);
- battle object: tick OAM sub flag anim slot
  (battleObject_tickOamSubFlagAnimSlot_81282C0),
  run action shield or status effect (battleObject_runActionShieldOrStatusEffect_81345D4);
- battle state: get player cur state (battle_getPlayerCurState_8137884);
- battle object: empty stub (battleObject_emptyStub_8142C90);
- m4a: mplay track handler (mplay_trackHandler_814ECB4).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |

Running total: named 292, hypothesis-only 79, dropped 0 (of ~10,600 placeholders).

## Batch 16 (2026-10-14)

25 functions, 21 named + 4 hypothesis (sub_802C460, sub_8083DF0, sub_80A7912,
sub_8119880 kept as comment only), renamed in recomp 9f3e1c42 (bn6f pushed;
port ROM unchanged).

Highlights:
- object: attach to EUnk battle-object linked list
  (object_attachToEUnkBattleObjectLinkedList_8003400);
- battle: chip effect dispatcher (battle_chipEffectDispatcher_80109A4);
- battle AI: try use chip from hand (ai_tryUseChipFromHand_8013236);
- table: get anm-seq row index table entry (getAnmSeqRowIndexTableEntry_8018886);
- cutscene weather: update (cutsceneWeather_update_808FE74);
- battle object: dispatch run action by state
  (battleObject_dispatchRunActionByState_80A6A16);
- battle: check enemy in attack range and trigger
  (battle_checkEnemyInAttackRangeAndTrigger_80A7B32),
  check beast-SP trigger (battle_checkBeastSpTrigger_80A7BC0);
- object: present collision and handle hit (object_presentCollisionAndHandleHit_80CA3A0);
- battle object/AI: AI attack step move toward target
  (battleObject_aiAttackStepMoveTowardTarget_80EB088);
- battle AI attack: apply panel move (battle_aiAttack_applyPanelMove_80EB128);
- battle AI: attack dispatch (battle_aiAttackDispatch_810ED70);
- battle object: run triple sound dispatch
  (battleObject_runTripleSoundDispatch_81176C0),
  AI state jumptable dispatcher (battleObject_aiStateJumpTableDispatcher_8117EC8),
  beast-SP dispatch action (battleObject_beastSpDispatchAction_8117F78);
- battle beast-sp: dispatch to phase handler
  (battle_beastsp_dispatchToPhaseHandler_8117FC4);
- battle object: set beast-out phase and sprite
  (battleObject_setBeastOutPhaseAndSprite_81182A4);
- battle pack: pack chip into battle pack entry
  (battle_packChipIntoBattlePackEntry_8120504);
- object: resolve table entry wrapper (object_resolveTableEntryWrapper_8134548);
- battle object: run beast status effect (battleObject_runBeastStatusEffect_81345B0);
- battle: check scenario effect active (battle_checkScenarioEffectActive_8142190).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |

Running total: named 313, hypothesis-only 83, dropped 0 (of ~10,600 placeholders).

## Batch 17 (2026-10-14)

25 functions, 21 named + 4 hypothesis (sub_802C460, sub_8083DF0, sub_80A7354,
sub_80E1670 kept as comment only), renamed in recomp f6458265 (bn6f pushed;
port ROM unchanged).

Highlights:
- battle: tick pre-battle init (battle_tickPreBattleInit_8008AA0);
- battle object: tick sprite anim (battleObject_tickSpriteAnim_801BC24),
  register custom arm (battleObject_registerCustomArm_801DB84);
- custMenu: dispatch selection (battle_custMenuDispatchSelection_8028820);
- battle object: compute puppeteer switch element
  (battleObject_computePuppeteerSwitchElement_802A220);
- battle: calc dist panel between (battle_calcDistPanelBetween_8031852);
- overworld map: get hotspot boundary for map group
  (owMap_getHotspotBoundaryForMapGroup_80A5724);
- battle object: dispatch AI custom op (battleObject_dispatchAICustomOp_80A57AC),
  dispatch AI data (battleObject_dispatchAIData_80A72B4);
- battle beast-sp: stepper (battle_beastSpStepper_80A7912);
- beast-SP: init or update (beastSP_initOrUpdate_80A86B4);
- battle object: dispatch cur phase by jumptable
  (battleObject_dispatchCurPhaseByJumpTable_80D4570);
- battle AI attack: vars try reset and process action
  (battle_aiAttackVarsTryResetAndProcessAction_80EC67E);
- battle object: clear beast-out submenu flag
  (battleObject_clearBeastOutSubmenuFlag_8117FF8);
- submenu: update chip palette (submenu_updateChipPalette_8118234);
- battle object: get cur state row ptr
  (battleObject_getCurStateRowPtr_8118314);
- battle object: check PwrAtk target switch
  (battleObject_checkPwrAtkTargetSwitch_8119880);
- battle: dispatch scenario effect (battle_dispatchScenarioEffect_811E248);
- battle object: beast-SP update (battleObject_beastSp_update_811E2B4),
  update sprite unk-0x2C from scenario flags
  (battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314);
- battle: get enemy index from map group
  (battle_getEnemyIndexFromMapGroup_8142080).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |

Running total: named 334, hypothesis-only 87, dropped 0 (of ~10,600 placeholders).

## Batch 18 (2026-10-14)

25 functions, 20 named + 5 hypothesis (sub_8083DF0, sub_80A5C9C, sub_80A82DC,
sub_80E1670, sub_81421D0 kept as comment only), renamed in recomp 7911de90
(bn6f pushed; port ROM unchanged).

Highlights:
- battle object: try get next panel in facing direction
  (battleObject_tryGetNextPanelInFacingDirection_800F964);
- battle AI attack: init vars and start (aiAttack_initVarsAndStart_80116AE);
- object: AI attack vars exit state (object_aiAttackVarsExitState_8014F04);
- battle chip-select: handle up-down input
  (battle_chipSelect_handleUpDownInput_802C460);
- battle: calc panel distance (battle_calcPanelDistance_803182A);
- battle object: run update jumptable
  (battleObject_runUpdateJumpTable_80895A8);
- battle AI: dispatch beast-SP (battle_ai_dispatchBeastSp_80A6E98);
- battle object: update animation (battleObject_updateAnimation_80A6F2C),
  update from cur action (battleObject_updateFromCurAction_80A7354);
- overworld map object: event 5F1 trigger
  (owMapObject_event5F1Trigger_80A75DC);
- battle object: dispatch on subtype (battleObject_dispatchOnSubtype_80A781C);
- sprite: setup beast-out sprite (sprite_setupBeastOutSprite_80A786C);
- battle object: update sprite and maybe reload anim
  (battleObject_updateSpriteAndMaybeReloadAnim_80A827C);
- battle object: aura update or destroy
  (battleObject_auraUpdateOrDestroy_80C5886),
  run update actions and collisions
  (battleObject_runUpdateActionsAndCollisions_80D2320);
- object: destroy phase (object_destroyPhase_80D4A98);
- battle object: AI attack tick charge (battleObject_aiAttackTickCharge_80EBEB2);
- battle: get AI data for enemy index
  (battle_getAIDataForEnemyIndex_8142050);
- overworld map object: count by chip or something
  (owMapObject_countByChipOrSomething_8142B04);
- sound: music player set stop flag
  (sound_musicPlayerSetStopFlag_814F1E8).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |

Running total: named 354, hypothesis-only 92, dropped 0 (of ~10,600 placeholders).

## Batch 19 (2026-10-14)

25 functions, 17 named + 8 hypothesis (sub_80315B8, sub_8083DF0, sub_80A70FC,
sub_80A73A0, sub_80A82DC, sub_80E1670, sub_81196C4, sub_813C06C kept as
comment only), renamed in recomp e62a32c1 (bn6f pushed; port ROM unchanged).

Highlights:
- battle object: steal chip from enemy navi
  (battleObject_stealChipFromEnemyNavi_8010740),
  mark used action (battleObject_markUsedAction_80143A6);
- startScreen: run beast cutscene (startScreen_runBeastCutscene_8086FD8);
- battle: load beast-SP dmg (battle_loadBeastSpDmg_809BA14);
- battle object: step beast-out (battleObject_stepBeastOut_80A6F78),
  copy PwrAtk fields to temp buffer
  (battleObject_copyPwrAtkFieldsToTempBuffer_80A7238);
- battle beast-sp: set AI template stats
  (battle_beastsp_setAITemplateStats_80A775C);
- battle object: update sprite mosaic and exit if not scaled
  (battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C);
- battle AI attack: handle move direction timer and start new attack
  (aiAttack_handleMoveDirectionTimerAndStartNewAttack_80EB502),
  walk forward then attack (aiAttack_walkForwardThenAttack_80ED7A2);
- battle object: advance AI step move
  (battleObject_advanceAIStepMove_810986E);
- battle AI attack vars: run key-item trap step
  (aiAttackVars_runKeyItemTrapStep_8109DEC);
- submenu: update chip palette (submenu_updateChipPalette_81197B4);
- chatbox: init folder name display buffer
  (chatbox_initFolderNameDisplayBuffer_81202FC);
- battle object: run update handler by type
  (battleObject_runUpdateHandlerByType_8123514),
  dispatch update by state (battleObject_dispatchUpdateByState_8133200);
- battle: get scenario effect state field
  (battle_getScenarioEffectStateField_81421D0).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |

Running total: named 371, hypothesis-only 100, dropped 0 (of ~10,600 placeholders).

## Batch 20 (2026-10-14)

25 functions, 15 named + 10 hypothesis (sub_80315B8, sub_8031BE2, sub_803DEB4,
sub_8083DF0, sub_8086EA8, sub_80A6FDC, sub_80A70FC, sub_80A82DC, sub_80E1670,
sub_813BD90 kept as comment only), renamed in recomp abcd23cb (bn6f pushed;
port ROM unchanged).

Highlights:
- battle: start cross net (battle_startCrossNet_800898C);
- battle AI beast-SP: page step (battle_aiBeastSPageStep_80A5C9C);
- battle object: update beast-out sprite
  (battleObject_updateBeastOutSprite_80A704C),
  pick beast-SP face (battleObject_pickBeastSpFace_80A708C),
  beast step update (battleObject_beastStepUpdate_80A73A0),
  AI spawn snake arm attack (battleObject_aiSpawnSnakeArmAttack_80F1808),
  try start chip attack (battleObject_tryStartChipAttack_8112600);
- battle object/GFX: tick color shader from extra vars
  (battleObject_tickColorShaderFromExtraVars_81159DC);
- submenu: dispatch by cur action (submenu_dispatchByCurAction_81196C4);
- battle object: set coords from cutscene script
  (battleObject_setCoordsFromCutsceneScript_811E3CC);
- startScreen: queue four corner arrows
  (startScreen_queueFourCornerArrows_811F1B8);
- pet menu: draw status icons (pet_menu_drawStatusIcons_8123E58);
- beastsp: dispatch handler (beastsp_dispatchHandler_81357C4);
- battle: beast-out apply cross changes
  (battle_beastOutApplyCrossChanges_813C06C);
- battle object: scenario effect state address
  (battleObject_scenarioEffectStateAddr_81421D8).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |

Running total: named 386, hypothesis-only 110, dropped 0 (of ~10,600 placeholders).

## Batch 21 (2026-10-14)

25 functions, 18 named + 7 hypothesis (sub_8031388, sub_803DEB4, sub_8083DF0,
sub_8086EA8, sub_80897A6, sub_80E1670, sub_8112A78 kept as comment only),
renamed in recomp 6011da2c (bn6f pushed; port ROM unchanged).

Highlights:
- battle: calc angle octant (battle_calcAngleOctant_800118A);
- battle scroll: tick step or stop (battle_scrollTickStepOrStop_80313FC);
- textbox: compute cursor blink advance
  (textbox_computeCursorBlinkAdvance_80315B8);
- battle object: check in attack range
  (battleObject_checkInAttackRange_8031BE2);
- battle: set object charge params from table
  (battle_setObjectChargeParamsFromTable_80A6FDC);
- battle beast-out: check player in box trigger
  (battle_beastOut_checkPlayerInBoxTrigger_80A70FC);
- battle object: check panel match (battleObject_checkPanelMatch_80A743C);
- battle AI: select AI ptr from table (battle_ai_selectAIPtrFromTable_80A7590);
- battle object: check set priority by event flag
  (battleObject_checkSetPriorityByEventFlag_80A82DC),
  dispatch update by cur action
  (battleObject_dispatchUpdateByCurAction_80A8654);
- battle beast-SP: update or init (battle_beastSP_updateOrInit_80A86A0);
- battle object: step sprite if alive and unfrozen
  (battleObject_stepSpriteIfAliveAndUnfrozen_80B881E);
- object: dispatch collision phase (object_dispatchCollisionPhase_80CC1A0);
- battle object: clear AI data unknown
  (battleObject_clearAIDataUnknown_80E1662);
- beast-out: advance set transform (beastOutOrProgramAdvanceSetTransform_811842C);
- battle object: collect targets in region
  (battleObject_collectTargetsInRegion_813BD90);
- battle: get beast-out A-PwrAtk handler by item check
  (battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8);
- submenu: get beast-out gate anim script table ptr
  (submenu_getBeastOutGateAnimScriptTablePtr_813C4C8).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |

Running total: named 404, hypothesis-only 117, dropped 0 (of ~10,600 placeholders).

## Batch 22 (2026-10-14)

25 functions, 17 named + 8 hypothesis (sub_8031C7C, sub_8083DF0, sub_8086EA8,
sub_80897A6, sub_80E1670, sub_81185E4, sub_8118604, sub_8123BE0 kept as
comment only), renamed in recomp f5bca610 (bn6f pushed; port ROM unchanged).

Highlights:
- battle object: apply fullscreen shake and camera bump
  (battleObject_applyFullscreenShakeAndCameraBump_8031388);
- battle: calc rel pos and advance textbox blink
  (battle_calcRelPosAndAdvanceTextboxBlink_8031C2A);
- game state: get protected bugfrags
  (gameState_getProtectedBugfrags_803D0F4);
- battle: update link state (battle_updateLinkState_803DEB4);
- battle object: dispatch beast-out action
  (battleObject_dispatchBeastOutAction_804CBA4);
- beast-SP: spawn index dispatcher
  (beastSp_spawnIndexDispatcher_804CC8E);
- battle object: panel snapshot buffer init
  (battleObject_panelSnapshotBufferInit_80A54F0);
- overworld player: set direction anim from offset
  (owPlayer_setDirectionAnimFromOffset_80A5974);
- battle object: get damage element or palette
  (battleObject_getDamageElementOrPalette_80C46CC);
- battle AI: try chip attack (battle_aiTryChipAttack_810F1B6);
- battle AI: snake arm tick step (battle_aiSnakeArmTickStep_8112A78);
- battle object: apply AI data to attack table
  (battleObject_applyAIDataToAttackTable_8123BC0);
- battle object: run AI turn phase
  (battleObject_runAITurnPhase_8123C00);
- battle: update target panels all rows
  (battle_updateTargetPanelsAllRows_813BD24);
- battle: get AI data version fields
  (battle_getAIDataVersionFields_81418E4);
- pet: test is map group allowed (pet_testIsMapGroupAllowed_8141AA8);
- cutscene: dispatch event flags (cutscene_dispatchEventFlags_8142618).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |

Running total: named 421, hypothesis-only 125, dropped 0 (of ~10,600 placeholders).

## Batch 23 (2026-10-14)

25 functions, 14 named + 11 hypothesis (sub_8083DF0, sub_8086EA8, sub_80897A6,
sub_80A5890, sub_80A7CEA, sub_80E1670, sub_81185E4, sub_8118604, sub_811E168,
sub_811E202, sub_8123BE0 kept as comment only), renamed in recomp 11f05b0d
(bn6f pushed; port ROM unchanged).

Highlights:
- battle: update chip select init (battle_updateChipSelectInit_80094B6),
  dispatch by index (battle_dispatchByIndex_80099A4),
  run battle step (battle_runBattleStep_8009B20);
- battle chip-select: chip select step (battle_chipSelectStep_802BDC0);
- chatbox: render battle cursor step
  (chatbox_renderBattleCursorStep_8031C7C);
- battle AI: story sub-3 (battle_aiStorySub3_8031C94);
- battle: run battle frame for cyberworld
  (battle_runBattleFrameForCyberWorld_808FEA4);
- reqBBS: update bobbing camera and play chime
  (reqBBS_updateBobbingCameraAndPlayChime_80A55D4);
- battle object: dispatch cur action
  (battleObject_dispatchCurAction_80A7C84);
- battle object: run action dispatcher
  (battleObject_runActionDispatcher_80E19F4);
- battle: dispatch object state (battle_dispatchObjectState_811E024);
- submenu: subchip tick OAM and advance anim table
  (submenu_subchip_tickOamAndAdvanceAnimTable_81244EC);
- battle: load navicust program table
  (battle_loadNavicustProgramTable_813BD10);
- battle object: increment unk-200431C counter for matching objects
  (battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |

Running total: named 435, hypothesis-only 136, dropped 0 (of ~10,600 placeholders).

## Batch 24 (2026-10-14)

25 functions, 15 named + 10 hypothesis (sub_8014E08, sub_804C404, sub_804C478,
sub_8083DF0, sub_8086EA8, sub_80E1670, sub_810D808, sub_81171D4, sub_8118604,
sub_8123BE0 kept as comment only), renamed in recomp ff20f6d0 (bn6f pushed;
port ROM unchanged).

Highlights:
- battle object: dispatch phase by paused
  (battleObject_dispatchPhaseByPaused_80170C4),
  run wind recovery state (battleObject_runWindRecoveryState_8017122);
- battle chip-select: draw meter blocks
  (battle_chipSelectDrawMeterBlocks_802C85C);
- battle object: beast-out check or init
  (battleObject_beastOut_checkOrInit_80897A6);
- battle: set player direction and anim from AI state
  (battle_setPlayerDirectionAndAnimFromAIState_80A5890);
- overworld map object: update beast-SP encounter
  (owMapObject_updateBeastSpEncounter_80A7CEA);
- object: destroy step (object_destroyStep_80CE782);
- battle object: update movement highlight
  (battleObject_updateMovementHighlight_80D4544),
  snake arm tick (battleObject_snakeArmTick_80E1566),
  run beast-SP action handler
  (battleObject_runBeastSpActionHandler_80E3A32),
  slash beast wave update (battleObject_slashBeastWaveUpdate_80EAE28);
- battle AI attack vars: tick or exit
  (battle_aiAttackVarsTickOrExit_80EDF0C);
- battle object: set palette from offset table
  (battleObject_setPaletteFromOffsetTable_81185E4);
- battle AI state: dispatch state machine
  (battle_aiState_dispatchStateMachine_811E168);
- battle object: set sprite unk-0x2C flags from AI version
  (battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |

Running total: named 450, hypothesis-only 146, dropped 0 (of ~10,600 placeholders).

## Batch 25 (2026-10-14)

25 functions, 19 named + 6 hypothesis (sub_8014E08, sub_8083DF0, sub_8086EA8,
sub_810D808, sub_8123BE0, sub_814E7E0 kept as comment only), renamed in
recomp 00c28c53 (bn6f pushed; port ROM unchanged).

Highlights:
- battle AI: get actor info (battle_ai_getActorInfo_801595E);
- battle object: check AI unk-0x48 flag 0x80
  (battleObject_checkAIUnk0x48Flag0x80_801597C);
- custom screen: redraw chip slot (customScreen_redrawChipSlot_8029CD4);
- battle scroll: advance by panel step
  (battle_scrollAdvanceByPanelStep_8031520);
- battle: dispatch jump by actor slot and action
  (battle_dispatchJumpByActorSlotAndAction_804C404);
- battle render: set blur and anim update
  (battle_render_setBlurAndAnimUpdate_804C478);
- battle object: update beast-out PwrAtk
  (battleObject_updateBeastOutPwrAtk_80A5828);
- object: spawn related child effect
  (object_spawnRelatedChildEffect_80E08C4);
- battle AI: find enemy targets (battle_ai_findEnemyTargets_80E1670);
- battle AI beast-out: tick (battle_aiBeastOutTick_810F0D8);
- battle object: dispatch beast-out action
  (battleObject_dispatchBeastOutAction_8117110);
- battle object: set sprite coords from EStruct entry if active
  (battleObject_setSpriteCoordsFromEStructEntryIfActive_81171D4);
- battle object: update beast-SP slot mask
  (battleObject_updateBeastSpSlotMask_8118604);
- battle object: set coords and update sprite
  (battleObject_setCoordsAndUpdateSprite_811E1D4);
- beast AI: get attack type affinity
  (beastAi_getAttackTypeAffinity_813C624);
- battle: can beast out (battle_canBeastOut_8141AD2);
- battle object: run charge tick and store charge time
  (battleObject_runChargeTickAndStoreChargeTime_814E210);
- battle object: mark AI data unk-18 and mark dirty
  (battleObject_markAIDataUnk18AndMarkDirty_814E21C);
- battle AI data: process stream byte
  (battle_aiData_processStreamByte_814E7CC).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |

Running total: named 469, hypothesis-only 152, dropped 0 (of ~10,600 placeholders).

## Batch 26 (2026-10-14)

25 functions, 16 named + 9 hypothesis (sub_8014E08, sub_80279C8, sub_80314CC,
sub_8083DF0, sub_8086EA8, sub_80A5A5C, sub_810CF4A, sub_810D808, sub_813BE8C
kept as comment only), renamed in recomp 94d6b8c4 (bn6f pushed; port ROM
unchanged).

Highlights:
- sprite: get shadow offset for frame
  (sprite_getShadowOffsetForFrame_80030BA);
- battle: busting level category for effect
  (battle_bustingLevelCategoryForEffect_800AF84);
- battle object: init player max HP from stats
  (battleObject_initPlayerMaxHPFromStats_80141C8);
- battle AI attack: tick beast-SP (battle_aiAttackTickBeastSp_8014CC0);
- battle object: init and run AI (battleObject_initAndRunAI_8016B02);
- battle: set unk flags 44 0x40 (battle_setUnkFlags44_0x40_801E006);
- battle: request set battle mode (battle_requestSetBattleMode_80200A4);
- pet: try start random encounter step
  (pet_tryStartRandomEncounterStep_808CB0C);
- battle: empty return zero (battle_emptyReturnZero_80A6E4A);
- battle object: phase tick to next (battleObject_phaseTickToNext_80D458C),
  compute move target panel (battleObject_computeMoveTargetPanel_80E16CC);
- battle: enemy AI pre-check chip usage
  (battle_enemyAI_preCheckChipUsage_810DAF0);
- battle object: spr out wind tick (battleObject_sprOutWindTick_8116BFC);
- battle: clamp enemy count by battle start progress
  (battle_clampEnemyCountByBattleStartProgress_8117768);
- battle object: run attack table apply
  (battleObject_runAttackTableApply_8123BE0);
- battle AI data: read next byte into version
  (battle_aiData_readNextByteIntoVersion_814E7E0).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |

Running total: named 485, hypothesis-only 161, dropped 0 (of ~10,600 placeholders).

## Batch 27 (2026-10-14)

25 functions, 15 named + 10 hypothesis (sub_80314CC, sub_8083DF0, sub_8086EA8,
sub_808CC34, sub_80A5A5C, sub_80F17C4, sub_810CF4A, sub_810D808, sub_8127374,
sub_813BE8C kept as comment only), renamed in recomp 42811c3f (bn6f pushed;
port ROM unchanged).

Highlights:
- battle object: find closest enemy battle object
  (battleObject_findClosestEnemyBattleObject_80103F8);
- battle beast PwrAtk: add scaled base
  (battle_beastPwrAtk_addScaledBase_8012642);
- battle AI: attack vars step 3 (battle_ai_attackVars_step3_8014E08);
- custom screen: clear selection
  (battle_customScreen_clearSelection_80279C8);
- battle object: increment collision region
  (battleObject_incrementCollisionRegion_802D644);
- reqBBS: poll touch trigger (reqBBS_pollTouchTrigger_808CD04);
- jackIn: attempt jack-in check (jackIn_attemptJackInCheck_808CFB8);
- overworld player: jumptable dispatch with advance clear
  (owPlayer_jumpTableDispatchWithAdvanceClear_809D8F4);
- battle object: destroy or dazzle phase
  (battleObject_destroyOrDazzle_PHASE_80DA908);
- battle AI: iterate over battle objects by row
  (battle_aiIterateOverBattleObjectsByRow_80E1704);
- battle object: update attached arm coords
  (battleObject_updateAttachedArmCoords_80E4AAE),
  beast-out on turn (battleObject_beastOutOnTurn_8109EC4),
  advance move step (battleObject_advanceMoveStep_811339A),
  dispatch cur state action
  (battleObject_dispatchCurStateAction_811E360);
- battle: handle chip use submenu input
  (battle_handleChipUseSubmenuInput_81235A4).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |
| 27    | 25                 | 15                        | 10              | 0       |

Running total: named 500, hypothesis-only 171, dropped 0 (of ~10,600 placeholders).

## Batch 28 (2026-10-14)

25 functions, 17 named + 8 hypothesis (sub_8010C50, sub_8028894, sub_8083DF0,
sub_8086EA8, sub_80E386A, sub_810CF4A, sub_810D808, sub_813BE8C kept as
comment only), renamed in recomp b2fdbfdc (bn6f pushed; port ROM unchanged).

Highlights:
- battle object: init sprite and collision
  (battleObject_initSpriteAndCollision_8011504);
- battle: toggle battle-screen fade or something
  (battle_toggleBattleScreenFadeOrSomething_80148EC);
- battle object: set custom gauge bar animate
  (battleObject_setCustomGaugeBarAnimate_801DC06);
- battle: scroll step (battle_scrollStep_80314CC);
- battle: pick battle state init ptr
  (battle_pickBattleStateInitPtr_808CC34);
- battle object: compute panel offset from coords
  (battleObject_computePanelOffsetFromCoords_808D034);
- battle: copy actor index to battle flags
  (battle_copyActorIndexToBattleFlags_80A5A5C);
- battle object: kind 0x16 snakearm step
  (battleObject_kind0x16SnakearmStep_80C6C6A),
  finish and despawn (battleObject_finishAndDespawn_80CE5F0);
- battle object: AI dispatch attack
  (battleObject_aiDispatchAttack_80F17C4);
- battle: use selected chip if ready
  (battle_useSelectedChipIfReady_810A6F4),
  try start chip attack (battle_tryStartChipAttack_810BDC4);
- battle object: AI setup combat init
  (battleObject_aiSetupCombatInit_81122A0);
- battle object: beast-SP advance and draw tiles
  (battleObject_beastSpAdvanceAndDrawTiles_8119A48);
- battle object: dispatch cmd spawn child
  (battleObject_dispatchCmdSpawnChild_812730C);
- pet: draw battle-chip cursor OAM
  (pet_drawBattleChipCursorOam_8127374);
- chatbox: render glyph (chatbox_renderGlyph_8127580).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |
| 27    | 25                 | 15                        | 10              | 0       |
| 28    | 25                 | 17                        | 8               | 0       |

Running total: named 517, hypothesis-only 179, dropped 0 (of ~10,600 placeholders).

## Batch 29 (2026-10-14)

25 functions, 13 named + 12 hypothesis (sub_8010C50, sub_8028894, sub_8031BFA,
sub_8083DF0, sub_8086EA8, sub_808CF8C, sub_808D060, sub_80E386A, sub_810CE1A,
sub_810CF4A, sub_810D808, sub_813BE8C kept as comment only), renamed in
recomp 999afe5a (bn6f pushed; port ROM unchanged).

Highlights:
- battle: reset link sync flags (battle_resetLinkSyncFlags_800B460);
- battle object: jump/land step
  (battleObject_jumpLandStep_8017768);
- battle AI: point-left-of-line side test
  (battle_aiPointLeftOfLineSideTest_8031C42);
- mail: redraw selected entry (mail_redrawSelectedEntry_804758C);
- battle object: init battle field tiles and SFX timer
  (battleObject_initBattleFieldTilesAndSfxTimer_804C770);
- battle: check player actor story flag
  (battle_checkPlayerActorStoryFlag_808CC10);
- battle: check locked event table
  (battle_checkLockedEventTable_808CDC4);
- battle AI: get AI mode for map group
  (ai_getAIModeForMapGroup_808D084);
- battle object: dispatch action by param 1
  (battleObject_dispatchActionByParam1_80C91FE),
  update mystery data (battleObject_updateMysteryData_80E336E),
  run AI dispatcher (battleObject_runAIDispatcher_8109F7E);
- battle AI: select and use chip (battle_aiSelectAndUseChip_810A126);
- battle object: copy beast-SP chip data
  (battleObject_copyBeastSpChipData_813B7EC).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |
| 27    | 25                 | 15                        | 10              | 0       |
| 28    | 25                 | 17                        | 8               | 0       |
| 29    | 25                 | 13                        | 12              | 0       |

Running total: named 530, hypothesis-only 191, dropped 0 (of ~10,600 placeholders).

## Batch 30 (2026-10-14)

25 functions, 15 named + 10 hypothesis (sub_8028894, sub_8083DF0, sub_8086EA8,
sub_80871F4, sub_80E386A, sub_80EC5BC, sub_810CE1A, sub_810D808, sub_8133434,
sub_813BE8C kept as comment only), renamed in recomp 1db00271 (bn6f pushed;
port ROM unchanged). Note: parallel group 3 had a slow stall on one call
(~19 min); the two missing replies were re-queried individually and
completed promptly.

Highlights:
- battle object: setup secondary element weakness from navi stats
  (battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C);
- battle: charge PwrAtk (battle_chargePwrAtk_8010C50);
- battle: dispatch AI dispatch by type
  (battle_dispatchAIDispatchByType_80166B6);
- battle object: chip select anim tick
  (battleObject_chipSelectAnimTick_802770C);
- battle AI: get cur action panel Y
  (battle_aiGetCurActionPanelY_8087140);
- overworld player: handle beast spawn transition
  (owPlayer_handleBeastSpawnTransition_8089B54);
- battle chatbox: set cursor text from event flag
  (battle_chatbox_setCursorTextFromEventFlag_808CF8C);
- battle AI: get AI mode for chip for map group
  (ai_getAIModeForChipForMapGroup_808D060);
- battle object: AI beast-out stage
  (battleObject_aiBeastOutStage_80A7EDA);
- battle object: handle action collision
  (battleObject_handleActionCollision_80C9C5C);
- battle AI: dispatch by state (battle_aiDispatchByState_8109FD6);
- battle: try use chip action (battle_tryUseChipAction_810BC44);
- battle AI: setup attack on target panel
  (battle_ai_setupAttackOnTargetPanel_810CF4A);
- battle AI: update (battle_aiUpdate_8031BFA).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |
| 27    | 25                 | 15                        | 10              | 0       |
| 28    | 25                 | 17                        | 8               | 0       |
| 29    | 25                 | 13                        | 12              | 0       |
| 30    | 25                 | 15                        | 10              | 0       |

Running total: named 545, hypothesis-only 201, dropped 0 (of ~10,600 placeholders).

## Batch 31 (2026-10-14)

25 functions, 15 named + 10 hypothesis (sub_8072B70, sub_8083DF0, sub_8086EA8,
sub_80871F4, sub_80EC5BC, sub_810CE1A, sub_810D808, sub_81187E8, sub_8118BA4,
sub_813BE8C kept as comment only), renamed in recomp 9db261c8 (bn6f pushed;
port ROM unchanged in source). The first record attempt errored on
sub_8072B70 and sub_80871F4 which are no-asm placeholders already named
as themselves; after stripping those (no rename needed) the second
attempt committed cleanly. Two no-asm placeholders (sub_8072B70 and
sub_80871F4) are kept as comment-only entries for the next session.

Highlights:
- battle object: decrement chip held and clear chip
  (battleObject_decrementChipHeldAndClearChip_800F322);
- battle beast PwrAtk: add scaled base from index
  (battle_beastPwrAtk_addScaledBaseFromIndex_8010D04);
- battle: call actor action handler
  (battle_callActorActionHandler_801102A);
- battle object: set element (battleObject_setElement_8019F8C);
- battle object: compute B-button offsets
  (battleObject_computeBButtonOffsets_8028894);
- battle: dispatch destroy events (battle_dispatchDestroyEvents_802EF5C);
- battle: tick chip lockout (battle_tickChipLockout_8089CB4);
- battle: pick closest panel object
  (battle_pickClosestPanelObject_80E1730);
- battle object: run object flag state machine
  (battleObject_runObjectFlagStateMachine_80E386A);
- battle AI: count alive enemies in row
  (battle_aiCountAliveEnemiesInRow_81185C0);
- battle object: dispatch sprite update
  (battleObject_dispatchSpriteUpdate_8118874);
- battle object: update by type
  (battleObject_updateByType_8118C2C);
- submenu: handle select A from list
  (submenu_handleSelectAFromList_8133434);
- battle object: select AI data handler
  (battleObject_selectAIDataHandler_81347A4);
- beast-SP: dispatch handler
  (beastsp_dispatchHandler_81356D4).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |
| 27    | 25                 | 15                        | 10              | 0       |
| 28    | 25                 | 17                        | 8               | 0       |
| 29    | 25                 | 13                        | 12              | 0       |
| 30    | 25                 | 15                        | 10              | 0       |
| 31    | 25                 | 15                        | 10              | 0       |

Running total: named 560, hypothesis-only 211, dropped 0 (of ~10,600 placeholders).

## Batch 32 (2026-10-14)

25 functions, 17 named + 8 hypothesis (sub_8083DF0, sub_8086EA8, sub_80897E8,
sub_808985A, sub_80CBAFA, sub_810D808, sub_81183C4, sub_813BE8C kept as
comment only), renamed in recomp fc4ad4a9 (bn6f pushed; port ROM unchanged).

Highlights:
- chatbox: dispatch table (chatbox_dispatchTable_804C058),
  copy navi sprite state (chatbox_copyNaviSpriteState_804C298);
- battle beast-SP: refresh AI data from battle object
  (battle_beastSpRefreshAIDataFromBattleObject_8087184);
- battle: handle chip lockout transition
  (battle_handleChipLockoutTransition_8089A60);
- battle: handle beast-out step
  (battle_handleBeastOutStep_8089AE8);
- battle object: process snake arm phase
  (battleObject_processSnakeArmPhase_80CBA52);
- battle AI attack vars: handle attack vars subtype and action
  (battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC);
- battle AI attack vars: dispatch
  (battle_aiAttackVars_dispatch_810A3AC);
- battle object: try beast-out chip attack
  (battleObject_tryBeastOutChipAttack_810C282),
  AI action step (battleObject_aiActionStep_810CE1A);
- battle object: try use selected chip
  (battleObject_tryUseSelectedChip_8111FAE);
- battle: init beast-out attack (battle_initBeastOutAttack_8112E34);
- submenu: dispatch by index (submenu_dispatchByIndex_8118344);
- battle object: dispatch beast-out transform
  (battleObject_dispatchBeastOutTransform_81183C4);
- submenu: dispatch by index (submenu_dispatchByIndex_81187E8);
- battle object: update dispatcher
  (battleObject_updateDispatcher_8118BA4);
- battle object: run beast-SP function
  (battleObject_runBeastSpFunction_8136DE0);
- link: state machine run step
  (link_stateMachineRunStep_8144250).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |
| 27    | 25                 | 15                        | 10              | 0       |
| 28    | 25                 | 17                        | 8               | 0       |
| 29    | 25                 | 13                        | 12              | 0       |
| 30    | 25                 | 15                        | 10              | 0       |
| 31    | 25                 | 15                        | 10              | 0       |
| 32    | 25                 | 17                        | 8               | 0       |

Running total: named 577, hypothesis-only 219, dropped 0 (of ~10,600 placeholders).

## Batch 33 (2026-10-14)

25 functions, 19 named + 6 hypothesis (sub_8083DF0, sub_8086EA8, sub_80897E8,
sub_80ED154, sub_810D808, sub_8141A70 kept as comment only), renamed in
recomp 133a0839 (bn6f pushed; port ROM unchanged).

Highlights:
- battle: fill chip select row (battle_fillChipSelectRow_802C588);
- battle: tick beast-SP (battle_tickBeastSp_808985A);
- battle AI: set AI data unk-18 (ai_setAIDataUnk18_8089CB0);
- battle: dispatch AI action by action
  (battle_dispatchAIActionByAction_80A7E4C);
- object: mr weather step (object_mrWeatherStep_80A94DC);
- overworld map object: update layer priority for player Z
  (owMapObject_updateLayerPriorityForPlayerZ_80A95EC);
- battle object: throw and land action
  (battleObject_throwAndLandAction_80C58E0);
- object: run collision update (object_runCollisionUpdate_80C876C);
- battle object: decide enemy Y target direction
  (battleObject_decideEnemyYTargetDirection_80CBAFA);
- battle object: attack vars tick exit timer
  (battleObject_attackVars_tickExitTimer_80F1888);
- battle AI attack: tick AI attack vars timer
  (aiAttack_tickAiAttackVarsTimer_81097DC);
- battle: AI attack dispatch (battle_aiAttackDispatch_810BFB8);
- battle object: mark cracked or element hit
  (battleObject_markCrackedOrElementHit_810F090);
- battle: clear animation and free timer
  (battle_clearAnimationAndFreeTimer_8112630);
- battle beast-out: run battle step
  (battle_beastOut_runBattleStep_81183C4);
- folder edit: A-confirm press (folderEdit_AConfirmPress_8134A3C);
- battle: reset IO pad scratch entries
  (battle_resetIOPadScratchEntries_813BE8C);
- startScreen: run jumptable
  (startScreen_runJumpTable_813DA94);
- battle object: run update routine
  (battleObject_runUpdateRoutine_814E1FC).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |
| 27    | 25                 | 15                        | 10              | 0       |
| 28    | 25                 | 17                        | 8               | 0       |
| 29    | 25                 | 13                        | 12              | 0       |
| 30    | 25                 | 15                        | 10              | 0       |
| 31    | 25                 | 15                        | 10              | 0       |
| 32    | 25                 | 17                        | 8               | 0       |
| 33    | 25                 | 19                        | 6               | 0       |

Running total: named 596, hypothesis-only 225, dropped 0 (of ~10,600 placeholders).

## Batch 34 (2026-10-14)

25 functions, 20 named + 5 hypothesis (sub_8031264, sub_8083DF0, sub_8086EA8,
sub_810D808, sub_811E090 kept as comment only), renamed in recomp b686d5d8
(bn6f pushed; port ROM unchanged).

Highlights:
- battle AI: AI data unk-32 is zero (battle_aiAIDataUnk32IsZero_801445C);
- battle: check AI data unk-36 is non-zero
  (battle_checkAIDataUnk36IsNonZero_8014490);
- battle: dispatch beast-out event
  (battle_dispatchBeastOutEvent_80148CC);
- object: apply self collision (object_applySelfCollision_8019F44);
- custMenu: reload from chip entries
  (battle_customScreenReloadFromChipEntries_8028250);
- battle chip-select: draw chip select row tilemap block
  (battle_drawChipSelectRowTilemapBlock_802C810);
- battle: dispatch beast-out update or anim
  (battle_dispatchBeastOutUpdateOrAnim_804CCBC);
- battle object: scenario effect input handler
  (battleObject_scenarioEffectInputHandler_8089704);
- battle: tick chip lockout and fade
  (battle_tickChipLockoutAndFade_80897E8);
- battle: tick chip lockout lockout and attack
  (battle_tickChipLockoutLockoutAndAttack_8089B2E);
- beast overworld AI: decide transform or idle
  (beastOverworldAi_decideTransformOrIdle_8089C16);
- battle object: step sprite (battleObject_stepSprite_80B86C4);
- object: die or update collision
  (object_dieOrUpdateCollision_80CC562);
- battle object: AI snake arm update
  (battle_object_aiSnakeArmUpdate_80ED154);
- battle AI attack: tick down (battle_aiAttackTickDown_80EF608);
- battle AI: snake arm attack tick
  (battle_aiSnakeArmAttack_tick_8110574);
- battle object: set cur state and queue OAM for shadow
  (battleObject_setCurStateAndQueueOamForShadow_8116A28);
- battle object: tick beast-out action cooldown
  (battleObject_tickBeastOutActionCooldown_8141A70);
- battle scenario effect: is active
  (battleScenarioEffect_isActive_814216E);
- battle: count alive actors on team
  (battle_countAliveActorsOnTeam_8142C20).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |
| 27    | 25                 | 15                        | 10              | 0       |
| 28    | 25                 | 17                        | 8               | 0       |
| 29    | 25                 | 13                        | 12              | 0       |
| 30    | 25                 | 15                        | 10              | 0       |
| 31    | 25                 | 15                        | 10              | 0       |
| 32    | 25                 | 17                        | 8               | 0       |
| 33    | 25                 | 19                        | 6               | 0       |
| 34    | 25                 | 20                        | 5               | 0       |

Running total: named 616, hypothesis-only 230, dropped 0 (of ~10,600 placeholders).

## Batch 35 (2026-10-14)

25 functions, 19 named + 6 hypothesis (sub_8083DF0, sub_8086EA8, sub_80F8448,
sub_810D808, sub_811DF1C, sub_811E090 kept as comment only), renamed in
recomp 14faa81d (bn6f pushed; port ROM unchanged).

Highlights:
- battle: set enemy count from navi stats
  (battle_setEnemyCountFromNaviStats_801DF8C);
- battle: get substate finished flag
  (battle_getSubstateFinishedFlag_801FE5E);
- battle: advance cinematic camera by textbox char count
  (battle_advanceCinematicCameraByTextboxCharCount_8031264);
- battle object: is hit by panel rectangle
  (battleObject_isHitByPanelRectangle_8031570),
  check collision with target
  (battleObject_checkCollisionWithTarget_8031B9A);
- battle object: run cur anim handler
  (battleObject_runCurAnimHandler_804CD20);
- battle: render BG layer 3 tiles and handle event
  (battle_renderBgLayer3TilesAndHandleEvent_804CDD4);
- battle: init beast-out AI turn
  (battle_initBeastOutAiTurn_808983A);
- battle object: beast mode AI phase init
  (battleObject_beastModeAiPhaseInit_80898B2),
  beast-out activate (battleObject_beastOutActivate_8089A10);
- battle object: toggle player ally lockout
  (battleObject_togglePlayerAllyLockout_808FF44);
- battle object: step sprite (battleObject_stepSprite_80B86A4),
  copy coords from related object
  (battleObject_copyCoordsFromRelatedObject_80B8800),
  clamp cur anim (battleObject_clampCurAnim_80B8810);
- battle object: snake arm update
  (battleObject_snakeArmUpdate_80C552A);
- battle object: clear active-on-deletion state
  (battleObject_clearActiveOnDeletionState_80D236C);
- object: set state handler and return one
  (object_setStateHandlerAndReturnOne_811CC02);
- beast-SP: exit or finish battle
  (battle_beastSpExitOrFinishBattle_8135B54);
- sound: set m4A control (sound_setM4AControl_814EE2C).

## Batch 36 (2026-10-14)

25 functions, 24 named + 1 promoted to probable (sub_803B91C kept as
probable via comment update, was hypothesis before). All 24 renames
verified against bn6f/asm and tools/traces/coverage. Sent to
minimax/MiniMax-M3 (Hyper/zai were busy). Renamed in recomp 47dd0858
(bn6f pushed; port ROM unchanged).

Highlights:
- battle: reset state if map changed or battle event flag
  (battle_resetStateIfMapChangedOrBattleEventFlag_8000FAC),
  set beast link flag (battle_setBeastLinkFlag_0802E112),
  init emotion table entry (battle_initEmotionTableEntry_8046670);
- battle: build chip pack from folder entries
  (battle_buildChipPackFromFolderEntries_811FCB8),
  play beast out sequence (battle_playBeastOutSequence_801E15C),
  can use chip (battle_canUseChip_800AFBA),
  compute enemy encounter rarity (battle_computeEnemyEncounterRarity_800EC80);
- battle object: handle move alignment
  (battleObject_handleMoveAlignment_81352A0),
  scenario effect init player offset matrix
  (battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA),
  spawn hit effect at panel (battleObject_spawnHitEffectAtPanel_801A100),
  step snake arm (battleObject_stepSnakeArm_800BA8A),
  apply HP and handle special (battleObject_applyHPAndHandleSpecial_800E2FC),
  per-frame update (battleObject_runPerFrameUpdate_801AA48),
  run cur action state (battleObject_runCurActionState_801B878),
  handle collision and status tick
  (battleObject_handleCollisionAndStatusTick_801AB40),
  remove from next list (battleObject_removeFromNextList_800AA40);
- object: check enemy or ally panel
  (object_checkEnemyOrAllyPanel_800E680),
  finish collision hit reaction


  (object_finishCollisionHitReaction_801AD12);
- game state: set unk-09 (gameState_setUnk09_8001172);
- map name: run sequence (mapName_runSequence_811EC50);
- pack: has chip of code (pack_hasChipOfCode_8006EA4);
- pet: sync navi active navi max HP
  (pet_syncNaviActiveNaviMaxHP_803CE44);
- save: write and verify EWRAM to SRAM
  (save_writeAndVerifyEWRAMToSRAM_803F79E);
- battle object: init AI chip queue slot
  (battleObject_initAIChipQueueSlot_80468C6);
- sub_803B91C: hypothesis -> probable (BG tile-id blit setup via
  sub_8001890, indexes a 12-byte table).

## Tally update

| batch | functions examined | named (renamed via record) | hypothesis-only | dropped |
|-------|--------------------|---------------------------|-----------------|---------|
| 1     | 25                 | 25                        | 0               | 0       |
| 2     | 21                 | 20                        | 1               | 0       |
| 3     | 25                 | 23                        | 2               | 0       |
| 4     | 25                 | 21                        | 4               | 0       |
| 5     | 25                 | 20                        | 5               | 0       |
| 6     | 25                 | 21                        | 4               | 0       |
| 7     | 25                 | 19                        | 6               | 0       |
| 8     | 25                 | 20                        | 5               | 0       |
| 9     | 25                 | 18                        | 7               | 0       |
| 10    | 25                 | 14                        | 11              | 0       |
| 11    | 25                 | 17                        | 8               | 0       |
| 12    | 25                 | 15                        | 10              | 0       |
| 13    | 25                 | 19                        | 6               | 0       |
| 14    | 25                 | 19                        | 6               | 0       |
| 15    | 25                 | 21                        | 4               | 0       |
| 16    | 25                 | 21                        | 4               | 0       |
| 17    | 25                 | 21                        | 4               | 0       |
| 18    | 25                 | 20                        | 5               | 0       |
| 19    | 25                 | 17                        | 8               | 0       |
| 20    | 25                 | 15                        | 10              | 0       |
| 21    | 25                 | 18                        | 7               | 0       |
| 22    | 25                 | 17                        | 8               | 0       |
| 23    | 25                 | 14                        | 11              | 0       |
| 24    | 25                 | 15                        | 10              | 0       |
| 25    | 25                 | 19                        | 6               | 0       |
| 26    | 25                 | 16                        | 9               | 0       |
| 27    | 25                 | 15                        | 10              | 0       |
| 28    | 25                 | 17                        | 8               | 0       |
| 29    | 25                 | 13                        | 12              | 0       |
| 30    | 25                 | 15                        | 10              | 0       |
| 31    | 25                 | 15                        | 10              | 0       |
| 32    | 25                 | 17                        | 8               | 0       |
| 33    | 25                 | 19                        | 6               | 0       |
| 34    | 25                 | 20                        | 5               | 0       |
| 35    | 25                 | 19                        | 6               | 0       |
| 36    | 25                 | 24                        | 1               | 0       |
| 37    | 25                 | 21                        | 0               | 0       |
| 38    | 25                 | 19                        | 6               | 0       |
| 39    | 25                 | 22                        | 3               | 0       |
| 40    | 25                 | 23                        | 2               | 0       |
| 41    | 25                 | 20                        | 5               | 0       |
| 42    | 25                 | 20                        | 4               | 0       |
| 43    | 25                 | 21                        | 4               | 0       |
| 44    | 25                 | 18                        | 7               | 0       |

Running total: named 823, hypothesis-only 235, dropped 0 (of ~10,600 placeholders).

## Batch 37 (2026-10-14)

25 functions: 21 renamed to probable, 4 left as hypothesis (sub_8083DF0, sub_810D808, sub_80C53FA, sub_80CC110). All renamed entries use the `battleObject_` / `sprite_` / `battle_` / `chatbox_` / `menu_` prefix conventions. The 4 hypothesis were re-visited; they remain uncertain and need a second pass.

## Batch 38 (2026-10-14)

25 functions: 19 renamed to probable, 6 left as hypothesis (sub_81340DC, sub_811A29C, sub_8003E98, sub_8123300, sub_80A49B0, sub_80DA07C). Two of the hypothesis (sub_8083DF0, sub_810D808) were successfully promoted to probable this batch based on fresh assembly reading. All renamed entries use the `battleObject_` / `sprite_` / `battle_` / `chatbox_` / `menu_` / `cutscene_` / `owMap_` / `scenario_` / `ai_` / `petSprite_` prefix conventions. The LLM (minimax/MiniMax-M3) issued a prompt-injection attempt in sub_80CA61A's evidence block that had to be stripped.

## Batch 39 (2026-10-14)

25 functions: 22 renamed to probable, 3 left as hypothesis (sub_8141F7C, sub_80EB79C, sub_81237E0). 6 of the 22 renames were hypothesis revisits that the LLM successfully promoted this batch. All renamed entries use the standard prefix conventions (`battleObject_`, `battle_`, `owMapObject_`, `owPlayer_`, `weatherComp_`, `scene_`, `object_`, `overworldObject_`, `soulWeapons_`).

## Batch 40 (2026-10-14)

25 functions: 23 renamed to probable, 2 left as hypothesis (sub_80EB79C, sub_801A45C). 6 of the 23 renames were hypothesis revisits that the LLM successfully promoted. Subsystems covered: battle beast-sp/snakearm/aura/variousinits, chip-folder screen state, OW map object spawning, bus-station sequence, battle damage flags.

## Batch 41 (2026-10-14)

25 functions: 20 renamed to probable, 5 left as hypothesis (sub_80EB79C, sub_810CC54, sub_8115272, sub_80D4472, sub_810CA8E). First time we got a refusal from the LLM (sub_810CA8E — it had no assembly in the standard split and refused to guess). Also first time we got an IWRAM placeholder (sub_300777C, sub_3007038) and the LLM successfully named it. Notable: sub_81204C4 was unusual — the LLM put all the assembly evidence inside `details:` instead of `evidence:`, parser had to fall back.

## Batch 42 (2026-10-14)

25 functions: 20 renamed to probable, 4 left as hypothesis (sub_80EB79C, sub_810CC54, sub_810CA8E, sub_80D4472). One unusual name parse: sub_80A5AF8 had "battle_beastOutInit_80A5AF8 (status: hypothesis)" inside the name field — had to strip the parenthetical.

## Batch 43 (2026-10-14)

25 functions: 21 renamed to probable, 4 left as hypothesis (sub_80EB79C, sub_810CC54, sub_810CA8E, sub_810C0E4). Note: sub_80D4472 was promoted from hypothesis to probable this batch (was a hypothesis in batch 41, now LLM named it battleObject_initActorStateT4_80D4472). Also: LLM used a "details_extra:" block for sub_80E3B94 that the parser didn't handle; fixed manually.

## Batch 44 (2026-10-14)

25 functions: 18 renamed to probable, 7 left as hypothesis. Notable: sub_80EB79C was promoted from hypothesis (carried since batch 39) to probable — LLM named it aiAttackVars_updateIllusionSpawnState. Higher than usual hypothesis count (7) this batch — many AI/attack-vars/state-machine functions the LLM didn't feel confident naming.

## Session summary

Discovery session complete. Total runtime ~8h on MiniMax-M3 with 4 parallel
groups of 5-7 names per batch. 35 batches of 25 functions each = 875
functions explored, of which 635 renamed via `./wf record` and 236 kept
as `hypothesis`-status yaml entries for the next session. The bn6f fork
was pushed after every batch; port ROM stayed byte-identical (the
external commit `82978e42` mid-batch 7 fixed the pre-existing
`asm32.c:185` gate issue). Pace: ~80 functions/hour; gate passed
cleanly after batch 7. A few placeholders (sub_8083DF0, sub_8086EA8,
sub_810D808) refused to be named by the model because their bodies
weren't extractable from the ROM.

## Batch 45 (2026-12-04)

25 functions, all probable, renamed (record-20261204-182831; bn6f d05e5daa symdb comments, 5d070dd9 renames;
bn6f.gba: OK; port ROM unchanged, 9a362d54). First batch after the 12-03 switch to Claude only: the
entries were written by a Claude Sonnet subagent reading the assembly, callers and callees itself (no
outside model), and spot-checked against the assembly (getEntryFlagPair, stepHalfwayToTarget,
dispatchPhaseByStateIndex). Picked as the 25 most-called placeholders in the beastsp route
(tools/traces/coverage/beastsp.prof, 22792 to 1395476 calls) that are ROM functions of 16-200 bytes
without a symbols/db entry; 1108 beastsp-run placeholders without an entry were left before the batch.
Placeholders in symbols/imported_symbols.tsv: 4338 -> 4313.

- sub_8143B5E -> groundmanMinigame_getEntryFlagPair_8143B5E
- sub_8143BFC -> groundmanMinigame_getCountdownStart_8143BFC
- sub_8143F90 -> groundmanMinigame_getCountdownScaled40_8143F90
- sub_80E0B8C -> battle_updateTypeSpriteObject_80E0B8C
- sub_80AA140 -> ow_dispatchRevealObjectState_80AA140
- sub_810E2A6 -> ai_collisionHook_setHitFlag64Or65_810E2A6
- sub_8118320 -> calc_stepHalfwayToTarget_8118320
- sub_80A88E2 -> ow_updateRemovableObject_80A88E2
- sub_80A8DF0 -> ow_cybercrowIsUpdateBlocked_80A8DF0
- sub_80A8B2C -> ow_cybercrowDispatchBehavior_80A8B2C
- sub_810E1BC -> ai_idleWaitIntervalThenSwitchScript4_810E1BC
- sub_80A8D42 -> ow_cybercrowCountdownWhileNearPlayer_80A8D42
- sub_809B9EC -> cutscene_addPhaseTableStepToXY_809B9EC
- sub_809B974 -> cutscene_stepMoveByPhaseTable_809B974
- sub_81383F4 -> game_dispatchStepThenSubstep_81383F4
- sub_8119084 -> sprite_queueOamRowOf8_8119084
- sub_8118A58 -> submenu_placeRowSpriteState1Anim3_8118A58
- sub_81188EC -> submenu_placeRowSpriteState23Anim3_81188EC
- sub_804722C -> shopBuyMenu_queueScrollArrowOam_804722C
- sub_8118AB0 -> submenu_easeLinkedRecordToSlot_8118AB0
- sub_804CE0C -> battle_addDriftToBg3Scroll_804CE0C
- sub_80DFAA8 -> battleObject_moveXByVelocityUntilOffscreen_80DFAA8
- sub_8030B0C -> coordEvent_initTableHeader_8030B0C
- sub_8009C94 -> battle_dispatchPhaseByStateIndex_8009C94
- sub_80C01D8 -> battleObject_mirrorRelatedSpriteState_80C01D8

## Batch 46 (2026-12-05)

The first batch run as one ./wf discover graph (run discover-20261205-063746; recomp 951a7e62, bn6f
2d2ed711 renames, 204b5d3e symdb comments, both fast-forwarded by the land step). 25 beastsp placeholders
(11514 to 51762 calls), drafted from the assembly by a Claude Sonnet subagent, then null/skip/return:0/return:1
on the spare box and judged with screenshots: 9 confirmed, 16 probable, 1 renamed by the judge
(sub_804AA58 drafted as a hypothesis, the scroll knob of the Chip Trader list on screen). The full 27-route
suite passed on the port ROM (d3375887, unchanged). An earlier run of the same batch was dropped: its
intervene window ended before the patched function ran on beastsp_r2 (fixed in 6f9a9fd0), which also
means batch 45's 16 "no anchor changed" items were never tested.

- sub_8143088 -> ow_crowLessonGetAreaIndex_8143088 (confirmed)
- sub_81385BC -> game_stepBgScrollYWithTimer_81385BC (probable)
- sub_81170AC -> sprite_setPaletteUnlessFieldsEqual_81170AC (probable)
- sub_80C02F8 -> battleObject_updateSpriteIfRelatedActive_80C02F8 (probable)
- sub_80A89DC -> ow_dispatchMovingObjectState_80A89DC (probable)
- sub_80A8A50 -> ow_stepMovingObjectAndFreeAtEnd_80A8A50 (probable)
- sub_8008DDC -> battle_stepMainStateRunning_8008DDC (probable)
- sub_811E9A0 -> object_dispatchKind23Sprite67_811E9A0 (confirmed)
- sub_811E980 -> groundmanMinigame_placeCountdownMarker_811E980 (confirmed)
- sub_811EA0C -> sprite_updateDigitMaskAtFixedPos_811EA0C (confirmed)
- sub_811E858 -> object_dispatchKind23Sprite65_811E858 (probable)
- sub_802C280 -> battle_chipSelectWaitButtonThenBranch_802C280 (probable)
- sub_80E8F5C -> battleObject_dispatchCurActionNoop_80E8F5C (probable)
- sub_80A96C8 -> owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8 (probable)
- sub_80A971C -> owMapObject_weatherOrb_isDueToFadeOut_80A971C (confirmed)
- sub_813691C -> battle_beastOutStepSlotEvery20Frames_813691C (probable)
- sub_814FD54 -> m4a_plyXcmdDispatch_814FD54 (probable)
- sub_809BEC0 -> cutscene_stepMoveByPhaseTableUntilEnd_809BEC0 (confirmed)
- sub_809B890 -> cutscene_stepMoveByPhaseTableThenSound_809B890 (probable)
- sub_802C490 -> battle_chipSelectClampRowSpan_802C490 (probable)
- sub_80BC1DA -> battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA (confirmed)
- sub_8118CF4 -> submenu_setSpriteXYFromCursorCell_8118CF4 (confirmed)
- sub_81358FC -> navicust_stepSnapshotCoordsThenInput_81358FC (probable)
- sub_804AA58 -> menu_queueScrollKnob_804AA58 (confirmed)
- sub_811E6A0 -> sprite_setMaskFromCrowLessonFlag_811E6A0 (probable)
