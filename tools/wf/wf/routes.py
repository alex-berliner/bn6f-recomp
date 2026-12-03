"""The recorded routes lockstep replays, with how many game frames each covers
(docs/PROCESS.md §3, "Recorded routes"). The list itself is tools/traces/routes.tsv, the one source
that tools/suite.sh, tools/mutate/mutate.py and tools/blockcov/uncovered.py read too."""
from wf.repo import TRACES
from wf.types import FrameCount, Route, RouteName

ROUTES_TSV = TRACES / "routes.tsv"


def _load() -> tuple[tuple[Route, ...], tuple[Route, ...]]:
    short: list[Route] = []
    long: list[Route] = []
    for line in ROUTES_TSV.read_text().splitlines():
        if not line.strip() or line.startswith("#") or line.startswith("name\t"):
            continue
        name, frames, is_long = line.split("\t")
        route = Route(name=RouteName(name), trace=TRACES / f"{name}.trace", length=FrameCount(int(frames)))
        (long if is_long == "1" else short).append(route)
    return tuple(short), tuple(long)


# Long routes: lockstep passes on them but takes minutes, so verify leaves them out; captures replay
# them in windows from their checkpoints (tools/import_route.py, which also sets the length).
ALL_ROUTES, LONG_ROUTES = _load()


def route_named(name: RouteName) -> Route:
    for route in ALL_ROUTES + LONG_ROUTES:
        if route.name == name:
            return route
    raise ValueError(f"no recorded route named {name!r}")
