# What gates the never-run coverage-target functions

Question: the pilot's 10 scenarios (new virus formations, swapped boss draw piles, random input) reached 12 new
target functions out of 4,181. What actually keeps the rest from running?

Answer, short:

1. **Chips, not formations.** 1,407 functions (37%) hang off the chip launch tables: special chips (family 0x15),
   Navi and giga chips (family 0x1B), chip attack actions (AIAttackJumptable) and chip family 0x1C. The October chip
   sweep put every chip in a folder but its random input almost never launched them: `chips.prof` holds 33 of these 1,407.
   A boss scenario with the chip poked into eBattleFolder and **scripted input that selects and uses it** is the lever.
2. **Navis nobody fought.** 517 functions are boss-navi AI (off_80F23AC, off_80F2668). 313 are HeatMan..ChargeMan
   (AI 1-5), whom no route fights. A formation poke reaches about half of the 517 (battlesweep did).
3. **Menus nobody opened.** About 490 functions are menu code: the PET Network submenu, GUI sprite types, NaviCust.
4. **Dead code that looked live.** 349 functions were static dead ends. They are now excluded (317 `unreachable`,
   32 `gregar`). The target drops from 4,181 to **3,832 never run**, goal at most **1,922**.

## Totals

Never-run target functions after the new exclusions: 3,832. Goal: at most 1,922, so 1,910 more must run.
Estimated reachable (cumulative, each class includes the ones before it):

| rule class | what a scenario may do | reachable (est.) | never-run left |
|---|---|---|---|
| (a) current rules | handoff before a battle, poke 0x2001B9C at an encounter or eBattleFolder in a boss battle, random input | ~450 | ~3,380 |
| (b) + targeted scripted input | (a) plus input aimed at one behaviour: select chip N and use it, choose a cross, survive, open a menu entry | ~2,430 | ~1,400 (meets the goal on paper) |
| (c) + other pokes | navi HP, MegaMan's form/cross state, NaviCust program bits, battle-entity records | ~2,930 | ~900 |
| (d) + new human recordings | menus and modes no poke reaches (Network submenu, NaviCust, special battles) | ~3,260 | ~570 |

The estimates are per group in the table below. (a) is measured where a sweep profile exists (`battlesweep.prof`,
`chips.prof`), otherwise judged from the root. (b) to (d) are judgements, not measurements.

## Ranked groups (3,832 functions)

"Root" is the dispatch table or call site where a run function's control flow reaches never-run code. Counts are
never-run target functions. "bs/ch" = how many of them `battlesweep.prof` / `chips.prof` executed. The top 21 rows
cover 3,013 (79%); with the next five small dispatchers (91 more, listed after the table) the ranked part covers 81%.

| # | group | fns | root edge (table[index] meaning) | how to trigger | class | a / b / c / d est. | bs/ch | examples |
|---|---|---|---|---|---|---|---|---|
| 1 | Special chips (family 0x15) | 490 | `off_802CCB4[attack_subfamily]` from battle_aiPlayerUseChipAction_8017AB4 / ai_runChipAttackState | use the chip: 0x25 DblBeast 47, 0x1E DblHero 26, 0xC Snake 25, 0x1C Sensor 25, 0x17 BurnSqr 22, 0x9 Fanfare/Discord/Timpani/Silence 22, 0x20 MetrKnuk 22, 0x15 BlzrdBal 21 ... (31 subfamilies) | b (PAs: 3 chips in code order) | 33 / 469 / 469 / 469 | 0/33 | t1_0x33_80C1A10, dblHeroObject_t1_0x1f_80BCD14, t3_0x72_80D2BDC |
| 2 | Navi and giga time-freeze chips (family 0x1B) | 464 | `off_802CD5C[attack_subfamily]` from timefreezeObjectRunFunction_80E1880 | use the Navi/giga chip: 0x16 MstrCros 41, 0x19 SunMoon 37, 0x10 ElementMan 32, 0x14 TwinLdrs 32, 0x15 CrosOver 30, 0x18 Darkness 27, 0xF JudgeMan 26, 0x1B BassAnly 26 ... | b | 0 / 440 / 464 / 464 | 0/0 | t1_0x23_80BE798, t1_0x24_80BF260, t1_0x10_80BAA8C |
| 3 | Boss navi AI | 463 | `off_80F23AC[navi AI index]` (sub_80F2354) | fight the navi: AI 5 ChargeMan 79, 0x17 (enemy 0x185, unnamed) 79, 1 HeatMan 65, 2 ElecMan 61, 3 SlashMan 55, 4 EraseMan 53, 0x15 Cybeast Falzar 20, 0x13 Bass 15, 0xB ProtoMan 11, 8 TenguMan 10 | a (formation poke), b for later attack phases | 235 / 360 / 420 / 440 | 235/0 | t3_0x87_80D5F08, ai_dispatchScriptStep, t3_0x25_80C8AA4 |
| 4 | Chip and enemy attack actions | 352 | `AIAttackJumptable[action - 0x10]` (RunAIAttack); action = chip attack_family | 203 under chip families (0x51 Dragons 30, 0x39 RiskyHoney 21, 0x2A CornShot 15, 0x19 BatCan 12, 0x30 WideShot 12); 149 under actions no chip has (0x47, 0x4C, 0x4B ...) | b (chips), c/d (the 149: trigger not identified) | 0 / 203 / 260 / 300 | 0/0 | riskyHoneyObject_80D30D0, t3_0xc8_80DE13C |
| 5 | PET Network (comm) submenu | 200 | `CommMenuJumpTable81291FC[state]` (HandleCommMenu81291E8 = pause submenu 6) | states 0x00-0x0C, 0x40, 0x44 ran; 0x10-0x3C and 0x48 never (0x28: 62, 0x2C: 56, 0x30: 26, 0x20: 24) | b for the offline screens, link for the rest (split not settled) | 0 / 40 / 40 / 60 | 0/0 | sub_812C2C0, sub_812DAE4, sub_812F094 |
| 6 | Menu GUI sprite entities | 188 | `off_804646C[entity type]` (entity_runAllUpdateHandlers_80465BC) | open the menu that creates the type (type 0x3A: 53, 0x26: 19, 0x08: 12, 0x21: 12) | b (scripted menu navigation) / d | 0 / 120 / 120 / 188 | 0/0 | sub_811CC74, sub_811B4AC |
| 7 | MegaMan form attacks | 164 | `PlayerObjectAIAttackJumptables[NaviStats.NaviIndex]` (playerObject_update_80EA484) | be in that form: index 1-5 (112, probably Gregar crosses Heat..Charge), 8-0xA (46, presumably the Falzar crosses Tengu, Ground, Dust) | 112 likely gregar (unproven), 46 b | 14 / 52 / 52 / 52 | 14/0 | t3_0x86_80D5D54, t3_0x64_80D0D7C, t3_0xc6_80DDDF0 |
| 8 | B-button and power attacks | 105 | `off_80117D4[attack id]` (battle_dispatchBPwrAtkHandler and 4 more) | charged shot / special of a cross or beast form, navi bonus attacks; one function per id | b (cross + hold B) / c | 0 / 60 / 105 / 105 | 0/0 | slashcrossBPwrAtk_init_8011CD6, tomahawkmanBPwrAtk_init_8012258 |
| 9 | Chip action 0x1C subfamilies | 101 | `off_80EC3F0[attack_subfamily]` (sub_80EC39C = AIAttackJumptable 0x1C) | use MegaBstr/SandWrm/FireHit/... chips | b | 0 / 101 / 101 / 101 | 0/0 | sandwormObject_80DEA7C, t3_0x56_80CF3BE |
| 10 | Battle mode 6 | 72 | `off_8007B50[GetBattleMode]` (battle_update_8007A44): mode 6 = sub_800961C | a battle-settings record with mode 6 | a, b for the rest | 25 / 60 / 72 / 72 | 25/0 | sub_80084F0, battle_dispatchNextPhase |
| 11 | Tiered chip attack | 59 | `off_80EB6F8[tier]` (ai_tieredAttackStep) | use the chip of each tier | b | 17 / 59 / 59 / 59 | 0/17 | t3_0x7a_80D46B8, t3_0x93_80D75FC |
| 12 | Effect object T4 0x79 and its chain | 54 | call site 0x080106A6 in battle_lowHPTileTrigger_8010660 (never executed); the same spawner sub_80E90FE (T4 0x79) is also called from never-executed sites in battle_applyInvisibleClear_80106C0 and battleObject_stealChipFromEnemyNavi_8010740 | a navi at <= 25% HP, an Invisible status ending, or a chip steal; the chain to the 54 is long (t1_0x4b_80C3218 is 11 edges away), so the grouping here is the least certain | c (poke HP) or b | 0 / 20 / 54 / 54 | 0/0 | t1_0x4b_80C3218 |
| 13 | Boss navi AI, second table | 54 | `off_80F2668[navi AI index]` (via off_800F388, actor type navi) | fight ElecMan (35), EraseMan (18) | a | 52 / 54 / 54 / 54 | 52/0 | t3_0x19_80C71A4, t3_0x65_80D0F8C |
| 14 | Comm-menu sub-objects | 37 | `off_8129FF4[mode]` (sub_8129FE0, off_8129F1C) | Network submenu screens (rfu_initLinkSessionState among them) | link / d | 0 / 0 / 0 / 10 | 0/0 | sub_812A0CC |
| 15 | Battle entity kinds | 36 | `off_80073A0[kind]` (SpawnBattleObjectUsingBattleEntityConfig_8007368): +0x24 guardian 24, +0x1C 8 | a battle whose entity list holds a guardian or that kind | c (entity-list poke) / d | 0 / 0 / 30 / 36 | 0/0 | spawnGuardian_800751C |
| 16 | NaviCust programs | 33 | `navicust_jt_NCPs[program]` (applyNavicustPrograms_813C684) | install the program (SuperArmor, Custom1, MegFldr, GigFldr, Shield, Reflect ...) | c (NaviCust poke) / d | 0 / 0 / 33 / 33 | 0/0 | navicust_NCP_SuperArmor, navicust_NCP_Shield |
| 17 | NaviCust / PET stat handlers | 32 | `byte_813CC18[slot]` (sub_813CBCC) | NaviCust stat categories | c / d | 0 / 0 / 32 / 32 | 0/0 | pet_initCurNaviStatsRoundControl |
| 18 | Virus AI | 30 | `off_8109050[virus AI index]` (battle_8108F74) | fight Swordy (9), Kettle, KillrEye, ErthDrgn, Gunner long enough | a, b | 10 / 25 / 30 / 30 | 10/0 | sub_810B042 |
| 19 | Custom screen states | 29 | `off_8026AA4[state]` (custMenuMainMaybe_8026A88): +0x24, +0x40, +0x44, +0x28 | Add chips, cross/beast window, shuffle | b | 0 / 29 / 29 / 29 | 0/0 | battleObject_chipSelectStateTick |
| 20 | No static root | 26 | a dead-end data table no run code references | unknown: computed address or a referrer the scan misses | open | 0 | 0/0 | (build/never_run_roots.tsv, kind none) |
| 21 | Pause submenu 0xC | 24 | `JumpTable811F7A0[0xC]` (SubMenuControl) = sub_8128CBC | the pause-menu screen in slot 0xC | b / d | 5 / 10 / 10 / 24 | 5/0 | getEventFlagList |
| - | 268 smaller roots | 819 | dispatch tables and untaken call sites with fewer than 21 functions each | battle states, status effects, beast moves, other menus | mixed | 57 / 330 / 500 / 650 | 56/1 | |

The five largest small roots: battleObject_dispatchActionHandler_801B394 call sites (20), battle_ai_dispatchQueuedAttacks_8017BC0
(19), battle_getScaledAbsYVelocity (18), off_8008038 (battle_runMainStep_800801C step, 17), off_801BF88 (17).

## Why the pilot found so little

- The pilot changed formations (5 viruses) and the draw pile (5 bosses), then pressed random buttons. Viruses are a
  small share of the remaining code (group 18: 30 functions), and with random input the poked chips were rarely
  launched. The same happened in October: `chips.prof` holds 51 of the 4,181 although every chip was in a folder.
- Most chip code sits behind one condition: the chip is selected in the custom screen and used. Groups 1, 2, 4, 9
  and 11 (1,466 functions) need exactly that.

## New exclusions (symbols/coverage-exclude.tsv)

- **317 `unreachable`** (`tools/never_run_roots.py --unreachable`): no static root from run code. Every referrer is
  unused (tools/coverage_exclude.py), excluded, itself unreachable, or a data table only such code references. The
  common cases:
  - battle objects whose only spawners are unused (e.g. T3 object 0x24: its one spawner sub_80C89AC is called
    only from the unused sub_80C8A7A), plus everything under those objects' state tables;
  - functions only "referenced" by words inside libs.s asset blobs (>= 0x08150000): coverage_exclude.py counts
    those words as references, this analysis does not.
- **32 `gregar`**: functions whose every static root is Cybeast Gregar's slot (navi AI 0x14: off_8103C74, off_80F2668[0x14]).
  These are the attack objects and helpers its AI spawns; the AI itself was already excluded.
- Not excluded but likely: group 7's indexes 1-5 (112 functions, probably Gregar crosses) and group 3's AIs 1-5
  (313 functions, HeatMan..ChargeMan: one battle-settings record each, ids 0x101, 0x107, 0x10D, 0x113, 0x119, no route
  fights them). Proving either needs the code path that sets NaviStats byte 0x29 during a cross, and the scripts or
  tables that could start those records.

## Method

1. `tools/coverage.py target --spare --list FILE`: the 4,181 never-run target functions (38 route maps from the spare).
2. `tools/never_run_roots.py` builds a referrer graph over bn6f.elf. It starts from tools/coverage_exclude.py's
   decoders and extends them:
   - bl/b/b<cond> from code; words that look like instructions inside data are skipped;
   - 4-aligned ROM words pointing at a function or a data label. A word's source is the function that loads it (literal
     pool) or the data label it sits in. Labels inside a function's range count as data when assembler `$d` marks them
     or their name is a table name (off_, dword_, jt ...);
   - unaligned words exact on a function start (script bytecode);
   - fallthrough from the previous function.

   Words inside libs.s asset blobs (>= 0x08150000) are dropped. Battle objects get **spawn edges**: every bl to one of
   the eight type-1/3/4 spawners has a `mov r0, #imm` before it (394 distinct type/index pairs, none computed), so the
   edge object table -> entry is replaced by spawner -> entry.
3. Live = a function whose start PC is in any route map, or a data label that live code (or live data) points into.
   For each never-run function, a breadth-first walk backwards stops at the first live referrer. That edge is the
   root: a live function with its call site (never executed), or a live table with its byte offset.
4. A root table that only other data references (a per-navi sub-table) is lifted to the table that run code
   references (the anchor), keeping the index there. Exception: the per-AI tables under the per-actor-type tables
   (off_80F2668, off_81092D0 ...) are kept as their own anchors, since the AI index is the useful meaning.
5. Index meanings: chip tables decoded from bn6f/data/ChipDataArr.s (attack_family, attack_subfamily) and the chip
   name text archives. Navi AI names come from off_80F23AC's db summary. Virus families come from
   tools/traces/battle_index.py.

Reproduce:

    python3 tools/coverage.py target --spare --list build/repro/never.tsv
    python3 tools/never_run_roots.py --never build/repro/never.tsv --groups        # this table's numbers
    python3 tools/never_run_roots.py --never build/repro/never.tsv --table off_802CD5C   # one table, per index
    python3 tools/never_run_roots.py --why t1_0x4b_80C3218                          # one function's root edges
    python3 tools/never_run_roots.py --unreachable                                  # the unreachable class

Per-function output: build/never_run_roots.tsv (address, file, name, root kind, root, offset/site, distance, anchor,
anchor offset, all roots).

Caveats:
- Data tables reached only through computed addresses (a base label plus an offset that crosses into another label)
  can look unreferenced. Group 20 (26 functions) is that kind and stays in the target.
- The spawn analysis assumes no data-driven spawn of battle objects. SpawnObjectsFromList is data-driven, and the
  lists checked (battle_spawnObjectListByIndex_8035450, the asm37_1 caller) hold type 5 (overworld map) entries only.
- The a/b/c/d estimates are judgements per group, except where a sweep profile measures (a).

## Suggested next step

One boss scenario per chip family: poke eBattleFolder so pile[0] is the chip, then script the input: open the custom
screen, take the first chip, OK, press A, and repeat each turn. Groups 1, 2, 4, 9 and 11 hold 1,466 functions.

## Remaining groups (2026-12-05)

Three groups the scenarios left (2,232 never run, goal at most 1,922). Verdicts: (A) a scenario under the rules of
docs/workflows/scenario.md reaches it, (B) link-only or unreachable, (C) needs a new poke kind or a recording.

After this section: **2,034 never run, goal at most 1,823** (198 `link` exclusions; the goal is half of the target
minus the exclusions, so it drops too). `python3 tools/coverage.py target --spare`.

### 1. CommMenu, PET Network submenu states 0x10-0x48 (200): B, link

- **The Network entry is there offline.** On beastsp_r11 at game frame 60928 the PET menu reads ChipFolder, SubChip,
  Library, MegaMan, E-Mail, KeyItem, **Comm**, Save. Comm opens LINK CBL / WRLS ADPT, then NetBattle / Compare / Trade,
  then "I'll save first, okay?". These screens are states 0x00-0x0C, which the routes already run. (The earlier
  scenario note that Comm is missing came from a different point of the route.)
