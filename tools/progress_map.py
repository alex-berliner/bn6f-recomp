#!/usr/bin/env python3
"""The data of the progress map (tools/progress_map.html): every function and data label with its level.

  tools/progress_map.py OUT_DIR        write OUT_DIR/map.json and copy the page to OUT_DIR/index.html
  tools/progress_map.py --readme       draw the functions into docs/progress.svg and put the picture and its numbers at the top of
                                       README.md (tools/push.py does this before every push)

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


LEVELS = (("Idiomatic C", "#3fb950", 3), ("Typed C", "#2c74c9", 2), ("Register form", "#e3b341", 1), ("Lifted only", "#ef6a6a", 0))
START, END = "<!-- progress: written by tools/progress_map.py --readme -->", "<!-- /progress -->"


def treemap(items: list[tuple], x: float, y: float, w: float, h: float) -> list[tuple]:
    """Squarified treemap of (what, size), biggest first, in a box: (what, x, y, w, h). The same layout as progress_map.html."""
    out: list[tuple] = []
    total = sum(v for _, v in items)
    if not total or w <= 0 or h <= 0:
        return out
    k, i = w * h / total, 0
    while i < len(items):
        side, row, j, best = min(w, h), 0.0, i, float("inf")
        while j < len(items):
            n = row + items[j][1] * k
            thick = n / side
            worst = max(thick / (items[j][1] * k / thick), items[i][1] * k / thick / thick)
            if worst > best:
                break
            best, row, j = worst, n, j + 1
        thick, at = row / side, 0.0
        for what, v in items[i:j]:
            long = v * k / thick
            out.append((what, x, y + at, thick, long) if w >= h else (what, x + at, y, long, thick))
            at += long
        if w >= h:
            x, w = x + thick, w - thick
        else:
            y, h = y + thick, h - thick
        i = j
    return out


def picture(f: list[list], north: float, when: str) -> str:
    """The functions as an SVG: a tile per function, sized by its original code, one outlined block per source file."""
    wide, top, high = 1200, 122, 720
    files: dict[str, list] = {}
    for r in f:
        files.setdefault(r[5], []).append(r)
    blocks = treemap(sorted(((rs, sum(r[2] for r in rs)) for rs in files.values()), key=lambda b: -b[1]), 12, top, wide - 24, high)
    tiles: dict[int, list[str]] = {level: [] for *_, level in LEVELS}
    for rs, x, y, w, h in blocks:
        for r, a, b, c, d in treemap(sorted(((r, r[2]) for r in rs), key=lambda t: (-t[1], t[0][3])), x + 1, y + 1, w - 2, h - 2):
            gap = .5 if c > 3 and d > 3 else 0
            c, d = max(c - gap, .4), max(d - gap, .4)
            tiles[r[3]].append(f"M{a:.1f} {b:.1f}h{c:.1f}v{d:.1f}h-{c:.1f}z")
    n = Counter(r[3] for r in f)
    font = 'font-family="system-ui,-apple-system,Segoe UI,Helvetica,Arial,sans-serif"'
    o = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {wide} {top + high + 42}" role="img" {font}>',
         f"<title>{len(f):,} functions by conversion level: " + ", ".join(f"{name} {n[level]:,}" for name, _, level in LEVELS) + "</title>",
         f'<rect width="{wide}" height="{top + high + 42}" rx="10" fill="#0a1216"/>',
         f'<text x="14" y="46" font-size="34" font-weight="700" fill="#eef4f7">{100 * n[3] / len(f):.1f}% of {len(f):,} functions are idiomatic C</text>',
         f'<text x="{wide - 14}" y="46" font-size="20" text-anchor="end" fill="#9fb0bc">Overall progress {north:.1f}%</text>']
    x = 14
    for name, color, level in LEVELS:
        text = f"{name} {n[level]:,}"
        o.append(f'<rect x="{x}" y="75" width="18" height="18" rx="3" fill="{color}"/><text x="{x + 26}" y="91" font-size="20" fill="#eef4f7">{text}</text>')
        x += 26 + 11 * len(text) + 30
    o += [f'<path fill="{color}" d="{"".join(tiles[level])}"/>' for _, color, level in LEVELS if tiles[level]]
    o.append('<path fill="none" stroke="#dfe8ec" d="' + "".join(f"M{x + .5:.1f} {y + .5:.1f}h{max(w - 1, 1):.1f}v{max(h - 1, 1):.1f}h-{max(w - 1, 1):.1f}z" for _, x, y, w, h in blocks) + '"/>')
    o.append(f'<text x="14" y="{top + high + 27}" font-size="17" fill="#9fb0bc">A tile is one function, sized by its original code. An outlined block is one source file. {when}</text></svg>')
    return "\n".join(o) + "\n"


def readme(root: Path = ROOT) -> None:
    """docs/progress.svg and the block at the top of README.md."""
    f = functions()
    c = Counter(r[3] for r in f)
    assert c == +ns.conversion(), "not north_star.py's counts"
    sym, _ = ns.symbols()
    north = (ns.pct(c) + ns.pct(sum(sym.values(), Counter()))) / 2
    (root / "docs/progress.svg").write_text(picture(f, north, f"{dt.datetime.now():%Y-%m-%d}"))
    block = (f"{START}\n![{100 * c[3] / len(f):.1f}% of {len(f):,} functions are idiomatic C](docs/progress.svg)\n\n"
             f"**Idiomatic C** reads like hand-written code. **Typed C** still passes some values the way the assembly did.\n"
             f"**Register form** works on CPU registers, and **lifted only** is the automatic translation. Wireless-adapter code and\n"
             f"the data labels are not in the picture. The {sum(r[6] and r[3] == 3 for r in f):,} functions that nothing calls count as idiomatic once their interface\n"
             f"is typed. The overall number averages C code and documented symbols\n"
             f"(`python3 tools/north_star.py`).\n{END}\n")
    p = root / "README.md"
    s = p.read_text()
    if START in s:
        s = s[:s.index(START)] + block + s[s.index(END) + len(END) + 1:]
    else:
        title, rest = s.split("\n", 1)
        s = f"{title}\n\n{block}{rest}"
    p.write_text(s)
    print(f"docs/progress.svg and README.md: {c[3]:,} of {len(f):,} idiomatic, overall {north:.1f}%")


def main() -> None:
    if sys.argv[1] == "--readme":
        readme()
        return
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
