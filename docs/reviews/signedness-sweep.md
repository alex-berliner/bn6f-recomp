# Signedness and width sweep: readable C vs asm comparisons, loads, stores and shifts

Tool: `tools/check_signedness.py` (static, on `tools/asmparse.py`; about 25 s). Per readable function (the
`Next` adapter and the static helpers before it, as `check_live_regs.region` cuts the file) it pairs C
operations with asm instructions of the same kind in the function's asm (plus non-readable callees the C
reimplemented inline, depth 2):

- **loads** `LD8/LD16/LD32/LDS8/LDS16(base + K)` vs `ldrb/ldrsb/ldrh/ldrsh/ldr [rb, #K]` (or `[rb, rm]` with
  rm = #K just before), paired by K (all constant terms of the C address summed). `ldrb; lsl #24; asr #24` is a
  signed load; a `(s8)`/`(s16)` cast right before the C load or an s8/s16 declaration it initialises makes the
  C load signed. Flags: LOAD-SIGN (one side only signed), LOAD-WIDTH (no asm load of that width at K).
- **stores** `ST8/ST16/ST32(base + K, v)` vs `strb/strh/str [rb, #K]`. Flag: STORE-WIDTH.
- **comparisons** `x < K` / `<=` / `>` / `>=` vs `cmp rN, #K` (or rM = #K just before) and the branch that
  consumes it (bge/blt/bgt/ble/bmi/bpl signed, bhi/bls/bcs/bcc unsigned), paired by K, K-1 or K+1; a signed
  branch after another flag-setting instruction is a signed test against 0. Flag: CMP-SIGN when every asm
  candidate has the other signedness. The C operand is signed for an s8/s16/s32/int cast, an LDS load, a
  local or helper declared signed; it is `narrow` (cannot be negative) for u8/u16/bool, LD8/LD16, a mask of
  at most 0xFFFF, or a u32 local that only ever holds constants, narrow loads or masks and is only
  incremented. CMP-SIGN(nonneg) = the C operand is narrow, or the asm value was last written by
  ldrb/ldrh/`mov #imm`/`lsr`/a small mask: a signed and an unsigned comparison give the same answer.
- **shifts** `x >> K` vs `asr/lsr #K` (the `lsl #k; asr/lsr #k` extension idioms left out). Flag: SHIFT-SIGN
  when the C has more signed (unsigned) shifts by K than the asm has asr (lsr) and fewer of the other kind.

Self-check (a scratch copy of cport/src/game, `--game DIR`): turning `LDS16(object + OBJ_POS_X)` into `LD16` in
projectObjectToScreen_800362C (asm00_1.c:700) gives `LOAD-SIGN ... unsigned 16-bit off=0x2 asm ldrsh`, and
turning `(s32)R1 >> 1` into `(u32)R1 >> 1` in camera_initAndActivate_803123E gives two SHIFT-SIGN lines
(asm `lsr #1; asr #1`, C two unsigned). Nothing else changes.

## Numbers

| kind | paired (checked) | unchecked (no asm candidate) | flags |
|---|---|---|---|
| loads | 6585 | 714 | 6 LOAD-WIDTH, 0 LOAD-SIGN |
| stores | 5330 | 427 | 22 STORE-WIDTH |
| comparisons with a constant | 790 | 154 | 39 CMP-SIGN + 185 CMP-SIGN(nonneg) |
| shifts | 331 | 121 | 10 SHIFT-SIGN |

Total 262 flag lines, all reviewed: **no BUG**, 2 LATENT (both fixed for faithfulness), the rest OK.

## LATENT (fixed in the second commit; no behaviour change)

| function | C | asm | what | why latent |
|---|---|---|---|---|
| battle_objectCountdownPhaseOrReset_8016E3C | asm00_2_8012BA2.c:4157 | asm00_2.s:18975 (str at :18984) | `ST32(R5 + oBattleObject_CurPhaseAndPhaseInitialized (0xA), PendingStateAction)`; the asm stores the word at `oBattleObject_CurStateActionPhaseAndPhaseInitialized` (0x8: state, action, phase, phase-initialised) | The address is misaligned and both targets store words aligned down (ST32 masks `& ~3` in the flat build, ARM7 forces the alignment on GBA), so the store lands at 0x8 anyway. Fixed: the 0x8 field name. |
| subsystem_launchMail | asm00_1_8005C04.c:338 | asm00_1.s:6332 | `ST8(gameState + oGameState_FacingDirectionAfterWarp, ...)`; the asm does `ldrb r0; str r0, [r5,#0x30]` (a u32 field, GameState.inc: `u32 FacingDirectionAfterWarp`) | The upper three bytes stay as they were instead of becoming 0; every writer (asm00_0.s:2060, asm00_1.s:4387/5999/6134, asm03_1_1.s:14400) stores a byte-sized facing value as a word, so they are already 0. ow_player.s:2114 reads the word. Fixed: ST32. |

## Reviewed OK

**CMP-SIGN, C unsigned vs asm signed branch (39), each value cannot be negative on that path:**
counts returned by countEventFlagChips_81207F8 (GetTitleScreenIconCount, asm00_0.c:1156-1168); a byte or
halfword load plus a small constant (ai_beastStrikeStep_80EC5EC asm31_80EBE00.c:510, battle_animOscillatePos_80A93E8
asm29.c:4432/4440, battle_tickWhiteFlashBlink_80D45AE asm31_80C6CE4.c:10115, beastsp_updateMotion asm29.c:5526,
main_updateJoypad_80003E4 main.c:44, sprite_queueOamByFrameIndex_8033B80 asm03_1_0.c:453, sub_8030DA2
asm03_0_802F2C8.c:1222, battle_aiAddCounterFromCollision_8013B20 asm00_2_8012BA2.c:916 = byte + byte);
halfword or byte loads (battle_calcPredecessorSlotBonus_810F040 asm32.c:409, battle_objectIntroEntryAndActedSetup_8016460
asm00_2_8012BA2.c:3258, selectChipTableEntryIntoActiveSlot9_80280A2 asm03_0.c:2483, sub_803BC7C asm03_1_1.c:904,
sub_801E4B0 asm00_2_801B9E6.c:3544, battle_smashApplyState libs.c:2818 (count = ldrb)); logical right shifts
(battle_CheckSpawnLimit_8135500 asm36.c:3877-3879: `ldr; lsr #16`, updateCustomScreen_WhenUnselectingChip_8028EC8
asm03_0.c:3715: `lsr r1, r0, #9`); navi stat bytes (battle_updateNaviAIJoypad_8012DFC asm00_2_8012BA2.c:156);
actor_type already range-checked 1..0x18 (battle_runBeastTransformationAction_8014A38 asm00_2_8012BA2.c:2156-2161;
:2161 is also paired with the `(s32)stat_val > 0x0A` compare's `cmp r0, #0xa`); loop counters from 0 or a small
start (clearEntryOfBattleStateBattleObjectList_800F656 asm00_2.c:564, renderHpDigits_801C296
asm00_2_801B9E6.c:1217/1226); decomposeTileBlock_8132FD0 asm36.c:817/830/843: the asm loop is a do-while
(`sub r1, #1; bgt`) and the C a for-loop, the same because every count is at least 1 (counted with `n++` in a
do-while); encryption_initAll_8006d00 asm00_1_8005C04.c:1193: count is the constant 0x200;
battle_pickChipAttr_80AA910 asm29.c:6623/6637: paired with another variable's `sub r2, #4; bge`, the value
itself is tested with `tst r0, r0; bne`.

**CMP-SIGN(nonneg) (185):** by construction a narrow C operand or a non-negative asm value; spot-checked
12 (loop indexes below small constants, LD8/LD16 values, `(tick & 0x3F) >= 0x20`, `chip > 0xFF` on a
halfword chip id, map group bytes).

**SHIFT-SIGN (10), shifted values are non-negative:** battle_calcPanelScreenCoord_814F3A4 libs.c:2135/2140
(`pk >> 4` of a byte; asm `asr r0, r6, #4` of the same byte); CgbSound libs.c:2562 (byte*byte+0xFF) and
:2636 (`(x >> 8) & 0xFC` vs asm `(x & 0x3F00) >> 8`); soundChannel_tickPanVolume_814F4A0 libs.c:2251-2289
(byte sums and byte products; the one asr is `asr r0, r0, #4` of `vol*ab + 0xF`); map_allocObject_8004822
asm00_1.c:1630 (`slot >> 5` with slot 0..0x37).

**LOAD-WIDTH / STORE-WIDTH (28), paired with a different structure at the same offset:** C stores to the
stack save area or a helper's out pointer vs the object's flags byte at offset 0
(RetrieveAndRenderEnemyVirusNamesInBattle_801E574, Sio32IDInit, battleObject_respawn_80D84DE,
battleObject_spawnOrUpdateFromRelated_80C0E24, battleObject_syncSpriteFromOwner_80B8DA6,
battle_render_setBlurAndAnimUpdate_804C478, battle_restoreBaseSprite, battle_spawnObject56LinkedToOwner_80C44A8,
chatbox_closeFadeHandler_80499CE, link_resetHardwareAndClearLinkBuffers_81440D8, sprite_load, sub_801CA80,
sub_804C144, sub_80C90DC, sub_80CC9FC, sub_80EC7C0, timefreezeObjectRunFunction_80E1880 (absolute addresses));
generic helpers `tick_down_u8/u16(addr)` (battle_tickBattleObject_80107D4); main_updateJoypad_80003E4 (the
per-key hold counters `joypad + 8 + i` are bytes in both, the halfword is the key state at +0);
modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778 (the byte counter vs the word slot list);
ow_applyCutsceneDirOffset (`LD16(offsets + 4)` is the asm's `add r0, #2; ldrh`); startscreen_render_802F544
(the frame halfword vs the start screen's jump-table byte); sub_81281E0 (the two `ldrh` of the packed position
are in both; the `ldr` is the record word); battle_pickObjectAnimState_802BF0C (`LD16(dword_2036820 + 0xC)` is
the asm's `add r7, #8; ldrh [r7, #4]`).

## Not covered

Comparisons between two variables (no constant), compares whose constant is built in more than one
instruction, `[rb, rm]` addressing with a computed index, C loads and stores whose address has no single
variable base (`base + i*4 + K`), struct accesses through pointers other than LD/ST macros, and pairing is
by offset or constant only, so a mismatch can hide behind an unrelated asm instruction with the same offset.
