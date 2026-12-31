#!/usr/bin/env python3
"""Test the installed functions again in the finished program, all parts of cport/src/game together.

  python3 tools/retest.py NAME... [--callers] [-j 14]    these functions (--callers: and what calls them directly)
  python3 tools/retest.py --all                          every readable function (13,362 in about 4 minutes)
  python3 tools/retest.py --all --write-known            store what fails now in tools/retest_known.tsv

farm.py's test runs a candidate alone, against the neighbours of the test program built last. The steps with no test of
their own (tools/unwrap.py turns register calls into direct calls after the install) and parts of one batch that call each
other are seen by nothing but the routes. Batch 420 passed 123 of 123 routes and still left 13 functions that differ from
the original, 4 of them on calls recorded from the game.

The tool copies cport/src, include and host to build-retest/, lifts around the C there, builds the difftest with every
installed function in it, and runs each function against its lifted original on its recorded (or synthetic) calls and on
the filled-in ones (tools/synth_calls.py fill), with farm.py's rules: the contract's registers and flags, what a called
handler is handed, the toolkit in r10. A failure counts when it fails twice. tools/retest_known.tsv lists the known ones
(function, kind of call, how many calls fail, why): a function fails anew when it is not in the list, or fails more often.
A function of which no call was compared (it has none, or the original takes none of them) fails too, as kind `nothing`: an `ok` that
stands on no call is no result.
Exit 1 when something fails anew. tools/claude_batch.py settle() runs it after the gate and takes out what fails anew.
"""
from __future__ import annotations

import argparse
import collections
import concurrent.futures as cf
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from typing import Iterable

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools" / "convert")]
import farm         # noqa: E402
import funcindex    # noqa: E402
import gamepaths    # noqa: E402
import layout       # noqa: E402

GAME = ROOT / "cport" / "src" / "game"
WORK = ROOT / "build-retest"
PROGRAM = WORK / "cport" / "build-host" / "difftest"
KNOWN = ROOT / "tools" / "retest_known.tsv"
CALLS = {"captured": ROOT / "build-snapshots", "filled": ROOT / "build-snapshots-fill" / "calls"}
NOTHING = "nothing"      # the kind of a function of which no call was compared
CRASH = 10 ** 6          # the count of a run that crashed, hung or compared nothing it could count
TIMEOUT = 120
Counts = dict[tuple[str, str], int]     # (function, kind of call) -> failing calls


class BuildError(RuntimeError):
    pass


# ── which functions ───────────────────────────────────────────────────────────────────────────────────────

_ENTRY = re.compile(r"^Next (\w+)\(void\)\s*\{", re.M)
_GLOBAL = re.compile(r"^(?!static\b|typedef\b|#|/)[A-Za-z_][\w ]*?[ *](\w+)\([^;{}]*\)\s*\{", re.M)
_CODE_ONLY = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def units(files: dict[str, str]) -> list[tuple[str, str]]:
    """(label, text) of every part, and of every file that has no parts."""
    out = []
    for file, text in sorted(files.items()):
        if layout.PART.search(text):
            out += [(p.owner, p.text) for p in layout.parts_of(file, text)[1]]
        else:
            out.append((file, text))
    return out


def with_callers(names: Iterable[str], files: dict[str, str]) -> set[str]:
    """NAMES (those that are readable functions) and every function whose part calls one of them: by GUEST_CALL(NAME)
    or by a typed function (not static) that NAME's part defines."""
    wanted = set(names)
    parts = [(owner, _CODE_ONLY.sub(" ", text)) for owner, text in units(files)]
    entries = [set(_ENTRY.findall(text)) for _, text in parts]
    called = {n for (owner, text), own in zip(parts, entries) if owner in wanted or own & wanted
              for n in own | set(_GLOBAL.findall(text))}
    out: set[str] = set()
    for (owner, text), own in zip(parts, entries):
        if owner in wanted:
            out |= own
        elif called & set(re.findall(r"\w+", text)):
            out |= own
    return out


def callees(names: Iterable[str], among: set[str], files: dict[str, str]) -> dict[str, set[str]]:
    """NAME -> the functions AMONG that its part calls directly, for every one of NAMES."""
    names, words, owner_of, gives = set(names), {}, {}, collections.defaultdict(set)
    for owner, text in units(files):
        code = _CODE_ONLY.sub(" ", text)
        own = {owner, *_ENTRY.findall(code)}
        for n in own & names:
            owner_of[n], words[owner] = owner, set(re.findall(r"\w+", code))
        for f in own & among:
            for w in own | set(_GLOBAL.findall(code)):
                gives[w].add(f)
    return {n: {f for w in words.get(owner_of.get(n, ""), ()) for f in gives.get(w, ())} - {n, owner_of.get(n)} for n in names}


