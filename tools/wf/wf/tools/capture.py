"""Save the original game's own calls of functions while it replays a route
(tools/convert/capture.sh), and find which routes execute which functions.

A route here is the original's replay that tools/verify/suite.sh makes (wf.routes.trace_run): its trace from
frame 0 with its .sav and .poke, sections and scenarios included. Where a function first runs comes from the
route's execution map (build/intervene/exec-maps/ROUTE.json, or the copy of the spare box's maps in
build/intervene/exec-maps-spare; written by `wf intervene` and `wf scenario map`): {pc: first segment} over a
grid of game frames. A capture steps instruction by instruction only through a window around that segment
(about 150 frames a second on the spare), running whole frames up to it (about 3700 a second), and starts from
the route's cached state at or before the window when there is one (build/intervene/states, the same replay
saved every few frames by `wf intervene`; only states of the recording's current files count, see
intervene.route_fingerprint), so a function first called at game frame 400000 costs one window of MIN_WINDOW frames, not
the route stepped up to there. A route without a usable map falls back to its profile (tools/traces/coverage/ROUTE.prof)
and is captured whole; a long route with checkpoints (tools/import_route.py) in windows from its checkpoints."""
import functools
import hashlib
import json
import os
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import NamedTuple

from wf.repo import CHECKPOINTS, ORIGINAL_ROM, REPO, TOOLCHAIN_BIN
from wf.tools.errors import ToolOutputError
from wf.types import CapturedCalls, FrameCount, FunctionName, Route, RouteName, SnapshotDir

CAPTURE = REPO / "tools/convert/capture.sh"
LIFTED = REPO / "cport/src/lifted"
PROFILES = REPO / "tools/traces/coverage"
# this machine's maps first (intervene writes them), then the copy of the spare box's (tools/verify/coverage.py --spare)
EXEC_MAPS = (REPO / "build/intervene/exec-maps", REPO / "build/intervene/exec-maps-spare")

MIN_WINDOW = 8192   # game frames stepped at least per window (about 10 s on the spare): a function's first
                    # segment can be 64 frames with one call in it; functions in segments it overlaps share it
CHEAP_ENOUGH = 2    # a route counts as running a function when its window costs at most this many times
                    # the cheapest route's (or MIN_WINDOW): see routes_executing


class _Window(NamedTuple):
    first: FrameCount
    last: FrameCount
    state: Path | None   # a saved state of the same replay to start from (at game frame `at`); None: capture.sh's own
    at: FrameCount
    tag: str | None      # the calls are saved as snap_TAG_N.bin; None: snap_ROUTE_N.bin (a whole-route capture)


# ── capturing ─────────────────────────────────────────────────────────

def capture_on_routes(snapshots: SnapshotDir, assignments: tuple[tuple[Route, tuple[FunctionName, ...]], ...],
                      calls_per_function: int, jobs: int, run_dir: Path) -> tuple[CapturedCalls, ...]:
    """Replay each route's windows on the original, `jobs` replays at a time over all routes, saving the first
    `calls_per_function` calls of each function in its window."""
    plan = [(route, window, functions) for route, wanted in assignments
            for window, functions in _plan(route, wanted).items()]

    def capture(item: tuple[Route, _Window, tuple[FunctionName, ...]]) -> None:
        route, window, functions = item
        _run_capture(snapshots, route, window, calls_per_function, functions,
                     run_dir / f"capture-{route.name}-{window.first:07d}.log")

    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        list(pool.map(capture, plan))
    (run_dir / "capture-windows.log").write_text("".join(
        f"{route.name} {window.first}..{window.last} from {window.state or 'start'}: {len(functions)} functions\n"
        for route, window, functions in plan))
    window_of = {function: (route, window) for route, window, functions in plan for function in functions}
    return tuple(CapturedCalls(function=function, calls=n, directory=snapshots / function if n > 0 else None)
                 for _, wanted in assignments for function in wanted
                 for n in [_saved_calls(snapshots, function, *window_of[function]) if function in window_of else 0])


def _run_capture(snapshots: SnapshotDir, route: Route, window: _Window, calls_per_function: int,
                 functions: tuple[FunctionName, ...], log: Path) -> None:
    start = {"START_STATE": str(window.state), "START_FRAME": str(window.at)} if window.state else {}
    done = subprocess.run(
        [str(CAPTURE), str(snapshots), str(route.trace), str(window.first), str(window.last),
         str(calls_per_function), *functions],
        capture_output=True, text=True, check=False,
        # KEEP_INTERRUPTED: long functions are nearly always interrupted; their entries still test fine
        env={**os.environ, "PATH": f"{TOOLCHAIN_BIN}:{os.environ['PATH']}", "KEEP_INTERRUPTED": "1",
             **({"SNAP_TAG": window.tag} if window.tag else {}), **start})
    log.write_text(done.stdout + done.stderr)
    if done.returncode != 0:
        raise ToolOutputError(f"capture.sh failed (exit {done.returncode}), see {log}")


