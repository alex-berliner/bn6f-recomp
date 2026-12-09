"""Start workflows, answer the ones waiting at a pause point, see where every
run is, and regenerate the docs. From anywhere in the repo, `./wf ARGS` (the
launcher at the root) is `python -m wf ARGS` with this folder's venv.

  python -m wf discover [--count N] [--exclude NAME]... [--names NAME]... [--message-file FILE] [--spare USER@HOST]
                        [--frames N] [--jobs N] [--suite-jobs N]
                       # one whole symbol-discovery batch: pick, draft (pause), intervene on the spare box, judge
                       # (pause), stage bn6f, stage recomp, suite on the spare box, land. Answer each pause with
                       # `wf answer RUN_ID ANSWER.json`; docs/workflows/discover.md
  python -m wf scenario build|map|calibrate|enemies NAME... | --all [--spare [USER@HOST]]
                       # scripted test routes (tools/traces/scenarios/NAME.toml): build = the route files and its
                       # routes.tsv line; map = its execution map for [from, to]; docs/workflows/scenario.md
  python -m wf intervene-routes FUNCTION...      # the shortest recorded route whose execution map enters each one (TSV)
  python -m wf verify  [--function NAME]... [--all-readable] [--snapshots DIR] [--route NAME]... [--battle-code]
                       [--trials N]   # it says first what it will compare: no functions, no difftest or oracle
  python -m wf capture --function NAME... | --functions-from FILE [--route NAME]... [--calls N] [--jobs N]
                       # into build-snapshots/NAME, from the original's replays that the route suite makes
  python -m wf intervene   --function NAME_OR_ADDR [--intervention skip|return:K|null]
                           [--route R] [--frames N]
                       # mGBA intervention runner: patch a function, replay baseline+patched from a
                       # cached state on the same trace, observe OAM/palette/VRAM/I-O/screen. Patched
                       # ROMs under build/intervene/patched-roms; per-run JSON under build/intervene/RUN_ID/
  python -m wf intervene-pilot [--route R] [--frames N] [--random N]
                       # 12 named + N random functions, null + skip each on the route. Pilot table
                       # at build/intervene/RUN_ID/pilot.tsv (and pilot.md).
  python -m wf facts [--only NAME]... [--states K=8] [--jobs J=6] [--limit N]
                       # the runtime-facts layer, for every lifted function: what the ORIGINAL game did
                       # at runtime, from the recordings alone (route coverage, runtime callers, and
                       # K captured calls replayed in mGBA). No model is called. Output to
                       # build/facts (by_address/0x08XXXXXX.json per function + coverage.tsv +
                       # progress.txt); regenerable, never committed, and cached per function.
  python -m wf record  [--symbol NAME]... [--rename OLD NEW]... [--pending] --message-file FILE
  python -m wf waiting RUN_ID              # what a paused run needs
  python -m wf answer  RUN_ID ANSWER.json  # give it, and carry on
  python -m wf retry   RUN_ID              # carry on a failed or interrupted run from where it stopped
  python -m wf status
  python -m wf freeze  --reason WHY        # installs, renames and commits wait (models go on); returns once
  python -m wf thaw                        #   the ones under way are done; thaw lets them go on
  python -m wf archive [--dry-run]         # copy the text logs of the runs symbols/db cites to build-wf-archive
  python -m wf docs [OUT_DIR]

Every run is tracked for the Burr UI (`tools/wf/.venv/bin/burr --no-open
--no-copy-demo_data --host 0.0.0.0`, port 7241); tool logs go to
build-wf-runs/RUN_ID; what all runs share (locks, provider outages, the install
freeze) is in build-wf-state.
"""
import argparse
import hashlib
import json
import time
from pathlib import Path
from typing import Literal

from pydantic import BaseModel, Field, TypeAdapter

