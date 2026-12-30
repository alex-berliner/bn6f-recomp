#!/usr/bin/env python3
"""Which functions the runs of the original ROM executed.

  tools/verify/coverage.py PROFILE... [--list FILE]
      PROFILE: profile.txt files written by mgba_run --profile-game on bn6f/bn6f.gba (one line per
      executed PC). Each PC is mapped to the lifted unit (cport/src/lifted header comments)
      containing it. Prints the union coverage; --list writes the names of the executed units.

  tools/verify/coverage.py target [--maps DIR] [--spare] [--by-route] [--list FILE]
      The scenario goal's measure (docs/workflows/scenario.md): of the bn6f functions in the
      battle-object and menu source files (TARGET_FILES below), how many no route's execution map
      enters. The maps are build/intervene/exec-maps/ROUTE.json ({pc: first segment}, written by
      ./wf intervene and ./wf scenario map); only routes listed in tools/traces/routes.tsv count, and
      a map that does not cover its whole route is left out (as intervene does). --spare first copies
      the spare box's maps into build/intervene/exec-maps-spare and reads those. Functions listed in
      symbols/coverage-exclude.tsv (link cable, wireless adapter, Gregar-only and other code a single Falzar player
      cannot reach, each with its reason) are left out of the target. --by-route also prints, per
      route, the target functions only that route enters; --list writes the never-run target
      functions (address, file, name).
"""
import glob
import json
import math
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))   # funcindex.py, lifter/ (this folder is on the path when run as a script)
SPARE = "alex@10.67.1.167:recomp/build/intervene/exec-maps/"
EXCLUDE = os.path.join(ROOT, "symbols", "coverage-exclude.tsv")
ROUTES_TSV = os.path.join(ROOT, "tools", "traces", "routes.tsv")
# The groups the goal counts (2026-12-05: 4,150 battle-object and 429 menu functions never run).
TARGET_FILES = {
    "battle-object": ("asm31.s", "asm32.s", "asm00_2.s", "asm03_0.s", "asm00_1.s"),
    "menu": ("asm33.s", "asm37_0.s", "asm34.s", "asm35.s", "dat33.s", "dat34.s", "dat35.s"),
}


def legacy(args: list[str]) -> None:
    import funcindex  # tools/funcindex.py: the function index (lifted units and their ranges)

    listfile = None
    if "--list" in args:
        i = args.index("--list"); listfile = args[i + 1]; del args[i:i + 2]
    ranges = funcindex.unit_ranges()          # a few headers have bogus ends: those units count as empty
    unit_at = funcindex.unit_finder(ranges)
    hit = set()
    for prof in args:
        for line in open(prof):
            if line[0] == "#":
                continue
            name = unit_at(int(line.split()[0], 16))
            if name is not None:
                hit.add(name)
    size = {name: hi - lo for name, (lo, hi) in ranges.items()}
    tot = sum(size.values())
    print(f"{len(hit)} of {len(ranges)} lifted units executed ({100 * len(hit) / len(ranges):.1f}%), "
          f"{100 * sum(size[n] for n in hit) / tot:.1f}% of lifted code bytes ({len(args)} profiles)")
    if listfile:
        with open(listfile, "w") as fh:
            for name in sorted(hit, key=lambda n: ranges[n][0]):
                fh.write(f"{name}\n")


def route_names() -> list[str]:
    names = []
    for line in open(ROUTES_TSV):
        if line.strip() and not line.startswith("#") and not line.startswith("name\t"):
            names.append(line.split("\t")[0])
    return names


def load_maps(directory: str) -> dict[str, set[int]]:
    """{route: executed PCs (THUMB bit cleared)} for the complete maps of routes in routes.tsv."""
    maps = {}
    missing = []
    for route in route_names():
        # a section of a route cut at a game frame (NAME.trace a symlink to ROUTE.trace) runs part of ROUTE: its
        # sections together run all of it, so they count as ROUTE's map, once
        trace = os.path.join(os.path.dirname(ROUTES_TSV), f"{route}.trace")
        if os.path.islink(trace):
            route = os.path.basename(os.path.realpath(trace))[:-len(".trace")]
            if route in maps:
                continue
        path = os.path.join(directory, f"{route}.json")
        if not os.path.exists(path):
            missing.append(route)
            continue
        data = json.load(open(path))
        if int(data["covered"]) < len(data["segments"]) - 1:
            print(f"coverage: {route}'s map covers {data['covered']} of {len(data['segments']) - 1} "
                  "segments, left out", file=sys.stderr)
            continue
        maps[route] = {int(pc) & ~1 for pc in data["first"]}
    maps.update(load_link_maps(directory, missing))
    if missing:
        print(f"coverage: no map in {directory} for {len(missing)} of {len(missing) + len(maps)} routes and link sessions "
              f"({', '.join(missing[:3])}{' ...' if len(missing) > 3 else ''})", file=sys.stderr)
    return maps


