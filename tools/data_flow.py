#!/usr/bin/env python3
"""What the original game does with each data label during the recorded routes (tools/data_flow.c).

  tools/data_flow.py run [-j N] [ROUTE...]    replay the routes (default: all) into build/data-flow/ROUTE.{bits,use,ev}.gz
  tools/data_flow.py show LABEL...            what happened to a label's bytes, route by route

A scenario is watched only from shortly before the frame it leaves its base route at, since the base route is a
route of its own. Every replay is the original ROM, and a route is deterministic, so a run gives the same result again.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import functools
import gzip
import os
import re
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import data_walk  # noqa: E402

OUT = ROOT / "build/data-flow"
TOOL = OUT / "data_flow"
TRACES = ROOT / "tools/traces"
ROM = ROOT / "bn6f/bn6f.gba"
BASE = 0x08000000
FLAGS = ("READ DMA PAL PAL_SAME BG BG_SAME OBJ OBJ_SAME OAM SOUND DEREF INDEX JUMP TEST MAP CHAR BIOS RAM RAM_SAME").split()
F = {n: 1 << i for i, n in enumerate(FLAGS)}
LABEL = re.compile(r"^(\w+)::?", re.M)


@functools.lru_cache(None)
def data_labels() -> dict[str, int]:
    """Every label of bn6f/data in ROM -> its address: the set tools/north_star.py counts."""
    names = {m[1] for p in (ROOT / "bn6f/data").rglob("*.s") for m in LABEL.finditer(p.read_text(errors="replace"))}
    elf = data_walk.elf()
    return {n: elf[n] for n in names if elf.get(n, 0) >= BASE}


@functools.lru_cache(None)
def label_list() -> list[int]:
    return sorted(set(data_labels().values()))


def routes() -> dict[str, tuple[int, int]]:
    """trace name -> (end frame, first watched frame). Sections cut from one trace are one replay."""
    out: dict[str, tuple[int, int]] = {}
    for line in (TRACES / "routes.tsv").read_text().splitlines():
        c = line.split("\t")
        if line.startswith("#") or len(c) < 3 or c[0] == "name":
            continue
        name = (TRACES / f"{c[0]}.trace").resolve().stem
        start = int(c[3]) if len(c) > 3 and c[3] and c[0].startswith("scn_") else 0
        end, old = out.get(name, (0, start))
        out[name] = max(end, int(c[1])), min(old, max(0, start - 300))
    return out


def build() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    src = [ROOT / "tools/data_flow.c", ROOT / "tools/mgba_run.c"]
    if not TOOL.exists() or TOOL.stat().st_mtime < max(p.stat().st_mtime for p in src):
        subprocess.run(["gcc", "-O3", "-march=native", "-include", "mgba/flags.h", "-o", str(TOOL), str(src[0]), "-lmgba"], check=True)
    (OUT / "labels.txt").write_text("".join(f"{a:08x} {data_walk.next_symbol(a):08x}\n" for a in label_list()))


def run_one(name: str, end: int, start: int) -> str:
    out = OUT / name
    env = dict(os.environ, ROOT=str(ROOT))
    sav, poke = TRACES / f"{name}.sav", TRACES / f"{name}.poke"
    if not sav.exists() and poke.exists() and (make := re.findall(r"^# needs-sav: (.+)$", poke.read_text(), re.M)):
        for c in make:       # a start save that is not kept in git: its own line says how to make it
            subprocess.run(["bash", "-c", c], cwd=ROOT, env=env, check=True, capture_output=True)
    args = subprocess.run(["bash", "-c", f'. tools/common.sh; poke_args "$ORIG_ROM" "$TRACES/{name}.trace"'],
                          cwd=ROOT, env=env, capture_output=True, text=True, check=True).stdout.split()
    r = subprocess.run(["nice", str(TOOL), "--flow-out", str(out), "--flow-labels", str(OUT / "labels.txt"), "--flow-from", str(start), str(ROM),
                        "--frames", str(max(200000, 2 * end)), "--game-frame-addr", "0x020093D4", "--quiet", "--bios",
                        str(ROOT / "roms/gba_bios.bin"), "--input", str(TRACES / f"{name}.trace"), "--until-game-frame", str(end), *args],
                       capture_output=True, text=True)
    if r.returncode:
        return f"{name}: failed: {r.stderr[-300:]}"
    for ext in ("bits", "use", "ev"):
        p = OUT / f"{name}.{ext}"
        with gzip.open(OUT / f"{name}.{ext}.gz", "wb", 5) as f:
            f.write(p.read_bytes())
        p.unlink()
    return f"{name}: {r.stderr.strip()[-80:]} " + " ".join(x for x in r.stdout.splitlines() if "reached" in x or "stall" in x)


SELECT: list[str] = []       # look at these routes only


@functools.lru_cache(None)
def done() -> list[str]:
    have = sorted(p.name[:-7] for p in OUT.glob("*.use.gz") if (OUT / f"{p.name[:-7]}.ev.gz").exists())
    return [r for r in have if not SELECT or r in SELECT]


@functools.lru_cache(None)
def bits(route: str) -> dict[int, int]:
    d = gzip.open(OUT / f"{route}.bits.gz").read()
    w = struct.unpack(f"<{len(d) // 4}I", d)
    return dict(zip(w[::2], w[1::2]))


class Event:
    """The first read of a label's first bytes in a new situation (tools/data_flow.c event())."""
    __slots__ = ("addr", "label", "frame", "pc", "site", "lr", "group", "map", "settings", "battle", "song", "r", "at_r", "route")

    def __init__(self, line: str, route: str):
        p = line.split()
        self.addr, self.frame, self.pc, self.site, self.lr = int(p[0], 16), int(p[2]), int(p[3], 16), int(p[4], 16), int(p[5], 16)
        m = int(p[6], 16)
        self.group, self.map, self.settings, self.battle, self.song = m & 0xFF, m >> 8, int(p[7], 16), int(p[8], 16), int(p[9], 16)
        self.r, self.at_r = [int(x, 16) for x in p[10:18]], [int(x, 16) for x in p[18:26]]
        self.label, self.route = label_list()[int(p[1])], route


