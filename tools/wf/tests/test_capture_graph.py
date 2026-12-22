"""The capture graph with fake tools: functions spread over as few routes as
possible, each route captured once, functions no route runs reported."""
from pathlib import Path

import pytest

from wf.graphs import capture
from wf.graphs.capture import CaptureReport, CaptureState, run_capture
from wf.routes import ALL_ROUTES
from wf.types import CapturedCalls, FrameCount, FunctionName, Route, RouteName, SnapshotDir

A, B, C, NOWHERE = (FunctionName(name) for name in ("funcA", "funcB", "funcC", "funcNowhere"))


def test_the_fewest_routes_cover_the_functions(monkeypatch: pytest.MonkeyPatch, tmp_path: Path) -> None:
    captured_on = fake_tools(monkeypatch, {RouteName("wander"): {A, B}, RouteName("story1"): {B, C},
                                           RouteName("battle"): {C}})

    report = capture_with((A, B, C), tmp_path)

    assert [(assignment.route.name, assignment.functions) for assignment in report.routes] == [
        ("wander", (A, B)), ("story1", (C,))]
    assert sorted(captured_on) == ["story1", "wander"]
    assert report.never_called == ()


def test_functions_no_route_runs_are_reported(monkeypatch: pytest.MonkeyPatch, tmp_path: Path) -> None:
    _ = fake_tools(monkeypatch, {RouteName("wander"): {A}})

    report = capture_with((A, NOWHERE), tmp_path)

    assert report.never_called == (NOWHERE,)


def test_nothing_is_replayed_when_no_route_runs_them(monkeypatch: pytest.MonkeyPatch, tmp_path: Path) -> None:
    captured_on = fake_tools(monkeypatch, {})

    report = capture_with((A, B), tmp_path)

    assert report.routes == () and report.never_called == (A, B) and captured_on == []


def capture_with(functions: tuple[FunctionName, ...], run_dir: Path) -> CaptureReport:
    start = CaptureState(run_dir=run_dir, functions=functions, snapshots=SnapshotDir(run_dir / "s"),
                         candidate_routes=ALL_ROUTES)
    return run_capture(start, run_id="test", tracked=False)


def fake_tools(monkeypatch: pytest.MonkeyPatch, executed: dict[RouteName, set[FunctionName]]) -> list[str]:
    captured_on: list[str] = []

    def routes_executing(functions: tuple[FunctionName, ...], routes: tuple[Route, ...],
                         log_dir: Path) -> dict[RouteName, frozenset[FunctionName]]:
        return {route: frozenset(found & set(functions)) for route, found in executed.items()}

    def capture_on_routes(snapshots: SnapshotDir, assignments: tuple[tuple[Route, tuple[FunctionName, ...]], ...],
                          calls_per_function: int, jobs: int, run_dir: Path) -> tuple[CapturedCalls, ...]:
        captured_on.extend(route.name for route, _ in assignments)
        return tuple(CapturedCalls(function=function, calls=40, directory=snapshots / function)
                     for _, functions in assignments for function in functions)

    monkeypatch.setattr(capture, "routes_executing", routes_executing)
    monkeypatch.setattr(capture, "capture_on_routes", capture_on_routes)
    return captured_on


def test_a_mapped_route_is_stepped_only_around_each_first_call(monkeypatch: pytest.MonkeyPatch, tmp_path: Path) -> None:
    """Functions first run in nearby segments share one window of at least MIN_WINDOW frames, started from
    the cached state at or before it; a function in a far segment gets its own window."""
    from wf.tools import capture as tools
    route = Route(name=RouteName("scn_x"), trace=tmp_path / "scn_x.trace", length=FrameCount(100000))
    segments = (1, 60000, 60256, 60512, 60768, 90000, 90256, 100001)
    monkeypatch.setattr(tools, "_exec_map", lambda _route: (segments, {0x100: 1, 0x200: 3, 0x300: 5, 0x400: 0}))
    monkeypatch.setattr(tools, "_function_addresses", lambda: {A: (0x100,), B: (0x200,), C: (0x300,), NOWHERE: (0x400,)})
    monkeypatch.setattr(tools, "_cached_states", lambda _route: {1: tmp_path / "1.state", 60000: tmp_path / "a.state",
                                                                 90000: tmp_path / "b.state"})

    windows = tools._plan(route, (A, B, C, NOWHERE))

    assert sorted((window.first, window.last, window.at, names) for window, names in windows.items()) == [
        (1, 60000, 1, (NOWHERE,)), (60000, 60000 + tools.MIN_WINDOW, 60000, (A, B)),
        (90000, min(90000 + tools.MIN_WINDOW, 100001), 90000, (C,))]