from wf.burr_typed import Finished, Paused
from wf.describe import write_docs
from wf.graphs.capture import CaptureState, run_capture
from wf.graphs.record import RecordState, record_graph
from wf.graphs.verify import VerifyReport, VerifyState, all_readable, run_verify, what_it_checks
from wf.graphs.facts import FactsState, run_facts, summarise_report
from wf.tools.facts import DEFAULT_STATES as DEFAULT_FACTS_STATES
from wf.tools.facts import DEFAULT_JOBS as DEFAULT_FACTS_JOBS
from wf.tools.facts import DEFAULT_LIMIT as DEFAULT_FACTS_LIMIT
from wf.tools.facts import FACTS
from wf.repo import REPO, RUNS, SNAPSHOTS
from wf.tools.archive import ARCHIVE, archive_cited_runs
from wf.tools.locks import freeze_installs, install_freeze, thaw_installs
from wf.routes import ALL_ROUTES, TRACE_RUNS, route_named, trace_run
from wf.status import all_runs, workflow_of_run
from wf.types import FunctionName, Rename, Route, RouteName, SnapshotDir, SymbolName


class VerifyCommand(BaseModel):
    command: Literal["verify"]
    functions: tuple[FunctionName, ...] = Field(alias="function")
    all_readable: bool
    snapshots: SnapshotDir | None
    routes: tuple[RouteName, ...] = Field(alias="route")
    battle_code: bool
    trials: int


class CaptureCommand(BaseModel):
    command: Literal["capture"]
    functions: tuple[FunctionName, ...] = Field(alias="function")
    functions_from: Path | None = None
    routes: tuple[RouteName, ...] = Field(alias="route")
    calls: int
    jobs: int


class InterveneCommand(BaseModel):
    command: Literal["intervene"]
    function: str = Field(alias="function")            # a single bn6f name or hex address
    intervention: str
    intervention_k: int | None = None
    route: str = "wander"
    frames: int = 120


class InterveneRoutesCommand(BaseModel):
    command: Literal["intervene-routes"]
    functions: tuple[str, ...]


class DiscoverCommand(BaseModel):
    command: Literal["discover"]
    count: int
    exclude: tuple[SymbolName, ...]
    names: tuple[SymbolName, ...]
    message_file: Path | None = None
    spare: str | None = None
    frames: int
    jobs: int
    suite_jobs: int


class IntervenePilotCommand(BaseModel):
    command: Literal["intervene-pilot"]
    route: str = "auto"
    frames: int = 120
    random: int = 24
    only: list[str] = Field(default_factory=list)
    jobs: int = 8
    seed: int | None = None


class FactsCommand(BaseModel):
    command: Literal["facts"]
    only: tuple[FunctionName, ...] = Field(alias="only")
    states: int
    jobs: int
    limit: int


class RecordCommand(BaseModel):
    command: Literal["record"]
    symbols: tuple[SymbolName, ...] = Field(alias="symbol")
    renames: tuple[tuple[SymbolName, SymbolName], ...] = Field(alias="rename")
    pending: bool
    message_file: Path


class WaitingCommand(BaseModel):
    command: Literal["waiting"]
    run_id: str


class AnswerCommand(BaseModel):
    command: Literal["answer"]
    run_id: str
    answer_file: Path


class RetryCommand(BaseModel):
    command: Literal["retry"]
    run_id: str


class StatusCommand(BaseModel):
    command: Literal["status"]


class FreezeCommand(BaseModel):
    command: Literal["freeze"]
    reason: str


class ThawCommand(BaseModel):
    command: Literal["thaw"]


class ArchiveCommand(BaseModel):
    command: Literal["archive"]
    dry_run: bool


class DocsCommand(BaseModel):
    command: Literal["docs"]
    out_dir: Path


class ScenarioCommand(BaseModel):
    command: Literal["scenario"]
    action: Literal["build", "map", "calibrate", "enemies"]
    names: tuple[str, ...]
    all: bool
    spare: str | None = None      # map: on the spare box ("" = the default one)
    at: str | None = None         # enemies: the game frames to read, comma separated


Command = (VerifyCommand | CaptureCommand | FactsCommand
           | InterveneCommand | IntervenePilotCommand | InterveneRoutesCommand | DiscoverCommand
           | RecordCommand | WaitingCommand | AnswerCommand | RetryCommand | StatusCommand | FreezeCommand | ThawCommand
           | ArchiveCommand | DocsCommand | ScenarioCommand)


