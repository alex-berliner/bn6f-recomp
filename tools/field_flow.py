#!/usr/bin/env python3
"""What the original game does with every struct field during the recorded routes (tools/field_flow.c).

  tools/field_flow.py run [-j N] [ROUTE...]    replay the routes (default: all) into build/field-flow/ROUTE.{use,ticks.gz,blocks}
  tools/field_flow.py show FIELD...            the instructions that read and write a field (oStruct_Field) and the values

The instances are the typed RAM globals of cport/include/bn6f_structs.h (addresses in cport/bn6f_globals.ld) and the
structs that lie inside them (the sprite of an object, AIState and AIAttackVars in AIData). A route is deterministic, so
a run gives the same result again.
"""
from __future__ import annotations

import argparse
import collections
import functools
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import data_flow as df  # noqa: E402
import name_data  # noqa: E402

OUT = ROOT / "build/field-flow"
TOOL = OUT / "field_flow"
HEADER = ROOT / "cport/include/bn6f_structs.h"
SAME = {"T4BattleObject": "BattleObject", "BattleObjectsLinkedListSentinel": None}
CLASS = 0x1000        # class bases are this far apart


@functools.lru_cache(None)
def fields() -> list[dict]:
    """Every field of bn6f/include/structs with its struct, offset and size (tools/name_data.py parse_structs)."""
    return name_data.parse_structs(placeholders=True)


@functools.lru_cache(None)
def instances() -> list[tuple[int, int, str, str]]:
    """(address, size, struct, name) of every typed RAM global."""
    text = HEADER.read_text()
    size = {m[1]: int(m[2], 16) for m in re.finditer(r"_Static_assert\(sizeof\((\w+)\) == (0x[0-9A-F]+)", text)}
    # the header names a struct with more than one instance type after the type; objects carry their own size there
    at = []
    for m in re.finditer(r"^extern (\w+) (\w+);\s*/\* (0x0[23][0-9A-F]+) \*/", text, re.M):
        s = SAME.get(m[1], m[1])
        if s:
            at.append((int(m[3], 16), m[1], s, m[2]))
    at.sort()
    out = []
    for i, (a, t, s, n) in enumerate(at):
        z = size.get(t) or {"BattleObject": 0xC8, "T4BattleObject": 0xB8}[t]
        if i + 1 < len(at):
            z = min(z, at[i + 1][0] - a)
        out.append((a, z, s, n))
    return out


@functools.lru_cache(None)
def classes() -> dict[str, int]:
    return {s: i * CLASS for i, s in enumerate(sorted({s for _, _, s, _ in instances()}))}


def build() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    src = [ROOT / "tools/field_flow.c", ROOT / "tools/mgba_run.c"]
    if not TOOL.exists() or TOOL.stat().st_mtime < max(p.stat().st_mtime for p in src):
        subprocess.run(["gcc", "-O3", "-march=native", "-include", "mgba/flags.h", "-o", str(TOOL), str(src[0]), "-lmgba"], check=True)
    (OUT / "map.txt").write_text("".join(f"{a:x} {z:x} {classes()[s]:x}\n" for a, z, s, _ in instances()))


def run_one(name: str, end: int, start: int) -> str:
    env = dict(os.environ, ROOT=str(ROOT))
    sav, poke = df.TRACES / f"{name}.sav", df.TRACES / f"{name}.poke"
    if not sav.exists() and poke.exists() and (make := re.findall(r"^# needs-sav: (.+)$", poke.read_text(), re.M)):
        for c in make:
            subprocess.run(["bash", "-c", c], cwd=ROOT, env=env, check=True, capture_output=True)
    args = subprocess.run(["bash", "-c", f'. tools/common.sh; poke_args "$ORIG_ROM" "$TRACES/{name}.trace"'],
                          cwd=ROOT, env=env, capture_output=True, text=True, check=True).stdout.split()
    tmp = OUT / f"part-{name}"
    r = subprocess.run(["nice", str(TOOL), "--flow-out", str(tmp), "--flow-map", str(OUT / "map.txt"), "--flow-from", str(start), str(df.ROM),
                        "--frames", str(max(200000, 2 * end)), "--game-frame-addr", "0x020093D4", "--quiet", "--bios",
                        str(ROOT / "roms/gba_bios.bin"), "--input", str(df.TRACES / f"{name}.trace"), "--until-game-frame", str(end), *args],
                       capture_output=True, text=True)
    if r.returncode:
        return f"{name}: failed: {r.stderr[-300:]}"
    for ext in ("ticks.gz", "blocks", "use"):
        Path(f"{tmp}.{ext}").rename(OUT / f"{name}.{ext}")
    return f"{name}: {(OUT / f'{name}.ticks.gz').stat().st_size >> 10} KB {r.stderr.strip()[-80:]}"


