#!/usr/bin/env python3
"""The readable functions' blocks no recorded route runs, put through the difftest and the CPU oracle.

  tools/blockcov/uncovered.py routes [--title-prof FILE]   build-blockcov/routecov.json: per readable function,
                                                            its blocks (tools/blockcov/instrument.py) that no
                                                            route profile (tools/traces/coverage/*.prof) runs
  tools/blockcov/uncovered.py run [--jobs J] [NAME...]      build-blockcov/uncovered.jsonl: for each of them,
                                                            which blocks the existing check inputs reach (300
                                                            random, the captured calls with their mutators, the
                                                            oracle's 24 states) and how those compare, then
                                                            blockcov's fuzzer aimed at the rest (6 rounds of 32;
                                                            inputs validated on mGBA, compared by `difftest -S`
                                                            and the oracle `-G`)

Needs the coverage build (`tools/blockcov/blockcov.py build`) and, in a worktree, the links to the main
checkout's bn6f/, build-tools/ and roms/. Results and triage: docs/reviews/uncovered-oracle.md.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import datetime
import json
import os
import re
import subprocess
import sys
import threading

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "verify"))  # oracle.py
import blockcov as bc  # noqa: E402
import funcindex  # noqa: E402
import instrument  # noqa: E402
import oracle  # noqa: E402

def read_routes() -> list[str]:
    """Every route name in tools/traces/routes.tsv (long ones too), the list wf/routes.py shares. Scenario routes
    (a 4th column, from) have no whole-route coverage profile and are left out."""
    with open(os.path.join(bc.MAIN, "tools", "traces", "routes.tsv")) as f:
        rows = [l.rstrip("\n").split("\t") for l in f if l.strip() and not l.startswith("#") and not l.startswith("name\t")]
    return [r[0] for r in rows if not (len(r) > 3 and r[3].strip())]


ROUTES = read_routes()
COVERAGE = os.path.join(bc.MAIN, "tools", "traces", "coverage")
ROUTECOV = os.path.join(bc.OUT, "routecov.json")
RESULTS = os.path.join(bc.OUT, "uncovered.jsonl")


def cmd_routes(args) -> None:
    blocks = instrument.instrument(bc.LIFTED, os.path.join(bc.OUT, "instrumented-routes"))
    readable = funcindex.readable_functions(bc.GAME)
    pcs: set[int] = set()
    for r in ROUTES:
        path = os.path.join(COVERAGE, f"{r}.prof")
        if not os.path.exists(path):
            path = args.title_prof if r == "title_mash_a" and args.title_prof else ""
        if not path:
            sys.exit(f"no profile for route {r} (title_mash_a: make one with mgba_run --profile-game, pass --title-prof)")
        for line in open(path):
            if line[0] != "#":
                pcs.add(int(line.split()[0], 16))
    out = [{"name": n, "file": os.path.basename(readable[n]), "blocks": blocks[n]["blocks"],
            "uncovered": [b for b in blocks[n]["blocks"] if b not in pcs]}
           for n in sorted(readable) if n in blocks]
    bc.write_json(ROUTECOV, out)
    unc = [r for r in out if r["uncovered"]]
    print(f"{len(out)} readable functions, {sum(len(r['blocks']) for r in out)} blocks; {len(unc)} with blocks no route "
          f"runs ({sum(1 for r in unc if len(r['uncovered']) == len(r['blocks']))} never run), "
          f"{sum(len(r['uncovered']) for r in out)} such blocks")


def resline(out: str, name: str) -> str:
    return next((line.strip() for line in out.splitlines() if line.startswith(name + " ")), "")


def one(name: str, route: dict, blocks: dict, inputs: dict) -> dict:
    lead = set(blocks[name]["blocks"])
    target = set(route[name]["uncovered"])
    rec = {"name": name, "file": route[name]["file"], "blocks": len(lead), "route_uncovered": sorted(target)}
    hits: set[int] = set()
    out, trials = bc.run_cov(["-n", str(bc.TRIALS), name])
    rec["random"] = resline(out, name)
    for t in trials:
        hits |= set(t["hits"]) & lead
    snaps = os.path.join(bc.SNAPSHOTS, name)
    if bc.snapshot_files(snaps):
        out, trials = bc.run_cov(["-S", snaps, name])
        rec["captured"] = resline(out, name)
        for t in trials:
            hits |= set(t["hits"]) & lead
    d = bc.oracle_dir(name)
    if d:
        contract = os.path.join(d, "contract.txt")
        out, trials = bc.run_cov(["-G", d], {"ORACLE_LIFTED": "1", "ORACLE_CONTRACT": contract})
        counted = bc.oracle_counted(d, name, out, contract)
        for t in trials:
            if t["label"] in counted:
                hits |= set(t["hits"]) & lead
        g = subprocess.run([bc.DIFFTEST, "-G", d], cwd=os.path.join(bc.WORK, "cport"), capture_output=True, text=True,
                           env={**bc.ENV, "ORACLE_CONTRACT": contract}, timeout=1800)
        rec["oracle_states_counted"] = len(counted)
        rec["oracle_diffs"] = [line.strip() for line in g.stdout.splitlines()
                               if (m := re.match(r"(snap_\w+?_(\d+))\.bin: (MEM|REG)", line))
                               and oracle.explained(d, name, m.group(2), contract, bc.DIFFTEST) is None]
    rec["reached_by_checks"] = sorted(hits & target)
    remaining = target - hits
    rec["remaining"] = sorted(remaining)
    if remaining:
        try:
            f = bc.fuzz_one(name, {"uncovered": sorted(remaining)}, blocks[name], inputs.get(name, ()), 6, 32, 1)
        except Exception as ex:
            f = {"error": repr(ex)}
        keep = os.path.join(bc.OUT, "fuzz", name)
        contract = os.path.join(keep, "..", f"{name}.contract")
        f["oracle_differ_real"] = [line for line in (f.get("compare") or {}).get("oracle_differ", [])
                                   if (m := re.match(r"(snap_\w+?_(\d+))\.bin: (MEM|REG)", line))
                                   and oracle.explained(keep, name, m.group(2), contract, bc.DIFFTEST) is None]
        rec["fuzz"] = f
    return rec


def cmd_run(args) -> None:
    for u in oracle.units():
        bc._units[u[0]] = u
    run_cov = bc.run_cov

    def bounded(argv, extra_env=None, timeout=240):   # a random input that loops must not hold a worker
        try:
            return run_cov(argv, extra_env, timeout)
        except subprocess.TimeoutExpired:
            return "TIMEOUT", []
    bc.run_cov = bounded
    blocks = bc.read_json(os.path.join(bc.OUT, "blocks.json"))
    route = {r["name"]: r for r in bc.read_json(ROUTECOV)}
    inputs = bc.contract_inputs()
    names = sorted(n for n, r in route.items() if r["uncovered"] and n in blocks)
    if args.functions:
        names = [n for n in names if n in set(args.functions)]
    done = {r["name"] for r in bc.read_jsonl(RESULTS)}
    todo = [n for n in names if n not in done]
    print(f"{datetime.datetime.now():%H:%M:%S} {len(todo)} functions", flush=True)
    lock = threading.Lock()
    count = {"n": 0}

    def wrap(name: str) -> None:
        try:
            bc.append_jsonl(RESULTS, one(name, route, blocks, inputs))
        except Exception as ex:
            bc.append_jsonl(RESULTS, {"name": name, "error": repr(ex)})
        with lock:
            count["n"] += 1
            if count["n"] % 50 == 0:
                print(f"{datetime.datetime.now():%H:%M:%S} {count['n']}/{len(todo)}", flush=True)
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        list(pool.map(wrap, todo))


def main() -> None:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("routes")
    p.add_argument("--title-prof", default="")
    p = sub.add_parser("run")
    p.add_argument("--jobs", type=int, default=4)
    p.add_argument("functions", nargs="*")
    args = ap.parse_args()
    {"routes": cmd_routes, "run": cmd_run}[args.cmd](args)


if __name__ == "__main__":
    main()
