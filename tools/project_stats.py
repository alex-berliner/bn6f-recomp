#!/usr/bin/env python3
"""The project's progress in numbers, from the tree, git and the route maps (no emulator runs).

  tools/project_stats.py [--maps DIR] [--suite DIR | --suite-spare TAG] [--weekly] [--json]

  functions   lifted functions (tools/funcindex.py lifted_units, the lifter's headers in cport/src/lifted),
              readable functions (`Next NAME(void) {` overrides in cport/src/game) and their share, and
              tools/abi/lint.py's split of them: thin adapters over typed C, or register-form bodies
  names       the game's functions by name quality, from bn6f's own sources (thumb/arm _func_start and
              _local_start labels): placeholder (sub_8001234, or a bare prefix plus an address such as
              sound_80006A2, or a name with Unk in it plus an address), named-with-address
              (sound_dispatchSoundRequest_8000642), named; plus the symbols/db entries
  coverage    the lifted functions the routes' execution maps enter (tools/verify/coverage.py load_maps, default
              build/intervene/exec-maps-spare, refreshed by `tools/verify/coverage.py target --spare`), the readable
              ones among them, and coverage.py target's never-run count
  suite       routes in tools/traces/routes.tsv, and one suite run's wall time and failures: from the
              first replay log's birth to DONE (suite.sh writes no start time); --suite-spare TAG reads
              check/TAG on the build box (ssh alex@10.67.1.167)
  progress    every lifted function in one of three states, by count and code bytes (funcindex.unit_ranges),
              split into executed by some route map and never executed: typed (a readable override that
              lint.py calls a thin adapter over typed C), register form (a readable override that is a
              register body), lifted (no readable override). Needs the maps (--maps)
  gate        commits that skipped the commit gate: messages that mention --no-verify or carry a
              'Gate-skipped:' line, and the post-commit hook's local log (tools/install_hooks.sh)
  history     per month (--weekly: per week) at the last commit before the period's end: readable
              functions, named and placeholder functions in the bn6f commit recorded then, symbols/db entries

Standard library only. The history reads git objects only, so it needs no checkout.
"""
from __future__ import annotations

import argparse
import datetime
import glob
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools", "verify"))
import coverage  # noqa: E402
import funcindex  # noqa: E402

BN6F = os.path.join(ROOT, "bn6f")
SPARE = "alex@10.67.1.167"
START_RE = re.compile(r"^\s*(?:thumb|arm)_(func|local)_start\b\s*(\w*)")
LABEL_RE = re.compile(r"^(\w+):")
HEX = r"[0-9A-Fa-f]{6,8}"


def git(*args: str, cwd: str = ROOT) -> str:
    return subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True, text=True, timeout=300).stdout


def name_class(name: str) -> str:
    """placeholder, named-addr or named (see the module comment)."""
    m = re.fullmatch(rf"(.*?)_?({HEX})", name)
    if not m:
        return "named"
    stem = m.group(1)
    if not stem or re.fullmatch(r"[a-z]+", stem) or "unk" in stem.lower():
        return "placeholder"
    return "named-addr"


def bn6f_function_names(commit: str) -> list[str]:
    """The function labels in bn6f's .s files at COMMIT (a bn6f commit)."""
    out = git("grep", "-h", "-A3", "-E", r"^\s*(thumb|arm)_(func|local)_start\b", commit, "--", "*.s", cwd=BN6F)
    names, want_label = [], False
    for line in out.splitlines():
        m = START_RE.match(line)
        if m:
            if m.group(1) == "func" and m.group(2):
                names.append(m.group(2))
                want_label = False
            else:
                want_label = True
            continue
        if want_label:
            lm = LABEL_RE.match(line)
            if lm:
                names.append(lm.group(1))
                want_label = False
    return names


def name_counts(names: list[str]) -> dict[str, int]:
    counts = {"placeholder": 0, "named-addr": 0, "named": 0}
    for n in names:
        counts[name_class(n)] += 1
    counts["total"] = len(names)
    return counts


