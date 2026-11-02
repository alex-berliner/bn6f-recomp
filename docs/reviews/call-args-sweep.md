# Call-argument sweep: the C passes a callee a register value the asm does not have there

Tool: `tools/check_call_args.py` (static; asm in `bn6f/asm`, C in `cport/src/game`; about 20 s). Bug class:
c20d9d18 (`beast_transformation_ai_step` called `call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x2C,
alliance)`; the wrapper's second parameter is r5 and the callee reads `[r5+oBattleObject_Alliance]`, but at
the asm call site, asm00_2.s:14297, r5 is still the battle object). Line numbers below are as of d582fbb6
(before the fixes).

## What the tool does

- Asm: every Thumb function is run forward with symbolic register values (constants, entry registers,
  loads `[base+off]`, the value a call left, add/sub/shift/mask/mul of those, sp-relative stack slots and lr),
  following branches into other functions' code and fall-through into the next function. Each `bl X`,
  tail `b X` and `mov lr, pc; bx rN` with a resolvable target is a call site of X with its register state.
  What a callee does to the registers comes from the same run of its own asm: `writes` (not the entry value
  at some return) and `reads` (read while still the entry value, through its callees).
- C: every `call_W(...)` wrapper call (registers = the wrapper's parameter names plus constants it stores)
  and every direct `GUEST_CALL(X)` in a function body (registers = the ones X reads). Arguments are
  evaluated in the same terms; locals follow the textually reaching assignment, helper parameters follow
  each call chain up to the `Next` adapters, and the global registers RN are tracked through calls (a
  wrapper sets its parameters, then the callee's `writes`; an unmodelled call makes them unknown).
- Each C call is paired with the call site of the same callee (in the asm of its root functions, plus
  callees the C reimplements inline) that agrees on the most registers; a register whose two values are
  both known and differ is reported.

Self-check: with c20d9d18 reverted the tool reports exactly that site (`r5 C=[entry r5+0x16].b asm=entry
r5`), and a mutated constant (`call_SetScreenFade(0xD, ...)` in `run_fade_out`) is reported as `r0 C=0xd
asm=0xc`.

## Numbers

| | count |
|---|---|
| C call sites | 7830 (2630 wrapper calls + 5200 direct GUEST_CALLs) |
| matched to an asm call site (checked) | 7210 |
| unchecked: no call site of that callee in the root asm functions | 603 |
| unchecked: function not reachable from a `Next` adapter (`dispatch_event_cutscenes`, asm37_1.c, has no caller) | 17 |
| register arguments compared | 13253: agree 10539, unresolved 2691, mismatch 23 |
| flagged sites | 23: **BUG 3**, LATENT 7 (1 of them fixed for faithfulness), OK 13 |

`unresolved` = one side has no symbolic value (a local with several reaching values, a typed helper's
result, an asm value merged from two paths, memory through a pointer the C computes differently, ...);
those are counted, not reviewed. Most unchecked sites are GUEST_CALLs of a label the asm reaches by
fall-through or a branch into another function's middle (no `bl` of that name), and 27 direct GUEST_CALLs
name a label that is not a function start.

## BUGs (fixed in the second commit)

| function | C | asm | reg | C value | asm value | verdict |
|---|---|---|---|---|---|---|
| battle_isChipSpecialDarkInvisQualifying_8012ABC | asm00_2.c:2756 | asm00_2.s:9326 | r0 | the stat byte GetBattleNaviStatsByte_AllianceFromBattleObject left in R0 (0x17 or 0x18) | entry r0 (`mov r6, r0` at entry, `mov r0, r6` before `bl getChip8021DA8`) | **BUG**. getChip8021DA8 indexes ChipDataArr by r0 (`mul r0, #44`), so the C looked at chip 0x17/0x18 instead of the caller's chip. Fixed: keep the entry R0 and pass it. |
| chatbox_inputHandler_8049888 | asm03_2.c:2957 | asm03_2.s:6053 | r0 | the caller's R0 (the C wrote `r0 = 0x80` to a local) | 0x80 (`mov r0, #0x80`) | **BUG**. chatbox_mask_eFlags2009F38 returns `eFlags2009F38 & r0` and the Z flag picks whether the state byte is written; with the caller's r0 the test used the wrong mask. Fixed: `R0 = 0x80`. |
| battleObject_updateBeastSpSlotMask_8118604 | asm32.c:9557 | asm32.s:22045 | r0 | `(word_201DA80[...] - 0x90) & 0xFFFF` | `word_201DA80[...] - 0x90` (`sub r0, #0x90`, 32 bits) | **BUG** (data dependent: differs when the grid halfword is below 0x90). battleObject_runAIDispatchTable_813B7A0 uses r0 as the battle object index and as `TestEventFlag(0x2660 + r0)`; for a halfword below 0x90 the C passed 0xFFxx instead of 0xFFFFFFxx, a different object and event flag. The sibling `build_battle_beast_mask` (asm32.c:9639) already has no mask. Fixed: mask removed. |

## LATENT (wrong value, the callee does not use it)

| function | C | asm | reg | C value | asm value | why latent |
|---|---|---|---|---|---|---|
| battleObject_submenuHandleBPress_8133BB4 (`navi_submenu_handle_b`) | asm36.c:2188 | asm36.s:7869 | r2 | `[r5+0x1e]` (commented "placeholder") | r2 left by chatbox_runScript_803FD9C_on_eTextScript2028A20 | PlaySoundEffect only queues r0-r3 (`m4a_800061E` -> `sound_8000808`, `stmia r7!, {r0-r3}`), and the consumer m4a_SongNumStart overwrites r2 before reading it. The queue record's a2 word (EWRAM 0x0200A49C + 16n + 8) still differed, and the function also returned that r2 to its caller. **Fixed** for faithfulness: pass the chatbox call's `r2`. |
| sub_803B522 | asm03_1_1.c:612 | asm03_1_1.s:5608 | r8 | the caller's r8 | entry r0 (`mov r8, r0`) | sub_8045FC6 -> loc_8045FEE and sub_8046154 only save and restore r8 (`mov r1, r8; push {r1}` ... `mov r8, r1`); the opcode handlers of off_80460F4 read only r0/r10, except sprite_queueTileGrid, which also only saves r8. The tool counts the save as a read. |
| sub_80EC844 | asm31_80EBE00.c:669 | asm31.s:118981 | r4 | entry r4 | `byte_80EC870 + 2*tier` (the table pointer) | battleObject_applyHPAndHandleSpecial_800E2FC pushes r4; only on its 0xBD path does r4 reach sub_80E37D2 -> object_spawnType4, which stores it as the spawned type-0x2C object's Params word; that object's handlers (object_dimScreen, object_drawChipName, battle_damageLinkedObjectStep, object_undimScreen) never read Params (Param2 is written before it is read). Worth a fix only if a RAM diff of that object's +4 word shows up. |
| buildPetStatusIconSprite_8119AEC | asm32_8119438.c:822 | asm32.s:24989 | r1 | 0 | `byte_8119B74` (table base left in r1) | initGuiSprite_8002770 uses r1 only when `guiSpritePtrs[r0]` is negative (COMPRESSED_PTR_FLAG); every form this function picks (0x1B, 0x3F-0x48, 0x54-0x5D, 0x5F, 0x62) is an uncompressed pointer. |
| battleObject_runUpdateActionsAndCollisions_80D2320 | asm31_80C6CE4.c:8829 | asm31.s:59693 | r12 | entry r12 | r12 left by object_applyCollisionHit_801AD9E | battleObject_dispatchActionHandler_801B394 reads r0, r5, r10 only. |
| battle_initNaviCustomizerScene_81356F4 | asm36.c:4206 | asm36.s:11710 | r12 | entry r12 | r12 left by battle_loadNaviCustomizerGfx | navicust_giveKeyItem14C reads r8 (saved), r10 only. |
| load_game_802F756 (`start_screen_load_game`) | start_screen.c:579 | asm03_0.s:20970 | r7 | eToolkit | the r7 the start screen left | initNewGameData_8004DF0 never reads r7 (wrapper parameter only). |

## Reviewed OK (equivalent values, the tool cannot see it)

- TestEventFlagFromImmediate (`lsl r0, r0, #8; orr r0, r1`): the C passes the whole flag in r1 with r0 = 0 or
  r0 = the high byte, the asm `movflag` halves; `(r0 << 8) | r1` is the same flag.
  battle_updateCustomGauge_801FE6C asm01.c:95 (0x17/0x172D vs 0x17/0x2D), battle_setBeastLinkFlag_0802E112
  asm03_0_80299B6.c:3414 r0 and r1 (0/0x1722 vs 0x17/0x22), sub_8119C94 asm32_8119438.c:1048,
  sub_811BD88 asm32_8119438.c:2625, paintMapEventTileBlock_81273F0 asm33_81263D0.c:1351 (1/0x163 vs 1/0x63).
- Field stored, then read back: the asm re-reads the field the code just wrote, the C passes the value it
  wrote (the tool does not model stores). customScreen_ExitAction_8029032 asm03_0.c:3904 (`[r5+8] - 1`
  stored to +8), sub_80A5448 asm29.c:838 (`[sprite_info+2]` stored to `[r5+5]`),
  battleObject_initSpriteFromRelatedOrParam2_80E32D8 asm31_80E0F02.c:1560 (the related object's NameID
  stored to the object's NameID).
- Same value, other arithmetic: battle_custMenuAnimateCursorToOK_8026B04 asm03_0.c:677 (asm `lsl #1; lsr #1`
  clears bit 31 of `[r5+0x44] - 1`, and bgmap_WriteTileIdAtBlock_800187C shifts r0 left by 1 first),
  sound_pushRequest_802CA5C asm03_0_80299B6.c:2564 (`x << 16 | 0x40000015` vs `((x << 16) + 0x15) &
  0xFFFF00FF + 0x40000000`, x < 0x200), sprite_update sprite_api.c:33 (`b & 0xF0` vs `b >> 4 << 4`).
- battle_getActorEmotion_802A564 asm03_0_80299B6.c:1057: braceless if/else; the tool took the GUEST_CALL in
  the `if` branch as reaching the one in the `else`.

## Not covered (blind spots)

- Unresolved registers (2691) and unchecked call sites (620) are not reviewed.
- Calls to typed C functions (no wrapper, no GUEST_CALL) are not checked; neither are GUEST_CALL_ADDR and
  jump-table dispatches whose target is computed.
- Memory is not modelled: a load is equal to the same load anywhere, so a field changed between the asm's
  read and the C's read agrees falsely (and a field written then re-read disagrees falsely, see OK).
- Signedness: `lsr` and `asr` compare equal, and LDS8/LDS16 equal LD8/LD16. Casts to u8/u16 in the C are
  ignored unless written as `& 0xFF` / `& 0xFFFF`.
- C reaching assignments are textual (last assignment in an enclosing block, conditional ones joined);
  loops and braceless if/else can give a wrong value.
- When the same callee is called several times, each C call takes the best-agreeing asm site, so two
  swapped calls with the same registers would not be seen.
- `reads=yes` counts a register copied for saving (`mov r1, r8; push {r1}`) as read, so some latent sites
  show `reads=yes` (sub_803B522 above).
- ARM-mode functions are skipped.

## Side findings about the shared asm parser (`tools/check_live_regs.py`)

`check_call_args.py` parses the asm itself because `check_live_regs.parse_asm` / `effects` (used by the
live-register sweep) has three gaps: `/* ... */` block comments are parsed as code (in
map_script_cutscene.s the comment line `spoils: r6` became a function named `spoils`, so
ReadMapScriptHalfword and its neighbours were misattributed); colon-less local labels such as
`.readjustToolkitExtraPtrsLoop` are skipped as directives, so branches to them are lost; and
`stmia r7!, {r0-r3}` reads only r0 and r3 (ranges are not expanded on the read side), so
`inputs(sound_8000808)` misses r1 and r2. The live-register sweep's results may be affected; not redone here.

## Round 2: fewer blind spots (on 05aa32f0)

### Why registers were unresolved

`--reasons` (new) counts each unresolved register by the first C sub-expression that had no value. First
breakdown (2542 unresolved; the tool already evaluated a wrapper result the callee leaves alone as the
register's value before the call):

| reason | count |
|---|---|
| R global after a call of a helper in the same file (its effect on R0-R12 not modelled) | 1330 |
| variable changed by `++`/`op=`/`&` (gave up on the whole variable) | 519 |
| call of a typed C function (its return value) | 180 |
| several reaching values (if/else, loop) | 111 |
| asm value unknown (paths merge, unknown base) | 90 |

What the tool learned (in this order; each step re-run and checked against the c20d9d18 and mutated
constant self-checks, which still fire):

- Helper calls: RN after a call of a helper in the same file is the helper's RN at its returns, and a typed
  helper's result is its `return` expression, both evaluated with the helper's parameters bound to the
  call's arguments. Evaluation is memoised per context (and allowed deeper, 120 steps).
- Compound assignments (`x += e`, `x++`) are assignments; `&x` is an unknown write at that point only.
  The old `&` test also took `a & x` for address-of; fixed.
- Reaching assignments: an assignment later in an enclosing loop makes the value unknown (soundness: the
  textual walk used to take the value before the loop); assignments in another `case` arm, the `if` arm of a
  braceless if/else, a `return` statement or a block that returns do not reach; `x = f(...)` takes effect
  after the calls in it (the helper call inside `R0 = block_column(...)` used to look later than the store).
- A narrowing cast in front of the first operand only (`(s32)R1 >> 1`) is no longer applied to the whole
  expression.
- Jump-table dispatch (`ldr rN, [table, idx]; mov lr, pc; bx rN`) is a call site of every function in the
  table; C that dispatches with a switch of GUEST_CALLs is now checked (this is most of the unchecked drop).
- Narrow types and signedness: `(u8)`/`(u16)` mask, `(s8)`/`(s16)`, LDS8/LDS16 and `ldrsb`/`ldrsh`
  sign-extend, locals and parameters declared u8/u16/s8/s16 are narrowed, `lsl #k; asr #k` is a sign
  extension, `>>` is asr on a signed operand (cast, LDS load or signed declaration) and lsr otherwise; masks
  wider than a load and `x + x`-style arithmetic are normalised as before.

### Before / after

| | round 1 | round 2 |
|---|---|---|
| C call sites | 7830 | 7830 |
| checked (matched to an asm call site) | 7210 | 7734 |
| unchecked (no call site of the callee in reach) | 603 | 79 |
| unchecked (no `Next` root) | 17 | 17 |
| register arguments compared | 13253 | 14385 |
| agree | 10539 | 13201 |
| unresolved | 2691 | 1127 |
| mismatch lines | 23 (19 after the round-1 fixes) | 57 |

Unresolved now, top 5: assigned again later in an enclosing loop 416 (loop-carried, mostly genuinely
varying counters), several reaching values 138, asm value unknown 116, RN after a call of a C function in
another file 93, local with no reaching assignment 89.

### New flags (40 lines not in the round-1 list; the round-1 OK sites battle_getActorEmotion_802A564 and sprite_update dropped out)

**BUG: none.**

LATENT (wrong value, no effect):

| function | C | asm | reg | C value | asm value | why latent |
|---|---|---|---|---|---|---|
| battle_runLoserSequence_800825A (`update_battle_end_wait` -> `play_music`) | asm00_1_800801C.c:85 (call at :128) | asm00_1.s:11435 | r2 | what flags_clearBits_eStruct2035280_801BED6 left | 1 (`mov r2, #1` for the loser-side eor) | PlayMusic queues r0-r3 through m4a_800061E -> sound_8000808; m4a_SongNumStart overwrites r2. Only the sound request record's a2 word differs. **Fixed** for faithfulness (`R2 = 1`), like navi_submenu_handle_b in round 1. |
| object_destroySpawnEffectAndDespawn (`_body`) | asm31.c:6048 | asm31.s:33572 | r0, r1 | `[entry r7 + 0xa/0xb]` | `[[r5+0x54] + 0xa/0xb]` (asm reloads `ldr r7, [r5,#oBattleObject_CollisionDataPtr]`) | The C takes the collision pointer from `call_battle_refreshObjectCollisionFromExtraVars_80C6AB8(...).r7`, but that callee preserves r7, so it is the caller's r7. The only path in (sub_80C69AC -> table off_80C6A00 -> battle_object_dispatchPhaseHandler_80C6A34 -> off_80C6A48) loads `ldr r7, [r5,#oBattleObject_CollisionDataPtr]` first, so it is the same pointer. Wrong only for a new caller. |
| start_screen_init_gfx / start_screen_menu_update_input | start_screen.c:424, :636 | asm03_0.s:20599, :21075 | r0 | `(u8)` of what SetScreenFade / IsScreenFadeActive left | the full r0 | musicGameState_8000784 only queues r0 for sound_tickAllMusicPlayers_814EA58, which loads r0 = 0x20 first; the typed wrapper's `u8 r0` can change the record's a0 word. |
| init_move_step | asm00_2_801728E.c:614 | asm00_2.s:20449 | r0, r1 | `(u8)(panel + delta)` | panel + delta | object_reservePanel does not read r0/r1. |
| battle_initNaviCustomizerScene_81356F4 | asm36.c:4205 | asm36.s:11710 | r7 | entry r7 | entry r10 | navicust_giveKeyItem14C does not read r7. |

OK (equivalent; reviewed against the callee):

- C narrows to u8/u16 a value already in range: GetCurPETNavi / GetCurPETNaviStatsByte / GetCurPETNaviStatsHword
  results (byte / halfword loads) in asm33_81263D0.c:714, :721, asm32_8119438.c:2844, chatbox.c (copy_bytes),
  asm37_0.c:798 (r2), :1267, :1274; ReadNPCScriptHalfword results and a two-byte flag id passed to
  TestEventFlag / ClearEventFlag / mysteryData_registerNpcVisit (npc.c:547, :637, :1214, chatbox.c:1889); a byte
  plus 0x15D0 (asm03_1_0.c:1719); the event flag word at `[[0x2011CC0]+0x14]` (asm28_0.c:1003, flag ids are
  16-bit); a stored-then-reloaded NameID (asm00_1_8005C04.c:1896, :1903); `2*((angle+0x20)&0xC0)>>6 + 1`
  (npc.c:304); `[r5+8] - 1` with `[r5+8] >= 1` on that path (asm03_0.c:3898).
- The callee uses only the low bits: sprite_setAnimation (`strb r0`; asm31.c:2648, asm32.c:8442),
  sprite_setSubEntryPaletteBank_800304A (`lsl r0, #4; strb`; asm32.c:8448), sub_8134F88 / sub_8134FB0 compare
  with halfword fields and the cursor+scroll sum stays below 0x10000 (asm36.c:3409, :3411),
  battle_objectCheckPanelByAlliance_800E5AC (`(u8)(x + delta)` vs `x + delta`: 0xFF and 0xFFFFFFFF are both
  rejected by object_isValidPanel; asm00_2_801728E.c:601).
- battle_object_tickHitFlashAlpha_801641A (asm00_2_8012BA2.c:3107, :3113): `(u16)(Timer2 - 1)` differs from
  the asm only when Timer2 was 0 on entry, and the asm takes the calls only when the decrement is nonzero
  (`sub r0, #1; strh; beq`), i.e. Timer2 >= 2 in practice.
- Several calls of one helper, paired with the wrong `bl` because the narrowed value no longer matched the
  right one exactly: reloadCurNaviStatBoosts_813c3ac `get_navi_stat` / `set_navi_stat` (asm37_0.c:789, :798;
  the 0 and `navi` calls both exist in C and asm), battle_clearIncompatibleChipSlot_813CEA0
  (asm37_0.c:1260; stats 9, 0x2D, 0x2D+0x2E in the same order), petNaviMenuFrame_812368C `set_pet_stat`
  (asm33.c:662; `navi_idx` then `saved_stat`, as the asm).
- sub_801CF3C (asm00_2_801B9E6.c:2218): `a | b << 16 | 0x40000100 | c << 25` vs the asm's adds of the same
  disjoint fields (and sprite_queueOamEntryThunk_802FE28 does not read r0).

### Still not covered

Loop-carried values, if/else joins (no per-path matching), calls into C functions of other files, memory
written between two loads of the same field, GUEST_CALL_ADDR and computed jumps other than `[table+index]`
loads, ARM functions, and the 79 call sites whose callee the asm reaches only by fall-through or a branch
into the middle of another function.