- **States 0x10-0x48 are the connected session.** Every store of the state byte `sSubmenu+1` (0x02009A31) in run
  code writes 4, 8, 0xC, 0x44, or 0x10. The 0x10 store is at `submenu_waitCancelButton` loc_8129FCE (asm33.s), state
  0xC = the connect screen, taken only when `sub_803EAE4` returns 2:
  - cable (eStruct200BC30 mode 0): `battle_updateLinkState_803DEB4`, status from the SIO multi-player library;
  - wireless adapter (modes 1, 2): the RFU library.

  All other stores of 0x10-0x48 sit in functions of those states (rfu_initLinkSessionState, chatbox_runLinkPairSceneStep,
  link_setStateFields ...).
- **Runtime:** cable, NetBattle, save, then 3,000 frames on the connect screen, twice. The state byte goes
  0 -> 4 -> 8 -> 0xC, B returns it to 8, and it never reads 0x10 (`mgba_run --watch-writes 0x2009a31 1`). The wireless
  path first asks for a name (name entry), then Host/Client.
- No offline error or timeout screen sits in 0x10-0x48: B on the connect screen goes back to 8, and the other
  exit the routes ran (0x44, object_timerDialogueUpdate) is outside the range.
- **Excluded:** 198 of the 200 (`link`). `battle_tutorialStepCheckChipSelection` (also in off_8048FF8) and
  `ow_checkJackInFlag` (also under FindOpponentPanelXYForThunderObject) have other roots and stay.

Reproduce (build/repro/comm.trace is beastsp_r11.trace before game frame 60928, then START, DOWN x6, A, A, A, A,
3,000 frames, B; comm.poke is beastsp_r11.poke before 60928; comm.sav is the beastsp_r11 section save):

    . tools/common.sh; $MGBA_RUN $ORIG_ROM --bios $GBA_BIOS --input build/repro/comm.trace --game-frame-addr $GAME_FRAME_ADDR \
      --until-game-frame 72000 --watch-writes 0x2009a31 1 60928 72000 $(poke_args $ORIG_ROM build/repro/comm.trace)

### 2. off_804646C GUI sprite types (188): mixed, nothing excluded

Index = entity type (offset / 4). Entities come from `battle_initEmotionTableEntry_8046670(type, slot, flags)` or
`battle_spawnEStructRecordsFromTable_80465A0` (tables of type, slot, flags). Spawn sites per never-run type:

| types (table offset) | fns | spawned by | screen | verdict |
|---|---|---|---|---|
| 0x1E (+0x78), 0x1F (+0x7C), 0x26 (+0x98) | 33 | battle_spawnEStructsFromTablePair, sub_812EDE4, e_spawnStructsFromTable, sub_81301DC, submenu_spawnEStructRecordsFromTable | comm submenu states 0x28/0x2C/0x30 (connected session) | B likely: link (the spawn chain is outside the referrer graph, not excluded) |
| 0x21 (+0x84) | 12 | initAreaScene | under off_8129FF4 (comm sub-objects, group 14) | B likely: link |
| 0x3A (+0xE8) | 53 | sub_8038FB4, sub_8039024, battle_setupEmotionWindowEntries ... (asm03_1_1.s); battle_recordEmotionChange runs only under type 0x3A | main subsystem 0x0C (cb_8038AD0, entered via sub_8005D88 -> sub_80385F0), never entered by any route | open: which game mode this is not identified |
| 0x06 (+0x18) | 4 | battle_initScene (table 0x08039390) | main subsystem 0x18 (cb_80395A4), whose state table holds rfu_linkSessionStep and rfu_tryStartLinkSession and the comm-error text | B likely: wireless |
| 0x37 (+0xDC), 0x41 (+0x104) | 8 | init_eventSceneState | pause submenu 0xC (sub_8128CBC, group 21) | A or C: open that pause screen |
| 0x0B (+0x2C) | 8 | ow_runEventStepFromStateTable (table 0x08046B84; the function runs, this branch never did) | an overworld event step | A: find the event |
| 0x07, 0x08, 0x09, 0x19, 0x1B, 0x1D, 0x20, 0x24, 0x27, 0x29, 0x38 | 70 | no constant spawn site: computed tables (sub_81353B8, battle_spawnEStructGroup, e_spawnFromTableAndPlaceByAltY, battle_spawnEStructRecordsAtPosition, sub_8133D64, battle_stepEventScript) | not resolved | open |

Every other type either ran in a route or holds no target function. The single-player screens with constant spawn
sites (shops 0x0C, chip trader 0x04/0x16, folder 0x15/0x23, sub chips 0x0A, NaviCust 0x0F-0x13, title and PET select
0x01-0x03, request BBS 0x00/0x35) are not in the never-run list. Next step: name main subsystems 0x0C and 0x18, and resolve the computed spawn tables. Then the
45 link-likely functions can be excluded with a spawn-edge proof.

    arm-none-eabi-objdump -d -M force-thumb --stop-address=0x8150000 bn6f/bn6f.elf \
      | grep -B6 -E 'bl.*<(battle_initEmotionTableEntry_8046670|battle_spawnEStructRecordsFromTable_80465A0)>'

### 3. off_8007B50 battle mode 6 (72): A for 52, C or link for the rest

- **What it is: the Virus Battle machine.** Text CompText8784908 #50 reads "I'M THE VIRUS BATTLE MACHINE V5 ... ENTER 10
  CONSECUTIVE VIRUS BATTLES?". The player fights with viruses whose data they own, bought with a virus breeder.
- **Records:** 33 records of battleSettingsList0 have BattleType (+3) = 6: indexes 0x1A-0x3A, 0x080AF010-0x080AF210.
  BattleNumber (+5) runs 1-3, 1-5, 1-5, 1-10, 1-10 (machines V1-V5); effects are 0x80A0. No other record has mode 6.
- **States of sub_800961C:**
  - intro, then "BATTLE n START";
  - state 8 `battle_stateWaitFinishPhase`: the **VIRUS LIST** screen (`battlePickTwoGridItems`). Pick up to two owned
    viruses within 50 MB, OK, place them on the panels (sub_802ABF4);
  - the viruses fight on their own, then the result (0xC) and the end (0x14).
- **How a battle enters it:** a map script starts the record; a virus scenario can do the same by poking the pointer.

Recipe (measured, original ROM):

1. Base battles1, poke `1583 0x2001b9c=0x080af010/4` (V1, battle 1). Keep the base input to 1583, `inputs.start = 1584`.
2. From game frame 2000, one 4-frame press every 60 frames: R, B, L, B, B, A, B, A, A, RIGHT, A. This covers inspect,
   back, the run-away dialog, add/remove, OK.
3. Then A every 40 frames to 16000 (panel placement, result).

