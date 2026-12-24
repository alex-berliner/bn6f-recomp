#!/usr/bin/env python3
"""The Size and End markers of the RAM structs: is a struct as long as bn6f says?

  tools/field_sizes.py [--routes R...] [--write]      judge every Size and End, write the proven ones into symbols/db
  tools/field_sizes.py check STRUCT [--routes R...]   what the runs show for one struct (an entry's repro command)

A clear or a copy of the original game takes a start and a length. When one starts at an instance and stops exactly at its
Size, the game itself uses that length; when it runs over a whole array, its length is the number of instances times Size.
tools/field_flow.c records every such stretch (ROUTE.blocks). Another length of the struct would show another number.
  confirmed   a stretch covers exactly one instance (start and end)
  probable    a stretch covers exactly the whole array of 4 or more instances bn6f lists
"""
from __future__ import annotations

import argparse
import collections
import datetime
import sys
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import data_flow as df      # noqa: E402
import field_claims as fc   # noqa: E402
import field_flow as ff     # noqa: E402

DB = ROOT / "symbols/db"
TODAY = datetime.date.today().isoformat()


def size_of(struct: str) -> int:
    return next((f["offset"] for f in ff.fields() if f["struct"] == struct and f["field"] == "Size"),
                next((f["offset"] for f in ff.fields() if f["struct"] == struct and f["field"] == "End"), 0))


def blocks(routes: list[str]) -> dict[int, dict[int, tuple[int, set[str]]]]:
    """start -> length -> (times, routes)"""
    out: dict = collections.defaultdict(dict)
    for r in routes:
        p = ff.OUT / f"{r}.blocks"
        for line in open(p) if p.exists() else []:
            _, s, n, c = line.split()
            s, n = int(s, 16), int(n, 16)
            k, rs = out[s].get(n, (0, set()))
            out[s][n] = (k + int(c), rs | {r})
    return out


def judge(struct: str, bl) -> tuple[str, str, list[str]]:
    size, at = size_of(struct), sorted(x[0] for x in fc.spots(struct))
    if not size or not at:
        return "", "no instance", []
    one = [(a, *bl[a][size]) for a in at if size in bl.get(a, {})]
    if one:
        rs = set().union(*(x[2] for x in one))
        return "confirmed", (f"the game writes stretches that start at an instance and stop exactly 0x{size:X} bytes later: {sum(x[1] for x in one)} times at "
                             f"{len(one)} of {len(at)} instances (first 0x{one[0][0]:08X}), in {len(rs)} routes"), sorted(rs)
    n = len(at)
    if n >= 4 and at[-1] - at[0] == (n - 1) * size and n * size in bl.get(at[0], {}):
        c, rs = bl[at[0]][n * size]
        return "probable", f"the game writes one stretch over all {n} instances: 0x{n * size:X} bytes from 0x{at[0]:08X} = {n} times 0x{size:X}, {c} times in {len(rs)} routes", sorted(rs)
    return "", f"stretches from an instance: {sorted({hex(z) for a in at for z in bl.get(a, {})})[:8]}, Size 0x{size:X}", []


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", nargs="?", default="all"); ap.add_argument("struct", nargs="?"); ap.add_argument("--routes", nargs="*"); ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    length = df.routes()
    have = [r for r in (a.routes or length) if (ff.OUT / f"{r}.blocks").exists()]
    for r in [r for r in a.routes or [] if r not in have]:
        ff.build(); print(ff.run_one(r, *length[r])); have.append(r)
    bl = blocks(have)
    if a.cmd == "check":
        print(a.struct, *judge(a.struct, bl)[:2])
        return
    done = collections.Counter()
    for f in ff.fields():
        if f["field"] not in ("Size", "End") or f["offset"] != size_of(f["struct"]):
            continue
        s, why, rs = judge(f["struct"], bl)
        path = DB / f"{f['sym']}.yaml"
        e = yaml.safe_load(path.read_text()) if path.exists() else {"name": f["sym"], "address": f"0x{f['offset']:x}", "kind": "struct-field", "status": "hypothesis", "summary": ""}
        rank = ["hypothesis", "probable", "confirmed"]
        up = s and rank.index(s) > rank.index(e["status"])
        done[s or "not shown", e["status"]] += 1
        print(f["sym"], e["status"], "->", s or "-", why)
        if not up or not a.write:
            continue
        rs = sorted(rs, key=lambda r: length[r][0])[:2]
        e["evidence"] = (e.get("evidence") or []) + [{"method": "runtime", "date": TODAY, "detail": f"Clears and copies of the original game (tools/field_flow.c): {why}. "
                         "A struct of another length would show another number.", "reproduce": f"python3 tools/field_sizes.py check {f['struct']} --routes {' '.join(rs)}",
                         "result": " ".join(judge(f["struct"], blocks(rs))[:2])}]
        e["changes"] = (e.get("changes") or []) + [{"date": TODAY, "what": f"status {e['status']} -> {s}: the length the game clears or copies", "where": "recomp", "tool": "tools/field_sizes.py"}]
        e["status"] = s
        e["summary"] = f"{'Length' if f['field'] == 'Size' else 'End'} of struct {f['struct']}: 0x{f['offset']:X} bytes."
        e.pop("open_questions", None)
        path.write_text(yaml.safe_dump(e, sort_keys=False, width=100, allow_unicode=True))
    print(dict(done))


if __name__ == "__main__":
    main()
