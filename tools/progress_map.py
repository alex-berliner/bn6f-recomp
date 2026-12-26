#!/usr/bin/env python3
"""The data of the progress map (tools/progress_map.html): every function and data label with its level.

  tools/progress_map.py OUT_DIR        write OUT_DIR/map.json and copy the page to OUT_DIR/index.html

The levels are north_star.py's own (conversion(), symbols()); the wireless-adapter code is left out there and here. A function's
size is its code in the disassembly, from its label to its func_end (tables that follow it do not count). The history is the last row of each day in build/north-star-levels.tsv.
"""
from __future__ import annotations

import bisect
import datetime as dt
import json
import re
import shutil
import subprocess
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/abi")]
import cast_pass  # noqa: E402
import funcindex  # noqa: E402
import north_star as ns  # noqa: E402
import project_stats  # noqa: E402

NM = next(p for p in (ROOT / "toolchain/bin/arm-none-eabi-nm", Path.home() / "arm13/usr/bin/arm-none-eabi-nm") if p.exists())
SOURCE = re.compile(r"\b([0-9A-F]{8})-[0-9A-F]{8} (?:THUMB|ARM), bn6f ([^\s:]+)")


def code_ends() -> dict[int, int]:
    """Start address of a function -> where its code ends: the first symbol after the last label before its func_end line in bn6f."""
    nm = subprocess.run([str(NM), str(ROOT / "bn6f/bn6f.elf")], capture_output=True, text=True, check=True).stdout
    at = {w[2]: int(w[0], 16) & ~1 for w in map(str.split, nm.splitlines()) if len(w) == 3}
    order, out = sorted(set(at.values())), {}
    for p in (ROOT / "bn6f").rglob("*.s"):
        start = last = 0
        for line in p.read_text(errors="replace").splitlines():
            if re.match(r"\s*(?:thumb|arm)_(?:func|local)_start", line):
                start = 0
            elif m := re.match(r"(\w+)::?", line):
                last = at.get(m[1], last)
                start = start or last
            elif start and re.match(r"\s*(?:thumb|arm)_(?:func|local)_end", line):
                k = bisect.bisect_right(order, last)
                out[start], start = order[k] if k < len(order) else last, 0
    return out


def functions() -> list[list]:
    """[name, address, size, C level, symbol level, bn6f file, dead] per unit, by address."""
    where = {int(m[1], 16): m[2] for p in Path(funcindex.LIFTED_DIR).glob("*.c") for m in SOURCE.finditer(p.read_text())}
    gone, dead, st = ns.out_of_scope(), ns.dead_code(), ns.statuses()
    readable, kinds, internal = set(funcindex.readable_functions(funcindex.GAME_DIR)), project_stats.lint_kinds(), ns.internal_typed()
    cast_pass.prefetch([n for n in ns.typed_parts() if ns.idiomatic_without_casts(n)])
    ends, out = code_ends(), []
    for n, (start, end) in funcindex.unit_ranges(funcindex.LIFTED_DIR).items():
        if n in gone:
            continue
        if n not in readable:
            c = 2 if n in internal else 0
        elif kinds.get(n) != "adapter":
            c = 1
        else:
            c = 3 if n in dead or ns.idiomatic(n) else 2
        out.append([n, start, max(min(end, ends.get(start, end)) - start, 2), c, ns.level(n, bool(ns.FUNC_PLACEHOLDER.match(n)), st), where.get(start, "?"), int(n in dead)])
    return sorted(out, key=lambda r: r[1])


def labels() -> list[list]:
    """[name, symbol level, bn6f file] per data label."""
    st, out = ns.statuses(), {}
    for p in sorted(set((ROOT / "bn6f/data").rglob("*.s"))):
        for m in ns.LABEL.finditer(p.read_text(errors="replace")):
            if not ns.BRANCH_TARGET.match(m[1]):
                out.setdefault(m[1], [m[1], ns.level(m[1], bool(ns.DATA_PLACEHOLDER.match(m[1])), st), p.relative_to(ROOT / "bn6f/data").as_posix()])
    return list(out.values())


def main() -> None:
    dest = Path(sys.argv[1])
    dest.mkdir(parents=True, exist_ok=True)
    f, d = functions(), labels()
    sym, _ = ns.symbols()
    c_levels, s_levels = Counter(r[3] for r in f), Counter(r[4] for r in f)
    assert c_levels == +ns.conversion() and s_levels == +sym["functions"] and Counter(r[1] for r in d) == +sym["data labels"], "not north_star.py's counts"
    c_pct, s_pct = ns.pct(c_levels), ns.pct(sum(sym.values(), Counter()))
    days = {}
    for line in ns.HISTORY.read_text().splitlines():
        if line and not line.startswith("#"):
            w = line.split("\t")
            days[w[0][:10]] = [w[0][:10], float(w[1]), float(w[2]), float(w[3])]
    now = dt.datetime.now()
    days[f"{now:%Y-%m-%d}"] = [f"{now:%Y-%m-%d}", round((c_pct + s_pct) / 2, 2), round(s_pct, 2), round(c_pct, 2)]
    head = subprocess.run(["git", "rev-parse", "--short=9", "HEAD"], cwd=ROOT, capture_output=True, text=True).stdout.strip()
    data = {"when": f"{now:%Y-%m-%d %H:%M}", "commit": head, "north": round((c_pct + s_pct) / 2, 1), "c": round(c_pct, 1), "s": round(s_pct, 1),
            "fields": [sym["struct fields"][i] for i in range(4)], "history": [days[k] for k in sorted(days)], "functions": f, "labels": d}
    (dest / "map.json").write_text("[" + json.dumps(data, separators=(",", ":")) + "]\n")
    shutil.copy(ROOT / "tools/progress_map.html", dest / "index.html")
    print(data["when"], head, f"north star {data['north']}%, {len(f)} functions, {len(d)} labels", dict(c_levels))


if __name__ == "__main__":
    main()