def main() -> None:
    command = parse_command()
    match command:
        case VerifyCommand():
            start_verify(command)
        case CaptureCommand():
            start_capture(command)
        case InterveneCommand():
            start_intervene(command)
        case IntervenePilotCommand():
            start_intervene_pilot(command)
        case InterveneRoutesCommand():
            start_intervene_routes(command)
        case DiscoverCommand():
            start_discover(command)
        case FactsCommand():
            start_facts(command)
        case RecordCommand():
            start_record(command)
        case WaitingCommand():
            show_waiting(command.run_id)
        case AnswerCommand():
            answer(command)
        case RetryCommand():
            print_outcome(workflow_of_run(command.run_id).graph().retry(command.run_id))
        case StatusCommand():
            show_status()
        case FreezeCommand():
            freeze = freeze_installs(command.reason)
            print(f"installs frozen since {freeze.since:%m-%d %H:%M} ({freeze.reason}); none under way. "
                  "`wf thaw` lets them go on.")
        case ThawCommand():
            thawed = thaw_installs()
            print(f"thawed: installs frozen since {thawed.since:%m-%d %H:%M} ({thawed.reason}) go on" if thawed
                  else "installs were not frozen")
        case ArchiveCommand():
            show_archive(command.dry_run)
        case DocsCommand():
            for path in write_docs(command.out_dir):
                print(f"wrote {path}")
        case ScenarioCommand():
            start_scenario(command)


# ── starting runs ──────────────────────────────────────────────────────

def start_verify(command: VerifyCommand) -> None:
    functions = command.functions + (all_readable() if command.all_readable else ())
    run_id, run_dir = new_run("verify")
    start = VerifyState(run_dir=run_dir, functions=tuple(dict.fromkeys(functions)), snapshots=command.snapshots,
                        routes=routes_named(command.routes), battle_code=command.battle_code, trials=command.trials)
    print(f"{run_id} {what_it_checks(start)}")
    print_report(run_verify(start, run_id))


def capture_route(name: RouteName) -> Route:
    """A route to capture on: a trace's replay by its name (beastsp_r6), or a routes.tsv route's (beastsp_r6b)."""
    return next((run for run in TRACE_RUNS if run.name == name), None) or trace_run(route_named(name))


def start_capture(command: CaptureCommand) -> None:
    listed = tuple(FunctionName(line.split()[0]) for line in command.functions_from.read_text().splitlines()
                   if line.strip()) if command.functions_from else ()
    functions = tuple(dict.fromkeys(command.functions + listed))
    if not functions:
        raise SystemExit("wf capture: no functions (--function NAME or --functions-from FILE)")
    run_id, run_dir = new_run("capture")
    start = CaptureState(run_dir=run_dir, functions=functions, snapshots=SnapshotDir(SNAPSHOTS),
                         candidate_routes=tuple(map(capture_route, command.routes)) if command.routes else TRACE_RUNS,
                         calls_per_function=command.calls, jobs=command.jobs)
    print_json(run_capture(start, run_id))




def start_intervene(command: InterveneCommand) -> None:
    """`wf intervene`: patch one function, replay baseline+patched, observe anchors."""
    from wf.graphs.intervene import (InterveneState, PROJECT, run_intervene)
    from wf.tools.intervene import (InterventionKind, find_function, pick_route)
    run_id, run_dir = new_run("intervene")
    kind, k = InterventionKind.parse(command.intervention, command.intervention_k)
    route = command.route
    if route == "auto":
        # Pick the shortest route that calls this function (the .edges files).
        finfo = find_function(command.function)
        picked = pick_route(finfo)
        if picked is not None:
            route = str(picked.name)
    start = InterveneState(run_dir=run_dir, function_name=command.function,
                            intervention=InterventionKind.canonical(kind),
                            intervention_k=k,
                            route=route, frames=command.frames)
    final = run_intervene(start, run_id)
    print(f"{run_id} ({command.function}, {command.intervention}, {route}, {command.frames} frames)")
    if final.notes:
        for note in final.notes:
            print(f"  {note}")
    print(f"artifacts: {run_dir / 'report.tsv'}")
    print(f"per-run json: {run_dir / command.function / 'result.json'}")


