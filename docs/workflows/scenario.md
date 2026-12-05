# scenario

A scenario is a short test route that starts in the middle of a recorded route, right before a battle, changes
one thing with a poke (another battle-settings record, a folder, a boss) and plays scripted input, so that game
code no recorded route runs gets executed and compared, port against original. It is an ordinary route in
tools/traces/routes.tsv with a `from` frame; tools/suite.sh replays it with the RAM handoff
(docs/handoff_report.md), so a 2000-frame battle costs a few seconds, not a replay of the whole base route.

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
    tools/suite.sh --routes NAME PORT.gba         # lockstep.sh --from FROM --to END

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

Measured with `tools/coverage.py target --spare --by-route` on the spare's maps (baseline 4,193 never-run
target functions, now 4,181). "new" = target functions no route and no earlier scenario enters.
All ten: port build-wf-discover/discover-20261205-063746 against the original, `tools/suite.sh -j 16`, 0 mismatches.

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

Measured with `tools/coverage.py target --spare --by-route`: never-run target functions 3,832 before, 2,262 after (goal at
most 1,922). "new" = target functions no route and no other scenario enters. Port build-wf-discover/discover-20261205-063746
against the original, `tools/suite.sh -j 16`: every scenario below 0 mismatches (451 checkpoints for the boss scenarios, 301 for the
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
