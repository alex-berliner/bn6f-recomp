#!/usr/bin/env python3
"""Runtime evidence for hypothesis function entries: intervene on the spare, judge, record (PROCESS.md §6).

  tools/runtime_judge.py pick [--count N]          the next executed hypothesis functions with a route
  tools/runtime_judge.py run [--count N]           intervene-pilot on the spare for them, wait, fetch the results
  tools/runtime_judge.py packets RUN               the judge packets (build-claude-convert/_runtime/RUN/packets.md)
  tools/runtime_judge.py apply RUN VERDICTS.json   write the runtime evidence and the judged status

A symbols/db entry is confirmed only with runtime evidence (PROCESS.md §6). The discovery batches got it with
`wf intervene` (null, skip, return:0, return:1 on a recorded route; docs/workflows/intervene-notes.md) and a
judge who compared the screenshots with the name. This tool does the same for the hypothesis function entries
the routes execute (build/intervene/exec-maps-spare), without the discover graph's worktrees: the pilot only
reads the ROM, and `apply` edits the entries in place, so a batch of the conversion loop can run meanwhile.

pick: hypothesis function entries whose function the routes execute, Thumb, in ROM (0x08...), 16 to 200 bytes,
not tried before (build-claude-convert/_runtime/tried.tsv); each with the route among those executing it whose
trace is smallest.
run: `./wf intervene-pilot --random 0 --jobs 2 --only NAME@ROUTE ...` on the spare (2 jobs, so the conversion
loop's suite keeps the other cores), then copies pilot.tsv, every result.json and the screenshots back.
packets: per function with at least one intervention whose anchors differ (and a deterministic null): the entry's
summary and interface, the per-intervention anchor differences, and the compare PNGs (baseline | patched | diff).
A function where nothing differs has no runtime evidence that tells anything: it stays as it is.
apply: VERDICTS.json is [{"symbol", "verdict": confirmed|probable|hypothesis, "reason", "screens"}]: confirmed
when the effects fit the entry's meaning specifically, probable when they fit but do not single it out,
hypothesis when they contradict it or say nothing. Every judged entry gets a `runtime` evidence item (the
anchors, the judge's reading of the screenshots, the verdict) whose reproduce is the exact `./wf intervene`
command of its most telling intervention.
"""
from __future__ import annotations

import argparse
import datetime
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))
OUT = ROOT / "build-claude-convert" / "_runtime"
SPARE = "alex@10.67.1.167"
ENV = "export ROOT=$HOME/recomp PATH=$HOME/arm13/usr/bin:$PATH WF_REPO=$HOME/recomp"
FRAMES = 120


def sh(cmd: str, timeout: int = 600) -> subprocess.CompletedProcess:
    return subprocess.run(cmd, shell=True, capture_output=True, text=True, timeout=timeout)


def ssh(cmd: str, timeout: int = 120) -> subprocess.CompletedProcess:
    return subprocess.run(["ssh", "-n", "-o", "ConnectTimeout=10", SPARE, cmd], capture_output=True, text=True,
                          timeout=timeout)


def tried() -> set[str]:
    f = OUT / "tried.tsv"
    return {l.split("\t")[0] for l in f.read_text().splitlines()} if f.exists() else set()