def start_intervene_routes(command: InterveneRoutesCommand) -> None:
    """`wf intervene-routes`: for each function (name or hex address) the shortest recorded route whose
    execution map enters it, as TSV: FUNCTION, ROUTE (- for none), SEGMENT, NOTE. Builds the cached states and
    execution maps of the routes it has to look at (once; later runs reuse them)."""
    import gamepaths
    from wf.tools.intervene import pick_routes_by_exec_map
    picks = pick_routes_by_exec_map(command.functions, mgba_run=Path(gamepaths.MGBA_RUN), bios=Path(gamepaths.GBA_BIOS))
    for given, pick in zip(command.functions, picks):
        segment = "-" if pick.segment is None else str(pick.segment)
        print(f"{given}\t{pick.route or '-'}\t{segment}\t{pick.note}")


def start_discover(command: DiscoverCommand) -> None:
    """`wf discover`: one symbol-discovery batch as one graph; stops at the draft pause point."""
    from wf.graphs.discover import DiscoverState, discover_graph
    run_id, run_dir = new_run("discover")
    start = DiscoverState(run_dir=run_dir, count=command.count, exclude=command.exclude, names=command.names,
                          message=command.message_file.read_text() if command.message_file else "",
                          spare=command.spare or "", frames=command.frames, jobs=command.jobs,
                          suite_jobs=command.suite_jobs)
    print_outcome(discover_graph().start(start, run_id))


# How many candidates the random half is drawn from per function wanted. The facts'
# `reached` flag is generous, so a draw of exactly `--random` names can come up short
# of functions a route really enters; the pilot step walks the pool until it has
# `--random` it can run.
RANDOM_POOL_FACTOR = 6


def start_intervene_pilot(command: IntervenePilotCommand) -> None:
    """`wf intervene-pilot`: 24 named functions + N random *reached* functions, each run
    as null + skip + return:0 + return:1 on the shortest route whose facts execute it."""
    from wf.graphs.intervene import (PILOT_INTERVENTIONS, PILOT_NAMED, PilotState,
                                     intervene_pilot_graph)
    from wf.tools.intervene import reached_function_names, select_intervene_targets
    run_id, run_dir = new_run("intervene-pilot")
    selected_named = tuple(PILOT_NAMED)
    selected_random: tuple[FunctionName, ...] = tuple()
    routes_by_name: dict[str, str] = {}
    if command.only:
        # NAME runs on the pilot's route; NAME@ROUTE on its own (a recorded route's name). Any
        # function is allowed, not only the 24 named ones.
        names: list[str] = []
        for item in command.only:
            name, _, own = item.partition("@")
            names.append(name)
            if own:
                routes_by_name[name] = own
        selected_named = tuple(names)
    random_pool: tuple[FunctionName, ...] = ()
    seed = command.seed
    if seed is None:
        # A stable draw per run: Python's hash() is salted per process, so the same
        # run_id would give a different set of functions on every invocation. The seed
        # is printed with the run, so a table in the notes can be re-drawn exactly.
        seed = int(hashlib.sha256(f"{run_id}|{command.route}".encode()).hexdigest()[:8], 16)
    if command.random:
        # The random tail is drawn from the facts layer's reached set, but as a POOL
        # several times longer than asked for: the facts' `reached` flag is generous, so
        # some draws turn out to have no route that enters them, and the pilot step walks
        # the pool until it has `--random` functions it can really run.
        chosen = select_intervene_targets(
            count=len(selected_named) + command.random * RANDOM_POOL_FACTOR, named=selected_named,
            rng_seed=seed,
            reached=reached_function_names())
        random_pool = tuple(chosen[len(selected_named):])
    start = PilotState(run_dir=run_dir, named=selected_named, random=random_pool,
                       random_pool=random_pool, random_want=command.random,
                       route=command.route, routes_by_name=routes_by_name,
                       frames=command.frames, jobs=command.jobs)
    state = intervene_pilot_graph().start(start, run_id, tracked=False)
    if isinstance(state, Finished):
        state = state.state
    interventions = " ".join(kind + (f":{k}" if k is not None else "")
                             for kind, k in PILOT_INTERVENTIONS)
    print(f"{run_id}  ({len(selected_named)} named + {len(random_pool)} random candidates, "
          f"{interventions}, {command.frames} frames, seed {seed})")
    print(f"artifacts: {run_dir / 'pilot.tsv'}")
    for note in state.notes:
        print(f"  {note}")


