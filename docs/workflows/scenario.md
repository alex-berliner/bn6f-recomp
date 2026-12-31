# scenario

A scenario is a short test route that starts in the middle of a recorded route, right before a battle, changes
one thing with a poke (another battle-settings record, a folder, a boss) and plays scripted input, so that game
code no recorded route runs gets executed and compared, port against original. It is an ordinary route in
tools/traces/routes.tsv with a `from` frame; tools/verify/suite.sh replays it with the RAM handoff
(docs/PROCESS.md §3; the early report, docs/handoff_report.md, is in the tag archive-2026-12), so a 2000-frame battle costs a few seconds, not a replay of the whole base route.

## The file

tools/traces/scenarios/NAME.toml (NAME starts with `scn_`; tools/traces/scn_*.sav is git-ignored):

    base = "battles1"          # a route of routes.tsv
    kind = "virus"             # or "boss"
    from = 11000               # handoff game frame (a multiple of 20 keeps lockstep's checkpoints on it), a few frames before the first poke
    to = 13000                 # last game frame
    note = "free text: what it changes and why"
    [inputs]
    generator = "battle_random"   # tools/chipsweep.py battle_input: biased random battle input; or "chip_use" (below)
    seed = 1
    length = 2000                 # frames of input from `from`
    start = 11006                 # optional: first scripted frame, default `from`; the base route's input goes on up to it
    [[pokes]]
    frame = 11005                 # the .poke syntax (tools/common.sh poke_args); `landed = N` for a `# poke-live` base
    writes = "0x2001b9c=0x080AEF30/4"

Writing the battle-settings pointer (eGameState.CurBattleDataPtr, 0x02001B9C) on the frame the game writes it
picks the formation. `wf` finds that frame with `build-tools/mgba_run ... --watch-writes 0x2001b9c 4 FROM TO`.

## Commands

    ./wf scenario build NAME... | --all          # the route's files and its routes.tsv line
    ./wf scenario calibrate NAME...                # chip_use: the custom-screen turns, written into the TOML (run on the original)
    ./wf scenario map   NAME... | --all [--spare [USER@HOST]]   # its execution map for [from, to]
    tools/verify/suite.sh --routes NAME PORT.gba         # lockstep.sh --from FROM --to END

`build` writes tools/traces/NAME.trace (the base trace before `from`, then the scripted input),
NAME.poke (the base's header and pokes before `from`, a `# needs-sav: ln -sfn BASE.sav ...` line that makes
the save link on a checkout without it, then the scenario's pokes), the NAME.sav link and the line
`NAME  to  0  from` in routes.tsv. The trace and poke are committed (the suite needs them); the link is not.
Building again writes the same bytes, so lockstep's cache (keyed by the hashes of trace, .sav and .poke
and by from/to) stays valid until the TOML changes.

`map` caches mGBA states of the route at `from` (one cold replay of the base's prefix, once) and at every
stride multiple up to `to`, profiles only [from, to] and writes build/intervene/exec-maps/NAME.json, the file
`pick_routes_by_exec_map` reads, so `wf intervene-routes`, `wf intervene` and `wf discover` can pick the
scenario for a function only it reaches. It prints how many addresses and function entries no other route's
map has. Run it on the spare box (`--spare`): it copies tools/ and the other maps over, runs `build` and
`map` there, detached, and brings the map back.

Other readers of routes.tsv: `wf verify`, facts and capture keep to the whole routes (scenarios are
`SCENARIO_ROUTES` in tools/wf/wf/routes.py); the mutation test and tools/blockcov/uncovered.py skip them (no
whole-route coverage profile).

## Pilot (2026-12-05): 10 scenarios

Measured with `tools/verify/coverage.py target --spare --by-route` on the spare's maps (baseline 4,193 never-run
target functions, now 4,181). "new" = target functions no route and no earlier scenario enters.
All ten: port build-wf-discover/discover-20261205-063746 against the original, `tools/verify/suite.sh -j 16`, 0 mismatches.

| scenario | kind | base (from) | record / folder | target fns | new | suite |
|---|---|---|---|---|---|---|
| scn_battles1_virus2 | virus | battles1 1580 | 0x080AFC80 HeadyA, KillrEye, Kettle | 894 | 4 | 202 checkpoints, 0 mismatches |
| scn_battles1_virus3 | virus | battles1 5080 | 0x080AF820 Piranha, StarFish | 863 | 4 | 202, 0 |
| scn_battles1_virus4 | virus | battles1 7180 | 0x080AF7E0 HonyBmbr, Shrubby | 909 | 5 | 202, 0 |
| scn_battles2_virus1 | virus | battles2 720 | 0x080AF880 Catack, BigHat | 503 | 1 | 202, 0 |
| scn_battles2_virus2 | virus | battles2 4360 | 0x080AF300 Mettaur, Kettle | 834 | 0 | 202, 0 |
| scn_r3_boss1 | boss | beastsp_r3 12980 | folder group 8 (Navi 0x157) | 828 | 0 | 201, 0 |
| scn_r4_boss1 | boss | beastsp_r4 25740 | folder group 1 (Navi 0x16D) | 924 | 9 | 201, 0 |
| scn_r4_boss2 | boss | beastsp_r4 32620 | folder group 6 (Navi 0x150) | 720 | 3 | 201, 0 |
| scn_r4_boss3 | boss | beastsp_r4 35220 | folder group 12 (Navi 0x144) | 717 | 2 | 201, 0 |
| scn_r4_boss4 | boss | beastsp_r4 40160 | folder group 9 (Navi 0x168) | 427 | 2 | 201, 0 |

Findings:
- A virus poke on the encounter's trigger frame only works if the base route's input goes on to that frame: the
  encounter roll needs the player walking. Scripted input from `from` (a few frames before) stops the walk, no battle
  starts and the poke does nothing (the first build of the five: 96 target functions each). `inputs.start` (first
  scripted frame, default `from`) keeps the base input to it; the virus scenarios set it to trigger + 1.
  scn_battles1_virus (11000, no `start`) is such a no-battle scenario: its subsystem byte never reads 8 or 0x0C.
- A boss folder poke lands one game frame after the fill (poke-live line `F+1:F+1`, F = folder_frame of
  tools/traces/battles.tsv): the pile reads zero at F and the poked halfwords from F+1 on.
- The 10 scenarios together reach 12 target functions no route reached; most of what a different formation or
  folder runs is already run by the recorded routes.
- The folder groups are chipsweep's (group g: 24 standard, 4 mega, 2 giga chips, shuffled); the groups with the
  fewest chips present in the piles the routes fill (read from every route's eBattleFolder; beastsp_r2, r6 and r9
  left out for time) were taken.

## chip_use: select chips and use them (2026-12-05)

Most never-run code hangs off chip launch tables (docs/reviews/never-run-roots.md): it runs only when the chip is selected on
the custom screen and used. `generator = "chip_use"` plays that: each turn the custom screen gets A on a hand slot and RIGHT
(five times), START (the cursor jumps to OK) and A (confirm); then the battle gets, per selected chip, A (uses the next chip)
plus its recipe (tools/traces/chip_inputs.tsv, if present: `CHIP_ID<TAB>offset:KEY+KEY:duration ...`, steps relative to the A
press), two dodge steps, one charged B shot, then A and dodge steps with an L tap every 17 frames, which opens the next custom
screen once the gauge is full (about 1000-1500 frames per turn). Never B while the custom screen can open: B there asks to run away
(a Lan text box that blocks the screen).

    [inputs]
    generator = "chip_use"
    seed = 3
    length = 9000
    chips = [[344], [345]]        # per turn, the chips it uses in order (a Program Advance as its result id): the recipes' index
    turns = [66911, 68347]        # written by `wf scenario calibrate`: the frames at which the custom screen takes input