def blame(failing: set[str], batch: set[str], files: dict[str, str]) -> dict[str, str]:
    """{batch function to take out: why} for the functions that fail anew. A function that calls another failing one waits:
    that one goes first, and the next round shows whether it was the cause. Of the rest, a function of the batch goes itself;
    one outside the batch blames a batch function it calls: the only one, else the one that explains most of the failures."""
    home = {e: owner for owner, text in units(files) if owner in batch for e in _ENTRY.findall(_CODE_ONLY.sub(" ", text))}
    failing = {home.get(n, n) for n in failing}             # an entry in the middle of a function of the batch is that function
    below = callees(failing, batch | failing, files)
    roots = {n for n in failing if not below[n] & failing} or failing
    out = {n: "differs in the finished program" for n in sorted(roots & batch)}
    left = {n: below[n] & batch for n in sorted(roots - batch) if below[n] & batch and not below[n] & out.keys()}
    while left:
        count = collections.Counter(c for cs in left.values() for c in cs)
        alone = {c for cs in left.values() if len(cs) == 1 for c in cs}
        pick = min(alone or count, key=lambda c: (-count[c], c))
        why = next(n for n, cs in left.items() if pick in cs)
        out[pick] = f"{why}, which calls it, differs in the finished program" + (f" ({count[pick]} callers do)" if count[pick] > 1 else "")
        left = {n: cs for n, cs in left.items() if pick not in cs}
    return out or {n: "differs in the finished program" for n in sorted(failing & batch)}


# ── the program ───────────────────────────────────────────────────────────────────────────────────────────

def build(jobs: int = 14) -> None:
    """The difftest of the C in the checkout, in build-retest/ (nothing in cport/ changes)."""
    dest = WORK / "cport"
    dest.mkdir(parents=True, exist_ok=True)
    run(["rsync", "-a", "--delete", "--exclude=/src/lifted", "--exclude=difftest_pairs.h",
         *(str(ROOT / "cport" / d) for d in ("src", "include", "host", "Makefile")), f"{dest}/"])
    run([sys.executable, str(ROOT / "tools/lifter/lift.py"), "--bn6f", str(ROOT / "bn6f"), "--out", str(dest / "src/lifted"),
         "--inc", str(dest / "include"), "--overrides", str(dest / "src/game")])
    import contract_outputs
    contract_outputs.narrow_pairs(str(dest / "include" / "difftest_pairs.h"))
    run(["make", "-C", str(dest / "host"), f"-j{jobs}", "BUILD=../build-host"])


def run(cmd: list[str]) -> None:
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=1800)
    if r.returncode:
        lines = [l for l in (r.stdout + r.stderr).splitlines() if re.search(r"error:|in function|undefined reference|multiple def", l)]
        raise BuildError(f"{' '.join(cmd[:3])} ...: " + "\n".join(lines[:12] or r.stderr.splitlines()[-8:]))


def publish() -> None:
    """Make this program the one farm.py tests candidates with (cport/build-wf-host/difftest): it calls the installed
    neighbours, so an old one tests against old neighbours."""
    to = ROOT / "cport" / "build-wf-host" / "difftest"
    if to.parent.is_dir():
        tmp = to.with_name("difftest.new")
        shutil.copy2(PROGRAM, tmp)
        os.replace(tmp, to)


# ── the test ──────────────────────────────────────────────────────────────────────────────────────────────

def failures(output: str, code: int) -> int:
    """How many calls differ, from the difftest's output and exit code."""
    line = (output.strip().splitlines() or [""])[-1]
    if code == 0 and line.endswith(" 0 failing"):
        return 0
    m = re.search(r"(\d+) failures", output)
    return int(m[1]) if m and int(m[1]) else CRASH


def compare_args(name: str) -> tuple[list[str], list[str]]:
    """The registers and flags to compare. An entry inside another function (loc_8000ACA) has no lifted text of its own: nothing here, and
    the program compares what its own table of contracts says."""
    lifted, _ = farm.find_lifted(name)
    return farm.compare_args(farm.contract_of(lifted)) if lifted else ([], [])


def compared(output: str) -> int:
    """How many calls the difftest compared, from its output."""
    return sum(map(farm.compared, output.splitlines()))


