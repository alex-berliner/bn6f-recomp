#!/usr/bin/env python3
"""Find the changed parts of cport/src/game that make routes fail, several trees at a time.

  python3 tools/part_bisect.py --routes menus3,beastsp_r2a [-w 4] [--good HEAD] [--ref ~/recomp]

The working tree holds the failing C, --good the C that passes. The changed parts stand in one order, a part after the
parts whose typed functions it calls directly, so a tree with the first K of them changed links. Each round builds
WORKERS such trees at once (a copy of cport per worker in ~/bisect/N, no change to the working tree) and runs on each
the routes still open; a route's interval shrinks by all of them. A culprit found is left out (with the parts that need
it) and the search goes on until every route passes. Batch 420: tools/claude_batch.py bisect() needs one build,
one install and one uninstall per halving, one route set at a time.
Output: one line per round, then `culprit ROUTE NAME`.
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import cformat       # noqa: E402
import claude_batch  # noqa: E402
import layout        # noqa: E402

HOME = Path.home()
WORK = HOME / "bisect"
Files = dict[str, str]


def say(*a: object) -> None:
    print(time.strftime("%T"), *a, flush=True)


def good_files(ref: str) -> Files:
    names = subprocess.run(["git", "ls-tree", "-r", "--name-only", f"{ref}:cport/src/game"], cwd=ROOT, text=True,
                           capture_output=True, check=True).stdout.split()
    return {n: cformat.reading(subprocess.run(["git", "show", f"{ref}:cport/src/game/{n}"], cwd=ROOT, text=True, capture_output=True,
                                              check=True).stdout) + "\n" for n in names if n.endswith(".c")}


def parts(files: Files) -> dict[str, tuple[str, str]]:
    return {p.owner: (f, p.text) for f, t in files.items() if layout.PART.search(t) for p in layout.parts_of(f, t)[1]}


WORD = re.compile(r"\b[A-Za-z_]\w+\b")
DEFINED = re.compile(r"(?m)^(static )?(?!typedef|extern|return|else)([A-Za-z_][\w \*]*?\b(\w+)\([^;{}]*\) *\{)")


def shared_as_in(good: str, bad: str) -> str:
    """GOOD with `static` taken off the functions that BAD shares with other parts: a changed dispatcher calls them by name."""
    shared = {m[3] for m in DEFINED.finditer(bad) if not m[1]}
    good = DEFINED.sub(lambda m: m[2] if m[1] and m[3] in shared else m[0], good)
    return re.sub(r"(?m)^static ([^;{}()=]*\b(\w+)\([^;{}]*\);)", lambda m: m[1] if m[2] in shared else m[0], good)


class Trees:
    def __init__(self, good: Files, bad: Files) -> None:
        self.bad, self.fixed = bad, set[str]()
        self.g, self.b = parts(good), parts(bad)
        self.g = {n: (f, shared_as_in(t, self.b[n][1]) if n in self.b else t) for n, (f, t) in self.g.items()}
        changed = {n for n, (_, t) in self.b.items() if n not in self.g or self.g[n][1].strip() != t.strip()}
        whole = [f for f in bad if not layout.PART.search(bad[f]) and good.get(f) != bad[f]]
        if whole:
            say("files without parts differ and stay as they are:", *whole)
        home = {m[3]: n for n in changed for m in DEFINED.finditer(self.b[n][1]) if not m[1]}       # shared function -> its changed part
        self.needs = {n: ({home[w] for w in WORD.findall(self.b[n][1]) if w in home} |
                          set(claude_batch.DIRECT_CALL.findall(self.b[n][1])) & changed) - {n} for n in changed}
        self.order: list[str] = []
        seen: set[str] = set()

        def visit(n: str) -> None:
            stack = [(n, iter(sorted(self.needs[n])))]
            seen.add(n)
            while stack:
                top, it = stack[-1]
                nxt = next((c for c in it if c not in seen), None)
                if nxt is None:
                    self.order.append(top)
                    stack.pop()
                else:
                    seen.add(nxt)
                    stack.append((nxt, iter(sorted(self.needs[nxt]))))
        for n in sorted(changed):
            if n not in seen:
                visit(n)

    def dependents(self, names: set[str]) -> set[str]:
        out = set(names)
        while more := {n for n, d in self.needs.items() if d & out} - out:
            out |= more
        return out

    def settle(self, d: Path) -> None:
        """Keep in every tree the changed parts whose old text no longer compiles with the shared header (a result
        type moved to typed_calls.h), and what they need. They are not searched; `first 0` tests them together."""
        for _ in range(8):
            for n, text in self.tree(set()).items():
                (d / "cport/src/game" / n).write_text(text)
            errors = claude_batch.compile_errors(d / "cport")
            more = {n for n in errors if n in self.needs} - self.fixed
            if not more:
                if errors:
                    raise SystemExit(f"the good parts do not compile with the working tree's headers: {errors}")
                break
            while more:
                self.fixed |= more
                more = {c for n in more for c in self.needs[n]} - self.fixed
        self.order = [n for n in self.order if n not in self.fixed]

    def tree(self, use: set[str]) -> Files:
        """The bad files with every changed part outside USE as it was (a part that is new is dropped)."""
        out = {}
        for f, text in self.bad.items():
            if not layout.PART.search(text):
                out[f] = text
                continue
            head, ps = layout.parts_of(f, text)
            texts = [p.text if p.owner not in self.needs or p.owner in use | self.fixed else self.g[p.owner][1] if p.owner in self.g
                     else "" for p in ps]
            out[f] = head + "\n\n".join(t for t in texts if t) + "\n"
        return out


def prepare(k: int, ref: Path, bad: Path = ROOT) -> Path:
    d = WORK / str(k)
    d.mkdir(parents=True, exist_ok=True)
    # by content, and a changed file gets the time of the copy: with the time of the working tree, make kept the objects of
    # the tree this worker had before (batch of 2026-12-26: a tree passed, and failed when it was built again)
    subprocess.run(["rsync", "-a", "--no-times", "--checksum", "--delete", "--exclude", "build", f"{bad}/cport/", f"{d}/cport/"], check=True)
    for n in ("bn6f", "tools", "symbols", "toolchain", "build"):
        if (d / n).is_symlink() and (d / n).readlink() != ref / n:      # a run with another --ref left it
            (d / n).unlink()
        if not (d / n).exists():
            (d / n).symlink_to(ref / n)
    return d


def run_tree(k: int, files: Files, routes: list[str], tag: str, ref: Path, jobs: int) -> dict[str, bool] | None:
    """Build FILES in worker K's copy and run ROUTES; None when the tree does not build."""
    d = WORK / str(k)
    game = d / "cport/src/game"
    for f in game.rglob("*.c"):
        if f.relative_to(game).as_posix() not in files:
            f.unlink()
    for n, t in files.items():
        if not (game / n).exists() or (game / n).read_text() != t:
            (game / n).parent.mkdir(parents=True, exist_ok=True)
            (game / n).write_text(t)
    env = dict(os.environ, PATH=f"{HOME}/arm13/usr/bin:{os.environ['PATH']}", ROOT=str(ref), WF_REPO=str(ref))
    log = WORK / f"{tag}.log"
    if errors := claude_batch.compile_errors(d / "cport"):
        log.write_text(json.dumps(errors, indent=1))
        return None
    shutil.rmtree(d / "cport/src/lifted", ignore_errors=True)
    with log.open("w") as out:
        for cmd in (["python3", str(ref / "tools/lifter/lift.py"), "--bn6f", "bn6f", "--out", "cport/src/lifted", "--inc",
                     "cport/include", "--overrides", "cport/src/game"], ["make", "-C", "cport", f"-j{jobs}"]):
            if subprocess.run(cmd, cwd=d, env=env, stdout=out, stderr=out, timeout=1800).returncode:
                return None
        rom = WORK / f"{tag}.gba"
        shutil.copy(d / "cport/build/bn6f_lifted.gba", rom)
        shutil.copy(d / "cport/build/bn6f_lifted.elf", rom.with_suffix(".elf"))
        dest = ref / "check" / tag
        subprocess.run([str(ref / "tools/verify/suite.sh"), "-j", str(jobs), "--tag", tag, "--routes", ",".join(routes),
                        str(rom)], cwd=ref, env=env, stdout=out, stderr=out, timeout=7200)
    rows = dict(l.split("\t")[:2] for l in (dest / "summary.tsv").read_text().splitlines() if "\t" in l)
    if not (dest / "DONE").exists() or any(r not in rows for r in routes):
        raise SystemExit(f"{tag}: the suite did not finish; see {log}")
    res = {r: rows[r] == "0" for r in routes}
    shutil.rmtree(dest, ignore_errors=True)
    for f in (rom, rom.with_suffix(".elf")):
        f.unlink(missing_ok=True)
    return res