@functools.lru_cache(None)
def events() -> dict[int, list[Event]]:
    """label address -> its events in all routes"""
    out: dict[int, list[Event]] = collections.defaultdict(list)
    for r in done():
        for line in gzip.open(OUT / f"{r}.ev.gz", "rt"):
            e = Event(line, r)
            out[e.label].append(e)
    return out


@functools.lru_cache(None)
def functions() -> tuple[list[int], list[str]]:
    import funcindex
    rows = sorted((lo, n) for n, (lo, _) in funcindex.unit_ranges(funcindex.LIFTED_DIR).items())
    return [a for a, _ in rows], [n for _, n in rows]


def function_at(pc: int) -> str:
    if pc < 0x4000:
        return "BIOS"
    at, names = functions()
    i = bisect.bisect_right(at, pc) - 1
    return names[i] if i >= 0 else f"0x{pc:08X}"


def flags_text(w: int) -> str:
    return "+".join(n for n in FLAGS if w & F[n])


def show(names: list[str]) -> None:
    for n in names:
        a = data_labels()[n]
        end = data_walk.next_symbol(a)
        print(f"{n} 0x{a:08X} {end - a} bytes")
        for r in done():
            c = collections.Counter(bits(r).get(i, 0) for i in range(a - BASE, end - BASE))
            c.pop(0, None)
            if c:
                print(f"  {r}: " + ", ".join(f"{k} bytes {flags_text(w)}" for w, k in c.most_common(4)))
        for e in events().get(a, [])[:8]:
            print(f"  {e.route} frame {e.frame}: read by {function_at(e.pc)} (from {function_at(e.site)}, lr {function_at(e.lr)}) "
                  f"map {e.group:02X}:{e.map:02X} settings {e.settings:08X} song 0x{e.song:X}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("run"); p.add_argument("-j", type=int, default=5); p.add_argument("--again", action="store_true"); p.add_argument("routes", nargs="*")
    p = sub.add_parser("show"); p.add_argument("labels", nargs="+")
    a = ap.parse_args()
    if a.cmd == "show":
        return show(a.labels)
    build()
    rs = routes()
    todo = [n for n in a.routes or rs if a.again or not (OUT / f"{n}.ev.gz").exists()]
    todo.sort(key=lambda n: -(rs[n][0] - rs[n][1] * 0.8))
    with ThreadPoolExecutor(a.j) as ex:
        for line in ex.map(lambda n: run_one(n, *rs[n]), todo):
            print(line, flush=True)


if __name__ == "__main__":
    main()