def test(names: Iterable[str], jobs: int = 14) -> tuple[Counts, dict[tuple[str, str], str]]:
    """The failing calls of NAMES by kind, and each failure's report. What fails runs a second time and the smaller count
    stands (a busy machine can time a run out)."""
    text = {n: t for o, t in units(layout.read_game(game_dir=str(GAME))) for n in _ENTRY.findall(t)}
    handlers = farm.handler_inputs()
    counts: Counts = {}
    reports: dict[tuple[str, str], str] = {}
    ran: collections.Counter[str] = collections.Counter()       # calls compared
    with tempfile.TemporaryDirectory() as tmp:
        work = []
        for n in sorted(set(names)):
            ran[n] = 0
            regs, flags = compare_args(n)
            env = dict(os.environ, BN6F_ROM=gamepaths.ORIG_ROM, DIFFTEST_HANDLERS=handlers)
            if re.search(r"\b(?:A_)?eToolkit\b", text.get(n, "")):
                (Path(tmp) / n).mkdir()
                env["DIFFTEST_CFG"] = farm.pinned_cfg(n, str(Path(tmp) / n))
            cmd = [str(PROGRAM), *(["-R", ",".join(regs)] if regs else []), *(["-F", ",".join(flags)] if flags else [])]
            work += [(n, k, [*cmd, "-S", str(d / n), n], env) for k, d in CALLS.items() if (d / n).is_dir()]

        def one(job: tuple[str, str, list[str], dict[str, str]]) -> tuple[str, str, int, str, int]:
            n, kind, cmd, env = job
            best, report, calls = CRASH + 1, "", 0
            for _ in range(2):
                try:
                    r = subprocess.run(cmd, capture_output=True, text=True, cwd=farm.HOST, env=env, timeout=TIMEOUT, errors="replace")
                    count, said = failures(r.stdout, r.returncode), "\n".join(r.stderr.splitlines()[:4])
                    calls = max(calls, compared(r.stdout))
                except subprocess.TimeoutExpired:
                    count, said = CRASH, f"no answer in {TIMEOUT} s"
                if count < best:
                    best, report = count, said
                if not best:
                    break
            return n, kind, best, report, calls

        with cf.ThreadPoolExecutor(jobs) as pool:
            for n, kind, count, report, calls in pool.map(one, work):
                ran[n] += calls
                if count:
                    counts[n, kind], reports[n, kind] = count, report
    failed = {n for n, _ in counts}
    has = {n for n, *_ in work}
    for n in sorted(ran):
        if not ran[n] and n not in failed:
            counts[n, NOTHING] = 1
            reports[n, NOTHING] = ("the original takes none of its calls (all out of domain)" if n in has else "it has no calls")
    return counts, reports


def part_passes(name: str, text: str) -> bool:
    """farm.py's behaviour test of a part's TEXT against the neighbours in this program (the gate has the static checks)."""
    lifted, _ = farm.find_lifted(name)
    if lifted is None:
        return False
    old, farm.DIFFTEST = farm.DIFFTEST, str(PROGRAM)
    try:
        with tempfile.TemporaryDirectory() as tmp:
            return farm.test(name, text, str(CALLS["captured"]), farm.contract_of(lifted), tmp, leftovers=False)[0]
    finally:
        farm.DIFFTEST = old


def known(path: Path = KNOWN) -> Counts:
    rows = [l.split("\t") for l in path.read_text().splitlines() if l and not l.startswith("#")] if path.exists() else []
    return {(r[0], r[1]): int(r[2]) for r in rows}


def anew(now: Counts, old: Counts) -> Counts:
    return {k: c for k, c in now.items() if c > old.get(k, 0)}


def write_known(now: Counts, tested: set[str], path: Path = KNOWN) -> None:
    """Store NOW for the TESTED functions; a row that stays keeps its reason."""
    head, why, rows = [], {}, known(path)
    for line in path.read_text().splitlines() if path.exists() else []:
        f = line.split("\t")
        if line.startswith("#"):
            head.append(line)
        elif len(f) > 3:
            why[f[0], f[1]] = f[3]
    rows = {k: c for k, c in rows.items() if k[0] not in tested} | now
    path.write_text("\n".join([*head, *(f"{n}\t{k}\t{c}\t{why.get((n, k), '?')}" for (n, k), c in sorted(rows.items()))]) + "\n")


def check(names: Iterable[str], jobs: int = 14) -> tuple[Counts, dict[tuple[str, str], str]]:
    """Build, test, and return what fails anew with its report."""
    build(jobs)
    now, reports = test(names, jobs)
    return anew(now, known()), reports


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--callers", action="store_true")
    ap.add_argument("--no-build", action="store_true", help="use the program built last")
    ap.add_argument("--write-known", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=14)
    opt = ap.parse_args()
    if not opt.names and not opt.all:
        ap.error("name functions, or --all")
    t = time.time()
    try:
        if not opt.no_build:
            build(opt.jobs)
    except BuildError as e:
        print("the program does not build:", e)
        return 2
    built = time.time()
    names = set(funcindex.readable_functions(str(GAME))) if opt.all else set(opt.names)
    if opt.callers:
        names = with_callers(names, layout.read_game(game_dir=str(GAME)))
    now, reports = test(names, opt.jobs)
    old = known()
    new = anew(now, old)
    for k in sorted(new):
        print(*k, "was compared" if k[1] == NOTHING else "crash or hang" if new[k] == CRASH else f"{new[k]} calls fail", f"(known: {old.get(k, 0)})")
        print("   ", "\n    ".join(reports[k].splitlines()))
    if empty := [k[0] for k in now if k[1] == NOTHING and k not in new]:
        print(f"{len(empty)} functions of which nothing was compared, listed with their reasons in {KNOWN.relative_to(ROOT)}")
    gone = [k for k in old if k[0] in names and k not in now]
    if gone:
        print("known failures that pass now:", ", ".join(f"{n} ({k})" for n, k in sorted(gone)))
    print(f"{len(names)} functions, {len(now)} (function, kind) pairs fail, {len(new)} anew; "
          f"build {built - t:.0f} s, test {time.time() - built:.0f} s")
    if opt.write_known:
        write_known(now, names)
        return 0
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
