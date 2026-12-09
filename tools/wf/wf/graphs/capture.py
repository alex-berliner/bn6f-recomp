"""Capture the original game's own calls of some functions (the inputs that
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
window), and a replay is deterministic, so capturing again writes the same files."""
from pathlib import Path

from pydantic import BaseModel

from wf.burr_typed import Finished, Graph, Transition, Workflow
from wf.routes import LONG_ROUTES, trace_run
from wf.tools.capture import capture_on_routes, routes_executing
from wf.types import CapturedCalls, FunctionName, Result, Route, SnapshotDir

PROJECT = "recomp-capture"


def capture_graph() -> Graph["CaptureState"]:
    return workflow.graph(
        first=assign_routes,
        ends=[write_report],
        transitions=[
            Transition(after=assign_routes, go_to=capture_calls_on_routes, when=some_route_runs_them),
            Transition(after=assign_routes, go_to=write_report, when=no_route_runs_them),
            Transition(after=capture_calls_on_routes, go_to=write_report),
        ],
    )


def run_capture(start: "CaptureState", run_id: str, tracked: bool = True) -> "CaptureReport":
    outcome = capture_graph().start(start, run_id, tracked=tracked)
    if not isinstance(outcome, Finished) or outcome.state.report is None:
        raise RuntimeError(f"capture run {run_id} finished without a report")
    return outcome.state.report


# ── the run's state ────────────────────────────────────────────────────

class RouteAssignment(Result):
    """The functions whose calls are captured on one route."""
    route: Route
    functions: tuple[FunctionName, ...]


class CaptureReport(Result):
    snapshots: SnapshotDir
    routes: tuple[RouteAssignment, ...]
    captured: tuple[CapturedCalls, ...]
    never_called: tuple[FunctionName, ...]  # no route runs them, or no call in the window: not checkable


class CaptureState(BaseModel):
    run_dir: Path
    functions: tuple[FunctionName, ...]
    snapshots: SnapshotDir                       # where the calls are saved, one directory per function
                                                 # (the store, build-snapshots; tests use their own)
    candidate_routes: tuple[Route, ...]          # routes to choose from (wf.routes.TRACE_RUNS: all of them)
    calls_per_function: int = 40
    jobs: int = 6                                # replays at once, over all routes
    assignments: tuple[RouteAssignment, ...] | None = None
    captured: tuple[CapturedCalls, ...] = ()
    report: CaptureReport | None = None


workflow = Workflow[CaptureState](CaptureState, project=PROJECT)


# ── steps ──────────────────────────────────────────────────────────────

class AssignInput(Result):
    functions: tuple[FunctionName, ...]
    candidate_routes: tuple[Route, ...]
    run_dir: Path


class AssignOutput(Result):
    assignments: tuple[RouteAssignment, ...]


@workflow.step
def assign_routes(given: AssignInput) -> AssignOutput:
    """Give each function a route that runs it: repeatedly take the route that runs the most still unassigned.
    The long routes (replayed in windows) only get what no other route runs."""
    executed = routes_executing(given.functions, given.candidate_routes, given.run_dir)
    by_name = {route.name: route for route in given.candidate_routes}
    long_names = {route.name for route in LONG_ROUTES} | {trace_run(route).name for route in LONG_ROUTES}
    left = set(given.functions)
    assignments: list[RouteAssignment] = []
    for tier in ({name: run for name, run in executed.items() if name not in long_names},
                 {name: run for name, run in executed.items() if name in long_names}):
        while left:
            best = max(tier, key=lambda name: len(tier[name] & left), default=None)
            if best is None or not tier[best] & left:
                break
            chosen = tier[best] & left
            assignments.append(RouteAssignment(route=by_name[best],
                                               functions=tuple(f for f in given.functions if f in chosen)))
            left -= chosen
    return AssignOutput(assignments=tuple(assignments))


class CaptureInput(Result):
    snapshots: SnapshotDir
    assignments: tuple[RouteAssignment, ...]
    calls_per_function: int
    jobs: int
    run_dir: Path


class CaptureOutput(Result):
    captured: tuple[CapturedCalls, ...]


@workflow.step
def capture_calls_on_routes(given: CaptureInput) -> CaptureOutput:
    """Replay each assigned route's windows on the original game (`jobs` at a time) and save the first calls of
    its functions."""
    return CaptureOutput(captured=capture_on_routes(
        given.snapshots, tuple((assignment.route, assignment.functions) for assignment in given.assignments),
        given.calls_per_function, given.jobs, given.run_dir))


class ReportInput(Result):
    functions: tuple[FunctionName, ...]
    snapshots: SnapshotDir
    assignments: tuple[RouteAssignment, ...]
    captured: tuple[CapturedCalls, ...]


class ReportOutput(Result):
    report: CaptureReport


@workflow.step
def write_report(given: ReportInput) -> ReportOutput:
    """Say where the calls are and which functions were never called."""
    called = {entry.function for entry in given.captured if entry.calls > 0}
    return ReportOutput(report=CaptureReport(
        snapshots=given.snapshots, routes=given.assignments, captured=given.captured,
        never_called=tuple(function for function in given.functions if function not in called)))


# ── decisions ──────────────────────────────────────────────────────────

def some_route_runs_them(state: CaptureState) -> bool:
    return bool(state.assignments)


def no_route_runs_them(state: CaptureState) -> bool:
    return not state.assignments
