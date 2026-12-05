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
    generator = "battle_random"   # tools/chipsweep.py battle_input: biased random battle input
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