The open-loop input cannot know when the gauge fills, so `calibrate` replays the original from `from` with the input so far
(battle input and L taps, plus the select program of each turn found), reads the first frame after the last turn at which
0x020364C0 reads 4 4 (custom screen ready), adds it and repeats until no new turn appears. Build, then calibrate, then build again
(the trace depends on `turns`). tools/chip_scenarios.py writes the TOMLs from the never-run tables.

What the custom screen accepts, established on the original (symbols/db has the evidence):
- A chip is selectable with the chips already selected when its code equals theirs or is '*' (26); a chip that lists '*' among
  its codes is entered with '*' and fits every hand. A hand of five that share a code is selected whole.
- At confirm every chip goes through tooManyGigasMegasAntiCheatHappensHere_800B022: the save must own it (the pack byte copies
  0x020008A0+id ^ 0x81 and 0x02004C20+id agree, encryption_testPack_8006E84) and mega/giga counts must be within the navi's
  limits, else the chip becomes the error chip 0x185. Boss scenarios therefore poke, besides eBattleFolder, the ownership byte
  `0x02004C20+id = *(0x020008A0+id) ^ 0x81 /1` of each pile chip the base battle's save does not own (user decision
  2026-12-05; tools/traces/boss_owned.tsv lists what each boss battle's save owns).
- A Program Advance is the ingredient chips selected in pattern order (off_802BCB0, kind 4: chip ids, any codes): the pile holds
  the ingredients one after the other in a hand of one code, and the PA chip (library type 4, which cannot be put in a pile and used
  directly) replaces them; a PA animation of about 200 frames follows the confirm.

## chip_use results (2026-12-05)

Measured with `tools/verify/coverage.py target --spare --by-route`: never-run target functions 3,832 before, 2,262 after (goal at
most 1,922). "new" = target functions no route and no other scenario enters. Port build-wf-discover/discover-20261205-063746
against the original, `tools/verify/suite.sh -j 16`: every scenario below 0 mismatches (451 checkpoints for the boss scenarios, 301 for the
Navi viruses). Generator: tools/chip_scenarios.py (`batch` plans piles of the never-run chips, one chip per launch chain, mega
and giga chips kept to two hands per pile; `navi` writes the Navi-formation virus scenarios); chip_probe.py shows what a scenario
used (`used`), the custom screen (`watch`) and the pile (`pile`).

| scenario | kind | base (from) | record / pile | new |
|---|---|---|---|---|
| scn_c11_1 .. scn_c11_7 | boss | beastsp_r11 66820 | piles of 30 never-run chips (PAs first; ownership pokes) | 137, 78, 25, 29, 92, 96, 32 |
| scn_c12_1, scn_c12_2 | boss | beastsp_r11 66820 | second plan, chains the first batch left | 105, 24 |
| scn_n_r11_ai1 (HeatMan) | virus | beastsp_r11 54900 | 0x080AF2E0 | 66 |
| scn_n_r11_ai2 (ElecMan) | virus | beastsp_r11 54900 | 0x080AF580 | 96 |
| scn_n_r11_ai3 (SlashMan) | virus | beastsp_r11 54900 | 0x080AF390 | 54 |
| scn_n_r11_ai4 (EraseMan) | virus | beastsp_r11 54900 | 0x080AF630 | 72 |
| scn_n_r11_ai5 (ChargeMan) | virus | beastsp_r11 54900 | 0x080AF6E0 | 84 |
| scn_n_r11_ai17, ai8, aib, aie, ai18 | virus | beastsp_r11 54900 | 0x080AF600, 0x080AEF50, 0x080AEFE0, 0x080AEEA0, 0x080AF610 | 58, 12, 18, 8, 1 |