def pick(count: int) -> list[tuple[str, str]]:
    import collections
    import coverage
    import funcindex
    import north_star
    st = north_star.statuses()
    units = funcindex.unit_ranges(funcindex.LIFTED_DIR)
    find = funcindex.unit_finder(units)
    maps = coverage.load_maps(str(ROOT / "build" / "intervene" / "exec-maps-spare"))
    # the routes wf can replay (beastsp_r6 is r6a/b/c now), cheapest first: a short route before a long one
    # (routes.tsv `long`: lockstep takes minutes), a plain route before a scenario (round 4: 11 scenario-route
    # functions, 65 minutes, no difference in any), then the fewest frames to replay
    cost = {}
    for l in (ROOT / "tools" / "traces" / "routes.tsv").read_text().splitlines():
        if l.strip() and not l.startswith(("#", "name\t")):
            f = l.split("\t")
            start = int(f[3]) if len(f) > 3 and f[3].strip() else 0
            cost[f[0]] = (f[2].strip() == "1", bool(start), int(f[1]) - start)   # long, scenario, frames
    maps = {r: pcs for r, pcs in maps.items() if r in cost}
    size = cost
    routes: dict[str, set[str]] = collections.defaultdict(set)
    for r, pcs in maps.items():
        for pc in pcs:
            f = find(pc)
            if f and st.get(f) == "hypothesis":
                routes[f].add(r)
    done = tried()
    out = []
    for f in sorted(routes):
        lo, hi = units[f][0], units[f][1]
        if f in done or not (0x08000000 <= lo < 0x0A000000) or not 16 <= hi - lo <= 200 or lo & 1:
            continue
        out.append((f, min(routes[f], key=lambda r: (size[r], r))))
    out.sort(key=lambda x: (size[x[1]], x[0]))       # the functions a short route reaches first
    return out[:count]


def run(count: int) -> str:
    picks = pick(count)
    if not picks:
        sys.exit("nothing left to pick")
    only = " ".join(f"--only {n}@{r}" for n, r in picks)
    log = f"/tmp/runtime-judge-{datetime.datetime.now():%Y%m%d-%H%M%S}.log"
    r = ssh(f"cd ~/recomp && {ENV} && ./wf intervene-pilot --random 0 --jobs 2 --frames {FRAMES} {only} > {log} 2>&1; "
            f"grep -o 'intervene-pilot-[0-9-]*' {log} | head -1", timeout=4 * 3600)
    run_id = r.stdout.strip().splitlines()[-1] if r.stdout.strip() else ""
    if not run_id:
        sys.exit(f"the pilot printed no run id; see {SPARE}:{log}")
    d = OUT / run_id
    d.mkdir(parents=True, exist_ok=True)
    f = sh(f"rsync -a --include='*/' --include='pilot.tsv' --include='result.json' --include='compare_*.png' "
           f"--exclude='*' {SPARE}:recomp/build-wf-runs/{run_id}/ {d}/", 1800)
    if f.returncode:
        sys.exit("rsync failed: " + f.stderr[-300:])
    if not (d / "pilot.tsv").exists():
        sys.exit(f"{run_id} wrote no pilot.tsv (the pilot failed); see {SPARE}:{log}")
    with open(OUT / "tried.tsv", "a") as t:
        for n, rt in picks:
            t.write(f"{n}\t{rt}\t{run_id}\n")
    print(run_id)
    return run_id


def results(run_id: str) -> dict[str, list[dict]]:
    d = OUT / run_id
    out: dict[str, list[dict]] = {}
    for p in sorted(d.glob("*/result.json")):
        r = json.loads(p.read_text())
        r["_dir"] = p.parent
        out.setdefault(r["function"], []).append(r)
    return out


def anchors(r: dict) -> str:
    diffs = [f"{a['name']}@{a['first_frame']} x{a['differing_frames']}" for a in r.get("anchor_diffs", [])
             if a.get("differing_frames")]
    return (", ".join(diffs) or "no difference") + (" HUNG" if r.get("hung") else "")


def telling(rs: list[dict]) -> list[dict]:
    """The function's results, or [] when its null run is not deterministic or no intervention changed anything."""
    null = [r for r in rs if r["intervention"] == "null"]
    if not null or not null[0].get("deterministic"):
        return []
    others = [r for r in rs if r["intervention"] != "null"]
    return rs if any(not r.get("deterministic") for r in others) else []


def label(r: dict) -> str:
    return r["intervention"] + (f":{r['intervention_k']}" if r.get("intervention_k") is not None
                                and ":" not in r["intervention"] else "")