def load_link_maps(directory: str, missing: list[str]) -> dict[str, set[int]]:
    """{NAME.a / NAME.b: executed PCs} for the two machines of every link session in tools/traces/links.tsv
    (tools/verify/link_session.py map writes the maps). MISSING gets the sessions without a map."""
    maps = {}
    links = os.path.join(os.path.dirname(ROUTES_TSV), "links.tsv")
    if not os.path.exists(links):
        return maps
    for line in open(links):
        if not line.strip() or line.startswith("#") or line.startswith("name\t"):
            continue
        for side in ("a", "b"):
            key = f"{line.split(chr(9))[0]}.{side}"
            path = os.path.join(directory, f"{key}.json")
            if not os.path.exists(path):
                missing.append(key)
                continue
            maps[key] = {int(pc) & ~1 for pc in json.load(open(path))["first"]}
    return maps


def load_exclusions() -> dict[int, str]:
    out = {}
    if os.path.exists(EXCLUDE):
        for line in open(EXCLUDE):
            if line.strip() and not line.startswith("#"):
                addr, _name, reason = line.rstrip("\n").split("\t", 2)
                out[int(addr, 16) & ~1] = reason
    return out


def target(args: list[str]) -> None:
    import argparse
    sys.path.insert(0, os.path.join(ROOT, "tools", "lifter"))
    import elfinfo  # tools/lifter/elfinfo.py: symbols and the DWARF line table of bn6f.elf

    ap = argparse.ArgumentParser(prog="coverage.py target")
    ap.add_argument("--maps", default=os.path.join(ROOT, "build", "intervene", "exec-maps"))
    ap.add_argument("--spare", action="store_true")
    ap.add_argument("--by-route", action="store_true")
    ap.add_argument("--list")
    opt = ap.parse_args(args)
    if opt.spare:
        opt.maps = os.path.join(ROOT, "build", "intervene", "exec-maps-spare")
        os.makedirs(opt.maps, exist_ok=True)
        subprocess.run(["rsync", "-a", "--delete", SPARE, opt.maps + "/"], check=True, timeout=600)

    info = elfinfo.load(os.path.join(ROOT, "bn6f"))
    starts = sorted(a for a in info.lines if a >= 0x08000000)
    import bisect

    def file_of(addr: int) -> str:
        i = bisect.bisect_right(starts, addr) - 1
        return os.path.basename(info.lines[starts[i]][0]) if i >= 0 else "?"

    group_of = {f: g for g, files in TARGET_FILES.items() for f in files}
    funcs = {}
    for addr, (_mode, _size, name) in info.funcs.items():
        a = addr & ~1
        if a >= 0x08000000:
            funcs[a] = (name, file_of(a))
    maps = load_maps(opt.maps)
    ran = set().union(*maps.values()) if maps else set()
    excluded = load_exclusions()

    in_target = {a for a, (_n, f) in funcs.items() if f in group_of}
    base = in_target - set(excluded)
    never = {a for a in base if a not in ran}
    print(f"{len(maps)} route maps from {opt.maps}")
    print(f"all functions: {len(funcs)}, never run: {sum(1 for a in funcs if a not in ran)}")
    for g in TARGET_FILES:
        n_all = sum(1 for a in in_target if group_of[funcs[a][1]] == g)
        n_never = sum(1 for a in never if group_of[funcs[a][1]] == g)
        print(f"  {g}: {n_all} functions, {n_never} never run")
    excl_never = sum(1 for a in in_target & set(excluded) if a not in ran)
    print(f"target: {len(never)} never run ({excl_never} more never-run ones excluded, "
          f"{os.path.relpath(EXCLUDE, ROOT)})")
    baseline = 4579 - excl_never
    print(f"goal: at most {math.floor(baseline / 2)} (half of 4,579 minus the exclusions)")
    print(f"goal 2: at most {math.floor(baseline / 3)} (a third of 4,579 minus the exclusions)")
    print(f"goal 3: at most {math.floor(baseline / 4)} (a quarter of 4,579 minus the exclusions)")
    if opt.by_route:
        for route, pcs in sorted(maps.items()):
            others = set().union(*(m for r, m in maps.items() if r != route))
            only = sum(1 for a in base if a in pcs and a not in others)
            print(f"  {route}: {sum(1 for a in base if a in pcs)} target functions, {only} only here")
    if opt.list:
        with open(opt.list, "w") as fh:
            for a in sorted(never):
                fh.write(f"0x{a:08X}\t{funcs[a][1]}\t{funcs[a][0]}\n")


if __name__ == "__main__":
    if sys.argv[1:2] == ["target"]:
        target(sys.argv[2:])
    else:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        legacy(sys.argv[1:])