The poke-live base needs the pointer write one frame after the game's own (`landed`), else the game's write wins (the first
scn_n_r11_ai1 fought the route's own battle). scn_n_r11_ai13 and ai15 gained 0 and were dropped; scn_battles1_virus now has
`start` (it gains 0 but fights). Without the ownership pokes scn_c11_2 used the error chip 0x185 8 times, with them 5 (the rest
are mega/giga limits, about 10 megas and 2 gigas per battle).

## Crosses, menus and Navi sweeps (2026-12-05, after the first 19)

New input features: `cross = [3, 3, ...]` (chip_use: per turn, UP opens the cross window on the custom screen, DOWN to that entry, A picks
it; no poke, the beastsp_r11 save has five crosses, a used one drops out of the list; in a cross turn the charged shot is held 60-160 frames
and 30% of the later presses are B holds), kind `menu` with no poke and the generators `menu_random` and `menu_tour` (START, DOWN to a PET
main menu entry, A, seeded presses, B x4; tried on beastsp_r11 at game frame 60928).

| scenario | kind | base (from) | what | new |
|---|---|---|---|---|
| scn_x_r11_2 | boss | beastsp_r11 66820 | scn_c11_2's pile, a Falzar cross each turn (TF 6-10 all requested), B-held shots | 14 |
| scn_n_r4_ai18 | virus | beastsp_r4 18520 | record 0x080AF610 (Navi 0x18b), 8 custom screens | 16 |

Both pass the suite, 0 mismatches (451 and 351 checkpoints). Never-run target functions 2,262 -> 2,232.

What the sweeps showed (all measured with `coverage.py target --by-route`, greedy cover over the new maps):
- Crosses: all five Falzar crosses are requested and fought in, but PlayerObjectAIAttackJumptables (113 never run) is indexed by the player
  object's AIIndex, which stays 0 in a cross: `ai_eventuallyRunsAIAttack_801AF44` is entered 8,972 times with row off_80EA52C and with no other
  row of the table (symbols/db PlayerObjectAIAttackJumptables). Those rows need a NaviIndex other than 0, so they are not a cross feature. The
  off_80117D4 B/power attacks (105) are the beast and Gregar cross ones; the beast needs the Full Synchro emotion, not scripted here.
- Chip chains: a pile planned from the 2,262 left has one chip (RockCube) on beastsp_r10; the chain list is exhausted for one chip per chain.
- Navi sweeps: 10 formations x 2 more bases/seeds (20 scenarios) gave 25 new functions in all, 16 of them from one scenario; 14 of the 20
  gave 0. Dropped.
- Menus: three PET menu tours on beastsp_r11 gave 4, 1 and 1 new functions (the routes menus2, menus3 and the boss routes already open
  folder, library, NaviCust, mail and key items); the 399 menu functions are CommMenu (200, the PET Network submenu is not in the offline
  PET menu: entries are ChipFolder, Library, NaviCust, E-Mail, KeyItem, Save, Exit) and the GUI sprite table off_804646C (188).
- Left, by group (2,232): CommMenuJumpTable81291FC 200, off_804646C 188, AIAttackJumptable 128 (enemy-action families of Navi AIs),
  PlayerObjectAIAttackJumptables 113, off_80117D4 105, off_8007B50 72, off_80F23AC 71, battle_lowHPTileTrigger_8010660 54, off_80EB6F8 42.

## Low HP, Beast Out, Full Synchro (2026-12-05): what scripted input cannot reach

- battle_lowHPTileTrigger_8010660 (54 functions grouped under it) needs battle effect bit 8, which only the 192 records of battleSettingsList1
  (the comm/link menu's battle_startBattle) carry; a virus scenario poking one (beastsp_r11, records 0x080B0D88, 0x080B0D98, 0x080B1000)
  starts a battle that never reaches the custom screen (two player-side entries, enemy id 0 = the link opponent). The 54 are only grouped
  under it as the nearest root: each has other run referrers, so none was added to symbols/coverage-exclude.tsv.
- Beast Out: the custom screen's cross window lists the five crosses and B.EXIT; Beast Out is a hand entry of kind 2 that exists in Full
  Synchro (emotion code 1 of possiblyGetBattleEmotion_8015B64: AIData.CounterHitChainFlag != 0, Mood != 0). In the beastsp_r11 fight the
  player's Mood reads 0 and BeastOutCounter 3 from the start (emotion 5), so it never appears. Not scripted; the off_80117D4 entries stay
  unresolved (the names slashcross... suggest Gregar crosses, but no gate was proven).

## Virus Battle machine and key_script (2026-12-05)

`generator = "key_script"` presses an exact key list (`script`, one 4-frame press per `step` frames from `script_from`) and then `tail` every
`tail_every` frames; kinds `menu` and `battle` need no poke.

| scenario | kind | base (from) | what | new |
|---|---|---|---|---|
| scn_vm_1 | virus | battles1 1580 | record 0x080AF010 (battle mode 6), R B L B B A B A A RIGHT A from frame 2000, then A every 40 | 61 |
| scn_vm_2 | virus | battles1 1580 | same record, R B L A: the run-away dialog answered Yes | 2 |

Both: suite 722 checkpoints, 0 mismatches. The input map is in symbols/db battlePickTwoGridItems. Not reached: the win path and the full-gauge path
(the save owns one virus, a Mettaur, which always loses; a run to game frame 30000 added nothing), sub_802AD84 and sound_playSfx66.

### Long Navi-virus fights, link-navi battles, mode-9 records (2026-12-05)

`chip_use` gained `bmix` (30% of battle presses are a 60-160 frame B hold) and `bleft` (20% are B+LEFT held); kind `battle` needs no poke.
Measured with `coverage.py target --spare` (12,000-frame fights on beastsp_r11 at the 54900 encounter, calibrated turns):

| scenario | record | new target functions |
|---|---|---|
| scn_l_r11_f13_2 (kept, suite 601 checkpoints, 0 mismatches) | 0x080AF6F0 Bass | 7 |
| f13_1, f15_1/2 (0x080AF6B0), f17_1/2 (0x080AF600), f18_1/2 (0x080AF730) | | 0-1 each (dropped) |
| scn_r2_t1..t3 (TomahawkMan), scn_r2_d1/d2 (DustMan), bmix + bleft, no poke | | 0-1 (dropped) |
| scn_m9_a/b/c (battle mode 9 records 0x080AF650/660/670 as virus pokes) | | 1, 0, 0 (dropped): no NaviBonusIndex path |

The 12,000-frame Falzar fight reaches 7 turns but its HP never drops below half with the owned chips. In beastsp_r2 CurPETNavi is 7 only from
game frame 74781 to 91460 and 0xA from 470598 to 489904.

### DustCross B+LEFT and the pause screens (2026-12-05)

| scenario | kind | what | new |
|---|---|---|---|
| scn_dc_5 | boss | scn_x_r11_2's pile; turn 1 picks the 5th cross window entry (DustCross), later turns entry 1; `bleft = true` mixes B+LEFT holds into the fight. Suite 451 checkpoints, 0 mismatches | 18 |

Entries 1-4 as the first cross (scn_dc_1..4) add 0. Not reachable by scripted input: pause submenu 0xC (GUI types 0x37/0x41) is submenu byte
0x30 = ePETMenuData[4] << 2 with the cursor at 0xC; the PET menu cursor only takes 0-7 (the list) and 8 (EXIT), a tour of RIGHT + DOWN visited
only the known screens (+2 functions, dropped). The type 0x0B GUI is spawned by ow_runEventStepFromStateTable for an object-table entry of kind 2
(byte_2019A00 + 8 * index), a map interaction that needs a walk to a specific map object (a recording).

### Full Synchro poke probe (2026-12-05, not kept)

Six boss scenarios on scn_x_r11_2's pile wrote NaviStats.Mood (0x020047DA) = 0x10 and AIData.CounterHitChainFlag (the player's eAIData0 + 0x32 =
0x020340B2) = 0xFFFF every 40 frames from game frame 66900 (both writes stick: chip_probe watch shows no later change), with cross window entry 1-6 each
turn: 0 new functions, so the Beast Out hand entry (kind 2, sub_8029344) never came up. The custom screen's setup (battle_updateBeastOutCounter_802A40C,
canBattleObjectBeastOut_80159C6: NaviStats.BeastOutCounter (0x020047ED, 3 from the start) must be 0 and BeastOutLockoutTimer 0) has more gates than
Mood and the chain flag. Open: poke BeastOutCounter too, or find where the cross window list is built (the next question, not started). Enemy HP and
NaviCust program bits: not started (the battle object table of the enemy was not located: eBattleObjectsLinkedListStart 0x02009380 holds the player only
in a 1840-byte scan at game frame 55300 of scn_n_r11_ai17).

### Charged-shot chips (BugRSwrd, BgDthThd, Arm chips) probe (2026-12-05, not kept)

scn_cs_1..3 (scn_c11_1's boss base, piles of 0x131, 0x136, 0x119, 0x11a, 0x11b, 0x11c, `bmix` B holds): the chips were used (chip_probe used: BgDthThd x1,
BugRSwrd x1) and sub_80E979C ran (the t4 0x84 spawner), but battle_dispatchBusterAtkHandler (0x080117A4, the B-press dispatch that reaches
off_80117D4[BPwrAtk]) never ran and none of the handlers 0x21-0x26 did: 0 new functions, dropped. The B holds of 60-160 frames did not reach that dispatch
outside a cross turn (scn_x_r11_2's 70-170 frame holds in a cross do). Longer holds (120+, 200+) were not measured: the spare box lost its
/usr/bin/python3.12 (the wf venv is broken), and the coverage goal was met first.

### Anti chips and thrown chips (2026-12-05)

The AIAttackJumptable actions 0x47, 0x48, 0x4B are not enemy actions: they are the player's Anti chip counters (AntiDmg, AntiSwrd,
BodyGrd; docs/reviews/never-run-roots.md, Proofs 5). The off_80EB6F8 tiers are thrown chips (action 0x12, tier = chip subfamily).

| scenario | kind | base (from) | pile | new |
|---|---|---|---|---|
| scn_anti_r9_1 | boss | beastsp_r9 209080 (ProtoMan, record 0x080AEFE0) | AntiDmg, BodyGrd, AntiSwrd twice each, one per hand, Cannon * filler | 39 |
| scn_tier_r11_1 | boss | beastsp_r11 66820 (Cybeast Falzar) | BlkBomb, VDoll, FlshBom1, RockCube, IceCube, BugBomb | 31 |