def done() -> list[str]:
    return sorted(p.name[:-4] for p in OUT.glob("*.use") if not p.name.startswith("part-"))


class Use:
    """One instruction's reads or writes of one place of a struct, over all routes."""
    __slots__ = ("write", "struct", "off", "size", "pc", "n", "min", "max", "same", "up1", "down1", "up", "down", "seen", "more", "routes")


@functools.lru_cache(None)
def uses() -> dict[str, list[Use]]:
    """struct -> its uses"""
    name = {v // CLASS: k for k, v in classes().items()}
    at: dict[tuple, Use] = {}
    for r in done():
        for line in open(OUT / f"{r}.use"):
            p = line.split()
            k = (p[0], int(p[1], 16), int(p[2]), int(p[3], 16))
            u = at.get(k)
            if u is None:
                u = at[k] = Use()
                u.write, u.struct, u.off, u.size, u.pc = p[0] == "W", name[k[1] // CLASS], k[1] % CLASS, k[2], k[3]
                u.n = u.same = u.up1 = u.down1 = u.up = u.down = u.max = 0
                u.min, u.seen, u.more, u.routes = 1 << 32, set(), False, []
            u.n += int(p[4])
            u.min, u.max = min(u.min, int(p[5], 16)), max(u.max, int(p[6], 16))
            if u.write:
                for a, b in zip(("same", "up1", "down1", "up", "down"), p[7:12]):
                    setattr(u, a, getattr(u, a) + int(b))
            if len(p) > 12:
                u.more |= p[12].endswith("+")
                u.seen |= {int(x, 16) for x in p[12].rstrip("+").split(",")}
            u.routes.append(r)
    out = collections.defaultdict(list)
    for u in at.values():
        out[u.struct].append(u)
    return out


def places(f: dict) -> list[tuple[str, int]]:
    """Where a field lies in the recorded structs: its own struct, and the ones that hold its struct."""
    s, o = f["struct"], f["offset"]
    out = [(s, o)] if s in classes() else []
    out += [(h, b + o) for h, b in inside().get(s, []) if h in classes()]
    return out


HELD = {"ObjectSprite": [("BattleObject", 0x90), ("OverworldNPCObject", 0xA0), ("OWPlayerObject", 0x90), ("OverworldMapObject", 0x40), ("S2008450", 0x20)],
        "ObjectHeader": [(s, 0) for s in ("BattleObject", "OverworldNPCObject", "OWPlayerObject", "OverworldMapObject", "S2008450")],
        "AIState": [("AIData", 0x80)], "AIAttackVars": [("AIData", 0xA0)]}


def inside() -> dict[str, list[tuple[str, int]]]:
    """struct -> the (struct, offset) that hold one (the offsets of bn6f/include/structs; a T4 battle object's sprite is at 0x80)."""
    return HELD


def field_uses(f: dict) -> list[Use]:
    got = []
    for s, o in places(f):
        got += [u for u in uses().get(s, []) if u.off < o + max(f["size"], 1) and o < u.off + u.size]
    return got


def describe(u: Use) -> str:
    seen = ",".join(f"{x:x}" for x in sorted(u.seen)[:8]) + ("+" if u.more or len(u.seen) > 8 else "")
    who = "DMA" if u.pc == 1 else df.function_at(u.pc)
    t = f"{'W' if u.write else 'R'}{u.size * 8} {who} 0x{u.pc:08X} {u.n}x in {len(u.routes)} routes values {{{seen}}} {u.min:x}..{u.max:x}"
    if u.write:
        t += f" change: same {u.same} +1 {u.up1} -1 {u.down1} up {u.up} down {u.down}"
    return t


def show(names: list[str]) -> None:
    by = {f["sym"]: f for f in fields()}
    for n in names:
        f = by[n]
        us = field_uses(f)
        print(f"{n} offset 0x{f['offset']:x} size {f['size']}: {sum(u.write for u in us)} writers, {sum(not u.write for u in us)} readers")
        for u in sorted(us, key=lambda u: (not u.write, -u.n))[:40]:
            print("  +%x " % u.off + describe(u))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("run"); p.add_argument("-j", type=int, default=6); p.add_argument("--again", action="store_true"); p.add_argument("routes", nargs="*")
    p = sub.add_parser("show"); p.add_argument("fields", nargs="+")
    a = ap.parse_args()
    if a.cmd == "show":
        return show(a.fields)
    build()
    rs = df.routes()
    todo = [n for n in a.routes or rs if a.again or not (OUT / f"{n}.use").exists()]
    todo.sort(key=lambda n: -(rs[n][0] - rs[n][1] * 0.8))
    with ThreadPoolExecutor(a.j) as ex:
        for line in ex.map(lambda n: run_one(n, *rs[n]), todo):
            print(line, flush=True)


if __name__ == "__main__":
    main()
