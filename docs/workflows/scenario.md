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
