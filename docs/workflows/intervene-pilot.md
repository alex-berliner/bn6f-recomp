# intervene-pilot

Causal checks of function names: break a function on purpose and watch what the machine does.

A name like `drawHpBar` is a claim about what a function does. `wf investigate` asks a
model to read the claim off the assembly; this workflow does not ask. It patches the ROM
(skip the function, return a constant, or rewrite the entry with its own bytes as a
determinism control), replays the original and the patched ROM from the *same* cached
emulator state on the *same* recorded trace, and diffs the machine's visible state every
game frame: OAM, palettes, VRAM, the display and sound I/O registers, and the screen
itself. Resolve the function in bn6f.elf (refusing ARM, RAM-resident and too-short
targets it cannot patch honestly), bisect mgba_run for the first frame the route calls
it, cache a state just before that frame, then patch and observe. Every verdict is gated
on a `null` run: it must show zero differences, or the route/window is nondeterministic
and the run proves nothing. `wf intervene` does one function; `wf intervene-pilot` runs
24 named plus 24 random reached functions as null + skip + return:0 + return:1 and writes
one table. Nothing under symbols/db or bn6f is touched; the orchestrator (`wf record`)
applies what a human accepts from the table.

  python -m wf intervene --function NAME_OR_ADDR --intervention skip|null|return:K
                         [--route R|auto] [--frames N]
  python -m wf intervene-pilot [--route R|auto] [--frames N] [--random N] [--jobs J]

`--route auto` reads the facts layer (build/facts/by_address/0xADDR.json), which records
for every function which routes execute it, and takes the shortest one. The first-frame
search then covers the whole route from cached states, so a function that first runs 900
frames in is found instead of being reported "not reached".

Interventions are ROM patching only — no emulator C changes, no savestate editing.
See docs/workflows/intervene-notes.md for the anchors, the predicate language, the
hang semantics and the pilot's results.

![intervene-pilot](intervene-pilot.png)

Runs are tracked in the Burr UI under project `recomp-intervene-pilot`.

## Steps

### `select_pilot_targets` (step)

The named functions in order, then the random tail (already drawn from the
reached set by the caller, so every pilot row is a function some recording runs).

- reads: `named: tuple[FunctionName, ...]`, `random: tuple[FunctionName, ...]`
- produces: `selected_named: tuple[FunctionName, ...]`, `selected_random: tuple[FunctionName, ...]`
- then: `run_pilot_trials` when `pilot_has_targets`; `write_pilot_artifacts` when `pilot_has_none`

### `run_pilot_trials` (step)

For each selected function: find the first frame it executes on the shortest
route that reaches it (once), then run null + skip + return:0 + return:1 from the
same cached state. One JSON per (function, intervention); pilot.tsv summarises
deterministic / hung / first_executed / anchor differences.

The random half is drawn from `random_pool` in order and stops at the first
`random_want` the routes actually enter -- the facts layer's `reached` flag is
generous (it credits a function's whole range, so a symbol whose tail runs as a
shared tail of something else reads as reached although nothing branches to its
entry), and a row with no route to run on is not a row.

The route's states are cached once, up front, per route in play, because the
whole-route first-frame search and every run of every function on that route share
them (caching them from several threads at once would race and duplicate a
20-minute pass over `beastsp`).

The trials are independent (each its own mgba_run invocation, its own patched ROM
in its own temp directory, its own artifact directory), so they fan out across a
thread pool. Results are re-ordered to the selection order before returning, so
pilot.tsv does not depend on completion order.

- reads: `run_dir: Path`, `selected_named: tuple[FunctionName, ...]`, `random_pool: tuple[FunctionName, ...]`, `random_want: int`, `route: RouteName`, `routes_by_name: dict[str, RouteName]`, `frames: int`, `jobs: int`
- produces: `results: dict[str, RunRecord]`, `null_results: dict[str, RunRecord]`, `selected_random: tuple[FunctionName, ...]`, `notes: tuple[ToolMessage, ...]`
- then: `write_pilot_artifacts`

### `write_pilot_artifacts` (step)

A pilot.tsv with one row per (function, intervention): the route the facts layer
chose, whether the run was deterministic, whether it hung and *which side* hung,
mGBA's illegal-opcode count on each side (the crash evidence), the first frame the
function executed, and the first anchor that differed.

- reads: `run_dir: Path`, `selected_named: tuple[FunctionName, ...]`, `selected_random: tuple[FunctionName, ...]`, `route: RouteName`, `frames: int`, `results: dict[str, RunRecord]`, `null_results: dict[str, RunRecord]`, `notes: tuple[ToolMessage, ...]`
- produces: nothing
- then: the run ends