def start_facts(command: FactsCommand) -> None:
    """The runtime-facts layer over every lifted function (build/facts; no model is called)."""
    run_id = time.strftime("facts-%Y%m%d-%H%M%S")
    facts_dir = FACTS
    facts_dir.mkdir(parents=True, exist_ok=True)
    print("recording what the original game did at runtime for every lifted function")
    print(f"  output: {facts_dir} (by_address/0x08XXXXXX.json, coverage.tsv, progress.txt)")
    print(f"  states={command.states}, jobs={command.jobs}, limit={command.limit or 'all'}"
          + (f", only={', '.join(command.only)}" if command.only else ""))
    start = FactsState(facts_dir=facts_dir, only=command.only, states=command.states,
                       jobs=command.jobs, limit=command.limit)
    report = run_facts(start, run_id)
    print()
    print(summarise_report(report, report.seconds))


def start_record(command: RecordCommand) -> None:
    run_id, run_dir = new_run("record")
    pairs = list(command.renames)
    if command.pending:   # the renames parallel convert runs deferred (they keep their entries' names until now)
        pairs += [(SymbolName(old), SymbolName(new)) for old, new in
                  (line.split() for line in PENDING_RENAMES.read_text().splitlines() if line.strip())]
    start = RecordState(run_dir=run_dir, symbols=(*command.symbols, *(old for old, _ in pairs[len(command.renames):])),
                        renames=tuple(Rename(old=old, new=new) for old, new in pairs),
                        commit_message=command.message_file.read_text(),
                        pending_renames=PENDING_RENAMES if command.pending else None)
    print_outcome(record_graph().start(start, run_id))


def new_run(workflow: str) -> tuple[str, Path]:
    run_id = time.strftime(f"{workflow}-%Y%m%d-%H%M%S")
    taken = 1
    while (RUNS / run_id).exists():   # two runs started in the same second
        taken += 1
        run_id = time.strftime(f"{workflow}-%Y%m%d-%H%M%S-{taken}")
    run_dir = RUNS / run_id
    run_dir.mkdir(parents=True)
    print(f"{run_id}: tool logs in {run_dir}")
    return run_id, run_dir


def routes_named(names: tuple[RouteName, ...]) -> tuple[Route, ...]:
    return tuple(route_named(name) for name in names) if names else ALL_ROUTES


# ── paused runs ────────────────────────────────────────────────────────

def show_waiting(run_id: str) -> None:
    paused = workflow_of_run(run_id).graph().waiting(run_id)
    if paused is None:
        print(f"{run_id} is not waiting for anything")
        return
    print_outcome(paused)


def answer(command: AnswerCommand) -> None:
    graph = workflow_of_run(command.run_id).graph()
    paused = graph.waiting(command.run_id)
    if paused is None:
        raise SystemExit(f"{command.run_id} is not waiting for anything")
    given = paused.answer_type.model_validate_json(command.answer_file.read_text())
    print_outcome(graph.resume(command.run_id, given))


# ── printing ───────────────────────────────────────────────────────────

def print_outcome(outcome: Finished[BaseModel] | Paused) -> None:
    if isinstance(outcome, Paused) and isinstance(outcome.request, ReviewRequest):
        print(f"{outcome.run_id} is waiting for review.\n")
        print(review_sheet(outcome.request))
        return
    if isinstance(outcome, Paused):
        print(f"{outcome.run_id} is waiting at {outcome.step} for a {outcome.answer_type.__name__}.")
        describe = getattr(outcome.request, "describe", None)
        if callable(describe):
            print(f"\n{describe()}\n")
        print("It was given:")
        print(outcome.request.model_dump_json(indent=2))
        print(f"Answer with `python -m wf answer {outcome.run_id} ANSWER.json`, where ANSWER.json matches:")
        print(json.dumps(outcome.answer_type.model_json_schema(), indent=2))
        return
    results = outcome.state.model_dump(mode="json", include={"report", "commit", "tallies", "pairs", "outcome", "renames", "totals", "shifts"})
    print(f"{outcome.run_id} finished:")
    print(json.dumps(results, indent=2))


