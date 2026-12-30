#!/usr/bin/env python3
"""Test a rewrite that is not installed together with the functions that call it.

The function test (farm.test) runs a candidate alone. A typed function is called directly, so what the candidate's register adapter
writes never reaches a typed caller: 93 of 149 rewrites that had passed alone were taken out again on 2026-12-30, because a caller
then differed. This test finds them before the install, without building the program:

  1. the candidate and the parts that call its typed functions are compiled, one object per part, and linked into one library with
     -Bsymbolic: inside the library a call of the candidate's function reaches the new code, everything else is the program's;
  2. the difftest loads the library in place of the installed functions (-L, as for any candidate) and runs every caller in it against
     its lifted original, on the captured and the filled-in calls, as tools/retest.py does in the finished program;
  3. a caller that fails runs again in the same library with the installed text of the part in place of the candidate. Only what fails
     more often with the candidate is a break.

Which functions: every direct typed caller, and the callers of a caller that hands on a register of the candidate's call
(tools/carry_up.py needs), up to where no register is handed on any more.

A caller of which no call was compared (it has none, or the original takes none of them) is reported as untested, not as right.

Objects are kept in build/joint-objects by the text of the part and of the headers, so several jobs and later runs share them.
tools/model_tasks.py runs this after each passed function test, and `model_tasks.py joint` on stored results.
"""
from __future__ import annotations

import concurrent.futures as cf
import dataclasses
import functools
import hashlib
import os
import re
import subprocess
import sys
import tempfile
from collections.abc import Iterable
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
for sub in ("tools/convert", "tools/verify", "tools/abi", "tools"):
    if str(ROOT / sub) not in sys.path:
        sys.path.insert(0, str(ROOT / sub))
import carry_up  # noqa: E402
import farm  # noqa: E402
import gamepaths  # noqa: E402
import retest  # noqa: E402

OBJECTS = ROOT / "build" / "joint-objects"
ENTRY = re.compile(r"^Next\s+(\w+)\s*\(\s*void\s*\)(?=\s*\{)", re.M)
COMPILE = [f for f in farm.CFLAGS if f != "-shared" and not f.startswith("-Wl")]
LINK = ["-m32", "-shared", *(f for f in farm.CFLAGS if f.startswith("-Wl"))]


class NoObject(Exception):
    """A part that does not compile by itself."""


@dataclasses.dataclass(frozen=True)
class Break:
    """CALLER is right with the installed part and wrong with the candidate."""
    caller: str
    registers: tuple[str, ...]      # the registers the reports name (`r2`); empty: something else differs, or a crash
    calls: int                      # how many calls fail
    report: str

    def text(self) -> str:
        return f"{self.caller} on {', '.join(self.registers)}" if self.registers else f"{self.caller} (not a register)"


def body(text: str) -> str:
    return text.split("\n", 1)[1] if text.startswith("/* ──") else text


@functools.lru_cache(None)
def headers() -> str:
    """What every object depends on besides its own text."""
    h = hashlib.sha1(" ".join(COMPILE).encode())
    for f in sorted((ROOT / "cport").glob("include/**/*.h")) + sorted((ROOT / "cport/host").glob("*.h")):
        h.update(f.read_bytes())
    return h.hexdigest()


def object_of(name: str, text: str) -> Path:
    """The object of the part TEXT, its entries renamed to cand_X as the difftest expects them."""
    code = body(text)
    used = farm.wrappers_used(name, code)
    source = ('#include "game.h"\n#include "runtime.h"\n' + used + "\n"
              + ENTRY.sub(r"Next cand_\1(void)", farm.note_register_forms(code)) + "\n")
    out = OBJECTS / f"{hashlib.sha1((headers() + source).encode()).hexdigest()}.o"
    if out.exists():
        return out
    OBJECTS.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=OBJECTS) as tmp:
        c, o = Path(tmp) / f"{name}.c", Path(tmp) / f"{name}.o"
        c.write_text(source)
        r = subprocess.run(["gcc", *COMPILE, "-c", "-o", str(o), str(c)], capture_output=True, text=True, timeout=300)
        if r.returncode:
            errors = [x.split(": ", 1)[-1] for x in r.stderr.splitlines() if "error:" in x]
            raise NoObject(f"{name}: " + "; ".join(errors[:3]))
        os.replace(o, out)
    return out


def library(objects: Iterable[Path], out: Path) -> Path:
    r = subprocess.run(["gcc", *LINK, "-o", str(out), *map(str, objects)], capture_output=True, text=True, timeout=300)
    if r.returncode:
        raise NoObject("the library does not link: " + "; ".join(r.stderr.splitlines()[:3]))
    return out


# ── which functions ───────────────────────────────────────────────────────────────────────────────────────

def reached(tree: Any, name: str) -> list[str]:
    """The register entries to test with a new NAME, by the module's rule."""
    seen: set[str] = set()
    todo: list[tuple[str, set[str] | None]] = [(name, None)]
    while todo:
        part, handed = todo.pop()
        direct = carry_up.typed_callers(tree, part)
        needs = carry_up.needs(tree, part) if direct else {}
        for caller in direct:
            regs = set(needs.get(caller, ()))
            if caller == name or caller in seen or handed is not None and not regs & handed:
                continue
            seen.add(caller)
            if regs:
                todo.append((caller, regs if handed is None else regs & handed))
    return sorted(seen)


