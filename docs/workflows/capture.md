# capture

Capture the original game's own calls of some functions (the inputs that
difftest and the CPU oracle check conversions on): give each function a
recorded route that executes it (as few routes as possible), replay those
routes on the original in parallel, save the first calls of each function.
A route is the original's replay that tools/verify/suite.sh makes (its trace
from frame 0 with its .sav and .poke; sections and scenarios included, one
replay per trace), so the calls are the ones the suite's runs make. A route
with an execution map is stepped only through a window around each function's
first call, started from the route's cached state before it.
The calls go into the snapshot store, build-snapshots/FUNCTION, next to what
earlier captures saved there: one file per call, named by its route (and
window), and a replay is deterministic, so capturing again writes the same files.

![capture](capture.png)

Runs are tracked in the Burr UI under project `recomp-capture`.

## Steps

### `assign_routes` (step)

Give each function a route that runs it: repeatedly take the route that runs the most still unassigned.
The long routes (replayed in windows) only get what no other route runs.

- reads: `functions: tuple[FunctionName, ...]`, `candidate_routes: tuple[Route, ...]`, `run_dir: Path`
- produces: `assignments: tuple[RouteAssignment, ...]`
- then: `capture_calls_on_routes` when `some_route_runs_them`; `write_report` when `no_route_runs_them`

### `capture_calls_on_routes` (step)

Replay each assigned route's windows on the original game (`jobs` at a time) and save the first calls of
its functions.

- reads: `snapshots: SnapshotDir`, `assignments: tuple[RouteAssignment, ...]`, `calls_per_function: int`, `jobs: int`, `run_dir: Path`
- produces: `captured: tuple[CapturedCalls, ...]`
- then: `write_report`

### `write_report` (step)

Say where the calls are and which functions were never called.

- reads: `functions: tuple[FunctionName, ...]`, `snapshots: SnapshotDir`, `assignments: tuple[RouteAssignment, ...]`, `captured: tuple[CapturedCalls, ...]`
- produces: `report: CaptureReport`
- then: the run ends