def readable_at(commit: str) -> int:
    """funcindex's READABLE count over cport/src/game's .c files at COMMIT (bodies may span lines, so not git grep)."""
    paths = [p for p in git("ls-tree", "-r", "--name-only", commit, "cport/src/game/").splitlines() if p.endswith(".c")]
    if not paths:
        return 0
    blobs = subprocess.run(["git", "cat-file", "--batch"], cwd=ROOT, input="".join(f"{commit}:{p}\n" for p in paths).encode(),
                           capture_output=True, check=True, timeout=300).stdout
    return len(funcindex.READABLE.findall(blobs.decode("utf-8", "replace")))


def db_entries_at(commit: str) -> int:
    try:
        return sum(1 for p in git("ls-tree", "-r", "--name-only", commit, "symbols/db/").splitlines() if p.endswith(".yaml"))
    except subprocess.CalledProcessError:
        return 0


_LINT: dict | None = None


def lint_report() -> dict:
    """tools/abi/lint.py's JSON report of cport/src/game (run once per process)."""
    global _LINT
    if _LINT is None:
        out = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "abi", "lint.py"), "--quiet"],
                             capture_output=True, text=True, timeout=600).stdout
        _LINT = json.loads(out) if out.strip() else {"totals": {}, "files": {}}
    return _LINT


def lint_kinds() -> dict[str, str]:
    """Kind (typed, next, adapter) of every non-static function lint.py sees, by name."""
    return {fn["name"]: fn["kind"] for fns in lint_report()["files"].values() for fn in fns
            if not fn.get("static")}


def functions() -> dict:
    units = funcindex.lifted_units(funcindex.LIFTED_DIR)
    readable = funcindex.readable_functions(funcindex.GAME_DIR)
    lifted_readable = set(readable) & set(units)
    by_kind = lint_report()["totals"].get("by_kind", {})
    kinds = {"typed_c_functions": by_kind["typed"], "register_bodies": by_kind["next"],
             "thin_adapters": by_kind["adapter"]} if by_kind else {}
    return {"lifted": len(units), "readable": len(lifted_readable), **kinds,
            "readable_share": round(len(lifted_readable) / len(units), 4) if units else 0.0,
            "readable_not_lifted": sorted(set(readable) - set(units))}


def coverage_stats(maps_dir: str) -> dict:
    units = funcindex.lifted_units(funcindex.LIFTED_DIR)
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    find = funcindex.unit_finder(funcindex.unit_ranges(funcindex.LIFTED_DIR))
    maps = coverage.load_maps(maps_dir)
    pcs = set().union(*maps.values()) if maps else set()
    hit = {find(pc) for pc in pcs} - {None}
    out = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "verify", "coverage.py"), "target", "--maps", maps_dir],
                         capture_output=True, text=True, timeout=600).stdout
    target = re.search(r"target: (\d+) never run", out)
    return {"maps": len(maps), "maps_dir": os.path.relpath(maps_dir, ROOT), "lifted_executed": len(hit),
            "lifted_executed_share": round(len(hit) / len(units), 4) if units else 0.0,
            "readable_executed": len(hit & readable), "readable_never_executed": len(readable - hit),
            "target_never_run": int(target.group(1)) if target else None}


def progress(maps_dir: str) -> dict:
    """Count and bytes of typed, register-form and lifted functions, executed or never (see the docstring)."""
    ranges = funcindex.unit_ranges(funcindex.LIFTED_DIR)
    readable = set(funcindex.readable_functions(funcindex.GAME_DIR))
    kinds = lint_kinds()
    find = funcindex.unit_finder(ranges)
    maps = coverage.load_maps(maps_dir)
    hit = {find(pc) for pc in set().union(*maps.values())} - {None} if maps else set()
    out = {s: {"functions": 0, "bytes": 0, "executed": 0, "executed_bytes": 0}
           for s in ("typed", "register", "lifted")}
    for name, (lo, hi) in ranges.items():
        state = "lifted" if name not in readable else ("typed" if kinds.get(name) == "adapter" else "register")
        row = out[state]
        row["functions"] += 1
        row["bytes"] += hi - lo
        if name in hit:
            row["executed"] += 1
            row["executed_bytes"] += hi - lo
    return {"maps": len(maps), **out}