# ── the test ──────────────────────────────────────────────────────────────────────────────────────────────

def failures(output: str, code: int) -> int:
    """How many calls differ, from the difftest's output for a loaded library (`... 8 runs, 0 failures ...`)."""
    m = re.findall(r"(\d+) failures", output)
    return int(m[-1]) if m and (int(m[-1]) or code == 0) else retest.CRASH


def run_one(entry: str, lib: Path, text: str, work: Path) -> dict[str, tuple[int, str]]:
    """Kind of call -> (failing calls, report) of ENTRY in LIB; a failure counts when it fails twice. Only retest.NOTHING when no call
    was compared."""
    lifted, _ = farm.find_lifted(entry)
    if lifted is None:
        return {retest.NOTHING: (0, "no lifted original of that name")}
    regs, flags = farm.compare_args(farm.contract_of(lifted))
    env = dict(os.environ, BN6F_ROM=gamepaths.ORIG_ROM, DIFFTEST_HANDLERS=farm.handler_inputs())
    if re.search(r"\b(?:A_)?eToolkit\b", text):
        (work / entry).mkdir(exist_ok=True)
        env["DIFFTEST_CFG"] = farm.pinned_cfg(entry, str(work / entry))
    cmd = [farm.DIFFTEST, "-L", str(lib), "-R", ",".join(regs)] + (["-F", ",".join(flags)] if flags else [])
    out: dict[str, tuple[int, str]] = {}
    compared = 0
    for kind, calls in retest.CALLS.items():
        if not (calls / entry).is_dir():
            continue
        best = (retest.CRASH + 1, "")
        for _ in range(2):
            try:
                r = subprocess.run([*cmd, "-S", str(calls / entry), entry], capture_output=True, text=True, cwd=farm.HOST, env=env,
                                   timeout=retest.TIMEOUT, errors="replace")
                now = failures(r.stdout, r.returncode), "\n".join((r.stderr or r.stdout).splitlines()[:4])
                compared += retest.compared(r.stdout)
            except subprocess.TimeoutExpired:
                now = retest.CRASH, f"no answer in {retest.TIMEOUT} s"
            best = min(best, now, key=lambda x: x[0])
            if not best[0]:
                break
        out[kind] = best
    return out if compared or any(n for n, _ in out.values()) else {retest.NOTHING: (0, "no call of it was compared")}


def registers(report: str) -> set[str]:
    return {f"r{m[1]}" for m in re.finditer(r"^\s+r(\d+): lifted", report, re.M)}


def compare(new: dict[str, dict[str, tuple[int, str]]], old: dict[str, dict[str, tuple[int, str]]]) -> list[Break]:
    """The callers that fail more often in NEW than in OLD (entry -> kind -> (count, report))."""
    out = []
    for entry, kinds in sorted(new.items()):
        worse = [(n, said) for kind, (n, said) in kinds.items() if n > old.get(entry, {}).get(kind, (0, ""))[0]]
        if worse:
            regs = set().union(*(registers(said) for _, said in worse))
            out.append(Break(entry, tuple(sorted(regs, key=lambda r: int(r[1:]))), max(n for n, _ in worse), worse[0][1]))
    return out


def test(tree: Any, name: str, code: str, jobs: int = 1) -> tuple[list[str], list[Break], str]:
    """(the callers tested, what the candidate CODE of NAME breaks, why some of it could not be tested). TREE: carry_up.Tree of the
    installed parts."""
    entries = reached(tree, name)
    if not entries:
        return [], [], ""
    part_of = {e: tree.owner.get(e, e) for e in entries}
    objects, untested = {}, []
    for p in sorted(set(part_of.values())):
        try:
            objects[p] = object_of(p, tree.text[p])
        except NoObject as e:
            untested.append(str(e))
    entries = [e for e in entries if part_of[e] in objects]
    with tempfile.TemporaryDirectory() as tmp, cf.ThreadPoolExecutor(jobs) as pool:
        work = Path(tmp)

        def in_library(part: str, which: list[str], file: str) -> dict[str, dict[str, tuple[int, str]]]:
            lib = library([object_of(name, part), *objects.values()], work / file)
            return dict(zip(which, pool.map(lambda e: run_one(e, lib, tree.text[part_of[e]], work), which)))

        try:
            new = in_library(code, entries, "new.so")
            empty = [e for e, kinds in new.items() if retest.NOTHING in kinds]
            wrong = [e for e, kinds in new.items() if any(n for n, _ in kinds.values())]
            old = in_library(tree.text[name], wrong, "old.so") if wrong else {}
        except NoObject as e:
            return [], [], str(e)
    untested += [f"{e}: {new[e][retest.NOTHING][1]}" for e in empty]
    return [e for e in entries if e not in empty], compare({e: new[e] for e in wrong}, old), "; ".join(untested)
