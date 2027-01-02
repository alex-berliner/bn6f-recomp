#!/usr/bin/env python3
"""The parameter types of tools/param_types.py over the whole game tree, with tests (no model).

  tools/param_pass.py apply            write the record types and rewrite every part (struct_pass --params, then struct_sig),
                                       up to 3 rounds; the parts before the run are kept in STATE/pre.pkl
  tools/param_pass.py test [-j N]      farm.py's test of every changed part as it is in the tree; a part that failed before the
                                       change too is reported apart. Results are kept per text, so a rerun tests only new texts
  tools/param_pass.py check NAME...    farm.py's test of these parts
  tools/param_pass.py objects          compile before and after and list the parts whose GBA object code differs

STATE is build/param-pass. tools/param_pass_skip.tsv lists the parts that keep their body, each with the reason; they still
follow the signatures of their callees. A part marked `hold` there also keeps out of every signature change.
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import os
import pickle
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / d) for d in ("tools", "tools/abi", "tools/verify", "tools/convert")]
import cformat  # noqa: E402
import layout  # noqa: E402
import param_types as pt  # noqa: E402
import struct_pass as sp  # noqa: E402

GAME = sp.GAME
STATE = ROOT / "build" / "param-pass"
SKIP = ROOT / "tools" / "param_pass_skip.tsv"


def skips() -> tuple[set[str], set[str]]:
    """(parts that keep their body, parts that also keep their signatures)."""
    rows = [l.split("\t") for l in SKIP.read_text().splitlines() if l and l[0] != "#"] if SKIP.exists() else []
    return {r[0] for r in rows}, {r[0] for r in rows if r[1] == "hold"}


def write(swap: dict[str, str], own: dict[str, str]) -> None:
    files = layout.read_game(game_dir=str(GAME))
    for file in {own[o] for o in swap}:
        head, parts = layout.parts_of(file, files[file])
        cformat.write(GAME / file, head + "\n\n".join(swap.get(p.owner, p.text) for p in parts) + "\n")


def texts() -> dict[str, str]:
    return {p.owner: p.text for _, p in sp.game_parts(GAME)}


def apply() -> None:
    import struct_sig as ss
    STATE.mkdir(parents=True, exist_ok=True)
    skip, hold = skips()
    pre = texts()
    own = {p.owner: f for f, p in sp.game_parts(GAME)}
    (STATE / "pre.pkl").write_bytes(pickle.dumps(pre))
    sp.PARAMS.update(pt.table(GAME))
    print("parameters typed", len(sp.PARAMS), flush=True)
    for rnd in range(3):
        pl = [p for p in sp.plans(GAME) if p.changes and p.part not in skip]
        write({p.part: p.new.rstrip() for p in pl}, own)
        tree, gs = ss.groups(GAME)
        kept = {o for g in gs if set(g["parts"]) & hold for o in g["parts"]}
        names = sorted({o for g in gs for o in g["parts"]} - kept)
        write({o: tree.text[o].rstrip() for o in names}, own)
        print("round", rnd, "bodies", len(pl), "signature changes", len(tree.ops), "parts", len(names), time.strftime("%H:%M:%S"), flush=True)
        if len(pl) <= 1 and not names:
            break
    post = texts()
    changed = sorted(n for n in post if post[n] != pre.get(n))
    (STATE / "changed.txt").write_text("\n".join(changed))
    print("changed", len(changed))


def body(text: str) -> str:
    return text.split("\n", 1)[1] if text.startswith("/* ──") else text


def one(job: tuple[str, str, str | None]) -> tuple[str, bool, bool | None, str]:
    name, now, old = job
    try:
        ok, report = sp.check_part(name, body(now))
    except Exception as e:  # noqa: BLE001  (a part that crashes the test is a failure of that part)
        ok, report = False, f"exception {e!r}"
    was = None
    if not ok and old:
        try:
            was, why = sp.check_part(name, body(old))
            was = None if not was and "compile error" in why else was       # the old text needs the old headers: no evidence
        except Exception:  # noqa: BLE001
            was = False
    return name, ok, was, report


def passed_before(names: list[str], pre: dict[str, str], tree: Path) -> dict[str, bool]:
    """Whether the parts NAMES passed as they were (PRE), tested in TREE: the worktree with that C, its headers and its program."""
    store = STATE / "was.pkl"
    was = pickle.loads(store.read_bytes()) if store.exists() else {}
    first = tree / "build" / "param-pass" / "tested.pkl"
    if first.exists():
        was = {n: (v[0], v[1]) for n, v in pickle.loads(first.read_bytes()).items()} | was
    todo = [n for n in names if n in pre and was.get(n, (None,))[0] != pre[n]]
    if todo:
        r = subprocess.run([sys.executable, "tools/param_pass.py", "check", *todo], cwd=tree, capture_output=True, text=True)
        out = {l.split()[0]: l.split()[1] == "ok" for l in r.stdout.splitlines() if len(l.split()) == 2}
        if set(out) != set(todo):
            raise SystemExit(f"{tree}: {len(out)} of {len(todo)} parts checked\n{r.stderr[-1500:]}")
        was |= {n: (pre[n], out[n]) for n in todo}
        store.write_bytes(pickle.dumps(was))
    return {n: was[n][1] for n in names if n in pre}


def test(jobs: int, before: Path | None = None) -> int:
    import claude_convert as cc
    cc.index_sources()
    cc.farm._units()
    pre, now = pickle.loads((STATE / "pre.pkl").read_bytes()), texts()
    store = STATE / "tested.pkl"
    done = pickle.loads(store.read_bytes()) if store.exists() else {}
    changed = (STATE / "changed.txt").read_text().split()
    todo = [n for n in changed if done.get(n, (None,))[0] != now[n]]
    compare = {} if before else pre
    print("to test", len(todo), "of", len(changed), flush=True)
    t0 = time.time()
    with cf.ProcessPoolExecutor(jobs) as ex:
        for i, (n, ok, was, report) in enumerate(ex.map(one, [(n, now[n], compare.get(n)) for n in todo], chunksize=2)):
            done[n] = (now[n], ok, was, report)
            if i % 200 == 199:
                print(i + 1, round(time.time() - t0), "s", flush=True)
                store.write_bytes(pickle.dumps(done))
    store.write_bytes(pickle.dumps(done))
    if before:
        for n, ok in passed_before([n for n in changed if not done[n][1]], pre, before).items():
            done[n] = (*done[n][:2], ok, done[n][3])
    # a part that no longer compiles is new even when it failed before: the tree compiled (sub_80E146C)
    bad = [n for n in changed if not done[n][1] and (done[n][2] is not False or "compile error" in done[n][3])]
    old = [n for n in changed if not done[n][1] and n not in bad]
    for n in bad:
        print("NEW", n, re.sub(r"\s+", " ", done[n][3])[:300])
    (STATE / "bad.txt").write_text("\n".join(bad))
    print(f"changed {len(changed)}: {len(changed) - len(bad) - len(old)} pass, {len(bad)} fail only now, {len(old)} failed before too; {time.time() - t0:.0f} s")
    return len(bad)


CFLAGS = ("-mcpu=arm7tdmi -mthumb -mthumb-interwork -ffreestanding -fno-strict-aliasing -fomit-frame-pointer -DTARGET_GBA -w "
          "-Os -ffunction-sections -fkeep-static-functions -fno-section-anchors").split()


def code_of(job: tuple[str, str, str]) -> dict[str, str]:
    """Function -> disassembly with relocations, without addresses, of one game file (FILE, its text, the include directory)."""
    file, text, inc = job
    with tempfile.TemporaryDirectory(prefix="param-pass-") as d:
        (Path(d) / file).write_text(text)
        cc = subprocess.run(["arm-none-eabi-gcc", *CFLAGS, f"-I{inc}", "-c", f"{d}/{file}", "-o", f"{d}/x.o"], capture_output=True, text=True)
        if cc.returncode:
            raise SystemExit(f"{file} does not compile: {cc.stderr[-800:]}")
        dump = subprocess.run(["arm-none-eabi-objdump", "-d", "-r", "-j", ".text*", f"{d}/x.o"], capture_output=True, text=True).stdout
        if "Disassembly" not in dump:
            dump = subprocess.run(["arm-none-eabi-objdump", "-d", "-r", f"{d}/x.o"], capture_output=True, text=True).stdout
    return {m[1]: m[2] for m in re.finditer(r"^[0-9a-f]+ <(\w[\w.]*)>:\n(.*?)(?=^\s*$|\Z)", dump, re.M | re.S)}


def objects(jobs: int, ref: str) -> None:
    """Compile every game file of REF and of the tree; the functions whose code differs, by part."""
    with tempfile.TemporaryDirectory(prefix="param-pass-ref-") as d:
        subprocess.run(f"git -C {ROOT} archive {ref} cport/src/game cport/include | tar x -C {d}", shell=True, check=True)
        for h in (ROOT / "cport/include").glob("*.h"):          # the generated headers are not tracked
            if not (Path(d) / "cport/include" / h.name).exists():
                (Path(d) / "cport/include" / h.name).write_text(h.read_text())
        files = sorted(cformat.game_name(f) for f in GAME.rglob("*.c"))
        work = [(f, (Path(d) / "cport/src/game" / f).read_text(), f"{d}/cport/include") for f in files]
        work += [(f, (GAME / f).read_text(), str(ROOT / "cport/include")) for f in files]
        with cf.ThreadPoolExecutor(jobs) as ex:
            out = list(ex.map(code_of, work))
    old: dict[str, dict[str, str]] = dict(zip(files, out[:len(files)]))
    new = dict(zip(files, out[len(files):]))
    owner = {}
    for f, p in sp.game_parts(GAME):
        for m in re.finditer(r"^[A-Za-z_][^;{}()=\n]*?\b(\w+)\s*\([^;{}]*\)\s*\{", p.text, re.M):
            owner[f, m[1]] = p.owner
    differ = {(f, n) for f in files for n in old[f].keys() | new[f].keys() if old[f].get(n) != new[f].get(n)}
    parts = sorted({owner.get(k, k[1]) for k in differ})
    (STATE / "object_differs.txt").write_text("\n".join(parts))
    changed = set((STATE / "changed.txt").read_text().split())
    print(f"functions {sum(map(len, new.values()))}, code differs in {len(differ)} of {len(parts)} parts; "
          f"changed parts with identical code: {len(changed - set(parts))} of {len(changed)}; differs outside the changed parts: {sorted(set(parts) - changed)[:12]}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=("apply", "test", "objects", "check"))
    ap.add_argument("names", nargs="*", help="check: the parts to test as they are in the tree")
    ap.add_argument("-j", type=int, default=max(1, (os.cpu_count() or 8) // 2))
    ap.add_argument("--ref", default="HEAD", help="objects: the commit to compare with")
    a = ap.parse_args()
    if a.cmd == "apply":
        apply()
    elif a.cmd == "check":
        import claude_convert as cc
        cc.index_sources()
        cc.farm._units()
        now = texts()
        with cf.ProcessPoolExecutor(a.j) as ex:
            for n, ok, _, _ in ex.map(one, [(n, now[n], None) for n in a.names]):
                print(n, "ok" if ok else "FAILED")
    elif a.cmd == "test":
        sys.exit(1 if test(a.j) else 0)
    else:
        objects(a.j, a.ref)


if __name__ == "__main__":
    main()