def _saved_calls(snapshots: SnapshotDir, function: FunctionName, route: Route, window: _Window) -> int:
    """The entries saved for `function` by this window (snap_TAG_N.bin, no .exit.bin)."""
    pattern = re.compile(rf"snap_{re.escape(window.tag or route.trace.resolve().stem)}_\d+\.bin")
    directory = snapshots / function
    return sum(1 for path in directory.iterdir() if pattern.fullmatch(path.name)) if directory.is_dir() else 0


# ── windows ───────────────────────────────────────────────────────────

def _plan(route: Route, functions: tuple[FunctionName, ...]) -> dict[_Window, tuple[FunctionName, ...]]:
    """Which window of `route` captures which functions: from its execution map, else its checkpoints, else the
    whole route from the start."""
    planned = _map_windows(route, functions)
    if planned is None:
        planned = _checkpoint_windows(route, functions)
    if planned is None:
        planned = {_Window(FrameCount(0), route.length, None, FrameCount(0), None): functions}
    return planned


def _map_windows(route: Route, functions: tuple[FunctionName, ...]) -> dict[_Window, tuple[FunctionName, ...]] | None:
    """Each function in the window of its first segment, widened to MIN_WINDOW frames; windows that overlap are
    one. None when the route has no usable execution map."""
    exec_map = _exec_map(route)
    if exec_map is None:
        return None
    segments, first = exec_map
    by_segment: dict[int, list[FunctionName]] = {}
    for function in functions:
        index = _first_segment(first, function)
        if index is not None:
            by_segment.setdefault(index, []).append(function)
    spans: list[tuple[int, int, list[FunctionName]]] = []
    end_of_route = segments[-1]
    for index in sorted(by_segment):
        start, end = segments[index], segments[index + 1]
        if spans and start < spans[-1][1]:
            spans[-1] = (spans[-1][0], max(spans[-1][1], end), spans[-1][2] + by_segment[index])
        else:
            spans.append((start, max(end, min(start + MIN_WINDOW, end_of_route)), list(by_segment[index])))
    states = _cached_states(route)
    windows: dict[_Window, tuple[FunctionName, ...]] = {}
    for start, end, names in spans:
        at = max((frame for frame in states if frame <= start), default=None)
        windows[_Window(FrameCount(start), FrameCount(end), states[at] if at is not None else None,
                        FrameCount(at or 0), f"{route.trace.resolve().stem}_{start:07d}")] = tuple(names)
    return windows


def _checkpoint_windows(route: Route, functions: tuple[FunctionName, ...]
                        ) -> dict[_Window, tuple[FunctionName, ...]] | None:
    """A route with checkpoints (tools/import_route.py) is replayed in windows, each from its checkpoint:
    NAME_GGGGGGG.prof is the profile of the window that starts at game frame G; each function goes to the first
    window that runs it."""
    name = route.trace.resolve().stem
    starts = sorted(int(path.stem.rsplit("_", 1)[1]) for path in (CHECKPOINTS / name).glob(f"{name}_*.prof"))
    if not starts:
        return None
    ends = [*starts[1:], int(route.length)]
    addresses = _function_addresses()
    windows: dict[_Window, list[FunctionName]] = {}
    for start, end in zip(starts, ends):
        profile = CHECKPOINTS / name / f"{name}_{start:07d}.prof"
        pcs = _executed_addresses(profile, profile.stat().st_mtime)
        window = _Window(FrameCount(start), FrameCount(end), None, FrameCount(0), f"{name}_{start:07d}")
        for function in functions:
            if not pcs.isdisjoint(addresses.get(function, ())) and not any(function in names for names in windows.values()):
                windows.setdefault(window, []).append(function)
    return {window: tuple(names) for window, names in windows.items()}


def _cached_states(route: Route) -> dict[int, Path]:
    """The route's cached states by game frame (wf intervene's, keyed by the recording's fingerprint)."""
    from wf.tools.intervene import cached_frames, state_path_at  # noqa: PLC0415  (a large module)
    run = Route(name=RouteName(route.trace.resolve().stem), trace=route.trace, length=route.length)
    return {frame: state_path_at(run, frame) for frame in cached_frames(run)}


# ── which routes run which functions ──────────────────────────────────