def points(spans: dict[str, tuple[int, int]], workers: int) -> list[int]:
    """Up to WORKERS cut points, shared by the distinct open intervals, spread evenly in each."""
    open_ = sorted({s for s in spans.values() if s[1] - s[0] > 1}, key=lambda s: s[0] - s[1])
    out: set[int] = set()
    for i, (lo, hi) in enumerate(open_[:workers]):
        n = min(hi - lo - 1, workers // min(len(open_), workers) + (i < workers % min(len(open_), workers)))
        out |= {lo + (hi - lo) * (j + 1) // (n + 1) for j in range(n)}
    return sorted(out)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--routes", required=True)
    ap.add_argument("-w", "--workers", type=int, default=4)
    ap.add_argument("--good", default="HEAD")
    ap.add_argument("--bad", type=Path, default=ROOT, help="the tree with the failing C")
    ap.add_argument("--ref", type=Path, default=HOME / "recomp", help="the tree with the routes, bn6f and the caches")
    ap.add_argument("--out", default="", help="names left out from the start, comma separated")
    ap.add_argument("--max", type=int, default=12, help="stop after this many culprits")
    a = ap.parse_args()
    routes = a.routes.split(",")
    t = Trees(good_files(a.good), layout.read_game(game_dir=str(a.bad / "cport/src/game")))
    culprits: list[str] = [n for n in a.out.split(",") if n]
    say(len(t.order), "changed parts")
    with cf.ThreadPoolExecutor(a.workers) as ex:
        list(ex.map(lambda k: prepare(k, a.ref, a.bad), range(a.workers)))
        t.settle(WORK / "0")
        say(len(t.fixed), "of them stay in every tree (their types are in the shared header):", *sorted(t.fixed))
        jobs, run = max(3, 14 // a.workers), 0
        while len(culprits) <= a.max:
            gone = t.dependents(set(culprits)) if culprits else set()
            pool = [n for n in t.order if n not in gone]
            tag = f"pb-{os.getpid()}-{run}"
            run += 1
            spans = {r: (-1, len(pool)) for r in routes}
            if culprits:     # does the tree without them pass?
                got = run_tree(0, t.tree(set(pool)), routes, tag, a.ref, 14)
                if got is None:
                    raise SystemExit(f"the tree without {culprits} does not build: {WORK}/{tag}.log")
                say("without", *sorted(gone), got)
                routes = [r for r in routes if not got[r]]
                if not routes:
                    break
                spans = {r: (-1, len(pool)) for r in routes}
            while cuts := points(spans, a.workers):
                todo = []
                for k in cuts:
                    rs = [r for r in routes if spans[r][0] < k < spans[r][1]]
                    todo.append((k, rs, f"pb-{os.getpid()}-{run}"))
                    run += 1
                res = list(ex.map(lambda x: run_tree(x[0], t.tree(set(pool[:x[1][0]])), x[1][1], x[1][2], a.ref, jobs),
                                  enumerate(todo)))
                if all(r is None for r in res):
                    raise SystemExit(f"no tree of this round builds: {[(k, tag) for k, _, tag in todo]}")
                for (k, _, tag), got in zip(todo, res):
                    say(f"first {k}:", "does not build " + tag if got is None else got)
                    for r, ok in (got or {}).items():
                        lo, hi = spans[r]
                        spans[r] = (max(lo, k), hi) if ok else (lo, min(hi, k))
                say("open:", {r: s for r, s in spans.items()})
            for r, (lo, hi) in spans.items():
                if hi < 1:
                    raise SystemExit(f"{r} fails with none of the searched parts: the cause is one of {sorted(t.fixed)}")
                n = pool[hi - 1]
                print("culprit", r, n, flush=True)
                if n not in culprits:
                    culprits.append(n)
    print("LEAVE OUT", " ".join(culprits), flush=True)


if __name__ == "__main__":
    main()
