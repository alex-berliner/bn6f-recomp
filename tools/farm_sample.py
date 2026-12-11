#!/usr/bin/env python3
"""farm.test over a sample of the installed typed parts, as they are now (no rewrite).

  tools/farm_sample.py [-n 500] [--seed 1] [-j 8] [--out FILE]   test N parts picked by seed; write name<TAB>pass|fail
  tools/farm_sample.py --compare A.tsv B.tsv                      parts whose result differs between two runs

Used to prove that a change of the host build (the -m32 switch, 2026-12-11) changes no verdict: run it before
and after on the same sample and compare. The difftest is CLAUDE_CONVERT_DIFFTEST (default build-wf-host)."""
import argparse
import random
import sys
from multiprocessing import Pool
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools", "tools/abi", "tools/verify", "tools/convert"):
    sys.path.insert(0, str(ROOT / sub))


def one(item):
    import struct_pass
    name, text = item
    body = text.split("\n", 1)[1] if text.startswith("/* ──") else text
    try:
        ok, _ = struct_pass.check_part(name, body)
    except Exception as e:
        return name, f"error {type(e).__name__}"
    return name, "pass" if ok else "fail"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-n", type=int, default=500)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("-j", type=int, default=8)
    ap.add_argument("--out")
    ap.add_argument("--compare", nargs=2)
    a = ap.parse_args()
    if a.compare:
        r = [dict(l.rstrip("\n").split("\t") for l in open(f)) for f in a.compare]
        diff = {k: (r[0].get(k), r[1].get(k)) for k in sorted(set(r[0]) | set(r[1])) if r[0].get(k) != r[1].get(k)}
        print(f"{len(r[0])} vs {len(r[1])} parts, {len(diff)} differ")
        for k, v in diff.items():
            print(k, *v)
        return
    import struct_pass
    parts = sorted({p.owner: p.text for _, p in struct_pass.game_parts() if "Next " in p.text}.items())
    random.Random(a.seed).shuffle(parts)
    todo = parts[:a.n]
    with Pool(a.j) as pool:
        res = pool.map(one, todo, chunksize=1)
    out = "".join(f"{n}\t{v}\n" for n, v in sorted(res))
    if a.out:
        Path(a.out).write_text(out)
    n_pass = sum(v == "pass" for _, v in res)
    print(f"{len(res)} parts: {n_pass} pass, {len(res) - n_pass} fail")


if __name__ == "__main__":
    main()