def print_report(report: VerifyReport) -> None:
    dirty = " + uncommitted changes" if report.sources.has_uncommitted_changes else ""
    print(f"verdict: {report.verdict.value} ({report.sources.commit[:10]}{dirty})")
    print(f"  functions compared by the difftests and the oracle: {report.functions_checked}"
          if report.functions_checked else
          "  no functions were given: the difftests and the CPU oracle compared nothing (build and lockstep only)")
    if report.build_failure is not None:
        print(f"  build log: {report.build_failure.log}")
        for line in report.build_failure.last_lines:
            print(f"    {line}")
    if report.failed_functions:
        print(f"  difftest failed: {', '.join(report.failed_functions)}")
    if report.oracle_differences:
        print(f"  the CPU oracle saw differences: {', '.join(report.oracle_differences)}")
    if report.never_compared:
        print(f"  never compared by any check: {', '.join(report.never_compared)}")
    if report.routes_checked:
        print(f"  routes checked: {', '.join(report.routes_checked)}")
    if report.failed_routes:
        print(f"  routes failed: {', '.join(report.failed_routes)}")


def print_json(result: BaseModel) -> None:
    print(result.model_dump_json(indent=2))


def show_status() -> None:
    freeze = install_freeze()
    if freeze is not None:
        print(f"installs frozen since {freeze.since:%m-%d %H:%M} ({freeze.reason}): installs, renames and commits "
              "wait for `wf thaw`")
    for status in all_runs():
        where = f" at {status.step}" if status.step else ""
        detail = f" ({status.detail})" if status.detail else ""
        print(f"{status.last_activity:%m-%d %H:%M}  {status.workflow:10s} {status.run_id:45s} "
              f"{status.phase.value}{where}{detail}")


def start_scenario(command: ScenarioCommand) -> None:
    """`wf scenario build|map`: docs/workflows/scenario.md."""
    from wf.tools import scenario
    scenarios = scenario.chosen_scenarios(command.names, command.all)
    if command.action == "build":
        lines = scenario.run_build(scenarios)
    elif command.action == "calibrate":
        lines = scenario.run_calibrate(scenarios)
    elif command.action == "enemies":
        if not command.at:
            raise SystemExit("wf scenario enemies NAME --at FRAME[,FRAME...]")
        lines = scenario.run_enemies(scenarios, [int(frame, 0) for frame in command.at.split(",")])
    elif command.spare is not None:
        lines = scenario.run_map_on_spare(scenarios, command.spare)
    else:
        lines = scenario.run_map(scenarios)
    print("\n".join(lines))


def show_archive(dry_run: bool) -> None:
    report = archive_cited_runs(dry_run)
    verb = "would copy" if dry_run else "copied"
    print(f"symbols/db cites {report.cited} runs; {verb} {report.files} files ({report.bytes / 1e6:.1f} MB) "
          f"from {len(report.copied_from)} of them")
    print(f"{ARCHIVE}: {report.archive_files} files, {report.archive_bytes / 1e6:.1f} MB")
    if report.nowhere:
        print(f"cited, but in neither build-wf-runs nor the archive: {', '.join(report.nowhere)}")


# ── arguments ──────────────────────────────────────────────────────────

def _intervention_arg(text: str) -> str:
    """argparse `type` for --intervention: one free-form string, validated here.

    The option used to spell its choices out as `["skip", "null"] + [f"return:{k}" for k
    in range(256)]`, which put 258 entries in `--help` for what is three kinds of
    argument. `InterventionKind.parse` is the one validator, so it is what argparse
    calls: a bad value is a usage error naming the three forms, not a wall of choices.
    """
    from wf.tools.intervene import InterventionKind
    text = text.strip()
    try:
        InterventionKind.parse(text)
    except ValueError as error:
        raise argparse.ArgumentTypeError(
            f"{error} (three forms: 'skip', 'null', 'return:K' with K in 0..255)") from error
    return text