Suite (port build-wf-discover/discover-20261205-063746): both 451 checkpoints, 0 mismatches. The Anti pile against Cybeast
Falzar (beastsp_r11 66763) and Bass (50914) gave 35 and 16, all inside scn_anti_r9_1's 39 (dropped): AntiSwrd needs a sword hit.

## Scenarios added this session (2026-12-05)

scn_vm_1, scn_vm_2 (Virus Battle machine), scn_l_r11_f13_2 (Bass), scn_dc_5 (DustCross B+LEFT), scn_anti_r9_1 (Anti chips),
scn_tier_r11_1 (thrown chips). Dropped probes are listed above.

## enemy_hp: the boss at half HP (2026-12-05)

Kind `enemy_hp` (user-approved poke): one halfword write of the boss's current HP, so the boss AI takes its below-half branches
(Bass action 0xD, Cybeast Falzar action 0xE, AI 0x18 script 0x10) that the routes' fights never reach. The scenario check allows
only enemy HP, eBattleFolder (0x0203CDB0..+60), chip ownership (0x02004C20+id) and eGameState.CurBattleDataPtr (0x02001B9C) writes,
and needs at least one enemy HP write.

The poke rule:
- Address: T1 battle object n is at 0x0203A9B0 + n * 0xD8 (eT1BattleObjects + 0x10), HP at +0x24, MaxHP at +0x26; object 0 is
  MegaMan. In every boss battle read (beastsp_r2, r4, r11 bosses and two encounter pokes) the boss is object 1: HP at 0x0203AAAC.
- Frame: after the boss is live with HP = MaxHP (about 100 frames after the battle start; it is not yet live at the pile fill).
  `./wf scenario enemies NAME --at F1,F2,...` (after `build`) replays the original from `from` and prints, per frame, MegaMan's HP,
  the subsystem byte and each live enemy object (active bit, Alliance 1, MaxHP != 0) with its HP address and the poke line.
- Value: MaxHP/2 - 1 (the gates are HP < MaxHP/2 or HP <= MaxHP/2), written once (`frame = landed =` that frame on a poke-live base).
  Nothing rewrites it; the boss then loses HP only to hits.
- MegaMan must outlive the half-HP phase: with the player's own folder and `chip_use` he is deleted within 2000-2500 frames (game
  over, subsystem 0x18). A boss draw pile of 30 Recov300 (0xA1, code J: halfword 0x12A1, plus its ownership byte
  `0x2004cc1=*0x2000941^0x81/1`) landed on the pile-fill frame keeps him alive through 16-21 custom screens (11000-14500 frames),
  and the boss loses HP only to the buster. The pile-fill frame of a poked encounter (not in battles.tsv) is the first frame a `--watch 0x0203CDB0 4` reads
  nonzero after the battle start (beastsp_r11 54927 encounter: 55011).

Results (`coverage.py target --spare --by-route`; port build-wf-discover/discover-20261205-063746, `tools/verify/suite.sh -j 3`):

| scenario | base (from) | boss | HP poke | pile | length | new | suite |
|---|---|---|---|---|---|---|---|
| scn_hp_r11_falzar | beastsp_r11 66820 | 0x179 Cybeast Falzar (AI 0x15) | 999 of 2000 at 66900 | Recov300 at 66846 | 18000 | 18 | 901 checkpoints, 0 mismatches |
| scn_hp_r11_bass | beastsp_r11 50900 | 0x16E Bass (AI 0x13) | 1699 of 3400 at 51100 | own folder | 6000 | 16 | 301, 0 |
| scn_hp_r11_ai18 | beastsp_r11 47480 | 0x18D (AI 0x18) | 799 of 1600 at 47550 | Recov300 at 47496 | 12000 | 14 | 601, 0 |
| scn_hp_r4_bass | beastsp_r4 25740 | 0x16D Bass (AI 0x13) | 899 of 1800 at 25800 | Recov300 at 25753 | 12000 | 7 | 601, 0 |

The four together: 55 target functions (1,408 -> 1,353 with today's exclusions). Dropped (0 new): beastsp_r2 270133 (0x18B, AI 0x18),
the Falzar version 2 record 0x080AF6C0 (0x17B) and AI 0x17 record 0x080AF600 (0x185) as beastsp_r11 encounter pokes with the Recov
pile; a 6000-frame Falzar fight without the pile (8 custom screens) gave 0: action 0xE needs the three AIState counters to fill
twice at half HP (21 custom screens did). Bass 0x16E deletes MegaMan (1040 HP, Recov pile or not) about 300 frames after the poke.
Left under off_80F23AC: Falzar actions 3, 6, 7 (a hit with flinch, freeze or bubble status, 3 functions) and AI 0x17 actions 0xA
and 0xE (17: script 8 is picked from the difficulty tier at init, not by HP). battle_lowHPTileTrigger_8010660 is not reachable by
HP: its first gate is battle effect bit 8 (symbols/db has the closure of its 54 functions and what the proof still lacks).
off_8109050 (virus actions) is mostly flinch/freeze/bubble handlers, not HP.

## navicust: MegaMan's NaviCust programs (2026-12-05)

Kind `navicust` (user-approved 2026-12-05) writes MegaMan's NaviCust layout; besides it only the boss and virus writes are allowed
(`wf scenario` checks the addresses). The poke rule:
- What: the board 0x0200414C (49 bytes, [y*7+x] = placed slot + 1; row 3 is the command line) and the slots 0x02004190 (49 x 8 bytes
  `{u16 prog, u8 0, u8 x, u8 y, u8 rot, u8 compressed, u8 0}`, prog = item id - 0x90 = 4 * program + variant). Write the whole
  board and all 49 slots (empty ones zero), so nothing of the save's layout is left.
- When: before a reload and after the last time the route opens the NaviCust screen (the only other writer). The reload is
  applyNaviStatsMaybe_813C458, called by reloadCurNaviStatBoosts_813c3ac (EnterMap and other map or PET resets; MegaMan only),
  which rebuilds the bug counters 0x0200431C and the run lists 0x02006CF8/C88/CC0 and calls the handlers; the battle reads the
  NaviStats they wrote at its start. On beastsp_r11 the last map change before the boss (settings at 66763) is at game frame
  65915 (EnterMap reloads at 65915-65917), so `from = 65840` and the poke lands at 65845; the base input goes on to 66820
  (`inputs.start`), then chip_use with `bleft` and `bmix`.
- How: tools/navicust_scenarios.py gives each program one board cell (command line) or a border cell, or none (a slot centred at
  x = y = 20: its shape misses the board). `show` predicts the counters with the game's rules (programs off the command line,
  plus parts on it, border cells, same-colour neighbours, the colour count); the prediction equals 0x0200431C read at 65917 for
  all four plans (`chip_probe.py watch scn_nc_1 0x0200431C 16`). The boss battle settings are still written at 66764.

| scenario | command line (one program of each family runs) | bugs (category:count) | alone | only here | suite |
|---|---|---|---|---|---|
| scn_nc_1 | Custom1, Shield, Humor, GigFldr1, ChpShufl, SuperArmor, MegFldr1; 9 plus parts off the line | 1:2 2:1 3:1 4:3 6:1 9:1 C:2 | 50 | 37 | 350 checkpoints, 0 mismatches |
| scn_nc_2 | NumbrOpn, Reflect, MegFldr2, Poem, FlotShoe, SneakRun, AirShoes | 3:3 4:3 5:2 7:1 9:2 B:1 | 17 | 8 | 350, 0 |
| scn_nc_3 | AntiDmg, AutoHeal, BodyPack, FldrPak1, FldrPak2, Rush, Beat | 1:3 3:2 4:2 7:3 8:3 9:3 C:2 | 29 | 15 | 350, 0 |
| scn_nc_4 | Tango, BugStop, prog 1 (handler 0, sub_813C808), Shield; no bugs (BugStop) | none | 6 | 5 | 350, 0 |

