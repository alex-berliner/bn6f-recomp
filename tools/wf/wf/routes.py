"""The recorded routes lockstep replays, with how many game frames each covers
(docs/PROCESS.md §3, "Recorded routes"). The list itself is tools/traces/routes.tsv, the one source
that tools/verify/suite.sh, tools/mutate/mutate.py and tools/blockcov/uncovered.py read too.

A line may have a 4th column, `from`: a scenario route (`wf scenario build`, docs/workflows/scenario.md), which
lockstep replays from that game frame (the RAM handoff) instead of from the start. Scenario routes are kept
apart (SCENARIO_ROUTES), so everything that walks ALL_ROUTES and LONG_ROUTES sees what it saw before."""
from wf.repo import TRACES
from wf.types import FrameCount, Route, RouteName

ROUTES_TSV = TRACES / "routes.tsv"


def parse_routes(text: str) -> tuple[tuple[Route, ...], tuple[Route, ...], tuple[Route, ...]]:
    """(short, long, scenario) routes of a routes.tsv: name, frames, long and an optional from, tab separated."""
    short: list[Route] = []
    long: list[Route] = []
    scenarios: list[Route] = []
    for line in text.splitlines():
        if not line.strip() or line.startswith("#") or line.startswith("name\t"):
            continue
        fields = line.split("\t")
        name, frames, is_long = fields[:3]
        start = fields[3].strip() if len(fields) > 3 else ""
        route = Route(name=RouteName(name), trace=TRACES / f"{name}.trace", length=FrameCount(int(frames)),
                      from_frame=FrameCount(int(start)) if start else None)
        if route.from_frame is not None:
            scenarios.append(route)
        else:
            (long if is_long == "1" else short).append(route)
    return tuple(short), tuple(long), tuple(scenarios)


def _load() -> tuple[tuple[Route, ...], tuple[Route, ...], tuple[Route, ...]]:
    return parse_routes(ROUTES_TSV.read_text())


# Long routes: lockstep passes on them but takes minutes, so verify leaves them out; captures replay
# them in windows from their checkpoints (tools/import_route.py, which also sets the length).
ALL_ROUTES, LONG_ROUTES, SCENARIO_ROUTES = _load()


def route_named(name: RouteName) -> Route:
    for route in ALL_ROUTES + LONG_ROUTES + SCENARIO_ROUTES:
        if route.name == name:
            return route
    raise ValueError(f"no recorded route named {name!r}")