def build_intervene_parser(commands: argparse._SubParsersAction) -> argparse.ArgumentParser:
    """`wf intervene`: one function, one intervention. Split out of parse_command() so a
    test can read the help text -- `--intervention` used to list all 258 `return:K`
    values there."""
    interv = commands.add_parser("intervene",
                                   help="wf intervene: mGBA intervention runner for causal "
                                        "checks of function names (no model calls)")
    interv.add_argument("--function", required=True,
                         help="a function name or hex address to patch (the THUMB bit is accepted)")
    interv.add_argument("--intervention", type=_intervention_arg, default="skip",
                         metavar="KIND",
                         help="skip | null | return:K (K is 0..255). skip = entry->push {lr}; "
                              "pop {pc} (returns the way the function's own epilogue does, "
                              "so the CPU's instruction set is unchanged); null = rewrite "
                              "the entry with its own bytes (determinism control)")
    interv.add_argument("--route", default="auto",
                         help="a recorded route in tools/traces, or `auto` (default) = the "
                              "shortest recorded route whose facts execute this function")
    interv.add_argument("--frames", type=int, default=120,
                         help="how many game frames to replay baseline+patched from the cached state")
    return interv


def build_intervene_pilot_parser(commands: argparse._SubParsersAction) -> argparse.ArgumentParser:
    """`wf intervene-pilot`: 24 named + N random reached functions, four interventions each."""
    introutes = commands.add_parser("intervene-routes",
                                    help="the shortest recorded route whose execution map enters each function (TSV)")
    introutes.add_argument("functions", nargs="+", help="names or hex addresses")
    intpilot = commands.add_parser("intervene-pilot",
                                    help="24 named + N random reached functions, null+skip+return:0+"
                                         "return:1 each, each on the shortest route that reaches it")
    intpilot.add_argument("--route", default="auto",
                           help="a recorded route in tools/traces, or `auto` (default) = the "
                                "shortest recorded route whose facts execute each function")
    intpilot.add_argument("--frames", type=int, default=120,
                           help="how many game frames to replay per run (default 120)")
    intpilot.add_argument("--random", type=int, default=24,
                           help="how many random reached functions to add (default 24)")
    intpilot.add_argument("--only", action="append", default=[],
                           help="run only these functions (repeatable): NAME, or NAME@ROUTE for a "
                                "function with its own recorded route")
    intpilot.add_argument("--jobs", type=int, default=8,
                           help="how many functions to run at a time (default 8)")
    intpilot.add_argument("--seed", type=int, default=None,
                           help="the seed the random half is drawn with (default: one per "
                                "run id; the seed is printed with the run)")
    return intpilot