"alone" = never-run target functions the scenario removes on its own, "only here" = no other map has them. Together: 1,433 -> 1,352
never run (81). All 33 never-run navicust_jt_NCPs handlers and all reachable bug handlers of byte_813CC18 run; the B+LEFT actions
of Reflect (off_80117D4 0x8B) and AntiDmg (0x3D, AIAttackJumptable 0x5A) run in scn_nc_2/3. Shield's (0x3B, sub_801216E) ran only
in scn_nc_4, Shield without bugs. The 16 functions of byte_813CC18 at a level-0 word or in category 0xA can never be called (nothing
counts category 0xA, sub_813CBCC skips level 0): `unreachable` in symbols/coverage-exclude.tsv (symbols/db/byte_813CC18.yaml).

## Status-effect chips against viruses (2026-12-05)

Virus AI tables (off_8109050) keep the paralyze, freeze and bubble reactions in action slots 4, 6 and 7
(object_tickStatusEffectTimers_800E730). Each scenario is beastsp_r11 with two allowed pokes: the encounter pointer
0x02001B9C written at frame 54928 (a list of records whose layouts hold the wanted viruses) and the draw pile plus
ownership bytes at 55011 (six hands of paralyze/freeze/bubble chips: Thunder, ElcPuls1, DolThdr1, ElecSwrd, IceSeed,
AquaNdl1, AquaSwrd, BlzrdBal, BblStar1-3). Run 54900-60900, chip_use, seeds 11-26.

| scenario | record (viruses) | pile | only here | suite |
|---|---|---|---|---|
| scn_st2_r11_ed | 0x080AFEC0 (SnakeArm v2, Mettaur v3, ErthDrgn v3) | bubble first | 12 | 301 checkpoints, 0 mismatches |
| scn_st2_r11_sw | 0x080AFD30 (BombCorn v1 x2, Swordy v2: action 0xE) | bubble first | 9 | 301, 0 |
| scn_st_r11_gs | 0x080AF8A0 (Gunner v3 x2, Swordy v3) | paralyze first | 4 | 301, 0 |
| scn_st_r11_ed | 0x080AFA80 (ErthDrgn, Mettaur v3 x2) | paralyze first | 2 | 301, 0 |
| scn_st_r11_ke | 0x080AF8C0 (KillrEye v3, Armadill v3 x2) | paralyze first | 2 | 301, 0 |
| scn_st2_r11_gn | 0x080AF430 (Mettaur v3, Gunner v3) | bubble first | 1 | 301, 0 |

"only here" counts greedily (each row adds what the rows above lack): 30 together. Dropped with 0 new: Kettle v2-v4
(scn_st_r11_kt, scn_st2_r11_kt), HeadyA (scn_st_r11_ha, scn_st2_r11_hk), KillrEye v2 (scn_st2_r11_ke) and Cybeast
Falzar with the same chips (scn_st_r11_fz, 66820-75820). Proofs and what stays open: docs/reviews/never-run-roots.md,
"Status effects and battle HUD bits". Suite: `tools/verify/suite.sh -j 3 --routes scn_st_r11_ed,... --tag st_status
build-wf-discover/discover-20261205-063746/bn6f_lifted.gba` on the spare, 0 of 6 failed.

## Panel-ahead chips, BeastOut chip, Virus Battle START (2026-12-05)

Boss scenarios on beastsp_r9 (ProtoMan, encounter at 209025), run 209080-218080, one target chip per hand plus four
Cannon '*' fillers (draw pile and ownership pokes at 209109). Against Cybeast Falzar these chips do nothing: the panel
ahead never passes object_checkPanelParameters. New chip_use inputs: `approach` (per turn, 1 = LEFT twice, 2 = RIGHT
twice before the first chip) and `select` (per turn, 1 = SELECT on the custom screen).

| scenario | chips | only here | suite |
|---|---|---|---|
| scn_pa_r9_2 (seed 12) | SumnBlk2, Timpani, TimeBom2, Silence, SumnBlk3, TimeBom3 | 28 | 451 checkpoints, 0 mismatches |
| scn_pa_r9_3 (seed 13) | Guardian x3, SumnBlk1-3, approach 2/1 alternating, select on turn 6 | 18 | 451, 0 |
| scn_bo_r9_1 (seed 14) | BeastOut 0x13F, then TrnArrw1, MoonBld, GunDelS1, CrosSwrd, ElcPuls1, StepSwrd, BigBomb | 10 | 451, 0 |
| scn_vm_pc | scn_vm_1 with record 0x080AF010, 12 A presses, then START | 1 | 722, 0 |

Together 57 (greedy). Dropped: scn_pa_r9_1 (Guardian, Fanfare, SumnBlk1, TimeBom1, Discord, TimeBom+; 1 over r9_2),
scn_vm_pa (record 0x080AF130, 0) and scn_vm_pb (0x080AF0A0, 0). Selecting BeastOut 0x13F does not beast MegaMan out
(Transformation 0x0203CE2C stays 0), so the beast lock-on chips (jt_8026584) still never run. Proofs and what stays
open: docs/reviews/never-run-roots.md, "Long-tail battle roots". Suite on the spare:
`tools/verify/suite.sh -j 3 --routes scn_pa_r9_2,scn_pa_r9_3,scn_bo_r9_1 build-wf-discover/discover-20261205-063746/bn6f_lifted.gba`,
0 of 3 failed; scn_vm_pc 0 of 1 failed.

## Beast Out over a cross, navi chips as the navi, Library pages (2026-12-05)

| scenario | base, what changes | only here | suite |
|---|---|---|---|
| scn_lib_r11 | beastsp_r11 60920-64920, input only (key_script): START, Library, page turns, the Giga page and B | 6 | 201 checkpoints, 0 mismatches |
| scn_bx_tom | scn_nc_1 (beastsp_r11 Cybeast fight, NaviCust poke) with `cross = [0, 0, 0, 2]` (TomahawkCross, then the beast icon) | 2 | 350, 0 |
| scn_bx_dust | the same with `cross = [0, 0, 5]` (DustCross) | 2 | 350, 0 |
| scn_bx_tengu | the same with `cross = [0, 0, 0, 3]` (TenguCross) | 1 | 350, 0 |
| scn_nv_r2_dust2 | beastsp_r2 471680-478680 as DustMan: random battle of 471715, pile poke 30 DustBrk (0x199) + ownership byte at 471799 | 6 | 351, 0 |
| scn_nv_r2_tom2 | beastsp_r2 77540-84540 as TomahawkMan: random battle of 77573, pile poke 30 ETomahwk (0x196) + ownership byte at 77657 | 5 | 351, 0 |

