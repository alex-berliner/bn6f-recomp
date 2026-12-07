# intervene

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

![intervene](intervene.png)

Runs are tracked in the Burr UI under project `recomp-intervene`.

## Steps

### `resolve_function` (step)

Name/address -> bn6f ELF; refuse ARM/RAM/short functions (brief: skip as `unsupported`).

- reads: `function_name: FunctionName`, `notes: tuple[ToolMessage, ...]`
- produces: `address: GuestAddress`, `function_size: int`, `notes: tuple[ToolMessage, ...]`
- then: `find_and_cache`

### `find_and_cache` (step)

Bisect mgba_run --count-entry on the route to find the first game frame the
function executes; save an mGBA state at (frame - lead_in) so the patched ROM
loads from the same machine state baseline does.

- reads: `function_name: FunctionName`, `route: RouteName`, `frames: int`, `lead_in_frames: int`, `notes: tuple[ToolMessage, ...]`
- produces: `notes: tuple[ToolMessage, ...]`, `address: GuestAddress`
- then: `run_intervention` when `found_a_frame`; `write_artifacts` when `no_execution_found`

### `run_intervention` (step)

Patch the ROM, replay baseline + patched from the cached state, observe anchors.

- reads: `run_dir: Path`, `function_name: FunctionName`, `address: GuestAddress`, `function_size: int`, `intervention: str`, `intervention_k: int | None`, `route: RouteName`, `frames: int`, `lead_in_frames: int`, `notes: tuple[ToolMessage, ...]`
- produces: `record: RunRecord | None`, `notes: tuple[ToolMessage, ...]`, `wall_seconds: float`
- then: `validate_null` when `is_a_real_intervention`; `write_artifacts` when `is_the_null_run`

### `write_artifacts` (step)

A run-level report.tsv with one row per (function, intervention) and one per null.

- reads: `run_dir: Path`, `function_name: FunctionName`, `address: GuestAddress`, `intervention: str`, `intervention_k: int | None`, `route: RouteName`, `frames: int`, `lead_in_frames: int`, `deterministic: bool`, `record: RunRecord | None`, `null_record: RunRecord | None`, `wall_seconds: float`, `notes: tuple[ToolMessage, ...]`
- produces: nothing
- then: the run ends

### `validate_null` (step)

For real interventions (skip / return:K), the route/window must be deterministic:
run `null` on the same function+route and confirm zero anchor differences.

- reads: `run_dir: Path`, `function_name: FunctionName`, `address: GuestAddress`, `function_size: int`, `intervention: str`, `intervention_k: int | None`, `route: RouteName`, `frames: int`, `lead_in_frames: int`, `record: RunRecord | None`, `notes: tuple[ToolMessage, ...]`
- produces: `record: RunRecord | None`, `null_record: RunRecord | None`, `deterministic: bool`, `notes: tuple[ToolMessage, ...]`
- then: `write_artifacts`