def gate_skips() -> dict:
    """Commits that skipped the gate: self-reported in history, and the post-commit hook's local log."""
    log = git("log", "--format=%H%x00%B%x01")
    reported = sum(1 for m in log.split("\x01") if re.search(r"no-verify|^Gate-skipped:", m, re.I | re.M))
    path = git("rev-parse", "--git-path", "gate-skipped.log").strip()
    path = path if os.path.isabs(path) else os.path.join(ROOT, path)
    logged = sum(1 for _ in open(path)) if os.path.exists(path) else 0
    return {"reported_in_messages": reported, "logged_by_hook": logged}


def suite_stats(suite_dir: str | None, spare_tag: str | None) -> dict:
    routes, long_routes, sections = 0, 0, 0
    for line in open(coverage.ROUTES_TSV):
        if not line.strip() or line.startswith("#") or line.startswith("name\t"):
            continue
        cols = line.rstrip("\n").split("\t")
        routes += 1
        long_routes += len(cols) > 2 and cols[2] == "1"
        sections += len(cols) > 3 and cols[3] != ""
    res: dict = {"routes": routes, "long_routes": long_routes, "routes_with_from": sections}
    script = "cd %s && stat -c '%%W %%Y %%n' DONE *.log && cat DONE"
    if spare_tag:
        out = subprocess.run(["ssh", "-o", "ConnectTimeout=5", SPARE, script % f"recomp/check/{spare_tag}"],
                             capture_output=True, text=True, timeout=60).stdout
        res["run"] = f"{SPARE}:recomp/check/{spare_tag}"
    elif suite_dir:
        out = subprocess.run(["sh", "-c", script % suite_dir], capture_output=True, text=True, timeout=60).stdout
        res["run"] = suite_dir
    else:
        return res
    births, done, done_line = [], None, ""
    for line in out.splitlines():
        parts = line.split(" ", 2)
        if len(parts) == 3 and parts[0].isdigit():
            if parts[2] == "DONE":
                done = int(parts[1])
            elif int(parts[0]) > 0:
                births.append(int(parts[0]))
        else:
            done_line = line
    if done and births:
        res["wall_s"] = done - min(births)
    res["done"] = done_line
    return res