Beast Out over a cross gives the cross beast (sub_8029344: Transformation 0x12 + cross - 6), whose AIAttackJumptable
actions run battle_spawnRelatedObject2Arg4, sub_801135A, sub_8011362, sub_8011FCE and sub_801462A. The Library's fifth
page (off_8124C44 states 0x1C-0x2C) needs a secret chip 0xE3-0xF1 in the library (countEventFlagChips_81207F8(5));
no route has one. The navi chips (0x190-0x199, attack family 0xA) run PlayerObjectAIAttackJumptables row 7 or 0xA
action 0xA when MegaMan is that navi (beastsp_r2 plays as TomahawkMan from 74780 and as DustMan later); rows 8 and 9
(TenguMan, GroundMan) have no base. Dropped with 0 new: scn_nv_r2_tom1 and scn_nv_r2_dust1 (boss fights: chip_use
found no turns), scn_nv_r2_dust9 (DustMan's battle-type-9 fight, battle_random) and a
link-type prompt probe from menus3 (entry 0 of menu_yesNoPromptUpdate does not reach sub_803EB14 without a link).
Suite: `tools/verify/suite.sh -j 2 --routes scn_lib_r11,scn_bx_tom,scn_bx_tengu,scn_bx_dust --tag g2_lib_bx
build-wf-discover/discover-20261205-063746/bn6f_lifted.gba` on the spare, 0 of 4 failed; `--routes scn_nv_r2_tom2,scn_nv_r2_dust2 --tag g2_nv`: 0 of 2 failed.

## Stolen panels, SumnBlk over a hole, CrosOver, beast lock-on (2026-12-05)

New chip_use input: `ahold = true` (20% of the battle presses are an A hold of 60-160 frames; in a beast form A with a chip in hand
charges it, pwrAtkRelated_readsFromJoypad_8012FC8).

| scenario | base, what changes | only here | suite |
|---|---|---|---|
| scn_pg_r9_1 | beastsp_r9 ProtoMan (209080-218080), pile: DblPoint/ColorPt (they give MegaMan's front column to the enemy, object_phaseStealPanels), then GrabBnsh, JudgeMan, GrabRvng | 26 | 451 checkpoints, 0 mismatches |
| scn_sb_r11_1 | beastsp_r11 Cybeast Falzar (66820-74820), pile: SumnBlk1-3 one per hand, `approach` 2 (the panel ahead is a Falzar hole) | 19 | 401, 0 |
| scn_co_r11_own | beastsp_r11's own random battle (54900-60900, HonyBmbr, BombCorn), pile: Django 1-3 (CrosOver) and FireHit3, AquaNdl3, ElcPuls3, RskyHny3 (MstrCros) | 13 | 301, 0 |
| scn_bl_tom | scn_bx_tom (NaviCust base, beast icon) to 75820, pile of lock-on chips, `ahold` | 4 | 500, 0 |

GrabBnsh/GrabRvng (T4 0x22) and JudgeMan (T1 0xF) act only on MegaMan's panels the enemy holds; no enemy a route fights takes
one, but ColorPt/DblPoint do it to MegaMan himself (ePanelData x=3, rows 1-2: owner 0, alliance 1). SumnBlk's block spawns only
when object_getPanelParameters of the panel ahead & 0xF800010 is 0 (a normal panel blocks it, a hole does not); CrosOver's second object
needs a free panel behind an enemy in MegaMan's row (boss fields have none). Dropped with 0 new: scn_pg_r9_2 (other hand order),
scn_co_r11_sw and scn_co_r11_gs (records 0x080AFD30, 0x080AF8A0), scn_bl_tengu, scn_bl_dust. In the scn_bl_* runs the cross pick
of turn 4 did not take (Transformation went 0 -> 0x0C, the plain Falzar beast, at 71330-71683, then 0x18), so the cross beasts' A
charge (AIAttackJumptable actions of TF 0x13/0x14/0x16, off_80117D4 0xA/0x1B/0x1D) is still open; jt_8026584 indexes 9, 0xD, 0x10,
0x12 ran, 0xA, 0xF, 0x11 did not (symbols/db battle_beastJumpLockOn_8026554).
Suite on the spare: `tools/verify/suite.sh -j 4 --routes scn_pg_r9_1,scn_sb_r11_1,scn_co_r11_own,scn_bl_tom --tag g2_b3
build-wf-discover/discover-20261205-063746/bn6f_lifted.gba`, 0 of 4 failed.

## Menus and a skipped cutscene, input only (2026-12-06)

Input only (kind `menu`, generator `key_script`): each replays its base route's own input to `start - 1`, then presses the
`script` keys every `step` frames, then the `tail` key every `tail_every` frames. No pokes.

| scenario | base, what the input does | only here | suite |
|---|---|---|---|
| scn_w4m_unl | beastsp_r1 at 221002 (MegaMan next to a purple mystery data): START, SubChip, Unlocker, A instead of talking to it | 4 (npc_conditionalChat, submenu_subchip_81242AC/8124308/8124340) | 192 checkpoints, 0 mismatches |
| scn_w4m_mail | beastsp_r11 at 60940 (PET menu): E-Mail, START opens the sort menu, each sort order, B out | 3 (sub_8127BE4, sub_812848C, battleObject_animateAndQueueOam) | 151, 0 |
| scn_w4m_comm | beastsp_r11 at 60940: Comm, LINK CBL, No to the save prompt (sub_8129EE4), WRLS ADPT then B (sub-state 0x18), CHG NAME (battle_endBattleSave, name entry) | 3 | 251, 0 |
| scn_w4m_cs_ug | beastsp_r11 at 50827: the Underground entry cutscene cutscenescript_8098284, which the route skips; here A only, so it plays | 6 (chatbox_initWindowReqAndEnqueue and the window-edge functions) | 201, 0 |
| scn_w4m_bc | beastsp_r1 at 131800 (just jacked into the Class 1-2 comp, 7,460 Z): UP+LEFT*250, LEFT*30 to the virus professor, 47 A (Buy, 2,000 Z, BtlrCard at 133246), START, KeyItem, BtlrCard, A (submenu 0x30, the virus list), then keys there | 23 (JumpTable811F7A0 +0x30, GUI types 0x37/0x41) | 297 checkpoints, 0 mismatches |
| scn_w4m_ncs | beastsp_r2 at 569126 (next to the Bug Frag trader of Undernet 2, shop 7): UP+RIGHT*3, talk, Look, buy, R (Description) on three NaviCust programs | 7 (GUI type 0x0B) | 216, 0 |

`key_script` keys may now be held and combined: `"UP+LEFT*250"` presses UP and LEFT together for 250 frames, and the next key
comes at least 254 frames later (tools/wf/wf/tools/scenario.py, `_key_script`). Walks are planned from the player position
(`--watch 0x02009F5C 8`, x and y as 16.16) against the NPC's `ns_set_coords`: UP+LEFT moves -y by 1 per frame, LEFT moves -x and -y
by 1/2 per frame.

Dropped with 0 new: scn_w4m_fold (equip LanFldr), scn_w4m_comm2, and scn_w4m_cs_jt/pv1/pv2 (the JudgeTreeComp and
PavilionComp cutscenes with the same sub_804CA90 step add nothing over scn_w4m_cs_ug). The slot-4 text archive is loaded on
every map (chatbox_selectCompTextByMap_80407C8), so the professor and the NaviCust shops are plain NPCs (symbols/db
ow_runEventStepFromStateTable, checkTextScriptEnd_8128BF0). Open: GUI 0x3A and off_804679C type 6 run only in main subsystem 0x0C
(post-ending, full library; symbols/db battle_initAIChipQueueList).
Suite on the spare: `tools/verify/suite.sh -j 3 --routes scn_w4m_unl,scn_w4m_mail,scn_w4m_comm --tag w4m_a
build-wf-discover/discover-20261205-063746/bn6f_lifted.gba`, 0 of 3 failed; `--routes scn_w4m_cs_ug --tag w4m_b`, 0 of 1 failed;
`--routes scn_w4m_bc,scn_w4m_ncs --tag w4m_c`, 0 of 2 failed.

Last updated: 2026-12-06 15:50 (America/New_York)

## Single-player battle groups, third pass: ProtoMan piles, beast A charge, navi charged shots (2026-12-06)

Prefix scn_w4b_. Cybeast Falzar (beastsp_r11) never passes the panel-ahead checks, so chips that act on what stands
ahead (navi chips, MstrCros, DeltaRay, CircusMan, Sensor, bombs) were re-run against ProtoMan: beastsp_r9's boss battle
(settings 209025, from 209080, pile written at 209109), piles from `tools/chip_scenarios.py write`. New `chip_use` inputs
(tools/wf/wf/tools/scenario.py): `ahold_from = N` (A holds only from the N-th custom screen on, so the input before it is
that of `ahold = false` and the same turns hold) and `ahold_first` (from there, half of the presses are A holds).

| scenario | kind | base (from) | what | new |
|---|---|---|---|---|
| scn_w4b_r9_c122 | boss | beastsp_r9 209080 | scn_c12_2's pile (DeltaRay, Sensor1, LifeSync, BugFix, ...) against ProtoMan | 19 |
| scn_w4b_r9_tier | boss | beastsp_r9 209080 | scn_tier_r11_1's thrown chips (BlkBomb, FlshBom1, RockCube, IceCube, BugBomb) | 14 |
| scn_w4b_r9_c121 | boss | beastsp_r9 209080 | scn_c12_1's navi chips (CrcusMan, ElmntMan, JudgeMan, ...) | 10 |
| scn_w4b_r9_c111, c113, c114 | boss | beastsp_r9 209080 | scn_c11_1, _3, _4's piles | 4, 2, 3 |
| scn_w4b_r9_bomb | boss | beastsp_r9 209080 | 30 EnergBom/MegEnBom: a bomb that misses lands with Param1 2 (sub_80C5D84, T3 0x11) | 4 |
| scn_w4b_bxa_tengu, tom | navicust | beastsp_r11 65840 | scn_bx_tengu/tom with A holds from the beast's custom screen: beast A charge, actions 0x3D / 0x4E | 4, 4 |
| scn_w4b_bxa_dustf3 | navicust | beastsp_r11 65840 | scn_bx_dust, `ahold_first` from screen 3 | 1 |
| scn_w4b_r2_dust_b | battle | beastsp_r2 471680 | as DustMan, empty custom screen, B held 300 frames x14: charged shot (row 0xA action 9) | 4 |
| scn_w4b_r2_m7_idle | battle | beastsp_r2 75660 | mode-7 Tuby battle as TomahawkMan, no input: the lose sequence (off_800896C +0xC) | 1 |
| scn_w4b_r11_erase | virus | beastsp_r11 54900 | encounter pointer 0x080af630 (EraseMan) at 54928, pile of AirShot/Wind/Fan/WindRack | 1 |

"new" is each one's share in greedy order (the first adds the most). Dropped with 0 new: the same piles c112, c115-c117 and
scn_w4b_r9_a/_b (covered by c121/c122), scn_w4b_bxa_dust, dustf5 and dustn (a pile of Cannon so the hand is null-element), scn_w4b_r11_elec (ElecMan pushed), scn_w4b_hp_r9_proto
(ProtoMan at half HP), scn_w4b_r2_m9_idle (mode 9), scn_w4b_r11_vm_a/_idle (the Virus Battle machine record at beastsp_r11).
Open groups and what they need: docs/reviews/never-run-roots.md, "Single-player battle groups, third pass".
Suite on the spare: `tools/verify/suite.sh -j 4 --routes scn_w4b_bxa_dustf3,...,scn_w4b_r9_tier --tag w4b build-wf-discover/discover-20261205-063746/bn6f_lifted.gba`
(the 12 above without r9_bomb) and `--routes scn_w4b_r9_bomb --tag w4b2`: 12 of 13 pass with 0 mismatches. **scn_w4b_r9_c122 fails:
137 of 451 checkpoints differ, the first at game frame 215360** (the 6th turn, from 214581). Code that first runs in that
part of the map: T3 0xAD (t3_0xad_80DB0E4, battle_registerFieldObject, battle_trackSelectedChipHold), T4 0x5F
(t4_0x5f_80E7624, object_chipNameScreenStep), object_resolveCollisionHit, object_updateAction, battle_objectDestroyBlinkStep.
So the port is wrong somewhere there. Not localized yet; the scenario stays as the reproducer.

Last updated: 2026-12-06 11:46 EST

### Chip-set B power attacks: scn_w4p_cs2, cs4-cs6 (2026-12-06)

BugRSwrd, BgDthThd and the four Arm chips (family 0x15, subfamily 0x26) write their Param2 into NaviStats byte 5 for the
rest of the battle (battle_updateNaviForm or object_armEffectAndSetNaviStatsByte, then battle_setRelatedObject1AttackPower).
That byte is AIData BPwrAtk: 0x21 for BugRSwrd, 0x22 BgDthThd, 0x23-0x26 PunchArm, NeedlArm, PuzzlArm, BoomrArm. A B hold
that reaches PwrAtkState 2 and is released then runs battle_dispatchBusterAtkHandler, i.e. off_80117D4[BPwrAtk]. The charge
takes 80-200 frames (powerAttackChargeTimes_8020404), more than the 60-160 frame `bmix` holds of the 2026-12-05 probe
(scn_cs_1..3), so `bmix_hold = [MIN, MAX]` (new, default [60, 160]) sets the hold length. These scenarios use 205-235.
The pile is a hand of five per chip: the chip and four Cannon *, then two hands of Cannon, so the chip's BPwrAtk stays
for several turns of holds. All four are based on beastsp_r11 66820 (boss, ownership bytes poked).

| scenario | hands | handlers run | new |
|---|---|---|---|
| scn_w4p_cs2 | BugRSwrd, BgDthThd, PunchArm, NeedlArm, PuzzlArm in one hand (BgDthThd used last) | 0x22 sub_8011E78 | 1 |
| scn_w4p_cs4 | BugRSwrd, then PunchArm | 0x21 sub_8011E40, 0x23 sub_8011EAC | 1 (+1 shared with cs6) |
| scn_w4p_cs5 | NeedlArm, then PuzzlArm | 0x24 sub_8011ED0, 0x25 battle_resetAIAttackVars | 2 |
| scn_w4p_cs6 | BoomrArm, then BugRSwrd | 0x26 sub_8011F10, 0x21 | 1 |

Dropped: scn_w4p_cs1 (cs2's pile, adds nothing over cs2); scn_w4p_cs3 (one chip per hand, but five chips a turn left no
time for the holds before the last turn: 0 new); scn_w4p_snake1 (virus field, 30 Snake: the chip was never used,
useChipRelated_80127C0 did not run; Snake needs holes in MegaMan's area, see docs/reviews/never-run-roots.md, "Open after
the w4p pass").
Suite on the spare, port build-wf-discover/discover-20261205-063746/bn6f_lifted.gba: `tools/verify/suite.sh -j 3 --routes
scn_w4p_cs4,scn_w4p_cs5,scn_w4p_cs6 --tag w4p_a`, 0 of 3 failed (451 checkpoints each, 0 mismatches); `--routes scn_w4p_cs2
--tag w4p_b`, 0 of 1 failed.

Last updated: 2026-12-06 11:29 EST

## LifeSync in a virus battle, GreatYo (scn_w5b_, 2026-12-06)

| scenario | kind | base (from) | what | new |
|---|---|---|---|---|
| scn_w5b_r11_life | virus | beastsp_r11 54900 | encounter pointer 0x080af8a0 (Gunner v3 x2, Swordy v3) at 54928, pile of 30 LifeSync (0xBF '*', ownership byte poked) at 55011: sub_80E72C8 spawns T4 0x60 only when GetBattleEffects & 9 is clear, which no boss battle has | 6 |
| scn_w5b_r9_yoyo | boss | beastsp_r9 209080 | 30 GreatYo (0x154 '*'): AIAttackJumptable action 8 at tier 1 (subfamily 1), ai_enemyFrontStepStrike's T4 0x70 | 7 |

Dropped with 0 new: scn_w5b_r9_dustsp (30 DustMan[SP]), scn_w5b_r11_bass0/3 (Bass 0x16D / 0x170 at half HP, encounter
records 0x080af6f0 / 0x080af700 plus enemy_hp). Suite on the spare: `tools/verify/suite.sh -j 2 --routes scn_w5b_r11_life,scn_w5b_r9_yoyo
--tag w5b build-wf-discover/discover-20261205-063746/bn6f_lifted.gba`: 301 and 301 checkpoints, 0 mismatches.
Open groups: docs/reviews/never-run-roots.md, "Single-player battle groups, fourth pass".

Last updated: 2026-12-06 12:20 EST

## Unrun-code pilot: skipped cutscenes, a complete save, link navis, written scripts (scn_u1_, 2026-12-30)

Pilot of plan step 11 (docs/reviews/2026-12-07-project-assessment.md §6). Two new kinds in `wf scenario`:

- `story`: writes event flags (eEventFlags, 0x02001C88) that a save can hold.
- `script`: writes a map or cutscene script into unused RAM (0x0203F900 up) and sets
  eMapScriptState.SecondaryContinuousMapScriptPtr (0x02011E70), so the game's own interpreters run it.
  `tools/script_scenarios.py` holds the scripts and writes the TOMLs.

"new" counts live functions that no route or session entered (2,292 before), greedily in this order.

| scenario | what | state | new |
|---|---|---|---|
| scn_u1_ending | the ending (beastsp_r11, frame 85108) with the library flags full: main subsystem 0x0C, the complete-save picture | a finished save | 98 |
| scn_u1_script | the map, cutscene, camera and NPC script commands no route runs, once each | synthetic: almost no ROM script uses them | 88 |
| scn_u1_ground, scn_u1_tengu | `change_navi`, then one of the map's random battles, with 30 of the navi's chip, B holds and B+LEFT | the story gives both navis, on other maps | 23, 18 |
| scn_u1_cs_ecbc, scn_u1_cs_drill | cutscenes the speedrun skips with SELECT, played to their end; no poke | real | 7, 7 |

Together 241. Not entered: owMapObject_storyExplosionFree_80A9A04 (state 8 of map object 0x1F, which its own handlers never set).

A script started while the PET menu is open waits until it closes, so the poke must land while the player walks (frame 54915 here).
Dropped with 0 new: cutscenescript_808E930 (beastsp_r2a, 166311). CutsceneScriptStory19 (beastsp_r1, 23567) added only
write_byte, which scn_u1_script also runs.

Suite: `tools/verify/suite.sh -j 3 --routes scn_u1_ending,scn_u1_script,scn_u1_ground,scn_u1_tengu,scn_u1_cs_ecbc,scn_u1_cs_drill
cport/build/bn6f_lifted.gba`: 0 of 6 failed, 0 mismatches.

Last updated: 2026-12-30 09:00 EST

## Unrun code, second round: text commands, map objects, menus (scn_u2_, 2026-12-30)

"new" counts live functions that no route, session or scn_u1_ scenario entered (2,051 before), in this order.

| scenario | kind | what | state | new |
|---|---|---|---|---|
| scn_u2_text | script | a text archive in unused RAM with the text commands no route runs | synthetic | 61 |
| scn_u2_objects | script | 23 kinds of map object spawned and freed, the action list of object 8, player commands | synthetic | 59 |
| scn_u2_navi | script | Navi Link entries, three fullscreen backgrounds, the free camera, functions of four cutscenes called as those call them | synthetic | 34 |
| scn_u2_soul | menu | Underground: the last soul weapon chosen where the speedrun uses the first; the attack fails and the ghost strikes back | real play, input only | 14 |
| scn_u2_name | menu | the folder list's CHG NAME screen: empty name refused, letters, OK, End | real play, input only | 25 |
| scn_u2_library | story | the library's fifth page, with the flags of the secret chips 0xE3 to 0xF1 | a finished save | 7 |

Together 200. Kind `script` may now also poke eChatbox.TextParam1 (0x02009D1C); scn_u2_text needs it for two commands.
In scn_u2_library the original itself shows empty lists and counts of 0 from the fifth page on; the port does the same.

Cannot be tested: text commands 0xFA 0x02, 0xFA 0x0D and 0xFE 0x0E never advance the script pointer, so the interpreter loops.
ts_start_map (0xFB 0x0B) ends in the empty entry 0x40 of main_subsystemJumpTable: the original hangs at frame 61415, so
scn_u2_text stops at 61412. Dropped with 0 new: map objects 0x17 and 0x1B; map object 0x0D crashes the original with parameter 0.

Suite: `tools/verify/suite.sh -j 3 --routes scn_u2_text,scn_u2_objects,scn_u2_navi,scn_u2_soul,scn_u2_name,scn_u2_library
cport/build/bn6f_lifted.gba`: 0 of 6 failed, 0 mismatches.

Last updated: 2026-12-30 10:43 EST

## Unrun code, third round: object records written into the running game (scn_u3_, 2026-12-31)

Kind `object`: `tools/object_scenarios.py` writes battle object records or menu sprite records, each with the table entry (index,
CurState, CurAction, CurPhase) that leads to an unrun function. The entries are in tools/traces/scenarios/scn_u3_specs.json.
"new" counts live functions no route entered (1,656 before), in this order.

| scenario | what | state | new |
|---|---|---|---|
| scn_u3_objects | 44 table entries of T1, T3 and T4 battle objects in beastsp_r11's boss battle | synthetic | 157 |
| scn_u3_ghost | free handlers of 12 sprite kinds in the Underground (records at 0x02011860) | synthetic | 12 |
| scn_u3_menu | free handlers of 30 menu sprite kinds (eStructArr2008450) | synthetic | 30 |

Together 199. Not in the suite, because they mismatch and the cause is not known: scn_u3_actors (first at game frame 67740) and
scn_u3_cross (67480, just after MegaMan, given AI index 1 without the cross, is hit). Reproduce, with WF_REPO set to the tree:
`./wf scenario build scn_u3_cross`, then `tools/verify/suite.sh --routes scn_u3_cross cport/build/bn6f_lifted.gba`.

Last updated: 2026-12-31 08:53 EST