This runs **52 of the 72** plus 11 other never-run target functions. 0x080AF020, 0x080AF030, 0x080AF040 and 0x080AF180
give the same 52. What is left:
- **The win path (C):** e_dispatchUpdateByState, battle_winnerAnnounceState, sub_80086F8, sub_8008716,
  e_battleEndWaitCountdown. The save owns one virus (Mettaur) and it always loses. Winning needs more virus data: a
  poke of the virus-data event flags (getEventFlagList's flags), or a recording of the side quest.
- **The full-gauge path:** battle_introStepDispatch, battle_crossNetIntroStep, sub_8008894,
  battle_introWaitCrossNetReady, battle_battleEndCountdownTick, battle_effectWaitDispatch. Not reached in these battles,
  which end before the gauge fills.
- **The run-away yes branch (A, more input):** object_renderSpritePair, battle_advancePhase14Wipe, sub_802AD84,
  sound_playSfx66.
- **Link only, not excluded (proof incomplete):**
  - sub_80098BC, battle_waitForResultScreenSync, battle_stepNaviDisplayThenChipSelect: the result sync needs effects
    bit 2, which no mode-6 record has;
  - sub_8009966: the comm-error text, needs EVENT_1735, which battle_finishBattle_8007850 sets on a comm failure.

Reproduce (build/repro/vbattle.trace = the recipe; vbattle.poke = the poke; vbattle.sav = battles1.sav):

    . tools/common.sh; $MGBA_RUN $ORIG_ROM --bios $GBA_BIOS --input build/repro/vbattle.trace --game-frame-addr $GAME_FRAME_ADDR \
      --until-game-frame 16000 --count-entries build/repro/never.addr build/repro/vbattle.cnt 1584 16000 \
      $(poke_args $ORIG_ROM build/repro/vbattle.trace)

Note for `--count-entries`: give the TO frame. Without it the parser skips the next argument (here `--save`), and
mgba_run fails with "cannot create core".

## Attack tables (2026-12-05)

Four attack tables (417 never-run functions before this section). Verdicts as above: (A) a scenario under the current
rules, (B) link, Gregar or unreachable, (C) a new poke kind or a recording.

After this section: **2,024 never run, goal at most 1,818** (10 `unreachable` exclusions).
`python3 tools/coverage.py target --spare`.

### 1. PlayerObjectAIAttackJumptables rows 1-11 (113): the link navis, mostly A or C

- **What selects a row.** playerObject_update_80EA484 indexes the table by the player object's AIData.AIIndex, which
  battle_initNaviFromStats copies from NaviStats.NaviIndex (byte 0x29). A cross does not change it (scn_x_r11_2).
- **Who has NaviIndex != 0: the player, as a link navi.** init_8013B4E / init_8013B64 write byte 0x29.
  battle_initSlotsOrderPhaseB_80133EC fills the PET slots from byte_801341B {0, 6, 7, 8, 9, 0xA, 0xB} (offset 4 is
  hard-coded; byte_8013414 {0, 1-5, 0xB} is the Gregar list). The player's battle stats come from slot
  CurPETNaviToNaviStatsIndexTable[CurPETNavi] (1 for every navi but MegaMan). CurPETNavi is set by:
  - the cutscene command 0x6A (CutsceneCmd_change_navi_maybe_80382fe). The Falzar scripts use 6, 7, 8, 9, 0xA
    (byte_8088D73, byte_808F1D7, byte_808BF43, byte_80928F7, byte_80925AB) and 0 to switch back;
  - pet_confirmNaviSelect: a chip id from the link accessory, mapped through byte_809CD18 {0, 6-0xB};
  - the debug text CompText873C5A4 (2, 3, 4: debug only).
- **Rows** (enemy id = 0x1A0 + row): 6 SpoutMan, 7 TomahawkMan, 8 TenguMan, 9 GroundMan, 0xA DustMan are the story
  segments where the player controls that navi. 1-5 HeatMan..ChargeMan are Gregar's. 0xB only comes from the link
  accessory. No battle record lists a player-type enemy (actor type 2). Each navi's action 9 is its charged shot:
  off_80117D4[BPwrAtk 0x40-0x4A] returns 9.
- **Runtime:** CutsceneCmd_change_navi_maybe_80382fe runs only in beastsp_r1 and beastsp_r2. Row 6 actions 9/0xA run
  in r1. Row 7 action 9 and row 0xA action 0xB run in r2. Rows 8 and 9 never run.

| rows | fns | verdict | how |
|---|---|---|---|
| 1-5 (Heat..Charge) | 61 | B likely, Gregar (not excluded) | needs NaviIndex 1-5. Every Falzar source gives 0, 6-0xB. Left open: init_8013B64's navi from battle_getLoadedNaviId (unk_203A980+4) |
| 7 (TomahawkMan) | 5 | A | ai_dispatchHitElementAttack, action 0xA. Base beastsp_r2 at its TomahawkMan battle; script charged B, B+LEFT, A |
| 0xA (DustMan) | 9 | A | actions 9, 0xA, 0xC. Base beastsp_r2 at its DustMan battle; same input |
| 8 (TenguMan), 9 (GroundMan) | 37 | A if the segment has an encounter, else C | no route battles as them. Find the segment's map in r2 (frame of cutscene byte_808BF43 / byte_80928F7) and walk there for an encounter; or a recording of those segments with battles |
| 0 | 1 | open | battle_recoverToPanelPhase (freeze recovery) |

### 2. off_80117D4 B-button and power attacks (105): split, nothing excluded

Five dispatchers read AIData BButton, BPwrAtk, BLeftAbility, NaviBonusIndex and APwrAtk/BeastOutAPwrAtk.
battleObject_initAIData_800FEEC fills them from NaviStats bytes 4, 5, 7, 0x39, and from 0x44 in battle mode 9. When
Transformation (0x2C) is not 0 it uses byte_8020354[TF] instead. Most handlers return the action they start.

| source | indexes | fns | verdict |
|---|---|---|---|
| Gregar TF (1-5, 0xB, 0xD-0x11, 0x17; the TF proof of the gregar exclusions) | 0x04 0x06 0x07 0x09 0x0B 0x11 0x12 0x14 0x15 0x1A 0x1C 0x27 | 12 | B likely: not excluded, because NaviStats byte 5 is also written by battle_updateNaviForm / object_armEffectAndSetNaviStatsByte (t4 0x84, the time-freeze object) from a spawner value not resolved |
| Gregar link navis 1-5 (BPwrAtk) | 0x40 0x43 0x44 0x47 0x48 | 5 | B likely (as group 1) |
| Falzar cross beasts (TF 0x13/0x14/0x16) and B+LEFT (TenguCross 0x10, DustCross 0x2A) | 0x0A 0x10 0x1B 0x1D 0x2A 0x2C | 6 | 0x10 and 0x2A: A (cross + B+LEFT). The rest: C (Beast Out over a cross needs Full Synchro: poke Mood/CounterHitChainFlag, or a recording) |
| Beast Out BPwrAtk | 0x21-0x26 | 6 | C (Full Synchro, see "Low HP, Beast Out" in scenario.md) |
| Falzar link navis 7-0xA (BPwrAtk) | 0x42 0x45 0x49 0x4A | 4 | A for 0x45 and 0x49 (r2 segments, hold B); 0x42 and 0x4A as group 1 rows 8/9 |
| navi 0xB (BPwrAtk 0x32, BLeft 0x34) | 0x32 0x34 | 2 | B likely: link accessory only (not excluded) |
| NaviCust BLeft: Shield 0x3B, AntiDmg 0x3D, Reflect 0x8B | 0x3B 0x3D 0x8B | 3 | C: NaviCust program bits, or a menu recording that installs them, then B+LEFT |
| other: 0x05 (nullsub_44, the inline APwrAtk 5 path never dispatches it), 0x30-0x3A, 0x52-0x93 | ... | 67 | open. 0x52-0x93 look like NaviBonusIndex values, used only in battle mode 9 (NaviStats 0x44). Mode-9 records exist: 0x080AF650, 0x080AF660, 0x080AF670 (enemies 0xAF-0xB1). A virus scenario that pokes one is the cheapest test; who writes NaviStats 0x44 was not found |

### 3. AIAttackJumptable actions no chip has (128)

The action is BattleObject+9 (CurAction). Setters were found by scanning every constant object_setAttackN or
CurAction store, plus the off_80117D4 handler returns.

| actions | fns | set by | verdict |
|---|---|---|---|
| 0x35, 0x3C, 0x41, 0x46, 0x4F, 0x56 | 41 | off_80117D4 idx 7, 9, 0x12, 0x15, 0x1C, 0x27: Gregar TF values only | B likely (as group 2, not excluded) |
| 0x4C | 15 | idx 0x1A (Gregar beast) and loc_801AFE4 | open |
| 0x3D, 0x4E, 0x50 | 17 | idx 0x0A, 0x1B, 0x1D: Falzar Beast Out over Tengu, Tomahawk and Dust cross | C (Full Synchro) |
| 0x58 | 6 | idx 0x2A: B+LEFT in DustCross (TF 0xA) | A: chip_use with `cross` = DustCross; in the cross turn hold B and LEFT together (AIFlags 0x10 path, ai_dispatchBLeftAbility) |
| 0x5A | 3 | idx 0x3D: NaviCust AntiDmg | C (NaviCust) |
| 0x47, 0x48, 0x4B | 32 | the ai_beginAttack family (asm00_2.s loc_80105BE, loc_80105D2, loc_80105E4, loc_8010646), picked by AIData flags: navi chip use | open: which navi requests these flags not traced |
| 0x5D, 0x5E, 0x1D, 0x45, 0x5C | 14 | idx 0x39, 0x6D; no constant setter for the others | open |

### 4. off_80F23AC boss navi AI (71): 10 excluded, the rest need long fights

| navi (AI) | fns | missing | trigger | verdict |
|---|---|---|---|---|
| ChargeMan (5) | 5 | action 9 (sub_80F6724) | the only setter, ai_startDifficultyAttack9, is unused. battle_aiTurnHandler requests 0xB, 0xC, then 0xA after 5 turns | B: **excluded** (`unreachable`) |
| CircusMan (0xE) | 5 | action 9 (sub_80FEC90) | the only setter, sub_80FEAFC, is unused | B: **excluded** (`unreachable`) |
| Cybeast Falzar (0x15) | 19 | action 0xE (battle_aiStartAttack); actions 3, 6, 7 | 0xE: the call at 0x08105524 in sub_81054D8 runs when the counters AIState +4, +5, +6 have each reached 2, HP < MaxHP/2 and the toggle +7 is set. 3/6/7: a flinch, freeze or bubble hit | A: virus scenario on record 0x080AF6B0 with chip_use attack chips until below half HP; add an aqua/freeze chip for 6/7 |
| AI 0x17 (enemies 0x185-0x18A) | 17 | actions 0xA, 0xE | 0xE: sub_8106CAC = script 8 of off_8106940 (turn and attack counters, RNG) | A: record 0x080AF600 (scn_n_r11_ai17 ran 6,000 frames); a longer fight |
| Bass (0x13) | 15 | action 0xD | battle_aiInitAttack0D / battle_aiInitAttackVarsD, script states 5 and 6 of off_8101A84. The state selector picks by Param1 and HP < MaxHP/2 | A: record 0x080AF6F0 (or 0x080AF740, 0x080AF700), fight below half HP |
| AI 0x18 (0x18B-0x190) | 8 | action 0xE | sub_81080E6 = script 0x10 of off_8107C68 (battle_setAiScriptIdByDifficultyTier: the script depends on the difficulty tier) | A: record 0x080AF730 (v2) instead of 0x080AF610 |
| AI 0 | 2 | action 8 script attack | ai_runScriptStepAttack | open |

Ranked (A) recipes by yield:

1. Falzar 0x080AF6B0, Bass 0x080AF6F0, AI 0x17 0x080AF600 and AI 0x18 0x080AF730: Navi-virus scenarios on the
   beastsp_r11 54900 base, chip_use with the strongest chips the save owns, 9,000+ frames. Up to 59 functions.
2. beastsp_r2 link-navi segments (TomahawkMan, DustMan): base before the segment's battle, scripted charged B, B+LEFT
   and A. Up to 14 functions + off_80117D4 0x45, 0x49.
3. DustCross B+LEFT in a chip_use cross turn: 6 + 1 functions.
4. Battle mode 9 record 0x080AF650 as a virus poke: unknown yield, up to 64 if NaviBonusIndex is set there.

(C) options:
- Full Synchro (CounterHitChainFlag, Mood at the custom screen): Beast Out and the cross beasts, 6 + 6 + 17 functions.
- NaviCust program bits for Shield, AntiDmg and Reflect: 3 + 3 functions plus their NCP functions.
- A recording of the TenguMan and GroundMan story segments with random battles: 37 + 2 functions.

Reproduce (static parts):

    python3 tools/never_run_roots.py --never build/repro/never.tsv --table PlayerObjectAIAttackJumptables   # and off_80117D4, AIAttackJumptable, off_80F23AC
    python3 tools/coverage_exclude.py --why ai_startDifficultyAttack9; python3 tools/coverage_exclude.py --why sub_80FEAFC
    python3 -c "r=open('bn6f/bn6f.gba','rb').read(); b=r[0x20354:0x203EA]; print([b[i:i+6].hex() for i in range(0,len(b),6)])"   # byte_8020354 per TF
    python3 -c "r=open('bn6f/bn6f.gba','rb').read(); print([r[0x210DD+16*n+8:0x210DD+16*n+11].hex() for n in range(12)])"  # byte_80210DD: BButton, BPwrAtk, BLeft per navi

## Proofs (2026-12-05)

The "B likely" verdicts of the two sections above, turned into proofs or left open with the reason. Method: find
every writer of the value that selects the table slot, list the values each writer can store in a single-player
Falzar game, then kill the dead slot words and take the closure of never-run code that only those words reach
(`tools/never_run_kill.py`, the referrer graph of never_run_roots.py plus a fixpoint like `--unreachable`).

Before this section: 1,936 never run, goal at most 1,818 (that count includes the scn_dc_5 scenario committed in the
meantime). After it: **1,657 never run, goal at most 1,678** (130 `gregar`, 83 `link`, 66 `unreachable`): the goal is met. `python3 tools/coverage.py target --spare`.

### 1. PlayerObjectAIAttackJumptables rows 1-5 (HeatMan..ChargeMan): proven, 72 `gregar`

The row is NaviStats.NaviIndex (byte 0x29). Its writers:

| writer | value in single-player Falzar |
|---|---|
| init_8013B4E (slot, navi) from reloadCurNaviBaseStats_8120df0 | CurPETNavi |
| init_8013B4E from battle_initSlotsOrderPhaseB_80133EC | byte_801341B {0, 6-0xB} (the build loads off_801340C+4) |
| init_8013B4E from asm36.s battle_refreshPETNaviStats | 0 |
| init_8013B64 from battle_initNaviFromStats | battle_getLoadedNaviId: 0xFF (below) |
| initBattleNaviData_8013554, battle_initChipSelectState | 7, 0xA |
| initNaviStatsFromNaviId | unused |
| whole NaviStats copies (save, battle snapshots, loopback packet) | copies of the above |

- **battle_getLoadedNaviId** reads unk_203A980+4. sub_80147E4 fills it from the received packet (byte_203F558, packet
  +0xB8). In single player that is the loopback of byte_203CC98, a copy of byte_203CED0. Byte +4 of byte_203CED0 is
  written only by sub_8015940 (0xFF) and sub_802DCD8 (no caller, unused). The one caller, battle_initNaviFromStats,
  never ran anyway.
- **CurPETNavi** (GameState +1) writers:
  - SetCurPETNavi(0) or a value read from CurPETNavi before (endOfSection_NaviSetup_80340F6, applyNaviStatsMaybe_813C458,
    pet_updateDefaultNaviSceneStep and its restore);
  - cutscene command 0x6A: all 7 uses in bn6f pass 0, 0, 6, 7, 8, 9, 0xA;
  - start_resetProgressAndPetNavi: byte_809BF24 records 0-4 give 6, 8, 7, 9, 0xA; the five map scripts pass 0-4;
  - pet_confirmNaviSelect: byte_809CD18 over its 7 entries, 0 and 6-0xB;
  - the text command FC 0F (chatbox_sprite_8042770): only CompText873C5A4 uses it (navis 0-0xB). No ROM word points
    at that archive or into it: debug text. All 914 compressed text archives have sources, so the grep is complete.

So NaviIndex 1-5 needs a Gregar build or a Gregar link partner. Killing words PlayerObjectAIAttackJumptables
+4..+0x14 leaves 72 never-run target functions with no other referrer: the 61 of the row list plus 11 helpers that
only those rows reach (battle_subCappedCounter, battle_chargeShotSetup, battle_addCounterAmount ...). One,
battle_attackAdjacentPanels, also has three words pointing into its middle (0x080F083F at 0x0805630C, 0x08056420,
0x0805647C): NPC script bytes of byte_80562FD, byte_8056411, byte_805646D (ns_set_animation 3, ns_wait_cutscene_var
8 0xF), killed as noise.

Reproduce:

    grep -rn 'cs_change_navi_maybe_80382fe \|ts_call_change_navi' bn6f --include=*.s | grep -v include/
    grep -n 'byte_203CED0\|dword_203CED4\|sub_802DCD8' bn6f/asm/*.s | grep -v '//'
    python3 -c "import struct; r=open('bn6f/bn6f.gba','rb').read(); print(struct.unpack_from('<7I',r,0x9CD18), [r[0x9BF24+0x1c*i+0x14] for i in range(5)])"
    python3 tools/coverage.py target --spare --list /tmp/never.tsv
    echo '{"g1": [{"kill_words": [["PlayerObjectAIAttackJumptables", 4, 24], ["0x0805630C", 0, 4], ["0x08056420", 0, 4], ["0x0805647C", 0, 4]]}]}' > /tmp/g1.json
    python3 tools/never_run_kill.py /tmp/g1.json /tmp/never.tsv   # before the exclusions: 72

### 2 and 3. off_80117D4 indexes and the AIAttackJumptable actions they set: 58 `gregar`, 3 `link`, 66 `unreachable`

The table is indexed only by AIData fields, so the proof lists every value those fields can hold in a single-player
Falzar game (call it R) and kills every other slot.

- **Dispatchers.** Five read off_80117D4:

  | dispatcher | field |
  |---|---|
  | calledOnBAtkProbInit_8011764 | BButton |
  | battle_dispatchNaviBonusHandler | NaviBonusIndex |
  | ai_dispatchBLeftAbility | BLeftAbility |
  | battle_dispatchBusterAtkHandler | BPwrAtk |
  | battle_dispatchBPwrAtkHandler | APwrAtk or BeastOutAPwrAtk (its caller skips 0x18, 0xFF, 0xD, 0x1F, 0x20, 0x29, 0x2D, 5) |

- **AIData writers.** Only these: NaviStats bytes 4, 5, 7, 0x39 and 0x44 (battleObject_initAIData_800FEEC,
  sub_800FF5E, sub_801393A), byte_8020354[TF] when TF != 0, ai_setBeastOutPwrAtk_800FFAA (BButton 0 or 0x2B), the BLeft
  resets (0xFF) and battle_setRelatedObject1AttackPower. A scan of every store through a register loaded from
  oBattleObject_AIDataPtr finds no other.
- **NaviStats writers** (`tools/navistats_writes.py`, register tracking that includes raw offsets like `strb r0, [r4,#4]`):

  | writer | value |
  |---|---|
  | init_8013B64 / init_8013B4E | byte_80210DD row of navi 0 or 6-0xA (group 1), or of navi 0xB (link) |
  | initNaviStats_WithDefaultStatsMaybe_8013438 | BPwrAtk 1, BLeft 0xFF, the rest 0 |
  | initBattleNaviData_8013554 (TomahawkMan block) | BButton 0x46, BPwrAtk and BLeft 0xFF |
  | battle_initChipSelectState (DustMan block) | BButton 0x4C, NaviStats 0x44 = 0x4B, BPwrAtk and BLeft 0xFF |
  | t4 0x84 object (chips BugRSwrd, BgDthThd, the four Arms) | BPwrAtk 0x21-0x26 |
  | Beast Out, NaviCust Shield/Reflect/AntiDmg, sub_8131694 | BLeft 0x3B, 0x8B, 0x3D |
  | pet_applyNaviStatUpdates | BLeft 0x30 or 0x34: effects 0x18 and 0x28 of pet_reloadCurNaviEffects, which only navi 0xB's table pt_8121200[0xB] holds |
  | resets, handleMoveAlignment, clearIncompatibleChipSlot | 0xFF |
  | battleObject_applyStatusEffectOnTurnEnd_80139F6 | NaviStats[InflictedBugs low byte] = high byte |
  | whole-struct copies (save, battle snapshots, loopback packet, PET restore loops) | copies of the above |

  The InflictedBugs path never targets bytes 4, 5, 7, 0x39 or 0x44. Its value comes from collision +0x12. That is set by
  battle_collisionSetPackedParam (constant callers 0x14, 0x18, 0x54, 0xF6-0xF8; tables off_80C4C78, byte_80D6914,
  byte_80DA034; BDT Param4 with value 1) and by object_spawnCollisionRegion (r7 byte 2). Of its 175 calls, 153 pass a
  constant; the other 22 read tables (byte_80C8A3C, byte_80D0CA4, byte_80D68D8, dword_80DB0B4/B8, byte_80E36EC,
  byte_80E9F8C, byte_80F1B18, byte_810FB18, off_80EBA00) or bytes. None has byte 2 in {4, 5, 7, 0x39, 0x44}. The
  status-effect table off_80209EC writes only collision +0x1C-0x2C.
- **R** = 0, 1, 3, 8, 0xA, 0xC, 0xF, 0x10, 0x16, 0x17, 0x19, 0x1B, 0x1D, 0x1E, 0x21-0x26, 0x28, 0x2A-0x2C, 0x3B, 0x3D,
  0x41, 0x42, 0x45, 0x46, 0x49-0x4C, 0x8B. Every index whose handler the routes ran is in R (plus 2: ai_clearAttackVars
  also has a direct caller). The battlesweep and chips profiles reach none of the excluded functions.
- **CurPETNavi 0xB is link.** It comes from pet_confirmNaviSelect, which byte_809CB0D runs only after battle_waitLink
  saw battle_getLinkStateCode_803F560 report a live link (battle_updateLinkState_803DEB4 == 2), or from the debug text.
- **Mode 9.** NaviStats 0x44 holds 0 or 0x4B. Nothing stores 0x52-0x93 in any field, so those handlers are unreachable,
  which matches the scenario agent's poke of 0x080AF650-670.

Kill sets and results (closure as in group 1):

| class | off_80117D4 indexes | fns |
|---|---|---|
| `gregar` | 0x04, 0x06, 0x07, 0x09, 0x0B, 0x0D, 0x11, 0x12, 0x14, 0x15, 0x1A, 0x1C, 0x27, 0x29 (Gregar TF rows); 0x40, 0x43, 0x44, 0x47, 0x48 (Gregar navis); plus AIAttackJumptable actions 0x35, 0x3C, 0x41, 0x46, 0x4F, 0x56 (their only setters are those handlers) | 58 |
| `link` | 0x30, 0x32, 0x34, 0x2D (navi 0xB) | 3 |
| `unreachable` | every other index not in R (0x02, 0x05, 0x0E, 0x13, 0x18, 0x1F, 0x20, 0x2E, 0x2F, 0x31, 0x33, 0x35-0x3A, 0x3C, 0x3E, 0x3F, 0x4D-0x93 except 0x8B) | 66 |

Still open:
- **Action 0x4C (15).** Its second setter loc_801AFE4 fires when AIData 0x44 flag 0x8000000 is set. That flag comes from
  sub_802DD10 (two callers in asm03_0.s, not traced) and from the HP-zero path at 0x0801BA7E under battle_isAllianceActiveAndAiFlag0x4000_802DD2A.
  Not traced further.
- **Beast Out over a cross (0x0A, 0x1B, 0x1D)** and **NaviCust (0x3B, 0x3D, 0x8B)** are in R: they stay (C).
- **New (A) lead:** indexes 0x21-0x26 also run after BugRSwrd, BgDthThd or an Arm chip. Recipe: chip_use with one of
  those chips, then a charged B shot in the same battle.

Reproduce:

    python3 tools/navistats_writes.py          # 68 stores and calls that can reach NaviStats 4/5/7/0x39/0x44
    python3 -c "import struct; r=open('bn6f/bn6f.gba','rb').read(); u=lambda a: struct.unpack_from('<I',r,a-0x8000000)[0]; print([hex(u(u(0x8121200+4*n))) for n in range(12)])"
    # kill specs: off_80117D4 words 4*i..4*i+4 for each index of a class, AIAttackJumptable words (action-0x10)*4
    python3 tools/never_run_kill.py /tmp/g23.json /tmp/never.tsv   # before the exclusions: G 58, G+L 61, all 127

### 4. GUI sprite types 0x1E, 0x1F, 0x21, 0x26 (off_804646C): proven link; 0x06 open

- **Every spawn is a bl.** An entity of eStructArr2008450 gets its type only in battle_initEmotionTableEntry_8046670
  (r0 = type, stored at record +1). battle_spawnEStructRecordsFromTable_80465A0 feeds it from 0xFF-terminated
  {type, slot, u16} tables. No ROM word points at either function, and no entity handler writes the type byte.
- **All 83 call sites resolved.** Most load r0 with mov #imm or a literal table. The computed ones get their tables from
  their callers' literals: battle_spawnEStructGroup (0x16), battle_spawnEStructRecordsAtPosition (0x20),
  e_spawnFromTableAndPlaceByAltY (0x27), loadEntryPairTable_812B1DC (0x1C), battle_setupPETNavis_8135314,
  battleObject_handleMoveAlignment_81352A0, battleObject_applyAIDataToAttackTable_8123C20 and sub_8133D64 (type 5),
  battle_stepEventScript and sub_803993A (16-byte event scripts byte_80393A4 and dword_80394CC: types 7, 8).
  sub_81353B8 has no referrer.
- **Where the five types come from:**
  - 0x1E: battle_spawnEStructsFromTablePair, sub_812EDE4, e_spawnStructsFromTable; 0x1F: sub_81301DC (mov r0, #0x1F);
    0x26: submenu_spawnEStructRecordsFromTable. All under the Comm submenu states 0x10-0x48 (connected session,
    section "Remaining groups" 1).
  - 0x21: initAreaScene, called only by sub_812A168 = sub-state 0xC of sub_8129FE0 (off_8129FF4), the connect-screen
    handler for the wireless adapter (eStruct200BC30 modes 1, 2). Sub-state 8 is written only by
    object_timerDialogueUpdate, and only when rfu_checkIdMatch reads the adapter id 0x8001
    (rfu_REQBN_softReset_and_checkID). Sub-states 0xC and 0x10 are written only by rfu_initLinkSessionState (sub-state 8).
    Without an adapter the state stays in sub-states 0 and 4 (both ran in the routes).
  - 0x06: battle_initScene, sub-state 0 of state 0xC of main subsystem 0x18 (cb_80395A4). **Open.** The title-screen
    entry (load_game_802F756, menu choice 2, which calls sub_8039570) is dead: startScreen_TstZero always returns 0, so
    startScreen_initGfx_802F574 sets at most 2 choices. Other entries remain: sprite_loadTilesDuringFadeOrRun
    (asm03_2.s, a cb_8048FD4 state, never ran) and sub_803A086 / t1_deferToState1c (inside subsystem 0x18 itself).
    Proving link needs the state-0x58 path of cb_8048FD4.
- **Excluded: 80 `link`.** 44 hang only off the four type slots (0x1E 7 + 1 shared with 0x1F, 0x1F 7, 0x21 11,
  0x26 19). 35 more are the wireless connect-screen sub-states 8, 0xC, 0x10 and the session states below them
  (rfu_initLinkSessionState, initLinkSceneState, ow_pollWirelessLinkState, rfu_tryInitSessionStateStep ...).

Reproduce:

    arm-none-eabi-objdump -d -M force-thumb --stop-address=0x8150000 bn6f/bn6f.elf \
      | grep -B6 -E 'bl.*<(battle_initEmotionTableEntry_8046670|battle_spawnEStructRecordsFromTable_80465A0)>'
    echo '{"g4": [{"kill_words": [["off_804646C", 120, 128], ["off_804646C", 132, 136], ["off_804646C", 152, 156], ["CommMenuJumpTable81291FC", 16, 76], ["off_8129FF4", 8, 20]]}]}' > /tmp/g4.json
    python3 tools/never_run_kill.py /tmp/g4.json /tmp/never.tsv   # before the exclusions: 80
    grep -n -A12 '^object_timerDialogueUpdate:' bn6f/asm/asm33.s; grep -n -A6 '^rfu_checkIdMatch:' bn6f/asm/asm37_0.s
    grep -n -A4 '^startScreen_TstZero:' bn6f/asm/asm03_1_1.s

### 5. AIAttackJumptable actions no chip has, and the open GUI types (2026-12-05)

Before this section: 1,657 never run (that count was taken before the scenarios and maps other agents added since).
After it: **1,480 never run, goal at most 1,637** (83 exclusions: 24 `gregar`, 40 `unreachable`, 19 `link`; plus
scenario scn_anti_r9_1). `python3 tools/coverage.py target --spare`.

**The Anti chip counters (0x47 16, 0x48 4, 0x4B 12): reachable, scenario scn_anti_r9_1.** These are not enemy
actions. hiveBlockHappensHere_802CEF4 (the hit handler) reads the trap chip the hit object's alliance set
(getTable2036720EntryFields_802CE78):

| trap chip | trigger | AIFlags | action |
|---|---|---|---|
| 0xBB AntiDmg | a hit of 10+ damage (any hit when AIData Flags 0x800) | 0x200 | 0x47 |
| 0xBC AntiSwrd | a hit with collision flag 0x2000 (sword) and not 0x20000 | 0x400 | 0x48 |
| 0x157 BodyGrd | any hit | 0x8000 | 0x4B |

playerAI_update_80EA734 passes the flags to ai_useChipAttack, which sets the action. No route and no chip pile
held these chips. scn_anti_r9_1 is the beastsp_r9 ProtoMan battle (record 0x080AEFE0, a sword navi) with a pile of
AntiDmg, BodyGrd, AntiSwrd twice each (one per hand, Cannon * filler) and chip_use: **39 new target functions**, all three
actions. The same pile against Cybeast Falzar (beastsp_r11 66763) and Bass (50914) gave 35 and 16, all inside the 39
(dropped). Suite: 451 checkpoints, 0 mismatches. Related: off_80EB6F8 tiers +0x18/+0x1C/+0x20/+0x38 are thrown chips (action 0x12,
tier = subfamily: BlkBomb, BugBomb, VDoll, FlshBom); scn_tier_r11_1 runs 31 new functions (scenario.md).

**Actions 0x1D, 0x45, 0x5C, 0x5D, 0x5E (14): proven, 5 `gregar`, 9 `unreachable`.** An AI object's CurAction is
written by object_setAttack0..5 and a few strb sites. Every constant store of these values is the return of an
off_80117D4 handler: 0x1D idx 4, 0x45 idx 0x14 and 0x5B, 0x5C idx 0x52, 0x5D idx 0x39, 0x5E idx 0x6D. The computed
setters store a chip's attack_family (`ldrb [chip,#0xB]` in ai_pickAttackChip, ai_selectNaviChip, sub_802D4F0,
sub_802DF34, sub_802DF8C; `mov r0, r4` in the virus and navi chip users; useChipRelated_80127C0) or an off_80117D4
return (playerAI_tryExecuteAttackChip_800FB54). No chip has these families, and none of the handlers in R (section 2
and 3) returns these values. Idx 4 and 0x14 are Gregar TF rows; 0x39, 0x52, 0x5B, 0x6D are not in R.

**Action 0x4C (15): proven, `gregar`.** Setters: off_80117D4 idx 0x1A (Gregar beast), and loc_801AFE4 when AIFlags
0x8000000 is set. That flag comes from:
- sub_802DD10, called only from sub_802D6C4 after sub_802DD1E, which always returns 0 (dead);
- applyDamageToPlayer_801ba12 at HP 0, if battle_isAllianceActiveAndAiFlag0x4000_802DD2A: NaviStats 0x29 != 0 and
  AIData Flags 0x4000. Flags 0x4000 is set only by sub_802D8F0 (battle_applyHitElementEffect slot 8), which runs
  only under Flags 0x1000. Flags 0x1000 is set only at loc_8017C56, from AIFlags 0x4000000. That is set only by
  sub_802DCDE, called only by sub_801486C when byte +4 of a received packet copy (dword_20367F0+0xC or +0x1C,
  copied from byte_203F558 / byte_203F658 by sub_80147E4) is not 0xFF.
- In single player both packets are the loopback of dword_203CBE0 (sub_801FF18, one word per frame). Its +0xBC is
  byte_203CED0+4 (battle_backupStateForRestart_800B3A2), which only sub_8015940 (0xFF) and the unused sub_802DCD8
  write. Runtime on battles1: 0x0203F55C and 0x0203F65C read 0xFF from game frame 1618.
- Named stores to AIData AIFlags (0x44) and Flags (0x48) exist only in the four Set/Clear helpers.

So 0x4C needs Gregar or a link partner's navi change. Still open in the family list: 0x3D, 0x4E, 0x50 (Full Synchro
Beast Out over a cross) and 0x5A (NaviCust AntiDmg BLeft), as in section 3.

**GUI types (off_804646C).** `tools/gui_spawn_types.py` lists every spawn site per type; the computed ones are
resolved as in section 4.

| type (offset) | fns | spawned by | verdict |
|---|---|---|---|
| 0x09 (+0x24), 0x19 (+0x64), 0x1B (+0x6C), 0x1D (+0x74), 0x24 (+0x90), 0x29 (+0xA4), 0x38 (+0xE0) | 35 | nothing | **excluded** `unreachable` |
| 0x27 (+0x9C) | 12 | e_spawnFromTableAndPlaceByAltY from sub_812EB92 / sub_812EBB8 (link-excluded Comm functions) | **excluded** `link` |
| 0x20 (+0x80) | 7 | battle_spawnEStructIfSlotEmpty / battle_spawnEStruct1IfEmpty, only from battle_initBgAndLayers, only from sub_812F2D0 (Comm state 0x30, link-excluded) | **excluded** `link` |
| 0x3A (+0xE8) | 53 | main subsystem 0x0C (cb_8038AD0) | open (C): see below |
| 0x06 (+0x18), 0x07 (+0x1C), 0x08 (+0x20) | 20 | main subsystem 0x18 (battle_initScene table; event scripts byte_80393A4, dword_80394CC) | open: see below |
| 0x37 (+0xDC), 0x41 (+0x104) | 8 | init_eventSceneState (pause submenu 0xC) | open, as in scenario.md |
| 0x0B (+0x2C) | 8 | ow_runEventStepFromStateTable | open, as in section 2 |

- **Subsystem 0x0C is the all-stars screen.** sub_8038A9C enters it only when GetTitleScreenIconCount has every bit of
  0xF6: EVENT_E00, chip library counts of at least 200 standard, 0x27 mega, 5 giga, 0x1D of category 4, and EVENT_370.
  It runs from the ending cutscene (init_resetGameState via sub_8097654); beastsp_r2 and r11 run it and take the other
  branch (call_803D1AC). The other entry, sub_80385F0, is called only by sub_8005D88, whose three callers sub_8088CA0,
  sub_808BEFC and sub_80924D0 have no referrer (no bl, no ROM word). So it needs a save with those stars: not reachable
  by input from a beastsp state, and not proven out of reach for a single player, so not excluded.
- **Subsystem 0x18** is entered by sub_8039570 from sprite_loadTilesDuringFadeOrRun (sub-state 0x58 of cb_8048FD4's
  state 8, the wireless lobby) and from its own sub_8039ECC table. In cb_8048FD4 the sub-states past 8 need
  rfu_checkIdMatch (the adapter id) to reach 0xC; 0x58 is written only by sub_80495B4 (sub-state 0x54), and no
  constant writer of 0x54 was found (written by a script or a computed store, not traced). Left open.

Reproduce:

    grep -n -A60 '^hiveBlockHappensHere_802CEF4:' bn6f/asm/asm03_0.s
    python3 tools/coverage.py target --spare --list build/repro/never.tsv
    python3 tools/never_run_kill.py build/repro/aiact_kill.json build/repro/never.tsv   # 5 + 9 + 15 = 29
    python3 tools/never_run_kill.py build/repro/gui_kill.json build/repro/never.tsv     # 35 + 19 = 54
    python3 tools/gui_spawn_types.py
    grep -n -A14 '^loc_801AFE4:' bn6f/asm/asm00_2.s; grep -n -A8 '^sub_802DD1E:' bn6f/asm/asm03_0.s
    . tools/common.sh; $MGBA_RUN $ORIG_ROM --bios $GBA_BIOS --input tools/traces/battles1.trace --frames 200000 \
      --game-frame-addr $GAME_FRAME_ADDR --until-game-frame 4000 --watch-writes 0x0203F558 16 0 4000 --quiet \
      $(poke_args $ORIG_ROM tools/traces/battles1.trace)

Kill specs (build/repro/aiact_kill.json, gui_kill.json): AIAttackJumptable words (action - 0x10) * 4 for 0x1D, 0x45
(gregar), 0x5C-0x5E (unreachable), 0x4C (gregar); off_804646C words type * 4.


### Row 12 (T4 0x79 chain, 54): one gate, not proven yet (2026-12-05)

sub_80E90FE (spawns T4 0x79) has three callers, the bl sites 0x080106A6 (battle_lowHPTileTrigger_8010660), 0x08010724
(battle_applyInvisibleClear_80106C0) and 0x080107A2 (battleObject_stealChipFromEnemyNavi_8010740); each function returns at its
first test, GetBattleEffects & 8, before the bl. With the three sites killed, `tools/never_run_kill.py` marks all 54 dead (the tool
now lets a mention on a killed site's own line go; before, the bl lines kept sub_80E90FE alive): `echo '{"lowhp": [{"kill_sites":
["0x080106A6", "0x08010724", "0x080107A2"]}]}' > build/repro/lowhp_kill.json && python3 tools/never_run_kill.py
build/repro/lowhp_kill.json build/repro/never.tsv`. Enemy HP does not help (the effect bit is tested before HP; enemy_hp
scenarios, docs/workflows/scenario.md). Not excluded: bit 8 is in all of battleSettingsList1 and in no list-0 record, but the
settings that StartBattle's other callers can pass are not all listed yet (symbols/db battle_lowHPTileTrigger_8010660).

### Battle effect bit 8 (the row 12 chain, 54): proven, `link` (2026-12-05)

Completes "Row 12" above. The 54 hang only on the three bl sites behind `GetBattleEffects & 8`. GetBattleEffects reads
eBattleState.BattleSettings (0x020348BC). Every value that field can hold in a single-player game, by writer:

| writer | value | bit 8 |
|---|---|---|
| initBattleStructsAndVram_80071D4 (the only store; a raw-offset scan of functions that touch BattleState finds no other) | its r0, below | |
| endBattleAndEnterMap_800531C (asm00_1.s:4765) | GameState.CurBattleDataPtr | below |
| battle_runBattleBootState | battleSettingsList0[0] | no |
| loc_80071FE (restart, EVENT_1733) | the same field again | as before |
| battleSettings_802D2B2 (battle_state_tick_8007CA0) | a list-1 record with the opt word of BattleSettings_200AF60 | only runs when the current battle has effect 0x400 |
| ow_postBattleResetState | BattleSettings_200AF60 | link (already excluded) |

- **GameState.CurBattleDataPtr** (6 stores): 0 twice, StartBattle's r0, chooseRandomEncounterMaybe_80aa5e4 and
  battle_tryEncounter_80AA4C0 (encounter records), and S2001c04.OptCurBattleDataPtr. That field is written only with 0
  and, by submenu_subchip_812427C, from S2001c04+0x1C, which only StartBattle writes (its own r0).
- **StartBattle's callers** (6): CutsceneCmd_start_fixed_battle and chatbox_804247C (text FB 03) pass
  battleSettingsList0[script index]; start_battle_809913C passes list0[the cutscene parameter]; the other three pass
  pickBattleSettingsEntry_80AA5F4 (encounter records).
- **Indexes into list 0.** All 269 records lack bit 8 (and 0x400); the first index whose +8 word has bit 8 is 0x111.
  Decoded uses: cs_start_fixed_battle 0x3B-0x8D (25 values), ts_start_fixed_battle 0xC0-0xC2, no raw FB 03 in the text
  sources. The cutscene parameter: byte_80990B8 is started by 222 ms_start_cutscene (params 0x08-0x10C) and by
  ghostNaviCheck_8035274 (1-7), byte_80990DC by 18 ms_start_cutscene (0x3E-0x86) (a scan of every byte offset of the ROM
  for the script address). A byte scan of the ten files holding cutscene scripts finds 0x55 followed by a bit-8 index only
  inside pointers (`4b 55 fd 03 08` = cs_call_native 0x0803FD55, and the like).
- **Encounter records:** 779 (four roots, two halves, 21 or 23 groups, 16 maps each), none with bit 8 or 0x400.
- **List 1** (192, all bit 8, none 0x400) is reached only by getBattleSettingsFromList1 (one literal, off_800A944; no
  other aligned ROM word points at a list-1 record), called by battle_startBattle (link-excluded) and battleSettings_802D2B2.
  0x400 is set only by battleSettings_setFlags_unkSettings, called only by battle_startBattle. BattleSettings_200AF60 is
  written only through its seven literals (copy, set/clear flags, set opt, set background), by those two functions.

So bit 8 needs battle_startBattle, the comm menu's connected session. **Excluded: 54 `link`** (T1 0x4B-0x4D, T3 0xC7,
T4 0x79 and sub_80E90FE). Target: 1,352 -> 1,298 never run, goal 2 at most 1,068.

Reproduce:

    python3 tools/battle_effect8_sources.py --grep     # the tables, the scans and the source greps above
    python3 tools/never_run_kill.py build/repro/lowhp_kill.json build/repro/never.tsv   # 54

Last updated: 2026-12-05 18:58 EST

## Status effects and battle HUD bits (2026-12-05)

Groups off_8109050, off_80F23AC, off_801BF04/off_801BF88/off_801DA6C/off_801DAF0. Before: 1,239 never run (1,375 excluded).
After: **1,201 never run, goal 2 at most 1,055** (38 more `unreachable`). Scenarios that ran the reachable part are in
docs/workflows/scenario.md, "Status-effect chips against viruses".

### HUD flag bits 3, 0x12, 0x16 of eStruct2035280: proven, 24 `unreachable`

off_801BF04[k] runs each frame for bit k of the request word eStruct2035280+0x40, off_801BF88[k] for bit k of the flag
word +0x44; dispatch_801DA48(mask) calls off_801DA6C[k] (which sets +0x44 bit k) and dispatch_801DACC calls off_801DAF0[k].

- The only stores to +0x40 and +0x44 are the four helpers (asm00_2.s, the `str` at lines 27664, 27677, 27690, 27703):
  eStruct2035280_SetRequestBits_801BECC, flagSetBits_eStruct2035280_801BEB8, their clear twins.
- All 109 bl sites of the setters and of dispatch_801DA48 load a constant mask (one passes it in r1:
  battle_runBeastOutIntro_801498E, 0x24080 or 0x4080). No ROM word points at the setters.
- Bit 3 is in a mask only at sprite_queueGfxBatchAndDispatch (already `unreachable`) and inside off_801DA6C[3] itself;
  bit 0x12 only at sub_801EB9C (`unused`) and off_801DA6C[0x12]; bit 0x16 in no mask.

So the bit 3 (8 functions), 0x12 (10) and 0x16 (6) slots of the four tables never run.

### Navi AI 0x17 action 0xA: proven, 9 `unreachable`

off_80F23AC+0x5C = off_81068E8, the action table of AI 0x17. Its only `mov r0, #0xa; bl object_setAttack0` sits in
label-less code at 0x08106BD8 after sub_8106BB8; no bl targets it and no ROM word equals 0x08106BD8/9 (byte scan).

Action 0xE (8 functions) is **open**: it needs ScriptId 8 (sub_810694C reads the bytes 04 04 08 08 of the word
0x08080404 by battle_getAiDifficultyTier_800FE36: version 2/3, or 4 above tier 6). Layouts hold only id 0x185 (version 0),
and battle_computeEnemyEncounterRarity_800EC80 changes virus ids only (its actor-type-1 branch has no label). But the
Virus Battle machine spawns (k - 1) * 6 + 1 (sub_802AC10), 0x187 for k = 66; the bound of k is not known yet.

### Virus AI index 0: proven, 4 `unreachable`

off_8109050[0] = off_8109B74 (actions 8, 9). The enemy table (0x080182C4, 3 bytes per id) gives AI 0 only to id 0. No
type-1 layout entry has id 0, the rarity step only adds, and the Virus Battle machine's ids are 6k+1.

### HeadyA action 0xC: proven, 1 `unreachable`

off_810A9EC+0x30 = sub_810AC34 (push/pop only). HeadyA's code sets CurAction 0xA and 0xB only (ai_startChargeAttack,
sub_810AB40), it uses no chip (object_setAttack0 with a chip), and the shared hit code sets 2-7.

### Open

- Kettle action 0xA (battle_throwObjectByAiAttack, sub_800AAE8 and others): Kettle uses a held chip
  (ai_tryUseSelectedChip); Kettle v2-v4 under paralyze/freeze/bubble chips ran none of it.
- KillrEye action 5 (battle_objectIsOffStoredPanel, ai_killrEyeAttackFinish).
- Cybeast Falzar actions 3, 6, 7: a pile of Thunder, IceSeed, BblStar and BlzrdBal for 9,000 frames ran none.
- HUD bits 5, 0xB, 0xC, 0x10, 0x13-0x15 (gates in symbols/db/battle_dispatchFlaggedUpdates_801BEE0.yaml);
  battle_midRowFlagUpdate (T3 0x72/0x73 panel masks byte_80D2D30); battleObject_applyStatusEffectOnTurnEnd_80139F6
  (a navi hit with an InflictedBugs collision parameter; sub_801469C never ran).

Reproduce:

    python3 tools/coverage.py target --spare --list build/repro/never.tsv
    python3 tools/never_run_kill.py build/repro/status_hud_kill.json build/repro/never.tsv   # 24 + 9 + 4 + 1

build/repro/status_hud_kill.json (git-ignored) is:

    {"hud_bits_3_12_16": [{"kill_words": [["off_801BF04", 12, 16], ["off_801BF88", 12, 16], ["off_801DA6C", 12, 16], ["off_801DAF0", 12, 16], ["off_801BF04", 72, 76], ["off_801BF88", 72, 76], ["off_801DA6C", 72, 76], ["off_801DAF0", 72, 76], ["off_801BF04", 88, 92], ["off_801BF88", 88, 92], ["off_801DA6C", 88, 92], ["off_801DAF0", 88, 92]]}], "ai17_action_0xA": [{"kill_words": [["off_81068E8", 40, 44]]}], "virus_ai0": [{"kill_words": [["off_8109B74", 32, 40]]}], "headya_action_0xC": [{"kill_words": [["off_810A9EC", 48, 52]]}]}

Last updated: 2026-12-05 19:15 EST

## Long-tail battle roots (2026-12-05)

Five proofs, 78 functions (32 `link`, 46 `unreachable`), then what scenarios reached and what is open.

### battle_ai_dispatchQueuedAttacks_8017BC0 sites 0x08017BF2 and 0x08017C06: proven, 18 `link`

The two sites run when AIData Unk48 has 0x1000 (battle_applyHitElementEffect) or 0x2000 (sub_802D926).
SetAIDataUnk0x48Flag gets 0x1000 only at 0x08017C68 (from AIData Unk44 0x4000000; the pool word at 0x08017CB0
shows as `=0x0` in the disassembly but is 0x08000000 in the ROM) and 0x2000 only at 0x08017C86 and 0x0801AFFA (both
from Unk44 0x8000000). Its one computed argument (0x080EB0E8) is calc8DirBitmaskTowardsPoint, at most 0xF.
SetAIData_Unk_44_Flag gets 0x4000000 only in sub_802DCDE and 0x8000000 only in sub_802DD10; its computed arguments
are 1/2, 4/8 and 0x200/0x8000. Both setters are link-only (Proofs 5, action 0x4C).

### battleObject_runAIScript_802DE5C sites 0x0802DE66 and 0x0802DE6C: proven, 14 `link`

Both bl battle_processSelectedChip sit behind TestBattleFlag_0x40. Battle flag 0x40 is set only by battle_setFlags(0x40)
at 0x0802E150 in battle_setBeastLinkFlag_0802E112 (battle_setStateFlags has no caller). That function sets it when byte
0x0200AD04 is nonzero or when battle effect bit 8 (link, proven above) and EVENT_1722 are both set. 0x0200AD04 is
written by clear_e200AD04 (0) and setByte_200AD04_803F4EC, which stores 1 only when battle_getLinkStateCode_803F560
returns 0, i.e. battle_updateLinkState_803DEB4 reports a connected link (its callers: battle_waitLink and 0x0803E9E6).

### off_802CCB4 indexes 2, 0x1F, 0x21, 0x29: proven, 21 `unreachable`

The table is read with index AIAttackVars+3 for action 0x15 (ai_runChipAttackState, and the link-only
battle_aiPlayerUseChipAction_8017AB4). Family 0x15 chips have subfamilies 0, 1, 3-0x1E, 0x20, 0x22-0x26 only. Every
code path that sets action 0x15 from a chip (somethingWriteChipParams_80126E4 in the virus and navi chip users,
useChipRelated_80127C0, sub_802DF34, sub_802DF8C, 0x080EF79A, 0x080EF91A, 0x0802D55C) writes that chip's byte 0xC
to AIAttackVars+3 in the same step; no off_80117D4 handler and no constant setAttack call gives action 0x15.

### off_80EDD54 index 1: proven, 13 `unreachable`

Action 0x38 (airspinAttack_80EDCC0, ai_beastSpAttackStep). The AirSpin chips are family 0x38 subfamily 0. Tier 1 is
stored only by battle_setupAiAttackVars (off_80117D4[0x3A]) and sub_801263A, both already `unreachable`.

### Battle objects no one spawns: proven, 12 `unreachable`

T3 0x2C, 0x2D (T3BattleObjectJumptable +0xB0, +0xB4) and T4 5, 0x4C, 0x8D, 0x8F (T4BattleObjectJumptable +0x14,
+0x130, +0x234, +0x23C). Every bl to object_spawnType1/3/4 has a constant r0 (no computed spawn), and none is one of
these ids (tools/never_run_roots.py SPAWN_INFO). T4 0x47 (sub_80E5B5E) has a spawner (battle_spawnType4Obj71) and stays.

### Reached by scenarios

- scn_pa_r9_2 (ProtoMan, beastsp_r9): TimeBom and Fanfare/Timpani/Silence, 28. Against Cybeast Falzar the panel
  ahead never passed object_checkPanelParameters.
- scn_pa_r9_3: Guardian and SumnBlk with chip_use `approach` (MegaMan steps to his front or back column first), 18.
- scn_bo_r9_1: BeastOut chip 0x13F selected, custom screen state 0x44 (off_8026AA4 index 0x11), 10. MegaMan does not
  beast out from it (Transformation 0x0203CE2C stays 0), so jt_8026584 (beast lock-on chips) stays open.
- scn_vm_pc: Virus Battle machine, START in the fight (off_8008508 index 6), 1.

### Open

- off_80EC3F0 (24): queued action 0x1C (sites 0x08017C24/50/6E/8C) sets the action without writing the tier, so a stale
  tier can reach indexes 6, 9, 0xB, 0x10, 0x11.
- battleObject_dispatchActionHandler_801B394 (19): Flag2 0xC00/0x3000 come from the status tables at 0x080209EC; not
  proven unless every status low nibble stays at most 5.
- off_8008038 (17): needs the off_80073A0 entity kinds 4-7 proof, including player-built entity lists.
- jt_8026584 (11, beast form), off_80E2CFC (11) and off_80BA784 (15) (an enemy on a stolen player panel),
  off_80BDD34 (CrosOver placement), off_80BE854, off_80C7284, the no-static-root group.

Reproduce:

    python3 tools/coverage.py target --spare --list build/repro/never.tsv
    python3 tools/never_run_kill.py build/repro/lt_kill.json build/repro/never.tsv   # 18 + 14 + 21 + 13 + 12

build/repro/lt_kill.json (git-ignored) is:

    {"aiqueue_link": [{"kill_sites": ["0x08017BF2", "0x08017C06"]}], "beastlink": [{"kill_sites": ["0x0802DE66", "0x0802DE6C"]}], "chip15_tiers": [{"kill_words": [["off_802CCB4", 8, 12], ["off_802CCB4", 124, 128], ["off_802CCB4", 132, 136], ["off_802CCB4", 164, 168]]}], "airspin_tier1": [{"kill_words": [["off_80EDD54", 4, 8]]}], "nospawn": [{"kill_words": [["T3BattleObjectJumptable", 176, 184], ["T4BattleObjectJumptable", 20, 24], ["T4BattleObjectJumptable", 304, 308], ["T4BattleObjectJumptable", 564, 568], ["T4BattleObjectJumptable", 572, 576]]}]}

Last updated: 2026-12-05 19:40 EST

## Wireless lobby, AI 0x17 action 0xE, HUD bits (2026-12-05)

Before: 1,073 never run, goal 2 at most 1,029. These 55 exclusions (8 `unreachable`, 47 `link`) alone give 1,018; with the
scenario maps added in the meantime: **992 never run, goal 2 at most 1,011 (met)**. `python3 tools/coverage.py target --spare`. Listings: `tools/never_run_gates.py` (ai17, lobby, hud).

### AI 0x17 action 0xE: proven, 8 `unreachable`

off_81068E8+0x38 (ai_dispatchAttackTickByHitElement and its table). The only `mov r0, #0xe; bl object_setAttack0` of
AI 0x17's code is sub_8106CAC, called only from sub_81069B4 = script 8 (off_8106940). The only ScriptId store in AI
0x17's code (0x08106924-0x08107C68) is sub_810694C: ScriptId = bytes 04 04 08 08 of the word off_8106960, indexed by
battle_getAiDifficultyTier_800FE36 (the version, or 0/1/2 by tier for version 4). So it needs id 0x187 or 0x188
(versions 2, 3) or 0x189 at tier 7+; 0x18A would read past the word (0x50, 0xB5). No chip has family 0xE (ChipDataArr).

Every way an enemy id reaches battle_spawnEnemyObject_800768C / battle_spawnEnemyObject:
- spawnEnemy_80073E2, from BattleSettings.EnemySetupArrPtr (battle_SpawnEnemyObjects_8007358). The settings a
  single-player battle runs with are list-0 records and encounter records (section "Battle effect bit 8"). Their
  type-1 entries hold 0x185 once (list0[0x79], version 0) and 0x186-0x18A never. battle_computeEnemyEncounterRarity_800EC80
  changes virus ids only (its navi branch has no label).
- battle_spawnEnemyDecompressSprite from sub_802AC10 (the Virus Battle machine): id (k - 1) * 6 + 1, k = byte +7 of
  eS20364C0, written only by ow_bg2WipeTransitionStep and battle_panelTargetCursorUpdate from unk_2031000[pick]. That
  list is filled only by getEventFlagList with flag - 0x196 for flags 0x197-0x1B4 (k = 1..0x1E) or 0xFFFF, and
  battlePickTwoGridItems refuses 0xFFFF cells (cursor clamped to the 27 entries by menu_adjustCursorOrValue_811F7F8).
  So ids 1..0xAF.

### GUI sprite types 0x06, 0x07, 0x08 (off_804646C): proven, 20 `link`

- Type 0x06 is spawned only by battle_initScene (off_80399E8, state 0xC of main subsystem 0x18); types 0x07, 0x08
  only by the event scripts byte_80393A4 / dword_80394CC, run by battle_stepEventScript and sub_803993A, whose
  referrers (object_selectFadeToState8, sub_80398B0, init_resetGfxAndBranchState) sit in the state tables of
  cb_80395A4 (subsystem 0x18). `tools/gui_spawn_types.py`, section "Proofs" 4.
- MainJumptableIndex gets 0x18 only in sub_8039570 / loc_8039578 (every constant store of the index listed by
  `grep -n -A3 'oToolkit_MainJumptableIndexPtr\]' bn6f/asm/*.s`). Their callers: load_game_802F756 title choice 2
  (dead, startScreen_TstZero), five functions inside subsystem 0x18 (sub_8039ECC's table, t1_deferToState1c,
  sub_803A086), and sprite_loadTilesDuringFadeOrRun = sub-state 0x58 of cb_8048FD4 state 8 (off_8049098).
- eS200A290+1 (that sub-state) is written with 0x58 only by sub_80495B4 (sub-state 0x54). 0x54 is written only by
  rfu_dispatchRequest and sub_80496B4 (dword_80496EC: 0, 0x4C, 0x54), called from sub-states 0x34, 0x38, 0x54, 0x5C,
  0x64, and by sub_804964C (no referrer). `tools/never_run_gates.py lobby` lists each sub-state's stores (bl and
  table callees that keep r5 included): from sub-state 0 the lobby goes 4, 8, then 0xC only when rfu_checkIdMatch reads
  the adapter id (rfu_idMatchAdvanceState), else 0x10, 0x14, which leaves state 8 (byte 0 = 4, byte 1 = 0).
- Byte 0 = 8 is stored only with byte 1 = 0 (sub_804900C here, chatbox_initNewScreen_8049E28 in subsystem 0x4C).
  The struct is shared with subsystems 0x18 and 0x4C, which zero it on entry (sub_8039570, sub_8049DDC); 0x4C writes
  byte 1 only with 0..0x20 and leaves through state 4 (byte 1 = 0). cb_8048FD4 runs as subsystem 0x30 (entered only
  by initSaveStateBlock_8048F9C, which zeroes the struct) or from sub_812A134 / object_tickChipCursorSprite
  (link-excluded) and t4_tickSubsystemE290 (after e_setupE5rbSceneAfterFade, which zeroes it). The only other
  literals of eS200A290 are helpers that store other fields, CopyBytes sources and unreferenced pool words.

### Battle HUD bits 5, 0xB, 0xC, 0x13, 0x14, 0x15: proven, 27 `link`

Slot k of off_801BF04 / off_801BF88 / off_801DA6C / off_801DAF0 runs only after a request of bit k (gate in section
"Status effects and battle HUD bits"; dispatch_801DACC only calls slots whose +0x44 bit is set). The requesting call
sites outside the four tables themselves (`tools/never_run_gates.py hud 5 0xB 0xC 0x13 0x14 0x15`):

| bit | requester | why it never runs for a single player |
|---|---|---|
| 5 (6) | battle_customGauge_EndTurn_8027D78, battle_customGaugeResetGfxAndRequest | both need GetBattleMode = 1; the only mode-1 record is battleSettingsList0[0], loaded only by battle_runBattleBootState (subsystem 0x18, above); no encounter record has mode 1; list-0 indexes from scripts and start_battle_809913C are never 0 |
| 0xB (4) | req_sendTextScriptGfx800 from sub_800AB7C | its four call sites (0x080080FA, 0x0800858A, 0x080089F4, 0x08008E04) need battle_IsBattleEnding_800A97A, which needs battle effect bit 8 |
| 0xC (5) | battle_setHudVariant | its one call (0x08026DE8) is behind GetBattleEffects & 8 |
| 0x13-0x15 (12) | sub_802E790, battle_hudDrawTextScript, battle_processSelectedChip (all link-excluded); code at 0x0801EC00 after sub_801EBDE's pool (no label, no ROM word, no branch); pwrAtkRelated_readsFromJoypad_8012FC8 at 0x08013036 | the last needs battle_testFlag0x40_800A8F8 = battle flag 0x40 (link, "Long-tail battle roots") |

battle_runBeastOutIntro_801498E passes 0x24080 or 0x4080 (bits 7, 0xE, 0x11). Bit 0x10 stays open: its requester
submenu_refreshChipListLine runs when a chip user's alliance differs from PlayerSide and the chip id is not 0
(ai_useChipAttack, ai_beginAttack, playerAI_sub_80F0354), which an enemy using a chip could do.

Reproduce:

    python3 tools/never_run_gates.py ai17; python3 tools/never_run_gates.py lobby
    python3 tools/never_run_gates.py hud 5 0xB 0xC 0x13 0x14 0x15
    python3 tools/never_run_kill.py build/repro/gates_kill.json build/repro/never.tsv   # before the exclusions: 8 + 20 + 6 + 4 + 5 + 12

build/repro/gates_kill.json (git-ignored) is:

    {"ai17_action_0xE": [{"kill_words": [["off_81068E8", 56, 60]]}], "gui_types_6_7_8": [{"kill_words": [["off_804646C", 24, 36]]}], "hud_bit5": [{"kill_words": [["off_801BF04", 20, 24], ["off_801BF88", 20, 24], ["off_801DA6C", 20, 24], ["off_801DAF0", 20, 24]], "kill_sites": ["0x08027DC8"]}], "hud_bitB": [{"kill_words": [["off_801BF04", 44, 48], ["off_801BF88", 44, 48], ["off_801DA6C", 44, 48], ["off_801DAF0", 44, 48]], "kill_sites": ["0x080080FA", "0x0800858A", "0x080089F4", "0x08008E04"]}], "hud_bitC": [{"kill_words": [["off_801BF04", 48, 52], ["off_801BF88", 48, 52], ["off_801DA6C", 48, 52], ["off_801DAF0", 48, 52]], "kill_sites": ["0x08026DE8"]}], "hud_bits_13_14_15": [{"kill_words": [["off_801BF04", 76, 88], ["off_801BF88", 76, 88], ["off_801DA6C", 76, 88], ["off_801DAF0", 76, 88]], "kill_sites": ["0x08013036"]}]}

### Open

- GUI types 0x0B (shop list entries of kind 0 or 3+, ow_runEventStepFromStateTable), 0x37, 0x41 (pause submenu 0xC):
  likely input; not tried.
- off_803EAF8 +4 (11): eStruct200BC30 mode 1 is set by input (WRLS ADPT, first option), but sub_803EAE4 runs from
  submenu_waitCancelButton only in mode 0 (sub_8129F04 dispatches modes 1, 2 to sub_8129FE0); its other 21 callers are
  link-excluded, Comm states 0x10/0x1C, or submenu_linkResultHandler behind rfu_initOrRestartSession's RFU status 0x10.
  That last flag is not traced yet.
- off_80EC3F0 (24): the queued action 0x1C (Unk44 0x4000 / 0x40) runs sub_80EC39C with a stale tier if the pause ends
  before battle_runBeastTransformationAction_8014A38 / ai_dispatchHitElementHandler clear the action; not settled.
- battleObject_dispatchActionHandler_801B394 (19): Flag2 0x400/0x800 come only from the status tables (StatusEffectFinal
  0x5E, 0x68, 0x6B give 0x32FFFF/0xC8FFFF; high nibble 7+ reads a non-ROM pointer) and sub_800F6AC (no referrer);
  Flag1 0x04000000 only from sub_801802C inside the group. StatusEffectFinal comes from r7 byte 1 of every
  object_spawnCollisionRegion call: not enumerated.
- off_8008038 +0x14/+0x18 (17): phase mode 7 needs BattleOverConditionFlag, set by sub_800AB7C (link) and
  battle_endBattleForAlliance (callers not traced).
- reloadCurNaviBaseStats_8120df0 (13), battle_midRowFlagUpdate (12), battleObject_applyStatusEffectOnTurnEnd_80139F6
  (13): not started.

Last updated: 2026-12-05 23:24 EST

## Single-player groups reached by scenarios, second pass (2026-12-05)

- off_80E2CFC (11) and off_80BA784 (15): GrabBnsh/GrabRvng (T4 0x22) and JudgeMan (T1 0xF) act only on MegaMan's panels
  the enemy holds. No fought enemy takes one; ColorPt/DblPoint (T4 0x50 -> T4 0x51, object_phaseStealPanels) give MegaMan's
  front column to the enemy. scn_pg_r9_1: 26 (both groups whole).
- battle_getScaledAbsYVelocity (18): the SumnBlk block (T1 0x32) spawns only over a panel with none of 0xF800010 set;
  scn_sb_r11_1 (Cybeast Falzar, MegaMan in his front column, the panel ahead a hole): 19.
- off_80BDD34 (10): CrosOver's second object needs a free panel behind an enemy in MegaMan's row (a virus fight);
  scn_co_r11_own: 13.
- jt_8026584 (11): lock-on jumps run only in a beast form (Transformation 0xB-0x18); scn_bl_tom: indexes 9, 0xD, 0x10, 0x12 (4).

Leads not acted on (static reading, not verified):
- "(no static root)" (15): every one is in a dead closure (tops sub_807A9FE, cutscenescript_808A78A, the label-less spawner of
  t3_0xcd_80DF0A4, the code after sub_8106BB8, sub_809A520 -> sub_813D48C.., dead_813D690 -> off_813D6C0); a proof per top is
  still needed before `unreachable` lines.
- off_80073A0 kinds 4-7 appear in no battle record (list0, list1, the 779 encounter records); kind 9 (Guardian) only in list1
  records 84, 85, 180, 181 (link).
- off_8008508 (11, Virus Battle machine): +0x10 and +0x8's sub_80086F8/sub_8008716 have no writer of their state; +0x14 needs a
  full custom gauge (about 1,260 active frames) and +0x8 a win.
- off_8026AA4 state 0xC is overwritten by custMenuPressOK_8028D3A right after SELECT; state 0x40 needs sub_8120B54 (link table).
- JumpTable811F7A0 0xC (19): submenu 0x30 is also set by chatbox_commitAndResetText (key item menu, an entry whose
  eTextScript201BF00 byte is 0x40, checkTextScriptEnd_8128BF0); which key item that is was not found.
- Falzar (AI 0x15) actions 3/6/7: action 3 needs a flinching hit without SUPERARMOR/ANGER (0x220000), 6 freeze, 7 bubble;
  Falzar's ObjectFlags1 not read yet.

Last updated: 2026-12-05 23:45 EST

## No static root, entity kinds (2026-12-06)

Two of the open groups of "Single-player groups reached by scenarios, second pass": 26 excluded (25 `unreachable`, 1 `link`).
`tools/rom_refs.py ADDR...` scans the whole ROM, data included, at every 2-byte offset for a word ADDR or ADDR|1, a bl, b or
b<cond> to ADDR and a pc-relative ldr of ADDR; it is the "no reference" check below.

### "(no static root)": 13 of 15 proven `unreachable`, 2 reachable

| functions | the dead top | why nothing reaches it |
|---|---|---|
| bg_decompressAndQueueTiles | sub_807A9FE (maps/SkyACDCArea/loader.s), bl at 0x0807AA2A | a copy of SkyACDCArea_LoadBGAnim: no reference to 0x0807A9FE; the previous function ends in pop {pc}; the area loader table in asm03_1_0.s lists SkyACDCArea_LoadBGAnim |
| sub_80BFF28 | its only "word" 0x080BFF29 at 0x0808A7AD | the bytes `29 ff 0b 08` are cs_set_event_flag byte1=0xFF EVENT_80B inside cutscenescript_808A78A |
| t3_0xcd_80DF0A4, spawn_battleObject, object_postHitHandle | the only T3 0xCD spawn, 0x080DF166, in label-less code at 0x080DF160 | it follows object_postHitHandle's pop {pc}; no reference to 0x080DF160; no computed spawn (every object_spawnType1/3/4 bl has a constant r0, tools/never_run_roots.py SPAWN_INFO) |
| sub_8106AA8, sub_8106ABC, sub_8107914 | the label-less code at 0x08106BD8 (AI 0x17 action 0xA proof) | bl at 0x08106BEE, 0x08106BF4 and the ldr of off_8106DDC at 0x08106BEA are its only references; no reference to 0x08106BD8 |
| sub_813D568, sub_813D598 | off_813D4D4[1], [2] | sub_813D48C indexes it with byte_813D500[GetRNG & 0xF], 16 zero bytes in ROM; off_813D4D4 is loaded only at 0x0813D4C4 |
| sub_813D6DC, get_tableEntryNibbleWord, sub_813D714 | dead_813D690 (ldr of off_813D6C0 at 0x0813D694) | no reference to 0x0813D690 or 0x0813D6C0; it follows dead_813D680's pop {pc} and pool word |

**Reachable, not excluded:** sub_813D48C and sub_813D510 are the Bug Frag trader. byte_8099EA0 (the chip trader script,
cutscene_runTriggeredOverworldCutscene_8034DB0) jumps to cutscenescript_8099F44 when the trader kind (sub_809A284, table
byte_809A2AC) is 0x32, which only map 0x91/0x00 (Seaside Area 1) has; it falls through byte_8099F75 into cutscenescript_8099F7A,
whose `4b 21 a5 09 08` calls sub_809A520 -> sub_813D48C, then off_813D4D4[0] = sub_813D510 when the player has the frags.
No route talks to that trader (e_playPetEffectStoreBugFragsAndSetFlag ran only at beastsp_r8/r9's regular trader). A
scenario needs a route standing in Seaside Area 1 (input only); a recording is the cheaper source.

### Battle entity kinds 4-7 and 9 (off_80073A0): 12 `unreachable`, 1 `link`

- off_80073A0 is loaded only by SpawnBattleObjectUsingBattleEntityConfig_8007368 (ldr at 0x08007378); its kind 4-7 and 9
  handlers are referenced only by the table (`tools/rom_refs.py 0x080073A0 0x0800739C 0x080074C4 0x080074C6 0x080074C8 0x080074DE 0x0800751C`).
- SpawnBattleObjectUsingBattleEntityConfig_8007368 has one caller, battle_SpawnEnemyObjects_8007358 (bl at 0x0800735E), which
  passes eBattleState.BattleSettings->EnemySetupArrPtr (+0xC).
- Every value eBattleState.BattleSettings can hold is listed in "Battle effect bit 8" (tools/battle_effect8_sources.py): list-0
  records (indexes 0..0x10C, all within the 269), encounter records (779), list 1 (192, link) and BattleSettings_200AF60 (link).
- `python3 tools/battle_entity_kinds.py` walks every record's entity list (4-byte entries to `byte & 0xF0 == 0xF0`): list 0
  holds kinds 0, 1, 3, 0xA; the encounter records 0, 1, 2, 3, 8, 0xA; list 1 kinds 0, 3, 8, 9 (kind 9 Guardian in records 84,
  85, 180, 181). Every EnemySetupArrPtr points into the ROM, so no entity list is built at run time.

So kinds 4-7 never spawn: nullsub_40, nullsub_41, sub_80074C8 (and sub_80E5368), sub_80074DE (and the T3 0x9C object it spawns
through sub_80D8D5A, with battle_endBattleForAlliance), 12 `unreachable`; spawnGuardian_800751C is `link`.

Reproduce:

    python3 tools/coverage.py target --spare --list build/repro/never.tsv
    python3 tools/never_run_kill.py build/repro/w4p_noroot_kill.json build/repro/never.tsv   # 1 + 1 + 3 + 3 + 2 + 3
    python3 tools/never_run_kill.py build/repro/w4p_kinds_kill.json build/repro/never.tsv    # 12 + 1

build/repro/w4p_noroot_kill.json (git-ignored) is:

    {"skyacdc_sub_807A9FE": [{"kill_nodes": ["sub_807A9FE"]}], "cutscene_bytes_80BFF28": [{"kill_words": [["cutscenescript_808A78A", 35, 39]]}], "t3_0xcd_labelless_spawner": [{"kill_sites": ["0x080DF166"]}], "ai17_labelless_8106BD8": [{"kill_nodes": ["sub_8106AA8", "sub_8106ABC"], "kill_words": [["off_8106DDC", 0, 4]]}], "bugfrag_tier_table_zero": [{"kill_words": [["off_813D4D4", 4, 12]]}], "dead_813D690": [{"kill_nodes": ["dead_813D690", "off_813D6C0"]}]}

build/repro/w4p_kinds_kill.json (git-ignored) is:

    {"kinds_4_7": [{"kill_words": [["off_80073A0", 16, 32]]}], "kind_9_guardian": [{"kill_words": [["off_80073A0", 36, 40]]}]}

Last updated: 2026-12-06 10:34 EST

## RFU session modes (off_803EAF8, 2026-12-06)

Closes the open off_803EAF8 thread of "Wireless lobby, AI 0x17 action 0xE, HUD bits": 11 excluded (10 `link`, 1 `unreachable`).

- **The mode byte** eStruct200BC30+0 selects off_803EAF8[mode] in sub_803EAE4 (0 sub_803EB04, 4 sub_803EB14, 8 sub_803EB60).
  Its writers: eStruct200BC30_setJumpOffset00 (bl sites: battle_submenuInputUpdate_812933C stores 0, menu_yesNoPromptUpdate 4
  or 8 by the chosen option, rfu_stopOrFadeScene the value it read before clearing, load_game_802F756 0xC) and the zero fills
  clearStruct200BC30_803EBAC / resetAndInitStruct200BC30_803EBC8 (sub_803EBB8 zeroes from +2). The six aligned ROM words
  0x0200BC30 are loaded by these accessors, by eStruct200BC30_runStep and e_dispatchStateHandler (read +5, and their
  handlers 0x0803EC1C-0x0803F000 store nothing at [r5]), sub_803EA78 (reads +0), 0x0803EF4A (+0xD), 0x08129282 (+0xC) and
  rfu_endConnection (+0xE); eStruct200BC30_getRef's 13 callers read +0xE or store +0xE.
- **Modes 4 and 8 are set by input** (Comm > the adapter question), so the proof is about the callers. `tools/rom_refs.py
  0x0803EAE4` lists 63 bl sites in 63 functions: 50 are already excluded `link` (under Comm
  states 0x10-0x48); submenu_waitCancelButton runs only through sub_8129F28 = off_8129F1C[0], which sub_8129F04 picks only in mode 0
  (modes 4 and 8 go to sub_8129FE0, which does not call it); battle_tutorialStepCheckChipSelection is Comm state 0x10 and
  the ten asm36 callers sit in off_8130938 under battle_updateFrame = Comm state 0x1C (both after a made connection, the
  existing `link` exclusion of states 0x10-0x48); sub_81291D8 is called only from sub_80494D6 = sub-state 0x48 of the
  wireless lobby (off_8049098), which nothing stores (`tools/never_run_gates.py lobby`); submenu_linkResultHandler hangs only
  under sub_8131F20, which has no reference (`tools/rom_refs.py 0x08131F20`).
- **Mode 0xC** is stored only by load_game_802F756's title choice 2, dead (startScreen_TstZero returns 0, section "GUI sprite
  types 0x1E..."), so battleObject_checkTerminateFlagAndDispatch_8020140 never passes its `cmp r0, #0xc` (sites 0x08020152,
  0x08020156).

The RFU library helpers below off_803EAF8+4/+8 call each other through switch tables inside the functions, so the
all-referrers-dead rule of tools/never_run_kill.py keeps them alive; its new `--reach` option marks a node dead when run
functions reach it through the referrer graph but no longer once the killed edges are removed (nodes that no run
function reaches even without the kills are left out: they have no static root and need their own proof).
Excluded: t1SetFlags, rfu_setEntryFlagBit, t1StepSequence, sub_813D804, sub_813D838, sub_813D848, sub_813D87C, sub_813D88C,
sub_813D8AC, sub_813D91C (`link`), sub_813D66C (`unreachable`). rfu_clearConnFlag stays: words inside ChipDataArr and NPC
scripts equal its address.

Reproduce:

    python3 tools/never_run_kill.py --reach build/repro/w4p_rfu_kill.json build/repro/never.tsv   # group "both": 11

build/repro/w4p_rfu_kill.json (git-ignored) is:

    {"rfu_modes_4_8": [{"kill_words": [["off_803EAF8", 4, 12]]}], "mode_0xC": [{"kill_sites": ["0x08020152", "0x08020156"]}], "both": [{"kill_words": [["off_803EAF8", 4, 12]], "kill_sites": ["0x08020152", "0x08020156"]}]}

Last updated: 2026-12-06 10:44 EST

## Battle setting gates (2026-12-06)

Five never-taken call sites whose gate is a battle setting only a link battle has: 10 `link`.

| site | gate | why only a link battle |
|---|---|---|
| 0x08007CCC, 0x08007CE4 (battle_state_tick_8007CA0: battle_comparePhaseToCustCharge, battleSettings_802D2B2) | GetBattleEffects & 0x400 | no list-0, list-1 or encounter record has 0x400 (`tools/battle_effect8_sources.py`); only battleSettings_setFlags_unkSettings sets it (bl at 0x0812B788 in battle_startBattle, link-excluded), on BattleSettings_200AF60 |
| 0x08008168 (battle_updateMainFlow_80080D2: sub_800A244) | battle_testFlag0x40_800A8F8 | battle flag 0x40 (link, "Long-tail battle roots") |
| 0x0800B1CC (battle_initBattleStateBuffer_800B144: sub_80134C8) | GetBattleMode = 1 | only battleSettingsList0[0], loaded only by battle_runBattleBootState in subsystem 0x18 (link, "Wireless lobby ... HUD bits", bit 5) |
| 0x0800B1F2 (the same: GetNaviStats203CCE0Addr) | GetBattleEffects & 0x200000 | only in list-1 records (96 of 192); not in list 0 or the encounter records (nothing excluded from it: GetNaviStats203CCE0Addr has other callers) |

Excluded: sub_800A244, sub_800A29A, sub_80134C8, battleSettings_802D2B2 and the BattleSettings_200AF60 / list-1 helpers only
it calls (getBattleSettingsFromList1, getBattleSettings_200AF60, copyBattleSettingsTo_200AF60, battleSettings_getUnkOptSettings,
battleSettings_setUnkOptSettings, battleSettings_setBackground). `tools/rom_refs.py 0x0800A244 0x080134C8 0x0802D2B2 0x0802D28C`
shows each has the one bl.

Reproduce:

    python3 tools/never_run_kill.py --reach build/repro/w4p_eff400_kill.json build/repro/never.tsv   # 10

build/repro/w4p_eff400_kill.json (git-ignored) is:

    {"link_gates": [{"kill_sites": ["0x08007CCC", "0x08007CE4", "0x08008168", "0x0800B1CC", "0x0800B1F2"]}]}

Last updated: 2026-12-06 10:53 EST

## Single-player battle groups, third pass (scn_w4b_, 2026-12-06)

Before: 852 never run with the first scn_w4b_ maps (956 at the start of the pass). After the 13 kept scenarios below and the
6 exclusions: **764 never run, goal 3 at most 741** (11:46) (`python3 tools/coverage.py target --spare`; other agents' work included).

### AI 0x17 script 8: proven, 6 `unreachable`

Extends "AI 0x17 action 0xE: proven" (same gate, one level up): sub_81069B4 is off_8106940+8 (its only mention:
`grep -n 'sub_81069B4' bn6f/asm/*.s`); sub_8106CAC is called only from it (bl in loc_81069EE); sub_8106B7C,
aiAttack_rollAttackBoost2 and sub_8106BA4 are called only from sub_8106CAC; sub_8107994 is mentioned only by the
literal off_8106DE8 that sub_8106CAC loads. ScriptId 8 needs enemy 0x187/0x188, or 0x189 at tier 7+, which no
single-player battle spawns (that section lists every spawn path).

    python3 tools/coverage.py target --spare --list build/repro/never.tsv
    python3 tools/never_run_kill.py build/repro/w4b_kill.json build/repro/never.tsv     # 6 (before the exclusion)

build/repro/w4b_kill.json (git-ignored) is:

    {"ai17_script8": [{"kill_words": [["off_8106940", 8, 12]]}]}

### Reached by scenarios

Program Advances and navi chips against ProtoMan (beastsp_r9) reach what Cybeast Falzar's panels block: c122 19
(MstrCros idx 6, DeltaRay battle_stepAppearOnPanel group), r9_tier 14 (object_destroyProcState, off_80CD62C, off_80D9E88),
c121 10 (CircusMan off_80BA3EC), c111 4, c114 3, c113 2; r9_bomb 4 (sub_80C5D84 Param1 2, symbols/db sub_80C5D84);
beast A charge bxa_tengu 4 (action 0x3D), bxa_tom 4 (0x4E), bxa_dustf3 1; DustMan's charged shot r2_dust_b 4
(PlayerObjectAIAttackJumptables row 0xA); r2_m7_idle 1 (battle_updateLoseSequence); r11_erase 1. docs/workflows/scenario.md.

### Open

- PlayerObjectAIAttackJumptables rows 8/9 (TenguMan, GroundMan, 41): beastsp_r2 plays GroundMan at game frames
  372842-388378 and TenguMan at 689127-696423, but no random battle starts there (battle_tryEncounter_80AA4C0 is
  entered 2,760 / 924 times, never past the roll), so there is no trigger frame for an encounter poke. Needs a recording
  that walks in those segments until a random battle, then charged B, B+LEFT and a navi chip (A).
- off_800896C +0x14 / off_8008D7C (modes 7 and 9): the mode-7 Tuby battle keeps the custom gauge at 0x3B00 (no fill);
  the mode-9 Mettaur battle idle 6,000 frames (scn_w4b_r2_m9_idle) added nothing. +0x10, +0x18 have no single-player state writer found.
- off_8008508 (Virus Battle machine) +0x8 / +0x14: the machine record poked at beastsp_r11's trigger 54928 with the
  scn_vm_1 recipe (A every 40, or idle) added nothing.
- off_80BE854 idx 4 (MstrCros, 11): only list byte_80BE91C (NaviStats byte 0x20 = 0) gives it; byte 0x20's writers
  (`tools/navistats_writes.py` with WANT = {0x20}) are init 1 and bulk copies; who copies a 0 was not settled, so not excluded.
- DustCross beast A charge (off_80117D4 0x1D, 11): needs a null-element chip in hand at the charge's end; two seeds and a pile of 30 Cannon (scn_w4b_bxa_dustn) missed.
- Not reached with the scenarios tried: off_80C7284 (ElecMan's field object pushed: scn_w4b_r11_elec, 0), off_80FC314
  (ProtoMan below half HP, enemy_hp poke: 0), off_80C2BF8 rest (DeltaRay A timing), Falzar actions 3/6/7 (not tried).
- battle_beginTurnResetObject "site 0x08013CA8": the word there is the literal 0x08000000 (object_clearFlag's mask), not
  a code pointer; its 9 functions hang off the ROM start in the referrer graph, a tool artifact to fix in never_run_roots.

Last updated: 2026-12-06 11:46 EST

## Custom screen state 0x40 (off_8026AA4, 2026-12-06)

6 `link`: battleObject_chipSelectUpdate and the five functions only it reaches (sub_8027574, startFadeStep, sub_802759E,
state_waitFadeEndThenAdvance, sub_802A0C8).

- **The one writer.** The state byte is eS20364C0+1 (oS20364C0_JumpOffset01). Its named stores
  (`grep -n "JumpOffset01\]" bn6f/asm/*.s | grep str`) write 0x2C, 4, 0x40, 0x4C, 0xC, 0x18, 0x1C, 8, 0x48, 0x28 and 8; 0x40
  only in custMenuUpdateWaitSelectionState_8026CCC. The raw `strb rX, [r5,#1]` stores of asm03_0.s write constants other than
  0x40, or copy the saved state back from +0xB or +0xD. +0xB and +0xD hold constants (0x20, 0x10, 0x14, 0x1E, 4) or a copy
  of +1. The other +0xD store (0x0802A8xx, sub_802A8A4) has r5 = the battle state, not eS20364C0. No function that loads the
  eS20364C0 literal stores to +1 through it.
- **Its gate.** It stores 0x40 only when battleObject_computePuppeteerSwitchElement_802A220 returns something other than
  0xFF. That needs sub_8120B54 to return something other than 0xFF. When byte 0x0200AD04 is 0 (notZero_eByte200AD04),
  sub_8120B54 returns dword_8120BE0 = 0xFF. That byte is nonzero only with a live link
  ("battleObject_runAIScript_802DE5C sites 0x0802DE66 and 0x0802DE6C").

Reproduce:

    python3 tools/never_run_kill.py --reach build/repro/w4p_cust40_kill.json build/repro/never.tsv   # 6

build/repro/w4p_cust40_kill.json (git-ignored) is `{"cust_state_0x40": [{"kill_words": [["off_8026AA4", 64, 68]]}]}`.

Last updated: 2026-12-06 11:20 EST

## Open after the w4p pass (2026-12-06): what each still needs

Nothing excluded here; each line says which path the reading could not close.

- **off_80EC3F0 (24, action 0x1C = AIAttackJumptable index 0xC, sub_80EC39C, tier = AIAttackVars+3).** Chip paths are closed:
  somethingWriteChipParams_80126E4 writes byte 0xB (action) and byte 0xC (tier) of the same chip, and the family-0x1C chips
  have tiers 0, 1, 3-5, 8, 0xA, 0xC-0xF, 0x13, 0x15 and 0x16 only. The off_80117D4 handlers that return 0x1C set tiers 0x14,
  8, 1, 2 and 0x14; ai_attackResetVars sets 9 but is already excluded. Not closed: battle_ai_dispatchQueuedAttacks_8017BC0
  sets action 0x1C at 0x08017C24 (ran in 35 routes) and 0x08017C50 (6 routes) without writing the tier. Those runs use
  whatever tier the previous attack left. Indexes 6, 9, 0xB, 0x10 and 0x11 never ran there, but no proof shows the stale
  tier cannot be one of them.
- **battleObject_dispatchActionHandler_801B394 (19).** Its sites need ObjectFlags2 & 0xC00 or & 0x3000, or ObjectFlags1 &
  0x04000000 or & 0x30000000. Constant setters, from `flagargs.py`-style r0 resolution at every bl object_setFlag1/2:
  - Flags1 0x04000000 is set only by sub_801802C, which is inside the group.
  - Flags1 0x10000000 and 0x20000000 are set only by object_startErase, also inside the group.
  - Flags2 0x400 and 0x800 come from sub_800F6AC (no referrer) and from the status-effect table entries that
    off_80209EC reads past the end of its rows: 0x5E, 0x68 and 0x6B (flags 0x32FFFF and 0xC8FFFF).

  Open: every StatusEffectBase/StatusEffectFinal writer has to be ruled out. object_setCollisionStatusEffect1 has
  14 unresolved callers, and the object_spawnCollisionRegion status byte has not been enumerated.
- **off_8008038 (17), phase mode 7.** BattleOverConditionFlag (BattleState+0xB) has two named writers: sub_800AB7C (link)
  and battle_endBattleForAlliance (excluded). The 82 register-offset stores that might hit BattleState have not all been
  checked.
- **reloadCurNaviBaseStats_8120df0 (13).** The only immediate setter of EVENT_163 is in asm28_0.s:5226 (link,
  pet_confirmNaviSelect). Not checked: 66 SetEventFlag calls with a computed flag and the flag-set opcodes of cutscene, NPC,
  map and text scripts.
- **battle_midRowFlagUpdate (12).** The group is the Snake chip (0x86, family 0x15/0xC): T4 0x45, then T3 0x72; its
  sub_80D2CBE must find a panel. scn_c11_4 used Snake in the Cybeast Falzar field and sub_80D2CBE found none.
  scn_w4p_snake1 (virus field, 30 Snake L) never used the chip (useChipRelated_80127C0 did not run). BN6's Snake needs
  holes in the user's area; a field or chip that makes them was not found.
- **battleObject_applyStatusEffectOnTurnEnd_80139F6 (13).** It needs MegaMan's collision +0xA4 in 1-0x63, 0xFB or 0xF8,
  which is copied from the attacker's collision +0x12. Paths checked so far:
  - **SnakeArm (T3 0x8C): no.** Its 0x18 needs Param4 = AIAttackVars+0xF at 2 or more and not 3. The virus family with
    AI index 0x12 (enemies 0x67-0x6C, ai_attackFrontPanel) never writes +0xF, so it passes 0.
  - **Chip-driven attacks: open.** Chips 0x22-0x24 and 0x14E use action 0x42, and chip 0x24 has Param4 2. An enemy fires
    one only from a chip hand (battle_getSelectedChipForUse_800ED90), which non-player-type enemies leave at 0xFFFF.
  - **No scenario built.**

Last updated: 2026-12-06 11:23 EST

## Menu pass w4m (2026-12-06): BtlrCard, NaviCust shops, Comm sub-states, save state 8

### Reached by input (docs/workflows/scenario.md, "Menus and a skipped cutscene")

- **Chat slot 4 is not a story slot.** GameState.ChatboxMessageSlot (+8) is written only with 0, 2, 3 (cs_write_gamestate_byte
  in CutsceneScriptStory0NewGame, cutscenescript_808BE60, cutscenescript_8092438) and 1 (sub_8098E6C, table off_8098CFC entry 3).
  But chatbox_uncompMapTextArchives_803FD08 always decompresses the slot-4 archive of the current map
  (chatbox_selectCompTextByMap_80407C8, constant index 4) to eDecompressedTextArchive202FA00, and NPC opcode 0x4C
  (ns_set_text_script_index_and_ptr_to_decomp_buffer) points an NPC's text at it (byte_202FA04). So the slot-4 shops and the
  virus professor are ordinary NPCs. Reproduce: `grep -rn 'write_gamestate_byte byte1=0x08' bn6f/data bn6f/maps`;
  `grep -n -A12 '^chatbox_selectCompTextByMap_80407C8' bn6f/asm/chatbox.s`.
- **BtlrCard (key item 0x40): JumpTable811F7A0 +0x30 (all 19) and GUI 0x37/0x41.** The professor is NPC byte_806F44C of 0x8C/05
  (Class 1-2 comp, sprite 0x44, progress 0x20 or more, text 0xA). beastsp_r1 jacks in there at game frame 131736 with
  progress 0x20 and 7,460 Z. scn_w4m_bc: 1,300 frames of walking and talking from 131800, then KeyItem > BtlrCard: 23 new.
- **GUI type 0x0B (7 of 8).** Shop 7 is the trader NPC byte_807E301 of Undernet 2 (0x95/2, text 0x32). beastsp_r2 stands next
  to it at 569125 (per-frame player position, `--watch 0x02009F5C 8`, against the NPC's ns_set_coords). R (Description)
  on a NaviCust program spawns type 0x0B. scn_w4m_ncs: 7 new. The 8th, sub_8117818 (state 8 of the type), is still open.
  Shop 3 (NPC byte_8078946 in Green Area 1, (-338, -176)) was not needed; no route state passes within 140 units of it.

### Comm screens3 sub-states 0x10+: 9 `link`

off_8129AB0 +0x10/+0x14 (sSubmenu+2 = 0xC), off_8129930 +0x10/+0x14 (+2 = 0x10) and off_8129C40 +0x10..+0x28 (+2 = 0x14, 0x18,
0x1C) run when sSubmenu+3 is 0x10 or more under menu_screens3Dispatch (sSubmenu+1 = 8). Every path to that:

1. **Entering the Comm submenu clears the struct.** sSubmenu+0 = 0x18 is written after a 0x80-byte zero-fill
   (pet_prepareMenuOnReturn_811F6C0 and the two other oToolkit_SubmenuPtr zero-fill sites), or by battle_resetAndInitScene,
   which calls battle_initScene_8129248 (+1 = 4, +2 = 0). Runtime: scn_w4m_comm, `--watch-writes 0x02009A30 2`: 0x18 from
   pc 0x0811F6D4 at 61376, then +1 = 4 and 8 from battle_initScene_8129248 and battle_submenuInputUpdate_812933C.
   Command: `grep -n -A6 'oToolkit_SubmenuPtr' bn6f/asm/*.s`.
2. **Every store of +1 = 8 sets +3 to 0 or 4.** The +1 = 8 stores in the code reachable from Comm states 0x00-0x0C:
   0x081293A4 and 0x081294E8 (+2 = 0, +3 = 0), submenu_waitCancelButton 0x08129FAC, screens3_initScreen 0x0812A44C,
   initScreenSceneAndFadeIn 0x0812A6B0 and sub_8132168 (+2 from sub_81325E4/sub_81325F4, so 8, 0xC, 0x10 or 0x14, 0x18, 0x1C;
   +3 = 4 or 0), and sub_8132614 (+2 = 0xC, 0x10 or the sub_81325F4 value, +3 = 4). The other +1 = 8 store,
   SaveMenuUpdate8132C68 loc_8132C82, is outside that closure (Save submenu, +0 = 0x1C).
3. **Inside sub-states 0-0xC of the three tables, +3 only gets 4, 8 or 0xC.** sub_8129C74 (4), sub_8129CB4 (8), sub_8129D00 (0xC,
   or battle_selectTarget_812B414: +1 = 0xC, +2 = +3 = 0), sub_8129D58 (+2 = 8, +3 = 0); sub_8129948 (4), sub_812996C (8),
   sub_81299B0 (0xC), sub_8129A20 = sub_81298F8 (+2 = 4, +3 = 0x10: the #2 = 4 table, not these); decideBattleAction_8129AC8 (4),
   chatbox_runScriptIfSlotsFree (8), sub_8129B34 (0xC), chipSelectInit_8129B90 (+2 = 4, +3 = 0x10, again the #2 = 4 table).
4. **The stores of +3 = 0x10 with these +2 values all follow a connection.** sub_8132614 (+2 = 0xC/0x10/0x14-0x1C) is followed by
   +3 = 0x10 only in sub_812B708 (JumpTable812B5F4 +0xC, under e_beastLinkGateFrameHandler = CommMenuJumpTable81291FC +0x18),
   sub_812BFAC (off_812B858 +0x14, under sub_812B80C = +0x20), sub_812C034 (off_812B8C0 +0x14, under battle_runCustomScreenFrame =
   +0x24), screens3_initSceneState (sub_812C07C, in both tables) and the code at 0x0812B4D0 after sub_812B4AC's return, which
   nothing references (`python3 tools/rom_refs.py 0x0812B4D0`: no reference). Comm states 0x10-0x48 follow a made connection
   (section 1 above, submenu_waitCancelButton loc_8129FCE). The three other +3 stores with an unknown value in the closure
   (initGuiSprite_8002770, copyAdvanceAnimTileFrame, queue_pushRingEntry) use their own r5 (r5+0x20, r2, a literal).

Commands: `python3 tools/submenu_state_writes.py battle_initScene_8129248,dispatchBattleState_81292A8,menu_screens3Dispatch,sub_8129F04`
(1,060 functions; the +3 stores of 0x10 or more and the "?" ones); the register-valued +2 stores are the sub_81325E4/sub_81325F4
results listed in 2 (`grep -n -B3 'bl sub_81325[EF]' bn6f/asm/asm33.s bn6f/asm/asm36.s`).
Exclusion check: `echo '{"w4m_sub3": [{"kill_words": [["off_8129C40", 16, 48], ["off_8129930", 16, 24], ["off_8129AB0", 16, 24]]}]}' > /tmp/sub3.json; python3 tools/never_run_kill.py /tmp/sub3.json build/repro/never.tsv`:
9 dead (battle_dealChipsOnFadeIn, t1_waitObjectsDoneThenChatbox, sub_8129BB0, sub_8129BDC, object_allocResourcesStepStateFade,
npc_showStateDialogue, npc_talkIfFlagSet, object_allClearedRunScriptFade, sub_8129ECC). object_waitEntriesIdleThenFade and
object_setAnimationFromState have other referrers and stay open.

### Save callback state 8 (off_8048FF8 +0x8): 1 `link`

cb_8048FD4 (main subsystem 0x30) dispatches eS200A290+0. State 8 (sub_8049080) is stored only by sub_804900C, and only when
word_200A2B2 (+0x22) is 0. +0x22 is written by initSaveStateBlock_8048F9C (its r0; it also zero-fills the block and sets
subsystem 0x30, the only writer of 0x30) and sub_8049DDC (subsystem 0x4C = cb_8049E04, which does not run cb_8048FD4).
initSaveStateBlock_8048F9C callers (`python3 tools/rom_refs.py 0x08048F9C`): 0x08129566 and 0x08129612 pass 1; 0x0812A11A
(sub_812A0E8, already `link`, under off_8129FF4 +0x10, the wireless session) and 0x08132004 (e_setupE5rbSceneAfterFade,
under sub_8131F20, which nothing references: `python3 tools/rom_refs.py 0x08131F20`) pass 0. cb_8048FD4's direct callers
(sub_812A134, object_tickChipCursorSprite = Comm state 0x14, t4_tickSubsystemE290) are link-only or unreferenced as well.
In the 343 functions reachable from states 0, 4 and 0xC, the stores to [r5] with r5 = eS200A290 are 8/0xC in sub_804900C
and 4 in init_battleModule and battle_beginSetup.
Exclusion check (`{"w4m_save8": [{"kill_words": [["off_8048FF8", 8, 12]]}]}`): 1 dead, sub_81291D8. sub_813D5C8, sub_813D750,
rfu_setFlag10h have other referrers and stay open.

### Checked, nothing to exclude

- **CutsceneScript_8098b1c** is warp type 6 (JumpTable8005948, start_cutsceneWithFlagSwap, the Underground warp). Input can
  reach it, so it is not link, and it is no longer among the never-run roots.
- **Open:** GUI type 0x3A and off_804679C type 6 (main subsystem 0x0C, post-ending, full library; symbols/db
  battle_initAIChipQueueList).

Last updated: 2026-12-06 15:40 EST

## Menu pass w5m (2026-12-06): Bug Frag trader, GUI 0x0B state 8, open link candidates

11 excluded (3 `unreachable`, 8 `link`). Lines in symbols/coverage-exclude.tsv.

### Bug Frag trader of Seaside Area 1: 2 `unreachable` (sub_813D48C, sub_813D510)

Every path, from `python3 tools/rom_refs.py 0x0813D510 0x0813D48C 0x0809A520 0x08099F7A 0x08099F75 0x08099F44 0x08099EA0`:

1. sub_813D510 is only off_813D4D4[0] (word at 0x0813D4D4), the roll table of sub_813D48C. sub_813D48C is called only by
   sub_809A520 (bl at 0x0809A544). sub_809A520 has no bl; its only reference is the word at 0x08099F87, a cs_call_native
   inside cutscenescript_8099F7A.
2. cutscenescript_8099F7A is entered by fall-through from byte_8099F75 and by its own loop (0x08099F8E). byte_8099F75 is
   referenced at 0x08099F5B (cutscenescript_8099F44) and 0x08099FCC/0x08099FE2 (inside cutscenescript_8099F7A).
   cutscenescript_8099F44 is referenced only at 0x08099EC9: byte_8099EA0 jumps there when CutsceneScriptVars = 0x32.
3. byte_8099EA0 is referenced only at 0x08034E2C, in cutscene_runTriggeredOverworldCutscene_8034DB0 (list 0). Its first
   command (e_playPetEffectStoreBugFragsAndSetFlag) sets the kind from sub_809A284, table byte_809A2AC: 0x32 only for map
   0x91/0x00. byte_8099EA0 starts only in the maps of byte_8034E74 ((1,4), (5,1), (0,0), (4,0), (0x93,1), (0x91,0)), all
   in that table, so the kind is 0x32 only in 0x91/0x00.
4. For 0x91/0x00, sub_8034E3C returns index 0xA, and story_checkEntryAlliance_8034E88 with r1 = 0 and r6 = 0xA returns
   "fail" without reading anything (`cmp r6, #0xa; bne; mov r1, #1; tst r1, r1`). Lists 1 and 2 (dword_8034E80,
   dword_8034E84) hold only 0x0401. So byte_8099EA0 never starts in 0x91/0x00.
   Commands: `grep -n -A12 '^cutscene_runTriggeredOverworldCutscene_8034DB0\|^sub_8034E3C\|^story_checkEntryAlliance_8034E88' bn6f/asm/asm03_1_0.s`;
   `grep -n -A4 '^byte_809A2AC' bn6f/asm/asm28_0.s`.
   Runtime: the coordinate data of 0x91/0x00 (dword_2013920 at beastsp_r1 202752) holds no interaction value 0xF4 either.
   Probes from beastsp_r1 78848 (four directions) and 150528 in 0x91/0x00, A every 40 frames: CoordInteractionValue stayed 0.

### GUI type 0x0B state 8: 1 `unreachable` (sub_8117818)

object_dispatchHandler (type 0x0B) runs off_8117794[byte +8]. Type 0x0B is spawned only in slot 3 (byte_8046B84, from
ow_runEventStepFromStateTable; `python3 tools/gui_spawn_types.py`). Writers of an entity's byte +8:
- battle_initEmotionTableEntry_8046670 (spawn): 0. initSpawnedObject (its own state 0): 4. object_updateSpriteAnimState and
  its callees sub_8117820, sub_811788C: none.
- Slot-indexed writers (every `bl getStructFrom2008450` followed by a +8 store, listed by the awk scan below): sub_8119118
  (callers at 0x081236AA, 0x08123714, 0x0812372E pass r0 = 0), battle_confirmSpawnPanel and sub_8134F88 (slot 4),
  sub_8134FE0 (byte_8135024: 5, 6), and the copy at 0x0811AB4C, which nothing references (`python3 tools/rom_refs.py 0x0811AB4C`).
- No ROM word points into slot 3 (0x02008560): the only words in eStructArr2008450 are the base and two in code at
  0x081424E8 (slot 0 +0x2E) and 0x08142474 (slot 9 +0x1C).
Scan: `for f in bn6f/asm/*.s; do awk -v F=$f '/bl getStructFrom2008450/{n=NR; for(i=0;i<8;i++){getline l; if(l ~ /#8\]/) print F":"n": "l}}' $f; done`.

### Open link candidates of w4m: 8 `link`

- object_waitEntriesIdleThenFade is off_8129C40 +0x14 and +0x30 (13 entries; `grep -n -A14 '^off_8129C40' bn6f/asm/asm33.s`).
  w4m point 4 covers every +3 store of 0x10 or more, so +0x30 too (the w4m kill range stopped at +0x2C).
  object_setAnimationFromState is called only from it and object_allClearedRunScriptFade.
  Check: `{"w5m_sub3": [{"kill_words": [["off_8129C40", 16, 52], ["off_8129930", 16, 24], ["off_8129AB0", 16, 24]]}]}`: 2 dead.
- sub_813D5C8, sub_813D750, rfu_setFlag10h, sub_813D924, rfu_endConnection, init_tableEntry. Their referrers lead only
  to main subsystem 0x18 (cb_80395A4, proof in "Wireless lobby, AI 0x17 action 0xE, HUD bits") or save callback state 8
  (off_8049098, proof in "Menu pass w4m").
  Other paths end in already link-excluded Comm session functions (sub_812A0CC, sub_812A14C, sub_812A224, sub_812A4DC,
  sub_812A540, initLinkSceneState, t3_rfuCheckAndSpinUpdate), or in sub_8131F20, which nothing references, or in
  sub_804964C, which has no referrer.
  rfu_connectionStateUpdate and sub_8148234 each reference themselves through their switch tables
  (jpt_814762C, jpt_814825A). Outside that, their callers are only:
  - rfu_connectionStateUpdate: t3_rfuCheckAndSpinUpdate and sub_81475B8 (off_81473DC in sub_8147350, called only by
    initLinkSceneState).
  - sub_8148234: sub_8148214 (t3_runStateHandler, t4_dispatchWaitStep, sub_803A5DC, all subsystem 0x18) and sub_8148224
    (rfu_dispatchRequest, sub_80496B4, sub_8049704: lobby; sub_812A540, t3_rfuCheckAndSpinUpdate: excluded; submenu_step:
    under sub_8131F20).
  Walk: `python3 tools/rom_refs.py ADDR` upward from each (0x0813D5C8, 0x0813D750, 0x0813D8D0, 0x081475D4, 0x08148234,
  0x08148214, 0x08148224, 0x081465FC, 0x08147F98). Check:
  `{"w5m_link": [{"kill_nodes": ["cb_80395A4", "rfu_connectionStateUpdate", "sub_8148234"], "kill_words": [["off_8048FF8", 8, 12]]}]}`
  with `python3 tools/never_run_kill.py SPEC build/repro/never.tsv`: 6 dead.

Last updated: 2026-12-06 17:05 EST

## Single-player battle groups, fourth pass (scn_w5b_, 2026-12-06)

Before: 764 never run, goal 3 at most 741. After 2 scenarios and 16 exclusions (with the other agents' work):
**724 never run, goal 3 at most 734 (met)**. `python3 tools/coverage.py target --spare`. Every kill file below is
git-ignored; its content is given. `build/repro/never.tsv` is `python3 tools/coverage.py target --spare --list build/repro/never.tsv`
taken before these exclusions.

### T1 0x5D Param1 1 and 2 (off_80C4930 +0x4, +0x8): proven, 5 `unreachable`

T1 0x5D (t1_0x5d_80C4828, the BugFix copy of the navi) dispatches its update by Param1 through off_80C4930. Its only spawn
is battle_spawnAlliedLinkedObject (`python3 tools/never_run_roots.py` SPAWN_INFO; `grep -n 'bl battle_spawnAlliedLinkedObject' bn6f/asm/*.s`:
one call, in battle_phaseInitRelatedNaviAndWaitParam2, with `mov r4, #0`, so Param1 = 0). The object's own code
(asm31.s t1_0x5d_80C4828 to battle_spawnAlliedLinkedObject) only reads Param1, and the caller drops the returned pointer.

    {"t1_5d_param1": [{"kill_words": [["off_80C4930", 4, 12]]}]}     # build/repro/w5b_5d_kill.json, 5

### T4 0x31 Param1 0-3 (off_80E3E10 +0x0 to +0xC): proven, 2 `unreachable`

T4 0x31's only spawn is battle_spawnLinkedObject31; its five callers (sub_80C2FBC, battle_slideToTargetPanelTick,
sub_80F09DC, sub_80F4008, sub_80F43DC: `grep -n 'bl battle_spawnLinkedObject31' bn6f/asm/*.s`) pass r4 = 4, 8, 7, 5, 6
OR alliance << 8, so Param1 is 4-8; the object's code only reads it. sub_80E3E34 and sub_80E3E38 sit at indexes 0-3.

    {"t4_31_param1": [{"kill_words": [["off_80E3E10", 0, 16]]}]}     # build/repro/w5b_31_kill.json, 2

### Dead code after aiAttack_initVarsAndStart_80116AE's pop: proven, 5 `unreachable`

aiAttack_initVarsAndStart_80116AE ends with `pop {r4,r7,pc}` at 0x080116CA; the three instructions after it (marked
"never reached??" in the source) have no label, and `python3 tools/rom_refs.py 0x080116CC` finds no branch or word to
them. The bl at 0x080116D2 is sub_80EB234's only call besides aiAttack_startStatsAttack (excluded `unused`).

    {"dead_after_pop": [{"kill_sites": ["0x080116D2"]}]}             # build/repro/w5b_dead_kill.json, --reach, 5

### battle_dispatchDestroyEvents_802EF5C: proven, 4 `link`

Both bl sub_802EF74 sit behind battle_testFlag0x40_800A8F8; battle flag 0x40 is link (section "Long-tail battle roots",
battleObject_runAIScript_802DE5C sites).

    {"flag40": [{"kill_sites": ["0x0802EF68", "0x0802EF6E"]}]}       # build/repro/w5b_f40_kill.json, --reach, 4

### Reached by scenarios

- scn_w5b_r11_life, 6: LifeSync's T4 0x5C spawns T4 0x60 (sub_80E72C8) only when GetBattleEffects & 9 is clear,
  which no boss battle has; a virus encounter (record 0x080af8a0) does.
- scn_w5b_r9_yoyo, 7: GreatYo (0x154, family 0x18 subfamily 1) is AIAttackJumptable action 8 at tier 1
  (ai_enemyFrontStepStrike's T4 0x70 branch).

### Open

- Cybeast Falzar (AI 0x15) actions 3, 6, 7 (off_810547C +0xC, +0x18, +0x1C). Falzar's ObjectFlags1 is 0x00020010
  (SUPERARMOR, AIRSHOE) the whole fight (`chip_probe.py watch scn_hp_r11_falzar 0x020385D4 8`; CollisionData at
  0x020385D4). SUPERARMOR comes from eBattleNaviStats1 SuperArmor (0x23), set from byte_80210DD by init_8013B64 and
  copied into the flag every turn by sub_801393A, so a flinch is skipped (battle_applyHitModifierFlags, 0x220000).
  Freeze and bubble (CurAction 6/7 in object_tickStatusEffectTimers_800E730) need HitInvulTimer / HitStunTimer, which the
  status table off_80209EC sets through battleObject_applyStatusEffect_801A554; AI 0x14/0x15's collision handler
  (off_80F2410: battleObject_handleCollisionAndStatusTick_801AB40) calls only battle_applyStatusEffectFamily1 (paralysis).
  Likely unreachable, not excluded: the raw-offset writers of CollisionData +0x2A/+0x2C and of the FROZEN/BUBBLED
  flags were not all checked.
- off_80BE854 index 4 (MstrCros, 11): NaviStats byte 0x20 (unnamed) is 1 after initNaviStats_WithDefaultStatsMaybe_8013438;
  the table-driven writers checked (reloadCurNaviBaseStats byte_81210C8, pet_copyNaviStatsFieldsToFirstNavi byte_809CE84,
  petNavi_perFrameUpdate 0x2E+/0x56+) do not include 0x20. Open: applyChipAllianceEffect_8013AE4 writes NaviStats[CollisionData
  byte 0xA4] = byte 0xA5 or 7 for index < 0x64, whose writers were not traced; the bulk copies (link and PET stats).
  The two lists (Param1 5,1,2,3,4 vs 0xA,6,7,8,9) look like Gregar's and Falzar's navis, so 0x20 = 0 is likely Gregar.
- Bass's script 6 (sub_8101EE2, battle_aiInitAttackVarsD, then ai_spawnFrontPanelAttack's tier-1 branch, 7): Bass 0x16D
  and 0x170 at half HP via records 0x080af6f0 / 0x080af700 (scn_w5b_r11_bass0/3) added nothing; MegaMan is deleted within
  three turns. The script is picked by off_8101AC4 on Param1 = 1 and HP < MaxHP/2.
- DustMan[SP] (attack_param_1 4) as T1 0x18 (scn_w5b_r9_dustsp) did not reach battle_objectTickRepeatingEffect's repeat:
  Param1 does not come from attack_param_1.
- battleObject_applyHPAndHandleSpecial_800E2FC (4): needs the opponent's AntiRecv (0xBD) armed while an enemy recovers HP.

Last updated: 2026-12-06 12:15 EST

## Wireless-only link functions (2026-12-20)

User, 2026-12-20: code only the GBA wireless adapter (RFU) runs stays in the refactor work but leaves the north star;
link cable code still counts. 91 of the 482 `link` lines are now class `wireless` in symbols/coverage-exclude.tsv.

- **Method.** `tools/wireless_reach.py` walks the referrer graph of tools/never_run_roots.py forward from every function
  an execution map enters (routes and the cable sessions of tools/traces/links.tsv), passing through link-excluded
  functions, once as is and once with the wireless gates cut. A function is wireless-only when run code reaches it only
  through a gate. The gates are the proofs above: the wireless session of sub_8129FE0 (off_8129FF4 +8..+0x10, group 4
  of "Proofs (2026-12-05)"), save callback state 8 ("Menu pass w4m"), main subsystem 0x18 ("Wireless lobby, AI 0x17
  action 0xE, HUD bits"), eStruct200BC30 modes 4, 8 and 0xC ("RFU session modes"), GUI types 6-8 and 0x21, and battle
  mode 1 (HUD bit 5, site 0x0800B1CC: "Battle setting gates").
- **Wireless (91).** The wireless connect-screen session (35), GUI types 6-8 of subsystem 0x18 (20), GUI type 0x21 (11),
  the RFU helpers of modes 4 and 8 (10), HUD bit 5 (6), and 9 single functions under subsystem 0x18, the lobby or the
  RFU state machines (sub_80134C8, init_tableEntry, sub_81291D8, sub_813D5C8, sub_813D750, rfu_setFlag10h, sub_813D924,
  rfu_endConnection, sprite_setCoordinatesIfActive). sprite_setCoordinatesIfActive's line named the 0x1E/0x1F handlers,
  but its only callers are gui_initSpriteWithPosition (type 0x21) and sub_81327B0 (under sub_812A1C4 of the wireless
  session): `python3 tools/rom_refs.py 0x0811AE5C`.
- **Still `link` (391).** Every other line has a path from run code that avoids the gates: the PET Network (Comm)
  states 0x10-0x48 and the GUI types they spawn (0x1E, 0x1F, 0x20/0x27, 0x26) follow a made connection of either kind,
  and the battle gates (effect bit 8, flag 0x40, AIData Unk48, custom screen 0x40, HUD bits 0xB and 0x13-0x15, entity
  kind 9, navi 0xB) hold in a cable link battle too. No entered function is wireless.
- **Undecided.** The connected Comm states may hold code only a wireless session runs (rfu_finishCommScreenStep, for
  one), but nothing above proves which states a cable session skips; they stay `link` until a cable session enters them
  or a proof splits them.

Reproduce: `python3 tools/wireless_reach.py --check` prints "0 lines whose class and verdict disagree";
`python3 tools/wireless_reach.py | awk -F'\t' '{print $4}' | sort | uniq -c` gives the verdicts.

Last updated: 2026-12-20 09:10 EST