def packets(run_id: str) -> Path:
    import yaml
    out = [f"# Judge packets, {run_id}\n"]
    n = 0
    for fn, rs in sorted(results(run_id).items()):
        rs = telling(rs)
        if not rs:
            continue
        e = yaml.safe_load((ROOT / "symbols" / "db" / f"{fn}.yaml").read_text())
        n += 1
        out.append(f"## {fn}\n\nstatus: {e.get('status')}\nsummary: {e.get('summary')}\ninterface: {e.get('interface')}\n")
        out.append(f"route {rs[0]['route']}, first executed at game frame {rs[0].get('first_frame_executed')}\n")
        for r in rs:
            shots = sorted(str(p) for p in r["_dir"].glob("patched/shots/compare_*.png"))
            out.append(f"- {label(r)}: {anchors(r)}" + (f"\n  screenshots (baseline | patched | diff): {' '.join(shots)}"
                                                       if shots else ""))
        out.append("")
    p = OUT / run_id / "packets.md"
    p.write_text("\n".join(out) + "\n")
    print(f"{n} functions to judge -> {p.relative_to(ROOT)}")
    return p


def apply(run_id: str, verdicts_path: str) -> None:
    import yaml
    verdicts = json.loads(Path(verdicts_path).read_text())
    res = results(run_id)
    today = datetime.date.today().isoformat()
    counts: dict[str, int] = {}
    for v in verdicts:
        fn, verdict = v["symbol"], v["verdict"]
        if verdict not in ("confirmed", "probable", "hypothesis"):
            sys.exit(f"{fn}: verdict {verdict!r}")
        rs = telling(res.get(fn, []))
        if not rs:
            sys.exit(f"{fn}: no telling result in {run_id}")
        path = ROOT / "symbols" / "db" / f"{fn}.yaml"
        e = yaml.safe_load(path.read_text())
        if e.get("status") != "hypothesis":
            print(f"{fn}: status is {e.get('status')} now; left alone")
            continue
        best = max((r for r in rs if r["intervention"] != "null"),
                   key=lambda r: sum(a.get("differing_frames") or 0 for a in r["anchor_diffs"]))
        lines = "; ".join(f"{label(r)}: {anchors(r)}" for r in rs if r["intervention"] != "null")
        e.setdefault("evidence", []).append({
            "method": "runtime",
            "date": today,
            "detail": (f"interventions on {rs[0]['route']} (first executed at game frame {rs[0].get('first_frame_executed')}; "
                       f"null deterministic): {lines}. Screenshots: {v.get('screens', '').strip()} "
                       f"Verdict {verdict}: {v['reason'].strip()}").replace("—", ", "),
            "refs": [f"build-wf-runs/{run_id} (spare)"],
            "reproduce": f"./wf intervene --function {fn} --intervention {label(best)} --route {rs[0]['route']} --frames {FRAMES}",
            "result": f"{label(best)}: {anchors(best)}",
        })
        e["status"] = verdict
        e.setdefault("sources", []).append(f"tools/runtime_judge.py ({run_id}; judged by Claude Haiku from the screenshots)")
        path.write_text(yaml.safe_dump(e, sort_keys=False, width=110, allow_unicode=True))
        counts[verdict] = counts.get(verdict, 0) + 1
    print(f"{run_id}: {counts}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("pick")
    p.add_argument("--count", type=int, default=24)
    r = sub.add_parser("run")
    r.add_argument("--count", type=int, default=24)
    k = sub.add_parser("packets")
    k.add_argument("run")
    a = sub.add_parser("apply")
    a.add_argument("run")
    a.add_argument("verdicts")
    x = ap.parse_args()
    if x.cmd == "pick":
        for n, rt in pick(x.count):
            print(n, rt)
    elif x.cmd == "run":
        run(x.count)
    elif x.cmd == "packets":
        packets(x.run)
    else:
        apply(x.run, x.verdicts)


if __name__ == "__main__":
    main()
