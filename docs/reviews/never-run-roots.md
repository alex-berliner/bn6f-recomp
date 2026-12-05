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

Last updated: 2026-12-05 11:29 EST