def routes_executing(functions: tuple[FunctionName, ...], routes: tuple[Route, ...], log_dir: Path
                     ) -> dict[RouteName, frozenset[FunctionName]]:
    """For each route with a usable execution map or a coverage profile, which of `functions` it runs cheaply
    enough: a function counts on a route when the frames its capture steps there (its first segment, at least
    MIN_WINDOW; the whole route without a map) are at most CHEAP_ENOUGH times the cheapest route's, or MIN_WINDOW."""
    costs: dict[RouteName, dict[FunctionName, int]] = {}
    for route in routes:
        exec_map = _exec_map(route)
        if exec_map is not None:
            segments, first = exec_map
            costs[route.name] = {function: max(MIN_WINDOW, segments[index + 1] - segments[index])
                                 for function in functions
                                 for index in [_first_segment(first, function, by_label=False)] if index is not None}
            continue
        profile = PROFILES / f"{route.trace.resolve().stem}.prof"
        if profile.exists():
            pcs = _executed_addresses(profile, profile.stat().st_mtime)
            costs[route.name] = {function: int(route.length) for function in functions
                                 if not pcs.isdisjoint(_function_addresses().get(function, ()))}
    entered = {function for per_route in costs.values() for function in per_route}
    for route in routes:                       # shared tails that no route enters from outside: by their label
        exec_map = _exec_map(route)
        if exec_map is not None:
            segments, first = exec_map
            costs[route.name] |= {function: max(MIN_WINDOW, segments[index + 1] - segments[index])
                                  for function in functions if function not in entered and function in _tail_labels()
                                  for index in [_first_segment(first, function)] if index is not None}
    cheapest: dict[FunctionName, int] = {}
    for per_route in costs.values():
        for function, cost in per_route.items():
            cheapest[function] = min(cost, cheapest.get(function, cost))
    return {name: frozenset(function for function, cost in per_route.items()
                            if cost <= max(CHEAP_ENOUGH * cheapest[function], MIN_WINDOW))
            for name, per_route in costs.items()}


def _exec_map(route: Route) -> tuple[tuple[int, ...], dict[int, int]] | None:
    """(segment start frames and the end, {address: index of the first segment that runs it}) from the route's
    execution map, if one is complete and made from this original ROM for this route's length."""
    name = route.trace.resolve().stem
    for directory in EXEC_MAPS:
        path = directory / f"{name}.json"
        if path.exists():
            loaded = _load_exec_map(path, path.stat().st_mtime, int(route.length))
            if loaded is not None:
                return loaded
    return None


@functools.cache
def _load_exec_map(path: Path, modified: float, length: int) -> tuple[tuple[int, ...], dict[int, int]] | None:
    data = json.loads(path.read_text())
    if (data.get("rom") != _rom_hash() or int(data.get("length") or 0) != length
            or int(data["covered"]) < len(data["segments"]) - 1):
        return None
    return tuple(int(frame) for frame in data["segments"]), {int(pc) & ~1: int(index)
                                                              for pc, index in data["first"].items()}


@functools.cache
def _rom_hash() -> str:
    """The original ROM's hash as execution maps record it (wf intervene)."""
    return hashlib.sha1(ORIGINAL_ROM.read_bytes()).hexdigest()[:16]


def _first_segment(first: dict[int, int], function: FunctionName, by_label: bool = True) -> int | None:
    """The first segment of an execution map that runs `function`, or None. BY_LABEL: a shared tail that no branch
    from another unit enters there counts where its own unit runs through it: the same code from the same kind of
    state (its unit pushed the frame), so those calls test it too."""
    found = min((first[a] for a in _function_addresses().get(function, ()) if a in first), default=None)
    return found if found is not None or not by_label else first.get(_tail_labels().get(function, -1))


@functools.cache
def _tail_labels() -> dict[FunctionName, int]:
    """The address of every other entry point of a unit (_function_addresses gives the branches to it)."""
    entry = re.compile(r"^Next (?:L_)?(\w+)\(void\) \{ return U_\w+\(0x([0-9A-Fa-f]+)\); \}", re.M)
    return {FunctionName(m[1]): int(m[2], 16) for path in LIFTED.glob("*.c") for m in entry.finditer(path.read_text())}


@functools.cache
def _function_addresses() -> dict[FunctionName, tuple[int, ...]]:
    """The addresses whose execution shows a call of each function, from the lifted C: a unit's start; for another
    entry of a unit (a tail that several functions share), the branches and calls to it from other units, because
    its own address also runs when the unit is entered at its start."""
    header = re.compile(r"^/\* (\w+): ([0-9A-F]{8})-([0-9A-F]{8})", re.M)
    entry = re.compile(r"^Next (?:L_)?(\w+)\(void\) \{ return U_\w+\(0x([0-9A-Fa-f]+)\); \}", re.M)
    jump = re.compile(r"/\* ([0-9A-F]{8}): b\w* (?:\w+\.)?(\w+)")
    text = [path.read_text() for path in sorted(LIFTED.glob("*.c"))]
    starts = {int(m[2], 16): (FunctionName(m[1]), int(m[3], 16)) for t in text for m in header.finditer(t)}
    inner = {FunctionName(m[1]): int(m[2], 16) for t in text for m in entry.finditer(t) if int(m[2], 16) not in starts}
    out = {name: (start,) for start, (name, _) in starts.items()}
    sources: dict[str, set[int]] = {}
    for t in text:
        for m in jump.finditer(t):
            if m[2] in inner:
                sources.setdefault(m[2], set()).add(int(m[1], 16))
    for name, address in inner.items():
        start = max(a for a in starts if a <= address)
        out[name] = tuple(sorted(a for a in sources.get(name, ()) if not start <= a < starts[start][1]))
    return out


@functools.cache
def _executed_addresses(profile: Path, modified: float) -> frozenset[int]:
    """The addresses a profile shows executing (lines `%08x cycles`; `#` lines are headers)."""
    with open(profile) as lines:
        return frozenset(int(line.split()[0], 16) for line in lines if line.strip() and not line.startswith("#"))