def parse_command() -> Command:
    parser = argparse.ArgumentParser(prog="wf", description="The recomp project's workflows.")
    commands = parser.add_subparsers(dest="command", required=True)

    verify = commands.add_parser("verify", help="lift, build, difftest, oracle, lockstep (and battle sweep)")
    verify.add_argument("--function", action="append", default=[], help="a changed function to check")
    verify.add_argument("--all-readable", action="store_true",
                        help="check every readable function (`Next NAME(void)` in cport/src/game), with --function's")
    verify.add_argument("--snapshots", type=Path, help="captured calls of the functions (wf capture: build-snapshots)")
    verify.add_argument("--route", action="append", default=[], help="a route to replay (default: all)")
    verify.add_argument("--battle-code", action="store_true", help="the change touches battle code")
    verify.add_argument("--trials", type=int, default=300, help="random difftest trials per function")

    capture = commands.add_parser("capture", help="save the original game's calls of functions (into build-snapshots)")
    capture.add_argument("--function", action="append", default=[])
    capture.add_argument("--functions-from", type=Path, help="a file of function names, one per line (first word)")
    capture.add_argument("--route", action="append", default=[],
                         help="routes to choose from (default: every route in tools/traces/routes.tsv)")
    capture.add_argument("--calls", type=int, default=40, help="calls to save per function")
    capture.add_argument("--jobs", type=int, default=6, help="replays at once (default 6)")

    build_intervene_parser(commands)
    build_intervene_pilot_parser(commands)

    facts_parser = commands.add_parser("facts",
                                       help="what the original game did at runtime, for every lifted "
                                            "function, from the recordings alone (build/facts; no model "
                                            "is called)")
    facts_parser.add_argument("--only", action="append", default=[],
                              help="these functions (name or 0x address), whatever else")
    facts_parser.add_argument("--states", type=int, default=DEFAULT_FACTS_STATES,
                              help=f"captured entry states replayed per function (default {DEFAULT_FACTS_STATES})")
    facts_parser.add_argument("--jobs", type=int, default=DEFAULT_FACTS_JOBS,
                              help=f"functions replayed at once (default {DEFAULT_FACTS_JOBS})")
    facts_parser.add_argument("--limit", type=int, default=DEFAULT_FACTS_LIMIT,
                              help=f"the first N functions by address (default {DEFAULT_FACTS_LIMIT}: all)")

    discover = commands.add_parser("discover", help="one whole symbol-discovery batch, start to landed commit")
    discover.add_argument("--count", type=int, default=25, help="how many placeholders (default 25)")
    discover.add_argument("--exclude", action="append", default=[], help="leave this placeholder out (repeatable)")
    discover.add_argument("--names", action="append", default=[],
                          help="use exactly these placeholders instead of picking (repeatable)")
    discover.add_argument("--message-file", type=Path,
                          help="the recomp commit's message in full (default: a generated one)")
    discover.add_argument("--spare", help="user@host of the spare box (default: env WF_SPARE, else alex@10.67.1.167)")
    discover.add_argument("--frames", type=int, default=120, help="game frames per intervention trial (default 120)")
    discover.add_argument("--jobs", type=int, default=16, help="intervention trials at once on the spare (default 16)")
    discover.add_argument("--suite-jobs", type=int, default=16, help="suite routes at once on the spare (default 16)")

    record = commands.add_parser("record", help="symbols/db, renames and comments into bn6f, commit")
    record.add_argument("--symbol", action="append", default=[])
    record.add_argument("--rename", action="append", nargs=2, default=[], metavar=("OLD", "NEW"))
    record.add_argument("--pending", action="store_true",
                        help="also make the renames convert runs deferred (symbols/pending_renames.txt), emptying it")
    record.add_argument("--message-file", type=Path, required=True)

    waiting = commands.add_parser("waiting", help="what a paused run needs")
    waiting.add_argument("run_id")

    answer_parser = commands.add_parser("answer", help="answer a paused run and carry on")
    answer_parser.add_argument("run_id")
    answer_parser.add_argument("answer_file", type=Path)

    retry = commands.add_parser("retry", help="carry on a failed or interrupted run from where it stopped")
    retry.add_argument("run_id")

    commands.add_parser("status", help="where every run is")

    freeze = commands.add_parser("freeze", help="installs, renames and commits wait (models go on), for structural moves")
    freeze.add_argument("--reason", required=True, help="what the window is for, e.g. 'the db rewrite'")

    commands.add_parser("thaw", help="end the install freeze")

    archive = commands.add_parser("archive", help="copy the text logs of the runs symbols/db cites to build-wf-archive")
    archive.add_argument("--dry-run", action="store_true", help="only say what would be copied")

    scenario_parser = commands.add_parser("scenario", help="scripted test routes that start just before a battle: "
                                                           "build their traces, build their execution maps")
    scenario_parser.add_argument("action", choices=["build", "map", "calibrate", "enemies"],
                                 help="build: tools/traces/NAME.trace/.poke/.sav and the routes.tsv line; "
                                      "map: the execution map of the frames [from, to]; "
                                      "calibrate: the custom-screen turns of a chip_use scenario (writes them into its TOML); "
                                      "enemies: the live enemy T1 objects (slot, HP address, HP/MaxHP) at the --at frames, on the original")
    scenario_parser.add_argument("names", nargs="*", help="scenario names (tools/traces/scenarios/NAME.toml)")
    scenario_parser.add_argument("--all", action="store_true", help="every scenario")
    scenario_parser.add_argument("--spare", nargs="?", const="", default=None, metavar="USER@HOST",
                                 help="map on the spare box (default: env WF_SPARE, else alex@10.67.1.167)")
    scenario_parser.add_argument("--at", default=None, metavar="FRAMES", help="enemies: game frames, comma separated")

    docs = commands.add_parser("docs", help="regenerate docs/workflows from the code")
    docs.add_argument("out_dir", type=Path, nargs="?", default=REPO / "docs/workflows")

    given: dict[str, object] = dict(vars(parser.parse_args()))
    for name, value in given.items():   # paths as given where wf was started; the tools run elsewhere (cport/)
        if isinstance(value, Path):
            given[name] = value.resolve()
    return TypeAdapter[Command](Command).validate_python(given)


if __name__ == "__main__":
    main()