def history(weekly: bool) -> list[dict]:
    first = datetime.date.fromisoformat(git("log", "--reverse", "--format=%cs").split()[0])
    today = datetime.date.today()
    ends = []
    if weekly:
        d = first + datetime.timedelta(days=(6 - first.weekday()) % 7 + 1)   # the Monday after the first commit
        while d <= today:
            ends.append(d)
            d += datetime.timedelta(days=7)
    else:
        y, m = first.year, first.month
        while True:
            y, m = (y + 1, 1) if m == 12 else (y, m + 1)
            d = datetime.date(y, m, 1)
            if d > today:
                break
            ends.append(d)
    ends.insert(0, first + datetime.timedelta(days=1))   # the end of the first day
    ends.append(today + datetime.timedelta(days=1))
    rows = []
    for end in ends:
        commit = git("rev-list", "-1", f"--before={end.isoformat()} 00:00", "HEAD").strip()
        if not commit:
            continue
        row = {"before": end.isoformat(), "commit": commit[:8], "readable": readable_at(commit),
               "db_entries": db_entries_at(commit)}
        try:
            sub = git("rev-parse", f"{commit}:bn6f").strip()
            row.update(name_counts(bn6f_function_names(sub)))
        except subprocess.CalledProcessError as e:
            row["names_error"] = (e.stderr or "").strip()[:80]
        rows.append(row)
    return rows


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--maps", default=os.path.join(ROOT, "build", "intervene", "exec-maps-spare"))
    ap.add_argument("--suite", help="a local suite output directory (check/TAG)")
    ap.add_argument("--suite-spare", metavar="TAG", help="check/TAG on the build box")
    ap.add_argument("--weekly", action="store_true")
    ap.add_argument("--json", action="store_true")
    opt = ap.parse_args()

    stats = {"head": git("rev-parse", "--short=8", "HEAD").strip(),
             "bn6f": git("rev-parse", "--short=8", "HEAD", cwd=BN6F).strip(),
             "functions": functions(),
             "names": name_counts(bn6f_function_names("HEAD")),
             "db_entries": len(glob.glob(os.path.join(ROOT, "symbols", "db", "*.yaml"))),
             "coverage": coverage_stats(opt.maps),
             "progress": progress(opt.maps),
             "gate": gate_skips(),
             "suite": suite_stats(opt.suite, opt.suite_spare),
             "history": history(opt.weekly)}
    if opt.json:
        json.dump(stats, sys.stdout, indent=1)
        print()
        return
    f, n, c, s = stats["functions"], stats["names"], stats["coverage"], stats["suite"]
    print(f"recomp {stats['head']}, bn6f {stats['bn6f']}")
    print(f"functions: {f['lifted']} lifted, {f['readable']} readable ({f['readable_share']:.1%})"
          + (f": {f['thin_adapters']} thin adapters over typed C, {f['register_bodies']} register-form bodies; "
             f"{f['typed_c_functions']} typed C functions in all" if "thin_adapters" in f else ""))
    print(f"names (bn6f HEAD): {n['total']} functions: {n['named']} named, {n['named-addr']} named with an address, "
          f"{n['placeholder']} placeholder ({n['placeholder'] / n['total']:.1%}); symbols/db: {stats['db_entries']} entries")
    print(f"coverage ({c['maps']} maps in {c['maps_dir']}): {c['lifted_executed']} lifted functions executed "
          f"({c['lifted_executed_share']:.1%}); readable: {c['readable_executed']} executed, "
          f"{c['readable_never_executed']} never; target never run: {c['target_never_run']}")
    pr = stats["progress"]
    print(f"progress ({pr['maps']} maps):  {'functions':>9} {'KB':>6}   {'executed':>8} {'KB':>6}   {'never':>6} {'KB':>6}")
    for st, label in (("typed", "typed C"), ("register", "register form"), ("lifted", "lifted only")):
        r = pr[st]
        print(f"  {label:<20} {r['functions']:>9} {r['bytes'] / 1024:>6.0f}   {r['executed']:>8} "
              f"{r['executed_bytes'] / 1024:>6.0f}   {r['functions'] - r['executed']:>6} "
              f"{(r['bytes'] - r['executed_bytes']) / 1024:>6.0f}")
    g = stats["gate"]
    print(f"gate skipped: {g['reported_in_messages']} commits say so in their message; "
          f"{g['logged_by_hook']} logged by the post-commit hook")
    line = f"suite: {s['routes']} routes ({s['long_routes']} long, {s['routes_with_from']} start from a section)"
    if "wall_s" in s:
        line += f"; {s['run']}: wall {s['wall_s']} s, DONE says '{s['done']}'"
    print(line)
    print("history (at the last commit before each date):")
    print(f"  {'before':10} {'commit':8} {'readable':>8} {'named':>6} {'n+addr':>6} {'placeh.':>7} {'total':>6} {'db':>5}")
    for r in stats["history"]:
        print(f"  {r['before']:10} {r['commit']:8} {r['readable']:>8} {r.get('named', '-'):>6} "
              f"{r.get('named-addr', '-'):>6} {r.get('placeholder', '-'):>7} {r.get('total', '-'):>6} {r['db_entries']:>5}"
              + (f"  ({r['names_error']})" if "names_error" in r else ""))


if __name__ == "__main__":
    main()
